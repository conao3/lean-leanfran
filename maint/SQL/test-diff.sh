#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran}"
ORACLE="$ROOT/langs/SQL/.lake/build/bin/sql-oracle"
OUT="$ROOT/langs/SQL/test-out"

mkdir -p "$OUT"
"$ORACLE" > "$OUT/oracle.json"

"$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-diff.py" postgresql "$CLI" "$ROOT/langs/SQL" "$OUT/oracle.json"
python3 "$ROOT/maint/SQL/run-diff.py" sqlite "$CLI" "$ROOT/langs/SQL" "$OUT/oracle.json"
