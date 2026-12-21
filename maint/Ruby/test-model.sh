#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export LEANFRAN_RUBY_LIB="$root/langs/Ruby/lib"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
echo '[embed.ruby]' >leanfran.toml
cat >calc.rb <<'RUBY'
require 'leanfran'
module Calc
  extend ::Leanfran::Verify
  Facts = Leanfran.lean('facts', <<~'LEAN')
    def quotient (x y : Int) := x / y
    def narrowInt (x : Int) := x
    def narrow (x : Int8) := x
    def letter (s : String) (_i : Int) := s
    def item (_xs : Array Int) (i : Int) := i
  LEAN
  def self.total(x)
    sum = 0
    while x > 0
      sum = sum + x
      x = x - 1
    end
    sum
  end
  model :total, refines: "narrowInt", params: { x: :int }, returns: :int
  def self.divide(x, y) = x / y
  def self.remain(x, y) = x % y
  def self.narrow(x) = x * 2 - x
  def self.letter(s, i) = s[i]
  def self.item(xs, i) = xs[i]
  model :divide, refines: "quotient", params: { x: :int, y: :int }, returns: :int
  model :remain, refines: "quotient", params: { x: :int, y: :int }, returns: :int
  model :narrow, refines: "narrow", params: { x: :int8 }, returns: :int8
  model :letter, refines: "letter", params: { s: :string, i: :int }, returns: :string
  model :item, refines: "item", params: { xs: [:array, :int], i: :int }, returns: :int
end
[-7, 0, 7, 2**80].product([-3, 0, 3]).each do |x, y|
  [:divide, :remain].each do |op|
    puts(y.zero? ? 'error' : Calc.public_send(op, x, y))
  end
end
puts Calc.total(12)
puts Calc.narrow(127)
(-4..3).each do |i|
  puts Calc.letter('a😀é', i) || 'error'
  puts Calc.item([7,8,9], i) || 'error'
end
RUBY
cat >Oracle.lean <<'LEAN'
import LeanRubyModels
open LeanRubyModel.Calc

def report [ToString α] (value : Ruby.M α) : IO Unit :=
  match value with
  | .ok x => IO.println x
  | .error _ => IO.println "error"

def main : IO Unit := do
  for x in [-7, 0, 7, (2 : Int)^80] do
    for y in [-3, 0, 3] do
      report (divide x y)
      report (remain x y)
  report (LeanRubyModel.Calc.total 12)
  report (LeanRubyModel.Calc.narrow 127)
  for i in [-4,-3,-2,-1,0,1,2,3] do
    report (LeanRubyModel.Calc.letter "a😀é" i)
    report (LeanRubyModel.Calc.item #[7,8,9] i)
LEAN
"$root/.lake/build/bin/leanfran" --lang ruby check
ruby -I "$LEANFRAN_RUBY_LIB" calc.rb >ruby.out
lake -d .leanfran/ruby/workspace env lean --run "$work/Oracle.lean" >lean.out || { cat lean.out; exit 1; }
diff -u ruby.out lean.out
