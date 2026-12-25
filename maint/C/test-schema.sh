#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/../.." && pwd)"
backend="$root/langs/C"
compiler="$root/.lake/build/bin/leanfran"
go_backend="$root/langs/Go"
mkdir -p "$backend/test-out"
scratch=$(mktemp -d "$backend/test-out/schema.XXXXXXXX")
trap 'rm -rf "$scratch"' EXIT

# A copy, because test-diff.sh builds tests/types and can run at the same time.
types="$scratch/project"
mkdir "$types"
cp "$backend/tests/types/"{lakefile.toml,lake-manifest.json,PublicTypes.lean} "$types"
cd "$types"
lake build PublicTypes
for spec in schema:Schema.sample range:Checked.echo mixed:Typed.mixed; do
    name=${spec%%:*}
    lake env "$compiler" --lang c module generate --module-name PublicTypes --roots "${spec#*:}" \
        --prefix "$name" --output-dir "$scratch/$name"
done

lake env "$compiler" --lang c module generate --module-name PublicTypes --roots Checked.limits \
    --prefix limits --output-dir "$scratch/limits"
for schema in '"small":{"maximum":255,"minimum":0,' '"wrapped":{"maximum":44,"minimum":0,' \
    '"exact":{"exclusiveMaximum":9223372036854775808,"maximum":9007199254740993,"minimum":-9223372036854775808,' \
    '"below":{"exclusiveMaximum":9007199254740995,"minimum":0,' '"twice":{"minimum":5,' '"signed":{"minimum":0,' \
    '"count":{"pattern":"^([8-9]|[1-9][0-9]|[1-9][0-9]{2}|1([0-1][0-9]{2}|2([0-4][0-9]|50)))$","type":"string"}' \
    '"never":{"pattern":"x^","type":"string"}'; do
    grep -Fq "$schema" "$scratch/limits/limits.schema.json" || { cat "$scratch/limits/limits.schema.json"; exit 1; }
done

"$compiler" --lang go module generate --module-name PublicTypes \
    --search-path "$types/.lake/build/lib/lean" \
    --roots Schema.sample Checked.echo Typed.mixed Checked.limits --go-package schematest --output-dir "$scratch" --output text

cd "$scratch"
cp "$backend/tests/types/schema_test.go" .
go mod init schematest
go mod edit -require github.com/conao3/leanfran-go@v0.0.0 \
    -replace "github.com/conao3/leanfran-go=$go_backend"
GOTOOLCHAIN=local GOPROXY=off go test -mod=mod -v .
