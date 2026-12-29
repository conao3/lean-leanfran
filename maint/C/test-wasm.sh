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
bash "$root/maint/C/test-wasm-engine.sh"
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
cp first/runtime.wasm before.wasm
printf 'handwritten\n' >first/notes
fails 'already exists' fixture --roots Fixture.Entry.listRoundtrip --output-dir first
grep -Fx handwritten first/notes
mv first/notes notes
cp -R first edited
printf 'handwritten\n' >>edited/runtime.mjs
fails 'already exists' fixture --roots Fixture.Entry.listRoundtrip --output-dir edited
grep -Fx handwritten edited/runtime.mjs
fails 'reachable IO initializer' fixture --roots Fixture.Entry.withInitializer --output-dir first
cmp before.wasm first/runtime.wasm
ln -s "$work/no-such-dir" broken_link
fails 'already exists' fixture --roots Fixture.Entry.listRoundtrip --output-dir broken_link
test -L broken_link
rm broken_link
fixture --roots Fixture.Entry.listRoundtrip --output-dir trailing/
test -f trailing/engine.mjs && test -f trailing/runtime.wasm
cat >Fixture/Units.lean <<'LEAN'
def discardText (_ : String) : Unit := ()
def finish : IO Unit := pure ()
def unitArg (_ : Unit) : Unit := ()
LEAN
units() { command_wasm --module-name Fixture.Units "$@"; }
fails 'unsupported Wasm type' units --roots unitArg --output-dir trailing
units --roots discardText finish --output-dir trailing
node --input-type=module <<'JS'
import assert from "node:assert/strict";
import create from "./trailing/engine.mjs";
const engine = await create();
assert.equal(engine.run("hello"), undefined);
assert.equal(engine.exports.finish(), undefined);
assert.throws(() => engine.run(42), TypeError);
assert.equal(engine.run("again"), undefined);
JS

cat >consumer.mts <<'TS'
import create from "./first/engine.mjs";
import createUnits from "./trailing/engine.mjs";
const units = await createUnits();
const discarded: void = units.run("test");
const finished: void = units.exports.finish();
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
lake build Fixture.Bridge Fixture.Other
node "$root/maint/C/test-wasm.mjs" "$work" "${1:-}"
