#!/usr/bin/env bash
# Compares generated code with the C backend of Lean in all modes of Zig, and the functions of a host with their Lean copies.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Zig"
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$PWD/test-out/zig-global-cache}
out=$PWD/test-out/diff
mkdir -p "$out" "$ZIG_GLOBAL_CACHE_DIR"
stdbuf -oL lake -d ../.. build -v leanfran
stdbuf -oL lake build -v --wfail LeanZigTest zig-oracle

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

generate OracleMain main --roots main
generate Csimp csimp
cp tests/oracle/hosts.zig "$out/hosts.zig"
grep -Fq '@import("hosts.zig").@"fn"' "$out/csimp.zig"

# run <program> <name> <arguments>...: the output and the exit code
run() {
    local status=0
    "$1" "${@:3}" >"$out/$2.out" 2>"$out/$2.err" || status=$?
    echo "$status" >"$out/$2.code"
}
commands=(diff throw unknown)
for command in "${commands[@]}"; do run .lake/build/bin/zig-oracle "expected-$command" "$command"; done

check() {
    build diff main "$1"
    for command in "${commands[@]}"; do
        run "$out/diff-$1/bin/diff" "$1-$command" "$command"
        for part in out err code; do diff -u "$out/expected-$command.$part" "$out/$1-$command.$part" || return 1; done
    done
    build csimp csimp "$1"
    "$out/csimp-$1/bin/csimp"
    echo "test-diff.sh: $1 passed, $(wc -l <"$out/$1-diff.out") lines"
}
pids=()
for mode in Debug ReleaseSafe ReleaseFast; do check "$mode" & pids+=($!); done
status=0
for pid in "${pids[@]}"; do wait "$pid" || status=1; done
exit "$status"
