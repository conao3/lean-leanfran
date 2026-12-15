#!/usr/bin/env bash
# Write the release version of the compiler and plugin manifests: set-core-version.sh X.Y.Z
set -euo pipefail
if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/set-core-version.sh X.Y.Z' >&2
    exit 2
fi
cd "$(dirname "$0")/.."
pattern='^def version : String := "[0-9]+\.[0-9]+\.[0-9]+"$'
if ! grep -Eq "$pattern" Leanfran/Version.lean; then
    echo 'set-core-version.sh: version declaration missing from Leanfran/Version.lean' >&2
    exit 1
fi
sed -E -i.bak "s/$pattern/def version : String := \"$1\"/" Leanfran/Version.lean
rm -- Leanfran/Version.lean.bak

for manifest in .claude-plugin/plugin.json .claude-plugin/marketplace.json; do
    json_pattern='^  "version": "[0-9]+\.[0-9]+\.[0-9]+",$'
    if ! grep -Eq "$json_pattern" "$manifest"; then
        echo "set-core-version.sh: version declaration missing from $manifest" >&2
        exit 1
    fi
    sed -E -i.bak "s/$json_pattern/  \"version\": \"$1\",/" "$manifest"
    rm -- "$manifest.bak"
done
