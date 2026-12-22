# C#

Compile a Lean block into C# and call it from a .NET project. Lean and Lake run at build time.

## Install

Use the .NET SDK 10 or later, Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the NuGet package to `leanfran --version`.

```sh
dotnet add package Leanfran --version 0.26.0
```

The package contains the runtime and `Leanfran.Cli`, which reads C# sources with the Roslyn of the installed SDK. It has no dependencies. Run `dotnet restore` before the first `sync` in a new checkout.

For local development or an unpublished version, build the package from the checkout that built the compiler. Run this command in the root of the checkout, then add `/path/to/packages` as a NuGet source of your project.

```sh
nix develop .#csharp -c bash -c 'make -C langs/CSharp cli && maint/CSharp/pack.sh /path/to/packages'
```

## First Lean block

Create a console project with `dotnet new console` and add the package. Save the project file `leanfran.toml` next to the `.csproj` file.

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

`sync` builds a Lake workspace in `.leanfran/csharp/workspace` and writes generated code to `_Lean/RangeCheck.g.cs` beside the source file. Edit the block and rerun `sync` to change the function. A program built with an edited block and older generated code throws `StaleException`.

Follow the [C# guide](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#verifying-functions) to translate a C# method into a Lean model and prove its refinement obligation. See the guide for the [types](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#types) and the [limits](https://github.com/conao3/lean-leanfran/blob/master/docs/csharp-guide.md#limits), and the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/CSharp/samples) for JSON, standalone generation and verified calls.
