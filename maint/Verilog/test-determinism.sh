#!/usr/bin/env bash
# Two runs of the generator write the same bytes.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
for run in first second; do ../../maint/Verilog/generate.sh "test-out/determinism/$run"; done
for module in Vectors Dividers Machines; do cmp "test-out/determinism/"{first,second}"/$module.v"; done
echo "test-determinism.sh: 3 files are identical in 2 runs"
