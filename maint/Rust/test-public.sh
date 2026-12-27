#!/usr/bin/env bash
# Generate the public API of LeanRustTest.Public and run the Rust tests that call it.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Rust"
if [[ -z ${LEANFRAN_COMPILER_BUILT:-} ]]; then
    lake --dir ../.. build leanfran
fi
lake build LeanRustTest
mkdir -p test-out
../../.lake/build/bin/leanfran --lang rust module generate \
  --module-name LeanRustTest.Public \
  --search-path .lake/build/lib/lean ../../.lake/build/lib/lean \
  --output-file test-out/public.rs --output text
cargo nextest run -p leanfran-public-test
# The release build uses the small object pool of the runtime.
cargo nextest run --release -p leanfran-public-test
