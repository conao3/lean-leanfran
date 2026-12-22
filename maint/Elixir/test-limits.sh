#!/usr/bin/env bash
# A definition that needs a missing extern stops the generation with 254 and names the extern and the root.
set -euo pipefail
source "$(dirname "$0")/env.sh"
generate() {
    lake env ../../.lake/build/bin/leanfran --lang elixir module generate \
        --elixir-module MyApp.Unsupported --module-name LeanElixirTest.Unsupported "$@"
}
rm -rf "$out/limits"
status=0
generate --output-dir "$out/limits" > "$out/limits.json" || status=$?
[[ $status == 254 && ! -e $out/limits ]]
grep -q 'externs not in the runtime: .*lean_mk_thunk (used by Unsupported.lazy)' "$out/limits.json"
generate --roots Unsupported.plain --output-dir "$out/limits" --as other_name > /dev/null
grep -qx 'defmodule MyApp.OtherName.Internal do' "$out/limits/other_name.ex"
