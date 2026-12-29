#!/usr/bin/env bash
# Definitions outside the synthesizable subset stop with 254 and the reason on the standard error, and write no file.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
rm -rf test-out/reject
mkdir -p test-out/reject
count=0

# run <directory> <option>...: the exit status, the standard output and the standard error of the generator
run() {
    local dir=$1 status=0
    shift
    mkdir -p "$dir"
    lake env ../../.lake/build/bin/leanfran --lang verilog module generate --module-name LeanVerilogTest.Rejected --namespace Rejected \
        --output-file "$dir/out.v" "$@" > "$dir/out" 2> "$dir/err" || status=$?
    echo "$status" > "$dir/status"
}

fail() {
    printf 'test-reject.sh: %s\n' "$*" >&2
    echo "$*" >> test-out/reject/failures
}

check() {
    local name=$1 reason=$2 output dir
    shift 2
    for output in text json; do
        dir=test-out/reject/$name-$output
        run "$dir" "$@" --output "$output"
        [[ $(< "$dir/status") == 254 ]] || fail "$name: expected status 254, found $(< "$dir/status")"
        [[ $(head -n 1 "$dir/err") == "leanfran: LeanVerilogTest.Rejected: Rejected.$name: "*"$reason"* ]] ||
            fail "$name: expected '$reason', found '$(< "$dir/err")'"
        [[ ! -e $dir/out.v ]] || fail "$name: wrote a file"
    done
}

# As many checks run at once as there are processors.
start() {
    count=$((count + 1))
    while (($(jobs -rp | wc -l) >= $(getconf _NPROCESSORS_ONLN))); do wait -n; done
    check "$@" &
}

rejected() { start "$1" "$2" --roots "Rejected.$1"; }

clocked() { start "$1" "$3" --sequential "Rejected.$1" --init "Rejected.$2"; }

rejected natural '`Nat` has arbitrary precision'
rejected integer '`Int` has arbitrary precision'
rejected text 'the type `String` is not synthesizable: text has no hardware translation'
rejected letter 'the type `Char` is not synthesizable: text has no hardware translation'
rejected list 'the type `List UInt8` is not synthesizable: its length is dynamic'
rejected array 'the type `Array UInt8` is not synthesizable: its length is dynamic'
rejected largeVector 'Vector exceeds 200000 ports or elements'
rejected emptyFin 'Fin needs a bound'
rejected largeFin 'Fin needs a bound'
rejected bytes 'the type `ByteArray` is not synthesizable: its length is dynamic'
rejected float 'the type `Float` is not synthesizable: floating point has no hardware translation'
rejected word 'the type `USize` is not synthesizable: its width depends on the platform'
rejected closure 'functions are closures at run time'
rejected effect '`IO` has side effects'
rejected polymorphic 'polymorphic'
rejected bounded 'the field `small` is a proof about its values'
rejected wide '`BitVec 65` has more than 64 bits'
rejected dynamicWidth '`Nat` has arbitrary precision'
rejected tree 'it is recursive and needs heap allocation'
rejected empty 'it has no values'
rejected countdown 'the recursion of `Rejected.countdown` is not bounded by constants'
rejected depth 'the recursion of `Rejected.depth` is not bounded by constants'
rejected fibonacci 'the recursion of `Rejected.fibonacci` is not bounded by constants'
rejected countUp 'the recursion of `Rejected.countUp` is not bounded by constants (1024 nested calls unfolded)'
rejected structural 'the recursion of `Rejected.structural.go` is not bounded by constants (1024 nested calls unfolded)'
rejected even 'is not bounded by constants'
rejected dynamicLoop 'is not bounded by constants (1024 nested calls unfolded)'
rejected longLoop 'is not bounded by constants (1024 nested calls unfolded)'
rejected exponential 'needs more than 1000000 evaluation steps'
rejected innerArray 'but the length of the value is dynamic'
rejected innerList 'needs more than 200000 netlist nodes'
rejected innerText 'but text has no hardware translation'
rejected innerFloat 'floating point'
rejected innerNatural 'needs a number of 128 bits; the limit is 64'
rejected innerInteger 'needs a number of 66 bits; the limit is 64'
rejected innerPower 'needs a number of 256 bits; the limit is 64'
rejected variableWidth 'the width of a `BitVec` is not constant'
rejected panics 'may panic'
rejected callsHost 'uses `Rejected.host`, but it is an `extern` function'
rejected noCode 'uses the axiom `Classical.choice`'
rejected hole '`Rejected.hole` depends on `sorry`'
start proofHole '`Rejected.proofHole` depends on `sorry`' --roots Rejected.accepted Rejected.proofHole
rejected initialized 'uses `Rejected.seed`, which `IO` initializes'
rejected fieldClash 'two ports have the name `x_a_b`'
rejected paramClash 'two ports have the name `x_b`'
rejected outputClash 'two ports have the name `out`'
rejected reserved 'the port `reg` is a reserved word of Verilog'
rejected module 'the module name `module` is a reserved word of Verilog'
rejected divide32 'divides by a variable of 32 bits'
rejected remainder64 'divides by a variable of 64 bits'
rejected divideVector 'divides by a variable of 17 bits'
rejected divideNatural 'divides by a variable of 32 bits'
rejected implemented '`implemented_by` replaces it'
rejected external 'it is an `extern` function'
start unused 'it is an `extern` function' --roots Rejected.accepted Rejected.unused
rejected simplified 'a `csimp` lemma replaces it'
rejected scopedSource 'a `csimp` lemma replaces it'
rejected localCall 'may replace it in compiled code as a `csimp` lemma'
rejected compiledCall 'a csimp lemma or compiler replacement changes'
rejected twin 'hand-written _unsafe_rec'
rejected proofData 'proposition with data fields'
rejected unusedProof 'proposition with data fields'
clocked stepInit externalInit 'it is an `extern` function'
start stepUnusedInit 'it is an `extern` function' --roots Rejected.accepted \
    --sequential Rejected.step Rejected.stepUnusedInit --init Rejected.start Rejected.unusedInit
clocked stepUnused start '`implemented_by` replaces it'
clocked replacedStep start '`implemented_by` replaces it'
rejected missing 'unknown definition'
clocked accepted start 'a sequential module needs a function `σ → ι → σ × ο`'
clocked notStep start 'a sequential module needs a function `σ → ι → σ × ο`'
clocked otherState start 'the first component of the result is not the state type'
clocked controlClash start 'two ports have the name `en`'
clocked step wideStart 'the initial state `Rejected.wideStart` has the type `UInt16`, not the state type `UInt8`'
clocked stepHost variableStart 'uses `Rejected.host`, but it is an `extern` function'
clocked stepMissing missing 'unknown initial state `Rejected.missing`'
wait

run test-out/reject/accepted --roots Rejected.accepted Rejected.recursiveTag Rejected.firstLane Rejected.emptyFold
[[ $(< test-out/reject/accepted/status) == 0 && ! -s test-out/reject/accepted/err && -s test-out/reject/accepted/out.v ]] ||
    fail "accepted: expected a file and status 0"
run test-out/reject/dividers --roots Rejected.divide32 Rejected.remainder64 Rejected.divideVector --allow-comb-div
[[ $(< test-out/reject/dividers/status) == 0 ]] || fail "--allow-comb-div: expected status 0"
run test-out/reject/all
[[ $(< test-out/reject/all/status) == 254 ]] || fail "a module with rejected public definitions: expected status 254"

if [[ -e test-out/reject/failures ]]; then exit 1; fi
echo "test-reject.sh: $count definitions stop with 254 and their reason"
