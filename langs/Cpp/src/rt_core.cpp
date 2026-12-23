// Panics: messages, the capture of messages, and errors of the runtime.

#include "leanfran/detail/panic.hpp"

#include <cstdio>
#include <cstdlib>

namespace leanfran {
inline namespace abi1 {
namespace rt {

namespace {

thread_local PanicCapture *current_capture = nullptr;

void print_line(::std::string_view prefix, ::std::string_view text) noexcept {
    ::std::fwrite(prefix.data(), 1, prefix.size(), stderr);
    ::std::fwrite(text.data(), 1, text.size(), stderr);
    ::std::fputc('\n', stderr);
    ::std::fflush(stderr);
}

void abort_if_requested() noexcept {
    if (::std::getenv("LEAN_ABORT_ON_PANIC") != nullptr) {
        ::std::abort();
    }
}

} // namespace

void internal_panic(::std::string_view message) noexcept {
    ::std::fflush(stdout);
    print_line("INTERNAL PANIC: ", message);
    abort_if_requested();
    // The destructors of static objects do not run: other threads may use them.
    ::std::_Exit(1);
}

void out_of_memory() noexcept {
    print_line("INTERNAL PANIC: ", "out of memory");
    ::std::abort();
}

void unreachable() noexcept {
    internal_panic("unreachable code has been reached");
}

void unsupported(::std::string_view name) noexcept {
    ::std::fflush(stdout);
    print_line("leanfran-cpp does not support ", name);
    ::std::_Exit(1);
}

PanicCapture::PanicCapture() noexcept : outer_(current_capture) {
    current_capture = this;
}

PanicCapture::~PanicCapture() { current_capture = outer_; }

void report_panic(::std::string_view message) noexcept {
    if (PanicCapture *const capture = current_capture; capture != nullptr) {
        if (!capture->message_) {
            capture->message_.emplace(message);
        }
        return;
    }
    print_line("", message);
    abort_if_requested();
}

} // namespace rt
} // namespace abi1
} // namespace leanfran
