import Leanfran.Marshal.Invariant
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
  deciders : Array Name := #[]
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

def checked (label test : String) (pack unpack : String → String := id) : Codec :=
  ⟨fun x => s!"(let ((lf-v {x})) (if {test} {pack "lf-v"} (error \"Expected {label}\")))", unpack⟩

def bounded (label : String) (lo : Int) (hi : Nat) (pack unpack : String → String := id) : Codec :=
  checked label s!"(and (integerp lf-v) (<= {lo} lf-v) (< lf-v {hi}))" pack unpack

def vectorCodec (item : Codec) : String × String :=
  let convert := fun (f : String → String) => s!"(vconcat (mapcar (lambda (lf-item) {f "lf-item"}) lf-value))"
  (s!"(if (vectorp lf-value) {convert item.pack} (error \"Expected vector\"))", convert item.unpack)

/-- Register before descending so recursive fields call the same pair of functions. -/
partial def describe (t : Expr) : MarshalM Codec := do
  let t ← whnfR t
  let some c := t.getAppFn.constName? | throwError "unsupported Elisp type {t}"
  if let some (w, signed) := wordTypes.lookup c then
    if signed then
      let half : Nat := 2 ^ (w - 1)
      return bounded c.toString (-(half : Int)) half (mask w) (signedWord w)
    return bounded c.toString 0 (2 ^ w)
  if c == `Fin then
    let some n ← (evalNat t.appArg!).run | throwError "expected a concrete Fin bound"
    return bounded "Fin" 0 n
  if c == `Char then
    return checked "Char" "(and (integerp lf-v) (<= 0 lf-v 1114111) (not (<= 55296 lf-v 57343)))"
  if c == `Float then return checked "Float" "(floatp lf-v)"
  if c == `Unit || c == `PUnit then
    return checked "Unit" "(null lf-v)" (fun _ => "0") (fun x => s!"(progn (ignore {x}) nil)")
  if c == `Nat then return checked "Nat" "(and (integerp lf-v) (>= lf-v 0))"
  if c == `Int then return checked "Int" "(integerp lf-v)"
  if c == `String then return checked "String" "(stringp lf-v)"
  if c == `Bool then return ⟨fun x => s!"(if {x} 1 0)", fun x => s!"(not (zerop {x}))"⟩
  if let some key := (← get).seen[t]? then return namedCodec key
  let env ← getEnv
  if let some (.defnInfo _) := env.find? c then
    let some u ← unfoldDefinition? t | throwError "unsupported Elisp type {t}"
    return ← describe u
  let some (.inductInfo ind) := env.find? c | throwError "unsupported Elisp type {t}"
  if ind.numIndices != 0 || t.hasFVar || ind.ctors.isEmpty then throwError "unsupported Elisp type {t}"
  if ind.isRec && c != `List then
    if (← get).active.contains c then throwError "nonuniform recursive Elisp type {t}"
    modify fun s => {s with active := s.active.insert c}
  let key := s!"{internal (← get).module}-type-{(← get).seen.size}"
  modify fun s => {s with seen := s.seen.insert t key}
  let (pack, unpack) ← match c with
  | `List => pure (listCodec (← describe t.appArg!))
  | `Array => pure (vectorCodec (← describe t.appArg!))
  | `ByteArray => pure (vectorCodec (bounded "UInt8" 0 256))
  | _ => do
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
      let (fields, checks) ← forallTelescopeReducing ty fun fs _ => do
        let mut values := #[]
        let mut fields := #[]
        let mut checks := #[]
        for (f, i) in fs.zipIdx do
          let fieldTy ← inferType f
          if ← isProp fieldTy then
            let root := Name.str `LeanElispGen (← get).module.toString
            let dec ← freshDeciderName (.num root (← get).deciders.size)
            compileDecider dec values fieldTy.headBeta
            modify fun s => {s with deciders := s.deciders.push dec}
            let args := (List.range values.size).map fun j => s!"lf-field{j}"
            checks := checks.push s!"(when (zerop {call (internal dec) args}) (error \"Invalid {kebab c}\"))"
          else
            fields := fields.push (i, ← describe fieldTy)
            values := values.push f
        return (fields, checks)
      let mut objects := Array.replicate (info.size + info.usize) "nil"
      let mut assignments := #[]
      let mut pairs := if record then #[] else #[":tag", label]
      let mut input := ""
      let mut bindings := #[]
      for ((i, codec), k) in fields.zipIdx do
        let field := if record then ":" ++ kebab (getStructureFields env c)[i]! else s!":_{k}"
        if pairs.contains field then throwError "duplicate Elisp field {field}"
        let raw := if c == `Subtype then "lf-value" else
          s!"(if (plist-member lf-value {field}) (plist-get lf-value {field}) (error \"Missing {field}\"))"
        let value := s!"lf-field{k}"
        bindings := bindings.push s!"({value} {codec.pack raw})"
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
        pairs := pairs.push field |>.push (codec.unpack source)
      unless transparent do
        input := construct info.cidx info.size info.usize info.ssize objects.toList
        unless assignments.isEmpty do
          input := s!"(let ((lf-record {input})) {String.intercalate " " assignments.toList} lf-record)"
      unless bindings.isEmpty && checks.isEmpty do
        input := s!"(let ({String.intercalate " " bindings.toList}) {String.intercalate " " checks.toList} {input})"
      let output := if c == `Subtype then pairs[1]! else call "list" pairs.toList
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

def wrapper (f : Name) (ps : Array IR.Param) (name : String) (bridge := false) (doc : Option String := none) : MarshalM String := do
  let (args, result, io) ← valueSignature f ps.size {ident := id} describe
  if io then throwError "Elisp requires a pure function: {f}"
  let mut inputs := #[]
  for a in args, x in params ps do
    let .value _ d := a | throwError "unexpected world argument"
    inputs := inputs.push (if bridge then d.unpack x else d.pack x)
  if bridge then
    return defun (internal f) (params ps) (result.pack (call "funcall" (("'" ++ name) :: inputs.toList)))
  return defun name (params ps) (result.unpack (call (internal f) inputs.toList)) doc

end LeanElisp
