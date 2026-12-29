import { closeSync, openSync } from "node:fs"
import { isatty } from "node:tty"
import { afterEach, describe, expect, test, vi } from "vite-plus/test"
import * as L from "../src/runtime/index.ts"
import { ByteArray, jsonSchemaOf, parse, stringify } from "../src/schema/index.ts"

const nodePlatform = L.getPlatform()

afterEach(() => {
  vi.restoreAllMocks()
  L.setPlatform(nodePlatform)
})

describe("signed fixed-width ints", () => {
  test("Int8 is the unsigned bit pattern", () => {
    expect(L.lean_int8_of_int(-5n)).toBe(251)
    expect(L.lean_int8_to_int(251)).toBe(-5n)
    expect(L.lean_int8_to_int(L.lean_int8_add(L.lean_int8_of_int(127n), 1))).toBe(-128n)
  })

  test("Int64 normalizes an unsigned pattern read back from a packed field", () => {
    expect(L.lean_int64_dec_lt(2n ** 64n - 5n, -3n)).toBe(1)
  })
})

function add(a: L.Obj, b: L.Obj): bigint {
  return L.lean_nat_add(a, b)
}

describe("trampoline", () => {
  test("unrolls direct and apply thunks", () => {
    const clo = L.lean_closure(add, 2, [1n])
    expect(L.lean_trampoline({ tc: 2, clo, a: [2n] })).toBe(3n)
    expect(L.lean_trampoline({ tc: 1, f: add, a: [4n, 5n] })).toBe(9n)
  })
})

describe("thunks", () => {
  test("a thunk runs its closure once and keeps the result", () => {
    let runs = 0
    const t = L.lean_mk_thunk(
      L.lean_closure(
        () => {
          runs += 1
          return 7n
        },
        1,
        [],
      ),
    )
    expect(L.lean_thunk_get_own(t)).toBe(7n)
    expect(L.lean_thunk_get(t)).toBe(7n)
    expect(runs).toBe(1)
    expect(L.lean_thunk_get(L.lean_thunk_pure("v"))).toBe("v")
  })

  test("a thunk that forces itself is a TypeError", () => {
    const t: L.Obj = L.lean_mk_thunk(L.lean_closure(() => L.lean_thunk_get(t), 1, []))
    expect(() => L.lean_thunk_get(t)).toThrow(TypeError)
  })
})

function streamIsTty(stream: L.Obj): L.Obj {
  return L.lean_trampoline(L.lean_apply(L.lean_ctor_get(stream, 5), [undefined]))
}

describe("reference counts", () => {
  test("an exclusive array is updated in place", () => {
    const a = L.lean_array_push(L.lean_mk_array(0n, 0), 1n)
    const b = L.lean_array_push(a, 2n)
    expect(b).toBe(a)
    expect(L.lean_array_set(b, 0n, 5n)).toBe(a)
    expect([...a]).toEqual([5n, 2n])
  })

  test("a shared array is copied and keeps its elements", () => {
    const a = L.lean_array_push(L.lean_mk_array(0n, 0), 1n)
    L.lean_inc(a)
    const b = L.lean_array_push(a, 2n)
    expect(b).not.toBe(a)
    expect([...a]).toEqual([1n])
    expect([...b]).toEqual([1n, 2n])
    expect(L.lean_array_push(a, 3n)).toBe(a)
  })

  test("copying a shared array counts the elements it now shares", () => {
    const inner = L.lean_array_push(L.lean_mk_array(0n, 0), 1n)
    const outer = L.lean_array_push(L.lean_mk_array(0n, 0), inner)
    L.lean_inc(outer)
    const copy = L.lean_array_push(outer, 0)
    expect(L.lean_is_shared(inner)).toBe(1)
    L.lean_dec(copy)
    expect(L.lean_is_shared(inner)).toBe(0)
  })

  test("a dec to zero releases the children", () => {
    const inner = L.lean_array_push(L.lean_mk_array(0n, 0), 1n)
    L.lean_inc(inner)
    const pair = L.lean_ctor(0, 2, 0, 0, inner, 0)
    expect(L.lean_is_shared(inner)).toBe(1)
    L.lean_dec(pair)
    expect(L.lean_is_shared(inner)).toBe(0)
  })

  test("reset hands back an exclusive constructor and reuse writes into it", () => {
    const c = L.lean_ctor(1, 2, 0, 0, 1n, 2n)
    const token = L.lean_reset(c, 2)
    expect(token).toBe(c)
    expect(L.lean_reuse(token, 1, 2, 0, 0, 3n, 4n)).toBe(c)
    expect(c.fields).toEqual([3n, 4n])
    L.lean_inc(c)
    expect(L.lean_reset(c, 2)).toBeNull()
  })

  test("a persistent value and a value made outside the runtime are copied", () => {
    const a = L.lean_mark_persistent(L.lean_array_push(L.lean_mk_array(0n, 0), 1n))
    expect(L.lean_array_push(a, 2n)).not.toBe(a)
    const outside = [1n]
    expect(L.lean_array_push(outside, 2n)).not.toBe(outside)
    expect(outside).toEqual([1n])
  })

  test("the parts of a persistent value are persistent", () => {
    const row = L.lean_array_push([], 1n)
    const held = L.lean_array_push([], 2n)
    const thunk = L.lean_thunk_pure(L.lean_array_push([], 3n))
    const closure = L.lean_closure((x: L.Obj) => x, 2, [held])
    L.lean_mark_persistent(L.lean_ctor(0, 2, 0, 0, [row], L.lean_ctor(0, 2, 0, 0, closure, thunk)))
    for (const part of [row, held, L.lean_thunk_get(thunk)]) {
      expect(L.lean_is_exclusive(part)).toBe(false)
      expect(L.lean_array_push(part, 9n)).not.toBe(part)
    }
    expect([Array.from(row), Array.from(held)]).toEqual([[1n], [2n]])
  })

  test("a cyclic value is marked once", () => {
    const ref = L.asRef(L.lean_st_mk_ref(0))
    const cell = L.lean_ctor(1, 1, 0, 0, ref)
    ref.value = cell
    expect(L.lean_mark_persistent(cell)).toBe(cell)
    expect(L.lean_is_exclusive(cell)).toBe(false)
  })

  test("lazy evaluates once, and again after an exception", () => {
    let runs = 0
    const constant = L.lazy(() => {
      runs++
      if (runs === 1) throw new Error("first")
      return L.lean_array_push([], 1n)
    })
    expect(constant).toThrow("first")
    const a = constant()
    expect(constant()).toBe(a)
    expect(runs).toBe(2)
    expect(L.lean_array_push(a, 2n)).not.toBe(a)
    expect(Array.from(constant())).toEqual([1n])
  })

  test("an exclusive ByteArray grows in place", () => {
    let b: L.Obj = L.lean_mk_empty_byte_array(0n)
    for (let i = 0; i < 100; i++) b = L.lean_byte_array_push(b, i)
    const before = L.asBytes(b).buffer
    b = L.lean_byte_array_push(b, 100)
    expect(L.asBytes(b).buffer).toBe(before)
    expect(Array.from(L.asBytes(b)).slice(-3)).toEqual([98, 99, 100])
  })
})

test("UTF-8 extraction preserves an initial BOM at a byte boundary", () => {
  expect(L.lean_string_utf8_extract("a\uFEFFb", 1n, 5n)).toBe("\uFEFFb")
})

test("ByteArray copies typed buffers and validates JSON bytes before conversion", () => {
  const bytes = Uint8Array.of(0, 255)
  const lean = L.toLean(ByteArray.desc, bytes, "data")
  bytes[0] = 99
  const result = L.toTs(ByteArray.desc, lean)
  expect(result).toEqual(Uint8Array.of(0, 255))
  expect(result).not.toBe(lean)
  expect(stringify(ByteArray, result)).toBe("[0,255]")
  expect(parse(ByteArray, "[0,255]")).toEqual(result)
  for (const bad of ["[-1]", "[256]", "[3.5]", '["1"]', "[null]"]) {
    expect(() => parse(ByteArray, bad)).toThrow()
  }
  expect(jsonSchemaOf(ByteArray.desc, "draft-2020-12")).toMatchObject({
    type: "array",
    items: { type: "integer", minimum: 0, maximum: 255 },
  })
})

describe("platform", () => {
  test("short writes resume at the first unwritten byte and stop on zero progress", () => {
    const fs = process.getBuiltinModule("node:fs")
    const write = vi.spyOn(fs, "writeSync").mockReturnValueOnce(2).mockReturnValueOnce(1)
    const data = Uint8Array.of(4, 5, 6)
    nodePlatform.writeFd(9999, data)
    expect(write).toHaveBeenNthCalledWith(1, 9999, data, 0, 3)
    expect(write).toHaveBeenNthCalledWith(2, 9999, data, 2, 1)
    write.mockReturnValueOnce(0)
    expect(() => nodePlatform.writeFd(9999, data)).toThrow("no progress")
  })

  test("EAGAIN becomes IO.Error.resourceExhausted", () => {
    const fs = process.getBuiltinModule("node:fs")
    vi.spyOn(fs, "readSync").mockImplementationOnce(() => {
      throw Object.assign(new Error("try again"), { code: "EAGAIN", errno: -11 })
    })
    const res = L.lean_io_prim_handle_read({ fd: 9999 }, 1n)
    expect(L.lean_io_result_is_ok(res)).toBe(false)
    expect(L.lean_tag(L.lean_io_result_get_error(res))).toBe(14)
  })

  test("console streams retain separate partial characters across flush", () => {
    const out = vi.spyOn(console, "log").mockImplementation(() => {})
    const err = vi.spyOn(console, "error").mockImplementation(() => {})
    L.setPlatform(L.browserPlatform)
    const bytes = L.encodeUtf8("\uFEFF😀")
    L.browserPlatform.writeStdout(bytes.subarray(0, 4))
    L.browserPlatform.writeStderr(bytes.subarray(0, 1))
    L.lean_trampoline(L.lean_apply(L.lean_ctor_get(L.lean_get_stdout(), 0), [undefined]))
    expect(out).toHaveBeenCalledWith("\uFEFF")
    expect(err).not.toHaveBeenCalled()
    L.browserPlatform.writeStderr(bytes.subarray(1))
    L.browserPlatform.writeStdout(bytes.subarray(4))
    L.browserPlatform.writeStdout("\n")
    L.browserPlatform.writeStderr("\n")
    expect(out).toHaveBeenLastCalledWith("😀")
    expect(err).toHaveBeenCalledWith("\uFEFF😀")
  })

  test("OS operations return IO.Error.unsupportedOperation without Node", () => {
    L.setPlatform(L.browserPlatform)
    const res = L.lean_io_prim_handle_mk("input.txt", 0)
    expect(L.lean_io_result_is_ok(res)).toBe(false)
    const err = L.lean_io_result_get_error(res)
    expect(L.lean_tag(err)).toBe(4)
    expect(L.lean_io_error_to_string(err)).toBe(
      "unsupported operation (error code: 0, opening a file is not supported on browser)",
    )
  })

  test("the std streams and handles ask the platform about their own fd", () => {
    L.setPlatform({ ...L.browserPlatform, isTty: (fd) => fd === 1 })
    expect(streamIsTty(L.lean_get_stdin())).toBe(0)
    expect(streamIsTty(L.lean_get_stdout())).toBe(1)
    expect(streamIsTty(L.lean_get_stderr())).toBe(0)
    expect(L.lean_io_prim_handle_is_tty({ fd: 1 })).toBe(1)
    expect(L.lean_io_prim_handle_is_tty({ fd: 2 })).toBe(0)
    L.setPlatform({ ...L.browserPlatform, isTty: (fd) => fd === 2 })
    expect(streamIsTty(L.lean_get_stdout())).toBe(0)
    expect(streamIsTty(L.lean_get_stderr())).toBe(1)
  })

  test("the Node platform answers isatty for each fd", () => {
    for (const fd of [0, 1, 2]) expect(nodePlatform.isTty(fd)).toBe(isatty(fd))
    const fd = openSync("package.json", "r")
    try {
      expect(nodePlatform.isTty(fd)).toBe(false)
    } finally {
      closeSync(fd)
    }
    expect(nodePlatform.isTty(9999)).toBe(false)
  })
})

describe("models", () => {
  test("a model whose validate returns a Promise is a TypeError", () => {
    const struct = L.typeDesc({
      kind: "struct",
      name: "M",
      trivial: 0,
      variant: {
        name: "mk",
        cidx: 0,
        size: 1,
        usize: 0,
        ssize: 0,
        positional: false,
        fields: [
          {
            key: "n",
            desc: L.natDesc,
            slot: "obj",
            at: 0,
            omitNone: false,
            flat: false,
            bounds: {},
          },
        ],
        invariants: [],
      },
    })
    L.blockRegistry().models.set("test:Async", {
      "~standard": { version: 1, vendor: "test", validate: async (value: unknown) => ({ value }) },
    })
    expect(() => L.toLean(L.modelDesc("test:Async", "Async", struct), { n: 1 }, "m")).toThrow(
      "the model's ~standard.validate returned a Promise",
    )
    expect(() => L.toLean(L.modelDesc("test:Missing", "Missing", struct), { n: 1 }, "m")).toThrow(
      "the model Missing (test:Missing) is not registered",
    )
  })
})

describe("UTF-8 string extract and scan memoization", () => {
  test("extract enforces UTF-8 character boundary rules and handles large offsets", () => {
    expect(L.lean_string_utf8_extract("aéb", 0n, 2n)).toBe("aéb")
    expect(L.lean_string_utf8_extract("aéb", 1n, 2n)).toBe("éb")
    expect(L.lean_string_utf8_extract("aéb", 2n, 3n)).toBe("")
    expect(L.lean_string_utf8_extract("aéb", 2n, 4n)).toBe("")
    expect(L.lean_string_utf8_extract("aéb", 3n, 2n)).toBe("")
    expect(L.lean_string_utf8_extract("aéb", 1n, 2n ** 100n)).toBe("éb")
    expect(L.lean_string_utf8_extract("aéb", 2n ** 100n, 2n ** 100n + 1n)).toBe("")
    expect(L.lean_string_utf8_prev("aéb", 2n ** 100n)).toBe(2n ** 100n - 1n)
  })

  test("scanning a large multibyte string runs in linear time via cached UTF-8 views", () => {
    const big = "aé日本".repeat(7500)
    const start = performance.now()
    let pos = 0n
    let count = 0
    while (L.lean_string_utf8_at_end(big, pos) === 0) {
      L.lean_string_utf8_get(big, pos)
      pos = L.lean_string_utf8_next(big, pos)
      count++
    }
    expect(count).toBe(30000)
    expect(performance.now() - start).toBeLessThan(1000)
  })
})
