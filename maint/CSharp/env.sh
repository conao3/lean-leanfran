# Settings of the C# scripts. Source it from a script in this directory.
# The projects target .NET 8. A newer SDK builds them for its own framework, whose reference
# assemblies it contains, so that no build downloads a package.
export DOTNET_NOLOGO=1 DOTNET_CLI_TELEMETRY_OPTOUT=1 DOTNET_SKIP_FIRST_TIME_EXPERIENCE=1
cd "$(dirname "${BASH_SOURCE[0]}")/../../langs/CSharp"
framework="net$(dotnet --version | cut -d. -f1).0"
artifacts="$PWD/test-out/$framework"

csharp_build() {
    dotnet build "$1" -c Release --artifacts-path "$artifacts" -p:LeanfranFramework="$framework" \
        --disable-build-servers -v quiet
}

csharp_runner() {
    dotnet "$artifacts/bin/Runner/release/Runner.dll" "$@"
}

csharp_generate() {
    lake env ../../.lake/build/bin/leanfran --lang csharp module generate \
        --module-name LeanCSharpTest.Vectors "$@"
}
