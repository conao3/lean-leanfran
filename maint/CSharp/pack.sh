#!/usr/bin/env bash
# Write the NuGet package Leanfran.<version>.nupkg: pack.sh <output directory> [dotnet options]
# Run `make -C langs/CSharp cli` first.
set -euo pipefail
output=$(mkdir -p "${1:?usage: maint/CSharp/pack.sh <output directory> [dotnet options]}" && cd "$1" && pwd)
shift
source "$(dirname "$0")/env.sh"
artifacts="$PWD/test-out/pack-artifacts"
dotnet pack src/Leanfran -c Release --artifacts-path "$artifacts" --disable-build-servers -v quiet \
    -o "$output" -p:LeanfranCli="$PWD/test-out/cli" "$@"
