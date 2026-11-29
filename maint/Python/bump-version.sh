#!/usr/bin/env bash
# Set the version of the Python package.
# usage: ../../maint/Python/bump-version.sh <X.Y.Z>
set -euo pipefail
v=$1
cd "$(dirname "$0")/../../langs/Python"
sed -i "s/^version = \".*\"/version = \"$v\"/" pyproject.toml
uv lock -q
grep -q "version = \"$v\"" pyproject.toml
