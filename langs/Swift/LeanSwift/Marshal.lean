import LeanSwift.Marshal.Inspect

open Lean Lean.IR Leanfran.Marshal

namespace LeanSwift

private def docComment (doc? : Option String) : String :=
  match doc? with
  | none => ""
  | some doc =>
    let text := doc.trimAscii.toString.crlfToLf.replace "\r" "\n"
    String.join ((text.splitOn "\n").map fun s => "/// " ++ s ++ "\n")

private def array (xs : Array String) := "[" ++ joinArgs xs ++ "]"

private def limits (xs : Array (String × Int)) :=
  array (xs.map fun (k,v) => s!"({quoteSwift k}, \"{v}\")")

private def qualified (path pkg ident : String) : String :=
  (if pkg.startsWith (path ++ ".") then (pkg.splitOn ".").getLast! else pkg) ++ "." ++ ident

private partial def Desc.swift (path : String) : Desc → String
  | .nat | .fin _ => "LeanNat"
  | .int => "LeanInt" | .string => "String" | .char => "Unicode.Scalar"
  | .bool => "Bool" | .float => "Double" | .float32 => "Float"
  | .unit => "LeanUnit" | .bytes => "LeanBytes"
  | .uint w => s!"UInt{w}" | .sint w => s!"Int{w}"
  | .usize => "UInt" | .isize => "Int"
  | .list a | .array a => s!"[{a.swift path}]"
  | .option a => a.swift path ++ "?"
  | .prod a b => s!"LeanPair<{a.swift path}, {b.swift path}>"
  | .except e a => s!"LeanExcept<{e.swift path}, {a.swift path}>"
  | .named pkg ident => qualified path pkg ident
  | .refined a .. => a.swift path

private partial def Desc.checked : Desc → Bool
  | .fin _ | .refined .. | .float | .float32 | .named .. => true
  | .list a | .array a | .option a => a.checked
  | .prod a b | .except a b => a.checked || b.checked
  | _ => false

private structure Context where
  path : String
  stem : String
  state : MarshalState
  ir : Emit.Output

private def Context.proof (r : Context) (i : Nat) : String := Id.run do
  let d := r.state.proofBodies[i]!
  let inv := d.invariant
  let mut args := #[]
  let mut owned := #[]
  for (p,j) in d.params.zipIdx do
    if liveParam p then
      args := args.push s!"a[{j}]"
      if !p.borrow && p.ty.isPossibleRef then owned := owned.push (toString j)
  let fn := "{ a in " ++ r.stem ++ "." ++ r.ir.method inv.decider ++ "(" ++ array args ++ ") }"
  return s!"LeanProof({quoteSwift inv.field}, {quoteSwift inv.prop}, {fn}, {array owned})"

private partial def Context.codec (r : Context) : Desc → String
  | .nat => "RT.natCodec" | .int => "RT.intCodec"
  | .string => "RT.stringCodec" | .bool => "RT.boolCodec" | .char => "RT.charCodec"
  | .float => "RT.floatCodec" | .float32 => "RT.float32Codec"
  | .unit => "RT.unitCodec" | .bytes => "RT.bytesCodec"
  | .fin n => s!"RT.fin(\"{(n : Int) - 1}\")"
  | .list a => r.codec a ++ ".sequence(list: true)"
  | .array a => r.codec a ++ ".sequence(list: false)"
  | .option a => r.codec a ++ ".option()"
  | .prod a b => s!"{r.codec a}.pair({r.codec b})"
  | .except e a => s!"{r.codec e}.except({r.codec a})"
  | .named pkg ident => qualified r.path pkg ident ++ "._codec"
  | .refined a i bounds => s!"{r.codec a}.refined({r.proof i}, {limits bounds})"
  | d => s!"RT.fixed({d.swift r.path}.self)"

private def Context.variant (r : Context) (v : Variant) : String :=
  let fields := array (v.fields.map fun f =>
    s!"LeanField({quoteSwift f.path}, {r.codec f.desc}.shape, {quoteSwift f.slot}, {f.pos}, {limits f.bounds})")
  let proofs := array (v.proofs.filterMap fun p => p.id?.map r.proof)
  let trivial := (v.trivial?.map toString).getD "nil"
  let name := quoteSwift (Leanfran.capitalizeIdent (Leanfran.componentString v.ctor))
  s!"LeanVariant({name}, {v.tag}, {v.objCount}, {trivial}, {fields}, {proofs})"

private def block (head body : String) :=
  head ++ " {\n" ++ String.join ((body.splitOn "\n").filter (!·.isEmpty) |>.map ("  " ++ · ++ "\n")) ++ "}\n"

private def Context.typeSource (r : Context) (t : TypeDef) : String := Id.run do
  let (decl, kind, vs) := match t.kind with
    | .record v => ("struct", "record", #[v])
    | .enumeration vs => ("enum", "enum", vs)
    | .sum vs => ("indirect enum", "sum", vs)
  let record := kind == "record"
  let mut body := ""
  let mut encode := ""
  let mut decode := ""
  for v in vs do
    let params := v.fields.map fun f => s!"{f.ident}: {f.desc.swift r.path}"
    let boxed := array (v.fields.mapIdx fun i f =>
      let x := if record then "v." ++ f.ident else s!"x{i}"
      s!"{r.codec f.desc}.box({x})")
    let unpack := v.fields.mapIdx fun i f => s!"{r.codec f.desc}.read(xs[{i}])"
    let read := if v.fields.isEmpty then "" else s!"let xs = _variants[{v.tag}].unpack(v)\n"
    if record then
      for param in params do body := body ++ s!"public let {param}\n"
      let checked := !v.proofs.isEmpty || v.fields.any (·.desc.checked)
      let assign := String.join (v.fields.toList.map fun f => s!"self.{f.ident} = {f.ident}\n")
      let tail := if checked then " throws" else ""
      body := body ++ block s!"public init({joinArgs params}){tail}"
        (assign ++ if checked then "try Self._codec.validate(self)" else "")
      body := body ++ block "private init(_raw xs: [LeanVal])" (String.join
        ((v.fields.zip unpack).toList.map fun (f, x) => s!"self.{f.ident} = {x}\n"))
      encode := s!"_variants[0].pack({boxed})"
      decode := "Self(_raw: _variants[0].unpack(v))"
    else
      let args (xs : Array String) := if xs.isEmpty then "" else "(" ++ joinArgs xs ++ ")"
      body := body ++ s!"case {v.ident}{args params}\n"
      let pat := args (v.fields.mapIdx fun i _ => s!"let x{i}")
      encode := encode ++ s!"case .{v.ident}{pat}: return _variants[{v.tag}].pack({boxed})\n"
      let values := args ((v.fields.zip unpack).map fun (f,x) => s!"{f.ident}: {x}")
      let result := s!"{read}return .{v.ident}{values}\n"
      decode := if vs.size == 1 then result else decode ++ s!"case {v.tag}:\n{result}"
  unless record do
    encode := block "switch v" encode
    if vs.size > 1 then decode := block "switch RT.tag(v)" (decode ++ "default: fatalError(\"unknown constructor\")")
    body := body ++ block "public init(validating value: Self) throws" "try Self._codec.validate(value)\nself = value"
  body := body ++ block "private static var _variants: [LeanVariant]" (array (vs.map r.variant))
  let shape := ".named(" ++ quoteSwift (t.pkg ++ "." ++ t.ident) ++ ", " ++ quoteSwift kind ++ ", { _variants })"
  body := body ++ block "public static var _codec: LeanCodec<Self>"
    ("LeanCodec(" ++ shape ++ ", { v in\n" ++ encode ++ "\n}, { v in\n" ++ decode ++ "\n})")
  return block s!"public {decl} {t.ident}: LeanJsonValue" body

private def Context.function (r : Context) (embedded : Bool) (f : PublicFn) (original := false) : String := Id.run do
  let mut params := #[]
  let mut args := #[]
  let mut body := if embedded then "try _fresh.get()\n" else ""
  let mut checked := embedded || f.sig.io
  for ((arg,p),i) in (f.sig.params.zip f.target.params).zipIdx do
    let .value name d := arg | do
      if liveParam p then args := args.push "LeanVal()"
      continue
    params := params.push s!"_ _v{i}: {d.swift r.path}"
    if d.checked then
      checked := true
      body := body ++ s!"try {r.codec d}.validate(_v{i}, {quoteSwift ("$." ++ name)})\n"
    if liveParam p then
      body := body ++ s!"let _a{i} = {r.codec d}.box(_v{i})\n"
      if p.borrow && p.ty.isPossibleRef then body := body ++ "defer { RT.dec(_a" ++ toString i ++ ") }\n"
      args := args.push s!"_a{i}"
  let method := if original then r.ir.original else r.ir.method
  body := body ++ s!"let result = {method f.target.name}({array args})\n" ++ "defer { RT.dec(result) }\n"
  if f.sig.io then
    body := body ++ block "if RT.tag(result) != 0"
      (s!"let message = {r.ir.method ``IO.Error.toString}([RT.inc(result.obj!.fields[0])])\n" ++
        "defer { RT.dec(message) }\nthrow LeanIOError(message.text)")
  let value := if f.sig.est then "result.obj!.fields[0]" else "result"
  let effect := if checked then " throws" else ""
  let ident := if original then "_spec_" ++ f.ident else f.ident
  return block s!"public static func {ident}({joinArgs params}){effect} -> {f.sig.result.swift r.path}"
    (body ++ s!"return {r.codec f.sig.result}.read({value})")

private def Context.bridge (r : Context) (spec : Name) (index : Nat) (host : String) (f : PublicFn) : String := Id.run do
  let target := if host.contains '.' then host else s!"_LeanfranHosts.target{index}"
  let mut body := s!"let host = {target}\n"
  let mut args := #[]
  let mut release := ""
  for (arg, p) in f.sig.params.zip f.target.params do
    let .value _ d := arg | continue
    let i := args.size
    let value := s!"{r.codec d}.read(a[{i}])"
    body := body ++ s!"let x{i} = try {value}.nativeValue()\n"
    if !p.borrow && p.ty.isPossibleRef then release := release ++ s!"RT.dec(a[{i}])\n"
    args := args.push s!"x{i}"
  body := body ++ release ++ s!"let value = host({joinArgs args})\n"
  let result := s!"{f.sig.result.swift r.path}.self.modelValue(value)"
  let call := block "do" (body ++ s!"return {r.codec f.sig.result}.box({result})")
  return block s!"private static func bridge{index}(_ a: [LeanVal]) -> LeanVal"
    (call.trimAsciiEnd.toString ++ block " catch" s!"return {r.ir.original spec}(a)")

def publicSource (path stem : String) (m : PublicModule) (ir : Emit.Output) (hosts : Array PublicFn) (embedded := false) : String :=
  let r : Context := { path, stem, state := m.state, ir }
  let types := (m.state.types.filter fun t => !t.external).map fun t => docComment t.doc? ++ r.typeSource t
  let bridges := (ir.bridges.zip hosts).map fun ((n,i,sym),f) => r.bridge n i sym f
  let originals := if embedded then m.functions.map (fun f => r.function true f true) else #[]
  let api := String.join (types ++ bridges ++ originals ++ m.functions.map (fun f => docComment f.doc? ++ r.function embedded f)).toList
  String.join ((api.splitOn "\n").filter (!·.isEmpty) |>.map ("  " ++ · ++ "\n"))

end LeanSwift
