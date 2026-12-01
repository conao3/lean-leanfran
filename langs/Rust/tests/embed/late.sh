#!/usr/bin/env bash
# leanfran --lang rust sync of a crate whose code calls a block that imports the model of the crate:
# the first sync, a sync after an edit of the public functions of the block and of their callers, and
# the errors. It needs Charon, Aeneas and Mathlib, like tests/verify.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
cli="$root/../../.lake/build/bin/leanfran"
cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
export PATH="$root/target/debug:$PATH"
export CARGO_TARGET_DIR="$root/test-out/late-target"
work="$root/test-out/late"
rm -rf "$work"
mkdir -p "$work"

fail() {
  echo "late-test: $*" >&2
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

copied="leanfran: charon cannot compile late without the code of late::spec::counter: it compiles a copy without the bodies that need the code"

# sync with the copy of the crate, and another sync without it.
syncs() {
  expect 0 "$1" "$cli" --lang rust sync
  grep -Fxq "$copied" "$work/err" || fail "sync did not need the copy of the crate"
  expect 0 "$1" "$cli" --lang rust sync
  if grep -Fq 'charon cannot compile' "$work/err"; then fail "a sync without changes needed the copy"; fi
  (cd "$1" && "$cli" --lang rust status) >"$work/out" || true
  if grep -q '^late::spec::counter: ' "$work/out"; then fail "the block is out of date after sync"; fi
  expect 0 "$1" env LEANFRAN_CLI=/nonexistent LAKE=/nonexistent cargo run -q -p late
}

# The crate is a member of a workspace and has a package of it.
ws="$work/ws"
d="$ws/crates/late"
mkdir -p "$ws/crates"
cp -r "$root/tests/embed/fixtures/late" "$d"
cp "$root/Cargo.lock" "$ws/"
printf '[workspace]\nresolver = "2"\nmembers = ["crates/*"]\n' >"$ws/Cargo.toml"
printf '[embed.rust]\npaths = ["crates/late", "crates/shape"]\n\n[lake]\npackages-dir = "%s"\n' "$root/.lake-aeneas/packages" >"$ws/leanfran.toml"
for name in late shape; do
  mkdir -p "$ws/crates/$name/src"
  printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >"$ws/crates/$name/build.rs"
  cat >"$ws/crates/$name/Cargo.toml" <<TOML
[package]
name = "$name"
version = "0.1.0"
edition = "2021"

[dependencies]
leanfran = { path = "$root/crates/leanfran" }

[build-dependencies]
leanfran-build = { path = "$root/crates/leanfran-build" }
TOML
done
sed -i 's|^\[dependencies\]$|&\nshape = { path = "../shape" }|' "$d/Cargo.toml"
printf 'leanfran::lean! {\n    pub mod shapes;\n    r#"\n    def corners : UInt32 := 4\n    "#\n}\n' >"$ws/crates/shape/src/lib.rs"
printf '\npub const NOTE: &str = include_str!("note.txt");\n\npub fn corners() -> u32 {\n    shape::shapes::corners()\n}\n' >>"$d/src/lib.rs"
printf 'note' >"$d/src/note.txt"

expect 101 "$ws" cargo build -q -p late
syncs "$ws"
[[ $(cat "$work/out") == $'30 3\n3 left, full: false low 3' ]] || fail "the output of the crate"
(cd "$ws" && find . -path ./.leanfran -prune -o -type l -print) >"$work/links"
[[ ! -s $work/links ]] || fail "sync left links: $(cat "$work/links")"
cp -r "$d/.leanfran/rust/cache" "$work/cache"
expect 0 "$ws" "$cli" --lang rust check
diff -r "$work/cache" "$d/.leanfran/rust/cache" || fail "check changed the code"
echo "late-test: the first sync of a crate that calls a block that imports its model"

sed -i 's|structure Report where|structure Summary where|; s|: Report := ⟨|: Summary := ⟨|; s|left : UInt32|rest : UInt32|
  s|def left (c : Counter) : Std.U32 := .*|def rest (c : Counter) (n : UInt32) : UInt32 := c.max.val.toUInt32 - c.count.val.toUInt32 + n|
  s|spec::counter::left(c.clone())|spec::counter::rest(c.clone(), 10)|' "$d/src/lib.rs"
sed -i 's|Report|Summary|g; s|self\.left|self.rest|; s|report\.left|report.rest|; s|counter::left(c.clone())|counter::rest(c.clone(), 1)|' "$d/src/report.rs"
syncs "$ws"
[[ $(cat "$work/out") == $'30 4\n3 left, full: false low 13' ]] || fail "the output of the crate after the edit"
echo "late-test: an edit of the functions and types of the block and of their callers"

sed -i 's|counter::rest(c.clone(), 1)|counter::rest(c.clone())|; s|def rest (c : Counter) (n : UInt32)|def rest (n : UInt32) (c : Counter)|' "$d/src/report.rs" "$d/src/lib.rs"
expect 254 "$ws" "$cli" --lang rust sync
grep -Fq 'error[E0061]: this function takes 2 arguments but 1 argument was supplied' "$work/err" &&
  grep -Eq -- '--> crates/late/src/report.rs:[0-9]+:[0-9]+' "$work/err" || fail "an error of the callers"
sed -i 's|counter::rest(c.clone())|counter::rest(1, c.clone())|; s|spec::counter::rest(c.clone(), 10)|spec::counter::rest(10, c.clone())|' "$d/src/report.rs" "$d/src/lib.rs"
expect 0 "$ws" "$cli" --lang rust sync
expect 0 "$ws" cargo run -q -p late
[[ $(cat "$work/out") == $'30 4\n3 left, full: false low 13' ]] || fail "the output of the crate after an error"
echo "late-test: sync reports the errors of the callers when the block has its code"

# A type that only the body gives.
printf '\npub fn all(c: &Counter) -> impl Iterator<Item = u32> {\n    (0..spec::counter::upper(c.clone())).map(|n| n + 1)\n}\n' >>"$d/src/lib.rs"
sed -i 's|^        def bounded |        def upper (c : Counter) : UInt32 := c.max.val.toUInt32\n\n&|' "$d/src/lib.rs"
expect 254 "$ws" "$cli" --lang rust sync
grep -Fxq "leanfran: charon cannot compile late without the code of late::spec::counter, which imports the model of the crate: take the code at the errors out (a comment), run 'leanfran --lang rust sync', put it back and run sync again" "$work/err" &&
  grep -Eq -- '--> crates/late/src/lib.rs:[0-9]+:[0-9]+' "$work/err" || fail "a body that the declaration needs"
cp "$d/src/lib.rs" "$work/lib.rs"
sed -i '/^pub fn all/,$d' "$d/src/lib.rs"
expect 0 "$ws" "$cli" --lang rust sync
cp "$work/lib.rs" "$d/src/lib.rs"
expect 0 "$ws" "$cli" --lang rust sync
expect 0 "$ws" cargo build -q -p late
echo "late-test: a body that Charon needs is reported, and the steps of the message generate the block"

# sync does not wait for a build whose build script waits for sync.
sed -i 's|def corners : UInt32 := 4|def corners : UInt32 := 5|' "$ws/crates/shape/src/lib.rs"
sed -i 's|^        c.max - c.count$|        c.max - c.count + 0|' "$d/src/lib.rs"
printf '\n// edited\n' >>"$d/src/report.rs"
(cd "$ws" && timeout 600 env LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$cli" "$cli" --lang rust sync >"$work/sync" 2>&1) & sync=$!
(cd "$ws" && timeout 600 env LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$cli" cargo build -q -p late >"$work/build" 2>&1) || fail "cargo build at the time of a sync: $(cat "$work/build")"
wait "$sync" || fail "sync at the time of a cargo build: $(cat "$work/sync")"
expect 0 "$ws" "$cli" --lang rust sync
echo "late-test: LEANFRAN_AUTO_SYNC=1 of a build and a sync at the same time"
