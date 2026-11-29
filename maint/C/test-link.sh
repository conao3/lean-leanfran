#!/usr/bin/env bash
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$backend/../../.lake/build/bin/leanfran"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/link.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

cd "$backend/tests/cases"
lake build Examples.Checks Examples.ForeignExtern Examples.LeanImport Examples.PublicApi
reject() {
    local expected=$1 status=0
    shift
    lake env "$compiler" --lang c module generate --output text --output-dir "$scratch/invalid" "$@" >"$scratch/diagnostics" 2>&1 || status=$?
    test "$status" -eq 254
    grep -F -- "$expected" "$scratch/diagnostics"
    test ! -e "$scratch/invalid"
}

reject "'Checks.dependsOnSorry' depends on sorryAx" \
    --module-name Examples.Checks --roots Checks.dependsOnSorry
reject "go:foreign.Increment" --module-name Examples.ForeignExtern --roots callsForeign
reject "Examples.LeanImport -> Examples.JsonDependency -> Lean.Data.Json" \
    --module-name Examples.LeanImport

lake env "$compiler" --lang c module generate --module-name Examples.Checks \
    --roots Checks.dependsOnSorry --allow-sorry --output-dir "$scratch/sorry" 2>"$scratch/warning"
grep -Fx "leanfran: warning: 'Checks.dependsOnSorry' depends on sorryAx" "$scratch/warning"

extern="$scratch/extern"
lake env "$compiler" --lang c module generate --module-name Examples.Checks --roots Checks.withExtern --output-dir "$extern"
printf '%s\n' leanfran_test_increment | diff -u - "$extern/checks.externs.txt"
grep -F 'Checks.alternative -> ' "$extern/checks.implemented-by.txt"
grep -F 'Checks.implementation' "$extern/checks.implemented-by.txt"
"$compiler" --lang c build --output-dir "$extern"

lean_import="$scratch/import"
lake env "$compiler" --lang c module generate --module-name Examples.LeanImport --allow-lean-import --output-dir "$lean_import"
"$compiler" --lang c build --output-dir "$lean_import"

out="$scratch/static"
shared="$scratch/shared output"
lake env "$compiler" --lang c module generate --module-name Examples.PublicApi --output-dir "$out"
lake env "$compiler" --lang c module generate --module-name Examples.PublicApi --output-dir "$shared"
test ! -s "$out/public_api.externs.txt"
"$compiler" --lang c build --output-dir "$out"
"$compiler" --lang c build --shared --output-dir "$shared"
if [[ $(uname -s) == Darwin ]]; then
    test -f "$shared/libpublic_api.dylib"
else
    test -f "$shared/libpublic_api.so"
fi

cat >"$scratch/batch.json" <<JSON
[{"module": "Examples.PublicApi", "output_dir": "$scratch/batch/public"},
 {"module": "Examples.Checks", "roots": ["Checks.dependsOnSorry"], "output_dir": "$scratch/batch/rejected"},
 {"module": "Examples.Checks", "roots": ["Checks.dependsOnSorry"], "output_dir": "$scratch/batch/sorry",
  "prefix": "unproved", "rename": {"Checks.dependsOnSorry": "open"}, "allow_sorry": true}]
JSON
status=0
"$compiler" --lang c module generate --batch "$scratch/batch.json" --search-path "$PWD/.lake/build/lib/lean" \
    "$PWD/../dependency/.lake/build/lib/lean" >"$scratch/summary.json" 2>"$scratch/warning" || status=$?
test "$status" -eq 254
test "$(cat "$scratch/warning")" = "leanfran: warning: 'Checks.dependsOnSorry' depends on sorryAx"
grep -Fq '"error":{"code":254,"message":"' "$scratch/summary.json"
grep -Fq '"functions":[{"lean":"Checks.dependsOnSorry","name":"unproved_open"}]' "$scratch/summary.json"
grep -Fq '"data":{"prefix":"public_api"}' "$scratch/summary.json"
(cd "$scratch/batch/public" && find . -type f -exec cmp {} "$out/{}" \;) >"$scratch/different" 2>&1
test ! -s "$scratch/different"
test ! -e "$scratch/batch/rejected"
grep -F 'lf_status unproved_open(' "$scratch/batch/sorry/unproved.h"

build_fails() {
    local expected=$1 message=$2 status=0
    shift 2
    "$@" >"$scratch/diagnostics" 2>&1 || status=$?
    if [[ $status != "$expected" ]] || ! grep -E "^leanfran: $message" "$scratch/diagnostics"; then
        cat "$scratch/diagnostics" >&2
        echo "expected status $expected and '$message', found status $status" >&2
        exit 1
    fi
}
mkdir -p "$scratch/manifest" "$scratch/empty"
printf '{}\n' >"$scratch/manifest/leanfran.json"
build_fails 254 '.*/leanfran\.json: expected' "$compiler" --lang c build --output-dir "$scratch/manifest"
printf '{"moduleName":"Missing","cPrefix":"missing","jsonSupport":false}\n' >"$scratch/manifest/leanfran.json"
build_fails 254 "Lake cannot find module 'Missing'" "$compiler" --lang c build --output-dir "$scratch/manifest"
(cd "$scratch/empty" && build_fails 254 'could not load the Lake workspace' "$compiler" --lang c build --output-dir "$out")
build_fails 255 '.*' env LEAN_SYSROOT="$scratch/empty" "$compiler" --lang c build --output-dir "$out"
build_fails 255 '.*' env LEAN_SYSROOT="$scratch/empty" "$compiler" --lang c module generate \
    --module-name Examples.PublicApi --output-dir "$scratch/sysroot" --search-path "$PWD/.lake/build/lib/lean"
LEAN_SYSROOT="$(lean --print-prefix)" "$compiler" --lang c build --output-dir "$scratch/batch/public"

cd "$backend/tests/link"
link_from_pc() {
    local pc=$1
    shift
    local flags
    flags=$(PKG_CONFIG_PATH="${pc%/*}" pkg-config --cflags --libs "$(basename "$pc" .pc)")
    eval '"$@" '"$flags"
}

link_from_pc "$extern/checks.pc" cc -std=c11 extern.c -o "$scratch/test-extern"
"$scratch/test-extern"
link_from_pc "$lean_import/lean_import.pc" cc -std=c11 lean_import.c -o "$scratch/test-import"
"$scratch/test-import"

include="$(lean --print-prefix)/include"
for cc in gcc clang; do
    for source in public_api leanfran; do
        "$cc" -std=c11 -Wall -Wextra -Werror -pedantic -isystem "$include" \
            -c "$out/$source.c" -o "$scratch/$source.o"
    done
    link_from_pc "$out/public_api.pc" "$cc" -std=c11 -Wall -Wextra -Werror -pedantic \
        main.c -o "$scratch/test-cc"
    "$scratch/test-cc"
done
mkdir -p "$scratch/other-lean/lean"
sed -E 's/^(#define LEAN_VERSION_MINOR ).*/\1999/' "$include/lean/version.h" \
    >"$scratch/other-lean/lean/version.h"
status=0
cc -std=c11 -I"$scratch/other-lean" -isystem "$include" -c "$out/public_api.c" \
    -o "$scratch/other-lean.o" >"$scratch/other-lean.log" 2>&1 || status=$?
test "$status" -ne 0
grep -F "This file was generated for Lean $(lean --version | sed -E 's/^Lean \(version ([0-9.]+).*/\1/')" \
    "$scratch/other-lean.log"
link_from_pc "$out/public_api.pc" g++ -std=c++17 -Wall -Wextra -Werror -pedantic \
    -x c++ main.c -x none -o "$scratch/test-cpp"
"$scratch/test-cpp"

for bindings in "$out" "$shared"; do
    link_from_pc "$bindings/public_api.pc" cc -std=c11 main.c -o "$scratch/test-pc"
    "$scratch/test-pc"
    make check "BINDINGS=${bindings// /\\ }/public_api.mk" "OUTPUT=$scratch/test-make"
    cmake -S . -B "$bindings/consumer" "-Dpublic_api_DIR=$bindings"
    cmake --build "$bindings/consumer"
    "$bindings/consumer/consumer"
done
