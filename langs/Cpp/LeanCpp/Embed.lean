import Leanfran.Embed

open Lean System

namespace LeanCpp.Embed

private def cppLibSource : String := include_str "../lean/LeanCppLib/Cpp.lean"

private def lakefile : String :=
  "name = \"leanfran_project\"\n" ++
  "defaultTargets = [\"LeanCppEmbed\", \"LeanCppCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppEmbed\"\nglobs = [\"LeanCppEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppLib\"\nglobs = [\"LeanCppLib.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanCppModel\"\nglobs = [\"LeanCppModel.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\nglobs = [\"Proofs.+\"]\n"

def backend (generatorVersion : String) : Leanfran.Embed.Backend := {
  lang := "cpp"
  generatorVersion
  State := Unit
  projectFile? := some "CMakeLists.txt"
  scan := fun _ => return .error (.content "C++ embed scan is not yet implemented")
  translate := fun _ _ _ => return .error (.content "C++ embed translate is not yet implemented")
  lakefile
  supportFiles := #[{path := "LeanCppLib/Cpp.lean", text := cppLibSource}]
  csimp := "LeanCppCsimp"
  ownedDirs := #["LeanCppEmbed"]
  verificationDir := "."
  columnUnit := .codePoint
  generate := fun _ _ _ _ => return .error (.content "C++ embed generate is not yet implemented")
  extraOutputs := fun _ _ _ _ => return .ok #[]
}

end LeanCpp.Embed
