#!/usr/bin/env bash
# cargo build of a crate with lean! blocks: it uses the committed code without Lean and the compiler
# leanfran, writes nothing into the source tree, stays fresh, and stops when the code of a block is
# missing or when the crate has no build script.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"

fail() {
  echo "embed-test: $*" >&2
  exit 1
}

# cargo, without leanfran, Lake and Lean.
cached() {
  LEANFRAN_CLI=/nonexistent/leanfran LAKE=/nonexistent/lake cargo "$@"
}

marker=$(mktemp)
touch tests/embed/src/lib.rs
cached build -q -p leanfran-embed-test
written=$(find tests/embed -type f -newer "$marker" -print | grep -Fvx tests/embed/src/lib.rs || true)
rm -f "$marker"
[[ -z $written ]] || fail "a build wrote into the source tree: $written"
echo "embed-test: a build without leanfran and Lake"

log=$(mktemp)
cached build -vv -p leanfran-embed-test >"$log" 2>&1
grep -q "Fresh leanfran-embed-test " "$log" || fail "the unchanged crate was not fresh: $(sed -n '/leanfran-embed-test/p' "$log")"
echo "embed-test: an unchanged build stays fresh"

work=test-out/fixtures/stale
rm -rf "$work"
mkdir -p "$work"
(cd tests/embed && git ls-files -z src .leanfran | xargs -0 cp --parents -t "$root/$work")
cat >"$work/Cargo.toml" <<TOML
[package]
name = "leanfran-embed-test"
version = "0.1.0"
edition = "2021"

[dependencies]
leanfran = { path = "$root/crates/leanfran" }

[build-dependencies]
leanfran-build = { path = "$root/crates/leanfran-build" }

[workspace]
TOML
cat >"$work/build.rs" <<'RS'
fn main() {
    leanfran_build::Builder::new().compile().unwrap();
}
RS
export CARGO_TARGET_DIR="$root/test-out/fixtures/target"
manifest="$work/Cargo.toml"
cached build -q --manifest-path "$manifest"

# The build stops at the block <name>.
stops() {
  if cached build -q --manifest-path "$manifest" >"$log" 2>&1; then fail "built with $1 out of date"; fi
  grep -Fq "leanfran: the Lean block $1 is out of date; run 'leanfran --lang rust sync'" "$log" || fail "$1: $(cat "$log")"
}

cp "$work/src/geometry.rs" test-out/fixtures/geometry.rs
sed -i '0,/def /s//def  /' "$work/src/geometry.rs"
stops leanfran_embed_test::geometry::shapes
cp test-out/fixtures/geometry.rs "$work/src/geometry.rs"
cached build -q --manifest-path "$manifest"
printf '\n// edited\n' >>"$work/src/geometry.rs"
cached build -q --manifest-path "$manifest"
mv "$work/.leanfran" test-out/fixtures/stale-state
if cached build -q --manifest-path "$manifest" >"$log" 2>&1; then fail "built without the cache"; fi
grep -q "leanfran: the Lean block leanfran_embed_test::.* is out of date; run 'leanfran --lang rust sync'$" "$log" || fail "$(cat "$log")"
rm -rf "$work/.leanfran"
mv test-out/fixtures/stale-state "$work/.leanfran"
cached build -q --manifest-path "$manifest"
cache_file=$(grep -Fl "from LeanRustGen.Embed.leanfran_embed_test." "$work"/.leanfran/rust/cache/*.rs | head -n 1)
cp "$cache_file" test-out/fixtures/saved-cache.rs
sed -i '1s|(generator [0-9]*)|(generator 0)|' "$cache_file"
if cached build -q --manifest-path "$manifest" >"$log" 2>&1; then fail "built with outdated generator header"; fi
grep -q "leanfran: the Lean block leanfran_embed_test::.* is out of date; run 'leanfran --lang rust sync'$" "$log" || fail "$(cat "$log")"
mv test-out/fixtures/saved-cache.rs "$cache_file"
cached build -q --manifest-path "$manifest"
echo "embed-test: a build stops at a block whose code is missing or out of date"

rm "$work/build.rs"
if cached build -q --manifest-path "$manifest" >"$log" 2>&1; then fail "lean! compiled without a build script"; fi
grep -q "lean!: the crate has no build script" "$log" || fail "$(cat "$log")"
rm -f "$log"
echo "embed-test: lean! without a build script reports how to add one"
