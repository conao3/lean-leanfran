#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran}"
SQL_DIR="$ROOT/langs/SQL"

tmp=$(mktemp -d "${TMPDIR:-/tmp}/lfsql-reject.XXXXXX")
trap 'rm -rf "$tmp"' EXIT

check_reject() {
    local root_name=$1
    local dialect=$2
    local mode=$3
    local expect_reason=$4
    local out_new="$tmp/${root_name//./_}.${dialect}.${mode}.new.sql"
    local out_keep="$tmp/${root_name//./_}.${dialect}.${mode}.keep.sql"
    local sentinel="$tmp/sentinel.expected"
    printf 'SENTINEL\n' > "$sentinel"
    cp "$sentinel" "$out_keep"

    for fmt in text json; do
        local target="$out_new"
        if [[ $fmt == json ]]; then target="$out_keep"; fi
        local err_file="$tmp/stderr.txt"
        local out_file="$tmp/stdout.txt"
        local rc=0
        lake -d "$SQL_DIR" env "$CLI" --lang sql module generate \
            --module-name LeanSqlTest.Rejected \
            --roots "$root_name" \
            --dialect "$dialect" \
            --mode "$mode" \
            --output "$fmt" \
            --output-file "$target" \
            >"$out_file" 2>"$err_file" || rc=$?
        if [[ $rc -ne 254 ]]; then
            echo "test-reject: expected exit 254 for $root_name ($dialect/$mode/$fmt), got $rc" >&2
            cat "$err_file" >&2
            exit 1
        fi
        local first_line
        first_line=$(head -n 1 "$err_file")
        local prefix="leanfran: LeanSqlTest.Rejected: ${root_name}: "
        if [[ $first_line != "$prefix"* ]]; then
            echo "test-reject: unexpected diagnostic prefix for $root_name ($dialect/$mode/$fmt): $first_line" >&2
            exit 1
        fi
        local reason="${first_line#"$prefix"}"
        if [[ $reason != *"$expect_reason"* ]]; then
            echo "test-reject: expected reason containing '$expect_reason' for $root_name ($dialect/$mode/$fmt), got '$reason'" >&2
            exit 1
        fi
        if [[ $fmt == json ]]; then
            python3 - "$out_file" "$expect_reason" <<'PY'
import json, sys
doc = json.load(open(sys.argv[1], encoding="utf-8"))
assert isinstance(doc, list) and len(doc) == 1, f"bad summary: {doc}"
err = doc[0].get("error")
assert err and err.get("code") == 254, f"expected error.code=254: {doc}"
assert sys.argv[2] in err.get("message", ""), f"expected {sys.argv[2]!r} in {err}"
PY
        fi
    done

    if [[ -e $out_new ]]; then
        echo "test-reject: output file was created on failure for $root_name" >&2
        exit 1
    fi
    if ! cmp -s "$sentinel" "$out_keep"; then
        echo "test-reject: existing sentinel file was modified on failure for $root_name" >&2
        exit 1
    fi
}

check_reject "Rejected.float" postgresql function "Float"
check_reject "Rejected.uint64" postgresql function "UInt64"
check_reject "Rejected.optionOption" postgresql function "may be in an"
check_reject "Rejected.hole" postgresql function "sorry"
check_reject "Rejected.proofHole" postgresql function "sorry"
check_reject "Rejected.reservedSelect" postgresql function "is an SQL keyword"
check_reject "Rejected.systemRowid" postgresql function "is the name of a system column"
check_reject "Rejected.nulLiteral" postgresql function "U+0000"
check_reject "Rejected.wideMul" sqlite expr "64"
check_reject "Rejected.checkInt32" sqlite check "Bool"
check_reject "Rejected.checkOption" sqlite check "Bool"
check_reject "Rejected.doubling" postgresql function "nodes"

echo "test-reject.sh: OK"
