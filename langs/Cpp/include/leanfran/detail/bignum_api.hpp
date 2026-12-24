#ifndef LEANFRAN_CPP_DETAIL_BIGNUM_API_HPP
#define LEANFRAN_CPP_DETAIL_BIGNUM_API_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace leanfran {
inline namespace abi1 {
namespace rt {
namespace bignum {

// Arbitrary-precision unsigned magnitude stored as little-endian 32-bit limbs
// with no trailing zero limbs (zero is represented by an empty vector).
struct BigUInt {
    ::std::vector<::std::uint32_t> limbs;

    [[nodiscard]] bool is_zero() const noexcept { return limbs.empty(); }
    void normalize() noexcept {
        while (!limbs.empty() && limbs.back() == 0U) {
            limbs.pop_back();
        }
    }
};

struct BigInt {
    bool negative = false;
    BigUInt mag;

    [[nodiscard]] bool is_zero() const noexcept { return mag.is_zero(); }
    void normalize() noexcept {
        mag.normalize();
        if (mag.is_zero()) {
            negative = false;
        }
    }
};

// Construction & conversion
BigUInt from_u64(::std::uint64_t v);
BigInt from_i64(::std::int64_t v);
bool to_u64(const BigUInt &v, ::std::uint64_t &out) noexcept;
bool to_i64(const BigInt &v, ::std::int64_t &out) noexcept;

// Decimal parsing & formatting (strict ASCII digits, no locale dependence)
bool parse_nat(::std::string_view text, BigUInt &out);
bool parse_int(::std::string_view text, BigInt &out);
::std::string to_dec(const BigUInt &v);
::std::string to_dec(const BigInt &v);

// Comparisons (-1, 0, +1)
int cmp(const BigUInt &a, const BigUInt &b) noexcept;
int cmp(const BigInt &a, const BigInt &b) noexcept;

// Unsigned arithmetic (Lean Nat semantics: sub truncates at 0, div/mod by 0
// yield 0/a)
BigUInt add(const BigUInt &a, const BigUInt &b);
BigUInt sub_trunc(const BigUInt &a, const BigUInt &b);
BigUInt mul(const BigUInt &a, const BigUInt &b);
void divmod(const BigUInt &a, const BigUInt &b, BigUInt &q, BigUInt &r);
BigUInt pow(const BigUInt &base, ::std::uint64_t exp);
BigUInt gcd(BigUInt a, BigUInt b);
::std::uint64_t log2(const BigUInt &a) noexcept;

// Unsigned bitwise & shifts
BigUInt bit_and(const BigUInt &a, const BigUInt &b);
BigUInt bit_or(const BigUInt &a, const BigUInt &b);
BigUInt bit_xor(const BigUInt &a, const BigUInt &b);
BigUInt shl(const BigUInt &a, ::std::uint64_t shift);
BigUInt shr(const BigUInt &a, ::std::uint64_t shift);

// Signed arithmetic (Lean Int semantics)
BigInt neg(const BigInt &a);
BigInt add(const BigInt &a, const BigInt &b);
BigInt sub(const BigInt &a, const BigInt &b);
BigInt mul(const BigInt &a, const BigInt &b);

// Truncated division (Int.tdiv / Int.tmod)
BigInt tdiv(const BigInt &a, const BigInt &b);
BigInt tmod(const BigInt &a, const BigInt &b);

// Euclidean division (Int.ediv / Int.emod)
BigInt ediv(const BigInt &a, const BigInt &b);
BigInt emod(const BigInt &a, const BigInt &b);

// Floor division (Int.fdiv / Int.fmod)
BigInt fdiv(const BigInt &a, const BigInt &b);
BigInt fmod(const BigInt &a, const BigInt &b);

// Exact decimal string to IEEE 754 binary64 (ties-to-even, locale-independent)
bool decimal_to_double(::std::string_view text, double &out);

// Convert BigUInt / BigInt to IEEE 754 double/float with round-to-nearest-even
double to_double(const BigUInt &v) noexcept;
double to_double(const BigInt &v) noexcept;
float to_float(const BigUInt &v) noexcept;
float to_float(const BigInt &v) noexcept;

} // namespace bignum
} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
