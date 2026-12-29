//! The property-based testing of `#[model]` and `#[opaque]` (the `proptest` crate).
//!
//! The tests run with the inputs of a seed: `LEANFRAN_RUNS` is the number of inputs that satisfy
//! `requires` (default 200), `LEANFRAN_SEED` the seed (default 1).

pub use crate::inputs::{Inputs, InputsAny, InputsKnown, Values};
pub use proptest;

use proptest::strategy::{Strategy, ValueTree};
use proptest::test_runner::{Config, RngSeed, TestRunner};
use std::any::type_name;
use std::cell::Cell;
use std::ops::Mul;
use std::panic::{catch_unwind, AssertUnwindSafe};

/// A value in the message of a failed test: `(&Shown(&v)).show()` is the `Debug` form of
/// `v` when its type implements `Debug` ([`ShowDebug`]), and `_` otherwise ([`ShowOther`]).
pub struct Shown<'a, T>(pub &'a T);

pub trait ShowDebug {
    fn show(&self) -> String;
}

impl<T: std::fmt::Debug> ShowDebug for Shown<'_, T> {
    fn show(&self) -> String {
        format!("{:?}", self.0)
    }
}

pub trait ShowOther {
    fn show(&self) -> String;
}

impl<T> ShowOther for &Shown<'_, T> {
    fn show(&self) -> String {
        "_".to_string()
    }
}

/// The call of a spec with a tuple of arguments: `(&Call::new(spec, args)).call(params)` is its result
/// when the spec takes values of these types ([`CallMatching`]), and what is wrong with them
/// otherwise ([`CallOther`]).
pub struct Call<S, A>(Cell<Option<(S, A)>>);

impl<S, A> Call<S, A> {
    pub fn new(spec: S, args: A) -> Self {
        Call(Cell::new(Some((spec, args))))
    }
}

pub trait CallMatching {
    type Output;
    fn call(&self, params: &[&str]) -> Result<Self::Output, String>;
}

impl<S: Mul<A>, A> CallMatching for Call<S, A> {
    type Output = S::Output;
    fn call(&self, _: &[&str]) -> Result<S::Output, String> {
        let (spec, args) = self.0.take().expect("a spec is called once");
        Ok(spec * args)
    }
}

/// The result of a spec that takes other types, which returns nothing. It is no `Infallible`, which is the type `!` in new
/// versions of Rust: the code after a value of `!` has no types to choose [`CompareOther`] by.
#[derive(Debug)]
pub enum NoResult {}

pub trait CallOther {
    fn call(&self, params: &[&str]) -> Result<NoResult, String>;
}

impl<S, A> CallOther for &Call<S, A> {
    fn call(&self, params: &[&str]) -> Result<NoResult, String> {
        Err(other_types(params, type_name::<A>()))
    }
}

/// The type `name` without the paths of its names.
fn short_type(name: &str) -> String {
    let mut out = String::new();
    let mut start = 0;
    let mut chars = name.chars().filter(|c| !c.is_whitespace()).peekable();
    while let Some(c) = chars.next() {
        if c == ':' && chars.peek() == Some(&':') {
            chars.next();
            out.truncate(start);
            continue;
        }
        out.push(c);
        if !c.is_alphanumeric() && c != '_' {
            start = out.len();
        }
    }
    out
}

/// The types of the tuple type `name`.
fn tuple_types(name: &str) -> Vec<String> {
    let inner = name.strip_prefix('(').and_then(|n| n.strip_suffix(')'));
    let mut out = vec![String::new()];
    let mut depth = 0;
    for c in inner.unwrap_or(name).chars() {
        match c {
            '(' | '[' | '<' => depth += 1,
            ')' | ']' | '>' => depth -= 1,
            _ => {}
        }
        match out.last_mut() {
            Some(last) if c != ',' || depth > 0 => last.push(c),
            _ => out.push(String::new()),
        }
    }
    out.iter()
        .map(|t| t.trim().to_string())
        .filter(|t| !t.is_empty())
        .collect()
}

/// Why a spec with the parameters `params` takes no values of the tuple type `args`.
fn other_types(params: &[&str], args: &str) -> String {
    let args = tuple_types(args);
    if params.len() != args.len() {
        let plural = if params.len() == 1 { "" } else { "s" };
        return format!(
            "the spec takes {} argument{plural}, not {}",
            params.len(),
            args.len()
        );
    }
    let short = params.iter().zip(&args).map(|(param, arg)| {
        let param: Vec<String> = param.split(" or ").map(short_type).collect();
        (param, short_type(arg))
    });
    match short
        .enumerate()
        .find(|(_, (param, arg))| !param.contains(arg))
    {
        Some((i, (param, arg))) => format!(
            "argument {} has type {arg}, the spec expects {}",
            i + 1,
            param.join(" or ")
        ),
        None => format!(
            "the arguments have the types {}, the spec expects {}",
            args.join(", "),
            params.join(", ")
        ),
    }
}

/// The result of a predicate: `(&Truth(x)).holds()` is `x` when it is a `bool` ([`HoldsBool`]), and
/// what is wrong with it otherwise ([`HoldsOther`]).
pub struct Truth<T>(pub T);

pub trait HoldsBool {
    fn holds(&self) -> Result<bool, String>;
}

impl HoldsBool for Truth<bool> {
    fn holds(&self) -> Result<bool, String> {
        Ok(self.0)
    }
}

pub trait HoldsOther {
    fn holds(&self) -> Result<bool, String>;
}

impl<T> HoldsOther for &Truth<T> {
    fn holds(&self) -> Result<bool, String> {
        Err(format!(
            "the predicate returns {}, not bool",
            short_type(type_name::<T>())
        ))
    }
}

/// The results of the spec and of the function: `(&Results(&a, &b)).compare(..)` is `a == b` when the
/// types can be compared ([`CompareEq`]), and they are different otherwise ([`CompareOther`]).
pub struct Results<'a, A, B>(pub &'a A, pub &'a B);

pub trait CompareEq {
    fn compare(&self, expected: String, got: String) -> Option<Failure>;
}

impl<A: PartialEq<B>, B> CompareEq for Results<'_, A, B> {
    fn compare(&self, expected: String, got: String) -> Option<Failure> {
        (self.0 != self.1).then(|| Failure::mismatch(&expected, &got))
    }
}

pub trait CompareOther {
    fn compare(&self, expected: String, got: String) -> Option<Failure>;
}

impl<A, B> CompareOther for &Results<'_, A, B> {
    fn compare(&self, expected: String, got: String) -> Option<Failure> {
        let (a, b) = (type_name::<A>(), type_name::<B>());
        if a == b {
            return Some(Failure {
                what: "the results cannot be compared".to_string(),
                detail: format!("error: {} does not implement PartialEq", short_type(a)),
            });
        }
        if expected != got {
            return Some(Failure::mismatch(&expected, &got));
        }
        let typed = |value: &str, name| format!("{value} ({})", short_type(name));
        Some(Failure::mismatch(&typed(&expected, a), &typed(&got, b)))
    }
}

/// A value whose smaller values are known.
pub trait Shrink: Clone {
    /// The smallest value found for which `keeps` is true; `self` keeps.
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self;
}

macro_rules! shrink_integer {
    ($($t:ty),*) => {$(
        impl Shrink for $t {
            fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
                if self == 0 || keeps(0) {
                    return 0;
                }
                let size = |x: $t| if x > 0 { x as u128 } else { (x as i128).unsigned_abs() };
                let toward = |x: $t, step: u128| if x > 0 { x - step as $t } else { x + step as $t };
                let mut current = self;
                let mut step = size(current) / 2;
                while step > 0 {
                    let smaller = [step, step + 1]
                        .into_iter()
                        .filter(|step| *step <= size(current))
                        .map(|step| toward(current, step))
                        .find(|x| keeps(*x));
                    step = match smaller {
                        Some(x) => {
                            current = x;
                            (2 * step).min(size(current) / 2)
                        }
                        None => step / 2,
                    };
                }
                let next = (2..=16).filter(|step| *step < size(current));
                let next = next.map(|step| toward(current, step)).find(|x| keeps(*x));
                next.map_or(current, |x| x.smaller(keeps))
            }
        }
    )*};
}

shrink_integer!(u8, u16, u32, u64, u128, usize, i8, i16, i32, i64, i128, isize);

impl Shrink for bool {
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
        self && !keeps(false)
    }
}

impl Shrink for char {
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
        if keeps('a') {
            'a'
        } else {
            self
        }
    }
}

impl<T: Shrink> Shrink for Vec<T> {
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
        let mut current = self;
        let mut size = current.len();
        while size > 0 {
            let mut i = 0;
            while i < current.len() {
                let mut candidate = current.clone();
                candidate.drain(i..current.len().min(i + size));
                if keeps(candidate.clone()) {
                    current = candidate;
                } else {
                    i += size;
                }
            }
            size /= 2;
        }
        for i in 0..current.len() {
            let with = |x: T| {
                let mut candidate = current.clone();
                candidate[i] = x;
                candidate
            };
            current = with(current[i].clone().smaller(&mut |x| keeps(with(x))));
        }
        current
    }
}

impl Shrink for String {
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
        let chars: Vec<char> = self.chars().collect();
        let smallest = chars.smaller(&mut |c| keeps(c.iter().collect()));
        smallest.iter().collect()
    }
}

impl<T: Shrink> Shrink for Option<T> {
    fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
        let value = self?;
        if keeps(None) {
            return None;
        }
        Some(value.smaller(&mut |x| keeps(Some(x))))
    }
}

macro_rules! shrink_tuple {
    ($($t:ident $i:tt),*) => {
        impl<$($t: Shrink),*> Shrink for ($($t,)*) {
            fn smaller(self, keeps: &mut dyn FnMut(Self) -> bool) -> Self {
                let mut current = self;
                $(
                    let with = |x| {
                        let mut candidate = current.clone();
                        candidate.$i = x;
                        candidate
                    };
                    current = with(current.$i.clone().smaller(&mut |x| keeps(with(x))));
                )*
                current
            }
        }
    };
}

shrink_tuple!(A 0, B 1);
shrink_tuple!(A 0, B 1, C 2);
shrink_tuple!(A 0, B 1, C 2, D 3);

/// An argument in the search for a smaller input: `(&Shrinker(&v)).smaller(..)` is [`Shrink`] when
/// its type implements it ([`ShrinkKnown`]), and `v` otherwise ([`ShrinkOther`]).
pub struct Shrinker<'a, T>(pub &'a T);

pub trait ShrinkKnown<T> {
    fn smaller(&self, keeps: &mut dyn FnMut(T) -> bool) -> T;
}

impl<T: Shrink> ShrinkKnown<T> for Shrinker<'_, T> {
    fn smaller(&self, keeps: &mut dyn FnMut(T) -> bool) -> T {
        self.0.clone().smaller(keeps)
    }
}

pub trait ShrinkOther<T> {
    fn smaller(&self, keeps: &mut dyn FnMut(T) -> bool) -> T;
}

impl<T: Clone> ShrinkOther<T> for &Shrinker<'_, T> {
    fn smaller(&self, _: &mut dyn FnMut(T) -> bool) -> T {
        self.0.clone()
    }
}

/// Why an input fails.
#[derive(Debug, Clone, PartialEq)]
pub struct Failure {
    what: String,
    detail: String,
}

impl Failure {
    /// The function returned `got`, and its spec or model `expected`.
    pub fn mismatch(expected: &str, got: &str) -> Failure {
        Failure {
            what: "mismatch".to_string(),
            detail: format!("expected: {expected}, got: {got}"),
        }
    }

    /// The predicate `spec` is false for `result`.
    pub fn broken(spec: &str, result: &str) -> Failure {
        Failure {
            what: format!("{spec} does not hold"),
            detail: format!("result: {result}"),
        }
    }

    /// The spec panicked.
    fn spec(error: &str) -> Failure {
        Failure {
            what: "the spec failed".to_string(),
            detail: format!("error: {error}"),
        }
    }
}

/// The value of `f`, or `panic: <message>`.
fn attempt<T>(f: impl FnOnce() -> T) -> Result<T, String> {
    catch_unwind(AssertUnwindSafe(f)).map_err(|payload| {
        let message = payload
            .downcast_ref::<&str>()
            .map(|s| s.to_string())
            .or_else(|| payload.downcast_ref::<String>().cloned());
        match message {
            Some(m) => format!("panic: {m}"),
            None => "panic".to_string(),
        }
    })
}

/// The value of the function, or `failed: panic: <message>`.
pub fn call<T>(f: impl FnOnce() -> T) -> Result<T, String> {
    attempt(f).map_err(|error| format!("failed: {error}"))
}

/// The value of the spec of `label`, or its failure.
pub fn spec<T>(
    label: &'static str,
    f: impl FnOnce() -> Result<T, String>,
) -> Result<T, (&'static str, Failure)> {
    let value = attempt(|| leanfran_runtime::panic::with_lean_panics(f)).and_then(|value| value);
    value.map_err(|error| (label, Failure::spec(&error)))
}

/// The Lean name of a spec as its block writes it: without the namespace of the block, which is
/// the name of the module of `module_path!()`.
pub fn spec_name((lean, module): (&'static str, &str)) -> &'static str {
    module
        .rsplit("::")
        .find(|segment| *segment != "__leanfran_spec")
        .and_then(|block| {
            lean.strip_prefix(block.trim_start_matches("r#"))?
                .strip_prefix('.')
        })
        .unwrap_or(lean)
}

/// The identifier of the function `rest` of the package `package` in `leanfran --lang rust status`:
/// `module` is the `module_path!()` of the module of its test.
pub fn id(package: &str, module: &str, rest: &str) -> String {
    let package = package.replace('-', "_");
    let mut segments: Vec<&str> = module.split("::").collect();
    segments.pop();
    if let Some(first) = segments.first_mut() {
        *first = &package;
    }
    segments.push(rest);
    segments.join("::")
}

const MAX_RUNS: u64 = i32::MAX as u64;
const MAX_SEED: u64 = i64::MAX as u64;

fn number(
    name: &str,
    text: Option<String>,
    default: u64,
    least: u64,
    most: u64,
) -> Result<u64, String> {
    match text {
        Some(text) if !text.is_empty() => {
            let digits = text.bytes().all(|b| b.is_ascii_digit());
            match text.parse() {
                Ok(n) if digits && (least..=most).contains(&n) => Ok(n),
                _ => Err(format!(
                    "leanfran: {name} must be a decimal number between {least} and {most} (got \"{text}\")"
                )),
            }
        }
        _ => Ok(default),
    }
}

/// The number of inputs and the seed.
fn settings(runs: Option<String>, seed: Option<String>) -> Result<(u32, u64), String> {
    let runs = number("LEANFRAN_RUNS", runs, 200, 1, MAX_RUNS)?;
    Ok((runs as u32, number("LEANFRAN_SEED", seed, 1, 0, MAX_SEED)?))
}

/// Runs `test` with the inputs of `strategy` that `requires` accepts, and panics with the
/// smallest input that fails for the same label and the same reason as the first. `smaller` looks for
/// one after the steps of `strategy`, which do not go on below an input that `requires` rejects.
pub fn run<S: Strategy>(
    id: &str,
    strategy: S,
    show: impl Fn(&S::Value) -> String,
    requires: impl Fn(&S::Value) -> Result<bool, String>,
    smaller: impl Fn(S::Value, &mut dyn FnMut(S::Value) -> bool) -> S::Value,
    test: impl Fn(S::Value) -> Result<(), (&'static str, Failure)>,
) {
    let var = |name: &str| std::env::var_os(name).map(|v| v.to_string_lossy().into_owned());
    let checked = settings(var("LEANFRAN_RUNS"), var("LEANFRAN_SEED"))
        .and_then(|(runs, seed)| search(id, runs, seed, strategy, show, requires, smaller, test));
    if let Err(message) = checked {
        panic!("{message}");
    }
}

/// The calls of the function while its input gets smaller.
const MAX_SHRINK_CALLS: u32 = 1000;

#[allow(clippy::too_many_arguments)]
fn search<S: Strategy>(
    id: &str,
    runs: u32,
    seed: u64,
    strategy: S,
    show: impl Fn(&S::Value) -> String,
    requires: impl Fn(&S::Value) -> Result<bool, String>,
    smaller: impl Fn(S::Value, &mut dyn FnMut(S::Value) -> bool) -> S::Value,
    test: impl Fn(S::Value) -> Result<(), (&'static str, Failure)>,
) -> Result<(), String> {
    let check = |input: S::Value| {
        if !spec("requires", || requires(&input))? {
            return Ok(false);
        }
        test(input).map(|()| true)
    };
    let mut runner = TestRunner::new(Config {
        rng_seed: RngSeed::Fixed(seed),
        failure_persistence: None,
        ..Config::default()
    });
    let (mut passed, mut rejected) = (0, 0);
    while passed < runs {
        let tree = (rejected <= u64::from(runs) * 100).then(|| strategy.new_tree(&mut runner));
        let Some(Ok(mut tree)) = tree else {
            return Err(format!(
                "{id}: only {passed} of {runs} inputs satisfied requires (seed {seed})"
            ));
        };
        let (label, mut failure) = match check(tree.current()) {
            Ok(true) => {
                passed += 1;
                continue;
            }
            Ok(false) => {
                rejected += 1;
                continue;
            }
            Err(failure) => failure,
        };
        let mut calls = 0;
        let mut fails = |input: S::Value| {
            if calls == MAX_SHRINK_CALLS {
                return false;
            }
            let found = check(input);
            calls += u32::from(found != Ok(false));
            match found {
                Err((l, f)) if l == label && f.what == failure.what => {
                    failure = f;
                    true
                }
                _ => false,
            }
        };
        let mut smallest = tree.current();
        let mut step = tree.simplify();
        for _ in 0..10 * MAX_SHRINK_CALLS {
            if !step {
                break;
            }
            step = if fails(tree.current()) {
                smallest = tree.current();
                tree.simplify()
            } else {
                tree.complicate()
            };
        }
        let smallest = smaller(smallest, &mut fails);
        let shown = show(&smallest);
        let Failure { what, detail } = failure;
        return Err(format!(
            "{id} [{label}]: {what} (seed {seed}, run {passed})\n  input: {shown}\n  {detail}"
        ));
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use proptest::prelude::{any, Just};
    use std::cell::{Cell, RefCell};

    fn check(
        runs: u32,
        seed: u64,
        test: impl Fn(u32) -> Result<(), (&'static str, Failure)>,
    ) -> Result<(), String> {
        search(
            "crate::f",
            runs,
            seed,
            any::<u32>(),
            |x| format!("x={x:?}"),
            |_| Ok(true),
            Shrink::smaller,
            test,
        )
    }

    fn below(limit: u32) -> impl Fn(u32) -> Result<(), (&'static str, Failure)> {
        move |x| {
            if x < limit {
                Ok(())
            } else {
                Err(("refines", Failure::mismatch("0", &x.to_string())))
            }
        }
    }

    #[test]
    fn the_smallest_input_and_the_first_run() {
        let message = check(200, 1, below(1 << 31)).unwrap_err();
        assert!(
            message.starts_with("crate::f [refines]: mismatch (seed 1, run "),
            "{message}"
        );
        assert!(
            message.ends_with("\n  input: x=2147483648\n  expected: 0, got: 2147483648"),
            "{message}"
        );
        assert_eq!(check(200, 1, below(1 << 31)).unwrap_err(), message);
        let run: u32 = message
            .split("run ")
            .nth(1)
            .and_then(|r| r.split(')').next())
            .and_then(|r| r.parse().ok())
            .unwrap();
        assert_eq!(check(run.max(1), 1, below(1 << 31)).is_ok(), run > 0);
        assert!(check(run + 1, 1, below(1 << 31)).is_err());
        assert_eq!(check(200, 1, below(u32::MAX)), Ok(()));
    }

    #[test]
    fn strings_of_characters_of_one_and_of_two_utf16_units() {
        let message = search(
            "crate::units",
            200,
            1,
            any::<String>(),
            |s| format!("s={s:?}"),
            |_| Ok(true),
            Shrink::smaller,
            |s| {
                let (chars, units) = (s.chars().count(), s.encode_utf16().count());
                if chars == units {
                    return Ok(());
                }
                let failure = Failure::mismatch(&chars.to_string(), &units.to_string());
                Err(("refines", failure))
            },
        )
        .unwrap_err();
        assert!(
            message.starts_with("crate::units [refines]: mismatch (seed 1, run "),
            "{message}"
        );
        assert!(message.ends_with("\n  expected: 1, got: 2"), "{message}");
    }

    /// The message of the test of `rust` against `spec` with the default number and seed.
    fn compare<A: Values, R: PartialEq + std::fmt::Debug>(
        spec: impl Fn(&A) -> R,
        rust: impl Fn(&A) -> R,
    ) -> String {
        let found = search(
            "crate::f",
            200,
            1,
            Inputs::<A>::new().strategy(),
            |a| format!("{a:?}"),
            |_| Ok(true),
            |a, _| a,
            |a| {
                let (expected, got) = (spec(&a), rust(&a));
                if expected == got {
                    return Ok(());
                }
                let failure = Failure::mismatch(&format!("{expected:?}"), &format!("{got:?}"));
                Err(("refines", failure))
            },
        );
        found.unwrap_err()
    }

    #[test]
    fn functions_that_differ_at_a_boundary_only() {
        let found = [
            compare(
                |a: &(i32, i32)| a.0.checked_rem(a.1),
                |a| (a.1 != 0).then(|| a.0.wrapping_rem(a.1)),
            ),
            compare(
                |a: &u64| *a as f64 as u64 == *a,
                |a| *a < 1 << 54 || a % 2048 == 0,
            ),
            compare(
                |a: &(u32, u32)| a.0.checked_shl(a.1),
                |a| Some(a.0.wrapping_shl(a.1)),
            ),
            compare(|a: &i64| a.checked_neg(), |a| Some(a.wrapping_neg())),
            compare(|a: &usize| a.checked_add(1), |a| Some(a.wrapping_add(1))),
            compare(|a: &Vec<u64>| a.first() == a.last(), |a| a.len() < 2),
            compare(|a: &Vec<i32>| !a.is_empty(), |_| true),
            compare(|a: &(u128, u128)| a.0 <= a.1, |a| a.0 < a.1),
        ];
        for message in found {
            let start = "crate::f [refines]: mismatch (seed 1, run ";
            assert!(message.starts_with(start), "{message}");
        }
    }

    #[test]
    fn the_seed_gives_the_inputs() {
        let inputs = |seed| {
            let seen = RefCell::new(Vec::new());
            check(5, seed, |x| {
                seen.borrow_mut().push(x);
                Ok(())
            })
            .unwrap();
            seen.into_inner()
        };
        assert_eq!(inputs(1).len(), 5);
        assert_eq!(inputs(1), inputs(1));
        assert_ne!(inputs(1), inputs(2));
    }

    #[test]
    fn panics_and_predicates() {
        let message = check(1, 1, |_| spec("refines", || panic!("boom"))).unwrap_err();
        assert_eq!(
            message,
            "crate::f [refines]: the spec failed (seed 1, run 0)\n  input: x=0\n  error: panic: boom"
        );
        let message = check(1, 1, |x| {
            Err(("pos", Failure::broken("pos", &x.to_string())))
        })
        .unwrap_err();
        assert_eq!(
            message,
            "crate::f [pos]: pos does not hold (seed 1, run 0)\n  input: x=0\n  result: 0"
        );
        assert_eq!(call(|| 1), Ok(1));
        assert_eq!(
            call(|| -> u32 { panic!("boom") }),
            Err("failed: panic: boom".to_string())
        );
        assert_eq!(
            search(
                "crate::f",
                1,
                1,
                any::<u32>(),
                |x| format!("x={x}"),
                |_| panic!("boom"),
                |x, _| x,
                |_| Ok(())
            ),
            Err("crate::f [requires]: the spec failed (seed 1, run 0)\n  input: x=0\n  error: panic: boom".to_string())
        );
        assert_eq!(
            search(
                "crate::f",
                1,
                1,
                any::<u32>(),
                |_| String::new(),
                |_| Ok(false),
                |x, _| x,
                |_| Ok(())
            ),
            Err("crate::f: only 0 of 1 inputs satisfied requires (seed 1)".to_string())
        );
    }

    #[test]
    fn runs_count_the_inputs_that_satisfy_requires() {
        let calls = Cell::new(0u64);
        let first = Cell::new(0u64);
        let run = |runs, fails: bool| {
            calls.set(0);
            search(
                "crate::f",
                runs,
                1,
                any::<u32>(),
                |x| format!("x={x}"),
                |x| Ok(x % 2 == 0),
                |x, _| x,
                |x| {
                    assert!(x % 2 == 0);
                    calls.set(calls.get() + 1);
                    if fails && calls.get() > 20 {
                        if first.get() == 0 {
                            first.set(calls.get());
                        }
                        return Err(("refines", Failure::mismatch("0", "1")));
                    }
                    Ok(())
                },
            )
        };
        assert_eq!(run(50, false), Ok(()));
        assert_eq!(calls.get(), 50);
        let message = run(200, true).unwrap_err();
        assert_eq!(first.get(), 21);
        assert!(
            message.starts_with("crate::f [refines]: mismatch (seed 1, run 20)\n"),
            "{message}"
        );
        assert_eq!(run(200, true).unwrap_err(), message);
    }

    #[test]
    fn discard_limit_stops_generation_at_the_first_excess_input() {
        for limit in [100, 101] {
            let draws = Cell::new(0);
            let strategy = Just(()).prop_flat_map(|_| {
                draws.set(draws.get() + 1);
                Just(draws.get())
            });
            let result = search(
                "f",
                1,
                1,
                strategy,
                |x| x.to_string(),
                |x| Ok(*x > limit),
                |x, _| x,
                |_| Ok(()),
            );
            assert_eq!(draws.get(), 101);
            assert_eq!(result.is_ok(), limit == 100);
        }
    }

    #[test]
    fn reporting_does_not_repeat_the_failing_call() {
        let calls = Cell::new(0);
        let result = search(
            "f",
            1,
            1,
            Just(1u32),
            |x| x.to_string(),
            |_| Ok(true),
            |x, keeps| if keeps(0) { 0 } else { x },
            |x| {
                calls.set(calls.get() + 1);
                Err(("refines", Failure::mismatch("2", &x.to_string())))
            },
        );
        assert_eq!(calls.get(), 2);
        assert!(result
            .unwrap_err()
            .ends_with("input: 0\n  expected: 2, got: 0"));
    }

    #[test]
    fn shrinking_keeps_the_label_and_the_reason() {
        let test = |x| match x {
            0..=99 => Ok(()),
            100..=999 => Err(("refines", Failure::mismatch("0", "1"))),
            1000..=9999 => Err(("pos", Failure::broken("small", "1"))),
            _ => Err(("pos", Failure::broken("pos", &x.to_string()))),
        };
        let message = check(200, 1, test).unwrap_err();
        assert!(
            message.starts_with("crate::f [pos]: pos does not hold (seed 1, run 0)\n"),
            "{message}"
        );
        assert!(
            message.ends_with("\n  input: x=10000\n  result: 10000"),
            "{message}"
        );
    }

    #[test]
    fn shrinking_passes_the_inputs_that_requires_rejects() {
        for seed in 1..50 {
            let message = search(
                "crate::f",
                200,
                seed,
                any::<u32>(),
                |x| format!("x={x}"),
                |x| Ok(x % 2 == 0),
                Shrink::smaller,
                below(101),
            )
            .unwrap_err();
            assert!(message.contains("\n  input: x=102\n"), "{message}");
        }
    }

    #[test]
    fn smaller_values() {
        fn smallest<T: Shrink>(value: T, keeps: impl Fn(&T) -> bool) -> T {
            value.smaller(&mut |x| keeps(&x))
        }
        assert_eq!(smallest(i64::MIN, |x| *x % 2 == 0 && *x < -100), -102);
        assert_eq!(smallest(u128::MAX, |x| *x > 100), 101);
        assert_eq!(smallest(-5i8, |_| true), 0);
        assert!(!smallest(true, |_| true));
        assert_eq!(smallest("héllo".to_string(), |s| s.contains('l')), "l");
        assert_eq!(
            smallest(vec![9u8, 7, 200, 3], |v| v.iter().any(|x| *x > 100)),
            [101]
        );
        assert_eq!(smallest(Some(7u32), |x| x.is_some()), Some(0));
        assert_eq!(smallest((40u32, 60u32), |(x, y)| x + y >= 50), (0, 50));
        assert_eq!(Shrinker(&5u32).smaller(&mut |_| true), 0);
        assert_eq!(
            (&Shrinker(&crate::Nat::from(5u32))).smaller(&mut |_| true),
            crate::Nat::from(5u32)
        );
    }

    #[test]
    fn types() {
        struct Double;
        impl Mul<(u32,)> for Double {
            type Output = u32;
            fn mul(self, (x,): (u32,)) -> u32 {
                x * 2
            }
        }
        let expected: Result<u32, String> = Call::new(Double, (3u32,)).call(&["u32"]);
        assert_eq!(expected, Ok(6));
        let other = |params: &[&str]| (&Call::new(Double, (Some("a"), 1u8))).call(params);
        assert_eq!(
            other(&["u32"]).unwrap_err(),
            "the spec takes 1 argument, not 2"
        );
        assert_eq!(
            other(&["Option < & str >", "u32 or u64"]).unwrap_err(),
            "argument 2 has type u8, the spec expects u32 or u64"
        );
        assert_eq!(
            other(&["Option<::leanfran::Nat>", "u8"]).unwrap_err(),
            "argument 1 has type Option<&str>, the spec expects Option<Nat>"
        );
        assert_eq!(
            other_types(&["point::Point", "(u8,u8)"], "(a::Point, (u8, u8))"),
            "the arguments have the types a::Point, (u8, u8), the spec expects point::Point, (u8,u8)"
        );
        assert_eq!(
            other_types(&["u8"], "()"),
            "the spec takes 1 argument, not 0"
        );
        assert_eq!(Truth(true).holds(), Ok(true));
        assert_eq!(
            (&Truth(crate::Nat::from(1u32))).holds().unwrap_err(),
            "the predicate returns Nat, not bool"
        );
        struct Opaque;
        let shown = || ("1".to_string(), "1".to_string());
        let compare = |failure: Option<Failure>| failure.map(|f| (f.what, f.detail));
        let (a, b) = shown();
        assert_eq!(compare(Results(&1u32, &1u32).compare(a, b)), None);
        let (a, b) = shown();
        assert_eq!(
            compare((&Results(&1u64, &1u32)).compare(a, b)),
            Some((
                "mismatch".to_string(),
                "expected: 1 (u64), got: 1 (u32)".to_string()
            ))
        );
        let (a, b) = shown();
        assert_eq!(
            compare((&Results(&Opaque, &Opaque)).compare(a, b)),
            Some((
                "the results cannot be compared".to_string(),
                "error: Opaque does not implement PartialEq".to_string()
            ))
        );
    }

    #[test]
    fn spec_names() {
        assert_eq!(
            spec_name(("calendar.leap", "app::spec::calendar::__leanfran_spec")),
            "leap"
        );
        assert_eq!(spec_name(("calendar.A.f", "app::spec::calendar")), "A.f");
        assert_eq!(
            spec_name(("Notes.Kernel.f", "app::gen::kernel::__leanfran_spec")),
            "Notes.Kernel.f"
        );
    }

    #[test]
    fn environment() {
        let text = |s: &str| Some(s.to_string());
        assert_eq!(settings(None, None), Ok((200, 1)));
        assert_eq!(settings(text(""), text("")), Ok((200, 1)));
        assert_eq!(settings(text("3"), text("7")), Ok((3, 7)));
        assert_eq!(
            settings(text("007"), text("9223372036854775807")),
            Ok((7, MAX_SEED))
        );
        for value in ["many", "-1", "+5", " 5", "0", "2147483648"] {
            assert_eq!(
                settings(text(value), None),
                Err(format!(
                    "leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got \"{value}\")"
                ))
            );
        }
        for value in ["x", "-1", "1.5", "9223372036854775808"] {
            assert_eq!(
                settings(None, text(value)),
                Err(format!(
                    "leanfran: LEANFRAN_SEED must be a decimal number between 0 and 9223372036854775807 (got \"{value}\")"
                ))
            );
        }
    }

    #[test]
    fn ids() {
        assert_eq!(id("my-app", "my_app::__leanfran_f", "f"), "my_app::f");
        assert_eq!(
            id("app", "bin::a::b::__leanfran_T_f", "T::f"),
            "app::a::b::T::f"
        );
    }
}
