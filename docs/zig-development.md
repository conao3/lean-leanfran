# Zig development

## Layout

- `langs/Zig/build.zig` and `langs/Zig/build.zig.zon` define the package without dependencies. It has the modules `leanfran` and `leanfran_testing`, the program `leanfran-zig` and the function `setup`, which the `build.zig` of a user calls.
- `langs/Zig/LeanZig/` is the compiler side. `Cli.lean` defines the commands and the replacement policy, `Generate.lean` selects roots and writes the file of a module, and `EmitZig.lean` lowers Lean IR. `Marshal/Inspect.lean` reads the Lean types, and `Marshal.lean` emits the public API and the bridges to host functions. `RuntimeExterns.lean` and `Reserved.lean` are generated lists.
- `langs/Zig/LeanZig/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It finds or builds `leanfran-zig`, supplies the workspace at `.leanfran/zig/workspace` and writes the random tests. The generated code goes to `_lean/` beside the source of the Lean block.
- `langs/Zig/cli/` implements `scan`, `translate` and `guard` of `leanfran-zig` with `std.zig.Ast`. `blocks.zig` reads the Lean blocks, `models.zig` the marks and `translate.zig` writes the models.
- `langs/Zig/src/rt/` is the runtime of the generated code. `heap.zig` has the reference counts, the stack limit, the trampoline and the constants, and the other files the functions of Lean's C runtime under their C names. `marshal.zig`, `json.zig` and `schema.zig` in `langs/Zig/src/` convert public values, and `testing.zig` is `leanfran_testing`.
- `langs/Zig/src/lean/LeanZigLib/Zig.lean` defines the operations of a model.
- `langs/Zig/LeanZigTest/` supplies the native oracle, `langs/Zig/tests/` the Zig tests, `langs/Zig/samples/` the runnable examples and `maint/Zig/` the scripts.

## Conventions

Format handwritten Zig with `make -C langs/Zig format`. Generated files keep the layout of the emitter. Line 1 is the header with the generator and the module, line 2 is `// zig fmt: off`, and line 3 of the code of a Lean block is `// leanfran:key` with the hash of the block.

Follow the ownership of Lean's C runtime for each parameter. Every object belongs to the heap of its call, so a function that fails leaves its objects to `Heap.deinit`. Update an object in place only when its reference count is 1. The build option `-Dleanfran_rc_check=true` checks that no object is left after a call that returns normally. Free objects without recursion, and call `checkStack` in every function that can recurse.

Allocate a value that outlives the call through the persistent heap, never with the `gpa` of the call. Take time, files and streams from the `std.Io` of `IoCall`.

`scan` and `translate` read the syntax tree and never run user code. Reject an expression when its type does not follow from the syntax. Isolate each obligation, so that an unsupported function only affects its callers, and keep the original Lean body as `_spec_<name>` for the random tests.

Keep `generatorVersion` in `Generate.lean` and `generator_version` in `src/version.zig` equal. Raise `translator_version` in `cli/models.zig` when the translation of an unchanged function changes, and after an update of Zig that changes the meaning of an operation or the syntax tree. Run `make -C langs/Zig gen-externs` after a change of the runtime functions, and `make -C langs/Zig gen-reserved` after an update of Zig. `check` compares both lists.

## Testing

Run these commands from the repository root.

```sh
make format BACKENDS=Zig
make check BACKENDS=Zig
```

Extend the script of the part that you change. Run `make build BACKENDS=Zig` first, then the script in `nix develop .#zig`.

| Script in `maint/Zig/` | Subject |
| --- | --- |
| `test-diff.sh`, `test-io.sh` | Generated code and `IO` against Lean's C backend |
| `test-determinism.sh`, `test-limits.sh` | Equal output of two runs, and the definitions that the generator rejects |
| `test-boundaries.sh`, `test-json.sh` | Public types, invalid values, JSON and the JSON Schemas of the three dialects |
| `test-depth.sh`, `test-complexity.sh` | Tail calls, the stack limit and updates in place |
| `test-testing.sh` | `leanfran_testing` and `setup` in Debug and ReleaseSafe |
| `test-scan.sh`, `test-launch.sh` | `scan`, `translate` and `guard`, and the search for `leanfran-zig` |
| `test-model.sh` | The operations and the translation against the same expressions in Zig, including traps. `check-verify` runs it only on Linux |
| `test-contracts.sh` | The changes that make a proof stale, and the messages for rejected functions |
| `csimp.sh` | The Zig project of `maint/test-csimp.sh`, which compares the replaced definitions with the original Lean body |
| `test-publish.sh` | The mirror, `zig build test` in its snapshot, the package hash and a project that uses the archive |

`make -C langs/Zig cli` writes `langs/Zig/test-out/leanfran-zig` and compiles again only after a change of its sources or of Zig. The checks keep the package cache in `langs/Zig/test-out/zig-global-cache` unless `ZIG_GLOBAL_CACHE_DIR` is set.

Pull request and push CI runs the Zig checks on Linux. `CI (macOS)` runs `nix develop .#zig -c make -C langs/Zig check` on macOS arm64 weekly and on manual dispatch. When the generated code changes, run `make -C langs/Zig/samples verify` and commit the result. Run the commands of the [Zig guide](zig-guide.md) again when the generated code, the messages or the options change.

## Publishing

Zig fetches the package from the read-only mirror [conao3/leanfran-zig](https://github.com/conao3/leanfran-zig) by its tag `vX.Y.Z`. Make changes in this repository. The snapshot has `build.zig`, `build.zig.zon`, `src/` and `cli/` of `langs/Zig/`, a copy of the `LICENSE` of the repository root, and a README made from `langs/Zig/README.md`. The package hash covers the `.paths` of `build.zig.zon`, which leave out the README.

`maint/Zig/bump-version.sh` writes the release version to `build.zig.zon`, `src/version.zig`, the [README](../langs/Zig/README.md) and the [guide](zig-guide.md). It keeps the `.fingerprint` of `build.zig.zon`, which identifies the package. Do not write a package hash in the documents, because each release has another one.

The Zig job in `Publish` uses the environment `zig-mirror` and its secret `ZIG_MIRROR_DEPLOY_KEY`, a deploy key of the mirror with write access. `mirror-snapshot.sh` compares the tag with the versions of the compiler and the package and builds `leanfran-zig` from the snapshot. `mirror-push.sh` pushes `master` and the tag atomically. The job then fetches the tag from GitHub and compares its package hash with that of the snapshot. A retry accepts an existing tag only when its tree matches the snapshot.

### First release

Before the first release, create the public repository `conao3/leanfran-zig`. It can be empty, because `mirror-push.sh` creates the first commit when the mirror has no `master` branch. Register a deploy key with write access in that repository. In `conao3/lean-leanfran`, create the GitHub environment `zig-mirror` and add the secret `ZIG_MIRROR_DEPLOY_KEY` with the private key. `Publish` runs on `master` and checks out the tag, so allow deployments to the environment from the branch that starts `Publish`.

`Release` checks that the mirror repository is reachable before it creates the tag, and `Publish` checks the same before it publishes any registry. The checks do not test the write access of the deploy key, so confirm the push with the local mirror test below.

To test without publishing, run these commands from the repository root.

```sh
make build BACKENDS=Zig
nix develop .#zig -c maint/Zig/test-publish.sh
```

The test runs `zig build test` in the snapshot, which has no `tests/` and runs the tests in `src/` and `cli/` only. It pushes to a local bare repository and checks both retry cases. It fetches the archive of the tag, installs it by URL and hash in a copy of the verified clamp sample, builds `leanfran-zig` from the package, checks the proof and runs the program. `check-cli` runs the same test.
