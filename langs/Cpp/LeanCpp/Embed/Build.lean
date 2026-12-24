import LeanCpp.Embed.ModelTest
import Leanfran.Header

/-! The files that let Make and CMake build the generated code: `leanfran.mk`, `leanfran.cmake` and `leanfran-sync.sh`,
which both run for `LEANFRAN_AUTO_SYNC=1`. No file holds the path of the project. -/

open Lean System

namespace LeanCpp.Embed

private def lines (items : Array String) : String := String.join (items.toList.map (· ++ "\n"))

/-- The path of the root of the project from the output directory. -/
private def rootFrom (outputDir : String) : String :=
  "/".intercalate ((pathParts outputDir).map fun _ => "..")

/-- Text inside double quotes of the shell. -/
private def shellText (text : String) : String :=
  String.join (text.toList.map fun c => if "\\\"$`".contains c then s!"\\{c}" else c.toString)

private def syncScript (config : Config) : String := lines #[
  "# With LEANFRAN_AUTO_SYNC=1, generates the code of the Lean blocks again when a block has changed or is removed, when a",
  "# file is missing, or when a function that replaces its spec has changed. LEANFRAN_CLI is the compiler, `leanfran` by",
  "# default. CMake runs it as `leanfran-sync.sh configure <build directory>` and then `leanfran-sync.sh build <build",
  "# directory>`, which skips the check once if no file of the project has changed since the configuration.",
  "",
  "[ \"${LEANFRAN_AUTO_SYNC:-}\" = 1 ] || exit 0",
  "cli=${LEANFRAN_CLI:-leanfran}",
  s!"root=$(CDPATH= cd -- \"$(dirname -- \"$0\")/{rootFrom config.outputDir}\" && pwd) || exit 1",
  "",
  "mode=${1:-}",
  "stamp=${2:-}/leanfran-cpp-sync",
  s!"out=\"$root/{shellText config.outputDir}\"",
  "# Any output of find, also an error, is a change. The times are those of the changes of the entries, so that a file",
  "# which moves counts. The sync itself writes the manifest and the output directory.",
  "changed_since_configure() {",
  "    [ -f \"$stamp.begin\" ] && [ -f \"$stamp.end\" ] || return 0",
  "    build=$(CDPATH= cd -- \"$1\" && pwd) && [ \"$build\" != \"$root\" ] || return 0",
  "    [ -n \"$(find \"$root\" \\( -path \"$root/.git\" -o -path \"$root/.lake\" -o -path \"$root/.leanfran\" \\",
  "        -o -path \"$out\" -o -path \"$build\" \\) -prune -o ! -path \"$root\" ! -path \"$root/leanfran.manifest.json\" \\",
  "        -cnewer \"$stamp.begin\" -print 2>&1 | head -n 1)\" ] && return 0",
  "    [ -n \"$(find \"$root\" \"$out\" -prune -cnewer \"$stamp.end\" -print 2>&1)\" ] && return 0",
  "    [ -n \"$(find \"$out\" -cnewer \"$stamp.end\" -print 2>&1 | head -n 1)\" ]",
  "}",
  "case $mode in",
  "    configure)",
  "        rm -f \"$stamp.end\"",
  "        : >\"$stamp.begin\" || exit 1",
  "        ;;",
  "    build)",
  "        changed=yes",
  "        changed_since_configure \"$2\" || changed=no",
  "        rm -f \"$stamp.begin\" \"$stamp.end\"",
  "        [ \"$changed\" = yes ] || exit 0",
  "        ;;",
  "esac",
  "finish() {",
  "    if [ \"$mode\" = configure ]; then : >\"$stamp.end\"; fi",
  "    exit 0",
  "}",
  "",
  "failed() {",
  "    printf 'leanfran: leanfran --lang cpp %s --dir %s failed (exit %s)\\n' \"$1\" \"$root\" \"$2\" >&2",
  "    exit \"$2\"",
  "}",
  "",
  "code=0",
  "rows=$(\"$cli\" --lang cpp status --dir \"$root\" --output json) || code=$?",
  "[ \"$code\" -le 1 ] || failed status \"$code\"",
  "# The rows of the blocks come first, and then those of the functions. A status has another meaning in each.",
  "blocks=${rows%%'],\"functions\":'*}",
  "functions=${rows#*'],\"functions\":'}",
  "functions=${functions%%'],\"theorems\":'*}",
  "# Another version of the compiler makes all blocks and functions stale, and is no reason to generate the code again.",
  "same_compiler() {",
  "    generator=$(\"$cli\" --lang cpp --generator-version) && version=$(\"$cli\" --lang cpp --version) || return 1",
  "    lean=${version##*'(Lean '}",
  "    saved=$(sed -n '/^    \"cpp\": {/,/^    }/s/^ *\"compiler\": \"\\([^\"]*\\)\".*/\\1/p' \"$root/leanfran.manifest.json\")",
  "    [ \"$saved\" = \"$generator/${lean%')'}\" ]",
  "}",
  "case $blocks in",
  "    *'\"changed\":true'* | *'\"status\":\"missing\"'* | *'\"status\":\"removed\"'*) ;;",
  "    *'\"status\":\"stale\"'*)",
  "        case $functions in",
  "            *'\"status\":\"stale\"'* | *'\"status\":\"removed\"'*) same_compiler || finish ;;",
  "            *) finish ;;",
  "        esac",
  "        ;;",
  "    *) finish ;;",
  "esac",
  "code=0",
  "LEANFRAN_AUTO_SYNC=0 \"$cli\" --lang cpp sync --dir \"$root\" >&2 || code=$?",
  "[ \"$code\" -eq 0 ] || failed sync \"$code\"",
  "finish"]

private def makeList (name : String) (blocks : Array Block) (extension : String) : String :=
  s!"{name} :=" ++ String.join (blocks.toList.map fun b => s!" \\\n    $(LEANFRAN_CPP_DIR)/{b.name}.{extension}") ++ "\n"

/-- What the build files need for the random tests. -/
structure TestFiles where
  /-- The blocks with specs. -/
  blocks : Array String
  /-- The sources with the functions, from the root of the project. -/
  sources : Array String

/-- A path in a list of Make that a recipe also passes to the shell. -/
private def makePath (path : String) : String :=
  String.join (path.toList.map fun c =>
    if c == ' ' then "\\ " else if c == '$' then "$$" else if c == '#' then "\\#" else c.toString)

/-- Words of a recipe. -/
private def makeWords (words : Array String) : String :=
  " ".intercalate (words.toList.map fun word =>
    "'" ++ (((word.replace "'" "'\\''").replace "$" "$$").replace "#" "\\#") ++ "'")

private def testRules (config : Config) (test : TestFiles) : String :=
  let list := fun (name : String) (files : Array String) =>
    s!"{name} :=" ++ String.join (files.toList.map fun file => s!" \\\n    $(LEANFRAN_CPP_DIR)/{makePath file}") ++ "\n"
  "\n# The random tests of the functions with LEANFRAN_MODEL. `make leanfran-model-test` builds the program\n" ++
  "# LEANFRAN_CPP_MODEL_TEST with CXX, CPPFLAGS, CXXFLAGS, LDFLAGS and LDLIBS, which has the runtime, and runs it.\n" ++
  list "LEANFRAN_CPP_SPEC_SOURCES" (test.blocks.map (s!"{specStem ·}.cpp")) ++
  list "LEANFRAN_CPP_MODEL_SOURCES" (test.sources.map (fromOutput config)) ++
  s!"LEANFRAN_CPP_MODEL_CXXFLAGS := {makeWords config.cxxflags}\n" ++
  s!"LEANFRAN_CPP_MODEL_DIR := $(LEANFRAN_CPP_DIR)/{rootFrom config.outputDir}/.leanfran/cpp\n" ++
  "LEANFRAN_CPP_MODEL_TEST ?= $(LEANFRAN_CPP_MODEL_DIR)/leanfran_model_test\n\n" ++
  ".PHONY: leanfran-model-test\nleanfran-model-test:\n" ++
  "\t@mkdir -p $(LEANFRAN_CPP_MODEL_DIR)\n" ++
  "\t$(CXX) -std=c++20 -g -fsanitize=undefined -fno-sanitize-recover=all $(LEANFRAN_CPP_MODEL_CXXFLAGS) \\\n" ++
  "\t\t$(CPPFLAGS) $(LEANFRAN_CPP_CPPFLAGS) $(CXXFLAGS) \\\n" ++
  s!"\t\t$(LEANFRAN_CPP_DIR)/{modelTestFile} $(LEANFRAN_CPP_SPEC_SOURCES) \\\n" ++
  "\t\t$(LEANFRAN_CPP_MODEL_SOURCES) $(LEANFRAN_CPP_SOURCES) $(LDFLAGS) $(LDLIBS) -o $(LEANFRAN_CPP_MODEL_TEST)\n" ++
  "\t$(LEANFRAN_CPP_MODEL_TEST)\n"

private def makefile (config : Config) (blocks : Array Block) (test? : Option TestFiles) : String :=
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
  (test?.map (testRules config)).getD "" ++
  lines #["endif", ".DEFAULT_GOAL := $(leanfran_cpp_goal)"]

private def cmakeText (text : String) : String :=
  String.join (text.toList.map fun c => if "\\\"$;".contains c then s!"\\{c}" else c.toString)

private def cmakeList (name dir : String) (files : Array String) : String :=
  s!"set({name}" ++ String.join (files.toList.map fun file => s!"\n  \"{dir}/{cmakeText file}\"") ++ ")\n"

private def cmakeTest (config : Config) (test : TestFiles) : String :=
  "# The random tests of the functions with LEANFRAN_MODEL: a program of these sources that links leanfran::blocks and\n" ++
  "# leanfran::testing. Build it with -fsanitize=undefined -fno-sanitize-recover=all.\n" ++
  cmakeList "LEANFRAN_CPP_MODEL_TEST_SOURCES" "${LEANFRAN_CPP_DIR}"
    (#[modelTestFile] ++ test.blocks.map (s!"{specStem ·}.cpp") ++ test.sources.map (fromOutput config))

private def cmakeFile (config : Config) (blocks : Array Block) (test? : Option TestFiles) : String :=
  let origins := (blocks.map (·.origin.file)).toList.eraseDups.toArray
  -- A library needs a source.
  let (library, scope) := if blocks.isEmpty then ("INTERFACE", "INTERFACE")
    else ("STATIC EXCLUDE_FROM_ALL ${LEANFRAN_CPP_SOURCES} ${LEANFRAN_CPP_HEADERS}", "PUBLIC")
  lines #[
    "# For `include` in a CMakeLists.txt. A target that links leanfran::blocks compiles with the generated headers,",
    "# and links the generated code and leanfran::cpp, the runtime. LEANFRAN_CPP_SOURCES and LEANFRAN_CPP_HEADERS are",
    "# the generated files, and LEANFRAN_CPP_DIR is their directory. With LEANFRAN_AUTO_SYNC=1 in the environment, both",
    "# the configuration and each build run leanfran-sync.sh. A build that configures the project checks the blocks once.",
    "",
    "# A build tool reads the times of the files before it runs a target. So a change of a source with a Lean block",
    "# configures the project again, and the build starts after the sync.",
    "if(\"$ENV{LEANFRAN_AUTO_SYNC}\" STREQUAL \"1\" AND NOT leanfran_cpp_synced)",
    "  execute_process(COMMAND sh \"${CMAKE_CURRENT_LIST_DIR}/leanfran-sync.sh\" configure \"${CMAKE_BINARY_DIR}\"",
    "    RESULT_VARIABLE leanfran_cpp_result)",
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
  (test?.map (cmakeTest config)).getD "" ++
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
    "  add_custom_target(leanfran-cpp-sync COMMAND sh \"${LEANFRAN_CPP_DIR}/leanfran-sync.sh\" build \"${CMAKE_BINARY_DIR}\"",
    "    VERBATIM)",
    s!"  add_library(leanfran-cpp-blocks {library})",
    "  add_library(leanfran::blocks ALIAS leanfran-cpp-blocks)",
    "  add_dependencies(leanfran-cpp-blocks leanfran-cpp-sync)",
    s!"  target_compile_features(leanfran-cpp-blocks {scope} cxx_std_20)",
    s!"  target_include_directories(leanfran-cpp-blocks {scope} \"$\{LEANFRAN_CPP_DIR}\")",
    s!"  target_link_libraries(leanfran-cpp-blocks {scope} leanfran::cpp)",
    "endif()"]

/-- The names and the texts of the build files in the output directory. -/
def buildFiles (generatorVersion : String) (config : Config) (blocks : Array Block) (test? : Option TestFiles := none) :
    Array (String × String) :=
  let first := s!"# {({lang := "cpp", generator := generatorVersion} : Leanfran.Header).text}\n"
  #[("leanfran.mk", first ++ makefile config blocks test?), ("leanfran.cmake", first ++ cmakeFile config blocks test?),
    ("leanfran-sync.sh", first ++ syncScript config)]

end LeanCpp.Embed
