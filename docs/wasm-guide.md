# WebAssembly target

[leanfran](../README.md) | [C guide](c-guide.md)

Compile one or more public Lean definitions into a WebAssembly module.
Call the functions directly from JavaScript or TypeScript in Node, a
browser, or a module Worker. The generated bindings validate the arguments
and copy the results out of Wasm before returning.

## Build

Use a Lake library on Lean 4.37.1. The Nix command below provides the
compiler, Emscripten, Python, and the matching wasm32 runtime. The first
build prepares the runtime and indexes the standard library. Nix reuses
both across builds and projects with the same inputs.

From a consuming Lake project with a library module `Foo.Bar`, put this in
`Foo/Bar.lean`:

```lean
namespace Example

def render (text : String) : String := "Lean: " ++ text

def mirror (text : String) : String := String.ofList text.toList.reverse

def add (a b : Nat) : Nat := a + b

def append (data : ByteArray) (byte : UInt8) : ByteArray := data.push byte

def discardText (_ : String) : Unit := ()

def finish : IO Unit := pure ()

end Example
```

Run this from the project root. No `@[export]` annotation or separate
`lake build` is required.

```sh
nix run github:conao3/lean-leanfran#wasm -- build --module-name Foo.Bar \
  --roots Example.render Example.mirror Example.add Example.append \
    Example.discardText Example.finish --output-dir dist
```

To use a local checkout, replace `github:conao3/lean-leanfran` with
the absolute path to the checkout. With `leanfran` and the build tools
already on PATH, the equivalent command is

```sh
lake env leanfran --lang wasm build --module-name Foo.Bar \
  --roots Example.render Example.mirror Example.add Example.append \
    Example.discardText Example.finish --output-dir dist
```

The parent of the output directory must exist. Use a new directory or
reuse an intact output from generator 3 or later. The builder checks the
four filenames and a checksum in `engine.d.mts` covering all four files.
Extra files, edits, symbolic links and older unsigned outputs prevent
replacement. Choose a new path in those cases. After linking succeeds,
the builder atomically exchanges directories on Linux or macOS when the
filesystem supports it. If the exchange fails, the old build stays in place.

Keep the runtime files
`engine.mjs`, `runtime.mjs` and `runtime.wasm` together. TypeScript also
uses the generated `engine.d.mts` alongside `engine.mjs`. Import only
`engine.mjs`. The runtime files and the in-memory ABI are private.

Use a matching compiler and Lean installation for each project. If you
switch between Nix and an official Lean toolchain, rebuild Lake artifacts
with the selected toolchain. They may use different `.olean` formats even
at the same version.

For development, run `nix develop .#wasm` in the leanfran checkout,
run `lake build leanfran`, and add `$PWD/.lake/build/bin` to PATH
before changing to the consuming project.

Outside Nix, provide Python 3.12+, `emcc` and `em++` with native Wasm exceptions,
`UV_INCLUDE` pointing at the directory containing libuv's `uv.h`, and
`curl` for the first download (or set `LEANFRAN_WASM_LEAN_TARBALL` to the
original pinned GitHub source archive). The build verifies the archive's
SHA-256 digest even when it is supplied locally. Downloads go in
`$XDG_CACHE_HOME/leanfran-wasm`, defaulting to `~/.cache/leanfran-wasm`.
A build from an archive prepares the runtime in a temporary directory.
An explicit `LEANFRAN_WASM_LEAN_TARBALL` takes precedence over the Nix
runtime. Ordinary compiler and C builds need no Wasm tools.

## Using the bindings

Run this as a Node 24+ ES module in the project root:

```javascript
import createEngine from "./dist/engine.mjs";

const engine = await createEngine();
console.log(engine.run("青葉\u0000🦋"));
console.log(engine.exports["Example.mirror"]("abc")); // cba
console.log(engine.exports["Example.add"](9007199254740993n, 1n)); // 9007199254740994n
console.log(engine.exports["Example.append"](Uint8Array.of(0, 42), 255));
engine.exports["Example.discardText"]("text"); // undefined
engine.exports["Example.finish"](); // undefined
```

The first name in `--roots` selects `engine.run`. The read-only
`engine.exports` object exposes every selected function by its full Lean
name, including the first. Functions share their instance's runtime and
initialized constants. Use `engine.run(...args)` with the first definition's
signature, or call `engine.run()` for a constant. Calls are synchronous.

| Lean parameter or result | JavaScript / TypeScript | Contract |
| --- | --- | --- |
| `Bool` | `boolean` | Only `true` and `false` |
| `String`, `Char` | `string` | Well-formed Unicode, exactly one scalar for `Char` |
| `Nat`, `Int` | `bigint` | Arbitrary precision within available memory, nonnegative for `Nat` |
| `UInt64`, `Int64` | `bigint` | Unsigned or signed 64-bit range |
| `UInt8`, `UInt16`, `UInt32`, `USize`, `Int8`, `Int16`, `Int32` | `number` | Integer in range, `USize` is unsigned 32-bit |
| `Float`, `Float32` | `number` | IEEE 754 double or single precision |
| `ByteArray`, `FloatArray` | `Uint8Array`, `Float64Array` | Copied on input and output |
| `Unit`, `IO Unit` (results only) | `void` | Returns `undefined` synchronously on success |

Pass the exact argument count. Wrong types, unpaired UTF-16 surrogates,
and wrong arity throw `TypeError`. Out-of-range integers throw `RangeError`.
A rejected argument leaves the instance usable. Strings preserve embedded
NULs and leading U+FEFF. The bindings never parse JSON or convert `bigint`
through a JavaScript `number`.

## Browser Worker

For a modern browser that supports Wasm exceptions, use a module Worker.
Register the handler before awaiting instantiation so the first message
can arrive while Wasm is loading.
In `worker.mjs` next to the `dist` directory:

```javascript
import createEngine from "./dist/engine.mjs";

let engine;
self.onmessage = async ({ data }) => {
  try {
    const { run } = await (engine ??= createEngine());
    self.postMessage({ text: run(data) });
  } catch (error) {
    engine = undefined;
    self.postMessage({ error: error instanceof Error ? error.message : String(error) });
  }
};
```

From a module script in an HTML page in that same directory:

```javascript
const worker = new Worker("./worker.mjs", { type: "module" });
worker.onmessage = ({ data }) => console.log(data);
worker.postMessage("青葉\u0000🦋");
```

Serve the directory over HTTP, with `application/wasm` for the `.wasm` file.
Each call to the async factory initializes a separate instance. The same
module also runs on the browser main thread. Use a Worker for expensive
computations to keep the page responsive. After a Wasm trap the instance
rejects further calls. Create a new instance to continue.

## Supported builds

- Pass unique, space-separated public names to `--roots`. Each must be a
  safe definition with explicit parameters and a result from the
  table above. A single unsupported root fails the entire build. For data
  structures outside the table, expose a Lean function that accepts and
  returns strings or byte arrays.
- Wasm is a build target of LeanC. It has no `leanfran.toml`, `sync`,
  `check`, or `status` commands.
- C's normal `sorry` and Lean compiler import checks still apply.
  `--allow-lean-import` permits a compiler import at build time. The Lean
  elaborator stays outside Wasm. Pure code from Init, Std, Lean.Data
  and Lake-built project dependencies can be linked when all its runtime
  functions are available.
- `IO Unit` allows actions such as `pure ()` that need no unsupported
  runtime functions. An IO error throws a JavaScript error.
  General IO, tasks, custom FFI, and effectful initializers for reachable
  runtime values are not supported. Unrelated module initializers are not
  run in Wasm. Treat Lake projects as trusted: their build-time Lean
  code can run natively even though the generated Wasm only invokes the
  selected exports.
- The linker recognizes the output layout and ABI of Lean 4.37.1 only.
  It uses the matching runtime and stage0 C, patches the wasm32 List.nil
  representation and two erased-world IO declarations in the private
  runtime copy, and uses Emscripten without a task manager. Reverify the
  source digest, C layout and differential tests when upgrading Lean.
- This target has 32-bit pointers and a 256 MiB memory ceiling. It does
  not encode later arguments once the call frame exceeds this limit.
  The check counts the header, slots, terminators and 8-byte padding.
  Strings are checked by UTF-16 length before encoding and by actual UTF-8
  size afterwards. A frame within the limit still needs space for the
  runtime and intermediate values. This target does not promise
  native 64-bit `USize` semantics or identical memory limits.

## How it links

Lake provides the C files for the requested module and its imports.
LeanC validates the exports, checks dependencies and emits wrappers for
the same scalar and array ABI used by native C clients. The Wasm linker
starts at all selected exports and the runtime support functions. It resolves file-local names
within their own C files and uses the standard library index to load
additional providers on demand. It follows calls to find the eager values
needed by each initializer and sorts those values in dependency order.
Recursive functions are allowed. A cycle between eager values fails the
build. The instance initializes these values once before the first call.

## Checks

```sh
nix develop .#wasm -c make test-wasm
nix develop .#wasm -c make test-wasm-browser CHROMIUM=/path/to/chromium
nix develop .#wasm -c make test-wasm-sample SAMPLE=/path/to/sample
make check BACKENDS=C
make format BACKENDS=C
nix fmt
```

The Linux C integration and release jobs run `test-wasm-browser`. It checks
the linker, type-checks a consumer with `tsc`, and compares Node, Node
Worker and browser Worker output against Lean. It also exercises a browser
main thread, multiple instances, memory growth and rejected builds.
The Nix toolchain pairs Emscripten 6.0.9 with Binaryen 132. Verify the
pair when updating nixpkgs.

The browser target needs a Chromium binary on PATH or `CHROMIUM`. The
sample target reads DemoBridge sources, manifests, and oracle harnesses
from `sample` at `508b53fa6708603e7565424db19edcba9c267ee5` without
using its prebuilt engines. It expects 72 leandantic and 169 leanpact
cases. The test scripts leave working copies under `.claude-dev/wasm/`
for inspection and never change the sample checkout.
