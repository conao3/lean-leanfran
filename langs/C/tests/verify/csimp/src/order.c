#include "models.h"

LF_MODEL("refines=price", "spec=rich")
int64_t order_price(order o) {
#ifdef MOVED
    return o.price + 1000;
#else
    return o.price;
#endif
}
