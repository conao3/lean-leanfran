#!/usr/bin/env bash
# Loops that change an array, a string or a byte array in place take linear time.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Zig"
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$PWD/test-out/zig-global-cache}
out=$PWD/test-out/complexity
mkdir -p "$out" "$ZIG_GLOBAL_CACHE_DIR"
lake -d ../.. build -q leanfran
lake build -q --wfail LeanZigTest

# generate <module> <file> [<option>...]
generate() {
    lake env ../../.lake/build/bin/leanfran --lang zig module generate \
        --module-name "LeanZigTest.$1" --output-file "$out/$2.zig" "${@:3}" >"$out/$2.json"
}

# build <driver> <generated file> <mode>: writes $out/<driver>-<mode>/bin/<driver>
build() {
    (cd tests/oracle && zig build "-Ddriver=$1" "-Dgenerated=$out/$2.zig" "-Doptimize=$3" -Dleanfran_rc_check=true \
        --cache-dir "$out/cache-$1-$3" --prefix "$out/$1-$3")
}

generate Complexity complexity
build complexity complexity ReleaseSafe
"$out/complexity-ReleaseSafe/bin/complexity"
