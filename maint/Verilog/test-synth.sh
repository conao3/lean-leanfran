#!/usr/bin/env bash
# Synthesize every generated module with Yosys: no error, no latch, no asynchronous load, an equivalent netlist, and
# at most the cells and levels of the limits.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
out=test-out/synth
maint=../../maint/Verilog
"$maint/generate.sh" "$out"
"$maint/synth.sh" "$out/netlists" "$maint/limits/tests.txt" "$out"/{Vectors,Dividers,Machines}.v
modules=$(cat "$out"/*.v | grep -c '^module ')
found=$(wc -l < "$out/netlists/report")
if [[ $modules -ne $found ]]; then
    echo "test-synth.sh: synthesized $found of $modules modules" >&2
    exit 1
fi

# rejects <name> <reason> <limits> <file>: the checks fail with the reason
rejects() {
    if "$maint/synth.sh" "$out/$1" "$3" "$4" > "$out/$1.log" 2>&1; then
        echo "test-synth.sh: $1 passed the checks" >&2
        exit 1
    fi
    if ! cat "$out/$1.log" "$out/$1"/*.log | grep -Eq "$2"; then
        cat "$out/$1.log" >&2
        echo "test-synth.sh: $1 failed for another reason" >&2
        exit 1
    fi
}
rejects latch 'is a latch of type .dlatch' /dev/null "$maint/invalid/latch.v"
rejects async_load '^async_load/.procdff' /dev/null "$maint/invalid/async_load.v"
echo "counter generic 1 1" > "$out/one.txt"
rejects over_limit 'generic has [0-9]+ cells and [0-9]+ levels, more than 1 and 1' \
    "$out/one.txt" samples/counter/generated/counter.v

equivalent=$(grep -c ' equivalent' "$out/netlists/report")
echo "test-synth.sh: $modules modules without latches, $equivalent proved equivalent to their netlists"
