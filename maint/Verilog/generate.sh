#!/usr/bin/env bash
# Generate the test definitions as test-out/{Vectors,Machines}.v with their summaries.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
mkdir -p test-out
generate() {
    lake env ../../.lake/build/bin/leanfran --lang verilog module generate "$@"
}
generate --module-name LeanVerilogTest.Vectors --namespace Vectors --output-file test-out/Vectors.v > test-out/Vectors.json
generate --module-name LeanVerilogTest.Machines --namespace Machines --output-file test-out/Machines.v \
    --sequential Machines.accumulate Machines.light Machines.lfsr Machines.multiplyAdd > test-out/Machines.json
