import { spawnSync } from "node:child_process"
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs"
import { tmpdir } from "node:os"
import { join } from "node:path"
import { afterEach, expect, test, vi } from "vite-plus/test"
import { EXIT_OK, EXIT_USAGE, runBin } from "../src/bootstrap.ts"
import { computeMappings, lineColToUtf16, parseLeanDiagnostics } from "../src/lean-source.ts"

afterEach(() => {
  vi.unstubAllEnvs()
})

test("Lean columns count code points, offsets count UTF-16 units", () => {
  const text = "abc\r\n≤😀→x\ny"
  expect(lineColToUtf16(text, 1, 2)).toBe(2)
  expect(lineColToUtf16(text, 1, 99)).toBe(3)
  expect(lineColToUtf16(text, 2, 0)).toBe(5)
  expect(lineColToUtf16(text, 2, 3)).toBe(9)
  expect(lineColToUtf16(text, 2, 99)).toBe(10)
  expect(lineColToUtf16(text, 3, -1)).toBe(11)
  expect(lineColToUtf16(text, 5, 0)).toBe(text.length)
  expect(lineColToUtf16(text, 0, 0)).toBe(0)
})

test("Lean errors use original ranges and sorry warnings are not promoted to errors", () => {
  const stdout = [
    "noise",
    "{invalid",
    "null",
    JSON.stringify({ severity: "warning", data: "declaration uses `sorry`" }),
    JSON.stringify({
      severity: "error",
      data: "bad proof",
      pos: { line: 2, column: 1 },
      endPos: { line: 2, column: 3 },
    }),
  ].join("\n")
  expect(parseLeanDiagnostics(stdout, "x\n≤😀→")).toEqual([
    { start: 3, length: 3, code: 101, messageText: "bad proof" },
  ])
})

test("maps the qualified declaration from the compiler summary, skipping comments and private defs", () => {
  const lean = [
    "namespace A",
    "def f := 1",
    "end A",
    "namespace B",
    "-- /-",
    "/- 😀",
    "/- nested -/",
    "def f := 2",
    "-/",
    "private def f := 3",
    "def f := 4",
    "end B",
  ].join("\n")
  const ts = "export function f() {}"
  const summary = [{ data: { public: [{ lean: "B.f", name: "f" }] } }]
  expect(computeMappings(ts, lean)).toEqual([])
  for (const prefix of ["", "-- 😀\n"]) {
    const src = prefix + lean
    expect(computeMappings(ts, src, summary)).toEqual([[16, 1, src.indexOf("f := 4"), 1, 0, 9]])
  }
})

test("maps generated types and aliases, with fallback for missing metadata", () => {
  const lean =
    "structure Item\ninductive Color\nabbrev Count := Nat\nopaque value : Nat\nprivate def secret := 0"
  const ts =
    "export type Entry = {}\nexport interface Color {}\nexport type Count = bigint\nexport const value = 1\nexport function secret() {}"
  const mappings = computeMappings(ts, lean, { data: { types: [{ lean: "Item", name: "Entry" }] } })
  expect(mappings).toEqual(
    ["Entry", "Color", "Count", "value"].map((name) => {
      const original = name === "Entry" ? "Item" : name
      return [
        ts.indexOf(name),
        name.length,
        lean.indexOf(original),
        original.length,
        original === name ? 0 : 2,
        9,
      ]
    }),
  )
})

test.each([0, 1, 8, 9])("uses feature mask %i", (mask) => {
  vi.stubEnv("LEANFRAN_CONTENT_MAPPER_FEATURES", String(mask))
  expect(computeMappings("export function f() {}", "def f := 0")).toEqual([[16, 1, 4, 1, 0, mask]])
})

test("dispatches content-mapper flags before resolving a compiler", async () => {
  expect(await runBin(["content-mapper", "--help"])).toBe(EXIT_OK)
  expect(await runBin(["content-mapper", "-h"])).toBe(EXIT_OK)
  expect(await runBin(["content-mapper", "--unknown"])).toBe(EXIT_USAGE)
})

function frame(body: string): string {
  return `Content-Length: ${Buffer.byteLength(body)}\r\n\r\n${body}`
}

function rpc(input: string, env: NodeJS.ProcessEnv): unknown[] {
  const child = spawnSync(
    process.execPath,
    [
      "--input-type=module",
      "-e",
      'import { runBin } from "./src/bootstrap.ts"; process.exitCode = await runBin(["content-mapper"])',
    ],
    { input, env: { ...process.env, ...env }, timeout: 15000 },
  )
  expect(child.status, child.stderr.toString()).toBe(0)
  const messages: unknown[] = []
  let buf = child.stdout
  while (buf.length) {
    const end = buf.indexOf("\r\n\r\n")
    expect(end).toBeGreaterThan(0)
    const size = Number(/^Content-Length: (\d+)$/.exec(buf.toString("ascii", 0, end))?.[1])
    expect(size).toBeGreaterThan(0)
    messages.push(JSON.parse(buf.toString("utf8", end + 4, end + 4 + size)))
    buf = buf.subarray(end + 4 + size)
  }
  return messages
}

function request(id: number, method: string, params: object = {}): string {
  return frame(
    JSON.stringify({ jsonrpc: "2.0", id, method, params: { projectHandle: "p", ...params } }),
  )
}

test("stdio lifecycle, Lake paths, cache reuse, failed edits and recovery", () => {
  const root = mkdtempSync(join(tmpdir(), "mapper-test-"))
  try {
    const lake = join(root, ".lake/build/lib/lean")
    const dep = join(root, ".lake/packages/foo/.lake/build/lib/lean")
    for (const dir of [lake, dep]) mkdirSync(dir, { recursive: true })
    const lean = join(root, "lean")
    const log = join(root, "log")
    writeFileSync(
      lean,
      `#!/bin/sh
if [ "$1" = "--version" ]; then echo "Lean (version 4.37.1, commit abc, Release)"; exit 0; fi
if [ "$1" = "--print-libdir" ]; then echo lib >> "$LOG"; echo /lib; exit 0; fi
echo "$LEAN_PATH" >> "$LOG"
if grep -q broken "$4"; then echo '{"severity":"error","data":"bad → proof"}'; exit 1; fi
cp "$4" "$3"
`,
      { mode: 0o755 },
    )
    const gen = join(root, "gen.mjs")
    writeFileSync(
      gen,
      `import fs from "node:fs"
import path from "node:path"
const args=process.argv
if (!args.includes(process.env.DEP) || !args.includes("json")) process.exit(2)
if (args.filter((arg) => arg === "--search-path").length !== 1) process.exit(2)
const search = args[args.indexOf("--search-path")+1]
if (fs.readFileSync(path.join(search,"Domain.olean"),"utf8").includes("fail")) {console.log(JSON.stringify({error:{message:"cannot generate"}}));process.exit(1)}
fs.writeFileSync(args[args.indexOf("--output-file")+1],"export function f() {}")
console.log(JSON.stringify([{data:{public:[{lean:"f",name:"f"}]}}]))
`,
    )
    const transform = (id: number, content: unknown) =>
      request(id, "transform", { fileName: "Domain.lean", content })
    const good = "def f := 1 -- 😀"
    const input = [
      frame("{"),
      request(1, "initialize"),
      request(2, "openProject", { configFileName: join(root, "tsconfig.json") }),
      transform(3, good),
      transform(4, good),
      transform(5, "broken"),
      transform(6, "fail"),
      transform(7, null),
      transform(8, good),
      request(9, "closeProject"),
      request(10, "shutdown"),
      frame(JSON.stringify({ jsonrpc: "2.0", method: "exit" })),
    ].join("")
    const responses = rpc(input, {
      LEAN_BIN: lean,
      LEAN_LIB: "",
      LEANFRAN_CMD: JSON.stringify([process.execPath, gen]),
      LOG: log,
      DEP: dep,
    })
    expect(responses).toHaveLength(11)
    expect(responses[0]).toMatchObject({ id: null, error: { code: -32700 } })
    expect(responses[1]).toMatchObject({
      id: 1,
      result: { positionEncoding: "utf-16", diagnosticSource: "Lean" },
    })
    expect(responses[2]).toMatchObject({ result: { configIdentity: "" } })
    for (const id of [3, 4, 8])
      expect(responses[id]).toMatchObject({
        id,
        result: {
          text: "export function f() {}",
          mappings: [[16, 1, 4, 1, 0, 9]],
          diagnostics: [],
        },
      })
    for (const id of [5, 6])
      expect(responses[id]).toMatchObject({
        id,
        result: {
          text: "export {};\n",
          extension: ".ts",
          mappings: [],
          diagnostics: [
            {
              code: id === 5 ? 101 : 102,
              messageText: expect.stringContaining(id === 5 ? "bad → proof" : "cannot generate"),
            },
          ],
        },
      })
    expect(responses[6]).toMatchObject({
      result: { diagnostics: [{ messageText: "leanfran generation failed: cannot generate" }] },
    })
    expect(responses[7]).toMatchObject({ error: { code: -32602 } })
    for (const id of [9, 10]) expect(responses[id]).toEqual({ jsonrpc: "2.0", id, result: null })
    const lines = readFileSync(log, "utf8").trim().split("\n")
    expect(lines).toHaveLength(4)
    expect(lines[0]).toBe("lib")
    expect(lines[1]).toContain(`${lake}:${dep}:/lib`)
  } finally {
    rmSync(root, { recursive: true, force: true })
  }
})

test("missing lean returns a diagnostic and keeps serving", () => {
  const input =
    request(1, "transform", { fileName: "X.lean", content: "" }) + request(2, "shutdown")
  expect(rpc(input, { LEAN_BIN: "/missing/lean", LEAN_LIB: "" })).toMatchObject([
    {
      result: {
        text: "export {};\n",
        diagnostics: [{ code: 102, messageText: expect.stringContaining("LEAN_BIN") }],
      },
    },
    { id: 2, result: null },
  ])
})

test("runs Lean in the directory of the .lean file so elan finds lean-toolchain", () => {
  const root = mkdtempSync(join(tmpdir(), "mapper-cwd-test-"))
  try {
    const src = join(root, "src")
    mkdirSync(src, { recursive: true })
    writeFileSync(join(root, "lean-toolchain"), "leanprover/lean4:v4.37.1\n")
    const lean = join(root, "lean")
    const log = join(root, "log")
    writeFileSync(
      lean,
      `#!/bin/sh
if [ "$1" = "--print-libdir" ]; then echo /lib; exit 0; fi
cat ./lean-toolchain >> "$LOG" 2>/dev/null || exit 3
cp "$4" "$3"
`,
      { mode: 0o755 },
    )
    const gen = join(root, "gen.mjs")
    writeFileSync(
      gen,
      `import fs from "node:fs"
const args = process.argv
fs.writeFileSync(args[args.indexOf("--output-file") + 1], "export function f() {}")
console.log(JSON.stringify([{ data: { public: [{ lean: "f", name: "f" }] } }]))
`,
    )
    const input =
      request(1, "openProject", { configFileName: join(root, "tsconfig.json") }) +
      request(2, "transform", { fileName: "src/Domain.lean", content: "def f := 1" }) +
      request(3, "shutdown")
    const responses = rpc(input, {
      LEAN_BIN: lean,
      LEAN_LIB: "",
      LEANFRAN_CMD: JSON.stringify([process.execPath, gen]),
      LOG: log,
    })
    expect(responses[1]).toMatchObject({
      id: 2,
      result: { text: "export function f() {}", diagnostics: [] },
    })
    expect(readFileSync(log, "utf8")).toBe("leanprover/lean4:v4.37.1\n")
  } finally {
    rmSync(root, { recursive: true, force: true })
  }
})

test("reports a Lean toolchain mismatch instead of incompatible header", () => {
  const root = mkdtempSync(join(tmpdir(), "mapper-mismatch-test-"))
  try {
    const lean = join(root, "lean")
    writeFileSync(
      lean,
      `#!/bin/sh
if [ "$1" = "--version" ]; then echo "Lean (version 4.36.0, commit abc, Release)"; exit 0; fi
if [ "$1" = "--print-libdir" ]; then echo /lib; exit 0; fi
cp "$4" "$3"
`,
      { mode: 0o755 },
    )
    const gen = join(root, "gen.mjs")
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
    const input =
      request(1, "transform", { fileName: "Domain.lean", content: "def f := 1" }) +
      request(2, "shutdown")
    const responses = rpc(input, {
      LEAN_BIN: lean,
      LEAN_LIB: "",
      LEANFRAN_CMD: JSON.stringify([process.execPath, gen]),
    })
    expect(responses[0]).toMatchObject({
      id: 1,
      result: {
        text: "export {};\n",
        diagnostics: [
          {
            code: 102,
            messageText: expect.stringMatching(
              /Lean toolchain mismatch.*leanprover\/lean4:v4\.37\.1/,
            ),
          },
        ],
      },
    })
  } finally {
    rmSync(root, { recursive: true, force: true })
  }
})

test("distinguishes same-named functions exported through namespace objects", () => {
  const lean = "namespace Domain\ndef A.f := 1\ndef B.f := 2\nend Domain"
  const ts = "export const B: {\n  readonly f: typeof B$f\n}"
  const summary = [{ data: { public: [{ lean: "Domain.B.f", name: "B.f" }] } }]
  expect(computeMappings(ts, lean, summary)).toEqual([
    [ts.indexOf("f:"), 1, lean.indexOf("f := 2"), 1, 0, 9],
  ])
})

test("keeps enclosing namespace scope across mutual ... end blocks", () => {
  const lean = [
    "namespace Domain",
    "mutual",
    "def even : Nat -> Bool",
    "  | 0 => true",
    "  | n + 1 => odd n",
    "def odd : Nat -> Bool",
    "  | 0 => false",
    "  | n + 1 => even n",
    "end",
    "def afterMutual := 3",
    "end Domain",
  ].join("\n")
  const ts = "export function even() {}\nexport function afterMutual() {}"
  const summary = [
    {
      data: {
        public: [
          { lean: "Domain.even", name: "even" },
          { lean: "Domain.afterMutual", name: "afterMutual" },
        ],
      },
    },
  ]
  expect(computeMappings(ts, lean, summary)).toEqual([
    [ts.indexOf("even"), 4, lean.indexOf("even :"), 4, 0, 9],
    [ts.indexOf("afterMutual"), 11, lean.indexOf("afterMutual :="), 11, 0, 9],
  ])
})
