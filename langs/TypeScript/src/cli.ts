#!/usr/bin/env node
import { existsSync, readdirSync, readFileSync } from "node:fs"
import { registerHooks } from "node:module"
import { dirname, join, sep } from "node:path"
import { fileURLToPath } from "node:url"
import { GENERATOR_VERSION, LEAN_VERSION } from "./embed.ts"
import { type Json } from "./key.ts"
import {
  aliasFile,
  type Block,
  blockLean,
  isRecord,
  leanName,
  modelsModule,
  named,
  outputsOf,
  type Package,
  packageModels,
  readPackage,
  resolveUse,
  specifier,
  type Summary,
} from "./project.ts"
import { posixRelative, ProjectError, SKIPPED_DIRS } from "./scan.ts"
import { scanFunctions, translatePackage } from "./verify/check.ts"

const PLACE = "node node_modules/leanfran/dist/cli.js"

const EXIT_CODES =
  "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), 252 invalid parameters, 254 input that cannot be converted, 255 other errors"

const COMMANDS = {
  scan: "Print the Lean blocks and the model(...) functions of the package.",
  translate: "Print the Lean modules of the model(...) functions of the package.",
} as const

type Command = keyof typeof COMMANDS

const USAGE = `usage: ${PLACE} <command> [options]

commands:
${Object.entries(COMMANDS)
  .map(([name, summary]) => `  ${name}\n      ${summary}\n`)
  .join("")}
Run leanfran --lang typescript sync, check or status in the package; the compiler starts these commands.

\`${PLACE} <command> --help\` prints the options of a command.

${EXIT_CODES}
`

function commandUsage(command: Command): string {
  return `usage: ${PLACE} ${command} [options]

${COMMANDS[command]}

options:
  --help, -h
      Print this help.

The standard input is a JSON object with the directory of the project as "root" and the
[embed.typescript] table of its leanfran.toml as "config".

${EXIT_CODES}
`
}

function log(line: string): void {
  process.stderr.write(line.endsWith("\n") ? line : `${line}\n`)
}

function message(text: string): void {
  log(`leanfran: ${text}`)
}

function usageError(place: string, text: string): number {
  message(text)
  message(`see '${place} --help'`)
  return 252
}

function isHelp(arg: string): boolean {
  return arg === "--help" || arg === "-h"
}

function packageVersion(): string {
  const pkg: unknown = JSON.parse(readFileSync(new URL("../package.json", import.meta.url), "utf8"))
  const version = isRecord(pkg) ? pkg["version"] : undefined
  return typeof version === "string" ? version : ""
}

function checkVersions(): boolean {
  const release = packageVersion()
  const install = `install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v${release}#leanfran'`
  const checks = [
    [
      "release version",
      "LEANFRAN_VERSION",
      release,
      "use a compiler from the npm package's release or install the npm package of the compiler's release",
    ],
    [
      "generator version",
      "LEANFRAN_GENERATOR_VERSION",
      GENERATOR_VERSION,
      "rebuild the compiler from the npm package's source revision",
    ],
    [
      "Lean version",
      "LEANFRAN_LEAN_VERSION",
      LEAN_VERSION,
      "use a compiler built with the Lean version of the npm package's release",
    ],
  ] as const
  for (const [name, variable, want, fix] of checks) {
    const got = process.env[variable]
    if (got === undefined || got === "") {
      message("run leanfran --lang typescript sync, check or status in the package")
      return false
    }
    if (got !== want) {
      message(`compiler ${name} ${JSON.stringify(got)}, expected ${want}; ${fix}, or ${install}`)
      return false
    }
  }
  return true
}

function placeholderHooks(pkgRoot: string): void {
  const root = pkgRoot + sep
  const missing = (url: string): boolean => {
    if (!url.startsWith("file:")) return false
    const path = fileURLToPath(url.split("?")[0] ?? url)
    return (
      path.startsWith(root) &&
      path.includes(`${sep}_lean${sep}`) &&
      path.endsWith(".ts") &&
      !existsSync(path)
    )
  }
  registerHooks({
    resolve(spec, context, nextResolve) {
      try {
        return nextResolve(spec, context)
      } catch (e) {
        if (context.parentURL !== undefined && (spec.startsWith(".") || spec.startsWith("/"))) {
          const url = new URL(spec, context.parentURL).href
          if (missing(url)) return { url, format: "module", shortCircuit: true }
        }
        throw e
      }
    },
    load(url, context, nextLoad) {
      if (missing(url)) return { format: "module", source: "export {}", shortCircuit: true }
      return nextLoad(url, context)
    },
  })
}

function blockName(b: Block): string {
  return `${b.module}:${b.name}`
}

function utf8Length(s: string): number {
  return Buffer.byteLength(s, "utf8")
}

type MapEntry = [number, number, number]

function escapeAt(raw: string, i: number): [string, number] {
  const c = raw[i + 1] ?? ""
  const simple: Readonly<Record<string, string>> = {
    b: "\b",
    f: "\f",
    n: "\n",
    r: "\r",
    t: "\t",
    v: "\v",
    "0": "\0",
  }
  if (c === "\n") return ["", 2]
  if (c === "x") return [String.fromCharCode(Number.parseInt(raw.slice(i + 2, i + 4), 16)), 4]
  if (c === "u") {
    if (raw[i + 2] === "{") {
      const close = raw.indexOf("}", i + 3)
      return [String.fromCodePoint(Number.parseInt(raw.slice(i + 3, close), 16)), close - i + 1]
    }
    return [String.fromCharCode(Number.parseInt(raw.slice(i + 2, i + 6), 16)), 6]
  }
  const value = simple[c]
  if (value !== undefined) return [value, 2]
  const cp = raw.codePointAt(i + 1) ?? 0
  const ch = String.fromCodePoint(cp)
  return [ch, 1 + ch.length]
}

function sourceMap(b: Block): MapEntry[] {
  const out: MapEntry[] = []
  const push = (e: MapEntry): void => {
    const last = out[out.length - 1]
    if (last !== undefined && last[0] === e[0]) out[out.length - 1] = e
    else out.push(e)
  }
  let line = b.sourceAt.line
  let col = b.sourceAt.col
  let offset = 0
  let cooked = ""
  push([0, line, col])
  const raw = b.rawSource
  let i = 0
  while (i < raw.length) {
    const ch = String.fromCodePoint(raw.codePointAt(i) ?? 0)
    if (ch === "\n") {
      cooked += ch
      offset += 1
      line++
      col = 1
      i++
      push([offset, line, col])
    } else if (ch === "\\" && !b.raw) {
      const [value, length] = escapeAt(raw, i)
      for (const r of raw.slice(i, i + length)) {
        if (r === "\n") {
          line++
          col = 1
        } else col += r.length
      }
      cooked += value
      offset += utf8Length(value)
      i += length
      push([offset, line, col])
    } else {
      cooked += ch
      offset += utf8Length(ch)
      col += ch.length
      i += ch.length
    }
  }
  if (cooked === b.source) return out
  const lines: MapEntry[] = [[0, b.sourceAt.line, b.sourceAt.col]]
  let at = 0
  b.source.split("\n").forEach((l, k) => {
    if (k === 0) {
      at = utf8Length(l)
      return
    }
    at += 1
    lines.push([at, b.sourceAt.line + k, 1])
    at += utf8Length(l)
  })
  return lines
}

function generatedFiles(dir: string, out: string[]): void {
  for (const e of readdirSync(dir, { withFileTypes: true })) {
    const p = join(dir, e.name)
    if (e.isDirectory()) generatedFiles(p, out)
    else out.push(p)
  }
}

const EMBEDDED_HEADER =
  /^\/\/ Code generated by leanfran --lang typescript \(generator [^)]*\) from LeanTsEmbed\./u

function strayFiles(pkg: Package, expected: ReadonlySet<string>): string[] {
  const out: string[] = []
  const walk = (dir: string): void => {
    for (const e of readdirSync(dir, { withFileTypes: true })) {
      if (!e.isDirectory() || SKIPPED_DIRS.has(e.name)) continue
      const p = join(dir, e.name)
      if (e.name !== "_lean") {
        walk(p)
        continue
      }
      const files: string[] = []
      generatedFiles(p, files)
      for (const f of files)
        if (!expected.has(f) && EMBEDDED_HEADER.test(readFileSync(f, "utf8")))
          out.push(posixRelative(pkg.root, f))
    }
  }
  for (const dir of pkg.dirs) walk(dir)
  return [...new Set(out)].toSorted()
}

function jobOf(pkg: Package, b: Block): Json {
  return {
    namespace: b.leanModule.join("."),
    type_modules: [...new Set(b.uses.map((u) => resolveUse(pkg, b, u)))].map((used) => ({
      namespace: used.leanModule.join("."),
      target: specifier(b.outFile, used.outFile),
    })),
    model_modules: b.models.map((m) => ({
      namespace: [...modelsModule(b), m.name].join("."),
      key: `${b.fnv}:${m.name}`,
      module: m.from.startsWith("/") ? specifier(b.outFile, m.from) : m.from,
      export: m.exportName,
    })),
    tag_key: b.settings["tagKey"] ?? "ctor",
    option: b.settings["option"] ?? "null",
    block: { name: b.name, module: b.module, fnv: b.fnv },
    path: `${posixRelative(dirname(b.outFile), pkg.root)}/`,
  }
}

async function scan({ root, config }: Input): Promise<unknown> {
  placeholderHooks(root)
  const pkg = await readPackage(root, config)
  const outputs = outputsOf(pkg.blocks)
  const blocks = pkg.blocks.map((b) => {
    const { prelude, postlude } = blockLean(pkg, b)
    return {
      name: blockName(b),
      module: b.leanModule.join("."),
      path: `${b.leanModule.join("/")}.lean`,
      prelude,
      text: b.source,
      postlude,
      map: sourceMap(b),
      origin: { file: b.module, line: b.at.line, column: b.at.col },
      uses: b.uses.map((u) => blockName(resolveUse(pkg, b, u))),
      hash: b.key,
      job: jobOf(pkg, b),
      output: { file: posixRelative(pkg.root, b.outFile) },
    }
  })
  const files: Json[] = []
  for (const b of pkg.blocks) {
    if (pkg.blocks.filter((x) => x.module === b.module).length !== 1) continue
    const alias = aliasFile(b)
    files.push({
      path: posixRelative(pkg.root, alias),
      text: outputs.get(alias) ?? "",
      block: blockName(b),
    })
  }
  const expected = new Set([
    ...outputs.keys(),
    ...pkg.blocks.map((b) => b.outFile.replace(/\.ts$/u, ".block.ts")),
  ])
  const models = packageModels(pkg)
  const workspace: Json[] = [...models].map(([parts, text]) => ({
    path: `${parts.join("/")}.lean`,
    text,
  }))
  workspace.push({
    path: "LeanTsModels.lean",
    text: [...models.keys()].map((m) => `import ${leanName(m)}\n`).join("") || "\n",
  })
  workspace.push({
    path: "LeanTsEmbed.lean",
    text: pkg.blocks.map((b) => `import ${leanName(b.leanModule)}\n`).join("") || "\n",
  })
  const fns = scanFunctions(pkg)
  return {
    format: 1,
    scope: ["."],
    require: [],
    inputs: "",
    blocks,
    workspace,
    files,
    stray: strayFiles(pkg, expected),
    functions: "functions" in fns ? fns.functions : [],
    ...("error" in fns ? { functions_error: fns.error } : {}),
    proof_inputs: "",
  }
}

async function readStdin(): Promise<string> {
  const chunks: Buffer[] = []
  for await (const chunk of process.stdin) chunks.push(Buffer.from(chunk))
  return Buffer.concat(chunks).toString("utf8")
}

interface Input {
  readonly root: string
  readonly config: Readonly<Record<string, unknown>>
  readonly blocks: unknown
}

async function readInput(command: Command): Promise<Input> {
  const fail = (text: string): never => {
    throw new ProjectError(`the input of ${command} ${text}`, 252)
  }
  const text = await readStdin()
  let value: unknown
  try {
    value = JSON.parse(text)
  } catch (e) {
    return fail(`is not JSON: ${e instanceof Error ? e.message : String(e)}`)
  }
  const root = isRecord(value) ? value["root"] : undefined
  if (!isRecord(value) || typeof root !== "string")
    return fail('must be an object with the string "root"')
  const config = value["config"] ?? {}
  if (!isRecord(config)) return fail('must have an object as "config"')
  return { root, config, blocks: value["blocks"] }
}

async function translate({ root, config, blocks: given }: Input): Promise<unknown> {
  placeholderHooks(root)
  const pkg = await readPackage(root, config)
  const summaries = new Map<string, Summary>()
  if (isRecord(given))
    for (const b of pkg.blocks) {
      const entry = given[blockName(b)]
      const summary = isRecord(entry) ? entry["summary"] : undefined
      if (isRecord(summary))
        summaries.set(b.outFile, {
          public: named(summary["public"]),
          types: named(summary["types"]),
        })
    }
  const t = translatePackage(pkg, summaries)
  return { format: 1, ...t }
}

function report(e: unknown): void {
  const text = e instanceof Error ? e.message : String(e)
  const located = /^((?:(?!: ).)+?:\d+:\d+): ([\s\S]*)$/u.exec(text)
  if (e instanceof ProjectError && located !== null) {
    const place = located[1] ?? ""
    const file = place.startsWith("/") ? posixRelative(process.cwd(), place) : place
    log(`${file}: error: ${located[2] ?? ""}`)
  }
  else message(text)
}

const COMPILER_COMMANDS = ["sync", "check", "status", "generate"]

function isCommand(name: string): name is Command {
  return Object.hasOwn(COMMANDS, name)
}

async function main(argv: readonly string[]): Promise<number> {
  const [command, ...rest] = argv
  if (command === undefined) {
    process.stderr.write(USAGE)
    return 252
  }
  if (COMPILER_COMMANDS.includes(command)) {
    const release = packageVersion()
    message(
      `the leanfran compiler that ran this package is older than the npm package leanfran ${release}; install the compiler of this release with nix profile install 'github:conao3/lean-leanfran/v${release}#leanfran'`,
    )
    return 255
  }
  if (isHelp(command)) {
    process.stdout.write(USAGE)
    return 0
  }
  if (!isCommand(command)) return usageError(PLACE, `unknown command '${command}'`)
  if (rest.some(isHelp)) {
    process.stdout.write(commandUsage(command))
    return 0
  }
  if (!checkVersions()) return 255
  const unknown = rest[0]
  if (unknown !== undefined)
    return usageError(`${PLACE} ${command}`, `unknown option '${unknown}' for ${command}`)
  const input = await readInput(command)
  const result = command === "scan" ? await scan(input) : await translate(input)
  process.stdout.write(`${JSON.stringify(result)}\n`)
  return 0
}

try {
  process.exitCode = await main(process.argv.slice(2))
} catch (e) {
  report(e)
  process.exitCode = e instanceof ProjectError ? e.code : 255
}
