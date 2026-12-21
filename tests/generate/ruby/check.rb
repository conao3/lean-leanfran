# frozen_string_literal: true

require_relative 'contract'

def invalid(path)
  yield
  raise "accepted invalid input at #{path}"
rescue Leanfran::ValidationError => e
  raise unless e.path == path
end

api = Compare
some = Leanfran::Option::Some
none = Leanfran::Option::NONE
unit = Leanfran::UNIT
huge = 10**400
row = api::Row.new(label: "🍎\0", active: true, count: huge, delta: -huge)
raise unless api.record(row) == api::Row.from_json(row.to_json)
choice = api::Choice::Row.new(value: row)
raise unless api.variant(choice) == api::Choice.from_json(choice.to_json)
raise unless api.variant(api::Choice::Empty.new) == api::Choice::Empty.new
raise unless api.containers([[none, some.new(255)]]) == [[none, some.new(255)]]
invalid('$.x[0][0].value') { api.containers([[some.new(256)]]) }
invalid('$.x') { api.finite(256) }
raise unless api.finite(255) == 255
raise unless api.widths(255, -128, 2**64 - 1, -2**63) == [255, [-128, [2**64 - 1, -2**63]]]
raise unless api.alias_result(3) == some.new(some.new(3))
raise unless api.optional_unit(some.new(unit)) == some.new(unit)
raise unless api.optional_unit(none) == none
[none, some.new(none), some.new(some.new(0))].zip(['{}', '{"value":{}}', '{"value":{"value":0}}']).each do |x, json|
  patch = api::Patch.new(value: x)
  raise unless api.nested(x) == x && api.patch_value(patch) == patch
  raise unless patch.to_json == %({"value":#{json}}) && api::Patch.from_json(patch.to_json) == patch
end
invalid('$.value') { api::Patch.from_json('{}') }
invalid('$.value') { api::Patch.from_json('{"value":null}') }
invalid('$.x') { api.refined(5) }
raise unless api.refined(4) == 4
ticket = api::Ticket.new(count: 2, label: 'é猫🌱')
raise unless api.checked(ticket) == api::Ticket.from_json(ticket.to_json)
invalid('$.allowed') { api::Ticket.from_json('{"count":4,"label":"ok"}') }
invalid('$.short') { api::Ticket.new(count: 2, label: 'abcd') }
invalid('$.count') { api::Ticket.from_json('{"count":1,"co\u0075nt":2,"label":""}') }
invalid('$.label') { api::Ticket.from_json('{"count":1,"label":"\ud800"}') }
invalid('$.count') { api::Ticket.from_json('{"count":1e0,"label":""}') }
invalid('$.extra') { api::Ticket.from_json('{"count":1,"label":"","extra":0}') }
bytes = Leanfran::Bytes.new("\0\xff")
raise unless api.binary(bytes) == bytes && api.basic(huge) == huge
puts api::Ticket.json_schema
