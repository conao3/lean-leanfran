//! The section `rust` of the lockfile `leanfran.lock`: the items each model was extracted from,
//! with the hashes of their tokens, and the state of the proof of each obligation. The other
//! languages of a project have their own sections, which are written back as they are.

use crate::project::Project;
use crate::{AENEAS_REV, CHARON_VERSION, GENERATOR_VERSION, LEAN_TOOLCHAIN};
use serde::Deserialize;
use serde_json::value::RawValue;
use std::collections::BTreeMap;
use std::fmt::Write;
use std::path::Path;

const FORMAT: &str = "leanfran-lock";
const VERSION: u64 = 2;
const LANG: &str = "rust";

#[derive(Debug, Default)]
pub struct Lock {
    /// The sections of the other languages, as in the file.
    others: BTreeMap<String, Box<RawValue>>,
    pub section: Option<Section>,
}

#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Section {
    pub inputs: Inputs,
    pub functions: Vec<Function>,
}

/// What the states depend on besides the functions.
#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Inputs {
    /// The version of the generated code and of Lean.
    pub compiler: String,
    pub library: String,
    /// The hash of the rev of Aeneas and the version of Charon.
    pub host: String,
    pub proofs: String,
}

impl Inputs {
    /// The inputs of this leanfran.
    pub fn current() -> Inputs {
        let lean = LEAN_TOOLCHAIN.rsplit_once(":v").map_or("", |(_, v)| v);
        Inputs {
            compiler: format!("{GENERATOR_VERSION}/{lean}"),
            host: crate::sha_hex(&[AENEAS_REV.as_bytes(), CHARON_VERSION.as_bytes()]),
            ..Inputs::default()
        }
    }
}

#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Function {
    /// The unit name of the Rust function (`crate::sort::insert_sorted`).
    pub id: String,
    /// The path of its file, relative to the root of the project.
    pub source: String,
    /// The hash of its tokens.
    pub hash: String,
    /// The Lean name of the model.
    pub model: String,
    /// The other modelled functions it calls, directly or through other functions.
    #[serde(default)]
    pub dependencies: Vec<String>,
    pub obligations: Vec<Obligation>,
    #[serde(default)]
    pub data: Data,
}

#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Obligation {
    pub label: String,
    /// `proved`, `sorry`, `axioms`, `missing`, `mismatch`, `failed`, `unextracted`, or `stale`
    /// when `cargo leanfran check` did not run since the extraction.
    pub status: String,
    #[serde(default)]
    pub detail: String,
    #[serde(default)]
    pub axioms: Vec<String>,
    /// The file of the proof, relative to the root of the project, or empty.
    #[serde(default)]
    pub file: String,
    #[serde(default)]
    pub line: u64,
}

#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Data {
    /// The types of `instances` of a generic function, as written (without spaces).
    pub instances: Vec<String>,
    pub items: Vec<Item>,
    /// The hash of the Lean files of the crate when `cargo leanfran check` ran
    /// ([`crate::Builder::proofs_hash`]), or empty.
    #[serde(default)]
    pub proofs: String,
    /// The spec of each obligation.
    pub specs: Vec<Spec>,
}

/// An item the model was extracted from.
#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Item {
    pub rust: String,
    pub hash: String,
}

#[derive(Debug, Clone, Default, Deserialize, PartialEq)]
pub struct Spec {
    pub label: String,
    /// The Lean name of the spec.
    pub spec: String,
    /// The module path of the `lean!` block defining the spec (`crate::spec::sorting`).
    #[serde(default)]
    pub spec_block: String,
    /// `sha256:<cache key>` of that block (without the csimp replacements), or the hash of the
    /// generated function, when the obligation was extracted.
    #[serde(default)]
    pub spec_hash: String,
    /// SHA-256 of the statement of the obligation and the spec key.
    #[serde(default)]
    pub hash: String,
}

impl Function {
    pub fn obligation(&self, label: &str) -> Option<&Obligation> {
        self.obligations.iter().find(|o| o.label == label)
    }

    pub fn spec(&self, label: &str) -> Option<&Spec> {
        self.data.specs.iter().find(|s| s.label == label)
    }

    /// `<model>.proof.<label>`.
    pub fn theorem(&self, label: &str) -> String {
        format!("{}.proof.{label}", self.model)
    }
}

impl Section {
    pub fn function(&self, id: &str) -> Option<&Function> {
        self.functions.iter().find(|f| f.id == id)
    }
}

/// A JSON text in the layout of the compiler: an array of scalars is on one line, and the keys
/// of `data` are in the order of their names.
enum Doc {
    Scalar(String),
    Arr(Vec<Doc>),
    Obj(Vec<(&'static str, Doc)>),
}

/// The JSON string the compiler writes for `s`.
fn quote(s: &str) -> String {
    let mut out = String::from("\"");
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            c if c < ' ' => {
                let _ = write!(out, "\\u{:04x}", c as u32);
            }
            c => out.push(c),
        }
    }
    out.push('"');
    out
}

fn string(s: &str) -> Doc {
    Doc::Scalar(quote(s))
}

fn strings(xs: &[String]) -> Doc {
    Doc::Arr(xs.iter().map(|s| string(s)).collect())
}

impl Doc {
    fn render(&self, indent: &str) -> String {
        let inner = format!("{indent}  ");
        match self {
            Doc::Scalar(s) => s.clone(),
            Doc::Arr(items) if items.iter().all(|i| matches!(i, Doc::Scalar(_))) => {
                let items: Vec<String> = items.iter().map(|i| i.render(&inner)).collect();
                format!("[{}]", items.join(", "))
            }
            Doc::Arr(items) => {
                let items: Vec<String> = items
                    .iter()
                    .map(|i| format!("{inner}{}", i.render(&inner)))
                    .collect();
                format!("[\n{}\n{indent}]", items.join(",\n"))
            }
            Doc::Obj(fields) if fields.is_empty() => "{}".to_string(),
            Doc::Obj(fields) => {
                let fields: Vec<String> = fields
                    .iter()
                    .map(|(k, v)| format!("{inner}{}: {}", quote(k), v.render(&inner)))
                    .collect();
                format!("{{\n{}\n{indent}}}", fields.join(",\n"))
            }
        }
    }
}

impl Section {
    fn doc(&self) -> Doc {
        Doc::Obj(vec![
            (
                "inputs",
                Doc::Obj(vec![
                    ("compiler", string(&self.inputs.compiler)),
                    ("library", string(&self.inputs.library)),
                    ("host", string(&self.inputs.host)),
                    ("proofs", string(&self.inputs.proofs)),
                ]),
            ),
            (
                "functions",
                Doc::Arr(self.functions.iter().map(Function::doc).collect()),
            ),
        ])
    }

    /// The JSON of the section.
    pub fn to_json(&self) -> String {
        self.doc().render("")
    }
}

impl Function {
    fn doc(&self) -> Doc {
        Doc::Obj(vec![
            ("id", string(&self.id)),
            ("source", string(&self.source)),
            ("hash", string(&self.hash)),
            ("model", string(&self.model)),
            ("dependencies", strings(&self.dependencies)),
            (
                "obligations",
                Doc::Arr(self.obligations.iter().map(Obligation::doc).collect()),
            ),
            ("data", self.data.doc()),
        ])
    }
}

impl Obligation {
    fn doc(&self) -> Doc {
        let mut fields = vec![
            ("label", string(&self.label)),
            ("status", string(&self.status)),
        ];
        if !self.detail.is_empty() {
            fields.push(("detail", string(&self.detail)));
        }
        if !self.axioms.is_empty() {
            fields.push(("axioms", strings(&self.axioms)));
        }
        if !self.file.is_empty() {
            fields.push(("file", string(&self.file)));
            fields.push(("line", Doc::Scalar(self.line.to_string())));
        }
        Doc::Obj(fields)
    }
}

impl Data {
    fn doc(&self) -> Doc {
        let items = self
            .items
            .iter()
            .map(|i| Doc::Obj(vec![("hash", string(&i.hash)), ("rust", string(&i.rust))]));
        let specs = self.specs.iter().map(|s| {
            Doc::Obj(vec![
                ("hash", string(&s.hash)),
                ("label", string(&s.label)),
                ("spec", string(&s.spec)),
                ("spec_block", string(&s.spec_block)),
                ("spec_hash", string(&s.spec_hash)),
            ])
        });
        Doc::Obj(vec![
            ("instances", strings(&self.instances)),
            ("items", Doc::Arr(items.collect())),
            ("proofs", string(&self.proofs)),
            ("specs", Doc::Arr(specs.collect())),
        ])
    }
}

#[derive(Deserialize)]
struct File {
    format: Option<String>,
    languages: Option<BTreeMap<String, Box<RawValue>>>,
}

impl Lock {
    /// Reads `path`; a missing file is an empty lockfile.
    pub fn read(path: &Path) -> Result<Lock, String> {
        match std::fs::read_to_string(path) {
            Ok(text) => Lock::parse(&text),
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => Ok(Lock::default()),
            Err(e) => Err(format!("{}: {e}", crate::project::display(path))),
        }
    }

    pub fn parse(text: &str) -> Result<Lock, String> {
        if serde_json::from_str::<serde::de::IgnoredAny>(text).is_err() {
            return Err(format!(
                "{} is not a lock of leanfran --lang {LANG}",
                crate::project::LOCK
            ));
        }
        let Ok(file) = serde_json::from_str::<File>(text) else {
            return Ok(Lock::default());
        };
        if file.format.as_deref() != Some(FORMAT) {
            return Ok(Lock::default());
        }
        let mut others = file.languages.unwrap_or_default();
        let section = others
            .remove(LANG)
            .and_then(|raw| serde_json::from_str(raw.get()).ok());
        Ok(Lock { others, section })
    }

    /// The text of the lockfile: the sections in the order of the names of the languages.
    pub fn to_json(&self) -> String {
        let indent = "    ";
        let mut sections: BTreeMap<&str, String> = self
            .others
            .iter()
            .map(|(k, v)| (k.as_str(), v.get().to_string()))
            .collect();
        if let Some(s) = &self.section {
            sections.insert(LANG, s.doc().render(indent));
        }
        let sections: Vec<String> = sections
            .iter()
            .map(|(k, v)| format!("{indent}{}: {v}", quote(k)))
            .collect();
        let languages = if sections.is_empty() {
            "{}".to_string()
        } else {
            format!("{{\n{}\n  }}", sections.join(",\n"))
        };
        format!(
            "{{\n  \"format\": {},\n  \"version\": {VERSION},\n  \"languages\": {languages}\n}}\n",
            quote(FORMAT)
        )
    }

    /// Writes the lockfile to a temporary file and renames it to `path`, so that a build script
    /// that reads it meanwhile reads the old or the new file.
    pub fn write(&self, path: &Path) -> Result<(), String> {
        let error = |e: std::io::Error| format!("{}: {e}", crate::project::display(path));
        let new = path.with_file_name(format!(".{}-{}", crate::project::LOCK, std::process::id()));
        std::fs::write(&new, self.to_json()).map_err(error)?;
        std::fs::rename(&new, path).map_err(error)
    }

    /// The functions of the crate.
    pub fn functions<'a>(&'a self, project: &'a Project) -> impl Iterator<Item = &'a Function> {
        self.section
            .iter()
            .flat_map(|s| &s.functions)
            .filter(|f| project.contains(&f.source))
    }

    /// Replaces the functions of the crate by `functions`. The functions of the other crates of
    /// the project stay when the inputs are the same.
    pub fn replace(&mut self, project: &Project, functions: Vec<Function>) {
        let inputs = Inputs::current();
        let mut all = match self.section.take() {
            Some(s) if s.inputs == inputs => s.functions,
            _ => Vec::new(),
        };
        all.retain(|f| !project.contains(&f.source));
        all.extend(functions);
        all.sort_by(|a, b| (&a.id, &a.source).cmp(&(&b.id, &b.source)));
        self.section = (!all.is_empty()).then_some(Section {
            inputs,
            functions: all,
        });
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    const PYTHON: &str =
        "{\n      \"inputs\": {\"b\": 1, \"a\": \"\\u00e9\"},\n      \"functions\": []\n    }";

    fn function(id: &str, source: &str) -> Function {
        Function {
            id: id.into(),
            source: source.into(),
            hash: "sha256:1".into(),
            model: "a.f".into(),
            dependencies: vec![],
            obligations: vec![
                Obligation {
                    label: "ge".into(),
                    status: "proved".into(),
                    axioms: vec!["Quot.sound".into(), "propext".into()],
                    file: "lean/Proofs/F.lean".into(),
                    line: 6,
                    ..Obligation::default()
                },
                Obligation {
                    label: "refines".into(),
                    status: "stale".into(),
                    ..Obligation::default()
                },
            ],
            data: Data {
                instances: vec!["u32".into()],
                items: vec![Item {
                    rust: id.into(),
                    hash: "sha256:1".into(),
                }],
                proofs: "4".into(),
                specs: vec![Spec {
                    label: "ge".into(),
                    spec: "s.«ge \"1\"»".into(),
                    spec_block: "crate::s".into(),
                    spec_hash: "sha256:2".into(),
                    hash: "sha256:3".into(),
                }],
            },
        }
    }

    fn with_python() -> Lock {
        Lock::parse(&format!(
            "{{\n  \"format\": \"leanfran-lock\",\n  \"version\": 2,\n  \"languages\": {{\n    \"python\": {PYTHON}\n  }}\n}}\n"
        ))
        .unwrap()
    }

    #[test]
    fn layout_and_round_trip() {
        let project = Project::default();
        let mut lock = with_python();
        lock.replace(&project, vec![function("crate::f", "src/lib.rs")]);
        let text = lock.to_json();
        let inputs = Inputs::current();
        let expected = format!(
            r#"{{
  "format": "leanfran-lock",
  "version": 2,
  "languages": {{
    "python": {PYTHON},
    "rust": {{
      "inputs": {{
        "compiler": "{}",
        "library": "",
        "host": "{}",
        "proofs": ""
      }},
      "functions": [
        {{
          "id": "crate::f",
          "source": "src/lib.rs",
          "hash": "sha256:1",
          "model": "a.f",
          "dependencies": [],
          "obligations": [
            {{
              "label": "ge",
              "status": "proved",
              "axioms": ["Quot.sound", "propext"],
              "file": "lean/Proofs/F.lean",
              "line": 6
            }},
            {{
              "label": "refines",
              "status": "stale"
            }}
          ],
          "data": {{
            "instances": ["u32"],
            "items": [
              {{
                "hash": "sha256:1",
                "rust": "crate::f"
              }}
            ],
            "proofs": "4",
            "specs": [
              {{
                "hash": "sha256:3",
                "label": "ge",
                "spec": "s.«ge \"1\"»",
                "spec_block": "crate::s",
                "spec_hash": "sha256:2"
              }}
            ]
          }}
        }}
      ]
    }}
  }}
}}
"#,
            inputs.compiler, inputs.host
        );
        assert_eq!(text, expected.replace("ge \"1\"»", "ge \\\"1\\\"»"));
        let again = Lock::parse(&text).unwrap();
        assert_eq!(again.section, lock.section);
        assert_eq!(again.to_json(), text);
    }

    #[test]
    fn functions_of_other_crates_and_other_inputs() {
        let a = Project {
            member: "a".into(),
            ..Project::default()
        };
        let b = Project {
            member: "b".into(),
            ..Project::default()
        };
        let mut lock = with_python();
        lock.replace(&a, vec![function("crate::f", "a/src/lib.rs")]);
        lock.replace(&b, vec![function("crate::f", "b/src/lib.rs")]);
        let sources = |l: &Lock| -> Vec<String> {
            l.section
                .iter()
                .flat_map(|s| &s.functions)
                .map(|f| f.source.clone())
                .collect()
        };
        assert_eq!(sources(&lock), ["a/src/lib.rs", "b/src/lib.rs"]);
        assert_eq!(lock.functions(&a).count(), 1);
        lock.replace(&a, Vec::new());
        assert_eq!(sources(&lock), ["b/src/lib.rs"]);
        lock.section.as_mut().unwrap().inputs.host = "other".into();
        lock.replace(&a, vec![function("crate::f", "a/src/lib.rs")]);
        assert_eq!(sources(&lock), ["a/src/lib.rs"]);
        lock.replace(&a, Vec::new());
        assert_eq!(lock.section, None);
        assert!(lock.to_json().contains(PYTHON));
        assert!(!lock.to_json().contains("\"rust\""));
    }

    #[test]
    fn other_files() {
        assert_eq!(
            Lock::parse("version = 1\n\n[[model]]\n").unwrap_err(),
            "leanfran.lock is not a lock of leanfran --lang rust"
        );
        assert_eq!(Lock::parse("[]").unwrap().section, None);
        assert_eq!(Lock::parse("{\"format\": \"x\"}").unwrap().section, None);
        assert_eq!(
            Lock::default().to_json(),
            "{\n  \"format\": \"leanfran-lock\",\n  \"version\": 2,\n  \"languages\": {}\n}\n"
        );
    }
}
