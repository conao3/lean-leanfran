#ifndef LEANFRAN_CPP_TESTING_HPP
#define LEANFRAN_CPP_TESTING_HPP

// The random tests of the functions with LEANFRAN_MODEL. The generated file
// `leanfran_model_test.cpp` calls them. They need fork, so a POSIX system.
//
// Each search and each candidate of a smaller input runs in a child process.
// With LEANFRAN_MODEL_ISOLATE=0 all of them run in this process, for tools such
// as LeakSanitizer that report at its normal exit.

#include <leanfran/rt.hpp>
#include <leanfran/types.hpp>

#include <array>
#include <cerrno>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

namespace leanfran {
inline namespace abi1 {
namespace testing {

// Stands for a Lean function that the generated code cannot offer.
struct NoSpec {
    const char *reason;
};

// The names of the types of a function, such as `std::size_t`. The compiler
// cannot tell `std::size_t` from `std::uint64_t` on some systems, and their
// Lean types differ. An enumeration has the name of its underlying type.
struct Types {
    const char *result = nullptr;
    ::std::vector<const char *> params{};
};

template <class Spec> struct Check {
    const char *label;
    // Null for `refines`.
    const char *predicate;
    Spec spec;
    Types types;
};

struct NoRequires {};

template <class Spec> struct Requires {
    Spec spec;
    Types types;
};

template <class R, class... A>
Requires<R (*)(A...)> requires_(R (*spec)(A...), Types types = {}) {
    return {spec, ::std::move(types)};
}
inline Requires<NoSpec> requires_(NoSpec spec) { return {spec, {}}; }

template <class R, class... A>
Check<R (*)(A...)> refines(R (*spec)(A...), Types types = {}) {
    return {"refines", nullptr, spec, ::std::move(types)};
}
inline Check<NoSpec> refines(NoSpec spec) {
    return {"refines", nullptr, spec, {}};
}

template <class R, class... A>
Check<R (*)(A...)> ensures(const char *label, const char *predicate,
                           R (*spec)(A...), Types types = {}) {
    return {label, predicate, spec, ::std::move(types)};
}
inline Check<NoSpec> ensures(const char *label, const char *predicate,
                             NoSpec spec) {
    return {label, predicate, spec, {}};
}

namespace internal {

inline constexpr unsigned kSeconds = 10;
inline constexpr ::std::size_t kShrinkCalls = 1000;
inline constexpr ::std::size_t kShrinkInputs = 10000;
inline constexpr ::std::size_t kShrinkTimeouts = 3;

/* Numbers */

inline ::std::uint64_t mix(::std::uint64_t z) noexcept {
    z = (z ^ (z >> 30U)) * 0xbf58476d1ce4e5b9U;
    z = (z ^ (z >> 27U)) * 0x94d049bb133111ebU;
    return z ^ (z >> 31U);
}

// The input of an attempt depends on the seed, the number of the function and
// the number of the attempt only.
class Random {
  public:
    Random(::std::uint64_t seed, ::std::uint64_t function,
           ::std::uint64_t attempt) noexcept
        : state_(mix(mix(mix(seed + kStep) ^ (function + kStep)) ^
                     (attempt + kStep))) {}

    ::std::uint64_t next() noexcept { return mix(state_ += kStep); }

  private:
    static constexpr ::std::uint64_t kStep = 0x9e3779b97f4a7c15U;
    ::std::uint64_t state_;
};

/* Types of parameters and results */

// The type of `<cstdint>` with a size and a sign.
template <::std::size_t Size, bool Signed> struct Fixed;
template <> struct Fixed<1, true> {
    using Type = ::std::int8_t;
};
template <> struct Fixed<2, true> {
    using Type = ::std::int16_t;
};
template <> struct Fixed<4, true> {
    using Type = ::std::int32_t;
};
template <> struct Fixed<8, true> {
    using Type = ::std::int64_t;
};
template <> struct Fixed<1, false> {
    using Type = ::std::uint8_t;
};
template <> struct Fixed<2, false> {
    using Type = ::std::uint16_t;
};
template <> struct Fixed<4, false> {
    using Type = ::std::uint32_t;
};
template <> struct Fixed<8, false> {
    using Type = ::std::uint64_t;
};

template <class T, bool = ::std::is_enum_v<T>> struct NumberOf {
    using Type = T;
};
// `std::size_t` is another type than `std::uint64_t` on macOS.
template <class T> struct NumberOf<T, true> {
    using Underlying = ::std::underlying_type_t<T>;
    using Type = ::std::conditional_t<
        ::std::is_same_v<Underlying, bool>, bool,
        typename Fixed<sizeof(T), ::std::is_signed_v<Underlying>>::Type>;
};
// The type in Lean of a value of the function. An enumeration has that of its
// underlying type.
template <class T> using Number = typename NumberOf<T>::Type;

template <class T>
inline constexpr bool is_number =
    ::std::is_integral_v<T> && sizeof(T) <= sizeof(::std::uint64_t);

template <class T> inline constexpr bool is_optional = false;
template <class T> inline constexpr bool is_optional<::std::optional<T>> = true;

template <class T>::std::string type_name() {
    if constexpr (is_optional<T>) {
        return "std::optional<" + type_name<typename T::value_type>() + ">";
    }
    if constexpr (::std::is_same_v<T, bool>) {
        return "bool";
    } else if constexpr (::std::is_same_v<T, ::std::size_t> &&
                         !::std::is_same_v<::std::size_t, ::std::uint64_t>) {
        return "std::size_t";
    } else if constexpr (::std::is_same_v<T, ::std::ptrdiff_t> &&
                         !::std::is_same_v<::std::ptrdiff_t, ::std::int64_t>) {
        return "std::ptrdiff_t";
    } else if constexpr (is_number<T>) {
        return ::std::string("std::") + (::std::is_signed_v<T> ? "" : "u") +
               "int" + ::std::to_string(sizeof(T) * 8) + "_t";
    } else if constexpr (::std::is_same_v<T, Nat>) {
        return "leanfran::Nat";
    } else if constexpr (::std::is_same_v<T, Int>) {
        return "leanfran::Int";
    } else {
        return "another type";
    }
}

template <class T>::std::string show(const T &value) {
    if constexpr (is_optional<T>) {
        return value ? show(*value) : "std::nullopt";
    }
    if constexpr (::std::is_enum_v<T>) {
        return show(static_cast<Number<T>>(value));
    } else if constexpr (::std::is_same_v<T, bool>) {
        return value ? "true" : "false";
    } else if constexpr (is_number<T>) {
        return ::std::to_string(value);
    } else if constexpr (::std::is_same_v<T, Nat> || ::std::is_same_v<T, Int>) {
        return value.to_string();
    } else {
        return "a value";
    }
}

template <class T> struct Boundary {
    static constexpr ::std::size_t kSize = 32;
    ::std::array<T, kSize> values{};
    ::std::size_t size = 0;

    constexpr void add(T value) {
        for (::std::size_t i = 0; i < size; ++i) {
            if (values[i] == value) {
                return;
            }
        }
        values[size++] = value;
    }
};

// The boundary values of a number, the smallest first.
template <class T> constexpr Boundary<T> boundary() {
    Boundary<T> out;
    if constexpr (is_optional<T>) {
        out.add(::std::nullopt);
        constexpr auto inner = boundary<typename T::value_type>();
        for (::std::size_t i = 0; i < inner.size; ++i) {
            out.add(inner.values[i]);
        }
    } else if constexpr (::std::is_same_v<T, bool>) {
        out.add(false);
        out.add(true);
    } else {
        constexpr T max = ::std::numeric_limits<T>::max();
        constexpr T min = ::std::numeric_limits<T>::min();
        const auto near = [&out](::std::uint64_t value) {
            if (value <= static_cast<::std::uint64_t>(max)) {
                out.add(static_cast<T>(value));
            }
        };
        out.add(T{0});
        out.add(T{1});
        if constexpr (::std::is_signed_v<T>) {
            out.add(static_cast<T>(-1));
        }
        out.add(T{2});
        if constexpr (::std::is_signed_v<T>) {
            out.add(static_cast<T>(-2));
            out.add(min);
            out.add(static_cast<T>(min + 1));
        }
        out.add(static_cast<T>(max - 1));
        out.add(max);
        out.add(static_cast<T>(max / 2));
        out.add(static_cast<T>(max / 2 + 1));
        for (unsigned bits = 7; bits < 64; bits = bits * 2 + 1) {
            for (unsigned width = bits; width <= bits + 1; ++width) {
                if (width < 64) {
                    near((::std::uint64_t{1} << width) - 1);
                    near(::std::uint64_t{1} << width);
                }
            }
        }
    }
    return out;
}

template <class T> inline constexpr Boundary<T> kBoundary = boundary<T>();

inline ::std::uint64_t cases(::std::uint64_t total,
                             ::std::uint64_t count) noexcept {
    return total > UINT64_MAX / count ? UINT64_MAX : total * count;
}

// `pick` counts through the combinations of the boundary values. Without it the
// value is random.
template <class T> T generate(Random &random, ::std::uint64_t *pick) {
    if constexpr (::std::is_enum_v<T>) {
        return static_cast<T>(generate<Number<T>>(random, pick));
    } else {
        constexpr const Boundary<T> &known = kBoundary<T>;
        if (pick != nullptr) {
            const ::std::uint64_t index = *pick % known.size;
            *pick /= known.size;
            return known.values[index];
        }
        const ::std::uint64_t bits = random.next();
        const ::std::uint64_t value = random.next();
        if constexpr (is_optional<T>) {
            if ((bits & 3U) == 0) {
                return ::std::nullopt;
            }
            return generate<typename T::value_type>(random, nullptr);
        } else if constexpr (::std::is_same_v<T, bool>) {
            return (bits & 1U) != 0;
        } else {
            switch (bits % 4) {
            case 0:
                return known.values[(bits >> 8U) % known.size];
            case 1:
                return static_cast<T>(static_cast<int>((bits >> 8U) % 33) -
                                      (::std::is_signed_v<T> ? 16 : 0));
            default:
                return static_cast<T>(value);
            }
        }
    }
}

// Whether the `n`th simpler number for a distance `size` from 0 exists.
inline bool closer(::std::uint64_t &size, ::std::uint64_t &n) noexcept {
    const ::std::uint64_t half = size / 2;
    for (::std::uint64_t step = half; step >= 8; step /= 2) {
        for (::std::uint64_t near = 0; near < 4; ++near) {
            if (n-- == 0) {
                size -= step - near;
                return true;
            }
        }
    }
    for (::std::uint64_t step = half < 7 ? half : 7; step > 0; --step) {
        if (n-- == 0) {
            size -= step;
            return true;
        }
    }
    return false;
}

// Replaces the value by the `n`th simpler one, or returns false.
template <class T> bool simplify(T &value, ::std::uint64_t n) {
    if constexpr (::std::is_enum_v<T>) {
        auto number = static_cast<Number<T>>(value);
        if (!simplify(number, n)) {
            return false;
        }
        value = static_cast<T>(number);
        return true;
    } else if constexpr (is_optional<T>) {
        if (!value) {
            return false;
        }
        if (n == 0) {
            value.reset();
            return true;
        }
        return simplify(*value, n - 1);
    } else {
        if (value == T{0}) {
            return false;
        }
        if (n-- == 0) {
            value = T{0};
            return true;
        }
        if constexpr (::std::is_same_v<T, bool>) {
            return false;
        } else {
            const bool negative = value < T{0};
            auto size = static_cast<::std::uint64_t>(value);
            if (negative) {
                size = 0 - size;
                if (value != ::std::numeric_limits<T>::min() && n-- == 0) {
                    value = static_cast<T>(-value);
                    return true;
                }
            }
            if (!closer(size, n)) {
                return false;
            }
            value = static_cast<T>(negative ? 0 - size : size);
            return true;
        }
    }
}

/* The state that a child process shares */

enum class Outcome : ::std::uint32_t { stopped, passed, rejected, failed };

struct State {
    static constexpr ::std::size_t kText = 512;
    using Text = char[kText];

    Outcome outcome;
    bool in_spec;
    bool spec_failed;
    bool call_failed;
    bool timed_out;
    ::std::uint64_t attempt;
    ::std::uint64_t accepted;
    ::std::uint64_t rejected;
    // The size of the log at the start of the current call.
    ::std::int64_t mark;
    Text label;
    // Empty for a mismatch.
    Text predicate;
    Text reason;
    Text expected;
    Text actual;
};
static_assert(::std::is_trivially_copyable_v<State>);

inline void put(State::Text &out, ::std::string_view text) noexcept {
    const ::std::size_t size =
        text.size() < State::kText ? text.size() : State::kText - 1;
    if (size != 0) {
        ::std::memcpy(out, text.data(), size);
    }
    out[size] = '\0';
}

// The text without addresses, which differ between runs.
inline ::std::string without_addresses(::std::string_view text) {
    constexpr ::std::string_view digits = "0123456789abcdefABCDEF";
    ::std::string out;
    while (!text.empty()) {
        if (text.substr(0, 2) == "0x" && text.size() > 2 &&
            digits.find(text[2]) != ::std::string_view::npos) {
            const ::std::size_t stop = text.find_first_not_of(digits, 2);
            out += "0x..";
            text = stop == ::std::string_view::npos ? "" : text.substr(stop);
        } else {
            out += text.front();
            text.remove_prefix(1);
        }
    }
    return out;
}

// The kind of a failure. The message of a sanitizer has the values of the
// input.
inline ::std::string without_numbers(::std::string_view text) {
    ::std::string out;
    for (const char c : text) {
        if (c != '-' && (c < '0' || c > '9')) {
            out += c;
        }
    }
    return out;
}

[[noreturn]] inline void fatal(const char *what) {
    const int error = errno;
    ::std::fprintf(stderr, "leanfran: the model test could not use %s: %s\n",
                   what, ::std::strerror(error));
    ::std::exit(2);
}

// `PANIC at <function> <module>:<line>:<column>: <message>`
inline ::std::string panic_reason(::std::string_view text) {
    const auto number = [&text](::std::size_t &at) {
        const ::std::size_t start = at;
        while (at < text.size() && text[at] >= '0' && text[at] <= '9') {
            ++at;
        }
        return at > start;
    };
    for (::std::size_t at = text.find(':'); at != ::std::string_view::npos;
         at = text.find(':', at + 1)) {
        ::std::size_t end = at + 1;
        if (!number(end) || end >= text.size() || text[end] != ':') {
            continue;
        }
        ++end;
        if (number(end) && text.substr(end, 2) == ": ") {
            text = text.substr(end + 2);
            break;
        }
    }
    return "panic: " + ::std::string(text);
}

inline ::std::string current_error() {
    try {
        throw;
    } catch (const ::std::exception &e) {
        return e.what();
    } catch (...) {
        return "an exception that is not a std::exception";
    }
}

/* Calls */

struct Options {
    ::std::uint64_t runs;
    ::std::uint64_t seed;
    bool isolate;
    int log;
};

// The start of a call, with a limit of time in a child process.
inline void begin(const Options &options, State &state, bool in_spec) {
    state.in_spec = in_spec;
    if (options.isolate) {
        state.mark = ::lseek(options.log, 0, SEEK_END);
        ::alarm(kSeconds);
    }
}

inline void end(const Options &options) {
    if (options.isolate) {
        ::alarm(0);
    }
}

template <class Spec> struct SpecTypes;
template <class R, class... A> struct SpecTypes<R (*)(A...)> {
    using Result = ::std::remove_cvref_t<R>;
    using Arguments = ::std::tuple<::std::remove_cvref_t<A>...>;
};

template <class Wanted, class Given>
void check_type(::std::string &problem, ::std::size_t i) {
    if constexpr (!::std::is_same_v<Wanted, Given>) {
        if (problem.empty()) {
            problem = "argument " + ::std::to_string(i + 1) + " has type " +
                      type_name<Given>() + ", the spec expects " +
                      type_name<Wanted>();
        }
    }
}

// Why the types of a function and of a spec differ, or an empty text. `given`
// are the arguments of the spec, with the type of the result that it computes.
inline ::std::string different_types(const Types &given, const Types &wanted) {
    if (wanted.result == nullptr) {
        return {};
    }
    const ::std::size_t count = given.params.size() < wanted.params.size()
                                    ? given.params.size()
                                    : wanted.params.size();
    for (::std::size_t i = 0; i < count; ++i) {
        if (::std::strcmp(given.params[i], wanted.params[i]) != 0) {
            return "argument " + ::std::to_string(i + 1) + " has type " +
                   given.params[i] + ", the spec expects " + wanted.params[i];
        }
    }
    if (given.result != nullptr &&
        ::std::strcmp(given.result, wanted.result) != 0) {
        return ::std::string("the result has type ") + given.result +
               ", the spec returns " + wanted.result;
    }
    return {};
}

// Calls a spec, whose failure is a result of the test. `Args` are numbers.
template <class Spec, class... Args>
auto call_spec(const Options &options, State &state, const char *label,
               const Spec &spec, const Types &given, const Types &wanted,
               const Args &...args) {
    put(state.label, label);
    const auto fail = [&state](::std::string_view reason) {
        state.spec_failed = true;
        put(state.reason, without_addresses(reason));
    };
    if constexpr (::std::is_same_v<Spec, NoSpec>) {
        fail(spec.reason);
        return ::std::optional<bool>();
    } else {
        using Types = SpecTypes<Spec>;
        using Result = typename Types::Result;
        using Given = ::std::tuple<Args...>;
        constexpr ::std::size_t count =
            ::std::tuple_size_v<typename Types::Arguments>;
        if constexpr (count != sizeof...(Args)) {
            fail("the spec takes " + ::std::to_string(count) + " argument" +
                 (count == 1 ? "" : "s") + ", not " +
                 ::std::to_string(sizeof...(Args)));
            return ::std::optional<Result>();
        } else if constexpr (!::std::is_same_v<typename Types::Arguments,
                                               Given>) {
            ::std::string problem = different_types(given, wanted);
            [&]<::std::size_t... I>(::std::index_sequence<I...>) {
                (check_type<
                     ::std::tuple_element_t<I, typename Types::Arguments>,
                     ::std::tuple_element_t<I, Given>>(problem, I),
                 ...);
            }(::std::index_sequence_for<Args...>());
            fail(problem);
            return ::std::optional<Result>();
        } else {
            if (const auto problem = different_types(given, wanted);
                !problem.empty()) {
                fail(problem);
                return ::std::optional<Result>();
            }
            begin(options, state, true);
            ::std::optional<Result> result;
            try {
                const rt::PanicCapture capture;
                result.emplace(spec(args...));
                if (const auto &message = capture.message()) {
                    result.reset();
                    fail(panic_reason(*message));
                }
            } catch (...) {
                result.reset();
                fail(current_error());
            }
            end(options);
            return result;
        }
    }
}

template <class R, class Requires, class Checks, class... A> struct Test {
    using Input = ::std::tuple<A...>;

    const char *id;
    ::std::uint64_t index;
    ::std::array<const char *, sizeof...(A)> names;
    Types types;
    R (*host)(A...);
    Requires requires_;
    Checks checks;

    static ::std::uint64_t boundary_cases() {
        ::std::uint64_t total = 1;
        ((total = cases(total, kBoundary<Number<A>>.size)), ...);
        return total;
    }

    // The combinations of the boundary values are the first inputs, half of
    // them at most.
    Input input(const Options &options, ::std::uint64_t attempt) const {
        Random random(options.seed, index, attempt);
        const ::std::uint64_t total = boundary_cases();
        ::std::uint64_t next = attempt;
        if (total > options.runs / 2 && attempt >= options.runs / 4) {
            next = attempt * 0x9e3779b97f4a7c15U % total;
        }
        ::std::uint64_t *pick =
            attempt < total && attempt < options.runs / 2 ? &next : nullptr;
        return Input{generate<A>(random, pick)...};
    }

    ::std::string show_input(const Input &values) const {
        ::std::string out;
        [&]<::std::size_t... I>(::std::index_sequence<I...>) {
            ((out += (I == 0 ? "" : ", ") + ::std::string(names[I]) + "=" +
                     show(::std::get<I>(values))),
             ...);
        }(::std::index_sequence_for<A...>());
        return out;
    }

    // The types of the arguments of `requires`, and of those of `ensures`.
    Types inputs() const { return {nullptr, types.params}; }
    Types inputs_and_result() const {
        Types out = inputs();
        if (types.result != nullptr) {
            out.params.push_back(types.result);
        }
        return out;
    }

    // Calls a predicate or a spec with the input and more values.
    template <class Spec, class... More>
    static auto apply(const Options &options, State &state, const char *label,
                      const Spec &spec, const Types &given, const Types &wanted,
                      const Input &values, const More &...more) {
        return ::std::apply(
            [&](const A &...a) {
                return call_spec(options, state, label, spec, given, wanted,
                                 static_cast<Number<A>>(a)..., more...);
            },
            values);
    }

    template <class Result>
    static ::std::optional<bool> truth(State &state,
                                       const ::std::optional<Result> &result) {
        if constexpr (::std::is_same_v<Result, bool>) {
            return result;
        } else {
            if (result) {
                state.spec_failed = true;
                put(state.reason, "the predicate returns " +
                                      type_name<Result>() + ", not bool");
            }
            return ::std::nullopt;
        }
    }

    // The value of `refines` for the report of a function that failed.
    Outcome expect(const Options &options, State &state,
                   const Input &values) const {
        bool ok = true;
        ::std::apply(
            [&](const auto &...check) {
                const auto one = [&](const auto &c) {
                    if (c.predicate == nullptr) {
                        const auto value =
                            apply(options, state, c.label, c.spec, types,
                                  c.types, values);
                        ok = value.has_value();
                        if (value) {
                            put(state.expected, show(*value));
                        }
                    }
                };
                (one(check), ...);
            },
            checks);
        return ok ? Outcome::passed : Outcome::failed;
    }

    template <class Spec>
    bool holds(const Options &options, State &state, const Check<Spec> &check,
               const Input &values, const Number<R> &result) const {
        if (check.predicate != nullptr) {
            const auto value = truth(
                state, apply(options, state, check.label, check.spec,
                             inputs_and_result(), check.types, values, result));
            if (value && !*value) {
                put(state.predicate, check.predicate);
            }
            return value.value_or(false);
        }
        const auto expected = apply(options, state, check.label, check.spec,
                                    types, check.types, values);
        if (!expected) {
            return false;
        }
        using Expected =
            typename ::std::remove_cvref_t<decltype(expected)>::value_type;
        put(state.predicate, "");
        if constexpr (::std::is_same_v<Expected, Number<R>>) {
            if (*expected == result) {
                return true;
            }
            put(state.expected, show(*expected));
        } else {
            put(state.expected,
                show(*expected) + " (" + type_name<Expected>() + ")");
            put(state.actual,
                show(result) + " (" + type_name<Number<R>>() + ")");
        }
        return false;
    }

    // One input: `requires`, the function, `refines` and `ensures`.
    Outcome check(const Options &options, State &state,
                  const Input &values) const {
        state.spec_failed = false;
        state.call_failed = false;
        if constexpr (!::std::is_same_v<Requires, NoRequires>) {
            const auto allowed =
                truth(state, apply(options, state, "requires", requires_.spec,
                                   inputs(), requires_.types, values));
            if (!allowed) {
                return Outcome::failed;
            }
            if (!*allowed) {
                return Outcome::rejected;
            }
        }
        ::std::optional<Number<R>> result;
        begin(options, state, false);
        try {
            result.emplace(static_cast<Number<R>>(::std::apply(host, values)));
        } catch (...) {
            put(state.reason, without_addresses(current_error()));
        }
        end(options);
        if (!result) {
            fail_call(state);
            return Outcome::failed;
        }
        put(state.actual, show(*result));
        const bool passed = ::std::apply(
            [&](const auto &...check) {
                return (holds(options, state, check, values, *result) && ...);
            },
            checks);
        return passed ? Outcome::passed : Outcome::failed;
    }

    // A function without a result fails its first obligation.
    void fail_call(State &state) const {
        const auto &first = ::std::get<0>(checks);
        state.call_failed = true;
        state.spec_failed = false;
        put(state.label, first.label);
        put(state.predicate, first.predicate == nullptr ? "" : first.predicate);
    }

    Outcome search(const Options &options, State &state) const {
        const ::std::uint64_t limit =
            options.runs > UINT64_MAX / 100 ? UINT64_MAX : options.runs * 100;
        for (state.attempt = 0; state.accepted < options.runs;
             ++state.attempt) {
            switch (check(options, state, input(options, state.attempt))) {
            case Outcome::passed:
                ++state.accepted;
                break;
            case Outcome::rejected:
                if (++state.rejected > limit) {
                    return Outcome::rejected;
                }
                break;
            default:
                return Outcome::failed;
            }
        }
        return Outcome::passed;
    }
};

/* Processes */

// The state in memory that a child process shares.
class Shared {
  public:
    Shared() {
        void *memory = ::mmap(nullptr, sizeof(State), PROT_READ | PROT_WRITE,
                              MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        if (memory == MAP_FAILED) {
            fatal("shared memory");
        }
        state_ = ::new (memory) State{};
    }
    ~Shared() { ::munmap(static_cast<void *>(state_), sizeof(State)); }
    Shared(const Shared &) = delete;
    Shared &operator=(const Shared &) = delete;

    State &operator*() const noexcept { return *state_; }
    State *operator->() const noexcept { return state_; }

  private:
    State *state_;
};

inline ::std::string read_log(int log, ::std::int64_t from) {
    ::std::string out;
    ::std::array<char, 4096> buffer{};
    while (out.size() < 65536) {
        const ::ssize_t count = ::pread(log, buffer.data(), buffer.size(),
                                        static_cast<::off_t>(from) +
                                            static_cast<::off_t>(out.size()));
        if (count <= 0) {
            break;
        }
        out.append(buffer.data(), static_cast<::std::size_t>(count));
    }
    return out;
}

// The first line with `part`, or an empty text.
inline ::std::string_view find_line(::std::string_view text,
                                    ::std::string_view part) {
    while (!text.empty()) {
        const ::std::string_view line = text.substr(0, text.find('\n'));
        if (!line.empty() && line.find(part) != ::std::string_view::npos) {
            return line;
        }
        text.remove_prefix(line.size() < text.size() ? line.size() + 1
                                                     : text.size());
    }
    return {};
}

// Why a child process stopped, from its status and what it wrote.
inline ::std::string explain(int status, ::std::string_view log) {
    if (const auto line = find_line(log, "runtime error: "); !line.empty()) {
        return ::std::string(line);
    }
    if (auto line = find_line(log, "Sanitizer: "); !line.empty()) {
        if (const auto at = line.find("ERROR: ");
            at != ::std::string_view::npos) {
            line.remove_prefix(at + 7);
        }
        return ::std::string(line.substr(0, line.find(" on ")));
    }
    ::std::string reason;
    if (WIFSIGNALED(status)) {
        const int number = WTERMSIG(status);
        constexpr ::std::array<::std::pair<int, const char *>, 8> names{
            {{SIGABRT, "SIGABRT"},
             {SIGBUS, "SIGBUS"},
             {SIGFPE, "SIGFPE"},
             {SIGILL, "SIGILL"},
             {SIGSEGV, "SIGSEGV"},
             {SIGTRAP, "SIGTRAP"},
             {SIGKILL, "SIGKILL"},
             {SIGTERM, "SIGTERM"}}};
        reason = "signal " + ::std::to_string(number);
        for (const auto &[known, name] : names) {
            if (known == number) {
                reason = name;
            }
        }
    } else {
        reason = "exit status " + ::std::to_string(WEXITSTATUS(status));
    }
    if (const auto line = find_line(log, ""); !line.empty()) {
        reason += ": " + ::std::string(line);
    }
    return reason;
}

// Runs `body` in a child process, or in this one without isolation. `stopped`
// records the end of a function that did not return.
template <class Body, class Stopped>
void run(const Options &options, State &state, const Body &body,
         const Stopped &stopped) {
    state.outcome = Outcome::stopped;
    state.in_spec = false;
    state.spec_failed = false;
    state.call_failed = false;
    state.timed_out = false;
    if (!options.isolate) {
        state.outcome = body();
        return;
    }
    if (::ftruncate(options.log, 0) != 0 ||
        ::lseek(options.log, 0, SEEK_SET) != 0) {
        fatal("a temporary file");
    }
    ::std::fflush(nullptr);
    const ::pid_t child = ::fork();
    if (child < 0) {
        fatal("fork");
    }
    if (child == 0) {
        ::sigset_t alarms;
        sigemptyset(&alarms);
        sigaddset(&alarms, SIGALRM);
        ::sigprocmask(SIG_UNBLOCK, &alarms, nullptr);
        ::std::signal(SIGALRM, SIG_DFL);
        if (::dup2(options.log, STDERR_FILENO) < 0) {
            ::_exit(2);
        }
        state.outcome = body();
        ::std::fflush(nullptr);
        ::_exit(0);
    }
    int status = 0;
    while (::waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) {
            fatal("waitpid");
        }
    }
    if (state.outcome != Outcome::stopped) {
        return;
    }
    state.outcome = Outcome::failed;
    state.timed_out = WIFSIGNALED(status) && WTERMSIG(status) == SIGALRM;
    put(state.reason,
        without_addresses(
            state.timed_out
                ? "no result after " + ::std::to_string(kSeconds) + " seconds"
                : explain(status, read_log(options.log, state.mark))));
    if (state.in_spec) {
        state.spec_failed = true;
    } else {
        stopped();
    }
}

// The simplest input that fails in the same way. The number of the first
// failure stays.
template <class Test>
typename Test::Input shrink(const Options &options, const Test &test,
                            typename Test::Input values, State &found,
                            State &next) {
    constexpr ::std::size_t count = ::std::tuple_size_v<typename Test::Input>;
    ::std::size_t calls = 0;
    ::std::size_t inputs = 0;
    ::std::size_t timeouts = 0;
    // Tries the simpler values of one argument. Returns 0 without one, 1 after
    // a simpler input and 2 at a limit.
    const auto one =
        [&]<::std::size_t I>(::std::integral_constant<::std::size_t, I>) {
            for (::std::uint64_t n = 0;; ++n) {
                typename Test::Input candidate = values;
                if (!simplify(::std::get<I>(candidate), n)) {
                    return 0;
                }
                if (calls >= kShrinkCalls || inputs++ >= kShrinkInputs ||
                    timeouts >= kShrinkTimeouts) {
                    return 2;
                }
                run(
                    options, next,
                    [&] { return test.check(options, next, candidate); },
                    [&] { test.fail_call(next); });
                calls += next.outcome == Outcome::rejected ? 0 : 1;
                timeouts += next.timed_out ? 1 : 0;
                if (next.outcome != Outcome::failed ||
                    ::std::strcmp(next.label, found.label) != 0 ||
                    next.spec_failed != found.spec_failed ||
                    next.call_failed != found.call_failed ||
                    ((next.spec_failed || next.call_failed) &&
                     without_numbers(next.reason) !=
                         without_numbers(found.reason))) {
                    continue;
                }
                next.attempt = found.attempt;
                next.accepted = found.accepted;
                next.rejected = found.rejected;
                found = next;
                values = candidate;
                return 1;
            }
        };
    bool again = count != 0;
    bool limit = false;
    while (again && !limit) {
        again = false;
        [&]<::std::size_t... I>(::std::index_sequence<I...>) {
            const auto step = [&](auto argument) {
                int result = 1;
                while (!limit && result == 1) {
                    result = one(argument);
                    again = again || result == 1;
                    limit = limit || result == 2;
                }
            };
            (step(::std::integral_constant<::std::size_t, I>()), ...);
        }(::std::make_index_sequence<count>());
    }
    return values;
}

inline ::std::uint64_t setting(const char *name, ::std::uint64_t fallback,
                               ::std::uint64_t least, ::std::uint64_t most) {
    const char *value = ::std::getenv(name);
    if (value == nullptr || *value == '\0') {
        return fallback;
    }
    ::std::uint64_t parsed = 0;
    const char *c = value;
    for (; *c >= '0' && *c <= '9'; ++c) {
        const auto digit = static_cast<::std::uint64_t>(*c - '0');
        if (parsed > (most - digit) / 10) {
            break;
        }
        parsed = parsed * 10 + digit;
    }
    if (*c != '\0' || parsed < least) {
        ::std::fprintf(stderr,
                       "leanfran: %s must be a decimal number between %llu and "
                       "%llu (got \"%s\")\n",
                       name, static_cast<unsigned long long>(least),
                       static_cast<unsigned long long>(most), value);
        ::std::exit(2);
    }
    return parsed;
}

} // namespace internal

// The tests of a project. The program has one thread, since it forks.
class Tests {
  public:
    Tests() {
        options_.runs = internal::setting("LEANFRAN_RUNS", 200, 1, INT32_MAX);
        options_.seed = internal::setting("LEANFRAN_SEED", 1, 0, INT64_MAX);
        options_.isolate =
            internal::setting("LEANFRAN_MODEL_ISOLATE", 1, 0, 1) == 1;
        if (options_.isolate) {
            log_ = ::std::tmpfile();
            if (log_ == nullptr) {
                internal::fatal("a temporary file");
            }
            options_.log = ::fileno(log_);
        }
    }
    ~Tests() {
        if (log_ != nullptr) {
            ::std::fclose(log_);
        }
    }
    Tests(const Tests &) = delete;
    Tests &operator=(const Tests &) = delete;

    // A function that this program cannot call.
    void skip(const char *id, const char *reason) {
        ::std::printf("%s: skipped: %s\n", id, reason);
    }

    // `index` is the number of the function in the project, `types` are the
    // types of the function as Lean distinguishes them, and `checks` are
    // `refines` and then `ensures` in the written order.
    template <class R, class... A, class Requires, class... Checks>
    void run(const char *id, ::std::uint64_t index,
             ::std::array<const char *, sizeof...(A)> names, Types types,
             R (*host)(A...), Requires requires_, Checks... checks) {
        using namespace internal;
        using T = Test<R, Requires, ::std::tuple<Checks...>, A...>;
        const T test{id,
                     index,
                     names,
                     ::std::move(types),
                     host,
                     requires_,
                     ::std::tuple<Checks...>(checks...)};
        const Shared found;
        internal::run(
            options_, *found, [&] { return test.search(options_, *found); },
            [&] { test.fail_call(*found); });
        const auto seed = static_cast<unsigned long long>(options_.seed);
        if (found->outcome == Outcome::passed) {
            passed_ = true;
            forward_log();
            ::std::printf("%s: %llu inputs passed (seed %llu)\n", id,
                          static_cast<unsigned long long>(found->accepted),
                          seed);
            return;
        }
        failed_ = true;
        if (found->outcome == Outcome::rejected) {
            forward_log();
            ::std::fflush(stdout);
            ::std::fprintf(stderr,
                           "%s [requires]: too many discarded inputs (seed "
                           "%llu, run %llu)\n",
                           id, seed,
                           static_cast<unsigned long long>(found->accepted));
            return;
        }
        const Shared next;
        const typename T::Input values =
            shrink(options_, test, test.input(options_, found->attempt), *found,
                   *next);
        bool spec_failed = found->spec_failed;
        if (found->call_failed && found->predicate[0] == '\0') {
            internal::run(
                options_, *next,
                [&] { return test.expect(options_, *next, values); }, [] {});
            if (next->outcome == Outcome::passed) {
                put(found->expected, next->expected);
            } else {
                spec_failed = true;
                put(found->label, next->label);
                put(found->reason, next->reason);
            }
        }
        report(test.show_input(values), id, *found, spec_failed);
    }

    // The exit status of the program.
    [[nodiscard]] int finish() const {
        ::std::fflush(stdout);
        if (!passed_ && !failed_) {
            ::std::fprintf(stderr, "No model inputs were checked.\n");
            return 1;
        }
        return failed_ ? 1 : 0;
    }

  private:
    void report(const ::std::string &input, const char *id,
                const internal::State &found, bool spec_failed) const {
        ::std::string text = ::std::string(id) + " [" + found.label + "]: ";
        if (spec_failed) {
            text += "the spec failed";
        } else if (found.predicate[0] == '\0') {
            text += "mismatch";
        } else {
            text += ::std::string(found.predicate) + " does not hold";
        }
        text += " (seed " + ::std::to_string(options_.seed) + ", run " +
                ::std::to_string(found.accepted) + ")\n  input: " + input;
        if (spec_failed) {
            text += ::std::string("\n  error: ") + found.reason + "\n";
        } else {
            text += found.predicate[0] == '\0'
                        ? "\n  expected: " + ::std::string(found.expected) +
                              ", got: "
                        : ::std::string("\n  got: ");
            text += found.call_failed ? "failed: " + ::std::string(found.reason)
                                      : ::std::string(found.actual);
            text += "\n";
        }
        ::std::fflush(stdout);
        ::std::fputs(text.c_str(), stderr);
    }

    // What the function wrote to stderr without a failure.
    void forward_log() const {
        if (options_.isolate) {
            const ::std::string text = internal::read_log(options_.log, 0);
            ::std::fwrite(text.data(), 1, text.size(), stderr);
        }
    }

    internal::Options options_{};
    ::std::FILE *log_ = nullptr;
    bool passed_ = false;
    bool failed_ = false;
};

} // namespace testing
} // namespace abi1
} // namespace leanfran

#endif
