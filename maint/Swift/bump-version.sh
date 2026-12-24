#!/usr/bin/env bash
# Write the release version into the files that maint/targets/swift.toml lists: bump-version.sh X.Y.Z
set -euo pipefail

if [[ $# != 1 ]]; then
    echo 'usage: maint/Swift/bump-version.sh X.Y.Z' >&2
    exit 2
fi

root="$(cd "$(dirname "$0")/../.." && pwd)"
exec python3 "$root/maint/version.py" write --lang Swift "$1"
