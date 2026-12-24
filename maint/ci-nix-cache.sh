#!/usr/bin/env bash
# Keep what the dev shells need and cache.nixos.org lacks in a directory for CI.
# flake.nix lists those packages per shell in legacyPackages.<system>.uncached.
#   ci-nix-cache.sh key SHELL...          print the hash of the derivations of the packages
#   ci-nix-cache.sh save DIR SHELL...     export the missing paths of the packages into DIR
#   ci-nix-cache.sh restore DIR SHELL...  realise the shells, importing the paths in DIR
# Paths over 2 GB stay out of DIR: DIR/prebuild lists their derivations, and restore builds
# them, and substitutes DIR/substitute from cache.nixos.org, before it imports the paths that
# refer to them. Sizes and times go to the standard error.
set -euo pipefail
usage() {
  echo "usage: ci-nix-cache.sh key SHELL... | save|restore DIR SHELL..." >&2
  exit 2
}
mode=${1:-}
case "$mode" in
  key) [[ $# -ge 2 ]] || usage; shift ;;
  save | restore) [[ $# -ge 3 ]] || usage; dir=$(realpath -m "$2"); shift 2 ;;
  *) usage ;;
esac
cd "$(dirname "$0")/.."
system=$(nix eval --raw --impure --expr builtins.currentSystem)
limit=2000000000

log() { echo "ci-nix-cache: $*" >&2; }

# uncached ATTRIBUTE SHELL...: that attribute (drvPath or outPath) of the packages, one per line.
uncached() {
  local attribute=$1 names
  shift
  names=$(printf '"%s" ' "$@")
  nix eval --raw ".#legacyPackages.$system.uncached" --apply \
    "u: builtins.concatStringsSep \"\" (map (p: \"\${p.$attribute}\\n\") (builtins.concatMap (s: u.\${s} or [ ]) [ $names]))"
}

import_dir() {
  local drv drvs=()
  xargs nix-store --realise < "$dir/substitute" > /dev/null || return 1
  while read -r drv; do
    if [[ -e $drv ]]; then
      drvs+=("$drv")
    fi
  done < "$dir/prebuild"
  if [[ ${#drvs[@]} -gt 0 ]]; then
    nix-store --realise "${drvs[@]}" > /dev/null || return 1
  fi
  zstd -dc "$dir/store.nar.zst" | nix-store --import > /dev/null
}

if [[ $mode == key ]]; then
  packages=$(uncached drvPath "$@")
  [[ -n $packages ]] || { log "no uncached packages for $*"; exit 1; }
  sha256sum <<< "$packages" | cut -c1-32
  exit 0
fi

if [[ $mode == restore ]]; then
  for shell in "$@"; do
    nix path-info --derivation ".#devShells.$system.$shell" > /dev/null
  done
  if [[ -f $dir/store.nar.zst ]]; then
    start=$SECONDS
    if import_dir; then
      log "imported $(du -h "$dir/store.nar.zst" | cut -f1) in $((SECONDS - start))s"
    else
      log "could not import $dir; building the shells without it"
    fi
  else
    log "nothing to import; building the shells"
  fi
  start=$SECONDS
  for shell in "$@"; do
    nix develop ".#$shell" -c true
  done
  log "entered $* in $((SECONDS - start))s"
  exit 0
fi

work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
start=$SECONDS
uncached outPath "$@" > "$work/packages"
[[ -s $work/packages ]] || { log "no uncached packages for $*"; exit 1; }
xargs nix path-info --recursive < "$work/packages" | sort -u > "$work/closure"
xargs -P 32 -I{} sh -c '
  hash=$(basename "$1" | cut -c1-32)
  code=$(curl -s -o /dev/null -w "%{http_code}" -A "lean-leanfran-ci/1" "https://cache.nixos.org/$hash.narinfo")
  [ "$code" = 200 ] || echo "$1"
' sh {} < "$work/closure" | sort > "$work/missing"
rm -rf -- "$dir"
mkdir -p -- "$dir"
comm -23 "$work/closure" "$work/missing" > "$dir/substitute"
: > "$dir/prebuild"
small=()
if [[ -s $work/missing ]]; then
  while read -r path size; do
    if [[ $size -gt $limit ]]; then
      nix-store --query --deriver "$path" >> "$dir/prebuild"
    else
      small+=("$path")
    fi
  done < <(xargs nix path-info --size < "$work/missing")
fi
if [[ ${#small[@]} -gt 0 ]]; then
  nix-store --export "${small[@]}" | zstd -T0 -q -o "$dir/store.nar.zst"
fi
log "$(wc -l < "$work/missing") missing paths, ${#small[@]} exported to $dir ($(du -sh "$dir" | cut -f1)) in $((SECONDS - start))s, $(wc -l < "$dir/prebuild") to build first"
