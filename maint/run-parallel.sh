#!/usr/bin/env bash
# Run independent commands at the same time: run-parallel.sh [--jobs N] <command> [<command>...]
# Each argument is a command line for bash, such as "maint/test-csimp.sh .lake/build/bin/leanfran ruby". --jobs, or
# JOBS without it, sets how many run at a time (2 by default). Every command runs to its end. Their outputs follow in
# the order of the arguments, and the status is 1 when a command fails.
# The commands need files of their own. They share TMPDIR, where Mix keeps the locks of its builds. Run scripts that
# measure time on their own. This script also runs with Bash 3.2 of macOS.
set -euo pipefail

usage() {
    echo 'usage: maint/run-parallel.sh [--jobs N] <command> [<command>...]' >&2
    exit 2
}
workers=${JOBS:-2}
case ${1:-} in
    --jobs) workers=${2:-}; shift; shift || usage ;;
    --jobs=*) workers=${1#--jobs=}; shift ;;
    -*) usage ;;
esac
[[ $# -gt 0 ]] || usage
[[ $workers =~ ^[1-9][0-9]*$ ]] || { echo "run-parallel.sh: the number of jobs must be a positive integer, found '$workers'" >&2; exit 2; }
commands=("$@")
if [[ $workers -gt $# ]]; then workers=$#; fi

work=$(mktemp -d)
pids=()
finish() {
    local pid
    for pid in ${pids[@]+"${pids[@]}"}; do kill -TERM -- "-$pid" 2>/dev/null || true; done
    for pid in ${pids[@]+"${pids[@]}"}; do wait "$pid" 2>/dev/null || true; done
    rm -rf "$work"
}
trap finish EXIT
trap 'exit 129' HUP
trap 'exit 130' INT
trap 'exit 143' TERM

# A worker takes the next command that has no directory yet.
worker() {
    local index=0 status start
    while [[ $index -lt ${#commands[@]} ]]; do
        if mkdir "$work/$index" 2>/dev/null; then
            status=0
            start=$SECONDS
            bash -c "${commands[$index]}" >"$work/$index/output" 2>&1 </dev/null || status=$?
            echo "$status $((SECONDS - start))" >"$work/$index/result"
        fi
        index=$((index + 1))
    done
}

# With job control each worker leads a process group, which `finish` stops as a whole.
set -m
index=0
while [[ $index -lt $workers ]]; do
    worker &
    pids+=("$!")
    index=$((index + 1))
done
set +m
for pid in "${pids[@]}"; do wait "$pid" || true; done
pids=()

failed=0
index=0
for command in "${commands[@]}"; do
    status=unknown seconds=0
    if [[ -f $work/$index/result ]]; then read -r status seconds <"$work/$index/result"; fi
    if [[ $status == 0 ]]; then
        echo "run-parallel.sh: passed in ${seconds}s: $command"
    else
        echo "run-parallel.sh: failed with status $status in ${seconds}s: $command"
        failed=$((failed + 1))
    fi
    if [[ -f $work/$index/output ]]; then cat "$work/$index/output"; fi
    index=$((index + 1))
done
if [[ $failed -gt 0 ]]; then
    echo "run-parallel.sh: $failed of ${#commands[@]} commands failed" >&2
    exit 1
fi
