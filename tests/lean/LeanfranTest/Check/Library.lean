namespace LeanfranTest.Check.Library

structure Word where
  bits : Nat

instance : HSub UInt32 UInt32 UInt32 := ⟨fun a _ => a⟩

end LeanfranTest.Check.Library
