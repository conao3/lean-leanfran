import Leanfran.Embed
import LeanGo.EmitGo
import LeanGo.Host

open Lean System Leanfran.Embed

namespace LeanGo.Embed

def goModule : String := "github.com/conao3/leanfran-go"

def tool : String := s!"{goModule}/cmd/leanfran-go"

def goLibSource : String := include_str "../lean/LeanGoLib/Go.lean"

def lakefile : String :=
  "name = \"leanfran-go-workspace\"\n" ++
  "defaultTargets = [\"LeanGoEmbed\", \"LeanGoModels\", \"LeanGoCsimp\"]\n" ++
  "\n[[lean_lib]]\nname = \"LeanGoEmbed\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanGoModels\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanGoCsimp\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanGoLib\"\n" ++
  "\n[[lean_lib]]\nname = \"LeanGoModel\"\n" ++
  "\n[[lean_lib]]\nname = \"Proofs\"\n"

def paths (ctx : Context) : Array String :=
  ((ctx.settings.config.getObjValAs? (Array String) "paths").toOption).getD #["."]

def moduleDir (ctx : Context) : FilePath := ctx.root / (paths ctx)[0]!

def ready (ctx : Context) : IO (Except Failure Unit) := do
  for path in paths ctx do
    unless ← (ctx.root / path).isDir do
      return .error (.content s!"{Leanfran.Config.fileName} [embed.go] paths: expected a directory: {path}")
    if (← Project.findUp "go.mod" (← IO.FS.realPath (ctx.root / path))).isNone then
      return .error (.content s!"no go.mod in {path} or a directory above it; set the paths of [embed.go] in {Leanfran.Config.fileName} to directories of the Go module")
  return .ok ()

def launch (version : String) : Host.Launch := fun ctx => do
  let install := s!"in your Go project, run `go get -tool {tool}` with the Go module version that matches this compiler"
  match ← (IO.Process.output {cmd := "go", args := #["tool", "-n", tool], cwd := some (moduleDir ctx)}).toBaseIO with
  | .error error => return .error (.environment s!"could not run Go ({error}); put Go on PATH, then {install}")
  | .ok out =>
    unless out.exitCode == 0 do
      return .error (.environment s!"could not load the leanfran-go module tool; {install}" out.stderr)
    let list ← IO.Process.output {cmd := "go", args := #["list", "-m", "-f", "{{.Dir}}", goModule], cwd := some (moduleDir ctx)}
    if list.exitCode == 0 then
      if let .ok text ← (IO.FS.readFile (FilePath.mk list.stdout.trimAscii.toString / "leanfran.go")).toBaseIO then
        let found := (text.splitOn "\n").findSome? fun line =>
          ((line.dropPrefix? "const Version = \"").bind (·.toString.dropSuffix? "\"")).map (·.toString)
        unless found == some version do
          return .error (Host.mismatch goModule version s!"go get -tool {tool}@v{version}" found)
    return .ok ("go", #["-C", (moduleDir ctx).toString, "tool", tool])

def goQuote (text : String) : String :=
  "\"" ++ String.join (text.toList.map fun
    | '"' => "\\\""
    | '\\' => "\\\\"
    | '\n' => "\\n"
    | '\t' => "\\t"
    | '\r' => "\\r"
    | c => c.toString) ++ "\""

def gofmt (source : String) : IO (Except Failure String) := do
  let child ← match ← (IO.Process.spawn {cmd := "gofmt", stdin := .piped, stdout := .piped, stderr := .piped}).toBaseIO with
    | .ok child => pure child
    | .error error => return .error (.environment s!"could not run gofmt: {error}")
  let (stdin, child) ← child.takeStdin
  stdin.putStr source
  stdin.flush
  let stdout ← IO.asTask child.stdout.readToEnd Task.Priority.dedicated
  let stderr ← child.stderr.readToEnd
  let stdout ← IO.ofExcept stdout.get
  unless (← child.wait) == 0 do return .error (.environment s!"gofmt: {stderr}")
  return .ok stdout

structure Model where
  id : String
  dir : String
  package : String
  function : String
  params : Array String
  spec : String
  requires : String
  checks : Array (String × String)
  valid : Bool
  deriving Inhabited

def Model.path (m : Model) : String := (m.id.dropEnd (m.function.length + 1)).toString

def Model.ofFunction (f : Function) : Except String Model := do
  let d := f.data
  let checks ← (← d.getObjValAs? (Array (Array String)) "checks").mapM fun
    | #[label, name] => pure (label, name)
    | _ => throw "expected [label, name]"
  return {
    id := f.id, dir := ← d.getObjValAs? String "dir", package := ← d.getObjValAs? String "package"
    function := ← d.getObjValAs? String "function", params := ← d.getObjValAs? (Array String) "params", spec := ← d.getObjValAs? String "spec"
    requires := (d.getObjValAs? String "requires").toOption.getD "", checks
    valid := !(d.getObjVal? "error").toBool}

/-- The Go function of a spec for the tests, which do not run the functions that replace specs. -/
def wrapper (module : String) (summary : Json) (exported : Bool) (name : String) : String :=
  let row? (key : String) :=
    let rows := ((summary.getObjValAs? (Array Leanfran.Module.Function) key).toOption).getD #[]
    (rows.find? fun f => f.lean == s!"{module}.{name}" || f.lean == name).map (·.name)
  match row? "specs" with
  | some name => (if exported then "LeanfranSpec" else "lfSpec") ++ name
  | none => (row? "public").getD ""

def testSource (modules : Array (String × String)) (pkg : String) (models : Array Model) (summaries : Summaries)
    (generatorVersion : String) : String := Id.run do
  let mut imports : Array (String × String) := #[]
  let mut cases := ""
  let mut testerNeeded := false
  for m in models do
    let summary := ((summaries.find? (·.1 == m.spec)).map (·.2)).getD Json.null
    let wrapper := wrapper (((modules.find? (·.1 == m.spec)).map (·.2)).getD "") summary (m.path != m.spec)
    let names := (if m.requires.isEmpty then #[] else #[m.requires]) ++ m.checks.map (·.2)
    let missing := names.find? (wrapper · == "")
    let specPackage := (summary.getObjValAs? String "package").toOption.getD ""
    cases := cases ++ s!"\tt.Run({goQuote m.function}, func(t *testing.T) \{\n"
    if let some missing := missing then
      cases := cases ++ s!"\t\tt.Fatal({goQuote s!"no generated Go function for Lean spec {m.spec}:{missing}"})\n"
    else if specPackage == "main" && m.path != m.spec then
      cases := cases ++ s!"\t\tt.Fatal({goQuote s!"cannot import spec from command package {m.spec}"})\n"
    else
      testerNeeded := true
      let mut pre := ""
      if m.path != m.spec then
        let alias ← match imports.find? (·.1 == m.spec) with
          | some (_, alias) => pure alias
          | none =>
            let alias := s!"spec{imports.size}"
            imports := imports.push (m.spec, alias)
            pure alias
        pre := alias ++ "."
      cases := cases ++ s!"\t\tleanfrantest.Check(t, leanfrantest.Model\{Name: {goQuote m.id}, Spec: {goQuote m.spec}, Function: {m.function},\n"
      unless m.params.isEmpty do
        cases := cases ++ s!"\t\t\tParams: []string\{{", ".intercalate (m.params.map goQuote).toList}},\n"
      unless m.requires.isEmpty do
        cases := cases ++ s!"\t\t\tRequires: {pre}{wrapper m.requires},\n"
      for (label, name) in m.checks do
        if label == "refines" then cases := cases ++ s!"\t\t\tRefines: {pre}{wrapper name},\n"
      let ensures := m.checks.filter (·.1 != "refines")
      unless ensures.isEmpty do
        cases := cases ++ s!"\t\t\tOrder: []string\{{", ".intercalate (ensures.map (goQuote ·.1)).toList}},\n"
        cases := cases ++ "\t\t\tEnsures: map[string]any{\n"
        for (label, name) in ensures do
          cases := cases ++ s!"\t\t\t\t{goQuote label}: {pre}{wrapper name},\n"
        cases := cases ++ "\t\t\t},\n"
        cases := cases ++ "\t\t\tNames: map[string]string{\n"
        for (label, name) in ensures do
          cases := cases ++ s!"\t\t\t\t{goQuote label}: {goQuote name},\n"
        cases := cases ++ "\t\t\t},\n"
      cases := cases ++ "\t\t})\n"
    cases := cases ++ "\t})\n"
  let mut source := s!"{LeanGo.generatedLine generatorVersion}\npackage {pkg}\n\nimport (\n\t\"testing\"\n"
  if testerNeeded then source := source ++ "\t\"github.com/conao3/leanfran-go/leanfrantest\"\n"
  for (path, alias) in imports.qsort (·.1 < ·.1) do
    source := source ++ s!"\t{alias} {goQuote path}\n"
  return source ++ s!")\n\nfunc TestLeanfranModels(t *testing.T) \{\n{cases}}\n"

/-- The functions of a package that set the variables of the packages of other blocks: the import path of the block,
    the variable and the function. -/
def implSource (pkg path : String) (impls : Array (String × String × Host)) (generatorVersion : String) : String :=
  let blocks := (impls.map (·.1)).toList.eraseDups.toArray.qsort (· < ·)
  let types := (impls.flatMap (·.2.2.packages)).toList.eraseDups.toArray.filter (fun p => p != path && !blocks.contains p)
  let aliases := blocks.mapIdx (fun i p => (p, s!"spec{i}")) ++
    (types.qsort (· < ·)).mapIdx (fun i p => (p, s!"type{i}"))
  let names : Aliases := {current := path, aliases}
  let sets := impls.map fun (block, name, host) =>
    s!"\t{names.type (block ++ "." ++ name)} = {host.literal names host.name}\n"
  let body := String.join sets.toList
  let imports := aliases.filter fun (_, alias) => (body.splitOn (alias ++ ".")).length > 1
  let imports := (imports.map fun (p, alias) => s!"\t{alias} {goQuote p}\n").toList ++
    if (body.splitOn "leanfran.MapSlice").length > 1 then [s!"\t{goQuote goModule}\n"] else []
  s!"{LeanGo.generatedLine generatorVersion}\npackage {pkg}\n\nimport (\n{String.join imports})\n\nfunc init() \{\n{body}}\n"

/-- The variables that the packages of the blocks have for functions of other packages. -/
def implementations (summaries : Summaries) : Array (String × String × Host) :=
  summaries.flatMap fun (block, summary) =>
    let rows := ((summary.getObjValAs? (Array Json) "implementations").toOption).getD #[]
    rows.filterMap fun row => do
      let host ← (row.getObjValAs? String "extern").toOption >>= Host.parse?
      return (block, ← (row.getObjValAs? String "name").toOption, host)

def extraOutputs (generatorVersion : String) (_ : Context) (_ : Unit) (scan : Scan) (summaries : Summaries) :
    IO (Except Failure (Array ProjectFile)) := do
  let mut packages : Array (String × String × Array Model) := #[]
  for f in scan.functions do
    let m ← match Model.ofFunction f with
      | .ok m => pure m
      | .error message => return .error (.environment s!"{f.id}: invalid function data: {message}")
    unless m.valid && scan.blocks.any (·.name == m.spec) do continue
    match packages.findIdx? (·.1 == m.path) with
    | some i => packages := packages.modify i fun (path, dir, models) => (path, dir, models.push m)
    | none => packages := packages.push (m.path, m.dir, #[m])
  let modules := scan.blocks.map fun b => (b.name, b.module)
  let mut files := #[]
  for (_, dir, models) in packages do
    let pkg := models[0]!.package
    let text ← match ← gofmt (testSource modules pkg models summaries generatorVersion) with
      | .ok text => pure text
      | .error failure => return .error failure
    let path := if dir == "." then "leanfran_model_test.go" else s!"{dir}/leanfran_model_test.go"
    files := files.push {path, text}
  let impls := implementations summaries
  for (path, dir, models) in packages do
    let own := impls.filter (·.2.2.path == path)
    if own.isEmpty then continue
    let text ← match ← gofmt (implSource models[0]!.package path own generatorVersion) with
      | .ok text => pure text
      | .error failure => return .error failure
    files := files.push {path := if dir == "." then "leanfran_impl_gen.go" else s!"{dir}/leanfran_impl_gen.go", text}
  return .ok files

def backend (version generatorVersion : String) : Backend := {
  lang := "go", generatorVersion, State := Unit
  projectFile? := some "go.mod", ready
  scan := Host.scan (launch version) version generatorVersion
  translate := Host.translate (launch version) version generatorVersion
  lakefile, supportFiles := #[{path := "LeanGoLib/Go.lean", text := goLibSource}]
  csimp := "LeanGoCsimp"
  ownedDirs := #["LeanGoEmbed"], verificationDir := "."
  columnUnit := .byte
  generate := fun ctx _ _ blocks => Batch.run #[] ctx blocks
  extraOutputs := extraOutputs generatorVersion}

end LeanGo.Embed
