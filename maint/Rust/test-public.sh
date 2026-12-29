#!/usr/bin/env bash
# Generate the public API of LeanRustTest.Public and run the Rust tests that call it.
set -euo pipefail
cd "$(dirname "$0")/../../langs/Rust"
if [[ -z ${LEANFRAN_COMPILER_BUILT:-} ]]; then
    stdbuf -oL lake --dir ../.. build -v leanfran
fi
stdbuf -oL lake build -v LeanRustTest
mkdir -p test-out
../../.lake/build/bin/leanfran --lang rust module generate \
  --module-name LeanRustTest.Public \
  --search-path .lake/build/lib/lean ../../.lake/build/lib/lean \
  --output-file test-out/public.rs --output text
lean --root=../../tests/generate -o test-out/Contract.olean ../../tests/generate/Contract.lean
../../.lake/build/bin/leanfran --lang rust module generate \
  --module-name Contract --search-path test-out \
  --output-file test-out/contract.rs --output json > test-out/contract.json
for name in undecidable unbounded evidence envelope; do
  grep -Eq "\"name\":\"Contract\.$name\",\"reason\":\"[^\"]*Decidable" test-out/contract.json
done
(
  cli="$PWD/../../.lake/build/bin/leanfran"
  mkdir -p test-out/keyword
  cd test-out/keyword
  cat > lakefile.toml <<'TOML'
name = "keyword"
[[lean_lib]]
name = "Type"
[[lean_lib]]
name = "User"
TOML
  cat > Type.lean <<'LEAN'
namespace «Type»
structure Row where
  value : Nat
end «Type»
LEAN
  cat > User.lean <<'LEAN'
import «Type»
def echoRow (x : «Type».Row) := x
LEAN
  cat > leanfran.toml <<'TOML'
[[generate]]
lang = "rust"
lake-dir = "."
output-dir = "generated"
path = "crate::generated"
modules = ["Type", "User"]
TOML
  "$cli" generate
  test -f generated/type.rs
  grep -Fxq 'pub mod r#type;' generated/mod.rs
  grep -Fq 'crate::generated::r#type::Row' generated/user.rs
  for name in mod bad-name 1item 'r#type'; do
    sed -i "6cmodules = [{ name = \"Type\", as = \"$name\" }]" leanfran.toml
    if "$cli" generate >output 2>&1; then exit 1; fi
    grep -Fq 'leanfran.toml:6:' output
    grep -Fq "$name" output
  done
)
cargo nextest run -p leanfran-public-test
# The release build uses the small object pool of the runtime.
cargo nextest run --release -p leanfran-public-test
