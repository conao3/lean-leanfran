#!/usr/bin/env bash
set -euo pipefail
cli=$(realpath "$1")
root=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
project="$work/a project"
lib="$work/gem lib"
mkdir -p "$project/sub" "$work/old/leanfran"
cp -R "$root/langs/Ruby/lib" "$lib"
cd "$work"
export LEANFRAN_RUBY_LIB="$lib"
unset LEANFRAN_AUTO_SYNC
touch "$project/Gemfile"
run() { "$cli" --lang ruby "$1" --dir "$project/sub"; }
fails() {
    local code=$1 pattern=$2 actual=0
    shift 2
    "$@" >out 2>err || actual=$?
    if [[ $actual != "$code" ]] || ! grep -Fq "$pattern" err; then
        cat out err >&2
        exit 1
    fi
}

# A caller can opt into Bundler. Plain launches never execute the Gemfile.
(cd "$project" && bundle exec "$cli" --lang ruby status)
echo 'raise "unexpected Bundler invocation"' >"$project/Gemfile"
LEANFRAN_RUBY_LIB='' RUBYOPT=--disable-gems fails 255 'gem install leanfran' run status
echo "module Leanfran; VERSION = '0.14.0'; end" >old/leanfran/version.rb
LEANFRAN_RUBY_LIB="$work/old" fails 255 '0.14.0 is installed' run status
cp "$lib/leanfran/version.rb" old/leanfran/
echo 'syntax error (' >old/leanfran/cli.rb
LEANFRAN_RUBY_LIB="$work/old" fails 255 'syntax error' run status
echo "require 'missing_leanfran_package'" >old/leanfran/cli.rb
LEANFRAN_RUBY_LIB="$work/old" fails 255 'missing_leanfran_package' run status

cat >"$project/sub/a.rb" <<'RB'
require 'leanfran'
Facts = Leanfran.lean('facts', <<~'LEAN')
  def twice (x : Nat) := x + x
LEAN
RB
cat >"$project/b.rb" <<'RB'
require 'leanfran'
Demo = Leanfran.lean('demo', <<~'LEAN')
  import LeanRubyEmbed.sub.facts
  def answer (x : Nat) := twice x
LEAN
raise unless Demo.answer(21) == 42
RB
fails 1 'Leanfran::StaleError' ruby -I "$lib" "$project/b.rb"
cat >"sync once" <<'BASH'
#!/usr/bin/env bash
set -eu
[[ $LEANFRAN_SYNC_MODELS == 0 && $1 == --lang && $2 == ruby && $3 == sync && $4 == --dir && $5 == "$PROJECT" ]]
echo sync >>"$PROJECT/log"
exec "$CLI" "$@"
BASH
chmod +x "sync once"
PROJECT="$project" CLI="$cli" LEANFRAN_AUTO_SYNC=1 LEANFRAN_CLI="$work/sync once" ruby -I "$lib" "$project/b.rb"
[[ $(cat "$project/log") == sync ]]
run status
mv "$project/sub/_lean/facts.rb" backup
fails 1 'LoadError' ruby -I "$lib" "$project/b.rb"
mv backup "$project/sub/_lean/facts.rb"
echo 'Leanfran.lean("dynamic", variable)' >"$project/invalid.rb"
fails 254 'invalid.rb:1:26: error:' run status
echo 'test-launch.sh: passed'
