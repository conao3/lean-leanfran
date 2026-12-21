#!/usr/bin/env bash
# Install the exact mirror tag in a fresh consumer without generated sources.
set -euo pipefail
sample=$(cd "$(dirname "$0")/../../langs/Swift/samples/verified-clamp" && pwd)
version=${1#v}
url=$2
app=$3
mkdir -p "$app/Sources/Example"
cp "$sample/Sources/Example/main.swift" "$app/Sources/Example/"
cp -R "$sample/leanfran.toml" "$sample/lean" "$app/"
sed "s|name: \"leanfran-swift\", path: \"../..\"|url: \"$url\", exact: \"$version\"|" \
    "$sample/Package.swift" > "$app/Package.swift"
cd "$app"
swift package resolve
python3 - "$version" <<'PY'
import json
import sys

with open("Package.resolved") as f:
    pins = json.load(f)["pins"]
assert any(pin["identity"] == "leanfran-swift" and pin["state"]["version"] == sys.argv[1] for pin in pins), pins
PY
