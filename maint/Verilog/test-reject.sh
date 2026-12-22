#!/usr/bin/env bash
# Definitions outside the synthesizable subset stop with 254 and the reason on the standard error, and write no file.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Verilog"
rm -rf test-out/reject
mkdir -p test-out/reject
failed=0
count=0

run() {
    status=0
    lake env ../../.lake/build/bin/leanfran --lang verilog module generate --module-name LeanVerilogTest.Rejected \
        "$@" > test-out/reject/out 2> test-out/reject/err || status=$?
}

fail() {
    printf 'test-reject.sh: %s\n' "$*" >&2
    failed=1
}

rejected() {
    local option=$1 name=$2 reason=$3 output
    count=$((count + 1))
    for output in text json; do
        run "$option" "Rejected.$name" --output-file test-out/reject/out.v --output "$output"
        [[ $status == 254 ]] || fail "$name: expected status 254, found $status"
        [[ $(head -n 1 test-out/reject/err) == "leanfran: LeanVerilogTest.Rejected: Rejected.$name: "*"$reason"* ]] ||
            fail "$name: expected '$reason', found '$(cat test-out/reject/err)'"
        [[ ! -e test-out/reject/out.v ]] || fail "$name: wrote a file"
    done
}

rejected --roots natural '`Nat` has arbitrary precision'
rejected --roots integer '`Int` has arbitrary precision'
rejected --roots text 'the type `String` is not synthesizable: text has no hardware translation'
rejected --roots letter 'the type `Char` is not synthesizable: text has no hardware translation'
rejected --roots list 'the type `List UInt8` is not synthesizable: its length is dynamic'
rejected --roots array 'the type `Array UInt8` is not synthesizable: its length is dynamic'
rejected --roots bytes 'the type `ByteArray` is not synthesizable: its length is dynamic'
rejected --roots float 'the type `Float` is not synthesizable: floating point has no hardware translation'
rejected --roots word 'the type `USize` is not synthesizable: its width depends on the platform'
rejected --roots closure 'functions are closures at run time'
rejected --roots effect '`IO` has side effects'
rejected --roots polymorphic 'polymorphic'
rejected --roots bounded 'the field `isLt` is a proof about its values'
rejected --roots dynamicWidth '`Nat` has arbitrary precision'
rejected --roots tree 'it is recursive and needs heap allocation'
rejected --roots packet 'only enumerations and `Option` may have several constructors'
rejected --roots countdown 'the recursion of `Rejected.countdown` is not bounded by constants'
rejected --roots depth 'the recursion of `Rejected.depth` is not bounded by constants'
rejected --roots fibonacci 'the recursion of `Rejected.fibonacci` is not bounded by constants'
rejected --roots even 'is not bounded by constants'
rejected --roots dynamicLoop 'is not bounded by constants'
rejected --roots innerArray 'but the length of the value is dynamic'
rejected --roots innerText 'uses a `USize`, whose width depends on the platform'
rejected --roots innerFloat 'floating point'
rejected --roots innerInteger 'but `Int` has arbitrary precision'
rejected --roots innerClosure 'which needs heap allocation'
rejected --roots panics 'has no hardware translation'
rejected --roots callsHost 'uses `Rejected.host`, which has no hardware translation'
rejected --roots noCode 'it has no compiled code'
rejected --roots initialized 'uses `Rejected.seed`, which `IO` initializes'
rejected --roots missing 'unknown definition'
rejected --sequential accepted 'a sequential module needs a function `σ → ι → σ × ο`'
rejected --sequential notStep 'a sequential module needs a function `σ → ι → σ × ο`'
rejected --sequential otherState 'the first component of the result is not the state type'

run --roots Rejected.accepted --output-file test-out/reject/out.v
[[ $status == 0 && ! -s test-out/reject/err && -s test-out/reject/out.v ]] || fail "accepted: expected a file and status 0"
run
[[ $status == 254 ]] || fail "a module with rejected public definitions: expected status 254, found $status"

if [[ $failed != 0 ]]; then exit 1; fi
echo "test-reject.sh: $count definitions stop with 254 and their reason"
