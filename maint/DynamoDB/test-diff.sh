#!/usr/bin/env bash
# Compare the generated conditions with Lean's C backend, in a strict evaluator and in moto.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran} --lang dynamodb"
PACKAGE="$ROOT/langs/DynamoDB"
OUT="$PACKAGE/test-out"

mkdir -p "$OUT"
"$PACKAGE/.lake/build/bin/dynamodb-oracle" > "$OUT/oracle.json"
python3 "$ROOT/maint/DynamoDB/run-diff.py" "$CLI" "$PACKAGE" "$OUT/oracle.json"
python3 "$ROOT/maint/DynamoDB/test-live-script.py" --cli "${CLI% --lang dynamodb}"
