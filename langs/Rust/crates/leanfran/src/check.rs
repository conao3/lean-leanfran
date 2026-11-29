//! The property-based testing of `#[model]` and `#[opaque]` (the `proptest` crate).
//!
//! The tests run with the inputs of a seed: `LEANFRAN_RUNS` is the number of inputs (default
//! 200), `LEANFRAN_SEED` the seed (default 1).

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

    fn panicked(message: &str) -> Failure {
        Failure {
            what: "the test panicked".to_string(),
            detail: format!("result: {message}"),
        }
    }
}

/// The value of `f`, or `panicked: <message>`.
pub fn call<T>(f: impl FnOnce() -> T) -> Result<T, String> {
    catch_unwind(AssertUnwindSafe(f)).map_err(|payload| {
        let message = payload
            .downcast_ref::<&str>()
            .map(|s| s.to_string())
            .or_else(|| payload.downcast_ref::<String>().cloned());
        match message {
            Some(m) => format!("panicked: {m}"),
            None => "panicked".to_string(),
        }
    })
}

/// The identifier of the function `rest` in `cargo leanfran status`: `module` is the
/// `module_path!()` of the module of its test.
pub fn id(module: &str, rest: &str) -> String {
    let mut segments: Vec<&str> = module.split("::").collect();
    segments.pop();
    if let Some(first) = segments.first_mut() {
        *first = "crate";
    }
    segments.push(rest);
    segments.join("::")
}

fn number(name: &str, text: Option<String>, default: u64) -> Result<u64, String> {
    match text {
        Some(text) if !text.is_empty() => {
            let digits = text.bytes().all(|b| b.is_ascii_digit());
            match text.parse() {
                Ok(n) if digits => Ok(n),
                _ => Err(format!(
                    "leanfran: {name} must be a decimal number (got {text:?})"
                )),
            }
        }
        _ => Ok(default),
    }
}

/// The number of inputs and the seed.
fn settings(runs: Option<String>, seed: Option<String>) -> Result<(u32, u64), String> {
    let runs = number("LEANFRAN_RUNS", runs, 200)?;
    let runs = u32::try_from(runs).ok().filter(|n| *n > 0).ok_or_else(|| {
        format!(
            "leanfran: LEANFRAN_RUNS must be between 1 and {} (got {runs})",
            u32::MAX
        )
    })?;
    Ok((runs, number("LEANFRAN_SEED", seed, 1)?))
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
    let var = |name: &str| std::env::var(name).ok();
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
        max_global_rejects: runs.saturating_mul(4).max(1024),
        max_shrink_iters: 4096,
        rng_seed: RngSeed::Fixed(seed),
        failure_persistence: None,
        ..Config::default()
    });
    let test =
        |input| call(|| test(input)).unwrap_or_else(|message| Err(Failure::panicked(&message)));
    let passed = Cell::new(0u64);
    let last: RefCell<Option<Failure>> = RefCell::new(None);
    let found = runner.run(&strategy, |input| {
        if !requires(&input) {
            return Err(TestCaseError::reject("requires"));
        }
        match test(input) {
            Ok(()) => {
                if last.borrow().is_none() {
                    passed.set(passed.get() + 1);
                }
                Ok(())
            }
            Err(failure) => {
                let what = failure.what.clone();
                *last.borrow_mut() = Some(failure);
                Err(TestCaseError::fail(what))
            }
        }
    });
    match found {
        Ok(()) => Ok(()),
        Err(TestError::Abort(_)) if passed.get() == 0 => {
            Err(format!("{id}: no input satisfied requires"))
        }
        Err(TestError::Abort(why)) => Err(format!("{id} [{label}]: {why}")),
        Err(TestError::Fail(why, input)) => {
            let shown = show(&input);
            let failure = test(input).err().or(last.into_inner());
            let Failure { what, detail } =
                failure.unwrap_or_else(|| Failure::panicked(why.message()));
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
            "crate::f [refines]: the test panicked (seed 1, run 0)\n  input: x=0\n  result: panicked: boom"
        );
        let message =
            check(1, 1, |x| Err(Failure::broken("specs::pos", &x.to_string()))).unwrap_err();
        assert_eq!(
            message,
            "crate::f [refines]: specs::pos does not hold (seed 1, run 0)\n  input: x=0\n  result: 0"
        );
        assert_eq!(call(|| 1), Ok(1));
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
            Err("crate::f: no input satisfied requires".to_string())
        );
    }

    #[test]
    fn environment() {
        let text = |s: &str| Some(s.to_string());
        assert_eq!(settings(None, None), Ok((200, 1)));
        assert_eq!(settings(text(""), text("")), Ok((200, 1)));
        assert_eq!(settings(text("3"), text("7")), Ok((3, 7)));
        assert_eq!(
            settings(text("many"), None),
            Err("leanfran: LEANFRAN_RUNS must be a decimal number (got \"many\")".to_string())
        );
        assert_eq!(
            settings(None, text("-1")),
            Err("leanfran: LEANFRAN_SEED must be a decimal number (got \"-1\")".to_string())
        );
        assert_eq!(
            settings(text("0"), None),
            Err("leanfran: LEANFRAN_RUNS must be between 1 and 4294967295 (got 0)".to_string())
        );
    }

    #[test]
    fn ids() {
        assert_eq!(id("app::__leanfran_f", "f"), "crate::f");
        assert_eq!(id("app::a::b::__leanfran_T_f", "T::f"), "crate::a::b::T::f");
    }
}
