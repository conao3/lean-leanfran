#include "rich.h"
#include "use.h"

#include <lean/lean.h>
#include <lean/mimalloc.h>
#include <stdio.h>
#include <stdlib.h>

static bool count_area(const mi_heap_t *heap, const mi_heap_area_t *area,
                       void *block, size_t block_size, void *data) {
    (void)heap;
    (void)block;
    (void)block_size;
    *(size_t *)data += area->used;
    return true;
}

static size_t live_blocks(void) {
    size_t count = 0;
    mi_heap_visit_blocks(mi_heap_main(), false, count_area, &count);
    return count;
}

#define CALL(expr)                                                             \
    do {                                                                       \
        if ((expr) != LF_OK) {                                                 \
            fprintf(stderr, "%s failed\n", #expr);                             \
            exit(1);                                                           \
        }                                                                      \
    } while (0)

static void call(void) {
    rich_point p = {2, 9}, q = {-3, -5}, out;
    rich_box box = {p, q}, boxes;
    rich_shape circle = {rich_shape_circle, {.circle = {5}}}, shape;
    rich_shape square = {rich_shape_square, {.square = {60}}};
    rich_point points[] = {p, q};
    rich_array_point ps = {points, 2}, picked;
    static int32_t items[200];
    rich_array_int32 xs = {items, 100}, longer = {items, 200};
    rich_order order = {10, 250};
    use_box used_in = {{2, 9}, {-3, -5}}, used;
    int64_t i64;
    int32_t i32;
    uint64_t u64;
    bool flag;
    CALL(rich_use_point(&p, &i64, NULL));
    CALL(rich_pick(true, &p, &q, &out, NULL));
    CALL(rich_use_pick(&p, &q, &boxes, NULL));
    CALL(rich_pick_all(&ps, &q, &picked, NULL));
    rich_array_point_free(&picked);
    CALL(rich_same(&box, &boxes, NULL));
    CALL(rich_use_same(&box, &boxes, NULL));
    CALL(rich_use_same_or(true, &box, &boxes, NULL));
    CALL(use_use_box(&used_in, &used, NULL));
    CALL(rich_biggest(&circle, &square, &circle, &shape, NULL));
    CALL(rich_wide(&square, &flag, NULL));
    CALL(rich_use_first(&xs, &i32, NULL));
    CALL(rich_use_first8(&xs, &i32, NULL));
    CALL(rich_use_first8(&longer, &i32, NULL));
    CALL(rich_first_or8(&longer, 5, &i32, NULL));
    CALL(rich_price_plus(&order, &i64, NULL));
    CALL(rich_half_sum(&(rich_array_uint64){(uint64_t[]){1, 100}, 2}, &u64,
                       NULL));
}

int main(void) {
    CALL(leanfran_init(NULL));
    call();
    size_t before = live_blocks();
    for (size_t i = 0; i < 10000; i++)
        call();
    size_t after = live_blocks();
    if (before != after) {
        fprintf(stderr, "mimalloc live blocks changed from %zu to %zu\n",
                before, after);
        return 1;
    }
    return 0;
}
