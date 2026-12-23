// The types of public headers.

#include "leanfran/types.hpp"

#ifdef LEANFRAN_CPP_RT_HPP
#error "types.hpp must not include the runtime"
#endif

#include <cstdio>
#include <cstdlib>
#include <thread>

namespace {

using ::leanfran::Box;
using ::leanfran::Bytes;
using ::leanfran::Char;
using ::leanfran::Except;
using ::leanfran::Int;
using ::leanfran::IoError;
using ::leanfran::Nat;
using ::leanfran::Unit;
using ::leanfran::ValidationError;

void check(bool ok, const char *what) {
    if (!ok) {
        ::std::fprintf(stderr, "failed: %s\n", what);
        ::std::exit(1);
    }
}
#define CHECK(e) check((e), #e)

template <class F> bool rejects(F f) {
    try {
        static_cast<void>(f());
    } catch (const ValidationError &) {
        return true;
    }
    return false;
}

struct Tree;
struct Branch {
    Box<Tree> left;
    Box<Tree> right;
    friend bool operator==(const Branch &, const Branch &) = default;
};
struct Tree {
    ::std::variant<int, Branch> node;
    friend bool operator==(const Tree &, const Tree &) = default;
};

void small_values() {
    CHECK(Unit{} == Unit{} && (Unit{} <=> Unit{}) == 0);
    static_assert(Char(U'猫').value() == U'猫' && Char() == Char(U'\0'));
    CHECK(Char(U'a') < Char(U'b'));
    CHECK(rejects([] { return Char(char32_t{0xD800}); }));
    CHECK(rejects([] { return Char(char32_t{0xDFFF}); }));
    CHECK(rejects([] { return Char(char32_t{0x110000}); }));
    CHECK(Char(char32_t{0x10FFFF}).value() == 0x10FFFF);
    CHECK(Char(char32_t{0xD7FF}) < Char(char32_t{0xE000}));

    const Bytes bytes{0, 1, 255};
    CHECK(bytes.size() == 3 && bytes.view()[2] == 255);
    CHECK(Bytes(bytes.view()) == bytes && Bytes() < bytes);

    using Same = Except<int, int>;
    CHECK(Same::ok(1).is_ok() && !Same::error(1).is_ok());
    CHECK(Same::ok(1) != Same::error(1) && Same::ok(1) == Same::ok(1));
    CHECK(Same::ok(4).value() == 4 && Same::error(5).error() == 5);
    const auto text = Except<::std::string, Bytes>::error("no");
    CHECK(!text && text.error() == "no");
    bool wrong_side = false;
    try {
        static_cast<void>(text.value());
    } catch (const ::std::bad_variant_access &) {
        wrong_side = true;
    }
    CHECK(wrong_side);

    const ValidationError error("point.x", "too big");
    const ValidationError copy = error;
    CHECK(copy.path() == "point.x" && copy.message() == "too big");
    CHECK(::std::string_view(copy.what()) == "point.x: too big");
    CHECK(::std::string_view(ValidationError("", "bad").what()) == "bad");
    CHECK(IoError("gone", 2).code() == 2);
}

void numbers() {
    constexpr ::std::uint64_t kMax = UINT64_MAX;
    const Nat big = Nat(kMax) + 1;
    CHECK(big.to_string() == "18446744073709551616" && !big.to_uint64());
    CHECK(big - 1 == Nat(kMax) && (big - 1).to_uint64() == kMax);
    CHECK(Nat(3) - 5 == 0 && Nat(3) - big == 0);
    CHECK(Nat(7) / 0 == 0 && Nat(7) % 0 == 7 && big / 0 == 0 && big % 0 == big);
    CHECK(big / 3 == Nat::parse("6148914691236517205") && big % 10 == 6);
    CHECK(Nat(kMax) * 2 > big && Nat(5) < big && big > 5 && big == big);
    CHECK(rejects([] { return Nat(-1); }));
    CHECK(rejects([] { return Nat::parse("-1"); }));
    CHECK(rejects([] { return Nat::parse(""); }));
    CHECK(big.to_double() == 18446744073709551616.0);

    const Int low = INT64_MIN;
    CHECK(low.to_int64() == INT64_MIN && !(low - 1).to_int64());
    CHECK((low - 1).to_string() == "-9223372036854775809");
    CHECK((-low).to_string() == "9223372036854775808" && -(-low) == low);
    CHECK(low - 1 < low && low - 1 < 0 && -low > 0 && Int(big) > low);
    CHECK(Int(kMax) == Int(Nat(kMax)) && Int(kMax) - Int(kMax) == 0);
    CHECK(Int(-7) / 2 == -4 && Int(-7) % 2 == 1 && Int(-7) % -2 == 1);
    CHECK(tdiv(Int(-7), 2) == -3 && tmod(Int(-7), 2) == -1);
    CHECK(tdiv(low, -1) == -low && Int(5) / 0 == 0 && Int(5) % 0 == 5);
    CHECK(Int::parse("-12") == -12 && Int::parse("-0") == 0);
    CHECK(rejects([] { return Int::parse("1x"); }));
}

Tree tower(int depth) {
    Tree t{0};
    for (int i = 1; i <= depth; ++i) {
        t = Tree{Branch{Box<Tree>(::std::move(t)), Box<Tree>(Tree{i})}};
    }
    return t;
}

void boxes() {
    const Tree a = tower(50);
    const Tree b = a;
    CHECK(a == b && a == tower(50) && !(a == tower(49)));
    const Branch &branch = ::std::get<Branch>(a.node);
    CHECK(::std::get<int>(branch.right->node) == 50);
    Box<int> x(1);
    const Box<int> y = x;
    x = Box<int>(2);
    CHECK(*x == 2 && *y == 1);

    // Threads drop their copies of one deep value.
    const Tree deep = tower(100000);
    ::std::vector<::std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([copy = deep] { CHECK(copy.node.index() == 1); });
    }
    for (::std::thread &t : threads) {
        t.join();
    }
}

} // namespace

int main() {
    small_values();
    numbers();
    boxes();
    return 0;
}
