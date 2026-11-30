#!/usr/bin/env bash
# cargo leanfran on copies of this crate: extract and check reproduce the committed files and
# states, a proof that does not build is failed, a change of a function, of a function it calls
# or of a spec makes its obligations stale, require = "proved" stops the build, a wrong spec path
# or argument type is a rustc error, the test of a refines catches a wrong implementation, and
# the test of an opaque function catches a wrong model.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src="$root/tests/verify"
export LEANFRAN_CLI="${LEANFRAN_CLI:-$root/../../.lake/build/bin/leanfran}"
cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
clr="$root/target/debug/cargo-leanfran"
work="$root/test-out/verify"
rm -rf "$work"
mkdir -p "$work"
export CARGO_TARGET_DIR="$root/test-out/verify-target"

copy() {
  local d="$work/$1"
  mkdir -p "$d"
  (cd "$src" && cp -r Cargo.toml build.rs src tests lean leanfran.lock .leanfran "$d/")
  sed -i "s|path = \"../../crates/|path = \"$root/crates/|" "$d/Cargo.toml"
  printf '\n[workspace]\n' >>"$d/Cargo.toml"
  sed -i "s|^packagesDir = .*|packagesDir = \"$root/.lake-aeneas/packages\"|" "$d/lean/lakefile.toml"
  echo "$d"
}

fail() {
  echo "verify-test: $*" >&2
  exit 1
}

expect_code() {
  local expected="$1" code=0
  shift
  "$@" || code=$?
  [[ $code == "$expected" ]] || fail "$*: expected code $expected, found $code"
}

expect_status() {
  local d="$1" rust="$2" label="$3" status="$4" code=0
  "$clr" leanfran status --manifest-path "$d/Cargo.toml" >"$work/status.txt" || code=$?
  [[ $code == 0 || $code == 1 ]] || fail "status exited with $code in $d"
  grep -Fxq "$rust [$label]: $status" "$work/status.txt" || fail "$rust $label is not $status in $d"
}

d=$(copy fresh)
(cd "$d" && cargo build 2>"$work/fresh.log")
if grep -q "leanfran:" "$work/fresh.log"; then
  fail "a build of the committed crate reports: $(cat "$work/fresh.log")"
fi
expect_status "$d" crate::arith::bigger refines proved
expect_status "$d" crate::arith::double refines sorry
expect_status "$d" crate::arith::halve halved missing
expect_status "$d" crate::arith::succ pos mismatch
expect_status "$d" crate::effects::guarded same axioms
expect_status "$d" crate::counter::Counter::reset refines proved
expect_code 0 "$clr" leanfran status --manifest-path "$d/Cargo.toml" >/dev/null
expect_code 1 "$clr" leanfran status --require proved --manifest-path "$d/Cargo.toml" >/dev/null
(cd "$d" && "$clr" leanfran extract && "$clr" leanfran check >/dev/null) 2>"$work/check.log" ||
  fail "extract and check: $(cat "$work/check.log")"
(cd "$d" && expect_code 1 "$clr" leanfran check --require proved >/dev/null 2>"$work/check.log")
grep -q "^leanfran: obligations did not pass check$" "$work/check.log" || fail "check: $(cat "$work/check.log")"
diff -r -I '^ *Source: ' "$src/lean/LeanRustGen" "$d/lean/LeanRustGen" ||
  fail "extract and check do not reproduce lean/LeanRustGen"
diff "$src/leanfran.lock" "$d/leanfran.lock" ||
  fail "extract and check do not reproduce leanfran.lock"
echo "verify-test: extract and check reproduce the committed model, obligations, csimp and lockfile"
cat >"$d/lean/Proofs/Halve.lean" <<'LEAN'
import LeanRustGen.Obligation.leanfran_verify_test.arith

theorem leanfran_verify_test.arith.halve.proof.halved :
    leanfran_verify_test.arith.halve.obligation.halved := by
  exact 0
LEAN
(cd "$d" && expect_code 1 "$clr" leanfran check >/dev/null 2>"$work/failed.log")
grep -q '^lean/Proofs/Halve.lean:5:8: error: ' "$work/failed.log" || fail "a proof that does not build: $(cat "$work/failed.log")"
grep -q '^error: ' "$work/failed.log" && fail "a message of lake: $(cat "$work/failed.log")"
expect_status "$d" crate::arith::halve halved failed
expect_code 1 "$clr" leanfran status --manifest-path "$d/Cargo.toml" >/dev/null
expect_status "$d" crate::arith::bigger refines proved
echo "verify-test: a proof whose file does not build is failed, and the others are checked"

cp "$d/lean/External.lean" "$work/External.lean"
printf '\ndef broken : Nat := "a"\n' >>"$d/lean/External.lean"
(cd "$d" && expect_code 254 "$clr" leanfran check >/dev/null 2>"$work/external.log")
grep -Eq '^lean/External.lean:[0-9]+:20: error: ' "$work/external.log" || fail "lean/External.lean that does not build: $(cat "$work/external.log")"
grep -q '^error: ' "$work/external.log" && fail "a message of lake: $(cat "$work/external.log")"
grep -q '^leanfran: lake build failed outside lean/Proofs/ (External.lean)$' "$work/external.log" ||
  fail "lean/External.lean that does not build: $(cat "$work/external.log")"
cp "$work/External.lean" "$d/lean/External.lean"
echo "verify-test: errors of lake build have the form <file>:<line>:<column>: error: <message>"

d=$(copy stale)
sed -i 's|    x / 2|    x / 4|' "$d/src/arith.rs"
sed -i 's|        a$|        a.max(b)|' "$d/src/arith.rs"
(cd "$d" && cargo build 2>"$work/stale.log")
grep -q "leanfran: crate::arith::halve: 1 obligation is stale (crate::arith::half changed" "$work/stale.log" ||
  fail "a change of a called function is not reported: $(cat "$work/stale.log")"
grep -q "leanfran: crate::arith::bigger: 1 obligation is stale (crate::arith::bigger changed" "$work/stale.log" ||
  fail "a change of a modelled function is not reported: $(cat "$work/stale.log")"
expect_status "$d" crate::arith::bigger refines stale
expect_code 1 "$clr" leanfran status --manifest-path "$d/Cargo.toml" >/dev/null
expect_code 1 "$clr" leanfran check --manifest-path "$d/Cargo.toml" >/dev/null 2>"$work/stale-check.log"
grep -q "^leanfran: the source changed since .cargo leanfran extract. " "$work/stale-check.log" ||
  fail "check of a changed source: $(cat "$work/stale-check.log")"
expect_status "$d" crate::arith::double refines sorry
sed -i 's|    def small (x : Std.U32) : Bool := decide (x.val < 1000)|    def small (x : Std.U32) : Bool := decide (x.val < 999)|' "$d/src/spec.rs"
(cd "$d" && cargo build 2>"$work/spec.log")
grep -q "leanfran: crate::arith::succ: 1 obligation is stale (a spec changed" "$work/spec.log" ||
  fail "a change of a spec is not reported: $(cat "$work/spec.log")"
sed -i "s|#\[leanfran::model(instances = \[u32, i64\], ensures|#[leanfran::model(instances = [u32], ensures|" "$d/src/generic.rs"
(cd "$d" && cargo build 2>"$work/instances.log")
grep -q "leanfran: crate::generic::max_of: 1 obligation is stale (.*instances of crate::generic::max_of changed" "$work/instances.log" ||
  fail "a change of the instances is not reported: $(cat "$work/instances.log")"
echo "verify-test: changes of a function, a called function and a spec make the obligations stale"

d=$(copy require)
printf '[check]\nrequire = "proved"\n' >"$d/leanfran.toml"
if (cd "$d" && cargo build -q 2>"$work/require.log"); then
  fail "require = \"proved\" builds with unproved obligations"
fi
grep -Fq "crate::arith::double [refines]: sorry" "$work/require.log" || fail "require: $(cat "$work/require.log")"
grep -Fq "crate::effects::guarded [same]: axioms" "$work/require.log" || fail "require: $(cat "$work/require.log")"
echo "verify-test: require = \"proved\" lists the obligations that are not proved"

d=$(copy wrong-path)
sed -i 's|refines = specs::double|refines = specs::doubled|' "$d/src/arith.rs"
if (cd "$d" && cargo build 2>"$work/wrong-path.log"); then
  fail "a spec path that does not exist compiles"
fi
grep -q "cannot find function \`doubled\` in module \`specs\`" "$work/wrong-path.log" ||
  fail "wrong path: $(cat "$work/wrong-path.log")"
d=$(copy wrong-type)
sed -i 's|ensures(halved = specs::halved)|ensures(halved = specs::all_zero)|' "$d/src/arith.rs"
if (cd "$d" && cargo build 2>"$work/wrong-type.log"); then
  fail "a spec of other argument types compiles"
fi
grep -q "expected \`Vec<u32>\`, found \`u32\`" "$work/wrong-type.log" || fail "wrong type: $(cat "$work/wrong-type.log")"
d=$(copy wrong-instance)
sed -i "s|#\[leanfran::model(instances = \[u32, i64\], ensures|#[leanfran::model(instances = [u32, u8], ensures|" "$d/src/generic.rs"
if (cd "$d" && cargo build 2>"$work/wrong-instance.log"); then
  fail "a type the spec is not instantiated for compiles"
fi
grep -q "the trait bound \`u8: spec::generic_specs::__leanfran_inst::MaxGe\` is not satisfied" "$work/wrong-instance.log" ||
  fail "wrong instance: $(cat "$work/wrong-instance.log")"
echo "verify-test: rustc rejects a wrong spec path and a spec of other argument types"

d=$(copy wrong-impl)
sed -i 's|        b$|        a|' "$d/src/arith.rs"
if (cd "$d" && cargo test -q --lib 2>"$work/wrong-impl.log" >"$work/wrong-impl.out"); then
  fail "the test of refines passes for a wrong implementation"
fi
grep -q "check_refines" "$work/wrong-impl.out" || fail "wrong impl: $(cat "$work/wrong-impl.out")"
grep -Eq '^crate::arith::bigger \[refines\]: mismatch \(seed 1, run [0-9]+\)$' "$work/wrong-impl.out" &&
  grep -Eq '^  input: a=[0-9]+, b=[0-9]+$' "$work/wrong-impl.out" &&
  grep -Eq '^  expected: [0-9]+, got: [0-9]+$' "$work/wrong-impl.out" ||
  fail "wrong impl message: $(cat "$work/wrong-impl.out")"
echo "verify-test: the test of a refines catches a wrong implementation"

d=$(copy wrong-model)
sed -i 's|else ok 100#u32|else ok 99#u32|' "$d/lean/External.lean"
if (cd "$d" && cargo test -q --lib 2>"$work/wrong-model.log" >"$work/wrong-model.out"); then
  fail "the test of an opaque function passes for a wrong model"
fi
grep -q "__leanfran_opaque_clamp::check_model" "$work/wrong-model.out" &&
  grep -Eq '^crate::effects::clamp \[opaque\]: mismatch \(seed 1, run [0-9]+\)$' "$work/wrong-model.out" &&
  grep -Eq '^  expected: 99, got: 100$' "$work/wrong-model.out" || fail "wrong model: $(cat "$work/wrong-model.out")"
echo "verify-test: the test of an opaque function catches a wrong model in lean/External.lean"

d=$(copy wrong-method-model)
sed -i 's|then ok self.value else ok limit|then ok limit else ok self.value|' "$d/lean/External.lean"
if (cd "$d" && cargo test -q --lib 2>"$work/wrong-method-model.log" >"$work/wrong-method-model.out"); then
  fail "the test of an opaque method passes for a wrong model"
fi
grep -q "__leanfran_opaque_Meter_lesser::check_model" "$work/wrong-method-model.out" &&
  grep -Eq '^crate::effects::Meter::lesser \[opaque\]: mismatch \(seed 1, run [0-9]+\)$' "$work/wrong-method-model.out" ||
  fail "wrong method model: $(cat "$work/wrong-method-model.out")"
echo "verify-test: the test of an opaque method catches a wrong model in lean/External.lean"

d=$(copy opaque-method-clash)
cat >>"$d/src/effects.rs" <<'RS'

pub struct Gauge {
    pub value: u32,
}

impl Gauge {
    pub fn lesser(&self, limit: u32) -> u32 {
        self.value.min(limit)
    }
}
RS
(cd "$d" && expect_code 254 "$clr" leanfran extract >"$work/opaque-method-clash.out" 2>&1) ||
  fail "extract makes an opaque method that shares its module and name with another method"
grep -q "#\[leanfran::opaque\] method crate::effects::Meter::lesser: .*crate::effects::Gauge::lesser has the same" "$work/opaque-method-clash.out" ||
  fail "opaque method clash: $(cat "$work/opaque-method-clash.out")"
echo "verify-test: extract stops at an opaque method whose module and name another method shares"

# Rust and Python in one directory: one lockfile with two sections. Each check skips the proofs of
# the other language, and the proofs that only those import.
venv="$root/test-out/verify-venv"
if ! [[ -x $venv/bin/python3 ]]; then
  nix develop "$root/../..#python" -c uv venv -q "$venv"
fi
nix develop "$root/../..#python" -c uv pip install -q --python "$venv/bin/python3" -e "$root/../Python"
d="$work/mixed"
mkdir -p "$d/lean/Proofs/Helpers" "$d/src/app"
(cd "$root/samples/steps/10-ensures" && git ls-files -z | xargs -0 cp --parents -t "$d")
sed -i "s|path = \"../../../crates/|path = \"$root/crates/|" "$d/Cargo.toml"
printf '\n[workspace]\n' >>"$d/Cargo.toml"
cp "$root/Cargo.lock" "$d/"
sed -i "s|^packagesDir = .*|packagesDir = \"$root/.lake-aeneas/packages\"|" "$d/lean/lakefile.toml"
sed -i 's|^import LeanRustGen|import Proofs.Helpers.Rust\n&|' "$d/lean/Proofs/SaturatingDouble.lean"
printf 'import Mathlib.Tactic.Ring\n\ntheorem rust_helper (a b : Int) : a + b = b + a := by ring\n' >"$d/lean/Proofs/Helpers/Rust.lean"
cat >"$d/leanfran.toml" <<'TOML'
[check]
require = "proved"

[embed.python]
paths = ["src/app"]

[embed.rust]
TOML
printf '[project]\nname = "app"\nversion = "0"\n' >"$d/pyproject.toml"
cat >"$d/src/app/__init__.py" <<'PY'
from leanfran import lean
from leanfran.verify import model

spec = lean(
    "spec",
    r"""
def maxSpec (a b : Int) : Int := if a < b then b else a
""",
)


@model(refines=spec.maxSpec)
def bigger(a: int, b: int) -> int:
    if a < b:
        return b
    return a
PY
cat >"$d/lean/Proofs/Bigger.lean" <<'LEAN'
import LeanPythonModel.app
import Proofs.Helpers.Python

theorem LeanPythonModel.app.bigger.proof.refines : LeanPythonModel.app.bigger.obligation.refines := by
  intro a b
  python_helper LeanPythonModel.app.bigger LeanPythonEmbed.app.spec.maxSpec
LEAN
cat >"$d/lean/Proofs/Helpers/Python.lean" <<'LEAN'
macro "python_helper" f:ident g:ident : tactic =>
  `(tactic| (simp [$f:ident, $g:ident, Id.run]; try split <;> rfl))
LEAN
printf 'import Mathlib.Tactic.Ring\n\ntheorem alone (a b : Int) : a * b = b * a := by ring\n' >"$d/lean/Proofs/Alone.lean"
both() {
  local expected=$1 code=0
  shift
  (cd "$d" && PATH="$root/target/debug:$venv/bin:$PATH" "$LEANFRAN_CLI" "$@") >"$work/mixed.out" 2>"$work/mixed.err" || code=$?
  [[ $code == "$expected" ]] || fail "leanfran $* of Rust and Python exited with $code: $(cat "$work/mixed.out" "$work/mixed.err")"
}
both 0 check
[[ $(cat "$work/mixed.out") == "app:bigger [refines]: proved
crate::saturating_double [ge]: proved" ]] || fail "check of Rust and Python: $(cat "$work/mixed.out")"
if grep -q 'error' "$work/mixed.err"; then
  fail "a check built the proofs of the other language: $(cat "$work/mixed.err")"
fi
[[ $(grep -c '^    "\(python\|rust\)": {$' "$d/leanfran.lock") == 2 ]] || fail "leanfran.lock of Rust and Python"
both 0 status
cp "$d/leanfran.lock" "$work/mixed.lock"
both 0 --lang python check
diff "$work/mixed.lock" "$d/leanfran.lock" || fail "the check of Python changed the lockfile"
(cd "$d" && "$clr" leanfran extract && "$clr" leanfran check) >"$work/mixed.out" 2>"$work/mixed.err" ||
  fail "cargo leanfran of Rust and Python: $(cat "$work/mixed.err")"
diff "$work/mixed.lock" "$d/leanfran.lock" || fail "the check of Rust changed the lockfile"
both 0 status
sed -i 's|step\* <;>|step* <;> done <;>|' "$d/lean/Proofs/SaturatingDouble.lean"
both 1 check
grep -q '^crate::saturating_double \[ge\]: failed$' "$work/mixed.out" && grep -q '^app:bigger \[refines\]: proved$' "$work/mixed.out" ||
  fail "a Rust proof that does not build: $(cat "$work/mixed.out")"
grep -Eq '^lean/Proofs/SaturatingDouble.lean:[0-9]+:[0-9]+: error: ' "$work/mixed.err" ||
  fail "a Rust proof that does not build: $(cat "$work/mixed.err")"
echo "verify-test: leanfran check and status of Rust and Python in one directory with one lockfile"

# Two crates in one root: cargo leanfran of both at the same time keeps the functions of both, a
# build reads the lockfile only, and an edit of a proof concerns its crate.
project="$work/members"
for step in 10-ensures 13-refines; do
  d="$project/$step"
  mkdir -p "$d"
  (cd "$root/samples/steps/$step" && git ls-files -z | xargs -0 cp --parents -t "$d")
  sed -i "s|path = \"../../../crates/|path = \"$root/crates/|" "$d/Cargo.toml"
  sed -i "s|^packagesDir = .*|packagesDir = \"$root/.lake-aeneas/packages\"|" "$d/lean/lakefile.toml"
  rm "$d/leanfran.lock"
done
printf '[workspace]\nresolver = "2"\nmembers = ["10-ensures", "13-refines"]\n' >"$project/Cargo.toml"
cp "$root/Cargo.lock" "$project/"
printf '[embed.rust]\n' >"$project/leanfran.toml"
members() {
  local pids=() pid
  for step in 10-ensures 13-refines; do
    (cd "$project/$step" && "$@") >"$work/members.$step" 2>&1 & pids+=($!)
  done
  for pid in "${pids[@]}"; do
    wait "$pid" || fail "$* in two crates at the same time: $(cat "$work"/members.1*)"
  done
}
for round in 1 2 3; do
  rm -f "$project/leanfran.lock"
  members "$clr" leanfran extract
  members "$clr" leanfran check
  [[ $(grep -c '"status": "proved"' "$project/leanfran.lock") == 2 ]] || fail "round $round: $(cat "$project/leanfran.lock")"
  [[ -f $work/members.lock ]] || cp "$project/leanfran.lock" "$work/members.lock"
  diff "$work/members.lock" "$project/leanfran.lock" || fail "round $round: another lockfile"
done
members "$clr" leanfran check
diff "$work/members.lock" "$project/leanfran.lock" || fail "a second check changed the lockfile"
for round in 1 2 3; do
  touch "$project"/*/src/lib.rs "$project"/*/build.rs
  (cd "$project" && cargo build --workspace 2>"$work/members.log") || fail "cargo build: $(cat "$work/members.log")"
  if grep -q 'leanfran:' "$work/members.log"; then fail "cargo build: $(cat "$work/members.log")"; fi
  cmp "$work/members.lock" "$project/leanfran.lock" || fail "cargo build changed the lockfile"
done
printf '\n-- edited\n' >>"$project/13-refines/lean/Proofs/IsLeap.lean"
expect_status "$project/13-refines" crate::is_leap refines stale
expect_status "$project/10-ensures" crate::saturating_double ge proved
(cd "$project/13-refines" && "$clr" leanfran check >"$work/members.out" 2>&1) || fail "check after an edit: $(cat "$work/members.out")"
expect_status "$project/13-refines" crate::is_leap refines proved
diff <(grep -v '"proofs": "[0-9a-f]' "$work/members.lock") <(grep -v '"proofs": "[0-9a-f]' "$project/leanfran.lock") ||
  fail "an edit of a comment changed more than the hash of the proofs"
echo "verify-test: two crates in one root at the same time, with one lockfile"
