# Sourced by maint/test-csimp.sh in a fresh directory.
jars=$root/langs/Kotlin/test-out
export LEANFRAN_KOTLIN_CLASSPATH="$jars/leanfran-kotlin.jar:$jars/leanfran-java.jar"
stdlib=$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar
src=src/main/kotlin/app
mkdir -p "$src" main
printf '[embed.kotlin]\n' >leanfran.toml
# Another main file than those of the paths, since the state of each function depends on all of them.
base_range='range 55 98 [2, 3] null 1'
moved_range='range 55 1098 [2, 3] null 1'
called=unextracted
called_code=1
label_row='label <a> <a><a>'
rows() {
    case $1 in
        spec) printf app.sums ;;
        use) printf app.use ;;
    esac
}
function_rows() { printf 'app.%sHost' "$2"; }

model_rows() { echo app.other; }
stale_functions() { printf 'app.%s [refines]: stale\n' Values.absentHost Values.tailHost {firstOr,label,norm,succ,sumTo}Host; }

api='import io.github.conao3.leanfran.kotlin.Ensure
import io.github.conao3.leanfran.kotlin.LeanBlock
import io.github.conao3.leanfran.kotlin.Model
import io.github.conao3.leanfran.kotlin.Nat
import java.math.BigInteger
'

functions() {
    local d='' delta=''
    case $1 in
        offset) d=' + 1000'; delta=$d ;;
        late) delta=' + (if (n > 100) 1 else 0)' ;;
    esac
    cat >$src/Sums.kt <<KT
package app

$api
@LeanBlock(
    "sums",
    """
    @[noinline] def sumTo (n : Nat) : Int32 :=
      let x := Int32.ofNat n
      (x * (x + 1)) >>> 1
    def twice (n : Nat) : Int32 := sumTo n + sumTo n
    @[noinline] def firstOr (x : Option Int32) (d : Int32) : Int32 := x.getD d
    def firstTwice (x : Option Int32) (d : Int32) : Int32 := firstOr x d + firstOr x d
    @[noinline] def norm (p : Int32 × Int32) : Int32 := p.1 + p.2
    def normTwice (p : Int32 × Int32) : Int32 := norm p + norm p
    @[noinline] def succ (x : Int32) : Int32 := x + 1
    def succTwice (x : Int32) : Int32 := succ (succ x)
    def calls (x : Int32) : Int32 := succ x + 1
    """,
)
private class SumsBlock

@Model(refines = "sumTo") fun sumToHost(n: @Nat Int): Int = (n * (n + 1) shr 1)$delta

@Model(refines = "firstOr") internal fun firstOrHost(x: Int?, alt: Int): Int = (x ?: alt)$d

@Model(refines = "norm") fun normHost(p: Pair<Int, Int>): Int = p.first + p.second$d

@Model(refines = "succ") fun succHost(x: Int): Int = x + 1$d
KT
    # The generated tests call this function until the next sync.
    if [[ $1 == offset && -f calling ]]; then calling; fi
    cat >$src/Use.kt <<KT
package app

$api
@LeanBlock("use", "def thrice (n : Nat) : Int32 := sumTo n * 3", uses = ["sums"]) private class UseBlock
KT
    cat >$src/Other.kt <<KT
package app

$api
@LeanBlock(
    "other",
    """
    @[noinline] def label (s : String) : String := s
    def labels (s : String) : String := label s ++ label s
    @[noinline] def code (x : UInt32) : UInt32 := x ^^^ 3
    def codes (x : UInt32) : UInt32 := code x
    @[noinline] def tail (xs : List UInt64) : List UInt64 := xs
    def tails (xs : List UInt64) : List UInt64 := tail xs
    @[noinline] def absent (x : Option String) : Option String := x
    def absents (x : Option String) : Option String := absent x
    """,
)
private class OtherBlock

@Model(refines = "label") fun labelHost(s: String): String = s

object Values {
    @Model(refines = "tail") fun tailHost(xs: List<ULong>): List<ULong> = xs

    @Model(refines = "absent") fun absentHost(x: String?): String? = x
}
KT
}

proofs() {
    cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanKotlinModels
open LeanKotlinModel.app

theorem LeanKotlinModel.app.sumToHost.proof.refines : sumToHost.obligation.refines := by
  intro n
  simp only [sumToHost, sumTo, Kotlin.I32.shr]
  rfl
theorem LeanKotlinModel.app.firstOrHost.proof.refines : firstOrHost.obligation.refines := by
  intro x d
  cases x <;> rfl
theorem LeanKotlinModel.app.normHost.proof.refines : normHost.obligation.refines := by
  intro p; rfl
theorem LeanKotlinModel.app.succHost.proof.refines : succHost.obligation.refines := by
  intro x; rfl
theorem LeanKotlinModel.app.Values.tailHost.proof.refines : Values.tailHost.obligation.refines := by
  intro x; rfl
theorem LeanKotlinModel.app.Values.absentHost.proof.refines : Values.absentHost.obligation.refines := by
  intro x; rfl
theorem LeanKotlinModel.app.labelHost.proof.refines : labelHost.obligation.refines := by
  simp [labelHost.obligation.refines, labelHost, label]
LEAN
}

calling() {
    touch calling
    printf '\n@Model(refines = "calls") fun callsHost(x: Int): Int = Sums.succ(x) + 1\n' >>$src/Sums.kt
}

# build: compiles the project when a source is newer than the classes.
build() {
    if [[ ! -d classes ]] || [[ $(find src main -name '*.kt' -exec cat {} + | sha256sum) != "$(cat classes/hash)" ]]; then
        rm -rf classes
        kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -Werror -Wextra \
            -cp "$LEANFRAN_KOTLIN_CLASSPATH" -d classes src/main/kotlin main >&2 || return
        find src main -name '*.kt' -exec cat {} + | sha256sum >classes/hash
    fi
}

kotlin_run() { java -XX:-UsePerfData -cp "classes:$LEANFRAN_KOTLIN_CLASSPATH:$stdlib" "$@"; }

models_main='package app

fun main(args: Array<String>) {
    if (args.contentEquals(arrayOf("models"))) LeanfranModelTests.run() else program()
}
'

write_main() { { printf '%s\n' "$models_main"; cat; } >main/Main.kt; }

program() {
    write_main <<'KT'
fun program() {
    val n = java.math.BigInteger.TEN
    println("sumTo ${Sums.sumTo(n)} ${Sums.twice(n)} ${Use.thrice(n)}")
    println("firstOr ${Sums.firstOr(7, 3)} ${Sums.firstTwice(null, 3)}")
    println("norm ${Sums.norm(Pair(1, 2))} ${Sums.normTwice(Pair(1, 2))}")
    println("succ ${Sums.succ(41)} ${Sums.succTwice(40)}")
    val wide = java.math.BigInteger("4294967306")
    println("range ${Sums.sumTo(wide)} ${Sums.succ(97)} ${Other.tails(listOf(2uL, 3uL))} ${Other.absents(null)} ${Other.code(2u)}")
    println("label ${Other.label("<a>")} ${Other.labels("<a>")}")
}
KT
    build && kotlin_run app.MainKt
}

models() {
    build || return
    kotlin_run app.MainKt models 2>model-log || { cat model-log >&2; return 1; }
    cat model-log >&2
    sed -n 's/ (seed .*//p' model-log
}

typed_base='whole 5
wrapped 5
unwrapped 5
small 6'
typed_moved='whole 5
wrapped 5
unwrapped 5
small 1006'
typed_failures='app.wrappedHost [refines]: mismatch
app.unwrappedHost [refines]: the spec failed'

typed() {
    local d=''
    [[ $1 != offset ]] || d=' + BigInteger.valueOf(1000)'
    cat >$src/Types.kt <<KT
package app

$api
@LeanBlock(
    "types",
    """
    namespace typed
$(printf '%s\n' "$typed" | sed 's/^/    /')
    end typed
    """,
)
private class TypesBlock

@Model(refines = "typed.whole") fun wholeHost(x: @Nat BigInteger): BigInteger = x$d

@Model(refines = "typed.wrapped") fun wrappedHost(x: BigInteger): BigInteger = x$d

@Model(refines = "typed.unwrapped") fun unwrappedHost(x: BigInteger): BigInteger = x$d

@Model(refines = "typed.small") fun smallHost(x: BigInteger): BigInteger = x + 1.toBigInteger()$d
KT
}

typed_proofs() {
    cat >lean/Proofs/Types.lean <<'LEAN'
import LeanKotlinModels
open LeanKotlinModel.app
theorem LeanKotlinModel.app.wholeHost.proof.refines : wholeHost.obligation.refines := by
  intro x; simp [wholeHost, typed.whole]
theorem LeanKotlinModel.app.wrappedHost.proof.refines : wrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanKotlinModel.app.unwrappedHost.proof.refines : unwrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanKotlinModel.app.smallHost.proof.refines : smallHost.obligation.refines := by
  intro x; rfl
LEAN
}

typed_program() {
    write_main <<'KT'
fun program() {
    val x = java.math.BigInteger.valueOf(5)
    println("whole ${Types.typedWhole(x)}")
    println("wrapped ${Types.typedWrappedOf(x)}")
    println("unwrapped ${Types.typedUnwrappedOf(x)}")
    println("small ${Types.typedSmall(x)}")
}
KT
    build && kotlin_run app.MainKt
}

wrong_functions() {
    cat >$src/Wrong.kt <<KT
package app

$api
@LeanBlock(
    "wrong",
    """
$(printf '%s\n' "$wrong" | sed 's/^/    /')
    """,
)
private class WrongBlock

@Model(refines = "text") fun textHost(x: BigInteger): Boolean = true

@Model(refines = "words") fun wordsHost(x: BigInteger): BigInteger = x

@Model(refines = "two") fun twoHost(x: BigInteger): BigInteger = x

@Ensure("holds", "holds") fun heldHost(x: BigInteger): BigInteger = x

@Model(refines = "fine", requires = "allowed") fun askedHost(x: BigInteger): BigInteger = x

@Model(refines = "fine") fun fineHost(x: BigInteger): BigInteger = x
KT
}

wrong_rows() {
    local name
    for name in "$@"; do printf 'app.%sHost\n' "$name"; done
}
typed_models() { models; }
