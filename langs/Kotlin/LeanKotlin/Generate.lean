import LeanKotlin.EmitKotlin
import LeanKotlin.RuntimeExterns
import Leanfran.Header
import Leanfran.Marshal.Signature
import Leanfran.Module

/-! The public functions of a module and the file that holds them. -/

open Lean Meta
open Leanfran Leanfran.Marshal Leanfran.Module

namespace LeanKotlin

def generatorVersion : String := "1"

/-- The hard keywords, which name nothing without backquotes. -/
def kotlinKeywords : List String :=
  ("as break class continue do else false for fun if in interface is null object package return super this " ++
    "throw true try typealias typeof val var when while").splitOn " "

/-- Members that every object inherits on the JVM. -/
private def objectMembers : List String :=
  ["clone", "equals", "finalize", "getClass", "hashCode", "notify", "notifyAll", "toString", "wait"]

/-- A name without backquotes. The prefix `Lf_` belongs to the imports of the generated file. -/
def validIdentifier (name : String) : Bool :=
  let start (c : Char) := c.isAlpha || c == '_'
  name.toList.head?.any start && name.toList.all (fun c => start c || c.isDigit) &&
    name.toList.any (· != '_') && !name.startsWith "Lf_" && !kotlinKeywords.contains name

def validPackage (pkg : String) : Bool :=
  (pkg.splitOn ".").all validIdentifier

private def legal (s : String) : String :=
  if s.isEmpty || s.front.isDigit then "x" ++ s else s

def outputName (module : Name) : String :=
  legal (capitalizeIdent (componentString module))

private def choose (base : String) (used : String → Bool) : String := Id.run do
  let mut name := base
  let mut k := 2
  while used name do
    name := s!"{base}{k}"
    k := k + 1
  return name

structure Options where
  facade : String := ""
  deriving Inhabited

structure PublicFn where
  source : Name
  ident : String
  target : IR.Decl
  params : Array String

private def describe (ty : Expr) : MetaM Unit := do
  unless (← whnfR ty).isConstOf ``UInt32 do throwError "unsupported type `{ty}`"

private def readPublic (strip : Name) (used : Std.HashSet String) (source : Name) : MetaM PublicFn := do
  let env ← getEnv
  if isPrivateName source then throwError "private definition `{source}`"
  let some target := IR.findEnvDecl env (leanTarget env source) | throwError "no IR"
  let names : ParamNames := {ident := fun s => legal (camelJoin s), reserved := kotlinKeywords}
  let (params, _, _) ← valueSignature source target.params.size names describe
  let params ← params.mapM fun
    | .value name _ => pure name
    | .world => throwError "unsupported IO function"
  -- The receiver takes one of the 255 parameter slots of a JVM method.
  if params.size > 254 then throwError "Kotlin parameter slot limit (254)"
  let path := "_".intercalate ((stripName strip source).components.map componentString)
  let ident := choose (legal (camelJoin path)) fun n => used.contains n || (kotlinKeywords ++ objectMembers).contains n
  return {source, ident, target, params}

private def defaults (env : Environment) (mod : Name) : Array Name := Id.run do
  let some idx := env.getModuleIdx? mod | return #[]
  let instances := instanceNames env #[idx.toNat]
  return (sourceDefinitions env mod).filter fun n =>
    !instances.contains n && !instances.contains n.getPrefix && !isAuxRecursor env n &&
      (IR.findEnvDecl env (leanTarget env n)).isSome

/-- Diagnostics that a consumer cannot act on, for generated code of every stage. -/
private def suppressed : List String :=
  ["UNCHECKED_CAST", "UNUSED_PARAMETER", "UNUSED_VARIABLE", "REDUNDANT_VISIBILITY_MODIFIER", "CAN_BE_VAL",
    "USELESS_IS_CHECK", "USELESS_CAST", "RETURN_VALUE_NOT_USED", "REDUNDANT_ELSE_IN_WHEN",
    "INTEGER_LITERAL_CAST_INSTEAD_OF_TO_CALL", "PLATFORM_CLASS_MAPPED_TO_KOTLIN", "PackageDirectoryMismatch"]

/-- The names that the public functions use, as in `Emit.imports`. -/
private def publicImports : List (String × String) :=
  [("kotlin.Suppress", "Suppress"), ("kotlin.UInt", "UInt"), ("kotlin.toUInt", "toUInt")]

/-- Kotlin has no `global::`, and a declaration of the package would shadow an unaliased name. -/
private def importLines : List String :=
  ((Emit.imports ++ publicImports).map fun (name, as) => s!"import {name} as Lf_{as}\n").eraseDups.mergeSort

private def asciiName (n : Name) : String :=
  String.join <| n.toString.toList.map fun c =>
    if c.toNat < 32 || c.toNat ≥ 127 then s!"u\{{String.ofList (Nat.toDigits 16 c.toNat)}}" else c.toString

private def facadeSource (mod : Name) (pkg facade : String) (functions : Array PublicFn) (ir : Emit.Output) : String :=
  let header : Header := {lang := "kotlin", generator := generatorVersion, module? := asciiName mod}
  let functions := functions.map fun f =>
    let params := f.params.map (· ++ ": Lf_UInt")
    let args := f.params.map (· ++ ".toInt()")
    line 1 s!"public fun {f.ident}({joinArgs params}): Lf_UInt =" ++
      line 2 s!"{ir.method f.target.name}({joinArgs args}).Lf_toUInt()"
  s!"// {header.text}\n\n@file:Lf_Suppress(\n" ++
    String.join (suppressed.map fun s => line 1 s!"\"{s}\",") ++ s!")\n\npackage {pkg}\n\n" ++
    String.join importLines ++
    s!"\npublic object {facade} \{\n" ++ "\n".intercalate functions.toList ++ ir.code ++ "}\n"

private def write (dir : System.FilePath) (name text : String) : IO (Except String String) := do
  let path := dir / name
  if ← path.pathExists then
    unless (Header.find? (← IO.FS.readFile path)).any (·.lang == "kotlin") do
      return .error s!"refusing to overwrite non-generated file: {path}"
  IO.FS.createDirAll dir
  IO.FS.writeFile path text
  return .ok path.toString

def generate (job : Job Options) : CoreM Summary := do
  let some (.dir dir) := job.output? | return .failure job.module 252 "--output-dir is required"
  let pkg := job.path?.getD ""
  let env ← getEnv
  let roots := (if job.roots.isEmpty then defaults env job.module else job.roots).qsort Name.lt
  let mut functions := #[]
  let mut skipped := #[]
  let mut used : Std.HashSet String := {}
  for source in roots do
    try
      let f ← (readPublic (job.namespace?.getD job.module) used source).run'
      used := used.insert f.ident
      functions := functions.push f
    catch e => skipped := skipped.push ({name := source.toString, reason := ← e.toMessageData.toString} : Skipped)
  let facade := if job.data.facade.isEmpty then outputName job.module else job.data.facade
  match Emit.generate env (functions.map (·.target.name)) runtimeExterns with
  | .error message => return .failure job.module 254 message
  | .ok ir =>
    match ← write dir (facade ++ ".kt") (facadeSource job.module pkg facade functions ir) with
    | .error message => return .failure job.module 254 message
    | .ok path =>
      return {
        module := job.module.toString, files := #[path]
        functions := ir.functions.map fun (n, name) => {lean := n.toString, name}
        externs := ir.externs, skipped
        data := Json.mkObj [("package", toJson pkg), ("facade", toJson facade),
          ("public", toJson (functions.map fun f => ({lean := f.source.toString, name := f.ident} : Function)))] }

end LeanKotlin
