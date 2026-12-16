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

def camelParts (s : String) : List String :=
  ((sanitize s).splitOn "_").filter (!·.isEmpty)

def camelJoin (s : String) : String :=
  match camelParts s with
    | [] => ""
    | p :: ps => p.decapitalize ++ String.join (ps.map String.capitalize)

def capitalizeIdent (s : String) : String :=
  let parts := camelParts s
  String.join (parts.map String.capitalize)

def snakeCase (s : String) : String := Id.run do
  let cs := s.toList.toArray
  let mut acc := ""
  for h : i in [0:cs.size] do
    let c := cs[i]
    if c.isUpper then
      let prev := if i > 0 then cs[i - 1]! else ' '
      let next := cs[i + 1]?.getD ' '
      if i > 0 && (prev.isLower || prev.isDigit || (prev.isUpper && next.isLower)) then acc := acc.push '_'
      acc := acc.push c.toLower
    else acc := acc.push c
  return acc

def csimpTarget (env : Environment) (name : Name) : Name := Id.run do
  let own := (env.getModuleIdxFor? name).map (·.toNat)
  let idxs := own.toList ++ ((List.range env.header.moduleNames.size).filter (some · != own))
  for idx in idxs do
    for e in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      match e with
      | .global e | .scoped _ e => if e.fromDeclName == name then return e.toDeclName
  return name

end Leanfran
