#!/usr/bin/env bash
# Publish the release version of the Hex package and wait until hex.pm has it. Only the `Publish` workflow runs this.
# hex.pm gives the job a token for its OIDC identity, so no other credential may be present.
#
# The test sets these variables:
#   LEANFRAN_HEX_API_URL        the API, https://hex.pm/api by default
#   LEANFRAN_HEX_PUBLISH_CMD    the command that publishes the package in the current directory
#   LEANFRAN_HEX_POLL_TRIES     the number of lookups after the publication, 30 by default
#   LEANFRAN_HEX_POLL_INTERVAL  the seconds between them, 10 by default
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
api=${LEANFRAN_HEX_API_URL:-https://hex.pm/api}
tries=${LEANFRAN_HEX_POLL_TRIES:-30}
interval=${LEANFRAN_HEX_POLL_INTERVAL:-10}
read -ra publish <<<"${LEANFRAN_HEX_PUBLISH_CMD:-mix hex.publish package --yes}"
# The devShell sets HEX_OFFLINE.
unset HEX_OFFLINE
export HEX_API_URL=$api

fail() {
    echo "publish.sh: $*" >&2
    exit 1
}

[[ -z ${HEX_API_KEY:-} ]] || fail 'HEX_API_KEY is set; Hex would use it instead of the workload identity'
if [[ -n ${HEX_HOME:-} ]]; then
    config=$HEX_HOME/hex.config
elif [[ ${MIX_XDG:-} == 1 || ${MIX_XDG:-} == true ]]; then
    config=${XDG_CONFIG_HOME:-$HOME/.config}/hex/hex.config
else
    config=$HOME/.hex/hex.config
fi
if [[ -f $config ]] && grep -Eq 'api_key|\$oauth_token' "$config"; then
    fail "$config has a credential; run 'mix hex.user deauth' or set HEX_HOME to an empty directory"
fi

version=$(sed -n 's/^  @version "\([0-9.]*\)"$/\1/p' "$root/langs/Elixir/mix.exs")
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || fail 'no release version in langs/Elixir/mix.exs'

# lookup <path>: sets `code` to 200 or 404. No other answer tells whether hex.pm has the package.
lookup() {
    code=$(curl -sS --max-time 60 -o /dev/null -w '%{http_code}' "$api/$1") || fail "could not reach $api/$1"
    [[ $code == 200 || $code == 404 ]] || fail "$api/$1 answered with HTTP $code"
}

release=packages/leanfran/releases/$version
lookup "$release"
if [[ $code == 200 ]]; then
    echo "leanfran $version is already on hex.pm"
    exit
fi
lookup packages/leanfran
[[ $code == 200 ]] ||
    fail 'hex.pm has no package leanfran. A workload identity cannot create one: publish the first release by hand, as docs/elixir-development.md describes'

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
"$root/maint/Elixir/build-package.sh" "$work/package"
(cd "$work/package" && "${publish[@]}") || fail "the command failed: ${publish[*]}"

for ((i = 1; i <= tries; i++)); do
    lookup "$release"
    if [[ $code == 200 ]]; then
        echo "leanfran $version is on hex.pm"
        exit
    fi
    ((i == tries)) || sleep "$interval"
done
fail "hex.pm does not have leanfran $version after $tries lookups; with staged publishing, the release waits for an approval on hex.pm"
