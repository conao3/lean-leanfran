---
name: leanfran-embed
description: Write pure functions, validated boundary types, and correctness proofs in Lean 4 and compile them to native Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, or C++ code using leanfran. Use when creating embedded Lean blocks, shared multi-language Lean cores with leanfran.toml, or runtime boundary schemas (Pydantic, Standard Schema / Zod, Malli, Valinor, and JSON Schema) backed by Lean proof fields.
---

# Embedding Proved Lean 4 Modules with leanfran

Use this skill when authoring Lean 4 functions and types that compile into host-language source code across Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, and C++.

## Core Pattern

1. Put pure business rules, parsers, state transitions, and invariants in Lean 4.
2. Encode domain invariants as proof fields on structures or inductive constructors (for example `structure Range where lo : Nat; hi : Nat; ok : lo ≤ hi`) so generated validators (Pydantic, Standard Schema / Zod, Malli, Valinor, and JSON Schema with checked constructors) enforce them at runtime.
3. Prove theorems next to the definitions (`omega`, `decide`, induction, or Mathlib via `[[require]]`).
4. Run `leanfran --lang <language> sync` (or `leanfran generate` for standalone Lake packages) to check proofs and generate native source files.
5. Call the generated module directly from the host application. Lean is not needed at runtime.

See [references/language-quickstarts.md](references/language-quickstarts.md) for language-specific setup notes, classpath / CLI configuration, and minimal runnable blocks.

## Project Setup Checklist

- Place `leanfran.toml` at the project root when using multiple languages, shared Lake dependencies (`[[require]]`), Mathlib cache (`[lake] packages-dir`), or custom `[embed.<language>]` options.
- Commit generated host files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (except C generated output directories, which store absolute link paths).
- Keep `.leanfran/<language>/workspace/` out of git.
- In CI, run `leanfran status` (no Lean or Lake required) to confirm committed generated code and proof locks match the source files, and `leanfran check --require proved` when verifying theorems and host obligations.

## Multi-Language Shared Core (`leanfran generate`)

When sharing one Lean specification across multiple services (for example Rust backend + TypeScript frontend + Python worker), define a standard Lake package and declare `[[generate]]` targets in `leanfran.toml`:

```toml
[[generate]]
lang = "rust"
lake-dir = "lean"
output-dir = "backend/src/generated"
path = "crate::generated"
modules = ["MyCore"]

[[generate]]
lang = "typescript"
lake-dir = "lean"
output-dir = "frontend/src/generated"
modules = ["MyCore"]

[[generate]]
lang = "python"
lake-dir = "lean"
output-dir = "worker/generated"
path = "worker.generated"
modules = ["MyCore"]

[[generate]]
lang = "ruby"
lake-dir = "lean"
output-dir = "lib/generated"
path = "App::Generated"
modules = ["MyCore"]

[[generate]]
lang = "swift"
lake-dir = "lean"
output-dir = "Sources/App/Generated"
path = "App"
modules = ["MyCore"]

[[generate]]
lang = "csharp"
lake-dir = "lean"
output-dir = "service/Generated"
path = "App.Generated"
modules = ["MyCore"]

[[generate]]
lang = "elixir"
lake-dir = "lean"
output-dir = "lib/generated"
path = "MyApp.Generated"
modules = ["MyCore"]

[[generate]]
lang = "kotlin"
lake-dir = "lean"
output-dir = "app/generated"
path = "app.generated"
modules = ["MyCore"]

[[generate]]
lang = "dart"
lake-dir = "lean"
output-dir = "lib/src/generated"
modules = ["MyCore"]

[[generate]]
lang = "zig"
lake-dir = "lean"
output-dir = "src/generated"
modules = ["MyCore"]

[[generate]]
lang = "cpp"
lake-dir = "lean"
output-dir = "cpp/generated"
path = "app::generated"
modules = ["MyCore"]
```

Run `leanfran generate` from the project root to build once and emit native modules for every target language. Run `leanfran config check` to validate `leanfran.toml` without running Lake.

## Troubleshooting

- Exit `255` with version mismatch: align the `leanfran` compiler binary release with the host package version (`leanfran --version`, or `uv run leanfran doctor` / `pnpm exec leanfran doctor` for Python and TypeScript wrappers).
- Exit `254` with `<file>:<line>:<column>: error:`: fix the Lean error at the reported line in the host source file.
- Unproved theorems (`sorry`) in a block are reported as warnings during `sync` and rejected by `leanfran check --require proved` (exit `1`).
