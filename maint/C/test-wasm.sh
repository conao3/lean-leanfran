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
fails 'safe definition of type String' fixture --roots Fixture.Entry.wrong --output-dir rejected
fails 'safe definition of type String' fixture --roots Fixture.Entry.inIO --output-dir rejected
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
fixture --roots Fixture.Entry.listRoundtrip Fixture.Alternate.listRoundtrip Fixture.Extra.label --output-dir first
command_wasm --module-name Fixture.Other --roots checkDocument --output-dir other --allow-lean-import
fails 'reachable IO initializer' fixture --roots Fixture.Entry.listRoundtrip Fixture.Entry.withInitializer --output-dir rejected
test ! -e rejected

# Fail after Lake and Lean generation, but before publishing.
printf 'not a Lean archive\n' >bad.tar.gz
fails 'SHA-256' env LEANFRAN_WASM_LEAN_TARBALL="$work/bad.tar.gz" \
  bash -c 'lake env "$1" --lang wasm build --module-name Fixture.Bridge \
    --roots Fixture.Entry.listRoundtrip --output-dir rejected' sh "$bin"
test ! -e rejected
cp first/runtime.wasm before.wasm
fails 'already exists' fixture --roots Fixture.Entry.listRoundtrip --output-dir first
cmp before.wasm first/runtime.wasm

lake build Fixture.Bridge Fixture.Other
node "$root/maint/C/test-wasm.mjs" "$work" "${1:-}"
