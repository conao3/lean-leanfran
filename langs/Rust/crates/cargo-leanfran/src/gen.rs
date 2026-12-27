//! Lean files generated from Aeneas's model: the aliases of the loops, the obligations, the
//! functions calling the Rust functions (`rs:` externs) and the `@[csimp]` replacements.

use leanfran_build::model::{LoopNode, Mode, ModelFn, SourceError};
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;

/// A line and a column.
pub type Pos = (usize, usize);

/// A file, and the start and the end of a part of it.
pub type Place = (String, Pos, Pos);

/// A declaration of Aeneas's output.
#[derive(Debug, Clone)]
pub struct AeneasDecl {
    /// The Lean name relative to the model namespace (`inv.total_loop`).
    pub lean: String,
    /// The Rust path of the docstring (`probe::inv::total`).
    pub rust: Option<String>,
    /// `loop N` of the docstring.
    pub loop_index: Option<usize>,
    /// `Source:` file, start and end (line, column).
    pub source: Option<Place>,
    /// The call of the macro that the declaration is from.
    pub expansion: Option<Place>,
    /// The text after the docstring.
    pub body: String,
}

const DECL_KEYWORDS: &[&str] = &[
    "def",
    "impl_def",
    "structure",
    "inductive",
    "axiom",
    "abbrev",
    "opaque",
    "theorem",
    "class",
    "instance",
];

fn parse_pos(s: &str) -> Option<(usize, usize)> {
    let (l, c) = s.split_once(':')?;
    Some((l.trim().parse().ok()?, c.trim().parse().ok()?))
}

/// `'src/a.rs', lines 1:0-2:3`.
fn parse_place(text: &str) -> Option<Place> {
    let (file, range) = text.trim().strip_prefix('\'')?.split_once('\'')?;
    let (a, b) = range
        .trim_start_matches(',')
        .trim()
        .strip_prefix("lines ")?
        .split_once('-')?;
    Some((file.to_string(), parse_pos(a)?, parse_pos(b)?))
}

fn decl_name(body: &str) -> Option<String> {
    let mut text = body.trim_start();
    loop {
        if let Some(rest) = text.strip_prefix("@[") {
            let mut depth = 1;
            let mut end = None;
            for (i, ch) in rest.char_indices() {
                match ch {
                    '[' => depth += 1,
                    ']' => {
                        depth -= 1;
                        if depth == 0 {
                            end = Some(i);
                            break;
                        }
                    }
                    _ => {}
                }
            }
            text = rest[end? + 1..].trim_start();
            continue;
        }
        let mut words = text.split_whitespace();
        let first = words.next()?;
        if [
            "noncomputable",
            "private",
            "protected",
            "partial",
            "unsafe",
            "public",
        ]
        .contains(&first)
        {
            text = text[first.len()..].trim_start();
            continue;
        }
        if DECL_KEYWORDS.contains(&first) {
            return words.next().map(str::to_string);
        }
        return None;
    }
}

/// The declarations of a file of Aeneas's output (`Funs.lean`, `Types.lean`), in order.
pub fn parse_aeneas(text: &str) -> Vec<AeneasDecl> {
    let mut out = Vec::new();
    let chunks: Vec<&str> = text.split("/--").collect();
    for chunk in chunks.iter().skip(1) {
        let Some((doc, body)) = chunk.split_once("-/") else {
            continue;
        };
        let Some(lean) = decl_name(body) else {
            continue;
        };
        let doc = doc.trim();
        let mut rust = None;
        let mut loop_index = None;
        let path = doc
            .strip_prefix("Trait implementation: ")
            .or_else(|| doc.strip_prefix("Trait declaration: "));
        if let Some(rest) = path.unwrap_or(doc).strip_prefix('[') {
            let mut depth = 1;
            let mut end = 0;
            for (i, ch) in rest.char_indices() {
                match ch {
                    '[' => depth += 1,
                    ']' => {
                        depth -= 1;
                        if depth == 0 {
                            end = i;
                            break;
                        }
                    }
                    _ => {}
                }
            }
            rust = Some(rest[..end].to_string());
            let after = &rest[end + 1..];
            if let Some(l) = after.trim_start_matches(':').trim().strip_prefix("loop ") {
                loop_index = l
                    .split(|c: char| !c.is_ascii_digit())
                    .next()
                    .and_then(|n| n.parse().ok());
            }
        }
        let mut places = doc
            .lines()
            .find_map(|l| l.trim().strip_prefix("Source: "))
            .into_iter()
            .flat_map(|l| l.split("; this code is generated from a macro invocation at: "))
            .map(parse_place);
        let source = places.next().flatten();
        let expansion = places.next().flatten();
        let end = body.find("\nend ").unwrap_or(body.len());
        out.push(AeneasDecl {
            lean,
            rust,
            loop_index,
            source,
            expansion,
            body: body[..end].to_string(),
        });
    }
    out
}

/// The text of a file of Aeneas's output before its declarations, the texts of the declarations,
/// with those of a `mutual` block together, and the text after them.
pub fn parts(text: &str) -> (String, Vec<String>, String) {
    let mut header = String::new();
    let mut parts: Vec<String> = Vec::new();
    let mut mutual = false;
    let mut lines: Vec<&str> = text.split_inclusive('\n').collect();
    let last = lines.iter().rposition(|l| l.starts_with("end "));
    let tail = lines.split_off(last.unwrap_or(lines.len())).concat();
    let namespace = lines.iter().position(|l| l.starts_with("namespace "));
    let first = namespace.map_or(0, |i| i + 1);
    for (i, line) in lines.iter().enumerate() {
        let starts = !mutual && (line.starts_with("/--") || line.trim_end() == "mutual");
        if i >= first && starts {
            parts.push(String::new());
            mutual = line.trim_end() == "mutual";
        } else if mutual && line.trim_end() == "end" {
            mutual = false;
        }
        parts.last_mut().unwrap_or(&mut header).push_str(line);
    }
    (header, parts, tail)
}

/// The output of rustc with the position before each error (`<file>:<line>:<column>: error: ...`).
pub fn located_errors(text: &str, shown: impl Fn(&str) -> String) -> String {
    let mut out: Vec<String> = Vec::new();
    let mut lines = text.lines().peekable();
    while let Some(line) = lines.next() {
        let error = line
            .strip_prefix("error")
            .and_then(|rest| rest.split_once(": "))
            .filter(|(code, _)| code.is_empty() || code.starts_with('['));
        let place = lines.peek().and_then(|l| l.trim().strip_prefix("--> "));
        let position = place.and_then(|p| {
            let (file, at) = p.split_at(p.find(':')?);
            Some(format!("{}{at}", shown(file)))
        });
        match (error, position) {
            (Some((code, message)), Some(position)) => {
                lines.next();
                let code = if code.is_empty() {
                    String::new()
                } else {
                    format!(" {code}")
                };
                out.push(format!("{position}: error: {message}{code}"));
            }
            _ => out.push(line.to_string()),
        }
    }
    out.join("\n")
}

/// The unit name (see [`leanfran_build::model::ModelFn::rust`]) of a Rust path of Aeneas's docstrings:
/// `probe::inv::{probe::inv::Item}::new` → `crate::inv::Item::new`,
/// `probe::inv::{impl probe::inv::Weigh for probe::inv::Item}::weight` →
/// `crate::inv::<Item as Weigh>::weight`. `None` for paths outside the crate.
pub fn aeneas_unit(path: &str, crate_ident: &str) -> Option<String> {
    let rest = path.strip_prefix(crate_ident)?.strip_prefix("::")?;
    let last = |s: &str| -> String {
        let s = s.split('<').next().unwrap_or(s).trim();
        s.rsplit("::").next().unwrap_or(s).to_string()
    };
    if let Some(open) = rest.find('{') {
        let close = rest[open..].find('}')? + open;
        let module = rest[..open].trim_end_matches("::");
        let inner = &rest[open + 1..close];
        let after = rest[close + 1..].strip_prefix("::")?;
        if after.contains('{') {
            return None;
        }
        let mut s = String::from("crate");
        if !module.is_empty() {
            s.push_str("::");
            s.push_str(module);
        }
        if let Some(imp) = inner.strip_prefix("impl ") {
            let (tr, ty) = imp.split_once(" for ")?;
            s.push_str(&format!("::<{} as {}>::{after}", last(ty), last(tr)));
        } else {
            s.push_str(&format!("::{}::{after}", last(inner)));
        }
        Some(s)
    } else {
        Some(format!("crate::{rest}"))
    }
}

const LEAN_KEYWORDS: &[&str] = &[
    "at",
    "by",
    "do",
    "else",
    "end",
    "fun",
    "have",
    "if",
    "in",
    "let",
    "match",
    "then",
    "with",
    "show",
    "from",
    "where",
    "def",
    "theorem",
    "open",
    "import",
    "namespace",
    "section",
    "for",
    "unless",
    "return",
    "mut",
    "deriving",
    "instance",
    "structure",
    "class",
    "inductive",
    "variable",
    "universe",
    "example",
    "abbrev",
    "axiom",
    "local",
    "true",
    "false",
];

/// A Lean identifier for `s`, quoted with `«»` when it is a keyword.
pub fn lean_ident(s: &str) -> String {
    if LEAN_KEYWORDS.contains(&s) {
        format!("«{s}»")
    } else {
        s.to_string()
    }
}

/// The names reserved below a model name.
pub const RESERVED_LABELS: &[&str] = &["obligation", "proof", "rs", "impl", "csimp", "spec"];

/// Lean identifiers of `text`.
fn identifiers(text: &str) -> BTreeSet<String> {
    let mut out = BTreeSet::new();
    let mut cur = String::new();
    let mut quoted = false;
    for c in text.chars() {
        if quoted {
            cur.push(c);
            if c == '»' {
                quoted = false;
            }
            continue;
        }
        if c == '«' {
            cur.push(c);
            quoted = true;
        } else if c.is_alphanumeric() || c == '_' || c == '.' || c == '\'' {
            cur.push(c);
        } else if !cur.is_empty() {
            out.insert(std::mem::take(&mut cur));
        }
    }
    if !cur.is_empty() {
        out.insert(cur);
    }
    out
}

/// The declarations that the declaration `root` (a Lean name) refers to, transitively, with `root`.
pub fn reachable<'a>(decls: &'a [AeneasDecl], root: &str) -> Vec<&'a AeneasDecl> {
    let by_name: BTreeMap<&str, &AeneasDecl> = decls.iter().map(|d| (d.lean.as_str(), d)).collect();
    let mut seen: BTreeSet<&str> = BTreeSet::new();
    let mut stack: Vec<&str> = by_name
        .get_key_value(root)
        .map(|(k, _)| *k)
        .into_iter()
        .collect();
    let mut out = Vec::new();
    while let Some(n) = stack.pop() {
        if !seen.insert(n) {
            continue;
        }
        let d = by_name[n];
        out.push(d);
        for id in identifiers(&d.body) {
            let full = id.strip_prefix("_root_.");
            let full = full.and_then(|id| id.split_once('.'));
            let mut cand = full.map_or(id.as_str(), |(_, name)| name);
            loop {
                if let Some((k, _)) = by_name.get_key_value(cand) {
                    stack.push(k);
                    break;
                }
                match cand.rfind('.') {
                    Some(i) => cand = &cand[..i],
                    None => break,
                }
            }
        }
    }
    out
}

/// The units of the crate that the model of `root` depends on.
pub fn reachable_units(decls: &[AeneasDecl], root: &str, crate_ident: &str) -> BTreeSet<String> {
    reachable(decls, root)
        .into_iter()
        .filter_map(|d| aeneas_unit(d.rust.as_deref()?, crate_ident))
        .collect()
}

/// An error that Aeneas printed, with the file and the start of its source.
#[derive(Debug, PartialEq)]
pub struct AeneasError {
    pub message: String,
    pub source: Option<(String, Pos)>,
}

/// The errors in the output of Aeneas, which colors it.
pub fn aeneas_errors(output: &str) -> Vec<AeneasError> {
    let mut text = String::new();
    let mut rest = output.split('\u{1b}');
    text.push_str(rest.next().unwrap_or(""));
    for part in rest {
        let end = part.find(|c: char| c.is_ascii_alphabetic());
        text.push_str(end.map_or("", |i| &part[i + 1..]));
    }
    let mut out = Vec::new();
    let mut lines = text.lines().peekable();
    while let Some(line) = lines.next() {
        let Some((_, message)) = line.split_once("[Error] ") else {
            continue;
        };
        let source = lines.peek().and_then(|l| {
            let (file, range) = l.strip_prefix("Source: '")?.split_once("', lines ")?;
            Some((file.to_string(), parse_pos(range.split_once('-')?.0)?))
        });
        out.push(AeneasError {
            message: message.to_string(),
            source,
        });
    }
    out
}

/// The module of the definitions in place of Aeneas's.
pub const AENEAS_STD_MODULE: &str = "LeanRustGen.Lib.AeneasStd";
pub const AENEAS_STD: &str = include_str!("AeneasStd.lean");

/// A definition of Aeneas that does not return what Rust returns, where its name follows one of
/// `after` (anywhere for none), and the definition in its place.
struct Replacement {
    name: &'static str,
    after: &'static [&'static str],
    with: &'static str,
}

const REPLACEMENTS: &[Replacement] = &[
    Replacement {
        name: "alloc.vec.Vec.insert",
        after: &[],
        with: "LeanRust.Vec.insert",
    },
    Replacement {
        name: "core.slice.index.SliceIndexRangeFromUsizeSlice",
        after: &["core.slice.Slice.get_mut"],
        with: "LeanRust.SliceIndexRangeFromUsizeSlice",
    },
];

/// The functions and the instances that take the steps of a range from its end.
const FROM_THE_END: &[&str] = &[
    "core.ops.range.Range.Insts.DoubleEndedIterator",
    "core.ops.range.Range.Insts.CoreIterTraitsDoubleEndedIterator.next_back",
    "core.ops.range.RangeInclusive.Insts.CoreIterTraitsDouble_endedDoubleEndedIterator",
    "core.ops.range.RangeInclusive.Insts.CoreIterTraitsDoubleEndedIterator.next_back",
];

const SIGNED: &[&str] = &["I8", "I16", "I32", "I64", "I128", "Isize"];

/// The text in place of the name `name` after the name `before` in Aeneas's output.
fn replaced(name: &str, before: &str) -> Option<String> {
    if let Some(r) = REPLACEMENTS
        .iter()
        .find(|r| r.name == name && (r.after.is_empty() || r.after.contains(&before)))
    {
        return Some(r.with.to_string());
    }
    let signed = |s: &str| SIGNED.contains(&s);
    let int = name.strip_suffix(".checked_rem");
    let int = int.map(|s| s.trim_start_matches("core.num."));
    if int.is_some_and(|s| signed(s.trim_start_matches("Std."))) {
        return Some("LeanRust.IScalar.checked_rem".to_string());
    }
    let int = name.strip_prefix("core.iter.range.Step");
    (FROM_THE_END.contains(&before) && int.is_some_and(signed))
        .then(|| format!("(LeanRust.IScalarStep {name})"))
}

/// `text` with the names for which `f` returns another one, from the name and the one before it.
fn map_names(text: &str, f: impl Fn(&str, &str) -> Option<String>) -> String {
    let mut out = String::new();
    let mut before = String::new();
    let mut name = String::new();
    let mut end = |name: &mut String, out: &mut String| {
        if name.is_empty() {
            return;
        }
        match f(name, &before) {
            Some(with) => out.push_str(&with),
            None => out.push_str(name),
        }
        before = std::mem::take(name);
    };
    for c in text.chars() {
        if c.is_alphanumeric() || c == '_' || c == '.' || c == '\'' {
            name.push(c);
        } else {
            end(&mut name, &mut out);
            out.push(c);
        }
    }
    end(&mut name, &mut out);
    out
}

/// The output of Aeneas with the definitions of [`AENEAS_STD`].
pub fn with_aeneas_std(text: &str) -> String {
    let import = "public import Aeneas\n";
    map_names(text, replaced).replacen(
        import,
        &format!("{import}public import {AENEAS_STD_MODULE}\n"),
        1,
    )
}

/// The functions of Aeneas whose values do not say what the Rust function returns.
const WITHOUT_MODEL: &[(&str, &str)] = &[
    ("F16", "floating-point numbers have no model"),
    ("F32", "floating-point numbers have no model"),
    ("F64", "floating-point numbers have no model"),
    ("F128", "floating-point numbers have no model"),
    (
        "core.slice.Slice.get_unchecked",
        "get_unchecked has no model",
    ),
];

/// The first parts of the names of Lean, of Aeneas's library and of [`AENEAS_STD`] in a model.
const LIBRARY: &[&str] = &[
    "Aeneas",
    "Array",
    "Bool",
    "Char",
    "ConstRawPtr",
    "ControlFlow",
    "Discriminant",
    "Error",
    "I128",
    "I16",
    "I32",
    "I64",
    "I8",
    "IScalar",
    "Int",
    "Isize",
    "Lean",
    "LeanRust",
    "List",
    "MutRawPtr",
    "Nat",
    "Never",
    "Option",
    "Ordering",
    "Prod",
    "Result",
    "SharedArray",
    "SharedSlice",
    "Slice",
    "Std",
    "Str",
    "String",
    "U128",
    "U16",
    "U32",
    "U64",
    "U8",
    "UScalar",
    "Unit",
    "Usize",
    "alloc",
    "bind",
    "cont",
    "core",
    "decide",
    "discriminant",
    "div",
    "done",
    "fail",
    "false",
    "get_target",
    "lift",
    "loop",
    "massert",
    "none",
    "not",
    "ok",
    "pure",
    "read_discriminant",
    "some",
    "std",
    "toStr",
    "true",
    "vis",
];

/// The names of functions of Aeneas's output that a function of a crate may have, with their full names.
const FULL: &[(&str, &str)] = &[
    ("fail", "Aeneas.Std.Result.fail"),
    ("lift", "Aeneas.Std.lift"),
    ("massert", "Aeneas.Std.massert"),
    ("none", "Option.none"),
    ("ok", "Aeneas.Std.Result.ok"),
    ("panic", "Aeneas.Std.Error.panic"),
    ("some", "Option.some"),
    ("toStr", "Aeneas.Std.toStr"),
];

/// The namespaces, without that of the crate, in which Lean looks up the names in a declaration.
fn namespaces(lean: &str) -> Vec<&str> {
    lean.match_indices('.').map(|(i, _)| &lean[..i]).collect()
}

/// The output of Aeneas with the full names of what Lean would take for a declaration of a namespace
/// inside the crate: Aeneas writes the names of the crate from its root. The name of a declaration
/// stays its own in it.
pub fn with_full_names(text: &str, named: &[AeneasDecl], crate_ident: &str) -> String {
    let known: BTreeSet<&str> = named.iter().map(|d| d.lean.as_str()).collect();
    let mut out = String::new();
    for (i, chunk) in text.split("/--").enumerate() {
        if i == 0 {
            out.push_str(chunk);
            continue;
        }
        out.push_str("/--");
        let Some((doc, body)) = chunk.split_once("-/") else {
            out.push_str(chunk);
            continue;
        };
        out.push_str(doc);
        out.push_str("-/");
        let lean = decl_name(body).unwrap_or_default();
        let spaces = namespaces(&lean);
        out.push_str(&map_names(body, |name, _| {
            let inner = |s: &&str| known.contains(format!("{s}.{name}").as_str());
            let own = |s: &&str| format!("{s}.{name}") == lean;
            if name == lean || spaces.iter().any(own) || !spaces.iter().any(inner) {
                return None;
            }
            if let Some((_, full)) = FULL.iter().find(|(n, _)| *n == name) {
                return Some(format!("_root_.{full}"));
            }
            known
                .contains(name)
                .then(|| format!("_root_.{crate_ident}.{name}"))
        }));
    }
    out
}

/// The declaration that Lean takes a name in `d` for, when it is not the one that Aeneas means: Lean
/// looks a name up in the namespaces of the declaration first.
pub fn captured(decls: &[AeneasDecl], d: &AeneasDecl) -> Option<String> {
    let known: BTreeSet<&str> = decls.iter().map(|d| d.lean.as_str()).collect();
    let names = identifiers(&d.body);
    let spaces: Vec<&str> = d
        .lean
        .match_indices('.')
        .map(|(i, _)| &d.lean[..i])
        .collect();
    for name in names.iter().filter(|n| **n != d.lean) {
        let library = LIBRARY.contains(&name.split('.').next().unwrap_or(name));
        if library && known.contains(name.as_str()) {
            return Some(name.clone());
        }
        let inner = spaces.iter().rev().map(|s| format!("{s}.{name}"));
        let mut inner = inner.take_while(|n| *n != d.lean);
        if let Some(inner) = inner.find(|n| known.contains(n.as_str())) {
            if library || known.contains(name.as_str()) {
                return Some(inner);
            }
        }
    }
    None
}

/// The functions of Aeneas that clone a value more often than Rust.
const CLONES: &[&str] = &[
    "alloc.vec.Vec.resize",
    "alloc.vec.from_elem",
    "alloc.vec.from_elem_global",
    "core.slice.Slice.fill",
];

/// The instances of Aeneas without the `clone_from` and the `ne` of the elements.
const CLONE_INSTANCES: &[&str] = &[
    "core.array.CloneArray.clone_from",
    "core.clone.CloneArray",
    "core.clone.CloneBox",
    "core.clone.CloneallocvecVec",
];
const EQUALITY_INSTANCES: &[&str] = &[
    "alloc.boxed.PartialEqBox.eq",
    "alloc.vec.partial_eq.PartialEqVec.eq",
    "core.cmp.PartialEqBox",
    "core.cmp.PartialEqVec",
];

/// A `Clone` or a `PartialEq` of the crate that no `derive` wrote.
pub struct Handwritten {
    pub clone: bool,
    pub clone_from: bool,
    pub eq: bool,
    pub ne: bool,
}

/// Why the model `d` does not return what the Rust function returns: what it uses of Aeneas, with
/// the implementations that the model of the function has.
pub fn unfaithful(d: &AeneasDecl, written: &Handwritten) -> Option<String> {
    let names = identifiers(&d.body);
    let names: BTreeSet<&str> = names.iter().map(|n| n.trim_start_matches("Std.")).collect();
    let any = |of: &[&str]| of.iter().any(|n| names.contains(n));
    if let Some((_, reason)) = WITHOUT_MODEL.iter().find(|(n, _)| names.contains(n)) {
        return Some(reason.to_string());
    }
    if written.clone && any(CLONES) {
        return Some("vec![x; n], resize and fill have no model with a Clone that is not derived: Rust moves x to the last element".to_string());
    }
    if written.clone_from && any(CLONE_INSTANCES) {
        return Some(
            "the Clone of an array, a Vec or a Box has no model with a clone_from of the elements"
                .to_string(),
        );
    }
    if written.ne && any(EQUALITY_INSTANCES) {
        return Some(
            "the PartialEq of a Vec or a Box has no model with an ne of the elements".to_string(),
        );
    }
    if written.eq && names.contains("core.slice.Slice.contains") {
        return Some("contains has no model with a PartialEq that is not derived: Rust compares the element with the argument".to_string());
    }
    if names.contains("alloc.vec.Vec.with_capacity") && !capacities_exist(&d.body) {
        return Some("with_capacity panics above isize::MAX bytes, and its model does not: use Vec::new, or a sum of constants and lengths".to_string());
    }
    let range = "core.slice.index.SliceIndexRangeFromUsizeSlice";
    (names.contains(range) && !range_from_read(&d.body, range)).then(|| {
        "a range without an end has no model as the index of a generic function".to_string()
    })
}

/// `true` when every argument of `with_capacity` is a sum of constants and lengths of a slice or a
/// `Vec`.
fn capacities_exist(body: &str) -> bool {
    fn exists(body: &str, a: &str, depth: usize) -> bool {
        let lengths = ["Slice.len", "alloc.vec.Vec.len"];
        if a.ends_with("#usize")
            || lengths
                .iter()
                .any(|f| body.contains(&format!("let {a} := {f} ")))
        {
            return true;
        }
        let sum = body.split(&format!("let {a} ← ")).nth(1);
        let sum = sum.and_then(|s| s.lines().next());
        let parts = sum.and_then(|s| s.split_once(" + "));
        depth < 8
            && parts.is_some_and(|(x, y)| {
                exists(body, x.trim(), depth + 1) && exists(body, y.trim(), depth + 1)
            })
    }
    let mut calls = body.match_indices("alloc.vec.Vec.with_capacity");
    calls.all(|(i, name)| {
        let line = body[i + name.len()..].lines().next().unwrap_or("");
        let argument = line.trim_end_matches(')').split_whitespace().next_back();
        argument.is_some_and(|a| exists(body, a, 0))
    })
}

/// `true` when `name` is the argument of the functions that do not need its `get_mut` only.
fn range_from_read(body: &str, name: &str) -> bool {
    let heads = [
        "alloc.vec.Vec.index",
        "alloc.vec.Vec.index_mut",
        "core.ops.index.IndexMutSlice",
        "core.ops.index.IndexSlice",
        "core.slice.Slice.get",
        "core.slice.index.Slice.index",
        "core.slice.index.Slice.index_mut",
    ];
    body.match_indices(name).all(|(i, _)| {
        let before = body[..i].trim_end().trim_end_matches('(').trim_end();
        let start = before
            .rfind(|c: char| !(c.is_alphanumeric() || c == '_' || c == '.'))
            .map_or(0, |i| i + 1);
        let after = &body[i + name.len()..];
        heads.contains(&&before[start..]) || after.starts_with('.')
    })
}

/// `text` with the names that Aeneas writes without targets for those of `target` (`f.«<target>»`, and
/// `f.«<target>_loop»` for the loop of `f`).
fn without_target(text: &str, target: &str) -> String {
    let suffixed = format!(".«{target}");
    let mut parts = text.split(&suffixed);
    let mut out = parts.next().unwrap_or("").to_string();
    for part in parts {
        let (suffix, rest) = part.split_once('»').unwrap_or((part, ""));
        out.push_str(suffix);
        out.push_str(rest);
    }
    out
}

/// The declarations, by their names without targets, whose Lean text differs between `targets` in the
/// output of Aeneas for both, and those of `all` that it does not have.
pub fn differing(decls: &[AeneasDecl], targets: [&str; 2], all: &[AeneasDecl]) -> BTreeSet<String> {
    let of = |target: &str| -> BTreeMap<String, String> {
        let own = decls.iter().filter_map(|d| {
            let name = without_target(&d.lean, target);
            let body: String = without_target(&d.body, target).split_whitespace().collect();
            (name != d.lean).then_some((name, body))
        });
        own.collect()
    };
    let [a, b] = targets.map(of);
    let differs = |name: &&String| a.get(*name) != b.get(*name);
    let mut out: BTreeSet<String> = a.keys().chain(b.keys()).filter(differs).cloned().collect();
    let plain: BTreeSet<&str> = decls.iter().map(|d| d.lean.as_str()).collect();
    let known = |n: &str| plain.contains(n) || a.contains_key(n);
    out.extend(all.iter().map(|d| d.lean.clone()).filter(|n| !known(n)));
    out
}

/// `true` for a function whose body Aeneas could not translate.
pub fn untranslated(d: &AeneasDecl) -> bool {
    d.body.lines().any(|l| l.trim() == "sorry")
}

/* Loops */

#[derive(Debug, Clone, PartialEq)]
struct AeneasLoop {
    name: String,
    path: Vec<usize>,
    end: Option<(usize, usize)>,
    file: Option<String>,
}

/// The loops of the model `lean` (`<f>_loop`, `<f>_loop0`, `<f>_loop1_loop0`, …) with their
/// position paths.
fn aeneas_loops(decls: &[AeneasDecl], lean: &str) -> Vec<AeneasLoop> {
    let mut out = Vec::new();
    for d in decls {
        if d.loop_index.is_none() {
            continue;
        }
        let Some(suffix) = d.lean.strip_prefix(lean) else {
            continue;
        };
        let path = if suffix == "_loop" {
            Some(vec![0])
        } else {
            let mut path = Vec::new();
            let mut ok = !suffix.is_empty();
            for part in suffix.split("_loop").skip(1) {
                match part.parse::<usize>() {
                    Ok(n) => path.push(n),
                    Err(_) => ok = false,
                }
            }
            if suffix.split("_loop").next() != Some("") {
                ok = false;
            }
            ok.then_some(path)
        };
        if let Some(path) = path {
            out.push(AeneasLoop {
                name: d.lean.clone(),
                path,
                end: d.source.as_ref().map(|s| s.2),
                file: d.source.as_ref().map(|s| s.0.clone()),
            });
        }
    }
    out.sort_by(|a, b| a.path.cmp(&b.path));
    out
}

fn show_rust_tree(nodes: &[LoopNode], depth: usize, out: &mut String) {
    for n in nodes {
        match n {
            LoopNode::Loop {
                label,
                line,
                children,
                ..
            } => {
                let l = label
                    .as_deref()
                    .map(|l| format!("'{l}"))
                    .unwrap_or("(no label)".into());
                let _ = writeln!(out, "{}{l} (line {line})", "  ".repeat(depth + 1));
                show_rust_tree(children, depth + 1, out);
            }
            LoopNode::Macro { start, .. } => {
                let _ = writeln!(
                    out,
                    "{}macro call (line {})",
                    "  ".repeat(depth + 1),
                    start.0
                );
            }
        }
    }
}

fn in_span(p: (usize, usize), start: (usize, usize), end: (usize, usize)) -> bool {
    p >= start && p <= end
}

fn macro_spans(nodes: &[LoopNode], out: &mut Vec<(Pos, Pos)>) {
    for n in nodes {
        match n {
            LoopNode::Macro { start, end } => out.push((*start, *end)),
            LoopNode::Loop { children, .. } => macro_spans(children, out),
        }
    }
}

/// Matches the Rust loops (without macro calls) with the Aeneas loops at `prefix`.
fn match_loops(
    nodes: &[LoopNode],
    loops: &[AeneasLoop],
    prefix: &[usize],
    labels: &mut Vec<String>,
    out: &mut Vec<(Vec<String>, String)>,
) -> bool {
    let rust: Vec<&LoopNode> = nodes
        .iter()
        .filter(|n| matches!(n, LoopNode::Loop { .. }))
        .collect();
    let mut children: Vec<&AeneasLoop> = loops
        .iter()
        .filter(|l| l.path.len() == prefix.len() + 1 && l.path.starts_with(prefix))
        .collect();
    children.sort_by_key(|l| l.path[prefix.len()]);
    if rust.len() != children.len() {
        return false;
    }
    for (r, a) in rust.iter().zip(children) {
        let LoopNode::Loop {
            label,
            children: rc,
            ..
        } = r
        else {
            continue;
        };
        labels.push(label.clone().unwrap_or_default());
        out.push((labels.clone(), a.name.clone()));
        let ok = match_loops(rc, loops, &a.path, labels, out);
        labels.pop();
        if !ok {
            return false;
        }
    }
    true
}

/// The aliases of the loops of `f` (model `lean`): label paths and Aeneas names.
pub fn loop_aliases(
    f: &ModelFn,
    decls: &[AeneasDecl],
    lean: &str,
) -> Result<Vec<(Vec<String>, String)>, SourceError> {
    fn unlabeled(nodes: &[LoopNode]) -> Option<(usize, usize)> {
        for n in nodes {
            if let LoopNode::Loop {
                label,
                line,
                column,
                children,
            } = n
            {
                if label.is_none() {
                    return Some((*line, *column));
                }
                if let Some(p) = unlabeled(children) {
                    return Some(p);
                }
            }
        }
        None
    }
    if let Some((line, col)) = unlabeled(&f.loops) {
        return Err(SourceError {
            line,
            column: col,
            ..f.error("a loop of the modelled function has no label; add one (`'name: for ..`) to name it in Lean")
        });
    }
    let mut spans = Vec::new();
    macro_spans(&f.loops, &mut spans);
    let all = aeneas_loops(decls, lean);
    let in_macro: Vec<&AeneasLoop> = all
        .iter()
        .filter(|l| {
            l.file
                .as_deref()
                .is_some_and(|x| x == f.file || x.ends_with(&format!("/{}", f.file)))
                && l.end
                    .is_some_and(|e| spans.iter().any(|(s, t)| in_span(e, *s, *t)))
        })
        .collect();
    let loops: Vec<AeneasLoop> = all
        .iter()
        .filter(|l| !in_macro.iter().any(|m| l.path.starts_with(&m.path)))
        .cloned()
        .collect();
    let mut out = Vec::new();
    if !match_loops(&f.loops, &loops, &[], &mut Vec::new(), &mut out) || out.len() != loops.len() {
        let mut rust = String::new();
        show_rust_tree(&f.loops, 0, &mut rust);
        let mut lean_tree = String::new();
        for l in &all {
            let _ = writeln!(lean_tree, "{}{}", "  ".repeat(l.path.len()), l.name);
        }
        return Err(f.error(format!(
            "the loops of the function do not match its Lean model\n  Rust:\n{rust}  Aeneas:\n{lean_tree}"
        )));
    }
    for (labels, _) in &out {
        if let Some(r) = labels
            .iter()
            .find(|l| RESERVED_LABELS.contains(&l.as_str()))
        {
            return Err(f.error(format!("the loop label '{r} is reserved; rename it")));
        }
    }
    Ok(out)
}

/* Obligations */

/// A resolved spec of an obligation.
#[derive(Debug, Clone)]
pub struct Spec {
    /// The Lean name of the spec.
    pub lean: String,
    /// `true` for a function returning `Bool` (a Rust path), `false` for a `Prop`.
    pub boolean: bool,
    /// Named arguments after the others: the type arguments of a polymorphic spec (`(α := T)`).
    pub named: Vec<String>,
}

/// The parameter names of a model in Lean.
pub fn lean_params(f: &ModelFn) -> Vec<String> {
    f.sig.params.iter().map(|p| lean_ident(&p.name)).collect()
}

fn result_parts(f: &ModelFn, res: &str) -> Vec<String> {
    let n = usize::from(f.sig.ret.is_some()) + f.sig.muts().len();
    match n {
        0 => Vec::new(),
        1 => vec![res.to_string()],
        _ => (0..n)
            .map(|i| {
                let mut s = format!("{res}{}", ".2".repeat(i));
                if i + 1 < n {
                    s.push_str(".1");
                }
                s
            })
            .collect(),
    }
}

fn spec_call(spec: &Spec, args: &[String]) -> String {
    let mut all: Vec<&str> = vec![spec.lean.as_str()];
    all.extend(args.iter().map(String::as_str));
    all.extend(spec.named.iter().map(String::as_str));
    all.join(" ")
}

fn applied(spec: &Spec, args: &[String]) -> String {
    let call = spec_call(spec, args);
    if spec.boolean {
        format!("{call} = true")
    } else {
        call
    }
}

/// The parts of the obligation of a generic function before the arguments: the binders of the
/// type parameters, the instances and the hypotheses on them (`∀ {T : Type} [LinearOrder T]
/// (ord : core.cmp.Ord T) [LeanRust.OrdModel ord], `), and the instance arguments of the model.
#[derive(Debug, Clone, Default)]
pub struct GenericParts {
    pub binders: String,
    pub insts: Vec<String>,
}

/// The statement of an obligation: `∀ args, pre args = true → M args ⦃ r => post args r = true ⦄`
/// for `ensures`, `∀ args, M args = ok (spec args)` for `refines` (a label `refines` or
/// `refines.<type>`).
pub fn obligation_statement(
    f: &ModelFn,
    lean: &str,
    label: &str,
    spec: &Spec,
    requires: Option<&Spec>,
    generic: &GenericParts,
) -> String {
    let params = lean_params(f);
    let binders = if params.is_empty() {
        String::new()
    } else {
        format!("∀ {}, ", params.join(" "))
    };
    let pre = requires
        .map(|r| format!("{} → ", applied(r, &params)))
        .unwrap_or_default();
    let mut call_args = generic.insts.clone();
    call_args.extend(params.iter().cloned());
    let call = if call_args.is_empty() {
        lean.to_string()
    } else {
        format!("{lean} {}", call_args.join(" "))
    };
    let mut res = "res".to_string();
    while params.contains(&res) {
        res.push('\'');
    }
    let body = if label.split('.').next() == Some("refines") {
        let s = if params.is_empty() && spec.named.is_empty() {
            spec.lean.clone()
        } else {
            format!("({})", spec_call(spec, &params))
        };
        format!("{call} = _root_.Aeneas.Std.Result.ok {s}")
    } else {
        let mut args = params.clone();
        args.extend(result_parts(f, &res));
        format!("{call} ⦃ {res} => {} ⦄", applied(spec, &args))
    };
    format!("{}{binders}{pre}{body}", generic.binders)
}

/* Generic functions */

/// A binder of the signature of a definition of Aeneas's output.
#[derive(Debug, Clone, PartialEq)]
pub struct Binder {
    pub name: String,
    pub ty: String,
    /// `{..}` (a type parameter).
    pub implicit: bool,
}

/// The binders of the definition at the start of `body` (`def f {T : Type _} (inst : ..) (a : T)
/// : Result T := ..`), up to the colon of its type.
pub fn decl_binders(body: &str) -> Vec<Binder> {
    let Some(start) = body.find("def ") else {
        return Vec::new();
    };
    let rest = &body[start + 4..];
    let rest = rest.trim_start();
    let name_end = rest
        .find(|c: char| c.is_whitespace() || c == '(' || c == '{' || c == '[' || c == ':')
        .unwrap_or(rest.len());
    let mut chars = rest[name_end..].chars().peekable();
    let mut out = Vec::new();
    loop {
        while chars.peek().is_some_and(|c| c.is_whitespace()) {
            chars.next();
        }
        let Some(&open) = chars.peek() else { break };
        if !matches!(open, '(' | '{' | '[') {
            break;
        }
        chars.next();
        let mut depth = 1;
        let mut text = String::new();
        for c in chars.by_ref() {
            if c == '(' || c == '{' || c == '[' {
                depth += 1;
            } else if c == ')' || c == '}' || c == ']' {
                depth -= 1;
                if depth == 0 {
                    break;
                }
            }
            text.push(c);
        }
        let Some((names, ty)) = text.split_once(':') else {
            continue;
        };
        let ty = ty.split_whitespace().collect::<Vec<_>>().join(" ");
        for n in names.split_whitespace() {
            out.push(Binder {
                name: n.to_string(),
                ty: ty.clone(),
                implicit: open == '{',
            });
        }
    }
    out
}

/// The Lean classes of a trait structure of Aeneas (the head of the type of an instance
/// binder): the classes of the type parameter and the class of the laws of the instance.
pub fn law_classes(trait_struct: &str) -> Option<(&'static [&'static str], &'static str)> {
    Some(match trait_struct {
        "core.cmp.PartialEq" => (&["DecidableEq"], "LeanRust.PartialEqModel"),
        "core.cmp.Eq" => (&["DecidableEq"], "LeanRust.PartialEqModel"),
        "core.cmp.PartialOrd" => (&["Preorder", "DecidableRel"], "LeanRust.PartialOrdModel"),
        "core.cmp.Ord" => (&["LinearOrder"], "LeanRust.OrdModel"),
        "core.clone.Clone" => (&[], "LeanRust.CloneModel"),
        "core.marker.Copy" => (&[], ""),
        "core.default.Default" => (&["Inhabited"], "LeanRust.DefaultModel"),
        _ => return None,
    })
}

/// The obligation parts of a generic model from the binders of Aeneas's definition: every
/// type parameter with the classes its bounds need, every instance followed by the hypothesis
/// of its laws. `values` are the parameters of the Rust function.
pub fn generic_parts(binders: &[Binder], values: &[String]) -> Result<GenericParts, String> {
    let mut params: Vec<(String, Vec<&'static str>)> = Vec::new();
    let mut insts = Vec::new();
    let mut hyps = Vec::new();
    for b in binders {
        if b.implicit {
            if b.ty.starts_with("Type") {
                params.push((b.name.clone(), Vec::new()));
            }
            continue;
        }
        if values.contains(&b.name) {
            continue;
        }
        let mut words = b.ty.split_whitespace();
        let Some(head) = words.next() else { continue };
        let args: Vec<&str> = words.collect();
        let Some(first) = args.first() else { continue };
        let Some(p) = params.iter_mut().find(|(n, _)| n == first) else {
            continue;
        };
        let Some((classes, law)) = law_classes(head) else {
            return Err(format!(
                "the trait bound `{}` has no law class (LeanRust.*Model): use `obligations = per_instance`",
                b.ty
            ));
        };
        if args.iter().any(|a| a != first) {
            return Err(format!(
                "the trait bound `{}` relates two types: use `obligations = per_instance`",
                b.ty
            ));
        }
        for c in classes {
            if !p.1.contains(c) {
                p.1.push(c);
            }
        }
        insts.push(b.name.clone());
        let target = if head == "core.cmp.Eq" {
            format!("{}.partialEqInst", b.name)
        } else {
            b.name.clone()
        };
        let hyp = if law.is_empty() {
            String::new()
        } else {
            format!(" [{law} {target}]")
        };
        hyps.push(format!("({} : {}){hyp}", b.name, b.ty));
    }
    let mut text = String::new();
    for (n, classes) in &params {
        let _ = write!(text, "{{{n} : Type}} ");
        let linear = classes.contains(&"LinearOrder");
        let preorder = classes.contains(&"Preorder");
        if linear {
            let _ = write!(text, "[LinearOrder {n}] ");
        } else if preorder {
            let _ = write!(text, "[Preorder {n}] [DecidableRel (α := {n}) (· ≤ ·)] ");
        }
        if classes.contains(&"DecidableEq") && !linear {
            let _ = write!(text, "[DecidableEq {n}] ");
        }
        if classes.contains(&"Inhabited") {
            let _ = write!(text, "[Inhabited {n}] ");
        }
    }
    for h in &hyps {
        text.push_str(h);
        text.push(' ');
    }
    Ok(GenericParts {
        binders: if text.is_empty() {
            String::new()
        } else {
            format!("∀ {}, ", text.trim_end())
        },
        insts,
    })
}

/// The suffix of Aeneas's instances of a Rust type of its library (`U32` in
/// `core.cmp.OrdU32`): the scalars, `bool` and `()`.
pub fn library_type(rust: &str) -> Option<&'static str> {
    Some(match rust {
        "u8" => "U8",
        "u16" => "U16",
        "u32" => "U32",
        "u64" => "U64",
        "u128" => "U128",
        "usize" => "Usize",
        "i8" => "I8",
        "i16" => "I16",
        "i32" => "I32",
        "i64" => "I64",
        "i128" => "I128",
        "isize" => "Isize",
        "bool" => "Bool",
        "()" => "Unit",
        _ => return None,
    })
}

/// The traits Aeneas's library implements for each [`library_type`]: the scalars implement all
/// of [`law_classes`], `bool` `PartialEq`, `Clone` and `Copy`, `()` `PartialEq`.
pub fn library_instance(trait_struct: &str, rust: &str) -> Option<String> {
    let ty = library_type(rust)?;
    let ok = match ty {
        "Bool" => matches!(
            trait_struct,
            "core.cmp.PartialEq" | "core.clone.Clone" | "core.marker.Copy"
        ),
        "Unit" => trait_struct == "core.cmp.PartialEq",
        _ => law_classes(trait_struct).is_some(),
    };
    ok.then(|| format!("{trait_struct}{ty}"))
}

/// The first line of the Lean files of `cargo leanfran`.
pub fn lean_header() -> String {
    format!(
        "-- Code generated by leanfran --lang rust (generator {}). DO NOT EDIT.\n",
        leanfran_build::GENERATOR_VERSION
    )
}

/// The module of the laws of the traits of Rust (`AeneasModel.lean`).
pub const AENEAS_MODEL_MODULE: &str = "LeanRustGen.Lib.AeneasModel";

/// The Lean module of the model's functions.
pub fn model_module(crate_ident: &str) -> String {
    format!("LeanRustGen.Model.{crate_ident}.Funs")
}

/// The files of the model for the declarations that Aeneas does not translate: its template, the
/// file of the workspace, and the module of the project that defines them.
pub const EXTERNALS: [(&str, &str, &str); 2] = [
    ("FunsExternal_Template", "FunsExternal", "Proofs.External"),
    (
        "TypesExternal_Template",
        "TypesExternal",
        "Proofs.ExternalTypes",
    ),
];

/// The Lean module of the functions that Aeneas does not translate.
pub fn externals_module(crate_ident: &str) -> String {
    format!("LeanRustGen.Model.{crate_ident}.FunsExternal")
}

/// `<prefix>.<crate>.<module path>` (`LeanRustGen.Obligation.probe.inv`).
pub fn module_of(prefix: &str, crate_ident: &str, module: &[String]) -> String {
    let mut s = format!("LeanRustGen.{prefix}.{crate_ident}");
    for m in module {
        s.push('.');
        s.push_str(&lean_ident(m));
    }
    s
}

fn valid_module_segment(seg: &str) -> Option<&str> {
    if let Some(inner) = seg.strip_prefix('«').and_then(|s| s.strip_suffix('»')) {
        if inner.is_empty()
            || inner == "."
            || inner == ".."
            || inner
                .chars()
                .any(|c| matches!(c, '«' | '»' | '/' | '\\' | ':') || c.is_control())
        {
            return None;
        }
        return Some(inner);
    }
    let mut chars = seg.chars();
    let first = chars.next()?;
    if first.is_ascii_digit() || !(first.is_alphabetic() || first == '_') {
        return None;
    }
    if !chars.all(|c| c.is_alphanumeric() || matches!(c, '_' | '\'' | '?' | '!')) {
        return None;
    }
    Some(seg)
}

/// Validates a Lean module name and returns its path relative to the package.
pub fn try_module_path(module: &str) -> Result<std::path::PathBuf, String> {
    if module.is_empty() {
        return Err("empty Lean module name".to_string());
    }
    let mut raw_parts: Vec<&str> = Vec::new();
    let mut start = 0;
    let mut in_quote = false;
    for (i, ch) in module.char_indices() {
        match ch {
            '«' if !in_quote => in_quote = true,
            '»' if in_quote => in_quote = false,
            '«' | '»' => return Err(format!("invalid Lean module name '{module}'")),
            '.' if !in_quote => {
                raw_parts.push(&module[start..i]);
                start = i + 1;
            }
            _ => {}
        }
    }
    if in_quote {
        return Err(format!("invalid Lean module name '{module}'"));
    }
    raw_parts.push(&module[start..]);
    let mut clean: Vec<&str> = Vec::with_capacity(raw_parts.len());
    for part in raw_parts {
        let Some(seg) = valid_module_segment(part) else {
            return Err(format!("invalid Lean module name '{module}'"));
        };
        clean.push(seg);
    }
    let mut p = std::path::PathBuf::new();
    let (last, parents) = clean
        .split_last()
        .ok_or_else(|| format!("invalid Lean module name '{module}'"))?;
    for dir in parents {
        p.push(dir);
    }
    p.push(format!("{last}.lean"));
    Ok(p)
}

/// The path of the file of a Lean module relative to the package.
pub fn module_path(module: &str) -> std::path::PathBuf {
    try_module_path(module).unwrap_or_else(|e| panic!("{e}"))
}

/// The Rust expression of the `rs:` extern of `f`: `rs:crate::a::f(_,&)`, with `->()` when it
/// returns `()`. `types` are the types of the type parameters of a generic function.
pub fn rust_extern(
    f: &ModelFn,
    self_path: Option<&str>,
    trait_path: Option<&str>,
    types: &[String],
) -> String {
    let fish = |ts: &[String]| {
        if ts.is_empty() {
            String::new()
        } else {
            format!("::<{}>", ts.join(", "))
        }
    };
    let (outer, own) = types.split_at(f.sig.impl_generics.min(types.len()));
    let (outer, own) = (fish(outer), fish(own));
    let mut module = String::from("crate");
    for m in &f.module {
        module.push_str("::");
        module.push_str(m);
    }
    let path = match (self_path, trait_path) {
        (Some(t), Some(tr)) => format!("<{t}{outer} as {tr}>::{}{own}", f.name),
        (Some(t), None) => format!("{t}{outer}::{}{own}", f.name),
        _ => format!("{module}::{}{own}", f.name),
    };
    let modes: Vec<&str> = f
        .sig
        .params
        .iter()
        .map(|p| match p.mode {
            Mode::Value => "_",
            Mode::Ref => "&",
            Mode::RefMut => "&mut",
        })
        .collect();
    let unit = if f.sig.ret.is_none() && !f.sig.muts().is_empty() {
        "->()"
    } else {
        ""
    };
    format!("rs:{path}({}){unit}", modes.join(","))
}

/// The instance of the trait structure `trait_struct` for the crate's type `rust` (its last
/// path segment) in Aeneas's output `funs`: `def Id.Insts.CoreCmpOrd : core.cmp.Ord Id := {`.
pub fn crate_instance(funs: &str, trait_struct: &str, rust: &str) -> Option<String> {
    let ty = rust.rsplit("::").next()?.split('<').next()?;
    for line in funs.lines() {
        let Some(rest) = line.strip_prefix("def ") else {
            continue;
        };
        let Some((name, sig)) = rest.split_once(" : ") else {
            continue;
        };
        let mut words = sig.split_whitespace();
        if words.next() != Some(trait_struct) {
            continue;
        }
        let Some(arg) = words.next() else { continue };
        if arg.rsplit('.').next() == Some(ty) {
            return Some(name.trim().to_string());
        }
    }
    None
}

fn strip_lean_comments(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    let mut chars = text.chars().peekable();
    let mut block_depth = 0usize;
    let mut in_line_comment = false;
    let mut in_string = false;
    let mut in_quote = false;
    while let Some(c) = chars.next() {
        if in_line_comment {
            if c == '\n' {
                in_line_comment = false;
                out.push('\n');
            }
            continue;
        }
        if block_depth > 0 {
            if c == '/' && chars.peek() == Some(&'-') {
                chars.next();
                block_depth += 1;
            } else if c == '-' && chars.peek() == Some(&'/') {
                chars.next();
                block_depth -= 1;
                if block_depth == 0 {
                    out.push(' ');
                }
            } else if c == '\n' {
                out.push('\n');
            }
            continue;
        }
        if in_string {
            out.push(c);
            if c == '\\' {
                if let Some(escaped) = chars.next() {
                    out.push(escaped);
                }
            } else if c == '"' {
                in_string = false;
            }
            continue;
        }
        if in_quote {
            out.push(c);
            if c == '»' {
                in_quote = false;
            }
            continue;
        }
        if c == '-' && chars.peek() == Some(&'-') {
            chars.next();
            in_line_comment = true;
            continue;
        }
        if c == '/' && chars.peek() == Some(&'-') {
            chars.next();
            block_depth = 1;
            continue;
        }
        if c == '"' {
            in_string = true;
        } else if c == '«' {
            in_quote = true;
        }
        out.push(c);
    }
    out
}

fn split_lean_tokens(line: &str) -> Vec<String> {
    let mut tokens = Vec::new();
    let mut cur = String::new();
    let mut in_quote = false;
    for c in line.chars() {
        if in_quote {
            cur.push(c);
            if c == '»' {
                in_quote = false;
            }
        } else if c.is_whitespace() {
            if !cur.is_empty() {
                tokens.push(std::mem::take(&mut cur));
            }
        } else {
            if c == '«' {
                in_quote = true;
            }
            cur.push(c);
        }
    }
    if !cur.is_empty() {
        tokens.push(cur);
    }
    tokens
}

/// The modules that the Lean source `text` imports.
pub fn imports(text: &str) -> Vec<String> {
    let cleaned = strip_lean_comments(text);
    let mut out = Vec::new();
    for line in cleaned.lines() {
        let tokens = split_lean_tokens(line);
        let mut idx = 0;
        while idx < tokens.len() && matches!(tokens[idx].as_str(), "public" | "private" | "meta") {
            idx += 1;
        }
        if tokens.get(idx).map(String::as_str) != Some("import") {
            continue;
        }
        idx += 1;
        if tokens.get(idx).map(String::as_str) == Some("all") {
            idx += 1;
        }
        out.extend(tokens[idx..].iter().cloned());
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    fn decl(lean: &str, body: &str) -> AeneasDecl {
        AeneasDecl {
            lean: lean.to_string(),
            rust: Some(format!("c::{}", lean.replace('.', "::"))),
            loop_index: None,
            source: None,
            expansion: None,
            body: body.to_string(),
        }
    }

    #[test]
    fn the_definitions_in_place_of_those_of_aeneas() {
        let text = "module\npublic import Aeneas\npublic import A.Types\n";
        assert_eq!(
            with_aeneas_std(text),
            "module\npublic import Aeneas\npublic import LeanRustGen.Lib.AeneasStd\npublic import A.Types\n"
        );
        for (from, to) in [
            (
                "core.slice.Slice.get_mut\n (core.slice.index.SliceIndexRangeFromUsizeSlice T) s",
                "core.slice.Slice.get_mut\n (LeanRust.SliceIndexRangeFromUsizeSlice T) s",
            ),
            (
                "core.slice.Slice.get (core.slice.index.SliceIndexRangeFromUsizeSlice T) s",
                "core.slice.Slice.get (core.slice.index.SliceIndexRangeFromUsizeSlice T) s",
            ),
            ("ok (I8.checked_rem a b)", "ok (LeanRust.IScalar.checked_rem a b)"),
            ("ok (U8.checked_rem a b)", "ok (U8.checked_rem a b)"),
            (
                "(core.ops.range.Range.Insts.DoubleEndedIterator\n core.iter.range.StepI8) r",
                "(core.ops.range.Range.Insts.DoubleEndedIterator\n (LeanRust.IScalarStep core.iter.range.StepI8)) r",
            ),
            (
                "IteratorRange.next core.iter.range.StepI8 r",
                "IteratorRange.next core.iter.range.StepI8 r",
            ),
            ("alloc.vec.Vec.insert v i x", "LeanRust.Vec.insert v i x"),
        ] {
            assert_eq!(with_aeneas_std(from), to);
        }
    }

    #[test]
    fn the_declarations_that_differ_between_targets() {
        let decls = [
            decl("f.«a»", "def f.«a» : R := do\n ok 64"),
            decl("f.«b»", "def f.«b» : R := do\n  ok 32"),
            decl("g.«a»", "def g.«a» : R := do\n  core.MAX.«a»"),
            decl("g.«b»", "def g.«b» : R :=\n do core.MAX.«b»"),
            decl("h", "def h : R := g"),
            decl("l.«a»", "def l.«a» : R := l.«a_loop» core.MAX.«a»"),
            decl("l.«b»", "def l.«b» : R := l.«b_loop» core.MAX.«b»"),
            decl("l.«a_loop»", "def l.«a_loop» : R := ok 1"),
            decl("l.«b_loop»", "def l.«b_loop» : R := ok 1"),
        ];
        let all = ["f", "g", "h", "i", "l", "l_loop"].map(|n| decl(n, ""));
        let found = differing(&decls, ["a", "b"], &all);
        assert_eq!(found, BTreeSet::from(["f".to_string(), "i".to_string()]));
    }

    #[test]
    fn the_names_that_lean_takes_for_others() {
        let decls = [
            decl("limit", "def limit : R := ok 1"),
            decl("m.limit", "def m.limit : R := ok 2"),
            decl("m.f", "def m.f : R := limit"),
            decl("m.g", "def m.g : R := m.limit"),
            decl("n.ok", "def n.ok : R := fail panic"),
            decl("n.f", "def n.f : R := ok 1"),
            decl("o.f", "def o.f : R := ok 1"),
        ];
        let found: Vec<_> = decls.iter().map(|d| captured(&decls, d)).collect();
        let some = |s: &str| Some(s.to_string());
        assert_eq!(
            found,
            [None, None, some("m.limit"), None, None, some("n.ok"), None]
        );
        let text: Vec<String> = decls
            .iter()
            .map(|d| format!("/-- [c::{}] -/\n{}\n", d.lean, d.body))
            .collect();
        let full = with_full_names(&text.concat(), &decls, "c");
        let decls = parse_aeneas(&full);
        assert_eq!(decls[2].body.trim(), "def m.f : R := _root_.c.limit");
        assert_eq!(
            decls[5].body.trim(),
            "def n.f : R := _root_.Aeneas.Std.Result.ok 1"
        );
        assert!(decls.iter().all(|d| captured(&decls, d).is_none()));
        let reached: Vec<_> = reachable(&decls, "m.f").iter().map(|d| &d.lean).collect();
        assert_eq!(reached, ["m.f", "limit"]);
    }

    const MAX_OF: &str = "def max_of
      {T : Type _} (corecmpOrdInst : core.cmp.Ord T) (coremarkerCopyInst :
      core.marker.Copy T) (a : T) (b : T) :
      Result T
      := do
      let b1 ← corecmpOrdInst.partialOrdInst.ge a b";

    #[test]
    fn parts_of_the_output_of_aeneas() {
        let text = "import A\nnamespace app\n\n/-- [app::a] -/\ndef a := 1\n\nmutual\n\n/-- [app::b] -/\ndef b := c\n\n/-- [app::c] -/\ndef c := b\n\nend\n\n/-- [app::d] -/\ndef d := 1\n\nend app\n";
        let (header, parts, tail) = parts(text);
        assert_eq!(header, "import A\nnamespace app\n\n");
        assert_eq!(parts.len(), 3);
        assert_eq!(parts[0], "/-- [app::a] -/\ndef a := 1\n\n");
        assert!(parts[1].starts_with("mutual\n") && parts[1].ends_with("\nend\n\n"));
        assert_eq!(tail, "end app\n");
        assert_eq!(format!("{header}{}{tail}", parts.concat()), text);
    }

    #[test]
    fn positions_of_the_errors_of_rustc() {
        let text = "error[E0277]: cannot add `&str` to `u32`\n  --> src/calc.rs:24:7\n   |\nerror: aborting\n";
        assert_eq!(
            located_errors(text, |file| format!("app/{file}")),
            "app/src/calc.rs:24:7: error: cannot add `&str` to `u32` [E0277]\n   |\nerror: aborting"
        );
    }

    #[test]
    fn binders_of_a_generic_definition() {
        let b = decl_binders(MAX_OF);
        assert_eq!(
            b,
            vec![
                Binder {
                    name: "T".into(),
                    ty: "Type _".into(),
                    implicit: true
                },
                Binder {
                    name: "corecmpOrdInst".into(),
                    ty: "core.cmp.Ord T".into(),
                    implicit: false
                },
                Binder {
                    name: "coremarkerCopyInst".into(),
                    ty: "core.marker.Copy T".into(),
                    implicit: false
                },
                Binder {
                    name: "a".into(),
                    ty: "T".into(),
                    implicit: false
                },
                Binder {
                    name: "b".into(),
                    ty: "T".into(),
                    implicit: false
                },
            ]
        );
    }

    #[test]
    fn generic_obligations_assume_the_laws_of_the_bounds() {
        let values = vec!["a".to_string(), "b".to_string()];
        let p = generic_parts(&decl_binders(MAX_OF), &values).unwrap();
        assert_eq!(
            p.binders,
            "∀ {T : Type} [LinearOrder T] (corecmpOrdInst : core.cmp.Ord T) [LeanRust.OrdModel corecmpOrdInst] (coremarkerCopyInst : core.marker.Copy T), "
        );
        assert_eq!(p.insts, vec!["corecmpOrdInst", "coremarkerCopyInst"]);
        let eq = "def f {T : Type _} (i : core.cmp.PartialEq T T) (j : core.cmp.PartialOrd T T) (x : T) : Result Bool := ok true";
        let p = generic_parts(&decl_binders(eq), &["x".to_string()]).unwrap();
        assert!(p.binders.starts_with(
            "∀ {T : Type} [Preorder T] [DecidableRel (α := T) (· ≤ ·)] [DecidableEq T] "
        ));
        let hash = "def f {T : Type _} (i : core.hash.Hash T) (x : T) : Result Bool := ok true";
        assert!(generic_parts(&decl_binders(hash), &["x".to_string()])
            .unwrap_err()
            .contains("per_instance"));
    }

    #[test]
    fn instances_of_aeneas_and_of_the_crate() {
        assert_eq!(
            library_instance("core.cmp.Ord", "u32").as_deref(),
            Some("core.cmp.OrdU32")
        );
        assert_eq!(
            library_instance("core.clone.Clone", "bool").as_deref(),
            Some("core.clone.CloneBool")
        );
        assert_eq!(library_instance("core.cmp.Ord", "bool"), None);
        assert_eq!(library_instance("core.cmp.Ord", "String"), None);
        let funs = "@[reducible]\ndef Id.Insts.CoreCmpOrd : core.cmp.Ord Id := {\n";
        assert_eq!(
            crate_instance(funs, "core.cmp.Ord", "crate::ids::Id").as_deref(),
            Some("Id.Insts.CoreCmpOrd")
        );
        assert_eq!(crate_instance(funs, "core.cmp.PartialEq", "Id"), None);
    }

    #[test]
    fn errors_of_aeneas() {
        let text = "Translated  [#--] \u{1b}[91mx\u{1b}[39m[\u{1b}[91mError\u{1b}[39m] Unsupported operation: &raw const s\nSource: 'src/lib.rs', lines 5:48-5:60\n[\u{1b}[93mWarn\u{1b}[39m] Could not translate\n[\u{1b}[91mError\u{1b}[39m] other\n";
        assert_eq!(
            aeneas_errors(text),
            vec![
                AeneasError {
                    message: "Unsupported operation: &raw const s".into(),
                    source: Some(("src/lib.rs".into(), (5, 48))),
                },
                AeneasError {
                    message: "other".into(),
                    source: None,
                },
            ]
        );
        let funs = "/-- [probe::f]: -/\ndef f (x : Std.U32) : Result Std.U32 := do\n  sorry\n\n/-- [probe::g]: -/\ndef g (x : Std.U32) : Result Std.U32 := do\n  f x\n\nend probe\n";
        let decls = parse_aeneas(funs);
        let reached: Vec<&str> = reachable(&decls, "g")
            .iter()
            .map(|d| d.lean.as_str())
            .collect();
        assert_eq!(reached, ["g", "f"]);
        assert!(untranslated(&decls[0]) && !untranslated(&decls[1]));
    }

    #[test]
    fn imports_handle_comments_modifiers_and_multiple_modules() {
        let src = "\
module
-- import Proofs.CommentedOut
import Proofs.A -- trailing comment
public import Proofs.B Proofs.C
meta import Proofs.D
public meta import all Proofs.E /- inline -/ Proofs.«My Helper»
private import all Proofs.F
/--
import Proofs.InDocstring
-/
def body := \"\\nimport Proofs.InString\\n\"
";
        assert_eq!(
            imports(src),
            vec![
                "Proofs.A",
                "Proofs.B",
                "Proofs.C",
                "Proofs.D",
                "Proofs.E",
                "Proofs.«My Helper»",
                "Proofs.F",
            ]
        );
    }

    #[test]
    fn module_path_validates_lean_identifiers() {
        assert_eq!(
            try_module_path("Proofs.Helpers.Rust").unwrap(),
            std::path::PathBuf::from("Proofs/Helpers/Rust.lean")
        );
        assert_eq!(
            try_module_path("Proofs.«My.Helper»").unwrap(),
            std::path::PathBuf::from("Proofs/My.Helper.lean")
        );
        for bad in [
            "",
            ".Proofs",
            "Proofs.",
            "Proofs..A",
            "Proofs./abs/dir/x",
            "Proofs.a/b",
            "Proofs.«..»",
            "Proofs.«.»",
            "Proofs.«a/b»",
            "Proofs.«unclosed",
            "Proofs.1bad",
            "Proofs.bad\nname",
        ] {
            assert!(try_module_path(bad).is_err(), "accepted {bad:?}");
        }
    }
}
