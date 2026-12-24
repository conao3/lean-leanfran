// The types of public headers.

#include "leanfran/types.hpp"

#ifdef LEANFRAN_CPP_RT_HPP
#error "types.hpp must not include the runtime"
#endif

#include "leanfran/rt.hpp"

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

/* Persistent objects with fields that change */

namespace rt = ::leanfran::rt;

const char *const kLong = "a text that is longer than any small string";

int finalized = 0;
const rt::ExternalClass kCounted{
    [](void *) noexcept { finalized = finalized + 1; }};

rt::Obj counted() { return rt::lean_alloc_external(&kCounted, nullptr); }

// The static graphs of this test, which nothing frees.
rt::Obj kept[4];

rt::Obj length_of(rt::Obj text, rt::Obj token, rt::Obj) noexcept {
    const rt::Obj n = rt::lean_string_length(text);
    rt::lean_dec(text);
    rt::lean_dec(token);
    return rt::mk_ctor2(0, n, rt::mk_string(kLong));
}
void length_step(rt::TailCall &call) noexcept {
    const auto text = rt::arg<rt::Obj>(call, 0);
    const auto token = rt::arg<rt::Obj>(call, 1);
    rt::finish(call, length_of(text, token, rt::arg<rt::Obj>(call, 2)));
}

// The leak checker also sees the texts that are not freed.
void persistent_fields() {
    const rt::Obj ref = rt::lean_st_mk_ref(rt::mk_string(kLong));
    // The reference is behind another object of the static graph.
    kept[0] = rt::persistent(rt::mk_ctor1(0, ref));
    CHECK(rt::rc_load(kept[0]) == 0 && rt::rc_load(ref) == 0);
    static_cast<void>(rt::lean_st_ref_put(ref, rt::mk_string(kLong)));
    rt::lean_dec(rt::lean_st_ref_swap(ref, rt::mk_string(kLong)));
    static_cast<void>(rt::lean_st_ref_put(ref, rt::lean_box(0)));

    kept[1] = rt::persistent(rt::lean_st_mk_ref(counted()));
    static_cast<void>(rt::lean_st_ref_put(kept[1], counted()));
    CHECK(finalized == 1);
    rt::lean_dec(rt::lean_st_ref_swap(kept[1], rt::lean_box(0)));
    CHECK(finalized == 2);

    // An object that the static graph also has outside the reference stays.
    const rt::Obj both = counted();
    rt::lean_inc(both);
    kept[2] = rt::persistent(rt::mk_ctor2(0, both, rt::lean_st_mk_ref(both)));
    static_cast<void>(
        rt::lean_st_ref_put(rt::lean_ctor_get(kept[2], 1), rt::lean_box(0)));
    CHECK(finalized == 2 && rt::rc_load(both) == 0);

    const rt::Obj closure = rt::alloc_closure(length_step, 3, 2);
    rt::lean_closure_set(closure, 0, rt::mk_string(kLong));
    rt::lean_closure_set(closure, 1, counted());
    kept[3] = rt::persistent(rt::lean_mk_thunk(closure));
    const rt::Obj value = rt::lean_thunk_get(kept[3]);
    CHECK(finalized == 3 && rt::rc_load(value) == -1);
    CHECK(rt::lean_unbox(rt::lean_ctor_get(value, 0)) ==
          ::std::string_view(kLong).size());
    CHECK(rt::same(rt::lean_thunk_get(kept[3]), value));
}

} // namespace

int main() {
    small_values();
    numbers();
    boxes();
    persistent_fields();
    return 0;
}
