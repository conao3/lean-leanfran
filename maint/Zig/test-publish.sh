#!/usr/bin/env bash
# Publishes the package to a local mirror, and uses its archive in a project without a path to this checkout.
set -euo pipefail
cd "$(dirname "$0")/../.."
root=$PWD
compiler=$PWD/.lake/build/bin/leanfran
tag=v$("$compiler" --version | awk '{print $2}')
export ZIG_GLOBAL_CACHE_DIR=${ZIG_GLOBAL_CACHE_DIR:-$PWD/langs/Zig/test-out/zig-global-cache}
mkdir -p "$ZIG_GLOBAL_CACHE_DIR"
work=$(mktemp -d)
# The files of a fetched package may be read-only.
trap 'chmod -R u+w "$work"; rm -rf "$work"' EXIT
mirror=$work/leanfran-zig.git
snapshot=$work/snapshot
git init -q --bare --initial-branch=master "$mirror"
maint/Zig/mirror-snapshot.sh "$tag" "$snapshot"
# The cache is outside the snapshot, which stays as it is.
(cd "$snapshot" && zig build test --cache-dir "$work/snapshot-cache")
push_snapshot() { maint/Zig/mirror-push.sh "$tag" "$snapshot" "$mirror"; }
push_snapshot
[[ $(git -C "$mirror" ls-tree --name-only "$tag") == $'LICENSE\nREADME.md\nbuild.zig\nbuild.zig.zon\ncli\nsrc' ]]
push_snapshot
# Publish compares the hash of the snapshot with that of the tag.
snapshot_hash=$(zig fetch "$snapshot")
echo changed >> "$snapshot/README.md"
if push_snapshot >"$work/retry.log" 2>&1; then
    echo "Mirror accepted a different snapshot for $tag" >&2
    exit 1
fi
grep -F "Mirror tag $tag differs from the snapshot" "$work/retry.log"

tarball=$work/leanfran-$tag.tar.gz
git -C "$mirror" archive --format=tar.gz --prefix="leanfran-$tag/" "$tag" -o "$tarball"
hash=$(zig fetch "file://$tarball")
[[ $hash =~ ^leanfran-${tag#v}-[A-Za-z0-9_-]+$ ]] || { echo "Unexpected package hash: $hash" >&2; exit 1; }
[[ $hash == "$snapshot_hash" ]]
# README.md is not in `.paths` of build.zig.zon, so it does not change the hash.
changed=$work/leanfran-readme-changed.tar.gz
tar -czf "$changed" -C "$work" snapshot
[[ $(zig fetch "file://$changed") == "$hash" ]]
# `zig fetch` of Zig 0.17.1 caches an archive below its top directory, and `zig build` then finds another hash.
# Without the cached entry, the project unpacks the archive itself.
rm -f "$ZIG_GLOBAL_CACHE_DIR/p/$hash.tar.gz"

app=$work/app
git ls-files -z -- langs/Zig/samples/verified-clamp |
    while IFS= read -r -d '' file; do
        target=$app/${file#langs/Zig/samples/verified-clamp/}
        mkdir -p -- "$(dirname -- "$target")"
        cp -- "$file" "$target"
    done
rm -r "$app/src/_lean" "$app/leanfran.manifest.json" "$app/leanfran.lock"
python3 - "$app/build.zig.zon" "file://$tarball" "$hash" <<'PY'
import sys

path, url, digest = sys.argv[1:]
with open(path, encoding="utf-8") as file:
    text = file.read()
old = '.{ .path = "../.." }'
assert text.count(old) == 1, text
with open(path, "w", encoding="utf-8") as file:
    file.write(text.replace(old, f'.{{ .url = "{url}", .hash = "{digest}" }}'))
PY
if grep -F "$root" "$app/build.zig.zon"; then exit 1; fi

unset LEANFRAN_ZIG_CLI LEANFRAN_CLI LEANFRAN_AUTO_SYNC LEANFRAN_SYNC_MODELS
cd "$app"
"$compiler" --lang zig sync
"$compiler" --lang zig check --require proved
"$compiler" --lang zig status --require proved
grep -F '"status": "proved"' leanfran.lock
zig build run | grep -Fx 'verified clamp passed'
echo 'test-publish.sh: passed'
