namespace LeanZigTest.Files

def attempt (label : String) (action : IO String) : IO Unit := do
  try IO.println s!"{label}: {← action}"
  catch e => IO.println s!"{label}: error {e}"

/-- Fails while the handle is open. The handle closes when its last reference goes. -/
def interrupted (path : System.FilePath) (n : Nat) : IO Nat := do
  let handle ← IO.FS.Handle.mk path .write
  handle.putStr s!"attempt {n}"
  if n % 2 == 0 then throw (IO.userError s!"interrupted {n}")
  handle.putStrLn " done"
  return n

def readLines (path : System.FilePath) : IO (Array String) := do
  let handle ← IO.FS.Handle.mk path .read
  let mut lines := #[]
  repeat
    let line ← handle.getLine
    if line.isEmpty then break
    lines := lines.push line
  return lines

def counter (n : Nat) : ST σ (Nat × Nat) := do
  let r : ST.Ref σ Nat ← ST.mkRef 1
  for i in [0:n] do r.modify (· * 3 + i)
  let old ← r.swap 5
  return (old, ← r.get)

def references : IO Unit := do
  let words ← IO.mkRef #["a"]
  for i in [0:5] do words.modify (·.push (toString i))
  let taken ← words.modifyGet fun ws => (ws.size, ws.pop)
  let alias := words
  alias.modify (·.push "alias")
  IO.println s!"refs {← words.get} {taken} {← words.ptrEq alias} {runST fun _ => counter 40}"
  let nested ← IO.mkRef words
  (← nested.get).set #[]
  IO.println s!"nested {(← words.get).size}"

def caught (x : Nat) : EIO Nat Nat := do
  try if x < 3 then throw x else return x * 10
  catch e => if e == 0 then throw 100 else return e
  finally pure ()

def run (dir : System.FilePath) : IO Unit := do
  let file := dir / "text.txt"
  IO.FS.writeFile file "first\nsecond 猫\n\nlast"
  IO.println s!"{repr (← IO.FS.readFile file)} {← readLines file}"
  IO.FS.writeBinFile (dir / "bytes") ⟨#[0, 255, 10, 13, 128]⟩
  IO.println s!"{← IO.FS.readBinFile (dir / "bytes")}"
  let handle ← IO.FS.Handle.mk file .append
  handle.putStrLn " line"
  handle.write "raw".toUTF8
  handle.flush
  IO.println (repr (← IO.FS.readFile file))
  let handle ← IO.FS.Handle.mk file .readWrite
  IO.println s!"{← handle.read 3} {repr (← handle.getLine)}"
  handle.rewind
  IO.println s!"{repr (← handle.getLine)} {← handle.isTty}"
  attempt "invalid text" (IO.FS.readFile (dir / "bytes"))
  attempt "missing" (IO.FS.readFile "/leanfran-missing/file")
  attempt "directory" (do IO.FS.writeFile "/" "x"; return "written")
  attempt "exists" (do IO.FS.createDir "/"; return "created")
  attempt "remove" (do IO.FS.removeFile "/leanfran-missing"; return "removed")
  attempt "metadata" (return s!"{(← file.metadata).byteSize} {← file.pathExists} {← dir.isDir} {← (dir / "no").pathExists}")
  IO.FS.createDir (dir / "sub")
  IO.println s!"{← (dir / "sub").isDir}"
  IO.FS.removeFile (dir / "bytes")
  for n in [0:3] do
    attempt "interrupted" (return toString (← interrupted (dir / "partial") n))
    IO.println (repr (← IO.FS.readFile (dir / "partial")))
  references
  for x in [0, 1, 3] do
    match ← (caught x).toBaseIO with
    | .ok v => IO.println s!"ok {v}"
    | .error e => IO.println s!"error {e}"
  let start ← IO.monoMsNow
  let nanos ← IO.monoNanosNow
  IO.println s!"clock {decide (start ≤ (← IO.monoMsNow))} {decide (nanos ≤ (← IO.monoNanosNow))}"
  IO.println s!"random {(← IO.getRandomBytes 16).size}"
  let out ← IO.getStdout
  out.putStr "stdout"
  out.write "\n".toUTF8
  out.flush
  IO.eprintln "stderr 猫"
  let err ← IO.getStderr
  err.putStr "no newline"
  let input ← IO.getStdin
  IO.println s!"input {repr (← input.getLine)} {repr (← input.getLine)} {repr (← input.getLine)}"
  let previous ← IO.setStdout err
  IO.println "redirected"
  discard <| IO.setStdout previous
  IO.println "restored"

@[noinline] partial def descend (n : Nat) : Nat := descend (n + 1) + n

/-- Fails in one of three ways while a handle is open. -/
def leaveOpen (how : Nat) : IO Nat := do
  let handle ← IO.FS.Handle.mk "/dev/null" .write
  let n ← match how with
    | 0 => throw (IO.userError "thrown")
    | 1 => pure (panic! "panicked")
    | 2 => pure (descend 1)
    | n => pure n
  handle.putStrLn (toString n)
  return n + 1

end LeanZigTest.Files
