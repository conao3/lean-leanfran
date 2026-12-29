# C#

Compile a Lean block into C# and call it from a .NET project. Lean and Lake run at build time.

## Install

Use the .NET 10 SDK or later, Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Target `net10.0` or later, and match the NuGet package version to `leanfran --version`.

```sh
dotnet add package Leanfran --version 0.32.0
```

The package contains the runtime and `Leanfran.Cli`, which reads C# sources using Roslyn from the installed SDK. It has no dependencies. `leanfran` finds `Leanfran.Cli` through `obj/project.assets.json`, so run `dotnet restore` before the first `sync` in a new checkout.

To build the package from source, run this command in the root of the checkout that built the compiler, then add `/path/to/packages` as a NuGet source for your project.

```sh
nix develop .#csharp -c bash -c 'make -C langs/CSharp cli && maint/CSharp/pack.sh /path/to/packages'
```

## Quick start

Create a console project and add the `Leanfran` package as shown above.

```sh
dotnet new console --name Example
cd Example
```

Save the project file `leanfran.toml` next to `Example.csproj`.

```toml
[embed.csharp]
paths = ["."]
```

Replace `Program.cs`.

```csharp
using System;
using Leanfran;

Lean.Block("range_check", """
    def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
    theorem includesLower : inRange 10 = true := by decide
    """);

Console.WriteLine(RangeCheck.InRange(10));
```

Run these commands in the project directory. The program prints `True`.

```sh
leanfran --lang csharp sync
dotnet run
leanfran --lang csharp check --require proved
```

See [embed-range](../langs/CSharp/samples/embed-range) for this block and [verified-clamp](../langs/CSharp/samples/verified-clamp) for proofs of C# methods. [Pricing](../langs/CSharp/samples/pricing) and [sum-to](../langs/CSharp/samples/sum-to) compile standalone Lake modules.

## Lean blocks

Call `Lean.Block` with a name and the Lean source. Both must be string literals: regular, verbatim (`@"..."`), or raw (`"""..."""`). `sync` rejects interpolated strings and computed arguments. The name can contain letters, digits, and underscores, and the Lean block `range_check` becomes the class `RangeCheck`.

An optional third argument (`uses`) imports other Lean blocks by path relative to the file's directory. This program prints `42`.

```csharp
using System;
using Leanfran;

Lean.Block("base", "def twice (n : UInt32) : UInt32 := n * 2");
Lean.Block("answer", "def answer (n : UInt32) : UInt32 := twice n + 2", uses: ["base"]);

Console.WriteLine(Answer.AnswerFn(20));
```

The generated class is in the namespace of the `Lean.Block` call, or in the global namespace for top-level statements. A C# class cannot have a method with its own name, so the function `answer` on class `Answer` is generated as `AnswerFn`.

`sync` builds the blocks in the Lake workspace `.leanfran/csharp/workspace`. It reads the sources with the conditional symbols of a release build for .NET 10, so it leaves out a block inside `#if DEBUG`. An unfinished theorem emits a warning and does not stop code generation. Run the proof gate separately.

## Types

| Lean | C# |
| --- | --- |
| `Nat`, `Int` | Arbitrary-precision `LeanNat`, `LeanInt`, which convert to `BigInteger` |
| `UInt8` through `UInt64` | `byte`, `ushort`, `uint`, `ulong` |
| `Int8` through `Int64` | `sbyte`, `short`, `int`, `long` |
| `USize`, `ISize` | `nuint`, `nint` |
| `Float`, `Float32` | `double`, `float` |
| `Bool`, `String`, `Char` | `bool`, `string`, `System.Text.Rune` |
| `Unit`, `ByteArray` | `LeanUnit`, immutable `LeanBytes` |
| `Array α`, `List α` | `IReadOnlyList<T>`, copied at the boundary |
| `Option α` | `LeanOption<T>`, whose `default` is `none` |
| `Prod α β`, `Except ε α` | `LeanPair<A, B>`, `LeanExcept<E, A>` |
| Structures | Sealed records with read-only properties |
| Inductive types | Abstract records with one nested sealed record for each constructor |

Constructors check the proof fields, and so does every function that receives a value. A rejected value throws `ValidationException`, whose `Path` starts at `$`. Properties cannot be updated with a `with` expression; create a new value with the constructor instead.

`IO α` returns the value or throws `LeanIOException`. `BaseIO α` and `EIO Empty α` cannot fail with a Lean error. Input validation and the freshness check of a block can still throw.

### JSON and JSON Schema

This program reads and writes a record with a proof field.

```csharp
using System;
using Leanfran;

Lean.Block("shop", """
    structure LineItem where
      cents : Nat
      quantity : Nat
      positive : 0 < quantity

    def total (items : List LineItem) : Nat :=
      items.foldl (fun sum item => sum + item.cents * item.quantity) 0
    """);

Shop.LineItem item = Shop.LineItem.FromJson("""{"cents":125,"quantity":3}""");
Console.WriteLine(Shop.Total([item, new Shop.LineItem(cents: 100, quantity: 2)]));
Console.WriteLine(item.ToJson());
try
{
    Shop.LineItem.FromJson("""{"cents":100,"quantity":0}""");
}
catch (ValidationException e)
{
    Console.WriteLine($"{e.Path}: {e.Message}");
}
Console.WriteLine(Shop.LineItem.JsonSchema());
```

`FromJson` rejects duplicate and unknown keys, unpaired surrogates and numbers out of range. JSON input can nest up to 128 levels, and a single number can be up to 4096 characters long. `NaN` and infinities are accepted by Lean functions, but have no JSON representation. `LeanBytes` is Base64 with padding. `LeanOption<T>` is `{}` or `{"value":x}`, so nested options keep every level.

`JsonSchema()` returns Draft 2020-12. Pass `"draft-07"` for Draft 7 or `"openapi-3.0"` for OpenAPI 3.0. The schema encodes numeric and length bounds; rely on `FromJson` to enforce all other predicates.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as XML documentation comments inside `<summary>`.

`sync` writes `_Lean/RangeCheck.g.cs` beside the source file. The project compiles it like its other sources, and its settings for nullable references, warnings and overflow do not change the behavior of the generated code. Commit the generated file, `leanfran.manifest.json`, and `leanfran.lock`.

At its first use, a generated class compares the hash of its block with the `Lean.Block` literals in the IL of the assembly. It throws `StaleException` if you edited the block and built the project without `sync`. The check does not need the source files. `LEANFRAN_AUTO_SYNC=1` runs `sync` once instead, with `LEANFRAN_CLI` or the `leanfran` on `PATH`. The running process still executes the previously compiled code, so rebuild the project.

The runtime does not allocate for scalars, and it updates arrays, strings and byte arrays in place when nothing else refers to them. Self tail calls are loops, and mutual tail calls use a trampoline. Other deep recursion throws `InsufficientExecutionStackException` before the stack overflows.

## Commands

- `leanfran --lang csharp sync` generates the C# files and updates `leanfran.manifest.json`.
- `leanfran --lang csharp check` runs `sync`, translates the marked methods, checks theorems and obligations and updates `leanfran.lock`.
- `leanfran --lang csharp status --output json` reports saved results and stale inputs without Lean or Lake. It needs the .NET SDK to read the sources.
- `leanfran generate` builds standalone Lake modules from the project file.

`leanfran` exits with 1 for a stale block or an obligation that is stale, failed or `unextracted`, and with `--require proved` also for a missing one. It exits with 254 for a project error and 255 for a missing tool or a package version mismatch.

## Configuration

The table `[embed.csharp]` of the project file has two optional keys.

```toml
[embed.csharp]
paths = ["src"]
cli = "tools/Leanfran.Cli.dll"
```

- `paths` lists the directories to scan recursively, without `bin`, `obj` and `_Lean`. The default is `["."]`.
- `cli` selects `Leanfran.Cli.dll`, relative to the project root. `LEANFRAN_CSHARP_CLI` takes precedence. When neither is set, `leanfran` uses the package recorded in `obj/project.assets.json` in a scan path directory or the nearest parent directory.

A project that refers to `Leanfran.csproj` instead of the package needs one of these settings, such as `langs/CSharp/test-out/cli/Leanfran.Cli.dll` in a repository checkout.

Without a project file, the root is the directory with the `.csproj` file. Multiple `.csproj` files in that directory cause an error; add a `leanfran.toml` project file to disambiguate.

To compile a standalone module, save a Lake package with `Pricing.lean` in the C# project directory and add this table. `leanfran generate` writes `Generated/Pricing.g.cs` with the class `Example.Pricing`.

```toml
[[generate]]
lang = "csharp"
lake-dir = "."
output-dir = "Generated"
path = "Example"
modules = ["Pricing"]
```

See the [generation guide](generate-guide.md#names-and-files) for `as` and `bind`.

## Verifying functions

### Marking a function

Create `Pricing.cs` in the quick start project.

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

Replace `Program.cs` with the specs and a caller.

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

Mark a `public static` method. A reference is `<block>.<definition>`, and the Lean block path is relative to the file's directory.

- `Refines` names the Lean function that the method computes.
- `Requires = "facts.allowed"` names a Boolean predicate of the arguments, the precondition.
- `[LeanEnsure("bounded", "facts.bounded")]` adds a postcondition with a label. Its predicate takes the arguments followed by the result. A method can have several.

The parameter types select the types of the spec:

| C# | Lean |
| --- | --- |
| `sbyte` through `ulong` | The integer type of the same width, so `int` is `Int32` |
| `BigInteger`, `LeanInt`, `LeanNat` | `Int`, `Int`, `Nat` |
| An integer or `BigInteger` parameter with `[LeanNatural]` or `[LeanInteger]` | `Nat` or `Int` |
| `bool`, `double`, `float`, `string`, `Rune` | `Bool`, `Float`, `Float32`, `String`, `Char` |
| `T[]`, `IReadOnlyList<T>` | `Array` |
| `LeanOption<T>` | `Option` |

### Obligations and proof status

Run `leanfran --lang csharp check`. It translates the method (and any static methods it calls) into a Lean model and prints `Shop.Pricing.Clamp [refines]: missing`. The obligation states that the model returns the value of the spec without an exception. Prove it in `lean/Proofs/Pricing.lean`.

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

Run `leanfran --lang csharp check --require proved` as the proof gate, for example in CI. It exits with 1 unless every theorem of the blocks and every obligation is proved. A missing proof, `sorry`, an unexpected axiom, or an `unextracted` method fails the gate. A method is `unextracted` when the translation does not support its code, and so are the methods that call it. Other methods are unaffected and keep their verification results.

Once the `Refines` obligation is proved, `check` regenerates the Lean block and `Facts.Percent` calls `Pricing.Clamp` instead of the Lean body of `clamp`. The method replaces its spec only if:

- it has at least one parameter, no overloads, and no `Requires`;
- it and its class are accessible to the generated code, and its `.csproj` project also contains every block;
- its types and those of the spec are the same after `[LeanNatural]` and `[LeanInteger]`. Structures, inductive types, `Prod`, `Except`, `ByteArray`, function arguments, `IO` and types with proof fields cannot be replaced.

The generated code keeps the original Lean body. It uses that body when an argument falls outside the range of the C# type, such as a `Nat` above `int.MaxValue` for `[LeanNatural] int`. It also uses the body in a build whose overflow setting or conditional symbols differ from those of the proof.

After you edit a method, a helper or a proof, run `sync` to remove a stale replacement. A normal build does not detect edits to a verified method. Then run `check` to enable the replacement again, and rebuild the project.

### Random tests

`sync` and `check` write the internal class `LeanfranModelTests` to `_Lean/LeanfranModelTests.g.cs`. `Run()` runs every marked method of the project whose types are in the table above, including an `unextracted` one. It prints a counterexample to standard error and returns `false` for a failure. The program above calls it.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 dotnet run
```

Without the variables, each method gets 200 accepted inputs with seed 1. The inputs include boundary values. An input that fails the precondition is discarded, and the test fails when the number of discarded inputs exceeds 100 times the requested run count. The result is compared against the original Lean body, even after replacement is enabled, and then the postconditions are checked in order. A counterexample is shrunk without changing its label and reason. Changing `return lo` to `return hi` above prints:

```text
Shop.Pricing.Clamp [refines]: mismatch (seed 1, run 0)
  input: x=0, lo=1, hi=0
  expected: 1, got: 0
```

## Limits

- `sync`, `check` and `status` need the .NET 10 SDK. The .NET runtime alone has no Roslyn. The built program needs only the runtime.
- Native AOT and trimming are not supported. Native AOT removes the IL that the freshness check reads, and trimming can remove a class whose only use is its `Lean.Block` call.
- A 64-bit process is assumed. `USize` and `ISize` have 64 bits, and a function with one of them throws `PlatformNotSupportedException` in a 32-bit process.
- `String.Length` counts UTF-16 code units in C#, while Lean's `String.length` counts characters. `"😀".Length` is 2 and its Lean length is 1. A model translates `Length` as the number of UTF-16 code units. A `string` with an unpaired surrogate is rejected.
- A model supports local variables, `if`, `switch`, `while`, `for`, `foreach`, `checked` and `unchecked` arithmetic, `Math.Min`, `Math.Max`, `Math.Abs`, and calls to static methods in the project. It does not support fields, recursion, `try`, lambdas, generic or `async` methods, `decimal`, `char`, nullable types, array element updates, or assignments inside expressions.
- The translation reads `CheckForOverflowUnderflow`, `DefineConstants`, `ImplicitUsings` and the `Compile` and `Using` items from the `.csproj` file, `Directory.Build.props` and `Directory.Build.targets`. It does not run MSBuild. When a condition, a property reference or an import leaves the overflow setting unknown, write `checked` or `unchecked` around the arithmetic.
- A proof covers the translated operations under the declared precondition. It relies on the translator, the compiler and the runtime. The random tests execute project code, so run them only on trusted projects.
- Generation skips functions with unsupported public types, such as function arguments and undecidable proof fields. It stops with the names of the reachable externs that are not in [RuntimeExterns.lean](../langs/CSharp/LeanCSharp/RuntimeExterns.lean).
