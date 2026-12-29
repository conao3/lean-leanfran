#include "shared.hpp"
#include <optional>

namespace shop::inner {

// Only other functions call this one.
static std::int64_t square(std::int64_t value) { return value * value; }

LEANFRAN_MODEL() std::int64_t norm(std::int32_t x, std::int32_t y) {
    return square(x) + square(y);
}

} // namespace shop::inner

namespace shop {

std::int32_t declared_first(std::int32_t value) { return in_header(value) + 1; }

LEANFRAN_MODEL() std::int32_t add(std::int32_t a, std::int32_t b) {
    return a + b;
}
LEANFRAN_MODEL() std::int32_t arithmetic(std::int32_t a, std::int32_t b) {
    return (a - b) * 3 + a / b - a % b;
}
LEANFRAN_MODEL() std::uint32_t wrapping(std::uint32_t a, std::uint32_t b) {
    return -a + b * 3u - (a ^ b) + ~b;
}
LEANFRAN_MODEL()
std::uint32_t unsigned_division(std::uint32_t a, std::uint32_t b) {
    return a / b + a % b;
}
LEANFRAN_MODEL() std::int64_t negated(std::int64_t a) { return -a; }
LEANFRAN_MODEL() std::int32_t shift_left(std::int32_t a, std::int32_t n) {
    return a << n;
}
LEANFRAN_MODEL() std::int32_t shift_right(std::int32_t a, std::int8_t n) {
    return a >> n;
}
LEANFRAN_MODEL() std::uint64_t shift_unsigned(std::uint64_t a, std::uint8_t n) {
    return (a << n) | (a >> n);
}
LEANFRAN_MODEL() std::int32_t bits(std::int32_t a, std::int32_t b) {
    return ((a & b) | (a ^ 0x0f0f)) & ~b;
}

// Operands of less than 32 bits have the type int.
LEANFRAN_MODEL() std::int32_t promoted(std::uint8_t a, std::int8_t b) {
    return a * b - (a << 3) + ~a;
}
LEANFRAN_MODEL()
std::int32_t promoted_overflow(std::uint16_t a, std::uint16_t b) {
    return a * b;
}
LEANFRAN_MODEL() std::int8_t narrow(std::int32_t a) {
    return static_cast<std::int8_t>(a);
}
LEANFRAN_MODEL() std::uint16_t narrow_unsigned(std::int64_t a) {
    return std::uint16_t(a);
}
LEANFRAN_MODEL() std::int64_t mixed(std::int32_t a, std::uint32_t b) {
    return static_cast<std::int64_t>(a + b);
}
LEANFRAN_MODEL() bool mixed_less(std::int32_t a, std::uint32_t b) {
    return static_cast<std::uint32_t>(a) < b;
}
LEANFRAN_MODEL() bool to_bool(std::int64_t a) { return static_cast<bool>(a); }
LEANFRAN_MODEL() std::int32_t from_bool(bool a, bool b) {
    return a + b * 2 + static_cast<std::int32_t>(a == b);
}
LEANFRAN_MODEL() bool bool_bits(bool a, bool b) {
    return ((a & b) ^ (a | b)) != 0;
}
LEANFRAN_MODEL() std::size_t sizes(std::size_t a, std::ptrdiff_t b) {
    return a * capacity + static_cast<std::size_t>(b);
}
LEANFRAN_MODEL() std::ptrdiff_t difference(std::ptrdiff_t a, std::ptrdiff_t b) {
    return a - b;
}

LEANFRAN_MODEL() bool compare(std::int32_t a, std::int32_t b) {
    return (a < b && b != 0) || (a >= b && !(a == 7)) || a > 100 || a <= -100;
}
LEANFRAN_MODEL() bool guarded(std::int32_t a, std::int32_t b) {
    return b != 0 && a / b > 1;
}
LEANFRAN_MODEL() bool either(std::int32_t a, std::int32_t b) {
    return b == 0 || a % b == 0;
}
LEANFRAN_MODEL() std::int32_t choose(std::int32_t a, std::int32_t b) {
    return a > b ? a - b : (a == b ? 0 : b);
}
LEANFRAN_MODEL() std::int32_t choose_condition(std::int32_t a, std::int32_t b) {
    return a / b > 1 ? 1 : 2;
}

LEANFRAN_MODEL() Grade next_grade(Grade grade) {
    if (grade == Grade::low)
        return Grade::middle;
    if (grade < Grade::high)
        return Grade::high;
    return Grade::top;
}
LEANFRAN_MODEL() std::uint8_t grade_value(Grade grade) {
    return static_cast<std::uint8_t>(grade);
}
LEANFRAN_MODEL() Grade grade_of(std::int32_t value) {
    return static_cast<Grade>(value);
}
LEANFRAN_MODEL() Signed signed_enum(Signed value) {
    return value == Signed::minimum ? Signed::one : value;
}
LEANFRAN_MODEL() std::int32_t constants() { return enabled ? limit : 0; }
static std::optional<std::int32_t> lookup(std::int32_t key) {
    switch (key) {
    case -1:
    case 0:
        return std::nullopt;
    default:
        return key;
    }
}

LEANFRAN_MODEL()
std::int32_t selected(std::int32_t key, std::int32_t fallback) {
    std::optional<std::int32_t> value = lookup(key);
    if (value.has_value())
        return *value;
    return value.value_or(fallback);
}

LEANFRAN_MODEL() std::uint32_t classify(Mode mode, std::uint32_t value) {
    switch (mode) {
    case Mode::on:
        value += 3u;
        break;
    default:
        value = 0;
    }
    return value;
}

LEANFRAN_MODEL() Mode switched(Mode mode) {
    return is_on(mode) ? Mode::off : v2::Mode::on;
}

LEANFRAN_MODEL() std::int32_t clamp(std::int64_t value) {
    if (value > INT32_MAX) {
        return INT32_MAX;
    } else if (value < INT32_MIN)
        return INT32_MIN;
    else
        return static_cast<std::int32_t>(value);
}
LEANFRAN_MODEL() bool at_limits(std::int64_t a, std::uint64_t b) {
    return a == INT64_MIN || a == INT64_MAX || b == UINT64_MAX ||
           b == SIZE_MAX - 1 || a == PTRDIFF_MIN + 1 || a == INT8_MIN;
}

LEANFRAN_MODEL() std::int32_t locals(std::int32_t a) {
    const std::int32_t b{a}, c = 3;
    std::int32_t d(b), e{};
    std::int16_t f = static_cast<std::int16_t>(d);
    constexpr std::int32_t g = 5;
    [[maybe_unused]] bool unused = true;
    {
        std::int32_t d = f + 1;
        e += d;
    }
    static_assert(limit > 0);
    d = e;
    return b - c + d - e + g + std::int32_t{2} + std::int32_t();
}
LEANFRAN_MODEL() std::int32_t assignments(std::int32_t a, std::int8_t b) {
    a += 5;
    a -= b;
    a *= 2;
    a /= 3;
    a %= 1000;
    a <<= 2;
    a >>= 1;
    a &= 0xffff;
    a |= 1;
    a ^= b;
    b += 100;
    b <<= 1;
    ++b;
    b--;
    bool c = true;
    c &= a > 0;
    return a + b + c;
}
LEANFRAN_MODEL() std::int8_t narrow_step(std::int8_t a) {
    a++;
    return a;
}
LEANFRAN_MODEL() std::uint8_t narrow_step_down(std::uint8_t a) { return --a; }

LEANFRAN_MODEL() std::int32_t effects(std::int32_t a, std::int32_t b) {
    std::int32_t c = a++;
    std::int32_t d = ++b + c--;
    return d + a * 2 + b * 3 + c * 5;
}
LEANFRAN_MODEL() std::int32_t effects_chained(std::int32_t a) {
    std::int32_t b = 0, c = 1;
    a = b = c = a + 1;
    a = (b += 2) - (c *= 3);
    return a + b + c;
}
LEANFRAN_MODEL()
std::int32_t effects_short_circuit(std::int32_t a, std::int32_t b) {
    std::int32_t steps = 0;
    if (a > 0 && (steps = b) > 3)
        steps += 10;
    if (a < 5 || ++b > 0)
        steps += 100;
    bool both = steps < 50 && (steps = 200) > 0 && steps == 200;
    std::int32_t chosen = both ? b++ : (a = 7);
    return steps + a + b + chosen;
}

LEANFRAN_MODEL() std::int32_t sum_to(std::uint8_t n) {
    std::int32_t total = 0;
    for (std::int32_t i = 1; i <= n; ++i)
        total += i;
    return total;
}
LEANFRAN_MODEL() std::int32_t loop_control(std::int8_t n) {
    std::int32_t total = 0;
    for (std::int32_t i = 0; i < n; i++) {
        if (i % 3 == 0)
            continue;
        if (i > 60)
            break;
        for (std::int32_t j = i; j > 0; j -= 7) {
            if (j == 11)
                return total;
            total += j;
        }
    }
    return total;
}
LEANFRAN_MODEL() std::uint32_t gcd(std::uint32_t a, std::uint32_t b) {
    while (b != 0) {
        const std::uint32_t r = a % b;
        a = b;
        b = r;
    }
    return a;
}
LEANFRAN_MODEL() std::int32_t digits(std::uint64_t n) {
    std::int32_t count = 0;
    do {
        count++;
        if (count == 15)
            continue;
        n /= 10;
    } while (n > 0);
    return count;
}
LEANFRAN_MODEL() std::int32_t condition_effects(std::int32_t n) {
    std::int32_t steps = 0;
    while ((n /= 2) != 0)
        ++steps;
    for (; steps++ < 5;)
        n += steps;
    for (std::int32_t i = 0, j = 10;; ++i) {
        if (i >= (j -= 3))
            return steps + n + j;
    }
}
LEANFRAN_MODEL() std::int32_t endless(std::uint8_t n) {
    for (;;) {
        if (n == 0)
            break;
        n = n & (n - 1);
    }
    while (true) {
        if (n++ == 3) [[likely]]
            return n;
    }
}
LEANFRAN_MODEL() std::int32_t missing_return(std::int32_t a) {
    if (a > 0)
        return a;
}
LEANFRAN_MODEL()
constexpr auto trailing(const std::int32_t a, std::int32_t) noexcept
    -> std::int32_t {
    return +a;
}
[[nodiscard]] LEANFRAN_MODEL() inline std::int32_t
    inside_calls(std::int32_t a) {
    return add(trailing(a, a), clamp(inner::norm(a, 1))) + choose(a, 4);
}

// The names of the translation and of Lean.
LEANFRAN_MODEL()
std::int32_t names(std::int32_t Int32, bool def, std::int32_t Cpp) {
    std::int32_t Bool = Int32;
    std::int32_t fun = def ? Bool : Cpp;
    return fun;
}

} // namespace shop
