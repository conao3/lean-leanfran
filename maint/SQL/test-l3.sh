#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
GEN="$ROOT/langs/SQL/.lake/build/bin/sql-l3-gen"

"$ROOT/maint/SQL/with-postgres.sh" python3 "$ROOT/maint/SQL/run-l3.py" postgresql "$GEN"
python3 "$ROOT/maint/SQL/run-l3.py" sqlite "$GEN"
