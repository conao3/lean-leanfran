#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
mkdir -p lean/Proofs
echo '[embed.ruby]' >leanfran.toml
cat >calc.rb <<'RUBY'
raise "scan must not evaluate this file"
module Outer
  module Calc
    extend ::Leanfran::Verify
    Facts = Leanfran.lean('facts', <<~'LEAN')
      def same (x : Int) := x
      def allowed (x : Int) := x > 0 |> decide
      def correct (x r : Int) := x == r
    LEAN
    def self.identity(x) = x
    def self.helper(x) = identity(x)
    def self.guarded(x) = helper(x)
    def self.post(x) = x
    model :guarded, refines: "same", requires: "allowed", ensures: { result: "correct" }, params: { x: :int }, returns: :int
    model :post, ensures: { result: "correct" }, params: { x: :int }, returns: :int
  end
end
RUBY
cat >lean/Proofs/Calc.lean <<'LEAN'
import LeanRubyModels

namespace LeanRubyModel.Outer.Calc
theorem guarded.proof.refines : guarded.obligation.refines := by intro x _; rfl
theorem guarded.proof.result : guarded.obligation.result := by
  intro x _
  change (x == x) = true
  simp
theorem post.proof.result : post.obligation.result := by
  intro x
  change (x == x) = true
  simp
end LeanRubyModel.Outer.Calc
LEAN
cli=("$root/.lake/build/bin/leanfran" --lang ruby)
"${cli[@]}" check --require proved
! grep -q 'RT.bridge' _lean/facts.rb
sed -i 's/def self.identity(x) = x$/def self.identity(x) = x + 1/' calc.rb
if "${cli[@]}" status >rows; then exit 1; fi
grep -Fx 'Outer::Calc.guarded [refines]: stale' rows
grep -Fx 'Outer::Calc.post [result]: proved' rows

# Hash and part ownership are stable across roots and sensitive to contract order.
ruby -I "$LEANFRAN_RUBY_LIB" -rleanfran/cli -rleanfran/cli/translate <<'RUBY'
def read_models(source)
  File.write('calc.rb', source)
  input = { 'root' => Dir.pwd, 'blocks' => {} }
  translation = Leanfran::CLI::Translate.new(input).run
  owner = translation[:modules].first[:parts].find { |p| p[:text].start_with?('def LeanRubyModel.Outer.Calc.identity ') }
  raise unless owner[:functions] == %w[Outer::Calc.guarded Outer::Calc.post]
  Leanfran::CLI::Scan.new(input).run[:functions].map { |f| f[:hash] }
end
text = File.read('calc.rb').sub('post(x) = x', 'post(x) = helper(x)')
a = 'first: "correct", second: "correct"'
b = 'second: "correct", first: "correct"'
original = read_models(text.sub('result: "correct"', a))
changed = read_models(text.sub('result: "correct"', b))
raise unless original.first != changed.first && original.last == changed.last
raise if original == read_models(text.sub('result: "correct"', a).sub('x == r', 'r == x'))
RUBY
