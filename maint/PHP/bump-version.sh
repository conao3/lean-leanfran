#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 || ! ${1-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo 'usage: maint/PHP/bump-version.sh X.Y.Z' >&2
    exit 2
fi

cd "$(dirname "$0")/../../langs/PHP"
pattern="^    public const VERSION = '[0-9]+\.[0-9]+\.[0-9]+';$"
if ! grep -Eq "$pattern" src/Lean.php; then
    echo 'bump-version.sh: version declaration missing from src/Lean.php' >&2
    exit 1
fi
sed -Ei "s/$pattern/    public const VERSION = '$1';/" src/Lean.php
