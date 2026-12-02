#!/usr/bin/env bash
# leanfran --lang rust check on copies of this crate: it reproduces the committed code, lock and
# manifest from nothing, a proof that does not build is failed, a function that Aeneas cannot
# translate or whose model does not return what Rust returns is unextracted, the models of tests/ops
# return what Rust returns, a change of a function, of a function or a constant it uses or of a spec
# makes its obligations stale, a wrong spec path is a rustc error, only the tests of functions of
# other types than their specs fail, the test of a refines catches a wrong implementation, and the
# test of an opaque function catches a wrong model.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
src="$root/tests/verify"
cli="$root/../../.lake/build/bin/leanfran"
cargo build -q -p cargo-leanfran --manifest-path "$root/Cargo.toml"
export PATH="$root/target/debug:$PATH"
work="$root/test-out/verify"
rm -rf "$work"
mkdir -p "$work"
export CARGO_TARGET_DIR="$root/test-out/verify-target"
packages="packages-dir = \"$root/.lake-aeneas/packages\""

fail() {
  echo "verify-test: $*" >&2
  exit 1
}

copy() {
  local d="$work/$1" from="${2:-$src}"
  mkdir -p "$d"
  (cd "$from" && git ls-files -z | xargs -0 cp --parents -t "$d")
  sed -i "s|path = \"[./]*/crates/|path = \"$root/crates/|" "$d/Cargo.toml"
  printf '\n[workspace]\n' >>"$d/Cargo.toml"
  cp "$root/Cargo.lock" "$d/"
  sed -i "s|^packages-dir = .*|$packages|" "$d/leanfran.toml"
  echo "$d"
}

# Runs leanfran --lang rust in a directory: run <code> <dir> <arguments>
run() {
  local expected=$1 d=$2 code=0
  shift 2
  (cd "$d" && "$cli" --lang rust "$@") >"$work/out" 2>"$work/err" || code=$?
  [[ $code == "$expected" ]] || fail "$* in $d: expected code $expected, found $code: $(cat "$work/out" "$work/err")"
}

line() {
  grep -Fxq -- "$2" "$work/$1" || fail "$1 has no line: $2: $(cat "$work/$1")"
}

matches() {
  grep -Eq -- "$2" "$work/$1" || fail "$1 does not match: $2: $(cat "$work/$1")"
}

expect_status() {
  local code=0
  (cd "$1" && "$cli" --lang rust status) >"$work/status" || code=$?
  [[ $code == 0 || $code == 1 ]] || fail "status exited with $code in $1"
  grep -Fxq "leanfran_verify_test::$2: $3" "$work/status" || fail "$2 is not $3 in $1: $(cat "$work/status")"
}

generated() {
  diff -r "$src/.leanfran/rust/cache" "$1/.leanfran/rust/cache" || fail "$2 does not reproduce the committed code"
  diff "$src/leanfran.manifest.json" "$1/leanfran.manifest.json" || fail "$2 does not reproduce leanfran.manifest.json"
}

d=$(copy fresh)
(cd "$d" && LEANFRAN_CLI=/nonexistent LAKE=/nonexistent cargo build 2>"$work/err") || fail "cargo build: $(cat "$work/err")"
if grep -q "leanfran:" "$work/err"; then fail "a build of the committed crate reports: $(cat "$work/err")"; fi
run 0 "$d" status
cp "$work/out" "$work/committed"
expect_status "$d" "arith::bigger [refines]" proved
expect_status "$d" "arith::double [refines]" sorry
expect_status "$d" "arith::halve [halved]" missing
expect_status "$d" "arith::succ [pos]" mismatch
expect_status "$d" "effects::guarded [same]" axioms
expect_status "$d" "counter::Counter::reset [refines]" proved
expect_status "$d" "counter::Counter::take [refines]" proved
for f in halved_exactly is_empty kept limit sum_to; do
  expect_status "$d" "replaced::$f [refines]" proved
done
run 1 "$d" status --require proved
rm -rf "$d/.leanfran" "$d/leanfran.lock" "$d/leanfran.manifest.json"
run 0 "$d" check
diff "$work/committed" "$work/out" || fail "the states of check"
diff "$src/leanfran.lock" "$d/leanfran.lock" || fail "check does not reproduce leanfran.lock"
generated "$d" check
run 0 "$d" sync
generated "$d" sync
diff "$src/leanfran.lock" "$d/leanfran.lock" || fail "sync changed leanfran.lock"
run 0 "$d" status
echo "verify-test: check reproduces the committed code, lock and manifest from nothing"

run 1 "$d" check --require proved
line err 'leanfran: obligations did not pass check'
cat >"$d/lean/Proofs/Halve.lean" <<'LEAN'
import LeanRustGen.Obligation.leanfran_verify_test.arith

theorem leanfran_verify_test.arith.halve.proof.halved :
    leanfran_verify_test.arith.halve.obligation.halved := by
  exact 0
LEAN
expect_status "$d" "arith::bigger [refines]" stale
run 1 "$d" check
matches err '^lean/Proofs/Halve.lean:5:8: error: '
if grep -q '^error: lean' "$work/err"; then fail "a message of lake: $(cat "$work/err")"; fi
expect_status "$d" "arith::halve [halved]" failed
expect_status "$d" "arith::bigger [refines]" proved
rm "$d/lean/Proofs/Halve.lean"
cp "$d/lean/Proofs/External.lean" "$work/External.lean"
printf '\ndef broken : Nat := "a"\n' >>"$d/lean/Proofs/External.lean"
run 1 "$d" status
line out 'leanfran_verify_test::effects::clamp [opaque]: stale'
run 254 "$d" sync
matches err '^lean/Proofs/External.lean:[0-9]+:20: error: '
cp "$work/External.lean" "$d/lean/Proofs/External.lean"
echo "verify-test: errors of the proofs and of lean/Proofs/External.lean"

mv "$d/lean/Proofs/External.lean" "$work/External.lean"
run 1 "$d" check
matches err '^leanfran: lean/Proofs/External.lean does not exist, .*: copy \.leanfran/rust/translate/leanfran_verify_test/LeanRustGen/Model/leanfran_verify_test/FunsExternal_Template\.lean '
matches err '^leanfran: leanfran_verify_test::effects::clamp \[opaque\]: lean/Proofs/External.lean has no computable model '
expect_status "$d" "effects::guarded [same]" failed
expect_status "$d" "counter::Counter::reset [refines]" proved
cp "$work/External.lean" "$d/lean/Proofs/External.lean"
echo "verify-test: the model has axioms without lean/Proofs/External.lean"

cat >>"$d/src/arith.rs" <<'RS'

#[leanfran::model(ensures(small = specs::small))]
pub fn pointer(x: u32) -> u32 {
    through(x)
}

fn through(x: u32) -> u32 {
    let p = &raw const x;
    unsafe { *p }
}
RS
run 1 "$d" check
matches err '^src/arith.rs:[0-9]+:8: error: unextracted leanfran_verify_test::arith::pointer: Aeneas cannot translate leanfran_verify_test::arith::through: Unsupported operation: '
line out 'leanfran_verify_test::arith::pointer [small]: unextracted'
expect_status "$d" "arith::pointer [small]" unextracted
expect_status "$d" "arith::bigger [refines]" proved
sed -i 's|specs::small))\]$|specs::smaller))]|' "$d/src/arith.rs"
run 1 "$d" check
matches err 'error: unextracted leanfran_verify_test::arith::pointer: '
sed -i '/^#\[leanfran::model(ensures(small = specs::smaller/,$d' "$d/src/arith.rs"
echo "verify-test: a function that Aeneas cannot translate is unextracted, and the others are checked"

d=$(copy refused)
cp "$src"/fixtures/*.rs "$d/src"
printf '\npub mod hidden;\npub mod refused;\n\npub fn limit() -> u8 {\n    3\n}\n' >>"$d/src/lib.rs"
run 1 "$d" check
for m in hidden refused; do
  while read -r name reason; do
    grep -Fq -- "error: unextracted leanfran_verify_test::$m::$name: $reason" "$work/err" ||
      fail "$m::$name is not refused: $reason: $(cat "$work/err")"
  done < <(awk '/^\/\/\/ /{r=substr($0,5)} /^pub fn /{if (r) {split($3,n,/[<(]/); print n[1], r}; r=""}' "$d/src/$m.rs")
done
matches err 'unextracted leanfran_verify_test::refused::<Both as Get>::get: the crate has several methods of the type, the trait and the name of the function'
matches err 'unextracted leanfran_verify_test::hidden::typed::get: the model takes hidden.typed.Result for a name of Aeneas or of another module: rename it'
if grep -Eq 'unextracted leanfran_verify_test::hidden::(lift|next|added|outer|copied|looped)' "$work/err"; then fail "a function of hidden is refused: $(cat "$work/err")"; fi
expect_status "$d" "arith::bigger [refines]" proved
echo "verify-test: a function whose model would not return what Rust returns is unextracted"

d=$(copy ops "$root/tests/ops")
run 0 "$d" sync
(cd "$d" && RUST_MIN_STACK=1000000000 cargo test -q >"$work/out" 2>"$work/err") ||
  fail "the models of the operations: $(cat "$work/out" "$work/err")"
echo "verify-test: the models of the operations return what Rust returns on the boundaries of their arguments"

d=$(copy stale)
sed -i 's|HALF: u32 = 2|HALF: u32 = 4|' "$d/src/arith.rs"
expect_status "$d" "arith::halve [halved]" stale
expect_status "$d" "arith::bigger [refines]" proved
sed -i 's|        a$|        a.max(b)|' "$d/src/arith.rs"
expect_status "$d" "arith::bigger [refines]" stale
expect_status "$d" "arith::double [refines]" sorry
(cd "$d" && cargo build -q 2>"$work/err") || fail "a build with stale obligations: $(cat "$work/err")"
sed -i "s|#\[leanfran::model(instances = \[u32, i64\], ensures|#[leanfran::model(instances = [u32], ensures|" "$d/src/generic.rs"
expect_status "$d" "generic::max_of [ge]" stale
sed -i 's|decide (x.val < 1000)|decide (x.val < 999)|' "$d/src/spec.rs"
expect_status "$d" "arith::succ [pos]" stale
if (cd "$d" && cargo build -q 2>"$work/err"); then fail "a build with an edited block"; fi
matches err "leanfran: the Lean block leanfran_verify_test::spec::specs is out of date; run 'leanfran --lang rust sync'$"
echo "verify-test: changes of a function, a constant, a called function, the instances and a spec make the obligations stale"

d=$(copy require)
printf '\n[check]\nrequire = "proved"\n' >>"$d/leanfran.toml"
(cd "$d" && cargo build -q 2>"$work/err") || fail "require = \"proved\" stops the build: $(cat "$work/err")"
run 1 "$d" status
line out 'leanfran_verify_test::arith::double [refines]: sorry'
echo "verify-test: require = \"proved\" is for check and status"

d=$(copy wrong-path)
sed -i 's|refines = specs::double|refines = specs::doubled|' "$d/src/arith.rs"
if (cd "$d" && cargo build 2>"$work/err"); then fail "a spec path that does not exist compiles"; fi
grep -q '^error\[E0425\]: cannot find value `__leanfran_name_doubled` in module `specs`$' "$work/err" || fail "a spec path that does not exist: $(cat "$work/err")"
grep -q 'refines = specs::doubled' "$work/err" || fail "the place of a spec path that does not exist: $(cat "$work/err")"
echo "verify-test: rustc rejects a spec path that does not exist"

# A crate with functions of other types than their specs: it builds, and only their tests fail.
# differs <failures> <lines of the output of cargo test>
differs() {
  local failures=$1 l
  shift
  (cd "$d" && cargo build -q 2>"$work/err") || fail "a spec of other types stops the build: $(cat "$work/err")"
  if (cd "$d" && cargo test -q --lib >"$work/out" 2>"$work/err"); then fail "the test of a spec of other types passes"; fi
  for l in "$@"; do line out "$l"; done
  matches out "; $failures failed; "
}
d=$(copy wrong-type)
sed -i 's|ensures(halved = specs::halved)|ensures(halved = specs::all_zero)|' "$d/src/arith.rs"
differs 1 'leanfran_verify_test::arith::halve [halved]: the spec failed (seed 1, run 0)' '  input: x=0' \
  '  error: argument 1 has type u32, the spec expects Vec<u32>'
d=$(copy wrong-instance)
sed -i "s|#\[leanfran::model(instances = \[u32, i64\], ensures|#[leanfran::model(instances = [u32, u8], ensures|" "$d/src/generic.rs"
differs 1 'leanfran_verify_test::generic::max_of [ge]: the spec failed (seed 1, run 0)' '  input: a=0, b=0' \
  '  error: argument 1 has type u8, the spec expects u32 or i64'
d=$(copy wrong-types)
sed -i 's|^    def double |    def text (s : String) : Bool := s.isEmpty\n\n    def words (x : Std.U32) : String := toString x.val\n\n    def number (x : Std.U32) : Nat := x.val\n\n    def total (x _y : Std.U32) : Std.U32 := x\n\n    def holds (x : Std.U32) (r : String) : Bool := toString x.val == r\n\n    def truth (x _r : Std.U32) : Std.U32 := x\n\n&|' "$d/src/spec.rs"
cat >>"$d/src/arith.rs" <<'RS'

#[leanfran::model(refines = specs::text)]
pub fn text(x: u32) -> bool {
    x == 0
}

#[leanfran::model(refines = specs::words)]
pub fn words(x: u32) -> u32 {
    x
}

#[leanfran::model(refines = specs::number)]
pub fn number(x: u32) -> u32 {
    x
}

#[leanfran::model(refines = specs::total)]
pub fn total(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(holds = specs::holds))]
pub fn held(x: u32) -> u32 {
    x
}

#[leanfran::model(requires = specs::text, refines = specs::unchanged)]
pub fn asked(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(truth = specs::truth))]
pub fn truth(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(halved = specs::halved, Bad = specs::halved))]
pub fn labelled(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(ge = crate::spec::generic_specs::max_ge))]
pub fn generic<T: Copy>(a: T, _b: T) -> T {
    a
}
RS
run 0 "$d" sync
test_of() { echo "leanfran_verify_test::arith::$1: $2 (seed 1, run 0)"; }
differs 9 \
  "$(test_of 'text [refines]' 'the spec failed')" '  error: argument 1 has type u32, the spec expects String' \
  "$(test_of 'words [refines]' mismatch)" '  expected: "0", got: 0' \
  "$(test_of 'number [refines]' mismatch)" '  expected: 0 (Nat), got: 0 (u32)' \
  "$(test_of 'total [refines]' 'the spec failed')" '  error: the spec takes 2 arguments, not 1' \
  "$(test_of 'held [holds]' 'the spec failed')" '  error: argument 2 has type u32, the spec expects String' \
  "$(test_of 'asked [requires]' 'the spec failed')" \
  "$(test_of 'truth [truth]' 'the spec failed')" '  error: the predicate returns u32, not bool' \
  'leanfran_verify_test::arith::labelled: `Bad` cannot be a label of ensures (a label matches [a-z][a-z0-9_]* and is not refines or returns_nat)' \
  'leanfran_verify_test::arith::generic: the function is generic: give the types of its tests with `instances = [..]`'
run 1 "$d" check
for f in text words number total asked; do
  expect_status "$d" "arith::$f [refines]" unextracted
done
expect_status "$d" "arith::held [holds]" unextracted
expect_status "$d" "arith::truth [truth]" unextracted
expect_status "$d" "arith::labelled [halved]" unextracted
expect_status "$d" "arith::generic [ge]" unextracted
expect_status "$d" "arith::bigger [refines]" proved
expect_status "$d" "counter::Counter::reset [refines]" proved
echo "verify-test: only the tests of functions of other types than their specs, or with wrong marks, fail"

# The coercions of Lean prove functions whose types are not those of the spec: no spec is replaced.
d=$(copy coerced)
sed -i 's|^    def double |    @[noinline] def is_zero (x : Nat) : Bool := x == 0\n\n    @[noinline] def is_some (x : Option (Option Std.U32)) : Bool := x.isSome\n\n    @[noinline] def is_tiny (x : Nat) : Bool := x == 1\n\n    @[noinline] def is_any (x : Option (Option Std.U32)) : Bool := x.isSome\n\n&|' "$d/src/spec.rs"
cat >>"$d/src/arith.rs" <<'RS'

#[leanfran::model(refines = specs::is_zero)]
pub fn is_zero(x: u32) -> bool {
    x == 0
}

#[leanfran::model(refines = specs::is_some)]
pub fn is_some(x: Option<u32>) -> bool {
    match x {
        Some(_) => true,
        None => false,
    }
}

pub type Small = u32;

#[leanfran::model(refines = specs::is_tiny)]
pub fn is_tiny(x: Small) -> bool {
    x == 1
}

pub type Maybe = Option<u32>;

#[leanfran::model(refines = specs::is_any)]
pub fn is_any(x: Maybe) -> bool {
    match x {
        Some(_) => true,
        None => false,
    }
}
RS
cat >>"$d/lean/Proofs/Arith.lean" <<'LEAN'

theorem leanfran_verify_test.arith.is_zero.proof.refines :
    leanfran_verify_test.arith.is_zero.obligation.refines := by
  intro x
  unfold leanfran_verify_test.arith.is_zero specs.is_zero
  rw [ok.injEq, Bool.eq_iff_iff]
  simp [UScalar.eq_equiv]

theorem leanfran_verify_test.arith.is_some.proof.refines :
    leanfran_verify_test.arith.is_some.obligation.refines := by
  intro x
  cases x <;> rfl

theorem leanfran_verify_test.arith.is_tiny.proof.refines :
    leanfran_verify_test.arith.is_tiny.obligation.refines := by
  intro x
  unfold leanfran_verify_test.arith.is_tiny specs.is_tiny
  rw [ok.injEq, Bool.eq_iff_iff]
  simp [UScalar.eq_equiv]

theorem leanfran_verify_test.arith.is_any.proof.refines :
    leanfran_verify_test.arith.is_any.obligation.refines := by
  intro x
  cases x <;> rfl
LEAN
run 0 "$d" check
expect_status "$d" "arith::is_zero [refines]" proved
expect_status "$d" "arith::is_some [refines]" proved
expect_status "$d" "arith::is_tiny [refines]" proved
expect_status "$d" "arith::is_any [refines]" proved
expect_status "$d" "arith::bigger [refines]" proved
if grep -rqE 'LeanRustCsimp_specs_is__(zero|some|tiny|any)' "$d/.leanfran/rust/cache"; then fail "a function of other types than its spec replaces the spec"; fi
if sed -n '/"csimp"/,/\]/p' "$d/leanfran.lock" | grep -qE 'specs\.is_(zero|some|tiny|any)"'; then fail "the lock replaces a spec by a function of other types"; fi
grep -rq 'LeanRustCsimp_specs_bigger' "$d/.leanfran/rust/cache" || fail "no function replaces its spec"
differs 4 \
  "$(test_of 'is_zero [refines]' 'the spec failed')" "$(test_of 'is_tiny [refines]' 'the spec failed')" \
  '  error: argument 1 has type u32, the spec expects Nat' \
  "$(test_of 'is_some [refines]' 'the spec failed')" "$(test_of 'is_any [refines]' 'the spec failed')" \
  '  error: argument 1 has type Option<u32>, the spec expects Option<Option<u32>>'
echo "verify-test: a function whose types are not those of its spec does not replace the spec"

# The tests of a wrong function or model: wrong <name> <test> <function> <label>
wrong() {
  if (cd "$d" && cargo test -q --lib >"$work/out" 2>"$work/err"); then fail "the test of $1 passes"; fi
  grep -q "$2" "$work/out" || fail "$1: $(cat "$work/out")"
  matches out "^leanfran_verify_test::$3 \\[$4\\]: mismatch \\(seed 1, run [0-9]+\\)\$"
}
d=$(copy wrong-impl)
sed -i 's|        b$|        a|' "$d/src/arith.rs"
wrong "a wrong implementation" arith::__leanfran_bigger::check arith::bigger refines
matches out '^  input: a=[0-9]+, b=[0-9]+$'
matches out '^  expected: [0-9]+, got: [0-9]+$'
d=$(copy wrong-recursive)
sed -i 's|^        0$|        1|' "$d/src/replaced.rs"
wrong "a function that is off its recursive spec by one" replaced::__leanfran_sum_to::check replaced::sum_to refines
d=$(copy wrong-late)
sed -i 's|^    sum(n)$|    sum(n) + u64::from(n > 100)|' "$d/src/replaced.rs"
wrong "a function that is wrong above 100" replaced::__leanfran_sum_to::check replaced::sum_to refines
echo "verify-test: the test of a refines catches a wrong implementation"

d=$(copy wrong-model)
sed -i 's|else ok 100#u32|else ok 99#u32|; s|then ok self.value else ok limit|then ok limit else ok self.value|' "$d/lean/Proofs/External.lean"
run 0 "$d" sync
wrong "an opaque function with a wrong model" __leanfran_opaque_clamp::check_model effects::clamp opaque
matches out '^  expected: 99, got: 100$'
wrong "an opaque method with a wrong model" __leanfran_opaque_Meter_lesser::check_model effects::Meter::lesser opaque
echo "verify-test: the tests of opaque functions and methods catch wrong models in lean/Proofs/External.lean"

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
run 254 "$d" sync
matches err '^src/effects.rs:[0-9]+:[0-9]+: error: #\[leanfran::opaque\] method leanfran_verify_test::effects::Meter::lesser: .*leanfran_verify_test::effects::Gauge::lesser has the same'
echo "verify-test: an opaque method whose module and name another method shares"

# Rust and Python in one directory: one lockfile with two sections. Each check skips the proofs of
# the other language, and the proofs that only those import.
venv="$root/test-out/verify-venv"
if ! [[ -x $venv/bin/python3 ]]; then
  nix develop "$root/../..#python" -c uv venv -q "$venv"
fi
nix develop "$root/../..#python" -c uv pip install -q --python "$venv/bin/python3" -e "$root/../Python"
d=$(copy mixed "$root/samples/steps/10-ensures")
mkdir -p "$d/lean/Proofs/Helpers" "$d/src/app"
sed -i 's|^import LeanRustGen|import Proofs.Helpers.Rust\n&|' "$d/lean/Proofs/SaturatingDouble.lean"
printf 'import Mathlib.Tactic.Ring\n\ntheorem rust_helper (a b : Int) : a + b = b + a := by ring\n' >"$d/lean/Proofs/Helpers/Rust.lean"
cat >"$d/leanfran.toml" <<TOML
[check]
require = "proved"

[lake]
$packages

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
  (cd "$d" && PATH="$venv/bin:$PATH" "$cli" "$@") >"$work/out" 2>"$work/err" || code=$?
  [[ $code == "$expected" ]] || fail "leanfran $* of Rust and Python exited with $code: $(cat "$work/out" "$work/err")"
}
both 0 check
[[ $(cat "$work/out") == "app:bigger [refines]: proved
step_10_ensures::saturating_double [ge]: proved" ]] || fail "check of Rust and Python: $(cat "$work/out")"
if grep -q 'error' "$work/err"; then fail "a check built the proofs of the other language: $(cat "$work/err")"; fi
[[ $(grep -c '^    "\(python\|rust\)": {$' "$d/leanfran.lock") == 2 ]] || fail "leanfran.lock of Rust and Python"
both 0 status
cp "$d/leanfran.lock" "$work/mixed.lock"
cp "$d/leanfran.manifest.json" "$work/mixed.manifest"
for lang in python rust python; do
  both 0 --lang "$lang" check
  diff "$work/mixed.lock" "$d/leanfran.lock" || fail "the check of $lang changed the lockfile"
  diff "$work/mixed.manifest" "$d/leanfran.manifest.json" || fail "the check of $lang changed the manifest"
done
both 0 status
sed -i 's|step\* <;>|step* <;> done <;>|' "$d/lean/Proofs/SaturatingDouble.lean"
both 1 check
line out 'step_10_ensures::saturating_double [ge]: failed'
line out 'app:bigger [refines]: proved'
matches err '^lean/Proofs/SaturatingDouble.lean:[0-9]+:[0-9]+: error: '
echo "verify-test: leanfran check and status of Rust and Python in one directory with one lockfile"

# Two crates in one root, with one workspace and one lockfile.
d="$work/members"
mkdir -p "$d/lean/Proofs"
for step in 10-ensures 13-refines; do
  (cd "$root/samples/steps/$step" && git ls-files -z Cargo.toml build.rs src | xargs -0 cp --parents -t "$work")
  mkdir -p "$d/$step"
  mv "$work/Cargo.toml" "$work/build.rs" "$work/src" "$d/$step/"
  sed -i "s|path = \"[./]*/crates/|path = \"$root/crates/|" "$d/$step/Cargo.toml"
  cp "$root/samples/steps/$step/lean/Proofs/"*.lean "$d/lean/Proofs/"
done
printf '[workspace]\nresolver = "2"\nmembers = ["10-ensures", "13-refines"]\n' >"$d/Cargo.toml"
cp "$root/Cargo.lock" "$d/"
printf '[embed.rust]\npaths = ["10-ensures", "13-refines"]\n\n[lake]\n%s\n' "$packages" >"$d/leanfran.toml"
run 0 "$d" check --require proved
[[ $(cat "$work/out") == "step_10_ensures::saturating_double [ge]: proved
step_13_refines::is_leap [refines]: proved" ]] || fail "check of two crates: $(cat "$work/out")"
cp "$d/leanfran.lock" "$work/members.lock"
run 0 "$d/13-refines" check
diff "$work/members.lock" "$d/leanfran.lock" || fail "a second check changed the lockfile"
(cd "$d" && cargo build -q --workspace 2>"$work/err") || fail "cargo build: $(cat "$work/err")"
for step in 10-ensures 13-refines; do
  diff -r "$root/samples/steps/$step/.leanfran/rust/cache" "$d/$step/.leanfran/rust/cache" || fail "the code of $step"
done
printf '\n-- edited\n' >>"$d/lean/Proofs/IsLeap.lean"
run 1 "$d" status
[[ $(cat "$work/out") == "step_13_refines::spec::calendar: stale
step_10_ensures::saturating_double [ge]: stale
step_13_refines::is_leap [refines]: stale" ]] || fail "status after an edit of a proof: $(cat "$work/out")"
run 0 "$d" sync
if grep -rq LeanRustCsimp "$d/13-refines/.leanfran/rust/cache"; then fail "sync after an edit of a proof keeps a replaced spec"; fi
run 0 "$d" check --require proved
diff -r "$root/samples/steps/13-refines/.leanfran/rust/cache" "$d/13-refines/.leanfran/rust/cache" || fail "check after an edit of a proof"
echo "verify-test: two crates in one root, with one workspace and one lockfile"
# A block of another crate that calls the spec keeps the Lean definition: the function is not in its crate.
module=$(grep -o 'LeanRustGen\.Embed\.step_13_refines\.h[0-9a-f]*\.calendar' "$d/leanfran.lock" | head -n 1)
[[ -n $module ]] || fail "the module of calendar"
sed -i 's|    def leap|    @[noinline] def leap|' "$d/13-refines/src/"*.rs
printf 'pub mod leaps;\n' >>"$d/10-ensures/src/lib.rs"
cat >"$d/10-ensures/src/leaps.rs" <<RS
leanfran::lean! {
    #[lean(imports = ["$module"])]
    pub mod years;
    r#"
    def leap (y : Aeneas.Std.U32) : Bool := calendar.leap y
    "#
}
RS
run 0 "$d" check --require proved
code=$(grep -l 'mod __leanfran_spec' "$d/10-ensures/.leanfran/rust/cache/"*.rs | xargs grep -l 'pub fn leap')
grep -q 'l_calendar_leap(' $code || fail "the block of the other crate does not call the spec"
if grep -q LeanRustCsimp $code; then fail "the block of the other crate calls the function of this one"; fi
(cd "$d" && cargo build -q --workspace 2>"$work/err") || fail "cargo build: $(cat "$work/err")"
echo "verify-test: the function of a crate replaces the spec in the blocks of the crate"
