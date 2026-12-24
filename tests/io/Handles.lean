/-! The behavior of `IO.FS.Handle`, as cases with the results of Lean 4.35.0. A backend with files compiles this module
and prints `report cases` in an empty directory, and compares the output with that of Lean's C backend. Elaborating the
module runs every case, so `lean tests/io/Handles.lean` checks the expected results.

Lean's handles are streams of C, so the cases have only what ISO C11, POSIX and Lean define. They leave out:

- a write directly after a read, or a read directly after a write, on a `readWrite` handle. ISO C11 7.21.5.3 paragraph 7
  leaves it undefined without a `flush` after the write or a `rewind` between the two. A write may follow a read that
  found the end of the file.
- `truncate` with output in the buffer, and `truncate` of an `append` handle before its first write or `rewind`. The
  position that it uses depends on the C library.
- `getLine` on bytes that are not UTF-8, since the result is not a valid `String`.

A result has no absolute path and only the error codes that are the same on Linux and macOS. The cases that need the
finalizer of a handle are in `closeCases`, because a host with a garbage collector closes a file later. -/

open System (FilePath)

namespace Handles

structure Case where
  name : String
  expected : String
  /-- The argument is a path that does not exist, in a directory that does. -/
  run : FilePath → IO String

/-! ## Results -/

private def join (parts : List String) : String := ", ".intercalate parts

private def text (bytes : ByteArray) : String := ((String.fromUTF8? bytes).map String.quote).getD "not UTF-8"

private def content (path : FilePath) : IO String := return text (← IO.FS.readBinFile path)

private def errorKind : IO.Error → String
  | .noFileOrDirectory file code _ => s!"no file {code} {(FilePath.mk file).fileName.isSome}"
  | .alreadyExists file? code _ => s!"exists {code} {file?.isSome}"
  | .inappropriateType file? code _ => s!"wrong type {code} {file?.isSome}"
  | .invalidArgument file? code _ => s!"invalid argument {code} {file?.isSome}"
  | .userError _ => "user error"
  | _ => "another error"

private def outcome (action : IO α) : IO String := do
  match ← action.toBaseIO with
  | .ok _ => return "ok"
  | .error e => return errorKind e

/-! ## Opening -/

private def opening : List Case := [
  {name := "write creates a file", expected := "\"\", \"one\"", run := fun path => do
    let h ← IO.FS.Handle.mk path .write
    let created ← content path
    h.putStr "one"
    h.flush
    return join [created, ← content path]},
  {name := "write empties a file at open", expected := "\"\"", run := fun path => do
    IO.FS.writeFile path "old"
    let h ← IO.FS.Handle.mk path .write
    h.flush
    content path},
  {name := "writeNew creates a file once", expected := "\"new\", exists 17 true, \"new\"", run := fun path => do
    let h ← IO.FS.Handle.mk path .writeNew
    h.putStr "new"
    h.flush
    let first ← content path
    let again ← outcome (IO.FS.Handle.mk path .writeNew)
    return join [first, again, ← content path]},
  {name := "readWrite keeps the file and starts at its beginning", expected := "\"abcdef\", \"ABcdef\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    let opened ← content path
    h.putStr "AB"
    h.flush
    return join [opened, ← content path]},
  {name := "append creates a file and keeps an old one", expected := "\"a\", \"ab\"", run := fun path => do
    let h ← IO.FS.Handle.mk path .append
    h.putStr "a"
    h.flush
    let created ← content path
    let h ← IO.FS.Handle.mk path .append
    h.putStr "b"
    h.flush
    return join [created, ← content path]}]

/-! ## Reading and writing -/

private def positions : List Case := [
  {name := "write after read and rewind", expected := "\"ab\", \"XYcdef\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    let first ← h.read 2
    h.rewind
    h.putStr "XY"
    h.flush
    return join [text first, ← content path]},
  {name := "read after write and rewind", expected := "\"XYcdef\", \"XYcdef\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    h.putStr "XY"
    h.rewind
    let all ← h.read 100
    return join [text all, ← content path]},
  {name := "read after write and flush", expected := "\"cd\", \"XYcdef\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    h.putStr "XY"
    h.flush
    let next ← h.read 2
    return join [text next, ← content path]},
  {name := "write after the end of the file", expected := "\"abc\", \"\", \"abcdef\"", run := fun path => do
    IO.FS.writeFile path "abc"
    let h ← IO.FS.Handle.mk path .readWrite
    let all ← h.read 3
    let none ← h.read 1
    h.putStr "def"
    h.flush
    return join [text all, text none, ← content path]},
  {name := "several turns between reads and writes", expected := "\"one\\n\", \"ONE\\n\", \"two\\n\", \"ONE\\ntwo\\n\"",
   run := fun path => do
    IO.FS.writeFile path "one\ntwo\n"
    let h ← IO.FS.Handle.mk path .readWrite
    let first ← h.getLine
    h.rewind
    h.putStr "ONE"
    h.rewind
    let line ← h.getLine
    let next ← h.getLine
    return join [first.quote, line.quote, next.quote, ← content path]},
  {name := "write of bytes and of nothing", expected := "[0, 255, 10, 13, 128]", run := fun path => do
    let h ← IO.FS.Handle.mk path .write
    h.write .empty
    h.write (ByteArray.mk #[0, 255, 10])
    h.putStr ""
    h.write (ByteArray.mk #[13, 128])
    h.flush
    return toString (← IO.FS.readBinFile path).toList}]

/-! ## Appending -/

private def appending : List Case := [
  {name := "append after rewind", expected := "\"oldAB\"", run := fun path => do
    IO.FS.writeFile path "old"
    let h ← IO.FS.Handle.mk path .append
    h.putStr "A"
    h.rewind
    h.putStr "B"
    h.flush
    content path},
  {name := "append with two handles", expected := "\"a1b1a2b2\"", run := fun path => do
    let a ← IO.FS.Handle.mk path .append
    let b ← IO.FS.Handle.mk path .append
    for (h, s) in [(a, "a1"), (b, "b1"), (a, "a2"), (b, "b2")] do
      h.putStr s
      h.flush
    content path}]

/-! ## Truncation -/

private def truncating : List Case := [
  {name := "truncate after open", expected := "\"\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    h.truncate
    content path},
  {name := "truncate after a line", expected := "\"one\\n\"", run := fun path => do
    IO.FS.writeFile path "one\ntwo\nthree\n"
    let h ← IO.FS.Handle.mk path .readWrite
    discard h.getLine
    h.truncate
    content path},
  {name := "truncate after a write", expected := "\"XY\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    h.putStr "XY"
    h.flush
    h.truncate
    content path},
  {name := "truncate after a rewind", expected := "\"\", \"new\"", run := fun path => do
    IO.FS.writeFile path "abcdef"
    let h ← IO.FS.Handle.mk path .readWrite
    discard (h.read 4)
    h.rewind
    h.truncate
    let emptied ← content path
    h.putStr "new"
    h.flush
    return join [emptied, ← content path]},
  {name := "truncate of a write handle", expected := "\"abc\", \"\"", run := fun path => do
    let h ← IO.FS.Handle.mk path .write
    h.putStr "abc"
    h.flush
    h.truncate
    let kept ← content path
    h.rewind
    h.truncate
    return join [kept, ← content path]},
  {name := "truncate of an append handle", expected := "\"0123AB\", \"\", \"C\"", run := fun path => do
    IO.FS.writeFile path "0123"
    let h ← IO.FS.Handle.mk path .append
    h.putStr "AB"
    h.flush
    h.truncate
    let kept ← content path
    h.rewind
    h.truncate
    let emptied ← content path
    h.putStr "C"
    h.flush
    return join [kept, emptied, ← content path]}]

/-! ## The end of a file -/

private def ends : List Case := [
  {name := "read at the end", expected := "\"abc\", \"\", \"\", \"\"", run := fun path => do
    IO.FS.writeFile path "abc"
    let h ← IO.FS.Handle.mk path .read
    let all ← h.read 10
    let first ← h.read 10
    let second ← h.read 1
    let line ← h.getLine
    return join [text all, text first, text second, line.quote]},
  {name := "read of no bytes", expected := "\"\", \"a\"", run := fun path => do
    IO.FS.writeFile path "abc"
    let h ← IO.FS.Handle.mk path .read
    let none ← h.read 0
    return join [text none, text (← h.read 1)]},
  {name := "read of an empty file", expected := "\"\", \"\"", run := fun path => do
    IO.FS.writeFile path ""
    let h ← IO.FS.Handle.mk path .read
    let line ← h.getLine
    return join [line.quote, text (← h.read 1)]},
  {name := "read of data that comes after the end", expected := "\"a\", \"\", \"b\\n\"", run := fun path => do
    IO.FS.writeFile path "a"
    let h ← IO.FS.Handle.mk path .read
    let first ← h.getLine
    let none ← h.getLine
    let other ← IO.FS.Handle.mk path .append
    other.putStr "b\n"
    other.flush
    return join [first.quote, none.quote, (← h.getLine).quote]},
  {name := "lines", expected := "4, 5, 1, 4, 0", run := fun path => do
    IO.FS.writeFile path "one\ntwo\r\n\na\x00bc"
    let h ← IO.FS.Handle.mk path .read
    let mut sizes := []
    for _ in [0:5] do sizes := sizes ++ [toString (← h.getLine).utf8ByteSize]
    return join sizes}]

/-! ## UTF-8 -/

/-- A line of `n` characters of several bytes after one of a single byte, so that every buffer with an even size ends in
    a character. -/
private def longLine (c : Char) (n : Nat) : String := ("a".pushn c n).push '\n'

private def encoding : List Case := [
  {name := "read inside characters", expected := "[97, 195], not UTF-8, [169, 240, 159], not UTF-8, [153, 130], \"aé🙂\"",
   run := fun path => do
    IO.FS.writeFile path "aé🙂"
    let h ← IO.FS.Handle.mk path .read
    let a ← h.read 2
    let b ← h.read 3
    let c ← h.read 3
    return join [toString a.toList, text a, toString b.toList, text b, toString c.toList, text (a ++ b ++ c)]},
  {name := "getLine after a part of a character", expected := "[195], [169, 10], \"猫\\n\"", run := fun path => do
    IO.FS.writeFile path "é\n猫\n"
    let h ← IO.FS.Handle.mk path .read
    let first ← h.read 1
    let rest ← h.read 2
    return join [toString first.toList, toString rest.toList, (← h.getLine).quote]},
  {name := "long lines", expected := "true 40002, true 30002, true 20002, \"\"", run := fun path => do
    let lines := [longLine 'é' 40000, longLine '猫' 30000, longLine '🙂' 20000]
    IO.FS.writeFile path (String.join lines)
    let h ← IO.FS.Handle.mk path .read
    let mut results := []
    for line in lines do
      let found ← h.getLine
      results := results ++ [s!"{found == line} {found.length}"]
    return join (results ++ [(← h.getLine).quote])},
  {name := "long read", expected := "80002, true, 0", run := fun path => do
    let line := longLine 'é' 40000
    let h ← IO.FS.Handle.mk path .write
    h.putStr line
    h.flush
    let h ← IO.FS.Handle.mk path .read
    let bytes ← h.read 100000
    return join [toString bytes.size, toString (String.fromUTF8? bytes == some line), toString (← h.read 1).size]},
  {name := "readFile of bytes that are not UTF-8", expected := "user error, [97, 255]", run := fun path => do
    IO.FS.writeBinFile path (ByteArray.mk #[97, 255])
    return join [← outcome (IO.FS.readFile path), toString (← IO.FS.readBinFile path).toList]}]

/-! ## Errors -/

private def errors : List Case := [
  {name := "open of a missing file", expected := "no file 2 true, no file 2 true, false", run := fun path => do
    let read ← outcome (IO.FS.Handle.mk path .read)
    let readWrite ← outcome (IO.FS.Handle.mk path .readWrite)
    return join [read, readWrite, toString (← path.pathExists)]},
  {name := "open in a missing directory", expected := "no file 2 true, no file 2 true, no file 2 true", run := fun path => do
    let modes : List IO.FS.Mode := [.write, .writeNew, .append]
    return join (← modes.mapM fun mode => outcome (IO.FS.Handle.mk (path / "file") mode))},
  {name := "open of a directory for writing", expected := "wrong type 21 true, wrong type 21 true, wrong type 21 true",
   run := fun path => do
    IO.FS.createDir path
    let modes : List IO.FS.Mode := [.write, .readWrite, .append]
    return join (← modes.mapM fun mode => outcome (IO.FS.Handle.mk path mode))},
  {name := "open of a name with NUL", expected := "invalid argument 22 true", run := fun path =>
    outcome (IO.FS.Handle.mk ⟨path.toString ++ "\x00"⟩ .write)},
  {name := "write to a read handle", expected := "invalid argument 9 false, \"abc\"", run := fun path => do
    IO.FS.writeFile path "abc"
    let h ← IO.FS.Handle.mk path .read
    let failed ← outcome (do h.putStr "x"; h.flush)
    return join [failed, ← content path]},
  {name := "read from a write or an append handle", expected := "invalid argument 9 false, invalid argument 9 false",
   run := fun path => do
    let a ← IO.FS.Handle.mk path .write
    let b ← IO.FS.Handle.mk path .append
    return join [← outcome (a.read 1), ← outcome b.getLine]}]

/-- The cases that hold for every host with files. -/
def cases : List Case := opening ++ positions ++ appending ++ truncating ++ ends ++ encoding ++ errors

/-! ## Closing -/

@[noinline] private def writeOnly (path : FilePath) (s : String) : IO Unit := do
  let h ← IO.FS.Handle.mk path .append
  h.putStr s

/-- The cases that hold for a host that closes a file with the last reference to its handle. -/
def closeCases : List Case := [
  {name := "the last reference writes the buffer", expected := "\"ab\"", run := fun path => do
    writeOnly path "a"
    writeOnly path "b"
    content path},
  {name := "the last reference frees the descriptor", expected := "5000", run := fun path => do
    for _ in [0:5000] do writeOnly path "x"
    return toString (← IO.FS.readBinFile path).size}]

/-! ## Runs -/

private def runIn (dir : FilePath) (index : Nat) (c : Case) : IO String := do
  match ← (c.run (dir / s!"case{index}")).toBaseIO with
  | .ok result => return result
  | .error e => return s!"failed: {errorKind e}"

/-- Prints the result of each case. `dir` is an empty directory. -/
def report (cases : List Case) (dir : FilePath) : IO Unit := do
  let mut index := 0
  for c in cases do
    IO.println s!"{c.name}: {← runIn dir index c}"
    index := index + 1

/-- Throws an error with every case that differs from its expected result. `dir` is an empty directory. -/
def check (cases : List Case) (dir : FilePath) : IO Unit := do
  let mut index := 0
  let mut failures := []
  for c in cases do
    let result ← runIn dir index c
    unless result == c.expected do failures := failures ++ [s!"{c.name}:\n  expected {c.expected}\n  found    {result}"]
    index := index + 1
  unless failures.isEmpty do throw <| IO.userError ("\n".intercalate failures)

#eval IO.FS.withTempDir (check (cases ++ closeCases))

end Handles
