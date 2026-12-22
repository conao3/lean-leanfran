#!/usr/bin/env bash
# Check the public types, JSON, schemas and IO of generated code.
set -euo pipefail
source "$(dirname "$0")/env.sh"
work="$out/boundaries"
rm -rf "$work"
mkdir -p "$work/ebin" "$work/files"
lake env ../../.lake/build/bin/leanfran --lang elixir module generate --module-name LeanElixirTest.Boundaries \
    --elixir-module Example.Boundaries --output-file "$work/boundaries.ex" > "$work/summary.json"
grep -Eq '"name":"LeanElixirTest.Boundaries.unsupportedIO","reason":"[^"]*EIO' "$work/summary.json"
elixirc --warnings-as-errors -pa "$ebin" -o "$work/ebin" "$work/boundaries.ex"
# test_helper.exs adds the compiled code to the path.
mix test --warnings-as-errors test/boundaries_test.exs
python3 ../../maint/Elixir/test-schema.py "$work/values"
