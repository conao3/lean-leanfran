// `Float` and `Float32`: text, exponents and mantissas.

#ifdef __FAST_MATH__
#error "leanfran-cpp requires IEEE 754 arithmetic; compile without -ffast-math"
#endif
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif

#include "leanfran/detail/float.hpp"

#include "leanfran/detail/string.hpp"

#include <charconv>
#include <limits>

namespace leanfran {
inline namespace abi1 {
namespace rt {

namespace {

// The format of `%f`: six digits after the decimal point.
Obj to_text(double a) noexcept {
    if (a != a) {
        return mk_string("NaN", 3);
    }
    if (::std::isinf(a)) {
        return a > 0 ? mk_string("inf", 3) : mk_string("-inf", 4);
    }
    // A sign, 309 digits, the point and six digits.
    char buffer[320];
    const ::std::to_chars_result r = ::std::to_chars(
        buffer, buffer + sizeof(buffer), a, ::std::chars_format::fixed, 6);
    const auto size = static_cast<::std::size_t>(r.ptr - buffer);
    return mk_string({buffer, size}, size);
}

template <class F> F scale(F a, Obj exp) noexcept {
    if (lean_is_scalar(exp)) {
        return ::std::scalbn(a, static_cast<int>(scalar_to_int64(exp)));
    }
    // Lean does not keep the sign of a zero here.
    if (bignum_value(exp).negative || a == 0) {
        return 0;
    }
    return a * ::std::numeric_limits<F>::infinity();
}

template <class F> Obj split(F a) noexcept {
    int exp = 0;
    const F mantissa = ::std::frexp(a, &exp);
    return mk_ctor2(0, box_scalar(mantissa),
                    ::std::isfinite(a) ? int64_to_int(exp) : lean_box(0));
}

} // namespace

Obj lean_float_to_string(double a) noexcept { return to_text(a); }
Obj lean_float32_to_string(float a) noexcept { return to_text(double{a}); }
double lean_float_scaleb(double a, Obj exp) noexcept { return scale(a, exp); }
float lean_float32_scaleb(float a, Obj exp) noexcept { return scale(a, exp); }
Obj lean_float_frexp(double a) noexcept { return split(a); }
Obj lean_float32_frexp(float a) noexcept { return split(a); }

} // namespace rt
} // namespace abi1
} // namespace leanfran
