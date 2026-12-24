import LeanCppTest.Core.Values
import LeanCppTest.Core.Words
import LeanCppTest.Core.Files
import LeanCppTest.Core.Externs
import LeanCppTest.Core.Limits

/-! The program that `test-core` runs as native code and as generated C++. -/

def main (args : List String) : IO UInt32 := do
  match args with
  | ["values"] => IO.println (LeanCppTest.Core.Values.report ()); return 0
  | ["words"] => LeanCppTest.Core.Words.run; return 0
  | ["files"] => LeanCppTest.Core.Files.run; return 0
  | ["externs"] => LeanCppTest.Core.Externs.run; return 0
  | ["limits"] => LeanCppTest.Core.Limits.run; return 0
  | ["code"] => return 7
  | ["error"] => throw (IO.userError "expected failure")
  | ["missing"] => IO.println (← IO.FS.readFile "test-out/core/no-such-file"); return 0
  | ["exit"] => IO.print "before exit"; IO.Process.exit 5
  | ["force-exit"] => IO.Process.forceExit 6
  | ["panic"] => IO.println s!"{(#[1, 2, 3][args.length + 5]!)} {("abc".toNat?).get!}"; return 0
  | _ => IO.eprintln s!"unknown arguments: {args}"; return 2
