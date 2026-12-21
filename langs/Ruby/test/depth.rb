# frozen_string_literal: true

require_relative 'helper'

n = 100_000
{ self: n, mutualCount: n * 5 / 2, chain: n * 3, cps: n }.each do |name, expected|
  raise name.to_s unless invoke(name, n) == expected
end

list = invoke(:buildList, n, 0)
last = list
last = last.fields[1] while last.fields[1].is_a?(RT::Ctor)
RT.dec(list)
raise unless last.rc.zero?

list = invoke(:buildList, n, 0)
RT.persistent(list)
while list != 0
  RT.inc(list)
  RT.dec(list)
  raise unless list.rc.zero? && RT.shared(list) == 1

  list = list.fields[1]
end

def bounce(n)
  return invoke(:cps, 1000) if n.zero?

  Fiber.yield
  RT::TailCall.new(method(:bounce), [n - 1])
end

threads = Array.new(4) do
  Thread.new do
    fibers = Array.new(3) { Fiber.new { RT.run(bounce(10)) } }
    10.times { fibers.each(&:resume) }
    fibers.each { |f| raise unless f.resume == 1000 }
  end
end
threads.each(&:value)

begin
  RT.run(RT::TailCall.new(-> { raise StopIteration }, []))
  raise 'lost StopIteration'
rescue StopIteration
  # Must propagate through the trampoline.
end
