import type { Arbitrary } from "fast-check"
import { isRecord } from "../project.ts"
import type { FC } from "../schema/arbitrary.ts"
import { independentSpec, PropertyFailure } from "../verify/index.ts"
import { loadFastCheck, randomSettings, seed32 } from "../verify/random.ts"
import { formatCommands } from "./format.ts"

export { equalValues, formatCommands } from "./format.ts"

export type Awaitable<T> = T | PromiseLike<T>

export interface OracleModel<State, Cmd, Expected> {
  readonly init: () => State
  readonly step: (state: State, command: Cmd) => readonly [State, Expected]
  readonly precondition?: (state: State, command: Cmd) => boolean
  readonly invariant?: (state: State) => boolean
}

export interface StepTrace<Cmd, Expected, Actual> {
  readonly index: number
  readonly command: Cmd
  readonly expected: Expected
  readonly actual: Actual
  readonly reached: ReadonlySet<string>
}

export interface LawViolation {
  readonly checkpoint: string
  readonly message: string
  readonly expected?: unknown
  readonly actual?: unknown
}

export interface OracleLaw<Cmd, Expected, Actual> {
  readonly id: string
  readonly statement: string
  readonly authority: string
  readonly limits: string
  readonly check: (
    step: StepTrace<Cmd, Expected, Actual>,
    history: readonly StepTrace<Cmd, Expected, Actual>[],
  ) => LawViolation | null | undefined
}

export interface SetupContext {
  defer(cleanup: () => Awaitable<void>): void
}

export interface StepContext {
  reach(stateId: string): void
}

export interface OracleDriver<Cmd, Actual, Fixture> {
  setup(ctx: SetupContext): Awaitable<Fixture>
  execute(fixture: Fixture, command: Cmd, ctx: StepContext): Awaitable<Actual>
  teardown?(fixture: Fixture): Awaitable<void>
}

export interface EnumeratedHistory<Cmd> {
  readonly name?: string
  readonly commands: readonly Cmd[]
}

export interface FixedHistory<Cmd> extends EnumeratedHistory<Cmd> {
  readonly name: string
  readonly enters?: readonly string[]
}

export interface ConstructedHistory<Cmd> {
  readonly name: string
  readonly build: (seed: number) => readonly Cmd[]
  readonly enters?: readonly string[]
}

export interface GeneratedHistories<Cmd> {
  readonly maxCommands?: number
  readonly fixedSeeds?: readonly number[]
  readonly arbitrary: (fc: FC) => Arbitrary<readonly Cmd[]>
}

export interface OracleHistories<Cmd> {
  readonly fixed: readonly FixedHistory<Cmd>[]
  readonly constructed?: readonly ConstructedHistory<Cmd>[]
  readonly enumerated?: readonly EnumeratedHistory<Cmd>[]
  readonly generated?: GeneratedHistories<Cmd>
}

export interface OracleState {
  readonly id: string
  readonly required?: boolean
}

export interface OracleReach {
  readonly states?: readonly OracleState[]
}

export type NonRandomSource = "fixed" | "constructed" | "enumerated"
export type OracleSource = NonRandomSource | "generated" | "replay"

export interface HistorySelector {
  readonly source: NonRandomSource
  readonly name?: string
  readonly index?: number
}

export interface ExpectedViolation {
  readonly lawId: string
  readonly checkpoint?: string
}

export interface OracleReplay<Cmd> {
  readonly schemaVersion?: 1
  readonly oracleId?: string
  readonly commands: readonly Cmd[]
  readonly expected?: ExpectedViolation
}

export type OracleCalibration<Cmd, Actual, Fixture> = {
  readonly name: string
  readonly law: string
  readonly checkpoint?: string
  readonly history: HistorySelector
} & (
  | {
      readonly corrupt: (actual: Actual, stepIndex: number, command: Cmd) => Actual
      readonly driver?: never
    }
  | { readonly driver: OracleDriver<Cmd, Actual, Fixture>; readonly corrupt?: never }
)

export interface OracleOptions<State, Cmd, Expected, Actual, Fixture> {
  readonly id: string
  readonly model: OracleModel<State, Cmd, Expected>
  readonly driver: OracleDriver<Cmd, Actual, Fixture>
  readonly laws: readonly OracleLaw<Cmd, Expected, Actual>[]
  readonly histories: OracleHistories<Cmd>
  readonly reach?: OracleReach
  readonly calibrations?: readonly OracleCalibration<Cmd, Actual, Fixture>[]
}

export interface CheckOracleOptions<Cmd = unknown> {
  readonly seed?: number
  readonly numRuns?: number
  readonly shrinkBudget?: number
  readonly replay?: OracleReplay<Cmd>
}

export interface ReachCount {
  readonly nonRandom: number
  readonly generated: number
}

export interface OracleReport {
  readonly oracleId: string
  readonly histories: Readonly<Record<OracleSource, number>>
  readonly reach: Readonly<Record<string, ReachCount>>
  readonly calibrations: number
}

export type OracleFailureKind =
  | "law"
  | "invariant"
  | "precondition"
  | "driver"
  | "teardown"
  | "reach"
  | "calibration"
  | "replay"

export interface OracleFailureDetails<Cmd> {
  readonly kind: OracleFailureKind
  readonly source?: OracleSource | undefined
  readonly lawId?: string | undefined
  readonly checkpoint?: string | undefined
  readonly seed?: number | undefined
  readonly path?: string | undefined
  readonly commands?: readonly Cmd[] | undefined
  readonly stepIndex?: number | undefined
  readonly expected?: unknown
  readonly actual?: unknown
  readonly cause?: unknown
  readonly teardownErrors?: readonly unknown[] | undefined
}

export class OracleFailure<Cmd = unknown> extends PropertyFailure {
  readonly oracleId: string
  readonly kind: OracleFailureKind
  readonly source: OracleSource | undefined
  readonly lawId: string | undefined
  readonly checkpoint: string | undefined
  readonly seed: number | undefined
  readonly path: string | undefined
  readonly commands: readonly Cmd[]
  readonly stepIndex: number | undefined
  readonly expected: unknown
  readonly actual: unknown
  readonly teardownErrors: readonly unknown[]
  readonly formattedCommands: string

  constructor(oracleId: string, message: string, details: OracleFailureDetails<Cmd>) {
    const commands = details.commands ?? []
    let formatted: string
    try {
      formatted = formatCommands(commands)
    } catch {
      formatted = "<commands cannot be expressed as data literals>"
    }
    const law = details.lawId === undefined ? "" : ` ${details.lawId}/${details.checkpoint}`
    const step = details.stepIndex === undefined ? "" : ` at step ${details.stepIndex}`
    const source = details.source === undefined ? "" : ` from ${details.source}`
    const seed =
      details.seed === undefined ? "" : ` (seed ${details.seed}, path ${details.path ?? "-"})`
    const cleanup = details.teardownErrors?.length ?? 0
    super(
      `${oracleId} [${details.kind}${law}]${step}${source}${seed}: ${message}` +
        (cleanup === 0 ? "" : ` (${cleanup} cleanup error(s))`) +
        `\n  commands: ${formatted}`,
      details.cause,
    )
    this.name = "OracleFailure"
    this.oracleId = oracleId
    this.kind = details.kind
    this.source = details.source
    this.lawId = details.lawId
    this.checkpoint = details.checkpoint
    this.seed = details.seed
    this.path = details.path
    this.commands = commands
    this.stepIndex = details.stepIndex
    this.expected = details.expected
    this.actual = details.actual
    this.teardownErrors = details.teardownErrors ?? []
    this.formattedCommands = formatted
  }
}

export function defineOracle<State, Cmd, Expected, Actual, Fixture>(
  options: OracleOptions<State, Cmd, Expected, Actual, Fixture>,
): OracleOptions<State, Cmd, Expected, Actual, Fixture> {
  return options
}

function independentModel<State, Cmd, Expected>(
  model: OracleModel<State, Cmd, Expected>,
): OracleModel<State, Cmd, Expected> {
  return {
    init: independentSpec(model.init),
    step: independentSpec(model.step),
    ...(model.precondition === undefined
      ? {}
      : { precondition: independentSpec(model.precondition) }),
    ...(model.invariant === undefined ? {} : { invariant: independentSpec(model.invariant) }),
  }
}

interface History<Cmd> {
  readonly source: OracleSource
  readonly commands: readonly Cmd[]
  readonly name?: string | undefined
  readonly enters?: readonly string[] | undefined
  readonly seed?: number | undefined
  readonly path?: string | undefined
}

interface Issue extends OracleFailureDetails<never> {
  readonly message: string
}

interface RunResult {
  readonly issue: Issue | undefined
  readonly reached: ReadonlySet<string>
  readonly teardownErrors: readonly unknown[]
}

function errorMessage(error: unknown): string {
  return error instanceof Error ? error.message : String(error)
}

function failure<Cmd>(
  id: string,
  issue: Issue,
  history?: History<Cmd>,
  teardownErrors?: readonly unknown[],
): OracleFailure<Cmd> {
  return new OracleFailure(id, issue.message, {
    ...issue,
    source: history?.source,
    commands: history?.commands,
    seed: history?.seed,
    path: history?.path,
    teardownErrors,
  })
}

function reachIssue(
  states: ReadonlySet<string>,
  reached: ReadonlySet<string>,
  enters: readonly string[],
): Issue | undefined {
  const missing = enters.find((id) => !states.has(id) || !reached.has(id))
  if (missing === undefined) return undefined
  return {
    kind: "reach",
    message: states.has(missing) ? `state ${missing} was not reached` : `unknown state ${missing}`,
  }
}

async function runHistory<State, Cmd, Expected, Actual, Fixture>(
  oracle: OracleOptions<State, Cmd, Expected, Actual, Fixture>,
  history: History<Cmd>,
  states: ReadonlySet<string>,
  calibration?: OracleCalibration<Cmd, Actual, Fixture>,
): Promise<RunResult> {
  const driver = calibration?.driver ?? oracle.driver
  const cleanups: (() => Awaitable<void>)[] = []
  const teardownErrors: unknown[] = []
  const reached = new Set<string>()
  const trace: StepTrace<Cmd, Expected, Actual>[] = []
  let stepIndex: number | undefined
  async function steps(fixture: Fixture): Promise<Issue | undefined> {
    let state = oracle.model.init()
    if (oracle.model.invariant?.(state) === false)
      return { kind: "invariant", message: "initial state violates the invariant" }
    for (const command of history.commands) {
      stepIndex = trace.length
      if (oracle.model.precondition?.(state, command) === false)
        return { kind: "precondition", stepIndex, message: "command violates the precondition" }
      const [next, expected] = oracle.model.step(state, command)
      if (oracle.model.invariant?.(next) === false)
        return { kind: "invariant", stepIndex, message: "next state violates the invariant" }
      state = next
      const stepReached = new Set<string>()
      const reported = await driver.execute(fixture, command, {
        reach: (id) => {
          stepReached.add(id)
        },
      })
      for (const id of stepReached) {
        if (!states.has(id)) return { kind: "reach", stepIndex, message: `unknown state ${id}` }
        reached.add(id)
      }
      const actual =
        calibration?.corrupt === undefined
          ? reported
          : calibration.corrupt(reported, stepIndex, command)
      const step: StepTrace<Cmd, Expected, Actual> = {
        index: stepIndex,
        command,
        expected,
        actual,
        reached: stepReached,
      }
      trace.push(step)
      for (const law of oracle.laws) {
        const violation = law.check(step, trace)
        if (violation != null) return { ...violation, kind: "law", lawId: law.id, stepIndex }
      }
    }
    return reachIssue(states, reached, history.enters ?? [])
  }
  let issue: Issue | undefined
  try {
    const fixture = await driver.setup({
      defer: (cleanup) => {
        cleanups.push(cleanup)
      },
    })
    if (driver.teardown !== undefined) cleanups.push(() => driver.teardown?.(fixture))
    issue = await steps(fixture)
  } catch (cause) {
    issue = { kind: "driver", stepIndex, message: errorMessage(cause), cause }
  } finally {
    for (let cleanup = cleanups.pop(); cleanup !== undefined; cleanup = cleanups.pop()) {
      try {
        await cleanup()
      } catch (cause) {
        teardownErrors.push(cause)
      }
    }
  }
  if (issue === undefined && teardownErrors.length !== 0)
    issue = { kind: "teardown", message: errorMessage(teardownErrors[0]), cause: teardownErrors[0] }
  return { issue, reached, teardownErrors }
}

function matches(issue: Issue | undefined, expected: ExpectedViolation): boolean {
  return (
    issue?.kind === "law" &&
    issue.lawId === expected.lawId &&
    (expected.checkpoint === undefined || issue.checkpoint === expected.checkpoint)
  )
}

function nonRandomHistories<Cmd>(histories: OracleHistories<Cmd>, seed: number): History<Cmd>[] {
  return [
    ...histories.fixed.map((h): History<Cmd> => ({ ...h, source: "fixed" })),
    ...(histories.constructed ?? []).map((h): History<Cmd> => ({
      source: "constructed",
      name: h.name,
      commands: h.build(seed),
      enters: h.enters,
      seed,
    })),
    ...(histories.enumerated ?? []).map((h): History<Cmd> => ({ ...h, source: "enumerated" })),
  ]
}

async function calibrate<Cmd, Actual, Fixture>(
  id: string,
  histories: readonly History<Cmd>[],
  calibration: OracleCalibration<Cmd, Actual, Fixture>,
  run: (
    history: History<Cmd>,
    calibration?: OracleCalibration<Cmd, Actual, Fixture>,
  ) => Promise<RunResult>,
): Promise<void> {
  const selector = calibration.history
  const candidates = histories.filter((h) => h.source === selector.source)
  const selected =
    selector.index === undefined
      ? candidates
      : Number.isSafeInteger(selector.index) && selector.index >= 0
        ? candidates.slice(selector.index, selector.index + 1)
        : []
  const matching = selected.filter((h) => selector.name === undefined || h.name === selector.name)
  const history = matching[0]
  function reject(message: string, result?: RunResult): never {
    const issue = result?.issue
    throw failure(
      id,
      {
        ...issue,
        kind: "calibration",
        message: `${calibration.name}: ${message}`,
        cause: issue?.cause,
      },
      history,
      result?.teardownErrors,
    )
  }
  if (history === undefined || matching.length !== 1)
    return reject("expected exactly one matching history")
  const clean = await run(history)
  if (clean.issue !== undefined)
    return reject(`clean history failed: ${clean.issue.message}`, clean)
  const mutant = await run(history, calibration)
  const expected = {
    lawId: calibration.law,
    ...(calibration.checkpoint === undefined ? {} : { checkpoint: calibration.checkpoint }),
  }
  if (!matches(mutant.issue, expected) || mutant.teardownErrors.length !== 0) {
    const observed =
      mutant.issue === undefined
        ? "passed"
        : mutant.issue.lawId === undefined
          ? mutant.issue.kind
          : `${mutant.issue.lawId}/${mutant.issue.checkpoint}`
    reject(
      `expected first violation ${expected.lawId}${expected.checkpoint === undefined ? "" : `/${expected.checkpoint}`}, observed ${observed}`,
      mutant,
    )
  }
}

async function shrinkHistory<Cmd>(
  history: History<Cmd>,
  original: RunResult,
  budget: number,
  run: (history: History<Cmd>) => Promise<RunResult>,
): Promise<{ history: History<Cmd>; result: RunResult }> {
  let result = original
  const target = original.issue
  if (
    target === undefined ||
    target.kind === "precondition" ||
    original.teardownErrors.length !== 0
  )
    return { history, result }
  const expectedIssue = target
  async function tryCandidate(commands: readonly Cmd[]): Promise<boolean> {
    if (budget <= 0) return false
    budget--
    const candidate = { ...history, commands }
    const trial = await run(candidate)
    if (
      trial.issue?.kind !== expectedIssue.kind ||
      trial.issue.lawId !== expectedIssue.lawId ||
      trial.issue.checkpoint !== expectedIssue.checkpoint ||
      trial.teardownErrors.length !== 0
    )
      return false
    history = candidate
    result = trial
    return true
  }
  if (history.commands.length > 0 && (await tryCandidate([]))) return { history, result }
  let chunk = Math.max(1, Math.floor(history.commands.length / 2))
  while (chunk > 0 && history.commands.length > 1 && budget > 0) {
    let reduced = false
    for (let start = 0; start < history.commands.length && budget > 0; start += chunk) {
      const end = Math.min(start + chunk, history.commands.length)
      const commands = [...history.commands.slice(0, start), ...history.commands.slice(end)]
      if (await tryCandidate(commands)) {
        chunk = Math.min(chunk, Math.max(1, Math.floor(commands.length / 2)))
        reduced = true
        break
      }
    }
    if (!reduced) chunk = chunk === 1 ? 0 : Math.max(1, Math.floor(chunk / 2))
  }
  return { history, result }
}

function isReplay<Cmd>(value: unknown): value is OracleReplay<Cmd> {
  if (
    !isRecord(value) ||
    !Array.isArray(value["commands"]) ||
    (value["schemaVersion"] !== undefined && value["schemaVersion"] !== 1) ||
    (value["oracleId"] !== undefined && typeof value["oracleId"] !== "string")
  )
    return false
  const expected = value["expected"]
  return (
    expected === undefined ||
    (isRecord(expected) &&
      typeof expected["lawId"] === "string" &&
      (expected["checkpoint"] === undefined || typeof expected["checkpoint"] === "string"))
  )
}

function replayInput<Cmd>(
  id: string,
  option: OracleReplay<Cmd> | undefined,
): OracleReplay<Cmd> | undefined {
  const raw = process.env["LEANFRAN_ORACLE_REPLAY"]
  if (option === undefined && (raw === undefined || raw === "")) return undefined
  let value: unknown
  try {
    value = option ?? JSON.parse(raw ?? "")
  } catch (cause) {
    throw failure(
      id,
      { kind: "replay", message: "LEANFRAN_ORACLE_REPLAY is not valid JSON", cause },
      { source: "replay", commands: [] },
    )
  }
  if (!isReplay<Cmd>(value))
    throw failure(
      id,
      { kind: "replay", message: "invalid replay data" },
      { source: "replay", commands: [] },
    )
  return value
}

function nonnegativeInteger(n: number, name: string): number {
  if (!Number.isSafeInteger(n) || n < 0)
    throw new TypeError(`leanfran: ${name} must be a nonnegative safe integer`)
  return n
}

export async function checkOracle<State, Cmd, Expected, Actual, Fixture>(
  definition: OracleOptions<State, Cmd, Expected, Actual, Fixture>,
  options: CheckOracleOptions<NoInfer<Cmd>> = {},
): Promise<OracleReport> {
  const { id } = definition
  const replay = replayInput(id, options.replay)
  if (replay?.oracleId !== undefined && replay.oracleId !== id)
    throw failure(
      id,
      { kind: "replay", message: `no history matches oracle ${replay.oracleId}` },
      { source: "replay", commands: replay.commands },
    )
  const oracle = { ...definition, model: independentModel(definition.model) }
  const lawIds = new Set<string>()
  for (const law of oracle.laws) {
    if (lawIds.has(law.id)) throw new TypeError(`leanfran: duplicate law id ${law.id}`)
    lawIds.add(law.id)
  }
  const states = new Map<string, OracleState>()
  for (const state of oracle.reach?.states ?? []) {
    if (states.has(state.id)) throw new TypeError(`leanfran: duplicate reach state id ${state.id}`)
    states.set(state.id, state)
  }
  const stateIds = new Set(states.keys())
  const run = (
    h: History<Cmd>,
    calibration?: OracleCalibration<Cmd, Actual, Fixture>,
  ): Promise<RunResult> => runHistory(oracle, h, stateIds, calibration)
  const histories = { fixed: 0, constructed: 0, enumerated: 0, generated: 0, replay: 0 }
  const counts = new Map([...states.keys()].map((key) => [key, { nonRandom: 0, generated: 0 }]))
  function record(history: History<Cmd>, result: RunResult): void {
    histories[history.source]++
    for (const key of result.reached) {
      const count = counts.get(key)
      if (count !== undefined && history.source !== "replay")
        count[history.source === "generated" ? "generated" : "nonRandom"]++
    }
  }
  function report(calibrations: number): OracleReport {
    return { oracleId: id, histories, reach: Object.fromEntries(counts), calibrations }
  }
  if (replay !== undefined) {
    const history: History<Cmd> = { source: "replay", commands: replay.commands }
    const result = await run(history)
    if (replay.expected === undefined) {
      if (result.issue !== undefined)
        throw failure(id, result.issue, history, result.teardownErrors)
    } else if (!matches(result.issue, replay.expected) || result.teardownErrors.length !== 0) {
      const cause =
        result.issue === undefined
          ? undefined
          : failure(id, result.issue, history, result.teardownErrors)
      throw failure(
        id,
        {
          kind: "replay",
          message: "expected violation did not reproduce",
          expected: replay.expected,
          cause,
        },
        history,
        result.teardownErrors,
      )
    }
    record(history, result)
    return report(0)
  }

  const { seed, numRuns } = randomSettings(options)
  const concrete = nonRandomHistories(oracle.histories, seed32(seed))
  const calibrations = oracle.calibrations ?? []
  for (const calibration of calibrations) await calibrate(id, concrete, calibration, run)
  for (const history of concrete) {
    const result = await run(history)
    if (result.issue !== undefined) throw failure(id, result.issue, history, result.teardownErrors)
    record(history, result)
  }
  for (const [key, state] of states) {
    if (state.required !== false && counts.get(key)?.nonRandom === 0)
      throw failure(id, {
        kind: "reach",
        message: `required state ${key} was not reached by a non-random history`,
      })
  }
  const generated = oracle.histories.generated
  if (generated !== undefined) {
    const budget = nonnegativeInteger(options.shrinkBudget ?? 200, "shrinkBudget")
    const max =
      generated.maxCommands === undefined
        ? undefined
        : nonnegativeInteger(generated.maxCommands, "maxCommands")
    const fc = await loadFastCheck("checkOracle")
    const arbitrary = generated.arbitrary(fc)
    const bounded =
      max === undefined ? arbitrary : arbitrary.map((commands) => commands.slice(0, max))
    for (const runSeed of new Set([seed32(seed), ...(generated.fixedSeeds ?? [])])) {
      let failed: { history: History<Cmd>; result: RunResult } | undefined
      const details = await fc.check(
        fc.asyncProperty(bounded, async (commands) => {
          const history: History<Cmd> = { source: "generated", commands, seed: runSeed }
          const result = await run(history)
          if (result.issue !== undefined) {
            failed = { history, result }
            return false
          }
          record(history, result)
          return true
        }),
        { seed: runSeed, numRuns: Number(numRuns), endOnFailure: true },
      )
      if (failed !== undefined) {
        failed.history = { ...failed.history, path: details.counterexamplePath ?? undefined }
        const { history, result } = await shrinkHistory(failed.history, failed.result, budget, run)
        if (result.issue !== undefined)
          throw failure(id, result.issue, history, result.teardownErrors)
      }
      if (details.failed)
        throw failure(
          id,
          {
            kind: "driver",
            message: "generating histories failed",
            cause: details.errorInstance,
          },
          {
            source: "generated",
            commands: [],
            seed: runSeed,
            path: details.counterexamplePath ?? undefined,
          },
        )
    }
  }
  return report(calibrations.length)
}
