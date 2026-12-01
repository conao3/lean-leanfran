#ifndef FIXTURE_H
#define FIXTURE_H

#include "leanfran.h"
#include "shapes.h"

typedef struct LF_STRUCT(fixture) item {
    uint32_t qty LF_FIELD("ge=1");
    int64_t price;
    size_t weight;
} item;

typedef struct LF_STRUCT(fixture) bytes {
    uint8_t a;
    uint8_t b;
    uint16_t c;
} bytes;

static inline int32_t local_types(int32_t x) {
    typedef enum plain { PLAIN_MINUS = -1, PLAIN_ZERO } item;
    item p = x < 0 ? PLAIN_MINUS : PLAIN_ZERO;
    return p;
}

#endif
