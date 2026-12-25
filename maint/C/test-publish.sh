#!/usr/bin/env bash
# Install the C compiler of a tag and build a consumer with it: test-publish.sh [--via lake|nix|all] [vX.Y.Z]
# Without a tag, the script checks the working tree under a temporary tag of the next version.
# --via selects the installation: a Lake build of the tag, a Nix profile, or both (the default).
# LEANFRAN_PUBLISH_SEED=<dir> starts the Lake build from the `lib` and `ir` of that `.lake/build` directory.
# Lake compares their traces with the sources of the tag, and the executable is always linked from them.
set -euo pipefail

usage() {
    echo 'usage: maint/C/test-publish.sh [--via lake|nix|all] [vX.Y.Z]' >&2
    exit 2
}
via=all
if [[ ${1:-} == --via ]]; then
    [[ ${2:-} =~ ^(lake|nix|all)$ ]] || usage
    via=$2
    shift 2
fi
if [[ $# -gt 1 || ( $# == 1 && ! $1 =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ) ]]; then usage; fi

root=$(cd "$(dirname "$0")/../.." && pwd)
seed=${LEANFRAN_PUBLISH_SEED:-}
if [[ -n $seed ]]; then
    if [[ ! -d $seed/lib || ! -d $seed/ir ]]; then
        echo "test-publish.sh: LEANFRAN_PUBLISH_SEED: no lib and ir in $seed" >&2
        exit 2
    fi
    seed=$(cd "$seed" && pwd)
fi
temp=$(mktemp -d)
trap 'rm -rf -- "$temp"' EXIT

if [[ $# == 1 ]]; then
    tag=$1
    remote=https://github.com/conao3/lean-leanfran.git
    flake="github:conao3/lean-leanfran/$tag"
else
    source="$temp/source"
    git clone --quiet --no-local --depth 1 "$root" "$source"
    git -C "$root" diff --binary HEAD -- | git -C "$source" apply --allow-empty
    version=$("$source/maint/next-version.sh" patch)
    "$source/maint/set-version.sh" "$version" C
    git -C "$source" -c user.name='C publish check' -c user.email='c-publish@example.invalid' \
        -c commit.gpgsign=false -c core.hooksPath=/dev/null commit --quiet -am "Test C release v$version"
    tag="v$version"
    git -C "$source" tag --no-sign "$tag"
    remote="file://$source"
    flake="git+$remote?ref=refs/tags/$tag"
fi

checkout="$temp/checkout"
version=${tag#v}
git -c advice.detachedHead=false clone --quiet --depth 1 --branch "$tag" "$remote" "$checkout"

check_version() {
    local actual
    actual=$(sed -En "$2" "$1")
    if [[ $actual != "$version" ]]; then
        printf 'test-publish.sh: %s: expected version %s, found %s\n' \
            "$1" "$version" "${actual:-<missing>}" >&2
        return 1
    fi
}

check_version "$checkout/langs/C/lakefile.toml" 's/^version = "([^"]*)"$/\1/p'

mkdir "$temp/consumer"
cp "$checkout/lean-toolchain" "$temp/consumer/"
cp -R "$checkout/langs/C/tests" "$temp/consumer/"

check_consumer() (
    local compiler=$1 out="$temp/$2" flags
    cd "$temp/consumer/tests/cases"
    lake build Examples.PublicApi
    lake env "$compiler" --lang c module generate --module-name Examples.PublicApi --output-dir "$out"
    "$compiler" --lang c build --output-dir "$out"
    check_version "$out/leanfran.h" 's/^#define LEANFRAN_VERSION "([^"]*)"$/\1/p'
    flags=$(pkg-config --cflags --libs "$out/public_api.pc")
    eval 'cc -std=c11 ../link/main.c -o "$out/consumer" '"$flags"
    "$out/consumer"
    printf 'C consumer passed for %s via %s\n' "$tag" "$2"
)

if [[ $via != lake ]]; then
    nix profile install --profile "$temp/profile" "$flake#leanfran"
    check_consumer "$temp/profile/bin/leanfran" nix
fi

if [[ $via != nix ]]; then
    if [[ -n $seed ]]; then
        mkdir -p "$checkout/.lake/build"
        cp -a "$seed/lib" "$seed/ir" "$checkout/.lake/build/"
    fi
    (cd "$checkout" && lake build leanfran)
    check_consumer "$checkout/.lake/build/bin/leanfran" lake
fi
