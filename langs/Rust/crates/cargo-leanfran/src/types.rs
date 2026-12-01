//! The Rust types of a function and of its spec.

use leanfran_build::model::{Exported, Mode, Sig};
use quote::quote;
use syn::{GenericArgument, PathArguments, Type};

/// The types whose differences show without resolving a name.
#[derive(Debug, PartialEq)]
enum Shape {
    /// A type that its name does not determine: a type of the crate, an alias, a type parameter.
    Unknown,
    Scalar(String),
    Text,
    Seq(Box<Shape>),
    Array(Box<Shape>, String),
    Option(Box<Shape>),
    Result(Box<Shape>, Box<Shape>),
    Tuple(Vec<Shape>),
}

const SCALARS: [&str; 14] = [
    "u8", "u16", "u32", "u64", "u128", "usize", "i8", "i16", "i32", "i64", "i128", "isize", "bool",
    "char",
];

fn shape(t: &Type) -> Shape {
    let inner = |t: &Type| Box::new(shape(t));
    match t {
        Type::Reference(r) => shape(&r.elem),
        Type::Paren(p) => shape(&p.elem),
        Type::Group(g) => shape(&g.elem),
        Type::Slice(s) => Shape::Seq(inner(&s.elem)),
        Type::Array(a) => {
            let len = &a.len;
            Shape::Array(inner(&a.elem), quote!(#len).to_string())
        }
        Type::Tuple(t) => Shape::Tuple(t.elems.iter().map(shape).collect()),
        // `impl AsRef<str>`
        Type::ImplTrait(_) => Shape::Text,
        Type::Path(p) if p.qself.is_none() => {
            let Some(last) = p.path.segments.last() else {
                return Shape::Unknown;
            };
            let name = last.ident.to_string();
            let args: Vec<&Type> = match &last.arguments {
                PathArguments::AngleBracketed(a) => a
                    .args
                    .iter()
                    .filter_map(|a| match a {
                        GenericArgument::Type(t) => Some(t),
                        _ => None,
                    })
                    .collect(),
                _ => Vec::new(),
            };
            let runtime = p.path.segments.len() == 2 && p.path.segments[0].ident == "rt";
            match (name.as_str(), args.as_slice()) {
                ("Nat" | "Int", []) if runtime => Shape::Scalar(name),
                (_, []) if SCALARS.contains(&name.as_str()) => Shape::Scalar(name),
                ("String" | "str", []) => Shape::Text,
                ("Vec", [t]) => Shape::Seq(inner(t)),
                ("Box", [t]) => shape(t),
                ("Option", [t]) => Shape::Option(inner(t)),
                ("Result", [t, e]) => Shape::Result(inner(t), inner(e)),
                _ => Shape::Unknown,
            }
        }
        _ => Shape::Unknown,
    }
}

fn unequal(a: &Shape, b: &Shape) -> bool {
    match (a, b) {
        (Shape::Unknown, _) | (_, Shape::Unknown) => false,
        (Shape::Seq(a), Shape::Seq(b)) | (Shape::Option(a), Shape::Option(b)) => unequal(a, b),
        (Shape::Array(a, n), Shape::Array(b, m)) => {
            unequal(a, b) || n.parse::<u64>().is_ok() && m.parse::<u64>().is_ok() && n != m
        }
        (Shape::Result(a, c), Shape::Result(b, d)) => unequal(a, b) || unequal(c, d),
        (Shape::Tuple(a), Shape::Tuple(b)) => {
            a.len() != b.len() || a.iter().zip(b).any(|(a, b)| unequal(a, b))
        }
        (a, b) => a != b,
    }
}

/// `true` when the spec takes or returns other types than the function.
pub fn differ(f: &Sig, spec: &Exported) -> bool {
    let of = |t: &str| syn::parse_str(t).map_or(Shape::Unknown, |t| shape(&t));
    if f.params.len() != spec.params.len() {
        return true;
    }
    let params = f.params.iter().zip(&spec.params);
    let param = |t: &Option<Type>| t.as_ref().map_or(Shape::Unknown, shape);
    if params
        .into_iter()
        .any(|(p, t)| unequal(&param(&p.ty), &of(t)))
    {
        return true;
    }
    let muts = f.params.iter().filter(|p| p.mode == Mode::RefMut);
    let results = f.ret.iter().map(shape).chain(muts.map(|p| param(&p.ty)));
    let result = results
        .collect::<Vec<_>>()
        .into_iter()
        .rev()
        .reduce(|rest, first| Shape::Tuple(vec![first, rest]))
        .unwrap_or(Shape::Tuple(Vec::new()));
    unequal(&result, &of(&spec.result))
}

#[cfg(test)]
mod tests {
    use super::*;

    fn check(f: &str, params: &[&str], result: &str) -> bool {
        let f: syn::Signature = syn::parse_str(f).unwrap();
        let spec = Exported {
            params: params.iter().map(|p| p.to_string()).collect(),
            result: result.into(),
            ..Exported::default()
        };
        differ(&leanfran_build::model::signature(&f, None).unwrap(), &spec)
    }

    #[test]
    fn the_types_of_a_function_and_its_spec() {
        assert!(!check("fn f(a: u32)", &["u32"], "()"));
        assert!(!check("fn f(a: u32) -> u32", &["u32"], "u32"));
        assert!(!check(
            "fn f(a: &[u32], s: &str) -> std::vec::Vec<u32>",
            &["Vec < u32 >", "impl AsRef < str >"],
            "Vec < u32 >"
        ));
        assert!(!check(
            "fn f(a: &mut Vec<u32>, b: Id) -> bool",
            &["Vec<u32>", "u64"],
            "(bool, Vec<u32>)"
        ));
        assert!(!check(
            "fn f(a: u32) -> Result<u32, Error>",
            &["u32"],
            "::core::result::Result<u32, crate::Error>"
        ));
        assert!(check("fn f(a: u32) -> u32", &["rt :: Nat"], "u32"));
        assert!(check("fn f(a: u32) -> u32", &["u32"], "rt :: Int"));
        assert!(check("fn f(a: u32) -> u32", &["u32"], "u64"));
        assert!(check("fn f(a: u32) -> u32", &["u32", "u32"], "u32"));
        assert!(check(
            "fn f(a: Option<u32>)",
            &["Option<Option<u32>>"],
            "()"
        ));
        assert!(check("fn f(a: [u32; 3])", &["[u32; 4]"], "()"));
        assert!(check("fn f(a: &mut u32)", &["u32"], "()"));
    }
}
