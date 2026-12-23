#!/usr/bin/env bash
# A definition that needs a missing extern stops the generation with 254 and names the extern and the root.
set -euo pipefail
source "$(dirname "$0")/env.sh"
generate() {
    lake env ../../.lake/build/bin/leanfran --lang elixir module generate \
        --elixir-module MyApp.Unsupported --module-name LeanElixirTest.Unsupported "$@"
}
rm -rf "$out/limits" "$out/limits-"*
# rejected <definition> <extern>
rejected() {
    local status=0
    generate --hidden-roots "Unsupported.$1" --roots Unsupported.plain --output-dir "$out/limits" > "$out/limits-$1.json" || status=$?
    if [[ $status != 254 ]] || ! grep -Eq "externs not in the runtime: .*\b$2 \(used by Unsupported\.$1\)" "$out/limits-$1.json"; then
        echo "test-limits.sh: $1 needs $2, but the generation ended with $status: $(cat "$out/limits-$1.json")" >&2
        return 1
    fi
}
pids=()
while read -r name symbol; do
    rejected "$name" "$symbol" &
    pids+=($!)
done <<'CASES'
spawn lean_io_process_spawn
wait lean_io_process_child_wait
tryWait lean_io_process_child_try_wait
kill lean_io_process_child_kill
pid lean_io_process_child_pid
takeStdin lean_io_process_child_take_stdin
task lean_io_as_task
await lean_task_get_own
lazy lean_mk_thunk
force lean_thunk_get_own
ready lean_thunk_pure
CASES
for pid in "${pids[@]}"; do wait "$pid"; done
[[ ${#pids[@]} == 11 && ! -e $out/limits ]]
generate --roots Unsupported.plain --output-dir "$out/limits" --as other_name > /dev/null
grep -qx 'defmodule MyApp.OtherName.Internal do' "$out/limits/other_name.ex"

# A function of the BEAM has at most 255 parameters, so a definition with more has no public function.
grep -Eq '"name":"Vectors.manyArgs","reason":"more than 255 parameters"' "$out/summary.json"
