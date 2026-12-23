import { spawnSync } from "node:child_process"
import { createHash } from "node:crypto"
import { existsSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from "node:fs"
import { tmpdir } from "node:os"
import { basename, delimiter, dirname, join, resolve } from "node:path"
import { EXIT_OK, EXIT_USAGE, resolveCompiler } from "./bootstrap.ts"

type Span = [number, number, number, number, 0 | 2, number]
interface Diagnostic {
  start: number
  length: number
  code: number
  messageText: string
}
interface Transform {
  text: string
  extension: ".ts"
  mappings: Span[]
  diagnostics: Diagnostic[]
}

function record(value: unknown): Record<string, unknown> {
  return value && typeof value === "object" ? Object.fromEntries(Object.entries(value)) : {}
}

export function lineColToUtf16(text: string, line: number, column: number): number {
  let offset = 0
  for (let i = 1; i < line; i++) {
    const newline = text.indexOf("\n", offset)
    if (newline < 0) return text.length
    offset = newline + 1
  }
  while (column-- > 0 && offset < text.length && text[offset] !== "\r" && text[offset] !== "\n") {
    offset += (text.codePointAt(offset) ?? 0) > 0xffff ? 2 : 1
  }
  return offset
}

export function parseLeanDiagnostics(stdout: string, content: string): Diagnostic[] {
  function position(value: unknown): number {
    const { line, column } = record(value)
    return lineColToUtf16(
      content,
      typeof line === "number" ? line : 1,
      typeof column === "number" ? column : 0,
    )
  }
  const diagnostics: Diagnostic[] = []
  for (const line of stdout.split("\n")) {
    let message: unknown
    try {
      message = JSON.parse(line)
    } catch {
      continue
    }
    const { severity, pos, endPos, data } = record(message)
    // TS 7.1 treats every mapper diagnostic as an error, even with category 0.
    if (severity !== "error") continue
    const start = position(pos)
    diagnostics.push({
      start,
      length: endPos ? Math.max(0, position(endPos) - start) : 0,
      code: 101,
      messageText: typeof data === "string" ? data : "Lean error",
    })
  }
  return diagnostics
}

// Preserve UTF-16 offsets, including both halves of any surrogate pair in a comment.
function maskComments(source: string): string {
  const chars = source.split("")
  let depth = 0
  let quoted = false
  let line = false
  for (let i = 0; i < source.length; i++) {
    const ch = source[i]
    if (ch === "\n") {
      line = false
      continue
    }
    if (line) chars[i] = " "
    else if (quoted) {
      chars[i] = " "
      if (ch === "\\") i++
      else if (ch === '"') quoted = false
    } else if (source.startsWith("/-", i) || (depth && source.startsWith("-/", i))) {
      depth += ch === "/" ? 1 : -1
      chars[i] = chars[i + 1] = " "
      i++
    } else if (depth) chars[i] = " "
    else if (source.startsWith("--", i)) {
      line = true
      chars[i] = " "
    } else if (ch === '"') {
      quoted = true
      chars[i] = " "
    }
  }
  return chars.join("")
}

interface Declaration {
  full: string
  short: string
  start: number
  kind: string
}

function declarations(source: string): Declaration[] {
  const scopes: string[] = []
  const result: Declaration[] = []
  const command =
    /^[ \t]*(?:@\[[^\n]*?\]\s*)?(?:(?:public|protected|noncomputable|partial|unsafe)\s+)*(namespace|section|mutual|end|def|opaque|abbrev|structure|inductive)\b(?:[ \t]+([\p{L}\p{N}_'.!?]+))?/gmu
  for (const match of maskComments(source).matchAll(command)) {
    const [, kind, name] = match
    if (kind === "end") scopes.pop()
    else if (kind === "namespace" || kind === "section" || kind === "mutual")
      scopes.push(kind === "namespace" ? (name ?? "") : "")
    else if (kind && name) {
      const short = name.slice(name.lastIndexOf(".") + 1)
      const full = [...scopes, name].filter(Boolean).join(".")
      result.push({ full, short, kind, start: match.index + match[0].length - short.length })
    }
  }
  return result
}

export function computeMappings(virtual: string, original: string, summary?: unknown): Span[] {
  const data = record(record(Array.isArray(summary) ? summary[0] : summary).data)
  const names = new Map<string, string>()
  for (const pairs of [data.public, data.types]) {
    if (!Array.isArray(pairs)) continue
    for (const pair of pairs) {
      const { lean, name } = record(pair)
      if (typeof name === "string" && typeof lean === "string") names.set(name, lean)
    }
  }
  const raw = process.env.LEANFRAN_CONTENT_MAPPER_FEATURES
  const features = raw && /^\d+$/.test(raw) && Number(raw) <= 1048575 ? Number(raw) : 9
  const decls = declarations(original)
  const spans: Span[] = []
  // Nested functions are exported as namespace properties such as "readonly f: typeof A$f".
  const exports =
    /^(export (function|type|interface|const) |[ \t]+readonly )([\w$]+)(?:: typeof ([\w$]+))?/gm
  for (const match of virtual.matchAll(exports)) {
    const [, prefix, kind, name, target] = match
    if (!name || !prefix) continue
    const lean = names.get(target?.replaceAll("$", ".") ?? name)
    if (!kind && (!target || !lean)) continue
    const candidates = decls.filter((d) => {
      if (lean ? d.full !== lean : d.short !== name) return false
      if (kind === "const" || d.kind === "abbrev") return true
      return (!kind || kind === "function") === (d.kind === "def" || d.kind === "opaque")
    })
    const decl = candidates[0]
    if (decl && candidates.length === 1)
      spans.push([
        match.index + prefix.length,
        name.length,
        decl.start,
        decl.short.length,
        name === decl.short ? 0 : 2,
        features,
      ])
  }
  return spans
}

function lakePaths(root: string): string[] {
  const lake = join(root, ".lake")
  const packages = join(lake, "packages")
  const paths = [join(lake, "build/lib/lean")]
  if (existsSync(packages)) {
    for (const name of readdirSync(packages)) {
      paths.push(
        join(packages, name, ".lake/build/lib/lean"),
        join(packages, name, "build/lib/lean"),
      )
    }
  }
  return paths.filter((path) => existsSync(path))
}

let libdir: string | undefined
function leanLib(lean: string): string {
  if (process.env.LEAN_LIB) return process.env.LEAN_LIB
  if (libdir) return libdir
  const result = spawnSync(lean, ["--print-libdir"], { encoding: "utf8" })
  if (result.status !== 0 || !result.stdout.trim()) {
    throw new Error(
      `Cannot find Lean's library. Set LEAN_BIN or LEAN_LIB. ${result.error?.message ?? result.stderr}`,
    )
  }
  libdir = result.stdout.trim()
  return libdir
}

async function compiler(selfArgv1?: string): Promise<[string, ...string[]]> {
  const override = process.env.LEANFRAN_CMD
  if (override) {
    let cmd: unknown
    try {
      cmd = JSON.parse(override)
    } catch {
      cmd = null
    }
    if (!Array.isArray(cmd) || !cmd[0] || !cmd.every((arg) => typeof arg === "string")) {
      throw new Error("Set LEANFRAN_CMD to a JSON array of command and arguments")
    }
    return [cmd[0], ...cmd.slice(1)]
  }
  const path = await resolveCompiler({ allowDownload: false, selfArgv1 })
  return [resolve(path)]
}

function empty(diagnostics: Diagnostic[]): Transform {
  return { text: "export {};\n", extension: ".ts", mappings: [], diagnostics }
}

function failure(messageText: string): Transform {
  return empty([{ start: 0, length: 0, code: 102, messageText }])
}

async function transformLean(
  fileName: string,
  content: string,
  paths: string[],
  selfArgv1?: string,
): Promise<Transform> {
  const mod =
    basename(fileName, ".lean")
      .replace(/[^\p{L}\p{N}_]/gu, "_")
      .replace(/^(?=\d)/, "_") || "Main"
  const lean = process.env.LEAN_BIN || "lean"
  const lib = leanLib(lean)
  const tmp = mkdtempSync(join(tmpdir(), "leanfran-mapper-"))
  try {
    const search = [tmp, ...paths]
    const env = {
      ...process.env,
      LEAN_PATH: [...search, lib, process.env.LEAN_PATH].filter(Boolean).join(delimiter),
    }
    const options = { cwd: tmp, env, encoding: "utf8" as const, maxBuffer: 16 * 1024 * 1024 }
    const source = join(tmp, mod + ".lean")
    writeFileSync(source, content)
    const result = spawnSync(lean, ["--json", "-o", join(tmp, mod + ".olean"), source], options)
    if (result.error) return failure(`Cannot run Lean. Check LEAN_BIN. ${result.error.message}`)
    const diagnostics = parseLeanDiagnostics(result.stdout, content)
    if (diagnostics.length) return empty(diagnostics)
    if (result.status !== 0)
      return failure(
        `Lean failed: ${result.stderr || result.stdout || result.signal || result.status}`,
      )

    const [cmd, ...prefix] = await compiler(selfArgv1)
    const out = join(tmp, mod + ".ts")
    const gen = spawnSync(
      cmd,
      [
        ...prefix,
        "--lang",
        "typescript",
        "module",
        "generate",
        "--module-name",
        mod,
        ...search.flatMap((path) => ["--search-path", path]),
        "--output-file",
        out,
        "--output",
        "json",
      ],
      options,
    )
    if (gen.status !== 0)
      return failure(
        `leanfran generation failed: ${gen.error?.message ?? (gen.stderr || gen.stdout || gen.signal || gen.status)}`,
      )
    const text = readFileSync(out, "utf8")
    let summary: unknown
    try {
      summary = JSON.parse(gen.stdout)
    } catch {
      /* Older compilers may omit the summary. */
    }
    return {
      text,
      extension: ".ts",
      mappings: computeMappings(text, content, summary),
      diagnostics,
    }
  } finally {
    rmSync(tmp, { recursive: true, force: true })
  }
}

class Project {
  private cache = new Map<string, Transform>()
  private paths: string[]
  constructor(root: string) {
    this.paths = lakePaths(root)
  }

  async transform(fileName: string, content: string, selfArgv1?: string): Promise<Transform> {
    const key = fileName + ":" + createHash("sha256").update(content).digest("hex")
    const cached = this.cache.get(key)
    if (cached) this.cache.delete(key)
    const result = cached ?? (await transformLean(fileName, content, this.paths, selfArgv1))
    if (!result.diagnostics.some((d) => d.code === 102)) {
      if (this.cache.size >= 64) this.cache.delete(this.cache.keys().next().value ?? "")
      this.cache.set(key, result)
    }
    return result
  }
}

async function* frames(): AsyncGenerator {
  let buffer = Buffer.alloc(0)
  for await (const chunk of process.stdin) {
    buffer = Buffer.concat([buffer, chunk])
    while (true) {
      const end = buffer.indexOf("\r\n\r\n")
      if (end < 0) break
      const header = buffer.toString("ascii", 0, end)
      const length = Number(/^Content-Length:\s*(\d+)\s*$/im.exec(header)?.[1])
      if (!Number.isSafeInteger(length)) {
        buffer = buffer.subarray(end + 4)
        yield undefined
        continue
      }
      const next = end + 4 + length
      if (buffer.length < next) break
      const body = buffer.toString("utf8", end + 4, next)
      buffer = buffer.subarray(next)
      try {
        yield JSON.parse(body)
      } catch {
        yield undefined
      }
    }
  }
}

function send(response: object): Promise<void> {
  const body = JSON.stringify({ jsonrpc: "2.0", ...response })
  return new Promise((done, reject) => {
    process.stdout.write(`Content-Length: ${Buffer.byteLength(body)}\r\n\r\n${body}`, (err) =>
      err ? reject(err) : done(),
    )
  })
}

export async function runContentMapper(args: string[], selfArgv1?: string): Promise<number> {
  if (args.length) {
    const help = args.length === 1 && (args[0] === "--help" || args[0] === "-h")
    const stream = help ? process.stdout : process.stderr
    stream.write(
      "Usage: leanfran content-mapper [--help]\nTypeScript 7.1 Content Mapper for .lean files (stdio).\n",
    )
    return help ? EXIT_OK : EXIT_USAGE
  }
  const projects = new Map<string, Project>()
  let shutdown = false
  for await (const request of frames()) {
    const { id, method, params } = record(request)
    if (typeof method !== "string") {
      await send({
        id: null,
        error:
          request === undefined
            ? { code: -32700, message: "Parse error" }
            : { code: -32600, message: "Invalid request" },
      })
      continue
    }
    if (method === "exit") break
    const { projectHandle, projectDir, configFileName, configFile, fileName, content } =
      record(params)
    const handle = typeof projectHandle === "string" ? projectHandle : ""
    let result: unknown = null
    let error: { code: number; message: string } | undefined
    try {
      if (shutdown) error = { code: -32600, message: "Server shut down" }
      else if (method === "initialize")
        result = { positionEncoding: "utf-16", diagnosticSource: "Lean" }
      else if (method === "openProject") {
        const config = configFileName ?? configFile
        const root =
          typeof projectDir === "string"
            ? projectDir
            : typeof config === "string"
              ? dirname(config)
              : "."
        projects.set(handle, new Project(resolve(root)))
        result = { configIdentity: "" }
      } else if (method === "closeProject") projects.delete(handle)
      else if (method === "shutdown") {
        projects.clear()
        shutdown = true
      } else if (method === "transform") {
        if (typeof fileName !== "string" || typeof content !== "string") {
          error = { code: -32602, message: "Expected string fileName and content" }
        } else {
          const project = projects.get(handle) ?? new Project(dirname(resolve(fileName)))
          projects.set(handle, project)
          result = await project.transform(fileName, content, selfArgv1)
        }
      } else error = { code: -32601, message: "Method not found" }
    } catch (err) {
      const message = err instanceof Error ? err.message : String(err)
      if (method === "transform")
        result = failure(`${message}. Check Lean and run leanfran setup or set LEANFRAN_CLI.`)
      else error = { code: -32603, message }
    }
    if (id !== undefined) await send(error ? { id, error } : { id, result })
  }
  return EXIT_OK
}
