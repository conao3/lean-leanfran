---
name: leanfran-verify
description: Formally verify host-language functions (Rust, Python, TypeScript, Clojure, PHP, Go, C, or Java) against Lean 4 specifications using leanfran, shrink counterexamples before proving, replace proved specs with native host functions via csimp, and audit theorem strength with lean-leanassay. Use when adding or checking formal proofs, model tests, or specification contracts in a project using leanfran.
---

# Verifying Host Functions with leanfran

Use this workflow when writing, editing, or auditing verified host-language functions backed by Lean 4 specifications.

## Prerequisites

- Check the local toolchain first: `leanfran --version` and `lean --version` (expecting Lean 4.35.0; Python and TypeScript packages also provide `uv run leanfran doctor` / `pnpm exec leanfran doctor`).
- Never use `sorry`, `admit`, or custom axioms to bypass proof obligations.
- Never claim proofs guarantee zero bugs outside the proof scope: translators, runtimes, and host compilers remain in the trusted computing base (TCB).

## Five-Step Verification Loop

### 1. Define the specification and boundary types in an embedded Lean block

Place the Lean specification and invariants next to the host code. Put boundary constraints as proof fields on structures or inductive constructors (for example `(h : p ≤ 100)`) so generated Pydantic, Standard Schema / Zod, or Malli validators enforce them at runtime.

See [references/host-model-syntax.md](references/host-model-syntax.md) for the exact block and model syntax in all 8 languages.

### 2. Bind the host function and run `sync`

Bind the host implementation to the specification using `requires`, `ensures`, or `refines` (`#[leanfran::model]`, `@model`, `model(...)`, `leanfran.typed/verify`, `#[Model]`, `//leanfran:model`, or `LF_MODEL`).

Run:

```sh
leanfran --lang <language> sync
```

(Or `leanfran sync` when `leanfran.toml` declares `[embed.<language>]`.)

Fix any `<file>:<line>:<column>: error:` diagnostics directly at the reported host source line.

### 3. Eliminate bugs fast with deterministic random model tests

Before spending time writing Lean proofs, run the language's model tests with deterministic seeding and input shrinking:

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 <host test command>
```

- A failing test prints `<id> [refines]: mismatch (seed <seed>, run <n>)` or `<id> [<label>]: <spec> does not hold` with the shrunk minimal `input:`.
- Fix the host implementation or specification until random model tests pass cleanly.

### 4. Write the proof, enforce `--require proved`, and verify lock freshness

Write proofs under `lean/Proofs/` and run:

```sh
leanfran --lang <language> check --require proved
leanfran --lang <language> status --output json
```

Confirm:

- Exit code is `0`.
- Every obligation in the JSON status is `"proved"` (no `stale`, `missing`, `unextracted`, `failed`, or `sorry`).
- For eligible `refines` proofs, `check` records `csimp` replacement so generated code calls the proved host implementation directly at native speed.
- Commit generated files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (except C generated output directories, which contain absolute link paths).

### 5. Audit theorem strength with `lean-leanassay` (prevent weak specs)

A passing proof proves nothing if the specification is vacuous or trivially satisfied by broken implementations. Add `conao3/lean-leanassay` to `leanfran.toml` (or a standalone audit Lake file) and run `#assay` on key definitions:

```toml
[[require]]
name = "assay"
git = "https://github.com/conao3/lean-leanassay"
rev = "master"
```

```lean
import Assay
import Proofs.MySpec

#assay MySpec.total
```

Inspect any `HOLE` verdicts reported by `#assay`: a `HOLE` means a mutated implementation still satisfies every theorem while changing outputs on valid inputs. Strengthen the theorem statements before declaring verification complete.

## Exit Codes

| Code | Meaning |
| --- | --- |
| `0` | All blocks synced, obligations proved, and status up to date. |
| `1` | `stale`, `missing`, `removed`, `failed`, or `unextracted` obligation, or unproved under `--require proved`. |
| `252` | Invalid CLI arguments. |
| `254` | Project or Lean error (error printed at host `<file>:<line>:<column>`). |
| `255` | Environment or release version mismatch between `leanfran` and host package. |

## Java 21

Use `[embed.java]` and a literal `@LeanBlock("""…""")` on a class. Set `LEANFRAN_JAVA_CLASSPATH` to the absolute runtime JAR path. Generated records, enums and sealed interfaces expose `toJson()` and static `fromJson(String)`. Catch `ValidationException` and inspect `path()` for boundary or proof failures. Use immutable `LeanBytes` for Lean `ByteArray`.

Apply `@Model(refines = "rules.next", requires = "rules.positive", ensures = {@Ensure(name = "changed", value = "rules.changed")})` to a pure static method. Keep IO outside replacement specs. Run `leanfran --lang java check`, then run seeded tests from the project root.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester
```
