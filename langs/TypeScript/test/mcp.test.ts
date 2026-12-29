import { chmodSync, mkdirSync, mkdtempSync, rmSync, writeFileSync } from "node:fs"
import { tmpdir } from "node:os"
import { join } from "node:path"
import { afterEach, describe, expect, test } from "vite-plus/test"
import {
  MCP_TOOLS,
  SUPPORTED_LANGS,
  VALID_LANGS,
  callTool,
  extractCounterexamples,
  handleRpcMessage,
  processRpcLine,
  testRunnerForLang,
} from "../src/mcp.ts"

const savedCli = process.env["LEANFRAN_CLI"]
const savedTimeout = process.env["LEANFRAN_MCP_TIMEOUT_MS"]

function asRecord(value: unknown): Record<string, unknown> {
  if (typeof value !== "object" || value === null || Array.isArray(value)) {
    throw new Error(`expected object, got ${typeof value}`)
  }
  return Object.fromEntries(Object.entries(value))
}

describe("leanfran MCP server", () => {
  afterEach(() => {
    if (savedCli === undefined) delete process.env["LEANFRAN_CLI"]
    else process.env["LEANFRAN_CLI"] = savedCli
    if (savedTimeout === undefined) delete process.env["LEANFRAN_MCP_TIMEOUT_MS"]
    else process.env["LEANFRAN_MCP_TIMEOUT_MS"] = savedTimeout
  })

  test("responds to initialize and tools/list", async () => {
    const init = await handleRpcMessage({ jsonrpc: "2.0", id: 1, method: "initialize" })
    expect(init).not.toBeNull()
    expect(init?.error).toBeUndefined()
    const initResult = asRecord(init?.result)
    const serverInfo = asRecord(initResult["serverInfo"])
    expect(serverInfo["name"]).toBe("leanfran-mcp")

    const list = await handleRpcMessage({ jsonrpc: "2.0", id: 2, method: "tools/list" })
    expect(list).not.toBeNull()
    const listResult = asRecord(list?.result)
    const tools = listResult["tools"]
    expect(Array.isArray(tools)).toBe(true)
    const names = (Array.isArray(tools) ? tools : []).map((t) => asRecord(t)["name"])
    expect(names).toEqual([
      "leanfran_doctor",
      "leanfran_status",
      "leanfran_sync",
      "leanfran_check",
      "leanfran_generate",
      "leanfran_config_check",
      "leanfran_counterexample",
    ])
  })

  test("accepts all 16 backend languages across schemas, compiler tools, and test runners, and rejects unknown languages", async () => {
    const expectedLangs = [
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
    ]
    expect([...SUPPORTED_LANGS]).toEqual(expectedLangs)
    expect([...VALID_LANGS]).toEqual(expectedLangs)

    for (const tool of MCP_TOOLS) {
      if (["leanfran_doctor", "leanfran_generate", "leanfran_config_check"].includes(tool.name)) {
        continue
      }
      const props = asRecord(tool.inputSchema["properties"])
      const langProp = asRecord(props["lang"])
      expect(langProp["enum"]).toEqual(expectedLangs)
    }

    for (const lang of expectedLangs) {
      expect(testRunnerForLang(lang)).not.toBeNull()
    }
    expect(testRunnerForLang("unknown")).toBeNull()
    expect(testRunnerForLang("wasm")).toBeNull()

    const workDir = mkdtempSync(join(tmpdir(), "leanfran-mcp-langs-"))
    try {
      expect(testRunnerForLang("dart", workDir)).toEqual(["dart", ["test"]])
      mkdirSync(join(workDir, "test"))
      writeFileSync(join(workDir, "test", "models.dart"), "", "utf8")
      expect(testRunnerForLang("dart", workDir)).toEqual(["dart", ["run", "test/models.dart"]])
      expect(testRunnerForLang("zig", workDir)).toEqual(["zig", ["build", "run"]])
      writeFileSync(join(workDir, "build.zig"), 'b.step("test", "Run the tests")', "utf8")
      expect(testRunnerForLang("zig", workDir)).toEqual(["zig", ["build", "test"]])
      const cppStandalone = [
        "make",
        [
          "-f",
          "leanfran-cpp/leanfran.mk",
          "CPPFLAGS=$(shell pkg-config --cflags leanfran-cpp)",
          "LDLIBS=$(shell pkg-config --libs leanfran-cpp)",
          "leanfran-model-test",
        ],
      ]
      expect(testRunnerForLang("cpp", workDir)).toEqual(cppStandalone)
      writeFileSync(join(workDir, "Makefile"), "all:\n", "utf8")
      expect(testRunnerForLang("cpp", workDir)).toEqual(cppStandalone)
      writeFileSync(join(workDir, "Makefile"), "include leanfran-cpp/leanfran.mk\n", "utf8")
      expect(testRunnerForLang("cpp", workDir)).toEqual(["make", ["leanfran-model-test"]])

      const fake = join(workDir, "leanfran")
      writeFileSync(fake, '#!/usr/bin/env sh\nprintf \'{"lang_args":"%s"}\\n\' "$*"\n', "utf8")
      chmodSync(fake, 0o755)
      process.env["LEANFRAN_CLI"] = fake

      for (const lang of expectedLangs) {
        const res = await callTool("leanfran_status", { lang, dir: workDir })
        expect(res.isError).toBe(false)
        const payload = asRecord(JSON.parse(res.content[0].text))
        expect(payload["ok"]).toBe(true)
        const parsed = asRecord(payload["parsed"])
        expect(String(parsed["lang_args"])).toContain(`--lang ${lang} status`)
      }

      const badRes = await callTool("leanfran_status", { lang: "cobol", dir: workDir })
      expect(badRes.isError).toBe(true)
      const badPayload = asRecord(JSON.parse(badRes.content[0].text))
      expect(badPayload["exitCode"]).toBe(252)
      expect(String(badPayload["stderr"])).toContain("unsupported language: cobol")

      const badCe = await callTool("leanfran_counterexample", { lang: "cobol" })
      expect(badCe.isError).toBe(true)
      expect(badCe.content[0].text).toContain("unsupported lang: cobol")
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("generate and config check pass separate CLI arguments and parse JSON", async () => {
    const dir = mkdtempSync(join(tmpdir(), "leanfran-mcp-"))
    try {
      const fake = join(dir, "leanfran")
      writeFileSync(fake, '#!/bin/sh\necho "[]"\n', { mode: 0o755 })
      process.env["LEANFRAN_CLI"] = fake
      const generate = await callTool("leanfran_generate", { dir, check: true, only: "typescript" })
      expect(generate.isError).toBe(false)
      expect(JSON.parse(generate.content[0].text)).toMatchObject({
        command: [
          fake,
          "generate",
          "--dir",
          dir,
          "--check",
          "--only",
          "typescript",
          "--output",
          "json",
        ],
        parsed: [],
      })
      const config = await callTool("leanfran_config_check", { dir })
      expect(config.isError).toBe(false)
      expect(JSON.parse(config.content[0].text)).toMatchObject({
        command: [fake, "config", "check", "--dir", dir, "--output", "json"],
        parsed: [],
      })
      expect((await callTool("leanfran_generate", { check: "true" })).isError).toBe(true)
      expect((await callTool("leanfran_generate", { only: "" })).isError).toBe(true)
    } finally {
      rmSync(dir, { recursive: true, force: true })
    }
  })

  test("leanfran_status delegates to LEANFRAN_CLI and parses JSON output", async () => {
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-mcp-"))
    try {
      const fake = join(workDir, "leanfran")
      writeFileSync(
        fake,
        '#!/usr/bin/env sh\necho \'{"typescript":{"blocks":[],"obligations":[]}}\'\n',
        "utf8",
      )
      chmodSync(fake, 0o755)
      process.env["LEANFRAN_CLI"] = fake

      const resp = await handleRpcMessage({
        jsonrpc: "2.0",
        id: 3,
        method: "tools/call",
        params: { name: "leanfran_status", arguments: { lang: "typescript", dir: workDir } },
      })
      expect(resp).not.toBeNull()
      const result = asRecord(resp?.result)
      expect(result["isError"]).toBe(false)
      const content = result["content"]
      expect(Array.isArray(content)).toBe(true)
      const first = asRecord(Array.isArray(content) ? content[0] : null)
      const payload = asRecord(JSON.parse(String(first["text"])))
      expect(payload["ok"]).toBe(true)
      const parsed = asRecord(payload["parsed"])
      const ts = asRecord(parsed["typescript"])
      expect(ts["blocks"]).toEqual([])
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("leanfran_counterexample validates runs and seed as bounded integers", async () => {
    for (const invalidRuns of [Number.NaN, Number.POSITIVE_INFINITY, -1, 0, 1.5, 100_001, "200"]) {
      const res = await callTool("leanfran_counterexample", {
        lang: "typescript",
        runs: invalidRuns,
      })
      expect(res.isError).toBe(true)
      expect(res.content[0].text).toContain("runs must be an integer between 1 and 100000")
    }

    for (const invalidSeed of [Number.NaN, Number.NEGATIVE_INFINITY, -1, 2.5, "1"]) {
      const res = await callTool("leanfran_counterexample", {
        lang: "typescript",
        seed: invalidSeed,
      })
      expect(res.isError).toBe(true)
      expect(res.content[0].text).toContain("seed must be a non-negative integer")
    }
  })

  test("enforces spawnSync timeout on hung compiler subprocess", async () => {
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-mcp-timeout-"))
    try {
      const slow = join(workDir, "leanfran")
      writeFileSync(slow, "#!/bin/sh\nexec sleep 5\n", "utf8")
      chmodSync(slow, 0o755)
      process.env["LEANFRAN_CLI"] = slow
      process.env["LEANFRAN_MCP_TIMEOUT_MS"] = "50"

      const res = await callTool("leanfran_status", { lang: "rust", dir: workDir })
      expect(res.isError).toBe(true)
      const payload = asRecord(JSON.parse(res.content[0].text))
      expect(payload["ok"]).toBe(false)
      expect(String(payload["stderr"])).toMatch(/ETIMEDOUT/u)
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("separates JSON-RPC -32700 Parse error from -32600 Invalid Request", async () => {
    const parseErr = await processRpcLine("{malformed json")
    expect(parseErr).toEqual({
      jsonrpc: "2.0",
      id: null,
      error: { code: -32700, message: "Parse error" },
    })

    for (const invalidLine of [
      "42",
      '"hello"',
      "[]",
      "{}",
      '{"jsonrpc":"1.0","id":1,"method":"ping"}',
      '{"id":1,"method":"ping"}',
      '{"jsonrpc":"2.0","id":5,"method":123}',
      '{"jsonrpc":"2.0","id":6,"method":""}',
      '{"jsonrpc":"2.0","id":{"bad":true},"method":"ping"}',
      '{"jsonrpc":"2.0","id":8,"method":"tools/call","params":"not-an-object"}',
    ]) {
      const resp = await processRpcLine(invalidLine)
      expect(resp).not.toBeNull()
      expect(resp?.error?.code).toBe(-32600)
      expect(resp?.error?.message).toBe("Invalid Request")
    }

    const withId = await processRpcLine('{"jsonrpc":"2.0","id":5,"method":123}')
    expect(withId?.id).toBe(5)

    // Valid notification (no id) produces null response.
    const notif = await processRpcLine('{"jsonrpc":"2.0","method":"notifications/initialized"}')
    expect(notif).toBeNull()
  })

  test("extractCounterexamples captures shrunk mismatch blocks", () => {
    const sample = [
      "running tests...",
      "src/pricing.ts:fastTotal [refines]: mismatch (seed 1, run 4)",
      '  input: { items: [{ sku: "a", qty: 1, unitPrice: 1 }], discount: { ctor: "percent", p: 1n } }',
      "  expected: 1n, got: 0n",
      "FAIL",
    ].join("\n")
    const found = extractCounterexamples(sample)
    expect(found).toHaveLength(1)
    expect(found[0]).toContain("src/pricing.ts:fastTotal [refines]: mismatch (seed 1, run 4)")
    expect(found[0]).toContain("expected: 1n, got: 0n")
  })
})
