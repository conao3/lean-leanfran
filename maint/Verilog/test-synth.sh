#!/usr/bin/env bash
# Synthesize every generated module with Yosys: no error, no latch, no asynchronous load. Print the cells and the longest topological path.
set -euo pipefail
"$(dirname "$0")/generate.sh"
cd "$(dirname "$0")/../../langs/Verilog"
../../maint/Verilog/synth.sh test-out/synth test-out/Vectors.v test-out/Machines.v
modules=$(cat test-out/Vectors.v test-out/Machines.v | grep -c '^module ')
found=$(wc -l < test-out/synth/report)
if [[ $modules -ne $found ]]; then
    echo "test-synth.sh: synthesized $found of $modules modules" >&2
    exit 1
fi

# The checks reject a latch and a register whose asynchronous reset loads an input.
rejects() {
    local module=$1 reason=$2
    if ../../maint/Verilog/synth.sh test-out/synth-invalid "../../maint/Verilog/invalid/$module.v" > /dev/null 2>&1; then
        echo "test-synth.sh: $module passed the checks" >&2
        exit 1
    fi
    if ! grep -Eq "$reason" "test-out/synth-invalid/$module.log"; then
        tail -n 20 "test-out/synth-invalid/$module.log" >&2
        echo "test-synth.sh: $module failed for another reason" >&2
        exit 1
    fi
}
rejects latch 'is a latch of type .dlatch'
rejects async_load '^async_load/.procdff'

echo "test-synth.sh: $modules modules without latches"
