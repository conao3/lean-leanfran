#!/usr/bin/env bash
# Succeed when a Release run passed every check of a tag: check-release-run.sh <owner/repo> <vX.Y.Z>
# The job `Checks passed (vX.Y.Z)` of Release needs every check and names the tag, whose commit can differ from the
# commit that the run started on.
set -euo pipefail
repo=$1
tag=$2
runs=$(gh api "repos/$repo/actions/workflows/release.yml/runs?per_page=100" --jq '.workflow_runs[].id')
for run in $runs; do
    passed=$(gh api "repos/$repo/actions/runs/$run/jobs?filter=latest&per_page=100" \
        --jq '.jobs[] | select(.conclusion == "success") | .name')
    if grep -Fxq "Checks passed ($tag)" <<<"$passed"; then
        echo "Release run $run passed the checks of $tag"
        exit 0
    fi
done
echo "check-release-run.sh: no Release run passed the checks of $tag; run Release, or start Publish with allow_unchecked" >&2
exit 1
