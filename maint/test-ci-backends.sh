#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."

check() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

verilog() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --verilog)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected Verilog %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

sql() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --sql)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected SQL %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

dynamodb() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --dynamodb)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected DynamoDB %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

secondary() {
    local expected=$1 actual
    shift
    actual=$(printf '%s\0' "$@" | bash maint/ci-backends.sh --secondary)
    if [[ $actual != "$expected" ]]; then
        printf 'Expected the secondary versions %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}

all='["Rust","Python","TypeScript","Clojure","PHP","Go","C","Java","Ruby","Swift","CSharp","Elixir","Kotlin","Dart","Zig","Cpp","Elisp"]'
test "$(bash maint/ci-backends.sh --all)" = "$all"
test "$(bash maint/ci-backends.sh </dev/null)" = '[]'
check '["Rust"]' langs/Rust/crates/example.rs
check '["Python","Clojure"]' langs/Python/src/fixture.py maint/Clojure/test-diff.sh
check '["Python","PHP"]' langs/Python/LeanPython/RuntimeExterns.lean
check '["C"]' langs/C/support/leanfran.c
check '["Go","C"]' langs/Go/LeanGo/Emit.lean
check '["PHP","Go"]' langs/PHP/LeanPhp/RuntimeExterns.lean
check '["TypeScript","Go"]' $'langs/TypeScript/file with\nnewline.ts'
check "$all" langs/Python/src/fixture.py flake.lock
check "$all" langs/Rust/Cargo.toml
check '["C"]' docs/c-guide.md
check '["Java"]' docs/java-guide.md docs/java-development.md
check '["Ruby"]' docs/ruby-guide.md docs/ruby-development.md
check '["Ruby"]' langs/Ruby/lib/leanfran/rt.rb maint/Ruby/test-diff.sh
check '["Java","Kotlin"]' langs/Java/pom.xml maint/Java/test-diff.sh
check '["Java","Kotlin"]' maint/Java/gen-externs
check '["Clojure","Java","Kotlin"]' langs/Clojure/deps.edn langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java
check '["Rust"]' docs/rust-guide.md langs/Rust/crates/example.rs
check "$all" docs/add-language.md
check "$all" maint/new-backend/test.sh
check '["Swift"]' langs/Swift/LeanSwift.lean maint/Swift/test-diff.sh docs/swift-development.md
check '["CSharp"]' langs/CSharp/LeanCSharp.lean maint/CSharp/test-diff.sh docs/csharp-development.md
check '["Elixir"]' langs/Elixir/mix.exs maint/Elixir/test-diff.sh docs/elixir-development.md
check '["Kotlin"]' langs/Kotlin/LeanKotlin.lean maint/Kotlin/test-smoke.sh docs/kotlin-guide.md docs/kotlin-development.md
check '["Dart"]' langs/Dart/LeanDart.lean maint/Dart/test-diff.sh docs/dart-guide.md docs/dart-development.md
check '["Zig"]' langs/Zig/LeanZig.lean maint/Zig/test-diff.sh docs/zig-guide.md docs/zig-development.md
check '["Cpp"]' langs/Cpp/LeanCpp.lean maint/Cpp/test-core.sh docs/cpp-guide.md docs/cpp-development.md
check '["Elisp"]' langs/Elisp/LeanElisp.lean maint/Elisp/test.sh docs/elisp-guide.md docs/elisp-development.md
check '["C","Cpp"]' langs/C/LeanC/Verify/Flags.lean
check '[]' langs/Verilog/LeanVerilog.lean maint/Verilog/test-diff.sh docs/verilog-development.md
check '["Python"]' langs/Verilog/LeanVerilog.lean langs/Python/src/fixture.py
test "$(bash maint/ci-backends.sh --verilog </dev/null)" = false
verilog true langs/Verilog/LeanVerilog.lean
verilog true langs/Python/src/fixture.py maint/Verilog/test-diff.sh
verilog true docs/verilog-development.md
verilog true Leanfran/Header.lean
verilog true langs/Python/src/fixture.py flake.lock
verilog true langs/Rust/Cargo.toml
verilog false langs/Python/src/fixture.py maint/Go/test-diff.sh docs/c-guide.md
check '[]' langs/SQL/LeanSql.lean maint/SQL/test-diff.sh docs/sql-development.md
check '["Python"]' langs/SQL/LeanSql.lean langs/Python/src/fixture.py
verilog false langs/SQL/LeanSql.lean maint/SQL/test-diff.sh docs/sql-guide.md
test "$(bash maint/ci-backends.sh --sql </dev/null)" = false
sql true langs/SQL/LeanSql.lean
sql true langs/Python/src/fixture.py maint/SQL/test-diff.sh
sql true docs/sql-guide.md
sql true docs/sql-development.md
sql true Leanfran/Header.lean
sql true langs/Python/src/fixture.py flake.lock
sql true langs/Rust/Cargo.toml
sql false langs/Python/src/fixture.py maint/Go/test-diff.sh docs/c-guide.md
sql false langs/Verilog/LeanVerilog.lean maint/Verilog/test-diff.sh docs/verilog-guide.md
check '[]' langs/DynamoDB/LeanDynamo.lean maint/DynamoDB/test-diff.sh docs/dynamodb-development.md
check '["Python"]' langs/DynamoDB/LeanDynamo.lean langs/Python/src/fixture.py
verilog false langs/DynamoDB/LeanDynamo.lean maint/DynamoDB/test-diff.sh docs/dynamodb-guide.md
sql false langs/DynamoDB/LeanDynamo.lean maint/DynamoDB/test-diff.sh docs/dynamodb-guide.md
test "$(bash maint/ci-backends.sh --dynamodb </dev/null)" = false
dynamodb true langs/DynamoDB/LeanDynamo.lean
dynamodb true langs/Python/src/fixture.py maint/DynamoDB/test-diff.sh
dynamodb true docs/dynamodb-guide.md
dynamodb true docs/dynamodb-development.md
dynamodb true Leanfran/Header.lean
dynamodb true langs/Python/src/fixture.py flake.lock
dynamodb true langs/Rust/Cargo.toml
dynamodb false langs/Python/src/fixture.py maint/Go/test-diff.sh docs/c-guide.md
dynamodb false langs/SQL/LeanSql.lean maint/SQL/test-diff.sh docs/sql-guide.md

all_secondary='["Python","TypeScript","Clojure","PHP","Go","Java","Ruby","Elixir","Kotlin","Cpp"]'
test "$(bash maint/ci-backends.sh --secondary --all)" = "$all_secondary"
test "$(bash maint/ci-backends.sh --secondary </dev/null)" = '[]'
# One backend, by each of its directories and guides.
for backend in Python TypeScript Clojure PHP Go Ruby Elixir Kotlin Cpp; do
    for path in "langs/$backend/Makefile" "maint/$backend/test.sh" "docs/${backend,,}-guide.md" "docs/${backend,,}-development.md"; do
        secondary "[\"$backend\"]" "$path"
    done
done
secondary '["Java"]' docs/java-guide.md docs/java-development.md
secondary '["Java","Kotlin"]' langs/Java/pom.xml
secondary '["Java","Kotlin"]' maint/Java/gen-externs
secondary '["Ruby","Cpp"]' langs/Cpp/src/rt_core.cpp $'langs/Ruby/file with\nnewline.rb'
# Backends without a second version, and inputs of another backend.
secondary '[]' langs/Rust/crates/example.rs langs/CSharp/src/File.cs docs/c-guide.md
secondary '["PHP"]' langs/PHP/LeanPhp/RuntimeExterns.lean
secondary '["Python","TypeScript"]' langs/TypeScript/src/mcp.ts langs/Python/LeanPython/RuntimeExterns.lean
secondary '[]' langs/CSharp/src/File.cs langs/C/LeanC/Verify/Flags.lean
# Shared and unknown files run the first version of every backend.
for path in Leanfran/Header.lean maint/test-csimp.sh Makefile docs/add-language.md unknown langs/New/Makefile langs/Rust/Cargo.toml .github/workflows/ci.yml; do
    check "$all" "$path"
    secondary '[]' "$path"
done
secondary '["Ruby"]' Leanfran/Header.lean langs/Ruby/lib/leanfran/rt.rb
secondary "$all_secondary" flake.nix
secondary "$all_secondary" langs/Rust/crates/example.rs flake.lock

# The workflow reads the paths of a rename and of a deletion from git diff.
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
repo() { git -C "$work" -c user.name=test -c user.email=test@example.com -c commit.gpgsign=false -c core.hooksPath=/dev/null "$@"; }
repo init -q
mkdir -p "$work/langs/Ruby" "$work/langs/Elixir" "$work/langs/Go"
seq 100 >"$work/langs/Ruby/moved"
seq 200 >"$work/langs/Go/deleted"
repo add . && repo commit -qm base
repo mv langs/Ruby/moved langs/Elixir/moved && repo commit -qm rename
repo rm -q langs/Go/deleted && repo commit -qm delete
changed() { repo diff --name-only --no-renames -z "$1" "$2" | bash maint/ci-backends.sh "${@:3}"; }
test "$(changed HEAD~2 HEAD~1)" = '["Ruby","Elixir"]'
test "$(changed HEAD~2 HEAD~1 --secondary)" = '["Ruby","Elixir"]'
test "$(changed HEAD~1 HEAD --secondary)" = '["Go"]'
if [[ $(grep -c 'git diff --name-only --no-renames -z' .github/workflows/ci.yml) != 1 ]]; then
    echo 'ci.yml does not read the changed paths as this test does' >&2
    exit 1
fi

# The command that maint/ci-run-backend.sh runs for the variables of a check, in a directory without a build.
mkdir -p "$work/bin" "$work/tree/maint"
cp maint/ci-run-backend.sh "$work/tree/maint/"
for command in make nix; do
    cat >"$work/bin/$command" <<EOF
#!/bin/sh
echo "$command \$*"
echo "jobs=\$JOBS cache=\$LEANFRAN_CACHE_DIR built=\${LEANFRAN_COMPILER_BUILT:-} seed=\${LEANFRAN_GENERATE_SEED:-}" >"$work/variables"
exit "\${STATUS:-0}"
EOF
    chmod +x "$work/bin/$command"
done
backend_script() {
    env -u BACKEND -u TARGET -u NIX_SHELL -u SECONDARY -u JOBS -u LEANFRAN_CACHE_DIR -u LEANFRAN_COMPILER_BUILT \
        -u LEANFRAN_GENERATE_SEED "$@" PATH="$work/bin:$PATH" bash "$work/tree/maint/ci-run-backend.sh" 2>"$work/report"
}
run_backend() {
    local expected=$1 actual
    shift
    actual=$(backend_script "$@")
    if [[ $actual != "$expected" ]]; then
        printf 'Expected the command %s, got %s for [%s]\n' "$expected" "$actual" "$*" >&2
        exit 1
    fi
}
run_backend 'make check BACKENDS=Java' GITHUB_EVENT_NAME=push SECONDARY="$all_secondary" BACKEND=Java
run_backend 'make check BACKENDS=Rust' GITHUB_EVENT_NAME=push SECONDARY="$all_secondary" BACKEND=Rust
run_backend 'make check BACKENDS=Java' GITHUB_EVENT_NAME=pull_request SECONDARY='["Java","Kotlin"]' BACKEND=Java
run_backend 'make check-primary BACKENDS=Java' GITHUB_EVENT_NAME=pull_request SECONDARY='["Ruby"]' BACKEND=Java
run_backend 'make check-primary BACKENDS=Go' GITHUB_EVENT_NAME=pull_request SECONDARY='[]' BACKEND=Go
run_backend 'nix develop .#cpp14 -c make -C langs/Cpp check-secondary-runtime' \
    GITHUB_EVENT_NAME=pull_request SECONDARY='["Cpp"]' BACKEND=Cpp TARGET=check-secondary-runtime NIX_SHELL=cpp14

# The variables of the check, its status and the report.
variables() {
    local expected=$1
    shift
    backend_script BACKEND=Kotlin TARGET=check NIX_SHELL=kotlin "$@" >/dev/null
    if [[ $(<"$work/variables") != "$expected" ]]; then
        printf 'Expected the variables %s, got %s for [%s]\n' "$expected" "$(<"$work/variables")" "$*" >&2
        exit 1
    fi
}
cache=$work/tree/.lake/leanfran-cache
variables "jobs=$(nproc 2>/dev/null || echo 2) cache=$cache built= seed="
variables "jobs=3 cache=/cache built= seed=" JOBS=3 LEANFRAN_CACHE_DIR=/cache
mkdir -p "$work/tree/.lake/build/bin" "$work/tree/tests/generate/.lake/build"
touch "$work/tree/.lake/build/bin/leanfran"
variables "jobs=3 cache=$cache built= seed=$work/tree/tests/generate" JOBS=3
chmod +x "$work/tree/.lake/build/bin/leanfran"
variables "jobs=3 cache=$cache built=1 seed=$work/tree/tests/generate" JOBS=3
for expected in 0 2 143; do
    status=0
    backend_script BACKEND=Kotlin TARGET=check NIX_SHELL=kotlin JOBS=3 STATUS="$expected" >/dev/null || status=$?
    if [[ $status != "$expected" ]] ||
        ! grep -Eq "^ci-run-backend\.sh: Kotlin check: status $expected after [0-9]+s, processor time [0-9ms.]+ user and [0-9ms.]+ system, largest process ([0-9]+ MB|unknown), JOBS=3\$" "$work/report"; then
        printf 'ci-run-backend.sh: expected the status %s, got %s with the report:\n' "$expected" "$status" >&2
        cat "$work/report" >&2
        exit 1
    fi
done

# A backend that the selection or the jobs omit would pass CI without running a check.
for makefile in langs/*/Makefile; do
    backend=$(basename "$(dirname "$makefile")")
    if [[ $backend == Verilog || $backend == SQL || $backend == DynamoDB ]]; then continue; fi # Synthesis targets have their own steps.
    if [[ $all != *"\"$backend\""* ]]; then
        printf 'langs/%s is not a CI backend\n' "$backend" >&2
        exit 1
    fi
    if [[ $(printf 'langs/%s/Makefile\0' "$backend" | bash maint/ci-backends.sh) != *"\"$backend\""* ]]; then
        printf 'A change in langs/%s does not select its check\n' "$backend" >&2
        exit 1
    fi
    # The C checks are steps of their own.
    if [[ $backend != C ]] && ! grep -qx " *BACKEND: $backend" .github/workflows/ci.yml; then
        printf 'ci.yml has no check of langs/%s\n' "$backend" >&2
        exit 1
    fi
done
if ! grep -Eqx ' +(- )?run: make test-verilog' .github/workflows/ci.yml; then
    echo 'ci.yml has no check of langs/Verilog' >&2
    exit 1
fi
if ! grep -Eqx ' +(- )?run: make test-sql' .github/workflows/ci.yml; then
    echo 'ci.yml has no check of langs/SQL' >&2
    exit 1
fi
if ! grep -Eqx ' +(- )?run: make test-dynamodb' .github/workflows/ci.yml; then
    echo 'ci.yml has no check of langs/DynamoDB' >&2
    exit 1
fi
echo "ci-backends-test: registration, selection, secondary versions, cross-backend inputs, full-check fallback and the commands, variables and statuses of the checks passed"
