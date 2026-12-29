#!/usr/bin/env bash
# Two runs of the generator write the same bytes.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
for run in first second; do ../../maint/Verilog/generate.sh "test-out/determinism/$run"; done
for module in Vectors Dividers Machines; do cmp "test-out/determinism/"{first,second}"/$module.v"; done
echo "test-determinism.sh: 3 files are identical in 2 runs"
python3 - <<'PYTEST'
import json
from pathlib import Path

modules = {
    module["name"]: module
    for path in Path("test-out/determinism/first").glob("*.json")
    for job in json.loads(path.read_text())
    for module in job["data"]["modules"]
}
assert modules["finBounds"]["stats"] == {
    "nodes": 1, "maxWidth": 64, "stateBits": 0, "dividers": 0, "maxDividerWidth": 0
}
assert modules["bank"]["stats"]["stateBits"] == 9
assert modules["lanes"]["stats"]["dividers"] == 0
assert [p["name"] for p in modules["lanes"]["ports"]] == [
    "xs_0", "xs_1", "xs_2", "i", "x", "out_fst_0", "out_fst_1", "out_fst_2", "out_snd_fst", "out_snd_snd"
]
for name in ("divideU32", "divideI32"):
    assert modules[name]["stats"]["dividers"] == 2
    assert modules[name]["stats"]["maxDividerWidth"] == 32
PYTEST
