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
def unsigned (x : Nat) := (x.toUSize + 1).toNat
def rounded (x y : Float32) := ((x + y) - x).toBits
def hashText (s : String) := mixHash (hash s) 0xffffffffffffffff
def literal := "#{raise} #@foo #$x \x00\"\\日本🍎"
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

def fileRoundTrip (path text : String) : IO String := do
  IO.FS.writeFile path text
  IO.FS.readFile path

def refRoundTrip (n : Nat) : IO Nat := do
  let ref ← IO.mkRef n
  ref.modify (· + 1)
  ref.get

def hello (text : String) : IO Unit := IO.println text

private def optStr : Option String → String
  | some s => "some:" ++ s
  | none => "none"

private def bytesSummary (b : ByteArray) : String := Id.run do
  let mut parts : List String := []
  for i in List.range b.size do
    let u := i.toUSize
    if h : u.toNat < b.size then
      parts := parts ++ [toString (b.uget u h).toNat]
  return ",".intercalate parts

private def ioErrorSummary (e : IO.Error) : String :=
  match e with
  | .alreadyExists f c d => s!"alreadyExists:{optStr f}:{c}:{d}"
  | .otherError c d => s!"otherError:{c}:{d}"
  | .resourceBusy c d => s!"resourceBusy:{c}:{d}"
  | .resourceVanished c d => s!"resourceVanished:{c}:{d}"
  | .unsupportedOperation c d => s!"unsupportedOperation:{c}:{d}"
  | .hardwareFault c d => s!"hardwareFault:{c}:{d}"
  | .unsatisfiedConstraints c d => s!"unsatisfiedConstraints:{c}:{d}"
  | .illegalOperation c d => s!"illegalOperation:{c}:{d}"
  | .protocolError c d => s!"protocolError:{c}:{d}"
  | .timeExpired c d => s!"timeExpired:{c}:{d}"
  | .interrupted f c d => s!"interrupted:{f}:{c}:{d}"
  | .noFileOrDirectory f c d => s!"noFileOrDirectory:{f}:{c}:{d}"
  | .invalidArgument f c d => s!"invalidArgument:{optStr f}:{c}:{d}"
  | .permissionDenied f c d => s!"permissionDenied:{optStr f}:{c}:{d}"
  | .resourceExhausted f c d => s!"resourceExhausted:{optStr f}:{c}:{d}"
  | .inappropriateType f c d => s!"inappropriateType:{optStr f}:{c}:{d}"
  | .noSuchThing f c d => s!"noSuchThing:{optStr f}:{c}:{d}"
  | .unexpectedEof => "unexpectedEof"
  | .userError s => s!"userError:{s}"

def ioVectors (dir : String) (checkReadOnly : Bool) : BaseIO String := do
  let probe {α : Type} (act : IO α) : BaseIO String := do
    match ← act.toBaseIO with
    | .ok _ => pure "ok"
    | .error e => pure (ioErrorSummary e)
  let mut rows : List String := []
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/missing") .read)]
  rows := rows ++ [← probe ((System.FilePath.mk (dir ++ "/missing")).metadata)]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew
    let longLine := String.ofList (List.replicate 5000 'x')
    h.putStr s!"first,part\n{longLine}\nthird,end"
    h.flush).toBaseIO with
  | .ok () => rows := rows ++ ["wrote"]
  | .error e => rows := rows ++ [ioErrorSummary e]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/lines.txt") .writeNew)]
  rows := rows ++ [← probe (IO.FS.Handle.mk dir .write)]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/lines.txt/child") .read)]
  rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/bad\x00path") .read)]
  if checkReadOnly then
    rows := rows ++ [← probe (IO.FS.Handle.mk (dir ++ "/ro.txt") .write)]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/lines.txt") .read
    let a ← h.getLine
    let b ← h.getLine
    let chunk ← h.read 2
    let c ← h.getLine
    let eof ← h.getLine
    pure s!"{a.length}:{b.length}:{bytesSummary chunk}:{c}:{eof.length}").toBaseIO with
  | .ok summary => rows := rows ++ [summary]
  | .error e => rows := rows ++ [ioErrorSummary e]
  match ← (do
    let h ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .writeNew
    let raw := ([0x61, 0xff, 0x62, 0x0a, 0x63] : List UInt8).foldl ByteArray.push ByteArray.empty
    h.write raw
    let r ← IO.FS.Handle.mk (dir ++ "/badutf8.bin") .read
    let l1 ← r.getLine
    let l2 ← r.getLine
    pure s!"{bytesSummary l1.toUTF8}:{l2}").toBaseIO with
  | .ok summary => rows := rows ++ [summary]
  | .error e => rows := rows ++ [ioErrorSummary e]
  return "\n".intercalate rows

end Vectors
