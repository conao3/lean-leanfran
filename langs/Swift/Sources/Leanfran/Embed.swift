import Foundation

extension StaleError: CustomStringConvertible { public var description: String { message } }

func contentHash(_ name: String, _ uses: [String], _ source: String) -> String {
  sha256(([name] + uses + [source]).map { "\($0.utf8.count):\($0)" }.joined())
}

public enum Leanfran {
  // A declaration is inert. Swift globals can be lazy or never initialized.
  @discardableResult public static func lean(_ name: String, uses: [String] = [], _ source: String)
    -> String
  {
    contentHash(name, uses, source)
  }

  // The compiler stores this result in a thread-safe static let per block.
  public static func ensureFresh(block: String, expectedHash: String, sourceFile: (String, String))
    throws
  {
    let dir = URL(fileURLWithPath: sourceFile.0).deletingLastPathComponent()
      .deletingLastPathComponent()
    let file = dir.appendingPathComponent(sourceFile.1)
    let name = String(block.split(separator: "/").last ?? "")
    if let blocks = try? LiteralBlock.read(file, file: file.path),
      let found = blocks.first(where: { $0.name == name }), found.hash == expectedHash
    {
      return
    }
    var env = ProcessInfo.processInfo.environment
    let command = "leanfran --lang swift sync"
    guard env["LEANFRAN_AUTO_SYNC"] == "1" else {
      throw StaleError(
        "leanfran: the Lean block \(block) is out of date; run '\(command)'")
    }
    let process = Process()
    process.executableURL = URL(fileURLWithPath: "/usr/bin/env")
    process.arguments = [
      env["LEANFRAN_CLI"] ?? "leanfran", "--lang", "swift", "sync", "--dir", dir.path,
    ]
    env["LEANFRAN_SYNC_MODELS"] = "0"
    env["LEANFRAN_AUTO_SYNC"] = "0"
    process.environment = env
    process.standardOutput = FileHandle.standardError
    do { try process.run() } catch {
      throw StaleError("leanfran: \(command) --dir \(dir.path) failed (\(error))")
    }
    process.waitUntilExit()
    if process.terminationStatus != 0 {
      throw StaleError(
        "leanfran: \(command) --dir \(dir.path) failed (exit \(process.terminationStatus))")
    }
  }
}
