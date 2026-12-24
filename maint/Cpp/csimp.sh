# Sourced by maint/test-csimp.sh in a fresh directory.
source "$root/maint/block-project.sh"
unset LEANFRAN_AUTO_SYNC LEANFRAN_MODEL_ISOLATE LEANFRAN_RUNS LEANFRAN_SEED
printf 'cxxflags = ["-Iinclude", "-I%s"]\n' "$root/langs/Cpp/include" >>leanfran.toml
mkdir -p include/app
header=include/app/host.hpp
cat >"$header" <<'CPP'
#ifndef APP_HOST_HPP
#define APP_HOST_HPP

#include <cstdint>

namespace app::host {

enum class Level : std::uint8_t { low, high };

std::int32_t raise(std::int32_t x) noexcept;
bool flip(bool x) noexcept;
std::uint64_t widest(std::uint64_t x, bool y) noexcept;
std::int8_t tiny(std::int8_t x) noexcept;
std::int32_t unproved(std::int32_t x) noexcept;
std::int32_t throwing(std::int32_t x);
std::int32_t limited(std::int32_t x) noexcept;
std::int32_t ensured(std::int32_t x) noexcept;
std::int32_t constant() noexcept;
inline std::int32_t in_header(std::int32_t x) noexcept;
std::int32_t mixed(std::int32_t x) noexcept;

} // namespace app::host

#endif
CPP
write '@[noinline] def raise (x : Int32) : Int32 := if x < 100 then 100 else x
@[noinline] def negate (x : Bool) : Bool := !x
@[noinline] def widest (x : UInt64) (y : Bool) : UInt64 := if y then 0 else x
@[noinline] def tiny (x : Int8) : Int8 := x
@[noinline] def unproved (x : Int32) : Int32 := x
@[noinline] def throwing (x : Int32) : Int32 := x
@[noinline] def limited (x : Int32) : Int32 := x
@[noinline] def ensured (x : Int32) : Int32 := x
@[noinline] def constant : Int32 := 7
@[noinline] def inHeader (x : Int32) : Int32 := x
@[noinline] def undeclared (x : Int32) : Int32 := x
@[noinline] def mixed (x : UInt32) : UInt32 := x
def small (x : Int32) : Bool := x < 100
def same (x r : Int32) : Bool := x == r

def raiseTwice (x : Int32) : Int32 := raise (raise x)
def tinyTwice (x : Int8) : Int8 := tiny (tiny x)
def flips (x : Bool) : Bool := negate (negate x)
def widestTwice (x : UInt64) : UInt64 := widest x false + widest x true
def others (x : Int32) : Int32 :=
  unproved x + throwing x + limited x + ensured x + constant + inHeader x + undeclared x
def mixedTwice (x : UInt32) : UInt32 := mixed x + mixed x'
cat >>"$file" <<'CPP'

#include <app/host.hpp>

namespace app::host {

LEANFRAN_MODEL("refines=raise")
std::int32_t raise(std::int32_t x) noexcept {
    if (x < 100)
        return 100;
    return x;
}

LEANFRAN_MODEL("refines=negate")
bool flip(bool x) noexcept { return !x; }

LEANFRAN_MODEL("refines=widest")
std::uint64_t widest(std::uint64_t x, bool y) noexcept { return y ? 0 : x; }

LEANFRAN_MODEL("refines=tiny")
std::int8_t tiny(std::int8_t x) noexcept { return x; }

LEANFRAN_MODEL("refines=unproved")
std::int32_t unproved(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("refines=throwing")
std::int32_t throwing(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=limited", "requires=small")
std::int32_t limited(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("ensures=same:same")
std::int32_t ensured(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("refines=constant")
std::int32_t constant() noexcept { return 7; }

LEANFRAN_MODEL("refines=inHeader")
inline std::int32_t in_header(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("refines=undeclared")
std::int32_t undeclared(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("refines=mixed")
std::int32_t mixed(std::int32_t x) noexcept { return x; }

} // namespace app::host
CPP
cat >main.cpp <<'CPP'
#include <facts.hpp>

#include <cstdio>

int main() {
    using namespace lean::facts;
    std::printf("%d %d %d %llu\n", raise_twice(5), tiny_twice(-5), flips(true),
                static_cast<unsigned long long>(widest_twice(40)));
    std::printf("%d %u\n", others(1), mixed_twice(3));
}
CPP
cat >app.mk <<'MK'
include leanfran-cpp/leanfran.mk
app: main.cpp src/facts.cpp $(LEANFRAN_CPP_SOURCES)
	$(CXX) -std=c++20 -Wall -Wextra -Werror $(LEANFRAN_CPP_CPPFLAGS) -Iinclude -I'$(RUNTIME)/include' \
		$^ '$(LIBRARY)' -o $@
.PHONY: app
MK
build() { make -s -f app.mk CXX="${CXX:-c++}" RUNTIME="$root/langs/Cpp" LIBRARY="$cpp_runtime" app >out 2>err; }
# Runs a command with other results of three functions, after the generation of the code.
moved() {
    local status=0
    cp "$file" kept.cpp
    sed 's/return 100;/return 107;/; s/{ return !x; }/{ return x; }/; s/return y ? 0 : x;/return y ? 7 : x;/; s/\(tiny(.*{ return \)x;/\1x == 3 ? x : 3;/' kept.cpp >"$file"
    "$@" || status=$?
    mv kept.cpp "$file"
    return "$status"
}
prints() { # <moved, or the empty text> <expected lines> <message>
    $1 build || fail "$3: does not compile"
    ./app >out 2>err || fail "$3: the program stops"
    [[ $(cat out) == "$2" ]] || fail "$3"
}
bridges() { (grep -oE '&::app::host::[a-z_]+' leanfran-cpp/facts.cpp || true) | sed 's/.*:://' | sort | tr '\n' ' '; }
replaces() { # <functions> <message>
    [[ $(bridges) == "$1" ]] || fail "$2: replaced '$(bridges)'"
}
same=$'100 -5 1 40\n13 6'

expect 0 sync
replaces '' 'unproved functions'
prints '' "$same" 'the specs'
prints moved "$same" 'a call of an unproved function'

prove() { # <function> <tactics>
    printf '\ntheorem LeanCppModel.app.host.%s.proof.%s : LeanCppModel.app.host.%s.obligation.%s := by\n  %s\n' "$1" "$3" "$1" "$3" "$2"
}
proofs() {
    printf 'import LeanCppModels\n'
    prove raise 'intro x; simp only [LeanCppModel.app.host.raise, _root_.raise]; split <;> rfl' refines
    prove flip 'intro x; cases x <;> rfl' refines
    prove widest 'intro x y; cases y <;> rfl' refines
    prove tiny 'intro x; rfl' refines
    prove throwing 'intro x; rfl' refines
    prove limited 'intro x _; rfl' refines
    prove ensured 'intro x; exact beq_self_eq_true x' same
    prove constant 'rfl' refines
    prove in_header 'intro x; rfl' refines
    prove undeclared 'intro x; rfl' refines
}
proofs >lean/Proofs/Host.lean
expect 1 check
for row in 'raise [refines]: proved' 'tiny [refines]: proved' 'flip [refines]: proved' 'widest [refines]: proved' 'unproved [refines]: missing' \
    'throwing [refines]: proved' 'limited [refines]: proved' 'ensured [same]: proved' 'constant [refines]: proved' \
    'in_header [refines]: proved' 'undeclared [refines]: proved'; do
    grep -Fxq "app::host::$row" out || fail "check: missing '$row'"
done
# Its parameter is std::int32_t, and that of the spec is UInt32.
grep -Eq '^app::host::mixed \[refines\]: (failed|unextracted)$' out || fail 'a function of another type'
replaces 'flip raise tiny widest ' 'after the proofs'
grep -Fq '#include "../include/app/host.hpp"' leanfran-cpp/facts.cpp || fail 'the header of the functions'
grep -Fq 'static_cast<::std::int32_t (*)(::std::int32_t) noexcept>(' leanfran-cpp/facts.cpp || fail 'the type of the function'
if grep -Eq '__asm|extern "C"' leanfran-cpp/facts.cpp; then fail 'a declaration of the function'; fi
prints '' "$same" 'the functions'
prints moved $'107 3 1 47\n13 6' 'no call of a proved function'

# The random tests compare with the Lean bodies, not with the replacement.
model_test() { make -s -f leanfran-cpp/leanfran.mk CXX="${CXX:-c++}" LDLIBS="$cpp_runtime" leanfran-model-test >out 2>err; }
if model_test; then fail 'the random tests accept a function of another type'; fi
[[ $(grep -c '^app::host::.*: 200 inputs passed (seed 1)$' out) == 10 ]] || fail 'the random tests of the functions'
grep -Fxq 'app::host::in_header: skipped: an inline function that no header defines' out || fail 'an inline function'
grep -Fxq 'app::host::mixed [refines]: the spec failed (seed 1, run 0)' err || fail 'the random test of another type'
if moved model_test; then fail 'the random tests call the replacement'; fi
for f in raise tiny flip widest; do
    grep -q "^app::host::$f \\[refines\\]: mismatch (seed 1, run [0-9]*)" err || fail "the random test of $f"
done

# A signature that changes without sync does not compile.
cp "$header" host.hpp.old
cp "$file" facts.cpp.old
changed() { # <sed script> <message>
    sed "$1" host.hpp.old >"$header"
    sed "$1" facts.cpp.old >"$file"
    if build; then fail "$2 compiles without sync"; fi
    grep -q 'leanfran-cpp/facts.cpp:.*error: .*static_cast' err || fail "$2: no error at the cast"
}
changed 's/raise(std::int32_t x)/raise(std::int64_t x)/' 'another parameter'
changed 's/^std::int32_t raise(/std::int64_t raise(/' 'another result'
changed 's/\(raise(std::int32_t x)\) noexcept/\1/' 'a function without noexcept'

# The cast selects one function of an overload set, and scan gives overloads no replacement.
cp host.hpp.old "$header"
cp facts.cpp.old "$file"
sed 's/^bool flip(bool x) noexcept;/&\
std::int32_t raise(std::int64_t x) noexcept;/' host.hpp.old >"$header"
prints moved $'107 3 1 47\n13 6' 'an overload'
{ cat facts.cpp.old; printf '\nnamespace app::host {\n\nLEANFRAN_MODEL("refines=raise")\nstd::int32_t raise(std::int64_t x) noexcept { return static_cast<std::int32_t>(x); }\n\n} // namespace app::host\n'; } >"$file"
expect 1 check
replaces 'flip tiny widest ' 'an overload'
grep -Fxq 'app::host::raise [refines]: unextracted' out || fail 'the state of an overload'

# A stale function has no replacement, and a moved header makes the replacement stale.
cp host.hpp.old "$header"
cp facts.cpp.old "$file"
expect 1 check
replaces 'flip raise tiny widest ' 'a second check'
sed 's/bool flip(bool x) noexcept { return .*/bool flip(bool x) noexcept { return x == false; }/' facts.cpp.old >"$file"
expect 1 status
grep -Fxq 'app::host::flip [refines]: stale' out || fail 'a changed function'
[[ $(grep -c '\]: stale$' out) == 1 ]] || fail 'other functions after a change'
expect 0 sync
replaces 'raise tiny widest ' 'a stale function'
cp facts.cpp.old "$file"
expect 1 check
mv "$header" include/app/moved.hpp
sed 's,app/host.hpp,app/moved.hpp,' facts.cpp.old >"$file"
expect 1 status
[[ $(grep -c '\]: stale$' out) == 6 ]] || fail 'a moved header'
expect 1 check
replaces 'flip raise tiny widest ' 'a moved header'
prints moved $'107 3 1 47\n13 6' 'a moved header'
echo 'test-csimp.sh: cpp passed'
exit 0
