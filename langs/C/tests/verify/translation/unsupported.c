#include <fenv.h>
#include <stdio.h>
#include <stdlib.h>

#include "fixture.h"

int32_t counter = 0;

union number {
    int32_t i;
    float f;
};

int32_t pointer(int32_t *p) { return *p; }

int32_t heap(size_t n) { return malloc(n) != NULL; }

int32_t global(void) { return counter; }

int32_t static_local(void) {
    static int32_t n = 0;
    return n;
}

int32_t io(void) { return puts("x"); }

int32_t jump(int32_t a) {
    goto end;
end:
    return a;
}

int32_t fact(int32_t n) { return n <= 1 ? 1 : n * fact(n - 1); }

int32_t uses_fact(int32_t n) { return fact(n); }

int32_t variadic(int32_t n, ...) { return n; }

int32_t with_union(union number x) { return x.i; }

int32_t function_pointer(int32_t (*f)(int32_t)) { return f(1); }

int32_t volatile_local(void) {
    volatile int32_t x = 1;
    return x;
}

int32_t uninitialized(void) {
    int32_t x;
    x = 1;
    return x;
}

int32_t fallthrough(int32_t a) {
    switch (a) {
    case 1:
        a++;
    case 2:
        return a;
    }
    return 0;
}

int32_t early_break(int32_t a) {
    switch (a) {
    case 1:
        if (a > 0)
            break;
        a = 2;
        break;
    }
    return a;
}

int32_t string_literal(void) { return "ab"[0]; }

int32_t rounding(void) { return fegetround(); }

int32_t assign_value(int32_t a) {
    int32_t b = 0;
    return b = a;
}

int32_t increment_value(int32_t a) { return a++ + 1; }

int32_t comma(int32_t a) { return (a, 1); }

item set_field(item it) {
    it.qty = 2;
    return it;
}

shapes_geo_point literal(void) {
    shapes_geo_point p = {1, 2};
    return p;
}

float single(float x) { return x; }

char character(char c) { return c; }

int32_t mutable_array(int32_t *xs LF_ARRAY(n), size_t n) { return xs[0]; }

int32_t pass_array(const int32_t *xs LF_ARRAY(n), size_t n) {
    return mutable_array((int32_t *)xs, n);
}

lf_status out_value(int32_t *out) {
    *out = 1;
    return LF_OK;
}

int32_t address(void) {
    int32_t b = 0;
    return out_value(&b);
}

int32_t even(int32_t n);

int32_t odd(int32_t n) { return n == 0 ? 0 : even(n - 1); }

int32_t even(int32_t n) { return n == 0 ? 1 : odd(n - 1); }

int32_t short_circuit(int32_t a) {
    int32_t b = 0;
    return a > 0 && out_value(&b) == LF_OK;
}

int32_t head(const int32_t *xs LF_ARRAY(n), size_t n) {
    return n > 0 ? xs[0] : 0;
}

int32_t local_array(void) {
    int32_t b = 0;
    return head(&b, 1);
}

shapes_geo_color to_color(int32_t x) { return x; }

shapes_geo_color far_color(void) { return 7; }

shapes_geo_shape_rect_fields rect_of(shapes_geo_shape s) { return s.as.rect; }

lf_status overlap(const int32_t *xs LF_ARRAY(n), size_t n, int32_t *out) {
    if (n == 0)
        return LF_INVALID;
    *out = 0;
    *out = xs[0];
    return LF_OK;
}

lf_status byte_out(const int32_t *xs LF_ARRAY(n), size_t n, uint8_t *out) {
    if (n == 0)
        return LF_INVALID;
    *out = 0;
    if (xs[0] > 0)
        *out = 1;
    return LF_OK;
}

lf_status byte_array(const uint8_t *bs LF_ARRAY(n), size_t n, int32_t *out) {
    *out = (int32_t)n;
    return LF_OK;
}

lf_status sign_out(const int32_t *xs LF_ARRAY(n), size_t n, uint32_t *out) {
    *out = (uint32_t)n;
    return LF_OK;
}

lf_status enum_out(const uint32_t *xs LF_ARRAY(n), size_t n,
                   shapes_geo_color *out) {
    *out = shapes_geo_color_red;
    return LF_OK;
}

lf_status enum_array(const shapes_geo_color *cs LF_ARRAY(n), size_t n,
                     int32_t *out) {
    *out = (int32_t)n;
    return LF_OK;
}

lf_status struct_out(const int32_t *xs LF_ARRAY(n), size_t n,
                     shapes_geo_point p, shapes_geo_point *out) {
    *out = p;
    return LF_OK;
}

lf_status struct_array(const shapes_geo_point *ps LF_ARRAY(n), size_t n,
                       int32_t *out) {
    *out = (int32_t)n;
    return LF_OK;
}

lf_status union_out(const int64_t *xs LF_ARRAY(n), size_t n, shapes_geo_shape s,
                    shapes_geo_shape *out) {
    *out = s;
    return LF_OK;
}

lf_status union_array(const shapes_geo_shape *ss LF_ARRAY(n), size_t n,
                      shapes_geo_color *out) {
    *out = shapes_geo_color_red;
    return LF_OK;
}

lf_status byte_restrict(const int32_t *xs LF_ARRAY(n), size_t n,
                        uint8_t *restrict out) {
    *out = 1;
    return LF_OK;
}

lf_status union_restrict(const shapes_geo_shape *restrict ss LF_ARRAY(n),
                         size_t n, shapes_geo_color *out) {
    *out = shapes_geo_color_red;
    return LF_OK;
}

lf_status wide_out(const int32_t *xs LF_ARRAY(n), size_t n, int64_t *out) {
    *out = (int64_t)n;
    return LF_OK;
}

lf_status float_out(const int64_t *xs LF_ARRAY(n), size_t n, double *out) {
    *out = 1.0;
    return LF_OK;
}

lf_status bool_out(const int32_t *xs LF_ARRAY(n), size_t n, bool *out) {
    *out = n > 0;
    return LF_OK;
}

lf_status wide_enum(const int64_t *xs LF_ARRAY(n), size_t n,
                    shapes_geo_color *out) {
    *out = shapes_geo_color_red;
    return LF_OK;
}

lf_status wide_struct(const int64_t *xs LF_ARRAY(n), size_t n,
                      shapes_geo_point p, shapes_geo_point *out) {
    *out = p;
    return LF_OK;
}

uint64_t self_init(uint64_t p0) {
    {
        uint64_t p0 = p0 + 1;
        return p0;
    }
}

lf_status enum_pair(const shapes_geo_shade *hs LF_ARRAY(n), size_t n,
                    shapes_geo_color *out) {
    *out = shapes_geo_color_red;
    return LF_OK;
}

lf_status struct_pair(const shapes_geo_shape *ss LF_ARRAY(n), size_t n,
                      shapes_geo_point p, shapes_geo_point *out) {
    *out = p;
    return LF_OK;
}

int32_t character_constant(int32_t a) { return a == 'a'; }

int32_t character_parameter(char c) { return c; }

int32_t characters(const char *s) { return s[0]; }

bool is_empty(lf_str s) { return s.len == 0; }

enum __attribute__((packed)) small { SMALL_A, SMALL_B };

uint32_t packed_enum(uint32_t x) {
    enum small s = x;
    return s;
}

enum fixed : uint8_t { FIXED_A };

uint32_t fixed_enum(uint32_t x) {
    enum fixed f = x;
    return f;
}

int32_t character_label(int32_t a) {
    switch (a) {
    case 'a':
        return 1;
    default:
        return 2;
    }
}

int32_t range_label(int32_t a) {
    switch (a) {
    case 1 ... 3:
        return 1;
    default:
        return 2;
    }
}

int32_t not_label(int32_t a) {
    switch (a) {
    case ~0:
        return 1;
    default:
        return 2;
    }
}

__attribute__((weak)) int32_t weak_function(int32_t a) { return a; }

inline int32_t inline_function(int32_t a) { return a; }

int32_t calls_inline(int32_t a) { return inline_function(a); }

__attribute__((overloadable)) int32_t overloaded(int32_t a) { return a; }

int32_t renamed(int32_t a) __asm__("other_name");

int32_t renamed(int32_t a) { return a; }

__attribute__((noreturn)) int32_t no_return(int32_t a) { return a; }

static void clean(int32_t *p) { (void)p; }

int32_t cleanup(int32_t a) {
    int32_t b __attribute__((cleanup(clean))) = a;
    return b;
}

int32_t abs(int32_t a) { return a + 7; }

int32_t calls_abs(int32_t a) { return abs(a); }

int32_t toascii(int32_t a) { return a + 7; }

int32_t no_prototype();

int32_t calls_no_prototype(int32_t a) { return no_prototype(a); }

int32_t no_prototype(int32_t a) { return a; }

int32_t huge_constant(void) { return -9223372036854775808 < 0; }

int32_t huge_label(uint64_t a) {
    switch (a) {
    case 9223372036854775808:
        return 1;
    default:
        return 2;
    }
}

int32_t static_length(const int32_t xs[static 4] LF_ARRAY(n), size_t n) {
    return n > 0 ? xs[0] : 0;
}

#define AT_LEAST static 4

int32_t macro_length(const int32_t xs[AT_LEAST] LF_ARRAY(n), size_t n) {
    return n > 0 ? xs[0] : 0;
}

typedef int32_t any_int __attribute__((may_alias));
typedef any_int any_int2;

lf_status any_out(const int64_t *xs LF_ARRAY(n), size_t n, any_int2 *out) {
    *out = 1;
    return LF_OK;
}

typedef shapes_geo_point any_point __attribute__((may_alias));

lf_status any_struct(const int64_t *xs LF_ARRAY(n), size_t n,
                     shapes_geo_point p, any_point *out) {
    *out = p;
    return LF_OK;
}

typedef const shapes_geo_point *point_pointer;

bool same_point(point_pointer a, point_pointer b) { return a == b; }

typedef volatile shapes_geo_point device;

int32_t device_x(const device *ds LF_ARRAY(n), size_t n) {
    return ds[0].x - ds[0].x;
}

lf_status byte_struct_out(const bytes *bs LF_ARRAY(n), size_t n, int32_t *out) {
    *out = 0;
    if (n > 0 && bs[0].a > 0)
        *out = 1;
    return LF_OK;
}

typedef const int32_t *numbers;

numbers pointer_result(int32_t a) { return &counter + a; }

typedef volatile int32_t unstable;

unstable volatile_result(int32_t a) { return a; }

#undef bool
typedef int bool;

bool int_bool(int32_t a) { return a; }
