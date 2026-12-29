import { spawnSync } from "node:child_process"
import { createHash } from "node:crypto"
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs"
import { tmpdir } from "node:os"
import { dirname, join, resolve } from "node:path"
import { EXIT_OK, EXIT_USAGE } from "./bootstrap.ts"
import {
  compilerCommand,
  computeMappings,
  type Diagnostic,
  generateArgs,
  lakePaths,
  leanEnv,
  moduleNameOf,
  parseLeanDiagnostics,
  record,
  type Span,
} from "./lean-source.ts"

interface Transform {
  text: string
  extension: ".ts"
  mappings: Span[]
  diagnostics: Diagnostic[]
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
  const mod = moduleNameOf(fileName)
  const lean = process.env.LEAN_BIN || "lean"
  const tmp = mkdtempSync(join(tmpdir(), "leanfran-mapper-"))
  try {
    const search = [tmp, ...paths]
    const env = leanEnv(lean, search)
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

    const [cmd, ...prefix] = await compilerCommand({ allowDownload: false, selfArgv1 })
    const out = join(tmp, mod + ".ts")
    const gen = spawnSync(cmd, [...prefix, ...generateArgs(mod, search, out)], options)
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
