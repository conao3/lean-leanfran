#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
out=${1:-"$root/langs/Ruby"}
out=$(cd "$out" && pwd)
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
cp -R "$root"/langs/Ruby/{lib,README.md,leanfran.gemspec} "$root/LICENSE" "$stage/"
cd "$stage"
gem build --strict leanfran.gemspec
ruby -rrubygems/package -r./lib/leanfran/version - <<'RB'
package = Gem::Package.new("leanfran-#{Leanfran::VERSION}.gem")
spec = package.spec
abort 'unexpected runtime dependencies' unless spec.runtime_dependencies.empty?
abort 'MFA required' unless spec.metadata['rubygems_mfa_required'] == 'true'
%w[homepage_uri source_code_uri changelog_uri bug_tracker_uri].each do |key|
  abort "invalid #{key}" unless spec.metadata.fetch(key).start_with?('https://github.com/conao3/lean-leanfran/')
end
required = %w[LICENSE README.md lib/leanfran.rb lib/leanfran/lean/LeanRubyLib/Ruby.lean]
missing = required - package.contents
abort "missing files: #{missing.join(', ')}" unless missing.empty?
RB
mv leanfran-*.gem "$out/"
