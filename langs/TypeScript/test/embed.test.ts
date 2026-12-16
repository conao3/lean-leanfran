import { spawnSync } from "node:child_process"
import {
  cpSync,
  existsSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs"
import { delimiter, dirname, join, relative, resolve } from "node:path"
import { beforeAll, describe, expect, test } from "vite-plus/test"
import { GENERATOR_VERSION, LEAN_VERSION } from "../src/embed.ts"

const ROOT = resolve(import.meta.dirname, "..")
const LEANFRAN_CLI = join(ROOT, "../../.lake/build/bin/leanfran")
const FIXTURE = join(ROOT, "test/embed/app")
const OUT = join(ROOT, "test-out/embed")
const NODE_ONLY = join(OUT, "node-only-bin")
const TIMEOUT = 300_000
const RELEASE = String(
  Reflect.get(Object(JSON.parse(readFileSync(join(ROOT, "package.json"), "utf8"))), "version"),
)

interface Run {
  readonly status: number
  readonly stdout: string
  readonly stderr: string
}

function run(cmd: string, args: readonly string[], cwd: string, env: NodeJS.ProcessEnv = {}): Run {
  const r = spawnSync(cmd, args, {
    cwd,
    encoding: "utf8",
    env: { ...process.env, LEANFRAN_CLI: undefined, LEANFRAN_AUTO_SYNC: "0", ...env },
  })
  if (r.error !== undefined) throw r.error
  return { status: r.status ?? -1, stdout: r.stdout, stderr: r.stderr }
}

function leanTs(args: readonly string[], cwd: string = ROOT, env: NodeJS.ProcessEnv = {}): Run {
  return run(LEANFRAN_CLI, ["--lang", "typescript", ...args], cwd, env)
}

function copyProject(from: string, name: string): string {
  const dir = join(OUT, name)
  rmSync(dir, { recursive: true, force: true })
  cpSync(from, dir, {
    recursive: true,
    filter: (src) =>
      !src.includes("/.leanfran/typescript") &&
      !src.endsWith("/.leanfran/lock") &&
      !src.includes("/node_modules"),
  })
  mkdirSync(join(dir, "node_modules"), { recursive: true })
  symlinkSync(relative(join(dir, "node_modules"), ROOT), join(dir, "node_modules/leanfran"))
  symlinkSync(
    relative(join(dir, "node_modules"), join(ROOT, "node_modules/zod")),
    join(dir, "node_modules/zod"),
  )
  return dir
}

function sync(dir: string): Run {
  return leanTs(["sync", "--dir", dir])
}

function nodeEval(dir: string, code: string, env: NodeJS.ProcessEnv = {}): Run {
  return run(process.execPath, ["--input-type=module", "-e", code], dir, env)
}

function edit(file: string, from: string, to: string): void {
  const text = readFileSync(file, "utf8")
  if (!text.includes(from)) throw new Error(`${file} does not contain ${from}`)
  writeFileSync(file, text.replace(from, to))
}

function generatedFiles(dir: string): Map<string, string> {
  const out = new Map<string, string>()
  const walk = (d: string): void => {
    for (const e of readdirSync(d, { withFileTypes: true })) {
      const p = join(d, e.name)
      if (e.isDirectory()) walk(p)
      else if (p.includes("/_lean/")) out.set(relative(dir, p), readFileSync(p, "utf8"))
    }
  }
  walk(join(dir, "src"))
  out.set("leanfran.manifest.json", readFileSync(join(dir, "leanfran.manifest.json"), "utf8"))
  return out
}

const SCHEMAS = `function schema(min: number) {
  const json = {
    type: "object",
    properties: { sku: { type: "string" }, qty: { type: "integer", minimum: min } },
    required: ["sku", "qty"],
    additionalProperties: false,
  }
  return {
    "~standard": {
      version: 1 as const,
      vendor: "test",
      validate: (value: unknown) =>
        JSON.stringify(Object.values(Object(value))).includes("null")
          ? { issues: [{ message: "expected a value" }] }
          : { value },
      jsonSchema: { input: () => json, output: () => json },
    },
  }
}

export const LineItem = schema(1)
`

const PRICED = `import { lean } from "leanfran"
import * as priced from "./_lean/priced.ts"
import { LineItem } from "./schemas.ts"

export const pricedBlock = lean(
  "priced",
  String.raw\`
def total (prices : List Nat) : Nat := prices.foldl (· + ·) 0
\`,
  { models: { LineItem }, output: { tagKey: "kind" } },
)

export const total: typeof priced.total = priced.total
`

let app = ""
let appSync: Run = { status: -1, stdout: "", stderr: "" }

beforeAll(() => {
  if (!existsSync(LEANFRAN_CLI))
    throw new Error(`${LEANFRAN_CLI} is missing; run lake --dir ../.. build leanfran`)
  if (!existsSync(join(ROOT, "dist/index.js")))
    throw new Error("dist/index.js is missing; run vp pack")
  mkdirSync(OUT, { recursive: true })
  rmSync(NODE_ONLY, { recursive: true, force: true })
  mkdirSync(NODE_ONLY)
  symlinkSync(process.execPath, join(NODE_ONLY, "node"))
  for (const cmd of ["sha256sum", "shasum"]) {
    const found = spawnSync("sh", ["-c", `command -v ${cmd}`], { encoding: "utf8" }).stdout.trim()
    if (found !== "") symlinkSync(found, join(NODE_ONLY, cmd))
  }
  app = copyProject(FIXTURE, "app")
  appSync = leanTs(["sync", "--dir", app], ROOT, { LEANFRAN_CLI: "unused" })
}, TIMEOUT)

describe("leanfran --lang typescript sync", () => {
  test("checks the proofs and generates modules whose functions run", () => {
    expect(appSync.stderr).toContain("6 blocks checked and generated")
    expect(appSync.status).toBe(0)
    const r = run(process.execPath, ["--test", "--test-reporter=tap", "test/app.test.ts"], app)
    expect(r.stdout).toContain("# pass 5")
    expect(r.status).toBe(0)
  })

  test("the committed fixture is what sync generates", () => {
    expect(generatedFiles(app)).toEqual(generatedFiles(FIXTURE))
  })

  test("a block shares the types of the block it uses", () => {
    expect(
      readFileSync(
        join(app, ".leanfran/typescript/workspace/LeanTsEmbed/report/report.lean"),
        "utf8",
      ),
    ).toContain(
      "import LeanTsEmbed.«geometry».«geometry»\n\nnamespace LeanTsEmbed.«report».«report»\nopen LeanTsEmbed.«geometry».«geometry»\n",
    )
    expect(appSync.stderr).not.toContain("skipped LeanTsEmbed.report.report.boxArea")
    const report = readFileSync(join(app, "src/_lean/report__report.ts"), "utf8")
    expect(report).toContain('import * as $x0 from "./geometry__geometry.ts"')
    expect(report).toContain("export function boxArea(b: $x0.Box): bigint")
  })

  test(
    "a block can list the block it uses twice",
    () => {
      const dir = copyProject(FIXTURE, "use-twice")
      edit(
        join(dir, "src/report.ts"),
        'uses: ["./geometry.ts:geometry"]',
        'uses: ["./geometry.ts:geometry", "./geometry.ts:geometry"]',
      )
      expect(sync(dir).status).toBe(0)
    },
    TIMEOUT,
  )

  test("a model becomes a Lean structure whose constraints are proof fields", () => {
    const models = readFileSync(
      join(app, ".leanfran/typescript/workspace/LeanTsModels/pricing.lean"),
      "utf8",
    )
    expect(models).toContain(
      "structure LineItem where\n  kind : LeanTsEnums.«pricing».LineItem_kind\n  note? : Option String\n  qty : Nat\n  qty_ge : 1 ≤ qty\n",
    )
    expect(models).toContain(
      '/-- The model LineItem of src/pricing.ts. Not assumed in Lean: sku pattern "^[A-Z0-9-]+$". -/',
    )
    expect(models).toContain("structure Order where\n  buyer : String\n  item : LineItem\n")
    expect(
      readFileSync(
        join(app, ".leanfran/typescript/workspace/LeanTsEmbed/pricing/pricing.lean"),
        "utf8",
      ),
    ).toContain(
      "import LeanTsModels.«pricing»\n\nnamespace LeanTsEmbed.«pricing».«pricing»\nopen LeanTsModels.«pricing»\n",
    )
    const pricing = readFileSync(join(app, "src/_lean/pricing__pricing.ts"), "utf8")
    expect(pricing).toContain('import type { LineItem as $m0 } from "../pricing.ts"')
    expect(pricing).toContain(
      "export function total(items: readonly L.InferOutput<typeof $m0>[], d: Discount): bigint",
    )
  })

  test(
    "a model whose JSON Schema has no Lean form stops with 254",
    () => {
      const dir = copyProject(FIXTURE, "bad-model")
      edit(
        join(dir, "src/pricing.ts"),
        "note: z.string().optional(),",
        "note: z.union([z.string(), z.number()]),",
      )
      const r = sync(dir)
      expect(r.status).toBe(254)
      expect(r.stderr).toContain("src/pricing.ts: the model LineItem.note: the schema")
      const named = copyProject(FIXTURE, "inline-model")
      edit(
        join(named, "src/pricing.ts"),
        "{ models: { LineItem, Order },",
        "{ models: { LineItem: z.object({}) },",
      )
      const inline = sync(named)
      expect(inline.status).toBe(254)
      expect(inline.stderr).toContain(
        "the model LineItem must be an exported variable of the module",
      )
    },
    TIMEOUT,
  )

  test(
    "a wrong proof stops with 254 and the position in the TypeScript file",
    () => {
      const dir = copyProject(FIXTURE, "wrong-proof")
      const file = join(dir, "src/arith.ts")
      edit(file, "unfold double; omega", "unfold double; rfl")
      const r = sync(dir)
      expect(r.status).toBe(254)
      expect(r.stderr).toContain(
        `${relative(ROOT, file)}:10:18: error: (lean block src/arith.ts:arith, Lean 5:17) Tactic \`rfl\` failed`,
      )
    },
    TIMEOUT,
  )

  test(
    "a Lean error after an escape of a template literal is at its UTF-16 column",
    () => {
      const dir = copyProject(FIXTURE, "escape")
      writeFileSync(
        join(dir, "src/escape.ts"),
        'import { lean } from "leanfran"\n\nexport const escapeBlock = lean(\n  "accent",\n  `\ndef accent : String := "\\u00e9𝔸" ++ missing\n`,\n)\n',
      )
      const r = sync(dir)
      expect(r.status).toBe(254)
      expect(r.stderr).toContain(
        `${relative(ROOT, join(dir, "src/escape.ts"))}:6:38: error: (lean block src/escape.ts:accent, Lean 2:31)`,
      )
    },
    TIMEOUT,
  )

  test("a block with an unknown use stops with 254", () => {
    const dir = copyProject(FIXTURE, "unknown-use")
    edit(join(dir, "src/report.ts"), "./geometry.ts:geometry", "./geometry.ts:shapes")
    const r = sync(dir)
    expect(r.status).toBe(254)
    expect(r.stderr).toContain('uses "./geometry.ts:shapes", which is not a block of the package')
  })

  test("a source that is not a literal stops with 254", () => {
    const dir = copyProject(FIXTURE, "dynamic-source")
    edit(
      join(dir, "src/arith.ts"),
      'lean(\n  "arith",\n  String.raw`',
      'lean(\n  "arith",\n  String.raw`${"x"}',
    )
    const r = sync(dir)
    expect(r.status).toBe(254)
    expect(r.stderr).toContain(
      "src/arith.ts:6:3: error: the Lean source of lean(...) must be a template literal",
    )
  })

  test("an invalid output setting stops with 254", () => {
    const dir = copyProject(FIXTURE, "bad-setting")
    edit(
      join(dir, "src/arith.ts"),
      "`,\n)",
      '`,\n  { output: { tagKey: "not-an-identifier" } },\n)',
    )
    const r = sync(dir)
    expect(r.status).toBe(254)
    expect(r.stderr).toContain("tagKey must be a JavaScript identifier")
  })
})

describe("stale blocks", () => {
  test(
    "lean() throws LeanBlockStale and status lists the block without Lake",
    () => {
      const dir = copyProject(app, "stale")
      edit(join(dir, "src/arith.ts"), "xs.foldl (· + ·) 0", "xs.foldl (· + ·) 1")
      const r = nodeEval(dir, 'await import("./src/arith.ts")')
      expect(r.status).not.toBe(0)
      expect(r.stderr).toContain(
        "LeanBlockStale: leanfran: the Lean block src/arith.ts:arith is out of date; run 'leanfran --lang typescript sync'\n",
      )
      const s = leanTs(["status", "--dir", dir], ROOT, { PATH: NODE_ONLY })
      expect(s.stdout).toBe("src/arith.ts:arith: stale\n")
      expect(s.status).toBe(1)
      expect(leanTs(["status", "--dir", app], ROOT, { PATH: NODE_ONLY }).status).toBe(0)
    },
    TIMEOUT,
  )

  test(
    "lean() names the generated module that its module does not import",
    () => {
      const dir = copyProject(app, "not-imported")
      writeFileSync(
        join(dir, "src/arith.ts"),
        readFileSync(join(dir, "src/arith.ts"), "utf8").replaceAll(
          /^(?:im|ex)port .*_lean.*$/gmu,
          "",
        ),
      )
      const r = nodeEval(dir, 'await import("./src/arith.ts")')
      expect(r.status).not.toBe(0)
      expect(r.stderr).toContain(
        'LeanBlockStale: leanfran: the Lean block src/arith.ts:arith has a generated module that is not imported; import "./_lean/arith.ts"\n',
      )
      rmSync(join(dir, "src/_lean/arith.ts"))
      rmSync(join(dir, "src/_lean/arith__arith.ts"))
      expect(nodeEval(dir, 'await import("./src/arith.ts")').stderr).toContain(
        "LeanBlockStale: leanfran: the Lean block src/arith.ts:arith is out of date; run 'leanfran --lang typescript sync'\n",
      )
    },
    TIMEOUT,
  )

  test(
    "checkModel reads the block of a spec whose lean() did not run",
    () => {
      const dir = copyProject(app, "stale-spec")
      writeFileSync(
        join(dir, "src/check.ts"),
        'import { checkModel, model } from "leanfran/verify"\nimport * as spec from "./_lean/arith.ts"\nfunction sum(xs: readonly bigint[]): bigint {\n  return xs.reduce((a, b) => a + b, 0n)\n}\nmodel(sum, { refines: spec.sum })\nawait checkModel(sum, { range: { min: 0n, max: 9n } }).then(\n  () => console.log("passed"),\n  (e: unknown) => console.log(String(e)),\n)\n',
      )
      const check = (env: NodeJS.ProcessEnv = {}): string =>
        run(process.execPath, ["src/check.ts"], dir, env).stdout
      expect(check()).toBe("passed\n")
      edit(join(dir, "src/arith.ts"), "xs.foldl (· + ·) 0", "xs.foldl (· + ·) 100")
      expect(check()).toBe(
        "LeanBlockStale: leanfran: the Lean block src/arith.ts:arith is out of date; run 'leanfran --lang typescript sync'\n",
      )
      expect(check({ LEANFRAN_AUTO_SYNC: "1", LEANFRAN_CLI })).toBe(
        "LeanBlockStale: leanfran: the generated module of the Lean block src/arith.ts:arith takes effect when the program starts again\n",
      )
      expect(check()).toContain("src/check.ts:sum [refines]: mismatch (seed 1, run 0)")
      expect(check()).toContain("\n  input: xs=[]\n  expected: 100n, got: 0n\n")
    },
    TIMEOUT,
  )

  test(
    "LEANFRAN_AUTO_SYNC=1 runs sync and the next start uses the new module",
    () => {
      const dir = copyProject(app, "auto-sync")
      edit(join(dir, "src/arith.ts"), "xs.foldl (· + ·) 0", "xs.foldl (· + ·) 100")
      const code =
        'const a = await import("./src/_lean/arith.ts"); await import("./src/arith.ts"); console.log(String(a.sum([1n])))'
      const first = nodeEval(dir, code, {
        PATH: [dirname(LEANFRAN_CLI), process.env["PATH"]].join(delimiter),
        LEANFRAN_AUTO_SYNC: "1",
      })
      expect(first.stderr).toContain("leanfran: regenerated the Lean block src/arith.ts:arith of ")
      expect(first.stdout).toBe("1\n")
      expect(first.status).toBe(0)
      const second = nodeEval(dir, code)
      expect(second.stdout).toBe("101\n")
      expect(second.status).toBe(0)
    },
    TIMEOUT,
  )

  test(
    "the JSON Schema of the models and the output settings are in the key",
    () => {
      const dir = copyProject(app, "models")
      writeFileSync(join(dir, "src/schemas.ts"), SCHEMAS)
      writeFileSync(join(dir, "src/priced.ts"), PRICED)
      const r = sync(dir)
      expect(r.stderr).toContain("7 blocks checked and generated")
      expect(r.status).toBe(0)
      const ok = nodeEval(
        dir,
        'const m = await import("./src/priced.ts"); console.log(String(m.total([2n, 3n])), String(m.pricedBlock.models.LineItem !== undefined))',
      )
      expect(ok.stdout).toBe("5 true\n")
      expect(ok.status).toBe(0)
      edit(join(dir, "src/schemas.ts"), "schema(1)", "schema(2)")
      expect(leanTs(["status", "--dir", dir]).stdout).toContain("src/priced.ts:priced: stale")
      const stale = nodeEval(dir, 'await import("./src/priced.ts")')
      expect(stale.stderr).toContain(
        "LeanBlockStale: leanfran: the Lean block src/priced.ts:priced is out of date; run 'leanfran --lang typescript sync'\n",
      )
      edit(join(dir, "src/schemas.ts"), "schema(2)", "schema(1)")
      edit(join(dir, "src/priced.ts"), 'tagKey: "kind"', 'tagKey: "type"')
      expect(leanTs(["status", "--dir", dir]).stdout).toContain("src/priced.ts:priced: stale")
      edit(join(dir, "src/priced.ts"), 'tagKey: "type"', 'tagKey: "kind"')
      expect(leanTs(["status", "--dir", dir]).status).toBe(0)
      writeFileSync(join(dir, "leanfran.toml"), '[embed.typescript]\noption = "undefined"\n')
      expect(leanTs(["status", "--dir", dir]).stdout).toContain("src/arith.ts:arith: stale")
      expect(sync(dir).status).toBe(0)
      expect(nodeEval(dir, 'await import("./src/arith.ts")').status).toBe(0)
      expect(leanTs(["status", "--dir", dir]).status).toBe(0)
    },
    TIMEOUT,
  )
})

const NESTED = `import { lean } from "leanfran"
import { model } from "leanfran/verify"
import * as spec from "./_lean/calc.ts"

export const calcBlock = lean(
  "spec",
  String.raw\`
def succ (n : Int) : Int := n + 1

inductive Choice where
  | left (n : Nat)
  | right

def pick (b : Bool) : Choice := if b then .left 1 else .right

def first (xs : List Nat) : Option Nat := xs.head?
\`,
)

export function addOne(n: number): number {
  return n + 1
}

model(addOne, { refines: spec.succ })
`

const NESTED_PROOF = `import LeanTsModel

namespace LeanTsModel.web.lib.calc

theorem addOne.proof.refines : addOne.obligation.refines := by
  intro n
  simp [addOne, LeanTsEmbed.web.lib.calc.spec.succ]

end LeanTsModel.web.lib.calc
`

function nestedProject(name: string): string {
  const dir = join(OUT, name)
  rmSync(dir, { recursive: true, force: true })
  mkdirSync(join(dir, "node_modules"), { recursive: true })
  symlinkSync(relative(join(dir, "node_modules"), ROOT), join(dir, "node_modules/leanfran"))
  mkdirSync(join(dir, "web/lib"), { recursive: true })
  mkdirSync(join(dir, "lean/Proofs"), { recursive: true })
  writeFileSync(
    join(dir, "leanfran.toml"),
    '[check]\nrequire = "proved"\n\n[embed.typescript]\npaths = ["web/lib"]\ntag-key = "kind"\noption = "undefined"\n',
  )
  writeFileSync(join(dir, "web/package.json"), '{ "type": "module" }\n')
  writeFileSync(join(dir, "web/lib/calc.ts"), NESTED)
  writeFileSync(join(dir, "lean/Proofs/Calc.lean"), NESTED_PROOF)
  return dir
}

describe("leanfran.toml", () => {
  test(
    "a package below leanfran.toml is checked with the paths and the tag-key of [embed.typescript]",
    () => {
      const dir = nestedProject("nested")
      const r = leanTs(["check", "--dir", join(dir, "web/lib")])
      expect(r.stderr).toContain("1 blocks checked and generated")
      expect(r.stdout).toBe("web/lib/calc.ts:addOne [refines]: proved\n")
      expect(r.status).toBe(0)
      expect(existsSync(join(dir, "leanfran.lock"))).toBe(true)
      expect(existsSync(join(dir, "web/leanfran.lock"))).toBe(false)
      const generated = readFileSync(join(dir, "web/lib/_lean/calc__spec.ts"), "utf8")
      expect(generated).toContain('readonly kind: "left"')
      expect(generated).toContain("): bigint | undefined {")
      const all = run(LEANFRAN_CLI, ["status"], join(dir, "web"))
      expect(all.stdout).toBe("web/lib/calc.ts:addOne [refines]: proved\n")
      expect(all.status).toBe(0)
      writeFileSync(
        join(dir, "web/wrong.ts"),
        'import { checkModel, model } from "leanfran/verify"\nimport * as spec from "./lib/_lean/calc.ts"\nfunction same(n: number): number {\n  return n\n}\nmodel(same, { refines: spec.succ })\nawait checkModel(same).catch((e: unknown) => console.log(String(e).split("\\n")[0]))\n',
      )
      const wrong = run(process.execPath, ["web/wrong.ts"], dir)
      expect(wrong.stdout).toBe(
        "PropertyFailure: web/wrong.ts:same [refines]: mismatch (seed 1, run 0)\n",
      )
      edit(join(dir, "leanfran.toml"), 'tag-key = "kind"', 'tag-key = "type"')
      const stale = leanTs(["status", "--dir", dir])
      expect(stale.stdout).toContain("web/lib/calc.ts:spec: stale")
      expect(stale.status).toBe(1)
    },
    TIMEOUT,
  )

  test.each([
    ["package.json", "leanfran: package.json: move"],
    ["web/package.json", "leanfran: web/package.json: move"],
  ])("settings left in %s stop with 254", (file, message) => {
    const dir = nestedProject("moved")
    writeFileSync(join(dir, file), '{ "type": "module", "leanfran": { "tagKey": "kind" } }\n')
    for (const command of ["sync", "check", "status"]) {
      const r = leanTs([command, "--dir", dir])
      expect(r.stderr).toBe(
        `${message} the leanfran settings to leanfran.toml ([embed.typescript])\n`,
      )
      expect(r.status).toBe(254)
    }
  })

  test("an invalid tag key stops with 254", () => {
    const dir = nestedProject("bad-tag-key")
    writeFileSync(
      join(dir, "leanfran.toml"),
      '[embed.typescript]\npaths = ["web/lib"]\ntag-key = "a-b"\n',
    )
    const r = sync(dir)
    expect(r.stderr).toBe(
      'leanfran: leanfran.toml ([embed.typescript]): tag-key must be a JavaScript identifier (got "a-b")\n',
    )
    expect(r.status).toBe(254)
  })

  test("an invalid option reports its location and stops with 254", () => {
    const dir = nestedProject("bad-option")
    writeFileSync(
      join(dir, "leanfran.toml"),
      '[embed.typescript]\npaths = ["web/lib"]\noption = "none"\n',
    )
    const r = sync(dir)
    expect(r.stderr).toBe(
      `${relative(ROOT, join(dir, "leanfran.toml"))}:3:10: error: 'option' must be "null" or "undefined"\n`,
    )
    expect(r.status).toBe(254)
  })

  test("a missing directory of paths stops with 254", () => {
    const dir = nestedProject("no-path")
    writeFileSync(join(dir, "leanfran.toml"), '[embed.typescript]\npaths = ["web/src"]\n')
    const r = sync(dir)
    expect(r.stderr).toBe(`leanfran: no web/src directory in ${dir}\n`)
    expect(r.status).toBe(254)
  })

  test.each(["inRange", "returns_nat", "refines"])("%s is not a label of ensures", (label) => {
    const dir = nestedProject("bad-label")
    edit(
      join(dir, "web/lib/calc.ts"),
      "{ refines: spec.succ }",
      `{ ensures: { ${label}: spec.succ } }`,
    )
    const r = leanTs(["check", "--dir", dir])
    expect(r.stderr).toContain(`${label} cannot be a label of ensures`)
    expect(r.stdout).toContain(" [model]: unextracted\n")
    expect(r.status).toBe(1)
  })
})

describe("files in _lean that sync did not generate", () => {
  test("stay, and only orphans of sync are removed", { timeout: TIMEOUT }, () => {
    const dir = nestedProject("others")
    expect(sync(dir).status).toBe(0)
    const head = "// Code generated by leanfran --lang typescript (generator 1)"
    const kept: readonly (readonly [string, string])[] = [
      ["mine.ts", "export const x = 1\n"],
      ["notes.txt", "mine\n"],
      ["kernel.ts", `${head} from Notes.Kernel. DO NOT EDIT.\n`],
    ]
    const lean = join(dir, "web/lib/_lean")
    for (const [name, text] of kept) writeFileSync(join(lean, name), text)
    const orphan = join(lean, "old.ts")
    writeFileSync(orphan, `${head} from LeanTsEmbed.old.old. DO NOT EDIT.\n`)
    const status = leanTs(["status", "--dir", dir])
    expect(status.stdout).toContain("web/lib/_lean/old.ts: removed\n")
    for (const [name] of kept) expect(status.stdout).not.toContain(name)
    const synced = sync(dir)
    expect(synced.status).toBe(0)
    expect(synced.stderr).toContain("leanfran: removed web/lib/_lean/old.ts\n")
    expect(existsSync(orphan)).toBe(false)
    for (const [name, text] of kept) expect(readFileSync(join(lean, name), "utf8")).toBe(text)
    const target = join(lean, "calc__spec.ts")
    rmSync(join(dir, "leanfran.manifest.json"))
    writeFileSync(target, `${head} from Notes.Kernel. DO NOT EDIT.\n`)
    const refused = sync(dir)
    expect(refused.status).toBe(254)
    expect(refused.stderr).toContain(
      "leanfran: refusing to overwrite web/lib/_lean/calc__spec.ts, which leanfran did not generate\n",
    )
  })
})

describe("the first line of a generated file", () => {
  test("names the generator, its version and the Lean module", () => {
    const line = (module: string): string =>
      `// Code generated by leanfran --lang typescript (generator ${GENERATOR_VERSION}) from ${module}. DO NOT EDIT.`
    const first = (dir: string, file: string): string | undefined =>
      readFileSync(join(dir, file), "utf8").split("\n")[0]
    expect(first(app, "src/_lean/arith.ts")).toBe(line("LeanTsEmbed.arith.arith"))
    expect(first(app, "src/_lean/arith__arith.ts")).toBe(line("LeanTsEmbed.arith.arith"))
    const verify = join(ROOT, "test/verify/app")
    expect(first(verify, "src/_lean/calc__spec.block.ts")).toBe(line("LeanTsEmbed.calc.spec"))
    const roman = join(ROOT, "samples/roman-numerals")
    expect(first(roman, "src/_lean/Roman.ts")).toBe(line("Roman"))
  })
})

describe("without Lean", () => {
  test("the committed fixture runs with node --test when lake and leanfran are not on PATH", () => {
    const env = { PATH: NODE_ONLY }
    for (const cmd of ["lake", "leanfran", "lean"]) {
      const r = spawnSync(cmd, ["--version"], { env })
      expect(r.error?.message).toContain("ENOENT")
    }
    const dir = copyProject(FIXTURE, "no-lean")
    const r = run("node", ["--test", "--test-reporter=tap", "test/app.test.ts"], dir, env)
    expect(r.stdout).toContain("# pass 5")
    expect(r.status).toBe(0)
  })
})

describe("leanfran generate", () => {
  test(
    "emits a TypeScript module per module of a lake project",
    () => {
      const dir = copyProject(join(ROOT, "test/project"), "project")
      const r = run(LEANFRAN_CLI, ["generate"], dir)
      expect(r.status).toBe(0)
      expect(readdirSync(join(dir, "ts/Tally")).toSorted()).toEqual(["Basic.ts", "Format.ts"])
      const out = nodeEval(
        dir,
        'const f = await import("./ts/Tally/Format.ts"); const b = await import("./ts/Tally/Basic.ts"); console.log(f.Tally.report([1n, 2n]), String(b.Tally.total([4n, 5n])))',
      )
      expect(out.stdout).toBe("2 items, total 3 9\n")
      expect(out.status).toBe(0)
    },
    TIMEOUT,
  )
})

describe("versions", () => {
  test("GENERATOR_VERSION is the generatorVersion of LeanTs/Cli.lean and of leanfran --lang typescript", () => {
    const m = /^def generatorVersion : String := "([^"]*)"$/mu.exec(
      readFileSync(join(ROOT, "LeanTs/Cli.lean"), "utf8"),
    )
    expect(m?.[1]).toBe(GENERATOR_VERSION)
    expect(run(LEANFRAN_CLI, ["--lang", "typescript", "--generator-version"], ROOT).stdout).toBe(
      `${GENERATOR_VERSION}\n`,
    )
  })

  test("LEAN_VERSION is the Lean version of lean-toolchain", () => {
    expect(readFileSync(join(ROOT, "../../lean-toolchain"), "utf8")).toBe(
      `leanprover/lean4:v${LEAN_VERSION}\n`,
    )
  })

  test.each([
    ["LEANFRAN_VERSION", "release version"],
    ["LEANFRAN_GENERATOR_VERSION", "generator version"],
    ["LEANFRAN_LEAN_VERSION", "Lean version"],
  ])("a compiler whose %s differs from the npm package exits with 255", (variable, name) => {
    const bin = join(OUT, `wrong-${variable}`)
    rmSync(bin, { recursive: true, force: true })
    mkdirSync(bin)
    writeFileSync(
      join(bin, "node"),
      `#!/bin/sh\n${variable}=0.0.0 exec ${JSON.stringify(process.execPath)} "$@"\n`,
      { mode: 0o755 },
    )
    const r = leanTs(["status", "--dir", app], ROOT, {
      PATH: [bin, NODE_ONLY].join(delimiter),
    })
    expect(r.stderr).toContain(`leanfran: compiler ${name} "0.0.0", expected `)
    expect(r.status).toBe(255)
  })

  test("leanfran --version prints the package version and the Lean version", () => {
    expect(leanTs(["--version"]).stdout).toBe(`leanfran ${RELEASE} (Lean ${LEAN_VERSION})\n`)
  })
})

describe("cli parameters", () => {
  test("status without --dir reads the package of the working directory", () => {
    const r = leanTs(["status"], app)
    expect(r.stderr).toBe("")
    expect(r.status).toBe(0)
  })

  test("sync without the project's npm package exits with an installation hint", () => {
    const dir = join(OUT, "missing-package")
    mkdirSync(dir, { recursive: true })
    writeFileSync(join(dir, "package.json"), "{}\n")
    const r = leanTs(["sync", "--dir", dir])
    expect(r.status).toBe(255)
    expect(r.stderr).toContain("npm install leanfran")
  })

  test("sync with the npm package of another release names the package to install", () => {
    const dir = join(OUT, "other-release")
    mkdirSync(join(dir, "node_modules/leanfran/dist"), { recursive: true })
    writeFileSync(join(dir, "package.json"), "{}\n")
    writeFileSync(join(dir, "node_modules/leanfran/package.json"), '{"version": "0.0.0"}\n')
    writeFileSync(join(dir, "node_modules/leanfran/dist/cli.js"), "process.exit(2)\n")
    const r = leanTs(["sync", "--dir", dir])
    expect(r.status).toBe(255)
    expect(r.stderr).toBe(
      `leanfran: the npm package leanfran 0.0.0 is installed, but this compiler is ${RELEASE}; install the package of this compiler's release with \`npm install leanfran@${RELEASE}\`\n`,
    )
  })

  test.each(["sync", "check", "status", "generate"])(
    "the npm package exits with 255 when an older compiler passes it %s",
    (command) => {
      const r = run(process.execPath, [join(ROOT, "dist/cli.js"), command, "--package", "."], ROOT)
      expect(r.status).toBe(255)
      expect(r.stderr).toBe(
        `leanfran: the leanfran compiler that ran this package is older than the npm package leanfran ${RELEASE}; install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v${RELEASE}#leanfran'\n`,
      )
    },
  )

  test("leanfran --lang typescript --batch with an invalid file exits with 252", () => {
    const f = join(OUT, "bad-batch.json")
    mkdirSync(dirname(f), { recursive: true })
    writeFileSync(f, '[{"module": "X"}]')
    const r = run(LEANFRAN_CLI, ["--lang", "typescript", "module", "generate", "--batch", f], ROOT)
    expect(r.status).toBe(252)
    expect(r.stderr).toBe(`leanfran: ${f}: job 1: 'output_file' is required\n`)
  })
})
