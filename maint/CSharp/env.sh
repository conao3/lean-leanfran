# Settings of the C# scripts. Source it from a script in this directory.
# The SDK contains the reference assemblies of the target framework, so that no build downloads a package.
export DOTNET_NOLOGO=1 DOTNET_CLI_TELEMETRY_OPTOUT=1 DOTNET_SKIP_FIRST_TIME_EXPERIENCE=1
cd "$(dirname "${BASH_SOURCE[0]}")/../../langs/CSharp"
artifacts="$PWD/test-out/artifacts"

csharp_build() {
    dotnet build "$1" -c Release --artifacts-path "$artifacts" \
        --disable-build-servers -v quiet
}

# csharp_runner <project> <arguments>
csharp_runner() {
    dotnet "$artifacts/bin/$1/release/$1.dll" "${@:2}"
}

csharp_generate() {
    lake env ../../.lake/build/bin/leanfran --lang csharp module generate \
        --module-name LeanCSharpTest.Vectors "$@"
}
