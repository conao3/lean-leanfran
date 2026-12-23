/-! Types that the generated code of `Types` takes from another module. -/

namespace Shapes

inductive Color where
  | red
  | green
  | blue

structure Point where
  x : Int
  y : Int

structure Percent where
  value : Nat
  limited : value ≤ 100

def next : Color → Color
  | .red => .green
  | .green => .blue
  | .blue => .red

end Shapes
