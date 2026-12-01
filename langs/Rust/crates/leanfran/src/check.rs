//! The property-based testing of `#[model]` and `#[opaque]` (the `proptest` crate).
//!
//! The tests run with the inputs of a seed: `LEANFRAN_RUNS` is the number of inputs that satisfy
//! `requires` (default 200), `LEANFRAN_SEED` the seed (default 1).

pub use proptest;

use proptest::strategy::Strategy;
use proptest::test_runner::{Config, RngSeed, TestCaseError, TestError, TestRunner};
use std::cell::{Cell, RefCell};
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
/// smallest input it fails for.
pub fn run<S: Strategy>(
    id: &str,
    label: &str,
    strategy: S,
    show: impl Fn(&S::Value) -> String,
    requires: impl Fn(&S::Value) -> bool,
    test: impl Fn(S::Value) -> Result<(), Failure>,
) {
    let var = |name: &str| std::env::var_os(name).map(|v| v.to_string_lossy().into_owned());
    let checked = settings(var("LEANFRAN_RUNS"), var("LEANFRAN_SEED"))
        .and_then(|(runs, seed)| search(id, label, runs, seed, strategy, show, requires, test));
    if let Err(message) = checked {
        panic!("{message}");
    }
}

#[allow(clippy::too_many_arguments)]
fn search<S: Strategy>(
    id: &str,
    label: &str,
    runs: u32,
    seed: u64,
    strategy: S,
    show: impl Fn(&S::Value) -> String,
    requires: impl Fn(&S::Value) -> bool,
    test: impl Fn(S::Value) -> Result<(), Failure>,
) -> Result<(), String> {
    let mut runner = TestRunner::new(Config {
        cases: runs,
        max_global_rejects: runs.saturating_mul(100),
        max_shrink_iters: 4096,
        rng_seed: RngSeed::Fixed(seed),
        failure_persistence: None,
        ..Config::default()
    });
    let test = |input| match attempt(|| test(input)) {
        Ok(result) => result.map_err(|failure| (label, failure)),
        Err(error) => Err((label, Failure::spec(&error))),
    };
    let accepts = |input: &S::Value| {
        attempt(|| requires(input)).map_err(|error| ("requires", Failure::spec(&error)))
    };
    let check = |input: S::Value| match accepts(&input) {
        Ok(true) => test(input).map(|()| true),
        Ok(false) => Ok(false),
        Err(failure) => Err(failure),
    };
    let passed = Cell::new(0u64);
    let last: RefCell<Option<(&str, Failure)>> = RefCell::new(None);
    let found = runner.run(&strategy, |input| match check(input) {
        Ok(true) => {
            if last.borrow().is_none() {
                passed.set(passed.get() + 1);
            }
            Ok(())
        }
        Ok(false) => Err(TestCaseError::reject("requires")),
        Err(failure) => {
            let what = failure.1.what.clone();
            *last.borrow_mut() = Some(failure);
            Err(TestCaseError::fail(what))
        }
    });
    match found {
        Ok(()) => Ok(()),
        Err(TestError::Abort(_)) => Err(format!(
            "{id}: only {} of {runs} inputs satisfied requires (seed {seed})",
            passed.get()
        )),
        Err(TestError::Fail(why, input)) => {
            let shown = show(&input);
            let failure = check(input).err().or(last.into_inner());
            let (label, Failure { what, detail }) =
                failure.unwrap_or_else(|| (label, Failure::spec(why.message())));
            Err(format!(
                "{id} [{label}]: {what} (seed {seed}, run {})\n  input: {shown}\n  {detail}",
                passed.get()
            ))
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use proptest::prelude::any;

    fn check(
        runs: u32,
        seed: u64,
        test: impl Fn(u32) -> Result<(), Failure>,
    ) -> Result<(), String> {
        search(
            "crate::f",
            "refines",
            runs,
            seed,
            any::<u32>(),
            |x| format!("x={x:?}"),
            |_| true,
            test,
        )
    }

    fn below(limit: u32) -> impl Fn(u32) -> Result<(), Failure> {
        move |x| {
            if x < limit {
                Ok(())
            } else {
                Err(Failure::mismatch("0", &x.to_string()))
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
        let message = check(1, 1, |_| panic!("boom")).unwrap_err();
        assert_eq!(
            message,
            "crate::f [refines]: the spec failed (seed 1, run 0)\n  input: x=0\n  error: panic: boom"
        );
        let message = check(1, 1, |x| Err(Failure::broken("pos", &x.to_string()))).unwrap_err();
        assert_eq!(
            message,
            "crate::f [refines]: pos does not hold (seed 1, run 0)\n  input: x=0\n  result: 0"
        );
        assert_eq!(call(|| 1), Ok(1));
        assert_eq!(
            call(|| -> u32 { panic!("boom") }),
            Err("failed: panic: boom".to_string())
        );
        assert_eq!(
            search(
                "crate::f",
                "refines",
                1,
                1,
                any::<u32>(),
                |x| format!("x={x}"),
                |_| panic!("boom"),
                |_| Ok(())
            ),
            Err("crate::f [requires]: the spec failed (seed 1, run 0)\n  input: x=0\n  error: panic: boom".to_string())
        );
        assert_eq!(
            search(
                "crate::f",
                "refines",
                1,
                1,
                any::<u32>(),
                |_| String::new(),
                |_| false,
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
                "refines",
                runs,
                1,
                any::<u32>(),
                |x| format!("x={x}"),
                |x| x % 2 == 0,
                |x| {
                    assert!(x % 2 == 0);
                    calls.set(calls.get() + 1);
                    if fails && calls.get() > 20 {
                        if first.get() == 0 {
                            first.set(calls.get());
                        }
                        return Err(Failure::mismatch("0", "1"));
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
