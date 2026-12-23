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
    local expect_sub=$4
    local out_new="$tmp/${root_name//./_}.${dialect}.${mode}.new.sql"
    local out_keep="$tmp/${root_name//./_}.${dialect}.${mode}.keep.sql"
    printf 'SENTINEL\n' > "$out_keep"

    for fmt in text json; do
        local target="$out_new"
        if [[ $fmt == json ]]; then target="$out_keep"; fi
        local err_file="$tmp/stderr.txt"
        local rc=0
        lake -d "$SQL_DIR" env "$CLI" --lang sql module generate \
            --module-name LeanSqlTest.Rejected \
            --roots "$root_name" \
            --dialect "$dialect" \
            --mode "$mode" \
            --output "$fmt" \
            --output-file "$target" \
            >/dev/null 2>"$err_file" || rc=$?
        if [[ $rc -ne 254 ]]; then
            echo "test-reject: expected exit 254 for $root_name ($dialect/$mode/$fmt), got $rc" >&2
            cat "$err_file" >&2
            exit 1
        fi
        if ! grep -Fq "$expect_sub" "$err_file"; then
            echo "test-reject: expected '$expect_sub' in stderr for $root_name ($dialect/$mode/$fmt)" >&2
            cat "$err_file" >&2
            exit 1
        fi
    done

    if [[ -e $out_new ]]; then
        echo "test-reject: output file was created on failure for $root_name" >&2
        exit 1
    fi
    if [[ "$(cat "$out_keep")" != "SENTINEL" ]]; then
        echo "test-reject: existing sentinel file was modified on failure for $root_name" >&2
        exit 1
    fi
}

check_reject "Rejected.float" postgresql function "Float"
check_reject "Rejected.uint64" postgresql function "UInt64"
check_reject "Rejected.optionOption" postgresql function "Option"
check_reject "Rejected.hole" postgresql function "sorry"
check_reject "Rejected.proofHole" postgresql function "sorry"
check_reject "Rejected.reservedSelect" postgresql function "reserved"
check_reject "Rejected.systemRowid" postgresql function "rowid"
check_reject "Rejected.nulLiteral" postgresql function "U+0000"
check_reject "Rejected.wideMul" sqlite expr "64"
check_reject "Rejected.checkInt32" sqlite check "Bool"
check_reject "Rejected.checkOption" sqlite check "Bool"
check_reject "Rejected.doubling" postgresql function "nodes"

echo "test-reject.sh: OK"
