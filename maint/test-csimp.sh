#!/usr/bin/env bash
# The generated code calls the functions that prove their refines, in a new project: test-csimp.sh <leanfran> <python|typescript|clojure|rust|go|php|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>
set -euo pipefail

usage='usage: maint/test-csimp.sh <path to leanfran> <python|typescript|clojure|rust|go|php|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs

py=()

fail() {
    printf 'test-csimp.sh: %s: %s\n' "$lang" "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    ${py[@]+"${py[@]}"} "$leanfran" --lang "$lang" "$@" >out 2>err || status=$?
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


# The specs of functions of other types: an argument that Lean coerces, a result that it coerces, and the types of
# the functions, where an `abbrev` and the `Int` of a `Nat` are the same type.
typed='def whole (x : Int) : Int := if x < 0 then -7 else x

structure Wrapped where
  value : Int

instance : Coe Wrapped Int := ⟨(·.value)⟩

instance : Coe Int Wrapped := ⟨fun x => ⟨x⟩⟩

@[noinline] def wrapped (x : Int) : Wrapped := ⟨x⟩

def wrappedOf (x : Int) : Int := (wrapped x).value

@[noinline] def unwrapped (w : Wrapped) : Int := w.value

def unwrappedOf (x : Int) : Int := unwrapped ⟨x⟩

@[noinline] def optional (x : Int) : Int := x

@[noinline] def nested (x : Option (Option Int)) : Bool := x.isSome

def nestedOf (b : Bool) : Bool := nested (some (if b then some 1 else none))

@[noinline] def counted (xs : List Int) : Nat := xs.length

abbrev Small := Int

@[noinline] def small (x : Small) : Small := x + 1'

# The specs of functions of types that Lean does not convert.
wrong='def text (s : String) : Bool := s.isEmpty

def words (x : Int) : String := toString x

def two (x y : Int) : Int := x + y

def holds (x : Int) (r : String) : Bool := toString x == r

def allowed (s : String) : Bool := s.isEmpty

def fine (x : Int) : Int := x'

# Per language:
#   functions <base|offset|late>: the functions, a constant off their specs, or off their specs above 100
#   proofs: the proofs of the functions
#   program: prints a line for each call of a generated function
#   models: prints the functions that the random tests find different from their specs
#   rows <block>: the name of a block in the rows of status
#   function_rows <file> <function>: the name of the function of a spec in the rows of status
#   model_rows: the blocks of the models of functions in the rows of status
#   labels <function>: the labels of the function of a spec
#   base_range, moved_range: the line of the range, with the functions off their specs, empty without one
#   label_row: the line of the label
#   synced_rows: the rows of the blocks after a sync with other functions
#   called, called_code: the state of a function that calls generated code, and the code of check
#   typed <base|offset|negative>: the functions of the specs of $typed, and a constant off the specs
#   typed_proofs: the proofs of these functions, of which Lean's coercions prove those of other types than the specs
#   typed_program: prints a line for each of $typed
#   wrong_functions: the functions of the specs of $wrong
#   wrong_rows: the names of these functions in the rows of status
#   typed_models: prints the functions of $typed and $wrong that the random tests find different from their specs
#   typed_failures: these functions of $typed
#   stale_functions: the rows of all functions, if the state of each depends on every source
#   finish: more checks at the end, if the language has any
#   held_failure: what is wrong with the function whose ensures takes a result of another type
base_range='range 1152921504606846978 9007199254740992 1'
labels() { echo refines; }
model_rows() { :; }
called=unextracted
called_code=1
label_row='label <a> <a><a>'
synced_rows=''
held_failure='the spec failed'
typed_base='whole 5
wrapped 5
unwrapped 5
optional 5
nested true
counted 2
small 6'
typed_moved='whole 5
wrapped 5
unwrapped 5
optional 5
nested true
counted 1002
small 1006'
case $lang in
    swift) source "$root/maint/Swift/csimp.sh" ;;
    csharp) source "$root/maint/CSharp/csimp.sh" ;;
    elixir) source "$root/maint/Elixir/csimp.sh" ;;
    zig) source "$root/maint/Zig/csimp.sh" ;;
    ruby) source "$root/maint/Ruby/csimp.sh" ;;
    java) source "$root/maint/Java/csimp.sh" ;;
    kotlin) source "$root/maint/Kotlin/csimp.sh" ;;
    dart) source "$root/maint/Dart/csimp.sh" ;;
    cpp) source "$root/maint/Cpp/csimp.sh" ;;
    python)
        printf '[project]\nname = "app"\nversion = "0"\n' >pyproject.toml
        mkdir -p src/app
        touch src/app/__init__.py
        export PYTHONPATH="$root/langs/Python/src:$work/src" PYTHONDONTWRITEBYTECODE=1
        py=(uv run --no-sync --project "$root/langs/Python")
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
            "${py[@]}" python program.py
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
            "${py[@]}" python models.py
        }
        typed() {
            local d=''
            [[ $1 != offset ]] || d=' + 1000'
            [[ $1 != negative ]] || d=' - 1000'
            block types '' "$typed" >src/app/types.py
            cat >>src/app/types.py <<PY


@model(refines=types.whole)
def whole(x: Nat) -> int:
    return x$d


@model(refines=types.wrapped)
def wrapped(x: int) -> int:
    return x$d


@model(refines=types.unwrapped)
def unwrapped(x: int) -> int:
    return x$d


@model(refines=types.optional)
def optional(x: int) -> int | None:
    return x$d


@model(refines=types.counted)
def counted(xs: list[int]) -> int:
    return len(xs)$d


@model(refines=types.small)
def small(x: int) -> int:
    return x + 1$d
PY
        }
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<'LEAN'
import LeanPythonModel.app.types

namespace LeanPythonModel.app.types

theorem whole.proof.refines : whole.obligation.refines := by
  intro x
  simp only [whole, LeanPythonEmbed.app.types.types.whole]
  split <;> first | omega | rfl

theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl
theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem optional.proof.refines : optional.obligation.refines := fun _ => rfl
theorem counted.proof.refines : counted.obligation.refines := fun _ => rfl
theorem small.proof.refines : small.obligation.refines := fun _ => rfl

end LeanPythonModel.app.types
LEAN
        }
        typed_program() {
            cat >typed.py <<'PY'
from app.types import types

print("whole", types.whole(5))
print("wrapped", types.wrappedOf(5))
print("unwrapped", types.unwrappedOf(5))
print("optional", types.optional(5))
assert not hasattr(types, "nested")
print("nested", str(types.nestedOf(False)).lower())
print("counted", types.counted([7, 8]))
print("small", types.small(5))
PY
            "${py[@]}" python typed.py
        }
        wrong_functions() {
            block wrong '' "$wrong" >src/app/wrong.py
            cat >>src/app/wrong.py <<'PY'


@model(refines=wrong.text)
def text(x: int) -> bool:
    return x == 0


@model(refines=wrong.words)
def words(x: int) -> int:
    return x


@model(refines=wrong.two)
def two(x: int) -> int:
    return x


@model(ensures={"holds": wrong.holds})
def held(x: int) -> int:
    return x


@model(refines=wrong.fine, requires=wrong.allowed)
def asked(x: int) -> int:
    return x


@model(refines=wrong.fine)
def fine(x: int) -> int:
    return x
PY
        }
        wrong_rows() { printf 'app.wrong:%s\n' "$@"; }
        typed_models() {
            cat >models.py <<'PY'
from app import types, wrong
from leanfran.verify import PropertyFailure, check_model, models_of

for module in (types, wrong):
    for spec in models_of(module):
        try:
            check_model(spec.fn)
        except PropertyFailure as e:
            print(str(e).split(" (seed")[0])
PY
            "${py[@]}" python models.py
        }
        typed_failures='app.types:wrapped [refines]: mismatch
app.types:unwrapped [refines]: the spec failed'
        rows() { printf 'app.%s:%s' "${1/spec/sums}" "$1"; }
        function_rows() {
            local name=${2/sumTo/sum_to}
            printf 'app.%s:%s' "$1" "${name/firstOr/first_or}"
        }
        labels() {
            echo refines
            [[ $1 != sumTo ]] || echo returns_nat
        }
        ;;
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
        # A nested option has no TypeScript type.
        typed_base=${typed_base/$'nested true\n'/}
        typed_moved=${typed_moved/$'nested true\n'/}
        typed() {
            local d=''
            [[ $1 != offset ]] || d=' + 1000n'
            [[ $1 != negative ]] || d=' - 1000n'
            block types typesBlock 'import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as types from "./_lean/types.ts"
' "$typed" >src/types.ts
            cat >>src/types.ts <<TS

export function whole(x: Nat): bigint {
  return x$d
}

export function wrapped(x: bigint): bigint {
  return x$d
}

export function unwrapped(x: bigint): bigint {
  return x$d
}

export function optional(x: bigint): bigint | undefined {
  return x$d
}

export function counted(xs: readonly bigint[]): number {
  return xs.length${d%n}
}

export function small(x: bigint): bigint {
  return x + 1n$d
}

model(whole, { refines: types.whole })
model(wrapped, { refines: types.wrapped })
model(unwrapped, { refines: types.unwrapped })
model(optional, { refines: types.optional })
model(counted, { refines: types.counted })
model(small, { refines: types.small })
TS
        }
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<'LEAN'
import LeanTsModel.types

namespace LeanTsModel.types

theorem whole.proof.refines : whole.obligation.refines := by
  intro x
  simp only [whole, LeanTsEmbed.types.types.whole]
  split <;> first | omega | rfl

theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl
theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem optional.proof.refines : optional.obligation.refines := fun _ => rfl
theorem counted.proof.refines : counted.obligation.refines := fun _ => rfl
theorem small.proof.refines : small.obligation.refines := fun _ => rfl

end LeanTsModel.types
LEAN
        }
        typed_program() {
            cat >typed.ts <<'TS'
import * as types from "./src/_lean/types.ts"

console.log("whole", types.whole(5n))
console.log("wrapped", types.wrappedOf(5n))
console.log("unwrapped", types.unwrappedOf(5n))
console.log("optional", types.optional(5n))
console.log("counted", types.counted([7n, 8n]))
console.log("small", types.small(5n))
TS
            node typed.ts | sed 's/\([0-9]\)n/\1/g'
        }
        wrong_functions() {
            block wrong wrongBlock 'import { model } from "leanfran/verify"
import * as wrong from "./_lean/wrong.ts"
' "$wrong" >src/wrong.ts
            cat >>src/wrong.ts <<'TS'

export function text(x: bigint): boolean {
  return x === 0n
}

export function words(x: bigint): bigint {
  return x
}

export function two(x: bigint): bigint {
  return x
}

export function held(x: bigint): bigint {
  return x
}

export function asked(x: bigint): bigint {
  return x
}

export function fine(x: bigint): bigint {
  return x
}

model(text, { refines: wrong.text })
model(words, { refines: wrong.words })
model(two, { refines: wrong.two })
model(held, { ensures: { holds: wrong.holds } })
model(asked, { refines: wrong.fine, requires: wrong.allowed })
model(fine, { refines: wrong.fine })
TS
        }
        wrong_rows() { printf 'src/wrong.ts:%s\n' "$@"; }
        typed_models() {
            cat >models.ts <<'TS'
import { checkModel } from "leanfran/verify"
import * as types from "./src/types.ts"
import * as wrong from "./src/wrong.ts"

const { typesBlock: _types, ...functions } = types
const { wrongBlock: _wrong, ...wrongFunctions } = wrong
for (const fn of [...Object.values(functions), ...Object.values(wrongFunctions)])
  await checkModel(fn).catch((e: unknown) => {
    console.log(String(e).split("\n")[0]?.replace(/^PropertyFailure: | \(seed.*/gu, ""))
  })
TS
            node models.ts
        }
        typed_failures='src/types.ts:wrapped [refines]: mismatch
src/types.ts:unwrapped [refines]: the spec failed'
        rows() { printf 'src/%s.ts:%s' "${1/spec/sums}" "$1"; }
        function_rows() { printf 'src/%s.ts:%s' "$1" "$2"; }
        labels() {
            echo refines
            [[ $1 != sumTo ]] || echo returns_nat
        }
        moved_range='range 1152921504606846978 9007199254740992 1'
        ;;
    clojure)
        # The classes of maint/Clojure/compile-cli.sh start faster. Clojure reads a source that is newer than its class.
        clojure_classes=
        if [[ -d $root/langs/Clojure/test-out/cli-classes ]]; then
            clojure_classes=" \"$root/langs/Clojure/test-out/cli-classes\""
        fi
        cat >deps.edn <<EDN
{:paths ["src"$clojure_classes]
 :deps {org.clojure/clojure {:mvn/version "1.12.7"}
        io.github.conao3/leanfran {:local/root "$root/langs/Clojure"}}}
EDN
        mkdir -p src/app
        block() {
            printf '\n(lean/deflean %s%s\n  "%s")\n' "$1" "${3:-}" "${2//\"/\\\"}"
        }
        functions() {
            local d='' sum=0 total='total'
            [[ $1 != offset ]] || d=' 1000' sum=1000
            [[ $1 != late ]] || total='(if (> n 100) (inc total) total)'
            {
                printf '(ns app.sums\n  (:require [leanfran.core :as lean] [leanfran.typed :as lt]))\n'
                block spec "$sums"
                cat <<CLJ

(lt/defn sum-all
  {:refines sum-to}
  [n Nat]
  Nat
  (let [total (reduce (fn [acc i] (+ acc i)) $sum (range (inc n)))]
    $total))

(lt/defn first-of
  {:refines first-or}
  [xs (List Int) d Int]
  Int
  (+ (or (first xs) d)${d:- 0}))

(lt/defn norm-of
  {:refines norm}
  [p Point]
  Int
  (+ (:x p) (:y p)${d:- 0}))

(lt/defn add-one
  {:refines succ}
  [x Int]
  Int
  (+ x 1${d:- 0}))
CLJ
            } >src/app/sums.clj
            {
                printf '(ns app.use\n  (:require [app.sums] [leanfran.core :as lean]))\n'
                block use "$uses" ' {:uses [app.sums/spec]}'
            } >src/app/use.clj
            {
                printf '(ns app.other\n  (:require [leanfran.core :as lean]))\n'
                block other "$other"
            } >src/app/other.clj
            cat >src/app/impl.clj <<'CLJ'
(ns app.impl
  (:require [app.other :as other] [leanfran.typed :as lt]))

(lt/defn label-of
  {:refines other/label}
  [name String]
  String
  (str "<" name ">"))
CLJ
        }
        moved_range='range 1152921504606847978 9007199254741992 1001'
        called=proved
        called_code=0
        calling() {
            cat >>src/app/sums.clj <<'CLJ'

(lt/defn calls-of
  {:refines calls}
  [n Nat]
  Nat
  (inc (twice n)))
CLJ
            cat >>lean/Proofs/Sums.lean <<'LEAN'

theorem LeanCljModel.App.Sums.callsOf.proof.refines : LeanCljModel.App.Sums.callsOf.obligation.refines := fun _ => rfl
LEAN
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanCljModel.App.Sums
import LeanCljModel.App.Impl

open LeanCljEmbed.App.Sums (Spec.two_mul_sumTo)

namespace LeanCljModel.App.Sums

theorem two_mul_foldl (n : Nat) : 2 * (List.range (n + 1)).foldl (· + ·) 0 = n * (n + 1) := by
  induction n with
  | zero => rfl
  | succ n ih =>
    rw [List.range_succ, List.foldl_append]
    simp only [List.foldl_cons, List.foldl_nil, Nat.mul_add, ih, Nat.add_mul]
    omega

theorem sumAll.proof.refines : sumAll.obligation.refines := by
  intro n
  simp only [sumAll, clj_simp]
  have := two_mul_foldl n
  have := Spec.two_mul_sumTo n
  omega

theorem firstOf.proof.refines : firstOf.obligation.refines := by
  intro xs d
  cases xs <;> simp [firstOf, LeanCljEmbed.App.Sums.Spec.firstOr, clj_simp]

theorem normOf.proof.refines : normOf.obligation.refines := by
  intro p
  simp [normOf, LeanCljEmbed.App.Sums.Spec.norm, clj_simp]

theorem addOne.proof.refines : addOne.obligation.refines := by
  intro x
  simp [addOne, LeanCljEmbed.App.Sums.Spec.succ, clj_simp]

end LeanCljModel.App.Sums

theorem LeanCljModel.App.Impl.labelOf.proof.refines : LeanCljModel.App.Impl.labelOf.obligation.refines := by
  intro name
  simp [LeanCljModel.App.Impl.labelOf, LeanCljEmbed.App.Other.Other.label, clj_simp]
LEAN
        }
        program() {
            cat >program.clj <<'CLJ'
(require '[app.sums :as spec] '[app.use :as use] '[app.other :as other])

(println "sumTo" (spec/sum-to 10) (spec/twice 10) (use/thrice 10))
(println "firstOr" (spec/first-or '(7 8) 3) (spec/first-twice () 3))
(println "norm" (spec/norm {:x 1 :y 2}) (spec/norm-twice {:x 1 :y 2}))
(println "succ" (spec/succ 41) (spec/succ-twice 40))
(println "range" (spec/succ (inc (bit-shift-left 1 60))) (spec/succ (dec (bit-shift-left 1 53)))
         (spec/first-or '(1) (inc (bit-shift-left 1 60))))
(println "label" (other/label "a") (other/labels "a"))
CLJ
            clojure -M program.clj
        }
        models() {
            cat >models.clj <<'CLJ'
(require '[app.sums :as sums] '[app.impl :as impl] '[clojure.string :as str] '[leanfran.typed :as lt])

(doseq [f [#'sums/sum-all #'sums/first-of #'sums/norm-of #'sums/add-one #'impl/label-of]]
  (when-let [message (:message (lt/check f))]
    (println (str/replace (first (str/split-lines message)) #" \(seed.*" ""))))
CLJ
            clojure -M models.clj
        }
        typed() {
            local d='' present='some?'
            [[ $1 != offset ]] || d=' 1000' present='nil?'
            [[ $1 != negative ]] || d=' -1000'
            {
                printf '(ns app.types\n  (:require [leanfran.core :as lean] [leanfran.typed :as lt]))\n'
                block types "$typed"
                cat <<CLJ

(lt/defn whole-of
  {:refines whole}
  [x Nat]
  Int
  (+ x${d:- 0}))

(lt/defn wrapped-of-int
  {:refines wrapped}
  [x Int]
  Int
  (+ x${d:- 0}))

(lt/defn unwrapped-of-int
  {:refines unwrapped}
  [x Int]
  Int
  (+ x${d:- 0}))

(lt/defn optional-of
  {:refines optional}
  [x Int]
  (Option Int)
  (if true (+ x${d:- 0}) nil))

(lt/defn nested-of-option
  {:refines nested}
  [x (Option Int)]
  Bool
  ($present x))

(lt/defn counted-of
  {:refines counted}
  [xs (List Int)]
  Int
  (+ (count xs)${d:- 0}))

(lt/defn small-of
  {:refines small}
  [x Int]
  Int
  (+ x 1${d:- 0}))
CLJ
            } >src/app/types.clj
        }
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<'LEAN'
import LeanCljModel.App.Types

open LeanCljEmbed.App.Types

namespace LeanCljModel.App.Types

theorem wholeOf.proof.refines : wholeOf.obligation.refines := by
  intro x
  simp only [wholeOf, Types.whole, clj_simp]
  split <;> omega

theorem wrappedOfInt.proof.refines : wrappedOfInt.obligation.refines := by
  intro x
  simp [wrappedOfInt, Types.wrapped, clj_simp]

theorem unwrappedOfInt.proof.refines : unwrappedOfInt.obligation.refines := by
  intro x
  simp [unwrappedOfInt, Types.unwrapped, clj_simp]

theorem optionalOf.proof.refines : optionalOf.obligation.refines := by
  intro x
  simp [optionalOf, Types.optional, clj_simp]

theorem nestedOfOption.proof.refines : nestedOfOption.obligation.refines := by
  intro x
  cases x <;> simp [nestedOfOption, Types.nested, clj_simp]

theorem countedOf.proof.refines : countedOf.obligation.refines := by
  intro xs
  simp [countedOf, Types.counted, clj_simp]

theorem smallOf.proof.refines : smallOf.obligation.refines := by
  intro x
  simp [smallOf, Types.small, clj_simp]

end LeanCljModel.App.Types
LEAN
        }
        typed_program() {
            cat >typed.clj <<'CLJ'
(require '[app.types :as types])

(println "whole" (types/whole 5))
(println "wrapped" (types/wrapped-of 5))
(println "unwrapped" (types/unwrapped-of 5))
(println "optional" (types/optional 5))
(println "nested" (types/nested-of false))
(println "counted" (types/counted '(7 8)))
(println "small" (types/small 5))
CLJ
            clojure -M typed.clj
        }
        wrong_functions() {
            {
                printf '(ns app.wrong\n  (:require [leanfran.core :as lean] [leanfran.typed :as lt]))\n'
                block wrong "$wrong"
                cat <<'CLJ'

(lt/defn text-of
  {:refines text}
  [x Int]
  Bool
  (= x 0))

(lt/defn words-of
  {:refines words}
  [x Int]
  Int
  x)

(lt/defn two-of
  {:refines two}
  [x Int]
  Int
  x)

(lt/defn held-of
  {:ensures {:holds holds}}
  [x Int]
  Int
  x)

(lt/defn asked-of
  {:refines fine :requires allowed}
  [x Int]
  Int
  x)

(lt/defn fine-of
  {:refines fine}
  [x Int]
  Int
  x)
CLJ
            } >src/app/wrong.clj
        }
        wrong_rows() { printf 'app.wrong/%s-of\n' "$@"; }
        typed_models() {
            cat >models.clj <<'CLJ'
(require 'app.types 'app.wrong '[clojure.string :as str] '[leanfran.typed :as lt])

(doseq [ns '[app.types app.wrong] f (vals (ns-publics ns)) :when (re-find #"-of" (str f)) :when (:lean/sig (meta f))]
  (when-let [message (:message (lt/check f))]
    (println (str/replace (first (str/split-lines message)) #" \(seed.*" ""))))
CLJ
            clojure -M models.clj
        }
        typed_failures='app.types/wrapped-of-int [refines]: mismatch
app.types/unwrapped-of-int [refines]: the spec failed
app.types/nested-of-option [refines]: the spec failed'
        rows() { printf 'app.%s/%s' "${1/spec/sums}" "$1"; }
        model_rows() { printf 'app.%s/leanfran.typed\n' impl sums; }
        function_rows() {
            case $2 in
                sumTo) echo app.sums/sum-all ;;
                firstOr) echo app.sums/first-of ;;
                norm) echo app.sums/norm-of ;;
                succ) echo app.sums/add-one ;;
                calls) echo app.sums/calls-of ;;
                label) echo app.impl/label-of ;;
            esac
        }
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
        moved_range='range 1152921504606847978 9007199254741992 1001'
        label_row='label 8 15'
        # The model of a function that calls generated code has an axiom for the generated function.
        called=missing
        called_code=0
        # The theorems of a block that imports the models are checked with the models.
        synced_rows='app::sums::spec [theorems]: stale
app::uses::thrices [theorems]: stale
'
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
    println!("range {} {} {}", spec::succ((1 << 60) + 1), spec::succ((1 << 53) - 1), spec::first_or(vec![1], (1 << 60) + 1));
    println!("label {} {}", other::label(1), other::labels(1));
}
RS
            cargo run -q --bin app
        }
        models() {
            cargo test -q --lib --no-run
            { cargo test -q --lib 2>/dev/null || true; } | sed -n 's/^\(app::.*: mismatch\) (seed.*/\1/p'
        }
        # A natural number is no Rust value: tests/verify/test.sh has the function of an alias.
        typed='open Aeneas Aeneas.Std app

instance : Coe types.Meters Std.U32 := ⟨(·.value)⟩

instance : Coe Std.U32 types.Meters := ⟨fun x => ⟨x⟩⟩

@[noinline] def wrapped (x : Std.U32) : Std.U32 := x

def wrapped_of (x : Std.U32) : Std.U32 := wrapped x

@[noinline] def unwrapped (x : Std.U32) : Std.U32 := x

def unwrapped_of (x : Std.U32) : Std.U32 := unwrapped x

abbrev Small := Std.U32

@[noinline] def small (x : Small) : Small := ⟨x.bv + BitVec.ofNat _ 1⟩'
        typed_base='wrapped 5
unwrapped 5
small 6'
        typed_moved='wrapped 5
unwrapped 5
small 1006'
        typed() {
            local d='' value=x
            [[ $1 != offset ]] || d='.wrapping_add(1000)' value='x.wrapping_add(1000)'
            grep -q 'pub mod types' src/lib.rs || echo 'pub mod types;' >>src/lib.rs
            block typed 'imports = ["Aeneas", "LeanRustGen.Model.app.Types"]' "$typed" >src/types.rs
            cat >>src/types.rs <<RS

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct Meters {
    pub value: u32,
}

impl leanfran::spec::SpecArg for Meters {
    type Spec = Meters;
    fn spec_arg(&self) -> Meters {
        *self
    }
}

#[cfg(test)]
fn meters() -> impl leanfran::check::proptest::strategy::Strategy<Value = Meters> {
    use leanfran::check::proptest::prelude::*;
    any::<u32>().prop_map(|value| Meters { value })
}

pub type Id = u32;

#[leanfran::model(refines = typed::wrapped)]
pub fn wrapped(x: u32) -> Meters {
    Meters { value: $value }
}

#[leanfran::model(refines = typed::unwrapped, strategy = crate::types::meters)]
pub fn unwrapped(x: Meters) -> u32 {
    x.value$d
}

#[leanfran::model(refines = typed::small)]
pub fn small(x: Id) -> Id {
    x.wrapping_add(1)$d
}
RS
        }
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<'LEAN'
import LeanRustGen.Obligation.app.types
open Aeneas Aeneas.Std Result

namespace app.types

theorem wrapped.proof.refines : wrapped.obligation.refines := by
  intro x
  simp [wrapped, typed.wrapped, pure]

theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem small.proof.refines : small.obligation.refines := fun _ => rfl

end app.types
LEAN
        }
        typed_program() {
            mkdir -p src/bin
            cat >src/bin/typed.rs <<'RS'
use app::types::typed;

fn main() {
    println!("wrapped {}", typed::wrapped_of(5));
    println!("unwrapped {}", typed::unwrapped_of(5));
    println!("small {}", typed::small(5));
}
RS
            cargo run -q --bin typed
        }
        wrong='open Aeneas Aeneas.Std

@[noinline] def is_zero (x : Nat) : Bool := x == 0

@[noinline] def is_some (x : Option (Option Std.U32)) : Bool := x.isSome

def text (s : String) : Bool := s.isEmpty

def words (x : Std.U32) : String := toString x.val

def two (x _y : Std.U32) : Std.U32 := x

def holds (x : Std.U32) (r : String) : Bool := toString x.val == r

def allowed (s : String) : Bool := s.isEmpty

def fine (x : Std.U32) : Std.U32 := x'
        wrong_functions() {
            echo 'pub mod wrong;' >>src/lib.rs
            block wrong 'imports = ["Aeneas"]' "$wrong" >src/wrong.rs
            cat >>src/wrong.rs <<'RS'

#[leanfran::model(refines = wrong::text)]
pub fn text(x: u32) -> bool {
    x == 0
}

#[leanfran::model(refines = wrong::words)]
pub fn words(x: u32) -> u32 {
    x
}

#[leanfran::model(refines = wrong::two)]
pub fn two(x: u32) -> u32 {
    x
}

#[leanfran::model(ensures(holds = wrong::holds))]
pub fn held(x: u32) -> u32 {
    x
}

#[leanfran::model(requires = wrong::allowed, refines = wrong::fine)]
pub fn asked(x: u32) -> u32 {
    x
}

#[leanfran::model(refines = wrong::fine)]
pub fn fine(x: u32) -> u32 {
    x
}

pub type Small = u32;
pub type Maybe = Option<u32>;

#[leanfran::model(refines = wrong::is_zero)]
pub fn is_zero(x: Small) -> bool {
    x == 0
}

#[leanfran::model(refines = wrong::is_some)]
pub fn is_some(x: Maybe) -> bool {
    x.is_some()
}
RS
        }
        wrong_rows() { printf 'app::wrong::%s\n' "$@"; }
        typed_models() {
            cargo build -q
            cargo test -q --lib --no-run
            { cargo test -q --lib 2>/dev/null || true; } | sed -n 's/^\(app::.* [[].*\) (seed.*/\1/p'
        }
        typed_failures='app::types::wrapped [refines]: mismatch
app::types::unwrapped [refines]: the spec failed
app::wrong::is_zero [refines]: the spec failed
app::wrong::is_some [refines]: the spec failed'
        rows() { [[ $1 == use ]] && printf app::uses::thrices || printf app::sums::spec; }
        function_rows() { echo "app::$1::$2"; }
        ;;
    php)
        # A PHP function computes 64-bit integers, so the specs of functions without requires have limits.
        sums='def sumTo (n : Int) : Int :=
  if n ≤ 0 then 0 else if n > 1000 then 500500 else sumTo (n - 1) + n
termination_by n.toNat

theorem two_mul_sumTo (k : Nat) (h : k ≤ 1000) : 2 * sumTo k = k * (k + 1) := by
  induction k with
  | zero => simp [sumTo]
  | succ k ih =>
    rw [sumTo]
    simp only [show ¬((k + 1 : Nat) : Int) ≤ 0 by omega, show ¬((k + 1 : Nat) : Int) > 1000 by omega, ite_false,
      show ((k + 1 : Nat) : Int) - 1 = k by omega, Int.mul_add, ih (by omega)]
    simp only [Int.natCast_add, Int.mul_add, Int.add_mul]
    omega

def twice (n : Int) : Int := sumTo n + sumTo n

def calls (n : Int) : Int := twice n + 1

@[noinline] def firstOr (xs : List Int) (d : Int) : Int := xs.headD d

def firstTwice (xs : List Int) (d : Int) : Int := firstOr xs d + firstOr xs d

structure Point where
  x : Int
  y : Int

@[noinline] def norm (p : Point) : Int := min (max p.x 0) 1000 + min (max p.y 0) 1000

def normTwice (p : Point) : Int := norm p + norm p

@[noinline] def succ (x : Int) : Int := if x < 0 then x else if x > 100000 then x else x + 1

def succTwice (x : Int) : Int := succ (succ x)'
        uses='def thrice (n : Int) : Int := sumTo n * 3'
        base_range='range 1180591620717411303424 1001000 1180591620717411303424'
        moved_range=$base_range
        printf '{"name": "app/app", "require": {"conao3/leanfran": "1.0.0"}, "require-dev": {"nikic/php-parser": "^5.9"}, "autoload": {"psr-4": {"App\\\\": "src/"}}, "repositories": [{"type": "path", "url": "%s/langs/PHP", "options": {"versions": {"conao3/leanfran": "1.0.0"}}}]}\n' "$root" >composer.json
        composer install --no-interaction --no-progress --quiet
        mkdir src
        header() {
            printf '<?php\n\ndeclare(strict_types=1);\n\nnamespace App;\n\nuse Conao3\\Leanfran\\Lean;\nuse Conao3\\Leanfran\\Model;\n\n'
        }
        block() {
            header
            printf "#[Lean(<<<'LEAN'\n%s\nLEAN%s)]\nfinal class %s\n{\n    use %s\\Functions;\n}\n" "$2" "${3:-}" "$1" "$1"
        }
        functions() {
            local d='' late=''
            [[ $1 != offset ]] || d=' + 1000'
            [[ $1 != late ]] || late=' + ($n > 100 ? 1 : 0)'
            block Sums "$sums" >src/Sums.php
            block Uses "$uses" ', uses: [Sums::class]' >src/Uses.php
            block Other "$other" >src/Other.php
            {
                header
                cat <<PHP
final class Calc
{
    #[Model(refines: 'sumTo', spec: Sums::class)]
    public static function sumTo(int \$n): int
    {
        if (\$n <= 0) {
            return 0$d;
        }
        if (\$n > 1000) {
            return 500500$d$late;
        }
        return intdiv(\$n * (\$n + 1), 2)$d$late;
    }

    /** @param list<int> \$xs */
    #[Model(refines: 'firstOr', spec: Sums::class)]
    public static function firstOr(array \$xs, int \$d): int
    {
        if (count(\$xs) === 0) {
            return \$d$d;
        }
        return \$xs[0]$d;
    }

    #[Model(refines: 'norm', spec: Sums::class)]
    public static function norm(Sums\Point \$p): int
    {
        return min(max(\$p->x, 0), 1000) + min(max(\$p->y, 0), 1000)$d;
    }

    #[Model(refines: 'succ', spec: Sums::class)]
    public static function succ(int \$x): int
    {
        if (\$x < 0) {
            return \$x$d;
        }
        if (\$x > 100000) {
            return \$x$d;
        }
        return \$x + 1$d;
    }

    #[Model(refines: 'label', spec: Other::class)]
    public static function label(string \$name): string
    {
        return '<' . \$name . '>';
    }
}
PHP
            } >src/Calc.php
        }
        calling() {
            sed -i.bak '$ d' src/Calc.php
            rm src/Calc.php.bak
            cat >>src/Calc.php <<'PHP'

    #[Model(refines: 'calls', spec: Sums::class)]
    public static function calls(int $n): int
    {
        return Sums::twice($n) + 1;
    }
}
PHP
        }
        proofs() {
            cat >lean/Proofs/Sums.lean <<'LEAN'
import LeanPhpModel.App.Calc

namespace LeanPhpModel.App.Calc

open LeanPhpEmbed.App.Sums

theorem sumTo.proof.refines : sumTo.obligation.refines := by
  intro n
  by_cases h0 : n ≤ 0
  · rw [LeanPhpEmbed.App.Sums.sumTo]
    simp [sumTo, h0, pure, Except.pure]
  · by_cases h1 : n > 1000
    · rw [LeanPhpEmbed.App.Sums.sumTo]
      simp [sumTo, h0, h1, pure, Except.pure]
    · have h := LeanPhpEmbed.B4170705c53756d73.two_mul_sumTo n.toNat (by omega)
      rw [Int.toNat_of_nonneg (by omega)] at h
      have hb : n * (n + 1) ≤ 1000 * 1001 := Int.mul_le_mul (by omega) (by omega) (by omega) (by omega)
      have hp : 0 ≤ n * (n + 1) := Int.mul_nonneg (by omega) (by omega)
      have r1 : (-9223372036854775808 ≤ n + 1 ∧ n + 1 ≤ 9223372036854775807) := by omega
      have r2 : (-9223372036854775808 ≤ n * (n + 1) ∧ n * (n + 1) ≤ 9223372036854775807) := by omega
      have r3 : (n * (n + 1)).tdiv 2 = LeanPhpEmbed.App.Sums.sumTo n := by
        rw [Int.tdiv_eq_ediv_of_nonneg hp]
        omega
      have r4 : ¬1000 < n := by omega
      simp [sumTo, h0, r4, Php.add, Php.mul, Php.intdiv, Php.checked, bind, Except.bind, r1, r2, r3]

theorem firstOr.proof.refines : firstOr.obligation.refines := by
  intro xs d
  cases xs <;> rfl

theorem norm.proof.refines : norm.obligation.refines := by
  intro p
  have x : (-9223372036854775808 ≤ min (max p.x 0) 1000 ∧ min (max p.x 0) 1000 ≤ 9223372036854775807) := by omega
  have y : (-9223372036854775808 ≤ min (max p.y 0) 1000 ∧ min (max p.y 0) 1000 ≤ 9223372036854775807) := by omega
  have r : (-9223372036854775808 ≤ min (max p.x 0) 1000 + min (max p.y 0) 1000 ∧
      min (max p.x 0) 1000 + min (max p.y 0) 1000 ≤ 9223372036854775807) := by omega
  simp [norm, LeanPhpEmbed.App.Sums.norm, Php.add, Php.int, Php.checked, bind, Except.bind, x, y, r]

theorem succ.proof.refines : succ.obligation.refines := by
  intro x
  by_cases h0 : x < 0
  · simp [succ, LeanPhpEmbed.App.Sums.succ, h0, pure, Except.pure]
  · by_cases h1 : x > 100000
    · simp [succ, LeanPhpEmbed.App.Sums.succ, h0, h1, pure, Except.pure]
    · have r : (-9223372036854775808 ≤ x + 1 ∧ x + 1 ≤ 9223372036854775807) := by omega
      have h2 : ¬100000 < x := by omega
      simp [succ, LeanPhpEmbed.App.Sums.succ, h0, h2, Php.add, Php.checked, r]

theorem label.proof.refines : label.obligation.refines := by
  intro name
  simp [label, LeanPhpEmbed.App.Other.label, Php.concat]

end LeanPhpModel.App.Calc
LEAN
        }
        program() {
            php -r 'namespace App;
                require "vendor/autoload.php";
                $show = fn (string $name, mixed ...$values) => print(implode(" ", [$name, ...array_map(
                    fn (mixed $x) => $x instanceof \GMP ? gmp_strval($x) : (string) $x, $values)]) . "\n");
                $show("sumTo", Sums::sumTo(10), Sums::twice(10), Uses::thrice(10));
                $show("firstOr", Sums::firstOr([7, 8], 3), Sums::firstTwice([], 3));
                $show("norm", Sums::norm(new Sums\Point(1, 2)), Sums::normTwice(new Sums\Point(1, 2)));
                $show("succ", Sums::succ(41), Sums::succTwice(40));
                $show("range", Sums::succ(gmp_pow(2, 70)), Sums::twice(gmp_pow(2, 70)), Sums::firstOr([gmp_pow(2, 70)], 3));
                $show("label", Other::label("a"), Other::labels("a"));'
        }
        models() {
            php -r 'require "vendor/autoload.php";
                foreach (["sumTo", "firstOr", "norm", "succ", "label"] as $name) {
                    try {
                        Conao3\Leanfran\Verify::checkModel([App\Calc::class, $name]);
                    } catch (Conao3\Leanfran\Verify\PropertyFailure $e) {
                        echo strtok($e->getMessage(), "("), "\n";
                    }
                }'
        }
        # A PHP function takes no natural numbers.
        typed=${typed/'if x < 0 then -7 else x'/'if x < 0 then 0 else x'}
        typed_base=${typed_base/whole 5/whole 0}
        typed_moved=${typed_moved/whole 5/whole 0}
        typed() {
            local d='' absent='!=='
            [[ $1 != offset ]] || d=' + 1000' absent='==='
            [[ $1 != negative ]] || d=' - 1000'
            block Types "$typed" >src/Types.php
            {
                header
                cat <<PHP
final class Typed
{
    #[Model(refines: 'wrapped', spec: Types::class)]
    public static function wrapped(int \$x): int
    {
        return \$x$d;
    }

    #[Model(refines: 'unwrapped', spec: Types::class)]
    public static function unwrapped(int \$x): int
    {
        return \$x$d;
    }

    #[Model(refines: 'optional', spec: Types::class)]
    public static function optional(int \$x): ?int
    {
        return \$x$d;
    }

    #[Model(refines: 'nested', spec: Types::class)]
    public static function nested(?int \$x): bool
    {
        return \$x $absent null;
    }

    /** @param list<int> \$xs */
    #[Model(refines: 'counted', spec: Types::class)]
    public static function counted(array \$xs): int
    {
        return count(\$xs)$d;
    }

    #[Model(refines: 'small', spec: Types::class)]
    public static function small(int \$x): int
    {
        return max(\$x, 0)$d;
    }
}
PHP
            } >src/Typed.php
        }
        typed=${typed/'(x : Small) : Small := x + 1'/'(x : Small) : Small := max x 0'}
        typed_base=${typed_base/small 6/small 5}
        typed_moved=${typed_moved/small 1006/small 1005}
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<'LEAN'
import LeanPhpModel.App.Typed

namespace LeanPhpModel.App.Typed

theorem wrapped.proof.refines : wrapped.obligation.refines := fun _ => rfl
theorem unwrapped.proof.refines : unwrapped.obligation.refines := fun _ => rfl
theorem optional.proof.refines : optional.obligation.refines := fun _ => rfl
theorem nested.proof.refines : nested.obligation.refines := by
  intro x
  cases x <;> rfl
theorem counted.proof.refines : counted.obligation.refines := fun _ => rfl
theorem small.proof.refines : small.obligation.refines := fun _ => rfl

end LeanPhpModel.App.Typed
LEAN
        }
        typed_program() {
            php -r 'require "vendor/autoload.php";
                use App\Types;
                echo "whole ", Types::whole(-5), "\nwrapped ", Types::wrappedOf(5), "\nunwrapped ", Types::unwrappedOf(5),
                    "\noptional ", Types::optional(5), "\nnested ", var_export(Types::nestedOf(false), true),
                    "\ncounted ", Types::counted([7, 8]), "\nsmall ", Types::small(5), "\n";'
        }
        wrong_functions() {
            block Wrong "$wrong" >src/Wrong.php
            {
                header
                cat <<'PHP'
final class WrongTypes
{
    #[Model(refines: 'text', spec: Wrong::class)]
    public static function text(int $x): bool
    {
        return $x === 0;
    }

    #[Model(refines: 'words', spec: Wrong::class)]
    public static function words(int $x): int
    {
        return $x;
    }

    #[Model(refines: 'two', spec: Wrong::class)]
    public static function two(int $x): int
    {
        return $x;
    }

    #[Model(ensures: ['holds' => 'holds'], spec: Wrong::class)]
    public static function held(int $x): int
    {
        return $x;
    }

    #[Model(refines: 'fine', requires: 'allowed', spec: Wrong::class)]
    public static function asked(int $x): int
    {
        return $x;
    }

    #[Model(refines: 'fine', spec: Wrong::class)]
    public static function fine(int $x): int
    {
        return $x;
    }
}
PHP
            } >src/WrongTypes.php
        }
        wrong_rows() { printf 'App\\WrongTypes\\%s\n' "$@"; }
        typed_models() {
            php -r 'require "vendor/autoload.php";
                foreach (["App\Typed", "App\WrongTypes"] as $class) {
                    foreach (get_class_methods($class) as $name) {
                        try {
                            Conao3\Leanfran\Verify::checkModel([$class, $name]);
                        } catch (RuntimeException $e) {
                            echo preg_replace("/ \\(seed.*/s", "", $e->getMessage()), "\n";
                        }
                    }
                }'
        }
        # A nested option has no PHP function.
        typed_failures='App\Typed\wrapped [refines]: mismatch
App\Typed\unwrapped [refines]: the spec failed
App\Typed\nested: no generated PHP wrapper for Lean spec nested'
        rows() { case $1 in spec) printf 'App\\Sums' ;; use) printf 'App\\Uses' ;; *) printf 'App\\Other' ;; esac; }
        function_rows() { printf 'App\\Calc\\%s' "$2"; }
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
            sed -nE 's/^ *leanfran_model_test.go:[0-9]+: (.* mismatch) \(seed.*/\1/p' models.txt
        }
        base_range='' moved_range=''
        mkdir types
        typed='instance : Coe Int64 Int := ⟨Int64.toInt⟩

def whole (x : Int) : Int64 := if x < 2 ^ 63 then Int64.ofInt x else 5

def wholeOf (x : Int64) : Int64 := whole (2 ^ 63 + x.toInt)

structure Wrapped where
  value : Int64

instance : Coe Wrapped Int64 := ⟨(·.value)⟩

instance : Coe Int64 Wrapped := ⟨fun x => ⟨x⟩⟩

@[noinline] def wrapped (x : Int64) : Wrapped := ⟨x⟩

def wrappedOf (x : Int64) : Int64 := (wrapped x).value

@[noinline] def unwrapped (w : Wrapped) : Int64 := w.value

def unwrappedOf (x : Int64) : Int64 := unwrapped ⟨x⟩

@[noinline] def nested (x : Option (Option Int64)) : Bool := x.isSome

def nestedOf (b : Bool) : Bool := nested (if b then some (some 1) else none)

abbrev Small := Int64

@[noinline] def small (x : Small) : Small := x + 1'
        typed_base='whole 5
wrapped 5
unwrapped 5
nested false
small 6'
        typed_moved='whole 5
wrapped 5
unwrapped 5
nested false
small 1006'
        typed() {
            local d='' bool=true
            [[ $1 != offset ]] || d=' + 1000' bool=false
            block types "$typed" >types/types.go
            cat >>types/types.go <<GO

type Count = int64

//leanfran:model refines=whole
func WholeHost(x int64) int64 {
	return x$d
}

//leanfran:model refines=wrapped
func WrappedHost(x int64) int64 {
	return x$d
}

//leanfran:model refines=unwrapped
func UnwrappedHost(x int64) int64 {
	return x$d
}

//leanfran:model refines=nested
func NestedHost(x int64) bool {
	return $bool
}

//leanfran:model refines=small
func SmallHost(x Count) Count {
	return x + 1$d
}
GO
        }
        typed_proofs() {
            cat >lean/Proofs/Types.lean <<LEAN
import LeanGoModel.$(path types)

namespace LeanGoModel.$(path types)

theorem WholeHost.proof.refines : WholeHost.obligation.refines := by
  intro x
  have h := x.toInt_lt
  simp only [WholeHost, LeanGoEmbed.$(path types).whole, h]
  simp

theorem WrappedHost.proof.refines : WrappedHost.obligation.refines := fun _ => rfl
theorem UnwrappedHost.proof.refines : UnwrappedHost.obligation.refines := fun _ => rfl
theorem NestedHost.proof.refines : NestedHost.obligation.refines := fun _ => rfl
theorem SmallHost.proof.refines : SmallHost.obligation.refines := fun _ => rfl

end LeanGoModel.$(path types)
LEAN
        }
        typed_program() {
            mkdir -p cmd/typed
            cat >cmd/typed/main.go <<'GO'
package main

import (
	"fmt"

	"example.com/app/types"
)

func main() {
	fmt.Println("whole", types.WholeOf(5))
	fmt.Println("wrapped", types.WrappedOf(5))
	fmt.Println("unwrapped", types.UnwrappedOf(5))
	fmt.Println("nested", types.NestedOf(false))
	fmt.Println("small", types.Small(5))
}
GO
            go run ./cmd/typed
        }
        wrong='def text (s : String) : Bool := s.isEmpty

def words (x : Int64) : String := toString x

def two (x y : Int64) : Int64 := x + y

def holds (x : Int64) (r : String) : Bool := toString x == r

def allowed (s : String) : Bool := s.isEmpty

def fine (x : Int64) : Int64 := x'
        wrong_functions() {
            mkdir -p wrong
            block wrong "$wrong" >wrong/wrong.go
            cat >>wrong/wrong.go <<'GO'

//leanfran:model refines=text
func TextHost(x int64) bool {
	return x == 0
}

//leanfran:model refines=words
func WordsHost(x int64) int64 {
	return x
}

//leanfran:model refines=two
func TwoHost(x int64) int64 {
	return x
}

//leanfran:model ensures=holds:holds
func HeldHost(x int64) int64 {
	return x
}

//leanfran:model refines=fine requires=allowed
func AskedHost(x int64) int64 {
	return x
}

//leanfran:model refines=fine
func FineHost(x int64) int64 {
	return x
}
GO
        }
        wrong_rows() {
            local name
            for name in "$@"; do function_rows wrong "$name"; echo; done | sed '/^$/d'
        }
        typed_models() {
            go build ./...
            go test -count=1 ./types ./wrong >models.txt || true
            if grep -Eq 'cannot|build failed' models.txt; then return 1; fi
            sed -nE 's/^ *leanfran_model_test.go:[0-9]+: (.*) \(seed.*/\1/p' models.txt
        }
        typed_failures='example.com/app/types.WholeHost [refines]: the spec failed
example.com/app/types.WrappedHost [refines]: mismatch
example.com/app/types.UnwrappedHost [refines]: the spec failed
example.com/app/types.NestedHost [refines]: the spec failed'
        rows() { printf 'example.com/app/%s' "${1/spec/sums}"; }
        function_rows() {
            printf 'example.com/app/%s.%sHost' "$1" "$(tr '[:lower:]' '[:upper:]' <<<"${2:0:1}")${2:1}"
        }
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

# The rows of the functions of the specs and their labels.
function_labels() {
    local f label
    if declare -F stale_functions >/dev/null; then stale_functions; return; fi
    for f in "$@"; do
        for label in $(labels "$f"); do echo "$(function_rows sums "$f") [$label]: stale"; done
    done | LC_ALL=C sort
}

block_rows() {
    { rows spec; echo; rows use; echo; model_rows; } | LC_ALL=C sort | sed 's/$/: stale/'
}

base="sumTo 55 110 165
firstOr 7 6
norm 3 6
succ 42 42
${base_range:+$base_range
}$label_row"
moved="sumTo 1055 2110 3165
firstOr 1007 2006
norm 1003 2006
succ 1042 2042
${moved_range:+$moved_range
}$label_row"

functions base
proofs
expect 0 sync
run "$base" 'before a check'
expect 0 check --require proved
[[ $(grep -c 'blocks checked and generated' err) == 2 ]] || fail 'the first check did not generate the blocks again'
run "$base" 'after a check'
mismatches '' 'after a check'
stale 0 '' 'after a check'
if [[ $lang == go ]]; then
    mkdir standalone
    for prefix in l_ L_; do
        options=()
        if [[ $prefix == L_ ]]; then options=(--internal-only); fi
        "$leanfran" --lang go module generate --module-name "$namespace" \
            --search-path .leanfran/go/workspace/.lake/build/lib/lean --import "LeanGoCsimp.$namespace" \
            --roots "$namespace.succTwice" --go-package standalone --output-file standalone/generated.go \
            "${options[@]}" >out 2>err || fail 'module generate --output-file with a Go replacement'
        cat >standalone/generated_test.go <<GO
package standalone
import "testing"
func TestLeanBody(t *testing.T) {
	if got := ${prefix}${namespace//./_}_succTwice(40); got != 42 {
		t.Fatalf("succTwice(40) = %v, want 42", got)
	}
}
GO
        go test -count=1 ./standalone >out 2>err || fail 'the stand-alone Go file must run the Lean body'
    done
fi
expect 0 check --require proved
[[ $(grep -c 'blocks checked and generated' err) == 1 ]] || fail 'a second check generated the blocks again'

functions offset
run "$moved" 'with other functions'
mismatches "$(for f in sumTo firstOr norm succ; do echo "$(function_rows sums $f) [refines]: mismatch"; done)" 'with other functions'
sums_rows=$(function_labels sumTo firstOr norm succ)
stale 1 "$(block_rows)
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
stale 1 "$(block_rows)
$(function_labels sumTo)" 'with a function that is wrong above 100'

functions base
expect 0 check --require proved
sed -i.bak '/[Ll]abel[A-Za-z]*.proof.refines/,$ s/^  simp.*/  sorry/' lean/Proofs/Sums.lean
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
${py[@]+"${py[@]}"} "$leanfran" --lang "$lang" check >out 2>err || code=$?
[[ $code == "$called_code" ]] || fail "check of a function that calls generated code: status $code"
grep -Fxq "$(function_rows sums calls) [refines]: $called" out || fail 'the row of a function that calls generated code'
if [[ $called != missing ]] && grep -Eq '"spec": "[^"]*[.«]calls»?"' leanfran.lock; then fail 'the lock replaces the spec of a function that calls generated code'; fi
functions offset
run "$moved" 'with a function that calls generated code'

functions base
proofs
typed base
typed_proofs
expect 0 check --require proved
typed_run() {
    typed_program >out 2>err || fail 'the program of the types failed'
    [[ $(cat out) == "$1" ]] || fail "expected '$1' of the program of the types, $2"
}
sed -n '/"csimp"/,/\]/p' leanfran.lock >replaced
for spec in whole wrapped unwrapped optional nested; do
    if grep -Eq "\"spec\": \"[^\"]*[.«]$spec»?\"" replaced; then fail "the lock replaces $spec by a function of other types"; fi
done
grep -Eq '"spec": "[^"]*[.«]small»?"' replaced || fail 'the lock does not replace small'
typed_run "$typed_base" 'after a check'
typed offset
typed_run "$typed_moved" 'with other functions'
if [[ $typed_base == *counted* ]]; then
    typed negative
    if typed_program >out 2>err; then fail 'a negative number is a natural number'; fi
    [[ $(tail -n 1 out) != counted* ]] || fail 'a negative number is a natural number'
fi

# Functions of other types than their specs: the code builds, and the random test of each reports the types.
typed base
wrong_functions
expect 0 sync
wrong_failures=$(
    read -rd '' -a name < <(wrong_rows text words two held asked) || true
    echo "${name[0]} [refines]: the spec failed"
    echo "${name[1]} [refines]: mismatch"
    echo "${name[2]} [refines]: the spec failed"
    echo "${name[3]} [holds]: $held_failure"
    echo "${name[4]} [requires]: the spec failed"
)
typed_models >out 2>err || fail 'the random tests of other types failed'
[[ $(sort out) == "$(printf '%s\n' "$typed_failures" "$wrong_failures" | sort)" ]] ||
    fail "expected '$typed_failures $wrong_failures' of the random tests of other types"
expect 1 check
wrong_states=$({
    for name in $(wrong_rows text words two asked); do echo "$name [refines]: unextracted"; done
    echo "$(wrong_rows held) [holds]: unextracted"
    echo "$(wrong_rows fine) [refines]: missing"
})
while read -r row; do grep -Fxq "$row" out || fail "check does not print '$row'"; done <<<"$wrong_states"
expect 1 status
while read -r row; do grep -Fxq "$row" out || fail "status does not print '$row'"; done <<<"$wrong_states"
[[ $(grep -Eic '(un)?wrapped[A-Za-z-]* \[refines\]: proved$' out) == 2 ]] || fail 'status does not print that functions of other types are proved'
if declare -F finish >/dev/null; then finish; fi
echo "test-csimp.sh: $lang passed"
