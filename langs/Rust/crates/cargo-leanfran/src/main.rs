//! `cargo leanfran`: the `lean!` blocks and the `#[leanfran::model]` functions of a Cargo project,
//! for the compiler.
//!
//! - `scan` prints the blocks and the functions as JSON. It reads the source, without rustc and
//!   without Lean.
//! - `translate` translates the functions with Charon and Aeneas and prints the Lean modules of the
//!   models and the obligations as JSON.
//!
//! `leanfran --lang rust sync`, `check` and `status` run them in the project.

mod callers;
mod cli;
mod conditions;
mod gen;
mod lean;
mod llbc;
mod project;
mod scan;
mod translate;

use cli::{Request, USAGE_ERROR};
use leanfran_build::Error;
use std::process::ExitCode;

/// An error of a command.
pub enum Failure {
    /// Invalid parameters.
    Usage(String),
    Error(Error),
}

impl From<Error> for Failure {
    fn from(e: Error) -> Self {
        Failure::Error(e)
    }
}

/// Prints a message or the progress to the standard error.
pub fn message(text: impl std::fmt::Display) {
    eprintln!("leanfran: {text}");
}

fn execute(command: &str) -> Result<(), Failure> {
    let text = std::io::read_to_string(std::io::stdin()).map_err(Error::from)?;
    let request = project::request(&text)
        .map_err(|e| Failure::Usage(format!("the input of {command} {e}")))?;
    let output = if command == "scan" {
        scan::scan(&request)
    } else {
        translate::translate(&request)
    }?;
    println!("{output}");
    Ok(())
}

fn report(e: &Error) -> ExitCode {
    eprintln!("{e}");
    ExitCode::from(e.code())
}

/// The stack of the parser, which calls itself for each operator of an expression.
const STACK: usize = 256 << 20;

fn main() -> ExitCode {
    let thread = std::thread::Builder::new().stack_size(STACK).spawn(run);
    match thread.map(|t| t.join()) {
        Ok(Ok(code)) => code,
        Ok(Err(panic)) => std::panic::resume_unwind(panic),
        Err(e) => report(&Error::from(e)),
    }
}

fn run() -> ExitCode {
    let mut args: Vec<String> = std::env::args().skip(1).collect();
    if args.first().is_some_and(|a| a == "leanfran") {
        args.remove(0);
    }
    match cli::read(&args) {
        Request::Print(text) => {
            print!("{text}");
            ExitCode::SUCCESS
        }
        Request::Usage(text) => {
            eprint!("{text}");
            ExitCode::from(USAGE_ERROR)
        }
        Request::Fail(e) => report(&e),
        Request::Run(command) => match execute(command.name) {
            Ok(()) => ExitCode::SUCCESS,
            Err(Failure::Error(e)) => report(&e),
            Err(Failure::Usage(text)) => {
                message(text);
                ExitCode::from(USAGE_ERROR)
            }
        },
    }
}
