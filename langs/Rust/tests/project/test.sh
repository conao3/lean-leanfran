#!/usr/bin/env bash
# A project of Rust and C in one directory with the real `cargo leanfran`: leanfran check and
# status of leanfran.toml, the sections of leanfran.lock, require of [check], the lines and codes of
# status, and the errors of leanfran.toml, of old settings and of an old lockfile.
# It needs neither Charon nor Aeneas: the lock and the manifest of samples/steps/10-ensures are
# committed.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_CLI="${LEANFRAN_CLI:-$root/../../.lake/build/bin/leanfran}"
bin="$root/target/debug/cargo-leanfran"
if [[ ! -x $bin ]] ||
  find "$root/crates/leanfran" "$root/crates/leanfran-build" "$root/crates/leanfran-macros" "$root/crates/cargo-leanfran" \
    "$root/Cargo.toml" "$root/Cargo.lock" -newer "$bin" -print -quit | grep -q .; then
  export CARGO_TARGET_DIR="$root/test-out/project-tools"
  cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
  export PATH="$root/test-out/project-tools/debug:$PATH"
else
  export PATH="$root/target/debug:$PATH"
fi
if ! command -v clang >/dev/null; then
  PATH="$PATH:$(nix build --no-link --print-out-paths --inputs-from "$root/../.." nixpkgs#clang)/bin"
fi
export CARGO_TARGET_DIR="$root/test-out/project-target"
work="$root/test-out/project"
rm -rf "$work"
mkdir -p "$work"

fail() {
  echo "project-test: $*" >&2
  cat "$work/out" "$work/err" >&2
  exit 1
}

# Runs a command in a directory: expect <code> <dir> <command>
expect() {
  local expected=$1 dir=$2 code=0
  shift 2
  (cd "$dir" && "$@") >"$work/out" 2>"$work/err" || code=$?
  [[ $code == "$expected" ]] || fail "$* in $dir: expected code $expected, found $code"
}

line() {
  grep -Fxq -- "$2" "$work/$1" || fail "$1 has no line: $2"
}

lacks() {
  if grep -Fq -- "$2" "$work/$1"; then fail "$1 contains: $2"; fi
}

copy() {
  local d="$work/$1" sample="$root/samples/steps/$2"
  mkdir -p "$d"
  (cd "$sample" && git ls-files -z | xargs -0 cp --parents -t "$d")
  sed -i "s|path = \"../../../crates/|path = \"$root/crates/|" "$d/Cargo.toml"
  printf '\n[workspace]\n' >>"$d/Cargo.toml"
  cp "$root/Cargo.lock" "$d/"
  echo "$d"
}

section() {
  sed -n "/^    \"$1\": {\$/,/^    }/p" "$2"
}

d=$(copy plain 01-functions)
printf '[embed.rust]\n' >"$d/leanfran.toml"
expect 0 "$d" "$LEANFRAN_CLI" status
expect 0 "$d" "$LEANFRAN_CLI" check
expect 0 "$d" "$LEANFRAN_CLI" status
grep -Fq '"functions": []' "$d/leanfran.lock" || fail "check of a crate without models wrote functions"
diff "$root/samples/steps/01-functions/leanfran.manifest.json" "$d/leanfran.manifest.json" || fail "check changed the manifest"
echo "project-test: leanfran check and status of a crate without #[leanfran::model]"

d=$(copy mixed 10-ensures)
(cd "$root/../C/samples/verified-clamp" && cp -r --parents src lean leanfran.toml "$d/")
rm "$d/src/main.c"
printf '\n[embed.rust]\n' >>"$d/leanfran.toml"
cp "$d/leanfran.lock" "$work/rust.lock"
function_row='step_10_ensures::saturating_double [ge]'
expect 0 "$d" "$LEANFRAN_CLI" --lang c check
lacks err Saturating
sed -n '/^    "rust": {$/,/^    }/p' "$d/leanfran.lock" | diff <(section rust "$work/rust.lock") - ||
  fail "the check of C changed the section of Rust"
expect 1 "$d" "$LEANFRAN_CLI" status
[[ $(cat "$work/out") == "clamp.clamp [refines]: proved
$function_row: stale" ]] || fail "status of C and Rust"
expect 1 "$d" "$LEANFRAN_CLI" status --output json
[[ $(cat "$work/out") == '{"c":{"blocks":[],"functions":[{"id":"clamp.clamp","label":"refines","replaces":"clamp","status":"proved"}],"theorems":[]},"rust":{"blocks":[],"functions":[{"id":"step_10_ensures::saturating_double","label":"ge","status":"stale"}],"theorems":[]}}' ]] ||
  fail "status --output json of C and Rust"
for pattern in /c/ '/rust/*' '!/rust/cache/' /lock; do
  grep -Fxq -- "$pattern" "$d/.leanfran/.gitignore" || fail ".leanfran/.gitignore: $(cat "$d/.leanfran/.gitignore")"
done
echo "project-test: leanfran check and status of C and Rust in one directory with one lockfile"

d=$(copy states 10-ensures)
status() {
  expect "$1" "$d" "$LEANFRAN_CLI" --lang rust status "${@:2}"
}
status 0
[[ $(cat "$work/out") == "$function_row: proved" ]] || fail "status of the committed sample"
expect 0 "$d/src" "$LEANFRAN_CLI" status --require proved
printf 'fn unrelated() {}\n' >>"$d/src/lib.rs"
status 0
sed -i 's|^pub fn saturating_double|pub fn saturating_twice|' "$d/src/lib.rs"
status 1
[[ $(cat "$work/out") == "step_10_ensures::saturating_twice [ge]: stale
step_10_ensures::saturating_double: removed" ]] || fail "status of a renamed function"
sed -i 's|^pub fn saturating_twice|pub fn saturating_double|' "$d/src/lib.rs"
sed -i 's|ensures(ge = double::ge)|ensures(ge = double::ge, also = double::ge)|' "$d/src/lib.rs"
status 1
[[ $(cat "$work/out") == "step_10_ensures::saturating_double [also]: stale
$function_row: stale" ]] || fail "status of a new obligation"
sed -i 's|#\[leanfran::model(ensures.*|#[leanfran::model]|' "$d/src/lib.rs"
status 0
[[ ! -s $work/out ]] || fail "status of a function without obligations prints a line"
cp "$root/samples/steps/10-ensures/src/lib.rs" "$d/src/lib.rs"
sed -i 's|#\[leanfran::model(|#[leanfran::model(unknown = 1, |' "$d/src/lib.rs"
status 1
line out "$function_row: stale"
grep -Eq '^src/lib.rs:[0-9]+:[0-9]+: error: expected `refines`, ' "$work/err" || fail "an attribute that does not parse"
cp "$root/samples/steps/10-ensures/src/lib.rs" "$d/src/lib.rs"
cp "$d/leanfran.lock" "$work/committed.lock"
sed -i 's|"compiler": "[0-9]*/[0-9.]*"|"compiler": "0/4.0.0"|' "$d/leanfran.lock"
status 1
line out "$function_row: stale"
cp "$work/committed.lock" "$d/leanfran.lock"
printf '\n-- edited\n' >>"$d/lean/Proofs/SaturatingDouble.lean"
status 1
line out "$function_row: stale"
expect 0 "$d" cargo build
lacks err 'leanfran:'
cp "$root/samples/steps/10-ensures/lean/Proofs/SaturatingDouble.lean" "$d/lean/Proofs/"
sed -i 's|Std.U32) : Bool|Std.U32 ) : Bool|' "$d/src/lib.rs"
status 1
line out 'step_10_ensures::spec::double: stale'
line out "$function_row: stale"
cp "$root/samples/steps/10-ensures/src/lib.rs" "$d/src/lib.rs"
cache=("$d"/.leanfran/rust/cache/*.rs)
mv "${cache[0]}" "$work/cache.rs"
status 1
line out "step_10_ensures::spec::double: missing ${cache[0]#"$d"/}"
mv "$work/cache.rs" "${cache[0]}"
status 0
echo "project-test: the lines and codes of status of new, removed and changed functions and blocks"

rust_status() {
  sed -i -z "s/\(\"label\": \"ge\",\n *\"status\": \)\"[a-z]*\"/\1\"$1\"/" "$d/leanfran.lock"
}
rust_status sorry
status 0
line out "$function_row: sorry"
status 1 --require proved
expect 1 "$d" "$LEANFRAN_CLI" status --require proved
printf '\n[check]\nrequire = "proved"\n' >>"$d/leanfran.toml"
expect 1 "$d" "$LEANFRAN_CLI" status
line out "$function_row: sorry"
expect 0 "$d" cargo build
cp "$work/committed.lock" "$d/leanfran.lock"
sed -i '/^\[check\]$/,$d' "$d/leanfran.toml"
echo "project-test: require of [check] decides the code of status, and cargo build does not read it"

printf '[check]\nrequire = "sorry"\n' >>"$d/leanfran.toml"
position=$(grep -n '^require' "$d/leanfran.toml" | cut -d: -f1)
expect 254 "$d" "$LEANFRAN_CLI" status
line err "leanfran.toml:$position:11: error: 'require' must be \"proved\""
sed -i '/^\[check\]$/,$d' "$d/leanfran.toml"
sed -i 's|^\[workspace\]|[package.metadata.leanfran]\nrequire = "proved"\n\n[workspace]|' "$d/Cargo.toml"
for command in sync check status; do
  expect 254 "$d" "$LEANFRAN_CLI" --lang rust "$command"
  line err 'leanfran: Cargo.toml: move the leanfran settings to leanfran.toml ([check])'
done
sed -i '/^\[package.metadata.leanfran\]/,/^$/d' "$d/Cargo.toml"
status 0
printf 'version = 1\naeneas = "a"\n' >"$d/leanfran.lock"
for command in check status; do
  expect 254 "$d" "$LEANFRAN_CLI" --lang rust "$command"
  line err 'leanfran: leanfran.lock is not a lock of leanfran --lang rust'
done
echo "project-test: errors of leanfran.toml, of the settings of Cargo.toml and of the lockfile"

races="$work/races"
mkdir -p "$races/crates"
(cd "$root/../C/samples/verified-clamp" && cp -r --parents src lean leanfran.toml "$races/")
rm "$races/src/main.c"
for i in {1..3}; do
  mkdir -p "$races/crates/c$i/src"
  printf '[package]\nname = "c%s"\nversion = "0.1.0"\nedition = "2021"\n\n[workspace]\n' "$i" >"$races/crates/c$i/Cargo.toml"
  touch "$races/crates/c$i/src/lib.rs"
done
printf '\n[embed.rust]\npaths = ["crates/c1", "crates/c2", "crates/c3"]\n' >>"$races/leanfran.toml"
section go "$root/../Go/samples/verified-clamp/leanfran.lock" >"$work/go.json"
inputs=$(sed -n '/^    "rust": {$/,/^      },$/p' "$work/committed.lock")
row() {
  printf '%s{"id": "%s::f", "source": "crates/%s/src/lib.rs", "hash": "h", "model": "m", "dependencies": [], "obligations": [], "data": {"instances": [], "items": [], "specs": []}}' "$2" "$1" "$1"
}
for round in {1..3}; do
  rm -rf "$races/.leanfran"
  {
    printf '{\n  "format": "leanfran-lock",\n  "version": 2,\n  "languages": {\n'
    sed 's/^    }$/    },/' "$work/go.json"
    printf '%s\n      "functions": [' "$inputs"
    row keep ''
    for i in {1..3}; do row "c$i" ', '; done
    printf ']\n    }\n  }\n}\n'
  } >"$races/leanfran.lock"
  pids=()
  "$LEANFRAN_CLI" --lang c check --dir "$races" >"$work/out" 2>"$work/err" & pids+=($!)
  for i in {1..3}; do
    "$LEANFRAN_CLI" --lang rust check --dir "$races/crates/c$i" >"$work/race.$i" 2>&1 & pids+=($!)
  done
  for pid in "${pids[@]}"; do
    wait "$pid" || fail "a check that runs at the same time as others failed: $(cat "$work"/race.*)"
  done
  grep -Fq '"source": "crates/keep/src/lib.rs"' "$races/leanfran.lock" || fail "round $round: the lock lacks a function outside paths"
  if grep '"source": "crates/c[0-9]' "$races/leanfran.lock"; then fail "round $round: an update of the lock was lost"; fi
  grep -Fq '"id": "clamp.clamp"' "$races/leanfran.lock" || fail "round $round: the lock lacks the section of C"
  section go "$races/leanfran.lock" | sed 's/^    },$/    }/' | diff "$work/go.json" - || fail "round $round: the section of Go changed"
done
echo "project-test: leanfran check of Rust and of C at the same time lose no update of the lock"

d=$(copy wrong 10-ensures)
run_tests() {
  expect "$1" "$d" env "${@:2}" cargo test -q
  grep -E -A2 '^step_10_ensures::' "$work/out" >"$work/failure" || true
}
run_tests 0 LEANFRAN_SEED=1
sed -i 's|^        x \* 2$|        x / 2|' "$d/src/lib.rs"
run_tests 101 LEANFRAN_SEED=1
cp "$work/failure" "$work/seed-1"
grep -Eq '^step_10_ensures::saturating_double \[ge\]: ge does not hold \(seed 1, run [0-9]+\)$' "$work/seed-1" &&
  grep -Fxq '  input: x=1' "$work/seed-1" && grep -Fxq '  result: 0' "$work/seed-1" ||
  fail "the message of a test that fails"
run_tests 101 LEANFRAN_RUNS=
diff "$work/seed-1" "$work/failure" || fail "the default seed"
run_tests 101 LEANFRAN_SEED=2
grep -q '(seed 2, run ' "$work/failure" || fail "LEANFRAN_SEED=2"
runs=$(sed -n 's/.*(seed 1, run \([0-9]*\))$/\1/p' "$work/seed-1")
run_tests 101 LEANFRAN_RUNS=$((runs + 1))
diff "$work/seed-1" "$work/failure" || fail "LEANFRAN_RUNS"
if [[ $runs -gt 0 ]]; then
  run_tests 0 LEANFRAN_RUNS="$runs"
fi
run_tests 101 LEANFRAN_RUNS=0
grep -Fq 'leanfran: LEANFRAN_RUNS must be a decimal number between 1 and 2147483647 (got "0")' "$work/out" || fail "LEANFRAN_RUNS=0"
echo "project-test: the tests of a wrong function fail with the same input for a seed"

# The rows of functions that an edit makes stale, in a copy of tests/verify with its committed lock.
d="$work/stale"
mkdir -p "$d"
(cd "$root/tests/verify" && git ls-files -z | xargs -0 cp --parents -t "$d")
verify=leanfran_verify_test
# The rows of an edit of a file: edits <file> <sed script> <line>...
edits() {
  local file="$d/src/$1" script=$2
  shift 2
  cp "$file" "$work/original.rs"
  sed -i "$script" "$file"
  if diff -q "$work/original.rs" "$file" >/dev/null; then fail "the edit $script changes nothing"; fi
  (cd "$d" && "$LEANFRAN_CLI" --lang rust status) >"$work/out" 2>"$work/err" || [[ $? == 1 ]] || fail "status"
  if [[ $# != 0 ]]; then printf "$verify::%s\n" "$@"; fi | diff - <(grep -E ' \[.*\]: stale$' "$work/out" | grep -Fv ' [opaque]') ||
    fail "the rows after $script in $file"
  cp "$work/original.rs" "$file"
}
edits arith.rs 's|^    x / HALF$|    x / HALF / 2|' 'arith::halve [halved]: stale'
edits arith.rs 's|HALF: u32 = 2|HALF: u32 = 4|' 'arith::halve [halved]: stale'
edits arith.rs 's|^const HALF|use std::cmp::Reverse as HALF;\n&|' 'arith::halve [halved]: stale'
edits arith.rs 's|^const HALF|use std::cmp::Reverse;\n\n&|'
edits arith.rs 's|^use crate::spec::specs;|use crate::{spec::specs};|'
edits arith.rs 's|^    half(x)$|    half(half(x))|' 'arith::halve [halved]: stale'
edits arith.rs 's|^    half(x)$|    // a comment\n&|'
edits arith.rs '1s|^|// a comment\n|'
edits arith.rs '$a fn unrelated() {}'
edits spec.rs '$a leanfran::lean! {\n    pub mod other;\n    r#"\n    def value : UInt32 := 1\n    "#\n}'
edits spec.rs 's|^    def max_ge |    def  max_ge |' 'generic::larger [refines.i64]: stale' 'generic::larger [refines.u32]: stale' 'generic::max_of [ge]: stale'
echo "project-test: an edit of a function, a helper, a constant, a use, a comment or a block makes only the functions that depend on it stale"

# The hash of a function holds the blocks that its spec uses.
hashes() {
  printf '{"root": "%s", "config": {}, "require": []}' "$d" >"$work/request"
  (cd "$d" && env LEANFRAN_VERSION="$("$LEANFRAN_CLI" --version | cut -d' ' -f2)" LEANFRAN_LEAN_VERSION="$(sed 's|.*:v||' "$root/../../lean-toolchain")" \
    LEANFRAN_GENERATOR_VERSION="$("$LEANFRAN_CLI" --lang rust --generator-version)" cargo leanfran scan <"$work/request") >"$work/out" 2>"$work/err" ||
    fail "scan"
  grep -o '"hash":"sha256:[0-9a-f]*","id":"[^"]*"' "$work/out"
}
sed -i '1,/imports = \["Aeneas"\]/s|imports = \["Aeneas"\]|&, uses = [crate::spec::base]|' "$d/src/spec.rs"
printf 'leanfran::lean! {\n    pub mod base;\n    r#"\n    def one : Nat := 1\n    "#\n}\n' >>"$d/src/spec.rs"
hashes >"$work/hashes"
sed -i 's|def one : Nat := 1|def one : Nat := 2|' "$d/src/spec.rs"
hashes >"$work/hashes.edited"
{ diff "$work/hashes" "$work/hashes.edited" || true; } | sed -n 's|^> .*"id":"\(.*\)"|\1|p' | sort >"$work/changed"
printf "$verify::%s\n" arith::bigger arith::double arith::halve arith::succ >"$work/some"
[[ -z $(comm -13 "$work/changed" "$work/some") ]] || fail "an edit of a used block does not change $(comm -13 "$work/changed" "$work/some")"
if grep -q '::generic::' "$work/changed"; then fail "an edit of a used block changes a function of another spec"; fi
echo "project-test: an edit of a block changes the functions whose spec uses it"

mkdir -p "$d/lean/Proofs"
printf 'import Proofs.TransHelper -- helper comment\n' >"$d/lean/Proofs/TransEntry.lean"
printf 'def transVal : Nat := 1\n' >"$d/lean/Proofs/TransHelper.lean"
printf 'leanfran::lean! {\n    #[lean(imports = ["Proofs.TransEntry"])]\n    pub mod uses_proof;\n    r#"\n    def check : Nat := 1\n    "#\n}\n' >>"$d/src/spec.rs"
run_scan() {
  printf '{"root": "%s", "config": {}, "require": []}' "$d" >"$work/request"
  (cd "$d" && env LEANFRAN_VERSION="$("$LEANFRAN_CLI" --version | cut -d' ' -f2)" LEANFRAN_LEAN_VERSION="$(sed 's|.*:v||' "$root/../../lean-toolchain")" \
    LEANFRAN_GENERATOR_VERSION="$("$LEANFRAN_CLI" --lang rust --generator-version)" cargo leanfran scan <"$work/request")
}
h1=$(run_scan | grep -o '"hash":"[0-9a-f]*","job":[^}]*"namespace":"uses_proof"' || true)
[[ -n $h1 ]] || fail "uses_proof hash missing"
printf 'def transVal : Nat := 2\n' >"$d/lean/Proofs/TransHelper.lean"
h2=$(run_scan | grep -o '"hash":"[0-9a-f]*","job":[^}]*"namespace":"uses_proof"' || true)
[[ $h1 != "$h2" ]] || fail "editing transitive Proofs.TransHelper did not change block hash"
rm "$d/lean/Proofs/TransHelper.lean"
if run_scan >"$work/out" 2>"$work/err"; then fail "scan succeeded with unreadable transitive Proofs.TransHelper"; fi
grep -Fq 'cannot read Proofs.TransHelper' "$work/err" || fail "missing transitive proof error: $(cat "$work/err")"
echo "project-test: transitive Proofs.* imports affect block freshness and report read errors"

# The specs are written in Rust, in the form of generated code.
d="$work/tests"
mkdir -p "$d/src"
cat >"$d/Cargo.toml" <<TOML
[package]
name = "my-tests"
version = "0.1.0"
edition = "2021"

[dependencies]
leanfran = { path = "$root/crates/leanfran" }

[workspace]
TOML
cp "$root/Cargo.lock" "$d/"
cat >"$d/src/lib.rs" <<'RS'
#![allow(unused_comparisons, arithmetic_overflow)]

#[rustfmt::skip]
mod s {
    #[leanfran::exported("s.even")]
    pub fn even(x: u32) -> bool { x % 2 == 0 }
    #[leanfran::exported("s.same")]
    pub fn same(x: u32) -> u32 { x }
    #[leanfran::exported("s.pos")]
    pub fn pos(_x: u32, r: u32) -> bool { 0 < r }
    #[leanfran::exported("s.small")]
    pub fn small(_x: u32, r: u32) -> bool { r < 10 }
    #[leanfran::exported("s.odd")]
    pub fn odd(_x: u32, r: u32) -> bool { r % 2 == 1 }
    #[leanfran::exported("s.upto")]
    pub fn upto(_x: u32, r: u32) -> bool { r <= 100 }
    #[leanfran::exported("s.not")]
    pub fn not(x: bool) -> bool { !x }
    #[leanfran::exported("s.kept")]
    pub fn kept(xs: Vec<u32>, n: u32, r: Vec<u32>) -> bool { r.len() >= xs.len().min(n as usize) }
    #[leanfran::exported("s.fails")]
    pub fn fails(x: u32, _r: u32) -> bool { if x > 100 { panic!("spec") } else { true } }
    pub mod __leanfran_spec { pub use super::*; }
}

#[leanfran::model(requires = s::even, refines = s::same)]
pub fn over(x: u32) -> u32 {
    if x > 100 { x + 1 } else { x }
}

#[leanfran::model(requires = s::even, refines = s::same)]
pub fn panics(x: u32) -> u32 {
    if x > 100 { panic!("boom") } else { x }
}

#[leanfran::model(ensures(small = s::small, pos = s::pos))]
pub fn ensures_panics(x: u32) -> u32 {
    if x > 100 { panic!("boom") } else { 1 }
}

#[leanfran::model(requires = s::even, ensures(small = s::small, pos = s::pos))]
pub fn small_first(x: u32) -> u32 {
    if x > 100 { x } else if x > 50 { 0 } else { 1 }
}

#[leanfran::model(requires = s::even, ensures(pos = s::pos, small = s::small))]
pub fn pos_first(x: u32) -> u32 {
    if x > 100 { x } else if x > 50 { 0 } else { 1 }
}

#[leanfran::model(requires = s::even, refines = s::same, ensures(small = s::small))]
pub fn refines_first(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(pos = s::pos, odd = s::odd))]
pub fn all_fail(x: u32) -> u32 {
    x * 0
}

#[leanfran::model(ensures(odd = s::odd, pos = s::pos))]
pub fn all_fail_reversed(x: u32) -> u32 {
    x * 0
}

#[leanfran::model(requires = s::even, refines = s::same, ensures(upto = s::upto))]
pub fn refines_fails_first(x: u32) -> u32 {
    if x > 100 { x + 1 } else { x }
}

#[leanfran::model(refines = s::not)]
pub fn not(x: bool) -> bool {
    x
}

#[leanfran::model(ensures(kept = s::kept))]
pub fn take(xs: &[u32], n: u32) -> Vec<u32> {
    xs.iter().copied().take(n as usize).filter(|x| *x < 1000).collect()
}

#[leanfran::model(requires = s::even, ensures(fails = s::fails))]
pub fn spec_fails(x: u32) -> u32 {
    x
}

#[leanfran::model(refines = s::same, strategy = crate::large)]
pub fn large_only(x: u32) -> u32 {
    x / 2
}

#[cfg(test)]
fn large() -> impl leanfran::check::proptest::strategy::Strategy<Value = u32> {
    1000u32..2000
}
RS
expect 101 "$d" cargo test -q
cp "$work/out" "$work/first"
# The failure of a function: failure <function> <line>...
failure() {
  local name=$1
  shift
  grep -A2 -E "^my_tests::$name( \[|:)" "$work/out" | sed 's/, run [0-9]*)/)/' >"$work/failure"
  printf '%s\n' "$@" | diff - "$work/failure" || fail "the failure of $name"
}
mismatch="mismatch (seed 1)"
failure over "my_tests::over [refines]: $mismatch" '  input: x=102' '  expected: 102, got: 103'
failure panics "my_tests::panics [refines]: $mismatch" '  input: x=102' '  expected: 102, got: failed: panic: boom'
failure ensures_panics 'my_tests::ensures_panics [small]: small does not hold (seed 1)' '  input: x=101' '  result: failed: panic: boom'
failure small_first 'my_tests::small_first [small]: small does not hold (seed 1)' '  input: x=102' '  result: 102'
failure pos_first 'my_tests::pos_first [small]: small does not hold (seed 1)' '  input: x=102' '  result: 102'
failure refines_first 'my_tests::refines_first [small]: small does not hold (seed 1)' '  input: x=10' '  result: 10'
failure all_fail 'my_tests::all_fail [pos]: pos does not hold (seed 1)' '  input: x=0' '  result: 0'
failure all_fail_reversed 'my_tests::all_fail_reversed [odd]: odd does not hold (seed 1)' '  input: x=0' '  result: 0'
failure refines_fails_first "my_tests::refines_fails_first [refines]: $mismatch" '  input: x=102' '  expected: 102, got: 103'
failure not "my_tests::not [refines]: $mismatch" '  input: x=false' '  expected: true, got: false'
failure take 'my_tests::take [kept]: kept does not hold (seed 1)' '  input: xs=[1000], n=1' '  result: []'
failure spec_fails 'my_tests::spec_fails [fails]: the spec failed (seed 1)' '  input: x=102' '  error: panic: spec'
failure large_only "my_tests::large_only [refines]: $mismatch" '  input: x=1000' '  expected: 1000, got: 500'
expect 101 "$d" cargo test -q
diff <(grep '^my_tests::' "$work/first" | sort) <(grep '^my_tests::' "$work/out" | sort) || fail "two runs with one seed"
expect 0 "$d" cargo test -q -- --list
[[ $(grep -c ': test$' "$work/out") == 13 ]] || fail "a function has one test"
echo "project-test: a function has one test, with refines before the ensures in their order and the smallest input"
