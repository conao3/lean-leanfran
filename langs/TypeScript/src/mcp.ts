import { spawnSync } from "node:child_process"
import { existsSync, readFileSync } from "node:fs"
import { join, resolve } from "node:path"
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

export const SUPPORTED_LANGS = [
  "rust",
  "python",
  "typescript",
  "clojure",
  "php",
  "go",
  "c",
  "java",
  "ruby",
  "swift",
  "csharp",
  "elixir",
  "kotlin",
  "dart",
  "zig",
  "cpp",
] as const

export const VALID_LANGS: ReadonlySet<string> = new Set<string>(SUPPORTED_LANGS)

const DEFAULT_TOOL_TIMEOUT_MS = 300_000
const MAX_COUNTEREXAMPLE_RUNS = 100_000

function getToolTimeoutMs(): number {
  const raw = process.env["LEANFRAN_MCP_TIMEOUT_MS"]
  if (!raw) return DEFAULT_TOOL_TIMEOUT_MS
  const parsed = Number(raw)
  return Number.isInteger(parsed) && parsed > 0 ? parsed : DEFAULT_TOOL_TIMEOUT_MS
}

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
          enum: [...SUPPORTED_LANGS],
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
          enum: [...SUPPORTED_LANGS],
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
          enum: [...SUPPORTED_LANGS],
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
    name: "leanfran_generate",
    description: "Run [[generate]] tables from leanfran.toml or check their outputs.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
        check: { type: "boolean", description: "Check freshness without writing files." },
        only: { type: "string", minLength: 1, description: "Selector passed to --only." },
      },
      additionalProperties: false,
    },
  },
  {
    name: "leanfran_config_check",
    description: "Validate leanfran.toml without building or generating files.",
    inputSchema: {
      type: "object",
      properties: {
        dir: { type: "string", description: "Project directory (defaults to current directory)." },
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
          enum: [...SUPPORTED_LANGS],
          description: "Target language whose test runner should execute model tests.",
        },
        runs: {
          type: "integer",
          minimum: 1,
          maximum: MAX_COUNTEREXAMPLE_RUNS,
          description: "LEANFRAN_RUNS value (1..100000, default 200).",
        },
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
    lang?: unknown
    check?: boolean
    only?: string | undefined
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
  if (args.lang !== undefined) {
    if (typeof args.lang !== "string" || !VALID_LANGS.has(args.lang)) {
      const label = typeof args.lang === "string" ? args.lang : JSON.stringify(args.lang)
      return {
        ok: false,
        exitCode: 252,
        command: [],
        stdout: "",
        stderr: `unsupported language: ${label}`,
      }
    }
  }
  const compiler = await resolveCompiler({ allowDownload: true })
  const cliArgs: string[] = []
  if (typeof args.lang === "string") {
    cliArgs.push("--lang", args.lang)
  }
  cliArgs.push(...subcommand.split(" "))
  if (args.dir) cliArgs.push("--dir", resolve(args.dir))
  if (args.check) cliArgs.push("--check")
  if (args.only) cliArgs.push("--only", args.only)
  if (args.requireProved) cliArgs.push("--require", "proved")
  if (args.outputJson) cliArgs.push("--output", "json")

  const proc = spawnSync(compiler, cliArgs, {
    encoding: "utf8",
    maxBuffer: 20 * 1024 * 1024,
    timeout: getToolTimeoutMs(),
  })
  if (proc.error) {
    return {
      ok: false,
      exitCode: 255,
      command: [compiler, ...cliArgs],
      stdout: proc.stdout ?? "",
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

export function testRunnerForLang(
  lang: string,
  cwd: string = process.cwd(),
): [string, string[]] | null {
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
    case "java": {
      const cp = process.env["LEANFRAN_JAVA_CLASSPATH"]
      if (cp && cp.length > 0) {
        return ["java", ["-cp", cp, "io.github.conao3.leanfran.cli.ModelTester"]]
      }
      if (existsSync(join(cwd, "gradlew"))) return [join(cwd, "gradlew"), ["test"]]
      if (existsSync(join(cwd, "mvnw"))) return [join(cwd, "mvnw"), ["test"]]
      return ["mvn", ["test"]]
    }
    case "ruby":
      return existsSync(join(cwd, "Gemfile"))
        ? ["bundle", ["exec", "rake", "test"]]
        : ["rake", ["test"]]
    case "swift":
      return ["swift", ["test"]]
    case "csharp":
      return ["dotnet", ["test"]]
    case "elixir":
      return ["mix", ["test"]]
    case "kotlin":
      if (existsSync(join(cwd, "gradlew"))) return [join(cwd, "gradlew"), ["test"]]
      if (existsSync(join(cwd, "mvnw"))) return [join(cwd, "mvnw"), ["test"]]
      if (existsSync(join(cwd, "pom.xml"))) return ["mvn", ["test"]]
      return ["gradle", ["test"]]
    case "dart":
      return existsSync(join(cwd, "test", "models.dart"))
        ? ["dart", ["run", "test/models.dart"]]
        : ["dart", ["test"]]
    case "zig": {
      const build = join(cwd, "build.zig")
      const hasTestStep =
        existsSync(build) && /\.step\(\s*"test"/u.test(readFileSync(build, "utf8"))
      return ["zig", ["build", hasTestStep ? "test" : "run"]]
    }
    case "cpp": {
      const makefile = ["GNUmakefile", "makefile", "Makefile"]
        .map((name) => join(cwd, name))
        .find((path) => existsSync(path))
      if (makefile && /leanfran\.mk|leanfran-model-test/u.test(readFileSync(makefile, "utf8"))) {
        return ["make", ["leanfran-model-test"]]
      }
      // make expands $(shell ...) itself, so the runner needs no shell.
      return [
        "make",
        [
          "-f",
          "leanfran-cpp/leanfran.mk",
          "CPPFLAGS=$(shell pkg-config --cflags leanfran-cpp)",
          "LDLIBS=$(shell pkg-config --libs leanfran-cpp)",
          "leanfran-model-test",
        ],
      ]
    }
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

    if (name === "leanfran_generate" || name === "leanfran_config_check") {
      const { dir, check, only } = rawArgs
      const generate = name === "leanfran_generate"
      if (dir !== undefined && typeof dir !== "string") throw new Error("dir must be a string")
      if (check !== undefined && typeof check !== "boolean")
        throw new Error("check must be boolean")
      if (only !== undefined && (typeof only !== "string" || !only.trim())) {
        throw new Error("only must be a non-empty string")
      }
      const res = await runCompilerTool(generate ? "generate" : "config check", {
        dir,
        check: generate && check === true,
        only: generate ? only : undefined,
        outputJson: true,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_status") {
      const res = await runCompilerTool("status", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: rawArgs["lang"],
        outputJson: true,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_sync") {
      const res = await runCompilerTool("sync", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: rawArgs["lang"],
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_check") {
      const res = await runCompilerTool("check", {
        dir: typeof rawArgs["dir"] === "string" ? rawArgs["dir"] : undefined,
        lang: rawArgs["lang"],
        requireProved: rawArgs["requireProved"] === true,
      })
      return { content: [{ type: "text", text: JSON.stringify(res, null, 2) }], isError: !res.ok }
    }

    if (name === "leanfran_counterexample") {
      const lang = typeof rawArgs["lang"] === "string" ? rawArgs["lang"] : ""
      const cwd = typeof rawArgs["dir"] === "string" ? resolve(rawArgs["dir"]) : process.cwd()
      const runner = testRunnerForLang(lang, cwd)
      if (!runner) {
        return {
          content: [{ type: "text", text: JSON.stringify({ error: `unsupported lang: ${lang}` }) }],
          isError: true,
        }
      }
      let runs = 200
      if (rawArgs["runs"] !== undefined) {
        const rawRuns = rawArgs["runs"]
        if (
          typeof rawRuns !== "number" ||
          !Number.isInteger(rawRuns) ||
          rawRuns < 1 ||
          rawRuns > MAX_COUNTEREXAMPLE_RUNS
        ) {
          return {
            content: [
              {
                type: "text",
                text: JSON.stringify({
                  error: `runs must be an integer between 1 and ${MAX_COUNTEREXAMPLE_RUNS}`,
                }),
              },
            ],
            isError: true,
          }
        }
        runs = rawRuns
      }
      let seed = 1
      if (rawArgs["seed"] !== undefined) {
        const rawSeed = rawArgs["seed"]
        if (
          typeof rawSeed !== "number" ||
          !Number.isInteger(rawSeed) ||
          !Number.isSafeInteger(rawSeed) ||
          rawSeed < 0
        ) {
          return {
            content: [
              {
                type: "text",
                text: JSON.stringify({ error: "seed must be a non-negative integer" }),
              },
            ],
            isError: true,
          }
        }
        seed = rawSeed
      }
      const proc = spawnSync(runner[0], runner[1], {
        cwd,
        encoding: "utf8",
        maxBuffer: 20 * 1024 * 1024,
        timeout: getToolTimeoutMs(),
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

export type RpcParseOutcome =
  | { ok: true; request: JsonRpcRequest }
  | { ok: false; response: JsonRpcResponse }

export function parseRpcLine(line: string): RpcParseOutcome {
  let raw: unknown
  try {
    raw = JSON.parse(line)
  } catch {
    return {
      ok: false,
      response: {
        jsonrpc: "2.0",
        id: null,
        error: { code: -32700, message: "Parse error" },
      },
    }
  }
  if (typeof raw !== "object" || raw === null || Array.isArray(raw)) {
    return {
      ok: false,
      response: {
        jsonrpc: "2.0",
        id: null,
        error: { code: -32600, message: "Invalid Request" },
      },
    }
  }
  const obj = toRecord(raw)
  let id: string | number | null | undefined
  if ("id" in obj) {
    const idVal = obj["id"]
    if (
      typeof idVal === "string" ||
      (typeof idVal === "number" && Number.isFinite(idVal)) ||
      idVal === null
    ) {
      id = idVal
    } else {
      return {
        ok: false,
        response: {
          jsonrpc: "2.0",
          id: null,
          error: { code: -32600, message: "Invalid Request" },
        },
      }
    }
  }
  const errId = id ?? null
  if (obj["jsonrpc"] !== "2.0") {
    return {
      ok: false,
      response: {
        jsonrpc: "2.0",
        id: errId,
        error: { code: -32600, message: "Invalid Request" },
      },
    }
  }
  if (typeof obj["method"] !== "string" || obj["method"].length === 0) {
    return {
      ok: false,
      response: {
        jsonrpc: "2.0",
        id: errId,
        error: { code: -32600, message: "Invalid Request" },
      },
    }
  }
  let params: Record<string, unknown> | undefined
  if ("params" in obj && obj["params"] !== undefined) {
    const rawParams = obj["params"]
    if (typeof rawParams !== "object" || rawParams === null || Array.isArray(rawParams)) {
      return {
        ok: false,
        response: {
          jsonrpc: "2.0",
          id: errId,
          error: { code: -32600, message: "Invalid Request" },
        },
      }
    }
    params = toRecord(rawParams)
  }
  return {
    ok: true,
    request: {
      jsonrpc: "2.0",
      ...(id !== undefined ? { id } : {}),
      method: obj["method"],
      ...(params !== undefined ? { params } : {}),
    },
  }
}

function writeRpcResponse(res: JsonRpcResponse): void {
  process.stdout.write(`${JSON.stringify(res)}\n`)
}

export async function handleRpcMessage(msg: JsonRpcRequest): Promise<JsonRpcResponse | null> {
  if (
    (msg.jsonrpc !== undefined && msg.jsonrpc !== "2.0") ||
    typeof msg.method !== "string" ||
    msg.method.length === 0
  ) {
    return {
      jsonrpc: "2.0",
      id: msg.id ?? null,
      error: { code: -32600, message: "Invalid Request" },
    }
  }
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

export async function processRpcLine(line: string): Promise<JsonRpcResponse | null> {
  const parsed = parseRpcLine(line)
  if (!parsed.ok) return parsed.response
  return handleRpcMessage(parsed.request)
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
      const response = await processRpcLine(line)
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
