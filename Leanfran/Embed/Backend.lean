import Leanfran.Embed.Types
import Leanfran.Config
import Leanfran.Header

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
  fresh : Scan → Function → LockFunction → Bool := fun _ _ _ => true
  lakefile : String
  supportFiles : Array WorkspaceFile
  csimp : String
  ownedDirs : Array FilePath
  ignored : Array String := #[s!"/{lang}/"]
  verificationDir : FilePath
  columnUnit : ColumnUnit
  recognizes : (path text : String) → Bool := fun _ _ => false
  generate : Context → State → Scan → Array Block → IO (Except Failure (Array Generated))
  extraOutputs : Context → State → Scan → Summaries → IO (Except Failure (Array ProjectFile))

def Backend.modules (backend : Backend) : Array String :=
  (backend.languages.filter (·.name == backend.lang)).flatMap (·.modules)

def Backend.generated (backend : Backend) (header : Header) : Bool :=
  header.lang == backend.lang && match header.module? with
    | none => true
    | some module =>
      (module.splitOn ".").head?.any backend.modules.contains

def Backend.compiler (backend : Backend) : String :=
  s!"{backend.generatorVersion}/{Lean.versionString}"

end Leanfran.Embed
