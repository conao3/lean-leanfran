import Lean
import Leanfran.IR.Analysis

/-! The C++ of names, types and literals, and the functions that need a trampoline. -/

open Lean Lean.IR
open Leanfran.IRAnalysis

namespace LeanCpp.Emit

/-- Erased parameters and the state token have no C++ parameter. -/
def liveType (t : IRType) : Bool := !(t.isErased || t.isVoid)

def liveParam (p : Param) : Bool := liveType p.ty

def joinArgs (xs : Array String) : String := ", ".intercalate xs.toList

def rt (s : String) : String := "::leanfran::rt::" ++ s

def objType : String := rt "Obj"

def typeName : IRType → Except String String
  | .float => pure "double"
  | .float32 => pure "float"
  | .uint8 => pure "::std::uint8_t"
  | .uint16 => pure "::std::uint16_t"
  | .uint32 => pure "::std::uint32_t"
  | .uint64 => pure "::std::uint64_t"
  | .usize => pure "::std::size_t"
  | .object | .tobject | .tagged | .erased | .void => pure objType
  | .struct .. | .union .. => throw "struct and union values are not supported"

private def octal (b : UInt8) : String :=
  let digit (n : Nat) := (Char.ofNat (48 + n)).toString
  "\\" ++ digit (b.toNat / 64) ++ digit (b.toNat / 8 % 8) ++ digit (b.toNat % 8)

/-- `?` is escaped because of trigraphs in the literals. Three octal digits end an escape. -/
private def escapeByte (b : UInt8) : String :=
  let c := Char.ofNat b.toNat
  if b < 32 || b ≥ 127 || c == '?' || c == '"' || c == '\\' then octal b else c.toString

def quote (bytes : ByteArray) : String :=
  bytes.foldl (fun s b => s ++ escapeByte b) "\"" ++ "\""

/-- Compilers are only required to support literals of 65536 bytes. -/
private def chunkSize : Nat := 32768

def stringLiteral (s : String) : String :=
  let bytes := s.toUTF8
  let view (b : ByteArray) := "{" ++ quote b ++ s!", {b.size}}"
  if bytes.size ≤ chunkSize then rt s!"mk_string({view bytes}, {s.length})"
  else
    let chunks := (Array.range ((bytes.size + chunkSize - 1) / chunkSize)).map fun i =>
      view (bytes.extract (i * chunkSize) ((i + 1) * chunkSize))
    rt ("mk_long_string({" ++ joinArgs chunks ++ s!"}, {s.length})")

/-- A number that every compiler reads exactly, or the bits of the rounded one. -/
private def floatLiteral (type suffix word : String) (precision n : Nat) (bits : Nat) : String :=
  if n < 2 ^ precision then s!"{n}.0{suffix}" else rt s!"from_word<{type}>(::std::{word}\{{bits}U})"

def literal (ty : IRType) : LitVal → Except String String
  | .str s => pure (stringLiteral s)
  | .num n => do
    let word (bits : Nat) := return (← typeName ty) ++ "{" ++ toString (n % 2 ^ bits) ++ "U}"
    match ty with
    | .uint8 => word 8
    | .uint16 => word 16
    | .uint32 => word 32
    | .uint64 | .usize => word 64
    | .float => pure (floatLiteral "double" "" "uint64_t" 53 n (Float.ofNat n).toBits.toNat)
    | .float32 => pure (floatLiteral "float" "F" "uint32_t" 24 n (Float32.ofNat n).toBits.toNat)
    | _ => pure (if n < 2 ^ 63 then rt s!"lean_box({n}U)" else rt s!"nat_literal(\"{n}\")")

/-- The live parameters that `d` owns and that its C function, which only borrows them, does not free.
    Lean declares some C functions more than once, with different conventions. -/
def unreleasedParams (sym : String) (d : Decl) : List Nat :=
  let borrowed := match sym with
    | "lean_string_get_byte_fast" => [0, 1]
    | "lean_string_to_utf8" => [0]
    | "lean_string_utf8_set" => [1]
    | _ => []
  let ps := d.params.filter liveParam
  borrowed.filter fun i => ps[i]?.any fun p => !p.borrow && p.ty.isPossibleRef

/-- A step of the trampoline receives its arguments in a buffer of this size (`TailCall::kMaxArgs`). -/
def maxStepArgs : Nat := 64

inductive Target where
  /-- The function `f<i>` of the generated code. -/
  | generated
  /-- A function of the runtime with the conventions of the declaration. -/
  | runtime (symbol : String)
  /-- `bridge<i>`, the call of a host function. -/
  | host
  deriving Inhabited

structure Plan where
  index : Std.HashMap Name Nat
  decls : Std.HashMap Name Decl
  /-- The exported Lean function that implements an extern with the same conventions. -/
  alias : Std.HashMap Name Name := {}
  target : Std.HashMap Name Target := {}
  /-- The calls in tail position that the trampoline runs, by caller. -/
  steps : Std.HashMap Name (Std.HashSet Name) := {}
  /-- The functions with a body that runs on the trampoline. -/
  cores : Std.HashSet Name := {}
  /-- The functions whose applications of closures in tail position run on the trampoline. -/
  applies : Std.HashSet Name := {}

def Plan.resolve (p : Plan) (c : Name) : Name := p.alias.getD c c

def Plan.number (p : Plan) (c : Name) : Nat := p.index[p.resolve c]!

def Plan.decl (p : Plan) (c : Name) : Decl := p.decls[p.resolve c]!

/-- The C++ function that runs `c`. -/
def Plan.callee (p : Plan) (c : Name) : String :=
  match p.target[p.resolve c]? with
  | some (.runtime sym) => rt sym
  | some .host => s!"bridge{p.number c}"
  | _ => s!"f{p.number c}"

/-- Whether the core of `d` takes the arguments of a closure as they are. -/
def coreTakesClosureArgs (d : Decl) : Bool :=
  d.params.size ≤ maxStepArgs && d.params.all fun p => liveParam p && !p.ty.isScalar && !p.borrow

/-- The step that a closure of `c` runs. -/
def Plan.entry (p : Plan) (c : Name) : String :=
  let step := if p.cores.contains (p.resolve c) && coreTakesClosureArgs (p.decl c) then "core" else "apply"
  s!"{step}{p.number c}"

def tailReturns (t : IRType) (x : VarId) (k : FnBody) : Bool :=
  liveType t && k == .ret (.var x)

private inductive Node where
  | fn (n : Name)
  | closure
  deriving BEq, Hashable, Inhabited

/-- The trampoline runs only the tail calls inside a cycle of tail calls. Every closure can be the
    function of any application, so all applications share one node of the graph. -/
def Plan.withTailCalls (p : Plan) : Plan := Id.run do
  let mut edges : Std.HashMap Name TailEdges := {}
  let mut closures : Std.HashSet Name := {}
  for (n, d) in p.decls.toList do
    let .fdecl _ ps _ b _ := d | continue
    let e := tailEdges tailReturns b {}
    closures := e.closures.fold (fun s c => s.insert (p.resolve c)) closures
    if !ps.isEmpty && (ps.filter liveParam).size ≤ maxStepArgs then
      let direct := e.direct.fold (fun s c => s.insert (p.resolve c)) {}
      edges := edges.insert n {e with direct}
  let edgeMap := edges
  let successors : Node → List Node
    | .closure => (closures.toList.filter edgeMap.contains).map .fn
    | .fn n => match edgeMap[n]? with
      | none => []
      | some e => (if e.apply then [.closure] else []) ++ (e.direct.toList.filter edgeMap.contains).map .fn
  let nodes := .closure :: edges.toList.map (.fn ·.1)
  let mut component : Std.HashMap Node Nat := {}
  for (ns, i) in (SCC.scc nodes successors).zipIdx do
    for n in ns do component := component.insert n i
  let mut cyclic : Std.HashMap Name TailEdges := {}
  for (n, e) in edges.toList do
    let direct := e.direct.fold (fun s c =>
      if c != n && edges.contains c && component[Node.fn c]? == component[Node.fn n]? then s.insert c else s) {}
    cyclic := cyclic.insert n {e with direct}
  let (_, cores) := tailPlan cyclic true
  let applies := cyclic.fold (fun s n e => if e.apply then s.insert n else s) {}
  return {p with cores, applies, steps := cyclic.map fun _ e => e.direct}

end LeanCpp.Emit
