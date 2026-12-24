import LeanSqlTest.CoreTest

def main : IO UInt32 := do
  let failed ← LeanSqlTest.runAll
  if failed == 0 then
    IO.println "sql-core-test: ok"
    return 0
  IO.eprintln s!"sql-core-test: {failed} failures"
  return 1
