import LeanC.Export
import LeanC.Link
import LeanC.Embed.Verify

open Lean System
open LeanC.Verify (Param ParamKind Ty)

namespace LeanC.Embed

def modelTestSupport : String := include_str "../../support/leanfran_model_test.h"
def modelTestSource := "leanfran_model_test.c"
def modelTestBinary := "leanfran_model_test"

private def boundaryType (boundary : String) : Option CType :=
  match CType.ofName boundary.toName with
  | some .char | some .float32 | some .string | some .unit | some .nat | some .int | some .bytes | some .floats => none
  | ty => ty

private def arrayType (cPrefix : String) (elem : CType) : CType :=
  .named (escapeIdentifier s!"{cPrefix}_array_{elem.typeStem cPrefix}")

private def width : CType → Nat
  | .int8 | .uint8 => 8
  | .int16 | .uint16 => 16
  | .int32 | .uint32 => 32
  | _ => 64

private def cString (text : String) : String :=
  "\"" ++ ((text.replace "\\" "\\\\").replace "\"" "\\\"") ++ "\""

private inductive VTy where
  | scalar (ty : CType)
  | enum (desc : Desc)
  | variant (desc : Desc)
  deriving Inhabited

private def VTy.cName : VTy → String
  | .scalar ty => ty.cName
  | .enum desc | .variant desc => desc.name

private def VTy.cType : VTy → CType
  | .scalar ty => ty
  | .enum desc | .variant desc => .named desc.name

private def VTy.byPointer (ty : VTy) : Bool := ty.cType.byPointer

private def VTy.generator (ty : VTy) (rng pick : String) : String :=
  match ty with
  | .scalar .bool => s!"lf_model_bool({rng}, {pick})"
  | .scalar .float => s!"lf_model_double({rng}, {pick})"
  | .scalar ty => if ty.isSignedInt then s!"({ty.cName})lf_model_signed({rng}, {width ty}, {pick})"
    else s!"({ty.cName})lf_model_unsigned({rng}, {width ty}, {pick})"
  | .enum desc | .variant desc => s!"lf_model_gen_{desc.name}({rng}, {pick})"

private def VTy.caseCount : VTy → String
  | .scalar .bool => "LF_MODEL_BOOL_CASES"
  | .scalar .float => "LF_MODEL_DOUBLE_CASES"
  | .scalar ty => s!"LF_MODEL_{if ty.isSignedInt then "SIGNED" else "UNSIGNED"}_CASES({width ty})"
  | .enum desc | .variant desc => s!"LF_MODEL_CASES_{desc.name}"

private def VTy.simpler (ty : VTy) (value n : String) : String :=
  match ty with
  | .scalar .bool => s!"if (lf_model_simpler_bool(&{value}, {n}))\n    return true;\n"
  | .scalar .float => s!"if (lf_model_simpler_double(&{value}, {n}))\n    return true;\n"
  | .scalar ty =>
    let (wide, call) := if ty.isSignedInt then ("int64_t", s!"lf_model_simpler_signed(&lf_wide, {width ty}, {n})")
      else ("uint64_t", s!"lf_model_simpler_unsigned(&lf_wide, {n})")
    s!"\{\n    {wide} lf_wide = {value};\n    if ({call}) \{\n        {value} = ({ty.cName})lf_wide;\n        return true;\n    }\n}\n"
  | .enum desc | .variant desc => s!"if (lf_model_simpler_{desc.name}(&{value}, {n}))\n    return true;\n"

private def indent (text : String) (n : Nat) : String :=
  let pad := "".pushn ' ' n
  String.join ((text.splitOn "\n").map fun line => if line.isEmpty then "" else pad ++ line ++ "\n")

private def VTy.print (ty : VTy) (value : String) : String :=
  match ty with
  | .scalar .bool => s!"fprintf(stderr, \"%s\", {value} ? \"true\" : \"false\");"
  | .scalar .float => s!"fprintf(stderr, \"%.17g\", {value});"
  | .scalar ty => if ty.isSignedInt then s!"fprintf(stderr, \"%\" PRId64, (int64_t){value});"
    else s!"fprintf(stderr, \"%\" PRIu64, (uint64_t){value});"
  | .enum desc | .variant desc => s!"lf_model_print_{desc.name}({value});"

private def VTy.same (ty : VTy) (a b : String) : String :=
  match ty with
  | .scalar .float => s!"lf_model_same_double({a}, {b})"
  | .variant desc => s!"lf_model_same_{desc.name}({a}, {b})"
  | _ => s!"{a} == {b}"

private def VTy.ref (ty : VTy) (value : String) : String :=
  if ty.byPointer then s!"&{value}" else value

private abbrev Types := Std.HashMap String Desc

private def stripTag (name : String) : String :=
  if name.startsWith "struct " then (name.drop 7).toString
  else if name.startsWith "enum " then (name.drop 5).toString
  else name

private def fieldType (types : Types) (field : Field) : Option VTy :=
  if field.indirect then none else
  match field.type with
  | .named name => types[name]?.bind fun desc => if desc.shape == .enum then some (.enum desc) else none
  | .char | .float32 | .string | .unit | .nat | .int | .bytes => none
  | ty => some (.scalar ty)

private def resolve (types : Types) (cName boundary : String) : Option VTy :=
  match boundaryType boundary with
  | some ty => some (.scalar ty)
  | none => types[stripTag cName]?.bind fun desc =>
    if desc.externalType.isSome then none
    else if desc.shape == .enum then some (.enum desc)
    else if desc.shape == .variant &&
        desc.ctors.all fun c => c.fields.all fun f => (fieldType types f).isSome then some (.variant desc)
    else none

private def specType (types : Types) : CType → Option VTy
  | .named name => resolve types name "Unit"
  | .char | .float32 | .string | .unit | .nat | .int | .bytes | .floats => none
  | ty => some (.scalar ty)

private def shownType : CType → String
  | .char => "uint32_t (Char)"
  | ty => ty.cName

private def generated (desc : Desc) : Array Constructor :=
  desc.ctors.filter (·.invariants.isEmpty)

private def ctorCases (types : Types) (ctor : Constructor) : String :=
  ctor.fields.foldl (init := "UINT64_C(1)") fun acc f =>
    s!"{acc} * {((fieldType types f).get!).caseCount}"

private def typeSupport (types : Types) (ty : VTy) : String :=
  match ty with
  | .scalar _ => ""
  | .enum desc =>
    let n := desc.ctors.size
    let tags := ", ".intercalate (desc.ctors.toList.map (·.tag desc))
    s!"#define LF_MODEL_CASES_{desc.name} UINT64_C({n})\n\n" ++
    s!"LF_MODEL_UNUSED static {desc.name} lf_model_gen_{desc.name}(lf_model_rng *lf_rng, uint64_t *lf_pick) \{\n" ++
    s!"    static const {desc.name} lf_values[{n}] = \{{tags}};\n" ++
    "    uint64_t lf_index;\n" ++
    s!"    if (!lf_model_pick(lf_pick, {n}, &lf_index))\n" ++
    s!"        lf_index = lf_model_next(lf_rng) % {n};\n" ++
    "    return lf_values[lf_index];\n}\n\n" ++
    s!"LF_MODEL_UNUSED static void lf_model_print_{desc.name}({desc.name} lf_value) \{\n" ++
    "    switch (lf_value) {\n" ++
    String.join (desc.ctors.toList.map fun c =>
      s!"    case {c.tag desc}:\n        fprintf(stderr, \"{c.tag desc}\");\n        return;\n") ++
    "    }\n    fprintf(stderr, \"%d\", (int)lf_value);\n}\n\n" ++
    s!"LF_MODEL_UNUSED static bool lf_model_simpler_{desc.name}({desc.name} *lf_value, uint64_t *lf_n) \{\n" ++
    s!"    static const {desc.name} lf_values[{n}] = \{{tags}};\n" ++
    s!"    for (size_t lf_i = 0; lf_i < {n} && lf_values[lf_i] != *lf_value; lf_i++)\n" ++
    "        if (lf_model_offer(lf_n)) {\n            *lf_value = lf_values[lf_i];\n            return true;\n        }\n" ++
    "    return false;\n}\n\n"
  | .variant desc =>
    let ctors := generated desc
    let field := fun (c : Constructor) (f : Field) => s!"lf_value.as.{c.name}.{f.name}"
    let total := if ctors.isEmpty then "UINT64_C(1)"
      else " + ".intercalate (ctors.toList.map fun c => s!"({ctorCases types c})")
    let gen := if ctors.isEmpty then "" else
      s!"LF_MODEL_UNUSED static {desc.name} lf_model_gen_{desc.name}(lf_model_rng *lf_rng, uint64_t *lf_pick) \{\n" ++
      s!"    static const uint64_t lf_counts[{ctors.size}] = \{{", ".intercalate (ctors.toList.map (ctorCases types))}};\n" ++
      s!"    {desc.name} lf_value;\n" ++
      "    memset(&lf_value, 0, sizeof lf_value);\n" ++
      "    uint64_t lf_index;\n    uint64_t *lf_sub = NULL;\n    size_t lf_ctor = 0;\n" ++
      s!"    if (lf_model_pick(lf_pick, LF_MODEL_CASES_{desc.name}, &lf_index)) \{\n" ++
      "        while (lf_index >= lf_counts[lf_ctor])\n            lf_index -= lf_counts[lf_ctor++];\n" ++
      "        lf_sub = &lf_index;\n" ++
      s!"    } else \{\n        lf_ctor = (size_t)(lf_model_next(lf_rng) % {ctors.size});\n    }\n" ++
      "    switch (lf_ctor) {\n" ++
      String.join (ctors.toList.zipIdx.map fun (c, i) =>
        s!"    case {i}:\n        lf_value.tag = {c.tag desc};\n" ++
        String.join (c.fields.toList.map fun f =>
          s!"        {field c f} = {((fieldType types f).get!).generator "lf_rng" "lf_sub"};\n") ++
        "        break;\n") ++
      "    }\n    (void)lf_sub;\n    return lf_value;\n}\n\n"
    let simplest := fun (c : Constructor) (f : Field) =>
      match fieldType types f with
      | some (.enum e) => s!"            lf_value.as.{c.name}.{f.name} = {((e.ctors[0]?.map (·.tag e)).getD "0")};\n"
      | _ => ""
    let simpler := if ctors.isEmpty then "" else
      s!"LF_MODEL_UNUSED static bool lf_model_simpler_{desc.name}({desc.name} *lf_out, uint64_t *lf_n) \{\n" ++
      s!"    {desc.name} lf_value;\n" ++
      "    switch (lf_out->tag) {\n" ++
      String.join (desc.ctors.toList.zipIdx.map fun (c, i) =>
        s!"    case {c.tag desc}:\n" ++
        String.join ((desc.ctors.toList.take i).filter (·.invariants.isEmpty) |>.map fun e =>
          "        if (lf_model_offer(lf_n)) {\n            memset(&lf_value, 0, sizeof lf_value);\n" ++
          s!"            lf_value.tag = {e.tag desc};\n" ++ String.join (e.fields.toList.map (simplest e)) ++
          "            *lf_out = lf_value;\n            return true;\n        }\n") ++
        String.join (c.fields.toList.map fun f =>
          indent (((fieldType types f).get!).simpler s!"lf_out->as.{c.name}.{f.name}" "lf_n") 8) ++
        "        break;\n") ++
      "    }\n    (void)lf_value;\n    (void)lf_n;\n    return false;\n}\n\n"
    s!"#define LF_MODEL_CASES_{desc.name} ({total})\n\n" ++ gen ++ simpler ++
    s!"LF_MODEL_UNUSED static void lf_model_print_{desc.name}({desc.name} lf_value) \{\n" ++
    "    switch (lf_value.tag) {\n" ++
    String.join (desc.ctors.toList.map fun c =>
      s!"    case {c.tag desc}:\n        fprintf(stderr, \"{c.tag desc}\");\n" ++
      (if c.fields.isEmpty then "" else
        "        fprintf(stderr, \"{\");\n" ++
        String.join (c.fields.toList.zipIdx.map fun (f, i) =>
          s!"        fprintf(stderr, \"{if i == 0 then "" else ", "}{f.name}=\");\n" ++
          s!"        {((fieldType types f).get!).print (field c f)}\n") ++
        "        fprintf(stderr, \"}\");\n") ++
      "        return;\n") ++
    "    }\n    fprintf(stderr, \"tag=%d\", (int)lf_value.tag);\n}\n\n" ++
    s!"LF_MODEL_UNUSED static bool lf_model_same_{desc.name}({desc.name} lf_a, {desc.name} lf_b) \{\n" ++
    "    if (lf_a.tag != lf_b.tag)\n        return false;\n" ++
    "    switch (lf_a.tag) {\n" ++
    String.join (desc.ctors.toList.map fun c =>
      let checks := c.fields.toList.map fun f =>
        let ty := (fieldType types f).get!
        ty.same s!"lf_a.as.{c.name}.{f.name}" s!"lf_b.as.{c.name}.{f.name}"
      s!"    case {c.tag desc}:\n        return {if checks.isEmpty then "true" else " && ".intercalate (checks.map (s!"({·})"))};\n") ++
    "    }\n    return true;\n}\n\n"

private def dependencies (types : Types) : VTy → Array VTy
  | .variant desc => (desc.ctors.flatMap fun c => c.fields.filterMap (fieldType types)) |>.push (.variant desc)
  | ty => #[ty]

private structure Input where
  param : Param
  ty : VTy
  array : Bool

private def findExport (exports : Std.HashMap String (Array Export)) (blocks : Array String)
    (name : String) : Option (String × Export) :=
  blocks.findSome? fun block =>
    ((exports[block]?.getD #[]).find? (·.name.toString (escape := false) == name)).map (block, ·)

private def checkExport (blocks : Array String) (exports : Std.HashMap String (Array Export))
    (name : String) : Except String (String × Export) := do
  let some (block, entry) := findExport exports blocks name
    | throw s!"'{name}' is not a public function of the Lean blocks"
  if entry.io || entry.exception.isSome then
    throw s!"'{name}' does not return its value directly"
  return (block, entry)

private def otherArguments (entry : Export) (args : Array CType) : Option String :=
  if entry.args.size != args.size then
    let plural := if entry.args.size == 1 then "" else "s"
    some s!"the spec takes {entry.args.size} argument{plural}, not {args.size}"
  else (args.zip entry.args).zipIdx.findSome? fun ((arg, param), i) =>
    if arg == param then none
    else some s!"argument {i + 1} has type {shownType arg}, the spec expects {shownType param}"

private def otherPredicate (entry : Export) (args : Array CType) : Option String :=
  otherArguments entry args <|>
    if entry.result == .bool then none else some s!"the predicate returns {shownType entry.result}, not bool"

private def leanArgs (inputs : Array Input) (cPrefix : String) : Array CType :=
  inputs.map fun input => if input.array then arrayType cPrefix input.ty.cType else input.ty.cType

private structure TestFunction where
  prototype : String
  source : String
  run : String
  headers : Array String
  types : Array VTy

private def testFunction (index : Nat) (m : ModelFunction) (fn : Verify.Signature) (blocks : Array String)
    (exports : Std.HashMap String (Array Export)) (types : Types) :
    Except String TestFunction := do
  if m.isStatic then throw "static functions are not visible to the model test"
  let .value _ resultBoundary := fn.result | throw "lf_status results are not generated"
  let some result := resolve types fn.resultType resultBoundary | throw s!"unsupported result type {resultBoundary}"
  let mut inputs : Array Input := #[]
  for p in fn.params do
    match p.kind with
    | .value =>
      let some ty := resolve types p.cType p.boundary | throw s!"unsupported parameter type {p.boundary} of '{p.name}'"
      if let .variant desc := ty then
        if (generated desc).isEmpty then
          throw s!"every constructor of {p.boundary} of '{p.name}' has proof fields"
      inputs := inputs.push {param := p, ty, array := false}
    | .array _ boundary _ =>
      let some ty := boundaryType boundary | throw s!"unsupported element type {boundary} of '{p.name}'"
      inputs := inputs.push {param := p, ty := .scalar ty, array := true}
    | .length _ => pure ()
    | .out => throw "out parameters are not generated"
  let mut headers := #[]
  let inputType := s!"lf_model_input_{index}"
  let value := fun (i : Input) => s!"lf_in->lf_arg_{i.param.name}"
  let length := fun (i : Input) => s!"lf_in->lf_len_{i.param.name}"
  let call := fun (block symbol : String) (extra : Array String) (out : String) =>
    let args := inputs.map fun i =>
      if i.array then s!"&({(arrayType block i.ty.cType).cName})\{lf_items_{i.param.name}, {length i}}"
      else i.ty.ref (value i)
    s!"{symbol}({", ".intercalate (args ++ extra ++ #[out, "&lf_err"]).toList})"
  let spec := fun (block symbol label : String) (extra : Array String) (out : String) (problem : Option String) =>
    match problem with
    | some reason => s!"    if (!lf_model_spec_types(lf_state, {cString label}, {cString reason}))\n"
    | none =>
      s!"    lf_model_spec_begin(lf_state, {cString label});\n" ++
      s!"    if (!lf_model_spec_end(lf_state, {call block symbol extra out}, &lf_err))\n"
  let items := inputs.filter (·.array)
  let inputVar := s!"    {inputType} *lf_in = lf_state->input;\n    (void)lf_in;\n" ++
    String.join (items.toList.map fun i =>
      s!"    {i.ty.cName} *lf_items_{i.param.name} = {value i};\n    (void)lf_items_{i.param.name};\n") ++
    "    lf_error lf_err = {0};\n    (void)lf_err;\n"
  let failed := "        return LF_MODEL_FAILED;\n"
  let mut requiresCode := ""
  if let some name := m.requires then
    let (block, entry) ← checkExport blocks exports name
    headers := headers.push block
    let problem := otherPredicate entry (leanArgs inputs block)
    requiresCode := "    bool lf_allowed = false;\n    (void)lf_allowed;\n" ++
      spec block entry.symbol "requires" #[] "&lf_allowed" problem ++ failed ++
      "    if (!lf_allowed)\n        return LF_MODEL_REJECTED;\n"
  let checks := m.checks.filter (·.label == "refines") ++ m.checks.filter (·.label != "refines")
  let mut body := ""
  let mut expected := ""
  let mut other : Option (CType × Option VTy) := none
  for check in checks do
    if check.label == "refines" then
      let (block, entry) ← checkExport blocks exports check.predicate
      headers := headers.push block
      let problem := otherArguments entry (leanArgs inputs block)
      if problem.isNone && entry.result != result.cType then
        other := some (entry.result, specType types entry.result)
      let evaluate := match other with
        | some (_, none) => "    lf_state->label = \"refines\";\n    if (false)\n"
        | _ => spec block entry.symbol "refines" #[] "lf_state->expected" problem
      let differs := if other.isSome then "true"
        else s!"!({result.same s!"*({result.cName} *)lf_state->expected" s!"*({result.cName} *)lf_state->actual"})"
      body := body ++ evaluate ++ failed ++
        s!"    if ({differs}) \{\n" ++
        "        lf_state->predicate = NULL;\n" ++ failed ++ "    }\n"
      expected := s!"static bool lf_model_expected_{index}(lf_model_state *lf_state) \{\n" ++ inputVar ++
        evaluate ++ "        return false;\n    return true;\n}\n\n"
    else
      let (block, entry) ← checkExport blocks exports check.predicate
      let problem := otherPredicate entry ((leanArgs inputs block).push result.cType)
      headers := headers.push block
      let actual := if result.byPointer then "lf_state->actual" else s!"*({result.cName} *)lf_state->actual"
      body := body ++ "    lf_holds = false;\n" ++
        spec block entry.symbol check.label #[actual] "&lf_holds" problem ++ failed ++
        s!"    if (!lf_holds) \{\n        lf_state->predicate = {cString check.predicate};\n" ++ failed ++ "    }\n"
  if let some (type, value?) := other then
    let printValue := match value? with
      | some value => value.print s!"*(const {value.cName} *)lf_value" ++ s!"\n    fprintf(stderr, \" ({shownType type})\");"
      | none => s!"(void)lf_value;\n    fprintf(stderr, \"a value of type {shownType type}\");"
    expected := expected ++ s!"static void lf_model_print_expected_{index}(const void *lf_value) \{\n    {printValue}\n}\n\n"
  let some first := checks[0]? | throw "LF_MODEL requires refines= or ensures="
  if checks.any (·.label != "refines") then body := "    bool lf_holds;\n" ++ body
  let inputCName := fun (p : Param) => (inputs.find? (·.param.name == p.name)).map (·.ty.cName)
  let cParams := fn.params.map fun p =>
    match p.kind with
    | .array .. => s!"const {(inputCName p).get!} *"
    | _ => (inputCName p).getD (((boundaryType p.boundary).map (·.cName)).getD "size_t")
  let prototype := s!"{result.cName} {m.name}({if cParams.isEmpty then "void" else ", ".intercalate cParams.toList});\n"
  let cArgs := fn.params.filterMap fun p =>
    match p.kind with
    | .length array => do
      let owner ← fn.params.find? (·.lean == array)
      return s!"({((boundaryType p.boundary).map (·.cName)).getD "size_t"})lf_in->lf_len_{owner.name}"
    | .array .. => some s!"lf_copy_{p.name}"
    | _ => some s!"lf_in->lf_arg_{p.name}"
  let cases := inputs.filter (!·.array) |>.foldl (init := "1") fun acc i => s!"lf_model_cases({acc}, {i.ty.caseCount})"
  let fields := String.join (inputs.toList.map fun i =>
    if i.array then s!"    {i.ty.cName} lf_arg_{i.param.name}[LF_MODEL_MAX_LENGTH];\n    size_t lf_len_{i.param.name};\n"
    else s!"    {i.ty.cName} lf_arg_{i.param.name};\n")
  let generate := String.join (inputs.toList.map fun i =>
    if i.array then
      s!"    {length i} = lf_model_length(lf_rng);\n" ++
      s!"    for (size_t lf_i = 0; lf_i < {length i}; lf_i++) \{\n" ++
      "        size_t lf_from = lf_model_repeat(lf_rng, lf_i);\n" ++
      s!"        {value i}[lf_i] = lf_from < lf_i ? {value i}[lf_from] : {i.ty.generator "lf_rng" "NULL"};\n    }\n"
    else s!"    {value i} = {i.ty.generator "lf_rng" "lf_pick"};\n")
  let simpler := String.join (inputs.toList.zipIdx.map fun (i, n) =>
    s!"    case {n}:\n" ++
    (if i.array then
      s!"        if (lf_model_shorter({value i}, sizeof *{value i}, &{length i}, &lf_n))\n            return true;\n" ++
      s!"        for (size_t lf_i = 0; lf_i < {length i}; lf_i++) \{\n" ++
      indent (i.ty.simpler s!"{value i}[lf_i]" "&lf_n") 12 ++ "        }\n"
    else indent (i.ty.simpler (value i) "&lf_n") 8) ++ "        break;\n")
  let printInput := String.join (inputs.toList.zipIdx.map fun (i, n) =>
    let sep := if n == 0 then "" else ", "
    if i.array then
      s!"    fprintf(stderr, \"{sep}{i.param.name}=[\");\n" ++
      s!"    for (size_t lf_i = 0; lf_i < {length i}; lf_i++) \{\n" ++
      "        if (lf_i)\n            fprintf(stderr, \", \");\n" ++
      s!"        {i.ty.print s!"{value i}[lf_i]"}\n    }\n    fprintf(stderr, \"]\");\n"
    else s!"    fprintf(stderr, \"{sep}{i.param.name}=\");\n    {i.ty.print (value i)}\n")
  let resultSize := match other with
    | some (_, some value) =>
      s!"sizeof({value.cName}) > sizeof({result.cName}) ? sizeof({value.cName}) : sizeof({result.cName})"
    | _ => s!"sizeof({result.cName})"
  let constInput := s!"    const {inputType} *lf_in = lf_input;\n    (void)lf_in;\n"
  let source :=
    s!"typedef struct \{\n{if fields.isEmpty then "    char lf_unused;\n" else fields}} {inputType};\n\n" ++
    s!"static void lf_model_generate_{index}(lf_model_rng *lf_rng, uint64_t *lf_pick, void *lf_input) \{\n" ++
    s!"    {inputType} *lf_in = lf_input;\n    (void)lf_in;\n    (void)lf_rng;\n    (void)lf_pick;\n{generate}}\n\n" ++
    s!"static lf_model_outcome lf_model_check_{index}(lf_model_state *lf_state) \{\n" ++ inputVar ++ requiresCode ++
    String.join (items.toList.map fun i =>
      s!"    {i.ty.cName} *lf_copy_{i.param.name} = lf_model_array({value i}, {length i}, sizeof *{value i});\n") ++
    "    lf_model_call_begin(lf_state);\n" ++
    s!"    *({result.cName} *)lf_state->actual = {m.name}({", ".intercalate cArgs.toList});\n" ++
    "    lf_model_call_end();\n" ++
    String.join (items.toList.map fun i => s!"    free(lf_copy_{i.param.name});\n") ++
    body ++ "    return LF_MODEL_PASSED;\n}\n\n" ++ expected ++
    s!"static bool lf_model_simpler_{index}(void *lf_input, size_t lf_argument, uint64_t lf_n) \{\n" ++
    s!"    {inputType} *lf_in = lf_input;\n    (void)lf_in;\n    (void)lf_n;\n" ++
    s!"    switch (lf_argument) \{\n{simpler}    default:\n        break;\n    }\n    return false;\n}\n\n" ++
    s!"static void lf_model_print_input_{index}(const void *lf_input) \{\n{constInput}{printInput}}\n\n" ++
    s!"static void lf_model_print_result_{index}(const void *lf_value) \{\n" ++
    s!"    {result.print s!"*(const {result.cName} *)lf_value"}\n" ++
    (if other.isSome then s!"    fprintf(stderr, \" ({result.cName})\");\n" else "") ++ "}\n\n" ++
    s!"static const lf_model_test lf_model_test_{index} = \{\n" ++
    s!"    .id = {cString m.id},\n    .label = {cString first.label},\n" ++
    s!"    .predicate = {if first.label == "refines" then "NULL" else cString first.predicate},\n" ++
    s!"    .input_size = sizeof({inputType}),\n    .result_size = {resultSize},\n" ++
    s!"    .arguments = {inputs.size},\n    .generate = lf_model_generate_{index},\n" ++
    s!"    .check = lf_model_check_{index},\n" ++
    s!"    .expected = {if expected.isEmpty then "NULL" else s!"lf_model_expected_{index}"},\n" ++
    s!"    .simpler = lf_model_simpler_{index},\n    .print_input = lf_model_print_input_{index},\n" ++
    s!"    .print_result = lf_model_print_result_{index},\n" ++
    s!"    .print_expected = lf_model_print_{if other.isSome then "expected" else "result"}_{index},\n};\n"
  let run := s!"lf_model_test_run(&lf_model_test_{index}, {cases}, lf_runs, lf_seed)"
  let used := (inputs.filter (!·.array) |>.map (·.ty)).push result ++ ((other.bind (·.2)).map (#[·])).getD #[]
  return {prototype, source, run, headers, types := used.flatMap (dependencies types)}

def modelTest (models : Array ModelFunction) (allBlocks : Array Block)
    (exports : Std.HashMap String (Array Export)) (descs : Array Desc) : String × Array FilePath := Id.run do
  let types : Types := descs.foldl (init := {}) fun acc d => acc.insert d.name d
  let mut support := ""
  let mut supported : Std.HashSet String := {}
  let mut sources : Array FilePath := #[]
  let mut prototypes := ""
  let mut functions := ""
  let mut calls := ""
  let mut headers : Array String := #[]
  for (m, index) in models.zipIdx do
    let blocks := if m.block.isEmpty then #[] else
      (m.block :: (allBlocks.filter (·.name != m.block) |>.toList.map (·.name))).toArray
    let result : Except String _ := do
      let some fn := m.signature
        | throw ((m.error.map (·.report m.name)).getD "not translated")
      testFunction index m fn blocks exports types
    match result with
    | .ok test =>
      for ty in test.types do
        unless supported.contains ty.cName do
          supported := supported.insert ty.cName
          support := support ++ typeSupport types ty
      prototypes := prototypes ++ test.prototype
      functions := functions ++ "\n" ++ test.source
      calls := calls ++ s!"    lf_failed |= {test.run};\n"
      for h in test.headers do unless headers.contains h do headers := headers.push h
      unless sources.contains m.file do sources := sources.push m.file
    | .error reason =>
      calls := calls ++ s!"    printf(\"%s: skipped: %s\\n\", {cString m.id}, {cString reason});\n"
  let includes := String.join ((headers.qsort (· < ·)).toList.map (s!"#include \"{·}.h\"\n"))
  return (·, sources) <| "#include \"leanfran_model_test.h\"\n" ++ includes ++ "\n" ++
    prototypes ++ (if support.isEmpty then "" else "\n" ++ (support.dropEnd 1).toString) ++ functions ++
    "\nint main(void) {\n" ++
    "    uint64_t lf_runs = lf_model_env(\"LEANFRAN_RUNS\", 200, 1, LF_MODEL_MAX_RUNS);\n" ++
    "    uint64_t lf_seed = lf_model_env(\"LEANFRAN_SEED\", 1, 0, LF_MODEL_MAX_SEED);\n" ++
    "    setenv(\"LEAN_BACKTRACE\", \"0\", 1);\n" ++
    "    lf_error lf_err = {0};\n" ++
    "    if (leanfran_init(&lf_err) != LF_OK) {\n" ++
    "        fprintf(stderr, \"leanfran: leanfran_init failed\");\n" ++
    "        fprintf(stderr, \": %s\\n\", lf_err.message ? lf_err.message : \"unknown error\");\n" ++
    "        lf_error_clear(&lf_err);\n        return 1;\n    }\n" ++
    (if sources.isEmpty then
      "    (void)lf_runs;\n    (void)lf_seed;\n" ++ calls ++
      "    fprintf(stderr, \"No model inputs were checked.\\n\");\n    return 1;\n"
    else
      "    int lf_failed = 0;\n" ++ calls ++ "    return lf_failed;\n") ++ "}\n"

def modelTestMake (out : FilePath) (config : Config) (sources : Array FilePath) : String :=
  let quote := fun (args : Array String) => (shellFlags args).replace "$" "$$" |>.replace "#" "\\#"
  let source := quote #[(out / modelTestSource).toString]
  let binary := quote #[(out / modelTestBinary).toString]
  "\nLEANFRAN_MODEL_SOURCES := " ++ quote (sources.map (·.toString)) ++ "\n" ++
  "LEANFRAN_MODEL_CFLAGS := " ++ quote config.cflags ++ "\n" ++
  "leanfran_default_goal := $(.DEFAULT_GOAL)\n" ++
  ".PHONY: leanfran-model-test\n" ++
  "leanfran-model-test:\n" ++
  "\t$(CC) -std=c11 -g -fno-wrapv -fsanitize=address,undefined,float-cast-overflow -fno-sanitize-recover=all " ++
  s!"$(CFLAGS) $(LEANFRAN_MODEL_CFLAGS) $(LEANFRAN_CFLAGS) {source} $(LEANFRAN_MODEL_SOURCES) " ++
  s!"$(LEANFRAN_SPEC_LDLIBS) $(LDLIBS) -o {binary}\n" ++
  s!"\t{binary}\n" ++
  ".DEFAULT_GOAL := $(leanfran_default_goal)\n"

end LeanC.Embed
