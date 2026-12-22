#!/usr/bin/env bash
# The client refers to generated code even when the CLI product is built for the first sync.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
compiler=$root/.lake/build/bin/leanfran
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
app="$work/unsynced app"
mkdir -p "$app/Sources/Example"
sample=$root/langs/Swift/samples/embed-range
cp "$sample/Sources/Example/main.swift" "$app/Sources/Example/"
cp "$sample/leanfran.toml" "$app/"
sed "s|path: \"../..\"|path: \"$root/langs/Swift\"|" "$sample/Package.swift" >"$app/Package.swift"
cd "$work"
status() { "$compiler" --lang swift status --dir "$app/Sources"; }
expect_environment() {
    local rc=0
    status >out 2>err || rc=$?
    [[ $rc == 255 && ! -s out ]] && grep -F "$1" err || { cat err; exit 1; }
}
export LEANFRAN_SWIFT_CLI="$work/missing"
expect_environment LEANFRAN_SWIFT_CLI
printf '#!/bin/sh\necho 0.0.0\n' >"wrong version"
chmod +x "wrong version"
export LEANFRAN_SWIFT_CLI="./wrong version"
expect_environment '0.0.0 is installed'
unset LEANFRAN_SWIFT_CLI
"$compiler" --lang swift sync --dir "$app"
test -s "$app/Sources/Example/_Lean/RangeCheck.swift"
status
export LEANFRAN_SWIFT_CLI="$root/langs/Swift/test-out/leanfran-swift"
status

# A deployed binary runs without its source file.
swift build --package-path "$app" --product Example
bin=$(swift build --package-path "$app" --show-bin-path)
mv "$app/Sources/Example/main.swift" saved.swift
"$bin/Example" >out 2>err
grep -Fq "range passed" out

# A binary with two calls into one block checks once when its source changes.
sed 's/n <= 20/n <= 25/' saved.swift >"$app/Sources/Example/main.swift"
if "$bin/Example" >out 2>err; then exit 1; fi
grep -F "leanfran --lang swift sync" err
cat >"test compiler" <<'SCRIPT'
#!/usr/bin/env bash
set -eu
[[ $LEANFRAN_SYNC_MODELS == 0 && $LEANFRAN_AUTO_SYNC == 0 ]]
[[ $# == 5 && $1 == --lang && $2 == swift && $3 == sync && $4 == --dir && $5 == "$EXPECTED_DIR" ]]
echo sync >>"$EXPECTED_DIR/calls"
SCRIPT
chmod +x "test compiler"
EXPECTED_DIR="$app/Sources/Example" LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$work/test compiler" "$bin/Example"
[[ $(cat "$app/Sources/Example/calls") == sync ]]
