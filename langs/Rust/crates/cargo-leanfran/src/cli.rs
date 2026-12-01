//! The command line of `cargo leanfran`: the option tables, the usages and the errors, in the
//! form of the compiler `leanfran`.

pub const USAGE_ERROR: u8 = 252;
pub const UNMET: u8 = 1;

const EXIT_CODES: &str = "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), 252 invalid parameters, 254 input that cannot be converted, 255 other errors";

/// An option, with a value unless `metavar` is empty.
pub struct Opt {
    pub name: &'static str,
    pub metavar: &'static str,
    pub choices: &'static [&'static str],
    pub default: Option<&'static str>,
    pub description: &'static str,
}

impl Opt {
    fn value(&self) -> String {
        if self.choices.is_empty() {
            self.metavar.to_string()
        } else {
            self.choices.join("|")
        }
    }

    fn usage(&self) -> String {
        let mut s = format!("  {}", self.name);
        if !self.value().is_empty() {
            s.push_str(&format!(" {}", self.value()));
        }
        if let Some(d) = self.default {
            s.push_str(&format!(" (default: {d})"));
        }
        format!("{s}\n      {}\n", self.description)
    }
}

pub struct Command {
    pub name: &'static str,
    pub summary: &'static str,
    pub options: &'static [Opt],
}

const MANIFEST_PATH: Opt = Opt {
    name: "--manifest-path",
    metavar: "<Cargo.toml>",
    choices: &[],
    default: None,
    description: "The manifest of the crate (default: the package of the current directory).",
};

const REQUIRE: Opt = Opt {
    name: "--require",
    metavar: "<state>",
    choices: &["proved"],
    default: None,
    description: "Exit with 1 unless every obligation is proved (default: require of [check] in leanfran.toml).",
};

pub const COMMANDS: &[Command] = &[
    Command {
        name: "init",
        summary: "Create the crate's Lean package lean/ (requiring Aeneas) and fetch Mathlib's build cache.",
        options: &[
            MANIFEST_PATH,
            Opt {
                name: "--packages-dir",
                metavar: "<dir>",
                choices: &[],
                default: Some(".lake/packages"),
                description: "Lake's packages directory, relative to lean/ (shared between crates).",
            },
            Opt {
                name: "--no-cache",
                metavar: "",
                choices: &[],
                default: None,
                description: "Do not run `lake exe cache get`.",
            },
        ],
    },
    Command {
        name: "extract",
        summary: "Translate the #[leanfran::model] functions to Lean and state their obligations.",
        options: &[MANIFEST_PATH],
    },
    Command {
        name: "check",
        summary: "Build lean/, check the proofs of the obligations and record their states.",
        options: &[MANIFEST_PATH, REQUIRE],
    },
    Command {
        name: "status",
        summary: "Print the states of the obligations.",
        options: &[
            MANIFEST_PATH,
            REQUIRE,
            Opt {
                name: "--output",
                metavar: "<format>",
                choices: &["json", "text"],
                default: Some("text"),
                description: "Format: the states, or the section of the lockfile as JSON.",
            },
        ],
    },
    Command {
        name: "scan",
        summary: "Print the lean! blocks of a project as JSON (run by leanfran --lang rust sync).",
        options: &[],
    },
];

/// The options of a command line.
#[derive(Debug, Default)]
pub struct Parsed {
    values: Vec<(&'static str, String)>,
}

impl Parsed {
    pub fn get(&self, name: &str) -> Option<&str> {
        self.values
            .iter()
            .find(|(n, _)| *n == name)
            .map(|(_, v)| v.as_str())
    }

    pub fn flag(&self, name: &str) -> bool {
        self.get(name).is_some()
    }
}

/// What the arguments ask for.
pub enum Request {
    /// Print the text: to the standard output with code 0, or to the standard error with
    /// [`USAGE_ERROR`].
    Print(String),
    Usage(String),
    Fail(leanfran_build::Error),
    Run(&'static Command, Parsed),
}

pub fn program_usage() -> String {
    let mut s = String::from(
        "usage: cargo leanfran <command> [options]\n       cargo leanfran --version\n\ncommands:\n",
    );
    for c in COMMANDS {
        s.push_str(&format!("  {}\n      {}\n", c.name, c.summary));
    }
    s.push_str(&format!(
        "\nenvironment: CHARON, AENEAS, LAKE, LEANFRAN_CLI (the executables; default from PATH)\n\n`cargo leanfran <command> --help` prints the options of a command.\n\n{EXIT_CODES}\n"
    ));
    s
}

fn command_usage(c: &Command) -> String {
    let options: String = c.options.iter().map(Opt::usage).collect();
    format!(
        "usage: cargo leanfran {} [options]\n\n{}\n\noptions:\n{options}  --help, -h\n      Print this help.\n\n{EXIT_CODES}\n",
        c.name, c.summary
    )
}

fn is_help(arg: &str) -> bool {
    arg == "--help" || arg == "-h"
}

fn parse(c: &Command, args: &[String]) -> Result<Parsed, String> {
    let mut parsed = Parsed::default();
    let mut rest = args.iter();
    while let Some(key) = rest.next() {
        let Some(opt) = c.options.iter().find(|o| o.name == key) else {
            return Err(format!("unknown option '{key}' for {}", c.name));
        };
        if parsed.flag(opt.name) {
            return Err(format!("duplicate option '{key}'"));
        }
        if opt.metavar.is_empty() {
            parsed.values.push((opt.name, String::new()));
            continue;
        }
        let value = rest
            .next()
            .filter(|v| !v.is_empty() && !v.starts_with("--"))
            .ok_or_else(|| format!("missing value for '{key}'"))?;
        if !opt.choices.is_empty() && !opt.choices.contains(&value.as_str()) {
            return Err(format!(
                "expected '{key} {}', got '{key} {value}'",
                opt.value()
            ));
        }
        parsed.values.push((opt.name, value.clone()));
    }
    Ok(parsed)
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
            crate::scan::lean_version()
        ));
    }
    let Some(command) = COMMANDS.iter().find(|c| c.name == first) else {
        return usage_error("cargo leanfran", &format!("unknown command '{first}'"));
    };
    if args[1..].iter().any(|a| is_help(a)) {
        return Request::Print(command_usage(command));
    }
    if command.name == "scan" {
        if let Err(e) = crate::scan::check_versions() {
            return Request::Fail(e);
        }
    }
    match parse(command, &args[1..]) {
        Ok(parsed) => Request::Run(command, parsed),
        Err(e) => usage_error(&format!("cargo leanfran {}", command.name), &e),
    }
}
