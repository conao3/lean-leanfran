//! The Lean files of the `lean!` blocks and the jobs that generate their Rust modules.

use leanfran_build::{module_path_string, Block};
use std::collections::{BTreeMap, HashMap};

/// The Lean module of `rust_instances`, which the workspace of the compiler has.
pub const INSTANCES_MODULE: &str = "LeanRustGen.Lib.Instances";

/// The blocks `blocks[i]` uses, directly or through other blocks.
fn used_closure<'a>(
    i: usize,
    blocks: &'a [Block],
    by_path: &HashMap<&[String], &'a Block>,
) -> Vec<&'a Block> {
    let mut out: Vec<&Block> = Vec::new();
    let mut stack: Vec<&[String]> = blocks[i].uses.iter().map(Vec::as_slice).collect();
    while let Some(p) = stack.pop() {
        let u = by_path[p];
        if out.iter().any(|o| o.path == u.path) {
            continue;
        }
        out.push(u);
        stack.extend(u.uses.iter().map(Vec::as_slice));
    }
    out
}

/// The keys of the job of `blocks[i]` for `leanfran --lang rust module generate` besides `module`
/// and `output_file`.
pub fn job(i: usize, blocks: &[Block], crate_ident: &str) -> serde_json::Value {
    let by_path = blocks.iter().map(|b| (b.path.as_slice(), b)).collect();
    let used: BTreeMap<String, String> = used_closure(i, blocks, &by_path)
        .into_iter()
        .map(|u| (u.name.clone(), module_path_string(&u.path)))
        .collect();
    let type_modules: Vec<serde_json::Value> = used
        .into_iter()
        .map(|(ns, path)| serde_json::json!({ "namespace": ns, "target": path }))
        .collect();
    serde_json::json!({
        "namespace": blocks[i].name,
        "type_modules": type_modules,
        "model_namespace": crate_ident,
    })
}

/// The Lean file of a block.
pub struct LeanFile {
    /// The lines before the source.
    pub prelude: String,
    /// The source without the common indentation.
    pub text: String,
    /// The line after the source.
    pub postlude: String,
    /// The indentation removed from the source.
    pub indent: usize,
}

/// The Lean file of a block that uses the blocks `used`.
pub fn lean_file(b: &Block, used: &[&Block], crate_ident: &str) -> LeanFile {
    let mut prelude = String::new();
    for imp in &b.imports {
        prelude.push_str(&format!("import {imp}\n"));
    }
    if b.source.contains("rust_instances") {
        prelude.push_str(&format!("import {INSTANCES_MODULE}\n"));
    }
    for u in used {
        prelude.push_str(&format!("import {}\n", u.lean_module(crate_ident)));
    }
    if !used.is_empty() {
        let names: Vec<&str> = used.iter().map(|u| u.name.as_str()).collect();
        prelude.push_str(&format!("open {}\n", names.join(" ")));
    }
    prelude.push_str(&format!("namespace {}\n", b.name));
    let indent = b
        .source
        .lines()
        .filter(|l| !l.trim().is_empty())
        .map(|l| l.len() - l.trim_start().len())
        .min()
        .unwrap_or(0);
    let mut text = String::new();
    for line in b.source.lines() {
        if line.trim().is_empty() {
            text.push('\n');
        } else {
            text.push_str(&line[indent.min(line.len())..]);
            text.push('\n');
        }
    }
    LeanFile {
        prelude,
        text,
        postlude: format!("end {}\n", b.name),
        indent,
    }
}

/// `true` when the Lean module `module` is of the model of a crate, which `translate` returns, or a
/// proof, which imports the model.
pub fn of_model(module: &str) -> bool {
    let generated = module
        .strip_prefix("LeanRustGen.")
        .is_some_and(|m| !m.starts_with("Embed.") && !m.starts_with("Lib."));
    generated || module.starts_with("Proofs.")
}

#[cfg(test)]
mod tests {
    use super::*;
    use leanfran_build::cache_keys;
    use leanfran_build::syntax::file_hash;

    fn block(name: &str, source: &str, uses: Vec<Vec<String>>) -> Block {
        Block {
            file: "src/lib.rs".into(),
            file_hash: file_hash("src/lib.rs"),
            name: name.into(),
            path: vec![name.into()],
            imports: vec![],
            uses,
            source: source.into(),
            line: 3,
            column: 1,
        }
    }

    fn text(b: &Block, used: &[&Block]) -> String {
        let f = lean_file(b, used, "my_crate");
        format!("{}{}{}", f.prelude, f.text, f.postlude)
    }

    #[test]
    fn the_file_has_the_source_without_its_indentation() {
        let a = block("shapes", "", vec![]);
        let mut b = block(
            "arith",
            "\n    def double (n : Nat) : Nat :=\n      n + n\n    ",
            vec![],
        );
        b.imports = vec!["Std.Data.HashMap".into()];
        assert_eq!(
            text(&b, &[&a]),
            format!(
                "import Std.Data.HashMap\nimport LeanRustGen.Embed.my_crate.h{}.shapes\nopen shapes\nnamespace arith\n\ndef double (n : Nat) : Nat :=\n  n + n\n\nend arith\n",
                file_hash("src/lib.rs")
            )
        );
        assert_eq!(lean_file(&b, &[&a], "my_crate").indent, 4);
    }

    #[test]
    fn blocks_with_rust_instances_import_the_command() {
        let source = "def f {α} (x : α) := x\nrust_instances f [Nat]";
        let b = block("g", source, vec![]);
        assert!(text(&b, &[]).starts_with(&format!("import {INSTANCES_MODULE}\n")));
        let plain = block("g", "def f {α} (x : α) := x", vec![]);
        assert!(!text(&plain, &[]).contains("import"));
        assert_ne!(
            cache_keys("c", &[b], "").unwrap(),
            cache_keys("c", &[plain], "").unwrap()
        );
    }

    #[test]
    fn modules_of_models() {
        for module in [
            "LeanRustGen.Model.a.Types",
            "LeanRustGen.Extern.a.b",
            "Proofs.Bits",
        ] {
            assert!(of_model(module), "{module}");
        }
        for module in [
            "Aeneas",
            "LeanRustGen.Embed.a.h0.b",
            "LeanRustGen.Lib.Instances",
        ] {
            assert!(!of_model(module), "{module}");
        }
    }
}
