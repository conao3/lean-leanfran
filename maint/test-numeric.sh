#!/usr/bin/env bash
# Compare the numeric operations of the generated code with native Lean on limits of every type (maint/numeric-matrix.lean):
# test-numeric.sh <leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>
set -euo pipefail

usage='usage: maint/test-numeric.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cd "$work"
run=()
export LEANFRAN_CLI=$leanfran
unset LEANFRAN_AUTO_SYNC
. "$root/maint/block-project.sh"

text=$(awk -v lang="$lang" '
    BEGIN { keep = 1 }
    /^-- languages:/ { keep = 0; for (i = 3; i <= NF; i++) if ($i == lang) keep = 1; next }
    /^--/ { next }
    keep' "$root/maint/numeric-matrix.lean")
groups=()
while IFS= read -r name; do groups+=("$name"); done < <(sed -n 's/^def \([a-z0-9]*\) (s : Nat) : UInt64 := pairs.*/\1/p' <<<"$text")

# matrix <group>...: sets $native and $generated to a hash of the groups.
matrix() {
    local block list
    list=$(printf ', %s n.toNat' "$@")
    block="$text
def twice (n : UInt32) : UInt32 :=
  UInt32.ofNat ((row 0 [${list#, }]).toNat % 4294967291)
def unwritten (n : UInt32) : UInt32 := n"
    printf '%s\ndef main : IO Unit := IO.println (twice 3)\n' "$block" >Native.lean
    native=$(lean --run Native.lean | tail -n 1)
    write "$block"
    if ! ${run[@]+"${run[@]}"} "$leanfran" --lang "$lang" sync >out 2>&1; then
        cat out >&2
        exit 1
    fi
    call 0 >out 2>err || { cat out err >&2; exit 1; }
    generated=$(head -n 1 out)
}

matrix "${groups[@]}"
if [[ $generated != "$native" ]]; then
    for name in "${groups[@]}"; do
        matrix "$name"
        [[ $generated == "$native" ]] || printf 'test-numeric.sh: %s: %s differs from native Lean\n' "$lang" "$name" >&2
    done
    exit 1
fi
printf 'test-numeric.sh: %s: %s passed\n' "$lang" "${groups[*]}"
