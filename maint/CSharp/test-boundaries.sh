#!/usr/bin/env bash
# Check the public types, JSON and IO of generated code in a project with the settings of a user.
set -euo pipefail
source "$(dirname "$0")/env.sh"
module=LeanCSharpTest.Boundaries
olean=.lake/build/lib/lean/LeanCSharpTest/Boundaries.olean
if [[ ! -f $olean ]] || find LeanCSharpTest/Boundaries.lean ../../lean-toolchain -newer "$olean" -print -quit | grep -q .; then
    lake build "$module"
fi
rm -rf test-out/boundaries
mkdir -p test-out/boundaries/files
generated="$PWD/test-out/boundaries/Boundaries.g.cs"
lake env ../../.lake/build/bin/leanfran --lang csharp module generate --module-name LeanCSharpTest.Boundaries \
    --csharp-namespace Example --output-file "$generated" > test-out/boundaries/api.json
# The consumer project contains other generated code than in test-diff.sh.
artifacts="$PWD/test-out/boundary-artifacts"
csharp_build tests/Boundaries -p:Generated="$generated"
LEANFRAN_CSHARP_TEST=works timeout 120 dotnet "$artifacts/bin/Boundaries/release/Boundaries.dll" test-out/boundaries/files \
    > test-out/boundaries/values
python3 ../../maint/CSharp/test-schema.py test-out/boundaries/values

# Every marked line of Bypass.cs has the error of its comment, and no other line has one.
if csharp_build tests/Bypass -p:Generated="$generated" > test-out/boundaries/errors; then
    echo 'test-boundaries.sh: the compiler accepted tests/Bypass' >&2
    exit 1
fi
grep -no '// CS[0-9]*$' tests/Bypass/Bypass.cs | sed 's/:.*CS/ CS/' > test-out/boundaries/bypass.expected
sed -nE 's/.*Bypass\.cs\(([0-9]+),[0-9]+\): error (CS[0-9]+):.*/\1 \2/p' test-out/boundaries/errors | sort -nu > test-out/boundaries/bypass.actual
diff -u test-out/boundaries/bypass.expected test-out/boundaries/bypass.actual
