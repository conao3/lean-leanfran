#!/usr/bin/env bash
# Check one compiler with every language: check-compiler-integration.sh [--skip-embed] [<path to leanfran>]
# Without a path, the script builds .#leanfran and checks result/bin/leanfran.
# The command-line tools of the languages do not use the compiler, so their builds run beside the one of .#leanfran.
# maint/test-embed.sh, which uses the executables of .lake/build, runs beside the builds and the other checks.
# --skip-embed leaves it out.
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

# start <name> <command...>: run the command beside the others. finish waits for all of them and prints their outputs
# in the order of the starts.
names=()
pids=()
start() {
    timed "$@" > "$log/$1.log" 2>&1 &
    names+=("$1")
    pids+=("$!")
}
finish() {
    local index status=0
    for index in "${!pids[@]}"; do
        wait "${pids[$index]}" || status=1
        cat "$log/${names[$index]}.log"
    done
    names=()
    pids=()
    return "$status"
}

# The command-line tools of the languages do not depend on each other. Each build writes to its own directory.
build_hosts() {
    start java make -C langs/Java jar
    start swift make -C langs/Swift cli
    start csharp make -C langs/CSharp cli
    start zig make -C langs/Zig cli
    start kotlin make -C langs/Kotlin jar-bundle
    start elixir env -C langs/Elixir mix compile --warnings-as-errors
    start php env -C langs/PHP composer install --no-interaction
    finish
}

export log
if $embed; then
    timed test-embed.sh nix develop .#c -c maint/test-embed.sh > "$log/embed.log" 2>&1 &
    embed_pid=$!
fi
timed 'host builds' nix develop .#integration -c bash -euo pipefail -c \
    "names=() pids=()"$'\n'"$(declare -f timed start finish build_hosts)"$'\nbuild_hosts' > "$log/hosts.log" 2>&1 &
hosts_pid=$!

status=0
if [[ -z $leanfran ]]; then
    if timed 'nix build' nix build .#leanfran; then leanfran=$PWD/result/bin/leanfran; else status=1; fi
fi
hosts=true
wait "$hosts_pid" || { hosts=false; status=1; }
cat "$log/hosts.log"

if [[ -n $leanfran ]]; then
    start test-cli.sh maint/test-cli.sh "$leanfran"
    start check-skills.py python3 maint/check-skills.py "$leanfran"
    start test-generate.sh nix develop .#go -c maint/test-generate.sh "$leanfran" go
    if $hosts; then start test-status.sh nix develop .#integration -c maint/test-status.sh "$leanfran"; fi
    finish || status=1
    if $hosts; then
        timed test-all-languages.sh nix develop .#integration -c maint/test-all-languages.sh "$leanfran" || status=1
    fi
fi
if $embed; then
    wait "$embed_pid" || status=1
    cat "$log/embed.log"
fi
exit "$status"
