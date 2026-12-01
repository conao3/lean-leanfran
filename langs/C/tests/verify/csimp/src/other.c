/* leanfran:lean other
def scale (x : UInt32) : UInt32 := if x < 10 then x else x * 3 + 5
def scaleTwice (x : UInt32) : UInt32 := scale (scale x)
*/
#include "leanfran.h"
#include <stdint.h>

LF_MODEL("refines=scale")
uint32_t scale(uint32_t x) {
#ifdef MOVED
    x += 1000;
#endif
    if (x < 10)
        return x;
    return x * 3 + 5;
}
