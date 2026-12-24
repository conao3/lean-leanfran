import LeanSqlTest.L3Gen

open LeanSql LeanSqlTest

def main (args : List String) : IO UInt32 := do
  let dialect ← match args with
    | ["postgresql"] => pure Dialect.postgresql
    | ["sqlite"] => pure Dialect.sqlite
    | _ => IO.eprintln "usage: sql-l3-gen <postgresql|sqlite>"; return 2
  match document dialect with
  | .ok json => IO.println json.compress; return 0
  | .error e => IO.eprintln s!"sql-l3-gen: {e}"; return 1
