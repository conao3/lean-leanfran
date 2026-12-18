# Experimental WebAssembly target

[leanfran](../README.md) | [C guide](c-guide.md)

Build one or more pure Lean functions into a single WebAssembly module for
Node or a browser Worker. Each function accepts a `String` and returns a
`String`. The JavaScript interface preserves UTF-8 text, including embedded
NULs, without converting decimal strings to JavaScript numbers.

## Build

Use a Lake library on Lean 4.35.0. The Nix command below provides the
compiler, Emscripten, Python, and the matching wasm32 runtime. The first
build prepares the runtime and indexes the standard library. Nix reuses
both across builds and projects with the same inputs.

From a consuming Lake project with a library module `Foo.Bar`, put this in
`Foo/Bar.lean`:

```lean
namespace Example

def render (text : String) : String := "Lean: " ++ text

def mirror (text : String) : String := String.ofList text.toList.reverse

end Example
```

Run this from the project root. No `@[export]` annotation or separate
`lake build` is required.

```sh
nix run github:conao3/lean-leanfran#wasm -- build --module-name Foo.Bar \
  --roots Example.render Example.mirror --output-dir dist
```

To use a local checkout, replace `github:conao3/lean-leanfran` with
the absolute path to the checkout. With `leanfran` and the build tools
already on PATH, the equivalent command is

```sh
lake env leanfran --lang wasm build --module-name Foo.Bar \
  --roots Example.render Example.mirror --output-dir dist
```

The parent of the output directory must exist. The output directory itself
must be new. Pick a new directory for a rebuild. A failed build does not
publish a partial directory or overwrite existing outputs. Serve or copy
all three generated files together: `engine.mjs`, `runtime.mjs` and
`runtime.wasm`. The latter two files are internal.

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

## Node and browser Worker

Run this as a Node 24+ ES module in the project root:

```javascript
import createEngine from "./dist/engine.mjs";

const engine = await createEngine();
console.log(engine.run("青葉\u0000🦋"));
console.log(engine.exports["Example.mirror"]("abc")); // cba
```

The first name in `--roots` selects `engine.run`. The read-only
`engine.exports` object exposes every selected function by its full Lean
name, including the first. Functions share their instance's runtime and
initialized constants. With a single root, `engine.run(text)` works as usual.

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
Each call to the async factory initializes a separate instance. Reuse the
returned `run(text)` to make synchronous calls. The JS API accepts only
well-formed strings and never parses, serializes, or coerces JSON or numbers.
The bridge uses explicit byte lengths in both directions. Invalid input,
including unpaired UTF-16 surrogates, raises a `TypeError` before the call.
After a Wasm trap, discard the instance and create a new one.

## Limitations

- Pass unique, space-separated public names to `--roots`. Each must be a
  safe definition of type `String → String`. An unsupported root fails
  the whole build.
- Wasm is a build target of LeanC. It has no `leanfran.toml`, `sync`,
  `check`, or `status` commands.
- C's normal `sorry` and Lean compiler import checks still apply.
  `--allow-lean-import` permits a compiler import at build time. The Lean
  elaborator stays outside Wasm. Pure code from Init, Std, Lean.Data
  and Lake-built project dependencies can be linked when all its runtime
  functions are available.
- General IO, tasks, custom FFI, and effectful initializers for reachable
  runtime values are not supported. Unrelated module initializers are not
  run in Wasm. Treat Lake projects as trusted: their build-time Lean
  code can run natively even though the generated Wasm only invokes the
  selected pure exports.
- The linker recognizes the output layout and ABI of Lean 4.35.0 only.
  It uses the matching runtime and stage0 C, patches the wasm32 List.nil
  representation and two erased-world IO declarations in the private
  runtime copy, and uses Emscripten without a task manager. Reverify the
  source digest, C layout and differential tests when upgrading Lean.
- This target has 32-bit pointers and a 256 MiB memory ceiling. It does
  not promise native 64-bit `USize` semantics or identical memory limits.

## How it links

Lake provides the C files for the requested module and its imports.
LeanC validates the exports, checks dependencies and emits the scalar
wrappers for the C string ABI. The Wasm linker starts at all selected
exports and the runtime support functions. It resolves file-local names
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

The Linux C integration job runs `test-wasm`. It checks the linker,
compares Node and Node Worker output against Lean, and exercises multiple
exports, memory growth and rejected builds.

The browser target needs a Chromium binary on PATH or `CHROMIUM`. The
sample target reads DemoBridge sources, manifests, and oracle harnesses
from `sample` at `07bbaa6079cfdf640c5997a22e8248afd415908c` without
using its prebuilt engines. It expects 72 leandantic and 169 schemafits
cases. The test scripts leave working copies under `.claude-dev/wasm/`
for inspection and never change the sample checkout.
