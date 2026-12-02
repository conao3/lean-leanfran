//! The code that is not the same in every build of a crate.
//!
//! Charon compiles the crate once. A function has no model when the code that it runs depends on
//! what one build does not show: `cfg`, the statements of `debug_assert!`, the position in a file,
//! the environment, and the macros of other crates.

use crate::gen::{Place, Pos};
use crate::project::Crate;
use leanfran_build::model::{file_module, macro_items_unit};
use leanfran_build::Error;
use proc_macro2::{Delimiter, Span, TokenStream, TokenTree};
use std::collections::{BTreeMap, BTreeSet};
use syn::parse::Parser;
use syn::punctuated::Punctuated;
use syn::spanned::Spanned;
use syn::{Attribute, Expr, Item, Token, UseTree};

/// The macros of the standard library that expand to the same code in every build.
const SAME: &[&str] = &[
    "addr_of",
    "addr_of_mut",
    "assert",
    "assert_eq",
    "assert_ne",
    "concat",
    "dbg",
    "eprint",
    "eprintln",
    "format",
    "format_args",
    "matches",
    "panic",
    "print",
    "println",
    "stringify",
    "thread_local",
    "todo",
    "unimplemented",
    "unreachable",
    "vec",
    "write",
    "writeln",
];

const DEBUG_ASSERTS: &[&str] = &["debug_assert", "debug_assert_eq", "debug_assert_ne"];

/// The attributes that do not change the code of a function.
const PLAIN: &[&str] = &[
    "allow",
    "clippy",
    "cold",
    "deny",
    "deprecated",
    "derive",
    "diagnostic",
    "doc",
    "expect",
    "export_name",
    "forbid",
    "inline",
    "leanfran",
    "link_section",
    "must_use",
    "no_mangle",
    "non_exhaustive",
    "repr",
    "rustfmt",
    "target_feature",
    "track_caller",
    "unsafe",
    "warn",
];

/// The traits whose derived implementations a model has.
const DERIVED: &[&str] = &[
    "Clone",
    "Copy",
    "Debug",
    "Default",
    "Eq",
    "Hash",
    "Ord",
    "PartialEq",
    "PartialOrd",
];

fn keyword(name: &str) -> bool {
    syn::parse_str::<syn::Ident>(name).is_err()
}

fn pos(at: proc_macro2::LineColumn) -> Pos {
    (at.line, at.column)
}

/// A part of a file whose code a build decides.
struct Mark {
    start: Pos,
    end: Pos,
    reason: String,
}

#[derive(Default)]
struct File {
    marks: Vec<Mark>,
    /// The calls of macros that are not in [`SAME`].
    calls: Vec<(Pos, String)>,
    names: Vec<(Pos, String)>,
}

/// A macro of the crate: why it expands to different code, and the macros in it.
#[derive(Default)]
struct Macro {
    reason: Option<String>,
    calls: BTreeSet<String>,
}

#[derive(Default)]
pub struct Conditions {
    files: BTreeMap<String, File>,
    macros: BTreeMap<String, Macro>,
    /// The names of the declarations under a condition that are no code themselves.
    names: BTreeSet<String>,
    /// The modules under a condition whose code is in other files.
    modules: Vec<Vec<String>>,
    /// The modules in a file of another one.
    inline: Vec<Vec<String>>,
}

fn conditional(reason: &str) -> String {
    format!("the code under {reason} differs between the builds of the crate")
}

fn path_name(a: &Attribute) -> String {
    a.path()
        .segments
        .first()
        .map(|s| s.ident.to_string())
        .unwrap_or_default()
}

/// `true` for a `cfg_attr` that adds no code to the model.
fn plain_cfg_attr(tokens: TokenStream) -> bool {
    let parser = Punctuated::<syn::Meta, Token![,]>::parse_terminated;
    let Ok(metas) = parser.parse2(tokens) else {
        return false;
    };
    metas.iter().skip(1).all(|m| {
        let Some(name) = m.path().segments.first().map(|s| s.ident.to_string()) else {
            return false;
        };
        match (name.as_str(), m) {
            ("derive", syn::Meta::List(l)) => {
                let mut names = BTreeSet::new();
                leanfran_build::model::names(l.tokens.clone(), &mut names);
                names.iter().all(|n| !DERIVED.contains(&n.as_str()))
            }
            ("repr", _) => false,
            _ => PLAIN.contains(&name.as_str()) || name == "serde",
        }
    })
}

/// Why the code with the attribute differs between builds: `cfg` and `cfg_attr`.
fn condition(a: &Attribute) -> Option<String> {
    let name = path_name(a);
    let differs = match (name.as_str(), &a.meta) {
        ("cfg", _) => true,
        ("cfg_attr", syn::Meta::List(l)) => !plain_cfg_attr(l.tokens.clone()),
        _ => false,
    };
    differs.then(|| conditional(&format!("#[{name}]")))
}

/// `true` for an expression without side effects.
fn pure(e: &Expr) -> bool {
    match e {
        Expr::Lit(_) | Expr::Path(_) => true,
        Expr::Paren(e) => pure(&e.expr),
        Expr::Group(e) => pure(&e.expr),
        Expr::Unary(e) => pure(&e.expr),
        Expr::Cast(e) => pure(&e.expr),
        Expr::Field(e) => pure(&e.base),
        Expr::Index(e) => pure(&e.expr) && pure(&e.index),
        Expr::Reference(e) => e.mutability.is_none() && pure(&e.expr),
        Expr::Tuple(e) => e.elems.iter().all(pure),
        Expr::Binary(e) => {
            use syn::BinOp::*;
            let assigns = matches!(
                e.op,
                AddAssign(_)
                    | SubAssign(_)
                    | MulAssign(_)
                    | DivAssign(_)
                    | RemAssign(_)
                    | BitXorAssign(_)
                    | BitAndAssign(_)
                    | BitOrAssign(_)
                    | ShlAssign(_)
                    | ShrAssign(_)
            );
            !assigns && pure(&e.left) && pure(&e.right)
        }
        Expr::MethodCall(e) => {
            let name = e.method.to_string();
            ["len", "is_empty", "is_some", "is_none", "is_ok", "is_err"].contains(&name.as_str())
                && e.args.is_empty()
                && pure(&e.receiver)
        }
        Expr::Macro(e) => e.mac.path.is_ident("matches"),
        _ => false,
    }
}

/// The macros, the attributes and the names in `tokens`.
fn walk(tokens: TokenStream, file: &mut File) {
    let trees: Vec<TokenTree> = tokens.into_iter().collect();
    for (i, t) in trees.iter().enumerate() {
        match t {
            TokenTree::Ident(id) => {
                let name = id.to_string();
                let start = pos(id.span().start());
                let called = match (trees.get(i + 1), trees.get(i + 2)) {
                    (Some(TokenTree::Punct(p)), Some(TokenTree::Group(g)))
                        if p.as_char() == '!' && !keyword(&name) =>
                    {
                        Some(g)
                    }
                    _ => None,
                };
                if let Some(g) = called {
                    let mark = |reason: String| Mark {
                        start,
                        end: pos(g.span_close().end()),
                        reason,
                    };
                    if DEBUG_ASSERTS.contains(&name.as_str()) {
                        let parser = Punctuated::<Expr, Token![,]>::parse_terminated;
                        let args = parser.parse2(g.stream());
                        if !args.is_ok_and(|args| args.iter().all(pure)) {
                            file.marks.push(mark(format!(
                                "{name}! evaluates its condition only in some builds of the crate: use one without calls and assignments"
                            )));
                        }
                    } else if ["cfg", "cfg_select"].contains(&name.as_str()) {
                        file.marks.push(mark(conditional(&format!("{name}!"))));
                    } else if !SAME.contains(&name.as_str()) {
                        file.calls.push((start, name.clone()));
                    }
                }
                file.names.push((start, name));
            }
            TokenTree::Group(g) => {
                let hash = i.checked_sub(1).and_then(|j| trees.get(j));
                if g.delimiter() == Delimiter::Bracket
                    && matches!(hash, Some(TokenTree::Punct(p)) if p.as_char() == '#')
                {
                    let source = quote::quote!(# #g);
                    if let Ok(attrs) = Attribute::parse_outer.parse2(source) {
                        for a in &attrs {
                            if let Some(reason) = condition(a) {
                                file.marks.push(Mark {
                                    start: pos(g.span_open().start()),
                                    end: pos(g.span_close().end()),
                                    reason,
                                });
                            }
                        }
                    }
                } else {
                    walk(g.stream(), file);
                }
            }
            _ => {}
        }
    }
}

fn use_names(tree: &UseTree, out: &mut BTreeSet<String>) {
    match tree {
        UseTree::Path(p) => use_names(&p.tree, out),
        UseTree::Name(n) => {
            out.insert(n.ident.to_string());
        }
        UseTree::Rename(r) => {
            out.insert(r.rename.to_string());
        }
        UseTree::Glob(_) => {}
        UseTree::Group(g) => g.items.iter().for_each(|t| use_names(t, out)),
    }
}

fn attributes(item: &Item) -> &[Attribute] {
    match item {
        Item::Const(i) => &i.attrs,
        Item::Enum(i) => &i.attrs,
        Item::ExternCrate(i) => &i.attrs,
        Item::Fn(i) => &i.attrs,
        Item::ForeignMod(i) => &i.attrs,
        Item::Impl(i) => &i.attrs,
        Item::Macro(i) => &i.attrs,
        Item::Mod(i) => &i.attrs,
        Item::Static(i) => &i.attrs,
        Item::Struct(i) => &i.attrs,
        Item::Trait(i) => &i.attrs,
        Item::TraitAlias(i) => &i.attrs,
        Item::Type(i) => &i.attrs,
        Item::Union(i) => &i.attrs,
        Item::Use(i) => &i.attrs,
        _ => &[],
    }
}

impl Conditions {
    pub fn read(c: &Crate) -> Result<Conditions, Error> {
        let mut out = Conditions::default();
        let files = c.builder.visit_source_files(|rel, text, ast| {
            let mut file = File::default();
            if let Ok(tokens) = text.parse::<TokenStream>() {
                walk(tokens, &mut file);
            }
            out.items(&ast.items, &file_module(rel), &mut file);
            out.files.insert(rel.to_string(), file);
            Ok(())
        });
        files.map(|_| out)
    }

    fn mark(file: &mut File, span: Span, reason: String) {
        file.marks.push(Mark {
            start: pos(span.start()),
            end: pos(span.end()),
            reason,
        });
    }

    /// The attribute macros of a function, which may change its code.
    fn attribute_macros(file: &mut File, attrs: &[Attribute], span: Span) {
        for a in attrs {
            let name = path_name(a);
            if !PLAIN.contains(&name.as_str())
                && !["cfg", "cfg_attr", "exported", "model", "opaque"].contains(&name.as_str())
            {
                let reason =
                    format!("leanfran does not see the code that the attribute #[{name}] writes");
                Self::mark(file, span, reason);
            }
        }
    }

    fn items(&mut self, items: &[Item], module: &[String], file: &mut File) {
        for item in items {
            let reason = attributes(item).iter().find_map(condition);
            if let Some(reason) = &reason {
                Self::mark(file, item.span(), reason.clone());
                match item {
                    Item::Use(u) => use_names(&u.tree, &mut self.names),
                    Item::Type(t) => {
                        self.names.insert(t.ident.to_string());
                    }
                    Item::Trait(t) => {
                        self.names.insert(t.ident.to_string());
                    }
                    Item::Macro(m) => self.names.extend(m.ident.iter().map(|i| i.to_string())),
                    Item::Mod(m) if m.content.is_none() => {
                        self.modules.push([module, &[m.ident.to_string()]].concat());
                    }
                    _ => {}
                }
            }
            match item {
                Item::Fn(f) => Self::attribute_macros(file, &f.attrs, f.span()),
                Item::Impl(i) => {
                    for x in &i.items {
                        if let syn::ImplItem::Fn(f) = x {
                            if let Some(reason) = f.attrs.iter().find_map(condition) {
                                Self::mark(file, f.span(), reason);
                            }
                            Self::attribute_macros(file, &f.attrs, f.span());
                        }
                    }
                }
                Item::Trait(t) => {
                    for x in &t.items {
                        if let syn::TraitItem::Fn(f) = x {
                            if let Some(reason) = f.attrs.iter().find_map(condition) {
                                Self::mark(file, f.span(), reason);
                            }
                            Self::attribute_macros(file, &f.attrs, f.span());
                        }
                    }
                }
                Item::Mod(m) => {
                    if let Some((_, items)) = &m.content {
                        let module = [module, &[m.ident.to_string()]].concat();
                        self.inline.push(module.clone());
                        self.items(items, &module, file);
                    }
                }
                Item::Macro(m) => {
                    if let Some(name) = &m.ident {
                        let mut body = File::default();
                        walk(m.mac.tokens.clone(), &mut body);
                        let entry = self.macros.entry(name.to_string()).or_default();
                        entry.reason = body.marks.into_iter().next().map(|m| m.reason);
                        entry.calls = body.calls.into_iter().map(|(_, n)| n).collect();
                    }
                }
                _ => {}
            }
        }
    }

    /// Why the macro `name` expands to code that leanfran does not see or that differs.
    fn macro_reason(&self, name: &str, seen: &mut BTreeSet<String>) -> Option<String> {
        if !seen.insert(name.to_string()) {
            return None;
        }
        match name {
            "lean" => return None,
            "column" | "env" | "file" | "include" | "include_bytes" | "include_str" | "line"
            | "module_path" | "option_env" => {
                return Some(format!(
                    "the value of {name}! does not depend on the code of the function only"
                ))
            }
            _ => {}
        }
        let Some(m) = self.macros.get(name) else {
            return Some(format!(
                "leanfran does not see the code of the macro {name}!, which is not in the crate"
            ));
        };
        m.reason.clone().or_else(|| {
            let mut calls = m.calls.iter();
            calls.find_map(|c| self.macro_reason(c, seen))
        })
    }

    /// The file of the crate that Charon names by its path from the directory of the workspace.
    fn file(&self, path: &str) -> Option<(&String, &File)> {
        let found = self.files.iter().filter(|(rel, _)| {
            path == rel.as_str()
                || path
                    .strip_suffix(rel.as_str())
                    .is_some_and(|p| p.ends_with('/'))
        });
        found.max_by_key(|(rel, _)| rel.len())
    }

    /// Why the code at `place` differs between the builds of the crate.
    pub fn reason(&self, (path, start, end): &Place) -> Option<String> {
        let (rel, file) = self.file(path)?;
        let module = file_module(rel);
        if self.modules.iter().any(|m| module.starts_with(m)) {
            return Some(conditional("#[cfg]"));
        }
        let inside = |at: &Pos| start <= at && at <= end;
        if let Some(m) = file
            .marks
            .iter()
            .find(|m| m.start <= *end && *start <= m.end)
        {
            return Some(m.reason.clone());
        }
        let names = file.names.iter().filter(|(at, _)| inside(at));
        for (_, name) in names {
            if self.names.contains(name) {
                return Some(format!(
                    "{name} differs between the builds of the crate (#[cfg])"
                ));
            }
        }
        let mut calls = file.calls.iter().filter(|(at, _)| inside(at));
        calls.find_map(|(_, name)| self.macro_reason(name, &mut BTreeSet::new()))
    }

    /// The units of the items that the calls of macros in a file define.
    pub fn macro_items(&self, path: &str) -> Vec<String> {
        let Some((rel, _)) = self.file(path) else {
            return Vec::new();
        };
        let module = file_module(rel);
        let below = |m: &&Vec<String>| m.starts_with(&module);
        let modules = self.inline.iter().filter(below).cloned();
        let modules = std::iter::once(module.clone()).chain(modules);
        modules.map(|m| macro_items_unit(&m)).collect()
    }

    /// Why leanfran does not see the code of the crate at `place`: it is not one of `src/**/*.rs`, and
    /// not the code of a block.
    pub fn elsewhere(&self, (path, _, _): &Place) -> Option<String> {
        let block = path.contains("/out/leanfran/");
        (!block && !path.starts_with("/rustc/") && self.file(path).is_none())
            .then(|| format!("the code of the function is in {path}, which is not in src"))
    }

    /// Why leanfran does not see the code at `source` that the call of a macro at `call` expands to.
    pub fn expansion(&self, (source, _, _): &Place, (call, _, _): &Place) -> Option<String> {
        let other = !source.starts_with("/rustc/") && self.file(source).is_none();
        (other && self.file(call).is_some()).then(|| {
            "leanfran does not see the code of a macro that is not in the crate".to_string()
        })
    }
}
