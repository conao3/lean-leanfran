---
name: leanfran-verify
description: Formally verify host-language functions (Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, or C++) against Lean 4 specifications using leanfran, shrink counterexamples before proving, replace proved specs with native host functions via csimp, enforce proof hygiene with leankeel, and audit theorem strength with lean-leanassay. Use when adding or checking formal proofs, model tests, or specification contracts in a project using leanfran.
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

See [references/host-model-syntax.md](references/host-model-syntax.md) for the exact block and model syntax in all 16 languages.

### 2. Bind the host function and run `sync`

Bind the host implementation to the specification using `requires`, `ensures`, or `refines` (`#[leanfran::model]`, `@model`, `model(...)`, `leanfran.typed/verify`, `#[Model]`, `@Model`, `//leanfran:model`, `[LeanModel]`, `model :fn`, `@LeanModel`, `LF_MODEL`, or `LEANFRAN_MODEL`).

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

## Java 21

Use `[embed.java]` and a literal `@LeanBlock("""…""")` on a class. Set `LEANFRAN_JAVA_CLASSPATH` to the absolute runtime JAR path. Generated records, enums and sealed interfaces expose `toJson()` and static `fromJson(String)`. Catch `ValidationException` and inspect `path()` for boundary or proof failures. Use immutable `LeanBytes` for Lean `ByteArray`.

Apply `@Model(refines = "rules.next", requires = "rules.positive", ensures = {@Ensure(name = "changed", value = "rules.changed")})` to a pure static method. Keep IO outside replacement specs. Run `leanfran --lang java check`, then run seeded tests from the project root.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester
```

## Ruby 3.4+

Add `[embed.ruby]` to the project file and install the matching gem. In `main.rb`, bind a public singleton method to a Lean name with literal types in argument order.

```ruby
require 'leanfran'

module Counter
  extend ::Leanfran::Verify

  RULES = ::Leanfran.lean('rules', <<~'LEAN')
    namespace rules
    def step (x : Int) : Int := x + 1
    end rules
  LEAN

  def self.step(x)
    x + 1
  end

  model :step, refines: 'rules.step', params: { x: :int }, returns: :int
end
```

Run `leanfran --lang ruby sync`, then test the original Lean body.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 ruby -r ./main.rb -e 'abort unless Counter.check_model(:step)'
```

Run `leanfran --lang ruby check` to see the missing obligation. Save this proof in `lean/Proofs/Counter.lean`.

```lean
import LeanRubyModels

theorem LeanRubyModel.Counter.step.proof.refines :
    LeanRubyModel.Counter.step.obligation.refines := by
  intro x
  rfl
```

Run `leanfran --lang ruby check --require proved`. Only unconditional refinements with compatible pure signatures qualify for replacement. Load the owner before calling generated code.

## Swift 6.0+

Use the [SwiftPM setup](https://github.com/conao3/lean-leanfran/blob/master/docs/swift-guide.md#install) with the matching compiler version. Use only trusted projects.

Use `[embed.swift]` with `paths = ["Sources"]` and link both `Leanfran` and `LeanfranTesting` in the `Example` executable target. Save this as `Sources/Example/main.swift`.

```swift
import Leanfran

Leanfran.lean("facts", #"""
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def twice (x : Int) := 2 * clamp x 0 100
  """#)

public enum Pricing {
  // leanfran:model refines=facts.clamp
  public static func clamp(_ x: Int, _ lo: Int, _ hi: Int) -> Int {
    if x < lo { return lo }
    if x > hi { return hi }
    return x
  }
}

let value = try Facts.twice(5)
precondition(value == 10)
precondition(LeanfranModelTests.run())
print("verified clamp passed")
```

Run `leanfran --lang swift sync`, then `swift run Example` to test against the original Lean body. Run `leanfran --lang swift check` to inspect the obligation. Save `lean/Proofs/Pricing.lean`.

```lean
import LeanSwiftModels

namespace LeanSwiftModel.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanSwiftModel.Pricing
```

Run `leanfran --lang swift check --require proved` and rebuild. Only proved unconditional refinements with compatible pure signatures and at least one argument qualify for replacement. Rerun `sync` after edits to drop stale replacements. Reproduce random tests with `LEANFRAN_RUNS=500 LEANFRAN_SEED=1 swift run Example`.

## C# (.NET 10 SDK+)

Add the [NuGet package](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#install) `Leanfran` of the compiler version and run `dotnet restore`. Use `[embed.csharp]` with `paths = ["."]`. Mark a `public static` method in `Pricing.cs`.

```csharp
using Leanfran;

namespace Shop;

public static class Pricing
{
    [LeanModel(Refines = "facts.clamp")]
    public static int Clamp(int x, int lo, int hi)
    {
        if (x < lo) return lo;
        return x > hi ? hi : x;
    }
}
```

Save the specs and a caller as `Program.cs`.

```csharp
using System;
using Leanfran;

Lean.Block("facts", """
    @[noinline] def clamp (x lo hi : Int32) : Int32 :=
      if x < lo then lo else if x > hi then hi else x
    def percent (x : Int32) : Int32 := clamp x 0 100
    """);

if (Facts.Percent(250) != 100) throw new InvalidOperationException("unexpected clamp");
if (!LeanfranModelTests.Run()) throw new InvalidOperationException("a model test failed");
Console.WriteLine("verified clamp passed");
```

Run `leanfran --lang csharp sync`, then test against the original Lean body.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dotnet run
```

Run `leanfran --lang csharp check` to see the missing obligation. Save `lean/Proofs/Pricing.lean`.

```lean
import LeanCSharpModels

namespace LeanCSharpModel.Shop.Pricing

theorem Clamp.proof.refines : Clamp.obligation.refines := by
  intro x lo hi
  simp only [Clamp, clamp, decide_eq_true_eq]
  split
  next => rfl
  next => split <;> rfl

end LeanCSharpModel.Shop.Pricing
```

Run `leanfran --lang csharp check --require proved` and rebuild. `Requires = "facts.allowed"` adds a precondition and `[LeanEnsure("bounded", "facts.bounded")]` a postcondition. Use `[LeanNatural]` or `[LeanInteger]` on an integer parameter for a spec of `Nat` or `Int`. Only a proved `Refines` without `Requires`, on a method with a parameter and no overload, replaces its spec. Rerun `sync` after each edit of a method, because a build does not notice a stale replacement.

## Elixir 1.18+ (OTP 27+)

Add the [Hex package](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-guide.md#install) `leanfran` of the compiler version, run `mix deps.compile leanfran` and use `[embed.elixir]` with `paths = ["lib"]`. Save this as `lib/my_app/pricing.ex`. The arguments of `model` are literals, and `params` lists the types in argument order.

```elixir
defmodule MyApp.Pricing do
  use Leanfran
  use Leanfran.Verify

  lean :facts, ~S"""
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def percent (x : Int) : Int := clamp x 0 100
  """

  model :clamp,
    params: [x: :int, lo: :int, hi: :int],
    returns: :int,
    refines: "clamp"

  def clamp(x, lo, hi) do
    cond do
      x < lo -> lo
      x > hi -> hi
      true -> x
    end
  end

  def percent(x), do: Facts.percent(x)
end
```

Save this test as `test/pricing_test.exs`.

```elixir
defmodule MyApp.PricingTest do
  use ExUnit.Case, async: true

  test "the functions agree with their Lean definitions" do
    assert Leanfran.Testing.check_models(MyApp.Pricing)
  end
end
```

Run `leanfran --lang elixir sync`, then test against the original Lean body.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 mix test
```

Run `leanfran --lang elixir check` to see the missing obligation. Save `lean/Proofs/Pricing.lean`.

```lean
import LeanElixirModels

namespace LeanElixirModel.MyApp.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]

end LeanElixirModel.MyApp.Pricing
```

Run `leanfran --lang elixir check --require proved` and compile again. `requires: "allowed"` adds a precondition and `ensures: [bounded: "isBounded"]` a postcondition. Only a proved `refines` without `requires`, on a pure function with a parameter and the types of the spec, replaces its spec. Declare `returns: :nat` for a spec that returns `Nat`. A module with a `model` cannot contain other macros or imports, so put a GenServer in another module. Rerun `sync` after each edit of a function, because a build does not notice a stale replacement.

## Kotlin 2.5 (JDK 21+)

Add the [Maven Central package](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#install) `io.github.conao3:leanfran-kotlin` of the compiler version, set `LEANFRAN_KOTLIN_CLASSPATH` to the `leanfran-kotlin` and `leanfran-java` JARs unless they are in `~/.m2/repository`, and use `[embed.kotlin]` with `paths = ["src/main/kotlin"]`. `check` also needs a Kotlin 2.4 or 2.5 compiler, such as `kotlinc` on `PATH`. Save this as `src/main/kotlin/shop/Clamp.kt`. The annotations name Lean definitions without the name of the block.

```kotlin
package shop

import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.Model

@LeanBlock(
    "facts",
    """
    @[noinline] def clamp (x lo hi : Int32) : Int32 :=
      if x < lo then lo else if x > hi then hi else x

    def percent (x : Int32) : Int32 := clamp x 0 100
    """,
)
private class Specs

@Model(refines = "clamp")
fun clamp(x: Int, lo: Int, hi: Int): Int {
    if (x < lo) return lo
    return if (x > hi) hi else x
}
```

Save this as `src/main/kotlin/shop/Main.kt`, or call `LeanfranModelTests.run()` in a unit test of the same module.

```kotlin
package shop

fun main() {
    check(Facts.percent(250) == 100)
    check(LeanfranModelTests.run()) { "a model test failed" }
}
```

Run `leanfran --lang kotlin sync`, then test against the original Lean body.

```sh
kotlinc -jvm-target 21 -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 kotlinr -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH" shop.MainKt
```

Run `leanfran --lang kotlin check` to see the missing obligation. Save `lean/Proofs/Clamp.lean`.

```lean
import LeanKotlinModels

namespace LeanKotlinModel.shop

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, decide_eq_true_eq]

end LeanKotlinModel.shop
```

Run `leanfran --lang kotlin check --require proved` and rebuild. `requires = "ordered"` adds a precondition and `@Ensure("inside", "inside")` a postcondition. Use `@Nat Int`, `@Nat Long` or `@Nat BigInteger` as the type of a parameter for a spec of `Nat`, and return `BigInteger`. Only a proved `refines` without `requires`, on a `public` or `internal` function with a parameter and no overload, replaces its spec. Rerun `sync` after each edit of a function, because a build does not notice a stale replacement.

## Dart 3.14.3+ (64-bit native VM)

Add the [pub.dev package](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-guide.md#install) `leanfran` at the compiler release version and use `[embed.dart]` with `paths = ["lib"]`. Save this as `lib/pricing.dart`. A file with a marked function is closed and may import only `package:leanfran/leanfran.dart`, `package:leanfran/testing.dart`, and generated code.

```dart
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
@[noinline] def clamp (x lo hi : Int64) : Int64 :=
  if x < lo then lo else if x > hi then hi else x

def percent (x : Int64) : Int64 := clamp x 0 100
''');

@LeanModel(refines: 'facts.clamp')
int clamp(int x, int lo, int hi) {
  if (x < lo) return lo;
  return x > hi ? hi : x;
}
```

Import `_lean/leanfran_model_tests.dart` in a test or entry point and call `LeanfranModelTests.run()`.

```dart
import 'package:my_app/_lean/facts.dart';
import 'package:my_app/_lean/leanfran_model_tests.dart';

void main() {
  if (Facts.percent(250) != 100) throw StateError('unexpected clamp');
  if (!LeanfranModelTests.run()) throw StateError('a model test failed');
}
```

Run `leanfran --lang dart sync`, then test against the original Lean body.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dart run bin/main.dart
```

Run `leanfran --lang dart check` to see the missing obligation. Save `lean/Proofs/Pricing.lean`.

```lean
import LeanDartModels

namespace LeanDartModel.lib.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp, decide_eq_true_eq, LeanDartLib.Dart.lt, LeanDartLib.Dart.gt]

end LeanDartModel.lib.pricing
```

Run `leanfran --lang dart check --require proved`. `requires: 'facts.ordered'` adds a precondition and `@LeanEnsure('inside', 'facts.inside')` a postcondition. Use `@leanNat` before an `int` or `BigInt` parameter or a `BigInt`-returning function for a spec of `Nat`. Only a proved `refines` without `requires`, on a pure top-level function with at least one parameter and the types of the spec, replaces its spec. Rerun `sync` after each edit of a function, because neither `dart run` nor `dart compile exe` detects a stale replacement.

## Zig 0.17.1

Add the [package](https://github.com/conao3/lean-leanfran/blob/master/docs/zig-guide.md#install) `leanfran` of the compiler version, call its `setup` in `build.zig`, and use `[embed.zig]` with `paths = ["src"]`. Save this as `src/main.zig`. The directive has two slashes and is directly above a file-level `pub fn`, and the block is in the same directory.

```zig
const std = @import("std");
const leanfran = @import("leanfran");
const leanfran_model_tests = @import("_lean/leanfran_model_tests.zig");

pub const facts = leanfran.lean(@import("_lean/facts.zig"),
    \\@[noinline] def clamp (x lo hi : Int64) : Int64 :=
    \\  if x < lo then lo else if x > hi then hi else x
    \\def twice (x : Int64) : Int64 := 2 * clamp x 0 100
);

// leanfran:model refines=facts.clamp
pub fn clamp(x: i64, lo: i64, hi: i64) i64 {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

pub fn main(init: std.process.Init) !void {
    if (try facts.twice(.{ .gpa = init.gpa }, 5) != 10) return error.UnexpectedValue;
    if (!leanfran_model_tests.run(init.io, init.gpa)) return error.ModelTestsFailed;

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.writeAll("verified clamp passed\n");
}
```

Run `leanfran --lang zig sync`, then test against the original Lean body. Build in Debug or ReleaseSafe.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 zig build run
```

Run `leanfran --lang zig check` to see the missing obligation. Save `lean/Proofs/Clamp.lean`.

```lean
import LeanZigModels

namespace LeanZigModel.src.main

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  grind

end LeanZigModel.src.main
```

Run `leanfran --lang zig check --require proved` and rebuild. `requires=facts.ordered` adds a precondition and `ensures=inside:facts.inside` a postcondition, on the same line. Models take `bool` and integers from `u8` and `i8` to `u64` and `i64`, not `usize`, with the type of every local written out. `+` traps on overflow, `+%` wraps and `+|` saturates. Only a proved `refines` without `requires`, on a function with a parameter and the types of the spec, replaces its spec. The check in a build compares only the Lean blocks, so run `leanfran --lang zig status --require proved` in CI, and `sync` and `check` again after an edit of a function that replaces its spec.

## C++20

Fetch `leanfran::cpp` with CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`) or install it with `cmake --install` (see [C++ installation](https://github.com/conao3/lean-leanfran/blob/master/docs/cpp-guide.md#install)). Use `[embed.cpp]` with `sources = ["src/**/*.cpp", "src/**/*.hpp"]` and a C++20 compiler with exceptions enabled. Save this as `src/clamp.cpp`.

```cpp
#include <facts.hpp>

LEANFRAN_BLOCK(facts, R"lean(
@[noinline] def clamp (x lo hi : Int32) : Int32 :=
  if x < lo then lo else if x > hi then hi else x
)lean");

namespace pricing {

LEANFRAN_MODEL("refines=clamp")
std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

} // namespace pricing
```

`LEANFRAN_MODEL` takes `refines=<name>`, `requires=<name>`, `ensures=<label>:<name>`, and `spec=<block>` arguments. Run `leanfran --lang cpp sync`, then test against the original Lean body with `make leanfran-model-test` in a Makefile that includes `leanfran-cpp/leanfran.mk`, or with `make -f leanfran-cpp/leanfran.mk CPPFLAGS="$(pkg-config --cflags leanfran-cpp)" LDLIBS="$(pkg-config --libs leanfran-cpp)" leanfran-model-test` on its own. `sync` and `check` parse marked functions with `clang++` using `compile_commands.json` or `cxxflags`.

Run `leanfran --lang cpp check` to see the missing obligation. Save `lean/Proofs/Clamp.lean`.

```lean
import LeanCppModels

namespace LeanCppModel.pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp only [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanCppModel.pricing
```

Run `leanfran --lang cpp check --require proved`. Only a proved `refines` without `requires`, on a non-template non-overloaded free function in a named namespace with external linkage (not `inline` or `constexpr`), marked `noexcept`, and using round-tripping host types replaces its spec. Rerun `sync` after each edit of a function, because compilation checks block freshness with `static_assert` but not replacements.
