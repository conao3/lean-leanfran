#ifndef LEANFRAN_CPP_VERSION_HPP
#define LEANFRAN_CPP_VERSION_HPP

#include <climits>
#include <cstddef>
#include <cstdint>
#include <limits>

#if !defined(__cplusplus) || __cplusplus < 202002L
#error "leanfran-cpp requires C++20 or later (-std=c++20)"
#endif

#if !defined(__cpp_exceptions) && !defined(__EXCEPTIONS)
#error                                                                         \
    "leanfran-cpp requires C++ exceptions; use leanfran --lang c for -fno-exceptions builds"
#endif

#ifdef __FAST_MATH__
#error "leanfran-cpp requires IEEE 754 arithmetic; compile without -ffast-math"
#endif

static_assert(CHAR_BIT == 8, "leanfran-cpp requires 8-bit bytes");
static_assert(sizeof(void *) == 8,
              "leanfran-cpp requires 64-bit pointers (LP64)");
static_assert(sizeof(long) == 8, "leanfran-cpp requires 64-bit long (LP64)");
static_assert(sizeof(::std::size_t) == 8,
              "leanfran-cpp requires 64-bit size_t");
static_assert(sizeof(::std::ptrdiff_t) == 8,
              "leanfran-cpp requires 64-bit ptrdiff_t");
static_assert(::std::numeric_limits<float>::is_iec559 && sizeof(float) == 4,
              "leanfran-cpp requires IEEE 754 binary32 float");
static_assert(::std::numeric_limits<double>::is_iec559 && sizeof(double) == 8,
              "leanfran-cpp requires IEEE 754 binary64 double");

#define LEANFRAN_CPP_VERSION "0.29.0"
#define LEANFRAN_CPP_GENERATOR_VERSION 1
#define LEANFRAN_CPP_ABI_VERSION 1

namespace leanfran {
inline namespace abi1 {

inline constexpr const char *kVersion = LEANFRAN_CPP_VERSION;
inline constexpr ::std::uint32_t kGeneratorVersion =
    LEANFRAN_CPP_GENERATOR_VERSION;
inline constexpr ::std::uint32_t kAbiVersion = LEANFRAN_CPP_ABI_VERSION;

} // namespace abi1
} // namespace leanfran

#endif
