// Lean compiler output
// Module: Leanfran.Header
// Imports: public import Init public meta import Init public import Lean.Data.Json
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
lean_object* l_String_dropPrefix_x3f___at___00__private_Lean_Data_Name_0__Lean_Name_isInternalDetail_matchPrefix_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_pos_x21(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
uint32_t lean_string_utf8_get_fast(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lean_string_utf8_next_fast(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_String_quote(lean_object*);
lean_object* l_Repr_addAppParen(lean_object*, lean_object*);
lean_object* lean_nat_to_int(lean_object*);
lean_object* lean_string_length(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_instBEqHeader___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instBEqHeader___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instBEqHeader___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_instBEqHeader = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instBEqHeader___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "none"};
static const lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "some "};
static const lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "{ "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lang"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " := "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 5}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__6_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "generator"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__10_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__11_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "module\?"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__13_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__14_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " }"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__16_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__19_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 3}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__16_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__20_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_instReprHeader___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instReprHeader___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 35, .m_capacity = 35, .m_length = 34, .m_data = "Code generated by leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = ". DO NOT EDIT."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Header_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " (generator "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Header_text___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Header_text___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ")"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Header_text___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = " from "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "// "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "# "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "/* "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = " */"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = ";; "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "-- "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__9_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__10_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__11_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__12_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__12_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__13_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__14_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__15_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments___closed__15_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_parseText(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_ofLine_x3f(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "<\?php"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object* v_x_1_, lean_object* v_x_2_){
_start:
{
if (lean_obj_tag(v_x_1_) == 0)
{
if (lean_obj_tag(v_x_2_) == 0)
{
uint8_t v___x_3_; 
v___x_3_ = 1;
return v___x_3_;
}
else
{
uint8_t v___x_4_; 
v___x_4_ = 0;
return v___x_4_;
}
}
else
{
if (lean_obj_tag(v_x_2_) == 0)
{
uint8_t v___x_5_; 
v___x_5_ = 0;
return v___x_5_;
}
else
{
lean_object* v_val_6_; lean_object* v_val_7_; uint8_t v___x_8_; 
v_val_6_ = lean_ctor_get(v_x_1_, 0);
v_val_7_ = lean_ctor_get(v_x_2_, 0);
v___x_8_ = lean_string_dec_eq(v_val_6_, v_val_7_);
return v___x_8_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0___boxed(lean_object* v_x_9_, lean_object* v_x_10_){
_start:
{
uint8_t v_res_11_; lean_object* v_r_12_; 
v_res_11_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v_x_9_, v_x_10_);
lean_dec(v_x_10_);
lean_dec(v_x_9_);
v_r_12_ = lean_box(v_res_11_);
return v_r_12_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq(lean_object* v_x_13_, lean_object* v_x_14_){
_start:
{
lean_object* v_lang_15_; lean_object* v_generator_16_; lean_object* v_module_x3f_17_; lean_object* v_lang_18_; lean_object* v_generator_19_; lean_object* v_module_x3f_20_; uint8_t v___x_21_; 
v_lang_15_ = lean_ctor_get(v_x_13_, 0);
v_generator_16_ = lean_ctor_get(v_x_13_, 1);
v_module_x3f_17_ = lean_ctor_get(v_x_13_, 2);
v_lang_18_ = lean_ctor_get(v_x_14_, 0);
v_generator_19_ = lean_ctor_get(v_x_14_, 1);
v_module_x3f_20_ = lean_ctor_get(v_x_14_, 2);
v___x_21_ = lean_string_dec_eq(v_lang_15_, v_lang_18_);
if (v___x_21_ == 0)
{
return v___x_21_;
}
else
{
uint8_t v___x_22_; 
v___x_22_ = lean_string_dec_eq(v_generator_16_, v_generator_19_);
if (v___x_22_ == 0)
{
return v___x_22_;
}
else
{
uint8_t v___x_23_; 
v___x_23_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v_module_x3f_17_, v_module_x3f_20_);
return v___x_23_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq___boxed(lean_object* v_x_24_, lean_object* v_x_25_){
_start:
{
uint8_t v_res_26_; lean_object* v_r_27_; 
v_res_26_ = lp_leanfran_x2dcpp_Leanfran_instBEqHeader_beq(v_x_24_, v_x_25_);
lean_dec_ref(v_x_25_);
lean_dec_ref(v_x_24_);
v_r_27_ = lean_box(v_res_26_);
return v_r_27_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0(lean_object* v_x_36_, lean_object* v_x_37_){
_start:
{
if (lean_obj_tag(v_x_36_) == 0)
{
lean_object* v___x_38_; 
v___x_38_ = ((lean_object*)(lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__1));
return v___x_38_;
}
else
{
lean_object* v_val_39_; lean_object* v___x_41_; uint8_t v_isShared_42_; uint8_t v_isSharedCheck_50_; 
v_val_39_ = lean_ctor_get(v_x_36_, 0);
v_isSharedCheck_50_ = !lean_is_exclusive(v_x_36_);
if (v_isSharedCheck_50_ == 0)
{
v___x_41_ = v_x_36_;
v_isShared_42_ = v_isSharedCheck_50_;
goto v_resetjp_40_;
}
else
{
lean_inc(v_val_39_);
lean_dec(v_x_36_);
v___x_41_ = lean_box(0);
v_isShared_42_ = v_isSharedCheck_50_;
goto v_resetjp_40_;
}
v_resetjp_40_:
{
lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_46_; 
v___x_43_ = ((lean_object*)(lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___closed__3));
v___x_44_ = l_String_quote(v_val_39_);
if (v_isShared_42_ == 0)
{
lean_ctor_set_tag(v___x_41_, 3);
lean_ctor_set(v___x_41_, 0, v___x_44_);
v___x_46_ = v___x_41_;
goto v_reusejp_45_;
}
else
{
lean_object* v_reuseFailAlloc_49_; 
v_reuseFailAlloc_49_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_49_, 0, v___x_44_);
v___x_46_ = v_reuseFailAlloc_49_;
goto v_reusejp_45_;
}
v_reusejp_45_:
{
lean_object* v___x_47_; lean_object* v___x_48_; 
v___x_47_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_47_, 0, v___x_43_);
lean_ctor_set(v___x_47_, 1, v___x_46_);
v___x_48_ = l_Repr_addAppParen(v___x_47_, v_x_37_);
return v___x_48_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0___boxed(lean_object* v_x_51_, lean_object* v_x_52_){
_start:
{
lean_object* v_res_53_; 
v_res_53_ = lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0(v_x_51_, v_x_52_);
lean_dec(v_x_52_);
return v_res_53_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7(void){
_start:
{
lean_object* v___x_67_; lean_object* v___x_68_; 
v___x_67_ = lean_unsigned_to_nat(8u);
v___x_68_ = lean_nat_to_int(v___x_67_);
return v___x_68_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12(void){
_start:
{
lean_object* v___x_75_; lean_object* v___x_76_; 
v___x_75_ = lean_unsigned_to_nat(13u);
v___x_76_ = lean_nat_to_int(v___x_75_);
return v___x_76_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15(void){
_start:
{
lean_object* v___x_80_; lean_object* v___x_81_; 
v___x_80_ = lean_unsigned_to_nat(11u);
v___x_81_ = lean_nat_to_int(v___x_80_);
return v___x_81_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17(void){
_start:
{
lean_object* v___x_83_; lean_object* v___x_84_; 
v___x_83_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__0));
v___x_84_ = lean_string_length(v___x_83_);
return v___x_84_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18(void){
_start:
{
lean_object* v___x_85_; lean_object* v___x_86_; 
v___x_85_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17, &lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17_once, _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__17);
v___x_86_ = lean_nat_to_int(v___x_85_);
return v___x_86_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg(lean_object* v_x_91_){
_start:
{
lean_object* v_lang_92_; lean_object* v_generator_93_; lean_object* v_module_x3f_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_100_; uint8_t v___x_101_; lean_object* v___x_102_; lean_object* v___x_103_; lean_object* v___x_104_; lean_object* v___x_105_; lean_object* v___x_106_; lean_object* v___x_107_; lean_object* v___x_108_; lean_object* v___x_109_; lean_object* v___x_110_; lean_object* v___x_111_; lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; lean_object* v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; lean_object* v___x_122_; lean_object* v___x_123_; lean_object* v___x_124_; lean_object* v___x_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; lean_object* v___x_134_; 
v_lang_92_ = lean_ctor_get(v_x_91_, 0);
lean_inc_ref(v_lang_92_);
v_generator_93_ = lean_ctor_get(v_x_91_, 1);
lean_inc_ref(v_generator_93_);
v_module_x3f_94_ = lean_ctor_get(v_x_91_, 2);
lean_inc(v_module_x3f_94_);
lean_dec_ref(v_x_91_);
v___x_95_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__5));
v___x_96_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__6));
v___x_97_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7, &lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__7);
v___x_98_ = l_String_quote(v_lang_92_);
v___x_99_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_99_, 0, v___x_98_);
v___x_100_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_100_, 0, v___x_97_);
lean_ctor_set(v___x_100_, 1, v___x_99_);
v___x_101_ = 0;
v___x_102_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_102_, 0, v___x_100_);
lean_ctor_set_uint8(v___x_102_, sizeof(void*)*1, v___x_101_);
v___x_103_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_103_, 0, v___x_96_);
lean_ctor_set(v___x_103_, 1, v___x_102_);
v___x_104_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__9));
v___x_105_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_105_, 0, v___x_103_);
lean_ctor_set(v___x_105_, 1, v___x_104_);
v___x_106_ = lean_box(1);
v___x_107_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_107_, 0, v___x_105_);
lean_ctor_set(v___x_107_, 1, v___x_106_);
v___x_108_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__11));
v___x_109_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_109_, 0, v___x_107_);
lean_ctor_set(v___x_109_, 1, v___x_108_);
v___x_110_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_110_, 0, v___x_109_);
lean_ctor_set(v___x_110_, 1, v___x_95_);
v___x_111_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12, &lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12_once, _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__12);
v___x_112_ = l_String_quote(v_generator_93_);
v___x_113_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_113_, 0, v___x_112_);
v___x_114_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_114_, 0, v___x_111_);
lean_ctor_set(v___x_114_, 1, v___x_113_);
v___x_115_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_115_, 0, v___x_114_);
lean_ctor_set_uint8(v___x_115_, sizeof(void*)*1, v___x_101_);
v___x_116_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_116_, 0, v___x_110_);
lean_ctor_set(v___x_116_, 1, v___x_115_);
v___x_117_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_117_, 0, v___x_116_);
lean_ctor_set(v___x_117_, 1, v___x_104_);
v___x_118_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_118_, 0, v___x_117_);
lean_ctor_set(v___x_118_, 1, v___x_106_);
v___x_119_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__14));
v___x_120_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_120_, 0, v___x_118_);
lean_ctor_set(v___x_120_, 1, v___x_119_);
v___x_121_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_121_, 0, v___x_120_);
lean_ctor_set(v___x_121_, 1, v___x_95_);
v___x_122_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15, &lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15_once, _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__15);
v___x_123_ = lean_unsigned_to_nat(0u);
v___x_124_ = lp_leanfran_x2dcpp_Option_repr___at___00Leanfran_instReprHeader_repr_spec__0(v_module_x3f_94_, v___x_123_);
v___x_125_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_125_, 0, v___x_122_);
lean_ctor_set(v___x_125_, 1, v___x_124_);
v___x_126_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_126_, 0, v___x_125_);
lean_ctor_set_uint8(v___x_126_, sizeof(void*)*1, v___x_101_);
v___x_127_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_127_, 0, v___x_121_);
lean_ctor_set(v___x_127_, 1, v___x_126_);
v___x_128_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18, &lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18_once, _init_lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__18);
v___x_129_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__19));
v___x_130_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_130_, 0, v___x_129_);
lean_ctor_set(v___x_130_, 1, v___x_127_);
v___x_131_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg___closed__20));
v___x_132_ = lean_alloc_ctor(5, 2, 0);
lean_ctor_set(v___x_132_, 0, v___x_130_);
lean_ctor_set(v___x_132_, 1, v___x_131_);
v___x_133_ = lean_alloc_ctor(4, 2, 0);
lean_ctor_set(v___x_133_, 0, v___x_128_);
lean_ctor_set(v___x_133_, 1, v___x_132_);
v___x_134_ = lean_alloc_ctor(6, 1, 1);
lean_ctor_set(v___x_134_, 0, v___x_133_);
lean_ctor_set_uint8(v___x_134_, sizeof(void*)*1, v___x_101_);
return v___x_134_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr(lean_object* v_x_135_, lean_object* v_prec_136_){
_start:
{
lean_object* v___x_137_; 
v___x_137_ = lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___redArg(v_x_135_);
return v___x_137_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr___boxed(lean_object* v_x_138_, lean_object* v_prec_139_){
_start:
{
lean_object* v_res_140_; 
v_res_140_ = lp_leanfran_x2dcpp_Leanfran_instReprHeader_repr(v_x_138_, v_prec_139_);
lean_dec(v_prec_139_);
return v_res_140_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text(lean_object* v_header_156_){
_start:
{
lean_object* v_lang_157_; lean_object* v_generator_158_; lean_object* v_module_x3f_159_; lean_object* v___y_161_; 
v_lang_157_ = lean_ctor_get(v_header_156_, 0);
v_generator_158_ = lean_ctor_get(v_header_156_, 1);
v_module_x3f_159_ = lean_ctor_get(v_header_156_, 2);
if (lean_obj_tag(v_module_x3f_159_) == 0)
{
lean_object* v___x_172_; 
v___x_172_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_instInhabitedHeader_default___closed__0));
v___y_161_ = v___x_172_;
goto v___jp_160_;
}
else
{
lean_object* v_val_173_; lean_object* v___x_174_; lean_object* v___x_175_; 
v_val_173_ = lean_ctor_get(v_module_x3f_159_, 0);
v___x_174_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2));
v___x_175_ = lean_string_append(v___x_174_, v_val_173_);
v___y_161_ = v___x_175_;
goto v___jp_160_;
}
v___jp_160_:
{
lean_object* v___x_162_; lean_object* v___x_163_; lean_object* v___x_164_; lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; lean_object* v___x_170_; lean_object* v___x_171_; 
v___x_162_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0));
v___x_163_ = lean_string_append(v___x_162_, v_lang_157_);
v___x_164_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__0));
v___x_165_ = lean_string_append(v___x_163_, v___x_164_);
v___x_166_ = lean_string_append(v___x_165_, v_generator_158_);
v___x_167_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__1));
v___x_168_ = lean_string_append(v___x_166_, v___x_167_);
v___x_169_ = lean_string_append(v___x_168_, v___y_161_);
lean_dec_ref(v___y_161_);
v___x_170_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0));
v___x_171_ = lean_string_append(v___x_169_, v___x_170_);
return v___x_171_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_text___boxed(lean_object* v_header_176_){
_start:
{
lean_object* v_res_177_; 
v_res_177_ = lp_leanfran_x2dcpp_Leanfran_Header_text(v_header_176_);
lean_dec_ref(v_header_176_);
return v_res_177_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0(void){
_start:
{
lean_object* v___x_215_; lean_object* v___x_216_; 
v___x_215_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2));
v___x_216_ = lean_string_utf8_byte_size(v___x_215_);
return v___x_216_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg(lean_object* v_s_217_){
_start:
{
lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; uint8_t v___x_221_; 
v___x_218_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__2));
v___x_219_ = lean_string_utf8_byte_size(v_s_217_);
v___x_220_ = lean_obj_once(&lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0, &lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg___closed__0);
v___x_221_ = lean_nat_dec_le(v___x_220_, v___x_219_);
if (v___x_221_ == 0)
{
lean_object* v___x_222_; 
lean_dec_ref(v_s_217_);
v___x_222_ = lean_box(0);
return v___x_222_;
}
else
{
lean_object* v___x_223_; uint8_t v___x_224_; 
v___x_223_ = lean_unsigned_to_nat(0u);
v___x_224_ = lean_string_memcmp(v_s_217_, v___x_218_, v___x_223_, v___x_223_, v___x_220_);
if (v___x_224_ == 0)
{
lean_object* v___x_225_; 
lean_dec_ref(v_s_217_);
v___x_225_ = lean_box(0);
return v___x_225_;
}
else
{
lean_object* v___x_226_; lean_object* v___x_227_; lean_object* v___x_228_; lean_object* v___x_229_; 
lean_inc_ref(v_s_217_);
v___x_226_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_226_, 0, v_s_217_);
lean_ctor_set(v___x_226_, 1, v___x_223_);
lean_ctor_set(v___x_226_, 2, v___x_219_);
v___x_227_ = l_String_Slice_pos_x21(v___x_226_, v___x_220_);
lean_dec_ref_known(v___x_226_, 3);
v___x_228_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_228_, 0, v_s_217_);
lean_ctor_set(v___x_228_, 1, v___x_227_);
lean_ctor_set(v___x_228_, 2, v___x_219_);
v___x_229_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_229_, 0, v___x_228_);
return v___x_229_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1(lean_object* v_s_230_, lean_object* v_pat_231_){
_start:
{
lean_object* v___x_232_; 
v___x_232_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg(v_s_230_);
return v___x_232_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___boxed(lean_object* v_s_233_, lean_object* v_pat_234_){
_start:
{
lean_object* v_res_235_; 
v_res_235_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1(v_s_233_, v_pat_234_);
lean_dec_ref(v_pat_234_);
return v_res_235_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0(void){
_start:
{
lean_object* v___x_236_; lean_object* v___x_237_; 
v___x_236_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0));
v___x_237_ = lean_string_utf8_byte_size(v___x_236_);
return v___x_237_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg(lean_object* v_s_238_){
_start:
{
lean_object* v___x_239_; lean_object* v___x_240_; lean_object* v___x_241_; uint8_t v___x_242_; 
v___x_239_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_start___closed__0));
v___x_240_ = lean_string_utf8_byte_size(v_s_238_);
v___x_241_ = lean_obj_once(&lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0, &lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg___closed__0);
v___x_242_ = lean_nat_dec_le(v___x_241_, v___x_240_);
if (v___x_242_ == 0)
{
lean_object* v___x_243_; 
lean_dec_ref(v_s_238_);
v___x_243_ = lean_box(0);
return v___x_243_;
}
else
{
lean_object* v___x_244_; uint8_t v___x_245_; 
v___x_244_ = lean_unsigned_to_nat(0u);
v___x_245_ = lean_string_memcmp(v_s_238_, v___x_239_, v___x_244_, v___x_244_, v___x_241_);
if (v___x_245_ == 0)
{
lean_object* v___x_246_; 
lean_dec_ref(v_s_238_);
v___x_246_ = lean_box(0);
return v___x_246_;
}
else
{
lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; lean_object* v___x_250_; 
lean_inc_ref(v_s_238_);
v___x_247_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_247_, 0, v_s_238_);
lean_ctor_set(v___x_247_, 1, v___x_244_);
lean_ctor_set(v___x_247_, 2, v___x_240_);
v___x_248_ = l_String_Slice_pos_x21(v___x_247_, v___x_241_);
lean_dec_ref_known(v___x_247_, 3);
v___x_249_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_249_, 0, v_s_238_);
lean_ctor_set(v___x_249_, 1, v___x_248_);
lean_ctor_set(v___x_249_, 2, v___x_240_);
v___x_250_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_250_, 0, v___x_249_);
return v___x_250_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2(lean_object* v_s_251_, lean_object* v_pat_252_){
_start:
{
lean_object* v___x_253_; 
v___x_253_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg(v_s_251_);
return v___x_253_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___boxed(lean_object* v_s_254_, lean_object* v_pat_255_){
_start:
{
lean_object* v_res_256_; 
v_res_256_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2(v_s_254_, v_pat_255_);
lean_dec_ref(v_pat_255_);
return v_res_256_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0(void){
_start:
{
lean_object* v___x_257_; lean_object* v___x_258_; 
v___x_257_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0));
v___x_258_ = lean_string_utf8_byte_size(v___x_257_);
return v___x_258_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg(lean_object* v_s_259_){
_start:
{
lean_object* v___x_260_; lean_object* v___x_261_; lean_object* v___x_262_; uint8_t v___x_263_; 
v___x_260_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_stop___closed__0));
v___x_261_ = lean_string_utf8_byte_size(v_s_259_);
v___x_262_ = lean_obj_once(&lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg___closed__0);
v___x_263_ = lean_nat_dec_le(v___x_262_, v___x_261_);
if (v___x_263_ == 0)
{
lean_object* v___x_264_; 
lean_dec_ref(v_s_259_);
v___x_264_ = lean_box(0);
return v___x_264_;
}
else
{
lean_object* v___x_265_; lean_object* v___x_266_; uint8_t v___x_267_; 
v___x_265_ = lean_unsigned_to_nat(0u);
v___x_266_ = lean_nat_sub(v___x_261_, v___x_262_);
v___x_267_ = lean_string_memcmp(v_s_259_, v___x_260_, v___x_266_, v___x_265_, v___x_262_);
if (v___x_267_ == 0)
{
lean_object* v___x_268_; 
lean_dec(v___x_266_);
lean_dec_ref(v_s_259_);
v___x_268_ = lean_box(0);
return v___x_268_;
}
else
{
lean_object* v___x_269_; lean_object* v___x_270_; lean_object* v___x_271_; lean_object* v___x_272_; 
lean_inc_ref(v_s_259_);
v___x_269_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_269_, 0, v_s_259_);
lean_ctor_set(v___x_269_, 1, v___x_265_);
lean_ctor_set(v___x_269_, 2, v___x_261_);
v___x_270_ = l_String_Slice_pos_x21(v___x_269_, v___x_266_);
lean_dec(v___x_266_);
lean_dec_ref_known(v___x_269_, 3);
v___x_271_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_271_, 0, v_s_259_);
lean_ctor_set(v___x_271_, 1, v___x_265_);
lean_ctor_set(v___x_271_, 2, v___x_270_);
v___x_272_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_272_, 0, v___x_271_);
return v___x_272_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3(lean_object* v_s_273_, lean_object* v_pat_274_){
_start:
{
lean_object* v___x_275_; 
v___x_275_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg(v_s_273_);
return v___x_275_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___boxed(lean_object* v_s_276_, lean_object* v_pat_277_){
_start:
{
lean_object* v_res_278_; 
v_res_278_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3(v_s_276_, v_pat_277_);
lean_dec_ref(v_pat_277_);
return v_res_278_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg(lean_object* v_s_279_, lean_object* v_a_280_, uint8_t v_b_281_){
_start:
{
lean_object* v_str_282_; lean_object* v_startInclusive_283_; lean_object* v_endExclusive_284_; lean_object* v___x_285_; uint8_t v_decide_286_; 
v_str_282_ = lean_ctor_get(v_s_279_, 0);
v_startInclusive_283_ = lean_ctor_get(v_s_279_, 1);
v_endExclusive_284_ = lean_ctor_get(v_s_279_, 2);
v___x_285_ = lean_nat_sub(v_endExclusive_284_, v_startInclusive_283_);
v_decide_286_ = lean_nat_dec_eq(v_a_280_, v___x_285_);
lean_dec(v___x_285_);
if (v_decide_286_ == 0)
{
lean_object* v___x_287_; uint32_t v___x_288_; uint32_t v___x_289_; uint8_t v___x_290_; 
v___x_287_ = lean_nat_add(v_startInclusive_283_, v_a_280_);
lean_dec(v_a_280_);
v___x_288_ = lean_string_utf8_get_fast(v_str_282_, v___x_287_);
v___x_289_ = 32;
v___x_290_ = lean_uint32_dec_eq(v___x_288_, v___x_289_);
if (v___x_290_ == 0)
{
lean_object* v___x_291_; lean_object* v___x_292_; 
v___x_291_ = lean_string_utf8_next_fast(v_str_282_, v___x_287_);
lean_dec(v___x_287_);
v___x_292_ = lean_nat_sub(v___x_291_, v_startInclusive_283_);
v_a_280_ = v___x_292_;
v_b_281_ = v___x_290_;
goto _start;
}
else
{
lean_dec(v___x_287_);
return v___x_290_;
}
}
else
{
lean_dec(v_a_280_);
return v_b_281_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg___boxed(lean_object* v_s_294_, lean_object* v_a_295_, lean_object* v_b_296_){
_start:
{
uint8_t v_b_boxed_297_; uint8_t v_res_298_; lean_object* v_r_299_; 
v_b_boxed_297_ = lean_unbox(v_b_296_);
v_res_298_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg(v_s_294_, v_a_295_, v_b_boxed_297_);
lean_dec_ref(v_s_294_);
v_r_299_ = lean_box(v_res_298_);
return v_r_299_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0(lean_object* v_s_300_){
_start:
{
lean_object* v_searcher_301_; uint8_t v___x_302_; uint8_t v___x_303_; 
v_searcher_301_ = lean_unsigned_to_nat(0u);
v___x_302_ = 0;
v___x_303_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg(v_s_300_, v_searcher_301_, v___x_302_);
return v___x_303_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0___boxed(lean_object* v_s_304_){
_start:
{
uint8_t v_res_305_; lean_object* v_r_306_; 
v_res_305_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0(v_s_304_);
lean_dec_ref(v_s_304_);
v_r_306_ = lean_box(v_res_305_);
return v_r_306_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_parseText(lean_object* v_text_307_){
_start:
{
lean_object* v___x_308_; 
v___x_308_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__2___redArg(v_text_307_);
if (lean_obj_tag(v___x_308_) == 0)
{
lean_object* v___x_309_; 
v___x_309_ = lean_box(0);
return v___x_309_;
}
else
{
lean_object* v_val_310_; lean_object* v___x_311_; lean_object* v___x_312_; 
v_val_310_ = lean_ctor_get(v___x_308_, 0);
lean_inc(v_val_310_);
lean_dec_ref_known(v___x_308_, 1);
v___x_311_ = l_String_Slice_toString(v_val_310_);
lean_dec(v_val_310_);
v___x_312_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__3___redArg(v___x_311_);
if (lean_obj_tag(v___x_312_) == 0)
{
lean_object* v___x_313_; 
v___x_313_ = lean_box(0);
return v___x_313_;
}
else
{
lean_object* v_val_314_; lean_object* v___x_316_; uint8_t v_isShared_317_; uint8_t v_isSharedCheck_378_; 
v_val_314_ = lean_ctor_get(v___x_312_, 0);
v_isSharedCheck_378_ = !lean_is_exclusive(v___x_312_);
if (v_isSharedCheck_378_ == 0)
{
v___x_316_ = v___x_312_;
v_isShared_317_ = v_isSharedCheck_378_;
goto v_resetjp_315_;
}
else
{
lean_inc(v_val_314_);
lean_dec(v___x_312_);
v___x_316_ = lean_box(0);
v_isShared_317_ = v_isSharedCheck_378_;
goto v_resetjp_315_;
}
v_resetjp_315_:
{
lean_object* v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; lean_object* v___x_321_; lean_object* v___x_322_; 
v___x_318_ = l_String_Slice_toString(v_val_314_);
lean_dec(v_val_314_);
v___x_319_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__0));
v___x_320_ = lean_unsigned_to_nat(0u);
v___x_321_ = lean_box(0);
v___x_322_ = l_String_splitOnAux(v___x_318_, v___x_319_, v___x_320_, v___x_320_, v___x_320_, v___x_321_);
lean_dec_ref(v___x_318_);
if (lean_obj_tag(v___x_322_) == 1)
{
lean_object* v_head_323_; lean_object* v_tail_324_; lean_object* v___x_325_; lean_object* v___x_326_; lean_object* v___x_327_; 
v_head_323_ = lean_ctor_get(v___x_322_, 0);
lean_inc(v_head_323_);
v_tail_324_ = lean_ctor_get(v___x_322_, 1);
lean_inc(v_tail_324_);
lean_dec_ref_known(v___x_322_, 2);
v___x_325_ = l_String_intercalate(v___x_319_, v_tail_324_);
v___x_326_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_text___closed__1));
v___x_327_ = l_String_splitOnAux(v___x_325_, v___x_326_, v___x_320_, v___x_320_, v___x_320_, v___x_321_);
lean_dec_ref(v___x_325_);
if (lean_obj_tag(v___x_327_) == 1)
{
lean_object* v_head_328_; lean_object* v_tail_329_; lean_object* v___x_330_; uint8_t v___x_331_; 
v_head_328_ = lean_ctor_get(v___x_327_, 0);
lean_inc(v_head_328_);
v_tail_329_ = lean_ctor_get(v___x_327_, 1);
lean_inc(v_tail_329_);
lean_dec_ref_known(v___x_327_, 2);
v___x_330_ = lean_string_utf8_byte_size(v_head_323_);
v___x_331_ = lean_nat_dec_eq(v___x_330_, v___x_320_);
if (v___x_331_ == 0)
{
lean_object* v___x_332_; uint8_t v___x_333_; 
lean_inc(v_head_323_);
v___x_332_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_332_, 0, v_head_323_);
lean_ctor_set(v___x_332_, 1, v___x_320_);
lean_ctor_set(v___x_332_, 2, v___x_330_);
v___x_333_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0(v___x_332_);
lean_dec_ref_known(v___x_332_, 3);
if (v___x_333_ == 0)
{
lean_object* v___x_334_; uint8_t v___x_335_; 
v___x_334_ = lean_string_utf8_byte_size(v_head_328_);
v___x_335_ = lean_nat_dec_eq(v___x_334_, v___x_320_);
if (v___x_335_ == 0)
{
lean_object* v___x_336_; lean_object* v___x_337_; uint8_t v___x_338_; 
v___x_336_ = l_String_intercalate(v___x_326_, v_tail_329_);
v___x_337_ = lean_string_utf8_byte_size(v___x_336_);
v___x_338_ = lean_nat_dec_eq(v___x_337_, v___x_320_);
if (v___x_338_ == 0)
{
lean_object* v___x_339_; 
v___x_339_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__1___redArg(v___x_336_);
if (lean_obj_tag(v___x_339_) == 0)
{
lean_object* v___x_340_; 
lean_dec(v_head_328_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_340_ = lean_box(0);
return v___x_340_;
}
else
{
lean_object* v_val_341_; lean_object* v___x_343_; uint8_t v_isShared_344_; uint8_t v_isSharedCheck_367_; 
v_val_341_ = lean_ctor_get(v___x_339_, 0);
v_isSharedCheck_367_ = !lean_is_exclusive(v___x_339_);
if (v_isSharedCheck_367_ == 0)
{
v___x_343_ = v___x_339_;
v_isShared_344_ = v_isSharedCheck_367_;
goto v_resetjp_342_;
}
else
{
lean_inc(v_val_341_);
lean_dec(v___x_339_);
v___x_343_ = lean_box(0);
v_isShared_344_ = v_isSharedCheck_367_;
goto v_resetjp_342_;
}
v_resetjp_342_:
{
lean_object* v_startInclusive_345_; lean_object* v_endExclusive_346_; lean_object* v___x_347_; uint8_t v___x_348_; 
v_startInclusive_345_ = lean_ctor_get(v_val_341_, 1);
v_endExclusive_346_ = lean_ctor_get(v_val_341_, 2);
v___x_347_ = lean_nat_sub(v_endExclusive_346_, v_startInclusive_345_);
v___x_348_ = lean_nat_dec_eq(v___x_347_, v___x_320_);
lean_dec(v___x_347_);
if (v___x_348_ == 0)
{
lean_object* v___x_349_; lean_object* v___x_351_; uint8_t v_isShared_352_; uint8_t v_isSharedCheck_362_; 
v___x_349_ = l_String_Slice_toString(v_val_341_);
v_isSharedCheck_362_ = !lean_is_exclusive(v_val_341_);
if (v_isSharedCheck_362_ == 0)
{
lean_object* v_unused_363_; lean_object* v_unused_364_; lean_object* v_unused_365_; 
v_unused_363_ = lean_ctor_get(v_val_341_, 2);
lean_dec(v_unused_363_);
v_unused_364_ = lean_ctor_get(v_val_341_, 1);
lean_dec(v_unused_364_);
v_unused_365_ = lean_ctor_get(v_val_341_, 0);
lean_dec(v_unused_365_);
v___x_351_ = v_val_341_;
v_isShared_352_ = v_isSharedCheck_362_;
goto v_resetjp_350_;
}
else
{
lean_dec(v_val_341_);
v___x_351_ = lean_box(0);
v_isShared_352_ = v_isSharedCheck_362_;
goto v_resetjp_350_;
}
v_resetjp_350_:
{
lean_object* v___x_354_; 
if (v_isShared_344_ == 0)
{
lean_ctor_set(v___x_343_, 0, v___x_349_);
v___x_354_ = v___x_343_;
goto v_reusejp_353_;
}
else
{
lean_object* v_reuseFailAlloc_361_; 
v_reuseFailAlloc_361_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_361_, 0, v___x_349_);
v___x_354_ = v_reuseFailAlloc_361_;
goto v_reusejp_353_;
}
v_reusejp_353_:
{
lean_object* v___x_356_; 
if (v_isShared_352_ == 0)
{
lean_ctor_set(v___x_351_, 2, v___x_354_);
lean_ctor_set(v___x_351_, 1, v_head_328_);
lean_ctor_set(v___x_351_, 0, v_head_323_);
v___x_356_ = v___x_351_;
goto v_reusejp_355_;
}
else
{
lean_object* v_reuseFailAlloc_360_; 
v_reuseFailAlloc_360_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_360_, 0, v_head_323_);
lean_ctor_set(v_reuseFailAlloc_360_, 1, v_head_328_);
lean_ctor_set(v_reuseFailAlloc_360_, 2, v___x_354_);
v___x_356_ = v_reuseFailAlloc_360_;
goto v_reusejp_355_;
}
v_reusejp_355_:
{
lean_object* v___x_358_; 
if (v_isShared_317_ == 0)
{
lean_ctor_set(v___x_316_, 0, v___x_356_);
v___x_358_ = v___x_316_;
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
}
else
{
lean_object* v___x_366_; 
lean_del_object(v___x_343_);
lean_dec(v_val_341_);
lean_dec(v_head_328_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_366_ = lean_box(0);
return v___x_366_;
}
}
}
}
else
{
lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_371_; 
lean_dec_ref(v___x_336_);
v___x_368_ = lean_box(0);
v___x_369_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_369_, 0, v_head_323_);
lean_ctor_set(v___x_369_, 1, v_head_328_);
lean_ctor_set(v___x_369_, 2, v___x_368_);
if (v_isShared_317_ == 0)
{
lean_ctor_set(v___x_316_, 0, v___x_369_);
v___x_371_ = v___x_316_;
goto v_reusejp_370_;
}
else
{
lean_object* v_reuseFailAlloc_372_; 
v_reuseFailAlloc_372_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_372_, 0, v___x_369_);
v___x_371_ = v_reuseFailAlloc_372_;
goto v_reusejp_370_;
}
v_reusejp_370_:
{
return v___x_371_;
}
}
}
else
{
lean_object* v___x_373_; 
lean_dec(v_tail_329_);
lean_dec(v_head_328_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_373_ = lean_box(0);
return v___x_373_;
}
}
else
{
lean_object* v___x_374_; 
lean_dec(v_tail_329_);
lean_dec(v_head_328_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_374_ = lean_box(0);
return v___x_374_;
}
}
else
{
lean_object* v___x_375_; 
lean_dec(v_tail_329_);
lean_dec(v_head_328_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_375_ = lean_box(0);
return v___x_375_;
}
}
else
{
lean_object* v___x_376_; 
lean_dec(v___x_327_);
lean_dec(v_head_323_);
lean_del_object(v___x_316_);
v___x_376_ = lean_box(0);
return v___x_376_;
}
}
else
{
lean_object* v___x_377_; 
lean_dec(v___x_322_);
lean_del_object(v___x_316_);
v___x_377_ = lean_box(0);
return v___x_377_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0(lean_object* v_s_379_, lean_object* v_inst_380_, lean_object* v_R_381_, lean_object* v_a_382_, uint8_t v_b_383_, lean_object* v_c_384_){
_start:
{
uint8_t v___x_385_; 
v___x_385_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___redArg(v_s_379_, v_a_382_, v_b_383_);
return v___x_385_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0___boxed(lean_object* v_s_386_, lean_object* v_inst_387_, lean_object* v_R_388_, lean_object* v_a_389_, lean_object* v_b_390_, lean_object* v_c_391_){
_start:
{
uint8_t v_b_boxed_392_; uint8_t v_res_393_; lean_object* v_r_394_; 
v_b_boxed_392_ = lean_unbox(v_b_390_);
v_res_393_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Header_0__Leanfran_Header_parseText_spec__0_spec__0(v_s_386_, v_inst_387_, v_R_388_, v_a_389_, v_b_boxed_392_, v_c_391_);
lean_dec_ref(v_s_386_);
v_r_394_ = lean_box(v_res_393_);
return v_r_394_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg(lean_object* v_snd_395_, lean_object* v_s_396_){
_start:
{
lean_object* v___x_397_; lean_object* v___x_398_; uint8_t v___x_399_; 
v___x_397_ = lean_string_utf8_byte_size(v_s_396_);
v___x_398_ = lean_string_utf8_byte_size(v_snd_395_);
v___x_399_ = lean_nat_dec_le(v___x_398_, v___x_397_);
if (v___x_399_ == 0)
{
lean_object* v___x_400_; 
lean_dec_ref(v_s_396_);
v___x_400_ = lean_box(0);
return v___x_400_;
}
else
{
lean_object* v___x_401_; lean_object* v___x_402_; uint8_t v___x_403_; 
v___x_401_ = lean_unsigned_to_nat(0u);
v___x_402_ = lean_nat_sub(v___x_397_, v___x_398_);
v___x_403_ = lean_string_memcmp(v_s_396_, v_snd_395_, v___x_402_, v___x_401_, v___x_398_);
if (v___x_403_ == 0)
{
lean_object* v___x_404_; 
lean_dec(v___x_402_);
lean_dec_ref(v_s_396_);
v___x_404_ = lean_box(0);
return v___x_404_;
}
else
{
lean_object* v___x_405_; lean_object* v___x_406_; lean_object* v___x_407_; lean_object* v___x_408_; 
lean_inc_ref(v_s_396_);
v___x_405_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_405_, 0, v_s_396_);
lean_ctor_set(v___x_405_, 1, v___x_401_);
lean_ctor_set(v___x_405_, 2, v___x_397_);
v___x_406_ = l_String_Slice_pos_x21(v___x_405_, v___x_402_);
lean_dec(v___x_402_);
lean_dec_ref_known(v___x_405_, 3);
v___x_407_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_407_, 0, v_s_396_);
lean_ctor_set(v___x_407_, 1, v___x_401_);
lean_ctor_set(v___x_407_, 2, v___x_406_);
v___x_408_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_408_, 0, v___x_407_);
return v___x_408_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg___boxed(lean_object* v_snd_409_, lean_object* v_s_410_){
_start:
{
lean_object* v_res_411_; 
v_res_411_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg(v_snd_409_, v_s_410_);
lean_dec_ref(v_snd_409_);
return v_res_411_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0(lean_object* v_snd_412_, lean_object* v_s_413_, lean_object* v_pat_414_){
_start:
{
lean_object* v___x_415_; 
v___x_415_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg(v_snd_412_, v_s_413_);
return v___x_415_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___boxed(lean_object* v_snd_416_, lean_object* v_s_417_, lean_object* v_pat_418_){
_start:
{
lean_object* v_res_419_; 
v_res_419_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0(v_snd_416_, v_s_417_, v_pat_418_);
lean_dec_ref(v_pat_418_);
lean_dec_ref(v_snd_416_);
return v_res_419_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1(lean_object* v_line_420_, lean_object* v_x_421_){
_start:
{
if (lean_obj_tag(v_x_421_) == 0)
{
lean_object* v___x_422_; 
lean_dec_ref(v_line_420_);
v___x_422_ = lean_box(0);
return v___x_422_;
}
else
{
lean_object* v_head_423_; lean_object* v_tail_424_; lean_object* v_fst_425_; lean_object* v_snd_426_; lean_object* v___x_427_; 
v_head_423_ = lean_ctor_get(v_x_421_, 0);
v_tail_424_ = lean_ctor_get(v_x_421_, 1);
v_fst_425_ = lean_ctor_get(v_head_423_, 0);
v_snd_426_ = lean_ctor_get(v_head_423_, 1);
lean_inc_ref(v_line_420_);
v___x_427_ = l_String_dropPrefix_x3f___at___00__private_Lean_Data_Name_0__Lean_Name_isInternalDetail_matchPrefix_spec__0___redArg(v_fst_425_, v_line_420_);
if (lean_obj_tag(v___x_427_) == 0)
{
v_x_421_ = v_tail_424_;
goto _start;
}
else
{
lean_object* v_val_429_; lean_object* v___x_430_; lean_object* v___x_431_; 
v_val_429_ = lean_ctor_get(v___x_427_, 0);
lean_inc(v_val_429_);
lean_dec_ref_known(v___x_427_, 1);
v___x_430_ = l_String_Slice_toString(v_val_429_);
lean_dec(v_val_429_);
v___x_431_ = lp_leanfran_x2dcpp_String_dropSuffix_x3f___at___00Leanfran_Header_ofLine_x3f_spec__0___redArg(v_snd_426_, v___x_430_);
if (lean_obj_tag(v___x_431_) == 0)
{
v_x_421_ = v_tail_424_;
goto _start;
}
else
{
lean_object* v_val_433_; lean_object* v___x_434_; lean_object* v___x_435_; 
v_val_433_ = lean_ctor_get(v___x_431_, 0);
lean_inc(v_val_433_);
lean_dec_ref_known(v___x_431_, 1);
v___x_434_ = l_String_Slice_toString(v_val_433_);
lean_dec(v_val_433_);
v___x_435_ = lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_parseText(v___x_434_);
if (lean_obj_tag(v___x_435_) == 0)
{
v_x_421_ = v_tail_424_;
goto _start;
}
else
{
lean_dec_ref(v_line_420_);
return v___x_435_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1___boxed(lean_object* v_line_437_, lean_object* v_x_438_){
_start:
{
lean_object* v_res_439_; 
v_res_439_ = lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1(v_line_437_, v_x_438_);
lean_dec(v_x_438_);
return v_res_439_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_ofLine_x3f(lean_object* v_line_440_){
_start:
{
lean_object* v___x_441_; lean_object* v___x_442_; 
v___x_441_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Header_0__Leanfran_Header_comments));
v___x_442_ = lp_leanfran_x2dcpp_List_findSome_x3f___at___00Leanfran_Header_ofLine_x3f_spec__1(v_line_440_, v___x_441_);
return v___x_442_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2(void){
_start:
{
lean_object* v___x_445_; lean_object* v___x_446_; 
v___x_445_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__1));
v___x_446_ = lp_leanfran_x2dcpp_Leanfran_Header_ofLine_x3f(v___x_445_);
return v___x_446_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f(lean_object* v_text_447_){
_start:
{
lean_object* v___x_448_; lean_object* v___x_449_; lean_object* v___x_450_; lean_object* v___x_451_; 
v___x_448_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__0));
v___x_449_ = lean_unsigned_to_nat(0u);
v___x_450_ = lean_box(0);
v___x_451_ = l_String_splitOnAux(v_text_447_, v___x_448_, v___x_449_, v___x_449_, v___x_449_, v___x_450_);
if (lean_obj_tag(v___x_451_) == 0)
{
lean_object* v___x_452_; 
v___x_452_ = lean_box(0);
return v___x_452_;
}
else
{
lean_object* v_head_453_; lean_object* v_tail_454_; lean_object* v___x_455_; uint8_t v___x_456_; 
v_head_453_ = lean_ctor_get(v___x_451_, 0);
lean_inc(v_head_453_);
v_tail_454_ = lean_ctor_get(v___x_451_, 1);
lean_inc(v_tail_454_);
lean_dec_ref_known(v___x_451_, 2);
v___x_455_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__1));
v___x_456_ = lean_string_dec_eq(v_head_453_, v___x_455_);
if (v___x_456_ == 0)
{
lean_object* v___x_457_; 
lean_dec(v_tail_454_);
v___x_457_ = lp_leanfran_x2dcpp_Leanfran_Header_ofLine_x3f(v_head_453_);
return v___x_457_;
}
else
{
lean_dec(v_head_453_);
if (lean_obj_tag(v_tail_454_) == 1)
{
lean_object* v_head_458_; lean_object* v___x_459_; 
v_head_458_ = lean_ctor_get(v_tail_454_, 0);
lean_inc(v_head_458_);
lean_dec_ref_known(v_tail_454_, 2);
v___x_459_ = lp_leanfran_x2dcpp_Leanfran_Header_ofLine_x3f(v_head_458_);
return v___x_459_;
}
else
{
lean_object* v___x_460_; 
lean_dec(v_tail_454_);
v___x_460_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2, &lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___closed__2);
return v___x_460_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f___boxed(lean_object* v_text_461_){
_start:
{
lean_object* v_res_462_; 
v_res_462_ = lp_leanfran_x2dcpp_Leanfran_Header_find_x3f(v_text_461_);
lean_dec_ref(v_text_461_);
return v_res_462_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Header(uint8_t builtin) {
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
res = initialize_Lean_Data_Json(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
