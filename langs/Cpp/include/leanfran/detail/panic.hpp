#ifndef LEANFRAN_CPP_DETAIL_PANIC_HPP
#define LEANFRAN_CPP_DETAIL_PANIC_HPP

#include <optional>
#include <string>
#include <string_view>

namespace leanfran {
inline namespace abi1 {
namespace rt {

// Prints `INTERNAL PANIC: <message>` to stderr and exits with code 1.
[[noreturn]] void internal_panic(::std::string_view message) noexcept;
// Prints a message to stderr and aborts.
[[noreturn]] void out_of_memory() noexcept;
[[noreturn]] void unreachable() noexcept;
// Stops the program at a function that this runtime does not implement.
[[noreturn]] void unsupported(::std::string_view name) noexcept;

// While a `PanicCapture` is alive, a Lean panic on its thread keeps its message
// here instead of printing it. The innermost capture records the first message.
class PanicCapture {
  public:
    PanicCapture() noexcept;
    ~PanicCapture();
    PanicCapture(const PanicCapture &) = delete;
    PanicCapture &operator=(const PanicCapture &) = delete;

    [[nodiscard]] bool panicked() const noexcept {
        return message_.has_value();
    }
    // The first message, `PANIC at <function> <module>:<line>:<column>: ...`.
    [[nodiscard]] const ::std::optional<::std::string> &
    message() const noexcept {
        return message_;
    }

  private:
    friend void report_panic(::std::string_view message) noexcept;

    ::std::optional<::std::string> message_;
    PanicCapture *outer_;
};

// Reports the message of a Lean panic; the program continues.
void report_panic(::std::string_view message) noexcept;

} // namespace rt
} // namespace abi1
} // namespace leanfran

#endif
