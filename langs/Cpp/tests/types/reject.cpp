// Each `CASE` but 0 must not compile: it would make a value that nothing
// checks.

#include "types.hpp"

namespace t = ::app::leanfran::types;
namespace s = ::app::std::shapes;

static_assert(::std::is_aggregate_v<t::Containers> &&
              ::std::is_aggregate_v<s::Point>);
static_assert(!::std::is_aggregate_v<t::Ticket> &&
              !::std::is_default_constructible_v<t::Ticket> &&
              !::std::is_default_constructible_v<t::Event>);
static_assert(::std::is_copy_assignable_v<t::Ticket> &&
              ::std::is_nothrow_move_constructible_v<t::Ticket>);

void f(t::Ticket &ticket, t::Event &event, s::Percent &percent) {
#if CASE == 0
    ticket = t::Ticket(1, "a");
    percent = s::Percent(1);
    event = t::Event::move(1, 2);
#elif CASE == 1
    t::Ticket value;
#elif CASE == 2
    t::Ticket value{.count = 1, .label = "a"};
#elif CASE == 3
    ticket.count() = 1;
#elif CASE == 4
    ticket.count_ = 1;
#elif CASE == 5
    t::Ticket value(::leanfran::detail::Raw(), 1, "a");
#elif CASE == 6
    t::Event value{};
#elif CASE == 7
    event = t::Event::Move{0, 0};
#elif CASE == 8
    event.get_if<t::Event::Move>()->dx = 0;
#elif CASE == 9
    percent = 200;
#elif CASE == 10
    event.state_ = t::Event::Tick{};
#elif CASE == 11
    event.visit([]<class V>(V &value) {
        if constexpr (::std::is_same_v<::std::remove_const_t<V>,
                                       t::Event::Move>) {
            value.dx = 0;
        }
    });
#elif CASE == 12
    ::leanfran::Nat value = -1.5;
#else
#error "unknown case"
#endif
    static_cast<void>(ticket);
    static_cast<void>(event);
    static_cast<void>(percent);
}
