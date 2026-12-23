//! Build script support of leanfran.
//!
//! The `main` of the build script (`build.rs`):
//!
//! ```no_run
//! leanfran_build::Builder::new().compile().unwrap();
//! ```
//!
//! `leanfran --lang rust sync` checks the `lean!` blocks of `src/**/*.rs` with Lean and writes
//! their Rust modules to `.leanfran/rust/cache/`, with the key of the block as the file name.
//! [`Builder::compile`] copies the modules to `OUT_DIR`. It stops when the cache has no module of
//! a block, and runs neither Lean nor the compiler `leanfran`, unless `LEANFRAN_AUTO_SYNC=1` tells
//! it to run `leanfran --lang rust sync` for such a block.

pub mod model;
pub mod syntax;

use model::file_module;
use sha2::{Digest, Sha256};
use std::collections::HashMap;
use std::fmt;
use std::fs;
use std::path::{Path, PathBuf};
use syn::visit::Visit;
use syntax::{file_hash, normalize_path, LeanBlock};

/// Version of the generated code: the `leanfran --lang rust --generator-version` this crate works with.
pub const GENERATOR_VERSION: &str = "8";

/// The exit code of an error in the content of the crate.
pub const EXIT_CONTENT: u8 = 254;

/// The exit code of an error of the environment: a missing tool, another version, a failed read
/// or write.
pub const EXIT_ENVIRONMENT: u8 = 255;

/// An error for the user: the output of a child process or the diagnostics with the position in
/// a source file, and a message, which is displayed with the prefix `leanfran:`.
pub struct Error {
    code: u8,
    output: String,
    message: String,
}

impl Error {
    /// An error in the content of the crate.
    pub fn content(message: impl Into<String>) -> Self {
        Error {
            code: EXIT_CONTENT,
            output: String::new(),
            message: message.into(),
        }
    }

    /// An error of the environment.
    pub fn environment(message: impl Into<String>) -> Self {
        Error {
            code: EXIT_ENVIRONMENT,
            ..Error::content(message)
        }
    }

    /// Diagnostics `<file>:<line>:<column>: error: <message>`.
    pub fn diagnostics(lines: impl Into<String>) -> Self {
        Error::content("").with_output(lines)
    }

    /// The error with `output` before its message.
    pub fn with_output(mut self, output: impl Into<String>) -> Self {
        self.output = output.into();
        self
    }

    /// The exit code of a command that stops with this error.
    pub fn code(&self) -> u8 {
        self.code
    }
}

impl fmt::Display for Error {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        let output = self.output.trim_end();
        f.write_str(output)?;
        if self.message.is_empty() {
            return Ok(());
        }
        if !output.is_empty() {
            f.write_str("\n")?;
        }
        write!(f, "leanfran: {}", self.message)
    }
}

impl fmt::Debug for Error {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        fmt::Display::fmt(self, f)
    }
}

impl std::error::Error for Error {}

impl From<std::io::Error> for Error {
    fn from(e: std::io::Error) -> Self {
        Error::environment(e.to_string())
    }
}

/// A `lean!` block found in the crate.
#[derive(Debug, Clone)]
pub struct Block {
    /// Path of the Rust file relative to the crate root (`src/lib.rs`).
    pub file: String,
    /// [`syntax::file_hash`] of `file`.
    pub file_hash: String,
    /// Name of the Rust module (and of the Lean namespace).
    pub name: String,
    /// Rust module path of the block (`crate::geometry::shapes` as segments after `crate`).
    pub path: Vec<String>,
    pub imports: Vec<String>,
    /// The blocks this one uses, as module paths.
    pub uses: Vec<Vec<String>>,
    /// The Lean source as written (before removing the common indentation).
    pub source: String,
    /// Line of the Rust file where the source literal starts.
    pub line: usize,
    /// Column of that line where the text of the literal starts, after its opening quote.
    pub column: usize,
}

impl Block {
    /// `LeanRustGen.Embed.<crate>.h<file hash>.<name>`.
    pub fn lean_module(&self, crate_ident: &str) -> String {
        format!(
            "LeanRustGen.Embed.{crate_ident}.h{}.{}",
            self.file_hash, self.name
        )
    }

    /// Path of the Lean file in the Lean package.
    pub fn lean_file(&self, crate_ident: &str) -> PathBuf {
        Path::new("LeanRustGen")
            .join("Embed")
            .join(crate_ident)
            .join(format!("h{}", self.file_hash))
            .join(format!("{}.lean", self.name))
    }

    /// Path of the generated module below `OUT_DIR`.
    pub fn out_file(&self) -> PathBuf {
        Path::new("leanfran")
            .join(&self.file_hash)
            .join(format!("{}.rs", self.name))
    }
}

/// Configures and runs the build step.
pub struct Builder {
    manifest_dir: PathBuf,
    out_dir: PathBuf,
    crate_name: String,
    prefix: String,
}

impl Default for Builder {
    fn default() -> Self {
        Self::new()
    }
}

fn env_required(name: &str) -> PathBuf {
    match std::env::var_os(name) {
        Some(v) => PathBuf::from(v),
        None => panic!("leanfran: {name} is not set (run from a build script)"),
    }
}

impl Builder {
    /// A builder for the crate of the running build script (`CARGO_MANIFEST_DIR`, `OUT_DIR`,
    /// `CARGO_PKG_NAME`).
    pub fn new() -> Self {
        Builder {
            manifest_dir: env_required("CARGO_MANIFEST_DIR"),
            out_dir: env_required("OUT_DIR"),
            crate_name: std::env::var("CARGO_PKG_NAME")
                .expect("leanfran: CARGO_PKG_NAME is not set"),
            prefix: String::new(),
        }
    }

    /// A builder for an explicit crate directory, output directory and crate name.
    pub fn with_dirs(
        manifest_dir: impl Into<PathBuf>,
        out_dir: impl Into<PathBuf>,
        crate_name: impl Into<String>,
    ) -> Self {
        Builder {
            manifest_dir: manifest_dir.into(),
            out_dir: out_dir.into(),
            crate_name: crate_name.into(),
            prefix: String::new(),
        }
    }

    /// The builder with `prefix` (`crates/a/`) before the files of the crate in its errors.
    pub fn with_prefix(mut self, prefix: impl Into<String>) -> Self {
        self.prefix = prefix.into();
        self
    }

    pub fn crate_ident(&self) -> String {
        self.crate_name.replace('-', "_")
    }

    pub fn cache_dir(&self) -> PathBuf {
        self.manifest_dir
            .join(".leanfran")
            .join("rust")
            .join("cache")
    }

    /// The name of the block or function at the module path `path`: `<crate>::<path>`.
    pub fn name(&self, path: &[String]) -> String {
        format!("{}::{}", self.crate_ident(), path.join("::"))
    }

    /// Copies the Rust modules of the `lean!` blocks and of the models of the
    /// `#[leanfran::opaque]` functions from the cache to `OUT_DIR`.
    pub fn compile(&self) -> Result<(), Error> {
        std::thread::scope(|scope| {
            let worker = std::thread::Builder::new()
                .stack_size(32 << 20)
                .spawn_scoped(scope, || self.compile_on_worker())?;
            match worker.join() {
                Ok(result) => result,
                Err(panic) => std::panic::resume_unwind(panic),
            }
        })
    }

    fn compile_on_worker(&self) -> Result<(), Error> {
        println!("cargo:rerun-if-env-changed={EXTRACTING}");
        let mut items = model::CrateItems::default();
        let (blocks, files) = self.scan_blocks(Some(&mut items))?;
        for f in &files {
            println!("cargo:rerun-if-changed={}", f.display());
        }
        let src = self.manifest_dir.join("src");
        if src.is_dir() {
            println!("cargo:rerun-if-changed={}", src.display());
        }
        let cache = self.cache_dir();
        let ident = self.crate_ident();
        let keys = self.block_keys(&blocks)?;
        let mut outputs: Vec<Output> = Vec::new();
        for (b, key) in blocks.iter().zip(keys) {
            outputs.push(Output {
                name: self.name(&b.path),
                module: b.lean_module(&ident),
                key,
                file: b.out_file(),
            });
        }
        for o in items.opaque.iter().filter(|o| o.tested()) {
            outputs.push(Output {
                name: self.opaque_name(o),
                module: o.lean_module(&ident),
                key: self.opaque_key(o),
                file: o.out_file(),
            });
        }
        if self.auto_sync()
            && outputs.iter().any(|o| {
                !fs::read(o.cached(&cache)).is_ok_and(|bytes| has_current_generator(&bytes))
            })
        {
            self.sync()?;
        }
        if cache.is_dir() {
            println!("cargo:rerun-if-changed={}", cache.display());
        }
        for o in &outputs {
            self.copy(&cache, o)?;
        }
        Ok(())
    }

    /// `true` when `LEANFRAN_AUTO_SYNC=1` applies: not to a crate of a registry, which has no
    /// project of leanfran.
    fn auto_sync(&self) -> bool {
        !extracting()
            && std::env::var("LEANFRAN_AUTO_SYNC").as_deref() == Ok("1")
            && !self.manifest_dir.join("Cargo.toml.orig").is_file()
    }

    /// Runs `sync` for the blocks that do not import the model of the crate: the translation of
    /// the model compiles the crate, which would start this build script again.
    fn sync(&self) -> Result<(), Error> {
        let cli = std::env::var_os("LEANFRAN_CLI").filter(|c| !c.is_empty());
        let out = std::process::Command::new(cli.unwrap_or_else(|| "leanfran".into()))
            .args(["--lang", "rust", "sync", "--dir"])
            .arg(&self.manifest_dir)
            .env("LEANFRAN_AUTO_SYNC", "0")
            .env("LEANFRAN_SYNC_MODELS", "0")
            .output()
            .map_err(|_| {
                Error::environment(
                    "LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)",
                )
            })?;
        if out.status.success() {
            return Ok(());
        }
        let text = String::from_utf8_lossy(&out.stderr).into_owned();
        let message = format!(
            "`leanfran --lang rust sync --dir {}` failed ({})",
            self.manifest_dir.display(),
            out.status
        );
        Err(Error::content(message).with_output(text))
    }

    fn copy(&self, cache: &Path, o: &Output) -> Result<(), Error> {
        let cached = o.cached(cache);
        let to = self.out_dir.join(&o.file);
        if cached.is_file() {
            let bytes = fs::read(&cached)?;
            if has_current_generator(&bytes) {
                return write_if_changed(&to, &bytes);
            }
            if !extracting() {
                return Err(Error::content(format!(
                    "the Lean block {} is out of date; run 'leanfran --lang rust sync'",
                    o.name
                )));
            }
        } else if !extracting() {
            return Err(Error::content(format!(
                "the Lean block {} is out of date; run 'leanfran --lang rust sync'",
                o.name
            )));
        }
        match generated_from(cache, &o.module) {
            Some(previous) => write_if_changed(&to, &fs::read(previous)?),
            None if to.is_file() => Ok(fs::remove_file(&to)?),
            None => Ok(()),
        }
    }

    /// The name of the model of a `#[leanfran::opaque]` function among the blocks.
    pub fn opaque_name(&self, o: &model::OpaqueFn) -> String {
        format!(
            "{} [opaque]",
            o.unit.replacen("crate", &self.crate_ident(), 1)
        )
    }

    /// The cache key of the model of a `#[leanfran::opaque]` function.
    pub fn opaque_key(&self, o: &model::OpaqueFn) -> String {
        let mut h = Sha256::new();
        for part in [&self.crate_name, &o.file, &o.unit, "opaque"] {
            h.update(part.as_bytes());
            h.update([0]);
        }
        hex(h)
    }

    /// The modelled functions, opaque functions, `use`s and item hashes of `src/**/*.rs`.
    pub fn scan_items(&self) -> Result<model::CrateItems, Error> {
        let mut items = model::CrateItems::default();
        self.visit_rust_files(|rel, ast| {
            model::scan_file(rel, file_module(rel), ast, &mut items);
            Ok(())
        })?;
        items.finish();
        Ok(items)
    }

    fn visit_rust_files(
        &self,
        mut visit: impl FnMut(&str, &syn::File) -> Result<(), Error>,
    ) -> Result<Vec<PathBuf>, Error> {
        self.visit_source_files(|rel, _, ast| visit(rel, ast))
    }

    /// Visits `src/**/*.rs`: the path from the crate, the text and the syntax of each file.
    pub fn visit_source_files(
        &self,
        mut visit: impl FnMut(&str, &str, &syn::File) -> Result<(), Error>,
    ) -> Result<Vec<PathBuf>, Error> {
        let mut files = Vec::new();
        collect_rs(&self.manifest_dir.join("src"), &mut files)?;
        files.sort();
        for f in &files {
            let rel = normalize_path(f.strip_prefix(&self.manifest_dir).unwrap_or(f));
            let text = fs::read_to_string(f)?;
            let ast = syn::parse_file(&text).map_err(|e| {
                let at = e.span().start();
                Error::diagnostics(format!(
                    "{}{rel}:{}:{}: error: cannot parse the file: {e}",
                    self.prefix,
                    at.line,
                    at.column + 1
                ))
            })?;
            visit(&rel, &text, &ast)?;
        }
        Ok(files)
    }

    /// The `lean!` blocks of `src/**/*.rs` and the scanned files.
    pub fn scan(&self) -> Result<(Vec<Block>, Vec<PathBuf>), Error> {
        self.scan_blocks(None)
    }

    fn scan_blocks(
        &self,
        mut items: Option<&mut model::CrateItems>,
    ) -> Result<(Vec<Block>, Vec<PathBuf>), Error> {
        let mut blocks = Vec::new();
        let files = self.visit_rust_files(|rel, ast| {
            let module = file_module(rel);
            let mut v = Scanner {
                file: rel.to_owned(),
                prefix: self.prefix.clone(),
                hash: file_hash(rel),
                module: module.clone(),
                blocks: Vec::new(),
                error: None,
            };
            v.visit_file(ast);
            if let Some(e) = v.error {
                return Err(e);
            }
            blocks.extend(v.blocks);
            if let Some(items) = items.as_deref_mut() {
                model::scan_file(rel, module, ast, items);
            }
            Ok(())
        })?;
        let mut seen: HashMap<Vec<String>, &Block> = HashMap::new();
        for b in &blocks {
            if let Some(o) = seen.insert(b.path.clone(), b) {
                return Err(Error::content(format!(
                    "two lean! blocks define {} ({prefix}{} and {prefix}{})",
                    module_path_string(&b.path),
                    o.file,
                    b.file,
                    prefix = self.prefix
                )));
            }
        }
        Ok((blocks, files))
    }

    /// The cache key of every block: SHA-256 over the crate name, the file, the block name, the
    /// imports, the source and the keys of the used blocks.
    pub fn block_keys(&self, blocks: &[Block]) -> Result<Vec<String>, Error> {
        cache_keys(&self.crate_name, blocks, &self.prefix)
    }
}

struct Scanner {
    file: String,
    prefix: String,
    hash: String,
    module: Vec<String>,
    blocks: Vec<Block>,
    error: Option<Error>,
}

impl<'ast> Visit<'ast> for Scanner {
    fn visit_item_mod(&mut self, m: &'ast syn::ItemMod) {
        self.module.push(m.ident.to_string());
        syn::visit::visit_item_mod(self, m);
        self.module.pop();
    }

    fn visit_macro(&mut self, mac: &'ast syn::Macro) {
        let segs: Vec<String> = mac
            .path
            .segments
            .iter()
            .map(|s| s.ident.to_string())
            .collect();
        let is_lean = matches!(segs.as_slice(), [l] if l == "lean")
            || matches!(segs.as_slice(), [c, l] if c == "leanfran" && l == "lean");
        if !is_lean {
            syn::visit::visit_macro(self, mac);
            return;
        }
        match mac.parse_body::<LeanBlock>() {
            Ok(b) => {
                let name = b.name.to_string();
                let mut path = self.module.clone();
                path.push(name.clone());
                let uses = b
                    .uses
                    .iter()
                    .map(|p| resolve_path(&self.module, p))
                    .collect();
                self.blocks.push(Block {
                    file: self.file.clone(),
                    file_hash: self.hash.clone(),
                    name,
                    path,
                    imports: b.imports,
                    uses,
                    source: b.source.value(),
                    line: b.source.span().start().line,
                    column: b.source.span().start().column + opening(&b.source) + 1,
                });
            }
            Err(e) => {
                let at = e.span().start();
                self.error.get_or_insert(Error::diagnostics(format!(
                    "{}{}:{}:{}: error: invalid lean! block: {e}",
                    self.prefix,
                    self.file,
                    at.line,
                    at.column + 1
                )));
            }
        }
    }
}

/// The length of the opening quote of a literal (`r#"`).
fn opening(source: &syn::LitStr) -> usize {
    let text = source.token().to_string();
    text.find('"').map_or(0, |i| i + 1)
}

fn resolve_path(module: &[String], p: &syn::Path) -> Vec<String> {
    let segs: Vec<String> = p.segments.iter().map(|s| s.ident.to_string()).collect();
    let mut out: Vec<String> = Vec::new();
    let mut rest = segs.as_slice();
    match rest.first().map(String::as_str) {
        Some("crate") => rest = &rest[1..],
        Some("self") => {
            out = module.to_vec();
            rest = &rest[1..];
        }
        Some("super") => {
            out = module.to_vec();
            while rest.first().is_some_and(|s| s == "super") {
                out.pop();
                rest = &rest[1..];
            }
        }
        _ => out = module.to_vec(),
    }
    out.extend(rest.iter().cloned());
    out
}

pub fn module_path_string(path: &[String]) -> String {
    let mut s = String::from("crate");
    for p in path {
        s.push_str("::");
        s.push_str(p);
    }
    s
}

/// [`Builder::block_keys`] of the crate `crate_name`, with `prefix` before the files in the errors.
pub fn cache_keys(crate_name: &str, blocks: &[Block], prefix: &str) -> Result<Vec<String>, Error> {
    let keys = Keys {
        crate_name,
        prefix,
        blocks,
        index: blocks
            .iter()
            .enumerate()
            .map(|(i, b)| (b.path.as_slice(), i))
            .collect(),
    };
    let mut known = vec![None; blocks.len()];
    (0..blocks.len())
        .map(|i| keys.key(i, &mut known, &mut Vec::new()))
        .collect()
}

struct Keys<'a> {
    crate_name: &'a str,
    prefix: &'a str,
    blocks: &'a [Block],
    index: HashMap<&'a [String], usize>,
}

impl Keys<'_> {
    fn key(
        &self,
        i: usize,
        known: &mut [Option<String>],
        stack: &mut Vec<usize>,
    ) -> Result<String, Error> {
        if let Some(k) = &known[i] {
            return Ok(k.clone());
        }
        let b = &self.blocks[i];
        if stack.contains(&i) {
            return Err(Error::content(format!(
                "lean! blocks use each other in a cycle through {}",
                module_path_string(&b.path)
            )));
        }
        stack.push(i);
        let mut h = Sha256::new();
        for part in [self.crate_name, &b.file, &b.name] {
            h.update(part.as_bytes());
            h.update([0]);
        }
        for imp in &b.imports {
            h.update(imp.as_bytes());
            h.update([1]);
        }
        h.update([0]);
        h.update(b.source.as_bytes());
        h.update([0, 0]);
        for u in &b.uses {
            let Some(&j) = self.index.get(u.as_slice()) else {
                return Err(Error::content(format!(
                    "{}{}: `uses` names {}, which is not a lean! block of this crate",
                    self.prefix,
                    b.file,
                    module_path_string(u)
                )));
            };
            h.update(self.key(j, known, stack)?.as_bytes());
            h.update([1]);
        }
        stack.pop();
        let k = hex(h);
        known[i] = Some(k.clone());
        Ok(k)
    }
}

fn hex(h: Sha256) -> String {
    h.finalize().iter().map(|b| format!("{b:02x}")).collect()
}

fn write_if_changed(path: &Path, content: &[u8]) -> Result<(), Error> {
    if fs::read(path).ok().as_deref() == Some(content) {
        return Ok(());
    }
    if let Some(dir) = path.parent() {
        fs::create_dir_all(dir)?;
    }
    fs::write(path, content)?;
    Ok(())
}

fn collect_rs(dir: &Path, out: &mut Vec<PathBuf>) -> Result<(), Error> {
    if !dir.is_dir() {
        return Ok(());
    }
    for e in fs::read_dir(dir)? {
        let p = e?.path();
        if p.is_dir() {
            collect_rs(&p, out)?;
        } else if p.extension().is_some_and(|x| x == "rs") {
            out.push(p);
        }
    }
    Ok(())
}

/// A file of the cache and its copy in `OUT_DIR`.
struct Output {
    name: String,
    module: String,
    key: String,
    file: PathBuf,
}

impl Output {
    fn cached(&self, cache: &Path) -> PathBuf {
        cache.join(format!("{}.rs", self.key))
    }
}

/// `1` while `cargo leanfran translate` runs Charon, which compiles the crate before its blocks
/// that import the model are generated.
pub const EXTRACTING: &str = "LEANFRAN_EXTRACTING";

pub fn extracting() -> bool {
    std::env::var(EXTRACTING).as_deref() == Ok("1")
}

fn has_current_generator(content: &[u8]) -> bool {
    let prefix =
        format!("// Code generated by leanfran --lang rust (generator {GENERATOR_VERSION})");
    let first = content.split(|&b| b == b'\n').next().unwrap_or(b"");
    let first = first.strip_suffix(b"\r").unwrap_or(first);
    first.starts_with(prefix.as_bytes()) && first.ends_with(b". DO NOT EDIT.")
}

/// The file of `cache` that was generated from the Lean module `module`.
fn generated_from(cache: &Path, module: &str) -> Option<PathBuf> {
    let prefix =
        format!("// Code generated by leanfran --lang rust (generator {GENERATOR_VERSION})");
    let header = format!(" from {module}. DO NOT EDIT.");
    let files = fs::read_dir(cache).ok()?.flatten().map(|e| e.path());
    let mut found: Vec<PathBuf> = files
        .filter(|p| {
            fs::read_to_string(p).is_ok_and(|t| {
                t.lines()
                    .next()
                    .is_some_and(|l| l.starts_with(&prefix) && l.ends_with(&header))
            })
        })
        .collect();
    found.sort();
    found.pop()
}
