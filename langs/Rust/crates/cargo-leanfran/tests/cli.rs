use std::process::Command;

struct Run {
    code: i32,
    stdout: String,
    stderr: String,
}

fn run(args: &[&str]) -> Run {
    let out = Command::new(env!("CARGO_BIN_EXE_cargo-leanfran"))
        .arg("leanfran")
        .args(args)
        .current_dir(env!("CARGO_TARGET_TMPDIR"))
        .output()
        .unwrap();
    Run {
        code: out.status.code().unwrap(),
        stdout: String::from_utf8(out.stdout).unwrap(),
        stderr: String::from_utf8(out.stderr).unwrap(),
    }
}

fn prints(args: &[&str], first: &str) {
    let r = run(args);
    assert_eq!(r.code, 0, "{args:?}: {}", r.stderr);
    assert_eq!(r.stdout.lines().next(), Some(first), "{args:?}");
    assert_eq!(r.stderr, "", "{args:?}");
}

fn rejects(args: &[&str], message: &str, place: &str) {
    let r = run(args);
    assert_eq!(r.code, 252, "{args:?}");
    assert_eq!(r.stdout, "", "{args:?}");
    assert_eq!(
        r.stderr,
        format!("leanfran: {message}\nleanfran: see '{place} --help'\n"),
        "{args:?}"
    );
}

#[test]
fn usages() {
    let usage = "usage: cargo leanfran <command> [options]";
    prints(&["--help"], usage);
    prints(&["-h"], usage);
    prints(
        &["check", "--help"],
        "usage: cargo leanfran check [options]",
    );
    prints(
        &["status", "--output", "json", "-h"],
        "usage: cargo leanfran status [options]",
    );
    prints(
        &["--version"],
        concat!("leanfran ", env!("CARGO_PKG_VERSION"), " (Lean 4.35.0)"),
    );
    let r = run(&[]);
    assert_eq!(r.code, 252);
    assert_eq!(r.stdout, "");
    assert_eq!(r.stderr.lines().next(), Some(usage));
}

#[test]
fn argument_errors() {
    let program = "cargo leanfran";
    rejects(&["help"], "unknown command 'help'", program);
    rejects(&["frobnicate"], "unknown command 'frobnicate'", program);
    rejects(
        &["--manifest-path", "Cargo.toml", "status"],
        "unknown command '--manifest-path'",
        program,
    );
    let status = "cargo leanfran status";
    rejects(
        &["status", "--no-cache"],
        "unknown option '--no-cache' for status",
        status,
    );
    rejects(
        &["status", "extra"],
        "unknown option 'extra' for status",
        status,
    );
    rejects(
        &["status", "--output"],
        "missing value for '--output'",
        status,
    );
    rejects(
        &["status", "--manifest-path", "--output", "json"],
        "missing value for '--manifest-path'",
        status,
    );
    rejects(
        &["status", "--output", "json", "--output", "json"],
        "duplicate option '--output'",
        status,
    );
    rejects(
        &["status", "--output", "xml"],
        "expected '--output json|text', got '--output xml'",
        status,
    );
    rejects(
        &["check", "--require", "sorry"],
        "expected '--require proved', got '--require sorry'",
        "cargo leanfran check",
    );
    rejects(
        &["extract", "--require", "proved"],
        "unknown option '--require' for extract",
        "cargo leanfran extract",
    );
}

#[test]
fn missing_manifest() {
    let r = run(&["status", "--manifest-path", "missing/Cargo.toml"]);
    assert_eq!(r.code, 254);
    assert_eq!(r.stdout, "");
    assert!(
        r.stderr.starts_with("leanfran: missing/Cargo.toml: "),
        "{}",
        r.stderr
    );
}
