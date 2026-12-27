import Lean.Elab.Do.Basic
import Lean.Elab.Do.InferControlInfo
import Lean.Elab.Term
import Lean.Meta.Coe
import Lean.Meta.Instances

open Lean Meta

namespace Leanfran.Check

/-- Where a module may change how Lean reads the code of the translated definitions. -/
structure Reading where
  /-- The modules of Lean and of the models of the language. -/
  ours : Name → Bool
  /-- The other modules whose syntax is checked. -/
  blocks : Name → Bool

private def Reading.declares (r : Reading) (env : Environment) (n : Name) : Bool :=
  match env.getModuleIdxFor? n with
  | some index => r.ours env.header.moduleNames[index.toNat]!
  | none => true

private def entryOf : ScopedEnvExtension.Entry α → α
  | .global a | .scoped _ a => a

private def keyed (attr : KeyedDeclsAttribute γ) (env : Environment) (index : ModuleIdx) : Array Name :=
  (attr.ext.ext.getModuleEntries env index).map fun e => (entryOf e).key

private def elaborated (env : Environment) (index : ModuleIdx) : Array Name :=
  keyed Elab.macroAttribute env index ++ keyed Elab.Term.termElabAttribute env index ++
    keyed Elab.Do.doElemElabAttribute env index ++ keyed Elab.Do.controlInfoElemAttribute env index ++
    keyed Elab.Command.commandElabAttribute env index

private def proofCategories : List Name := [`tactic, `conv]

private def inProofs (env : Environment) (kind : Name) : Bool :=
  let categories := (Parser.parserExtension.getState env).categories
  proofCategories.any fun category => (categories.find? category).any (·.kinds.contains kind)

/-- The first tokens of a parser, or `none` when it starts with something else. -/
private partial def firstTokens (e : Expr) : Option (List String) :=
  let e := e.consumeMData
  let arg := fun (n : Nat) => e.getAppArgs[n]?.getD default
  match e.getAppFn.constName? with
  | some ``ParserDescr.symbol | some ``ParserDescr.nonReservedSymbol =>
    match arg 0 with
    | .lit (.strVal s) => some [s.trimAscii.toString]
    | _ => none
  | some ``ParserDescr.node => firstTokens (arg 2)
  | some ``ParserDescr.trailingNode => firstTokens (arg 3)
  | some ``ParserDescr.nodeWithAntiquot => firstTokens (arg 2)
  | some ``ParserDescr.unary => if isName (arg 0) `atomic || isName (arg 0) `patternIgnore then firstTokens (arg 1) else none
  | some ``ParserDescr.binary =>
    if isName (arg 0) `orelse then return (← firstTokens (arg 1)) ++ (← firstTokens (arg 2))
    else if isName (arg 0) `andthen then firstTokens (arg 1)
    else none
  | _ => none
where
  isName (e : Expr) (n : Name) : Bool := e.name? == some n

private def parsers (env : Environment) (index : ModuleIdx) : Array (Name × Name) :=
  (Parser.parserExtension.ext.getModuleEntries env index).filterMap fun e => match entryOf e with
    | .parser category decl .. => some (category, decl)
    | _ => none

private def descr (env : Environment) (decl : Name) : Bool × Option (List String) :=
  match (env.find? decl).bind (·.value? (allowOpaque := true)) with
  | some value => (!value.getAppFn.isConstOf ``ParserDescr.trailingNode, firstTokens value)
  | none => (true, none)

/-- The categories with the first tokens of their leading and of their trailing parsers. -/
abbrev Tokens := Std.HashSet (Name × Bool × String)

def Reading.tokens (r : Reading) (env : Environment) : IO Tokens := do
  let mut tokens : Tokens := {}
  for (category, c) in (← Parser.builtinParserCategoriesRef.get).toList do
    for (token, _) in c.tables.leadingTable.toList do tokens := tokens.insert (category, true, token.getString!)
    for (token, _) in c.tables.trailingTable.toList do tokens := tokens.insert (category, false, token.getString!)
  for index in [0:env.header.moduleNames.size] do
    unless r.ours env.header.moduleNames[index]! do continue
    for (category, decl) in parsers env index do
      let (leading, first) := descr env decl
      for token in first.getD [] do tokens := tokens.insert (category, leading, token)
  return tokens

private def opening : List String := ["(", "[", "{", "⟨"]

private def parsed (tokens : Tokens) (env : Environment) (index : ModuleIdx) : Option Name :=
  (parsers env index).findSome? fun (category, decl) =>
    let (leading, first) := descr env decl
    let overlaps := fun (token : String) =>
      tokens.contains (category, leading, token) || opening.any fun b => token != b && token.startsWith b
    if !proofCategories.contains category && first.all (·.any overlaps) then some decl else none

private def coercionClasses : List Name := [``Coe, ``CoeTC, ``CoeOut, ``CoeOTC, ``CoeHead, ``CoeHTC, ``CoeTail, ``CoeHTCT,
  ``CoeDep, ``CoeT, ``CoeFun, ``CoeSort]

/-- An instance of a module that changes a coercion between types of `r.ours`. -/
def Reading.coercion (r : Reading) (modules : Array Name) : MetaM (Option (Name × Name)) := do
  let env ← getEnv
  let state := instanceExtension.getState env
  let mut found := #[]
  for (name, _) in state.instanceNames.toList do
    let some index := env.getModuleIdxFor? name | continue
    let module := env.header.moduleNames[index.toNat]!
    unless modules.contains module do continue
    let some info := env.find? name | continue
    let target := info.type.getForallBody
    unless target.getAppFn.constName?.any coercionClasses.contains do continue
    unless target.getUsedConstants.all (r.declares env) do continue
    found := found.push (name, module)
  if found.isEmpty then return none
  for (name, module) in found do
    let some info := env.find? name | continue
    let changes ← withoutModifyingEnv do
      for (other, _) in found do
        modifyEnv (instanceExtension.modifyState · (·.eraseCore other))
      forallTelescope info.type fun _ target => do
        let args := target.getAppArgs
        let some source := args[0]? | return false
        withLocalDeclD `x source fun x => do
          if target.isAppOf ``CoeFun then return (← coerceToFunction? x).isSome
          if target.isAppOf ``CoeSort then return (← coerceToSort? x).isSome
          let some result := args.back? | return false
          if let .some _ ← coerceSimple? x result then return true
          return false
    if changes then return some (name, module)
  return none

/-- The modules that `module` imports, and `module`. -/
private def imported (env : Environment) (module : Name) : Array Name := Id.run do
  let mut todo := [module]
  let mut seen : NameSet := {}
  let mut found := #[]
  while let m :: rest := todo do
    todo := rest
    if seen.contains m then continue
    seen := seen.insert m
    let some index := env.getModuleIdx? m | continue
    found := found.push m
    todo := (env.header.moduleData[index.toNat]!.imports.map (·.module)).toList ++ todo
  return found

/-- What a module that `module` imports changes in the syntax of Lean and of the models of the language. -/
def Reading.change (r : Reading) (tokens : Tokens) (module : Name) : MetaM (Option String) := do
  let env ← getEnv
  let modules := (imported env module).filter r.blocks
  for m in modules do
    let some index := env.getModuleIdx? m | continue
    if let some kind := (elaborated env index).find? fun kind => r.declares env kind && !inProofs env kind then
      return s!"{m} changes the meaning of the syntax {kind}"
    if let some decl := parsed tokens env index then
      return s!"the syntax {decl} of {m} overlaps the syntax of Lean"
  if let some (inst, m) ← r.coercion modules then
    return s!"the instance {inst} of {m} changes a coercion between standard types"
  return none

end Leanfran.Check
