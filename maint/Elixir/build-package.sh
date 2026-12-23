#!/usr/bin/env bash
# Build the files of the Hex package without the network, and check them: build-package.sh <new directory>
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:?usage: maint/Elixir/build-package.sh <new directory>}
[[ ! -e $out ]] || { echo "build-package.sh: $out exists" >&2; exit 1; }
mkdir -p "$(dirname "$out")"
out=$(cd "$(dirname "$out")" && pwd)/$(basename "$out")
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
cp -R "$root"/langs/Elixir/{lib,mix.exs,.formatter.exs,README.md} "$root/LICENSE" "$stage/"
cd "$stage"
HEX_OFFLINE=1 MIX_ENV=prod mix hex.build --unpack -o "$out"

fail() {
    echo "build-package.sh: $*" >&2
    exit 1
}
# hex_metadata.config is the metadata that Hex writes to the package.
diff -r -x hex_metadata.config -x _build "$stage" "$out" || fail 'the package has other files than the sources'
cmp "$root/LICENSE" "$out/LICENSE"
# The compiler writes the same file to the workspace.
cmp "$root/langs/Elixir/lib/leanfran/lean/LeanElixirLib/Elixir.lean" "$out/lib/leanfran/lean/LeanElixirLib/Elixir.lean"
elixir -e '
[file, version] = System.argv()
{:ok, terms} = :file.consult(file)
%{"app" => "leanfran", "version" => ^version, "requirements" => [], "licenses" => ["Apache-2.0"]} = Map.new(terms)
' -- "$out/hex_metadata.config" "$(sed -n 's/^  @version "\(.*\)"$/\1/p' mix.exs)" || fail 'the metadata of the package'
