#!/usr/bin/env bash
set -euo pipefail
cli=$(realpath "$1")
root=$(cd "$(dirname "$0")/../.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
unset RUBYLIB RUBYOPT BUNDLE_GEMFILE LEANFRAN_RUBY_LIB LEANFRAN_AUTO_SYNC
export GEM_HOME="$work/gems" GEM_PATH="$work/gems"
"$root/maint/Ruby/build-gem.sh" "$work"
gem install --local --no-document "$work"/leanfran-*.gem

# Start without generated code, the lock or the sample's build cache.
mkdir "$work/project"
cd "$work/project"
cp -R "$root"/langs/Ruby/samples/verified-clamp/{main.rb,leanfran.toml,lean} .
ruby -rleanfran -e 'abort unless Gem.loaded_specs.fetch("leanfran").base_dir == ENV.fetch("GEM_HOME")'
"$cli" --lang ruby sync
"$cli" --lang ruby check --require proved
"$cli" --lang ruby status
# The sample calls the generated function and runs ModelTester via Pricing.check_model.
ruby main.rb
echo "test-gem.sh: passed ($(ruby -v))"
