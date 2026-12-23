#ifndef LEANFRAN_CPP_TESTS_TYPES_CHECK_HPP
#define LEANFRAN_CPP_TESTS_TYPES_CHECK_HPP

#include "types.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>

inline void check(bool ok, const char *what, int line,
                  const ::std::string &detail = {}) {
    if (!ok) {
        ::std::fprintf(stderr, "failed at line %d: %s %s\n", line, what,
                       detail.c_str());
        ::std::exit(1);
    }
}
#define CHECK(...) check((__VA_ARGS__), #__VA_ARGS__, __LINE__)

// The path and the message of the `ValidationError` that `f` throws.
template <class F>::std::string failure(F f) {
    try {
        static_cast<void>(f());
    } catch (const ::leanfran::ValidationError &e) {
        return e.path() + ": " + e.message();
    }
    return "no error";
}
#define CHECK_FAILS(text, ...)                                                 \
    check(failure([&] { return __VA_ARGS__; }) == (text), #__VA_ARGS__,        \
          __LINE__, failure([&] { return __VA_ARGS__; }))

#endif
