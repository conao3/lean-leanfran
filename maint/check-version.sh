#!/usr/bin/env bash
# Verify that every versioned file in the repository matches X.Y.Z (or Leanfran/Version.lean when omitted)
# and that the generator versions of the compiler and the language packages agree.
# Usage: maint/check-version.sh [--dir <repo>] [X.Y.Z]
set -euo pipefail
exec python3 "$(dirname "$0")/version.py" check "$@"
