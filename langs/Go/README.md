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

## Next steps

- [Full Go guide](https://github.com/conao3/lean-leanfran/blob/master/docs/go-guide.md): Go models, generated types and functions, JSON Schema, handles, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples), such as the [range sample](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/embed-range) with a Lean structure, a theorem, and a Go caller.
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/go-development.md).
