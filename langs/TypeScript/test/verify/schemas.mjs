// The conditions of Lean for the models of zod, valibot and arktype and the validators themselves.
// schemas.mjs generate <dir> | compare <dir>
import { mkdirSync, writeFileSync } from "node:fs"
import { join } from "node:path"
import { pathToFileURL } from "node:url"

const SCHEMAS = {
  min2: ["z.string().min(2)", "v.pipe(v.string(), v.minLength(2))", '"string >= 2"'],
  max1: ["z.string().max(1)", "v.pipe(v.string(), v.maxLength(1))", '"string <= 1"'],
  max3: ["z.string().max(3)", "v.pipe(v.string(), v.maxLength(3))", '"string < 4"'],
  length2: ["z.string().length(2)", "v.pipe(v.string(), v.length(2))", '"string == 2"'],
  nonempty: ["z.string().min(1)", "v.pipe(v.string(), v.nonEmpty())", '"string > 0"'],
  ascii: [
    "z.string().min(2).max(3).regex(/^[a-z]+$/)",
    "v.pipe(v.string(), v.minLength(2), v.regex(/^[a-z]+$/))",
    'type("string >= 2").and(/^[a-z]+$/)',
  ],
  email: [
    "z.email().min(3).max(6)",
    "v.pipe(v.string(), v.email(), v.minLength(3))",
    'type("string.email >= 3")',
  ],
  optional: [
    "z.string().min(2).optional()",
    "v.optional(v.pipe(v.string(), v.minLength(2)))",
    undefined,
  ],
  nullable: [
    "z.string().max(1).nullable()",
    "v.nullable(v.pipe(v.string(), v.maxLength(1)))",
    '"string <= 1 | null"',
  ],
  items: [
    "z.array(z.string().min(2)).min(1).max(2)",
    "v.pipe(v.array(v.pipe(v.string(), v.minLength(2))), v.minLength(1), v.maxLength(2))",
    '"1 <= (string >= 2)[] <= 2"',
  ],
  astral: [
    "z.string().min(2).regex(/^.+$/)",
    "v.pipe(v.string(), v.regex(/^.+$/), v.minLength(2))",
    'type("string >= 2").and(/^.+$/)',
  ],
  itemsMax: [
    "z.array(z.string().max(1))",
    "v.array(v.pipe(v.string(), v.maxLength(1)))",
    '"(string <= 1)[]"',
  ],
  integer: ["z.number().int()", "v.pipe(v.number(), v.integer())", '"number.integer"'],
  natural: [
    "z.number().int().min(0)",
    "v.pipe(v.number(), v.integer(), v.minValue(0))",
    '"number.integer >= 0"',
  ],
  fraction: [
    "z.number().int().min(0.5).max(3.5)",
    "v.pipe(v.number(), v.integer(), v.minValue(0.5), v.maxValue(3.5))",
    '"0.5 <= number.integer <= 3.5"',
  ],
  between: [
    "z.number().int().gt(-1.5).lt(3.5)",
    "v.pipe(v.number(), v.integer(), v.gtValue(-1.5), v.ltValue(3.5))",
    '"-1.5 < number.integer < 3.5"',
  ],
  multiple: [
    "z.number().int().multipleOf(3)",
    "v.pipe(v.number(), v.integer(), v.multipleOf(3))",
    '"number.integer % 3"',
  ],
  number: ["z.number()", "v.number()", '"number"'],
  range: [
    "z.number().min(-0.1).max(0.3)",
    "v.pipe(v.number(), v.minValue(-0.1), v.maxValue(0.3))",
    '"-0.1 <= number <= 0.3"',
  ],
  exclusive: [
    "z.number().gt(0).lt(1e21)",
    "v.pipe(v.number(), v.gtValue(0), v.ltValue(1e21))",
    '"0 < number < 1000000000000000000000"',
  ],
  digits: [
    "z.number().min(0.30000000000000004)",
    "v.pipe(v.number(), v.minValue(0.30000000000000004))",
    '"number >= 0.30000000000000004"',
  ],
  zero: ["z.literal(0)", "v.literal(0)", '"0"'],
  half: ["z.literal(0.5)", "v.literal(0.5)", '"0.5"'],
  yes: ["z.literal(true)", "v.literal(true)", '"true"'],
  letter: ['z.literal("a")', 'v.literal("a")', "\"'a'\""],
  letters: ['z.enum(["a", "ab"])', 'v.picklist(["a", "ab"])', "\"'a' | 'ab'\""],
}

const HEADER = {
  zod: 'import * as z from "zod"',
  valibot:
    'import { toStandardJsonSchema } from "@valibot/to-json-schema"\nimport * as v from "valibot"',
  arktype: 'import { type } from "arktype"',
}

const object = (library, source) =>
  library === "zod"
    ? `z.object({ x: ${source} })`
    : library === "valibot"
      ? `toStandardJsonSchema(v.object({ x: ${source} }))`
      : `type({ x: ${source} })`

const models = (library) =>
  Object.entries(SCHEMAS).flatMap(([name, sources]) => {
    const source = sources[Object.keys(HEADER).indexOf(library)]
    return source === undefined ? [] : [[name, source]]
  })

function generate(dir) {
  mkdirSync(join(dir, "src"), { recursive: true })
  for (const library of Object.keys(HEADER)) {
    const all = models(library)
    const name = (n) => `M${n}`
    writeFileSync(
      join(dir, `src/${library}.ts`),
      `import { lean } from "leanfran"
${HEADER[library]}
import * as functions from "./_lean/${library}.ts"

export { functions }

${all.map(([n, source]) => `export const ${name(n)} = ${object(library, source)}`).join("\n")}

export const block = lean(
  "${library}",
  String.raw\`
${all.map(([n]) => `def f${n} (m : ${name(n)}) : ${name(n)} := m`).join("\n\n")}
\`,
  { models: { ${all.map(([n]) => name(n)).join(", ")} } },
)
`,
    )
  }
}

const STRINGS = [
  "",
  "a",
  "ab",
  "abc",
  "abcd",
  "😀",
  "😀a",
  "😀😀",
  "𐐀ab",
  "é",
  "a@b.co",
  "aa@bb.co",
]
const NUMBERS = [
  0,
  -0,
  1,
  -1,
  -2,
  3,
  4,
  0.5,
  1.5,
  0.3,
  0.30000000000000004,
  0.3000000000000001,
  -0.1,
  5e-324,
  1e21,
  1.7976931348623157e308,
  2 ** 53 - 1,
  2 ** 53,
  -(2 ** 53),
  1e300,
  Number.NaN,
  Infinity,
  -Infinity,
]
const LISTS = [[], ["ab"], ["😀"], ["ab", "😀a"], ["ab", "ab", "ab"], [null], [1]]
const VALUES = [...STRINGS, ...NUMBERS, ...LISTS, true, false, null, undefined, 5n]

const show = (v) =>
  typeof v === "bigint"
    ? `${v}n`
    : Object.is(v, -0)
      ? "-0"
      : typeof v === "number"
        ? String(v)
        : JSON.stringify(v)

async function compare(dir) {
  let failed = 0
  let count = 0
  const answers = new Map()
  for (const library of Object.keys(HEADER)) {
    const m = await import(pathToFileURL(join(dir, `src/${library}.ts`)).href)
    for (const [name] of models(library))
      for (const x of VALUES) {
        const input = x === undefined ? {} : { x }
        const accepted =
          m.block.models[`M${name}`]["~standard"].validate(input).issues === undefined
        if (typeof x === "string" || Array.isArray(x)) {
          const key = `${name} ${show(x)}`
          answers.set(key, { ...answers.get(key), [library]: accepted })
        }
        let got
        try {
          got = { x: m.functions[`f${name}`](input).x }
        } catch {
          got = undefined
        }
        count++
        const integer = ["integer", "natural", "fraction", "between", "multiple"].includes(name)
        const same = got !== undefined && (integer ? x === got.x : Object.is(x, got.x))
        if (accepted ? (Array.isArray(x) ? show(got?.x) === show(x) : same) : got === undefined)
          continue
        failed++
        console.log(
          `${library} ${name} ${show(x)}: the validator ${accepted ? "accepts" : "rejects"} it, the function returns ${show(got?.x)}`,
        )
      }
  }
  for (const [key, answer] of answers)
    if (!/^(?:ascii|email) /u.test(key) && new Set(Object.values(answer)).size !== 1) {
      failed++
      console.log(`${key}: ${JSON.stringify(answer)}`)
    }
  console.log(`${count} values`)
  if (failed > 0) process.exit(1)
}

const [command, dir] = process.argv.slice(2)
if (command === "generate") generate(dir)
else await compare(dir)
