const digitRange = (low: string, high: string): string => (low === high ? low : `[${low}-${high}]`)

const anyDigits = (n: number): string => (n === 0 ? "" : n === 1 ? "[0-9]" : `[0-9]{${n}}`)

const alternatives = (patterns: readonly string[]): string =>
  patterns.length === 1 ? (patterns[0] ?? "") : `(${patterns.join("|")})`

const next = (digit: string, step: number): string =>
  String.fromCharCode(digit.charCodeAt(0) + step)

/** The pattern of the decimals from `low` to `high`, which have the same number of digits. */
function sameLength(low: string, high: string): string {
  const a = low.slice(0, 1)
  const b = high.slice(0, 1)
  if (a === "") return ""
  if (a === b) return a + sameLength(low.slice(1), high.slice(1))
  const rest = low.length - 1
  const zeros = "0".repeat(rest)
  const nines = "9".repeat(rest)
  const patterns: string[] = []
  let first = a
  let last = b
  if (low.slice(1) !== zeros) {
    first = next(a, 1)
    patterns.push(a + sameLength(low.slice(1), nines))
  }
  if (high.slice(1) !== nines) last = next(b, -1)
  if (first <= last) patterns.push(digitRange(first, last) + anyDigits(rest))
  if (high.slice(1) !== nines) patterns.push(b + sameLength(zeros, high.slice(1)))
  return alternatives(patterns)
}

/** The pattern of the decimals from `low` to `high`, which a decimal string of a Lean decoder matches. */
export function decimals(low: bigint, high: bigint): string {
  const least = low < 0n ? 0n : low
  if (least > high) return "x^"
  const patterns: string[] = []
  for (let n = least.toString().length; n <= high.toString().length; n++) {
    const from = n > 1 && 10n ** BigInt(n - 1) > least ? 10n ** BigInt(n - 1) : least
    const to = 10n ** BigInt(n) - 1n < high ? 10n ** BigInt(n) - 1n : high
    patterns.push(sameLength(from.toString(), to.toString()))
  }
  return `^${alternatives(patterns)}$`
}

/** The schema of a UInt64 or a USize, which JSON writes as a decimal string, within the bounds. */
export function decimalString(
  bounds: Readonly<Record<string, number | bigint>>,
): Record<string, unknown> {
  let low = 0n
  let high = 2n ** 64n - 1n
  for (const [key, value] of Object.entries(bounds)) {
    const n = BigInt(value)
    if (key === "minimum" && n > low) low = n
    if (key === "exclusiveMinimum" && n + 1n > low) low = n + 1n
    if (key === "maximum" && n < high) high = n
    if (key === "exclusiveMaximum" && n - 1n < high) high = n - 1n
  }
  return { type: "string", pattern: decimals(low, high) }
}

const NUMBER = /^(-?)([0-9]+)(?:\.([0-9]+))?(?:[eE]([+-]?[0-9]+))?$/u

/** The integer of the source of a JSON number with no fraction, as the Lean decoders read it. */
export function integerOf(source: string): bigint | null {
  const m = NUMBER.exec(source)
  if (m === null) return null
  const [, sign = "", whole = "", fraction = "", power = "0"] = m
  const digits = whole + fraction
  const exponent = Number(power) - fraction.length
  const mantissa = BigInt(sign + digits)
  if (mantissa === 0n) return 0n
  if (exponent > 10000) return null
  if (exponent >= 0) return mantissa * 10n ** BigInt(exponent)
  if (-exponent >= digits.length) return null
  const factor = 10n ** BigInt(-exponent)
  return mantissa % factor === 0n ? mantissa / factor : null
}
