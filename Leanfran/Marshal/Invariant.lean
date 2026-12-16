import Leanfran.Marshal.Bounds
import Lean
import Leanfran.Names

open Lean Meta

namespace Leanfran.Marshal

structure Invariant where
  field : String
  prop : String
  decider : Name
  args : Array Nat
  deriving Inhabited

def ppProp (strip : Name) (e : Lean.Expr) : MetaM String := do
  let f ← withTheReader Core.Context (fun c => { c with currNamespace := strip, openDecls := [] }) <|
    withOptions (fun o => o.setBool `pp.piBinderTypes false |>.setBool `pp.funBinderTypes false) (ppExpr e)
  return toString f

def ppType (e : Lean.Expr) : MetaM String := do
  return toString (← withOptions (fun o => o.setBool `pp.fullNames true) (ppExpr e))

def slotOf : Compiler.LCNF.CtorFieldInfo → String × Nat
  | .object i _ => ("obj", i)
  | .usize i => ("usize", i)
  | .scalar sz off ty =>
    let s := match ty.constName?, sz with
      | some ``Float, _ => "f64"
      | some ``Float32, _ => "f32"
      | _, 1 => "u8"
      | _, 2 => "u16"
      | _, 4 => "u32"
      | _, _ => "u64"
    (s, off)
  | _ => ("none", 0)

def deciderName (root : Name) (ident ctor field : String) : Name :=
  .str (.str (.str root ident) ctor) (field ++ "_decide")

def freshDeciderName (n : Name) : MetaM Name := do
  let env ← getEnv
  if !env.contains n then return n
  let mut i := 2
  while env.contains (.num n i) do i := i + 1
  return .num n i

def compileDecider (name : Name) (args : Array Lean.Expr) (prop : Lean.Expr)
    (subject := "proposition") : MetaM Unit := do
  let dec ← try mkDecide prop
    catch _ => throwError "no `Decidable` instance for the {subject} `{prop}`"
  let value ← instantiateMVars (← mkLambdaFVars args dec)
  if value.hasFVar || value.hasMVar then throwError "the proposition `{prop}` depends on a proof field"
  let type ← inferType value
  addAndCompile (.defnDecl { name, levelParams := [], type, value, hints := .opaque, safety := .safe })

structure ProofConfig where
  root : Name
  bounds : Bounds
  reuse : Bool := false

/-- A proof field can constrain only preceding value fields. Their indices in
    the public descriptor exclude proofs, while the layout includes them. -/
def readProof (cfg : ProofConfig) (strip : Name) (ident ctor field : String)
    (args : Array Expr) (type : Expr) (external : Bool) :
    MetaM (Invariant × Array (Nat × (String × Int))) := do
  let type := type.headBeta
  let mut bounds := #[]
  for h : i in [:args.size] do
    if let some b ← schemaBound cfg.bounds args[i] type then
      bounds := bounds.push (i, b)
  let base := deciderName cfg.root ident ctor (sanitize field)
  let decider ← if cfg.reuse then pure base else freshDeciderName base
  unless external || (cfg.reuse && (← getEnv).contains decider) do
    compileDecider decider args type
  return ({ field, prop := ← ppProp strip type, decider, args := Array.range args.size }, bounds)

end Leanfran.Marshal
