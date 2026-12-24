# Language Embedding Quickstarts

Setup and embedded Lean block notes across all 16 `leanfran` host languages. Match the host package version to `leanfran --version` and ensure Lean 4.35.0 (`lean` and `lake`) is on `PATH` when running `sync` or `check`.

## Summary Matrix

| Language | Package / Runtime | `[embed.<lang>]` table | Block syntax & generated output |
| --- | --- | --- | --- |
| Rust | `leanfran` + `leanfran-build` on crates.io (`cargo-leanfran` on `PATH`) | `[embed.rust]` | `leanfran::lean! { pub mod m; r#"..."# }`, cached under `.leanfran/rust/cache/` |
| Python | `leanfran` on PyPI (`uv add leanfran`) | `[embed.python]` | `lean("rules", r"""...""")`, emits `_lean/*.py` with Pydantic v2 models |
| TypeScript | `leanfran` on npm (`pnpm add leanfran`) | `[embed.typescript]` | `lean("rules", String.raw`...`)`, emits `_lean/*.ts` with Standard Schema |
| Clojure | `io.github.conao3/leanfran` on Clojars | `[embed.clojure]` | `(deflean rules ...)`, emits Clojure namespaces and Malli schemas |
| PHP | `conao3/leanfran` on Packagist | `[embed.php]` | `#[Lean(<<<'LEAN' ... LEAN)]`, emits PSR-4 classes with Valinor + JSON Schema |
| Go | `github.com/conao3/leanfran-go` (`go get -tool .../cmd/leanfran-go`) | `[embed.go]` | `var _ = leanfran.Lean(\`...\`)`, emits Go files in the same package |
| C | Compiler support files (`leanfran.h`, `leanfran.c`) | `[embed.c]` | `/* leanfran:lean name ... */`, emits C11 headers and sources in `output-dir` |
| Java | `io.github.conao3:leanfran-java` on Maven Central | `[embed.java]` | `@LeanBlock("""...""")` on a class, emits package sources beside the owner |
| Ruby | `leanfran` gem on RubyGems | `[embed.ruby]` | `Leanfran.lean('rules', <<~'LEAN')`, emits `_lean/*.rb` |
| Swift | `conao3/leanfran-swift` via SwiftPM | `[embed.swift]` | `Leanfran.lean("rules", #"""..."""#)`, emits `_Lean/*.swift` |
| C# | `Leanfran` on NuGet | `[embed.csharp]` | `Lean.Block("rules", """...""")`, emits `_Lean/*.g.cs` |
| Elixir | `leanfran` on Hex.pm | `[embed.elixir]` | `use Leanfran` + `lean :rules, ~S"""..."""`, emits `_lean/*.ex` |
| Kotlin | `io.github.conao3:leanfran-kotlin` on Maven Central | `[embed.kotlin]` | `@LeanBlock("rules", """...""")` on a class, emits `_lean/*.kt` |
| Dart | `leanfran` on pub.dev (`dart pub add leanfran:<version>`) | `[embed.dart]` | `const rules = LeanBlock('rules', r'''...''');`, emits `_lean/*.dart` |
| Zig | `conao3/leanfran-zig` via `zig fetch --save` | `[embed.zig]` | `pub const rules = leanfran.lean(@import("_lean/rules.zig"), \\...)`, emits `_lean/*.zig` |
| C++ | `leanfran::cpp` from the release Git tag via CMake `FetchContent` or `cmake --install` | `[embed.cpp]` | `LEANFRAN_BLOCK(rules, R"lean(...)lean");`, emits C++20 `<name>.hpp` and `<name>.cpp` in `output-dir` |

## Java 21

Use `[embed.java]` and a literal `@LeanBlock("""...""")` on a class. Set `LEANFRAN_JAVA_CLASSPATH` to the absolute runtime JAR path when the JAR is not in `~/.m2/repository`. Generated records, enums and sealed interfaces expose `toJson()`, static `fromJson(String)`, and `jsonSchema()`. Catch `ValidationException` and inspect `path()` for boundary or proof failures. Use immutable `LeanBytes` for Lean `ByteArray`.

Apply `@Model(refines = "rules.next", requires = "rules.positive", ensures = {@Ensure(name = "changed", value = "rules.changed")})` to a pure static method. Keep IO outside replacement specs. Run `leanfran --lang java check`, then run seeded tests from the project root:

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 java -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester
```

## Ruby 3.4+

Install the matching `leanfran` gem. For a local checkout set `LEANFRAN_RUBY_LIB` and `RUBYLIB` to its absolute `langs/Ruby/lib` directory. Scan the project root with this project file:

```toml
[embed.ruby]
paths = ["."]
```

Save as `main.rb`. Keep the block name literal and the heredoc single-quoted:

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

Save the project file `leanfran.toml` next to `Package.swift`:

```toml
[embed.swift]
paths = ["Sources"]
```

Create `Sources/Example/main.swift`:

```swift
import Leanfran

Leanfran.lean("range_check", #"""
  def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
  theorem includesLower : inRange 10 = true := by decide
  """#)

let inside = try RangeCheck.inRange(10)
print(inside)
```

Run these commands from the package root. The program prints `true`:

```sh
leanfran --lang swift sync
swift run Example
leanfran --lang swift check --require proved
```

## C# (.NET 10 SDK+)

Add the [NuGet package](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#install) `Leanfran` of the compiler version and run `dotnet restore`. Save the project file `leanfran.toml` next to the `.csproj` file:

```toml
[embed.csharp]
paths = ["."]
```

Replace `Program.cs`. The name and the source of a block are string literals:

```csharp
using System;
using Leanfran;

Lean.Block("range_check", """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """);

Console.WriteLine(RangeCheck.InRange(10));
```

Run these commands in the directory of the project. The program prints `True`:

```sh
leanfran --lang csharp sync
dotnet run
leanfran --lang csharp check --require proved
```

Generated records have `ToJson()`, `FromJson(string)` and `JsonSchema()`. Catch `ValidationException` and inspect `Path`. Create a changed record with its constructor, since `with` cannot set a property. Do not publish with Native AOT or trimming, which are not verified.

## Elixir 1.18+ (OTP 27+)

Add the [Hex package](https://github.com/conao3/lean-leanfran/blob/master/docs/elixir-guide.md#install) `leanfran` of the compiler version to `mix.exs`. Save the project file `leanfran.toml` next to `mix.exs`:

```toml
[embed.elixir]
paths = ["lib"]
```

Save this as `lib/my_app/facts.ex`. The name of a block is a literal atom and the source a `~S` literal, directly in the body of a `defmodule`. A script (`.exs`) cannot contain a block:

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

Compile the package first, because `sync` runs its compiled code. The program prints `true`:

```sh
mix deps.get
mix deps.compile leanfran
leanfran --lang elixir sync
mix run -e 'IO.puts(MyApp.Facts.inside?(10))'
leanfran --lang elixir check --require proved
```

Generated structs have `new/1`, `validate/1`, `to_json/1`, `from_json/1` and `json_schema/0`. Create values with `new/1`, and inspect the `path` of `Leanfran.ValidationError`. Define a type in the same block as the functions that take it. Leave `_lean/` out of the formatter.

## Kotlin 2.5 (JDK 21+)

Add the [Maven Central package](https://github.com/conao3/lean-leanfran/blob/master/docs/kotlin-guide.md#install) `io.github.conao3:leanfran-kotlin` of the compiler version. The compiler reads this JAR and `leanfran-java` from `~/.m2/repository`. Gradle keeps its downloads elsewhere, so set `LEANFRAN_KOTLIN_CLASSPATH` to the paths of both JARs, separated by `:`. Save the project file `leanfran.toml` in the project root:

```toml
[embed.kotlin]
paths = ["src/main/kotlin"]
```

Save this as `src/main/kotlin/app/Main.kt`. The name and the source of a block are literals. Do not use `trimIndent()`, templates or `+`, and put the annotation on a class in a named package, not on the file:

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

Generate the code before the build. The program prints `true`:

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
