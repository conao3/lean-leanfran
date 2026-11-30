//! The state of the obligations of a crate, from its source and its lockfile, without Lean or
//! Charon: `stale` when an item a model was extracted from, a spec or a proof changed, `unextracted`
//! when a modelled function or an obligation is not in the lockfile, `removed` for a function
//! that is only in the lockfile, the state recorded by `cargo leanfran check` otherwise.

use crate::lock::{Inputs, Lock};
use crate::model::{CrateItems, ModelFn, SpecRef};
use crate::project::Project;
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;

#[derive(Debug, Clone, PartialEq)]
pub struct ObligationState {
    pub label: String,
    /// The spec as written in the attribute.
    pub spec: String,
    /// The Lean name of the spec, when extracted.
    pub spec_lean: String,
    pub status: String,
    pub axioms: Vec<String>,
    /// `true` when the spec changed since the extraction.
    pub spec_changed: bool,
    /// `<model>.proof.<label>`, when extracted.
    pub theorem: String,
}

#[derive(Debug, Clone, PartialEq)]
pub struct ModelState {
    pub rust: String,
    pub lean: String,
    pub doc_file: String,
    pub obligations: Vec<ObligationState>,
    /// What changed since the extraction.
    pub changed: Vec<String>,
    /// `true` when the Lean files of the crate changed since `cargo leanfran check`.
    pub proofs_changed: bool,
}

impl ModelState {
    /// `true` when `cargo leanfran extract` has to run before `cargo leanfran check`.
    pub fn needs_extract(&self) -> bool {
        self.lean.is_empty()
            || !self.changed.is_empty()
            || self
                .obligations
                .iter()
                .any(|o| o.spec_changed || o.theorem.is_empty())
    }
}

/// The states of a crate.
#[derive(Debug, Clone, Default, PartialEq)]
pub struct States {
    pub models: Vec<ModelState>,
    /// The functions that are only in the lockfile.
    pub removed: Vec<String>,
}

/// The states of the modelled functions of `items`. `keys` are the current hashes of the specs
/// ([`crate::Builder::spec_hashes`]), `proofs` that of the Lean files of the crate
/// ([`crate::Builder::proofs_hash`]), or `None` when they may be missing.
pub fn states(
    items: &CrateItems,
    lock: &Lock,
    project: &Project,
    keys: &BTreeMap<String, String>,
    proofs: Option<&str>,
    crate_ident: &str,
) -> States {
    let ids: BTreeSet<&str> = items.models.iter().map(|f| f.rust.as_str()).collect();
    States {
        models: items
            .models
            .iter()
            .map(|f| model_state(f, items, lock, project, keys, proofs, crate_ident))
            .collect(),
        removed: lock
            .functions(project)
            .filter(|f| !ids.contains(f.id.as_str()))
            .map(|f| f.id.clone())
            .collect(),
    }
}

fn model_state(
    f: &ModelFn,
    items: &CrateItems,
    lock: &Lock,
    project: &Project,
    keys: &BTreeMap<String, String>,
    proofs: Option<&str>,
    crate_ident: &str,
) -> ModelState {
    let entry = lock.functions(project).find(|m| m.id == f.rust);
    let labels = f.attr.obligation_labels();
    let instances: Vec<String> = f
        .attr
        .instances
        .iter()
        .map(crate::model::type_text)
        .collect();
    let changed: Vec<String> = match entry {
        Some(m) => {
            let mut c: Vec<String> = m
                .data
                .items
                .iter()
                .filter(|i| items.hashes.get(&i.rust) != Some(&i.hash))
                .map(|i| i.rust.clone())
                .collect();
            if m.data.instances != instances {
                c.push(format!("instances of {}", f.rust));
            }
            if m.obligations
                .iter()
                .any(|o| !labels.iter().any(|(l, _, _)| *l == o.label))
            {
                c.push(format!("the obligations of {}", f.rust));
            }
            if lock
                .section
                .as_ref()
                .is_some_and(|s| s.inputs != Inputs::current())
            {
                c.push("leanfran".to_string());
            }
            c
        }
        None => Vec::new(),
    };
    let proofs_changed = entry
        .zip(proofs)
        .is_some_and(|(m, proofs)| m.data.proofs != proofs);
    let obligations = labels
        .into_iter()
        .map(|(label, spec, _)| {
            let spec_text = match spec {
                SpecRef::Path(p) => crate::model::path_string(p),
                SpecRef::Lean(s) => s.clone(),
            };
            let recorded = entry.and_then(|m| Some((m, m.obligation(&label)?, m.spec(&label)?)));
            match recorded {
                Some((m, o, s)) => {
                    let spec_changed =
                        !s.spec_block.is_empty() && keys.get(&s.spec_block) != Some(&s.spec_hash);
                    let status = if !changed.is_empty() || spec_changed || proofs_changed {
                        "stale".to_string()
                    } else {
                        o.status.clone()
                    };
                    ObligationState {
                        spec: spec_text,
                        spec_lean: s.spec.clone(),
                        status,
                        axioms: o.axioms.clone(),
                        spec_changed,
                        theorem: m.theorem(&label),
                        label,
                    }
                }
                None => ObligationState {
                    label,
                    spec: spec_text,
                    spec_lean: String::new(),
                    status: "unextracted".to_string(),
                    axioms: Vec::new(),
                    spec_changed: false,
                    theorem: String::new(),
                },
            }
        })
        .collect();
    ModelState {
        rust: f.rust.clone(),
        lean: entry.map(|m| m.model.clone()).unwrap_or_default(),
        doc_file: f.doc_file(crate_ident),
        obligations,
        changed,
        proofs_changed,
    }
}

/// The rustdoc section of a model.
pub fn doc_text(m: &ModelState) -> String {
    let mut s = String::from("\n\n# Verification\n\n");
    if m.lean.is_empty() {
        s.push_str("Not extracted: run `cargo leanfran extract`.\n");
    } else {
        let _ = writeln!(s, "Lean model: `{}`.\n", m.lean);
    }
    if m.obligations.is_empty() {
        s.push_str("No obligations: the model is for theorems written in Lean.\n");
    } else {
        s.push_str("| Obligation | Spec | State | Theorem | Axioms |\n|---|---|---|---|---|\n");
        for o in &m.obligations {
            let spec = if o.spec_lean.is_empty() {
                format!("`{}`", o.spec)
            } else {
                format!("`{}`", o.spec_lean)
            };
            let theorem = if o.theorem.is_empty() {
                String::new()
            } else {
                format!("`{}`", o.theorem)
            };
            let _ = writeln!(
                s,
                "| `{}` | {spec} | {} | {theorem} | {} |",
                o.label,
                o.status,
                o.axioms.join(", ")
            );
        }
    }
    s
}

/// One warning per model with stale or unextracted obligations, and per removed function.
pub fn warnings(states: &States) -> Vec<String> {
    let mut out = Vec::new();
    for m in &states.models {
        let stale = m.obligations.iter().filter(|o| o.status == "stale").count();
        let unextracted = m
            .obligations
            .iter()
            .filter(|o| o.status == "unextracted")
            .count();
        if m.lean.is_empty() {
            out.push(format!(
                "leanfran: {}: not extracted (run `cargo leanfran extract`)",
                m.rust
            ));
            continue;
        }
        if stale > 0 {
            let why = if !m.changed.is_empty() {
                format!(
                    "{} changed since `cargo leanfran extract`",
                    m.changed.join(", ")
                )
            } else if m.obligations.iter().any(|o| o.spec_changed) {
                "a spec changed since `cargo leanfran extract`".to_string()
            } else if m.proofs_changed {
                "lean/ changed since `cargo leanfran check`".to_string()
            } else {
                "run `cargo leanfran check`".to_string()
            };
            let n = if stale == 1 {
                "1 obligation is".to_string()
            } else {
                format!("{stale} obligations are")
            };
            out.push(format!("leanfran: {}: {n} stale ({why})", m.rust));
        }
        if unextracted > 0 {
            out.push(format!(
                "leanfran: {}: {unextracted} obligations are not extracted (run `cargo leanfran extract`)",
                m.rust
            ));
        }
    }
    for id in &states.removed {
        out.push(format!(
            "leanfran: {id}: removed since `cargo leanfran extract`"
        ));
    }
    out
}

/// `true` when a function, a function it calls or a spec changed since the extraction, the Lean
/// files of the crate changed since the check, an obligation was not checked since the
/// extraction, or a function was removed.
pub fn stale(states: &States) -> bool {
    !states.removed.is_empty()
        || states
            .models
            .iter()
            .any(|m| m.obligations.iter().any(|o| o.status == "stale"))
}

/// `true` when a function is not extracted, or an obligation is `failed` or `unextracted`.
pub fn unmet(states: &States) -> bool {
    states.models.iter().any(|m| {
        m.lean.is_empty()
            || m.obligations
                .iter()
                .any(|o| o.status == "failed" || o.status == "unextracted")
    })
}

/// The line of an obligation.
pub fn row(id: &str, label: &str, status: &str) -> String {
    format!("{id} [{label}]: {status}")
}

/// The lines of the obligations that are not `proved`.
pub fn not_proved(states: &States) -> Vec<String> {
    rows(states, |o| o.status != "proved")
}

fn rows(states: &States, select: impl Fn(&ObligationState) -> bool) -> Vec<String> {
    let mut models: Vec<&ModelState> = states.models.iter().collect();
    models.sort_by_key(|m| &m.rust);
    let mut out = Vec::new();
    for m in models {
        let mut obligations: Vec<&ObligationState> =
            m.obligations.iter().filter(|o| select(o)).collect();
        obligations.sort_by_key(|o| &o.label);
        out.extend(
            obligations
                .iter()
                .map(|o| row(&m.rust, &o.label, &o.status)),
        );
    }
    out
}

/// The lines of `cargo leanfran status`: one per obligation, one per function without
/// obligations that is not extracted, and one per removed function.
pub fn table(states: &States) -> Vec<String> {
    let mut out = rows(states, |_| true);
    let mut unextracted: Vec<&str> = states
        .models
        .iter()
        .filter(|m| m.lean.is_empty() && m.obligations.is_empty())
        .map(|m| m.rust.as_str())
        .collect();
    unextracted.sort_unstable();
    out.extend(unextracted.iter().map(|id| format!("{id}: unextracted")));
    let mut removed: Vec<&str> = states.removed.iter().map(String::as_str).collect();
    removed.sort_unstable();
    out.extend(removed.iter().map(|id| format!("{id}: removed")));
    out
}
