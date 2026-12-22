#!/usr/bin/env bash
# Check how the compiler finds Leanfran.Cli and the project root, and when a built program is out of date.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
source "$(dirname "$0")/env.sh"
compiler=$root/.lake/build/bin/leanfran
cli=$root/langs/CSharp/test-out/cli/Leanfran.Cli.dll
version=$("$compiler" --version | awk '{print $2}')
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
app="$work/an app"
mkdir -p "$app/Lib" "$app/bin"
cd "$work"
unset LEANFRAN_CSHARP_CLI LEANFRAN_AUTO_SYNC LEANFRAN_CLI

fail() {
    echo "test-launch.sh: $*" >&2
    cat out err >&2
    exit 1
}
# expect <status> <text of standard error> <command>...
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$@" >out 2>err || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ -z $text ]] || grep -Fq -- "$text" err || fail "$*: expected '$text'"
}
sync() { "$compiler" --lang csharp sync --dir "$app"; }
status() { "$compiler" --lang csharp status --dir "$app/Lib"; }

cp "$root/langs/CSharp/NuGet.config" "$app/"
cat >"$app/App.csproj" <<XML
<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <OutputType>Exe</OutputType>
    <TargetFramework>net10.0</TargetFramework>
    <Nullable>enable</Nullable>
    <TreatWarningsAsErrors>true</TreatWarningsAsErrors>
  </PropertyGroup>
  <ItemGroup>
    <ProjectReference Include="$root/langs/CSharp/src/Leanfran/Leanfran.csproj" />
  </ItemGroup>
</Project>
XML
# Calls in the places that the compiler moves to other types and methods, and each form of the third argument.
cat >"$app/Program.cs" <<'CS'
using System;
using System.Linq;
using Leanfran;

Lean.Block("base", """
    def addOne (n : UInt32) : UInt32 := n + 1
    """, null);
uint number = uint.Parse(args[0]);
Func<string> lambda = () => number + Lean.Block("in_lambda", """
    -- 😀
    def addOneAgain (n : UInt32) : UInt32 := addOne n
    """, uses: ["base"]);
Console.WriteLine(string.Join(' ', Base.AddOne(number), InLambda.AddOneAgain(number), Lib.Many.AddThenDouble(number), Lib.Plain.Twice(number)));
CS
cat >"$app/Lib/Holder.cs" <<'CS'
using System.Collections.Generic;
using static Leanfran.Lean;

namespace Lib;

public sealed class Holder<T>
{
    private static readonly string First = Block("plain", "def twice (n : UInt32) : UInt32 := n * 2", []);

    public static IEnumerable<string> Items()
    {
        yield return string.Concat("before", Block("many", @"def addThenDouble (n : UInt32) : UInt32 :=
  addOne (twice (addOneAgain n))", new[] { "../base", "plain", "../in_lambda" }), "after", First);
    }
}
CS

# The project root is the directory of the only project file.
expect 255 "run 'dotnet restore'" sync
touch "$app/Other.csproj"
expect 254 "has several project files: App.csproj, Other.csproj; create leanfran.toml with an [embed.csharp] table" status
rm "$app/Other.csproj"
mkdir "$work/empty"
expect 254 'no leanfran.toml or *.csproj in' "$compiler" --lang csharp status --dir "$work/empty"

# LEANFRAN_CSHARP_CLI, then cli of [embed.csharp], then obj/project.assets.json.
export LEANFRAN_CSHARP_CLI=missing.dll
expect 255 "no file $work/missing.dll; set LEANFRAN_CSHARP_CLI" status
unset LEANFRAN_CSHARP_CLI
mkdir "$app/obj" "$work/stub"
library="tools/net10.0/any/Leanfran.Cli.dll"
assets() {
    printf '{"version": 3, "libraries": {"Other/1.0.0": {"type": "package", "path": "other/1.0.0"}%s}, "packageFolders": {"%s/none/": {}, "%s/packages/": {}}}' \
        "$1" "$work" "$work" >"$app/obj/project.assets.json"
}
assets ''
expect 255 "has no package Leanfran; run 'dotnet add package Leanfran --version $version'" status
assets ', "Leanfran/0.0.1": {"type": "package", "path": "leanfran/0.0.1"}'
expect 255 "Leanfran 0.0.1 is installed, but this compiler is $version; install the package of this compiler's release with \`dotnet add package Leanfran --version $version\`" status
assets ", \"Leanfran/$version\": {\"type\": \"project\", \"path\": \"../Leanfran.csproj\"}"
expect 255 'has Leanfran as a project, not as a package' status
assets ", \"Leanfran/$version\": {\"type\": \"package\", \"path\": \"a/path\"}"
expect 255 'is not in the package folders' status
mkdir -p "packages/a/path/$(dirname "$library")"
cp "$(dirname "$cli")"/* "packages/a/path/$(dirname "$library")/"
expect 1 '' status
echo '{' >"$app/obj/project.assets.json"
expect 255 'could not read' status
mkdir "$app/tools"
cp "$(dirname "$cli")"/* "$app/tools/"
printf '[embed.csharp]\npaths = ["Lib", "."]\ncli = "tools/Leanfran.Cli.dll"\n' >"$app/leanfran.toml"
expect 1 '' status
printf '#!/bin/sh\necho 0.0.0\n' >stub/dotnet
chmod +x stub/dotnet
expect 255 'Leanfran 0.0.0 is installed' env PATH="$work/stub:$PATH" "$compiler" --lang csharp status --dir "$app"
rm -r "$app/obj"

expect 0 '4 blocks checked and generated' sync
status

# The source paths of a deterministic build do not exist.
build() {
    csharp_build "$app/App.csproj" -p:ContinuousIntegrationBuild=true -p:DeterministicSourcePaths=false \
        "-p:PathMap=$app/=/_/" >build.log || { cat build.log >&2; exit 1; }
}
artifacts="$app/.artifacts"
bin="$artifacts/bin/App/release"
run() { (cd "$1" && dotnet "$bin/App.dll" 3); }
passes() {
    local directory
    for directory in / "$app" "$bin"; do
        [[ $(run "$directory") == "$1" ]] || fail "the program in $directory"
    done
}
rejects() {
    local directory
    for directory in / "$app" "$bin"; do
        expect 134 "leanfran: the Lean block $1 is out of date; run 'leanfran --lang csharp sync'" run "$directory"
    done
}
ulimit -c 0
build
if grep -aFq "$app/Program.cs" "$bin/App.dll"; then fail 'the assembly has a source path'; fi
passes '4 4 9 6'
dotnet build "$app/App.csproj" -c Debug --artifacts-path "$artifacts" --disable-build-servers -v quiet >build.log
[[ $(dotnet "$artifacts/bin/App/debug/App.dll" 3) == '4 4 9 6' ]] || fail 'the debug build'

# The line ends of a checkout do not change a block.
cp -R "$app" "$work/saved"
for file in Program.cs Lib/Holder.cs; do
    sed 's/$/\r/' "$work/saved/$file" >"$app/$file"
done
status
build
passes '4 4 9 6'

# An edited block, an edited list of uses, and a block in another namespace.
edit() {
    cp "$work/saved/Program.cs" "$app/"
    cp "$work/saved/Lib/Holder.cs" "$app/Lib/"
    sed -i.bak "$2" "$app/$1"
    if cmp -s "$app/$1" "$app/$1.bak"; then fail "no edit of $1"; fi
    rm "$app/$1.bak"
    build
}
edit Lib/Holder.cs 's/"plain", "..\/in_lambda"/"..\/in_lambda", "plain"/'
rejects Lib/many
edit Lib/Holder.cs 's/namespace Lib;/namespace Moved;/'
rejects Lib/many
edit Program.cs 's/n + 1/n + 2/'
rejects base

# The automatic sync finds the project of the program. The program that runs keeps its code.
cat >'test compiler' <<'SCRIPT'
#!/usr/bin/env bash
set -eu
[[ $LEANFRAN_SYNC_MODELS == 0 && $LEANFRAN_AUTO_SYNC == 0 ]]
[[ $# == 5 && $1 == --lang && $2 == csharp && $3 == sync && $4 == --dir && $5 == "$EXPECTED_DIR" ]]
echo sync >>"$EXPECTED_DIR/calls"
SCRIPT
chmod +x 'test compiler'
export EXPECTED_DIR="$app" LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$work/test compiler"
[[ $(run /) == '4 4 9 6' && $(cat "$app/calls") == sync ]] || fail 'the automatic sync'
export LEANFRAN_CLI="$work/missing"
expect 134 "leanfran --lang csharp sync --dir $app failed (" run /
LEANFRAN_CLI=$compiler EXPECTED_DIR= run / >out 2>err || fail 'the automatic sync of the compiler'
unset LEANFRAN_AUTO_SYNC LEANFRAN_CLI
build
passes '5 5 12 6'
echo 'test-launch.sh: passed'
