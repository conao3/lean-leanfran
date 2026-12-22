#!/usr/bin/env bash
# Install the NuGet package from a directory into a new project, and use it without LEANFRAN_CSHARP_CLI.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
compiler=$root/.lake/build/bin/leanfran
version=$("$compiler" --version | awk '{print $2}')
work=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$work"' EXIT
"$root/maint/CSharp/pack.sh" "$work/feed" >"$work/log" || { cat "$work/log" >&2; exit 1; }
"$root/maint/CSharp/pack.sh" "$work/feed" -p:PackageVersion=0.0.1 >"$work/log" || { cat "$work/log" >&2; exit 1; }
source "$root/maint/CSharp/env.sh"
python3 - "$work/feed/Leanfran.$version.nupkg" "$root/LICENSE" "$version" "$root/langs/CSharp/src/Leanfran/lean/LeanCSharpLib/CSharp.lean" <<'PY'
import re, sys, zipfile

package, license, version, library = sys.argv[1:]
with zipfile.ZipFile(package) as z:
    names = sorted(n for n in z.namelist() if not re.match(r"_rels/|package/|\[Content_Types\]", n))
    tools = [f"tools/net10.0/any/Leanfran.Cli.{e}" for e in ("deps.json", "dll", "runtimeconfig.json")]
    assert names == sorted(["LICENSE", "Leanfran.nuspec", "README.md", "lib/net10.0/Leanfran.dll", "lean/LeanCSharpLib/CSharp.lean", *tools]), names
    assert z.read("LICENSE") == open(license, "rb").read()
    # The compiler writes the same file to the workspace.
    assert z.read("lean/LeanCSharpLib/CSharp.lean") == open(library, "rb").read()
    nuspec = z.read("Leanfran.nuspec").decode()
    assert f"<version>{version}</version>" in nuspec and "<dependency " not in nuspec, nuspec
PY

unset LEANFRAN_CSHARP_CLI
export LEANFRAN_CLI=$compiler
app=$work/app
mkdir -p "$app"
cp "$root/langs/CSharp/samples/embed-range/"{Program.cs,leanfran.toml} "$app/"
cat >"$work/isolated.config" <<XML
<?xml version="1.0" encoding="utf-8"?>
<configuration>
  <packageSources>
    <clear />
    <add key="local" value="$work/feed" />
  </packageSources>
</configuration>
XML
install() {
    cat >"$app/App.csproj" <<XML
<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <OutputType>Exe</OutputType>
    <TargetFramework>net10.0</TargetFramework>
    <Nullable>enable</Nullable>
  </PropertyGroup>
  <ItemGroup>
    <PackageReference Include="Leanfran" Version="[$1]" />
  </ItemGroup>
</Project>
XML
    dotnet restore "$app" --configfile "$work/isolated.config" --packages "$work/packages" --disable-build-servers -v quiet
}
cd "$app"
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$compiler" --lang csharp "$@" >"$work/out" 2>"$work/err" || status=$?
    if [[ $status != "$expected" ]] || { [[ -n $text ]] && ! grep -Fq -- "$text" "$work/err"; }; then
        echo "test-publish.sh: $*: expected $expected and '$text', found $status" >&2
        cat "$work/out" "$work/err" >&2
        exit 1
    fi
}
run() {
    dotnet build --no-restore -c Release --disable-build-servers -v quiet >"$work/log" || { cat "$work/log" >&2; exit 1; }
    dotnet bin/Release/net10.0/App.dll
}
expect 255 "run 'dotnet restore'" sync
install "$version"
expect 0 '1 blocks checked and generated' sync
expect 0 '' check --require proved
expect 0 '' status --require proved
[[ $(run) == 'range passed' ]]

# The runtime of the package rejects an edited block.
sed -i.bak 's/n <= 20/n <= 25/' Program.cs
ulimit -c 0
if run >"$work/out" 2>&1; then exit 1; fi
grep -Fq "leanfran: the Lean block range_check is out of date; run 'leanfran --lang csharp sync'" "$work/out"
mv Program.cs.bak Program.cs

install 0.0.1
for command in sync check status; do
    expect 255 "Leanfran 0.0.1 is installed, but this compiler is $version" "$command"
done
# A package folder that was cleaned after the restore.
install "$version"
mv "$work/packages" "$work/moved"
expect 255 'is not in the package folders' status
echo 'test-publish.sh: passed'
