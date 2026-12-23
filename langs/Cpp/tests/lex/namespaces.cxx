namespace a {
int first(int x) { return g(x); }
namespace b::c { int inner(); }
namespace { int hidden(); }
inline namespace v1 { int versioned(); }
}
namespace [[deprecated]] a::inline v2 { int second(); }
namespace a { int again(); struct S { int member(); }; int k = first(3); int braces{first(4)}; }
namespace alias = a::b;
using namespace a;
extern "C" { int linkage(); }
extern "C" int single();
int a::b::c::inner() { return 1; }
static_assert(a::first(1) == 1);
int global(int);
namespace open {
#ifdef X
int split(int x) {
#else
int split(long x) {
#endif
  return 0; }
int afterSplit();
}
