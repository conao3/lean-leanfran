# Go

Embed Lean definitions and proofs in a Go package. `leanfran --lang go sync` checks the Lean and generates Go functions and types in the same package.

## Install

Install the `leanfran` compiler and add it to your PATH.

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
```

`<version>` is the release of the Go module. Go 1.26 or later, and Lean and Lake from Lean 4.35.0 on your PATH, are required. Add the module and its tool to your application:

```sh
go get github.com/conao3/leanfran-go
go get -tool github.com/conao3/leanfran-go/cmd/leanfran-go
```

Use the Go module from the compiler's release: the compiler runs the module tool's `scan` and `translate` commands and stops with status 255 when the versions differ.

## First Lean block

```go
package arithmetic

import "github.com/conao3/leanfran-go"

var _ = leanfran.Lean(`
def twice (n : Nat) : Nat := n + n

theorem twice_ge (n : Nat) : n ≤ twice n := by
  unfold twice
  omega
`)
```

Run the following from the application module.

```sh
leanfran --lang go sync
```

Go callers can use `value, err := arithmetic.Twice(big.NewInt(21))`. The error reports an invalid `Nat` input. Pure functions whose inputs need no validation return their result directly. Commit the generated Go files and `leanfran.manifest.json` so the application can build with Go alone. `leanfran --lang go status` checks them without Lean or Lake.

### Keep Lean values across calls

Use generated methods such as `arithmetic.Value.NewNat`, `arithmetic.Handle.Twice`, and `arithmetic.Value.ReadNat` to pass an owned Lean value without converting it between calls. Inside a `leanfran.WithValues` callback, use `arithmetic.Handle.In(scope).Twice` and `arithmetic.Value.In(scope).ReadNat`. See [Keep Lean values with `Value[T]`](https://github.com/conao3/lean-leanfran/blob/master/docs/go-guide.md#keep-lean-values-with-valuet) for ownership and scoped calls.

### Verify a Go function

Add `//leanfran:model refines=nibbleSpec ensures=in_range:inRange` to a top-level Go function. Define the executable specifications in a Lean block and prove the generated obligations under `lean/Proofs/`. `check` writes the results to `leanfran.lock`, which you commit.

```sh
leanfran --lang go check --require proved
go test ./...
```

The [nibble sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/verified-nibble) checks a bit mask against a remainder, and the [clamp sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/verified-clamp) checks a clamp against an independently written specification. See [Verifying Go functions](https://github.com/conao3/lean-leanfran/blob/master/docs/go-guide.md#verifying-go-functions) for the directive, proof states, and supported Go syntax.

## Next steps

- [Full Go guide](https://github.com/conao3/lean-leanfran/blob/master/docs/go-guide.md): Go models, generated types and functions, JSON Schema, handles, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples), such as the [range sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/embed-range) with a Lean structure, a theorem, and a Go caller.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/go-development.md).
