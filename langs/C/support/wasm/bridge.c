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
extern bool lf_valid_utf8(const char *, size_t);

static atomic_bool initialized;
typedef lf_status (*lfw_entry)(lf_str, lf_str *, lf_error *);
#include "exports.inc"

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

int lfw_run(size_t index, const char *text, size_t length, lfw_result *result) {
    if (index >= sizeof(entries) / sizeof(entries[0]))
        return lf_set_error(&result->error, LF_INVALID, "Unknown Lean export");
    lf_str input = {(char *)text, length};
    return entries[index](input, &result->text, &result->error);
}

const char *lfw_out_ptr(const lfw_result *result) { return result->text.ptr; }
size_t lfw_out_len(const lfw_result *result) { return result->text.len; }
const char *lfw_err_ptr(const lfw_result *result) {
    return result->error.message;
}
size_t lfw_err_len(const lfw_result *result) {
    return result->error.message == NULL ? 0 : strlen(result->error.message);
}
