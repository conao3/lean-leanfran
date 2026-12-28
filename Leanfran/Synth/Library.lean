import Lean

open Lean

namespace Leanfran.Synth

/-- How a primitive uses an argument. -/
inductive ArgKind where
  /-- A type, an instance or a proof, which is not evaluated. -/
  | skip
  | bool
  | int
  /-- A number that must be constant: an exponent or a width. -/
  | constant
  | str
  deriving BEq, Inhabited, Repr

/-- An operation that becomes nodes. `build` gets the nodes of the arguments that are not skipped. -/
structure Primitive (SortType Node Graph : Type) where
  args : Array ArgKind
  result : SortType
  build : Array Node → StateT Graph (Except String) Node
  /-- Whether only the code of a matcher may use it. -/
  matcherOnly : Bool := false

/-- Concrete operations keyed by the declaration reached after unfolding instances. -/
abbrev Table (S N G : Type) := Std.HashMap Name (Primitive S N G)

/-- Lean 4.37.1 primitive families. The target supplies the node builders and supported widths. -/
structure Primitives (S N G : Type) where
  natural : List (String × Primitive S N G)
  integer : List (String × Primitive S N G)
  boolean : List (String × Primitive S N G)
  text : List (String × Primitive S N G)
  bitVec : List (String × Primitive S N G)
  signedWidths : List Nat
  unsignedWidths : List Nat
  fixedWidth : Nat → Bool → List (String × Primitive S N G)
  extra : List (String × List (String × Primitive S N G)) := []

def primitiveTable (ops : Primitives S N G) : Table S N G :=
  let groups := [("Nat", ops.natural), ("Int", ops.integer), ("Bool", ops.boolean), ("String", ops.text),
    ("BitVec", ops.bitVec)] ++ ops.extra ++
    ops.signedWidths.map (fun w => (s!"Int{w}", ops.fixedWidth w true)) ++
    ops.unsignedWidths.map (fun w => (s!"UInt{w}", ops.fixedWidth w false))
  .ofList <| groups.flatMap fun (type, entries) => entries.map fun (op, prim) =>
    (Name.mkStr (Name.mkSimple type) op, prim)

/-- Checks that every primitive is a constant whose explicit type agrees with the table. -/
def checkPrimitives (primitives : Table S N G) (resultKind : S → ArgKind) (numberTypes : List String) : CoreM Unit := do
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
      let expected := resultKind prim.result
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

end Leanfran.Synth
