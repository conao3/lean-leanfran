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

# Verify two independent temporary PostgreSQL clusters run concurrently without port conflict,
# including one with a TMPDIR longer than Linux's 107-byte sun_path limit.
LONG_TMP="$OUT/very_long_tmpdir_name_exceeding_one_hundred_seven_bytes_for_unix_socket_path_limit_verification_test"
mkdir -p "$LONG_TMP"
TMPDIR="$LONG_TMP" "$ROOT/maint/SQL/with-postgres.sh" psql -X -q -A -t -c "SELECT 1" > "$OUT/pg-par-1.txt" &
p1=$!
"$ROOT/maint/SQL/with-postgres.sh" psql -X -q -A -t -c "SELECT 2" > "$OUT/pg-par-2.txt" &
p2=$!
wait "$p1"
wait "$p2"
rmdir "$LONG_TMP" 2>/dev/null || true
test "$(cat "$OUT/pg-par-1.txt")" = "1"
test "$(cat "$OUT/pg-par-2.txt")" = "2"
echo "PostgreSQL parallel temp clusters (including long TMPDIR) OK"
