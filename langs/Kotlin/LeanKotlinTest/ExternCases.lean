import Lean
import LeanKotlin.RuntimeExterns

/-! One test for each extern of the runtime whose Lean declaration takes only sample types. -/

namespace LeanKotlinTest

/-- The values that a test passes for a parameter of the type. -/
class Sample (α : Type) where
  values : List α

/-- A text that tells every value apart, unlike `toString` of a `Float`. -/
class Render (α : Type) where
  render : α → String

export Render (render)

instance : Sample Nat := ⟨[0, 1, 2, 7, 255, 256, 65536, 4294967295, 4294967296, 9223372036854775807,
  9223372036854775808, 18446744073709551615, 18446744073709551616, 123456789012345678901234567890]⟩
instance : Sample Int := ⟨[0, 1, -1, 7, -7, 128, -129, 32768, -2147483649, 2147483648, 4611686018427387904,
  -4611686018427387905, 9223372036854775807, -9223372036854775808, 9223372036854775808, -123456789012345678901234567890]⟩
instance : Sample UInt8 := ⟨[0, 1, 3, 7, 8, 127, 128, 255]⟩
instance : Sample UInt16 := ⟨[0, 1, 3, 15, 16, 255, 256, 32767, 32768, 65535]⟩
instance : Sample UInt32 := ⟨[0, 1, 3, 31, 32, 65535, 65536, 2147483647, 2147483648, 4294967295]⟩
instance : Sample UInt64 := ⟨[0, 1, 3, 63, 64, 4294967296, 9223372036854775807, 9223372036854775808, 18446744073709551615]⟩
instance : Sample USize := ⟨[0, 1, 3, 63, 64, 4294967296, 9223372036854775807, 9223372036854775808, 18446744073709551615]⟩
instance : Sample Int8 := ⟨[0, 1, -1, 3, -7, 8, 127, -128]⟩
instance : Sample Int16 := ⟨[0, 1, -1, 3, -7, 16, 255, 32767, -32768]⟩
instance : Sample Int32 := ⟨[0, 1, -1, 3, -7, 32, 65536, 2147483647, -2147483648]⟩
instance : Sample Int64 := ⟨[0, 1, -1, 3, -7, 64, 4294967296, 9223372036854775807, -9223372036854775808]⟩
instance : Sample ISize := ⟨[0, 1, -1, 3, -7, 64, 4294967296, 9223372036854775807, -9223372036854775808]⟩
instance : Sample Float := ⟨[0.0, -0.0, 0.5, -0.5, 1.0, 1.5, -2.5, 3.7, 255.9, -129.2, 2147483648.0, 1.0e19, 1.0e300, 5.0e-324,
  1.0 / 0.0, -1.0 / 0.0, 0.0 / 0.0]⟩
instance : Sample Float32 := ⟨[0.0, -0.0, 0.5, -0.5, 1.0, 1.5, -2.5, 3.7, 255.9, -129.2, 2147483648.0, 1.0e19, 1.0e38, 1.0e-45,
  1.0 / 0.0, -1.0 / 0.0, 0.0 / 0.0]⟩
instance : Sample Bool := ⟨[false, true]⟩
instance : Sample Char := ⟨['\x00', 'a', '$', 'é', '猫', '🌱', '\uFFFF']⟩
instance : Sample String := ⟨["", "a", "$x\\\"\n\t", "é🌱猫", "aé🌱", "a\x00b", "\uFFFF", "𐀀"]⟩
instance : Sample ByteArray := ⟨[⟨#[]⟩, ⟨#[0]⟩, ⟨#[255, 128, 1]⟩, "é🌱".toUTF8, ⟨#[0xed, 0xa0, 0x80]⟩, ⟨#[0xc0, 0x80]⟩]⟩
instance : Sample FloatArray := ⟨[⟨#[]⟩, ⟨#[1.5, -0.0, 0.0 / 0.0]⟩]⟩
instance : Sample String.Pos.Raw := ⟨[⟨0⟩, ⟨1⟩, ⟨2⟩, ⟨3⟩, ⟨6⟩, ⟨100⟩, ⟨18446744073709551616⟩]⟩

@[noinline] instance : Render Nat := ⟨toString⟩
@[noinline] instance : Render Int := ⟨toString⟩
@[noinline] instance : Render UInt8 := ⟨fun x => toString x.toNat⟩
@[noinline] instance : Render UInt16 := ⟨fun x => toString x.toNat⟩
@[noinline] instance : Render UInt32 := ⟨fun x => toString x.toNat⟩
@[noinline] instance : Render UInt64 := ⟨fun x => toString x.toNat⟩
@[noinline] instance : Render USize := ⟨fun x => toString x.toNat⟩
@[noinline] instance : Render Int8 := ⟨fun x => toString x.toInt⟩
@[noinline] instance : Render Int16 := ⟨fun x => toString x.toInt⟩
@[noinline] instance : Render Int32 := ⟨fun x => toString x.toInt⟩
@[noinline] instance : Render Int64 := ⟨fun x => toString x.toInt⟩
@[noinline] instance : Render ISize := ⟨fun x => toString x.toInt⟩
@[noinline] instance : Render Float := ⟨fun x => if x.isNaN then "nan" else toString x.toBits.toNat⟩
@[noinline] instance : Render Float32 := ⟨fun x => if x.isNaN then "nan" else toString x.toBits.toNat⟩
@[noinline] instance : Render Bool := ⟨toString⟩
@[noinline] instance : Render Char := ⟨fun c => toString c.toNat⟩
@[noinline] instance : Render String := ⟨fun s => toString (s.toList.map (·.toNat))⟩
@[noinline] instance : Render ByteArray := ⟨fun b => toString (b.data.toList.map (·.toNat))⟩
@[noinline] instance : Render FloatArray := ⟨fun a => toString (a.data.toList.map render)⟩
@[noinline] instance : Render String.Pos.Raw := ⟨fun p => toString p.byteIdx⟩
@[noinline] instance : Render Ordering := ⟨fun | .lt => "lt" | .eq => "eq" | .gt => "gt"⟩
@[noinline, nospecialize] instance [Render α] : Render (Option α) := ⟨fun | none => "none" | some x => "some " ++ render x⟩
@[noinline, nospecialize] instance [Render α] [Render β] : Render (α × β) := ⟨fun (x, y) => render x ++ "," ++ render y⟩
@[noinline, nospecialize] instance [Render α] : Render (List α) := ⟨fun xs => toString (xs.map render)⟩
@[noinline, nospecialize] instance [Render α] : Render (Array α) := ⟨fun xs => toString (xs.toList.map render)⟩

/-- The C library and the JVM round the last bits of a transcendental function differently. -/
@[noinline] def approximate (x : Float) : String :=
  if x.isNaN then "nan" else if x.isInf || x == 0.0 then toString x else
    let (m, e) := x.frExp
    let m := (m * 4194304.0).round
    -- A result just below a power of two can round up to it.
    if m.abs == 4194304.0 then s!"{m / 2.0}e{e + 1}" else s!"{m}e{e}"

@[noinline] def approximate32 (x : Float32) : String :=
  if x.isNaN then "nan" else if x.isInf || x == 0.0 then toString x else
    let (m, e) := x.frExp
    let m := (m * 4096.0).round
    -- A result just below a power of two can round up to it.
    if m.abs == 4096.0 then s!"{m / 2.0}e{e + 1}" else s!"{m}e{e}"

@[noinline, nospecialize] def apply1 [Sample α] (f : α → String) : String :=
  " ".intercalate (Sample.values.map f)

@[noinline, nospecialize] def apply2 [Sample α] [Sample β] (f : α → β → String) : String :=
  "\n  ".intercalate (Sample.values.map fun x => apply1 (f x))

/-- Three parameters need fewer combinations. -/
@[noinline, nospecialize] def apply3 [Sample α] [Sample β] [Sample γ] (f : α → β → γ → String) : String :=
  "\n  ".intercalate ((Sample.values.take 6).map fun x => " | ".intercalate ((Sample.values.take 6).map fun y =>
    " ".intercalate ((Sample.values.take 6).map (f x y))))

open Lean Elab Command

private def samples : List Name :=
  [`Nat, `Int, `UInt8, `UInt16, `UInt32, `UInt64, `USize, `Int8, `Int16, `Int32, `Int64, `ISize, `Float, `Float32,
    `String, `Bool, `Char, `ByteArray, `FloatArray, `String.Pos.Raw]

/-- Externs whose samples need a bound, in `Externs.lean`. -/
private def byHand : List String :=
  ["lean_nat_pow", "lean_nat_shiftl", "lean_nat_powmod", "lean_byte_array_copy_slice", "lean_mk_empty_byte_array",
    "lean_mk_empty_float_array", "lean_string_utf8_get_bang", "lean_string_utf8_extract"]

/-- Functions that the C library computes, whose results `approximate` compares. -/
private def approximated : List String :=
  ["acos", "acosh", "asin", "asinh", "atan", "atan2", "atanh", "cbrt", "cos", "cosh", "exp", "exp2", "log", "log10",
    "log2", "pow", "sin", "sinh", "tan", "tanh"]

/-- The entry `index` of `entries[lo:hi]`. A binary search needs less generated code than a list of closures, and
    small functions compile faster than one large function. -/
private partial def search (index : Ident) (entries : Array Term) (lo hi : Nat) : CommandElabM Term := do
  if lo + 1 ≥ hi then return entries[lo]!
  let mid := (lo + hi) / 2
  let below ← search index entries lo mid
  let above ← search index entries mid hi
  let tree ← `(if $index < $(quote mid) then $below else $above)
  if hi - lo < 8 then return tree
  let name := mkIdent (.mkSimple s!"search_{lo}_{hi}")
  elabCommand (← `(@[noinline] def $name ($index : Nat) : String := $tree))
  `($name $index)

/-- Defines `automatic : Nat → String` with the text of each extern, and their number `automaticCount`. -/
elab "extern_cases" : command => do
  let env ← getEnv
  let mut decls : Std.HashMap String (Array Name) := {}
  for (n, _) in env.constants.map₁ do
    if n.isInternal || isPrivateName n || Linter.isDeprecated env n then continue
    if let some symbol := getExternNameFor env `c n then
      decls := decls.alter symbol fun names => some ((names.getD #[]).push n)
  let mut entries : Array Term := #[]
  for symbol in LeanKotlin.runtimeExterns do
    if byHand.contains symbol then continue
    for n in (decls.getD symbol #[]).qsort Name.lt do
      let some info := env.find? n | continue
      if (IR.findEnvDecl env n).isNone then continue
      let fit ← liftTermElabM <| Meta.forallTelescope info.type fun xs result => do
        -- `@&` is metadata of the type.
        let types ← xs.mapM fun x => return (← Meta.inferType x).consumeMData
        unless !xs.isEmpty && xs.size ≤ 3 && types.all (fun t => t.isConst && samples.contains t.constName!) do
          return none
        let decidable := result.isAppOf `Decidable
        let known := decidable || result.isAppOf `Option || result.isAppOf `Prod || result.isAppOf `Ordering ||
          result.isConst && samples.contains result.constName!
        return if known then some (xs.size, decidable) else none
      let some (arity, decidable) := fit | continue
      let f := mkCIdent n
      let (x, y, z) := (mkIdent `x, mkIdent `y, mkIdent `z)
      let call ← `($f $(#[x, y, z].extract 0 arity)*)
      let text ← if decidable then `(render (@decide _ $call))
        else if approximated.contains symbol then `(approximate $call)
        else if approximated.any (· ++ "f" == symbol) then `(approximate32 $call)
        else `(render $call)
      let body ← match arity with
        | 1 => `(apply1 fun $x => $text)
        | 2 => `(apply2 fun $x $y => $text)
        | _ => `(apply3 fun $x $y $z => $text)
      let case := mkIdent (.mkSimple s!"case_{symbol}")
      elabCommand (← `(@[noinline] def $case (_ : Unit) : String := $body))
      entries := entries.push (← `($(quote symbol) ++ ": " ++ $case ()))
      break
  let index := mkIdent `index
  let tree ← search index entries 0 entries.size
  elabCommand (← `(@[noinline] def $(mkIdent `automatic) ($index : Nat) : String := $tree))
  elabCommand (← `(def $(mkIdent `automaticCount) : Nat := $(quote entries.size)))

end LeanKotlinTest
