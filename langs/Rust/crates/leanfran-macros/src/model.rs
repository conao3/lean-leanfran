//! `#[leanfran::model]` and `#[derive(leanfran::Model)]`.

use leanfran_build::extracting;
use leanfran_build::model::{
    instance_name, model_attr, parse_exported_args, parse_model_args, signature, Exported, Mode,
    ModelAttr, Sig, SpecRef, TypeParam,
};
use proc_macro2::{Span, TokenStream};
use quote::{format_ident, quote};
use syn::ext::IdentExt;
use syn::{Ident, ImplItem, Item, Path, Type};

/// Where the function is: a free function, or a method of `self_ty` (implementing `trait_`).
struct Owner {
    self_ty: Option<Type>,
    trait_: Option<Path>,
    /// The generics of the impl block.
    generics: Option<syn::Generics>,
}

/// `self::x` and `super::x` one module deeper (`depth` times).
fn deeper(p: &Path, depth: usize) -> TokenStream {
    let first = p.segments.first().map(|s| s.ident.to_string());
    let supers = (0..depth).map(|_| quote! { super:: });
    match first.as_deref() {
        Some("self") => {
            let rest = p.segments.iter().skip(1);
            let supers = (0..depth).map(|_| quote! { super }).collect::<Vec<_>>();
            quote! { #(#supers)::* :: #(#rest)::* }
        }
        Some("super") if p.leading_colon.is_none() => quote! { #(#supers)* #p },
        _ => quote! { #p },
    }
}

/// The path of the copy of a generated spec: `a::b::f` → `a::b::__leanfran_spec::f`.
fn copy_path(p: &Path, depth: usize) -> TokenStream {
    let mut p = p.clone();
    let last = p.segments.pop();
    p.segments.push(syn::PathSegment::from(Ident::new(
        "__leanfran_spec",
        Span::call_site(),
    )));
    if let Some(l) = last {
        p.segments.push(l);
    }
    deeper(&p, depth)
}

fn name_ident(f: &Ident) -> Ident {
    format_ident!("__leanfran_name_{}", f.unraw())
}

/// The path of the Lean name that `exported` adds to the spec at `p`.
fn name_path(p: &Path, depth: usize) -> TokenStream {
    let mut p = p.clone();
    if let Some(last) = p.segments.last_mut() {
        *last = syn::PathSegment::from(name_ident(&last.ident));
    }
    copy_path(&p, depth)
}

fn call_ident(f: &Ident) -> Ident {
    format_ident!("__leanfran_call_{}", f.unraw())
}

/// The path of the call that `exported` adds to the copy of the spec at `p`.
fn call_path(p: &Path, depth: usize) -> TokenStream {
    let mut p = p.clone();
    if let Some(last) = p.segments.last_mut() {
        *last = syn::PathSegment::from(call_ident(&last.ident));
    }
    copy_path(&p, depth)
}

/// A generated function with its Lean name (the first argument of the attribute) and module, and
/// its call: a type whose product with the tuple of the arguments is the result. The trait is one
/// of `core`, as the path of the facade is not known here.
pub fn exported(attr: TokenStream, item: TokenStream) -> TokenStream {
    let Ok(f) = syn::parse2::<syn::ItemFn>(item.clone()) else {
        return item;
    };
    let Some(lean) = attr.clone().into_iter().next().filter(|_| !extracting()) else {
        return item;
    };
    let name = name_ident(&f.sig.ident);
    let call = exported_call(&f, parse_exported_args(attr));
    quote! {
        #item
        #[doc(hidden)]
        #[allow(dead_code, non_upper_case_globals)]
        pub const #name: (&str, &str) = (#lean, ::core::module_path!());
        #call
    }
}

fn exported_call(f: &syn::ItemFn, args: Option<Exported>) -> TokenStream {
    let name = &f.sig.ident;
    let call = call_ident(name);
    let mut types = Vec::new();
    for input in &f.sig.inputs {
        let syn::FnArg::Typed(p) = input else {
            return TokenStream::new();
        };
        types.push(match &*p.ty {
            Type::ImplTrait(_) => syn::parse_quote! { ::std::string::String },
            t => t.clone(),
        });
    }
    let vars: Vec<Ident> = (0..types.len()).map(|i| format_ident!("x{}", i)).collect();
    let generics = &f.sig.generics;
    let ret = match &f.sig.output {
        syn::ReturnType::Default => quote! { () },
        syn::ReturnType::Type(_, t) => quote! { #t },
    };
    let params = generics.type_params().map(|g| g.ident.to_string());
    let params: Vec<String> = params.collect();
    if params
        .iter()
        .any(|g| !types.iter().any(|t| mentions_alone(t, g)))
    {
        return TokenStream::new();
    }
    let instances: Vec<String> = match args {
        Some(e) if e.type_params.len() == 1 => e.instances.into_iter().map(|(t, _)| t).collect(),
        _ => params.clone(),
    };
    let instances = instances.join(" or ");
    let shown = types.iter().map(|t| match t {
        Type::Path(p) if params.iter().any(|g| p.path.is_ident(g)) => instances.clone(),
        t => quote! { #t }.to_string(),
    });
    quote! {
        #[doc(hidden)]
        #[allow(dead_code, non_camel_case_types)]
        pub struct #call;
        #[allow(dead_code)]
        impl #call {
            pub const PARAMS: &'static [&'static str] = &[#(#shown),*];
        }
        impl #generics ::core::ops::Mul<(#(#types,)*)> for #call {
            type Output = #ret;
            #[inline]
            fn mul(self, (#(#vars,)*): (#(#types,)*)) -> #ret {
                #name(#(#vars),*)
            }
        }
    }
}

/// `true` when `t` names the type parameter `g`, other than as the start of a longer path.
fn mentions_alone(t: &Type, g: &str) -> bool {
    struct Find<'a>(&'a str, bool);
    impl<'ast> syn::visit::Visit<'ast> for Find<'_> {
        fn visit_type_path(&mut self, p: &'ast syn::TypePath) {
            self.1 |= p.qself.is_none() && p.path.is_ident(self.0);
            if p.qself.is_none() {
                syn::visit::visit_type_path(self, p);
            }
        }
    }
    let mut find = Find(g, false);
    syn::visit::Visit::visit_type(&mut find, t);
    find.1
}

fn owned_type(t: &Type) -> TokenStream {
    match t {
        Type::Slice(s) => {
            let e = &s.elem;
            quote! { ::std::vec::Vec<#e> }
        }
        Type::Path(p) if p.path.is_ident("str") => quote! { ::std::string::String },
        t => quote! { #t },
    }
}

struct Adapter {
    params: Vec<TokenStream>,
    /// The owned types of the parameters, for the strategy of the test.
    owned: Vec<TokenStream>,
    /// How the test passes each owned argument to the adapter.
    pass: Vec<TokenStream>,
    names: Vec<Ident>,
    specs: Vec<TokenStream>,
    /// The statement that calls the function.
    call: TokenStream,
    results: Vec<TokenStream>,
}

fn adapter(sig: &Sig, callee: TokenStream, owner: &Owner) -> Adapter {
    let mut a = Adapter {
        params: Vec::new(),
        owned: Vec::new(),
        pass: Vec::new(),
        names: Vec::new(),
        specs: Vec::new(),
        call: TokenStream::new(),
        results: Vec::new(),
    };
    let mut args = Vec::new();
    for p in &sig.params {
        let name = if p.is_self {
            format_ident!("self_")
        } else {
            format_ident!("{}", p.name)
        };
        let ty = match (&p.ty, &owner.self_ty) {
            (Some(t), _) => quote! { #t },
            (None, Some(t)) => quote! { #t },
            (None, None) => quote! { Self },
        };
        let owned = match &p.ty {
            Some(t) if p.mode == Mode::Ref => owned_type(t),
            _ => ty.clone(),
        };
        match p.mode {
            Mode::Value => {
                a.params.push(quote! { #name: #ty });
                args.push(quote! { #name });
                a.pass.push(quote! { #name.clone() });
            }
            Mode::Ref => {
                a.params.push(quote! { #name: &#ty });
                args.push(quote! { #name });
                a.pass.push(quote! { &#name });
            }
            Mode::RefMut => {
                a.params.push(quote! { mut #name: #ty });
                args.push(quote! { &mut #name });
                a.pass.push(quote! { #name.clone() });
                a.results
                    .push(quote! { ::leanfran::spec::SpecArg::spec_arg(&#name) });
            }
        }
        a.owned.push(owned);
        let s = format_ident!("__s_{}", name);
        a.specs
            .push(quote! { let #s = ::leanfran::spec::SpecArg::spec_arg(&#name); });
        a.names.push(name);
    }
    a.call = quote! { #callee(#(#args),*); };
    if sig.ret.is_some() {
        let call = &a.call;
        a.call = quote! { let __r = #call };
        a.results
            .insert(0, quote! { ::leanfran::spec::SpecArg::spec_arg(&__r) });
    }
    a
}

fn nested_tuple(xs: &[TokenStream]) -> TokenStream {
    match xs {
        [] => quote! { () },
        [x] => x.clone(),
        [x, rest @ ..] => {
            let r = nested_tuple(rest);
            quote! { (#x, #r) }
        }
    }
}

fn spec_names(a: &Adapter) -> Vec<Ident> {
    a.names.iter().map(|n| format_ident!("__s_{}", n)).collect()
}

/// The statements that name the function and its specs: rustc checks the paths, and the tests the
/// types, which only Lean compares.
fn uses(attr: &ModelAttr, callee: TokenStream) -> TokenStream {
    let specs = attr.requires.iter().chain(&attr.refines);
    let specs = specs.chain(attr.ensures.iter().map(|(_, s)| s));
    let names = specs.filter_map(|s| match s {
        SpecRef::Path(p) => {
            let mut p = p.clone();
            if let Some(last) = p.segments.last_mut() {
                *last = syn::PathSegment::from(name_ident(&last.ident));
            }
            Some(deeper(&p, 1))
        }
        _ => None,
    });
    quote! {
        let _ = #callee;
        #(let _ = #names;)*
    }
}

/// The call of the copy of the spec at `p`: its result, or what is wrong with the types.
fn spec_call(p: &Path, args: &[TokenStream]) -> TokenStream {
    let call = call_path(p, 2);
    quote! {
        (&::leanfran::check::Call::new(#call, (#(#args,)*))).call(#call::PARAMS)
    }
}

/// `spec_call` of a predicate.
fn predicate_call(p: &Path, args: &[TokenStream]) -> TokenStream {
    let call = spec_call(p, args);
    quote! {
        match #call {
            Ok(__result) => (&::leanfran::check::Truth(__result)).holds(),
            Err(__error) => Err(__error),
        }
    }
}

/// The label of `base` in the test of an instance (`_<type>`).
fn label(attr: &ModelAttr, base: &str, suffix: &str) -> String {
    match suffix.strip_prefix('_') {
        Some(instance) if attr.per_instance() => format!("{base}.{instance}"),
        _ => base.to_string(),
    }
}

/// `true` when the function has a spec that its test runs.
fn tested(attr: &ModelAttr) -> bool {
    let specs = attr
        .refines
        .iter()
        .chain(attr.ensures.iter().map(|(_, s)| s));
    attr.check != Some(false) && specs.into_iter().any(|s| matches!(s, SpecRef::Path(_)))
}

/// The functions of the test, which call the copies of the specs: `requires` and `check`, which
/// calls the function once and compares it with `refines`, then with each `ensures` in the order of
/// the attribute, and returns the first failure with its label.
fn test_fns(attr: &ModelAttr, a: &Adapter, suffix: &str) -> TokenStream {
    let params = &a.params;
    let specs = &a.specs;
    let s: Vec<TokenStream> = spec_names(a).iter().map(|s| quote! { #s }).collect();
    let mut out = TokenStream::new();
    if let Some(SpecRef::Path(p)) = &attr.requires {
        let requires = format_ident!("requires{}", suffix);
        let holds = predicate_call(p, &s);
        out.extend(quote! {
            pub fn #requires(#(#params),*) -> ::core::result::Result<bool, ::std::string::String> {
                use ::leanfran::check::{CallMatching as _, CallOther as _, HoldsBool as _, HoldsOther as _};
                #(#specs)*
                #holds
            }
        });
    }
    if !tested(attr) {
        return out;
    }
    let call = &a.call;
    let results = &a.results;
    let shown = nested_tuple(results);
    let mut arguments = TokenStream::new();
    let mut values = Vec::new();
    let mut names = Vec::new();
    let mut checks = TokenStream::new();
    let mut panicked = None;
    if let Some(SpecRef::Path(p)) = &attr.refines {
        let call = spec_call(p, &s);
        let label = label(attr, "refines", suffix);
        arguments.extend(quote! { let __arguments = { #(#specs)* (#(#s,)*) }; });
        values.push(shown.clone());
        names.push(format_ident!("__value"));
        let expected = quote! {
            let (#(#s,)*) = __arguments;
            let __spec = spec(#label, move || #call)?;
            let __expected = (&Shown(&__spec)).show();
        };
        checks.extend(quote! {
            #expected
            let __got = (&Shown(&__value)).show();
            let __failure = (&Results(&__spec, &__value))
                .compare(__expected.clone(), __got.clone())
                .or_else(|| (__expected != __got).then(|| Failure::mismatch(&__expected, &__got)));
            if let Some(__failure) = __failure {
                return Err((#label, __failure));
            }
        });
        panicked = Some(quote! {
            #expected
            Err((#label, Failure::mismatch(&__expected, &__panic)))
        });
    }
    for (i, (base, spec)) in attr.ensures.iter().enumerate() {
        let SpecRef::Path(p) = spec else { continue };
        let name = name_path(p, 2);
        let label = label(attr, base, suffix);
        let own = format_ident!("__arguments{}", i);
        arguments.extend(quote! { let #own = { #(#specs)* (#(#s,)*) }; });
        let result = format_ident!("__results{}", i);
        let each: Vec<Ident> = (0..results.len())
            .map(|j| format_ident!("__result{}", j))
            .collect();
        values.push(quote! { (#(#results,)*) });
        names.push(result.clone());
        let with_results: Vec<TokenStream> = s
            .iter()
            .cloned()
            .chain(each.iter().map(|e| quote! { #e }))
            .collect();
        let holds = predicate_call(p, &with_results);
        checks.extend(quote! {
            let (#(#s,)*) = #own;
            let (#(#each,)*) = #result;
            if !spec(#label, move || #holds)? {
                let __got = (&Shown(&__shown)).show();
                return Err((#label, Failure::broken(spec_name(#name), &__got)));
            }
        });
        panicked.get_or_insert_with(|| {
            quote! { Err((#label, Failure::broken(spec_name(#name), &__panic))) }
        });
    }
    values.push(shown);
    names.push(format_ident!("__shown"));
    let check = format_ident!("check{}", suffix);
    out.extend(quote! {
        pub fn #check(#(#params),*) -> ::core::result::Result<(), (&'static str, ::leanfran::check::Failure)> {
            use ::leanfran::check::{
                call, spec, spec_name, CallMatching as _, CallOther as _, CompareEq as _, CompareOther as _, Failure,
                HoldsBool as _, HoldsOther as _, Results, ShowDebug as _, ShowOther as _, Shown,
            };
            #arguments
            let __called = call(move || {
                #call
                (#(#values,)*)
            });
            match __called {
                Ok((#(#names,)*)) => {
                    #checks
                    Ok(())
                }
                Err(__panic) => { #panicked }
            }
        }
    });
    out
}

/// The input of a test: its strategy, the pattern of the owned arguments and its text
/// (`x=1, y=2`).
struct Input {
    strategy: TokenStream,
    pat: TokenStream,
    show: TokenStream,
    /// How a failing input gets smaller after the steps of the strategy: only for the inputs of
    /// the types, as a strategy of the user may give fewer values than the types have.
    smaller: TokenStream,
}

/// The input of the tests of `a`; a strategy function is called with `turbofish` (the types of
/// the instance of a generic function).
fn input(attr: &ModelAttr, a: &Adapter, turbofish: TokenStream) -> Input {
    let owned = &a.owned;
    let names = &a.names;
    let strategy = match &attr.strategy {
        Some(p) => {
            let p = deeper(p, 1);
            quote! { #p #turbofish () }
        }
        None if owned.is_empty() => quote! { ::leanfran::check::proptest::strategy::Just(()) },
        None => {
            let each = quote! { #((&Inputs::<#owned>::new()).strategy()),* };
            let all = if owned.len() == 1 {
                each
            } else {
                quote! { (#each) }
            };
            quote! {{
                #[allow(unused_imports)]
                use ::leanfran::check::{Inputs, InputsAny as _, InputsKnown as _};
                #all
            }}
        }
    };
    let pat = if names.len() == 1 {
        quote! { #(#names)* }
    } else {
        quote! { (#(#names),*) }
    };
    let text: Vec<String> = names
        .iter()
        .map(|n| {
            let n = n.to_string();
            format!("{}={{:?}}", if n == "self_" { "self" } else { &n })
        })
        .collect();
    let text = text.join(", ");
    let smaller = if attr.strategy.is_some() || names.is_empty() {
        quote! { |__args, _| __args }
    } else {
        let steps = names.iter().enumerate().map(|(i, name)| {
            let i = syn::Index::from(i);
            let place = if names.len() == 1 {
                quote! { __args }
            } else {
                quote! { __args.#i }
            };
            quote! {
                let __with = |#name| {
                    let mut __args = ::core::clone::Clone::clone(&__args);
                    #place = #name;
                    __args
                };
                let __smaller = (&Shrinker(&#place)).smaller(&mut |__arg| __keeps(__with(__arg)));
                #place = __smaller;
            }
        });
        quote! {
            |mut __args, __keeps| {
                use ::leanfran::check::{ShrinkKnown as _, ShrinkOther as _, Shrinker};
                #(#steps)*
                __args
            }
        }
    };
    Input {
        strategy,
        smaller,
        show: quote! { |__args| { let #pat = __args; ::std::format!(#text, #(#names),*) } },
        pat,
    }
}

/// The test of the adapter functions with `suffix` of the function `rest`.
fn test(
    attr: &ModelAttr,
    a: &Adapter,
    suffix: &str,
    turbofish: TokenStream,
    rest: &str,
) -> TokenStream {
    if !tested(attr) {
        return TokenStream::new();
    }
    let Input {
        strategy,
        pat,
        show,
        smaller,
    } = input(attr, a, turbofish);
    let requires = format_ident!("requires{}", suffix);
    let pass = &a.pass;
    let accepts = if matches!(attr.requires, Some(SpecRef::Path(_))) {
        quote! {
            |__args| {
                let #pat = ::core::clone::Clone::clone(__args);
                copy::#requires(#(#pass),*)
            }
        }
    } else {
        quote! { |_| Ok(true) }
    };
    let crate_name = crate_name();
    let check = format_ident!("check{}", suffix);
    quote! {
        #[cfg(test)]
        #[test]
        fn #check() {
            ::leanfran::check::run(
                &::leanfran::check::id(#crate_name, ::core::module_path!(), #rest),
                #strategy,
                #show,
                #accepts,
                #smaller,
                |__args| {
                    let #pat = __args;
                    copy::#check(#(#pass),*)
                },
            );
        }
    }
}

/// Replaces the type parameters by the types of an instance.
struct Subst<'a>(&'a [(String, Type)]);

impl syn::visit_mut::VisitMut for Subst<'_> {
    fn visit_type_mut(&mut self, t: &mut Type) {
        if let Type::Path(p) = t {
            if p.qself.is_none() {
                if let Some(id) = p.path.get_ident() {
                    if let Some((_, to)) = self.0.iter().find(|(n, _)| id == n) {
                        *t = to.clone();
                        return;
                    }
                }
            }
        }
        syn::visit_mut::visit_type_mut(self, t);
    }
}

fn subst_type(t: &Type, map: &[(String, Type)]) -> Type {
    let mut t = t.clone();
    syn::visit_mut::VisitMut::visit_type_mut(&mut Subst(map), &mut t);
    t
}

/// The types of the type parameters `generics` in `instance`: the type itself for one
/// parameter, the elements of a tuple for several.
fn instance_types(generics: &[TypeParam], instance: &Type) -> syn::Result<Vec<(String, Type)>> {
    let types: Vec<Type> = match instance {
        Type::Tuple(t) if generics.len() != 1 => t.elems.iter().cloned().collect(),
        t => vec![t.clone()],
    };
    if types.len() != generics.len() {
        return Err(syn::Error::new_spanned(
            instance,
            format!(
                "leanfran::model: the function has {} type parameters; give a tuple of {} types",
                generics.len(),
                generics.len()
            ),
        ));
    }
    Ok(generics.iter().map(|g| g.name.clone()).zip(types).collect())
}

/// The module of a function whose attribute has a problem, which its test reports.
fn failing_test(module: &Ident, rest: &str, problem: &str) -> TokenStream {
    let crate_name = crate_name();
    quote! {
        #[cfg(test)]
        #[allow(non_snake_case)]
        mod #module {
            #[test]
            fn check() {
                let id = ::leanfran::check::id(#crate_name, ::core::module_path!(), #rest);
                ::core::panic!("{}: {}", id, #problem);
            }
        }
    }
}

/// The adapter module of one function: for a generic function, the adapters and tests of
/// each type of `instances`, with the suffix `_<type>`.
fn expand_fn(
    attr: &ModelAttr,
    sig: &syn::Signature,
    owner: &Owner,
    doc_rest: &str,
    rest: &str,
) -> syn::Result<TokenStream> {
    let parsed = signature(sig, owner.generics.as_ref())?;
    let name = &sig.ident;
    let module = format_ident!("__leanfran_{}", doc_rest.replace("::", "_"));
    let problem = match &attr.problem {
        None if !parsed.generics.is_empty() && attr.instances.is_empty() => Some(
            "the function is generic: give the types of its tests with `instances = [..]`"
                .to_string(),
        ),
        problem => problem.clone(),
    };
    if let Some(problem) = problem {
        return Ok(failing_test(&module, rest, &problem));
    }
    let fn_generics: Vec<String> = signature(sig, None)?
        .generics
        .into_iter()
        .map(|g| g.name)
        .collect();
    let mut cases: Vec<(String, Vec<(String, Type)>)> = Vec::new();
    if parsed.generics.is_empty() {
        cases.push((String::new(), Vec::new()));
    } else {
        for inst in &attr.instances {
            cases.push((
                format!("_{}", instance_name(inst)),
                instance_types(&parsed.generics, inst)?,
            ));
        }
    }
    let mut real = TokenStream::new();
    let mut copies = TokenStream::new();
    let mut tests_out = TokenStream::new();
    for (suffix, map) in &cases {
        let mut sig_i = parsed.clone();
        for p in &mut sig_i.params {
            p.ty = p.ty.as_ref().map(|t| subst_type(t, map));
        }
        sig_i.ret = sig_i.ret.as_ref().map(|t| subst_type(t, map));
        let owner_i = Owner {
            self_ty: owner.self_ty.as_ref().map(|t| subst_type(t, map)),
            trait_: owner.trait_.clone(),
            generics: None,
        };
        let own: Vec<&Type> = fn_generics
            .iter()
            .filter_map(|g| map.iter().find(|(n, _)| n == g).map(|(_, t)| t))
            .collect();
        let turbofish = if own.is_empty() {
            TokenStream::new()
        } else {
            quote! { ::<#(#own),*> }
        };
        let all: Vec<&Type> = map.iter().map(|(_, t)| t).collect();
        let strategy_turbofish = if all.is_empty() {
            TokenStream::new()
        } else {
            quote! { ::<#(#all),*> }
        };
        let callee = |depth: usize| {
            let supers = (0..depth).map(|_| quote! { super:: });
            match (&owner_i.self_ty, &owner_i.trait_) {
                (Some(t), Some(tr)) => quote! { <#t as #tr>::#name #turbofish },
                (Some(t), None) => quote! { <#t>::#name #turbofish },
                _ => quote! { #(#supers)* #name #turbofish },
            }
        };
        let a = adapter(&sig_i, callee(1), &owner_i);
        let a2 = adapter(&sig_i, callee(2), &owner_i);
        real.extend(uses(attr, callee(1)));
        copies.extend(test_fns(attr, &a2, suffix));
        tests_out.extend(test(attr, &a, suffix, strategy_turbofish, rest));
    }
    Ok(quote! {
        #[doc(hidden)]
        #[allow(dead_code, non_snake_case, unused_mut, unused_imports, unused_variables, clippy::all)]
        mod #module {
            use super::*;
            fn uses() {
                #real
            }
            #[cfg(test)]
            mod copy {
                use super::super::*;
                #copies
            }
            #tests_out
        }
    })
}

/// The name of the package in the ids of its functions.
fn crate_name() -> String {
    std::env::var("CARGO_PKG_NAME").unwrap_or_default()
}

fn type_ident(t: &Type) -> Option<String> {
    leanfran_build::model::type_name(t)
}

/// The item alone, for the compilation by Charon (`cargo leanfran translate`): the specs may
/// not be generated yet.
fn bare(item: Item) -> TokenStream {
    match item {
        Item::Fn(mut f) => {
            f.attrs.push(syn::parse_quote!(#[allow(unused_labels)]));
            quote! { #f }
        }
        Item::Impl(mut imp) => {
            for it in &mut imp.items {
                if let ImplItem::Fn(m) = it {
                    m.attrs
                        .retain(|a| !leanfran_build::model::is_attr(a, "model"));
                    m.attrs.push(syn::parse_quote!(#[allow(unused_labels)]));
                }
            }
            quote! { #imp }
        }
        other => quote! { #other },
    }
}

pub fn expand(attr: TokenStream, item: TokenStream) -> syn::Result<TokenStream> {
    let outer = parse_model_args(attr)?;
    let item: Item = syn::parse2(item)?;
    if extracting() {
        return Ok(bare(item));
    }
    match item {
        Item::Fn(mut f) => {
            let rest = f.sig.ident.to_string();
            let module = expand_fn(
                &outer,
                &f.sig,
                &Owner {
                    self_ty: None,
                    trait_: None,
                    generics: None,
                },
                &rest,
                &rest,
            )?;
            if f.sig
                .inputs
                .iter()
                .any(|i| matches!(i, syn::FnArg::Receiver(_)))
            {
                return Err(syn::Error::new_spanned(
                    &f.sig,
                    "leanfran::model: put #[leanfran::model] on the impl block of a method",
                ));
            }
            f.attrs.push(syn::parse_quote!(#[allow(unused_labels)]));
            Ok(quote! { #f #module })
        }
        Item::Impl(mut imp) => {
            if outer.refines.is_some()
                || outer.requires.is_some()
                || !outer.ensures.is_empty()
                || outer.problem.is_some()
            {
                return Err(syn::Error::new_spanned(
                    &imp.self_ty,
                    "leanfran::model: on an impl block, give the specs on the methods",
                ));
            }
            let Some(ty_name) = type_ident(&imp.self_ty) else {
                return Err(syn::Error::new_spanned(
                    &imp.self_ty,
                    "leanfran::model: the type of the impl block must be a path",
                ));
            };
            let trait_ = imp.trait_.as_ref().map(|(p, _)| p.clone());
            let trait_name = trait_
                .as_ref()
                .and_then(|p| p.segments.last().map(|s| s.ident.to_string()));
            let owner = Owner {
                self_ty: Some((*imp.self_ty).clone()),
                trait_,
                generics: Some(imp.generics.clone()),
            };
            let mut modules = TokenStream::new();
            for it in &mut imp.items {
                let ImplItem::Fn(m) = it else { continue };
                let inner = model_attr(&m.attrs)?;
                m.attrs
                    .retain(|a| !leanfran_build::model::is_attr(a, "model"));
                let attr = match inner {
                    Some(i) => outer.merge(&i),
                    None => outer.clone(),
                };
                let mut rest = vec![ty_name.clone()];
                rest.extend(trait_name.iter().cloned());
                rest.push(m.sig.ident.to_string());
                let rest = rest.join("::");
                let id = match &trait_name {
                    Some(tr) => format!("<{ty_name} as {tr}>::{}", m.sig.ident),
                    None => rest.clone(),
                };
                modules.extend(expand_fn(&attr, &m.sig, &owner, &rest, &id)?);
                m.attrs.push(syn::parse_quote!(#[allow(unused_labels)]));
            }
            Ok(quote! { #imp #modules })
        }
        other => Err(syn::Error::new_spanned(
            other,
            "leanfran::model applies to functions and impl blocks",
        )),
    }
}

/* derive(Model) */

/// `true` when `t` mentions one of the type parameters `params`.
fn mentions(t: &Type, params: &[String]) -> bool {
    struct V<'a>(&'a [String], bool);
    impl<'ast> syn::visit::Visit<'ast> for V<'_> {
        fn visit_path(&mut self, p: &'ast syn::Path) {
            if let Some(id) = p.get_ident() {
                if self.0.iter().any(|n| id == n) {
                    self.1 = true;
                }
            }
            syn::visit::visit_path(self, p);
        }
    }
    let mut v = V(params, false);
    syn::visit::Visit::visit_type(&mut v, t);
    v.1
}

/// The scalar size of a field of type `t`: a field of a type parameter is an object, as in
/// Lean's layout of a polymorphic structure.
fn scalar_size(t: &Type, params: &[String]) -> TokenStream {
    if mentions(t, params) {
        quote! { 0u32 }
    } else {
        quote! { <#t as ::leanfran::runtime::Model>::SCALAR_SIZE }
    }
}

fn field_layout(tys: &[&Type], params: &[String]) -> TokenStream {
    let sizes = tys.iter().map(|t| scalar_size(t, params));
    quote! {
        ::leanfran::runtime::ctor_layout(&[#(#sizes),*])
    }
}

/// `to_model` of a constructor with tag `tag` and the field values `vals` of types `tys`.
fn build_ctor(tag: usize, vals: &[TokenStream], tys: &[&Type], params: &[String]) -> TokenStream {
    let tag = tag as u32;
    if vals.is_empty() {
        return quote! { ::leanfran::runtime::lean_box(#tag as usize) };
    }
    let layout = field_layout(tys, params);
    let sets = vals.iter().zip(tys).enumerate().map(|(i, (v, t))| {
        let size = scalar_size(t, params);
        quote! {
            if #size == 0 {
                ::leanfran::runtime::lean_ctor_set(__o, __slot[#i], ::leanfran::runtime::Model::to_model(#v));
            } else {
                ::leanfran::runtime::Model::set_scalar(#v, __o, ::leanfran::runtime::scalar_offset(__objs, __slot[#i]));
            }
        }
    });
    quote! {{
        let (__slot, __objs, __ssz) = #layout;
        let __o = ::leanfran::runtime::lean_alloc_ctor(#tag, __objs, __ssz);
        #(#sets)*
        __o
    }}
}

fn read_fields(tys: &[&Type], params: &[String]) -> (TokenStream, Vec<TokenStream>) {
    let layout = field_layout(tys, params);
    let reads = tys
        .iter()
        .enumerate()
        .map(|(i, t)| {
            let size = scalar_size(t, params);
            quote! {
                if #size == 0 {
                    <#t as ::leanfran::runtime::Model>::from_model(::leanfran::runtime::lean_ctor_get(o, __slot[#i]))
                } else {
                    <#t as ::leanfran::runtime::Model>::get_scalar(o, ::leanfran::runtime::scalar_offset(__objs, __slot[#i]))
                }
            }
        })
        .collect();
    (quote! { let (__slot, __objs, _) = #layout; }, reads)
}

fn construct(path: TokenStream, fields: &syn::Fields, vals: Vec<TokenStream>) -> TokenStream {
    match fields {
        syn::Fields::Named(n) => {
            let names = n.named.iter().map(|f| f.ident.clone().unwrap());
            quote! { #path { #(#names: #vals),* } }
        }
        syn::Fields::Unnamed(_) => quote! { #path(#(#vals),*) },
        syn::Fields::Unit => path,
    }
}

fn bindings(fields: &syn::Fields) -> (TokenStream, Vec<TokenStream>) {
    let vars: Vec<Ident> = (0..fields.len())
        .map(|i| format_ident!("__f{}", i))
        .collect();
    let pat = match fields {
        syn::Fields::Named(n) => {
            let names = n.named.iter().map(|f| f.ident.clone().unwrap());
            quote! { { #(#names: #vars),* } }
        }
        syn::Fields::Unnamed(_) => quote! { (#(#vars),*) },
        syn::Fields::Unit => TokenStream::new(),
    };
    (pat, vars.iter().map(|v| quote! { #v }).collect())
}

pub fn derive(input: TokenStream) -> syn::Result<TokenStream> {
    let input: syn::DeriveInput = syn::parse2(input)?;
    if let Some(c) = input.generics.const_params().next() {
        return Err(syn::Error::new_spanned(
            c,
            "derive(leanfran::Model): const generics are not supported",
        ));
    }
    let params: Vec<String> = input
        .generics
        .type_params()
        .map(|p| p.ident.to_string())
        .collect();
    let name = &input.ident;
    let single = match &input.data {
        syn::Data::Struct(s) => Some((quote! { #name }, &s.fields)),
        syn::Data::Enum(e) if e.variants.len() == 1 => {
            let v = &e.variants[0];
            let vn = &v.ident;
            Some((quote! { #name::#vn }, &v.fields))
        }
        _ => None,
    };
    let body = match (single, &input.data) {
        (Some((path, fields)), _) => {
            let tys: Vec<&Type> = fields.iter().map(|f| &f.ty).collect();
            let (pat, vars) = bindings(fields);
            if tys.len() == 1 {
                let t = tys[0];
                let read = construct(
                    path.clone(),
                    fields,
                    vec![quote! { <#t as ::leanfran::runtime::Model>::from_model(o) }],
                );
                let read_scalar = construct(
                    path.clone(),
                    fields,
                    vec![quote! { <#t as ::leanfran::runtime::Model>::get_scalar(o, off) }],
                );
                let v = &vars[0];
                quote! {
                    const SCALAR_SIZE: u32 = <#t as ::leanfran::runtime::Model>::SCALAR_SIZE;
                    unsafe fn to_model(self) -> ::leanfran::runtime::Obj {
                        let #path #pat = self;
                        ::leanfran::runtime::Model::to_model(#v)
                    }
                    unsafe fn from_model(o: ::leanfran::runtime::Obj) -> Self {
                        #read
                    }
                    unsafe fn set_scalar(self, o: ::leanfran::runtime::Obj, off: u32) {
                        let #path #pat = self;
                        ::leanfran::runtime::Model::set_scalar(#v, o, off)
                    }
                    unsafe fn get_scalar(o: ::leanfran::runtime::Obj, off: u32) -> Self {
                        #read_scalar
                    }
                }
            } else {
                let build = build_ctor(0, &vars, &tys, &params);
                let (layout, reads) = read_fields(&tys, &params);
                let read = construct(path.clone(), fields, reads);
                quote! {
                    unsafe fn to_model(self) -> ::leanfran::runtime::Obj {
                        let #path #pat = self;
                        #build
                    }
                    unsafe fn from_model(o: ::leanfran::runtime::Obj) -> Self {
                        #layout
                        #read
                    }
                }
            }
        }
        (None, syn::Data::Enum(e)) => {
            if e.variants.iter().all(|v| v.fields.is_empty()) {
                let arms = e.variants.iter().enumerate().map(|(i, v)| {
                    let vn = &v.ident;
                    quote! { #i => #name::#vn, }
                });
                let to = e.variants.iter().enumerate().map(|(i, v)| {
                    let vn = &v.ident;
                    quote! { #name::#vn => #i, }
                });
                let arms2 = arms.clone();
                let to2 = to.clone();
                let (size, bits) = match e.variants.len() {
                    ..=0x100 => (1u32, 8u32),
                    0x101..=0x1_0000 => (2, 16),
                    _ => (4, 32),
                };
                let int = format_ident!("u{}", bits);
                let set = format_ident!("lean_ctor_set_uint{}", bits);
                let get = format_ident!("lean_ctor_get_uint{}", bits);
                quote! {
                    const SCALAR_SIZE: u32 = #size;
                    unsafe fn to_model(self) -> ::leanfran::runtime::Obj {
                        ::leanfran::runtime::lean_box(match self { #(#to)* })
                    }
                    unsafe fn from_model(o: ::leanfran::runtime::Obj) -> Self {
                        match ::leanfran::runtime::lean_unbox(o) {
                            #(#arms)*
                            _ => unreachable!("leanfran::Model: invalid tag"),
                        }
                    }
                    unsafe fn set_scalar(self, o: ::leanfran::runtime::Obj, off: u32) {
                        ::leanfran::runtime::#set(o, off, match self { #(#to2)* } as #int)
                    }
                    unsafe fn get_scalar(o: ::leanfran::runtime::Obj, off: u32) -> Self {
                        match ::leanfran::runtime::#get(o, off) as usize {
                            #(#arms2)*
                            _ => unreachable!("leanfran::Model: invalid tag"),
                        }
                    }
                }
            } else {
                let mut to_arms = Vec::new();
                let mut from_arms = Vec::new();
                for (i, v) in e.variants.iter().enumerate() {
                    let vn = &v.ident;
                    let tys: Vec<&Type> = v.fields.iter().map(|f| &f.ty).collect();
                    let (pat, vars) = bindings(&v.fields);
                    let build = build_ctor(i, &vars, &tys, &params);
                    to_arms.push(quote! { #name::#vn #pat => #build, });
                    let tag = i as u32;
                    if tys.is_empty() {
                        from_arms.push(quote! { #tag => #name::#vn, });
                    } else {
                        let (layout, reads) = read_fields(&tys, &params);
                        let read = construct(quote! { #name::#vn }, &v.fields, reads);
                        from_arms.push(quote! { #tag => { #layout #read } });
                    }
                }
                quote! {
                    unsafe fn to_model(self) -> ::leanfran::runtime::Obj {
                        match self { #(#to_arms)* }
                    }
                    unsafe fn from_model(o: ::leanfran::runtime::Obj) -> Self {
                        let __tag = if ::leanfran::runtime::lean_is_scalar(o) {
                            ::leanfran::runtime::lean_unbox(o) as u32
                        } else {
                            ::leanfran::runtime::lean_obj_tag(o) as u32
                        };
                        match __tag {
                            #(#from_arms)*
                            _ => unreachable!("leanfran::Model: invalid tag"),
                        }
                    }
                }
            }
        }
        (None, syn::Data::Struct(_)) => unreachable!("a structure has one constructor"),
        (None, syn::Data::Union(u)) => {
            return Err(syn::Error::new_spanned(
                u.union_token,
                "derive(leanfran::Model): unions are not supported",
            ))
        }
    };
    let mut model_generics = input.generics.clone();
    for p in model_generics.type_params_mut() {
        p.bounds.push(syn::parse_quote!(::leanfran::runtime::Model));
    }
    let (impl_g, ty_g, where_g) = model_generics.split_for_impl();
    let mut spec_generics = input.generics.clone();
    let mut spec_where = spec_generics.make_where_clause().clone();
    let (spec_impl_g, _, _) = input.generics.split_for_impl();
    spec_where
        .predicates
        .push(syn::parse_quote!(Self: ::core::clone::Clone));
    Ok(quote! {
        impl #impl_g ::leanfran::runtime::Model for #name #ty_g #where_g {
            #body
        }
        impl #spec_impl_g ::leanfran::spec::SpecArg for #name #ty_g #spec_where {
            type Spec = Self;
            fn spec_arg(&self) -> Self {
                ::core::clone::Clone::clone(self)
            }
        }
    })
}

/* opaque */

/// The arguments of the `#[leanfran::opaque(..)]` attributes in `attrs`.
fn opaque_attr(attrs: &[syn::Attribute]) -> syn::Result<Option<ModelAttr>> {
    let mut out: Option<ModelAttr> = None;
    for a in attrs
        .iter()
        .filter(|a| leanfran_build::model::is_attr(a, "opaque"))
    {
        let parsed = match &a.meta {
            syn::Meta::Path(_) => ModelAttr::default(),
            syn::Meta::List(l) => parse_model_args(l.tokens.clone())?,
            syn::Meta::NameValue(_) => {
                return Err(syn::Error::new_spanned(
                    a,
                    "expected `#[leanfran::opaque(..)]`",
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

fn check_opaque_args(attr: &ModelAttr) -> syn::Result<()> {
    if attr.refines.is_some()
        || attr.requires.is_some()
        || !attr.ensures.is_empty()
        || attr.problem.is_some()
    {
        return Err(syn::Error::new(
            Span::call_site(),
            "leanfran::opaque takes only `check` and `strategy`",
        ));
    }
    Ok(())
}

/// Under `#[cfg(test)]`, the module `module` with a proptest comparing `callee` (a free function
/// or a method of `owner`) with its Lean model, which the build script copied to
/// `leanfran/opaque/<hash>/<file>.rs` of `OUT_DIR`; nothing when there is no model to test.
fn opaque_test(
    attr: &ModelAttr,
    sig: &syn::Signature,
    owner: &Owner,
    callee: TokenStream,
    file: &str,
    module: Ident,
    out: &Option<(String, String)>,
) -> syn::Result<TokenStream> {
    let Some((hash, path)) = out else {
        return Ok(TokenStream::new());
    };
    let generated = std::path::Path::new(path)
        .join("leanfran")
        .join("opaque")
        .join(hash)
        .join(format!("{file}.rs"));
    let has_model =
        std::fs::read_to_string(&generated).is_ok_and(|t| t.contains("__leanfran_model"));
    if extracting() || attr.check == Some(false) || !has_model {
        return Ok(TokenStream::new());
    }
    let sig = signature(sig, None)?;
    let a = adapter(&sig, callee, owner);
    let params = &a.params;
    let specs = &a.specs;
    let s = spec_names(&a);
    let call = &a.call;
    let value = nested_tuple(&a.results);
    let Input {
        strategy,
        pat,
        show,
        smaller,
    } = input(attr, &a, TokenStream::new());
    let pass = &a.pass;
    let rest = file.replace('.', "::");
    let crate_name = crate_name();
    let include = format!("/leanfran/opaque/{hash}/{file}.rs");
    Ok(quote! {
        #[cfg(test)]
        #[allow(dead_code, non_snake_case, unused_mut, unused_imports, unused_variables, clippy::all)]
        mod #module {
            use super::*;
            #[allow(dead_code, non_snake_case, non_camel_case_types, unused_imports, unused_parens, unused_qualifications, unsafe_op_in_unsafe_fn, clippy::all)]
            mod model {
                include!(concat!(env!("OUT_DIR"), #include));
            }
            fn agrees(#(#params),*) -> ::core::result::Result<(), (&'static str, ::leanfran::check::Failure)> {
                use ::leanfran::check::{Failure, ShowDebug as _, ShowOther as _, Shown};
                #(#specs)*
                let __rust = ::leanfran::check::call(move || {
                    #call
                    #value
                });
                let __lean = ::leanfran::check::call(move || model::__leanfran_model(#(#s),*));
                let __expected = match &__lean {
                    Ok(l) => (&Shown(l)).show(),
                    Err(panic) => panic.clone(),
                };
                let __got = match &__rust {
                    Ok(r) => (&Shown(r)).show(),
                    Err(panic) => panic.clone(),
                };
                let __same = match (__rust, __lean) {
                    (Ok(r), Ok(l)) => r == l && __expected == __got,
                    (Err(_), Err(_)) => true,
                    _ => false,
                };
                if __same {
                    Ok(())
                } else {
                    Err(("opaque", Failure::mismatch(&__expected, &__got)))
                }
            }
            #[test]
            fn check_model() {
                ::leanfran::check::run(
                    &::leanfran::check::id(#crate_name, ::core::module_path!(), #rest),
                    #strategy,
                    #show,
                    |_| Ok(true),
                    #smaller,
                    |__args| {
                        let #pat = __args;
                        agrees(#(#pass),*)
                    },
                );
            }
        }
    })
}

/// `#[leanfran::opaque]` on a function, or on an inherent impl block for its methods: the item,
/// and under `#[cfg(test)]` a proptest per function comparing it with its Lean model in
/// `lean/Proofs/External.lean` (which the build script copies to `OUT_DIR`): equal results, or a
/// panic of the function where the model fails. A method's own `#[leanfran::opaque(..)]` in the impl
/// block gives its `check` and `strategy`.
pub fn expand_opaque(
    attr: TokenStream,
    item: TokenStream,
    file: Option<(String, String)>,
) -> syn::Result<TokenStream> {
    let attr = parse_model_args(attr)?;
    check_opaque_args(&attr)?;
    match syn::parse2::<Item>(item)? {
        Item::Fn(f) => {
            if f.sig
                .inputs
                .iter()
                .any(|i| matches!(i, syn::FnArg::Receiver(_)))
            {
                return Err(syn::Error::new_spanned(
                    &f.sig,
                    "leanfran::opaque: put #[leanfran::opaque] on the impl block of a method",
                ));
            }
            let name = &f.sig.ident;
            let test = opaque_test(
                &attr,
                &f.sig,
                &Owner {
                    self_ty: None,
                    trait_: None,
                    generics: None,
                },
                quote! { super::#name },
                &name.to_string(),
                format_ident!("__leanfran_opaque_{}", name),
                &file,
            )?;
            Ok(quote! { #f #test })
        }
        Item::Impl(mut imp) => {
            if imp.trait_.is_some() {
                return Err(syn::Error::new_spanned(
                    &imp.self_ty,
                    "leanfran::opaque applies to inherent impl blocks",
                ));
            }
            if !imp.generics.params.is_empty() {
                return Err(syn::Error::new_spanned(
                    &imp.generics,
                    "leanfran::opaque: the impl block must not be generic",
                ));
            }
            let Some(ty_name) = type_ident(&imp.self_ty) else {
                return Err(syn::Error::new_spanned(
                    &imp.self_ty,
                    "leanfran::opaque: the type of the impl block must be a path",
                ));
            };
            let owner = Owner {
                self_ty: Some((*imp.self_ty).clone()),
                trait_: None,
                generics: None,
            };
            let self_ty = &imp.self_ty;
            let mut tests = TokenStream::new();
            for it in &mut imp.items {
                let ImplItem::Fn(m) = it else { continue };
                let inner = opaque_attr(&m.attrs)?;
                m.attrs
                    .retain(|a| !leanfran_build::model::is_attr(a, "opaque"));
                let attr_m = match inner {
                    Some(i) => attr.merge(&i),
                    None => attr.clone(),
                };
                check_opaque_args(&attr_m)?;
                let name = &m.sig.ident;
                tests.extend(opaque_test(
                    &attr_m,
                    &m.sig,
                    &owner,
                    quote! { <#self_ty>::#name },
                    &format!("{ty_name}.{name}"),
                    format_ident!("__leanfran_opaque_{}_{}", ty_name, name),
                    &file,
                )?);
            }
            Ok(quote! { #imp #tests })
        }
        other => Err(syn::Error::new_spanned(
            other,
            "leanfran::opaque applies to functions and inherent impl blocks",
        )),
    }
}
