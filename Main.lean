import LeanRust.Cli
import LeanPython.Cli
import LeanTs.Cli
import LeanClj.Cli
import LeanPhp.Cli
import LeanGo.Cli
import LeanC.Cli
import LeanC.Wasm
import LeanJava.Cli
import LeanRuby.Cli
import LeanSwift.Cli
import LeanCSharp.Cli
import LeanVerilog.Cli
import LeanSql.Cli
import LeanElixir.Cli
import LeanKotlin.Cli
import LeanDart.Cli
import LeanZig.Cli
import LeanCpp.Cli
import LeanElisp.Cli
import LeanDynamo.Cli
import Leanfran.Cli
import Leanfran.Version
import Leanfran.Doctor
import Leanfran.Generate
import Leanfran.Embed.All

open Leanfran.Cli

def languages : List String := ["rust", "python", "typescript", "clojure", "php", "go", "c", "java", "wasm", "ruby", "swift", "csharp", "verilog", "elixir", "kotlin", "sql", "dart", "zig", "cpp", "elisp", "dynamodb"]

unsafe def runLanguage (lang : String) (args : List String) : IO UInt32 :=
  match lang with
  | "rust" => LeanRust.Cli.main args
  | "python" => LeanPython.Cli.main args
  | "typescript" => LeanTs.Cli.main args
  | "clojure" => LeanClj.Cli.main args
  | "php" => LeanPhp.Cli.main args
  | "go" => LeanGo.Cli.main args
  | "c" => LeanC.Cli.main args
  | "java" => LeanJava.Cli.main args
  | "wasm" => LeanC.Wasm.main args
  | "ruby" => LeanRuby.Cli.main args
  | "swift" => LeanSwift.Cli.main args
  | "csharp" => LeanCSharp.Cli.main args
  | "verilog" => LeanVerilog.Cli.main args
  | "sql" => LeanSql.Cli.main args
  | "elixir" => LeanElixir.Cli.main args
  | "kotlin" => LeanKotlin.Cli.main args
  | "dart" => LeanDart.Cli.main args
  | "zig" => LeanZig.Cli.main args
  | "cpp" => LeanCpp.Cli.main args
  | "elisp" => LeanElisp.Cli.main args
  | "dynamodb" => LeanDynamo.Cli.main args
  | _ => Exit.usageError "leanfran" s!"expected '--lang {"|".intercalate languages}', got '--lang {lang}'"

/-- The languages of `[[generate]]`, in the order in which `leanfran generate` runs them. -/
def generateBackends : Array Leanfran.Generate.Backend := #[
  LeanRust.Cli.generateBackend,
  LeanPython.Cli.generateBackend LeanRust.Cli.rustModName,
  LeanGo.Cli.generateBackend,
  LeanTs.Cli.generateBackend,
  LeanPhp.Cli.generateBackend,
  LeanClj.Cli.generateBackend,
  LeanC.Cli.generateBackend,
  LeanJava.Cli.generateBackend,
  LeanRuby.Cli.generateBackend,
  LeanSwift.Cli.generateBackend,
  LeanCSharp.Cli.generateBackend,
  LeanElixir.Cli.generateBackend,
  LeanKotlin.Cli.generateBackend,
  LeanDart.Cli.generateBackend,
  LeanZig.Cli.generateBackend,
  LeanCpp.Cli.generateBackend,
  LeanElisp.Cli.generateBackend,
  LeanSql.Cli.generateBackend,
  LeanVerilog.Cli.generateBackend,
  LeanDynamo.Cli.generateBackend]

unsafe def program : Program := {
  name := "leanfran"
  synopsis := #[s!"leanfran --lang <{"|".intercalate languages}> <command> [options]",
    "leanfran <command> [options]", "leanfran --version"]
  commands := #[Leanfran.Generate.command generateBackends, Leanfran.Generate.configCheck generateBackends,
    Leanfran.Doctor.command generateBackends] ++ Leanfran.Embed.All.commands runLanguage
  notes := "--lang selects the language to generate and may appear anywhere in the arguments.\n" ++
    "`leanfran --lang <language> --help` prints the commands of that language." }

inductive Lang where
  | absent
  | missing
  | duplicate
  | given (lang : String) (rest : List String)

def takeLang : List String → Lang
  | [] => .absent
  | "--lang" :: lang :: rest =>
    if lang.isEmpty || lang.startsWith "--" then .missing
    else if rest.contains "--lang" then .duplicate
    else .given lang rest
  | ["--lang"] => .missing
  | arg :: rest => match takeLang rest with
    | .given lang rest => .given lang (arg :: rest)
    | other => other

unsafe def main (args : List String) : IO UInt32 := do
  match takeLang args with
  | .missing => Exit.usageError "leanfran" "missing value for '--lang'"
  | .duplicate => Exit.usageError "leanfran" "duplicate option '--lang'"
  | .absent =>
    if args == ["--version"] then
      IO.println Leanfran.versionLine
      return Exit.ok
    dispatch program args
  | .given lang rest => runLanguage lang rest
