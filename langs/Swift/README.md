# Swift

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Swift: compile embedded Lean 4 blocks into SwiftPM targets, validate `Sendable` boundary types and JSON Schema, and verify Swift functions against Lean specifications. Lean and Lake run at build time.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Use Swift 6.0 or later, Lean 4.35.0 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran/blob/master/README.md#get-started). The package builds on Linux and on macOS 10.13 or later, so a consumer `Package.swift` needs no `platforms` setting. Match the SwiftPM dependency to `leanfran --version`. For a published tag, omit the leading `v` in `Package.swift`. This example targets 0.29.0.

```swift
// swift-tools-version: 6.0
import PackageDescription

let package = Package(
  name: "Example",
  dependencies: [.package(url: "https://github.com/conao3/leanfran-swift", exact: "0.29.0")],
  targets: [
    .executableTarget(name: "Example", dependencies: [
      .product(name: "Leanfran", package: "leanfran-swift"),
      .product(name: "LeanfranTesting", package: "leanfran-swift")
    ])
  ])
```

To build from a source checkout, replace the `.package(...)` expression with `.package(name: "leanfran-swift", path: "/absolute/path/to/lean-leanfran/langs/Swift")`. Build the compiler from the same checkout. Omit the `LeanfranTesting` product if you do not run model tests.

## First Lean block

Save the project file `leanfran.toml` next to `Package.swift`.

```toml
[embed.swift]
paths = ["Sources"]
```

Create `Sources/Example/main.swift`.

```swift
import Leanfran

Leanfran.lean("range_check", #"""
  def inRange (n : UInt32) : Bool := n >= 10 && n <= 20
  theorem includesLower : inRange 10 = true := by decide
  """#)

let inside = try RangeCheck.inRange(10)
print(inside)
```

Run these commands from the package root. The program prints `true`.

```sh
leanfran --lang swift sync
swift run Example
leanfran --lang swift check --require proved
```

## Next steps

`sync` builds a Lake workspace in `.leanfran/swift/workspace` and writes generated code to `Sources/Example/_Lean/RangeCheck.swift`. Edit the block and rerun `sync` to change the function.

Follow the [Swift guide](https://github.com/conao3/lean-leanfran/blob/master/docs/swift-guide.md#verifying-functions) to translate a Swift function into a Lean model and prove its refinement obligation. See the [samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Swift/samples) for JSON, standalone generation and verified calls.
