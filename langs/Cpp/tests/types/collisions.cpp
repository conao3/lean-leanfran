// The public headers in a file with its own macros and types of the same names.
// `min` and `max` are the macros of <windows.h>, the others those of
// <complex.h>, <sys/sysmacros.h> and common projects.

#ifdef __APPLE__
// macOS <sys/types.h> (included via libc++ <locale>) declares major/minor as
// inline functions rather than macros, so include it before defining the test
// macros below.
#include <sys/types.h>
#endif

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define I _Complex_I
#define major(x) ((x) >> 8)
#define minor(x) ((x) & 255)
#define check(x) (x)
#define assert(x)
#define CHECK(x) (x)
#define ERROR 0
#define OK 1
#define TRUE 1
#define FALSE 0
#define Success 0
#define None 0

namespace app {
struct Nat {};
struct Unit {};
struct Row {};
int string = 0;
} // namespace app
struct Nat {};
struct Bytes {};
struct ValidationError {};
int detail = 0;
int rt = 0;

#include "types.hpp"

#undef min
#undef max

using namespace ::app::leanfran::types;
using namespace ::app::std::shapes;

int main() {
    const Ticket ticket(1, "a");
    const Point point{1, 2};
    return checked_io(ticket) == ticket && point == Point{1, 2} &&
                   Color::red != Color::blue && app::string + detail + rt == 0
               ? 0
               : 1;
}
