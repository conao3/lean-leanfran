#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

# Exercise both the constant pool and basic-block splitting without checking in huge literals.
awk 'BEGIN {
    print "set_option maxRecDepth 8192"
    print "set_option maxHeartbeats 0"
    print "namespace Limits"
    printf "def literal : String := \""
    for (i = 0; i < 20000; i++) printf "🌱"
    print "\\\\u0041\""
    print "@[noinline] def step (x : Nat) : Nat := x + 1"
    print "def chain (x : Nat) : Nat :="
    for (i = 0; i < 650; i++) print "  let x := step x"
    print "  x"
    print "end Limits"
}' > "$out/Limits.lean"
(cd "$out" && lean -s 65536 -o Limits.olean Limits.lean)
"$compiler" --lang java module generate --module-name Limits --search-path "$out" \
    --output-dir "$out/gen" --java-package limits --facade Limits > "$out/summary.json"
grep -q 'String.join(' "$out"/gen/Internal_*.java
grep -q 'class Frame' "$out"/gen/Internal_*.java
cat > "$out/LimitsCheck.java" <<'JAVA'
import java.math.BigInteger;
import limits.Limits;

public final class LimitsCheck {
    public static void main(String[] args) {
        if (!Limits.literal().equals("🌱".repeat(20000) + "\\u0041")) {
            throw new AssertionError("UTF-8 literal was not preserved");
        }
        if (!Limits.chain(BigInteger.ONE).equals(BigInteger.valueOf(651))) {
            throw new AssertionError("large basic block did not execute");
        }
    }
}
JAVA
compile_java "$out/gen" "$out/LimitsCheck.java"
run_java LimitsCheck
echo 'limits: 80,006 UTF-8 bytes and 650 chained calls passed'
