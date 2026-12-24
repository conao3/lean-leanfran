// Checks the functions of Contract.lean and prints JSON Schemas with documents
// for schemas.py.

#include "contract.hpp"

#include <cstdio>
#include <cstdlib>

namespace {

using namespace compare::contract;
using leanfran::Nat;
using leanfran::SchemaDialect;

void check(bool condition, const char *message) {
    if (!condition) {
        std::fprintf(stderr, "failed: %s\n", message);
        std::exit(1);
    }
}

template <class F> void rejects(const char *path, F f) {
    try {
        static_cast<void>(f());
    } catch (const leanfran::ValidationError &e) {
        check(e.path() == path, e.what());
        return;
    }
    check(false, path);
}

template <class T> void print(const char *valid, const char *invalid) {
    static_cast<void>(T::from_json(valid));
    try {
        static_cast<void>(T::from_json(invalid));
        check(false, invalid);
    } catch (const leanfran::ValidationError &) {
    }
    for (const auto dialect :
         {SchemaDialect::Draft2020_12, SchemaDialect::Draft07}) {
        std::printf("{\"schema\":%s,\"valid\":%s,\"invalid\":%s}\n",
                    T::json_schema(dialect).c_str(), valid, invalid);
    }
}

} // namespace

int main() {
    const Row row{"é", true, Nat::parse("18446744073709551616"), -1};
    check(record(row) == row && Row::from_json(row.to_json()) == row, "record");
    check(variant(Choice::empty()) == Choice::empty(), "empty");
    check(variant(Choice::row(row)) == Choice::row(row), "row");
    check(Choice::from_json(Choice::row(row).to_json()) == Choice::row(row),
          "variant JSON");

    const std::vector<std::vector<std::optional<std::uint8_t>>> rows{
        {1, std::nullopt}, {}};
    check(containers(rows) == rows, "containers");
    using Nested = std::optional<std::optional<Nat>>;
    for (const Nested &x : {Nested(), Nested(std::in_place), Nested(Nat(1))}) {
        check(nested(x) == x, "nested");
        check(nested(x).has_value() == x.has_value(), "nested levels");
        const Patch patch{x};
        check(patch_value(patch) == patch, "patch");
        check(Patch::from_json(patch.to_json()) == patch, "patch JSON");
    }
    check(alias_result(3) == Nested(Nat(3)), "alias");
    check(!optional_unit(std::nullopt) && optional_unit(leanfran::Unit()),
          "optional unit");

    check(finite(255) == 255, "finite");
    rejects("$.x", [] { return finite(256); });
    check(refined(4) == 4, "refined");
    rejects("$.x", [] { return refined(5); });
    const auto [a, rest] = widths(255, -128, UINT64_MAX, INT64_MIN);
    check(a == 255 && rest.first == -128 && rest.second.first == UINT64_MAX &&
              rest.second.second == INT64_MIN,
          "widths");
    check(checked(Ticket(7, "abc")) == Ticket(7, "abc"), "checked");
    rejects("$.positive", [] { return Ticket(0, ""); });
    rejects("$.limited", [] { return Ticket(8, ""); });
    rejects("$.allowed", [] { return Ticket(4, ""); });
    rejects("$.short", [] { return Ticket(1, "abcd"); });
    check(binary(leanfran::Bytes{0, 255}) == leanfran::Bytes{0, 255}, "binary");
    check(basic(5) == 5, "basic");

    print<Ticket>(R"({"count":7,"label":"abc"})", R"({"count":0,"label":""})");
    print<Row>(R"({"label":"","active":false,"count":0,"delta":-1})",
               R"({"label":"","active":false,"count":-1,"delta":-1})");
    print<Choice>(R"("empty")", R"({"empty":{}})");
    print<Patch>(R"({"value":{"value":{}}})", R"({"value":null})");
}
