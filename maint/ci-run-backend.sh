#!/usr/bin/env bash
# Run one check of a backend in a lane of ci.yml, which sets these variables.
#   BACKEND     the directory of langs/
#   TARGET      the target of langs/$BACKEND/Makefile, run in the development shell NIX_SHELL
#   SECONDARY   without TARGET: the backends that `ci-backends.sh --secondary` prints
#   JOBS        the number of commands at a time (the number of processors by default)
# Without TARGET, `make check` enters every shell of the backend. A pull request that leaves out the second version of
# the backend runs `make check-primary`, which enters the first shell only.
#
# The check uses what the build job has left: the compiler in .lake/build, which is not built again, and the build of
# tests/generate, from which maint/test-generate.sh starts. LEANFRAN_CACHE_DIR is that of the root Makefile.
# The status is that of the check. The time, the processor time and the memory go to the standard error.
set -euo pipefail
cd "$(dirname "$0")/.."

export JOBS="${JOBS:-$(nproc 2>/dev/null || echo 2)}"
export LEANFRAN_CACHE_DIR="${LEANFRAN_CACHE_DIR:-$PWD/.lake/leanfran-cache}"
if [[ -f .lake/build/bin/leanfran && -x .lake/build/bin/leanfran ]]; then export LEANFRAN_COMPILER_BUILT=1; fi
if [[ -d tests/generate/.lake/build ]]; then export LEANFRAN_GENERATE_SEED="$PWD/tests/generate"; fi

if [[ -n ${TARGET:-} ]]; then
    label="${BACKEND:?} $TARGET"
    command=(nix develop ".#${NIX_SHELL:?}" -c make -C "langs/$BACKEND" "$TARGET")
else
    target=check
    if [[ ${GITHUB_EVENT_NAME:-} == pull_request && ${SECONDARY:?} != *"\"${BACKEND:?}\""* ]]; then target=check-primary; fi
    label="${BACKEND:?} $target"
    command=(make "$target" BACKENDS="$BACKEND")
fi

# GNU time also knows the memory. Without it, `times` of Bash has the processor time. Neither counts the builds of the
# Nix daemon and processes that outlive their parents.
usage=$(mktemp)
trap 'rm -f -- "$usage"' EXIT
gnu_time=false
if /usr/bin/time -f '%U %S %M' -o "$usage" true 2>/dev/null; then
    gnu_time=true
    command=(/usr/bin/time -f '%U %S %M' -o "$usage" "${command[@]}")
fi
report() {
    local user system memory
    # GNU time writes a line about the status first when the check fails. The last line of `times` is that of the
    # processes that have ended. A pipe would run `times` in a new process, which has none.
    if ! $gnu_time; then times >"$usage"; fi
    read -r user system memory < <(tail -n 1 "$usage")
    if $gnu_time; then memory="$((memory / 1024)) MB" user+=s system+=s; else memory=unknown; fi
    echo "ci-run-backend.sh: $label: status $status after $((SECONDS - start))s, processor time $user user and $system system, largest process $memory, JOBS=$JOBS"
}
start=$SECONDS
status=0
"${command[@]}" || status=$?
report >&2 || true
exit "$status"
