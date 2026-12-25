# Sourced by maint/test-csimp.sh. The generated methods and clients use ordinary Java public values.
export LEANFRAN_JAVA_CLASSPATH="$root/langs/Java/test-out/leanfran-java.jar"
mkdir -p src/app
printf '[embed.java]\n' >leanfran.toml
base_range='range 55'
moved_range=$base_range
called=missing
called_code=0
rows() {
    case $1 in
        spec) printf app.Sums ;;
        use) printf app.Use ;;
    esac
}
function_rows() {
    case $1 in
        sums) printf 'app.Sums#%sHost' "$2" ;;
        other) printf 'app.Other#%sHost' "$2" ;;
        types) printf 'app.Types#%sHost' "$2" ;;
    esac
}

functions() {
    local d='' delta=''
    case $1 in
        offset) d=' + 1000'; delta=$d ;;
        late) delta=' + (n > 100 ? 1 : 0)' ;;
    esac
    cat >src/app/Sums.java <<JAVA
package app;

import io.github.conao3.leanfran.*;
import java.util.Optional;

@LeanBlock("""
    @[noinline] def sumTo (n : Nat) : Int32 :=
      let x := Int32.ofNat n
      (x * (x + 1)) >>> 1
    def twice (n : Nat) : Int32 := sumTo n + sumTo n
    @[noinline] def firstOr (x : Option Int32) (d : Int32) : Int32 := x.getD d
    def firstTwice (x : Option Int32) (d : Int32) : Int32 := firstOr x d + firstOr x d
    structure Point where
      x : Int32
      y : Int32
    @[noinline] def norm (p : Point) : Int32 := p.x + p.y
    def normTwice (p : Point) : Int32 := norm p + norm p
    @[noinline] def succ (x : Int32) : Int32 := x + 1
    def succTwice (x : Int32) : Int32 := succ (succ x)
    def calls (x : Int32) : Int32 := succ x + 1
    """)
public final class Sums {
    @Model(refines = "sumTo")
    public static int sumToHost(@Nat int n) { return ((n * (n + 1)) >> 1)$delta; }
    @Model(refines = "firstOr")
    public static int firstOrHost(Optional<Integer> x, int alt) { return x.orElse(alt)$d; }
    @Model(refines = "norm")
    public static int normHost(app.sums.Point p) { return p.x() + p.y()$d; }
    @Model(refines = "succ")
    public static int succHost(int x) { return x + 1$d; }
}
JAVA
    cat >src/app/Use.java <<'JAVA'
package app;
import io.github.conao3.leanfran.LeanBlock;
@LeanBlock("""
    import LeanJavaEmbed.app.Sums
    def thrice (n : Nat) : Int32 := sumTo n * 3
    """)
public final class Use {}
JAVA
    cat >src/app/Other.java <<'JAVA'
package app;
import io.github.conao3.leanfran.*;
@LeanBlock("""
    @[noinline] def label (s : String) : String := s
    def labels (s : String) : String := label s ++ label s
    """)
public final class Other {
    @Model(refines = "label")
    public static String labelHost(String s) { return s; }
}
JAVA
}

proofs() {
    cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanJavaModels
open LeanJavaModel.app.Sums LeanJavaModel.app.Other

theorem LeanJavaModel.app.Sums.sumToHost.proof.refines : sumToHost.obligation.refines := by
  intro x; rfl
theorem LeanJavaModel.app.Sums.firstOrHost.proof.refines : firstOrHost.obligation.refines := by
  intro x d; rfl
theorem LeanJavaModel.app.Sums.normHost.proof.refines : normHost.obligation.refines := by
  intro p; rfl
theorem LeanJavaModel.app.Sums.succHost.proof.refines : succHost.obligation.refines := by
  intro x; rfl
theorem LeanJavaModel.app.Other.labelHost.proof.refines : labelHost.obligation.refines := by
  simp [labelHost.obligation.refines, labelHost, label]
LEAN
}

calling() {
    sed -i.bak '$d' src/app/Sums.java
    cat >>src/app/Sums.java <<'JAVA'
    @Model(refines = "calls")
    public static int callsHost(int x) { return app.sums.Sums.succ(x) + 1; }
}
JAVA
}

compile_program() {
    javac --release 21 -encoding UTF-8 -Xlint:all -Werror -cp "$LEANFRAN_JAVA_CLASSPATH" \
        -d build $(find src -name '*.java' | LC_ALL=C sort) Program.java || return
    java -XX:-UsePerfData -cp "build:$LEANFRAN_JAVA_CLASSPATH" Program
}

program() {
    cat >Program.java <<'JAVA'
import app.sums.*;
import app.use.Use;
import app.other.Other;
import java.math.BigInteger;
import java.util.Optional;

public class Program {
    public static void main(String[] args) {
        var n = BigInteger.TEN;
        var p = new Point(1, 2);
        System.out.println("sumTo " + Sums.sumTo(n) + " " + Sums.twice(n) + " " + Use.thrice(n));
        System.out.println("firstOr " + Sums.firstOr(Optional.of(7), 3) + " " + Sums.firstTwice(Optional.empty(), 3));
        System.out.println("norm " + Sums.norm(p) + " " + Sums.normTwice(p));
        System.out.println("succ " + Sums.succ(41) + " " + Sums.succTwice(40));
        System.out.println("range " + Sums.sumTo(new BigInteger("4294967306")));
        System.out.println("label " + Other.label("<a>") + " " + Other.labels("<a>"));
    }
}
JAVA
    compile_program
}

models() {
    local status=0
    java -XX:-UsePerfData -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester >model-log 2>&1 || status=$?
    cat model-log >&2
    if ((status != 0)) && ! grep -q '(seed ' model-log; then return "$status"; fi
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
typed_failures='app.Types#wrappedHost [refines]: mismatch
app.Types#unwrappedHost [refines]: the spec failed'

typed() {
    local d=''
    [[ $1 != offset ]] || d='.add(BigInteger.valueOf(1000))'
    cat >src/app/Types.java <<JAVA
package app;
import io.github.conao3.leanfran.*;
import java.math.BigInteger;

@LeanBlock("""
    namespace typed
$(printf '%s\n' "$typed" | sed 's/^/    /')
    end typed
    """)
public final class Types {
    @Model(refines = "typed.whole")
    public static BigInteger wholeHost(@Nat BigInteger x) { return x$d; }
    @Model(refines = "typed.wrapped")
    public static BigInteger wrappedHost(BigInteger x) { return x$d; }
    @Model(refines = "typed.unwrapped")
    public static BigInteger unwrappedHost(BigInteger x) { return x$d; }
    @Model(refines = "typed.small")
    public static BigInteger smallHost(BigInteger x) { return x.add(BigInteger.ONE)$d; }
}
JAVA
}

typed_proofs() {
    cat >lean/Proofs/Types.lean <<'LEAN'
import LeanJavaModels
open LeanJavaModel.app.Types
theorem LeanJavaModel.app.Types.wholeHost.proof.refines : wholeHost.obligation.refines := by
  intro x; simp [wholeHost, typed.whole]
theorem LeanJavaModel.app.Types.wrappedHost.proof.refines : wrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanJavaModel.app.Types.unwrappedHost.proof.refines : unwrappedHost.obligation.refines := by
  intro x; rfl
theorem LeanJavaModel.app.Types.smallHost.proof.refines : smallHost.obligation.refines := by
  intro x; rfl
LEAN
}

typed_program() {
    cat >Program.java <<'JAVA'
import app.types.Types;
import java.math.BigInteger;
public class Program {
    public static void main(String[] args) {
        var x = BigInteger.valueOf(5);
        System.out.println("whole " + Types.typedWhole(x));
        System.out.println("wrapped " + Types.typedWrappedOf(x));
        System.out.println("unwrapped " + Types.typedUnwrappedOf(x));
        System.out.println("small " + Types.typedSmall(x));
    }
}
JAVA
    compile_program
}

wrong_functions() {
    cat >src/app/Wrong.java <<JAVA
package app;
import io.github.conao3.leanfran.*;
import java.math.BigInteger;
@LeanBlock("""
$(printf '%s\n' "$wrong" | sed 's/^/    /')
    """)
public final class Wrong {
    @Model(refines = "text") public static boolean text(BigInteger x) { return true; }
    @Model(refines = "words") public static BigInteger words(BigInteger x) { return x; }
    @Model(refines = "two") public static BigInteger two(BigInteger x) { return x; }
    @Model(ensures = @Ensure(name = "holds", value = "holds"))
    public static BigInteger held(BigInteger x) { return x; }
    @Model(refines = "fine", requires = "allowed") public static BigInteger asked(BigInteger x) { return x; }
    @Model(refines = "fine") public static BigInteger fine(BigInteger x) { return x; }
}
JAVA
}

wrong_rows() { printf 'app.Wrong#%s\n' "$@"; }
typed_models() { models; }
