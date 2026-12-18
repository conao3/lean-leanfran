import Lean.Data.Json
import Fixture.Words

open Lean

def checkDocument (text : String) : String :=
  match Json.parse text with
  | .ok value => Fixture.Words.prefixText ++ value.compress
  | .error _ => "invalid:" ++ text
