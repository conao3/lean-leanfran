#!/usr/bin/env bash
# Two runs of the generator write the same bytes.
set -euo pipefail
"$(dirname "$0")/generate.sh"
cd "$(dirname "$0")/../../langs/Verilog"
rm -rf test-out/first
mkdir -p test-out/first
cp test-out/Vectors.v test-out/Machines.v test-out/first/
../../maint/Verilog/generate.sh
cmp test-out/first/Vectors.v test-out/Vectors.v
cmp test-out/first/Machines.v test-out/Machines.v
echo "test-determinism.sh: 2 files are identical in 2 runs"
