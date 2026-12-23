#!/usr/bin/env bash
# Apply and verify the version patches from the Release jobs: apply-version.sh X.Y.Z
set -euo pipefail
if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  echo 'usage: maint/apply-version.sh X.Y.Z' >&2
  exit 2
fi
version=$1
cd "$(dirname "$0")/.."
shopt -s nullglob
patches=(version-*.patch)
[[ ${#patches[@]} -gt 0 ]] || { echo "apply-version.sh: no version-*.patch" >&2; exit 1; }
applied=0
for patch in "${patches[@]}"; do
  if [[ -s "$patch" ]]; then
    git apply --exclude=Leanfran/Version.lean --exclude=.claude-plugin/plugin.json --exclude=.claude-plugin/marketplace.json "$patch"
    applied=$((applied + 1))
  fi
  rm "$patch"
done
[[ $applied -gt 0 ]] || { echo "apply-version.sh: every patch is empty" >&2; exit 1; }
maint/set-core-version.sh "$version"
maint/check-version.sh "$version"
