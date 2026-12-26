import LeanPython.Marshal

/-! Python public declarations. Use the same descriptors and names as the runtime wrappers. -/

namespace LeanPython.Stub

structure Function where
  path : Array String
  sig : PublicSig

private def fields (v : Variant) : String := Id.run do
  let mut body := ""
  for f in v.fields do
    let defaultValue := match f.desc with | .option _ => " = None" | _ => ""
    body := body ++ s!"    {f.name}: {f.pyType}{defaultValue}\n"
  return body

private def classDef (name bases body : String) : String :=
  s!"class {name}({bases}):" ++ (if body.isEmpty then " ...\n" else "\n" ++ body) ++ "\n"

private def typeDef (td : TypeDef) (methods : String) : String := Id.run do
  match td.kind with
  | .struct v | .trivial v => return classDef td.py "_m.LeanModel" (fields v ++ methods)
  | .subtype f _ => return s!"{td.py}: TypeAlias = {f.pyType}\n\n"
  | .modelUnion vs =>
    let types := vs.toList.map fun v => v.fields[0]!.desc.pyType
    return s!"{td.py}: TypeAlias = {" | ".intercalate types}\n\n"
  | .enum ctors =>
    let members := String.join (ctors.toList.map fun c => s!"    {sanitize c} = {quoteString c}\n")
    return classDef td.py "_m.LeanEnum" (members ++ methods)
  | .sum vs =>
    let mut members := ""
    let mut variants := ""
    for v in vs do
      -- register_inductive attaches the raw Lean name, even when it is not a Python identifier.
      if sanitize v.name == v.name then
        members := members ++ s!"    {v.name}: ClassVar[type[{v.py}]]\n"
      variants := variants ++ classDef v.py s!"_m.LeanModel, {td.py}" (fields v)
    return classDef td.py "_m.LeanInductive" (members ++ methods) ++ variants

/-- A namespace may be a model class (Point.add) or a holder created by attach. -/
private partial def declarations (fns : Array Function) (indent : String) : String := Id.run do
  let mut body := ""
  let mut seen : Std.HashSet String := {}
  for f in fns do
    let name := f.path[0]!
    if seen.contains name then continue
    seen := seen.insert name
    if f.path.size == 1 then
      let params := f.sig.params.filterMap fun
        | .world => none
        | .value n d => some s!"{n}: {d.pyType}"
      if !indent.isEmpty then body := body ++ s!"{indent}@staticmethod\n"
      body := body ++ s!"{indent}def {name}({joinArgs params}) -> {f.sig.result.pyType}: ...\n"
    else
      let children := fns.filterMap fun g =>
        if g.path[0]? == some name && g.path.size > 1 then some {g with path := g.path.extract 1 g.path.size}
        else none
      body := body ++ s!"{indent}class {name}:\n" ++ declarations children (indent ++ "    ") ++ "\n"
  return body

def emit (st : MarshalState) (fns : Array Function) : String := Id.run do
  let mut src := "from typing import Annotated, ClassVar, TypeAlias\n" ++
    "from annotated_types import Ge, Gt, Le, Lt, MaxLen, MinLen\n" ++
    "from leanfran import marshal as _m\n" ++
    "from leanfran.marshal import Err as Err, Ok as Ok\n" ++
    "from leanfran.types import Char, Int8, Int16, Int32, Int64, Nat, UInt8, UInt16, UInt32, UInt64\n"
  for (alias, mod) in st.extImports do src := src ++ s!"import {mod} as {alias}\n"
  src := src ++ "\n__lean_module__: str\n\n"
  let mut remaining := fns
  for td in st.types do
    if td.external.isSome then continue
    let (methods, rest) := remaining.partition fun f => f.path.size > 1 && f.path[0]? == some td.py
    remaining := rest
    let methods := methods.map fun f => {f with path := f.path.extract 1 f.path.size}
    src := src ++ typeDef td (declarations methods "    ")
  return (src ++ declarations remaining "").trimAsciiEnd.toString ++ "\n"

end LeanPython.Stub
