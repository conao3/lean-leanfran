import Lean
import Leanfran.Names

open Lean System
open Leanfran (snakeCase componentString)

namespace LeanCpp

def cppKeywords : Array String := #[
  "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break",
  "case", "catch", "char", "char8_t", "char16_t", "char32_t", "class", "compl", "concept",
  "const", "consteval", "constexpr", "constinit", "const_cast", "continue", "co_await",
  "co_return", "co_yield", "decltype", "default", "delete", "do", "double", "dynamic_cast",
  "else", "enum", "explicit", "export", "extern", "false", "float", "for", "friend", "goto",
  "if", "inline", "int", "long", "mutable", "namespace", "new", "noexcept", "not", "not_eq",
  "nullptr", "operator", "or", "or_eq", "private", "protected", "public", "register",
  "reinterpret_cast", "requires", "return", "short", "signed", "sizeof", "static",
  "static_assert", "static_cast", "struct", "switch", "template", "this", "thread_local",
  "throw", "true", "try", "typedef", "typeid", "typename", "union", "unsigned", "using",
  "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
  "final", "override", "import", "module",
  "linux", "unix", "major", "minor", "makedev", "errno", "stdin", "stdout", "stderr", "assert",
  "min", "max", "NULL", "EOF", "I"
]

def validIdentifier (s : String) : Bool :=
  match s.toList with
  | [] => false
  | c :: cs =>
    let isAsciiAlpha (x : Char) := ('a' ≤ x && x ≤ 'z') || ('A' ≤ x && x ≤ 'Z')
    let isAsciiAlnum (x : Char) := isAsciiAlpha x || ('0' ≤ x && x ≤ '9')
    if !(isAsciiAlpha c || c == '_') then false
    else if !cs.all (fun x => isAsciiAlnum x || x == '_') then false
    else if (s.splitOn "__").length > 1 then false
    else if c == '_' && (match cs with | d :: _ => ('A' ≤ d && d ≤ 'Z') || d == '_' | [] => true) then false
    else !cppKeywords.contains s

/-- C++ reserves the names that start with `_` in the global namespace, so only the inner parts can start with it. -/
def validNamespace (s : String) : Bool :=
  if s.isEmpty then false
  else
    let parts := s.splitOn "::"
    match parts with
    | [] => false
    | first :: _ =>
      first != "std" && first != "leanfran" && !first.startsWith "_" && parts.all validIdentifier

def validHeaderPath (s : String) : Bool :=
  if s.isEmpty || (FilePath.mk s).isAbsolute then false
  else if s.any (fun c => c == '"' || c == '\\' || c == '\n' || c == '\r' || c == '\x00' || c == '<' || c == '>') then false
  else
    let parts := s.splitOn "/"
    if parts.any (fun p => p.isEmpty || p == ".") then false
    else s.endsWith ".hpp" || s.endsWith ".hh" || s.endsWith ".hxx" || s.endsWith ".h"

def validBinding (s : String) : Bool :=
  match s.splitOn "#" with
  | [header, ns] => validHeaderPath header && validNamespace ns
  | _ => false

/-- Letters and digits in groups that a single `_` separates. -/
def snakeIdent (s : String) : String :=
  let s := "_".intercalate ((Leanfran.camelParts s).map snakeCase)
  if s.isEmpty || s.front.isDigit then "x" ++ s else s

/-- The files and the last part of the namespace of a module without a name in the settings. -/
def outputName (module : Name) : String :=
  let base := snakeIdent (componentString module)
  if validIdentifier base then base else s!"m_{base}"

def camelIdent (s : String) : String :=
  let s := Leanfran.capitalizeIdent s
  if s.isEmpty || !s.front.isAlpha then "X" ++ s else s

/-- `base`, or `base_2`, `base_3`, … when it is used or a word of C++ or a macro. -/
def choose (base : String) (used : String → Bool) (separator := "_") : String := Id.run do
  let used (n : String) := cppKeywords.contains n || used n
  if !used base then return base
  let mut i := 2
  while used s!"{base}{separator}{i}" do i := i + 1
  return s!"{base}{separator}{i}"

end LeanCpp
