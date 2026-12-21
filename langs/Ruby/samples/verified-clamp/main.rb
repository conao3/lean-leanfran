# frozen_string_literal: true

require 'leanfran'

module Pricing
  extend ::Leanfran::Verify

  FACTS = ::Leanfran.lean('facts', <<~'LEAN')
    namespace facts
    @[noinline] def clamp (x lo hi : Int) : Int :=
      if x < lo then lo else if x > hi then hi else x
    def twice (x : Int) : Int := clamp x 0 100 + clamp x 0 100
    end facts
  LEAN

  def self.clamp(x, lo, hi)
    x < lo ? lo : (x > hi ? hi : x)
  end

  model :clamp, refines: 'facts.clamp', params: { x: :int, lo: :int, hi: :int }, returns: :int
end

if $PROGRAM_NAME == __FILE__
  raise unless Pricing::FACTS.facts_twice(120) == 200
  raise unless Pricing.check_model
end
