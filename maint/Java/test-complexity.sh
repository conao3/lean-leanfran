#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

lake build LeanJavaTest.Complexity
roots=(arrayPush arraySet stringPush stringAppend bytePush byteSet structArrayPush)
generate_java LeanJavaTest.Complexity io.github.conao3.leanfran.test.complexity "$out/gen" \
    "${roots[@]}" > "$out/summary.json"
compile_java "$out/gen" src/test/java/ComplexityCheck.java
for mode in "${roots[@]}"; do
    run_java -Xms256m -Xmx512m -XX:+UseSerialGC ComplexityCheck "$mode"
done
