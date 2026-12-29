import Leanfran.Config
import Leanfran.Module.Run
import Leanfran.Names

/-! What `leanfran generate` needs to know about a language. `Lean<X>.Cli` defines the `Backend` of the
language, and `Main.lean` lists them. -/

open Lean System

namespace Leanfran.Generate

open Leanfran.Config (Read failAt)

/-- An item of `modules`. -/
structure ModuleSpec where
  ref : Syntax
  name : Name
  roots? : Option (Array Name) := none
  glob : Option Bool := none
  as? : Option String := none
  bind : Array (Name × String) := #[]
  /-- The keys of `Backend.moduleKeys`, which replace those of the table. -/
  fields : List (String × Json) := []

/-- A `[[generate]]` table. -/
structure Entry where
  /-- Position of the table in the file, from 1. -/
  index : Nat
  ref : Syntax
  /-- Where to report an invalid `path`: its value, or the table without one. -/
  pathRef : Syntax
  lakeDir : FilePath
  outDir : FilePath
  /-- Empty for a backend that rejects `path`. -/
  path : String
  modules : Array ModuleSpec
  bind : Array (Name × String)
  roots : Array Name := #[]
  fields : List (String × Json) := []
  rejectSkipped : Bool := false
  tagKey? : Option String := none

/-- A Lean module of a table, after the expansion of the globs. -/
structure Module where
  name : Name
  roots : Array Name := #[]
  output : String
  bind : Array (Name × String)
  fields : List (String × Json) := []

/-- The fields of a table with those of a module in their place. -/
def Entry.fieldsWith (e : Entry) (own : List (String × Json)) : List (String × Json) :=
  (e.fields.filter fun (key, _) => own.all fun (name, _) => name != key) ++ own

/-- Whether a table has the key `path`. -/
inductive PathPolicy where
  | required
  /-- The reason follows "'path' is not supported for <lang>; ". -/
  | rejected (reason : String)

/-- Whether a table and its modules can have the key `bind`. -/
inductive BindPolicy where
  | allowed
  /-- The reason follows "'bind' is not supported for <lang>; ". -/
  | rejected (reason : String)

def PathPolicy.isRejected : PathPolicy → Bool
  | .required => false
  | .rejected _ => true

def BindPolicy.isRejected : BindPolicy → Bool
  | .allowed => false
  | .rejected _ => true

/-- A name that a program can define only once, so two tables of the language cannot share it. -/
structure Constant where
  /-- What the name denotes, such as "Ruby module". -/
  kind : String
  name : Entry → Module → String

structure Backend where
  lang : String
  pathPolicy : PathPolicy
  bindPolicy : BindPolicy
  allowRoots : Bool := true
  fieldKeys : Array String := #[]
  /-- The keys of `fieldKeys` that an item of `modules` can have too. -/
  moduleKeys : Array String := #[]
  typeGroup : Bool := true
  allowTagKey : Bool
  /-- Whether outputs that differ only in letter case collide. -/
  caseInsensitiveOutput : Bool
  constant? : Option Constant
  /-- Checks `path`, the `as` names and the `bind` targets of a table. -/
  validateEntry : Entry → Read Unit
  /-- Name of the generated code of a module, unless the table names it with `as`. -/
  defaultOutput : Name → String
  /-- Checks the name of the generated code of a module, with or without `as`. -/
  validateOutput : Module → Except String Unit
  outputOf : Entry → Module → Leanfran.Module.Output
  /-- The files and directories that belong to the modules of the table alone. A backend whose modules share
  a directory lists the files. -/
  ownedPaths : Entry → Array Module → Array FilePath := fun e modules => modules.map fun m => (outputOf e m).path
  /-- The `path` of the job of a module. -/
  jobPath? : Entry → Module → Option String
  /-- The keys of the job of a module that only this language has. The array holds all modules of the table. -/
  jobFields : Entry → Array Module → Module → List (String × Json)
  /-- Runs for each table after its modules are generated without an error. -/
  afterBatch : Entry → Array Module → IO Unit := fun _ _ => pure ()

/-- Checks the `as` names of a table. -/
def Entry.checkNames (e : Entry) (valid : String → Bool) (message : String → String) : Read Unit :=
  for spec in e.modules do
    if let some name := spec.as? then
      unless valid name do failAt spec.ref (message name)

/-- Checks the `bind` targets of a table and of its modules. -/
def Entry.checkBindings (e : Entry) (valid : String → Bool) (message : String → String) : Read Unit :=
  for (_, target) in e.bind ++ e.modules.flatMap (·.bind) do
    unless valid target do failAt e.ref (message target)

/-- A single file per module with no shared types. Validate the options with the batch reader
even during config check, before loading the Lake package. `moduleKeys` are the keys that an item of `modules`
can have in the place of those of its table, and `validate` checks the options of a job further. -/
def fileBackend (language : Leanfran.Module.Language α) (extension : String) (moduleKeys : Array String := #[])
    (validate : α → Except String Unit := fun _ => pure ()) : Backend := {
  lang := language.lang
  pathPolicy := .rejected "each module writes a standalone file"
  bindPolicy := .rejected "modules do not import generated types"
  allowTagKey := false
  allowRoots := true
  fieldKeys := language.keys
  moduleKeys
  typeGroup := false
  caseInsensitiveOutput := true
  constant? := none
  validateEntry := fun e => do
    let read (ref : Syntax) (fields : List (String × Json)) : Read α := do
      let data := do
        let data ← language.read {} (← Leanfran.Module.Fields.ofJson (Json.mkObj fields))
        validate data
        return data
      match data with
      | .ok data => pure data
      | .error message => failAt ref message
    if moduleKeys.isEmpty then discard <| read e.ref e.fields
    for spec in e.modules do
      let data ← read (if spec.fields.isEmpty then e.ref else spec.ref) (e.fieldsWith spec.fields)
      let roots := spec.roots?.getD e.roots
      if let .error message := language.check {module := spec.name, roots, data} then
        failAt spec.ref message
  defaultOutput := fun name =>
    "_".intercalate (name.components.map fun c => snakeCase (sanitize (componentString c)))
  validateOutput := fun m =>
    unless !m.output.isEmpty && m.output.toList.all (fun c => c.isAlphanum || "_-".contains c) do
      throw s!"invalid {language.lang} output name '{m.output}'"
  outputOf := fun e m => .file (e.outDir / (m.output ++ extension))
  jobPath? := fun _ _ => none
  jobFields := fun e _ m => e.fieldsWith m.fields }

end Leanfran.Generate
