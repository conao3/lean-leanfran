#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")/../.." && pwd)
scratch="$root/.claude-dev/wasm"
mkdir -p -- "$scratch"
work=$(mktemp -d "$scratch/test.XXXXXXXX")
bin="$root/.lake/build/bin/leanfran"
cp -R -- "$root/maint/C/wasm-fixture/." "$work/"
cp -- "$root/lean-toolchain" "$work/lean-toolchain"
PYTHONPATH="$root/langs/C/support/wasm" python3 -B "$root/maint/C/test-wasm-link.py"
cd -- "$work"
echo "Wasm test workspace: $work"
# Emscripten locks its cache and adds missing libraries, so it needs a writable copy.
if [[ -n ${LEANFRAN_WASM_EM_CACHE:-} ]]; then
  cp -R -- "$LEANFRAN_WASM_EM_CACHE" "$work/em-cache"
  chmod -R u+w -- "$work/em-cache"
  export EM_CACHE="$work/em-cache"
fi
"$bin" --help | grep -- 'wasm'
"$bin" --lang wasm build --help | grep -- '--roots'
"$bin" --lang c --help | grep -- 'module generate'

command_wasm() { lake env "$bin" --lang wasm build "$@"; }
fixture() { command_wasm --module-name Fixture.Bridge "$@"; }
fails() {
  local message=$1
  shift
  if "$@" >failure.log 2>&1; then
    echo "unexpected success: $*" >&2
    exit 1
  fi
  if ! grep -F -- "$message" failure.log; then
    cat failure.log >&2
    exit 1
  fi
}
fails --roots fixture --output-dir rejected
fails 'space-separated Lean names' fixture --roots 'Fixture.Entry.wrong,Fixture.Entry.inIO' --output-dir rejected
fails "Lake cannot find module 'Missing.Fixture'" command_wasm --module-name Missing.Fixture --roots missing --output-dir rejected
fails 'unsupported Wasm type' fixture --roots Fixture.Entry.wrong --output-dir rejected
fails 'requires explicit parameters' fixture --roots Fixture.Entry.implicitArg --output-dir rejected
fails 'must return a pure Wasm value' fixture --roots Fixture.Entry.inIO --output-dir rejected
fails 'unknown declaration' fixture --roots Fixture.Entry.listRoundtrip Missing.root --output-dir rejected
fails 'duplicate root' fixture --roots Fixture.Entry.listRoundtrip Fixture.Entry.listRoundtrip --output-dir rejected
fails 'custom C extern' fixture --roots Fixture.Entry.listRoundtrip Fixture.Entry.withExtern --output-dir rejected
fails 'Lean compiler import' command_wasm --module-name Fixture.Other --roots checkDocument --output-dir rejected
test ! -e rejected
# A second failing root must reject the entire module.
printf 'import Fixture.Bridge\ndef placeholder (_ : String) : String := by sorry\n' > Fixture/Incomplete.lean
fails 'depends on sorryAx' command_wasm --module-name Fixture.Incomplete \
  --roots Fixture.Entry.listRoundtrip placeholder --output-dir rejected
test ! -e rejected

# A syntactically invalid, unrelated C artifact is not a Lake input.
mkdir -p .lake/build/ir
printf '%s\n' 'this file must not be compiled' >.lake/build/ir/Unrelated.c
fixture --roots Fixture.Entry.listRoundtrip Fixture.Alternate.listRoundtrip Fixture.Extra.label \
  Fixture.Entry.{add,difference,mix,constant,bytes,floats,flag,character,signed,fixed,rounded} --output-dir first
# Sandboxed launchers can inherit a temporary directory outside their namespace.
TMPDIR="$work/missing" command_wasm --module-name Fixture.Other --roots checkDocument --output-dir other --allow-lean-import
for file in first/engine.mjs first/engine.d.mts; do
  head -n 1 "$file" | grep -F "leanfran --lang wasm (generator $("$bin" --lang wasm --generator-version)) from Fixture.Bridge."
done
fails 'output parent is not a directory' fixture --roots Fixture.Entry.add --output-dir missing/rejected
fails 'reachable IO initializer' fixture --roots Fixture.Entry.listRoundtrip Fixture.Entry.withInitializer --output-dir rejected
test ! -e rejected

# Fail after Lake and Lean generation, but before publishing.
printf 'not a Lean archive\n' >bad.tar.gz
fails 'SHA-256' env LEANFRAN_WASM_LEAN_TARBALL="$work/bad.tar.gz" \
  bash -c 'lake env "$1" --lang wasm build --module-name Fixture.Bridge \
    --roots Fixture.Entry.listRoundtrip --output-dir rejected' sh "$bin"
test ! -e rejected
test -z "$(find . -maxdepth 1 -name '.leanfran-*' -print -quit)"
cp -R first snapshot
fails 'SHA-256' env LEANFRAN_WASM_LEAN_TARBALL="$work/bad.tar.gz" \
  bash -c 'lake env "$1" --lang wasm build --module-name Fixture.Bridge \
    --roots Fixture.Entry.listRoundtrip --output-dir first' sh "$bin"
diff -r snapshot first
ln -s "$work/no-such-dir" broken_link
fails 'not a Wasm output directory' fixture --roots Fixture.Entry.listRoundtrip --output-dir broken_link
test -L broken_link

fixture --roots Fixture.Entry.listRoundtrip --output-dir trailing/
printf 'keep me\n' >trailing/notes
fails 'unrecognized file' fixture --roots Fixture.Entry.add --output-dir trailing
grep -Fx 'keep me' trailing/notes
mv trailing/notes notes
for file in engine.mjs engine.d.mts runtime.mjs runtime.wasm; do
  mv "trailing/$file" original
  cp notes "trailing/$file"
  fails 'unrecognized file' fixture --roots Fixture.Entry.add --output-dir trailing
  cmp notes "trailing/$file"
  mv original "trailing/$file"
done
mv trailing/engine.mjs original
ln -s ../original trailing/engine.mjs
fails 'unrecognized file' fixture --roots Fixture.Entry.add --output-dir trailing
test -L trailing/engine.mjs
mv original trailing/engine.mjs

cat >Fixture/Actions.lean <<'LEAN'
def discardText (_ : String) : Unit := ()
def accept (ok : Bool) : IO Unit :=
  if ok then pure () else throw (IO.userError "rejected")
def decimal (_ : ByteArray) (_ : Nat) : Unit := ()
def budget (_ : ByteArray) (_ : String) (_ : String) : Unit := ()
LEAN
command_wasm --module-name Fixture.Actions --roots discardText accept decimal budget --output-dir trailing/
node --input-type=module <<'JS'
import assert from "node:assert/strict";
import create from "./trailing/engine.mjs";
const {run, exports: {accept, decimal, budget}} = await create();
assert.equal(run("hello"), undefined);
assert.equal(accept(true), undefined);
assert.throws(() => accept(false), /rejected/);
assert.equal(accept(true), undefined);

// Leave eight bytes after the header, four slots and the aligned byte array.
const bytes = new Uint8Array(256 * 1024 * 1024 - 8 - 4 * 16 - 8 - 1);
const encode = TextEncoder.prototype.encode;
const encoded = [];
TextEncoder.prototype.encode = function (value) {
  encoded.push(value);
  return encode.call(this, value);
};
try {
  // One fewer slot leaves 24 bytes, including the decimal terminator.
  assert.throws(() => decimal(bytes, 10n ** 23n), RangeError);
  assert.throws(() => budget(bytes, "123456789", "unused"), RangeError);
  assert.deepEqual(encoded, []);
  assert.throws(() => budget(bytes, "夏夏夏", "unused"), RangeError);
  assert.deepEqual(encoded, ["夏夏夏"]);
  assert.throws(() => budget(bytes, "a", "b"), RangeError);
  assert.deepEqual(encoded, ["夏夏夏", "a"]);
} finally {
  TextEncoder.prototype.encode = encode;
}
assert.equal(budget(new Uint8Array(), "a", "b"), undefined);
JS

cat >consumer.mts <<'TS'
import create from "./first/engine.mjs";
import actions from "./trailing/engine.mjs";
const action = await actions();
const pureResult: void = action.run("test");
const ioResult: void = action.exports.accept(true);
const engine = await create();
const text: string = engine.run("test");
const n: bigint = engine.exports["Fixture.Entry.add"](1n, 2n);
const bytes: Uint8Array = engine.exports["Fixture.Entry.bytes"](new Uint8Array(), 255);
// @ts-expect-error Nat is arbitrary precision.
engine.exports["Fixture.Entry.add"](1, 2);
// @ts-expect-error Only the selected definitions are callable.
engine.exports.missing();
TS
tsc --strict --noEmit --module nodenext --target es2022 consumer.mts
stdbuf -oL lake build -v Fixture.Bridge Fixture.Other
node "$root/maint/C/test-wasm.mjs" "$work" "${1:-}"
