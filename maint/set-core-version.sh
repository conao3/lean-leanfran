#!/usr/bin/env bash
# Write the release version of the compiler in Leanfran/Version.lean: set-core-version.sh X.Y.Z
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
