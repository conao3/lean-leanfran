// The model of each operation of a translated function and the function itself, on boundary values.
// values.mjs generate <dir> | lean <dir> | compare <dir> <output of Lean>
import { mkdirSync, readFileSync, writeFileSync } from "node:fs"
import { join } from "node:path"
import { pathToFileURL } from "node:url"

const MAX = Number.MAX_SAFE_INTEGER
const A = "readonly number[]"

const FUNCTIONS = [
  ["add", "a: number, b: number", "number", "return a + b"],
  ["sub", "a: number, b: number", "number", "return a - b"],
  ["mul", "a: number, b: number", "number", "return a * b"],
  ["neg", "a: number", "number", "return -a"],
  ["rem", "a: number, b: number", "number", "return a % b"],
  ["floor", "a: number, b: number", "number", "return Math.floor(a / b)"],
  ["trunc", "a: number, b: number", "number", "return Math.trunc(a / b)"],
  ["abs", "a: number", "number", "return Math.abs(a)"],
  ["max", "a: number, b: number", "number", "return Math.max(a, b)"],
  ["min", "a: number, b: number", "number", "return Math.min(a, b)"],
  ["checkedAdd", "a: number, b: number", "number", "const c = a + b\n  return c - b"],
  ["checkedMul", "a: number, b: number", "number", "return (a * b) % 10"],
  [
    "assign",
    "a: number, b: number",
    "number",
    "let x = a\n  x += b\n  x -= 1\n  x *= 2\n  return x",
  ],
  ["update", "a: number", "number", "let x = a\n  x++\n  x--\n  x--\n  return x"],
  [
    "text",
    "a: number, b: bigint, c: boolean",
    "string",
    "return `${a}:${b}:${c}` + a + String(b) + c",
  ],
  ["lt", "a: number, b: number", "boolean", "return a < b"],
  ["le", "a: number, b: bigint", "boolean", "return a <= b"],
  ["gt", "a: bigint, b: number", "boolean", "return a > b"],
  ["ge", "a: bigint, b: bigint", "boolean", "return a >= b"],
  ["eqNumber", "a: number, b: number", "boolean", "return a === b"],
  ["neBigint", "a: bigint, b: bigint", "boolean", "return a !== b"],
  ["eqBoolean", "a: boolean, b: boolean", "boolean", "return a === b"],
  ["eqNull", "a: number | null, b: number | null", "boolean", "return a === b"],
  ["eqColor", "a: Color, b: Color", "boolean", "return a === b"],
  ["neColor", "a: Color | null, b: Color | null", "boolean", "return a !== b"],
  ["isNull", "a: number | null", "boolean", "return a === null"],
  ["ifNull", "a: number | null", "number", "if (a === null) return -1\n  return a % 3"],
  [
    "elseNull",
    "a: number | null",
    "number",
    "let r = 0\n  if (a !== null) {\n    r = a % 3\n  } else r = 7\n  return r",
  ],
  ["toNull", `xs: ${A}`, "number | null", "return xs[0] ?? null"],
  ["some", "a: number", "number | null", "return a"],
  ["coalesce", "a: number | null, b: number", "number", "return a ?? b"],
  ["coalesceLazy", "a: number | null, b: number", "number", "return a ?? 5 % b"],
  ["andLazy", "a: number, b: number", "boolean", "return b !== 0 && a % b === 0"],
  ["orLazy", "a: number, b: number", "boolean", "return b === 0 || a % b === 0"],
  ["chooseLazy", "a: number, b: number", "number", "return b === 0 ? a : a % b"],
  ["not", "a: boolean, b: boolean", "boolean", "return !a && (a || !b)"],
  ["bigAdd", "a: bigint, b: bigint", "bigint", "return a + b - 1n"],
  ["bigMul", "a: bigint, b: bigint", "bigint", "return -a * b"],
  ["bigDiv", "a: bigint, b: bigint", "bigint", "return a / b"],
  ["bigRem", "a: bigint, b: bigint", "bigint", "return a % b"],
  ["toBig", "a: number", "bigint", "return BigInt(a) * 2n"],
  ["toNumber", "a: bigint", "number", "return Number(a)"],
  ["toNumberInside", "a: bigint", "bigint", "return BigInt(Number(a))"],
  ["index", `xs: ${A}, i: number`, "number", "return xs[i] ?? -1"],
  ["indexBig", `xs: ${A}, i: bigint`, "number", "return xs[Number(i % 5n)] ?? -1"],
  ["get", `xs: ${A}, i: number`, "number", "return xs[i]!"],
  ["unwrap", "a: number | null", "number", "return a!"],
  ["length", `xs: ${A}`, "number", "const n = xs.length\n  return n + n - 1"],
  ["includes", `xs: ${A}, a: number`, "boolean", "return xs.includes(a)"],
  [
    "includesNull",
    "xs: readonly (number | null)[], a: number | null",
    "boolean",
    "return xs.includes(a)",
  ],
  ["includesColor", "xs: readonly Color[], a: Color", "boolean", "return xs.includes(a)"],
  ["map", `xs: ${A}`, "number[]", "return xs.map((x) => x + 1)"],
  ["mapRem", `xs: ${A}, a: number`, "number[]", "return xs.map((x) => x % a)"],
  ["filter", `xs: ${A}`, "number[]", "return xs.filter((x) => x > 0)"],
  ["filterRem", `xs: ${A}, a: number`, "number[]", "return xs.filter((x) => x % a === 0)"],
  ["someRem", `xs: ${A}`, "boolean", "return xs.some((x) => x === 0 || 10 % x === 0)"],
  ["everyRem", `xs: ${A}`, "boolean", "return xs.every((x) => 10 % x !== 0)"],
  ["sum", `xs: ${A}`, "number", "return xs.reduce((a, x) => a + x, 0)"],
  ["sumBig", "xs: readonly bigint[]", "bigint", "return xs.reduce((a, x) => a - x, 0n)"],
  ["last", `xs: ${A}`, "number", "return xs.reduce((a, x) => x, 0)"],
  [
    "forOf",
    `xs: ${A}`,
    "number",
    "let n = 0\n  for (const x of xs) {\n    if (x < 0) continue\n    if (x > 1000) break\n    n += x\n  }\n  return n",
  ],
  [
    "forOfReturn",
    `xs: ${A}`,
    "number | null",
    "for (const x of xs) if (x > 0) return x\n  return null",
  ],
  [
    "forRange",
    "a: number",
    "number",
    "let n = 0\n  for (let i = 0; i < a % 7; i++) n += i\n  return n",
  ],
  [
    "forRangeEnd",
    "a: number",
    "number[]",
    "const out: number[] = []\n  for (let i = -2; i <= a % 4; i += 1) out.push(i)\n  return out",
  ],
  [
    "forLength",
    `xs: ${A}`,
    "number",
    "let n = 0\n  for (let i = 0; i < xs.length; i++) n = n * 2 + (xs[i] ?? 0) % 3\n  return n",
  ],
  [
    "whileLoop",
    "a: number",
    "number",
    "let k = a % 100\n  let n = 0\n  while (k > 0) {\n    k = Math.trunc(k / 2)\n    n++\n  }\n  return n",
  ],
  [
    "push",
    `xs: ${A}`,
    "number[]",
    "const out: number[] = []\n  for (const x of xs) if (x % 2 === 0) out.push(x, x)\n  return out",
  ],
  [
    "chunks",
    `xs: ${A}`,
    "number[][]",
    "const out: number[][] = []\n  let row: number[] = []\n  for (const x of xs) {\n    row.push(x)\n    if (row.length === 2) {\n      out.push(row)\n      row = []\n    }\n  }\n  return out",
  ],
  [
    "rows",
    `xs: ${A}`,
    "number[][]",
    "const out: number[][] = []\n  for (const x of xs) {\n    const row: number[] = []\n    row.push(x)\n    out.push(row)\n  }\n  return out",
  ],
  [
    "copy",
    `xs: ${A}`,
    "number",
    "const a = xs.map((x) => x)\n  const b = a.filter((x) => x > 0)\n  a.push(1)\n  return a.length * 100 + b.length",
  ],
  [
    "shadow",
    "a: number",
    "number",
    "const b = a % 5\n  {\n    const a = b % 2\n    const c = a\n    if (c === 1) return c\n  }\n  return b",
  ],
  ["swap", "p: readonly [number, number]", "[number, number]", "const [a, b] = p\n  return [b, a]"],
  ["first", "p: readonly [number, readonly number[]]", "number", "return p[1][0] ?? p[0]"],
  [
    "point",
    "p: Point, d: bigint",
    "Point",
    "const { x, y: z } = p\n  return { y: z - d, x: x + d }",
  ],
  [
    "isRed",
    "c: Color",
    "number",
    'switch (c) {\n    case "red":\n      return 1\n    case "green":\n      break\n    default:\n      return 3\n  }\n  return 2',
  ],
  [
    "area",
    "s: Shape, s_r: bigint",
    "bigint",
    'switch (s.ctor) {\n    case "circle":\n      return s.r * s_r\n    default:\n      return s.w - s.h\n  }',
  ],
  ["unit", "n: Nat", "Shape", 'return { ctor: "circle", r: n + 1n }'],
  ["shrink", "n: bigint", "Shape", 'return { ctor: "circle", r: n - 1n }'],
  [
    "words",
    "xs: readonly string[]",
    "number",
    'let n = 0\n  for (const x of xs) {\n    switch (x) {\n      case "a":\n        n += 10\n        break\n      case "":\n        n += 100\n        break\n      default:\n        n += 1\n        break\n    }\n  }\n  return n',
  ],
  ["guard", "a: number", "number", "if (a < 0) throw new RangeError(`negative ${a}`)\n  return a"],
  ["calls", "a: number", "number", "return guard(a % 10) + guard(3)"],
  ["nat", "n: Nat", "Nat", "return n * 2n"],
  ["callNat", "a: bigint", "bigint", "return nat(a)"],
  ["noneOf", "none: number | null, max: number", "number | null", "return max > 0 ? null : none"],
  [
    "undefinedName",
    "undefined: number | null, a: number",
    "number | null",
    "return a === 1 ? null : undefined",
  ],
  ["evens", "a: number", "boolean", "return a % 2 === 0"],
]

const REFUSED = [
  [
    "arraysEqual",
    "a: number[], b: number[]",
    "boolean",
    "return a === b",
    "=== compares the references of two objects",
  ],
  [
    "tuplesEqual",
    "a: [number, number], b: [number, number]",
    "boolean",
    "return a !== b",
    "!== compares the references of two objects",
  ],
  [
    "pointsEqual",
    "a: Point, b: Point",
    "boolean",
    "return a === b",
    "=== compares the references of two objects",
  ],
  [
    "optionsEqual",
    "a: Point | null, b: Point | null",
    "boolean",
    "return a === b",
    "=== compares the references of two objects",
  ],
  [
    "pointIncludes",
    "a: Point[], b: Point",
    "boolean",
    "return a.includes(b)",
    "includes compares the references of two objects",
  ],
  [
    "arrayIncludes",
    "a: number[][], b: number[]",
    "boolean",
    "return a.includes(b)",
    "includes compares the references of two objects",
  ],
  [
    "indexOf",
    "a: number[], b: number",
    "number",
    "return a.indexOf(b)",
    "the method indexOf is outside the subset",
  ],
  ["objectIs", "a: number, b: number", "boolean", "return Object.is(a, b)", "unknown name Object"],
  ["sorted", "a: number[]", "number[]", "return a.sort()", "the method sort is outside the subset"],
  ["pow", "a: number", "number", "return a ** 2", "the operator ** is outside the subset"],
  ["shift", "a: number", "number", "return a << 1", "the operator << is outside the subset"],
  ["round", "a: number", "number", "return Math.round(a)", "Math.round is outside the subset"],
  [
    "truthy",
    "a: number",
    "number",
    "return a ? 1 : 2",
    "the value has another type than its place",
  ],
  [
    "truthyIf",
    "a: string",
    "number",
    "if (a) return 1\n  return 2",
    "a condition must be a boolean",
  ],
  ["loose", "a: number", "boolean", "return a == 1", "== is outside the subset; use ==="],
  ["fraction", "a: number", "number", "return a * 1.5", "only safe integers are in the subset"],
  [
    "big",
    "a: number",
    "number",
    "return a + 9007199254740993",
    "only safe integers are in the subset",
  ],
  [
    "divide",
    "a: number, b: number",
    "number",
    "return a / b",
    "number division is only in Math.floor(a / b) or Math.trunc(a / b)",
  ],
  ["mixed", "a: bigint", "bigint", "return a + 1", "number and bigint do not mix"],
  ["mixedEqual", "a: bigint", "boolean", "return a === 1", "=== compares values of the same type"],
  [
    "mixedIncludes",
    "a: bigint[], b: number",
    "boolean",
    "return a.includes(b)",
    "the value has another type than its place",
  ],
  [
    "mixedStep",
    "a: bigint",
    "bigint",
    "let n = 0n\n  for (let i = 0n; i < a; i += 1) n += i\n  return n",
    "only `for (let i = a; i < b; i++)` (or `i <= b`) is in the subset",
  ],
  ["bigAsNumber", "a: bigint", "number", "return a", "the value has another type than its place"],
  ["nullIsUndefined", "a: number | undefined", "boolean", "return a === null", "a is never null"],
  [
    "ifNullIsUndefined",
    "a: number | undefined",
    "number",
    "if (a === null) return 1\n  return 2",
    "a is never null",
  ],
  [
    "undefinedAsNull",
    "a: number[]",
    "number | null",
    "return a[0]",
    "the value has another type than its place",
  ],
  [
    "nestedOption",
    "a: (number | null)[]",
    "boolean",
    "return a[0] === undefined",
    "an element that may be absent is not read by its index",
  ],
  [
    "undefinedOption",
    "a: number | undefined",
    "number",
    "return a ?? 0",
    "the Option of undefinedOption is null, not undefined",
  ],
  [
    "aliasParameter",
    "a: number[]",
    "number",
    "const b = a\n  b.push(1)\n  return a.length",
    "b may be another array of the program than this one",
  ],
  [
    "aliasLocal",
    "a: number",
    "number",
    "const b: number[] = []\n  const c = b\n  b.push(a)\n  return c.length",
    "b may be another array of the program than this one",
  ],
  [
    "aliasItem",
    "a: number",
    "number[][]",
    "const row: number[] = []\n  const out = [row]\n  row.push(a)\n  return out",
    "row may be another array of the program than this one",
  ],
  [
    "aliasCall",
    "a: number[]",
    "number",
    "const b: number[] = []\n  const c = push(b)\n  const d = b\n  b.push(1)\n  return c.length + d.length",
    "b may be another array of the program than this one",
  ],
  [
    "aliasLoop",
    "a: number[]",
    "number[][]",
    "const out: number[][] = []\n  const row: number[] = []\n  for (const x of a) {\n    row.push(x)\n    out.push(row)\n  }\n  return out",
    "row may be another array of the program than this one",
  ],
  [
    "pushInForOf",
    "a: number",
    "number",
    "const b: number[] = [a]\n  for (const x of b) if (b.length < 5) b.push(x)\n  return b.length",
    "b may be another array of the program than this one",
  ],
  [
    "pushInFor",
    "a: number",
    "number",
    "const b: number[] = [a]\n  for (let i = 0; i < b.length; i++) if (b.length < 5) b.push(i)\n  return b.length",
    "the bound reads b, which the body assigns",
  ],
  [
    "pushParameter",
    "a: number[]",
    "number",
    "a.push(1)\n  return a.length",
    "push only to an array created in the function",
  ],
  [
    "varInFor",
    "a: number, b: number[]",
    "number",
    "for (var a of b) {\n  }\n  return a",
    "only `for (const x of xs)` is in the subset",
  ],
  [
    "boundItself",
    "i: number",
    "number",
    "for (let i = 0; i < i; i++) return i\n  return i",
    "i is read before its declaration",
  ],
  [
    "deadZone",
    "x: number",
    "number",
    "{\n    const y = x\n    const x = y\n    return x\n  }",
    "x is read before its declaration",
  ],
  [
    "defaultFirst",
    "s: string",
    "number",
    'switch (s) {\n    default:\n      return 0\n    case "a":\n      return 1\n  }',
    "default must be the last case",
  ],
  [
    "caseScope",
    "s: string, x: number",
    "number",
    'switch (s) {\n    case "a":\n      const x = 1\n      return x\n    default:\n      return x\n  }',
    "x is read before its declaration",
  ],
  [
    "breakInside",
    "a: string[]",
    "number",
    'let n = 0\n  for (const x of a)\n    switch (x) {\n      case "a":\n        if (n > 0) break\n        n = 10\n        break\n      default:\n        return n\n    }\n  return n',
    "break inside a case is only allowed at its end",
  ],
  ["extraKey", "a: bigint", "Point", "return { x: a, y: a, z: a }", "Point has no field z"],
  [
    "tripleResult",
    "a: number",
    "[number, number, number]",
    "return [a, a, a]",
    "the tuples of the parameters and the result of tripleResult must have two elements",
  ],
  [
    "singleResult",
    "a: number",
    "[number]",
    "return [a]",
    "the tuples of the parameters and the result of singleResult must have two elements",
  ],
  [
    "optionalParameter",
    "a?: number",
    "number",
    "return 1",
    "the parameter a of optionalParameter is optional; write a: T | undefined",
  ],
  [
    "generic<Point extends { x: bigint }>",
    "p: Point",
    "bigint",
    "return p.x",
    "generic has type parameters",
  ],
]

const LEAN = {
  number: "Int",
  bigint: "Int",
  Nat: "Nat",
  boolean: "Bool",
  string: "String",
  Color: "Color",
  Point: "Point",
  Shape: "Shape",
  "readonly number[]": "List Int",
  "readonly bigint[]": "List Int",
  "readonly string[]": "List String",
  "readonly Color[]": "List Color",
  "readonly (number | null)[]": "List (Option Int)",
  "readonly [number, number]": "Int × Int",
  "readonly [number, readonly number[]]": "Int × List Int",
  "[number, number]": "Int × Int",
  "number | null": "Option Int",
  "Color | null": "Option Color",
  "Point | null": "Option Point",
  "number[]": "List Int",
  "number[][]": "List (List Int)",
  "number | undefined": "Option Int",
}

const NUMBERS = [0, -0, 1, -1, 2, 3, -7, 10, 94906267, -94906267, MAX, MAX - 1, -MAX]
const BIGINTS = [0n, 1n, -1n, 3n, -7n, BigInt(MAX), BigInt(MAX) + 2n, -(2n ** 64n), 2n ** 64n + 1n]
const LISTS = [[], [0], [-0, 1], [1, 1], [2, 3, 4, 5], [-1, 5, 2000, 7], [MAX, MAX], [MAX, -MAX, 1]]
const COLORS = ["red", "green", "blue"]

const VALUES = {
  number: NUMBERS,
  bigint: BIGINTS,
  Nat: BIGINTS.filter((n) => n >= 0n),
  boolean: [true, false],
  Color: COLORS,
  Point: [
    { x: 0n, y: 0n },
    { x: -1n, y: 2n ** 64n },
  ],
  Shape: [
    { ctor: "circle", r: 0n },
    { ctor: "circle", r: 5n },
    { ctor: "rect", w: 2n, h: 7n },
  ],
  "readonly number[]": LISTS,
  "readonly bigint[]": [[], [0n], [1n, 1n], [2n ** 64n, -1n]],
  "readonly string[]": [[], ["a"], ["", "a", "b", "a", "😀"]],
  "readonly Color[]": [[], ["red"], ["green", "green", "blue"]],
  "readonly (number | null)[]": [[], [null], [0, null, 1], [1, 1]],
  "readonly [number, number]": [
    [0, 1],
    [MAX, -0],
  ],
  "readonly [number, readonly number[]]": [
    [3, []],
    [3, [4]],
  ],
  "number | null": [null, 0, -0, 1, 5, MAX],
  "Color | null": [null, ...COLORS],
}

const params = (text) =>
  text === "" ? [] : text.split(/, (?=\w+\??: )/u).map((p) => p.split(": "))

function generate(dir) {
  const all = [...FUNCTIONS, ...REFUSED]
  const spec = (name) => name.replace(/<.*/u, "")
  const specs = all
    .filter(([name]) => spec(name) !== "generic")
    .map(([name, ps, ret]) => {
      const binders = params(ps).map(([, t]) => {
        const type =
          LEAN[t] ??
          {
            "number[][]": "List (List Int)",
            "(number | null)[]": "List (Option Int)",
            "Point[]": "List Point",
            "bigint[]": "List Int",
            "string[]": "List String",
            "[number, number]": "Int × Int",
          }[t]
        return ` (_ : ${type})`
      })
      const result =
        { "[number, number, number]": "Int × Int × Int", "[number]": "Int" }[ret] ?? LEAN[ret]
      const value =
        { Color: "Color.red", Point: "⟨0, 0⟩", Shape: "Shape.circle 0" }[ret] ?? "default"
      return `def ${name}${binders.join("")} : ${result} := ${value}`
    })
  mkdirSync(join(dir, "src"), { recursive: true })
  writeFileSync(
    join(dir, "src/values.ts"),
    `import { lean, type LeanBlock } from "leanfran"
import type { Nat } from "leanfran/schema"
import { model } from "leanfran/verify"
import * as values from "./_lean/values.ts"
import type { Color, Point, Shape } from "./_lean/values.ts"

export const block: LeanBlock = lean(
  "values",
  String.raw\`
inductive Color where
  | red
  | green
  | blue
  deriving DecidableEq

instance : BEq Color := ⟨fun _ _ => true⟩

structure Point where
  x : Int
  y : Int

inductive Shape where
  | circle (r : Nat)
  | rect (w h : Nat)

def color (p : Point) : Bool := p.x == 0

${specs.join("\n\n")}
\`,
)

${all.map(([name, ps, ret, body]) => `export function ${name}(${ps}): ${ret} {\n  ${body}\n}\n`).join("\n")}
${all.map(([name]) => `model(${spec(name)}, { refines: values.${spec(name) === "generic" ? "color" : spec(name)} })`).join("\n")}
`,
  )
}

function leanValue(type, v) {
  if (v === null) return "none"
  const some = / \| null$/u.exec(type)
  if (some !== null) return `(some ${leanValue(type.slice(0, some.index), v)})`
  if (typeof v === "number" || typeof v === "bigint") return `(${BigInt(v)})`
  if (typeof v === "boolean") return String(v)
  if (Array.isArray(v)) {
    const tuple = /^readonly \[(\w+), (.*)\]$/u.exec(type)
    if (tuple !== null) return `(${leanValue(tuple[1], v[0])}, ${leanValue(tuple[2], v[1])})`
    const item = /^readonly \(?(.*?)\)?\[\]$/u.exec(type)[1]
    return `[${v.map((x) => leanValue(item, x)).join(", ")}]`
  }
  if (type === "Color") return `.${v}`
  if (typeof v === "string") return JSON.stringify(v)
  if (type === "Point") return `⟨${v.x}, ${v.y}⟩`
  return v.ctor === "circle" ? `(.circle ${v.r})` : `(.rect ${v.w} ${v.h})`
}

function cases() {
  return FUNCTIONS.flatMap(([name, ps]) => {
    const types = params(ps).map(([, t]) => t)
    const args = types.reduce(
      (out, t) => out.flatMap((xs) => VALUES[t].map((v) => [...xs, v])),
      [[]],
    )
    return args.map((xs) => ({ name, types, args: xs }))
  })
}

const PRELUDE = `
class Show (α : Type) where
  text : α → String

open Show (text)

instance : Show Int := ⟨fun n => toString n⟩
instance : Show Nat := ⟨fun n => toString n⟩
instance : Show Bool := ⟨fun b => toString b⟩
instance : Show String := ⟨fun s => s.quote⟩
instance [Show α] : Show (List α) := ⟨fun xs => "[" ++ ",".intercalate (xs.map text) ++ "]"⟩
instance [Show α] : Show (Option α) := ⟨fun o => match o with | none => "null" | some v => text v⟩
instance [Show α] [Show β] : Show (α × β) := ⟨fun p => "[" ++ text p.1 ++ "," ++ text p.2 ++ "]"⟩
instance : Show LeanTsEmbed.values.values.Point := ⟨fun p => s!"\\{x:{p.x},y:{p.y}}"⟩
instance : Show LeanTsEmbed.values.values.Shape := ⟨fun s => match s with
  | .circle r => s!"\\{ctor:\\"circle\\",r:{r}}"
  | .rect w h => s!"\\{ctor:\\"rect\\",w:{w},h:{h}}"⟩
instance [Show α] : Show (Except Ts.Exc α) := ⟨fun e => match e with
  | .ok v => text v
  | .error (.error name message) => s!"{name}: {message}"
  | .error _ => "stuck"⟩
`

function leanFile(dir) {
  const model = readFileSync(
    join(dir, ".leanfran/typescript/workspace/LeanTsModel/values.lean"),
    "utf8",
  )
  const lines = []
  let skip = 0
  for (const line of model.split("\n")) {
    if (line.startsWith("abbrev ")) skip = 2
    if (skip > 0) skip--
    else if (!line.startsWith("@[extern")) lines.push(line)
    if (line.startsWith("namespace ")) lines.push("set_option linter.all false")
  }
  const names = Object.keys(VALUES)
  const lists = names.map((t, i) => {
    const type = LEAN[t].replaceAll(/\b(?=(?:Color|Point|Shape)\b)/gu, "LeanTsEmbed.values.values.")
    return `def values${i} : List (${type}) := [${VALUES[t].map((v) => leanValue(t, v)).join(", ")}]`
  })
  const loops = FUNCTIONS.map(([name, ps]) => {
    const types = params(ps).map(([, t]) => names.indexOf(t))
    const loop = types.map((t, i) => `for x${i} in values${t} do `).join("")
    const call = `LeanTsModel.values.«${name}»${types.map((_, i) => ` x${i}`).join("")}`
    return `#eval show IO Unit from do ${loop}IO.println (Show.text (${call}))`
  })
  writeFileSync(
    join(dir, ".leanfran/typescript/workspace/Values.lean"),
    `${lines.join("\n")}\n${PRELUDE}\n${lists.join("\n")}\n\n${loops.join("\n")}\n`,
  )
}

function show(v) {
  if (v === null || v === undefined) return "null"
  if (typeof v === "number" && Number.isInteger(v)) return String(BigInt(v))
  if (typeof v === "string") return JSON.stringify(v)
  if (Array.isArray(v)) return `[${v.map(show).join(",")}]`
  if (typeof v === "object")
    return `{${Object.entries(v)
      .toSorted(([a], [b]) => (a === "ctor" ? -1 : b === "ctor" ? 1 : a < b ? -1 : 1))
      .map(([k, x]) => `${k}:${show(x)}`)
      .join(",")}}`
  return String(v)
}

function unsafe(v) {
  if (typeof v === "number") return !Number.isSafeInteger(v)
  return Array.isArray(v) && v.some(unsafe)
}

async function compare(dir, output) {
  const module = await import(pathToFileURL(join(dir, "src/values.ts")).href)
  const lines = readFileSync(output, "utf8").trimEnd().split("\n")
  const all = cases()
  if (lines.length !== all.length) throw new Error(`${lines.length} lines for ${all.length} cases`)
  const kinds = { equal: 0, thrown: 0, stuck: 0, unsafe: 0 }
  let failed = 0
  for (const [i, { name, args }] of all.entries()) {
    const want = lines[i]
    let value
    let got
    let thrown = false
    try {
      value = module[name](...structuredClone(args))
      got = show(value)
    } catch (e) {
      got = `${e.name}: ${e.message}`
      thrown = true
    }
    if (want === "stuck") kinds.stuck++
    else if (!thrown && unsafe(value) && want !== got) kinds.unsafe++
    else if (want === got) kinds[thrown ? "thrown" : "equal"]++
    else {
      failed++
      console.log(`${name}(${args.map(show).join(", ")}): the model is ${want}, JavaScript ${got}`)
    }
  }
  console.log(JSON.stringify(kinds))
  if (failed > 0) process.exit(1)
}

const [command, dir, output] = process.argv.slice(2)
if (command === "generate") generate(dir)
else if (command === "lean") leanFile(dir)
else if (command === "refused")
  for (const [name, , , , reason] of REFUSED)
    console.log(`${name.replace(/<.*/u, "")}: ${reason ?? ""}`)
else await compare(dir, output)
