#include "leanfran/version.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

// Anchor symbol for the C++20 runtime library ABI version.
const char *abi1_version() noexcept { return kVersion; }

} // namespace rt
} // namespace abi1
} // namespace leanfran
