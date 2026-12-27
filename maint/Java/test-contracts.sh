#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"
export LEANFRAN_JAVA_CLASSPATH="$(realpath "$runtime")" LEANFRAN_CLI="$(realpath "$compiler")"
unset LEANFRAN_AUTO_SYNC
cd "$out"
mkdir -p src/app lean/Proofs
echo '[embed.java]' >leanfran.toml
cat >src/app/Source.java <<'JAVA'
package app;
import io.github.conao3.leanfran.*;
@LeanBlock("""
    def same (x : Int32) : Int32 := x
    def runAction (x : Int32) : IO Int32 := pure x
    def runBase (x : Int32) : BaseIO Int32 := pure x
    def even (x : Int32) : Bool := x % 2 == 0
    def correct (x r : Int32) : Bool := x == r
    """)
public final class Source {
    private static int identity(int x) { return x; }

    @Model(refines = "same", requires = "even", ensures = @Ensure(name = "result", value = "correct"))
    public static int guarded(int x) { return identity(x); }
}
JAVA
cat >src/app/Use.java <<'JAVA'
package app;
import io.github.conao3.leanfran.*;
@LeanBlock("""
    import LeanJavaModels
    def useModel (x : Int32) : Int32 := LeanJavaModel.app.Source.guarded x
    """)
public final class Use {}
JAVA
cat >lean/Proofs/Guard.lean <<'LEAN'
import LeanJavaModels
open LeanJavaModel.app.Source
theorem LeanJavaModel.app.Source.guarded.proof.refines : guarded.obligation.refines := by
  intro x _; rfl
theorem LeanJavaModel.app.Source.guarded.proof.result : guarded.obligation.result := by
  intro x _; simp [guarded, LeanJavaModel.app.Source.identity, correct]
LEAN

models() { java -XX:-UsePerfData -cp "$LEANFRAN_JAVA_CLASSPATH" io.github.conao3.leanfran.cli.ModelTester; }
cli() { "$LEANFRAN_CLI" --lang java "$@"; }
if models >out 2>&1; then exit 1; fi
grep -Fq 'missing or stale Lean block' out
cli check --require proved
facade=src/app/source/Source.java
grep -Fq 'runAction(int x) throws java.io.IOException' "$facade"
grep -Fq 'runBase(int x) {' "$facade"
if grep -E '@LeanSpec.*(runAction|runBase)' "$facade"; then exit 1; fi
if grep -q '"csimp"' leanfran.lock; then exit 1; fi
models
sed -i.bak 's/return x;/return x + 1;/' src/app/Source.java
if cli status >out; then exit 1; fi
grep -Fq 'app.Source#guarded [refines]: stale' out
grep -Fq 'app.Use: stale' out
if models >out 2>&1; then exit 1; fi
grep -Fq 'missing or stale Lean block' out
if LEANFRAN_AUTO_SYNC=1 LEANFRAN_RUNS=1 LEANFRAN_SEED=42 models >out 2>&1; then exit 1; fi
grep -Fq 'app.Source#guarded [refines]: mismatch (seed 42, run 0)' out
echo 'test-contracts.sh: precondition, postcondition, helper freshness and model imports passed'
