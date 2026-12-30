import { spawn } from "node:child_process"
import { createHash, randomUUID } from "node:crypto"
import {
  existsSync,
  mkdirSync,
  readFileSync,
  renameSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs"
import { mkdtemp, rm } from "node:fs/promises"
import { tmpdir } from "node:os"
import { basename, delimiter, dirname, join, resolve, sep } from "node:path"
import { packageVersion } from "../bootstrap.ts"
import {
  compilerCommand,
  computeMappings,
  formatToolchainMismatch,
  generateArgs,
  lakePaths,
  leanEnv,
  lineColToUtf16,
  maskComments,
  moduleNameOf,
  parseLeanMessages,
  record,
} from "../lean-source.ts"
import { declarationFile } from "./dts.ts"
import { eraseTypes } from "./erase.ts"
import { type SourceMap, sourceMap } from "./source-map.ts"
import type { LeanfranPluginOptions } from "./types.ts"

/** A message at a line from 1 and a UTF-16 column from 0. */
export interface Located {
  message: string
  file: string
  line: number
  column: number
}

export interface Compiled {
  code: string
  map: SourceMap
  declarations: string | null
  warnings: Located[]
}

/** Messages of Lean or of the compiler that stop a build. */
export class CompileError extends Error {
  readonly errors: readonly Located[]
  readonly warnings: readonly Located[]
  constructor(errors: readonly Located[], warnings: readonly Located[] = []) {
    super(errors.map(({ message }) => message).join("\n"))
    this.name = "CompileError"
    this.errors = errors
    this.warnings = warnings
  }
}

interface Output {
  status: number | null
  stdout: string
  stderr: string
}

function run(command: readonly string[], cwd: string, env = process.env): Promise<Output> {
  const [program = "", ...args] = command
  return new Promise((done, reject) => {
    const child = spawn(program, args, { cwd, env, stdio: ["ignore", "pipe", "pipe"] })
    let stdout = ""
    let stderr = ""
    child.stdout.setEncoding("utf8").on("data", (chunk: string) => (stdout += chunk))
    child.stderr.setEncoding("utf8").on("data", (chunk: string) => (stderr += chunk))
    child.on("error", (error) => reject(new Error(`Cannot run ${program}: ${error.message}`)))
    child.on("close", (status) => done({ status, stdout, stderr }))
  })
}

function sha256(text: string | Buffer): string {
  return createHash("sha256").update(text).digest("hex")
}

/** Writes a file in one step, and only when its content differs. */
export function writeAtomic(path: string, content: string): void {
  if (existsSync(path) && readFileSync(path).equals(Buffer.from(content))) return
  const temporary = join(dirname(path), `.${basename(path)}.${randomUUID()}.tmp`)
  try {
    writeFileSync(temporary, content)
    renameSync(temporary, path)
  } finally {
    rmSync(temporary, { force: true })
  }
}

function located(file: string, content: string, line: number, column: number, message: string) {
  const start = lineColToUtf16(content, line, 0)
  return { message, file, line, column: lineColToUtf16(content, line, column) - start }
}

function findLakeRoot(file: string): string | null {
  for (let dir = dirname(file); ; dir = dirname(dir)) {
    if (existsSync(join(dir, "lakefile.toml")) || existsSync(join(dir, "lakefile.lean"))) return dir
    if (dir === dirname(dir)) return null
  }
}

function configFilesOf(file: string, root: string | null): string[] {
  const files = new Set<string>()
  if (root) {
    for (const name of ["lakefile.toml", "lakefile.lean", "lean-toolchain", "lake-manifest.json"]) {
      const candidate = join(root, name)
      if (existsSync(candidate)) files.add(candidate)
    }
  }
  for (let dir = dirname(file); ; dir = dirname(dir)) {
    const toolchain = join(dir, "lean-toolchain")
    if (existsSync(toolchain)) {
      files.add(toolchain)
      break
    }
    if (dir === root || dir === dirname(dir)) break
  }
  return [...files]
}

const lakeQueues = new Map<string, Promise<unknown>>()

/** Runs one Lake process at a time in each workspace, because Lake writes to `.lake/build`. */
function runLake(root: string, args: readonly string[]): Promise<Output> {
  const start = () => run([process.env["LAKE"] || "lake", ...args], root)
  const result = (lakeQueues.get(root) ?? Promise.resolve()).then(start, start)
  lakeQueues.set(root, result)
  return result
}

/** An imported module: the files that Lake built for it and its source in the workspace. */
interface Import {
  name: string
  files: string[]
  source: string | null
}

interface Target {
  module: string
  cwd: string
  root: string | null
  /** The setup of Lake, for a module of one of its targets. */
  setup: string | null
  imports: Import[]
  configs: string[]
}

/** `App.«a.b».C` has the components `App`, `a.b` and `C`. */
function components(module: string): string[] {
  return Array.from(module.matchAll(/«([^»]*)»|[^.«»]+/gu), ([text, quoted]) => quoted ?? text)
}

/** The trace of Lake names the source of a module, which depends on the `srcDir` of its library. */
function sourceOf(olean: string, module: string): string | null {
  if (olean.includes(`${sep}.lake${sep}packages${sep}`)) return null
  const suffix = sep + join(...components(module)) + ".lean"
  let trace: unknown
  try {
    trace = JSON.parse(readFileSync(olean.replace(/\.olean$/, ".trace"), "utf8"))
  } catch {
    return null
  }
  const { inputs } = record(trace)
  for (const input of Array.isArray(inputs) ? inputs : []) {
    const path: unknown = Array.isArray(input) ? input[0] : undefined
    if (typeof path === "string" && path.endsWith(suffix) && existsSync(path)) return path
  }
  return null
}

function importOf(name: string, artifacts: unknown): Import {
  const listed = [artifacts].flat(2).filter((path) => typeof path === "string")
  const olean = listed.find((path) => path.endsWith(".olean"))
  if (!olean) return { name, files: listed, source: null }
  const base = olean.slice(0, -".olean".length)
  const siblings = [".olean.server", ".olean.private", ".ir", ".ir.sig"].map((ext) => base + ext)
  const files = [...new Set([...listed, ...siblings.filter((path) => existsSync(path))])]
  return { name, files, source: sourceOf(olean, name) }
}

function lakeErrors(output: string, root: string, file: string): Located[] {
  const pattern =
    /^error: (.+?\.lean):(\d+):(\d+): ([\s\S]*?)(?=\n(?:error|warning|info|trace): |\n[✖✔⚠ℹ] |\nSome required |$(?![\s\S]))/gmu
  const errors = Array.from(output.matchAll(pattern), ([, path = "", line, column, text = ""]) => {
    const source = resolve(root, path)
    const content = existsSync(source) ? readFileSync(source, "utf8") : ""
    return located(source, content, Number(line), Number(column), text.trim())
  })
  if (errors.length) return errors
  return [{ message: `lake setup-file failed:\n${output.trim()}`, file, line: 1, column: 0 }]
}

function standaloneImports(content: string, root: string | null): Import[] {
  const search = [
    ...(root ? lakePaths(root) : []),
    ...(process.env["LEAN_PATH"]?.split(delimiter).filter(Boolean) ?? []),
  ]
  if (!search.length) return []
  const names = new Set<string>()
  const header =
    /^[ \t]*(?:public[ \t]+)?(?:meta[ \t]+)?import(?:[ \t]+all)?((?:[ \t]+(?:«[^»]+»|[\p{L}\p{N}_'.!?]+))+)/gmu
  for (const match of maskComments(content).matchAll(header)) {
    for (const token of (match[1] ?? "").matchAll(/«[^»]+»|[\p{L}\p{N}_'.!?]+/gu))
      names.add(token[0])
  }
  const imports: Import[] = []
  for (const name of names) {
    const rel = join(...components(name)) + ".olean"
    for (const dir of search) {
      const olean = join(dir, rel)
      if (existsSync(olean)) {
        imports.push(importOf(name, [olean]))
        break
      }
    }
  }
  return imports
}

async function resolveTarget(
  file: string,
  content: string,
  watch: (path: string) => void,
): Promise<Target> {
  const root = findLakeRoot(file)
  for (const config of configFilesOf(file, root)) watch(config)
  const module = moduleNameOf(file)
  if (!root)
    return {
      module,
      cwd: dirname(file),
      root,
      setup: null,
      imports: standaloneImports(content, null),
      configs: configFilesOf(file, null),
    }
  const output = await runLake(root, ["setup-file", file])
  const configs = configFilesOf(file, root)
  for (const config of configs) watch(config)
  const setup = output.stdout.split("\n").findLast((line) => line.startsWith("{"))
  if (output.status !== 0 || !setup)
    throw new CompileError(lakeErrors(`${output.stdout}\n${output.stderr}`, root, file))
  const { name, importArts } = record(JSON.parse(setup))
  const lakeImports = Object.entries(record(importArts)).map(([key, value]) => importOf(key, value))
  const imports = lakeImports.length ? lakeImports : standaloneImports(content, root)
  // Lake gives this name to a file outside its targets.
  return typeof name === "string" && name !== "_unknown"
    ? { module: name, cwd: root, root, setup, imports, configs }
    : { module, cwd: root, root, setup: null, imports, configs }
}

/** Lake writes the hash of an artifact next to it. */
function fingerprint(imports: readonly Import[], configs: readonly string[]): string {
  const hash = createHash("sha256")
  for (const path of configs) {
    if (existsSync(path)) hash.update(`cfg:${path}\0${sha256(readFileSync(path))}\0`)
  }
  for (const path of imports.flatMap(({ files }) => files)) {
    const sidecar = `${path}.hash`
    const value = existsSync(sidecar) ? readFileSync(sidecar, "utf8") : sha256(readFileSync(path))
    hash.update(`${path}\0${value}\0`)
  }
  return hash.digest("hex")
}

/**
 * Lean looks for a module only in the first directory with the root of its name, so the directory of the compiled
 * module also needs the imported modules with that root.
 */
function linkImports(directory: string, module: string, imports: readonly Import[]): void {
  const [root] = components(module)
  for (const { name, files } of imports) {
    const path = components(name)
    if (path[0] !== root) continue
    const target = join(directory, ...path)
    mkdirSync(dirname(target), { recursive: true })
    for (const file of files) {
      const extension = /\.(?:olean(?:\.server|\.private)?|ir(?:\.sig)?)$/.exec(file)?.[0]
      if (extension) symlinkSync(file, target + extension)
    }
  }
}

function searchDirectories({ root, imports }: Target): string[] {
  const directories = new Set(root ? lakePaths(root) : [])
  for (const { name, files } of imports) {
    const suffix = sep + join(...components(name)) + ".olean"
    for (const file of files)
      if (file.endsWith(suffix)) directories.add(file.slice(0, -suffix.length))
  }
  return [...directories]
}

function isCompiled(value: unknown): value is Compiled {
  const { code, map, declarations, warnings } = record(value)
  return (
    typeof code === "string" &&
    typeof record(map)["mappings"] === "string" &&
    (declarations === null || typeof declarations === "string") &&
    Array.isArray(warnings)
  )
}

export class LeanCompiler {
  private readonly options: LeanfranPluginOptions
  private readonly results = new Map<string, { key: string; result: Promise<Compiled> }>()
  private readonly sources = new Map<string, readonly string[]>()
  private readonly versions = new Map<string, Promise<string>>()
  private command: Promise<[string, ...string[]]> | undefined

  constructor(options: LeanfranPluginOptions) {
    this.options = options
  }

  /** Forgets the results of a changed file and of the modules that import it. */
  evict(file: string): void {
    if (basename(file) === "lean-toolchain") this.versions.clear()
    for (const id of this.results.keys())
      if (id === file || this.sources.get(id)?.includes(file)) this.results.delete(id)
  }

  /** Compiles a file and passes each file that the result depends on to `watch`. */
  async compile(file: string, watch: (path: string) => void): Promise<Compiled> {
    // The sources of the last build bring a failed import back into the watched files.
    for (const source of this.sources.get(file) ?? []) watch(source)
    const content = readFileSync(file, "utf8")
    let target: Target
    try {
      target = await resolveTarget(file, content, watch)
    } catch (error) {
      if (error instanceof CompileError) {
        const errSources = error.errors.map(({ file: source }) => source)
        for (const source of errSources) watch(source)
        const root = findLakeRoot(file)
        this.sources.set(file, [
          ...new Set([
            ...(this.sources.get(file) ?? []),
            ...configFilesOf(file, root),
            ...errSources,
          ]),
        ])
      }
      throw error
    }
    const sources = [...target.configs, ...target.imports.flatMap(({ source }) => source ?? [])]
    for (const source of sources) watch(source)
    this.sources.set(file, sources)
    if (this.options.cache === false) return this.generate(file, content, target)

    const key = await this.key(file, content, target)
    const known = this.results.get(file)
    if (known?.key === key) return known.result
    const result = this.restore(key) ?? this.generate(file, content, target)
    this.results.set(file, { key, result })
    try {
      const compiled = await result
      // A file that changed during the build does not belong to the key.
      if ((await this.key(file, readFileSync(file, "utf8"), target)) === key)
        this.store(key, compiled)
      else this.forget(file, result)
      return compiled
    } catch (error) {
      this.forget(file, result)
      throw error
    }
  }

  private forget(file: string, result: Promise<Compiled>): void {
    if (this.results.get(file)?.result === result) this.results.delete(file)
  }

  private compiler(): Promise<[string, ...string[]]> {
    this.command ??= compilerCommand({ allowDownload: this.options.allowDownload ?? false }).catch(
      (error: unknown) => {
        this.command = undefined
        const message = error instanceof Error ? error.message : String(error)
        throw new Error(
          `${message}. Run leanfran setup, set LEANFRAN_CLI or use the option allowDownload.`,
        )
      },
    )
    return this.command
  }

  private version(command: readonly string[], cwd: string): Promise<string> {
    const id = [cwd, ...command].join("\0")
    const known = this.versions.get(id)
    if (known) return known
    const version = run([...command, "--version"], cwd).then(({ status, stdout }) =>
      status === 0 ? stdout.trim() : command.join(" "),
    )
    this.versions.set(id, version)
    version.catch(() => this.versions.delete(id))
    return version
  }

  private async key(file: string, content: string, target: Target): Promise<string> {
    const { roots, namespace, runtimePath, tagKey, option, dts } = this.options
    const command = await this.compiler()
    const versions = await Promise.all([
      this.version([process.env["LEAN_BIN"] || "lean"], target.cwd),
      this.version(command, target.cwd),
      this.version([...command, "--lang", "typescript", "--generator-version"], target.cwd),
    ])
    const options = { roots, namespace, runtimePath, tagKey, option, dts }
    const { module, setup, imports, configs } = target
    const environment = [packageVersion(), ...versions, process.env["LEAN_PATH"]]
    return sha256(
      JSON.stringify([
        file,
        content,
        module,
        setup,
        fingerprint(imports, configs),
        options,
        environment,
      ]),
    )
  }

  private cacheFile(key: string): string | null {
    const { cache } = this.options
    return typeof cache === "string" ? join(resolve(cache), `${key}.json`) : null
  }

  private restore(key: string): Promise<Compiled> | null {
    const path = this.cacheFile(key)
    if (!path || !existsSync(path)) return null
    try {
      const value: unknown = JSON.parse(readFileSync(path, "utf8"))
      return isCompiled(value) ? Promise.resolve(value) : null
    } catch {
      return null
    }
  }

  private store(key: string, compiled: Compiled): void {
    const path = this.cacheFile(key)
    if (!path) return
    mkdirSync(dirname(path), { recursive: true })
    writeAtomic(path, JSON.stringify(compiled))
  }

  private generateOptions(): string[] {
    const { roots, namespace, runtimePath, tagKey, option } = this.options
    return [
      ...(roots?.length ? ["--roots", ...roots] : []),
      ...(namespace === undefined ? [] : ["--namespace", namespace]),
      "--runtime-path",
      runtimePath ?? "leanfran/runtime",
      "--tag-key",
      tagKey ?? "ctor",
      "--option",
      option ?? "null",
    ]
  }

  private async generate(file: string, content: string, target: Target): Promise<Compiled> {
    const failure = (message: string, warnings: readonly Located[] = []) =>
      new CompileError([{ message, file, line: 1, column: 0 }], warnings)
    const { module, cwd, setup, imports } = target
    if (imports.some((imp) => imp.name === module))
      throw failure(
        `Module '${module}' (${basename(file)}) collides with an imported module of the same name; rename the file or add it to a Lake library`,
      )
    const lean = process.env["LEAN_BIN"] || "lean"
    const directory = await mkdtemp(join(tmpdir(), "leanfran-unplugin-"))
    try {
      const modules = join(directory, "modules")
      const olean = join(modules, ...components(module)) + ".olean"
      mkdirSync(dirname(olean), { recursive: true })
      linkImports(modules, module, imports)
      const search = [modules, ...searchDirectories(target)]
      const env = leanEnv(lean, search, cwd)
      const setupFile = join(directory, "setup.json")
      if (setup) writeFileSync(setupFile, setup)
      const checked = await run(
        [lean, "--json", ...(setup ? ["--setup", setupFile] : []), "-o", olean, file],
        cwd,
        env,
      )
      const messages = parseLeanMessages(checked.stdout)
      const of = (severity: string) =>
        messages
          .filter((message) => message.severity === severity)
          .map(({ text, start }) => located(file, content, start.line, start.column, text))
      const errors = of("error")
      const warnings = of("warning")
      if (errors.length) throw new CompileError(errors, warnings)
      const compiler = await this.compiler()
      const mismatchMessage = async () => {
        const [leanVersion, compilerVersion] = await Promise.all([
          this.version([lean], cwd),
          this.version(compiler, cwd),
        ])
        return formatToolchainMismatch(leanVersion, compilerVersion, lean)
      }
      if (checked.status !== 0)
        throw failure(
          (await mismatchMessage()) ??
            `Lean failed: ${checked.stderr || checked.stdout || checked.status}`,
          warnings,
        )

      const output = join(directory, "module.ts")
      const args = [...generateArgs(module, search, output), ...this.generateOptions()]
      const generated = await run([...compiler, ...args], cwd, env)
      let summary: unknown
      try {
        summary = JSON.parse(generated.stdout)
      } catch {
        summary = undefined
      }
      if (generated.status !== 0) {
        const mismatch = await mismatchMessage()
        if (mismatch) throw failure(mismatch, warnings)
        const { error } = record(Array.isArray(summary) ? summary[0] : summary)
        const detail = typeof error === "string" ? error : record(error)["message"]
        const reason = typeof detail === "string" ? detail : generated.stderr || generated.stdout
        throw failure(`leanfran generation failed: ${reason.trim() || generated.status}`, warnings)
      }
      const { skipped } = record(Array.isArray(summary) ? summary[0] : summary)
      const skippedItems = (Array.isArray(skipped) ? skipped : []).flatMap((entry) => {
        const { name, reason } = record(entry)
        return typeof name === "string" && typeof reason === "string" ? [{ name, reason }] : []
      })
      if (skippedItems.length) {
        const skippedMessages = skippedItems.map(({ name, reason }) => ({
          message: `skipped ${name}: ${reason}`,
          file,
          line: 1,
          column: 0,
        }))
        if (this.options.roots?.length) throw new CompileError(skippedMessages, warnings)
        warnings.push(...skippedMessages)
      }
      const typescript = readFileSync(output, "utf8")
      const spans = computeMappings(typescript, content, summary)
      return {
        code: eraseTypes(typescript),
        map: sourceMap(`${basename(file)}.js`, typescript, file, content, spans),
        declarations: this.options.dts ? declarationFile(typescript) : null,
        warnings,
      }
    } finally {
      await rm(directory, { recursive: true, force: true })
    }
  }
}
