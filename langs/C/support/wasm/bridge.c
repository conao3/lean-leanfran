#include "wasm_export.h"
#include <lean/lean.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(void *) == 4 && sizeof(size_t) == 4,
               "Leanfran requires wasm32");
#if !defined(__wasm32__)
#error "This bridge must be built for wasm32"
#endif

extern void lean_initialize_runtime_module(void);
extern void lfw_start_values(void);

lean_object *LFW_INIT(uint8_t builtin) {
    (void)builtin;
    lean_initialize_runtime_module();
    lfw_start_values();
    return lean_io_result_mk_ok(lean_box(0));
}

// The runtime's error formatter references this; no libuv is linked.
const char *uv_strerror(int code) { return strerror(code < 0 ? -code : code); }

typedef struct {
    lf_str text;
    lf_error error;
} lfw_result;

lfw_result *lfw_new(void) { return calloc(1, sizeof(lfw_result)); }

void lfw_delete(lfw_result *result) {
    if (result != NULL) {
        lf_free(result->text.ptr);
        lf_error_clear(&result->error);
        free(result);
    }
}

int lfw_init(lfw_result *result) { return wasm_export_init(&result->error); }

int lfw_run(const char *text, size_t length, lfw_result *result) {
    lf_str input = {(char *)text, length};
    return LFW_ROOT(input, &result->text, &result->error);
}

const char *lfw_out_ptr(const lfw_result *result) { return result->text.ptr; }
size_t lfw_out_len(const lfw_result *result) { return result->text.len; }
const char *lfw_err_ptr(const lfw_result *result) {
    return result->error.message;
}
size_t lfw_err_len(const lfw_result *result) {
    return result->error.message == NULL ? 0 : strlen(result->error.message);
}
