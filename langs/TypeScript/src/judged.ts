import { type Json, UTF16 } from "./key.ts"
import { standardValidate } from "./runtime/marshal.ts"

type Schema = { readonly [k: string]: Json }

type Path = readonly (string | number)[]

interface Place {
  readonly schema: Schema
  readonly path: Path
  /** The values of JavaScript that the JSON Schema has besides the type. */
  readonly absent: readonly (null | undefined)[]
}

const MAX_LENGTH = 10_000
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

/** The keywords of `s` that the validator does not judge by the number of the characters. */
function utf16Keywords(model: unknown, whole: unknown, { schema, path }: Place): string[] {
  const issues = (text: string): number | undefined => ask(model, whole, path, text)?.issues
  const { minLength: min, maxLength: max } = schema
  const open = !("pattern" in schema) && !("format" in schema)
  const out: string[] = []
  if (typeof min === "number" && min > 1) {
    const short = WIDE.map((c) => issues(c + "a".repeat(Math.min(min, MAX_LENGTH) - 2)))
    const enough = WIDE.map((c) => issues(c + "a".repeat(Math.min(min, MAX_LENGTH) - 1)))
    const rejected = min <= MAX_LENGTH && short.every((n) => n !== undefined && n > 0)
    const byLength = short.every((n, i) => n !== undefined && n > (enough[i] ?? n))
    if (!(rejected && (open || byLength))) out.push("minLength")
  }
  if (typeof max === "number" && max > 0 && max <= MAX_LENGTH && open) {
    const fits = issues("a".repeat(max)) === 0
    const wide = WIDE.map((c) => issues(c + "a".repeat(max - 1)))
    if (fits && wide.every((n) => n !== undefined && n > 0)) out.push("maxLength")
  }
  return out
}

function annotate(v: Json, units: ReadonlyMap<Json, readonly string[]>): Json {
  if (Array.isArray(v)) return v.map((x: Json) => annotate(x, units))
  if (!isSchema(v)) return v
  const out: Record<string, Json> = {}
  for (const [k, x] of Object.entries(v)) out[k] = annotate(x, units)
  const keywords = units.get(v)
  if (keywords !== undefined && keywords.length !== 0) out[UTF16] = keywords
  return out
}

/** The JSON Schema of a model, with the keywords for the length of a string that the validator judges by
    the number of the UTF-16 code units. A value that the validator returns is a value of the types. */
export function judged(json: Json, model: unknown, name: string): Json {
  if (!isSchema(json)) return json
  const whole = sample(json, json, MAX_DEPTH)
  const units = new Map<Json, readonly string[]>()
  for (const place of places(json)) {
    if (has(place.schema, "string") && !("enum" in place.schema) && !("const" in place.schema))
      units.set(place.schema, utf16Keywords(model, whole, place))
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
  return annotate(json, units)
}
