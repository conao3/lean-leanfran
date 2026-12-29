#!/usr/bin/env bash
# Generate the test definitions as <module>.v with their summaries <module>.json: generate.sh <output directory>
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
out=${1:?usage: generate.sh <output directory>}
rm -rf "$out"
mkdir -p "$out"
generate() {
    local module=$1
    shift
    lake env ../../.lake/build/bin/leanfran --lang verilog module generate --module-name "LeanVerilogTest.$module" \
        --namespace "$module" --output-file "$out/$module.v" "$@" > "$out/$module.json" || {
        cat "$out/$module.json" >&2
        return 1
    }
}
machines=(accumulate light lfsr multiplyAdd transfer saturate ticks registered silent bank)
inits=("${machines[@]/#/Machines.}")
inits=("${inits[@]/%/Init}")
generate Vectors
generate Dividers --allow-comb-div
generate Machines --sequential "${machines[@]/#/Machines.}" --init "${inits[@]}"
