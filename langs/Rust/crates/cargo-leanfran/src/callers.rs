//! A copy of a crate for Charon without the bodies that need blocks without code.
//!
//! A block that imports the model of its crate is generated after Charon compiled the crate, which
//! needs the code of the block where it calls it. In the copy, such a block is a module of the names
//! that the declarations of the crate use, and a body that does not compile with it panics.

use crate::gen;
use crate::message;
use crate::project::Crate;
use leanfran_build::model::file_module;
use leanfran_build::syntax::{normalize_path, LeanBlock};
use leanfran_build::{Block, Error};
use serde_json::Value;
use std::collections::{BTreeMap, BTreeSet};
use std::fs;
use std::os::unix::fs::symlink;
use std::path::{Component, Path, PathBuf};
use std::process::Command;
use syn::spanned::Spanned;
use syn::visit::Visit;

/// A line and a column of a file, from 1, in characters.
type Position = (usize, usize);

/// A part of a file with its replacement.
struct Edit {
    start: Position,
    end: Position,
    text: String,
}

fn start(span: proc_macro2::Span) -> Position {
    (span.start().line, span.start().column + 1)
}

fn end(span: proc_macro2::Span) -> Position {
    (span.end().line, span.end().column + 1)
}

fn offset(text: &str, (line, column): Position) -> usize {
    let begin: usize = text
        .split_inclusive('\n')
        .take(line - 1)
        .map(str::len)
        .sum();
    let rest = &text[begin..];
    let length = rest.char_indices().nth(column - 1);
    begin + length.map_or(rest.len(), |(i, _)| i)
}

/// Applies the edits, which do not overlap, and keeps the number of lines.
fn apply(text: &str, mut edits: Vec<Edit>) -> String {
    edits.sort_by_key(|e| e.start);
    let mut out = text.to_string();
    for e in edits.iter().rev() {
        let range = offset(text, e.start)..offset(text, e.end);
        let lines = text[range.clone()].matches('\n').count();
        out.replace_range(range, &format!("{}{}", e.text, "\n".repeat(lines)));
    }
    out
}

/// The bodies of the functions and the values of the constants of a file, with what replaces them.
#[derive(Default)]
struct Bodies(Vec<Edit>);

impl Bodies {
    fn block(&mut self, b: &syn::Block) {
        self.0.push(Edit {
            start: end(b.brace_token.span.open()),
            end: start(b.brace_token.span.close()),
            text: " ::core::panic!() ".to_string(),
        });
    }

    fn value(&mut self, e: &syn::Expr) {
        self.0.push(Edit {
            start: start(e.span()),
            end: end(e.span()),
            text: "unsafe { ::core::mem::zeroed() }".to_string(),
        });
    }
}

impl<'ast> Visit<'ast> for Bodies {
    fn visit_item_fn(&mut self, f: &'ast syn::ItemFn) {
        self.block(&f.block);
    }

    fn visit_impl_item_fn(&mut self, f: &'ast syn::ImplItemFn) {
        self.block(&f.block);
    }

    fn visit_trait_item_fn(&mut self, f: &'ast syn::TraitItemFn) {
        if let Some(b) = &f.default {
            self.block(b);
        }
    }

    fn visit_item_const(&mut self, c: &'ast syn::ItemConst) {
        self.value(&c.expr);
    }

    fn visit_impl_item_const(&mut self, c: &'ast syn::ImplItemConst) {
        self.value(&c.expr);
    }

    fn visit_item_static(&mut self, s: &'ast syn::ItemStatic) {
        self.value(&s.expr);
    }
}

/// The names that the declarations of a crate use in a block: those of types with the variants that
/// a `use` names.
#[derive(Default)]
struct Names(BTreeMap<String, Option<BTreeSet<String>>>);

impl Names {
    /// The path `segs` below the block, of a `use` (or its glob) or of a type.
    fn add(&mut self, segs: &[String], import: bool, glob: bool) {
        let Some((name, rest)) = segs.split_first() else {
            return;
        };
        let variants = self.0.entry(name.clone()).or_default();
        if import && (glob || !rest.is_empty()) {
            variants
                .get_or_insert_default()
                .extend(rest.first().cloned());
        }
    }

    /// The items of the module, with the traits that a generated type can have.
    fn items(&self) -> String {
        let mut out = String::new();
        for (name, variants) in &self.0 {
            let derive = "#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]";
            match variants {
                Some(variants) => {
                    let variants: Vec<&str> = variants.iter().map(String::as_str).collect();
                    out += &format!("{derive} pub enum {name} {{ {} }} ", variants.join(", "));
                }
                None if name.starts_with(char::is_uppercase) => {
                    out += &format!("{derive} pub struct {name}; ");
                }
                None => out += &format!("pub fn {name}() {{}} "),
            }
        }
        out
    }
}

/// The paths in the types and the trait references of a module, not those in bodies.
struct Types<'a> {
    module: Vec<String>,
    found: &'a mut dyn FnMut(&[String], &syn::Path),
}

impl<'ast> Visit<'ast> for Types<'_> {
    fn visit_item_mod(&mut self, m: &'ast syn::ItemMod) {
        self.module.push(m.ident.to_string());
        syn::visit::visit_item_mod(self, m);
        self.module.pop();
    }

    fn visit_block(&mut self, _: &'ast syn::Block) {}

    fn visit_path(&mut self, p: &'ast syn::Path) {
        (self.found)(&self.module, p);
        syn::visit::visit_path(self, p);
    }
}

/// The `lean!` invocations of a file that `replace` gives a module for.
struct Blocks<'a> {
    module: Vec<String>,
    replace: &'a dyn Fn(&[String]) -> Option<String>,
    edits: Vec<Edit>,
}

impl<'ast> Visit<'ast> for Blocks<'_> {
    fn visit_item_mod(&mut self, m: &'ast syn::ItemMod) {
        self.module.push(m.ident.to_string());
        syn::visit::visit_item_mod(self, m);
        self.module.pop();
    }

    fn visit_item_macro(&mut self, m: &'ast syn::ItemMacro) {
        let lean = m.mac.path.segments.last();
        if lean.is_none_or(|s| s.ident != "lean") {
            return;
        }
        let Ok(b) = m.mac.parse_body::<LeanBlock>() else {
            return;
        };
        let path = [self.module.as_slice(), &[b.name.to_string()]].concat();
        if let Some(items) = (self.replace)(&path) {
            let (vis, name) = (b.vis, b.name);
            let vis = quote::quote! { #vis };
            self.edits.push(Edit {
                start: start(m.span()),
                end: end(m.span()),
                text: format!("#[allow(dead_code, non_camel_case_types, non_snake_case)] {vis} mod {name} {{ {items} }}"),
            });
        }
    }
}

/// What `cargo metadata` says of a crate.
pub struct Metadata {
    workspace: PathBuf,
    /// The directory of the files that Cargo builds for Charon: not the one of a `cargo build`, whose
    /// build script may wait for this process (`LEANFRAN_AUTO_SYNC=1`).
    pub target: PathBuf,
    /// The directories of the packages of the crate that no registry has.
    local: Vec<PathBuf>,
    /// `true` when the crate has a library.
    pub library: bool,
}

impl Metadata {
    pub fn read(dir: &Path) -> Result<Metadata, Error> {
        let out = Command::new("cargo")
            .args(["metadata", "--format-version", "1"])
            .current_dir(dir)
            .output()
            .map_err(|e| Error::environment(format!("could not run cargo metadata: {e}")))?;
        if !out.status.success() {
            let text = String::from_utf8_lossy(&out.stderr).into_owned();
            return Err(Error::content("cargo metadata failed").with_output(text));
        }
        let value: Value = serde_json::from_slice(&out.stdout)
            .map_err(|e| Error::environment(format!("cannot read cargo metadata: {e}")))?;
        let path = |v: &Value| PathBuf::from(v.as_str().unwrap_or_default());
        let packages = value["packages"].as_array().into_iter().flatten();
        let manifest = dir.canonicalize()?.join("Cargo.toml");
        let package = packages
            .clone()
            .find(|p| path(&p["manifest_path"]) == manifest);
        let targets = package.and_then(|p| p["targets"].as_array());
        let kinds = targets.into_iter().flatten().map(|t| &t["kind"]);
        Ok(Metadata {
            library: kinds
                .filter_map(Value::as_array)
                .flatten()
                .filter_map(Value::as_str)
                .any(|k| k.ends_with("lib")),
            workspace: path(&value["workspace_root"]),
            target: path(&value["target_directory"]).join("leanfran"),
            local: packages
                .filter(|p| p["source"].is_null())
                .filter_map(|p| Some(path(&p["manifest_path"]).parent()?.to_path_buf()))
                .collect(),
        })
    }

    /// The directory that holds the workspace and the local packages.
    fn base(&self) -> PathBuf {
        let mut base = self.workspace.clone();
        for dir in &self.local {
            while !dir.starts_with(&base) && base.pop() {}
        }
        base
    }
}

/// The copy of a crate.
pub struct Copy<'a> {
    c: &'a Crate,
    /// The blocks without code.
    missing: Vec<&'a Block>,
    /// The root of the copy, its workspace and its crate.
    root: PathBuf,
    workspace: PathBuf,
    dir: PathBuf,
    /// The Rust files of the crate, by their paths in it.
    files: BTreeMap<String, String>,
}

impl<'a> Copy<'a> {
    /// The copy of `c` at `root` for the blocks `missing`.
    pub fn new(
        c: &'a Crate,
        missing: Vec<&'a Block>,
        metadata: &Metadata,
        root: PathBuf,
    ) -> Result<Copy<'a>, Error> {
        let dir = c.dir.canonicalize()?;
        let base = metadata.base();
        let below = |path: &Path| root.join(path.strip_prefix(&base).unwrap_or(path));
        let mut copy = Copy {
            c,
            missing,
            workspace: below(&metadata.workspace),
            dir: below(&dir),
            root: root.clone(),
            files: BTreeMap::new(),
        };
        copy.link(&base, &root, &dir)?;
        let names = copy.names()?;
        for (rel, text) in &mut copy.files {
            let mut blocks = Blocks {
                module: file_module(rel),
                replace: &|path| Some(names.get(path)?.items()),
                edits: Vec::new(),
            };
            blocks.visit_file(&parse(text)?);
            *text = apply(text, blocks.edits);
        }
        for (rel, text) in &copy.files {
            fs::write(copy.dir.join(rel), text)?;
        }
        Ok(copy)
    }

    /// Links the files of `from` in `to`, and copies those of the crate `dir`.
    fn link(&mut self, from: &Path, to: &Path, dir: &Path) -> Result<(), Error> {
        fs::create_dir_all(to)?;
        for entry in fs::read_dir(from)? {
            let path = entry?.path();
            let name = path.file_name().unwrap_or_default();
            let link = to.join(name);
            if from == dir && name == "src" {
                self.copy_sources(&path, &link)?;
            } else if from == dir && name == ".leanfran" {
                fs::create_dir_all(link.join("rust"))?;
                symlink(self.c.builder.cache_dir(), link.join("rust").join("cache"))?;
            } else if path.is_dir() && dir.starts_with(&path) {
                self.link(&path, &link, dir)?;
            } else if name != "target" && name != ".git" && name != ".leanfran" {
                symlink(&path, &link)?;
            }
        }
        Ok(())
    }

    fn copy_sources(&mut self, from: &Path, to: &Path) -> Result<(), Error> {
        fs::create_dir_all(to)?;
        for entry in fs::read_dir(from)? {
            let path = entry?.path();
            let copy = to.join(path.file_name().unwrap_or_default());
            if path.is_dir() {
                self.copy_sources(&path, &copy)?;
            } else if path.extension().is_some_and(|e| e == "rs") {
                let rel = copy.strip_prefix(&self.dir).unwrap_or(&copy);
                self.files
                    .insert(normalize_path(rel), fs::read_to_string(&path)?);
            } else {
                symlink(&path, &copy)?;
            }
        }
        Ok(())
    }

    /// By the path of a missing block, the names that the declarations of the crate use in it.
    fn names(&self) -> Result<BTreeMap<Vec<String>, Names>, Error> {
        let items = &self.c.items;
        let mut names: BTreeMap<Vec<String>, Names> = BTreeMap::new();
        for b in &self.missing {
            names.insert(b.path.clone(), Names::default());
        }
        let mut add = |module: &[String], segs: &[String], import: bool, glob: bool| {
            let path = items.resolve_segments(module, segs, 0);
            for (block, names) in &mut names {
                if let Some(rest) = path.strip_prefix(block.as_slice()) {
                    names.add(rest, import, glob);
                }
            }
        };
        for (module, uses) in &items.uses {
            for target in uses.names.values() {
                add(module, target, true, false);
            }
            for target in &uses.globs {
                add(module, target, true, true);
            }
        }
        for (rel, text) in &self.files {
            let mut types = Types {
                module: file_module(rel),
                found: &mut |module, path| {
                    let segs: Vec<String> =
                        path.segments.iter().map(|s| s.ident.to_string()).collect();
                    add(module, &segs, false, false);
                },
            };
            types.visit_file(&parse(text)?);
        }
        Ok(names)
    }

    /// Runs Charon on the copy until it compiles: after a run with errors, the bodies with errors
    /// panic. `run` gets the directory of the copy and returns the lines of Cargo in the case of an
    /// error.
    pub fn compile(
        mut self,
        run: impl Fn(&Path) -> Result<Option<String>, Error>,
    ) -> Result<(), Error> {
        let blocks: Vec<String> = self
            .missing
            .iter()
            .map(|b| self.c.builder.name(&b.path))
            .collect();
        let blocks = blocks.join(", ");
        message(format!(
            "charon cannot compile {} without the code of {blocks}: it compiles a copy without the bodies that need the code",
            self.c.ident
        ));
        loop {
            let Some(out) = run(&self.dir)? else {
                return Ok(());
            };
            let mut rendered = String::new();
            let mut positions: BTreeMap<String, Vec<Position>> = BTreeMap::new();
            for line in out.lines() {
                let Ok(value) = serde_json::from_str::<Value>(line) else {
                    continue;
                };
                let m = &value["message"];
                if m["level"] != "error" {
                    continue;
                }
                rendered += m["rendered"].as_str().unwrap_or_default();
                for span in m["spans"].as_array().into_iter().flatten() {
                    if span["is_primary"] == true {
                        if let Some((file, at)) = self.position(span) {
                            positions.entry(file).or_default().push(at);
                        }
                    }
                }
            }
            let mut changed = false;
            for (rel, positions) in positions {
                changed |= self.empty(&rel, &positions)?;
            }
            if !changed {
                let root = format!("{}/", self.root.display());
                return Err(Error::content(format!(
                    "charon cannot compile {} without the code of {blocks}, which imports the model of the crate: take the code at the errors out (a comment), run 'leanfran --lang rust sync', put it back and run sync again",
                    self.c.ident
                ))
                .with_output(gen::located_errors(&rendered.replace(&root, ""), str::to_string)));
            }
        }
    }

    /// The file of the crate and the position of a span of rustc, outside macros.
    fn position(&self, span: &Value) -> Option<(String, Position)> {
        let mut span = span;
        while !span["expansion"].is_null() {
            span = &span["expansion"]["span"];
        }
        let file = self.workspace.join(span["file_name"].as_str()?);
        let file: PathBuf = file
            .components()
            .filter(|c| *c != Component::CurDir)
            .collect();
        let rel = normalize_path(file.strip_prefix(&self.dir).ok()?);
        let number = |key: &str| span[key].as_u64().map(|n| n as usize);
        let at = (number("line_start")?, number("column_start")?);
        self.files.contains_key(&rel).then_some((rel, at))
    }

    /// Replaces the bodies at `positions` of a file; `false` when there are none.
    fn empty(&mut self, rel: &str, positions: &[Position]) -> Result<bool, Error> {
        let Some(text) = self.files.get_mut(rel) else {
            return Ok(false);
        };
        let mut bodies = Bodies::default();
        bodies.visit_file(&parse(text)?);
        let mut edits = bodies.0;
        edits.retain(|e| positions.iter().any(|at| e.start <= *at && *at < e.end));
        let edited = apply(text, edits);
        let changed = edited != *text;
        *text = edited;
        fs::write(self.dir.join(rel), text)?;
        Ok(changed)
    }
}

fn parse(text: &str) -> Result<syn::File, Error> {
    syn::parse_file(text).map_err(|e| Error::content(format!("cannot parse a copied file: {e}")))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn bodies_keep_the_lines() {
        let text = "const é: u8 = f(1);\nfn a() -> u8 {\n    b(\n)\n}\ntrait T { fn d(&self) { é } fn e(&self); }\n";
        let empty = |at: Position| {
            let mut bodies = Bodies::default();
            bodies.visit_file(&parse(text).unwrap());
            bodies.0.retain(|e| e.start <= at && at < e.end);
            apply(text, bodies.0)
        };
        let panic = " ::core::panic!() ";
        assert_eq!(
            empty((3, 5)),
            text.replace("\n    b(\n)\n", &format!("{panic}\n\n\n"))
        );
        assert_eq!(empty((6, 25)), text.replace(" é }", &format!("{panic}}}")));
        assert_eq!(
            empty((1, 15)),
            text.replace("f(1)", "unsafe { ::core::mem::zeroed() }")
        );
        assert_eq!(empty((2, 4)), text);
        let twice = empty((3, 5));
        let mut bodies = Bodies::default();
        bodies.visit_file(&parse(&twice).unwrap());
        bodies.0.retain(|e| e.start.0 == 2);
        assert_eq!(apply(&twice, bodies.0), twice);
    }

    #[test]
    fn the_items_of_a_block() {
        let mut names = Names::default();
        let mut add = |path: &[&str], import, glob| {
            let segs: Vec<String> = path.iter().map(|s| s.to_string()).collect();
            names.add(&segs, import, glob);
        };
        add(&[], true, false);
        add(&["Report"], true, false);
        add(&["Level"], true, true);
        add(&["Kind", "Tool"], true, false);
        add(&["Kind"], false, false);
        add(&["left"], true, false);
        add(&["Report", "Item"], false, false);
        let derive = "#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]";
        assert_eq!(
            names.items(),
            format!("{derive} pub enum Kind {{ Tool }} {derive} pub enum Level {{  }} {derive} pub struct Report; pub fn left() {{}} ")
        );
    }

    #[test]
    fn blocks_become_modules() {
        let text = "mod spec {\n    leanfran::lean! {\n        pub(crate) mod a;\n        r#\"\n\"#\n    }\n    lean!(mod b; \"\");\n}\n";
        let mut blocks = Blocks {
            module: Vec::new(),
            replace: &|path| (path == ["spec", "a"]).then(|| "pub fn f() {}".to_string()),
            edits: Vec::new(),
        };
        blocks.visit_file(&parse(text).unwrap());
        let out = apply(text, blocks.edits);
        assert!(
            out.contains("pub (crate) mod a { pub fn f() {} }\n\n\n\n\n    lean!(mod b;"),
            "{out}"
        );
        parse(&out).unwrap();
    }
}
