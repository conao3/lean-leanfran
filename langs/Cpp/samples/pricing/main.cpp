#include "generated/pricing.hpp"

#include <cstdio>

int main() {
    using sample::pricing::LineItem;
    const auto item = LineItem::from_json(R"({"cents":125,"quantity":3})");
    const auto total = sample::pricing::total(
        {item, LineItem(leanfran::Nat(100U), leanfran::Nat(2U))});
    std::printf("%s cents\n", total.to_string().c_str());
    return total == leanfran::Nat(575U) ? 0 : 1;
}
