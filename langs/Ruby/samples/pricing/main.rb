# frozen_string_literal: true

require_relative 'generated/pricing'

item = Example::Pricing::LineItem.from_json('{"cents":125,"quantity":3}')
total = Example::Pricing.total([item, Example::Pricing::LineItem.new(cents: 100, quantity: 2)])
raise unless total == 575

puts "#{total} cents"
