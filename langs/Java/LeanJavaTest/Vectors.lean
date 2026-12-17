namespace LeanJavaTest.Vectors

@[noinline] def natLine (limit divisor : Nat) : String :=
  s!"nat {limit - 1}/{limit}/{limit + 1} sat={0 - limit} div={limit / divisor} mod={limit % divisor}"

@[noinline] def intLine (x y zero : Int) : String :=
  s!"int {x}/{x + y}/{x * y} div={x / y} mod={x % y} zero={x / zero}/{x % zero}"

@[noinline] def wordLine (u : UInt64) (u32 : UInt32) (i : Int64) : String :=
  s!"words {u.toNat}/{(u + 1).toNat}/{(u / 3).toNat} {u32.toNat}/{(u32 + 1).toNat} {i.toInt}/{(i - 1).toInt}"

@[noinline] def floatLine (x y : Float) (z : Float32) : String :=
  s!"float {x * y + x}/{x / y}/{y.log2}/{x.sin}/{z.sin}/{z + 0.25}"

@[noinline] def arrayLine (a : Array Nat) (n : Nat) : String :=
  let pushed := a.push n
  let updated := a.set! 0 (n + 1)
  s!"array {a[0]!}/{a.size} {pushed[0]!}/{pushed[1]!}/{pushed.size} {updated[0]!}/{updated.size}"

@[noinline] def strLine (s t : String) : String :=
  let appended := s ++ t
  let start : String.Pos.Raw := ⟨2⟩
  let next := start.next appended
  let inside : String.Pos.Raw := ⟨3⟩
  s!"str {s} {s.push '!'} {appended} {appended.length}/{appended.utf8ByteSize} {start.get appended}/{next.byteIdx}/{(next.prev appended).byteIdx}/{repr (inside.get? appended)}"

@[noinline] def formatLine (name : String) (n : Nat) : String :=
  let doc := Std.Format.group
    (.text "name=" ++ .text name ++ Std.Format.line ++ .text s!"id={n}")
  String.intercalate "\n" [
    doc.pretty 80,
    doc.pretty 8,
    (repr (some [name, "a\"b", "\\u0041"])).pretty,
    toString (("é🌱||猫|" ++ name).splitOn "|")]

def probe (seed : Nat) : String :=
  String.intercalate "\n" [
    natLine 9223372036854775807 seed,
    natLine 9223372036854775808 seed,
    natLine 18446744073709551616 3,
    intLine (-7) 3 (Int.ofNat seed),
    intLine (-7) (-3) (Int.ofNat seed),
    intLine (-4611686018427387904) (-1) (Int.ofNat seed),
    intLine (-9223372036854775808) (-1) (Int.ofNat seed),
    intLine 9223372036854775808 17 (Int.ofNat seed),
    wordLine 0xffffffffffffffff 0xffffffff (-9223372036854775808),
    floatLine 0.0 8.0 0.0,
    floatLine 1.5 2.0 0.25,
    arrayLine #[3] (seed + 9),
    strLine "é" "🌱猫",
    formatLine "é🌱" (seed + 101)]

@[noinline] def shared : Array String := #["先", "猫"]

@[noinline] def appendName (label name : String) : String := label ++ name

@[noinline] def capture (label : String) : String → String := appendName label

@[noinline] def formatter : String → String := capture (shared[0]!.push ':')

@[noinline] def applyName (f : String → String) (name : String) : String := f name

def render (name : String) : String :=
  let withName := shared.push name
  let changed := shared.set! 0 name
  applyName formatter (withName[1]! ++ withName[2]! ++ "|" ++ changed[0]! ++ "|" ++ shared[0]!)

def byteProbe (b : ByteArray) : IO Unit := do
  let a := b.push 42
  IO.println s!"{b.size}/{a.size}/{a[0]!}/{a[255]!}/{a[256]!}"

end LeanJavaTest.Vectors
