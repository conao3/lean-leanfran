import LeanC.Export
import Lean.Data.Json

open Lean

namespace LeanC

private def obj := Json.mkObj

private def jsType (name : String) : Json :=
  obj [("type", toJson name)]

private def integer (value : Int) : Json :=
  toJson value

private def tighter (key : String) (a b : Int) : Int :=
  if key.startsWith "min" || key == "exclusiveMinimum" then max a b else min a b

private def withBounds (schema : Json) (bounds : Array (String × Int)) : Json :=
  let limited : Array (String × Int) := bounds.foldl (init := #[]) fun limited (key, value) =>
    match limited.findIdx? (·.1 == key) with
    | some i => limited.modify i fun (key, old) => (key, tighter key old value)
    | none => limited.push (key, value)
  if limited.isEmpty then schema
  else if ["$ref", "anyOf", "oneOf", "allOf"].any (fun key => (schema.getObjVal? key).isOk) then
    obj [("allOf", .arr #[schema, obj (limited.toList.map fun (key, value) => (key, integer value))])]
  else
    limited.foldl (init := schema) fun s (key, value) =>
      let value := match s.getObjValAs? Int key with
        | .ok old => tighter key old value
        | .error _ => value
      s.setObjVal! key (integer value)

private def digitRange (low high : Char) : String :=
  if low == high then toString low else s!"[{low}-{high}]"

private def anyDigits : Nat → String
  | 0 => ""
  | 1 => "[0-9]"
  | n => s!"[0-9]\{{n}}"

private def alternatives (patterns : List String) : String :=
  match patterns with
  | [pattern] => pattern
  | patterns => s!"({"|".intercalate patterns})"

/-- The decimals from `low` to `high`, which have the same number of digits. -/
private partial def sameLength : List Char → List Char → String
  | a :: as, b :: bs =>
    if a == b then toString a ++ sameLength as bs
    else
      let zeros := as.map fun _ => '0'
      let nines := bs.map fun _ => '9'
      let next := Char.ofNat (a.toNat + 1)
      let last := Char.ofNat (b.toNat - 1)
      let first := if as == zeros then (a, none) else (next, some (toString a ++ sameLength as nines))
      let final := if bs == nines then (b, none) else (last, some (toString b ++ sameLength zeros bs))
      let middle := if first.1 ≤ final.1 then some (digitRange first.1 final.1 ++ anyDigits as.length) else none
      alternatives ([first.2, middle, final.2].filterMap id)
  | _, _ => ""

/-- The pattern of the decimals from `low` to `high`. -/
private def decimals (low high : Nat) : String :=
  let digits := fun (n : Nat) => (toString n).length
  let lengths := (List.range (digits high + 1)).filter fun n => digits low ≤ n && low ≤ high
  let patterns := lengths.map fun n =>
    let least := if n ≤ 1 then 0 else 10 ^ (n - 1)
    sameLength (toString (max low least)).toList (toString (min high (10 ^ n - 1))).toList
  if patterns.isEmpty then "(?!)" else s!"^{alternatives patterns}$"

private def decimalString (bounds : Array (String × Int)) : Json :=
  let (low, high) := bounds.foldl (init := ((0 : Int), (2 ^ 64 - 1 : Int))) fun (low, high) (key, value) =>
    match key with
    | "minimum" => (max low value, high)
    | "exclusiveMinimum" => (max low (value + 1), high)
    | "maximum" => (low, min high value)
    | "exclusiveMaximum" => (low, min high (value - 1))
    | _ => (low, high)
  let (low, high) := if high < low then (1, 0) else (low.toNat, high.toNat)
  obj [("type", "string"), ("pattern", toJson (decimals low high))]

private def record (properties : Array (String × Json)) (required : Array String) : Json :=
  obj [("type", "object"), ("properties", obj properties.toList),
    ("required", toJson required), ("additionalProperties", toJson false)]

private def tagged (key : String) (schema : Json) : Json :=
  record #[(key, schema)] #[key]

private def tuple (items : Array Json) : Json :=
  obj [("type", "array"), ("prefixItems", .arr items),
    ("minItems", toJson items.size), ("maxItems", toJson items.size)]

private def array (items : Json) : Json :=
  obj [("type", "array"), ("items", items)]

private def sanitize (value : String) : String :=
  value.foldl (fun acc c => acc ++ match c with
    | '?' => "_q"
    | '!' => "_bang"
    | '\'' => "_prime"
    | c => if (c.isAlphanum && c.toNat < 128) || c == '_' then c.toString else "_") ""

private def goTypeName (mod : Name) (desc : Desc) : String :=
  let name := desc.sourceName
  let name := if mod.isPrefixOf name && mod != name then name.replacePrefix mod .anonymous else name
  let parts := name.components.map lastComponent ++ desc.params.toList
  let base := String.join <| parts.flatMap fun p =>
    ((sanitize p).splitOn "_").filterMap fun s => if s.isEmpty then none else some s.capitalize
  if base.isEmpty || base.front.isDigit then "X" ++ base
  else if base == "Handle" || base == "Value" then "Lean" ++ base
  else base

private structure SchemaContext where
  descs : Array Desc
  names : Std.HashMap String String
  refPrefix : String

private structure SchemaState where
  active : Std.HashSet String := {}
  referenced : Std.HashSet String := {}
  definitions : Std.TreeMap String Json := {}

private abbrev SchemaM := ReaderT SchemaContext (StateM SchemaState)

private def primitive (ty : CType) : Json :=
  let unsigned := fun (bits : Nat) => withBounds (jsType "integer")
    #[("minimum", 0), ("maximum", Int.ofNat (2 ^ bits - 1))]
  let signed := fun (bits : Nat) =>
    let limit := Int.ofNat (2 ^ (bits - 1))
    withBounds (jsType "integer")
      (if bits == 64 then #[("minimum", -limit), ("exclusiveMaximum", limit)]
       else #[("minimum", -limit), ("maximum", limit - 1)])
  match ty with
  | .nat => withBounds (jsType "integer") #[("minimum", 0)]
  | .int => jsType "integer"
  | .bool => jsType "boolean"
  | .string => jsType "string"
  | .char => withBounds (jsType "string") #[("minLength", 1), ("maxLength", 1)]
  | .float | .float32 => jsType "number"
  | .uint8 => unsigned 8
  | .uint16 => unsigned 16
  | .uint32 => unsigned 32
  | .uint64 | .usize => decimalString #[]
  | .int8 => signed 8
  | .int16 => signed 16
  | .int32 => signed 32
  | .int64 => signed 64
  | .bytes => array (unsigned 8)
  | .floats => array (jsType "number")
  | .unit => obj [("type", "object"), ("additionalProperties", toJson false)]
  | .named _ => obj []

mutual

private partial def generateField (ty : CType) (bounds : Array (String × Int)) : SchemaM Json := do
  match ty with
  | .uint64 | .usize => return decimalString bounds
  | ty => return withBounds (← generateType ty) bounds

private partial def generateType (ty : CType) : SchemaM Json := do
  let .named key := ty | return primitive ty
  let ctx ← read
  let some desc := ctx.descs.find? (·.name == key) | return obj []
  if let some bound := desc.finBound then
    return withBounds (primitive .nat) #[("exclusiveMaximum", Int.ofNat bound)]
  match desc.shape with
  | .subtype =>
    let field := desc.ctors[0]!.fields[0]!
    generateField field.type field.bounds
  | .list | .array => return array (← generateType desc.item)
  | .option =>
    let item ← generateType desc.ctors[1]!.fields[0]!.type
    return obj [("anyOf", .arr #[item, jsType "null"])]
  | .pair => return tuple (← desc.ctors[0]!.fields.mapM fun f => generateType f.type)
  | _ => generateNamed desc

private partial def generateNamed (desc : Desc) : SchemaM Json := do
  let ctx ← read
  let name := ctx.names[desc.name]!
  let reference := obj [("$ref", toJson (ctx.refPrefix ++ name))]
  let st ← get
  if st.active.contains name then
    modify fun s => { s with referenced := s.referenced.insert name }
    return reference
  if st.definitions.contains name then return reference
  modify fun s => { s with active := s.active.insert name }
  let result ← match desc.shape with
    | .record =>
      let (props, keys) ← generateFields desc.ctors[0]! true
      pure (record props keys)
    | .enum =>
      if desc.ctors.size == 1 then
        pure (obj [("oneOf", .arr #[obj [("const", toJson desc.ctors[0]!.leanName)]])])
      else
        pure (obj [("type", "string"), ("enum", toJson (desc.ctors.map (·.leanName)))])
    | _ =>
      let variants ← desc.ctors.mapM fun ctor => do
        if ctor.fields.isEmpty then return obj [("const", toJson ctor.leanName)]
        let payload ← if !ctor.positional then do
            let (props, keys) ← generateFields ctor false
            pure (record props keys)
          else do
            let items ← ctor.fields.mapM fun f => generateField f.type f.bounds
            pure (if items.size == 1 then items[0]! else tuple items)
        return tagged ctor.leanName payload
      pure (obj [("oneOf", .arr variants)])
  modify fun s => { s with active := s.active.erase name }
  if (← get).referenced.contains name then
    modify fun s => { s with definitions := s.definitions.insert name result }
    return reference
  return result

private partial def generateFields (ctor : Constructor) (isRecord : Bool) :
    SchemaM (Array (String × Json) × Array String) := do
  let descs := (← read).descs
  let mut props := #[]
  let mut keys := #[]
  for field in ctor.fields do
    if field.flat then
      if let some parent := descs.find? (·.name == field.type.cName) then
        let (fields, required) ← generateFields parent.ctors[0]! true
        props := props ++ fields
        keys := keys ++ required
    else
      let key := field.jsonKey descs isRecord
      props := props.push (key, ← generateField field.type field.bounds)
      unless field.jsonOptional descs do keys := keys.push key
  return (props, keys)

end

private def schemaDocument (ctx : SchemaContext) (ty : CType) : Json :=
  let (root, st) := ((generateType ty).run ctx).run {}
  if st.definitions.isEmpty then root
  else root.setObjVal! "$defs" (obj st.definitions.toList)

def emitSchema (mod : Name) (cPrefix : String) (descs : Array Desc) (exports : Array Export) : String := Id.run do
  let roots := apiTypes exports
  let mut names : Std.HashMap String String := {}
  let mut used : Std.HashSet String := {}
  for desc in descs do
    let base := goTypeName mod desc
    let mut name := base
    let mut index := 2
    while used.contains name do
      name := base ++ toString index
      index := index + 1
    names := names.insert desc.name name
    used := used.insert name
  let context : SchemaContext := {descs, names, refPrefix := "#/$defs/"}
  let root := if roots.size == 1 then schemaDocument context roots[0]!
    else
      let definitions := roots.toList.map fun ty =>
        let key := ty.jsonName cPrefix
        let schema := schemaDocument {context with refPrefix := s!"#/$defs/{key}/$defs/"} ty
        (key, schema)
      obj [("$defs", obj definitions)]
  return (root.setObjVal! "$schema" "https://json-schema.org/draft/2020-12/schema").compress ++ "\n"

end LeanC
