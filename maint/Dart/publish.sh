#!/usr/bin/env bash
# Publish the release version of the Dart package and wait until pub.dev has it. Only a workflow of GitHub Actions
# that a tag started runs this, with TAG=vX.Y.Z. pub.dev accepts the OIDC identity of the job, so there is no secret.
#
# The test sets these variables:
#   LEANFRAN_PUB_API_URL        the package in the API, https://pub.dev/api/packages/leanfran by default
#   LEANFRAN_PUB_PUBLISH_CMD    the command that publishes the package in the current directory, without a token
#   LEANFRAN_PUB_POLL_TRIES     the number of lookups after the publication, 30 by default
#   LEANFRAN_PUB_POLL_INTERVAL  the seconds between them, 10 by default
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
api=${LEANFRAN_PUB_API_URL:-https://pub.dev/api/packages/leanfran}
tries=${LEANFRAN_PUB_POLL_TRIES:-30}
interval=${LEANFRAN_PUB_POLL_INTERVAL:-10}
read -ra publish <<<"${LEANFRAN_PUB_PUBLISH_CMD:-}"

fail() {
    echo "publish.sh: $*" >&2
    exit 1
}

[[ ${TAG:-} =~ ^v[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail "TAG must be vX.Y.Z, found '${TAG:-}'"
version=${TAG#v}
package=$root/langs/Dart
grep -Fxq "version: $version" "$package/pubspec.yaml" || fail "langs/Dart/pubspec.yaml does not have the version of $TAG"
grep -Fxq "const String leanfranVersion = '$version';" "$package/lib/src/version.dart" ||
    fail "langs/Dart/lib/src/version.dart does not have the version of $TAG"
grep -Fxq "## $version" "$package/CHANGELOG.md" || fail "langs/Dart/CHANGELOG.md has no section for $TAG"

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# lookup: sets `code` to 200 or 404, and `found` to whether pub.dev has the version. No other answer tells this.
lookup() {
    code=$(curl -sS --max-time 60 -H 'Accept: application/vnd.pub.v2+json' -o "$work/answer" -w '%{http_code}' "$api") ||
        fail "could not reach $api"
    found=false
    case $code in
        404) return ;;
        200) ;;
        *) fail "$api answered with HTTP $code" ;;
    esac
    found=$(python3 -I -c '
import json, sys
with open(sys.argv[1], encoding="utf-8") as file:
    versions = [row["version"] for row in json.load(file)["versions"]]
print("true" if sys.argv[2] in versions else "false")
' "$work/answer" "$version" 2>/dev/null) || fail "$api answered with something else than the versions of a package"
}

lookup
if [[ $code == 404 ]]; then
    fail 'pub.dev has no package leanfran. A workflow cannot create one: publish the first release by hand, as docs/dart-development.md describes'
fi
if $found; then
    echo "leanfran $version is already on pub.dev"
    exit
fi

"$root/maint/Dart/build-package.sh" "$work/package"
if ((${#publish[@]} == 0)); then
    [[ -n ${ACTIONS_ID_TOKEN_REQUEST_URL:-} && -n ${ACTIONS_ID_TOKEN_REQUEST_TOKEN:-} ]] ||
        fail 'no OIDC identity; run this in a job of GitHub Actions with the permission id-token: write'
    # A configuration of its own keeps the credentials of a login out. curl reads the header from a file descriptor,
    # since other processes can read the arguments.
    export HOME=$work/home XDG_CONFIG_HOME=$work/home/.config PUB_CACHE=$work/pub-cache
    mkdir -p "$XDG_CONFIG_HOME" "$PUB_CACHE"
    curl -sS --fail --max-time 60 -o "$work/identity" \
        -H @<(printf 'Authorization: bearer %s\n' "$ACTIONS_ID_TOKEN_REQUEST_TOKEN") \
        "$ACTIONS_ID_TOKEN_REQUEST_URL&audience=https%3A%2F%2Fpub.dev" || fail 'GitHub gave no OIDC token'
    PUB_TOKEN=$(python3 -I -c 'import json, sys; print(json.load(open(sys.argv[1]))["value"])' "$work/identity" 2>/dev/null) ||
        fail 'the answer of GitHub has no OIDC token'
    rm "$work/identity"
    [[ -z ${GITHUB_ACTIONS:-} ]] || echo "::add-mask::$PUB_TOKEN"
    export PUB_TOKEN
    dart --suppress-analytics pub token add https://pub.dev --env-var PUB_TOKEN
    publish=(dart --suppress-analytics pub publish --force)
fi
if ! (cd "$work/package" && "${publish[@]}"); then
    # Another run can have published the version since the first lookup.
    lookup
    $found || fail "the command failed: ${publish[*]}"
    echo "leanfran $version is already on pub.dev"
    exit
fi

for ((i = 1; i <= tries; i++)); do
    lookup
    if $found; then
        echo "leanfran $version is on pub.dev"
        exit
    fi
    ((i == tries)) || sleep "$interval"
done
fail "pub.dev does not have leanfran $version after $tries lookups"
