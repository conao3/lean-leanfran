#!/usr/bin/env bash
# Runs the tests of conversions and JSON, and checks the JSON Schemas of the three dialects with the Python package
# jsonschema.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
out=$zig/test-out/json
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
mkdir -p "$out" "$ZIG_GLOBAL_CACHE_DIR"
cd "$zig"
zig build test-json -Dleanfran_rc_check=true
zig build json-samples -Dleanfran_rc_check=true >"$out/samples.txt"
python3 tests/json/check_schema.py "$out/samples.txt"
