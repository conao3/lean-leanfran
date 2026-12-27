#!/usr/bin/env bash
# Compare the numeric externs of the Go runtime with Lean's C backend. JOBS sets the parallel workers (4 by default).
# test-out/numeric-cache/<sha256> keeps the oracle and its output for the other Go version. Every run generates the
# inputs, compares them with those of the entry, and evaluates all of them with a runtime built by the current Go.
set -euo pipefail
export LC_ALL=C LEAN_BACKTRACE=0
script=$(realpath "$0")
cd "$(dirname "$0")/../../langs/Go"
workers=${JOBS:-4}
[[ $workers =~ ^[1-9][0-9]*$ ]] || { echo "test-numeric.sh: JOBS must be a positive integer, found '$workers'" >&2; exit 2; }

mkdir -p test-out/_generated
tmp=$(mktemp -d "$PWD/test-out/_generated/numeric.XXXXXXXX")
stage=
trap 'rm -rf -- "$tmp" ${stage:+"$stage"}' EXIT

lean --stdin > "$tmp/externs.tsv" <<'LEAN'
import Lean
open Lean

unsafe def numericExterns : IO Unit := do
  enableInitializersExecution
  let env ← importModules #[{module := `Init}] {} (loadExts := true)
  let types := ["Nat", "Int", "UInt8", "UInt16", "UInt32", "UInt64", "USize",
    "Int8", "Int16", "Int32", "Int64", "ISize", "Float", "Float32", "Bool", "Char"]
  for (name, info) in env.constants.toList.mergeSort (fun a b => a.1.toString ≤ b.1.toString) do
    if types.contains (name.toString.splitOn ".").head! then
      if let some symbol := getExternNameFor env `c name then
        IO.println s!"{name}\t{symbol}\t{info.type}"
#eval numericExterns
LEAN

go run ../../maint/Go/numeric/main.go prepare "$tmp"
mkdir "$tmp/LeanGoTest"
cp LeanGoTest/{NumericOracle,NumericOracleMain}.lean "$tmp/LeanGoTest/"
oracle_inputs=(LeanGoTest/NumericOracle.lean LeanGoTest/NumericOracleMain.lean NumericDispatch.lean input panic-input)

# evaluate <program> <output>: run the program on all lines of input.
evaluate() {
    if ! "$1" < "$tmp/input" > "$2"; then
        printf '%s failed on input ' "$(basename "$1")" >&2
        sed -n "$(( $(wc -l < "$2") + 1 ))p" "$tmp/input" >&2
        return 1
    fi
}

# evaluate_panics <directory> <command...>: run the command once per line of panic-input. The files <line>.out,
# <line>.err and <line>.status of the directory hold the output, the errors and the exit status.
evaluate_panics() {
    local directory=$1 pids=() worker pid failed=0
    shift
    mkdir "$directory"
    for ((worker = 0; worker < workers; worker++)); do
        (
            line=0
            while IFS= read -r input; do
                ((++line % workers == worker)) || continue
                printf -v name '%s/%05d' "$directory" "$line"
                status=0
                "$@" <<< "$input" > "$name.out" 2> "$name.err" || status=$?
                echo "$status" > "$name.status"
            done < "$tmp/panic-input"
        ) &
        pids+=("$!")
    done
    for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
    return "$failed"
}

# The oracle runs with the loader and the libraries of its toolchain, so the paths of lean and leanc are in the key.
# leanc links with LEAN_CC if it is set, and the C library chooses its math functions by the features of the processor.
# The hash of this script covers the flags of leanc. An entry can therefore serve later runs and other machines.
features=$(grep -owEm 1 'avx2|fma|fma4' /proc/cpuinfo 2>/dev/null | sort -u | tr '\n' ' ') || true
key=$({
    lean --version &&
    realpath "$(command -v lean)" "$(command -v leanc)" &&
    printf 'LEAN_CC=%s features=%s\n' "${LEAN_CC:-}" "$features" &&
    sha256sum < "$script" &&
    (cd "$tmp" && sha256sum "${oracle_inputs[@]}")
} | sha256sum | cut -d ' ' -f 1)
cache=test-out/numeric-cache
entry=$PWD/$cache/$key
if [[ -d $entry ]]; then
    for file in "${oracle_inputs[@]}"; do
        cmp "$tmp/$file" "$entry/$file"
    done
    printf 'numeric oracle: reused %s\n' "$cache/$key"
else
    mkdir -p "$cache"
    stage=$(mktemp -d "$PWD/$cache/stage.XXXXXXXX")
    (
        cd "$tmp"
        export LEAN_PATH="$tmp"
        for module in NumericOracle NumericOracleMain; do
            source="LeanGoTest/$module"
            lean -o "$source.olean" -c "$source.c" "$source.lean"
        done
        lean -c NumericDispatch.c NumericDispatch.lean
        leanc -O2 -o "$stage/oracle" LeanGoTest/{NumericOracle,NumericOracleMain}.c NumericDispatch.c
    )
    evaluate "$stage/oracle" "$stage/oracle.out"
    evaluate_panics "$stage/panics" "$stage/oracle"
    mkdir "$stage/LeanGoTest"
    for file in "${oracle_inputs[@]}"; do
        cp "$tmp/$file" "$stage/$file"
    done
    if [[ ! -d $entry ]]; then mv "$stage" "$entry"; else rm -r "$stage"; fi
    stage=
    printf 'numeric oracle: built %s\n' "$cache/$key"
fi

gofmt -w "$tmp/dispatch.go"
go vet "$tmp/dispatch.go"
CGO_ENABLED=0 go build -o "$tmp/runtime" "$tmp/dispatch.go"

ln -s "$entry/oracle.out" "$tmp/oracle.out"
evaluate "$tmp/runtime" "$tmp/runtime.out"
go run ../../maint/Go/numeric/main.go compare "$tmp"

evaluate_panics "$tmp/panics" "$tmp/runtime"
panic_count=0
while IFS= read -r input; do
    printf -v name '%05d' "$((++panic_count))"
    for backend in oracle runtime; do
        if [[ $backend == oracle ]]; then results=$entry/panics; else results=$tmp/panics; fi
        status=$(< "$results/$name.status")
        if [[ "$status" != 1 ]]; then
            printf '%s exited %s for %s, expected 1\n' "$backend" "$status" "$input" >&2
            exit 1
        fi
    done
    diff -u "$entry/panics/$name.out" "$tmp/panics/$name.out"
    diff -u "$entry/panics/$name.err" "$tmp/panics/$name.err"
done < "$tmp/panic-input"
printf 'numeric panics: %d byte-identical\n' "$panic_count"
