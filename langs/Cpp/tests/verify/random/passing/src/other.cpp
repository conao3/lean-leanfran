#include "api.hpp"

namespace api {

enum class Hidden : std::uint16_t { none, some };

// No header declares this function and its enumeration.
LEANFRAN_MODEL("spec=pass", "refines=natural16")
Hidden undeclared(Hidden x) noexcept { return x; }

inline namespace v1 {
LEANFRAN_MODEL("spec=pass", "refines=same32")
std::int32_t versioned(std::int32_t x) noexcept { return in_header(x); }
} // namespace v1

} // namespace api
