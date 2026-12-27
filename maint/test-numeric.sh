#!/usr/bin/env bash
# Compare the numeric operations of the generated code with native Lean on limits of every type (maint/numeric-matrix.lean):
# test-numeric.sh <leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>
# With LEANFRAN_CACHE_DIR, its directory numeric-matrix keeps the results of native Lean. The name of a result is the
# hash of the program, of the version and of the directory of Lean. LEANFRAN_NO_CACHE=1 leaves the cache out.
set -euo pipefail

usage='usage: maint/test-numeric.sh <path to leanfran> <rust|python|typescript|clojure|php|go|c|java|ruby|swift|csharp|elixir|kotlin|dart|zig|cpp>'
leanfran=$(realpath "${1:?$usage}")
lang=${2:?$usage}
root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
cache=
if [[ -n ${LEANFRAN_CACHE_DIR:-} && ${LEANFRAN_NO_CACHE:-} != 1 ]] && command -v sha256sum >/dev/null; then
    cache=$LEANFRAN_CACHE_DIR/numeric-matrix
    [[ $cache == /* ]] || cache=$PWD/$cache
fi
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

# run_native: sets $native to the last line that native Lean prints for Native.lean.
run_native() {
    local entry='' key
    if [[ -n $cache ]]; then
        key=$({ lean --version && lean --print-prefix && cat Native.lean; } | sha256sum)
        entry=$cache/${key%% *}
        if [[ -f $entry ]]; then
            native=$(<"$entry")
            if [[ $native =~ ^[0-9]+$ ]]; then return; fi
        fi
    fi
    native=$(lean --run Native.lean | tail -n 1)
    [[ $native =~ ^[0-9]+$ ]] || { printf 'test-numeric.sh: native Lean printed %s\n' "$native" >&2; exit 1; }
    if [[ -n $entry ]]; then
        # Scripts that run at the same time replace the file as a whole. A result that cannot be kept is no failure.
        { mkdir -p "$cache" && printf '%s\n' "$native" >"$entry.$$" && mv "$entry.$$" "$entry"; } ||
            printf 'test-numeric.sh: could not write %s\n' "$entry" >&2
    fi
}

# matrix <group>...: sets $native and $generated to a hash of the groups.
matrix() {
    local block list
    list=$(printf ', %s n.toNat' "$@")
    block="$text
def twice (n : UInt32) : UInt32 :=
  UInt32.ofNat ((row 0 [${list#, }]).toNat % 4294967291)
def unwritten (n : UInt32) : UInt32 := n"
    printf '%s\ndef main : IO Unit := IO.println (twice 3)\n' "$block" >Native.lean
    run_native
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
