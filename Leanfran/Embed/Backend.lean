import Leanfran.Embed.Types
import Leanfran.Config

open Lean System

namespace Leanfran.Embed

structure Backend where
  lang : String
  generatorVersion : String
  State : Type
  projectFile? : Option String
  languages : Array Config.Language := Config.languages
  ready : Context → IO (Except Failure Unit) := fun _ => return .ok ()
  scan : Context → IO (Except Failure (Scan × State))
  translate : Context → State → TranslateInput → IO (Except Failure Translation)
  lakefile : String
  supportFiles : Array WorkspaceFile
  ownedDirs : Array FilePath
  verificationDir : FilePath
  generatedHeaders : Array String
  columnUnit : ColumnUnit
  generate : Context → State → Scan → Array Block → IO (Except Failure (Array Generated))
  supportModules : LockSection → Scan → Array WorkspaceFile
  extraOutputs : Context → State → Scan → Summaries → IO (Except Failure (Array ProjectFile))

def Backend.compiler (backend : Backend) : String :=
  s!"{backend.generatorVersion}/{Lean.versionString}"

end Leanfran.Embed
