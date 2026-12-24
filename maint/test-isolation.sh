#!/usr/bin/env bash
# One function that a tool rejects leaves the results of the others, in a new project: test-isolation.sh <leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>
set -euo pipefail

usage='usage: maint/test-isolation.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs
run=()

fail() {
    printf 'test-isolation.sh: %s: %s\n' "$lang" "$*" >&2
    cat out err >&2
    exit 1
}

expect() {
    local expected=$1 status=0
    shift
    ${run[@]+"${run[@]}"} "$leanfran" --lang "$lang" "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
}

# An expression that Lean cannot elaborate.
sum=$(printf 'x + %.0s' {1..2999})x
spec='def same (x : Int) : Int := x
def text (s : String) : String := s'
label=refines by='intro x; rfl' endless='x + 1' opens='' last=after
printf '[embed.%s]\n' "$lang" >leanfran.toml
# define <name> <spec> <expression>: a function of x.
case $lang in
    rust)
        rust=$root/langs/Rust
        cargo build -q -p cargo-leanfran --manifest-path "$rust/Cargo.toml"
        export PATH="$rust/target/debug:$PATH" CARGO_TARGET_DIR="$rust/test-out/isolation-target"
        printf '[package]\nname = "app"\nversion = "0.1.0"\nedition = "2021"\n\n[dependencies]\nleanfran = { path = "%s", default-features = false }\n\n[build-dependencies]\nleanfran-build = { path = "%s" }\n\n[workspace]\n' \
            "$rust/crates/leanfran" "$rust/crates/leanfran-build" >Cargo.toml
        printf '\n[lake]\npackages-dir = "%s"\n' "$rust/.lake-aeneas/packages" >>leanfran.toml
        printf 'fn main() {\n    leanfran_build::Builder::new().compile().unwrap();\n}\n' >build.rs
        cp "$rust/Cargo.lock" .
        mkdir src
        printf 'pub mod calc;\n' >src/lib.rs
        file=src/calc.rs prefix=app::calc:: model=app.calc module=LeanRustGen.Obligation.app.calc
        spec='open Aeneas Aeneas.Std

def same (x r : Std.U32) : Bool := x.val == r.val'
        label=same by='intro x; simp [app.calc.%s, spec.same]' opens=$'open Aeneas Aeneas.Std Result\n'
        head() { printf 'leanfran::lean! {\n    #[lean(imports = ["Aeneas"])]\n    pub mod spec;\n    r#"\n%s\n"#\n}\n' "$spec"; }
        define() {
            local spec=spec::same
            [[ $2 == same ]] || spec='"fun (x : String) => x"'
            printf '\n#[leanfran::model(ensures(same = %s))]\npub fn %s(x: u32) -> u32 {\n    %s\n}\n' "$spec" "$1" "$3"
        }
        unsupported='unsafe { *(&raw const x) }'
        marked() { printf '\n#[leanfran::model(ensures(Bad = spec::same))]\npub fn marked(x: u32) -> u32 {\n    x\n}\n'; }
        ;;
    python)
        printf '[project]\nname = "app"\nversion = "0"\n' >pyproject.toml
        printf 'paths = ["src/app"]\n' >>leanfran.toml
        mkdir -p src/app
        touch src/app/__init__.py
        run=(uv run --no-sync --project "$root/langs/Python")
        file=src/app/calc.py prefix=app.calc: model=LeanPythonModel.app.calc module=$model
        head() { printf 'from leanfran import lean\nfrom leanfran.verify import model\n\nspec = lean(\n    "spec",\n    """\n%s\n""",\n)\n' "$spec"; }
        define() { printf '\n\n@model(refines=spec.%s)\ndef %s(x: int) -> int:\n    return %s\n' "$2" "$1" "$3"; }
        marked() { printf '\n\n@model(ensures={"Bad": spec.same})\ndef marked(x: int) -> int:\n    return x\n'; }
        unsupported='x ** 2'
        ;;
    typescript)
        printf '{"name": "app", "type": "module", "dependencies": {"leanfran": "*"}}\n' >package.json
        mkdir -p src node_modules
        ln -s "$root/langs/TypeScript" node_modules/leanfran
        file=src/calc.ts prefix=src/calc.ts: model=LeanTsModel.calc module=$model
        head() { printf 'import { lean, type LeanBlock } from "leanfran"\nimport { model } from "leanfran/verify"\nimport * as spec from "./_lean/calc.ts"\n\nexport const block: LeanBlock = lean(\n  "spec",\n  String.raw`\n%s\n`,\n)\n' "$spec"; }
        define() { printf '\nexport function %s(x: bigint): bigint {\n  return %s\n}\nmodel(%s, { refines: spec.%s })\n' "$1" "$3" "$1" "$2"; }
        marked() { printf '\nexport function marked(x: bigint): bigint {\n  return x\n}\nmodel(marked, { ensures: { Bad: spec.same } })\n'; }
        unsupported='x ** 2n' endless='x + 1n'
        ;;
    clojure)
        printf '{:paths ["src"] :deps {io.github.conao3/leanfran {:local/root "%s"}}}\n' "$root/langs/Clojure" >deps.edn
        mkdir -p src/app
        file=src/app/calc.clj prefix=app.calc/ model=LeanCljModel.App.Calc module=$model
        head() { printf '(ns app.calc\n  (:require [leanfran.core :as lean]\n            [leanfran.typed :as lt]))\n\n(declare after)\n\n(lean/deflean spec\n  "%s")\n' "$spec"; }
        define() { printf '\n(lt/defn %s\n  {:refines %s}\n  [x Int] Int\n  %s)\n' "$1" "$2" "$3"; }
        marked() { printf '\n(lt/defn marked\n  {:ensures {Bad same}}\n  [x Int] Int\n  x)\n'; }
        call() { printf '(%s x)' "$1"; }
        unsupported='(rand-int x)' endless='(inc x)'
        sum=x
        for _ in {1..300}; do sum="(+ x $sum)"; done
        ;;
    php)
        printf '{"name": "app/app", "require": {"conao3/leanfran": "1.0.0"}, "require-dev": {"nikic/php-parser": "^5.9"}, "autoload": {"psr-4": {"App\\\\": "src/"}}, "repositories": [{"type": "path", "url": "%s/langs/PHP", "options": {"versions": {"conao3/leanfran": "1.0.0"}}}]}\n' "$root" >composer.json
        composer install --no-interaction --no-progress --quiet
        mkdir src
        file=src/Calc.php prefix='App\Calc\' model=LeanPhpModel.App.Calc module=$model
        head() { printf "<?php\n\ndeclare(strict_types=1);\n\nnamespace App;\n\nuse Conao3\\Leanfran\\Lean;\nuse Conao3\\Leanfran\\Model;\n\n#[Lean(<<<'LEAN'\n%s\nLEAN)]\nfinal class Calc\n{\n    use Calc\\Functions;\n" "$spec"; }
        define() { printf "\n    #[Model(refines: '%s')]\n    public static function %s(int \$x): int\n    {\n        return %s;\n    }\n" "$2" "$1" "${3//x/\$x}"; }
        marked() { printf "\n    #[Model(ensures: ['Bad' => 'same'])]\n    public static function marked(int \$x): int\n    {\n        return \$x;\n    }\n"; }
        tail() { printf '}\n'; }
        call() { printf 'self::%s(x)' "$1"; }
        unsupported='x ** 2'
        ;;
    go)
        printf 'module example.com/calc\n\ngo 1.26\n\nrequire github.com/conao3/leanfran-go v0.15.0\n\nreplace github.com/conao3/leanfran-go => %s\n\ntool github.com/conao3/leanfran-go/cmd/leanfran-go\n' "$root/langs/Go" >go.mod
        file=calc.go prefix=example.com/calc. model=LeanGoModel.B$(printf example.com/calc | od -An -tx1 | tr -d ' \n') module=$model
        spec=${spec//Int/Int64}
        head() { printf 'package calc\n\nimport "github.com/conao3/leanfran-go"\n\nvar _ = leanfran.Lean(`\n%s\n`)\n' "$spec"; }
        define() { printf '\n//leanfran:model refines=%s\nfunc %s(x int64) int64 {\n\treturn %s\n}\n' "$2" "$1" "$3"; }
        marked() { printf '\n//leanfran:model ensures=Bad:same\nfunc marked(x int64) int64 {\n\treturn x\n}\n'; }
        unsupported='*(&x)'
        ;;
    swift)
        export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
        file=Calc.swift prefix=Calc. model=LeanSwiftModel.Calc module=LeanSwiftModels
        head() { printf 'Leanfran.lean("facts", #"""\n%s\n"""#)\npublic enum Calc {\n' "$spec"; }
        define() { printf '// leanfran:model refines=facts.%s\npublic static func %s(_ x: Int) -> Int { return %s }\n' "$2" "$1" "$3"; }
        marked() { printf '// leanfran:model ensures=Bad:facts.same\npublic static func marked(_ x: Int) -> Int { x }\n'; }
        tail() { printf '}\n'; }
        unsupported='x.bitWidth'
        ;;
    zig)
        export LEANFRAN_ZIG_CLI="$root/langs/Zig/test-out/leanfran-zig"
        mkdir src
        file=src/calc.zig prefix=src/calc.zig# model=LeanZigModel.src.calc module=LeanZigModels
        spec=${spec//Int/Int64}
        head() {
            printf 'const leanfran = @import("leanfran");\n\npub const facts = leanfran.lean(@import("_lean/facts.zig"),\n%s\n);\n' \
                "$(sed 's/^/    \\\\/' <<<"$spec")"
        }
        define() { printf '\n// leanfran:model refines=facts.%s\npub fn %s(x: i64) i64 {\n    return %s;\n}\n' "$2" "$1" "$3"; }
        marked() { printf '\n// leanfran:model ensures=Bad:facts.same\npub fn marked(x: i64) i64 {\n    return x;\n}\n'; }
        unsupported='@clz(x)'
        ;;
    csharp)
        export LEANFRAN_CSHARP_CLI="$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll"
        printf '<Project Sdk="Microsoft.NET.Sdk">\n  <PropertyGroup><TargetFramework>net10.0</TargetFramework></PropertyGroup>\n</Project>\n' >app.csproj
        file=Calc.cs prefix=Calc. model=LeanCSharpModel.Calc module=LeanCSharpModels
        spec=${spec//Int/Int32}
        head() { printf 'using Leanfran;\nLean.Block("facts", """\n%s\n""");\npublic static class Calc\n{\n' "$spec"; }
        define() { printf '    [LeanModel(Refines = "facts.%s")]\n    public static int %s(int x) => %s;\n' "$2" "$1" "$3"; }
        marked() { printf '    [LeanEnsure("Bad", "facts.same")]\n    public static int marked(int x) => x;\n'; }
        tail() { printf '}\n'; }
        unsupported='x.GetHashCode()'
        ;;
    elixir)
        (cd "$root/langs/Elixir" && MIX_ENV=dev mix compile >&2)
        elixir_build=${MIX_BUILD_ROOT:-_build}
        [[ $elixir_build == /* ]] || elixir_build=$root/langs/Elixir/$elixir_build
        export LEANFRAN_ELIXIR_EBIN="$elixir_build/dev/lib/leanfran/ebin"
        mkdir lib
        file=lib/calc.ex prefix=App.Calc. model=LeanElixirModel.App.Calc module=LeanElixirModels
        head() { printf 'defmodule App.Calc do\n  use Leanfran\n  use Leanfran.Verify\n\n  lean :facts, ~S"""\n%s\n"""\n' "$spec"; }
        define() { printf '\n  model :%s, params: [x: :int], returns: :int, refines: "%s"\n  def %s(x), do: %s\n' "$1" "$2" "$1" "$3"; }
        marked() { printf '\n  model :marked, params: [x: :int], returns: :int, ensures: [Bad: "same"]\n  def marked(x), do: x\n'; }
        tail() { printf 'end\n'; }
        # "after" is a word of the syntax.
        unsupported='Integer.pow(x, 2)' last=last
        ;;
    ruby)
        export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
        file=calc.rb prefix=Calc. model=LeanRubyModel.Calc module=LeanRubyModels
        head() { printf "module Calc\\n  extend ::Leanfran::Verify\\n  Facts = Leanfran.lean('facts', <<~'LEAN')\\n%s\\nLEAN\\n" "$spec"; }
        define() { printf 'def self.%s(x) = %s\nmodel :%s, refines: "%s", params: { x: :int }, returns: :int\n' "$1" "$3" "$1" "$2"; }
        marked() { printf 'def self.marked(x) = x\nmodel :marked, ensures: { Bad: "same" }, params: { x: :int }, returns: :int\n'; }
        tail() { printf 'end\n'; }
        unsupported='x.bit_length'
        ;;
    kotlin)
        jars=$root/langs/Kotlin/test-out
        export LEANFRAN_KOTLIN_CLASSPATH="$jars/leanfran-kotlin.jar:$jars/leanfran-java.jar"
        mkdir -p src/main/kotlin/app
        file=src/main/kotlin/app/Calc.kt prefix=app. model=LeanKotlinModel.app module=LeanKotlinModels
        spec=${spec//Int/Int32}
        head() {
            printf 'package app\n\nimport io.github.conao3.leanfran.kotlin.Ensure\nimport io.github.conao3.leanfran.kotlin.LeanBlock\nimport io.github.conao3.leanfran.kotlin.Model\n\n@LeanBlock("facts", """\n%s\n""")\nprivate class Blocks\n' "$spec"
        }
        define() { printf '\n@Model(refines = "%s")\nfun %s(x: Int): Int = %s\n' "$2" "$1" "$3"; }
        marked() { printf '\n@Ensure("Bad", "same")\nfun marked(x: Int): Int = x\n'; }
        unsupported='x.hashCode()'
        ;;
    dart)
        export LEANFRAN_DART_CLI=$root/langs/Dart/bin/leanfran.dart
        mkdir lib
        file=lib/calc.dart prefix=lib/calc.dart: model=LeanDartModel.lib.calc module=LeanDartModels
        spec=${spec//Int/Int64}
        head() { printf "import 'package:leanfran/leanfran.dart';\n\nconst facts = LeanBlock('facts', r'''\n%s\n''');\n" "$spec"; }
        define() { printf "\n@LeanModel(refines: 'facts.%s')\nint %s(int x) => %s;\n" "$2" "$1" "$3"; }
        marked() { printf "\n@LeanEnsure('Bad', 'facts.same')\nint marked(int x) => x;\n"; }
        unsupported='x.hashCode'
        ;;
    java)
        export LEANFRAN_JAVA_CLASSPATH="$root/langs/Java/test-out/leanfran-java.jar"
        mkdir -p src/app
        file=src/app/Calc.java prefix=app.Calc# model=LeanJavaModel.app.Calc module=LeanJavaModels
        spec='namespace spec
def same (x : Int32) : Int32 := x
def text (s : String) : String := s
end spec'
        head() { printf 'package app;\nimport io.github.conao3.leanfran.*;\n@LeanBlock("""\n%s\n""")\npublic final class Calc {\n' "$spec"; }
        define() { printf '@Model(refines = "spec.%s") public static int %s(int x) { return %s; }\n' "$2" "$1" "$3"; }
        marked() { printf '@Model(ensures = @Ensure(name = "Bad", value = "spec.same")) public static int marked(int x) { return x; }\n'; }
        tail() { printf '}\n'; }
        unsupported='Integer.bitCount(x)'
        sum=$(printf 'x + %.0s' {1..1350})x
        ;;
    c)
        mkdir src
        printf 'sources = ["src/**/*.c"]\n' >>leanfran.toml
        file=src/calc.c prefix=calc. model=LeanCModel.calc module=$model
        spec=${spec//Int/UInt32}
        head() { printf '/* leanfran:lean calc\n%s\n*/\n#include "leanfran.h"\n\nuint32_t after(uint32_t x);\n' "$spec"; }
        define() { printf '\nLF_MODEL("refines=%s")\nuint32_t %s(uint32_t x) {\n    return %s;\n}\n' "$2" "$1" "$3"; }
        marked() { printf '\nLF_MODEL("ensures=Bad:same")\nuint32_t marked(uint32_t x) {\n    return x;\n}\n'; }
        unsupported='*(&x)'
        sum=$(printf 'x == %s ? 1 : ' {1..600})x
        ;;
    cpp)
        mkdir src
        printf 'cxxflags = ["-I%s"]\n' "$root/langs/Cpp/include" >>leanfran.toml
        file=src/calc.cpp prefix=calc:: model=LeanCppModel.calc module=$model
        spec=${spec//Int/Int32}
        head() { printf '#include <calc.hpp>\n\n#include <cstdint>\n\nLEANFRAN_BLOCK(calc, R"lean(\n%s\n)lean");\n\nnamespace calc {\n\nstd::int32_t after(std::int32_t x);\n' "$spec"; }
        define() { printf '\nLEANFRAN_MODEL("refines=%s")\nstd::int32_t %s(std::int32_t x) {\n    return %s;\n}\n' "$2" "$1" "$3"; }
        marked() { printf '\nLEANFRAN_MODEL("ensures=Bad:same")\nstd::int32_t marked(std::int32_t x) {\n    return x;\n}\n'; }
        tail() { printf '\n} // namespace calc\n'; }
        unsupported='*(&x)'
        sum=$(printf 'x == %s ? 1 : ' {1..600})x
        ;;
    *)
        echo "$usage" >&2
        exit 252
        ;;
esac
declare -F call >/dev/null || call() { printf '%s(x)' "$1"; }
declare -F tail >/dev/null || tail() { :; }

# proof <name>: a theorem for the obligation of a function.
proof() {
    local tactic=$by
    [[ $by != *%s* ]] || tactic=${by//%s/$1}
    printf '\ntheorem %s.%s.proof.%s : %s.%s.obligation.%s := by\n  %s\n' "$model" "$1" "$label" "$model" "$1" "$label" "${2:-$tactic}"
}

functions() {
    define good same x
    define kept same x
    define other same x
}

proofs() {
    printf 'import %s\n%s' "$module" "$opens"
    proof good
}

# The functions that a tool rejects, and those that call them.
rejected=(caller dependent rejected unsupported)
failures() {
    define unsupported same "$unsupported"
    define caller same "$(call unsupported)"
    define rejected text x
    define dependent same "$(call rejected)"
    if [[ $lang == rust ]]; then
        # Lean reads the `ok` of the model of `ok` as the function itself, and Aeneas stops in the middle of `stopped`.
        # The model of a function without end is a partial fixpoint.
        define ok same x
        define uses same 'ok(x)'
        define stopped same "if x == 'a' as u32 { 1 } else { x }"
        define follows same 'stopped(x)'
        define endless same 'endless(x)'
        rejected+=(follows ok stopped uses)
    else
        define deep same "$sum"
        case $lang in
            clojure) define endless same "(endless $endless)" ;;
            php) define endless same "self::endless($endless)" ;;
            *) define endless same "endless($endless)" ;;
        esac
        # The model of a Kotlin or Dart function without end runs out of its fuel.
        if [[ $lang == kotlin || $lang == dart ]]; then rejected+=(deep); else rejected+=(deep endless); fi
    fi
    marked
    define later same "$(call "$last")"
    define "$last" same x
    define wrong same x
}

rows() {
    local name
    for name in "$@"; do printf '%s%s [%s]: %s\n' "$prefix" "${name%=*}" "$label" "${name#*=}"; done | LC_ALL=C sort
}

base=(good=proved kept=proved other=missing)
{ head; functions; tail; } >"$file"
{ proofs; proof kept; } >lean/Proofs/Calc.lean
expect 0 check
rows "${base[@]}" | diff - <(LC_ALL=C sort out) || fail 'the rows of the functions alone'

{ head; functions; failures; tail; } >"$file"
{ proofs; proof rejected; proof unsupported; proof wrong 'decide'; proof kept; } >lean/Proofs/Calc.lean
failed=("$last"=missing later=missing wrong=failed)
[[ $lang != rust && $lang != kotlin && $lang != dart ]] || failed+=(endless=missing)
expect 1 check
rows "${base[@]}" "${failed[@]}" "${rejected[@]/%/=unextracted}" >rows
marked_id=${prefix}marked
[[ $lang != c ]] || marked_id=marked
rejected+=(marked)
{ cat rows; printf '%s [model]: unextracted\n' "$marked_id"; } | LC_ALL=C sort >all
mv all rows
diff rows <(LC_ALL=C sort out) || fail 'the rows with functions that a tool rejects'
grep -Fxq 'leanfran: obligations did not pass check' err || fail 'the message of check'
reported=$(sed -nE "s#^$file:[0-9]+:[0-9]+: error: unextracted ([^ ]+): .+#\1#p" err | sed "s#.*[^A-Za-z]##" | LC_ALL=C sort)
[[ $reported == "$(printf '%s\n' "${rejected[@]}" | LC_ALL=C sort)" ]] || fail "unextracted: $reported"
reason() {
    grep -E "^$file:[0-9]+:[0-9]+: error: unextracted [^ ]*[^A-Za-z]$1: $2" err >/dev/null || fail "the reason of $1 is not $2"
}
reason caller 'calls [^ ]*[^A-Za-z]unsupported, which is unextracted$'
reason dependent 'calls [^ ]*[^A-Za-z]rejected, which is unextracted$'
reason rejected 'Lean rejects the translation: '
if [[ $lang != rust ]]; then
    reason deep '(Lean rejects the translation: maximum recursion depth has been reached|RangeError: .*|expression too deep)$'
else
    reason ok 'Lean rejects the translation: '
    reason uses 'calls [^ ]*::ok, which is unextracted$'
    reason stopped 'Aeneas cannot translate the function: '
    reason follows 'calls [^ ]*::stopped, which is unextracted$'
fi
grep -Eq '^lean/Proofs/Calc.lean:[0-9]+:[0-9]+: error: ' err || fail 'the errors of the proofs'
expect 1 status
diff rows <(LC_ALL=C sort out) || fail 'the rows of status'

# The source itself does not parse or compile: nothing is checked.
cp leanfran.lock lock
case $lang in
    rust) broken='pub fn broken(x: u32) -> u32 { x + "a" }' ;;
    python) broken='def broken(:' ;;
    typescript) broken='export function broken(' ;;
    clojure) broken='(defn broken [' ;;
    php) broken='public static function broken(' ;;
    go) broken='func broken(x int64) int64 { return x + "a" }' ;;
    swift) broken='// leanfran:model refines=facts.same
public static func broken( {' ;;
    ruby) broken='def self.broken( {' ;;
    zig) broken='pub fn broken( {' ;;
    elixir) broken='def broken(, do: 1' ;;
    kotlin) broken='fun broken( {' ;;
    dart) broken='int broken( {' ;;
    java|csharp) broken='public static int broken( {' ;;
    c) broken='uint32_t broken(uint32_t x) { return x + nothing; }' ;;
    cpp) broken='std::int32_t broken(std::int32_t x) { return x + nothing; }' ;;
esac
{ head; functions; printf '\n%s\n' "$broken"; tail; } >"$file"
expect 254 check
[[ ! -s out ]] || fail 'the rows of a source that does not compile'
grep -Eq "^$file:[0-9]+:[0-9]+: error: " err || fail 'the position of an error of the source'
cmp lock leanfran.lock || fail 'a source that does not compile changed the lock'
echo "test-isolation.sh: $lang passed"
