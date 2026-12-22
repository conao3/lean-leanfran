#!/usr/bin/env bash
# Compare the generated modules in Verilator with Lean's C backend on edge cases, random inputs, every input of at most
# 16 bits, and clocked runs with resets and idle cycles.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
out=test-out/diff
../../maint/Verilog/generate.sh "$out"
.lake/build/bin/verilog-oracle "${LEANFRAN_RUNS:-2000}" > "$out/expected"
../../maint/Verilog/simulate.sh verilator "$out/verilator" "$out/expected" "$out"/{Vectors,Dividers,Machines}.json
# The results in known.txt are computed by hand and check the oracle.
while read -r vector; do
    if ! grep -Fxq "$vector" "$out/expected"; then
        echo "test-diff.sh: no vector '$vector'" >&2
        exit 1
    fi
done < ../../maint/Verilog/known.txt
