# C# development

## Layout

- `langs/CSharp/LeanCSharp/Cli.lean` defines the commands and the replacement policy. `Generate.lean` selects roots, `EmitCSharp.lean` lowers Lean IR and `Marshal.lean` emits the public API, the JSON codecs and the bridges of replaced specs. `Marshal/Inspect.lean` reads the Lean types, and `RuntimeExterns.lean` lists the runtime symbols.
- `langs/CSharp/LeanCSharp/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It finds and runs `Leanfran.Cli`, builds the workspace at `.leanfran/csharp/workspace` and writes generated code under `_Lean/` beside the source.
- `langs/CSharp/src/Leanfran/` is the library. `RT/` contains the runtime, the JSON parser and JSON Schema, `Embed.cs` the freshness check of Lean blocks and `Testing/` the seeded model tests. `lean/LeanCSharpLib/CSharp.lean` defines the operations of a model.
- `langs/CSharp/src/Leanfran.Cli/` implements `scan` and `translate` with the Roslyn of the installed SDK. `Project.cs` reads the settings of a `.csproj`, `Translate.cs` translates a method and `Models.cs` computes the hashes of the proofs.
- `langs/CSharp/LeanCSharpTest/` supplies the native oracle. `langs/CSharp/tests/` has the C# consumers, `langs/CSharp/samples/` the runnable examples and `maint/CSharp/` the scripts.

## Conventions

Generate C# 12. Isolate generated code from the settings of the project: emit `#nullable enable`, wrap arithmetic in `unchecked` and qualify every type with `global::`. Public records have read-only properties and checked constructors, so that no `with` expression skips a decider.

Preserve Lean's ownership when you change `RT/`. Only a uniquely owned object may be updated in place, and constants are persistent. Mask the shift counts of 8-bit and 16-bit integers, and handle `MinValue / -1`, which throws in .NET even in `unchecked` code. Use neither NuGet dependencies nor trim analyzers, because the build runs offline. Regenerate the extern list with `make -C langs/CSharp gen-externs` after changing runtime symbols.

`Leanfran.Cli` never runs user code or MSBuild. A setting that it cannot decide is unknown, and only a method whose translation depends on it is rejected. Isolate each obligation, so that an unsupported helper only affects its callers. Keep the original Lean body for random tests and range fallback when replacing proved specs.

Keep `generatorVersion` in `Generate.lean` and `GeneratorVersion` in `LeanfranVersion.cs` equal. Raise `TranslatorVersion` in `Models.cs` when the translation of an unchanged method changes.

## Testing

Run these commands from the repository root.

```sh
make format BACKENDS=CSharp
make check BACKENDS=CSharp
```

The suite compares generated C# with the C oracle, and checks stack depth, complexity, deterministic output, JSON Schema and boundary errors. The project `tests/Consumer` compiles the generated code with checked arithmetic, disabled nullable references and types of the same names. `tests/Bypass` lists the errors that the C# compiler must report for code that tries to skip a decider.

Extend these scripts with the part that you change. Build first with `make build BACKENDS=CSharp`, then run a script in `nix develop .#csharp`.

| Script in `maint/CSharp/` | Subject |
| --- | --- |
| `test-diff.sh`, `test-boundaries.sh` | Operations against the oracle, public types, JSON and `IO` |
| `test-scan.sh`, `test-launch.sh` | Literals and source positions of blocks, the search for `Leanfran.Cli`, stale programs |
| `test-model.sh` | Translated operations against .NET |
| `test-contracts.sh` | Stale proofs, project settings and rejected methods |
| `csimp.sh` | Replacement, range fallback and builds with other settings, run by `maint/test-csimp.sh` |
| `test-publish.sh` | The NuGet package from a local feed |

Run the commands of the [C# guide](csharp-guide.md) again when the generated code, the messages or the options change.

## Publishing

`maint/CSharp/pack.sh` writes `Leanfran.<version>.nupkg` with the runtime, `Leanfran.Cli` under `tools/net10.0/any/`, `lean/LeanCSharpLib/CSharp.lean`, `langs/CSharp/README.md` and the root license. `maint/CSharp/bump-version.sh` writes the release version to `Leanfran.csproj`, `LeanfranVersion.cs`, the README and the guide.

Test the package with a local NuGet feed. These commands do not publish anything.

```sh
make build BACKENDS=CSharp
nix develop .#csharp -c maint/CSharp/test-publish.sh
```

The test packs the current version and version 0.0.1 into a temporary directory. The `nuget.config` of the test clears the other sources and adds this directory, and the packages are restored to a temporary directory instead of the global cache. A new project installs the package, runs `sync`, `check` and `status`, and runs the program. The test also checks that an edited block is stale and that the compiler rejects version 0.0.1. The same test runs in `check-cli`.

To use the package in a project of your own, write it to a directory:

```sh
nix develop .#csharp -c maint/CSharp/pack.sh /tmp/leanfran-feed
```

Save this `nuget.config` in the project. Set `NUGET_PACKAGES` to a temporary directory for `dotnet` commands, since the global cache would keep the local package in place of the published one of the same version.

```xml
<configuration>
  <packageSources>
    <clear />
    <add key="local" value="/tmp/leanfran-feed" />
  </packageSources>
</configuration>
```

Publish with NuGet Trusted Publishing, which needs no stored API key. On nuget.org, add a trusted publishing policy for GitHub Actions with these values before the first release:

| Field | Value |
| --- | --- |
| Repository owner | `conao3` |
| Repository | `lean-leanfran` |
| Workflow file | `publish.yml`, the file name without `.github/workflows/` |
| Environment | `nuget` |

Create the GitHub environment `nuget` with the secret `NUGET_USER`, the nuget.org profile name.

The `nuget` job of `publish.yml` checks the tag against `Leanfran.csproj` and `LeanfranVersion.Version`. It skips a version that is already on nuget.org and stops when the lookup fails. It then packs with `pack.sh`, exchanges the OIDC token for a short-lived API key with the action `NuGet/login`, and runs `dotnet nuget push`. Only the `Publish` workflow should publish the package.
