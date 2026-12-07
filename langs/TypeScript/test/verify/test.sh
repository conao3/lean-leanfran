#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "$0")/../.." && pwd)"
out="$root/test-out/verify"
lts=("$root/../../.lake/build/bin/leanfran" --lang typescript)

fail() {
  printf 'test/verify: %s\n' "$*" >&2
  exit 1
}

scene() {
  local name="$1" from="$2"
  rm -rf "${out:?}/$name"
  mkdir -p "$out"
  cp -r "$from" "$out/$name"
  mkdir -p "$out/$name/node_modules"
  ln -sfn ../../../.. "$out/$name/node_modules/leanfran"
  ln -sfn ../../../../node_modules/zod "$out/$name/node_modules/zod"
}

expect_rows() {
  local got="$1" want="$2" what="$3"
  if ! diff <(printf '%s\n' "$want") <(printf '%s\n' "$got" | grep '^src/calc.ts:'); then
    fail "$what: unexpected obligation states"
  fi
}

base_rows="src/calc.ts:addOne [refines]: proved
src/calc.ts:clamp [in_range]: proved
src/calc.ts:clamp [refines]: proved
src/calc.ts:firstOr [refines]: proved
src/calc.ts:sumAbs [nonneg]: proved
src/calc.ts:sumTo [refines]: sorry
src/calc.ts:sumTo [returns_nat]: missing
src/calc.ts:twice [refines]: axioms"

scene base "$root/test/verify/app"
rm -rf "$out/base/node_modules/leanfran" "$out/base/src/_lean" "$out/base/.leanfran" "$out/base/leanfran.lock" "$out/base/leanfran.manifest.json"
ln -sfn ../../../.. "$out/base/node_modules/leanfran"
rows="$(cd "$out/base" && "${lts[@]}" check --dir . 2>"$out/base.stderr")"
expect_rows "$rows" "$base_rows" "check"
[[ "$(grep -c 'blocks checked and generated' "$out/base.stderr")" == 2 ]] || fail "the first check did not generate again once after the proved refines changed LeanTsCsimp"
more_rows="src/more.ts:area [refines]: proved
src/more.ts:code [refines]: proved
src/more.ts:countDown [refines]: missing
src/more.ts:describe [refines]: proved
src/more.ts:evens [refines]: missing
src/more.ts:firstPositive [refines]: missing
src/more.ts:label [refines]: proved
src/more.ts:manhattan [refines]: missing
src/more.ts:nonNeg [refines]: missing
src/more.ts:safeDiv [refines]: missing
src/more.ts:shift [refines]: proved
src/more.ts:sumSquares [refines]: missing
src/more.ts:swap [refines]: proved
src/more.ts:tag [refines]: missing"
diff <(printf '%s\n' "$more_rows") <(printf '%s\n' "$rows" | grep '^src/more.ts:') || fail "check: unexpected states of more.ts"
orders_rows="src/orders.ts:hasNote [refines]: missing
src/orders.ts:lineTotal [refines]: proved
src/orders.ts:quantity [positive]: proved"
diff <(printf '%s\n' "$orders_rows") <(printf '%s\n' "$rows" | grep '^src/orders.ts:') || fail "check: unexpected states of orders.ts (the zod constraint qty >= 1 is an assumption of quantity)"
got="$(cd "$out/base" && node --input-type=module -e 'const s = await import("./src/_lean/more.ts"); console.log(String(s.area({ ctor: "rect", w: 3n, h: 4n })), String(s.code("blue")), s.swap([1n, 2n]).map(String).join(","))')"
[[ "$got" == '12 3 2,1' ]] || fail "the specs of more.ts through the TypeScript functions printed: $got"
[[ -f "$out/base/leanfran.lock" ]] || fail "check did not write leanfran.lock"
grep -q '"hash"' "$out/base/leanfran.lock" || fail "the lock has no hash"
snapshot() {
  (cd "$1" && find . -path ./node_modules -prune -o -path ./.leanfran/typescript -prune -o -type f -print0 | sort -z | xargs -0 sha256sum)
}
before="$(snapshot "$out/base")"
(cd "$out/base" && "${lts[@]}" check --dir . >/dev/null 2>"$out/base-again.stderr")
[[ "$(grep -c 'blocks checked and generated' "$out/base-again.stderr")" == 1 ]] || fail "a second check generated again"
[[ "$(snapshot "$out/base")" == "$before" ]] || fail "a second check changed a file"

set +e
(cd "$out/base" && "${lts[@]}" check --dir . --require proved >/dev/null 2>&1)
code=$?
set -e
[[ $code -eq 1 ]] || fail "check --require proved exited with $code, expected 1"

rows="$(cd "$out/base" && "${lts[@]}" status --dir .)"
expect_rows "$rows" "$base_rows" "status"

grep -q '$s0.addOne(v0)' "$out/base/src/_lean/calc__spec.ts" || fail "the proved refines of addOne did not make succ call the TypeScript function"
grep -q '$s0.clamp(' "$out/base/src/_lean/calc__spec.ts" && fail "clamp has a requires and must not replace clampSpec"
got="$(cd "$out/base" && node --input-type=module -e 'await import("./src/calc.ts"); const s = await import("./src/_lean/calc.ts"); console.log(String(s.succTwice(1)), String(s.succ(41n)))')"
[[ "$got" == "3 42" ]] || fail "succTwice through the TypeScript addOne printed: $got"
got="$(cd "$out/base" && node --input-type=module -e 'const s = await import("./src/_lean/calc.ts"); console.log(String(s.succTwice(1)))')"
[[ "$got" == "3" ]] || fail "importing the generated module before the TypeScript module printed: $got"

got="$(cd "$out/base" && node --input-type=module -e 'const s = await import("./src/_lean/calc.ts"); const n = 2n ** 60n + 1n; console.log(s.succ(n), s.succ(2n ** 53n - 1n), s.succTwice(n), s.firstOr([n], 0n), s.firstOr([1n], n))')"
[[ "$got" == "1152921504606846978n 9007199254740992n 1152921504606846979n 1152921504606846977n 1n" ]] ||
  fail "the specifications of number functions at integers that are not safe printed: $got"

(cd "$out/base/.leanfran/typescript/workspace" && lake env "${lts[0]}" --lang typescript module generate --module-name LeanTsEmbed.calc.spec \
  --roots LeanTsEmbed.calc.spec.succTwice LeanTsEmbed.calc.spec.succ --import LeanTsCsimp --internal-only --ts-root ../ \
  --output-file "$out/base/src/internal.ts" >/dev/null) || fail "module generate --internal-only with replaced specifications failed"
got="$(cd "$out/base" && node --input-type=module -e 'const m = await import("./src/internal.ts"); console.log(...Object.values(m).flatMap((f) => [f(41n), f(2n ** 60n)]).sort())')"
[[ "$got" == "1152921504606846977n 1152921504606846978n 42n 43n" ]] || fail "the internal functions with replaced specifications printed: $got"
rm "$out/base/src/internal.ts"

scene csimp-off "$out/base"
sed -i 's/^  simp \[addOne, LeanTsEmbed.calc.spec.succ\]$/  sorry/' "$out/csimp-off/lean/Proofs/Calc.lean"
(cd "$out/csimp-off" && "${lts[@]}" sync --dir . >/dev/null 2>&1)
grep -q '$s0.' "$out/csimp-off/src/_lean/calc__spec.ts" && fail "sync after an edit of a proof kept a replaced specification"
(cd "$out/csimp-off" && "${lts[@]}" check --dir . >/dev/null 2>&1)
grep -q '$s0.addOne(' "$out/csimp-off/src/_lean/calc__spec.ts" && fail "a sorry refines still replaced the specification"
grep -q '"sorry"' "$out/csimp-off/leanfran.lock" || fail "the lock of csimp-off has no sorry"

scene stale "$out/base"
sed -i 's/  if (x > hi) return hi/  if (x >= hi) return hi/' "$out/stale/src/calc.ts"
sed -i 's/^export function clamp/\/\/ moved down by a line\nexport function clamp/' "$out/stale/src/calc.ts"
set +e
rows="$(cd "$out/stale" && "${lts[@]}" status --dir .)"
code=$?
set -e
[[ $code -eq 1 ]] || fail "status of a changed function exited with $code, expected 1"
expect_rows "$rows" "src/calc.ts:addOne [refines]: proved
src/calc.ts:clamp [in_range]: stale
src/calc.ts:clamp [refines]: stale
src/calc.ts:firstOr [refines]: proved
src/calc.ts:sumAbs [nonneg]: proved
src/calc.ts:sumTo [refines]: sorry
src/calc.ts:sumTo [returns_nat]: missing
src/calc.ts:twice [refines]: axioms" "status after a change"

scene moved "$out/base"
sed -i 's/^export function clamp/\/\/ a comment above the function\nexport function clamp/' "$out/moved/src/calc.ts"
rows="$(cd "$out/moved" && "${lts[@]}" status --dir .)"
expect_rows "$rows" "$base_rows" "status after moving a function"

scene wrong-proof "$out/base"
proofs="$out/wrong-proof/lean/Proofs/Calc.lean"
sed -i 's/^theorem firstOr.proof.refines : firstOr.obligation.refines := by$/theorem firstOr.proof.refines : True := trivial\n\ntheorem firstOr.unused : firstOr.obligation.refines := by/' "$proofs"
cat >"$out/wrong-proof/lean/Proofs/Broken.lean" <<'EOF'
import LeanTsModel.calc

theorem LeanTsModel.calc.sumTo.proof.returns_nat : LeanTsModel.calc.sumTo.obligation.returns_nat := by
  intro n
  rfl
EOF
code=0
rows="$(cd "$out/wrong-proof" && "${lts[@]}" check --dir . 2>/dev/null)" || code=$?
[[ $code -eq 1 ]] || fail "check with a failing proof exited with $code, expected 1"
expect_rows "$rows" "src/calc.ts:addOne [refines]: proved
src/calc.ts:clamp [in_range]: proved
src/calc.ts:clamp [refines]: proved
src/calc.ts:firstOr [refines]: mismatch
src/calc.ts:sumAbs [nonneg]: proved
src/calc.ts:sumTo [refines]: sorry
src/calc.ts:sumTo [returns_nat]: failed
src/calc.ts:twice [refines]: axioms" "check with a wrong statement and a failing proof"
code=0
again="$(cd "$out/wrong-proof" && "${lts[@]}" status --dir .)" || code=$?
[[ $code -eq 1 ]] || fail "status with a failed obligation exited with $code, expected 1"
[[ "$again" == "$rows" ]] || fail "status printed other states than check: $again"

scene outside "$out/base"
cat >>"$out/outside/src/calc.ts" <<'EOF'

export function loose(x: number): boolean {
  return x == 1
}

model(loose, { ensures: { nonneg: spec.nonneg } })
EOF
set +e
msg="$(cd "$out/outside" && "${lts[@]}" check --dir . 2>&1 >/dev/null)"
code=$?
set -e
[[ $code -eq 1 ]] || fail "check of a function outside the subset exited with $code, expected 1"
grep -q 'src/calc.ts:[0-9]*:[0-9]*: error: unextracted src/calc.ts:loose: == is outside the subset' <<<"$msg" || fail "no position for the untranslatable function: $msg"

scene wrong-impl "$out/base"
cat >"$out/wrong-impl/wrong.ts" <<'EOF'
import { checkModel, model, PropertyFailure } from "leanfran/verify"
import * as spec from "./src/_lean/calc.ts"

function badClamp(x: number, lo: number, _hi: number): number {
  if (x < lo) return lo
  return x
}

model(badClamp, { refines: spec.clampSpec, requires: spec.ordered })

try {
  await checkModel(badClamp)
  console.log("no counterexample")
} catch (e) {
  if (!(e instanceof PropertyFailure)) throw e
  console.log(e.message.replaceAll(/-?\d+(?=n?[,\n]|n?$)/gu, "N"))
}
EOF
got="$(cd "$out/wrong-impl" && node wrong.ts)"
want='wrong.ts:badClamp [refines]: mismatch (seed N, run R)
  input: x=N, lo=N, _hi=N
  expected: Nn, got: N'
[[ "$(sed 's/run [0-9]*)/run R)/' <<<"$got")" == "$want" ]] || fail "checkModel of a wrong implementation printed: $got"
[[ "$(cd "$out/wrong-impl" && LEANFRAN_SEED=1 node wrong.ts)" == "$got" ]] || fail "the default seed is not 1"

scene strings "$out/base"
cat >"$out/strings/src/strings.ts" <<'EOF'
import { lean, type LeanBlock } from "leanfran"
import { model } from "leanfran/verify"
import * as strings from "./_lean/strings.ts"

export const stringsBlock: LeanBlock = lean(
  "strings",
  String.raw`
def characters (s : String) : Int := s.length

def units (s : String) : Int := (s.toList.map fun c => if c.toNat ≥ 0x10000 then (2 : Int) else 1).sum

def before (s t : String) : Bool := s < t

def isHalf (s : String) : Bool := s == "\uFFFD"
`,
)

export function characters(s: string): number {
  return s.length
}

export function units(s: string): number {
  return s.length
}

export function before(s: string, t: string): boolean {
  return s < t
}

export function isHalf(s: string): boolean {
  return s === "\ud83d"
}

export function halfCase(s: string): boolean {
  switch (s) {
    case "\ud83d":
      return true
    default:
      return false
  }
}

export function halves(s: string): boolean {
  return s === `\ud83d${s}`
}

model(characters, { refines: strings.characters })
model(units, { refines: strings.units })
model(before, { refines: strings.before })
model(isHalf, { refines: strings.isHalf })
model(halfCase, { refines: strings.isHalf })
model(halves, { refines: strings.isHalf })
EOF
cat >"$out/strings/lean/Proofs/Strings.lean" <<'EOF'
import LeanTsModel.strings

namespace LeanTsModel.strings

theorem units.proof.refines : units.obligation.refines := by
  intro s
  simp [units, Ts.strLength, LeanTsEmbed.strings.strings.units, Id.run]
  rfl

end LeanTsModel.strings
EOF
set +e
rows="$(cd "$out/strings" && "${lts[@]}" check --dir . 2>"$out/strings.stderr" | grep '^src/strings.ts:')"
set -e
want='src/strings.ts:before [refines]: missing
src/strings.ts:characters [refines]: missing
src/strings.ts:halfCase [refines]: unextracted
src/strings.ts:halves [refines]: unextracted
src/strings.ts:isHalf [refines]: unextracted
src/strings.ts:units [refines]: proved'
diff <(printf '%s\n' "$want") <(printf '%s\n' "$rows") || fail "unexpected states of strings.ts: $(cat "$out/strings.stderr")"
for name in halfCase halves isHalf; do
  grep -q "src/strings.ts:[0-9]*:[0-9]*: error: unextracted src/strings.ts:$name: a string with a lone surrogate is no Lean String" "$out/strings.stderr" || fail "no reason for $name: $(cat "$out/strings.stderr")"
done
cat >"$out/strings/wrong.ts" <<'EOF'
import { checkModel, PropertyFailure } from "leanfran/verify"
import { before, characters, units } from "./src/strings.ts"

await checkModel(units)
for (const f of [characters, before])
  try {
    await checkModel(f)
    console.log("no counterexample")
  } catch (e) {
    if (!(e instanceof PropertyFailure)) throw e
    console.log(e.message.split("\n")[0]?.replace(/run \d+/u, "run R"))
  }
EOF
got="$(cd "$out/strings" && node wrong.ts)"
[[ "$got" == 'src/strings.ts:characters [refines]: mismatch (seed 1, run R)
src/strings.ts:before [refines]: mismatch (seed 1, run R)' ]] || fail "checkModel of functions of UTF-16 code units printed: $got"

rm -rf "${out:?}/values"
mkdir -p "$out/values/node_modules"
ln -sfn ../../../.. "$out/values/node_modules/leanfran"
echo '{ "name": "values", "private": true, "type": "module" }' >"$out/values/package.json"
node "$root/test/verify/values.mjs" generate "$out/values"
(cd "$out/values" && "${lts[@]}" check --dir . >check.stdout 2>check.stderr) && fail "check of functions outside the subset exited with 0"
diff <(node "$root/test/verify/values.mjs" refused "$out/values" | sort) \
  <(sed -n 's|^.*error: unextracted src/values.ts:||p' "$out/values/check.stderr" | sort) || fail "unexpected functions without a model in values.ts: $(tail -20 "$out/values/check.stderr")"
node "$root/test/verify/values.mjs" lean "$out/values"
(cd "$out/values/.leanfran/typescript/workspace" && lake env lean Values.lean >"$out/values/lean.out" 2>&1) || fail "the models of values.ts did not run: $(grep error "$out/values/lean.out" | head)"
node "$root/test/verify/values.mjs" compare "$out/values" "$out/values/lean.out" || fail "the models of values.ts differ from JavaScript"

rm -rf "${out:?}/schemas"
mkdir -p "$out/schemas/node_modules/@valibot"
for name in leanfran zod valibot arktype @valibot/to-json-schema; do
  target="node_modules/$name"
  [[ "$name" == leanfran ]] && target="."
  ln -sfn "$root/$target" "$out/schemas/node_modules/$name"
done
echo '{ "name": "schemas", "private": true, "type": "module" }' >"$out/schemas/package.json"
node "$root/test/verify/schemas.mjs" generate "$out/schemas"
(cd "$out/schemas" && "${lts[@]}" sync --dir . >sync.out 2>&1) || fail "sync of the models of zod, valibot and arktype: $(grep -A6 error "$out/schemas/sync.out")"
node "$root/test/verify/schemas.mjs" compare "$out/schemas" || fail "a condition of Lean differs from the validator of its model"
for name in zod valibot arktype; do
  grep -A2 -E '^structure (Mmin2|Mmax1) ' "$out/schemas/.leanfran/typescript/workspace/LeanTsModels/$name.lean" | sed -n 's/^  x_[a-z_]* : //p' | sort
done >"$out/schemas/lengths"
diff - "$out/schemas/lengths" <<'EOF' || fail "unexpected conditions for the length of a string"
2 ≤ x.length
x.length ≤ 1
2 ≤ x.length
x.length ≤ 1
2 ≤ x.length
x.length ≤ 1
EOF
refused_model() {
  printf 'import { lean } from "leanfran"\nimport * as z from "zod"\nimport { toStandardJsonSchema } from "@valibot/to-json-schema"\nimport * as v from "valibot"\nimport { type } from "arktype"\nexport const M = %s\nexport const block = lean("zod", `def same (m : M) : M := m`, { models: { M } })\n' "$1" >"$out/schemas/src/zod.ts"
  local printed
  printed="$(cd "$out/schemas" && "${lts[@]}" sync --dir . 2>&1 >/dev/null)" && fail "sync of a model of $1 exited with 0"
  grep -qF "$2" <<<"$printed" || fail "sync of a model of $1 printed: $printed"
}
refused_model 'z.object({ x: z.number().int().nullish() })' 'the model M.x: the property takes null and undefined'
refused_model 'z.object({ x: z.array(z.string().optional()) })' 'the model M takes undefined at x.0, which its JSON Schema does not have'
length_refused='the validator of the model M does not count the characters of x for maxLength, and leanfran cannot do it'
refused_model 'toStandardJsonSchema(v.object({ x: v.pipe(v.string(), v.regex(/^.+$/), v.maxLength(3)) }))' "$length_refused next to pattern; use a validator that counts characters (zod), or leave out maxLength"
refused_model 'type({ x: "string.email <= 6" })' "$length_refused next to pattern"
refused_model 'type({ x: type("string <= 3").narrow((s) => s !== "a") })' "$length_refused for a schema with a check or a transformation"
refused_model 'toStandardJsonSchema(v.object({ x: v.pipe(v.string(), v.transform((s) => s.trim()), v.string(), v.maxLength(3)) }))' "$length_refused for a schema with a check or a transformation"

scene edges "$out/base"
cat >"$out/edges/src/edges.ts" <<'EOF'
import { lean, type LeanBlock } from "leanfran"
import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as edges from "./_lean/edges.ts"

export const edgesBlock: LeanBlock = lean(
  "edges",
  String.raw`
def lastDigit (x : Int) : Int := (x * x).tmod 10

def zero (_x _y : Int) : Int := 0

def same (x : Int) : Int := x

def size (xs : List Int) : Int := xs.length

def quotient (a b : Int) : Int := if b = 0 then 0 else a.fdiv b

def wide (n : Nat) : Int := n

def small (x : Int) : Bool := -1000 ≤ x && x ≤ 1000
`,
)

export function lastDigit(x: number): number {
  return (x * x) % 10
}

export function smallDigit(x: number): number {
  return (x * x) % 10
}

export function equal(x: number, y: number): number {
  return x === y ? 1 : 0
}

export function most(x: number): number {
  return x === 9007199254740991 ? 0 : x
}

export function distinct(xs: number[]): number {
  return new Set(xs).size
}

export function quotient(a: number, b: number): number {
  return Math.floor(a / b)
}

export function reversed(xs: number[]): number {
  return xs.splice(0).length
}

export function wide(n: Nat): bigint {
  return BigInt.asIntN(64, n)
}

export function rounded(n: bigint): bigint {
  return BigInt(Number(n))
}

model(lastDigit, { refines: edges.lastDigit })
model(smallDigit, { refines: edges.lastDigit, requires: edges.small })
model(equal, { refines: edges.zero })
model(most, { refines: edges.same })
model(distinct, { refines: edges.size })
model(quotient, { refines: edges.quotient })
model(reversed, { refines: edges.size })
model(wide, { refines: edges.wide })
model(rounded, { refines: edges.same })
EOF
cat >"$out/edges/lean/Proofs/Edges.lean" <<'EOF'
import LeanTsModel.edges

namespace LeanTsModel.edges

theorem smallDigit.proof.refines : smallDigit.obligation.refines := by
  intro x _ h
  simp only [LeanTsEmbed.edges.edges.small, Bool.and_eq_true, decide_eq_true_eq] at h
  have hx : Ts.Safe (x * x) := by
    rw [Ts.safe_iff]
    have h1 : 0 ≤ (1000 - x) * (1000 + x) := Int.mul_nonneg (by omega) (by omega)
    have h2 : (1000 - x) * (1000 + x) = 1000000 - x * x := by
      rw [Int.sub_mul, Int.mul_add, Int.mul_add, Int.mul_comm x 1000]; omega
    have h3 : 0 ≤ x * x := by
      rcases Int.le_total 0 x with hx | hx
      · exact Int.mul_nonneg hx hx
      · have := Int.mul_nonneg (Int.neg_nonneg.mpr hx) (Int.neg_nonneg.mpr hx)
        rwa [Int.neg_mul_neg] at this
    omega
  simp [smallDigit, Ts.safe_ok hx, Ts.rem, LeanTsEmbed.edges.edges.lastDigit]
  rfl

end LeanTsModel.edges
EOF
set +e
rows="$(cd "$out/edges" && "${lts[@]}" check --dir . 2>"$out/edges.stderr" | grep '^src/edges.ts:')"
set -e
want='src/edges.ts:distinct [refines]: unextracted
src/edges.ts:equal [refines]: missing
src/edges.ts:lastDigit [refines]: missing
src/edges.ts:most [refines]: missing
src/edges.ts:quotient [refines]: missing
src/edges.ts:reversed [refines]: unextracted
src/edges.ts:rounded [refines]: missing
src/edges.ts:smallDigit [refines]: proved
src/edges.ts:wide [refines]: unextracted'
diff <(printf '%s\n' "$want") <(printf '%s\n' "$rows") || fail "unexpected states of edges.ts: $(cat "$out/edges.stderr")"
cat >"$out/edges/wrong.ts" <<'EOF'
import { checkModel, PropertyFailure } from "leanfran/verify"
import * as edges from "./src/edges.ts"

const { distinct, equal, lastDigit, most, quotient, reversed, rounded, smallDigit, wide } = edges
for (const f of [lastDigit, smallDigit, equal, most, distinct, quotient, reversed, wide, rounded])
  try {
    await checkModel(f)
    console.log(`${f.name}: no counterexample`)
  } catch (e) {
    if (!(e instanceof PropertyFailure)) throw e
    console.log(e.message.split("\n")[0]?.replace(/run \d+/u, "run R"))
  }
EOF
got="$(cd "$out/edges" && node wrong.ts)"
[[ "$got" == 'src/edges.ts:lastDigit [refines]: mismatch (seed 1, run R)
smallDigit: no counterexample
src/edges.ts:equal [refines]: mismatch (seed 1, run R)
src/edges.ts:most [refines]: mismatch (seed 1, run R)
src/edges.ts:distinct [refines]: mismatch (seed 1, run R)
src/edges.ts:quotient [refines]: mismatch (seed 1, run R)
reversed: no counterexample
src/edges.ts:wide [refines]: mismatch (seed 1, run R)
src/edges.ts:rounded [refines]: mismatch (seed 1, run R)' ]] || fail "checkModel of functions that differ at a boundary printed: $got"

scene wrong-proved "$out/base"
sed -i 's/^  return x + 1$/  return x > 100 ? x + 2 : x + 1/' "$out/wrong-proved/src/calc.ts"
cat >"$out/wrong-proved/wrong.ts" <<'EOF'
import { checkModel, independentSpec, model } from "leanfran/verify"
import { addOne } from "./src/calc.ts"
import * as spec from "./src/_lean/calc.ts"

const addTwo = (x: number): number => x + 2

model(addTwo, { refines: spec.succTwice })

console.log(String(spec.succ(101)), String(spec.succTwice(101)))
console.log(String(independentSpec(spec.succ)(101)), String(independentSpec(spec.succTwice)(101)))
for (const fn of [addOne, addTwo])
  console.log(
    await checkModel(fn).then(
      () => `${fn.name} passed`,
      (e: unknown) => String(e).replace(/run \d+/u, "run R"),
    ),
  )
EOF
got="$(cd "$out/wrong-proved" && node wrong.ts)"
want='103 105
102 103
PropertyFailure: src/calc.ts:addOne [refines]: mismatch (seed 1, run R)
  input: x=101
  expected: 102n, got: 103
addTwo passed'
[[ "$got" == "$want" ]] || fail "checkModel of a function changed after its proof printed: $got"

scene top-level "$out/base"
for name in calc:addOne orders:hasNote; do
  sed -i '1i import { checkModel } from "leanfran/verify"' "$out/top-level/src/${name%:*}.ts"
  printf '\nawait checkModel(%s)\n' "${name#*:}" >>"$out/top-level/src/${name%:*}.ts"
  (cd "$out/top-level" && node "src/${name%:*}.ts" >"${name%:*}.out" 2>&1 || echo "exit $?" >>"${name%:*}.out") &
done
wait
grep -q "^TypeError: leanfran: the check of hasNote waits for .*, which is still loading after 10 seconds; " "$out/top-level/orders.out" &&
  grep -Fxq 'exit 1' "$out/top-level/orders.out" ||
  fail "checkModel at the top level of orders.ts: $(cat "$out/top-level/orders.out")"
if [[ -s "$out/top-level/calc.out" ]]; then
  grep -q "^TypeError: leanfran: the check of addOne waits for .*, which is still loading after 10 seconds; " "$out/top-level/calc.out" &&
    grep -Fxq 'exit 1' "$out/top-level/calc.out" ||
    fail "checkModel at the top level of calc.ts: $(cat "$out/top-level/calc.out")"
fi

scene copies "$out/base"
sed -i '0,/^def succTwice/s//def ten : Int := succ 9\n\ndef applied (b : Bool) (x : Int) : Int := (if b then succ else double) x\n\nstructure Pos where\n  x : Int\n  h : 0 ≤ succ x\n\ndef posX (p : Pos) : Int := p.x\n\ndef succTwice/' "$out/copies/src/calc.ts"
cat >"$out/copies/src/use.ts" <<'EOF'
import { lean, type LeanBlock } from "leanfran"
import * as use from "./_lean/use.ts"

export { use }

export const useBlock: LeanBlock = lean(
  "use",
  String.raw`
def viaUse (x : Int) : Int := succ x + 1
`,
  { uses: ["./calc.ts:spec"] },
)
EOF
(cd "$out/copies" && "${lts[@]}" check --dir . >/dev/null 2>&1) || fail "check of copies failed"
sed -i 's/^  return x + 1$/  return x + 50/' "$out/copies/src/calc.ts"
cat >"$out/copies/copies.ts" <<'EOF'
import { leanSpecOf } from "leanfran/runtime"
import { use } from "./src/use.ts"
import * as spec from "./src/_lean/calc.ts"

const { ten, applied, posX } = spec
const value = (f: (...args: never[]) => unknown, args: readonly unknown[]): string => {
  try {
    return String(Reflect.apply(f, undefined, args))
  } catch (e) {
    return e instanceof Error ? e.name : "failed"
  }
}
for (const [f, args] of [
  [ten, []],
  [applied, [true, 5n]],
  [posX, [{ x: -2n }]],
  [use.viaUse, [1n]],
] as const)
  console.log(f.name, value(f, args), value(leanSpecOf(f), args))
EOF
got="$(cd "$out/copies" && node copies.ts)"
want='ten 59 10
applied 55 6
posX LeanValidationError LeanValidationError
viaUse 52 3'
[[ "$got" == "$want" ]] || fail "the functions that call a replaced specification printed: $got"

printf 'test/verify: ok\n'
