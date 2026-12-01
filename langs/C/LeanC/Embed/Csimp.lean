import Lean.Compiler.CSimpAttr
import Lean.Compiler.ExportAttr
import Lean.Compiler.ModPkgExt
import LeanC.Embed.Verify
import LeanC.Header

open Lean System
open LeanC.Verify (Param)

/-! The calls of the Lean code that run the C functions that prove their `refines`: which functions can
replace their specs, the C functions between the two, and the calls in the C files of Lake. -/

namespace LeanC.Embed.Csimp

/-- The name of the Lean type of a C type, for the types that a C function of `LF_MODEL` can have. -/
def typeName? (descs : Array Desc) : CType → Option String
  | .named name => do
    let desc ← descs.find? (·.name == name)
    match desc.shape with
    | .array =>
      guard desc.externalType.isNone
      let item ← match desc.item with
        | .named item => do
          let item ← descs.find? (·.name == item)
          guard (item.shape != .array && item.shape != .subtype && item.params.isEmpty)
          some (item.sourceName.toString (escape := false))
        | .char | .unit => none
        | ty => some ty.leanName
      return s!"Array {item}"
    | .record | .enum | .variant =>
      guard desc.params.isEmpty
      return desc.sourceName.toString (escape := false)
    | _ => none
  | .char | .unit => none
  | ty => some ty.leanName

private def functionSummary (name : String) (args : Array String) (result : String) : Json :=
  Json.mkObj [("name", toJson name), ("args", toJson args), ("result", toJson result)]

/-- The types of the functions of a block whose specs a C function can replace, for `translate`. -/
def summary (exports : Array Export) (descs : Array Desc) : Json :=
  Json.mkObj [("functions", .arr <| exports.filterMap fun entry => do
    guard (!entry.io && entry.exception.isNone && !entry.args.isEmpty)
    return functionSummary (entry.name.toString (escape := false)) (← entry.args.mapM (typeName? descs))
      (← typeName? descs entry.result))]

private def leanType (boundary : String) : String :=
  boundary.toName.toString (escape := false)

private def argTypes (params : Array Param) : Array String :=
  params.filterMap fun p =>
    match p.kind with
    | .value => some (leanType p.boundary)
    | .array _ boundary _ => some s!"Array {leanType boundary}"
    | _ => none

def bridgeName (function : String) : String := s!"leanfran_bridge_{function}"

/-- The spec that `m` replaces in the generated code: the function is visible to the linker, has no
    `requires`, and has the argument and result types of the spec, so that the two take the same values. -/
def replaced? (models : Array ModelFunction) (summaries : Array Json) (m : ModelFunction) :
    Option Leanfran.Embed.Csimp := do
  let check ← m.checks.find? (·.label == "refines")
  let signature ← m.signature
  guard (m.requires.isNone && m.error.isNone && m.external)
  guard ((models.filter fun other => other.external && other.name == m.name).size == 1)
  let .value _ result := signature.result | none
  let functions := summaries.flatMap fun summary =>
    ((summary.getObjValAs? (Array Json) "functions").toOption).getD #[]
  guard (functions.contains (functionSummary check.predicate (argTypes signature.params) (leanType result)))
  return {label := check.label, spec := check.predicate, extern := bridgeName m.name}

/-- A spec that the modules `LeanCCsimp` replace: the symbol of its C function, with the types and the
    borrowed arguments that Lean compiled, and the function that takes its place. -/
structure Replacement where
  spec : Name
  symbol : String
  bridge : String
  params : Array (String × Bool)
  result : String

private def cType (type : Lean.Expr) : String :=
  match type.constName? with
  | some ``Float => "double"
  | some ``Float32 => "float"
  | some ``UInt8 => "uint8_t"
  | some ``UInt16 => "uint16_t"
  | some ``UInt32 => "uint32_t"
  | some ``UInt64 => "uint64_t"
  | some ``USize => "size_t"
  | _ => "lean_object*"

def Replacement.prototype (r : Replacement) (name : String) : String :=
  s!"{r.result} {name}({", ".intercalate (r.params.toList.map (·.1))});\n"

def library := "LeanCCsimp"

/-- The replacements of an environment that imports the modules `LeanCCsimp`. A spec of `@[extern]` or
    `@[implemented_by]` has no code of its own and stays. -/
def replacements (env : Environment) : IO (Array Replacement) := do
  let mut found := #[]
  for (mod, idx) in env.header.moduleNames.zipIdx do
    unless mod.getRoot.toString == library do continue
    for e in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      let e := match e with
        | .global e | .scoped _ e => e
      let some bridge := getExternNameFor env `c e.toDeclName | continue
      let spec := e.fromDeclName
      let get : CoreM _ := Compiler.LCNF.getImpureSignature? spec
      let (signature?, _) ← get.toIO {fileName := "<C replacements>", fileMap := default} {env}
      let some signature := signature? | continue
      if isExtern env spec then continue
      let symbol := match getExportNameFor? env spec with
        | some name => name.toString (escape := false)
        | none => getSymbolStem env spec
      found := found.push {
        spec, symbol, bridge, result := cType signature.type
        params := signature.params.filter (!·.type.isVoid) |>.map fun p => (cType p.type, p.borrow)}
  return found

private def isIdent (c : Char) : Bool := c.isAlphanum || c == '_'

private def skipQuoted (chars : Array Char) (start : Nat) : Nat := Id.run do
  let quote := chars[start]!
  let mut i := start + 1
  while i < chars.size && chars[i]! != quote do
    i := i + (if chars[i]! == '\\' then 2 else 1)
  return i + 1

/-- The C file `text` of Lake with the calls and the closures of the replaced functions, which then use the
    functions of `replacements`, and `none` without one. The bodies of the replaced functions stay: they are
    the Lean code that a replacement runs for a value that its C function does not take. -/
def rewrite (replacements : Array Replacement) (text : String) : Except String (Option String) := do
  unless replacements.any fun r => (text.splitOn r.symbol).length > 1 do return none
  let bySymbol : Std.HashMap String Replacement := .ofList (replacements.toList.map fun r => (r.symbol, r))
  let chars := text.toList.toArray
  let mut out := ""
  let mut used : Array Replacement := #[]
  let mut before : Array String := #[]
  let mut depth := 0
  let mut function := ""
  let mut declared := ""
  let mut named := ""
  let mut i := 0
  let mut lineStart := true
  while h : i < chars.size do
    let c := chars[i]
    let start := i
    if c == '#' && lineStart || c == '/' && chars[i + 1]? == some '/' then
      while i < chars.size && chars[i]! != '\n' do i := i + 1
      out := out ++ String.ofList (chars.extract start i).toList
      continue
    if c == '"' || c == '\'' then
      i := skipQuoted chars i
      let token := String.ofList (chars.extract start i).toList
      out := out ++ token
      before := before.push token
      lineStart := false
      continue
    if isIdent c then
      while i < chars.size && isIdent chars[i]! do i := i + 1
      let token := String.ofList (chars.extract start i).toList
      let mut written := token
      if let some r := bySymbol[token]? then
        let tail := fun (n : Nat) => before.extract (before.size - n) before.size
        let call := depth > 0 && tail 1 == #["="] && chars[i]? == some '('
        let closure := depth > 0 && (tail 4 == #["(", "void", "*", ")"] || tail 5 == #["(", "void", "*", ")", "("])
        if call && function == token then pure ()
        else if call || closure then
          written := r.bridge
          unless used.any (·.symbol == r.symbol) do used := used.push r
        else if depth > 0 then throw s!"unexpected use of '{token}' in the C code of Lean"
        else named := token
      else if depth == 0 then named := token
      out := out ++ written
      before := before.push token
      lineStart := false
      continue
    i := i + 1
    out := out.push c
    if c == '\n' then lineStart := true
    else unless c.isWhitespace do
      if c == '{' then
        if depth == 0 then function := if before.back? == some ")" then declared else ""
        unless before.back? == some "\"C\"" do depth := depth + 1
      if c == '}' then depth := depth - 1
      if c == '(' && depth == 0 then declared := named
      lineStart := false
      before := before.push c.toString
  if used.isEmpty then return none
  let marker := "#ifdef __cplusplus\nextern \"C\" {\n#endif\n"
  let head :: rest := out.splitOn marker | throw "the C code of Lean has no declarations"
  if rest.isEmpty then throw "the C code of Lean has no declarations"
  return some <| head ++ marker ++ String.join (used.toList.map fun r => "extern " ++ r.prototype r.bridge) ++ marker.intercalate rest

private def bridge (r : Replacement) (entry : Export) (descs : Array Desc) (m : ModelFunction) (params : Array Param) :
    Except String String := do
  unless r.params.size == entry.args.size do throw s!"'{r.spec}' has {r.params.size} compiled parameters"
  let direct := fun (ty : CType) (abi : String) =>
    abi != "lean_object*" && match ty with
      | .named name => descs.any fun d => d.name == name && d.shape == .enum
      | _ => true
  let host := s!"leanfran_host_{m.name}"
  let mut declared := ""
  let mut read := ""
  let mut free := ""
  let mut release := ""
  let mut args : Std.HashMap String (String × String) := {}
  let mut lengths : Std.HashMap String String := {}
  let inputs := params.filter fun p => match p.kind with | .value | .array .. => true | _ => false
  for (p, i) in inputs.zipIdx do
    let some ty := entry.args[i]? | throw s!"'{r.spec}' has {entry.args.size} parameters"
    let (abi, borrowed) := r.params[i]!
    if direct ty abi then
      args := args.insert p.lean (s!"({ty.cName})a{i}", ty.cName)
      continue
    declared := declared ++ s!"    {ty.cName} c{i} = \{0};\n"
    let object := if abi == "lean_object*" then s!"a{i}" else s!"b{i}"
    if abi != "lean_object*" then
      declared := declared ++ s!"    lean_object *b{i} = {CType.box abi s!"a{i}"};\n"
      free := free ++ s!"    lean_dec(b{i});\n"
    else if !borrowed then release := release ++ s!"    lean_dec(a{i});\n"
    if let .array .. := p.kind then
      for l in params do
        let .length owner := l.kind | continue
        let .int _ signed width := l.ty | continue
        let bits := if signed then width - 1 else width
        if owner == p.lean && bits < 63 then
          read := read ++ s!"    if (lean_array_size({object}) >= (UINT64_C(1) << {bits}))\n        goto spec;\n"
    read := read ++ s!"    if ({ty.converter}_from_lean({object}, &c{i}, NULL) != LF_OK)\n        goto spec;\n"
    if ty.ownsMemory then free := free ++ s!"    {ty.converter}_free(&c{i});\n"
    match p.kind, descs.find? (fun d => CType.named d.name == ty) with
    | .array .., some desc =>
      args := args.insert p.lean (s!"c{i}.items", s!"const {desc.item.cName} *")
      lengths := lengths.insert p.lean s!"c{i}.len"
    | _, _ => args := args.insert p.lean (s!"c{i}", ty.cName)
  let mut callArgs := #[]
  let mut callTypes := #[]
  for p in params do
    let (value, type) := match p.kind, p.ty with
      | .length owner, .int _ signed width =>
        let type := s!"{if signed then "" else "u"}int{width}_t"
        (s!"({type}){lengths.getD owner "0"}", type)
      | _, _ => args.getD p.lean ("", "")
    callArgs := callArgs.push value
    callTypes := callTypes.push type
  let values := ", ".intercalate (r.params.toList.zipIdx.map fun (_, i) => s!"a{i}")
  let parameters := ", ".intercalate (r.params.toList.zipIdx.map fun ((abi, _), i) => s!"{abi} a{i}")
  let mut body := declared ++ read ++ s!"    {entry.result.cName} r = {host}({", ".intercalate callArgs.toList});\n"
  if direct entry.result r.result then
    body := body ++ free ++ release ++ s!"    return ({r.result})r;\n"
  else
    body := body ++ "    lean_object *out = NULL;\n" ++
      s!"    if ({entry.result.converter}_to_lean(&r, &out, NULL) != LF_OK)\n        goto spec;\n" ++ free ++ release ++
      (if r.result == "lean_object*" then "    return out;\n"
       else s!"    {r.result} value = {CType.unboxAbi r.result "out"};\n    lean_dec(out);\n    return value;\n")
  let falls := (body.splitOn "goto spec;").length > 1
  return s!"extern {entry.result.cName} {host}({", ".intercalate callTypes.toList})\n" ++
    s!"    __asm__(LF_SYMBOL({cStringLiteral m.name}));\n" ++
    (if falls then "extern " ++ r.prototype r.symbol else "") ++ "extern " ++ r.prototype r.bridge ++
    s!"{r.result} {r.bridge}({parameters}) \{\n{body}" ++
    (if falls then s!"spec:\n{free}    return {r.symbol}({values});\n" else "") ++ "}\n\n"

private def publicName (entry : Export) : String := s!"leanfran_public_{entry.symbol}"

/-- The function that the public C functions of a replaced spec call instead of the one of the export module,
    which Lean may compile to the Lean code of the spec. -/
private def publicFunction (r : Replacement) (entry : Export) : String := Id.run do
  let mut before := ""
  let mut after := ""
  let mut args := #[]
  for (ty, i) in entry.args.zipIdx do
    let (abi, borrowed) := r.params[i]!
    unless ty.byPointer do
      args := args.push s!"a{i}"
      continue
    before := before ++ s!"    lean_object *v{i} = lean_ctor_get(a{i}, 0);\n    lean_inc(v{i});\n    lean_dec(a{i});\n"
    if abi == "lean_object*" then
      args := args.push s!"v{i}"
      if borrowed then after := after ++ s!"    lean_dec(v{i});\n"
    else
      args := args.push (CType.unboxAbi abi s!"v{i}")
      after := after ++ s!"    lean_dec(v{i});\n"
  let params := entry.args.zipIdx.map fun (ty, i) => s!"{ty.abiName} a{i}"
  let value := if r.result == "lean_object*" then "value" else CType.box r.result "value"
  let result := if entry.boxResult then "lean_object *" else entry.result.abiName
  return s!"{result} {publicName entry}({", ".intercalate params.toList}) \{\n{before}" ++
    s!"    {r.result} value = {r.bridge}({", ".intercalate args.toList});\n{after}" ++
    (if entry.boxResult then "    lean_object *out = lean_alloc_ctor(0, 2, 0);\n" ++
      s!"    lean_ctor_set(out, 0, {value});\n    lean_ctor_set(out, 1, lean_box(0));\n    return out;\n"
    else "    return value;\n") ++ "}\n\n"

/-- The C functions that take the place of the specs of a block, after the generated code `source`. Each has the
    types and the owners that Lean compiled for the spec, and runs the Lean code of the spec for a value that the
    C function does not take. The result is `none` without one. -/
def bridges (replacements : Array Replacement) (exports : Array Export) (descs : Array Desc) (models : Array ModelFunction)
    (source : String) : Except String (Option String) := do
  let mut code := ""
  let mut names := ""
  for r in replacements do
    let some entry := exports.find? (·.name == r.spec) | continue
    let some m := models.find? fun m => m.external && bridgeName m.name == r.bridge
      | throw s!"no C function replaces '{r.spec}'"
    let some signature := m.signature | throw s!"no C function replaces '{r.spec}'"
    code := code ++ (← bridge r entry descs m signature.params) ++ publicFunction r entry
    names := names ++ s!"#define lf_{entry.symbol} {publicName entry}\n"
  if code.isEmpty then return none
  return names ++ source ++ "\n#define LF_STRING(text) #text\n#define LF_PREFIXED(prefix, name) LF_STRING(prefix) name\n" ++
    "#define LF_SYMBOL(name) LF_PREFIXED(__USER_LABEL_PREFIX__, name)\n\n" ++ code

end LeanC.Embed.Csimp
