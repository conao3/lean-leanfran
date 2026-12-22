#!/usr/bin/env bash
# Run the generated modules in Icarus Verilog: no output bit is x or z, and every output equals (===) that of Lean.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
out=test-out/xz
../../maint/Verilog/generate.sh "$out"
.lake/build/bin/verilog-oracle "${LEANFRAN_RUNS:-300}" > "$out/expected"
../../maint/Verilog/simulate.sh icarus "$out/icarus" "$out/expected" "$out"/{Vectors,Dividers,Machines}.json
