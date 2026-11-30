# C

[leanfran](../../README.md) for C: write Lean blocks in C comments, generate a C API for Lean 4 definitions, and verify supported C functions against Lean specifications. The library links with Lean's runtime through pkg-config, Make, or CMake.

## Install

```sh
nix profile install 'github:conao3/lean-leanfran/v<version>#leanfran'
```

`<version>` is a [release](https://github.com/conao3/lean-leanfran/releases). To build from a clone, run `lake build leanfran` at the repository root and add `.lake/build/bin` to your PATH. Generation requires Lean 4.35.0 (`lean` and `lake`) on `PATH`, a C compiler, and `sha256sum` (`shasum` on macOS). Projects that use `LF_STRUCT` or `LF_MODEL` need clang on `PATH`.

## First Lean block

Put this in `main.c`:

```c
/* leanfran:lean arith
def twice (n : UInt64) : UInt64 := n + n

theorem twice_eq (n : UInt64) : twice n = n + n := rfl
*/
#include "arith.h"
#include <inttypes.h>
#include <stdio.h>

int main(void) {
    uint64_t out;
    if (arith_init(NULL) != LF_OK || arith_twice(21, &out, NULL) != LF_OK)
        return 1;
    printf("%" PRIu64 "\n", out);
    return 0;
}
```

and the sources in `leanfran.toml`:

```toml
[embed.c]
sources = ["*.c"]
```

Generate, build, and run:

```console
$ leanfran --lang c sync
leanfran: 1 blocks checked and generated
$ cc -std=c11 main.c $(pkg-config --cflags --libs leanfran/leanfran.pc) -o demo
$ ./demo
42
```

Commit the `leanfran.manifest.json` that `sync` writes and the `leanfran.lock` that `check` writes in the project root. `leanfran --lang c status` reports changed blocks and stale proofs, and `leanfran --lang c check` also translates the C functions marked with `LF_MODEL` to Lean and checks your proofs about the translated definitions.

### Generate from a Lake workspace

Run the following commands from a Lake workspace.

```sh
lake build Pricing.Core
lake env leanfran --lang c module generate --module-name Pricing.Core --roots Pricing.total --output-dir out
lake env leanfran --lang c build --output-dir out
cc main.c $(pkg-config --cflags --libs out/core.pc) -o main
```

`lake env` gives `module generate` the search path of the built modules. `build` uses the Lake workspace of the working directory.

The module must belong to a Lake library. With no `--roots`, the generator selects supported public definitions declared by the module. Pass fully qualified names separated by spaces to select specific definitions. The C prefix defaults to the last component of the module name in snake case. Use `--prefix` to set it explicitly.

Include `core.h` and call `core_init` before calling any generated function. The [guide](../../docs/c-guide.md#commands) describes the checks of the generation, and [how to link the library](../../docs/c-guide.md#link-the-library) with Make, CMake, or as a shared library.

## Next steps

- [Full C guide](../../docs/c-guide.md): Lean blocks, public types, ownership, linking, verification, commands, configuration and limits. The [proof scope](../../docs/c-guide.md#c-subset-and-proof-scope) lists the calling contract that the proofs assume and what they trust.
- [Samples](samples/).
- [Development](../../CONTRIBUTING.md) and [implementation notes](../../docs/c-development.md). Run the C checks from the repository root with `make check BACKENDS=C`.
