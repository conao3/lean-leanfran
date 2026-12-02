//! The keys `instances`, `obligations` and `ensures`, the arguments of `exported`, and the hashes of
//! the items.

use leanfran_build::model::{
    instance_name, normalize_type, parse_exported, parse_model_args, scan_file, CrateItems,
};

#[test]
fn instances_and_obligations_keys() {
    let a = parse_model_args(quote::quote! {
        instances = [u32, (i64, String)], obligations = per_instance, refines = spec::f
    })
    .unwrap();
    assert!(a.per_instance());
    let labels: Vec<String> = a
        .obligation_labels()
        .into_iter()
        .map(|(l, _, _)| l)
        .collect();
    assert_eq!(labels, vec!["refines.u32", "refines.i64_String"]);
    assert_eq!(instance_name(&syn::parse_quote!(Vec<u32>)), "Vec_u32");
    assert!(parse_model_args(quote::quote! { obligations = sometimes }).is_err());
    let g = parse_model_args(quote::quote! { instances = [u32], ensures(ge = spec::g) }).unwrap();
    assert_eq!(g.obligation_labels()[0].0, "ge");
}

#[test]
fn exported_attributes_of_generic_functions() {
    let a: syn::Attribute = syn::parse_quote! {
        #[::leanfran::exported("m.f", type_params = ["α"], instances = [("rt::Nat", "m.f.inst_Nat"), ("(u32, String)", "m.f.inst_U32_String")])]
    };
    let e = parse_exported(&a).unwrap();
    assert_eq!(e.lean, "m.f");
    assert_eq!(e.type_params, vec!["α"]);
    assert_eq!(e.instances[0], ("rt::Nat".into(), "m.f.inst_Nat".into()));
    let plain: syn::Attribute = syn::parse_quote! { #[leanfran::exported("m.g")] };
    assert_eq!(parse_exported(&plain).unwrap().lean, "m.g");
    assert_eq!(normalize_type("(rt::Nat, String)"), "(Nat,String)");
    assert_eq!(normalize_type("(leanfran::Nat,String)"), "(Nat,String)");
}

/// A label of `ensures` is part of a Lean name and of the lockfile.
#[test]
fn ensures_labels() {
    let labels = |text: &str| {
        let attr = parse_model_args(text.parse().unwrap()).unwrap();
        let labels: Vec<String> = attr.obligations().into_iter().map(|(l, _)| l).collect();
        (labels.join(" "), attr.problem.unwrap_or_default())
    };
    assert_eq!(
        labels("ensures(ge_2 = specs::ge)"),
        ("ge_2".to_string(), String::new())
    );
    for label in ["Ge", "_ge", "refines", "returns_nat", "r#type", "a::b"] {
        assert_eq!(
            labels(&format!("ensures(ge = specs::ge, {label} = specs::ge, gt = \"gt\")")),
            (
                "ge gt".to_string(),
                format!("`{label}` cannot be a label of ensures (a label matches [a-z][a-z0-9_]* and is not refines or returns_nat)")
            )
        );
    }
    assert_eq!(
        labels("ensures(ge = specs::ge, ge = specs::gt)"),
        ("ge".to_string(), "the label `ge` is used twice".to_string())
    );
}

#[test]
fn the_hash_of_a_function_has_what_its_names_stand_for() {
    let hash = |edit: (&str, &str)| {
        let source = r#"
            use other::limit;
            use more::unused;
            type Word = u32;
            macro_rules! add { ($a:expr) => { plus!($a) }; }
            macro_rules! plus { ($a:expr) => { $a + 1 }; }
            const ONE: u32 = 1;
            fn f(x: Word) -> Word { add!(x) + limit() + ONE }
        "#;
        let source = source.replace(edit.0, edit.1);
        let mut items = CrateItems::default();
        let ast = syn::parse_file(&source).unwrap();
        scan_file("src/a.rs", vec!["a".to_string()], &ast, &mut items);
        items.finish();
        (
            items.hashes["crate::a::f"].clone(),
            items.hashes["crate::a::ONE"].clone(),
        )
    };
    let (f, one) = hash(("", ""));
    for edit in [
        ("use other::limit", "use another::limit"),
        ("type Word = u32", "type Word = u64"),
        ("$a + 1", "$a + 2"),
        ("use more::unused", "use more::*"),
        ("use more::unused", "use more::x as Word2; use more::y as x"),
    ] {
        assert_ne!(hash(edit).0, f, "{edit:?}");
    }
    assert_eq!(hash(("use more::unused", "use less::unused")).0, f);
    let (with_two, two) = hash(("ONE: u32 = 1", "ONE: u32 = 2"));
    assert_eq!(with_two, f);
    assert_ne!(two, one);
}
