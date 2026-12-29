import { resolve } from "node:path"
import type { LeanfranPattern } from "./types.ts"

function globSource(glob: string): string {
  let braces = 0
  return glob.replace(/\*\*\/|\*\*|[*?{},]|[\\^$.|+()[\]]/g, (token) => {
    switch (token) {
      case "**/":
        return "(?:.*/)?"
      case "**":
        return ".*"
      case "*":
        return "[^/]*"
      case "?":
        return "[^/]"
      case "{":
        braces++
        return "(?:"
      case "}":
        return braces-- > 0 ? ")" : "\\}"
      case ",":
        return braces > 0 ? "|" : ","
      default:
        return `\\${token}`
    }
  })
}

function posix(path: string): string {
  return path.replaceAll("\\", "/")
}

function matches(pattern: string | RegExp, file: string): boolean {
  if (typeof pattern !== "string") return file.search(pattern) >= 0
  const normalized = posix(pattern)
  const glob = normalized.startsWith("**") ? normalized : posix(resolve(pattern))
  return new RegExp(`^${globSource(glob)}$`, "u").test(posix(file))
}

/** Whether a file matches `include`, by default each file, and does not match `exclude`. */
export function createFilter(
  include: LeanfranPattern | undefined,
  exclude: LeanfranPattern | undefined,
): (file: string) => boolean {
  const included = include === undefined ? undefined : [include].flat()
  const excluded = exclude === undefined ? [] : [exclude].flat()
  return (file) =>
    (included?.some((pattern) => matches(pattern, file)) ?? true) &&
    !excluded.some((pattern) => matches(pattern, file))
}
