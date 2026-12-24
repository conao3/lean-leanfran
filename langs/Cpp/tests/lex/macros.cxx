#include <leanfran/embed's.hpp>
#define LEANFRAN_MODEL_ALIAS LEANFRAN_MODEL(ignored)
LEANFRAN_BLOCK(pricing, "uses: a, b", R"lean(def 価格 (a : Nat) := ")"
  -- #if 0 stays, \
  theorem x : 1 = 1 := rfl
)lean")
// LEANFRAN_MODEL(comment)
const char *text = "LEANFRAN_MODEL(string)";
namespace shop {
LEANFRAN_MODEL("pricing", f(1, 2), {3, 4})
int f(int a, int b);
LEANFRAN_MODEL() int g();
LEANFRAN_MODEL int h();
#if FEATURE
LEANFRAN_MODEL(pricing) int i();
#endif
}
LEANFRAN_BLOCK(empty, R"()")
