import Lean

open Lean Meta

namespace Leanfran.Marshal

/-- The common fragment of the public type language, interpreted directly in
    each backend's descriptor type. Children are described in source order. -/
structure Constructors (δ : Type) where
  nat : δ
  int : δ
  bool : δ
  string : δ
  char : δ
  uint : Nat → δ
  sint : Nat → δ
  usize : δ
  isize : δ
  float : δ
  float32 : δ
  unit : δ
  list : δ → δ
  array : δ → δ
  prod : δ → δ → δ
  except : δ → δ → δ
  fin : Nat → δ

def reduceType (t : Expr) : MetaM Expr := do
  let t := (← whnfR (← instantiateMVars t)).consumeMData
  if t.isForall then throwError "function type `{t}`"
  if t.isSort then throwError "type argument `{t}`"
  return t

/-- Option is effectful because a nullable representation may reject the child type. -/
def builtin? [Monad m] [MonadLiftT MetaM m] [MonadError m] (d : Constructors δ)
    (describe : Expr → m δ) (option : δ → m δ) (c : Name) (args : Array Expr)
    (reduceFin := false) : m (Option δ) := do
  match c, args with
  | ``Nat, #[] => return some <| d.nat
  | ``Int, #[] => return some <| d.int
  | ``Bool, #[] => return some <| d.bool
  | ``String, #[] => return some <| d.string
  | ``Char, #[] => return some <| d.char
  | ``UInt8, #[] => return some <| d.uint 8
  | ``UInt16, #[] => return some <| d.uint 16
  | ``UInt32, #[] => return some <| d.uint 32
  | ``UInt64, #[] => return some <| d.uint 64
  | ``USize, #[] => return some <| d.usize
  | ``Int8, #[] => return some <| d.sint 8
  | ``Int16, #[] => return some <| d.sint 16
  | ``Int32, #[] => return some <| d.sint 32
  | ``Int64, #[] => return some <| d.sint 64
  | ``ISize, #[] => return some <| d.isize
  | ``Float, #[] => return some <| d.float
  | ``Float32, #[] => return some <| d.float32
  | ``Unit, #[] | ``PUnit, #[] => return some <| d.unit
  | ``List, #[a] => return some <| d.list (← describe a)
  | ``Array, #[a] => return some <| d.array (← describe a)
  | ``Option, #[a] => return some (← option (← describe a))
  | ``Prod, #[a, b] => return some <| d.prod (← describe a) (← describe b)
  | ``Except, #[e, a] => return some <| d.except (← describe e) (← describe a)
  | ``Fin, #[n] =>
    let bound ← (instantiateMVars n : MetaM Expr)
    let bound ← if reduceFin then reduce bound else pure bound
    let some v ← (evalNat bound).run | throwError "`Fin` with a bound that is not a literal: `{n}`"
    return some (d.fin v)
  | _, _ => return none

/-- A named type has a stable identity for sharing across modules. An alias
    of a subtype retains its own name, other definitions are transparent. -/
inductive NamedType where
  | named (name : Name) (type : Expr) (alias? : Option Name)
  | unfold (type : Expr)

def unsupportedNamed (c : Name) : Bool :=
  let unsupported := [``FloatArray, ``Thunk, ``Task, ``IO.Ref, ``Decidable,
    ``String.Pos.Raw, ``Substring.Raw, ``String.Slice]
  unsupported.contains c || [`Std, `Lean, `IO, `EStateM, `ST, `System].contains c.getRoot

def resolveNamed (c : Name) (t : Expr) : MetaM NamedType := do
  if t.hasFVar then throwError "type `{t}` of a type parameter"
  if c == ``ByteArray || unsupportedNamed c then
    throwError "unsupported type `{t}`"
  match (← getEnv).find? c with
  | some (.defnInfo _) =>
    let some u ← unfoldDefinition? t | throwError "unsupported type `{t}`"
    let u ← whnfR u
    if u.getAppFn.constName? == some ``Subtype then return .named ``Subtype u (some c)
    return .unfold u
  | some (.inductInfo _) => return .named c t none
  | _ => throwError "unsupported type `{t}`"

/-- The layout of a constructor whose fields a conversion can reach by an index. Lean stores the object fields that do
    not fit into one constructor object in a chain of further objects, which no conversion reads. -/
def ctorLayout (ctor : Name) : CoreM Compiler.LCNF.CtorLayout := do
  let layout ← Compiler.LCNF.getCtorLayout ctor
  if layout.fieldInfo.any (fun f => f matches .spilled ..) then
    throwError "constructor `{ctor}` has more than {maxCtorNumObjs} object fields"
  return layout

def constructor (ctor : Name) (args : Array Expr) (levels? : Option (List Level) := none) :
    MetaM (Compiler.LCNF.CtorLayout × Expr) := do
  let some (.ctorInfo ci) := (← getEnv).find? ctor | throwError "unknown constructor {ctor}"
  let layout ← ctorLayout ctor
  let type := match levels? with
    | none => ci.type
    | some levels => ci.type.instantiateLevelParams ci.levelParams levels
  return (layout, ← instantiateForall type args[:ci.numParams])

end Leanfran.Marshal
