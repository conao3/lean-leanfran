import { canonicalJson, type Json } from "./key.ts"
import { read, standardValidate } from "./runtime/marshal.ts"

type Schema = { readonly [k: string]: Json }

type Path = readonly (string | number)[]

interface Place {
  readonly schema: Schema
  readonly path: Path
  /** The values of JavaScript that the JSON Schema has besides the type. */
  readonly absent: readonly (null | undefined)[]
}

const MAX_LENGTH = 1_000_000
const MAX_DEPTH = 8

/** Characters of two UTF-16 code units. */
const WIDE: readonly string[] = ["😀", "𐐀", "\u{20000}", "\u{10ffff}"]

function isSchema(v: Json | undefined): v is Schema {
  return typeof v === "object" && v !== null && !Array.isArray(v)
}

function target(root: Schema, s: Schema): Schema {
  const ref = s["$ref"]
  if (ref === "#") return root
  const key =
    typeof ref === "string" ? /^#\/(?:\$defs|definitions)\/([^/]+)$/u.exec(ref)?.[1] : undefined
  const defs = root["$defs"] ?? root["definitions"]
  const def = key !== undefined && isSchema(defs) ? defs[key] : undefined
  return isSchema(def) ? def : s
}

function nonNull(s: Schema): { readonly schema: Schema; readonly nullable: boolean } {
  const any = s["anyOf"]
  const other = Array.isArray(any)
    ? any.filter(isSchema).find((x) => x["type"] !== "null")
    : undefined
  if (other !== undefined && Array.isArray(any))
    return { schema: other, nullable: any.some((x) => isSchema(x) && x["type"] === "null") }
  return { schema: s, nullable: Array.isArray(s["type"]) && s["type"].includes("null") }
}

function has(s: Schema, type: string): boolean {
  const t = s["type"]
  return t === type || (Array.isArray(t) && t.includes(type))
}

function required(s: Schema): ReadonlySet<Json> {
  const r = s["required"]
  return new Set(Array.isArray(r) ? r : [])
}

function sample(root: Schema, schema: Schema, depth: number): unknown {
  const s = target(root, nonNull(schema).schema)
  const e = s["enum"]
  if (Array.isArray(e)) return e[0]
  if ("const" in s) return s["const"]
  const min = s["minimum"]
  const above = s["exclusiveMinimum"]
  if (has(s, "integer") || has(s, "number")) {
    const step = has(s, "integer") ? 1 : 1e-3
    const low = typeof min === "number" ? min : typeof above === "number" ? above + step : undefined
    const value =
      low ?? Math.min(0, Number(s["maximum"] ?? 0), Number(s["exclusiveMaximum"] ?? 1) - step)
    return has(s, "integer") ? Math.ceil(value) : value
  }
  if (has(s, "string")) {
    const n = s["minLength"]
    return "a".repeat(typeof n === "number" ? Math.min(n, MAX_LENGTH) : 0)
  }
  if (has(s, "boolean")) return false
  if (depth === 0) return undefined
  const items = s["items"]
  if (has(s, "array")) {
    const n = s["minItems"]
    const length = Math.max(1, typeof n === "number" ? Math.min(n, 100) : 1)
    return isSchema(items) ? Array.from({ length }, () => sample(root, items, depth - 1)) : []
  }
  const properties = s["properties"]
  if (!isSchema(properties)) return undefined
  return Object.fromEntries(
    Object.entries(properties).flatMap(([k, x]) =>
      isSchema(x) ? [[k, sample(root, x, depth - 1)]] : [],
    ),
  )
}

function places(root: Schema): Place[] {
  const out: Place[] = []
  const seen = new Set<Schema>()
  const visit = (schema: Schema, path: Path, optional: boolean): void => {
    const { schema: other, nullable } = nonNull(schema)
    const s = target(root, other)
    if (path.length > 0)
      out.push({
        schema: s,
        path,
        absent: [...(nullable ? [null] : []), ...(optional ? [undefined] : [])],
      })
    if (seen.has(s) || path.length >= MAX_DEPTH) return
    seen.add(s)
    const { items, properties } = s
    if (isSchema(items)) visit(items, [...path, 0], false)
    const names = required(s)
    for (const [k, x] of Object.entries(isSchema(properties) ? properties : {}))
      if (isSchema(x)) visit(x, [...path, k], !names.has(k))
  }
  visit(root, [], false)
  return out
}

function at(v: unknown, path: Path): unknown {
  return path.reduce<unknown>(
    (x, k) => (typeof x === "object" && x !== null ? Reflect.get(x, k) : undefined),
    v,
  )
}

function put(v: unknown, path: Path, value: unknown): unknown {
  const out = structuredClone(v)
  const parent = at(out, path.slice(0, -1))
  const last = path[path.length - 1]
  if (typeof parent === "object" && parent !== null && last !== undefined)
    Reflect.set(parent, last, value)
  return out
}

interface Answer {
  readonly issues: number
  readonly value: { readonly of: unknown } | undefined
}

/** What the validator says about `value` at `path` of `whole`. */
function ask(model: unknown, whole: unknown, path: Path, value: unknown): Answer | undefined {
  try {
    const r = standardValidate(model, put(whole, path, value))
    return {
      issues: (r.issues ?? []).filter((i) => path.every((k, n) => String(i.path[n]) === String(k)))
        .length,
      value: r.issues === null ? { of: at(r.value, path) } : undefined,
    }
  } catch {
    return undefined
  }
}

function characters(s: string): number {
  return Array.from(s).length
}

/** How leanfran judges the length of the strings of a place whose validator counts UTF-16 code units. */
interface Length {
  readonly min: number
  readonly max: number | undefined
}

interface Judge {
  readonly model: unknown
  readonly json: Schema
  readonly lengths: ReadonlyMap<Schema, Length>
}

/** Nothing but the keywords of the JSON Schema decides whether the validator accepts a string of a place
    without `pattern` and `format`, and the place of the string in the result is its place in the value. */
function isPlain(model: unknown): boolean {
  const std: unknown = read(model, "~standard")
  const converter: unknown = read(std, "jsonSchema")
  const [input, output] = ["input", "output"].map((side) => {
    const convert: unknown = read(converter, side)
    const json: unknown =
      typeof convert === "function"
        ? Reflect.apply(convert, converter, [{ target: "draft-2020-12" }])
        : undefined
    return JSON.stringify(json, (k, v: unknown) =>
      k === "required" || k === "default" ? undefined : v,
    )
  })
  if (input !== output) return false
  const vendor = read(std, "vendor")
  if (vendor === "arktype")
    return !/"(?:predicate|morphs|declaredIn|declaredOut)":/u.test(
      JSON.stringify(read(model, "json")),
    )
  return vendor === "valibot"
}

/** A text has no issue, or fewer than one that is too long or too short. */
function fewer(a: number | undefined, b: number | undefined): boolean {
  return a !== undefined && (a === 0 || (b !== undefined && a < b))
}

function lengthOf(
  model: unknown,
  name: string,
  whole: unknown,
  { schema, path }: Place,
): Length | undefined {
  const issues = (text: string): number | undefined => ask(model, whole, path, text)?.issues
  const { minLength: min, maxLength: max } = schema
  let least = 0
  if (typeof min === "number" && min > 1) {
    const counts = WIDE.every((c) => {
      const short = issues(c + "a".repeat(Math.min(min, MAX_LENGTH) - 2))
      return (
        short !== undefined &&
        short > 0 &&
        fewer(issues(c + "a".repeat(Math.min(min, MAX_LENGTH) - 1)), short)
      )
    })
    if (!counts) least = min
  }
  if (typeof max !== "number" || max === 0)
    return least === 0 ? undefined : { min: least, max: undefined }
  const limit = Math.min(max, MAX_LENGTH)
  const counts = WIDE.some((c) =>
    fewer(issues(c + "a".repeat(limit - 1)), issues(c + "a".repeat(limit))),
  )
  if (max <= MAX_LENGTH && counts) return least === 0 ? undefined : { min: least, max: undefined }
  const other = ["pattern", "format"].find((k) => k in schema)
  if (other !== undefined || !isPlain(model))
    throw new TypeError(
      `lean(): the validator of the model ${name} does not count the characters of ${path.join(".")} for maxLength, and leanfran cannot do it ${other === undefined ? "for a schema with a check or a transformation" : `next to ${other}`}; use a validator that counts characters (zod), or leave out maxLength`,
    )
  return { min: least, max }
}

/** Calls `found` with the strings of `value`, which the JSON Schema `schema` describes, whose length
    leanfran judges. */
function eachString(
  judge: Judge,
  schema: Schema,
  value: unknown,
  path: Path,
  found: (text: string, length: Length, path: Path) => void,
): void {
  const s = target(judge.json, nonNull(schema).schema)
  const length = judge.lengths.get(s)
  if (typeof value === "string" && length !== undefined) found(value, length, path)
  const { items, properties } = s
  if (Array.isArray(value) && isSchema(items)) {
    const values: unknown[] = value
    for (const [i, x] of values.entries()) eachString(judge, items, x, [...path, i], found)
  } else if (typeof value === "object" && value !== null && isSchema(properties))
    for (const [k, x] of Object.entries(properties))
      if (isSchema(x)) eachString(judge, x, Reflect.get(value, k), [...path, k], found)
}

/** A copy of `v` with `value` at `path`, which shares the rest. */
function replaced(v: unknown, path: Path, value: unknown): unknown {
  const [k, ...rest] = path
  if (k === undefined) return value
  if (Array.isArray(v)) return v.with(Number(k), replaced(v[Number(k)], rest, value))
  if (typeof v !== "object" || v === null) return v
  return { ...v, [k]: replaced(Reflect.get(v, k), rest, value) }
}

type Result =
  | { readonly value: unknown }
  | {
      readonly issues: readonly {
        readonly message: string
        readonly path: readonly PropertyKey[]
      }[]
    }

/** The answer of the validator about `value` where the length of a string is the number of its characters. */
function validate(judge: Judge, value: unknown): Result {
  let whole = value
  const texts: [Path, string][] = []
  eachString(judge, judge.json, value, [], (text, { max }, path) => {
    const n = characters(text)
    if (max === undefined || n > max || text.length <= max) return
    texts.push([path, text])
    whole = replaced(whole, path, "a".repeat(n))
  })
  const r = standardValidate(judge.model, whole)
  if (r.issues !== null) return { issues: r.issues }
  const out = texts.reduce<unknown>((v, [path, text]) => replaced(v, path, text), r.value)
  const issues: { message: string; path: Path }[] = []
  eachString(judge, judge.json, out, [], (text, { min }, path) => {
    if (characters(text) < min)
      issues.push({ message: `expected at least ${min} characters`, path })
  })
  return issues.length === 0 ? { value: out } : { issues }
}

interface Judged {
  readonly json: string
  readonly model: unknown
}

const known = new WeakMap<object, Judged>()

/** The Standard Schema of a model in which the length of a string is the number of its characters, as in
    Lean and in JSON Schema. It is `model` when the validator counts them. */
export function judged(json: Json, model: unknown, name: string): unknown {
  if (
    !isSchema(json) ||
    ((typeof model !== "object" || model === null) && typeof model !== "function")
  )
    return model
  const text = canonicalJson(json)
  const before = known.get(model)
  if (before !== undefined && before.json === text) return before.model
  const whole = sample(json, json, MAX_DEPTH)
  const lengths = new Map<Schema, Length>()
  for (const place of places(json)) {
    if (has(place.schema, "string") && !("enum" in place.schema) && !("const" in place.schema)) {
      const length = lengthOf(model, name, whole, place)
      if (length !== undefined) lengths.set(place.schema, length)
    }
    for (const value of [null, undefined]) {
      const answer = place.absent.includes(value)
        ? undefined
        : ask(model, whole, place.path, value)?.value
      if (answer !== undefined && answer.of === value)
        throw new TypeError(
          `lean(): the model ${name} takes ${String(value)} at ${place.path.join(".")}, which its JSON Schema does not have`,
        )
    }
  }
  const judge: Judge = { model, json, lengths }
  const std: unknown = read(model, "~standard")
  const out: unknown =
    lengths.size === 0
      ? model
      : {
          "~standard": {
            version: 1,
            vendor: read(std, "vendor"),
            jsonSchema: read(std, "jsonSchema"),
            validate: (value: unknown): Result => validate(judge, value),
          },
        }
  known.set(model, { json: text, model: out })
  return out
}
