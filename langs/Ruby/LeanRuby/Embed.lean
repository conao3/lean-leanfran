import Leanfran.Embed
import Leanfran.Version

open Lean System Leanfran.Embed

namespace LeanRuby.Embed

def lakefile : String :=
  "name = \"leanfran-ruby-workspace\"\n" ++
  "defaultTargets = [\"LeanRubyEmbed\", \"LeanRubyCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRubyEmbed\"\nglobs = [\"LeanRubyEmbed.+\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanRubyModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanRubyCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanRubyLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanRubyModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

def launch : Host.Launch := fun ctx => do
  let args := match ← IO.getEnv "LEANFRAN_RUBY_LIB" with
    | some lib => if lib.isEmpty then #[] else #["-I", lib]
    | none => #[]
  let probe := args ++ #["-rleanfran/version", "-e", "print Leanfran::VERSION"]
  let install := s!"gem install leanfran -v {Leanfran.version}"
  match ← (IO.Process.output {cmd := "ruby", args := probe, cwd := some ctx.root}).toBaseIO with
  | .error e => return .error (.environment s!"could not run ruby ({e}); put Ruby 3.4 or later on PATH")
  | .ok result =>
    unless result.exitCode == 0 do
      return .error (.environment s!"could not load leanfran; run '{install}' or set LEANFRAN_RUBY_LIB" result.stderr)
    let found := result.stdout.trimAscii.toString
    unless found == Leanfran.version do
      return .error (Host.mismatch "the leanfran gem" Leanfran.version install (some found))
    let script := "begin; require 'leanfran/cli'; exit Leanfran::CLI.run(ARGV); " ++
      "rescue LoadError, SyntaxError => e; warn e.message; exit 255; end"
    return .ok ("ruby", args ++ #["-e", script, "--"])

def backend (generatorVersion : String) : Backend := {
  lang := "ruby", generatorVersion, State := Unit
  projectFile? := some "Gemfile"
  scan := Host.scan launch Leanfran.version generatorVersion
  translate := Host.translate launch Leanfran.version generatorVersion
  lakefile
  supportFiles := #[{path := "LeanRubyLib/Ruby.lean", text := include_str "../lib/leanfran/lean/LeanRubyLib/Ruby.lean"}]
  csimp := "LeanRubyCsimp"
  ownedDirs := #["LeanRubyEmbed"], verificationDir := "."
  columnUnit := .codePoint
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := fun _ _ _ _ => pure (.ok #[])}

end LeanRuby.Embed
