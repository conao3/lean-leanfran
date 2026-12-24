#ifndef DEMO_SHAPES_HPP
#define DEMO_SHAPES_HPP

#include <shapes.hpp>

LEANFRAN_BLOCK(shapes, R"lean(
structure Point where
  x : Nat
  y : Nat

def norm (p : Point) : Nat := p.x + p.y
)lean");

#endif
