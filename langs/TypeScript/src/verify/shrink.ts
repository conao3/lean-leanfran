type Keeps<T> = (candidate: T) => boolean

function isRecord(v: unknown): v is Readonly<Record<string, unknown>> {
  return typeof v === "object" && v !== null && !Array.isArray(v)
}

function shrinkInteger(start: bigint, keeps: Keeps<bigint>): bigint {
  if (start === 0n || keeps(0n)) return 0n
  const size = (x: bigint): bigint => (x < 0n ? -x : x)
  const toward = (x: bigint, step: bigint): bigint => (x < 0n ? x + step : x - step)
  let current = start
  for (;;) {
    const before = current
    for (let step = size(current) / 2n; step > 0n; step /= 2n)
      while (size(current) > step && keeps(toward(current, step))) current = toward(current, step)
    for (let step = 2n; step <= 16n && step < size(current); step++)
      if (keeps(toward(current, step))) {
        current = toward(current, step)
        break
      }
    if (current === before) return current
  }
}

function removeItems<T>(start: readonly T[], keeps: Keeps<readonly T[]>): readonly T[] {
  let current = start
  const sizes: number[] = []
  for (let size = current.length; size > 0; size >>= 1)
    sizes.push(...(size === 3 ? [3, 2] : [size]))
  for (const size of sizes)
    for (let i = 0; i < current.length;) {
      const candidate = [...current.slice(0, i), ...current.slice(i + size)]
      if (keeps(candidate)) current = candidate
      else i += size
    }
  return current
}

function shrinkItems<T>(
  start: readonly T[],
  item: (value: T, keeps: Keeps<T>) => T,
  keeps: Keeps<readonly T[]>,
): readonly T[] {
  let current = start
  for (let i = 0; i < current.length; i++) {
    const value = current[i]
    if (value !== undefined)
      current = current.with(
        i,
        item(value, (x) => keeps(current.with(i, x))),
      )
  }
  return current
}

function shrinkString(start: string, keeps: Keeps<string>): string {
  const whole: Keeps<readonly string[]> = (cs) => keeps(cs.join(""))
  return shrinkItems(
    removeItems(Array.from(start), whole),
    (c, keep) => (c !== "a" && keep("a") ? "a" : c),
    whole,
  ).join("")
}

function shrinkRecord(
  start: Readonly<Record<string, unknown>>,
  keeps: Keeps<unknown>,
): Readonly<Record<string, unknown>> {
  let current = start
  for (const key of Object.keys(start)) {
    const child = current[key]
    if (isRecord(child) && keeps(child)) return shrinkRecord(child, keeps)
    const { [key]: _, ...rest } = current
    if (keeps(rest)) {
      current = rest
      continue
    }
    const put = (x: unknown): Readonly<Record<string, unknown>> => ({ ...current, [key]: x })
    current = put(shrinkValue(child, (x) => keeps(put(x))))
  }
  return current
}

function shrinkValue(v: unknown, keeps: Keeps<unknown>): unknown {
  if (v === undefined || v === null) return v
  for (const absent of [undefined, null]) if (keeps(absent)) return absent
  if (typeof v === "bigint") return shrinkInteger(v, keeps)
  if (typeof v === "boolean") return v && keeps(false) ? false : v
  if (typeof v === "string") return shrinkString(v, keeps)
  if (typeof v === "number") {
    if (v === 0 || !Number.isFinite(v)) return v
    const whole = Math.trunc(v) + 0
    if (!Object.is(whole, v) && !keeps(whole)) return v
    return Number(shrinkInteger(BigInt(whole), (x) => keeps(Number(x))))
  }
  if (Array.isArray(v)) return shrinkItems(removeItems(v, keeps), shrinkValue, keeps)
  return isRecord(v) ? shrinkRecord(v, keeps) : v
}

/** The smallest value found that `fails` accepts: integers near 0, short arrays and strings,
    each field of an object. `start` fails. */
export function shrink(
  start: readonly unknown[],
  fails: Keeps<readonly unknown[]>,
): readonly unknown[] {
  let current = start
  for (let changed = true; changed;) {
    changed = false
    const next = shrinkItems(current, shrinkValue, (args) => {
      const ok = fails(args)
      changed ||= ok
      return ok
    })
    current = next
  }
  return current
}
