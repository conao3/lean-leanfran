import LeanSql.Machine
import Leanfran.Names

/-! The operations of Lean 4.37.1 that become nodes of the graph, and the reasons for those that do not.

The table has only concrete functions such as `Int32.add`, never `HAdd.hAdd` or another method of a class. The machine
unfolds a method to the function of its instance, so an instance of the user is evaluated by its own definition. -/

open Lean

namespace LeanSql.Domain

private def p (args : Array ArgKind) (result : IrSort) (build : Array NodeId → Build NodeId) : Primitive :=
  {args, result, build}

private def int1 (f : NodeId → Build NodeId) : Primitive := p #[.int] .int fun args => f args[0]!

private def int2 (f : NodeId → NodeId → Build NodeId) (result : IrSort := .int) : Primitive :=
  p #[.int, .int] result fun args => f args[0]! args[1]!

private def str2 (f : NodeId → NodeId → Build NodeId) (result : IrSort := .bool) : Primitive :=
  p #[.str, .str] result fun args => f args[0]! args[1]!

/-- The largest exponent of a power, also of a constant. -/
def maxExponent : Nat := 1024

/-- An operation that only the code of a matcher may use. -/
private def inMatcher (p : Primitive) : Primitive := {p with matcherOnly := true}

/-- `a ^ n` for a constant `n`; `reduce` is applied to every product. -/
private def power (reduce : NodeId → Build NodeId := pure) : Primitive := p #[.int, .constant] .int fun args => do
  let some n ← Build.constInt? args[1]! | throw "an exponent is not constant"
  if n > maxExponent then throw s!"uses a power with the exponent {n}; the limit is {maxExponent}"
  if let some base ← Build.constInt? args[0]! then
    if base.natAbs ≤ 1 || n.toNat * (base.natAbs.log2 + 1) ≤ maxIntervalBits then
      return ← reduce (← Build.constInt (if base == 1 then 1 else if base == 0 && n > 0 then 0
        else if base == -1 then (if n % 2 == 0 then 1 else -1) else base ^ n.toNat))
  let mut out ← reduce (← Build.constInt 1)
  for _ in [0:n.toNat] do out ← reduce (← Build.mul out args[0]!)
  return out

private def absolute (a : NodeId) : Build NodeId := do
  let iv := (← Build.info a).iv
  if iv.lo ≥ 0 then return a
  if iv.hi ≤ 0 then return ← Build.neg a
  Build.intMax a (← Build.clampNat (← Build.neg a))

/-- The Euclidean quotient. It is the truncated one for a dividend that is not negative, whose SQL is shorter. -/
private def quotient (a b : NodeId) : Build NodeId := do
  if (← Build.info a).iv.lo ≥ 0 then Build.tdiv a b else Build.ediv a b

/-- The Euclidean remainder, as `quotient`. -/
private def remainder (a b : NodeId) : Build NodeId := do
  if (← Build.info a).iv.lo ≥ 0 then Build.tmod a b else Build.emod a b

private def comparisons : List (String × Primitive) := [
  ("decEq", int2 Build.equal .bool), ("decLt", int2 Build.decideLt .bool), ("decLe", int2 Build.decideLe .bool)]

private def natural : List (String × Primitive) := comparisons ++ [
  ("add", int2 Build.add),
  ("sub", int2 fun a b => do Build.clampNat (← Build.sub a b)),
  ("mul", int2 Build.mul),
  ("div", int2 quotient),
  ("mod", int2 remainder),
  ("pow", power),
  ("pred", int1 fun a => do Build.clampNat (← Build.sub a (← Build.constInt 1))),
  ("min", int2 Build.intMin),
  ("max", int2 Build.intMax),
  ("beq", int2 Build.equal .bool),
  ("ble", int2 Build.decideLe .bool),
  ("blt", int2 Build.decideLt .bool)]

private def integer : List (String × Primitive) := comparisons ++ [
  ("add", int2 Build.add),
  ("sub", int2 Build.sub),
  ("mul", int2 Build.mul),
  ("neg", int1 Build.neg),
  ("tdiv", int2 Build.tdiv),
  ("tmod", int2 Build.tmod),
  ("ediv", int2 quotient),
  ("emod", int2 remainder),
  ("pow", power),
  ("toNat", int1 Build.clampNat),
  ("natAbs", int1 absolute)]

private def boolean : List (String × Primitive) := [
  ("not", p #[.bool] .bool fun args => Build.not args[0]!),
  ("xor", p #[.bool, .bool] .bool fun args => do Build.not (← Build.boolEq args[0]! args[1]!)),
  ("beq", p #[.bool, .bool] .bool fun args => Build.boolEq args[0]! args[1]!),
  ("decEq", p #[.bool, .bool] .bool fun args => Build.boolEq args[0]! args[1]!)]

private def text : List (String × Primitive) := [
  ("decEq", str2 Build.strEq),
  ("decidableLT", str2 Build.strLt),
  ("decLE", str2 Build.strLe),
  ("append", str2 Build.strAppend .string),
  ("length", p #[.str] .int fun args => Build.strCharLen args[0]!),
  ("utf8ByteSize", p #[.str] .int fun args => Build.strByteLen args[0]!),
  ("isEmpty", p #[.str] .bool fun args => do Build.strEq args[0]! (← Build.constStr ""))]

/-- The operations of a fixed-width type. The result of the exact operation is wrapped to the width. -/
private def fixedWidth (w : Nat) (signed : Bool) : List (String × Primitive) :=
  let wrap := Build.wrap w signed
  let wrapped (f : NodeId → NodeId → Build NodeId) : Primitive := int2 fun a b => do wrap (← f a b)
  let other := if signed then "UInt" else "Int"
  let common := comparisons ++ [
    ("add", wrapped Build.add),
    ("sub", wrapped Build.sub),
    ("mul", wrapped Build.mul),
    ("neg", int1 fun a => do wrap (← Build.neg a)),
    ("pow", power wrap),
    ("ofNat", int1 wrap),
    ("ofInt", int1 wrap)]
  let widths := ([8, 16, 32] ++ if signed then [64] else []).filter (· != w)
  let casts := widths.map fun v => (s!"to{if signed then "Int" else "UInt"}{v}", int1 (Build.wrap v signed))
  let own := if signed then [
      ("div", wrapped Build.tdiv),
      ("mod", wrapped Build.tmod),
      ("abs", int1 fun a => do wrap (← absolute a)),
      ("toInt", int1 pure),
      ("toNatClampNeg", int1 Build.clampNat),
      ("ofIntClamp", int1 fun a => do
        let {lo, hi} := Interval.signedBounds w
        Build.intMax (← Build.constInt lo) (← Build.intMin a (← Build.constInt hi))),
      ("ofIntLE", p #[.int, .skip, .skip] .int fun args => wrap args[0]!)]
    else [
      ("div", wrapped quotient),
      ("mod", wrapped remainder),
      ("toNat", int1 pure),
      ("ofNatLT", p #[.int, .skip] .int fun args => wrap args[0]!)]
  let reinterpreted := if signed && w == 64 then [("ofUInt64", inMatcher (int1 pure))] else
    [(s!"to{other}{w}", int1 (Build.wrap w !signed))] ++
      if signed then [(s!"ofUInt{w}", int1 wrap)] else [("ofBitVec", inMatcher (int1 pure))]
  common ++ casts ++ own ++ reinterpreted

/-- Lean compiles a match of a signed number with literals to comparisons of its `BitVec`. The value of a `BitVec` is
the unsigned number of its bits, but that of a `BitVec 64` is the signed one, which fits in the types of SQL. Only the
code of a matcher may use these operations, and no other operation of a `BitVec` or a `UInt64` has a translation, so that
no code depends on the choice. -/
private def bitVec : List (String × Primitive) := [
  ("decEq", inMatcher <| p #[.constant, .int, .int] .bool fun args => do
    discard <| width args[0]!
    Build.equal args[1]! args[2]!),
  ("ofNat", inMatcher <| p #[.constant, .int] .int fun args => do
    let w ← width args[0]!
    Build.wrap w (w == 64) args[1]!)]
where
  /-- The width of a `BitVec`, which is that of a fixed-width type. -/
  width (node : NodeId) : Build Nat := do
    let some w ← Build.constInt? node | throw "the width of a `BitVec` is not constant"
    unless [8, 16, 32, 64].contains w do throw s!"uses a `BitVec` of {w} bits, which has no SQL representation"
    return w.toNat

private def signedWidths : List Nat := [8, 16, 32, 64]
private def unsignedWidths : List Nat := [8, 16, 32]

/-- Every primitive with its full name. -/
def primitives : List (Name × Primitive) :=
  let named (type : String) (entries : List (String × Primitive)) := entries.map fun (op, prim) =>
    (Name.mkStr (Name.mkSimple type) op, prim)
  named "Nat" natural ++ named "Int" integer ++ named "Bool" boolean ++ named "String" text ++ named "BitVec" bitVec ++
    named "UInt64" [("ofBitVec", inMatcher (int1 pure))] ++
    signedWidths.flatMap (fun w => named s!"Int{w}" (fixedWidth w true)) ++
    unsignedWidths.flatMap (fun w => named s!"UInt{w}" (fixedWidth w false))

private def table : Std.HashMap Name Primitive := .ofList primitives

private def signedTypes : List String := signedWidths.map (s!"Int{·}")
private def unsignedTypes : List String := unsignedWidths.map (s!"UInt{·}")
private def numberTypes : List String := ["Nat", "Int"] ++ signedTypes ++ unsignedTypes

private def bitwise : List String :=
  ["land", "lor", "xor", "not", "lnot", "complement", "shiftLeft", "shiftRight", "testBit", "log2", "bitwise"]

private def floating : String := "floating point has no exact SQL translation"
private def unsigned64 : String := "no SQL integer type holds the values of `UInt64`"
private def platform : String := "its width depends on the platform"
private def bits : String := "bitwise operations and shifts have no SQL translation"
private def noText : String := "only comparisons, `++`, `length`, `utf8ByteSize` and `isEmpty` of strings have an SQL translation"
private def noDigits : String := "the text of a number has no SQL translation"

/-- Why a function of the library has no SQL translation. -/
def reason? (name : Name) : Option String :=
  match (privateToUserName name).components with
  | root :: rest =>
    let root := root.toString
    let op := (rest.head?.map (·.toString)).getD ""
    match root with
    -- The machine evaluates the comparison.
    | "String" | "Substring" => if root == "String" && op == "compare" then none else some noText
    | "Char" => some "a `Char` has no SQL representation"
    | "BitVec" =>
      -- The code of such a match reads the number in the `BitVec`.
      if op == "casesOn" then some "a match of a fixed-width number has no negative literals in SQL; match on its `toInt`"
      else some "a `BitVec` has no SQL representation"
    | "Float" | "Float32" => some floating
    | "UInt64" => if op == "casesOn" then none else some unsigned64
    | "USize" | "ISize" | "System" => some platform
    | "Array" | "ByteArray" | "FloatArray" | "Vector" | "Subarray" => some "the length of the value is dynamic"
    | "IO" | "ST" | "EST" | "EIO" | "BaseIO" => some "`IO` has side effects"
    | "panic" | "panicCore" | "panicWithPos" | "panicWithPosWithDecl" => some "it may panic"
    | _ =>
      if root != "Bool" && !numberTypes.contains root then none
      else if root != "Bool" && bitwise.contains op then some bits
      else match op with
        | "toUInt64" | "ofUInt64" => some unsigned64
        | "toUSize" | "toISize" => some platform
        | "toFloat" | "toFloat32" => some floating
        | "toBitVec" | "toFin" | "ofBitVec" | "ofFin" => some "the representation of a number has no SQL translation"
        | "repr" | "toDigits" => some noDigits
        | _ => none
  | [] => none

/-- The field of `IntN` is the `UIntN` with the same bits, and that of `UIntN` is a `BitVec`. Only a matcher reads it. -/
def view? (type : Name) : Option (NodeId → Build NodeId) :=
  let find (prefix_ : String) (widths : List Nat) := widths.find? fun w => type == Name.mkSimple s!"{prefix_}{w}"
  match find "Int" signedWidths, find "UInt" (64 :: unsignedWidths) with
  | some w, _ => some (if w == 64 then pure else Build.wrap w false)
  | none, some _ => some pure
  | none, none => none

/-- Types with values of the graph, or without any, whose constructors and fields the machine does not evaluate. -/
def isOpaque (type : Name) : Bool :=
  let name := type.toString
  signedTypes.contains name || unsignedTypes.contains name ||
    ["String", "Char", "BitVec", "UInt64", "USize", "ISize", "Float", "Float32", "Array", "ByteArray"].contains name

/-- The modules of Lean's own library: those with the root `Init`, `Std` or `Lean` whose file is in the toolchain. A
package can have a module with such a name too, and its definitions are the user's. -/
private def libraryModules (env : Environment) : IO (Std.HashSet Nat) := do
  let dir ← IO.FS.realPath (← getLibDir (← findSysroot))
  let path ← searchPathRef.get
  let mut modules := {}
  for mod in env.header.moduleNames, idx in [0:env.header.moduleNames.size] do
    unless [`Init, `Std, `Lean].contains mod.getRoot do continue
    let some file ← path.findModuleWithExt "olean" mod | continue
    if dir.components.isPrefixOf (← IO.FS.realPath file).components then modules := modules.insert idx
  return modules

/-- The definition that the compiler made for the recursion of a function. Compiled code uses any definition with this
name, so one that somebody wrote is a reason to reject the function. Only a written one has a position in a file. -/
def twin? (env : Environment) (name : Name) : Except String (Option DefinitionVal) := do
  let twin := Compiler.mkUnsafeRecName name
  let some info := env.find? twin | return none
  if let .defnInfo d := info then
    let written := (declRangeExt.find? (level := .exported) env twin).isSome ||
      (declRangeExt.find? (level := .server) env twin).isSome
    if d.safety == .partial && !written && env.getModuleIdxFor? twin == env.getModuleIdxFor? name &&
        (Compiler.getImplementedBy? env twin).isNone && (getExternAttrData? env twin).isNone then
      return some d
  throw "it uses a hand-written _unsafe_rec definition"

/-- The definitions outside the library that the values of `roots` contain, with those of their values, and `roots`. -/
partial def reachable (env : Environment) (isLibrary : Name → Bool) (roots : List Name) (seen : NameSet := {}) : NameSet :=
  match roots with
  | [] => seen
  | name :: roots =>
    if seen.contains name || isLibrary name then reachable env isLibrary roots seen
    else
      let value (name : Name) : List Name := match env.find? name with
        -- The value of a mutual structural recursion does not name the other functions of its block.
        | some (.defnInfo d) => d.all ++ d.value.getUsedConstants.toList
        | _ => []
      reachable env isLibrary (value name ++ value (Compiler.mkUnsafeRecName name) ++ roots) (seen.insert name)

/-- Whether `impl` is the function that Lean made for `T.ctorIdx`: it reads the number of the constructor from the value. -/
private def readsConstructor (env : Environment) (name impl : Name) : Bool :=
  isCtorIdxCore? env name |>.any fun _ =>
    impl == .str name "_impl" && match env.find? impl with
      | some (.defnInfo d) => d.value.getForallBody.getLambdaBody.getAppFn.isConstOf ``getObjTagNat
      | _ => false

/-- Why the compiled code of a function of the user is not its definition. -/
private def substituted? (env : Environment) (name : Name) : Option String :=
  if let some impl := Compiler.getImplementedBy? env name then
    if readsConstructor env name impl then none else some "`implemented_by` replaces it in compiled code"
  else if (getExternAttrData? env name).isSome then some "it is an `extern` function"
  else none

/-- The axioms that proofs of Lean's library use. They have no part in the evaluation. -/
def allowedAxioms : List Name := [``propext, ``Quot.sound, ``Classical.choice]

/-- The constants that a `csimp` lemma outside Lean's library replaces in compiled code, with the reason to reject them.

Lean does not store a `local csimp` lemma, so every equation of two constants may be one. It is no problem while the
compiled code of the other constant is its definition, because the two are equal then. -/
private def replacedByCSimp (env : Environment) (isLibrary : Name → Bool) (modules : Std.HashSet Nat) :
    CoreM (NameMap String) := do
  let mut out : NameMap String := {}
  let mut equations : Array (Name × Name × Name) := #[]
  for data in env.header.moduleData, idx in [0:env.header.moduleData.size] do
    if modules.contains idx then continue
    for entry in Compiler.CSimp.ext.ext.getModuleEntries env idx do
      match entry with
      | .global e | .scoped _ e => out := out.insert e.fromDeclName "a `csimp` lemma replaces it in compiled code"
    for name in data.constNames do
      let some info := env.find? name | continue
      if let some (_, .const a _, .const b _) := info.type.eq? then equations := equations.push (name, a, b)
  let mut pending := equations
  repeat
    let mut rest := #[]
    for (lemma, a, b) in pending do
      if out.contains a then continue
      let trusted (n : Name) : Bool := (substituted? env n).isNone && !out.contains n &&
        (twin? env n matches .ok _) && !((env.find? n).any fun info => info.isUnsafe || info matches .opaqueInfo _)
      let sound := (← collectAxioms lemma).all allowedAxioms.contains
      if sound && (reachable env isLibrary [b]).toList.all trusted && !out.contains b then rest := rest.push (lemma, a, b)
      else out := out.insert a s!"the lemma `{privateToUserName lemma}` may replace it in compiled code as a `csimp` lemma"
    if rest.size == pending.size then break
    pending := rest
  return out

/-- The knowledge about constants for the machine. A user's function whose compiled code is not its definition is
rejected, because the tests and the theorems would be about different functions. The search path of Lean must be set. -/
def library : CoreM Library := do
  let env ← getEnv
  let modules ← libraryModules env
  let isLibrary (name : Name) : Bool := (env.getModuleIdxFor? name).any fun idx => modules.contains idx.toNat
  let replaced ← replacedByCSimp env isLibrary modules
  let isInstance := Meta.isInstanceCore env
  let isMatcher (name : Name) : Bool := (Meta.Match.Extension.getMatcherInfo? env name).isSome
  return {
    primitive? := table.get?
    view?
    isOpaque
    isLibrary
    isMatcher
    isGlue := fun name => isInstance name || env.isProjectionFn name || name.isInternalDetail || isMatcher name
    isProjection := fun name =>
      env.isProjectionFn name || ["toNat", "toBitVec", "toFin", "val"].contains (Leanfran.componentString name)
    replaced? := replaced.find?
    twin? := twin? env
    rejected? := fun name =>
      if let some reason := replaced.find? name then some reason
      else if (env.find? name).any (·.isUnsafe) then some "it is `unsafe`"
      else if isLibrary name then if isInstance name then none else reason? name
      else substituted? env name }

/-- Checks that every primitive is a constant whose explicit type agrees with the table. -/
def checkPrimitives : CoreM Unit := do
  for (name, prim) in primitives do
    let some info := (← getEnv).find? name | throwError "the primitive `{name}` does not exist"
    let check : MetaM Unit := Meta.forallBoundedTelescope info.type prim.args.size fun xs result => do
      unless xs.size == prim.args.size do
        throwError "the primitive `{name}` has {xs.size} arguments instead of {prim.args.size}"
      for x in xs, kind in prim.args do
        let type ← Meta.whnfR (← Meta.inferType x)
        unless kindOf type == (if kind == .constant then .int else kind) do
          throwError "the primitive `{name}` has an argument of the type `{type}`"
      let result ← Meta.whnfR result
      let sort := if result.isAppOf ``Decidable then ArgKind.bool else kindOf result
      let expected : ArgKind := match prim.result with
        | .bool => .bool
        | .int => .int
        | .string => .str
      unless sort == expected do throwError "the primitive `{name}` has the result type `{result}`"
    check.run'
where
  kindOf (type : Expr) : ArgKind :=
    if type.isAppOfArity ``BitVec 1 || type.isConstOf ``UInt64 then .int else
    match type.constName? with
    | some ``Bool => .bool
    | some ``String => .str
    | some name => if numberTypes.contains name.toString then .int else .skip
    | none => .skip

end LeanSql.Domain
