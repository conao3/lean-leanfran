import type { FC } from "../schema/arbitrary.ts"

const MAX_RUNS = 2n ** 31n - 1n
const MAX_SEED = 2n ** 63n - 1n

function setting(
  value: number | undefined,
  argument: string,
  variable: string,
  fallback: bigint,
  least: bigint,
  most: bigint,
): bigint {
  const text = process.env[variable]
  if (value === undefined && (text === undefined || text === "")) return fallback
  const given = value === undefined ? text : String(value)
  const number = given !== undefined && /^[0-9]+$/u.test(given) ? BigInt(given) : undefined
  if (
    number !== undefined &&
    least <= number &&
    number <= most &&
    (value === undefined || Number.isSafeInteger(value))
  )
    return number
  const [name, shown] =
    value === undefined ? [variable, JSON.stringify(text)] : [argument, String(value)]
  throw new TypeError(
    `leanfran: ${name} must be a decimal number between ${least} and ${most} (got ${shown})`,
  )
}

/** The 32 bits that fast-check takes. */
export function seed32(seed: bigint): number {
  return Number(BigInt.asIntN(32, seed ^ (seed >> 32n)))
}

export function randomSettings(options: { readonly seed?: number; readonly numRuns?: number }): {
  readonly seed: bigint
  readonly numRuns: bigint
} {
  return {
    seed: setting(options.seed, "seed", "LEANFRAN_SEED", 1n, 0n, MAX_SEED),
    numRuns: setting(options.numRuns, "numRuns", "LEANFRAN_RUNS", 200n, 1n, MAX_RUNS),
  }
}

export async function loadFastCheck(caller: string): Promise<FC> {
  try {
    return await import("fast-check")
  } catch (cause) {
    throw new TypeError(`leanfran: ${caller} needs the optional peer dependency fast-check`, {
      cause,
    })
  }
}
