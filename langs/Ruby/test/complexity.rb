# frozen_string_literal: true

require_relative 'helper'

# Count copies instead of comparing wall times. A shared buffer needs one
# copy on the first write, then every subsequent push must reuse it.
module CountCopies
  def writable(obj)
    value = super
    @copies = (@copies || 0) + 1 unless value.equal?(obj)
    value
  end

  def copies = @copies || 0
end
RT.singleton_class.prepend(CountCopies)

n = 100_000
{ grow: RT.lean_mk_empty_array, repeatChar: RT.string('') }.each do |name, input|
  before = RT.copies
  raise unless invoke(name, n, input).equal?(input) && RT.copies == before

  copy = invoke(name, n, RT.inc(input))
  raise unless RT.copies == before + 1 && !copy.equal?(input)

  sizes = [input, copy].map { |x| x.is_a?(RT::Buffer) ? x.data.length : x.fields.size }
  raise unless sizes == [n, n * 2]
end

child = RT.string('child')
array = RT.lean_array_push(RT.lean_mk_empty_array, child)
ctor = RT::Ctor.new(0, [array])
RT.persistent(ctor)
raise unless child.rc.zero? && array.rc.zero?
raise if RT.lean_string_push(child, 33).equal?(child)
raise if RT.reuse(RT.reset(ctor, 1), 1, []).equal?(ctor)

obj = RT::Ctor.new(0, [RT.string('x')])
raise unless RT.reuse(RT.reset(obj, 1), 1, [2]).equal?(obj) && obj.fields == [2]
