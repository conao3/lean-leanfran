import LeanCppLib.Cpp

/-! Evaluates the operations of `LeanCppLib.Cpp` on the lines `<type> <operation> <a> <b>` of the standard input. -/

namespace LeanCppTest.Verify.Model

private def integer [Cpp.IntType α] [Add α] [Sub α] [Mul α] [Neg α] [Complement α] [AndOp α] [OrOp α] [XorOp α]
    [LT α] [LE α] [DecidableLT α] [DecidableLE α] [DecidableEq α] (op : String) (x y : Int) : Cpp.M Int := do
  let a : α := Cpp.IntType.ofInt x
  let b : α := Cpp.IntType.ofInt y
  let signed := Cpp.IntType.signed α
  let value (r : α) : Int := Cpp.IntType.toInt r
  let truth (r : Bool) : Int := if r then 1 else 0
  match op with
  | "unwrap" => return value (← Cpp.unwrap (if y == 0 then none else some a))
  | "add" => if signed then return value (← Cpp.addS a b) else return value (a + b)
  | "sub" => if signed then return value (← Cpp.subS a b) else return value (a - b)
  | "mul" => if signed then return value (← Cpp.mulS a b) else return value (a * b)
  | "neg" => if signed then return value (← Cpp.negS a) else return value (-a)
  | "div" => return value (← Cpp.div a b)
  | "mod" => return value (← Cpp.mod a b)
  | "shl" => return value (← Cpp.shl a y)
  | "shr" => return value (← Cpp.shr a y)
  | "and" => return value (a &&& b)
  | "or" => return value (a ||| b)
  | "xor" => return value (a ^^^ b)
  | "not" => return value (~~~a)
  | "eq" => return truth (a = b)
  | "ne" => return truth (a ≠ b)
  | "lt" => return truth (a < b)
  | "le" => return truth (a ≤ b)
  | "gt" => return truth (a > b)
  | "ge" => return truth (a ≥ b)
  | "i8" => return Cpp.IntType.toInt (Cpp.cast a : Int8)
  | "u8" => return Cpp.IntType.toInt (Cpp.cast a : UInt8)
  | "i16" => return Cpp.IntType.toInt (Cpp.cast a : Int16)
  | "u16" => return Cpp.IntType.toInt (Cpp.cast a : UInt16)
  | "i32" => return Cpp.IntType.toInt (Cpp.cast a : Int32)
  | "u32" => return Cpp.IntType.toInt (Cpp.cast a : UInt32)
  | "i64" => return Cpp.IntType.toInt (Cpp.cast a : Int64)
  | "u64" => return Cpp.IntType.toInt (Cpp.cast a : UInt64)
  | "size" => return Cpp.IntType.toInt (Cpp.cast a : USize)
  | "ptrdiff" => return Cpp.IntType.toInt (Cpp.cast a : ISize)
  | "bool" => return Cpp.IntType.toInt (Cpp.cast (Cpp.cast a : Bool) : α)
  | "land" => return truth (← Cpp.andThen (Cpp.cast a) fun () => return (← Cpp.div a b) ≠ b)
  | "lor" => return truth (← Cpp.orElse (Cpp.cast a) fun () => return (← Cpp.div b a) ≠ b)
  | "loop" => do
    let mut n := x
    for _ in Cpp.loop 100 do
      if n ≤ 0 then break
      n := n - y
    return n
  | _ => panic! s!"unknown operation {op}"

private def evaluate (kind : String) : String → Int → Int → Cpp.M Int :=
  match kind with
  | "i32" => integer (α := Int32)
  | "u32" => integer (α := UInt32)
  | "i64" => integer (α := Int64)
  | "u64" => integer (α := UInt64)
  | _ => panic! s!"unknown type {kind}"

private def exception (e : Cpp.Exc) : String :=
  match e with
  | .signedOverflow => "signedOverflow"
  | .divisionByZero => "divisionByZero"
  | .invalidShift => "invalidShift"
  | .missingReturn => "missingReturn"
  | .emptyOptional => "emptyOptional"
  | .fuelExhausted => "fuelExhausted"

def main : IO Unit := do
  let stdin ← IO.getStdin
  let stdout ← IO.getStdout
  repeat
    let line := (← stdin.getLine).trimAscii.toString
    if line.isEmpty then break
    let [kind, op, a, b] := line.splitOn " " | throw <| IO.userError s!"malformed input: {line}"
    let result := match evaluate kind op a.toInt! b.toInt! with
      | .ok value => toString value
      | .error e => s!"!{exception e}"
    stdout.putStrLn s!"{line} = {result}"

end LeanCppTest.Verify.Model

def main : IO Unit := LeanCppTest.Verify.Model.main
