#!/usr/bin/env bash
set -euo pipefail
source "$(dirname "$0")/test-common.sh"

lake build LeanJavaTest.Boundaries
"$compiler" --lang java module generate --module-name LeanJavaTest.Boundaries \
    --search-path .lake/build/lib/lean ../../.lake/build/lib/lean --output-dir "$out/gen" \
    --java-package boundary --facade Extra > "$out/boundaries.json"
grep -Eq '"name":"LeanJavaTest.Boundaries.unsupportedIO","reason":"[^"]*IO' "$out/boundaries.json"
grep -Fq '"lean":"LeanJavaTest.Boundaries.bytes","name":"bytes"' "$out/boundaries.json"
compile_java "$out/gen" src/test/java/BoundaryCheck.java src/test/java/SchemaCheck.java
run_java BoundaryCheck "$out" | diff -u <(printf 'hello 🌱\nJava extended boundary checks passed\n') -
run_java SchemaCheck | python3 ../../maint/Java/test-schema.py
