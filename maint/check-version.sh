#!/usr/bin/env bash
# Verify that every versioned file in the repository matches X.Y.Z (or Leanfran/Version.lean when omitted).
# Usage: maint/check-version.sh [--dir <repo>] [X.Y.Z]
set -euo pipefail

repo_dir="$(cd "$(dirname "$0")/.." && pwd)"
version=""

while [[ $# -gt 0 ]]; do
  case "$1" in
    --dir)
      [[ $# -ge 2 ]] || { echo "usage: maint/check-version.sh [--dir <repo>] [X.Y.Z]" >&2; exit 2; }
      repo_dir="$2"
      shift 2
      ;;
    -h|--help)
      echo "usage: maint/check-version.sh [--dir <repo>] [X.Y.Z]"
      exit 0
      ;;
    -*)
      echo "check-version.sh: unknown option: $1" >&2
      exit 2
      ;;
    *)
      if [[ -n $version ]]; then
        echo "usage: maint/check-version.sh [--dir <repo>] [X.Y.Z]" >&2
        exit 2
      fi
      version="$1"
      shift
      ;;
  esac
done

cd "$repo_dir"

if [[ -z $version ]]; then
  version=$(sed -En 's/^def version : String := "([^"]*)"$/\1/p' Leanfran/Version.lean)
fi

if [[ ! $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
  printf 'check-version.sh: invalid version %s (expected X.Y.Z)\n' "${version:-<empty>}" >&2
  exit 2
fi

shopt -s nullglob

check_version() {
  local file=$1 expr=$2 actual versions
  if [[ ! -f $file ]]; then
    printf 'check-version.sh: %s: missing file\n' "$file" >&2
    return 1
  fi
  versions=$(sed -En "$expr" "$file")
  if [[ -z $versions ]]; then
    printf 'check-version.sh: %s: expected version %s, found <missing>\n' "$file" "$version" >&2
    return 1
  fi
  while IFS= read -r actual; do
    if [[ $actual != "$version" ]]; then
      printf 'check-version.sh: %s: expected version %s, found %s\n' \
        "$file" "$version" "${actual:-<missing>}" >&2
      return 1
    fi
  done <<< "$versions"
}

check_version Leanfran/Version.lean 's/^def version : String := "([^"]*)"$/\1/p'
check_version .claude-plugin/plugin.json 's/^  "version": "([^"]*)",$/\1/p'
check_version .claude-plugin/marketplace.json 's/^  "version": "([^"]*)",$/\1/p'

check_version langs/Rust/Cargo.toml '/^\[workspace\.package\]/,/^\[/s/^version = "([^"]*)"$/\1/p'
for manifest in langs/Rust/crates/*/Cargo.toml; do
  if grep -Eq '^leanfran-[a-z]+ = \{ path = "[^"]*", version = "' "$manifest"; then
    check_version "$manifest" 's/^leanfran-[a-z]+ = \{ path = "[^"]*", version = "([^"]*)".*/\1/p'
  fi
done
for manifest in langs/Rust/{crates,tests}/*/Cargo.toml; do
  if grep -Fxq 'version.workspace = true' "$manifest"; then
    package=$(sed -En '/^\[package\]/,/^\[/s/^name = "([^"]*)"$/\1/p' "$manifest")
    check_version langs/Rust/Cargo.lock "/^name = \"$package\"$/,/^\\[\\[package\\]\\]/s/^version = \"([^\"]*)\"$/\\1/p"
  fi
done
check_version langs/Rust/README.md 's/^leanfran = ("|\{ version = ")([^"]*)".*/\2/p'
check_version langs/Rust/README.md 's/^leanfran-build = "([^"]*)"$/\1/p'
check_version docs/rust-guide.md 's/^leanfran = \{ version = "([^"]*)".*/\1/p'

check_version langs/Python/pyproject.toml 's/^version = "([^"]*)"$/\1/p'
check_version langs/Python/uv.lock '/^name = "leanfran"$/, /^\[\[package\]\]/s/^version = "([^"]*)"$/\1/p'
check_version langs/TypeScript/package.json 's/^  "version": "([^"]*)",$/\1/p'
check_version langs/Clojure/deps.edn 's/^[[:space:]]*:version "([^"]*)"$/\1/p'
check_version langs/Clojure/src/leanfran/cli.clj '/^\(def version$/,/^$/s/^  "([0-9.]+)"\)$/\1/p'
check_version langs/Clojure/README.md 's/.*\{:mvn\/version "([^"]*)"\}.*/\1/p'
check_version langs/PHP/src/Lean.php "s/^    public const VERSION = '([^']*)';$/\1/p"
check_version langs/Go/leanfran.go 's/^const Version = "([^"]*)"$/\1/p'
go_manifests=0
while IFS= read -r -d '' manifest; do
  go_manifests=$((go_manifests + 1))
  check_version "$manifest" 's/^(require[[:space:]]+|[[:space:]]+)github\.com\/conao3\/leanfran-go v([^[:space:]]+).*$/\2/p'
done < <(git ls-files -z -- 'langs/Go/samples/*/go.mod' 'langs/Go/testdata/*/go.mod')
if [[ $go_manifests -eq 0 ]]; then
  echo 'check-version.sh: langs/Go: no tracked sample or testdata go.mod files found' >&2
  exit 1
fi
check_version langs/C/lakefile.toml 's/^version = "([^"]*)"$/\1/p'
check_version langs/C/support/leanfran.h 's/^#define LEANFRAN_VERSION "([^"]*)"$/\1/p'
check_version langs/Java/pom.xml 's@^  <version>([^<]*)</version>$@\1@p'
check_version langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java 's/^    public static final String VERSION = "([^"]*)";$/\1/p'
for doc in langs/Java/README.md docs/java-guide.md; do
  check_version "$doc" 's@^  <version>([^<]*)</version>$@\1@p'
  check_version "$doc" 's/^    implementation\("io\.github\.conao3:leanfran-java:([^"]*)"\)$/\1/p'
done
check_version langs/Ruby/lib/leanfran/version.rb "s/^  VERSION = '([^']*)'$/\1/p"
for doc in langs/Ruby/README.md docs/ruby-guide.md; do
  check_version "$doc" 's/^gem "leanfran", "([^"]*)"$/\1/p'
  check_version "$doc" 's/^gem install leanfran -v (.*)$/\1/p'
done
check_version langs/Swift/Sources/Leanfran/Version.swift 's/^  public static let version = "([^"]*)"$/\1/p'
for doc in langs/Swift/README.md docs/swift-guide.md; do
  check_version "$doc" 's/.*This example targets ([0-9.]+)\.$/\1/p'
  check_version "$doc" 's@.*\.package\(url: "https://github.com/conao3/leanfran-swift", exact: "([^"]*)".*@\1@p'
done
check_version langs/CSharp/src/Leanfran/Leanfran.csproj 's@^    <Version>([^<]*)</Version>$@\1@p'
check_version langs/CSharp/src/Leanfran/LeanfranVersion.cs 's/^    public const string Version = "([^"]*)";$/\1/p'
for doc in langs/CSharp/README.md docs/csharp-guide.md; do
  check_version "$doc" 's/^dotnet add package Leanfran --version (.*)$/\1/p'
done
check_version langs/Elixir/mix.exs 's/^  @version "([^"]*)"$/\1/p'
check_version langs/Elixir/lib/leanfran/version.ex 's/^  def version, do: "([^"]*)"$/\1/p'
for doc in langs/Elixir/README.md docs/elixir-guide.md; do
  check_version "$doc" 's/^    \{:leanfran, "([^"]*)"\}$/\1/p'
done
check_version langs/Kotlin/pom.xml 's@^  <version>([^<]*)</version>$@\1@p'
check_version langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt 's/^    public const val VERSION: String = "([^"]*)"$/\1/p'
for doc in langs/Kotlin/README.md docs/kotlin-guide.md; do
  check_version "$doc" 's@^  <version>([^<]*)</version>$@\1@p'
  check_version "$doc" 's/^    implementation\("io\.github\.conao3:leanfran-kotlin:([^"]*)"\)$/\1/p'
done
check_version langs/Dart/pubspec.yaml 's/^version: (.*)$/\1/p'
check_version langs/Dart/lib/src/version.dart "s/^const String leanfranVersion = '([^']*)';$/\1/p"
check_version langs/Dart/CHANGELOG.md 's/^## ([0-9.]+)$/\1/p'
check_version langs/Dart/CHANGELOG.md 's@^See the \[release notes\]\(https://github\.com/conao3/lean-leanfran/releases/tag/v([0-9.]+)\) of leanfran [0-9.]+\.$@\1@p'
check_version langs/Dart/CHANGELOG.md 's@^See the \[release notes\]\(https://github\.com/conao3/lean-leanfran/releases/tag/v[0-9.]+\) of leanfran ([0-9.]+)\.$@\1@p'
for doc in langs/Dart/README.md docs/dart-guide.md; do
  check_version "$doc" 's/^dart pub add leanfran:([0-9.]+)$/\1/p'
done
check_version langs/Zig/build.zig.zon 's/^    \.version = "([^"]*)",$/\1/p'
check_version langs/Zig/src/version.zig 's/^pub const version = "([^"]*)";$/\1/p'
for doc in langs/Zig/README.md docs/zig-guide.md; do
  check_version "$doc" 's/.*This example targets ([0-9.]+)\.$/\1/p'
  check_version "$doc" 's@.*zig fetch --save git\+https://github\.com/conao3/leanfran-zig#v([0-9.]+).*@\1@p'
done
check_version langs/Cpp/CMakeLists.txt 's/^project\(leanfran_cpp VERSION ([^ ]*) LANGUAGES CXX\)$/\1/p'
check_version langs/Cpp/include/leanfran/version.hpp 's/^#define LEANFRAN_CPP_VERSION "([^"]*)"$/\1/p'
for doc in langs/Cpp/README.md docs/cpp-guide.md; do
  check_version "$doc" 's/^[[:space:]]*GIT_TAG v([0-9.]+)$/\1/p'
done
