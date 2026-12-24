#ifndef API_HPP
#define API_HPP

#include <cstddef>
#include <cstdint>
#include <leanfran/embed.hpp>

namespace api {

enum class Side : std::int8_t { left = -1, right = 1 };

// Both sources include these functions.
LEANFRAN_MODEL("spec=pass", "refines=same32", "ensures=same:holds32")
inline std::int32_t in_header(std::int32_t x) noexcept { return x; }

LEANFRAN_MODEL("spec=pass", "refines=minus")
constexpr std::int8_t opposite(std::int8_t x) {
    return x == -128 ? x : static_cast<std::int8_t>(0 - x);
}

LEANFRAN_MODEL("spec=pass", "refines=side")
Side turn(Side side) noexcept;

} // namespace api

#endif
