import LeanCpp.Clang

/-! Writes what `LeanCpp.Clang.flagsProblem` says about the flags of each line of the standard input, or `accepted`. -/

open LeanCpp.Clang

private def macros : Std.HashMap String String := .ofList [("__SIZEOF_SHORT__", "2"), ("__SIZEOF_INT__", "4"),
  ("__SIZEOF_LONG__", "8"), ("__SIZEOF_LONG_LONG__", "8"), ("__SIZEOF_POINTER__", "8"), ("__SIZEOF_SIZE_T__", "8"),
  ("__SIZEOF_PTRDIFF_T__", "8"), ("__cplusplus", "202002L")]

partial def main : IO Unit := do
  let line := (← (← IO.getStdin).getLine).trimAscii.toString
  if line.isEmpty then return
  let command : Command := {directory := "/", file := "/a.cpp", flags := (line.splitOn " ").toArray}
  IO.println ((flagsProblem command macros).getD "accepted")
  main
