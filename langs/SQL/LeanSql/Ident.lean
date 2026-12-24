import Leanfran.Names
import LeanSql.PgCatalog

/-! Dialects, modes and the identifiers of the generated SQL. -/

namespace LeanSql

inductive Dialect where
  | postgresql
  | sqlite
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def Dialect.name : Dialect → String
  | .postgresql => "postgresql"
  | .sqlite => "sqlite"

inductive Mode where
  | function
  | check
  | expr
  deriving BEq, DecidableEq, Hashable, Inhabited, Repr

def Mode.name : Mode → String
  | .function => "function"
  | .check => "check"
  | .expr => "expr"

/-- The keywords of PostgreSQL 18 whose `catcode` is `R`, `T` or `C`. -/
def postgresKeywords : List String := [
  "all", "analyse", "analyze", "and", "any", "array", "as", "asc", "asymmetric", "authorization", "between", "bigint",
  "binary", "bit", "boolean", "both", "case", "cast", "char", "character", "check", "coalesce", "collate", "collation",
  "column", "concurrently", "constraint", "create", "cross", "current_catalog", "current_date", "current_role",
  "current_schema", "current_time", "current_timestamp", "current_user", "dec", "decimal", "default", "deferrable",
  "desc", "distinct", "do", "else", "end", "except", "exists", "extract", "false", "fetch", "float", "for", "foreign",
  "freeze", "from", "full", "grant", "greatest", "group", "grouping", "having", "ilike", "in", "initially", "inner",
  "inout", "int", "integer", "intersect", "interval", "into", "is", "isnull", "join", "json", "json_array",
  "json_arrayagg", "json_exists", "json_object", "json_objectagg", "json_query", "json_scalar", "json_serialize",
  "json_table", "json_value", "lateral", "leading", "least", "left", "like", "limit", "localtime", "localtimestamp",
  "merge_action", "national", "natural", "nchar", "none", "normalize", "not", "notnull", "null", "nullif", "numeric",
  "offset", "on", "only", "or", "order", "out", "outer", "overlaps", "overlay", "placing", "position", "precision",
  "primary", "real", "references", "returning", "right", "row", "select", "session_user", "setof", "similar",
  "smallint", "some", "substring", "symmetric", "system_user", "table", "tablesample", "then", "time", "timestamp",
  "to", "trailing", "treat", "trim", "true", "union", "unique", "user", "using", "values", "varchar", "variadic",
  "verbose", "when", "where", "window", "with", "xmlattributes", "xmlconcat", "xmlelement", "xmlexists", "xmlforest",
  "xmlnamespaces", "xmlparse", "xmlpi", "xmlroot", "xmlserialize", "xmltable"]

/-- The keywords of SQLite that are reserved or have a meaning inside an expression or a trigger. -/
def sqliteKeywords : List String := [
  "abort", "add", "alter", "attach", "autoincrement", "begin", "by", "cascade", "commit", "delete", "detach", "drop",
  "escape", "except", "exclusive", "exists", "explain", "fail", "for", "foreign", "from", "full", "glob", "group",
  "having", "if", "ignore", "immediate", "in", "index", "indexed", "inner", "insert", "instead", "intersect", "into",
  "is", "isnull", "join", "left", "like", "limit", "match", "natural", "not", "nothing", "notnull", "null", "of", "offset",
  "on", "or", "order", "outer", "plan", "pragma", "primary", "query", "raise", "recursive", "references", "regexp",
  "reindex", "release", "rename", "replace", "restrict", "returning", "right", "rollback", "savepoint", "select",
  "set", "table", "temp", "temporary", "then", "to", "transaction", "trigger", "union", "unique", "update", "using",
  "vacuum", "values", "view", "virtual", "when", "where", "window", "with", "without"]

/-- The system columns of PostgreSQL and the names of SQLite's rowid. -/
def systemColumns : List String :=
  ["xmin", "xmax", "cmin", "cmax", "ctid", "tableoid", "oid", "rowid", "_rowid_"]

/-- The longest identifier that PostgreSQL does not truncate, in bytes. -/
def maxIdentBytes : Nat := 63

/-- An identifier that both dialects accept. `Ident.mkValid` is the only way to make one. -/
structure Ident where
  private mk ::
  raw : String
  deriving BEq, DecidableEq, Hashable, Repr

instance : Inhabited Ident := ⟨⟨"x"⟩⟩

instance : ToString Ident := ⟨Ident.raw⟩

def Ident.mkValid (raw : String) : Except String Ident := do
  let head :: tail := raw.toList | throw "an SQL identifier must not be empty"
  let lower (c : Char) : Bool := 'a' ≤ c && c ≤ 'z'
  let digit (c : Char) : Bool := '0' ≤ c && c ≤ '9'
  if systemColumns.contains raw.toLower then throw s!"{raw.quote} is the name of a system column"
  unless lower head do throw s!"the SQL identifier {raw.quote} must start with a letter from a to z"
  unless tail.all fun c => lower c || digit c || c == '_' do
    throw s!"the SQL identifier {raw.quote} must have only the characters a-z, 0-9 and _"
  if raw.utf8ByteSize > maxIdentBytes then
    throw s!"the SQL identifier {raw.quote} has {raw.utf8ByteSize} bytes; the limit is {maxIdentBytes}"
  if postgresKeywords.contains raw || sqliteKeywords.contains raw then throw s!"{raw.quote} is an SQL keyword"
  return ⟨raw⟩

/-- Accepts an identifier as the name of a function of PostgreSQL. A parameter can have any name. -/
def Ident.checkFunctionName (id : Ident) : Except String Unit := do
  if postgresCatalogFunctions.contains id.raw then
    throw s!"the name of the function: {id.raw.quote}: shadows a PostgreSQL pg_catalog built-in function"

/-- The snake case form of a Lean name. -/
def Ident.fromLean (raw : String) : Except String Ident := Ident.mkValid (Leanfran.snakeCase raw)

def Ident.render : Dialect → Ident → String
  | .postgresql, id => "\"" ++ id.raw ++ "\""
  | .sqlite, id => "[" ++ id.raw ++ "]"

/-- Printable ASCII except the backslash, which some settings of PostgreSQL read as an escape. -/
def isPlainChar (c : Char) : Bool := 0x20 ≤ c.toNat && c.toNat ≤ 0x7E && c != '\\'

/-- Accepts a text that stays inside a `--` comment. -/
def validateCommentSafe (s : String) : Except String String :=
  match s.toList.find? (!isPlainChar ·) with
  | some c => throw s!"the character U+{String.ofList (Nat.toDigits 16 c.toNat)} is not allowed in an SQL comment"
  | none => return s

end LeanSql
