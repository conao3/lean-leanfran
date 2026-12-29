# frozen_string_literal: true

require 'leanfran'

raise if Leanfran::Verify.check_model(String)

module Counter
  extend Leanfran::Verify

  model :one, params: {}, returns: :int, requires: 'accept', refines: 'one'
  def self.one = 1
end

rt = Leanfran::RT
rt.define_spec(Counter, 'one', -> { 1 }, [], [:int])
attempts = 0
accept = lambda do
  attempts += 1
  attempts == 1 || attempts > 201 ? 1 : 0
end
rt.define_spec(Counter, 'accept', accept, [], [:bool])
raise unless Counter.check_model(:one, runs: 2) && attempts == 202

attempts = 0
never = lambda do
  attempts += 1
  0
end
rt.define_spec(Counter, 'accept', never, [], [:bool])
raise if Counter.check_model(:one, runs: 2)
raise unless attempts == 201

rt.define_spec(Counter, 'accept', -> { 1 }, [], [:int])
raise if Counter.check_model(:one, runs: 1)
