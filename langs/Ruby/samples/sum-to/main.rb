# frozen_string_literal: true

require_relative 'generated/sum_to'

value = Example::SumTo.sum_to(100_000)
raise unless value == 5_000_050_000

puts value
