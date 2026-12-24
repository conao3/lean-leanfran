namespace LeanSwiftTest.Tasks

/-- Two threads change one reference `n` times each. -/
def count (n : Nat) : IO Nat := do
  let ref ← IO.mkRef 0
  let step := for _ in [0:n] do ref.modify (· + 1)
  let task ← IO.asTask step
  step
  IO.ofExcept task.get
  ref.get

/-- Two threads push to one reference to an array. -/
def collect (n : Nat) : IO Nat := do
  let ref ← IO.mkRef (#[] : Array String)
  let step := for i in [0:n] do ref.modify (·.push (toString i))
  let task ← IO.asTask step
  step
  IO.ofExcept task.get
  return (← ref.get).foldl (fun sum text => sum + text.length) 0

end LeanSwiftTest.Tasks
