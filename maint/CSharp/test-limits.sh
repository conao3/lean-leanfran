#!/usr/bin/env bash
# Check the names that the compiler rejects and the options of module generate.
set -euo pipefail
source "$(dirname "$0")/env.sh"
cli=../../.lake/build/bin/leanfran
mkdir -p test-out/limits
reject() {
    local expected=$1 status=0
    shift
    "$cli" --lang csharp module generate --module-name Demo "$@" > /dev/null 2> test-out/limits/error || status=$?
    if [[ $status != 252 ]] || ! grep -Fq "$expected" test-out/limits/error; then
        echo "test-limits.sh: $*: expected 252 and '$expected', found $status: $(cat test-out/limits/error)" >&2
        exit 1
    fi
}
for name in class string namespace 1st a-b; do
    reject "invalid C# class name: $name" --as "$name"
    reject "invalid C# namespace: $name" --csharp-namespace "$name"
    reject "invalid C# namespace: App.$name" --csharp-namespace "App.$name"
done
for name in Leanfran System; do
    reject "invalid C# class name: $name" --as "$name"
    reject "invalid C# namespace: $name.Text" --csharp-namespace "$name.Text"
done
for target in Bad App.class System.Text; do reject "invalid C# binding: $target" --type-module "Foo=$target"; done

module=LeanCSharpTest.Boundaries
olean=.lake/build/lib/lean/LeanCSharpTest/Boundaries.olean
if [[ ! -f $olean ]] || find LeanCSharpTest/Boundaries.lean ../../lean-toolchain -newer "$olean" -print -quit | grep -q .; then
    lake build "$module"
fi
lake env "$cli" --lang csharp module generate --module-name "$module" --csharp-namespace App.Models --as System \
    --roots "$module.base" --hidden-roots "$module.bump" --output-dir test-out/limits > test-out/limits/summary.json
grep -Fxq 'namespace App.Models;' test-out/limits/System.g.cs
grep -Fq ' Base(' test-out/limits/System.g.cs
if grep -Fq ' Bump(' test-out/limits/System.g.cs; then exit 1; fi
grep -Fq "\"lean\":\"$module.bump\"" test-out/limits/summary.json
