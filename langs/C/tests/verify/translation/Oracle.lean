import LeanCModel.Fixture

open LeanCModel.«fixture» hiding «decide» «pure» «some»

abbrev P := StateM (List String)

def word : P String := do
  match ← get with
  | w :: rest => set rest; return w
  | [] => return "0"

def int : P Int := return (← word).toInt!
def nat : P Nat := return (← word).toNat!
def u8 : P UInt8 := return UInt8.ofNat (← nat)
def i8 : P Int8 := return Int8.ofInt (← int)
def i32 : P Int32 := return Int32.ofInt (← int)
def i64 : P Int64 := return Int64.ofInt (← int)
def u16 : P UInt16 := return UInt16.ofNat (← nat)
def u32 : P UInt32 := return UInt32.ofNat (← nat)
def u64 : P UInt64 := return UInt64.ofNat (← nat)
def usize : P USize := return USize.ofNat (← nat)
def flagArg : P Bool := return (← nat) != 0
def double : P Float := return Float.ofBits (← u64)
def point : P Geo.Point := return {x := ← i32, y := ← i32}

def color : P Geo.Color := do
  match ← nat with
  | 0 => return .red
  | 1 => return .green
  | _ => return .blue

def shape : P Geo.Shape := do
  let tag ← nat
  let a ← i32
  let b ← i64
  let c ← color
  match tag with
  | 0 => return .circle a
  | 1 => return .rect a b.toInt32
  | 2 => return .pair a b
  | 3 => if h : 0 ≤ a then return .tinted c a h else return .dot
  | _ => return .dot

def showShape : Geo.Shape → String
  | .circle r => s!"0 {r}"
  | .rect w h => s!"1 {w} {h}"
  | .pair a b => s!"2 {a} {b}"
  | .tinted c r _ => s!"3 {c.ctorIdx} {r}"
  | .dot => "4"

def itemArg : P «item» := do
  let qty ← u32
  let price ← i64
  let weight ← usize
  if h : Int.ofNat qty.toNat ≥ (1 : Int) then return ⟨qty, h, price, weight⟩
  else return ⟨1, by decide, price, weight⟩

def array (elem : P α) : P (Array α) := do
  let n ← nat
  let mut xs := #[]
  for _ in [0:n] do xs := xs.push (← elem)
  return xs

def exc : C.Exc → String
  | .signedOverflow => "signedOverflow"
  | .divByZero => "divByZero"
  | .shiftOutOfRange => "shiftOutOfRange"
  | .floatToIntOutOfRange => "floatToIntOutOfRange"
  | .indexOutOfRange => "indexOutOfRange"
  | .diverged => "diverged"
  | .missingReturn => "missingReturn"
  | .inactiveMember => "inactiveMember"

def result (fmt : α → String) : C.M α → String
  | .ok value => fmt value
  | .error e => "!" ++ exc e

def bits (x : Float) : String := if x.isNaN then "nan" else toString x.toBits

def flag (b : Bool) : String := if b then "1" else "0"

def status : C.Status → Nat
  | .ok => 0
  | .invalid => 1
  | .except => 2
  | .io => 3
  | .notInitialized => 4

def outcome (fmt : α → String) : C.Status × Option α → String
  | (.ok, some v) => s!"0 {fmt v}"
  | (s, _) => s!"{status s} -"

def evaluate (name : String) : P String := do
  match name with
  | "clamp" => return toString («clamp» (← i32) (← i32) (← i32))
  | "add_i32" => return result toString («add_i32» (← i32) (← i32))
  | "twice" => return result toString («twice» (← i32))
  | "clamp_plus" => return result toString («clamp_plus» (← i32))
  | "arith_u32" => return toString («arith_u32» (← u32) (← u32))
  | "div_mod" => return result toString («div_mod» (← i32) (← i32))
  | "shifts" => return result toString («shifts» (← i32) (← i32))
  | "ushift" => return result toString («ushift» (← u64) (← i32))
  | "narrow" => return result toString («narrow» (← i8) (← u16))
  | "conv" => return result toString («conv» (← i64))
  | "logic" => return result toString («logic» (← i32) (← i32))
  | "ternary" => return result toString («ternary» (← i32) (← i32))
  | "bools" => return result toString («bools» (← flagArg) (← flagArg) (← i32))
  | "doubles" => return bits («doubles» (← double) (← double))
  | "d2i" => return result toString («d2i» (← double))
  | "i2d" => return bits («i2d» (← i64) (← u64))
  | "dcmp" => return flag («dcmp» (← double) (← double))
  | "loop_while" => return result toString («loop_while» (← u32))
  | "loop_do" => return result toString («loop_do» (← i32))
  | "loop_for" => return result toString («loop_for» (← i32))
  | "nested_loops" => return result toString («nested_loops» (← i32))
  | "choose" => return result toString («choose» (← i32))
  | "switch_loop" => return result toString («switch_loop» (← i32))
  | "sum" => return result toString («sum» (← array i64))
  | "at" => return result toString («at» (← array i32) (← i32))
  | "total" => return result toString («total» (← array itemArg))
  | "item_value" => return result toString («item_value» (← itemArg))
  | "dot" => return result toString («dot» (← point) (← point))
  | "pick" =>
    let p := «pick» (← point) (← point) (← flagArg)
    return s!"{p.x} {p.y}"
  | "safe_div" =>
    return result (fun (s, out) => s!"{status s} {(out.map toString).getD "-"}")
      («safe_div» (← i32) (← i32))
  | "sum_twice" => return result toString («sum_twice» (← array i64))
  | "sum_prefix" => return result toString («sum_prefix» (← array i64) (← u32))
  | "div_sum" => return result (outcome toString) («div_sum» (← i32) (← i32) (← i32))
  | "forward" => return result (outcome toString) («forward» (← i32) (← i32))
  | "div_or" => return result toString («div_or» (← i32) (← i32) (← i32))
  | "countdown" => return result toString («countdown» (← i32) (← i32))
  | "checked_sum" => return result (outcome toString) («checked_sum» (← array i64))
  | "total_or" => return result toString («total_or» (← array i64))
  | "count_pos" => return result (outcome toString) («count_pos» (← array i32))
  | "count_or" => return result toString («count_or» (← array i32))
  | "size_ops" => return toString («size_ops» (← usize) (← u64))
  | "use_helper" => return result toString («use_helper» (← i32))
  | "uneg" => return toString («uneg» (← u32))
  | "lmix" => return result toString («lmix» (← i64) (← u32))
  | "lits" => return bits «lits»
  | "compare" => return result toString («compare» (← i32) (← i32))
  | "negate" => return result toString («negate» (← i32) (← double))
  | "compound" => return result toString («compound» (← i32) (← i32))
  | "nested_ternary" => return result toString («nested_ternary» (← i32) (← i32))
  | "and_ternary" => return result toString («and_ternary» (← i32) (← i32))
  | "bool_literal" => return result toString «bool_literal»
  | "shadow" => return result toString («shadow» (← i32))
  | "lit_pick" => return bits («lit_pick» (← i32))
  | "color_code" => return toString («color_code» (← color))
  | "next_color" => return toString («next_color» (← color)).ctorIdx
  | "keep_color" => return toString («keep_color» (← color) (← flagArg)).ctorIdx
  | "shape_area" => return result toString («shape_area» (← shape))
  | "circle_radius" => return result toString («circle_radius» (← shape))
  | "shape_tag" => return toString («shape_tag» (← shape))
  | "bigger" => return result showShape («bigger» (← shape) (← shape))
  | "color_sum" => return result toString («color_sum» (← array color))
  | "area_sum" => return result toString («area_sum» (← array shape))
  | "area_tail" => return result toString («area_tail» (← array shape) (← u32))
  | "color_at" => return result (outcome (toString ·.ctorIdx)) («color_at» (← array color) (← i32))
  | "color_or" => return result (toString ·.ctorIdx) («color_or» (← array color) (← i32))
  | "largest" => return result (outcome showShape) («largest» (← array shape))
  | "largest_area" => return result toString («largest_area» (← array shape) (← shape))
  | "sign_end" => return result toString («sign_end» (← i32))
  | "enumerator" => return toString («enumerator» (← i32))
  | "plain_enum" => return toString («plain_enum» (← u32))
  | "plain_wide" => return toString («plain_wide» (← u32))
  | "unsigned_labels" => return toString («unsigned_labels» (← u64))
  | "signed_labels" => return toString («signed_labels» (← i64))
  | "narrow_labels" => return toString («narrow_labels» (← i8))
  | "decide" => return flag (LeanCModel.«fixture».«decide» (← flagArg))
  | "named" => return result toString («named» (← i32) (← i32) (← flagArg))
  | "named_out" => return result (outcome toString) («named_out» (← i32))
  | "named_out_or" => return result toString («named_out_or» (← i32))
  | "wide_length" => return result toString («wide_length» (← array i32))
  | "smaller" => return bits («smaller» (← double) (← double))
  | "double_bits" => return result toString («double_bits» (← double) (← double))
  | "d2small" => return result toString («d2small» (← double))
  | "d2u" => return result toString («d2u» (← double))
  | "round_trip" => return result toString («round_trip» (← i64))
  | "quotient" => return bits («quotient» (← double) (← double))
  | "mixed_update" => return result toString («mixed_update» (← u8) (← double))
  | "words" => return result toString («words» (← u16) (← u16))
  | "mixed_sign" => return flag («mixed_sign» (← i32) (← u32) (← i64))
  | "two_variables" => return result toString («two_variables» (← i32))
  | "parentheses" => return result toString («parentheses» (← i32))
  | "shift_mix" => return result toString («shift_mix» (← i32) (← i64))
  | "shift_bytes" => return result toString («shift_bytes» (← u8) (← u8))
  | "flag_signs" => return result toString («flag_signs» (← flagArg) (← flagArg))
  | "flag_updates" => return result flag («flag_updates» (← i32) (← flagArg))
  | "real_updates" => return bits («real_updates» (← double) (← i64))
  | "cast_chain" => return result toString («cast_chain» (← double))
  | "empty_switch" => return toString («empty_switch» (← i32))
  | "only_default" => return toString («only_default» (← i32))
  | "endless" => return result toString («endless» (← i32))
  | "nested_continue" => return result toString («nested_continue» (← i32))
  | "call_void" => return result toString («call_void» (← i32))
  | "narrow_choice" => return toString («narrow_choice» (← flagArg) (← u8) (← i8))
  | "same_type" => return toString («same_type» (← i32))
  | "flag_index" => return result toString («flag_index» (← array i32) (← flagArg))
  | _ => return s!"unknown function {name}"

partial def main : IO Unit := do
  let stdin ← IO.getStdin
  let stdout ← IO.getStdout
  repeat
    let line ← stdin.getLine
    if line.isEmpty then break
    let line := line.trimAsciiEnd.toString
    match line.splitOn " " with
    | name :: _ :: args =>
      let (value, _) := (evaluate name).run args
      stdout.putStrLn s!"{line} = {value}"
    | _ => pure ()
