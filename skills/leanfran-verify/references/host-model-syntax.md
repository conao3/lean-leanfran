# Host Model and Verification Syntax Reference

Quick reference for all 16 languages supported by `leanfran`.

| Language | Embedded Lean block | Host function verification | Boundary schema | Random model test command |
| --- | --- | --- | --- | --- |
| Rust | `leanfran::lean! { pub mod m; r#"..."# }` | `#[leanfran::model(refines = ...)]` (Charon + Aeneas) | Native Rust structs / enums + validation | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 cargo test` |
| Python | `lean("name", r"""...""")` | `@model(refines=..., requires=..., ensures={...})` | Pydantic v2 models + proof-field validators | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 uv run pytest` |
| TypeScript | `lean("name", String.raw`...`, { models })` | `model(fn, { refines, requires, ensures })` | Standard Schema / Zod / JSON Schema + stateful oracle | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 pnpm test` |
| Clojure | `(deflean name ...)` | `(leanfran.typed/verify fn ...)` + inline postconditions | Malli schemas | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 clojure -X leanfran.tools/check` |
| PHP | `#[Lean(<<<'LEAN' ... LEAN)]` | `#[Model(refines: ..., requires: ..., ensures: [...])]` | Generated PHP classes + Valinor + JSON Schema | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 vendor/bin/phpunit` |
| Go | `var _ = leanfran.Lean(\`...\`)` | `//leanfran:model refines=...` | Generated Go structs / sealed interfaces | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 go test ./...` |
| Ruby | `Leanfran.lean('rules', <<~'LEAN')` | `extend ::Leanfran::Verify`, `model :step, refines: 'rules.step', params: { x: :int }, returns: :int` | Immutable values, JSON Schema, `Leanfran::ValidationError#path` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 ruby -r ./main.rb -e 'abort unless Counter.check_model(:step)'` |
| Swift | `Leanfran.lean("facts", "def step (x : Int) := x")` | `// leanfran:model refines=facts.step` above a public static function | `Sendable` values, JSON Schema, `ValidationError.path` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 swift run Example` with `LeanfranModelTests.run()` |
| C# | `Lean.Block("facts", """...""")` | `[LeanModel(Refines = "facts.clamp", Requires = ...)]`, `[LeanEnsure("label", "facts.post")]` on a `public static` method | Sealed records, `JsonSchema()`, `ToJson`, `FromJson` and `ValidationException.Path` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dotnet run` with `LeanfranModelTests.Run()` |
| Elixir | `use Leanfran`, `lean :facts, ~S"""..."""` | `use Leanfran.Verify`, `model :clamp, params: [x: :int], returns: :int, refines: "facts.clamp", requires: ..., ensures: [label: "facts.post"]` | Structs with `new/1`, `validate/1`, `to_json/1`, `from_json/1`, `json_schema/0` and `Leanfran.ValidationError` with a `path` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 mix test` with `Leanfran.Testing.check_models(MyApp.Pricing)` |
| Kotlin | `@LeanBlock("facts", """...""")` on a `private class Blocks` | `@Model(refines = "clamp", requires = ...)`, `@Ensure("label", "post")` on a top-level function | Classes with checked constructors, `jsonSchema()`, `toJson`, `fromJson` and `ValidationException.path()` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1` with a program or test that calls `LeanfranModelTests.run()` |
| Dart | `const facts = LeanBlock('facts', r'''...''');` | `@LeanModel(refines: 'facts.clamp', requires: ...)`, `@LeanEnsure('label', 'facts.post')` on a top-level function | `final class` / `sealed class`, `jsonSchema()`, `toJson()`, `fromJson(text)` and `ValidationException.path` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dart run bin/main.dart` with `LeanfranModelTests.run()` |
| Zig | `pub const facts = leanfran.lean(@import("_lean/facts.zig"), \\...)` | `// leanfran:model refines=facts.clamp requires=... ensures=label:facts.post` above a file-level `pub fn` | Structs, enums and tagged unions with `leanfran.validate`, `toJson`, `fromJson`, `jsonSchema` and `Diagnostics.path()` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 zig build run` with `leanfran_model_tests.run(io, gpa)` |
| Java | `@LeanBlock("""…""")` | `@Model(refines = ..., requires = ..., ensures = {@Ensure(...)})` | Records / enums / sealed interfaces with JSON Schema (`jsonSchema`), `toJson`, `fromJson` and `ValidationException.path()` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester` |
| C | `/* leanfran:lean name ... */` | `LF_MODEL(...)` | C11 structs + generated headers + ASan model test | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 make test` |
| C++ | `LEANFRAN_BLOCK(facts, R"lean(...)lean");` | `LEANFRAN_MODEL("refines=...", "requires=...", "ensures=...")` on a named-namespace free function | C++20 structs/classes with `to_json()`, `from_json()`, `json_schema()`, and `leanfran::ValidationError::path()` | `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 make -f leanfran-cpp/leanfran.mk CPPFLAGS="$(pkg-config --cflags leanfran-cpp)" LDLIBS="$(pkg-config --libs leanfran-cpp)" leanfran-model-test` |

## Shared `leanfran.toml` Layout

```toml
[check]
require = "proved"

[lake]
packages-dir = ".lake-packages"

[[require]]
name = "leanassay"
git = "https://github.com/conao3/lean-leanassay"
rev = "da091b2d76c449ecb2894de1e7f9650c5a2edb0f"

[embed.typescript]
tag-key = "ctor"

[embed.ruby]
paths = ["lib"]

[embed.swift]
paths = ["Sources"]

[embed.csharp]
paths = ["."]

[embed.elixir]
paths = ["lib"]

[embed.kotlin]
paths = ["src/main/kotlin"]

[embed.dart]
paths = ["lib"]

[embed.zig]
paths = ["src"]

[embed.python]
paths = ["src/myapp"]

[embed.cpp]
sources = ["src/**/*.cpp", "src/**/*.hpp"]
```

## Shared CLI Commands

- `leanfran --lang <lang> sync`: build blocks with Lake, generate host files, update `leanfran.manifest.json`.
- `leanfran --lang <lang> check --require proved`: run `sync`, translate bound host functions, check proofs, emit `csimp` replacements, update `leanfran.lock`.
- `leanfran --lang <lang> status --output json`: verify sources against manifest, generated files, and lock without Lean or Lake (ideal for CI).
- `leanfran sync | check | status`: run across every `[embed.<lang>]` table in `leanfran.toml`.
- `leanfran generate`: compile standalone Lake packages declared in `[[generate]]` tables to one or more languages.
