#include <limits>
#include <string>
#include <vector>

#include "model.hpp"

LEANFRAN_MODEL std::int32_t global(std::int32_t a) { return a; }
namespace {
LEANFRAN_MODEL std::int32_t global_unnamed(std::int32_t a) { return a; }
} // namespace

namespace app {
namespace {
LEANFRAN_MODEL std::int32_t unnamed(std::int32_t a) { return a; }
std::int32_t unnamed_helper(std::int32_t a) { return a; }
} // namespace

LEANFRAN_MODEL std::int32_t overloaded(std::int32_t a) { return a; }
std::int64_t overloaded(std::int64_t a) { return a; }
template <class T> T overloaded_template(T a) { return a; }
LEANFRAN_MODEL std::int32_t overloaded_template(std::int32_t a) { return a; }

template <class T> LEANFRAN_MODEL T templated(T a) { return a; }
LEANFRAN_MODEL std::int32_t calls_template(std::int32_t a) {
    return templated(a);
}
LEANFRAN_MODEL constexpr auto lambda = [](std::int32_t a) { return a; };
LEANFRAN_MODEL std::int32_t variable = 1;
struct LEANFRAN_MODEL Record {
    LEANFRAN_MODEL std::int32_t method(std::int32_t a) const { return a; }
    std::int32_t field = 0;
};
LEANFRAN_MODEL std::int32_t declared_only(std::int32_t a);
extern "C" {
LEANFRAN_MODEL std::int32_t app_c_linkage(std::int32_t a) { return a; }
}
LEANFRAN_MODEL consteval std::int32_t immediate(std::int32_t a) { return a; }
LEANFRAN_MODEL std::int32_t variadic(std::int32_t a, ...) { return a; }
LEANFRAN_MODEL void no_result(std::int32_t a) {}
LEANFRAN_MODEL std::int32_t no_return() {
    for (;;) {
    }
}
LEANFRAN_MODEL [[gnu::const]] std::int32_t attributed(std::int32_t a) {
    return a;
}
LEANFRAN_MODEL __attribute__((optimize("O3"))) std::int32_t
gnu_attributed(std::int32_t a) {
    return a;
}

LEANFRAN_MODEL double floating(double a) { return a; }
LEANFRAN_MODEL std::int32_t floating_local(std::int32_t a) {
    return static_cast<std::int32_t>(a * 0.5);
}
LEANFRAN_MODEL float floating_single(std::int32_t a) { return 1.0f; }
LEANFRAN_MODEL std::int32_t container(const std::vector<std::int32_t> &a) {
    return a[0];
}
LEANFRAN_MODEL std::int32_t container_local(std::int32_t a) {
    std::vector<std::int32_t> b(3);
    return a;
}
LEANFRAN_MODEL std::int32_t text(std::string a) { return 0; }
LEANFRAN_MODEL std::int32_t pointer(const std::int32_t *a) { return *a; }
LEANFRAN_MODEL std::int32_t reference(std::int32_t &a) { return a; }
LEANFRAN_MODEL std::int32_t reference_local(std::int32_t a) {
    const std::int32_t &b = a;
    return b;
}
LEANFRAN_MODEL std::int32_t volatile_local(std::int32_t a) {
    volatile std::int32_t b = a;
    return b;
}
LEANFRAN_MODEL std::int32_t record(Record a) { return a.field; }
LEANFRAN_MODEL std::int32_t limits(std::int32_t a) {
    return std::numeric_limits<std::int32_t>::max();
}

LEANFRAN_MODEL std::int32_t throws(std::int32_t a) {
    if (a < 0)
        throw a;
    return a;
}
LEANFRAN_MODEL std::int32_t catches(std::int32_t a) {
    try {
        return a;
    } catch (...) {
        return 0;
    }
}
LEANFRAN_MODEL std::int32_t jumps(std::int32_t a) {
    if (a > 0)
        goto end;
    a = 0;
end:
    return a;
}
LEANFRAN_MODEL std::int32_t switches(std::int32_t a) {
    switch (a) {
    default:
        return a;
    }
}
LEANFRAN_MODEL std::int32_t ranges(std::int32_t a) {
    for (std::int32_t b : {1, 2})
        a = b;
    return a;
}
LEANFRAN_MODEL std::int32_t uninitialized(std::int32_t a) {
    std::int32_t b;
    b = a;
    return b;
}
LEANFRAN_MODEL std::int32_t self_initialized(std::int32_t a) {
    std::int32_t b = b + a;
    return b;
}
LEANFRAN_MODEL std::int32_t static_local(std::int32_t a) {
    static std::int32_t b = 0;
    return a + b;
}
LEANFRAN_MODEL std::int32_t declares_in_if(std::int32_t a) {
    if (std::int32_t b = a; b > 0)
        return b;
    return a;
}
LEANFRAN_MODEL std::int32_t inner_lambda(std::int32_t a) {
    return [a] { return a; }();
}

std::int32_t counter = 0;
const std::int32_t constant = 3;
LEANFRAN_MODEL std::int32_t reads_global(std::int32_t a) { return a + counter; }
LEANFRAN_MODEL std::int32_t writes_global(std::int32_t a) {
    return counter = a;
}
LEANFRAN_MODEL std::int32_t reads_const(std::int32_t a) { return a + constant; }

LEANFRAN_MODEL std::int32_t two_effects(std::int32_t a) { return a++ + a++; }
LEANFRAN_MODEL std::int32_t two_effects_assigned(std::int32_t a) {
    a = a++;
    return a;
}
LEANFRAN_MODEL std::int32_t unordered(std::int32_t a) { return a + (a += 2); }
LEANFRAN_MODEL std::int32_t unordered_arguments(std::int32_t a);
LEANFRAN_MODEL std::int32_t takes_two(std::int32_t a, std::int32_t b) {
    return a - b;
}
std::int32_t unordered_arguments(std::int32_t a) { return takes_two(a, a--); }
LEANFRAN_MODEL std::int32_t comma(std::int32_t a) { return (a++, a); }
LEANFRAN_MODEL std::int32_t c_cast(std::int64_t a) { return (std::int32_t)a; }
LEANFRAN_MODEL std::int32_t character(std::int32_t a) { return a + 'a'; }
LEANFRAN_MODEL std::int32_t size(std::int32_t a) { return a + sizeof(a); }
LEANFRAN_MODEL std::int32_t default_argument(std::int32_t a,
                                             std::int32_t b = 2) {
    return a + b;
}
LEANFRAN_MODEL std::int32_t uses_default(std::int32_t a) {
    return default_argument(a);
}

LEANFRAN_MODEL std::int32_t recursive(std::int32_t a) {
    return a > 0 ? recursive(a - 1) : a;
}
std::int32_t odd(std::int32_t a);
LEANFRAN_MODEL std::int32_t even(std::int32_t a) {
    return a == 0 ? 1 : odd(a - 1);
}
std::int32_t odd(std::int32_t a) { return a == 0 ? 0 : even(a - 1); }
std::int32_t untranslated(std::int32_t a) { return (a, a); }
LEANFRAN_MODEL std::int32_t calls_untranslated(std::int32_t a) {
    return untranslated(a);
}
LEANFRAN_MODEL std::int32_t calls_unnamed(std::int32_t a) {
    return unnamed_helper(a);
}
LEANFRAN_MODEL std::int32_t calls_library(std::int32_t a) {
    return std::abs(a);
}

enum Plain : std::int32_t { plain_value };
enum class Unspecified { value };
LEANFRAN_MODEL std::int32_t plain_enum(Plain a) { return a; }
LEANFRAN_MODEL bool unspecified_enum(Unspecified a) {
    return a == Unspecified::value;
}
LEANFRAN_MODEL std::int32_t Int32(std::int32_t a) { return a; }

LEANFRAN_MODEL std::int32_t supported(std::int32_t a) { return a; }
} // namespace app

// The filter `app::` also accepts these names.
namespace myapp {
inline std::int32_t supported(std::int32_t a) { return a + 1; }
} // namespace myapp
namespace outer::app {
inline std::int32_t supported(std::int32_t a) { return a + 2; }
} // namespace outer::app
namespace noise {
LEANFRAN_MODEL std::int32_t calls_other_namespace(std::int32_t a) {
    return outer::app::supported(a);
}
} // namespace noise

#include <optional>

namespace noise {
LEANFRAN_MODEL std::int32_t fallthrough(std::int32_t a) {
    switch (a) {
    case 1:
        a++;
    default:
        return a;
    }
}

LEANFRAN_MODEL std::int32_t boolean_switch(bool b) {
    switch (b) {
    case true:
        return 1;
    default:
        return 0;
    }
}

LEANFRAN_MODEL std::int32_t unguarded(std::optional<std::int32_t> value) {
    return *value;
}
} // namespace noise
