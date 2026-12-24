#!/usr/bin/env bash
# Start publish-dart.yml on the tag and wait for its result. The job `pubdev` of publish.yml runs this in a checkout of
# the tag, with TAG=vX.Y.Z, GITHUB_REPOSITORY and GH_TOKEN. The token needs the permission `actions: write`.
#
# These variables change the waiting:
#   LEANFRAN_PUB_DISPATCH_TRIES     the number of lookups of the new run, 60 by default
#   LEANFRAN_PUB_DISPATCH_INTERVAL  the seconds between them, 2 by default
#   LEANFRAN_PUB_WATCH_TRIES        the number of lookups of its result, 120 by default
#   LEANFRAN_PUB_WATCH_INTERVAL     the seconds between them, 10 by default
set -euo pipefail
workflow=publish-dart.yml
dispatch_tries=${LEANFRAN_PUB_DISPATCH_TRIES:-60}
dispatch_interval=${LEANFRAN_PUB_DISPATCH_INTERVAL:-2}
watch_tries=${LEANFRAN_PUB_WATCH_TRIES:-120}
watch_interval=${LEANFRAN_PUB_WATCH_INTERVAL:-10}

fail() {
    echo "dispatch-publish.sh: $*" >&2
    exit 1
}
is_id() { [[ $1 =~ ^[1-9][0-9]*$ ]]; }

[[ ${TAG:-} =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail "TAG must be vX.Y.Z, found '${TAG:-}'"
[[ -n ${GITHUB_REPOSITORY:-} ]] || fail 'GITHUB_REPOSITORY must be <owner>/<repository>'
tag_sha=$(git rev-parse HEAD)

# runs <limit>: the latest runs that a dispatch started.
runs() {
    gh run list -R "$GITHUB_REPOSITORY" --workflow "$workflow" --event workflow_dispatch --limit "$1" \
        --json databaseId,headBranch,headSha
}

prev_id=$(runs 1 | jq -r '.[0].databaseId // 0') || fail "could not list the runs of $workflow"
response=$(gh api -X POST "repos/$GITHUB_REPOSITORY/actions/workflows/$workflow/dispatches" \
    -H 'X-GitHub-Api-Version: 2026-03-10' -f ref="refs/tags/$TAG" -F return_run_details=true) ||
    fail "could not start $workflow on $TAG"

# An answer without a body, such as that of HTTP 204, has no run.
run_id=$(jq -r '.workflow_run_id? // empty' <<<"$response" 2>/dev/null) || run_id=
if ! is_id "$run_id"; then
    run_id=
    for ((i = 1; i <= dispatch_tries; i++)); do
        # A failed lookup counts as one without the run.
        if found=$(runs 20 | jq -r --argjson prev "$prev_id" --arg tag "$TAG" --arg sha "$tag_sha" '
            [.[] | select(.databaseId > $prev and .headSha == $sha and
                (.headBranch == $tag or .headBranch == "" or .headBranch == null))]
            | sort_by(.databaseId) | first | .databaseId // empty') && is_id "$found"; then
            run_id=$found
            break
        fi
        ((i == dispatch_tries)) || sleep "$dispatch_interval"
    done
fi
is_id "$run_id" || fail "no run of $workflow for $TAG appeared"
echo "run $run_id of $workflow for $TAG"

for ((i = 1; i <= watch_tries; i++)); do
    # An error of the API can go away, so the next lookup tries again.
    if view=$(gh run view "$run_id" -R "$GITHUB_REPOSITORY" --json status,conclusion) &&
        state=$(jq -r '"\(.status) \(.conclusion)"' <<<"$view"); then
        case $state in
            'completed success')
                echo "run $run_id succeeded"
                exit
                ;;
            completed\ *) fail "run $run_id ended with the conclusion '${state#completed }'" ;;
        esac
    fi
    ((i == watch_tries)) || sleep "$watch_interval"
done
fail "run $run_id did not end after $watch_tries lookups"
