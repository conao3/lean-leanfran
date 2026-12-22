#!/usr/bin/env bash
# Compare the generated modules in Verilator with Lean's C backend on edge cases, random inputs and clocked runs.
set -euo pipefail
"$(dirname "$0")/generate.sh"
cd "$(dirname "$0")/../../langs/Verilog"
rm -rf test-out/verilator
mkdir -p test-out/verilator
python3 ../../maint/Verilog/testbench.py verilator test-out/verilator test-out/Vectors.json test-out/Machines.json
verilator --language 1364-2001 --cc --exe --build -j 4 -Wall -Wno-DECLFILENAME -Wno-UNUSEDSIGNAL --top-module top \
    --Mdir test-out/verilator/obj_dir test-out/verilator/top.v test-out/Vectors.v test-out/Machines.v \
    "$PWD/test-out/verilator/main.cpp" > test-out/verilator/build.log 2>&1 || {
    cat test-out/verilator/build.log >&2
    exit 1
}
.lake/build/bin/verilog-oracle "${LEANFRAN_RUNS:-2000}" > test-out/expected
test-out/verilator/obj_dir/Vtop < test-out/expected > test-out/actual
if ! cmp -s test-out/expected test-out/actual; then
    diff test-out/expected test-out/actual | head -n 40 >&2 || true
    echo "test-diff.sh: the generated modules differ from Lean" >&2
    exit 1
fi
# The results in known.txt are computed by hand and check the oracle.
while read -r vector; do
    if ! grep -Fxq "$vector" test-out/expected; then
        echo "test-diff.sh: no vector '$vector'" >&2
        exit 1
    fi
done < ../../maint/Verilog/known.txt
python3 - test-out/expected test-out/Vectors.json test-out/Machines.json <<'PY'
import json
import sys

expected, *summaries = sys.argv[1:]
modules = {m["name"] for path in summaries for m in json.load(open(path))[0]["data"]["modules"]}
lines = [line.split(" ", 2) for line in open(expected)]
tested = {line[0] for line in lines}
if tested != modules:
    sys.exit(f"test-diff.sh: modules without vectors or vectors without module: {sorted(tested ^ modules)}")
print(f"test-diff.sh: {len(modules)} modules, {sum(l[1] == '1' for l in lines)} vectors, 0 differences")
PY
