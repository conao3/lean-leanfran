/-! Functions that need externs outside the runtime, for `maint/Cpp/test-emit.sh`. -/

namespace Unsupported

def supported (n : Nat) : Nat := n + 1

def processId : IO UInt32 := IO.Process.getPID

def background (n : Nat) : IO Nat := do
  let task ← IO.asTask (pure (n + 1))
  return (task.get.toOption).getD 0

def promise : IO Bool := do
  let p ← IO.Promise.new (α := Nat)
  p.resolve 1
  return true

end Unsupported
