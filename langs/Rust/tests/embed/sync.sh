#!/usr/bin/env bash
# `leanfran --lang rust sync` with the real `cargo leanfran scan`: it reproduces the committed code,
# and `cargo build` uses the code without Lean. Lean packages of leanfran.toml, several crates in one
# project, the positions of errors, and the errors of the settings.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
cli="$root/../../.lake/build/bin/leanfran"
bin="$root/target/debug/cargo-leanfran"
if [[ ! -x $bin ]] ||
  find "$root/crates/leanfran" "$root/crates/leanfran-build" "$root/crates/leanfran-macros" "$root/crates/cargo-leanfran" \
    "$root/Cargo.toml" "$root/Cargo.lock" -newer "$bin" -print -quit | grep -q .; then
  export CARGO_TARGET_DIR="$root/test-out/sync-tools"
  cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
  export PATH="$root/test-out/sync-tools/debug:$PATH"
else
  export PATH="$root/target/debug:$PATH"
fi
export CARGO_TARGET_DIR="$root/test-out/sync-target"
fixtures="$root/tests/embed/fixtures"
work="$root/test-out/sync"
rm -rf "$work"
mkdir -p "$work"

fail() {
  echo "sync-test: $*" >&2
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

sync() {
  expect "$1" "$2" "$cli" --lang rust sync
}

line() {
  grep -Fxq -- "$1" "$work/err" || fail "no line: $1"
}

manifest() {
  cat <<TOML
[package]
name = "$1"
version = "0.1.0"
edition = "2021"

[dependencies]
leanfran = { path = "$root/crates/leanfran" }

[build-dependencies]
leanfran-build = { path = "$root/crates/leanfran-build" }
TOML
}

# The files of a crate that the fixtures leave out: crate_files <dir> <name>
crate_files() {
  manifest "$2" >"$1/Cargo.toml"
  printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >"$1/build.rs"
}

# cargo, without leanfran and Lean.
cached() {
  LEANFRAN_CLI=/nonexistent/leanfran LAKE=/nonexistent/lake cargo "$@"
}

fixture() {
  local d="$work/$1"
  mkdir -p "$d"
  cp -r "$fixtures/$2/." "$d/"
  echo "$d"
}

d="$work/embed"
mkdir -p "$d"
(cd "$root/tests/embed" && git ls-files -z src Cargo.toml build.rs .leanfran/.gitignore | xargs -0 cp --parents -t "$d")
committed="$root/tests/embed/.leanfran/rust/cache"
sync 0 "$d"
diff -r "$committed" "$d/.leanfran/rust/cache" || fail "sync does not reproduce the committed code"
diff "$root/tests/embed/leanfran.manifest.json" "$d/leanfran.manifest.json" || fail "sync does not reproduce the committed manifest"
grep -Fxq '    "rust": {' "$d/leanfran.manifest.json" || fail "leanfran.manifest.json has no section of Rust"
[[ ! -e $d/leanfran.lock && ! -e $d/lean ]] || fail "sync wrote leanfran.lock or lean/"
git init -q "$d"
for f in "$d"/.leanfran/rust/cache/*; do
  if git -C "$d" check-ignore -q "$f"; then fail "git ignores $f"; fi
done
git -C "$d" check-ignore -q "$d/.leanfran/rust/workspace/lakefile.toml" || fail "git does not ignore the workspace"
echo "sync-test: sync reproduces the committed code"

cp "$d/leanfran.manifest.json" "$work/manifest"
first=$(find "$committed" -name '*.rs' | sort | head -n 1)
cp "$first" "$d/.leanfran/rust/cache/stale.rs"
echo '// kept' >"$d/.leanfran/rust/cache/kept.rs"
sync 0 "$d"
[[ ! -e $d/.leanfran/rust/cache/stale.rs ]] || fail "sync kept the file of no block"
[[ -e $d/.leanfran/rust/cache/kept.rs ]] || fail "sync removed a file that leanfran did not generate"
line "leanfran: removed .leanfran/rust/cache/stale.rs"
diff "$work/manifest" "$d/leanfran.manifest.json" || fail "a second sync changed the manifest"
echo "sync-test: sync removes the files of no block from the cache"

d=$(fixture require sync/require)
app="$d/app"
crate_files "$app" require-app
printf '\n[workspace]\n' >>"$app/Cargo.toml"
sync 0 "$app"
cache=("$app"/.leanfran/rust/cache/*.rs)
expect 0 "$app" cached run -q
[[ $(cat "$work/out") == 42 ]] || fail "the crate printed another number"
printf 'def Extra.twice (n : Nat) : Nat := n * 2 + 0\n@[inline] def Extra.three : Nat := 3\n' >"$d/extra/Extra.lean"
sync 0 "$app"
[[ ${cache[*]} == "$(echo "$app"/.leanfran/rust/cache/*.rs)" ]] || fail "a Lean package of leanfran.toml changed the key"
printf 'def Extra.twice (n : Nat) : Nat := n - "a"\n' >"$d/extra/Extra.lean"
sync 254 "$app"
echo "sync-test: cargo build uses the block that imports a package of [[require]] without Lean"

d=$(fixture paths sync/paths)
crate_files "$d/crates/a" a
crate_files "$d/crates/b" b
sed -i 's|^\[dependencies\]$|&\na = { path = "../a" }|' "$d/crates/b/Cargo.toml"
printf '[workspace]\nresolver = "2"\nmembers = ["crates/a", "crates/b"]\n' >"$d/Cargo.toml"
sync 0 "$d/crates/b/src"
line "leanfran: 3 blocks checked and generated"
grep -Fq '"name": "a::geometry::shapes"' "$d/leanfran.manifest.json" || fail "the manifest has no block of a"
grep -Fq '"source": "crates/b/src/main.rs"' "$d/leanfran.manifest.json" || fail "the manifest has no file of b"
expect 0 "$d" cached run -q -p b
[[ $(cat "$work/out") == "6 4" ]] || fail "the crates printed other numbers"
echo "sync-test: the crates of paths"

sed -i 's|def corners : UInt32 := 4|def corners : UInt32 := "a"|' "$d/crates/b/src/main.rs"
sync 254 "$d/crates"
grep -q '^b/src/main.rs:4:36: error: (lean block b::geometry::shapes, Lean 1:24) ' "$work/err" || fail "the position of a type error"
echo 'fn' >>"$d/crates/b/src/main.rs"
sync 254 "$d"
grep -q '^crates/b/src/main.rs:[0-9]*:[0-9]*: error: cannot parse the file: ' "$work/err" || fail "the position of a parse error"
sed -i 's|name = "b"|name = "a"|' "$d/crates/b/Cargo.toml"
sync 254 "$d"
line "leanfran: crates/a/Cargo.toml and crates/b/Cargo.toml both name the crate a"
printf '[embed.rust]\npaths = ["crates/c"]\n' >"$d/leanfran.toml"
sync 254 "$d"
line "leanfran: no Cargo.toml in crates/c; set the paths of [embed.rust] in leanfran.toml to the directories of the crates"
printf '[embed.rust]\n' >"$d/leanfran.toml"
sync 254 "$d"
line "leanfran: Cargo.toml: no package name"
d=$(fixture bad-proof bad-proof)
crate_files "$d" bad-proof
sync 254 "$d"
grep -q '^src/lib.rs:7:22: error: (lean block bad_proof::bad, Lean [0-9:]*) omega could not prove the goal' "$work/err" ||
  fail "the position of a wrong proof"
echo "sync-test: the errors of crates and of Lean have the positions of the Rust files"

d=$(fixture local sync/local)
crate_files "$d" local
printf '\n[workspace]\n' >>"$d/Cargo.toml"
answer() {
  expect 0 "$d" cached run -q
  [[ $(cat "$work/out") == "$1" ]] || fail "the crate printed another number than $1"
}
sync 0 "$d"
answer 11
expect 0 "$d" "$cli" --lang rust status
printf 'def nestedValue : UInt32 := 2\n' >"$d/lean/local/Nested/Values.lean"
answer 11
expect 1 "$d" "$cli" --lang rust status
grep -Fxq 'local::policy: stale' "$work/out" || fail "an edit of a Lean package of the project does not make its blocks stale"
sync 0 "$d"
answer 12
printf 'def dependencyValue : UInt32 := 1\n' >"$d/lean/dep/Dependency.lean"
sync 0 "$d"
answer 13
expect 0 "$d" "$cli" --lang rust status
echo "sync-test: blocks that import the modules of a Lean package in the crate, and what it imports"

d=$(fixture model sync/require)/app
crate_files "$d" model-app
rm "$d/leanfran.toml"
sed -i 's|"Extra"|"LeanRustGen.Model.model_app.Types"|' "$d/src/main.rs"
sync 254 "$d"
grep -q 'unknown module prefix .LeanRustGen.Model' "$work/err" ||
  grep -q 'LeanRustGen.Model.model_app.Types' "$work/err" || fail "a block that imports the model of a crate without functions"
[[ ! -e $d/.leanfran/rust/cache ]] || fail "sync generated a block whose import does not exist"
echo "sync-test: a block that imports the model of a crate without functions"

d=$(fixture auto sync/auto)
crate_files "$d" auto
printf '\n[workspace]\n' >>"$d/Cargo.toml"
edited() {
  sed -i "s|def value : UInt32 := [0-9]*|def value : UInt32 := $1|" "$d/src/main.rs"
}
# cargo with LEANFRAN_AUTO_SYNC=1 and this compiler. A sync that waits for itself does not end.
auto() {
  timeout 300 env LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$cli" cargo "$@"
}
stale="leanfran: the Lean block auto::spec::plain is out of date; run 'leanfran --lang rust sync'"
expect 101 "$d" cached build -q
grep -Fq "$stale" "$work/err" || fail "a block without code"
expect 0 "$d" auto run -q
[[ $(cat "$work/out") == 1 ]] || fail "the crate printed another number than 1"
expect 0 "$d" "$cli" --lang rust status
expect 0 "$d" cached run -q
edited 2
for value in '' 0 true; do
  expect 101 "$d" env LEANFRAN_AUTO_SYNC="$value" LEANFRAN_CLI="$cli" cargo build -q
  grep -Fq "$stale" "$work/err" || fail "LEANFRAN_AUTO_SYNC=$value"
done
expect 0 "$d" auto run -q
[[ $(cat "$work/out") == 2 ]] || fail "the crate printed another number than 2"
expect 0 "$d" auto build -q
expect 0 "$d" env LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=/nonexistent cargo build -v
grep -q 'Fresh auto ' "$work/err" || fail "a build after LEANFRAN_AUTO_SYNC=1 is not fresh"
edited 3
expect 101 "$d" env LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=/nonexistent cargo build -q
grep -Fq 'leanfran: LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)' "$work/err" ||
  fail "LEANFRAN_AUTO_SYNC=1 without the compiler"
sed -i 's|UInt32 := 3|UInt32 := "a"|' "$d/src/main.rs"
expect 101 "$d" auto build -q
grep -Eq 'src/main.rs:[0-9]+:[0-9]+: error: \(lean block auto::spec::plain, ' "$work/err" &&
  grep -Fq "leanfran: \`leanfran --lang rust sync --dir $d\` failed (exit status: 254)" "$work/err" ||
  fail "LEANFRAN_AUTO_SYNC=1 with a block that Lean rejects"
sed -i 's|UInt32 := "a"|UInt32 := 3|' "$d/src/main.rs"
cp "$d/Cargo.toml" "$d/Cargo.toml.orig"
expect 101 "$d" auto build -q
grep -Fq "$stale" "$work/err" || fail "LEANFRAN_AUTO_SYNC=1 in a crate of a registry"
rm "$d/Cargo.toml.orig"
printf '[embed.rust]\npaths = ["."]\n' >"$d/leanfran.toml"
mkdir "$d/sub"
cp -r "$d/src" "$d/build.rs" "$d/sub/"
sed 's|"auto"|"sub"|' "$d/Cargo.toml" >"$d/sub/Cargo.toml"
expect 101 "$d/sub" auto build -q
grep -Fq "leanfran: the Lean block sub::spec::plain is out of date; run 'leanfran --lang rust sync'" "$work/err" ||
  fail "LEANFRAN_AUTO_SYNC=1 in a crate outside paths"
rm -r "$d/sub"
expect 0 "$d" auto run -q
[[ $(cat "$work/out") == 3 ]] || fail "the crate printed another number than 3"
echo "sync-test: LEANFRAN_AUTO_SYNC=1 runs sync for a block that is out of date"

# A block that imports the model of the crate: sync would compile the crate.
sed -i 's|pub mod plain|#[lean(imports = ["LeanRustGen.Model.auto.Types"])]\n        &|' "$d/src/main.rs"
edited 4
printf 'pub mod early {\n    leanfran::lean! {\n        pub mod other;\n        r#"\n        def value : UInt32 := 5\n        "#\n    }\n}\n' >>"$d/src/main.rs"
expect 101 "$d" auto build -q
grep -Fq "$stale" "$work/err" || fail "LEANFRAN_AUTO_SYNC=1 with a block that imports the model"
grep -Fq 'leanfran: the Lean block auto::early::other' "$work/err" && fail "LEANFRAN_AUTO_SYNC=1 left a block that does not import the model"
[[ ! -e $d/.leanfran/rust/translate && ! -e $d/target/leanfran ]] || fail "LEANFRAN_AUTO_SYNC=1 ran translate"
grep -lq 'def value : UInt32 := 5' "$d"/.leanfran/rust/workspace/LeanRustGen/Embed/auto/*/other.lean || fail "the block that does not import the model"
echo "sync-test: LEANFRAN_AUTO_SYNC=1 stops at a block that imports the model, and does not run translate"

mkdir "$work/bin"
printf '#!/bin/sh\necho "leanfran 0.0.1 (Lean 4.0.0)"\n' >"$work/bin/cargo-leanfran"
chmod +x "$work/bin/cargo-leanfran"
expect 255 "$d" env PATH="$work/bin:$PATH" "$cli" --lang rust sync
grep -q '^leanfran: the Cargo command cargo-leanfran 0.0.1 is installed, but this compiler is ' "$work/err" ||
  fail "another release of cargo-leanfran"
printf '#!/bin/sh\nexit 101\n' >"$work/bin/cargo-leanfran"
expect 255 "$d" env PATH="$work/bin:$PATH" "$cli" --lang rust sync
grep -q '^leanfran: could not run `cargo leanfran`; install it with ' "$work/err" || fail "no cargo-leanfran"
echo "sync-test: cargo-leanfran has the release of the compiler"
