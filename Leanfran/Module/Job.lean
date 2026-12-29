import Lean.Data.Json

open Lean System

namespace Leanfran.Module

inductive Output where
  | file (path : FilePath)
  | dir (path : FilePath)
  deriving BEq, Inhabited

def Output.path : Output → FilePath
  | .file path | .dir path => path

/-- Lexical components of an absolute destination, without following links. -/
def destinationKey (path : FilePath) : List String :=
  (path.components.foldl (init := []) fun parts p =>
    if p == "." || p.isEmpty then parts else if p == ".." then parts.drop 1 else p :: parts).reverse

structure TypeModule where
  ns : Name
  target : String
  deriving BEq, Inhabited

structure Common where
  module : Name
  roots : Array Name := #[]
  namespace? : Option Name := none
  output? : Option Output := none
  path? : Option String := none
  typeGroup? : Option String := none
  typeModules : Array TypeModule := #[]
  deriving BEq, Inhabited

structure Job (α : Type) extends Common where
  data : α

structure Shape where
  namespaces : Bool := true
  path : Bool := true
  outputFile : Bool := true
  outputDir : Bool := false
  typeModules : Bool := true

def Shape.keys (shape : Shape) : Array String :=
  #["module", "roots", "type_group"] ++
    (if shape.namespaces then #["namespace"] else #[]) ++
    (if shape.path then #["path"] else #[]) ++
    (if shape.outputFile then #["output_file"] else #[]) ++
    (if shape.outputDir then #["output_dir"] else #[]) ++
    (if shape.typeModules then #["type_modules"] else #[])

structure Fields where
  entries : Array (String × Json)

def Fields.ofJson : Json → Except String Fields
  | .obj fields => pure ⟨fields.toArray.map fun ⟨key, value⟩ => (key, value)⟩
  | _ => throw "expected an object"

def Fields.find? (fields : Fields) (key : String) : Option Json :=
  (fields.entries.find? (·.1 == key)).map (·.2)

def Fields.known (fields : Fields) (keys : Array String) : Except String Unit :=
  for (key, _) in fields.entries do
    unless keys.contains key do throw s!"unknown key '{key}'"

private def Fields.get? (fields : Fields) (key expected : String) (read : Json → Except String α) :
    Except String (Option α) :=
  match fields.find? key with
  | none => pure none
  | some value =>
    match read value with
    | .ok value => pure (some value)
    | .error _ => throw s!"'{key}' must be {expected}"

def Fields.string? (fields : Fields) (key : String) : Except String (Option String) :=
  fields.get? key "a string" Json.getStr?

def Fields.bool? (fields : Fields) (key : String) : Except String (Option Bool) :=
  fields.get? key "a boolean" Json.getBool?

def Fields.nat? (fields : Fields) (key : String) : Except String (Option Nat) :=
  fields.get? key "a natural number" Json.getNat?

def Fields.strings (fields : Fields) (key : String) : Except String (Array String) :=
  return (← fields.get? key "an array of strings" fun j => do (← j.getArr?).mapM (·.getStr?)).getD #[]

def Fields.object? (fields : Fields) (key : String) : Except String (Option Fields) :=
  fields.get? key "an object" Fields.ofJson

def Fields.objects (fields : Fields) (key : String) : Except String (Array Fields) :=
  return (← fields.get? key "an array of objects" fun j => do (← j.getArr?).mapM Fields.ofJson).getD #[]

def Fields.string (fields : Fields) (key : String) : Except String String := do
  let some value ← fields.string? key | throw s!"'{key}' is required"
  if value.isEmpty then throw s!"'{key}' is empty"
  return value

def leanName (text : String) : Option Name :=
  match text.toName with
  | .anonymous => none
  | name => some name

def sortTypeModules (entries : Array TypeModule) : Array TypeModule :=
  entries.qsort fun a b =>
    let size (t : TypeModule) := t.ns.components.length
    if size a == size b then a.ns.toString < b.ns.toString else size a > size b

def typeModules (entries : Array TypeModule) : Except String (Array TypeModule) := do
  for (entry, i) in entries.zipIdx do
    if (entries.extract 0 i).any (·.ns == entry.ns) then throw s!"namespace '{entry.ns}' is listed twice"
  return sortTypeModules entries

def readTypeModule (fields : Fields) : Except String TypeModule := do
  fields.known #["namespace", "target"]
  let text ← fields.string "namespace"
  let some ns := leanName text | throw s!"'{text}' is not a Lean name"
  return {ns, target := ← fields.string "target"}

private def named (key : String) (result : Except String α) : Except String α :=
  result.mapError (s!"'{key}': {·}")

private def readName (key text : String) : Except String Name :=
  match leanName text with
  | some name => pure name
  | none => throw s!"'{key}': '{text}' is not a Lean name"

def readCommon (shape : Shape) (fields : Fields) : Except String Common := do
  let module ← readName "module" (← fields.string "module")
  let roots ← (← fields.strings "roots").mapM (readName "roots")
  let namespace? := (← fields.string? "namespace").map String.toName
  let path? ← fields.string? "path"
  if path? == some "" then throw "'path' is empty"
  let typeGroup? ← fields.string? "type_group"
  let entries ← fields.objects "type_modules"
  let typeModules ← named "type_modules" (entries.mapM readTypeModule >>= typeModules)
  let file? ← fields.string? "output_file"
  let dir? ← fields.string? "output_dir"
  let output ← match file?, dir? with
    | some path, none => if path.isEmpty then throw "'output_file' is empty" else pure (Output.file path)
    | none, some path => if path.isEmpty then throw "'output_dir' is empty" else pure (Output.dir path)
    | none, none =>
      if shape.outputFile && shape.outputDir then throw "expected exactly one of 'output_file' and 'output_dir'"
      else throw s!"'{if shape.outputDir then "output_dir" else "output_file"}' is required"
    | some _, some _ => throw "expected exactly one of 'output_file' and 'output_dir'"
  return {module, roots, namespace?, output? := some output, path?, typeGroup?, typeModules}

def readJobs (shape : Shape) (keys : Array String) (read : Fields → Except String α)
    (check : Job α → Except String Unit) (json : Json) : Except String (Array (Job α)) := do
  let .arr values := json | throw "expected an array of jobs"
  if values.isEmpty then throw "expected at least one job"
  values.zipIdx.mapM fun (value, i) =>
    let job : Except String (Job α) := do
      let fields ← Fields.ofJson value
      fields.known (shape.keys ++ keys)
      let job : Job α := {← readCommon shape fields with data := ← read fields}
      check job
      return job
    job.mapError (s!"job {i + 1}: {·}")

def Common.json (job : Common) (extra : List (String × Json) := []) : Json :=
  let optional (key : String) (value? : Option String) := (value?.map fun v => (key, toJson v)).toList
  let output := match job.output? with
    | some (.file path) => [("output_file", toJson path.toString)]
    | some (.dir path) => [("output_dir", toJson path.toString)]
    | none => []
  Json.mkObj <| [("module", toJson job.module.toString)] ++
    (if job.roots.isEmpty then [] else [("roots", toJson (job.roots.map Name.toString))]) ++
    optional "namespace" (job.namespace?.map Name.toString) ++ output ++
    optional "path" job.path? ++ optional "type_group" job.typeGroup? ++
    (if job.typeModules.isEmpty then [] else [("type_modules", Json.arr <| job.typeModules.map fun t =>
      Json.mkObj [("namespace", toJson t.ns.toString), ("target", toJson t.target)])]) ++ extra

def order (index : Name → Option Nat) (jobs : Array Common) : Array Nat :=
  let rank (job : Common) := if job.typeGroup?.isNone then 0 else ((index job.module).map (· + 1)).getD 0
  let sorted := jobs.zipIdx.qsort fun (a, i) (b, j) =>
    if rank a == rank b then i < j else rank a < rank b
  sorted.map (·.2)

def Common.write (job : Common) (source : String) : IO (Array String) := do
  match job.output? with
  | none => IO.print source; return #[]
  | some (.dir path) => throw (IO.userError s!"{job.module}: {path} is an output directory")
  | some (.file path) =>
    if let some dir := path.parent then IO.FS.createDirAll dir
    IO.FS.writeFile path source
    return #[path.toString]

end Leanfran.Module
