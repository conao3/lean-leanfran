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

# run-ddl.py reports a wrong call, a schema that does not load, a wrong result and a file without the check of the path.
expect_failure() {
    local status=$1 message=$2 rc=0
    shift 2
    "$@" > "$OUT/failure.txt" 2>&1 || rc=$?
    if [ "$rc" -ne "$status" ] || ! grep -qF -- "$message" "$OUT/failure.txt"; then
        echo "expected the status $status with '$message' from: $*" >&2
        cat "$OUT/failure.txt" >&2
        exit 1
    fi
}
run_ddl() { python3 "$ROOT/maint/SQL/run-ddl.py" "$@"; }

BROKEN="$OUT/broken"
rm -rf "$BROKEN"
mkdir -p "$BROKEN"
for name in schema unchecked; do
    mkdir "$BROKEN/$name"
    cp -r "$ORDERS/generated" "$ORDERS/schema.pg.sql" "$ORDERS/schema.sqlite.sql" "$BROKEN/$name/"
done
echo "CREATE TABLE;" > "$BROKEN/schema/schema.pg.sql"
echo "CREATE TABLE;" > "$BROKEN/schema/schema.sqlite.sql"
sed -i.orig '/^SELECT /d' "$BROKEN/unchecked/generated/orders.pg.sql"
if cmp -s "$BROKEN/unchecked/generated/orders.pg.sql" "$ORDERS/generated/orders.pg.sql"; then
    echo "generated/orders.pg.sql has no check of search_path" >&2
    exit 1
fi
python3 - "$OUT/orders.json" "$BROKEN/orders.json" <<'PY'
import json
import sys

with open(sys.argv[1], encoding="utf-8") as fh:
    doc = json.load(fh)
functions = {f["name"]: f["vectors"] for f in doc["functions"]}
valid = [v["expected"]["bool"] for v in functions["order_valid"]].index(True)
expected = functions["order_total"][valid]["expected"]
expected["int"] = str(int(expected["int"]) + 1)
with open(sys.argv[2], "w", encoding="utf-8") as fh:
    json.dump(doc, fh)
PY

expect_failure 2 "usage: run-ddl.py" run_ddl
expect_failure 2 "usage: run-ddl.py" run_ddl mysql "$ORDERS" "$OUT/orders.json"
expect_failure 1 "SQLite schema.sqlite.sql failed" run_ddl sqlite "$BROKEN/schema" "$OUT/orders.json"
expect_failure 1 "SQLite orders.order_total mismatch" run_ddl sqlite "$ORDERS" "$BROKEN/orders.json"
expect_failure 1 "PG schema.pg.sql failed" \
    "$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-ddl.py" postgresql "$BROKEN/schema" "$OUT/orders.json"
expect_failure 1 "PG orders.total mismatch" \
    "$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-ddl.py" postgresql "$ORDERS" "$BROKEN/orders.json"
expect_failure 1 "PG accepted the search_path hostile, pg_catalog" \
    "$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-ddl.py" postgresql "$BROKEN/unchecked" "$OUT/orders.json"
echo "run-ddl.py failures OK"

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
