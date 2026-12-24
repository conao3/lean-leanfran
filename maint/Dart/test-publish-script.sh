#!/usr/bin/env bash
# Run publish.sh with a local server in place of pub.dev and a command that publishes nothing.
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
    env -u ACTIONS_ID_TOKEN_REQUEST_URL -u ACTIONS_ID_TOKEN_REQUEST_TOKEN TAG="v$version" LEANFRAN_PUB_API_URL="$url" \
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
run check failed old 1 1 1 'the command failed' LEANFRAN_PUB_PUBLISH_CMD="$work/publish $work/failed.runs 3"
run check unreachable old 1 0 0 'could not reach' LEANFRAN_PUB_API_URL=http://127.0.0.1:1
run check tag old 1 0 0 'pubspec.yaml does not have the version of v0.0.1' TAG=v0.0.1
run check no-tag old 1 0 0 'TAG must be vX.Y.Z' TAG=
run check identity old 1 0 1 'no OIDC identity' LEANFRAN_PUB_PUBLISH_CMD=
identity=(LEANFRAN_PUB_PUBLISH_CMD= "PATH=$work/bin:$PATH" "OLD_HOME=$HOME"
    "ACTIONS_ID_TOKEN_REQUEST_URL=http://127.0.0.1:$port/identity?api-version=2.0")
run check token old,new 0 1 2 "leanfran $version is on pub.dev" "${identity[@]}" "RUNS=$work/token.runs" \
    ACTIONS_ID_TOKEN_REQUEST_TOKEN=request-secret
run check no-token old 1 0 1 'GitHub gave no OIDC token' "${identity[@]}" ACTIONS_ID_TOKEN_REQUEST_TOKEN=other-secret
status=0
for pid in "${pids[@]}"; do wait "$pid" || status=1; done
[[ $status == 0 ]] || exit 1
if grep -q secret "$work"/*.out; then fail token 'the output has a token'; fi
echo "test-publish-script.sh: ${#pids[@]} cases passed"
