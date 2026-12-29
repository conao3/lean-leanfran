#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

lake build java-oracle
generate_java LeanJavaTest.Vectors io.github.conao3.leanfran.test.vectors "$out/gen" probe render byteProbe > "$out/summary.json"
grep -rFq ' * Treat *&#47; as text.' "$out/gen"
compile_java "$out/gen" src/test/java/DifferentialCheck.java
.lake/build/bin/java-oracle probe > "$out/native.out" 2> "$out/native.err"
run_java DifferentialCheck > "$out/java.out" 2> "$out/java.err"
diff -u "$out/native.out" "$out/java.out"
diff -u "$out/native.err" "$out/java.err"
echo 'diff-test: native and JVM vectors match, including 2048 calls across 8 concurrent threads'
