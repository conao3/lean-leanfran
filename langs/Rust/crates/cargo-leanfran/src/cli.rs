//! The command line of `cargo leanfran`: the usages and the errors, in the form of the compiler
//! `leanfran`.

pub const USAGE_ERROR: u8 = 252;

const EXIT_CODES: &str = "exit codes: 0 success, 252 invalid parameters, 254 input that cannot be converted, 255 other errors";

pub struct Command {
    pub name: &'static str,
    pub summary: &'static str,
}

pub const COMMANDS: &[Command] = &[
    Command {
        name: "scan",
        summary: "Print the lean! blocks and the functions of a project as JSON (run by leanfran --lang rust).",
    },
    Command {
        name: "translate",
        summary: "Translate the functions of a project to Lean with Charon and Aeneas (run by leanfran --lang rust).",
    },
];

/// What the arguments ask for.
pub enum Request {
    /// Print the text: to the standard output with code 0, or to the standard error with
    /// [`USAGE_ERROR`].
    Print(String),
    Usage(String),
    Fail(leanfran_build::Error),
    Run(&'static Command),
}

pub fn program_usage() -> String {
    let mut s = String::from(
        "usage: cargo leanfran <command> [options]\n       cargo leanfran --version\n\ncommands:\n",
    );
    for c in COMMANDS {
        s.push_str(&format!("  {}\n      {}\n", c.name, c.summary));
    }
    s.push_str(&format!(
        "\nenvironment: CHARON, AENEAS (the executables of translate; default from PATH)\n\n`leanfran --lang rust sync`, `check` and `status` run the commands in the project.\n\n{EXIT_CODES}\n"
    ));
    s
}

fn command_usage(c: &Command) -> String {
    format!(
        "usage: cargo leanfran {} [options]\n\n{}\n\noptions:\n  --help, -h\n      Print this help.\n\n{EXIT_CODES}\n",
        c.name, c.summary
    )
}

fn is_help(arg: &str) -> bool {
    arg == "--help" || arg == "-h"
}

fn usage_error(place: &str, message: &str) -> Request {
    Request::Usage(format!(
        "leanfran: {message}\nleanfran: see '{place} --help'\n"
    ))
}

/// Reads the arguments after `cargo leanfran`.
pub fn read(args: &[String]) -> Request {
    let Some(first) = args.first() else {
        return Request::Usage(program_usage());
    };
    if is_help(first) {
        return Request::Print(program_usage());
    }
    if args.len() == 1 && first == "--version" {
        return Request::Print(format!(
            "leanfran {} (Lean {})\n",
            env!("CARGO_PKG_VERSION"),
            crate::project::LEAN_VERSION
        ));
    }
    let Some(command) = COMMANDS.iter().find(|c| c.name == first) else {
        return usage_error("cargo leanfran", &format!("unknown command '{first}'"));
    };
    if args[1..].iter().any(|a| is_help(a)) {
        return Request::Print(command_usage(command));
    }
    if let Err(e) = crate::project::check_versions() {
        return Request::Fail(e);
    }
    match args.get(1) {
        None => Request::Run(command),
        Some(arg) => usage_error(
            &format!("cargo leanfran {}", command.name),
            &format!("unknown option '{arg}' for {}", command.name),
        ),
    }
}
