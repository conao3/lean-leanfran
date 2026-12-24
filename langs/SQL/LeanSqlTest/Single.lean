/-! A module with one public definition, which needs no `--roots` in the modes of SQLite. -/

namespace LeanSqlTest.Single

private def limit : Int32 := 0

structure Level where
  value : Int32

/-- Lean does not register a local instance in the module. -/
local instance defaultLevel : Inhabited Level := ⟨⟨limit⟩⟩

local instance pairs [Inhabited α] : Inhabited (Level × α) := ⟨(default, default)⟩

def positive (x : Int32) : Bool := x > limit

end LeanSqlTest.Single
