#ifndef PRICING_CLAMP_HPP
#define PRICING_CLAMP_HPP

#include <cstdint>

namespace pricing {

std::int32_t clamp(std::int32_t x, std::int32_t lo, std::int32_t hi) noexcept;

} // namespace pricing

#endif
