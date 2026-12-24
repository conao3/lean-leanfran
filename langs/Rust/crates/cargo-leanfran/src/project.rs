//! The crates of a project, which the compiler names in the input of a command.

use leanfran_build::model::{CrateItems, ModelFn, SourceError, SpecRef};
use leanfran_build::syntax::normalize_path;
use leanfran_build::{module_path_string, Block, Builder, Error, GENERATOR_VERSION};
use serde_json::{json, Map, Value};
use std::path::{Component, Path, PathBuf};

/// The Lean version of this release.
pub const LEAN_VERSION: &str = "4.35.0";

/// The rev of Aeneas whose library the models import.
pub const AENEAS_REV: &str = "c5eb4a28cef65e0aa27743105308243e535a2a2b";

/// The version of the Charon bundled with that Aeneas.
pub const CHARON_VERSION: &str = "0.1.313";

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
        ("Lean version", "LEANFRAN_LEAN_VERSION", LEAN_VERSION),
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
#[derive(Debug)]
pub struct Request {
    root: String,
    paths: Vec<String>,
}

fn object(value: Option<&Value>) -> Option<&Map<String, Value>> {
    value.and_then(Value::as_object)
}

pub fn request(text: &str) -> Result<Request, String> {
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

impl Request {
    pub fn root(&self) -> &Path {
        Path::new(&self.root)
    }

    /// The directories of the crates, relative to the root.
    pub fn scope(&self) -> Vec<String> {
        let mut scope: Vec<String> = Vec::new();
        for path in &self.paths {
            let path = normal(path);
            if !scope.contains(&path) {
                scope.push(path);
            }
        }
        scope
    }

    pub fn crates(&self) -> Result<Vec<Crate>, Error> {
        let mut found: Vec<(Builder, PathBuf, String)> = Vec::new();
        for path in self.scope() {
            let dir = self.root().join(&path);
            let prefix = if path == "." {
                String::new()
            } else {
                format!("{path}/")
            };
            let name = package_name(&dir.join("Cargo.toml"), &format!("{prefix}Cargo.toml"))?;
            let builder = Builder::with_dirs(&dir, "", name).with_prefix(prefix.clone());
            let ident = builder.crate_ident();
            if let Some((_, _, other)) = found.iter().find(|(b, _, _)| b.crate_ident() == ident) {
                return Err(Error::content(format!(
                    "{other}Cargo.toml and {prefix}Cargo.toml both name the crate {ident}"
                )));
            }
            found.push((builder, dir, prefix));
        }
        found
            .into_iter()
            .map(|(builder, dir, prefix)| Crate::read(builder, dir, prefix))
            .collect()
    }
}

/// `path` of the project without `.`, or `.` for the root.
fn normal(path: &str) -> String {
    let parts = Path::new(path)
        .components()
        .filter(|c| *c != Component::CurDir);
    let path = normalize_path(&parts.collect::<PathBuf>());
    if path.is_empty() {
        ".".to_string()
    } else {
        path
    }
}

/// A crate of the project.
pub struct Crate {
    pub builder: Builder,
    pub dir: PathBuf,
    pub ident: String,
    /// `crates/a/`, empty for the root.
    pub prefix: String,
    pub blocks: Vec<Block>,
    pub keys: Vec<String>,
    pub items: CrateItems,
}

/// The Rust path of a spec in the functions of the crate.
pub enum SpecPath {
    /// A public function of the `lean!` block with the index.
    Block(usize, String),
    /// Another function of the crate, by its unit name.
    Unit(String),
}

impl Crate {
    fn read(builder: Builder, dir: PathBuf, prefix: String) -> Result<Crate, Error> {
        let (blocks, _) = builder.scan()?;
        Ok(Crate {
            ident: builder.crate_ident(),
            keys: builder.block_keys(&blocks)?,
            items: builder.scan_items()?,
            blocks,
            builder,
            dir,
            prefix,
        })
    }

    /// `<crate>::a::f` for the unit `crate::a::f`.
    pub fn id(&self, unit: &str) -> String {
        match unit.strip_prefix("crate") {
            Some(rest) => format!("{}{rest}", self.ident),
            None => unit.to_string(),
        }
    }

    /// `true` when the crate has functions with a model.
    pub fn modelled(&self) -> bool {
        !self.items.models.is_empty() || !self.items.opaque.is_empty()
    }

    /// The error as JSON, with the path relative to the root.
    pub fn error(&self, e: &SourceError) -> Value {
        json!({
            "file": format!("{}{}", self.prefix, e.file),
            "line": e.line,
            "column": e.column,
            "message": e.message,
        })
    }

    /// What the path `p` in the attribute of `f` names.
    pub fn spec_path(&self, f: &ModelFn, p: &syn::Path) -> Option<SpecPath> {
        let segs = self.items.resolve(&f.module, p);
        let (name, module) = segs.split_last()?;
        Some(match self.blocks.iter().position(|b| b.path == module) {
            Some(i) => SpecPath::Block(i, name.clone()),
            None => SpecPath::Unit(module_path_string(&segs)),
        })
    }

    /// The name and the hash of what defines the spec: a block or a function.
    pub fn spec_source(&self, f: &ModelFn, spec: &SpecRef) -> Option<(String, String)> {
        let SpecRef::Path(p) = spec else { return None };
        match self.spec_path(f, p)? {
            SpecPath::Block(i, _) => Some((
                self.builder.name(&self.blocks[i].path),
                format!("sha256:{}", self.keys[i]),
            )),
            SpecPath::Unit(unit) => {
                let hash = self.items.hashes.get(&unit)?.clone();
                Some((self.id(&unit), hash))
            }
        }
    }
}

/// The name of the package of `manifest`, which the errors call `shown`.
fn package_name(manifest: &Path, shown: &str) -> Result<String, Error> {
    let text =
        std::fs::read_to_string(manifest).map_err(|e| Error::content(format!("{shown}: {e}")))?;
    let value: toml::Value =
        toml::from_str(&text).map_err(|e| Error::content(format!("{shown}: {e}")))?;
    let package = value.get("package");
    let settings = package
        .and_then(|p| p.get("metadata"))
        .and_then(|m| m.get("leanfran"));
    if settings.is_some() {
        return Err(Error::content(format!(
            "{shown}: move the leanfran settings to leanfran.toml ([check])"
        )));
    }
    package
        .and_then(|p| p.get("name"))
        .and_then(|n| n.as_str())
        .map(str::to_string)
        .ok_or_else(|| Error::content(format!("{shown}: no package name")))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn toolchain_matches_the_repository() {
        for ancestor in Path::new(env!("CARGO_MANIFEST_DIR")).ancestors().take(6) {
            let candidate = ancestor.join("lean-toolchain");
            if candidate.is_file() {
                let repo = std::fs::read_to_string(&candidate).unwrap();
                assert_eq!(repo.trim(), format!("leanprover/lean4:v{LEAN_VERSION}"));
            }
        }
    }

    #[test]
    fn paths_are_normal() {
        assert_eq!(normal("."), ".");
        assert_eq!(normal("./crates/./a"), "crates/a");
    }

    #[test]
    fn inputs() {
        let error = |text| request(text).unwrap_err();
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
        let r = request(r#"{"root": "/r", "config": {"paths": ["a", "./b"]}}"#).unwrap();
        assert_eq!(r.scope(), ["a", "b"]);
        assert_eq!(
            request(r#"{"root": "/r", "config": {}}"#).unwrap().scope(),
            ["."]
        );
    }
}
