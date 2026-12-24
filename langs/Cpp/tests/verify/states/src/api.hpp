#ifndef API_HPP
#define API_HPP

#include <cstdint>
#include <leanfran/embed.hpp>

namespace calc {

enum class Mode : std::uint8_t { off = 0, on = 1 };

inline constexpr std::int32_t limit = 40;

// Both sources include this function.
LEANFRAN_MODEL("spec=calc", "refines=same")
inline std::int32_t shared(std::int32_t x) noexcept { return x; }

// calc.cpp defines this function, and other.cpp calls it.
LEANFRAN_MODEL("spec=calc", "refines=same")
std::int32_t declared(std::int32_t x) noexcept;

} // namespace calc

#endif
