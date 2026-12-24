namespace LeanDartTest.Unsupported

/-! Definitions that need a function that the runtime does not have. -/

def sine (x : Float) : Float := x.sin + 1
def fused (x y z : Float) : Float := Float.fma x y z
def power (x y : Float32) : Float32 := x ^ y
def task (n : Nat) : Nat := (Task.spawn fun _ => n + 1).get

@[noinline] def step (x : Float) : Float := sine (x * 2)

/-- The extern is three calls away. -/
def indirect (x : Float) : Float := step x

@[extern "lean_dart_missing"] opaque missing (n : UInt32) : UInt32

def unknown (n : UInt32) : UInt32 := missing n + 1

def plain (n : Nat) : Nat := n + 1

end LeanDartTest.Unsupported
