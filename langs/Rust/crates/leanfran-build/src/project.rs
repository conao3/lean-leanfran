//! The project of a crate: the directory of `leanfran.toml`, which has the lockfile.

use crate::syntax::normalize_path;
use crate::Error;
use std::fs;
use std::ops::Range;
use std::path::{Path, PathBuf};
use toml::de::{DeTable, DeValue};

/// The file of the settings.
pub const CONFIG: &str = "leanfran.toml";

/// The lockfile.
pub const LOCK: &str = "leanfran.lock";

/// The tables of [`CONFIG`].
const TABLES: &[&str] = &["check", "require", "lake", "embed", "generate"];

/// The project of a crate.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Project {
    /// The first directory from the crate upwards with [`CONFIG`], or the crate.
    pub root: PathBuf,
    /// The path of the crate relative to `root`, empty for `root`.
    pub member: String,
    /// `require = "proved"` of `[check]`.
    pub proved: bool,
}

/// A packaged crate (`cargo package`, a registry, `cargo vendor`) is below no project.
fn packaged(dir: &Path) -> bool {
    dir.join("Cargo.toml.orig").is_file()
}

/// `path` relative to the current directory, when it is below it.
pub fn display(path: &Path) -> String {
    std::env::current_dir()
        .ok()
        .and_then(|d| d.canonicalize().ok())
        .and_then(|d| path.strip_prefix(d).ok().map(normalize_path))
        .unwrap_or_else(|| path.display().to_string())
}

impl Project {
    /// The project of the crate in `dir`, without its settings.
    pub fn find(dir: &Path) -> Project {
        let dir = dir.canonicalize().unwrap_or_else(|_| dir.to_path_buf());
        let root = if packaged(&dir) {
            None
        } else {
            dir.ancestors().find(|d| d.join(CONFIG).is_file())
        };
        let root = root.unwrap_or(&dir).to_path_buf();
        Project {
            member: dir
                .strip_prefix(&root)
                .map(normalize_path)
                .unwrap_or_default(),
            proved: false,
            root,
        }
    }

    /// The project of the crate in `dir`.
    pub fn load(dir: &Path) -> Result<Project, Error> {
        let mut project = Project::find(dir);
        project.check_moved(dir)?;
        let path = project.root.join(CONFIG);
        match fs::read_to_string(&path) {
            Ok(text) => {
                project.proved = proved(&text)
                    .map_err(|e| Error::diagnostics(e.render(&display(&path), &text)))?;
            }
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => {}
            Err(e) => return Err(Error::environment(format!("{}: {e}", display(&path)))),
        }
        Ok(project)
    }

    pub fn config_path(&self) -> PathBuf {
        self.root.join(CONFIG)
    }

    pub fn lock_path(&self) -> PathBuf {
        self.root.join(LOCK)
    }

    /// Creates `.leanfran/lock` of the project. The commands of every language that write the
    /// lockfile hold an exclusive `flock` of it.
    pub fn create_flock(&self) -> Result<fs::File, Error> {
        let dir = self.root.join(".leanfran");
        fs::create_dir_all(&dir)?;
        Ok(fs::OpenOptions::new()
            .create(true)
            .append(true)
            .open(dir.join("lock"))?)
    }

    /// Adds the line of `.leanfran/lock` to `.leanfran/.gitignore` of the project, which other
    /// commands write while they hold the `flock`.
    pub fn ignore_flock(&self) -> Result<(), Error> {
        ignore(&self.root, &["/lock"])
    }

    /// `true` when the crate is a package of `cargo package`, which may leave `lean/` out.
    pub fn packaged(&self) -> bool {
        packaged(&self.root.join(&self.member))
    }

    /// The path of the file `file` of the crate, relative to the root.
    pub fn path(&self, file: &str) -> String {
        if self.member.is_empty() {
            file.to_string()
        } else {
            format!("{}/{file}", self.member)
        }
    }

    /// `true` when the file `path`, relative to the root, is below the crate.
    pub fn contains(&self, path: &str) -> bool {
        self.member.is_empty()
            || path
                .strip_prefix(self.member.as_str())
                .is_some_and(|rest| rest.starts_with('/'))
    }

    /// Rejects the settings in the `Cargo.toml` of the crate in `dir`.
    pub fn check_moved(&self, dir: &Path) -> Result<(), Error> {
        let Ok(text) = fs::read_to_string(dir.join("Cargo.toml")) else {
            return Ok(());
        };
        let Ok(manifest) = text.parse::<toml::Table>() else {
            return Ok(());
        };
        let moved = manifest
            .get("package")
            .and_then(|p| p.get("metadata"))
            .and_then(|m| m.get("leanfran"));
        if moved.is_none() {
            return Ok(());
        }
        Err(Error::content(format!(
            "{}: move the leanfran settings to {CONFIG} ([check])",
            self.path("Cargo.toml")
        )))
    }
}

/// Adds the lines of the Rust cache to `.leanfran/.gitignore` of the crate in `dir`: only the
/// cache is committed.
pub fn write_gitignore(dir: &Path) -> Result<(), Error> {
    ignore(dir, &["/rust/*", "!/rust/cache/"])
}

/// Adds the missing ones of `lines` to `.leanfran/.gitignore` of `dir`.
fn ignore(dir: &Path, lines: &[&str]) -> Result<(), Error> {
    let path = dir.join(".leanfran").join(".gitignore");
    let mut text = fs::read_to_string(&path).unwrap_or_default();
    let missing: Vec<&str> = lines
        .iter()
        .copied()
        .filter(|l| !text.lines().any(|t| t.trim() == *l))
        .collect();
    if missing.is_empty() {
        return Ok(());
    }
    if !text.is_empty() && !text.ends_with('\n') {
        text.push('\n');
    }
    for l in missing {
        text.push_str(l);
        text.push('\n');
    }
    fs::write(&path, text)?;
    Ok(())
}

/// An error in the settings.
#[derive(Debug, PartialEq)]
struct ConfigError {
    at: usize,
    message: String,
}

impl ConfigError {
    fn new(at: Range<usize>, message: impl Into<String>) -> Self {
        ConfigError {
            at: at.start,
            message: message.into(),
        }
    }

    fn render(&self, file: &str, text: &str) -> String {
        let before = &text[..self.at.min(text.len())];
        let line = before.matches('\n').count() + 1;
        let column = before.rsplit('\n').next().unwrap_or("").chars().count() + 1;
        format!("{file}:{line}:{column}: error: {}", self.message)
    }
}

fn known(table: &DeTable<'_>, keys: &[&str]) -> Result<(), ConfigError> {
    match table.keys().find(|k| !keys.contains(&k.get_ref().as_ref())) {
        Some(k) => Err(ConfigError::new(
            k.span(),
            format!("unknown key '{}'", k.get_ref()),
        )),
        None => Ok(()),
    }
}

fn table<'a, 'i>(
    parent: &'a DeTable<'i>,
    key: &str,
    header: &str,
) -> Result<Option<&'a DeTable<'i>>, ConfigError> {
    match parent.get(key) {
        None => Ok(None),
        Some(v) => match v.get_ref() {
            DeValue::Table(t) => Ok(Some(t)),
            _ => Err(ConfigError::new(
                v.span(),
                format!("'{key}' must be a table ([{header}])"),
            )),
        },
    }
}

/// `true` for `require = "proved"` of `[check]` in the text of [`CONFIG`].
fn proved(text: &str) -> Result<bool, ConfigError> {
    let config = DeTable::parse(text)
        .map_err(|e| ConfigError::new(e.span().unwrap_or(0..0), e.message()))?;
    let config = config.get_ref();
    known(config, TABLES)?;
    if let Some(embed) = table(config, "embed", "embed")? {
        if let Some(rust) = table(embed, "rust", "embed.rust")? {
            known(rust, &["paths"])?;
        }
    }
    let Some(check) = table(config, "check", "check")? else {
        return Ok(false);
    };
    known(check, &["require"])?;
    match check.get("require") {
        None => Ok(false),
        Some(v) if matches!(v.get_ref(), DeValue::String(s) if s.as_ref() == "proved") => Ok(true),
        Some(v) => Err(ConfigError::new(v.span(), "'require' must be \"proved\"")),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn error(text: &str) -> String {
        proved(text).unwrap_err().render("leanfran.toml", text)
    }

    #[test]
    fn check_table() {
        assert_eq!(proved(""), Ok(false));
        assert_eq!(proved("[check]\n"), Ok(false));
        assert_eq!(proved("[check]\nrequire = \"proved\"\n"), Ok(true));
        assert_eq!(
            proved("[lake]\npackages-dir = \"../packages\"\n\n[embed.rust]\npaths = [\".\"]\n"),
            Ok(false)
        );
    }

    #[test]
    fn errors_have_positions() {
        assert_eq!(
            error("[check]\nrequire = \"sorry\"\n"),
            "leanfran.toml:2:11: error: 'require' must be \"proved\""
        );
        assert_eq!(
            error("[check]\nrequires = \"proved\"\n"),
            "leanfran.toml:2:1: error: unknown key 'requires'"
        );
        assert_eq!(
            error("check = 1\n"),
            "leanfran.toml:1:9: error: 'check' must be a table ([check])"
        );
        assert_eq!(
            error("[embed.rust]\npath = [\"src\"]\n"),
            "leanfran.toml:2:1: error: unknown key 'path'"
        );
        assert_eq!(
            error("[chekc]\n"),
            "leanfran.toml:1:2: error: unknown key 'chekc'"
        );
        assert!(error("[check]\nrequire = \n").starts_with("leanfran.toml:2:"));
    }

    #[test]
    fn members() {
        let root = Project::default();
        assert_eq!(root.path("src/lib.rs"), "src/lib.rs");
        assert!(root.contains("src/lib.rs"));
        let member = Project {
            member: "crates/a".into(),
            ..Project::default()
        };
        assert_eq!(member.path("src/lib.rs"), "crates/a/src/lib.rs");
        assert!(member.contains("crates/a/src/lib.rs"));
        assert!(!member.contains("crates/ab/src/lib.rs"));
        assert!(!member.contains("src/lib.rs"));
    }
}
