import Foundation
@_spi(Embed) import Leanfran

func fail(_ code: Int32, _ message: String) -> Never {
  FileHandle.standardError.write(Data((message + "\n").utf8))
  exit(code)
}
let args = Array(CommandLine.arguments.dropFirst())
let version = LeanfranVersion.version
let usage = "usage: leanfran-swift <command>"
let install = "install leanfran \(version) and the matching Swift package"
guard let command = args.first else { fail(252, usage) }
switch command {
case "--version": print(version); exit(0)
case "-h", "--help": print(usage); exit(0)
case "sync", "check", "status":
  fail(
    255,
    "leanfran: the leanfran compiler that ran this module tool is older than leanfran-swift \(version); \(install)"
  )
case "scan", "translate": break
default: fail(252, "leanfran: unknown command '\(command)'")
}
if args.count == 2 && ["-h", "--help"].contains(args[1]) {
  print("usage: leanfran-swift \(command)"); exit(0)
}
for (key, label, expected) in [
  ("VERSION", "release", version), ("GENERATOR_VERSION", "generator", LeanfranVersion.generator),
  ("LEAN_VERSION", "Lean", LeanfranVersion.lean),
] {
  guard let actual = ProcessInfo.processInfo.environment["LEANFRAN_" + key] else {
    fail(255, "leanfran: run leanfran --lang swift sync, check or status in the Swift project")
  }
  if actual != expected {
    fail(255, "leanfran: compiler \(label) version \"\(actual)\", expected \(expected); \(install)")
  }
}
if args.count > 1 { fail(252, "leanfran: unknown option '\(args[1])' for \(command)") }
let input: Any
do {
  input = try JSONSerialization.jsonObject(
    with: FileHandle.standardInput.readDataToEndOfFile(), options: .fragmentsAllowed)
} catch { fail(252, "leanfran: the input of \(command) is not JSON: \(error)") }
guard let request = input as? Object, let path = request["root"] as? String else {
  fail(252, "leanfran: the input of \(command) must be an object with the string \"root\"")
}
let root = URL(fileURLWithPath: path, isDirectory: true).resolvingSymlinksInPath()
  .standardizedFileURL
var directory: ObjCBool = false
guard FileManager.default.fileExists(atPath: root.path, isDirectory: &directory),
  directory.boolValue
else {
  fail(254, "leanfran: not a directory: \(path)")
}
do {
  let result: Object =
    command == "scan"
    ? try scan(root: root, config: request["config"] as? Object ?? [:])
    : try translate(root: root, request: request)
  FileHandle.standardOutput.write(
    try JSONSerialization.data(withJSONObject: result, options: .sortedKeys))
} catch let error as SourceError { fail(254, error.description) } catch {
  fail(254, "leanfran: \(error)")
}
