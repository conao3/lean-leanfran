#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../../langs/Go"

[[ -n ${LEANFRAN_COMPILER_BUILT:-} ]] || lake --dir ../.. build leanfran
lake build oracle-public +LeanGoTest.PublicClient +LeanGoTest.Allocations
out=test-out/_generated/public
mkdir -p "$out"
compiler=../../.lake/build/bin/leanfran
search=.lake/build/lib/lean

mkdir -p "$out/config"
for modules in '[{name = "Example", as = "bad-name"}]' '["Example.Type"]'; do
    cat > "$out/config/leanfran.toml" <<EOF
[[generate]]
lang = "go"
lake-dir = "."
output-dir = "out"
path = "example.com/demo"
modules = $modules
EOF
    status=0
    "$compiler" generate --dir "$out/config" 2> "$out/config/error" || status=$?
    test "$status" = 254
    grep -q 'invalid Go package name' "$out/config/error"
    test ! -e "$out/config/out"
done

generate() {
    local mod=$1
    local path=$2
    shift 2
    "$compiler" --lang go module generate --module-name "LeanGoTest.$mod"         --search-path "$search" ../../.lake/build/lib/lean --output-dir "$path" "$@"
}

generate Public "$out/public" > "$out/public.summary.json"
generate Json "$out/json" > "$out/json.summary.json"
generate Allocations "$out/allocations" > "$out/allocations.summary.json"
generate PublicClient "$out/client" --go-package client     --type-module LeanGoTest.Public=github.com/conao3/leanfran-go/test-out/_generated/public/public     > "$out/client.summary.json"

mkdir -p "$out/repeat"
"$compiler" --lang go module generate --module-name LeanGoTest.Public --search-path "$search" ../../.lake/build/lib/lean --output-file "$out/repeat/one.go" > /dev/null
"$compiler" --lang go module generate --module-name LeanGoTest.Json --search-path "$search" ../../.lake/build/lib/lean --output-file "$out/repeat/two.go" > /dev/null
cp "$out/repeat/one.go" "$out/repeat/two.go" "$out/"
printf 'package public\n' > "$out/repeat/user.go"
generate Public "$out/repeat" > "$out/repeat.summary.json"
cmp "$out/one.go" "$out/repeat/one.go"
cmp "$out/two.go" "$out/repeat/two.go"
rm "$out/one.go" "$out/two.go" "$out/repeat/one.go" "$out/repeat/two.go"
test -f "$out/repeat/user.go"
for file in "$out/public/"*_gen.go; do
    cmp "$file" "$out/repeat/${file##*/}"
done
test -z "$(gofmt -l "$out/public" "$out/json" "$out/client" "$out/allocations")"

python3 - "$out" <<'PY'
import json
import sys
from pathlib import Path

directory = Path(sys.argv[1])
[summary] = json.loads((directory / "public.summary.json").read_text())
assert list(summary) == ["data", "externs", "files", "functions", "module", "skipped"]
assert summary["module"] == "LeanGoTest.Public"
assert len(summary["files"]) == 3
generated = (directory / "public" / "leanfran_lean_gen.go").read_text()
types = (directory / "public" / "leanfran_types_gen.go").read_text()
funcs = (directory / "public" / "leanfran_funcs_gen.go").read_text()
assert "// Range includes both endpoints.\ntype Range struct" in types
assert "// AppendZero appends a zero byte.\n// The input is unchanged.\nfunc AppendZero(" in funcs
assert summary["functions"] and summary["externs"]
for row in summary["functions"]:
    assert f"func {row['name']}(" in generated, row
assert "lean_nat_add" in summary["externs"]
data = summary["data"]
assert data["package"] == "public"
names = {key: {row["lean"].removeprefix("LeanGoTest.Public."): row["name"] for row in data[key]}
         for key in ("public", "valueFunctions", "scopedValueFunctions")}
assert names["valueFunctions"]["recordValue"] == "Handle.RecordValue"
assert names["scopedValueFunctions"]["recordValue"] == "Handle.In(scope).RecordValue"
assert names["public"]["recordValue"] == "RecordValue2"
assert names["public"]["handle"] == "LeanHandle"
assert names["public"]["leanHandle"] == "LeanLeanHandle"
assert names["valueFunctions"]["handle"] == "Handle.Handle"
assert names["scopedValueFunctions"]["in"] == "Handle.In(scope).LeanIn"
assert {"type": "Reply", "new": "Value.NewReply", "read": "Value.ReadReply",
        "newIn": "Value.In(scope).NewReply", "readIn": "Value.In(scope).ReadReply"} in data["valueConversions"]
skipped = {row["name"].rsplit(".", 1)[-1]: row["reason"] for row in summary["skipped"]}
for name, reason in {
    "AClass": "type class",
    "AProp": "proposition",
    "Generic": "polymorphic",
    "HasType": "type field",
    "Indexed": "indexed",
    "NoDecider": "Decidable",
    "secret": "private",
    "ioRefEcho": "unsupported",
    "leanEcho": "unsupported",
    "stdEcho": "unsupported",
    "systemEcho": "unsupported",
    "taskEcho": "unsupported",
    "thunkEcho": "unsupported",
}.items():
    assert reason in skipped.get(name, ""), (name, reason, skipped)
PY

cp testdata/public/public_test.go "$out/public"
cp testdata/public/allocation_inputs.go testdata/public/allocations_test.go "$out/allocations"
cp testdata/public/oracle.go "$out"
go vet "./$out/public" "./$out/json" "./$out/client" "./$out/allocations" "./$out"
go test -race "./$out/public"

lint="$out/lint"
for package in public json allocations client; do
    mkdir -p "$lint/$package"
    cp "$out/$package/leanfran_lean_gen.go" "$lint/$package/"
    for wrapper in leanfran_funcs_gen.go leanfran_types_gen.go; do
        tail -n +2 "$out/$package/$wrapper" > "$lint/$package/$wrapper"
    done
done
staticcheck -checks ST1003 "./$out/public" "./$lint/..."
mkdir -p "$out/typecheck"
cat > "$out/typecheck/invalid-enum.go" <<'GO'
package typecheck

import values "github.com/conao3/leanfran-go/test-out/_generated/public/json"

var _ = values.Color("pow")
var _ = values.Color{tag: 100}
GO
if go test "$out/typecheck/invalid-enum.go" > "$out/invalid-enum.txt" 2>&1; then
    printf 'Color accepted values outside its constructors\n' >&2
    exit 1
fi
grep -F 'cannot convert "pow"' "$out/invalid-enum.txt"
grep -F 'cannot refer to unexported field tag' "$out/invalid-enum.txt"
go test "./$out/allocations"
CGO_ENABLED=0 go build -o "$out/oracle" "./$out"
.lake/build/bin/oracle-public > "$out/native.jsonl"
"$out/oracle" > "$out/emitted.jsonl"
diff -u "$out/native.jsonl" "$out/emitted.jsonl"
"$out/oracle" schema > "$out/go-schema.json"

nix develop ../..#typescript -c bash -s -- "$compiler" "$out" "$search" <<'TYPESCRIPT'
set -euo pipefail
compiler=$1
out=$2
search=$3
"$compiler" --lang typescript module generate --module-name LeanGoTest.Public --namespace LeanGoTest.Public     --roots LeanGoTest.Public.total LeanGoTest.Public.packedEcho LeanGoTest.Public.rangeEcho     --search-path "$search" ../../.lake/build/lib/lean --runtime-path ../../../../TypeScript/src/runtime/index.ts     --output-file "$out/Public.ts" > "$out/typescript-public.summary.json"
"$compiler" --lang typescript module generate --module-name LeanGoTest.Json --namespace LeanGoTest.Json     --roots LeanGoTest.Json.{big,bigEcho,data,shapes,colors,trees}     --search-path "$search" ../../.lake/build/lib/lean --runtime-path ../../../../TypeScript/src/runtime/index.ts     --output-file "$out/Json.ts" > "$out/typescript-json.summary.json"
cp ../../maint/Go/schema-oracle.mjs "$out"
node "$out/schema-oracle.mjs" > "$out/typescript-schema.json"
TYPESCRIPT

python3 - "$out" <<'PY'
import difflib
import json
import sys
from pathlib import Path

directory = Path(sys.argv[1])
go = json.loads((directory / "go-schema.json").read_text(), parse_int=float)
ts = json.loads((directory / "typescript-schema.json").read_text(), parse_int=float)
if go != ts:
    left = json.dumps(ts, sort_keys=True, indent=2).splitlines()
    right = json.dumps(go, sort_keys=True, indent=2).splitlines()
    sys.exit("\n".join(difflib.unified_diff(left, right, "TypeScript", "Go", lineterm="")))
print(f"Matched {len(go)} JSON Schemas and {len((directory / 'native.jsonl').read_text().splitlines())} native results")
PY
