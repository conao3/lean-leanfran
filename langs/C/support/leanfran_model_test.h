#ifndef LEANFRAN_MODEL_TEST_H
#define LEANFRAN_MODEL_TEST_H

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "leanfran.h"
#include <errno.h>
#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <signal.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef __has_feature
#if __has_feature(address_sanitizer)
#define LF_MODEL_ASAN
#endif
#endif
#ifdef __SANITIZE_ADDRESS__
#define LF_MODEL_ASAN
#endif

#ifdef LF_MODEL_ASAN
#include <sanitizer/asan_interface.h>
#endif

#define LF_MODEL_UNUSED __attribute__((unused))
#define LF_MODEL_MAX_LENGTH 8
#define LF_MODEL_REASON 512
#define LF_MODEL_SECONDS 10
#define LF_MODEL_SHRINK_CALLS 1000
#define LF_MODEL_SHRINK_INPUTS 10000
#define LF_MODEL_SHRINK_TIMEOUTS 3

typedef struct {
    uint64_t state;
} lf_model_rng;

static inline uint64_t lf_model_next(lf_model_rng *rng) {
    uint64_t z = (rng->state += UINT64_C(0x9e3779b97f4a7c15));
    z = (z ^ (z >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94d049bb133111eb);
    return z ^ (z >> 31);
}

static inline lf_model_rng lf_model_rng_new(uint64_t seed, const char *name) {
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    for (const char *c = name; *c; c++)
        hash = (hash ^ (uint8_t)*c) * UINT64_C(0x100000001b3);
    lf_model_rng rng = {seed ^ hash};
    return rng;
}

#define LF_MODEL_MAX_RUNS UINT64_C(2147483647)
#define LF_MODEL_MAX_SEED UINT64_C(9223372036854775807)

static inline uint64_t lf_model_env(const char *name, uint64_t fallback,
                                    uint64_t least, uint64_t most) {
    const char *value = getenv(name);
    if (value == NULL || *value == '\0')
        return fallback;
    uint64_t parsed = 0;
    const char *c = value;
    while (*c >= '0' && *c <= '9' &&
           parsed <= (most - (uint64_t)(*c - '0')) / 10)
        parsed = parsed * 10 + (uint64_t)(*c++ - '0');
    if (*c != '\0' || parsed < least) {
        fprintf(stderr,
                "leanfran: %s must be a decimal number between %" PRIu64
                " and %" PRIu64 " (got \"%s\")\n",
                name, least, most, value);
        exit(2);
    }
    return parsed;
}

static inline uint64_t lf_model_cases(uint64_t total, uint64_t count) {
    return total > UINT64_MAX / count ? UINT64_MAX : total * count;
}

static inline uint64_t lf_model_add_cases(uint64_t total, uint64_t count) {
    return total > UINT64_MAX - count ? UINT64_MAX : total + count;
}

static inline bool lf_model_pick(uint64_t *pick, uint64_t count,
                                 uint64_t *index) {
    if (pick == NULL)
        return false;
    *index = *pick % count;
    *pick /= count;
    return true;
}

#define LF_MODEL_SIGNED_CASES(width)                                           \
    ((width) == 8    ? UINT64_C(9)                                             \
     : (width) == 16 ? UINT64_C(15)                                            \
     : (width) == 32 ? UINT64_C(21)                                            \
                     : UINT64_C(31))
#define LF_MODEL_UNSIGNED_CASES(width)                                         \
    ((width) == 8    ? UINT64_C(7)                                             \
     : (width) == 16 ? UINT64_C(11)                                            \
     : (width) == 32 ? UINT64_C(15)                                            \
                     : UINT64_C(22))
#define LF_MODEL_BOOL_CASES UINT64_C(2)
#define LF_MODEL_DOUBLE_CASES UINT64_C(32)

static inline int64_t lf_model_signed(lf_model_rng *rng, unsigned width,
                                      uint64_t *pick) {
    int64_t max = (int64_t)((UINT64_C(1) << (width - 1)) - 1);
    int64_t min = -max - 1;
    int64_t cases[] = {0,
                       1,
                       -1,
                       2,
                       -2,
                       min,
                       min + 1,
                       max - 1,
                       max,
                       INT8_MAX,
                       INT64_C(128),
                       UINT8_MAX,
                       INT64_C(256),
                       INT8_MIN,
                       INT64_C(-129),
                       INT16_MAX,
                       INT64_C(32768),
                       UINT16_MAX,
                       INT64_C(65536),
                       INT16_MIN,
                       INT64_C(-32769),
                       INT32_MAX,
                       INT64_C(2147483648),
                       UINT32_MAX,
                       INT64_C(4294967296),
                       INT32_MIN,
                       INT64_C(-2147483649),
                       INT64_C(9007199254740991),
                       INT64_C(9007199254740992),
                       INT64_C(9007199254740993),
                       INT64_C(-9007199254740993)};
    uint64_t index;
    if (lf_model_pick(pick, LF_MODEL_SIGNED_CASES(width), &index))
        return cases[index];
    uint64_t bits = lf_model_next(rng);
    switch (bits % 4) {
    case 0:
        return cases[(bits >> 8) % LF_MODEL_SIGNED_CASES(width)];
    case 1:
        return (int64_t)((bits >> 8) % 33) - 16;
    default: {
        uint64_t value = lf_model_next(rng);
        if (width < 64) {
            value &= (UINT64_C(1) << width) - 1;
            if (value >> (width - 1))
                return (int64_t)(value - (UINT64_C(1) << (width - 1))) + min;
        }
        return (int64_t)value;
    }
    }
}

static inline uint64_t lf_model_unsigned(lf_model_rng *rng, unsigned width,
                                         uint64_t *pick) {
    uint64_t max = width == 64 ? UINT64_MAX : (UINT64_C(1) << width) - 1;
    uint64_t cases[] = {0,
                        1,
                        2,
                        max - 1,
                        max,
                        max / 2,
                        max / 2 + 1,
                        INT8_MAX,
                        UINT64_C(128),
                        UINT8_MAX,
                        UINT64_C(256),
                        INT16_MAX,
                        UINT64_C(32768),
                        UINT16_MAX,
                        UINT64_C(65536),
                        INT32_MAX,
                        UINT64_C(2147483648),
                        UINT32_MAX,
                        UINT64_C(4294967296),
                        UINT64_C(9007199254740991),
                        UINT64_C(9007199254740992),
                        UINT64_C(9007199254740993)};
    uint64_t index;
    if (lf_model_pick(pick, LF_MODEL_UNSIGNED_CASES(width), &index))
        return cases[index];
    uint64_t bits = lf_model_next(rng);
    switch (bits % 4) {
    case 0:
        return cases[(bits >> 8) % LF_MODEL_UNSIGNED_CASES(width)];
    case 1:
        return (bits >> 8) % 33;
    default:
        return lf_model_next(rng) & max;
    }
}

static inline bool lf_model_bool(lf_model_rng *rng, uint64_t *pick) {
    uint64_t index;
    if (lf_model_pick(pick, LF_MODEL_BOOL_CASES, &index))
        return index == 1;
    return lf_model_next(rng) & 1;
}

static inline double lf_model_double(lf_model_rng *rng, uint64_t *pick) {
    double cases[] = {0.0,
                      -0.0,
                      1.0,
                      -1.0,
                      0.5,
                      INFINITY,
                      -INFINITY,
                      NAN,
                      DBL_MAX,
                      -DBL_MAX,
                      DBL_MIN,
                      4.9e-324,
                      -0.5,
                      0.49999999999999994,
                      1.5,
                      2.5,
                      0.1,
                      DBL_EPSILON,
                      -DBL_MIN,
                      -4.9e-324,
                      2147483647.0,
                      2147483648.0,
                      -2147483648.0,
                      -2147483649.0,
                      4294967295.0,
                      4294967296.0,
                      9007199254740991.0,
                      9007199254740992.0,
                      -9007199254740992.0,
                      9223372036854775808.0,
                      -9223372036854775808.0,
                      18446744073709551616.0};
    uint64_t index;
    if (lf_model_pick(pick, LF_MODEL_DOUBLE_CASES, &index))
        return cases[index];
    uint64_t bits = lf_model_next(rng);
    switch (bits % 4) {
    case 0:
        return cases[(bits >> 8) % LF_MODEL_DOUBLE_CASES];
    case 1:
        return (double)((int64_t)((bits >> 8) % 65) - 32) / 4.0;
    case 2: {
        uint64_t raw = (lf_model_next(rng) & 0x800fffffffffffffULL) |
                       ((uint64_t)(1019 + (bits >> 8) % 9) << 52);
        double value;
        memcpy(&value, &raw, sizeof value);
        return value;
    }
    default: {
        uint64_t raw = lf_model_next(rng);
        double value;
        memcpy(&value, &raw, sizeof value);
        return value;
    }
    }
}

static inline size_t lf_model_length(lf_model_rng *rng) {
    return (size_t)(lf_model_next(rng) % (LF_MODEL_MAX_LENGTH + 1));
}

static inline size_t lf_model_repeat(lf_model_rng *rng, size_t index) {
    uint64_t bits = lf_model_next(rng);
    return index > 0 && bits % 4 == 0 ? (size_t)((bits >> 8) % index) : index;
}

static inline bool lf_model_same_double(double a, double b) {
    if (isnan(a) && isnan(b))
        return true;
    return memcmp(&a, &b, sizeof a) == 0;
}

static inline bool lf_model_offer(uint64_t *n) { return (*n)-- == 0; }

static inline bool lf_model_closer(uint64_t *size, uint64_t *n) {
    uint64_t half = *size / 2;
    uint64_t step;
    for (step = half; step >= 8; step /= 2)
        for (uint64_t near = 0; near < 4; near++)
            if (lf_model_offer(n)) {
                *size -= step - near;
                return true;
            }
    for (step = half < 7 ? half : 7; step > 0; step--)
        if (lf_model_offer(n)) {
            *size -= step;
            return true;
        }
    return false;
}

static inline bool lf_model_simpler_unsigned(uint64_t *value, uint64_t *n) {
    if (*value == 0)
        return false;
    if (lf_model_offer(n)) {
        *value = 0;
        return true;
    }
    return lf_model_closer(value, n);
}

static inline bool lf_model_simpler_signed(int64_t *value, unsigned width,
                                           uint64_t *n) {
    int64_t max = (int64_t)((UINT64_C(1) << (width - 1)) - 1);
    if (*value == 0)
        return false;
    if (lf_model_offer(n)) {
        *value = 0;
        return true;
    }
    if (*value < 0 && *value >= -max && lf_model_offer(n)) {
        *value = -*value;
        return true;
    }
    uint64_t size = *value < 0 ? 0 - (uint64_t)*value : (uint64_t)*value;
    if (!lf_model_closer(&size, n))
        return false;
    *value = *value < 0 ? -(int64_t)size : (int64_t)size;
    return true;
}

static inline bool lf_model_simpler_bool(bool *value, uint64_t *n) {
    if (!*value || !lf_model_offer(n))
        return false;
    *value = false;
    return true;
}

static inline bool lf_model_simpler_double(double *value, uint64_t *n) {
    double start = *value;
    if (start == 0) {
        if (!signbit(start) || !lf_model_offer(n))
            return false;
        *value = 0;
        return true;
    }
    double simple[] = {0, 1, -start, 4503599627370496.0, start / 2};
    bool large = isfinite(start) && fabs(start) >= 9007199254740992.0;
    bool use[] = {true, isnan(start), start < 0,
                  large || (isinf(start) && start > 0), large};
    for (size_t i = 0; i < sizeof use / sizeof *use; i++)
        if (use[i] && lf_model_offer(n)) {
            *value = simple[i];
            return true;
        }
    if (!isfinite(start) || large)
        return false;
    double whole = trunc(start);
    if (whole != start && lf_model_offer(n)) {
        *value = whole;
        return true;
    }
    int64_t near = (int64_t)whole;
    if (!lf_model_simpler_signed(&near, 64, n))
        return false;
    double rest = start - whole;
    *value = (near < 0) == (whole < 0) || rest == 0 ? (double)near + rest
                                                    : (double)near - rest;
    return true;
}

static inline bool lf_model_shorter(void *items, size_t size, size_t *len,
                                    uint64_t *n) {
    for (size_t count = *len; count > 0; count /= 2)
        for (size_t at = 0; at + count <= *len; at += count)
            if (lf_model_offer(n)) {
                char *start = (char *)items + at * size;
                memmove(start, start + count * size,
                        (*len - at - count) * size);
                *len -= count;
                return true;
            }
    return false;
}

static inline void *lf_model_array(const void *items, size_t len, size_t size) {
    void *copy = malloc(len == 0 ? 16 : len * size);
    if (copy == NULL) {
        fprintf(stderr, "leanfran: out of memory\n");
        _exit(2);
    }
    memcpy(copy, items, len * size);
#ifdef LF_MODEL_ASAN
    if (len == 0)
        __asan_poison_memory_region(copy, 16);
#endif
    return copy;
}

typedef enum {
    LF_MODEL_STOPPED,
    LF_MODEL_PASSED,
    LF_MODEL_REJECTED,
    LF_MODEL_FAILED
} lf_model_outcome;

typedef struct {
    lf_model_outcome outcome;
    const char *label;
    const char *predicate;
    bool in_spec;
    bool spec_failed;
    bool call_failed;
    bool timed_out;
    off_t mark;
    uint64_t accepted;
    uint64_t rejected;
    char reason[LF_MODEL_REASON];
    void *input;
    void *expected;
    void *actual;
} lf_model_state;

typedef struct {
    const char *id;
    const char *label;
    const char *predicate;
    size_t input_size;
    size_t result_size;
    size_t arguments;
    void (*generate)(lf_model_rng *rng, uint64_t *pick, void *input);
    lf_model_outcome (*check)(lf_model_state *state);
    bool (*expected)(lf_model_state *state);
    bool (*simpler)(void *input, size_t argument, uint64_t n);
    void (*print_input)(const void *input);
    void (*print_result)(const void *result);
    void (*print_expected)(const void *result);
} lf_model_test;

static int lf_model_log = -1;

static inline void lf_model_fatal(const char *what) {
    fprintf(stderr, "leanfran: the model test could not use %s: %s\n", what,
            strerror(errno));
    exit(2);
}

static inline int lf_model_temporary(void) {
    FILE *file = tmpfile();
    if (file == NULL)
        lf_model_fatal("a temporary file");
    return fileno(file);
}

static inline void lf_model_because(lf_model_state *state, const char *text) {
    size_t at = strlen(state->reason);
    while (*text && at + 4 < sizeof state->reason) {
        size_t digits = strncmp(text, "0x", 2) == 0
                            ? strspn(text + 2, "0123456789abcdefABCDEF")
                            : 0;
        if (digits > 0) {
            memcpy(state->reason + at, "0x..", 4);
            at += 4;
            text += 2 + digits;
        } else {
            state->reason[at++] = *text++;
        }
    }
    state->reason[at] = '\0';
}

static inline void lf_model_read_log(off_t start, char *text, size_t size) {
    ssize_t count = pread(lf_model_log, text, size - 1, start);
    text[count < 0 ? 0 : count] = '\0';
}

static inline char *lf_model_line(char *text, const char *start,
                                  const char *part) {
    while (*text) {
        size_t len = strcspn(text, "\n");
        char end = text[len];
        text[len] = '\0';
        if (len > 0 && strncmp(text, start, strlen(start)) == 0 &&
            strstr(text, part) != NULL)
            return text;
        text[len] = end;
        text += len + (end != '\0');
    }
    return NULL;
}

static inline void lf_model_panic(lf_model_state *state, const char *line) {
    const char *text = strstr(line, "PANIC");
    for (const char *at = strchr(text, ':'); at; at = strchr(at + 1, ':')) {
        int end = 0;
        if (sscanf(at, ":%*u:%*u: %n", &end) == 0 && end > 0) {
            text = at + end;
            break;
        }
    }
    if (strncmp(text, "PANIC: ", strlen("PANIC: ")) == 0)
        text += strlen("PANIC: ");
    state->reason[0] = '\0';
    lf_model_because(state, "panic: ");
    lf_model_because(state, text);
}

static inline void lf_model_spec_begin(lf_model_state *state,
                                       const char *label) {
    state->label = label;
    state->in_spec = true;
    state->mark = lseek(lf_model_log, 0, SEEK_END);
    alarm(LF_MODEL_SECONDS);
}

static inline bool lf_model_spec_types(lf_model_state *state, const char *label,
                                       const char *reason) {
    state->label = label;
    state->spec_failed = true;
    state->reason[0] = '\0';
    lf_model_because(state, reason);
    return false;
}

static inline bool lf_model_spec_end(lf_model_state *state, lf_status status,
                                     lf_error *err) {
    alarm(0);
    bool ok = status == LF_OK;
    if (!ok) {
        state->reason[0] = '\0';
        lf_model_because(state, err->message ? err->message : "unknown error");
    }
    if (lseek(lf_model_log, 0, SEEK_END) != state->mark) {
        char text[4096];
        lf_model_read_log(state->mark, text, sizeof text);
        const char *panic = lf_model_line(text, "PANIC at ", "");
        if (panic != NULL) {
            ok = false;
            lf_model_panic(state, panic);
        }
    }
    lf_error_clear(err);
    state->spec_failed = !ok;
    return ok;
}

static inline void lf_model_call_begin(lf_model_state *state) {
    state->in_spec = false;
    state->mark = lseek(lf_model_log, 0, SEEK_END);
    alarm(LF_MODEL_SECONDS);
}

static inline void lf_model_call_end(void) { alarm(0); }

static inline const char *lf_model_signal(int number) {
    switch (number) {
    case SIGABRT:
        return "SIGABRT";
    case SIGBUS:
        return "SIGBUS";
    case SIGFPE:
        return "SIGFPE";
    case SIGILL:
        return "SIGILL";
    case SIGSEGV:
        return "SIGSEGV";
    case SIGTRAP:
        return "SIGTRAP";
    case SIGKILL:
        return "SIGKILL";
    case SIGTERM:
        return "SIGTERM";
    default:
        return NULL;
    }
}

static inline void lf_model_explain(lf_model_state *state, int status) {
    char text[65536];
    char number[64];
    char *line;
    state->reason[0] = '\0';
    lf_model_read_log(state->mark, text, sizeof text);
    state->timed_out = WIFSIGNALED(status) && WTERMSIG(status) == SIGALRM;
    if (state->timed_out) {
        snprintf(number, sizeof number, "no result after %d seconds",
                 LF_MODEL_SECONDS);
        lf_model_because(state, number);
        return;
    }
    if ((line = lf_model_line(text, "", "runtime error: ")) != NULL) {
        lf_model_because(state, line);
        return;
    }
    lf_model_read_log(state->mark, text, sizeof text);
    if ((line = lf_model_line(text, "==", "Sanitizer: ")) != NULL) {
        char *name = strstr(line, "ERROR: ");
        line = name == NULL ? line : name + strlen("ERROR: ");
        char *detail = strstr(line, " on address");
        if (detail == NULL)
            detail = strstr(line, " on unknown address");
        if (detail != NULL)
            *detail = '\0';
        lf_model_because(state, line);
        return;
    }
    lf_model_read_log(state->mark, text, sizeof text);
    if ((line = lf_model_line(text, "INTERNAL PANIC: ", "")) != NULL) {
        lf_model_panic(state, line);
        return;
    }
    lf_model_read_log(state->mark, text, sizeof text);
    line = lf_model_line(text, "", "");
    const char *name =
        WIFSIGNALED(status) ? lf_model_signal(WTERMSIG(status)) : NULL;
    if (name == NULL)
        snprintf(number, sizeof number, "%s %d",
                 WIFSIGNALED(status) ? "signal" : "exit status",
                 WIFSIGNALED(status) ? WTERMSIG(status) : WEXITSTATUS(status));
    lf_model_because(state, name == NULL ? number : name);
    if (line != NULL) {
        lf_model_because(state, ": ");
        lf_model_because(state, line);
    }
}

typedef struct {
    const lf_model_test *test;
    lf_model_state *state;
    uint64_t cases;
    uint64_t runs;
    uint64_t seed;
} lf_model_run;

static inline void lf_model_search(const lf_model_run *run) {
    const lf_model_test *test = run->test;
    lf_model_state *state = run->state;
    lf_model_rng rng = lf_model_rng_new(run->seed, test->id);
    for (uint64_t attempt = 0; state->accepted < run->runs; attempt++) {
        if (state->rejected > 100 * run->runs) {
            state->outcome = LF_MODEL_REJECTED;
            return;
        }
        uint64_t index =
            run->cases > run->runs / 2 && attempt >= run->runs / 4
                ? attempt * UINT64_C(0x9e3779b97f4a7c15) % run->cases
                : attempt;
        uint64_t *pick =
            attempt < run->cases && attempt < run->runs / 2 ? &index : NULL;
        memset(state->input, 0, test->input_size);
        test->generate(&rng, pick, state->input);
        switch (test->check(state)) {
        case LF_MODEL_PASSED:
            state->accepted++;
            break;
        case LF_MODEL_REJECTED:
            state->rejected++;
            break;
        default:
            state->outcome = LF_MODEL_FAILED;
            return;
        }
    }
    state->outcome = LF_MODEL_PASSED;
}

static inline void lf_model_once(const lf_model_run *run) {
    run->state->outcome = run->test->check(run->state);
}

static inline void lf_model_expect(const lf_model_run *run) {
    run->state->outcome =
        run->test->expected(run->state) ? LF_MODEL_PASSED : LF_MODEL_FAILED;
}

static inline void lf_model_fork(const lf_model_run *run,
                                 void (*body)(const lf_model_run *)) {
    lf_model_state *state = run->state;
    state->outcome = LF_MODEL_STOPPED;
    state->spec_failed = false;
    state->call_failed = false;
    state->timed_out = false;
    if (ftruncate(lf_model_log, 0) != 0 ||
        lseek(lf_model_log, 0, SEEK_SET) != 0)
        lf_model_fatal("a temporary file");
    fflush(NULL);
    pid_t child = fork();
    if (child < 0)
        lf_model_fatal("fork");
    if (child == 0) {
        sigset_t alarms;
        sigemptyset(&alarms);
        sigaddset(&alarms, SIGALRM);
        sigprocmask(SIG_UNBLOCK, &alarms, NULL);
        signal(SIGALRM, SIG_DFL);
        if (dup2(lf_model_log, STDERR_FILENO) < 0)
            _exit(2);
        body(run);
        fflush(NULL);
        _exit(0);
    }
    int status;
    while (waitpid(child, &status, 0) < 0)
        if (errno != EINTR)
            lf_model_fatal("waitpid");
    if (state->outcome != LF_MODEL_STOPPED)
        return;
    state->outcome = LF_MODEL_FAILED;
    lf_model_explain(state, status);
    if (state->in_spec) {
        state->spec_failed = true;
        return;
    }
    state->call_failed = true;
    state->label = run->test->label;
    state->predicate = run->test->predicate;
}

static inline void lf_model_shrink(lf_model_run *run, lf_model_state *next) {
    const lf_model_test *test = run->test;
    lf_model_state *found = run->state;
    size_t calls = 0, inputs = 0, timeouts = 0, same = 0;
    for (size_t i = 0; same < test->arguments; i = (i + 1) % test->arguments) {
        same++;
        for (uint64_t n = 0;; n++) {
            memcpy(next->input, found->input, test->input_size);
            if (!test->simpler(next->input, i, n))
                break;
            if (calls >= LF_MODEL_SHRINK_CALLS ||
                inputs++ >= LF_MODEL_SHRINK_INPUTS ||
                timeouts >= LF_MODEL_SHRINK_TIMEOUTS)
                return;
            lf_model_run candidate = *run;
            candidate.state = next;
            lf_model_fork(&candidate, lf_model_once);
            calls += next->outcome != LF_MODEL_REJECTED;
            timeouts += next->timed_out;
            if (next->outcome != LF_MODEL_FAILED ||
                strcmp(next->label, found->label) != 0 ||
                next->spec_failed != found->spec_failed ||
                next->call_failed != found->call_failed)
                continue;
            lf_model_state *kept = next;
            kept->accepted = found->accepted;
            next = found;
            found = run->state = kept;
            same = 0;
            n = UINT64_MAX;
        }
    }
}

static inline lf_model_state *lf_model_state_new(const lf_model_test *test) {
    size_t unit = 16;
    size_t state = (sizeof(lf_model_state) + unit - 1) / unit * unit;
    size_t input = (test->input_size + unit - 1) / unit * unit;
    size_t result = (test->result_size + unit - 1) / unit * unit;
    size_t size = state + input + 2 * result;
    int file = lf_model_temporary();
    if (ftruncate(file, (off_t)size) != 0)
        lf_model_fatal("a temporary file");
    char *memory =
        mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, file, 0);
    if (memory == MAP_FAILED)
        lf_model_fatal("mmap");
    lf_model_state *out = (void *)memory;
    out->input = memory + state;
    out->expected = memory + state + input;
    out->actual = memory + state + input + result;
    return out;
}

static inline void lf_model_report(const lf_model_run *run) {
    const lf_model_test *test = run->test;
    const lf_model_state *state = run->state;
    fprintf(stderr, "%s [%s]: ", test->id, state->label);
    if (state->spec_failed)
        fprintf(stderr, "the spec failed");
    else if (state->predicate == NULL)
        fprintf(stderr, "mismatch");
    else
        fprintf(stderr, "%s does not hold", state->predicate);
    fprintf(stderr,
            " (seed %" PRIu64 ", run %" PRIu64 ")\n  input: ", run->seed,
            state->accepted);
    test->print_input(state->input);
    if (state->spec_failed) {
        fprintf(stderr, "\n  error: %s\n", state->reason);
        return;
    }
    if (state->predicate == NULL) {
        fprintf(stderr, "\n  expected: ");
        test->print_expected(state->expected);
        fprintf(stderr, ", got: ");
    } else {
        fprintf(stderr, "\n  result: ");
    }
    if (state->call_failed)
        fprintf(stderr, "failed: %s", state->reason);
    else
        test->print_result(state->actual);
    fprintf(stderr, "\n");
}

static inline void lf_model_forward_log(void) {
    char text[4096];
    ssize_t count;
    off_t at = 0;
    while ((count = pread(lf_model_log, text, sizeof text, at)) > 0) {
        fwrite(text, 1, (size_t)count, stderr);
        at += count;
    }
}

static inline int lf_model_test_run(const lf_model_test *test, uint64_t cases,
                                    uint64_t runs, uint64_t seed) {
    if (lf_model_log < 0)
        lf_model_log = lf_model_temporary();
    lf_model_state *first = lf_model_state_new(test);
    lf_model_run run = {test, first, cases, runs, seed};
    lf_model_fork(&run, lf_model_search);
    switch (first->outcome) {
    case LF_MODEL_PASSED:
        lf_model_forward_log();
        printf("%s: %" PRIu64 " inputs passed (seed %" PRIu64 ")\n", test->id,
               first->accepted, seed);
        return 0;
    case LF_MODEL_REJECTED:
        lf_model_forward_log();
        fprintf(stderr,
                "%s: only %" PRIu64 " of %" PRIu64
                " inputs satisfied requires (seed %" PRIu64 ")\n",
                test->id, first->accepted, runs, seed);
        return 1;
    default:
        break;
    }
    lf_model_state *next = lf_model_state_new(test);
    lf_model_shrink(&run, next);
    lf_model_state *found = run.state;
    if (found->call_failed && !found->spec_failed && test->expected != NULL) {
        lf_model_state *spec = found == first ? next : first;
        memcpy(spec->input, found->input, test->input_size);
        spec->accepted = found->accepted;
        lf_model_run expected = {test, spec, cases, runs, seed};
        lf_model_fork(&expected, lf_model_expect);
        if (spec->outcome == LF_MODEL_FAILED)
            run.state = spec;
        else
            memcpy(found->expected, spec->expected, test->result_size);
    }
    lf_model_report(&run);
    return 1;
}

#ifdef LF_MODEL_ASAN
const char *__asan_default_options(void);
LF_MODEL_UNUSED const char *__asan_default_options(void) {
    return "abort_on_error=0:detect_leaks=0:exitcode=1:redzone=256:symbolize=0";
}
#endif

#endif
