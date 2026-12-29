import Lean.Data.Json
import Leanfran.Cli.Exit

open Lean

namespace Leanfran.Module

structure Function where
  lean : String
  name : String
  deriving ToJson, FromJson, BEq, Inhabited

structure Skipped where
  name : String
  reason : String
  deriving ToJson, FromJson, BEq, Inhabited

structure Failure where
  code : Nat
  message : String
  deriving ToJson, FromJson, BEq, Inhabited

structure Summary where
  module : String
  files : Array String := #[]
  functions : Array Function := #[]
  externs : Array String := #[]
  skipped : Array Skipped := #[]
  error : Option Failure := none
  data : Json := Json.mkObj []
  deriving Inhabited

def Summary.failure (module : Name) (code : UInt32) (message : String) : Summary :=
  {module := module.toString, error := some {code := code.toNat, message}}

def Summary.code (summary : Summary) : UInt32 :=
  (summary.error.map (·.code.toUInt32)).getD Cli.Exit.ok

def exitCode (summaries : Array Summary) : UInt32 :=
  summaries.foldl (fun code s => max code s.code) Cli.Exit.ok

instance : ToJson Summary where
  toJson s := Json.mkObj <| [("module", toJson s.module), ("files", toJson s.files),
    ("functions", toJson s.functions), ("externs", toJson s.externs), ("skipped", toJson s.skipped)] ++
    (s.error.map fun e => ("error", toJson e)).toList ++ [("data", s.data)]

instance : FromJson Summary where
  fromJson? j := do
    let error ← match j.getObjVal? "error" with
      | .ok value => some <$> fromJson? value
      | .error _ => pure none
    let data ← j.getObjVal? "data"
    discard data.getObj?
    return {
      module := ← j.getObjValAs? String "module"
      files := ← j.getObjValAs? (Array String) "files"
      functions := ← j.getObjValAs? (Array Function) "functions"
      externs := ← j.getObjValAs? (Array String) "externs"
      skipped := ← j.getObjValAs? (Array Skipped) "skipped"
      error, data }

def readSummaries (text : String) : Except String (Array Summary) :=
  Json.parse text >>= fromJson?

/-- A failed job still occupies its position in the batch. -/
def checkSummaries (expected : Array Name) (status : UInt32) (text : String) : Except String (Array Summary) := do
  let summaries ← readSummaries text
  unless summaries.size == expected.size do
    throw s!"expected {expected.size} summaries, got {summaries.size}"
  for name in expected, summary in summaries do
    unless summary.module == name.toString do
      throw s!"expected a summary for {name}, got {summary.module}"
    if let some failure := summary.error then
      unless 0 < failure.code && failure.code ≤ 255 do throw s!"invalid error code for {name}"
  unless exitCode summaries == status do
    throw s!"summary status {exitCode summaries} differs from process status {status}"
  return summaries

def Summary.text (summary : Summary) (output? : Option String) : String :=
  let output := (output?.map (s!" -> {·}")).getD ""
  s!"{summary.module}: {summary.functions.size} functions, {summary.externs.size} externs, " ++
    s!"{summary.skipped.size} skipped{output}"

def Skipped.text (skipped : Skipped) : String :=
  s!"skipped {skipped.name}: {skipped.reason}"

def printSummaries (json toStderr : Bool) (summaries : Array (Summary × Option String)) : IO Unit := do
  let print := if toStderr then IO.eprintln else IO.println
  if json then print (toJson (summaries.map (·.1))).compress
  else
    for (summary, output?) in summaries do
      match summary.error with
      | some error => Cli.Exit.message s!"{summary.module}: {error.message}"
      | none =>
        print (summary.text output?)
        for skipped in summary.skipped do Cli.Exit.message skipped.text

end Leanfran.Module
