import Deep
import Deep.Inner

namespace Nested

def into (p : Deep.Point) : Deep.Inner.Point := ⟨p.x + 1⟩

def out (p : Deep.Inner.Point) : Deep.Point := ⟨p.y + 1⟩

end Nested
