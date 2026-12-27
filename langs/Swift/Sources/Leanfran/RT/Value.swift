// Mutable objects belong to one invocation. Only persistent graphs cross calls.
// ARC keeps borrowed references alive, while Lean's RC decides when to reuse storage.
public struct LeanVal: Sendable {
  public fileprivate(set) var obj: LeanObj?
  public let scalar: UInt64
  public init(_ bits: UInt64 = 0) {
    obj = nil
    scalar = bits
  }
  init(_ object: LeanObj) {
    obj = object
    scalar = 0
  }
  public var text: String { String(decoding: obj!.utf8, as: UTF8.self) }
}

public final class LeanObj: @unchecked Sendable {
  public internal(set) var rc = 1
  public var tag: UInt64 = 0
  public var fields: [LeanVal] = []
  public var scalars: [Int: LeanVal] = [:]
  public internal(set) var utf8: [UInt8] = []
  public internal(set) var bytes: [UInt8] = []
  var integer: LeanInt?
  var resource: AnyObject?
  var target: Entry?
  var arity = 0

  // A persistent list can lose its last ARC owner without a Lean dec.
  // Detach only uniquely held nodes, leaving shared subtrees untouched.
  deinit {
    var pending = fields
    fields = []
    while var child = pending.popLast() {
      if isKnownUniquelyReferenced(&child.obj), let node = child.obj {
        pending += node.fields
        node.fields = []
      }
    }
  }
}

public typealias Entry = @Sendable ([LeanVal]) -> TailCall
public enum TailCall: @unchecked Sendable {
  case value(LeanVal)
  case next(Entry, [LeanVal], [LeanVal])
}

public struct LeanException: Error {
  public let payload: LeanVal
}

public enum RT {
  public static func tag(_ x: LeanVal) -> UInt64 { x.obj?.tag ?? x.scalar }
  public static func lean_obj_tag_nat(_ a: [LeanVal]) -> LeanVal { LeanVal(tag(a[0])) }
  public static func shared(_ x: LeanVal) -> LeanVal { LeanVal(x.obj?.rc == 1 ? 0 : 1) }

  @discardableResult public static func inc(_ x: LeanVal, _ n: Int = 1) -> LeanVal {
    if let o = x.obj, o.rc != 0 { o.rc += n }
    return x
  }

  public static func dec(_ x: LeanVal, _ n: Int = 1) {
    guard let root = x.obj, root.rc != 0 else { return }
    root.rc -= n
    guard root.rc == 0 else { return }
    var stack = [root]
    while let o = stack.popLast() {
      for child in o.fields {
        if let c = child.obj, c.rc != 0 {
          c.rc -= 1
          if c.rc == 0 { stack.append(c) }
        }
      }
      o.fields.removeAll()
      o.resource = nil
    }
  }

  public static func persistent(_ x: LeanVal) -> LeanVal {
    var todo = [x]
    while let v = todo.popLast() {
      guard let o = v.obj, o.rc != 0 else { continue }
      o.rc = 0
      todo += o.fields
    }
    return x
  }

  public static func ctor(_ tag: UInt64, _ fields: [LeanVal]) -> LeanVal {
    reuse(LeanVal(), tag, fields)
  }

  public static func reset(_ x: LeanVal, _ n: Int) -> LeanVal {
    guard let o = x.obj, o.rc == 1 else {
      dec(x)
      return LeanVal()
    }
    for field in o.fields.prefix(n) { dec(field) }
    o.fields.removeAll()
    return x
  }

  public static func reuse(_ x: LeanVal, _ tag: UInt64, _ fields: [LeanVal]) -> LeanVal {
    let o = x.obj?.rc == 1 ? x.obj! : LeanObj()
    o.fields = fields
    o.tag = tag
    o.scalars.removeAll()
    return LeanVal(o)
  }

  public static func closure(_ target: @escaping Entry, _ arity: Int, _ captured: [LeanVal])
    -> LeanVal
  {
    let f = ctor(0, captured)
    f.obj!.target = target
    f.obj!.arity = arity
    return f
  }

  public static func run(_ initial: TailCall) -> LeanVal {
    var step = initial
    var pending: [LeanVal] = []
    while true {
      switch step {
      case .value(let result):
        for x in pending { dec(x) }
        return result
      case .next(let entry, let args, let borrowed):
        pending += borrowed
        step = entry(args)
      }
    }
  }

  public static func tailApply(_ fn: LeanVal, _ args: [LeanVal]) -> TailCall {
    var f = fn
    var rest = args
    while true {
      let o = f.obj!
      let all = o.fields.map { inc($0) } + rest
      dec(f)
      if all.count < o.arity { return .value(closure(o.target!, o.arity, all)) }
      let step = TailCall.next(o.target!, Array(all.prefix(o.arity)), [])
      if all.count == o.arity { return step }
      f = run(step)
      rest = Array(all.dropFirst(o.arity))
    }
  }

  public static func apply(_ f: LeanVal, _ args: [LeanVal]) -> LeanVal { run(tailApply(f, args)) }

  // ST.Out is already the answer. Only EST.Out carries a result tag.
  public static func unwrap(_ result: LeanVal) throws -> LeanVal {
    let payload = inc(result.obj!.fields[0])
    defer { dec(result) }
    if tag(result) != 0 { throw LeanException(payload: payload) }
    return payload
  }

  public static func lean_sorry(_ a: [LeanVal]) -> LeanVal { fatalError("executed 'sorry'") }
}

extension RT {
  public static func lean_panic_fn(_ a: [LeanVal]) -> LeanVal {
    fatalError("panic: " + a.last!.text)
  }
  public static func lean_panic_fn_borrowed(_ a: [LeanVal]) -> LeanVal {
    lean_panic_fn(a)
  }
}
