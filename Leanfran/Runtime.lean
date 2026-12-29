import Leanfran.Config
import Leanfran.Version

open Lean System

namespace Leanfran.Runtime

structure Pin where
  file : String
  version : String

def Pin.error? (pin : Pin) : Option String :=
  if pin.version == Leanfran.version then none
  else some s!"{pin.file} pins leanfran {pin.version}, but the compiler is {Leanfran.version}"

instance : ToJson Pin where
  toJson pin := Json.mkObj <| [("file", toJson pin.file), ("version", toJson pin.version),
    ("expected", toJson Leanfran.version), ("ok", toJson pin.error?.isNone)] ++
    (pin.error?.map fun message => ("error", toJson message)).toList

private def fixed (value : String) : Bool :=
  let core := ((value.splitOn "+").headD "").splitOn "-" |>.headD ""
  let parts := core.splitOn "."
  parts.length == 3 && (parts.all fun part => !part.isEmpty && part.toList.all Char.isDigit) &&
    value.toList.all fun c => c.isAlphanum || ".-+".contains c

/-- Cargo omits source for local packages. uv records a directory, editable or virtual source. -/
private def packages (file text : String) : IO (List String) := do
  let .ok table ← (Lake.Toml.loadToml (Parser.mkInputContext text file)).toBaseIO | return []
  let some (.array _ entries) := table.find? `package | return []
  let mut versions := []
  for entry in entries do
    let .table _ fields := entry | continue
    let some (.string _ "leanfran") := fields.find? `name | continue
    let some (.string _ value) := fields.find? `version | return []
    match fields.find? `source with
    | some (.string _ source) => unless source.startsWith "registry+" do return []
    | some (.table _ source) => unless (source.find? `registry).isSome do return []
    | _ => return []
    versions := value :: versions
  return versions

private def npm (text : String) : List String := Id.run do
  let .ok doc := Json.parse text | return []
  let mut versions := []
  let modern := doc.getObjVal? "packages"
  let records := if modern.isOk then modern else doc.getObjVal? "dependencies"
  let .ok (.obj packages) := records | return []
  for (key, entry) in packages.toList do
    unless (if modern.isOk then key == "node_modules/leanfran" || key.endsWith "/node_modules/leanfran"
            else key == "leanfran") do continue
    if (entry.getObjValAs? Bool "link").toOption == some true then return []
    if let .ok url := entry.getObjValAs? String "resolved" then
      unless url.startsWith "https://" || url.startsWith "http://" do return []
    let .ok value := entry.getObjValAs? String "version" | return []
    versions := value :: versions
  return versions

private def go (text : String) : List String := Id.run do
  let mut versions := []
  let mut group := ""
  for line in text.splitOn "\n" do
    let words := (((line.splitOn "//").headD "").trimAscii.toString.replace "\t" " " |>.splitOn " ").filter fun w => !w.isEmpty
    match words with
    | [directive, "("] => group := directive
    | [")"] => group := ""
    | _ =>
      let fields := if group.isEmpty then words else group :: words
      match fields with
      | "replace" :: "github.com/conao3/leanfran-go" :: _ => return []
      | ["require", "github.com/conao3/leanfran-go", value] =>
        let some v := value.dropPrefix? "v" | return []
        versions := v.toString :: versions
      | _ => pure ()
  return versions

/-- Recognize a literal Maven coordinate without evaluating EDN reader forms. -/
private def clojure (text : String) : List String := Id.run do
  if text.contains "#_" then return []
  let lines := (text.splitOn "\n").map fun line => (line.splitOn ";").headD ""
  let flat := (" ".intercalate lines).replace "{" " { " |>.replace "}" " } "
  let tokens := (flat.splitToList (fun c => c.isWhitespace || c == ',') |>.filter fun w => !w.isEmpty).toArray
  let mut versions := []
  for i in [:tokens.size] do
    if tokens[i]? == some "io.github.conao3/leanfran" then
      let ["{", ":mvn/version", literal, "}"] := (tokens.extract (i + 1) (i + 5)).toList | return []
      let .ok (.str value) := Json.parse literal | return []
      versions := value :: versions
  return versions

def inspect (root : FilePath) : IO (Array Pin) := do
  let mut pins := #[]
  for file in ["Cargo.lock", "deps.edn", "uv.lock", "package-lock.json", "go.mod"] do
    let .ok text ← (IO.FS.readFile (root / file)).toBaseIO | continue
    let versions ← match file with
      | "deps.edn" => pure (clojure text)
      | "package-lock.json" => pure (npm text)
      | "go.mod" => pure (go text)
      | _ => packages file text
    let [value] := versions.eraseDups | continue
    if fixed value then pins := pins.push {file, version := value}
  return pins

end Leanfran.Runtime
