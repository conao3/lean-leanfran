import LeanDynamo.Cli

/-! Checks of the operation table and of the parts that need no generated file. -/

open Lean LeanDynamo

namespace LeanDynamoTest

private def refused (attrs : Array String) : Bool := (checkAttributes attrs) matches .error _

private def ranges : List (String × Bool) :=
  let bytes := Range.ofWidth 8 false
  [("a byte is a natural number", bytes.within .natural),
   ("a natural number may not be a byte", !Range.natural.within bytes),
   ("the sum of a byte and a natural number has no upper bound", (bytes.add .natural) == .natural),
   ("a difference of natural numbers has no bound", (Range.natural.sub .natural) == .all),
   ("a product of natural numbers", (Range.natural.mul .natural) == .natural),
   ("a product of integers has no bound", (Range.all.mul .natural) == .all),
   ("a remainder is not above the dividend", (bytes.tmod .natural) == bytes),
   ("a minimum has the lower upper bound", (Range.natural.intMin bytes) == bytes),
   ("a maximum has the higher lower bound", (Range.all.intMax bytes) == .natural)]

private def names : List (String × Bool) :=
  [("a list of attributes", !refused #["a", "é"]), ("no attribute", refused #[]), ("an empty name", refused #["a", ""]),
   ("a duplicate", refused #["a", "b", "a"]), ("a NUL character", refused #["a\x00"]),
   ("255 bytes", !refused #["".pushn 'a' 255]), ("256 bytes", refused #["".pushn 'é' 128])]

private def long : String := "".pushn 'x' 100

private def documents : List (String × Bool) :=
  [("a short object", (Doc.obj #[("a", .obj #[("b", .num 1)])]).pretty == "{\"a\": {\"b\": 1}}"),
   ("a short array", (Doc.arr #[.null, .bool true]).pretty == "[null, true]"),
   ("a long array", (Doc.arr #[.str long, .arr #[]]).pretty == s!"[\n  \"{long}\",\n  []\n]"),
   ("an escape", (Doc.str "\"\n").pretty == "\"\\\"\\n\"")]

def failures : List String := (ranges ++ names ++ documents).filterMap fun (name, ok) => if ok then none else some name

end LeanDynamoTest
