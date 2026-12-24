import LeanCpp.Marshal.Inspect

/-! JSON Schemas. All of a schema is known here, so generated code has it as a string. -/

open Lean

namespace LeanCpp.Marshal

inductive Dialect where
  | draft2020 | draft07 | openApi
  deriving BEq

/-- The value of `leanfran::SchemaDialect`. -/
def Dialect.cpp : Dialect → String
  | .draft2020 => "Draft2020_12"
  | .draft07 => "Draft07"
  | .openApi => "OpenApi30"

def Dialect.all : Array Dialect := #[.draft2020, .draft07, .openApi]

private def Dialect.definitions (d : Dialect) : String :=
  if d == .draft2020 then "$defs" else "definitions"

private abbrev Fields := Array (String × String)

private def str (s : String) : String := (Json.str s).compress

private def object (fields : Fields) : String :=
  "{" ++ ",".intercalate (fields.map fun (k, v) => s!"{str k}:{v}").toList ++ "}"

private def list (xs : Array String) : String := "[" ++ ",".intercalate xs.toList ++ "]"

private def typed (name : String) (rest : Fields := #[]) : Fields := #[("type", str name)] ++ rest

private def record (fields : Fields) : Fields :=
  typed "object" (#[("properties", object fields)] ++
    -- Draft 4, the base of OpenAPI 3.0, has no empty `required`.
    (if fields.isEmpty then #[] else #[("required", list (fields.map (str ·.1)))]) ++
    #[("additionalProperties", "false")])

private def names (xs : Array String) : Fields := typed "string" #[("enum", list (xs.map str))]

private def oneOf (xs : Array String) : Fields := #[("oneOf", list xs)]

/-- Limits of a number, each with whether it is exclusive, and of a length. -/
private structure Limits where
  lower? : Option (Int × Bool) := none
  upper? : Option (Int × Bool) := none
  /-- `Length` or `Items` -/
  size : String := ""
  least? : Option Int := none
  most? : Option Int := none

private def Limits.add (l : Limits) (key : String) (value : Int) : Limits :=
  let tighter (old? : Option (Int × Bool)) (new : Int × Bool) (less : Int → Int → Bool) :=
    match old? with
    | some old => if less old.1 new.1 || (old.1 == new.1 && new.2) then some new else some old
    | none => some new
  match key with
  | "minimum" => { l with lower? := tighter l.lower? (value, false) (· < ·) }
  | "exclusiveMinimum" => { l with lower? := tighter l.lower? (value, true) (· < ·) }
  | "maximum" => { l with upper? := tighter l.upper? (value, false) (· > ·) }
  | "exclusiveMaximum" => { l with upper? := tighter l.upper? (value, true) (· > ·) }
  | _ =>
    let value := max 0 value
    if key.startsWith "min" then { l with least? := some (max value (l.least?.getD 0)) }
    else { l with most? := some (min value (l.most?.getD value)) }

private def largestFloat : Int := 2 ^ 1024 - 2 ^ 971
private def largestFloat32 : Int := 2 ^ 128 - 2 ^ 104

private def number (n : Int) : String :=
  if n.natAbs == largestFloat.natAbs then (if n < 0 then "-" else "") ++ "1.7976931348623157e+308"
  else if n.natAbs == largestFloat32.natAbs then (if n < 0 then "-" else "") ++ "3.4028234663852886e+38"
  else toString n

private def Limits.fields (l : Limits) (d : Dialect) : Fields := Id.run do
  let mut out := #[]
  for (key, limit?) in [("minimum", l.lower?), ("maximum", l.upper?)] do
    let some (n, exclusive) := limit? | continue
    let flag := "exclusive" ++ key.capitalize
    if !exclusive then out := out.push (key, number n)
    else if d == .openApi then out := out ++ #[(key, number n), (flag, "true")]
    else out := out.push (flag, number n)
  if let some n := l.least? then out := out.push ("min" ++ l.size, toString n)
  if let some n := l.most? then out := out.push ("max" ++ l.size, toString n)
  return out

private def base64 : String :=
  "^(?:[A-Za-z0-9+/]{4})*(?:[A-Za-z0-9+/][AQgw]==|[A-Za-z0-9+/]{2}[AEIMQUYcgkosw048]=)?(?![\\s\\S])"

private structure Context where
  dialect : Dialect
  types : Std.HashMap (String × String) TypeDef
  /-- The types that become definitions: those that occur more than once. In OpenAPI 3.0, whose documents have no
      place for `definitions`, only those that contain themselves. -/
  shared : Std.HashSet (String × String)

private def definitionName (n : String × String) : String :=
  n.1.replace "::" "." ++ "." ++ n.2

mutual

private partial def Context.describe (c : Context) (d : Desc) (bounds : Array (String × Int) := #[]) : Fields :=
  let limited (type : String) (l : Limits) : Fields :=
    typed type ((bounds.foldl (fun l (k, v) => l.add k v) l).fields c.dialect)
  let between (lower upper : Int) := limited "integer" { lower? := some (lower, false), upper? := some (upper, false) }
  match d with
  | .nat => limited "integer" { lower? := some (0, false) }
  | .int => limited "integer" {}
  | .fin n => limited "integer" { lower? := some (0, false), upper? := some (n, true) }
  | .uint w => between 0 (2 ^ w - 1)
  | .sint w => between (-2 ^ (w - 1)) (2 ^ (w - 1) - 1)
  | .usize => between 0 (2 ^ 64 - 1)
  | .isize => between (-2 ^ 63) (2 ^ 63 - 1)
  | .float => limited "number" { lower? := some (-largestFloat, false), upper? := some (largestFloat, false) }
  | .float32 => limited "number" { lower? := some (-largestFloat32, false), upper? := some (largestFloat32, false) }
  | .bool => typed "boolean"
  | .string => limited "string" { size := "Length" }
  | .char => typed "string" #[("minLength", "1"), ("maxLength", "1")]
  | .unit =>
    if c.dialect == .openApi then typed "string" #[("nullable", "true"), ("enum", "[null]")] else typed "null"
  | .bytes => typed "string" #[("pattern", str base64),
      if c.dialect == .openApi then ("format", str "byte") else ("contentEncoding", str "base64")]
  | .list a | .array a =>
    typed "array" (#[("items", object (c.describe a))] ++
      (bounds.foldl (fun l (k, v) => l.add k v) ({ size := "Items" } : Limits)).fields c.dialect)
  | .prod a b => record #[("fst", object (c.describe a)), ("snd", object (c.describe b))]
  | .option a => oneOf #[object (record #[]), object (record #[("value", object (c.describe a))])]
  | .except e a =>
    oneOf (#[("error", e), ("value", a)].map fun (k, x) => object (record #[(k, object (c.describe x))]))
  | .refined a _ own => c.describe a (own ++ bounds)
  | .named ns ident | .boxed ns ident =>
    if c.shared.contains (ns, ident) then #[("$ref", str s!"#/{c.dialect.definitions}/{definitionName (ns, ident)}")]
    else c.body (ns, ident)

private partial def Context.body (c : Context) (n : String × String) : Fields :=
  let fields (v : Variant) := record (v.fields.map fun f => (f.path, object (c.describe f.desc f.bounds)))
  match (c.types[n]?.map (·.kind) : Option TypeKind) with
  | none => #[]
  | some (.record v) => fields v
  | some (.enumeration vs) => names (vs.map (·.name))
  | some (.sum vs) =>
    let (bare, others) := vs.partition (·.fields.isEmpty)
    let choices := (if bare.isEmpty then #[] else #[object (names (bare.map (·.name)))]) ++
      others.map fun v => object (record #[(v.name, object (fields v))])
    if others.isEmpty then names (bare.map (·.name)) else oneOf choices

end

/-- The occurrences of the named types in the schema of `root`, when each type is described once. -/
private def occurrences (types : Std.HashMap (String × String) TypeDef) (root : String × String) :
    Std.HashMap (String × String) Nat := Id.run do
  let mut count : Std.HashMap (String × String) Nat := {(root, 1)}
  let mut stack := #[root]
  while !stack.isEmpty do
    let n := stack.back!
    stack := stack.pop
    let some t := types[n]? | continue
    for v in t.kind.variants do
      for f in v.fields do
        for m in f.desc.names do
          if !count.contains m then stack := stack.push m
          count := count.insert m (count.getD m 0 + 1)
  return count

/-- Whether a type is in a cycle of types. `boxCycles` boxes the fields inside each cycle. -/
private def recursive (t : TypeDef) : Bool :=
  t.kind.variants.any (·.fields.any (·.desc.hasBox))

def schema (types : Std.HashMap (String × String) TypeDef) (root : String × String) (dialect : Dialect) : String :=
  let define (n : String × String) := dialect != .openApi || types[n]?.any recursive
  let shared := (occurrences types root).fold (fun s n k => if k > 1 && define n then s.insert n else s) {}
  let c : Context := { dialect, types, shared }
  let top := c.describe (.named root.1 root.2)
  -- Before Draft 2019-09, the keys next to a `$ref` have no effect.
  let top := if shared.contains root && dialect != .draft2020 then #[("allOf", list #[object top])] else top
  let uri := match dialect with
    | .draft2020 => #[("$schema", str "https://json-schema.org/draft/2020-12/schema")]
    | .draft07 => #[("$schema", str "http://json-schema.org/draft-07/schema#")]
    | .openApi => #[]
  let definitions := (shared.toArray.qsort fun a b => definitionName a < definitionName b).map fun n =>
    (definitionName n, object (c.body n))
  object (uri ++ top ++ if definitions.isEmpty then #[] else #[(dialect.definitions, object definitions)])

end LeanCpp.Marshal
