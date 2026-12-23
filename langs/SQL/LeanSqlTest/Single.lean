/-! A module with one public definition, which needs no `--roots` in the modes of SQLite. -/

namespace LeanSqlTest.Single

private def limit : Int32 := 0

def positive (x : Int32) : Bool := x > limit

end LeanSqlTest.Single
