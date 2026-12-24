// Calls generated code from several threads, which share its constants, a
// reference and one argument.

#include "leanfran/rt.hpp"

#include <cstdio>
#include <thread>
#include <vector>

namespace leanfran_test {
::std::uint64_t work(::std::uint64_t n, ::leanfran::rt::Obj xs) noexcept;
::std::uint64_t current() noexcept;
} // namespace leanfran_test

int main() {
    namespace rt = ::leanfran::rt;
    constexpr ::std::size_t kThreads = 8;
    constexpr ::std::uint64_t kCalls = 500;

    rt::Obj xs = rt::lean_box(0);
    for (::std::size_t i = 0; i < 50; ++i) {
        xs = rt::mk_ctor2(1, rt::lean_uint64_to_nat(UINT64_MAX - i), xs);
    }
    rt::lean_mark_mt(xs);
    ::std::vector<::std::uint64_t> results(kThreads);
    ::std::vector<::std::thread> threads;
    for (::std::uint64_t &result : results) {
        rt::lean_inc(xs);
        threads.emplace_back(
            [&result, xs] { result = leanfran_test::work(kCalls, xs); });
    }
    rt::lean_dec(xs);
    for (::std::thread &t : threads) {
        t.join();
    }
    if (leanfran_test::current() != kThreads * kCalls) {
        ::std::fputs("an update of the reference was lost\n", stderr);
        return 1;
    }
    for (const ::std::uint64_t result : results) {
        if (result != results[0]) {
            ::std::fputs("the threads computed different results\n", stderr);
            return 1;
        }
    }
    return 0;
}
