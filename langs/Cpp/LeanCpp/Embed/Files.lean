import Init.System.IO

/-! The files that the patterns of `leanfran.toml` name. -/

open System

namespace LeanCpp.Embed

def pathParts (path : String) : List String :=
  (path.splitOn "/").filter (· != ".")

private def inClass (c : Char) : List Char → Bool
  | first :: '-' :: last :: rest => (first ≤ c && c ≤ last) || inClass c rest
  | first :: rest => first == c || inClass c rest
  | [] => false

/-- Whether `name` matches one component of a pattern with `*`, `?`, `[…]` and `[!…]`. -/
def matchComponent (pattern name : String) : Bool := Id.run do
  let chars := name.toList.toArray
  -- `matched[i]` is whether the pattern so far matches the first `i` characters.
  let mut matched := #[true] ++ chars.map (fun _ => false)
  let mut rest := pattern.toList
  while let token :: tail := rest do
    rest := tail
    if token == '*' then
      for i in [0:chars.size] do matched := matched.set! (i + 1) (matched[i]! || matched[i + 1]!)
      continue
    let mut accepts : Char → Bool := (· == token)
    if token == '?' then accepts := fun _ => true
    if token == '[' then
      let items := tail.takeWhile (· != ']')
      if !items.isEmpty && tail.length > items.length then
        rest := tail.drop (items.length + 1)
        accepts := match items with
          | '!' :: items => fun c => !inClass c items
          | _ => fun c => inClass c items
    matched := #[false] ++ chars.mapIdx fun i c => matched[i]! && accepts c
  return matched.back!

/-- A pattern and the patterns that it becomes when each leading `**` matches no directory. -/
private def withoutDirectories : List String → List (List String)
  | "**" :: next :: rest => ("**" :: next :: rest) :: withoutDirectories (next :: rest)
  | pattern => [pattern]

private partial def walk (dir : FilePath) (skip : FilePath → Bool) (patterns : List (List String)) :
    IO (Array FilePath) := do
  let patterns := (patterns.flatMap withoutDirectories).eraseDups
  let mut files := #[]
  for entry in ← dir.readDir do
    if skip entry.path || [".git", ".lake", ".leanfran"].contains entry.fileName then continue
    match (← entry.path.symlinkMetadata).type with
    | .file =>
      if patterns.any fun | [last] => matchComponent last entry.fileName | _ => false then
        files := files.push entry.path
    | .dir =>
      let inner := patterns.filterMap fun
        | "**" :: rest => some ("**" :: rest)
        | first :: next :: rest => if matchComponent first entry.fileName then some (next :: rest) else none
        | _ => none
      unless inner.isEmpty do files := files ++ (← walk entry.path skip inner)
    | _ => pure ()
  return files

/-- The files below `root` that a pattern names, in the order of their paths. Links and the directory `out` are left out. -/
def filesFor (root out : FilePath) (patterns : Array String) : IO (Array FilePath) := do
  let files ← walk root (· == out) (patterns.toList.map pathParts)
  return files.qsort fun a b => a.toString < b.toString

end LeanCpp.Embed
