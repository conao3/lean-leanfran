import Foundation
@_spi(Embed) import Leanfran

typealias Object = [String: Any]

private func module(_ id: String) -> String {
  // Hex encoding keeps arbitrary directory names out of Lean import syntax.
  let components = id.split(separator: "/").map { part in
    "B" + part.utf8.map { String(format: "%02x", $0) }.joined()
  }
  return "LeanSwiftEmbed." + components.joined(separator: ".")
}

func sources(_ root: URL, _ paths: [String]) throws -> [String] {
  let fs = FileManager.default
  var files = Set<String>()
  func visit(_ dir: URL, _ prefix: String) throws {
    for url in try fs.contentsOfDirectory(
      at: dir, includingPropertiesForKeys: [.isDirectoryKey, .isSymbolicLinkKey],
      options: .skipsHiddenFiles)
    {
      let name = url.lastPathComponent
      if ["node_modules", "vendor", "_Lean", "target"].contains(name) { continue }
      let values = try url.resourceValues(forKeys: [.isDirectoryKey, .isSymbolicLinkKey])
      if values.isSymbolicLink == true { continue }
      let rel = prefix.isEmpty ? name : "\(prefix)/\(name)"
      if values.isDirectory == true {
        try visit(url, rel)
      } else if url.pathExtension == "swift" {
        files.insert(rel)
      }
    }
  }
  for path in paths {
    let dir = root.appendingPathComponent(path).standardizedFileURL
    guard dir.path == root.path || dir.path.hasPrefix(root.path + "/") else {
      throw SourceError("leanfran: invalid path \(path)")
    }
    let prefix = dir.path == root.path ? "" : String(dir.path.dropFirst(root.path.count + 1))
    try visit(dir, prefix)
  }
  return files.sorted()
}

func scan(root: URL, config: Object) throws -> Object {
  let paths = config["paths"] as? [String] ?? ["."]
  var blocks = [Object]()
  var models = Models()
  var outputs = Set<String>()
  var ids = Set<String>()
  var refs = [(String, String)]()
  for file in try sources(root, paths) {
    try models.read(SourceToken.read(root.appendingPathComponent(file), file: file), file: file)
    let components = file.split(separator: "/").dropLast().map(String.init)
    let prefix = components.isEmpty ? "" : components.joined(separator: "/") + "/"
    for b in try LiteralBlock.read(root.appendingPathComponent(file), file: file) {
      let pos = b.map[0]
      let whereAt = "\(file):\(pos[1]):\(pos[2]): error: "
      let id = prefix + b.name
      let stem = b.name.split(separator: "_").map { $0.prefix(1).uppercased() + $0.dropFirst() }
        .joined()
      let output = prefix + "_Lean/" + stem + ".swift"
      guard outputs.insert(output.lowercased()).inserted else {
        throw SourceError(whereAt + "duplicate Lean block " + id)
      }
      ids.insert(id)
      var uses = [String]()
      for path in b.uses {
        var parts = components
        for part in path.split(separator: "/") {
          if part == ".." {
            guard parts.popLast() != nil else {
              throw SourceError(whereAt + "invalid reference " + path)
            }
          } else if part != "." {
            parts.append(String(part))
          }
        }
        let ref = parts.joined(separator: "/")
        refs.append((ref, whereAt))
        if !uses.contains(ref) { uses.append(ref) }
      }
      let mod = module(id)
      let prelude = uses.map { "import " + module($0) + "\n" }.joined()
      let models =
        b.text.range(of: #"(?m)^\s*import\s+LeanSwiftModels?\b"#, options: .regularExpression)
        != nil
      let job: Object = [
        "as": stem, "block": id, "source_file": String(file.split(separator: "/").last!),
        "block_hash": b.hash, "type_group": "LeanSwiftEmbed",
      ]
      blocks.append([
        "name": id, "module": mod, "path": mod.replacingOccurrences(of: ".", with: "/") + ".lean",
        "prelude": prelude, "text": b.text, "postlude": "", "map": b.map,
        "origin": ["file": file, "line": pos[1], "column": pos[2]], "uses": uses, "hash": b.hash,
        "job": job, "output": ["file": output], "needs_models": models, "functions": [],
      ])
    }
  }
  for (ref, location) in refs where !ids.contains(ref) {
    throw SourceError(location + "unknown Lean block " + ref)
  }
  return [
    "format": 1, "scope": paths, "inputs": "", "proof_inputs": "", "blocks": blocks,
    "workspace": [], "files": [],
    "stray": [], "functions": try models.rows(blocks),
  ]
}
