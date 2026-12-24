import { createHash } from "node:crypto"
import { spawnSync } from "node:child_process"
import {
  accessSync,
  chmodSync,
  constants,
  existsSync,
  lstatSync,
  mkdirSync,
  mkdtempSync,
  readdirSync,
  readFileSync,
  realpathSync,
  renameSync,
  rmSync,
  statSync,
  writeFileSync,
} from "node:fs"
import { homedir } from "node:os"
import { dirname, join, resolve } from "node:path"
import { fileURLToPath } from "node:url"
import { runContentMapper } from "./content-mapper.ts"
import { runMcpServer } from "./mcp.ts"

const REPO = "conao3/lean-leanfran"
const EXPECTED_LEAN_VERSION = "4.35.0"
const PROBE_ENV_VAR = "LEANFRAN_BOOTSTRAP_PROBE"
const WRAPPER_MARKERS = [
  "leanfran/dist/bootstrap.js",
  "dist/bootstrap.js",
  "leanfran._cli_bootstrap",
]
export const EXIT_OK = 0
export const EXIT_USAGE = 252
export const EXIT_ENVIRONMENT = 255

export function packageVersion(): string {
  const pkgPath = resolve(dirname(fileURLToPath(import.meta.url)), "../package.json")
  try {
    const parsed: unknown = JSON.parse(readFileSync(pkgPath, "utf8"))
    if (
      typeof parsed === "object" &&
      parsed !== null &&
      "version" in parsed &&
      typeof parsed.version === "string" &&
      parsed.version.length > 0
    ) {
      return parsed.version
    }
  } catch {
    // Fallback when loaded from a custom test layout.
  }
  return "0.0.0"
}

export function detectTarget(
  plat: string = process.platform,
  arch: string = process.arch,
): string | null {
  const osPart = plat === "linux" ? "unknown-linux-gnu" : plat === "darwin" ? "apple-darwin" : null
  const archPart =
    arch === "x64" || arch === "x86_64"
      ? "x86_64"
      : arch === "arm64" || arch === "aarch64"
        ? "aarch64"
        : null
  if (!osPart || !archPart) return null
  return `${archPart}-${osPart}`
}

export function cacheRoot(version: string = packageVersion()): string {
  const override = process.env["LEANFRAN_CACHE_DIR"]
  if (override) return join(override, `v${version}`)
  const xdg = process.env["XDG_CACHE_HOME"]
  const base = xdg && xdg.length > 0 ? xdg : join(homedir(), ".cache")
  return join(base, "leanfran", `v${version}`)
}

export function cachedBinary(version: string = packageVersion()): string {
  return join(cacheRoot(version), "bin", "leanfran")
}

function isExecutable(filePath: string): boolean {
  try {
    if (!statSync(filePath).isFile()) return false
    accessSync(filePath, constants.X_OK)
    return true
  } catch {
    return false
  }
}

function probeFirstLine(cmd: string, args: string[]): string | null {
  const res = spawnSync(cmd, args, {
    encoding: "utf8",
    timeout: 10_000,
    env: { ...process.env, [PROBE_ENV_VAR]: "1" },
  })
  if (res.error || res.status !== 0) return null
  const line = (res.stdout ?? "")
    .split(/\r?\n/u)
    .map((s) => s.trim())
    .find((s) => s.length > 0)
  return line ?? ""
}

function versionMatches(line: string | null, version: string): boolean {
  if (!line) return false
  return line.startsWith(`leanfran ${version} `) || line === `leanfran ${version}`
}

function whichCommand(name: string): string | null {
  const pathEnv = process.env["PATH"] ?? ""
  for (const dir of pathEnv.split(":").filter((s) => s.length > 0)) {
    const full = join(dir, name)
    if (isExecutable(full)) return full
  }
  return null
}

export function findExternalOnPath(version: string, selfArgv1?: string): string | null {
  let selfReal: string | null = null
  if (selfArgv1) {
    try {
      selfReal = realpathSync(selfArgv1)
    } catch {
      selfReal = null
    }
  }
  const seen = new Set<string>()
  const pathEnv = process.env["PATH"] ?? ""
  for (const entry of pathEnv.split(":").filter((s) => s.length > 0)) {
    const candidate = join(entry, "leanfran")
    if (!isExecutable(candidate)) continue
    let resolved: string
    try {
      resolved = realpathSync(candidate)
    } catch {
      continue
    }
    if (seen.has(resolved)) continue
    seen.add(resolved)
    if (selfReal && resolved === selfReal) continue
    try {
      const head = readFileSync(candidate).subarray(0, 512).toString("utf8")
      if (WRAPPER_MARKERS.some((marker) => head.includes(marker))) {
        continue
      }
    } catch {
      continue
    }
    if (versionMatches(probeFirstLine(candidate, ["--version"]), version)) {
      return candidate
    }
  }
  return null
}

function verifyExtractedTree(dir: string, archive: string): void {
  for (const entry of readdirSync(dir)) {
    if (entry === archive) continue
    const full = join(dir, entry)
    const st = lstatSync(full)
    if (st.isSymbolicLink() || (!st.isFile() && !st.isDirectory())) {
      throw new Error(`refusing unsafe tar entry in ${archive}: ${entry}`)
    }
    if (st.isDirectory()) {
      verifyExtractedTree(full, archive)
    }
  }
}

function extractArchiveSafely(tarPath: string, tmpDir: string, archive: string): void {
  const namesRes = spawnSync("tar", ["-tzf", tarPath], { encoding: "utf8" })
  if (namesRes.error || namesRes.status !== 0) {
    throw new Error(`failed to list ${archive}: ${namesRes.stderr || namesRes.error?.message}`)
  }
  for (const rawName of (namesRes.stdout ?? "").split(/\r?\n/u)) {
    if (rawName.length === 0) continue
    const segments = rawName.split(/[\\/]+/u)
    if (rawName.startsWith("/") || rawName.startsWith("\\") || segments.includes("..")) {
      throw new Error(`refusing unsafe tar path in ${archive}: ${rawName}`)
    }
  }
  const verboseRes = spawnSync("tar", ["-tvzf", tarPath], { encoding: "utf8" })
  if (verboseRes.error || verboseRes.status !== 0) {
    throw new Error(
      `failed to inspect ${archive}: ${verboseRes.stderr || verboseRes.error?.message}`,
    )
  }
  for (const line of (verboseRes.stdout ?? "").split(/\r?\n/u)) {
    if (line.length === 0) continue
    const typeChar = line[0]
    if (typeChar === "l" || typeChar === "h") {
      throw new Error(`refusing unsafe tar link in ${archive}: ${line}`)
    }
    if (typeChar !== "-" && typeChar !== "d") {
      throw new Error(`refusing non-regular tar entry in ${archive}: ${line}`)
    }
  }
  const extract = spawnSync("tar", ["-xzf", tarPath, "-C", tmpDir], { encoding: "utf8" })
  if (extract.error || extract.status !== 0) {
    throw new Error(`failed to extract ${archive}: ${extract.stderr || extract.error?.message}`)
  }
  verifyExtractedTree(tmpDir, archive)
}

function placeExtractedCache(
  extracted: string,
  dest: string,
  cached: string,
  tmpDir: string,
): string {
  if (isExecutable(cached)) return cached
  try {
    renameSync(extracted, dest)
    return cached
  } catch (err) {
    if (isExecutable(cached)) return cached
    let hasRemnant = false
    try {
      lstatSync(dest)
      hasRemnant = true
    } catch {
      hasRemnant = false
    }
    if (hasRemnant) {
      try {
        renameSync(dest, join(tmpDir, `stale-${process.pid}`))
      } catch {
        if (isExecutable(cached)) return cached
        throw err
      }
    }
    try {
      renameSync(extracted, dest)
    } catch (retryErr) {
      if (isExecutable(cached)) return cached
      throw retryErr
    }
  }
  return cached
}

export function parseChecksum(checksumsText: string, filename: string): string | null {
  for (const line of checksumsText.split(/\r?\n/u)) {
    const parts = line.trim().split(/\s+/u)
    if (parts.length >= 2 && parts[1]?.replace(/^\*/u, "") === filename) {
      return (parts[0] ?? "").toLowerCase()
    }
  }
  return null
}

/** The `SHA256SUMS.txt` of the release that `Publish` put into this package, for its own version. */
export function packagedChecksums(
  version: string,
  file: string = resolve(dirname(fileURLToPath(import.meta.url)), "release-checksums.txt"),
): string | null {
  return version === packageVersion() && existsSync(file) ? readFileSync(file, "utf8") : null
}

async function releaseChecksums(
  baseUrl: string,
  releaseUrl: string,
  version: string,
): Promise<string> {
  const sumsRes = await fetch(`${baseUrl}/SHA256SUMS.txt`, {
    headers: { "User-Agent": `leanfran-ts/${version}` },
  })
  if (!sumsRes.ok) {
    throw new Error(
      `failed to download ${baseUrl}/SHA256SUMS.txt (HTTP ${sumsRes.status}); install from ${releaseUrl} or set LEANFRAN_CLI`,
    )
  }
  return sumsRes.text()
}

export async function installPrebuilt(
  version: string = packageVersion(),
  packaged: string | null = packagedChecksums(version),
): Promise<string> {
  if (process.env["LEANFRAN_NO_AUTO_INSTALL"] === "1") {
    throw new Error(
      `leanfran ${version} compiler not found and LEANFRAN_NO_AUTO_INSTALL=1 is set; install leanfran v${version} or set LEANFRAN_CLI`,
    )
  }
  const target = detectTarget()
  if (!target) {
    throw new Error(
      `no prebuilt leanfran binary for ${process.platform}/${process.arch}; build from source with 'lake build leanfran' and set LEANFRAN_CLI`,
    )
  }
  const tag = `v${version}`
  const archive = `leanfran-${tag}-${target}.tar.gz`
  const baseOverride = (process.env["LEANFRAN_RELEASE_BASE_URL"] ?? "").replace(/\/+$/u, "")
  const repo = process.env["LEANFRAN_REPO"] ?? REPO
  const baseUrl =
    baseOverride.length > 0 ? baseOverride : `https://github.com/${repo}/releases/download/${tag}`

  if (packaged !== null && !parseChecksum(packaged, archive)) {
    throw new Error(
      `release ${tag} has no prebuilt binary for ${target}; build from source with 'lake build leanfran' and set LEANFRAN_CLI`,
    )
  }
  process.stderr.write(`leanfran: downloading prebuilt compiler ${archive}...\n`)
  const sumsText =
    packaged ??
    (await releaseChecksums(baseUrl, `https://github.com/${repo}/releases/tag/${tag}`, version))
  const expected = parseChecksum(sumsText, archive)
  if (!expected) {
    throw new Error(`SHA256SUMS.txt does not list ${archive}`)
  }

  const archiveRes = await fetch(`${baseUrl}/${archive}`, {
    headers: { "User-Agent": `leanfran-ts/${version}` },
  })
  if (!archiveRes.ok) {
    throw new Error(`failed to download ${baseUrl}/${archive} (HTTP ${archiveRes.status})`)
  }
  const archiveBuf = Buffer.from(await archiveRes.arrayBuffer())
  const actual = createHash("sha256").update(archiveBuf).digest("hex").toLowerCase()
  if (actual !== expected) {
    throw new Error(`checksum mismatch for ${archive}: expected ${expected}, got ${actual}`)
  }

  const dest = cacheRoot(version)
  mkdirSync(dirname(dest), { recursive: true })
  const tmpDir = mkdtempSync(join(dirname(dest), ".leanfran-dl-"))
  try {
    const tarPath = join(tmpDir, archive)
    writeFileSync(tarPath, archiveBuf)
    extractArchiveSafely(tarPath, tmpDir, archive)
    const extracted = join(tmpDir, `leanfran-${tag}-${target}`)
    const binPath = join(extracted, "bin", "leanfran")
    if (!existsSync(binPath)) {
      throw new Error(`unexpected archive layout in ${archive}: missing bin/leanfran`)
    }
    chmodSync(binPath, 0o755)
    for (const extraBin of ["leanfran-bin", "cargo-leanfran"]) {
      const fullExtra = join(extracted, "bin", extraBin)
      if (existsSync(fullExtra)) chmodSync(fullExtra, 0o755)
    }
    return placeExtractedCache(extracted, dest, cachedBinary(version), tmpDir)
  } finally {
    rmSync(tmpDir, { recursive: true, force: true })
  }
}

export async function resolveCompiler(
  options: { allowDownload?: boolean; selfArgv1?: string | undefined } = {},
): Promise<string> {
  const explicit = process.env["LEANFRAN_CLI"]
  if (explicit) {
    if (existsSync(explicit)) return explicit
    throw new Error(`LEANFRAN_CLI does not exist: ${explicit}`)
  }
  const version = packageVersion()
  const external = findExternalOnPath(version, options.selfArgv1)
  if (external) return external

  const cached = cachedBinary(version)
  if (isExecutable(cached)) return cached

  if (options.allowDownload === false) {
    throw new Error(`leanfran ${version} compiler not found`)
  }
  return installPrebuilt(version)
}

export async function runDoctor(args: string[], selfArgv1?: string): Promise<number> {
  let asJson = false
  for (const arg of args) {
    if (arg === "--json") {
      asJson = true
    } else if (arg === "--help" || arg === "-h") {
      process.stdout.write(
        "usage: leanfran doctor [--json]\n\nCheck the leanfran compiler, Lean toolchain and host tools.\n",
      )
      return EXIT_OK
    } else {
      process.stderr.write(`leanfran: unknown option '${arg}' for doctor\n`)
      return EXIT_USAGE
    }
  }

  const version = packageVersion()
  let compilerPath: string | null = null
  let compilerVersion: string | null = null
  try {
    compilerPath = await resolveCompiler({ allowDownload: false, selfArgv1 })
    compilerVersion = probeFirstLine(compilerPath, ["--version"])
  } catch {
    compilerPath = null
  }

  const leanPath = whichCommand("lean")
  const lakePath = whichCommand("lake")
  const hashTool = whichCommand("sha256sum") ?? whichCommand("shasum")
  const leanVersion = leanPath ? probeFirstLine(leanPath, ["--version"]) : null

  const matchesPackage = versionMatches(compilerVersion, version)
  const report = {
    package_version: version,
    expected_lean_version: EXPECTED_LEAN_VERSION,
    target: detectTarget(),
    compiler: {
      found: compilerPath !== null,
      path: compilerPath,
      version: compilerVersion,
      matches_package: matchesPackage,
    },
    cache_path: cachedBinary(version),
    lean: { found: leanPath !== null, path: leanPath, version: leanVersion },
    lake: { found: lakePath !== null, path: lakePath },
    checksum_tool: { found: hashTool !== null, path: hashTool },
  }

  const ok =
    report.compiler.found &&
    report.compiler.matches_package &&
    report.lean.found &&
    report.lake.found &&
    report.checksum_tool.found

  if (asJson) {
    process.stdout.write(`${JSON.stringify(report, null, 2)}\n`)
    return ok ? EXIT_OK : EXIT_ENVIRONMENT
  }

  process.stdout.write(`leanfran package: ${version} (expects Lean ${EXPECTED_LEAN_VERSION})\n`)
  if (compilerPath) {
    const status = matchesPackage ? "ok" : "version mismatch"
    process.stdout.write(
      `compiler:         ${compilerPath} (${compilerVersion ?? "unknown"}, ${status})\n`,
    )
  } else {
    process.stdout.write(
      `compiler:         missing (run 'leanfran setup' or set LEANFRAN_CLI; cache: ${cachedBinary(version)})\n`,
    )
  }
  process.stdout.write(`lean:             ${leanVersion ?? "missing"}\n`)
  process.stdout.write(`lake:             ${lakePath ?? "missing"}\n`)
  process.stdout.write(`checksum tool:    ${hashTool ?? "missing (need sha256sum or shasum)"}\n`)
  return ok ? EXIT_OK : EXIT_ENVIRONMENT
}

export async function runSetup(args: string[]): Promise<number> {
  for (const arg of args) {
    if (arg === "--help" || arg === "-h") {
      process.stdout.write(
        "usage: leanfran setup\n\nDownload and verify the prebuilt leanfran compiler matching this npm package.\n",
      )
      return EXIT_OK
    }
    process.stderr.write(`leanfran: unknown option '${arg}' for setup\n`)
    return EXIT_USAGE
  }
  try {
    const installed = await installPrebuilt()
    process.stdout.write(`leanfran: installed compiler at ${installed}\n`)
    return EXIT_OK
  } catch (err) {
    const message = err instanceof Error ? err.message : String(err)
    process.stderr.write(`leanfran: ${message}\n`)
    return EXIT_ENVIRONMENT
  }
}

export async function runBin(args: string[], selfArgv1?: string): Promise<number> {
  if (process.env[PROBE_ENV_VAR] === "1" && args.length === 1 && args[0] === "--version") {
    return EXIT_ENVIRONMENT
  }
  if (args[0] === "doctor") {
    return runDoctor(args.slice(1), selfArgv1)
  }
  if (args[0] === "setup") {
    return runSetup(args.slice(1))
  }
  if (args[0] === "content-mapper") {
    return runContentMapper(args.slice(1), selfArgv1)
  }
  if (args[0] === "mcp") {
    return runMcpServer()
  }
  let compiler: string
  try {
    compiler = await resolveCompiler({ allowDownload: true, selfArgv1 })
  } catch (err) {
    const message = err instanceof Error ? err.message : String(err)
    process.stderr.write(`leanfran: ${message}\n`)
    return EXIT_ENVIRONMENT
  }
  const result = spawnSync(compiler, args, { stdio: "inherit" })
  if (result.error) {
    process.stderr.write(`leanfran: ${result.error.message}\n`)
    return EXIT_ENVIRONMENT
  }
  return result.status ?? EXIT_ENVIRONMENT
}
