import Fixture.Words

namespace Fixture.Entry

def listRoundtrip (text : String) : String :=
  if text.isEmpty then "" else Fixture.Words.prefixText ++ String.ofList text.toList

def wrong (n : Nat) : String := toString n

def inIO (s : String) : IO String := pure s

@[extern "lean_string_append"]
opaque custom (a b : String) : String

def withExtern (s : String) : String := custom s s

initialize initializedText : String ← pure "initialized by IO"

def withInitializer (s : String) : String := initializedText ++ s

end Fixture.Entry
