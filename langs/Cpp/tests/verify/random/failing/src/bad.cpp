#include <bad.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>

LEANFRAN_BLOCK(bad, R"lean(
def same (x : Int32) : Int32 := x
def succ (x : Int32) : Int32 := x + 1
def sum (x y : Int32) : Int32 := x + y
def never (_x : Int32) : Bool := false
def small (x r : Int32) : Bool := x ≤ 1000 || r < 0
def label (x : Int32) : String := toString x
def wide (x : Int32) : Int64 := x.toInt64
def wide64 (x : UInt64) : UInt64 := x
def wideSize (x : USize) : USize := x
def fromSize (x : USize) : UInt64 := x.toUInt64
def signed64 (x : Int64) : Int64 := x
def small64 (_x : USize) (_r : UInt64) : Bool := true
def quarter (x : Int32) : Int32 := if x % 4 == 0 then panic! "a multiple" else x
)lean");

namespace bad {

LEANFRAN_MODEL("refines=sum")
std::int32_t shrinks(std::int32_t x, std::int32_t y) noexcept {
    const auto sum =
        static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(y);
    return static_cast<std::int32_t>(x > 1234 && y < -77 ? sum + 1 : sum);
}

LEANFRAN_MODEL("refines=succ")
std::int32_t overflows(std::int32_t x) noexcept { return x + 1; }

LEANFRAN_MODEL("refines=same")
std::int32_t aborts(std::int32_t x) {
    if (x > 50) {
        std::abort();
    }
    return x;
}

LEANFRAN_MODEL("refines=same")
std::int32_t exits(std::int32_t x) {
    if (x < -9) {
        std::exit(3);
    }
    return x;
}

LEANFRAN_MODEL("refines=same")
std::int32_t noexcept_throws(std::int32_t x) noexcept {
    if (x == 2) {
        throw std::runtime_error("inside");
    }
    return x;
}

LEANFRAN_MODEL("refines=same")
std::int32_t loops(std::int32_t x) {
    volatile std::int32_t zero = x;
    while (zero == 0) {
    }
    return x;
}

LEANFRAN_MODEL("refines=same", "requires=never")
std::int32_t rejected(std::int32_t x) { return x; }

LEANFRAN_MODEL("ensures=small:small", "refines=same")
std::int32_t ensured(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=label")
std::int32_t other_result(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=wide")
std::int32_t narrow_result(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=nothing")
std::int32_t unknown_spec(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=sum")
std::int32_t arguments(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=quarter")
std::int32_t panics(std::int32_t x) { return x; }

LEANFRAN_MODEL("refines=same")
std::int32_t pointer(std::int32_t *x) { return *x; }

// USize and UInt64 are different types also where std::size_t is
// std::uint64_t, as on Linux.
LEANFRAN_MODEL("refines=wide64")
std::size_t size_argument(std::size_t x) { return x; }

LEANFRAN_MODEL("refines=wideSize")
std::uint64_t size_expected(std::uint64_t x) { return x; }

LEANFRAN_MODEL("refines=fromSize")
std::size_t size_result(std::size_t x) { return x; }

LEANFRAN_MODEL("refines=signed64")
std::ptrdiff_t difference(std::ptrdiff_t x) { return x; }

LEANFRAN_MODEL("ensures=small:small64")
std::size_t size_ensured(std::size_t x) { return x; }

// The functions after the failures still run.
LEANFRAN_MODEL("refines=same")
std::int32_t zlast(std::int32_t x) { return x; }

} // namespace bad
