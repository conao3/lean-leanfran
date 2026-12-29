#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

private struct Attempt: ModelValue {
  let index: Int
  static func sample(_ run: Int, _ generator: inout Generator) -> Self { Self(index: run) }
}

@main enum ModelTesterTests {
  static func main() {
    for limit in 200...201 {
      let passed = ModelTester.checkModel(
        "boundary", [ModelInput("x", Attempt.self)],
        requires: { values in
          let attempt: Attempt = try ModelTester.argument(values[0])
          return attempt.index == 0 || attempt.index > limit
        }, spec: { _ in 1 }, host: { _ in 1 })
      precondition(passed == (limit == 200))
    }
    precondition(!ModelTester.checkModel("empty", [], host: { _ in 1 }))
    let post = Postcondition("ok", "valid", { _, _ in true })
    precondition(!ModelTester.checkModel("throws", [], ensures: [post], host: { _ in _exit(1) }))
    precondition(!ModelTester.checkModel("exit", [], spec: { _ in 1 }, host: { _ in _exit(0) }))
    for invalid in ["0", "-1", String(Int.max), String(UInt64.max)] {
      setenv("LEANFRAN_RUNS", invalid, 1)
      precondition(!ModelTester.checkModel("invalid", [], spec: { _ in 1 }, host: { _ in 1 }))
    }
  }
}
