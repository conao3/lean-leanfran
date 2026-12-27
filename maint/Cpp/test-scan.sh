#!/usr/bin/env bash
# Checks the scan of the LEANFRAN_BLOCK macros: names, dependencies, the map of positions, the files that are read,
# the limit of 65,535 bytes and the places of the errors. Run it after `make build`.
set -euo pipefail

backend=$(cd "$(dirname "$0")/../../langs/Cpp" && pwd)
leanfran=$backend/../../.lake/build/bin/leanfran
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
checks=0

fail() {
    printf 'test-scan.sh: %s\n' "$*" >&2
    exit 1
}

# The scan must start no compiler.
mkdir "$work/bin"
for tool in clang clang++ gcc g++ c++ cc; do
    printf '#!/bin/sh\necho "%s" >>"%s"\nexit 1\n' "$tool" "$work/started" >"$work/bin/$tool"
    chmod +x "$work/bin/$tool"
done
export PATH="$work/bin:$PATH"

# scan <directory> <table as JSON> <expected>
scan() {
    (cd "$backend" && lake env lean --run tests/embed/Scan.lean "$work/$1" "$2") >"$work/actual"
    printf '%s\n' "$3" | diff -u - "$work/actual" >&2 || fail "the scan of $1 with $2"
    checks=$((checks + 1))
}

mkdir -p "$work/blocks/src/deep" "$work/blocks/leanfran-cpp" "$work/blocks"/{.git,.lake,.leanfran,other}
cd "$work/blocks"
cat >src/one.cpp <<'CPP'
// LEANFRAN_BLOCK(comment, R"(x)");
#include <one.hpp>
#define WRAP LEANFRAN_BLOCK(wrapped, R"(x)")
const char *text = "LEANFRAN_BLOCK(string, R\"(x)\")";
const char *raw = R"(LEANFRAN_BLOCK(raw, x))";

namespace a {
  LEANFRAN_BLOCK(one, R"lean(def one := 1 -- ), )"
#eval (one, 2
def λ := "𝔸"
)lean", two, /* a dependency */ deep_3,
    two);
}
CPP
printf '\xef\xbb\xbfLEANFRAN_BLOCK(two,\r\n  R"(a\r\n\r\n b)");\r\n' >src/two.hpp
printf 'LEANFRAN_MODEL("x") int f(int);\nLEANFRAN_BLOCK(deep_3, R"()");LEANFRAN_BLOCK(myFacts, R"(\n)", deep_3);' >src/deep/three.hxx
for file in a.c a.h .git/a.cpp .lake/a.cpp .leanfran/a.cpp leanfran-cpp/a.cpp; do
    echo 'LEANFRAN_BLOCK(ignored, 1);' >"$file"
done
# Links are not followed, and a file without a macro can have any encoding.
echo 'LEANFRAN_BLOCK(linked, 1);' >"$work/linked.cpp"
ln -s "$work/linked.cpp" linked.cpp
ln -s "$work/blocks/src" linked
printf '// \xff\n/*' >other/latin.cpp
deep='deep_3 src/deep/three.hxx:2:1 uses #[] bytes 0
  ""
  [[0,2,27]]
myFacts src/deep/three.hxx:2:31 uses #[deep_3] bytes 1
  "\n"
  [[0,2,58]]'
two='two src/two.hpp:1:1 uses #[] bytes 5
  "a\n\n b"
  [[0,2,6],[2,3,1],[3,4,1]]'
one='one src/one.cpp:8:3 uses #[two, deep_3] bytes 53
  "def one := 1 -- ), )\"\n#eval (one, 2\ndef λ := \"𝔸\"\n"
  [[0,8,30],[22,9,1],[36,10,1]]'
scan blocks '{}' "$deep
$one
$two
model src/deep/three.hxx:1:1"
scan blocks '{"sources": ["src/**/*.h[wx]x"], "output-dir": "./out"}' "$deep
model src/deep/three.hxx:1:1"
scan blocks '{"sources": ["*.c"]}' \
    'a.c:1:25: the source of the Lean block '"'ignored'"' must be a raw string literal R"lean(...)lean"'

# A line continuation inside the names is the only thing that these files have.
mkdir -p "$work/spliced"
printf 'LEANFRAN_\\\nBLOCK(spliced, R"(x)");\n' >"$work/spliced/a.cpp"
printf 'LEANFRAN_\\ \r\nMODEL("x") int f(int);\r\n' >"$work/spliced/b.cpp"
printf '// \xff \\\n/*' >"$work/spliced/latin.cpp"
scan spliced '{}' 'spliced a.cpp:1:1 uses #[] bytes 1
  "x"
  [[0,2,19]]
model b.cpp:1:1'

# project <C++ source>: the source is src/a.cpp of a new project.
number=0
project() {
    number=$((number + 1))
    mkdir -p "$work/p$number/src"
    cd "$work/p$number"
    echo '[embed.cpp]' >leanfran.toml
    printf '%s' "$1" >src/a.cpp
}
# rejected <line>:<column> <message> <C++ source>: status must stop at that place.
rejected() {
    local status=0
    project "$3"
    "$leanfran" --lang cpp status >out 2>err || status=$?
    [[ $status == 254 && ! -s out && $(cat err) == "src/a.cpp:$1: error: $2"* ]] ||
        fail "expected status 254 and $1: $2, found $status and $(cat out err)"
    checks=$((checks + 1))
}
literal="must be a raw string literal R\"lean(...)lean\""
rejected 1:1 'expected LEANFRAN_BLOCK(name, ' 'LEANFRAN_BLOCK;'
rejected 1:1 'expected LEANFRAN_BLOCK(name, ' 'LEANFRAN_BLOCK();'
rejected 1:1 "the Lean block 'a' has no source" 'LEANFRAN_BLOCK(a);'
for name in class std:: a-b 1a _A a__b '"a"' ''; do
    rejected 2:18 "invalid Lean block name '$name'" "
  LEANFRAN_BLOCK($name, R\"()\");"
done
rejected 2:3 "the source of the Lean block 'a' $literal" 'LEANFRAN_BLOCK(a,
  "def x := 1");'
rejected 1:19 "the source of the Lean block 'a' $literal" 'LEANFRAN_BLOCK(a, kSource);'
rejected 1:19 "the source of the Lean block 'a' $literal" 'LEANFRAN_BLOCK(a, f(R"(x)"));'
rejected 1:19 "the source of the Lean block 'a' must be one raw string literal, not concatenated" 'LEANFRAN_BLOCK(a, R"(x)" R"(y)");'
rejected 1:19 "the raw string literal of the Lean block 'a' must have neither" 'LEANFRAN_BLOCK(a, u8R"(x)");'
rejected 1:19 "the raw string literal of the Lean block 'a' must have neither" 'LEANFRAN_BLOCK(a, R"(x)"_s);'
rejected 1:27 "invalid Lean block name 'f(x)'" 'LEANFRAN_BLOCK(a, R"(x)", f(x));'
rejected 1:26 "invalid Lean block name ''" 'LEANFRAN_BLOCK(a, R"(x)", );'
rejected 1:19 'unterminated raw string literal' 'LEANFRAN_BLOCK(a, R"x()");'
rejected 2:2 "duplicate Lean block 'a' (first at src/a.cpp:1)" 'LEANFRAN_BLOCK(a, R"()");
 LEANFRAN_BLOCK(a, R"()");'
rejected 2:1 "the Lean blocks 'A' and 'a' differ in case only (first at src/a.cpp:1)" 'LEANFRAN_BLOCK(a, R"()");
LEANFRAN_BLOCK(A, R"()");'
for name in leanfran Leanfran leanfran_model_test Leanfran_Model_Test; do
    rejected 2:1 "the files of the Lean block '$name' have the name '$(tr '[:upper:]' '[:lower:]' <<<"$name")' of " "
LEANFRAN_BLOCK($name, R\"()\");"
done
rejected 1:1 "the files of the Lean block 'leanfran_spec_Facts' have the name 'leanfran_spec_facts' of the specs of the Lean block 'facts'; rename the block" \
    'LEANFRAN_BLOCK(leanfran_spec_Facts, R"()");
LEANFRAN_BLOCK(facts, R"()");'
rejected 1:30 "Lean block 'a' uses unknown block 'c'" 'LEANFRAN_BLOCK(a, R"()", b , c);LEANFRAN_BLOCK(b, R"()");'
rejected 1:26 'the Lean blocks use each other in a cycle: a -> a' 'LEANFRAN_BLOCK(a, R"()", a);'
rejected 3:26 'the Lean blocks use each other in a cycle: b -> c -> b' 'LEANFRAN_BLOCK(a, R"()", b);
LEANFRAN_BLOCK(b, R"()", c);
LEANFRAN_BLOCK(c, R"()", b);'

# File contents that a shell variable cannot hold, and the settings.
stopped() {
    local status=0
    "$leanfran" --lang cpp status >out 2>err || status=$?
    [[ $status == 254 && $(cat err) == "$1" ]] || fail "expected status 254 and $1, found $status and $(cat out err)"
    checks=$((checks + 1))
}
project ''
printf 'LEANFRAN_BLOCK(a, R"(\0)");' >src/a.cpp
stopped "src/a.cpp:1:19: error: the source of the Lean block 'a' contains a NUL character"
printf '\n// \xff\nLEANFRAN_BLOCK(a, R"()");' >src/a.cpp
stopped 'src/a.cpp:1:1: error: a file with Lean code must be UTF-8'
printf '[embed.cpp]\nnamespace = "std::x"\n' >leanfran.toml
stopped "leanfran: 'namespace' of [embed.cpp] is not a C++ namespace: 'std::x'"

# The limit counts the bytes of the text with LF line ends.
sized() { # sized <bytes>, with CRLF line ends and characters of two bytes
    awk -v n="$1" 'BEGIN {
        printf "LEANFRAN_BLOCK(big, R\"(é\r\n"
        for (n -= 3; n >= 100; n -= 100) printf "%099d\r\n", 0
        while (n-- > 0) printf "x"
        printf ")\");\n"
    }' >src/a.cpp
}
project ''
mkdir "$work/big"
sized 65535
cp src/a.cpp "$work/big/"
scan big '{}' 'big a.cpp:1:1 uses #[] bytes 65535'
cd "$work/p$number"
status=0
"$leanfran" --lang cpp status >out 2>err || status=$?
[[ $status == 1 && $(cat out) == 'big: stale' ]] || fail "a block of 65,535 bytes: $status $(cat out err)"
sized 65536
stopped "src/a.cpp:1:21: error: the source of the Lean block 'big' has 65536 bytes; the limit is 65535, so split the block"

[[ ! -e $work/started ]] || fail 'the scan of blocks started a compiler'

# The functions with LEANFRAN_MODEL need clang++, which does not run here. No command reports them as proved.
project 'LEANFRAN_MODEL() int f(int x) { return x; }'
status=0
"$leanfran" --lang cpp status --require proved >out 2>err || status=$?
[[ $status != 0 && ! -s out ]] || fail "a LEANFRAN_MODEL function: $status $(cat out err)"
grep -Fq "LEANFRAN_MODEL needs clang++, which does not run; set 'clang' of [embed.cpp]" err ||
    fail "a LEANFRAN_MODEL function without clang++: $status $(cat out err)"
[[ $(sort -u "$work/started") == clang++ ]] || fail 'a LEANFRAN_MODEL function did not start clang++ alone'

echo "test-scan.sh: $((checks + 2)) checks passed"
