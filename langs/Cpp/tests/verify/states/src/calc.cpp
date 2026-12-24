#include "api.hpp"

#include <calc_block.hpp>

LEANFRAN_BLOCK(calc_block, R"lean(
def unrelated (x : Int32) : Int32 := x
)lean");

namespace calc {

std::int32_t declared(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t proved(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t sorried(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t assumed(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same", "ensures=again:again")
std::int32_t missing(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t mismatch(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t failed(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t unextracted(std::int32_t x) noexcept { return *&x; }

LEANFRAN_MODEL("spec=calc", "refines=top")
std::int32_t capped() noexcept { return limit; }

LEANFRAN_MODEL("spec=calc", "refines=flag")
Mode mode(bool x) noexcept { return x ? Mode::on : Mode::off; }

LEANFRAN_MODEL("spec=calc", "refines=same", "requires=small")
std::int32_t caller(std::int32_t x) { return proved(x) + 0; }

} // namespace calc
