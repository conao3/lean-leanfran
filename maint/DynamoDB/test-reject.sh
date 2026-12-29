#!/usr/bin/env bash
# Check that every definition outside the subset exits with 254, prints its reason and writes no file.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
CLI="${CLI:-$ROOT/.lake/build/bin/leanfran}"
PACKAGE="$ROOT/langs/DynamoDB"

tmp=$(mktemp -d "${TMPDIR:-/tmp}/lfddb-reject.XXXXXX")
trap 'rm -rf "$tmp"' EXIT
LEAN_PATH=$(lake -d "$PACKAGE" env printenv LEAN_PATH)
LEAN_SYSROOT=$(lake -d "$PACKAGE" env printenv LEAN_SYSROOT)
export LEAN_PATH LEAN_SYSROOT

: > "$tmp/table"
# reject <module> <definition> <attributes> <reason>
reject() { printf '%s\t%s\t%s\t%s\n' "$@" >> "$tmp/table"; }
rejected() { reject LeanDynamoTest.Rejected "Rejected.$1" "$2" "$3"; }

# Types.
rejected float a 'floating point has no exact DynamoDB number'
rejected word a 'its width depends on the platform'
rejected signedWord a 'its width depends on the platform'
rejected letter a 'use `String`'
rejected list a 'its length is dynamic'
rejected optionOption a 'may be in an `Option`'
rejected recursiveMap a 'is not a parameter type'
rejected structured a 'is not a parameter type'
rejected bits a 'is not a parameter type'
rejected closure a 'functions have no attribute value'
rejected polymorphic a 'polymorphic'
rejected proof a 'is a proof'
rejected natural a 'the result has the type `Nat`; a condition returns a `Bool`'
rejected optional a 'the result has the type `Option Bool`'
rejected proposition a 'the result is a proposition'
rejected tagged a 'is not a parameter type'

# Computations on item attributes.
rejected sum a,b 'a sum or a difference of two item attributes'
rejected difference a,b 'a sum or a difference of two item attributes'
rejected offset a,b 'compares an item attribute with a value computed from another one'
rejected double a 'a product of an item attribute'
rejected square a 'a product of an item attribute'
rejected even a 'a remainder of an item attribute'
rejected half a 'a quotient of an item attribute'
rejected wrapping a 'may wrap around in UInt8'
rejected wrappingSigned a 'may wrap around in Int32'
rejected narrowed a 'may wrap around in UInt8'
rejected append a 'a text that contains an item attribute'
rejected characters a 'the number of characters of an item attribute'
rejected byteSize a 'the UTF-8 byte length of an item attribute'
rejected prefixItem a 'an item attribute as the prefix'
rejected prefixChar a 'a pattern that is not a `String`'
rejected suffix a 'uses `String.endsWith`'
rejected shifted a 'bitwise operations and shifts'

# Definitions whose compiled code is not their value, and definitions without one.
rejected hole a 'depends on `sorry`'
rejected proofHole a 'depends on `sorry`'
rejected customAxiom a 'depends on the axiom `Rejected.custom`'
rejected forever a 'because the function is `partial`'
rejected notSafe a 'it is `unsafe`'
rejected callsHidden a 'uses `Rejected.hidden`'
rejected host a 'it is an `extern` function'
rejected callsHost a 'uses `Rejected.host`, but it is an `extern` function'
rejected implemented a '`implemented_by` replaces it in compiled code'
rejected callsImplemented a 'uses `Rejected.implemented`, but `implemented_by` replaces it'
rejected replaced a 'a `csimp` lemma replaces it in compiled code'
rejected callsReplaced a 'uses `Rejected.replaced`, but a `csimp` lemma replaces it'
rejected callsScoped a 'uses `Rejected.Scope.scopedReplaced`, but a `csimp` lemma replaces it'
rejected localImplemented a 'may replace it in compiled code as a `csimp` lemma'
rejected localPlain a 'a csimp lemma or compiler replacement changes `Rejected.localPlain`'
rejected unusedPanic a 'it may panic'
rejected unusedPartial a 'because the function is `partial`'
rejected unusedReplaced a 'uses `Rejected.implemented`, but `implemented_by` replaces it'
rejected panics a,count 'uses `Option.get!`, but it may panic'
rejected elimination a 'eliminating a proposition with data fields is not supported'

# Limits.
rejected unbounded a 'is not bounded by constants'
rejected huge a 'a number of more than 38 digits'
rejected long attribute_with_a_name_of_more_than_forty_bytes 'the limit is 4096'
rejected operators a 'the limit is 300'
rejected many a 'needs more than 256 cases of the request'
rejected tests a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p 'needs more than 4096 tests of the item'
rejected requestNodes a 'needs more than 8192 nodes in the expressions of the request'

# Names of attributes.
rejected replacement a,a "duplicate item attribute 'a'"
rejected replacement a, 'the name of an item attribute is empty'
rejected replacement a,b "no definition has a parameter 'b' for the item attribute"
rejected replacement "$(printf 'a%.0s' {1..256})" 'the limit is 255'
rejected missing a 'unknown definition'

# Lean does not finish the C code of a module with a handwritten `_unsafe_rec`, so Lake does not build this one.
mkdir "$tmp/twins"
cat > "$tmp/twins/Twins.lean" <<'EOF'
def twin (a : Nat) : Bool := a == 0
unsafe def twin._unsafe_rec (a : Nat) : Bool := a == 1
def callsTwin (a : Nat) : Bool := twin a
def unusedTwin (a : Nat) : Bool := (a == 0, twin a).1
def safeTwin (a : Nat) : Bool := a == 0
def safeTwin._unsafe_rec (a : Nat) : Bool := a == 1
EOF
"$LEAN_SYSROOT/bin/lean" -R "$tmp/twins" -o "$tmp/twins/Twins.olean" "$tmp/twins/Twins.lean"
LEAN_PATH="$tmp/twins:$LEAN_PATH"
for definition in twin callsTwin unusedTwin safeTwin; do
    reject Twins "$definition" a 'uses a hand-written _unsafe_rec definition'
done

# A document path can descend at most 32 levels.
{
    echo 'structure Layer0 where value : Nat'
    for depth in {1..32}; do
        echo "structure Layer$depth where child : Layer$((depth - 1))"
    done
    echo 'def tooDeep (a : Layer32) : Bool := true'
} > "$tmp/twins/Depth.lean"
"$LEAN_SYSROOT/bin/lean" -R "$tmp/twins" -o "$tmp/twins/Depth.olean" "$tmp/twins/Depth.lean"
reject Depth tooDeep a 'more than 32 dereferences'

# One batch has a job for each definition. An existing file keeps its contents, and no job creates one.
python3 - "$CLI" "$tmp" <<'PY'
import json
import subprocess
import sys
from pathlib import Path

cli, directory = sys.argv[1], Path(sys.argv[2])
rows = [line.split("\t") for line in (directory / "table").read_text(encoding="utf-8").splitlines()]
rows = [(module, definition, attrs.split(","), reason) for module, definition, attrs, reason in rows]
# The command line cannot name these attributes.
replacement = ("LeanDynamoTest.Rejected", "Rejected.replacement")
rows += [(*replacement, ["a\0"], "has a NUL character"), (*replacement, [], "no item attributes")]
jobs = []
for index, (module, definition, attrs, _) in enumerate(rows):
    output = directory / f"{index}.json"
    if index % 2:
        output.write_text("SENTINEL")
    jobs.append({"module": module, "roots": [definition], "attrs": attrs, "output_file": str(output)})
batch = directory / "batch"
batch.write_text(json.dumps(jobs))
run = subprocess.run(
    [cli, "--lang", "dynamodb", "module", "generate", "--batch", str(batch)],
    check=False,
    stdout=subprocess.PIPE,
    stderr=subprocess.PIPE,
    text=True,
)
failures = [] if run.returncode == 254 else [f"expected status 254, got {run.returncode}: {run.stderr[:2000]}"]
for index, ((_, definition, _, reason), summary) in enumerate(zip(rows, json.loads(run.stdout), strict=True)):
    error = summary.get("error") or {}
    if error.get("code") != 254 or reason not in error.get("message", ""):
        failures.append(f"{definition}: expected status 254 with {reason!r}, got {error}")
    output = directory / f"{index}.json"
    if (output.read_text() if output.exists() else None) != ("SENTINEL" if index % 2 else None):
        failures.append(f"{definition}: a failure changed the output file")
for failure in failures:
    print(f"test-reject: {failure}", file=sys.stderr)
if failures:
    sys.exit(1)
print(f"test-reject.sh: {len(rows)} definitions rejected")
PY

# The command line prints the reason on the first line of the standard error in both formats.
for format in text json; do
    status=0
    "$CLI" --lang dynamodb module generate --module-name LeanDynamoTest.Rejected --roots Rejected.even --attrs a \
        --output "$format" --output-file "$tmp/even.json" > "$tmp/out" 2> "$tmp/err" || status=$?
    line=$(head -n 1 "$tmp/err")
    if [[ $status != 254 || -e $tmp/even.json ||
        $line != 'leanfran: LeanDynamoTest.Rejected: Rejected.even: uses a remainder of an item attribute'* ]]; then
        echo "test-reject: $format: expected status 254 and the reason, got $status: $line" >&2
        exit 1
    fi
done
