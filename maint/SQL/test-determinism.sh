#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran}"
SQL_DIR="$ROOT/langs/SQL"

tmp=$(mktemp -d "${TMPDIR:-/tmp}/lfsql-det.XXXXXX")
trap 'rm -rf "$tmp"' EXIT

run_twice() {
    local name=$1
    shift
    local d1="$tmp/${name}_1"
    local d2="$tmp/${name}_2"
    mkdir -p "$d1" "$d2"
    (cd "$d1" && lake -d "$SQL_DIR" env "$CLI" --lang sql module generate "$@" --output-file out.sql > summary.json)
    (cd "$d2" && lake -d "$SQL_DIR" env "$CLI" --lang sql module generate "$@" --output-file out.sql > summary.json)
    cmp "$d1/out.sql" "$d2/out.sql"
    cmp "$d1/summary.json" "$d2/summary.json"
}

run_twice pg_func --module-name LeanSqlTest.Operations --namespace Operations --dialect postgresql --roots Operations.int32Add Operations.stringLt Operations.optionInt32
run_twice lite_expr --module-name LeanSqlTest.Operations --namespace Operations --dialect sqlite --mode expr --roots Operations.int32Add
run_twice lite_check --module-name LeanSqlTest.Operations --namespace Operations --dialect sqlite --mode check --roots Operations.stringLt

# Also check --batch determinism
cat > "$tmp/batch.json" <<'JSON'
[
  {"module":"LeanSqlTest.Operations","namespace":"Operations","roots":["Operations.int32Add"],"dialect":"sqlite","mode":"expr","output_file":"a.sql"},
  {"module":"LeanSqlTest.Operations","namespace":"Operations","roots":["Operations.stringLt"],"dialect":"sqlite","mode":"check","output_file":"b.sql"}
]
JSON
mkdir -p "$tmp/b1" "$tmp/b2"
(cd "$tmp/b1" && lake -d "$SQL_DIR" env "$CLI" --lang sql module generate --batch "$tmp/batch.json" > summary.json)
(cd "$tmp/b2" && lake -d "$SQL_DIR" env "$CLI" --lang sql module generate --batch "$tmp/batch.json" > summary.json)
cmp "$tmp/b1/a.sql" "$tmp/b2/a.sql"
cmp "$tmp/b1/b.sql" "$tmp/b2/b.sql"
cmp "$tmp/b1/summary.json" "$tmp/b2/summary.json"

echo "test-determinism.sh: OK"
