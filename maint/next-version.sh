#!/usr/bin/env bash
# Print the version that follows the highest version of the backends and the vX.Y.Z tags: next-version.sh patch|minor|major
set -euo pipefail
cd "$(dirname "$0")/.."
tag=$(git tag -l 'v*' | grep -E '^v[0-9]+\.[0-9]+\.[0-9]+$' | sort -V | tail -n 1 || true)
current=$(
  {
    echo "${tag#v}"
    sed -n 's/^def version : String := "\([0-9.]*\)"$/\1/p' Leanfran/Version.lean
    sed -n '/^\[workspace.package\]/,/^\[/s/^version = "\(.*\)"/\1/p' langs/Rust/Cargo.toml
    sed -n 's/^version = "\(.*\)"/\1/p' langs/Python/pyproject.toml
    sed -n 's/^  "version": "\(.*\)",$/\1/p' langs/TypeScript/package.json
    sed -n 's/.*:version "\([0-9.]*\)".*/\1/p' langs/Clojure/deps.edn
    sed -n "s/^    public const VERSION = '\([0-9.]*\)';$/\1/p" langs/PHP/src/Lean.php
    sed -n 's/^const Version = "\([0-9.]*\)"$/\1/p' langs/Go/leanfran.go
    sed -n 's/^version = "\([0-9.]*\)"$/\1/p' langs/C/lakefile.toml
    sed -En 's/^project\(leanfran_cpp VERSION ([0-9.]+) LANGUAGES CXX\)$/\1/p' langs/Cpp/CMakeLists.txt
    sed -n 's/^#define LEANFRAN_CPP_VERSION "\([0-9.]*\)"$/\1/p' langs/Cpp/include/leanfran/version.hpp
    sed -n "s/^  VERSION = '\([0-9.]*\)'$/\1/p" langs/Ruby/lib/leanfran/version.rb
    sed -En 's/^  public static let version = "([0-9.]+)"$/\1/p' langs/Swift/Sources/Leanfran/Version.swift
    sed -En 's@^    <Version>([0-9.]+)</Version>$@\1@p' langs/CSharp/src/Leanfran/Leanfran.csproj
    sed -En 's/^    public const string Version = "([0-9.]+)";$/\1/p' langs/CSharp/src/Leanfran/LeanfranVersion.cs
    sed -n 's/^  @version "\([0-9.]*\)"$/\1/p' langs/Elixir/mix.exs
    sed -n 's/^  def version, do: "\([0-9.]*\)"$/\1/p' langs/Elixir/lib/leanfran/version.ex
    sed -n 's@^  <version>\([0-9.]*\)</version>$@\1@p' langs/Kotlin/pom.xml
    sed -n 's/^version: \([0-9.]*\)$/\1/p' langs/Dart/pubspec.yaml
    sed -n "s/^const String leanfranVersion = '\([0-9.]*\)';$/\1/p" langs/Dart/lib/src/version.dart
    sed -n 's/^    \.version = "\([0-9.]*\)",$/\1/p' langs/Zig/build.zig.zon
    sed -n 's/^pub const version = "\([0-9.]*\)";$/\1/p' langs/Zig/src/version.zig
  } | sort -V | tail -n 1
)
IFS='.' read -r major minor patch <<< "$current"
case "$1" in
  major) echo "$((major + 1)).0.0" ;;
  minor) echo "$major.$((minor + 1)).0" ;;
  patch) echo "$major.$minor.$((patch + 1))" ;;
  *) echo "next-version.sh: unknown part: $1" >&2; exit 2 ;;
esac
