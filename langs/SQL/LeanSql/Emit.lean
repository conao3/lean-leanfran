import Leanfran.Header
import LeanSql.Analyze

/-! The generated file of a list of definitions, and the data of its summary. -/

open Lean

namespace LeanSql.Emit

/-- The declared type of a parameter or a result. -/
def sqlType (dialect : Dialect) (scalar : BoundaryScalar) : String :=
  match dialect, scalar with
  | .postgresql, scalar => (Lower.pgType scalar).name
  | .sqlite, .string | .sqlite, .enumeration .. => "TEXT"
  | .sqlite, _ => "INTEGER"

private def leanType (type : BoundaryType) : String :=
  let name := match type.scalar with
    | .bool => "Bool"
    | .int16 => "Int16"
    | .int32 => "Int32"
    | .int64 => "Int64"
    | .string => "String"
    | .enumeration name _ => name
  if type.nullable then s!"Option {name}" else name

/-- A lowered definition with its parameters. -/
structure Function where
  params : Array Param
  lowered : LoweredFunc
  deriving Inhabited

def Function.json (f : Function) : Json :=
  let {lowered, params} := f
  let params := params.map fun p => Json.mkObj [("name", p.ident.raw), ("lean", leanType p.ty),
    ("sql", sqlType lowered.dialect p.ty.scalar), ("nullable", p.ty.nullable)]
  let result := Json.mkObj [("lean", leanType lowered.result), ("sql", sqlType lowered.dialect lowered.result.scalar),
    ("nullable", lowered.result.nullable)]
  .mkObj [("lean", lowered.leanName), ("name", lowered.sqlName.raw), ("params", .arr params), ("result", result),
    ("nodes", lowered.nodes), ("depth", lowered.depth), ("bytes", lowered.sql.utf8ByteSize)]

/-- Checks every name that a comment of the file contains. -/
def checkNames (names : Array Name) : Except String Unit :=
  for name in names do
    discard <| (validateCommentSafe name.toString).mapError fun reason => s!"the name {name.toString.quote}: {reason}"

/-- The start of a PostgreSQL file, which fails if `search_path` has another schema before `pg_catalog`.

    `IN` and `NULLIF` use the operator `=` that `search_path` finds, and SQL has no way to write its schema there. A check
    of the path covers them and the other operators. PostgreSQL finds the operators when it creates a function, so the
    check runs before the first one. The query has no row if the path is right. Otherwise it converts its message to
    `integer`, which is an error with the message. Its own functions, types and operators have the schema `pg_catalog`,
    because it also runs with the wrong path. It skips the schema of temporary tables, where PostgreSQL finds no
    operators. -/
def searchPathCheck : String :=
  "-- The names of the operators have no schema, so this query fails if another schema is before pg_catalog.\n\
  SELECT pg_catalog.concat('search_path has the schema ', s, ' before pg_catalog')::integer FROM (\
    SELECT s FROM pg_catalog.unnest(pg_catalog.current_schemas(true)) WITH ORDINALITY AS path(s, i) \
    WHERE NOT pg_catalog.starts_with(s::pg_catalog.text, 'pg_temp_'::pg_catalog.text) ORDER BY i LIMIT 1) AS first \
    WHERE s OPERATOR(pg_catalog.<>) 'pg_catalog'::pg_catalog.name;\n"

/-- The text of the file. It has only printable ASCII without the backslash, and line feeds. -/
def document (generator : String) (module : Name) (dialect : Dialect) (mode : Mode) (functions : Array Function) :
    Except String String := do
  let header : Leanfran.Header := {lang := "sql", generator, module? := some module.toString}
  let start := s!"-- {header.text}\n-- dialect: {dialect.name}; mode: {mode.name}\n{if mode == .function then searchPathCheck else ""}"
  let text := functions.foldl (init := start) fun out f =>
    s!"{out}-- Lean definition: {f.lowered.leanName}\n{f.lowered.sql}\n"
  if let some c := text.toList.find? fun c => c != '\n' && !isPlainChar c then
    throw s!"the output has the character U+{String.ofList (Nat.toDigits 16 c.toNat)}"
  return text

/-- The SQL of a definition, or the reason why it has none. -/
def lower (library : Library) (strip root : Name) (dialect : Dialect) (mode : Mode) :
    CoreM (Except String Function) := do
  if let .error reason := checkNames #[root] then return .error reason
  let compiled ← compile library strip root
  return do
    let fn ← compiled
    return {params := fn.params, lowered := ← lowerFunc dialect mode fn}

end LeanSql.Emit
