import { describe, expect, test } from "vite-plus/test"
import * as L from "../src/runtime/index.ts"
import * as S from "../src/schema/index.ts"

const FULL =
  "^([0-9]|[1-9][0-9]|[1-9][0-9]{2}|[1-9][0-9]{3}|[1-9][0-9]{4}|[1-9][0-9]{5}|[1-9][0-9]{6}|[1-9][0-9]{7}|[1-9][0-9]{8}|[1-9][0-9]{9}|[1-9][0-9]{10}|[1-9][0-9]{11}|[1-9][0-9]{12}|[1-9][0-9]{13}|[1-9][0-9]{14}|[1-9][0-9]{15}|[1-9][0-9]{16}|[1-9][0-9]{17}|[1-9][0-9]{18}|1([0-7][0-9]{18}|8([0-3][0-9]{17}|4([0-3][0-9]{16}|4([0-5][0-9]{15}|6([0-6][0-9]{14}|7([0-3][0-9]{13}|4([0-3][0-9]{12}|40([0-6][0-9]{10}|7([0-2][0-9]{9}|3([0-6][0-9]{8}|70([0-8][0-9]{6}|9([0-4][0-9]{5}|5([0-4][0-9]{4}|5(0[0-9]{3}|1([0-5][0-9]{2}|6(0[0-9]|1[0-5])))))))))))))))))$"

function bounded<T>(base: L.TypeDesc<T>, bounds: L.SchemaBounds): L.TypeDesc<T> {
  return L.typeDesc<T>({
    kind: "subtype",
    name: "Bounded",
    base,
    invariant: { field: "h", prop: "true", args: [0], decide: () => true },
    bounds,
  })
}

function pattern(desc: L.TypeDesc): unknown {
  return S.schema(desc)["~standard"].jsonSchema.output({ target: "draft-2020-12" })
}

describe("the JSON Schema and the decoder of an integer agree", () => {
  test("a UInt64 is a decimal string of the range of the type and of its bounds", () => {
    expect(pattern(L.uintDesc(64))).toMatchObject({ type: "string", pattern: FULL })
    expect(pattern(L.usizeDesc)).toMatchObject({ type: "string", pattern: FULL })
    expect(pattern(bounded(L.uintDesc(64), { maximum: 1250, exclusiveMinimum: 7 }))).toMatchObject({
      pattern: "^([8-9]|[1-9][0-9]|[1-9][0-9]{2}|1([0-1][0-9]{2}|2([0-4][0-9]|50)))$",
    })
    const large = pattern(bounded(L.uintDesc(64), { maximum: 9007199254740993n }))
    const re = new RegExp(String((large as { pattern: string }).pattern), "u")
    expect([re.test("9007199254740993"), re.test("9007199254740994"), re.test("0")]).toEqual([
      true,
      false,
      true,
    ])
    expect(pattern(bounded(L.uintDesc(64), { exclusiveMaximum: 0 }))).toMatchObject({
      pattern: "x^",
    })
  })
  test("the bounds of a type stay when a condition is looser", () => {
    expect(pattern(bounded(L.uintDesc(8), { maximum: 300, minimum: -5 }))).toMatchObject({
      minimum: 0,
      maximum: 255,
    })
  })
  const values = (desc: L.TypeDesc, text: string): unknown => {
    try {
      return S.parse(S.schema(desc), text)
    } catch {
      return "rejected"
    }
  }
  test.each([
    ['"18446744073709551615"', 18446744073709551615n],
    ['"18446744073709551616"', "rejected"],
    ['"007"', "rejected"],
    ['"1_000"', "rejected"],
    ['"-0"', "rejected"],
    ['"+1"', "rejected"],
    ["7", "rejected"],
    ["18446744073709551615", "rejected"],
  ])("UInt64 %s", (text, want) => {
    expect(values(L.uintDesc(64), text)).toBe(want)
    const json: unknown = JSON.parse(text)
    expect(typeof json === "string" && new RegExp(FULL, "u").test(json)).toBe(want !== "rejected")
  })
  test.each([
    ["1.0", 1n],
    ["1e2", 100n],
    ["-0", 0n],
    ["10e-1", 1n],
    ["1.5", "rejected"],
    ["123456789012345678901.0", 123456789012345678901n],
    ["1e20", 100000000000000000000n],
  ])("Nat %s", (text, want) => {
    expect(values(L.natDesc, text)).toBe(want)
  })
  test.each([
    ["1.0", 1],
    ["1e2", 100],
    ["2.55e2", 255],
    ["2.56e2", "rejected"],
  ])("UInt8 %s", (text, want) => {
    expect(values(L.uintDesc(8), text)).toBe(want)
  })
  test("a UInt64 that is not JSON text is a bigint or a decimal", () => {
    expect(S.schema(L.uintDesc(64))["~standard"].validate(5n)).toEqual({ value: 5n })
    expect(S.fromJSON(S.schema(L.uintDesc(64)), "5")).toBe(5n)
  })
})
