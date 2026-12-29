#include "api.hpp"

#include <pass.hpp>

#include <optional>
#include <stdexcept>
#include <string>

LEANFRAN_BLOCK(pass, R"lean(
def present (x : Option Int32) : Bool := x.isSome
def extract (x : Option Int32) : Int32 := x.getD 0
def same8 (x : Int8) : Int8 := x
def same16 (x : Int16) : Int16 := x
def same32 (x : Int32) : Int32 := x
def same64 (x : Int64) : Int64 := x
def sameSize (x : ISize) : ISize := x
def natural8 (x : UInt8) : UInt8 := x
def natural16 (x : UInt16) : UInt16 := x
def natural32 (x : UInt32) : UInt32 := x
def natural64 (x : UInt64) : UInt64 := x
def naturalSize (x : USize) : USize := x
def both (x y : Bool) : Bool := x && y
def holds32 (x r : Int32) : Bool := x == r
def minus (x : Int8) : Int8 := -x
def side (x : Int8) : Int8 := x
def seven : Int32 := 7
def isSeven (r : Int32) : Bool := r == 7
def tenth (x _y : UInt8) : Bool := x % 10 == 0
def sum (x y : UInt8) : UInt8 := x + y
-- The numbers of this function are objects.
def scaled (x : Int32) : Int32 := (x.toInt * 1000000007 / 1000000007).toInt32
def text (x : Int32) : Bool := (toString x).length > 0
)lean");

namespace api {

Side turn(Side side) noexcept { return side; }

LEANFRAN_MODEL("refines=extract", "requires=present")
std::int32_t extract(std::optional<std::int32_t> x) { return *x; }

LEANFRAN_MODEL("refines=same8")
std::int8_t s8(std::int8_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=same16")
std::int16_t s16(std::int16_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=same32")
std::int32_t s32(std::int32_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=same64")
std::int64_t s64(std::int64_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=sameSize")
std::ptrdiff_t difference(std::ptrdiff_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=natural8")
std::uint8_t u8(std::uint8_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=natural16")
std::uint16_t u16(std::uint16_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=natural32")
std::uint32_t u32(std::uint32_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=natural64")
std::uint64_t u64(std::uint64_t x) noexcept { return x; }
LEANFRAN_MODEL("refines=naturalSize")
std::size_t size(std::size_t x) noexcept { return x; }
// An enumeration is a UInt64 or an Int64, also when it is a std::size_t.
enum class Slot : std::size_t { first, last = 9 };
LEANFRAN_MODEL("refines=natural64")
Slot slot(Slot x) noexcept { return x; }
enum class Step : std::ptrdiff_t { back = -1, on = 1 };
LEANFRAN_MODEL("refines=same64")
Step step(Step x) noexcept { return x; }

LEANFRAN_MODEL("refines=both")
bool both(bool x, bool y) noexcept { return x && y; }

LEANFRAN_MODEL("refines=seven", "ensures=seven:isSeven")
std::int32_t seven() { return 7; }

LEANFRAN_MODEL("refines=sum", "requires=tenth")
std::uint8_t sum(std::uint8_t x, std::uint8_t y) {
    // `requires` keeps other inputs from the function.
    if (x % 10 != 0) {
        throw std::runtime_error("requires");
    }
    return static_cast<std::uint8_t>(x + y);
}

LEANFRAN_MODEL("refines=scaled", "requires=text")
std::int32_t scaled(std::int32_t x) {
    const std::string copy = std::to_string(x) + std::string(64, ' ');
    return static_cast<std::int32_t>(std::stol(copy));
}

} // namespace api

namespace {

LEANFRAN_MODEL("refines=same32")
[[maybe_unused]] std::int32_t hidden(std::int32_t x) { return x; }

} // namespace

LEANFRAN_MODEL("refines=same32")
[[maybe_unused]] static std::int32_t internal(std::int32_t x) { return x; }
