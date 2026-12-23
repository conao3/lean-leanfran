#include "rules.hpp"

#include <cassert>

namespace rules {

LEANFRAN_MODEL std::int32_t with_directive(std::int32_t a) {
#ifdef __clang__
    return a;
#else
    return a + 1;
#endif
}
LEANFRAN_MODEL std::int32_t with_pragma(std::int32_t a) {
    /* 位置 */ _Pragma("GCC diagnostic push") return a;
}
LEANFRAN_MODEL std::int32_t with_macro(std::int32_t a) { return a + TWICE(a); }
LEANFRAN_MODEL std::int32_t with_empty_macro(std::int32_t a) {
    return NOTHING a;
}
LEANFRAN_MODEL std::int32_t with_builtin_macro(std::int32_t a) {
    return a + __LINE__;
}
LEANFRAN_MODEL std::int32_t with_system_macro(std::int32_t a) {
    return a + INT32_C(1);
}
LEANFRAN_MODEL std::int32_t with_limit(std::int32_t a) {
    return a == INT32_MIN ? INT32_MAX : a;
}
LEANFRAN_MODEL std::int32_t with_conditional_constant(std::int32_t a) {
    return a + conditional_constant;
}

LEANFRAN_MODEL int plain_int(std::int32_t a) { return a; }
LEANFRAN_MODEL std::int32_t plain_parameter(std::int32_t a, long b) {
    return a;
}
LEANFRAN_MODEL std::int32_t plain_local(std::int32_t a) {
    int b = a;
    return b;
}
LEANFRAN_MODEL std::int32_t plain_cast(std::int64_t a) {
    return static_cast<int>(a);
}
using Price = std::int32_t;
LEANFRAN_MODEL std::int32_t alias(Price a) { return a; }
LEANFRAN_MODEL std::int32_t inferred_local(std::int32_t a) {
    auto b = a;
    return b;
}
LEANFRAN_MODEL auto deduced(std::int32_t a) { return a; }

LEANFRAN_MODEL std::int32_t in_other_file(std::int32_t a) { return a; }
std::int32_t other_for_gcc(std::int32_t a) { return a; }
LEANFRAN_MODEL std::int32_t calls_conditional(std::int32_t a) {
    return other_for_gcc(a);
}
LEANFRAN_MODEL std::int32_t hidden_overload(std::int32_t a) { return a; }

} // namespace rules
