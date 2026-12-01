//! `cargo leanfran`: verification of the `#[leanfran::model]` functions of a crate.
//!
//! - `init` creates the crate's Lean package `lean/` requiring Aeneas and fetches Mathlib's
//!   build cache.
//! - `extract` translates the modelled functions with Charon and Aeneas into
//!   `lean/LeanRustGen/Model/`, writes the loop aliases, the obligations and the Rust externs,
//!   and records the extracted items in the section `rust` of `leanfran.lock`.
//! - `check` builds the package, checks the proofs of the obligations, records their states and
//!   writes the `@[csimp]` replacements of the proved `refines`.
//! - `status` prints the states, or the section of the lockfile (`--output json`).
//!
//! `leanfran --lang rust sync` runs `scan`, which prints the `lean!` blocks of a project as JSON.

mod check;
mod cli;
mod extract;
mod scan;

use cli::{Parsed, Request, UNMET, USAGE_ERROR};
use leanfran_build::lock::{Function, Lock};
use leanfran_build::model::{CrateItems, ModelFn, SpecRef};
use leanfran_build::project::Project;
use leanfran_build::verify::{self, States};
use leanfran_build::{Block, Builder, Error, AENEAS_REV, LEAN_TOOLCHAIN};
use std::path::{Path, PathBuf};
use std::process::{Command, ExitCode};

/// The crate being verified.
pub struct Crate {
    pub dir: PathBuf,
    pub name: String,
    pub target_dir: PathBuf,
    pub project: Project,
}

impl Crate {
    pub fn ident(&self) -> String {
        self.name.replace('-', "_")
    }

    pub fn lean_dir(&self) -> PathBuf {
        self.dir.join("lean")
    }

    /// The directory of the files that a command writes for another tool. The crates of a
    /// workspace share the target directory.
    pub fn state_dir(&self) -> PathBuf {
        self.target_dir.join("leanfran").join(&self.name)
    }

    pub fn builder(&self) -> Builder {
        Builder::with_dirs(&self.dir, self.state_dir().join("out"), &self.name)
    }
}

pub fn tool(var: &str, default: &str) -> PathBuf {
    std::env::var_os(var)
        .map(PathBuf::from)
        .unwrap_or_else(|| PathBuf::from(default))
}

/// Prints a message or the progress to the standard error.
pub fn message(text: impl std::fmt::Display) {
    eprintln!("leanfran: {text}");
}

/// Runs `cmd`; the error has its output.
pub fn run(cmd: &mut Command, what: &str) -> Result<String, Error> {
    let out = cmd
        .output()
        .map_err(|e| Error::environment(format!("cannot run {what}: {e}")))?;
    let text = format!(
        "{}{}",
        String::from_utf8_lossy(&out.stdout),
        String::from_utf8_lossy(&out.stderr)
    );
    if !out.status.success() {
        return Err(Error::content(format!("{what} failed")).with_output(text));
    }
    Ok(String::from_utf8_lossy(&out.stdout).into_owned())
}

/// The name of the package of `manifest`, which the errors call `shown`.
pub fn package_name(manifest: &Path, shown: &str) -> Result<String, Error> {
    let text =
        std::fs::read_to_string(manifest).map_err(|e| Error::content(format!("{shown}: {e}")))?;
    let value: toml::Value =
        toml::from_str(&text).map_err(|e| Error::content(format!("{shown}: {e}")))?;
    value
        .get("package")
        .and_then(|p| p.get("name"))
        .and_then(|n| n.as_str())
        .map(str::to_string)
        .ok_or_else(|| Error::content(format!("{shown}: no package name")))
}

fn find_crate(opts: &Parsed) -> Result<Crate, Error> {
    let manifest = match opts.get("--manifest-path") {
        Some(p) => PathBuf::from(p),
        None => {
            let mut dir = std::env::current_dir()?;
            loop {
                let m = dir.join("Cargo.toml");
                if m.is_file()
                    && std::fs::read_to_string(&m)
                        .is_ok_and(|t| t.lines().any(|l| l.trim() == "[package]"))
                {
                    break m;
                }
                if !dir.pop() {
                    return Err(Error::content(
                        "no Cargo.toml with a [package] in the current directory or its parents",
                    ));
                }
            }
        }
    };
    let manifest = manifest
        .canonicalize()
        .map_err(|e| Error::content(format!("{}: {e}", manifest.display())))?;
    let name = package_name(&manifest, &manifest.display().to_string())?;
    let dir = manifest.parent().unwrap().to_path_buf();
    let meta = run(
        Command::new(tool("CARGO", "cargo"))
            .args([
                "metadata",
                "--no-deps",
                "--format-version",
                "1",
                "--manifest-path",
            ])
            .arg(&manifest),
        "cargo metadata",
    )?;
    let meta: serde_json::Value = serde_json::from_str(&meta)
        .map_err(|e| Error::environment(format!("cargo metadata: {e}")))?;
    let target_dir = meta
        .get("target_directory")
        .and_then(|t| t.as_str())
        .map(PathBuf::from)
        .unwrap_or_else(|| dir.join("target"));
    let project = Project::load(&dir)?;
    Ok(Crate {
        dir,
        name,
        target_dir,
        project,
    })
}

const STUB: &str = "module\n";

fn lakefile(c: &Crate, packages_dir: Option<&str>) -> String {
    let packages = packages_dir
        .map(|d| format!("packagesDir = \"{d}\"\n"))
        .unwrap_or_default();
    format!(
        "name = \"{}\"\ndefaultTargets = [\"LeanRustGen\", \"External\", \"ExternalTypes\", \"Proofs\"]\n{packages}\n\
         [[require]]\nname = \"aeneas\"\ngit = \"https://github.com/AeneasVerif/aeneas\"\nrev = \"{AENEAS_REV}\"\nsubDir = \"backends/lean\"\n\n\
         [[lean_lib]]\nname = \"LeanRustGen\"\nglobs = [\"LeanRustGen.+\"]\n\n\
         [[lean_lib]]\nname = \"External\"\n\n\
         [[lean_lib]]\nname = \"ExternalTypes\"\n\n\
         [[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n",
        c.ident()
    )
}

fn init(c: &Crate, opts: &Parsed) -> Result<(), Error> {
    let lean = c.lean_dir();
    std::fs::create_dir_all(lean.join("Proofs"))?;
    let lakefile_path = lean.join("lakefile.toml");
    match std::fs::read_to_string(&lakefile_path) {
        Ok(text) if text.contains("name = \"aeneas\"") => {
            message(format!(
                "{} requires Aeneas already",
                lakefile_path.display()
            ));
        }
        Ok(text) if text.contains("[[require]]") || lean.join("lakefile.lean").exists() => {
            return Err(Error::content(format!(
                "{} has other requirements; add `require aeneas` (rev {AENEAS_REV}, subDir backends/lean) and the libraries External, ExternalTypes and Proofs by hand",
                lakefile_path.display()
            )));
        }
        _ => {
            std::fs::write(&lakefile_path, lakefile(c, opts.get("--packages-dir")))?;
            message(format!("wrote {}", lakefile_path.display()));
        }
    }
    std::fs::write(lean.join("lean-toolchain"), format!("{LEAN_TOOLCHAIN}\n"))?;
    let gitignore = lean.join(".gitignore");
    if !gitignore.exists() {
        std::fs::write(&gitignore, "/.lake/\n")?;
    }
    for f in ["External.lean", "ExternalTypes.lean"] {
        let p = lean.join(f);
        if !p.exists() {
            std::fs::write(&p, STUB)?;
        }
    }
    if !opts.flag("--no-cache") {
        message("lake exe cache get (Mathlib's build cache)");
        let status = Command::new(tool("LAKE", "lake"))
            .args(["exe", "cache", "get"])
            .current_dir(&lean)
            .status()
            .map_err(|e| Error::environment(format!("cannot run lake: {e}")))?;
        if !status.success() {
            return Err(Error::environment("lake exe cache get failed (it needs elan's leanprover/lean4 toolchain and a C compiler)"));
        }
    }
    Ok(())
}

/// Checks that `lean/` is the package `init` creates.
pub fn check_package(c: &Crate) -> Result<(), Error> {
    let lean = c.lean_dir();
    let lakefile = std::fs::read_to_string(lean.join("lakefile.toml")).map_err(|_| {
        Error::content(format!(
            "{} has no lakefile.toml: run `cargo leanfran init`",
            lean.display()
        ))
    })?;
    for (needle, what) in [
        ("name = \"aeneas\"", "`require aeneas`"),
        (AENEAS_REV, &format!("the Aeneas rev {AENEAS_REV}") as &str),
        ("name = \"LeanRustGen\"", "`lean_lib LeanRustGen`"),
        ("name = \"Proofs\"", "`lean_lib Proofs`"),
    ] {
        if !lakefile.contains(needle) {
            return Err(Error::content(format!(
                "{}/lakefile.toml lacks {what} (see `cargo leanfran init`)",
                lean.display()
            )));
        }
    }
    let toolchain = std::fs::read_to_string(lean.join("lean-toolchain")).unwrap_or_default();
    if toolchain.trim() != LEAN_TOOLCHAIN {
        return Err(Error::environment(format!(
            "{}/lean-toolchain is `{}`; this leanfran needs `{LEAN_TOOLCHAIN}`",
            lean.display(),
            toolchain.trim()
        )));
    }
    Ok(())
}

/// A spec resolved to Lean.
#[derive(Debug, Clone)]
pub struct Resolved {
    pub lean: String,
    pub boolean: bool,
    /// The module path of the `lean!` block, or the unit name of the generated function.
    pub block: String,
    pub key: String,
    /// The Lean module defining the spec.
    pub import: Option<String>,
    /// The type parameters and the instantiations of a polymorphic spec (`rust_instances`).
    pub type_params: Vec<String>,
    pub instances: Vec<(String, String)>,
}

/// The `lean!` blocks of the crate with their keys and the Lean names of their public functions.
pub struct Specs {
    pub blocks: Vec<Block>,
    pub keys: Vec<String>,
    pub cache: PathBuf,
}

fn exported_fns(file: &Path) -> Option<Vec<(String, leanfran_build::model::Exported)>> {
    let text = std::fs::read_to_string(file).ok()?;
    let ast = syn::parse_file(&text).ok()?;
    let mut out = Vec::new();
    for item in &ast.items {
        let syn::Item::Fn(f) = item else { continue };
        for a in &f.attrs {
            if leanfran_build::model::is_attr(a, "exported") {
                if let Some(e) = leanfran_build::model::parse_exported(a) {
                    out.push((f.sig.ident.to_string(), e));
                }
            }
        }
    }
    Some(out)
}

fn generated_module(file: &Path) -> Option<String> {
    let text = std::fs::read_to_string(file).ok()?;
    let first = text.lines().next()?;
    let rest = first.split(" from ").nth(1)?;
    Some(rest.trim_end_matches(". DO NOT EDIT.").to_string())
}

impl Specs {
    /// The cached module of block `i`: the one of its key, or another generated from the same
    /// Lean module (the names of the public functions do not depend on the key).
    fn cached_file(&self, i: usize, module: &str) -> Option<PathBuf> {
        let exact = self.cache.join(format!("{}.rs", self.keys[i]));
        if exact.is_file() {
            return Some(exact);
        }
        let header = format!(" from {module}. DO NOT EDIT.");
        std::fs::read_dir(&self.cache)
            .ok()?
            .flatten()
            .map(|e| e.path())
            .find(|p| {
                std::fs::read_to_string(p)
                    .is_ok_and(|t| t.lines().next().is_some_and(|l| l.ends_with(&header)))
            })
    }

    pub fn new(c: &Crate) -> Result<Specs, Error> {
        let b = c.builder();
        let (blocks, _) = b.scan()?;
        let keys = b.block_keys(&blocks, "")?;
        Ok(Specs {
            blocks,
            keys,
            cache: b.cache_dir(),
        })
    }

    /// The spec in Lean, or a diagnostic at the function.
    pub fn resolve(
        &self,
        c: &Crate,
        items: &CrateItems,
        f: &ModelFn,
        spec: &SpecRef,
    ) -> Result<Resolved, String> {
        let p = match spec {
            SpecRef::Lean(s) => {
                return Ok(Resolved {
                    lean: s.clone(),
                    boolean: false,
                    block: String::new(),
                    key: String::new(),
                    import: None,
                    type_params: Vec::new(),
                    instances: Vec::new(),
                })
            }
            SpecRef::Path(p) => p,
        };
        let segs = items.resolve(&f.module, p);
        let shown = leanfran_build::model::path_string(p);
        let Some((name, module)) = segs.split_last() else {
            return Err(f.error(format!("`{shown}` is not a function")));
        };
        if let Some(i) = self.blocks.iter().position(|b| b.path == module) {
            let b = &self.blocks[i];
            let file = self.cached_file(i, &b.lean_module(&c.ident()));
            let fns = file.as_deref().and_then(exported_fns).ok_or_else(|| {
                f.error(format!(
                    "the lean! block {} is not generated; build the crate (`cargo build`) first",
                    leanfran_build::module_path_string(&b.path)
                ))
            })?;
            let Some((_, e)) = fns.iter().find(|(n, _)| n == name) else {
                return Err(f.error(format!(
                    "`{shown}` is not a public function of the lean! block {}",
                    leanfran_build::module_path_string(&b.path)
                )));
            };
            return Ok(Resolved {
                lean: e.lean.clone(),
                boolean: true,
                block: leanfran_build::module_path_string(&b.path),
                key: format!("sha256:{}", self.keys[i]),
                import: Some(b.lean_module(&c.ident())),
                type_params: e.type_params.clone(),
                instances: e.instances.clone(),
            });
        }
        let unit = leanfran_build::module_path_string(&segs);
        if let Some((e, file)) = items.exported.get(&unit) {
            return Ok(Resolved {
                lean: e.lean.clone(),
                type_params: e.type_params.clone(),
                instances: e.instances.clone(),
                boolean: true,
                block: unit.clone(),
                key: items.hashes.get(&unit).cloned().unwrap_or_default(),
                import: generated_module(&c.dir.join(file)),
            });
        }
        Err(f.error(format!(
            "`{shown}` ({unit}) is not a public function generated from Lean (by a lean! block or `leanfran generate`)"
        )))
    }
}

fn status(c: &Crate, opts: &Parsed) -> Result<u8, Error> {
    let lock = read_lock(c)?;
    let states = states(c, &lock)?;
    if opts.get("--output") == Some("json") {
        println!("{}", lock.section.unwrap_or_default().to_json());
    } else {
        print_states(&states);
    }
    Ok(exit_code(&states, require(c, opts)))
}

/// `true` when every obligation has to be proved.
fn require(c: &Crate, opts: &Parsed) -> bool {
    c.project.proved || opts.flag("--require")
}

pub fn print_states(states: &States) {
    for line in verify::table(states) {
        println!("{line}");
    }
}

/// The exit code of `status` and `check` for the states.
pub fn exit_code(states: &States, require: bool) -> u8 {
    if verify::stale(states)
        || verify::unmet(states)
        || (require && !verify::not_proved(states).is_empty())
    {
        return UNMET;
    }
    0
}

pub fn read_lock(c: &Crate) -> Result<Lock, Error> {
    Lock::read(&c.project.lock_path()).map_err(Error::content)
}

/// Replaces the functions of the crate in the lockfile of the project, which the commands of other
/// crates and languages may have written since the crate was read: they and this hold the same
/// `flock`.
pub fn update_lock(c: &Crate, functions: Vec<Function>) -> Result<(), Error> {
    let flock = c.project.create_flock()?;
    flock.lock()?;
    c.project.ignore_flock()?;
    let path = c.project.lock_path();
    let mut lock = Lock::read(&path).map_err(Error::content)?;
    lock.replace(&c.project, functions);
    lock.write(&path).map_err(Error::environment)
}

pub fn states(c: &Crate, lock: &Lock) -> Result<States, Error> {
    let b = c.builder();
    let items = b.scan_items()?;
    if !items.errors.is_empty() {
        return Err(Error::diagnostics(items.errors.join("\n")));
    }
    let specs = Specs::new(c)?;
    let keys = b.spec_hashes(&specs.blocks, &items)?;
    let proofs = b.proofs_hash(&c.project)?;
    Ok(verify::states(
        &items,
        lock,
        &c.project,
        &keys,
        proofs.as_deref(),
        &c.ident(),
    ))
}

/// An error of a command.
pub enum Failure {
    /// Invalid parameters.
    Usage(String),
    Error(Error),
}

impl From<Error> for Failure {
    fn from(e: Error) -> Self {
        Failure::Error(e)
    }
}

fn execute(command: &str, opts: &Parsed) -> Result<u8, Failure> {
    if command == "scan" {
        return scan::run().map(|()| 0);
    }
    let c = find_crate(opts)?;
    Ok(match command {
        "init" => init(&c, opts).map(|()| 0),
        "extract" => extract::extract(&c).map(|()| 0),
        "check" => check::check(&c, require(&c, opts)),
        _ => status(&c, opts),
    }?)
}

fn report(e: &Error) -> ExitCode {
    eprintln!("{e}");
    ExitCode::from(e.code())
}

fn main() -> ExitCode {
    let mut args: Vec<String> = std::env::args().skip(1).collect();
    if args.first().is_some_and(|a| a == "leanfran") {
        args.remove(0);
    }
    match cli::read(&args) {
        Request::Print(text) => {
            print!("{text}");
            ExitCode::SUCCESS
        }
        Request::Usage(text) => {
            eprint!("{text}");
            ExitCode::from(USAGE_ERROR)
        }
        Request::Fail(e) => report(&e),
        Request::Run(command, opts) => match execute(command.name, &opts) {
            Ok(code) => ExitCode::from(code),
            Err(Failure::Error(e)) => report(&e),
            Err(Failure::Usage(text)) => {
                message(text);
                ExitCode::from(USAGE_ERROR)
            }
        },
    }
}
