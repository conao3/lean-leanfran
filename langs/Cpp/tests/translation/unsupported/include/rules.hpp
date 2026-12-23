#ifndef UNSUPPORTED_RULES_HPP
#define UNSUPPORTED_RULES_HPP

#include "model.hpp"

#define TWICE(x) ((x) * 2)
#define NOTHING

namespace rules {

LEANFRAN_MODEL inline std::int32_t in_guard(std::int32_t a) { return a; }

#if __cplusplus >= 202002L
LEANFRAN_MODEL inline std::int32_t in_condition(std::int32_t a) { return a; }
constexpr std::int32_t conditional_constant = 1;
#else
LEANFRAN_MODEL inline std::int32_t in_inactive(std::int32_t a) { return a; }
#endif

#ifdef __clang__
std::int32_t other_for_gcc(std::int32_t a);
#else
std::int64_t other_for_gcc(std::int32_t a);
#endif

#if defined(__GNUC__) && !defined(__clang__)
std::int32_t hidden_overload(std::int64_t a);
#endif

} // namespace rules

#endif
