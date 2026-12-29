import Lake.Toml.Load
import Lake.Util.Version
import Leanfran.Version

open Lean System

namespace Leanfran.Runtime

structure Pin where
  file : String
  version : String

def Pin.ok (pin : Pin) : Bool := pin.version == Leanfran.version

def Pin.text (pin : Pin) : String :=
  s!"{pin.file}: leanfran {pin.version}" ++ if pin.ok then "" else s!" (expected {Leanfran.version})"

instance : ToJson Pin where
  toJson pin := Json.mkObj [("file", toJson pin.file), ("version", toJson pin.version), ("ok", toJson pin.ok)]

private def unique (versions : List String) : Option String := do
  let [v] := versions.eraseDups | none
  let .ok _ := Lake.StdVer.parse v | none
  return v

private def tomlVersions (file text : String) : IO (List String) := do
  let .ok doc ← (Lake.Toml.loadToml (Parser.mkInputContext text file)).toBaseIO | return []
  let some (.array _ packages) := doc.find? `package | return []
  return packages.toList.filterMap fun value => do
    let .table _ pkg := value | none
    let some (.string _ "leanfran") := pkg.find? `name | none
    let some (.string _ v) := pkg.find? `version | none
    match file, pkg.find? `source with
    | "Cargo.lock", some (.string _ src) => guard (src.startsWith "registry+")
    | "uv.lock", some (.table _ src) => guard ((src.find? `registry).isSome)
    | _, _ => none
    return v

private def npmVersions (text : String) : List String := Id.run do
  let .ok doc := Json.parse text | return []
  let versions := fun (pkg : Json) => do
    let v ← (pkg.getObjValAs? String "version").toOption
    let src := (pkg.getObjValAs? String "resolved").toOption.getD ""
    guard (!src.startsWith "file:" && !src.startsWith "." &&
      (pkg.getObjValAs? Bool "link").toOption != some true)
    return v
  if let .ok (.obj packages) := doc.getObjVal? "packages" then
    return packages.toList.filterMap fun (path, pkg) => do
      guard (path == "node_modules/leanfran" || path.endsWith "/node_modules/leanfran")
      versions pkg
  let .ok deps := doc.getObjVal? "dependencies" | return []
  return ((deps.getObjVal? "leanfran").toOption.bind versions).toList

private def goVersions (text : String) : List String := Id.run do
  let mut block := ""
  let mut versions := []
  for line in text.splitOn "\n" do
    let code := (line.splitOn "//").headD ""
    let words := ((code.replace "\t" " ").splitOn " ").filter fun w => !w.trimAscii.isEmpty
    match words.map (fun w => w.trimAscii.toString) with
    | [cmd, "("] => block := cmd
    | [")"] => block := ""
    | fields =>
      match (if block.isEmpty then fields else block :: fields) with
      | "replace" :: "github.com/conao3/leanfran-go" :: _ => return []
      | ["require", "github.com/conao3/leanfran-go", v] =>
        if v.startsWith "v" then versions := (v.drop 1).toString :: versions
      | _ => pure ()
  return versions

/-- Read literal Maven coordinates only, without evaluating Clojure. -/
private def ednVersions (text : String) : List String := Id.run do
  let lines := (text.splitOn "\n").map fun line => (line.splitOn ";").headD ""
  let tokens := (" ".intercalate lines).replace "{" " { " |>.replace "}" " } " |>.replace "," " "
  let words := ((tokens.replace "\t" " " |>.replace "\r" " ").splitOn " ").filter fun w => !w.isEmpty
  let mut versions := []
  let mut rest := words
  for word in words do
    rest := rest.drop 1
    if word != "io.github.conao3/leanfran" then continue
    let "{" :: fields := rest | continue
    let fields := fields.takeWhile fun key => key != "}"
    if fields.contains "{" || fields.contains ":local/root" then continue
    let _ :: value :: _ := fields.dropWhile (fun key => key != ":mvn/version") | continue
    if let .ok (.str v) := Json.parse value then versions := v :: versions
  return versions

def check (root : FilePath) : IO (Array Pin) := do
  let mut pins := #[]
  for file in ["Cargo.lock", "deps.edn", "uv.lock", "package-lock.json", "go.mod"] do
    let path := root / file
    unless ← path.pathExists do continue
    let text ← IO.FS.readFile path
    let versions ← match file with
      | "deps.edn" => pure (ednVersions text)
      | "package-lock.json" => pure (npmVersions text)
      | "go.mod" => pure (goVersions text)
      | _ => tomlVersions file text
    if let some v := unique versions then pins := pins.push {file, version := v}
  return pins

end Leanfran.Runtime
