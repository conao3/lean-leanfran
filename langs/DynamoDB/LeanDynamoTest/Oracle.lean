import Lean.Data.Json
import LeanDynamoTest.Operations

/-! The vectors of the definitions in `Operations.lean`, with the results that Lean's C backend computes. A value has the
form of an attribute value, and `null` stands for `none`. -/

open Lean

namespace LeanDynamoTest

/-- The parameters of `Operations.lean` that are attributes of the stored item. -/
def attributes : List String := ["a", "b", "n", "u8", "i16", "i32", "u64", "i64", "flag", "other", "data", "owner",
  "status", "level", "kind", "state", "count", "name", "enabled", "balance", "tiny", "key", "version", "row_id",
  "data-type", "naïve", "profile", "profile.limits.remaining"]

/-- The values of a type, with those at the edges of its range, and a few values whose combinations meet the edges of a
comparison. -/
class Sample (α : Type) where
  values : Array α
  json : α → Json
  small : Array α

private def number (n : Int) : Json := .mkObj [("N", toString n)]

private def edges (lo hi : Int) : Array Int :=
  #[lo, lo + 1, -5, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, hi - 1, hi].filter fun n => lo ≤ n && n ≤ hi

instance : Sample Nat :=
  ⟨#[0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 4, 5, 6, 7, 8, 10, 100, 2 ^ 64, 10 ^ 38 - 1, 10 ^ 38, 10 ^ 40], fun n => number n,
    #[0, 1, 2, 3]⟩
instance : Sample Operations.Limits :=
  let values : Array Operations.Limits := #[⟨none⟩, ⟨some 1⟩, ⟨some 2⟩]
  let fields (v : Operations.Limits) := v.remaining.toList.map fun n => ("remaining", number (Int.ofNat n))
  ⟨values, fun v => .mkObj [("M", .mkObj (fields v))], values⟩
instance : Sample Operations.Profile :=
  let values : Array Operations.Profile := #[⟨⟨none⟩, true⟩, ⟨⟨some 2⟩, true⟩, ⟨⟨some 1⟩, false⟩]
  let fields (v : Operations.Profile) :=
    [("limits", Sample.json v.limits), ("active", .mkObj [("BOOL", toJson v.active)])]
  ⟨values, fun v => .mkObj [("M", .mkObj (fields v))], values⟩
instance : Sample Int :=
  ⟨#[0, 0, 0, 1, 1, 1, 2, 2, 3, 4, 5, 7, -1, -1, -1, -2, -2, -3, -4, -5, -7, 2 ^ 64, -(2 ^ 64), 10 ^ 38 - 1, 1 - 10 ^ 38, 10 ^ 38,
    -(10 ^ 40)], number, #[0, 1, -1, 2]⟩
instance : Sample UInt8 := ⟨(edges 0 255).map UInt8.ofInt, fun n => number n.toNat, #[0, 1, 2, 3]⟩
instance : Sample UInt32 := ⟨(edges 0 (2 ^ 32 - 1)).map UInt32.ofInt, fun n => number n.toNat, #[0, 1, 2, 3]⟩
instance : Sample UInt64 := ⟨(edges 0 (2 ^ 64 - 1)).map UInt64.ofInt, fun n => number n.toNat, #[0, 1, 2, 3]⟩
instance : Sample Int16 := ⟨(edges (-(2 ^ 15)) (2 ^ 15 - 1)).map Int16.ofInt, fun n => number n.toInt, #[0, 1, 2, 3]⟩
instance : Sample Int32 := ⟨(edges (-(2 ^ 31)) (2 ^ 31 - 1)).map Int32.ofInt, fun n => number n.toInt, #[0, 1, 2, 3]⟩
instance : Sample Int64 := ⟨(edges (-(2 ^ 63)) (2 ^ 63 - 1)).map Int64.ofInt, fun n => number n.toInt, #[0, 1, 2, 3]⟩
instance : Sample Bool := ⟨#[false, true], fun b => .mkObj [("BOOL", b)], #[false, true]⟩
instance : Sample String :=
  ⟨#["", "a", "a", "ab", "ab", "abc", "b", "tenant#", "tenant#1", "tenant#a", "é", "éa", "日本", "日本語", "😀", "😀a", "\ufffd", "z", "\"\\\n"],
    fun s => .mkObj [("S", s)], #["a", "ab", "😀", ""]⟩
instance : Sample Operations.Status := ⟨#[.draft, .active, .closed], fun
  | .draft => .mkObj [("S", "draft")]
  | .active => .mkObj [("S", "active")]
  | .closed => .mkObj [("S", "closed")],
  #[.draft, .active, .closed]⟩
instance : Sample Operations.Only := ⟨#[.one], fun _ => .mkObj [("S", "one")], #[.one]⟩
instance [Sample α] : Sample (Option α) :=
  let some' := (Sample.values : Array α).map some
  ⟨#[none, none, none, none] ++ some', fun
    | none => .null
    | some a => Sample.json a,
    #[none] ++ (Sample.small : Array α).map some⟩

/-- The next state of a linear congruential generator. -/
def next (seed : UInt64) : UInt64 := seed * 6364136223846793005 + 1442695040888963407

/-- How a vector takes the values of its parameters. -/
inductive Choice where
  /-- The combination of the small values with a number. -/
  | combination (index : Nat)
  | random (seed : UInt64) (small : Bool)

/-- A definition that the generator of vectors can call. -/
class Callable (φ : Type) where
  call : φ → Choice → Array Json → Array Json × Bool

instance : Callable Bool := ⟨fun result _ args => (args, result)⟩
instance [Sample α] [Inhabited α] [Callable φ] : Callable (α → φ) := ⟨fun f choice args =>
  let (value, rest) : α × Choice := match choice with
    | .combination index =>
      let values : Array α := Sample.small
      (values[index % values.size]!, .combination (index / values.size))
    | .random seed small =>
      let values : Array α := if small then Sample.small else Sample.values
      let seed := next seed
      (values[((seed >>> 33) % values.size.toUInt64).toNat]!, .random seed small)
  Callable.call (f value) rest (args.push (Sample.json value))⟩

instance : Inhabited Operations.Status := ⟨.draft⟩
instance : Inhabited Operations.Only := ⟨.one⟩

structure Entry where
  name : String
  params : List String
  row : Choice → Array Json × Bool

def entry [Callable φ] (name : String) (f : φ) (params : List String) : Entry :=
  {name, params, row := fun choice => Callable.call f choice #[]}

/-- The vectors of a definition: combinations of small values, random small values, and random values of the type. -/
def Entry.json (e : Entry) (rows : Nat) : Json :=
  let seed (i : Nat) := next (hash e.name + i.toUInt64)
  let choices := (Array.range rows).map .combination ++
    (Array.range (2 * rows)).map (fun i => .random (seed i) true) ++
    (Array.range rows).map fun i => .random (seed (2 * rows + i)) false
  let vectors := choices.map fun choice =>
    let (args, expected) := e.row choice
    Json.mkObj [("args", .arr args), ("expected", expected)]
  .mkObj [("lean", s!"Operations.{e.name}"), ("params", toJson e.params), ("vectors", .arr vectors)]

/-- Every definition of `Operations.lean` whose result is a `Bool`. -/
def entries : List Entry := [
  entry "withinLimit" Operations.withinLimit ["profile", "profile.limits.remaining", "asked"],
  entry "natAddLe" Operations.natAddLe ["a", "r", "q"],
  entry "natAddLt" Operations.natAddLt ["a", "r", "q"],
  entry "natAddEq" Operations.natAddEq ["a", "r", "q"],
  entry "natAddNe" Operations.natAddNe ["a", "r", "q"],
  entry "natAddGe" Operations.natAddGe ["a", "r", "q"],
  entry "natAddGt" Operations.natAddGt ["a", "r", "q"],
  entry "natNotLe" Operations.natNotLe ["a", "r", "q"],
  entry "natFlip" Operations.natFlip ["a", "r", "q"],
  entry "natSubLe" Operations.natSubLe ["a", "r", "q"],
  entry "natSubGe" Operations.natSubGe ["a", "r", "q"],
  entry "natSubEq" Operations.natSubEq ["a", "r", "q"],
  entry "natSubNe" Operations.natSubNe ["a", "r", "q"],
  entry "natSubFrom" Operations.natSubFrom ["a", "r", "q"],
  entry "natSubFromEq" Operations.natSubFromEq ["a", "r", "q"],
  entry "natConstant" Operations.natConstant ["a"],
  entry "natZero" Operations.natZero ["a"],
  entry "natNe" Operations.natNe ["a", "r"],
  entry "natMax" Operations.natMax ["a", "r", "q"],
  entry "natMinGt" Operations.natMinGt ["a", "r", "q"],
  entry "natMinNe" Operations.natMinNe ["a", "r", "q"],
  entry "natRequestMath" Operations.natRequestMath ["a", "r", "q"],
  entry "natDivZero" Operations.natDivZero ["a", "r", "q"],
  entry "natMatch" Operations.natMatch ["a", "r"],
  entry "natTwo" Operations.natTwo ["a", "b", "r"],
  entry "natItems" Operations.natItems ["a", "b"],
  entry "natItemsNe" Operations.natItemsNe ["a", "b"],
  entry "natItemsOption" Operations.natItemsOption ["count", "a"],
  entry "natConditional" Operations.natConditional ["a", "r", "flag"],
  entry "natTimes" Operations.natTimes ["r", "flag", "q"],
  entry "intAddLe" Operations.intAddLe ["n", "x", "y"],
  entry "intAddEq" Operations.intAddEq ["n", "x", "y"],
  entry "intSubLt" Operations.intSubLt ["n", "x", "y"],
  entry "intSubFrom" Operations.intSubFrom ["n", "x", "y"],
  entry "intNeg" Operations.intNeg ["n", "x"],
  entry "intNe" Operations.intNe ["n", "x"],
  entry "intAbs" Operations.intAbs ["n", "x"],
  entry "intToNat" Operations.intToNat ["n", "r"],
  entry "intRequestMath" Operations.intRequestMath ["n", "x", "y"],
  entry "intNot" Operations.intNot ["n", "x"],
  entry "byteLe" Operations.byteLe ["u8", "v8"],
  entry "byteNe" Operations.byteNe ["u8", "v8"],
  entry "byteWide" Operations.byteWide ["u8", "v8", "r"],
  entry "byteRequestWrap" Operations.byteRequestWrap ["u8", "v8", "w8"],
  entry "byteCast" Operations.byteCast ["u8", "v32"],
  entry "smallSigned" Operations.smallSigned ["i16", "j16"],
  entry "signedMatch" Operations.signedMatch ["i16", "j16"],
  entry "signedWide" Operations.signedWide ["i32", "j32", "y"],
  entry "signedDiv" Operations.signedDiv ["i32", "j32", "k32"],
  entry "wordEq" Operations.wordEq ["u64", "v64"],
  entry "wordMax" Operations.wordMax ["u64", "v64"],
  entry "longLt" Operations.longLt ["i64", "j64"],
  entry "boolItself" Operations.boolItself ["flag"],
  entry "boolNot" Operations.boolNot ["flag"],
  entry "boolEq" Operations.boolEq ["flag", "on"],
  entry "boolXor" Operations.boolXor ["flag", "on"],
  entry "boolItems" Operations.boolItems ["flag", "other"],
  entry "boolItemsNe" Operations.boolItemsNe ["flag", "other"],
  entry "boolMixed" Operations.boolMixed ["flag", "a", "r"],
  entry "boolMixedNe" Operations.boolMixedNe ["flag", "on", "a", "r"],
  entry "boolRequest" Operations.boolRequest ["flag", "on", "r", "q"],
  entry "constantTrue" Operations.constantTrue ["a"],
  entry "constantFalse" Operations.constantFalse ["a"],
  entry "textEq" Operations.textEq ["data", "want"],
  entry "textNe" Operations.textNe ["data", "want"],
  entry "textLt" Operations.textLt ["data", "want"],
  entry "textLe" Operations.textLe ["data", "want"],
  entry "textGt" Operations.textGt ["data", "want"],
  entry "textItems" Operations.textItems ["data", "owner"],
  entry "textItemsLt" Operations.textItemsLt ["data", "owner"],
  entry "textPrefix" Operations.textPrefix ["data", "want"],
  entry "textPrefixConstant" Operations.textPrefixConstant ["data"],
  entry "textNoPrefix" Operations.textNoPrefix ["data", "want"],
  entry "textIsPrefix" Operations.textIsPrefix ["data", "want"],
  entry "textConcat" Operations.textConcat ["data", "want", "r"],
  entry "textRequestSizes" Operations.textRequestSizes ["data", "want", "r"],
  entry "textEmpty" Operations.textEmpty ["data"],
  entry "textMatch" Operations.textMatch ["data", "r"],
  entry "textCompare" Operations.textCompare ["data", "want"],
  entry "textRequest" Operations.textRequest ["data", "want", "r"],
  entry "enumEq" Operations.enumEq ["status"],
  entry "enumNe" Operations.enumNe ["status"],
  entry "enumRequest" Operations.enumRequest ["status", "wanted"],
  entry "enumRequestNe" Operations.enumRequestNe ["status", "wanted"],
  entry "enumDecide" Operations.enumDecide ["status", "wanted"],
  entry "enumMatch" Operations.enumMatch ["status", "wanted", "r"],
  entry "enumList" Operations.enumList ["status"],
  entry "enumItems" Operations.enumItems ["status", "level"],
  entry "enumOnly" Operations.enumOnly ["kind", "wantedKind"],
  entry "enumOption" Operations.enumOption ["state", "wanted"],
  entry "optionNone" Operations.optionNone ["count"],
  entry "optionSome" Operations.optionSome ["count"],
  entry "optionGetD" Operations.optionGetD ["count", "delta", "maximum"],
  entry "optionGetDText" Operations.optionGetDText ["name", "want"],
  entry "optionAll" Operations.optionAll ["count", "r"],
  entry "optionAny" Operations.optionAny ["count", "r"],
  entry "optionNotEq" Operations.optionNotEq ["count", "r"],
  entry "optionNe" Operations.optionNe ["count", "expected"],
  entry "optionEq" Operations.optionEq ["count", "expected"],
  entry "optionBool" Operations.optionBool ["enabled"],
  entry "optionBoolRequest" Operations.optionBoolRequest ["enabled", "asked"],
  entry "optionInt" Operations.optionInt ["balance", "x"],
  entry "optionByte" Operations.optionByte ["tiny", "v8"],
  entry "optionPrefix" Operations.optionPrefix ["name", "want"],
  entry "optionPrefixDefault" Operations.optionPrefixDefault ["name", "want"],
  entry "optionTwo" Operations.optionTwo ["count", "name", "r", "want"],
  entry "optionItems" Operations.optionItems ["count", "balance"],
  entry "optionRequestOnly" Operations.optionRequestOnly ["a", "limit"],
  entry "optionUnused" Operations.optionUnused ["count", "on", "a"],
  entry "writeCondition" Operations.writeCondition ["key", "version", "expected"],
  entry "reserved" Operations.reserved ["version", "data", "status", "count", "owner", "r", "want"],
  entry "quoted" Operations.quoted ["row_id", "data-type", "naïve", "r", "want"],
  entry "helper" Operations.helper ["count", "premium", "r", "delta"],
  entry "recursive" Operations.recursive ["a", "r"],
  entry "nested" Operations.nested ["count", "expected", "status", "wanted", "flag", "on", "r"]]

end LeanDynamoTest
