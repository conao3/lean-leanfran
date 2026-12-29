import LeanJava.EmitJava
import LeanJava.Marshal.Inspect

open Lean Lean.IR Leanfran.Marshal

namespace LeanJava

private def docComment (doc? : Option String) : String :=
  match doc? with
  | none => ""
  | some doc =>
    let text := doc.trimAscii.toString.crlfToLf.replace "\r" "\n"
    let safe := (text.replace "\\" "&#92;").replace "*/" "*&#47;"
    "/**\n" ++ String.join ((safe.splitOn "\n").map fun s => " * " ++ s ++ "\n") ++ " */\n"

private partial def Desc.javaType (d : Desc) (boxed := false) : String :=
  let ty (primitive wrapper : String) := if boxed then wrapper else primitive
  match d with
  | .nat => "@Nat BigInteger"
  | .int => "BigInteger"
  | .bool => ty "boolean" "Boolean"
  | .string => "String"
  | .char => "@LeanChar " ++ ty "int" "Integer"
  | .float => ty "double" "Double"
  | .float32 => ty "float" "Float"
  | .unit => "LeanUnit"
  | .bytes => "LeanBytes"
  | .uint 8 => "@UInt8 " ++ ty "int" "Integer"
  | .uint 16 => "@UInt16 " ++ ty "int" "Integer"
  | .uint 32 => "@UInt32 " ++ ty "long" "Long"
  | .uint _ => "@UInt64 BigInteger"
  | .sint 8 => ty "byte" "Byte"
  | .sint 16 => ty "short" "Short"
  | .sint 32 => ty "int" "Integer"
  | .sint _ => ty "long" "Long"
  | .usize => "@USize BigInteger"
  | .isize => "@ISize " ++ ty "long" "Long"
  | .list a | .array a => s!"List<{a.javaType true}>"
  | .option a => s!"Optional<{a.javaType true}>"
  | .prod a b => s!"Pair<{a.javaType true}, {b.javaType true}>"
  | .except e a => s!"Except<{e.javaType true}, {a.javaType true}>"
  | .fin n =>
    let base := if n <= 2^31 then ty "int" "Integer"
      else if n <= 2^63 then ty "long" "Long" else "BigInteger"
    s!"@Fin({quoteJava (toString n)}) {base}"
  | .named pkg ident => s!"{pkg}.{ident}"
  | .refined base _ _ => base.javaType boxed

private partial def Desc.codecInputs (d : Desc) : Array Desc :=
  let rest := match d with
    | .list a | .array a | .option a | .refined a _ _ => a.codecInputs
    | .prod a b | .except a b => a.codecInputs ++ b.codecInputs
    | _ => #[]
  rest.push d

def TypeDef.cases (d : TypeDef) : Array Variant :=
  match d.kind with
  | .record v => #[v]
  | .enumeration vs | .sum vs => vs

private structure Render where
  borrowsError : Bool
  facade : String
  types : Array TypeDef
  codecs : Array Desc
  method : Name → String

private def indent (num : Nat) (s : String) : String :=
  let margin := String.ofList (List.replicate num ' ')
  "\n".intercalate (s.splitOn "\n" |>.map (fun line => if line.isEmpty then "" else margin ++ line))

private def output (s : String) : String :=
  "return " ++ s ++ ";\n"

private def block (head body : String) : String :=
  head ++ " {\n" ++ indent 4 body ++ "}\n"

private def joinLines (xs : Array String) : String :=
  String.join xs.toList

private def Render.codec (r : Render) (op : String) (d : Desc) (args : Array String) : String :=
  let i := (r.codecs.findIdx? (· == d)).getD r.codecs.size
  s!"_{op}{i}({joinArgs args})"

private def Render.check (r : Render) (d : Desc) (v path : String) : String :=
  r.codec "check" d #[v, path]

private def Render.toLean (r : Render) (d : Desc) (v : String) : String :=
  r.codec "to" d #[v]

private def Render.fromLean (r : Render) (d : Desc) (v : String) : String :=
  r.codec "from" d #[v]

private def assertName (i : Nat) : String :=
  s!"_assert{i}"

private def emitCheck (r : Render) (d : Desc) (i : Nat) : String :=
  let body := match d with
    | .nat => output "Lean.nat(value, path)"
    | .int => output "Lean.integer(value, path)"
    | .string => output "Lean.string(value, path)"
    | .uint 8 => output "(int) Lean.unsigned(Lean.require(value, path), 255, path)"
    | .uint 16 => output "(int) Lean.unsigned(Lean.require(value, path), 65535, path)"
    | .uint 32 => output "Lean.unsigned(Lean.require(value, path), 0xFFFF_FFFFL, path)"
    | .uint _ | .usize => output "Lean.unsigned(value, 64, path)"
    | .char => output "Lean.scalar(Lean.require(value, path), path)"
    | .fin n =>
      let bound := s!"new BigInteger({quoteJava (toString n)})"
      let v := if n <= 2^63 then "Lean.require(value, path)" else "value"
      let cast := if n <= 2^31 then "(int) " else ""
      output s!"{cast}Lean.finite({v}, {bound}, path)"
    | .option a =>
      "Lean.require(value, path);\n" ++
      output s!"value.map(item -> {r.check a "item" "path + \".value\""})"
    | .list a | .array a =>
      "Lean.require(value, path);\n" ++
      s!"var copy = new ArrayList<{a.javaType true}>(value.size());\n" ++
      "int index = 0;\n" ++
      block "for (var item : value)"
        s!"copy.add({r.check a "item" "path + \"[\" + index++ + \"]\""});\n" ++
      output "List.copyOf(copy)"
    | .prod a b =>
      "Lean.require(value, path);\n" ++
      output s!"new Pair<>({r.check a "value.fst()" "path + \".fst\""}, {r.check b "value.snd()" "path + \".snd\""})"
    | .except e a =>
      "Lean.require(value, path);\n" ++
      block s!"if (value instanceof Except.Err<{e.javaType true}, {a.javaType true}> invalid)"
        (output s!"new Except.Err<>({r.check e "invalid.error()" "path + \".error\""})") ++
      s!"var valid = (Except.Ok<{e.javaType true}, {a.javaType true}>) value;\n" ++
      output s!"new Except.Ok<>({r.check a "valid.value()" "path + \".value\""})"
    | .refined base id _ =>
      s!"value = {r.check base "value" "path"};\n{assertName id}(path, value);\n" ++ output "value"
    | _ => output "Lean.require(value, path)"
  block s!"static {d.javaType true} _check{i}({d.javaType true} value, String path)" body

private def scalarName : String → String
  | "u8" => "Scalar8"
  | "u16" => "Scalar16"
  | "u32" => "Scalar32"
  | "u64" | "usize" => "Scalar64"
  | "f32" => "Float32"
  | "f64" => "Float"
  | _ => ""

private def setField (r : Render) (f : Field) (value : String) : String :=
  let v := r.toLean f.desc s!"{value}.{f.ident}()"
  let store := match f.slot with
    | "obj" => s!"Rt.setObj(result, {f.pos}, {v});\n"
    | "none" => ""
    | other =>
      let u := match other with
        | "f64" => s!"Rt.unboxFloat({v})"
        | "f32" => s!"Rt.unboxFloat32({v})"
        | "u8" | "u16" | "u32" => s!"(int) Rt.unbox({v})"
        | _ => s!"Rt.unbox({v})"
      s!"Rt.set{scalarName other}(result, {f.pos}, {u});\n"
  store

private def getField (f : Field) (value : String) : String :=
  match f.slot with
  | "obj" => s!"Rt.getObj({value}, {f.pos})"
  | "none" => "Rt.box(0)"
  | other =>
    let x := s!"Rt.get{scalarName other}({value}, {f.pos})"
    match other with
    | "f32" => s!"Rt.boxFloat32({x})"
    | "f64" => s!"Rt.boxFloat({x})"
    | _ => s!"Rt.box({x})"

private def variantTo (r : Render) (v : Variant) (value : String) : String :=
  if let some i := v.trivial? then
    let field := v.fields[i]!
    output (r.toLean field.desc s!"{value}.{field.ident}()")
  else if v.objCount == 0 && v.scalarSize == 0 then
    output s!"Rt.box({v.tag})"
  else
    s!"var result = Rt.ctor({v.tag}, {v.objCount}, {v.scalarSize});\n" ++
    joinLines (v.fields.map (setField r · value)) ++ output "result"

private def variantFrom (r : Render) (v : Variant) (ctor : String) : String :=
  let args := v.fields.mapIdx fun j f =>
    let raw := if v.trivial? == some j then "value" else getField f "value"
    r.fromLean f.desc raw
  s!"new {ctor}({joinArgs args})"

private def findType (r : Render) (pkg ident : String) : TypeDef :=
  (r.types.find? (fun t => t.pkg == pkg && t.ident == ident)).getD default

private def encode (r : Render) (d : Desc) : String :=
  match d with
  | .nat | .int => output "Rt.integer(value)"
  | .bool => output "Rt.box(value ? 1 : 0)"
  | .char | .uint 8 | .uint 16 | .uint 32 | .sint 64 | .isize => output "Rt.box(value)"
  | .sint 8 => output "Rt.box(Byte.toUnsignedInt(value))"
  | .sint 16 => output "Rt.box(Short.toUnsignedInt(value))"
  | .sint 32 => output "Rt.box(Integer.toUnsignedLong(value))"
  | .sint _ => output "Rt.box(value)"
  | .uint _ | .usize => output "Rt.box(value.longValue())"
  | .fin n => output (if n <= 2^63 then "Rt.box(value)" else "Rt.integer(value)")
  | .float => output "Rt.boxFloat(value)"
  | .float32 => output "Rt.boxFloat32(value)"
  | .bytes => output "Rt.bytes(value)"
  | .string => output "Rt.string(value)"
  | .unit => output "Rt.box(0)"
  | .option a =>
    block "if (value.isEmpty())" (output "Rt.box(0)") ++
      "var result = Rt.ctor(1, 1, 0);\n" ++
      s!"Rt.setObj(result, 0, {r.toLean a "value.get()"});\n" ++ output "result"
  | .list a =>
    "Object result = Rt.box(0);\n" ++
    "var iterator = value.listIterator(value.size());\n" ++
    block "while (iterator.hasPrevious())" (
      "var cell = Rt.ctor(1, 2, 0);\n" ++
      s!"Rt.setObj(cell, 0, {r.toLean a "iterator.previous()"});\n" ++
      "Rt.setObj(cell, 1, result);\nresult = cell;\n") ++ output "result"
  | .array a =>
    "Object[] items = new Object[value.size()];\nint index = 0;\n" ++
    block "for (var item : value)" s!"items[index++] = {r.toLean a "item"};\n" ++
    output "Rt.array(items)"
  | .prod a b =>
    "var result = Rt.ctor(0, 2, 0);\n" ++
    s!"Rt.setObj(result, 0, {r.toLean a "value.fst()"});\n" ++
    s!"Rt.setObj(result, 1, {r.toLean b "value.snd()"});\n" ++ output "result"
  | .except e a =>
    block s!"if (value instanceof Except.Err<{e.javaType true}, {a.javaType true}> invalid)" (
      "var result = Rt.ctor(0, 1, 0);\n" ++
      s!"Rt.setObj(result, 0, {r.toLean e "invalid.error()"});\n" ++ output "result") ++
    s!"var valid = (Except.Ok<{e.javaType true}, {a.javaType true}>) value;\n" ++
    "var result = Rt.ctor(1, 1, 0);\n" ++
    s!"Rt.setObj(result, 0, {r.toLean a "valid.value()"});\n" ++ output "result"
  | .refined base _ _ => output (r.toLean base "value")
  | .named pkg ident =>
    match (findType r pkg ident).kind with
    | .record v => variantTo r v "value"
    | .enumeration vs =>
      "return switch (value) {\n" ++
      joinLines (vs.map fun v => s!"    case {v.ident} -> Rt.box({v.tag});\n") ++ "};\n"
    | .sum vs =>
      joinLines (vs.map fun v => block s!"if (value instanceof {pkg}.{ident}.{v.ident} variant)"
        (variantTo r v "variant")) ++
      "throw new InternalPanic(\"unknown Lean constructor\");\n"

private def decode (r : Render) (d : Desc) : String :=
  match d with
  | .nat | .int => output "Rt.asBigInteger(value)"
  | .bool => output "Rt.unbox(value) != 0"
  | .char | .uint 8 | .uint 16 | .sint 32 => output "(int) Rt.unbox(value)"
  | .uint 32 => output "Integer.toUnsignedLong((int) Rt.unbox(value))"
  | .uint _ | .usize => output "new BigInteger(Long.toUnsignedString(Rt.unbox(value)))"
  | .sint 8 => output "(byte) Rt.unbox(value)"
  | .sint 16 => output "(short) Rt.unbox(value)"
  | .sint _ | .isize => output "Rt.unbox(value)"
  | .fin n => output (if n <= 2^31 then "(int) Rt.unbox(value)"
      else if n <= 2^63 then "Rt.unbox(value)" else "Rt.asBigInteger(value)")
  | .float => output "Rt.unboxFloat(value)"
  | .float32 => output "Rt.unboxFloat32(value)"
  | .bytes => output "Rt.asBytes(value)"
  | .string => output "Rt.asString(value)"
  | .unit => output "LeanUnit.INSTANCE"
  | .option a =>
    output s!"Rt.tag(value) == 0 ? Optional.empty() : Optional.of({r.fromLean a "Rt.getObj(value, 0)"})"
  | .list a =>
    s!"var result = new ArrayList<{a.javaType true}>();\n" ++
    block "while (Rt.tag(value) != 0)" (
      s!"result.add({r.fromLean a "Rt.getObj(value, 0)"});\n" ++ "value = Rt.getObj(value, 1);\n") ++
    output "List.copyOf(result)"
  | .array a =>
    s!"var result = new ArrayList<{a.javaType true}>(Rt.arraySize(value));\n" ++
    block "for (int i = 0, size = Rt.arraySize(value); i < size; i++)"
      s!"result.add({r.fromLean a "Rt.arrayGet(value, i)"});\n" ++ output "List.copyOf(result)"
  | .prod a b =>
    output s!"new Pair<>({r.fromLean a "Rt.getObj(value, 0)"}, {r.fromLean b "Rt.getObj(value, 1)"})"
  | .except e a =>
    output s!"Rt.tag(value) == 0 ? new Except.Err<>({r.fromLean e "Rt.getObj(value, 0)"}) : new Except.Ok<>({r.fromLean a "Rt.getObj(value, 0)"})"
  | .refined base _ _ => output (r.fromLean base "value")
  | .named pkg ident =>
    let typ := s!"{pkg}.{ident}"
    let cases (vs : Array Variant) (branch : Variant → String) :=
      "return switch (Rt.tag(value)) {\n" ++
      joinLines (vs.map fun v => s!"    case {v.tag} -> {branch v};\n") ++
      "    default -> throw new InternalPanic(\"unknown Lean constructor tag\");\n};\n"
    match (findType r pkg ident).kind with
    | .record v => output (variantFrom r v typ)
    | .enumeration vs => cases vs (fun v => s!"{typ}.{v.ident}")
    | .sum vs =>
      if let #[v] := vs then output (variantFrom r v s!"{typ}.{v.ident}")
      else cases vs (fun v => variantFrom r v s!"{typ}.{v.ident}")

private def emitCodec (r : Render) (d : Desc) (i : Nat) : String :=
  emitCheck r d i ++ "\n" ++
    block s!"private static Object _to{i}({d.javaType} value)" (encode r d) ++ "\n" ++
    block s!"private static {d.javaType} _from{i}(Object value)" (decode r d) ++ "\n"

private partial def jsonRead (d : Desc) (x : String) (depth := 0) : String :=
  let arg := s!"_item{depth}"
  let reader (a : Desc) := s!"{arg} -> {jsonRead a arg (depth + 1)}"
  match d with
  | .bool => x ++ ".bool()"
  | .string => x ++ ".text()"
  | .unit => x ++ ".unit()"
  | .bytes => x ++ ".bytes()"
  | .float => x ++ ".float64()"
  | .float32 => x ++ ".float32()"
  | .sint 8 => s!"(byte) {x}.signed(8)"
  | .sint 16 => s!"(short) {x}.signed(16)"
  | .sint 32 | .char | .uint 8 | .uint 16 => s!"(int) {x}.signed(32)"
  | .sint _ | .isize | .uint 32 => x ++ ".signed(64)"
  | .fin n => if n <= 2^31 then s!"(int) {x}.signed(32)"
      else if n <= 2^63 then x ++ ".signed(64)" else x ++ ".integer()"
  | .uint _ | .usize | .nat | .int => x ++ ".integer()"
  | .option a => s!"{x}.option({reader a})"
  | .list a | .array a => s!"{x}.list({reader a})"
  | .prod a b => s!"{x}.pair({reader a}, {reader b})"
  | .except e a => s!"{x}.except({reader e}, {reader a})"
  | .refined a _ _ => jsonRead a x depth
  | .named pkg ident => s!"{pkg}.{ident}._readJson({x})"

private def boundedSchema (base : String) (bounds : Array (String × Int)) : String :=
  bounds.foldl (fun schema (key, value) =>
    s!"s.bound({schema}, {quoteJava key}, {quoteJava (toString value)})") base

private partial def jsonSchemaExpr : Desc → String
  | .nat => boundedSchema "s.type(\"integer\")" #[("minimum", 0)]
  | .int => "s.type(\"integer\")"
  | .uint bits => s!"s.integer(false, {bits})"
  | .sint bits => s!"s.integer(true, {bits})"
  | .usize => "s.integer(false, 64)"
  | .isize => "s.integer(true, 64)"
  | .fin n => boundedSchema (jsonSchemaExpr .nat) #[("exclusiveMaximum", n)]
  | .bool => "s.type(\"boolean\")"
  | .string => "s.type(\"string\")"
  | .char => "s.scalar()"
  | .float => "s.floating(64)"
  | .float32 => "s.floating(32)"
  | .unit => "s.unit()"
  | .bytes => "s.bytes()"
  | .list a | .array a => s!"s.array({jsonSchemaExpr a})"
  | .option a => s!"s.option({jsonSchemaExpr a})"
  | .prod a b => s!"s.pair({jsonSchemaExpr a}, {jsonSchemaExpr b})"
  | .except e a => s!"s.except({jsonSchemaExpr e}, {jsonSchemaExpr a})"
  | .refined a _ bounds => boundedSchema (jsonSchemaExpr a) bounds
  | .named pkg ident => s!"s.named({pkg}.{ident}.class, {pkg}.{ident}::_schema)"

private def fieldsSchema (v : Variant) : String :=
  let fields := v.fields.map fun f =>
    let schema := boundedSchema (jsonSchemaExpr f.desc) f.bounds
    s!"new JsonSchema.Field({quoteJava f.path}, {schema})"
  s!"s.object({joinArgs fields})"

private def schemaMethods (ident expr : String) : String :=
  block "public static String jsonSchema()" (output "jsonSchema(\"draft-2020-12\")") ++
  block "public static String jsonSchema(String target)"
    (output s!"JsonSchema.of(target, {ident}.class, {ident}::_schema)") ++
  block "public static java.util.Map<String, Object> _schema(JsonSchema s)" (output expr)

private def jsonMethods (t : TypeDef) : String :=
  let read (v : Variant) (ctor path node : String) :=
    let keys := v.fields.map fun f => quoteJava f.path
    let args := v.fields.map fun f => jsonRead f.desc s!"{node}.field({quoteJava f.path})"
    s!"{node}.fields({joinArgs keys});\n" ++
    output s!"{node}.construct({quoteJava path}, () -> new {ctor}({joinArgs args}))"
  let body := match t.kind with
    | .record v => read v t.ident t.ident "input"
    | .enumeration vs =>
      "return switch (input.text()) {\n" ++
      joinLines (vs.map fun v => s!"    case {quoteJava v.ident} -> {v.ident};\n") ++
      "    default -> throw input.error(\"unknown enum constant\");\n};\n"
    | .sum vs =>
      "input.fields(\"ctor\", \"fields\");\nvar tag = input.field(\"ctor\");\nvar data = input.field(\"fields\");\n" ++
      block "switch (tag.text())" (joinLines (vs.map fun v =>
        block s!"case {quoteJava v.ident} ->" (read v v.ident (t.ident ++ "." ++ v.ident) "data")) ++
        "default -> throw tag.error(\"unknown constructor\");\n")
  let schema := match t.kind with
    | .record v => fieldsSchema v
    | .enumeration vs => s!"s.enumeration({joinArgs (vs.map fun v => quoteJava v.ident)})"
    | .sum vs => s!"s.choice({joinArgs (vs.map fun v => v.ident ++ "._schema(s)")})"
  schemaMethods t.ident schema ++
  block s!"public static {t.ident} fromJson(String json)" (output "_readJson(JsonInput.parse(json))") ++
  block s!"public static {t.ident} _readJson(JsonInput input)" body

private def emitRecord (r : Render) (path header : String) (v : Variant) (methods : String) : String := Id.run do
  let checks := v.fields.map fun f => s!"{f.ident} = {r.facade}.{r.check f.desc f.ident (quoteJava s!"{path}.{f.path}")};\n"
  let invs := v.proofs.filterMap fun p => p.id?.map fun i =>
    let args := #[quoteJava s!"{path}.{p.invariant.field}"] ++ p.invariant.args.map (v.fields[·]!.ident)
    s!"{r.facade}.{assertName i}({joinArgs args});\n"
  let body := if checks.isEmpty && invs.isEmpty then "" else
    block s!"public {v.ident}" (joinLines (checks ++ invs))
  let fields := joinArgs (v.fields.flatMap fun f => #[quoteJava f.path, "this." ++ f.ident ++ "()"])
  let obj := s!"Json.object({fields})"
  let json := if methods.isEmpty then
      s!"Json.variant({quoteJava v.ident}, {obj})"
    else obj
  let methods := if methods.isEmpty then
      schemaMethods v.ident s!"s.variant({quoteJava v.ident}, {fieldsSchema v})"
    else methods
  return block header (body ++ block "public String toJson()" (output json) ++ methods)

private def typeSource (r : Render) (t : TypeDef) : String :=
  let params (v : Variant) := joinArgs (v.fields.map fun f => s!"{f.desc.javaType} {f.ident}")
  match t.kind with
  | .record v =>
    emitRecord r t.ident s!"public record {t.ident}({params v}) implements Json.Value" { v with ident := t.ident } (jsonMethods t)
  | .enumeration vs =>
    block s!"public enum {t.ident} implements Json.Value" (joinArgs (vs.map (·.ident)) ++ ";\n" ++
      block "public String toJson()" (output "Json.write(name())") ++ jsonMethods t)
  | .sum vs =>
    let permits := joinArgs (vs.map (fun v => s!"{t.ident}.{v.ident}"))
    let variants := vs.map fun v =>
      emitRecord r s!"{t.ident}.{v.ident}"
        s!"public record {v.ident}({params v}) implements {t.pkg}.{t.ident}" v ""
    block s!"public sealed interface {t.ident} extends Json.Value permits {permits}" (joinLines variants ++ jsonMethods t)

private structure CallArgs where
  prepare : String := ""
  cleanup : String := ""
  args : Array String := #[]

private def CallArgs.add (c : CallArgs) (r : Render) (p : Param) (d : Desc) (value : String) (i : Nat) :
    CallArgs :=
  if !liveParam p then c else
  let raw := s!"_arg{i}"
  let release := if p.borrow && p.ty.isPossibleRef then s!"Rt.dec({raw});\n" else ""
  { prepare := c.prepare ++ s!"Object {raw} = {r.toLean d value};\n",
    cleanup := c.cleanup ++ release, args := c.args.push (unbox p.ty raw) }

private def CallArgs.run (c : CallArgs) (body : String) : String :=
  c.prepare ++ (if c.cleanup.isEmpty then body else
    block "try" body ++ block "finally" c.cleanup)

private def emitDecider (r : Render) (d : Decider) (i : Nat) : String := Id.run do
  let mut args : CallArgs := {}
  let mut parameters := #["String path"]
  for ((p, desc), j) in (d.params.zip d.args).zipIdx do
    let v := s!"v{j}"
    parameters := parameters.push s!"{desc.javaType} {v}"
    args := args.add r p desc v j
  let invoke := s!"{r.method d.invariant.decider}({joinArgs args.args})"
  let message := quoteJava d.invariant.prop
  return block s!"static void {assertName i}({joinArgs parameters})" <|
    args.run (block s!"if ({invoke} == 0)" s!"throw new ValidationException(path, {message});\n")

private def emitPublic (gate : String) (r : Render) (f : PublicFn) : Except String String := do
  let mut args : CallArgs := {}
  let mut parameters := #[]
  let mut checks := ""
  for (kind, i) in f.sig.params.zipIdx do
    let some p := f.target.params[i]? | throw s!"incompatible IR parameters for {f.source}"
    let .value name d := kind | do
      if liveParam p then args := { args with args := args.args.push "Rt.box(0)" }
      continue
    let v := s!"_value{i}"
    parameters := parameters.push s!"{d.javaType} {name}"
    checks := checks ++ s!"{d.javaType} {v} = {r.check d name (quoteJava name)};\n"
    args := args.add r p d v i
  let invoke := s!"{r.method f.target.name}({joinArgs args.args})"
  let failure := if !f.sig.io then "" else
    block "if (Rt.tag(result) != 0)" (
      "Object error = Rt.getObj(result, 0);\n" ++
      (if r.borrowsError then "" else "Rt.inc(error);\n") ++
      s!"Object message = {r.method ``IO.Error.toString}(error);\n" ++
      block "try" "throw new java.io.IOException(Rt.asString(message));\n" ++
      block "finally" "Rt.dec(message);\n")
  let payload := if f.sig.est then "Rt.getObj(result, 0)" else "result"
  let throws := if f.sig.io then " throws java.io.IOException" else ""
  let body := if f.target.resultType.isVoid || f.target.resultType.isErased then
      s!"{invoke};\n" ++ output (r.fromLean f.sig.result "Rt.box(0)")
    else
      s!"Object result = {box f.target.resultType invoke};\n" ++
      block "try" (failure ++ output (r.fromLean f.sig.result payload)) ++ block "finally" "Rt.dec(result);\n"
  return block s!"public static {f.sig.result.javaType} {f.ident}({joinArgs parameters}){throws}" (gate ++ checks ++ args.run body)

private def source (mod : Name) (pkg version body : String) (isType := false) : String :=
  let imports := "import java.math.BigInteger;\nimport java.util.ArrayList;\nimport java.util.List;\nimport java.util.Optional;\n" ++
    "import io.github.conao3.leanfran.*;\nimport io.github.conao3.leanfran.rt.InternalPanic;\n" ++
    "import io.github.conao3.leanfran.rt.Json;\nimport io.github.conao3.leanfran.rt.JsonInput;\n" ++
    (if isType then "import io.github.conao3.leanfran.rt.JsonSchema;\n" else "") ++
    "import io.github.conao3.leanfran.rt.Rt;\n"
  s!"{generatedLine version (some mod)}package {pkg};\n\n{imports}\n{body}"

private def emitBridge (r : Render) (ir : Emit.Output) (narrow : Array String) (f : PublicFn)
    (bridge : Emit.Bridge) : Except String String := do
  let some copy := ir.original f.target.name | throw s!"missing original spec {f.source}"
  let mut args := #[]
  let mut raw := #[]
  let mut params := #[]
  let mut checks := #[]
  let mut cleanup := ""
  for (kind, i) in f.sig.params.zipIdx do
    let .value _ d := kind | throw "unsupported Java bridge argument"
    let some p := f.target.params[i]? | throw s!"incompatible Java bridge {f.source}"
    unless liveParam p do throw "unsupported erased Java bridge argument"
    let x := s!"x{i}"
    params := params.push s!"{javaType p.ty} {x}"
    raw := raw.push x
    let value := r.fromLean d (box p.ty x)
    let key := s!"{bridge.host}:{i}:"
    let width := if narrow.contains (key ++ "int") then 31 else if narrow.contains (key ++ "long") then 63 else 0
    if width > 0 then
      unless d == .nat do throw s!"narrow parameter must be a Nat: {bridge.host}"
      checks := checks.push s!"{value}.bitLength() > {width}"
      args := args.push (value ++ (if width == 31 then ".intValueExact()" else ".longValueExact()"))
    else args := args.push value
    if !p.borrow && p.ty.isPossibleRef then cleanup := cleanup ++ s!"Rt.dec({x});\n"
  let fallback := if checks.isEmpty then "" else
    block s!"if ({" || ".intercalate checks.toList})" (output s!"{copy}({joinArgs raw})")
  let invoke := s!"{bridge.host.replace "#" "."}({joinArgs args})"
  let result := r.toLean f.sig.result (r.check f.sig.result invoke "\"result\"")
  let body := output (unbox f.target.resultType result)
  return block s!"static {javaType f.target.resultType} {bridge.ident}({joinArgs params})" <|
    fallback ++ (if cleanup.isEmpty then body else block "try" body ++ block "finally" cleanup)

def publicSources (mod : Name) (pkg version gate : String) (m : PublicModule) (ir : Emit.Output)
    (hidden : Array Name) (narrow : Array String) :
    Except String (Array (String × String)) := do
  let ty t := Desc.named t.pkg t.ident
  let named := m.state.types.map ty
  let fields := m.state.types.flatMap fun t => t.cases.flatMap fun v => v.fields.map (·.desc)
  let params := m.functions.flatMap fun f => f.sig.params.filterMap fun p =>
    match p with | .value _ d => some d | _ => none
  let result := m.functions.map (·.sig.result)
  let proofs := m.state.proofBodies.flatMap (·.args)
  let ds := named ++ fields ++ params ++ result ++ proofs
  let codecs := (ds.flatMap Desc.codecInputs).toList.eraseDups.toArray
  let r := { borrowsError := ir.borrowsError, facade := m.facade, types := m.state.types, codecs, method := ir.method : Render }
  let mut out := #[]
  for t in m.state.types do
    unless t.external do
      out := out.push (t.ident ++ ".java", source mod pkg version (docComment t.doc? ++ typeSource r t) true)
  let mut funcs := #[]
  for f in m.functions do
    if hidden.contains f.source then continue
    let normal ← emitPublic gate r f
    let tag := if gate.isEmpty || f.sig.effectful then "" else s!"@LeanSpec({quoteJava f.source.toString})\n"
    if let some copy := ir.original f.target.name then
      funcs := funcs.push (docComment f.doc? ++ normal)
      let original ← emitPublic gate { r with method := fun n => if n == f.target.name then copy else r.method n } { f with ident := "_spec_" ++ f.ident }
      funcs := funcs.push (tag ++ original)
    else funcs := funcs.push (docComment f.doc? ++ tag ++ normal)
  for b in ir.bridges do
    let some f := m.functions.find? (·.target.name == b.spec) | throw s!"no Java signature for {b.spec}"
    funcs := funcs.push (← emitBridge r ir narrow f b)
  let conversions := codecs.mapIdx (fun i d => emitCodec r d i)
  let invs := m.state.proofBodies.mapIdx (fun i d => emitDecider r d i)
  let body :=
    s!"private {m.facade}() \{}\n\n" ++ "\n".intercalate (funcs ++ invs ++ conversions).toList
  let api := block s!"public final class {m.facade}" body
  return out.push (m.facade ++ ".java", source mod pkg version api)

end LeanJava
