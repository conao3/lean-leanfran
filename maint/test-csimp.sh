#!/usr/bin/env bash
# The generated code calls the functions that prove their refines, in a new project: test-csimp.sh <leanfran> <python|typescript|go>
set -euo pipefail

usage='usage: maint/test-csimp.sh <path to leanfran> <python|typescript|go>'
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

# The definitions of the blocks, the same in every language whose models have unbounded integers.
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

# Per language:
#   functions <base|offset|late>: the functions, a constant off their specs, or off their specs above 100
#   proofs: the proofs of the functions
#   program: prints a line for each call of a generated function
#   models: prints the functions that the random tests find different from their specs
#   rows <block>: the name of a block in the rows of status
#   names: the functions of the block spec, in the order of status
#   others: the rows of the other obligations of the functions
#   base_range, moved_range: the line of the range, with the functions off their specs, empty without one
names='firstOr norm succ sumTo'
base_range='range 1152921504606846978 9007199254740992 1'
others() { printf '%s [returns_nat]\n' "$(function_rows sums sumTo)"; }
case $lang in
    python)
        printf '[project]\nname = "app"\nversion = "0"\n' >pyproject.toml
        mkdir -p src/app
        touch src/app/__init__.py
        export PATH="$root/langs/Python/.venv/bin:$PATH" PYTHONPATH="$work/src" PYTHONDONTWRITEBYTECODE=1
        moved_range='range 1152921504606847978 9007199254741992 1001'
        structure='structure Point where
  x : Int
  y : Int

'
        block() {
            printf 'from leanfran import Nat, lean\nfrom leanfran.verify import model\n%s\n%s = lean(\n    "%s",\n    r"""\n%s\n""",\n%s)\n' \
                "$2" "$1" "$1" "$3" "${4:-}"
        }
        functions() {
            local d='' sum=0 extra=''
            [[ $1 != offset ]] || d=' + 1000' sum=1000
            [[ $1 != late ]] || extra='    if n > 100:
        return total + 1
'
            block spec 'from pydantic import BaseModel


class Point(BaseModel):
    x: int
    y: int

' "${sums/"$structure"/}" '    models=[Point],
' >src/app/sums.py
            cat >>src/app/sums.py <<PY


@model(refines=spec.sumTo)
def sum_to(n: Nat) -> Nat:
    total = $sum
    for i in range(n + 1):
        total += i
${extra}    return total


@model(refines=spec.firstOr)
def first_or(xs: list[int], d: int) -> int:
    if len(xs) == 0:
        return d$d
    return xs[0]$d


@model(refines=spec.norm)
def norm(p: Point) -> int:
    return p.x + p.y$d


@model(refines=spec.succ)
def succ(x: int) -> int:
    return x + 1$d
PY
            block use '' "$uses" '    uses=["app.sums:spec"],
' >src/app/use.py
            block other '' "$other" >src/app/other.py
            cat >>src/app/other.py <<'PY'


@model(refines=other.label)
def label(name: str) -> str:
    return "<" + name + ">"
PY
        }
        calling() {
            cat >>src/app/sums.py <<'PY'


@model(refines=spec.calls)
def calls(n: Nat) -> Nat:
    return spec.twice(n) + 1
PY
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanPythonModel.app.sums
import LeanPythonModel.app.other

namespace LeanPythonModel.app.sums

theorem two_mul_loop (n : Nat) :
    2 * (List.map (fun k : Nat => (k : Int)) (List.range (n + 1))).foldl (fun b x => b + x) 0 = (n : Int) * (n + 1) := by
  induction n with
  | zero => decide
  | succ n ih =>
    rw [List.range_succ, List.map_append, List.foldl_append]
    simp only [List.map_cons, List.map_nil, List.foldl_cons, List.foldl_nil]
    rw [Int.mul_add, ih]
    push_cast
    grind

theorem sum_to.proof.refines : sum_to.obligation.refines := by
  intro n
  simp only [sum_to, Py.range]
  simp
  have h : (2 * LeanPythonEmbed.app.sums.spec.sumTo n : Int) = (n : Int) * (n + 1) := by
    exact_mod_cast LeanPythonEmbed.app.sums.spec.two_mul_sumTo n
  have := two_mul_loop n
  omega

theorem sum_to.proof.returns_nat : sum_to.obligation.returns_nat := by
  intro n
  rw [sum_to.proof.refines n]
  omega

theorem first_or.proof.refines : first_or.obligation.refines := by
  intro xs d
  cases xs with
  | nil => rfl
  | cons h t =>
    simp [first_or, Py.getItem, Py.len, LeanPythonEmbed.app.sums.spec.firstOr]
    rfl

theorem norm.proof.refines : norm.obligation.refines := fun _ => rfl

theorem succ.proof.refines : succ.obligation.refines := fun _ => rfl

end LeanPythonModel.app.sums

theorem LeanPythonModel.app.other.label.proof.refines : LeanPythonModel.app.other.label.obligation.refines := by
  intro name
  simp [LeanPythonModel.app.other.label, LeanPythonEmbed.app.other.other.label]
LEAN
        }
        program() {
            cat >program.py <<'PY'
from app.other import other
from app.sums import Point, spec
from app.use import use

print("sumTo", spec.sumTo(10), spec.twice(10), use.thrice(10))
print("firstOr", spec.firstOr([7, 8], 3), spec.firstTwice([], 3))
print("norm", spec.norm(Point(x=1, y=2)), spec.normTwice(Point(x=1, y=2)))
print("succ", spec.succ(41), spec.succTwice(40))
print("range", spec.succ(2**60 + 1), spec.succ(2**53 - 1), spec.firstOr([1], 2**60 + 1))
print("label", other.label("a"), other.labels("a"))
PY
            python3 program.py
        }
        models() {
            cat >models.py <<'PY'
from app import other, sums
from leanfran.verify import PropertyFailure, check_model

for fn in (sums.sum_to, sums.first_or, sums.norm, sums.succ, other.label):
    try:
        check_model(fn)
    except PropertyFailure as e:
        print(str(e).split("(seed")[0])
PY
            python3 models.py
        }
        rows() { printf 'app.%s:%s' "${1/spec/sums}" "$1"; }
        function_rows() {
            local name=${2/sumTo/sum_to}
            printf 'app.%s:%s' "$1" "${name/firstOr/first_or}"
        }
        ;;
    typescript)
        moved_range='range 1152921504606846978 9007199254740992 1'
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
    go)
        printf 'module example.com/app\n\ngo 1.26\n\nrequire github.com/conao3/leanfran-go v0.15.0\n\nreplace github.com/conao3/leanfran-go => %s\n\ntool github.com/conao3/leanfran-go/cmd/leanfran-go\n' \
            "$root/langs/Go" >go.mod
        mkdir sums use other cmd
        path() { printf 'B%s' "$(printf 'example.com/app/%s' "$1" | od -An -v -tx1 | tr -d ' \n')"; }
        namespace=LeanGoEmbed.$(path sums)
        sums='def sumTo (n : UInt8) : UInt64 :=
  if n = 0 then 0 else sumTo (n - 1) + n.toUInt64
termination_by n.toNat
decreasing_by
  rename_i h
  have : n.toNat ≠ 0 := fun e => h (UInt8.toNat_inj.mp e)
  have hn := n.toNat_lt
  simp only [UInt8.toNat_sub, UInt8.reduceToNat]
  omega

theorem toNat_sumTo (n : UInt8) : (sumTo n).toNat = n.toNat * (n.toNat + 1) / 2 := by
  fun_induction sumTo n with
  | case1 => rfl
  | case2 n h ih =>
    have h0 : n.toNat ≠ 0 := fun e => h (UInt8.toNat_inj.mp e)
    have hn := n.toNat_lt
    have hs : (n - 1).toNat = n.toNat - 1 := by
      simp only [UInt8.toNat_sub, UInt8.reduceToNat]; omega
    rw [UInt64.toNat_add, ih, hs, UInt8.toNat_toUInt64]
    generalize n.toNat = k at *
    obtain ⟨m, rfl⟩ : ∃ m, k = m + 1 := ⟨k - 1, by omega⟩
    have e : (m + 1) * (m + 1 + 1) = m * (m + 1) + (m + 1) * 2 := by
      rw [← Nat.mul_comm (m + 1) m, ← Nat.mul_add]
    have hb : m * (m + 1) ≤ 255 * 256 := Nat.mul_le_mul (by omega) (by omega)
    rw [Nat.add_sub_cancel, e, Nat.add_mul_div_right _ _ (by decide)]
    omega

def twice (n : UInt8) : UInt64 := sumTo n + sumTo n

def calls (n : UInt8) : UInt64 := twice n + 1

@[noinline] def firstOr (xs : Array Int64) (d : Int64) : Int64 := xs.getD 0 d

def firstTwice (xs : Array Int64) (d : Int64) : Int64 := firstOr xs d + firstOr xs d

structure Point where
  x : Int64
  y : Int64

@[noinline] def norm (p : Point) : Int64 := p.x + p.y

def normTwice (p : Point) : Int64 := norm p + norm p

@[noinline] def succ (x : Int64) : Int64 := x + 1

def succTwice (x : Int64) : Int64 := succ (succ x)'
        uses='def thrice (n : UInt8) : UInt64 := sumTo n * 3'
        block() { printf 'package %s\n\nimport "github.com/conao3/leanfran-go"\n\nvar _ = leanfran.Lean(`\n%s\n`%s)\n' "$1" "$2" "${3:-}"; }
        functions() {
            local d='' sum='return total'
            [[ $1 != offset ]] || d=' + 1000' sum='return total + 1000'
            [[ $1 != late ]] || sum='if n > 100 {
		return total + 1
	}
	return total'
            block sums "$sums" >sums/sums.go
            cat >>sums/sums.go <<GO

//leanfran:model refines=sumTo
func SumToHost(n uint8) uint64 {
	total := uint64(n) * (uint64(n) + 1) / 2
	$sum
}

//leanfran:model refines=firstOr
func FirstOrHost(xs []int64, d int64) int64 {
	for _, x := range xs {
		return x$d
	}
	return d$d
}

//leanfran:model refines=norm
func NormHost(p Point) int64 {
	return p.X + p.Y$d
}

//leanfran:model refines=succ
func SuccHost(x int64) int64 {
	return x + 1$d
}
GO
            block use "$uses" ', leanfran.Uses("example.com/app/sums")' >use/use.go
            block other "$other" >other/other.go
            cat >>other/other.go <<'GO'

//leanfran:model refines=label
func LabelHost(name string) string {
	return "<" + name + ">"
}
GO
        }
        calling() {
            cat >>sums/sums.go <<'GO'

//leanfran:model refines=calls
func CallsHost(n uint8) uint64 {
	return Twice(n) + 1
}
GO
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<LEAN
import LeanGoModel.$(path sums)
import LeanGoModel.$(path other)

open $namespace
namespace LeanGoModel.$(path sums)

theorem SumToHost.proof.refines : SumToHost.obligation.refines := by
  intro n
  have hn := n.toNat_lt
  have hb : n.toNat * (n.toNat + 1) ≤ 255 * 256 := Nat.mul_le_mul (by omega) (by omega)
  simp only [SumToHost, Go.div]
  simp
  have hc : UInt64.ofInt (n.toNat : Int) = n.toUInt64 := by
    apply UInt64.toNat_inj.mp
    rw [UInt8.toNat_toUInt64, UInt64.ofInt, UInt64.toNat_ofNat']
    omega
  rw [hc]
  apply UInt64.toNat_inj.mp
  rw [toNat_sumTo, UInt64.toNat_div, UInt64.toNat_mul, UInt64.toNat_add, UInt8.toNat_toUInt64]
  simp only [UInt64.reduceToNat]
  rw [Nat.mod_eq_of_lt (show n.toNat + 1 < 2 ^ 64 by omega), Nat.mod_eq_of_lt (show _ < 2 ^ 64 by omega)]

theorem FirstOrHost.proof.refines : FirstOrHost.obligation.refines := by
  intro xs d
  rcases xs with ⟨_ | ⟨a, l⟩⟩ <;> rfl

theorem NormHost.proof.refines : NormHost.obligation.refines := fun _ => rfl

theorem SuccHost.proof.refines : SuccHost.obligation.refines := fun _ => rfl

end LeanGoModel.$(path sums)

theorem LeanGoModel.$(path other).LabelHost.proof.refines : LeanGoModel.$(path other).LabelHost.obligation.refines := by
  intro name
  simp [LeanGoModel.$(path other).LabelHost, LeanGoEmbed.$(path other).label]
LEAN
        }
        program() {
            cat >cmd/main.go <<'GO'
package main

import (
	"fmt"

	"example.com/app/other"
	"example.com/app/sums"
	"example.com/app/use"
)

func main() {
	fmt.Println("sumTo", sums.SumTo(10), sums.Twice(10), use.Thrice(10))
	fmt.Println("firstOr", sums.FirstOr([]int64{7, 8}, 3), sums.FirstTwice(nil, 3))
	fmt.Println("norm", sums.Norm(sums.Point{X: 1, Y: 2}), sums.NormTwice(sums.Point{X: 1, Y: 2}))
	fmt.Println("succ", sums.Succ(41), sums.SuccTwice(40))
	label, _ := other.Label("a")
	labels, _ := other.Labels("a")
	fmt.Println("label", label, labels)
}
GO
            go run ./cmd
        }
        models() {
            go test -count=1 ./... >models.txt || true
            if grep -Eq 'cannot|build failed' models.txt; then return 1; fi
            sed -nE 's/^ *leanfran_model_test.go:[0-9]+: (.* mismatch) \(seed.*/\1/p' models.txt | sort
        }
        base_range='' moved_range=''
        others() { :; }
        names='FirstOrHost NormHost SuccHost SumToHost'
        rows() { printf 'example.com/app/%s' "${1/spec/sums}"; }
        function_rows() { printf 'example.com/app/%s.%s' "$1" "$(sed 's/^label$/LabelHost/; s/^calls$/CallsHost/' <<<"$2")"; }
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
    [[ $(sed 's/ *$//' out | LC_ALL=C sort) == "$(LC_ALL=C sort <<<"$1")" ]] || fail "expected '$1' of the random tests, $2"
}

# The rows of status that are not `proved`.
stale() {
    expect "$1" status
    [[ $(grep -v ': proved$' out || true) == "$(sed '/^$/d' <<<"$2")" ]] || fail "expected the rows '$2' of status, $3"
}

base="sumTo 55 110 165
firstOr 7 6
norm 3 6
succ 42 42
${base_range:+$base_range
}label <a> <a><a>"
moved="sumTo 1055 2110 3165
firstOr 1007 2006
norm 1003 2006
succ 1042 2042
${moved_range:+$moved_range
}label <a> <a><a>"
sum=$(for f in $names; do case $f in sumTo | SumToHost) echo "$f" ;; esac; done)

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
mismatches "$(for f in $names; do echo "$(function_rows sums "$f") [refines]: mismatch"; done)" 'with other functions'
sums_rows="$(for f in $names; do echo "$(function_rows sums "$f") [refines]: stale"; done
others | sed 's/$/: stale/')"
stale 1 "$(rows spec): stale
$(rows use): stale
$sums_rows" 'with other functions'
expect 0 sync
run "$base" 'after a sync with other functions'
stale 1 "$sums_rows" 'after a sync with other functions'

functions base
expect 0 sync
stale 0 '' 'with the functions of the lock'
functions offset
run "$moved" 'with the functions of the lock'

functions late
mismatches "$(function_rows sums "$sum") [refines]: mismatch" 'with a function that is wrong above 100'
stale 1 "$(rows spec): stale
$(rows use): stale
$(function_rows sums "$sum") [refines]: stale
$(others | sed 's/$/: stale/')" 'with a function that is wrong above 100'

functions base
expect 0 check --require proved
sed -i.bak '/[Ll]abel[A-Za-z]*\.proof\.refines/,$ s/^  simp.*/  sorry/' lean/Proofs/Sums.lean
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
code=0
"$leanfran" --lang "$lang" check >out 2>err || code=$?
[[ $code == 1 ]] || fail "check of a function that calls generated code: status $code"
grep -Fxq "$(function_rows sums calls) [refines]: unextracted" out || fail 'the row of a function that calls generated code'
if grep -q '"spec": "[^"]*\.calls"' leanfran.lock; then fail 'the lock replaces the spec of a function that calls generated code'; fi
functions offset
run "$moved" 'with a function that calls generated code'
echo "test-csimp.sh: $lang passed"
