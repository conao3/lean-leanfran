#!/usr/bin/env bash
# Definitions and options that the generator rejects, and names that need quotes.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Zig"
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$PWD/test-out/zig-global-cache}
out=$PWD/test-out/limits
mkdir -p "$out" "$ZIG_GLOBAL_CACHE_DIR"
lake -d ../.. build -q leanfran
lake build -q --wfail LeanZigTest
cli=../../.lake/build/bin/leanfran

# rejected <status> <message> <option>...
rejected() {
    local status=0
    rm -f "$out/rejected.zig"
    lake env "$cli" --lang zig module generate "${@:3}" --output text >"$out/rejected.log" 2>&1 || status=$?
    [[ $status == "$1" ]] || { echo "exit code $status instead of $1: ${*:3}" >&2; cat "$out/rejected.log" >&2; exit 1; }
    grep -Fq -- "$2" "$out/rejected.log" || { echo "no message '$2'" >&2; cat "$out/rejected.log" >&2; exit 1; }
    [[ ! -e $out/rejected.zig ]] || { echo "a rejected module was written: ${*:3}" >&2; exit 1; }
}
limits=(--module-name LeanZigTest.Limits --output-file "$out/rejected.zig" --roots)
rejected 254 lean_io_process_spawn "${limits[@]}" LeanZigTest.Limits.spawn
rejected 254 'initializer: IO.stdGenRef' "${limits[@]}" LeanZigTest.Limits.random
rejected 254 'initializer: LeanZigTest.Limits.counter' "${limits[@]}" LeanZigTest.Limits.count
rejected 254 'initializer: LeanZigTest.Limits.counter' "${limits[@]}" LeanZigTest.Limits.counter
rejected 254 'no IR for LeanZigTest.Limits.choice' "${limits[@]}" LeanZigTest.Limits.choice
for word in fn const error u7 i32 usize type _ 'two words'; do
    rejected 252 "invalid Zig module name: $word" --module-name LeanZigTest.Limits --output-dir "$out" --as "$word"
done

lake env "$cli" --lang zig module generate --module-name LeanZigTest.Limits --output-dir "$out" --as names \
    --roots LeanZigTest.Limits.accepted LeanZigTest.Limits.fn LeanZigTest.Limits.u7 'LeanZigTest.Limits.«two words!»' \
    --hidden-roots LeanZigTest.Limits.Inner.value >"$out/names.json"
for field in '.accepted' '.@"fn"' '.@"u7"' '.@"two words!"' '.@"Inner.value"'; do
    grep -Fq "    $field = " "$out/names.zig" || { echo "no field $field" >&2; exit 1; }
done
zig ast-check "$out/names.zig"
echo 'test-limits.sh: passed'
