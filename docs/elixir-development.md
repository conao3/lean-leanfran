# Elixir development

## Layout

- `langs/Elixir/LeanElixir/Cli.lean` defines the commands and the replacement policy. `Generate.lean` selects roots, `EmitElixir.lean` lowers Lean IR and `Marshal.lean` emits the public modules. `Marshal/Inspect.lean` reads the Lean types, and `RuntimeExterns.lean` lists the runtime symbols.
- `langs/Elixir/LeanElixir/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It finds the compiled package, starts `elixir` with it and builds the workspace at `.leanfran/elixir/workspace`. The generated code goes to `_lean/` beside the source.
- `langs/Elixir/lib/leanfran/` is the library. `rt/` implements the operations of Lean, with the conversion of public values in `codec.ex` and the calls of verified functions in `bridge.ex`. `embed.ex` checks the freshness of a Lean block, `verify.ex` reads contracts and `testing.ex` runs the seeded model tests. `json.ex` and `json_schema.ex` handle JSON without other packages.
- `langs/Elixir/lib/leanfran/cli/` implements `scan` and `translate`. `models.ex` reads the modules with a `model` and computes the hashes of the functions, and `translate.ex` writes the Lean models. The library `lean/LeanElixirLib/Elixir.lean` next to it defines the operations of a model. The compiler embeds the same file.
- `langs/Elixir/LeanElixirTest/` supplies the native oracle. `langs/Elixir/test/` has the ExUnit tests, `langs/Elixir/samples/` the runnable projects, `langs/Elixir/mk/` the Make targets of each part and `maint/Elixir/` the scripts.

## Conventions

Keep the package free of dependencies, and keep it and the generated code free of warnings with `--warnings-as-errors` on Elixir 1.18 and 1.20.

- Never compare two `:array` values with `==`. Arrays with the same elements can have different internal trees, depending on how they were built. Convert them to lists first.
- Do not use `Tuple.append/2`, which Elixir 1.20 deprecates. Use `:erlang.append_element/2`.
- Do not compare a float that can be `:infinity`, `:neg_infinity` or `:nan` with the operators of Elixir, because a float sorts before every atom. Use the functions of `Leanfran.RT.Floating`.
- Keep a fixed-width integer as its bit pattern, from 0 to 2^width - 1, and convert signed values at the boundary.
- Count the characters of a `String` as Unicode scalar values. `String.length/1` counts graphemes.
- Do not create atoms from input at runtime. The BEAM never frees them.

Lower a tail call of Lean to a tail call of the BEAM. A `try` in an internal function would break this, so only `Leanfran.RT.scope/1`, which wraps the public functions, has one. It closes the files and deletes the cells of the call.

`scan` and `translate` never run user code. The syntax tree differs between versions of Elixir, so hash the lines of the source instead. Isolate the translation of each function, so that an unsupported one affects only its callers. Keep the original Lean body for the random tests and for arguments outside the contract.

Keep `generatorVersion` in the Lean sources and `generator_version` in `version.ex` equal. Raise `@translator_version` in `models.ex` when the translation of an unchanged function changes, and update the hashes in `test/model_translate_test.exs`. After changing a runtime extern, run `nix develop .#elixir -c make -C langs/Elixir gen-externs`.

## Testing

Run these commands from the repository root.

```sh
make format BACKENDS=Elixir
make check BACKENDS=Elixir
```

The primary shell (`nix develop .#elixir`) has Elixir 1.18 on OTP 27 and also checks the format. The secondary shell (`nix develop .#elixir120`) runs `check-secondary` with Elixir 1.20 on OTP 29. Each has its own build directory in `MIX_BUILD_ROOT`.

After `make -C langs/Elixir build oracle`, run the target of the part that you change in one of the shells.

| Target | Subject |
| --- | --- |
| `test` | The runtime and the operations against the native oracle, stack depth, complexity and deterministic output |
| `test-boundaries`, `test-project` | Public types, JSON, schemas, `IO` and `leanfran generate` |
| `test-scan`, `test-launch` | Literals and source positions of blocks, and the search for the compiled package |
| `check-model` | Translated operations against Elixir |
| `test-contracts` | The states of a contract and the statements that a module with a `model` may contain |
| `test-csimp`, `test-isolation` | Replacement and its fallback, and proofs next to a rejected function |
| `check-samples`, `verify-samples` | The samples in copies under `test-out/`, and their committed outputs, manifests and locks |
| `test-publish`, `test-publish-script` | The Hex package in new projects, and `publish.sh` with a local server |

`verify-samples` compares the samples with the Git index. When their generated code changes, run `make verify` in `langs/Elixir/samples` and commit the result.

Run the commands of the [Elixir guide](elixir-guide.md) again when the generated code, the messages or the options change.

## Publishing

`maint/Elixir/build-package.sh <directory>` collects the library, `mix.exs`, the README and the root license in a temporary directory and builds the Hex package without the network. It checks that the package has no dependencies and contains the license and `Elixir.lean`. `maint/Elixir/bump-version.sh` writes the release version to `mix.exs`, `version.ex`, the README and the guide.

`make -C langs/Elixir test-publish` uses the unpacked package in new projects. It runs `sync`, `check` and `status`, the model tests of verified-clamp, and rejects a package of another version. Nothing is published.

### First release

A workload identity cannot create a public package. The owner of the package publishes the first release by hand from the tag, in the shell `nix develop .#elixir`.

```sh
git switch --detach vX.Y.Z
maint/Elixir/build-package.sh /tmp/leanfran-hex
cd /tmp/leanfran-hex
unset HEX_OFFLINE
mix hex.user auth
mix hex.publish package
mix hex.user deauth
```

### Later releases

On hex.pm, add a workload identity for GitHub Actions to the package `leanfran` with these values.

| Field | Value |
| --- | --- |
| Repository | `conao3/lean-leanfran` |
| Workflow | `publish.yml` |
| Environment | `hex` |

Create the GitHub environment `hex` and allow deployments from the branch `master`, because `Release` starts `Publish` on `master` with the tag as an input. The job needs `id-token: write` and no secret. It checks out the tag and runs this command.

```sh
nix develop .#elixir -c maint/Elixir/publish.sh
```

`publish.sh` stops when `HEX_API_KEY` or a login of Hex is present, since Hex prefers them to the workload identity. It skips a version that is already on hex.pm. It stops when the package does not exist, and for every answer other than 200 and 404. After `mix hex.publish package --yes`, it asks for the release until hex.pm answers with 200, at most 30 times with 10 seconds between them.

With staged publishing, hex.pm holds a release until an owner approves it, and `mix hex.publish` succeeds before that. The script then fails after its lookups, so that a release without approval does not count as published. Turn the approval off for the package after the first release. The environment `hex` limits who can publish. To keep the approval, set `LEANFRAN_HEX_PUBLISH_CMD='mix hex.publish package --yes --wait'` in the job, and approve the release while the command waits.
