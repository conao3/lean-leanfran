import Leanfran.IR.Analysis

open Lean Lean.IR Leanfran.IRAnalysis

namespace LeanElisp

def internal (n : Name) := "leanfran--" ++ n.mangle

def call (fn : String) (args : List String) :=
  "(" ++ " ".intercalate (fn :: args) ++ ")"

def defun (fn : String) (args : List String) (body : String) : String :=
  let used := if args.isEmpty then "" else call "ignore" args ++ "\n  "
  s!"(defun {fn} ({String.intercalate " " args})\n  {used}{body})\n"

def variableName (x : VarId) := s!"lf-x{x.idx}"

def arg : Arg → String
  | .var x => variableName x
  | .erased => "nil"

def params (ps : Array Param) := ps.toList.map fun p => variableName p.x

/-- The first two slots hold the tag and the scalar storage. Object fields
    follow in compiler layout order. Nullary constructors are immediate tags. -/
def construct (idx size usize ssize : Nat) (xs : List String) : String :=
  if size + usize + ssize == 0 then toString idx
  else call "vector" (toString idx :: s!"(make-vector {ssize} 0)" :: xs)

def tag (x : String) := s!"(if (vectorp {x}) (aref {x} 0) {x})"

def primitive (sym : String) (xs : List String) : Except String String := do
  let pred (test : String) := s!"(if {test} 1 0)"
  match sym, xs with
  | "lean_obj_tag_nat", [a] => return tag a
  | "lean_nat_add", _ | "lean_int_add", _ => return call "+" xs
  | "lean_nat_mul", _ | "lean_int_mul", _ => return call "*" xs
  | "lean_nat_sub", [a,b] => return s!"(max 0 (- {a} {b}))"
  | "lean_int_sub", _ | "lean_int_neg", _ => return call "-" xs
  | "lean_nat_succ", _ => return call "1+" xs
  | "lean_nat_pred", [a] => return s!"(max 0 (1- {a}))"
  | "lean_nat_pow", _ => return call "expt" xs
  | "lean_nat_div", [a,b] | "lean_int_div", [a,b] => return s!"(if (zerop {b}) 0 (/ {a} {b}))"
  | "lean_nat_mod", [a,b] | "lean_int_mod", [a,b] => return s!"(if (zerop {b}) {a} (% {a} {b}))"
  | "lean_int_emod", [a,b] => return s!"(if (zerop {b}) {a} (mod {a} (abs {b})))"
  | "lean_int_ediv", [a,b] => return s!"(if (zerop {b}) 0 (/ (- {a} (mod {a} (abs {b}))) {b}))"
  | "lean_nat_gcd", [a,b] =>
    return s!"(let ((a {a}) (b {b})) (while (> b 0) (setq a (prog1 b (setq b (% a b))))) a)"
  | "lean_nat_log2", [a] => return s!"(if (zerop {a}) 0 (logb {a}))"
  | "lean_nat_land", _ => return call "logand" xs
  | "lean_nat_lor", _ => return call "logior" xs
  | "lean_nat_lxor", _ => return call "logxor" xs
  | "lean_nat_shiftl", _ => return call "ash" xs
  | "lean_nat_shiftr", [a,b] => return s!"(ash {a} (- {b}))"
  | "lean_nat_to_int", [a] | "lean_int_to_int", [a] => return a
  | "lean_int_to_nat", [a] => return s!"(max 0 {a})"
  | "lean_nat_abs", _ => return call "abs" xs
  | "lean_int_neg_succ_of_nat", [a] => return s!"(1- (- {a}))"
  | "lean_int_dec_nonneg", [a] => return pred s!"(>= {a} 0)"
  | "lean_nat_dec_eq", _ | "lean_int_dec_eq", _ | "lean_uint8_dec_eq", _ => return pred (call "=" xs)
  | "lean_nat_dec_lt", _ | "lean_int_dec_lt", _ => return pred (call "<" xs)
  | "lean_nat_dec_le", _ | "lean_int_dec_le", _ => return pred (call "<=" xs)
  | "lean_string_append", _ => return call "concat" xs
  | "lean_string_length", _ => return call "length" xs
  | "lean_string_utf8_byte_size", _ => return call "string-bytes" xs
  | "lean_string_push", [a,b] => return s!"(concat {a} (string {b}))"
  | "lean_string_dec_eq", _ => return pred (call "string=" xs)
  | "lean_string_dec_lt", _ => return pred (call "string<" xs)
  | "lean_string_isempty", [a] => return pred s!"(zerop (length {a}))"
  | _, _ => throw s!"unsupported Elisp extern '{sym}'"

/-- Functions with an Elisp builtin in place of their Lean body. -/
def builtin? : Name → Option String
  | ``Nat.repr | ``Nat.reprFast => some "number-to-string"
  | _ => none

structure Context where
  self : Name
  arities : Std.HashMap Name Nat
  inputs : List String

abbrev EmitM := ReaderT Context (Except String)

def expression : IR.Expr → EmitM String
  | .ctor i ys | .reuse _ i _ ys => return construct i.cidx i.size i.usize i.ssize (ys.toList.map arg)
  | .reset .. => return "nil"
  | .isShared .. => return "1"
  | .proj i x | .uproj i x => return s!"(aref {variableName x} {i+2})"
  | .sproj _ off x => return s!"(aref (aref {variableName x} 1) {off})"
  | .box _ x | .unbox x => return variableName x
  | .lit (.str s) => return (toJson s).compress
  | .lit (.num v) => return toString v
  | .fap f ys => return call (internal f) (ys.toList.map arg)
  | .pap f ys => do
    let n := (← read).arities.getD f 0
    let rest := (List.range (n - ys.size)).map fun i => s!"lf-a{i}"
    -- A self tail call assigns to the parameters, so the closure needs its own bindings.
    let captured := ys.toList.zipIdx.map fun (y, i) => (s!"lf-c{i}", arg y)
    let body := call (internal f) (captured.map (·.1) ++ rest)
    let closure := rest.foldr (fun a b => s!"(lambda ({a}) {b})") body
    if captured.isEmpty then return closure
    let bindings := captured.map fun (c, y) => s!"({c} {y})"
    return s!"(let ({String.intercalate " " bindings}) {closure})"
  | .ap x ys => return ys.foldl (fun b y => s!"(funcall {b} {arg y})") (variableName x)

partial def skipRc : FnBody → FnBody
  | .inc _ _ _ _ b | .dec _ _ _ _ b | .del _ b => skipRc b
  | b => b

partial def body (b : FnBody) : EmitM String := do
  let ctx ← read
  if let some ys := isSelfTailCall ctx.self b skipRc then
    let sets := (ctx.inputs.zipIdx.map fun (x,i) => s!"{x} (aref lf-next {i})")
    return s!"(let ((lf-next {call "vector" (ys.toList.map arg)})) (setq {String.intercalate " " sets} lf-again t))"
  match b with
  | .vdecl .. =>
    let mut cur := b
    let mut bindings := #[]
    repeat
      cur := skipRc cur
      if (isSelfTailCall ctx.self cur skipRc).isSome then break
      let .vdecl x _ e k := cur | break
      bindings := bindings.push s!"({variableName x} {← expression e})"
      cur := k
    return s!"(let* ({String.intercalate "\n         " bindings.toList})\n    {← body cur})"
  | .jdecl j ps v k =>
    let names := params ps
    let use := if names.isEmpty then "" else call "ignore" names
    return s!"(let ((lf-j{j.idx} (lambda ({String.intercalate " " names}) {use} {← body v})))\n    {← body k})"
  | .jmp j ys => return call "funcall" (s!"lf-j{j.idx}" :: ys.toList.map arg)
  | .set x i y k => return s!"(progn (aset {variableName x} {i+2} {arg y}) {← body k})"
  | .uset x i y k => return s!"(progn (aset {variableName x} {i+2} {variableName y}) {← body k})"
  | .sset x _ off y _ k =>
    return s!"(progn (aset (aref {variableName x} 1) {off} {variableName y}) {← body k})"
  | .setTag x i k => return s!"(progn (aset {variableName x} 0 {i}) {← body k})"
  | .inc .. | .dec .. | .del .. => body (skipRc b)
  | .case _ x _ alts =>
    let mut clauses := #[]
    let mut fallback := "(error \"Invalid Lean constructor\")"
    for alt in alts do
      match alt with
      | .ctor i k => clauses := clauses.push s!"((= lf-tag {i.cidx}) {← body k})"
      | .default k => fallback ← body k
    if clauses.isEmpty then return fallback
    return s!"(let ((lf-tag {tag (variableName x)})) (cond {String.intercalate "\n    " clauses.toList} (t {fallback})))"
  | .ret y => return arg y
  | .unreachable => return "(error \"Unreachable Lean branch\")"

def function (arities : Std.HashMap Name Nat) (f : Name) (ps : Array Param) (b : FnBody) :
    Except String String := do
  let inputs := params ps
  let code ← (body b).run {self := f, arities, inputs}
  let loop := (analyzeBody b f skipRc).selfTail
  return defun (internal f) inputs <| if loop then
    s!"(let ((lf-again t) lf-result)\n    (while lf-again (setq lf-again nil lf-result {code}))\n    lf-result)"
    else code

end LeanElisp
