#ifndef LEANFRAN_CPP_DETAIL_MISC_HPP
#define LEANFRAN_CPP_DETAIL_MISC_HPP

// The other functions of Lean's runtime: panics, debugging, the platform, and
// the functions that this runtime does not implement.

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

/* Tasks, promises and child processes. A call stops the program. */

[[noreturn]] Obj lean_task_spawn(Obj f, Obj prio) noexcept;
[[noreturn]] Obj lean_task_map(Obj f, Obj t, Obj prio,
                               ::std::uint8_t sync) noexcept;
[[noreturn]] Obj lean_task_bind(Obj t, Obj f, Obj prio,
                                ::std::uint8_t sync) noexcept;
[[noreturn]] Obj lean_io_as_task(Obj act, Obj prio) noexcept;
[[noreturn]] Obj lean_io_map_task(Obj f, Obj t, Obj prio,
                                  ::std::uint8_t sync) noexcept;
[[noreturn]] Obj lean_io_bind_task(Obj t, Obj f, Obj prio,
                                   ::std::uint8_t sync) noexcept;
[[noreturn]] Obj lean_io_cancel(Obj t) noexcept;
[[noreturn]] ::std::uint8_t lean_io_check_canceled() noexcept;
[[noreturn]] ::std::uint8_t lean_io_get_task_state(Obj t) noexcept;
[[noreturn]] Obj lean_io_wait(Obj t) noexcept;
[[noreturn]] Obj lean_io_wait_any(Obj tasks) noexcept;
[[noreturn]] Obj lean_io_promise_new() noexcept;
[[noreturn]] Obj lean_io_promise_resolve(Obj v, Obj promise) noexcept;
[[noreturn]] Obj lean_io_promise_result_opt(Obj promise) noexcept;
[[noreturn]] Obj lean_option_get_or_block(Obj o) noexcept;
[[noreturn]] Obj lean_io_process_spawn(Obj args) noexcept;
[[noreturn]] Obj lean_io_process_child_wait(Obj cfg, Obj child) noexcept;
[[noreturn]] Obj lean_io_process_child_try_wait(Obj cfg, Obj child) noexcept;
[[noreturn]] Obj lean_io_process_child_kill(Obj cfg, Obj child) noexcept;
[[noreturn]] Obj lean_io_process_child_take_stdin(Obj cfg, Obj child) noexcept;
[[noreturn]] ::std::uint32_t lean_io_process_child_pid(Obj cfg,
                                                       Obj child) noexcept;
[[noreturn]] Obj lean_io_process_get_current_dir() noexcept;
[[noreturn]] Obj lean_io_process_set_current_dir(Obj path) noexcept;
[[noreturn]] ::std::uint32_t lean_io_process_get_pid() noexcept;

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
