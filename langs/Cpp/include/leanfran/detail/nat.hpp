#ifndef LEANFRAN_CPP_DETAIL_NAT_HPP
#define LEANFRAN_CPP_DETAIL_NAT_HPP

// `Nat` and `Int`. A natural number up to `SIZE_MAX / 2` and an integer in the
// range of `int32_t` are boxed scalars; the others are big number objects.
// Arguments are borrowed unless a comment says otherwise.

#include "leanfran/detail/object.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

inline constexpr ::std::size_t kMaxSmallNat = SIZE_MAX >> 1U;

// The smallest representation of a value.
[[nodiscard]] Obj mk_nat(bignum::BigUInt &&v) noexcept;
[[nodiscard]] Obj mk_int(bignum::BigInt &&v) noexcept;
[[nodiscard]] bignum::BigUInt nat_value(Obj o);
[[nodiscard]] bignum::BigInt int_value(Obj o);
// The value of a decimal literal.
[[nodiscard]] Obj nat_literal(::std::string_view digits) noexcept;

[[nodiscard]] Obj nat_big_of_u64(::std::uint64_t v) noexcept;
[[nodiscard]] inline Obj lean_uint64_to_nat(::std::uint64_t v) noexcept {
    return v <= kMaxSmallNat ? lean_box(v) : nat_big_of_u64(v);
}
[[nodiscard]] inline Obj lean_usize_to_nat(::std::size_t v) noexcept {
    return lean_uint64_to_nat(v);
}
// The low 64 bits of a number, in two's complement.
[[nodiscard]] ::std::uint64_t big_low_word(Obj o) noexcept;
[[nodiscard]] inline ::std::uint64_t nat_low_word(Obj o) noexcept {
    return lean_is_scalar(o) ? lean_unbox(o) : big_low_word(o);
}

[[nodiscard]] inline bool both_scalar(Obj a, Obj b) noexcept {
    return (a.bits & b.bits & 1U) != 0;
}

[[nodiscard]] Obj nat_big_add(Obj a, Obj b) noexcept;
[[nodiscard]] Obj nat_big_sub(Obj a, Obj b) noexcept;
[[nodiscard]] Obj nat_big_mul(Obj a, Obj b) noexcept;
[[nodiscard]] Obj nat_big_div(Obj a, Obj b) noexcept;
[[nodiscard]] Obj nat_big_mod(Obj a, Obj b) noexcept;
[[nodiscard]] int nat_big_cmp(Obj a, Obj b) noexcept;

[[nodiscard]] inline Obj lean_nat_add(Obj a, Obj b) noexcept {
    return both_scalar(a, b) ? lean_usize_to_nat(lean_unbox(a) + lean_unbox(b))
                             : nat_big_add(a, b);
}
[[nodiscard]] inline Obj lean_nat_sub(Obj a, Obj b) noexcept {
    if (both_scalar(a, b)) {
        const ::std::size_t x = lean_unbox(a);
        const ::std::size_t y = lean_unbox(b);
        return lean_box(x < y ? 0 : x - y);
    }
    return nat_big_sub(a, b);
}
[[nodiscard]] inline Obj lean_nat_succ(Obj a) noexcept {
    return lean_nat_add(a, lean_box(1));
}
[[nodiscard]] inline Obj lean_nat_pred(Obj a) noexcept {
    return lean_nat_sub(a, lean_box(1));
}
[[nodiscard]] inline Obj lean_nat_mul(Obj a, Obj b) noexcept {
    ::std::size_t r = 0;
    if (both_scalar(a, b) &&
        !__builtin_mul_overflow(lean_unbox(a), lean_unbox(b), &r)) {
        return lean_usize_to_nat(r);
    }
    return nat_big_mul(a, b);
}
[[nodiscard]] inline Obj lean_nat_div(Obj a, Obj b) noexcept {
    if (both_scalar(a, b)) {
        const ::std::size_t d = lean_unbox(b);
        return lean_box(d == 0 ? 0 : lean_unbox(a) / d);
    }
    return nat_big_div(a, b);
}
[[nodiscard]] inline Obj lean_nat_div_exact(Obj a, Obj b) noexcept {
    return lean_nat_div(a, b);
}
[[nodiscard]] inline Obj lean_nat_mod(Obj a, Obj b) noexcept {
    if (both_scalar(a, b)) {
        const ::std::size_t d = lean_unbox(b);
        return d == 0 ? a : lean_box(lean_unbox(a) % d);
    }
    return nat_big_mod(a, b);
}
// A small number and a big one are never equal.
[[nodiscard]] inline ::std::uint8_t lean_nat_dec_eq(Obj a, Obj b) noexcept {
    return same(a, b) || (!lean_is_scalar(a) && !lean_is_scalar(b) &&
                          nat_big_cmp(a, b) == 0)
               ? 1
               : 0;
}
[[nodiscard]] inline ::std::uint8_t lean_nat_dec_lt(Obj a, Obj b) noexcept {
    return (both_scalar(a, b) ? a.bits < b.bits : nat_big_cmp(a, b) < 0) ? 1
                                                                         : 0;
}
[[nodiscard]] inline ::std::uint8_t lean_nat_dec_le(Obj a, Obj b) noexcept {
    return (both_scalar(a, b) ? a.bits <= b.bits : nat_big_cmp(a, b) <= 0) ? 1
                                                                           : 0;
}

[[nodiscard]] Obj lean_nat_land(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_lor(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_lxor(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_shiftl(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_shiftr(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_pow(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_powmod(Obj base, Obj exp, Obj modulus) noexcept;
[[nodiscard]] Obj lean_nat_gcd(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_log2(Obj a) noexcept;
[[nodiscard]] Obj lean_nat_extended_gcd(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_nat_trailing_zeros(Obj a) noexcept;
[[nodiscard]] Obj lean_int_trailing_zeros(Obj a) noexcept;

/* Int */

[[nodiscard]] Obj int_big_of_i64(::std::int64_t v) noexcept;
[[nodiscard]] inline Obj int64_to_int(::std::int64_t v) noexcept {
    return INT32_MIN <= v && v <= INT32_MAX
               ? lean_box(static_cast<::std::size_t>(v))
               : int_big_of_i64(v);
}
[[nodiscard]] inline ::std::int64_t scalar_to_int64(Obj o) noexcept {
    return static_cast<::std::int32_t>(
        static_cast<::std::uint32_t>(lean_unbox(o)));
}
// The low 64 bits of an integer.
[[nodiscard]] inline ::std::uint64_t int_low_word(Obj o) noexcept {
    return lean_is_scalar(o) ? static_cast<::std::uint64_t>(scalar_to_int64(o))
                             : big_low_word(o);
}

[[nodiscard]] Obj int_big_neg(Obj a) noexcept;
[[nodiscard]] Obj int_big_add(Obj a, Obj b) noexcept;
[[nodiscard]] Obj int_big_sub(Obj a, Obj b) noexcept;
[[nodiscard]] Obj int_big_mul(Obj a, Obj b) noexcept;
[[nodiscard]] int int_big_cmp(Obj a, Obj b) noexcept;

// Consumes `a`.
[[nodiscard]] inline Obj lean_nat_to_int(Obj a) noexcept {
    return lean_is_scalar(a) && lean_unbox(a) > INT32_MAX
               ? int_big_of_i64(static_cast<::std::int64_t>(lean_unbox(a)))
               : a;
}
[[nodiscard]] inline Obj lean_int_neg(Obj a) noexcept {
    return lean_is_scalar(a) ? int64_to_int(-scalar_to_int64(a))
                             : int_big_neg(a);
}
// Consumes `a`.
[[nodiscard]] Obj lean_int_neg_succ_of_nat(Obj a) noexcept;
[[nodiscard]] Obj lean_nat_abs(Obj a) noexcept;

[[nodiscard]] inline Obj lean_int_add(Obj a, Obj b) noexcept {
    return both_scalar(a, b)
               ? int64_to_int(scalar_to_int64(a) + scalar_to_int64(b))
               : int_big_add(a, b);
}
[[nodiscard]] inline Obj lean_int_sub(Obj a, Obj b) noexcept {
    return both_scalar(a, b)
               ? int64_to_int(scalar_to_int64(a) - scalar_to_int64(b))
               : int_big_sub(a, b);
}
[[nodiscard]] inline Obj lean_int_mul(Obj a, Obj b) noexcept {
    return both_scalar(a, b)
               ? int64_to_int(scalar_to_int64(a) * scalar_to_int64(b))
               : int_big_mul(a, b);
}
// Rounds toward zero (`Int.tdiv`, `Int.tmod`).
[[nodiscard]] Obj lean_int_div(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_int_mod(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_int_div_exact(Obj a, Obj b) noexcept;
// Euclidean division (`Int.ediv`, `Int.emod`).
[[nodiscard]] Obj lean_int_ediv(Obj a, Obj b) noexcept;
[[nodiscard]] Obj lean_int_emod(Obj a, Obj b) noexcept;

[[nodiscard]] inline ::std::uint8_t lean_int_dec_eq(Obj a, Obj b) noexcept {
    return same(a, b) || (!lean_is_scalar(a) && !lean_is_scalar(b) &&
                          int_big_cmp(a, b) == 0)
               ? 1
               : 0;
}
[[nodiscard]] inline ::std::uint8_t lean_int_dec_lt(Obj a, Obj b) noexcept {
    return (both_scalar(a, b) ? scalar_to_int64(a) < scalar_to_int64(b)
                              : int_big_cmp(a, b) < 0)
               ? 1
               : 0;
}
[[nodiscard]] inline ::std::uint8_t lean_int_dec_le(Obj a, Obj b) noexcept {
    return (both_scalar(a, b) ? scalar_to_int64(a) <= scalar_to_int64(b)
                              : int_big_cmp(a, b) <= 0)
               ? 1
               : 0;
}
[[nodiscard]] inline ::std::uint8_t lean_int_dec_nonneg(Obj a) noexcept {
    return (lean_is_scalar(a) ? scalar_to_int64(a) >= 0
                              : !bignum_value(a).negative)
               ? 1
               : 0;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
