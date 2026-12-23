// Runs deep recursion of generated code on a thread with a stack of 256 KiB.

#include "leanfran/types.hpp"

#include <cstdio>
#include <cstdlib>

#include <pthread.h>

namespace leanfran_test {
::std::uint64_t self_tail(::std::uint64_t n, ::std::uint64_t acc) noexcept;
::std::uint64_t mutual_tail(::std::uint64_t n) noexcept;
::std::uint64_t closure_tail(::std::uint64_t n) noexcept;
::std::uint64_t continuations(::std::uint64_t n) noexcept;
::std::uint64_t free_deep(::std::uint64_t n) noexcept;
::std::uint64_t free_shared(::std::uint64_t n) noexcept;
} // namespace leanfran_test

namespace {

constexpr ::std::uint64_t kDepth = 100000;
constexpr ::std::size_t kStack = ::std::size_t{256} * 1024;

struct Chain {
    ::std::uint64_t value;
    ::std::optional<::leanfran::Box<Chain>> next;
};

::std::uint64_t boxes(::std::uint64_t n) {
    Chain chain{0, ::std::nullopt};
    for (::std::uint64_t i = 1; i <= n; ++i) {
        chain = Chain{i, ::leanfran::Box<Chain>(::std::move(chain))};
    }
    const Chain copy = chain;
    return copy.value;
}

void expect(const char *name, ::std::uint64_t actual,
            ::std::uint64_t expected) {
    if (actual != expected) {
        ::std::fprintf(stderr, "%s: %llu instead of %llu\n", name,
                       static_cast<unsigned long long>(actual),
                       static_cast<unsigned long long>(expected));
        ::std::exit(1);
    }
    ::std::printf("%s\n", name);
    ::std::fflush(stdout);
}

void *run(void *) {
    namespace test = leanfran_test;
    const ::std::uint64_t sum = kDepth * (kDepth - 1) / 2;
    expect("self tail calls", test::self_tail(kDepth, 0), sum + kDepth);
    expect("mutual tail calls", test::mutual_tail(kDepth), kDepth / 2 * 3);
    expect("closure tail calls", test::closure_tail(kDepth),
           kDepth + kDepth / 2);
    expect("continuations", test::continuations(kDepth), sum);
    expect("free of deep values", test::free_deep(kDepth),
           (kDepth - 1) + 2 + (kDepth - 2) + kDepth);
    expect("free of deep shared values", test::free_shared(kDepth), 2);
    expect("Box<T>", boxes(kDepth), kDepth);
    return nullptr;
}

} // namespace

int main() {
    ::pthread_attr_t attributes;
    ::pthread_t thread{};
    if (::pthread_attr_init(&attributes) != 0 ||
        ::pthread_attr_setstacksize(&attributes, kStack) != 0 ||
        ::pthread_create(&thread, &attributes, run, nullptr) != 0 ||
        ::pthread_join(thread, nullptr) != 0) {
        ::std::fputs("cannot run a thread with a small stack\n", stderr);
        return 1;
    }
    return 0;
}
