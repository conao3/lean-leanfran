#!/usr/bin/env bash
# Synthesize the modules of Verilog files with Yosys: synth.sh <output directory> <limits> <file>...
#
# Every module is checked for latches and asynchronous loads, synthesized to generic gates and for iCE40, and proved
# equivalent to its generic netlist. The lines of the limits file are
#   <module> generic|ice40|xilinx <cells> <levels>   the most cells and the longest path without registers
#   <module> ice40|equiv skip                        a step that takes too long for the module
#   <module> equiv miter                             a proof of all outputs at once, for a combinational module whose
#                                                    outputs equiv_simple does not prove one by one
# A module with a limit for xilinx is synthesized for that target too.
set -euo pipefail

usage="usage: synth.sh <output directory> <limits> <file>..."
out=${1:?$usage}
limits=${2:?$usage}
shift 2
rm -rf "$out"
mkdir -p "$out"
export out limits

one() {
    local module=${1%%=*} file=${1#*=} line
    # limit <step>: the rest of the line of a step
    limit() { awk -v m="$module" -v s="$1" '$1 == m && $2 == s { print $3, $4 }' "$limits"; }
    fail() {
        echo "synth.sh: $module: $*" >&2
        exit 1
    }
    # yosys_run <step> <commands>
    yosys_run() {
        yosys -Q -p "$2" > "$out/$module.$1.log" 2>&1 || {
            tail -n 20 "$out/$module.$1.log" >&2
            fail "the step $1 failed"
        }
    }
    # measure <step>: the cells and the levels, which the limits bound
    measure() {
        local log=$out/$module.$1.log cells levels most
        cells=$(sed -nE 's/^ +([0-9]+) .*cells$/\1/p' "$log" | tail -n 1)
        levels=$(sed -nE 's/^Longest topological path in .* \(length=([0-9]+)\):$/\1/p' "$log" | tail -n 1)
        cells=${cells:-0} levels=${levels:-0}
        read -r -a most <<< "$(limit "$1")"
        if [[ ${#most[@]} == 2 ]] && ((cells > most[0] || levels > most[1])); then
            fail "$1 has $cells cells and $levels levels, more than ${most[0]} and ${most[1]}"
        fi
        printf -v line '%s  %s %5s %4s' "$line" "$1" "$cells" "$levels"
    }

    printf -v line '%-15s' "$module"
    yosys_run generic "read_verilog $file; hierarchy -check -top $module; proc; check -assert -nolatches; \
        select -assert-none t:\$dlatch t:\$adlatch t:\$dlatchsr t:\$aldff; write_rtlil $out/$module.rtl.il; \
        synth -top $module; check -assert; stat; flatten; ltp -noff"
    measure generic

    local registers='t:SB_DFF* t:FD?E t:FD?E_1'
    if [[ $(limit ice40) != "skip " ]]; then
        yosys_run ice40 "read_rtlil $out/$module.rtl.il; synth_ice40 -top $module; check -assert; stat; \
            select * $registers %u %u %d; ltp -noff"
        measure ice40
    else
        printf -v line '%s  %16s' "$line" "-"
    fi

    # Only registers and ports match by their names. Synthesis may use another value for an internal wire when its readers
    # ignore it, and a new encoding of the states would have other registers.
    local proof="equiv_make gold gate equiv; prep -top equiv; equiv_simple; equiv_induct; equiv_status -assert"
    if [[ $(limit equiv) == "miter " ]]; then
        proof="miter -equiv -flatten gold gate miter; hierarchy -top miter; sat -verify -prove trigger 0 miter"
    fi
    if [[ $(limit equiv) != "skip " ]]; then
        yosys_run equiv "read_rtlil $out/$module.rtl.il; synth -nofsm -top $module; dffunmap; rename $module gate; \
            design -stash gate; read_rtlil $out/$module.rtl.il; dffunmap; rename $module gold; rename -hide gold/w:n*; \
            design -stash gold; design -copy-from gold gold; design -copy-from gate gate; $proof"
        line+='  equivalent'
    else
        line+='           -'
    fi

    if [[ -n $(limit xilinx) ]]; then
        yosys_run xilinx "read_rtlil $out/$module.rtl.il; synth_xilinx -noiopad -top $module; check -assert; stat; \
            select * $registers %u %u %d; ltp -noff"
        measure xilinx
    fi
    echo "$line"
}
export -f one

for file in "$@"; do
    sed -nE "s|^module ([A-Za-z0-9_]+) .*|\1=$file|p" "$file"
done | xargs -P "$(getconf _NPROCESSORS_ONLN)" -I{} bash -c 'set -euo pipefail; one "$1"' _ {} > "$out/report"
LC_ALL=C sort "$out/report"
