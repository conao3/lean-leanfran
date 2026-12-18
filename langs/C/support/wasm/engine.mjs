import instantiate from "./runtime.mjs";

const encoder = new TextEncoder();
// A leading U+FEFF is content, not a transport marker.
const decoder = new TextDecoder("utf-8", { fatal: true, ignoreBOM: true });

export default async function createEngine() {
  const wasm = await instantiate();
  wasm._lfw_init();
  let broken = false;

  function decode(pointer, length) {
    const bytes = wasm.HEAPU8;
    if (pointer < 0 || length < 0 || length > bytes.length - pointer) {
      throw new Error("Invalid Lean Wasm string span");
    }
    return decoder.decode(bytes.subarray(pointer, pointer + length));
  }

  function invoke(index, text) {
    if (broken) throw new Error("Lean Wasm instance is unusable after a trap");
    if (typeof text !== "string" || !text.isWellFormed()) {
      throw new TypeError("Expected a string with valid Unicode");
    }
    const input = encoder.encode(text);
    let result = 0;
    let pointer = 0;
    try {
      result = wasm._lfw_new();
      if (!result) throw new Error("Could not allocate Lean Wasm result");
      if (input.length !== 0) {
        pointer = wasm._malloc(input.length);
        if (!pointer) throw new Error("Could not allocate Lean Wasm input");
        wasm.HEAPU8.set(input, pointer);
      }
      let status;
      try {
        status = wasm._lfw_run(index, pointer, input.length, result);
      } catch (error) {
        broken = true;
        throw new Error("Lean Wasm execution trapped", { cause: error });
      }
      if (status !== 0) {
        const message = decode(wasm._lfw_err_ptr(result), wasm._lfw_err_len(result));
        throw new Error(message || ("Lean Wasm failed with status " + status));
      }
      return decode(wasm._lfw_out_ptr(result), wasm._lfw_out_len(result));
    } finally {
      // A trapped runtime may have corrupted its stack or allocator.
      if (!broken) {
        try {
          if (pointer) wasm._free(pointer);
        } finally {
          if (result) wasm._lfw_delete(result);
        }
      }
    }
  }

  const exports = Object.create(null);
  names.forEach((name, index) => {
    exports[name] = text => invoke(index, text);
  });
  return Object.freeze({ run: exports[names[0]], exports: Object.freeze(exports) });
}
