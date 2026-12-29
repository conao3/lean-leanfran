import Leanfran.IR.Analysis

open Lean Lean.IR Leanfran.IRAnalysis

namespace LeanElisp

def internal (n : Name) := "leanfran--" ++ n.mangle

def call (fn : String) (args : List String) :=
  "(" ++ " ".intercalate (fn :: args) ++ ")"

def defun (fn : String) (args : List String) (body : String) (doc : Option String := none) : String :=
  let help := doc.map (fun s => (toJson s.trimAscii.toString).compress ++ "\n  ") |>.getD ""
  let used := if args.isEmpty then "" else call "ignore" args ++ "\n  "
  s!"(defun {fn} ({String.intercalate " " args})\n  {help}{used}{body})\n"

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

def wordTypes : List (Name × Nat × Bool) :=
  [(`UInt8, 8, false), (`UInt16, 16, false), (`UInt32, 32, false), (`UInt64, 64, false),
   (`USize, 64, false), (`Int8, 8, true), (`Int16, 16, true), (`Int32, 32, true),
   (`Int64, 64, true), (`ISize, 64, true)]

def wordWidth? (kind : String) : Option (Nat × Bool) :=
  wordTypes.findSome? fun (name, info) => if name.toString.toLower == kind then some info else none

/-- IR values store the bit pattern. Interpret the sign only for signed operations. -/
def mask (w : Nat) (x : String) := s!"(logand {2 ^ w - 1} {x})"

def signedWord (w : Nat) (x : String) :=
  let sign := 2 ^ (w - 1)
  s!"(- (logxor {sign} {x}) {sign})"

def wordPrimitive? (sym : String) (xs : List String) : Option String := do
  let "lean" :: kind :: parts := sym.splitOn "_" | none
  let (w, signed) ← wordWidth? kind
  let interpret := if signed then signedWord w else id
  let wrap := mask w
  let op := "_".intercalate parts
  match xs with
  | [a] =>
    let x := interpret a
    match op with
    | "of_nat" | "of_nat_mk" | "of_int" => return wrap a
    | "to_nat" | "to_int" | "to_int_sint" => return x
    | "to_float" => return s!"(float {x})"
    | "neg" => return wrap s!"(- {a})"
    | "abs" => return wrap s!"(abs {x})"
    | "complement" => return wrap s!"(lognot {a})"
    | _ =>
      let some dst := op.dropPrefix? "to_" | none
      let (bits, _) ← wordWidth? dst.toString
      return mask bits x
  | [a,b] =>
    let x := interpret a
    let y := interpret b
    match op with
    | "dec_eq" => return s!"(if (= {a} {b}) 1 0)"
    | "dec_lt" => return s!"(if (< {x} {y}) 1 0)"
    | "dec_le" => return s!"(if (<= {x} {y}) 1 0)"
    | "add" => return wrap (call "+" xs)
    | "sub" => return wrap (call "-" xs)
    | "mul" => return wrap (call "*" xs)
    | "div" => return wrap s!"(if (zerop {b}) 0 (/ {x} {y}))"
    | "mod" => return wrap s!"(if (zerop {b}) {a} (% {x} {y}))"
    | "land" => return call "logand" xs
    | "lor" => return call "logior" xs
    | "xor" => return call "logxor" xs
    | "shift_left" => return wrap s!"(ash {a} (% {b} {w}))"
    | "shift_right" => return wrap s!"(ash {x} (- (% {b} {w})))"
    | _ => none
  | _ => none

def primitive (sym : String) (xs : List String) : Except String String := do
  let pred (test : String) := s!"(if {test} 1 0)"
  if let some code := wordPrimitive? sym xs then return code
  match sym, xs with
  | "lean_float_add", _ => return call "+" xs
  | "lean_float_sub", _ | "lean_float_negate", _ => return call "-" xs
  | "lean_float_mul", _ => return call "*" xs
  | "lean_float_div", _ => return call "/" xs
  | "lean_float_beq", _ => return pred (call "=" xs)
  | "lean_float_decLt", _ => return pred (call "<" xs)
  | "lean_float_decLe", _ => return pred (call "<=" xs)
  | "lean_mk_empty_array", _ | "lean_mk_empty_array_with_capacity", _ | "lean_mk_empty_byte_array", _ =>
    return "[]"
  | "lean_array_size", _ | "lean_array_sz", _ | "lean_array_get_size", _ | "lean_byte_array_size", _ =>
    return call "length" xs
  | "lean_array_get", [_,a,i] => return s!"(aref {a} {i})"
  | "lean_byte_array_get", [a,i] => return s!"(if (< {i} (length {a})) (aref {a} {i}) 0)"
  | "lean_array_pop", [a] => return s!"(if (zerop (length {a})) [] (substring {a} 0 -1))"
  | "lean_array_fget", _ | "lean_array_fget_borrowed", _ | "lean_array_uget", _
  | "lean_array_uget_borrowed", _ | "lean_byte_array_fget", _ | "lean_byte_array_uget", _ =>
    return call "aref" xs
  | "lean_array_push", [a,x] | "lean_byte_array_push", [a,x] => return s!"(vconcat {a} (vector {x}))"
  | "lean_byte_array_set", [a,i,x] =>
    return s!"(let ((v (copy-sequence {a}))) (when (< {i} (length v)) (aset v {i} {x})) v)"
  | "lean_array_set", [a,i,x] | "lean_array_fset", [a,i,x] | "lean_array_uset", [a,i,x]
  | "lean_byte_array_fset", [a,i,x] | "lean_byte_array_uset", [a,i,x] =>
    return s!"(let ((v (copy-sequence {a}))) (aset v {i} {x}) v)"
  | "lean_array_mk", [a] =>
    return s!"(let ((xs {a}) out) (while (vectorp xs) (push (aref xs 2) out) (setq xs (aref xs 3))) (vconcat (nreverse out)))"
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
  | "lean_nat_dec_eq", _ | "lean_int_dec_eq", _ => return pred (call "=" xs)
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
  targets : Std.HashSet Name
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

def tailTarget (targets : Std.HashSet Name) (b : FnBody) : Option (Name × Array Arg) := do
  let .vdecl x _ (.fap f ys) k := b | none
  guard (targets.contains f)
  let .ret (.var r) := skipRc k | none
  guard (x == r)
  return (f, ys)

def coreName (f : Name) := internal f ++ "-core"

partial def body (b : FnBody) : EmitM String := do
  let ctx ← read
  if let some ys := isSelfTailCall ctx.self b skipRc then
    let sets := (ctx.inputs.zipIdx.map fun (x,i) => s!"{x} (aref lf-next {i})")
    return s!"(let ((lf-next {call "vector" (ys.toList.map arg)})) (setq {String.intercalate " " sets} lf-again t))"
  if let some (f, ys) := tailTarget ctx.targets b then
    return call "list" ("'lf-tail" :: ("#'" ++ coreName f) :: ys.toList.map arg)
  match b with
  | .vdecl .. =>
    let mut cur := b
    let mut bindings := #[]
    repeat
      cur := skipRc cur
      if (isSelfTailCall ctx.self cur skipRc).isSome || (tailTarget ctx.targets cur).isSome then break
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

def trampolinePlan (decls : Array Decl) := Id.run do
  let mut edges := {}
  for d in decls do
    if let .fdecl f _ _ b _ := d then
      let eligible := fun (_ : IRType) x k => match skipRc k with
        | .ret (.var r) => x == r
        | _ => false
      edges := Std.HashMap.insert edges f (tailEdges eligible b {})
  return tailPlan edges true

def function (targets cores : Std.HashSet Name) (arities : Std.HashMap Name Nat) (f : Name) (ps : Array Param) (b : FnBody) :
    Except String String := do
  let inputs := params ps
  let code ← (body b).run {self := f, arities, inputs, targets}
  let loop := (analyzeBody b f skipRc).selfTail
  let result := if loop then
    s!"(let ((lf-again t) lf-result)\n    (while lf-again (setq lf-again nil lf-result {code}))\n    lf-result)"
    else code
  unless cores.contains f do return defun (internal f) inputs result
  let driver := s!"(let ((lf-result {call (coreName f) inputs}))
    (while (eq (car-safe lf-result) 'lf-tail)
      (setq lf-result (apply (cadr lf-result) (cddr lf-result))))
    lf-result)"
  return defun (coreName f) inputs result ++ defun (internal f) inputs driver

end LeanElisp
