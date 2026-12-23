// Host functions that the generated code calls.

#include "leanfran/rt.hpp"

#include <cstdint>
#include <cstdio>

namespace leanfran_test {
::std::uint64_t caller(::std::uint64_t n) noexcept;
::std::uint64_t caller_original(::std::uint64_t n) noexcept;
::std::uint64_t direct(::std::uint64_t n) noexcept;
} // namespace leanfran_test

namespace {
int calls = 0;
} // namespace

namespace host {
::std::uint64_t twice(::std::uint64_t n);
::std::uint64_t twice(::std::uint64_t n) {
    ++calls;
    return 2 * n;
}

// The parameters of an extern are owned.
::leanfran::rt::Obj describe(::std::uint64_t n, ::leanfran::rt::Obj name);
::leanfran::rt::Obj describe(::std::uint64_t n, ::leanfran::rt::Obj name) {
    const ::leanfran::rt::Owned owned(name);
    ::std::string text(::leanfran::rt::string_view_of(owned.get()));
    text += ::std::to_string(n);
    return ::leanfran::rt::mk_string(text);
}
} // namespace host

int main() {
    const bool replaced = leanfran_test::caller(4) == 11 && calls == 1;
    const bool original = leanfran_test::caller_original(4) == 11 && calls == 1;
    if (!replaced || !original || leanfran_test::direct(123) != 4) {
        ::std::fputs("the replacement did not run as expected\n", stderr);
        return 1;
    }
    return 0;
}
