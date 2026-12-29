#!/usr/bin/env bash
# The generated library calls the C functions that prove their refines.
set -euo pipefail

backend="$(cd "$(dirname "$0")/../../langs/C" && pwd)"
compiler="$(cd "$backend/../.." && pwd)/.lake/build/bin/leanfran"
fixture="$backend/tests/verify/csimp"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/csimp.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT
export NIX_HARDENING_ENABLE=""
export LEANFRAN_CLI="$compiler"
unset LEANFRAN_AUTO_SYNC
app="$scratch/app"
cp -R "$fixture" "$app"
cd "$app"

compilers=(clang)
if [[ $(uname -s) == Linux ]]; then
    compilers+=(gcc)
fi

fail() {
    cat "$scratch/out" "$scratch/err" >&2
    echo "test-csimp.sh: $*" >&2
    exit 1
}

run() {
    local expected=$1 status=0
    shift
    "$@" >"$scratch/out" 2>"$scratch/err" </dev/null || status=$?
    [[ $status -eq $expected ]] || fail "expected $* to exit $expected, got $status"
}

leanfran() {
    local expected=$1
    shift
    run "$expected" "$compiler" --lang c "$@" --dir .
}

cat >"$scratch/app.mk" <<'MAKE'
include leanfran/leanfran.mk
flags := -std=c11 -O2 -Wall -Wextra -Wno-unused-parameter -Werror $(DEFINES) $(LEANFRAN_CFLAGS) -Isrc
sources := $(wildcard src/*.c)
static:
	$(CC) $(flags) program.c $(sources) $(LEANFRAN_LDLIBS) -o $(OUT)
spec:
	$(CC) $(flags) program.c $(sources) $(LEANFRAN_SPEC_LDLIBS) -o $(OUT)
alone:
	$(CC) $(flags) program.c $(LEANFRAN_LDLIBS) -o $(OUT)
spec-alone:
	$(CC) $(flags) program.c $(LEANFRAN_SPEC_LDLIBS) -o $(OUT)
archive:
	$(CC) $(flags) -c $(sources)
	ar rcs $(OUT).a $(notdir $(sources:.c=.o))
	rm $(notdir $(sources:.c=.o))
	$(CC) $(flags) program.c $(firstword $(LEANFRAN_LDLIBS)) $(OUT).a $(LEANFRAN_LDLIBS) -o $(OUT)
refs:
	leanc -UNDEBUG -O1 $(LEANFRAN_CFLAGS) -Isrc refs.c $(sources) $(LEANFRAN_LDLIBS) -o $(OUT)
MAKE

build() { # <target> <compiler> <defines>
    rm -f "$scratch/program"
    run 0 make -s -f "$scratch/app.mk" CC="$2" DEFINES="$3" OUT="$scratch/program" "$1"
}

# The output of the program when the functions give other values (MOVED) shows which calls run them.
prints() { # <target> <defines> <expected file> <message>
    local cc
    for cc in "${compilers[@]}"; do
        build "$1" "$cc" "$2"
        run 0 "$scratch/program"
        diff "$3" "$scratch/out" >&2 || fail "$4 ($cc)"
    done
}

model_test() { # <exit code> <compiler> <flags>
    run "$1" make -s -f leanfran/leanfran.mk CC="$2" CFLAGS="$3" leanfran-model-test
}

rows() { # <exit code> <the rows that are not proved> <message>
    leanfran "$1" status
    [[ $(grep -v ': proved$' "$scratch/out" || true) == "$2" ]] || fail "expected the rows '$2' $3"
}

generations() { grep -c 'blocks checked and generated' "$scratch/err"; }

leanfran 0 sync
prints static -DMOVED program.txt 'before a check, the library calls a function'
leanfran 1 check --require proved
grep -Fxq 'rich [plusThree]: replaced' "$scratch/out" || fail 'implemented_by replacement was not reported'
[[ $(generations) == 2 ]] || fail 'the first check did not generate the blocks again'
specs='decay firstOr firstOr8 half ignores levelOf lengthOf mid negative pick pickShape plusFive plusThree pointSum price same scale sizeUp small spotX sumTo weight wide wrapSame '
found=$(sed -n '/"csimp"/,/\]/p' leanfran.lock | tr -d ' \n' | grep -o '"spec":"[^"]*"' | cut -d'"' -f4 | LC_ALL=C sort | tr '\n' ' ')
[[ $found == "$(tr ' ' '\n' <<<"${specs% }" | LC_ALL=C sort | tr '\n' ' ')" ]] || fail "the lock replaces $found"
rows 0 'rich [plusThree]: replaced' 'after a check'
leanfran 1 check --require proved
[[ $(generations) == 1 ]] || fail 'a second check generated the blocks again'

prints static '' program.txt 'the library with the functions has other results'
prints spec '' program.txt 'the library of the specs has other results'
prints static -DMOVED moved.txt 'the library does not call the functions'
prints spec -DMOVED program.txt 'the library of the specs calls a function'
prints archive -DMOVED moved.txt 'the library does not call the functions of a static library'
build spec-alone clang ''
run 0 "$scratch/program"
cmp program.txt "$scratch/out"
run 2 make -s -f "$scratch/app.mk" CC=clang OUT="$scratch/program" alone
grep -Eq '(undefined reference to|_sum_to", referenced from)' "$scratch/err" || fail 'a program without the functions links'
PKG_CONFIG_PATH="$app/leanfran" pkg-config --libs leanfran-spec | grep -Fq libleanfran_spec.a

symbols() { nm -g "$1" 2>/dev/null | awk 'NF == 3 && $2 != "U" { print $3 }' | sed 's/^_//' | LC_ALL=C sort; }
symbols leanfran/libleanfran.a >"$scratch/symbols"
symbols leanfran/libleanfran_spec.a >"$scratch/spec_symbols"
test -z "$(uniq -d "$scratch/symbols")"
grep -Ev '^leanfran_(bridge|public)_' "$scratch/symbols" | diff "$scratch/spec_symbols" - || fail 'the symbols of the two libraries differ'
test "$(grep -c '^leanfran_bridge_' "$scratch/symbols")" == 23

build refs clang ''
run 0 "$scratch/program"

libdir=$(lean --print-libdir)
shared="$scratch/libapp.so"
if [[ $(uname -s) == Darwin ]]; then
    run 0 cc -dynamiclib -Wl,-install_name,"$shared" -Wl,-undefined,dynamic_lookup -Wl,-force_load,leanfran/libleanfran.a \
        -L"$libdir" -Wl,-rpath,"$libdir" -lleanshared -o "$shared"
else
    run 0 cc -shared -Wl,-soname,"$shared" -Wl,--whole-archive leanfran/libleanfran.a -Wl,--no-whole-archive \
        -L"$libdir" -Wl,-rpath,"$libdir" -lleanshared -o "$shared"
fi
run 0 cc -O2 -DMOVED -Ileanfran -Isrc program.c src/*.c "$shared" -L"$libdir" -Wl,-rpath,"$libdir" -lleanshared -o "$scratch/program"
run 0 "$scratch/program"
diff moved.txt "$scratch/out"
cat >"$scratch/load.c" <<'C'
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>
int main(int argc, char **argv) {
    void *lib = dlopen(argv[argc - 1], RTLD_NOW);
    if (lib == NULL) {
        fprintf(stderr, "%s\n", dlerror());
        return 1;
    }
    int (*init)(void *) = (int (*)(void *))dlsym(lib, "leanfran_init");
    int (*twice)(uint8_t, uint64_t *, void *) = (int (*)(uint8_t, uint64_t *, void *))dlsym(lib, "rich_twice");
    uint64_t out;
    if (init(NULL) != 0 || twice(100, &out, NULL) != 0)
        return 1;
    printf("%d\n", (int)out);
    return 0;
}
C
run 0 cc -O2 -DMOVED -rdynamic -Ileanfran -Isrc "$scratch/load.c" src/*.c -L"$libdir" -Wl,-rpath,"$libdir" -lleanshared -ldl -o "$scratch/program"
run 0 "$scratch/program" "$shared"
grep -Fxq 12100 "$scratch/out" || fail 'the library that a program loads does not call the functions'

tested='other.scale rich.sum_to rich.half rich.first_or rich.first_or8 rich.length_of rich.level_of rich.weight rich.wide rich.pick_shape rich.decay rich.negative rich.mid rich.ten rich.plus_three rich.plus_five rich.ignores rich.small rich.size_up'
# The functions of other types than their specs, which Lean's coercions prove, fail their random tests.
typed='rich.low_bits [refines]: the spec failed (seed 1, run 0)
  input: n=0
  error: argument 1 has type uint32_t, the spec expects lf_nat
rich.opt_or [refines]: the spec failed (seed 1, run 0)
  input: n=0
  error: argument 1 has type uint32_t, the spec expects rich_option_uint32
rich.wrap_of [refines]: mismatch (seed 1, run 0)
  input: x=0
  expected: a value of type rich_wrap, got: 0 (uint8_t)'
others() { grep -E '^[a-z]' "$scratch/err" | grep -Ev '^rich\.(low_bits|opt_or|wrap_of) '; }
for cc in "${compilers[@]}"; do
    model_test 2 "$cc" ''
    for name in $tested; do
        grep -Fxq "$name: 200 inputs passed (seed 1)" "$scratch/out" || fail "the random test of $name ($cc)"
    done
    [[ $(grep -E '^(rich\.(low_bits|opt_or|wrap_of) |  )' "$scratch/err") == "$typed" ]] || fail "the random tests of other types ($cc)"
    model_test 2 "$cc" -DMOVED
    for name in $tested; do
        grep -Eq "^$name \[refines\]: mismatch \(seed 1, run [0-9]+\)$" "$scratch/err" || fail "the random test of the moved $name ($cc)"
    done
    model_test 2 "$cc" -DLATE
    test "$(others | grep -c mismatch)" == 1
    others | grep -Eq '^rich\.sum_to \[refines\]: mismatch' || fail "the random test of sum_to ($cc)"
done

clone="$scratch/clone"
mkdir "$clone"
cp -R leanfran.toml leanfran.lock leanfran.manifest.json src lean program.c program.txt moved.txt "$clone"
cd "$clone"
leanfran 0 sync
[[ $(generations) == 2 ]] || fail 'the first sync of a clone did not generate the blocks again'
test ! -d .leanfran/c/workspace/.lake/build/lib/lean/Proofs
cmp leanfran.manifest.json "$app/leanfran.manifest.json"
prints static -DMOVED moved.txt 'the library of a clone does not call the functions'
rows 0 'rich [plusThree]: replaced' 'in a clone'
cd "$app"

cp src/rich.c "$scratch/rich.c"
sed 's/return MOVE(x \/ 2 + x % 7);/return MOVE(x \/ 2 + x % 7) + (x > 100);/' "$scratch/rich.c" >src/rich.c
cmp -s src/rich.c "$scratch/rich.c" && fail 'the edit did not change the function'
model_test 2 clang ''
test "$(others | grep -c mismatch)" == 1
others | grep -Eq '^rich\.half \[refines\]: mismatch' || fail 'the random test of a function that is wrong after its proof'
rows 1 'rich: stale
use: stale
rich [plusThree]: replaced
rich.half [refines]: stale' 'after an edit of a function'
sed 's/quarter = 1528/quarter = 1529/' moved.txt >"$scratch/moved.txt"
prints static -DMOVED "$scratch/moved.txt" 'a build before the sync does not call the edited function'
leanfran 0 sync
rows 1 'rich [plusThree]: replaced
rich.half [refines]: stale' 'after a sync with an edited function'
sed 's/^half = .*/half = 52, quarter = 29, halfSum = 57, halfIO = 52, halfOr = 52, useOps = 52/' moved.txt >"$scratch/moved.txt"
prints static -DMOVED "$scratch/moved.txt" 'a sync keeps the calls of an edited function'
cp "$scratch/rich.c" src/rich.c
leanfran 0 sync
rows 0 'rich [plusThree]: replaced' 'with the function of the lock'
prints static -DMOVED moved.txt 'a sync with the function of the lock does not call it'

cp lean/Proofs/Other.lean "$scratch/Other.lean"
sed 's/^  split.*/  sorry/' "$scratch/Other.lean" >lean/Proofs/Other.lean
leanfran 0 sync
prints static -DMOVED program.txt 'a sync with other proofs keeps the calls'
leanfran 0 check
grep -Fxq 'other.scale [refines]: sorry' "$scratch/out" || fail 'the sorry of scale'
sed 's/^scale = .*/scale = 305, scaleTwice = 5/' moved.txt >"$scratch/moved.txt"
prints static -DMOVED "$scratch/moved.txt" 'a check with other proofs'
cp "$scratch/Other.lean" lean/Proofs/Other.lean

sed 's/LF_MODEL("refines=decay")/LF_MODEL("refines=decay", "requires=any")/; s/^def decayTwice/def any (_x : Int16) : Bool := true\n&/' "$scratch/rich.c" >src/rich.c
cat >>src/rich.c <<'C'

LF_MODEL("refines=twice")
uint64_t twice(uint8_t n) {
    uint64_t out;
    rich_twice(n, &out, NULL);
    return out;
}
C
sed 's/^theorem decay.proof.refines.*/&\n  intro x _\n  have := x/; s/^theorem ten.proof/theorem twice.other : True := trivial\n\n&/' lean/Proofs/Rich.lean >"$scratch/Rich.lean"
awk '/^  have := x$/ { print; getline; next } { print }' "$scratch/Rich.lean" >lean/Proofs/Rich.lean
leanfran 1 check
grep -Fxq 'rich.twice [refines]: unextracted' "$scratch/out" || fail 'the row of a function that calls generated code'
grep -Fxq 'rich.decay [refines]: proved' "$scratch/out" || fail 'the proof of a function with requires'
if grep -Eq '"spec": "(twice|decay)"' leanfran.lock; then fail 'the lock replaces the spec of a function with requires or without a model'; fi
echo "csimp: the library calls the proved functions, and the library of the specs, an edited function and other proofs do not"
