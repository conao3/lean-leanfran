#!/usr/bin/env bash
# Check maint/run-parallel.sh: the order of the outputs, the status, the number of jobs and an interruption.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
run=$here/run-parallel.sh
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
unset JOBS

fail() {
    echo "test-run-parallel.sh: $*" >&2
    cat out err >&2
    exit 1
}
# expect <status> <argument>...
expect() {
    local expected=$1 status=0
    shift
    bash "$run" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}
outputs() { grep -v '^run-parallel.sh: ' out | paste -sd ' ' - || true; }

expect 0 'sleep 0.5; echo first' "printf '%s\n' 'a  b' >&2" 'echo third'
[[ $(outputs) == 'first a  b third' ]] || fail 'the outputs are not in the order of the arguments'

expect 1 'echo first; exit 3' 'echo second' 'sleep 0.2; echo third; false' 'echo fourth'
[[ $(outputs) == 'first second third fourth' ]] || fail 'a failure stopped another command'
grep -q '^run-parallel.sh: failed with status 3 in [0-9]*s: echo first; exit 3$' out || fail 'no status of the failed command'
grep -Fxq 'run-parallel.sh: 2 of 4 commands failed' err || fail 'no number of the failed commands'

# Each command records how many run at the same time.
count='mkdir running.$$; ls -d running.* | wc -l >>counts; sleep 0.5; rmdir running.$$'
most() { sort -n counts | tail -n 1 | tr -d ' '; }
for case in '2 ' '1 --jobs 1' '3 --jobs=3'; do
    rm -f counts
    # shellcheck disable=SC2086
    expect 0 ${case#* } "$count" "$count" "$count" "$count"
    [[ $(most) == "${case%% *}" ]] || fail "$(most) commands at a time with '${case#* }'"
done
rm counts
JOBS=1 expect 0 "$count" "$count"
[[ $(most) == 1 ]] || fail 'JOBS does not set the number of jobs'

expect 2
expect 2 --jobs
expect 2 --jobs 0 true
expect 2 --jobs 2

# The commands and their children stop with the script.
bash "$run" 'sleep 30 & echo $! >child; wait' >out 2>err &
pid=$!
for _ in $(seq 100); do if [[ -s child ]]; then break; fi; sleep 0.1; done
kill -TERM "$pid"
status=0
wait "$pid" || status=$?
[[ $status == 143 ]] || fail "expected status 143 after TERM, found $status"
child=$(cat child)
[[ $child =~ ^[1-9][0-9]*$ ]] || fail 'missing child PID'
# An orphan can remain a zombie until its new parent reaps it.
check_stopped() {
    local state
    for _ in $(seq 50); do
        if ! kill -0 "$child" 2>/dev/null; then return; fi
        if state=$(ps -p "$child" -o state=); then
            if [[ $state == Z* ]]; then return; fi
        elif kill -0 "$child" 2>/dev/null; then
            fail 'cannot determine child state'
        else
            return 0
        fi
        sleep 0.02
    done
    fail 'a child of a command still runs'
}
check_stopped

echo 'test-run-parallel.sh: order, failures, number of jobs and interruption passed'
