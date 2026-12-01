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
    prints(&["scan", "--help"], "usage: cargo leanfran scan [options]");
    prints(
        &["translate", "extra", "-h"],
        "usage: cargo leanfran translate [options]",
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
    for command in ["help", "frobnicate", "init", "extract", "check", "status"] {
        rejects(&[command], &format!("unknown command '{command}'"), program);
    }
    rejects(
        &["--manifest-path", "Cargo.toml", "scan"],
        "unknown command '--manifest-path'",
        program,
    );
}
