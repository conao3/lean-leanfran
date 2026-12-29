import type { Span } from "../lean-source.ts"

export interface SourceMap {
  version: 3
  file: string
  sources: string[]
  sourcesContent: string[]
  names: string[]
  mappings: string
}

const DIGITS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"

function vlq(value: number): string {
  let rest = value < 0 ? (-value << 1) | 1 : value << 1
  let text = ""
  do {
    const digit = rest & 31
    rest >>>= 5
    text += DIGITS.charAt(rest ? digit | 32 : digit)
  } while (rest)
  return text
}

/** The line and the column, both from 0, of a UTF-16 offset. */
function locator(text: string): (offset: number) => [number, number] {
  const starts = [0]
  for (let at = text.indexOf("\n"); at >= 0; at = text.indexOf("\n", at + 1)) starts.push(at + 1)
  return (offset) => {
    const line = starts.findLastIndex((start) => start <= offset)
    return [line, offset - (starts[line] ?? 0)]
  }
}

/** A version 3 source map from the names of the exports to the declarations in the Lean file. */
export function sourceMap(
  file: string,
  code: string,
  source: string,
  lean: string,
  spans: readonly Span[],
): SourceMap {
  const generated = locator(code)
  const original = locator(lean)
  const names: string[] = []
  const lines: string[] = []
  let line = 0
  let segments: string[] = []
  let column = 0
  let previous: [number, number, number] = [0, 0, 0]
  for (const [start, , leanStart, leanLength] of spans.toSorted((a, b) => a[0] - b[0])) {
    const [atLine, atColumn] = generated(start)
    while (line < atLine) {
      lines.push(segments.join(","))
      segments = []
      column = 0
      line++
    }
    const [leanLine, leanColumn] = original(leanStart)
    const name = lean.slice(leanStart, leanStart + leanLength)
    const index = names.includes(name) ? names.indexOf(name) : names.push(name) - 1
    const fields = [atColumn - column, 0, leanLine - previous[0], leanColumn - previous[1]]
    segments.push([...fields, index - previous[2]].map(vlq).join(""))
    column = atColumn
    previous = [leanLine, leanColumn, index]
  }
  lines.push(segments.join(","))
  return {
    version: 3,
    file,
    sources: [source],
    sourcesContent: [lean],
    names,
    mappings: lines.join(";"),
  }
}
