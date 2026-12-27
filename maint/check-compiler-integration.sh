#!/usr/bin/env bash
# Check one compiler with every language: check-compiler-integration.sh [--skip-embed] [<path to leanfran>]
# Without a path, the script builds .#leanfran and checks the leanfran of that package.
#
# The checks have three phases:
#   1. The build of .#leanfran, on its own.
#   2. The command-line tools and the packages of the languages, which do not use the compiler, beside the checks that
#      need only the compiler.
#   3. The checks that need the compiler and the languages.
# maint/test-embed.sh, which uses the executables of .lake/build, runs beside the phases 2 and 3. --skip-embed leaves
# it out.
# A failed check does not stop the other checks. The exit status is 0 when all of them pass.
set -euo pipefail

usage='usage: maint/check-compiler-integration.sh [--skip-embed] [<path to leanfran>]'
embed=true
leanfran=
while [[ $# -gt 0 ]]; do
    case $1 in
        --skip-embed) embed=false ;;
        -h | --help) echo "$usage"; exit ;;
        *)
            if [[ -z $1 || $1 == -* || -n $leanfran ]]; then echo "$usage" >&2; exit 2; fi
            leanfran=$(realpath "$1")
            ;;
    esac
    shift
done
cd "$(dirname "$0")/.."

log=$(mktemp -d)
trap 'rm -rf -- "$log"' EXIT

# timed <name> <command...>: run the command and print its exit status and its time.
timed() {
    local name=$1 start=$SECONDS code=0
    shift
    "$@" || code=$?
    echo "$name: exit status $code after $((SECONDS - start))s"
    return "$code"
}

# start <name> <command...>: run the command beside the others. finish waits for all of them, prints their outputs in
# the order of the starts, and adds the names of the failed ones to $failed.
names=()
pids=()
failed=()
start() {
    timed "$@" > "$log/$1.log" 2>&1 &
    names+=("$1")
    pids+=("$!")
}
finish() {
    local index
    for index in "${!pids[@]}"; do
        wait "${pids[$index]}" || failed+=("${names[$index]}")
        cat "$log/${names[$index]}.log"
    done
    names=()
    pids=()
}

# The command-line tools of the languages and what maint/test-status.sh and maint/test-all-languages.sh read of the
# packages. They do not depend on each other, and each writes to its own directories. The sample of PHP links to the
# package, so its installation follows that of the package.
host_builds=(
    'make -C langs/Kotlin jar-bundle'
    'make -C langs/Swift cli'
    'make -C langs/CSharp cli'
    'make -C langs/Zig cli'
    'env -C langs/Elixir mix compile --warnings-as-errors'
    'make -C langs/Java jar'
    'env -C langs/TypeScript pnpm install --frozen-lockfile && env -C langs/TypeScript node node_modules/vite-plus/bin/vp pack'
    'env -C langs/PHP composer install --no-interaction && env -C langs/PHP/samples/embed-range COMPOSER_DISABLE_NETWORK=1 composer install --no-interaction'
    'env -C langs/Python uv sync'
)
build_hosts() {
    nix develop .#integration -c maint/run-parallel.sh --jobs 3 "${host_builds[@]}"
}

# Phase 1. The path in the store does not change with the link `result`, which other builds replace.
if [[ -z $leanfran ]]; then
    if timed 'nix build' nix build .#leanfran; then
        leanfran=$(realpath result)/bin/leanfran
    else
        failed+=('nix build')
    fi
fi
if $embed; then
    timed test-embed.sh nix develop .#c -c maint/test-embed.sh > "$log/embed.log" 2>&1 &
    embed_pid=$!
fi

# Phase 2
start 'host builds' build_hosts
if [[ -n $leanfran ]]; then
    start test-cli.sh maint/test-cli.sh "$leanfran"
    start check-skills.py python3 maint/check-skills.py "$leanfran"
    start test-generate.sh nix develop .#go -c maint/test-generate.sh "$leanfran" go
fi
finish

# Phase 3
if [[ -n $leanfran && " ${failed[*]-} " != *' host builds '* ]]; then
    start test-status.sh nix develop .#integration -c \
        env LEANFRAN_HOSTS_BUILT=1 maint/test-status.sh "$leanfran"
    start test-all-languages.sh nix develop .#integration -c maint/test-all-languages.sh "$leanfran"
    finish
fi
if $embed; then
    wait "$embed_pid" || failed+=(test-embed.sh)
    cat "$log/embed.log"
fi
[[ ${#failed[@]} == 0 ]] || { printf 'check-compiler-integration.sh: failed: %s\n' "${failed[@]}" >&2; exit 1; }
