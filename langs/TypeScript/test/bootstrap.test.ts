import { createHash } from "node:crypto"
import { spawnSync } from "node:child_process"
import { chmodSync, existsSync, mkdirSync, mkdtempSync, rmSync, writeFileSync } from "node:fs"
import { createServer } from "node:http"
import { tmpdir } from "node:os"
import { join } from "node:path"
import { afterEach, describe, expect, test } from "vite-plus/test"
import {
  EXIT_ENVIRONMENT,
  EXIT_OK,
  cachedBinary,
  detectTarget,
  findExternalOnPath,
  packageVersion,
  runBin,
} from "../src/bootstrap.ts"

const savedEnv: Record<string, string | undefined> = {}
const envKeys = [
  "LEANFRAN_CLI",
  "LEANFRAN_NO_AUTO_INSTALL",
  "LEANFRAN_CACHE_DIR",
  "LEANFRAN_RELEASE_BASE_URL",
  "LEANFRAN_BOOTSTRAP_PROBE",
  "PATH",
]

function saveEnv(): void {
  for (const key of envKeys) savedEnv[key] = process.env[key]
}

function restoreEnv(): void {
  for (const key of envKeys) {
    const val = savedEnv[key]
    if (val === undefined) delete process.env[key]
    else process.env[key] = val
  }
}

function makeFakeArchive(
  workDir: string,
  version: string,
  target: string,
  script: string,
): { archiveName: string; archiveBytes: Buffer; sumsText: string } {
  const tag = `v${version}`
  const pkg = `leanfran-${tag}-${target}`
  const binDir = join(workDir, pkg, "bin")
  mkdirSync(binDir, { recursive: true })
  const scriptPath = join(binDir, "leanfran")
  writeFileSync(scriptPath, script, "utf8")
  chmodSync(scriptPath, 0o755)
  const archiveName = `${pkg}.tar.gz`
  const archivePath = join(workDir, archiveName)
  const tar = spawnSync("tar", ["-C", workDir, "-czf", archivePath, pkg], { encoding: "utf8" })
  if (tar.status !== 0) throw new Error(`tar failed: ${tar.stderr}`)
  const archiveBytes = Buffer.from(
    spawnSync("cat", [archivePath], { maxBuffer: 10 * 1024 * 1024 }).stdout,
  )
  const digest = createHash("sha256").update(archiveBytes).digest("hex")
  return { archiveName, archiveBytes, sumsText: `${digest}  ${archiveName}\n` }
}

async function withHttpServer(
  files: Record<string, Buffer>,
  fn: (baseUrl: string) => Promise<void>,
): Promise<void> {
  const server = createServer((req, res) => {
    const key = (req.url ?? "/").replace(/^\/+/u, "")
    const body = files[key]
    if (!body) {
      res.writeHead(404)
      res.end()
      return
    }
    res.writeHead(200, { "Content-Length": String(body.length) })
    res.end(body)
  })
  await new Promise<void>((resolve) => server.listen(0, "127.0.0.1", () => resolve()))
  const addr = server.address()
  if (!addr || typeof addr === "string") {
    throw new Error("expected AddressInfo from server.address()")
  }
  try {
    await fn(`http://127.0.0.1:${addr.port}`)
  } finally {
    await new Promise<void>((resolve) => server.close(() => resolve()))
  }
}

describe("leanfran CLI bootstrapper", () => {
  afterEach(() => restoreEnv())

  test("setup downloads, verifies SHA-256, caches, and executes compiler", async () => {
    saveEnv()
    const target = detectTarget()
    expect(target).not.toBeNull()
    const ver = packageVersion()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-boot-"))
    try {
      const { archiveName, archiveBytes, sumsText } = makeFakeArchive(
        workDir,
        ver,
        target!,
        `#!/usr/bin/env sh\necho 'leanfran ${ver} (Lean 4.35.0)'\n`,
      )
      await withHttpServer(
        { [archiveName]: archiveBytes, "SHA256SUMS.txt": Buffer.from(sumsText, "utf8") },
        async (baseUrl) => {
          delete process.env["LEANFRAN_CLI"]
          delete process.env["LEANFRAN_NO_AUTO_INSTALL"]
          process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "cache")
          process.env["LEANFRAN_RELEASE_BASE_URL"] = baseUrl

          expect(await runBin(["setup"])).toBe(EXIT_OK)
          expect(existsSync(cachedBinary(ver))).toBe(true)
          expect(await runBin(["--version"])).toBe(EXIT_OK)
        },
      )
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("setup rejects SHA-256 mismatch", async () => {
    saveEnv()
    const target = detectTarget()
    expect(target).not.toBeNull()
    const ver = packageVersion()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-bad-"))
    try {
      const { archiveName, archiveBytes } = makeFakeArchive(
        workDir,
        ver,
        target!,
        "#!/usr/bin/env sh\necho hi\n",
      )
      const badSums = `${"0".repeat(64)}  ${archiveName}\n`
      await withHttpServer(
        { [archiveName]: archiveBytes, "SHA256SUMS.txt": Buffer.from(badSums, "utf8") },
        async (baseUrl) => {
          delete process.env["LEANFRAN_CLI"]
          delete process.env["LEANFRAN_NO_AUTO_INSTALL"]
          process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "cache")
          process.env["LEANFRAN_RELEASE_BASE_URL"] = baseUrl

          expect(await runBin(["setup"])).toBe(EXIT_ENVIRONMENT)
        },
      )
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("LEANFRAN_NO_AUTO_INSTALL=1 refuses download", async () => {
    saveEnv()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-noauto-"))
    try {
      delete process.env["LEANFRAN_CLI"]
      process.env["LEANFRAN_NO_AUTO_INSTALL"] = "1"
      process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "empty-cache")
      const savedPath = process.env["PATH"]
      process.env["PATH"] = ""
      try {
        expect(await runBin(["--version"])).toBe(EXIT_ENVIRONMENT)
      } finally {
        process.env["PATH"] = savedPath
      }
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("findExternalOnPath skips Python bootstrap wrapper", () => {
    saveEnv()
    const ver = packageVersion()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-skip-py-"))
    try {
      const marker = join(workDir, "executed")
      const fake = join(workDir, "leanfran")
      writeFileSync(
        fake,
        `#!/bin/sh\n# from leanfran._cli_bootstrap import main\n: > "${marker}"\necho "leanfran ${ver}"\n`,
        "utf8",
      )
      chmodSync(fake, 0o755)
      process.env["PATH"] = workDir

      expect(findExternalOnPath(ver)).toBeNull()
      expect(existsSync(marker)).toBe(false)
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("LEANFRAN_BOOTSTRAP_PROBE=1 short-circuits --version without resolving", async () => {
    saveEnv()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-probe-guard-"))
    try {
      delete process.env["LEANFRAN_CLI"]
      delete process.env["LEANFRAN_NO_AUTO_INSTALL"]
      process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "empty-cache")
      process.env["LEANFRAN_BOOTSTRAP_PROBE"] = "1"
      process.env["PATH"] = ""

      expect(await runBin(["--version"])).toBe(EXIT_ENVIRONMENT)
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })
})
