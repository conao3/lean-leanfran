#include "models.h"
#include "other.h"
#include "rich.h"
#include "use.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#define CALL(expr)                                                             \
    do {                                                                       \
        lf_error error = {0};                                                  \
        if ((expr) != LF_OK) {                                                 \
            fprintf(stderr, "%s: %s\n", #expr,                                 \
                    error.message ? error.message : "failed");                 \
            exit(1);                                                           \
        }                                                                      \
    } while (0)

static void points(const char *name, rich_box b) {
    printf("%s = {%d, %d} {%d, %d}\n", name, b.a.x, b.a.y, b.b.x, b.b.y);
}

static void first8(size_t len) {
    int32_t *items = calloc(len, sizeof *items);
    int32_t direct, used;
    for (size_t i = 0; i < len; i++)
        items[i] = 42;
    rich_array_int32 xs = {items, len};
    CALL(rich_first_or8(&xs, 5, &direct, &error));
    CALL(rich_use_first8(&xs, &used, &error));
    printf("first8 %zu = %d %d\n", len, direct, used);
    free(items);
}

int main(void) {
    uint64_t u64, v64;
    uint32_t u32, v32;
    uint8_t u8;
    int64_t i64, j64;
    int32_t i32, j32;
    int16_t i16, j16;
    bool flag, other;
    double f64, g64;
    lf_str text;
    lf_nat nat;
    rich_point p = {2, 9}, q = {INT32_MIN, -5}, out;
    rich_box box = {p, q}, same;
    rich_level level;
    CALL(leanfran_init(&error));

    CALL(rich_greet(42, &text, &error));
    printf("greet = %.*s\n", (int)text.len, text.ptr);
    lf_free(text.ptr);
    CALL(rich_table_sum(10, &i32, &error));
    CALL(rich_collatz(27, 0, &u64, &error));
    printf("tableSum = %d, collatz = %" PRIu64 "\n", i32, u64);
    int32_t ints[] = {4, 5, 6};
    rich_array_int32 xs = {ints, 3}, none = {NULL, 0};
    CALL(rich_sum_arr(&xs, &i32, &error));
    nat = lf_nat_from_u64(90);
    lf_nat fib;
    CALL(rich_fib(&nat, &fib, &error));
    CALL(lf_nat_to_dec(&fib, &text, &error));
    printf("sumArr = %d, fib = %.*s\n", i32, (int)text.len, text.ptr);
    lf_free(text.ptr);
    rich_shape circle = {rich_shape_circle, {.circle = {5}}};
    rich_shape square = {rich_shape_square, {.square = {6}}};
    rich_shape large = {rich_shape_square, {.square = {60}}};
    CALL(rich_area(&circle, &i32, &error));
    CALL(rich_area(&square, &j32, &error));
    printf("area = %d %d\n", i32, j32);
    CALL(rich_with_default(3, &out, &error));
    CALL(rich_same_point(&p, &q, &flag, &error));
    printf("withDefault = {%d, %d}, samePoint = %d\n", out.x, out.y, flag);
    CALL(rich_origin(&out, &error));
    printf("origin = {%d, %d}\n", out.x, out.y);

    CALL(rich_sum_to(100, &u64, &error));
    CALL(rich_twice(100, &v64, &error));
    printf("sumTo = %" PRIu64 ", twice = %" PRIu64, u64, v64);
    CALL(use_thrice(100, &u64, &error));
    CALL(rich_sum_to(200, &v64, &error));
    printf(", thrice = %" PRIu64 ", sumTo(200) = %" PRIu64 "\n", u64, v64);
    uint8_t bytes[] = {3, 4, 10};
    rich_array_uint8 ns = {bytes, 3};
    rich_array_uint64 totals;
    CALL(rich_sums(&ns, &totals, &error));
    printf("sums =");
    for (size_t i = 0; i < totals.len; i++)
        printf(" %" PRIu64, totals.items[i]);
    rich_array_uint64_free(&totals);
    CALL(rich_length_of(&ns, &u64, &error));
    printf(", lengthOf = %" PRIu64 "\n", u64);

    CALL(rich_half(100, &u64, &error));
    CALL(rich_quarter(100, &v64, &error));
    printf("half = %" PRIu64 ", quarter = %" PRIu64, u64, v64);
    uint64_t longs[] = {100, 5};
    rich_array_uint64 halves = {longs, 2};
    CALL(rich_half_sum(&halves, &u64, &error));
    CALL(rich_half_io(100, &v64, &error));
    printf(", halfSum = %" PRIu64 ", halfIO = %" PRIu64, u64, v64);
    CALL(rich_half_or(100, &u64, &error));
    CALL(rich_use_ops(100, &v64, &error));
    printf(", halfOr = %" PRIu64 ", useOps = %" PRIu64 "\n", u64, v64);

    CALL(rich_first_or(&xs, 1, &i32, &error));
    CALL(rich_use_first(&none, &j32, &error));
    printf("firstOr = %d, useFirst = %d\n", i32, j32);
    first8(100);
    first8(127);
    first8(128);
    first8(256);

    CALL(rich_point_sum(&q, &i64, &error));
    CALL(rich_use_point(&p, &j64, &error));
    printf("pointSum = %" PRId64 ", usePoint = %" PRId64, i64, j64);
    rich_point pair[] = {p, q};
    rich_array_point ps = {pair, 2};
    rich_array_int64 pointSums;
    CALL(rich_point_sums(&ps, &pointSums, &error));
    printf(", pointSums = %" PRId64 " %" PRId64 "\n", pointSums.items[0],
           pointSums.items[1]);
    rich_array_int64_free(&pointSums);

    CALL(rich_pick(true, &p, &q, &out, &error));
    printf("pick = {%d, %d}\n", out.x, out.y);
    CALL(rich_use_pick(&p, &q, &same, &error));
    points("usePick", same);
    rich_array_point picked;
    CALL(rich_pick_all(&ps, &p, &picked, &error));
    printf("pickAll = {%d, %d} {%d, %d}\n", picked.items[0].x,
           picked.items[0].y, picked.items[1].x, picked.items[1].y);
    rich_array_point_free(&picked);
    CALL(rich_same(&box, &same, &error));
    points("same", same);
    CALL(rich_use_same(&box, &same, &error));
    points("useSame", same);
    CALL(rich_use_same_or(true, &box, &same, &error));
    points("useSameOr", same);
    use_box used_in = {{2, 9}, {INT32_MIN, -5}}, used;
    CALL(use_use_box(&used_in, &used, &error));
    printf("useBox = {%d, %d} {%d, %d}\n", used.a.x, used.a.y, used.b.x,
           used.b.y);

    CALL(rich_level_of(50, &level, &error));
    CALL(rich_weight(&level, &i32, &error));
    CALL(rich_level_weight(500, &j32, &error));
    printf("levelOf = %d, weight = %d, levelWeight = %d\n", (int)level, i32,
           j32);
    rich_shape shape;
    CALL(rich_pick_shape(false, &circle, &square, &shape, &error));
    printf("pickShape = %d, ", (int)shape.tag);
    CALL(rich_biggest(&circle, &square, &large, &shape, &error));
    printf("biggest = %d, ", (int)shape.tag);
    rich_shape list[] = {circle, large};
    rich_array_shape shapes = {list, 2};
    CALL(rich_wide(&large, &flag, &error));
    CALL(rich_any_wide(&shapes, &other, &error));
    printf("wide = %d, anyWide = %d\n", flag, other);

    CALL(rich_decay(-300, &i16, &error));
    CALL(rich_decay_twice(5, &j16, &error));
    printf("decay = %d, decayTwice = %d, ", i16, j16);
    int8_t small[] = {1, -5};
    rich_array_int8 signs = {small, 2}, positive = {small, 1};
    CALL(rich_negative(-5, &flag, &error));
    CALL(rich_any_negative(&signs, &other, &error));
    printf("negative = %d, anyNegative = %d", flag, other);
    CALL(rich_any_negative(&positive, &other, &error));
    printf(" %d\n", other);
    CALL(rich_mid(1.5, 2.5, &f64, &error));
    CALL(rich_mid3(1.5, 2.5, 3.5, &g64, &error));
    printf("mid = %g, mid3 = %g, ", f64, g64);
    rich_wrap wrap = {7}, wrapped;
    CALL(rich_wrap_same(&wrap, &wrapped, &error));
    CALL(rich_wrap_value(7, &u8, &error));
    printf("wrapSame = %d, wrapValue = %d\n", wrapped.value, u8);
    rich_order o = {10, 250};
    CALL(rich_price(&o, &i64, &error));
    CALL(rich_price_plus(&o, &j64, &error));
    printf("price = %" PRId64 ", pricePlus = %" PRId64 "\n", i64, j64);
    CALL(other_scale(100, &u32, &error));
    CALL(other_scale_twice(5, &v32, &error));
    printf("scale = %u, scaleTwice = %u\n", u32, v32);

    CALL(rich_use_hidden(100, &u32, &error));
    CALL(rich_ten(&v32, &error));
    printf("useHidden = %u, ten = %u, ", u32, v32);
    CALL(rich_use_low_bits(7, &u32, &error));
    CALL(rich_use_opt_or(0, &v32, &error));
    printf("useLowBits = %u, useOptOr = %u\n", u32, v32);
    CALL(rich_plus_three(1, &u32, &error));
    CALL(rich_plus_five(1, &v32, &error));
    printf("plusThree = %u, plusFive = %u, ", u32, v32);
    CALL(rich_ignores(2, 3, &u32, &error));
    printf("ignores = %u\n", u32);
    size_t size;
    CALL(rich_small(1, &u32, &error));
    CALL(rich_spot_x(&p, &i32, &error));
    CALL(rich_size_up(9, &size, &error));
    printf("small = %u, spotX = %d, sizeUp = %zu, ", u32, i32, size);
    CALL(rich_use_wrap_of(7, &u8, &error));
    CALL(rich_use_hidden_up(1, &u32, &error));
    CALL(rich_use_own_x(&p, &i32, &error));
    printf("useWrapOf = %d, useHiddenUp = %u, useOwnX = %d\n", u8, u32, i32);
    return 0;
}
