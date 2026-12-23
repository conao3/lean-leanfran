#include <cstddef>
#include <cstdint>

#ifdef LEANFRAN_SCANNING
#define LEANFRAN_MODEL [[clang::annotate("leanfran:model")]]
#else
#define LEANFRAN_MODEL
#endif

namespace flags {

enum class Level : std::uint8_t { low, high = 7 };
constexpr std::int32_t base = 40;
constexpr std::int32_t step = base + 2;

static std::int32_t unused_function() { return 1; }

LEANFRAN_MODEL std::int32_t same(std::int32_t value, bool ignored) noexcept {
    std::int32_t shadowed = value;
    {
        std::int32_t shadowed = 1;
    }
    if (shadowed == static_cast<std::int32_t>(Level::high))
        return step;
    return shadowed;
}

LEANFRAN_MODEL std::int32_t rejected(std::int32_t value) {
    /* 位置 */ return value + 1.5;
}

} // namespace flags
