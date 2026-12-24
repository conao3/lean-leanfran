#include "lookup.hpp"

// Clang and GCC read other declarations of the names of these functions.
namespace lookup {

#ifdef __clang__
namespace chosen = a;
#else
namespace chosen = b;
#endif
LEANFRAN_MODEL bool alias_constant(bool x) { return chosen::flag ? x : !x; }
LEANFRAN_MODEL bool alias_callee(bool x) { return chosen::pick(x); }

LEANFRAN_MODEL bool header_constant(bool x) { return in_header::flag && x; }
LEANFRAN_MODEL bool header_callee(bool x) { return in_header::pick(x); }
LEANFRAN_MODEL bool using_constant(bool x) { return header_using::flag && x; }
LEANFRAN_MODEL bool using_callee(bool x) { return header_using::pick(x); }
LEANFRAN_MODEL bool included(bool x) { return by_include::flag && x; }

// The condition is inside the declaration.
namespace divided =
#ifdef __clang__
    a
#else
    b
#endif
    ;
LEANFRAN_MODEL bool inside(bool x) { return divided::flag && x; }

// A macro with a condition, and an alias of an alias.
#ifdef __clang__
#define SELECTED a
#else
#define SELECTED b
#endif
namespace by_macro = SELECTED;
LEANFRAN_MODEL bool macro_alias(bool x) { return by_macro::flag && x; }
namespace indirect = chosen;
LEANFRAN_MODEL bool indirect_alias(bool x) { return indirect::flag && x; }

// Only GCC reads the namespace that hides the outer one.
namespace inner {
#ifndef __clang__
namespace a {
constexpr bool flag = false;
}
#endif
LEANFRAN_MODEL bool hidden_namespace(bool x) { return a::flag && x; }
constexpr bool through = a::flag;
LEANFRAN_MODEL bool hidden_constant(bool x) { return through && x; }
} // namespace inner

namespace directive {
#ifdef __clang__
using namespace a;
#else
using namespace b;
#endif
LEANFRAN_MODEL bool using_directive(bool x) { return flag && x; }
} // namespace directive

namespace types {
#ifdef __clang__
using std::int32_t;
#else
typedef unsigned int32_t;
#endif
LEANFRAN_MODEL bool type_name(int32_t x) { return x < 0; }
LEANFRAN_MODEL bool other_type_name(std::int32_t x) { return x < 0; }
} // namespace types

namespace operators {
enum class Mode : std::uint8_t { off, on };
LEANFRAN_MODEL bool without_enum(bool x) { return x; }
LEANFRAN_MODEL bool overloaded(Mode x) { return x == Mode::on; }
#ifndef __clang__
constexpr bool operator==(Mode, Mode) { return false; }
#endif
} // namespace operators

// The conditional names have no effect on these functions. The check of a
// qualified name counts each conditional declaration of the same name in a
// namespace below, and so it rejects the first one too.
LEANFRAN_MODEL bool plain(bool x) { return a::flag && b::pick(x); }
LEANFRAN_MODEL bool local_name(bool chosen) {
    const bool only_gcc = chosen;
    return only_gcc;
}

// R4 for the constants that other constants use.
constexpr long wide = 7;
constexpr std::int32_t from_wide = wide == 7 ? 1 : 2;
LEANFRAN_MODEL std::int32_t transitive_long() { return from_wide; }
constexpr std::int32_t from_cast = static_cast<long>(3) == 3 ? 1 : 2;
LEANFRAN_MODEL std::int32_t cast_long() { return from_cast; }
constexpr auto deduced = std::int32_t{1};
enum class Level : std::int32_t { low = deduced };
LEANFRAN_MODEL Level enum_deduced() { return Level::low; }
enum class Size : std::int32_t { one = sizeof(long) == 8 ? 1 : 2, two = wide };
LEANFRAN_MODEL Size enum_size() { return Size::one; }
enum class Wide : std::int32_t { seven = wide };
LEANFRAN_MODEL Wide enum_long() { return Wide::seven; }
constexpr std::uint8_t kMax = UINT8_MAX;
constexpr std::uint8_t kSame = kMax;
LEANFRAN_MODEL std::uint8_t with_limits() { return kSame; }

} // namespace lookup
