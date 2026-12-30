import { spawnSync } from "node:child_process"
import { existsSync, readdirSync } from "node:fs"
import { basename, delimiter, join, resolve } from "node:path"
import { resolveCompiler } from "./bootstrap.ts"

/** Generated offset and length, Lean offset and length, name kind and language features. */
export type Span = [number, number, number, number, 0 | 2, number]

export interface Diagnostic {
  start: number
  length: number
  code: number
  messageText: string
}

/** A position of Lean: a line from 1 and a column in code points from 0. */
interface LeanPosition {
  line: number
  column: number
}

export interface LeanMessage {
  severity: string
  text: string
  start: LeanPosition
  end: LeanPosition | undefined
}

export function record(value: unknown): Record<string, unknown> {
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

function leanPosition(value: unknown): LeanPosition {
  const { line, column } = record(value)
  return {
    line: typeof line === "number" ? line : 1,
    column: typeof column === "number" ? column : 0,
  }
}

/** The messages that `lean --json` prints, one JSON object on each line. */
export function parseLeanMessages(stdout: string): LeanMessage[] {
  const messages: LeanMessage[] = []
  for (const line of stdout.split("\n")) {
    let message: unknown
    try {
      message = JSON.parse(line)
    } catch {
      continue
    }
    const { severity, pos, endPos, data } = record(message)
    if (typeof severity !== "string") continue
    messages.push({
      severity,
      text: typeof data === "string" ? data : `Lean ${severity}`,
      start: leanPosition(pos),
      end: endPos ? leanPosition(endPos) : undefined,
    })
  }
  return messages
}

export function parseLeanDiagnostics(stdout: string, content: string): Diagnostic[] {
  const offset = ({ line, column }: LeanPosition) => lineColToUtf16(content, line, column)
  // TS 7.1 treats every mapper diagnostic as an error, even with category 0.
  return parseLeanMessages(stdout)
    .filter(({ severity }) => severity === "error")
    .map(({ text, start, end }) => ({
      start: offset(start),
      length: end ? Math.max(0, offset(end) - offset(start)) : 0,
      code: 101,
      messageText: text,
    }))
}

// Preserve UTF-16 offsets, including both halves of any surrogate pair in a comment.
export function maskComments(source: string): string {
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

export function lakePaths(root: string): string[] {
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

const libdirs = new Map<string, string>()
function leanLib(lean: string, cwd: string): string {
  if (process.env.LEAN_LIB) return process.env.LEAN_LIB
  // elan selects the toolchain of the working directory.
  const key = `${lean}\0${cwd}`
  const known = libdirs.get(key)
  if (known) return known
  const result = spawnSync(lean, ["--print-libdir"], { cwd, encoding: "utf8" })
  if (result.status !== 0 || !result.stdout.trim()) {
    throw new Error(
      `Cannot find Lean's library. Set LEAN_BIN or LEAN_LIB. ${result.error?.message ?? result.stderr}`,
    )
  }
  const libdir = result.stdout.trim()
  libdirs.set(key, libdir)
  return libdir
}

/** The environment in which Lean and the compiler find the modules of `search`. */
export function leanEnv(
  lean: string,
  search: readonly string[],
  cwd: string = process.cwd(),
): NodeJS.ProcessEnv {
  const paths = [...search, leanLib(lean, cwd), process.env.LEAN_PATH]
  return { ...process.env, LEAN_PATH: paths.filter(Boolean).join(delimiter) }
}

/** The module name of a file outside a Lake target. */
export function moduleNameOf(fileName: string): string {
  return (
    basename(fileName, ".lean")
      .replace(/[^\p{L}\p{N}_]/gu, "_")
      .replace(/^(?=\d)/, "_") || "Main"
  )
}

export async function compilerCommand(options: {
  allowDownload: boolean
  selfArgv1?: string | undefined
}): Promise<[string, ...string[]]> {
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
  return [resolve(await resolveCompiler(options))]
}

export function formatToolchainMismatch(
  leanVersionOutput: string,
  compilerVersionOutput: string,
  leanBin: string,
): string | null {
  const actual = /Lean \(version ([^,)\s]+)/.exec(leanVersionOutput)?.[1]
  const expected = /\(Lean ([^)\s]+)\)/.exec(compilerVersionOutput)?.[1]
  if (actual && expected && actual !== expected)
    return `Lean toolchain mismatch: '${leanBin}' resolved to Lean ${actual}, while leanfran requires Lean ${expected}. Put leanprover/lean4:v${expected} in lean-toolchain.`
  return null
}

export function generateArgs(module: string, search: readonly string[], output: string): string[] {
  return [
    "--lang",
    "typescript",
    "module",
    "generate",
    "--module-name",
    module,
    ...(search.length ? ["--search-path", ...search] : []),
    "--output-file",
    output,
    "--output",
    "json",
  ]
}
