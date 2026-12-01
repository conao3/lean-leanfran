//! The syntax of `#[leanfran::model]`, shared by the macro, the build script and
//! `cargo leanfran`: the attribute keys, the signature of a modelled function, its loops, and
//! the items of a crate with the hashes of their tokens.

use crate::syntax::file_hash;
use proc_macro2::{TokenStream, TokenTree};
use quote::ToTokens;
use sha2::{Digest, Sha256};
use std::collections::{BTreeMap, BTreeSet};
use std::path::PathBuf;
use syn::parse::Parser;
use syn::spanned::Spanned;
use syn::visit::Visit;
use syn::{Attribute, FnArg, ImplItem, Item, LitBool, LitStr, Pat, Path, ReturnType, Type};

/// A spec named by an attribute key.
#[derive(Debug, Clone)]
pub enum SpecRef {
    /// A Rust path to a public function generated from Lean.
    Path(Path),
    /// A Lean name.
    Lean(String),
}

impl SpecRef {
    pub fn describe(&self) -> String {
        match self {
            SpecRef::Path(p) => path_string(p),
            SpecRef::Lean(s) => format!("\"{s}\""),
        }
    }
}

/// How the obligations of a generic function are stated.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum ObligationMode {
    /// One obligation for every type, assuming the laws of the trait bounds (`LeanRust.OrdModel`).
    Generic,
    /// One obligation per type of `instances`, with Aeneas's instances of the traits.
    PerInstance,
}

/// The keys of `#[leanfran::model(..)]`.
#[derive(Debug, Clone, Default)]
pub struct ModelAttr {
    pub refines: Option<SpecRef>,
    pub requires: Option<SpecRef>,
    pub ensures: Vec<(String, SpecRef)>,
    pub check: Option<bool>,
    pub strategy: Option<Path>,
    /// The types the tests of a generic function run with: one type per type parameter, a
    /// tuple for several.
    pub instances: Vec<Type>,
    pub obligations: Option<ObligationMode>,
}

/// The text of a type without spaces: `Vec<u32>`, `(u32,String)`.
pub fn type_text(t: &Type) -> String {
    t.to_token_stream()
        .to_string()
        .chars()
        .filter(|c| !c.is_whitespace())
        .collect()
}

/// The part of a name standing for a type: `u32`, `Vec_u32`, `u32_String`.
pub fn instance_name(t: &Type) -> String {
    let mut out = String::new();
    for c in type_text(t).chars() {
        if c.is_alphanumeric() || c == '_' {
            out.push(c);
        } else if !out.is_empty() && !out.ends_with('_') {
            out.push('_');
        }
    }
    out.trim_end_matches('_').to_string()
}

impl ModelAttr {
    /// The labels and specs of the obligations: `refines` first, then the `ensures`.
    pub fn obligations(&self) -> Vec<(String, &SpecRef)> {
        let mut out = Vec::new();
        if let Some(r) = &self.refines {
            out.push(("refines".to_string(), r));
        }
        for (l, s) in &self.ensures {
            out.push((l.clone(), s));
        }
        out
    }

    /// `true` for `obligations = per_instance`.
    pub fn per_instance(&self) -> bool {
        self.obligations == Some(ObligationMode::PerInstance)
    }

    /// The obligations with their labels in the lockfile: `<label>.<type>` per type of
    /// `instances` for `obligations = per_instance`, with the index of the type.
    pub fn obligation_labels(&self) -> Vec<(String, &SpecRef, Option<usize>)> {
        let mut out = Vec::new();
        for (label, spec) in self.obligations() {
            if self.per_instance() {
                for (i, t) in self.instances.iter().enumerate() {
                    out.push((format!("{label}.{}", instance_name(t)), spec, Some(i)));
                }
            } else {
                out.push((label, spec, None));
            }
        }
        out
    }

    /// The keys of `inner` over the keys of `self`.
    pub fn merge(&self, inner: &ModelAttr) -> ModelAttr {
        ModelAttr {
            refines: inner.refines.clone().or_else(|| self.refines.clone()),
            requires: inner.requires.clone().or_else(|| self.requires.clone()),
            ensures: if inner.ensures.is_empty() {
                self.ensures.clone()
            } else {
                inner.ensures.clone()
            },
            check: inner.check.or(self.check),
            strategy: inner.strategy.clone().or_else(|| self.strategy.clone()),
            instances: if inner.instances.is_empty() {
                self.instances.clone()
            } else {
                inner.instances.clone()
            },
            obligations: inner.obligations.or(self.obligations),
        }
    }
}

fn spec_value(input: syn::parse::ParseStream) -> syn::Result<SpecRef> {
    if input.peek(LitStr) {
        let s: LitStr = input.parse()?;
        Ok(SpecRef::Lean(s.value()))
    } else {
        Ok(SpecRef::Path(input.parse()?))
    }
}

/// Parses the arguments of `#[leanfran::model(..)]`.
pub fn parse_model_args(tokens: TokenStream) -> syn::Result<ModelAttr> {
    let mut attr = ModelAttr::default();
    let parser = syn::meta::parser(|meta| {
        if meta.path.is_ident("refines") {
            attr.refines = Some(spec_value(meta.value()?)?);
        } else if meta.path.is_ident("requires") {
            attr.requires = Some(spec_value(meta.value()?)?);
        } else if meta.path.is_ident("ensures") {
            meta.parse_nested_meta(|inner| {
                let Some(label) = inner.path.get_ident() else {
                    return Err(inner.error("expected a label"));
                };
                let label = label.to_string();
                let letters = label.starts_with(|c: char| c.is_ascii_lowercase())
                    && label
                        .bytes()
                        .all(|b| b.is_ascii_lowercase() || b.is_ascii_digit() || b == b'_');
                if !letters || label == "refines" || label == "returns_nat" {
                    return Err(inner.error(format!(
                        "`{label}` cannot be a label of ensures (a label matches [a-z][a-z0-9_]* and is not refines or returns_nat)"
                    )));
                }
                if attr.ensures.iter().any(|(l, _)| *l == label) {
                    return Err(inner.error(format!("the label `{label}` is used twice")));
                }
                attr.ensures.push((label, spec_value(inner.value()?)?));
                Ok(())
            })?;
        } else if meta.path.is_ident("check") {
            let b: LitBool = meta.value()?.parse()?;
            attr.check = Some(b.value);
        } else if meta.path.is_ident("strategy") {
            attr.strategy = Some(meta.value()?.parse()?);
        } else if meta.path.is_ident("instances") {
            let input = meta.value()?;
            let content;
            syn::bracketed!(content in input);
            let types =
                syn::punctuated::Punctuated::<Type, syn::Token![,]>::parse_terminated(&content)?;
            attr.instances = types.into_iter().collect();
        } else if meta.path.is_ident("obligations") {
            let mode: syn::Ident = meta.value()?.parse()?;
            attr.obligations = Some(match mode.to_string().as_str() {
                "generic" => ObligationMode::Generic,
                "per_instance" => ObligationMode::PerInstance,
                _ => {
                    return Err(syn::Error::new(
                        mode.span(),
                        "expected `generic` or `per_instance`",
                    ))
                }
            });
        } else {
            return Err(meta.error(
                "expected `refines`, `requires`, `ensures(..)`, `check`, `strategy`, `instances` or `obligations`",
            ));
        }
        Ok(())
    });
    parser.parse2(tokens)?;
    Ok(attr)
}

/// `true` for `#[model]`, `#[leanfran::model]` and `#[::leanfran::model]`.
pub fn is_attr(attr: &Attribute, name: &str) -> bool {
    let segs: Vec<String> = attr
        .path()
        .segments
        .iter()
        .map(|s| s.ident.to_string())
        .collect();
    matches!(segs.as_slice(), [n] if n == name)
        || matches!(segs.as_slice(), [c, n] if c == "leanfran" && n == name)
}

/// The keys of the `#[leanfran::model]` attributes of `attrs`, if there is one.
pub fn model_attr(attrs: &[Attribute]) -> syn::Result<Option<ModelAttr>> {
    let mut out: Option<ModelAttr> = None;
    for a in attrs.iter().filter(|a| is_attr(a, "model")) {
        let parsed = match &a.meta {
            syn::Meta::Path(_) => ModelAttr::default(),
            syn::Meta::List(l) => parse_model_args(l.tokens.clone())?,
            syn::Meta::NameValue(nv) => {
                return Err(syn::Error::new(
                    nv.span(),
                    "expected `#[leanfran::model(..)]`",
                ))
            }
        };
        out = Some(match out {
            Some(o) => o.merge(&parsed),
            None => parsed,
        });
    }
    Ok(out)
}

pub fn path_string(p: &Path) -> String {
    let mut s = String::new();
    if p.leading_colon.is_some() {
        s.push_str("::");
    }
    let segs: Vec<String> = p.segments.iter().map(|s| s.ident.to_string()).collect();
    s.push_str(&segs.join("::"));
    s
}

/* Signatures */

/// How a parameter is passed.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Mode {
    Value,
    Ref,
    RefMut,
}

#[derive(Debug, Clone)]
pub struct Param {
    /// The name of the parameter (`self` for the receiver, `arg<i>` for patterns).
    pub name: String,
    pub mode: Mode,
    /// The type, without the reference for `Ref` and `RefMut`; `None` for `self` receivers.
    pub ty: Option<Type>,
    pub is_self: bool,
}

/// A type parameter of a generic function, with the traits of its bounds (the last segments of
/// their paths).
#[derive(Debug, Clone)]
pub struct TypeParam {
    pub name: String,
    pub bounds: Vec<String>,
}

#[derive(Debug, Clone)]
pub struct Sig {
    /// The type parameters of the impl block, then of the function.
    pub generics: Vec<TypeParam>,
    /// The number of the type parameters of the impl block.
    pub impl_generics: usize,
    pub params: Vec<Param>,
    /// `None` for `()`.
    pub ret: Option<Type>,
}

impl Sig {
    /// The parameters passed as `&mut`, whose values after the call are results of the model.
    pub fn muts(&self) -> Vec<&Param> {
        self.params
            .iter()
            .filter(|p| p.mode == Mode::RefMut)
            .collect()
    }
}

fn is_unit(t: &Type) -> bool {
    matches!(t, Type::Tuple(t) if t.elems.is_empty())
}

fn bounds_of(
    bounds: &syn::punctuated::Punctuated<syn::TypeParamBound, syn::Token![+]>,
) -> Vec<String> {
    bounds
        .iter()
        .filter_map(|b| match b {
            syn::TypeParamBound::Trait(t) => t.path.segments.last().map(|s| s.ident.to_string()),
            _ => None,
        })
        .collect()
}

/// The type parameters of `generics` (the impl block's, then the function's), with the bounds
/// of their `where` clauses.
pub fn type_params(generics: &[&syn::Generics]) -> syn::Result<Vec<TypeParam>> {
    let mut out: Vec<TypeParam> = Vec::new();
    for g in generics {
        for p in &g.params {
            match p {
                syn::GenericParam::Lifetime(_) => {}
                syn::GenericParam::Const(c) => {
                    return Err(syn::Error::new(
                        c.span(),
                        "leanfran::model: const generics are not supported",
                    ))
                }
                syn::GenericParam::Type(t) => out.push(TypeParam {
                    name: t.ident.to_string(),
                    bounds: bounds_of(&t.bounds),
                }),
            }
        }
        if let Some(w) = &g.where_clause {
            for pred in &w.predicates {
                let syn::WherePredicate::Type(pt) = pred else {
                    continue;
                };
                let Type::Path(tp) = &pt.bounded_ty else {
                    continue;
                };
                let Some(id) = tp.path.get_ident() else {
                    continue;
                };
                if let Some(p) = out.iter_mut().find(|p| *id == p.name) {
                    p.bounds.extend(bounds_of(&pt.bounds));
                }
            }
        }
    }
    Ok(out)
}

/// The signature of a function (a method of an impl block with the generics `outer`), or an
/// error for the signatures `#[model]` does not support.
pub fn signature(sig: &syn::Signature, outer: Option<&syn::Generics>) -> syn::Result<Sig> {
    let impl_generics = match outer {
        Some(g) => type_params(&[g])?.len(),
        None => 0,
    };
    let mut all = Vec::new();
    all.extend(outer);
    all.push(&sig.generics);
    let generics = type_params(&all)?;
    if sig.asyncness.is_some()
        || matches!(sig.safety, syn::Safety::Unsafe(_))
        || sig.variadic.is_some()
    {
        return Err(syn::Error::new(
            sig.span(),
            "leanfran::model: async, unsafe and variadic functions are not supported",
        ));
    }
    let mut params = Vec::new();
    for (i, input) in sig.inputs.iter().enumerate() {
        match input {
            FnArg::Receiver(r) => {
                let mode = match &r.kind {
                    syn::ReceiverKind::Reference(_, _, Some(_)) => Mode::RefMut,
                    syn::ReceiverKind::Reference(_, _, None) => Mode::Ref,
                    syn::ReceiverKind::Typed(_, ty) => match &**ty {
                        Type::Reference(t) if t.mutability.is_some() => Mode::RefMut,
                        Type::Reference(_) => Mode::Ref,
                        _ => Mode::Value,
                    },
                    _ => Mode::Value,
                };
                params.push(Param {
                    name: "self".to_string(),
                    mode,
                    ty: None,
                    is_self: true,
                });
            }
            FnArg::Typed(pt) => {
                let name = match &*pt.pat {
                    Pat::Ident(pi) if pi.subpat.is_none() => pi.ident.to_string(),
                    _ => format!("arg{i}"),
                };
                let (mode, ty) = match &*pt.ty {
                    Type::Reference(r) if r.mutability.is_some() => {
                        (Mode::RefMut, (*r.elem).clone())
                    }
                    Type::Reference(r) => (Mode::Ref, (*r.elem).clone()),
                    t => (Mode::Value, t.clone()),
                };
                params.push(Param {
                    name,
                    mode,
                    ty: Some(ty),
                    is_self: false,
                });
            }
        }
    }
    let ret = match &sig.output {
        ReturnType::Default => None,
        ReturnType::Type(_, t) if is_unit(t) => None,
        ReturnType::Type(_, t) => Some((**t).clone()),
    };
    Ok(Sig {
        generics,
        impl_generics,
        params,
        ret,
    })
}

/* Loops */

/// A loop of a function body or a macro call (whose loops are not visible).
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum LoopNode {
    Loop {
        label: Option<String>,
        line: usize,
        column: usize,
        children: Vec<LoopNode>,
    },
    Macro {
        start: (usize, usize),
        end: (usize, usize),
    },
}

struct LoopVisitor {
    stack: Vec<Vec<LoopNode>>,
}

impl LoopVisitor {
    fn enter(&mut self) {
        self.stack.push(Vec::new());
    }

    fn leave(&mut self, label: Option<&syn::Label>, span: proc_macro2::Span) {
        let children = self.stack.pop().unwrap_or_default();
        let start = span.start();
        self.stack.last_mut().unwrap().push(LoopNode::Loop {
            label: label.map(|l| l.name.ident.to_string()),
            line: start.line,
            column: start.column + 1,
            children,
        });
    }

    fn mac(&mut self, span: proc_macro2::Span) {
        let (s, e) = (span.start(), span.end());
        self.stack.last_mut().unwrap().push(LoopNode::Macro {
            start: (s.line, s.column),
            end: (e.line, e.column),
        });
    }
}

impl<'ast> Visit<'ast> for LoopVisitor {
    fn visit_expr_for_loop(&mut self, e: &'ast syn::ExprForLoop) {
        self.visit_expr(&e.expr);
        self.enter();
        self.visit_block(&e.body);
        self.leave(e.label.as_ref(), e.for_token.span);
    }

    fn visit_expr_while(&mut self, e: &'ast syn::ExprWhile) {
        self.enter();
        self.visit_expr(&e.cond);
        self.visit_block(&e.body);
        self.leave(e.label.as_ref(), e.while_token.span);
    }

    fn visit_expr_loop(&mut self, e: &'ast syn::ExprLoop) {
        self.enter();
        self.visit_block(&e.body);
        self.leave(e.label.as_ref(), e.loop_token.span);
    }

    fn visit_macro(&mut self, m: &'ast syn::Macro) {
        self.mac(m.span());
    }

    fn visit_expr_closure(&mut self, _: &'ast syn::ExprClosure) {}

    fn visit_item(&mut self, _: &'ast Item) {}
}

/// The loops of a function body, as a tree of nesting.
pub fn loops(block: &syn::Block) -> Vec<LoopNode> {
    let mut v = LoopVisitor {
        stack: vec![Vec::new()],
    };
    v.visit_block(block);
    v.stack.pop().unwrap_or_default()
}

/* Hashes */

fn strip_docs(attrs: &mut Vec<Attribute>) {
    attrs.retain(|a| !a.path().is_ident("doc"));
}

struct DocStripper;

impl syn::visit_mut::VisitMut for DocStripper {
    fn visit_attributes_mut(&mut self, attrs: &mut Vec<Attribute>) {
        strip_docs(attrs);
    }
}

fn token_text(ts: TokenStream, out: &mut String) {
    for t in ts {
        match t {
            TokenTree::Group(g) => {
                let (o, c) = match g.delimiter() {
                    proc_macro2::Delimiter::Parenthesis => ("(", ")"),
                    proc_macro2::Delimiter::Brace => ("{", "}"),
                    proc_macro2::Delimiter::Bracket => ("[", "]"),
                    proc_macro2::Delimiter::None => ("", ""),
                };
                out.push_str(o);
                token_text(g.stream(), out);
                out.push_str(c);
                out.push(' ');
            }
            TokenTree::Punct(p) => {
                out.push(p.as_char());
                if p.spacing() == proc_macro2::Spacing::Alone {
                    out.push(' ');
                }
            }
            t => {
                out.push_str(&t.to_string());
                out.push(' ');
            }
        }
    }
}

/// `sha256:<hex>` of the tokens of `item` without its doc comments.
pub fn item_hash<T: ToTokens + Clone>(item: &T, strip: impl FnOnce(&mut T)) -> String {
    let mut item = item.clone();
    strip(&mut item);
    let mut text = String::new();
    token_text(item.to_token_stream(), &mut text);
    let digest = Sha256::digest(text.as_bytes());
    let hex: String = digest.iter().map(|b| format!("{b:02x}")).collect();
    format!("sha256:{hex}")
}

fn fn_hash(f: &syn::ItemFn) -> String {
    item_hash(f, |f| {
        syn::visit_mut::VisitMut::visit_item_fn_mut(&mut DocStripper, f)
    })
}

fn method_hash(f: &syn::ImplItemFn) -> String {
    item_hash(f, |f| {
        syn::visit_mut::VisitMut::visit_impl_item_fn_mut(&mut DocStripper, f)
    })
}

fn type_hash(i: &Item) -> String {
    item_hash(i, |i| {
        syn::visit_mut::VisitMut::visit_item_mut(&mut DocStripper, i)
    })
}

fn trait_item_hash(i: &syn::TraitItem) -> String {
    item_hash(i, |i| {
        syn::visit_mut::VisitMut::visit_trait_item_mut(&mut DocStripper, i)
    })
}

fn impl_item_hash(i: &ImplItem) -> String {
    item_hash(i, |i| {
        syn::visit_mut::VisitMut::visit_impl_item_mut(&mut DocStripper, i)
    })
}

/* Crate scan */

/// The last identifier of a type path (`crate::inv::Item<T>` → `Item`).
pub fn type_name(t: &Type) -> Option<String> {
    match t {
        Type::Path(p) => p.path.segments.last().map(|s| s.ident.to_string()),
        Type::Reference(r) => type_name(&r.elem),
        Type::Paren(p) => type_name(&p.elem),
        Type::Group(g) => type_name(&g.elem),
        _ => None,
    }
}

/// An error at a position of a file, whose path is relative to the crate root.
#[derive(Debug, Clone, PartialEq)]
pub struct SourceError {
    pub file: String,
    pub line: usize,
    pub column: usize,
    pub message: String,
}

/// A modelled function of the crate.
#[derive(Debug, Clone)]
pub struct ModelFn {
    /// `crate::a::f`, `crate::a::Item::f` or `crate::a::<Item as Trait>::f`.
    pub rust: String,
    /// Module path below the crate root, including inline modules.
    pub module: Vec<String>,
    pub self_ty: Option<String>,
    pub trait_name: Option<String>,
    /// The paths of the type and the trait of the impl block, as written.
    pub self_path: Option<Vec<String>>,
    pub trait_path: Option<Vec<String>>,
    pub name: String,
    pub attr: ModelAttr,
    pub sig: Sig,
    pub loops: Vec<LoopNode>,
    /// Path of the file relative to the crate root.
    pub file: String,
    pub line: usize,
    pub column: usize,
}

impl ModelFn {
    /// An error at the name of the function.
    pub fn error(&self, message: impl std::fmt::Display) -> SourceError {
        SourceError {
            file: self.file.clone(),
            line: self.line,
            column: self.column,
            message: message.to_string(),
        }
    }

    /// The Rust expression calling the function from a sibling module (`super::f`).
    pub fn callee(&self) -> String {
        match (&self.self_ty, &self.trait_name) {
            (Some(t), Some(tr)) => format!("<{t} as {tr}>::{}", self.name),
            (Some(t), None) => format!("{t}::{}", self.name),
            _ => self.name.clone(),
        }
    }
}

/// A `use` of a module: the local name and the path it stands for.
#[derive(Debug, Clone, Default)]
pub struct Uses {
    pub names: BTreeMap<String, Vec<String>>,
    pub globs: Vec<Vec<String>>,
}

/// A function of `#[leanfran::opaque]`, or a method of an inherent impl block with it.
#[derive(Debug, Clone)]
pub struct OpaqueFn {
    /// The unit name: `crate::<module>::<name>`, or `crate::<module>::<Type>::<name>`.
    pub unit: String,
    /// The file, relative to the crate.
    pub file: String,
    /// The module path.
    pub module: Vec<String>,
    /// The type of the impl block of a method, as written there.
    pub self_path: Option<Vec<String>>,
    pub name: String,
    pub line: usize,
    pub column: usize,
}

impl OpaqueFn {
    fn new(
        unit: String,
        file: &str,
        module: &[String],
        self_path: Option<Vec<String>>,
        name: &syn::Ident,
    ) -> Self {
        let at = name.span().start();
        OpaqueFn {
            unit,
            file: file.to_string(),
            module: module.to_vec(),
            self_path,
            name: name.to_string(),
            line: at.line,
            column: at.column + 1,
        }
    }

    /// The file stem of its generated model below `leanfran/opaque/<file hash>/`: `<name>`,
    /// or `<Type>.<name>` for a method.
    pub fn file_stem(&self) -> String {
        match self.self_path.as_ref().and_then(|p| p.last()) {
            Some(t) => format!("{t}.{}", self.name),
            None => self.name.clone(),
        }
    }

    /// `false` for a function of an inline module, which has no test against its model.
    pub fn tested(&self) -> bool {
        self.module == file_module(&self.file)
    }

    /// `LeanRustGen.Embed.<crate>.o<file hash>.<file stem>`.
    pub fn lean_module(&self, crate_ident: &str) -> String {
        format!(
            "LeanRustGen.Embed.{crate_ident}.o{}.{}",
            file_hash(&self.file),
            self.file_stem()
        )
    }

    /// Path of the generated model below `OUT_DIR`.
    pub fn out_file(&self) -> PathBuf {
        std::path::Path::new("leanfran")
            .join("opaque")
            .join(file_hash(&self.file))
            .join(format!("{}.rs", self.file_stem()))
    }
}

/// The module of a unit and the names in it.
#[derive(Debug, Default, Clone)]
pub struct Unit {
    pub module: Vec<String>,
    pub names: BTreeSet<String>,
}

/// The unit of the `use` declarations of `name` in a module: `*` for those of every name.
fn use_unit(module: &[String], name: &str) -> String {
    unit_name(module, &[&format!("{{use {name}}}")])
}

/// The unit of an alias of a type.
fn alias_unit(module: &[String], name: &str) -> String {
    unit_name(module, &[&format!("{{type {name}}}")])
}

/// The unit of a macro of the crate.
fn macro_unit(name: &str) -> String {
    unit_name(&[], &[&format!("{{macro {name}}}")])
}

/// The unit of the items that the calls of macros in a module define.
pub fn macro_items_unit(module: &[String]) -> String {
    unit_name(module, &["{macros}"])
}

/// `true` for the units of what names stand for.
fn is_name(unit: &str) -> bool {
    ["::{use ", "::{type ", "::{macro "]
        .iter()
        .any(|kind| unit.contains(kind))
}

/// The identifiers of `tokens`.
pub fn names(tokens: TokenStream, out: &mut BTreeSet<String>) {
    for t in tokens {
        match t {
            TokenTree::Group(g) => names(g.stream(), out),
            TokenTree::Ident(i) => {
                out.insert(i.to_string());
            }
            _ => {}
        }
    }
}

/// What a scan of `src/**/*.rs` finds.
#[derive(Debug, Default)]
pub struct CrateItems {
    pub models: Vec<ModelFn>,
    /// `#[leanfran::opaque]` functions and methods.
    pub opaque: Vec<OpaqueFn>,
    /// Hash of every function, method, constant and type, by unit name, and of the items that the
    /// calls of macros in a module define. After [`CrateItems::finish`], a hash also has what the names
    /// in the unit stand for.
    pub hashes: BTreeMap<String, String>,
    /// The module of each unit and the names in it.
    pub units: BTreeMap<String, Unit>,
    /// `use` declarations, by module path.
    pub uses: BTreeMap<Vec<String>, Uses>,
    /// `#[leanfran::exported("<Lean name>")]` functions, by unit name: the arguments and the
    /// file.
    pub exported: BTreeMap<String, (Exported, String)>,
    /// Inline and file modules, by module path.
    pub modules: Vec<Vec<String>>,
    pub errors: Vec<SourceError>,
}

fn unit_name(module: &[String], rest: &[&str]) -> String {
    let mut s = String::from("crate");
    for m in module {
        s.push_str("::");
        s.push_str(m);
    }
    for r in rest {
        s.push_str("::");
        s.push_str(r);
    }
    s
}

/// The unit name of a trait method: `crate::a::<Item as Trait>::f`.
pub fn trait_unit(module: &[String], self_ty: &str, trait_name: &str, f: &str) -> String {
    let mut s = unit_name(module, &[]);
    s.push_str(&format!("::<{self_ty} as {trait_name}>::{f}"));
    s
}

/// The arguments of `#[leanfran::exported(..)]`: the Lean name, and for a generic function
/// generated from `rust_instances` the type parameters of the Lean function and its
/// instantiations by Rust type (`type_params = ["α"], instances = [("u32", "f.inst_U32")]`).
#[derive(Debug, Clone, Default, PartialEq)]
pub struct Exported {
    pub lean: String,
    pub type_params: Vec<String>,
    pub instances: Vec<(String, String)>,
    /// The Rust types of the parameters and of the result of the generated function.
    pub params: Vec<String>,
    pub result: String,
}

/// The `exported` attribute and the signature of a generated function.
pub fn exported_fn(attrs: &[Attribute], sig: &syn::Signature) -> Option<Exported> {
    let mut e = attrs
        .iter()
        .filter(|a| is_attr(a, "exported"))
        .find_map(parse_exported)?;
    let text = |t: &Type| t.to_token_stream().to_string();
    e.params = sig
        .inputs
        .iter()
        .filter_map(|p| match p {
            syn::FnArg::Typed(p) => Some(text(&p.ty)),
            syn::FnArg::Receiver(_) => None,
        })
        .collect();
    e.result = match &sig.output {
        syn::ReturnType::Default => "()".into(),
        syn::ReturnType::Type(_, t) => text(t),
    };
    Some(e)
}

/// The arguments of an `exported` attribute.
pub fn parse_exported(a: &Attribute) -> Option<Exported> {
    a.parse_args_with(|input: syn::parse::ParseStream| {
        let lean: LitStr = input.parse()?;
        let mut e = Exported {
            lean: lean.value(),
            ..Exported::default()
        };
        while input.peek(syn::Token![,]) {
            input.parse::<syn::Token![,]>()?;
            if input.is_empty() {
                break;
            }
            let key: syn::Ident = input.parse()?;
            input.parse::<syn::Token![=]>()?;
            let content;
            syn::bracketed!(content in input);
            if key == "type_params" {
                let names =
                    syn::punctuated::Punctuated::<LitStr, syn::Token![,]>::parse_terminated(&content)?;
                e.type_params = names.iter().map(LitStr::value).collect();
            } else if key == "instances" {
                let pairs = syn::punctuated::Punctuated::<syn::ExprTuple, syn::Token![,]>::parse_terminated(
                    &content,
                )?;
                for p in pairs {
                    let s: Vec<String> = p
                        .elems
                        .iter()
                        .filter_map(|x| match x {
                            syn::Expr::Lit(syn::ExprLit {
                                lit: syn::Lit::Str(s),
                                ..
                            }) => Some(s.value()),
                            _ => None,
                        })
                        .collect();
                    if let [ty, lean] = s.as_slice() {
                        e.instances.push((ty.clone(), lean.clone()));
                    }
                }
            } else {
                return Err(syn::Error::new(key.span(), "unknown key"));
            }
        }
        Ok(e)
    })
    .ok()
}

/// A Rust type of an instance in the form both sides write: without spaces and the paths of
/// `leanfran` (`(rt::Nat, String)` and `(leanfran::Nat,String)` are `(Nat,String)`).
pub fn normalize_type(t: &str) -> String {
    let t: String = t.chars().filter(|c| !c.is_whitespace()).collect();
    t.replace("::leanfran::runtime::", "")
        .replace("::leanfran::", "")
        .replace("leanfran::runtime::", "")
        .replace("leanfran::", "")
        .replace("rt::", "")
}

fn collect_use(tree: &syn::UseTree, prefix: &mut Vec<String>, uses: &mut Uses) {
    match tree {
        syn::UseTree::Path(p) => {
            prefix.push(p.ident.to_string());
            collect_use(&p.tree, prefix, uses);
            prefix.pop();
        }
        syn::UseTree::Name(n) => {
            let name = n.ident.to_string();
            if name == "self" {
                if let Some(last) = prefix.last() {
                    uses.names.insert(last.clone(), prefix.clone());
                }
            } else {
                let mut p = prefix.clone();
                p.push(name.clone());
                uses.names.insert(name, p);
            }
        }
        syn::UseTree::Rename(r) => {
            let mut p = prefix.clone();
            if r.ident != "self" {
                p.push(r.ident.to_string());
            }
            uses.names.insert(r.rename.to_string(), p);
        }
        syn::UseTree::Glob(_) => uses.globs.push(prefix.clone()),
        syn::UseTree::Group(g) => {
            for t in &g.items {
                collect_use(t, prefix, uses);
            }
        }
    }
}

struct Scanner<'a> {
    file: String,
    module: Vec<String>,
    out: &'a mut CrateItems,
}

impl Scanner<'_> {
    fn error(&mut self, span: proc_macro2::Span, msg: impl std::fmt::Display) {
        let at = span.start();
        self.out.errors.push(SourceError {
            file: self.file.clone(),
            line: at.line,
            column: at.column + 1,
            message: msg.to_string(),
        });
    }

    /// Adds a unit of the module, or more tokens to it.
    fn unit(&mut self, name: String, hash: String, tokens: impl ToTokens) {
        let old = self.out.hashes.get(&name);
        let hash = match old {
            Some(old) if !old.is_empty() && name.ends_with('}') => {
                item_hash(&format!("{old} {hash}").to_token_stream(), |_| {})
            }
            _ => hash,
        };
        self.out.hashes.insert(name.clone(), hash);
        let unit = self.out.units.entry(name).or_default();
        unit.module.clone_from(&self.module);
        names(tokens.to_token_stream(), &mut unit.names);
    }

    fn uses(&mut self, u: &syn::ItemUse) {
        let mut found = Uses::default();
        collect_use(&u.tree, &mut Vec::new(), &mut found);
        for (name, target) in &found.names {
            let path = target.join("::");
            self.unit(
                use_unit(&self.module, name),
                item_hash(&path.to_token_stream(), |_| {}),
                TokenStream::new(),
            );
        }
        for target in &found.globs {
            let path = target.join("::");
            self.unit(
                use_unit(&self.module, "*"),
                item_hash(&path.to_token_stream(), |_| {}),
                TokenStream::new(),
            );
        }
    }

    fn item_trait(&mut self, t: &syn::ItemTrait) {
        let name = t.ident.to_string();
        for item in &t.items {
            let ident = match item {
                syn::TraitItem::Fn(f) if f.default.is_some() => &f.sig.ident,
                syn::TraitItem::Const(c) if c.default.is_some() => &c.ident,
                _ => continue,
            };
            let unit = unit_name(&self.module, &[&name, &ident.to_string()]);
            self.unit(unit, trait_item_hash(item), item);
        }
    }

    fn model_fn(
        &mut self,
        attr: ModelAttr,
        sig: &syn::Signature,
        block: &syn::Block,
        (self_ty, trait_name): (Option<String>, Option<String>),
        paths: (Option<Vec<String>>, Option<Vec<String>>),
        outer: Option<&syn::Generics>,
    ) {
        let name = sig.ident.to_string();
        let rust = match (&self_ty, &trait_name) {
            (Some(t), Some(tr)) => trait_unit(&self.module, t, tr, &name),
            (Some(t), None) => unit_name(&self.module, &[t, &name]),
            _ => unit_name(&self.module, &[&name]),
        };
        let parsed = match signature(sig, outer) {
            Ok(s) => s,
            Err(e) => {
                self.error(e.span(), e);
                return;
            }
        };
        self.out.models.push(ModelFn {
            rust,
            module: self.module.clone(),
            self_ty,
            trait_name,
            self_path: paths.0,
            trait_path: paths.1,
            name,
            attr,
            sig: parsed,
            loops: loops(block),
            file: self.file.clone(),
            line: sig.ident.span().start().line,
            column: sig.ident.span().start().column + 1,
        });
    }

    fn item_impl(&mut self, i: &syn::ItemImpl) {
        let Some(self_ty) = type_name(&i.self_ty) else {
            return;
        };
        let trait_name = i
            .trait_
            .as_ref()
            .and_then(|(p, _)| p.segments.last().map(|s| s.ident.to_string()));
        let segs = |p: &Path| {
            p.segments
                .iter()
                .map(|s| s.ident.to_string())
                .collect::<Vec<_>>()
        };
        let self_path = match &*i.self_ty {
            Type::Path(p) => Some(segs(&p.path)),
            _ => None,
        };
        let trait_path = i.trait_.as_ref().map(|(p, _)| segs(p));
        let opaque = trait_name.is_none() && i.attrs.iter().any(|a| is_attr(a, "opaque"));
        let outer = match model_attr(&i.attrs) {
            Ok(a) => a,
            Err(e) => {
                self.error(e.span(), e);
                return;
            }
        };
        for item in &i.items {
            let name = match item {
                ImplItem::Fn(f) => f.sig.ident.to_string(),
                ImplItem::Const(c) => c.ident.to_string(),
                _ => continue,
            };
            let unit = match &trait_name {
                Some(tr) => trait_unit(&self.module, &self_ty, tr, &name),
                None => unit_name(&self.module, &[&self_ty, &name]),
            };
            let ImplItem::Fn(f) = item else {
                self.unit(unit, impl_item_hash(item), item);
                continue;
            };
            self.unit(unit.clone(), method_hash(f), f);
            if opaque {
                self.out.opaque.push(OpaqueFn::new(
                    unit.clone(),
                    &self.file,
                    &self.module,
                    self_path.clone(),
                    &f.sig.ident,
                ));
            }
            if let Some(n) = exported_fn(&f.attrs, &f.sig) {
                self.out.exported.insert(unit, (n, self.file.clone()));
            }
            let inner = match model_attr(&f.attrs) {
                Ok(a) => a,
                Err(e) => {
                    self.error(e.span(), e);
                    continue;
                }
            };
            let attr = match (&outer, inner) {
                (Some(o), Some(i)) => o.merge(&i),
                (Some(o), None) => o.clone(),
                (None, Some(i)) => i,
                (None, None) => continue,
            };
            self.model_fn(
                attr,
                &f.sig,
                &f.block,
                (Some(self_ty.clone()), trait_name.clone()),
                (self_path.clone(), trait_path.clone()),
                Some(&i.generics),
            );
        }
    }
}

impl<'ast> Visit<'ast> for Scanner<'_> {
    fn visit_item(&mut self, item: &'ast Item) {
        match item {
            Item::Fn(f) => {
                let name = f.sig.ident.to_string();
                let unit = unit_name(&self.module, &[&name]);
                self.unit(unit.clone(), fn_hash(f), f);
                if f.attrs.iter().any(|a| is_attr(a, "opaque")) {
                    self.out.opaque.push(OpaqueFn::new(
                        unit.clone(),
                        &self.file,
                        &self.module,
                        None,
                        &f.sig.ident,
                    ));
                }
                if let Some(n) = exported_fn(&f.attrs, &f.sig) {
                    self.out.exported.insert(unit, (n, self.file.clone()));
                }
                match model_attr(&f.attrs) {
                    Ok(Some(attr)) => {
                        self.model_fn(attr, &f.sig, &f.block, (None, None), (None, None), None)
                    }
                    Ok(None) => {}
                    Err(e) => self.error(e.span(), e),
                }
            }
            Item::Struct(s) => {
                let unit = unit_name(&self.module, &[&s.ident.to_string()]);
                self.unit(unit, type_hash(item), item);
            }
            Item::Enum(e) => {
                let unit = unit_name(&self.module, &[&e.ident.to_string()]);
                self.unit(unit, type_hash(item), item);
            }
            Item::Const(c) => {
                let unit = unit_name(&self.module, &[&c.ident.to_string()]);
                self.unit(unit, type_hash(item), item);
            }
            Item::Static(s) => {
                let unit = unit_name(&self.module, &[&s.ident.to_string()]);
                self.unit(unit, type_hash(item), item);
            }
            Item::Type(t) => {
                let unit = alias_unit(&self.module, &t.ident.to_string());
                self.unit(unit, type_hash(item), item);
            }
            Item::Macro(m)
                if !m
                    .mac
                    .path
                    .segments
                    .last()
                    .is_some_and(|s| s.ident == "lean") =>
            {
                let unit = match &m.ident {
                    Some(name) => macro_unit(&name.to_string()),
                    None => macro_items_unit(&self.module),
                };
                self.unit(unit, type_hash(item), item);
            }
            Item::Trait(t) => self.item_trait(t),
            Item::Impl(i) => self.item_impl(i),
            Item::Use(u) => {
                let uses = self.out.uses.entry(self.module.clone()).or_default();
                collect_use(&u.tree, &mut Vec::new(), uses);
                self.uses(u);
            }
            Item::Mod(m) => {
                self.module.push(m.ident.to_string());
                self.out.modules.push(self.module.clone());
                if let Some((_, items)) = &m.content {
                    for i in items {
                        self.visit_item(i);
                    }
                }
                self.module.pop();
            }
            _ => {}
        }
    }
}

/// Scans the parsed file `ast` (at `file`, relative to the crate root, in module `module`).
pub fn scan_file(file: &str, module: Vec<String>, ast: &syn::File, out: &mut CrateItems) {
    if !out.modules.contains(&module) {
        out.modules.push(module.clone());
    }
    let mut s = Scanner {
        file: file.to_string(),
        module,
        out,
    };
    for item in &ast.items {
        s.visit_item(item);
    }
}

/// Module path of a file relative to the crate root: `src/a/b.rs` and `src/a/b/mod.rs` →
/// `[a, b]`; `src/lib.rs`, `src/main.rs` and `src/bin/*.rs` are crate roots.
pub fn file_module(rel: &str) -> Vec<String> {
    let rest = rel.strip_prefix("src/").unwrap_or(rel);
    if rest == "lib.rs" || rest == "main.rs" || rest.starts_with("bin/") {
        return Vec::new();
    }
    let mut parts: Vec<String> = rest
        .trim_end_matches(".rs")
        .split('/')
        .map(str::to_string)
        .collect();
    if parts.last().is_some_and(|p| p == "mod") {
        parts.pop();
    }
    parts
}

impl CrateItems {
    /// Adds what the names in a unit stand for to its hash: the `use` declarations and the aliases of
    /// its module, the aliases of other modules and the macros of the crate.
    pub fn finish(&mut self) {
        let mut aliases: BTreeMap<String, Vec<String>> = BTreeMap::new();
        for unit in self.hashes.keys() {
            if let Some((_, name)) = unit.split_once("::{type ") {
                let name = name.trim_end_matches('}').to_string();
                aliases.entry(name).or_default().push(unit.clone());
            }
        }
        let mut finished = BTreeMap::new();
        for (name, hash) in self.hashes.iter().filter(|(u, _)| !is_name(u)) {
            let mut found: BTreeSet<&str> = BTreeSet::new();
            let mut rest = vec![name.as_str()];
            while let Some(unit) = rest.pop() {
                let Some(unit) = self.units.get(unit) else {
                    continue;
                };
                let mut add = |unit: &str| {
                    if let Some((unit, _)) = self.hashes.get_key_value(unit) {
                        if found.insert(unit) {
                            rest.push(unit);
                        }
                    }
                };
                add(&use_unit(&unit.module, "*"));
                for n in &unit.names {
                    add(&use_unit(&unit.module, n));
                    add(&macro_unit(n));
                    aliases.get(n).into_iter().flatten().for_each(|a| add(a));
                }
            }
            let hash = if found.is_empty() {
                hash.clone()
            } else {
                let mut text = hash.clone();
                for unit in found {
                    text.push_str(&format!(" {unit} {}", self.hashes[unit]));
                }
                item_hash(&text.to_token_stream(), |_| {})
            };
            finished.insert(name.clone(), hash);
        }
        self.hashes = finished;
    }

    /// The absolute path (segments after `crate`) that `path` names in `module`, following
    /// the `use` declarations of the modules.
    pub fn resolve(&self, module: &[String], path: &Path) -> Vec<String> {
        let segs: Vec<String> = path.segments.iter().map(|s| s.ident.to_string()).collect();
        self.resolve_segments(module, &segs, 0)
    }

    pub fn resolve_segments(
        &self,
        module: &[String],
        segs: &[String],
        depth: usize,
    ) -> Vec<String> {
        let Some(first) = segs.first() else {
            return module.to_vec();
        };
        match first.as_str() {
            "crate" => return segs[1..].to_vec(),
            "self" => {
                let mut out = module.to_vec();
                out.extend(segs[1..].iter().cloned());
                return out;
            }
            "super" => {
                let mut out = module.to_vec();
                let mut rest = segs;
                while rest.first().is_some_and(|s| s == "super") {
                    out.pop();
                    rest = &rest[1..];
                }
                out.extend(rest.iter().cloned());
                return out;
            }
            _ => {}
        }
        if depth < 16 {
            if let Some(u) = self.uses.get(module) {
                if let Some(target) = u.names.get(first) {
                    let mut full = target.clone();
                    full.extend(segs[1..].iter().cloned());
                    let parent = module.to_vec();
                    return self.resolve_segments(&parent, &full, depth + 1);
                }
            }
        }
        let mut local = module.to_vec();
        local.push(first.clone());
        let known_local = self.modules.contains(&local)
            || self
                .hashes
                .keys()
                .any(|k| k.starts_with(&unit_name(&local, &[])));
        if !known_local && depth < 16 {
            if let Some(u) = self.uses.get(module) {
                for g in &u.globs {
                    let mut full = g.clone();
                    full.extend(segs.iter().cloned());
                    let resolved = self.resolve_segments(module, &full, depth + 1);
                    let mut parent = resolved.clone();
                    parent.pop();
                    if self.modules.contains(&parent) {
                        return resolved;
                    }
                }
            }
        }
        let mut out = module.to_vec();
        out.extend(segs.iter().cloned());
        out
    }
}
