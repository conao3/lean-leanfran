#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

lake build java-oracle
generate_java LeanJavaTest.Depth io.github.conao3.leanfran.test.depth "$out/gen" self mutualCount cps chain > "$out/summary.json"
compile_java "$out/gen" src/test/java/DepthCheck.java
for mode in self mutual cps chain; do
    .lake/build/bin/java-oracle "$mode" 101 > "$out/native.out" 2> "$out/native.err"
    run_java -Xss256k DepthCheck "$mode" 101 > "$out/java.out" 2> "$out/java.err"
    diff -u "$out/native.out" "$out/java.out"
    diff -u "$out/native.err" "$out/java.err"
    case "$mode" in
        self|cps) expected=1000000 ;;
        mutual) expected=2500000 ;;
        chain) expected=3000000 ;;
    esac
    run_java -Xss256k DepthCheck "$mode" 1000000 > "$out/deep.out"
    printf '%s\n' "$expected" | diff -u - "$out/deep.out"
    printf 'depth %s: native/JVM n=101 => %s, JVM n=1000000 => %s\n' "$mode" "$(cat "$out/java.out")" "$expected"
done
