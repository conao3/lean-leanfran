# The Dart part of maint/test-generate.sh, which sources it in the work directory of the fixture. It needs $root.
dart_home=$PWD/dart-home
mkdir -p "$dart_home" dart/.dart_tool
# The runtime comes from this repository, without a run of pub.
cat >dart/.dart_tool/package_config.json <<JSON
{"configVersion": 2, "packages": [
  {"name": "leanfran", "rootUri": "file://$root/langs/Dart", "packageUri": "lib/", "languageVersion": "3.14"}
]}
JSON

# dart_run <program> <libraries...>: reports an info of the analyzer as an error, and runs dart/<program>.dart with the
# assertions of the runtime.
dart_run() {
    local program=dart/$1.dart
    shift
    HOME=$dart_home dart --suppress-analytics analyze --fatal-infos "$program" "$@" >&2
    HOME=$dart_home dart --enable-asserts --packages=dart/.dart_tool/package_config.json "$program"
}
