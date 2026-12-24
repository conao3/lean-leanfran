// 日本語のコメントは、バイトと文字の位置をずらす。
#ifndef FIXTURE_SHARED_HPP
#define FIXTURE_SHARED_HPP

#include <cstddef>
#include <cstdint>

#include "markers.hpp"

namespace shop {

enum class Grade : std::uint8_t { low, middle = 5, high, top = high * 2 };
enum class Signed : std::int64_t { minimum = INT64_MIN, zero = 0, one };

constexpr std::int32_t limit = (3 << 4) | 1;
constexpr std::size_t capacity = limit * 2u;
constexpr bool enabled = limit > 10 && !false;

LEANFRAN_MODEL(shared) std::int32_t declared_first(std::int32_t value);

LEANFRAN_MODEL(shared) inline std::int32_t in_header(std::int32_t value) {
    return value ^ limit;
}

inline namespace v2 {
enum class Mode : std::uint32_t { off, on };
LEANFRAN_MODEL() constexpr bool is_on(Mode mode) noexcept {
    return mode == Mode::on;
}
} // namespace v2

} // namespace shop

#endif
