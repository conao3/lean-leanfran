#!/usr/bin/env bash
# Compares files, streams, references and errors with the C backend of Lean, and counts the open files after a failure.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Zig"
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$PWD/test-out/zig-global-cache}
out=$PWD/test-out/io
mkdir -p "$out" "$ZIG_GLOBAL_CACHE_DIR"
lake -d ../.. build -q leanfran
lake build -q --wfail LeanZigTest zig-oracle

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
generate Files files --roots LeanZigTest.Files.leaveOpen
build diff main Debug
build handles files Debug

# run <name> <program>: runs in a new directory, so that both programs print the same paths
run() {
    local status=0 work
    work=$(mktemp -d "$out/work.XXXXXX")
    mkdir "$work/data"
    (cd "$work" && printf 'one\ntwo' | "$2" io data >"$out/$1.out" 2>"$out/$1.err") || status=$?
    echo "$status" >"$out/$1.code"
    (cd "$work/data" && for file in *; do [[ -f $file ]] && echo "$file" && cat "$file"; done) >"$out/$1.files"
    rm -rf "$work"
}
run expected "$PWD/.lake/build/bin/zig-oracle"
run actual "$out/diff-Debug/bin/diff"
[[ $(cat "$out/expected.code") == 7 ]]
for part in out err code files; do diff -u "$out/expected.$part" "$out/actual.$part"; done
"$out/handles-Debug/bin/handles"
echo "test-io.sh: passed, $(wc -l <"$out/actual.out") lines"
