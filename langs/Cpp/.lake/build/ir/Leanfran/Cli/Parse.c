// Lean compiler output
// Module: Leanfran.Cli.Parse
// Imports: public import Init public meta import Init public import Leanfran.Cli.Spec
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
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(lean_object*, lean_object*, size_t, size_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_List_beq___at___00Lean_Syntax_instBEqPreresolved_beq_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "--"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "--help"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "-h"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__1_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " is required"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "unknown option '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "' for "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "missing value for '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "expected '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "|"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "', got '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "duplicate option '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__9_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___boxed(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_parse___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_parse___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f___boxed(lean_object*, lean_object*);
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1(void){
_start:
{
lean_object* v___x_2_; lean_object* v___x_3_; 
v___x_2_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__0));
v___x_3_ = lean_string_utf8_byte_size(v___x_2_);
return v___x_3_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue(lean_object* v_arg_4_){
_start:
{
lean_object* v___x_5_; lean_object* v___x_6_; uint8_t v___x_7_; 
v___x_5_ = lean_string_utf8_byte_size(v_arg_4_);
v___x_6_ = lean_unsigned_to_nat(0u);
v___x_7_ = lean_nat_dec_eq(v___x_5_, v___x_6_);
if (v___x_7_ == 0)
{
lean_object* v___x_8_; lean_object* v___x_9_; uint8_t v___x_10_; 
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__0));
v___x_9_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1, &lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___closed__1);
v___x_10_ = lean_nat_dec_le(v___x_9_, v___x_5_);
if (v___x_10_ == 0)
{
uint8_t v___x_11_; 
v___x_11_ = 1;
return v___x_11_;
}
else
{
uint8_t v___x_12_; 
v___x_12_ = lean_string_memcmp(v_arg_4_, v___x_8_, v___x_6_, v___x_6_, v___x_9_);
if (v___x_12_ == 0)
{
return v___x_10_;
}
else
{
return v___x_7_;
}
}
}
else
{
uint8_t v___x_13_; 
v___x_13_ = 0;
return v___x_13_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue___boxed(lean_object* v_arg_14_){
_start:
{
uint8_t v_res_15_; lean_object* v_r_16_; 
v_res_15_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue(v_arg_14_);
lean_dec_ref(v_arg_14_);
v_r_16_ = lean_box(v_res_15_);
return v_r_16_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(lean_object* v_arg_19_){
_start:
{
lean_object* v___x_20_; uint8_t v___x_21_; 
v___x_20_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__0));
v___x_21_ = lean_string_dec_eq(v_arg_19_, v___x_20_);
if (v___x_21_ == 0)
{
lean_object* v___x_22_; uint8_t v___x_23_; 
v___x_22_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___closed__1));
v___x_23_ = lean_string_dec_eq(v_arg_19_, v___x_22_);
return v___x_23_;
}
else
{
return v___x_21_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_isHelp___boxed(lean_object* v_arg_24_){
_start:
{
uint8_t v_res_25_; lean_object* v_r_26_; 
v_res_25_ = lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(v_arg_24_);
lean_dec_ref(v_arg_24_);
v_r_26_ = lean_box(v_res_25_);
return v_r_26_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3(lean_object* v_a_27_, lean_object* v_as_28_, size_t v_i_29_, size_t v_stop_30_){
_start:
{
uint8_t v___x_31_; 
v___x_31_ = lean_usize_dec_eq(v_i_29_, v_stop_30_);
if (v___x_31_ == 0)
{
lean_object* v___x_32_; lean_object* v_fst_33_; lean_object* v_name_34_; uint8_t v___x_35_; 
v___x_32_ = lean_array_uget_borrowed(v_as_28_, v_i_29_);
v_fst_33_ = lean_ctor_get(v___x_32_, 0);
v_name_34_ = lean_ctor_get(v_a_27_, 0);
v___x_35_ = lean_string_dec_eq(v_fst_33_, v_name_34_);
if (v___x_35_ == 0)
{
size_t v___x_36_; size_t v___x_37_; 
v___x_36_ = ((size_t)1ULL);
v___x_37_ = lean_usize_add(v_i_29_, v___x_36_);
v_i_29_ = v___x_37_;
goto _start;
}
else
{
return v___x_35_;
}
}
else
{
uint8_t v___x_39_; 
v___x_39_ = 0;
return v___x_39_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3___boxed(lean_object* v_a_40_, lean_object* v_as_41_, lean_object* v_i_42_, lean_object* v_stop_43_){
_start:
{
size_t v_i_boxed_44_; size_t v_stop_boxed_45_; uint8_t v_res_46_; lean_object* v_r_47_; 
v_i_boxed_44_ = lean_unbox_usize(v_i_42_);
lean_dec(v_i_42_);
v_stop_boxed_45_ = lean_unbox_usize(v_stop_43_);
lean_dec(v_stop_43_);
v_res_46_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3(v_a_40_, v_as_41_, v_i_boxed_44_, v_stop_boxed_45_);
lean_dec_ref(v_as_41_);
lean_dec_ref(v_a_40_);
v_r_47_ = lean_box(v_res_46_);
return v_r_47_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5(lean_object* v_as_49_, size_t v_sz_50_, size_t v_i_51_, lean_object* v_b_52_){
_start:
{
lean_object* v_a_54_; uint8_t v___x_58_; 
v___x_58_ = lean_usize_dec_lt(v_i_51_, v_sz_50_);
if (v___x_58_ == 0)
{
lean_object* v___x_59_; 
v___x_59_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_59_, 0, v_b_52_);
return v___x_59_;
}
else
{
lean_object* v_a_60_; lean_object* v___x_75_; lean_object* v___x_76_; uint8_t v___x_77_; 
v_a_60_ = lean_array_uget_borrowed(v_as_49_, v_i_51_);
v___x_75_ = lean_unsigned_to_nat(0u);
v___x_76_ = lean_array_get_size(v_b_52_);
v___x_77_ = lean_nat_dec_lt(v___x_75_, v___x_76_);
if (v___x_77_ == 0)
{
goto v___jp_61_;
}
else
{
if (v___x_77_ == 0)
{
goto v___jp_61_;
}
else
{
size_t v___x_78_; size_t v___x_79_; uint8_t v___x_80_; 
v___x_78_ = ((size_t)0ULL);
v___x_79_ = lean_usize_of_nat(v___x_76_);
v___x_80_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_parse_spec__3(v_a_60_, v_b_52_, v___x_78_, v___x_79_);
if (v___x_80_ == 0)
{
goto v___jp_61_;
}
else
{
v_a_54_ = v_b_52_;
goto v___jp_53_;
}
}
}
v___jp_61_:
{
uint8_t v_required_62_; 
v_required_62_ = lean_ctor_get_uint8(v_a_60_, sizeof(void*)*5 + 1);
if (v_required_62_ == 0)
{
lean_object* v_default_x3f_63_; 
v_default_x3f_63_ = lean_ctor_get(v_a_60_, 2);
if (lean_obj_tag(v_default_x3f_63_) == 1)
{
lean_object* v_name_64_; lean_object* v_val_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; 
v_name_64_ = lean_ctor_get(v_a_60_, 0);
v_val_65_ = lean_ctor_get(v_default_x3f_63_, 0);
v___x_66_ = lean_unsigned_to_nat(1u);
v___x_67_ = lean_mk_empty_array_with_capacity(v___x_66_);
lean_inc(v_val_65_);
v___x_68_ = lean_array_push(v___x_67_, v_val_65_);
lean_inc_ref(v_name_64_);
v___x_69_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_69_, 0, v_name_64_);
lean_ctor_set(v___x_69_, 1, v___x_68_);
v___x_70_ = lean_array_push(v_b_52_, v___x_69_);
v_a_54_ = v___x_70_;
goto v___jp_53_;
}
else
{
v_a_54_ = v_b_52_;
goto v___jp_53_;
}
}
else
{
lean_object* v_name_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v___x_74_; 
lean_dec_ref(v_b_52_);
v_name_71_ = lean_ctor_get(v_a_60_, 0);
v___x_72_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___closed__0));
lean_inc_ref(v_name_71_);
v___x_73_ = lean_string_append(v_name_71_, v___x_72_);
v___x_74_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_74_, 0, v___x_73_);
return v___x_74_;
}
}
}
v___jp_53_:
{
size_t v___x_55_; size_t v___x_56_; 
v___x_55_ = ((size_t)1ULL);
v___x_56_ = lean_usize_add(v_i_51_, v___x_55_);
v_i_51_ = v___x_56_;
v_b_52_ = v_a_54_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5___boxed(lean_object* v_as_81_, lean_object* v_sz_82_, lean_object* v_i_83_, lean_object* v_b_84_){
_start:
{
size_t v_sz_boxed_85_; size_t v_i_boxed_86_; lean_object* v_res_87_; 
v_sz_boxed_85_ = lean_unbox_usize(v_sz_82_);
lean_dec(v_sz_82_);
v_i_boxed_86_ = lean_unbox_usize(v_i_83_);
lean_dec(v_i_83_);
v_res_87_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5(v_as_81_, v_sz_boxed_85_, v_i_boxed_86_, v_b_84_);
lean_dec_ref(v_as_81_);
return v_res_87_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2(lean_object* v_l_88_, lean_object* v_a_89_, lean_object* v_a_90_){
_start:
{
if (lean_obj_tag(v_a_89_) == 0)
{
lean_dec_ref(v_a_90_);
lean_inc(v_l_88_);
return v_l_88_;
}
else
{
lean_object* v_head_91_; lean_object* v_tail_92_; uint8_t v___x_93_; 
v_head_91_ = lean_ctor_get(v_a_89_, 0);
lean_inc(v_head_91_);
v_tail_92_ = lean_ctor_get(v_a_89_, 1);
lean_inc(v_tail_92_);
lean_dec_ref_known(v_a_89_, 2);
v___x_93_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue(v_head_91_);
if (v___x_93_ == 0)
{
lean_object* v___x_94_; 
lean_dec(v_tail_92_);
lean_dec(v_head_91_);
v___x_94_ = lean_array_to_list(v_a_90_);
return v___x_94_;
}
else
{
lean_object* v___x_95_; 
v___x_95_ = lean_array_push(v_a_90_, v_head_91_);
v_a_89_ = v_tail_92_;
v_a_90_ = v___x_95_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2___boxed(lean_object* v_l_97_, lean_object* v_a_98_, lean_object* v_a_99_){
_start:
{
lean_object* v_res_100_; 
v_res_100_ = lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2(v_l_97_, v_a_98_, v_a_99_);
lean_dec(v_l_97_);
return v_res_100_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1(lean_object* v_a_101_, lean_object* v_as_102_, size_t v_i_103_, size_t v_stop_104_){
_start:
{
uint8_t v___x_105_; 
v___x_105_ = lean_usize_dec_eq(v_i_103_, v_stop_104_);
if (v___x_105_ == 0)
{
lean_object* v___x_106_; uint8_t v___x_107_; 
v___x_106_ = lean_array_uget_borrowed(v_as_102_, v_i_103_);
v___x_107_ = lean_string_dec_eq(v_a_101_, v___x_106_);
if (v___x_107_ == 0)
{
size_t v___x_108_; size_t v___x_109_; 
v___x_108_ = ((size_t)1ULL);
v___x_109_ = lean_usize_add(v_i_103_, v___x_108_);
v_i_103_ = v___x_109_;
goto _start;
}
else
{
return v___x_107_;
}
}
else
{
uint8_t v___x_111_; 
v___x_111_ = 0;
return v___x_111_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1___boxed(lean_object* v_a_112_, lean_object* v_as_113_, lean_object* v_i_114_, lean_object* v_stop_115_){
_start:
{
size_t v_i_boxed_116_; size_t v_stop_boxed_117_; uint8_t v_res_118_; lean_object* v_r_119_; 
v_i_boxed_116_ = lean_unbox_usize(v_i_114_);
lean_dec(v_i_114_);
v_stop_boxed_117_ = lean_unbox_usize(v_stop_115_);
lean_dec(v_stop_115_);
v_res_118_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1(v_a_112_, v_as_113_, v_i_boxed_116_, v_stop_boxed_117_);
lean_dec_ref(v_as_113_);
lean_dec_ref(v_a_112_);
v_r_119_ = lean_box(v_res_118_);
return v_r_119_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(lean_object* v_as_120_, lean_object* v_a_121_){
_start:
{
lean_object* v___x_122_; lean_object* v___x_123_; uint8_t v___x_124_; 
v___x_122_ = lean_unsigned_to_nat(0u);
v___x_123_ = lean_array_get_size(v_as_120_);
v___x_124_ = lean_nat_dec_lt(v___x_122_, v___x_123_);
if (v___x_124_ == 0)
{
return v___x_124_;
}
else
{
if (v___x_124_ == 0)
{
return v___x_124_;
}
else
{
size_t v___x_125_; size_t v___x_126_; uint8_t v___x_127_; 
v___x_125_ = ((size_t)0ULL);
v___x_126_ = lean_usize_of_nat(v___x_123_);
v___x_127_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Cli_parse_spec__1_spec__1(v_a_121_, v_as_120_, v___x_125_, v___x_126_);
return v___x_127_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1___boxed(lean_object* v_as_128_, lean_object* v_a_129_){
_start:
{
uint8_t v_res_130_; lean_object* v_r_131_; 
v_res_130_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(v_as_128_, v_a_129_);
lean_dec_ref(v_a_129_);
lean_dec_ref(v_as_128_);
v_r_131_ = lean_box(v_res_130_);
return v_r_131_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0(lean_object* v_head_135_, lean_object* v_as_136_, size_t v_sz_137_, size_t v_i_138_, lean_object* v_b_139_){
_start:
{
uint8_t v___x_140_; 
v___x_140_ = lean_usize_dec_lt(v_i_138_, v_sz_137_);
if (v___x_140_ == 0)
{
lean_inc_ref(v_b_139_);
return v_b_139_;
}
else
{
lean_object* v_a_141_; lean_object* v_name_142_; lean_object* v___x_143_; uint8_t v___x_144_; 
v_a_141_ = lean_array_uget_borrowed(v_as_136_, v_i_138_);
v_name_142_ = lean_ctor_get(v_a_141_, 0);
v___x_143_ = lean_box(0);
v___x_144_ = lean_string_dec_eq(v_name_142_, v_head_135_);
if (v___x_144_ == 0)
{
lean_object* v___x_145_; size_t v___x_146_; size_t v___x_147_; 
v___x_145_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___closed__0));
v___x_146_ = ((size_t)1ULL);
v___x_147_ = lean_usize_add(v_i_138_, v___x_146_);
v_i_138_ = v___x_147_;
v_b_139_ = v___x_145_;
goto _start;
}
else
{
lean_object* v___x_149_; lean_object* v___x_150_; lean_object* v___x_151_; 
lean_inc(v_a_141_);
v___x_149_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_149_, 0, v_a_141_);
v___x_150_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_150_, 0, v___x_149_);
v___x_151_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_151_, 0, v___x_150_);
lean_ctor_set(v___x_151_, 1, v___x_143_);
return v___x_151_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___boxed(lean_object* v_head_152_, lean_object* v_as_153_, lean_object* v_sz_154_, lean_object* v_i_155_, lean_object* v_b_156_){
_start:
{
size_t v_sz_boxed_157_; size_t v_i_boxed_158_; lean_object* v_res_159_; 
v_sz_boxed_157_ = lean_unbox_usize(v_sz_154_);
lean_dec(v_sz_154_);
v_i_boxed_158_ = lean_unbox_usize(v_i_155_);
lean_dec(v_i_155_);
v_res_159_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0(v_head_152_, v_as_153_, v_sz_boxed_157_, v_i_boxed_158_, v_b_156_);
lean_dec_ref(v_b_156_);
lean_dec_ref(v_as_153_);
lean_dec_ref(v_head_152_);
return v_res_159_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg(lean_object* v_command_171_, lean_object* v_a_172_){
_start:
{
lean_object* v_snd_173_; 
v_snd_173_ = lean_ctor_get(v_a_172_, 1);
lean_inc(v_snd_173_);
if (lean_obj_tag(v_snd_173_) == 1)
{
lean_object* v_fst_174_; lean_object* v___x_176_; uint8_t v_isShared_177_; uint8_t v_isSharedCheck_307_; 
v_fst_174_ = lean_ctor_get(v_a_172_, 0);
v_isSharedCheck_307_ = !lean_is_exclusive(v_a_172_);
if (v_isSharedCheck_307_ == 0)
{
lean_object* v_unused_308_; 
v_unused_308_ = lean_ctor_get(v_a_172_, 1);
lean_dec(v_unused_308_);
v___x_176_ = v_a_172_;
v_isShared_177_ = v_isSharedCheck_307_;
goto v_resetjp_175_;
}
else
{
lean_inc(v_fst_174_);
lean_dec(v_a_172_);
v___x_176_ = lean_box(0);
v_isShared_177_ = v_isSharedCheck_307_;
goto v_resetjp_175_;
}
v_resetjp_175_:
{
lean_object* v_head_178_; lean_object* v_tail_179_; lean_object* v___x_181_; uint8_t v_isShared_182_; uint8_t v_isSharedCheck_306_; 
v_head_178_ = lean_ctor_get(v_snd_173_, 0);
v_tail_179_ = lean_ctor_get(v_snd_173_, 1);
v_isSharedCheck_306_ = !lean_is_exclusive(v_snd_173_);
if (v_isSharedCheck_306_ == 0)
{
v___x_181_ = v_snd_173_;
v_isShared_182_ = v_isSharedCheck_306_;
goto v_resetjp_180_;
}
else
{
lean_inc(v_tail_179_);
lean_inc(v_head_178_);
lean_dec(v_snd_173_);
v___x_181_ = lean_box(0);
v_isShared_182_ = v_isSharedCheck_306_;
goto v_resetjp_180_;
}
v_resetjp_180_:
{
lean_object* v___y_184_; lean_object* v___y_185_; lean_object* v_name_197_; lean_object* v_options_198_; lean_object* v___x_206_; size_t v_sz_207_; size_t v___x_208_; lean_object* v___x_209_; lean_object* v_fst_210_; lean_object* v___x_212_; uint8_t v_isShared_213_; uint8_t v_isSharedCheck_304_; 
v_name_197_ = lean_ctor_get(v_command_171_, 0);
v_options_198_ = lean_ctor_get(v_command_171_, 2);
v___x_206_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0___closed__0));
v_sz_207_ = lean_array_size(v_options_198_);
v___x_208_ = ((size_t)0ULL);
v___x_209_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__0(v_head_178_, v_options_198_, v_sz_207_, v___x_208_, v___x_206_);
v_fst_210_ = lean_ctor_get(v___x_209_, 0);
v_isSharedCheck_304_ = !lean_is_exclusive(v___x_209_);
if (v_isSharedCheck_304_ == 0)
{
lean_object* v_unused_305_; 
v_unused_305_ = lean_ctor_get(v___x_209_, 1);
lean_dec(v_unused_305_);
v___x_212_ = v___x_209_;
v_isShared_213_ = v_isSharedCheck_304_;
goto v_resetjp_211_;
}
else
{
lean_inc(v_fst_210_);
lean_dec(v___x_209_);
v___x_212_ = lean_box(0);
v_isShared_213_ = v_isSharedCheck_304_;
goto v_resetjp_211_;
}
v___jp_183_:
{
lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_190_; 
v___x_186_ = lean_unsigned_to_nat(1u);
v___x_187_ = lean_mk_empty_array_with_capacity(v___x_186_);
v___x_188_ = lean_array_push(v___x_187_, v___y_185_);
if (v_isShared_177_ == 0)
{
lean_ctor_set(v___x_176_, 1, v___x_188_);
lean_ctor_set(v___x_176_, 0, v_head_178_);
v___x_190_ = v___x_176_;
goto v_reusejp_189_;
}
else
{
lean_object* v_reuseFailAlloc_196_; 
v_reuseFailAlloc_196_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_196_, 0, v_head_178_);
lean_ctor_set(v_reuseFailAlloc_196_, 1, v___x_188_);
v___x_190_ = v_reuseFailAlloc_196_;
goto v_reusejp_189_;
}
v_reusejp_189_:
{
lean_object* v___x_191_; lean_object* v___x_193_; 
v___x_191_ = lean_array_push(v_fst_174_, v___x_190_);
if (v_isShared_182_ == 0)
{
lean_ctor_set_tag(v___x_181_, 0);
lean_ctor_set(v___x_181_, 1, v___y_184_);
lean_ctor_set(v___x_181_, 0, v___x_191_);
v___x_193_ = v___x_181_;
goto v_reusejp_192_;
}
else
{
lean_object* v_reuseFailAlloc_195_; 
v_reuseFailAlloc_195_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_195_, 0, v___x_191_);
lean_ctor_set(v_reuseFailAlloc_195_, 1, v___y_184_);
v___x_193_ = v_reuseFailAlloc_195_;
goto v_reusejp_192_;
}
v_reusejp_192_:
{
v_a_172_ = v___x_193_;
goto _start;
}
}
}
v___jp_199_:
{
lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_203_; lean_object* v___x_204_; lean_object* v___x_205_; 
v___x_200_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__0));
v___x_201_ = lean_string_append(v___x_200_, v_head_178_);
lean_dec(v_head_178_);
v___x_202_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__1));
v___x_203_ = lean_string_append(v___x_201_, v___x_202_);
v___x_204_ = lean_string_append(v___x_203_, v_name_197_);
v___x_205_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_205_, 0, v___x_204_);
return v___x_205_;
}
v_resetjp_211_:
{
if (lean_obj_tag(v_fst_210_) == 0)
{
lean_del_object(v___x_212_);
lean_del_object(v___x_181_);
lean_dec(v_tail_179_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
goto v___jp_199_;
}
else
{
lean_object* v_val_214_; lean_object* v___x_216_; uint8_t v_isShared_217_; uint8_t v_isSharedCheck_303_; 
v_val_214_ = lean_ctor_get(v_fst_210_, 0);
v_isSharedCheck_303_ = !lean_is_exclusive(v_fst_210_);
if (v_isSharedCheck_303_ == 0)
{
v___x_216_ = v_fst_210_;
v_isShared_217_ = v_isSharedCheck_303_;
goto v_resetjp_215_;
}
else
{
lean_inc(v_val_214_);
lean_dec(v_fst_210_);
v___x_216_ = lean_box(0);
v_isShared_217_ = v_isSharedCheck_303_;
goto v_resetjp_215_;
}
v_resetjp_215_:
{
if (lean_obj_tag(v_val_214_) == 1)
{
lean_object* v_val_218_; lean_object* v___x_220_; uint8_t v_isShared_221_; uint8_t v_isSharedCheck_302_; 
v_val_218_ = lean_ctor_get(v_val_214_, 0);
v_isSharedCheck_302_ = !lean_is_exclusive(v_val_214_);
if (v_isSharedCheck_302_ == 0)
{
v___x_220_ = v_val_214_;
v_isShared_221_ = v_isSharedCheck_302_;
goto v_resetjp_219_;
}
else
{
lean_inc(v_val_218_);
lean_dec(v_val_214_);
v___x_220_ = lean_box(0);
v_isShared_221_ = v_isSharedCheck_302_;
goto v_resetjp_219_;
}
v_resetjp_219_:
{
lean_object* v___x_290_; lean_object* v___x_291_; uint8_t v___x_292_; 
v___x_290_ = lean_unsigned_to_nat(0u);
v___x_291_ = lean_array_get_size(v_fst_174_);
v___x_292_ = lean_nat_dec_lt(v___x_290_, v___x_291_);
if (v___x_292_ == 0)
{
lean_del_object(v___x_216_);
goto v___jp_222_;
}
else
{
if (v___x_292_ == 0)
{
lean_del_object(v___x_216_);
goto v___jp_222_;
}
else
{
size_t v___x_293_; uint8_t v___x_294_; 
v___x_293_ = lean_usize_of_nat(v___x_291_);
v___x_294_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(v_head_178_, v_fst_174_, v___x_208_, v___x_293_);
if (v___x_294_ == 0)
{
lean_del_object(v___x_216_);
goto v___jp_222_;
}
else
{
lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; lean_object* v___x_298_; lean_object* v___x_300_; 
lean_del_object(v___x_220_);
lean_dec(v_val_218_);
lean_del_object(v___x_212_);
lean_del_object(v___x_181_);
lean_dec(v_tail_179_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
v___x_295_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__9));
v___x_296_ = lean_string_append(v___x_295_, v_head_178_);
lean_dec(v_head_178_);
v___x_297_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4));
v___x_298_ = lean_string_append(v___x_296_, v___x_297_);
if (v_isShared_217_ == 0)
{
lean_ctor_set_tag(v___x_216_, 0);
lean_ctor_set(v___x_216_, 0, v___x_298_);
v___x_300_ = v___x_216_;
goto v_reusejp_299_;
}
else
{
lean_object* v_reuseFailAlloc_301_; 
v_reuseFailAlloc_301_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_301_, 0, v___x_298_);
v___x_300_ = v_reuseFailAlloc_301_;
goto v_reusejp_299_;
}
v_reusejp_299_:
{
return v___x_300_;
}
}
}
}
v___jp_222_:
{
uint8_t v_arity_223_; 
v_arity_223_ = lean_ctor_get_uint8(v_val_218_, sizeof(void*)*5);
switch(v_arity_223_)
{
case 0:
{
lean_object* v___x_224_; lean_object* v___x_226_; 
lean_del_object(v___x_220_);
lean_dec(v_val_218_);
lean_del_object(v___x_181_);
lean_del_object(v___x_176_);
v___x_224_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2));
if (v_isShared_213_ == 0)
{
lean_ctor_set(v___x_212_, 1, v___x_224_);
lean_ctor_set(v___x_212_, 0, v_head_178_);
v___x_226_ = v___x_212_;
goto v_reusejp_225_;
}
else
{
lean_object* v_reuseFailAlloc_230_; 
v_reuseFailAlloc_230_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_230_, 0, v_head_178_);
lean_ctor_set(v_reuseFailAlloc_230_, 1, v___x_224_);
v___x_226_ = v_reuseFailAlloc_230_;
goto v_reusejp_225_;
}
v_reusejp_225_:
{
lean_object* v___x_227_; lean_object* v___x_228_; 
v___x_227_ = lean_array_push(v_fst_174_, v___x_226_);
v___x_228_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_228_, 0, v___x_227_);
lean_ctor_set(v___x_228_, 1, v_tail_179_);
v_a_172_ = v___x_228_;
goto _start;
}
}
case 1:
{
lean_del_object(v___x_212_);
if (lean_obj_tag(v_tail_179_) == 1)
{
lean_object* v_choices_231_; lean_object* v_head_232_; lean_object* v_tail_233_; uint8_t v___x_234_; 
v_choices_231_ = lean_ctor_get(v_val_218_, 3);
lean_inc_ref(v_choices_231_);
lean_dec(v_val_218_);
v_head_232_ = lean_ctor_get(v_tail_179_, 0);
lean_inc(v_head_232_);
v_tail_233_ = lean_ctor_get(v_tail_179_, 1);
lean_inc(v_tail_233_);
lean_dec_ref_known(v_tail_179_, 2);
v___x_234_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Parse_0__Leanfran_Cli_isValue(v_head_232_);
if (v___x_234_ == 0)
{
lean_object* v___x_235_; lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_238_; lean_object* v___x_240_; 
lean_dec(v_tail_233_);
lean_dec(v_head_232_);
lean_dec_ref(v_choices_231_);
lean_del_object(v___x_181_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
v___x_235_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3));
v___x_236_ = lean_string_append(v___x_235_, v_head_178_);
lean_dec(v_head_178_);
v___x_237_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4));
v___x_238_ = lean_string_append(v___x_236_, v___x_237_);
if (v_isShared_221_ == 0)
{
lean_ctor_set_tag(v___x_220_, 0);
lean_ctor_set(v___x_220_, 0, v___x_238_);
v___x_240_ = v___x_220_;
goto v_reusejp_239_;
}
else
{
lean_object* v_reuseFailAlloc_241_; 
v_reuseFailAlloc_241_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_241_, 0, v___x_238_);
v___x_240_ = v_reuseFailAlloc_241_;
goto v_reusejp_239_;
}
v_reusejp_239_:
{
return v___x_240_;
}
}
else
{
lean_object* v___x_242_; lean_object* v___x_243_; uint8_t v___x_244_; 
v___x_242_ = lean_array_get_size(v_choices_231_);
v___x_243_ = lean_unsigned_to_nat(0u);
v___x_244_ = lean_nat_dec_eq(v___x_242_, v___x_243_);
if (v___x_244_ == 0)
{
uint8_t v___x_245_; 
v___x_245_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Cli_parse_spec__1(v_choices_231_, v_head_232_);
if (v___x_245_ == 0)
{
lean_object* v___x_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; lean_object* v___x_250_; lean_object* v___x_251_; lean_object* v___x_252_; lean_object* v___x_253_; lean_object* v___x_254_; lean_object* v___x_255_; lean_object* v___x_256_; lean_object* v___x_257_; lean_object* v___x_258_; lean_object* v___x_259_; lean_object* v___x_260_; lean_object* v___x_262_; 
lean_dec(v_tail_233_);
lean_del_object(v___x_181_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
v___x_246_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__5));
v___x_247_ = lean_string_append(v___x_246_, v_head_178_);
v___x_248_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6));
v___x_249_ = lean_string_append(v___x_247_, v___x_248_);
v___x_250_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__7));
v___x_251_ = lean_array_to_list(v_choices_231_);
v___x_252_ = l_String_intercalate(v___x_250_, v___x_251_);
v___x_253_ = lean_string_append(v___x_249_, v___x_252_);
lean_dec_ref(v___x_252_);
v___x_254_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__8));
v___x_255_ = lean_string_append(v___x_253_, v___x_254_);
v___x_256_ = lean_string_append(v___x_255_, v_head_178_);
lean_dec(v_head_178_);
v___x_257_ = lean_string_append(v___x_256_, v___x_248_);
v___x_258_ = lean_string_append(v___x_257_, v_head_232_);
lean_dec(v_head_232_);
v___x_259_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4));
v___x_260_ = lean_string_append(v___x_258_, v___x_259_);
if (v_isShared_221_ == 0)
{
lean_ctor_set_tag(v___x_220_, 0);
lean_ctor_set(v___x_220_, 0, v___x_260_);
v___x_262_ = v___x_220_;
goto v_reusejp_261_;
}
else
{
lean_object* v_reuseFailAlloc_263_; 
v_reuseFailAlloc_263_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_263_, 0, v___x_260_);
v___x_262_ = v_reuseFailAlloc_263_;
goto v_reusejp_261_;
}
v_reusejp_261_:
{
return v___x_262_;
}
}
else
{
lean_dec_ref(v_choices_231_);
lean_del_object(v___x_220_);
v___y_184_ = v_tail_233_;
v___y_185_ = v_head_232_;
goto v___jp_183_;
}
}
else
{
lean_dec_ref(v_choices_231_);
lean_del_object(v___x_220_);
v___y_184_ = v_tail_233_;
v___y_185_ = v_head_232_;
goto v___jp_183_;
}
}
}
else
{
lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_267_; lean_object* v___x_269_; 
lean_dec(v_val_218_);
lean_del_object(v___x_181_);
lean_dec(v_tail_179_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
v___x_264_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3));
v___x_265_ = lean_string_append(v___x_264_, v_head_178_);
lean_dec(v_head_178_);
v___x_266_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4));
v___x_267_ = lean_string_append(v___x_265_, v___x_266_);
if (v_isShared_221_ == 0)
{
lean_ctor_set_tag(v___x_220_, 0);
lean_ctor_set(v___x_220_, 0, v___x_267_);
v___x_269_ = v___x_220_;
goto v_reusejp_268_;
}
else
{
lean_object* v_reuseFailAlloc_270_; 
v_reuseFailAlloc_270_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_270_, 0, v___x_267_);
v___x_269_ = v_reuseFailAlloc_270_;
goto v_reusejp_268_;
}
v_reusejp_268_:
{
return v___x_269_;
}
}
}
default: 
{
lean_object* v___x_271_; lean_object* v___x_272_; uint8_t v___x_273_; 
lean_dec(v_val_218_);
lean_del_object(v___x_181_);
lean_del_object(v___x_176_);
v___x_271_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2));
lean_inc(v_tail_179_);
v___x_272_ = lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_takeWhileTR_go___at___00Leanfran_Cli_parse_spec__2(v_tail_179_, v_tail_179_, v___x_271_);
v___x_273_ = l_List_isEmpty___redArg(v___x_272_);
if (v___x_273_ == 0)
{
lean_object* v___x_274_; lean_object* v___x_276_; 
lean_del_object(v___x_220_);
lean_inc(v___x_272_);
v___x_274_ = lean_array_mk(v___x_272_);
if (v_isShared_213_ == 0)
{
lean_ctor_set(v___x_212_, 1, v___x_274_);
lean_ctor_set(v___x_212_, 0, v_head_178_);
v___x_276_ = v___x_212_;
goto v_reusejp_275_;
}
else
{
lean_object* v_reuseFailAlloc_282_; 
v_reuseFailAlloc_282_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_282_, 0, v_head_178_);
lean_ctor_set(v_reuseFailAlloc_282_, 1, v___x_274_);
v___x_276_ = v_reuseFailAlloc_282_;
goto v_reusejp_275_;
}
v_reusejp_275_:
{
lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; lean_object* v___x_280_; 
v___x_277_ = lean_array_push(v_fst_174_, v___x_276_);
v___x_278_ = l_List_lengthTR___redArg(v___x_272_);
lean_dec(v___x_272_);
v___x_279_ = l_List_drop___redArg(v___x_278_, v_tail_179_);
lean_dec(v_tail_179_);
v___x_280_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_280_, 0, v___x_277_);
lean_ctor_set(v___x_280_, 1, v___x_279_);
v_a_172_ = v___x_280_;
goto _start;
}
}
else
{
lean_object* v___x_283_; lean_object* v___x_284_; lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_288_; 
lean_dec(v___x_272_);
lean_del_object(v___x_212_);
lean_dec(v_tail_179_);
lean_dec(v_fst_174_);
v___x_283_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__3));
v___x_284_ = lean_string_append(v___x_283_, v_head_178_);
lean_dec(v_head_178_);
v___x_285_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__4));
v___x_286_ = lean_string_append(v___x_284_, v___x_285_);
if (v_isShared_221_ == 0)
{
lean_ctor_set_tag(v___x_220_, 0);
lean_ctor_set(v___x_220_, 0, v___x_286_);
v___x_288_ = v___x_220_;
goto v_reusejp_287_;
}
else
{
lean_object* v_reuseFailAlloc_289_; 
v_reuseFailAlloc_289_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_289_, 0, v___x_286_);
v___x_288_ = v_reuseFailAlloc_289_;
goto v_reusejp_287_;
}
v_reusejp_287_:
{
return v___x_288_;
}
}
}
}
}
}
}
else
{
lean_del_object(v___x_216_);
lean_dec(v_val_214_);
lean_del_object(v___x_212_);
lean_del_object(v___x_181_);
lean_dec(v_tail_179_);
lean_del_object(v___x_176_);
lean_dec(v_fst_174_);
goto v___jp_199_;
}
}
}
}
}
}
}
else
{
lean_object* v_fst_309_; lean_object* v___x_311_; uint8_t v_isShared_312_; uint8_t v_isSharedCheck_317_; 
v_fst_309_ = lean_ctor_get(v_a_172_, 0);
v_isSharedCheck_317_ = !lean_is_exclusive(v_a_172_);
if (v_isSharedCheck_317_ == 0)
{
lean_object* v_unused_318_; 
v_unused_318_ = lean_ctor_get(v_a_172_, 1);
lean_dec(v_unused_318_);
v___x_311_ = v_a_172_;
v_isShared_312_ = v_isSharedCheck_317_;
goto v_resetjp_310_;
}
else
{
lean_inc(v_fst_309_);
lean_dec(v_a_172_);
v___x_311_ = lean_box(0);
v_isShared_312_ = v_isSharedCheck_317_;
goto v_resetjp_310_;
}
v_resetjp_310_:
{
lean_object* v___x_314_; 
if (v_isShared_312_ == 0)
{
v___x_314_ = v___x_311_;
goto v_reusejp_313_;
}
else
{
lean_object* v_reuseFailAlloc_316_; 
v_reuseFailAlloc_316_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_316_, 0, v_fst_309_);
lean_ctor_set(v_reuseFailAlloc_316_, 1, v_snd_173_);
v___x_314_ = v_reuseFailAlloc_316_;
goto v_reusejp_313_;
}
v_reusejp_313_:
{
lean_object* v___x_315_; 
v___x_315_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_315_, 0, v___x_314_);
return v___x_315_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___boxed(lean_object* v_command_319_, lean_object* v_a_320_){
_start:
{
lean_object* v_res_321_; 
v_res_321_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg(v_command_319_, v_a_320_);
lean_dec_ref(v_command_319_);
return v_res_321_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse(lean_object* v_command_324_, lean_object* v_args_325_){
_start:
{
lean_object* v_values_326_; lean_object* v___x_327_; lean_object* v___x_328_; 
v_values_326_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_parse___closed__0));
v___x_327_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_327_, 0, v_values_326_);
lean_ctor_set(v___x_327_, 1, v_args_325_);
v___x_328_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg(v_command_324_, v___x_327_);
if (lean_obj_tag(v___x_328_) == 0)
{
lean_object* v_a_329_; lean_object* v___x_331_; uint8_t v_isShared_332_; uint8_t v_isSharedCheck_336_; 
v_a_329_ = lean_ctor_get(v___x_328_, 0);
v_isSharedCheck_336_ = !lean_is_exclusive(v___x_328_);
if (v_isSharedCheck_336_ == 0)
{
v___x_331_ = v___x_328_;
v_isShared_332_ = v_isSharedCheck_336_;
goto v_resetjp_330_;
}
else
{
lean_inc(v_a_329_);
lean_dec(v___x_328_);
v___x_331_ = lean_box(0);
v_isShared_332_ = v_isSharedCheck_336_;
goto v_resetjp_330_;
}
v_resetjp_330_:
{
lean_object* v___x_334_; 
if (v_isShared_332_ == 0)
{
v___x_334_ = v___x_331_;
goto v_reusejp_333_;
}
else
{
lean_object* v_reuseFailAlloc_335_; 
v_reuseFailAlloc_335_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_335_, 0, v_a_329_);
v___x_334_ = v_reuseFailAlloc_335_;
goto v_reusejp_333_;
}
v_reusejp_333_:
{
return v___x_334_;
}
}
}
else
{
lean_object* v_a_337_; lean_object* v_fst_338_; lean_object* v_options_339_; size_t v_sz_340_; size_t v___x_341_; lean_object* v___x_342_; 
v_a_337_ = lean_ctor_get(v___x_328_, 0);
lean_inc(v_a_337_);
lean_dec_ref_known(v___x_328_, 1);
v_fst_338_ = lean_ctor_get(v_a_337_, 0);
lean_inc(v_fst_338_);
lean_dec(v_a_337_);
v_options_339_ = lean_ctor_get(v_command_324_, 2);
v_sz_340_ = lean_array_size(v_options_339_);
v___x_341_ = ((size_t)0ULL);
v___x_342_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_parse_spec__5(v_options_339_, v_sz_340_, v___x_341_, v_fst_338_);
if (lean_obj_tag(v___x_342_) == 0)
{
lean_object* v_a_343_; lean_object* v___x_345_; uint8_t v_isShared_346_; uint8_t v_isSharedCheck_350_; 
v_a_343_ = lean_ctor_get(v___x_342_, 0);
v_isSharedCheck_350_ = !lean_is_exclusive(v___x_342_);
if (v_isSharedCheck_350_ == 0)
{
v___x_345_ = v___x_342_;
v_isShared_346_ = v_isSharedCheck_350_;
goto v_resetjp_344_;
}
else
{
lean_inc(v_a_343_);
lean_dec(v___x_342_);
v___x_345_ = lean_box(0);
v_isShared_346_ = v_isSharedCheck_350_;
goto v_resetjp_344_;
}
v_resetjp_344_:
{
lean_object* v___x_348_; 
if (v_isShared_346_ == 0)
{
v___x_348_ = v___x_345_;
goto v_reusejp_347_;
}
else
{
lean_object* v_reuseFailAlloc_349_; 
v_reuseFailAlloc_349_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_349_, 0, v_a_343_);
v___x_348_ = v_reuseFailAlloc_349_;
goto v_reusejp_347_;
}
v_reusejp_347_:
{
return v___x_348_;
}
}
}
else
{
lean_object* v_a_351_; lean_object* v___x_353_; uint8_t v_isShared_354_; uint8_t v_isSharedCheck_358_; 
v_a_351_ = lean_ctor_get(v___x_342_, 0);
v_isSharedCheck_358_ = !lean_is_exclusive(v___x_342_);
if (v_isSharedCheck_358_ == 0)
{
v___x_353_ = v___x_342_;
v_isShared_354_ = v_isSharedCheck_358_;
goto v_resetjp_352_;
}
else
{
lean_inc(v_a_351_);
lean_dec(v___x_342_);
v___x_353_ = lean_box(0);
v_isShared_354_ = v_isSharedCheck_358_;
goto v_resetjp_352_;
}
v_resetjp_352_:
{
lean_object* v___x_356_; 
if (v_isShared_354_ == 0)
{
v___x_356_ = v___x_353_;
goto v_reusejp_355_;
}
else
{
lean_object* v_reuseFailAlloc_357_; 
v_reuseFailAlloc_357_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_357_, 0, v_a_351_);
v___x_356_ = v_reuseFailAlloc_357_;
goto v_reusejp_355_;
}
v_reusejp_355_:
{
return v___x_356_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse___boxed(lean_object* v_command_359_, lean_object* v_args_360_){
_start:
{
lean_object* v_res_361_; 
v_res_361_ = lp_leanfran_x2dcpp_Leanfran_Cli_parse(v_command_359_, v_args_360_);
lean_dec_ref(v_command_359_);
return v_res_361_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4(lean_object* v_command_362_, lean_object* v_inst_363_, lean_object* v_a_364_){
_start:
{
lean_object* v___x_365_; 
v___x_365_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg(v_command_362_, v_a_364_);
return v___x_365_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___boxed(lean_object* v_command_366_, lean_object* v_inst_367_, lean_object* v_a_368_){
_start:
{
lean_object* v_res_369_; 
v_res_369_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4(v_command_366_, v_inst_367_, v_a_368_);
lean_dec_ref(v_command_366_);
return v_res_369_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0(lean_object* v_args_370_, lean_object* v_as_371_, size_t v_i_372_, size_t v_stop_373_, lean_object* v_b_374_){
_start:
{
lean_object* v___y_376_; uint8_t v___x_380_; 
v___x_380_ = lean_usize_dec_eq(v_i_372_, v_stop_373_);
if (v___x_380_ == 0)
{
lean_object* v___x_381_; lean_object* v_name_382_; lean_object* v___x_383_; lean_object* v___x_384_; lean_object* v___x_385_; lean_object* v___x_386_; lean_object* v___x_387_; lean_object* v___x_388_; lean_object* v___x_389_; uint8_t v___x_390_; 
v___x_381_ = lean_array_uget_borrowed(v_as_371_, v_i_372_);
v_name_382_ = lean_ctor_get(v___x_381_, 0);
v___x_383_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6));
v___x_384_ = lean_unsigned_to_nat(0u);
v___x_385_ = lean_box(0);
v___x_386_ = l_String_splitOnAux(v_name_382_, v___x_383_, v___x_384_, v___x_384_, v___x_384_, v___x_385_);
v___x_387_ = l_List_lengthTR___redArg(v___x_386_);
v___x_388_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__2));
lean_inc(v___x_387_);
lean_inc(v_args_370_);
v___x_389_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v_args_370_, v_args_370_, v___x_387_, v___x_388_);
v___x_390_ = l_List_beq___at___00Lean_Syntax_instBEqPreresolved_beq_spec__0(v___x_389_, v___x_386_);
lean_dec(v___x_386_);
lean_dec(v___x_389_);
if (v___x_390_ == 0)
{
lean_dec(v___x_387_);
v___y_376_ = v_b_374_;
goto v___jp_375_;
}
else
{
lean_object* v___x_391_; lean_object* v___x_392_; lean_object* v___x_393_; 
v___x_391_ = l_List_drop___redArg(v___x_387_, v_args_370_);
lean_inc(v___x_381_);
v___x_392_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_392_, 0, v___x_381_);
lean_ctor_set(v___x_392_, 1, v___x_391_);
v___x_393_ = lean_array_push(v_b_374_, v___x_392_);
v___y_376_ = v___x_393_;
goto v___jp_375_;
}
}
else
{
lean_dec(v_args_370_);
return v_b_374_;
}
v___jp_375_:
{
size_t v___x_377_; size_t v___x_378_; 
v___x_377_ = ((size_t)1ULL);
v___x_378_ = lean_usize_add(v_i_372_, v___x_377_);
v_i_372_ = v___x_378_;
v_b_374_ = v___y_376_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0___boxed(lean_object* v_args_394_, lean_object* v_as_395_, lean_object* v_i_396_, lean_object* v_stop_397_, lean_object* v_b_398_){
_start:
{
size_t v_i_boxed_399_; size_t v_stop_boxed_400_; lean_object* v_res_401_; 
v_i_boxed_399_ = lean_unbox_usize(v_i_396_);
lean_dec(v_i_396_);
v_stop_boxed_400_ = lean_unbox_usize(v_stop_397_);
lean_dec(v_stop_397_);
v_res_401_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0(v_args_394_, v_as_395_, v_i_boxed_399_, v_stop_boxed_400_, v_b_398_);
lean_dec_ref(v_as_395_);
return v_res_401_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0(lean_object* v_args_404_, lean_object* v_as_405_, lean_object* v_start_406_, lean_object* v_stop_407_){
_start:
{
lean_object* v___x_408_; uint8_t v___x_409_; 
v___x_408_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___closed__0));
v___x_409_ = lean_nat_dec_lt(v_start_406_, v_stop_407_);
if (v___x_409_ == 0)
{
lean_dec(v_args_404_);
return v___x_408_;
}
else
{
lean_object* v___x_410_; uint8_t v___x_411_; 
v___x_410_ = lean_array_get_size(v_as_405_);
v___x_411_ = lean_nat_dec_le(v_stop_407_, v___x_410_);
if (v___x_411_ == 0)
{
uint8_t v___x_412_; 
v___x_412_ = lean_nat_dec_lt(v_start_406_, v___x_410_);
if (v___x_412_ == 0)
{
lean_dec(v_args_404_);
return v___x_408_;
}
else
{
size_t v___x_413_; size_t v___x_414_; lean_object* v___x_415_; 
v___x_413_ = lean_usize_of_nat(v_start_406_);
v___x_414_ = lean_usize_of_nat(v___x_410_);
v___x_415_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0(v_args_404_, v_as_405_, v___x_413_, v___x_414_, v___x_408_);
return v___x_415_;
}
}
else
{
size_t v___x_416_; size_t v___x_417_; lean_object* v___x_418_; 
v___x_416_ = lean_usize_of_nat(v_start_406_);
v___x_417_ = lean_usize_of_nat(v_stop_407_);
v___x_418_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0_spec__0(v_args_404_, v_as_405_, v___x_416_, v___x_417_, v___x_408_);
return v___x_418_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0___boxed(lean_object* v_args_419_, lean_object* v_as_420_, lean_object* v_start_421_, lean_object* v_stop_422_){
_start:
{
lean_object* v_res_423_; 
v_res_423_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0(v_args_419_, v_as_420_, v_start_421_, v_stop_422_);
lean_dec(v_stop_422_);
lean_dec(v_start_421_);
lean_dec_ref(v_as_420_);
return v_res_423_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1(lean_object* v_as_424_, size_t v_i_425_, size_t v_stop_426_, lean_object* v_b_427_){
_start:
{
lean_object* v___y_429_; uint8_t v___x_433_; 
v___x_433_ = lean_usize_dec_eq(v_i_425_, v_stop_426_);
if (v___x_433_ == 0)
{
lean_object* v___x_434_; 
v___x_434_ = lean_array_uget_borrowed(v_as_424_, v_i_425_);
if (lean_obj_tag(v_b_427_) == 0)
{
lean_object* v___x_435_; 
lean_inc(v___x_434_);
v___x_435_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_435_, 0, v___x_434_);
v___y_429_ = v___x_435_;
goto v___jp_428_;
}
else
{
lean_object* v_val_436_; lean_object* v_fst_437_; lean_object* v_fst_438_; lean_object* v_name_439_; lean_object* v___x_440_; lean_object* v___x_441_; lean_object* v___x_442_; lean_object* v___x_443_; lean_object* v_name_444_; lean_object* v___x_445_; lean_object* v___x_446_; lean_object* v___x_447_; uint8_t v___x_448_; 
v_val_436_ = lean_ctor_get(v_b_427_, 0);
v_fst_437_ = lean_ctor_get(v___x_434_, 0);
v_fst_438_ = lean_ctor_get(v_val_436_, 0);
v_name_439_ = lean_ctor_get(v_fst_437_, 0);
v___x_440_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Cli_parse_spec__4___redArg___closed__6));
v___x_441_ = lean_unsigned_to_nat(0u);
v___x_442_ = lean_box(0);
v___x_443_ = l_String_splitOnAux(v_name_439_, v___x_440_, v___x_441_, v___x_441_, v___x_441_, v___x_442_);
v_name_444_ = lean_ctor_get(v_fst_438_, 0);
v___x_445_ = l_List_lengthTR___redArg(v___x_443_);
lean_dec(v___x_443_);
v___x_446_ = l_String_splitOnAux(v_name_444_, v___x_440_, v___x_441_, v___x_441_, v___x_441_, v___x_442_);
v___x_447_ = l_List_lengthTR___redArg(v___x_446_);
lean_dec(v___x_446_);
v___x_448_ = lean_nat_dec_le(v___x_445_, v___x_447_);
lean_dec(v___x_447_);
lean_dec(v___x_445_);
if (v___x_448_ == 0)
{
lean_object* v___x_450_; uint8_t v_isShared_451_; uint8_t v_isSharedCheck_455_; 
v_isSharedCheck_455_ = !lean_is_exclusive(v_b_427_);
if (v_isSharedCheck_455_ == 0)
{
lean_object* v_unused_456_; 
v_unused_456_ = lean_ctor_get(v_b_427_, 0);
lean_dec(v_unused_456_);
v___x_450_ = v_b_427_;
v_isShared_451_ = v_isSharedCheck_455_;
goto v_resetjp_449_;
}
else
{
lean_dec(v_b_427_);
v___x_450_ = lean_box(0);
v_isShared_451_ = v_isSharedCheck_455_;
goto v_resetjp_449_;
}
v_resetjp_449_:
{
lean_object* v___x_453_; 
lean_inc(v___x_434_);
if (v_isShared_451_ == 0)
{
lean_ctor_set(v___x_450_, 0, v___x_434_);
v___x_453_ = v___x_450_;
goto v_reusejp_452_;
}
else
{
lean_object* v_reuseFailAlloc_454_; 
v_reuseFailAlloc_454_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_454_, 0, v___x_434_);
v___x_453_ = v_reuseFailAlloc_454_;
goto v_reusejp_452_;
}
v_reusejp_452_:
{
v___y_429_ = v___x_453_;
goto v___jp_428_;
}
}
}
else
{
v___y_429_ = v_b_427_;
goto v___jp_428_;
}
}
}
else
{
return v_b_427_;
}
v___jp_428_:
{
size_t v___x_430_; size_t v___x_431_; 
v___x_430_ = ((size_t)1ULL);
v___x_431_ = lean_usize_add(v_i_425_, v___x_430_);
v_i_425_ = v___x_431_;
v_b_427_ = v___y_429_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1___boxed(lean_object* v_as_457_, lean_object* v_i_458_, lean_object* v_stop_459_, lean_object* v_b_460_){
_start:
{
size_t v_i_boxed_461_; size_t v_stop_boxed_462_; lean_object* v_res_463_; 
v_i_boxed_461_ = lean_unbox_usize(v_i_458_);
lean_dec(v_i_458_);
v_stop_boxed_462_ = lean_unbox_usize(v_stop_459_);
lean_dec(v_stop_459_);
v_res_463_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1(v_as_457_, v_i_boxed_461_, v_stop_boxed_462_, v_b_460_);
lean_dec_ref(v_as_457_);
return v_res_463_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f(lean_object* v_commands_464_, lean_object* v_args_465_){
_start:
{
lean_object* v___x_466_; lean_object* v___x_467_; lean_object* v_found_468_; lean_object* v___x_469_; lean_object* v___x_470_; uint8_t v___x_471_; 
v___x_466_ = lean_unsigned_to_nat(0u);
v___x_467_ = lean_array_get_size(v_commands_464_);
v_found_468_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Cli_find_x3f_spec__0(v_args_465_, v_commands_464_, v___x_466_, v___x_467_);
v___x_469_ = lean_box(0);
v___x_470_ = lean_array_get_size(v_found_468_);
v___x_471_ = lean_nat_dec_lt(v___x_466_, v___x_470_);
if (v___x_471_ == 0)
{
lean_dec_ref(v_found_468_);
return v___x_469_;
}
else
{
uint8_t v___x_472_; 
v___x_472_ = lean_nat_dec_le(v___x_470_, v___x_470_);
if (v___x_472_ == 0)
{
if (v___x_471_ == 0)
{
lean_dec_ref(v_found_468_);
return v___x_469_;
}
else
{
size_t v___x_473_; size_t v___x_474_; lean_object* v___x_475_; 
v___x_473_ = ((size_t)0ULL);
v___x_474_ = lean_usize_of_nat(v___x_470_);
v___x_475_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1(v_found_468_, v___x_473_, v___x_474_, v___x_469_);
lean_dec_ref(v_found_468_);
return v___x_475_;
}
}
else
{
size_t v___x_476_; size_t v___x_477_; lean_object* v___x_478_; 
v___x_476_ = ((size_t)0ULL);
v___x_477_ = lean_usize_of_nat(v___x_470_);
v___x_478_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Cli_find_x3f_spec__1(v_found_468_, v___x_476_, v___x_477_, v___x_469_);
lean_dec_ref(v_found_468_);
return v___x_478_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f___boxed(lean_object* v_commands_479_, lean_object* v_args_480_){
_start:
{
lean_object* v_res_481_; 
v_res_481_ = lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f(v_commands_479_, v_args_480_);
lean_dec_ref(v_commands_479_);
return v_res_481_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Parse(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
