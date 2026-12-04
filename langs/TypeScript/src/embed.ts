import type { StandardJSONSchemaV1, StandardSchemaV1 } from "@standard-schema/spec"
import { canonicalJson, fnv1a64, type Json, toJson } from "./key.ts"
import { judged } from "./judged.ts"
import { type BlockEntry, blockRegistry } from "./runtime/block.ts"

export const GENERATOR_VERSION: string = "11"

export const LEAN_VERSION: string = "4.35.0"

export type LeanModel = StandardSchemaV1 & StandardJSONSchemaV1

export interface OutputOptions {
  readonly tagKey?: string
  readonly option?: "null" | "undefined"
}

export interface LeanBlockOptions {
  readonly imports?: readonly string[]
  readonly uses?: readonly string[]
  readonly models?: Readonly<Record<string, LeanModel>>
  readonly output?: OutputOptions
}

export interface LeanBlock {
  readonly name: string
  readonly key: string
  readonly models: Readonly<Record<string, LeanModel>>
}

export class LeanBlockStale extends Error {
  constructor(message: string) {
    super(message)
    this.name = "LeanBlockStale"
  }
}

export interface BlockInputs {
  readonly name: string
  readonly source: string
  readonly imports: readonly string[]
  readonly uses: readonly string[]
  readonly models: Readonly<Record<string, Json>>
  readonly output: OutputOptions
}

function stringList(v: unknown, where: string): readonly string[] {
  if (v === undefined) return []
  if (!Array.isArray(v) || !v.every((x: unknown) => typeof x === "string"))
    throw new TypeError(`lean(): ${where} must be an array of strings`)
  return v
}

function isRecord(v: unknown): v is Readonly<Record<string, unknown>> {
  return typeof v === "object" && v !== null && !Array.isArray(v)
}

/** The JSON Schema of a model, and the Standard Schema that judges its values. */
export function leanModel(
  name: string,
  model: unknown,
): { readonly json: Json; readonly model: unknown } {
  const std: unknown =
    isRecord(model) || typeof model === "function" ? Reflect.get(model, "~standard") : undefined
  const converter: unknown = isRecord(std) ? std["jsonSchema"] : undefined
  const output: unknown = isRecord(converter) ? converter["output"] : undefined
  if (typeof output !== "function")
    throw new TypeError(
      `lean(): the model ${name} is not a Standard JSON Schema (no ~standard.jsonSchema.output)`,
    )
  const schema: unknown = Reflect.apply(output, converter, [{ target: "draft-2020-12" }])
  const json = toJson(schema, `the JSON Schema of the model ${name}`)
  return { json, model: judged(json, model, name) }
}

export function modelSchema(name: string, model: unknown): Json {
  return leanModel(name, model).json
}

function isLeanModel(x: unknown): x is LeanModel {
  return (typeof x === "object" && x !== null) || typeof x === "function" ? "~standard" in x : false
}

function outputOptions(v: unknown): OutputOptions {
  if (v === undefined) return {}
  if (!isRecord(v)) throw new TypeError("lean(): options.output must be an object")
  const out: { tagKey?: string; option?: "null" | "undefined" } = {}
  const { tagKey, option } = v
  if (tagKey !== undefined) {
    if (typeof tagKey !== "string") throw new TypeError("lean(): output.tagKey must be a string")
    out.tagKey = tagKey
  }
  if (option !== undefined) {
    if (option !== "null" && option !== "undefined")
      throw new TypeError('lean(): output.option must be "null" or "undefined"')
    out.option = option
  }
  return out
}

export function blockInputs(name: unknown, source: unknown, options: unknown): BlockInputs {
  if (typeof name !== "string") throw new TypeError("lean(): the block name must be a string")
  if (typeof source !== "string") throw new TypeError("lean(): the Lean source must be a string")
  if (options !== undefined && !isRecord(options))
    throw new TypeError("lean(): options must be an object")
  const o = options ?? {}
  const models: Record<string, Json> = {}
  if (o["models"] !== undefined) {
    if (!isRecord(o["models"])) throw new TypeError("lean(): options.models must be an object")
    for (const [k, m] of Object.entries(o["models"])) models[k] = modelSchema(k, m)
  }
  return {
    name,
    source,
    imports: stringList(o["imports"], "options.imports"),
    uses: stringList(o["uses"], "options.uses"),
    models,
    output: outputOptions(o["output"]),
  }
}

export function blockContent(b: BlockInputs): Json {
  return toJson(
    {
      name: b.name,
      source: b.source,
      imports: b.imports,
      uses: b.uses,
      models: b.models,
      output: b.output,
    },
    "block",
  )
}

export function blockFnv(b: BlockInputs): string {
  return fnv1a64(canonicalJson(blockContent(b)))
}

function nodeProcess(): NodeJS.Process | undefined {
  return typeof process !== "undefined" && typeof process.getBuiltinModule === "function"
    ? process
    : undefined
}

export function projectRoot(proc: NodeJS.Process, start: string): string | undefined {
  const fs = proc.getBuiltinModule("node:fs")
  const path = proc.getBuiltinModule("node:path")
  for (const file of ["leanfran.toml", "package.json"])
    for (let dir = start; ; dir = path.dirname(dir)) {
      if (fs.existsSync(path.join(dir, file))) return dir
      if (path.dirname(dir) === dir) break
    }
  return undefined
}

function rootAbove(proc: NodeJS.Process, dir: string): string {
  const root = projectRoot(proc, dir)
  if (root === undefined)
    throw new LeanBlockStale(
      `leanfran: no leanfran.toml or package.json in ${dir} or a directory above it`,
    )
  return root
}

function compiler(proc: NodeJS.Process): string | undefined {
  const override = proc.env["LEANFRAN_CLI"]
  if (override !== undefined && override !== "") return override
  const fs = proc.getBuiltinModule("node:fs")
  const path = proc.getBuiltinModule("node:path")
  for (const dir of proc.env["PATH"]?.split(path.delimiter) ?? []) {
    const candidate = path.resolve(dir, "leanfran")
    try {
      fs.accessSync(candidate, fs.constants.X_OK)
      if (fs.statSync(candidate).isFile()) return candidate
    } catch {
      continue
    }
  }
  return undefined
}

function autoSync(proc: NodeJS.Process, block: string, dir: string): boolean {
  if (proc.env["LEANFRAN_AUTO_SYNC"] !== "1") return false
  const root = rootAbove(proc, dir)
  const cli = compiler(proc)
  if (cli === undefined)
    throw new LeanBlockStale(
      "leanfran: LEANFRAN_AUTO_SYNC=1 needs the compiler `leanfran` on PATH (or set LEANFRAN_CLI)",
    )
  const r = proc
    .getBuiltinModule("node:child_process")
    .spawnSync(cli, ["--lang", "typescript", "sync", "--dir", root], {
      stdio: "inherit",
      env: { ...proc.env, LEANFRAN_AUTO_SYNC: "0" },
    })
  if (r.status !== 0)
    throw new LeanBlockStale(
      `leanfran: \`leanfran --lang typescript sync --dir ${root}\` failed (exit ${r.status})`,
    )
  proc.stderr.write(
    `leanfran: regenerated the Lean block ${block} of ${root}; the generated module takes effect when the program starts again\n`,
  )
  return true
}

/** The file of the code that called `callee`. */
export function callerFile(callee: (...args: never[]) => unknown): string | undefined {
  if (typeof Error.captureStackTrace !== "function") return undefined
  const holder: { stack?: string } = {}
  Error.captureStackTrace(holder, callee)
  for (const line of (holder.stack ?? "").split("\n").slice(1)) {
    const m = /\(?((?:file:\/\/)?\/[^():]+\.[cm]?[tj]sx?)(?:\?[^:]*)?:\d+:\d+\)?\s*$/u.exec(line)
    const f = m?.[1]
    if (f !== undefined)
      return f.startsWith("file://") ? decodeURIComponent(new URL(f).pathname) : f
  }
  return undefined
}

function outOfDate(block: string): LeanBlockStale {
  return new LeanBlockStale(
    `leanfran: the Lean block ${block} is out of date; run 'leanfran --lang typescript sync'`,
  )
}

function sourceFile(proc: NodeJS.Process, entry: BlockEntry): string | undefined {
  if (!entry.url.startsWith("file:")) return undefined
  const path = proc.getBuiltinModule("node:path")
  const generated = proc.getBuiltinModule("node:url").fileURLToPath(entry.url)
  return path.join(path.dirname(generated), "..", path.basename(entry.module))
}

/** Stop when the module of a block was not generated from the block of its source file. `read` hashes
    the block of the file, or runs its `lean(...)` and answers with another value. */
export function requireCurrent(entry: BlockEntry, read: (file: string) => string | undefined): void
export function requireCurrent(
  entry: BlockEntry,
  read: (file: string) => Promise<string | undefined>,
): Promise<void> | void
export function requireCurrent(
  entry: BlockEntry,
  read: (file: string) => string | undefined | Promise<string | undefined>,
): Promise<void> | void {
  const { current } = blockRegistry()
  if (current.has(entry.fnv)) return
  const block = `${entry.module}:${entry.name}`
  const proc = nodeProcess()
  const file = proc === undefined ? undefined : sourceFile(proc, entry)
  if (
    proc === undefined ||
    file === undefined ||
    !proc.getBuiltinModule("node:fs").existsSync(file)
  )
    throw outOfDate(block)
  const verify = (fnv: string | undefined): void => {
    if (fnv === entry.fnv || current.has(entry.fnv)) return
    if (autoSync(proc, block, proc.getBuiltinModule("node:path").dirname(file)))
      throw new LeanBlockStale(
        `leanfran: the generated module of the Lean block ${block} takes effect when the program starts again`,
      )
    throw outOfDate(block)
  }
  const fnv = read(file)
  return typeof fnv === "string" || fnv === undefined ? verify(fnv) : fnv.then(verify)
}

interface Caller {
  readonly file: string
  readonly dir: string
  readonly module: string
}

function callerModule(proc: NodeJS.Process): Caller | undefined {
  const file = callerFile(lean)
  if (file === undefined) return undefined
  const path = proc.getBuiltinModule("node:path")
  const dir = path.dirname(file)
  const root = projectRoot(proc, dir)
  if (root === undefined) return undefined
  return { file, dir, module: path.relative(root, file).split(path.sep).join("/") }
}

/** The block has a generated module, which the module of its `lean(...)` does not import. */
function notImported(proc: NodeJS.Process, caller: Caller, name: string): string | undefined {
  const path = proc.getBuiltinModule("node:path")
  const base = path.basename(caller.file, ".ts")
  const registered = blockRegistry().blocks.get(name) ?? []
  if (registered.some((e) => e.module === caller.module)) return undefined
  return [`${base}.ts`, `${base}__${name}.ts`].find((f) =>
    proc.getBuiltinModule("node:fs").existsSync(path.join(caller.dir, "_lean", f)),
  )
}

export function lean(name: string, source: string, options?: LeanBlockOptions): LeanBlock {
  const registry = blockRegistry()
  if (registry.recording !== null) {
    registry.recording.push({ name, source, options })
    return { name, key: "", models: options?.models ?? {} }
  }
  const inputs = blockInputs(name, source, options)
  const models = Object.fromEntries(
    Object.entries(options?.models ?? {}).map(([k, m]) => {
      const { model } = leanModel(k, m)
      return [k, isLeanModel(model) ? model : m]
    }),
  )
  const fnv = blockFnv(inputs)
  for (const [k, m] of Object.entries(models)) registry.models.set(`${fnv}:${k}`, m)
  const entries = registry.blocks.get(name) ?? []
  if (entries.some((e) => e.fnv === fnv)) {
    registry.current.add(fnv)
    return { name, key: fnv, models }
  }
  const proc = nodeProcess()
  const caller = proc === undefined ? undefined : callerModule(proc)
  const module = caller?.module ?? entries[0]?.module
  const block = module === undefined ? name : `${module}:${name}`
  if (proc === undefined) throw outOfDate(block)
  const unused = caller === undefined ? undefined : notImported(proc, caller, name)
  if (unused !== undefined)
    throw new LeanBlockStale(
      `leanfran: the Lean block ${block} has a generated module that is not imported; import "./_lean/${unused}"`,
    )
  if (autoSync(proc, block, caller?.dir ?? proc.cwd())) return { name, key: fnv, models }
  throw outOfDate(block)
}
