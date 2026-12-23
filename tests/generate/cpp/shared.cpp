#include "external/choice.hpp"
#include "generated/area.hpp"
#include "generated/choice.hpp"
#include "generated/nested.hpp"
#include "generated/report.hpp"
#include "generated/same.hpp"

#include <cstdio>
#include <cstdlib>

static void check(bool condition, const char *message) {
    if (!condition) {
        std::fprintf(stderr, "failed: %s\n", message);
        std::exit(1);
    }
}

int main() {
    using namespace generated;
    const shapes::Point point{1, 2};
    const area::Rect rect = area::place(shapes::AreaSeed{point});
    const report::Line line{"sample", point, rect};
    check(report::Line::from_json(line.to_json()) == line, "JSON");
    check(report::total({line, line}) == 24 && area::area(rect) == 12, "area");
    check(report::status(area::packet(shapes::Status::ready)) ==
              shapes::Status::ready,
          "status");
    check(report::boolean(report::ShapesPacketBool{true}), "packet");
    const external::choice::Flag flag{true};
    const choice::Flag local{false};
    check(report::external_flag(flag) == flag &&
              area::main_flag(local) == local,
          "flags");
    check(report::setting(external::settings::Level{2}).value == 2, "settings");
    check(report::grams(area::weigh(1)) == 1, "weights");
    check(area::shape_count(shapes::Shapes{1}) == 1 &&
              area::count(shapes::Counter{1}).value == 2,
          "counters");
    check(nested::into(external::deep::Point{1}) == external::inner::Point{2},
          "into");
    check(nested::out(external::inner::Point{1}) == external::deep::Point{2},
          "out");
    check(same::twice(0) == 2, "same");
}
