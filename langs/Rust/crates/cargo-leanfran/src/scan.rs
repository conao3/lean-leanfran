//! `cargo leanfran scan`: the `lean!` blocks and the functions of a project, read without rustc and
//! without Lean.

use crate::gen;
use crate::lean;
use crate::project::{Crate, Request, AENEAS_REV, CHARON_VERSION};
use leanfran_build::model::{type_text, ModelFn, OpaqueFn};
use leanfran_build::syntax::normalize_path;
use leanfran_build::{Block, Error};
use serde_json::{json, Map, Value};
use sha2::{Digest, Sha256};
use std::collections::{BTreeMap, BTreeSet, HashMap};
use std::path::Path;

fn sha256<'a>(parts: impl IntoIterator<Item = &'a str>) -> String {
    let mut h = Sha256::new();
    for part in parts {
        h.update(part.as_bytes());
        h.update([0]);
    }
    h.finalize().iter().map(|b| format!("{b:02x}")).collect()
}

/// The proofs of the project that a build of the blocks or of the models reads: by module, the path
/// and the text.
type Proofs = BTreeMap<String, (String, String)>;

/// The modules `Proofs.*` of `lean/Proofs/` that `modules` import, with `modules`.
fn proofs(
    root: &Path,
    modules: impl IntoIterator<Item = (String, Option<String>)>,
) -> Result<Proofs, Error> {
    let mut out = Proofs::new();
    let mut pending: Vec<(String, Option<String>)> = modules.into_iter().collect();
    while let Some((module, importer)) = pending.pop() {
        if !module.starts_with("Proofs.") || out.contains_key(&module) {
            continue;
        }
        let rel = gen::try_module_path(&module).map_err(|msg| match &importer {
            Some(src) => Error::content(format!("{src}: {msg}")),
            None => Error::content(msg),
        })?;
        let path = normalize_path(&rel);
        let text = match std::fs::read_to_string(root.join("lean").join(&path)) {
            Ok(text) => text,
            Err(e) if importer.is_none() && e.kind() == std::io::ErrorKind::NotFound => continue,
            Err(e) => {
                return Err(Error::content(match &importer {
                    Some(src) => format!("{src}: cannot read {module} (lean/{path}): {e}"),
                    None => format!("cannot read {module} (lean/{path}): {e}"),
                }));
            }
        };
        let here = format!("lean/{path}");
        for imp in gen::imports(&text) {
            pending.push((imp, Some(here.clone())));
        }
        out.insert(module, (path, text));
    }
    Ok(out)
}

/// A crate and the parts of its output that depend on the project.
struct Scan<'a> {
    c: &'a Crate,
    /// The hash of what the blocks that import the model of the crate depend on.
    model: String,
}

impl<'a> Scan<'a> {
    fn new(c: &'a Crate, proofs: &Proofs) -> Self {
        let items = c.items.hashes.iter().flat_map(|(u, h)| [u, h]);
        let proofs = proofs.iter().flat_map(|(m, (_, text))| [m, text]);
        Scan {
            model: sha256(items.chain(proofs).map(String::as_str)),
            c,
        }
    }

    fn output(&self, key: &str) -> String {
        format!("{}.leanfran/rust/cache/{key}.rs", self.c.prefix)
    }

    fn file(&self, file: &str) -> String {
        format!("{}{file}", self.c.prefix)
    }

    fn block(&self, i: usize, by_path: &HashMap<&[String], &Block>) -> Value {
        let c = self.c;
        let b = &c.blocks[i];
        let key = &c.keys[i];
        let used: Vec<&Block> = b.uses.iter().map(|p| by_path[p.as_slice()]).collect();
        let file = lean::lean_file(b, &used, &c.ident);
        let mut map = Vec::new();
        let mut offset = 0;
        for (n, line) in file.text.split_inclusive('\n').enumerate() {
            let column = if n == 0 { b.column } else { 1 };
            map.push(json!([offset, b.line + n, column + file.indent]));
            offset += line.len();
        }
        let needs_models = b.imports.iter().any(|m| lean::of_model(m));
        let hash = if needs_models {
            sha256([key.as_str(), &self.model])
        } else {
            key.clone()
        };
        json!({
            "name": c.builder.name(&b.path),
            "module": b.lean_module(&c.ident),
            "path": normalize_path(&b.lean_file(&c.ident)),
            "prelude": file.prelude,
            "text": file.text,
            "postlude": file.postlude,
            "map": map,
            "origin": { "file": self.file(&b.file), "line": b.line, "column": b.column },
            "uses": b.uses.iter().map(|p| c.builder.name(p)).collect::<Vec<_>>(),
            "hash": hash,
            "job": lean::job(i, &c.blocks, &c.ident),
            "output": { "file": self.output(key) },
            "needs_models": needs_models,
        })
    }

    /// The model of a function of `#[leanfran::opaque]`, as a block that imports it.
    fn opaque(&self, o: &OpaqueFn) -> Value {
        let c = self.c;
        let key = c.builder.opaque_key(o);
        let module = o.lean_module(&c.ident);
        let segs = o.unit.split("::").skip(1).map(gen::lean_ident);
        let lean = segs.collect::<Vec<_>>().join(".");
        json!({
            "name": c.builder.opaque_name(o),
            "module": module,
            "path": normalize_path(&gen::module_path(&module)),
            "prelude": format!("import {}\n", gen::externals_module(&c.ident)),
            "text": "",
            "postlude": "",
            "map": [],
            "origin": { "file": self.file(&o.file), "line": o.line, "column": o.column },
            "uses": [],
            "hash": sha256([key.as_str(), &self.model]),
            "job": {
                "roots": [lean, format!("{}.{lean}", c.ident)],
                "namespace": c.ident,
                "model_namespace": c.ident,
            },
            "output": { "file": self.output(&key) },
            "needs_models": true,
        })
    }

    fn function(&self, f: &ModelFn) -> Value {
        let c = self.c;
        let mut parts = vec![c.items.hashes.get(&f.rust).cloned().unwrap_or_default()];
        parts.extend(f.attr.instances.iter().map(type_text));
        let requires = f.attr.requires.iter().map(|r| ("requires".to_string(), r));
        for (label, spec) in requires.chain(f.attr.obligations()) {
            parts.extend([label, spec.describe()]);
            if let Some((name, hash)) = c.spec_source(f, spec) {
                parts.extend([name, hash]);
            }
        }
        parts.extend(f.attr.problem.clone());
        let labels = f.attr.obligation_labels().into_iter().map(|(l, _, _)| l);
        let mut labels: Vec<String> = labels.collect();
        if labels.is_empty() && f.attr.problem.is_some() {
            labels.push("model".to_string());
        }
        json!({
            "id": c.id(&f.rust),
            "labels": labels,
            "hash": format!("sha256:{}", sha256(parts.iter().map(String::as_str))),
            "origin": { "file": self.file(&f.file), "line": f.line, "column": f.column },
        })
    }

    /// The files of the cache that belong to no block.
    fn stray(&self, blocks: &[Value]) -> Result<Vec<String>, Error> {
        let cache = self.c.builder.cache_dir();
        if !cache.is_dir() {
            return Ok(Vec::new());
        }
        let live: BTreeSet<&str> = blocks
            .iter()
            .filter_map(|b| b["output"]["file"].as_str())
            .collect();
        let mut out = Vec::new();
        for e in std::fs::read_dir(cache)? {
            let path = e?.path();
            let Some(key) = path.file_stem().and_then(|s| s.to_str()) else {
                continue;
            };
            let file = self.output(key);
            if path.extension().is_some_and(|e| e == "rs") && !live.contains(file.as_str()) {
                out.push(file);
            }
        }
        out.sort();
        Ok(out)
    }
}

/// The `[[require]]` of Aeneas, whose library the models of functions import.
fn aeneas() -> Value {
    json!({
        "name": "aeneas",
        "git": "https://github.com/AeneasVerif/aeneas",
        "rev": AENEAS_REV,
        "subDir": "backends/lean",
    })
}

pub fn scan(request: &Request) -> Result<Value, Error> {
    let crates = request.crates()?;
    let modelled = crates.iter().any(Crate::modelled);
    let mut roots: Vec<(String, Option<String>)> = Vec::new();
    for c in &crates {
        for b in &c.blocks {
            for imp in &b.imports {
                gen::try_module_path(imp)
                    .map_err(|msg| Error::content(format!("{}{}: {msg}", c.prefix, b.file)))?;
                roots.push((imp.clone(), None));
            }
        }
    }
    if modelled {
        roots.extend(gen::EXTERNALS.map(|(_, _, module)| (module.to_string(), None)));
    }
    let proofs = proofs(request.root(), roots)?;
    let mut blocks = Vec::new();
    let mut stray = Vec::new();
    let mut functions = Vec::new();
    let mut items = Map::new();
    let mut error = None;
    for c in &crates {
        let s = Scan::new(c, &proofs);
        let by_path = c.blocks.iter().map(|b| (b.path.as_slice(), b)).collect();
        let opaque = c.items.opaque.iter().filter(|o| o.tested());
        let found: Vec<Value> = (0..c.blocks.len())
            .map(|i| s.block(i, &by_path))
            .chain(opaque.map(|o| s.opaque(o)))
            .collect();
        stray.extend(s.stray(&found)?);
        blocks.extend(found);
        functions.extend(c.items.models.iter().map(|f| s.function(f)));
        items.extend(c.items.hashes.iter().map(|(u, h)| (c.id(u), json!(h))));
        error = error.or(c.items.errors.first().map(|e| c.error(e)));
    }
    let workspace: Vec<Value> = proofs
        .values()
        .map(|(path, text)| {
            json!({
                "path": path,
                "text": text,
                "origin": { "file": format!("lean/{path}"), "line": 1, "column": 1 },
            })
        })
        .collect();
    Ok(json!({
        "format": 1,
        "scope": request.scope(),
        "require": if modelled { vec![aeneas()] } else { Vec::new() },
        "inputs": "",
        "blocks": blocks,
        "workspace": workspace,
        "files": [],
        "stray": stray,
        "functions": functions,
        "functions_error": error,
        "proof_inputs": if modelled { sha256([AENEAS_REV, CHARON_VERSION]) } else { String::new() },
        "data": { "items": items },
    }))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn transitive_proofs_follow_commented_imports_and_fail_when_unreadable() {
        let base = std::env::temp_dir().join(format!(
            "leanfran-rust-scan-test-{}-{}",
            std::process::id(),
            std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_nanos()
        ));
        let proofs_dir = base.join("lean").join("Proofs");
        std::fs::create_dir_all(&proofs_dir).unwrap();
        std::fs::write(
            proofs_dir.join("A.lean"),
            "import Proofs.B -- helpers\npublic meta import all Proofs.C Proofs.D\n",
        )
        .unwrap();
        std::fs::write(proofs_dir.join("B.lean"), "def b := 1\n").unwrap();
        std::fs::write(proofs_dir.join("C.lean"), "def c := 2\n").unwrap();

        let err = proofs(&base, [("Proofs.A".to_string(), None)]).unwrap_err();
        assert!(
            err.to_string().contains("cannot read Proofs.D"),
            "unexpected error: {err}"
        );

        std::fs::write(proofs_dir.join("D.lean"), "def d := 3\n").unwrap();
        let found = proofs(
            &base,
            [
                ("Proofs.A".to_string(), None),
                ("Proofs.External".to_string(), None),
            ],
        )
        .unwrap();
        assert_eq!(
            found.keys().map(String::as_str).collect::<Vec<_>>(),
            vec!["Proofs.A", "Proofs.B", "Proofs.C", "Proofs.D"]
        );

        let bad = proofs(&base, [("Proofs./abs/x".to_string(), None)]).unwrap_err();
        assert!(
            bad.to_string().contains("invalid Lean module name"),
            "unexpected error: {bad}"
        );

        let _ = std::fs::remove_dir_all(&base);
    }
}
