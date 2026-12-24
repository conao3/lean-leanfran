# Dart development

## Layout

- `langs/Dart/LeanDart/Cli.lean` defines the commands and the replacement policy. `Generate.lean` selects roots, `EmitDart.lean` lowers Lean IR and `Marshal.lean` emits the public types and functions. `Marshal/Inspect.lean` reads the Lean types, `Names.lean` has the names that Dart reserves, and `RuntimeExterns.lean` lists the runtime symbols.
- `langs/Dart/LeanDart/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It finds the package through `.dart_tool/package_config.json`, starts `bin/leanfran.dart` and builds the workspace at `.leanfran/dart/workspace`. The generated code goes to `_lean/` beside the source.
- `langs/Dart/lib/` is the package. `leanfran.dart` has the public types, `rt.dart` the runtime of generated code and `testing.dart` the random tests. In `src/`, `rt/` implements the operations of Lean, `codec.dart` converts public values, `json/` reads and writes JSON and schemas, and `embed.dart` checks the freshness of a Lean block.
- `langs/Dart/lib/src/cli/` implements `scan` and `translate`. `lexer.dart` and `scan.dart` read blocks and contracts, `parser.dart` reads the closed subset of Dart, and `models.dart` and `translate.dart` write the Lean models. `lean/LeanDartLib/Dart.lean` defines the operations of a model. The compiler embeds the same file.
- `langs/Dart/LeanDartTest/` supplies the native oracle. `langs/Dart/test/` has the unit tests, `langs/Dart/tests/` the projects of the scripts, `langs/Dart/samples/` the runnable packages and `maint/Dart/` the scripts.

## Conventions

Keep the package free of dependencies, also for development, because the checks run without a network. Keep it and the generated code free of messages of `dart analyze --fatal-infos`.

- Start the scripts directly with `dart <script.dart>`. The subcommands `pub`, `analyze`, `format` and `compile` write below the home directory, so give them `--suppress-analytics` and a temporary `HOME` and `PUB_CACHE`.
- Refer to `dart:core` through the prefix `$c` in generated code. A Lean name can hide every name without a prefix.
- Keep a fixed-width integer in the representation of the runtime, and convert it only at the boundary. An `int` of the VM wraps at 64 bits, and `>>>` is the unsigned shift.
- Never compare two doubles of public values with `==`. Use `Lean.deepEquals`, which equates each NaN and tells `0.0` from `-0.0`.
- Give an exact result or none. A function of `dart:math` that can differ from Lean's C library in the last bit stays out of the runtime.
- The VM guard in `rt/vm_guard.dart` runs before the first call. Do not add a path around it.

Lower a tail call to a loop or to a `TailCall`, so that it needs no stack. Only a uniquely owned object may be updated in place, and constants are persistent. The reference count decides nothing else, since the collector of Dart owns the memory.

`scan` and `translate` never run user code. The parser names what it supports, and everything else makes the function `unextracted`. Extend `maint/Dart/test-closed.sh` with each rule about the names in a file. Isolate the translation of each function, so that an unsupported one affects only its callers. Keep the original Lean body for the random tests and for arguments outside the range of the Dart types.

Keep `generatorVersion` in `Generate.lean` and in `lib/src/version.dart` equal. Raise `translatorVersion` in `version.dart` when the translation of an unchanged function changes. After changing a runtime extern, run `nix develop .#dart -c make -C langs/Dart gen-externs`.

## Testing

Run these commands from the repository root.

```sh
nix develop .#dart -c make -C langs/Dart format
nix develop .#dart -c make -C langs/Dart check
```

After `make -C langs/Dart oracle`, run a script of the part that you change in `nix develop .#dart`.

| Script in `maint/Dart/` | Subject |
| --- | --- |
| `test-diff.sh`, `test-boundaries.sh` | Operations against the native oracle, and public types, JSON, schemas and `IO` |
| `test-depth.sh`, `test-complexity.sh`, `test-determinism.sh` | Stack depth, the time of in-place updates and deterministic output |
| `test-consumer.sh`, `test-bypass.sh` | Generated code under strict analysis options, and code that tries to skip a decider |
| `test-scan.sh`, `test-launch.sh`, `test-freshness.sh` | Literals and source positions of blocks, the search for the package, and stale blocks on the VM and ahead of time |
| `test-model.sh`, `test-closed.sh` | Translated operations against the VM, and the rules of a closed file |
| `test-contracts.sh` | The inputs that make a proof stale, the functions that replace their specs, and the random tests |
| `test-publish.sh`, `test-publish-script.sh` | The package in a new project, `publish.sh` with a local server, and `dispatch-publish.sh` with a stub of `gh` |

The programs run on the VM and compiled ahead of time where the two can differ. `make verify` in `langs/Dart/samples` compares the samples with the Git index. When their generated code changes, run it and commit the result.

Run the commands of the [Dart guide](dart-guide.md) again when the generated code, the messages or the options change.

## Publishing

`maint/Dart/build-package.sh <directory>` collects `pubspec.yaml`, the README, the changelog, `lib/`, `bin/`, `lean/` and a copy of the root license in a new directory outside the repository. It checks that these files exist, that `pubspec.yaml` has no dependencies and no executables, and that the versions agree. `maint/Dart/bump-version.sh X.Y.Z` writes the release version to `pubspec.yaml`, `version.dart`, the changelog, the [README](../langs/Dart/README.md) and the [guide](dart-guide.md).

These checks publish nothing and need no network.

```sh
nix develop .#dart -c maint/Dart/test-publish.sh .lake/build/bin/leanfran
nix develop .#dart -c maint/Dart/test-publish-script.sh
```

`test-publish.sh` runs `dart pub publish --dry-run` against a local server and expects no warnings. It then uses the package in a new project with `sync`, `check` and `status`, runs the program on the VM and ahead of time, and checks that the compiler rejects a package of another version.

### First release

pub.dev accepts an automated release only for a package that exists. The owner publishes the first release by hand from the tag, in the shell `nix develop .#dart`.

```sh
git switch --detach vX.Y.Z
maint/Dart/build-package.sh /tmp/leanfran-pub
cd /tmp/leanfran-pub
dart pub login
dart pub publish
dart pub logout
```

The job `pubdev` of `Publish` fails while the package does not exist, so the release of the first tag stays incomplete. After the publication by hand, run `Publish` again with the same tag. It finds the version on pub.dev and completes the release.

### Later releases

On pub.dev, open the tab Admin of the package `leanfran` and enable publishing from GitHub Actions with these values.

| Field | Value |
| --- | --- |
| Repository | `conao3/lean-leanfran` |
| Tag pattern | `v{{version}}` |
| Events | `workflow_dispatch` |
| Required GitHub Actions environment | `pub.dev` |

Create the GitHub environment `pub.dev` and allow deployments from tags that match `v*`. It needs no secret. If the environment has required reviewers, the job `pubdev` waits for their approval, so raise `LEANFRAN_PUB_WATCH_TRIES` and the timeout of the job to the time that a review can take.

pub.dev accepts the OIDC token of a workflow only when a tag started it. `Release` starts `Publish` on `master` with the tag as an input, so the token of `publish.yml` has the wrong ref. Two workflows solve this:

1. The job `pubdev` of `publish.yml` has the permission `actions: write`. It starts `publish-dart.yml` on the tag and waits for its result.

   ```sh
   TAG=vX.Y.Z GITHUB_REPOSITORY=conao3/lean-leanfran maint/Dart/dispatch-publish.sh
   ```

   `dispatch-publish.sh` reads the run from the answer of the REST API. Without one, it looks for a new run of the workflow on the commit and the tag. It asks for the state of the run every 10 seconds, at most 120 times, and tries again after an error of the API. It succeeds only if the run does.

2. `publish-dart.yml` runs on the tag in the environment `pub.dev`, with the permission `id-token: write`. It checks out the tag and publishes the package. Runs for the same tag wait for each other.

   ```sh
   TAG=vX.Y.Z nix develop .#dart -c maint/Dart/publish.sh
   ```

`publish.sh` compares `TAG` with `pubspec.yaml`, `version.dart` and the changelog. It skips a version that is already on pub.dev. It stops when the package does not exist, and for every answer other than 200 and 404. It then requests an OIDC token for the audience `https://pub.dev`, passes it to `dart pub token add` through the variable `PUB_TOKEN`, and runs `dart pub publish --force` in the collected package. After a failed upload it looks for the version once more, and succeeds if another run published it. At the end it asks for the version until pub.dev has it, at most 30 times with 10 seconds between them.

If the publication fails, start `Publish` again with the same tag. Only these workflows should publish the package.
