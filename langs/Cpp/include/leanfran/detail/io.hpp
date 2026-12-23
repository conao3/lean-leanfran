#ifndef LEANFRAN_CPP_DETAIL_IO_HPP
#define LEANFRAN_CPP_DETAIL_IO_HPP

// `IO`: results, errors, files, streams, references, clocks and the process.
//
// An `IO` action returns an `EST.Out`: `ok` (constructor 0) or `error`
// (constructor 1) with one field. A `BaseIO` action returns its value. The
// world token has no representation. Arguments are borrowed unless a comment
// says otherwise.

#include "leanfran/detail/closure.hpp"

namespace leanfran {
inline namespace abi1 {
namespace rt {

/* Results */

// Consume the value.
[[nodiscard]] inline Obj lean_io_result_mk_ok(Obj v) noexcept {
    return mk_ctor1(0, v);
}
[[nodiscard]] inline Obj lean_io_result_mk_error(Obj e) noexcept {
    return mk_ctor1(1, e);
}
[[nodiscard]] inline bool lean_io_result_is_ok(Obj r) noexcept {
    return header(r)->m_tag == 0;
}
// Consumes `r`, a result `ok`.
[[nodiscard]] Obj lean_io_result_take_value(Obj r) noexcept;
// Prints `uncaught exception: <error>` for a result `error`.
void lean_io_result_show_error(Obj r) noexcept;
// The value of the `initialize` action whose result is `r` (consumed). An error
// stops the program.
[[nodiscard]] Obj init_value(Obj r) noexcept;

/* Errors */

// `IO.userError`; consumes the message.
[[nodiscard]] Obj lean_mk_io_user_error(Obj message) noexcept;
// The `IO.Error` of an `errno` value; `file` is the file name or null.
[[nodiscard]] Obj lean_decode_io_error(int code, Obj file) noexcept;
// The same for a call that Lean's runtime makes through libuv.
[[nodiscard]] Obj decode_uv_error(int code, Obj file) noexcept;
// `IO.Error.toString`.
[[nodiscard]] ::std::string io_error_to_string(Obj e) noexcept;

/* Files */

[[nodiscard]] Obj lean_io_prim_handle_mk(Obj path,
                                         ::std::uint8_t mode) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_flush(Obj h) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_put_str(Obj h, Obj s) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_write(Obj h, Obj bytes) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_get_line(Obj h) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_read(Obj h, ::std::size_t n) noexcept;
[[nodiscard]] ::std::uint8_t lean_io_prim_handle_is_tty(Obj h) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_rewind(Obj h) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_truncate(Obj h) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_lock(Obj h,
                                           ::std::uint8_t exclusive) noexcept;
[[nodiscard]] Obj
lean_io_prim_handle_try_lock(Obj h, ::std::uint8_t exclusive) noexcept;
[[nodiscard]] Obj lean_io_prim_handle_unlock(Obj h) noexcept;

[[nodiscard]] Obj lean_io_read_dir(Obj path) noexcept;
[[nodiscard]] Obj lean_io_metadata(Obj path) noexcept;
[[nodiscard]] Obj lean_io_symlink_metadata(Obj path) noexcept;
[[nodiscard]] Obj lean_io_create_dir(Obj path) noexcept;
[[nodiscard]] Obj lean_io_remove_dir(Obj path) noexcept;
[[nodiscard]] Obj lean_io_remove_file(Obj path) noexcept;
[[nodiscard]] Obj lean_io_rename(Obj from, Obj to) noexcept;
[[nodiscard]] Obj lean_io_hard_link(Obj file, Obj link) noexcept;
// Consumes `path`.
[[nodiscard]] Obj lean_io_realpath(Obj path) noexcept;
[[nodiscard]] Obj lean_chmod(Obj path, ::std::uint32_t mode) noexcept;
[[nodiscard]] Obj lean_io_create_tempfile() noexcept;
[[nodiscard]] Obj lean_io_create_tempdir() noexcept;

/* Streams */

[[nodiscard]] Obj lean_get_stdin() noexcept;
[[nodiscard]] Obj lean_get_stdout() noexcept;
[[nodiscard]] Obj lean_get_stderr() noexcept;
// Set the stream of the thread and return the old one; consume the stream.
[[nodiscard]] Obj lean_get_set_stdin(Obj s) noexcept;
[[nodiscard]] Obj lean_get_set_stdout(Obj s) noexcept;
[[nodiscard]] Obj lean_get_set_stderr(Obj s) noexcept;

/* References */

// Consumes `v`, as the functions below do.
[[nodiscard]] Obj lean_st_mk_ref(Obj v) noexcept;
[[nodiscard]] Obj lean_st_ref_get(Obj r) noexcept;
Obj lean_st_ref_put(Obj r, Obj v) noexcept;
[[nodiscard]] Obj lean_st_ref_swap(Obj r, Obj v) noexcept;
[[nodiscard]] Obj lean_st_ref_take(Obj r) noexcept;
[[nodiscard]] ::std::uint8_t lean_st_ref_ptr_eq(Obj a, Obj b) noexcept;

/* Clocks and the process */

[[nodiscard]] Obj lean_io_mono_ms_now() noexcept;
[[nodiscard]] Obj lean_io_mono_nanos_now() noexcept;
[[nodiscard]] Obj lean_get_current_time() noexcept;
[[nodiscard]] Obj lean_io_getenv(Obj name) noexcept;
[[nodiscard]] Obj lean_io_app_path() noexcept;
[[nodiscard]] Obj lean_io_current_dir() noexcept;
[[nodiscard]] ::std::uint64_t lean_io_get_tid() noexcept;
[[nodiscard]] Obj lean_io_get_random_bytes(::std::size_t n) noexcept;
[[noreturn]] Obj lean_io_exit(::std::uint8_t code) noexcept;
[[noreturn]] Obj lean_io_force_exit(::std::uint8_t code) noexcept;
// Consume the action.
[[nodiscard]] Obj lean_io_timeit(Obj message, Obj action) noexcept;
[[nodiscard]] Obj lean_io_allocprof(Obj message, Obj action) noexcept;
[[nodiscard]] Obj lean_io_get_num_heartbeats() noexcept;
// Consumes `n`.
Obj lean_io_set_heartbeats(Obj n) noexcept;
[[nodiscard]] inline ::std::uint8_t lean_io_initializing() noexcept {
    return 0;
}

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
