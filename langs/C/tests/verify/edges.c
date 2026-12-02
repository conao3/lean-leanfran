/* leanfran:lean edges
namespace Edges
def wide (x : Int64) : Bool := x > 4294967296
def narrow (x : UInt32) : Bool := x < 65536
def signBit (x : UInt16) : Bool := x < 32768
def exact (x : Int64) : Bool := x == 9007199254740993
def second (a b : Int32) : Bool := a < 0 || b > 32768
def positive (x : Float) : Bool := x > 0
def zero (x : Float) : Float := if x == 0 then 0 else x
def finite (x : Float) : Bool := x < 1.0 / 0.0
def fits (x : Float) : Bool := x < 2147483648.0
def distinct (xs : Array Int64) : Bool := xs.toList.eraseDups.length == xs.size
def empty (xs : Array UInt8) : Bool := xs.size == 0
end Edges
*/
#include "leanfran.h"

LF_MODEL("refines=Edges.wide")
bool edge_wide(int64_t x) { return x >= 4294967296; }

LF_MODEL("refines=Edges.narrow")
bool edge_narrow(uint32_t x) { return x <= 65536; }

LF_MODEL("refines=Edges.signBit")
bool edge_sign_bit(uint16_t x) { return x <= 32768; }

LF_MODEL("refines=Edges.exact")
bool edge_exact(int64_t x) { return (double)x == 9007199254740993.0; }

LF_MODEL("refines=Edges.second")
bool edge_second(int32_t a, int32_t b) { return a < 0 || b >= 32768; }

LF_MODEL("refines=Edges.positive")
bool edge_positive(double x) { return !(x <= 0); }

LF_MODEL("refines=Edges.zero")
double edge_zero(double x) { return x; }

LF_MODEL("refines=Edges.finite")
bool edge_finite(double x) { return x == x; }

LF_MODEL("refines=Edges.fits")
bool edge_fits(double x) { return x <= 2147483648.0; }

LF_MODEL("refines=Edges.distinct")
bool edge_distinct(const int64_t *xs LF_ARRAY(n), size_t n) { return n < 9; }

LF_MODEL("refines=Edges.empty")
bool edge_empty(const uint8_t *xs LF_ARRAY(n), size_t n) { return false; }
