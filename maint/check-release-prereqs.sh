#!/usr/bin/env bash
# Check the publish destinations before a release or publish run.
# usage: maint/check-release-prereqs.sh [--allow-missing-pubdev] [--skip-environments]
set -euo pipefail

allow_missing_pubdev=0
check_environments=1
while [[ $# -gt 0 ]]; do
  case "$1" in
    --allow-missing-pubdev) allow_missing_pubdev=1 ;;
    --skip-environments) check_environments=0 ;;
    -h|--help)
      echo 'usage: maint/check-release-prereqs.sh [--allow-missing-pubdev] [--skip-environments]'
      exit 0
      ;;
    *)
      echo "check-release-prereqs.sh: unknown option: $1" >&2
      exit 2
      ;;
  esac
  shift
done

fail() {
  echo "check-release-prereqs.sh: $*" >&2
  exit 1
}

tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT

mirrors=(leanfran-php leanfran-go leanfran-swift leanfran-zig)
for mirror in "${mirrors[@]}"; do
  url="https://github.com/conao3/$mirror.git"
  if ! GIT_TERMINAL_PROMPT=0 git ls-remote "$url" >/dev/null 2>&1; then
    fail "cannot reach the mirror repository $url"
  fi
  echo "mirror $mirror: reachable"
done

pubdev_body="$tmp/pubdev.json"
if ! status=$(curl -sS --retry 3 --retry-delay 2 --max-time 30 \
    -H 'Accept: application/vnd.pub.v2+json' -o "$pubdev_body" -w '%{http_code}' \
    https://pub.dev/api/packages/leanfran); then
  fail 'could not check pub.dev for package leanfran'
fi
case "$status" in
  200)
    if ! jq -e '.name == "leanfran" and (.versions | type == "array")' "$pubdev_body" >/dev/null 2>&1; then
      fail 'pub.dev returned an invalid response for package leanfran'
    fi
    echo 'pub.dev package leanfran: present'
    ;;
  404)
    message='pub.dev has no package leanfran. Publish the first release by hand as docs/dart-development.md First release describes, then run Publish again with the same tag.'
    if [[ $allow_missing_pubdev == 1 ]]; then
      echo "note: $message"
    else
      fail "$message"
    fi
    ;;
  *)
    fail "pub.dev lookup failed (HTTP $status)"
    ;;
esac

if [[ $check_environments == 1 ]]; then
  [[ -n ${GITHUB_REPOSITORY:-} ]] || fail 'GITHUB_REPOSITORY is required for the environment check'
  [[ -n ${GITHUB_TOKEN:-} ]] || fail 'GITHUB_TOKEN is required for the environment check'

  required=(crates.io pypi npm clojars packagist go-mirror maven-central rubygems swift-mirror nuget hex zig-mirror pub.dev)
  names="$tmp/environments.txt"
  : > "$names"
  page=1
  environments_available=1
  while :; do
    body="$tmp/environments-$page.json"
    url="https://api.github.com/repos/$GITHUB_REPOSITORY/environments?per_page=100&page=$page"
    if ! status=$(curl -sS --retry 3 --retry-delay 2 --max-time 30 \
        -H "Authorization: Bearer $GITHUB_TOKEN" \
        -H 'Accept: application/vnd.github+json' \
        -H 'X-GitHub-Api-Version: 2022-11-28' \
        -o "$body" -w '%{http_code}' "$url"); then
      fail 'could not list the GitHub environments'
    fi
    if [[ $status == 403 ]]; then
      echo 'note: GitHub returned HTTP 403 for the environment list; continuing without the environment check'
      environments_available=0
      break
    fi
    [[ $status == 200 ]] || fail "GitHub environment lookup failed (HTTP $status)"
    if ! jq -e '(.environments | type == "array") and ((.total_count | type) == "number") and all(.environments[]; (.name | type) == "string")' "$body" >/dev/null 2>&1; then
      fail 'GitHub returned an invalid environment list'
    fi
    jq -r '.environments[].name' "$body" >> "$names"
    count=$(jq '.environments | length' "$body")
    total=$(jq '.total_count' "$body")
    seen=$(wc -l < "$names")
    if (( count == 0 || seen >= total )); then
      break
    fi
    page=$((page + 1))
  done

  if [[ $environments_available == 1 ]]; then
    missing=()
    for name in "${required[@]}"; do
      if ! grep -Fxq -- "$name" "$names"; then
        missing+=("$name")
      fi
    done
    if (( ${#missing[@]} > 0 )); then
      fail "missing GitHub environments: ${missing[*]}"
    fi
    echo "GitHub environments: all ${#required[@]} required environments exist"
  fi
fi
