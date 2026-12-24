---
name: leanfran-verify
description: Formally verify host-language functions (Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, or C++) against Lean 4 specifications using leanfran, shrink counterexamples before proving, replace proved specs with native host functions via csimp, enforce proof hygiene with leankeel, and audit theorem strength with lean-leanassay. Use when adding or checking formal proofs, model tests, or specification contracts in a project using leanfran.
---

# Verifying Host Functions with leanfran

Use this workflow when writing, editing, or auditing verified host-language functions backed by Lean 4 specifications across Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++.

## Prerequisites

- Check the local toolchain first: `leanfran --version` and `lean --version` (expecting Lean 4.35.0; Python and TypeScript packages also provide `uv run leanfran doctor` / `pnpm exec leanfran doctor`).
- Never use `sorry`, `admit`, or custom axioms to bypass proof obligations.
- Never claim proofs guarantee zero bugs outside the proof scope: translators, runtimes, and host compilers remain in the trusted computing base (TCB).

## Five-Step Verification Loop

### 1. Define the specification and boundary types in an embedded Lean block

Place the Lean specification and invariants next to the host code. Put boundary constraints as proof fields on structures or inductive constructors (for example `(h : p ≤ 100)`) so generated Pydantic, Standard Schema / Zod, Malli, Valinor, or JSON Schema and checked-constructor validators enforce them at runtime.

See [references/host-model-syntax.md](references/host-model-syntax.md) for the exact block and model syntax in all 16 languages, and [references/language-walkthroughs.md](references/language-walkthroughs.md) for complete end-to-end verification walkthroughs (Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++).

### 2. Bind the host function and run `sync`

Bind the host implementation to the specification using `requires`, `ensures`, or `refines` (`#[leanfran::model]` in Rust, `@model` in Python, `model(...)` in TypeScript, `leanfran.typed/verify` in Clojure, `#[Model]` in PHP, `//leanfran:model` in Go, `LF_MODEL` in C, `LEANFRAN_MODEL` in C++, `@Model` in Java and Kotlin, `model :fn` in Ruby and Elixir, `// leanfran:model` in Swift and Zig, `[LeanModel]` in C#, or `@LeanModel` in Dart).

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

### 4. Write the proof, enforce `--require proved`, and check proof hygiene with `leankeel`

Write proofs under `lean/Proofs/` and run:

```sh
leanfran --lang <language> check --require proved
leanfran --lang <language> status --output json
leankeel --output text source check-source --config leankeel.toml --paths lean
```

Configure `leankeel.toml` to deny all six proof-hygiene rules in CI:

```toml
# leankeel.toml
[rules]
hasSorry = "deny"
"leankeel.customAxiom" = "deny"
"leankeel.nonStandardAxiom" = "deny"
"leankeel.unsafeDecl" = "deny"
"leankeel.externDecl" = "deny"
"leankeel.implementedBy" = "deny"
```

Confirm:

- Exit code is `0` for both `leanfran` and `leankeel`.
- Every obligation in the JSON status is `"proved"` (no `stale`, `missing`, `unextracted`, `failed`, or `sorry`).
- No declaration in the elaborated Lean environment introduces `sorry`, custom axioms, dependencies on non-standard axioms, `unsafe`, `@[extern]`, or `@[implemented_by]`.
- For eligible `refines` proofs, `check` records `csimp` replacement so generated code calls the proved host implementation directly at native speed.
- Commit generated files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (except C generated output directories, which contain absolute link paths).

### 5. Audit theorem strength with `lean-leanassay` (prevent weak specs)

A passing proof proves nothing if the specification is vacuous or trivially satisfied by broken implementations. Add a pinned `conao3/lean-leanassay` commit to `audit/lakefile.toml` and run `#assay` on key definitions (`lake -d audit build --wfail`):

```toml
# lakefile.toml
[[require]]
name = "leanassay"
git = "https://github.com/conao3/lean-leanassay"
rev = "da091b2d76c449ecb2894de1e7f9650c5a2edb0f"
```

```lean
import Leanassay
import Proofs.MySpec

#assay MySpec.total
```

Define custom `Arbitrary` instances directly when inputs need constrained vocabularies or bounded recursion (including container overrides such as `Arbitrary (List T)`), and use `SampleableExt` only when a custom proxy type is needed. Inspect any `HOLE` verdicts reported by `#assay`: a `HOLE` means a mutated implementation still satisfies every theorem while changing outputs on valid inputs. Strengthen the theorem statements before declaring verification complete.

## Exit Codes

| Code | Meaning |
| --- | --- |
| `0` | All blocks synced, obligations proved, and status up to date. |
| `1` | `stale`, `missing`, `removed`, `failed`, or `unextracted` obligation, or unproved under `--require proved`. |
| `252` | Invalid CLI arguments. |
| `254` | Project or Lean error (error printed at host `<file>:<line>:<column>`). |
| `255` | Environment or release version mismatch between `leanfran` and host package. |
