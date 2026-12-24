#!/usr/bin/env bash
# Measure updates of unshared data, and the time to compile a module of over 3,000 IR functions.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/complexity.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-complexity.sh: %s\n' "$*" >&2
    exit 1
}

# generate <module> <directory> <function>...
generate() {
    local module=$1 directory=$2 name
    local -a roots=()
    shift 2
    for name in "$@"; do roots+=("LeanKotlinTest.$module.$name"); done
    "$compiler" --lang kotlin module generate --module-name "LeanKotlinTest.$module" \
        --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --output-dir "$directory" --kotlin-package "leantest.${module,,}" \
        --roots "${roots[@]}" >"$out/$module.json"
    grep -Fq '"skipped":[]' "$out/$module.json" || fail "a function of $module was skipped"
}

# compile <language version> <classes> <sources...>
compile() {
    local version=$1 classes=$2
    shift 2
    local -a flags=()
    [[ $version != 2.5 ]] || flags=(-progressive)
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -language-version "$version" \
        -api-version "$version" "${flags[@]}" -Werror -Wextra -Xexplicit-api=strict "$@" -cp "$runtime" \
        -d "$classes" >"$classes.log" 2>&1
}

# finish <process> <log>
finish() {
    wait "$1" || {
        head -c 20000 "$2" >&2
        fail 'the generated source did not compile'
    }
}

stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"

modes=(arrayPush arraySet stringPush stringAppend bytePush byteSet structArrayPush)
generate Complexity "$out/src" "${modes[@]}"
compile 2.5 "$out/classes" "$out/src" tests/complexity &
job=$!
finish "$job" "$out/classes.log"
for mode in "${modes[@]}"; do
    java -Xms256m -Xmx512m -XX:+UseSerialGC -cp "$out/classes:$runtime:$stdlib" MainKt "$mode"
done

# The functions call each other, so that all of them stay in the module.
limit=${LEANFRAN_COMPILE_LIMIT:-180}
awk -v n=1600 'BEGIN {
    print "namespace Large"
    print "@[noinline] def f0 (x : Nat) (s : String) : Nat := x + s.length"
    for (i = 1; i < n; i++)
        printf "@[noinline] def f%d (x : Nat) (s : String) : Nat := if x %% %d == 0 then f%d (x + %d) (s ++ \"%d\") else f%d x s * 3\n", \
            i, i % 7 + 2, i - 1, i, i, int(i / 2)
    printf "def run (x : UInt32) : UInt32 := (f%d x.toNat \"\").toUInt32\nend Large\n", n - 1
}' >"$out/Large.lean"
(cd "$out" && lean -o Large.olean -i Large.ilean Large.lean)
"$compiler" --lang kotlin module generate --module-name Large --search-path "$out" --output-dir "$out/large" \
    --kotlin-package large --roots Large.run >"$out/large.json"
functions=$(grep -oF '"lean":"Large.' "$out/large.json" | wc -l)
((functions >= 3000)) || fail "the large module has only $functions IR functions"
SECONDS=0
compile 2.5 "$out/large-classes" "$out/large" &
job=$!
finish "$job" "$out/large-classes.log"
((SECONDS <= limit)) || fail "kotlinc took $SECONDS s for $functions functions, more than $limit s"
echo "test-complexity.sh: kotlinc compiled $functions functions, $(wc -l <"$out/large/Large.kt") lines, in $SECONDS s"
