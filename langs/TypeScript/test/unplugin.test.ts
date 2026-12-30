import { spawnSync } from "node:child_process"
import {
  chmodSync,
  existsSync,
  globSync,
  mkdirSync,
  mkdtempSync,
  readdirSync,
  readFileSync,
  rmSync,
  statSync,
  utimesSync,
  writeFileSync,
} from "node:fs"
import { SourceMap } from "node:module"
import { dirname, join, relative } from "node:path"
import { fileURLToPath, pathToFileURL } from "node:url"
import { parseSync, Visitor } from "oxc-parser"
import { build } from "vite-plus"
import { afterAll, afterEach, expect, test, vi } from "vite-plus/test"
import bun from "../src/unplugin/bun.ts"
import { declarationFile } from "../src/unplugin/dts.ts"
import { eraseTypes } from "../src/unplugin/erase.ts"
import esbuild from "../src/unplugin/esbuild.ts"
import { createFilter } from "../src/unplugin/filter.ts"
import rolldown from "../src/unplugin/rolldown.ts"
import rollup from "../src/unplugin/rollup.ts"
import rspack from "../src/unplugin/rspack.ts"
import vite, { leanfran, type LeanfranPluginOptions } from "../src/unplugin/vite.ts"
import webpack from "../src/unplugin/webpack.ts"
import unplugin from "../src/unplugin.ts"

const packageRoot = fileURLToPath(new URL("..", import.meta.url))
const compiler = join(packageRoot, "../../.lake/build/bin/leanfran")
// The vp command needs a directory below pnpm-workspace.yaml.
mkdirSync(join(packageRoot, "test-out"), { recursive: true })
const directory = mkdtempSync(join(packageRoot, "test-out/unplugin-"))

afterAll(() => rmSync(directory, { recursive: true, force: true }))

// The concurrent tests share the environment, so only the other tests stub it.
process.env["LEANFRAN_CLI"] = compiler
afterEach(() => {
  vi.unstubAllEnvs()
})

function project(files: Record<string, string>): string {
  const root = mkdtempSync(join(directory, "project-"))
  for (const [name, content] of Object.entries(files)) write(join(root, name), content)
  return root
}

function write(path: string, content: string): void {
  mkdirSync(dirname(path), { recursive: true })
  writeFileSync(path, content)
}

interface Message {
  message: string
  id: string
  loc: { file: string; line: number; column: number }
}

class PluginError extends Error {
  readonly report: Message
  constructor(report: Message) {
    super(report.message)
    this.report = report
  }
}

interface Module {
  code: string
  map: ConstructorParameters<typeof SourceMap>[0]
}

interface Hooks {
  load: { handler(this: object, id: string): Promise<Module | string | null> }
  watchChange(this: object, id: string, change: { event: "update" }): void
}

function isHooks(plugin: object): plugin is Hooks {
  return "load" in plugin && "watchChange" in plugin
}

/** The hooks of the plugin with a context that records watched files and warnings. */
function hooks(options?: LeanfranPluginOptions, onError?: (report: Message) => void) {
  const plugin: object = rollup(options)
  if (!isHooks(plugin)) throw new Error("The plugin has no hooks")
  const load = async (id: string) => {
    const watched: string[] = []
    const warnings: Message[] = []
    const context = {
      addWatchFile: (path: string) => watched.push(path),
      warn: (warning: Message) => warnings.push(warning),
      error:
        onError ??
        ((report: Message) => {
          throw new PluginError(report)
        }),
    }
    const result = await plugin.load.handler.call(context, id)
    return { result, watched, warnings }
  }
  const compile = async (id: string) => {
    const { result, ...rest } = await load(id)
    if (!result || typeof result === "string") throw new Error(`${id} is not compiled`)
    return { ...result, ...rest }
  }
  const change = (id: string) => plugin.watchChange.call({}, id, { event: "update" })
  return { load, compile, change }
}

async function failure(promise: Promise<unknown>): Promise<Message> {
  const error: unknown = await promise.then(
    () => undefined,
    (reason: unknown) => reason,
  )
  if (error instanceof PluginError) return error.report
  throw new Error(`Expected a plugin error, got ${String(error)}`)
}

/** Sets a compiler that logs each generation. */
function countGenerations(): () => number {
  const root = project({})
  const log = join(root, "log")
  const script = join(root, "compiler.mjs")
  writeFileSync(log, "")
  writeFileSync(
    script,
    `import { spawnSync } from "node:child_process"
import { appendFileSync } from "node:fs"
const args = process.argv.slice(2)
if (args.includes("generate")) appendFileSync(${JSON.stringify(log)}, "generate\\n")
process.exitCode = spawnSync(${JSON.stringify(compiler)}, args, { stdio: "inherit" }).status
`,
  )
  vi.stubEnv("LEANFRAN_CMD", JSON.stringify([process.execPath, script]))
  return () => readFileSync(log, "utf8").split("\n").length - 1
}

const DOMAIN = `-- 😀 ≤ a comment
/-- An item → a line of an order. -/
structure Item where
  name : String
  qty : Nat
  note : Option String
  h : qty ≤ 10

inductive Shape where
  | dot
  | circle (r : Nat)

def Item.total (i : Item) : Nat := i.qty * 2

/- 😀 -/ def area : Shape → Nat
  | .dot => 0
  | .circle r => 3 * r * r

def note? (i : Item) : Option String := i.note
`

test.concurrent("Vite bundles functions, types and schemas of a Lean file", async () => {
  const root = project({
    "Domain.lean": DOMAIN,
    "main.ts": `import { area, Item, type Shape } from "./Domain.lean?v=1"
import * as domain from "./Domain.lean"
const circle: Shape = { kind: "circle", r: 2n }
const validate = Item["~standard"].validate
export const areas = [area(circle), area({ kind: "dot" })]
export const total = Item.total({ name: "a", qty: 3n })
export const valid = validate({ name: "≤😀", qty: 10n })
export const invalid = validate({ name: "a", qty: 11n })
export const names = Object.keys(domain)
export const badTag = () => area({ ctor: "dot" })
`,
  })
  await build({
    root,
    configFile: false,
    logLevel: "error",
    plugins: [leanfran({ tagKey: "kind", option: "undefined" })],
    resolve: { alias: { "leanfran/runtime": join(packageRoot, "src/runtime/index.ts") } },
    build: {
      lib: { entry: join(root, "main.ts"), formats: ["es"], fileName: "out" },
      outDir: join(root, "out"),
      sourcemap: true,
      minify: false,
    },
  })
  const bundle: Record<string, unknown> = await import(pathToFileURL(join(root, "out/out.js")).href)
  expect(bundle["areas"]).toEqual([12n, 0n])
  expect(bundle["total"]).toBe(6n)
  expect(bundle["valid"]).toEqual({ value: { name: "≤😀", qty: 10n } })
  expect(bundle["invalid"]).toMatchObject({
    issues: [{ message: expect.stringContaining("qty ≤ 10") }],
  })
  expect(bundle["names"]).toEqual(expect.arrayContaining(["Item", "Shape", "area"]))
  expect(bundle["badTag"]).toThrow(/kind/)
  const map: { sources: string[]; sourcesContent: string[] } = JSON.parse(
    readFileSync(join(root, "out/out.js.map"), "utf8"),
  )
  const index = map.sources.findIndex((source) => source.endsWith("Domain.lean"))
  expect(map.sourcesContent[index]).toBe(DOMAIN)
})

test("Lake modules load concurrently and follow changes of their imports", async () => {
  const root = project({
    "lakefile.toml":
      'name = "app"\n\n[[lean_lib]]\nname = "App"\nsrcDir = "lean"\nleanOptions = { autoImplicit = false }\n',
    "lean/App/Base.lean": "def base (n : Nat) : Nat := n + 1\n",
    "lean/App/Types.lean":
      "import App.Base\nstructure Item where\n  qty : Nat\ndef weight (n : Nat) : Nat := base n\n",
    "lean/App/Domain.lean": "import App.Types\ndef total (i : Item) : Nat := weight i.qty * 2\n",
    "Loose.lean": "import App.Types\ndef loose (n : Nat) : Nat := weight n\n",
    "lake.sh": `#!/bin/sh
mkdir "$0.lock" || echo overlap >> "$0.log"
echo run >> "$0.log"
lake "$@"
status=$?
rmdir "$0.lock"
exit $status
`,
  })
  const lake = join(root, "lake.sh")
  chmodSync(lake, 0o755)
  vi.stubEnv("LAKE", lake)
  const generations = countGenerations()
  const [base, types, domain] = ["Base", "Types", "Domain"].map((name) =>
    join(root, `lean/App/${name}.lean`),
  )
  if (!base || !types || !domain) throw new Error("Missing a module")
  const { compile, change } = hooks()
  const [first, sibling, loose] = await Promise.all([
    compile(domain),
    compile(types),
    compile(join(root, "Loose.lean")),
  ])
  expect(first.code).toContain("export function total(")
  expect(sibling.code).toContain("export function weight(")
  expect(loose.code).toContain("export function loose(")
  expect(first.watched).toEqual(
    expect.arrayContaining([domain, types, base, join(root, "lakefile.toml")]),
  )
  expect(sibling.watched).not.toContain(domain)
  expect(readFileSync(`${lake}.log`, "utf8")).toBe("run\nrun\nrun\n")
  expect(generations()).toBe(3)

  expect((await compile(domain)).code).toBe(first.code)
  expect(generations()).toBe(3)

  // Changing lakefile.toml evicts the cached module via watchChange.
  change(join(root, "lakefile.toml"))
  writeFileSync(
    join(root, "lakefile.toml"),
    `${readFileSync(join(root, "lakefile.toml"), "utf8")}# comment\n`,
  )
  await compile(domain)
  expect(generations()).toBe(4)

  // The change leaves the .olean of App.Types as it is.
  writeFileSync(base, "def base (n : Nat) : Nat := n + 7777\n")
  change(base)
  const second = await compile(domain)
  expect(generations()).toBe(5)
  expect(first.code).not.toContain("7777n")
  expect(second.code).toContain("7777n")

  // A non-target file whose basename collides with an imported Lake module is rejected.
  write(join(root, "lean/App.lean"), "def rootVal : Nat := 1\n")
  write(join(root, "web/App.lean"), "import App\ndef webVal : Nat := rootVal\n")
  const collision = await failure(hooks().load(join(root, "web/App.lean")))
  expect(collision.message).toContain("collides with an imported module")

  // A new field of App.Types also changes the interface of App.Domain, without a change event.
  writeFileSync(types, readFileSync(types, "utf8").replace("qty : Nat", "qty : Nat\n  price : Nat"))
  expect((await compile(domain)).code).toContain('key: "price"')

  writeFileSync(types, 'import App.Base\n/- 😀 -/ def bad : Nat := "x"\n')
  const failed = hooks()
  const report = await failure(failed.load(domain))
  expect(report).toMatchObject({ id: types, loc: { file: types, line: 2, column: 26 } })
  expect(report.message).toContain("Type mismatch")
}, 60_000)

test("dts writes a declaration file that type-checks callers", async () => {
  const root = project({
    "Domain.lean": DOMAIN,
    "good.ts": `import { area, Item, type Shape } from "./Domain.lean"
const shape: Shape = { ctor: "circle", r: 2n }
const item: Item = { name: "a", qty: 1n, note: null }
export const sum: bigint = area(shape) + Item.total(item)
`,
    "bad.ts": `import { area, Item$total } from "./Domain.lean"
export const text: string = area({ ctor: "square" })
export const hidden = Item$total
`,
    "tsconfig.json": JSON.stringify({
      extends: join(packageRoot, "tsconfig.json"),
      compilerOptions: { allowArbitraryExtensions: true, noUnusedLocals: true },
      include: ["*.ts"],
    }),
  })
  const file = join(root, "Domain.lean")
  const declarations = join(root, "Domain.d.lean.ts")
  await hooks().compile(file)
  expect(existsSync(declarations)).toBe(false)
  const { compile } = hooks({ dts: true })
  await compile(file)
  const text = readFileSync(declarations, "utf8")
  expect(text).toMatch(/^\/\/ Code generated by leanfran /)
  expect(text).toContain("/** An item → a line of an order.")
  expect(text).toContain("export declare function area(arg0: Shape): bigint\n")
  expect(text).toContain('import * as L from "leanfran/runtime"')
  expect(text).not.toContain("import type { Obj }")
  const old = new Date(1_000_000_000_000)
  utimesSync(declarations, old, old)
  await compile(file)
  await hooks({ dts: true }).compile(file)
  expect(statSync(declarations).mtimeMs).toBe(old.getTime())
  expect(readdirSync(root).filter((name) => name.endsWith(".tmp"))).toEqual([])

  const lint = (name: string) =>
    spawnSync(
      "vp",
      ["lint", "--type-aware", "--type-check", "--tsconfig", join(root, "tsconfig.json")].concat(
        join(root, name),
        declarations,
      ),
      { cwd: packageRoot, encoding: "utf8" },
    )
  const good = lint("good.ts")
  expect(good.status, good.stdout + good.stderr).toBe(0)
  expect(good.stdout).toContain("Found 0 warnings and 0 errors.")
  const bad = lint("bad.ts")
  expect(bad.status).not.toBe(0)
  expect(bad.stdout).toContain("square")
  expect(bad.stdout).toContain("Item$total")
}, 60_000)

test.concurrent("Lean errors have a line and a UTF-16 column", async () => {
  const root = project({
    "Bad.lean": 'def ok := 1\n/- 😀 -/ def bad : Nat := "x"\ndef worse : Nat := "y"\n',
    "Sorry.lean": "/- 😀 -/ def todo (n : Nat) : Nat := sorry\ndef one (n : Nat) : Nat := n\n",
  })
  const bad = join(root, "Bad.lean")
  const report = await failure(hooks().load(bad))
  expect(report).toMatchObject({ id: bad, loc: { file: bad, line: 2, column: 26 } })
  expect(report.message).toContain("Type mismatch")
  expect(report.message).toContain(`${bad}:3:20: `)

  // The error function of webpack returns.
  const reports: Message[] = []
  const { result } = await hooks({}, (message) => reports.push(message)).load(bad)
  expect(result).toBe("export {}\n")
  expect(reports).toHaveLength(1)

  const sorry = join(root, "Sorry.lean")
  const { compile } = hooks()
  // The second result comes from the cache.
  for (let i = 0; i < 2; i++) {
    const { code, warnings } = await compile(sorry)
    expect(code).toContain("export function one(")
    expect(warnings).toEqual([
      {
        message: expect.stringContaining("sorry"),
        id: sorry,
        loc: { file: sorry, line: 1, column: 13 },
      },
    ])
  }
})

test.concurrent("generation failures name their reason", async () => {
  const root = project({
    "Random.lean": "def random : IO ByteArray := IO.getRandomBytes 4\n",
    "Domain.lean": DOMAIN,
    "Poly.lean": "def idPoly {α : Type} (x : α) : α := x\ndef ok (n : Nat) : Nat := n\n",
  })
  const random = await failure(hooks().load(join(root, "Random.lean")))
  expect(random.message).toContain("lean_io_get_random_bytes")
  expect(random.message).not.toContain('{"module"')
  const clash = await failure(hooks({ tagKey: "r" }).load(join(root, "Domain.lean")))
  expect(clash.message).toMatch(/^leanfran generation failed: [^{]+Shape/)
  expect(clash.message).not.toContain('{"module"')

  const poly = join(root, "Poly.lean")
  const defaultPoly = await hooks().compile(poly)
  expect(defaultPoly.code).toContain("export function ok(")
  expect(defaultPoly.warnings).toEqual([
    expect.objectContaining({ message: expect.stringContaining("skipped idPoly: polymorphic") }),
  ])
  const explicitPoly = await failure(hooks({ roots: ["idPoly"] }).load(poly))
  expect(explicitPoly.message).toContain("idPoly")
  const missingRoot = await failure(hooks({ roots: ["Poly.missing"] }).load(poly))
  expect(missingRoot.message).toContain("Poly.missing")
})

test("compile reports a Lean toolchain mismatch instead of incompatible header", async () => {
  const root = project({ "A.lean": "def a (n : Nat) : Nat := n\n" })
  const lean = join(root, "lean")
  writeFileSync(
    lean,
    `#!/bin/sh
if [ "$1" = "--version" ]; then
  echo "Lean (version 4.36.0, commit abc, Release)"
  exit 0
fi
if [ "$1" = "--print-libdir" ]; then echo /lib; exit 0; fi
exit 0
`,
    { mode: 0o755 },
  )
  const gen = join(root, "compiler.mjs")
  writeFileSync(
    gen,
    `if (process.argv.includes("--version")) {
  console.log("leanfran 0.33.0 (Lean 4.37.1)")
  process.exit(0)
}
console.error("incompatible header")
process.exit(1)
`,
  )
  vi.stubEnv("LEAN_BIN", lean)
  vi.stubEnv("LEANFRAN_CMD", JSON.stringify([process.execPath, gen]))
  const report = await failure(hooks().load(join(root, "A.lean")))
  expect(report.message).toContain("Lean toolchain mismatch")
  expect(report.message).toContain("leanprover/lean4:v4.37.1")
  expect(report.message).not.toContain("incompatible header")
})

test("the cache directory keeps results between plugins", async () => {
  const generations = countGenerations()
  const root = project({ "A.lean": "def a (n : Nat) : Nat := n + sorry\n" })
  const file = join(root, "A.lean")
  const cache = join(root, "cache")
  const first = await hooks({ cache }).compile(file)
  const [name = ""] = readdirSync(cache)
  expect(name).toMatch(/^[0-9a-f]{64}\.json$/)
  const second = await hooks({ cache }).compile(file)
  expect(second).toEqual(first)
  expect(second.warnings).toHaveLength(1)
  expect(generations()).toBe(1)

  await hooks({ cache, tagKey: "kind" }).compile(file)
  expect(generations()).toBe(2)
  writeFileSync(join(cache, name), "{")
  await hooks({ cache }).compile(file)
  expect(generations()).toBe(3)

  const memory = hooks()
  await Promise.all([memory.compile(file), memory.compile(`${file}?v=1`)])
  expect(generations()).toBe(4)
  const none = hooks({ cache: false })
  await none.compile(file)
  await none.compile(file)
  expect(generations()).toBe(6)

  // Rebuilding an imported LEAN_PATH .olean invalidates standalone cache entries.
  const depDir = join(root, "ext")
  mkdirSync(depDir, { recursive: true })
  const depLean = join(depDir, "ExtDep.lean")
  const depOlean = join(depDir, "ExtDep.olean")
  const buildDep = (val: number) => {
    writeFileSync(depLean, `def extVal : Nat := ${val}\n`)
    const res = spawnSync("lean", ["-o", depOlean, depLean], { encoding: "utf8" })
    expect(res.status, res.stderr).toBe(0)
  }
  buildDep(1111)
  vi.stubEnv("LEAN_PATH", depDir)
  const caller = join(root, "Caller.lean")
  writeFileSync(caller, "import ExtDep\ndef callExt : Nat := extVal\n")
  const extPlugin = hooks({ cache })
  expect((await extPlugin.compile(caller)).code).toContain("1111n")
  buildDep(2222)
  expect((await extPlugin.compile(caller)).code).toContain("2222n")
})

test.concurrent("the options select files, roots, names and the runtime", async () => {
  const root = project({
    "A.lean": "namespace N\ndef a (n : Nat) := n\ndef b (n : Nat) := n\nend N\n",
  })
  const file = join(root, "A.lean")
  const { compile } = hooks({ roots: ["N.a"], namespace: "N", runtimePath: "./runtime.js" })
  const { code } = await compile(pathToFileURL(file).href)
  expect(code).toContain("export function a(")
  expect(code).not.toContain("function b(")
  expect(code).toContain('from "./runtime.js"')

  const ignored = [
    `\0${file}`,
    `${file}?raw`,
    `${file}?url`,
    join(root, "a.ts"),
    "virtual:foo.lean",
    "https://example.test/foo.lean",
    "relative/foo.lean",
  ]
  for (const id of ignored) expect((await hooks().load(id)).result).toBeFalsy()
  expect((await hooks({ exclude: /A\.lean$/ }).load(file)).result).toBeFalsy()
  expect((await hooks({ include: ["**/B.lean"] }).load(file)).result).toBeFalsy()
})

test("filters take paths, globs and regular expressions", () => {
  const file = join(process.cwd(), "src/lean/A.lean")
  for (const pattern of [file, "src/**/*.lean", "**/{A,B}.lean", "src/lean/?.lean", /A\.lean$/g]) {
    const accepts = createFilter(pattern, undefined)
    expect([accepts(file), accepts(file)], String(pattern)).toEqual([true, true])
    expect(createFilter(undefined, [pattern])(file), String(pattern)).toBe(false)
  }
  for (const pattern of ["src/*.lean", "A.lean", "src/lean/A+lean", /B/])
    expect(createFilter(pattern, undefined)(file), String(pattern)).toBe(false)
})

const samples = globSync("samples/**/_lean/*.ts", { cwd: packageRoot }).filter(
  (path) => !path.includes("node_modules"),
)

function typeNodes(code: string): string[] {
  const { program, errors } = parseSync("module.js", code, { sourceType: "module" })
  expect(errors).toEqual([])
  const found: string[] = []
  const add = (node: { type: string }) => found.push(node.type)
  new Visitor({
    TSTypeAnnotation: add,
    TSTypeAliasDeclaration: add,
    TSTypeParameterInstantiation: add,
  }).visit(program)
  return found
}

test("erasing keeps the positions of each generated sample", () => {
  expect(samples.length).toBeGreaterThan(40)
  for (const path of samples) {
    const code = readFileSync(join(packageRoot, path), "utf8")
    const erased = eraseTypes(code)
    expect(erased.length, path).toBe(code.length)
    expect(typeNodes(erased), path).toEqual([])
    // Each character is the original one or stands for erased syntax.
    for (let i = 0; i < code.length; i++)
      if (erased[i] !== code[i] && (!/[ ;]/.test(erased[i] ?? "") || /[\r\n]/.test(code[i] ?? "")))
        throw new Error(`${path}: the character at ${i} changed`)
    expect(parseSync("module.d.ts", declarationFile(code)).errors, path).toEqual([])
  }
})

test("erasing handles each erasable syntax and rejects the others", () => {
  const code = `import { type A, b } from "x"
import type { C } from "≤😀"
export type { C }
let x!: A
let y: {
  a: C
} = b as never
const f = <T,>(a: T, c?: C): T => a!
const g = (b satisfies A) || f<A>(y, <C>x)
interface D { a: C }
declare const h: D
export { f, type A as E }
`
  const erased = eraseTypes(code)
  expect(erased).toHaveLength(code.length)
  expect(typeNodes(erased)).toEqual([])
  const lines = erased.split("\n").map((line) => line.replace(/\s+/g, " ").trim())
  expect(lines).toEqual([
    'import { b } from "x"',
    ";",
    ";",
    "let x",
    "let y",
    "",
    "= b",
    "const f = (a , c ) => a",
    "const g = (b ) || f (y, x)",
    ";",
    ";",
    "export { f, }",
    "",
  ])
  expect(() => eraseTypes("const a = 1\nenum E { A }")).toThrow("TSEnumDeclaration at line 2")
  expect(() => eraseTypes("class A { constructor(private a: number) {} }")).toThrow(/erase|parse/)
  expect(() => eraseTypes("const a = b as T\n(c)")).toThrow(/newline/)
})

function position(text: string, offset: number): [number, number] {
  const before = text.slice(0, offset).split("\n")
  return [before.length - 1, before.at(-1)?.length ?? 0]
}

test.concurrent("the source map leads from the exports to the Lean declarations", async () => {
  const root = project({ "Domain.lean": DOMAIN })
  const file = join(root, "Domain.lean")
  const { code, map } = await hooks().compile(file)
  expect(map).toMatchObject({ version: 3, sources: [file], sourcesContent: [DOMAIN] })
  const decoded = new SourceMap(map)
  for (const [generated, lean, name] of [
    ["export function area(", "def area", "area"],
    ["export const Shape:", "inductive Shape", "Shape"],
  ] as const) {
    const at = code.indexOf(generated.slice(0, -1)) + generated.lastIndexOf(name)
    const source = DOMAIN.indexOf(lean) + lean.lastIndexOf(name)
    const [line, column] = position(code, at)
    const [originalLine, originalColumn] = position(DOMAIN, source)
    expect(decoded.findEntry(line, column)).toMatchObject({
      generatedLine: line,
      generatedColumn: column,
      originalSource: file,
      originalLine,
      originalColumn,
      name,
    })
  }
})

function ignore() {}

test("each entry exports the factory of its bundler", async () => {
  expect(leanfran).toBe(vite)
  expect(Object.keys(unplugin)).toEqual(
    expect.arrayContaining(["vite", "rolldown", "rollup", "webpack", "rspack", "esbuild", "bun"]),
  )
  for (const factory of [vite, rolldown, rollup, esbuild])
    expect(factory()).toMatchObject({ name: "leanfran" })
  const filters: RegExp[] = []
  await esbuild().setup({
    initialOptions: {},
    onStart: ignore,
    onEnd: ignore,
    onResolve: ignore,
    onLoad: ({ filter }: { filter: RegExp }) => filters.push(filter),
  })
  // Go does not accept the flags of JavaScript.
  expect(filters.map(({ flags }) => flags)).toEqual([""])
  // This factory works only in Bun.
  expect(() => bun()).toThrow("Bun is not supported in this environment")
  for (const factory of [webpack, rspack])
    expect(factory()).toMatchObject({ apply: expect.any(Function) })
  expect(relative(packageRoot, directory)).toMatch(/^test-out\//)
})
