#!/usr/bin/env bash
# Run test/native/depth.exs on the code that test-diff.sh compiled.
set -euo pipefail
source "$(dirname "$0")/env.sh"
elixir -pa "$ebin" -pa "$out/ebin" -r test/native/helper.exs test/native/depth.exs "$out"
