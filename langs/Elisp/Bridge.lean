namespace Bridge

@[extern "elisp:example-adjust"]
opaque adjust : Bool → List Int → List Int

def run (xs : List Int) := adjust true xs

@[extern "elisp:bad)"]
opaque invalid : Nat → Nat

@[extern "unknown_primitive"]
opaque unknown : Nat → Nat

end Bridge
