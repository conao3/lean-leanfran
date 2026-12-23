// Runs the `main` of a generated program, as the native code of Lean does.

#include "leanfran/rt.hpp"

#include <cstdio>

namespace leanfran_test {
::leanfran::rt::Obj run(::leanfran::rt::Obj args) noexcept;
} // namespace leanfran_test

int main(int argc, char **argv) {
    namespace rt = ::leanfran::rt;
    rt::Obj args = rt::lean_box(0);
    for (int i = argc - 1; i > 0; --i) {
        args = rt::mk_ctor2(1, rt::mk_string_lossy(argv[i]), args);
    }
    const rt::Owned result(leanfran_test::run(args));
    if (!rt::lean_io_result_is_ok(result.get())) {
        rt::lean_io_result_show_error(result.get());
        return 1;
    }
    return static_cast<int>(
        rt::lean_unbox_uint32(rt::lean_ctor_get(result.get(), 0)));
}
