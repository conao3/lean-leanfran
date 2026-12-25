#!/usr/bin/env bash
# Run the checks of one job of ci.yml, which sets these variables.
#   BACKEND     the directory of langs/
#   TARGET      the target of langs/$BACKEND/Makefile, run in the development shell NIX_SHELL
#   SECONDARY   without TARGET: the backends that `ci-backends.sh --secondary` prints
# Without TARGET, `make check` enters every shell of the backend. A pull request that leaves out the second version of
# the backend runs `make check-primary`, which enters the first shell only.
set -euo pipefail
cd "$(dirname "$0")/.."

if [[ -n ${TARGET:-} ]]; then
    exec nix develop ".#${NIX_SHELL:?}" -c make -C "langs/${BACKEND:?}" "$TARGET"
fi
target=check
if [[ ${GITHUB_EVENT_NAME:-} == pull_request && ${SECONDARY:?} != *"\"${BACKEND:?}\""* ]]; then target=check-primary; fi
exec make "$target" BACKENDS="${BACKEND:?}"
