// The values, functions and invariants of the generated types. `main lines`
// prints the samples like the Lean program, and `main schemas` prints the JSON
// Schemas with documents for tests/types/schemas.py.

#include "bill.hpp"
#include "check.hpp"
#include "corners.hpp"
#include "entries.hpp"

#ifdef LEANFRAN_CPP_RT_HPP
#error "a public header must not include the runtime"
#endif

#include <bit>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <type_traits>

namespace {

namespace t = ::app::leanfran::types;
namespace s = ::app::std::shapes;
using ::leanfran::Box;
using ::leanfran::Bytes;
using ::leanfran::Char;
using ::leanfran::Except;
using ::leanfran::Int;
using ::leanfran::Nat;
using ::leanfran::SchemaDialect;
using ::leanfran::Unit;
using ::std::string;
using ::std::vector;

const Nat kHuge = Nat::parse("123456789012345678901234567890");

/* Values */

template <class T, class Describe>
void round_trip(::std::optional<T> (*at)(const Nat &), Describe describe) {
    for (::std::uint64_t i = 0;; ++i) {
        const ::std::optional<T> x = at(i);
        if (!x) {
            CHECK(i > 0);
            return;
        }
        const T y = T::from_json(x->to_json());
        CHECK(y == *x && y.to_json() == x->to_json());
        const string text = describe(y);
        ::std::fwrite(text.data(), 1, text.size(), stdout);
        ::std::putchar('\n');
    }
}

void print_lines() {
    round_trip<t::Scalars>(t::scalars_at, t::describe_scalars);
    round_trip<t::Containers>(t::containers_at, t::describe_containers);
    round_trip<t::Holder>(t::holder_at, t::describe_holder);
}

void small_types() {
    const auto [byte, odd] = t::same_byte(t::Byte{200}, t::OddByte(3),
                                          t::Wrapped{"w"}, t::Nothing{});
    CHECK(byte == t::Byte{200} && odd.first.value() == 3);
    CHECK(odd.second.first == t::Wrapped{"w"});
    CHECK(t::Nothing{}.to_json() == "{}");
    CHECK(t::Nothing::from_json(" {} ") == t::Nothing{});

    const t::Names names{.class_2 = 1,
                         .int_2 = -2,
                         .to_json_2 = true,
                         .a_b = 4,
                         .major_2 = kHuge,
                         .value = 5,
                         .path = "p",
                         .out = "o"};
    CHECK(t::same_names(names) == names);
    CHECK(names.to_json() ==
          R"({"class":1,"int":-2,"toJson":true,"a b":4,)"
          R"("major":123456789012345678901234567890,"value":5,)"
          R"("path":"p","out":"o"})");
    CHECK(t::Names::from_json(names.to_json()) == names);

    const t::Level level = t::same_level(t::Level("n", 200, 70000));
    CHECK(level.name() == "n" && level.current() == 200 &&
          level.largest() == 70000);
    const auto swapped = t::swap({1, 2}, {"a", "b"});
    CHECK(swapped.first == t::ChoiceNat{2, 1});
    CHECK(swapped.second == t::ChoiceString{"b", "a"});
    CHECK(t::halve(t::Even(8)) == 4 && t::double_2(21).value() == 42);
    CHECK(t::sum_flags({true, false, true, true}) == 3);
    CHECK(t::constant() == kHuge);
    CHECK(t::constant_list() == vector<Nat>{1, 2, 3});
    CHECK(t::delete_2(5, 6) == 17 && t::leanfran_box_2(1, 2, 3) == 7);
    CHECK(t::ignore(t::Ticket(1, ""), 0, true) == 3);
    CHECK(t::lengths(::std::string_view("a\0é", 4), Bytes{0, 1}) ==
          ::std::pair<Nat, Nat>(3, 2));
}

void scalars() {
    const auto w = [](bool a, float h) {
        return t::words(a, Char(U'😀'), 2, -1, 9, 8, 0.5, h, s::Color::blue);
    };
    CHECK(w(true, 1.0F) == ::std::pair(Char(U'😀'), s::Color::red));
    CHECK(w(false, 1.0F).first == Char(U'x') &&
          w(true, 0.0F).first == Char(U'x'));

    // A call keeps every number, and a NaN has one pattern on both sides. Only
    // JSON rejects numbers that are not finite.
    const auto quiet = [](double x) {
        return ::std::bit_cast<::std::uint64_t>(x) == 0x7FF8000000000000U;
    };
    const auto quiet32 = [](float x) {
        return ::std::bit_cast<::std::uint32_t>(x) == 0x7FC00000U;
    };
    const double nan = ::std::bit_cast<double>(0x7FF8000000001234U);
    CHECK(quiet(t::negate_float(nan)) && quiet(t::negate_float(-nan)));
    CHECK(quiet(t::nan()));
    CHECK(::std::bit_cast<::std::uint64_t>(t::negate_float(0.0)) ==
          0x8000000000000000U);
    CHECK(::std::bit_cast<::std::uint64_t>(t::negate_float(-0.0)) == 0);
    CHECK(t::negate_float(::std::numeric_limits<double>::infinity()) ==
          -::std::numeric_limits<double>::infinity());
    const float nan32 = ::std::bit_cast<float>(0x7FC01234U);
    CHECK(quiet32(t::same_float32(nan32)) && quiet32(t::same_float32(-nan32)));
    CHECK(::std::bit_cast<::std::uint32_t>(t::same_float32(-0.0F)) ==
          0x80000000U);
    CHECK(::std::bit_cast<::std::uint32_t>(t::same_float32(0.0F)) == 0);
    {
        namespace c = ::corners;
        const auto pairs = c::float_pairs({{-nan, nan32}, {-0.0, -0.0F}});
        CHECK(quiet(pairs[1].first) && quiet32(pairs[1].second));
        CHECK(::std::signbit(pairs[0].first) &&
              ::std::signbit(pairs[0].second));
        using c::Reading;
        const Reading at = c::same_reading(Reading::at(nan, -nan32, -nan));
        const auto *const fields = at.get_if<Reading::At>();
        CHECK(quiet(fields->x) && quiet32(fields->y) && quiet(*fields->z));
        const c::Sample sample = c::same_sample({-nan, nan32, {nan, -0.0}});
        CHECK(quiet(sample.x) && quiet32(sample.y));
        CHECK(quiet(sample.rest[0]) && ::std::signbit(sample.rest[1]));
        CHECK(quiet(c::same_measure({-nan}).value));
    }
    CHECK(t::nan() != t::nan());
    CHECK(t::floats().front() == ::std::numeric_limits<double>::infinity());
    t::Scalars x = *t::scalars_at(0);
    x.double_2 = nan;
    CHECK_FAILS("$.double: JSON has no NaN and no infinity", x.to_json());
    CHECK(t::describe_scalars(x).find("9221120237041090560") != string::npos);
    x.double_2 = 0;
    x.single = -::std::numeric_limits<float>::infinity();
    CHECK_FAILS("$.single: JSON has no NaN and no infinity", x.to_json());
}

/* Invariants */

struct Thrower {
    template <class T> operator T() const { throw 1; }
};
template <::std::size_t I, class T> void lose(T &value) {
    // Generated classes have no function that can leave the variant empty.
    auto &state = const_cast<::std::remove_cvref_t<
        decltype(::leanfran::detail::Access::state(value))> &>(
        ::leanfran::detail::Access::state(value));
    try {
        state.template emplace<I>(Thrower());
    } catch (int) {
    }
    CHECK(value.valueless_by_exception());
}

// Reaches the private state of an `Except`.
using Outcome = Except<string, Int>;
struct OutcomeState {
    friend auto state(OutcomeState);
};
template <auto Member> struct Reach {
    friend auto state(OutcomeState) { return Member; }
};
template struct Reach<&Outcome::state_>;

void invariants() {
    CHECK_FAILS("$.positive: 0 < count", t::Ticket(0, ""));
    CHECK_FAILS("$.limited: count ≤ 7", t::Ticket(8, ""));
    CHECK_FAILS("$.allowed: count ≠ 4", t::Ticket(4, ""));
    CHECK_FAILS("$.short: label.length < 4", t::Ticket(1, "éééé"));
    CHECK(t::Ticket(1, "ééé").label() == "ééé");
    CHECK_FAILS("$.label: the text is not UTF-8", t::Ticket(1, "\xFF"));
    CHECK_FAILS("$.ordered: low ≤ high", t::Range(kHuge, 1));
    CHECK_FAILS("$.odd: value % 2 = 1", t::OddByte(2));
    CHECK(t::halve(t::Even(kHuge)) == kHuge / 2);
    CHECK(failure([] { return t::Even(3); }).starts_with("$"));
    CHECK_FAILS("$.move.moves: dx ≠ 0 ∨ dy ≠ 0", t::Event::move(0, 0));
    CHECK_FAILS("$.leaf.small: value < 10", t::Bounded::leaf(10));

    // A struct without invariants is checked where it is used.
    t::Containers c = *t::containers_at(0);
    c.index = 10;
    const string index = "expected a natural number below 10";
    CHECK_FAILS("$.x.index: " + index, t::describe_containers(c));
    CHECK_FAILS("$.index: " + index, c.to_json());
    CHECK_FAILS("$.index: " + index, (c.validate(), 0));
    c.index = 9;
    c.small = 5;
    CHECK(failure([&] {
              return t::describe_containers(c);
          }).starts_with("$.x.small: "));
    c.small = 0;
    c.letters.push_back(Char(U'z'));
    c.outcome = Outcome::error("\xC0\x80");
    CHECK_FAILS("$.x.outcome.error: the text is not UTF-8",
                t::describe_containers(c));
    CHECK_FAILS("$.a: the text is not UTF-8", t::lengths("\xED\xA0\x80", {}));

    t::Holder h = *t::holder_at(0);
    h.events.push_back(t::Event::say("\x80", 1));
    CHECK_FAILS("$.x.events[4].say.text: the text is not UTF-8",
                t::describe_holder(h));
    const auto color = static_cast<s::Color>(3);
    CHECK_FAILS("$.x: unknown enumerator", t::next_color(color));
    CHECK_FAILS("$: unknown enumerator", ::leanfran::to_json(color));
}

void lost_values() {
    t::Label label("a long text that is on the heap, not in the object");
    const t::Label taken = ::std::move(label);
    CHECK_FAILS("$.x.filled: text ≠ \"\"", t::same_label(label));
    CHECK_FAILS("$.filled: text ≠ \"\"", label.to_json());
    CHECK_FAILS("$.filled: text ≠ \"\"", (label.validate(), 0));
    label = taken;
    CHECK(t::same_label(label) == taken);

    t::Ping ping = t::Ping::pong(
        Box(t::Pong::ping(Box(t::Ping::zero()), Box(t::Ping::zero()))));
    const t::Ping kept = ping;
    const t::Ping moved = ::std::move(ping);
    CHECK_FAILS("$.x.pong.next: the value was moved from", t::same_ping(ping));
    CHECK_FAILS("$.pong.next: the value was moved from", ping.to_json());
    CHECK_FAILS("$.pong.next: the value was moved from", (ping.validate(), 0));
    CHECK(t::same_ping(moved) == kept && !(ping == kept));

    t::Event event = t::Event::say("text", 1);
    lose<2>(event);
    CHECK_FAILS("$.x: the value was lost in an exception",
                t::same_event(event));
    CHECK_FAILS("$: the value was lost in an exception", event.to_json());
    CHECK_FAILS("$: the value was lost in an exception", (event.validate(), 0));

    Outcome outcome = Outcome::error("text");
    try {
        (outcome.*state(OutcomeState())).emplace<1>(Thrower());
    } catch (int) {
    }
    CHECK(outcome.valueless_by_exception());
    CHECK_FAILS("$.x: the value was lost in an exception",
                t::same_outcome(outcome));
    CHECK(t::same_outcome(Outcome::ok(-3)) == Outcome::ok(-3));
}

/* Inductive types */

void inductive_types() {
    const t::Event move = t::same_event(t::Event::move(3, -4));
    CHECK(move.is<t::Event::Move>() && !move.is<t::Event::Tick>());
    CHECK(move.get_if<t::Event::Move>()->dy == -4);
    CHECK(move.get_if<t::Event::Say>() == nullptr);
    const string name = move.visit([]<class T>(const T &event) -> string {
        if constexpr (::std::is_same_v<T, t::Event::Move>) {
            return "move " + event.dx.to_string();
        } else {
            return "other";
        }
    });
    CHECK(name == "move 3");
    CHECK(t::Event::tick() == t::same_event(t::Event::tick()));
    CHECK(t::Event::tick().to_json() == R"("tick")");
    CHECK(move.to_json() == R"({"move":{"dx":3,"dy":-4}})");

    using t::Tree;
    const Tree tree =
        Tree::node(Box(Tree::leaf(1)),
                   Box(Tree::node(Box(Tree::leaf(2)), Box(Tree::leaf(3)))));
    CHECK(t::mirror(t::mirror(tree)) == tree && !(t::mirror(tree) == tree));
    CHECK(Tree::from_json(tree.to_json()) == tree);
    CHECK(t::rose_size(t::Rose::rose("a", {Box(t::Rose::rose("b", {})),
                                           Box(t::Rose::rose("c", {}))})) == 3);
    const t::Bounded bounded =
        t::Bounded::many({Box(t::Bounded::leaf(9)), Box(t::Bounded::many({}))});
    CHECK(t::same_bounded(bounded) == bounded);
    CHECK_FAILS(
        "$.many.items[1].leaf.small: value < 10",
        t::Bounded::from_json(R"({"many":{"items":[{"leaf":{"value":9}},)"
                              R"({"leaf":{"value":10}}]}})"));
}

/* Objects and names that are special cases */

template <class T> void same(T (*f)(const T &), const T &x, const char *json) {
    CHECK(f(x) == x);
    CHECK(x.to_json() == json);
    CHECK(T::from_json(json) == x);
}

void special_cases() {
    namespace c = ::corners;
    CHECK(c::last() == c::Many::c299 && c::same_many(c::last()) == c::last());
    CHECK(::leanfran::to_json(c::last()) == "\"c299\"");
    CHECK_FAILS("$.x: unknown enumerator",
                c::same_many(static_cast<c::Many>(300)));
    CHECK(c::flip(c::Switch::on) == c::Switch::off);
    CHECK(c::flip_setting({c::Switch::off}) == c::Setting{c::Switch::on});
    CHECK(c::limit_of(c::Limit(99)) == 99);
    CHECK_FAILS("$.small: value < 100", c::Limit(100));
    const c::Pair pair{{c::Switch::on}, c::Limit(7), c::Many::c256, true};
    CHECK(c::same_pair(pair) ==
          c::Pair{{c::Switch::off}, c::Limit(7), c::Many::c256, true});
    same(c::same_proven, c::Proven(), "{}");

    same(c::x, c::X::x(1, 2, 3), R"({"値":{"α":1,"x'":2,"x":3}})");
    same(c::x, c::X::is_2(), R"("is")");
    same(c::x, c::X::if_2(4, 5), R"({"if":{"else_":4,"else":5}})");
    same(c::same_string, c::StringPrime{"a", 1, {c::Switch::on}},
         R"({"λ":"a","leanfran":1,"std":["on"]})");

    using c::Deep;
    const Box<Deep> done(Deep::done());
    same(c::same_deep, Deep::pair({done, 1}),
         R"({"pair":{"x":{"fst":"done","snd":1}}})");
    using Result = Except<Box<Deep>, ::std::optional<Box<Deep>>>;
    same(c::same_deep, Deep::except(Result::error(done)),
         R"({"except":{"x":{"error":"done"}}})");
    same(c::same_deep, Deep::except(Result::ok(::std::nullopt)),
         R"({"except":{"x":{"value":{}}}})");
    same(c::same_deep, Deep::arrays({{done}, {}}, ::std::pair(done, done)),
         R"({"arrays":{"x":[["done"],[]],)"
         R"("y":{"value":{"fst":"done","snd":"done"}}}})");
    same(c::same_deep, Deep::small(9, true),
         R"({"small":{"x":9,"y":{"value":true}}})");
    CHECK(failure([] {
              return c::same_deep(Deep::small(10, {}));
          }).starts_with("$.x.small.x: "));
    same(c::same_node, c::Node{"a", {Box(c::Node{"b", {}})}},
         R"({"name":"a","children":[{"name":"b","children":[]}]})");
    CHECK(c::derive({5}, "d").to_json() ==
          R"({"toBase":{"id":5},"name":"d","parent":{"value":{"id":5}}})");
    CHECK(c::outcome(0).to_json() == R"({"failed":{"error":"zero"}})");
    CHECK(c::outcome(1).to_json() ==
          R"({"done":{"value":{"done":{"value":true}}}})");

    CHECK(c::small_byte(9) == 10);
    CHECK(failure([] { return c::small_byte(10); }).starts_with("$.x: "));
    CHECK(c::true_only(true));
    CHECK(failure([] { return c::true_only(false); }).starts_with("$.x: "));
    CHECK(c::fins({0, 2, 1}, 0) == 3);
    CHECK_FAILS("$.xs[1]: expected a natural number below 3",
                c::fins({0, 3}, 0));
    const Nat limit = Nat(~::std::uint64_t{0}) * 64 + 64;
    CHECK(c::huge_fin(limit - 1) == limit - 1);
    CHECK(failure([&] { return c::huge_fin(limit); }).starts_with("$.x: "));
    CHECK(c::option_bool(true, {::std::nullopt, false}) ==
          vector<::std::optional<bool>>{true, ::std::nullopt, false});
    CHECK(c::float_pairs({{1, 2.5F}, {-0.0, 3}}) ==
          vector<::std::pair<double, float>>{{-0.0, 3}, {1, 2.5F}});
    CHECK(c::unit_arg({}, 1) == Unit());
}

/* Constructors with the names of the parameters of generated functions */

void parameter_names() {
    using ::corners::Part;
    CHECK(::corners::next_part(Part::path) == Part::json);
    CHECK(::leanfran::to_json(Part::value) == "\"value\"");
    CHECK(::leanfran::from_json<Part>("\"bits\"") == Part::bits);
    using ::corners::Slot;
    same(::corners::same_slot, Slot::path(1), R"({"path":{"json":1}})");
    same(::corners::same_slot, Slot::json(), R"("json")");
}

/* Two headers with one namespace */

void shared_namespace() {
    const ::common::Bill bill{{125}, {3}};
    CHECK(::billing::cents(bill.price) == 125);
    CHECK(::billing::double_2({{1}, {2}}) == ::billing::Entry{{2}, {4}});
    CHECK(::common::same_bill(bill) == bill);
    CHECK(::common::Bill::from_json(bill.to_json()) == bill);
}

/* IO */

void io() {
    const auto file = ::std::filesystem::temp_directory_path() /
                      "leanfran-cpp-test-types.txt";
    ::std::ofstream(file, ::std::ios::binary) << "text\n";
    CHECK(t::read_text(file.string()) == "text\n");
    ::std::filesystem::remove(file);
    try {
        static_cast<void>(t::read_text(file.string()));
        CHECK(false);
    } catch (const ::leanfran::IoError &e) {
        CHECK(e.code() == 2);
        CHECK(string(e.what()).starts_with(
            "no such file or directory (error code: 2)"));
    }
    try {
        static_cast<void>(t::fail_with("a \"b\""));
        CHECK(false);
    } catch (const ::leanfran::IoError &e) {
        CHECK(e.code() == 0 && string(e.what()) == "a \"b\"");
    }
    CHECK(t::no_result(1) == Unit());
    CHECK(t::never_fails(kHuge) == kHuge && t::empty_error(1) == 2);
    CHECK(t::checked_io(t::Ticket(7, "x")).label() == "x");
    CHECK(t::word_io(~::std::uint64_t{0}) == 0);
}

/* JSON */

void json() {
    // Nested options keep every level.
    t::Containers c = *t::containers_at(1);
    const auto nested = [&] {
        const string text = c.to_json();
        const auto start = text.find("\"nested\":") + 9;
        CHECK(t::Containers::from_json(text) == c);
        CHECK(t::describe_containers(t::Containers::from_json(text)) ==
              t::describe_containers(c));
        return text.substr(start, text.find(",\"present\"") - start);
    };
    CHECK(nested() == "{}");
    c.nested = ::std::optional<Nat>();
    CHECK(nested() == R"({"value":{}})");
    c.nested = ::std::optional<Nat>(0);
    CHECK(nested() == R"({"value":{"value":0}})");

    CHECK(::leanfran::from_json<s::Color>(R"("green")") == s::Color::green);
    CHECK(::leanfran::to_json(s::Color::green) == R"("green")");
    const t::Wrapped text{string("\0\b\n\x1F\"\\/\x7F é😀", 15)};
    CHECK(t::Wrapped::from_json(text.to_json()) == text);
    CHECK(t::Wrapped::from_json(R"({"text":"\u00e9\uD83D\uDE00\/"})").text ==
          "é😀/");

    const auto reject = [](const string &document) {
        const string error =
            failure([&] { return t::Wrapped::from_json(document); });
        check(error.starts_with("$"), "rejects", __LINE__, document + error);
    };
    for (const char *document : {"",
                                 " ",
                                 "{",
                                 "{}",
                                 "null",
                                 "[]",
                                 R"({"text":1})",
                                 R"({"text":null})",
                                 R"({"text":"a","text":"b"})",
                                 R"({"text":"a","\u0074ext":"b"})",
                                 R"({"text":"a","more":1})",
                                 R"({"text":"a"} x)",
                                 R"({"text":"a"}{})",
                                 R"({"text":"a",})",
                                 R"({text:"a"})",
                                 R"({'text':'a'})",
                                 R"({"text":"\uD83D"})",
                                 R"({"text":"\uDE00\uD83D"})",
                                 R"({"text":"\uD83Dx"})",
                                 R"({"text":"\x41"})",
                                 R"({"text":"\u00g0"})",
                                 "{\"text\":\"\xFF\"}",
                                 "{\"text\":\"\xC0\x80\"}",
                                 "{\"text\":\"\xED\xA0\x80\"}",
                                 "{\"text\":\"\xF4\x90\x80\x80\"}",
                                 "{\"text\":\"a\nb\"}",
                                 "\xEF\xBB\xBF{\"text\":\"a\"}",
                                 "{\"text\":\"a\"}\v",
                                 "// c\n{\"text\":\"a\"}"}) {
        reject(document);
    }
    reject(string("{\"text\":\"a\0b\"}", 14));

    const auto range = [](const string &low) {
        return R"({"low":)" + low + R"(,"high":)" + string(4096, '9') + "}";
    };
    CHECK(t::Range::from_json(range("0")).low() == 0);
    CHECK(t::Range::from_json(range("-0")).low() == 0);
    CHECK(t::Range::from_json(range(string(4096, '9'))).low() > kHuge);
    for (const string &low :
         {string("-1"), string("01"), string("1.0"), string("1e2"),
          string("+1"), string("-"), string("0x1"), string("NaN"),
          string("\"1\""), string("true"), string(4097, '9')}) {
        const string error =
            failure([&] { return t::Range::from_json(range(low)); });
        check(error.starts_with("$"), "rejects", __LINE__, low);
    }

    const auto deep = [](int levels) {
        string document = R"({"leaf":{"value":1}})";
        // Two levels each.
        for (int i = 1; i < levels; ++i) {
            document = R"({"many":{"items":[)" + document + "]}}";
        }
        return document;
    };
    CHECK(t::Bounded::from_json(deep(42)).to_json() == deep(42));
    CHECK(failure([&] {
              return t::Bounded::from_json(deep(44));
          }).find("128 levels") != string::npos);
}

/* JSON Schema */

struct Documents {
    vector<string> valid;
    vector<string> invalid;
    // Documents that only `from_json` rejects.
    vector<string> unchecked;
};

const char *separator = "";

template <class T> void print_schema(const char *name, const Documents &d) {
    const auto list = [](const vector<string> &documents) {
        string text = "[";
        for (const string &x : documents) {
            text += (text.size() == 1 ? "" : ",") + x;
        }
        return text + "]";
    };
    for (const string &x : d.valid) {
        const T value = ::leanfran::from_json<T>(x);
        check(::leanfran::from_json<T>(::leanfran::to_json(value)) == value,
              name, __LINE__, x);
    }
    for (const auto *documents : {&d.invalid, &d.unchecked}) {
        for (const string &x : *documents) {
            check(failure([&] {
                      return ::leanfran::from_json<T>(x);
                  }).starts_with("$"),
                  name, __LINE__, x);
        }
    }
    ::std::printf(
        "%s{\"name\":\"%s\",\"draft2020\":%s,\"draft07\":%s,\"openapi\":%s,"
        "\"valid\":%s,\"invalid\":%s,\"unchecked\":%s}\n",
        separator, name, ::leanfran::json_schema<T>().c_str(),
        ::leanfran::json_schema<T>(SchemaDialect::Draft07).c_str(),
        ::leanfran::json_schema<T>(SchemaDialect::OpenApi30).c_str(),
        list(d.valid).c_str(), list(d.invalid).c_str(),
        list(d.unchecked).c_str());
    separator = ",";
}

// `text` with the first `from` replaced.
string with(string text, const string &from, const string &to) {
    const auto at = text.find(from);
    CHECK(at != string::npos);
    return text.replace(at, from.size(), to);
}

void print_schemas() {
    ::std::printf("[");
    const string scalars = t::scalars_at(0)->to_json();
    print_schema<t::Scalars>(
        "Scalars",
        {{scalars, t::scalars_at(1)->to_json(),
          with(scalars, "\"u8\":255", "\"u8\":0"),
          with(scalars, "\"double\":0.1", "\"double\":-2e-3")},
         {with(scalars, "\"flag\":true", "\"flag\":1"),
          with(scalars, "\"letter\":\"λ\"", "\"letter\":\"\""),
          with(scalars, "\"letter\":\"λ\"", "\"letter\":\"ab\""),
          with(scalars, "\"u8\":255", "\"u8\":256"),
          with(scalars, "\"u8\":255", "\"u8\":-1"),
          with(scalars, "\"u8\":255", "\"u8\":\"1\""),
          with(scalars, "\"u8\":255,", ""),
          with(scalars, "\"u8\":255,", "\"u8\":1,\"more\":1,"),
          with(scalars, "\"u16\":65535", "\"u16\":65536"),
          with(scalars, "\"u32\":4294967295", "\"u32\":4294967296"),
          with(scalars, "18446744073709551615", "18446744073709551616"),
          with(scalars, "\"i8\":-128", "\"i8\":-129"),
          with(scalars, "\"i16\":-32768", "\"i16\":32768"),
          with(scalars, "\"i32\":-2147483648", "\"i32\":2147483648"),
          with(scalars, "-9223372036854775808", "9223372036854775808"),
          with(scalars, "\"AP8B\"", "\"AP8\""),
          with(scalars, "\"AP8B\"", "\"A-8B\""),
          with(scalars, "\"AP8B\"", "\"AB==\""),
          with(scalars, "\"double\":0.1", "\"double\":1e999"),
          with(scalars, "\"nothing\":null", "\"nothing\":0"),
          with(scalars, "\"blue\"", "\"Blue\""),
          "null",
          "[]"},
         {with(scalars, "\"u8\":255", "\"u8\":255.0")}});
    const string containers = t::containers_at(0)->to_json();
    print_schema<t::Containers>(
        "Containers",
        {{containers, t::containers_at(1)->to_json()},
         {with(containers, "\"index\":9", "\"index\":10"),
          with(containers, "\"index\":9", "\"index\":-1"),
          with(containers, "\"small\":4", "\"small\":5"),
          with(containers, "\"nested\":{\"value\":{}}", "\"nested\":null"),
          with(containers, "\"nested\":{\"value\":{}}",
               "\"nested\":{\"value\":1}"),
          with(containers, "\"present\":{\"value\":null}", "\"present\":null"),
          with(containers, "{\"value\":-98765432109876543210}",
               "{\"value\":1,\"error\":\"\"}"),
          with(containers, "{\"value\":-98765432109876543210}", "{}"),
          with(containers, "\"snd\":\"x\"", "\"snd\":1"),
          with(containers, "\"snd\":\"x\"", "\"snd\":\"x\",\"third\":1"),
          with(containers, "[true,false,true]", "{}")},
         {}});
    print_schema<t::Ticket>(
        "Ticket",
        {{R"({"count":1,"label":"ééé"})", R"({"label":"","count":7})"},
         {R"({"count":0,"label":""})", R"({"count":8,"label":""})",
          R"({"count":1,"label":"éééé"})", R"({"count":1})"},
         {R"({"count":4,"label":""})"}});
    print_schema<t::Holder>(
        "Holder",
        {{t::holder_at(0)->to_json(), t::holder_at(1)->to_json()},
         {with(t::holder_at(0)->to_json(), "\"percent\":{\"value\":100}",
               "\"percent\":{\"value\":101}"),
          with(t::holder_at(0)->to_json(), "\"tick\"", "{\"tick\":{}}"),
          with(t::holder_at(0)->to_json(), "\"tick\"", "\"move\"")},
         {with(t::holder_at(0)->to_json(), "\"high\":2", "\"high\":1"),
          with(t::holder_at(0)->to_json(), "\"dy\":-1", "\"dy\":0")}});
    print_schema<t::Tree>(
        "Tree",
        {{R"({"leaf":{"value":0}})",
          R"({"node":{"left":{"leaf":{"value":1}},"right":{"leaf":{"value":2}}}})"},
         {R"({"node":{"left":{"leaf":{"value":1}}}})",
          R"({"leaf":{"value":-1}})", R"({"leaf":{"value":1},"node":{}})",
          R"("leaf")", "{}"},
         {}});
    print_schema<t::Rose>(
        "Rose",
        {{R"({"rose":{"label":"a","children":[{"rose":{"label":"b","children":[]}}]}})"},
         {R"({"rose":{"label":"a","children":[1]}})"},
         {}});
    print_schema<t::Ping>(
        "Ping",
        {{R"("zero")",
          R"({"pong":{"next":{"ping":{"next":"zero","note":{"value":"zero"}}}}})"},
         {R"({"pong":{"next":"zero"}})",
          R"({"pong":{"next":{"ping":{"next":"zero","note":null}}}})"},
         {}});
    print_schema<t::Names>(
        "Names",
        {{R"({"class":1,"int":-2,"toJson":true,"a b":4,"major":3,"value":5,"path":"","out":""})"},
         {R"({"class_2":1,"int":-2,"toJson":true,"a b":4,"major":3,"value":5,"path":"","out":""})"},
         {}});
    print_schema<t::Nothing>("Nothing", {{"{}"}, {"null", R"({"a":1})"}, {}});
    print_schema<t::OddByte>(
        "OddByte",
        {{R"({"value":255})"}, {R"({"value":257})"}, {R"({"value":2})"}});
    print_schema<t::Even>(
        "Even",
        {{R"({"value":2})"}, {"2", R"({"value":-2})"}, {R"({"value":3})"}});
    print_schema<s::Color>("Color",
                           {{R"("red")"}, {R"("Red")", "0", "null"}, {}});
    print_schema<::corners::Deep>(
        "Deep", {{R"("done")", R"({"except":{"x":{"error":"done"}}})",
                  R"({"arrays":{"x":[["done"]],"y":{}}})"},
                 {R"({"except":{"x":{"error":"done","value":{}}}})",
                  R"({"small":{"x":10,"y":{}}})"},
                 {}});
    print_schema<::corners::Node>(
        "Node", {{R"({"name":"a","children":[{"name":"b","children":[]}]})"},
                 {R"({"name":"a","children":[{"name":"b"}]})"},
                 {}});
    print_schema<::corners::Derived>(
        "Derived",
        {{R"({"toBase":{"id":5},"name":"d","parent":{"value":{"id":5}}})"},
         {R"({"toBase":{"id":5},"name":"d","parent":{"value":{"id":-5}}})"},
         {}});
    print_schema<::corners::Many>("Many", {{R"("c299")"}, {R"("c300")"}, {}});
    ::std::printf("]\n");
}

} // namespace

int main(int argc, char **argv) {
    const string mode = argc > 1 ? argv[1] : "";
    if (mode == "lines") {
        print_lines();
    } else if (mode == "schemas") {
        print_schemas();
    } else {
        small_types();
        scalars();
        invariants();
        lost_values();
        inductive_types();
        special_cases();
        parameter_names();
        shared_namespace();
        io();
        json();
        ::std::puts("the values, invariants, JSON and IO are correct");
    }
}
