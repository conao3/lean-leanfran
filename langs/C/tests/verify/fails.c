/* leanfran:lean fails
def even (x : Int32) : Bool := x % 2 == 0
def succ (x : Int32) : Int32 := x + 1
def atLeast (x r : Int32) : Bool := r > x
def below (_x r : Int32) : Bool := r < 1000
def twice (x : Int32) : Int32 := x * 2
def same (x : Int32) : Int32 := x
def flipped (b : Bool) : Bool := !b
def firstByte (xs : Array UInt8) : UInt8 := xs.getD 0 0
def firstInt (xs : Array Int32) : Int32 := xs.getD 0 0
def summed (xs : Array UInt64) : UInt64 := xs.foldl (· + ·) 0
def half (x : Float) : Float := x / 2
def capped (x : Int32) : Int32 := if x > 100 then panic! "too big" else x
def unfinished (_x : Int32) : Int32 := sorry
*/
#include "leanfran.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

LF_MODEL("refines=succ", "requires=even")
int32_t refines_wrong(int32_t x) { return x > 100 ? x : x + 1; }

LF_MODEL("ensures=small:below", "ensures=at_least:atLeast", "requires=even")
int32_t ensures_wrong(int32_t x) { return x > 1000 ? x : x + 1; }

LF_MODEL("ensures=at_least:atLeast", "refines=succ")
int32_t both_wrong(int32_t x) { return x > 100 ? x : x + 1; }

LF_MODEL("refines=twice")
int32_t overflow(int32_t x) { return x * 2; }

LF_MODEL("refines=twice")
int32_t divide(int32_t x) { return 100 / x; }

LF_MODEL("refines=twice")
int32_t aborts(int32_t x) {
    if (x > 100)
        abort();
    return (int32_t)((uint32_t)x * 2);
}

LF_MODEL("ensures=small:below")
int32_t complains(int32_t x) {
    if (x > 100) {
        fprintf(stderr, "too big\n");
        abort();
    }
    return 0;
}

LF_MODEL("refines=same")
int32_t exits(int32_t x) {
    if (x > 100)
        exit(0);
    return x;
}

LF_MODEL("refines=same")
int32_t diverges(int32_t x) {
#ifdef DIVERGES
    volatile int32_t rest = x;
    while (rest > 100)
        ;
#endif
    return x;
}

LF_MODEL("refines=firstByte")
uint8_t first_byte(const uint8_t *xs LF_ARRAY(n), size_t n) {
    (void)n;
    return xs[0];
}

LF_MODEL("refines=firstInt")
int32_t next_int(const int32_t *xs LF_ARRAY(n), int32_t n) {
    return n == 0 ? 0 : n > 2 ? xs[n] : xs[0];
}

LF_MODEL("refines=summed")
uint64_t total(const uint64_t *xs LF_ARRAY(n), size_t n) {
    uint64_t sum = 0;
    for (size_t i = 0; i < n; i++)
        sum += xs[i] > 50 ? 50 : xs[i];
    return sum;
}

LF_MODEL("refines=half")
double half(double x) { return x > 20 ? 0 : x / 2; }

LF_MODEL("refines=capped")
int32_t capped(int32_t x) { return x; }

LF_MODEL("refines=unfinished")
int32_t unfinished(int32_t x) { return x; }

LF_MODEL("refines=same")
int32_t mixed_failure(int32_t x) {
    if (x == INT32_MIN)
        abort();
    return x == INT32_MIN / 2 ? 0 : x;
}

LF_MODEL("refines=flipped")
bool flag(bool b) { return !b; }
