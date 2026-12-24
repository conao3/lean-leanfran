#include "clamp.hpp"

#include <facts.hpp>

LEANFRAN_BLOCK(facts, R"lean(
@[noinline] def clamp (x lo hi : Int32) : Int32 :=
  if x < lo then lo else if x > hi then hi else x

def percent (x : Int32) : Int32 := clamp x 0 100
)lean");

namespace pricing {

LEANFRAN_MODEL("refines=clamp")
std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

} // namespace pricing
