#ifndef LEANFRAN_CPP_DETAIL_FLOAT_HPP
#define LEANFRAN_CPP_DETAIL_FLOAT_HPP

// `Float` (`double`) and `Float32` (`float`). Nothing here depends on the
// locale.

#include "leanfran/detail/word.hpp"

#include <cmath>

namespace leanfran {
inline namespace abi1 {
namespace rt {

#define LEANFRAN_FLOAT(N, F, U, QUIET_NAN)                                     \
    [[nodiscard]] inline F lean_##N##_add(F a, F b) noexcept { return a + b; } \
    [[nodiscard]] inline F lean_##N##_sub(F a, F b) noexcept { return a - b; } \
    [[nodiscard]] inline F lean_##N##_mul(F a, F b) noexcept { return a * b; } \
    [[nodiscard]] inline F lean_##N##_div(F a, F b) noexcept { return a / b; } \
    [[nodiscard]] inline F lean_##N##_negate(F a) noexcept { return -a; }      \
    /* -0.0 is less than 0.0, and a NaN gives a NaN. */                        \
    [[nodiscard]] inline F lean_##N##_minimum(F a, F b) noexcept {             \
        if (a != a || b != b) {                                                \
            return a + b;                                                      \
        }                                                                      \
        if (a == b) {                                                          \
            return ::std::signbit(a) ? a : b;                                  \
        }                                                                      \
        return a < b ? a : b;                                                  \
    }                                                                          \
    [[nodiscard]] inline F lean_##N##_maximum(F a, F b) noexcept {             \
        return -lean_##N##_minimum(-a, -b);                                    \
    }                                                                          \
    [[nodiscard]] inline F lean_##N##_minimum_number(F a, F b) noexcept {      \
        return a != a ? b : (b != b ? a : lean_##N##_minimum(a, b));           \
    }                                                                          \
    [[nodiscard]] inline F lean_##N##_maximum_number(F a, F b) noexcept {      \
        return a != a ? b : (b != b ? a : lean_##N##_maximum(a, b));           \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_beq(F a, F b) noexcept {    \
        return word::flag(a == b);                                             \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_decLt(F a, F b) noexcept {  \
        return word::flag(a < b);                                              \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_decLe(F a, F b) noexcept {  \
        return word::flag(a <= b);                                             \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_isnan(F a) noexcept {       \
        return word::flag(a != a);                                             \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_isfinite(F a) noexcept {    \
        return word::flag(::std::isfinite(a));                                 \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_isinf(F a) noexcept {       \
        return word::flag(::std::isinf(a));                                    \
    }                                                                          \
    /* Every NaN has the pattern of the positive quiet NaN. */                 \
    [[nodiscard]] inline F lean_##N##_of_bits(U u) noexcept {                  \
        const F r = ::std::bit_cast<F>(u);                                     \
        return r != r ? ::std::bit_cast<F>(U{QUIET_NAN}) : r;                  \
    }                                                                          \
    [[nodiscard]] inline U lean_##N##_to_bits(F a) noexcept {                  \
        return a != a ? U{QUIET_NAN} : ::std::bit_cast<U>(a);                  \
    }                                                                          \
    [[nodiscard]] Obj lean_##N##_to_string(F a) noexcept;                      \
    [[nodiscard]] F lean_##N##_scaleb(F a, Obj exp) noexcept;                  \
    [[nodiscard]] Obj lean_##N##_frexp(F a) noexcept;                          \
    LEANFRAN_FLOAT_TO_WORD(N, F, 8)                                            \
    LEANFRAN_FLOAT_TO_WORD(N, F, 16)                                           \
    LEANFRAN_FLOAT_TO_WORD(N, F, 32)                                           \
    LEANFRAN_FLOAT_TO_WORD(N, F, 64)                                           \
    [[nodiscard]] inline ::std::size_t lean_##N##_to_usize(F a) noexcept {     \
        return word::from_float<::std::size_t>(a);                             \
    }                                                                          \
    [[nodiscard]] inline ::std::size_t lean_##N##_to_isize(F a) noexcept {     \
        return static_cast<::std::size_t>(                                     \
            word::from_float<::std::ptrdiff_t>(a));                            \
    }
#define LEANFRAN_FLOAT_TO_WORD(N, F, B)                                        \
    [[nodiscard]] inline ::std::uint##B##_t lean_##N##_to_uint##B(             \
        F a) noexcept {                                                        \
        return word::from_float<::std::uint##B##_t>(a);                        \
    }                                                                          \
    [[nodiscard]] inline ::std::uint##B##_t lean_##N##_to_int##B(              \
        F a) noexcept {                                                        \
        return static_cast<::std::uint##B##_t>(                                \
            word::from_float<::std::int##B##_t>(a));                           \
    }

LEANFRAN_FLOAT(float, double, ::std::uint64_t, 0x7ff8000000000000U)
LEANFRAN_FLOAT(float32, float, ::std::uint32_t, 0x7fc00000U)

#undef LEANFRAN_FLOAT_TO_WORD
#undef LEANFRAN_FLOAT

// A number of a public function in the pattern that Lean's `toBits` shows: the
// sign and the payload of a NaN do not cross the boundary.
[[nodiscard]] inline double canonical_float(double a) noexcept {
    return lean_float_of_bits(lean_float_to_bits(a));
}
[[nodiscard]] inline float canonical_float32(float a) noexcept {
    return lean_float32_of_bits(lean_float32_to_bits(a));
}

[[nodiscard]] inline float lean_float_to_float32(double a) noexcept {
    return static_cast<float>(a);
}
[[nodiscard]] inline double lean_float32_to_float(float a) noexcept {
    return double{a};
}

// The functions of `math.h`, under the names of the externs.
#define LEANFRAN_MATH1(NAME)                                                   \
    [[nodiscard]] inline double NAME(double a) noexcept {                      \
        return ::std::NAME(a);                                                 \
    }                                                                          \
    [[nodiscard]] inline float NAME##f(float a) noexcept {                     \
        return ::std::NAME(a);                                                 \
    }

LEANFRAN_MATH1(sin)
LEANFRAN_MATH1(cos)
LEANFRAN_MATH1(tan)
LEANFRAN_MATH1(asin)
LEANFRAN_MATH1(acos)
LEANFRAN_MATH1(atan)
LEANFRAN_MATH1(sinh)
LEANFRAN_MATH1(cosh)
LEANFRAN_MATH1(tanh)
LEANFRAN_MATH1(asinh)
LEANFRAN_MATH1(acosh)
LEANFRAN_MATH1(atanh)
LEANFRAN_MATH1(exp)
LEANFRAN_MATH1(exp2)
LEANFRAN_MATH1(log)
LEANFRAN_MATH1(log2)
LEANFRAN_MATH1(log10)
LEANFRAN_MATH1(cbrt)
LEANFRAN_MATH1(sqrt)
LEANFRAN_MATH1(ceil)
LEANFRAN_MATH1(floor)
LEANFRAN_MATH1(round)
LEANFRAN_MATH1(fabs)

#undef LEANFRAN_MATH1

[[nodiscard]] inline double atan2(double a, double b) noexcept {
    return ::std::atan2(a, b);
}
[[nodiscard]] inline float atan2f(float a, float b) noexcept {
    return ::std::atan2(a, b);
}
[[nodiscard]] inline double pow(double a, double b) noexcept {
    return ::std::pow(a, b);
}
[[nodiscard]] inline float powf(float a, float b) noexcept {
    return ::std::pow(a, b);
}
[[nodiscard]] inline double fma(double a, double b, double c) noexcept {
    return ::std::fma(a, b, c);
}
[[nodiscard]] inline float fmaf(float a, float b, float c) noexcept {
    return ::std::fma(a, b, c);
}

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
