import { chmodSync, mkdtempSync, rmSync, writeFileSync } from "node:fs"
import { tmpdir } from "node:os"
import { join } from "node:path"
import { afterEach, describe, expect, test } from "vite-plus/test"
import { extractCounterexamples, handleRpcMessage } from "../src/mcp.ts"

const savedCli = process.env["LEANFRAN_CLI"]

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
      "leanfran_counterexample",
    ])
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
