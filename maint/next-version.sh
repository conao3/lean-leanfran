#!/usr/bin/env bash
# Print the version that follows the highest version of the backends and the vX.Y.Z tags:
#   next-version.sh [--dir <repo>] patch|minor|major
set -euo pipefail

repo_dir="$(cd "$(dirname "$0")/.." && pwd)"
if [[ ${1-} == "--dir" ]]; then
  [[ $# -ge 3 ]] || { echo "usage: maint/next-version.sh [--dir <repo>] <patch|minor|major>" >&2; exit 2; }
  repo_dir="$2"
  shift 2
fi

if [[ $# != 1 ]]; then
  echo "usage: maint/next-version.sh [--dir <repo>] <patch|minor|major>" >&2
  exit 2
fi
part="$1"
case "$part" in
  major|minor|patch) ;;
  *) echo "next-version.sh: unknown part: $part" >&2; exit 2 ;;
esac

cd "$repo_dir"
tag=$(git tag -l 'v*' | grep -E '^v[0-9]+\.[0-9]+\.[0-9]+$' | sort -V | tail -n 1 || true)
current=$(
  {
    echo "${tag#v}"
    sed -n 's/^def version : String := "\([0-9.]*\)"$/\1/p' Leanfran/Version.lean
    sed -n 's/^  "version": "\([0-9.]*\)",$/\1/p' .claude-plugin/plugin.json
    sed -n 's/^  "version": "\([0-9.]*\)",$/\1/p' .claude-plugin/marketplace.json
    sed -n '/^\[workspace.package\]/,/^\[/s/^version = "\(.*\)"/\1/p' langs/Rust/Cargo.toml
    sed -n 's/^version = "\(.*\)"/\1/p' langs/Python/pyproject.toml
    sed -n 's/^  "version": "\(.*\)",$/\1/p' langs/TypeScript/package.json
    sed -n 's/.*:version "\([0-9.]*\)".*/\1/p' langs/Clojure/deps.edn
    sed -En '/^\(def version$/,/^$/s/^  "([0-9.]+)"\)$/\1/p' langs/Clojure/src/leanfran/cli.clj
    sed -n "s/^    public const VERSION = '\([0-9.]*\)';$/\1/p" langs/PHP/src/Lean.php
    sed -n 's/^const Version = "\([0-9.]*\)"$/\1/p' langs/Go/leanfran.go
    sed -n 's/^version = "\([0-9.]*\)"$/\1/p' langs/C/lakefile.toml
    sed -n 's/^#define LEANFRAN_VERSION "\([0-9.]*\)"$/\1/p' langs/C/support/leanfran.h
    sed -En 's/^project\(leanfran_cpp VERSION ([0-9.]+) LANGUAGES CXX\)$/\1/p' langs/Cpp/CMakeLists.txt
    sed -n 's/^#define LEANFRAN_CPP_VERSION "\([0-9.]*\)"$/\1/p' langs/Cpp/include/leanfran/version.hpp
    sed -n 's@^  <version>\([0-9.]*\)</version>$@\1@p' langs/Java/pom.xml
    sed -n 's/^    public static final String VERSION = "\([0-9.]*\)";$/\1/p' langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java
    sed -n "s/^  VERSION = '\([0-9.]*\)'$/\1/p" langs/Ruby/lib/leanfran/version.rb
    sed -En 's/^  public static let version = "([0-9.]+)"$/\1/p' langs/Swift/Sources/Leanfran/Version.swift
    sed -En 's@^    <Version>([0-9.]+)</Version>$@\1@p' langs/CSharp/src/Leanfran/Leanfran.csproj
    sed -En 's/^    public const string Version = "([0-9.]+)";$/\1/p' langs/CSharp/src/Leanfran/LeanfranVersion.cs
    sed -n 's/^  @version "\([0-9.]*\)"$/\1/p' langs/Elixir/mix.exs
    sed -n 's/^  def version, do: "\([0-9.]*\)"$/\1/p' langs/Elixir/lib/leanfran/version.ex
    sed -n 's@^  <version>\([0-9.]*\)</version>$@\1@p' langs/Kotlin/pom.xml
    sed -n 's/^    public const val VERSION: String = "\([0-9.]*\)"$/\1/p' langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt
    sed -n 's/^version: \([0-9.]*\)$/\1/p' langs/Dart/pubspec.yaml
    sed -n "s/^const String leanfranVersion = '\([0-9.]*\)';$/\1/p" langs/Dart/lib/src/version.dart
    sed -n 's/^    \.version = "\([0-9.]*\)",$/\1/p' langs/Zig/build.zig.zon
    sed -n 's/^pub const version = "\([0-9.]*\)";$/\1/p' langs/Zig/src/version.zig
  } | grep -E '^[0-9]+\.[0-9]+\.[0-9]+$' | sort -V | tail -n 1
)
if [[ -z $current ]]; then
  echo "next-version.sh: could not determine current version" >&2
  exit 1
fi
IFS='.' read -r major minor patch <<< "$current"
case "$part" in
  major) echo "$((major + 1)).0.0" ;;
  minor) echo "$major.$((minor + 1)).0" ;;
  patch) echo "$major.$minor.$((patch + 1))" ;;
esac
