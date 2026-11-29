#!/usr/bin/env bash
# Compare the command line of leanfran with maint/cli-expect: test-cli.sh <path to leanfran>
# maint/cli-expect/leanfran.txt holds the lines without --lang and maint/cli-expect/<language>.txt the lines of
# `leanfran --lang <language>`; a language without a file is skipped. maint/cli-expect/lib.sh describes the lines.
set -euo pipefail

leanfran=${1:?usage: maint/test-cli.sh <path to leanfran>}
leanfran=$(cd "$(dirname "$leanfran")" && pwd)/$(basename "$leanfran")
here=$(cd "$(dirname "$0")" && pwd)
cli_expect_name=test-cli.sh
# shellcheck source=cli-expect/lib.sh
source "$here/cli-expect/lib.sh"

# The output of --lang <language> <flag> and <flag> --lang <language> must be the same.
same() {
    local lang=$1 flag=$2 first second first_status=0 second_status=0
    first=$("$leanfran" --lang "$lang" "$flag" 2>&1) || first_status=$?
    second=$("$leanfran" "$flag" --lang "$lang" 2>&1) || second_status=$?
    cli_expect_count=$((cli_expect_count + 1))
    if [[ $first != "$second" || $first_status != "$second_status" ]]; then
        cli_expect_fail "--lang $lang $flag: '$first' ($first_status) before the flag, '$second' ($second_status) after it"
    elif [[ $first_status != 0 ]]; then
        cli_expect_fail "--lang $lang $flag: expected status 0, found $first_status"
    fi
}

for lang in rust python typescript clojure php go c; do
    same "$lang" --version
done
for lang in rust python typescript clojure php go c; do
    printed=$("$leanfran" --lang "$lang" --generator-version)
    [[ $printed =~ ^[0-9]+$ ]] || cli_expect_fail "--lang $lang --generator-version printed '$printed'"
    same "$lang" --generator-version
done

cli_expect_run "$here/cli-expect/leanfran.txt" leanfran "$leanfran"
skipped=()
for lang in rust python typescript clojure php go c; do
    if [[ -f $here/cli-expect/$lang.txt ]]; then
        cli_expect_run "$here/cli-expect/$lang.txt" leanfran "$leanfran" --lang "$lang"
    else
        skipped+=("$lang")
    fi
done

if [[ $cli_expect_failures -gt 0 ]]; then
    echo "test-cli.sh: $cli_expect_failures of $cli_expect_count checks failed" >&2
    exit 1
fi
note=
if [[ ${#skipped[@]} -gt 0 ]]; then note=" (no expectation file: ${skipped[*]})"; fi
echo "test-cli.sh: $cli_expect_count checks passed$note"
