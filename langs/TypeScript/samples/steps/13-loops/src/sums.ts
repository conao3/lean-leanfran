import { lean, type LeanBlock } from "leanfran"
import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as spec from "./_lean/sums.ts"

export const block: LeanBlock = lean(
  "spec",
  String.raw`
def square (n : Nat) : Nat := n * n

def nonneg (_xs : List Int) (r : Int) : Bool := 0 ≤ r
`,
)

export function sumOdd(n: Nat): Nat {
  let total = 0n
  for (let i = 0n; i < n; i++) total += 2n * i + 1n
  return total
}

model(sumOdd, { refines: spec.square })

export function sumAbs(xs: readonly bigint[]): bigint {
  let total = 0n
  for (const x of xs) total += x < 0n ? -x : x
  return total
}

model(sumAbs, { ensures: { nonneg: spec.nonneg } })
