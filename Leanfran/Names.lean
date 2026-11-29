import Lean.Compiler.CSimpAttr
import Lean.Environment

open Lean

namespace Leanfran

def componentString : Name → String
  | .str _ s => s
  | .num _ n => toString n
  | .anonymous => ""

def stripName (strip n : Name) : Name :=
  if strip != .anonymous && strip.isPrefixOf n && strip != n then n.replacePrefix strip .anonymous else n

def sanitize (s : String) : String :=
  s.foldl (fun acc c => acc ++ match c with
    | '?' => "_q"
    | '!' => "_bang"
    | '\'' => "_prime"
    | c => if c.isAlphanum || c == '_' then c.toString else "_") ""

def csimpTarget (env : Environment) (name : Name) : Name := Id.run do
  let own := (env.getModuleIdxFor? name).map (·.toNat)
  let idxs := own.toList ++ ((List.range env.header.moduleNames.size).filter (some · != own))
  for idx in idxs do
    for e in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      match e with
      | .global e | .scoped _ e => if e.fromDeclName == name then return e.toDeclName
  return name

end Leanfran
