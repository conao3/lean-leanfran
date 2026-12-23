#ifndef LEANFRAN_CPP_DETAIL_CLOSURE_HPP
#define LEANFRAN_CPP_DETAIL_CLOSURE_HPP

// Closures and the trampoline of tail calls between functions.

#include "leanfran/detail/object.hpp"

#include <bit>
#include <initializer_list>

namespace leanfran {
inline namespace abi1 {
namespace rt {

// The state of a trampoline. A step reads its arguments from `args`, and either
// stores the arguments and the entry of the next step, or stores its result in
// `args[0]`. A transition allocates no memory.
struct TailCall {
    using Step = void (*)(TailCall &) noexcept;

    // Calls with more arguments than this are ordinary calls. A closure of a
    // larger arity receives an array of its arguments.
    static constexpr ::std::size_t kMaxArgs = 64;

    Step next;
    ::std::uint64_t args[kMaxArgs];
};

template <class T> [[nodiscard]] inline ::std::uint64_t to_word(T v) noexcept {
    if constexpr (::std::is_same_v<T, Obj>) {
        return v.bits;
    } else if constexpr (::std::is_same_v<T, double>) {
        return ::std::bit_cast<::std::uint64_t>(v);
    } else if constexpr (::std::is_same_v<T, float>) {
        return ::std::bit_cast<::std::uint32_t>(v);
    } else {
        static_assert(::std::is_unsigned_v<T>);
        return v;
    }
}

template <class T>
[[nodiscard]] inline T from_word(::std::uint64_t w) noexcept {
    if constexpr (::std::is_same_v<T, Obj>) {
        return Obj{w};
    } else if constexpr (::std::is_same_v<T, double>) {
        return ::std::bit_cast<double>(w);
    } else if constexpr (::std::is_same_v<T, float>) {
        return ::std::bit_cast<float>(static_cast<::std::uint32_t>(w));
    } else {
        static_assert(::std::is_unsigned_v<T>);
        return static_cast<T>(w);
    }
}

template <class T>
[[nodiscard]] inline T arg(const TailCall &call, ::std::size_t i) noexcept {
    return from_word<T>(call.args[i]);
}

template <class T> inline void finish(TailCall &call, T result) noexcept {
    call.args[0] = to_word(result);
}

template <class... Ts>
inline void jump(TailCall &call, TailCall::Step next, Ts... args) noexcept {
    static_assert(sizeof...(Ts) <= TailCall::kMaxArgs);
    call.next = next;
    [[maybe_unused]] ::std::size_t i = 0;
    ((call.args[i++] = to_word(args)), ...);
}

// Runs the steps until one returns.
inline void run(TailCall &call) noexcept {
    while (call.next != nullptr) {
        const TailCall::Step step = call.next;
        call.next = nullptr;
        step(call);
    }
}

template <class R, class... Ts>
[[nodiscard]] inline R start(TailCall::Step entry, Ts... args) noexcept {
    TailCall call;
    jump(call, entry, args...);
    run(call);
    return arg<R>(call, 0);
}

struct ClosureObject {
    Object header;
    TailCall::Step entry;
    ::std::uint32_t arity;
    ::std::uint32_t num_fixed;
};

[[nodiscard]] inline Obj *closure_args(Obj o) noexcept {
    return reinterpret_cast<Obj *>(o.bits + sizeof(ClosureObject));
}

// A closure of a function that takes `arity` owned objects. It has room for all
// arguments but the last one.
[[nodiscard]] Obj alloc_closure(TailCall::Step entry, ::std::uint32_t arity,
                                ::std::uint32_t num_fixed) noexcept;
inline void lean_closure_set(Obj o, ::std::uint32_t i, Obj v) noexcept {
    closure_args(o)[i] = v;
}

// Applies `f` to `n` arguments; `f` and the arguments are consumed. The last
// call is the next step of `call`.
void tail_apply(TailCall &call, Obj f, const Obj *args,
                ::std::size_t n) noexcept;
[[nodiscard]] Obj apply(Obj f, const Obj *args, ::std::size_t n) noexcept;

inline void tail_apply(TailCall &call, Obj f,
                       ::std::initializer_list<Obj> args) noexcept {
    tail_apply(call, f, args.begin(), args.size());
}
[[nodiscard]] inline Obj apply(Obj f,
                               ::std::initializer_list<Obj> args) noexcept {
    return apply(f, args.begin(), args.size());
}

/* Thunks and finished tasks */

[[nodiscard]] Obj lean_mk_thunk(Obj closure) noexcept;
[[nodiscard]] Obj lean_thunk_pure(Obj v) noexcept;
// Evaluates the closure of `t` on the first call; the result is borrowed.
[[nodiscard]] Obj lean_thunk_get(Obj t) noexcept;
[[nodiscard]] Obj lean_thunk_get_own(Obj t) noexcept;

[[nodiscard]] Obj lean_task_pure(Obj v) noexcept;
[[nodiscard]] Obj lean_task_get_own(Obj t) noexcept;

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
