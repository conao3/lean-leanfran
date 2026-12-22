# C#

Compile a Lean block into C# and call it from a .NET project. Lean and Lake run at build time.

## Install

Use the .NET SDK 10 or later, Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the NuGet package to `leanfran --version`.

```sh
dotnet add package Leanfran --version 0.26.0
```

The package has the runtime and `Leanfran.Cli`, which reads C# sources with the Roslyn of the installed SDK. It has no dependencies. `leanfran` finds it through `obj/project.assets.json`, so run `dotnet restore` before the first `sync` in a new checkout.

For an unpublished version, build the package from a checkout of the same version as the compiler and add the directory as a NuGet source:

```sh
nix develop .#csharp -c bash -c 'make -C langs/CSharp cli && maint/CSharp/pack.sh /path/to/packages'
```

`LEANFRAN_CSHARP_CLI` and `cli` of `[embed.csharp]` select another `Leanfran.Cli.dll`, such as `langs/CSharp/test-out/cli/Leanfran.Cli.dll` for a project that refers to `Leanfran.csproj`.

## First Lean block

Save the project file `leanfran.toml` next to the `.csproj` file.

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

Run these commands in the directory of the project. The program prints `True`.

```sh
leanfran --lang csharp sync
dotnet run
leanfran --lang csharp check --require proved
```

## Next steps

`sync` builds a Lake workspace in `.leanfran/csharp/workspace` and writes generated code to `_Lean/RangeCheck.g.cs` beside the source file. The class has the namespace of the `Lean.Block` call. Edit the block and rerun `sync` to change the function. A program built with an edited block and older generated code throws `StaleException`.

- The arguments of `Lean.Block` are string literals: regular, verbatim (`@"..."`) or raw (`"""..."""`). A third argument `uses: ["other"]` imports other blocks by their path relative to the directory of the file.
- `sync` reads the sources with the conditional symbols of a release build for .NET 10. A block inside `#if DEBUG` is left out.
- A proof about a C# method can replace a Lean definition in the generated code, see [Verified methods](#verified-methods).
- Native AOT and trimming are not verified. Native AOT removes the IL that the freshness check reads, and trimming can remove a class whose only use is its `Lean.Block` call.

### Verified methods

Mark a `public static` method and name the Lean definition as `<block>.<definition>`. The block is relative to the directory of the file.

```csharp
public static class Pricing
{
    [LeanModel(Refines = "facts.clamp")]
    public static int Clamp(int x, int lo, int hi) => x < lo ? lo : x > hi ? hi : x;
}
```

`leanfran --lang csharp check` translates the method and the static methods that it calls to Lean, and lists the obligation `Pricing.Clamp [refines]`. Prove it in `lean/Proofs/` as the theorem `LeanCSharpModel.Pricing.Clamp.proof.refines`. [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/CSharp/samples/verified-clamp) is a complete project.

- `Requires = "facts.allowed"` is a precondition. `[LeanEnsure("bounded", "facts.bounded")]` is a postcondition of the arguments followed by the result.
- `int` is `Int32` in Lean, and the other integer types are those of the same width. `BigInteger` is `Int`. `[LeanNatural]` or `[LeanInteger]` on an integer parameter makes it a `Nat` or an `Int`. Arrays and `IReadOnlyList<T>` are `Array`, and `LeanOption<T>` is `Option`.
- A method with another operation than those of the translation, such as a field access or an assignment inside an expression, is `unextracted`. Its random tests still run.
- The translation reads `CheckForOverflowUnderflow`, `DefineConstants`, `ImplicitUsings` and the `Compile` and `Using` items from the project file, `Directory.Build.props` and `Directory.Build.targets`. It does not run MSBuild. When a condition, a property reference or an import leaves the overflow setting unknown, write `checked` or `unchecked` around the arithmetic.
- After a proof of `Refines` without `Requires`, `check` lets the generated code call the method. The method needs a parameter and no overload. An argument outside of the types of the method uses the Lean definition, and so does a build with another overflow setting or other conditional symbols. Run `sync` after an edit of the method: a build alone does not notice it.
- `LeanfranModelTests.Run()` in `_Lean/LeanfranModelTests.g.cs` compares the methods with the Lean definitions for 200 inputs. `LEANFRAN_RUNS` and `LEANFRAN_SEED` change the number and the seed. The class is internal.

See the [settings](https://github.com/conao3/lean-leanfran/blob/master/docs/generate-guide.md) of `leanfran.toml` and the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/CSharp/samples), which also generate C# from Lean modules without blocks.
