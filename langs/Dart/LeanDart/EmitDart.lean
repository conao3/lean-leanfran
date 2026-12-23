import Leanfran.Header

/-! The text of a generated Dart library. -/

open Lean

namespace LeanDart.Emit

/-- The first line of a generated file has ASCII characters only. -/
private def asciiName (n : Name) : String :=
  String.join <| n.toString.toList.map fun c =>
    if c.toNat < 32 || c.toNat ≥ 127 then s!"u\{{String.ofList (Nat.toDigits 16 c.toNat)}}" else c.toString

def library (generator : String) (mod : Name) (body : String) : String :=
  let header : Leanfran.Header := {lang := "dart", generator, module? := asciiName mod}
  s!"// {header.text}\n{body}"

end LeanDart.Emit
