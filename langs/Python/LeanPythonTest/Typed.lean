namespace LeanPythonTest.Typed

structure Metadata where
  label : String

structure Row where
  key : String
  values : Array (Option Nat)
  note? : Option String

inductive Event where
  | empty
  | data (row : Row)

def Event.get? (event : Event) : Option Row :=
  match event with
  | .empty => none
  | .data row => some row

def Batch.Rows.collect (xs : List Event) : Except String (Array Row) :=
  if xs.isEmpty then .error "empty" else .ok (xs.filterMap Event.get?).toArray

@[extern "py:typed_hooks#transform"]
opaque transform (xs : List (Option Nat)) : Array (Option (Nat × Bool))

def run (xs : List (Option Nat)) : Array (Option (Nat × Bool)) := transform xs

end LeanPythonTest.Typed
