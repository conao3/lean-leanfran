import Leanfran.Config

open Lean Leanfran

namespace LeanfranTest.Config

def parseText (text : String) : IO (Except String Leanfran.Config.Config) := Leanfran.Config.parse {file := "leanfran.toml", text}

def expectError (text expected : String) : CoreM Unit := do
  match ← parseText text with
  | .ok _ => throwError "{text}: no error, expected {expected}"
  | .error found => unless found == expected do throwError "{text}: expected\n{expected}\nfound\n{found}"

run_meta do
  let text := "[check]\nrequire = \"proved\"\n\n[[require]]\nname = \"mathlib\"\nscope = \"leanprover-community\"\n\n" ++
    "[embed.python]\npaths = [\"src/app\"]\n\n[embed.typescript]\npaths = [\".\"]\ntag-key = \"kind\"\noption = \"undefined\"\n\n" ++
    "[embed.c]\nsources = [\"src/**/*.c\"]\noutput-dir = \"./gen\"\n\n[embed.rust]\npaths = [\"crates/a\"]\n\n[embed.clojure]\npaths = [\"src\"]\n\n[embed.ruby]\npaths = [\"lib\"]\n\n[embed.swift]\npaths = [\"Sources\"]\n\n[embed.csharp]\npaths = [\"src\"]\ncli = \"tools/Leanfran.Cli.dll\"\n\n[embed.elixir]\npaths = [\"lib\"]\nebin = \"build/ebin\"\n\n[embed.zig]\npaths = [\"src\"]\ncli = \"tools/leanfran-zig\"\n\n[lake]\npackages-dir = \"../packages\"\n\n[[generate]]\nlang = \"go\"\n\n[[generate]]\nlang = \"ruby\"\n"
  match ← parseText text with
  | .error message => throwError message
  | .ok config =>
    unless config.proved do throwError "check"
    unless config.require == #[Json.mkObj [("name", "mathlib"), ("scope", "leanprover-community")]] do throwError "require"
    unless config.embed.map (·.lang) == #["python", "typescript", "c", "rust", "clojure", "ruby", "swift", "csharp", "elixir", "zig"] do throwError "order"
    unless config.embed? "csharp" ==
        some (Json.mkObj [("paths", toJson #["src"]), ("cli", "tools/Leanfran.Cli.dll")]) do throwError "csharp"
    unless config.embed? "elixir" ==
        some (Json.mkObj [("paths", toJson #["lib"]), ("ebin", "build/ebin")]) do throwError "elixir"
    unless config.embed? "zig" ==
        some (Json.mkObj [("paths", toJson #["src"]), ("cli", "tools/leanfran-zig")]) do throwError "zig"
    unless config.embed? "swift" == some (Json.mkObj [("paths", toJson #["Sources"])]) do throwError "swift"
    unless config.embed? "ruby" == some (Json.mkObj [("paths", toJson #["lib"])]) do throwError "ruby"
    unless config.embed? "python" == some (Json.mkObj [("paths", toJson #["src/app"])]) do throwError "python"
    unless config.embed? "typescript" ==
        some (Json.mkObj [("paths", toJson #["."]), ("tag-key", "kind"), ("option", "undefined")]) do throwError "typescript"
    unless config.embed? "c" ==
        some (Json.mkObj [("sources", toJson #["src/**/*.c"]), ("output-dir", "./gen")]) do throwError "c"
    unless config.embed? "rust" == some (Json.mkObj [("paths", toJson #["crates/a"])]) && (config.embed? "go").isNone do
      throwError "rust, go"
    unless config.embed? "clojure" == some (Json.mkObj [("paths", toJson #["src"])]) do throwError "clojure"
    unless config.packagesDir? == some "../packages" do throwError "lake"
    unless config.generate.size == 2 do throwError "generate"

run_meta do
  for text in ["", "# nothing\n", "[check]\n", "[lake]\n", "[embed]\n", "[embed.c]\ncflags = []\n", "[[generate]]\n"] do
    if let .error message ← parseText text then throwError message

run_meta do
  expectError "sourcess = 1\n" "leanfran.toml:1:1: error: unknown key 'sourcess'"
  expectError "[chekc]\nrequire = \"proved\"\n" "leanfran.toml:1:1: error: unknown key 'chekc'"
  expectError "[check]\n  requires = \"proved\"\n" "leanfran.toml:2:3: error: unknown key 'requires'"
  expectError "[check]\nrequire = \"maybe\"\n" "leanfran.toml:2:11: error: 'require' must be \"proved\""
  expectError "[check]\nrequire = true\n" "leanfran.toml:2:11: error: 'require' must be \"proved\""
  expectError "check = 1\n" "leanfran.toml:1:9: error: 'check' must be a table ([check])"
  expectError "require = \"proved\"\n" "leanfran.toml:1:11: error: 'require' must be an array of tables ([[require]])"
  expectError "[[require]]\nscope = \"s\"\n" "leanfran.toml:1:1: error: 'name' is required"
  expectError "[[require]]\nname = \"a\"\npath = 1\n" "leanfran.toml:3:8: error: 'path' must be a string"
  expectError "lake = 1\n" "leanfran.toml:1:8: error: 'lake' must be a table ([lake])"
  expectError "[lake]\npackagesDir = \"a\"\n" "leanfran.toml:2:1: error: unknown key 'packagesDir'"
  expectError "[lake]\npackages-dir = [\"a\"]\n" "leanfran.toml:2:16: error: 'packages-dir' must be a string"
  expectError "[lake]\npackages-dir = \"\"\n" "leanfran.toml:2:16: error: 'packages-dir' is empty"
  expectError "[generate]\nlang = \"c\"\n" "leanfran.toml:1:1: error: 'generate' must be an array of tables ([[generate]])"

run_meta do
  expectError "embed = 1\n" "leanfran.toml:1:9: error: 'embed' must be a table ([embed])"
  expectError "[embed]\ngo = 1\n" "leanfran.toml:2:6: error: 'go' must be a table ([embed.go])"
  expectError "\n[embed.no_such_lang]\n"
    "leanfran.toml:2:1: error: 'no_such_lang' is not a language of [embed]; expected rust, python, typescript, clojure, php, go, c, java, ruby, swift, csharp, elixir, kotlin, dart, zig, cpp"
  expectError "[embed.dart]\ncli = [\"a\"]\n" "leanfran.toml:2:7: error: 'cli' must be a string"
  expectError "[embed.cpp]\ncxxflags = \"a\"\n" "leanfran.toml:2:12: error: 'cxxflags' must be an array of strings"
  if let .error message ← parseText "[embed.cpp]\nsources = []\ncxxflags = [\"-O2\"]\n" then throwError message
  expectError "[embed.java]\nclasspath = 1\n" "leanfran.toml:2:13: error: 'classpath' must be a string"
  expectError "[embed.csharp]\ncli = [\"a\"]\n" "leanfran.toml:2:7: error: 'cli' must be a string"
  expectError "[embed.elixir]\nebin = [\"a\"]\n" "leanfran.toml:2:8: error: 'ebin' must be a string"
  expectError "[embed.zig]\ncli = [\"a\"]\n" "leanfran.toml:2:7: error: 'cli' must be a string"
  expectError "[embed.kotlin]\nlibraries = \"a.jar\"\n" "leanfran.toml:2:13: error: 'libraries' must be an array of strings"
  expectError "[embed.go]\npath = [\"a\"]\n" "leanfran.toml:2:1: error: unknown key 'path'"
  expectError "[embed.go]\ntag-key = \"a\"\n" "leanfran.toml:2:1: error: unknown key 'tag-key'"
  expectError "[embed.rust]\npath = [\"src\"]\n" "leanfran.toml:2:1: error: unknown key 'path'"
  expectError "[embed.clojure]\npaths = [\"../src\"]\n" "leanfran.toml:2:10: error: expected a path inside the project, got '../src'"
  expectError "[embed]\ngo = { paths = [\".\"], path = 1 }\n" "leanfran.toml:2:23: error: unknown key 'path'"
  expectError "[embed.go]\npaths = \"a\"\n" "leanfran.toml:2:9: error: 'paths' must be an array of strings"
  expectError "[embed.go]\npaths = [\"a\", 1]\n" "leanfran.toml:2:15: error: 'paths' must be an array of strings"
  expectError "[embed.go]\npaths = []\n" "leanfran.toml:2:9: error: 'paths' is empty"
  for path in ["/a", "../a", "a//b", ""] do
    expectError s!"[embed.php]\npaths = [\".\", \"{path}\"]\n"
      s!"leanfran.toml:2:15: error: expected a path inside the project, got '{path}'"
  expectError "[embed.typescript]\noption = [\"null\"]\n" "leanfran.toml:2:10: error: 'option' must be a string"
  expectError "[embed.typescript]\noption = \"maybe\"\n" "leanfran.toml:2:10: error: 'option' must be \"null\" or \"undefined\""
  if let .error message ← parseText "[embed.typescript]\noption = \"null\"\n" then throwError message
  expectError "[embed.c]\nsources = [\".\"]\n" "leanfran.toml:2:12: error: expected a path inside the project, got '.'"
  expectError "[embed.c]\nsources = []\ncflags = [1]\n" "leanfran.toml:3:11: error: 'cflags' must be an array of strings"
  expectError "[embed.c]\nsources = []\noutput-dir = [\"a\"]\n" "leanfran.toml:3:14: error: 'output-dir' must be a string"
  expectError "[embed.c]\nsources = []\nout-dir = \"a\"\n" "leanfran.toml:3:1: error: unknown key 'out-dir'"
  for path in [".leanfran/x", "./.git", "leanfran.toml"] do
    expectError s!"[embed.c]\nsources = []\noutput-dir = \"{path}\"\n"
      s!"leanfran.toml:3:14: error: reserved output path '{path}'"

run_meta do
  for (old, new) in [("sources", "sources"), ("lean-files", "lean-files"), ("cflags", "cflags"), ("out-dir", "output-dir")] do
    expectError s!"# C\n{old} = [\"a\"]\n"
      s!"leanfran.toml:2:1: error: move the leanfran settings to leanfran.toml ([embed.c]): '{old}' is '{new}' of [embed.c]"

run_meta do
  match ← parseText "[embed\n" with
  | .ok _ => throwError "no syntax error"
  | .error message => unless message.startsWith "leanfran.toml:1:7: error: " do throwError message
  match ← parseText "a = 1\na = 2\n" with
  | .ok _ => throwError "no duplicate key"
  | .error message => unless message.startsWith "leanfran.toml:2:1: error: " do throwError message

end LeanfranTest.Config
