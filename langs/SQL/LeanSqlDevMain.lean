import LeanSql.Cli

/-! The command line of the backend without the other languages, for its tests and samples. -/

unsafe def main : List String → IO UInt32 := LeanSql.Cli.main
