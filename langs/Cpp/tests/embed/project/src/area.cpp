#include <boxArea.hpp>
#include <scale.hpp>

namespace demo {

LEANFRAN_BLOCK(scale, R"lean(
/-- "λ" -/
def scaled (n : Nat) (p : Point) : Point := { x := n * p.x, y := n * p.y }

theorem norm_scaled (p : Point) : norm (scaled 1 p) = norm p := by
  simp [norm, scaled]
)lean",
               shapes);

LEANFRAN_BLOCK(boxArea, R"(
def area (p : Point) : Nat := p.x * p.y
def doubled (p : Point) : Nat := area (scaled 2 p)
def label : String := "a?b\"é"
#guard area { x := 2, y := 3 } < 9
)",
               scale, shapes);

} // namespace demo
