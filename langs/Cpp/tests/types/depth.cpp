// Destroys public values that are 100,000 levels deep on a stack of 256 KiB,
// and converts values at the largest depth.

#include "check.hpp"

#include <pthread.h>

namespace {

namespace t = ::app::leanfran::types;
using ::leanfran::Box;

constexpr int kDeep = 100000;
// The levels of a conversion, `Path::kMaxDepth`.
constexpr int kLimit = 10000;

t::Chain chain(int levels) {
    t::Chain value = t::Chain::stop();
    for (int i = 0; i < levels; ++i) {
        value = t::Chain::link(i, Box(::std::move(value)));
    }
    return value;
}

t::Rose rose(int levels) {
    t::Rose value = t::Rose::rose("", {});
    for (int i = 0; i < levels; ++i) {
        ::std::vector<Box<t::Rose>> children;
        children.emplace_back(::std::move(value));
        value = t::Rose::rose("a", ::std::move(children));
    }
    return value;
}

t::Ping ping(int levels) {
    t::Ping value = t::Ping::zero();
    for (int i = 0; i < levels; i += 2) {
        value = t::Ping::pong(
            Box(t::Pong::ping(Box(::std::move(value)), ::std::nullopt)));
    }
    return value;
}

t::Tree tree(int levels) {
    t::Tree value = t::Tree::leaf(0);
    for (int i = 0; i < levels; ++i) {
        value = t::Tree::node(Box(value), Box(::std::move(value)));
    }
    return value;
}

template <class T> void destroy(T value, const char *name) {
    {
        // The last owner frees the levels, and a copy shares them.
        const T copy = value;
        const T moved = ::std::move(value);
    }
    ::std::printf("%s\n", name);
}

void *small_stack(void *) {
    destroy(chain(kDeep), "a list of 100,000 values");
    destroy(rose(kDeep), "a type inside a vector of itself");
    destroy(ping(kDeep), "two types that contain each other");
    destroy(tree(kDeep), "a tree that shares its subtrees");
    return nullptr;
}

// The message for a value with more than `kLimit` levels, without its path.
template <class F> void too_deep(F f, const char *name) {
    const ::std::string error = failure(f);
    CHECK(error.starts_with("$"));
    CHECK(error.ends_with(": the value has more than 10000 levels"));
    ::std::printf("%s\n", name);
}

template <class T, class F> void convert(const T &value, F same) {
    CHECK(same(value) == value);
    CHECK(value.to_json().size() > static_cast<::std::size_t>(kLimit));
    value.validate();
}

} // namespace

int main() {
    ::pthread_attr_t attributes;
    ::pthread_t thread{};
    CHECK(::pthread_attr_init(&attributes) == 0);
    CHECK(::pthread_attr_setstacksize(&attributes, 256 * 1024) == 0);
    CHECK(::pthread_create(&thread, &attributes, small_stack, nullptr) == 0);
    CHECK(::pthread_join(thread, nullptr) == 0);
    CHECK(::pthread_attr_destroy(&attributes) == 0);

    // The parameter is the first level. A child of a `Rose` has two: the field
    // and the item.
    convert(chain(kLimit - 1), t::same_chain);
    convert(rose(kLimit / 2 - 1), t::same_rose);
    convert(ping(kLimit - 2), t::same_ping);
    ::std::puts("conversions of 10,000 levels");
    too_deep([] { return t::same_chain(chain(kLimit)); }, "a deep argument");
    too_deep([] { return t::same_ping(ping(kLimit)); },
             "a deep mutual argument");
    too_deep([] { return t::same_rose(rose(kDeep)); }, "a deep vector");
    too_deep([] { return chain(kDeep).to_json(); }, "a deep value as JSON");
    too_deep([] { return t::chain_of(kDeep); }, "a deep result of Lean");
}
