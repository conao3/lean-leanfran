import { createHash } from "node:crypto"
import { existsSync, readFileSync, statSync } from "node:fs"
import { basename, dirname, join, relative, resolve, sep } from "node:path"
import { pathToFileURL } from "node:url"
import {
  type BlockInputs,
  blockContent,
  blockFnv,
  blockInputs,
  GENERATOR_VERSION,
  modelSchema,
} from "./embed.ts"
import { canonicalJson, type Json } from "./key.ts"
import { modelsLean } from "./models.ts"
import { blockRegistry, type RecordedBlock } from "./runtime/block.ts"
import { posixRelative, ProjectError, type ScannedBlock, scanFile, tsFiles } from "./scan.ts"

const DEFAULT_SETTINGS: Readonly<Record<string, string>> = { tagKey: "ctor", option: "null" }

const TAG_KEY = /^[A-Za-z_$][A-Za-z0-9_$]*$/u

const BLOCK_NAME = /^[A-Za-z_][A-Za-z0-9_]*$/u

export interface Block extends ScannedBlock {
  readonly leanModule: readonly string[]
  readonly outFile: string
  readonly settings: Readonly<Record<string, string>>
  readonly inputs: BlockInputs
  readonly fnv: string
  readonly key: string
}

export interface Package {
  readonly root: string
  readonly dirs: readonly string[]
  readonly files: readonly string[]
  readonly blocks: readonly Block[]
}

function readJson(file: string): unknown {
  return JSON.parse(readFileSync(file, "utf8"))
}

export function isRecord(v: unknown): v is Readonly<Record<string, unknown>> {
  return typeof v === "object" && v !== null && !Array.isArray(v)
}

function checkSettings(
  settings: Readonly<Record<string, unknown>>,
  where: string,
  tagKeyName: string = "tagKey",
): Record<string, string> {
  const out: Record<string, string> = {}
  for (const [k, v] of Object.entries(settings)) {
    if (k === "tagKey") {
      if (typeof v !== "string" || !TAG_KEY.test(v))
        throw new ProjectError(
          `${where}: ${tagKeyName} must be a JavaScript identifier (got ${JSON.stringify(v)})`,
          254,
        )
      out[k] = v
    } else if (k === "option") {
      if (v !== "null" && v !== "undefined")
        throw new ProjectError(
          `${where}: option must be "null" or "undefined" (got ${JSON.stringify(v)})`,
          254,
        )
      out[k] = v
    } else throw new ProjectError(`${where}: unknown setting ${k}`, 254)
  }
  return out
}

const EMBED_TABLE = "leanfran.toml ([embed.typescript])"

function sourceDirs(root: string, config: Readonly<Record<string, unknown>>): string[] {
  const paths: unknown = config["paths"] ?? ["src"]
  if (!Array.isArray(paths) || !paths.every((p: unknown) => typeof p === "string"))
    throw new ProjectError(`${EMBED_TABLE}: paths must be an array of strings`, 254)
  return paths.map((p) => {
    const dir = resolve(root, p)
    if (!statSync(dir, { throwIfNoEntry: false })?.isDirectory())
      throw new ProjectError(`no ${p} directory in ${root}`, 254)
    return dir
  })
}

function checkMoved(root: string, dirs: readonly string[]): void {
  const seen = new Set<string>()
  for (const start of [root, ...dirs])
    for (let dir = start; !seen.has(dir); dir = dirname(dir)) {
      seen.add(dir)
      const file = join(dir, "package.json")
      if (existsSync(file)) {
        const pkg = readJson(file)
        if (isRecord(pkg) && Object.hasOwn(pkg, "leanfran"))
          throw new ProjectError(
            `${posixRelative(root, file)}: move the leanfran settings to ${EMBED_TABLE}`,
            254,
          )
      }
      if (dir === root) break
    }
}

function configSettings(config: Readonly<Record<string, unknown>>): Record<string, string> {
  const given: Record<string, unknown> = {}
  if (config["tag-key"] !== undefined) given["tagKey"] = config["tag-key"]
  if (config["option"] !== undefined) given["option"] = config["option"]
  return checkSettings(given, EMBED_TABLE, "tag-key")
}

function leanIdent(s: string): string {
  const t = s.replaceAll(/[^A-Za-z0-9_]/gu, "_")
  return /^[0-9]/u.test(t) ? `_${t}` : t
}

export function leanName(parts: readonly string[]): string {
  return parts.map((p, i) => (i === 0 ? p : `«${p}»`)).join(".")
}

export function moduleParts(module: string): string[] {
  const parts = module.replace(/\.ts$/u, "").split("/")
  return (parts[0] === "src" ? parts.slice(1) : parts).map(leanIdent)
}

function locate(b: ScannedBlock): string {
  return `${b.file}:${b.at.line}:${b.at.col}`
}

interface Output {
  readonly leanModule: readonly string[]
  readonly module: string
  readonly file: string
  readonly outFile: string
  readonly at: ScannedBlock["at"]
}

export function aliasFile(b: Output): string {
  return join(dirname(b.file), "_lean", `${basename(b.file, ".ts")}.ts`)
}

export function outputsOf(blocks: readonly Output[]): Map<string, string> {
  const out = new Map<string, string>()
  const perModule = new Map<string, Output[]>()
  for (const b of blocks) perModule.set(b.module, [...(perModule.get(b.module) ?? []), b])
  for (const b of blocks) out.set(b.outFile, "")
  for (const [module, bs] of perModule) {
    const only = bs[0]
    if (bs.length !== 1 || only === undefined) continue
    const alias = aliasFile(only)
    if (out.has(alias))
      throw new ProjectError(
        `${only.file}:${only.at.line}:${only.at.col}: the generated module ${alias} of ${module} is also the module of another block`,
        254,
      )
    out.set(
      alias,
      `// Code generated by leanfran --lang typescript (generator ${GENERATOR_VERSION}) from ${only.leanModule.join(".")}. DO NOT EDIT.\nexport * from "./${basename(only.outFile)}"\n`,
    )
  }
  return out
}

async function recordModels(files: readonly string[]): Promise<RecordedBlock[]> {
  const registry = blockRegistry()
  registry.recording = []
  try {
    for (const f of files) {
      try {
        await import(pathToFileURL(f).href)
      } catch (e) {
        throw new ProjectError(
          `importing ${f} to read its models: ${e instanceof Error ? e.message : String(e)}`,
          254,
        )
      }
    }
    return registry.recording
  } finally {
    registry.recording = null
  }
}

function recordedModels(b: ScannedBlock, recorded: readonly RecordedBlock[]): Record<string, Json> {
  const r = recorded.find((x) => x.name === b.name && x.source === b.source)
  if (r === undefined)
    throw new ProjectError(
      `${locate(b)}: importing ${b.file} did not run lean(${JSON.stringify(b.name)}, ...)`,
      254,
    )
  const models: unknown = isRecord(r.options) ? r.options["models"] : undefined
  if (!isRecord(models))
    throw new ProjectError(`${locate(b)}: the models of the block are not an object`, 254)
  const out: Record<string, Json> = {}
  for (const k of b.modelNames) {
    try {
      out[k] = modelSchema(k, models[k])
    } catch (e) {
      throw new ProjectError(`${locate(b)}: ${e instanceof Error ? e.message : String(e)}`, 254)
    }
  }
  return out
}

export async function readPackage(
  dir: string,
  config: Readonly<Record<string, unknown>>,
): Promise<Package> {
  const root = resolve(dir)
  const dirs = sourceDirs(root, config)
  checkMoved(root, dirs)
  const settings = configSettings(config)
  const files = [...new Set(dirs.flatMap(tsFiles))].toSorted()
  const scanned = files.flatMap((f) => scanFile(root, f))
  const seen = new Map<string, ScannedBlock>()
  const leanModules = new Map<string, ScannedBlock>()
  const pre: {
    b: ScannedBlock
    leanModule: string[]
    outFile: string
    settings: Record<string, string>
  }[] = []
  for (const b of scanned) {
    if (!BLOCK_NAME.test(b.name))
      throw new ProjectError(
        `${locate(b)}: the block name ${JSON.stringify(b.name)} must be an identifier`,
        254,
      )
    const q = `${b.module}:${b.name}`
    const prev = seen.get(q)
    if (prev !== undefined)
      throw new ProjectError(
        `${locate(b)}: the Lean block ${b.name} is also defined at ${locate(prev)}`,
        254,
      )
    seen.set(q, b)
    const leanModule = ["LeanTsEmbed", ...moduleParts(b.module), b.name]
    const ln = leanModule.join(".")
    const clash = leanModules.get(ln)
    if (clash !== undefined)
      throw new ProjectError(
        `${locate(b)}: the Lean module ${ln} is also the module of ${locate(clash)}`,
        254,
      )
    leanModules.set(ln, b)
    const blockSettings = {
      ...DEFAULT_SETTINGS,
      ...settings,
      ...checkSettings(b.output, `${locate(b)} (output)`),
    }
    pre.push({
      b,
      leanModule,
      outFile: join(dirname(b.file), "_lean", `${basename(b.file, ".ts")}__${b.name}.ts`),
      settings: blockSettings,
    })
  }
  const withModels = [
    ...new Set(pre.filter((p) => p.b.modelNames.length !== 0).map((p) => p.b.file)),
  ]
  const recorded = withModels.length === 0 ? [] : await recordModels(withModels)
  const blocks = pre.map(({ b, leanModule, outFile, settings }): Block => {
    const models = b.modelNames.length === 0 ? {} : recordedModels(b, recorded)
    const inputs = {
      ...blockInputs(b.name, b.source, { imports: b.imports, uses: b.uses, output: b.output }),
      models,
    }
    const key = createHash("sha256")
      .update(canonicalJson({ module: b.module, block: blockContent(inputs) }))
      .digest("hex")
    return { ...b, leanModule, outFile, settings, inputs, fnv: blockFnv(inputs), key }
  })
  return { root, dirs, files, blocks }
}

/** The hash of the content of a block of a source file, or `"models"` for a block with models. */
export function scannedFnv(file: string, name: string): string | undefined {
  const b = scanFile(dirname(file), file).find((x) => x.name === name)
  if (b === undefined) return undefined
  if (b.modelNames.length !== 0) return "models"
  return blockFnv(
    blockInputs(b.name, b.source, { imports: b.imports, uses: b.uses, output: b.output }),
  )
}

export function resolveUse(pkg: Package, b: Block, use: string): Block {
  const i = use.lastIndexOf(":")
  const module =
    i < 0 ? b.module : posixRelative(pkg.root, resolve(dirname(b.file), use.slice(0, i)))
  const name = i < 0 ? use : use.slice(i + 1)
  const found = pkg.blocks.find((x) => x.module === module && x.name === name)
  if (found === undefined)
    throw new ProjectError(
      `${locate(b)}: the Lean block ${b.name} uses ${JSON.stringify(use)}, which is not a block of the package`,
      254,
    )
  if (canonicalJson(found.settings) !== canonicalJson(b.settings))
    throw new ProjectError(
      `${locate(b)}: the Lean block ${b.name} (settings ${canonicalJson(b.settings)}) uses ${found.name} of ${found.module} (settings ${canonicalJson(found.settings)}); the settings must be the same`,
      254,
    )
  return found
}

export function modelsModule(b: Block): string[] {
  return ["LeanTsModels", ...moduleParts(b.module)]
}

export function blockLean(pkg: Package, b: Block): { prelude: string; postlude: string } {
  const used = b.uses.map((u) => resolveUse(pkg, b, u))
  const models = b.modelNames.length === 0 ? [] : [leanName(modelsModule(b))]
  const imports = [
    ...new Set([...b.imports, ...models, ...used.map((u) => leanName(u.leanModule))]),
  ]
  const ns = leanName(b.leanModule)
  const prelude =
    imports.map((i) => `import ${i}\n`).join("") +
    `\nnamespace ${ns}\n` +
    [...models, ...used.map((u) => leanName(u.leanModule))].map((o) => `open ${o}\n`).join("") +
    "\n"
  return { prelude, postlude: `\n\nend ${ns}\n` }
}

export function specifier(from: string, to: string): string {
  const r = relative(dirname(from), to).split(sep).join("/")
  return r.startsWith(".") ? r : `./${r}`
}

export function packageModels(pkg: Package): Map<string[], string> {
  const perModule = new Map<string, { parts: string[]; models: Map<string, Json>; b: Block }>()
  for (const b of pkg.blocks) {
    if (b.modelNames.length === 0) continue
    const entry = perModule.get(b.module) ?? { parts: modelsModule(b), models: new Map(), b }
    perModule.set(b.module, entry)
    for (const [name, schema] of Object.entries(b.inputs.models)) {
      const prev = entry.models.get(name)
      if (prev !== undefined && canonicalJson(prev) !== canonicalJson(schema))
        throw new ProjectError(
          `${locate(b)}: the model ${name} has another JSON Schema in the block ${entry.b.name} of the same module`,
          254,
        )
      entry.models.set(name, schema)
    }
  }
  const out = new Map<string[], string>()
  for (const [module, e] of perModule)
    out.set(e.parts, modelsLean(module, e.parts.slice(1), e.models).lean)
  return out
}

export interface Named {
  readonly lean: string
  readonly name: string
}

export interface Summary {
  readonly public: readonly Named[]
  readonly types: readonly Named[]
}

export function named(v: unknown): Named[] {
  if (!Array.isArray(v)) return []
  return v.flatMap((x: unknown) =>
    isRecord(x) && typeof x["lean"] === "string" && typeof x["name"] === "string"
      ? [{ lean: x["lean"], name: x["name"] }]
      : [],
  )
}
