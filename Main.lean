import LeanRust.Cli
import LeanPython.Cli
import LeanTs.Cli
import LeanClj.Cli
import LeanPhp.Cli
import LeanGo.Cli
import LeanC.Cli
import Leanfran.Cli
import Leanfran.Version
import Leanfran.Generate

open Leanfran.Cli

def languages : List String := ["rust", "python", "typescript", "clojure", "php", "go", "c"]

def program : Program := {
  name := "leanfran"
  synopsis := #[s!"leanfran --lang <{"|".intercalate languages}> <command> [options]",
    "leanfran <command> [options]", "leanfran --version"]
  commands := #[Leanfran.Generate.command]
  notes := "--lang selects the language to generate and may appear anywhere in the arguments.\n" ++
    "`leanfran --lang <language> --help` prints the commands of that language." }

inductive Lang where
  | absent
  | missing
  | given (lang : String) (rest : List String)

def takeLang : List String → Lang
  | [] => .absent
  | "--lang" :: lang :: rest => if lang.isEmpty || lang.startsWith "--" then .missing else .given lang rest
  | ["--lang"] => .missing
  | arg :: rest => match takeLang rest with
    | .given lang rest => .given lang (arg :: rest)
    | other => other

unsafe def main (args : List String) : IO UInt32 := do
  match takeLang args with
  | .missing => Exit.usageError "leanfran" "missing value for '--lang'"
  | .absent =>
    if args == ["--version"] then
      IO.println Leanfran.versionLine
      return Exit.ok
    dispatch program args
  | .given lang rest =>
    match lang with
    | "rust" => LeanRust.Cli.main rest
    | "python" => LeanPython.Cli.main rest
    | "typescript" => LeanTs.Cli.main rest
    | "clojure" => LeanClj.Cli.main rest
    | "php" => LeanPhp.Cli.main rest
    | "go" => LeanGo.Cli.main rest
    | "c" => LeanC.Cli.main rest
    | _ => Exit.usageError "leanfran" s!"expected '--lang {"|".intercalate languages}', got '--lang {lang}'"
