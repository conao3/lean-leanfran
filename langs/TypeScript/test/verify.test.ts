import { afterEach, describe, expect, test, vi } from "vite-plus/test"
import * as calc from "./verify/app/src/calc.ts"
import * as more from "./verify/app/src/more.ts"
import * as orders from "./verify/app/src/orders.ts"
import type { Point } from "./verify/app/src/_lean/more.ts"
import * as spec from "./verify/app/src/_lean/calc.ts"
import type { Nat } from "../src/schema/index.ts"
import { blockRegistry, leanName, leanSpec } from "../src/runtime/block.ts"
import {
  checkModel,
  checkModule,
  independentSpec,
  model,
  PropertyFailure,
} from "../src/verify/index.ts"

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

function unchecked(n: number): number {
  return n
}

model(unchecked, {})

let unsafeCalls = 0
let unsafeLimit = 0

function sometimesUnsafe(n: number): number {
  return ++unsafeCalls <= unsafeLimit ? Number.MAX_SAFE_INTEGER + 1 : n + 1
}

model(sometimesUnsafe, { refines: spec.succ })

let firstFailure = 0

function late(x: number, lo: number, hi: number): number {
  calls++
  if (firstFailure === 0 && calls > 20 && x > hi) firstFailure = calls
  return firstFailure === 0 ? Math.max(lo, Math.min(hi, x)) : hi + 1
}

model(late, { refines: spec.clampSpec, requires: spec.ordered })

function ordered(x: number, lo: number, hi: number): number {
  calls++
  return Math.max(lo, Math.min(hi, x))
}

model(ordered, { refines: spec.clampSpec, requires: spec.ordered })

function never(x: number, lo: number, hi: number): number {
  return Math.max(lo, hi, x)
}

model(never, {
  refines: spec.clampSpec,
  requires: leanName(() => false, "LeanTsEmbed.calc.spec.never"),
})

function over(x: number): number {
  return x > 100 ? x + 2 : x + 1
}

model(over, { refines: spec.succ })

const even = leanName((x: bigint | number) => BigInt(x) % 2n === 0n, "LeanTsEmbed.calc.spec.even")

function overEven(x: number): number {
  return over(x)
}

model(overEven, { refines: spec.succ, requires: even })

function overThirds(x: Nat): bigint {
  return x > 10n ** 12n ? x : x + 1n
}

model(overThirds, {
  refines: spec.succ,
  requires: leanName((x: bigint | number) => BigInt(x) % 3n === 0n, "LeanTsEmbed.calc.spec.third"),
})

function throwsEven(x: number): number {
  if (x < -100) throw new RangeError("too small")
  return x + 1
}

model(throwsEven, { refines: spec.succ, requires: even })

function notes(xs: readonly number[], s: string, b: boolean): number {
  return xs.length > 2 && Array.from(s).length > 1 && b ? -1 : 0
}

model(notes, {
  requires: leanName(
    (xs: readonly number[]) => xs.length % 2 === 0,
    "LeanTsEmbed.calc.spec.evenLength",
  ),
  ensures: {
    nonneg: leanName(
      (_xs: readonly number[], _s: string, _b: boolean, r: number) => r >= 0,
      "LeanTsEmbed.calc.spec.notesNonneg",
    ),
  },
})

function moved(p: Point, xs: readonly [number, number]): bigint {
  return p.x > 20n && xs[1] > 5 ? p.x : 0n
}

model(moved, {
  ensures: {
    nonneg: leanName(
      (_p: Point, _xs: readonly number[], r: bigint) => r === 0n,
      "LeanTsEmbed.more.more.zero",
    ),
  },
})

function twoLabels(x: number): number {
  return x > 100 ? -x : x > 10 ? -1 : 0
}

model(twoLabels, {
  ensures: {
    small: leanName((_x: number, r: number) => r > -50, "LeanTsEmbed.calc.spec.small"),
    nonneg: leanName((_x: number, r: number) => r >= 0, "LeanTsEmbed.calc.spec.nonnegative"),
  },
})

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

  test("checkModule reports multiple counterexamples", async () => {
    await expect(checkModule({ overEven, throwsEven })).rejects.toThrow(
      /overEven \[refines\]: mismatch[^]*throwsEven \[refines\]: mismatch/u,
    )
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

  test.each<[Parameters<typeof checkModel>[0], Parameters<typeof checkModel>[1], string]>([
    [over, {}, "x=101\n  expected: 102n, got: 103"],
    [overEven, {}, "x=102\n  expected: 103n, got: 104"],
    [overThirds, {}, "x=1000000000002n\n  expected: 1000000000003n, got: 1000000000002n"],
    [throwsEven, {}, "x=-102\n  expected: -101n, got: failed: RangeError: too small"],
    [over, { range: { min: 500n, max: 9000n } }, "x=500\n  expected: 501n, got: 502"],
    [notes, {}, 'xs=[0, 0, 0, 0], s="aa", b=true\n  result: -1'],
    [moved, {}, "p={ x: 21n, y: 0n }, xs=[0, 6]\n  result: 21n"],
    [twoLabels, {}, "x=101\n  result: -101"],
  ])("the input is the smallest one found (%o, %o)", async (fn, options, want) => {
    const failure = async (): Promise<string> =>
      String(await checkModel(fn, { numRuns: 2000, ...options }).catch((e: unknown) => e))
    const message = await failure()
    expect(message).toContain(`\n  input: ${want}`)
    expect(await failure()).toBe(message)
  })

  test("a broken postcondition names its label", async () => {
    const err: unknown = await checkModel(badSum).catch((e: unknown) => e)
    expect(String(err)).toMatch(
      /^PropertyFailure: test\/verify\.test\.ts:badSum \[nonneg\]: nonneg does not hold \(seed 1, run \d+\)\n {2}input: xs=\[.*\]\n {2}result: -\d+$/u,
    )
  })

  test("a function that raises fails with the error as its result", async () => {
    const err: unknown = await checkModel(raises).catch((e: unknown) => e)
    expect(String(err)).toMatch(
      /^PropertyFailure: test\/verify\.test\.ts:raises \[refines\]: mismatch \(seed 1, run 0\)\n {2}input: n=-?\d+\n {2}expected: -?\d+n, got: failed: RangeError: no$/u,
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
    await checkModel(counted, { range: { min: -1000n, max: 1000n } })
    expect(calls).toBe(200)
  })

  test.each([
    ["LEANFRAN_RUNS", "many"],
    ["LEANFRAN_RUNS", "-1"],
    ["LEANFRAN_RUNS", "+5"],
    ["LEANFRAN_RUNS", " 5"],
    ["LEANFRAN_RUNS", "0"],
    ["LEANFRAN_RUNS", "2147483648"],
    ["LEANFRAN_SEED", "0x1"],
    ["LEANFRAN_SEED", "-1"],
    ["LEANFRAN_SEED", "9223372036854775808"],
  ])("%s=%s is not a number of the range", async (variable, value) => {
    vi.stubEnv(variable, value)
    const range = variable === "LEANFRAN_RUNS" ? "1 and 2147483647" : "0 and 9223372036854775807"
    await expect(checkModel(counted)).rejects.toThrow(
      `leanfran: ${variable} must be a decimal number between ${range} (got "${value}")`,
    )
  })

  test("numRuns and seed have the ranges of the variables", async () => {
    await expect(checkModel(counted, { numRuns: 0 })).rejects.toThrow(
      "leanfran: numRuns must be a decimal number between 1 and 2147483647 (got 0)",
    )
    await expect(checkModel(counted, { seed: -1 })).rejects.toThrow(
      "leanfran: seed must be a decimal number between 0 and 9223372036854775807 (got -1)",
    )
    vi.stubEnv("LEANFRAN_SEED", "9223372036854775807")
    vi.stubEnv("LEANFRAN_RUNS", "007")
    await expect(checkModel(raises)).rejects.toThrow("(seed 9223372036854775807, run 0)")
  })

  test("the run counts the inputs that satisfy requires", async () => {
    calls = 0
    firstFailure = 0
    const reached = vi.fn(() => true)
    const message = String(
      await checkModel(late, { sometimes: { reached } }).catch((e: unknown) => e),
    )
    expect(reached).toHaveBeenCalledTimes(firstFailure - 1)
    expect(firstFailure).toBeGreaterThan(20)
    expect(message).toContain(`(seed 1, run ${firstFailure - 1})`)
    calls = 0
    await checkModel(ordered, { numRuns: 50 })
    expect(calls).toBe(50)
  })

  test("a model needs a comparison or a reachability predicate", async () => {
    await expect(checkModel(unchecked)).rejects.toThrow(
      "unchecked needs refines, ensures or sometimes",
    )
    await checkModel(unchecked, { numRuns: 2, sometimes: { same: (n, result) => n === result } })
  })

  test("sometimes checks each accepted input and reports the first missing label", async () => {
    const valid = vi.fn((n: number, result: number) => result === n + 1)
    await expect(
      checkModel(counted, { numRuns: 5, seed: 7, sometimes: { valid, missing: () => false } }),
    ).rejects.toThrow(
      "test/verify.test.ts:counted [missing]: sometimes predicate was not reached in 5 inputs (seed 7)",
    )
    expect(valid).toHaveBeenCalledTimes(5)
  })

  test("sometimes reports a predicate exception on the original input", async () => {
    const broken = vi.fn(() => {
      throw new RangeError("broken")
    })
    await expect(
      checkModel(counted, { numRuns: 3, seed: 7, sometimes: { broken } }),
    ).rejects.toThrow(
      /counted \[broken\]: the sometimes predicate failed \(seed 7, run 0\)\n  input: n=-?\d+\n  error: RangeError: broken/u,
    )
    expect(broken).toHaveBeenCalledTimes(1)
  })

  test("one run allows 100 discards and fails on the next discard", async () => {
    const accepted = vi.fn(() => true)
    unsafeCalls = 0
    unsafeLimit = 100
    await checkModel(sometimesUnsafe, { numRuns: 1, sometimes: { accepted } })
    expect(unsafeCalls).toBe(101)
    expect(accepted).toHaveBeenCalledTimes(1)
    unsafeCalls = 0
    unsafeLimit = 101
    await expect(checkModel(sometimesUnsafe, { numRuns: 1 })).rejects.toThrow(
      "only 0 of 1 inputs passed requires and returned no unsafe integers",
    )
    expect(unsafeCalls).toBe(101)
  })

  test("too few inputs satisfy requires", async () => {
    await expect(checkModel(never, { numRuns: 3 })).rejects.toThrow(
      "test/verify.test.ts:never: only 0 of 3 inputs satisfied requires (seed 1)",
    )
  })

  test("a specification must come from a lean(...) block", async () => {
    await expect(checkModel(identity)).rejects.toThrow(/not a function of a lean/u)
  })

  test("a function without model(...) is rejected", async () => {
    await expect(checkModel((x: number) => x)).rejects.toThrow(/has no model/u)
  })
})

describe("independentSpec", () => {
  test("retains the generated function's signature and behavior", () => {
    expect(independentSpec(spec.succ)(41n)).toBe(42n)
    expect(() => independentSpec(calc.addOne)).toThrow(TypeError)
  })

  test("uses the Lean body when the public entry has a replacement", () => {
    const publicEntry = leanName(() => {
      throw new Error("production replacement")
    }, "LeanTsEmbed.calc.spec.succ")
    const wrapper = leanSpec(publicEntry, () => spec.succ(41n))
    expect(() => wrapper()).toThrow("production replacement")
    expect(independentSpec(wrapper)()).toBe(42n)
    expect(independentSpec(spec.firstOr)([42n], 0n)).toBe(42n)
  })

  test("rejects mismatched generated block metadata", () => {
    const entries = blockRegistry().blocks.get("spec")
    const index = entries?.findIndex(({ module }) => module === "src/calc.ts") ?? -1
    const entry = entries?.[index]
    if (entries === undefined || entry === undefined) throw new Error("missing calc fixture")
    entries[index] = { ...entry, fnv: "stale-calc" }
    try {
      expect(() => independentSpec(spec.succ)).toThrow(/out of date.*leanfran.*sync/u)
    } finally {
      entries[index] = entry
    }
  })
})
