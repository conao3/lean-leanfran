// Exact arithmetic must not depend on relaxed floating-point rules.
#ifdef __FAST_MATH__
#error "leanfran-cpp must not be compiled with -ffast-math"
#endif
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif

#include "leanfran/detail/bignum_api.hpp"

#include "leanfran/version.hpp"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace leanfran {
inline namespace abi1 {
namespace rt {
namespace bignum {
namespace {

using Limb = ::std::uint32_t;
using Wide = ::std::uint64_t;
using Limbs = ::std::vector<Limb>;

constexpr Wide kLimbMask = 0xFFFFFFFFU;
constexpr Limb kDecimalChunk = 1000000000U;
constexpr ::std::size_t kDecimalChunkDigits = 9;

constexpr Limb low(Wide v) noexcept { return static_cast<Limb>(v & kLimbMask); }

constexpr bool is_digit(char c) noexcept { return c >= '0' && c <= '9'; }

constexpr Limb digit_value(char c) noexcept {
    return static_cast<Limb>(c) - static_cast<Limb>('0');
}

::std::uint64_t bit_length(const BigUInt &v) noexcept {
    if (v.limbs.empty()) {
        return 0;
    }
    return static_cast<::std::uint64_t>(v.limbs.size()) * 32U -
           static_cast<::std::uint64_t>(::std::countl_zero(v.limbs.back()));
}

// v = v * factor + addend
void mul_add_small(BigUInt &v, Limb factor, Limb addend) {
    Wide carry = addend;
    for (Limb &limb : v.limbs) {
        carry += static_cast<Wide>(limb) * factor;
        limb = low(carry);
        carry >>= 32U;
    }
    if (carry != 0) {
        v.limbs.push_back(low(carry));
    }
}

// v = v / divisor, returning the remainder
Limb div_small(BigUInt &v, Limb divisor) noexcept {
    Wide rem = 0;
    for (::std::size_t i = v.limbs.size(); i-- > 0;) {
        const Wide cur = (rem << 32U) | v.limbs[i];
        v.limbs[i] = low(cur / divisor);
        rem = cur % divisor;
    }
    v.normalize();
    return low(rem);
}

// The caller has checked that `digits` holds only ASCII digits.
BigUInt from_digits(::std::string_view digits) {
    BigUInt out;
    out.limbs.reserve(digits.size() / kDecimalChunkDigits + 1);
    ::std::size_t pos = 0;
    while (pos < digits.size()) {
        const ::std::size_t end =
            ::std::min(digits.size(), pos + kDecimalChunkDigits);
        Limb chunk = 0;
        Limb scale = 1;
        for (; pos < end; ++pos) {
            chunk = chunk * 10U + digit_value(digits[pos]);
            scale *= 10U;
        }
        mul_add_small(out, scale, chunk);
    }
    return out;
}

BigInt make_int(bool negative, BigUInt mag) {
    BigInt out;
    out.negative = negative && !mag.is_zero();
    out.mag = ::std::move(mag);
    return out;
}

template <typename Op>
BigUInt bitwise(const BigUInt &a, const BigUInt &b, Op op) {
    BigUInt out;
    const ::std::size_t size = ::std::max(a.limbs.size(), b.limbs.size());
    out.limbs.reserve(size);
    for (::std::size_t i = 0; i < size; ++i) {
        const Limb x = i < a.limbs.size() ? a.limbs[i] : 0U;
        const Limb y = i < b.limbs.size() ? b.limbs[i] : 0U;
        out.limbs.push_back(op(x, y));
    }
    out.normalize();
    return out;
}

// Knuth, TAOCP volume 2, 4.3.1, Algorithm D. Requires b to have at least two
// limbs and a >= b.
void divmod_knuth(const BigUInt &a, const BigUInt &b, BigUInt &q, BigUInt &r) {
    const auto shift =
        static_cast<::std::uint64_t>(::std::countl_zero(b.limbs.back()));
    const Limbs v = shl(b, shift).limbs;
    Limbs u = shl(a, shift).limbs;
    u.resize(a.limbs.size() + 1, 0U);
    const ::std::size_t n = v.size();
    const ::std::size_t m = a.limbs.size() - n;
    q.limbs.assign(m + 1, 0U);
    const Wide top = v[n - 1];
    const Wide next = v[n - 2];
    for (::std::size_t j = m + 1; j-- > 0;) {
        const Wide head = (static_cast<Wide>(u[j + n]) << 32U) | u[j + n - 1];
        Wide qhat = head / top;
        Wide rhat = head % top;
        while (qhat > kLimbMask ||
               qhat * next > ((rhat << 32U) | u[j + n - 2])) {
            --qhat;
            rhat += top;
            if (rhat > kLimbMask) {
                break;
            }
        }
        Wide carry = 0;
        Wide borrow = 0;
        for (::std::size_t i = 0; i < n; ++i) {
            carry += qhat * v[i];
            const Wide diff = static_cast<Wide>(u[i + j]) - low(carry) - borrow;
            u[i + j] = low(diff);
            borrow = diff >> 63U;
            carry >>= 32U;
        }
        const Wide diff = static_cast<Wide>(u[j + n]) - carry - borrow;
        u[j + n] = low(diff);
        if ((diff >> 63U) != 0) {
            --qhat;
            Wide sum = 0;
            for (::std::size_t i = 0; i < n; ++i) {
                sum += static_cast<Wide>(u[i + j]) + v[i];
                u[i + j] = low(sum);
                sum >>= 32U;
            }
            u[j + n] = low(u[j + n] + sum);
        }
        q.limbs[j] = low(qhat);
    }
    q.normalize();
    r.limbs = ::std::move(u);
    r.normalize();
    r = shr(r, shift);
}

// Layout of an IEEE 754 binary format.
struct Format {
    int digits;               // bits of the significand with the hidden bit
    ::std::int64_t least;     // exponent of the least subnormal
    ::std::uint64_t infinity; // bit pattern of +inf
    ::std::uint64_t sign;     // sign bit
};

constexpr Format kBinary64{53, -1074, 0x7FF0000000000000U, 0x8000000000000000U};
constexpr Format kBinary32{24, -149, 0x7F800000U, 0x80000000U};

// Bits of the number nearest to (v + e) * 2^exponent with ties to even, where
// 0 < e < 1 if `sticky` and e = 0 otherwise. If `sticky`, v needs 64 bits.
::std::uint64_t round_bits(const BigUInt &v, ::std::int64_t exponent,
                           bool sticky, const Format &format) noexcept {
    if (v.limbs.empty()) {
        return 0;
    }
    // The leading 64 bits, with the highest one set.
    const ::std::size_t size = v.limbs.size();
    const int lead = ::std::countl_zero(v.limbs.back());
    const auto limb = [&](::std::size_t i) noexcept -> Wide {
        return i < size ? v.limbs[size - 1 - i] : 0U;
    };
    Wide head = (limb(0) << 32U) | limb(1);
    Wide rest = limb(2);
    if (lead != 0) {
        head = (head << lead) | (rest >> (32 - lead));
        rest = (rest << lead) & kLimbMask;
    }
    sticky = sticky || rest != 0;
    for (::std::size_t i = 3; i < size && !sticky; ++i) {
        sticky = limb(i) != 0;
    }
    exponent += static_cast<::std::int64_t>(bit_length(v)) - 64;

    // The unit in the last place of the result, as a power of two.
    const ::std::int64_t unit =
        ::std::max(exponent + 64 - format.digits, format.least);
    const ::std::int64_t drop = unit - exponent;
    if (drop > 64) {
        return 0;
    }
    const Wide kept = drop == 64 ? 0U : head >> drop;
    const Wide half = Wide{1} << (drop - 1);
    const Wide lost = drop == 64 ? head : head & ((half << 1U) - 1U);
    const bool up =
        lost > half || (lost == half && (sticky || (kept & 1U) != 0));
    const auto field = static_cast<::std::uint64_t>(unit - format.least);
    if (field > 0x7FFU) {
        return format.infinity;
    }
    // The hidden bit adds 1 to the exponent field, and so does a carry.
    const ::std::uint64_t bits =
        (field << (format.digits - 1)) + kept + (up ? 1U : 0U);
    return ::std::min(bits, format.infinity);
}

BigUInt pow10(::std::uint64_t exp) { return pow(from_u64(10), exp); }

} // namespace

BigUInt from_u64(::std::uint64_t v) {
    BigUInt out;
    out.limbs = {low(v), low(v >> 32U)};
    out.normalize();
    return out;
}

BigInt from_i64(::std::int64_t v) {
    const auto bits = static_cast<::std::uint64_t>(v);
    return make_int(v < 0, from_u64(v < 0 ? 0U - bits : bits));
}

bool to_u64(const BigUInt &v, ::std::uint64_t &out) noexcept {
    if (v.limbs.size() > 2) {
        return false;
    }
    Wide value = 0;
    for (::std::size_t i = v.limbs.size(); i-- > 0;) {
        value = (value << 32U) | v.limbs[i];
    }
    out = value;
    return true;
}

bool to_i64(const BigInt &v, ::std::int64_t &out) noexcept {
    constexpr ::std::uint64_t kMinMagnitude = 0x8000000000000000U;
    ::std::uint64_t mag = 0;
    if (!to_u64(v.mag, mag) || mag > kMinMagnitude ||
        (mag == kMinMagnitude && !v.negative)) {
        return false;
    }
    out = static_cast<::std::int64_t>(v.negative ? 0U - mag : mag);
    return true;
}

bool parse_nat(::std::string_view text, BigUInt &out) {
    if (text.empty() || !::std::all_of(text.begin(), text.end(), is_digit)) {
        return false;
    }
    out = from_digits(text);
    return true;
}

bool parse_int(::std::string_view text, BigInt &out) {
    const bool negative = !text.empty() && text.front() == '-';
    if (negative) {
        text.remove_prefix(1);
    }
    BigUInt mag;
    if (!parse_nat(text, mag)) {
        return false;
    }
    out = make_int(negative, ::std::move(mag));
    return true;
}

::std::string to_dec(const BigUInt &v) {
    if (v.is_zero()) {
        return "0";
    }
    ::std::string out;
    out.reserve(v.limbs.size() * 10);
    BigUInt rest = v;
    while (!rest.is_zero()) {
        Limb chunk = div_small(rest, kDecimalChunk);
        // Every chunk but the leading one has all of its digits.
        for (::std::size_t i = 0; i < kDecimalChunkDigits; ++i) {
            if (rest.is_zero() && chunk == 0) {
                break;
            }
            out.push_back("0123456789"[chunk % 10U]);
            chunk /= 10U;
        }
    }
    ::std::reverse(out.begin(), out.end());
    return out;
}

::std::string to_dec(const BigInt &v) {
    ::std::string out = to_dec(v.mag);
    if (v.negative) {
        out.insert(out.begin(), '-');
    }
    return out;
}

int cmp(const BigUInt &a, const BigUInt &b) noexcept {
    if (a.limbs.size() != b.limbs.size()) {
        return a.limbs.size() < b.limbs.size() ? -1 : 1;
    }
    for (::std::size_t i = a.limbs.size(); i-- > 0;) {
        if (a.limbs[i] != b.limbs[i]) {
            return a.limbs[i] < b.limbs[i] ? -1 : 1;
        }
    }
    return 0;
}

int cmp(const BigInt &a, const BigInt &b) noexcept {
    if (a.negative != b.negative) {
        return a.negative ? -1 : 1;
    }
    return a.negative ? cmp(b.mag, a.mag) : cmp(a.mag, b.mag);
}

BigUInt add(const BigUInt &a, const BigUInt &b) {
    const BigUInt &big = a.limbs.size() >= b.limbs.size() ? a : b;
    const BigUInt &small = a.limbs.size() >= b.limbs.size() ? b : a;
    BigUInt out;
    out.limbs.reserve(big.limbs.size() + 1);
    Wide carry = 0;
    for (::std::size_t i = 0; i < big.limbs.size(); ++i) {
        carry += big.limbs[i];
        carry += i < small.limbs.size() ? small.limbs[i] : 0U;
        out.limbs.push_back(low(carry));
        carry >>= 32U;
    }
    if (carry != 0) {
        out.limbs.push_back(low(carry));
    }
    return out;
}

BigUInt sub_trunc(const BigUInt &a, const BigUInt &b) {
    BigUInt out;
    if (cmp(a, b) <= 0) {
        return out;
    }
    out.limbs.reserve(a.limbs.size());
    Wide borrow = 0;
    for (::std::size_t i = 0; i < a.limbs.size(); ++i) {
        const Wide y = i < b.limbs.size() ? b.limbs[i] : 0U;
        const Wide diff = static_cast<Wide>(a.limbs[i]) - y - borrow;
        out.limbs.push_back(low(diff));
        borrow = diff >> 63U;
    }
    out.normalize();
    return out;
}

BigUInt mul(const BigUInt &a, const BigUInt &b) {
    BigUInt out;
    if (a.is_zero() || b.is_zero()) {
        return out;
    }
    out.limbs.assign(a.limbs.size() + b.limbs.size(), 0U);
    for (::std::size_t i = 0; i < a.limbs.size(); ++i) {
        const Wide x = a.limbs[i];
        Wide carry = 0;
        for (::std::size_t j = 0; j < b.limbs.size(); ++j) {
            carry += x * b.limbs[j] + out.limbs[i + j];
            out.limbs[i + j] = low(carry);
            carry >>= 32U;
        }
        out.limbs[i + b.limbs.size()] = low(carry);
    }
    out.normalize();
    return out;
}

// q and r may be the same objects as a and b.
void divmod(const BigUInt &a, const BigUInt &b, BigUInt &q, BigUInt &r) {
    BigUInt quotient;
    BigUInt remainder;
    if (b.is_zero() || cmp(a, b) < 0) {
        remainder = a;
    } else if (b.limbs.size() == 1) {
        quotient = a;
        remainder = from_u64(div_small(quotient, b.limbs.front()));
    } else {
        divmod_knuth(a, b, quotient, remainder);
    }
    q = ::std::move(quotient);
    r = ::std::move(remainder);
}

BigUInt pow(const BigUInt &base, ::std::uint64_t exp) {
    const BigUInt one = from_u64(1);
    if (exp == 0 || cmp(base, one) == 0) {
        return one;
    }
    if (base.is_zero()) {
        return base;
    }
    BigUInt out = one;
    BigUInt square = base;
    while (true) {
        if ((exp & 1U) != 0) {
            out = mul(out, square);
        }
        exp >>= 1U;
        if (exp == 0) {
            return out;
        }
        square = mul(square, square);
    }
}

BigUInt gcd(BigUInt a, BigUInt b) {
    BigUInt quotient;
    while (!b.is_zero()) {
        divmod(a, b, quotient, a);
        ::std::swap(a, b);
    }
    return a;
}

::std::uint64_t log2(const BigUInt &a) noexcept {
    return a.is_zero() ? 0U : bit_length(a) - 1U;
}

BigUInt bit_and(const BigUInt &a, const BigUInt &b) {
    return bitwise(a, b, [](Limb x, Limb y) noexcept { return x & y; });
}

BigUInt bit_or(const BigUInt &a, const BigUInt &b) {
    return bitwise(a, b, [](Limb x, Limb y) noexcept { return x | y; });
}

BigUInt bit_xor(const BigUInt &a, const BigUInt &b) {
    return bitwise(a, b, [](Limb x, Limb y) noexcept { return x ^ y; });
}

BigUInt shl(const BigUInt &a, ::std::uint64_t shift) {
    BigUInt out;
    if (a.is_zero()) {
        return out;
    }
    const auto zeros = static_cast<::std::size_t>(shift / 32U);
    const auto bits = static_cast<unsigned>(shift % 32U);
    out.limbs.reserve(zeros + a.limbs.size() + 1);
    out.limbs.assign(zeros, 0U);
    Wide carry = 0;
    for (const Limb limb : a.limbs) {
        carry |= static_cast<Wide>(limb) << bits;
        out.limbs.push_back(low(carry));
        carry >>= 32U;
    }
    if (carry != 0) {
        out.limbs.push_back(low(carry));
    }
    return out;
}

BigUInt shr(const BigUInt &a, ::std::uint64_t shift) {
    BigUInt out;
    if (shift / 32U >= a.limbs.size()) {
        return out;
    }
    const auto skip = static_cast<::std::size_t>(shift / 32U);
    const auto bits = static_cast<unsigned>(shift % 32U);
    out.limbs.reserve(a.limbs.size() - skip);
    for (::std::size_t i = skip; i < a.limbs.size(); ++i) {
        const Wide high = i + 1 < a.limbs.size() ? a.limbs[i + 1] : 0U;
        out.limbs.push_back(low(((high << 32U) | a.limbs[i]) >> bits));
    }
    out.normalize();
    return out;
}

BigInt neg(const BigInt &a) { return make_int(!a.negative, a.mag); }

BigInt add(const BigInt &a, const BigInt &b) {
    if (a.negative == b.negative) {
        return make_int(a.negative, add(a.mag, b.mag));
    }
    if (cmp(a.mag, b.mag) >= 0) {
        return make_int(a.negative, sub_trunc(a.mag, b.mag));
    }
    return make_int(b.negative, sub_trunc(b.mag, a.mag));
}

BigInt sub(const BigInt &a, const BigInt &b) { return add(a, neg(b)); }

BigInt mul(const BigInt &a, const BigInt &b) {
    return make_int(a.negative != b.negative, mul(a.mag, b.mag));
}

BigInt tdiv(const BigInt &a, const BigInt &b) {
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    return make_int(a.negative != b.negative, ::std::move(q));
}

BigInt tmod(const BigInt &a, const BigInt &b) {
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    return make_int(a.negative, ::std::move(r));
}

BigInt ediv(const BigInt &a, const BigInt &b) {
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    if (a.negative && !r.is_zero() && !b.is_zero()) {
        q = add(q, from_u64(1));
    }
    return make_int(a.negative != b.negative, ::std::move(q));
}

BigInt emod(const BigInt &a, const BigInt &b) {
    if (b.is_zero()) {
        return a;
    }
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    if (a.negative && !r.is_zero()) {
        r = sub_trunc(b.mag, r);
    }
    return make_int(false, ::std::move(r));
}

BigInt fdiv(const BigInt &a, const BigInt &b) {
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    const bool negative = a.negative != b.negative;
    if (negative && !r.is_zero() && !b.is_zero()) {
        q = add(q, from_u64(1));
    }
    return make_int(negative, ::std::move(q));
}

BigInt fmod(const BigInt &a, const BigInt &b) {
    if (b.is_zero()) {
        return a;
    }
    BigUInt q;
    BigUInt r;
    divmod(a.mag, b.mag, q, r);
    if (a.negative != b.negative && !r.is_zero()) {
        r = sub_trunc(b.mag, r);
    }
    return make_int(b.negative, ::std::move(r));
}

// Accepts the number syntax of JSON. Returns false and leaves `out` unchanged
// for any other text. If the rounded number is not finite, returns false and
// sets `out` to the infinity of its sign.
bool decimal_to_double(::std::string_view text, double &out) {
    ::std::size_t pos = 0;
    const auto digits = [&]() -> ::std::string_view {
        const ::std::size_t start = pos;
        while (pos < text.size() && is_digit(text[pos])) {
            ++pos;
        }
        return text.substr(start, pos - start);
    };
    const auto accept = [&](char c) {
        const bool found = pos < text.size() && text[pos] == c;
        pos += found ? 1U : 0U;
        return found;
    };

    const ::std::uint64_t sign = accept('-') ? kBinary64.sign : 0U;
    const ::std::string_view whole = digits();
    if (whole.empty() || (whole.size() > 1 && whole.front() == '0')) {
        return false;
    }
    ::std::string_view fraction;
    if (accept('.')) {
        fraction = digits();
        if (fraction.empty()) {
            return false;
        }
    }
    ::std::int64_t exponent = 0;
    if (accept('e') || accept('E')) {
        const bool negative = accept('-');
        if (!negative) {
            accept('+');
        }
        const ::std::string_view power = digits();
        if (power.empty()) {
            return false;
        }
        // Far beyond the length of any text, and far from overflow.
        constexpr ::std::int64_t kLimit = 1000000000000000000;
        for (const char c : power) {
            exponent = ::std::min(
                kLimit, ::std::min(exponent, kLimit / 10) * 10 +
                            static_cast<::std::int64_t>(digit_value(c)));
        }
        exponent = negative ? -exponent : exponent;
    }
    if (pos != text.size()) {
        return false;
    }

    // The number is 0.DIGITS * 10^point, where DIGITS starts with a nonzero
    // digit. A midpoint between two doubles has fewer than 800 digits, so the
    // digits after those only matter by not being all zero.
    constexpr ::std::size_t kMaxDigits = 800;
    ::std::string significant;
    ::std::int64_t point = static_cast<::std::int64_t>(whole.size()) + exponent;
    bool sticky = false;
    for (const ::std::string_view part : {whole, fraction}) {
        for (const char c : part) {
            if (significant.empty() && c == '0') {
                --point;
            } else if (significant.size() < kMaxDigits) {
                significant.push_back(c);
            } else {
                sticky = sticky || c != '0';
            }
        }
    }
    if (sticky) {
        significant.push_back('1');
    }

    ::std::uint64_t bits = 0;
    if (significant.empty() || point < -330) {
        bits = 0;
    } else if (point > 310) {
        bits = kBinary64.infinity;
    } else {
        BigUInt num = from_digits(significant);
        const ::std::int64_t scale =
            point - static_cast<::std::int64_t>(significant.size());
        if (scale >= 0) {
            num = mul(num, pow10(static_cast<::std::uint64_t>(scale)));
            bits = round_bits(num, 0, false, kBinary64);
        } else {
            const BigUInt den = pow10(static_cast<::std::uint64_t>(-scale));
            // Scale the numerator so that the quotient has at least 64 bits.
            const ::std::uint64_t want = bit_length(den) + 65U;
            const ::std::uint64_t have = bit_length(num);
            const ::std::uint64_t shift = want > have ? want - have : 0U;
            BigUInt q;
            BigUInt r;
            divmod(shl(num, shift), den, q, r);
            bits = round_bits(q, -static_cast<::std::int64_t>(shift),
                              !r.is_zero(), kBinary64);
        }
    }
    out = ::std::bit_cast<double>(bits | sign);
    return bits != kBinary64.infinity;
}

double to_double(const BigUInt &v) noexcept {
    return ::std::bit_cast<double>(round_bits(v, 0, false, kBinary64));
}

double to_double(const BigInt &v) noexcept {
    return ::std::bit_cast<double>(round_bits(v.mag, 0, false, kBinary64) |
                                   (v.negative ? kBinary64.sign : 0U));
}

float to_float(const BigUInt &v) noexcept {
    return ::std::bit_cast<float>(low(round_bits(v, 0, false, kBinary32)));
}

float to_float(const BigInt &v) noexcept {
    return ::std::bit_cast<float>(low(round_bits(v.mag, 0, false, kBinary32) |
                                      (v.negative ? kBinary32.sign : 0U)));
}

} // namespace bignum
} // namespace rt
} // namespace abi1
} // namespace leanfran
