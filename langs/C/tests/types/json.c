#include "public_types.h"
#include <assert.h>
#include <lean/mimalloc.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static bool count_blocks(const mi_heap_t *heap, const mi_heap_area_t *area,
                         void *block, size_t block_size, void *arg) {
    (void)heap;
    (void)block;
    (void)block_size;
    *(size_t *)arg += area->used;
    return true;
}

static size_t live_blocks(void) {
    size_t count = 0;
    mi_heap_visit_blocks(mi_heap_main(), false, count_blocks, &count);
    return count;
}

static void check_codec(lf_error *err) {
    public_types_schema_record value, decoded;
    assert(public_types_sample(&value, err) == LF_OK);
    lf_str json, again;
    assert(public_types_schema_record_to_json(&value, &json, err) == LF_OK);
    lf_status status =
        public_types_schema_record_from_json(json.ptr, json.len, &decoded, err);
    if (status != LF_OK)
        fprintf(stderr, "Could not decode %s: %s\n", json.ptr, err->message);
    assert(status == LF_OK);
    assert(public_types_schema_record_to_json(&decoded, &again, err) == LF_OK);
    assert(json.len == again.len && memcmp(json.ptr, again.ptr, json.len) == 0);
    assert(fwrite(json.ptr, 1, json.len, stdout) == json.len);
    assert(putchar('\n') != EOF);

    const char invalid_utf8[] = {'"', (char)0xFF, '"'};
    assert(public_types_schema_record_from_json(invalid_utf8,
                                                sizeof(invalid_utf8), &decoded,
                                                err) == LF_INVALID);
    const char invalid_type[] = "{\"huge\":false}";
    assert(public_types_schema_record_from_json(invalid_type,
                                                strlen(invalid_type), &decoded,
                                                err) == LF_INVALID);
    lf_free(again.ptr);
    lf_free(json.ptr);
    public_types_schema_record_free(&decoded);
    public_types_schema_record_free(&value);
}

static lf_status decode_with(const char *json, const char *from, const char *to,
                             lf_error *err) {
    const char *at = strstr(json, from);
    assert(at != NULL);
    char text[4096];
    int length = snprintf(text, sizeof(text), "%.*s%s%s", (int)(at - json),
                          json, to, at + strlen(from));
    assert(length > 0 && (size_t)length < sizeof(text));
    public_types_schema_record decoded;
    lf_status status =
        public_types_schema_record_from_json(text, strlen(text), &decoded, err);
    if (status == LF_OK)
        public_types_schema_record_free(&decoded);
    lf_error_clear(err);
    return status;
}

static void check_numbers(lf_error *err) {
    public_types_schema_record value;
    assert(public_types_sample(&value, err) == LF_OK);
    lf_str json;
    assert(public_types_schema_record_to_json(&value, &json, err) == LF_OK);
    const char count[] = "\"count\":\"18446744073709551615\"";
    static const char *const accepted[] = {"\"count\":\"0\"",
                                           "\"count\":\"1000\""};
    static const char *const rejected[] = {
        "\"count\":\"007\"", "\"count\":\"1_000\"",
        "\"count\":\"+5\"",  "\"count\":\"\"",
        "\"count\":\" 5\"",  "\"count\":\"18446744073709551616\"",
        "\"count\":5"};
    for (size_t i = 0; i < sizeof(accepted) / sizeof(*accepted); ++i)
        assert(decode_with(json.ptr, count, accepted[i], err) == LF_OK);
    for (size_t i = 0; i < sizeof(rejected) / sizeof(*rejected); ++i)
        assert(decode_with(json.ptr, count, rejected[i], err) == LF_INVALID);
    const char huge[] = "\"huge\":123456789012345678901234567890";
    static const char *const integral[] = {
        "\"huge\":1.0", "\"huge\":1e2", "\"huge\":100e-2", "\"huge\":1E+10000"};
    static const char *const fractional[] = {"\"huge\":1.5", "\"huge\":1e-1",
                                             "\"huge\":1e10001", "\"huge\":-1"};
    for (size_t i = 0; i < sizeof(integral) / sizeof(*integral); ++i)
        assert(decode_with(json.ptr, huge, integral[i], err) == LF_OK);
    for (size_t i = 0; i < sizeof(fractional) / sizeof(*fractional); ++i)
        assert(decode_with(json.ptr, huge, fractional[i], err) == LF_INVALID);
    lf_free(json.ptr);
    public_types_schema_record_free(&value);
}

static void check_floats(lf_error *err) {
    double raw[] = {1.5, -0.25, 0.1, 1e300, -0.0, INFINITY, -INFINITY, NAN};
    size_t count = sizeof(raw) / sizeof(*raw);
    lf_float_array values = {raw, count}, decoded;
    lf_str json;
    assert(public_types_float_array_to_json(&values, &json, err) == LF_OK);
    assert(public_types_float_array_from_json(json.ptr, json.len, &decoded,
                                              err) == LF_OK);
    assert(decoded.len == count);
    for (size_t i = 0; i + 1 < count; ++i) {
        assert(decoded.items[i] == raw[i]);
    }
    assert(isnan(decoded.items[count - 1]));
    lf_str again;
    assert(public_types_float_array_to_json(&decoded, &again, err) == LF_OK);
    assert(json.len == again.len && memcmp(json.ptr, again.ptr, json.len) == 0);
    lf_free(again.ptr);
    assert(fwrite(json.ptr, 1, json.len, stdout) == json.len);
    assert(putchar('\n') != EOF);
    lf_float_array_free(&decoded);
    lf_free(json.ptr);
    const char invalid[] = "[1.5,\"one\"]";
    assert(public_types_float_array_from_json(invalid, strlen(invalid),
                                              &decoded, err) == LF_INVALID);
}

static void check_invariants(lf_error *err) {
    public_types_checked_range value = {
        .low = lf_nat_from_u64(2),
        .high = lf_nat_from_u64(7),
        .limit = lf_nat_from_u64(4),
        .capacity = 12,
    };
    public_types_checked_range output;
    assert(public_types_checked_range_valid(&value, err));
    public_types_checked_range_ref handle;
    assert(public_types_checked_range_ref_from(&value, &handle, err) == LF_OK);
    public_types_checked_range_ref_release(handle);
    assert(public_types_echo(&value, &output, err) == LF_OK);
    public_types_checked_range_free(&output);

    value.capacity = 20;
    assert(!public_types_checked_range_valid(&value, err));
    assert(strcmp(err->message, "Invalid Checked.Small.property") == 0);
    assert(public_types_checked_range_ref_from(&value, &handle, err) ==
           LF_INVALID);
    assert(strcmp(err->message, "Invalid Checked.Small.property") == 0);
    value.capacity = 12;
    value.limit = lf_nat_from_u64(8);
    assert(public_types_echo(&value, &output, err) == LF_INVALID);
    assert(strcmp(err->message, "Invalid Fin.isLt") == 0);
    value.limit = lf_nat_from_u64(4);
    value.low = lf_nat_from_u64(8);
    lf_str json;
    assert(public_types_checked_range_to_json(&value, &json, err) ==
           LF_INVALID);
    assert(strcmp(err->message, "Invalid Checked.Range.ordered") == 0);
    value.low = lf_nat_from_u64(0);
    value.high = lf_nat_from_u64(0);
    assert(!public_types_checked_range_valid(&value, err));
    assert(strcmp(err->message, "Invalid Checked.Range.nonzero") == 0);

    const char valid_json[] =
        "{\"low\":0,\"high\":5,\"limit\":7,\"capacity\":19}";
    assert(public_types_checked_range_from_json(valid_json, strlen(valid_json),
                                                &output, err) == LF_OK);
    assert(output.limit.value == 7 && output.capacity == 19);
    public_types_checked_range_free(&output);
    const char invalid_json[] =
        "{\"low\":1,\"high\":0,\"limit\":7,\"capacity\":19}";
    assert(public_types_checked_range_from_json(
               invalid_json, strlen(invalid_json), &output, err) == LF_INVALID);
    assert(strcmp(err->message, "Invalid Checked.Range.ordered") == 0);
    lf_error_clear(err);

    public_types_array_checked_range batch = {.items = &value, .len = 1},
                                     batch_out;
    assert(public_types_batch(&batch, &batch_out, NULL) == LF_INVALID);
    const size_t before = live_blocks();
    for (size_t i = 0; i < 1000; ++i) {
        assert(public_types_batch(&batch, &batch_out, NULL) == LF_INVALID);
        assert(public_types_checked_range_from_json(
                   invalid_json, strlen(invalid_json), &output, NULL) ==
               LF_INVALID);
    }
    assert(live_blocks() == before);
}

int main(void) {
    lf_error error = {0};
    assert(!public_types_checked_range_valid(NULL, &error));
    assert(error.status == LF_NOT_INITIALIZED);
    assert(public_types_init(&error) == LF_OK);
    check_codec(&error);
    check_numbers(&error);
    check_floats(&error);
    check_invariants(&error);
    lf_error_clear(&error);
    return 0;
}
