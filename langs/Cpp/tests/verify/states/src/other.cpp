#include "api.hpp"

#include <calc.hpp>

LEANFRAN_BLOCK(calc, R"lean(
def same (x : Int32) : Int32 := x

def again (x r : Int32) : Bool := x == r

def small (x : Int32) : Bool := x < 100

def top : Int32 := 40

def flag (x : Bool) : UInt8 := if x then 1 else 0
)lean");

namespace calc {

LEANFRAN_MODEL("refines=same")
std::int32_t elsewhere(std::int32_t x) noexcept { return declared(x); }

} // namespace calc
