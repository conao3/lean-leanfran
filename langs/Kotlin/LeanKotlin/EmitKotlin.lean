import Lean
import Leanfran.IR.Analysis
import Leanfran.Names

/-! Lean IR to private Kotlin objects. `LeanKotlin.Generate` writes the public functions that call them. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanKotlin

def leanTarget (env : Environment) (c : Name) : Name :=
  let target := Leanfran.csimpTarget env c
  if (Leanfran.Csimp.target? env "kotlin" target).isSome then c else target

def liveParam (p : Param) : Bool := !(p.ty.isErased || p.ty.isVoid)

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

def line (level : Nat) (s : String) : String :=
  String.ofList (List.replicate (4 * level) ' ') ++ s ++ "\n"

namespace Emit

/-- The names that the IR code uses, and their aliases without the prefix `Lf_`. -/
def imports : List (String × String) :=
  [("io.github.conao3.leanfran.rt.Rt", "Rt"), ("kotlin.AssertionError", "AssertionError"), ("kotlin.Int", "Int"),
    ("kotlin.jvm.JvmStatic", "JvmStatic")]

/-- Small unsigned integers are zero-extended `Int` values and `UInt32` is its bit pattern, as in the shared runtime. -/
def kotlinType : IRType → Except String String
  | .uint8 | .uint16 | .uint32 => pure "Lf_Int"
  | ty => throw s!"unsupported IR type {repr ty}"

def literal (ty : IRType) (n : Nat) : Except String String := do
  discard <| kotlinType ty
  let bits := match ty with | .uint8 => 8 | .uint16 => 16 | _ => 32
  let n := n % 2 ^ bits
  -- A hexadecimal literal from 2^31 is a Long.
  return if n < 2 ^ 31 then toString n else s!"0x{String.ofList (Nat.toDigits 16 n)}.toInt()"

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl

/-- The JVM limits the constant pool of a class, so an object has at most 200 functions. -/
def owner (i : Nat) : String := s!"Ir{i / 200}"

def Plan.method (p : Plan) (n : Name) : String :=
  let i := p.index[n]!
  s!"{owner i}.f{i}"

private def argument : Arg → Except String String
  | .var x => pure s!"x{x.idx}"
  | .erased => throw "unsupported erased argument"

private def expression (p : Plan) (ty : IRType) : IR.Expr → Except String String
  | .lit (.num n) => literal ty n
  | .ctor info _ => literal ty info.cidx
  | .fap c ys => do
    let some d := p.decls[c]? | throw s!"unknown function {c}"
    let args ← ((d.params.zip ys).filter (liveParam ·.1)).mapM (argument ·.2)
    return s!"{p.method c}({joinArgs args})"
  | _ => throw "unsupported IR expression"

private partial def body (p : Plan) (level : Nat) (b : FnBody) : Except String String := do
  match b with
  | .vdecl x ty e k =>
    return line level s!"val x{x.idx}: {← kotlinType ty} = {← expression p ty e}" ++ (← body p level k)
  | .case _ x ty alts =>
    discard <| kotlinType ty
    let mut out := line level s!"when (x{x.idx}) \{"
    let mut total := false
    for alt in alts do
      let label := match alt with
        | .ctor info _ => toString info.cidx
        | .default _ => "else"
      total := total || label == "else"
      out := out ++ line (level + 1) (label ++ " -> {") ++ (← body p (level + 2) alt.body) ++ line (level + 1) "}"
    unless total do out := out ++ line (level + 1) "else -> throw Lf_AssertionError()"
    return out ++ line level "}"
  | .ret a => return line level s!"return {← argument a}"
  | .unreachable => return line level "throw Lf_AssertionError()"
  | .jdecl .. | .jmp .. => throw "unsupported join point"
  | _ => throw "unsupported IR statement"

private def function (env : Environment) (p : Plan) (i : Nat) (d : Decl) : Except String String := do
  let live := d.params.filter liveParam
  let params ← live.mapM fun q => return s!"x{q.x.idx}: {← kotlinType q.ty}"
  let code ← match d with
    | .fdecl _ _ _ b _ => body p 3 b
    | .extern f .. =>
      let some symbol := externSymbol env f | throw "extern without a C symbol"
      pure <| line 3 s!"return Lf_Rt.{symbol}({joinArgs (live.map fun q => s!"x{q.x.idx}")})"
  return line 2 "@Lf_JvmStatic" ++
    line 2 s!"fun f{i}({joinArgs params}): {← kotlinType d.resultType} \{" ++ code ++ line 2 "}"

/-- Whether a call in the body of `d` reaches `d` again. -/
private def recursive (env : Environment) (exports : Std.HashMap String Name) (d : Decl) : Except String Bool := do
  let .fdecl _ _ _ b _ := d | return false
  return (← collect env exports (Leanfran.Csimp.calls b)).any (·.name == d.name)

structure Output where
  /-- The private objects that hold the IR functions, indented as members of the facade. -/
  code : String
  functions : Array (Name × String)
  externs : Array String
  /-- The qualified name of the function of a declaration, inside the facade. -/
  method : Name → String

def generate (env : Environment) (roots : Array Name) (runtimeExterns : Array String) : Except String Output := do
  let exports := exportedFns env
  let decls := (← collect env exports roots).qsort fun a b => Name.lt a.name b.name
  let externs := (← externsOf (fun _ => false) env exports decls).qsort (· < ·)
  let missing := externs.filter (!runtimeExterns.contains ·)
  unless missing.isEmpty do throw s!"externs not in the runtime: {joinArgs missing}"
  let mut p : Plan := {index := {}, decls := {}}
  for (d, i) in decls.zipIdx do
    p := {index := p.index.insert d.name i, decls := p.decls.insert d.name d}
  let mut code := ""
  for (d, i) in decls.zipIdx do
    let text ← (do
      if let .extern f .. := d then
        if ((externSymbol env f).bind (exports[·]?)).isSome then throw "unsupported extern of a Lean export"
      if ← recursive env exports d then throw "unsupported recursion"
      function env p i d).mapError (s!"{d.name}: {·}")
    let start := if i % 200 == 0 then "\n" ++ line 1 s!"private object {owner i} \{" else "\n"
    let stop := if i % 200 == 199 || i + 1 == decls.size then line 1 "}" else ""
    code := code ++ start ++ text ++ stop
  let functions := decls.filterMap fun
    | .fdecl n .. => some (n, p.method n)
    | _ => none
  return {code, functions, externs, method := p.method}

end Emit

end LeanKotlin
