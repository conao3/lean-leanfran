#!/usr/bin/env bash
# A project of Rust and C in one directory with the real `cargo leanfran`: leanfran check and
# status of leanfran.toml, the sections of leanfran.lock, the root, require of [check], the lines
# and codes of status, and the errors of leanfran.toml, of old settings and of an old lockfile.
# It needs neither Charon nor Aeneas: the lockfile of samples/steps/10-ensures is committed.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_CLI="${LEANFRAN_CLI:-$root/../../.lake/build/bin/leanfran}"
cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
export PATH="$root/target/debug:$PATH"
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
expect 0 "$d" "$LEANFRAN_CLI" check
expect 0 "$d" "$LEANFRAN_CLI" status
[[ ! -e $d/leanfran.lock ]] || fail "check of a crate without models wrote a lockfile"
echo "project-test: leanfran check and status of a crate without #[leanfran::model]"

d=$(copy mixed 10-ensures)
(cd "$root/../C/samples/verified-clamp" && cp -r --parents src lean leanfran.toml "$d/")
rm "$d/src/main.c"
printf '\n[embed.rust]\n' >>"$d/leanfran.toml"
section rust "$d/leanfran.lock" >"$work/rust.json"
expect 0 "$d" "$LEANFRAN_CLI" --lang c check
lacks err Saturating
cp "$d/leanfran.lock" "$work/both.lock"
section rust "$d/leanfran.lock" | diff "$work/rust.json" - || fail "the check of C changed the section of Rust"
expect 0 "$d" "$LEANFRAN_CLI" status
[[ $(cat "$work/out") == "clamp.clamp [refines]: proved
crate::saturating_double [ge]: proved" ]] || fail "status of C and Rust"
expect 0 "$d/src" "$LEANFRAN_CLI" status --require proved
expect 0 "$d" cargo leanfran status --output json
diff "$work/out" <(sed 's/^    //; s/^"rust": //' "$work/rust.json") || fail "status --output json"
grep -Fxq '/c/' "$d/.leanfran/.gitignore" && grep -Fxq '!/rust/cache/' "$d/.leanfran/.gitignore" ||
  fail ".leanfran/.gitignore: $(cat "$d/.leanfran/.gitignore")"
echo "project-test: leanfran check and status of C and Rust in one directory with one lockfile"

printf 'fn unrelated() {}\n' >>"$d/src/lib.rs"
expect 0 "$d" cargo leanfran status
sed -i 's|^pub fn saturating_double|pub fn saturating_twice|' "$d/src/lib.rs"
expect 1 "$d" "$LEANFRAN_CLI" status
line out 'clamp.clamp [refines]: proved'
line out 'crate::saturating_twice [ge]: unextracted'
line out 'crate::saturating_double: removed'
sed -i 's|^pub fn saturating_twice|pub fn saturating_double|' "$d/src/lib.rs"
sed -i 's|ensures(ge = double::ge)|ensures(ge = double::ge, also = double::ge)|' "$d/src/lib.rs"
expect 1 "$d" cargo leanfran status
[[ $(cat "$work/out") == "crate::saturating_double [also]: unextracted
crate::saturating_double [ge]: stale" ]] || fail "status of a new obligation"
sed -i 's|#\[leanfran::model(ensures.*|#[leanfran::model]|' "$d/src/lib.rs"
expect 0 "$d" cargo leanfran status
[[ ! -s $work/out ]] || fail "status of a function without obligations prints a line"
cp "$root/samples/steps/10-ensures/src/lib.rs" "$d/src/lib.rs"
sed -i 's|"compiler": "[0-9]*/[0-9.]*"|"compiler": "0/4.0.0"|' "$d/leanfran.lock"
expect 1 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: stale'
cp "$work/both.lock" "$d/leanfran.lock"
echo "project-test: the lines and codes of status of new, removed and changed functions"

printf '\n-- edited\n' >>"$d/lean/Proofs/SaturatingDouble.lean"
expect 1 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: stale'
expect 1 "$d" "$LEANFRAN_CLI" status
line out 'crate::saturating_double [ge]: stale'
expect 0 "$d" cargo build
grep -Fq 'leanfran: crate::saturating_double: 1 obligation is stale (lean/ changed since `cargo leanfran check`)' "$work/err" ||
  fail "cargo build of an edited proof"
cp "$root/samples/steps/10-ensures/lean/Proofs/SaturatingDouble.lean" "$d/lean/Proofs/"
expect 0 "$d" cargo leanfran status
expect 0 "$d" cargo build
lacks err 'leanfran:'
printf 'import LeanGoModel.All\n' >"$d/lean/Proofs/More.lean"
expect 0 "$d" cargo leanfran status
printf 'theorem more : True := trivial\n' >"$d/lean/Proofs/More.lean"
expect 1 "$d" cargo leanfran status
rm "$d/lean/Proofs/More.lean"
printf '\ndef more : Nat := 1\n' >>"$d/lean/External.lean"
expect 1 "$d" cargo leanfran status
cp "$root/samples/steps/10-ensures/lean/External.lean" "$d/lean/"
expect 0 "$d" cargo leanfran status
echo "project-test: an edit of lean/ makes the obligations stale"

rust_status() {
  sed -i -z "s/\(\"label\": \"ge\",\n *\"status\": \)\"[a-z]*\"/\1\"$1\"/" "$d/leanfran.lock"
}
rust_status stale
expect 1 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: stale'
expect 0 "$d" cargo build
grep -Fq 'leanfran: crate::saturating_double: 1 obligation is stale (run `cargo leanfran check`)' "$work/err" ||
  fail "cargo build of an obligation that is not checked"
rust_status sorry
expect 0 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: sorry'
expect 1 "$d" cargo leanfran status --require proved
expect 1 "$d" "$LEANFRAN_CLI" status --require proved
expect 0 "$d" cargo build
printf '\n[check]\nrequire = "proved"\n' >>"$d/leanfran.toml"
expect 1 "$d" cargo leanfran status
expect 1 "$d" "$LEANFRAN_CLI" status
line out 'crate::saturating_double [ge]: sorry'
expect 101 "$d" cargo build
grep -Fq 'crate::saturating_double [ge]: sorry' "$work/err" || fail "cargo build with require"
cp "$work/both.lock" "$d/leanfran.lock"
expect 0 "$d" "$LEANFRAN_CLI" --lang c check
expect 0 "$d" "$LEANFRAN_CLI" status
expect 0 "$d" cargo build
echo "project-test: require of [check] holds for leanfran, cargo leanfran and cargo build"

sed -i 's|^require = "proved"|require = "sorry"|' "$d/leanfran.toml"
position=$(grep -n '^require' "$d/leanfran.toml" | cut -d: -f1)
expect 254 "$d" cargo leanfran status
line err "leanfran.toml:$position:11: error: 'require' must be \"proved\""
expect 254 "$d" "$LEANFRAN_CLI" status
line err "leanfran.toml:$position:11: error: 'require' must be \"proved\""
expect 101 "$d" cargo build
grep -Fq "leanfran.toml:$position:11: error: 'require' must be \"proved\"" "$work/err" || fail "cargo build of a wrong leanfran.toml"
sed -i 's|^require = "sorry"|require = "proved"|' "$d/leanfran.toml"
sed -i 's|^\[workspace\]|[package.metadata.leanfran]\nrequire = "proved"\n\n[workspace]|' "$d/Cargo.toml"
for command in init extract check status; do
  expect 254 "$d" cargo leanfran "$command"
  line err 'leanfran: Cargo.toml: move the leanfran settings to leanfran.toml ([check])'
done
expect 254 "$d" "$LEANFRAN_CLI" status
line out 'clamp.clamp [refines]: proved'
line err 'leanfran: Cargo.toml: move the leanfran settings to leanfran.toml ([check])'
expect 101 "$d" cargo build
grep -Fq 'leanfran: Cargo.toml: move the leanfran settings to leanfran.toml ([check])' "$work/err" ||
  fail "cargo build with the old settings"
sed -i '/^\[package.metadata.leanfran\]/,/^$/d' "$d/Cargo.toml"
echo "project-test: errors of leanfran.toml and of the settings of Cargo.toml"

races="$work/races"
mkdir -p "$races"
(cd "$root/../C/samples/verified-clamp" && cp -r --parents src lean leanfran.toml "$races/")
rm "$races/src/main.c"
for i in {1..12}; do
  mkdir -p "$races/c$i/src"
  printf '[package]\nname = "c%s"\nversion = "0.1.0"\nedition = "2021"\n\n[workspace]\n' "$i" >"$races/c$i/Cargo.toml"
  touch "$races/c$i/src/lib.rs"
done
section go "$root/../Go/samples/verified-clamp/leanfran.lock" >"$work/go.json"
inputs=$(sed -n '/^    "rust": {$/,/^      },$/p' "$work/both.lock")
row() {
  printf '%s{"id": "crate::f", "source": "c%s/src/lib.rs", "hash": "h", "model": "m", "dependencies": [], "obligations": [], "data": {"instances": [], "items": [], "specs": []}}' "$2" "$1"
}
for round in {1..5}; do
  rm -rf "$races/.leanfran"
  {
    printf '{\n  "format": "leanfran-lock",\n  "version": 2,\n  "languages": {\n'
    sed 's/^    }$/    },/' "$work/go.json"
    printf '%s\n      "functions": [' "$inputs"
    row keep ''
    for i in {1..12}; do row "$i" ', '; done
    printf ']\n    }\n  }\n}\n'
  } >"$races/leanfran.lock"
  pids=()
  "$LEANFRAN_CLI" --lang c check --dir "$races" >"$work/out" 2>"$work/err" & pids+=($!)
  for i in {1..12}; do
    (cd "$races/c$i" && cargo leanfran check) >"$work/race.$i" 2>&1 & pids+=($!)
  done
  for pid in "${pids[@]}"; do
    wait "$pid" || fail "a check that runs at the same time as others failed: $(cat "$work"/race.*)"
  done
  grep -Fq '"source": "ckeep/src/lib.rs"' "$races/leanfran.lock" || fail "round $round: the lock lacks a function of another crate"
  if grep '"source": "c[0-9]' "$races/leanfran.lock"; then fail "round $round: an update of the lock was lost"; fi
  grep -Fq '"id": "clamp.clamp"' "$races/leanfran.lock" || fail "round $round: the lock lacks the section of C"
  section go "$races/leanfran.lock" | sed 's/^    },$/    }/' | diff "$work/go.json" - || fail "round $round: the section of Go changed"
done
grep -Fxq /lock "$races/.leanfran/.gitignore" || fail ".leanfran/.gitignore: $(cat "$races/.leanfran/.gitignore")"
echo "project-test: cargo leanfran check of 12 crates and leanfran --lang c check at the same time lose no update of the lock"

printf 'version = 1\naeneas = "a"\n' >"$d/leanfran.lock"
for command in check status; do
  expect 254 "$d" cargo leanfran "$command"
  line err 'leanfran: leanfran.lock is not a lock of leanfran --lang rust'
done
expect 101 "$d" cargo build
grep -Fq 'leanfran.lock is not a lock of leanfran --lang rust' "$work/err" || fail "cargo build with an old lockfile"
echo "project-test: a lockfile that is not JSON is an error"

d=$(copy members/crates/double 10-ensures)
project="$work/members"
mv "$d/leanfran.lock" "$project/"
sed -i 's|"source": "|&crates/double/|; s|"file": "|&crates/double/|' "$project/leanfran.lock"
printf '[check]\nrequire = "proved"\n' >"$project/leanfran.toml"
expect 0 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: proved'
expect 0 "$d" cargo build
lacks err 'leanfran:'
touch "$d/Cargo.toml.orig"
expect 1 "$d" cargo leanfran status
line out 'crate::saturating_double [ge]: unextracted'
echo "project-test: the root is the first directory with leanfran.toml, and a packaged crate is its own"

d=$(copy wrong 10-ensures)
run_tests() {
  expect "$1" "$d" env "${@:2}" cargo test -q
  grep -E -A2 '^crate::' "$work/out" >"$work/failure" || true
}
run_tests 0 LEANFRAN_SEED=1
sed -i 's|^        x \* 2$|        x / 2|' "$d/src/lib.rs"
run_tests 101 LEANFRAN_SEED=1
cp "$work/failure" "$work/seed-1"
grep -Eq '^crate::saturating_double \[ge\]: ge does not hold \(seed 1, run [0-9]+\)$' "$work/seed-1" &&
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
