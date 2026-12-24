-- The operations of maint/test-numeric.sh. Each `pairs` definition is one group. A group runs in every language, or
-- in those that the last `languages:` comment before it lists, whose runtimes have the externs.
def mix (h x : UInt64) : UInt64 := (h ^^^ x) * 1099511628211
def flag (b : Bool) : UInt64 := if b then 1 else 0
def ofNat (n : Nat) : UInt64 := mix (UInt64.ofNat n) (UInt64.ofNat (n / 18446744073709551616))
def ofInt (n : Int) : UInt64 := mix (flag (decide (n < 0))) (ofNat n.natAbs)
def row (h : UInt64) (xs : List UInt64) : UInt64 := xs.foldl mix h
def pairs (xs : List α) (f : α → α → List UInt64) : UInt64 :=
  xs.foldl (fun h a => xs.foldl (fun h b => row h (f a b)) h) 14695981039346656037
def naturals (s : Nat) : List Nat :=
  [0, 1, 2, s, 7, 255, 256, 65535, 4294967295, 4294967296, 9007199254740993, 9223372036854775807,
    9223372036854775808, 18446744073709551615, 18446744073709551616, 340282366920938463463374607431768211457]
def integers (s : Nat) : List Int := (naturals s).map Int.ofNat ++ (naturals s).map (fun n => - Int.ofNat n)
def nats (s : Nat) : UInt64 := pairs (naturals s) fun a b =>
  [ofNat (a + b), ofNat (a - b), ofNat (a * b), ofNat (a / b), ofNat (a % b), ofNat (Nat.gcd a b),
    ofNat (a &&& b), ofNat (a ||| b), ofNat (a ^^^ b), ofNat (a <<< (b % 130)), ofNat (a >>> (b % 130)),
    ofNat (Nat.log2 a), ofNat (a ^ (b % 5)), flag (a == b), flag (decide (a < b)), flag (decide (a ≤ b))]
def ints (s : Nat) : UInt64 := pairs (integers s) fun a b =>
  [ofInt (a + b), ofInt (a - b), ofInt (a * b), ofInt (a / b), ofInt (a % b), ofInt (Int.tdiv a b),
    ofInt (Int.tmod a b), ofInt (Int.fdiv a b), ofInt (Int.fmod a b), ofInt (- a), ofNat a.toNat,
    ofInt (a >>> (b.natAbs % 130)), flag (a == b), flag (decide (a < b)), flag (decide (a ≤ b))]
def uint8 (s : Nat) : UInt64 := pairs ((naturals s).map UInt8.ofNat) fun a b =>
  [ofNat (a + b).toNat, ofNat (a - b).toNat, ofNat (a * b).toNat, ofNat (a / b).toNat, ofNat (a % b).toNat,
    ofNat (a &&& b).toNat, ofNat (a ||| b).toNat, ofNat (a ^^^ b).toNat, ofNat (a <<< b).toNat,
    ofNat (a >>> b).toNat, ofNat (~~~a).toNat, ofNat (-a).toNat, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def uint16 (s : Nat) : UInt64 := pairs ((naturals s).map UInt16.ofNat) fun a b =>
  [ofNat (a + b).toNat, ofNat (a - b).toNat, ofNat (a * b).toNat, ofNat (a / b).toNat, ofNat (a % b).toNat,
    ofNat (a &&& b).toNat, ofNat (a ||| b).toNat, ofNat (a ^^^ b).toNat, ofNat (a <<< b).toNat,
    ofNat (a >>> b).toNat, ofNat (~~~a).toNat, ofNat (-a).toNat, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def uint32 (s : Nat) : UInt64 := pairs ((naturals s).map UInt32.ofNat) fun a b =>
  [ofNat (a + b).toNat, ofNat (a - b).toNat, ofNat (a * b).toNat, ofNat (a / b).toNat, ofNat (a % b).toNat,
    ofNat (a &&& b).toNat, ofNat (a ||| b).toNat, ofNat (a ^^^ b).toNat, ofNat (a <<< b).toNat,
    ofNat (a >>> b).toNat, ofNat (~~~a).toNat, ofNat (-a).toNat, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def uint64 (s : Nat) : UInt64 := pairs ((naturals s).map UInt64.ofNat) fun a b =>
  [ofNat (a + b).toNat, ofNat (a - b).toNat, ofNat (a * b).toNat, ofNat (a / b).toNat, ofNat (a % b).toNat,
    ofNat (a &&& b).toNat, ofNat (a ||| b).toNat, ofNat (a ^^^ b).toNat, ofNat (a <<< b).toNat,
    ofNat (a >>> b).toNat, ofNat (~~~a).toNat, ofNat (-a).toNat, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def int8 (s : Nat) : UInt64 := pairs ((integers s).map Int8.ofInt) fun a b =>
  [ofInt (a + b).toInt, ofInt (a - b).toInt, ofInt (a * b).toInt, ofInt (a / b).toInt, ofInt (a % b).toInt,
    ofInt (a &&& b).toInt, ofInt (a ||| b).toInt, ofInt (a ^^^ b).toInt, ofInt (a <<< b).toInt,
    ofInt (a >>> b).toInt, ofInt (~~~a).toInt, ofInt (-a).toInt, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def int16 (s : Nat) : UInt64 := pairs ((integers s).map Int16.ofInt) fun a b =>
  [ofInt (a + b).toInt, ofInt (a - b).toInt, ofInt (a * b).toInt, ofInt (a / b).toInt, ofInt (a % b).toInt,
    ofInt (a &&& b).toInt, ofInt (a ||| b).toInt, ofInt (a ^^^ b).toInt, ofInt (a <<< b).toInt,
    ofInt (a >>> b).toInt, ofInt (~~~a).toInt, ofInt (-a).toInt, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def int32 (s : Nat) : UInt64 := pairs ((integers s).map Int32.ofInt) fun a b =>
  [ofInt (a + b).toInt, ofInt (a - b).toInt, ofInt (a * b).toInt, ofInt (a / b).toInt, ofInt (a % b).toInt,
    ofInt (a &&& b).toInt, ofInt (a ||| b).toInt, ofInt (a ^^^ b).toInt, ofInt (a <<< b).toInt,
    ofInt (a >>> b).toInt, ofInt (~~~a).toInt, ofInt (-a).toInt, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
-- languages: rust php go c java csharp elixir kotlin dart zig cpp typescript swift clojure
def int64 (s : Nat) : UInt64 := pairs ((integers s).map Int64.ofInt) fun a b =>
  [ofInt (a + b).toInt, ofInt (a - b).toInt, ofInt (a * b).toInt, ofInt (a / b).toInt, ofInt (a % b).toInt,
    ofInt (a &&& b).toInt, ofInt (a ||| b).toInt, ofInt (a ^^^ b).toInt, ofInt (a <<< b).toInt,
    ofInt (a >>> b).toInt, ofInt (~~~a).toInt, ofInt (-a).toInt, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
-- languages: rust python php go c java csharp elixir kotlin dart zig cpp typescript swift clojure
def ofFloat (x : Float) : UInt64 := if x == x then x.toBits else 1
def bits64 (s : Nat) : List UInt64 :=
  [0, 9223372036854775808, 4607182418800017408, 13830554455654793216, 1, 4503599627370495, 4503599627370496,
    9218868437227405311, 9218868437227405312, 18442240474082181120, 9221120237041090560, 4602678819172646912,
    4612811918334230528, 4890909195324358656, 4895412794951729152, 4751297606875873280, 13974669643730649088,
    4602678819172646911, 13826050856027422719, 4841369599423283201, 13826050856027422720, UInt64.ofNat s]
def float (s : Nat) : UInt64 := pairs ((bits64 s).map Float.ofBits) fun a b =>
  [ofFloat (a + b), ofFloat (a - b), ofFloat (a * b), ofFloat (a / b), ofFloat (-a), flag (a == b),
    flag (decide (a < b)), flag (decide (a ≤ b))]
-- languages: rust python php go c java csharp elixir kotlin dart zig cpp typescript
def ofFloat32 (x : Float32) : UInt64 := if x == x then UInt64.ofNat x.toBits.toNat else 1
def bits32 (s : Nat) : List UInt32 :=
  [0, 2147483648, 1065353216, 3212836864, 1, 8388607, 8388608, 2139095039, 2139095040, 4286578688, 2143289344,
    1056964608, 1075838976, 1333788672, 1602224128, 3481272320, UInt32.ofNat s]
def float32 (s : Nat) : UInt64 := pairs ((bits32 s).map Float32.ofBits) fun a b =>
  [ofFloat32 (a + b), ofFloat32 (a - b), ofFloat32 (a * b), ofFloat32 (a / b), ofFloat32 (-a),
    ofFloat a.toFloat, ofFloat32 a.sqrt, ofFloat32 a.floor, ofFloat32 a.ceil, ofFloat32 a.round,
    ofFloat32 a.abs, flag a.isInf, flag a.isNaN, ofNat a.toUInt8.toNat, ofNat a.toUInt16.toNat,
    ofNat a.toUInt32.toNat, ofNat a.toUInt64.toNat, flag (a == b), flag (decide (a < b)),
    flag (decide (a ≤ b))]
def float64 (s : Nat) : UInt64 := pairs ((bits64 s).map Float.ofBits) fun a _ =>
  [ofFloat a.sqrt, ofFloat a.floor, ofFloat a.ceil, ofFloat a.round, ofFloat a.abs, ofFloat32 a.toFloat32,
    flag a.isInf, flag a.isNaN, ofNat a.toUInt8.toNat, ofNat a.toUInt16.toNat, ofNat a.toUInt32.toNat,
    ofNat a.toUInt64.toNat]
-- languages: rust php go c java csharp elixir kotlin dart zig cpp
def signed (s : Nat) : UInt64 := pairs ((bits64 s).map Float.ofBits) fun a b =>
  [ofInt a.toInt8.toInt, ofInt a.toInt16.toInt, ofInt a.toInt32.toInt, ofInt a.toInt64.toInt,
    ofInt a.toFloat32.toInt8.toInt, ofInt a.toFloat32.toInt16.toInt, ofInt a.toFloat32.toInt32.toInt,
    ofInt a.toFloat32.toInt64.toInt, ofFloat a.toInt8.toFloat, ofFloat a.toInt16.toFloat,
    ofFloat a.toInt32.toFloat, ofFloat a.toInt64.toFloat, ofInt b.toInt8.abs.toInt,
    ofInt b.toInt16.abs.toInt, ofInt b.toInt32.abs.toInt, ofInt b.toInt64.abs.toInt,
    ofFloat a.toUInt8.toFloat, ofFloat a.toUInt16.toFloat, ofFloat a.toUInt32.toFloat,
    ofFloat a.toUInt64.toFloat]
