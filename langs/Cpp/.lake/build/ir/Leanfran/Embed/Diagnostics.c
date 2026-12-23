// Lean compiler output
// Module: Leanfran.Embed.Diagnostics
// Imports: public import Init public meta import Init public import Leanfran.Embed.Types
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
lean_object* lean_nat_add(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_uint8_dec_eq(uint8_t, uint8_t);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_byte_array_size(lean_object*);
lean_object* l_outOfBounds___redArg(lean_object*);
uint8_t lean_byte_array_fget(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* lean_string_data(lean_object*);
uint8_t lean_uint32_dec_lt(uint32_t, uint32_t);
lean_object* lean_string_length(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_display(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_Pos_nextn(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_Slice_toNat_x3f(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(lean_object*, lean_object*);
lean_object* lean_nat_to_int(lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* lean_int_sub(lean_object*, lean_object*);
lean_object* l_Int_toNat(lean_object*);
uint8_t lean_int_dec_lt(lean_object*, lean_object*);
lean_object* lean_string_to_utf8(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* l_ByteArray_extract(lean_object*, lean_object*, lean_object*);
uint8_t lean_string_validate_utf8(lean_object*);
lean_object* lean_string_from_utf8_unchecked(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_string_mk(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_locate_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "error"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "warning"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "info"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__5_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure(uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ": error: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = ": error: unextracted "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "./"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "import "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 40, .m_capacity = 40, .m_length = 39, .m_data = " failed, environment already contains '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "' from "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = ":1: error: Lean blocks '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "' "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "("};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = ") and '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "' both define '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "'; "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 55, .m_capacity = 55, .m_length = 54, .m_data = "the definitions of all Lean blocks share one namespace"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__9_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "(lean module "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = ", Lean "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ") "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Proofs/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "lean/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "(lean block "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "trace:"};
static const lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0(uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0(lean_object* v_x_1_, lean_object* v_x_2_){
_start:
{
if (lean_obj_tag(v_x_2_) == 0)
{
return v_x_1_;
}
else
{
lean_object* v_head_3_; lean_object* v_tail_4_; uint32_t v___x_5_; uint32_t v___x_6_; uint8_t v___x_7_; 
v_head_3_ = lean_ctor_get(v_x_2_, 0);
v_tail_4_ = lean_ctor_get(v_x_2_, 1);
v___x_5_ = 65535;
v___x_6_ = lean_unbox_uint32(v_head_3_);
v___x_7_ = lean_uint32_dec_lt(v___x_5_, v___x_6_);
if (v___x_7_ == 0)
{
lean_object* v___x_8_; lean_object* v___x_9_; 
v___x_8_ = lean_unsigned_to_nat(1u);
v___x_9_ = lean_nat_add(v_x_1_, v___x_8_);
lean_dec(v_x_1_);
v_x_1_ = v___x_9_;
v_x_2_ = v_tail_4_;
goto _start;
}
else
{
lean_object* v___x_11_; lean_object* v___x_12_; 
v___x_11_ = lean_unsigned_to_nat(2u);
v___x_12_ = lean_nat_add(v_x_1_, v___x_11_);
lean_dec(v_x_1_);
v_x_1_ = v___x_12_;
v_x_2_ = v_tail_4_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0___boxed(lean_object* v_x_14_, lean_object* v_x_15_){
_start:
{
lean_object* v_res_16_; 
v_res_16_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0(v_x_14_, v_x_15_);
lean_dec(v_x_15_);
return v_res_16_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength(uint8_t v_unit_17_, lean_object* v_text_18_){
_start:
{
switch(v_unit_17_)
{
case 0:
{
lean_object* v___x_19_; 
v___x_19_ = lean_string_utf8_byte_size(v_text_18_);
lean_dec_ref(v_text_18_);
return v___x_19_;
}
case 1:
{
lean_object* v___x_20_; lean_object* v___x_21_; lean_object* v___x_22_; 
v___x_20_ = lean_unsigned_to_nat(0u);
v___x_21_ = lean_string_data(v_text_18_);
v___x_22_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Embed_Diagnostics_unitLength_spec__0(v___x_20_, v___x_21_);
lean_dec(v___x_21_);
return v___x_22_;
}
default: 
{
lean_object* v___x_23_; 
v___x_23_ = lean_string_length(v_text_18_);
lean_dec_ref(v_text_18_);
return v___x_23_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength___boxed(lean_object* v_unit_24_, lean_object* v_text_25_){
_start:
{
uint8_t v_unit_boxed_26_; lean_object* v_res_27_; 
v_unit_boxed_26_ = lean_unbox(v_unit_24_);
v_res_27_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength(v_unit_boxed_26_, v_text_25_);
return v_res_27_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg(lean_object* v_bytes_28_, lean_object* v_range_29_, lean_object* v_b_30_, lean_object* v_i_31_){
_start:
{
lean_object* v_stop_32_; lean_object* v_step_33_; lean_object* v_a_35_; uint8_t v___x_38_; 
v_stop_32_ = lean_ctor_get(v_range_29_, 1);
v_step_33_ = lean_ctor_get(v_range_29_, 2);
v___x_38_ = lean_nat_dec_lt(v_i_31_, v_stop_32_);
if (v___x_38_ == 0)
{
lean_dec(v_i_31_);
return v_b_30_;
}
else
{
lean_object* v___x_39_; uint8_t v___y_41_; lean_object* v___x_46_; uint8_t v___x_47_; 
v___x_39_ = lean_unsigned_to_nat(1u);
v___x_46_ = lean_byte_array_size(v_bytes_28_);
v___x_47_ = lean_nat_dec_lt(v_i_31_, v___x_46_);
if (v___x_47_ == 0)
{
uint8_t v___x_48_; lean_object* v___x_49_; lean_object* v___x_50_; uint8_t v___x_51_; 
v___x_48_ = 0;
v___x_49_ = lean_box(v___x_48_);
v___x_50_ = l_outOfBounds___redArg(v___x_49_);
lean_dec(v___x_49_);
v___x_51_ = lean_unbox(v___x_50_);
lean_dec(v___x_50_);
v___y_41_ = v___x_51_;
goto v___jp_40_;
}
else
{
uint8_t v___x_52_; 
v___x_52_ = lean_byte_array_fget(v_bytes_28_, v_i_31_);
v___y_41_ = v___x_52_;
goto v___jp_40_;
}
v___jp_40_:
{
uint8_t v___x_42_; uint8_t v___x_43_; 
v___x_42_ = 10;
v___x_43_ = lean_uint8_dec_eq(v___y_41_, v___x_42_);
if (v___x_43_ == 0)
{
v_a_35_ = v_b_30_;
goto v___jp_34_;
}
else
{
lean_object* v___x_44_; lean_object* v___x_45_; 
v___x_44_ = lean_nat_add(v_i_31_, v___x_39_);
v___x_45_ = lean_array_push(v_b_30_, v___x_44_);
v_a_35_ = v___x_45_;
goto v___jp_34_;
}
}
}
v___jp_34_:
{
lean_object* v___x_36_; 
v___x_36_ = lean_nat_add(v_i_31_, v_step_33_);
lean_dec(v_i_31_);
v_b_30_ = v_a_35_;
v_i_31_ = v___x_36_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg___boxed(lean_object* v_bytes_53_, lean_object* v_range_54_, lean_object* v_b_55_, lean_object* v_i_56_){
_start:
{
lean_object* v_res_57_; 
v_res_57_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg(v_bytes_53_, v_range_54_, v_b_55_, v_i_56_);
lean_dec_ref(v_range_54_);
lean_dec_ref(v_bytes_53_);
return v_res_57_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts(lean_object* v_bytes_62_){
_start:
{
lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v_starts_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; 
v___x_63_ = lean_unsigned_to_nat(0u);
v___x_64_ = lean_unsigned_to_nat(1u);
v_starts_65_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___closed__0));
v___x_66_ = lean_byte_array_size(v_bytes_62_);
v___x_67_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_67_, 0, v___x_63_);
lean_ctor_set(v___x_67_, 1, v___x_66_);
lean_ctor_set(v___x_67_, 2, v___x_64_);
v___x_68_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg(v_bytes_62_, v___x_67_, v_starts_65_, v___x_63_);
lean_dec_ref_known(v___x_67_, 3);
return v___x_68_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts___boxed(lean_object* v_bytes_69_){
_start:
{
lean_object* v_res_70_; 
v_res_70_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts(v_bytes_69_);
lean_dec_ref(v_bytes_69_);
return v_res_70_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0(lean_object* v_bytes_71_, lean_object* v_range_72_, lean_object* v_b_73_, lean_object* v_i_74_, lean_object* v_hs_75_, lean_object* v_hl_76_){
_start:
{
lean_object* v___x_77_; 
v___x_77_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___redArg(v_bytes_71_, v_range_72_, v_b_73_, v_i_74_);
return v___x_77_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0___boxed(lean_object* v_bytes_78_, lean_object* v_range_79_, lean_object* v_b_80_, lean_object* v_i_81_, lean_object* v_hs_82_, lean_object* v_hl_83_){
_start:
{
lean_object* v_res_84_; 
v_res_84_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts_spec__0(v_bytes_78_, v_range_79_, v_b_80_, v_i_81_, v_hs_82_, v_hl_83_);
lean_dec_ref(v_range_79_);
lean_dec_ref(v_bytes_78_);
return v_res_84_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice(lean_object* v_bytes_86_, lean_object* v_start_87_, lean_object* v_stop_88_){
_start:
{
lean_object* v___x_89_; uint8_t v___x_90_; 
v___x_89_ = l_ByteArray_extract(v_bytes_86_, v_start_87_, v_stop_88_);
v___x_90_ = lean_string_validate_utf8(v___x_89_);
if (v___x_90_ == 0)
{
lean_object* v___x_91_; 
lean_dec_ref(v___x_89_);
v___x_91_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0));
return v___x_91_;
}
else
{
lean_object* v___x_92_; 
v___x_92_ = lean_string_from_utf8_unchecked(v___x_89_);
return v___x_92_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___boxed(lean_object* v_bytes_93_, lean_object* v_start_94_, lean_object* v_stop_95_){
_start:
{
lean_object* v_res_96_; 
v_res_96_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice(v_bytes_93_, v_start_94_, v_stop_95_);
lean_dec(v_stop_95_);
lean_dec_ref(v_bytes_93_);
return v_res_96_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_locate_spec__0(lean_object* v_a_97_, lean_object* v_a_98_){
_start:
{
if (lean_obj_tag(v_a_97_) == 0)
{
lean_object* v___x_99_; 
v___x_99_ = l_List_reverse___redArg(v_a_98_);
return v___x_99_;
}
else
{
lean_object* v_head_100_; lean_object* v_tail_101_; lean_object* v___x_103_; uint8_t v_isShared_104_; uint8_t v_isSharedCheck_113_; 
v_head_100_ = lean_ctor_get(v_a_97_, 0);
v_tail_101_ = lean_ctor_get(v_a_97_, 1);
v_isSharedCheck_113_ = !lean_is_exclusive(v_a_97_);
if (v_isSharedCheck_113_ == 0)
{
v___x_103_ = v_a_97_;
v_isShared_104_ = v_isSharedCheck_113_;
goto v_resetjp_102_;
}
else
{
lean_inc(v_tail_101_);
lean_inc(v_head_100_);
lean_dec(v_a_97_);
v___x_103_ = lean_box(0);
v_isShared_104_ = v_isSharedCheck_113_;
goto v_resetjp_102_;
}
v_resetjp_102_:
{
uint32_t v___x_105_; uint32_t v___x_106_; uint8_t v___x_107_; 
v___x_105_ = 10;
v___x_106_ = lean_unbox_uint32(v_head_100_);
v___x_107_ = lean_uint32_dec_eq(v___x_106_, v___x_105_);
if (v___x_107_ == 0)
{
lean_del_object(v___x_103_);
lean_dec(v_head_100_);
v_a_97_ = v_tail_101_;
goto _start;
}
else
{
lean_object* v___x_110_; 
if (v_isShared_104_ == 0)
{
lean_ctor_set(v___x_103_, 1, v_a_98_);
v___x_110_ = v___x_103_;
goto v_reusejp_109_;
}
else
{
lean_object* v_reuseFailAlloc_112_; 
v_reuseFailAlloc_112_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_112_, 0, v_head_100_);
lean_ctor_set(v_reuseFailAlloc_112_, 1, v_a_98_);
v___x_110_ = v_reuseFailAlloc_112_;
goto v_reusejp_109_;
}
v_reusejp_109_:
{
v_a_97_ = v_tail_101_;
v_a_98_ = v___x_110_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1(lean_object* v_o_114_, lean_object* v_x_115_){
_start:
{
if (lean_obj_tag(v_x_115_) == 0)
{
lean_object* v___x_116_; 
v___x_116_ = lean_box(0);
return v___x_116_;
}
else
{
lean_object* v_head_117_; lean_object* v_tail_118_; lean_object* v_offset_119_; uint8_t v___x_120_; 
v_head_117_ = lean_ctor_get(v_x_115_, 0);
v_tail_118_ = lean_ctor_get(v_x_115_, 1);
v_offset_119_ = lean_ctor_get(v_head_117_, 0);
v___x_120_ = lean_nat_dec_le(v_offset_119_, v_o_114_);
if (v___x_120_ == 0)
{
v_x_115_ = v_tail_118_;
goto _start;
}
else
{
lean_object* v___x_122_; 
lean_inc(v_head_117_);
v___x_122_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_122_, 0, v_head_117_);
return v___x_122_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1___boxed(lean_object* v_o_123_, lean_object* v_x_124_){
_start:
{
lean_object* v_res_125_; 
v_res_125_ = lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1(v_o_123_, v_x_124_);
lean_dec(v_x_124_);
lean_dec(v_o_123_);
return v_res_125_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0(void){
_start:
{
lean_object* v___x_126_; lean_object* v___x_127_; 
v___x_126_ = lean_unsigned_to_nat(1u);
v___x_127_ = lean_nat_to_int(v___x_126_);
return v___x_127_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(uint8_t v_unit_130_, lean_object* v_block_131_, lean_object* v_row_132_, lean_object* v_col_133_){
_start:
{
lean_object* v_prelude_134_; lean_object* v_text_135_; lean_object* v_map_136_; lean_object* v_origin_137_; lean_object* v___x_138_; lean_object* v___x_139_; lean_object* v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v_r_144_; lean_object* v___x_157_; lean_object* v___x_158_; uint8_t v___x_159_; 
v_prelude_134_ = lean_ctor_get(v_block_131_, 3);
lean_inc_ref(v_prelude_134_);
v_text_135_ = lean_ctor_get(v_block_131_, 4);
lean_inc_ref(v_text_135_);
v_map_136_ = lean_ctor_get(v_block_131_, 6);
lean_inc_ref(v_map_136_);
v_origin_137_ = lean_ctor_get(v_block_131_, 7);
lean_inc_ref(v_origin_137_);
lean_dec_ref(v_block_131_);
v___x_138_ = lean_nat_to_int(v_row_132_);
v___x_139_ = lean_string_data(v_prelude_134_);
v___x_140_ = lean_box(0);
v___x_141_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_locate_spec__0(v___x_139_, v___x_140_);
v___x_142_ = l_List_lengthTR___redArg(v___x_141_);
lean_dec(v___x_141_);
v___x_143_ = lean_nat_to_int(v___x_142_);
v_r_144_ = lean_int_sub(v___x_138_, v___x_143_);
lean_dec(v___x_143_);
lean_dec(v___x_138_);
v___x_157_ = lean_unsigned_to_nat(1u);
v___x_158_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__0);
v___x_159_ = lean_int_dec_lt(v_r_144_, v___x_158_);
if (v___x_159_ == 0)
{
lean_object* v_bytes_160_; lean_object* v_starts_161_; lean_object* v___x_162_; lean_object* v___x_163_; uint8_t v___x_164_; 
v_bytes_160_ = lean_string_to_utf8(v_text_135_);
lean_dec_ref(v_text_135_);
v_starts_161_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_lineStarts(v_bytes_160_);
v___x_162_ = lean_array_get_size(v_starts_161_);
v___x_163_ = l_Int_toNat(v_r_144_);
v___x_164_ = lean_nat_dec_lt(v___x_162_, v___x_163_);
if (v___x_164_ == 0)
{
lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v_start_167_; lean_object* v___y_169_; lean_object* v___y_205_; uint8_t v___x_209_; 
lean_dec(v_r_144_);
v___x_165_ = lean_unsigned_to_nat(0u);
v___x_166_ = lean_nat_sub(v___x_163_, v___x_157_);
v_start_167_ = lean_array_get(v___x_165_, v_starts_161_, v___x_166_);
lean_dec(v___x_166_);
v___x_209_ = lean_nat_dec_lt(v___x_163_, v___x_162_);
if (v___x_209_ == 0)
{
lean_object* v___x_210_; lean_object* v___x_211_; 
lean_dec_ref(v_starts_161_);
v___x_210_ = lean_byte_array_size(v_bytes_160_);
v___x_211_ = lean_nat_add(v___x_210_, v___x_157_);
v___y_205_ = v___x_211_;
goto v___jp_204_;
}
else
{
lean_object* v___x_212_; 
v___x_212_ = lean_array_fget(v_starts_161_, v___x_163_);
lean_dec_ref(v_starts_161_);
v___y_205_ = v___x_212_;
goto v___jp_204_;
}
v___jp_168_:
{
lean_object* v_lineText_170_; lean_object* v___x_171_; lean_object* v___x_172_; lean_object* v___x_173_; lean_object* v___x_174_; lean_object* v___x_175_; lean_object* v_o_176_; lean_object* v___x_177_; lean_object* v___x_178_; lean_object* v___x_179_; 
lean_inc(v_start_167_);
v_lineText_170_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice(v_bytes_160_, v_start_167_, v___y_169_);
lean_dec(v___y_169_);
v___x_171_ = lean_string_data(v_lineText_170_);
v___x_172_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___closed__1));
lean_inc(v___x_171_);
v___x_173_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v___x_171_, v___x_171_, v_col_133_, v___x_172_);
lean_dec(v___x_171_);
v___x_174_ = lean_string_mk(v___x_173_);
v___x_175_ = lean_string_utf8_byte_size(v___x_174_);
lean_dec_ref(v___x_174_);
v_o_176_ = lean_nat_add(v_start_167_, v___x_175_);
lean_dec(v_start_167_);
v___x_177_ = lean_array_to_list(v_map_136_);
v___x_178_ = l_List_reverse___redArg(v___x_177_);
v___x_179_ = lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_locate_spec__1(v_o_176_, v___x_178_);
lean_dec(v___x_178_);
if (lean_obj_tag(v___x_179_) == 1)
{
lean_object* v_val_180_; lean_object* v_offset_181_; lean_object* v_line_182_; lean_object* v_column_183_; lean_object* v___x_185_; uint8_t v_isShared_186_; uint8_t v_isSharedCheck_193_; 
lean_dec_ref(v_origin_137_);
v_val_180_ = lean_ctor_get(v___x_179_, 0);
lean_inc(v_val_180_);
lean_dec_ref_known(v___x_179_, 1);
v_offset_181_ = lean_ctor_get(v_val_180_, 0);
v_line_182_ = lean_ctor_get(v_val_180_, 1);
v_column_183_ = lean_ctor_get(v_val_180_, 2);
v_isSharedCheck_193_ = !lean_is_exclusive(v_val_180_);
if (v_isSharedCheck_193_ == 0)
{
v___x_185_ = v_val_180_;
v_isShared_186_ = v_isSharedCheck_193_;
goto v_resetjp_184_;
}
else
{
lean_inc(v_column_183_);
lean_inc(v_line_182_);
lean_inc(v_offset_181_);
lean_dec(v_val_180_);
v___x_185_ = lean_box(0);
v_isShared_186_ = v_isSharedCheck_193_;
goto v_resetjp_184_;
}
v_resetjp_184_:
{
lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; lean_object* v___x_191_; 
v___x_187_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice(v_bytes_160_, v_offset_181_, v_o_176_);
lean_dec(v_o_176_);
lean_dec_ref(v_bytes_160_);
v___x_188_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unitLength(v_unit_130_, v___x_187_);
v___x_189_ = lean_nat_add(v_column_183_, v___x_188_);
lean_dec(v___x_188_);
lean_dec(v_column_183_);
if (v_isShared_186_ == 0)
{
lean_ctor_set(v___x_185_, 2, v___x_163_);
lean_ctor_set(v___x_185_, 1, v___x_189_);
lean_ctor_set(v___x_185_, 0, v_line_182_);
v___x_191_ = v___x_185_;
goto v_reusejp_190_;
}
else
{
lean_object* v_reuseFailAlloc_192_; 
v_reuseFailAlloc_192_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_192_, 0, v_line_182_);
lean_ctor_set(v_reuseFailAlloc_192_, 1, v___x_189_);
lean_ctor_set(v_reuseFailAlloc_192_, 2, v___x_163_);
v___x_191_ = v_reuseFailAlloc_192_;
goto v_reusejp_190_;
}
v_reusejp_190_:
{
return v___x_191_;
}
}
}
else
{
lean_object* v_line_194_; lean_object* v_column_195_; lean_object* v___x_197_; uint8_t v_isShared_198_; uint8_t v_isSharedCheck_202_; 
lean_dec(v___x_179_);
lean_dec(v_o_176_);
lean_dec_ref(v_bytes_160_);
v_line_194_ = lean_ctor_get(v_origin_137_, 1);
v_column_195_ = lean_ctor_get(v_origin_137_, 2);
v_isSharedCheck_202_ = !lean_is_exclusive(v_origin_137_);
if (v_isSharedCheck_202_ == 0)
{
lean_object* v_unused_203_; 
v_unused_203_ = lean_ctor_get(v_origin_137_, 0);
lean_dec(v_unused_203_);
v___x_197_ = v_origin_137_;
v_isShared_198_ = v_isSharedCheck_202_;
goto v_resetjp_196_;
}
else
{
lean_inc(v_column_195_);
lean_inc(v_line_194_);
lean_dec(v_origin_137_);
v___x_197_ = lean_box(0);
v_isShared_198_ = v_isSharedCheck_202_;
goto v_resetjp_196_;
}
v_resetjp_196_:
{
lean_object* v___x_200_; 
if (v_isShared_198_ == 0)
{
lean_ctor_set(v___x_197_, 2, v___x_163_);
lean_ctor_set(v___x_197_, 1, v_column_195_);
lean_ctor_set(v___x_197_, 0, v_line_194_);
v___x_200_ = v___x_197_;
goto v_reusejp_199_;
}
else
{
lean_object* v_reuseFailAlloc_201_; 
v_reuseFailAlloc_201_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_201_, 0, v_line_194_);
lean_ctor_set(v_reuseFailAlloc_201_, 1, v_column_195_);
lean_ctor_set(v_reuseFailAlloc_201_, 2, v___x_163_);
v___x_200_ = v_reuseFailAlloc_201_;
goto v_reusejp_199_;
}
v_reusejp_199_:
{
return v___x_200_;
}
}
}
}
v___jp_204_:
{
lean_object* v_stop_206_; lean_object* v___x_207_; uint8_t v___x_208_; 
v_stop_206_ = lean_nat_sub(v___y_205_, v___x_157_);
lean_dec(v___y_205_);
v___x_207_ = lean_byte_array_size(v_bytes_160_);
v___x_208_ = lean_nat_dec_le(v_stop_206_, v___x_207_);
if (v___x_208_ == 0)
{
lean_dec(v_stop_206_);
v___y_169_ = v___x_207_;
goto v___jp_168_;
}
else
{
v___y_169_ = v_stop_206_;
goto v___jp_168_;
}
}
}
else
{
lean_dec(v___x_163_);
lean_dec_ref(v_starts_161_);
lean_dec_ref(v_bytes_160_);
lean_dec_ref(v_map_136_);
lean_dec(v_col_133_);
goto v___jp_145_;
}
}
else
{
lean_dec_ref(v_map_136_);
lean_dec_ref(v_text_135_);
lean_dec(v_col_133_);
goto v___jp_145_;
}
v___jp_145_:
{
lean_object* v_line_146_; lean_object* v_column_147_; lean_object* v___x_149_; uint8_t v_isShared_150_; uint8_t v_isSharedCheck_155_; 
v_line_146_ = lean_ctor_get(v_origin_137_, 1);
v_column_147_ = lean_ctor_get(v_origin_137_, 2);
v_isSharedCheck_155_ = !lean_is_exclusive(v_origin_137_);
if (v_isSharedCheck_155_ == 0)
{
lean_object* v_unused_156_; 
v_unused_156_ = lean_ctor_get(v_origin_137_, 0);
lean_dec(v_unused_156_);
v___x_149_ = v_origin_137_;
v_isShared_150_ = v_isSharedCheck_155_;
goto v_resetjp_148_;
}
else
{
lean_inc(v_column_147_);
lean_inc(v_line_146_);
lean_dec(v_origin_137_);
v___x_149_ = lean_box(0);
v_isShared_150_ = v_isSharedCheck_155_;
goto v_resetjp_148_;
}
v_resetjp_148_:
{
lean_object* v___x_151_; lean_object* v___x_153_; 
v___x_151_ = l_Int_toNat(v_r_144_);
lean_dec(v_r_144_);
if (v_isShared_150_ == 0)
{
lean_ctor_set(v___x_149_, 2, v___x_151_);
lean_ctor_set(v___x_149_, 1, v_column_147_);
lean_ctor_set(v___x_149_, 0, v_line_146_);
v___x_153_ = v___x_149_;
goto v_reusejp_152_;
}
else
{
lean_object* v_reuseFailAlloc_154_; 
v_reuseFailAlloc_154_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_154_, 0, v_line_146_);
lean_ctor_set(v_reuseFailAlloc_154_, 1, v_column_147_);
lean_ctor_set(v_reuseFailAlloc_154_, 2, v___x_151_);
v___x_153_ = v_reuseFailAlloc_154_;
goto v_reusejp_152_;
}
v_reusejp_152_:
{
return v___x_153_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate___boxed(lean_object* v_unit_213_, lean_object* v_block_214_, lean_object* v_row_215_, lean_object* v_col_216_){
_start:
{
uint8_t v_unit_boxed_217_; lean_object* v_res_218_; 
v_unit_boxed_217_ = lean_unbox(v_unit_213_);
v_res_218_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(v_unit_boxed_217_, v_block_214_, v_row_215_, v_col_216_);
return v_res_218_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(lean_object* v_m_234_){
_start:
{
lean_object* v_path_235_; lean_object* v_row_236_; lean_object* v_column_237_; lean_object* v_severity_238_; lean_object* v_text_239_; lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; lean_object* v___x_244_; lean_object* v___x_245_; lean_object* v___x_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; lean_object* v___x_250_; lean_object* v___x_251_; 
v_path_235_ = lean_ctor_get(v_m_234_, 0);
lean_inc_ref(v_path_235_);
v_row_236_ = lean_ctor_get(v_m_234_, 1);
lean_inc(v_row_236_);
v_column_237_ = lean_ctor_get(v_m_234_, 2);
lean_inc(v_column_237_);
v_severity_238_ = lean_ctor_get(v_m_234_, 3);
lean_inc_ref(v_severity_238_);
v_text_239_ = lean_ctor_get(v_m_234_, 4);
lean_inc_ref(v_text_239_);
lean_dec_ref(v_m_234_);
v___x_240_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_241_ = lean_string_append(v_path_235_, v___x_240_);
v___x_242_ = l_Nat_reprFast(v_row_236_);
v___x_243_ = lean_string_append(v___x_241_, v___x_242_);
lean_dec_ref(v___x_242_);
v___x_244_ = lean_string_append(v___x_243_, v___x_240_);
v___x_245_ = l_Nat_reprFast(v_column_237_);
v___x_246_ = lean_string_append(v___x_244_, v___x_245_);
lean_dec_ref(v___x_245_);
v___x_247_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1));
v___x_248_ = lean_string_append(v___x_246_, v___x_247_);
v___x_249_ = lean_string_append(v___x_248_, v_severity_238_);
lean_dec_ref(v_severity_238_);
v___x_250_ = lean_string_append(v___x_249_, v___x_247_);
v___x_251_ = lean_string_append(v___x_250_, v_text_239_);
lean_dec_ref(v_text_239_);
return v___x_251_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated(lean_object* v_rest_252_){
_start:
{
lean_object* v___x_253_; lean_object* v___x_254_; lean_object* v___x_255_; lean_object* v___x_256_; 
v___x_253_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_254_ = lean_unsigned_to_nat(0u);
v___x_255_ = lean_box(0);
v___x_256_ = l_String_splitOnAux(v_rest_252_, v___x_253_, v___x_254_, v___x_254_, v___x_254_, v___x_255_);
if (lean_obj_tag(v___x_256_) == 1)
{
lean_object* v_tail_257_; 
v_tail_257_ = lean_ctor_get(v___x_256_, 1);
lean_inc(v_tail_257_);
if (lean_obj_tag(v_tail_257_) == 1)
{
lean_object* v_tail_258_; 
v_tail_258_ = lean_ctor_get(v_tail_257_, 1);
lean_inc(v_tail_258_);
if (lean_obj_tag(v_tail_258_) == 1)
{
lean_object* v_head_259_; lean_object* v___x_261_; uint8_t v_isShared_262_; uint8_t v_isSharedCheck_306_; 
v_head_259_ = lean_ctor_get(v___x_256_, 0);
v_isSharedCheck_306_ = !lean_is_exclusive(v___x_256_);
if (v_isSharedCheck_306_ == 0)
{
lean_object* v_unused_307_; 
v_unused_307_ = lean_ctor_get(v___x_256_, 1);
lean_dec(v_unused_307_);
v___x_261_ = v___x_256_;
v_isShared_262_ = v_isSharedCheck_306_;
goto v_resetjp_260_;
}
else
{
lean_inc(v_head_259_);
lean_dec(v___x_256_);
v___x_261_ = lean_box(0);
v_isShared_262_ = v_isSharedCheck_306_;
goto v_resetjp_260_;
}
v_resetjp_260_:
{
lean_object* v_head_263_; lean_object* v___x_265_; uint8_t v_isShared_266_; uint8_t v_isSharedCheck_304_; 
v_head_263_ = lean_ctor_get(v_tail_257_, 0);
v_isSharedCheck_304_ = !lean_is_exclusive(v_tail_257_);
if (v_isSharedCheck_304_ == 0)
{
lean_object* v_unused_305_; 
v_unused_305_ = lean_ctor_get(v_tail_257_, 1);
lean_dec(v_unused_305_);
v___x_265_ = v_tail_257_;
v_isShared_266_ = v_isSharedCheck_304_;
goto v_resetjp_264_;
}
else
{
lean_inc(v_head_263_);
lean_dec(v_tail_257_);
v___x_265_ = lean_box(0);
v_isShared_266_ = v_isSharedCheck_304_;
goto v_resetjp_264_;
}
v_resetjp_264_:
{
lean_object* v_head_267_; lean_object* v_tail_268_; lean_object* v___x_270_; uint8_t v_isShared_271_; uint8_t v_isSharedCheck_303_; 
v_head_267_ = lean_ctor_get(v_tail_258_, 0);
v_tail_268_ = lean_ctor_get(v_tail_258_, 1);
v_isSharedCheck_303_ = !lean_is_exclusive(v_tail_258_);
if (v_isSharedCheck_303_ == 0)
{
v___x_270_ = v_tail_258_;
v_isShared_271_ = v_isSharedCheck_303_;
goto v_resetjp_269_;
}
else
{
lean_inc(v_tail_268_);
lean_inc(v_head_267_);
lean_dec(v_tail_258_);
v___x_270_ = lean_box(0);
v_isShared_271_ = v_isSharedCheck_303_;
goto v_resetjp_269_;
}
v_resetjp_269_:
{
lean_object* v___x_272_; lean_object* v___x_273_; lean_object* v___x_274_; 
v___x_272_ = lean_string_utf8_byte_size(v_head_263_);
v___x_273_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_273_, 0, v_head_263_);
lean_ctor_set(v___x_273_, 1, v___x_254_);
lean_ctor_set(v___x_273_, 2, v___x_272_);
v___x_274_ = l_String_Slice_toNat_x3f(v___x_273_);
lean_dec_ref_known(v___x_273_, 3);
if (lean_obj_tag(v___x_274_) == 0)
{
lean_object* v___x_275_; 
lean_del_object(v___x_270_);
lean_dec(v_tail_268_);
lean_dec(v_head_267_);
lean_del_object(v___x_265_);
lean_del_object(v___x_261_);
lean_dec(v_head_259_);
v___x_275_ = lean_box(0);
return v___x_275_;
}
else
{
lean_object* v_val_276_; lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; 
v_val_276_ = lean_ctor_get(v___x_274_, 0);
lean_inc(v_val_276_);
lean_dec_ref_known(v___x_274_, 1);
v___x_277_ = lean_string_utf8_byte_size(v_head_267_);
v___x_278_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_278_, 0, v_head_267_);
lean_ctor_set(v___x_278_, 1, v___x_254_);
lean_ctor_set(v___x_278_, 2, v___x_277_);
v___x_279_ = l_String_Slice_toNat_x3f(v___x_278_);
lean_dec_ref_known(v___x_278_, 3);
if (lean_obj_tag(v___x_279_) == 0)
{
lean_object* v___x_280_; 
lean_dec(v_val_276_);
lean_del_object(v___x_270_);
lean_dec(v_tail_268_);
lean_del_object(v___x_265_);
lean_del_object(v___x_261_);
lean_dec(v_head_259_);
v___x_280_ = lean_box(0);
return v___x_280_;
}
else
{
lean_object* v_val_281_; lean_object* v___x_283_; uint8_t v_isShared_284_; uint8_t v_isSharedCheck_302_; 
v_val_281_ = lean_ctor_get(v___x_279_, 0);
v_isSharedCheck_302_ = !lean_is_exclusive(v___x_279_);
if (v_isSharedCheck_302_ == 0)
{
v___x_283_ = v___x_279_;
v_isShared_284_ = v_isSharedCheck_302_;
goto v_resetjp_282_;
}
else
{
lean_inc(v_val_281_);
lean_dec(v___x_279_);
v___x_283_ = lean_box(0);
v_isShared_284_ = v_isSharedCheck_302_;
goto v_resetjp_282_;
}
v_resetjp_282_:
{
lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v___x_289_; lean_object* v___x_291_; 
v___x_285_ = l_String_intercalate(v___x_253_, v_tail_268_);
v___x_286_ = lean_string_utf8_byte_size(v___x_285_);
v___x_287_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_287_, 0, v___x_285_);
lean_ctor_set(v___x_287_, 1, v___x_254_);
lean_ctor_set(v___x_287_, 2, v___x_286_);
v___x_288_ = l_String_Slice_trimAscii(v___x_287_);
v___x_289_ = l_String_Slice_toString(v___x_288_);
lean_dec_ref(v___x_288_);
if (v_isShared_271_ == 0)
{
lean_ctor_set_tag(v___x_270_, 0);
lean_ctor_set(v___x_270_, 1, v___x_289_);
lean_ctor_set(v___x_270_, 0, v_val_281_);
v___x_291_ = v___x_270_;
goto v_reusejp_290_;
}
else
{
lean_object* v_reuseFailAlloc_301_; 
v_reuseFailAlloc_301_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_301_, 0, v_val_281_);
lean_ctor_set(v_reuseFailAlloc_301_, 1, v___x_289_);
v___x_291_ = v_reuseFailAlloc_301_;
goto v_reusejp_290_;
}
v_reusejp_290_:
{
lean_object* v___x_293_; 
if (v_isShared_266_ == 0)
{
lean_ctor_set_tag(v___x_265_, 0);
lean_ctor_set(v___x_265_, 1, v___x_291_);
lean_ctor_set(v___x_265_, 0, v_val_276_);
v___x_293_ = v___x_265_;
goto v_reusejp_292_;
}
else
{
lean_object* v_reuseFailAlloc_300_; 
v_reuseFailAlloc_300_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_300_, 0, v_val_276_);
lean_ctor_set(v_reuseFailAlloc_300_, 1, v___x_291_);
v___x_293_ = v_reuseFailAlloc_300_;
goto v_reusejp_292_;
}
v_reusejp_292_:
{
lean_object* v___x_295_; 
if (v_isShared_262_ == 0)
{
lean_ctor_set_tag(v___x_261_, 0);
lean_ctor_set(v___x_261_, 1, v___x_293_);
v___x_295_ = v___x_261_;
goto v_reusejp_294_;
}
else
{
lean_object* v_reuseFailAlloc_299_; 
v_reuseFailAlloc_299_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_299_, 0, v_head_259_);
lean_ctor_set(v_reuseFailAlloc_299_, 1, v___x_293_);
v___x_295_ = v_reuseFailAlloc_299_;
goto v_reusejp_294_;
}
v_reusejp_294_:
{
lean_object* v___x_297_; 
if (v_isShared_284_ == 0)
{
lean_ctor_set(v___x_283_, 0, v___x_295_);
v___x_297_ = v___x_283_;
goto v_reusejp_296_;
}
else
{
lean_object* v_reuseFailAlloc_298_; 
v_reuseFailAlloc_298_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_298_, 0, v___x_295_);
v___x_297_ = v_reuseFailAlloc_298_;
goto v_reusejp_296_;
}
v_reusejp_296_:
{
return v___x_297_;
}
}
}
}
}
}
}
}
}
}
}
else
{
lean_object* v___x_308_; 
lean_dec_ref_known(v_tail_257_, 2);
lean_dec(v_tail_258_);
lean_dec_ref_known(v___x_256_, 2);
v___x_308_ = lean_box(0);
return v___x_308_;
}
}
else
{
lean_object* v___x_309_; 
lean_dec(v_tail_257_);
lean_dec_ref_known(v___x_256_, 2);
v___x_309_ = lean_box(0);
return v___x_309_;
}
}
else
{
lean_object* v___x_310_; 
lean_dec(v___x_256_);
v___x_310_ = lean_box(0);
return v___x_310_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated___boxed(lean_object* v_rest_311_){
_start:
{
lean_object* v_res_312_; 
v_res_312_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated(v_rest_311_);
lean_dec_ref(v_rest_311_);
return v_res_312_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0(lean_object* v_line_313_, lean_object* v_x_314_){
_start:
{
if (lean_obj_tag(v_x_314_) == 0)
{
lean_object* v___x_315_; 
v___x_315_ = lean_box(0);
return v___x_315_;
}
else
{
lean_object* v_head_316_; lean_object* v_tail_317_; lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; lean_object* v___x_321_; uint8_t v___x_322_; 
v_head_316_ = lean_ctor_get(v_x_314_, 0);
lean_inc_n(v_head_316_, 2);
v_tail_317_ = lean_ctor_get(v_x_314_, 1);
lean_inc(v_tail_317_);
lean_dec_ref_known(v_x_314_, 2);
v___x_318_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1));
v___x_319_ = lean_string_append(v_head_316_, v___x_318_);
v___x_320_ = lean_string_utf8_byte_size(v_line_313_);
v___x_321_ = lean_string_utf8_byte_size(v___x_319_);
v___x_322_ = lean_nat_dec_le(v___x_321_, v___x_320_);
if (v___x_322_ == 0)
{
lean_dec_ref(v___x_319_);
lean_dec(v_head_316_);
v_x_314_ = v_tail_317_;
goto _start;
}
else
{
lean_object* v___x_324_; uint8_t v___x_325_; 
v___x_324_ = lean_unsigned_to_nat(0u);
v___x_325_ = lean_string_memcmp(v_line_313_, v___x_319_, v___x_324_, v___x_324_, v___x_321_);
lean_dec_ref(v___x_319_);
if (v___x_325_ == 0)
{
lean_dec(v_head_316_);
v_x_314_ = v_tail_317_;
goto _start;
}
else
{
lean_object* v___x_327_; 
lean_dec(v_tail_317_);
v___x_327_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_327_, 0, v_head_316_);
return v___x_327_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0___boxed(lean_object* v_line_328_, lean_object* v_x_329_){
_start:
{
lean_object* v_res_330_; 
v_res_330_ = lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0(v_line_328_, v_x_329_);
lean_dec_ref(v_line_328_);
return v_res_330_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(lean_object* v_line_331_){
_start:
{
lean_object* v___x_332_; lean_object* v___x_333_; 
v___x_332_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_severities));
v___x_333_ = lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0(v_line_331_, v___x_332_);
if (lean_obj_tag(v___x_333_) == 1)
{
lean_object* v_val_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; 
v_val_334_ = lean_ctor_get(v___x_333_, 0);
lean_inc(v_val_334_);
lean_dec_ref_known(v___x_333_, 1);
v___x_335_ = lean_string_length(v_val_334_);
v___x_336_ = lean_unsigned_to_nat(2u);
v___x_337_ = lean_nat_add(v___x_335_, v___x_336_);
v___x_338_ = lean_unsigned_to_nat(0u);
v___x_339_ = lean_string_utf8_byte_size(v_line_331_);
lean_inc_ref(v_line_331_);
v___x_340_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_340_, 0, v_line_331_);
lean_ctor_set(v___x_340_, 1, v___x_338_);
lean_ctor_set(v___x_340_, 2, v___x_339_);
v___x_341_ = l_String_Slice_Pos_nextn(v___x_340_, v___x_338_, v___x_337_);
lean_dec_ref_known(v___x_340_, 3);
v___x_342_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_342_, 0, v_line_331_);
lean_ctor_set(v___x_342_, 1, v___x_341_);
lean_ctor_set(v___x_342_, 2, v___x_339_);
v___x_343_ = l_String_Slice_toString(v___x_342_);
lean_dec_ref_known(v___x_342_, 3);
v___x_344_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated(v___x_343_);
lean_dec_ref(v___x_343_);
if (lean_obj_tag(v___x_344_) == 0)
{
lean_object* v___x_345_; 
lean_dec(v_val_334_);
v___x_345_ = lean_box(0);
return v___x_345_;
}
else
{
lean_object* v_val_346_; lean_object* v___x_348_; uint8_t v_isShared_349_; uint8_t v_isSharedCheck_360_; 
v_val_346_ = lean_ctor_get(v___x_344_, 0);
v_isSharedCheck_360_ = !lean_is_exclusive(v___x_344_);
if (v_isSharedCheck_360_ == 0)
{
v___x_348_ = v___x_344_;
v_isShared_349_ = v_isSharedCheck_360_;
goto v_resetjp_347_;
}
else
{
lean_inc(v_val_346_);
lean_dec(v___x_344_);
v___x_348_ = lean_box(0);
v_isShared_349_ = v_isSharedCheck_360_;
goto v_resetjp_347_;
}
v_resetjp_347_:
{
lean_object* v_snd_350_; lean_object* v_snd_351_; lean_object* v_fst_352_; lean_object* v_fst_353_; lean_object* v_fst_354_; lean_object* v_snd_355_; lean_object* v___x_356_; lean_object* v___x_358_; 
v_snd_350_ = lean_ctor_get(v_val_346_, 1);
lean_inc(v_snd_350_);
v_snd_351_ = lean_ctor_get(v_snd_350_, 1);
lean_inc(v_snd_351_);
v_fst_352_ = lean_ctor_get(v_val_346_, 0);
lean_inc(v_fst_352_);
lean_dec(v_val_346_);
v_fst_353_ = lean_ctor_get(v_snd_350_, 0);
lean_inc(v_fst_353_);
lean_dec(v_snd_350_);
v_fst_354_ = lean_ctor_get(v_snd_351_, 0);
lean_inc(v_fst_354_);
v_snd_355_ = lean_ctor_get(v_snd_351_, 1);
lean_inc(v_snd_355_);
lean_dec(v_snd_351_);
v___x_356_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_356_, 0, v_fst_352_);
lean_ctor_set(v___x_356_, 1, v_fst_353_);
lean_ctor_set(v___x_356_, 2, v_fst_354_);
lean_ctor_set(v___x_356_, 3, v_val_334_);
lean_ctor_set(v___x_356_, 4, v_snd_355_);
if (v_isShared_349_ == 0)
{
lean_ctor_set(v___x_348_, 0, v___x_356_);
v___x_358_ = v___x_348_;
goto v_reusejp_357_;
}
else
{
lean_object* v_reuseFailAlloc_359_; 
v_reuseFailAlloc_359_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_359_, 0, v___x_356_);
v___x_358_ = v_reuseFailAlloc_359_;
goto v_reusejp_357_;
}
v_reusejp_357_:
{
return v___x_358_;
}
}
}
}
else
{
lean_object* v___x_361_; 
lean_dec(v___x_333_);
v___x_361_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_parseLocated(v_line_331_);
lean_dec_ref(v_line_331_);
if (lean_obj_tag(v___x_361_) == 0)
{
lean_object* v___x_362_; 
v___x_362_ = lean_box(0);
return v___x_362_;
}
else
{
lean_object* v_val_363_; lean_object* v_snd_364_; lean_object* v_snd_365_; lean_object* v_fst_366_; lean_object* v_fst_367_; lean_object* v_fst_368_; lean_object* v_snd_369_; lean_object* v___x_370_; 
v_val_363_ = lean_ctor_get(v___x_361_, 0);
lean_inc(v_val_363_);
lean_dec_ref_known(v___x_361_, 1);
v_snd_364_ = lean_ctor_get(v_val_363_, 1);
lean_inc(v_snd_364_);
v_snd_365_ = lean_ctor_get(v_snd_364_, 1);
lean_inc(v_snd_365_);
v_fst_366_ = lean_ctor_get(v_val_363_, 0);
lean_inc(v_fst_366_);
lean_dec(v_val_363_);
v_fst_367_ = lean_ctor_get(v_snd_364_, 0);
lean_inc(v_fst_367_);
lean_dec(v_snd_364_);
v_fst_368_ = lean_ctor_get(v_snd_365_, 0);
lean_inc(v_fst_368_);
v_snd_369_ = lean_ctor_get(v_snd_365_, 1);
lean_inc(v_snd_369_);
lean_dec(v_snd_365_);
v___x_370_ = lp_leanfran_x2dcpp_List_find_x3f___at___00Leanfran_Embed_Diagnostics_parse_spec__0(v_snd_369_, v___x_332_);
if (lean_obj_tag(v___x_370_) == 1)
{
lean_object* v_val_371_; lean_object* v___x_373_; uint8_t v_isShared_374_; uint8_t v_isSharedCheck_389_; 
v_val_371_ = lean_ctor_get(v___x_370_, 0);
v_isSharedCheck_389_ = !lean_is_exclusive(v___x_370_);
if (v_isSharedCheck_389_ == 0)
{
v___x_373_ = v___x_370_;
v_isShared_374_ = v_isSharedCheck_389_;
goto v_resetjp_372_;
}
else
{
lean_inc(v_val_371_);
lean_dec(v___x_370_);
v___x_373_ = lean_box(0);
v_isShared_374_ = v_isSharedCheck_389_;
goto v_resetjp_372_;
}
v_resetjp_372_:
{
lean_object* v___x_375_; lean_object* v___x_376_; lean_object* v___x_377_; lean_object* v___x_378_; lean_object* v___x_379_; lean_object* v___x_380_; lean_object* v___x_381_; lean_object* v___x_382_; lean_object* v___x_383_; lean_object* v___x_384_; lean_object* v___x_385_; lean_object* v___x_387_; 
v___x_375_ = lean_string_length(v_val_371_);
v___x_376_ = lean_unsigned_to_nat(2u);
v___x_377_ = lean_nat_add(v___x_375_, v___x_376_);
v___x_378_ = lean_unsigned_to_nat(0u);
v___x_379_ = lean_string_utf8_byte_size(v_snd_369_);
lean_inc(v_snd_369_);
v___x_380_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_380_, 0, v_snd_369_);
lean_ctor_set(v___x_380_, 1, v___x_378_);
lean_ctor_set(v___x_380_, 2, v___x_379_);
v___x_381_ = l_String_Slice_Pos_nextn(v___x_380_, v___x_378_, v___x_377_);
lean_dec_ref_known(v___x_380_, 3);
v___x_382_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_382_, 0, v_snd_369_);
lean_ctor_set(v___x_382_, 1, v___x_381_);
lean_ctor_set(v___x_382_, 2, v___x_379_);
v___x_383_ = l_String_Slice_trimAscii(v___x_382_);
v___x_384_ = l_String_Slice_toString(v___x_383_);
lean_dec_ref(v___x_383_);
v___x_385_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_385_, 0, v_fst_366_);
lean_ctor_set(v___x_385_, 1, v_fst_367_);
lean_ctor_set(v___x_385_, 2, v_fst_368_);
lean_ctor_set(v___x_385_, 3, v_val_371_);
lean_ctor_set(v___x_385_, 4, v___x_384_);
if (v_isShared_374_ == 0)
{
lean_ctor_set(v___x_373_, 0, v___x_385_);
v___x_387_ = v___x_373_;
goto v_reusejp_386_;
}
else
{
lean_object* v_reuseFailAlloc_388_; 
v_reuseFailAlloc_388_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_388_, 0, v___x_385_);
v___x_387_ = v_reuseFailAlloc_388_;
goto v_reusejp_386_;
}
v_reusejp_386_:
{
return v___x_387_;
}
}
}
else
{
lean_object* v___x_390_; 
lean_dec(v___x_370_);
lean_dec(v_snd_369_);
lean_dec(v_fst_368_);
lean_dec(v_fst_367_);
lean_dec(v_fst_366_);
v___x_390_ = lean_box(0);
return v___x_390_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure(uint32_t v_code_392_, lean_object* v_text_393_){
_start:
{
lean_object* v___x_394_; lean_object* v___x_395_; lean_object* v___x_396_; lean_object* v___x_397_; lean_object* v___x_398_; lean_object* v___y_400_; 
v___x_394_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___closed__0));
v___x_395_ = lean_unsigned_to_nat(0u);
v___x_396_ = lean_box(0);
v___x_397_ = l_String_splitOnAux(v_text_393_, v___x_394_, v___x_395_, v___x_395_, v___x_395_, v___x_396_);
v___x_398_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0));
if (lean_obj_tag(v___x_397_) == 0)
{
v___y_400_ = v___x_398_;
goto v___jp_399_;
}
else
{
lean_object* v_head_404_; 
v_head_404_ = lean_ctor_get(v___x_397_, 0);
lean_inc(v_head_404_);
lean_dec_ref_known(v___x_397_, 2);
v___y_400_ = v_head_404_;
goto v___jp_399_;
}
v___jp_399_:
{
lean_object* v___x_401_; 
v___x_401_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(v___y_400_);
if (lean_obj_tag(v___x_401_) == 0)
{
lean_object* v___x_402_; 
v___x_402_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_402_, 0, v_text_393_);
lean_ctor_set(v___x_402_, 1, v___x_398_);
lean_ctor_set_uint32(v___x_402_, sizeof(void*)*2, v_code_392_);
return v___x_402_;
}
else
{
lean_object* v___x_403_; 
lean_dec_ref_known(v___x_401_, 1);
v___x_403_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_403_, 0, v___x_398_);
lean_ctor_set(v___x_403_, 1, v_text_393_);
lean_ctor_set_uint32(v___x_403_, sizeof(void*)*2, v_code_392_);
return v___x_403_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___boxed(lean_object* v_code_405_, lean_object* v_text_406_){
_start:
{
uint32_t v_code_boxed_407_; lean_object* v_res_408_; 
v_code_boxed_407_ = lean_unbox_uint32(v_code_405_);
lean_dec(v_code_405_);
v_res_408_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure(v_code_boxed_407_, v_text_406_);
return v_res_408_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure(lean_object* v_root_410_, lean_object* v_error_411_){
_start:
{
lean_object* v_file_413_; lean_object* v_line_414_; lean_object* v_column_415_; lean_object* v_message_416_; lean_object* v___x_417_; lean_object* v___x_418_; uint8_t v___x_419_; 
v_file_413_ = lean_ctor_get(v_error_411_, 0);
lean_inc_ref(v_file_413_);
v_line_414_ = lean_ctor_get(v_error_411_, 1);
lean_inc(v_line_414_);
v_column_415_ = lean_ctor_get(v_error_411_, 2);
lean_inc(v_column_415_);
v_message_416_ = lean_ctor_get(v_error_411_, 3);
lean_inc_ref(v_message_416_);
lean_dec_ref(v_error_411_);
v___x_417_ = lean_string_utf8_byte_size(v_file_413_);
v___x_418_ = lean_unsigned_to_nat(0u);
v___x_419_ = lean_nat_dec_eq(v___x_417_, v___x_418_);
if (v___x_419_ == 0)
{
lean_object* v___x_420_; 
v___x_420_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_410_, v_file_413_);
if (lean_obj_tag(v___x_420_) == 0)
{
lean_object* v_a_421_; lean_object* v___x_423_; uint8_t v_isShared_424_; uint8_t v_isSharedCheck_440_; 
v_a_421_ = lean_ctor_get(v___x_420_, 0);
v_isSharedCheck_440_ = !lean_is_exclusive(v___x_420_);
if (v_isSharedCheck_440_ == 0)
{
v___x_423_ = v___x_420_;
v_isShared_424_ = v_isSharedCheck_440_;
goto v_resetjp_422_;
}
else
{
lean_inc(v_a_421_);
lean_dec(v___x_420_);
v___x_423_ = lean_box(0);
v_isShared_424_ = v_isSharedCheck_440_;
goto v_resetjp_422_;
}
v_resetjp_422_:
{
lean_object* v___x_425_; lean_object* v___x_426_; lean_object* v___x_427_; lean_object* v___x_428_; lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; lean_object* v___x_438_; 
v___x_425_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_slice___closed__0));
v___x_426_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_427_ = lean_string_append(v_a_421_, v___x_426_);
v___x_428_ = l_Nat_reprFast(v_line_414_);
v___x_429_ = lean_string_append(v___x_427_, v___x_428_);
lean_dec_ref(v___x_428_);
v___x_430_ = lean_string_append(v___x_429_, v___x_426_);
v___x_431_ = l_Nat_reprFast(v_column_415_);
v___x_432_ = lean_string_append(v___x_430_, v___x_431_);
lean_dec_ref(v___x_431_);
v___x_433_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___closed__0));
v___x_434_ = lean_string_append(v___x_432_, v___x_433_);
v___x_435_ = lean_string_append(v___x_434_, v_message_416_);
lean_dec_ref(v_message_416_);
v___x_436_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_425_, v___x_435_);
if (v_isShared_424_ == 0)
{
lean_ctor_set(v___x_423_, 0, v___x_436_);
v___x_438_ = v___x_423_;
goto v_reusejp_437_;
}
else
{
lean_object* v_reuseFailAlloc_439_; 
v_reuseFailAlloc_439_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_439_, 0, v___x_436_);
v___x_438_ = v_reuseFailAlloc_439_;
goto v_reusejp_437_;
}
v_reusejp_437_:
{
return v___x_438_;
}
}
}
else
{
lean_object* v_a_441_; lean_object* v___x_443_; uint8_t v_isShared_444_; uint8_t v_isSharedCheck_448_; 
lean_dec_ref(v_message_416_);
lean_dec(v_column_415_);
lean_dec(v_line_414_);
v_a_441_ = lean_ctor_get(v___x_420_, 0);
v_isSharedCheck_448_ = !lean_is_exclusive(v___x_420_);
if (v_isSharedCheck_448_ == 0)
{
v___x_443_ = v___x_420_;
v_isShared_444_ = v_isSharedCheck_448_;
goto v_resetjp_442_;
}
else
{
lean_inc(v_a_441_);
lean_dec(v___x_420_);
v___x_443_ = lean_box(0);
v_isShared_444_ = v_isSharedCheck_448_;
goto v_resetjp_442_;
}
v_resetjp_442_:
{
lean_object* v___x_446_; 
if (v_isShared_444_ == 0)
{
v___x_446_ = v___x_443_;
goto v_reusejp_445_;
}
else
{
lean_object* v_reuseFailAlloc_447_; 
v_reuseFailAlloc_447_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_447_, 0, v_a_441_);
v___x_446_ = v_reuseFailAlloc_447_;
goto v_reusejp_445_;
}
v_reusejp_445_:
{
return v___x_446_;
}
}
}
}
else
{
uint32_t v___x_449_; lean_object* v___x_450_; lean_object* v___x_451_; 
lean_dec(v_column_415_);
lean_dec(v_line_414_);
lean_dec_ref(v_file_413_);
lean_dec_ref(v_root_410_);
v___x_449_ = 254;
v___x_450_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure(v___x_449_, v_message_416_);
v___x_451_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_451_, 0, v___x_450_);
return v___x_451_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure___boxed(lean_object* v_root_452_, lean_object* v_error_453_, lean_object* v_a_454_){
_start:
{
lean_object* v_res_455_; 
v_res_455_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure(v_root_452_, v_error_453_);
return v_res_455_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(lean_object* v_root_457_, lean_object* v_id_458_, lean_object* v_error_459_){
_start:
{
lean_object* v_file_461_; lean_object* v_line_462_; lean_object* v_column_463_; lean_object* v_message_464_; lean_object* v___x_465_; 
v_file_461_ = lean_ctor_get(v_error_459_, 0);
lean_inc_ref(v_file_461_);
v_line_462_ = lean_ctor_get(v_error_459_, 1);
lean_inc(v_line_462_);
v_column_463_ = lean_ctor_get(v_error_459_, 2);
lean_inc(v_column_463_);
v_message_464_ = lean_ctor_get(v_error_459_, 3);
lean_inc_ref(v_message_464_);
lean_dec_ref(v_error_459_);
v___x_465_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_457_, v_file_461_);
if (lean_obj_tag(v___x_465_) == 0)
{
lean_object* v_a_466_; lean_object* v___x_468_; uint8_t v_isShared_469_; uint8_t v_isSharedCheck_486_; 
v_a_466_ = lean_ctor_get(v___x_465_, 0);
v_isSharedCheck_486_ = !lean_is_exclusive(v___x_465_);
if (v_isSharedCheck_486_ == 0)
{
v___x_468_ = v___x_465_;
v_isShared_469_ = v_isSharedCheck_486_;
goto v_resetjp_467_;
}
else
{
lean_inc(v_a_466_);
lean_dec(v___x_465_);
v___x_468_ = lean_box(0);
v_isShared_469_ = v_isSharedCheck_486_;
goto v_resetjp_467_;
}
v_resetjp_467_:
{
lean_object* v___x_470_; lean_object* v___x_471_; lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v___x_474_; lean_object* v___x_475_; lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; lean_object* v___x_480_; lean_object* v___x_481_; lean_object* v___x_482_; lean_object* v___x_484_; 
v___x_470_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_471_ = lean_string_append(v_a_466_, v___x_470_);
v___x_472_ = l_Nat_reprFast(v_line_462_);
v___x_473_ = lean_string_append(v___x_471_, v___x_472_);
lean_dec_ref(v___x_472_);
v___x_474_ = lean_string_append(v___x_473_, v___x_470_);
v___x_475_ = l_Nat_reprFast(v_column_463_);
v___x_476_ = lean_string_append(v___x_474_, v___x_475_);
lean_dec_ref(v___x_475_);
v___x_477_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___closed__0));
v___x_478_ = lean_string_append(v___x_476_, v___x_477_);
v___x_479_ = lean_string_append(v___x_478_, v_id_458_);
v___x_480_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1));
v___x_481_ = lean_string_append(v___x_479_, v___x_480_);
v___x_482_ = lean_string_append(v___x_481_, v_message_464_);
lean_dec_ref(v_message_464_);
if (v_isShared_469_ == 0)
{
lean_ctor_set(v___x_468_, 0, v___x_482_);
v___x_484_ = v___x_468_;
goto v_reusejp_483_;
}
else
{
lean_object* v_reuseFailAlloc_485_; 
v_reuseFailAlloc_485_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_485_, 0, v___x_482_);
v___x_484_ = v_reuseFailAlloc_485_;
goto v_reusejp_483_;
}
v_reusejp_483_:
{
return v___x_484_;
}
}
}
else
{
lean_dec_ref(v_message_464_);
lean_dec(v_column_463_);
lean_dec(v_line_462_);
return v___x_465_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted___boxed(lean_object* v_root_487_, lean_object* v_id_488_, lean_object* v_error_489_, lean_object* v_a_490_){
_start:
{
lean_object* v_res_491_; 
v_res_491_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(v_root_487_, v_id_488_, v_error_489_);
lean_dec_ref(v_id_488_);
return v_res_491_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1(void){
_start:
{
lean_object* v___x_493_; lean_object* v___x_494_; 
v___x_493_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__0));
v___x_494_ = lean_string_utf8_byte_size(v___x_493_);
return v___x_494_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize(lean_object* v_workspace_495_, lean_object* v_path_496_){
_start:
{
lean_object* v___x_500_; lean_object* v___x_501_; lean_object* v___x_502_; uint8_t v___x_503_; 
v___x_500_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__0));
v___x_501_ = lean_string_utf8_byte_size(v_path_496_);
v___x_502_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize___closed__1);
v___x_503_ = lean_nat_dec_le(v___x_502_, v___x_501_);
if (v___x_503_ == 0)
{
goto v___jp_497_;
}
else
{
lean_object* v___x_504_; uint8_t v___x_505_; 
v___x_504_ = lean_unsigned_to_nat(0u);
v___x_505_ = lean_string_memcmp(v_path_496_, v___x_500_, v___x_504_, v___x_504_, v___x_502_);
if (v___x_505_ == 0)
{
goto v___jp_497_;
}
else
{
lean_object* v___x_506_; lean_object* v___x_507_; lean_object* v___x_508_; lean_object* v___x_509_; lean_object* v___x_510_; 
v___x_506_ = lean_unsigned_to_nat(2u);
lean_inc_ref(v_path_496_);
v___x_507_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_507_, 0, v_path_496_);
lean_ctor_set(v___x_507_, 1, v___x_504_);
lean_ctor_set(v___x_507_, 2, v___x_501_);
v___x_508_ = l_String_Slice_Pos_nextn(v___x_507_, v___x_504_, v___x_506_);
lean_dec_ref_known(v___x_507_, 3);
v___x_509_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_509_, 0, v_path_496_);
lean_ctor_set(v___x_509_, 1, v___x_508_);
lean_ctor_set(v___x_509_, 2, v___x_501_);
v___x_510_ = l_String_Slice_toString(v___x_509_);
lean_dec_ref_known(v___x_509_, 3);
v_path_496_ = v___x_510_;
goto _start;
}
}
v___jp_497_:
{
lean_object* v___x_498_; 
lean_inc_ref(v_path_496_);
v___x_498_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_workspace_495_, v_path_496_);
if (lean_obj_tag(v___x_498_) == 0)
{
return v_path_496_;
}
else
{
lean_object* v_val_499_; 
lean_dec_ref(v_path_496_);
v_val_499_ = lean_ctor_get(v___x_498_, 0);
lean_inc(v_val_499_);
lean_dec_ref_known(v___x_498_, 1);
return v_val_499_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1(lean_object* v_head_515_, lean_object* v_as_516_, size_t v_sz_517_, size_t v_i_518_, lean_object* v_b_519_){
_start:
{
uint8_t v___x_520_; 
v___x_520_ = lean_usize_dec_lt(v_i_518_, v_sz_517_);
if (v___x_520_ == 0)
{
lean_dec_ref(v_head_515_);
lean_inc_ref(v_b_519_);
return v_b_519_;
}
else
{
lean_object* v_a_521_; lean_object* v_module_522_; lean_object* v___x_523_; lean_object* v___x_524_; lean_object* v___x_525_; lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; uint8_t v___x_529_; 
v_a_521_ = lean_array_uget_borrowed(v_as_516_, v_i_518_);
v_module_522_ = lean_ctor_get(v_a_521_, 1);
v___x_523_ = lean_box(0);
v___x_524_ = lean_unsigned_to_nat(0u);
v___x_525_ = lean_string_utf8_byte_size(v_head_515_);
lean_inc_ref(v_head_515_);
v___x_526_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_526_, 0, v_head_515_);
lean_ctor_set(v___x_526_, 1, v___x_524_);
lean_ctor_set(v___x_526_, 2, v___x_525_);
v___x_527_ = l_String_Slice_trimAscii(v___x_526_);
v___x_528_ = l_String_Slice_toString(v___x_527_);
lean_dec_ref(v___x_527_);
v___x_529_ = lean_string_dec_eq(v_module_522_, v___x_528_);
lean_dec_ref(v___x_528_);
if (v___x_529_ == 0)
{
lean_object* v___x_530_; size_t v___x_531_; size_t v___x_532_; 
v___x_530_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0));
v___x_531_ = ((size_t)1ULL);
v___x_532_ = lean_usize_add(v_i_518_, v___x_531_);
v_i_518_ = v___x_532_;
v_b_519_ = v___x_530_;
goto _start;
}
else
{
lean_object* v___x_534_; lean_object* v___x_535_; lean_object* v___x_536_; 
lean_dec_ref(v_head_515_);
lean_inc(v_a_521_);
v___x_534_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_534_, 0, v_a_521_);
v___x_535_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_535_, 0, v___x_534_);
v___x_536_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_536_, 0, v___x_535_);
lean_ctor_set(v___x_536_, 1, v___x_523_);
return v___x_536_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___boxed(lean_object* v_head_537_, lean_object* v_as_538_, lean_object* v_sz_539_, lean_object* v_i_540_, lean_object* v_b_541_){
_start:
{
size_t v_sz_boxed_542_; size_t v_i_boxed_543_; lean_object* v_res_544_; 
v_sz_boxed_542_ = lean_unbox_usize(v_sz_539_);
lean_dec(v_sz_539_);
v_i_boxed_543_ = lean_unbox_usize(v_i_540_);
lean_dec(v_i_540_);
v_res_544_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1(v_head_537_, v_as_538_, v_sz_boxed_542_, v_i_boxed_543_, v_b_541_);
lean_dec_ref(v_b_541_);
lean_dec_ref(v_as_538_);
return v_res_544_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0(lean_object* v_head_545_, lean_object* v_as_546_, size_t v_sz_547_, size_t v_i_548_, lean_object* v_b_549_){
_start:
{
uint8_t v___x_550_; 
v___x_550_ = lean_usize_dec_lt(v_i_548_, v_sz_547_);
if (v___x_550_ == 0)
{
lean_inc_ref(v_b_549_);
return v_b_549_;
}
else
{
lean_object* v_a_551_; lean_object* v_module_552_; lean_object* v___x_553_; uint8_t v___x_554_; 
v_a_551_ = lean_array_uget_borrowed(v_as_546_, v_i_548_);
v_module_552_ = lean_ctor_get(v_a_551_, 1);
v___x_553_ = lean_box(0);
v___x_554_ = lean_string_dec_eq(v_module_552_, v_head_545_);
if (v___x_554_ == 0)
{
lean_object* v___x_555_; size_t v___x_556_; size_t v___x_557_; 
v___x_555_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0));
v___x_556_ = ((size_t)1ULL);
v___x_557_ = lean_usize_add(v_i_548_, v___x_556_);
v_i_548_ = v___x_557_;
v_b_549_ = v___x_555_;
goto _start;
}
else
{
lean_object* v___x_559_; lean_object* v___x_560_; lean_object* v___x_561_; 
lean_inc(v_a_551_);
v___x_559_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_559_, 0, v_a_551_);
v___x_560_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_560_, 0, v___x_559_);
v___x_561_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_561_, 0, v___x_560_);
lean_ctor_set(v___x_561_, 1, v___x_553_);
return v___x_561_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0___boxed(lean_object* v_head_562_, lean_object* v_as_563_, lean_object* v_sz_564_, lean_object* v_i_565_, lean_object* v_b_566_){
_start:
{
size_t v_sz_boxed_567_; size_t v_i_boxed_568_; lean_object* v_res_569_; 
v_sz_boxed_567_ = lean_unbox_usize(v_sz_564_);
lean_dec(v_sz_564_);
v_i_boxed_568_ = lean_unbox_usize(v_i_565_);
lean_dec(v_i_565_);
v_res_569_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0(v_head_562_, v_as_563_, v_sz_boxed_567_, v_i_boxed_568_, v_b_566_);
lean_dec_ref(v_b_566_);
lean_dec_ref(v_as_563_);
lean_dec_ref(v_head_562_);
return v_res_569_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate(lean_object* v_root_580_, lean_object* v_blocks_581_, lean_object* v_line_582_){
_start:
{
lean_object* v___x_599_; lean_object* v___x_600_; lean_object* v___x_601_; lean_object* v___x_602_; 
v___x_599_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__0));
v___x_600_ = lean_unsigned_to_nat(0u);
v___x_601_ = lean_box(0);
v___x_602_ = l_String_splitOnAux(v_line_582_, v___x_599_, v___x_600_, v___x_600_, v___x_600_, v___x_601_);
if (lean_obj_tag(v___x_602_) == 1)
{
lean_object* v_tail_603_; 
v_tail_603_ = lean_ctor_get(v___x_602_, 1);
lean_inc(v_tail_603_);
lean_dec_ref_known(v___x_602_, 2);
if (lean_obj_tag(v_tail_603_) == 1)
{
lean_object* v_tail_604_; 
v_tail_604_ = lean_ctor_get(v_tail_603_, 1);
lean_inc(v_tail_604_);
if (lean_obj_tag(v_tail_604_) == 0)
{
lean_object* v_head_605_; lean_object* v___x_606_; lean_object* v___x_607_; 
v_head_605_ = lean_ctor_get(v_tail_603_, 0);
lean_inc(v_head_605_);
lean_dec_ref_known(v_tail_603_, 2);
v___x_606_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__1));
v___x_607_ = l_String_splitOnAux(v_head_605_, v___x_606_, v___x_600_, v___x_600_, v___x_600_, v_tail_604_);
lean_dec(v_head_605_);
if (lean_obj_tag(v___x_607_) == 1)
{
lean_object* v_tail_608_; 
v_tail_608_ = lean_ctor_get(v___x_607_, 1);
lean_inc(v_tail_608_);
if (lean_obj_tag(v_tail_608_) == 1)
{
lean_object* v_tail_609_; 
v_tail_609_ = lean_ctor_get(v_tail_608_, 1);
lean_inc(v_tail_609_);
if (lean_obj_tag(v_tail_609_) == 0)
{
lean_object* v_head_610_; lean_object* v_head_611_; lean_object* v___x_612_; lean_object* v___x_613_; 
v_head_610_ = lean_ctor_get(v___x_607_, 0);
lean_inc(v_head_610_);
lean_dec_ref_known(v___x_607_, 2);
v_head_611_ = lean_ctor_get(v_tail_608_, 0);
lean_inc(v_head_611_);
lean_dec_ref_known(v_tail_608_, 2);
v___x_612_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__2));
v___x_613_ = l_String_splitOnAux(v_head_611_, v___x_612_, v___x_600_, v___x_600_, v___x_600_, v_tail_609_);
lean_dec(v_head_611_);
if (lean_obj_tag(v___x_613_) == 1)
{
lean_object* v_tail_614_; 
v_tail_614_ = lean_ctor_get(v___x_613_, 1);
lean_inc(v_tail_614_);
if (lean_obj_tag(v_tail_614_) == 1)
{
lean_object* v_tail_615_; 
v_tail_615_ = lean_ctor_get(v_tail_614_, 1);
if (lean_obj_tag(v_tail_615_) == 0)
{
lean_object* v_head_616_; lean_object* v_head_617_; lean_object* v___x_618_; size_t v_sz_619_; size_t v___x_620_; lean_object* v___x_621_; lean_object* v_fst_622_; 
v_head_616_ = lean_ctor_get(v___x_613_, 0);
lean_inc(v_head_616_);
lean_dec_ref_known(v___x_613_, 2);
v_head_617_ = lean_ctor_get(v_tail_614_, 0);
lean_inc(v_head_617_);
lean_dec_ref_known(v_tail_614_, 2);
v___x_618_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0));
v_sz_619_ = lean_array_size(v_blocks_581_);
v___x_620_ = ((size_t)0ULL);
v___x_621_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__0(v_head_610_, v_blocks_581_, v_sz_619_, v___x_620_, v___x_618_);
lean_dec(v_head_610_);
v_fst_622_ = lean_ctor_get(v___x_621_, 0);
lean_inc(v_fst_622_);
lean_dec_ref(v___x_621_);
if (lean_obj_tag(v_fst_622_) == 0)
{
lean_dec(v_head_617_);
lean_dec(v_head_616_);
lean_dec_ref(v_root_580_);
goto v___jp_593_;
}
else
{
lean_object* v_val_623_; 
v_val_623_ = lean_ctor_get(v_fst_622_, 0);
lean_inc(v_val_623_);
lean_dec_ref_known(v_fst_622_, 1);
if (lean_obj_tag(v_val_623_) == 1)
{
lean_object* v_val_624_; lean_object* v___x_625_; lean_object* v_fst_626_; 
v_val_624_ = lean_ctor_get(v_val_623_, 0);
lean_inc(v_val_624_);
lean_dec_ref_known(v_val_623_, 1);
v___x_625_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1(v_head_617_, v_blocks_581_, v_sz_619_, v___x_620_, v___x_618_);
v_fst_626_ = lean_ctor_get(v___x_625_, 0);
lean_inc(v_fst_626_);
lean_dec_ref(v___x_625_);
if (lean_obj_tag(v_fst_626_) == 0)
{
lean_dec(v_val_624_);
lean_dec(v_head_616_);
lean_dec_ref(v_root_580_);
goto v___jp_596_;
}
else
{
lean_object* v_val_627_; 
v_val_627_ = lean_ctor_get(v_fst_626_, 0);
lean_inc(v_val_627_);
lean_dec_ref_known(v_fst_626_, 1);
if (lean_obj_tag(v_val_627_) == 1)
{
lean_object* v_origin_628_; lean_object* v_val_629_; lean_object* v___x_631_; uint8_t v_isShared_632_; uint8_t v_isSharedCheck_685_; 
v_origin_628_ = lean_ctor_get(v_val_624_, 7);
lean_inc_ref(v_origin_628_);
v_val_629_ = lean_ctor_get(v_val_627_, 0);
v_isSharedCheck_685_ = !lean_is_exclusive(v_val_627_);
if (v_isSharedCheck_685_ == 0)
{
v___x_631_ = v_val_627_;
v_isShared_632_ = v_isSharedCheck_685_;
goto v_resetjp_630_;
}
else
{
lean_inc(v_val_629_);
lean_dec(v_val_627_);
v___x_631_ = lean_box(0);
v_isShared_632_ = v_isSharedCheck_685_;
goto v_resetjp_630_;
}
v_resetjp_630_:
{
lean_object* v_name_633_; lean_object* v_file_634_; lean_object* v_line_635_; lean_object* v___x_636_; 
v_name_633_ = lean_ctor_get(v_val_624_, 0);
lean_inc_ref(v_name_633_);
lean_dec(v_val_624_);
v_file_634_ = lean_ctor_get(v_origin_628_, 0);
lean_inc_ref(v_file_634_);
v_line_635_ = lean_ctor_get(v_origin_628_, 1);
lean_inc(v_line_635_);
lean_dec_ref(v_origin_628_);
v___x_636_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_580_, v_file_634_);
if (lean_obj_tag(v___x_636_) == 0)
{
lean_object* v_origin_637_; lean_object* v_a_638_; lean_object* v___x_640_; uint8_t v_isShared_641_; uint8_t v_isSharedCheck_676_; 
v_origin_637_ = lean_ctor_get(v_val_629_, 7);
lean_inc_ref(v_origin_637_);
v_a_638_ = lean_ctor_get(v___x_636_, 0);
v_isSharedCheck_676_ = !lean_is_exclusive(v___x_636_);
if (v_isSharedCheck_676_ == 0)
{
v___x_640_ = v___x_636_;
v_isShared_641_ = v_isSharedCheck_676_;
goto v_resetjp_639_;
}
else
{
lean_inc(v_a_638_);
lean_dec(v___x_636_);
v___x_640_ = lean_box(0);
v_isShared_641_ = v_isSharedCheck_676_;
goto v_resetjp_639_;
}
v_resetjp_639_:
{
lean_object* v_name_642_; lean_object* v_file_643_; lean_object* v_line_644_; lean_object* v___x_645_; lean_object* v___x_646_; lean_object* v___x_647_; lean_object* v___x_648_; lean_object* v___x_649_; lean_object* v___x_650_; lean_object* v___x_651_; lean_object* v___x_652_; lean_object* v___x_653_; lean_object* v___x_654_; lean_object* v___x_655_; lean_object* v___x_656_; lean_object* v___x_657_; lean_object* v___x_658_; lean_object* v___x_659_; lean_object* v___x_660_; lean_object* v___x_661_; lean_object* v___x_662_; lean_object* v___x_663_; lean_object* v___x_664_; lean_object* v___x_665_; lean_object* v___x_666_; lean_object* v___x_667_; lean_object* v___x_668_; lean_object* v___x_669_; lean_object* v___x_671_; 
v_name_642_ = lean_ctor_get(v_val_629_, 0);
lean_inc_ref(v_name_642_);
lean_dec(v_val_629_);
v_file_643_ = lean_ctor_get(v_origin_637_, 0);
lean_inc_ref(v_file_643_);
v_line_644_ = lean_ctor_get(v_origin_637_, 1);
lean_inc(v_line_644_);
lean_dec_ref(v_origin_637_);
v___x_645_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_646_ = lean_string_append(v_a_638_, v___x_645_);
v___x_647_ = l_Nat_reprFast(v_line_635_);
v___x_648_ = lean_string_append(v___x_646_, v___x_647_);
lean_dec_ref(v___x_647_);
v___x_649_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__3));
v___x_650_ = lean_string_append(v___x_648_, v___x_649_);
v___x_651_ = lean_string_append(v___x_650_, v_name_642_);
lean_dec_ref(v_name_642_);
v___x_652_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__4));
v___x_653_ = lean_string_append(v___x_651_, v___x_652_);
v___x_654_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__5));
v___x_655_ = lean_string_append(v___x_654_, v_file_643_);
lean_dec_ref(v_file_643_);
v___x_656_ = lean_string_append(v___x_655_, v___x_645_);
v___x_657_ = l_Nat_reprFast(v_line_644_);
v___x_658_ = lean_string_append(v___x_656_, v___x_657_);
lean_dec_ref(v___x_657_);
v___x_659_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__6));
v___x_660_ = lean_string_append(v___x_658_, v___x_659_);
v___x_661_ = lean_string_append(v___x_660_, v_name_633_);
lean_dec_ref(v_name_633_);
v___x_662_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__7));
v___x_663_ = lean_string_append(v___x_661_, v___x_662_);
v___x_664_ = lean_string_append(v___x_663_, v_head_616_);
lean_dec(v_head_616_);
v___x_665_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__8));
v___x_666_ = lean_string_append(v___x_664_, v___x_665_);
v___x_667_ = lean_string_append(v___x_653_, v___x_666_);
lean_dec_ref(v___x_666_);
v___x_668_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___closed__9));
v___x_669_ = lean_string_append(v___x_667_, v___x_668_);
if (v_isShared_632_ == 0)
{
lean_ctor_set(v___x_631_, 0, v___x_669_);
v___x_671_ = v___x_631_;
goto v_reusejp_670_;
}
else
{
lean_object* v_reuseFailAlloc_675_; 
v_reuseFailAlloc_675_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_675_, 0, v___x_669_);
v___x_671_ = v_reuseFailAlloc_675_;
goto v_reusejp_670_;
}
v_reusejp_670_:
{
lean_object* v___x_673_; 
if (v_isShared_641_ == 0)
{
lean_ctor_set(v___x_640_, 0, v___x_671_);
v___x_673_ = v___x_640_;
goto v_reusejp_672_;
}
else
{
lean_object* v_reuseFailAlloc_674_; 
v_reuseFailAlloc_674_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_674_, 0, v___x_671_);
v___x_673_ = v_reuseFailAlloc_674_;
goto v_reusejp_672_;
}
v_reusejp_672_:
{
return v___x_673_;
}
}
}
}
else
{
lean_object* v_a_677_; lean_object* v___x_679_; uint8_t v_isShared_680_; uint8_t v_isSharedCheck_684_; 
lean_dec(v_line_635_);
lean_dec_ref(v_name_633_);
lean_del_object(v___x_631_);
lean_dec(v_val_629_);
lean_dec(v_head_616_);
v_a_677_ = lean_ctor_get(v___x_636_, 0);
v_isSharedCheck_684_ = !lean_is_exclusive(v___x_636_);
if (v_isSharedCheck_684_ == 0)
{
v___x_679_ = v___x_636_;
v_isShared_680_ = v_isSharedCheck_684_;
goto v_resetjp_678_;
}
else
{
lean_inc(v_a_677_);
lean_dec(v___x_636_);
v___x_679_ = lean_box(0);
v_isShared_680_ = v_isSharedCheck_684_;
goto v_resetjp_678_;
}
v_resetjp_678_:
{
lean_object* v___x_682_; 
if (v_isShared_680_ == 0)
{
v___x_682_ = v___x_679_;
goto v_reusejp_681_;
}
else
{
lean_object* v_reuseFailAlloc_683_; 
v_reuseFailAlloc_683_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_683_, 0, v_a_677_);
v___x_682_ = v_reuseFailAlloc_683_;
goto v_reusejp_681_;
}
v_reusejp_681_:
{
return v___x_682_;
}
}
}
}
}
else
{
lean_dec(v_val_627_);
lean_dec(v_val_624_);
lean_dec(v_head_616_);
lean_dec_ref(v_root_580_);
goto v___jp_596_;
}
}
}
else
{
lean_dec(v_val_623_);
lean_dec(v_head_617_);
lean_dec(v_head_616_);
lean_dec_ref(v_root_580_);
goto v___jp_593_;
}
}
}
else
{
lean_dec_ref_known(v_tail_614_, 2);
lean_dec_ref_known(v___x_613_, 2);
lean_dec(v_head_610_);
lean_dec_ref(v_root_580_);
goto v___jp_590_;
}
}
else
{
lean_dec_ref_known(v___x_613_, 2);
lean_dec(v_tail_614_);
lean_dec(v_head_610_);
lean_dec_ref(v_root_580_);
goto v___jp_590_;
}
}
else
{
lean_dec(v___x_613_);
lean_dec(v_head_610_);
lean_dec_ref(v_root_580_);
goto v___jp_590_;
}
}
else
{
lean_dec(v_tail_609_);
lean_dec_ref_known(v_tail_608_, 2);
lean_dec_ref_known(v___x_607_, 2);
lean_dec_ref(v_root_580_);
goto v___jp_587_;
}
}
else
{
lean_dec(v_tail_608_);
lean_dec_ref_known(v___x_607_, 2);
lean_dec_ref(v_root_580_);
goto v___jp_587_;
}
}
else
{
lean_dec(v___x_607_);
lean_dec_ref(v_root_580_);
goto v___jp_587_;
}
}
else
{
lean_dec(v_tail_604_);
lean_dec_ref_known(v_tail_603_, 2);
lean_dec_ref(v_root_580_);
goto v___jp_584_;
}
}
else
{
lean_dec(v_tail_603_);
lean_dec_ref(v_root_580_);
goto v___jp_584_;
}
}
else
{
lean_dec(v___x_602_);
lean_dec_ref(v_root_580_);
goto v___jp_584_;
}
v___jp_584_:
{
lean_object* v___x_585_; lean_object* v___x_586_; 
v___x_585_ = lean_box(0);
v___x_586_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_586_, 0, v___x_585_);
return v___x_586_;
}
v___jp_587_:
{
lean_object* v___x_588_; lean_object* v___x_589_; 
v___x_588_ = lean_box(0);
v___x_589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_589_, 0, v___x_588_);
return v___x_589_;
}
v___jp_590_:
{
lean_object* v___x_591_; lean_object* v___x_592_; 
v___x_591_ = lean_box(0);
v___x_592_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_592_, 0, v___x_591_);
return v___x_592_;
}
v___jp_593_:
{
lean_object* v___x_594_; lean_object* v___x_595_; 
v___x_594_ = lean_box(0);
v___x_595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_595_, 0, v___x_594_);
return v___x_595_;
}
v___jp_596_:
{
lean_object* v___x_597_; lean_object* v___x_598_; 
v___x_597_ = lean_box(0);
v___x_598_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_598_, 0, v___x_597_);
return v___x_598_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate___boxed(lean_object* v_root_686_, lean_object* v_blocks_687_, lean_object* v_line_688_, lean_object* v_a_689_){
_start:
{
lean_object* v_res_690_; 
v_res_690_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate(v_root_686_, v_blocks_687_, v_line_688_);
lean_dec_ref(v_line_688_);
lean_dec_ref(v_blocks_687_);
return v_res_690_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0(lean_object* v___x_694_, lean_object* v_as_695_, size_t v_sz_696_, size_t v_i_697_, lean_object* v_b_698_){
_start:
{
uint8_t v___x_699_; 
v___x_699_ = lean_usize_dec_lt(v_i_697_, v_sz_696_);
if (v___x_699_ == 0)
{
lean_inc_ref(v_b_698_);
return v_b_698_;
}
else
{
lean_object* v_a_700_; lean_object* v_path_701_; lean_object* v___x_702_; uint8_t v___x_703_; 
v_a_700_ = lean_array_uget_borrowed(v_as_695_, v_i_697_);
v_path_701_ = lean_ctor_get(v_a_700_, 0);
v___x_702_ = lean_box(0);
v___x_703_ = lean_string_dec_eq(v_path_701_, v___x_694_);
if (v___x_703_ == 0)
{
lean_object* v___x_704_; size_t v___x_705_; size_t v___x_706_; 
v___x_704_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___closed__0));
v___x_705_ = ((size_t)1ULL);
v___x_706_ = lean_usize_add(v_i_697_, v___x_705_);
v_i_697_ = v___x_706_;
v_b_698_ = v___x_704_;
goto _start;
}
else
{
lean_object* v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; 
lean_inc(v_a_700_);
v___x_708_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_708_, 0, v_a_700_);
v___x_709_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_709_, 0, v___x_708_);
v___x_710_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_710_, 0, v___x_709_);
lean_ctor_set(v___x_710_, 1, v___x_702_);
return v___x_710_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___boxed(lean_object* v___x_711_, lean_object* v_as_712_, lean_object* v_sz_713_, lean_object* v_i_714_, lean_object* v_b_715_){
_start:
{
size_t v_sz_boxed_716_; size_t v_i_boxed_717_; lean_object* v_res_718_; 
v_sz_boxed_716_ = lean_unbox_usize(v_sz_713_);
lean_dec(v_sz_713_);
v_i_boxed_717_ = lean_unbox_usize(v_i_714_);
lean_dec(v_i_714_);
v_res_718_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0(v___x_711_, v_as_712_, v_sz_boxed_716_, v_i_boxed_717_, v_b_715_);
lean_dec_ref(v_b_715_);
lean_dec_ref(v_as_712_);
lean_dec_ref(v___x_711_);
return v_res_718_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1(lean_object* v___x_719_, lean_object* v_as_720_, size_t v_sz_721_, size_t v_i_722_, lean_object* v_b_723_){
_start:
{
uint8_t v___x_724_; 
v___x_724_ = lean_usize_dec_lt(v_i_722_, v_sz_721_);
if (v___x_724_ == 0)
{
lean_inc_ref(v_b_723_);
return v_b_723_;
}
else
{
lean_object* v_a_725_; lean_object* v_path_726_; lean_object* v___x_727_; uint8_t v___x_728_; 
v_a_725_ = lean_array_uget_borrowed(v_as_720_, v_i_722_);
v_path_726_ = lean_ctor_get(v_a_725_, 2);
v___x_727_ = lean_box(0);
v___x_728_ = lean_string_dec_eq(v_path_726_, v___x_719_);
if (v___x_728_ == 0)
{
lean_object* v___x_729_; size_t v___x_730_; size_t v___x_731_; 
v___x_729_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0));
v___x_730_ = ((size_t)1ULL);
v___x_731_ = lean_usize_add(v_i_722_, v___x_730_);
v_i_722_ = v___x_731_;
v_b_723_ = v___x_729_;
goto _start;
}
else
{
lean_object* v___x_733_; lean_object* v___x_734_; lean_object* v___x_735_; 
lean_inc(v_a_725_);
v___x_733_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_733_, 0, v_a_725_);
v___x_734_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_734_, 0, v___x_733_);
v___x_735_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_735_, 0, v___x_734_);
lean_ctor_set(v___x_735_, 1, v___x_727_);
return v___x_735_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1___boxed(lean_object* v___x_736_, lean_object* v_as_737_, lean_object* v_sz_738_, lean_object* v_i_739_, lean_object* v_b_740_){
_start:
{
size_t v_sz_boxed_741_; size_t v_i_boxed_742_; lean_object* v_res_743_; 
v_sz_boxed_741_ = lean_unbox_usize(v_sz_738_);
lean_dec(v_sz_738_);
v_i_boxed_742_ = lean_unbox_usize(v_i_739_);
lean_dec(v_i_739_);
v_res_743_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1(v___x_736_, v_as_737_, v_sz_boxed_741_, v_i_boxed_742_, v_b_740_);
lean_dec_ref(v_b_740_);
lean_dec_ref(v_as_737_);
lean_dec_ref(v___x_736_);
return v_res_743_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4(void){
_start:
{
lean_object* v___x_748_; lean_object* v___x_749_; 
v___x_748_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__3));
v___x_749_ = lean_string_utf8_byte_size(v___x_748_);
return v___x_749_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(lean_object* v_root_752_, lean_object* v_workspace_753_, uint8_t v_unit_754_, lean_object* v_blocks_755_, lean_object* v_files_756_, lean_object* v_line_757_){
_start:
{
lean_object* v___x_759_; 
lean_inc_ref(v_root_752_);
v___x_759_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate(v_root_752_, v_blocks_755_, v_line_757_);
if (lean_obj_tag(v___x_759_) == 0)
{
lean_object* v_a_760_; lean_object* v___x_762_; uint8_t v_isShared_763_; uint8_t v_isSharedCheck_909_; 
v_a_760_ = lean_ctor_get(v___x_759_, 0);
v_isSharedCheck_909_ = !lean_is_exclusive(v___x_759_);
if (v_isSharedCheck_909_ == 0)
{
v___x_762_ = v___x_759_;
v_isShared_763_ = v_isSharedCheck_909_;
goto v_resetjp_761_;
}
else
{
lean_inc(v_a_760_);
lean_dec(v___x_759_);
v___x_762_ = lean_box(0);
v_isShared_763_ = v_isSharedCheck_909_;
goto v_resetjp_761_;
}
v_resetjp_761_:
{
if (lean_obj_tag(v_a_760_) == 1)
{
lean_object* v_val_764_; lean_object* v___x_766_; 
lean_dec_ref(v_line_757_);
lean_dec_ref(v_workspace_753_);
lean_dec_ref(v_root_752_);
v_val_764_ = lean_ctor_get(v_a_760_, 0);
lean_inc(v_val_764_);
lean_dec_ref_known(v_a_760_, 1);
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 0, v_val_764_);
v___x_766_ = v___x_762_;
goto v_reusejp_765_;
}
else
{
lean_object* v_reuseFailAlloc_767_; 
v_reuseFailAlloc_767_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_767_, 0, v_val_764_);
v___x_766_ = v_reuseFailAlloc_767_;
goto v_reusejp_765_;
}
v_reusejp_765_:
{
return v___x_766_;
}
}
else
{
lean_object* v___x_768_; 
lean_dec(v_a_760_);
lean_inc_ref(v_line_757_);
v___x_768_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(v_line_757_);
if (lean_obj_tag(v___x_768_) == 1)
{
lean_object* v_val_769_; lean_object* v_path_775_; lean_object* v_row_776_; lean_object* v_column_777_; lean_object* v_severity_778_; lean_object* v_text_779_; lean_object* v___x_780_; lean_object* v___x_859_; size_t v_sz_860_; size_t v___x_861_; lean_object* v___x_862_; lean_object* v_fst_863_; 
lean_dec_ref(v_line_757_);
v_val_769_ = lean_ctor_get(v___x_768_, 0);
lean_inc(v_val_769_);
lean_dec_ref_known(v___x_768_, 1);
v_path_775_ = lean_ctor_get(v_val_769_, 0);
v_row_776_ = lean_ctor_get(v_val_769_, 1);
v_column_777_ = lean_ctor_get(v_val_769_, 2);
v_severity_778_ = lean_ctor_get(v_val_769_, 3);
v_text_779_ = lean_ctor_get(v_val_769_, 4);
lean_inc_ref(v_path_775_);
v___x_780_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_normalize(v_workspace_753_, v_path_775_);
v___x_859_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Diagnostics_0__Leanfran_Embed_Diagnostics_duplicate_spec__1___closed__0));
v_sz_860_ = lean_array_size(v_blocks_755_);
v___x_861_ = ((size_t)0ULL);
v___x_862_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__1(v___x_780_, v_blocks_755_, v_sz_860_, v___x_861_, v___x_859_);
v_fst_863_ = lean_ctor_get(v___x_862_, 0);
lean_inc(v_fst_863_);
lean_dec_ref(v___x_862_);
if (lean_obj_tag(v_fst_863_) == 0)
{
goto v___jp_828_;
}
else
{
lean_object* v_val_864_; 
v_val_864_ = lean_ctor_get(v_fst_863_, 0);
lean_inc(v_val_864_);
lean_dec_ref_known(v_fst_863_, 1);
if (lean_obj_tag(v_val_864_) == 1)
{
lean_object* v_val_865_; lean_object* v_origin_866_; lean_object* v_name_867_; lean_object* v_file_868_; lean_object* v___x_869_; lean_object* v___x_870_; 
lean_inc_ref(v_text_779_);
lean_inc_ref(v_severity_778_);
lean_inc_n(v_column_777_, 2);
lean_inc(v_row_776_);
lean_dec_ref(v___x_780_);
lean_dec(v_val_769_);
lean_del_object(v___x_762_);
v_val_865_ = lean_ctor_get(v_val_864_, 0);
lean_inc(v_val_865_);
lean_dec_ref_known(v_val_864_, 1);
v_origin_866_ = lean_ctor_get(v_val_865_, 7);
v_name_867_ = lean_ctor_get(v_val_865_, 0);
lean_inc_ref(v_name_867_);
v_file_868_ = lean_ctor_get(v_origin_866_, 0);
lean_inc_ref(v_file_868_);
v___x_869_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(v_unit_754_, v_val_865_, v_row_776_, v_column_777_);
v___x_870_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_752_, v_file_868_);
if (lean_obj_tag(v___x_870_) == 0)
{
lean_object* v_a_871_; lean_object* v___x_873_; uint8_t v_isShared_874_; uint8_t v_isSharedCheck_905_; 
v_a_871_ = lean_ctor_get(v___x_870_, 0);
v_isSharedCheck_905_ = !lean_is_exclusive(v___x_870_);
if (v_isSharedCheck_905_ == 0)
{
v___x_873_ = v___x_870_;
v_isShared_874_ = v_isSharedCheck_905_;
goto v_resetjp_872_;
}
else
{
lean_inc(v_a_871_);
lean_dec(v___x_870_);
v___x_873_ = lean_box(0);
v_isShared_874_ = v_isSharedCheck_905_;
goto v_resetjp_872_;
}
v_resetjp_872_:
{
lean_object* v_line_875_; lean_object* v_column_876_; lean_object* v_row_877_; lean_object* v___x_878_; lean_object* v___x_879_; lean_object* v___x_880_; lean_object* v___x_881_; lean_object* v___x_882_; lean_object* v___x_883_; lean_object* v___x_884_; lean_object* v___x_885_; lean_object* v___x_886_; lean_object* v___x_887_; lean_object* v___x_888_; lean_object* v___x_889_; lean_object* v___x_890_; lean_object* v___x_891_; lean_object* v___x_892_; lean_object* v___x_893_; lean_object* v___x_894_; lean_object* v___x_895_; lean_object* v___x_896_; lean_object* v___x_897_; lean_object* v___x_898_; lean_object* v___x_899_; lean_object* v___x_900_; lean_object* v___x_901_; lean_object* v___x_903_; 
v_line_875_ = lean_ctor_get(v___x_869_, 0);
lean_inc(v_line_875_);
v_column_876_ = lean_ctor_get(v___x_869_, 1);
lean_inc(v_column_876_);
v_row_877_ = lean_ctor_get(v___x_869_, 2);
lean_inc(v_row_877_);
lean_dec_ref(v___x_869_);
v___x_878_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_879_ = lean_string_append(v_a_871_, v___x_878_);
v___x_880_ = l_Nat_reprFast(v_line_875_);
v___x_881_ = lean_string_append(v___x_879_, v___x_880_);
lean_dec_ref(v___x_880_);
v___x_882_ = lean_string_append(v___x_881_, v___x_878_);
v___x_883_ = l_Nat_reprFast(v_column_876_);
v___x_884_ = lean_string_append(v___x_882_, v___x_883_);
lean_dec_ref(v___x_883_);
v___x_885_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1));
v___x_886_ = lean_string_append(v___x_884_, v___x_885_);
v___x_887_ = lean_string_append(v___x_886_, v_severity_778_);
lean_dec_ref(v_severity_778_);
v___x_888_ = lean_string_append(v___x_887_, v___x_885_);
v___x_889_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__6));
v___x_890_ = lean_string_append(v___x_889_, v_name_867_);
lean_dec_ref(v_name_867_);
v___x_891_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__1));
v___x_892_ = lean_string_append(v___x_890_, v___x_891_);
v___x_893_ = l_Nat_reprFast(v_row_877_);
v___x_894_ = lean_string_append(v___x_892_, v___x_893_);
lean_dec_ref(v___x_893_);
v___x_895_ = lean_string_append(v___x_894_, v___x_878_);
v___x_896_ = l_Nat_reprFast(v_column_777_);
v___x_897_ = lean_string_append(v___x_895_, v___x_896_);
lean_dec_ref(v___x_896_);
v___x_898_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__2));
v___x_899_ = lean_string_append(v___x_897_, v___x_898_);
v___x_900_ = lean_string_append(v___x_899_, v_text_779_);
lean_dec_ref(v_text_779_);
v___x_901_ = lean_string_append(v___x_888_, v___x_900_);
lean_dec_ref(v___x_900_);
if (v_isShared_874_ == 0)
{
lean_ctor_set(v___x_873_, 0, v___x_901_);
v___x_903_ = v___x_873_;
goto v_reusejp_902_;
}
else
{
lean_object* v_reuseFailAlloc_904_; 
v_reuseFailAlloc_904_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_904_, 0, v___x_901_);
v___x_903_ = v_reuseFailAlloc_904_;
goto v_reusejp_902_;
}
v_reusejp_902_:
{
return v___x_903_;
}
}
}
else
{
lean_dec_ref(v___x_869_);
lean_dec_ref(v_name_867_);
lean_dec_ref(v_text_779_);
lean_dec_ref(v_severity_778_);
lean_dec(v_column_777_);
return v___x_870_;
}
}
else
{
lean_dec(v_val_864_);
goto v___jp_828_;
}
}
v___jp_770_:
{
lean_object* v___x_771_; lean_object* v___x_773_; 
v___x_771_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(v_val_769_);
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 0, v___x_771_);
v___x_773_ = v___x_762_;
goto v_reusejp_772_;
}
else
{
lean_object* v_reuseFailAlloc_774_; 
v_reuseFailAlloc_774_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_774_, 0, v___x_771_);
v___x_773_ = v_reuseFailAlloc_774_;
goto v_reusejp_772_;
}
v_reusejp_772_:
{
return v___x_773_;
}
}
v___jp_781_:
{
lean_object* v___x_782_; size_t v_sz_783_; size_t v___x_784_; lean_object* v___x_785_; lean_object* v_fst_786_; 
v___x_782_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0___closed__0));
v_sz_783_ = lean_array_size(v_files_756_);
v___x_784_ = ((size_t)0ULL);
v___x_785_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Diagnostics_remapLine_spec__0(v___x_780_, v_files_756_, v_sz_783_, v___x_784_, v___x_782_);
lean_dec_ref(v___x_780_);
v_fst_786_ = lean_ctor_get(v___x_785_, 0);
lean_inc(v_fst_786_);
lean_dec_ref(v___x_785_);
if (lean_obj_tag(v_fst_786_) == 0)
{
lean_dec_ref(v_root_752_);
goto v___jp_770_;
}
else
{
lean_object* v_val_787_; 
v_val_787_ = lean_ctor_get(v_fst_786_, 0);
lean_inc(v_val_787_);
lean_dec_ref_known(v_fst_786_, 1);
if (lean_obj_tag(v_val_787_) == 1)
{
lean_object* v_val_788_; lean_object* v_origin_789_; 
v_val_788_ = lean_ctor_get(v_val_787_, 0);
lean_inc(v_val_788_);
lean_dec_ref_known(v_val_787_, 1);
v_origin_789_ = lean_ctor_get(v_val_788_, 2);
if (lean_obj_tag(v_origin_789_) == 1)
{
lean_object* v_val_790_; lean_object* v_path_791_; lean_object* v_file_792_; lean_object* v_line_793_; lean_object* v_column_794_; lean_object* v___x_795_; 
lean_inc_ref(v_text_779_);
lean_inc_ref(v_severity_778_);
lean_inc(v_column_777_);
lean_inc(v_row_776_);
lean_dec(v_val_769_);
lean_del_object(v___x_762_);
v_val_790_ = lean_ctor_get(v_origin_789_, 0);
lean_inc(v_val_790_);
v_path_791_ = lean_ctor_get(v_val_788_, 0);
lean_inc_ref(v_path_791_);
lean_dec(v_val_788_);
v_file_792_ = lean_ctor_get(v_val_790_, 0);
lean_inc_ref(v_file_792_);
v_line_793_ = lean_ctor_get(v_val_790_, 1);
lean_inc(v_line_793_);
v_column_794_ = lean_ctor_get(v_val_790_, 2);
lean_inc(v_column_794_);
lean_dec(v_val_790_);
v___x_795_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_752_, v_file_792_);
if (lean_obj_tag(v___x_795_) == 0)
{
lean_object* v_a_796_; lean_object* v___x_798_; uint8_t v_isShared_799_; uint8_t v_isSharedCheck_827_; 
v_a_796_ = lean_ctor_get(v___x_795_, 0);
v_isSharedCheck_827_ = !lean_is_exclusive(v___x_795_);
if (v_isSharedCheck_827_ == 0)
{
v___x_798_ = v___x_795_;
v_isShared_799_ = v_isSharedCheck_827_;
goto v_resetjp_797_;
}
else
{
lean_inc(v_a_796_);
lean_dec(v___x_795_);
v___x_798_ = lean_box(0);
v_isShared_799_ = v_isSharedCheck_827_;
goto v_resetjp_797_;
}
v_resetjp_797_:
{
lean_object* v___x_800_; lean_object* v___x_801_; lean_object* v___x_802_; lean_object* v___x_803_; lean_object* v___x_804_; lean_object* v___x_805_; lean_object* v___x_806_; lean_object* v___x_807_; lean_object* v___x_808_; lean_object* v___x_809_; lean_object* v___x_810_; lean_object* v___x_811_; lean_object* v___x_812_; lean_object* v___x_813_; lean_object* v___x_814_; lean_object* v___x_815_; lean_object* v___x_816_; lean_object* v___x_817_; lean_object* v___x_818_; lean_object* v___x_819_; lean_object* v___x_820_; lean_object* v___x_821_; lean_object* v___x_822_; lean_object* v___x_823_; lean_object* v___x_825_; 
v___x_800_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__0));
v___x_801_ = lean_string_append(v_a_796_, v___x_800_);
v___x_802_ = l_Nat_reprFast(v_line_793_);
v___x_803_ = lean_string_append(v___x_801_, v___x_802_);
lean_dec_ref(v___x_802_);
v___x_804_ = lean_string_append(v___x_803_, v___x_800_);
v___x_805_ = l_Nat_reprFast(v_column_794_);
v___x_806_ = lean_string_append(v___x_804_, v___x_805_);
lean_dec_ref(v___x_805_);
v___x_807_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render___closed__1));
v___x_808_ = lean_string_append(v___x_806_, v___x_807_);
v___x_809_ = lean_string_append(v___x_808_, v_severity_778_);
lean_dec_ref(v_severity_778_);
v___x_810_ = lean_string_append(v___x_809_, v___x_807_);
v___x_811_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__0));
v___x_812_ = lean_string_append(v___x_811_, v_path_791_);
lean_dec_ref(v_path_791_);
v___x_813_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__1));
v___x_814_ = lean_string_append(v___x_812_, v___x_813_);
v___x_815_ = l_Nat_reprFast(v_row_776_);
v___x_816_ = lean_string_append(v___x_814_, v___x_815_);
lean_dec_ref(v___x_815_);
v___x_817_ = lean_string_append(v___x_816_, v___x_800_);
v___x_818_ = l_Nat_reprFast(v_column_777_);
v___x_819_ = lean_string_append(v___x_817_, v___x_818_);
lean_dec_ref(v___x_818_);
v___x_820_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__2));
v___x_821_ = lean_string_append(v___x_819_, v___x_820_);
v___x_822_ = lean_string_append(v___x_821_, v_text_779_);
lean_dec_ref(v_text_779_);
v___x_823_ = lean_string_append(v___x_810_, v___x_822_);
lean_dec_ref(v___x_822_);
if (v_isShared_799_ == 0)
{
lean_ctor_set(v___x_798_, 0, v___x_823_);
v___x_825_ = v___x_798_;
goto v_reusejp_824_;
}
else
{
lean_object* v_reuseFailAlloc_826_; 
v_reuseFailAlloc_826_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_826_, 0, v___x_823_);
v___x_825_ = v_reuseFailAlloc_826_;
goto v_reusejp_824_;
}
v_reusejp_824_:
{
return v___x_825_;
}
}
}
else
{
lean_dec(v_column_794_);
lean_dec(v_line_793_);
lean_dec_ref(v_path_791_);
lean_dec_ref(v_text_779_);
lean_dec_ref(v_severity_778_);
lean_dec(v_column_777_);
lean_dec(v_row_776_);
return v___x_795_;
}
}
else
{
lean_dec(v_val_788_);
lean_dec_ref(v_root_752_);
goto v___jp_770_;
}
}
else
{
lean_dec(v_val_787_);
lean_dec_ref(v_root_752_);
goto v___jp_770_;
}
}
}
v___jp_828_:
{
lean_object* v___x_829_; lean_object* v___x_830_; lean_object* v___x_831_; uint8_t v___x_832_; 
v___x_829_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__3));
v___x_830_ = lean_string_utf8_byte_size(v___x_780_);
v___x_831_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4, &lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__4);
v___x_832_ = lean_nat_dec_le(v___x_831_, v___x_830_);
if (v___x_832_ == 0)
{
goto v___jp_781_;
}
else
{
lean_object* v___x_833_; uint8_t v___x_834_; 
v___x_833_ = lean_unsigned_to_nat(0u);
v___x_834_ = lean_string_memcmp(v___x_780_, v___x_829_, v___x_833_, v___x_833_, v___x_831_);
if (v___x_834_ == 0)
{
goto v___jp_781_;
}
else
{
lean_object* v___x_836_; uint8_t v_isShared_837_; uint8_t v_isSharedCheck_853_; 
lean_inc_ref(v_text_779_);
lean_inc_ref(v_severity_778_);
lean_inc(v_column_777_);
lean_inc(v_row_776_);
lean_del_object(v___x_762_);
v_isSharedCheck_853_ = !lean_is_exclusive(v_val_769_);
if (v_isSharedCheck_853_ == 0)
{
lean_object* v_unused_854_; lean_object* v_unused_855_; lean_object* v_unused_856_; lean_object* v_unused_857_; lean_object* v_unused_858_; 
v_unused_854_ = lean_ctor_get(v_val_769_, 4);
lean_dec(v_unused_854_);
v_unused_855_ = lean_ctor_get(v_val_769_, 3);
lean_dec(v_unused_855_);
v_unused_856_ = lean_ctor_get(v_val_769_, 2);
lean_dec(v_unused_856_);
v_unused_857_ = lean_ctor_get(v_val_769_, 1);
lean_dec(v_unused_857_);
v_unused_858_ = lean_ctor_get(v_val_769_, 0);
lean_dec(v_unused_858_);
v___x_836_ = v_val_769_;
v_isShared_837_ = v_isSharedCheck_853_;
goto v_resetjp_835_;
}
else
{
lean_dec(v_val_769_);
v___x_836_ = lean_box(0);
v_isShared_837_ = v_isSharedCheck_853_;
goto v_resetjp_835_;
}
v_resetjp_835_:
{
lean_object* v___x_838_; lean_object* v___x_839_; lean_object* v___x_840_; 
v___x_838_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___closed__5));
v___x_839_ = lean_string_append(v___x_838_, v___x_780_);
lean_dec_ref(v___x_780_);
v___x_840_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_752_, v___x_839_);
if (lean_obj_tag(v___x_840_) == 0)
{
lean_object* v_a_841_; lean_object* v___x_843_; uint8_t v_isShared_844_; uint8_t v_isSharedCheck_852_; 
v_a_841_ = lean_ctor_get(v___x_840_, 0);
v_isSharedCheck_852_ = !lean_is_exclusive(v___x_840_);
if (v_isSharedCheck_852_ == 0)
{
v___x_843_ = v___x_840_;
v_isShared_844_ = v_isSharedCheck_852_;
goto v_resetjp_842_;
}
else
{
lean_inc(v_a_841_);
lean_dec(v___x_840_);
v___x_843_ = lean_box(0);
v_isShared_844_ = v_isSharedCheck_852_;
goto v_resetjp_842_;
}
v_resetjp_842_:
{
lean_object* v___x_846_; 
if (v_isShared_837_ == 0)
{
lean_ctor_set(v___x_836_, 0, v_a_841_);
v___x_846_ = v___x_836_;
goto v_reusejp_845_;
}
else
{
lean_object* v_reuseFailAlloc_851_; 
v_reuseFailAlloc_851_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_851_, 0, v_a_841_);
lean_ctor_set(v_reuseFailAlloc_851_, 1, v_row_776_);
lean_ctor_set(v_reuseFailAlloc_851_, 2, v_column_777_);
lean_ctor_set(v_reuseFailAlloc_851_, 3, v_severity_778_);
lean_ctor_set(v_reuseFailAlloc_851_, 4, v_text_779_);
v___x_846_ = v_reuseFailAlloc_851_;
goto v_reusejp_845_;
}
v_reusejp_845_:
{
lean_object* v___x_847_; lean_object* v___x_849_; 
v___x_847_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(v___x_846_);
if (v_isShared_844_ == 0)
{
lean_ctor_set(v___x_843_, 0, v___x_847_);
v___x_849_ = v___x_843_;
goto v_reusejp_848_;
}
else
{
lean_object* v_reuseFailAlloc_850_; 
v_reuseFailAlloc_850_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_850_, 0, v___x_847_);
v___x_849_ = v_reuseFailAlloc_850_;
goto v_reusejp_848_;
}
v_reusejp_848_:
{
return v___x_849_;
}
}
}
}
else
{
lean_del_object(v___x_836_);
lean_dec_ref(v_text_779_);
lean_dec_ref(v_severity_778_);
lean_dec(v_column_777_);
lean_dec(v_row_776_);
return v___x_840_;
}
}
}
}
}
}
else
{
lean_object* v___x_907_; 
lean_dec(v___x_768_);
lean_dec_ref(v_workspace_753_);
lean_dec_ref(v_root_752_);
if (v_isShared_763_ == 0)
{
lean_ctor_set(v___x_762_, 0, v_line_757_);
v___x_907_ = v___x_762_;
goto v_reusejp_906_;
}
else
{
lean_object* v_reuseFailAlloc_908_; 
v_reuseFailAlloc_908_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_908_, 0, v_line_757_);
v___x_907_ = v_reuseFailAlloc_908_;
goto v_reusejp_906_;
}
v_reusejp_906_:
{
return v___x_907_;
}
}
}
}
}
else
{
lean_object* v_a_910_; lean_object* v___x_912_; uint8_t v_isShared_913_; uint8_t v_isSharedCheck_917_; 
lean_dec_ref(v_line_757_);
lean_dec_ref(v_workspace_753_);
lean_dec_ref(v_root_752_);
v_a_910_ = lean_ctor_get(v___x_759_, 0);
v_isSharedCheck_917_ = !lean_is_exclusive(v___x_759_);
if (v_isSharedCheck_917_ == 0)
{
v___x_912_ = v___x_759_;
v_isShared_913_ = v_isSharedCheck_917_;
goto v_resetjp_911_;
}
else
{
lean_inc(v_a_910_);
lean_dec(v___x_759_);
v___x_912_ = lean_box(0);
v_isShared_913_ = v_isSharedCheck_917_;
goto v_resetjp_911_;
}
v_resetjp_911_:
{
lean_object* v___x_915_; 
if (v_isShared_913_ == 0)
{
v___x_915_ = v___x_912_;
goto v_reusejp_914_;
}
else
{
lean_object* v_reuseFailAlloc_916_; 
v_reuseFailAlloc_916_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_916_, 0, v_a_910_);
v___x_915_ = v_reuseFailAlloc_916_;
goto v_reusejp_914_;
}
v_reusejp_914_:
{
return v___x_915_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine___boxed(lean_object* v_root_918_, lean_object* v_workspace_919_, lean_object* v_unit_920_, lean_object* v_blocks_921_, lean_object* v_files_922_, lean_object* v_line_923_, lean_object* v_a_924_){
_start:
{
uint8_t v_unit_boxed_925_; lean_object* v_res_926_; 
v_unit_boxed_925_ = lean_unbox(v_unit_920_);
v_res_926_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(v_root_918_, v_workspace_919_, v_unit_boxed_925_, v_blocks_921_, v_files_922_, v_line_923_);
lean_dec_ref(v_files_922_);
lean_dec_ref(v_blocks_921_);
return v_res_926_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1(lean_object* v_root_927_, lean_object* v_workspace_928_, uint8_t v_unit_929_, lean_object* v_blocks_930_, lean_object* v_files_931_, lean_object* v_x_932_, lean_object* v_x_933_){
_start:
{
if (lean_obj_tag(v_x_932_) == 0)
{
lean_object* v___x_935_; lean_object* v___x_936_; 
lean_dec_ref(v_workspace_928_);
lean_dec_ref(v_root_927_);
v___x_935_ = l_List_reverse___redArg(v_x_933_);
v___x_936_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_936_, 0, v___x_935_);
return v___x_936_;
}
else
{
lean_object* v_head_937_; lean_object* v_tail_938_; lean_object* v___x_940_; uint8_t v_isShared_941_; uint8_t v_isSharedCheck_956_; 
v_head_937_ = lean_ctor_get(v_x_932_, 0);
v_tail_938_ = lean_ctor_get(v_x_932_, 1);
v_isSharedCheck_956_ = !lean_is_exclusive(v_x_932_);
if (v_isSharedCheck_956_ == 0)
{
v___x_940_ = v_x_932_;
v_isShared_941_ = v_isSharedCheck_956_;
goto v_resetjp_939_;
}
else
{
lean_inc(v_tail_938_);
lean_inc(v_head_937_);
lean_dec(v_x_932_);
v___x_940_ = lean_box(0);
v_isShared_941_ = v_isSharedCheck_956_;
goto v_resetjp_939_;
}
v_resetjp_939_:
{
lean_object* v___x_942_; 
lean_inc_ref(v_workspace_928_);
lean_inc_ref(v_root_927_);
v___x_942_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(v_root_927_, v_workspace_928_, v_unit_929_, v_blocks_930_, v_files_931_, v_head_937_);
if (lean_obj_tag(v___x_942_) == 0)
{
lean_object* v_a_943_; lean_object* v___x_945_; 
v_a_943_ = lean_ctor_get(v___x_942_, 0);
lean_inc(v_a_943_);
lean_dec_ref_known(v___x_942_, 1);
if (v_isShared_941_ == 0)
{
lean_ctor_set(v___x_940_, 1, v_x_933_);
lean_ctor_set(v___x_940_, 0, v_a_943_);
v___x_945_ = v___x_940_;
goto v_reusejp_944_;
}
else
{
lean_object* v_reuseFailAlloc_947_; 
v_reuseFailAlloc_947_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_947_, 0, v_a_943_);
lean_ctor_set(v_reuseFailAlloc_947_, 1, v_x_933_);
v___x_945_ = v_reuseFailAlloc_947_;
goto v_reusejp_944_;
}
v_reusejp_944_:
{
v_x_932_ = v_tail_938_;
v_x_933_ = v___x_945_;
goto _start;
}
}
else
{
lean_object* v_a_948_; lean_object* v___x_950_; uint8_t v_isShared_951_; uint8_t v_isSharedCheck_955_; 
lean_del_object(v___x_940_);
lean_dec(v_tail_938_);
lean_dec(v_x_933_);
lean_dec_ref(v_workspace_928_);
lean_dec_ref(v_root_927_);
v_a_948_ = lean_ctor_get(v___x_942_, 0);
v_isSharedCheck_955_ = !lean_is_exclusive(v___x_942_);
if (v_isSharedCheck_955_ == 0)
{
v___x_950_ = v___x_942_;
v_isShared_951_ = v_isSharedCheck_955_;
goto v_resetjp_949_;
}
else
{
lean_inc(v_a_948_);
lean_dec(v___x_942_);
v___x_950_ = lean_box(0);
v_isShared_951_ = v_isSharedCheck_955_;
goto v_resetjp_949_;
}
v_resetjp_949_:
{
lean_object* v___x_953_; 
if (v_isShared_951_ == 0)
{
v___x_953_ = v___x_950_;
goto v_reusejp_952_;
}
else
{
lean_object* v_reuseFailAlloc_954_; 
v_reuseFailAlloc_954_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_954_, 0, v_a_948_);
v___x_953_ = v_reuseFailAlloc_954_;
goto v_reusejp_952_;
}
v_reusejp_952_:
{
return v___x_953_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1___boxed(lean_object* v_root_957_, lean_object* v_workspace_958_, lean_object* v_unit_959_, lean_object* v_blocks_960_, lean_object* v_files_961_, lean_object* v_x_962_, lean_object* v_x_963_, lean_object* v___y_964_){
_start:
{
uint8_t v_unit_boxed_965_; lean_object* v_res_966_; 
v_unit_boxed_965_ = lean_unbox(v_unit_959_);
v_res_966_ = lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1(v_root_957_, v_workspace_958_, v_unit_boxed_965_, v_blocks_960_, v_files_961_, v_x_962_, v_x_963_);
lean_dec_ref(v_files_961_);
lean_dec_ref(v_blocks_960_);
return v_res_966_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1(void){
_start:
{
lean_object* v___x_968_; lean_object* v___x_969_; 
v___x_968_ = ((lean_object*)(lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__0));
v___x_969_ = lean_string_utf8_byte_size(v___x_968_);
return v___x_969_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0(uint8_t v_verbose_970_, lean_object* v_a_971_, lean_object* v_a_972_){
_start:
{
if (lean_obj_tag(v_a_971_) == 0)
{
lean_object* v___x_973_; 
v___x_973_ = l_List_reverse___redArg(v_a_972_);
return v___x_973_;
}
else
{
lean_object* v_head_974_; lean_object* v_tail_975_; lean_object* v___x_977_; uint8_t v_isShared_978_; uint8_t v_isSharedCheck_991_; 
v_head_974_ = lean_ctor_get(v_a_971_, 0);
v_tail_975_ = lean_ctor_get(v_a_971_, 1);
v_isSharedCheck_991_ = !lean_is_exclusive(v_a_971_);
if (v_isSharedCheck_991_ == 0)
{
v___x_977_ = v_a_971_;
v_isShared_978_ = v_isSharedCheck_991_;
goto v_resetjp_976_;
}
else
{
lean_inc(v_tail_975_);
lean_inc(v_head_974_);
lean_dec(v_a_971_);
v___x_977_ = lean_box(0);
v_isShared_978_ = v_isSharedCheck_991_;
goto v_resetjp_976_;
}
v_resetjp_976_:
{
if (v_verbose_970_ == 0)
{
lean_object* v___x_984_; lean_object* v___x_985_; lean_object* v___x_986_; uint8_t v___x_987_; 
v___x_984_ = ((lean_object*)(lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__0));
v___x_985_ = lean_string_utf8_byte_size(v_head_974_);
v___x_986_ = lean_obj_once(&lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1, &lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1_once, _init_lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___closed__1);
v___x_987_ = lean_nat_dec_le(v___x_986_, v___x_985_);
if (v___x_987_ == 0)
{
goto v___jp_979_;
}
else
{
lean_object* v___x_988_; uint8_t v___x_989_; 
v___x_988_ = lean_unsigned_to_nat(0u);
v___x_989_ = lean_string_memcmp(v_head_974_, v___x_984_, v___x_988_, v___x_988_, v___x_986_);
if (v___x_989_ == 0)
{
goto v___jp_979_;
}
else
{
lean_del_object(v___x_977_);
lean_dec(v_head_974_);
v_a_971_ = v_tail_975_;
goto _start;
}
}
}
else
{
goto v___jp_979_;
}
v___jp_979_:
{
lean_object* v___x_981_; 
if (v_isShared_978_ == 0)
{
lean_ctor_set(v___x_977_, 1, v_a_972_);
v___x_981_ = v___x_977_;
goto v_reusejp_980_;
}
else
{
lean_object* v_reuseFailAlloc_983_; 
v_reuseFailAlloc_983_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_983_, 0, v_head_974_);
lean_ctor_set(v_reuseFailAlloc_983_, 1, v_a_972_);
v___x_981_ = v_reuseFailAlloc_983_;
goto v_reusejp_980_;
}
v_reusejp_980_:
{
v_a_971_ = v_tail_975_;
v_a_972_ = v___x_981_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0___boxed(lean_object* v_verbose_992_, lean_object* v_a_993_, lean_object* v_a_994_){
_start:
{
uint8_t v_verbose_boxed_995_; lean_object* v_res_996_; 
v_verbose_boxed_995_ = lean_unbox(v_verbose_992_);
v_res_996_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0(v_verbose_boxed_995_, v_a_993_, v_a_994_);
return v_res_996_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap(lean_object* v_root_997_, lean_object* v_workspace_998_, uint8_t v_unit_999_, lean_object* v_blocks_1000_, lean_object* v_files_1001_, uint8_t v_verbose_1002_, lean_object* v_output_1003_){
_start:
{
lean_object* v___x_1005_; lean_object* v___x_1006_; lean_object* v___x_1007_; lean_object* v___x_1008_; lean_object* v_lines_1009_; lean_object* v___x_1010_; 
v___x_1005_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_failure___closed__0));
v___x_1006_ = lean_unsigned_to_nat(0u);
v___x_1007_ = lean_box(0);
v___x_1008_ = l_String_splitOnAux(v_output_1003_, v___x_1005_, v___x_1006_, v___x_1006_, v___x_1006_, v___x_1007_);
v_lines_1009_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__0(v_verbose_1002_, v___x_1008_, v___x_1007_);
v___x_1010_ = lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Diagnostics_remap_spec__1(v_root_997_, v_workspace_998_, v_unit_999_, v_blocks_1000_, v_files_1001_, v_lines_1009_, v___x_1007_);
if (lean_obj_tag(v___x_1010_) == 0)
{
lean_object* v_a_1011_; lean_object* v___x_1013_; uint8_t v_isShared_1014_; uint8_t v_isSharedCheck_1019_; 
v_a_1011_ = lean_ctor_get(v___x_1010_, 0);
v_isSharedCheck_1019_ = !lean_is_exclusive(v___x_1010_);
if (v_isSharedCheck_1019_ == 0)
{
v___x_1013_ = v___x_1010_;
v_isShared_1014_ = v_isSharedCheck_1019_;
goto v_resetjp_1012_;
}
else
{
lean_inc(v_a_1011_);
lean_dec(v___x_1010_);
v___x_1013_ = lean_box(0);
v_isShared_1014_ = v_isSharedCheck_1019_;
goto v_resetjp_1012_;
}
v_resetjp_1012_:
{
lean_object* v___x_1015_; lean_object* v___x_1017_; 
v___x_1015_ = l_String_intercalate(v___x_1005_, v_a_1011_);
if (v_isShared_1014_ == 0)
{
lean_ctor_set(v___x_1013_, 0, v___x_1015_);
v___x_1017_ = v___x_1013_;
goto v_reusejp_1016_;
}
else
{
lean_object* v_reuseFailAlloc_1018_; 
v_reuseFailAlloc_1018_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1018_, 0, v___x_1015_);
v___x_1017_ = v_reuseFailAlloc_1018_;
goto v_reusejp_1016_;
}
v_reusejp_1016_:
{
return v___x_1017_;
}
}
}
else
{
lean_object* v_a_1020_; lean_object* v___x_1022_; uint8_t v_isShared_1023_; uint8_t v_isSharedCheck_1027_; 
v_a_1020_ = lean_ctor_get(v___x_1010_, 0);
v_isSharedCheck_1027_ = !lean_is_exclusive(v___x_1010_);
if (v_isSharedCheck_1027_ == 0)
{
v___x_1022_ = v___x_1010_;
v_isShared_1023_ = v_isSharedCheck_1027_;
goto v_resetjp_1021_;
}
else
{
lean_inc(v_a_1020_);
lean_dec(v___x_1010_);
v___x_1022_ = lean_box(0);
v_isShared_1023_ = v_isSharedCheck_1027_;
goto v_resetjp_1021_;
}
v_resetjp_1021_:
{
lean_object* v___x_1025_; 
if (v_isShared_1023_ == 0)
{
v___x_1025_ = v___x_1022_;
goto v_reusejp_1024_;
}
else
{
lean_object* v_reuseFailAlloc_1026_; 
v_reuseFailAlloc_1026_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1026_, 0, v_a_1020_);
v___x_1025_ = v_reuseFailAlloc_1026_;
goto v_reusejp_1024_;
}
v_reusejp_1024_:
{
return v___x_1025_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap___boxed(lean_object* v_root_1028_, lean_object* v_workspace_1029_, lean_object* v_unit_1030_, lean_object* v_blocks_1031_, lean_object* v_files_1032_, lean_object* v_verbose_1033_, lean_object* v_output_1034_, lean_object* v_a_1035_){
_start:
{
uint8_t v_unit_boxed_1036_; uint8_t v_verbose_boxed_1037_; lean_object* v_res_1038_; 
v_unit_boxed_1036_ = lean_unbox(v_unit_1030_);
v_verbose_boxed_1037_ = lean_unbox(v_verbose_1033_);
v_res_1038_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap(v_root_1028_, v_workspace_1029_, v_unit_boxed_1036_, v_blocks_1031_, v_files_1032_, v_verbose_boxed_1037_, v_output_1034_);
lean_dec_ref(v_output_1034_);
lean_dec_ref(v_files_1032_);
lean_dec_ref(v_blocks_1031_);
return v_res_1038_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Diagnostics(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Types(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
