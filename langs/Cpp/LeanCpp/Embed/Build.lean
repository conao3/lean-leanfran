import LeanCpp.Embed.Scan
import Leanfran.Header

/-! The files that let Make and CMake build the generated code: `leanfran.mk`, `leanfran.cmake` and `leanfran-sync.sh`,
which both run for `LEANFRAN_AUTO_SYNC=1`. No file holds the path of the project. -/

open Lean System

namespace LeanCpp.Embed

private def lines (items : Array String) : String := String.join (items.toList.map (· ++ "\n"))

/-- The path of the root of the project from the output directory. -/
private def rootFrom (outputDir : String) : String :=
  "/".intercalate ((pathParts outputDir).map fun _ => "..")

private def syncScript (config : Config) : String := lines #[
  "# With LEANFRAN_AUTO_SYNC=1, generates the code of the Lean blocks again when a block has changed or a file is",
  "# missing. LEANFRAN_CLI is the compiler, `leanfran` by default.",
  "",
  "[ \"${LEANFRAN_AUTO_SYNC:-}\" = 1 ] || exit 0",
  "cli=${LEANFRAN_CLI:-leanfran}",
  s!"root=$(CDPATH= cd -- \"$(dirname -- \"$0\")/{rootFrom config.outputDir}\" && pwd) || exit 1",
  "",
  "failed() {",
  "    printf 'leanfran: leanfran --lang cpp %s --dir %s failed (exit %s)\\n' \"$1\" \"$root\" \"$2\" >&2",
  "    exit \"$2\"",
  "}",
  "",
  "code=0",
  "rows=$(\"$cli\" --lang cpp status --dir \"$root\" --output json) || code=$?",
  "[ \"$code\" -le 1 ] || failed status \"$code\"",
  "# The rows of the blocks come first. The other rows have a status `missing` with another meaning.",
  "case ${rows%%'],\"functions\":'*} in",
  "    *'\"changed\":true'* | *'\"status\":\"missing\"'*) ;;",
  "    *) exit 0 ;;",
  "esac",
  "code=0",
  "LEANFRAN_AUTO_SYNC=0 \"$cli\" --lang cpp sync --dir \"$root\" >&2 || code=$?",
  "[ \"$code\" -eq 0 ] || failed sync \"$code\""]

private def makeList (name : String) (blocks : Array Block) (extension : String) : String :=
  s!"{name} :=" ++ String.join (blocks.toList.map fun b => s!" \\\n    $(LEANFRAN_CPP_DIR)/{b.name}.{extension}") ++ "\n"

private def makefile (config : Config) (blocks : Array Block) : String :=
  -- Make separates the names of MAKEFILE_LIST by spaces, so a name with spaces is several words of it.
  let words := ((config.outputDir ++ "/leanfran.mk").splitOn " ").length
  let file := if words == 1 then "$(lastword $(MAKEFILE_LIST))" else
    s!"$(wordlist $(words $(wordlist {words},$(words $(MAKEFILE_LIST)),$(MAKEFILE_LIST))),$(words $(MAKEFILE_LIST)),$(MAKEFILE_LIST))"
  lines #[
    "# For `include` in a Makefile, by a path from the current directory. Defines the generated files",
    "# LEANFRAN_CPP_SOURCES and LEANFRAN_CPP_HEADERS, their directory LEANFRAN_CPP_DIR, and the option",
    "# LEANFRAN_CPP_CPPFLAGS. With LEANFRAN_AUTO_SYNC=1 it first runs leanfran-sync.sh. The default goal stays.",
    "",
    "leanfran_cpp_goal := $(.DEFAULT_GOAL)",
    s!"leanfran_cpp_file := {file}",
    "leanfran_cpp_empty :=",
    "leanfran_cpp_escape = $(subst $(leanfran_cpp_empty) $(leanfran_cpp_empty),\\ ,$(1))",
    "leanfran_cpp_quote = '$(subst ','\\'',$(1))'",
    "ifeq ($(wildcard $(call leanfran_cpp_escape,$(leanfran_cpp_file))),)",
    "$(error leanfran: include leanfran.mk by a relative path without spaces above the output directory)",
    "endif",
    "leanfran_cpp_dir := $(subst /leanfran.mk,,$(if $(filter leanfran.mk,$(leanfran_cpp_file)),./)$(leanfran_cpp_file))",
    "",
    "ifeq ($(LEANFRAN_AUTO_SYNC)$(leanfran_cpp_synced),1)",
    "leanfran_cpp_synced := yes",
    "ifneq ($(shell LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI=$(call leanfran_cpp_quote,$(LEANFRAN_CLI)) \\",
    "    sh $(call leanfran_cpp_quote,$(leanfran_cpp_dir)/leanfran-sync.sh) >&2 && echo synced),synced)",
    "$(error leanfran: the Lean blocks need sync)",
    "endif",
    "# The files of the blocks after the sync.",
    "include $(call leanfran_cpp_escape,$(leanfran_cpp_file))",
    "else",
    "LEANFRAN_CPP_DIR := $(call leanfran_cpp_escape,$(leanfran_cpp_dir))",
    "LEANFRAN_CPP_CPPFLAGS := -I$(LEANFRAN_CPP_DIR)"] ++
  makeList "LEANFRAN_CPP_SOURCES" blocks "cpp" ++ makeList "LEANFRAN_CPP_HEADERS" blocks "hpp" ++
  lines #["endif", ".DEFAULT_GOAL := $(leanfran_cpp_goal)"]

private def cmakeText (text : String) : String :=
  String.join (text.toList.map fun c => if "\\\"$;".contains c then s!"\\{c}" else c.toString)

private def cmakeList (name dir : String) (files : Array String) : String :=
  s!"set({name}" ++ String.join (files.toList.map fun file => s!"\n  \"{dir}/{cmakeText file}\"") ++ ")\n"

private def cmakeFile (config : Config) (blocks : Array Block) : String :=
  let origins := (blocks.map (·.origin.file)).toList.eraseDups.toArray
  -- A library needs a source.
  let (library, scope) := if blocks.isEmpty then ("INTERFACE", "INTERFACE")
    else ("STATIC EXCLUDE_FROM_ALL ${LEANFRAN_CPP_SOURCES} ${LEANFRAN_CPP_HEADERS}", "PUBLIC")
  lines #[
    "# For `include` in a CMakeLists.txt. A target that links leanfran::blocks compiles with the generated headers,",
    "# and links the generated code and leanfran::cpp, the runtime. LEANFRAN_CPP_SOURCES and LEANFRAN_CPP_HEADERS are",
    "# the generated files, and LEANFRAN_CPP_DIR is their directory. With LEANFRAN_AUTO_SYNC=1 in the environment, both",
    "# the configuration and each build run leanfran-sync.sh.",
    "",
    "# A build tool reads the times of the files before it runs a target. So a change of a source with a Lean block",
    "# configures the project again, and the build starts after the sync.",
    "if(\"$ENV{LEANFRAN_AUTO_SYNC}\" STREQUAL \"1\" AND NOT leanfran_cpp_synced)",
    "  execute_process(COMMAND sh \"${CMAKE_CURRENT_LIST_DIR}/leanfran-sync.sh\" RESULT_VARIABLE leanfran_cpp_result)",
    "  if(NOT leanfran_cpp_result EQUAL 0)",
    "    message(FATAL_ERROR \"leanfran: the Lean blocks need sync\")",
    "  endif()",
    "  # The files of the blocks after the sync.",
    "  set(leanfran_cpp_synced TRUE)",
    "  include(\"${CMAKE_CURRENT_LIST_DIR}/leanfran.cmake\")",
    "  unset(leanfran_cpp_synced)",
    "  return()",
    "endif()",
    "",
    "set(LEANFRAN_CPP_DIR \"${CMAKE_CURRENT_LIST_DIR}\")"] ++
  cmakeList "LEANFRAN_CPP_SOURCES" "${LEANFRAN_CPP_DIR}" (blocks.map (s!"{·.name}.cpp")) ++
  cmakeList "LEANFRAN_CPP_HEADERS" "${LEANFRAN_CPP_DIR}" (blocks.map (s!"{·.name}.hpp")) ++
  s!"get_filename_component(leanfran_cpp_root \"$\{LEANFRAN_CPP_DIR}/{rootFrom config.outputDir}\" ABSOLUTE)\n" ++
  cmakeList "leanfran_cpp_blocks" "${leanfran_cpp_root}" origins ++
  lines #[
    "foreach(leanfran_cpp_file IN LISTS leanfran_cpp_blocks)",
    "  if(EXISTS \"${leanfran_cpp_file}\")",
    "    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS \"${leanfran_cpp_file}\")",
    "  endif()",
    "endforeach()",
    "",
    "if(NOT TARGET leanfran-cpp-blocks)",
    "  add_custom_target(leanfran-cpp-sync COMMAND sh \"${LEANFRAN_CPP_DIR}/leanfran-sync.sh\" VERBATIM)",
    s!"  add_library(leanfran-cpp-blocks {library})",
    "  add_library(leanfran::blocks ALIAS leanfran-cpp-blocks)",
    "  add_dependencies(leanfran-cpp-blocks leanfran-cpp-sync)",
    s!"  target_compile_features(leanfran-cpp-blocks {scope} cxx_std_20)",
    s!"  target_include_directories(leanfran-cpp-blocks {scope} \"$\{LEANFRAN_CPP_DIR}\")",
    s!"  target_link_libraries(leanfran-cpp-blocks {scope} leanfran::cpp)",
    "endif()"]

/-- The names and the texts of the build files in the output directory. -/
def buildFiles (generatorVersion : String) (config : Config) (blocks : Array Block) : Array (String × String) :=
  let first := s!"# {({lang := "cpp", generator := generatorVersion} : Leanfran.Header).text}\n"
  #[("leanfran.mk", first ++ makefile config blocks), ("leanfran.cmake", first ++ cmakeFile config blocks),
    ("leanfran-sync.sh", first ++ syncScript config)]

end LeanCpp.Embed
