import { lean, type LeanBlock } from "leanfran"
import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as spec from "./_lean/calc.ts"

export const specBlock: LeanBlock = lean(
  "spec",
  String.raw`
def clampSpec (x lo hi : Int) : Int := max lo (min hi x)

def ordered (_x lo hi : Int) : Bool := lo ≤ hi

def inRange (_x lo hi : Int) (r : Int) : Bool := lo ≤ r && r ≤ hi

def firstOr (xs : List Int) (d : Int) : Int := xs.headD d

def sumTo (n : Nat) : Nat := n * (n + 1) / 2

def nonneg (_xs : List Int) (r : Int) : Bool := 0 ≤ r

def double (x : Int) : Int := 2 * x

def succ (x : Int) : Int := x + 1

def succTwice (x : Int) : Int := succ (succ x)
`,
)

export function clamp(x: number, lo: number, hi: number): number {
  if (x < lo) return lo
  if (x > hi) return hi
  return x
}

model(clamp, {
  refines: spec.clampSpec,
  requires: spec.ordered,
  ensures: { in_range: spec.inRange },
})

export function firstOr(xs: readonly number[], d: number): number {
  return xs[0] ?? d
}

model(firstOr, { refines: spec.firstOr })

export function sumTo(n: Nat): Nat {
  let total = 0n
  for (let i = 0n; i <= n; i++) total += i
  return total
}

model(sumTo, { refines: spec.sumTo })

export function sumAbs(xs: readonly bigint[]): bigint {
  let total = 0n
  for (const x of xs) total += x < 0n ? -x : x
  return total
}

model(sumAbs, { ensures: { nonneg: spec.nonneg } })

export const twice = (x: number): number => x + x

model(twice, { refines: spec.double })

export function addOne(x: number): number {
  return x + 1
}

model(addOne, { refines: spec.succ })
