import Foundation
#if os(Linux)
  import Glibc
#else
  import Darwin
#endif

extension StaleError: CustomStringConvertible { public var description: String { message } }

func contentHash(_ name: String, _ uses: [String], _ source: String) -> String {
  sha256(([name] + uses + [source]).map { "\($0.utf8.count):\($0)" }.joined())
}

private func parentDir(_ path: String) -> String {
  var s = path
  while s.count > 1 && s.hasSuffix("/") { s.removeLast() }
  guard let slash = s.lastIndex(of: "/") else { return "." }
  return slash == s.startIndex ? "/" : String(s[..<slash])
}

private func joinPath(_ dir: String, _ rel: String) -> String {
  dir == "/" ? "/" + rel : dir + "/" + rel
}

public enum Leanfran {
  // A declaration is inert. Swift globals can be lazy or never initialized.
  @discardableResult public static func lean(_ name: String, uses: [String] = [], _ source: String)
    -> String
  {
    contentHash(name, uses, source)
  }

  // The compiler stores this result in a thread-safe static let per block.
  // A build with the compilation condition LEANFRAN_NO_FRESHNESS leaves the check out.
  public static func ensureFresh(block: String, expectedHash: String, sourceFile: (String, String))
    throws
  {
    #if !LEANFRAN_NO_FRESHNESS
      try checkFresh(block: block, expectedHash: expectedHash, sourceFile: sourceFile)
    #endif
  }

  private static func checkFresh(block: String, expectedHash: String, sourceFile: (String, String))
    throws
  {
    let dir = parentDir(parentDir(sourceFile.0))
    let file = joinPath(dir, sourceFile.1)
    let name = String(block.split(separator: "/").last ?? "")
    if access(file, F_OK) != 0 && errno == ENOENT {
      return
    }
    if let blocks = try? LiteralBlock.readPath(file, file: file),
      let found = blocks.first(where: { $0.name == name }), found.hash == expectedHash
    {
      return
    }
    let command = "leanfran --lang swift sync"
    let autoSync = getenv("LEANFRAN_AUTO_SYNC").map { String(cString: $0) }
    guard autoSync == "1" else {
      throw StaleError(
        "leanfran: the Lean block \(block) is out of date; run '\(command)'")
    }
    var env = ProcessInfo.processInfo.environment
    let process = Process()
    process.executableURL = URL(fileURLWithPath: "/usr/bin/env")
    process.arguments = [
      env["LEANFRAN_CLI"] ?? "leanfran", "--lang", "swift", "sync", "--dir", dir,
    ]
    env["LEANFRAN_SYNC_MODELS"] = "0"
    env["LEANFRAN_AUTO_SYNC"] = "0"
    process.environment = env
    process.standardOutput = FileHandle.standardError
    do { try process.run() } catch {
      throw StaleError("leanfran: \(command) --dir \(dir) failed (\(error))")
    }
    process.waitUntilExit()
    if process.terminationStatus != 0 {
      throw StaleError(
        "leanfran: \(command) --dir \(dir) failed (exit \(process.terminationStatus))")
    }
    FileHandle.standardError.write(
      Data(
        "leanfran: regenerated the Lean block \(block); the generated code takes effect when the program is built again\n"
          .utf8))
  }
}
