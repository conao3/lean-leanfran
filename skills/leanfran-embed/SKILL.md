---
name: leanfran-embed
description: Write pure functions, validated boundary types, and correctness proofs in Lean 4 and compile them to native Rust, Python, TypeScript, Clojure, PHP, Go, C, Java, Ruby, Swift, C#, Elixir, Kotlin, Dart, Zig, or C++ code using leanfran. Use when creating embedded Lean blocks, shared multi-language Lean cores with leanfran.toml, or runtime boundary schemas (Pydantic, Zod/Standard Schema, Malli) backed by Lean proof fields.
---

# Embedding Proved Lean 4 Modules with leanfran

Use this skill when authoring Lean 4 functions and types that compile into host-language source code.

## Core Pattern

1. Put pure business rules, parsers, state transitions, and invariants in Lean 4.
2. Encode domain invariants as proof fields on structures or inductive constructors (for example `structure Range where lo : Nat; hi : Nat; ok : lo ≤ hi`).
3. Prove theorems next to the definitions (`omega`, `decide`, induction, or Mathlib via `[[require]]`).
4. Run `leanfran --lang <language> sync` (or `leanfran generate` for standalone Lake packages) to check proofs and generate native source files.
5. Call the generated module directly from the host application. Lean is not needed at runtime.

## Project Setup Checklist

- Place `leanfran.toml` at the project root when using multiple languages, shared Lake dependencies (`[[require]]`), Mathlib cache (`[lake] packages-dir`), or custom `[embed.<language>]` options.
- Commit generated host files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore`.
- Keep `.leanfran/<language>/workspace/` out of git.
- In CI, run `leanfran status` (no Lean or Lake required) to confirm committed generated code and proof locks match the source files.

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

Run `leanfran generate` from the project root to build once and emit native modules for every target language.

## Troubleshooting

- Exit `255` with version mismatch: align the `leanfran` compiler binary release with the host package version (`leanfran --version`, or `uv run leanfran doctor` / `pnpm exec leanfran doctor` for Python and TypeScript wrappers).
- Exit `254` with `<file>:<line>:<column>: error:`: fix the Lean error at the reported line in the host source file.
- Unproved theorems (`sorry`) in a block are reported as warnings during `sync` and rejected by `leanfran check --require proved` (exit `1`).

## Java 21

Use `[embed.java]` and a literal `@LeanBlock("""…""")` on a class. Set `LEANFRAN_JAVA_CLASSPATH` to the absolute runtime JAR path. Generated records, enums and sealed interfaces expose `toJson()` and static `fromJson(String)`. Catch `ValidationException` and inspect `path()` for boundary or proof failures. Use immutable `LeanBytes` for Lean `ByteArray`.

Apply `@Model(refines = "rules.next", requires = "rules.positive", ensures = {@Ensure(name = "changed", value = "rules.changed")})` to a pure static method. Keep IO outside replacement specs. Run `leanfran --lang java check`, then run seeded tests from the project root.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester
```

## Ruby 3.4+

Install the matching `leanfran` gem. For a local checkout set `LEANFRAN_RUBY_LIB` and `RUBYLIB` to its absolute `langs/Ruby/lib` directory. Scan the project root with this project file:

```toml
[embed.ruby]
paths = ["."]
```

Save as `main.rb`. Keep the block name literal and the heredoc single-quoted.

```ruby
require 'leanfran'

Rules = Leanfran.lean('rules', <<~'LEAN')
  def nextValue (x : Int) : Int := x + 1
LEAN

raise unless Rules.next_value(2) == 3
```

Run `leanfran --lang ruby sync` before `ruby main.rb`. Keep `_lean/` out of Zeitwerk autoloading. Use `.from_json` and `#to_json` on generated records and inspect `Leanfran::ValidationError#path` on failure.

## Swift 6.0+

Use the [SwiftPM setup](https://github.com/conao3/lean-leanfran/blob/master/docs/swift-guide.md#install) with the matching compiler version. Use only trusted projects.

Save the project file `leanfran.toml` next to `Package.swift`.

```toml
[embed.swift]
paths = ["Sources"]
```

Create `Sources/Example/main.swift`.

```swift
import Leanfran

Leanfran.lean("range_check", #"""
  def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
  theorem includesLower : inRange 10 = true := by decide
  """#)

let inside = try RangeCheck.inRange(10)
print(inside)
```

Run these commands from the package root. The program prints `true`.

```sh
leanfran --lang swift sync
swift run Example
leanfran --lang swift check --require proved
```

## C# (.NET 10 SDK+)

Add the [NuGet package](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#install) `Leanfran` of the compiler version and run `dotnet restore`. Save the project file `leanfran.toml` next to the `.csproj` file.

```toml
[embed.csharp]
paths = ["."]
```

Replace `Program.cs`. The name and the source of a block are string literals.

```csharp
using System;
using Leanfran;

Lean.Block("range_check", """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """);

Console.WriteLine(RangeCheck.InRange(10));
```

Run these commands in the directory of the project. The program prints `True`.

```sh
leanfran --lang csharp sync
dotnet run
leanfran --lang csharp check --require proved
```

Generated records have `ToJson()`, `FromJson(string)` and `JsonSchema()`. Catch `ValidationException` and inspect `Path`. Create a changed record with its constructor, since `with` cannot set a property. Do not publish with Native AOT or trimming, which are not verified.

## Elixir 1.18+ (OTP 27+)

Add the [Hex package](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-guide.md#install) `leanfran` of the compiler version to `mix.exs`. Save the project file `leanfran.toml` next to `mix.exs`.

```toml
[embed.elixir]
paths = ["lib"]
```

Save this as `lib/my_app/facts.ex`. The name of a block is a literal atom and the source a `~S` literal, directly in the body of a `defmodule`. A script (`.exs`) cannot contain a block.

```elixir
defmodule MyApp.Facts do
  use Leanfran

  lean :range_check, ~S"""
  def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
  theorem includesLower : inRange 10 = true := by decide
  """

  def inside?(n), do: RangeCheck.in_range(n)
end
```

Compile the package first, because `sync` runs its compiled code. The program prints `true`.

```sh
mix deps.get
mix deps.compile leanfran
leanfran --lang elixir sync
mix run -e 'IO.puts(MyApp.Facts.inside?(10))'
leanfran --lang elixir check --require proved
```

Generated structs have `new/1`, `validate/1`, `to_json/1`, `from_json/1` and `json_schema/0`. Create values with `new/1`, and inspect the `path` of `Leanfran.ValidationError`. Define a type in the same block as the functions that take it. Leave `_lean/` out of the formatter.

## Kotlin 2.5 (JDK 21+)

Add the [Maven Central package](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#install) `io.github.conao3:leanfran-kotlin` of the compiler version. The compiler reads this JAR and `leanfran-java` from `~/.m2/repository`. Gradle keeps its downloads elsewhere, so set `LEANFRAN_KOTLIN_CLASSPATH` to the paths of both JARs, separated by `:`. Save the project file `leanfran.toml` in the project root.

```toml
[embed.kotlin]
paths = ["src/main/kotlin"]
```

Save this as `src/main/kotlin/app/Main.kt`. The name and the source of a block are literals. Do not use `trimIndent()`, templates or `+`, and put the annotation on a class in a named package, not on the file.

```kotlin
package app

import io.github.conao3.leanfran.kotlin.LeanBlock

@LeanBlock(
    "range_check",
    """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """,
)
private class Blocks

fun main() {
    println(RangeCheck.inRange(10u))
}
```

Generate the code before the build. The program prints `true`.

```sh
leanfran --lang kotlin sync
leanfran --lang kotlin check --require proved
kotlinc -jvm-target 21 -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
kotlinr -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH" app.MainKt
```

Generated classes have `copy(...)`, `toJson()`, `fromJson(text)` and `jsonSchema()`, and no `componentN`. Catch `ValidationException` and inspect `path()`. `Nat` and `Int` are `BigInteger`, and `UInt32` is `UInt`. Android, Kotlin Multiplatform and Kotlin/Native are not supported.

## Dart 3.14.3+ (64-bit native VM)

Add the [pub.dev package](https://github.com/conao3/lean-leanfran/blob/master/docs/dart-guide.md#install) `leanfran` at the compiler release version (`dart pub add leanfran:<version>`). Save the project file `leanfran.toml` next to `pubspec.yaml`.

```toml
[embed.dart]
paths = ["lib"]
```

Save this as `lib/src/facts.dart`. The block must be a public top-level `const` whose name and source are single string literals, without interpolation or adjacent strings. Prefer a raw string for the source. The file cannot use `part of`.

```dart
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
theorem includesLower : inRange 10 = true := by decide
''');
```

Save this as `bin/main.dart` in the package `my_app`. It imports the library that `sync` generates at `lib/src/_lean/facts.dart`.

```dart
import 'package:my_app/src/_lean/facts.dart';

void main() => print(Facts.inRange(10));
```

Run `sync`, run the program, and check the proofs. The program prints `true`.

```sh
leanfran --lang dart sync
dart run bin/main.dart
leanfran --lang dart check --require proved
```

Generated types have `toJson()`, `fromJson(text)` and `jsonSchema()`, and structures with fields also have `copyWith(...)`. Catch `ValidationException` and inspect `path`. `UInt64`, `USize`, `Nat`, `Int`, and `Fin` are `BigInt`, and `UInt32` is `int`. Compilation to JavaScript or WebAssembly, 32-bit systems, and Flutter are not supported.

## Zig 0.17.1

Add the [package](https://github.com/conao3/lean-leanfran/blob/master/docs/zig-guide.md#install) `leanfran` of the compiler version with `zig fetch --save git+https://github.com/conao3/leanfran-zig#v<version>`, and call its `setup` in `build.zig`. The build then checks that the generated code is up to date.

```zig
const std = @import("std");
const leanfran_pkg = @import("leanfran");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const dep = b.dependency("leanfran", .{ .target = target, .optimize = optimize });
    const exe = b.addExecutable(.{ .name = "example", .root_module = b.createModule(.{
        .root_source_file = b.path("src/main.zig"),
        .target = target,
        .optimize = optimize,
    }) });
    leanfran_pkg.setup(b, dep, .{ .compile = &.{exe}, .modules = &.{exe.root_module} });
    b.installArtifact(exe);
    b.step("run", "Run the program").dependOn(&b.addRunArtifact(exe).step);
}
```

Save the project file `leanfran.toml` next to `build.zig`.

```toml
[embed.zig]
paths = ["src"]
```

Save this as `src/main.zig`. A block is a file-level `pub const` with a string literal, and the `@import` names `_lean/<name in snake case>.zig`. Use `leanfran.leanWith(@import(...), .{ .uses = &.{"other"} }, ...)` for a block that needs another one.

```zig
const std = @import("std");
const leanfran = @import("leanfran");

pub const range_check = leanfran.lean(@import("_lean/range_check.zig"),
    \\def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    \\theorem includesLower : inRange 10 = true := by decide
);

pub fn main(init: std.process.Init) !void {
    const inside = try range_check.inRange(.{ .gpa = init.gpa }, 10);

    var stdout = std.Io.File.stdout().writerStreaming(init.io, &.{});
    try stdout.interface.print("{}\n", .{inside});
}
```

Generate the code before the build. The program prints `true`.

```sh
leanfran --lang zig sync
zig build run
leanfran --lang zig check --require proved
```

Every function takes a `leanfran.Call` with an allocator, or a `leanfran.IoCall` for `IO`. Free a result that has memory with `leanfran.free(gpa, value)`. Calls check their arguments and return `error.Invalid`. Pass a `leanfran.Diagnostics` as `diag` and read `path()` and `message()`. `leanfran.validate`, `toJson`, `fromJson` and `jsonSchema` work on every public type.

## C++20

Fetch `leanfran::cpp` with CMake `FetchContent` (`SOURCE_SUBDIR langs/Cpp`) or install it with `cmake --install` (see [C++ installation](https://github.com/conao3/lean-leanfran/blob/master/docs/cpp-guide.md#install)). Save the project file `leanfran.toml` in the project root:

```toml
[embed.cpp]
sources = ["src/**/*.cpp", "src/**/*.hpp"]
```

Save this as `src/main.cpp`. The block name is an unquoted C++ identifier and the source is a single raw string literal without prefix or suffix.

```cpp
#include <cstdio>
#include <range_check.hpp>

LEANFRAN_BLOCK(range_check, R"lean(
def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
theorem includesLower : inRange 10 = true := by decide
)lean");

int main() {
    std::printf("%s\n", lean::range_check::in_range(10U) ? "true" : "false");
}
```

Generate the C++ files in `leanfran-cpp/`, check proofs, and compile with C++20 and exceptions enabled:

```sh
leanfran --lang cpp sync
leanfran --lang cpp check --require proved
```

Generated structs and classes expose `to_json()`, `from_json(std::string_view)`, `json_schema(leanfran::SchemaDialect)`, and `validate()`. Catch `leanfran::ValidationError` and inspect `path()`. `LEANFRAN_BLOCK` expands to a `static_assert` checking block freshness at compile time. Requires 64-bit LP64 IEEE 754 and C++ exceptions (`-fno-exceptions` is not supported; use `leanfran --lang c`).
