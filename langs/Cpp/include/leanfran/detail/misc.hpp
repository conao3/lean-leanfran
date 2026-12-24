#ifndef LEANFRAN_CPP_DETAIL_MISC_HPP
#define LEANFRAN_CPP_DETAIL_MISC_HPP

// The other functions of Lean's runtime: panics, debugging and the platform.
// Asynchronous tasks, promises and child processes have no declarations here,
// so the generator rejects the modules that need them.

#include "leanfran/detail/closure.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

/* Panics and debugging */

// Reports the message (consumed) and returns the default value.
[[nodiscard]] Obj lean_panic_fn(Obj default_value, Obj message) noexcept;
// Borrows the default value and returns an owned one.
[[nodiscard]] Obj lean_panic_fn_borrowed(Obj default_value,
                                         Obj message) noexcept;
// `sorry`: prints a message and exits with code 1.
[[noreturn]] Obj lean_sorry(::std::uint8_t synthetic) noexcept;

// Consume the arguments and apply `f` to `()`.
[[nodiscard]] Obj lean_dbg_trace(Obj message, Obj f) noexcept;
[[nodiscard]] Obj lean_dbg_sleep(::std::uint32_t ms, Obj f) noexcept;
[[nodiscard]] Obj lean_dbg_stack_trace(Obj f) noexcept;
// Borrows the message and returns `a`.
[[nodiscard]] Obj lean_dbg_trace_if_shared(Obj message, Obj a) noexcept;

/* Objects */

[[nodiscard]] inline ::std::size_t lean_ptr_addr(Obj a) noexcept {
    return a.bits;
}
// Consumes `a`.
inline Obj lean_void_mk(Obj a) noexcept {
    lean_dec(a);
    return lean_box(0);
}
[[nodiscard]] ::std::uint8_t lean_name_eq(Obj a, Obj b) noexcept;
[[nodiscard]] inline Obj lean_runtime_mark_persistent(Obj a) noexcept {
    return persistent(a);
}
[[nodiscard]] inline Obj lean_runtime_mark_multi_threaded(Obj a) noexcept {
    lean_mark_mt(a);
    return a;
}
inline Obj lean_runtime_hold(Obj) noexcept { return lean_box(0); }
inline Obj lean_runtime_forget(Obj) noexcept { return lean_box(0); }

/* The platform */

[[nodiscard]] inline Obj lean_system_platform_nbits(Obj) noexcept {
    return lean_box(sizeof(::std::size_t) * CHAR_BIT);
}
[[nodiscard]] ::std::uint8_t lean_system_platform_windows(Obj unit) noexcept;
[[nodiscard]] ::std::uint8_t lean_system_platform_osx(Obj unit) noexcept;
[[nodiscard]] ::std::uint8_t lean_system_platform_linux(Obj unit) noexcept;
[[nodiscard]] ::std::uint8_t lean_system_platform_emscripten(Obj unit) noexcept;
[[nodiscard]] Obj lean_system_platform_target(Obj unit) noexcept;
[[nodiscard]] ::std::uint32_t
lean_internal_get_hardware_concurrency(Obj unit) noexcept;

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
