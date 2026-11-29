//! `cargo leanfran check`.

use crate::cli::UNMET;
use crate::extract::{
    instance_spec, instance_types, modelled_by_library, resolve_all, rust_extern,
};
use crate::{
    check_package, exit_code, message, print_states, read_lock, states, tool, Crate, Specs,
};
use leanfran_build::gen;
use leanfran_build::lake::{self, Message};
use leanfran_build::lock::{Function, Lock, Obligation};
use leanfran_build::model::CrateItems;
use leanfran_build::{lake_build, Error};
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::Command;

fn lean_files(root: &Path, dir: &Path, out: &mut Vec<PathBuf>) {
    let Ok(entries) = fs::read_dir(dir) else {
        return;
    };
    for e in entries.flatten() {
        let p = e.path();
        if p.is_dir() {
            lean_files(root, &p, out);
        } else if p.extension().is_some_and(|x| x == "lean") {
            out.push(p.strip_prefix(root).unwrap_or(&p).to_path_buf());
        }
    }
}

fn module_name(rel: &Path) -> String {
    let s = leanfran_build::syntax::normalize_path(&rel.with_extension(""));
    s.replace('/', ".")
}

fn imports(text: &str) -> Vec<String> {
    text.lines()
        .filter_map(|l| {
            let l = l.trim_start();
            let l = l.strip_prefix("public ").unwrap_or(l);
            l.strip_prefix("import ").map(|m| m.trim().to_string())
        })
        .collect()
}

/// The proofs in `sources` that import a Lean library of another language of the project,
/// directly or through other proofs, or that only such proofs import.
fn proofs_of_other_languages(sources: &BTreeMap<String, String>) -> BTreeSet<String> {
    let imports: BTreeMap<&str, Vec<String>> = sources
        .iter()
        .map(|(m, t)| (m.as_str(), imports(t)))
        .collect();
    let other = |module: &str| {
        let root = module.split('.').next().unwrap_or("");
        gen::OTHER_LIBRARIES.contains(&root)
    };
    let mut out: BTreeSet<String> = BTreeSet::new();
    loop {
        let more: Vec<String> = imports
            .iter()
            .filter(|(m, i)| !out.contains(**m) && i.iter().any(|i| other(i) || out.contains(i)))
            .map(|(m, _)| m.to_string())
            .collect();
        if more.is_empty() {
            break;
        }
        out.extend(more);
    }
    loop {
        let more: Vec<String> = imports
            .iter()
            .filter(|(m, i)| {
                let rust = i.iter().any(|i| i.starts_with("LeanRustGen."));
                let mut users = imports
                    .iter()
                    .filter(|(_, i)| i.iter().any(|i| i == **m))
                    .map(|(u, _)| *u)
                    .peekable();
                !out.contains(**m)
                    && !rust
                    && users.peek().is_some()
                    && users.all(|u| out.contains(u))
            })
            .map(|(m, _)| m.to_string())
            .collect();
        if more.is_empty() {
            break;
        }
        out.extend(more);
    }
    out
}

/// Builds the targets in `lean/`: everything, or without the proofs `skipped`. An error outside
/// the proofs is an error; the errors in the proofs are printed, and the result is the files
/// with them, relative to the package.
fn build(
    lean: &Path,
    sources: &BTreeMap<String, String>,
    skipped: &BTreeSet<String>,
) -> Result<BTreeSet<String>, Error> {
    let mut cmd = Command::new(tool("LAKE", "lake"));
    cmd.arg("build").current_dir(lean);
    if !skipped.is_empty() {
        cmd.arg("LeanRustGen").args(
            sources
                .keys()
                .filter(|m| !skipped.contains(*m))
                .map(|m| format!("+{m}")),
        );
    }
    let out = cmd
        .output()
        .map_err(|e| Error::environment(format!("cannot run lake: {e}")))?;
    if out.status.success() {
        return Ok(BTreeSet::new());
    }
    let log = format!(
        "{}{}",
        String::from_utf8_lossy(&out.stdout),
        String::from_utf8_lossy(&out.stderr)
    );
    let messages: Vec<Message> = lake::messages(&log, lean)
        .into_iter()
        .filter(|m| m.severity == "error")
        .collect();
    let failed: BTreeSet<String> = messages.iter().filter_map(|m| m.file.clone()).collect();
    if failed.is_empty() {
        return Err(
            Error::content("lake build failed").with_output(lake::errors(&log, lean, "lean"))
        );
    }
    let generated: Vec<&str> = failed
        .iter()
        .filter(|f| !f.starts_with("Proofs/"))
        .map(String::as_str)
        .collect();
    if !generated.is_empty() {
        return Err(Error::content(format!(
            "lake build failed outside lean/Proofs/ ({})",
            generated.join(", ")
        ))
        .with_output(lake::errors(&log, lean, "lean")));
    }
    for m in messages.iter().filter(|m| m.file.is_some()) {
        eprintln!("{}", m.render("lean"));
    }
    Ok(failed)
}

/// The answer of `leanfran --lang rust obligations check` for an obligation.
struct Judgement {
    obligation: Obligation,
    column: u64,
}

/// The states of the obligations of `functions`, whose proofs are in `modules`.
fn judge(
    c: &Crate,
    functions: &[Function],
    modules: &[String],
) -> Result<BTreeMap<(String, String), Judgement>, Error> {
    let refs: Vec<(&Function, &Obligation)> = functions
        .iter()
        .flat_map(|f| f.obligations.iter().map(move |o| (f, o)))
        .collect();
    let query: Vec<serde_json::Value> = refs
        .iter()
        .map(|(f, o)| serde_json::json!({ "model": f.model, "label": o.label }))
        .collect();
    let tmp = c.target_dir.join("leanfran");
    fs::create_dir_all(&tmp)?;
    let qfile = tmp.join("obligations.json");
    fs::write(&qfile, serde_json::Value::Array(query).to_string())?;
    let what = "leanfran --lang rust obligations check";
    message(what);
    let out = Command::new(tool("LEANFRAN_CLI", "leanfran"))
        .args(["--lang", "rust", "obligations", "check", "--lake-dir"])
        .arg(c.lean_dir())
        .arg("--obligations")
        .arg(&qfile)
        .arg("--modules")
        .args(modules)
        .output()
        .map_err(|e| Error::environment(format!("cannot run leanfran: {e}")))?;
    if !out.status.success() {
        return Err(Error::child(out.status, format!("{what} failed"))
            .with_output(String::from_utf8_lossy(&out.stderr)));
    }
    let result: Vec<serde_json::Value> = serde_json::from_slice(&out.stdout)
        .map_err(|e| Error::environment(format!("{what}: {e}")))?;
    if result.len() != refs.len() {
        return Err(Error::environment(format!(
            "{what}: {} answers for {} obligations",
            result.len(),
            refs.len()
        )));
    }
    let mut states = BTreeMap::new();
    for ((f, _), answer) in refs.iter().zip(result) {
        let column = answer.get("column").and_then(|c| c.as_u64()).unwrap_or(0);
        let mut obligation: Obligation = serde_json::from_value(answer)
            .map_err(|e| Error::environment(format!("{what}: {e}")))?;
        if obligation.status == "sorry" {
            obligation.axioms.retain(|a| a != "sorryAx");
        }
        states.insert(
            (f.id.clone(), obligation.label.clone()),
            Judgement { obligation, column },
        );
    }
    Ok(states)
}

/// The diagnostic of an obligation that the compiler rejects.
fn diagnostic(items: &CrateItems, f: &Function, j: &Judgement) -> String {
    let o = &j.obligation;
    if o.file.is_empty() || o.line == 0 {
        return match items.models.iter().find(|m| m.rust == f.id) {
            Some(m) => m.error(&o.detail),
            None => format!("error: {}", o.detail),
        };
    }
    format!(
        "lean/{}:{}:{}: error: {}",
        o.file, o.line, j.column, o.detail
    )
}

pub fn check(c: &Crate, require: bool) -> Result<u8, Error> {
    let lock = read_lock(c)?;
    let before = states(c, &lock)?;
    if before.models.is_empty() {
        if !before.removed.is_empty() {
            Lock::update(&c.project, Vec::new()).map_err(Error::content)?;
        }
        return Ok(0);
    }
    check_package(c)?;
    let b = c.builder();
    let mut functions: Vec<Function> = lock.functions(&c.project).cloned().collect();
    if functions.is_empty() {
        message("leanfran.lock has no models: run `cargo leanfran extract`");
        return Ok(UNMET);
    }
    let mut changed: Vec<&str> = before
        .models
        .iter()
        .filter(|m| m.needs_extract())
        .map(|m| m.rust.as_str())
        .collect();
    changed.extend(before.removed.iter().map(String::as_str));
    if !changed.is_empty() {
        message(format!(
            "the source changed since `cargo leanfran extract` ({}): run it again",
            changed.join(", ")
        ));
        return Ok(UNMET);
    }
    let items = b.scan_items()?;
    let specs = Specs::new(c)?;
    let resolved = resolve_all(c, &items, &specs)?;
    let lean = c.lean_dir();
    let mut proofs = Vec::new();
    lean_files(&lean, &lean.join("Proofs"), &mut proofs);
    let mut obligation_files = Vec::new();
    lean_files(
        &lean,
        &lean.join("LeanRustGen").join("Obligation"),
        &mut obligation_files,
    );
    let sources: BTreeMap<String, String> = proofs
        .iter()
        .map(|p| {
            (
                module_name(p),
                fs::read_to_string(lean.join(p)).unwrap_or_default(),
            )
        })
        .collect();
    let skipped = proofs_of_other_languages(&sources);
    message("lake build");
    let failed = build(&lean, &sources, &skipped)?;
    let mut bad: BTreeSet<String> = failed.iter().map(|f| module_name(Path::new(f))).collect();
    bad.extend(skipped);
    loop {
        let more: Vec<String> = sources
            .iter()
            .filter(|(m, t)| !bad.contains(*m) && imports(t).iter().any(|i| bad.contains(i)))
            .map(|(m, _)| m.clone())
            .collect();
        if more.is_empty() {
            break;
        }
        bad.extend(more);
    }
    let mut modules: Vec<String> = obligation_files.iter().map(|p| module_name(p)).collect();
    modules.extend(sources.keys().filter(|m| !bad.contains(*m)).cloned());

    let judged = judge(c, &functions, &modules)?;
    for f in &mut functions {
        for i in 0..f.obligations.len() {
            let label = f.obligations[i].label.clone();
            let Some(j) = judged.get(&(f.id.clone(), label.clone())) else {
                continue;
            };
            let mut o = j.obligation.clone();
            if !o.detail.is_empty()
                && ["failed", "unextracted", "mismatch"].contains(&o.status.as_str())
            {
                eprintln!("{}", diagnostic(&items, f, j));
            }
            if !o.file.is_empty() {
                o.file = c.project.path(&format!("lean/{}", o.file));
            }
            if o.status == "missing" {
                let theorem = f.theorem(&label);
                let short: Vec<&str> = theorem.rsplitn(4, '.').take(3).collect();
                let tail = short.into_iter().rev().collect::<Vec<_>>().join(".");
                if let Some(file) = failed
                    .iter()
                    .find(|f| fs::read_to_string(lean.join(f)).is_ok_and(|t| t.contains(&tail)))
                {
                    o.status = "failed".to_string();
                    o.file = c.project.path(&format!("lean/{file}"));
                }
            }
            f.obligations[i] = o;
        }
    }

    let mut csimp = String::new();
    let mut csimp_imports = BTreeSet::new();
    let mut replaced = BTreeSet::new();
    for (f, requires, obls) in &resolved {
        let Some(m) = functions.iter().find(|m| m.id == f.rust) else {
            continue;
        };
        if requires.is_some() {
            continue;
        }
        let Some((_, spec)) = obls.iter().find(|(l, _)| l == "refines") else {
            continue;
        };
        if !spec.boolean {
            continue;
        }
        let proved = |label: &str| m.obligation(label).is_some_and(|o| o.status == "proved");
        let mut replacements: Vec<(String, String, Vec<String>)> = Vec::new();
        if f.sig.generics.is_empty() {
            if proved("refines") {
                replacements.push((String::new(), "refines".into(), Vec::new()));
            }
        } else {
            for inst in &f.attr.instances {
                let types = instance_types(f, inst);
                let suffix = format!(".{}", leanfran_build::model::instance_name(inst));
                if f.attr.per_instance() {
                    if proved(&format!("refines{suffix}")) {
                        replacements.push((suffix.clone(), format!("refines{suffix}"), types));
                    }
                } else if proved("refines") && modelled_by_library(f, &types) {
                    replacements.push((suffix, "refines".into(), types));
                }
            }
        }
        for (suffix, label, types) in replacements {
            let s = instance_spec(spec, &types, f)?;
            let s = s.lean.trim_start_matches("_root_.").to_string();
            if !replaced.insert(s.clone()) {
                continue;
            }
            if let Some(i) = &spec.import {
                csimp_imports.insert(i.clone());
            }
            let lean_name = &m.model;
            let _ = writeln!(
                csimp,
                "/-- `{s}` runs the Rust function `{}`: `{lean_name}.proof.{label}` proves that it computes the spec. -/\n\
                 @[extern \"{}\"]\ndef {lean_name}.impl{suffix} : type_of% @{s} := @{s}\n\n\
                 @[csimp] theorem {lean_name}.csimp{suffix} : @{s} = @{lean_name}.impl{suffix} := rfl\n",
                f.rust,
                rust_extern(&items, f, &types),
            );
        }
    }
    let csimp_path = b.csimp_path();
    if csimp.is_empty() {
        if csimp_path.exists() {
            fs::remove_file(&csimp_path)?;
        }
    } else {
        let mut text = format!(
            "{}import {}\n",
            gen::lean_header(),
            gen::model_module(&c.ident())
        );
        for i in &csimp_imports {
            let _ = writeln!(text, "import {i}");
        }
        text.push_str("open Aeneas Aeneas.Std Result\n\n");
        text.push_str(&csimp);
        if fs::read_to_string(&csimp_path).ok().as_deref() != Some(text.as_str()) {
            fs::write(&csimp_path, &text)?;
        }
        lake_build(&lean, &["LeanRustGen.Csimp"])?;
    }
    Lock::update(&c.project, functions).map_err(Error::content)?;
    let after = states(c, &read_lock(c)?)?;
    print_states(&after);
    let code = exit_code(&after, require);
    if code != 0 {
        message("obligations did not pass check");
    }
    Ok(code)
}
