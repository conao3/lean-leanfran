#!/usr/bin/env bash
# Run publish.sh with a local server in place of pub.dev and a command that publishes nothing, and dispatch-publish.sh
# with a program in place of gh.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
version=$(sed -n 's/^version: //p' "$root/langs/Dart/pubspec.yaml")
work=$(cd "$(mktemp -d)" && pwd -P)
server=
trap '[[ -z $server ]] || kill "$server" 2>/dev/null || true; rm -rf "$work"' EXIT
export NO_PROXY=127.0.0.1 no_proxy=127.0.0.1

# The path has the answers: /<case>/<answers>. Each request takes the next answer, and the last one stays. `old` and
# `new` are packages without and with the version, `broken` is no JSON, and a number is the code of an error.
cat >"$work/server.py" <<'PY'
import collections, http.server, json, os, sys, threading

work, version = sys.argv[1:]
counts, lock = collections.Counter(), threading.Lock()
# The version is a part of another one, so a search of the text would find it.
OLD = [{"version": "0.0.1"}, {"version": version + "-dev"}, {"version": "1" + version}]
BODIES = {"old": json.dumps({"name": "leanfran", "versions": OLD}), "broken": "<html>" + version,
          "new": json.dumps({"name": "leanfran", "versions": OLD + [{"version": version}]})}


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/identity?api-version=2.0&audience=https%3A%2F%2Fpub.dev":
            isKnown = self.headers["Authorization"] == "bearer request-secret"
            return self.answer(200 if isKnown else 401, '{"value": "identity-secret"}')
        _, case, answers = self.path.split("/")
        answers = answers.split(",")
        with lock:
            answer = answers[min(counts[case], len(answers) - 1)]
            counts[case] += 1
            with open(f"{work}/{case}.requests", "a") as log:
                print(answer, file=log)
        self.answer(200 if answer in BODIES else int(answer), BODIES.get(answer, "{}"))

    def answer(self, code, text):
        body = text.encode()
        self.send_response(code)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, *_):
        pass


httpd = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
with open(work + "/port.new", "w") as file:
    file.write(str(httpd.server_port))
os.rename(work + "/port.new", work + "/port")
httpd.serve_forever()
PY
python3 "$work/server.py" "$work" "$version" &
server=$!
for _ in {1..100}; do
    [[ ! -e $work/port ]] || break
    sleep 0.1
done
port=$(<"$work/port")

cat >"$work/publish" <<'SH'
#!/usr/bin/env bash
set -euo pipefail
[[ -f pubspec.yaml && -f LICENSE && -f CHANGELOG.md && -f lean/LeanDartLib/Dart.lean && ! -e Makefile ]]
echo run >>"$1"
exit "$2"
SH
# In place of dart, for the case with the OIDC identity. The token is in the environment, not in the arguments.
mkdir "$work/bin"
cat >"$work/bin/dart" <<'SH'
#!/usr/bin/env bash
set -euo pipefail
[[ $PUB_TOKEN == identity-secret && $HOME != "$OLD_HOME" ]]
case "$*" in
    '--suppress-analytics pub token add https://pub.dev --env-var PUB_TOKEN') touch "$HOME/token" ;;
    '--suppress-analytics pub publish --force') [[ -f $HOME/token && -f pubspec.yaml ]] && echo run >>"$RUNS" ;;
    *) exit 1 ;;
esac
SH
chmod +x "$work/publish" "$work/bin/dart"

fail() {
    echo "test-publish-script.sh: $1: $2" >&2
    cat "$work/$1.out" >&2
    exit 1
}
# check <case> <answers> <status> <times that the command runs> <requests> <text> [variable=value]...
check() {
    local name=$1 url=http://127.0.0.1:$port/$1/$2 expected=$3 runs=$4 requests=$5 text=$6 status=0 found=0
    shift 6
    env -u GITHUB_ACTIONS -u ACTIONS_ID_TOKEN_REQUEST_URL -u ACTIONS_ID_TOKEN_REQUEST_TOKEN TAG="v$version" LEANFRAN_PUB_API_URL="$url" \
        LEANFRAN_PUB_PUBLISH_CMD="$work/publish $work/$name.runs 0" LEANFRAN_PUB_POLL_TRIES=3 \
        LEANFRAN_PUB_POLL_INTERVAL=0 "$@" "$root/maint/Dart/publish.sh" >"$work/$name.out" 2>&1 || status=$?
    [[ $status == "$expected" ]] || fail "$name" "expected status $expected, found $status"
    grep -Fq -- "$text" "$work/$name.out" || fail "$name" "expected '$text'"
    if [[ -e $work/$name.runs ]]; then found=$(wc -l <"$work/$name.runs"); fi
    [[ $found -eq $runs ]] || fail "$name" "expected $runs publications, found $found"
    found=0
    if [[ -e $work/$name.requests ]]; then found=$(wc -l <"$work/$name.requests"); fi
    [[ $found -eq $requests ]] || fail "$name" "expected $requests requests, found $found"
}

pids=()
run() {
    "$@" &
    pids+=($!)
}
run check published new 0 0 1 "leanfran $version is already on pub.dev"
run check release old,old,new 0 1 3 "leanfran $version is on pub.dev"
run check first 404 1 0 1 'publish the first release by hand'
run check slow old 1 1 4 "does not have leanfran $version after 3 lookups"
run check error 500 1 0 1 'answered with HTTP 500'
run check limited 429 1 0 1 'answered with HTTP 429'
run check later-error old,500 1 1 2 'answered with HTTP 500'
run check broken broken 1 0 1 'something else than the versions'
run check raced old,new 0 1 2 "leanfran $version is already on pub.dev" \
    LEANFRAN_PUB_PUBLISH_CMD="$work/publish $work/raced.runs 3"
run check failed old 1 1 2 'the command failed' LEANFRAN_PUB_PUBLISH_CMD="$work/publish $work/failed.runs 3"
run check unreachable old 1 0 0 'could not reach' LEANFRAN_PUB_API_URL=http://127.0.0.1:1
run check tag old 1 0 0 'pubspec.yaml does not have the version of v0.0.1' TAG=v0.0.1
run check no-tag old 1 0 0 'TAG must be vX.Y.Z' TAG=
run check identity old 1 0 1 'no OIDC identity' LEANFRAN_PUB_PUBLISH_CMD=
identity=(LEANFRAN_PUB_PUBLISH_CMD= "PATH=$work/bin:$PATH" "OLD_HOME=$HOME"
    "ACTIONS_ID_TOKEN_REQUEST_URL=http://127.0.0.1:$port/identity?api-version=2.0")
run check token old,new 0 1 2 "leanfran $version is on pub.dev" "${identity[@]}" "RUNS=$work/token.runs" \
    ACTIONS_ID_TOKEN_REQUEST_TOKEN=request-secret
# On GitHub Actions, the output has the command that hides the token in the log.
run check masked old,new 0 1 2 "leanfran $version is on pub.dev" "${identity[@]}" "RUNS=$work/masked.runs" \
    ACTIONS_ID_TOKEN_REQUEST_TOKEN=request-secret GITHUB_ACTIONS=1
run check no-token old 1 0 1 'GitHub gave no OIDC token' "${identity[@]}" ACTIONS_ID_TOKEN_REQUEST_TOKEN=other-secret

# In place of gh: $GH_CASE is a directory with the answers. `dispatch` is the one to the dispatch, and `list` and `view`
# have a line for each lookup, of which the last one stays. The line `error` is a failure of the API.
mkdir "$work/gh-bin"
cat >"$work/gh-bin/gh" <<'SH'
#!/usr/bin/env bash
set -euo pipefail
answer() {
    local count line
    echo x >>"$GH_CASE/$1.calls"
    count=$(wc -l <"$GH_CASE/$1.calls")
    line=$(sed -n "${count}p" "$GH_CASE/$1")
    [[ -n $line ]] || line=$(tail -n 1 "$GH_CASE/$1")
    [[ $line != error ]] || { echo 'HTTP 502' >&2; exit 1; }
    printf '%s\n' "$line"
}
list='run list -R owner/name --workflow publish-dart.yml --event workflow_dispatch --limit'
case "$*" in
    "$list 1 --json databaseId,headBranch,headSha") echo '[{"databaseId":10,"headBranch":"v0.0.1","headSha":"old"}]' ;;
    "$list 20 --json databaseId,headBranch,headSha") answer list ;;
    "api -X POST repos/owner/name/actions/workflows/publish-dart.yml/dispatches -H X-GitHub-Api-Version: 2026-03-10 -f ref=refs/tags/$TAG -F return_run_details=true")
        cat "$GH_CASE/dispatch"
        ;;
    'run view 12 -R owner/name --json status,conclusion') answer view ;;
    *)
        echo "unexpected call: gh $*" >&2
        exit 2
        ;;
esac
SH
chmod +x "$work/gh-bin/gh"
sha=$(git -C "$root" rev-parse HEAD)
# dispatch <case> <status> <text> <lookups of the run> <lookups of its result> <answer to the dispatch> <list> <view>
dispatch() {
    local name=dispatch-$1 expected=$2 text=$3 lists=$4 views=$5 status=0 kind count found
    mkdir "$work/$name"
    printf '%s' "$6" >"$work/$name/dispatch"
    printf '%s\n' "$7" >"$work/$name/list"
    printf '%s\n' "$8" >"$work/$name/view"
    (cd "$root" && env "PATH=$work/gh-bin:$PATH" GH_CASE="$work/$name" TAG="v$version" GITHUB_REPOSITORY=owner/name \
        LEANFRAN_PUB_DISPATCH_TRIES=3 LEANFRAN_PUB_DISPATCH_INTERVAL=0 LEANFRAN_PUB_WATCH_TRIES=4 \
        LEANFRAN_PUB_WATCH_INTERVAL=0 maint/Dart/dispatch-publish.sh) >"$work/$name.out" 2>&1 || status=$?
    [[ $status == "$expected" ]] || fail "$name" "expected status $expected, found $status"
    grep -Fq -- "$text" "$work/$name.out" || fail "$name" "expected '$text'"
    for kind in "list $lists" "view $views"; do
        read -r kind count <<<"$kind"
        found=0
        if [[ -e $work/$name/$kind.calls ]]; then found=$(wc -l <"$work/$name/$kind.calls"); fi
        [[ $found -eq $count ]] || fail "$name" "expected $count calls of gh run $kind, found $found"
    done
}
details='{"workflow_run_id":12,"run_url":"https://api.github.com/repos/owner/name/actions/runs/12"}'
success='{"status":"completed","conclusion":"success"}'
waiting='{"status":"in_progress","conclusion":""}'
# Runs of an earlier release, of another tag and of another commit, which are not the new one.
others="{\"databaseId\":9,\"headBranch\":\"v$version\",\"headSha\":\"$sha\"}"
others+=",{\"databaseId\":11,\"headBranch\":\"v0.0.1\",\"headSha\":\"$sha\"}"
others+=",{\"databaseId\":13,\"headBranch\":\"v$version\",\"headSha\":\"other\"}"
own="{\"databaseId\":12,\"headBranch\":\"v$version\",\"headSha\":\"$sha\"}"
run dispatch direct 0 'run 12 succeeded' 0 2 "$details" '[]' "$waiting"$'\n'"$success"
run dispatch fallback 0 'run 12 succeeded' 3 1 '' "[$others]"$'\n'error$'\n'"[$others,$own]" "$success"
run dispatch detached 0 'run 12 succeeded' 1 1 '{}' "[$others,${own/\"v$version\"/null}]" "$success"
run dispatch missing 1 "no run of publish-dart.yml for v$version appeared" 3 0 '' "[$others]" "$success"
run dispatch failure 1 "run 12 ended with the conclusion 'failure'" 0 2 "$details" '[]' \
    "$waiting"$'\n''{"status":"completed","conclusion":"failure"}'
run dispatch transient 0 'run 12 succeeded' 0 4 "$details" '[]' "error"$'\n'"$waiting"$'\n'"error"$'\n'"$success"
run dispatch endless 1 'run 12 did not end after 4 lookups' 0 4 "$details" '[]' "$waiting"

status=0
for pid in "${pids[@]}"; do wait "$pid" || status=1; done
[[ $status == 0 ]] || exit 1
[[ $(grep -c '^::add-mask::identity-secret$' "$work/masked.out") == 1 ]] || fail masked 'expected one command that hides the token'
sed -i.bak '/^::add-mask::identity-secret$/d' "$work/masked.out"
if grep -q secret "$work"/*.out; then fail token 'the output has a token'; fi
echo "test-publish-script.sh: ${#pids[@]} cases passed"
