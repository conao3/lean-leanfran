namespace Vectors

@[noinline] def selfCount (n acc : Nat) : Nat :=
  if n = 0 then acc else selfCount (n - 1) (acc + 1)

mutual
  @[noinline] partial def evenStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else oddStep (n - 1) (acc + 2)

  @[noinline] partial def oddStep (n acc : UInt64) : Nat :=
    if n = 0 then acc.toNat else evenStep (n - 1) (acc + 3)
end

mutual
  @[noinline] partial def chainStart (n acc : UInt64) : UInt64 :=
    if n = 0 then acc else chainMiddle (n - 1) (acc + 1)

  @[noinline] partial def chainMiddle (n acc : UInt64) : UInt64 :=
    chainEnd n (acc + 1)

  @[noinline] partial def chainEnd (n acc : UInt64) : UInt64 :=
    chainStart n (acc + 1)
end

@[noinline] def applyStep (f : UInt64 → UInt64 → Nat) (n acc : UInt64) : Nat :=
  if n = 0 then acc.toNat else f (n - 1) acc

@[noinline] partial def cpsStep (n acc : UInt64) : Nat :=
  applyStep (fun k value => cpsStep k (value + 1)) n acc

def self (n : Nat) : Nat := selfCount n 0
def mutualCount (n : Nat) : Nat := evenStep n.toUInt64 0
def cps (n : Nat) : Nat := cpsStep n.toUInt64 0
def chain (n : Nat) : Nat := (chainStart n.toUInt64 0).toNat

def trunc (x y : Int) := x.tdiv y
def rem (x y : Int) := x.tmod y
def euclid (x y : Int) := x / y
def modulus (x y : Int) := x % y
def signed (x : Int) := (x.toISize + 1).toInt
def triple (n : UInt32) := n * 3
def unsigned (x : Nat) := (x.toUSize + 1).toNat
def rounded (x y : Float32) := ((x + y) - x).toBits
def mix (x y : UInt64) := mixHash x y
def stringHash (s : String) : UInt64 := hash s
def literal := "\\(x) \x00\"\\日本🍎\n"
def base (x : Nat) : BaseIO Nat := pure (x + 1)
def effect (x : Nat) : EIO Nat Nat := if x == 0 then throw 42 else pure (x + 1)

def grow (n : Nat) (a : Array Nat) : Array Nat :=
  if n = 0 then a else grow (n - 1) (a.push n)

def repeatChar (n : Nat) (s : String) : String :=
  if n = 0 then s else repeatChar (n - 1) (s.push '雪')

def buildList (n : Nat) (xs : List Nat) : List Nat :=
  if n = 0 then xs else buildList (n - 1) (n :: xs)

def joined (n : Nat) : Nat :=
  let k := if n == 0 then 42 else n + 3
  (k * k + k) * (k + 1)

def reverse (xs acc : List Nat) : List Nat :=
  match xs with
  | [] => acc
  | x :: rest => reverse rest (x :: acc)

def growBytes (n : Nat) (b : ByteArray) : ByteArray :=
  if n = 0 then b else growBytes (n - 1) (b.push n.toUInt8)

def big (n : Nat) := (n * n + 18446744073709551617) / 13
def doubles (x y : Float) := ((x + y) - x).toBits
def atByte (s : String) (p : String.Pos.Raw) := (p.get s).toNat
end Vectors
