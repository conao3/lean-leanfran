#!/usr/bin/env bash
# Check which changes make a proof stale, which functions the translation rejects, and the random tests of types that it
# does not know: test-contracts.sh <leanfran>
set -euo pipefail
leanfran=$(realpath "${1:?usage: maint/Kotlin/test-contracts.sh <path to leanfran>}")
cd "$(dirname "$0")/../../langs/Kotlin"
samples=$PWD/samples
export LEANFRAN_KOTLIN_CLASSPATH="$PWD/test-out/leanfran-kotlin.jar:$PWD/test-out/leanfran-java.jar"
stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
unset LEANFRAN_AUTO_SYNC LEANFRAN_RUNS LEANFRAN_SEED
work=$(mktemp -d "$PWD/test-out/contracts.XXXXXX")
trap 'rm -rf "$work"' EXIT

fail() {
    printf 'test-contracts.sh: %s\n' "$*" >&2
    cat out err >&2
    exit 1
}

# expect <status> <leanfran arguments...>
expect() {
    local expected=$1 status=0
    shift
    "$leanfran" --lang kotlin "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

compile() {
    kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 "$@" >out 2>err || fail "kotlinc $*"
}

# project <name>: a new project with the package app, as the current directory.
project() {
    mkdir -p "$work/$1/src/main/kotlin/app" "$work/$1/lean/Proofs"
    cd "$work/$1"
    printf '[embed.kotlin]\n' >leanfran.toml
}

api='import io.github.conao3.leanfran.kotlin.Ensure
import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.Model
import io.github.conao3.leanfran.kotlin.Nat
'

# The changes that make a proof stale, and an overload of a function that replaces its spec.
stale_proofs() {
    project stale
    local source=src/main/kotlin/app/Calc.kt
    cat >$source <<KT
package app

$api
@LeanBlock(
    "facts",
    """
    def next (x : Int32) : Int32 := x + 1
    def allowed (x : Int32) : Bool := x > 0
    def correct (x r : Int32) : Bool := x == r
    def half (n : Nat) : Int64 := Int64.ofNat n >>> 1
    """,
)
private class Blocks

private fun helper(x: Int): Int = x

@Model(refines = "next", requires = "allowed")
@Ensure("result", "correct")
fun guarded(x: Int): Int = helper(x)

@Model(refines = "next") fun next(x: Int): Int = x + 1

@Model(refines = "half") fun half(n: @Nat Long): Long = n shr 1
KT
    cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanKotlinModels
namespace LeanKotlinModel.app
theorem guarded.proof.result : guarded.obligation.result := by
  intro x _
  change (x == x) = true
  simp
theorem next.proof.refines : next.obligation.refines := by intro x; rfl
theorem half.proof.refines : half.obligation.refines := by intro n; rfl
end LeanKotlinModel.app
LEAN
    # No generated file exists before the first check, which translates the functions.
    expect 0 check
    local rows='app.guarded [refines]: missing
app.guarded [result]: proved
app.half [refines]: proved
app.next [refines]: proved'
    diff -u - out <<<"$rows" || fail 'the rows of the first check'
    local facade=src/main/kotlin/app/_lean/Facts.kt
    grep -Fxq 'import app.next as Lf_m1' $facade || fail 'no replacement by next'
    # The numbers from 2^63 on are computed by the Lean definition, before the bridge owns the argument.
    grep -Fq 'if (v0.bitLength() > 63) return ' $facade || fail 'no range of a @Nat Long'
    # A function with a precondition does not replace its spec.
    if grep -Fq 'import app.guarded' $facade; then fail 'a replacement by a function with a precondition'; fi
    grep -Fxq 'internal object LeanfranModelTests {' src/main/kotlin/app/_lean/LeanfranModelTests.kt || fail 'no random tests'
    cp -R src leanfran.toml ../original/ 2>/dev/null || { mkdir ../original && cp -R src leanfran.toml ../original/; }

    stale() {
        expect 1 status
        [[ $(grep -c '^app.*\]: stale$' out) == 4 ]] || fail "the state after $1"
        rm -rf src
        cp -R ../original/{src,leanfran.toml} .
        expect 0 status
    }
    expect 0 status
    sed -i.bak 's/helper(x: Int): Int = x$/helper(x: Int): Int = x + 0/' $source
    rm $source.bak
    stale 'a change of a helper'
    printf 'package app\n\nfun next(x: Short): Int = 0\n' >src/main/kotlin/app/Other.kt
    stale 'an overload in another file'
    printf '[embed.kotlin]\nlanguage-version = "2.4"\n' >leanfran.toml
    stale 'another language version'
    sed -i.bak 's/x == r/r == x/' $source
    rm $source.bak
    stale 'a change of a Lean definition'
    # Line endings are not part of the sources.
    sed -i.bak 's/$/\r/' $source
    rm $source.bak
    expect 0 status
    rm -rf src
    cp -R ../original/src .

    # The proof of the overloaded function holds, but nothing calls it.
    printf 'package app\n\nfun next(x: Short): Int = 0\n' >src/main/kotlin/app/Other.kt
    expect 0 check
    diff -u - out <<<"$rows" || fail 'the rows with an overload'
    if grep -Fq 'import app.next' $facade; then fail 'a replacement by an overloaded function'; fi
    grep -Fq 'import app.half' $facade || fail 'the replacement by the other function'
}

# The errors of one file or function, and the JARs that a source needs.
rejected_functions() {
    project rejected
    local source=src/main/kotlin/app
    mkdir library
    printf 'package dep\n\nconst val LIMIT: Int = 3\n\nfun next(x: Int): Int = x\n' >library/Dep.kt
    compile -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d library/dep.jar library/Dep.kt
    printf 'package app\n\n%s\n@LeanBlock("facts", "def same (x : Int32) : Int32 := x")\nprivate class Blocks\n\n%s\n' "$api" \
        '@Model(refines = "same") fun good(x: Int): Int = x

@Model(refines = "same") fun text(s: String): String = s

@Model(refines = "same") fun wrong(x: Int): Int = "x"

@Model(refines = "same") private fun hidden(x: Int): Int = x' >$source/Good.kt
    # Without the import, the call would have a function of the package.
    printf 'package app\n\n%simport dep.next\n\n%s\n' "$api" \
        '@Model(refines = "same") fun caller(x: Int): Int = next(x)

@Model(refines = "same") fun beside(x: Int): Int = x' >$source/Importing.kt
    printf 'package app\n\nfun next(x: Int): Int = x + 1\n' >$source/Next.kt
    expect 1 check
    diff -u - out <<'ROWS' || fail 'the rows of the rejected functions'
app.beside [refines]: unextracted
app.caller [refines]: unextracted
app.good [refines]: missing
app.hidden [refines]: unextracted
app.text [refines]: unextracted
app.wrong [refines]: unextracted
ROWS
    local name reason
    while IFS=: read -r name reason; do
        grep -Eq "^src/main/kotlin/app/[A-Za-z]+.kt:[0-9]+:[0-9]+: error: unextracted app.$name: .*$reason" err || fail "the reason of $name"
    done <<'REASONS'
beside:Unresolved reference 'dep'
caller:Unresolved reference 'dep'
hidden:a private function
text:Lean rejects the translation
wrong:Return type mismatch|Type mismatch|type mismatch
REASONS

    # With the JAR, the file has no error, and the function outside of the sources has no translation.
    printf '[embed.kotlin]\nlibraries = ["library/dep.jar"]\n' >leanfran.toml
    sed -i.bak '/fun wrong/d' $source/Good.kt
    rm $source/Good.kt.bak
    expect 1 check
    grep -Fxq 'app.beside [refines]: missing' out || fail 'a file with an import of a library'
    grep -Eq 'unextracted app.caller: .*call of dep/next' err || fail 'the call of a library'
}

# Types without a translation, and functions that the tests cannot call.
random_tests() {
    project random
    cat >src/main/kotlin/app/Values.kt <<KT
package app

import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.LeanSome
import java.io.File
$api
@LeanBlock(
    "facts",
    """
    structure Range where
      first : UInt32
      last : UInt32
      ordered : first ≤ last
    inductive Tree where
      | leaf (label : Char)
      | node (children : List Tree)
    def Tree.size : Tree → Nat
      | .leaf _ => 1
      | .node [] => 1
      | .node (t :: ts) => Tree.size t + Tree.size (.node ts)
    inductive Color where
      | red | green
    def width (r : Range) : UInt32 := r.last - r.first
    def size (t : Tree) : Nat := t.size
    def many (a : UInt8) (b : UInt64) (c : Char) (d : ByteArray) (e : Option (Option Int64)) (f : Except String Float) : Bool :=
      a.toNat + b.toNat + c.toNat + d.size ≥ 0
    def other : Color → Color
      | .red => .green
      | .green => .red
    def twice (n : Nat) : Nat := n * 2
    def small (n : Nat) : Bool := n < 1000
    def never (n : Nat) : Bool := false
    """,
)
private class Blocks

typealias Table = List<Pair<UShort, Boolean?>>

@Model(refines = "width") fun width(r: Facts.Range): UInt = r.last - r.first

fun leaves(t: Facts.Tree): Int =
    when (t) {
        is Facts.Tree.Leaf -> 1
        is Facts.Tree.Node -> if (t.children.size > 2) 0 else 1 + t.children.sumOf(::leaves)
    }

@Model(refines = "size") fun size(t: Facts.Tree): Int = leaves(t)

@Model(refines = "many")
fun many(a: UByte, b: ULong, c: LeanChar, d: LeanBytes, e: LeanSome<Long?>?, f: LeanExcept<String, Double>): Boolean {
    File("many").appendText("\$a \$b \$c \$d \$e \$f\n")
    return true
}

@Model(refines = "other") fun other(c: Facts.Color): Facts.Color = if (c == Facts.Color.Red) Facts.Color.Green else Facts.Color.Red

@Model(refines = "twice", requires = "small") fun @Nat Int.twice(): Int = this * 2

@Model(refines = "twice", requires = "never") fun discarded(n: @Nat Long): Long = n * 2

@Ensure("holds", "missing") fun unknown(x: Table): Table = x

@Model(refines = "size") suspend fun later(t: Facts.Tree): Int = 1

@Model(refines = "size") private fun hidden(t: Facts.Tree): Int = 1

@Model(refines = "size") fun strange(f: (Int) -> Int): Int = f(1)

@Model(refines = "size") fun foreign(f: File): Int = 1

fun main() {
    println(LeanfranModelTests.run())
}
KT
    # The tests need no translation: the first sync does not run the Kotlin compiler.
    LEANFRAN_KOTLIN_COMPILER=no-such expect 0 sync
    compile -Werror -Wextra -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin
    tests() { java -XX:-UsePerfData -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH:$stdlib" app.ValuesKt >out 2>err || fail 'the random tests'; }
    tests
    [[ $(<out) == false && $(wc -l <many) == 200 && $(sort -u many | wc -l) -gt 150 ]] || fail 'the inputs of many'
    diff -u - err <<'ROWS' || fail 'the counterexamples'
app.discarded [requires]: too many discarded inputs (seed 1, run 0)
app.foreign [model]: the random tests do not support the type java.io.File
app.hidden [model]: the random tests do not support a private function
app.later [model]: the random tests do not support a suspend function
app.size [refines]: mismatch (seed 1, run 5)
  input: t=Node(children=[Node(children=[]), Node(children=[]), Leaf(label=a)])
  expected: 4, got: 0
app.strange [model]: the random tests do not support a function type
app.unknown [holds]: the spec failed (seed 1, run 0)
  input: x=[]
  error: IllegalArgumentException: missing is not a public function of a Lean block
ROWS
    cp err first
    tests
    cmp err first || fail 'a second run with other counterexamples'
    LEANFRAN_SEED=x LEANFRAN_RUNS=1 java -XX:-UsePerfData -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH:$stdlib" app.ValuesKt >out 2>err && fail 'an invalid seed'
    grep -Fq 'LEANFRAN_SEED is not a valid number: x' err || fail 'the message for an invalid seed'
}

# The committed sample has every proof, which status reads without a compiler.
sample() {
    mkdir "$work/sample"
    cd "$work/sample"
    LEANFRAN_KOTLIN_COMPILER=no-such expect 0 status --dir "$samples/verified-clamp" --require proved --output json
    python3 - <<'PY'
import json
result = json.load(open("out"))
rows = {(f["id"], f["label"]): f["status"] for f in result["functions"]}
assert rows == {("shop.clamp", "refines"): "proved", ("shop.limit", "inside"): "proved", ("shop.sumTo", "refines"): "proved"}, result
PY
}

pids=()
for part in stale_proofs rejected_functions random_tests sample; do
    ("$part") >"$work/$part.log" 2>&1 &
    pids+=("$!:$part")
done
status=0
for item in "${pids[@]}"; do
    if ! wait "${item%%:*}"; then
        cat "$work/${item#*:}.log" >&2
        status=1
    fi
done
[[ $status == 0 ]] || exit 1
echo 'test-contracts.sh: stale proofs, rejected functions, random tests and the sample passed'
