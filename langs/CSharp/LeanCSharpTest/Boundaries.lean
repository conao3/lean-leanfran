namespace LeanCSharpTest.Boundaries
structure Mixed where
  obj : Nat
  size : USize
  idx : ISize
  f : Float
  f32 : Float32
  flag : Bool
  cp : Char
  signed : Int16
def echo (x : Mixed) := x
def project (x : Mixed) := (x.size, x.idx, x.cp, x.flag)
def errors (x : Except Nat UInt64) := x
abbrev Small := { x : Nat // x < 3 }
def alias (x : Small) : Small := x
def fitLong (x : Fin 9223372036854775808) := x
def huge (x : Fin 9223372036854775809) := x
def zeroBound (x : Fin 0) := x

structure Reserved where
  hash : Nat
  «class» : Nat
  to_h : Nat
  deconstruct_keys : Nat

structure Cased where
  hashCode : Nat
structure CASED where
  toString : Nat
def cased1 (x : Cased) := x
def cased2 (x : CASED) := x
def unsupportedIO (x : Nat) : EIO String Nat := pure x
def effect (x : Nat) : IO Nat := pure x
def base (x : Nat) : BaseIO Nat := pure x
def failWith (s : String) : IO Unit := throw (IO.userError s)
def writeBytes (path : String) (data : ByteArray) := IO.FS.writeBinFile path data
def readBytes (path : String) := IO.FS.readBinFile path
def readText (path : String) := IO.FS.readFile path
def writeText (path content : String) := IO.FS.writeFile path content
def env (key : String) := IO.getEnv key
def clock : BaseIO Nat := IO.monoMsNow
def say (s : String) := IO.println s
def bump (n : Nat) : IO Nat := do
  let ref ← IO.mkRef n
  ref.modify (· + 1)
  ref.get
def bytes (x : ByteArray) : ByteArray := x

inductive Single where
  | wrap (value : Nat)
def unwrap (x : Single) : Nat := match x with
  | .wrap n => n

inductive Color where
  | red | green

inductive Tree where
  | leaf (data : ByteArray)
  | branch (children : List Tree)

structure Packet where
  data : ByteArray
  tree : Tree
  color : Color
  nested : Array (Option (Option ByteArray))
  unit : Option Unit
  pair : ByteArray × Except ByteArray ByteArray
  small : Small
  short : data.size ≤ 256

structure Widths where
  u8 : UInt8
  u16 : UInt16
  u32 : UInt32
  u64 : UInt64
  i8 : Int8
  i16 : Int16
  i32 : Int32
  i64 : Int64
  signed : Int
  bound : Fin 5

def packet (p : Packet) : IO (List Packet) := pure [p]
def refined (x : { b : ByteArray // b.size ≤ 1 }) : IO ByteArray := pure x.val
def infallible (x : Nat) : EIO Empty Nat := pure x
def append (b : ByteArray) := b.push 255

structure Limits where
  jsonSchema : UInt8
  lower : 2 < jsonSchema.toNat
  upper : jsonSchema.toNat ≤ 300
  toJson : String
  nonempty : 0 < toJson.length
  short : toJson.length < 4
  fromJson : Array Nat
  few : fromJson.size ≤ 2
  xs : List Bool
  someItems : 1 ≤ xs.length
  big : Fin 18446744073709551617
  inlineValue : Option { n : Nat // n < 4 }

mutual
  inductive Forest where
    | empty
    | more (jsonSchema : Grove)
  inductive Grove where
    | toJson (fromJson : Forest)
end

inductive Names where
  | jsonSchema | toJson | fromJson

def child : IO UInt32 := do
  let proc ← IO.Process.spawn { cmd := "/bin/sh", args := #["-c","exit 7"] }
  proc.wait
def pipe (input : String) : IO String := IO.Process.run {cmd := "cat"} (some input)

def output (cmd : String) (args : Array String) (cwd : Option String) : IO (UInt32 × String × String) := do
  let out ← IO.Process.output {cmd, args, cwd := cwd.map (⟨·⟩), env := #[("ADDED", some "yes"), ("LEANFRAN_CSHARP_TEST", none)]}
  return (out.exitCode, out.stdout, out.stderr)
def killed (force : Bool) : IO UInt32 := do
  let proc ← IO.Process.spawn {cmd := "sleep", args := #["60"], stdout := .null, stdin := .null}
  proc.kill force
  let code ← proc.wait
  proc.kill
  return if (← proc.wait) == code && (← proc.tryWait) == some code then code else 0

/-- The handle is still open when the panic ends the call. -/
def panicWithFile (path : String) : IO Nat := do
  let handle ← IO.FS.Handle.mk path .read
  let line ← handle.getLine
  let size := if line.length > 1000000 then 0 else panic! "with an open file"
  handle.flush
  return size
def createNew (path : String) : IO Bool := do
  try
    discard <| IO.FS.Handle.mk path .writeNew
    return true
  catch
    | .alreadyExists .. => return false
    | e => throw e
def appendLines (path : String) (lines : List String) : IO String := do
  let handle ← IO.FS.Handle.mk path .append
  for line in lines do handle.putStrLn line
  IO.FS.readFile path

def count (ref : IO.Ref Nat) : Nat → BaseIO Unit
  | 0 => pure ()
  | n + 1 => do ref.modify (· + 1); count ref n
def race (tasks steps : Nat) : IO Nat := do
  let ref ← IO.mkRef 0
  let running ← (List.range tasks).mapM fun _ => IO.asTask (count ref steps).toIO
  for task in running do IO.ofExcept task.get
  ref.get

def trees (xs : List Tree) (f1 : Nat) : List Tree := if f1 = 0 then xs else xs.reverse
def unused (_x : { n : Nat // n < 4 }) (y : Nat) : Nat := y
def text (s : String) : Nat × Nat := (s.length, s.utf8ByteSize)
def negate (x : Float) (y : Float32) : Float × Float32 := (-x, -y)
def tree (t : Tree) : Tree := t

/-- Names that C# uses for records, for types and as keywords. -/
inductive Collision where
  | collision (toString : Nat) (equals : Nat) (collision : Nat)
  | toJson
  | «class» (base : Nat) (Base : Nat)
def collision (x : Collision) : Collision := x
def codec (namespace' : Nat) : Nat := namespace'

end LeanCSharpTest.Boundaries
