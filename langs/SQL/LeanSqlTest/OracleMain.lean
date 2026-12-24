import LeanSqlTest.Oracle

/-! `sql-oracle` prints the test vectors of the definitions in `Operations.lean` as JSON. -/

def main : IO UInt32 := do
  match LeanSqlTest.oracle with
  | .ok json => IO.println json.compress; return 0
  | .error e => IO.eprintln s!"sql-oracle: {e}"; return 1
