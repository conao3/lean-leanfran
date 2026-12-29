#include "leanfran.h"
#include <lean/lean.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(void *) == 4 && sizeof(size_t) == 4,
               "Leanfran requires wasm32");
#if !defined(__wasm32__)
#error "This bridge must be built for wasm32"
#endif

extern void lean_initialize_runtime_module(void);
extern void lfw_start_values(void);

extern lf_status lf_set_error(lf_error *, lf_status, const char *);
extern lf_status lf_copy_string(b_lean_obj_arg, lf_str *, lf_error *);
extern lf_status lf_copy_io_error(b_lean_obj_arg, lf_error *);
extern bool lf_valid_utf8(const char *, size_t);

static atomic_bool initialized;
#include "exports.inc"

// The runtime's error formatter references this; no libuv is linked.
const char *uv_strerror(int code) { return strerror(code < 0 ? -code : code); }

// The JS encoder writes little-endian wasm32 C values directly into one
// zeroed allocation. Strings, arrays and decimal inputs follow the slots.
typedef struct {
    lf_error error;
    lfw_value values[];
} lfw_call;

_Static_assert(sizeof(lfw_value) == 16 && offsetof(lfw_call, values) == 8 &&
                   offsetof(lf_nat, decimal) == 8 &&
                   offsetof(lf_int, decimal) == 8 &&
                   offsetof(lf_str, len) == 4 &&
                   offsetof(lf_byte_array, len) == 4 &&
                   offsetof(lf_float_array, len) == 4 && sizeof(bool) == 1,
               "Unsupported Wasm value layout");

lfw_call *lfw_new(size_t size) { return calloc(1, size); }

void lfw_delete(size_t index, lfw_call *call) {
    drop_output(index, call->values);
    lf_error_clear(&call->error);
    free(call);
}

// Each instance has its own runtime. No task manager or module IO is needed.
void lfw_init(void) {
    if (atomic_load(&initialized))
        return;
    lf_thread_attach();
    lean_initialize_runtime_module();
    lfw_start_values();
    lean_io_mark_end_initialization();
    atomic_store(&initialized, true);
}

int lfw_run(size_t index, lfw_call *call) {
    return dispatch(index, call->values, &call->error);
}

const char *lfw_err_ptr(const lfw_call *call) { return call->error.message; }
