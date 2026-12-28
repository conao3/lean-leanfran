#!/usr/bin/env bash
# Print the host backends that the NUL-terminated paths of the standard input affect: ci-backends.sh [--all]
# With --verilog, --sql or --dynamodb, print whether they affect that synthesis target.
# With --secondary [--all], print the backends whose `check-secondary` a pull request runs: those with a change of
# their own files and, after a change of the flake, all of them. Other shared files select the first version only.
set -euo pipefail

if [[ ${1:-} == --secondary ]]; then
    secondary=(Python TypeScript Clojure PHP Go Java Ruby Elixir Kotlin Cpp)
    declare -A own=()
    if [[ ${2:-} == --all ]]; then
        for backend in "${secondary[@]}"; do own[$backend]=1; done
    else
        while IFS= read -r -d '' path; do
            for backend in "${secondary[@]}"; do
                case "$path" in
                    flake.nix | flake.lock | "langs/$backend/"* | "maint/$backend/"* | "docs/${backend,,}-"*.md) own[$backend]=1 ;;
                esac
            done
            case "$path" in
                langs/Java/* | maint/Java/*) own[Kotlin]=1 ;; # Kotlin builds on the runtime and the externs of Java.
            esac
        done
    fi
    separator=
    printf '['
    for backend in "${secondary[@]}"; do
        if [[ ${own[$backend]:-} ]]; then
            printf '%s"%s"' "$separator" "$backend"
            separator=,
        fi
    done
    printf ']\n'
    exit
fi

verilog=false
sql=false
dynamodb=false
if [[ ${1:-} == --verilog ]]; then verilog=true; fi
if [[ ${1:-} == --sql ]]; then sql=true; fi
if [[ ${1:-} == --dynamodb ]]; then dynamodb=true; fi
all='["Rust","Python","TypeScript","Clojure","PHP","Go","C","Java","Ruby","Swift","CSharp","Elixir","Kotlin","Dart","Zig","Cpp","Elisp"]'
if [[ ${1:-} == --all ]]; then
    printf '%s\n' "$all"
    exit
fi

everything() {
    if $verilog || $sql || $dynamodb; then echo true; else printf '%s\n' "$all"; fi
    exit
}

declare -A selected=()
while IFS= read -r -d '' path; do
    case "$path" in
        docs/rust-guide.md | docs/rust-development.md) selected[Rust]=1 ;;
        docs/python-guide.md | docs/python-development.md) selected[Python]=1 ;;
        docs/typescript-guide.md | docs/typescript-development.md) selected[TypeScript]=1 ;;
        docs/clojure-guide.md | docs/clojure-development.md) selected[Clojure]=1 ;;
        docs/php-guide.md | docs/php-development.md) selected[PHP]=1 ;;
        docs/go-guide.md | docs/go-development.md) selected[Go]=1 ;;
        docs/c-guide.md | docs/c-development.md) selected[C]=1 ;;
        docs/java-guide.md | docs/java-development.md) selected[Java]=1 ;;
        docs/ruby-guide.md | docs/ruby-development.md) selected[Ruby]=1 ;;
        docs/swift-guide.md | docs/swift-development.md) selected[Swift]=1 ;;
        docs/csharp-guide.md | docs/csharp-development.md) selected[CSharp]=1 ;;
        docs/elixir-guide.md | docs/elixir-development.md) selected[Elixir]=1 ;;
        docs/kotlin-guide.md | docs/kotlin-development.md) selected[Kotlin]=1 ;;
        docs/dart-guide.md | docs/dart-development.md) selected[Dart]=1 ;;
        docs/zig-guide.md | docs/zig-development.md) selected[Zig]=1 ;;
        docs/elisp-guide.md | docs/elisp-development.md) selected[Elisp]=1 ;;
        docs/cpp-guide.md | docs/cpp-development.md) selected[Cpp]=1 ;;
        docs/verilog-*.md | langs/Verilog/* | maint/Verilog/*) selected[Verilog]=1 ;;
        docs/sql-*.md | langs/SQL/* | maint/SQL/*) selected[SQL]=1 ;;
        docs/dynamodb-*.md | langs/DynamoDB/* | maint/DynamoDB/*) selected[DynamoDB]=1 ;;
        langs/Rust/Cargo.toml)
            # flake.nix reads the shared release version from this file.
            everything
            ;;
        langs/*/* | maint/*/*)
            backend=${path#*/}
            backend=${backend%%/*}
            case "$backend" in
                Rust|Python|TypeScript|Clojure|PHP|Go|C|Java|Ruby|Swift|CSharp|Elixir|Kotlin|Dart|Zig|Cpp|Elisp) selected[$backend]=1 ;;
                *) everything ;;
            esac
            ;;
        *) everything ;;
    esac
    case "$path" in
        langs/Go/*) selected[C]=1 ;; # C compares schemas with Go.
        langs/PHP/* | langs/TypeScript/*) selected[Go]=1 ;; # Go checks PHP externs and TypeScript schemas.
        langs/Java/* | maint/Java/*) selected[Kotlin]=1 ;; # Kotlin builds on the runtime and the externs of Java.
        langs/Python/LeanPython/RuntimeExterns.lean) selected[PHP]=1 ;; # PHP checks Python extern coverage.
        langs/C/LeanC/Verify/Flags.lean) selected[Cpp]=1 ;; # C++ checks stopping-sanitizer and layout flag parity.
    esac
done

if $verilog; then
    if [[ ${selected[Verilog]:-} ]]; then echo true; else echo false; fi
    exit
fi
if $sql; then
    if [[ ${selected[SQL]:-} ]]; then echo true; else echo false; fi
    exit
fi
if $dynamodb; then
    if [[ ${selected[DynamoDB]:-} ]]; then echo true; else echo false; fi
    exit
fi

separator=
printf '['
for backend in Rust Python TypeScript Clojure PHP Go C Java Ruby Swift CSharp Elixir Kotlin Dart Zig Cpp Elisp; do
    if [[ ${selected[$backend]:-} ]]; then
        printf '%s"%s"' "$separator" "$backend"
        separator=,
    fi
done
printf ']\n'
