#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
ORACLE="$ROOT/langs/SQL/.lake/build/bin/sql-samples-oracle"
ORDERS="$ROOT/langs/SQL/samples/orders"
OUT="$ROOT/langs/SQL/test-out/samples"

mkdir -p "$OUT"
"$ORACLE" > "$OUT/orders.json"

"$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-ddl.py" postgresql "$ORDERS" "$OUT/orders.json"
python3 "$ROOT/maint/SQL/run-ddl.py" sqlite "$ORDERS" "$OUT/orders.json"

# Verify two independent temporary PostgreSQL clusters run concurrently without port conflict.
"$ROOT/maint/SQL/with-postgres.sh" psql -X -q -A -t -c "SELECT 1" > "$OUT/pg-par-1.txt" &
p1=$!
"$ROOT/maint/SQL/with-postgres.sh" psql -X -q -A -t -c "SELECT 2" > "$OUT/pg-par-2.txt" &
p2=$!
wait "$p1"
wait "$p2"
test "$(cat "$OUT/pg-par-1.txt")" = "1"
test "$(cat "$OUT/pg-par-2.txt")" = "2"
echo "PostgreSQL 18.7 parallel temp clusters OK"
