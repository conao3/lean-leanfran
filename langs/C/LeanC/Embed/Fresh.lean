import LeanC.Embed.Models
import LeanC.Link
import Leanfran.Embed.Types

open Lean System

/-! The check of the builds that include `leanfran.mk` or find the CMake package. Without the compiler,
`leanfran-check.sh` compares the text of the Lean blocks with the text that `sync` read, and reads it in
the way of `sourceText`. -/

namespace LeanC.Embed.Fresh

private def checkSupport := include_str "../../support/leanfran-check.sh"

def script := "leanfran-check.sh"

private def regexChar (c : Char) : String :=
  if "\\.^$*+?()[]{}|".contains c then s!"\\{c}" else c.toString

private def regexComponent (pattern : String) : String := Id.run do
  let mut rest := pattern.toList
  let mut out := ""
  while let c :: tail := rest do
    rest := tail
    if c == '*' then out := out ++ "[^/]*"
    else if c == '?' then out := out ++ "[^/]"
    else
      let items := tail.takeWhile (· != ']')
      if c == '[' && !items.isEmpty && tail.length > items.length then
        rest := tail.drop (items.length + 1)
        out := out ++ match items with
          | '!' :: items => s!"[^/{String.ofList items}]"
          | items => s!"[{String.ofList items}]"
      else out := out ++ regexChar c
  return out

/-- The regular expression of the relative paths that a pattern of `leanfran.toml` matches. -/
private def regex (pattern : String) : String := Id.run do
  let parts := relativeParts pattern
  let mut out := ""
  for (part, i) in parts.zipIdx do
    if part == "**" && i + 1 < parts.length then out := out ++ "([^/]+/)*"
    else out := out ++ regexComponent part ++ (if i + 1 < parts.length then "/" else "")
  return out

private def alternatives (patterns : Array String) : String :=
  if patterns.isEmpty then "^/$" else s!"^({"|".intercalate patterns.toList})$"

/-- The text after the first `/*` whose comment starts as a block does. -/
private def blockStart? (line : String) : Option String :=
  go ((line.splitOn "/*").drop 1)
where
  go : List String → Option String
    | [] => none
    | part :: rest =>
      if (part.dropWhile fun c => c == ' ' || c == '\t').startsWith "leanfran:lean" then some ("/*".intercalate (part :: rest))
      else go rest

private def lines (text : String) : List String :=
  let parts := text.splitOn "\n"
  (if parts.getLast? == some "" then parts.dropLast else parts).map fun line =>
    if line.endsWith "\r" then (line.dropEnd 1).toString else line

/-- The lines of a source that decide the Lean blocks: the comments of the blocks and the marks of the structs. -/
private def blockLines (text : String) : Array String := Id.run do
  let mut out := #[]
  let mut inside := false
  for full in lines text do
    if (full.splitOn "LF_STRUCT").length > 1 then out := out.push full
    let mut line := full
    let mut more := true
    while more do
      if !inside then
        match blockStart? line with
        | some text =>
          inside := true
          line := text
        | none => more := false
      if inside then
        match line.splitOn "*/" with
        | head :: tail@(_ :: _) =>
          out := out.push head
          line := "*/".intercalate tail
          inside := false
        | _ =>
          out := out.push line
          more := false
  return out

structure Sources where
  blocks : String
  whole : String
  out : String
  digest : String

private def hidden (path : String) : Bool :=
  (path.splitOn "/").any [".git", ".lake", ".leanfran"].contains

/-- The sources of the Lean blocks, with the files that the structs of `LF_STRUCT` are read from. -/
def sources (root : FilePath) (config : Config) (models : Models) : IO Sources := do
  let relative := fun (path : FilePath) => Leanfran.Embed.relativeTo root path
  let some out := relative config.out | throw <| IO.userError s!"{config.out} is not a directory of the project"
  let mut extra := #[]
  for path in models.inputs do
    let some file := relative path | continue
    if file == "compile_commands.json" || hidden file || s!"{file}/".startsWith s!"{out}/" then continue
    unless (← path.symlinkMetadata).type == .file do continue
    if (String.fromUTF8? (← IO.FS.readBinFile path)).isSome && !extra.contains file then extra := extra.push file
  let wholeFiles := (← filesFor root config.out config.leanFiles).filterMap relative ++ extra
  let blockFiles := ((← filesFor root config.out config.sources).filterMap relative).filter (!wholeFiles.contains ·)
  let files := (wholeFiles ++ blockFiles).toList.eraseDups.toArray
  let mut text := ""
  for file in files.qsort fun a b => a.toUTF8.data.toList < b.toUTF8.data.toList do
    let source ← IO.FS.readFile (root / file)
    let part := if wholeFiles.contains file then (lines source).toArray else blockLines source
    unless part.isEmpty do text := text ++ s!"== {file}\n" ++ String.join (part.toList.map (· ++ "\n"))
  return {
    blocks := alternatives (config.sources.map regex), out, digest := ← Leanfran.Embed.sha256 text
    whole := alternatives (config.leanFiles.map regex ++ extra.map fun file => String.join (file.toList.map regexChar))}

private def globChar (c : Char) : String :=
  if "\\*?[".contains c then s!"\\{c}" else c.toString

/-- The text of `leanfran-check.sh`. `clang` is true if reading the blocks and the functions needs clang, and
    `files` are the files that `sync` writes to the output directory. -/
def checkScript (generatorVersion : String) (root : FilePath) (sources : Sources) (clang : Bool) (files : Array String) :
    String :=
  let quote := fun (text : String) => shellFlags #[text]
  let set := fun (name value : String) => s!"{name}={quote value}\n"
  generatedConfig generatorVersion ++ set "root" root.toString ++ set "out" sources.out ++
    set "skipped" (s!"./{String.join (sources.out.toList.map globChar)}") ++
    set "blocks" sources.blocks ++ set "whole" sources.whole ++ set "digest" sources.digest ++
    set "needs_clang" (if clang then "1" else "0") ++ set "files" ("\n".intercalate files.toList) ++ checkSupport

end LeanC.Embed.Fresh
