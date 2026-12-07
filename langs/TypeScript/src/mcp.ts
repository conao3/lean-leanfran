import { spawnSync } from "node:child_process"
import { resolve } from "node:path"
import { EXIT_OK, packageVersion, resolveCompiler } from "./bootstrap.ts"

export interface JsonRpcRequest {
  jsonrpc?: string
  id?: string | number | null
  method: string
  params?: Record<string, unknown>
}

export interface JsonRpcResponse {
  jsonrpc: "2.0"
  id: string | number | null
  result?: unknown
  error?: { code: number; message: string; data?: unknown }
}

const VALID_LANGS: ReadonlySet<string> = new Set([
  "rust",
  "python",
  "typescript",
  "clojure",
  "php",
  "go",
  "c",
])

export interface McpToolDefinition {
  name: string
  description: string
  inputSchema: Record<string, unknown>
}

export const MCP_TOOLS: readonly McpToolDefinition[] = [
  {
    name: "leanfran_doctor",
    description:
      "Inspect the local leanfran compiler, Lean 4 toolchain, Lake, and checksum tool availability.",
    inputSchema: {
      type: "object",
      properties: {},
      additionalProperties: false,
    },
  },
  {
    name: "leanfran_status",
    description:
      "Run `leanfran status --output json` (no Lean or Lake required) to inspect generated block freshness and proof obligation status.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
        lang: {
          type: "string",
          enum: ["rust", "python", "typescript", "clojure", "php", "go", "c"],
          description:
            "Optional backend language; omit to check every [embed.<lang>] in leanfran.toml.",
        },
      },
      additionalProperties: false,
    },
  },
  {
    name: "leanfran_sync",
    description:
      "Build embedded Lean blocks with Lake, generate native host files, and update leanfran.manifest.json.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
        lang: {
          type: "string",
          enum: ["rust", "python", "typescript", "clojure", "php", "go", "c"],
          description:
            "Optional backend language; omit to sync every [embed.<lang>] in leanfran.toml.",
        },
      },
      additionalProperties: false,
    },
  },
  {
    name: "leanfran_check",
    description:
      "Run `leanfran check` to sync blocks, translate bound host functions, check Lean proofs, emit csimp replacements, and update leanfran.lock.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
        lang: {
          type: "string",
          enum: ["rust", "python", "typescript", "clojure", "php", "go", "c"],
          description:
            "Optional backend language; omit to check every [embed.<lang>] in leanfran.toml.",
        },
        requireProved: {
          type: "boolean",
          description:
            "Pass `--require proved` to fail if any obligation is unproved or uses sorry.",
        },
      },
      additionalProperties: false,
    },
  },
  {
    name: "leanfran_counterexample",
    description:
      "Run deterministic random model tests with shrinking (LEANFRAN_RUNS and LEANFRAN_SEED) and extract counterexample diagnostics.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
        lang: {
          type: "string",
          enum: ["rust", "python", "typescript", "clojure", "php", "go", "c"],
          description: "Target language whose test runner should execute model tests.",
        },
        runs: { type: "integer", minimum: 1, description: "LEANFRAN_RUNS value (default 200)." },
        seed: { type: "integer", minimum: 0, description: "LEANFRAN_SEED value (default 1)." },
      },
      required: ["lang"],
      additionalProperties: false,
    },
  },
]

function parseJsonSafe(text: string): unknown {
  try {
    return JSON.parse(text)
  } catch {
    return null
  }
}

export function extractCounterexamples(output: string): string[] {
  const lines = output.split(/\r?\n/u)
  const blocks: string[] = []
  for (let i = 0; i < lines.length; i++) {
    const line = lines[i] ?? ""
    if (
      line.includes("[refines]: mismatch") ||
      line.includes("does not hold (seed ") ||
      line.includes("the spec failed")
    ) {
      const snippet = [line]
      for (let j = i + 1; j < Math.min(lines.length, i + 6); j++) {
        const next = lines[j] ?? ""
        if (/^\s+(input|expected|got|result|error):/u.test(next)) {
          snippet.push(next)
        } else {
          break
        }
      }
      blocks.push(snippet.join("\n"))
    }
  }
  return blocks
}

async function runCompilerTool(
  subcommand: string,
  args: {
    dir?: string | undefined
    lang?: string | undefined
    requireProved?: boolean | undefined
    outputJson?: boolean | undefined
  },
): Promise<{
  ok: boolean
  exitCode: number
  command: string[]
  stdout: string
  stderr: string
  parsed?: unknown
}> {
  const compiler = await resolveCompiler({ allowDownload: true })
  const cliArgs: string[] = []
  if (args.lang) {
    if (!VALID_LANGS.has(args.lang)) {
      return {
        ok: false,
        exitCode: 252,
        command: [compiler],
        stdout: "",
        stderr: `unsupported language: ${args.lang}`,
      }
    }
    cliArgs.push("--lang", args.lang)
  }
  cliArgs.push(subcommand)
  if (args.dir) cliArgs.push("--dir", resolve(args.dir))
  if (args.requireProved) cliArgs.push("--require", "proved")
  if (args.outputJson) cliArgs.push("--output", "json")

  const proc = spawnSync(compiler, cliArgs, { encoding: "utf8", maxBuffer: 20 * 1024 * 1024 })
  if (proc.error) {
    return {
      ok: false,
      exitCode: 255,
      command: [compiler, ...cliArgs],
      stdout: "",
      stderr: proc.error.message,
    }
  }
  const exitCode = proc.status ?? 255
  const stdout = proc.stdout ?? ""
  const stderr = proc.stderr ?? ""
  const parsed = args.outputJson ? parseJsonSafe(stdout) : undefined
  return {
    ok: exitCode === EXIT_OK,
    exitCode,
    command: [compiler, ...cliArgs],
    stdout,
    stderr,
    ...(parsed !== undefined ? { parsed } : {}),
  }
}

function testRunnerForLang(lang: string): [string, string[]] | null {
  switch (lang) {
    case "rust":
      return ["cargo", ["test"]]
    case "python":
      return ["uv", ["run", "pytest", "-q"]]
    case "typescript":
      return ["pnpm", ["test"]]
    case "clojure":
      return ["clojure", ["-X", "leanfran.tools/check"]]
    case "php":
      return ["vendor/bin/phpunit", []]
    case "go":
      return ["go", ["test", "./..."]]
    case "c":
      return ["make", ["test"]]
    default:
      return null
  }
}

export async function callTool(
  name: string,
  rawArgs: Record<string, unknown> = {},
): Promise<{ content: [{ type: "text"; text: string }]; isError: boolean }> {
  try {
    if (name === "leanfran_doctor") {
      let compilerPath: string | null = null
      let compilerVersion: string | null = null
      try {
        compilerPath = await resolveCompiler({ allowDownload: false })
        const v = spawnSync(compilerPath, ["--version"], { encoding: "utf8", timeout: 10_000 })
        compilerVersion = v.status === 0 ? (v.stdout ?? "").trim() : null
      } catch {
        compilerPath = null
      }
      const leanRes = spawnSync("lean", ["--version"], { encoding: "utf8", timeout: 10_000 })
      const lakeRes = spawnSync("lake", ["--version"], { encoding: "utf8", timeout: 10_000 })
      const report = {
        ok: compilerPath !== null && leanRes.status === 0 && lakeRes.status === 0,
        package_version: packageVersion(),
        compiler: { found: compilerPath !== null, path: compilerPath, version: compilerVersion },
        lean: {
          found: leanRes.status === 0,
          version: leanRes.status === 0 ? (leanRes.stdout ?? "").trim().split("\n")[0] : null,
        },
        lake: {
          found: lakeRes.status === 0,
          version: lakeRes.status === 0 ? (lakeRes.stdout ?? "").trim().split("\n")[0] : null,
        },
      }
      return {
        content: [{ type: "text", text: JSON.stringify(report, null, 2) }],
        isError: !report.ok,
      }
    }

    if (name === "leanfran_status") {
      const res = await runCompilerTool("status", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: typeof rawArgs["lang"] === "string" ? rawArgs["lang"] : undefined,
        outputJson: true,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_sync") {
      const res = await runCompilerTool("sync", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: typeof rawArgs["lang"] === "string" ? rawArgs["lang"] : undefined,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_check") {
      const res = await runCompilerTool("check", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: typeof rawArgs["lang"] === "string" ? rawArgs["lang"] : undefined,
        requireProved: rawArgs["requireProved"] === true,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_counterexample") {
      const lang = typeof rawArgs["lang"] === "string" ? rawArgs["lang"] : ""
      const runner = testRunnerForLang(lang)
      if (!runner) {
        return {
          content: [{ type: "text", text: JSON.stringify({ error: `unsupported lang: ${lang}` }) }],
          isError: true,
        }
      }
      const runs = typeof rawArgs["runs"] === "number" ? Math.floor(rawArgs["runs"]) : 200
      const seed = typeof rawArgs["seed"] === "number" ? Math.floor(rawArgs["seed"]) : 1
      const cwd = typeof rawArgs["dir"] === "string" ? resolve(rawArgs["dir"]) : process.cwd()
      const proc = spawnSync(runner[0], runner[1], {
        cwd,
        encoding: "utf8",
        maxBuffer: 20 * 1024 * 1024,
        env: {
          ...process.env,
          LEANFRAN_RUNS: String(runs),
          LEANFRAN_SEED: String(seed),
        },
      })
      const combined = `${proc.stdout ?? ""}\n${proc.stderr ?? ""}`
      const counterexamples = extractCounterexamples(combined)
      const payload = {
        ok: !proc.error && proc.status === 0,
        exitCode: proc.status ?? 255,
        runs,
        seed,
        counterexamples,
        stdout: proc.stdout ?? "",
        stderr: proc.error ? proc.error.message : (proc.stderr ?? ""),
      }
      return {
        content: [{ type: "text", text: JSON.stringify(payload, null, 2) }],
        isError: !payload.ok,
      }
    }

    return {
      content: [{ type: "text", text: JSON.stringify({ error: `unknown tool: ${name}` }) }],
      isError: true,
    }
  } catch (err) {
    const message = err instanceof Error ? err.message : String(err)
    return {
      content: [{ type: "text", text: JSON.stringify({ error: message }) }],
      isError: true,
    }
  }
}

function toRecord(value: unknown): Record<string, unknown> {
  if (typeof value !== "object" || value === null || Array.isArray(value)) return {}
  return Object.fromEntries(Object.entries(value))
}

function parseRpcRequest(line: string): JsonRpcRequest | null {
  let raw: unknown
  try {
    raw = JSON.parse(line)
  } catch {
    return null
  }
  const obj = toRecord(raw)
  if (typeof obj["method"] !== "string") return null
  const idVal = obj["id"]
  const id =
    typeof idVal === "string" || typeof idVal === "number" || idVal === null ? idVal : undefined
  const params =
    typeof obj["params"] === "object" && obj["params"] !== null
      ? toRecord(obj["params"])
      : undefined
  return {
    ...(typeof obj["jsonrpc"] === "string" ? { jsonrpc: obj["jsonrpc"] } : {}),
    ...(id !== undefined ? { id } : {}),
    method: obj["method"],
    ...(params !== undefined ? { params } : {}),
  }
}

function writeRpcResponse(res: JsonRpcResponse): void {
  process.stdout.write(`${JSON.stringify(res)}\n`)
}

export async function handleRpcMessage(msg: JsonRpcRequest): Promise<JsonRpcResponse | null> {
  if (msg.id === undefined) {
    // Notification (for example notifications/initialized): no response.
    return null
  }
  const id = msg.id ?? null
  switch (msg.method) {
    case "initialize":
      return {
        jsonrpc: "2.0",
        id,
        result: {
          protocolVersion: "2024-11-05",
          capabilities: { tools: {} },
          serverInfo: { name: "leanfran-mcp", version: packageVersion() },
        },
      }
    case "ping":
      return { jsonrpc: "2.0", id, result: {} }
    case "tools/list":
      return { jsonrpc: "2.0", id, result: { tools: MCP_TOOLS } }
    case "tools/call": {
      const params = msg.params ?? {}
      const name = typeof params["name"] === "string" ? params["name"] : ""
      const args = toRecord(params["arguments"])
      const result = await callTool(name, args)
      return { jsonrpc: "2.0", id, result }
    }
    default:
      return {
        jsonrpc: "2.0",
        id,
        error: { code: -32601, message: `Method not found: ${msg.method}` },
      }
  }
}

export async function runMcpServer(): Promise<number> {
  process.stdin.setEncoding("utf8")
  let buffer = ""

  async function drain(): Promise<void> {
    while (true) {
      const newline = buffer.indexOf("\n")
      if (newline === -1) return
      const line = buffer.slice(0, newline).trim()
      buffer = buffer.slice(newline + 1)
      if (!line) continue
      const parsed = parseRpcRequest(line)
      if (!parsed) {
        writeRpcResponse({
          jsonrpc: "2.0",
          id: null,
          error: { code: -32700, message: "Parse error" },
        })
        continue
      }
      const response = await handleRpcMessage(parsed)
      if (response) writeRpcResponse(response)
    }
  }

  return await new Promise<number>((resolveExit) => {
    let chain = Promise.resolve()
    process.stdin.on("data", (chunk: string) => {
      buffer += chunk
      chain = chain.then(drain)
    })
    process.stdin.on("end", () => {
      void chain.then(() => resolveExit(EXIT_OK))
    })
  })
}
