function isPlainObject(value: unknown): value is Record<string, unknown> {
  if (typeof value !== "object" || value === null) return false
  const prototype: unknown = Object.getPrototypeOf(value)
  return prototype === null || prototype === Object.prototype
}

export function equalValues(a: unknown, b: unknown): boolean {
  if (Object.is(a, b)) return true
  if (Array.isArray(a) && Array.isArray(b)) {
    if (a.length !== b.length) return false
    for (let i = 0; i < a.length; i++) {
      if (Object.hasOwn(a, i) !== Object.hasOwn(b, i) || !equalValues(a[i], b[i])) return false
    }
    return true
  }
  if (!isPlainObject(a) || !isPlainObject(b)) return false
  const keys = Object.keys(a)
  return (
    keys.length === Object.keys(b).length &&
    keys.every((key) => Object.hasOwn(b, key) && equalValues(a[key], b[key]))
  )
}

function literal(value: unknown, ancestors: Set<object>): string {
  if (value === undefined) return "undefined"
  if (typeof value === "bigint") return `${value}n`
  if (typeof value === "number") return Object.is(value, -0) ? "-0" : String(value)
  if (value === null || typeof value === "string" || typeof value === "boolean")
    return JSON.stringify(value)
  if (!Array.isArray(value) && !isPlainObject(value))
    throw new TypeError("leanfran: commands must contain only data literals")
  if (ancestors.has(value)) throw new TypeError("leanfran: commands must be acyclic")
  ancestors.add(value)
  try {
    if (Array.isArray(value)) {
      const parts = Array.from({ length: value.length }, (_, i) =>
        Object.hasOwn(value, i) ? literal(value[i], ancestors) : "",
      )
      return `[${parts.join(", ")}${parts.at(-1) === "" ? "," : ""}]`
    }
    return `{${Object.entries(value)
      .map(
        ([key, item]) =>
          `${key === "__proto__" ? '["__proto__"]' : JSON.stringify(key)}: ${literal(item, ancestors)}`,
      )
      .join(", ")}}`
  } finally {
    ancestors.delete(value)
  }
}

export function formatCommands(commands: readonly unknown[]): string {
  return literal(commands, new Set())
}
