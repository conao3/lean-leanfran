import Lean

namespace Leanfran.Doc

/-- Preserve indentation and internal blank lines. -/
def normalize (doc : String) : Array String :=
  let lines := (((doc.replace "\r\n" "\n").replace "\r" "\n").splitOn "\n").map fun line => line.trimAsciiEnd.toString
  ((lines.dropWhile String.isEmpty).reverse.dropWhile String.isEmpty).reverse.toArray

def docLines? (env : Lean.Environment) (declName : Lean.Name) : IO (Option (Array String)) := do
  return (← Lean.findDocString? env declName).map normalize

def lineComments (pre : String) (lines : Array String) : String :=
  String.intercalate "\n" (lines.toList.map fun line => pre ++ line)

/-- Break nested comment delimiters and overlapping triple quotes. -/
def escapeDelimiters (line : String) : String :=
  let line := (line.replace "/*" "/ *").replace "*/" "* /"
  if line.contains "\"\"\"" then line.replace "\"" "\\\"" else line

def blockComment (lines : Array String) : String :=
  String.intercalate "\n" (["/*"] ++ lines.toList.map escapeDelimiters ++ ["*/"])

end Leanfran.Doc
