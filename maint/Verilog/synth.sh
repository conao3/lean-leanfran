#!/usr/bin/env bash
# Synthesize the modules of Verilog files with Yosys and print their cells and longest paths:
# synth.sh <output directory> <file>...
set -euo pipefail

out=${1:?usage: synth.sh <output directory> <file>...}
shift
mkdir -p "$out"
export out

one() {
    local module=${1%%=*} file=${1#*=} log cells depth
    log=$out/$module.log
    if ! yosys -Q -p "read_verilog $file; hierarchy -check -top $module; proc; check -assert -nolatches; \
        select -assert-none t:\$dlatch t:\$adlatch t:\$dlatchsr t:\$aldff; synth -top $module; \
        check -assert; stat; flatten; ltp -noff" > "$log" 2>&1; then
        tail -n 20 "$log" >&2
        echo "synth.sh: $module failed" >&2
        return 1
    fi
    cells=$(sed -nE 's/^ +([0-9]+) .*cells$/\1/p; s/^ +Number of cells: +([0-9]+)$/\1/p' "$log" | tail -n 1)
    depth=$(sed -nE 's/^Longest topological path in .* \(length=([0-9]+)\):$/\1/p' "$log" | tail -n 1)
    printf '%-16s %8s cells %6s levels\n' "$module" "${cells:-0}" "${depth:-0}"
}
export -f one

for file in "$@"; do
    sed -nE "s|^module ([A-Za-z0-9_]+) .*|\1=$file|p" "$file"
done | xargs -P "$(getconf _NPROCESSORS_ONLN)" -I{} bash -c 'set -euo pipefail; one "$1"' _ {} > "$out/report"
LC_ALL=C sort "$out/report"
