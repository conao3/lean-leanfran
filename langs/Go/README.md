# Go

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for Go: embed Lean 4 blocks in Go packages, generate zero-allocation 2-word `rt.V` runtime code with reference-counted in-place array updates, and verify Go functions against Lean specifications.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`). Go 1.26 or later and Lean 4.35.0 (`lean` and `lake`) on `PATH` are required for generation. Add the Go module and module tool matching the compiler release:

```sh
go get github.com/conao3/leanfran-go
go get -tool github.com/conao3/leanfran-go/cmd/leanfran-go
```

## First Lean block

Put a Lean block and a verified Go function in `clamp.go`:

```go
package clamp

import "github.com/conao3/leanfran-go"

var _ = leanfran.Lean(`
def clampSpec (x lo hi : Int64) : Int64 := max lo (min hi x)
def ordered (_x lo hi : Int64) : Bool := decide (lo ≤ hi)
def inRange (_x lo hi r : Int64) : Bool := decide (lo ≤ r) && decide (r ≤ hi)
`)

//leanfran:model refines=clampSpec requires=ordered ensures=in_range:inRange
func Clamp(x, lo, hi int64) int64 {
	if x < lo {
		return lo
	}
	if x > hi {
		return hi
	}
	return x
}
```

Generate the Go code and model tests, then check proof obligations:

```sh
leanfran --lang go sync
go test ./...
leanfran --lang go check --require proved
```

Commit the generated Go files, `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` (the workspace lives in `.leanfran/go/workspace`). After `sync`, the package builds and runs with Go alone. Configure packages and dependencies in the project file `leanfran.toml`, and run `leanfran --lang go status` in CI without Lean.

## Next steps

- [Full Go guide](https://github.com/conao3/lean-leanfran/blob/master/docs/go-guide.md): Go models, generated types and functions, JSON Schema, handles, verification, commands, configuration and limits.
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples), including [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/verified-clamp) and [embed-range](https://github.com/conao3/lean-leanfran/tree/master/langs/Go/samples/embed-range).
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/go-development.md).
