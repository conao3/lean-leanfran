import { dirname } from "node:path"
import { pathToFileURL } from "node:url"
import type * as FastCheck from "fast-check"
import { type BlockEntry, blockRegistry, leanNameOf, leanSpecOf } from "../runtime/block.ts"
import { withLeanPanics } from "../runtime/io.ts"
import { checkValue, standardValidate, type TypeDesc } from "../runtime/marshal.ts"
import { callerFile, leanModel, projectRoot, requireCurrent } from "../embed.ts"
import { isRecord, moduleParts, scannedFnv } from "../project.ts"
import { posixRelative } from "../scan.ts"
import { arbitrary, type FC, stringArb } from "../schema/arbitrary.ts"
import { modelStruct, readSource } from "./check.ts"
import { loadFastCheck, randomSettings, seed32 } from "./random.ts"
import { shrink } from "./shrink.ts"
import { astHash, BIG, Fn, same, type TsType, type TypeResolver } from "./translate.ts"

export type Spec = (...args: never[]) => unknown

export interface ModelOptions {
  readonly refines?: Spec
  readonly requires?: Spec
  readonly ensures?: Readonly<Record<string, Spec>>
}

export interface ModelEntry {
  readonly fn: Spec
  readonly name: string
  readonly options: ModelOptions
  readonly file: string | undefined
}

const KEY: unique symbol = Symbol.for("leanfran.models")

interface ModelRegistry {
  readonly brand: "leanfran.models"
  readonly models: Map<Spec, ModelEntry>
}

function isRegistry(x: unknown): x is ModelRegistry {
  return typeof x === "object" && x !== null && Reflect.get(x, "brand") === "leanfran.models"
}

export function modelRegistry(): Map<Spec, ModelEntry> {
  const existing: unknown = Reflect.get(globalThis, KEY)
  if (isRegistry(existing)) return existing.models
  const created: ModelRegistry = { brand: "leanfran.models", models: new Map() }
  Reflect.set(globalThis, KEY, created)
  return created.models
}

function checkSpec(fnName: string, label: string, s: unknown): void {
  if (typeof s !== "function" || leanNameOf(s) === undefined)
    throw new TypeError(
      `leanfran: the ${label} specification of ${fnName} is not a function of a lean(...) block`,
    )
}

export function model<F extends Spec>(fn: F, options: ModelOptions): F {
  modelRegistry().set(fn, { fn, name: fn.name, options, file: callerFile(model) })
  return fn
}

export class PropertyFailure extends Error {
  constructor(message: string, cause?: unknown) {
    super(message, cause === undefined ? undefined : { cause })
    this.name = "PropertyFailure"
  }
}

export interface CheckOptions {
  readonly numRuns?: number
  readonly sometimes?: Record<string, (...argsAndResult: any[]) => boolean>
  readonly seed?: number
  readonly range?: { readonly min: bigint; readonly max: bigint }
}

const SAFE = BigInt(Number.MAX_SAFE_INTEGER)

function show(v: unknown): string {
  if (typeof v === "bigint") return `${v}n`
  if (typeof v === "string") return JSON.stringify(v)
  if (Array.isArray(v)) return `[${v.map(show).join(", ")}]`
  if (typeof v === "object" && v !== null)
    return `{ ${Object.entries(v)
      .map(([k, x]) => `${k}: ${show(x)}`)
      .join(", ")} }`
  return String(v)
}

function normal(v: unknown): unknown {
  if (typeof v === "number" && Number.isInteger(v)) return BigInt(v)
  if (v === undefined) return null
  if (Array.isArray(v)) return v.map(normal)
  if (typeof v === "object" && v !== null)
    return Object.fromEntries(
      Object.entries(v)
        .filter(([, x]) => x !== undefined)
        .toSorted(([a], [b]) => a.localeCompare(b))
        .map(([k, x]) => [k, normal(x)]),
    )
  return v
}

function unsafeNumber(v: unknown): boolean {
  if (typeof v === "number") return Number.isInteger(v) && !Number.isSafeInteger(v)
  if (Array.isArray(v)) return v.some(unsafeNumber)
  if (typeof v === "object" && v !== null) return Object.values(v).some(unsafeNumber)
  return false
}

function isTypeDesc(d: unknown): d is TypeDesc {
  return typeof d === "object" && d !== null && typeof Reflect.get(d, "kind") === "string"
}

interface Tables {
  readonly descs: Map<string, TypeDesc>
  readonly models: Map<string, unknown>
  /** The bounds of the properties of the models. */
  readonly edges: Map<string, readonly bigint[]>
}

const POWERS: readonly bigint[] = [31n, 32n, 53n, 63n, 64n].flatMap((n) => [
  2n ** n - 1n,
  2n ** n,
  2n ** n + 1n,
])

/** The integers around which a function of integers changes: 0, the ends of the types of integers, and
    the factors of a product that is not safe. */
const EDGES: readonly bigint[] = [0n, 1n, 2n, 10n, 94906265n, 94906267n, ...POWERS].flatMap((n) =>
  n === 0n ? [n] : [n, -n],
)

function integers(
  fc: FC,
  min: bigint,
  max: bigint,
  edges: readonly bigint[],
): FastCheck.Arbitrary<bigint> {
  const inside = [min, max, ...edges, ...EDGES].filter((n) => min <= n && n <= max)
  return fc.oneof(
    { weight: 3, arbitrary: fc.bigInt({ min, max }) },
    { weight: 1, arbitrary: fc.constantFrom(...new Set(inside)) },
  )
}

/** Lists, and lists of few values, whose equal items are other objects. */
function listOf(fc: FC, item: FastCheck.Arbitrary<unknown>): FastCheck.Arbitrary<unknown[]> {
  const few = fc
    .array(item, { minLength: 1, maxLength: 3 })
    .chain((xs) =>
      fc
        .array(fc.constantFrom(...xs), { maxLength: 10 })
        .map((ys) => ys.map((y) => structuredClone(y))),
    )
  return fc.oneof({ weight: 2, arbitrary: fc.array(item, { maxLength: 10 }) }, few)
}

function edgesOf(schema: unknown): bigint[] {
  if (typeof schema !== "object" || schema === null) return []
  return Object.entries(schema).flatMap(([k, v]) =>
    k === "items" || k === "anyOf" || k === "0" || k === "1"
      ? edgesOf(v)
      : typeof v === "number" && /^(?:min|max|exclusiveM|multipleOf)/u.test(k)
        ? [Math.floor(v), Math.ceil(v)].flatMap((n) => [BigInt(n) - 1n, BigInt(n), BigInt(n) + 1n])
        : [],
  )
}

/** The block that defines a spec, and the Lean name of the spec in it. */
function specBlock(spec: Spec): { readonly entry: BlockEntry | undefined; readonly name: string } {
  const name = leanNameOf(spec) ?? spec.name
  const found = [...blockRegistry().blocks.values()]
    .flat()
    .map((entry) => ({
      entry,
      prefix: `${["LeanTsEmbed", ...moduleParts(entry.module), entry.name].join(".")}.`,
    }))
    .filter(({ prefix }) => name.startsWith(prefix))
    .toSorted((x, y) => y.prefix.length - x.prefix.length)[0]
  return { entry: found?.entry, name: name.slice(found?.prefix.length ?? 0) }
}

const MAX_LOAD_MS = 10_000

/** The module of `file`. A module that waits for this call in a top-level `await`, and a module that such
    a module imports in a cycle (a generated module that calls a proved function), never load. */
async function load(name: string, file: string): Promise<unknown> {
  let timer: ReturnType<typeof setTimeout> | undefined
  const late = new Promise<never>((_resolve, reject) => {
    timer = setTimeout(() => {
      reject(
        new TypeError(
          `leanfran: the check of ${name} waits for ${file}, which is still loading after ${MAX_LOAD_MS / 1000} seconds; do not await the check at the top level of that file or of a file that it imports`,
        ),
      )
    }, MAX_LOAD_MS)
  })
  try {
    return await Promise.race([import(pathToFileURL(file).href), late])
  } finally {
    clearTimeout(timer)
  }
}

/** The blocks of the specs are those of the generated modules: a block whose `lean(...)` did not run
    is read from its source file, and one with models is imported. */
async function checkBlocks(name: string, specs: readonly Spec[]): Promise<void> {
  for (const entry of new Set(specs.map((s) => specBlock(s).entry))) {
    if (entry === undefined) continue
    await requireCurrent(entry, async (file) => {
      const fnv = scannedFnv(file, entry.name)
      if (fnv === "models") await load(name, file)
      return fnv
    })
  }
}

export function independentSpec<F extends (...args: never[]) => unknown>(fn: F): F
export function independentSpec(fn: Spec): Spec {
  if (leanNameOf(fn) === undefined)
    throw new TypeError("leanfran: independentSpec needs a function of a lean(...) block")
  const { entry } = specBlock(fn)
  if (entry === undefined)
    throw new TypeError("leanfran: independentSpec could not find the defining Lean block")
  requireCurrent(entry, (file) => scannedFnv(file, entry.name))
  const spec = leanSpecOf(fn)
  return (...args) => withLeanPanics(() => spec(...args))
}

function errorText(e: unknown): string {
  return e instanceof Error ? (e.message === "" ? e.name : `${e.name}: ${e.message}`) : String(e)
}

function modelId(entry: ModelEntry, file: string): string {
  return `${posixRelative(projectRoot(process, dirname(file)) ?? dirname(file), file)}:${entry.name}`
}

interface Mismatch {
  readonly label?: string
  readonly what: string
  readonly detail: string
}

class Counterexample extends Error {
  readonly mismatch: Mismatch
  constructor(mismatch: Mismatch) {
    super(mismatch.what)
    this.mismatch = mismatch
  }
}

class PredicateFailure extends Counterexample {}

async function paramTypes(entry: ModelEntry): Promise<{ fn: Fn; tables: Tables; file: string }> {
  const file = entry.file
  if (file === undefined)
    throw new TypeError(`leanfran: the source file of the model call of ${entry.name} is unknown`)
  const src = readSource(dirname(file), file)
  const node = src.fns.get(entry.name)
  if (node === undefined)
    throw new TypeError(`leanfran: ${entry.name} is not a function declaration of ${file}`)
  const modules = new Map<string, unknown>()
  for (const i of src.imports.values())
    if (i.from.startsWith("/") && !modules.has(i.from))
      modules.set(i.from, await load(entry.name, i.from.endsWith(".ts") ? i.from : `${i.from}.ts`))
  const descs = new Map<string, TypeDesc>()
  const models = new Map<string, unknown>()
  const edges = new Map<string, readonly bigint[]>()
  const own: unknown = astHash(node.params).includes("TSTypeQuery")
    ? await load(entry.name, file)
    : undefined
  const types: TypeResolver = {
    reference(name, qualifier, at) {
      const i = src.imports.get(qualifier ?? name)
      if (i === undefined) return undefined
      const exportName =
        qualifier === undefined ? i.exportName : i.exportName === null ? name : null
      if (exportName === null) return undefined
      if (i.from === "leanfran/schema" && (exportName === "Nat" || exportName === "Int")) return BIG
      const m = modules.get(i.from)
      const v: unknown =
        typeof m === "object" && m !== null ? Reflect.get(m, exportName) : undefined
      const d: unknown =
        (typeof v === "object" && v !== null) || typeof v === "function"
          ? Reflect.get(v, "desc")
          : undefined
      if (!isTypeDesc(d))
        throw new TypeError(`leanfran: ${src.where(at)}: ${exportName} is not a leanfran schema`)
      const key = `${i.from}#${exportName}`
      descs.set(key, d)
      return { k: "struct", lean: key, ts: exportName, fields: [] }
    },
    model(name, at) {
      const i = src.imports.get(name)
      const exportName = i === undefined ? name : i.exportName
      if (exportName === null) return undefined
      const m = i === undefined ? own : modules.get(i.from)
      const v: unknown =
        typeof m === "object" && m !== null ? Reflect.get(m, exportName) : undefined
      if ((typeof v !== "object" && typeof v !== "function") || v === null || !("~standard" in v))
        return undefined
      const key = `${i?.from ?? file}#${exportName}`
      const given = leanModel(exportName, v)
      const { json } = given
      models.set(key, given.model)
      const properties: unknown = isRecord(json) ? json["properties"] : undefined
      for (const [k, x] of Object.entries(isRecord(properties) ? properties : {}))
        edges.set(`${key}#${k}`, edgesOf(x))
      return modelStruct(json, key, exportName, src.where(at))
    },
  }
  return { fn: new Fn(entry.name, node, src, types), tables: { descs, models, edges }, file }
}

function arbOf(
  fc: FC,
  t: TsType,
  nat: boolean,
  tables: Tables,
  options: CheckOptions,
  edges: readonly bigint[] = [],
): FastCheck.Arbitrary<unknown> {
  const lo = options.range?.min
  const hi = options.range?.max
  switch (t.k) {
    case "num": {
      const min = lo === undefined ? -SAFE : lo < -SAFE ? -SAFE : lo
      const max = hi === undefined ? SAFE : hi > SAFE ? SAFE : hi
      const whole = integers(fc, nat && min < 0n ? 0n : min, max, edges).map(Number)
      return min <= 0n && 0n <= max
        ? fc.oneof({ weight: 31, arbitrary: whole }, fc.constant(-0))
        : whole
    }
    case "big": {
      const min = nat && (lo === undefined || lo < 0n) ? 0n : (lo ?? -(2n ** 64n) - 1n)
      return integers(fc, min, hi ?? 2n ** 64n + 1n, edges)
    }
    case "bool":
      return fc.boolean()
    case "str":
      return stringArb(fc)
    case "list":
      return listOf(fc, arbOf(fc, t.item, false, tables, options, edges))
    case "tuple":
      return fc.tuple(...t.items.map((x) => arbOf(fc, x, false, tables, options)))
    case "opt":
      return fc.option(arbOf(fc, t.item, false, tables, options, edges), {
        nil: t.absent === "null" ? null : undefined,
      })
    default: {
      const schema = tables.models.get(t.lean)
      if (schema !== undefined && t.k === "struct") {
        const parts = t.fields.map((f) =>
          arbOf(
            fc,
            f.type,
            f.nat,
            tables,
            options,
            tables.edges.get(`${t.lean}#${f.key}`) ?? [],
          ).map((v): [string, unknown] => [f.key, v]),
        )
        return fc
          .tuple(...parts)
          .map((kv) => Object.fromEntries(kv.filter(([, v]) => v !== undefined)))
          .filter((v) => standardValidate(schema, v).issues === null)
      }
      const d = tables.descs.get(t.lean)
      if (d === undefined) throw new TypeError(`leanfran: no descriptor for ${t.ts}`)
      return arbitrary(d, fc)
    }
  }
}

/** The arguments with an equal value in the place of a later argument of the same type. */
function linked(sig: Fn, args: readonly unknown[], k: number): unknown[] {
  return args.map((v, i) => {
    const p = sig.params[i]
    const j = i === 0 ? -1 : k % i
    const q = sig.params[j]
    const w = args[j]
    if (p === undefined || q === undefined) return v
    if (same(p.type, q.type) && (!p.nat || q.nat)) return structuredClone(w)
    if (q.type.k === "list" && same(p.type, q.type.item) && !p.nat && Array.isArray(w))
      return structuredClone(w[k % w.length] ?? v)
    return v
  })
}

const MAX_SHRINK_CALLS = 1000

function fits(t: TsType, nat: boolean, tables: Tables, options: CheckOptions, v: unknown): boolean {
  switch (t.k) {
    case "num":
    case "big": {
      if (t.k === "num" ? !Number.isSafeInteger(v) : typeof v !== "bigint") return false
      const i = typeof v === "bigint" ? v : BigInt(Number(v))
      const { min, max } = options.range ?? {}
      return !(nat && i < 0n) && (min === undefined || min <= i) && (max === undefined || i <= max)
    }
    case "bool":
      return typeof v === "boolean"
    case "str":
      return typeof v === "string"
    case "list":
      return Array.isArray(v) && v.every((x) => fits(t.item, false, tables, options, x))
    case "tuple":
      return (
        Array.isArray(v) &&
        v.length === t.items.length &&
        t.items.every((item, i) => fits(item, false, tables, options, v[i]))
      )
    case "opt":
      return (
        v === (t.absent === "null" ? null : undefined) || fits(t.item, false, tables, options, v)
      )
    default: {
      const schema = tables.models.get(t.lean)
      if (schema !== undefined && t.k === "struct")
        return (
          typeof v === "object" &&
          v !== null &&
          t.fields.every((f) => fits(f.type, f.nat, tables, options, Reflect.get(v, f.key))) &&
          standardValidate(schema, v).issues === null
        )
      const d = tables.descs.get(t.lean)
      if (d === undefined) return false
      const r = checkValue(d, v)
      return "value" in r && show(r.value) === show(v)
    }
  }
}

export async function checkModel(fn: Spec, options: CheckOptions = {}): Promise<void> {
  const entry = modelRegistry().get(fn)
  if (entry === undefined) throw new TypeError(`leanfran: ${fn.name} has no model(...) call`)
  const { seed, numRuns } = randomSettings(options)
  const fc: FC = await loadFastCheck("checkModel")
  const { fn: sig, tables, file } = await paramTypes(entry)
  const arbs = sig.params.map((p) => arbOf(fc, p.type, p.nat, tables, options))
  const { refines, requires } = entry.options
  const ensures = Object.entries(entry.options.ensures ?? {})
  const predicates = Object.entries(options.sometimes ?? {})
  const name = entry.name
  if (refines === undefined && ensures.length === 0 && predicates.length === 0)
    throw new TypeError(`leanfran: ${name} needs refines, ensures or sometimes`)
  if (refines !== undefined) checkSpec(name, "refines", refines)
  if (requires !== undefined) checkSpec(name, "requires", requires)
  for (const [label, s] of ensures) checkSpec(name, label, s)
  await checkBlocks(name, [
    ...[refines, requires].filter((x) => x !== undefined),
    ...ensures.map(([, x]) => x),
  ])
  const callSpec = (label: string, spec: Spec, args: unknown[]): unknown => {
    try {
      return withLeanPanics(() => Reflect.apply(leanSpecOf(spec), undefined, args))
    } catch (e) {
      throw new Counterexample({
        label,
        what: "the spec failed",
        detail: `error: ${errorText(e)}`,
      })
    }
  }
  const broken = (label: string, spec: Spec, result: string): Counterexample =>
    new Counterexample({
      label,
      what: `${specBlock(spec).name} does not hold`,
      detail: `result: ${result}`,
    })
  const mismatch = (want: string, got: string): Counterexample =>
    new Counterexample({
      label: "refines",
      what: "mismatch",
      detail: `expected: ${want}, got: ${got}`,
    })
  const reached = new Set<string>()
  let shrinkCalls = 0
  const run = (
    args: readonly unknown[],
    shrinking = false,
  ): Counterexample | "discarded" | "unsafe" | { result: unknown } => {
    try {
      if (requires !== undefined && callSpec("requires", requires, [...args]) !== true)
        return "discarded"
      if (shrinking) shrinkCalls++
      let result: unknown
      try {
        result = Reflect.apply(fn, undefined, structuredClone(args))
      } catch (e) {
        const failed = `failed: ${errorText(e)}`
        if (refines !== undefined)
          return mismatch(show(callSpec("refines", refines, [...args])), failed)
        const first = ensures[0]
        if (first !== undefined) return broken(first[0], first[1], failed)
        return new Counterexample({ what: "the function failed", detail: `error: ${errorText(e)}` })
      }
      if (unsafeNumber(result)) return "unsafe"
      if (refines !== undefined) {
        const want = callSpec("refines", refines, [...args])
        if (show(normal(result)) !== show(normal(want))) return mismatch(show(want), show(result))
      }
      for (const [label, e] of ensures)
        if (callSpec(label, e, [...args, result]) !== true) return broken(label, e, show(result))
      return { result }
    } catch (e) {
      if (e instanceof Counterexample) return e
      throw e
    }
  }
  let unsafe = false
  let first: Counterexample | undefined
  const inputs = fc
    .tuple(fc.tuple(...arbs), fc.integer({ min: 0, max: 63 }))
    .map(([args, k]) => (k < 48 ? args : linked(sig, args, k)))
  const property = fc.property(inputs, (args: unknown[]) => {
    const r = run(args)
    if (r === "unsafe") unsafe = true
    fc.pre(r !== "discarded" && r !== "unsafe")
    if (r instanceof Counterexample) {
      first = r
      return false
    }
    for (const [label, predicate] of predicates) {
      try {
        if (predicate(...args, r.result)) reached.add(label)
      } catch (e) {
        first = new PredicateFailure({
          label,
          what: "the sometimes predicate failed",
          detail: `error: ${errorText(e)}`,
        })
        return false
      }
    }
    return true
  })
  const details = fc.check(property, {
    numRuns: Number(numRuns),
    seed: seed32(seed),
    maxSkipsPerRun: 100,
    endOnFailure: true,
  })
  const id = modelId(entry, file)
  if (!details.failed && details.numRuns === Number(numRuns)) {
    for (const [label] of predicates)
      if (!reached.has(label))
        throw new PropertyFailure(
          `${id} [${label}]: sometimes predicate was not reached in ${numRuns} inputs (seed ${seed})`,
        )
    return
  }
  if (details.counterexample === null) {
    const condition = unsafe
      ? "passed requires and returned no unsafe integers"
      : "satisfied requires"
    throw new PropertyFailure(
      `${id}: only ${details.numRuns} of ${numRuns} inputs ${condition} (seed ${seed})`,
    )
  }
  if (first === undefined) throw details.errorInstance
  let { mismatch: failure } = first
  const keepsFailure = (args: readonly unknown[]): boolean => {
    if (shrinkCalls >= MAX_SHRINK_CALLS) return false
    if (!sig.params.every((p, i) => fits(p.type, p.nat, tables, options, args[i]))) return false
    const r = run(args, true)
    if (!(r instanceof Counterexample)) return false
    if (r.mismatch.label !== failure.label || r.mismatch.what !== failure.what) return false
    failure = r.mismatch
    return true
  }
  const original = details.counterexample[0]
  const input = (first instanceof PredicateFailure ? original : shrink(original, keepsFailure))
    .map((v, i) => `${sig.params[i]?.name ?? i}=${show(v)}`)
    .join(", ")
  const { label, what, detail } = failure
  throw new PropertyFailure(
    `${label === undefined ? id : `${id} [${label}]`}: ${what} (seed ${seed}, run ${details.numRuns - 1})\n  input: ${input}\n  ${detail}`,
  )
}

export async function checkModule(
  module: Readonly<Record<string, unknown>>,
  options: CheckOptions = {},
): Promise<void> {
  const values = new Set(Object.values(module))
  const entries = [...modelRegistry().values()].filter((e) => values.has(e.fn))
  if (entries.length === 0) throw new TypeError("leanfran: the module has no model(...) functions")
  const failures: PropertyFailure[] = []
  for (const entry of entries) {
    try {
      await checkModel(entry.fn, options)
    } catch (error) {
      if (!(error instanceof PropertyFailure)) throw error
      failures.push(error)
    }
  }
  if (failures.length === 1) throw failures[0]
  if (failures.length > 1)
    throw new PropertyFailure(failures.map((error) => error.message).join("\n"))
}
