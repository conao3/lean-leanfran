import LeanSqlTest.EndToEndTest

/-! `sql-e2e-test` runs the tests from Lean source to SQL text. It needs no database. -/

unsafe def main (args : List String) : IO UInt32 := do
  if let "--cli" :: args := args then return ← LeanSql.Cli.main args
  let failed ← LeanSqlTest.EndToEnd.runAll
  if failed == 0 then
    IO.println "sql-e2e-test: ok"
    return 0
  IO.eprintln s!"sql-e2e-test: {failed} failures"
  return 1
