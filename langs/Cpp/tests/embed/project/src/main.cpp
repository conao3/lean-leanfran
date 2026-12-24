#include "shapes.hpp"

#include <boxArea.hpp>
#include <scale.hpp>

#include <iostream>

int main() {
    // The three blocks share one type.
    const demo::lean::shapes::Point point{2, 3};
    const auto norm =
        demo::lean::shapes::norm(demo::lean::scale::scaled(2, point));
    const auto area = demo::lean::boxArea::doubled(point);
    std::cout << norm.to_string() << ' ' << area.to_string() << ' ';
    std::cout << demo::lean::boxArea::label() << '\n';
}
