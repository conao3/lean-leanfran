import { afterEach, describe, expect, test, vi } from "vite-plus/test"
import { leanName } from "../src/runtime/block.ts"
import { PropertyFailure } from "../src/verify/index.ts"
import {
  checkOracle,
  defineOracle,
  equalValues,
  formatCommands,
  OracleFailure,
  type OracleDriver,
  type OracleLaw,
  type OracleOptions,
} from "../src/oracle/index.ts"
import "./verify/app/src/calc.ts"
import { checkInventory } from "../samples/inventory/src/oracle.ts"

type Options = OracleOptions<number, number, number, number, { state: number }>
type Driver = OracleDriver<number, number, { state: number }>

function modelFunction<F extends (...args: never[]) => unknown>(name: string, fn: F): F {
  return leanName(fn, `LeanTsEmbed.calc.spec.${name}`)
}

const model: Options["model"] = {
  init: modelFunction("oracleInit", () => 0),
  step: modelFunction("oracleStep", (state: number, command: number) => {
    const next = state + command
    return [next, next] as const
  }),
  precondition: modelFunction(
    "oraclePrecondition",
    (state: number, command: number) => state + command >= 0,
  ),
  invariant: modelFunction("oracleInvariant", (state: number) => state >= 0),
}

const driver: Driver = {
  setup: () => ({ state: 0 }),
  execute(fixture, command) {
    fixture.state += command
    return fixture.state
  },
}

function law(
  id: string,
  check: OracleLaw<number, number, number>["check"],
): OracleLaw<number, number, number> {
  return {
    id,
    statement: "State follows the commands.",
    authority: "fixture",
    limits: "step observations",
    check,
  }
}

const total = law("total", ({ expected, actual }) =>
  expected === actual
    ? undefined
    : { checkpoint: "step-total", message: "mismatch", expected, actual },
)

function oracle(options: Partial<Options> = {}): Options {
  return defineOracle({
    id: "counter",
    model,
    driver,
    laws: [total],
    histories: { fixed: [{ name: "regression", commands: [1, 2] }] },
    ...options,
  })
}

afterEach(() => vi.unstubAllEnvs())

test("runs the inventory oracle and both known-fault calibrations", async () => {
  const report = await checkInventory()
  expect(report).toMatchObject({ histories: { fixed: 1, generated: 50 }, calibrations: 2 })
})

test.each(["init", "step", "precondition", "invariant"] as const)(
  "requires Lean provenance for model.%s",
  async (key) => {
    await expect(
      checkOracle(oracle({ model: { ...model, [key]: () => undefined } })),
    ).rejects.toBeInstanceOf(TypeError)
  },
)

test("runs async setup, execution and cleanup, recording one trace for all laws", async () => {
  const seen: string[] = []
  const checked = (id: string): OracleLaw<number, number, number> =>
    law(id, (step, history) => {
      seen.push(`${id}:${history.length}`)
      expect(history.at(-1)).toBe(step)
      return undefined
    })
  const config = oracle({
    laws: [checked("first"), total, checked("second")],
    driver: {
      async setup(ctx) {
        ctx.defer(() => {
          seen.push("defer1")
        })
        ctx.defer(async () => {
          await Promise.resolve()
          seen.push("defer2")
        })
        return Promise.resolve({ state: 0 })
      },
      async execute(fixture, command, ctx) {
        seen.push(`execute:${command}`)
        return Promise.resolve(driver.execute(fixture, command, ctx))
      },
      async teardown() {
        await Promise.resolve()
        seen.push("teardown")
      },
    },
  })
  await expect(checkOracle(config)).resolves.toMatchObject({ histories: { fixed: 1 } })
  expect(seen).toEqual([
    "execute:1",
    "first:1",
    "second:1",
    "execute:2",
    "first:2",
    "second:2",
    "teardown",
    "defer2",
    "defer1",
  ])
})

test("runs LIFO deferred cleanup even after setup fails", async () => {
  const seen: number[] = []
  const config = oracle({
    driver: {
      ...driver,
      setup(ctx) {
        ctx.defer(() => {
          seen.push(1)
        })
        ctx.defer(() => {
          seen.push(2)
          throw new Error("defer")
        })
        throw new Error("setup")
      },
      teardown: () => {
        seen.push(0)
      },
    },
  })
  await expect(checkOracle(config)).rejects.toMatchObject({
    kind: "driver",
    cause: new Error("setup"),
    teardownErrors: [new Error("defer")],
  })
  expect(seen).toEqual([2, 1])
})

test("reports teardown errors and preserves an earlier first law violation", async () => {
  const cleanup = new Error("teardown")
  const leaky = {
    ...driver,
    teardown: () => {
      throw cleanup
    },
  }
  await expect(checkOracle(oracle({ driver: leaky }))).rejects.toMatchObject({
    kind: "teardown",
    cause: cleanup,
  })
  const after = vi.fn(() => undefined)
  const check = checkOracle(
    oracle({
      driver: { ...leaky, execute: () => -1 },
      laws: [total, law("after", after)],
    }),
  )
  await expect(check).rejects.toBeInstanceOf(PropertyFailure)
  await expect(check).rejects.toMatchObject({
    kind: "law",
    lawId: "total",
    checkpoint: "step-total",
    stepIndex: 0,
    expected: 1,
    actual: -1,
    teardownErrors: [cleanup],
  })
  expect(after).not.toHaveBeenCalled()
})

test("checks preconditions and invariants before driver execution", async () => {
  const execute = vi.fn<Driver["execute"]>((fixture, command, ctx) =>
    driver.execute(fixture, command, ctx),
  )
  await expect(
    checkOracle(
      oracle({
        driver: { ...driver, execute },
        histories: { fixed: [{ name: "illegal", commands: [-1] }] },
      }),
    ),
  ).rejects.toMatchObject({ kind: "precondition", stepIndex: 0 })
  await expect(
    checkOracle(
      oracle({
        driver: { ...driver, execute },
        model: { ...model, invariant: modelFunction("limited", (s: number) => s < 1) },
      }),
    ),
  ).rejects.toMatchObject({ kind: "invariant", stepIndex: 0 })
  expect(execute).not.toHaveBeenCalled()
})

describe("calibration", () => {
  const history = { source: "fixed", name: "regression" } as const
  const baseline = {
    name: "inject mismatch",
    history,
    law: "total",
    checkpoint: "step-total",
  } as const

  test("accepts both corruption and a mutant driver", async () => {
    await expect(
      checkOracle(
        oracle({
          calibrations: [
            { ...baseline, corrupt: (actual) => actual + 1 },
            { ...baseline, driver: { ...driver, execute: () => -1 } },
          ],
        }),
      ),
    ).resolves.toMatchObject({ calibrations: 2 })
  })

  test.each([
    {
      name: "wrong law",
      expected: "other",
      checkpoint: "step-total",
      corrupt: (n: number) => n + 1,
      observed: "total/step-total",
    },
    {
      name: "wrong checkpoint",
      expected: "total",
      checkpoint: "other",
      corrupt: (n: number) => n + 1,
      observed: "total/step-total",
    },
    {
      name: "no-op",
      expected: "total",
      checkpoint: "step-total",
      corrupt: (n: number) => n,
      observed: "passed",
    },
  ])("rejects $name", async ({ expected, checkpoint, corrupt, observed }) => {
    await expect(
      checkOracle(
        oracle({
          calibrations: [{ ...baseline, law: expected, checkpoint, corrupt }],
        }),
      ),
    ).rejects.toMatchObject({
      kind: "calibration",
      message: expect.stringContaining(`observed ${observed}`),
    })
  })

  test("rejects a shadowed law, driver errors, dirty cleanup and a failing clean run", async () => {
    await expect(
      checkOracle(
        oracle({
          laws: [law("first", (step, trace) => total.check(step, trace)), total],
          calibrations: [{ ...baseline, corrupt: () => -1 }],
        }),
      ),
    ).rejects.toMatchObject({ kind: "calibration", lawId: "first" })
    await expect(
      checkOracle(
        oracle({
          calibrations: [
            {
              ...baseline,
              driver: {
                ...driver,
                execute() {
                  throw new Error("offline")
                },
              },
            },
          ],
        }),
      ),
    ).rejects.toMatchObject({ kind: "calibration", cause: new Error("offline") })
    await expect(
      checkOracle(
        oracle({
          calibrations: [
            {
              ...baseline,
              driver: {
                ...driver,
                execute: () => -1,
                teardown() {
                  throw new Error("cleanup")
                },
              },
            },
          ],
        }),
      ),
    ).rejects.toMatchObject({
      kind: "calibration",
      lawId: "total",
      teardownErrors: [new Error("cleanup")],
    })
    await expect(
      checkOracle(
        oracle({
          driver: { ...driver, execute: () => -1 },
          calibrations: [{ ...baseline, corrupt: () => -1 }],
        }),
      ),
    ).rejects.toMatchObject({
      kind: "calibration",
      message: expect.stringContaining("clean history failed"),
    })
  })
})

describe("reach", () => {
  const reach = { states: [{ id: "positive" }, { id: "optional", required: false }] }
  const reporting: Driver = {
    ...driver,
    async execute(fixture, cmd, ctx) {
      const actual = await driver.execute(fixture, cmd, ctx)
      if (actual > 0) ctx.reach("positive")
      return actual
    },
  }

  test("separates non-random and generated coverage and counts a state once per history", async () => {
    const build = vi.fn((seed: number) => [seed])
    vi.stubEnv("LEANFRAN_SEED", "7")
    vi.stubEnv("LEANFRAN_RUNS", "3")
    const report = await checkOracle(
      oracle({
        driver: reporting,
        reach,
        histories: {
          fixed: [{ name: "fixed", commands: [1, 2], enters: ["positive"] }],
          constructed: [{ name: "built", build, enters: ["positive"] }],
          enumerated: [{ commands: [1] }],
          generated: { arbitrary: (fc) => fc.constant([1, 1]) },
        },
      }),
    )
    expect(build).toHaveBeenCalledWith(7)
    expect(report.histories).toMatchObject({
      fixed: 1,
      constructed: 1,
      enumerated: 1,
      generated: 3,
    })
    expect(report.reach).toEqual({
      positive: { nonRandom: 3, generated: 3 },
      optional: { nonRandom: 0, generated: 0 },
    })
  })

  test("rejects undeclared reports and missing declared entries", async () => {
    const config = oracle({ driver: reporting, reach: { states: [] } })
    await expect(checkOracle(config)).rejects.toMatchObject({
      kind: "reach",
      message: expect.stringContaining("unknown state positive"),
    })
    await expect(
      checkOracle(
        oracle({
          reach,
          histories: { fixed: [{ name: "explicit", commands: [0], enters: ["positive"] }] },
        }),
      ),
    ).rejects.toMatchObject({
      kind: "reach",
      message: expect.stringContaining("state positive was not reached"),
    })
  })

  test("lets a law detect an incorrect report for a declared state", async () => {
    const config = oracle({
      reach,
      histories: { fixed: [{ name: "zero", commands: [0] }] },
      driver: {
        ...driver,
        execute(fixture, command, ctx) {
          ctx.reach("positive")
          return driver.execute(fixture, command, ctx)
        },
      },
      laws: [
        law("positive", ({ actual, reached }) =>
          reached.has("positive") === actual > 0
            ? undefined
            : { checkpoint: "reached", message: "incorrect reach claim" },
        ),
      ],
    })
    await expect(checkOracle(config)).rejects.toMatchObject({
      kind: "law",
      lawId: "positive",
      checkpoint: "reached",
    })
  })

  test("requires non-random coverage even if a generator can enter the state", async () => {
    await expect(
      checkOracle(
        oracle({
          driver: reporting,
          reach,
          histories: { fixed: [], generated: { arbitrary: (fc) => fc.constant([1]) } },
        }),
      ),
    ).rejects.toMatchObject({
      kind: "reach",
      message: expect.stringContaining("non-random history"),
    })
  })
})

test("bounds generated histories and checks additional fixed seeds", async () => {
  const execute = vi.fn((fixture: { state: number }, command: number) =>
    driver.execute(fixture, command, { reach() {} }),
  )
  const config = oracle({
    driver: { ...driver, execute },
    histories: {
      fixed: [],
      generated: {
        maxCommands: 1,
        fixedSeeds: [7, 13],
        arbitrary: (fc) => fc.constant([1, 2, 3]),
      },
    },
  })
  const report = await checkOracle(config, { seed: 1, numRuns: 2 })
  expect(report.histories.generated).toBe(6)
  expect(execute.mock.calls.map(([, command]) => command)).toEqual([1, 1, 1, 1, 1, 1])
})

test("shrinks to the same first law and checkpoint while preserving the precondition", async () => {
  const history = [0, 3, 0, -3, 2]
  const config = oracle({
    histories: { fixed: [], generated: { arbitrary: (fc) => fc.constant(history) } },
    laws: [
      law("early", ({ command, expected }) =>
        command === 2 && expected === 2
          ? { checkpoint: "other", message: "different failure" }
          : undefined,
      ),
      law("target", ({ command }) =>
        command === -3 ? { checkpoint: "target-step", message: "target" } : undefined,
      ),
    ],
  })
  const options = { seed: 42, numRuns: 1 }
  await expect(checkOracle(config, options)).rejects.toMatchObject({
    kind: "law",
    lawId: "target",
    checkpoint: "target-step",
    source: "generated",
    seed: 42,
    path: "0",
    commands: [3, -3],
    stepIndex: 1,
  })
  await expect(checkOracle(config, { ...options, shrinkBudget: 0 })).rejects.toMatchObject({
    commands: history,
  })
  const replay = {
    oracleId: "counter",
    commands: [3, -3],
    expected: { lawId: "target", checkpoint: "target-step" },
  }
  await expect(checkOracle(config, { replay })).resolves.toMatchObject({
    histories: { replay: 1, generated: 0 },
  })
  vi.stubEnv("LEANFRAN_ORACLE_REPLAY", JSON.stringify(replay))
  await expect(checkOracle(config)).resolves.toMatchObject({ histories: { replay: 1 } })
  await expect(checkOracle(config, { replay: { ...replay, commands: [3] } })).rejects.toMatchObject(
    { kind: "replay" },
  )
  await expect(
    checkOracle(config, { replay: { ...replay, oracleId: "other" } }),
  ).rejects.toMatchObject({ kind: "replay" })
  vi.stubEnv("LEANFRAN_ORACLE_REPLAY", "{")
  await expect(checkOracle(config)).rejects.toBeInstanceOf(OracleFailure)
})

test("shrinking rejects candidates that leave teardown errors", async () => {
  const config = oracle({
    driver: {
      ...driver,
      teardown(fixture) {
        if (fixture.state === 2) throw new Error("dirty")
      },
    },
    histories: { fixed: [], generated: { arbitrary: (fc) => fc.constant([1, 2]) } },
    laws: [
      law("target", ({ command }) =>
        command === 2 ? { checkpoint: "hit", message: "target" } : undefined,
      ),
    ],
  })
  await expect(checkOracle(config, { numRuns: 1 })).rejects.toMatchObject({
    kind: "law",
    commands: [1, 2],
    teardownErrors: [],
  })
})

test("compares observational data without conflating distinct values", () => {
  expect(equalValues({ n: 1n, v: [NaN, -0, undefined] }, { v: [NaN, -0, undefined], n: 1n })).toBe(
    true,
  )
  for (const [a, b] of [
    [1n, 1],
    [null, undefined],
    [{}, { x: undefined }],
    [0, -0],
    [
      [1, 2],
      [2, 1],
    ],
    [Array(1), [undefined]],
    [new Set(), new Set()],
  ])
    expect(equalValues(a, b)).toBe(false)
})

test("formats copyable data literals, including special numbers and unsafe keys", () => {
  const commands = [
    { a: 1n, b: undefined, c: -0, d: NaN, e: Infinity, f: 'quote"\n', ["__proto__"]: "safe" },
  ]
  expect(formatCommands(commands)).toBe(
    '[{"a": 1n, "b": undefined, "c": -0, "d": NaN, "e": Infinity, "f": "quote\\"\\n", ["__proto__"]: "safe"}]',
  )
  expect(formatCommands([Array(1)])).toBe("[[,]]")
  const cyclic: unknown[] = []
  cyclic.push(cyclic)
  expect(() => formatCommands(cyclic)).toThrow(/acyclic/u)
})

test("shrinks a 32-command generated failure down to its 3-command trigger within the default budget", async () => {
  const longHistory = Array.from({ length: 32 }, (_, index) =>
    index === 5 || index === 17 || index === 29 ? 10 : 1,
  )
  const config = defineOracle({
    id: "ddmin-shrink",
    model,
    driver,
    histories: { fixed: [], generated: { arbitrary: (fc) => fc.constant(longHistory) } },
    laws: [
      law("three-tens", (_step, history) =>
        history.filter((entry) => entry.command === 10).length >= 3
          ? { checkpoint: "trigger", message: "three tens observed" }
          : undefined,
      ),
    ],
  })
  await expect(checkOracle(config, { numRuns: 1 })).rejects.toMatchObject({
    kind: "law",
    lawId: "three-tens",
    checkpoint: "trigger",
    commands: [10, 10, 10],
  })
})

test("rejects negative calibration indices and duplicate law or state ids", async () => {
  const negativeIndex = defineOracle({
    id: "neg-index",
    model,
    driver,
    histories: {
      fixed: [
        { name: "a", commands: [1] },
        { name: "b", commands: [2] },
      ],
    },
    laws: [law("ok", () => undefined)],
    calibrations: [
      {
        name: "negative selector",
        law: "ok",
        history: { source: "fixed", index: -2 },
        corrupt: (actual) => actual + 1,
      },
    ],
  })
  await expect(checkOracle(negativeIndex)).rejects.toMatchObject({ kind: "calibration" })

  const dupLaw = defineOracle({
    id: "dup-law",
    model,
    driver,
    histories: { fixed: [] },
    laws: [law("same", () => undefined), law("same", () => undefined)],
  })
  await expect(checkOracle(dupLaw)).rejects.toThrow(/duplicate law id same/u)

  const dupState = defineOracle({
    id: "dup-state",
    model,
    driver,
    histories: { fixed: [] },
    laws: [law("ok", () => undefined)],
    reach: { states: [{ id: "s" }, { id: "s" }] },
  })
  await expect(checkOracle(dupState)).rejects.toThrow(/duplicate reach state id s/u)
})
