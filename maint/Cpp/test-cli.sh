#!/usr/bin/env bash
# Compares the command line of `leanfran --lang cpp` with maint/cli-expect/cpp.txt, and the generator version with that
# of the runtime: test-cli.sh <path to leanfran>. maint/test-cli.sh checks the other languages and the shared commands.
set -euo pipefail

leanfran=$(realpath "${1:?usage: maint/Cpp/test-cli.sh <path to leanfran>}")
root=$(cd "$(dirname "$0")/../.." && pwd)
cli_expect_name=test-cli.sh
# shellcheck source=maint/cli-expect/lib.sh
source "$root/maint/cli-expect/lib.sh"
# shellcheck source=maint/Cpp/no-gcc.sh
source "$root/maint/Cpp/no-gcc.sh"
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
no_gcc "$scratch/no-gcc"

"$leanfran" --lang cpp module generate --help
version=$(sed -n 's/^#define LEANFRAN_CPP_GENERATOR_VERSION //p' "$root/langs/Cpp/include/leanfran/version.hpp")
[[ $version =~ ^[0-9]+$ ]] || cli_expect_fail "version.hpp has no generator version: '$version'"
# The output of --lang cpp <flag> and <flag> --lang cpp must be the same.
for flag in --version --generator-version --help; do
    first_status=0 second_status=0
    first=$("$leanfran" --lang cpp "$flag" 2>&1) || first_status=$?
    second=$("$leanfran" "$flag" --lang cpp 2>&1) || second_status=$?
    cli_expect_count=$((cli_expect_count + 1))
    [[ $first == "$second" && $first_status == 0 && $second_status == 0 ]] ||
        cli_expect_fail "--lang cpp $flag: '$first' ($first_status) before the flag, '$second' ($second_status) after it"
    if [[ $flag == --generator-version && $first != "$version" ]]; then
        cli_expect_fail "--generator-version printed '$first', version.hpp has '$version'"
    fi
done
cli_expect_run "$root/maint/cli-expect/cpp.txt" leanfran "$leanfran" --lang cpp
if no_gcc_started; then cli_expect_fail 'a command started a compiler of GCC'; fi

if ((cli_expect_failures > 0)); then
    echo "test-cli.sh: $cli_expect_failures of $cli_expect_count checks failed" >&2
    exit 1
fi
echo "test-cli.sh: cpp: $cli_expect_count checks passed"
