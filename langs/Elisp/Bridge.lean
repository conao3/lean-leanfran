namespace Bridge

@[extern "elisp:example-adjust"]
opaque adjust : Bool → List Int → List Int

@[extern "elisp:example-checked"]
opaque checked : Nat → { n : Nat // n > 0 } := fun n => ⟨n + 1, Nat.zero_lt_succ n⟩

def run (xs : List Int) := adjust true xs
def validate (n : Nat) := (checked n).val

@[extern "elisp:bad)"]
opaque invalid : Nat → Nat

@[extern "unknown_primitive"]
opaque unknown : Nat → Nat

end Bridge
