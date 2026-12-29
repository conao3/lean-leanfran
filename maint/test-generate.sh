#!/usr/bin/env bash
# Generate the code of the Lake package tests/generate with `leanfran generate` and `leanfran module generate`, build it
# and run it in one language: test-generate.sh <path to leanfran> [language]
# LEANFRAN_GENERATE_SEED names a directory whose .lake/build is a build of tests/generate, such as tests/generate itself
# after `lake build`. The script starts from a copy, and Lake builds again what differs from the sources. Without the
# variable, or with a build of another package or Lean version, Lake builds everything.
set -euo pipefail

leanfran=$(realpath "${1:?usage: maint/test-generate.sh <path to leanfran> <rust|python|go|typescript|php|clojure|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp|elisp|sql|verilog|dynamodb>}")
lang=${2:-shared}
root=$(cd "$(dirname "$0")/.." && pwd)
export LEANFRAN_CLI="$leanfran"
fixtures="$root/tests/generate"

fail() {
    printf 'test-generate.sh: %s\n' "$*" >&2
    exit 1
}

expect_status() {
    local expected=$1 status=0
    shift
    "$@" >/dev/null 2>&1 || status=$?
    if [[ $status != "$expected" ]]; then
        fail "$*: expected status $expected, found $status"
    fi
}

case "$lang" in
    shared|rust|python|go|typescript|php|clojure|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp|elisp|sql|verilog|dynamodb) ;;
    *) fail "unknown language: $lang" ;;
esac

work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
if [[ $lang == shared ]]; then
    cd "$work"
    cp "$fixtures"/{lean-toolchain,lakefile.toml,lake-manifest.json,Same.lean,Shapes.lean,Broken.lean} .
    cat > leanfran.toml <<'EOF'
[[generate]]
lang = "python"
lake-dir = "."
output-dir = "out"
path = "example"
roots = ["Same.twice"]
modules = ["Same"]

[[generate]]
lang = "rust"
lake-dir = "."
output-dir = "out"
path = "crate"
modules = [{ name = "Same", roots = ["Same"] }]
EOF
    expect_status 252 "$leanfran" generate --jobs 0
    expect_status 1 "$leanfran" generate --check
    [[ ! -e out && ! -e .lake ]] || fail "check modified the project"
    expect_status 252 "$leanfran" generate --only go
    "$leanfran" generate --only python
    [[ -s out/same.pyi && ! -e out/mod.rs ]] || fail "unexpected selection"
    echo partial > out/py.typed
    "$leanfran" generate --jobs 2 --output json > parallel
    JOBS=1 "$leanfran" generate --only python rust --output json > serial
    cmp parallel serial
    grep -Eq '"lang":"python".*"table":1.*"lang":"rust".*"table":2' parallel
    [[ $(cat out/py.typed) == partial ]] || fail "marker overwritten"
    touch -t 200001010000 out/mod.rs
    touch -r out/mod.rs stamp
    "$leanfran" generate
    [[ ! out/mod.rs -nt stamp ]] || fail "mtime changed"
    "$leanfran" generate --check
    cp out/same.rs out/orphan.rs
    echo handwritten > out/keep
    echo changed >> out/same.py
    mv out/same.pyi saved
    status=0
    "$leanfran" generate --check 2>diff || status=$?
    [[ $status == 1 && ! -e out/same.pyi ]] || fail "check wrote a file or returned $status"
    grep -q 'changed: .*same.py' diff
    grep -q 'missing: .*same.pyi' diff
    grep -q 'orphan: .*orphan.rs' diff
    echo handwritten > out/same.pyi
    expect_status 254 "$leanfran" generate --prune
    [[ -e out/orphan.rs && $(cat out/same.pyi) == handwritten ]] || fail "unsafe write"
    mv saved out/same.pyi
    "$leanfran" generate --prune
    [[ ! -e out/orphan.rs && -e out/keep ]] || fail "unsafe pruning"
    sed -n '1,7{s|output-dir = "out"|output-dir = "out/mod.rs/sub"|;p;}' leanfran.toml > nested
    cat nested >> leanfran.toml
    expect_status 254 "$leanfran" generate --only python
    cat > leanfran.toml <<'EOF'
[[generate]]
lang = "python"
lake-dir = "."
output-dir = "strict"
path = "example"
skipped = "error"
modules = ["Shapes"]
EOF
    expect_status 254 "$leanfran" generate
    [[ ! -e strict ]] || fail "published a rejected table"
    cat > leanfran.toml <<'EOF'
[[generate]]
lang = "rust"
lake-dir = "."
output-dir = "failed"
path = "crate"
modules = [{name = "Broken", roots = ["Broken.missing", "Broken.run"]}, "Same"]
EOF
    expect_status 254 "$leanfran" generate
    [[ -s failed/same.rs && ! -e failed/mod.rs ]] || fail "unexpected failed batch outputs"
    echo "test-generate.sh: shared generation passed"
    exit 0
fi

# These targets need only a Lake package and byte comparisons with the direct CLI.
test_standalone() {
    cd "$work"
    cp "$fixtures/lean-toolchain" .
    cat > lakefile.toml <<'EOF'
name = "sample"
[[lean_lib]]
name = "LogicTest"
EOF
    echo 'def LogicTest.flipBit (a : Bool) : Bool := !a' > LogicTest.lean
    local stem=logic_test ext=v options='' modules='["LogicTest"]' invalid
    local args=()
    case "$lang" in
        elisp) stem=logic-test; ext=el ;;
        sql)
            echo 'def LogicTest.other (a : Bool) : Bool := a' >> LogicTest.lean
            ext=sql
            options='dialect = "sqlite"
roots = ["LogicTest.other"]'
            modules='[{ name = "LogicTest", roots = ["LogicTest.flipBit"] }]'
            args=(--dialect sqlite --mode expr --roots LogicTest.flipBit)
            ;;
        verilog)
            cat >> LogicTest.lean <<'EOF'
def LogicTest.quotient (a b : UInt32) : UInt32 := a / b
def LogicTest.start : UInt8 := 0
def LogicTest.step (s i : UInt8) : UInt8 × UInt8 := (s + i, s)
EOF
            options='roots = ["LogicTest.quotient"]
sequential = ["LogicTest.step"]
init = ["LogicTest.start"]
allow-comb-div = true'
            args=(--roots LogicTest.quotient --sequential LogicTest.step --init LogicTest.start --allow-comb-div)
            ;;
        dynamodb)
            cat >> LogicTest.lean <<'EOF'
def LogicTest.canAdd (stock : Option Nat) (qty limit : Nat) : Bool := stock.getD 0 + qty ≤ limit
EOF
            ext=json
            options='attrs = ["a"]
roots = ["LogicTest.flipBit"]'
            modules='[{ name = "LogicTest", attrs = ["stock"], roots = ["LogicTest.canAdd"] }]'
            args=(--attrs stock --roots LogicTest.canAdd)
            ;;
    esac
    cat > base.toml <<EOF
[[generate]]
lang = "$lang"
lake-dir = "."
output-dir = "out"
modules = $modules
EOF
    echo "$options" >> base.toml
    cp base.toml leanfran.toml
    "$leanfran" generate
    "$leanfran" --lang "$lang" module generate --module-name LogicTest --search-path .lake/build/lib/lean \
        --output-file "direct.$ext" ${args[@]+"${args[@]}"}
    cmp "out/$stem.$ext" "direct.$ext"
    if [[ $lang == sql ]]; then
        sed '/^roots =/d;s/sqlite/postgresql/;s/^modules = .*/modules = ["LogicTest"]/' base.toml > leanfran.toml
        echo 'roots = ["LogicTest.flipBit"]' >> leanfran.toml
        "$leanfran" generate
        "$leanfran" --lang sql module generate --module-name LogicTest --search-path .lake/build/lib/lean \
            --dialect postgresql --mode function --roots LogicTest.flipBit --output-file direct.sql
        cmp out/logic_test.sql direct.sql
        cp base.toml leanfran.toml
        echo 'mode = "check"' >> leanfran.toml
        "$leanfran" generate
        "$leanfran" --lang sql module generate --module-name LogicTest --search-path .lake/build/lib/lean \
            --dialect sqlite --mode check --roots LogicTest.flipBit --output-file direct.sql
        cmp out/logic_test.sql direct.sql
        { cat base.toml; echo 'mode = "function"'; } > leanfran.toml
        expect_status 254 "$leanfran" generate
        for invalid in '/dialect/d' 's/sqlite/mysql/' 's/flipBit/flipBit", "LogicTest.other/'; do
            sed "$invalid" base.toml > leanfran.toml
            expect_status 254 "$leanfran" generate
        done
    elif [[ $lang == verilog ]]; then
        for invalid in '/^init/d' '/^sequential/d' 's/true/"yes"/' 's/quotient/step/' '/allow-comb-div/d'; do
            sed "$invalid" base.toml > leanfran.toml
            expect_status 254 "$leanfran" generate
        done
    elif [[ $lang == dynamodb ]]; then
        sed 's/^modules = .*/modules = ["LogicTest"]/' base.toml > leanfran.toml
        "$leanfran" generate
        "$leanfran" --lang dynamodb module generate --module-name LogicTest --search-path .lake/build/lib/lean \
            --attrs a --roots LogicTest.flipBit --output-file direct.json
        cmp out/logic_test.json direct.json
        for invalid in 's/"stock"//' 's/"stock"/"stock", "stock"/' 's/"stock"/""/' 's/"stock"/"price"/' \
            's/attrs = \["stock"\]/attrs = "stock"/' 's/attrs = \["stock"\], //'; do
            sed "$invalid" base.toml > leanfran.toml
            expect_status 254 "$leanfran" generate
        done
        sed '/^attrs/d;s/attrs = \["stock"\], //' base.toml > leanfran.toml
        expect_status 254 "$leanfran" generate
    fi
    for invalid in 'path = "demo"' 'bind = { Test = "other" }' 'tag-key = "kind"'; do
        { cat base.toml; echo "$invalid"; } > leanfran.toml
        expect_status 254 "$leanfran" generate
    done
    { sed '/^roots =/d' base.toml; echo 'roots = 1'; } > leanfran.toml
    expect_status 254 "$leanfran" generate
    sed 's/^modules = .*/modules = [{ name = "LogicTest", bind = {} }]/' base.toml > leanfran.toml
    expect_status 254 "$leanfran" generate
    cat base.toml base.toml > leanfran.toml
    expect_status 254 "$leanfran" generate
}

case "$lang" in
    elisp|sql|verilog|dynamodb) test_standalone; exit 0 ;;
esac

cp "$fixtures/"*.lean "$fixtures/"{lakefile.toml,lake-manifest.json,lean-toolchain} "$work/"
cp -R "$fixtures/Deep" "$fixtures/Shapes" "$fixtures/$lang" "$work/"
if [[ $lang == php ]]; then
    cp "$fixtures/php/Inheritance.lean" "$work/"
fi

# use_seed <directory>: copy the build of the directory to the work directory. The copy leaves the seed as it is.
use_seed() {
    local seed=$1 file
    if [[ ! -d $seed/.lake/build/lib/lean ]]; then
        echo "it has no .lake/build of tests/generate"
        return 1
    fi
    for file in lakefile.toml lake-manifest.json lean-toolchain; do
        if ! cmp -s "$seed/$file" "$fixtures/$file"; then
            echo "its $file differs from that of tests/generate"
            return 1
        fi
    done
    mkdir -p "$work/.lake"
    if ! cp -Rp "$seed/.lake/build" "$work/.lake/build" || ! chmod -R u+w "$work/.lake"; then
        chmod -R u+w "$work/.lake"
        rm -rf "$work/.lake"
        echo "a copy failed"
        return 1
    fi
}
if [[ -n ${LEANFRAN_GENERATE_SEED:-} ]]; then
    if reason=$(use_seed "$LEANFRAN_GENERATE_SEED"); then
        echo "test-generate.sh: the build starts from $LEANFRAN_GENERATE_SEED"
    else
        echo "test-generate.sh: LEANFRAN_GENERATE_SEED=$LEANFRAN_GENERATE_SEED is not used: $reason" >&2
    fi
fi
cd "$work"

expect_status 252 "$leanfran" generate

expect_error() {
    local file=$1 expected=$2 status=0
    printf '%b' "$file" > leanfran.toml
    "$leanfran" generate > invalid.out 2> invalid.err || status=$?
    [[ $status == 254 ]] || fail "$file: expected status 254, found $status: $(cat invalid.err)"
    [[ $(cat invalid.err) == "$expected" ]] || fail "$file: expected '$expected', found '$(cat invalid.err)'"
}

printf '[check]\nrequire = "proved"\n' > leanfran.toml
expect_status 252 "$leanfran" generate
table='[[generate]]\nlang = "rust"\nlake-dir = "."\noutput-dir = "out"\n'
expect_error "$table"'path = "p"\nmodules = [""]\n' "leanfran.toml:6:12: error: expected a nonempty module name"
expect_error "$table"'path = "p"\nmodules = [{name = "Choice", as = "../choice"}]\n' \
    "leanfran.toml:6:12: error: 'as' must name an output inside 'output-dir'"
expect_error "${table/rust/no_such_lang}"'path = "p"\nmodules = ["A"]\n' \
    "leanfran.toml:2:8: error: 'lang' must be one of rust, python, go, typescript, php, clojure, c, java, ruby, swift, csharp, elixir, kotlin, dart, zig, cpp, elisp, sql, verilog, dynamodb, got 'no_such_lang'"
expect_error "$table"'modules = ["A"]\n' "leanfran.toml:1:1: error: 'path' is required"
expect_error "$table"'path = "p"\nmodules = ["A"]\nmodule = "A"\n' "leanfran.toml:7:1: error: unknown key 'module'"
expect_error '[[generate]]\nlang = "rust"\nlake-dir = "."\nout-dir = "out"\npath = "p"\nmodules = ["A"]\n' \
    "leanfran.toml:4:1: error: unknown key 'out-dir'"
expect_error "$table"'path = "p"\nmodules = "A"\n' "leanfran.toml:6:11: error: 'modules' must be an array"
expect_error "$table"'path = "p"\nmodules = [{ name = "A", like = "b" }]\n' "leanfran.toml:6:26: error: unknown key 'like'"
expect_error "$table"'path = "p"\nmodules = ["A"]\n\n[embed.no_such_lang]\n' \
    "leanfran.toml:8:1: error: 'no_such_lang' is not a language of [embed]; expected rust, python, typescript, clojure, php, go, c, java, ruby, swift, csharp, elixir, kotlin, dart, zig, cpp"
for bad_out in "../out" "/tmp/out"; do
    expect_error "${table/\"out\"/\"$bad_out\"}"'path = "p"\nmodules = ["A"]\n' \
        "leanfran.toml:4:14: error: expected a path inside the project, got '$bad_out'"
done
for bad_lake in "../lean" "/tmp/lean"; do
    expect_error "${table/\".\"/\"$bad_lake\"}"'path = "p"\nmodules = ["A"]\n' \
        "leanfran.toml:3:12: error: expected a path inside the project, got '$bad_lake'"
done
for reserved_out in ".git/out" ".leanfran/out" "leanfran.toml"; do
    expect_error "${table/\"out\"/\"$reserved_out\"}"'path = "p"\nmodules = ["A"]\n' \
        "leanfran.toml:4:14: error: reserved output path '$reserved_out'"
done
mkdir "$work/escape_target"
ln -s "$work/escape_target" escape_link
expect_error "${table/\"out\"/\"escape_link\"}"'path = "p"\nmodules = ["Choice"]\n' \
    "leanfran: expected a project directory at $(pwd -P)/escape_link"
rm -rf escape_link "$work/escape_target"
php_t=${table/rust/php}
expect_error "$php_t"'path = "App"\nmodules = ["Choice"]\n'"${php_t/\"out\"/\"OUT\"}"'path = "Other"\nmodules = ["Choice"]\n' \
    "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/Choice' is already used by [[generate]] table 1"
c_t=${table/rust/c}
expect_error "$c_t"'modules = ["Choice"]\n'"${c_t/\"out\"/\"OUT\"}"'modules = ["Choice"]\n' \
    "leanfran.toml:6:1: error: output '$(pwd -P)/OUT/choice' is already used by [[generate]] table 1"
ruby_t=${table/rust/ruby}
expect_error "$ruby_t"'path = "Fixtures"\nmodules = ["Choice", { name = "Settings", as = "choice" }]\n' \
    "leanfran.toml:6:12: error: two modules are generated as 'choice'; name one of them with 'as'"
expect_error "$c_t"'modules = [{ name = "Choice", as = "Choice" }]\n'"$php_t"'path = "App"\nmodules = ["Choice"]\n' \
    "leanfran.toml:1:1: error: output '$(pwd -P)/out/Choice' is already used by [[generate]] table 2"
# Tables of different languages can give a module the same name. Two tables of one language cannot.
# mixed_table <language> <path> <as> <directory>
mixed_table() {
    printf '[[generate]]\nlang = "%s"\nlake-dir = "."\noutput-dir = "mixed/%s"\npath = "%s"\nmodules = [{ name = "Choice", as = "%s" }]\n' \
        "$1" "$4" "$2" "$3"
}
mixed=$(
    mixed_table ruby Example choice ruby
    mixed_table cpp Example Choice cpp
    mixed_table swift Example Choice swift
    mixed_table csharp Example Choice csharp
    mixed_table elixir Example choice elixir
    mixed_table kotlin Example Choice kotlin
)
printf '%s\n' "$mixed" > leanfran.toml
"$leanfran" generate > mixed.out 2>&1 || fail "the same name in different languages: $(cat mixed.out)"
for file in ruby/choice.rb cpp/Choice.hpp cpp/Choice.cpp swift/Choice.swift csharp/Choice.g.cs elixir/choice.ex kotlin/Choice.kt; do
    [[ -s mixed/$file ]] || fail "the same name in different languages: no mixed/$file"
done
rm -rf mixed
expect_error "$mixed\n$(mixed_table ruby Example choice again)\n" \
    "leanfran.toml:37:1: error: duplicate Ruby module: Example::Choice"
expect_error "$mixed\n$(mixed_table cpp Example Choice again)\n" \
    "leanfran.toml:37:1: error: duplicate C++ namespace: Example::Choice"
[[ ! -e mixed ]] || fail 'generate created outputs before checking all tables'
expect_error "${table/rust/typescript}"'path = "p"\nmodules = ["Choice"]\n' \
    "leanfran.toml:5:8: error: 'path' is not supported for typescript; generated modules import each other by relative specifier"
expect_error "$c_t"'path = "p"\nmodules = ["Choice"]\n' \
    "leanfran.toml:5:8: error: 'path' is not supported for c; the name of a module is the prefix of its C names"
expect_error "${table/rust/dart}"'path = "p"\nmodules = ["Choice"]\n' \
    "leanfran.toml:5:8: error: 'path' is not supported for dart; generated libraries import each other by relative URI"
expect_error "${table/rust/zig}"'path = "p"\nmodules = ["Choice"]\n' \
    "leanfran.toml:5:8: error: 'path' is not supported for zig; generated files import each other by relative path"
expect_error "${table/rust/cpp}"'path = "_demo"\nmodules = ["Choice"]\n' \
    "leanfran.toml:5:8: error: invalid C++ namespace: _demo"
if [[ $lang == clojure ]]; then
    table=${table/rust/clojure}
    expect_error "$table"'path = "p"\nmodules = ["Choice"]\nbind = { "Choice" = "q" }\n' \
        "leanfran.toml:7:8: error: 'bind' is not supported for clojure; generated namespaces pass values as maps"
    expect_error "$table"'path = "p"\nmodules = [{ name = "Choice", bind = { "Choice" = "q" } }]\n' \
        "leanfran.toml:6:12: error: 'bind' is not supported for clojure; generated namespaces pass values as maps"
    expect_error "$table"'path = "p"\nmodules = [{ name = "Choice", as = "1st" }]\n' \
        "leanfran.toml:6:12: error: '1st' is not a Clojure namespace; supply one with 'as' for module 'Choice'"
    expect_error "$table"'path = "p"\ntarget = "js"\nmodules = ["Choice"]\n' \
        "leanfran.toml:1:1: error: expected target 'clj' or 'cljc', got 'js'"
    LAKE="$work/no-lake" expect_status 254 "$leanfran" config check
fi
if [[ $lang == c ]]; then
    table=${table/rust/c}
    expect_error "$table"'modules = ["Choice"]\nbind = { "Choice" = "q" }\n' \
        "leanfran.toml:6:8: error: 'bind' is not supported for c; each generated module defines its own C types"
    expect_error "$table"'modules = [{ name = "Choice", bind = { "Choice" = "q" } }]\n' \
        "leanfran.toml:5:12: error: 'bind' is not supported for c; each generated module defines its own C types"
    expect_error "$table"'modules = [{ name = "Choice", as = "lf" }]\n' \
        "leanfran.toml:5:12: error: 'lf' is not a C prefix; supply one with 'as' for module 'Choice'"
    expect_error "$table"'modules = ["Choice", { name = "Settings", as = "Choice" }]\n' \
        "leanfran.toml:5:12: error: two modules are generated as 'choice'; name one of them with 'as'"
fi

cp "$lang/leanfran.toml" leanfran.toml
LAKE="$work/no-lake" expect_status 255 "$leanfran" generate
if [[ $lang == swift ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/path = "External"/path = "class"/' 's/Generated.Area/Area/' 's/"Report", bind/"Report", as = "Type", bind/'; do
        sed "$invalid" swift/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    swift_table=${table/rust/swift}
    first="$swift_table"'path = "Fixtures"\nmodules = ["Choice"]\n'
    second="${swift_table/\"out\"/\"OUT\"}"'path = "Other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/Choice.swift' is already used by [[generate]] table 1"
    expect_error "$first${second/Other/Fixtures}" "leanfran.toml:7:1: error: duplicate Swift module: Fixtures.Choice"
fi
if [[ $lang == csharp ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/path = "External"/path = "class"/' 's/path = "External"/path = "System.Text"/' \
        's/Generated.Area/Area/' 's/"Report", bind/"Report", as = "string", bind/'; do
        sed "$invalid" csharp/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    csharp_table=${table/rust/csharp}
    first="$csharp_table"'path = "Fixtures"\nmodules = ["Choice"]\n'
    second="${csharp_table/\"out\"/\"OUT\"}"'path = "Other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/Choice.g.cs' is already used by [[generate]] table 1"
    expect_error "$first${second/Other/Fixtures}" "leanfran.toml:7:1: error: duplicate C# class: Fixtures.Choice"
fi
if [[ $lang == cpp ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/path = "external"/path = "class"/' 's/path = "external"/path = "std::text"/' \
        's/path = "external"/path = "_demo"/' 's/path = "external"/path = "Example::_Demo"/' \
        's/path = "external"/path = "Example::a__b"/' 's/area.hpp#generated::area/area.hpp#_generated::area/' \
        's/area.hpp#generated::area/generated::area/' 's/area.hpp#/<area.hpp>#/' 's/"Report", bind/"Report", as = "int", bind/'; do
        sed "$invalid" cpp/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    sed 's/path = "external"/path = "Example::_demo"/' cpp/leanfran.toml > leanfran.toml
    expect_status 0 "$leanfran" config check
    cpp_table=${table/rust/cpp}
    first="$cpp_table"'path = "fixtures"\nmodules = ["Choice"]\n'
    second="${cpp_table/\"out\"/\"OUT\"}"'path = "other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/choice.hpp' is already used by [[generate]] table 1"
    expect_error "$first${second/other/fixtures}" "leanfran.toml:7:1: error: duplicate C++ namespace: fixtures::choice"
fi
if [[ $lang == ruby ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/Example::External/bad/' 's/Example::Generated::Area/X::/' 's/"Report", bind/"Report", as = "Bad", bind/'; do
        sed "$invalid" ruby/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    ruby_table=${table/rust/ruby}
    first="$ruby_table"'path = "Fixtures"\nmodules = ["Choice"]\n'
    second="${ruby_table/\"out\"/\"OUT\"}"'path = "Other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/choice.rb' is already used by [[generate]] table 1"
    expect_error "$first${second/Other/Fixtures}" "leanfran.toml:7:1: error: duplicate Ruby module: Fixtures::Choice"
fi
if [[ $lang == elixir ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/path = "Example.External"/path = "Elixir.External"/' 's/"Example.Generated.Area"/"area"/' \
        's/"Report", bind/"Report", as = "Bad", bind/' 's/^path = .*/&\ntag-key = "ctor"/'; do
        sed "$invalid" elixir/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    elixir_table=${table/rust/elixir}
    first="$elixir_table"'path = "Fixtures"\nmodules = ["Choice"]\n'
    second="${elixir_table/\"out\"/\"OUT\"}"'path = "Other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/choice.ex' is already used by [[generate]] table 1"
    expect_error "$first${second/Other/Fixtures}" "leanfran.toml:7:1: error: duplicate Elixir module: Fixtures.Choice"
fi
if [[ $lang == kotlin ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/path = "example.external"/path = "example.class"/' 's/"example.generated.Area"/"Area"/' \
        's/"Report", bind/"Report", as = "object", bind/' 's/^path = .*/&\ntag-key = "ctor"/'; do
        sed "$invalid" kotlin/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    kotlin_table=${table/rust/kotlin}
    first="$kotlin_table"'path = "fixtures"\nmodules = ["Choice"]\n'
    second="${kotlin_table/\"out\"/\"OUT\"}"'path = "other"\nmodules = ["Choice"]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/OUT/Choice.kt' is already used by [[generate]] table 1"
    expect_error "$first${second/other/fixtures}" "leanfran.toml:7:1: error: duplicate Kotlin object: fixtures.Choice"
fi
if [[ $lang == dart ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/as = "shapes_api"/as = "ShapesApi"/' 's/"Report", bind/"Report", as = "class", bind/' \
        's|"area.dart"|"area"|' 's/^output-dir = .*/&\npath = "p"/'; do
        sed "$invalid" dart/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    dart_table=${table/rust/dart}
    first="$dart_table"'modules = ["Choice"]\n'
    expect_error "$first${first/\"out\"/\"OUT\"}" \
        "leanfran.toml:6:1: error: output '$(pwd -P)/OUT/choice.dart' is already used by [[generate]] table 1"
    # The structure Shapes and the class of the functions would have the same name.
    sed 's/{ name = "Shapes", as = "shapes_api" }/"Shapes"/' dart/leanfran.toml > leanfran.toml
    status=0
    "$leanfran" generate --output json > summary.json 2> generate.err || status=$?
    [[ $status == 254 ]] || fail "a type with the name of its class: expected status 254, found $status"
    grep -Fq "choose the name of the facade with 'as'" summary.json generate.err || fail "no advice in $(cat summary.json generate.err)"
fi
if [[ $lang == zig ]]; then
    LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
    for invalid in 's/"shape_types"/"test"/' 's/"shape_types"/"shape-types"/' 's|"../external/deep.zig"|""|' \
        's/^output-dir = .*/&\ntag-key = "ctor"/' 's/^output-dir = .*/&\npath = "p"/'; do
        sed "$invalid" zig/leanfran.toml > leanfran.toml
        expect_status 254 "$leanfran" config check
    done
    zig_table=${table/rust/zig}
    first="$zig_table"'modules = ["Choice"]\n'
    expect_error "$first${zig_table/\"out\"/\"OUT\"}"'modules = ["Choice"]\n' \
        "leanfran.toml:6:1: error: output '$(pwd -P)/OUT/choice.zig' is already used by [[generate]] table 1"
    expect_error "$zig_table"'modules = ["Deep", { name = "Settings", as = "Deep" }]\n' \
        "leanfran.toml:5:12: error: two modules are generated as 'deep'; name one of them with 'as'"
fi
if [[ $lang == python ]]; then
    python_table=${table/rust/python}
    first="$python_table"'path = "p"\nmodules = ["Choice"]\n'
    second="${python_table/\"out\"/\".\/out\"}"'path = "p"\nmodules = [{name = "Settings", as = "choice"}]\n'
    expect_error "$first$second" \
        "leanfran.toml:7:1: error: output '$(pwd -P)/./out/choice.py' is already used by [[generate]] table 1"
    test ! -e out || fail 'generate created outputs before checking all tables'
fi
if [[ $lang == rust ]]; then
    expect_error "$table"'path = "p"\nmodules = [{name = "Choice", as = "mod"}]\n' \
        "leanfran.toml:1:1: error: output '$(pwd -P)/out/mod.rs' is already used by [[generate]] table 1"
    mkdir -p out/choice.rs
    printf 'original\n' >out/mod.rs
    printf '%b' "$table"'path = "p"\nmodules = ["Choice"]\n' >leanfran.toml
    expect_status 254 "$leanfran" generate
    [[ $(cat out/mod.rs) == original ]] || fail 'a failed batch rewrote mod.rs'
fi
sed 's|^lake-dir = .*|lake-dir = "missing"|' "$lang/leanfran.toml" > leanfran.toml
expect_status 254 "$leanfran" generate
sed 's|^modules = \["Choice", .*|modules = ["NoSuchModule"]|' "$lang/leanfran.toml" > leanfran.toml
expect_status 254 "$leanfran" generate
cp "$lang/leanfran.toml" leanfran.toml
status=0
"$leanfran" generate --output json > summary.json 2> generate.err || status=$?
cat generate.err >&2
[[ $status == 0 ]] || fail "leanfran generate exited with status $status"
modules=$(grep -oE '"module":"[^"]+"' summary.json | cut -d '"' -f 4 | paste -sd ' ' -)
expected='Choice Settings Deep Deep.Inner Report Shapes.Area Shapes Choice Same Nested'
if [[ $lang == rust ]]; then
    expected='Choice Settings Deep Deep.Inner Report Shapes Shapes.Area Choice Same Nested'
elif [[ $lang == php ]]; then
    expected='Choice Settings Deep Deep.Inner Report Shapes.Area Shapes Choice Inheritance Same Nested'
fi
[[ $modules == "$expected" ]] || fail "expected summary order '$expected', found '$modules'"
if [[ $lang == c ]]; then
    grep -Fq '"name":"Shapes.Unsupported.run"' summary.json || fail 'unsupported declaration missing from skipped'
elif [[ $lang != clojure ]]; then
    grep -Fq '"name":"Shapes.Unsupported"' summary.json || fail 'unsupported declared type missing from skipped'
fi

lake build -v Slow Quick Far Broken Contract > /dev/null
lean_path=$(lake env printenv LEAN_PATH)
IFS=: read -ra search_path <<< "$lean_path"

# module_generate <module> <path without extension> <option...> writes one module to the path and its summary to <path>.json.
module_generate() {
    local module=$1 path=$2
    shift 2
    local -a output
    case "$lang" in
        rust) output=(--output-file "$path.rs") ;;
        python) output=(--output-file "$path.py") ;;
        typescript) output=(--output-file "$path.ts") ;;
        clojure) output=(--output-file "$path.clj" --clojure-namespace "compare.$(basename "$path")") ;;
        php) output=(--output-dir "$path" --php-namespace "Compare") ;;
        swift) output=(--output-file "$path.swift" --swift-module Generated) ;;
        csharp) output=(--output-file "$path.g.cs" --csharp-namespace Generated --as "$(basename "$path" | sed 's/./\U&/')") ;;
        cpp) output=(--output-dir "$(dirname "$path")" --as "$(basename "$path")" --cpp-namespace "compare::$(basename "$path")") ;;
        ruby) output=(--output-file "$path.rb" --ruby-module Compare) ;;
        zig) output=(--output-file "$path.zig") ;;
        elixir) output=(--output-file "$path.ex" --elixir-module Compare) ;;
        kotlin)
            output=(--output-dir "$path")
            if [[ " $* " != *' --kotlin-package '* ]]; then output+=(--kotlin-package compare); fi
            ;;
        java)
            output=(--output-dir "$path")
            if [[ " $* " != *' --java-package '* ]]; then output+=(--java-package compare); fi
            ;;
        dart) output=(--output-file "$path.dart") ;;
        *) output=(--output-dir "$path") ;;
    esac
    mkdir -p "$(dirname "$path")"
    "$leanfran" --lang "$lang" module generate --module-name "$module" --search-path "${search_path[@]}" "${output[@]}" "$@" > "$path.json"
}

if [[ $lang == swift ]]; then
    swift_flags=(-swift-version 6 -warnings-as-errors -I swift -L swift)
    swiftc "${swift_flags[@]}" -emit-library -static -emit-module -module-name Leanfran \
        -emit-module-path swift/Leanfran.swiftmodule "$root"/langs/Swift/Sources/Leanfran/{,RT/}*.swift -o swift/libLeanfran.a
fi
if [[ $lang == csharp ]]; then
    cp "$root/langs/CSharp/NuGet.config" csharp/
    # csharp_run <project>: the build output of the runtime stays in the work directory.
    csharp_run() {
        dotnet build "csharp/$1.csproj" -c Release --artifacts-path "$work/artifacts" --disable-build-servers -v quiet \
            -p:LeanfranProject="$root/langs/CSharp/src/Leanfran/Leanfran.csproj"
        dotnet "$work/artifacts/bin/$1/release/$1.dll"
    }
fi
if [[ $lang == elixir ]]; then
    # The build of the runtime stays in the work directory.
    (cd "$root/langs/Elixir" && MIX_BUILD_PATH="$work/elixir/build" mix compile --warnings-as-errors > /dev/null)
    # elixir_run <script> <file...> compiles the files at once and runs the script with them.
    elixir_run() {
        local script=$1 beams=elixir/beams/$1
        shift
        mkdir -p "$beams"
        elixirc --warnings-as-errors -pa elixir/build/lib/leanfran/ebin -o "$beams" "$@"
        elixir -pa elixir/build/lib/leanfran/ebin -pa "$beams" "elixir/$script.exs"
    }
fi
if [[ $lang == zig ]]; then
    export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$root/langs/Zig/test-out/zig-global-cache}
    mkdir -p "$ZIG_GLOBAL_CACHE_DIR"
    printf 'pub const rc_check: bool = true;\n' > zig/options.zig
    # zig_build <program> <file> [test] compiles the file and the modules that it imports to zig/<program>.
    zig_build() {
        local -a command=(build-exe)
        if [[ ${3:-} == test ]]; then command=(test --test-no-exec); fi
        zig "${command[@]}" -ODebug --cache-dir zig/cache -femit-bin="zig/$1" --dep leanfran -Mroot="$2" \
            --dep leanfran_options -Mleanfran="$root/langs/Zig/src/leanfran.zig" -Mleanfran_options=zig/options.zig
    }
fi
if [[ $lang == cpp ]]; then
    cpp_flags=(-std=c++20 -O1 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion
        -I"$root/langs/Cpp/include" -Icpp)
    # cpp_compile <directory> <file...> compiles the files into the directory.
    cpp_compile() {
        local dir=$1
        shift
        mkdir -p "$dir"
        printf '%s\n' "$@" | xargs -P 4 -I{} sh -c 'source=$1; dir=$2; shift 2; exec "$@" -c "$source" -o "$dir/$(basename "$source" .cpp).o"' \
            sh {} "$dir" "${CXX:-c++}" "${cpp_flags[@]}"
    }
    cpp_compile cpp/runtime "$root"/langs/Cpp/src/*.cpp
fi
if [[ $lang == kotlin ]]; then
    kotlin_runtime="$root/langs/Kotlin/test-out/leanfran-kotlin.jar:$root/langs/Kotlin/test-out/leanfran-java.jar"
    kotlin_runtime+=":$(dirname "$(readlink -f "$(command -v kotlinc)")")/../lib/kotlin-stdlib.jar"
    # kotlin_run <Main> <directory...> compiles the directories and kotlin/<Main>.kt at once and runs its main.
    kotlin_run() {
        local main=$1
        shift
        kotlinc -J-Xmx1024m -J-XX:TieredStopAtLevel=1 -jvm-target 21 -Xjdk-release=21 -Werror -Wextra \
            -cp "$kotlin_runtime" -d "kotlin/classes/$main" "$@" "kotlin/$main.kt"
        java -Dfile.encoding=UTF-8 -cp "kotlin/classes/$main:$kotlin_runtime" "${main}Kt"
    }
fi
if [[ $lang == dart ]]; then source "$root/maint/Dart/generate.sh"; fi
source "$root/maint/test-contract.sh"

if [[ $lang == ruby ]]; then
    "$leanfran" --lang ruby module generate --module-name Same --search-path "${search_path[@]}" \
        --ruby-module Example::Same --as renamed_api --output-dir compare > renamed.json
    ruby --disable-gems -I"$root/langs/Ruby/lib" -r./compare/renamed_api -e 'raise unless Example::RenamedApi.twice(0) == 2'
    grep -Fq 'require_relative "area"' ruby/generated/report.rb
    if grep -Eq 'require_relative "(choice|settings)"' ruby/generated/report.rb; then
        fail 'external bindings must not introduce relative requires'
    fi
fi

if [[ $lang == elixir ]]; then
    "$leanfran" --lang elixir module generate --module-name Same --search-path "${search_path[@]}" \
        --elixir-module Example.Same --as renamed_api --output-dir compare > renamed.json
    grep -Fxq 'defmodule Example.RenamedApi do' compare/renamed_api.ex
fi

mkdir old
cp .lake/build/lib/lean/Same.olean old/
chmod u+w old/Same.olean
printf '\001' | dd of=old/Same.olean bs=1 seek=5 conv=notrunc 2> /dev/null
status=0
saved_path=("${search_path[@]}")
search_path=(old)
module_generate Same compare/old 2> old.err || status=$?
search_path=("${saved_path[@]}")
[[ $status == 255 ]] || fail "an .olean of another Lean version: expected status 255, found $status: $(cat old.err)"
grep -Eq '^leanfran: .*incompatible header' old.err || fail "an .olean of another Lean version: $(cat old.err)"

module_generate Same compare/same
for name in '"lean":"Same"' '"lean":"Same.twice"'; do
    grep -Fq "$name" compare/same.json || fail "module generate of Same lacks $name: $(cat compare/same.json)"
done
case "$lang" in
    rust) names='"name":"same" "name":"twice"' ;;
    python) names='"name":"Same" "name":"twice"' ;;
    typescript|clojure|java|ruby|swift|elixir|kotlin|dart) names='"name":"same" "name":"twice"' ;;
    zig) names='"name":"Same" "name":"twice"' ;;
    cpp) names='"name":"same" "name":"twice"' ;;
    php) names='"name":"same" "name":"twice"' ;;
    csharp) names='"name":"SameFn" "name":"Twice"' ;;
    go) names='"name":"Same" "name":"Twice"' ;;
    c) names='"name":"same_same" "name":"same_twice"' ;;
esac
for name in $names; do
    grep -Fq "$name" compare/same.json || fail "module generate of Same lacks $name: $(cat compare/same.json)"
done

if [[ $lang != clojure && $lang != c ]]; then
    outer=outer inner=inner
    if [[ $lang == ruby ]]; then outer=Outer inner=Inner; fi
    if [[ $lang == swift || $lang == csharp || $lang == elixir ]]; then outer=External.Outer inner=External.Inner; fi
    if [[ $lang == kotlin ]]; then outer=external.Outer inner=external.Inner; fi
    if [[ $lang == dart ]]; then outer=outer.dart inner=inner.dart; fi
    if [[ $lang == cpp ]]; then outer=outer.hpp#external::outer inner=inner.hpp#external::inner; fi
    module_generate Nested compare/outer/nested --type-module Deep="$outer" Deep.Inner="$inner"
    module_generate Nested compare/inner/nested --type-module Deep.Inner="$inner" Deep="$outer"
    rm compare/outer/nested.json compare/inner/nested.json
    diff -r compare/outer compare/inner || fail 'the order of nested --type-module entries changes the output'
fi

# TypeScript applies @[csimp] lemmas to TypeScript functions, and C compiles the functions with Lean's C emitter.
if [[ $lang != typescript && $lang != c ]]; then
    module_generate Slow compare/slow
    module_generate Slow compare/quick --import Quick
    if grep -Fq '"lean":"Quick.count"' compare/slow.json; then fail 'Slow alone calls Quick.count'; fi
    grep -Fq '"lean":"Quick.count"' compare/quick.json || fail '--import Quick does not apply its @[csimp] lemma'
    module_generate Slow compare/through --import Far
    grep -Fq '"lean":"Quick.count"' compare/through.json || fail '--import Far does not apply the @[csimp] lemma of Quick, which Far imports'
    module_generate Far compare/far
    grep -Fq '"lean":"Quick.count"' compare/far.json || fail 'Far does not apply the @[csimp] lemma of its import Quick'
fi

case "$lang" in
    ruby|swift|csharp|elixir) batch_output() { printf '"output_file": "%s", "path": "Batch"' "$1"; } ;;
    php) batch_output() { printf '"output_dir": "%s", "path": "Batch"' "$1"; } ;;
    java|kotlin|cpp) batch_output() { printf '"output_dir": "%s", "path": "batch"' "$1"; } ;;
    go|c) batch_output() { printf '"output_dir": "%s"' "$1"; } ;;
    clojure) batch_output() { printf '"output_file": "%s", "path": "batch.%s"' "$1" "$(basename "$1")"; } ;;
    *) batch_output() { printf '"output_file": "%s"' "$1"; } ;;
esac
printf '[{"module": "Broken", "roots": ["Broken.missing", "Broken.run"], %s}, {"module": "Same", %s}]\n' \
    "$(batch_output compare/batch/broken)" "$(batch_output compare/batch/same)" > batch.json
for output in json text; do
    rm -rf compare/batch
    status=0
    "$leanfran" --lang "$lang" module generate --batch batch.json --search-path "${search_path[@]}" --output "$output" \
        > batch.out 2> batch.err || status=$?
    [[ $status == 254 ]] || fail "a batch with a failing job: expected status 254, found $status: $(cat batch.err)"
    [[ -e compare/batch/same ]] || fail 'the job after a failing job wrote no output'
    if [[ $output == json ]]; then
        grep -Eq '^\[\{[^]]*"error":\{"code":254,"message":"[^"]+"\}.*"module":"Broken".*"module":"Same"' batch.out ||
            fail "the summary has no error of Broken: $(cat batch.out)"
        [[ ! -s batch.err ]] || fail "the batch printed to the standard error: $(cat batch.err)"
    else
        grep -Eq '^leanfran: Broken: .' batch.err || fail "the batch did not report Broken: $(cat batch.err)"
        grep -Eq '^Same: [0-9]+ functions, .* -> compare/batch/same$' batch.out || fail "the batch printed $(cat batch.out)"
    fi
done

case "$lang" in
    rust)
        mv rust/lib.rs rust/src/
        cp "$root/langs/Rust/Cargo.lock" rust/
        cat > rust/Cargo.toml <<MANIFEST
[package]
name = "generate-test"
version = "0.0.0"
edition = "2024"

[dependencies]
leanfran = { path = "$root/langs/Rust/crates/leanfran" }
MANIFEST
        cargo test --lib --manifest-path rust/Cargo.toml --target-dir "$root/langs/Rust/target"
        ;;
    python)
        uv run --project "$root/langs/Python" python python/check.py
        ;;
    swift)
        "$leanfran" --lang swift module generate --module-name Same --search-path "${search_path[@]}" \
            --swift-module Generated --as Renamed --output-dir compare > renamed.json
        grep -Fq 'public enum Renamed' compare/Renamed.swift
        grep -Fq 'import External' swift/generated/Report.swift
        if grep -Eq '^import Generated$' swift/generated/*.swift; then fail 'Swift self import'; fi
        swiftc "${swift_flags[@]}" -emit-library -static -emit-module -module-name External \
            -emit-module-path swift/External.swiftmodule swift/external/*.swift -o swift/libExternal.a
        swiftc "${swift_flags[@]}" -module-name Generated swift/generated/*.swift swift/Shared.swift \
            -lExternal -lLeanfran -o swift/shared
        swift/shared
        ;;
    cpp)
        "$leanfran" --lang cpp module generate --module-name Same --search-path "${search_path[@]}" \
            --cpp-namespace compare::text --as renamed --output-dir compare > renamed.json
        grep -Fxq 'namespace compare::text {' compare/renamed.hpp
        grep -Fxq '#include "external/settings.hpp"' cpp/generated/report.hpp
        if grep -Fq 'leanfran/rt.hpp' cpp/{external,generated}/*.hpp; then fail 'a public C++ header includes the runtime'; fi
        cpp_compile cpp/objects/external cpp/external/*.cpp
        cpp_compile cpp/objects/generated cpp/generated/*.cpp cpp/shared.cpp
        "${CXX:-c++}" cpp/objects/{external,generated}/*.o cpp/runtime/*.o -o cpp/shared
        cpp/shared
        ;;
    csharp)
        "$leanfran" --lang csharp module generate --module-name Same --search-path "${search_path[@]}" \
            --as Renamed --output-dir compare > renamed.json
        grep -Fxq 'public static class Renamed {' compare/Renamed.g.cs
        if grep -q '^namespace' compare/Renamed.g.cs; then fail 'a class without --csharp-namespace has a namespace'; fi
        csharp_run Shared
        ;;
    zig)
        "$leanfran" --lang zig module generate --module-name Same --search-path "${search_path[@]}" \
            --as renamed --output-dir compare > renamed.json
        diff compare/renamed.zig compare/same.zig || fail 'the name of the file changes its content'
        grep -Fq '@import("../external/choice.zig").Flag' zig/generated/report.zig
        grep -Fq '@import("area.zig").Rect' zig/generated/report.zig
        grep -Fq '@import("choice.zig").Flag' zig/generated/area.zig
        if grep -Fq 'pub const Rect =' zig/generated/report.zig; then fail 'report.zig defines a type of area.zig'; fi
        zig_build shared zig/main.zig test
        zig/shared
        ;;
    ruby)
        ruby --disable-gems -I"$root/langs/Ruby/lib" ruby/shared.rb
        ;;
    elixir)
        elixir_run shared elixir/external/*.ex elixir/generated/*.ex
        ;;
    kotlin)
        kotlin_run Shared kotlin/external kotlin/generated
        ;;
    dart)
        dart_run shared dart/external dart/generated
        ;;
    java)
        java_sources=()
        mapfile -d '' -t java_sources < <(find "$root/langs/Java/src/main/java" java/external java/generated -name '*.java' -print0 | sort -z)
        javac --release 21 -encoding UTF-8 -Xlint:all -Werror -d java/classes "${java_sources[@]}" java/Shared.java
        java -cp java/classes Shared
        ;;
    go)
        cd go
        go mod init example.com/shapes
        go mod edit -require=github.com/conao3/leanfran-go@v0.0.0 -replace="github.com/conao3/leanfran-go=$root/langs/Go"
        go build ./...
        go run .
        ;;
    typescript)
        cd typescript
        grep -Fq 'from "../models/Shapes.ts"' generated/Shapes/Area.ts
        grep -Fq 'from "./models/Shapes.ts"' generated/Report.ts
        grep -Fq 'from "../external/Choice.ts"' generated/Report.ts
        grep -Fq 'from "../external/Settings.ts"' generated/Report.ts
        mkdir -p node_modules
        ln -s "$root/langs/TypeScript" node_modules/leanfran
        node "$root/langs/TypeScript/node_modules/vite-plus/bin/vp" pack --no-config --no-dts check.ts
        node dist/check.mjs
        ;;
    php)
        cd php
        find generated external -type f -name '*.php' -exec php -l {} +
        php check.php "$root/langs/PHP/vendor/autoload.php"
        ;;
    clojure)
        for module in Report:report Shapes.Area:shapes.area Shapes:shapes; do
            name=${module#*:}
            file=generated/${name//.//}.clj
            "$leanfran" --lang clojure module generate --module-name "${module%:*}" --clojure-namespace "generated.$name" \
                --search-path "${search_path[@]}" --output-file "compare/$file" > /dev/null
            diff "compare/$file" "clojure/src/$file" || fail "$file differs from module generate"
        done
        cat > cljc.toml <<'CLJC'
[[generate]]
lang = "clojure"
target = "cljc"
lake-dir = "."
output-dir = "clojure-portable/src"
path = "portable"
modules = ["Same"]
CLJC
        cp cljc.toml leanfran.toml
        LAKE="$work/no-lake" expect_status 0 "$leanfran" config check
        "$leanfran" generate > /dev/null
        "$leanfran" --lang clojure module generate --target cljc --module-name Same --clojure-namespace portable.same \
            --search-path "${search_path[@]}" --output-file compare/portable/same.cljc > /dev/null
        diff compare/portable/same.cljc clojure-portable/src/portable/same.cljc || fail "portable/same.cljc differs from module generate --target cljc"
        cp clojure/leanfran.toml leanfran.toml
        cd clojure
        cat > deps.edn <<DEPS
{:paths ["src" "../clojure-portable/src" "."]
 :deps {org.clojure/clojure {:mvn/version "1.12.7"}
        org.clojure/clojurescript {:mvn/version "1.12.42"}
        io.github.conao3/leanfran {:local/root "$root/langs/Clojure"}}}
DEPS
        clojure -M -e "(require 'check 'portable.same) (assert (= 3 (portable.same/twice 1)))"
        cat > ../clojure-portable/src/portable/run.cljs <<'CLJS'
(ns portable.run
  (:require [portable.same :as same]))

(defn -main [& _]
  (assert (= 3 (same/twice 1))))

(set! *main-cli-fn* -main)
CLJS
        clojure -M -m cljs.main -t nodejs -o ../clojure-portable/out.js -c portable.run
        node ../clojure-portable/out.js
        ;;
    c)
        grep -Fq 'struct LF_LEAN("Shapes.Point") area_shapes_point' c/generated/area/area.h ||
            fail 'area.h does not define its Shapes.Point'
        grep -Fq 'struct LF_LEAN("Shapes.Packet") report_shapes_packet_shapes_status' c/generated/report/report.h ||
            fail 'report.h does not define its Shapes.Packet Shapes.Status'
        module_generate Shapes.Area compare/area --prefix area
        diff -r compare/area c/generated/area || fail 'c/generated/area differs from module generate'
        for dir in c/contract c/external/* c/generated/*; do
            "$leanfran" --lang c build --output-dir "$dir" > /dev/null
        done
        "$leanfran" --lang c sync > /dev/null
        "$leanfran" --lang c status
        "$leanfran" generate > /dev/null
        "$leanfran" --lang c status
        make -C c > /dev/null
        c/bounds
        [[ $(c/main) == 'total=12 status=ready enabled=1 level=3' ]] || fail "c/main printed '$(c/main)'"
        [[ $(c/flags) == 'flags enabled=1' ]] || fail "c/flags printed '$(c/flags)'"
        [[ $(c/app) == 'area=12 doubled=24' ]] || fail "c/app printed '$(c/app)'"
        ;;
esac

echo "test-generate.sh: $lang project generation, shared types, nested bindings, @[csimp] imports, failing batch jobs and another Lean version passed"
