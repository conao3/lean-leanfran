# Swift

Compile a Lean block into Swift and call it from a SwiftPM target. Lean and Lake run at build time.

## Install

Use Swift 6.0 or later, Lean 4.37.1 with Lake and the [leanfran compiler](https://github.com/conao3/lean-leanfran#get-started). Match the SwiftPM dependency to `leanfran --version`. For a published tag, omit the leading `v` in `Package.swift`. This example targets 0.33.0.

```swift
// swift-tools-version: 6.0
import PackageDescription

let package = Package(
  name: "Example",
  dependencies: [.package(url: "https://github.com/conao3/leanfran-swift", exact: "0.33.0")],
  targets: [
    .executableTarget(name: "Example", dependencies: [
      .product(name: "Leanfran", package: "leanfran-swift"),
      .product(name: "LeanfranTesting", package: "leanfran-swift")
    ])
  ])
```

To build from a source checkout, replace the `.package(...)` expression with `.package(name: "leanfran-swift", path: "/absolute/path/to/lean-leanfran/langs/Swift")`. Build the compiler from the same checkout. Omit the `LeanfranTesting` product if you do not run model tests.

## Quick start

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

See [embed-range](../langs/Swift/samples/embed-range) for stale source handling and [verified-clamp](../langs/Swift/samples/verified-clamp) for a proof. [Pricing](../langs/Swift/samples/pricing) and [sum-to](../langs/Swift/samples/sum-to) compile standalone Lake modules.

## Lean blocks

Give `Leanfran.lean` a literal name and a literal Swift string. Raw multiline strings preserve Lean backslashes. Use `uses: ["other"]` for a dependency on another block. The scanner rejects interpolation and dynamic arguments.

`sync` builds the block in the Lake workspace `.leanfran/swift/workspace`. The block name `range_check` becomes `RangeCheck`. Keep public names distinct within the target. An unfinished theorem can leave callable generated code, so run the proof gate separately.

## Types

| Lean | Swift |
| --- | --- |
| `Nat`, `Int` | Arbitrary-precision `LeanNat`, `LeanInt` |
| `UInt8` through `UInt64`, `Int8` through `Int64` | Corresponding fixed-width Swift integers |
| `USize`, `ISize` | `UInt`, `Int` |
| `Float`, `Float32` | `Double`, `Float` |
| `Bool`, `String`, `Char` | `Bool`, `String`, `Unicode.Scalar` |
| `Unit`, `ByteArray` | `LeanUnit`, immutable `LeanBytes` |
| `Array α`, `List α`, `Option α` | `[T]`, `[T]`, `T?` |
| `Prod α β`, `Except ε α` | `LeanPair<A, B>`, `LeanExcept<E, A>` |
| Structures and inductive types | Structs and enums, indirect for recursive cases |

Generated value types conform to `Equatable`, `Hashable` and Swift 6 `Sendable`. Use `try` for embedded calls and constructors that check proof fields. `IO α` returns the value or throws `LeanIOError`. `BaseIO α` and `EIO Empty α` have no Lean error channel. Input validation and block freshness checks can still throw.

### JSON and JSON Schema

Use `try Pricing.LineItem.fromJson(text)` to decode a record and `item.toJson()` to encode it. `ValidationError.path` starts at `$` and identifies invalid fields, including failed deciders. Decoding rejects duplicate keys, malformed Unicode and out-of-range numbers. `LeanBytes` uses padded Base64. For `LeanUnit?`, `nil` encodes as `{}` and `.some(LeanUnit())` as `{"value":null}`. Nested options retain every layer.

`try Pricing.LineItem.jsonSchema()` returns Draft 2020-12. Pass `target: "draft-07"` for Draft 7 or `target: "openapi-3.0"` for OpenAPI 3.0. Schemas expose numeric and length bounds. Keep runtime validation for predicates the schema cannot express.

## Generated code

Lean docstrings (`/-- ... -/`) on public functions and types appear as `///` documentation comments.

SwiftPM compiles `Sources/Example/_Lean/RangeCheck.swift` in the same target as the block. At first use the wrapper checks the source hash when the source file is present and throws `StaleError` if the block changed. Deployed binaries run without the source tree. `LEANFRAN_AUTO_SYNC=1` opts into one sync attempt using `LEANFRAN_CLI` or `leanfran`. The process continues with the Swift code that it was built with and writes `leanfran: regenerated the Lean block <name>; the generated code takes effect when the program is built again` to the standard error, so rebuild to pick up the changed Swift code. A build with the compilation condition `LEANFRAN_NO_FRESHNESS` (`swift build -Xswiftc -DLEANFRAN_NO_FRESHNESS`) leaves the check out of the `Leanfran` module, for a release whose generated code `leanfran --lang swift status` has checked.

The runtime keeps scalars unboxed and reuses uniquely owned buffers. Self tail calls use loops and mutual tail calls use a trampoline. Ordinary recursion can still consume stack space.

## Commands

- `leanfran --lang swift sync` generates Swift files and updates `leanfran.manifest.json`.
- `leanfran --lang swift check` runs sync, checks theorems and model obligations and updates `leanfran.lock`.
- `leanfran --lang swift status --output json` reports saved results and stale inputs without rebuilding the Lean workspace.
- `leanfran generate` builds standalone Lake modules from the project file.

## Configuration

`[embed.swift]` scans `paths` recursively, defaulting to `["."]`. With no project file the compiler looks for `Package.swift`. It builds the `leanfran-swift` product from the package found above the first scan path. Set `LEANFRAN_SWIFT_CLI` to a matching executable to skip that build.

For a standalone module, put this project file beside the Lake package containing `Pricing.lean`. Include the generated file in the `Example` target and link `Leanfran`.

```toml
[[generate]]
lang = "swift"
lake-dir = "."
output-dir = "generated"
path = "Example"
modules = ["Pricing"]
```

See the [generation guide](generate-guide.md#names-and-files) for `as` and `bind`.

## Verifying functions

### Marking a function

Replace `Sources/Example/main.swift` in the quick start with the following code. Keep the `LeanfranTesting` dependency.

```swift
import Leanfran

Leanfran.lean("facts", #"""
  @[noinline] def clamp (x lo hi : Int) : Int :=
    if x < lo then lo else if x > hi then hi else x
  def twice (x : Int) := 2 * clamp x 0 100
  """#)

public enum Pricing {
  // leanfran:model refines=facts.clamp
  public static func clamp(_ x: Int, _ lo: Int, _ hi: Int) -> Int {
    if x < lo { return lo }
    if x > hi { return hi }
    return x
  }
}

let value = try Facts.twice(5)
precondition(value == 10)
precondition(LeanfranModelTests.run())
print("verified clamp passed")
```

Put `// leanfran:model` directly above a public function or a public static function in a struct or enum. `refines=facts.clamp` names the block and its Lean spec. Optionally add `requires=facts.ordered` and ordered clauses such as `ensures=bounded:facts.bounded` after defining those Boolean predicates. A precondition receives the arguments. A postcondition also receives the result last.

### Obligations and proof status

Run `leanfran --lang swift check` to see the missing refinement obligation. The model is the Lean translation of the Swift function and its supported helpers. Prove that it succeeds with the specified result by saving this file as `lean/Proofs/Pricing.lean`.

```lean
import LeanSwiftModels

namespace LeanSwiftModel.Pricing

theorem clamp.proof.refines : clamp.obligation.refines := by
  intro x lo hi
  simp [clamp, _root_.clamp]
  split
  · rfl
  · split <;> rfl

end LeanSwiftModel.Pricing
```

Run `leanfran --lang swift check --require proved` as the proof gate. It requires proved block theorems and obligations. Missing proofs, `sorry`, disallowed axioms and `unextracted` functions fail the gate. An unsupported helper affects its callers. Independent functions can still pass.

After a successful proof, `@[csimp]` can redirect calls inside `twice` to `Pricing.clamp`. Replacement requires an unconditional refinement with at least one argument and a compatible pure signature. Function arguments, IO, BaseIO and types requiring proof deciders cannot be replaced. The bridge converts Lean `Int` to Swift `Int` and Lean `Nat` to `UInt`. Values outside the host range fall back to the original Lean body.

After editing a function, helper or proof, run `sync` to remove stale replacements. Run `check` to enable newly proved replacements and rebuild the Swift target. An existing binary retains the calls it was built with.

### Random tests

Use only trusted projects. The generated `_Lean/LeanfranModelTests.swift` runs host code, including functions the translator rejects. After `sync` or `check`, run the example with a fixed seed.

```sh
LEANFRAN_RUNS=500 LEANFRAN_SEED=1 swift run Example
```

`LeanfranModelTests.run()` defaults to 200 accepted inputs per function with seed 1. It tries boundary values, discards inputs that fail the precondition and fails if more than 100 times the requested count are discarded. It compares results with the original Lean body even after replacement, then checks postconditions in order. Shrinking preserves the failing label, reason and initial run number.

## Limits

Keep models pure. Use explicit parameter types, local bindings, conditionals and supported arithmetic. Swift compares strings by canonical equivalence and Lean by code points, so the translation rejects `==`, `!=`, `<`, `>`, `<=`, `>=` and `switch` on a `String`, a `[String]` or a `String?` with `unsupported comparison of String`: compare the `unicodeScalars` or the `utf8` of the strings. A comparison with `nil` is translated. Checked integer overflow can fail a model, while `&+`, `&-` and `&*` wrap. Recursive helpers and unsupported calls can prevent translation. A proof covers the translated operations under the declared preconditions. It relies on the translator, compiler and runtime preserving their semantics.

Standalone generation skips unsupported public signatures such as higher-order inputs and undecidable proof fields. The runtime implements Lean's externs for fixed-width integers, `Nat`, `Int`, `Float`, `Float32`, arrays, byte arrays and strings with the semantics of Lean's C runtime. Generation stops with the names of any reachable extern outside the list in `langs/Swift/LeanSwift/RuntimeExterns.lean`.
