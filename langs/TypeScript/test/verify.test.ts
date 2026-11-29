import { afterEach, describe, expect, test, vi } from "vite-plus/test"
import * as calc from "./verify/app/src/calc.ts"
import * as more from "./verify/app/src/more.ts"
import * as orders from "./verify/app/src/orders.ts"
import * as spec from "./verify/app/src/_lean/calc.ts"
import { checkModel, checkModule, model, PropertyFailure } from "../src/verify/index.ts"

function badClamp(x: number, lo: number, _hi: number): number {
  return Math.max(lo, x)
}

model(badClamp, { refines: spec.clampSpec, requires: spec.ordered })

function badSum(xs: readonly number[]): number {
  let total = 0
  for (const x of xs) total += x
  return total
}

model(badSum, { ensures: { nonneg: spec.nonneg } })

function raises(n: number): number {
  if (n === n) throw new RangeError("no")
  return n
}

model(raises, { refines: spec.succ })

let calls = 0

function counted(n: number): number {
  calls++
  return n + 1
}

model(counted, { refines: spec.succ })

function identity(x: number): number {
  return x
}

model(identity, { refines: (x: number) => x })

afterEach(() => {
  vi.unstubAllEnvs()
})

describe("checkModel", () => {
  test("the fixture functions agree with their specifications", async () => {
    await checkModel(calc.clamp)
    await checkModel(calc.firstOr)
    await checkModel(calc.sumAbs)
    await checkModel(calc.twice)
    await checkModel(calc.sumTo, { range: { min: 0n, max: 200n }, numRuns: 50 })
  })

  test("checkModule runs every model function of a module", async () => {
    await checkModule(calc, { range: { min: -300n, max: 300n }, numRuns: 30 })
    await checkModule(more, { range: { min: -300n, max: 300n }, numRuns: 100 })
    await checkModule(orders, { range: { min: -2000n, max: 2000n }, numRuns: 100 })
  })

  test("a wrong implementation fails with a counterexample", async () => {
    const err: unknown = await checkModel(badClamp).catch((e: unknown) => e)
    expect(err).toBeInstanceOf(PropertyFailure)
    const message = String(err)
    expect(message).toMatch(
      /^PropertyFailure: test\/verify\.test\.ts:badClamp \[refines\]: mismatch \(seed 1, run \d+\)\n {2}input: x=-?\d+, lo=-?\d+, _hi=-?\d+\n {2}expected: -?\d+n, got: -?\d+$/u,
    )
    expect(String(await checkModel(badClamp, { seed: 1 }).catch((e: unknown) => e))).toBe(message)
  })

  test("a broken postcondition names its label", async () => {
    const err: unknown = await checkModel(badSum).catch((e: unknown) => e)
    expect(String(err)).toMatch(
      /^PropertyFailure: test\/verify\.test\.ts:badSum \[nonneg\]: LeanTsEmbed\.calc\.spec\.nonneg does not hold \(seed 1, run \d+\)\n {2}input: xs=\[.*\]\n {2}result: -\d+$/u,
    )
  })

  test("a function that raises fails with the error as its result", async () => {
    const err: unknown = await checkModel(raises).catch((e: unknown) => e)
    expect(String(err)).toMatch(
      /^PropertyFailure: test\/verify\.test\.ts:raises \[refines\]: mismatch \(seed 1, run 0\)\n {2}input: n=-?\d+\n {2}expected: -?\d+n, got: RangeError: no$/u,
    )
  })

  test("LEANFRAN_RUNS and LEANFRAN_SEED are the defaults of numRuns and seed", async () => {
    vi.stubEnv("LEANFRAN_SEED", "7")
    expect(String(await checkModel(badClamp).catch((e: unknown) => e))).toContain("(seed 7, run ")
    expect(String(await checkModel(badClamp, { seed: 2 }).catch((e: unknown) => e))).toContain(
      "(seed 2, run ",
    )
    vi.stubEnv("LEANFRAN_SEED", "")
    vi.stubEnv("LEANFRAN_RUNS", "3")
    calls = 0
    await checkModel(counted)
    expect(calls).toBe(3)
    calls = 0
    await checkModel(counted, { numRuns: 5 })
    expect(calls).toBe(5)
    vi.stubEnv("LEANFRAN_RUNS", "")
    calls = 0
    await checkModel(counted)
    expect(calls).toBe(200)
  })

  test.each([
    ["LEANFRAN_RUNS", "many"],
    ["LEANFRAN_RUNS", "-1"],
    ["LEANFRAN_SEED", "0x1"],
  ])("%s=%s is not a decimal number", async (variable, value) => {
    vi.stubEnv(variable, value)
    await expect(checkModel(counted)).rejects.toThrow(
      `leanfran: ${variable} must be a decimal number (got "${value}")`,
    )
  })

  test("the number of runs is positive", async () => {
    vi.stubEnv("LEANFRAN_RUNS", "0")
    await expect(checkModel(counted)).rejects.toThrow(/must be a positive integer \(got 0\)/u)
  })

  test("a specification must come from a lean(...) block", async () => {
    await expect(checkModel(identity)).rejects.toThrow(/not a function of a lean/u)
  })

  test("a function without model(...) is rejected", async () => {
    await expect(checkModel((x: number) => x)).rejects.toThrow(/has no model/u)
  })
})
