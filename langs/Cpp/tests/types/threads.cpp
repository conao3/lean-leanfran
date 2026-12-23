// Calls from several threads that share public values and Lean constants.

#include "check.hpp"

#include <thread>

int main() {
    namespace t = ::app::leanfran::types;
    using ::leanfran::Box;
    const t::Tree tree =
        t::Tree::node(Box(t::Tree::leaf(1)), Box(t::Tree::leaf(2)));
    const t::Containers containers = *t::containers_at(0);
    ::std::vector<::std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&] {
            for (int j = 0; j < 100; ++j) {
                t::Tree copy = t::mirror(t::mirror(tree));
                CHECK(copy == tree);
                copy = tree;
                CHECK(t::describe_containers(containers) == t::lines()[2]);
                CHECK(t::Holder::from_json(t::holder_at(0)->to_json()) ==
                      t::holder_at(0));
                CHECK_FAILS("$.allowed: count ≠ 4", t::Ticket(4, "").label());
                CHECK(t::constant().to_string().size() == 30);
                CHECK(t::Containers::json_schema().size() > 100);
            }
        });
    }
    for (::std::thread &thread : threads) {
        thread.join();
    }
    ::std::puts("the calls from four threads are correct");
}
