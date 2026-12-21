#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
compiler=$PWD/.lake/build/bin/leanfran
tag=v$("$compiler" --version | awk '{print $2}')
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
mirror=$work/leanfran-swift.git
snapshot=$work/snapshot
git init -q --bare --initial-branch=master "$mirror"
maint/Swift/mirror-snapshot.sh "$tag" "$snapshot"
push_snapshot() { maint/Swift/mirror-push.sh "$tag" "$snapshot" "$mirror"; }
push_snapshot
[[ $(git -C "$mirror" ls-tree --name-only "$tag") == $'LICENSE\nPackage.swift\nREADME.md\nSources' ]]
push_snapshot
echo changed >> "$snapshot/README.md"
if push_snapshot >"$work/retry.log" 2>&1; then
    echo "Mirror accepted a different snapshot for $tag" >&2
    exit 1
fi
grep -F "Mirror tag $tag differs from the snapshot" "$work/retry.log"

unset LEANFRAN_SWIFT_CLI
maint/Swift/resolve-mirror.sh "$tag" "file://$mirror" "$work/app"
cd "$work/app"
"$compiler" --lang swift sync
"$compiler" --lang swift check --require proved
"$compiler" --lang swift status
grep -F '"status": "proved"' leanfran.lock
swift run Example | grep -Fx 'verified clamp passed'
