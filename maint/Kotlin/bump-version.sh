#!/usr/bin/env bash
# Write the release version into the files that maint/targets/kotlin.toml lists: bump-version.sh X.Y.Z
set -euo pipefail

if [[ $# != 1 ]]; then
    echo 'usage: maint/Kotlin/bump-version.sh X.Y.Z' >&2
    exit 2
fi

root="$(cd "$(dirname "$0")/../.." && pwd)"
exec python3 "$root/maint/version.py" write --lang Kotlin "$1"
