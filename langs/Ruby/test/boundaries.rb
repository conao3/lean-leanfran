# frozen_string_literal: true

require_relative '../test-out/boundaries'

raise if $LOADED_FEATURES.any? { |path| path.match?(%r{/(prism|minitest|cli|base64|json/ext)\b}) }

def reject
  yield
  raise 'expected a validation failure'
rescue Leanfran::ValidationError => e
  raise unless e.path.start_with?('$')
end

def io_failure(message)
  yield
  raise 'expected an IO error'
rescue Leanfran::IOError => e
  raise unless e.message.include?(message)
end

api = Boundary
bytes = Leanfran::Bytes
some = Leanfran::Option::Some
none = Leanfran::Option::NONE
raise unless some.new(Leanfran::UNIT).to_json == '{"value":null}'
raise unless some.new(none).to_json == '{"value":{}}'

source = +"\xff"
data = bytes.new(source)
source.clear
data.to_s.clear
raise unless data.to_base64 == '/w==' && api.append(data).to_s == "\xff\xff".b
raise unless api.refined(data) == data

reject { api.refined(api.append(data)) }
%w[/w /x== AP9= _w==].each { |s| reject { bytes.from_base64(s) } }
raise unless api.bump(9) == 10 && api.effect(1) == 1 && api.infallible(2) == 2

start = api.clock
raise unless start <= api.clock && api.env('PATH').value == ENV.fetch('PATH')

io_failure('oops') { api.fail_with('oops') }
io_failure('no such file') { api.read_bytes('test-out/no-such-file') }
path = 'test-out/example'
api.write_bytes(path, data)
raise unless api.read_bytes(path) == data

api.write_text(path, "hello 🌱\n")
raise unless api.read_text(path) == "hello 🌱\n"

rt = Leanfran::RT
handle = rt::Handle.new(File.open(path))
rt.inc(handle)
rt.dec(handle)
raise if handle.file.closed?

rt.dec(handle)
raise unless handle.file.closed?

reserved = api::Reserved.new(hash2: 1, class2: 2, to_h2: 3, deconstruct_keys2: 4)
raise unless reserved.to_json == '{"hash":1,"class":2,"to_h":3,"deconstruct_keys":4}'
raise unless { reserved => 1 }[api::Reserved.from_json(reserved.to_json)] == 1
raise unless reserved.deconstruct == [1, 2, 3, 4] && reserved.deconstruct_keys(nil) == reserved.to_h

mixed = api::Mixed.new(obj: 123, size: 10, idx: -3, f: Float::INFINITY, f32: 1.2, flag: false, cp: '🌱', signed: -4)
raise unless api.echo(mixed) == mixed && api.project(mixed) == [10, [-3, ['🌱', false]]]

leaf = api::Tree::Leaf.new(data: data)
children = [leaf]
branch = api::Tree::Branch.new(children: children)
children.clear
raise unless branch.children == [leaf] && branch.children.frozen?

packet = api::Packet.new(data: data, tree: branch, color: api::Color::Red.new,
                         nested: [none, some.new(none), some.new(some.new(data))], unit: some.new(Leanfran::UNIT),
                         pair: [data, Leanfran::Except::Err.new(data)], small: api::Small.new(value: 2))
raise unless api.packet(packet) == [packet] && packet.to_json.include?('"unit":{"value":null}')

reject { api::Small.new(value: 3) }
limits = api::Limits.new(json_schema2: 3, to_json2: '猫', from_json2: [2], xs: [false], big: 2**64,
                         inline_value: some.new(3))
widths = api::Widths.new(u8: 255, u16: 0, u32: 0, u64: (2**64) - 1, i8: -128, i16: -1, i32: 0, i64: -2**63,
                         signed: -123, bound: 3)
grove = api::Grove::ToJson.new(from_json2: api::Forest::Empty.new)
forest = api::Forest::More.new(json_schema2: grove)
[packet, mixed, limits, widths, leaf, branch, packet.color, forest, grove].each do |value|
  klass = value.class
  raise unless klass.from_json(value.to_json) == value

  %w[draft-2020-12 draft-07 openapi-3.0].each do |target|
    puts [klass.name.split('::').last, target, klass.json_schema(target), value.to_json].join("\t")
  end
end
