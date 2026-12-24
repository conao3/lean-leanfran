/-! The names of Dart that generated code must not declare, and the checks of names from the user. -/

namespace LeanDart

/-- Words that are never identifiers. -/
def reservedWords : List String :=
  ["assert", "break", "case", "catch", "class", "const", "continue", "default", "do", "else", "enum", "extends",
    "false", "final", "finally", "for", "if", "in", "is", "new", "null", "rethrow", "return", "super", "switch",
    "this", "throw", "true", "try", "var", "void", "while", "with"]

/-- Built-in identifiers, which cannot name a type or an import prefix, and the words that asynchronous code reserves. -/
def builtInIdentifiers : List String :=
  ["abstract", "as", "async", "await", "base", "covariant", "deferred", "dynamic", "export", "extension", "external",
    "factory", "Function", "get", "hide", "implements", "import", "interface", "late", "library", "mixin", "of", "on",
    "operator", "part", "required", "sealed", "set", "show", "static", "sync", "type", "typedef", "when", "yield"]

/-- The members of `Object`, which every class has. -/
def objectMembers : List String := ["hashCode", "noSuchMethod", "runtimeType", "toString"]

/-- The names that generated code and the translation of models read as those of `dart:core` and the package. -/
def interpretedNames : List String :=
  ["int", "BigInt", "bool", "String", "List", "Object", "Null", "identical", "LeanModel", "LeanEnsure", "leanNat",
    "LeanBlock", "LeanPair", "LeanSome", "LeanUnit", "LeanChar", "LeanBytes", "LeanExcept", "LeanOk", "LeanErr",
    "Lean", "ValidationException", "StaleBlockException", "LeanIOException", "LeanPanicException"]

/-- Whether a declaration of generated code cannot have the name. -/
def isReserved (s : String) : Bool :=
  reservedWords.contains s || builtInIdentifiers.contains s || objectMembers.contains s || interpretedNames.contains s

private def isLower (c : Char) : Bool := 'a' ≤ c && c ≤ 'z'

private def isUpper (c : Char) : Bool := 'A' ≤ c && c ≤ 'Z'

private def isDigit (c : Char) : Bool := '0' ≤ c && c ≤ '9'

private def isWord (c : Char) : Bool := isLower c || isUpper c || isDigit c || c == '_'

/-- The stem of a generated file: `[a-z][a-z0-9_]*`, not a reserved word. -/
def validOutput (s : String) : Bool :=
  match s.toList with
  | c :: cs => isLower c && cs.all (fun c => isLower c || isDigit c || c == '_') && !reservedWords.contains s
  | [] => false

/-- The public class of a generated library. -/
def validFacade (s : String) : Bool :=
  match s.toList with
  | c :: cs => isUpper c && cs.all isWord && !isReserved s
  | [] => false

private def validPackage (s : String) : Bool :=
  match s.toList with
  | c :: cs => (isLower c || isUpper c || c == '_') && cs.all isWord
  | [] => false

/-- A segment of dots alone is only `.` or `..`. -/
private def validSegment (s : String) : Bool :=
  !s.isEmpty && (s.toList.all fun c => isWord c || c == '.' || c == '-') &&
    (s == "." || s == ".." || s.toList.any (· != '.'))

/-- Path segments that end with a nonempty stem and `.dart`. -/
private def validFile (segments : List String) : Bool :=
  segments.all validSegment && segments.getLast?.any fun file => file.endsWith ".dart" && file != ".dart"

/-- A library that generated code can import: `package:<package>/<path>.dart` or a relative URI. -/
def validBinding (s : String) : Bool :=
  match s.splitOn ":" with
  | [path] => validFile (path.splitOn "/")
  | ["package", path] =>
    match path.splitOn "/" with
    | package :: segments =>
      validPackage package && validFile segments && segments.all fun s => s != "." && s != ".."
    | [] => false
  | _ => false

end LeanDart
