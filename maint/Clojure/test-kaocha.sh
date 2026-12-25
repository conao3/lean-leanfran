#!/usr/bin/env bash
# Run a part of the Clojure tests as a worker with files of its own: test-kaocha.sh <worker> [<option of kaocha>...]
# Workers can run at the same time. Afterwards,
#   test-kaocha.sh --check (--focus|--skip) "<namespace>..." <worker>...
# fails unless the workers ran every test of these namespaces, or of all others, exactly once.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Clojure"
workers=test-out/kaocha

if [[ ${1:-} == --check ]]; then
    mode=$2 namespaces=$3
    shift 3
    work=$(mktemp -d)
    trap 'rm -rf "$work"' EXIT
    records=()
    tests=0 assertions=0
    for worker in "$@"; do
        records+=("$workers/$worker/tests.txt")
        read -r count _ asserted _ < <(grep -E '^[0-9]+ tests?, [0-9]+ assertions?, ' "$workers/$worker/output.txt")
        tests=$((tests + count)) assertions=$((assertions + asserted))
    done
    # A record lists the tests of all namespaces that its worker loaded. A worker without --focus loads all of them.
    sed 's/^[a-z]* //' "${records[@]}" | sort -u | awk -F/ -v mode="$mode" -v namespaces="$namespaces" '
        BEGIN { count = split(namespaces, names, " "); for (i = 1; i <= count; i++) listed[names[i]] = 1 }
        (mode == "--focus") == ($1 in listed)' >"$work/expected"
    sed -n 's/^run //p' "${records[@]}" | sort >"$work/run"
    if [[ $mode == --focus ]]; then
        for namespace in $namespaces; do
            grep -q "^$namespace/" "$work/expected" || { echo "test-kaocha.sh: no worker loads $namespace" >&2; exit 1; }
        done
    fi
    if [[ ! -s $work/expected ]] || ! diff -u "$work/expected" "$work/run" >&2; then
        echo "test-kaocha.sh: the workers $* do not run each of their tests exactly once" >&2
        exit 1
    fi
    [[ $tests == "$(wc -l <"$work/run")" ]] || { echo "test-kaocha.sh: kaocha counts $tests tests" >&2; exit 1; }
    echo "test-kaocha.sh: $tests tests, $assertions assertions in $# workers, each test once"
    exit
fi

worker=${1:?usage: maint/Clojure/test-kaocha.sh <worker> [<option of kaocha>...]}
shift
out=$workers/$worker
rm -rf "$out"
mkdir -p "$out"
TMPDIR=$(mktemp -d)
export TMPDIR
trap 'rm -rf "$TMPDIR"' EXIT
# kaocha loads all test namespaces, also those without a test of --focus.
focused=()
previous=
for argument in "$@"; do
    if [[ $previous == --focus ]]; then focused+=("${argument%%/*}"); fi
    previous=$argument
done
options=()
if [[ ${#focused[@]} -gt 0 ]]; then options=("-J-Dleanfran.test-namespaces=${focused[*]}"); fi
class_path=$(clojure -Spath -M:test)
# The tests compare long runs of generated code in this JVM, so it keeps the optimizing compiler.
clojure -J-Xmx1536m -J-XX:TieredStopAtLevel=4 -J-XX:-UsePerfData -J-Dleanfran.test-out="$out" -J-Djava.io.tmpdir="$TMPDIR" \
    "${options[@]}" -Scp "$out:$class_path" -M -m kaocha.runner --no-color --profiling-count 10 "$@" | tee "$out/output.txt"
