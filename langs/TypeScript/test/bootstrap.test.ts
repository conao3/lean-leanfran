import { createHash } from "node:crypto"
import { spawnSync } from "node:child_process"
import {
  chmodSync,
  existsSync,
  mkdirSync,
  mkdtempSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs"
import { createServer } from "node:http"
import { tmpdir } from "node:os"
import { join } from "node:path"
import { afterEach, describe, expect, test } from "vite-plus/test"
import {
  EXIT_ENVIRONMENT,
  EXIT_OK,
  cacheRoot,
  cachedBinary,
  detectTarget,
  findExternalOnPath,
  installPrebuilt,
  packagedChecksums,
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

  test("packaged checksums take the place of the release", async () => {
    saveEnv()
    const target = detectTarget()
    const ver = packageVersion()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-packaged-"))
    try {
      const { archiveName, archiveBytes, sumsText } = makeFakeArchive(
        workDir,
        ver,
        target!,
        "#!/usr/bin/env sh\necho hi\n",
      )
      await withHttpServer(
        { [archiveName]: archiveBytes, "SHA256SUMS.txt": Buffer.from(sumsText, "utf8") },
        async (baseUrl) => {
          delete process.env["LEANFRAN_NO_AUTO_INSTALL"]
          process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "cache")
          process.env["LEANFRAN_RELEASE_BASE_URL"] = baseUrl
          const wrong = "0".repeat(64)
          await expect(installPrebuilt(ver, `${wrong}  ${archiveName}\n`)).rejects.toThrow(
            /checksum mismatch/u,
          )
          await expect(installPrebuilt(ver, `${wrong}  another.tar.gz\n`)).rejects.toThrow(
            /has no prebuilt binary for/u,
          )
          const file = join(workDir, "release-checksums.txt")
          writeFileSync(file, sumsText)
          expect(packagedChecksums("0.0.1", file)).toBeNull()
          expect(existsSync(await installPrebuilt(ver, packagedChecksums(ver, file)))).toBe(true)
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

  test("setup rejects tar archive containing symbolic links", async () => {
    saveEnv()
    const target = detectTarget()
    expect(target).not.toBeNull()
    const ver = packageVersion()
    const tag = `v${ver}`
    const pkg = `leanfran-${tag}-${target!}`
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-symlink-"))
    try {
      const binDir = join(workDir, pkg, "bin")
      mkdirSync(binDir, { recursive: true })
      symlinkSync("/bin/sh", join(binDir, "leanfran"))
      const archiveName = `${pkg}.tar.gz`
      const archivePath = join(workDir, archiveName)
      const tar = spawnSync("tar", ["-C", workDir, "-czf", archivePath, pkg], { encoding: "utf8" })
      expect(tar.status).toBe(0)
      const archiveBytes = Buffer.from(
        spawnSync("cat", [archivePath], { maxBuffer: 10 * 1024 * 1024 }).stdout,
      )
      const digest = createHash("sha256").update(archiveBytes).digest("hex")
      const sumsText = `${digest}  ${archiveName}\n`

      await withHttpServer(
        { [archiveName]: archiveBytes, "SHA256SUMS.txt": Buffer.from(sumsText, "utf8") },
        async (baseUrl) => {
          delete process.env["LEANFRAN_CLI"]
          delete process.env["LEANFRAN_NO_AUTO_INSTALL"]
          process.env["LEANFRAN_CACHE_DIR"] = join(workDir, "cache")
          process.env["LEANFRAN_RELEASE_BASE_URL"] = baseUrl

          await expect(installPrebuilt(ver)).rejects.toThrow(/refusing unsafe tar link/u)
          expect(existsSync(cachedBinary(ver))).toBe(false)
        },
      )
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })

  test("concurrent installPrebuilt calls race safely and recover incomplete cache dir", async () => {
    saveEnv()
    const target = detectTarget()
    expect(target).not.toBeNull()
    const ver = packageVersion()
    const workDir = mkdtempSync(join(tmpdir(), "leanfran-ts-race-"))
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
          const cacheDir = join(workDir, "cache")
          process.env["LEANFRAN_CACHE_DIR"] = cacheDir
          process.env["LEANFRAN_RELEASE_BASE_URL"] = baseUrl

          const staleRoot = cacheRoot(ver)
          mkdirSync(staleRoot, { recursive: true })
          writeFileSync(join(staleRoot, "corrupt.txt"), "stale", "utf8")

          const results = await Promise.all(Array.from({ length: 6 }, () => installPrebuilt(ver)))
          const expected = cachedBinary(ver)
          for (const res of results) {
            expect(res).toBe(expected)
          }
          expect(existsSync(expected)).toBe(true)
          expect(existsSync(join(staleRoot, "corrupt.txt"))).toBe(false)
          expect(existsSync(join(staleRoot, `leanfran-v${ver}-${target!}`))).toBe(false)
          expect(await runBin(["--version"])).toBe(EXIT_OK)
        },
      )
    } finally {
      rmSync(workDir, { recursive: true, force: true })
    }
  })
})
