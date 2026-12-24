# C

[leanfran](https://github.com/conao3/lean-leanfran/blob/master/README.md) for C: embed Lean 4 blocks in C comments, generate a C11 API backed by Lean's C emitter, link via pkg-config, Make, or CMake, and verify C functions against Lean specifications.

## Install

Install the prebuilt `leanfran` compiler (Linux and macOS):

```sh
curl -fsSL https://github.com/conao3/lean-leanfran/releases/latest/download/install.sh | sh
```

Or install with Nix (`nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'`), or build from a release tag clone with `lake build leanfran`. Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`, and a C11 compiler. The freshness check of a build runs `sha256sum` (`shasum` on macOS). Projects using `LF_STRUCT` or `LF_MODEL` also require `clang` on `PATH`.

## First Lean block

Put a Lean block and a verified C function in `src/clamp.c`:

```c
/* leanfran:lean clamp
def spec (lo hi x : Int32) : Int32 :=
  if x < lo then lo else if x > hi then hi else x
def ordered (lo hi _x : Int32) : Bool := lo ≤ hi
*/
#include "leanfran.h"

LF_MODEL("refines=spec", "requires=ordered")
int32_t clamp(int32_t lo, int32_t hi, int32_t x) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}
```

List the sources in the project file `leanfran.toml`:

```toml
[embed.c]
sources = ["src/*.c"]
```

Generate the C library, run model tests, and check proof obligations:

```console
$ leanfran --lang c sync
$ leanfran --lang c check --require proved
$ cc -std=c11 src/clamp.c src/main.c $(pkg-config --cflags --libs leanfran/leanfran.pc) -o demo
```

Commit `leanfran.manifest.json`, `leanfran.lock`, and `.leanfran/.gitignore` at the project root (keep the generated C output directory and `.leanfran/c/workspace` out of git because link settings hold absolute paths). Run `leanfran --lang c status` in CI without Lean.

## Next steps

- [Full C guide](https://github.com/conao3/lean-leanfran/blob/master/docs/c-guide.md): Lean blocks, public types, ownership, linking, verification, commands, configuration and limits, including the [C proof scope](https://github.com/conao3/lean-leanfran/blob/master/docs/c-guide.md#c-subset-and-proof-scope).
- [Samples](https://github.com/conao3/lean-leanfran/tree/master/langs/C/samples), including [verified-clamp](https://github.com/conao3/lean-leanfran/tree/master/langs/C/samples/verified-clamp) and [pricing](https://github.com/conao3/lean-leanfran/tree/master/langs/C/samples/pricing).
- [Development](https://github.com/conao3/lean-leanfran/blob/master/CONTRIBUTING.md) and [implementation notes](https://github.com/conao3/lean-leanfran/blob/master/docs/c-development.md).
