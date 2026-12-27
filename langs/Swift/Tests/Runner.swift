import Dispatch
import Foundation
import Leanfran

#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

func call(_ name: String, _ args: LeanVal...) -> LeanVal {
  methods[name]!(args)
}

func differential() throws {
  for i: UInt64 in [0, 1, 17, 100] {
    let n = LeanVal(i)
    let counts = ["self", "mutualCount", "cps", "chain", "joined"].map { call($0, n).scalar }
    print((counts[0], (counts[1], (counts[2], (counts[3], counts[4])))))
    print(call("base", n).scalar)
    do { print("ok", try RT.unwrap(call("effect", n)).scalar) } catch let e as LeanException {
      print("error", e.payload.scalar)
    }
  }
  for s in ["-18446744073709551619", "-7", "0", "7", "18446744073709551619"] {
    for y in ["-3", "0", "3"] {
      let results = ["trunc", "rem", "euclid", "modulus"].map {
        call($0, RT.integer(s), RT.integer(y)).signed
      }
      print("(\(results[0]), (\(results[1]), (\(results[2]), \(results[3]))))")
    }
    print(call("big", RT.nat(String(s.filter { $0 != "-" }))).natural)
  }
  print(
    "(\(call("signed",LeanVal(UInt64(Int64.max))).signed), \(call("unsigned",LeanVal(.max)).scalar))"
  )
  let small = call(
    "rounded", LeanVal(UInt64(Float(16_777_216).bitPattern)), LeanVal(UInt64(Float(1).bitPattern)))
  let large = call("doubles", LeanVal(Double(16_777_216).bitPattern), LeanVal(Double(1).bitPattern))
  print((small.scalar, large.scalar))
  print(call("triple", LeanVal(4_294_967_295)).scalar)
  print(call("mix", LeanVal(123), LeanVal(.max)).scalar)
  print(call("atByte", RT.string("猫🍎"), LeanVal(3)).scalar)
  for s in ["", "猫🍎", "abcdefgh", call("literal").text] {
    print(call("stringHash", RT.string(s)).scalar)
  }
  print("#\(call("literal").obj!.utf8)")
  print("#\(call("grow",LeanVal(5),RT.ctor(0,[])).obj!.fields.map(\.scalar))")
  print("#\(call("growBytes",LeanVal(5),RT.bytes([])).obj!.bytes)")
  print(call("repeatChar", LeanVal(5), RT.string("a")).text)
  var xs = call("reverse", call("buildList", LeanVal(5), LeanVal()), LeanVal())
  var values: [UInt64] = []
  while let o = xs.obj {
    values.append(o.fields[0].scalar)
    xs = o.fields[1]
  }
  print(values)
  for name in [
    "int8Words", "int16Words", "int32Words", "int64Words", "isizeWords", "uint8Words",
    "uint16Words",
    "uint32Words", "uint64Words", "usizeWords", "natBits", "floatBits", "arrays",
    "strings", "recent", "casts",
  ] {
    print(call(name, LeanVal(0)).text)
  }
  print([0, 1, 2_147_483_648, 4_294_967_295].map { call("double", LeanVal($0)).scalar })
  let integers = [
    "-1267650600228229401496703205383", "-18446744073709551616", "-18446744073709551615",
    "-9223372036854775808", "-4294967296", "-256", "-255", "-12", "-3", "-2", "-1", "0", "1", "2",
    "3", "12", "255", "256", "4294967296", "9223372036854775807", "18446744073709551615",
    "18446744073709551616", "1267650600228229401496703205381",
  ].map(RT.integer)
  for x in integers {
    print(
      integers.map { y in
        [RT.lean_int_land, RT.lean_int_lor, RT.lean_int_xor].map { $0([x, y]).signed }
          .joined(separator: " ")
      }.joined(separator: " "))
    print(
      [0, 1, 2, 3, 63, 64, 65].map { RT.lean_int_pow([x, LeanVal($0)]).signed }.joined(
        separator: " "))
  }
  let array = RT.ctor(0, [LeanVal(4), LeanVal(5), LeanVal(6)])
  let items = (
    RT.lean_array_uget_borrowed([array, LeanVal(1)]).scalar,
    RT.lean_array_uget([array, LeanVal(2)]).scalar
  )
  let minusOne = RT.lean_int64_to_int([LeanVal(.max)]).signed
  print("(\(RT.lean_array_sz([array]).scalar), (\(items.0), (\(items.1), \(minusOne))))")
  let dir = "test-out/io-diff"
  let fm = FileManager.default
  _ = chmod("\(dir)/ro.txt", 0o644)
  try? fm.removeItem(atPath: dir)
  try fm.createDirectory(atPath: dir, withIntermediateDirectories: true)
  try Data("ro".utf8).write(to: URL(fileURLWithPath: "\(dir)/ro.txt"))
  _ = chmod("\(dir)/ro.txt", 0o444)
  print(call("ioVectors", RT.string(dir), LeanVal(geteuid() != 0 ? 1 : 0)).text)
  _ = chmod("\(dir)/ro.txt", 0o644)
  try? fm.removeItem(atPath: dir)
}

func concurrency(_ i: Int) {
  let n = UInt64(i + 2000)
  precondition(call("cps", LeanVal(n)).scalar == n)
  precondition(call("chain", LeanVal(n)).scalar == 3 * n)
  precondition(call("literal").obj!.rc == 0)
}

func depth() {
  let n = LeanVal(100000)
  for (name, expected) in ["self": 100000, "mutualCount": 250000, "cps": 100000, "chain": 300000] {
    precondition(call(name, n).scalar == UInt64(expected))
  }
  let list = call("buildList", n, LeanVal())
  RT.dec(list)
  precondition(list.obj!.fields.isEmpty)
  let constant = RT.persistent(call("buildList", n, LeanVal()))
  var rest = constant
  while let node = rest.obj {
    precondition(node.rc == 0)
    rest = node.fields[1]
  }
  DispatchQueue.concurrentPerform(iterations: 12, execute: concurrency)
  let group = DispatchGroup()
  for i in 0..<12 { DispatchQueue.global().async(group: group) { concurrency(i) } }
  group.wait()
}

func complexity() {
  precondition(MemoryLayout<LeanVal>.size == 16)
  let n = LeanVal(100000)
  for (name, initial) in [
    ("grow", RT.ctor(0, [])), ("growBytes", RT.bytes([])), ("repeatChar", RT.string("")),
  ] {
    let result = call(name, n, initial)
    precondition(result.obj === initial.obj)
    let copy = call(name, n, RT.inc(result))
    precondition(copy.obj !== result.obj)
    let size: (LeanVal) -> Int = { x in
      let o = x.obj!
      return o.fields.count + o.bytes.count + o.utf8.count / 3
    }
    precondition(size(result) == 100000 && size(copy) == 200000)
    RT.dec(result)
    RT.dec(copy)
  }
  // One copy for the shared prefix, then every push reuses its owner.
  let prefix = RT.ctor(0, [RT.string("shared")])
  var owned = RT.lean_array_push([RT.inc(prefix), LeanVal()])
  let owner = owned.obj
  for _ in 0..<100_000 {
    owned = RT.lean_array_push([owned, LeanVal()])
    precondition(owned.obj === owner)
  }
  RT.dec(owned)
  precondition(prefix.obj!.fields[0].obj!.rc == 1)
  RT.dec(prefix)
  let cell = RT.ctor(1, [RT.string("test")])
  let updated = RT.reuse(RT.reset(cell, 1), 2, [LeanVal(3)])
  precondition(updated.obj === cell.obj && RT.tag(updated) == 2)
  let other = RT.reuse(RT.reset(RT.inc(updated), 1), 4, [])
  precondition(other.obj !== updated.obj && RT.tag(updated) == 2)
}

@main enum Runner {
  static func main() throws {
    switch CommandLine.arguments[1] {
    case "diff": try differential()
    case "depth": depth()
    case "complexity": complexity()
    default: fatalError()
    }
  }
}
