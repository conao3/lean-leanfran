import type * as fs from "node:fs"
import type * as tty from "node:tty"
import type { Platform } from "./io.ts"

function isEof(e: unknown): boolean {
  if (!(e instanceof Error) || !("code" in e)) return false
  return e.code === "EOF"
}

// The Node platform: std streams through `process`, file descriptors through
// `node:fs` (synchronous). `node:fs` is resolved lazily through
// `process.getBuiltinModule`, so importing this module never touches Node APIs.
export function nodePlatform(): Platform {
  let fsCache: typeof fs | null = null
  const nodeFs = (): typeof fs => {
    fsCache ??= process.getBuiltinModule("node:fs")
    return fsCache
  }
  let ttyCache: typeof tty | null = null
  const nodeTty = (): typeof tty => {
    ttyCache ??= process.getBuiltinModule("node:tty")
    return ttyCache
  }
  return {
    target: "node",
    writeStdout: (data) => {
      process.stdout.write(data)
    },
    writeStderr: (data) => {
      process.stderr.write(data)
    },
    readFd: (fd, buf) => {
      try {
        return nodeFs().readSync(fd, buf, 0, buf.length, null)
      } catch (e) {
        if (isEof(e)) return 0
        throw e
      }
    },
    writeFd: (fd, data) => {
      let offset = 0
      while (offset < data.length) {
        const written = nodeFs().writeSync(fd, data, offset, data.length - offset)
        if (written === 0)
          throw Object.assign(new Error("write made no progress"), { code: "EIO", errno: -5 })
        offset += written
      }
    },
    openFile: (path, flags) => nodeFs().openSync(path, flags),
    isTty: (fd) => nodeTty().isatty(fd),
    getenv: (name) => process.env[name],
    argv: () => process.argv.slice(2),
    exit: (code) => process.exit(code),
    setExitCode: (code) => {
      process.exitCode = code
    },
  }
}
