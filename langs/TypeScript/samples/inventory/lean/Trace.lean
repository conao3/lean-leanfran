import LeanTsEmbed.stock.spec

open LeanTsEmbed.stock.spec

def commands : List Cmd :=
  [.restock "kit" 0, .restock "kit" 2, .restock "missing" 3, .discard .tool, .discard .food]

def histories : Nat → List (List Cmd)
  | 0 => [[]]
  | n + 1 => [] :: commands.flatMap fun cmd => (histories n).map (cmd :: ·)

def showKind : Kind → String
  | .tool => "tool"
  | .food => "food"

def showItem (item : Item) : String := s!"{item.name}:{showKind item.kind}:{item.qty}"

def showObservation (obs : StepObs) : String :=
  s!"{obs.totalQty} [{String.intercalate "," (obs.items.map showItem)}]"

def main : IO Unit :=
  for history in histories 3 do
    IO.println (String.intercalate ";" ((trace init history).map showObservation))
