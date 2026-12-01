#!/usr/bin/env bash
# The generated code calls the functions that prove their refines, in a new project: test-csimp.sh <leanfran> <typescript|rust>
set -euo pipefail

usage='usage: maint/test-csimp.sh <path to leanfran> <typescript|rust>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs

fail() {
    printf 'test-csimp.sh: %s: %s\n' "$lang" "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    "$leanfran" --lang "$lang" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

# The definitions of the blocks. Rust has the same definitions on the types of Aeneas.
sums='def sumTo : Nat → Nat
  | 0 => 0
  | n + 1 => sumTo n + (n + 1)

theorem two_mul_sumTo (n : Nat) : 2 * sumTo n = n * (n + 1) := by
  induction n with
  | zero => rfl
  | succ n ih =>
    simp only [sumTo, Nat.mul_add, ih, Nat.add_mul, Nat.mul_one, Nat.one_mul]
    omega

def twice (n : Nat) : Nat := sumTo n + sumTo n

def calls (n : Nat) : Nat := twice n + 1

@[noinline] def firstOr (xs : List Int) (d : Int) : Int := xs.headD d

def firstTwice (xs : List Int) (d : Int) : Int := firstOr xs d + firstOr xs d

structure Point where
  x : Int
  y : Int

def norm (p : Point) : Int := p.x + p.y

def normTwice (p : Point) : Int := norm p + norm p

def succ (x : Int) : Int := x + 1

def succTwice (x : Int) : Int := succ (succ x)'
uses='def thrice (n : Nat) : Nat := sumTo n * 3'
other='def label (name : String) : String := "<" ++ name ++ ">"

def labels (name : String) : String := label name ++ label name'
sum_labels='refines returns_nat'
synced_rows=''
calls_code=1
calls_state=unextracted
base='sumTo 55 110 165
firstOr 7 6
norm 3 6
succ 42 42
range 1152921504606846978 9007199254740992 1
label <a> <a><a>'
moved='sumTo 1055 2110 3165
firstOr 1007 2006
norm 1003 2006
succ 1042 2042
range 1152921504606846978 9007199254740992 1
label <a> <a><a>'

# Per language:
#   functions <base|offset|late>: the functions, a constant off their specs, or off their specs above 100
#   proofs: the proofs of the functions
#   program: prints a line for each call of a generated function
#   models: prints the functions that the random tests find different from their specs
#   rows <block>: the name of a block in the rows of status
case $lang in
    typescript)
        printf '{"name": "app", "type": "module", "dependencies": {"leanfran": "*"}}\n' >package.json
        mkdir -p src node_modules
        ln -s "$root/langs/TypeScript" node_modules/leanfran
        block() {
            printf 'import { lean, type LeanBlock } from "leanfran"\n%s\nexport const %s: LeanBlock = lean(\n  "%s",\n  String.raw`\n%s\n`%s,\n)\n' \
                "$3" "$2" "$1" "$4" "${5:-}"
        }
        functions() {
            local d='' sum='' extra=''
            [[ $1 != offset ]] || d=' + 1000' sum=1000
            [[ $1 != late ]] || extra='  if (n > 100n) return total + 1n
'
            block spec specBlock 'import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as spec from "./_lean/sums.ts"
' "$sums" >src/sums.ts
            cat >>src/sums.ts <<TS

export function sumTo(n: Nat): Nat {
  let total = ${sum:-0}n
  for (let i = 0n; i <= n; i++) total += i
${extra}  return total
}

export function firstOr(xs: readonly number[], d: number): number {
  return (xs[0] ?? d)$d
}

export function norm(p: spec.Point): bigint {
  return p.x + p.y${d:+ + 1000n}
}

export function succ(x: number): number {
  return x + 1$d
}

model(sumTo, { refines: spec.sumTo })
model(firstOr, { refines: spec.firstOr })
model(norm, { refines: spec.norm })
model(succ, { refines: spec.succ })
TS
            block use useBlock '' "$uses" ', { uses: ["./sums.ts:spec"] }' >src/use.ts
            block other otherBlock 'import { model } from "leanfran/verify"
import * as other from "./_lean/other.ts"
' "$other" >src/other.ts
            cat >>src/other.ts <<'TS'

export function label(name: string): string {
  return `<${name}>`
}

model(label, { refines: other.label })
TS
        }
        calling() {
            cat >>src/sums.ts <<'TS'

export function calls(n: Nat): Nat {
  return spec.twice(n) + 1n
}

model(calls, { refines: spec.calls })
TS
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanTsModel.sums
import LeanTsModel.other

namespace LeanTsModel.sums

theorem two_mul_loop (n : Nat) :
    2 * (Ts.range 0 ((n : Int) + 1)).foldl (· + ·) 0 = (n : Int) * (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [show ((n + 1 : Nat) : Int) = (n : Int) + 1 by omega]
    rw [Ts.range_succ 0 ((n : Int) + 1) (by omega), List.foldl_append]
    simp only [List.foldl_cons, List.foldl_nil, Int.mul_add, ih, Int.add_mul]
    omega

theorem sumTo.proof.refines : sumTo.obligation.refines := by
  intro n
  simp only [sumTo]
  simp
  have h : (2 * LeanTsEmbed.sums.spec.sumTo n : Int) = (n : Int) * (n + 1) := by
    exact_mod_cast LeanTsEmbed.sums.spec.two_mul_sumTo n
  have := two_mul_loop n
  omega

theorem sumTo.proof.returns_nat : sumTo.obligation.returns_nat := by
  intro n
  rw [sumTo.proof.refines n]
  omega

theorem firstOr.proof.refines : firstOr.obligation.refines := by
  intro xs d
  cases xs <;> simp [firstOr, Ts.index, LeanTsEmbed.sums.spec.firstOr]

theorem norm.proof.refines : norm.obligation.refines := fun _ => rfl

theorem succ.proof.refines : succ.obligation.refines := fun _ => rfl

end LeanTsModel.sums

theorem LeanTsModel.other.label.proof.refines : LeanTsModel.other.label.obligation.refines := by
  intro name
  simp [LeanTsModel.other.label, LeanTsEmbed.other.other.label]
LEAN
        }
        program() {
            cat >program.ts <<'TS'
import * as spec from "./src/_lean/sums.ts"
import { thrice } from "./src/_lean/use.ts"
import { label, labels } from "./src/_lean/other.ts"

console.log("sumTo", spec.sumTo(10n), spec.twice(10n), thrice(10n))
console.log("firstOr", spec.firstOr([7n, 8n], 3n), spec.firstTwice([], 3n))
console.log("norm", spec.norm({ x: 1n, y: 2n }), spec.normTwice({ x: 1n, y: 2n }))
console.log("succ", spec.succ(41n), spec.succTwice(40n))
console.log("range", spec.succ(2n ** 60n + 1n), spec.succ(2n ** 53n - 1n), spec.firstOr([1n], 2n ** 60n + 1n))
console.log("label", label("a"), labels("a"))
TS
            node program.ts | sed 's/\([0-9]\)n/\1/g'
        }
        models() {
            cat >models.ts <<'TS'
import { checkModel } from "leanfran/verify"
import * as sums from "./src/sums.ts"
import { label } from "./src/other.ts"

for (const fn of [sums.sumTo, sums.firstOr, sums.norm, sums.succ, label])
  await checkModel(fn, { range: { min: 0n, max: 300n } }).catch((e: unknown) => {
    console.log(String(e).split("\n")[0]?.replace(/^PropertyFailure: |\(seed.*/gu, ""))
  })
TS
            node models.ts
        }
        rows() { printf 'src/%s.ts:%s' "${1/spec/sums}" "$1"; }
        function_rows() { printf 'src/%s.ts:%s' "$1" "$2"; }
        ;;
    rust)
        rust=$root/langs/Rust
        cargo build -q -p cargo-leanfran --manifest-path "$rust/Cargo.toml"
        export PATH="$rust/target/debug:$PATH" CARGO_TARGET_DIR="$rust/test-out/csimp-target"
        printf '[package]\nname = "app"\nversion = "0.1.0"\nedition = "2021"\n\n[dependencies]\nleanfran = { path = "%s" }\n\n[build-dependencies]\nleanfran-build = { path = "%s" }\n\n[workspace]\n' \
            "$rust/crates/leanfran" "$rust/crates/leanfran-build" >Cargo.toml
        printf '[embed.rust]\n\n[lake]\npackages-dir = "%s"\n' "$rust/.lake-aeneas/packages" >leanfran.toml
        printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >build.rs
        cp "$rust/Cargo.lock" .
        mkdir -p src
        sums='open Aeneas Aeneas.Std app

def sumTo (n : Std.U32) : Std.U64 :=
  if n.val = 0 then 0#u64 else ⟨(sumTo ⟨BitVec.ofNat 32 (n.val - 1)⟩).bv + BitVec.ofNat 64 n.val⟩
  termination_by n.val
  decreasing_by
    show (BitVec.ofNat 32 (n.val - 1)).toNat < n.val
    rw [BitVec.toNat_ofNat]
    have := Nat.mod_le (n.val - 1) (2 ^ 32)
    omega

def twice (n : Std.U32) : Std.U64 := ⟨(sumTo n).bv + (sumTo n).bv⟩

def calls (n : Std.U32) : Std.U64 := ⟨(twice n).bv + BitVec.ofNat _ 1⟩

@[noinline] def firstOr (xs : Slice Std.I64) (d : Std.I64) : Std.I64 := xs.val.headD d

def firstTwice (xs : Slice Std.I64) (d : Std.I64) : Std.I64 := ⟨(firstOr xs d).bv + (firstOr xs d).bv⟩

@[noinline] def norm (p : sums.Point) : Std.I64 := ⟨p.x.bv + p.y.bv⟩

def normTwice (p : sums.Point) : Std.I64 := ⟨(norm p).bv + (norm p).bv⟩

@[noinline] def succ (x : Std.I64) : Std.I64 := ⟨x.bv + BitVec.ofNat _ 1⟩

def succTwice (x : Std.I64) : Std.I64 := succ (succ x)'
        uses='open Aeneas Aeneas.Std

def thrice (n : Std.U32) : Std.U64 := ⟨(sumTo n).bv * BitVec.ofNat _ 3⟩'
        other='open Aeneas Aeneas.Std

@[noinline] def label (x : Std.U32) : Std.U32 := ⟨x.bv + BitVec.ofNat _ 7⟩

def labels (x : Std.U32) : Std.U32 := label (label x)'
        sum_labels=refines
        # The model of a function that calls generated code has an axiom for the generated function.
        calls_code=0
        calls_state=missing
        # The theorems of a block that imports the models are checked with the models.
        synced_rows='app::sums::spec [theorems]: stale
app::uses::thrices [theorems]: stale
'
        base='sumTo 55 110 165
firstOr 7 6
norm 3 6
succ 42 42
label 8 15'
        moved='sumTo 1055 2110 3165
firstOr 1007 2006
norm 1003 2006
succ 1042 2042
label 8 15'
        block() {
            printf 'leanfran::lean! {\n    #[lean(%s)]\n    pub mod %s;\n    r#"\n%s\n"#\n}\n' "$2" "$1" "$3"
        }
        functions() {
            local d='' first='' extra=''
            [[ $1 != offset ]] || d='.wrapping_add(1000)' first=1000
            [[ $1 != late ]] || extra='    if n > 100 {
        return sum(n).wrapping_add(1);
    }
'
            printf '#![allow(non_snake_case)]\npub mod other;\npub mod sums;\npub mod uses;\n' >src/lib.rs
            block spec 'imports = ["Aeneas", "LeanRustGen.Model.app.Types"]' "$sums" >src/sums.rs
            cat >>src/sums.rs <<RS

#[derive(Clone, Debug, PartialEq, leanfran::Model)]
pub struct Point {
    pub x: i64,
    pub y: i64,
}

#[leanfran::model(refines = spec::sum_to, strategy = crate::sums::small)]
pub fn sumTo(n: u32) -> u64 {
${extra}    sum(n)
}

fn sum(n: u32) -> u64 {
    if n == 0 {
        ${first:-0}
    } else {
        sum(n - 1).wrapping_add(n as u64)
    }
}

#[cfg(test)]
fn small() -> std::ops::Range<u32> {
    0..300
}

#[leanfran::model(refines = spec::first_or)]
pub fn firstOr(xs: &[i64], d: i64) -> i64 {
    if xs.len() == 0 {
        d$d
    } else {
        xs[0]$d
    }
}

#[leanfran::model(refines = spec::norm, strategy = crate::sums::points)]
pub fn norm(p: &Point) -> i64 {
    p.x.wrapping_add(p.y)$d
}

#[cfg(test)]
fn points() -> impl leanfran::check::proptest::strategy::Strategy<Value = Point> {
    use leanfran::check::proptest::prelude::*;
    (any::<i64>(), any::<i64>()).prop_map(|(x, y)| Point { x, y })
}

#[leanfran::model(refines = spec::succ)]
pub fn succ(x: i64) -> i64 {
    x.wrapping_add(1)$d
}
RS
            block thrices 'imports = ["Aeneas"], uses = [crate::sums::spec]' "$uses" >src/uses.rs
            block tags 'imports = ["Aeneas"]' "$other" >src/other.rs
            cat >>src/other.rs <<'RS'

#[leanfran::model(refines = tags::label)]
pub fn label(x: u32) -> u32 {
    x.wrapping_add(7)
}
RS
        }
        calling() {
            cat >>src/sums.rs <<'RS'

#[leanfran::model(refines = spec::calls, check = false)]
pub fn calls(n: u32) -> u64 {
    spec::twice(n).wrapping_add(1)
}
RS
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanRustGen.Obligation.app.other
import LeanRustGen.Obligation.app.sums
import LeanRustGen.Lib.AeneasModel
open Aeneas Aeneas.Std Result

namespace app.sums

theorem sum_eq (k : Nat) : ∀ n : Std.U32, n.val = k → sum n = ok (_root_.spec.sumTo n) := by
  induction k with
  | zero =>
    intro n h
    rw [sum, _root_.spec.sumTo]
    have : n = 0#u32 := by apply UScalar.eq_of_val_eq; simpa using h
    simp [this]
  | succ k ih =>
    intro n h
    apply LeanRust.eq_ok_of_spec
    rw [sum, _root_.spec.sumTo]
    have : ¬ n = 0#u32 := by intro e; simp [e] at h
    rw [ite_eq_right this, ite_eq_right (by omega)]
    step as ⟨i, hi⟩
    rw [ih i (by omega)]
    have e : i = ⟨BitVec.ofNat 32 (n.val - 1)⟩ := by
      apply UScalar.eq_of_val_eq
      have b : n.val < 2 ^ 32 := n.hBounds
      show i.val = (BitVec.ofNat 32 (n.val - 1)).toNat
      rw [BitVec.toNat_ofNat, Nat.mod_eq_of_lt (by omega)]
      simp_all
    rw [e]
    have c : (UScalar.cast .U64 n : Std.U64).bv = BitVec.ofNat 64 n.val := by
      apply BitVec.eq_of_toNat_eq
      show (n.bv.setWidth 64).toNat = (BitVec.ofNat 64 n.bv.toNat).toNat
      rw [BitVec.toNat_setWidth, BitVec.toNat_ofNat]
    simp only [bind_ok, lift, WP.spec_ok]
    rw [← c]
    rfl

theorem sumTo.proof.refines : sumTo.obligation.refines := by
  intro n
  simp [sumTo, sum_eq _ n rfl]

theorem firstOr.proof.refines : firstOr.obligation.refines := by
  intro xs d
  apply LeanRust.eq_ok_of_spec
  unfold firstOr _root_.spec.firstOr
  have e : xs.len.val = xs.val.length := by simp
  step*
  · have : xs.val = [] := List.eq_nil_of_length_eq_zero (by rw [← e, ‹xs.len = 0#usize›]; rfl)
    rw [this]; rfl
  · cases h : xs.val with
    | nil => exact absurd (UScalar.eq_of_val_eq (by rw [e, h]; rfl)) ‹¬ xs.len = 0#usize›
    | cons a t => simp_all

theorem norm.proof.refines : norm.obligation.refines := fun _ => rfl

theorem succ.proof.refines : succ.obligation.refines := fun _ => rfl

end app.sums

theorem app.other.label.proof.refines : app.other.label.obligation.refines := by
  intro x
  simp only [app.other.label, _root_.tags.label]; rfl
LEAN
        }
        program() {
            cat >src/main.rs <<'RS'
use app::other::tags as other;
use app::sums::{spec, Point};
use app::uses::thrices;

fn main() {
    println!("sumTo {} {} {}", spec::sum_to(10), spec::twice(10), thrices::thrice(10));
    println!("firstOr {} {}", spec::first_or(vec![7, 8], 3), spec::first_twice(vec![], 3));
    let p = Point { x: 1, y: 2 };
    println!("norm {} {}", spec::norm(p.clone()), spec::norm_twice(p));
    println!("succ {} {}", spec::succ(41), spec::succ_twice(40));
    println!("label {} {}", other::label(1), other::labels(1));
}
RS
            cargo run -q
        }
        models() {
            cargo test -q --lib --no-run
            { cargo test -q --lib 2>/dev/null || true; } | sed -n 's/^\(app::.*: mismatch\) (seed.*/\1/p'
        }
        rows() { [[ $1 == use ]] && echo app::uses::thrices || echo app::sums::spec; }
        function_rows() { echo "app::$1::$2"; }
        ;;
    *)
        echo "$usage" >&2
        exit 252
        ;;
esac

run() {
    program >out 2>err || fail 'the program failed'
    [[ $(cat out) == "$1" ]] || fail "expected '$1' of the program, $2"
}

mismatches() {
    models >out 2>err || fail 'the random tests failed'
    [[ $(sed 's/ *$//' out | sort) == "$(sort <<<"$1")" ]] || fail "expected '$1' of the random tests, $2"
}

# The rows of status that are not `proved`.
stale() {
    expect "$1" status
    [[ $(grep -v ': proved$' out || true) == "$2" ]] || fail "expected the rows '$2' of status, $3"
}

functions base
proofs
expect 0 sync
run "$base" 'before a check'
expect 0 check --require proved
[[ $(grep -c 'blocks checked and generated' err) == 2 ]] || fail 'the first check did not generate the blocks again'
run "$base" 'after a check'
mismatches '' 'after a check'
stale 0 '' 'after a check'
expect 0 check --require proved
[[ $(grep -c 'blocks checked and generated' err) == 1 ]] || fail 'a second check generated the blocks again'

functions offset
run "$moved" 'with other functions'
mismatches "$(for f in sumTo firstOr norm succ; do echo "$(function_rows sums $f) [refines]: mismatch"; done)" 'with other functions'
sum_rows=$(for label in $sum_labels; do echo "$(function_rows sums sumTo) [$label]: stale"; done)
sums_rows="$(for f in firstOr norm succ; do echo "$(function_rows sums $f) [refines]: stale"; done)
$sum_rows"
stale 1 "$(rows spec): stale
$(rows use): stale
$sums_rows" 'with other functions'
expect 0 sync
run "$base" 'after a sync with other functions'
stale 1 "$synced_rows$sums_rows" 'after a sync with other functions'

functions base
expect 0 sync
stale 0 '' 'with the functions of the lock'
functions offset
run "$moved" 'with the functions of the lock'

functions late
mismatches "$(function_rows sums sumTo) [refines]: mismatch" 'with a function that is wrong above 100'
stale 1 "$(rows spec): stale
$(rows use): stale
$sum_rows" 'with a function that is wrong above 100'

functions base
expect 0 check --require proved
sed -i.bak '/label.proof.refines/,$ s/^  simp.*/  sorry/' lean/Proofs/Sums.lean
rm lean/Proofs/Sums.lean.bak
expect 0 sync
functions offset
run "$base" 'after a sync with other proofs'
functions base
expect 0 check
grep -Fxq "$(function_rows other label) [refines]: sorry" out || fail 'the sorry of label'
functions offset
run "$moved" 'after a check with other proofs'
functions base

proofs
calling
expect "$calls_code" check
grep -Fxq "$(function_rows sums calls) [refines]: $calls_state" out || fail 'the row of a function that calls generated code'
if [[ $calls_state == unextracted ]] && grep -Eq '"spec": ".*spec[.]calls"' leanfran.lock; then
    fail 'the lock replaces the spec of a function that calls generated code'
fi
functions offset
run "$moved" 'with a function that calls generated code'
echo "test-csimp.sh: $lang passed"
