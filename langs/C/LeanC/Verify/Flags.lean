import LeanC.ClangAst

open Lean System
open LeanC.ClangAst

namespace LeanC.Verify

/-- What the compile flags and the preprocessed source of a C file say about the meaning of its functions. -/
structure Flags where
  target : Option String := none
  float : Option String := none
  layout : Option String := none
  overlap : Bool := false
  builtins : Bool := true
  gnuInline : Bool := false
  staticArrays : Bool := false
  wideLiterals : Std.HashSet Nat := {}
  deriving Inhabited

private def stoppingSanitizers : List String :=
  ["integer", "unsigned-integer-overflow", "unsigned-shift-base", "implicit-conversion", "implicit-integer-conversion",
    "implicit-integer-truncation", "implicit-unsigned-integer-truncation", "implicit-signed-integer-truncation",
    "implicit-integer-sign-change", "implicit-integer-arithmetic-value-change", "float-divide-by-zero"]

private def languageOf (flags : Array String) : Option String := Id.run do
  let mut language := none
  for (flag, i) in flags.zipIdx do
    if flag == "-x" || flag == "--language" then language := flags[i + 1]?
    else if flag.startsWith "--language=" then language := some (flag.drop 11).toString
    else if flag.startsWith "-x" then language := some (flag.drop 2).toString
  return language

def targetProblem (command : CompileCommand) (macros : Std.HashMap String String) : Option String :=
  let sizes := [("__SIZEOF_SHORT__", "short", "2"), ("__SIZEOF_INT__", "int", "4"), ("__SIZEOF_LONG__", "long", "8"),
    ("__SIZEOF_LONG_LONG__", "long long", "8"), ("__SIZEOF_SIZE_T__", "size_t", "8")].findSome?
    fun (key, name, size) =>
      let actual := macros[key]?.getD "unknown"
      if actual == size then none
      else some s!"the target is not LP64: {name} has {actual} bytes, the translation needs {size}"
  let language := (languageOf command.flags).filter fun name => name != "c" && name != "none"
  let cxx := ((command.compiler.splitOn "++").length > 1 && language.isNone &&
    (languageOf command.flags).isNone) || macros.contains "__cplusplus"
  let stops := command.flags.any fun flag => flag.startsWith "-fno-sanitize-recover" ||
    flag.startsWith "-fsanitize-trap" || flag == "-fsanitize-undefined-trap-on-error"
  let sanitizer := command.flags.findSome? fun flag =>
    if stops && flag.startsWith "-fsanitize=" then
      (((flag.drop 11).toString.splitOn ",").find? stoppingSanitizers.contains).map (s!"-fsanitize={·}")
    else none
  match sizes, language, sanitizer with
  | some problem, _, _ => some problem
  | none, some language, _ => some s!"compiled with -x {language}, the translation needs C"
  | none, none, some flag => some s!"compiled with {flag}, which stops operations that the translation computes"
  | none, none, none => if cxx then some s!"compiled with {command.compiler} as C++, the translation needs C" else none

private def unsafeFloatFlags : List String :=
  ["-Ofast", "-funsafe-math-optimizations", "-fassociative-math", "-freciprocal-math", "-fno-signed-zeros",
    "-ffinite-math-only", "-fno-honor-nans", "-fno-honor-infinities", "-fapprox-func", "-menable-no-nans",
    "-menable-no-infs", "-mreassociate", "-cl-fast-relaxed-math", "-cl-unsafe-math-optimizations",
    "-fsingle-precision-constant", "-mdaz-ftz", "-msoft-float", "-mgeneral-regs-only", "-mllvm"]

private def changesDouble (flag : String) : Bool :=
  unsafeFloatFlags.contains flag || flag.startsWith "-mrecip" || flag.startsWith "-mno-sse" ||
    (flag.startsWith "-ffp-model=" && flag != "-ffp-model=strict") ||
    (flag.startsWith "-fdenormal-fp-math=" && flag != "-fdenormal-fp-math=ieee") ||
    (flag.startsWith "-ffp-eval-method=" && flag != "-ffp-eval-method=source") ||
    (flag.startsWith "-mfpmath=" && flag != "-mfpmath=sse")

private def fusesByDefault (macros : Std.HashMap String String) : Bool :=
  !macros.contains "__x86_64__" || macros.contains "__FMA__" || macros.contains "__FMA4__"

def floatProblem (flags : Array String) (macros : Std.HashMap String String) : Option String :=
  let contract := (flags.filter (·.startsWith "-ffp-contract=")).back?
  let method := macros["__FLT_EVAL_METHOD__"]?.getD "0"
  if macros.contains "__FAST_MATH__" then some "compiled with -ffast-math, which changes double results"
  else if let some flag := flags.find? changesDouble then
    some s!"compiled with {flag}, which changes double results"
  else if let some flag := contract.filter (· != "-ffp-contract=off") then
    some s!"compiled with {flag}, which can contract double operations"
  else if contract.isNone && fusesByDefault macros then
    some "the target has FMA instructions and the flags do not contain -ffp-contract=off"
  else if method != "0" && method != "__FLT_EVAL_METHOD__" then
    some s!"FLT_EVAL_METHOD is {method}, the translation needs 0"
  else none

def layoutProblem (flags : Array String) : Option String :=
  flags.find? (fun flag => flag == "-fshort-enums" || flag == "-fpack-struct" || flag.startsWith "-fpack-struct=")
    |>.map (s!"compiled with {·}, which changes the size of the type")

private def relaxedAliasing (flags : Array String) : Bool :=
  (flags.filter (["-fstrict-aliasing", "-fno-strict-aliasing", "-relaxed-aliasing"].contains ·)).back?.any
    (· != "-fstrict-aliasing")

/-- The state of reading the tokens of preprocessed C source. -/
private structure Scan where
  word : String := ""
  last : String := ""
  brackets : Nat := 0
  within : Option (String × Nat) := none
  quote : Option Char := none
  text : String := ""
  escaped : Bool := false
  staticArrays : Bool := false
  optimize : Bool := false
  float : Option String := none
  layout : Option String := none
  wide : Std.HashSet Nat := {}

private def bare (name : String) : String :=
  if name.startsWith "__" && name.endsWith "__" then ((name.drop 2).dropEnd 2).toString else name

private def Scan.token (s : Scan) (token : String) : Scan :=
  let name := bare s.last
  {s with
    last := token
    staticArrays := s.staticArrays || (token == "static" && s.brackets > 0)
    layout := s.layout <|> if ["hardbool", "scalar_storage_order"].contains (bare token) then some (bare token) else none
    within := match s.within, token with
      | some (name, depth), "(" => some (name, depth + 1)
      | some (name, depth), ")" => if depth == 1 then none else some (name, depth - 1)
      | none, "(" => if name == "optimize" || name == "target" then some (name, 1) else none
      | within, _ => within
    brackets := if token == "[" then s.brackets + 1 else if token == "]" then s.brackets - 1 else s.brackets}

private def Scan.literal (s : Scan) : Scan :=
  match s.within with
  | some ("optimize", _) => {s with float := s.float <|> some "optimize", optimize := true}
  | some (name, _) => if (s.text.splitOn "fpmath").length > 1 then {s with float := s.float <|> some name} else s
  | none => s

private def decimal? (word : String) : Option Nat := do
  let digits := (word.takeWhile Char.isDigit).toString
  let suffix := (word.drop digits.length).toString
  guard (digits.length ≥ 19 && !digits.startsWith "0" && suffix.toList.all (fun c => c == 'l' || c == 'L'))
  digits.toNat?

private def Scan.flush (s : Scan) : Scan :=
  if s.word.isEmpty then s
  else
    let wide := match decimal? s.word with
      | some n => if n ≥ 2 ^ 63 then s.wide.insert n else s.wide
      | none => s.wide
    {s.token s.word with word := "", wide}

private def Scan.char (s : Scan) (c : Char) : Scan :=
  match s.quote with
  | some quote =>
    if s.escaped then {s with escaped := false}
    else if c == '\\' then {s with escaped := true}
    else if c == quote then {s.literal with quote := none}
    else {s with text := s.text.push c}
  | none =>
    if c.isAlphanum || c == '_' || c == '$' || (c == '.' && s.word.toList.head?.any Char.isDigit) ||
        c.toNat > 127 then {s with word := s.word.push c}
    else
      let s := s.flush
      if c.isWhitespace then s
      else if c == '"' || c == '\'' then {s.token (toString c) with quote := some c, text := ""}
      else s.token (toString c)

private def pragmaOf (line : String) : Option String :=
  let line := line.trimAscii.toString
  if line.startsWith "#" then
    let rest := (line.drop 1).trimAscii.toString
    if rest.startsWith "pragma" then some (rest.drop 6).trimAscii.toString else none
  else none

private def floatPragma (pragma : String) : Bool :=
  let words := (pragma.splitToList fun c => c.isWhitespace || c == '(' || c == ')' || c == ',').filter (!·.isEmpty)
  match words with
  | "STDC" :: "FP_CONTRACT" :: rest => rest.headD "" == "ON"
  | "STDC" :: "FENV_ROUND" :: _ => true
  | "clang" :: "fp" :: rest => rest != ["contract", "off"]
  | "GCC" :: "optimize" :: _ | "GCC" :: "target" :: _ | "float_control" :: _ => true
  | "fp_contract" :: rest => rest.headD "" != "off"
  | _ => false

/-- The meaning of the flags, `macros`, and preprocessed text of a C file. -/
def Flags.of (command : CompileCommand) (macros : Std.HashMap String String) (source : String) : Flags := Id.run do
  let mut scan : Scan := {}
  let mut pragma := none
  for line in source.splitOn "\n" do
    match (if scan.quote.isNone then pragmaOf line else none) with
    | some text =>
      if text.startsWith "GCC optimize" then scan := {scan with optimize := true}
      if pragma.isNone && floatPragma text then pragma := some text
    | none => scan := (line.foldl Scan.char scan).char '\n'
  let float := floatProblem command.flags macros
    <|> pragma.map (s!"'#pragma {·}' changes double results")
    <|> scan.float.map (s!"the attribute '{·}' can change double results")
  return {
    target := targetProblem command macros <|> scan.layout.map (s!"the attribute '{·}' changes a type for GCC")
    float, layout := layoutProblem command.flags
    overlap := relaxedAliasing command.flags || scan.optimize
    gnuInline := macros.contains "__GNUC_GNU_INLINE__"
    builtins := !command.flags.any fun flag => flag == "-fno-builtin" || flag == "-ffreestanding"
    staticArrays := scan.staticArrays, wideLiterals := scan.wide}

def Flags.read (command : CompileCommand) (extra : Array String) : IO Flags := do
  return .of command (← predefined command extra) (← preprocessed command extra)

end LeanC.Verify
