// Big numbers, names, debugging, the platform and unsupported functions.

#include "leanfran/detail/misc.hpp"
#include "leanfran/detail/nat.hpp"
#include "leanfran/detail/string.hpp"

#include <bit>
#include <chrono>
#include <cstdio>
#include <thread>

namespace leanfran {
inline namespace abi1 {
namespace rt {

/* Nat */

namespace {

// The value of a borrowed number without a copy of a big one.
class NatRef {
  public:
    explicit NatRef(Obj o)
        : small_(lean_is_scalar(o) ? bignum::from_u64(lean_unbox(o))
                                   : bignum::BigUInt{}),
          value_(lean_is_scalar(o) ? &small_ : &bignum_value(o).mag) {}
    NatRef(const NatRef &) = delete;
    NatRef &operator=(const NatRef &) = delete;
    const bignum::BigUInt &operator*() const noexcept { return *value_; }

  private:
    bignum::BigUInt small_;
    const bignum::BigUInt *value_;
};

class IntRef {
  public:
    explicit IntRef(Obj o)
        : small_(lean_is_scalar(o) ? bignum::from_i64(scalar_to_int64(o))
                                   : bignum::BigInt{}),
          value_(lean_is_scalar(o) ? &small_ : &bignum_value(o)) {}
    IntRef(const IntRef &) = delete;
    IntRef &operator=(const IntRef &) = delete;
    const bignum::BigInt &operator*() const noexcept { return *value_; }

  private:
    bignum::BigInt small_;
    const bignum::BigInt *value_;
};

bool is_zero(Obj o) noexcept { return lean_is_scalar(o) && lean_unbox(o) == 0; }

} // namespace

Obj mk_nat(bignum::BigUInt &&v) noexcept {
    ::std::uint64_t small = 0;
    if (bignum::to_u64(v, small) && small <= kMaxSmallNat) {
        return lean_box(small);
    }
    return alloc_bignum(bignum::BigInt{false, ::std::move(v)});
}

Obj mk_int(bignum::BigInt &&v) noexcept {
    ::std::int64_t small = 0;
    if (bignum::to_i64(v, small) && INT32_MIN <= small && small <= INT32_MAX) {
        return lean_box(static_cast<::std::size_t>(small));
    }
    return alloc_bignum(::std::move(v));
}

bignum::BigUInt nat_value(Obj o) { return *NatRef(o); }
bignum::BigInt int_value(Obj o) { return *IntRef(o); }

Obj nat_literal(::std::string_view digits) noexcept {
    bignum::BigUInt v;
    if (!bignum::parse_nat(digits, v)) {
        internal_panic("invalid number literal");
    }
    return mk_nat(::std::move(v));
}

Obj nat_big_of_u64(::std::uint64_t v) noexcept {
    return alloc_bignum(bignum::BigInt{false, bignum::from_u64(v)});
}

::std::uint64_t big_low_word(Obj o) noexcept {
    const bignum::BigInt &v = bignum_value(o);
    ::std::uint64_t r = 0;
    if (!v.mag.limbs.empty()) {
        r = v.mag.limbs[0];
    }
    if (v.mag.limbs.size() > 1) {
        r |= ::std::uint64_t{v.mag.limbs[1]} << 32U;
    }
    return v.negative ? 0U - r : r;
}

Obj nat_big_add(Obj a, Obj b) noexcept {
    return mk_nat(bignum::add(*NatRef(a), *NatRef(b)));
}
Obj nat_big_sub(Obj a, Obj b) noexcept {
    return mk_nat(bignum::sub_trunc(*NatRef(a), *NatRef(b)));
}
Obj nat_big_mul(Obj a, Obj b) noexcept {
    return mk_nat(bignum::mul(*NatRef(a), *NatRef(b)));
}

namespace {

void nat_divmod(Obj a, Obj b, bignum::BigUInt &q, bignum::BigUInt &r) {
    bignum::divmod(*NatRef(a), *NatRef(b), q, r);
}

} // namespace

Obj nat_big_div(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        return b;
    }
    bignum::BigUInt q;
    bignum::BigUInt r;
    nat_divmod(a, b, q, r);
    return mk_nat(::std::move(q));
}
Obj nat_big_mod(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        lean_inc(a);
        return a;
    }
    bignum::BigUInt q;
    bignum::BigUInt r;
    nat_divmod(a, b, q, r);
    return mk_nat(::std::move(r));
}
int nat_big_cmp(Obj a, Obj b) noexcept {
    return bignum::cmp(*NatRef(a), *NatRef(b));
}

Obj lean_nat_land(Obj a, Obj b) noexcept {
    return both_scalar(a, b) ? Obj{a.bits & b.bits}
                             : mk_nat(bignum::bit_and(*NatRef(a), *NatRef(b)));
}
Obj lean_nat_lor(Obj a, Obj b) noexcept {
    return both_scalar(a, b) ? Obj{a.bits | b.bits}
                             : mk_nat(bignum::bit_or(*NatRef(a), *NatRef(b)));
}
Obj lean_nat_lxor(Obj a, Obj b) noexcept {
    return both_scalar(a, b) ? lean_box(lean_unbox(a) ^ lean_unbox(b))
                             : mk_nat(bignum::bit_xor(*NatRef(a), *NatRef(b)));
}

Obj lean_nat_shiftl(Obj a, Obj b) noexcept {
    if (is_zero(a)) {
        return a;
    }
    if (!lean_is_scalar(b) || lean_unbox(b) > UINT32_MAX) {
        internal_panic("Nat.shiftl exponent is too big");
    }
    const ::std::size_t n = lean_unbox(b);
    if (lean_is_scalar(a)) {
        const ::std::size_t v = lean_unbox(a);
        if (n < static_cast<::std::size_t>(::std::countl_zero(v))) {
            return lean_usize_to_nat(v << n);
        }
    }
    return mk_nat(bignum::shl(*NatRef(a), n));
}
Obj lean_nat_shiftr(Obj a, Obj b) noexcept {
    if (!lean_is_scalar(b)) {
        return lean_box(0);
    }
    const ::std::size_t n = lean_unbox(b);
    if (lean_is_scalar(a)) {
        return lean_box(n < 64 ? lean_unbox(a) >> n : 0);
    }
    return mk_nat(bignum::shr(*NatRef(a), n));
}

Obj lean_nat_pow(Obj a, Obj b) noexcept {
    if (!lean_is_scalar(b) || lean_unbox(b) > UINT32_MAX) {
        if (lean_is_scalar(a) && lean_unbox(a) < 2) {
            return a;
        }
        internal_panic("Nat.pow exponent is too big");
    }
    ::std::size_t exp = lean_unbox(b);
    if (lean_is_scalar(a)) {
        ::std::size_t base = lean_unbox(a);
        ::std::size_t r = 1;
        bool fits = true;
        while (exp != 0 && fits) {
            if ((exp & 1U) != 0) {
                fits = !__builtin_mul_overflow(r, base, &r);
            }
            exp >>= 1U;
            if (exp != 0 && fits) {
                fits = !__builtin_mul_overflow(base, base, &base);
            }
        }
        if (fits) {
            return lean_usize_to_nat(r);
        }
    }
    return mk_nat(bignum::pow(*NatRef(a), lean_unbox(b)));
}

Obj lean_nat_powmod(Obj base, Obj exp, Obj modulus) noexcept {
    if (is_zero(modulus)) {
        return lean_nat_pow(base, exp);
    }
    const NatRef m(modulus);
    const NatRef e(exp);
    const auto reduce = [&m](const bignum::BigUInt &v) {
        bignum::BigUInt q;
        bignum::BigUInt r;
        bignum::divmod(v, *m, q, r);
        return r;
    };
    bignum::BigUInt b = reduce(*NatRef(base));
    bignum::BigUInt r = reduce(bignum::from_u64(1));
    for (const ::std::uint32_t limb : (*e).limbs) {
        for (unsigned i = 0; i < 32; ++i) {
            if (((limb >> i) & 1U) != 0) {
                r = reduce(bignum::mul(r, b));
            }
            b = reduce(bignum::mul(b, b));
        }
    }
    return mk_nat(::std::move(r));
}

Obj lean_nat_gcd(Obj a, Obj b) noexcept {
    if (both_scalar(a, b)) {
        ::std::size_t x = lean_unbox(a);
        ::std::size_t y = lean_unbox(b);
        while (y != 0) {
            x = ::std::exchange(y, x % y);
        }
        return lean_box(x);
    }
    return mk_nat(bignum::gcd(nat_value(a), nat_value(b)));
}

Obj lean_nat_log2(Obj a) noexcept {
    if (lean_is_scalar(a)) {
        const ::std::size_t v = lean_unbox(a);
        return lean_box(
            v == 0 ? 0 : static_cast<::std::size_t>(::std::bit_width(v)) - 1);
    }
    return lean_box(bignum::log2(*NatRef(a)));
}

/* Int */

Obj int_big_of_i64(::std::int64_t v) noexcept {
    return alloc_bignum(bignum::from_i64(v));
}
Obj int_big_neg(Obj a) noexcept { return mk_int(bignum::neg(*IntRef(a))); }
Obj int_big_add(Obj a, Obj b) noexcept {
    return mk_int(bignum::add(*IntRef(a), *IntRef(b)));
}
Obj int_big_sub(Obj a, Obj b) noexcept {
    return mk_int(bignum::sub(*IntRef(a), *IntRef(b)));
}
Obj int_big_mul(Obj a, Obj b) noexcept {
    return mk_int(bignum::mul(*IntRef(a), *IntRef(b)));
}
int int_big_cmp(Obj a, Obj b) noexcept {
    return bignum::cmp(*IntRef(a), *IntRef(b));
}

Obj lean_int_neg_succ_of_nat(Obj a) noexcept {
    const Obj n = lean_nat_to_int(lean_nat_succ(a));
    lean_dec(a);
    const Obj r = lean_int_neg(n);
    lean_dec(n);
    return r;
}

Obj lean_nat_abs(Obj a) noexcept {
    if (lean_is_scalar(a)) {
        const ::std::int64_t v = scalar_to_int64(a);
        return lean_box(static_cast<::std::size_t>(v < 0 ? -v : v));
    }
    bignum::BigUInt mag = bignum_value(a).mag;
    return mk_nat(::std::move(mag));
}

Obj lean_int_div(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        return b;
    }
    if (both_scalar(a, b)) {
        return int64_to_int(scalar_to_int64(a) / scalar_to_int64(b));
    }
    return mk_int(bignum::tdiv(*IntRef(a), *IntRef(b)));
}
Obj lean_int_div_exact(Obj a, Obj b) noexcept { return lean_int_div(a, b); }
Obj lean_int_mod(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        lean_inc(a);
        return a;
    }
    if (both_scalar(a, b)) {
        return int64_to_int(scalar_to_int64(a) % scalar_to_int64(b));
    }
    return mk_int(bignum::tmod(*IntRef(a), *IntRef(b)));
}
Obj lean_int_ediv(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        return b;
    }
    if (both_scalar(a, b)) {
        const ::std::int64_t n = scalar_to_int64(a);
        const ::std::int64_t d = scalar_to_int64(b);
        const ::std::int64_t round = n % d < 0 ? (d > 0 ? 1 : -1) : 0;
        return int64_to_int(n / d - round);
    }
    return mk_int(bignum::ediv(*IntRef(a), *IntRef(b)));
}
Obj lean_int_emod(Obj a, Obj b) noexcept {
    if (is_zero(b)) {
        lean_inc(a);
        return a;
    }
    if (both_scalar(a, b)) {
        const ::std::int64_t d = scalar_to_int64(b);
        const ::std::int64_t r = scalar_to_int64(a) % d;
        return int64_to_int(r < 0 ? r + (d > 0 ? d : -d) : r);
    }
    return mk_int(bignum::emod(*IntRef(a), *IntRef(b)));
}

/* Panics and debugging */

namespace {

void print_error_line(::std::string_view text) noexcept {
    ::std::fwrite(text.data(), 1, text.size(), stderr);
    ::std::fputc('\n', stderr);
    ::std::fflush(stderr);
}

} // namespace

Obj lean_panic_fn(Obj default_value, Obj message) noexcept {
    report_panic(string_view_of(message));
    lean_dec(message);
    return default_value;
}
Obj lean_panic_fn_borrowed(Obj default_value, Obj message) noexcept {
    lean_inc(default_value);
    return lean_panic_fn(default_value, message);
}
Obj lean_sorry(::std::uint8_t) noexcept { internal_panic("executed 'sorry'"); }

Obj lean_dbg_trace(Obj message, Obj f) noexcept {
    print_error_line(string_view_of(message));
    lean_dec(message);
    return apply(f, {lean_box(0)});
}
Obj lean_dbg_sleep(::std::uint32_t ms, Obj f) noexcept {
    ::std::this_thread::sleep_for(::std::chrono::milliseconds(ms));
    return apply(f, {lean_box(0)});
}
Obj lean_dbg_stack_trace(Obj f) noexcept { return apply(f, {lean_box(0)}); }
Obj lean_dbg_trace_if_shared(Obj message, Obj a) noexcept {
    if (!lean_is_scalar(a) && !lean_is_exclusive(a)) {
        ::std::fputs("shared RC ", stderr);
        print_error_line(string_view_of(message));
    }
    return a;
}

/* Names */

::std::uint8_t lean_name_eq(Obj a, Obj b) noexcept {
    // `Name.str` is constructor 1 and `Name.num` is constructor 2.
    while (!same(a, b)) {
        if (lean_is_scalar(a) || lean_is_scalar(b) ||
            lean_obj_tag(a) != lean_obj_tag(b)) {
            return 0;
        }
        const Obj x = lean_ctor_get(a, 1);
        const Obj y = lean_ctor_get(b, 1);
        if ((lean_obj_tag(a) == 1 ? lean_string_dec_eq(x, y)
                                  : lean_nat_dec_eq(x, y)) == 0) {
            return 0;
        }
        a = lean_ctor_get(a, 0);
        b = lean_ctor_get(b, 0);
    }
    return 1;
}

/* The platform */

#if defined(_WIN32)
#define LEANFRAN_OS_WINDOWS 1
#define LEANFRAN_OS_NAME "windows"
#elif defined(__APPLE__)
#define LEANFRAN_OS_OSX 1
#define LEANFRAN_OS_NAME "apple-darwin"
#elif defined(__EMSCRIPTEN__)
#define LEANFRAN_OS_EMSCRIPTEN 1
#define LEANFRAN_OS_NAME "unknown-emscripten"
#elif defined(__linux__)
#define LEANFRAN_OS_LINUX 1
#define LEANFRAN_OS_NAME "unknown-linux-gnu"
#else
#define LEANFRAN_OS_NAME "unknown"
#endif
#ifndef LEANFRAN_OS_WINDOWS
#define LEANFRAN_OS_WINDOWS 0
#endif
#ifndef LEANFRAN_OS_OSX
#define LEANFRAN_OS_OSX 0
#endif
#ifndef LEANFRAN_OS_EMSCRIPTEN
#define LEANFRAN_OS_EMSCRIPTEN 0
#endif
#ifndef LEANFRAN_OS_LINUX
#define LEANFRAN_OS_LINUX 0
#endif

#if defined(__x86_64__)
#define LEANFRAN_ARCH_NAME "x86_64-"
#elif defined(__APPLE__) && defined(__aarch64__)
#define LEANFRAN_ARCH_NAME "arm64-"
#elif defined(__aarch64__)
#define LEANFRAN_ARCH_NAME "aarch64-"
#else
#define LEANFRAN_ARCH_NAME "unknown-"
#endif

::std::uint8_t lean_system_platform_windows(Obj) noexcept {
    return LEANFRAN_OS_WINDOWS;
}
::std::uint8_t lean_system_platform_osx(Obj) noexcept {
    return LEANFRAN_OS_OSX;
}
::std::uint8_t lean_system_platform_linux(Obj) noexcept {
    return LEANFRAN_OS_LINUX;
}
::std::uint8_t lean_system_platform_emscripten(Obj) noexcept {
    return LEANFRAN_OS_EMSCRIPTEN;
}
Obj lean_system_platform_target(Obj) noexcept {
    return mk_string(LEANFRAN_ARCH_NAME LEANFRAN_OS_NAME);
}
::std::uint32_t lean_internal_get_hardware_concurrency(Obj) noexcept {
    return ::std::thread::hardware_concurrency();
}

/* Tasks, promises and child processes */

Obj lean_task_spawn(Obj, Obj) noexcept { unsupported("Task.spawn"); }
Obj lean_task_map(Obj, Obj, Obj, ::std::uint8_t) noexcept {
    unsupported("Task.map");
}
Obj lean_task_bind(Obj, Obj, Obj, ::std::uint8_t) noexcept {
    unsupported("Task.bind");
}
Obj lean_io_as_task(Obj, Obj) noexcept { unsupported("IO.asTask"); }
Obj lean_io_map_task(Obj, Obj, Obj, ::std::uint8_t) noexcept {
    unsupported("IO.mapTask");
}
Obj lean_io_bind_task(Obj, Obj, Obj, ::std::uint8_t) noexcept {
    unsupported("IO.bindTask");
}
Obj lean_io_cancel(Obj) noexcept { unsupported("IO.cancel"); }
::std::uint8_t lean_io_check_canceled() noexcept {
    unsupported("IO.checkCanceled");
}
::std::uint8_t lean_io_get_task_state(Obj) noexcept {
    unsupported("IO.getTaskState");
}
Obj lean_io_wait(Obj) noexcept { unsupported("IO.wait"); }
Obj lean_io_wait_any(Obj) noexcept { unsupported("IO.waitAny"); }
Obj lean_io_promise_new() noexcept { unsupported("IO.Promise.new"); }
Obj lean_io_promise_resolve(Obj, Obj) noexcept {
    unsupported("IO.Promise.resolve");
}
Obj lean_io_promise_result_opt(Obj) noexcept {
    unsupported("IO.Promise.result?");
}
Obj lean_option_get_or_block(Obj) noexcept {
    unsupported("IO.Promise.result!");
}
Obj lean_io_process_spawn(Obj) noexcept { unsupported("IO.Process.spawn"); }
Obj lean_io_process_child_wait(Obj, Obj) noexcept {
    unsupported("IO.Process.Child.wait");
}
Obj lean_io_process_child_try_wait(Obj, Obj) noexcept {
    unsupported("IO.Process.Child.tryWait");
}
Obj lean_io_process_child_kill(Obj, Obj) noexcept {
    unsupported("IO.Process.Child.kill");
}
Obj lean_io_process_child_take_stdin(Obj, Obj) noexcept {
    unsupported("IO.Process.Child.takeStdin");
}
::std::uint32_t lean_io_process_child_pid(Obj, Obj) noexcept {
    unsupported("IO.Process.Child.pid");
}
Obj lean_io_process_get_current_dir() noexcept {
    unsupported("IO.Process.getCurrentDir");
}
Obj lean_io_process_set_current_dir(Obj) noexcept {
    unsupported("IO.Process.setCurrentDir");
}
::std::uint32_t lean_io_process_get_pid() noexcept {
    unsupported("IO.Process.getPID");
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
