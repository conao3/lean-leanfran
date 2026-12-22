namespace Unsupported

/-! Each definition needs a function that the runtime does not have: processes, tasks and `Thunk`. -/

def spawn : IO Unit := discard <| IO.Process.spawn {cmd := "true"}

section
variable (child : IO.Process.Child {stdin := .piped, stdout := .piped, stderr := .piped})
def wait : IO UInt32 := child.wait
def tryWait : IO (Option UInt32) := child.tryWait
def kill : IO Unit := child.kill
def pid : UInt32 := child.pid
def takeStdin : IO Unit := discard <| child.takeStdin
end

def task (n : Nat) : BaseIO (Task Nat) := IO.asTask (pure n) |> (·.map fun t => t.map fun _ => n)
def await (t : Task Nat) : Nat := t.get
def lazy (n : Nat) : Thunk Nat := Thunk.mk fun _ => n + 1
def force (t : Thunk Nat) : Nat := t.get
def ready (n : Nat) : Thunk Nat := Thunk.pure n

def plain (n : Nat) : Nat := n + 1

end Unsupported
