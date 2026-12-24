#!/usr/bin/env bash
# Check the files to publish with pub, and use them in a new project, without a network and without LEANFRAN_DART_CLI:
# test-publish.sh [<path to leanfran>]
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
leanfran=$(realpath "${1:-$root/.lake/build/bin/leanfran}")
version=$(sed -n 's/^version: //p' "$root/langs/Dart/pubspec.yaml")
work=$(realpath "$(mktemp -d)")
server=
trap '[[ -z $server ]] || kill "$server" 2>/dev/null || true; rm -rf "$work"' EXIT
export HOME=$work/home PUB_CACHE=$work/pub-cache XDG_CONFIG_HOME=$work/home/.config
export NO_PROXY=127.0.0.1 no_proxy=127.0.0.1
mkdir -p "$HOME" "$PUB_CACHE"
unset LEANFRAN_DART_CLI LEANFRAN_AUTO_SYNC LEANFRAN_CLI PUB_HOSTED_URL
cd "$work"
touch out err

fail() {
    printf 'test-publish.sh: %s\n' "$*" >&2
    cat "$work/out" "$work/err" >&2
    exit 1
}
# expect <status> <text of the outputs> <command>...
expect() {
    local expected=$1 text=$2 status=0
    shift 2
    "$@" >"$work/out" 2>"$work/err" || status=$?
    [[ $status == "$expected" ]] || fail "$*: expected status $expected, found $status"
    [[ -z $text ]] || cat "$work/out" "$work/err" | grep -Fq -- "$text" || fail "$*: expected '$text'"
}

"$root/maint/Dart/build-package.sh" "$work/package"
cp -R package copy

# pub asks the server for the published versions. This one has no package and ends by itself after two minutes.
cat >server.dart <<'DART'
import 'dart:async';
import 'dart:io';

Future<void> main(List<String> args) async {
  Timer(const Duration(minutes: 2), () => exit(1));
  final server = await HttpServer.bind(InternetAddress.loopbackIPv4, 0);
  File('${args[0]}.new')
    ..writeAsStringSync('${server.port}')
    ..renameSync(args[0]);
  await for (final request in server) {
    File(args[1]).writeAsStringSync('${request.method} ${request.uri.path}\n', mode: FileMode.append, flush: true);
    request.response
      ..statusCode = HttpStatus.notFound
      ..headers.contentType = ContentType('application', 'vnd.pub.v2+json')
      ..write('{"error":{"code":"NotFound","message":"no package"}}');
    await request.response.close();
  }
}
DART
dart server.dart "$work/port" "$work/requests" 2>server.log &
server=$!
for _ in {1..200}; do
    [[ ! -e port ]] || break
    kill -0 "$server" 2>/dev/null || fail "the server: $(<server.log)"
    sleep 0.1
done
[[ -e port ]] || fail 'the server did not start'
export PUB_HOSTED_URL=http://127.0.0.1:$(<port)
expect 0 'Package has 0 warnings.' env -C "$work/copy" dart --suppress-analytics pub publish --dry-run
for name in LICENSE README.md CHANGELOG.md pubspec.yaml leanfran.dart Dart.lean version.dart; do
    grep -Eq "(^|[ ─])$name( |\$)" out || fail "pub does not publish $name"
done
if grep -Eq '\.dart_tool|pubspec\.lock|test-out|samples|Makefile' out; then fail 'pub publishes a file that the package does not need'; fi
cat out
grep -Fxq 'GET /api/packages/leanfran' requests || fail "the requests of pub: $(cat requests 2>/dev/null)"
kill "$server"
wait "$server" 2>/dev/null || true
server=
unset PUB_HOSTED_URL
# pub wrote its files to this copy. The next one shows whether the project changes the package.
rm -r copy
cp -R package copy

mkdir -p app/lib app/bin moved
cat >app/leanfran.toml <<'TOML'
[embed.dart]
TOML
# depend <directory of the package>
depend() {
    printf 'name: app\npublish_to: none\nenvironment:\n  sdk: ^3.14.3\ndependencies:\n  leanfran:\n    path: %s\n' "$1" >app/pubspec.yaml
    expect 0 '' env -C "$work/app" dart --suppress-analytics pub get --offline --no-example
}
# block <limit>
block() {
    cat >app/lib/facts.dart <<DART
import 'package:leanfran/leanfran.dart';

const facts = LeanBlock('facts', r'''
def inside (n : Nat) : Bool := n ≤ $1
theorem lower : inside 0 = true := by decide
''');
DART
}
cat >app/bin/main.dart <<'DART'
import 'package:app/_lean/facts.dart';
import 'package:leanfran/leanfran.dart';

void main() {
  print('${Lean.version} ${Facts.inside(BigInt.from(20))} ${Facts.inside(BigInt.from(21))}');
}
DART
lean() { "$leanfran" --lang dart "$@" --dir "$work/app"; }

block 20
depend ../package
grep -Fq '"rootUri": "../../package"' app/.dart_tool/package_config.json || fail 'the project uses another package'
expect 0 '' lean sync
[[ -f app/lib/_lean/facts.dart ]] || fail 'sync wrote no generated code'
expect 0 '' lean check --require proved
expect 0 '' lean status --require proved
expect 0 'No issues found!' env -C "$work/app" dart --suppress-analytics analyze --fatal-infos

expect 0 "$version true false" env -C "$work/app" dart bin/main.dart
expect 0 '' env -C "$work/app" dart --suppress-analytics compile exe bin/main.dart -o "$work/moved/app.exe"
expect 0 "$version true false" env -C "$work/moved" ./app.exe

# The program rejects a block that changed after the last sync.
block 25
expect 255 "the Lean block facts is out of date; run 'leanfran --lang dart sync'" env -C "$work/app" dart bin/main.dart
expect 1 '' lean status
block 20

# A package of another release.
cp -R package old
sed -i.bak 's/^version: .*/version: 0.0.1/' old/pubspec.yaml
sed -i.bak "s/^\(const String leanfranVersion = '\)[^']*/\10.0.1/" old/lib/src/version.dart
rm old/pubspec.yaml.bak old/lib/src/version.dart.bak
depend ../old
for command in sync check status; do
    expect 255 "the Dart package leanfran 0.0.1 is installed, but this compiler is $version" lean "$command"
done
grep -Fq "dart pub add leanfran:$version" err || fail 'the message does not name the package of this release'

# The project did not change the package.
diff -r package copy || fail 'the package changed'
echo 'test-publish.sh: passed'
