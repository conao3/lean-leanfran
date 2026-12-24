#!/usr/bin/env bash
set -euo pipefail

maint_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
push_release="$maint_dir/push-release.sh"
check_version="$maint_dir/check-version.sh"
next_version="$maint_dir/next-version.sh"

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export GIT_CONFIG_COUNT=2 GIT_CONFIG_KEY_0=core.hooksPath GIT_CONFIG_VALUE_0=/dev/null
export GIT_CONFIG_KEY_1=advice.detachedHead GIT_CONFIG_VALUE_1=false
export BRANCH=master VERSION=1.2.3
export GIT_AUTHOR_NAME=Test GIT_COMMITTER_NAME=Test
export GIT_AUTHOR_EMAIL=test@example.invalid GIT_COMMITTER_EMAIL=test@example.invalid

populate_version_tree() {
    local root=$1 ver=$2
    mkdir -p \
        "$root/Leanfran" \
        "$root/.claude-plugin" \
        "$root/docs" \
        "$root/langs/Rust/crates/leanfran" \
        "$root/langs/Python" \
        "$root/langs/TypeScript" \
        "$root/langs/Clojure/src/leanfran" \
        "$root/langs/PHP/src" \
        "$root/langs/Go/samples/verified-clamp" \
        "$root/langs/C/support" \
        "$root/langs/Java/src/main/java/io/github/conao3/leanfran" \
        "$root/langs/Ruby/lib/leanfran" \
        "$root/langs/Swift/Sources/Leanfran" \
        "$root/langs/CSharp/src/Leanfran" \
        "$root/langs/Elixir/lib/leanfran" \
        "$root/langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin" \
        "$root/langs/Dart/lib/src" \
        "$root/langs/Zig/src" \
        "$root/langs/Cpp/include/leanfran"

    printf 'def version : String := "%s"\n' "$ver" > "$root/Leanfran/Version.lean"
    printf '{\n  "version": "%s",\n  "name": "leanfran"\n}\n' "$ver" > "$root/.claude-plugin/plugin.json"
    printf '{\n  "version": "%s",\n  "name": "conao3-lean-leanfran"\n}\n' "$ver" > "$root/.claude-plugin/marketplace.json"

    printf '[workspace.package]\nversion = "%s"\n' "$ver" > "$root/langs/Rust/Cargo.toml"
    cat > "$root/langs/Rust/crates/leanfran/Cargo.toml" <<EOF
[package]
name = "leanfran"
version.workspace = true

[dependencies]
leanfran-runtime = { path = "../leanfran-runtime", version = "$ver" }
EOF
    cat > "$root/langs/Rust/Cargo.lock" <<EOF
[[package]]
name = "leanfran"
version = "$ver"
EOF
    printf 'leanfran = "%s"\nleanfran-build = "%s"\n' "$ver" "$ver" > "$root/langs/Rust/README.md"
    printf 'leanfran = { version = "%s", default-features = false }\n' "$ver" > "$root/docs/rust-guide.md"

    printf 'version = "%s"\n' "$ver" > "$root/langs/Python/pyproject.toml"
    printf '[[package]]\nname = "leanfran"\nversion = "%s"\n' "$ver" > "$root/langs/Python/uv.lock"
    printf '{\n  "version": "%s",\n  "name": "leanfran"\n}\n' "$ver" > "$root/langs/TypeScript/package.json"

    printf '  :version "%s"\n' "$ver" > "$root/langs/Clojure/deps.edn"
    printf '(def version\n  "The release of the library."\n  "%s")\n' "$ver" > "$root/langs/Clojure/src/leanfran/cli.clj"
    printf '{:deps {io.github.conao3/leanfran {:mvn/version "%s"}}}\n' "$ver" > "$root/langs/Clojure/README.md"

    printf "    public const VERSION = '%s';\n" "$ver" > "$root/langs/PHP/src/Lean.php"
    printf 'const Version = "%s"\n' "$ver" > "$root/langs/Go/leanfran.go"
    printf 'module sample\n\nrequire github.com/conao3/leanfran-go v%s\n' "$ver" > "$root/langs/Go/samples/verified-clamp/go.mod"
    printf 'version = "%s"\n' "$ver" > "$root/langs/C/lakefile.toml"
    printf '#define LEANFRAN_VERSION "%s"\n' "$ver" > "$root/langs/C/support/leanfran.h"

    printf '  <version>%s</version>\n' "$ver" > "$root/langs/Java/pom.xml"
    printf '    public static final String VERSION = "%s";\n' "$ver" > "$root/langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java"
    for doc in "$root/langs/Java/README.md" "$root/docs/java-guide.md"; do
        printf '  <version>%s</version>\n    implementation("io.github.conao3:leanfran-java:%s")\n' "$ver" "$ver" > "$doc"
    done

    printf "  VERSION = '%s'\n" "$ver" > "$root/langs/Ruby/lib/leanfran/version.rb"
    for doc in "$root/langs/Ruby/README.md" "$root/docs/ruby-guide.md"; do
        printf 'gem "leanfran", "%s"\ngem install leanfran -v %s\n' "$ver" "$ver" > "$doc"
    done

    printf '  public static let version = "%s"\n' "$ver" > "$root/langs/Swift/Sources/Leanfran/Version.swift"
    for doc in "$root/langs/Swift/README.md" "$root/docs/swift-guide.md"; do
        cat > "$doc" <<EOF
This example targets $ver.
  dependencies: [.package(url: "https://github.com/conao3/leanfran-swift", exact: "$ver")],
EOF
    done

    printf '    <Version>%s</Version>\n' "$ver" > "$root/langs/CSharp/src/Leanfran/Leanfran.csproj"
    printf '    public const string Version = "%s";\n' "$ver" > "$root/langs/CSharp/src/Leanfran/LeanfranVersion.cs"
    for doc in "$root/langs/CSharp/README.md" "$root/docs/csharp-guide.md"; do
        printf 'dotnet add package Leanfran --version %s\n' "$ver" > "$doc"
    done

    printf '  @version "%s"\n' "$ver" > "$root/langs/Elixir/mix.exs"
    printf '  def version, do: "%s"\n' "$ver" > "$root/langs/Elixir/lib/leanfran/version.ex"
    for doc in "$root/langs/Elixir/README.md" "$root/docs/elixir-guide.md"; do
        printf '    {:leanfran, "%s"}\n' "$ver" > "$doc"
    done

    printf '  <version>%s</version>\n' "$ver" > "$root/langs/Kotlin/pom.xml"
    printf '    public const val VERSION: String = "%s"\n' "$ver" > "$root/langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt"
    for doc in "$root/langs/Kotlin/README.md" "$root/docs/kotlin-guide.md"; do
        printf '  <version>%s</version>\n    implementation("io.github.conao3:leanfran-kotlin:%s")\n' "$ver" "$ver" > "$doc"
    done

    printf 'name: leanfran\nversion: %s\n' "$ver" > "$root/langs/Dart/pubspec.yaml"
    printf "const String leanfranVersion = '%s';\n" "$ver" > "$root/langs/Dart/lib/src/version.dart"
    cat > "$root/langs/Dart/CHANGELOG.md" <<EOF
## $ver

See the [release notes](https://github.com/conao3/lean-leanfran/releases/tag/v$ver) of leanfran $ver.
EOF
    for doc in "$root/langs/Dart/README.md" "$root/docs/dart-guide.md"; do
        printf 'dart pub add leanfran:%s\n' "$ver" > "$doc"
    done

    printf '.{\n    .version = "%s",\n}\n' "$ver" > "$root/langs/Zig/build.zig.zon"
    printf 'pub const version = "%s";\n' "$ver" > "$root/langs/Zig/src/version.zig"
    for doc in "$root/langs/Zig/README.md" "$root/docs/zig-guide.md"; do
        cat > "$doc" <<EOF
This example targets $ver.
zig fetch --save git+https://github.com/conao3/leanfran-zig#v$ver
EOF
    done

    printf 'project(leanfran_cpp VERSION %s LANGUAGES CXX)\n' "$ver" > "$root/langs/Cpp/CMakeLists.txt"
    printf '#define LEANFRAN_CPP_VERSION "%s"\n' "$ver" > "$root/langs/Cpp/include/leanfran/version.hpp"
    for doc in "$root/langs/Cpp/README.md" "$root/docs/cpp-guide.md"; do
        printf '  GIT_TAG v%s\n' "$ver" > "$doc"
    done
}

# Build base and bumped templates once for fast copies across scenarios.
mkdir "$tmp/tpl-base" "$tmp/tpl-release"
populate_version_tree "$tmp/tpl-base" 1.2.2
populate_version_tree "$tmp/tpl-release" "$VERSION"

# 1. Unit tests for next-version.sh and check-version.sh
mkdir "$tmp/version-unit"
cp -a "$tmp/tpl-base/." "$tmp/version-unit/"
git -C "$tmp/version-unit" init -q --initial-branch=master
git -C "$tmp/version-unit" add .
git -C "$tmp/version-unit" commit -qm "init 1.2.2"

if "$next_version" >/dev/null 2>&1; then
    echo "next-version: expected exit 2 with missing args" >&2
    exit 1
fi
if "$next_version" --dir "$tmp/version-unit" bogus >/dev/null 2>&1; then
    echo "next-version: expected exit 2 with invalid bump part" >&2
    exit 1
fi
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.2.3"
test "$("$next_version" --dir "$tmp/version-unit" minor)" = "1.3.0"
test "$("$next_version" --dir "$tmp/version-unit" major)" = "2.0.0"

"$check_version" --dir "$tmp/version-unit" 1.2.2
if "$check_version" --dir "$tmp/version-unit" 1.2.3 >/dev/null 2>&1; then
    echo "check-version: expected mismatch failure" >&2
    exit 1
fi

# Verify Java, Kotlin, Dart, Zig and C++ ahead-version extraction in next-version.sh.
printf '  <version>1.4.0</version>\n' > "$tmp/version-unit/langs/Java/pom.xml"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.4.1"
printf '    public static final String VERSION = "1.5.0";\n' > "$tmp/version-unit/langs/Java/src/main/java/io/github/conao3/leanfran/Lean.java"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.5.1"
printf '    public const val VERSION: String = "1.6.0"\n' > "$tmp/version-unit/langs/Kotlin/src/main/kotlin/io/github/conao3/leanfran/kotlin/Lean.kt"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.6.1"
printf 'version: 1.7.0\n' > "$tmp/version-unit/langs/Dart/pubspec.yaml"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.7.1"
printf "const String leanfranVersion = '1.8.0';\n" > "$tmp/version-unit/langs/Dart/lib/src/version.dart"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.8.1"
printf '    .version = "1.9.0",\n' > "$tmp/version-unit/langs/Zig/build.zig.zon"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.9.1"
printf 'pub const version = "1.10.0";\n' > "$tmp/version-unit/langs/Zig/src/version.zig"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.10.1"
printf 'project(leanfran_cpp VERSION 1.11.0 LANGUAGES CXX)\n' > "$tmp/version-unit/langs/Cpp/CMakeLists.txt"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.11.1"
printf '#define LEANFRAN_CPP_VERSION "1.12.0"\n' > "$tmp/version-unit/langs/Cpp/include/leanfran/version.hpp"
test "$("$next_version" --dir "$tmp/version-unit" patch)" = "1.12.1"
if "$check_version" --dir "$tmp/version-unit" 1.2.2 >/dev/null 2>&1; then
    echo "check-version: expected failure when backend versions drift" >&2
    exit 1
fi
cp -a "$tmp/tpl-base/." "$tmp/version-unit/"
for file in langs/Dart/pubspec.yaml langs/Dart/CHANGELOG.md langs/Zig/build.zig.zon langs/Zig/README.md \
    langs/Cpp/CMakeLists.txt langs/Cpp/include/leanfran/version.hpp langs/Cpp/README.md docs/cpp-guide.md; do
    sed -i.bak 's/1\.2\.2/1.2.1/' "$tmp/version-unit/$file"
    if output=$("$check_version" --dir "$tmp/version-unit" 1.2.2 2>&1); then
        echo "check-version: expected failure when $file drifts" >&2
        exit 1
    fi
    grep -qF "$file: expected version 1.2.2, found 1.2.1" <<< "$output"
    mv "$tmp/version-unit/$file.bak" "$tmp/version-unit/$file"
done
"$check_version" --dir "$tmp/version-unit" 1.2.2
echo "version-unit: next-version.sh and check-version.sh checks passed"

# 1b. Verify apply-version.sh combines the set-plain patch with the individual patches.
mkdir "$tmp/apply-version"
cp -a "$tmp/tpl-base/." "$tmp/apply-version/"
git -C "$tmp/apply-version" init -q --initial-branch=master
git -C "$tmp/apply-version" add .
git -C "$tmp/apply-version" commit -qm "init 1.2.2"
mkdir "$tmp/apply-version/maint"
cp "$maint_dir/apply-version.sh" "$maint_dir/set-core-version.sh" "$maint_dir/check-version.sh" \
    "$maint_dir/version.py" "$tmp/apply-version/maint/"
cp -R "$maint_dir/targets" "$tmp/apply-version/maint/"
chmod +x "$tmp/apply-version/maint/"*.sh
cp -a "$tmp/tpl-release/." "$tmp/apply-version/"
find "$tmp/apply-version" -type f -not -path '*/.git/*' -exec touch -t 200001010000 {} +
patches="$tmp/apply-version-patches"
mkdir "$patches"
(
    cd "$tmp/apply-version"
    git add -u
    git diff --cached --binary -- . \
        ':(exclude)langs/Rust' ':(exclude)docs/rust-guide.md' \
        ':(exclude)langs/Python' ':(exclude)langs/TypeScript' \
        ':(exclude)langs/Clojure' ':(exclude)langs/Go' > "$patches/version-plain.patch"
    git diff --cached --binary -- langs/Rust docs/rust-guide.md > "$patches/version-Rust.patch"
    git diff --cached --binary -- langs/Python > "$patches/version-Python.patch"
    git diff --cached --binary -- langs/TypeScript > "$patches/version-TypeScript.patch"
    git diff --cached --binary -- langs/Clojure > "$patches/version-Clojure.patch"
    git diff --cached --binary -- langs/Go > "$patches/version-Go.patch"
    git reset -q --hard HEAD
)
cp "$patches/"version-*.patch "$tmp/apply-version/"
(cd "$tmp/apply-version" && bash maint/apply-version.sh "$VERSION")
if ! diff -r --exclude=.git --exclude=maint "$tmp/tpl-release" "$tmp/apply-version"; then
    echo "apply-version: final tree differs from the direct version tree" >&2
    exit 1
fi
echo "apply-version: combined plain patch and individual patches produce the same tree"

export TEST_GIT
TEST_GIT=$(command -v git)
mkdir "$tmp/bin"
cat > "$tmp/bin/git" <<'EOF'
#!/usr/bin/env bash
set -euo pipefail
if [[ $1 == push && "$*" == *:refs/heads/master* && ! -e ../during-push-done ]]; then
    touch ../during-push-done
    case $DURING_PUSH in
        rewind)
            "$TEST_GIT" -C ../writer push -q origin +HEAD^:refs/heads/master
            ;;
        advance)
            echo during > ../writer/during
            "$TEST_GIT" -C ../writer add during
            "$TEST_GIT" -C ../writer commit -qm "advance during push"
            "$TEST_GIT" -C ../writer push -q origin master
            ;;
    esac
fi
exec "$TEST_GIT" "$@"
EOF
chmod +x "$tmp/bin/git"

fail() {
    cat output
    git -C remote show-ref
    echo "$scenario: $1" >&2
    exit 1
}

for scenario in unchanged advance-1 advance-3 advance-during-push conflict stale-after-cherry-pick rewind rewind-during-push existing-tag; do
    mkdir "$tmp/$scenario"
    cd "$tmp/$scenario"
    git init -q --bare --initial-branch=master remote
    git init -q --initial-branch=master writer
    git -C writer remote add origin ../remote
    cp -a "$tmp/tpl-base/." writer/
    git -C writer add .
    git -C writer commit -qm base
    git -C writer commit -qm second-base --allow-empty
    git -C writer push -q origin master
    git clone -q "file://$PWD/remote" release
    cp -a "$tmp/tpl-release/." release/
    git -C release add .
    git -C release commit -qm "release v$VERSION"
    release_commit=$(git -C release rev-parse HEAD)

    case $scenario in
        advance-[0-9]*)
            for ((i = 1; i <= ${scenario#advance-}; i++)); do
                echo "$i" > writer/other
                git -C writer add other
                git -C writer commit -qm "advance $i"
            done
            ;;
        conflict)
            printf 'def version : String := "9.9.9"\n' > writer/Leanfran/Version.lean
            git -C writer commit -qam conflict
            ;;
        stale-after-cherry-pick)
            mkdir -p writer/langs/Go/samples/added-during-release
            printf 'module added\n\nrequire github.com/conao3/leanfran-go v1.2.2\n' \
                > writer/langs/Go/samples/added-during-release/go.mod
            git -C writer add langs/Go/samples/added-during-release/go.mod
            git -C writer commit -qm "add Go sample pinned to old version"
            ;;
        rewind)
            git -C writer push -q origin +HEAD^:refs/heads/master
            ;;
        existing-tag)
            git -C writer tag -a "v$VERSION" -m existing
            git -C writer push -q origin "refs/tags/v$VERSION"
            ;;
    esac
    if [[ $scenario != rewind ]]; then
        git -C writer push -q origin master
    fi
    before=$(git -C remote show-ref)

    release_path=$PATH
    DURING_PUSH=
    if [[ $scenario == *-during-push ]]; then
        release_path="$tmp/bin:$PATH"
        DURING_PUSH=${scenario%-during-push}
    fi
    export DURING_PUSH
    status=0
    (cd release && PATH="$release_path" && "$push_release") > output 2>&1 || status=$?

    kept=$(git -C writer rev-parse master)
    if [[ $scenario == rewind || $scenario == rewind-during-push ]]; then
        kept=$(git -C writer rev-parse master^)
    fi
    git -C remote merge-base --is-ancestor "$kept" master || fail "dropped commits from master"

    case $scenario in
        conflict|stale-after-cherry-pick|existing-tag)
            [[ $status != 0 ]] || fail "unexpectedly succeeded"
            [[ $(git -C remote show-ref) == "$before" ]] || fail "changed remote refs"
            if [[ $scenario == existing-tag ]]; then
                grep -qF 'already exists' output || fail "missing message"
            elif [[ $scenario == stale-after-cherry-pick ]]; then
                grep -qF 'expected version 1.2.3, found 1.2.2' output || fail "missing version mismatch message"
            else
                grep -qF 'Start a new Release run' output || fail "missing message"
            fi
            echo "$scenario: stopped and pushed nothing"
            ;;
        *)
            [[ $status == 0 ]] || fail "failed"
            [[ $(git -C remote rev-parse "v$VERSION^{commit}") == "$(git -C remote rev-parse master)" ]] || fail "tag is not master"
            [[ $(git -C remote rev-parse master^) == "$kept" ]] || fail "parent is not the latest master"
            [[ $(git -C remote show master:Leanfran/Version.lean) == "def version : String := \"$VERSION\"" ]] || fail "version not written"
            [[ $(git -C remote log -1 --format=%s master) == "release v$VERSION" ]] || fail "commit message"
            if [[ $scenario == rewind* ]]; then
                ! git -C remote merge-base --is-ancestor "$(git -C writer rev-parse master)" master || fail "restored rewound commits"
            fi
            if [[ $scenario == unchanged ]]; then
                [[ $(git -C remote rev-parse master) == "$release_commit" ]] || fail "master is not the release commit"
            fi
            echo "$scenario: release commit and tag pushed on the latest master"
            ;;
    esac
done
