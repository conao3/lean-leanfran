#!/usr/bin/env bash
# Run the generated modules in Icarus Verilog: no output bit is x or z, and every output equals (===) that of Lean.
set -euo pipefail
"$(dirname "$0")/generate.sh"
cd "$(dirname "$0")/../../langs/Verilog"
rm -rf test-out/icarus
mkdir -p test-out/icarus
python3 ../../maint/Verilog/testbench.py icarus test-out/icarus test-out/Vectors.json test-out/Machines.json
.lake/build/bin/verilog-oracle "${LEANFRAN_RUNS:-300}" |
    awk '{ name = $1; sub(/^[^ ]+ /, ""); print > ("test-out/icarus/" name ".vectors") }'
iverilog -g2001 -Wall -Wno-timescale -s testbench -o test-out/icarus/testbench \
    test-out/icarus/testbench.v test-out/Vectors.v test-out/Machines.v
vvp -n test-out/icarus/testbench > test-out/icarus/log
expected=$(cat test-out/icarus/*.vectors | grep -c '^1')
result=$(grep '^vectors ' test-out/icarus/log)
if [[ $result != "vectors $expected unknown 0 wrong 0" ]]; then
    head -n 40 test-out/icarus/log >&2
    echo "test-xz.sh: expected $expected vectors without unknown or wrong outputs, found: $result" >&2
    exit 1
fi
echo "test-xz.sh: $result"
