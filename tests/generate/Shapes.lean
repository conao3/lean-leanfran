namespace Shapes

structure Point where
  x : Nat
  y : Nat

inductive Status where
  | ready
  | busy

def Status.code : Status → Nat
  | .ready => 0
  | .busy => 1

structure Counter where
  value : UInt64

structure Packet (α : Type u) where
  payload : α

structure Unsupported where
  run : Nat → Nat

end Shapes

namespace Shapes.Area

structure Seed where
  point : Shapes.Point

end Shapes.Area

structure Shapes.Template where
  seed : Shapes.Area.Seed

structure Shapes where
  count : UInt64
