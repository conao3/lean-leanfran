import LeanVerilogTest.Oracle
import LeanVerilogTest.Vectors
import LeanVerilogTest.Dividers
import LeanVerilogTest.Machines

/-! `verilog-oracle <random inputs of each module>` prints the test vectors of the test definitions. -/

open Oracle Vectors Dividers Machines

instance : Inhabited Opcode := ⟨.add⟩
instance : Inhabited Light := ⟨.red⟩
instance : Inhabited Fault := ⟨.overflow⟩
instance : Wire Opcode := enumeration #[.add, .sub, .xor, .pass, .zero]
instance : Wire Light := enumeration #[.red, .green, .amber]
instance : Wire Fault := enumeration #[.overflow, .underflow]
instance : Wire Inner := via (fun x => (x.flag, x.tag)) fun (flag, tag) => {flag, tag}
instance : Wire Wrapped := via (fun x => x.value) fun value => {value}
instance : Wire Point :=
  via (fun p => (p.x, p.inner, p.y, p.far, p.only)) fun (x, inner, y, far, only) => {x, inner, y, far, only}
instance : Wire Sparse := via (fun x => x.value) fun value => ⟨(), value, 0, {}⟩

instance : Wire Packet := tagged (β := Unit ⊕ (UInt8 × Bool) ⊕ UInt16 ⊕ (Option (BitVec 3) × Opcode)) 7
  (fun
    | .idle => #[0, 0, 0, 0, 0, 0, 0]
    | .byte value last => #[1] ++ Wire.ports (value, last) ++ #[0, 0, 0, 0]
    | .word value => #[2, 0, 0] ++ Wire.ports value ++ #[0, 0, 0]
    | .nested x op => #[3, 0, 0, 0] ++ Wire.ports (x, op))
  (fun
    | .inl () => .idle
    | .inr (.inl (value, last)) => .byte value last
    | .inr (.inr (.inl value)) => .word value
    | .inr (.inr (.inr (x, op))) => .nested x op)

instance : Wire Command := tagged (β := BitVec 3 ⊕ UInt8 ⊕ Bool) 3
  (fun
    | .start length => #[0] ++ Wire.ports length ++ #[0]
    | .data byte => #[1, 0] ++ Wire.ports byte
    | .abort => #[2, 0, 0]
    | .acknowledge => #[3, 0, 0])
  (fun
    | .inl length => .start length
    | .inr (.inl byte) => .data byte
    | .inr (.inr stop) => if stop then .abort else .acknowledge)

instance [Wire α] : Result (Alu α) where
  ports x := #[x.sum, x.difference, x.product, x.conjunction, x.disjunction, x.parity,
    x.left, x.right, x.complement, x.negation, x.least].flatMap Wire.ports ++
    #[x.less, x.atMost, x.equal].flatMap Wire.ports
instance [Wire α] : Result (Division α) := ⟨fun x => Wire.ports (x.quotient, x.remainder)⟩
instance : Result (VectorDivisions n) := ⟨fun x => Wire.ports (x.udiv, x.umod, x.sdiv, x.srem, x.smod)⟩
instance : Result Casts where
  ports x := Wire.ports (x.u8, x.u16, x.u32, x.u64, x.i8, x.i16, x.i32, x.i64)
instance : Result (VectorOps n) where
  ports x := #[x.sum, x.difference, x.product, x.negation, x.complement, x.mixed, x.left, x.right, x.signedRight].flatMap Wire.ports ++
    #[x.below, x.atMost, x.signedBelow, x.signedAtMost].flatMap Wire.ports
instance : Result Slices where
  ports x := Wire.ports (x.joined, x.field, x.wide, x.narrow, x.signed, x.rotatedLeft, x.rotatedRight, x.reversed) ++
    Wire.ports (x.constantShift, x.third, x.top, x.repeated, x.counted)
instance : Result Report where
  ports x := Wire.ports (x.mean, x.total, x.count, x.peak)

instance : Result (Vector (BitVec 3) 3) where
  ports xs := xs.toArray.map BitVec.toNat

instance : Result (Fin 5) where
  ports x := #[x.val]

private def bankCycle (s : Vector (Fin 5) 3) (raw : BitVec 2 × BitVec 3) :=
  bank s (Fin.ofNat 3 raw.1.toNat, Fin.ofNat 5 raw.2.toNat)

def main (args : List String) : IO Unit := do
  let count := (args.head?.bind String.toNat?).getD 1000
  test (max 1000 count) "lanes" fun ((a, b, c, i, x) : BitVec 3 × BitVec 3 × BitVec 3 × BitVec 2 × BitVec 3) =>
    lanes #v[a, b, c] (Fin.ofNat 3 i.toNat) (Fin.ofNat 5 x.toNat)
  test count "finBounds" fun (x : BitVec 64) => (finBounds 0 x.toFin).val.toUInt64
  simulate count "bank" bankCycle bankInit
  test count "aluU8" (Function.uncurry aluU8)
  test count "aluI8" (Function.uncurry aluI8)
  test count "divideU8" (Function.uncurry divideU8)
  test count "divideI8" (Function.uncurry divideI8)
  test count "aluU16" (Function.uncurry aluU16)
  test count "aluU32" (Function.uncurry aluU32)
  test count "aluU64" (Function.uncurry aluU64)
  test count "aluI16" (Function.uncurry aluI16)
  test count "aluI32" (Function.uncurry aluI32)
  test count "aluI64" (Function.uncurry aluI64)
  test count "divideU16" (Function.uncurry divideU16)
  test count "divideU32" (Function.uncurry divideU32)
  test count "divideI16" (Function.uncurry divideI16)
  test count "divideI32" (Function.uncurry divideI32)
  test count "quotientU64" (Function.uncurry quotientU64)
  test count "remainderU64" (Function.uncurry remainderU64)
  test count "quotientI64" (Function.uncurry quotientI64)
  test count "remainderI64" (Function.uncurry remainderI64)
  test count "vectorDivide1" (Function.uncurry vectorDivide1)
  test count "vectorDivide5" (Function.uncurry vectorDivide5)
  test count "vectorDivide12" (Function.uncurry vectorDivide12)
  test count "scale" (Function.uncurry scale)
  test count "gray" gray
  test count "castU8" castU8
  test count "castU64" castU64
  test count "castI16" castI16
  test count "castI64" castI64
  test count "absolute" fun (a, b, c, d) => absolute a b c d
  test count "logarithms" fun (a, b, c, d) => logarithms a b c d
  test count "constants" (Function.uncurry constants)
  test count "booleans" fun (a, b, c) => booleans a b c
  test count "average" (Function.uncurry average)
  test count "saturating" (Function.uncurry saturating)
  test count "vector1" (Function.uncurry vector1)
  test count "vector5" (Function.uncurry vector5)
  test count "vector8" (Function.uncurry vector8)
  test count "vector12" (Function.uncurry vector12)
  test count "vector64" (Function.uncurry vector64)
  test count "slices" (Function.uncurry slices)
  test count "bitVecCasts" fun (a, b, c) => bitVecCasts a b c
  test count "move" (Function.uncurry move)
  test count "checkedDiv" (Function.uncurry checkedDiv)
  test count "nested" (Function.uncurry nested)
  test count "firstSome" (Function.uncurry firstSome)
  test count "chain" (Function.uncurry chain)
  test count "execute" fun (op, a, b) => execute op a b
  test count "decode" decode
  test count "crc8" (Function.uncurry crc8)
  test count "popCount" popCount
  test count "firstSet" firstSet
  test count "skipping" skipping
  test count "matrix" matrix
  test count "folded" folded
  test count "isqrt" isqrt
  test count "helpers" (Function.uncurry helpers)
  line "answer" #[] #[answer.toNat]
  test count "vector0" (Function.uncurry vector0)
  test count "vectorDivide8" (Function.uncurry vectorDivide8)
  test count "shiftKinds" (Function.uncurry shiftKinds)
  test count "signedParts" (Function.uncurry signedParts)
  test count "route" (Function.uncurry route)
  test count "either" either
  test count "finFold" finFold
  test count "widthKept" widthKept
  test count "specialized" specialized
  test count "payload" payload
  test count "recover" recover
  test count "recursions" recursions
  test count "twoVariables" (Function.uncurry twoVariables)
  test count "halving" (Function.uncurry halving)
  test count "variableIndex" (Function.uncurry variableIndex)
  test count "leadingZeros" leadingZeros
  test count "signedOverflow" (Function.uncurry signedOverflow)
  test count "highProduct" (Function.uncurry highProduct)
  test count "literals" (Function.uncurry literals)
  test count "nestedSums" nestedSums
  test count "crc32" (Function.uncurry crc32)
  test count "sharedRests" (Function.uncurry sharedRests)
  test count "monads" (Function.uncurry monads)
  test count "integers" (Function.uncurry integers)
  test count "mixedMatch" (Function.uncurry mixedMatch)
  test count "checked" fun (a, b, c) => checked a b c
  test count "functions" fun (x, y, c) => functions x y c
  test count "sparse" fun (a, b, c, d) => sparse a b c d
  simulate count "accumulate" accumulate accumulateInit
  simulate count "light" light lightInit
  simulate count "lfsr" lfsr lfsrInit
  simulate count "multiplyAdd" multiplyAdd multiplyAddInit
  simulate count "transfer" transfer transferInit
  simulate count "saturate" saturate saturateInit
  simulate count "ticks" ticks ticksInit
  simulate count "registered" registered registeredInit
  simulate count "silent" silent silentInit
