import Leanfran.Marshal.Types
import LeanElisp.Emit
import Leanfran.Marshal.Signature

open Lean Meta Leanfran.Marshal

namespace LeanElisp

def kebab (n : Name) : String :=
  "-".intercalate (n.components.map fun c =>
    (Leanfran.snakeCase (Leanfran.sanitize (Leanfran.componentString c))).replace "_" "-")

structure Codecs where
  module : Name
  seen : Std.HashMap Expr String := {}
  active : Std.HashSet Name := {}
  forms : Array String := #[]

abbrev MarshalM := StateRefT Codecs MetaM

structure Codec where
  pack : String → String
  unpack : String → String
  deriving Inhabited

def namedCodec (key : String) : Codec :=
  ⟨fun x => call (key ++ "-in") [x], fun x => call (key ++ "-out") [x]⟩

def listCodec (item : Codec) : String × String :=
  (s!"(let ((lf-out 0)) (dolist (lf-item (reverse lf-value) lf-out)
      (setq lf-out (vector 1 nil {item.pack "lf-item"} lf-out))))",
   s!"(let (lf-out) (while (vectorp lf-value)
      (push {item.unpack "(aref lf-value 2)"} lf-out)
      (setq lf-value (aref lf-value 3))) (nreverse lf-out))")

/-- Register before descending so recursive fields call the same pair of functions. -/
partial def describe (t : Expr) : MarshalM Codec := do
  let t ← whnfR t
  let some c := t.getAppFn.constName? | throwError "unsupported Elisp type {t}"
  if c == `Nat then
    return ⟨fun x => s!"(let ((n {x})) (if (and (integerp n) (>= n 0)) n (error \"Expected Nat\")))", id⟩
  if c == `Int then
    return ⟨fun x => s!"(let ((n {x})) (if (integerp n) n (error \"Expected Int\")))", id⟩
  if c == `String then
    return ⟨fun x => s!"(let ((s {x})) (if (stringp s) s (error \"Expected String\")))", id⟩
  if c == `Bool then return ⟨fun x => s!"(if {x} 1 0)", fun x => s!"(not (zerop {x}))"⟩
  if let some key := (← get).seen[t]? then return namedCodec key
  let env ← getEnv
  let some (.inductInfo ind) := env.find? c | throwError "unsupported Elisp type {t}"
  if ind.numIndices != 0 || t.hasFVar || ind.ctors.isEmpty then throwError "unsupported Elisp type {t}"
  if ind.isRec && c != `List then
    if (← get).active.contains c then throwError "nonuniform recursive Elisp type {t}"
    modify fun s => {s with active := s.active.insert c}
  let key := s!"{internal (← get).module}-type-{(← get).seen.size}"
  modify fun s => {s with seen := s.seen.insert t key}
  let (pack, unpack) ← if c == `List then pure (listCodec (← describe t.appArg!)) else do
    let record := isStructure env c
    let transparent := (← Compiler.LCNF.hasTrivialImpureStructure? c).isSome
    let mut ins := #[]
    let mut outs := #[]
    let mut tags := #[]
    for ctor in ind.ctors do
      let some (.ctorInfo ci) := env.find? ctor | throwError "missing constructor {ctor}"
      let layout ← Leanfran.Marshal.ctorLayout ctor
      let info := layout.ctorInfo
      let label := ":" ++ kebab (.mkSimple ctor.getString!)
      if tags.contains label then throwError "duplicate Elisp constructor {label}"
      tags := tags.push label
      let ty ← instantiateForall ci.type t.getAppArgs[:ci.numParams]
      if layout.fieldInfo.any (fun f => f matches .erased | .void) then
        throwError "unsupported erased field in {ctor}"
      let fields ← forallTelescopeReducing ty fun fs _ =>
        fs.mapM fun f => do describe (← f.fvarId!.getType)
      let mut objects := Array.replicate (info.size + info.usize) "nil"
      let mut assignments := #[]
      let mut pairs := if record then #[] else #[":tag", label]
      let mut input := ""
      for h : i in [:fields.size] do
        let field := if record then ":" ++ kebab (getStructureFields env c)[i]! else s!":_{i}"
        if pairs.contains field then throwError "duplicate Elisp field {field}"
        let value := fields[i].pack s!"(plist-get lf-value {field})"
        let mut source := "lf-value"
        if transparent then input := value
        else
          match layout.fieldInfo[i]! with
          | .object j _ | .usize j =>
            objects := objects.set! j value
            source := s!"(aref lf-value {j+2})"
          | .scalar _ off _ =>
            assignments := assignments.push s!"(aset (aref lf-record 1) {off} {value})"
            source := s!"(aref (aref lf-value 1) {off})"
          | _ => throwError "unsupported erased field in {ctor}"
        pairs := pairs.push field |>.push (fields[i].unpack source)
      unless transparent do
        input := construct info.cidx info.size info.usize info.ssize objects.toList
        unless assignments.isEmpty do
          input := s!"(let ((lf-record {input})) {String.intercalate " " assignments.toList} lf-record)"
      let output := call "list" pairs.toList
      ins := ins.push <| if record then input
        else s!"((eq (plist-get lf-value :tag) {label}) {input})"
      outs := outs.push <| if record || transparent then output
        else s!"((= {tag "lf-value"} {info.cidx}) {output})"
    let select (forms : Array String) (direct : Bool) := if direct then forms[0]!
      else call "cond" (forms.toList ++ ["(t (error \"Invalid constructor\"))"])
    pure (select ins record, select outs (record || transparent))
  modify fun s => {s with active := s.active.erase c}
  let forms := (← get).forms.push (defun (key ++ "-in") ["lf-value"] pack)
  modify fun s => {s with forms := forms.push (defun (key ++ "-out") ["lf-value"] unpack)}
  return namedCodec key

def wrapper (f : Name) (ps : Array IR.Param) (name : String) (bridge := false) : MarshalM String := do
  let (args, result, io) ← valueSignature f ps.size {ident := id} describe
  if io then throwError "Elisp requires a pure function: {f}"
  let mut inputs := #[]
  for a in args, x in params ps do
    let .value _ d := a | throwError "unexpected world argument"
    inputs := inputs.push (if bridge then d.unpack x else d.pack x)
  if bridge then
    return defun (internal f) (params ps) (result.pack (call "funcall" (("'" ++ name) :: inputs.toList)))
  return defun name (params ps) (result.unpack (call (internal f) inputs.toList))

end LeanElisp
