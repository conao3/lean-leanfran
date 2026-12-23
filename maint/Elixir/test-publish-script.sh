#!/usr/bin/env bash
# Run publish.sh with a local server in place of hex.pm and a command that publishes nothing.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
version=$(sed -n 's/^  @version "\(.*\)"$/\1/p' "$root/langs/Elixir/mix.exs")
work=$(cd "$(mktemp -d)" && pwd -P)
server=
trap '[[ -z $server ]] || kill "$server"; rm -rf "$work"' EXIT

# The path has the answers: /<case>/<codes of the release>/<codes of the package>/packages/leanfran. Each request
# takes the next code, and the last one stays.
cat >"$work/server.py" <<'PY'
import collections, http.server, os, sys, threading

counts, lock = collections.Counter(), threading.Lock()


class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        _, case, release, package, path = self.path.split("/", 4)
        paths = {"packages/leanfran": package, "packages/leanfran/releases/" + sys.argv[2]: release}
        codes = paths.get(path, "400").split(",")
        with lock:
            code = codes[min(counts[case, path], len(codes) - 1)]
            counts[case, path] += 1
            with open(f"{sys.argv[1]}/{case}.requests", "a") as log:
                print(path, code, file=log)
        self.send_response(int(code))
        self.send_header("Content-Length", "0")
        self.end_headers()

    def log_message(self, *_):
        pass


httpd = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
with open(sys.argv[1] + "/port.new", "w") as file:
    file.write(str(httpd.server_port))
os.rename(sys.argv[1] + "/port.new", sys.argv[1] + "/port")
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
[[ -z ${HEX_OFFLINE:-} && -f mix.exs && -f LICENSE && -f hex_metadata.config ]]
echo "$HEX_API_URL" >>"$1"
exit "$2"
SH
chmod +x "$work/publish"

fail() {
    echo "test-publish-script.sh: $1: $2" >&2
    cat "$work/$1.out" >&2
    exit 1
}
# check <case> <release codes> <package codes> <status> <times that the command runs> <text> [variable=value]...
check() {
    local name=$1 url=http://127.0.0.1:$port/$1/$2/$3 expected=$4 runs=$5 text=$6 status=0 found=0
    shift 6
    mkdir "$work/$name"
    env -u HEX_API_KEY -u MIX_XDG HEX_OFFLINE=1 HEX_HOME="$work/$name" LEANFRAN_HEX_API_URL="$url" \
        LEANFRAN_HEX_PUBLISH_CMD="$work/publish $work/$name.runs 0" LEANFRAN_HEX_POLL_TRIES=3 \
        LEANFRAN_HEX_POLL_INTERVAL=0 "$@" "$root/maint/Elixir/publish.sh" >"$work/$name.out" 2>&1 || status=$?
    [[ $status == "$expected" ]] || fail "$name" "expected status $expected, found $status"
    grep -Fq -- "$text" "$work/$name.out" || fail "$name" "expected '$text'"
    if [[ -e $work/$name.runs ]]; then found=$(wc -l <"$work/$name.runs"); fi
    [[ $found == "$runs" ]] || fail "$name" "expected $runs publications, found $found"
}
# requests <case> <count>
requests() {
    local found=0
    if [[ -e $work/$1.requests ]]; then found=$(wc -l <"$work/$1.requests"); fi
    [[ $found == "$2" ]] || fail "$1" "expected $2 requests, found $found"
}

pids=()
run() {
    "$@" &
    pids+=($!)
}
run check published 200 200 0 0 "leanfran $version is already on hex.pm"
run check new 404,404,200 200 0 1 "leanfran $version is on hex.pm"
run check first 404 404 1 0 'publish the first release by hand'
run check staged 404 200 1 1 "does not have leanfran $version after 3 lookups"
run check release-error 500 200 1 0 'answered with HTTP 500'
run check limited 429 200 1 0 'answered with HTTP 429'
run check package-error 404 503 1 0 'answered with HTTP 503'
run check later-error 404,500 200 1 1 'answered with HTTP 500'
run check failed 404 200 1 1 'the command failed' LEANFRAN_HEX_PUBLISH_CMD="$work/publish $work/failed.runs 3"
run check unreachable 404 200 1 0 'could not reach' LEANFRAN_HEX_API_URL=http://127.0.0.1:1
run check key 404 200 1 0 'HEX_API_KEY is set' HEX_API_KEY=secret
mkdir "$work/login-home" "$work/other-home"
printf '{'"'"'$oauth_token'"'"',#{access_token => <<"secret">>}}.\n' >"$work/login-home/hex.config"
printf '{http_timeout,<<"5">>}.\n' >"$work/other-home/hex.config"
run check login 404 200 1 0 'has a credential' HEX_HOME="$work/login-home"
run check settings 200 200 0 0 'already on hex.pm' HEX_HOME="$work/other-home"
for pid in "${pids[@]}"; do wait "$pid"; done

requests published 1
requests new 4
requests staged 5
requests later-error 3
requests key 0
requests login 0
if grep -rq secret "$work"/*.out; then fail key 'the output has the credential'; fi
echo "test-publish-script.sh: ${#pids[@]} cases passed"
