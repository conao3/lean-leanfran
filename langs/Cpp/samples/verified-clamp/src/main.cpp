#include "clamp.hpp"

#include <cstdint>
#include <cstdio>
#include <facts.hpp>

int main() {
    for (const std::int32_t x : {-5, 0, 7, 100, 120}) {
        // The generated function calls pricing::clamp, which has a proof.
        std::printf("clamp(%d, 0, 100) = %d, percent %d\n", x,
                    pricing::clamp(x, 0, 100), lean::facts::percent(x));
    }
}
