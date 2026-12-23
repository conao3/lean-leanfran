import Leanfran.Embed.Types

/-! Reads the outputs of `leanfran-zig scan` and `leanfran-zig translate` as the compiler does. -/

open Lean Leanfran.Embed

def read (α : Type) [FromJson α] (path : String) : IO α := do
  IO.ofExcept (Json.parse (← IO.FS.readFile path) >>= fromJson?)

def main : List String → IO Unit
  | [scan, translation, model] => do
    let scan ← read Scan scan
    let translation ← read Translation translation
    let ids := scan.functions.map (·.id)
    unless translation.functions.map (·.id) == ids do throw (.userError "the functions differ")
    for block in scan.blocks do
      unless block.path == block.module.replace "." "/" ++ ".lean" do throw (.userError s!"the path of {block.name}")
    let #[module] := translation.modules | throw (.userError "expected one module")
    IO.FS.writeFile model module.source
  | _ => throw (.userError "expected three files")
