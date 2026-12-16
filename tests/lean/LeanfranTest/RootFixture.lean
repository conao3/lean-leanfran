namespace RootFixture

structure Ticket where
  value : Nat

instance ticketDefault : Inhabited Ticket := ⟨⟨0⟩⟩

private def hidden (t : Ticket) : Nat := t.value

def read (t : Ticket) : Nat := hidden t

def count : List Ticket → Nat
  | [] => 0
  | _ :: ts => count ts + 1

end RootFixture
