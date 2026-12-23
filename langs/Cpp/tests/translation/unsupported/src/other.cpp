#include "model.hpp"

// GCC and Clang do not read this file together with rules.cpp.
std::int32_t rules_in_other_file(std::int32_t a);

namespace rules {
namespace nested {
std::int32_t in_guard(std::int32_t a);
}
std::int64_t use(std::int32_t a);
std::int32_t in_other_file(std::int32_t a);
} // namespace rules
