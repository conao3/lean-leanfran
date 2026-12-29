#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")/../../langs/C/support/wasm"
node --input-type=module <<'JS'
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";

const signatures = [
  ["pureUnit", ["ByteArray", "String", "String"], "Unit"],
  ["ioUnit", [], "Unit"],
  ["decimal", ["ByteArray", "Nat"], "Unit"],
];
const allocated = [], deleted = [], encoded = [];
globalThis.mock = {
  HEAPU8: new Uint8Array(256),
  _lfw_init() {},
  _lfw_new(size) { allocated.push(size); return 8; },
  _lfw_run(index) { return index === 1 && fail ? 1 : 0; },
  _lfw_err_ptr() { return 0; },
  _lfw_delete(index) { deleted.push(index); },
};
let fail = false;
const source = readFileSync("engine.mjs", "utf8").replace(
  'import instantiate from "./runtime.mjs";',
  'const instantiate = async () => globalThis.mock; const signatures = ' + JSON.stringify(signatures) + ';',
);
const { default: create } = await import("data:text/javascript;base64," + Buffer.from(source).toString("base64"));
const engine = await create();
const encode = TextEncoder.prototype.encode;
TextEncoder.prototype.encode = function (text) {
  encoded.push(text);
  return encode.call(this, text);
};
const limit = 256 * 1024 * 1024;
const bytes = new Uint8Array(limit);
const head = 8 + 4 * 16;
const room = bytes.subarray(0, limit - head - 8);
assert.throws(() => engine.run(bytes, "skip", "skip"), RangeError);
assert.throws(() => engine.run(room, "12345678", "skip"), RangeError);
assert.throws(() => engine.exports.decimal(bytes.subarray(0, limit - 56 - 8), 12345678n), RangeError);
assert.deepEqual(encoded, []);
assert.throws(() => engine.run(room, "青葉山", "skip"), RangeError);
assert.throws(() => engine.run(room, "a", "skip"), RangeError);
assert.deepEqual(encoded, ["青葉山", "a"]);
assert.deepEqual(allocated, []);
assert.equal(engine.run(bytes.subarray(0, 1), "abc", "青葉山"), undefined);
assert.equal(engine.exports.ioUnit(), undefined);
fail = true;
assert.throws(() => engine.exports.ioUnit(), /status 1/);
fail = false;
assert.equal(engine.exports.ioUnit(), undefined);
assert.deepEqual(allocated, [head + 32, 24, 24, 24]);
assert.deepEqual(deleted, [0, 1, 1, 1]);
JS
