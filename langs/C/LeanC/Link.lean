import Lean
import Leanfran.Header

open Lean System

namespace LeanC

def generatedLine (generatorVersion : String) (module? : Option Name := none) : String :=
  ({lang := "c", generator := generatorVersion, module? := module?.map (·.toString)} : Leanfran.Header).text

def generatedC (generatorVersion : String) (module? : Option Name := none) : String :=
  s!"/* {generatedLine generatorVersion module?} */\n"

def generatedLean (generatorVersion : String) (module? : Option Name := none) : String :=
  s!"-- {generatedLine generatorVersion module?}\n"

def generatedConfig (generatorVersion : String) : String :=
  s!"# {generatedLine generatorVersion}\n"

def sharedLibrary (cPrefix : String) : String :=
  s!"lib{cPrefix}.{if Platform.isOSX then "dylib" else "so"}"

private def shellQuote (arg : String) : String :=
  "'" ++ arg.replace "'" "'\\''" ++ "'"

def shellFlags (args : Array String) : String :=
  " ".intercalate (args.toList.map shellQuote)

private def pkgFlags (args : Array String) : String :=
  " ".intercalate (args.toList.map fun arg =>
    let escaped := arg.replace "\\" "\\\\" |>.replace "\"" "\\\""
    "\"" ++ escaped ++ "\"")

def cmakeQuote (arg : String) : String :=
  Id.run do
    let mut equals := ""
    while arg.contains s!"]{equals}]" do
      equals := equals ++ "="
    return s!"[{equals}[{arg}]{equals}]"

private def withoutLeanLibraries (flags : List String) : List String :=
  flags.filter fun flag => ![
    "-Wl,--start-group", "-Wl,--end-group", "-lleancpp", "-lLean", "-lStd", "-lInit", "-lleanrt",
    "-lLeanExport", "-lLake", "-lLake_shared", "-Wl,-Bsymbolic"].contains flag

private def group (flags : Array String) : Array String :=
  if Platform.isOSX then flags else #["-Wl,--start-group"] ++ flags ++ #["-Wl,--end-group"]

structure LinkFlags where
  leanLibDir : FilePath
  staticFlags : Array String

def linkFlags (leanPrefix : FilePath) (flags : String) (withLean withStd : Bool) : Except String LinkFlags := do
  let leanLibDir := leanPrefix / "lib" / "lean"
  let [_, suffix] := flags.splitOn s!" -L {leanLibDir} "
    | throw "could not read Lean's library search path from leanc --print-ldflags"
  let runtime := withoutLeanLibraries (suffix.trimAscii.toString.splitOn " " |>.filter (!·.isEmpty))
  let core := #["-lInit", "-lleanrt"]
  let libs := if withLean then group (#["-lleancpp", "-lLean", "-lStd"] ++ core) else
    (if withStd then #["-lStd"] else #[]) ++ group core
  return {leanLibDir, staticFlags :=
    #[s!"-L{leanLibDir}", s!"-L{leanPrefix / "lib"}"] ++ libs ++ runtime.toArray}

def LinkFlags.sharedFlags (flags : LinkFlags) : Array String :=
  #[s!"-L{flags.leanLibDir}", s!"-Wl,-rpath,{flags.leanLibDir}", "-lleanshared", "-pthread"]

private def makeFlags (args : Array String) : String :=
  (shellFlags args).replace "$" "$$" |>.replace "#" "\\#"

private def pkgConfig (name version : String) (cflags libs : Array String) : String :=
  s!"Name: {name}\nDescription: Lean C bindings for {name}\nVersion: {version}\n" ++
    s!"Cflags: {pkgFlags cflags}\nLibs: {pkgFlags libs}\n"

private def cmakeTarget (target lib : String) (dependencies : Array String) (installDir : FilePath) : String :=
  let kind := if lib.endsWith ".a" then "STATIC" else "SHARED"
  let isSearchFlag := fun (arg : String) => arg.startsWith "-L" || arg.startsWith "-Wl,-rpath,"
  let cmakeArgs := fun (args : Array String) => " ".intercalate (args.toList.map cmakeQuote)
  s!"if(NOT TARGET {target})\n  add_library({target} {kind} IMPORTED)\n" ++
    s!"  set_target_properties({target} PROPERTIES\n" ++
    s!"    IMPORTED_LOCATION {cmakeQuote (installDir / lib).toString}\n" ++
    s!"    INTERFACE_INCLUDE_DIRECTORIES {cmakeQuote installDir.toString})\n" ++
    s!"  target_link_options({target} INTERFACE {cmakeArgs (dependencies.filter isSearchFlag)})\n" ++
    s!"  target_link_libraries({target} INTERFACE {cmakeArgs (dependencies.filter (!isSearchFlag ·))})\nendif()\n"

def writeLinkFiles (generatorVersion : String) (out : FilePath) (cPrefix lib version : String) (dependencies : Array String)
    (installDir : FilePath := out) : IO Unit := do
  let generated := generatedConfig generatorVersion
  let libs := #[(installDir / lib).toString] ++ dependencies
  let cflags := #[s!"-I{installDir}"]
  IO.FS.writeFile (out / s!"{cPrefix}.pc") (generated ++ pkgConfig cPrefix version cflags libs)
  let makePrefix := cPrefix.toUpper
  IO.FS.writeFile (out / s!"{cPrefix}.mk") <|
    generated ++ s!"{makePrefix}_CFLAGS := {makeFlags cflags}\n{makePrefix}_LDLIBS := {makeFlags libs}\n"
  IO.FS.writeFile (out / s!"{cPrefix}-config.cmake") <|
    generated ++ cmakeTarget s!"{cPrefix}::{cPrefix}" lib dependencies installDir

def specLibrary := "libleanfran_spec.a"

/-- Adds to the link files the library whose Lean code calls no C function. -/
def writeSpecLinkFiles (generatorVersion : String) (out : FilePath) (version : String) (dependencies : Array String)
    (installDir : FilePath) : IO Unit := do
  let libs := #[(installDir / specLibrary).toString] ++ dependencies
  IO.FS.writeFile (out / "leanfran-spec.pc") <|
    generatedConfig generatorVersion ++ pkgConfig "leanfran-spec" version #[s!"-I{installDir}"] libs
  let append := fun (file text : String) => do
    IO.FS.writeFile (out / file) ((← IO.FS.readFile (out / file)) ++ text)
  append "leanfran.mk" s!"LEANFRAN_SPEC_LDLIBS := {makeFlags libs}\n"
  append "leanfran-config.cmake" (cmakeTarget "leanfran::spec" specLibrary dependencies installDir)

end LeanC
