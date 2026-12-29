import instantiate from "./runtime.mjs";

const encoder = new TextEncoder();
// A leading U+FEFF is content, not a transport marker.
const decoder = new TextDecoder("utf-8", { fatal: true, ignoreBOM: true });

// Matches the checked wasm32 layout in bridge.c. The first slot is the result.
const header = 8, slot = 16;
const limits = {
  UInt8: [0, 255], UInt16: [0, 65535], UInt32: [0, 4294967295],
  Int8: [-128, 127], Int16: [-32768, 32767], Int32: [-2147483648, 2147483647],
  USize: [0, 4294967295],
};
const formats = {
  Bool: "Uint8", Char: "Uint32", USize: "Uint32",
  UInt8: "Uint8", UInt16: "Uint16", UInt32: "Uint32", UInt64: "BigUint64",
  Int8: "Int8", Int16: "Int16", Int32: "Int32", Int64: "BigInt64",
  Float: "Float64", Float32: "Float32",
};

const memoryLimit = 256 * 1024 * 1024;

function checkedSize(bytes, remaining) {
  const aligned = 8 * Math.ceil(bytes / 8);
  if (aligned > remaining) throw new RangeError("Lean Wasm input exceeds the memory limit");
  return aligned;
}

function prepare(type, value, where, remaining) {
  // Validate before allocating anything in the instance. Keep the bytes of
  // variable-length values until we know the total size of the call.
  switch (type) {
    case "String":
      if (typeof value !== "string") break;
      // Each UTF-16 code unit contributes at least one UTF-8 byte.
      checkedSize(value.length + 1, remaining);
      if (value.isWellFormed()) return encoder.encode(value);
      break;
    case "Char":
      if (typeof value === "string" && value.isWellFormed() &&
          value.length && value.length === (value.codePointAt(0) > 65535 ? 2 : 1)) {
        return value.codePointAt(0);
      }
      break;
    case "Bool":
      if (typeof value === "boolean") return Number(value);
      break;
    case "Float": case "Float32":
      if (typeof value === "number") return value;
      break;
    case "ByteArray":
      if (value instanceof Uint8Array) return value;
      break;
    case "FloatArray":
      if (value instanceof Float64Array) return value;
      break;
    case "Nat": case "Int": case "UInt64": case "Int64":
      if (typeof value !== "bigint") break;
      if (type === "Nat" && value < 0n ||
          type === "UInt64" && BigInt.asUintN(64, value) !== value ||
          type === "Int64" && BigInt.asIntN(64, value) !== value) {
        throw new RangeError(where + " is outside " + type);
      }
      if (type === "Nat" || type === "Int") {
        const digits = value.toString();
        checkedSize(digits.length + 1, remaining);
        return encoder.encode(digits);
      }
      return value;
    default: {
      if (!Number.isInteger(value)) break;
      const [low, high] = limits[type];
      if (value < low || value > high) throw new RangeError(where + " is outside " + type);
      return value;
    }
  }
  throw new TypeError(where + " expects " + type);
}

function write(view, pos, type, value, data) {
  if (formats[type]) {
    view["set" + formats[type]](pos, value, true);
    return;
  }
  // calloc supplies the trailing NUL on decimal inputs.
  if (type === "Int" || type === "Nat") {
    view.setUint32(pos + 8, data, true);
  } else {
    view.setUint32(pos, data, true);
    view.setUint32(pos + 4, value.length, true);
  }
  if (type === "FloatArray") {
    for (let i = 0; i < value.length; i++) view.setFloat64(data + 8 * i, value[i], true);
  } else {
    new Uint8Array(view.buffer, data, value.byteLength).set(value);
  }
}

function cString(heap, ptr) {
  if (!ptr) return "";
  const end = heap.indexOf(0, ptr);
  if (end < ptr) throw new Error("Invalid Lean Wasm C string");
  return decoder.decode(heap.subarray(ptr, end));
}

function read(heap, pos, type) {
  const view = new DataView(heap.buffer);
  if (formats[type]) {
    const value = view["get" + formats[type]](pos, true);
    if (type === "Bool") return Boolean(value);
    if (type === "Char") return String.fromCodePoint(value);
    return value;
  }
  if (type === "Nat" || type === "Int") {
    const digits = view.getUint32(pos + 8, true);
    if (digits) return BigInt(cString(heap, digits));
    return type === "Nat" ? view.getBigUint64(pos, true) : view.getBigInt64(pos, true);
  }
  const ptr = view.getUint32(pos, true);
  const length = view.getUint32(pos + 4, true);
  const size = type === "FloatArray" ? length * 8 : length;
  if ((!ptr && size) || size > heap.length - ptr) throw new Error("Invalid Lean Wasm span");
  if (type === "String") return decoder.decode(heap.subarray(ptr, ptr + size));
  if (type === "ByteArray") return heap.slice(ptr, ptr + size);
  const output = new Float64Array(length);
  for (let i = 0; i < length; i++) output[i] = view.getFloat64(ptr + 8 * i, true);
  return output;
}

export default async function createEngine() {
  const wasm = await instantiate();
  wasm._lfw_init();
  let broken = false;

  function call(fn, ...args) {
    try {
      return fn(...args);
    } catch (error) {
      broken = true;
      throw new Error("Lean Wasm execution trapped", { cause: error });
    }
  }

  const exports = Object.create(null);
  signatures.forEach(([name, types, result], index) => {
    exports[name] = (...args) => {
      if (broken) throw new Error("Lean Wasm instance is unusable after a trap");
      if (args.length !== types.length) throw new TypeError(name + " expects " + types.length + " arguments");
      const start = header + (types.length + 1) * slot;
      let size = checkedSize(start, memoryLimit);
      const inputs = args.map((arg, i) => {
        const type = types[i];
        const remaining = memoryLimit - size;
        const value = prepare(type, arg, name + " argument " + (i + 1), remaining);
        const offset = size;
        if (!formats[type]) {
          const terminator = type === "String" || type === "Nat" || type === "Int" ? 1 : 0;
          size += checkedSize(value.byteLength + terminator, remaining);
        }
        return { type, value, offset };
      });
      const frame = call(wasm._lfw_new, size);
      if (!frame) throw new Error("Could not allocate Lean Wasm call");
      try {
        const view = new DataView(wasm.HEAPU8.buffer);
        const out = frame + header;
        inputs.forEach(({ type, value, offset }, i) => {
          write(view, out + (i + 1) * slot, type, value, frame + offset);
        });
        const status = call(wasm._lfw_run, index, frame);
        if (status !== 0) {
          const ptr = call(wasm._lfw_err_ptr, frame);
          throw new Error(cString(wasm.HEAPU8, ptr) || ("Lean Wasm failed with status " + status));
        }
        if (result === "Unit") return undefined;
        // Lean allocations can grow memory and detach the old view.
        return read(wasm.HEAPU8, out, result);
      } finally {
        if (!broken) call(wasm._lfw_delete, index, frame);
      }
    };
  });
  return Object.freeze({ run: exports[signatures[0][0]], exports: Object.freeze(exports) });
}
