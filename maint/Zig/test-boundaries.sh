#!/usr/bin/env bash
# Checks the public types and functions of generated modules: invalid literals, cycles, leaks, the JSON Schemas of the
# three dialects, functions of the host, and names that are the same in Zig.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
zig=$root/langs/Zig
fixtures=$root/tests/generate/zig/boundaries
cli=$root/.lake/build/bin/leanfran
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$zig/test-out/zig-global-cache}
mkdir -p "$ZIG_GLOBAL_CACHE_DIR"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
lake -d "$root" build -q leanfran
cp "$fixtures"/* "$work"
cd "$work"

fail() {
    printf 'test-boundaries.sh: %s\n' "$*" >&2
    exit 1
}

lean Boundaries.lean -o Boundaries.olean -i Boundaries.ilean
cat >jobs.json <<'JSON'
[{"module": "Boundaries", "output_file": "boundaries.zig", "block": "Boundaries", "block_hash": "0123abcd",
  "block_source": "def a := \"b\"\n", "uses": ["Other"], "source_file": "host.zig", "host_rel": "host.zig",
  "ident": "Boundaries"}]
JSON
"$cli" --lang zig module generate --batch jobs.json --search-path . >summary.json
grep -Fxq '// leanfran:key 0123abcd' boundaries.zig || fail 'no key of the block'
grep -Fq '    _ = @import("host.zig").Boundaries;' boundaries.zig || fail 'no reference to the host'
for skipped in 'wide:`Fin` with a bound above 64 bits' 'polymorphic:polymorphic' 'otherError:unsupported EIO error type'; do
    grep -Fq "\"name\":\"Boundaries.${skipped%%:*}\",\"reason\":\"${skipped#*:}" summary.json ||
        fail "no reason ${skipped#*:} in $(cat summary.json)"
done
if grep -Fq 'Boundaries.hidden' boundaries.zig; then fail 'a private function is public'; fi

# compile <program> <command> <option>...
printf 'pub const rc_check: bool = true;\n' >options.zig
compile() {
    zig "${@:2}" --cache-dir "$work/cache" -femit-bin="$1" --dep leanfran -Mroot=main.zig \
        --dep leanfran_options -Mleanfran="$zig/src/leanfran.zig" -Mleanfran_options=options.zig
}
pids=()
{ compile debug test --test-no-exec -ODebug && ./debug; } & pids+=($!)
{ compile fast test --test-no-exec -OReleaseFast && ./fast; } & pids+=($!)
{ compile samples build-exe -ODebug && ./samples >samples.txt && python3 check_schema.py samples.txt; } & pids+=($!)
status=0
for pid in "${pids[@]}"; do wait "$pid" || status=1; done
[[ $status == 0 ]] || fail 'a program failed'

# clash <module> <text of the module> <name> <name>: both Lean names are in the message, and no file is written.
clash() {
    local status=0
    printf '%b' "$2" >"$1.lean"
    lean "$1.lean" -o "$1.olean"
    "$cli" --lang zig module generate --module-name "$1" --search-path . --output-file "$1.zig" --output text \
        >"$1.log" 2>&1 || status=$?
    [[ $status == 254 ]] || fail "$1: exit code $status instead of 254: $(cat "$1.log")"
    grep -Fq "'$3' and '$4' have the same name in Zig" "$1.log" || fail "$1: $(cat "$1.log")"
    [[ ! -e $1.zig ]] || fail "$1: a rejected module was written"
}
clash ClashField 'structure ClashField.T where\n  fooBar : Nat\n  foo_bar : Nat\n' ClashField.T.fooBar ClashField.T.foo_bar
clash ClashTag 'inductive ClashTag.T where\n  | fooBar\n  | foo_bar\n' ClashTag.T.fooBar ClashTag.T.foo_bar
clash ClashPayload 'inductive ClashPayload.T where\n  | a (xY x_y : Nat)\n  | b\n' ClashPayload.T.a.xY ClashPayload.T.a.x_y
clash ClashUse 'structure Other.T where\n  a : Nat\n  A : Nat\ndef ClashUse.f (x : Other.T) := x\n' Other.T.a Other.T.A
echo 'test-boundaries.sh: passed'
