#!/usr/bin/env bash
# Check one compiler with every language: check-compiler-integration.sh [<path to leanfran>]
# Without a path, the script builds .#leanfran and checks result/bin/leanfran.
# maint/test-embed.sh, which uses the executables of .lake/build, runs beside the build and the other checks.
# A failed check does not stop the checks after it. The exit status is 0 when all of them pass.
set -euo pipefail

if [[ $# -gt 1 ]]; then
    echo 'usage: maint/check-compiler-integration.sh [<path to leanfran>]' >&2
    exit 2
fi
leanfran=
if [[ $# == 1 ]]; then leanfran=$(realpath "$1"); fi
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

# The command-line tools of the languages do not depend on each other. Each build writes to its own directory.
build_hosts() {
    local names=() pids=() index status=0
    start_host() {
        local name=$1
        shift
        timed "$name" "$@" > "$log/$name.log" 2>&1 &
        names+=("$name")
        pids+=("$!")
    }
    start_host java make -C langs/Java jar
    start_host swift make -C langs/Swift cli
    start_host csharp make -C langs/CSharp cli
    start_host zig make -C langs/Zig cli
    start_host kotlin make -C langs/Kotlin jar-bundle
    start_host elixir env -C langs/Elixir mix compile --warnings-as-errors
    start_host php env -C langs/PHP composer install --no-interaction
    for index in "${!pids[@]}"; do
        wait "${pids[$index]}" || status=1
        cat "$log/${names[$index]}.log"
    done
    return "$status"
}

integration() {
    timed 'host builds' build_hosts
    timed test-status.sh maint/test-status.sh "$leanfran"
    timed test-all-languages.sh maint/test-all-languages.sh "$leanfran"
}

timed test-embed.sh nix develop .#c -c maint/test-embed.sh > "$log/embed.log" 2>&1 &
embed_pid=$!
status=0
if [[ -z $leanfran ]]; then
    if timed 'nix build' nix build .#leanfran; then leanfran=$PWD/result/bin/leanfran; else status=1; fi
fi
if [[ -n $leanfran ]]; then
    timed test-cli.sh maint/test-cli.sh "$leanfran" || status=1
    timed check-skills.py python3 maint/check-skills.py "$leanfran" || status=1
    timed test-generate.sh nix develop .#go -c maint/test-generate.sh "$leanfran" go || status=1
    export leanfran log
    nix develop .#integration -c bash -euo pipefail -c \
        "$(declare -f timed build_hosts integration)"$'\nintegration' || status=1
fi
wait "$embed_pid" || status=1
cat "$log/embed.log"
exit "$status"
