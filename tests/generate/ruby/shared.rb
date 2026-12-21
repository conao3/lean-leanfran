# frozen_string_literal: true

%w[choice settings deep inner].each { |name| require_relative "external/#{name}" }
require_relative 'generated/report'
require_relative 'generated/nested'
require_relative 'generated/same'

ext = Example::External
gen = Example::Generated
point = gen::Shapes::Point.new(x: 1, y: 2)
rect = gen::Area.place(gen::Shapes::AreaSeed.new(point: point))
line = gen::Report::Line.new(label: 'sample', origin: point, size: rect)
raise unless gen::Report::Line.from_json(line.to_json) == line
raise unless gen::Report.total([line, line]) == 24 && gen::Area.area(rect) == 12
ready = gen::Shapes::Status::Ready.new
raise unless gen::Report.status(gen::Area.packet(ready)) == ready
raise unless gen::Report.boolean(gen::Report::ShapesPacketBool.new(payload: true))
flag = ext::Choice::Flag.new(enabled: true)
local = gen::Choice::Flag.new(enabled: false)
raise unless gen::Report.external_flag(flag) == flag && gen::Area.main_flag(local) == local
raise unless gen::Report.setting(ext::Settings::Level.new(value: 2)).value == 2
raise unless gen::Report.grams(gen::Area.weigh(1)) == 1
raise unless gen::Area.shape_count(gen::Shapes::Shapes.new(count: 1)) == 1
raise unless gen::Area.count(gen::Shapes::Counter.new(value: 1)).value == 2
raise unless gen::Nested.into(ext::Deep::Point.new(x: 1)) == ext::Inner::Point.new(y: 2)
raise unless gen::Nested.out(ext::Inner::Point.new(y: 1)) == ext::Deep::Point.new(x: 2)
raise unless gen::Same.twice(0) == 2
