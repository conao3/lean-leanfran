import LeanCpp.Embed.Scan

/-! Prints the blocks of the project in the directory of the first argument, whose [embed.cpp] table is the second one. -/

open Lean LeanCpp.Embed

def main (args : List String) : IO UInt32 := do
  let [root, table] := args | throw (IO.userError "expected a directory and a table")
  let config ← IO.ofExcept (Json.parse table >>= Config.ofJson)
  match ← scanSources (← IO.FS.realPath root) config with
  | .error e => IO.println s!"{e.file}:{e.line}:{e.column}: {e.message}"
  | .ok sources =>
    for b in sources.blocks do
      IO.println s!"{b.name} {b.origin.file}:{b.origin.line}:{b.origin.column} uses {b.uses} bytes {b.text.utf8ByteSize}"
      if b.text.utf8ByteSize < 1000 then IO.println s!"  {(toJson b.text).compress}\n  {(toJson b.map).compress}"
    if let some o := sources.model? then IO.println s!"model {o.file}:{o.line}:{o.column}"
  return 0
