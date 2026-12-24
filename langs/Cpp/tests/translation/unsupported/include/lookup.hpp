#ifndef UNSUPPORTED_LOOKUP_HPP
#define UNSUPPORTED_LOOKUP_HPP

#include "model.hpp"

namespace lookup {

namespace a {
constexpr bool flag = true;
constexpr bool pick(bool x) { return x; }
} // namespace a
namespace b {
constexpr bool flag = false;
constexpr bool pick(bool x) { return !x; }
} // namespace b

#ifdef __clang__
namespace in_header = a;
#else
namespace in_header = b;
#endif

namespace header_using {
#ifdef __clang__
using a::flag;
using a::pick;
#else
using b::flag;
using b::pick;
#endif
} // namespace header_using

} // namespace lookup

#ifdef __clang__
#include "lookup_clang.hpp"
#else
#include "lookup_gcc.hpp"
#endif

#endif
