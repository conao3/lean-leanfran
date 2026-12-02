//! `cargo leanfran translate`: the Lean modules of the models of the functions and of their
//! obligations, from Charon and Aeneas.

use crate::callers::{Copy, Metadata};
use crate::conditions::Conditions;
use crate::gen::{self, AeneasDecl, AeneasError, Binder, Spec};
use crate::llbc::Llbc;
use crate::message;
use crate::project::{Crate, Request, SpecPath, AENEAS_REV, CHARON_VERSION};
use leanfran_build::model::{
    instance_name, is_attr, normalize_type, parse_exported, path_string, type_text, Exported,
    ModelFn, OpaqueFn, SourceError, SpecRef,
};
use leanfran_build::{module_path_string, Block, Error, EXTRACTING};
use serde_json::{json, Value};
use sha2::{Digest, Sha256};
use std::cell::RefCell;
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::{Command, Output};

fn tool(var: &str, default: &str) -> PathBuf {
    std::env::var_os(var)
        .map(PathBuf::from)
        .unwrap_or_else(|| PathBuf::from(default))
}

fn output(cmd: &mut Command, what: &str) -> Result<(Output, String), Error> {
    let out = cmd.output().map_err(|e| {
        Error::environment(format!(
            "could not run {what}: {e}; leanfran translates Rust functions with the Charon and the Aeneas of {AENEAS_REV}"
        ))
    })?;
    let text = format!(
        "{}{}",
        String::from_utf8_lossy(&out.stdout),
        String::from_utf8_lossy(&out.stderr)
    );
    Ok((out, text))
}

fn hash(text: &str) -> String {
    let d = Sha256::digest(text.as_bytes());
    let hex: String = d.iter().map(|b| format!("{b:02x}")).collect();
    format!("sha256:{hex}")
}

fn charon_path(crate_ident: &str, segs: &[String]) -> String {
    let mut s = crate_ident.to_string();
    for p in segs {
        s.push_str("::");
        s.push_str(p);
    }
    s
}

/// A spec resolved to Lean.
#[derive(Debug, Clone)]
struct Resolved {
    lean: String,
    boolean: bool,
    /// The name and the hash of the block or the function that defines the spec.
    source: String,
    hash: String,
    /// The Lean module defining the spec.
    import: Option<String>,
    /// The type parameters and the instantiations of a polymorphic spec (`rust_instances`).
    type_params: Vec<String>,
    instances: Vec<(String, String)>,
}

/// The name of a block without code, which `sync` generates after this translation.
struct Pending(String);

/// A modelled function with its resolved `requires` and specs, without those of pending blocks.
struct ResolvedFn {
    requires: Option<Resolved>,
    obligations: Vec<(String, Resolved)>,
    /// The pending blocks.
    pending: BTreeSet<String>,
}

fn exported_fns(file: &Path) -> Option<Vec<(String, Exported)>> {
    let text = fs::read_to_string(file).ok()?;
    let ast = syn::parse_file(&text).ok()?;
    let mut out = Vec::new();
    for item in &ast.items {
        let syn::Item::Fn(f) = item else { continue };
        let exported = f.attrs.iter().find(|a| is_attr(a, "exported"));
        if let Some(e) = exported.and_then(parse_exported) {
            out.push((f.sig.ident.to_string(), e));
        }
    }
    Some(out)
}

/// The Lean module in the first line of a generated file.
fn generated_module(file: &Path) -> Option<String> {
    let text = fs::read_to_string(file).ok()?;
    let rest = text.lines().next()?.split(" from ").nth(1)?;
    Some(rest.trim_end_matches(". DO NOT EDIT.").to_string())
}

/// A part of a Lean module, and the ids of the functions that need it.
struct Part {
    text: String,
    functions: Vec<String>,
}

/// A Lean module of the output.
struct Module {
    name: String,
    text: String,
    parts: Vec<Part>,
    tail: String,
    /// The ids of the functions that the module is for.
    functions: Vec<String>,
}

impl Module {
    fn new(name: String, text: String, functions: Vec<String>) -> Self {
        Module {
            name,
            text,
            parts: Vec::new(),
            tail: String::new(),
            functions,
        }
    }

    fn json(&self) -> Value {
        let parts: Vec<Value> = self
            .parts
            .iter()
            .map(|p| json!({ "text": p.text, "functions": p.functions }))
            .collect();
        json!({
            "module": self.name,
            "path": leanfran_build::syntax::normalize_path(&gen::module_path(&self.name)),
            "text": self.text,
            "parts": parts,
            "tail": self.tail,
            "functions": self.functions,
        })
    }
}

/// The output of Aeneas for a crate.
struct Aeneas {
    files: BTreeMap<String, String>,
    /// The declarations of `Funs.lean` and `Types.lean`.
    decls: Vec<AeneasDecl>,
    /// The functions without a body.
    externals: Vec<AeneasDecl>,
    /// Those of the crate and [`Self::decls`].
    named: Vec<AeneasDecl>,
    errors: Vec<AeneasError>,
    /// The blocks without code whose callers Charon did not compile.
    without: BTreeSet<String>,
    llbc: Llbc,
    conditions: Conditions,
    /// The declarations that differ between targets of 64 and of 32 bits.
    widths: BTreeSet<String>,
}

/// A target of 32 bits that Charon has the standard library of.
const NARROW: &str = "i686-unknown-linux-gnu";

impl Aeneas {
    /// The output for a crate without functions.
    fn empty() -> Self {
        Aeneas {
            files: BTreeMap::new(),
            decls: Vec::new(),
            externals: Vec::new(),
            named: Vec::new(),
            errors: Vec::new(),
            without: BTreeSet::new(),
            llbc: Llbc::default(),
            conditions: Conditions::default(),
            widths: BTreeSet::new(),
        }
    }

    /// The error that stopped Aeneas in the middle of the declaration `d`.
    fn stopped(&self, d: &AeneasDecl) -> Option<&AeneasError> {
        let (file, start, end) = d.source.as_ref()?;
        self.errors.iter().find(|e| {
            matches!(&e.source, Some((f, at)) if f == file && start <= at && at <= end)
                && !gen::untranslated(d)
        })
    }
}

/// What a run of Charon and Aeneas found.
enum Run {
    Translated(Box<Aeneas>),
    /// The functions, by their `rust`, that stop it, and why.
    Stopped(BTreeMap<String, String>),
    /// It stopped, and no function is known to be the reason.
    Failed(Error),
}

/// Translates a crate.
struct Translator<'a> {
    c: &'a Crate,
    /// The directory of the files of Charon and Aeneas.
    dir: PathBuf,
    root: &'a Path,
}

impl Translator<'_> {
    /// The absolute module path of a type or trait path written in `module`.
    fn resolve(&self, module: &[String], segs: &[String]) -> Vec<String> {
        self.c.items.resolve_segments(module, segs, 0)
    }

    /// The Charon pattern of a modelled function (`--start-from`).
    fn start_from(&self, f: &ModelFn) -> String {
        let ident = &self.c.ident;
        let path = |segs: &[String]| charon_path(ident, &self.resolve(&f.module, segs));
        match (&f.self_path, &f.trait_path) {
            (Some(t), Some(tr)) => format!("{{impl {} for {}}}::{}", path(tr), path(t), f.name),
            (Some(t), None) => format!("{}::{}", path(t), f.name),
            _ => format!("{}::{}", charon_path(ident, &f.module), f.name),
        }
    }

    /// The Charon patterns of an opaque function (`--start-from` and `--opaque`).
    fn opaque(&self, o: &OpaqueFn) -> Result<(String, String), Error> {
        let c = self.c;
        let path = |segs: &[String]| format!("{}::{}", charon_path(&c.ident, segs), o.name);
        let Some(t) = &o.self_path else {
            return Ok((path(&o.module), path(&o.module)));
        };
        let module_prefix = format!("{}::", module_path_string(&o.module));
        let clashes: Vec<&str> = c
            .items
            .hashes
            .keys()
            .filter(|u| *u != &o.unit)
            .filter(|u| {
                u.strip_prefix(&module_prefix).is_some_and(|rest| {
                    rest.split_once("::")
                        .is_some_and(|(owner, name)| !owner.is_empty() && name == o.name)
                })
            })
            .map(String::as_str)
            .collect();
        if !clashes.is_empty() {
            return Err(Error::diagnostics(format!(
                "{}{}:{}:{}: error: #[leanfran::opaque] method {}: Charon matches the method of an impl block by its module and name only, and {} has the same: rename one",
                c.prefix,
                o.file,
                o.line,
                o.column,
                c.id(&o.unit),
                clashes.iter().map(|u| c.id(u)).collect::<Vec<_>>().join(", ")
            )));
        }
        let glob = [o.module.as_slice(), &["_".to_string()]].concat();
        Ok((path(&self.resolve(&o.module, t)), path(&glob)))
    }

    /// The blocks that `sync` generates after this translation.
    fn missing(&self) -> Vec<&Block> {
        let cache = self.c.builder.cache_dir();
        let blocks = self.c.blocks.iter().zip(&self.c.keys);
        blocks
            .filter(|(_, key)| !cache.join(format!("{key}.rs")).is_file())
            .map(|(b, _)| b)
            .collect()
    }

    /// Those of [`Self::missing`] that `sync` can generate next: the obligations and the proofs need
    /// the functions, whose callees may be missing.
    fn next(&self) -> BTreeSet<String> {
        let missing = self.missing();
        let late = |b: &&&Block| {
            b.imports
                .iter()
                .any(|i| i.starts_with("LeanRustGen.Obligation") || i.starts_with("Proofs"))
        };
        let names = |blocks: &[&Block]| -> BTreeSet<String> {
            blocks
                .iter()
                .map(|b| self.c.builder.name(&b.path))
                .collect()
        };
        let early: Vec<&Block> = missing.iter().filter(|b| !late(b)).copied().collect();
        names(if early.is_empty() { &missing } else { &early })
    }

    /// The command of Charon for `models` that writes `llbc`.
    fn charon_command(
        &self,
        llbc: &Path,
        models: &[&ModelFn],
        metadata: &Metadata,
    ) -> Result<Command, Error> {
        let items = &self.c.items;
        let mut cmd = Command::new(tool("CHARON", "charon"));
        cmd.args(["cargo", "--preset=aeneas"])
            .arg(format!("--dest-file={}", llbc.display()));
        for f in models {
            cmd.arg("--start-from").arg(self.start_from(f));
        }
        for o in &items.opaque {
            let (start, opaque) = self.opaque(o)?;
            cmd.arg("--start-from").arg(start);
            cmd.arg("--opaque").arg(opaque);
        }
        cmd.env(EXTRACTING, "1")
            .env("CARGO_TARGET_DIR", &metadata.target)
            .env("CARGO_PROFILE_DEV_OVERFLOW_CHECKS", "true")
            .env("CARGO_PROFILE_DEV_DEBUG_ASSERTIONS", "true")
            .current_dir(&self.c.dir);
        Ok(cmd)
    }

    /// Runs Charon for `models`; the blocks without code whose callers it did not compile, or the
    /// functions that it does not find.
    fn charon(
        &self,
        llbc: &Path,
        models: &[&ModelFn],
        metadata: &Metadata,
    ) -> Result<Result<BTreeSet<String>, BTreeMap<String, String>>, Error> {
        let items = &self.c.items;
        let mut version = Command::new(tool("CHARON", "charon"));
        let (_, version) = output(version.arg("version"), "charon version")?;
        let version = version.split_whitespace().next().unwrap_or("");
        if version != CHARON_VERSION {
            return Err(Error::environment(format!(
                "charon is {version}; this leanfran needs the Charon {CHARON_VERSION} of Aeneas {AENEAS_REV}"
            )));
        }
        let mut cmd = self.charon_command(llbc, models, metadata)?;
        cmd.arg("--");
        if metadata.library {
            cmd.arg("--lib");
        }
        message(format!(
            "charon cargo --preset=aeneas ({}: {} functions, {} opaque)",
            self.c.ident,
            models.len(),
            items.opaque.len()
        ));
        let (out, text) = output(&mut cmd, "charon")?;
        if out.status.success() {
            return Ok(Ok(BTreeSet::new()));
        }
        let unknown: BTreeMap<String, String> = models
            .iter()
            .filter(|f| text.contains(&format!("item path `{}`", self.start_from(f))))
            .map(|f| {
                let reason = "Charon does not find the function in the compiled crate";
                (f.rust.clone(), reason.to_string())
            })
            .collect();
        if !unknown.is_empty() {
            return Ok(Err(unknown));
        }
        let missing = self.missing();
        if missing.is_empty() {
            let text = gen::located_errors(&text, |file| self.shown(file));
            return Err(Error::content("charon cargo failed").with_output(text));
        }
        cmd.arg("--message-format=json");
        let cmd = RefCell::new(cmd);
        Copy::new(self.c, missing, metadata, self.dir.join("crate"))?.compile(|dir| {
            let (out, _) = output(cmd.borrow_mut().current_dir(dir), "charon")?;
            let lines = String::from_utf8_lossy(&out.stdout).into_owned();
            Ok((!out.status.success()).then_some(lines))
        })?;
        Ok(Ok(self.next()))
    }

    /// Runs Aeneas with the output in `LeanRustGen/Model/<crate>` of `dir`.
    fn run_aeneas(&self, llbc: &Path, dir: &Path) -> Result<(Output, String), Error> {
        let ident = &self.c.ident;
        let sub = format!("LeanRustGen/Model/{ident}");
        let mut cmd = Command::new(tool("AENEAS", "aeneas"));
        cmd.args(["-backend", "lean"])
            .arg(llbc)
            .arg("-dest")
            .arg(dir)
            .args(["-subdir", &sub, "-split-files", "-namespace", ident])
            .arg("-loops-to-rec");
        output(&mut cmd, "aeneas")
    }

    /// The declarations that differ between `target`, which has 64 bits, and [`NARROW`]: what rustc
    /// computes from the size of `usize` has the value of one of them in the output of Aeneas.
    /// Those that Aeneas does not write for both are among them.
    fn widths(&self, models: &[&ModelFn], all: &Aeneas) -> Result<BTreeSet<String>, Error> {
        let target = all.llbc.target.as_str();
        let metadata = Metadata::read(&self.c.dir)?;
        let dir = self.dir.join("widths");
        fs::create_dir_all(&dir)?;
        let llbc = dir.join("widths.llbc");
        let mut cmd = self.charon_command(&llbc, models, &metadata)?;
        cmd.arg(format!("--targets={target},{NARROW}")).arg("--");
        if metadata.library {
            cmd.arg("--lib");
        }
        message(format!(
            "charon cargo --preset=aeneas --targets={target},{NARROW}"
        ));
        let (out, text) = output(&mut cmd, "charon")?;
        if !out.status.success() {
            return Err(Error::content(format!(
                "charon cargo failed for {NARROW}, with which leanfran finds the functions that depend on the size of usize"
            ))
            .with_output(text));
        }
        let (_, text) = self.run_aeneas(&llbc, &dir)?;
        let files = dir.join("LeanRustGen/Model").join(&self.c.ident);
        let read = |name: &str| fs::read_to_string(files.join(name)).unwrap_or_default();
        let (funs, types) = (read("Funs.lean"), read("Types.lean"));
        if funs.is_empty() && types.is_empty() {
            return Err(Error::content("aeneas failed").with_output(text));
        }
        let mut decls = gen::parse_aeneas(&funs);
        decls.extend(gen::parse_aeneas(&types));
        Ok(gen::differing(&decls, [target, NARROW], &all.decls))
    }

    /// The path, relative to the root, of a file of a diagnostic of rustc.
    fn shown(&self, file: &str) -> String {
        if self.root.join(file).is_file() || !self.c.dir.join(file).is_file() {
            file.to_string()
        } else {
            format!("{}{file}", self.c.prefix)
        }
    }

    /// Runs Charon and Aeneas for `models` and the opaque functions.
    fn run(&self, models: &[&ModelFn]) -> Result<Run, Error> {
        let ident = &self.c.ident;
        if self.dir.exists() {
            fs::remove_dir_all(&self.dir)?;
        }
        fs::create_dir_all(&self.dir)?;
        if models.is_empty() && self.c.items.opaque.is_empty() {
            return Ok(Run::Translated(Box::new(Aeneas::empty())));
        }
        let path = self.dir.join(format!("{ident}.llbc"));
        let metadata = Metadata::read(&self.c.dir)?;
        let without = match self.charon(&path, models, &metadata)? {
            Ok(without) => without,
            Err(unknown) => return Ok(Run::Stopped(unknown)),
        };
        let llbc = Llbc::read(&path)?;
        if !llbc.overflow_checks {
            return Err(Error::content(
                "the flags of rustc turn off the checks of overflow, which the models of the functions have: remove -C overflow-checks from the flags of the crate",
            ));
        }
        message(format!("aeneas -backend lean ({ident})"));
        let sub = format!("LeanRustGen/Model/{ident}");
        let (out, text) = self.run_aeneas(&path, &self.dir)?;
        let errors = gen::aeneas_errors(&text);
        let mut files = BTreeMap::new();
        if let Ok(entries) = fs::read_dir(self.dir.join(&sub)) {
            for e in entries {
                let path = e?.path();
                if let Some(stem) = path.file_stem().and_then(|s| s.to_str()) {
                    files.insert(stem.to_string(), fs::read_to_string(&path)?);
                }
            }
        }
        if files.is_empty() || (!out.status.success() && errors.is_empty()) {
            return Ok(Run::Failed(
                Error::content("aeneas failed").with_output(text),
            ));
        }
        let parse = |text: Option<&String>| gen::parse_aeneas(text.map_or("", String::as_str));
        let externals = parse(files.get("FunsExternal_Template"));
        let of_crate = |decls: Vec<AeneasDecl>| {
            let path = format!("{ident}::");
            decls
                .into_iter()
                .filter(move |d| d.rust.as_deref().is_some_and(|r| r.contains(&path)))
        };
        let mut named: Vec<AeneasDecl> = of_crate(externals.clone()).collect();
        for name in ["Funs", "Types"] {
            named.extend(of_crate(parse(files.get(name))));
        }
        if let Some(text) = files.get_mut("Funs") {
            let full = gen::with_full_names(text, &named, ident);
            *text = gen::with_aeneas_std(&full);
        }
        let mut decls = parse(files.get("Funs"));
        decls.extend(parse(files.get("Types")));
        let out = Aeneas {
            named,
            decls,
            llbc,
            conditions: Conditions::read(self.c)?,
            widths: BTreeSet::new(),
            externals,
            errors,
            files,
            without,
        };
        if !out.decls.iter().any(|d| out.stopped(d).is_some()) {
            let unreported =
                !out.errors.is_empty() && models.iter().all(|f| self.decl(f, &out).is_ok());
            return Ok(if unreported {
                Run::Failed(Error::content("aeneas reported errors").with_output(text))
            } else {
                Run::Translated(Box::new(out))
            });
        }
        let stopped: BTreeMap<String, String> = models
            .iter()
            .filter_map(|f| {
                let root = out.decls.iter().find(|d| self.is(d, f))?;
                let reached = gen::reachable(&out.decls, &root.lean).into_iter();
                let own = std::iter::once(root);
                let (d, e) = own
                    .chain(reached)
                    .find_map(|d| out.stopped(d).map(|e| (d, e)))?;
                Some((f.rust.clone(), self.cannot(f, Some(d), Some(e))))
            })
            .collect();
        Ok(if stopped.is_empty() {
            Run::Failed(Error::content("aeneas reported errors").with_output(text))
        } else {
            Run::Stopped(stopped)
        })
    }

    /// The functions of `models` that stop Charon or Aeneas also without the others.
    fn failing(&self, models: &[&ModelFn]) -> Result<BTreeMap<String, String>, Error> {
        let found = match self.run(models)? {
            Run::Translated(_) => BTreeMap::new(),
            Run::Stopped(found) => found,
            Run::Failed(e) if models.len() == 1 => {
                let text = e.to_string();
                let reason = text.lines().find(|l| !l.trim().is_empty());
                let reason = reason.unwrap_or("Aeneas stopped").trim().to_string();
                BTreeMap::from([(models[0].rust.clone(), reason)])
            }
            Run::Failed(_) => {
                let (a, b) = models.split_at(models.len() / 2);
                let mut found = self.failing(a)?;
                found.extend(self.failing(b)?);
                found
            }
        };
        Ok(found)
    }

    /// The output of Aeneas for the functions that it can translate together, and why the others
    /// are not among them.
    fn aeneas(&self) -> Result<(Aeneas, BTreeMap<String, String>), Error> {
        let mut failed = BTreeMap::new();
        loop {
            let models = self.c.items.models.iter();
            let models: Vec<&ModelFn> = models.filter(|f| !failed.contains_key(&f.rust)).collect();
            match self.run(&models)? {
                Run::Translated(mut out) => {
                    if out.without.is_empty() && !out.decls.is_empty() {
                        out.widths = self.widths(&models, &out)?;
                    }
                    return Ok((*out, failed));
                }
                Run::Stopped(found) => failed.extend(found),
                Run::Failed(e) => {
                    if models.is_empty() || !matches!(self.run(&[])?, Run::Translated(_)) {
                        return Err(e);
                    }
                    let found = self.failing(&models)?;
                    if found.is_empty() {
                        return Err(e);
                    }
                    failed.extend(found);
                }
            }
        }
    }

    fn is(&self, d: &AeneasDecl, f: &ModelFn) -> bool {
        d.loop_index.is_none() && self.unit(d).as_deref() == Some(f.rust.as_str())
    }

    fn unit(&self, d: &AeneasDecl) -> Option<String> {
        gen::aeneas_unit(d.rust.as_deref()?, &self.c.ident)
    }

    /// The definition of `f`, when Aeneas translated it and what it calls.
    fn decl<'d>(&self, f: &ModelFn, out: &'d Aeneas) -> Result<&'d AeneasDecl, SourceError> {
        if !f.sig.generics.is_empty() && f.attr.instances.is_empty() {
            return Err(f.error(
                "the function is generic: give the types of its tests with `instances = [..]`",
            ));
        }
        let Some(decl) = out.decls.iter().find(|d| self.is(d, f)) else {
            if out.externals.iter().any(|d| self.is(d, f)) {
                return Err(f.error("the function is modelled and opaque"));
            }
            return Err(f.error(self.reason(f, None, out)));
        };
        let reached = gen::reachable(&out.decls, &decl.lean);
        if let Some(d) = reached.iter().find(|d| gen::untranslated(d)) {
            return Err(f.error(self.reason(f, Some(d), out)));
        }
        Ok(decl)
    }

    /// Why `f` has no model although Aeneas translated it to `decl`.
    fn faithful(&self, f: &ModelFn, decl: &AeneasDecl, out: &Aeneas) -> Result<(), SourceError> {
        let models = self.c.items.models.iter().filter(|m| m.rust == f.rust);
        let decls = out.decls.iter().filter(|d| self.is(d, f));
        if models.count() > 1 || decls.count() > 1 {
            return Err(f.error(
                "the crate has several methods of the type, the trait and the name of the function",
            ));
        }
        let elsewhere = decl
            .source
            .as_ref()
            .filter(|(file, _, _)| *file != f.file && !file.ends_with(&format!("/{}", f.file)));
        if let (Some((file, _, _)), None) = (elsewhere, &decl.expansion) {
            return Err(f.error(format!(
                "Charon finds the function of the name in {file}: rename one"
            )));
        }
        let reached = gen::reachable(&out.decls, &decl.lean);
        for d in &reached {
            let modelled = |m: &ModelFn| self.is(d, m);
            let name = gen::name_of_aeneas(&d.lean);
            if let Some(m) = self.c.items.models.iter().find(|m| modelled(m)) {
                match name {
                    Some(name) if m.rust == f.rust => {
                        return Err(f.error(format!(
                            "the function has the name of {name} of Aeneas: rename it"
                        )));
                    }
                    Some(_) => {
                        let id = self.c.id(&m.rust);
                        return Err(f.error(format!("calls {id}, which is unextracted")));
                    }
                    None => {}
                }
            }
        }
        let Some((d, reason)) = self.unfaithful(&reached, out) else {
            return Ok(());
        };
        let unit = self.unit(d).filter(|unit| *unit != f.rust);
        Err(f.error(match unit {
            Some(unit) if self.c.items.models.iter().any(|m| m.rust == unit) => {
                format!("calls {}, which is unextracted", self.c.id(&unit))
            }
            Some(unit) => format!("{}: {reason}", self.c.id(&unit)),
            None => reason,
        }))
    }

    /// The declaration of the model whose Rust code may return something else, and why.
    fn unfaithful<'d>(
        &self,
        reached: &[&'d AeneasDecl],
        out: &Aeneas,
    ) -> Option<(&'d AeneasDecl, String)> {
        let written = |name: &str, second: bool| {
            out.llbc.written.iter().any(|w| {
                w.trait_name == name
                    && (w.second || !second)
                    && reached.iter().any(|d| d.source.as_ref() == Some(&w.place))
            })
        };
        let written = gen::Handwritten {
            clone: written("Clone", false),
            clone_from: written("Clone", true),
            eq: written("PartialEq", false),
            ne: written("PartialEq", true),
        };
        reached.iter().find_map(|d| {
            let places = || d.source.iter().chain(&d.expansion);
            let dropped = out.llbc.drops.iter();
            let reason = if out.widths.contains(&d.lean) {
                Some("the function depends on the size of usize in the compiler".to_string())
            } else if let Some((_, t)) = dropped
                .into_iter()
                .find(|(place, _)| d.source.as_ref() == Some(place))
            {
                Some(format!("the model does not run the Drop of {t}"))
            } else {
                let expansion = d.source.as_ref().zip(d.expansion.as_ref());
                places()
                    .find_map(|p| out.conditions.reason(p))
                    .or_else(|| expansion.and_then(|(s, c)| out.conditions.expansion(s, c)))
                    .or_else(|| {
                        let own = d.source.as_ref().filter(|_| self.unit(d).is_some());
                        out.conditions.elsewhere(own?)
                    })
                    .or_else(|| gen::unfaithful(d, &written))
                    .or_else(|| {
                        let name = gen::captured(&out.named, d)?;
                        Some(format!("the model takes {name} for a name of Aeneas or of another module: rename it"))
                    })
            };
            reason.map(|r| (*d, r))
        })
    }

    /// Why Aeneas did not translate `f`, or the declaration `d` that it depends on.
    fn reason(&self, f: &ModelFn, d: Option<&AeneasDecl>, out: &Aeneas) -> String {
        let of = |e: &&AeneasError| match (&e.source, d.and_then(|d| d.source.as_ref())) {
            (Some((file, at)), Some((decl, start, end))) => {
                file == decl && start <= at && at <= end
            }
            (Some((file, at)), None) => file.ends_with(&f.file) && at.0 >= f.line,
            _ => false,
        };
        self.cannot(f, d, out.errors.iter().find(of))
    }

    /// The reason for the error `e` of the declaration `d` that `f` depends on.
    fn cannot(&self, f: &ModelFn, d: Option<&AeneasDecl>, e: Option<&AeneasError>) -> String {
        let mut text = match d.and_then(|d| self.unit(d)) {
            Some(unit) if unit != f.rust => {
                let id = self.c.id(&unit);
                if self.c.items.models.iter().any(|m| m.rust == unit) {
                    return format!("calls {id}, which is unextracted");
                }
                format!("Aeneas cannot translate {id}")
            }
            _ => "Aeneas cannot translate the function".to_string(),
        };
        if let Some(e) = e {
            let _ = write!(text, ": {}", e.message);
        }
        text
    }

    /// The modules of the model: the output of Aeneas, with the definitions of the project for what
    /// it does not translate.
    fn model(&self, out: &Aeneas) -> Vec<Module> {
        let ident = &self.c.ident;
        let ids: Vec<String> = self
            .c
            .items
            .models
            .iter()
            .map(|f| self.c.id(&f.rust))
            .collect();
        let mut modules = Vec::new();
        for (template, name, user) in gen::EXTERNALS {
            let module = format!("LeanRustGen.Model.{ident}.{name}");
            let text = match out.files.get(template) {
                None if name == "FunsExternal" => "module\npublic import Aeneas\n".to_string(),
                None => continue,
                Some(text) => {
                    let file = Path::new("lean").join(gen::module_path(user));
                    if self.root.join(&file).is_file() {
                        format!("module\npublic import {user}\n")
                    } else {
                        let from = self.dir.join("LeanRustGen/Model").join(ident);
                        let from = from.join(format!("{template}.lean"));
                        message(format!(
                            "{} does not exist, so the model of {ident} has axioms for what Aeneas does not translate: copy {} and replace its axioms by definitions",
                            file.display(),
                            from.strip_prefix(self.root).unwrap_or(&from).display()
                        ));
                        text.clone()
                    }
                }
            };
            modules.push(Module::new(
                module,
                format!("{}{text}", gen::lean_header()),
                ids.clone(),
            ));
        }
        let needs: Vec<(String, BTreeSet<&str>)> = self
            .c
            .items
            .models
            .iter()
            .filter_map(|f| {
                let decl = out.decls.iter().find(|d| self.is(d, f))?;
                let reached = gen::reachable(&out.decls, &decl.lean);
                let names = reached.iter().map(|d| d.lean.as_str());
                Some((self.c.id(&f.rust), names.collect()))
            })
            .collect();
        for name in ["Types", "Funs"] {
            let Some(text) = out.files.get(name) else {
                continue;
            };
            let (header, parts, tail) = gen::parts(text);
            let mut module = Module::new(
                format!("LeanRustGen.Model.{ident}.{name}"),
                header,
                ids.clone(),
            );
            module.parts = parts
                .into_iter()
                .map(|text| {
                    let decls = gen::parse_aeneas(&text);
                    let functions = needs
                        .iter()
                        .filter(|(_, names)| decls.iter().any(|d| names.contains(d.lean.as_str())))
                        .map(|(id, _)| id.clone())
                        .collect();
                    Part { text, functions }
                })
                .collect();
            module.tail = tail;
            modules.push(module);
        }
        let order = ["TypesExternal", "Types", "FunsExternal", "Funs"];
        modules.sort_by_key(|m| {
            order
                .iter()
                .position(|n| m.name.ends_with(&format!(".{n}")))
        });
        modules
    }

    /// The Rust path of the type and the trait of a method, from the generated code.
    fn rust_extern(&self, f: &ModelFn, types: &[String]) -> String {
        let p = |segs: &Option<Vec<String>>| {
            segs.as_ref()
                .map(|s| module_path_string(&self.resolve(&f.module, s)))
        };
        let (s, t) = (p(&f.self_path), p(&f.trait_path));
        gen::rust_extern(f, s.as_deref(), t.as_deref(), types)
    }

    /// The spec in Lean, or an error at the function.
    fn resolve_spec(
        &self,
        f: &ModelFn,
        spec: &SpecRef,
    ) -> Result<Result<Resolved, Pending>, SourceError> {
        let c = self.c;
        let p = match spec {
            SpecRef::Lean(s) => {
                return Ok(Ok(Resolved {
                    lean: s.clone(),
                    boolean: false,
                    source: String::new(),
                    hash: String::new(),
                    import: None,
                    type_params: Vec::new(),
                    instances: Vec::new(),
                }))
            }
            SpecRef::Path(p) => p,
        };
        let shown = path_string(p);
        let Some(path) = c.spec_path(f, p) else {
            return Err(f.error(format!("`{shown}` is not a function")));
        };
        let (source, hash) = c.spec_source(f, spec).unwrap_or_default();
        let resolved = |e: &Exported, import: Option<String>| Resolved {
            lean: e.lean.clone(),
            boolean: true,
            source,
            hash,
            import,
            type_params: e.type_params.clone(),
            instances: e.instances.clone(),
        };
        match path {
            SpecPath::Block(i, name) => {
                let file = c.builder.cache_dir().join(format!("{}.rs", c.keys[i]));
                let Some(fns) = exported_fns(&file) else {
                    return Ok(Err(Pending(c.builder.name(&c.blocks[i].path))));
                };
                match fns.iter().find(|(n, _)| *n == name) {
                    Some((_, e)) => Ok(Ok(resolved(
                        e,
                        Some(c.blocks[i].lean_module(&c.ident)),
                    ))),
                    None => Err(f.error(format!(
                        "`{shown}` is not a public function of the lean! block {}",
                        c.builder.name(&c.blocks[i].path)
                    ))),
                }
            }
            SpecPath::Unit(unit) => match c.items.exported.get(&unit) {
                Some((e, file)) => Ok(Ok(resolved(e, generated_module(&c.dir.join(file))))),
                None => Err(f.error(format!(
                    "`{shown}` ({unit}) is not a public function generated from Lean (by a lean! block or `leanfran generate`)"
                ))),
            },
        }
    }

    fn resolve_fn(&self, f: &ModelFn) -> Result<ResolvedFn, SourceError> {
        let mut out = ResolvedFn {
            requires: None,
            obligations: Vec::new(),
            pending: BTreeSet::new(),
        };
        if let Some(spec) = &f.attr.requires {
            match self.resolve_spec(f, spec)? {
                Ok(r) => out.requires = Some(r),
                Err(Pending(block)) => {
                    out.pending.insert(block);
                    return Ok(out);
                }
            }
        }
        for (label, spec) in f.attr.obligations() {
            match self.resolve_spec(f, spec)? {
                Ok(r) => out.obligations.push((label, r)),
                Err(Pending(block)) => {
                    out.pending.insert(block);
                }
            }
        }
        Ok(out)
    }

    /// The `@[csimp]` replacements of the `refines` of `f`, by the label whose proof allows them.
    fn csimp(&self, f: &ModelFn, r: &ResolvedFn) -> Result<Vec<Value>, SourceError> {
        if r.requires.is_some() {
            return Ok(Vec::new());
        }
        let refines = r.obligations.iter().find(|(l, _)| l == "refines");
        let Some((_, spec)) = refines.filter(|(_, s)| s.boolean) else {
            return Ok(Vec::new());
        };
        let mut cases: Vec<(String, Vec<String>)> = Vec::new();
        if f.sig.generics.is_empty() {
            cases.push(("refines".into(), Vec::new()));
        }
        for inst in &f.attr.instances {
            let types = instance_types(f, inst);
            if f.attr.per_instance() {
                cases.push((format!("refines.{}", instance_name(inst)), types));
            } else if modelled_by_library(f, &types) {
                cases.push(("refines".into(), types));
            }
        }
        let mut out = Vec::new();
        for (label, types) in cases {
            let s = instance_spec(spec, &types, f)?;
            out.push(json!({
                "label": label,
                "spec": s.lean.trim_start_matches("_root_."),
                "extern": format!("{} in {}", self.rust_extern(f, &types), self.c.ident),
            }));
        }
        Ok(out)
    }
}

/// The spec in an obligation: a generated function by its name from the root, which the
/// namespaces the obligation module opens cannot capture.
fn to_spec(r: &Resolved) -> Spec {
    Spec {
        lean: if r.boolean {
            format!("_root_.{}", r.lean)
        } else {
            r.lean.clone()
        },
        boolean: r.boolean,
        named: Vec::new(),
    }
}

/// One obligation of a label: for a generic function, the one for every type (`generic`) or
/// the one of a type of `instances` (`per_instance`, with the suffix `.<type>`).
struct Case {
    suffix: String,
    parts: gen::GenericParts,
    spec: Spec,
    requires: Option<Spec>,
}

/// The spec `r` for the Rust types `types` of a polymorphic spec: its instantiation.
fn instance_spec(r: &Resolved, types: &[String], f: &ModelFn) -> Result<Spec, SourceError> {
    let mut s = to_spec(r);
    if r.instances.is_empty() || !r.boolean {
        return Ok(s);
    }
    let key = if types.len() == 1 {
        types[0].clone()
    } else {
        format!("({})", types.join(","))
    };
    let key = normalize_type(&key);
    match r.instances.iter().find(|(t, _)| normalize_type(t) == key) {
        Some((_, lean)) => {
            s.lean = format!("_root_.{lean}");
            Ok(s)
        }
        None => Err(f.error(format!(
            "the spec {} is not instantiated for `{key}`: add it to its `rust_instances`",
            r.lean
        ))),
    }
}

/// The polymorphic spec `r` applied to the type parameters `params` of the model.
fn generic_spec(r: &Resolved, params: &[String]) -> Spec {
    let mut s = to_spec(r);
    if r.boolean && !r.type_params.is_empty() && r.type_params.len() == params.len() {
        s.named = r
            .type_params
            .iter()
            .zip(params)
            .map(|(a, t)| format!("({a} := {t})"))
            .collect();
    }
    s
}

/// The obligations of `f` for the spec `r`.
fn cases(
    f: &ModelFn,
    binders: &[Binder],
    requires: Option<&Resolved>,
    r: &Resolved,
    instances_of_crate: &dyn Fn(&str, &str) -> Option<String>,
) -> Result<Vec<Case>, SourceError> {
    if f.sig.generics.is_empty() {
        return Ok(vec![Case {
            suffix: String::new(),
            parts: gen::GenericParts::default(),
            spec: to_spec(r),
            requires: requires.map(to_spec),
        }]);
    }
    let params: Vec<String> = binders
        .iter()
        .filter(|b| b.implicit && b.ty.starts_with("Type"))
        .map(|b| b.name.clone())
        .collect();
    if params.len() != f.sig.generics.len() {
        return Err(f.error(format!(
            "the model has {} type parameters, the Rust function {}",
            params.len(),
            f.sig.generics.len()
        )));
    }
    if !f.attr.per_instance() {
        let parts = gen::generic_parts(binders, &gen::lean_params(f)).map_err(|e| f.error(e))?;
        return Ok(vec![Case {
            suffix: String::new(),
            parts,
            spec: generic_spec(r, &params),
            requires: requires.map(|q| generic_spec(q, &params)),
        }]);
    }
    let mut out = Vec::new();
    for inst in &f.attr.instances {
        let types = instance_types(f, inst);
        if types.len() != params.len() {
            return Err(f.error(format!(
                "an instance of the function needs {} types",
                params.len()
            )));
        }
        let mut insts = Vec::new();
        let values = gen::lean_params(f);
        for b in binders
            .iter()
            .filter(|b| !b.implicit && !values.contains(&b.name))
        {
            let mut words = b.ty.split_whitespace();
            let (Some(head), Some(first)) = (words.next(), words.next()) else {
                continue;
            };
            let Some(i) = params.iter().position(|p| p == first) else {
                continue;
            };
            let rust = &types[i];
            let name = gen::library_instance(head, rust)
                .or_else(|| instances_of_crate(head, rust))
                .ok_or_else(|| {
                    f.error(format!(
                        "no instance of `{head}` for `{rust}` in Aeneas's library or the crate's model"
                    ))
                })?;
            insts.push(name);
        }
        out.push(Case {
            suffix: format!(".{}", instance_name(inst)),
            parts: gen::GenericParts {
                binders: String::new(),
                insts,
            },
            spec: instance_spec(r, &types, f)?,
            requires: requires.map(|q| instance_spec(q, &types, f)).transpose()?,
        });
    }
    Ok(out)
}

/// The Rust types of the type parameters of `f` in the instance `inst`.
fn instance_types(f: &ModelFn, inst: &syn::Type) -> Vec<String> {
    match inst {
        syn::Type::Tuple(t) if f.sig.generics.len() != 1 => t.elems.iter().map(type_text).collect(),
        t => vec![type_text(t)],
    }
}

/// The trait structures of Aeneas for the Rust traits of the law classes.
fn trait_struct(rust: &str) -> Option<&'static str> {
    Some(match rust {
        "PartialEq" => "core.cmp.PartialEq",
        "Eq" => "core.cmp.Eq",
        "PartialOrd" => "core.cmp.PartialOrd",
        "Ord" => "core.cmp.Ord",
        "Clone" => "core.clone.Clone",
        "Copy" => "core.marker.Copy",
        "Default" => "core.default.Default",
        _ => return None,
    })
}

/// `true` when every bound of `f` holds for `types` by an instance of Aeneas's library that
/// leanfran's `AeneasModel` proves to be a model: a generic proof applies to these types.
fn modelled_by_library(f: &ModelFn, types: &[String]) -> bool {
    f.sig.generics.iter().zip(types).all(|(p, t)| {
        p.bounds
            .iter()
            .all(|b| trait_struct(b).is_some_and(|s| gen::library_instance(s, t).is_some()))
    })
}

/// The translation of a crate.
struct Translation {
    modules: Vec<Module>,
    /// The names of the modules of the obligations.
    obligations: Vec<String>,
    functions: Vec<Value>,
    /// The blocks whose code the obligations need.
    blocked: BTreeSet<String>,
}

/// The obligations of a function.
struct Obligations {
    text: String,
    imports: BTreeSet<String>,
    laws: bool,
    specs: Vec<(String, Value)>,
    csimp: Vec<Value>,
    pending: BTreeSet<String>,
}

impl Translator<'_> {
    fn obligations(
        &self,
        f: &ModelFn,
        decl: &AeneasDecl,
        funs: &str,
    ) -> Result<Obligations, SourceError> {
        let ident = &self.c.ident;
        let lean = format!("{ident}.{}", decl.lean);
        let r = self.resolve_fn(f)?;
        let crate_instance = |head: &str, rust: &str| {
            gen::crate_instance(funs, head, rust).map(|n| format!("{ident}.{n}"))
        };
        let binders = gen::decl_binders(&decl.body);
        let mut out = Obligations {
            text: String::new(),
            imports: BTreeSet::new(),
            laws: false,
            specs: Vec::new(),
            csimp: self.csimp(f, &r)?,
            pending: r.pending.clone(),
        };
        let specs = r
            .requires
            .iter()
            .chain(r.obligations.iter().map(|(_, r)| r));
        out.imports.extend(specs.filter_map(|r| r.import.clone()));
        for (base, spec) in &r.obligations {
            for case in cases(f, &binders, r.requires.as_ref(), spec, &crate_instance)? {
                out.laws |= !case.parts.binders.is_empty();
                let label = format!("{base}{}", case.suffix);
                let stmt = gen::obligation_statement(
                    f,
                    &format!("_root_.{lean}"),
                    &label,
                    &case.spec,
                    case.requires.as_ref(),
                    &case.parts,
                );
                let lean_label: Vec<String> = label.split('.').map(gen::lean_ident).collect();
                let _ = writeln!(
                    out.text,
                    "/-- `{label}` of `{}`. -/\ndef {lean}.obligation.{} : Prop :=\n  {stmt}\n",
                    f.rust,
                    lean_label.join(".")
                );
                let recorded = json!({
                    "label": label,
                    "spec": case.spec.lean.trim_start_matches("_root_."),
                    "spec_block": spec.source,
                    "spec_hash": spec.hash,
                    "hash": hash(&format!("{stmt}\n{}", spec.hash)),
                });
                out.specs.push((label, recorded));
            }
        }
        out.specs.sort_by(|a, b| a.0.cmp(&b.0));
        Ok(out)
    }

    /// The units of the crate that the model of `f` depends on with their hashes, and the modelled
    /// functions among them.
    fn dependencies(
        &self,
        f: &ModelFn,
        decl: &AeneasDecl,
        out: &Aeneas,
    ) -> (Vec<Value>, Vec<String>) {
        let items = &self.c.items;
        let mut units = gen::reachable_units(&out.decls, &decl.lean, &self.c.ident);
        units.insert(f.rust.clone());
        let mut seen = BTreeSet::new();
        let mut hashes = Vec::new();
        let mut models = Vec::new();
        for u in units {
            let unit = if items.hashes.contains_key(&u) {
                u
            } else if let Some((module, rest)) = u.split_once("::<") {
                let ty = rest.split(" as ").next().unwrap_or("");
                format!("{module}::{ty}")
            } else {
                let outer = u.match_indices("::").map(|(i, _)| &u[..i]);
                let outer = outer.filter(|o| items.hashes.contains_key(*o)).last();
                match outer {
                    Some(outer) => outer.to_string(),
                    None => continue,
                }
            };
            let Some(h) = items.hashes.get(&unit) else {
                continue;
            };
            if !seen.insert(unit.clone()) {
                continue;
            }
            if unit != f.rust && items.models.iter().any(|m| m.rust == unit) {
                models.push(self.c.id(&unit));
            }
            hashes.push(json!({ "rust": self.c.id(&unit), "hash": h }));
        }
        let expanded = gen::reachable(&out.decls, &decl.lean);
        let expanded = expanded.iter().filter_map(|d| d.expansion.as_ref());
        for (file, _, _) in expanded {
            for unit in out.conditions.macro_items(file) {
                if let Some(h) = items.hashes.get(&unit) {
                    if seen.insert(unit.clone()) {
                        hashes.push(json!({ "rust": self.c.id(&unit), "hash": h }));
                    }
                }
            }
        }
        (hashes, models)
    }

    fn translation(&self) -> Result<Translation, Error> {
        let c = self.c;
        let ident = &c.ident;
        let (out, failed) = self.aeneas()?;
        let mut modules = self.model(&out);
        let funs = gen::model_module(ident);
        let open = "open Aeneas Aeneas.Std Result\n";
        let funs_text = out.files.get("Funs").cloned().unwrap_or_default();
        let mut functions = Vec::new();
        let mut aliases: BTreeMap<&[String], Vec<Part>> = BTreeMap::new();
        let mut externs: BTreeMap<&[String], Vec<Part>> = BTreeMap::new();
        let mut stated: BTreeMap<&[String], (BTreeSet<String>, Vec<Part>)> = BTreeMap::new();
        let mut blocked = BTreeSet::new();
        let mut laws = false;
        for f in &c.items.models {
            let id = c.id(&f.rust);
            let found = match failed.get(&f.rust) {
                Some(reason) => Err(f.error(reason)),
                None => self.decl(f, &out),
            };
            let result = found.and_then(|decl| {
                self.faithful(f, decl, &out)?;
                let loops = gen::loop_aliases(f, &out.decls, &decl.lean)?;
                Ok((decl, loops, self.obligations(f, decl, &funs_text)?))
            });
            let (decl, loops, obligations) = match result {
                Ok(found) => found,
                Err(e) => {
                    functions.push(json!({ "id": id, "model": "", "error": c.error(&e) }));
                    continue;
                }
            };
            let lean = format!("{ident}.{}", decl.lean);
            let (items, dependencies) = self.dependencies(f, decl, &out);
            functions.push(json!({
                "id": id,
                "model": lean,
                "dependencies": dependencies,
                "csimp": obligations.csimp,
                "data": {
                    "instances": f.attr.instances.iter().map(type_text).collect::<Vec<_>>(),
                    "items": items,
                    "specs": obligations.specs.into_iter().map(|(_, s)| s).collect::<Vec<_>>(),
                },
            }));
            let add = |parts: &mut Vec<Part>, text: String| {
                let functions = vec![id.clone()];
                parts.push(Part { text, functions });
            };
            if !loops.is_empty() {
                let mut text = String::new();
                for (labels, target) in loops {
                    let labels: Vec<String> = labels.iter().map(|l| gen::lean_ident(l)).collect();
                    let _ = writeln!(
                        text,
                        "@[reducible] def {lean}.{} := @_root_.{ident}.{target}",
                        labels.join(".")
                    );
                }
                add(aliases.entry(&f.module).or_default(), text);
            }
            let parts = externs.entry(&f.module).or_default();
            if f.sig.generics.is_empty() {
                let name = self.rust_extern(f, &[]);
                add(
                    parts,
                    format!(
                        "@[extern \"{name}\"]\nopaque {lean}.rs : type_of% @_root_.{lean} := @_root_.{lean}\n\n"
                    ),
                );
            }
            let entry = stated.entry(&f.module).or_default();
            entry.0.extend(obligations.imports);
            add(&mut entry.1, obligations.text);
            laws |= obligations.laws;
            blocked.extend(obligations.pending);
        }
        if blocked.is_empty() {
            blocked = out.without;
        }
        let header = format!("{}import {funs}\n", gen::lean_header());
        let mut names = Vec::new();
        for module in stated.keys() {
            names.push(gen::module_of("Obligation", ident, module));
        }
        let mut of = |prefix: &str, module: &[String], head: String, parts: Vec<Part>| {
            let name = gen::module_of(prefix, ident, module);
            let functions = parts.iter().flat_map(|p| p.functions.clone()).collect();
            let mut module = Module::new(name, head, functions);
            module.parts = parts;
            modules.push(module);
        };
        let aliased: BTreeSet<&[String]> = aliases.keys().copied().collect();
        for (module, parts) in aliases {
            of("Alias", module, format!("{header}{open}\n"), parts);
        }
        for (module, parts) in externs {
            of("Extern", module, format!("{header}{open}\n"), parts);
        }
        let blocks: Vec<_> = c
            .blocks
            .iter()
            .filter(|b| {
                !b.imports
                    .iter()
                    .any(|i| i.starts_with("LeanRustGen.Obligation") || i.starts_with("Proofs"))
            })
            .collect();
        for (module, (imports, parts)) in stated {
            let mut head = header.clone();
            if aliased.contains(module) {
                let _ = writeln!(head, "import {}", gen::module_of("Alias", ident, module));
            }
            if laws {
                let _ = writeln!(head, "import {}", gen::AENEAS_MODEL_MODULE);
            }
            let mut all: BTreeSet<String> = imports;
            all.extend(blocks.iter().map(|b| b.lean_module(ident)));
            for i in &all {
                let _ = writeln!(head, "import {i}");
            }
            head.push_str(open);
            let mut ns = vec![ident.clone()];
            ns.extend(module.iter().map(|m| gen::lean_ident(m)));
            let _ = writeln!(head, "open {}", ns.join("."));
            if !blocks.is_empty() {
                let spaces: Vec<&str> = blocks.iter().map(|b| b.name.as_str()).collect();
                let _ = writeln!(head, "open {}", spaces.join(" "));
            }
            of("Obligation", module, format!("{head}\n"), parts);
        }
        Ok(Translation {
            modules,
            obligations: names,
            functions,
            blocked,
        })
    }
}

pub fn translate(request: &Request) -> Result<Value, Error> {
    let crates = request.crates()?;
    let mut modules = Vec::new();
    if crates.iter().any(Crate::modelled) {
        let name = gen::AENEAS_STD_MODULE.to_string();
        modules.push(Module::new(name, gen::AENEAS_STD.to_string(), Vec::new()).json());
    }
    let mut functions = Vec::new();
    let mut blocked = BTreeSet::new();
    let mut aggregate = gen::lean_header();
    for c in crates.iter().filter(|c| c.modelled()) {
        let translator = Translator {
            c,
            dir: request
                .root()
                .join(".leanfran/rust/translate")
                .join(&c.ident),
            root: request.root(),
        };
        let translation = translator.translation()?;
        modules.extend(translation.modules.iter().map(Module::json));
        functions.extend(translation.functions);
        blocked.extend(translation.blocked);
        for module in translation.obligations {
            let _ = writeln!(aggregate, "import {module}");
        }
    }
    let aggregate = Module::new("LeanRustGen.All".to_string(), aggregate, Vec::new());
    Ok(json!({
        "format": 1,
        "modules": modules,
        "aggregates": [aggregate.json()],
        "functions": functions,
        "blocked": blocked,
    }))
}
