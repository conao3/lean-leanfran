#ifndef MODELS_H
#define MODELS_H
#include "leanfran.h"

typedef struct LF_STRUCT(rich) order {
    uint32_t qty LF_FIELD("ge=1", "le=1000");
    int64_t price LF_FIELD("ge=0", "le=1000000");
} order;

int64_t order_price(order o);

#endif
