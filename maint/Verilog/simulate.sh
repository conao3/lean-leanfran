#!/usr/bin/env bash
# Replay the lines of an oracle on generated modules and compare the outputs:
# simulate.sh verilator|icarus <output directory> <expected lines> <summary>...
#
# The Verilog file of a summary <module>.json is <module>.v. Icarus Verilog also requires that no bit is x or z.
set -euo pipefail

usage="usage: simulate.sh verilator|icarus <output directory> <expected lines> <summary>..."
simulator=${1:?$usage}
out=${2:?$usage}
expected=${3:?$usage}
shift 3
here=$(cd "$(dirname "$0")" && pwd)
rm -rf "$out"
mkdir -p "$out"
out=$(cd "$out" && pwd)
python3 "$here/testbench.py" "$simulator" "$out" "$@"

case $simulator in
    verilator)
        verilator --language 1364-2001 --cc --exe --build -j 4 -Wall -Wno-DECLFILENAME -Wno-UNUSEDSIGNAL \
            --top-module top --Mdir "$out/obj_dir" "$out/top.v" "${@/%.json/.v}" "$out/main.cpp" > "$out/build.log" 2>&1 || {
            cat "$out/build.log" >&2
            exit 1
        }
        "$out/obj_dir/Vtop" < "$expected" > "$out/actual"
        if ! cmp -s "$expected" "$out/actual"; then
            diff "$expected" "$out/actual" | head -n 40 >&2 || true
            echo "simulate.sh: the generated modules differ from Lean" >&2
            exit 1
        fi
        ;;
    icarus)
        awk -v out="$out" '{ name = $1; sub(/^[^ ]+ /, ""); print > (out "/" name ".vectors") }' "$expected"
        iverilog -g2001 -Wall -Wno-timescale -s testbench -o "$out/testbench" "$out/testbench.v" "${@/%.json/.v}"
        vvp -n "$out/testbench" > "$out/log"
        result=$(grep '^vectors ' "$out/log" || true)
        if [[ $result != "vectors $(wc -l < "$expected") unknown 0 wrong 0" ]]; then
            head -n 40 "$out/log" >&2
            echo "simulate.sh: expected only known and equal outputs, found: $result" >&2
            exit 1
        fi
        ;;
    *)
        echo "$usage" >&2
        exit 2
        ;;
esac

python3 - "$simulator" "$expected" "$@" <<'PY'
import json
import sys

simulator, expected, *summaries = sys.argv[1:]
modules = {m["name"] for path in summaries for m in json.load(open(path))[0]["data"]["modules"]}
with open(expected) as lines:
    names = [line.split(" ", 1)[0] for line in lines]
if set(names) != modules:
    sys.exit(f"simulate.sh: modules without vectors or vectors without module: {sorted(set(names) ^ modules)}")
print(f"{simulator}: {len(modules)} modules, {len(names)} vectors, 0 differences")
PY
