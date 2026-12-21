# frozen_string_literal: true

require 'leanfran'

json = Leanfran::RT::Json
raise unless json.parse('9' * 5000) == (10**5000) - 1
raise unless json.parse('"\ud83d\ude00"') == '😀'

['[1,]', '01', '1e999', 'NaN', 'Infinity', '"\ud800"', '"\udc00"', '"\x00"', '"\u000z"',
 '{"x":true,"\u0078":null}', '[' * 300, "\"\xff\""].each do |input|
  json.parse(input)
  raise 'invalid JSON accepted'
rescue Leanfran::ValidationError => e
  raise unless e.path.start_with?('$')
end

cycle = []
cycle << cycle
begin
  Leanfran::RT.normalize([:list, [:array, [:nat]]], cycle, '$')
  raise 'cycle accepted'
rescue Leanfran::ValidationError => e
  raise unless e.path == '$[0]' && !cycle.frozen?
end

begin
  Leanfran::RT::JsonSchema.new('unknown')
  raise 'unknown schema accepted'
rescue ArgumentError
  nil
end
