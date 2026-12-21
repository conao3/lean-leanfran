# frozen_string_literal: true

require_relative 'helper'

[-17, 17, -(2**64) - 1, (2**64) + 1].each do |x|
  [-5, 0, 5].each do |y|
    puts %i[trunc rem euclid modulus].map { |op| invoke(op, x, y) }.join(' ')
  end
  puts invoke(:signed, x)
  puts invoke(:unsigned, x.abs)
end
puts invoke(:rounded, 16_777_216.0, 1.0)
puts invoke(:literal).data
['', '12345678', '雪🍎', 'a long string 日本'].each { |s| puts invoke(:hashText, RT.string(s)) }
puts invoke(:base, 9)
[0, 1].each do |x|
  result = invoke(:effect, x)
  puts "#{result.tag} #{result.fields.first}"
end
puts "##{invoke(:grow, 5, RT.lean_mk_empty_array).fields.inspect}"
puts invoke(:repeatChar, 5, RT.string('')).data
list = invoke(:buildList, 5, 0)
items = []
while list.is_a?(RT::Ctor)
  items << list.fields.first
  list = list.fields.last
end
p items

raise unless RT.unwrap(invoke(:effect, 1)) == 2

begin
  RT.unwrap(invoke(:effect, 0)) { |error| "failure #{error}" }
  raise 'missing exception'
rescue IOError => e
  raise unless e.message == 'failure 42'
end

text = RT.string('a雪🍎')
raise unless RT.lean_string_utf8_next(text, 1) == 4 && RT.lean_string_utf8_prev(text, 8) == 4
raise unless RT.lean_string_utf8_get(text, 4) == '🍎'.ord
raise unless RT.lean_string_utf8_extract(text, 1, 4).data == '雪'
raise unless RT.lean_string_length(text) == 3 && RT.lean_string_utf8_byte_size(text) == 8

bytes = RT.lean_byte_array_push(RT.lean_mk_empty_byte_array(0), 255)
raise unless bytes.data.encoding == Encoding::BINARY && bytes.data.bytes == [255]

puts invoke(:joined, 0)
puts invoke(:joined, 10)
list = invoke(:reverse, invoke(:buildList, 5, 0), 0)
items = []
while list.is_a?(RT::Ctor)
  items << list.fields.first
  list = list.fields.last
end
p items
Vectors.hello(Vectors.file_round_trip('test-out/ruby.txt', 'hello 🌱'))
puts Vectors.ref_round_trip(41)
