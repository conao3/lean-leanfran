//! `cargo leanfran scan`: the `lean!` blocks of a project, read without rustc and without Lean.

use crate::{package_name, Failure};
use leanfran_build::model::CrateItems;
use leanfran_build::syntax::normalize_path;
use leanfran_build::{Block, Builder, Error, AENEAS_REV, GENERATOR_VERSION, LEAN_TOOLCHAIN};
use serde_json::{json, Map, Value};
use std::collections::{BTreeSet, HashMap};
use std::path::{Component, Path};

/// The Lean version of the crates of this release.
pub fn lean_version() -> &'static str {
    LEAN_TOOLCHAIN.rsplit_once(":v").map_or("", |(_, v)| v)
}

/// Compares the compiler that runs this command with the crates of this release.
pub fn check_versions() -> Result<(), Error> {
    let expected = [
        (
            "release version",
            "LEANFRAN_VERSION",
            env!("CARGO_PKG_VERSION"),
        ),
        (
            "generator version",
            "LEANFRAN_GENERATOR_VERSION",
            GENERATOR_VERSION,
        ),
        ("Lean version", "LEANFRAN_LEAN_VERSION", lean_version()),
    ];
    for (name, var, expected) in expected {
        let Ok(found) = std::env::var(var) else {
            return Err(Error::environment(
                "run leanfran --lang rust sync, check or status in the Cargo project",
            ));
        };
        if found != expected {
            return Err(Error::environment(format!(
                "compiler {name} \"{found}\", expected {expected}; use the Cargo command cargo-leanfran and the leanfran compiler of the same release"
            )));
        }
    }
    Ok(())
}

/// The input of the compiler.
struct Request {
    root: String,
    paths: Vec<String>,
}

fn object(value: Option<&Value>) -> Option<&Map<String, Value>> {
    value.and_then(Value::as_object)
}

fn request(text: &str) -> Result<Request, String> {
    let value: Value = serde_json::from_str(text).map_err(|e| format!("is not JSON: {e}"))?;
    let root = object(Some(&value))
        .and_then(|v| v.get("root"))
        .and_then(Value::as_str)
        .filter(|r| !r.is_empty())
        .ok_or("must be an object with the string \"root\"")?;
    let config =
        object(value.get("config")).ok_or("must be an object with the object \"config\"")?;
    let paths = match config.get("paths") {
        None => Some(vec![".".to_string()]),
        Some(paths) => paths
            .as_array()
            .filter(|paths| !paths.is_empty())
            .and_then(|paths| {
                let path = |p: &Value| p.as_str().map(str::to_string);
                paths.iter().map(path).collect()
            }),
    };
    Ok(Request {
        root: root.to_string(),
        paths: paths.ok_or("must have an array of strings as \"paths\" of \"config\"")?,
    })
}

/// `path` of the project without `.`, or `.` for the root.
fn normal(path: &str) -> String {
    let parts = Path::new(path)
        .components()
        .filter(|c| *c != Component::CurDir);
    let path = normalize_path(&parts.collect::<std::path::PathBuf>());
    if path.is_empty() {
        ".".to_string()
    } else {
        path
    }
}

/// A crate of the project.
struct Crate {
    builder: Builder,
    ident: String,
    /// `crates/a/`, empty for the root.
    prefix: String,
}

fn find_crate(root: &Path, path: &str) -> Result<Crate, Error> {
    let dir = root.join(path);
    let prefix = if path == "." {
        String::new()
    } else {
        format!("{path}/")
    };
    let name = package_name(&dir.join("Cargo.toml"), &format!("{prefix}Cargo.toml"))?;
    leanfran_build::project::Project::find(&dir).check_moved(&dir)?;
    let builder = Builder::with_dirs(&dir, "", name).with_prefix(prefix.clone());
    Ok(Crate {
        ident: builder.crate_ident(),
        builder,
        prefix,
    })
}

impl Crate {
    fn block_name(&self, path: &[String]) -> String {
        format!("{}::{}", self.ident, path.join("::"))
    }

    fn output(&self, key: &str) -> String {
        format!("{}.leanfran/rust/cache/{key}.rs", self.prefix)
    }

    fn block(&self, i: usize, blocks: &[Block], key: &str, csimp: bool) -> Value {
        let b = &blocks[i];
        let by_path: HashMap<&[String], &Block> =
            blocks.iter().map(|b| (b.path.as_slice(), b)).collect();
        let used: Vec<&Block> = b.uses.iter().map(|p| by_path[p.as_slice()]).collect();
        let file = leanfran_build::lean_file(b, &used, &self.ident);
        let mut map = Vec::new();
        let mut offset = 0;
        for (n, line) in file.text.split_inclusive('\n').enumerate() {
            let column = if n == 0 { b.column } else { 1 };
            map.push(json!([offset, b.line + n, column + file.indent]));
            offset += line.len();
        }
        json!({
            "name": self.block_name(&b.path),
            "module": b.lean_module(&self.ident),
            "path": normalize_path(&b.lean_file(&self.ident)),
            "prelude": file.prelude,
            "text": file.text,
            "postlude": file.postlude,
            "map": map,
            "origin": {
                "file": format!("{}{}", self.prefix, b.file),
                "line": b.line,
                "column": b.column,
            },
            "uses": b.uses.iter().map(|p| self.block_name(p)).collect::<Vec<_>>(),
            "hash": key,
            "job": leanfran_build::job(i, blocks, &self.ident),
            "output": { "file": self.output(key) },
            "needs_models": csimp || leanfran_build::depends_on_model(b, blocks),
        })
    }

    /// The files of the cache that belong to no block and no opaque function.
    fn stray(&self, keys: &[String], items: &CrateItems) -> Result<Vec<String>, Error> {
        let cache = self.builder.cache_dir();
        if !cache.is_dir() {
            return Ok(Vec::new());
        }
        let models = self.builder.opaque_models(items)?;
        let live: BTreeSet<&str> = keys
            .iter()
            .chain(models.iter().map(|m| &m.key))
            .map(String::as_str)
            .collect();
        let mut out = Vec::new();
        for e in std::fs::read_dir(cache)? {
            let path = e?.path();
            let Some(key) = path.file_stem().and_then(|s| s.to_str()) else {
                continue;
            };
            if path.extension().is_some_and(|e| e == "rs") && !live.contains(key) {
                out.push(self.output(key));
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

fn scan(request: &Request) -> Result<Value, Error> {
    let root = Path::new(&request.root);
    let mut scope: Vec<String> = Vec::new();
    for path in &request.paths {
        let path = normal(path);
        if !scope.contains(&path) {
            scope.push(path);
        }
    }
    let mut crates: Vec<Crate> = Vec::new();
    for path in &scope {
        let c = find_crate(root, path)?;
        if let Some(o) = crates.iter().find(|o| o.ident == c.ident) {
            return Err(Error::content(format!(
                "{}Cargo.toml and {}Cargo.toml both name the crate {}",
                o.prefix, c.prefix, c.ident
            )));
        }
        crates.push(c);
    }
    let mut blocks = Vec::new();
    let mut stray = Vec::new();
    let mut modelled = false;
    for c in &crates {
        let (found, _) = c.builder.scan()?;
        let csimp = c.builder.csimp_path().is_file();
        let keys = c.builder.block_keys(&found, &c.builder.csimp_key())?;
        for (i, key) in keys.iter().enumerate() {
            blocks.push(c.block(i, &found, key, csimp));
        }
        let items = c.builder.scan_items()?;
        modelled |= !items.models.is_empty() || !items.opaque.is_empty();
        stray.extend(c.stray(&keys, &items)?);
    }
    Ok(json!({
        "format": 1,
        "scope": scope,
        "require": if modelled { vec![aeneas()] } else { Vec::new() },
        "inputs": "",
        "blocks": blocks,
        "workspace": [],
        "files": [],
        "stray": stray,
        "functions": [],
        "proof_inputs": "",
    }))
}

/// Prints the blocks of the project that the compiler writes to the standard input.
pub fn run() -> Result<(), Failure> {
    let text = std::io::read_to_string(std::io::stdin()).map_err(Error::from)?;
    let request = request(&text).map_err(|e| Failure::Usage(format!("the input of scan {e}")))?;
    println!("{}", scan(&request)?);
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn paths_are_normal() {
        assert_eq!(normal("."), ".");
        assert_eq!(normal("./crates/./a"), "crates/a");
    }

    #[test]
    fn inputs() {
        let error = |text| request(text).err().unwrap();
        assert!(error("{").starts_with("is not JSON: "));
        assert_eq!(error("[]"), "must be an object with the string \"root\"");
        assert_eq!(
            error(r#"{"root": "/r"}"#),
            "must be an object with the object \"config\""
        );
        assert_eq!(
            error(r#"{"root": "/r", "config": {"paths": []}}"#),
            "must have an array of strings as \"paths\" of \"config\""
        );
        let r = request(r#"{"root": "/r", "config": {"paths": ["a", "b"]}}"#).unwrap();
        assert_eq!(r.paths, ["a", "b"]);
        assert_eq!(
            request(r#"{"root": "/r", "config": {}}"#).unwrap().paths,
            ["."]
        );
    }
}
