# Swift development

## Layout

- `langs/Swift/Package.swift` defines three SwiftPM products without external dependencies. `langs/Swift/Sources/Leanfran/` contains the runtime, JSON codecs, validation and Lean block freshness checks. `langs/Swift/Sources/LeanfranTesting/` supplies seeded model tests. `langs/Swift/Sources/LeanfranCLI/` implements `scan` and `translate`.
- `langs/Swift/LeanSwift/Generate.lean` selects roots, `langs/Swift/LeanSwift/EmitSwift.lean` lowers Lean IR and `langs/Swift/LeanSwift/Marshal.lean` emits the public API and replacement bridges.
- `langs/Swift/LeanSwift/Embed.lean` connects the project file `leanfran.toml` to the shared compiler. It builds the workspace at `.leanfran/swift/workspace` and writes generated code under `_Lean/` beside the source. `langs/Swift/Sources/Leanfran/lean/LeanSwiftLib/Swift.lean` defines operations for each translated model.

## Conventions

Keep public values `Sendable` under Swift 6 strict concurrency. Preserve the distinction between nested optionals in Swift and JSON. Respect Lean ownership when changing `langs/Swift/Sources/Leanfran/RT/`. Only uniquely owned buffers may be updated in place. Regenerate the extern list with `make -C langs/Swift gen-externs` after changing runtime symbols.

Scan literals and translate pure functions without executing user code. Isolate each obligation so an unsupported helper only affects callers. Preserve the original Lean body for random tests and range fallback when replacing proved specs. Keep the compiler and package generator versions in sync.

## Testing

Run these commands from the repository root.

```sh
make format BACKENDS=Swift
make check BACKENDS=Swift
```

The suite compares generated Swift with the C oracle in `langs/Swift/LeanSwiftTest/`, checks stack use, complexity, deterministic output, JSON Schema and boundary errors, and runs `langs/Swift/samples/`. Extend `maint/Swift/test-model.sh` and `maint/Swift/test-contracts.sh` when changing translation or proofs. Raise `translatorVersion` in `Translate.swift` when the translation of an unchanged function changes or is rejected, so that `status` reports its proofs as `stale`, and run `make verify` in `langs/Swift/samples`. After building, rerun the verification checks with `nix develop .#swift -c make -C langs/Swift check-verify`. Pull request and push CI runs the Swift checks on Linux; `CI (macOS)` runs `nix develop .#swift -c make -C langs/Swift check` on macOS arm64 weekly and on manual dispatch. Keep the scripts in `maint/Swift/` to commands that GNU and BSD tools share. `Package.swift` declares no `platforms`, so `Sources/` and `Tests/` use only APIs of the default macOS 10.13 deployment target: POSIX descriptors instead of `FileHandle.read(upToCount:)`, `write(contentsOf:)` and `close()`, the UTF-8 helpers in `RT/UTF8.swift` instead of `Unicode.Scalar.utf8` and `String(validating:as:)`, and Dispatch instead of Swift concurrency. A forked model test child writes its result with POSIX calls only, because Foundation can abort after `fork` on macOS.

## Publishing

SwiftPM resolves `vX.Y.Z` as `X.Y.Z` from the read-only [conao3/leanfran-swift](https://github.com/conao3/leanfran-swift) mirror. Make changes in this repository. The mirror snapshot contains `langs/Swift/Package.swift`, `langs/Swift/Sources/` and `langs/Swift/README.md` at its root alongside `LICENSE`. Match the tag to the compiler and runtime versions.

The Swift job in `Publish` uses the `swift-mirror` environment and its `SWIFT_MIRROR_DEPLOY_KEY` secret. It builds the snapshot, pushes `master` and the tag atomically, then verifies that SwiftPM resolves the exact version from GitHub. A retry accepts an existing tag only when its tree matches the snapshot.

To test without publishing, run these commands from the repository root.

```sh
make build BACKENDS=Swift
nix develop .#swift -c maint/Swift/test-publish.sh
```

The test publishes to a local bare repository and checks both retry cases. It installs the exact tag in a clean copy of the verified clamp sample, builds the CLI through SwiftPM, checks the proof and runs the generated code and model tests. The same test runs in `check-cli`.
