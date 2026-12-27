#ifndef LEANFRAN_CPP_DETAIL_WORD_HPP
#define LEANFRAN_CPP_DETAIL_WORD_HPP

// Fixed-width integers. A signed integer has the unsigned type of its width in
// the IR and holds the two's complement pattern. Arithmetic wraps around.

#include "leanfran/detail/nat.hpp"

#include <bit>
#include <limits>

namespace leanfran {
inline namespace abi1 {
namespace rt {
namespace word {

// The type of the arithmetic: at least `unsigned`, so that an operand is not
// promoted to `int`, whose overflow is undefined.
template <class T> using Wide = ::std::common_type_t<T, unsigned>;

template <class T> inline constexpr unsigned kBits = sizeof(T) * 8U;

template <class T>
[[nodiscard]] constexpr ::std::make_signed_t<T> to_signed(T a) noexcept {
    return static_cast<::std::make_signed_t<T>>(a);
}
template <class T> [[nodiscard]] constexpr T add(T a, T b) noexcept {
    return static_cast<T>(Wide<T>{a} + Wide<T>{b});
}
template <class T> [[nodiscard]] constexpr T sub(T a, T b) noexcept {
    return static_cast<T>(Wide<T>{a} - Wide<T>{b});
}
template <class T> [[nodiscard]] constexpr T mul(T a, T b) noexcept {
    return static_cast<T>(Wide<T>{a} * Wide<T>{b});
}
template <class T> [[nodiscard]] constexpr T neg(T a) noexcept {
    return sub(T{0}, a);
}
template <class T> [[nodiscard]] constexpr T div(T a, T b) noexcept {
    return b == 0 ? T{0} : static_cast<T>(a / b);
}
template <class T> [[nodiscard]] constexpr T mod(T a, T b) noexcept {
    return b == 0 ? a : static_cast<T>(a % b);
}
// The minimum divided by -1 is the minimum.
template <class T> [[nodiscard]] constexpr T sdiv(T a, T b) noexcept {
    if (b == 0) {
        return 0;
    }
    if (b == static_cast<T>(~T{0})) {
        return neg(a);
    }
    return static_cast<T>(to_signed(a) / to_signed(b));
}
template <class T> [[nodiscard]] constexpr T smod(T a, T b) noexcept {
    if (b == 0) {
        return a;
    }
    if (b == static_cast<T>(~T{0})) {
        return 0;
    }
    return static_cast<T>(to_signed(a) % to_signed(b));
}
// The shift count is the remainder by the width, which is the low bits of the
// count for signed counts too.
template <class T> [[nodiscard]] constexpr T shl(T a, T b) noexcept {
    return static_cast<T>(Wide<T>{a} << (b & (kBits<T> - 1U)));
}
template <class T> [[nodiscard]] constexpr T shr(T a, T b) noexcept {
    return static_cast<T>(Wide<T>{a} >> (b & (kBits<T> - 1U)));
}
template <class T> [[nodiscard]] constexpr T sshr(T a, T b) noexcept {
    return static_cast<T>(to_signed(a) >> (b & (kBits<T> - 1U)));
}
template <class T> [[nodiscard]] constexpr T complement(T a) noexcept {
    return static_cast<T>(~Wide<T>{a});
}
template <class T> [[nodiscard]] constexpr T log2(T a) noexcept {
    return static_cast<T>(a == 0 ? 0 : ::std::bit_width(a) - 1);
}
template <class T> [[nodiscard]] constexpr T abs(T a) noexcept {
    return to_signed(a) < 0 ? neg(a) : a;
}
[[nodiscard]] constexpr ::std::uint8_t flag(bool b) noexcept {
    return b ? 1 : 0;
}
// The value of the signed integer `a` in the width of `R`.
template <class R, class T> [[nodiscard]] constexpr R sext(T a) noexcept {
    return static_cast<R>(to_signed(a));
}
// Rounds toward zero and saturates; a NaN gives 0.
template <class R, class F> [[nodiscard]] constexpr R from_float(F a) noexcept {
    using Limits = ::std::numeric_limits<R>;
    constexpr F kLimit =
        static_cast<F>(R{1} << (Limits::digits - 1)) * F{2}; // max + 1
    if (a != a) {
        return 0;
    }
    if (a <= static_cast<F>(Limits::min())) {
        return Limits::min();
    }
    if (a >= kLimit) {
        return Limits::max();
    }
    return static_cast<R>(a);
}

} // namespace word

#define LEANFRAN_WORD_COMMON(N, T)                                             \
    [[nodiscard]] inline T lean_##N##_add(T a, T b) noexcept {                 \
        return word::add(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_sub(T a, T b) noexcept {                 \
        return word::sub(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_mul(T a, T b) noexcept {                 \
        return word::mul(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_neg(T a) noexcept {                      \
        return word::neg(a);                                                   \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_land(T a, T b) noexcept {                \
        return a & b;                                                          \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_lor(T a, T b) noexcept { return a | b; } \
    [[nodiscard]] inline T lean_##N##_xor(T a, T b) noexcept { return a ^ b; } \
    [[nodiscard]] inline T lean_##N##_complement(T a) noexcept {               \
        return word::complement(a);                                            \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_shift_left(T a, T b) noexcept {          \
        return word::shl(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_dec_eq(T a, T b) noexcept { \
        return word::flag(a == b);                                             \
    }                                                                          \
    [[nodiscard]] inline T lean_bool_to_##N(::std::uint8_t a) noexcept {       \
        return a;                                                              \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_of_nat(Obj a) noexcept {                 \
        return static_cast<T>(nat_low_word(a));                                \
    }

#define LEANFRAN_WORD_UNSIGNED(N, T)                                           \
    LEANFRAN_WORD_COMMON(N, T)                                                 \
    [[nodiscard]] inline T lean_##N##_div(T a, T b) noexcept {                 \
        return word::div(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_mod(T a, T b) noexcept {                 \
        return word::mod(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_shift_right(T a, T b) noexcept {         \
        return word::shr(a, b);                                                \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_log2(T a) noexcept {                     \
        return word::log2(a);                                                  \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_dec_lt(T a, T b) noexcept { \
        return word::flag(a < b);                                              \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_dec_le(T a, T b) noexcept { \
        return word::flag(a <= b);                                             \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_of_nat_mk(Obj a) noexcept {              \
        const T r = lean_##N##_of_nat(a);                                      \
        lean_dec(a);                                                           \
        return r;                                                              \
    }                                                                          \
    [[nodiscard]] inline double lean_##N##_to_float(T a) noexcept {            \
        return static_cast<double>(a);                                         \
    }                                                                          \
    [[nodiscard]] inline float lean_##N##_to_float32(T a) noexcept {           \
        return static_cast<float>(a);                                          \
    }

#define LEANFRAN_WORD_SIGNED(N, T)                                             \
    LEANFRAN_WORD_COMMON(N, T)                                                 \
    [[nodiscard]] inline T lean_##N##_div(T a, T b) noexcept {                 \
        return word::sdiv(a, b);                                               \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_mod(T a, T b) noexcept {                 \
        return word::smod(a, b);                                               \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_shift_right(T a, T b) noexcept {         \
        return word::sshr(a, b);                                               \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_abs(T a) noexcept {                      \
        return word::abs(a);                                                   \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_dec_lt(T a, T b) noexcept { \
        return word::flag(word::to_signed(a) < word::to_signed(b));            \
    }                                                                          \
    [[nodiscard]] inline ::std::uint8_t lean_##N##_dec_le(T a, T b) noexcept { \
        return word::flag(word::to_signed(a) <= word::to_signed(b));           \
    }                                                                          \
    [[nodiscard]] inline T lean_##N##_of_int(Obj a) noexcept {                 \
        return static_cast<T>(int_low_word(a));                                \
    }                                                                          \
    [[nodiscard]] inline Obj lean_##N##_to_int(T a) noexcept {                 \
        return int64_to_int(word::to_signed(a));                               \
    }                                                                          \
    [[nodiscard]] inline double lean_##N##_to_float(T a) noexcept {            \
        return static_cast<double>(word::to_signed(a));                        \
    }                                                                          \
    [[nodiscard]] inline float lean_##N##_to_float32(T a) noexcept {           \
        return static_cast<float>(word::to_signed(a));                         \
    }

LEANFRAN_WORD_UNSIGNED(uint8, ::std::uint8_t)
LEANFRAN_WORD_UNSIGNED(uint16, ::std::uint16_t)
LEANFRAN_WORD_UNSIGNED(uint32, ::std::uint32_t)
LEANFRAN_WORD_SIGNED(int8, ::std::uint8_t)
LEANFRAN_WORD_SIGNED(int16, ::std::uint16_t)
LEANFRAN_WORD_SIGNED(int32, ::std::uint32_t)
LEANFRAN_WORD_SIGNED(int64, ::std::uint64_t)
LEANFRAN_WORD_SIGNED(isize, ::std::size_t)
LEANFRAN_WORD_UNSIGNED(uint64, ::std::uint64_t)
LEANFRAN_WORD_UNSIGNED(usize, ::std::size_t)

#undef LEANFRAN_WORD_SIGNED
#undef LEANFRAN_WORD_UNSIGNED
#undef LEANFRAN_WORD_COMMON

/* Conversions between widths */

#define LEANFRAN_WORD_CAST(A, TA, B, TB)                                       \
    [[nodiscard]] inline TB lean_uint##A##_to_uint##B(TA a) noexcept {         \
        return static_cast<TB>(a);                                             \
    }                                                                          \
    [[nodiscard]] inline TB lean_int##A##_to_int##B(TA a) noexcept {           \
        return word::sext<TB>(a);                                              \
    }
#define LEANFRAN_WORD_SIZE_CAST(A, TA)                                         \
    [[nodiscard]] inline ::std::size_t lean_uint##A##_to_usize(                \
        TA a) noexcept {                                                       \
        return a;                                                              \
    }                                                                          \
    [[nodiscard]] inline ::std::size_t lean_int##A##_to_isize(TA a) noexcept { \
        return word::sext<::std::size_t>(a);                                   \
    }                                                                          \
    [[nodiscard]] inline TA lean_usize_to_uint##A(::std::size_t a) noexcept {  \
        return static_cast<TA>(a);                                             \
    }                                                                          \
    [[nodiscard]] inline TA lean_isize_to_int##A(::std::size_t a) noexcept {   \
        return static_cast<TA>(a);                                             \
    }

LEANFRAN_WORD_CAST(8, ::std::uint8_t, 16, ::std::uint16_t)
LEANFRAN_WORD_CAST(8, ::std::uint8_t, 32, ::std::uint32_t)
LEANFRAN_WORD_CAST(8, ::std::uint8_t, 64, ::std::uint64_t)
LEANFRAN_WORD_CAST(16, ::std::uint16_t, 8, ::std::uint8_t)
LEANFRAN_WORD_CAST(16, ::std::uint16_t, 32, ::std::uint32_t)
LEANFRAN_WORD_CAST(16, ::std::uint16_t, 64, ::std::uint64_t)
LEANFRAN_WORD_CAST(32, ::std::uint32_t, 8, ::std::uint8_t)
LEANFRAN_WORD_CAST(32, ::std::uint32_t, 16, ::std::uint16_t)
LEANFRAN_WORD_CAST(32, ::std::uint32_t, 64, ::std::uint64_t)
LEANFRAN_WORD_CAST(64, ::std::uint64_t, 8, ::std::uint8_t)
LEANFRAN_WORD_CAST(64, ::std::uint64_t, 16, ::std::uint16_t)
LEANFRAN_WORD_CAST(64, ::std::uint64_t, 32, ::std::uint32_t)
LEANFRAN_WORD_SIZE_CAST(8, ::std::uint8_t)
LEANFRAN_WORD_SIZE_CAST(16, ::std::uint16_t)
LEANFRAN_WORD_SIZE_CAST(32, ::std::uint32_t)
LEANFRAN_WORD_SIZE_CAST(64, ::std::uint64_t)

#undef LEANFRAN_WORD_SIZE_CAST
#undef LEANFRAN_WORD_CAST

[[nodiscard]] inline Obj lean_uint8_to_nat(::std::uint8_t a) noexcept {
    return lean_box(a);
}
[[nodiscard]] inline Obj lean_uint16_to_nat(::std::uint16_t a) noexcept {
    return lean_box(a);
}
[[nodiscard]] inline Obj lean_uint32_to_nat(::std::uint32_t a) noexcept {
    return lean_box(a);
}
// The name of `lean_int64_to_int` for an argument of the IR type.
[[nodiscard]] inline Obj lean_int64_to_int_sint(::std::uint64_t a) noexcept {
    return lean_int64_to_int(a);
}

[[nodiscard]] inline ::std::uint32_t
lean_uint32_mix_hash(::std::uint32_t h, ::std::uint32_t k) noexcept {
    k *= 0xcc9e2d51U;
    k ^= k >> 15U;
    h ^= k * 0x1b873593U;
    return ::std::rotl(h, 13) * 5U + 0xe6546b64U;
}

[[nodiscard]] ::std::uint64_t
lean_uint64_mul_mod(::std::uint64_t a, ::std::uint64_t b,
                    ::std::uint64_t modulus) noexcept;

[[nodiscard]] inline ::std::uint64_t
lean_uint64_mix_hash(::std::uint64_t h, ::std::uint64_t k) noexcept {
    constexpr ::std::uint64_t kMul = 0xc6a4a7935bd1e995U;
    k *= kMul;
    k ^= k >> 47U;
    k ^= kMul;
    h ^= k;
    h *= kMul;
    return h;
}

[[nodiscard]] inline ::std::uint8_t lean_strict_or(::std::uint8_t a,
                                                   ::std::uint8_t b) noexcept {
    return a | b;
}
[[nodiscard]] inline ::std::uint8_t lean_strict_and(::std::uint8_t a,
                                                    ::std::uint8_t b) noexcept {
    return a & b;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
