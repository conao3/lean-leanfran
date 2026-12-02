#include "leanfran.h"
#include "types.h"
#include <stdio.h>

static int show(lf_status status, lf_str *text) {
    if (status != LF_OK)
        return 1;
    printf("%.*s\n", (int)text->len, text->ptr);
    lf_free(text->ptr);
    return 0;
}

int main(void) {
    lf_error error = {0};
    if (leanfran_init(&error) != LF_OK)
        return 1;
    types_point p = {3, 4};
    types_level l = types_level_low;
    lf_str text;
    return show(types_typed(5, 6, 1.5, true, &text, &error), &text) ||
           show(types_named(&p, &l, 5, &text, &error), &text) ||
           show(types_others(5, &text, &error), &text);
}
