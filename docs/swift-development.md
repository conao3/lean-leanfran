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

The suite compares generated Swift with the C oracle in `langs/Swift/LeanSwiftTest/`, checks stack use, complexity, deterministic output, JSON Schema and boundary errors, and runs `langs/Swift/samples/`. Extend `maint/Swift/test-model.sh` and `maint/Swift/test-contracts.sh` when changing translation or proofs. After building, rerun the verification checks with `nix develop .#swift -c make -C langs/Swift check-verify`.

## Publishing

SwiftPM resolves `vX.Y.Z` as `X.Y.Z` from the read-only [conao3/leanfran-swift](https://github.com/conao3/leanfran-swift) mirror. Make changes in this repository. The mirror snapshot contains `langs/Swift/Package.swift`, `langs/Swift/Sources/` and `langs/Swift/README.md` at its root alongside `LICENSE`. Match the tag to the compiler and runtime versions.

To test without publishing, enter `nix develop .#swift` at the repository root after `nix build .#leanfran`. Create a local bare repository and install the exact tag from a `file://` URL in a clean copy of the range sample.

```sh
export PATH="$PWD/result/bin:$PATH"
version=$(leanfran --version | awk '{print $2}')
work=$(mktemp -d)
git init -q "$work/package"
cp -R langs/Swift/{Package.swift,Sources,README.md} LICENSE "$work/package/"
git -C "$work/package" add .
git -C "$work/package" -c user.name=Test -c user.email=test@example.org commit -qm snapshot
git -C "$work/package" tag "v$version"
git clone -q --bare "$work/package" "$work/leanfran-swift.git"
mkdir -p "$work/app/Sources/Example"
sample=langs/Swift/samples/embed-range
cp "$sample/Sources/Example/main.swift" "$work/app/Sources/Example/"
cp "$sample/leanfran.toml" "$work/app/"
sed "s|name: \"leanfran-swift\", path: \"../..\"|url: \"file://$work/leanfran-swift.git\", exact: \"$version\"|" \
  "$sample/Package.swift" > "$work/app/Package.swift"
(cd "$work/app" && swift package resolve && leanfran --lang swift sync && swift run Example)
```

Expect `range passed`. Inspect `Package.resolved` in the temporary app to confirm the selected version.
