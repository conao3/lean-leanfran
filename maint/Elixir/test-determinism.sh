#!/usr/bin/env bash
# Generate the code of test-diff.sh again and compare the bytes.
set -euo pipefail
source "$(dirname "$0")/env.sh"
lake env ../../.lake/build/bin/leanfran --lang elixir module generate \
    --elixir-module Vectors --module-name LeanElixirTest.Vectors "${hidden[@]}" --output-file "$out/again.ex" > /dev/null
cmp "$out/vectors.ex" "$out/again.ex"
