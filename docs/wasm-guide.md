# Experimental WebAssembly target

[leanfran](../README.md) | [C guide](c-guide.md)

Wasm is a build target of LeanC, not another host-language embedding backend.
It uses the C emitter and the C API generated for one public, safe Lean
definition of type `String → String`. It does not use `leanfran.toml` or
implement `sync`, `check` or `status`.

## Build

Use Lean 4.35.0 and a compiler built with that same Lean release. The
`nix develop .#wasm` shell from the leanfran checkout provides Lean,
Emscripten, Node, Python, libuv headers, and a pinned Lean source archive.
Build the compiler with `lake build leanfran` and add that checkout's
`.lake/build/bin` to PATH, or install the `leanfran` package.

From a consuming Lake project with a library module `Foo.Bar`, put this in
`Foo/Bar.lean`:

```lean
namespace Example

def render (text : String) : String := "Lean: " ++ text

end Example
```

From that project root:

```sh
lake env leanfran --lang wasm build --module-name Foo.Bar \
  --roots Example.render --output-dir dist
```

The parent of the output directory must exist. The output directory itself
must not exist; pick a new directory for a rebuild. A failed build does not
publish a partial directory or overwrite existing outputs. Serve or copy
all three generated files together: `engine.mjs`, `runtime.mjs` and
`runtime.wasm`. The latter two files are internal.

Outside Nix, provide Python 3.12+, `emcc` and `em++` with native Wasm exceptions,
`UV_INCLUDE` pointing at the directory containing libuv's `uv.h`, and
`curl` for the first download (or set `LEANFRAN_WASM_LEAN_TARBALL` to the
original pinned GitHub source archive). The build verifies the archive's
SHA-256 digest even when it is supplied locally. Downloads go in
`$XDG_CACHE_HOME/leanfran-wasm`, defaulting to `~/.cache/leanfran-wasm`.
No Wasm tools are needed to build the ordinary compiler or use its C backend.

## Node and browser Worker

Run this as a Node 24+ ES module in the project root:

```javascript
import createEngine from "./dist/engine.mjs";

const { run } = await createEngine();
console.log(run("青葉\u0000🦋"));
```

For a modern browser that supports Wasm exceptions, use a module Worker.
In `worker.mjs` next to the `dist` directory:

```javascript
import createEngine from "./dist/engine.mjs";

let engine;
self.onmessage = async ({ data }) => {
  try {
    const { run } = await (engine ??= createEngine());
    self.postMessage({ text: run(data) });
  } catch (error) {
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
Each call to the async factory initializes a separate instance; reuse the
returned `run(text)` to make synchronous calls. The JS API accepts only
well-formed strings and never parses, serializes, or coerces JSON or numbers.
UTF-8 byte lengths, not NUL terminators, carry ordinary text, large decimal
strings, and embedded NULs in either direction. A bridge failure throws.
After a Wasm trap, discard the instance and create a new one.

## Limitations

- `--roots` takes exactly one explicit name. It must name a public, safe
  definition of type `String → String`; there is no attribute convention.
- C's normal `sorry` and Lean compiler import checks still apply.
  `--allow-lean-import` permits such an import at build time, not running
  the Lean elaborator in the browser. Pure code from Init, Std, Lean.Data
  and Lake-built project dependencies can be linked when all its runtime
  functions are available.
- General IO, tasks, custom FFI, and effectful initializers for reachable
  runtime values are not supported. Unrelated module initializers are not
  run in Wasm. Treat Lake projects as trusted: their build-time Lean
  code can run natively even though the generated Wasm only invokes the
  selected pure export. This is not a sandbox for untrusted Lean source.
- The linker recognizes the output layout and ABI of Lean 4.35.0 only.
  It uses the matching runtime and stage0 C, patches the wasm32 List.nil
  representation and two erased-world IO declarations in the private
  runtime copy, and uses Emscripten without a task manager. Reverify the
  source digest, C layout and differential tests when upgrading Lean.
- This target has 32-bit pointers and a 256 MiB memory ceiling. It does
  not promise native 64-bit `USize` semantics or identical memory limits.

## Checks

```sh
nix develop .#wasm -c make test-wasm
nix develop .#wasm -c make test-wasm-browser CHROMIUM=/path/to/chromium
nix develop .#wasm -c make test-wasm-sample SAMPLE=/path/to/sample
make check BACKENDS=C
make format BACKENDS=C
nix fmt
```

The browser target needs a Chromium binary on PATH or `CHROMIUM`. The
sample target reads DemoBridge sources, manifests, and oracle harnesses
from `sample` at `07bbaa6079cfdf640c5997a22e8248afd415908c` without
using its prebuilt engines. It expects 72 leandantic and 169 schemafits
cases. The test scripts leave working copies under `.claude-dev/wasm/`
for inspection and never change the sample checkout.
