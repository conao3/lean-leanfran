#!/usr/bin/env bash
# Check that no way around a constructor gives an unchecked value.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Kotlin"

compiler=$(realpath "${LEANFRAN_CLI:-../../.lake/build/bin/leanfran}")
runtime=$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar
mkdir -p test-out
out=$(mktemp -d "$PWD/test-out/bypass.XXXXXX")
trap 'rm -rf "$out"' EXIT

fail() {
    printf 'test-bypass.sh: %s\n' "$*" >&2
    exit 1
}

# compile <language version> <JVM target> <classes> <arguments...>
compile() {
    local version=$1 target=$2 classes=$3
    shift 3
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target "$target" -Xjdk-release="$target" -language-version "$version" \
        -Werror -Wextra -cp "$runtime" -d "$classes" "$@" >"$classes.log" 2>&1
}

stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
[[ -f $stdlib ]] || fail "no kotlin-stdlib.jar beside kotlinc: $stdlib"

lean -o "$out/Boundaries.olean" -i "$out/Boundaries.ilean" tests/boundaries/Boundaries.lean
"$compiler" --lang kotlin module generate --module-name Boundaries --search-path "$out" --output-dir "$out/src" \
    --kotlin-package boundary >"$out/summary.json"
# A class file for Java 11 has no list of the permitted subclasses, so the JVM accepts the class of FakeTree.java.
compile 2.5 11 "$out/generated" "$out/src" || {
    head -c 20000 "$out/generated.log" >&2
    fail 'the generated source did not compile'
}
if javap -v -cp "$out/generated" 'boundary.Boundaries$Tree' | grep -Fq PermittedSubclasses; then
    fail 'the JVM checks the subclasses, so FakeTree.java tests nothing'
fi
javac --release 21 -cp "$out/generated:$runtime:$stdlib" -d "$out/java" tests/bypass/FakeTree.java
runtime=$out/generated:$out/java:$runtime
compile 2.5 21 "$out/classes" tests/bypass/Main.kt || {
    head -c 20000 "$out/classes.log" >&2
    fail 'tests/bypass/Main.kt did not compile'
}
java -XX:-UsePerfData -cp "$out/classes:$runtime:$stdlib" MainKt

# Every marked line of Rejected.kt has an error with the word of its comment, and no other line has one.
if compile 2.5 21 "$out/rejected" tests/bypass/Rejected.kt; then fail 'the compiler accepted tests/bypass/Rejected.kt'; fi
sed -nE 's/^.*Rejected\.kt:([0-9]+):[0-9]+: error: (.*)$/\1 \2/p' "$out/rejected.log" | sort -n >"$out/errors"
grep -nE '// [a-z0-9]+$' -i tests/bypass/Rejected.kt | sed -E 's/^([0-9]+):.*\/\/ (.*)$/\1 \2/' >"$out/marks"
diff -u <(cut -d ' ' -f 1 "$out/marks") <(cut -d ' ' -f 1 "$out/errors" | uniq) || fail "unexpected errors: $(<"$out/errors")"
while read -r number word; do
    grep -Eq "^$number .*$word" "$out/errors" || fail "line $number has no error with '$word': $(<"$out/errors")"
done <"$out/marks"
echo "test-bypass.sh: $(wc -l <"$out/marks") lines do not compile, and the checks reject the rest"
