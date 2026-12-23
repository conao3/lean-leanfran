// Lean compiler output
// Module: Leanfran.Module.Summary
// Imports: public import Init public meta import Init public import Lean.Data.Json public import Leanfran.Cli.Exit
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
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
size_t lean_usize_add(size_t, size_t);
size_t lean_array_size(lean_object*);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_Lean_Name_mkStr3(lean_object*, lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
uint32_t lean_uint32_of_nat(lean_object*);
lean_object* l_Lean_instToJsonString___lam__0(lean_object*);
lean_object* l_Lean_Array_toJson___redArg(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_push(lean_object*, uint32_t);
lean_object* lean_get_stdout();
lean_object* l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Lean_Array_fromJson_x3f(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjVal_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObj_x3f(lean_object*);
lean_object* l_Lean_Json_getObjValAs_x3f___redArg(lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Leanfran_Module_instToJsonFunction_toJson_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "Leanfran"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Module"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "Function"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(174, 29, 34, 195, 177, 79, 227, 246)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(66, 252, 189, 221, 3, 61, 102, 161)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value_aux_1),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__2_value),LEAN_SCALAR_PTR_LITERAL(180, 201, 189, 19, 222, 142, 131, 187)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(43, 31, 155, 49, 49, 182, 172, 127)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__7_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(84, 246, 234, 130, 97, 205, 144, 82)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__12_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "reason"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Skipped"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(174, 29, 34, 195, 177, 79, 227, 246)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(66, 252, 189, 221, 3, 61, 102, 161)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value_aux_1),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(27, 143, 147, 5, 207, 189, 179, 57)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(23, 210, 237, 94, 91, 191, 223, 49)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__6_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSkipped_default___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "code"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "message"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Failure"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(174, 29, 34, 195, 177, 79, 227, 246)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(66, 252, 189, 221, 3, 61, 102, 161)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value_aux_1),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(0, 154, 71, 255, 146, 187, 15, 53)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(77, 183, 134, 43, 29, 217, 26, 87)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__4_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(149, 62, 76, 216, 222, 7, 163, 13)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__8_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFailure_default___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure(lean_object*, uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Module_Summary_code(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_code___boxed(lean_object*);
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0(lean_object*, size_t, size_t, uint32_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Module_exitCode(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_exitCode___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "files"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "functions"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "externs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "skipped"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "data"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "error"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_instToJsonString___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0, .m_arity = 4, .m_num_fixed = 3, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getStr_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Array_fromJson_x3f, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Array_fromJson_x3f, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__2_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Array_fromJson_x3f, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__3_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___lam__0, .m_arity = 5, .m_num_fixed = 4, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__3_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__4_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readSummaries(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " functions, "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = " externs, "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = " skipped"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " -> "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "skipped "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3(uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2(uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_printSummaries(uint8_t, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_printSummaries___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Leanfran_Module_instToJsonFunction_toJson_spec__0(lean_object* v_a_1_, lean_object* v_a_2_){
_start:
{
if (lean_obj_tag(v_a_1_) == 0)
{
lean_object* v___x_3_; 
v___x_3_ = lean_array_to_list(v_a_2_);
return v___x_3_;
}
else
{
lean_object* v_head_4_; lean_object* v_tail_5_; lean_object* v___x_6_; 
v_head_4_ = lean_ctor_get(v_a_1_, 0);
lean_inc(v_head_4_);
v_tail_5_ = lean_ctor_get(v_a_1_, 1);
lean_inc(v_tail_5_);
lean_dec_ref_known(v_a_1_, 2);
v___x_6_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_2_, v_head_4_);
v_a_1_ = v_tail_5_;
v_a_2_ = v___x_6_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson(lean_object* v_x_12_){
_start:
{
lean_object* v_lean_13_; lean_object* v_name_14_; lean_object* v___x_16_; uint8_t v_isShared_17_; uint8_t v_isSharedCheck_34_; 
v_lean_13_ = lean_ctor_get(v_x_12_, 0);
v_name_14_ = lean_ctor_get(v_x_12_, 1);
v_isSharedCheck_34_ = !lean_is_exclusive(v_x_12_);
if (v_isSharedCheck_34_ == 0)
{
v___x_16_ = v_x_12_;
v_isShared_17_ = v_isSharedCheck_34_;
goto v_resetjp_15_;
}
else
{
lean_inc(v_name_14_);
lean_inc(v_lean_13_);
lean_dec(v_x_12_);
v___x_16_ = lean_box(0);
v_isShared_17_ = v_isSharedCheck_34_;
goto v_resetjp_15_;
}
v_resetjp_15_:
{
lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_21_; 
v___x_18_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0));
v___x_19_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_19_, 0, v_lean_13_);
if (v_isShared_17_ == 0)
{
lean_ctor_set(v___x_16_, 1, v___x_19_);
lean_ctor_set(v___x_16_, 0, v___x_18_);
v___x_21_ = v___x_16_;
goto v_reusejp_20_;
}
else
{
lean_object* v_reuseFailAlloc_33_; 
v_reuseFailAlloc_33_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_33_, 0, v___x_18_);
lean_ctor_set(v_reuseFailAlloc_33_, 1, v___x_19_);
v___x_21_ = v_reuseFailAlloc_33_;
goto v_reusejp_20_;
}
v_reusejp_20_:
{
lean_object* v___x_22_; lean_object* v___x_23_; lean_object* v___x_24_; lean_object* v___x_25_; lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; lean_object* v___x_32_; 
v___x_22_ = lean_box(0);
v___x_23_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_23_, 0, v___x_21_);
lean_ctor_set(v___x_23_, 1, v___x_22_);
v___x_24_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1));
v___x_25_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_25_, 0, v_name_14_);
v___x_26_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_26_, 0, v___x_24_);
lean_ctor_set(v___x_26_, 1, v___x_25_);
v___x_27_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_27_, 0, v___x_26_);
lean_ctor_set(v___x_27_, 1, v___x_22_);
v___x_28_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_28_, 0, v___x_27_);
lean_ctor_set(v___x_28_, 1, v___x_22_);
v___x_29_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_29_, 0, v___x_23_);
lean_ctor_set(v___x_29_, 1, v___x_28_);
v___x_30_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2));
v___x_31_ = lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Leanfran_Module_instToJsonFunction_toJson_spec__0(v___x_29_, v___x_30_);
v___x_32_ = l_Lean_Json_mkObj(v___x_31_);
lean_dec(v___x_31_);
return v___x_32_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(lean_object* v_j_37_, lean_object* v_k_38_){
_start:
{
lean_object* v___x_39_; lean_object* v___x_40_; 
v___x_39_ = l_Lean_Json_getObjValD(v_j_37_, v_k_38_);
v___x_40_ = l_Lean_Json_getStr_x3f(v___x_39_);
return v___x_40_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0___boxed(lean_object* v_j_41_, lean_object* v_k_42_){
_start:
{
lean_object* v_res_43_; 
v_res_43_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_j_41_, v_k_42_);
lean_dec_ref(v_k_42_);
return v_res_43_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4(void){
_start:
{
uint8_t v___x_51_; lean_object* v___x_52_; lean_object* v___x_53_; 
v___x_51_ = 1;
v___x_52_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__3));
v___x_53_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_52_, v___x_51_);
return v___x_53_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6(void){
_start:
{
lean_object* v___x_55_; lean_object* v___x_56_; lean_object* v___x_57_; 
v___x_55_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5));
v___x_56_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__4);
v___x_57_ = lean_string_append(v___x_56_, v___x_55_);
return v___x_57_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8(void){
_start:
{
uint8_t v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; 
v___x_60_ = 1;
v___x_61_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__7));
v___x_62_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_61_, v___x_60_);
return v___x_62_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9(void){
_start:
{
lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; 
v___x_63_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__8);
v___x_64_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6);
v___x_65_ = lean_string_append(v___x_64_, v___x_63_);
return v___x_65_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11(void){
_start:
{
lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; 
v___x_67_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_68_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__9);
v___x_69_ = lean_string_append(v___x_68_, v___x_67_);
return v___x_69_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13(void){
_start:
{
uint8_t v___x_72_; lean_object* v___x_73_; lean_object* v___x_74_; 
v___x_72_ = 1;
v___x_73_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__12));
v___x_74_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_73_, v___x_72_);
return v___x_74_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14(void){
_start:
{
lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; 
v___x_75_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13);
v___x_76_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__6);
v___x_77_ = lean_string_append(v___x_76_, v___x_75_);
return v___x_77_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15(void){
_start:
{
lean_object* v___x_78_; lean_object* v___x_79_; lean_object* v___x_80_; 
v___x_78_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_79_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__14);
v___x_80_ = lean_string_append(v___x_79_, v___x_78_);
return v___x_80_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson(lean_object* v_json_81_){
_start:
{
lean_object* v___x_82_; lean_object* v___x_83_; 
v___x_82_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__0));
lean_inc(v_json_81_);
v___x_83_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_json_81_, v___x_82_);
if (lean_obj_tag(v___x_83_) == 0)
{
lean_object* v_a_84_; lean_object* v___x_86_; uint8_t v_isShared_87_; uint8_t v_isSharedCheck_93_; 
lean_dec(v_json_81_);
v_a_84_ = lean_ctor_get(v___x_83_, 0);
v_isSharedCheck_93_ = !lean_is_exclusive(v___x_83_);
if (v_isSharedCheck_93_ == 0)
{
v___x_86_ = v___x_83_;
v_isShared_87_ = v_isSharedCheck_93_;
goto v_resetjp_85_;
}
else
{
lean_inc(v_a_84_);
lean_dec(v___x_83_);
v___x_86_ = lean_box(0);
v_isShared_87_ = v_isSharedCheck_93_;
goto v_resetjp_85_;
}
v_resetjp_85_:
{
lean_object* v___x_88_; lean_object* v___x_89_; lean_object* v___x_91_; 
v___x_88_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__11);
v___x_89_ = lean_string_append(v___x_88_, v_a_84_);
lean_dec(v_a_84_);
if (v_isShared_87_ == 0)
{
lean_ctor_set(v___x_86_, 0, v___x_89_);
v___x_91_ = v___x_86_;
goto v_reusejp_90_;
}
else
{
lean_object* v_reuseFailAlloc_92_; 
v_reuseFailAlloc_92_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_92_, 0, v___x_89_);
v___x_91_ = v_reuseFailAlloc_92_;
goto v_reusejp_90_;
}
v_reusejp_90_:
{
return v___x_91_;
}
}
}
else
{
if (lean_obj_tag(v___x_83_) == 0)
{
lean_object* v_a_94_; lean_object* v___x_96_; uint8_t v_isShared_97_; uint8_t v_isSharedCheck_101_; 
lean_dec(v_json_81_);
v_a_94_ = lean_ctor_get(v___x_83_, 0);
v_isSharedCheck_101_ = !lean_is_exclusive(v___x_83_);
if (v_isSharedCheck_101_ == 0)
{
v___x_96_ = v___x_83_;
v_isShared_97_ = v_isSharedCheck_101_;
goto v_resetjp_95_;
}
else
{
lean_inc(v_a_94_);
lean_dec(v___x_83_);
v___x_96_ = lean_box(0);
v_isShared_97_ = v_isSharedCheck_101_;
goto v_resetjp_95_;
}
v_resetjp_95_:
{
lean_object* v___x_99_; 
if (v_isShared_97_ == 0)
{
lean_ctor_set_tag(v___x_96_, 0);
v___x_99_ = v___x_96_;
goto v_reusejp_98_;
}
else
{
lean_object* v_reuseFailAlloc_100_; 
v_reuseFailAlloc_100_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_100_, 0, v_a_94_);
v___x_99_ = v_reuseFailAlloc_100_;
goto v_reusejp_98_;
}
v_reusejp_98_:
{
return v___x_99_;
}
}
}
else
{
lean_object* v_a_102_; lean_object* v___x_103_; lean_object* v___x_104_; 
v_a_102_ = lean_ctor_get(v___x_83_, 0);
lean_inc(v_a_102_);
lean_dec_ref_known(v___x_83_, 1);
v___x_103_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1));
v___x_104_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_json_81_, v___x_103_);
if (lean_obj_tag(v___x_104_) == 0)
{
lean_object* v_a_105_; lean_object* v___x_107_; uint8_t v_isShared_108_; uint8_t v_isSharedCheck_114_; 
lean_dec(v_a_102_);
v_a_105_ = lean_ctor_get(v___x_104_, 0);
v_isSharedCheck_114_ = !lean_is_exclusive(v___x_104_);
if (v_isSharedCheck_114_ == 0)
{
v___x_107_ = v___x_104_;
v_isShared_108_ = v_isSharedCheck_114_;
goto v_resetjp_106_;
}
else
{
lean_inc(v_a_105_);
lean_dec(v___x_104_);
v___x_107_ = lean_box(0);
v_isShared_108_ = v_isSharedCheck_114_;
goto v_resetjp_106_;
}
v_resetjp_106_:
{
lean_object* v___x_109_; lean_object* v___x_110_; lean_object* v___x_112_; 
v___x_109_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__15);
v___x_110_ = lean_string_append(v___x_109_, v_a_105_);
lean_dec(v_a_105_);
if (v_isShared_108_ == 0)
{
lean_ctor_set(v___x_107_, 0, v___x_110_);
v___x_112_ = v___x_107_;
goto v_reusejp_111_;
}
else
{
lean_object* v_reuseFailAlloc_113_; 
v_reuseFailAlloc_113_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_113_, 0, v___x_110_);
v___x_112_ = v_reuseFailAlloc_113_;
goto v_reusejp_111_;
}
v_reusejp_111_:
{
return v___x_112_;
}
}
}
else
{
if (lean_obj_tag(v___x_104_) == 0)
{
lean_object* v_a_115_; lean_object* v___x_117_; uint8_t v_isShared_118_; uint8_t v_isSharedCheck_122_; 
lean_dec(v_a_102_);
v_a_115_ = lean_ctor_get(v___x_104_, 0);
v_isSharedCheck_122_ = !lean_is_exclusive(v___x_104_);
if (v_isSharedCheck_122_ == 0)
{
v___x_117_ = v___x_104_;
v_isShared_118_ = v_isSharedCheck_122_;
goto v_resetjp_116_;
}
else
{
lean_inc(v_a_115_);
lean_dec(v___x_104_);
v___x_117_ = lean_box(0);
v_isShared_118_ = v_isSharedCheck_122_;
goto v_resetjp_116_;
}
v_resetjp_116_:
{
lean_object* v___x_120_; 
if (v_isShared_118_ == 0)
{
lean_ctor_set_tag(v___x_117_, 0);
v___x_120_ = v___x_117_;
goto v_reusejp_119_;
}
else
{
lean_object* v_reuseFailAlloc_121_; 
v_reuseFailAlloc_121_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_121_, 0, v_a_115_);
v___x_120_ = v_reuseFailAlloc_121_;
goto v_reusejp_119_;
}
v_reusejp_119_:
{
return v___x_120_;
}
}
}
else
{
lean_object* v_a_123_; lean_object* v___x_125_; uint8_t v_isShared_126_; uint8_t v_isSharedCheck_131_; 
v_a_123_ = lean_ctor_get(v___x_104_, 0);
v_isSharedCheck_131_ = !lean_is_exclusive(v___x_104_);
if (v_isSharedCheck_131_ == 0)
{
v___x_125_ = v___x_104_;
v_isShared_126_ = v_isSharedCheck_131_;
goto v_resetjp_124_;
}
else
{
lean_inc(v_a_123_);
lean_dec(v___x_104_);
v___x_125_ = lean_box(0);
v_isShared_126_ = v_isSharedCheck_131_;
goto v_resetjp_124_;
}
v_resetjp_124_:
{
lean_object* v___x_127_; lean_object* v___x_129_; 
v___x_127_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_127_, 0, v_a_102_);
lean_ctor_set(v___x_127_, 1, v_a_123_);
if (v_isShared_126_ == 0)
{
lean_ctor_set(v___x_125_, 0, v___x_127_);
v___x_129_ = v___x_125_;
goto v_reusejp_128_;
}
else
{
lean_object* v_reuseFailAlloc_130_; 
v_reuseFailAlloc_130_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_130_, 0, v___x_127_);
v___x_129_ = v_reuseFailAlloc_130_;
goto v_reusejp_128_;
}
v_reusejp_128_:
{
return v___x_129_;
}
}
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq(lean_object* v_x_134_, lean_object* v_x_135_){
_start:
{
lean_object* v_lean_136_; lean_object* v_name_137_; lean_object* v_lean_138_; lean_object* v_name_139_; uint8_t v___x_140_; 
v_lean_136_ = lean_ctor_get(v_x_134_, 0);
v_name_137_ = lean_ctor_get(v_x_134_, 1);
v_lean_138_ = lean_ctor_get(v_x_135_, 0);
v_name_139_ = lean_ctor_get(v_x_135_, 1);
v___x_140_ = lean_string_dec_eq(v_lean_136_, v_lean_138_);
if (v___x_140_ == 0)
{
return v___x_140_;
}
else
{
uint8_t v___x_141_; 
v___x_141_ = lean_string_dec_eq(v_name_137_, v_name_139_);
return v___x_141_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq___boxed(lean_object* v_x_142_, lean_object* v_x_143_){
_start:
{
uint8_t v_res_144_; lean_object* v_r_145_; 
v_res_144_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqFunction_beq(v_x_142_, v_x_143_);
lean_dec_ref(v_x_143_);
lean_dec_ref(v_x_142_);
v_r_145_ = lean_box(v_res_144_);
return v_r_145_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson(lean_object* v_x_154_){
_start:
{
lean_object* v_name_155_; lean_object* v_reason_156_; lean_object* v___x_158_; uint8_t v_isShared_159_; uint8_t v_isSharedCheck_176_; 
v_name_155_ = lean_ctor_get(v_x_154_, 0);
v_reason_156_ = lean_ctor_get(v_x_154_, 1);
v_isSharedCheck_176_ = !lean_is_exclusive(v_x_154_);
if (v_isSharedCheck_176_ == 0)
{
v___x_158_ = v_x_154_;
v_isShared_159_ = v_isSharedCheck_176_;
goto v_resetjp_157_;
}
else
{
lean_inc(v_reason_156_);
lean_inc(v_name_155_);
lean_dec(v_x_154_);
v___x_158_ = lean_box(0);
v_isShared_159_ = v_isSharedCheck_176_;
goto v_resetjp_157_;
}
v_resetjp_157_:
{
lean_object* v___x_160_; lean_object* v___x_161_; lean_object* v___x_163_; 
v___x_160_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1));
v___x_161_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_161_, 0, v_name_155_);
if (v_isShared_159_ == 0)
{
lean_ctor_set(v___x_158_, 1, v___x_161_);
lean_ctor_set(v___x_158_, 0, v___x_160_);
v___x_163_ = v___x_158_;
goto v_reusejp_162_;
}
else
{
lean_object* v_reuseFailAlloc_175_; 
v_reuseFailAlloc_175_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_175_, 0, v___x_160_);
lean_ctor_set(v_reuseFailAlloc_175_, 1, v___x_161_);
v___x_163_ = v_reuseFailAlloc_175_;
goto v_reusejp_162_;
}
v_reusejp_162_:
{
lean_object* v___x_164_; lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; lean_object* v___x_170_; lean_object* v___x_171_; lean_object* v___x_172_; lean_object* v___x_173_; lean_object* v___x_174_; 
v___x_164_ = lean_box(0);
v___x_165_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_165_, 0, v___x_163_);
lean_ctor_set(v___x_165_, 1, v___x_164_);
v___x_166_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0));
v___x_167_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_167_, 0, v_reason_156_);
v___x_168_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_168_, 0, v___x_166_);
lean_ctor_set(v___x_168_, 1, v___x_167_);
v___x_169_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_169_, 0, v___x_168_);
lean_ctor_set(v___x_169_, 1, v___x_164_);
v___x_170_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_170_, 0, v___x_169_);
lean_ctor_set(v___x_170_, 1, v___x_164_);
v___x_171_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_171_, 0, v___x_165_);
lean_ctor_set(v___x_171_, 1, v___x_170_);
v___x_172_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2));
v___x_173_ = lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Leanfran_Module_instToJsonFunction_toJson_spec__0(v___x_171_, v___x_172_);
v___x_174_ = l_Lean_Json_mkObj(v___x_173_);
lean_dec(v___x_173_);
return v___x_174_;
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2(void){
_start:
{
uint8_t v___x_184_; lean_object* v___x_185_; lean_object* v___x_186_; 
v___x_184_ = 1;
v___x_185_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__1));
v___x_186_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_185_, v___x_184_);
return v___x_186_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3(void){
_start:
{
lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; 
v___x_187_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5));
v___x_188_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__2);
v___x_189_ = lean_string_append(v___x_188_, v___x_187_);
return v___x_189_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4(void){
_start:
{
lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; 
v___x_190_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__13);
v___x_191_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3);
v___x_192_ = lean_string_append(v___x_191_, v___x_190_);
return v___x_192_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5(void){
_start:
{
lean_object* v___x_193_; lean_object* v___x_194_; lean_object* v___x_195_; 
v___x_193_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_194_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__4);
v___x_195_ = lean_string_append(v___x_194_, v___x_193_);
return v___x_195_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7(void){
_start:
{
uint8_t v___x_198_; lean_object* v___x_199_; lean_object* v___x_200_; 
v___x_198_ = 1;
v___x_199_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__6));
v___x_200_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_199_, v___x_198_);
return v___x_200_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8(void){
_start:
{
lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_203_; 
v___x_201_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__7);
v___x_202_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__3);
v___x_203_ = lean_string_append(v___x_202_, v___x_201_);
return v___x_203_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9(void){
_start:
{
lean_object* v___x_204_; lean_object* v___x_205_; lean_object* v___x_206_; 
v___x_204_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_205_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__8);
v___x_206_ = lean_string_append(v___x_205_, v___x_204_);
return v___x_206_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson(lean_object* v_json_207_){
_start:
{
lean_object* v___x_208_; lean_object* v___x_209_; 
v___x_208_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__1));
lean_inc(v_json_207_);
v___x_209_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_json_207_, v___x_208_);
if (lean_obj_tag(v___x_209_) == 0)
{
lean_object* v_a_210_; lean_object* v___x_212_; uint8_t v_isShared_213_; uint8_t v_isSharedCheck_219_; 
lean_dec(v_json_207_);
v_a_210_ = lean_ctor_get(v___x_209_, 0);
v_isSharedCheck_219_ = !lean_is_exclusive(v___x_209_);
if (v_isSharedCheck_219_ == 0)
{
v___x_212_ = v___x_209_;
v_isShared_213_ = v_isSharedCheck_219_;
goto v_resetjp_211_;
}
else
{
lean_inc(v_a_210_);
lean_dec(v___x_209_);
v___x_212_ = lean_box(0);
v_isShared_213_ = v_isSharedCheck_219_;
goto v_resetjp_211_;
}
v_resetjp_211_:
{
lean_object* v___x_214_; lean_object* v___x_215_; lean_object* v___x_217_; 
v___x_214_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__5);
v___x_215_ = lean_string_append(v___x_214_, v_a_210_);
lean_dec(v_a_210_);
if (v_isShared_213_ == 0)
{
lean_ctor_set(v___x_212_, 0, v___x_215_);
v___x_217_ = v___x_212_;
goto v_reusejp_216_;
}
else
{
lean_object* v_reuseFailAlloc_218_; 
v_reuseFailAlloc_218_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_218_, 0, v___x_215_);
v___x_217_ = v_reuseFailAlloc_218_;
goto v_reusejp_216_;
}
v_reusejp_216_:
{
return v___x_217_;
}
}
}
else
{
if (lean_obj_tag(v___x_209_) == 0)
{
lean_object* v_a_220_; lean_object* v___x_222_; uint8_t v_isShared_223_; uint8_t v_isSharedCheck_227_; 
lean_dec(v_json_207_);
v_a_220_ = lean_ctor_get(v___x_209_, 0);
v_isSharedCheck_227_ = !lean_is_exclusive(v___x_209_);
if (v_isSharedCheck_227_ == 0)
{
v___x_222_ = v___x_209_;
v_isShared_223_ = v_isSharedCheck_227_;
goto v_resetjp_221_;
}
else
{
lean_inc(v_a_220_);
lean_dec(v___x_209_);
v___x_222_ = lean_box(0);
v_isShared_223_ = v_isSharedCheck_227_;
goto v_resetjp_221_;
}
v_resetjp_221_:
{
lean_object* v___x_225_; 
if (v_isShared_223_ == 0)
{
lean_ctor_set_tag(v___x_222_, 0);
v___x_225_ = v___x_222_;
goto v_reusejp_224_;
}
else
{
lean_object* v_reuseFailAlloc_226_; 
v_reuseFailAlloc_226_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_226_, 0, v_a_220_);
v___x_225_ = v_reuseFailAlloc_226_;
goto v_reusejp_224_;
}
v_reusejp_224_:
{
return v___x_225_;
}
}
}
else
{
lean_object* v_a_228_; lean_object* v___x_229_; lean_object* v___x_230_; 
v_a_228_ = lean_ctor_get(v___x_209_, 0);
lean_inc(v_a_228_);
lean_dec_ref_known(v___x_209_, 1);
v___x_229_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson___closed__0));
v___x_230_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_json_207_, v___x_229_);
if (lean_obj_tag(v___x_230_) == 0)
{
lean_object* v_a_231_; lean_object* v___x_233_; uint8_t v_isShared_234_; uint8_t v_isSharedCheck_240_; 
lean_dec(v_a_228_);
v_a_231_ = lean_ctor_get(v___x_230_, 0);
v_isSharedCheck_240_ = !lean_is_exclusive(v___x_230_);
if (v_isSharedCheck_240_ == 0)
{
v___x_233_ = v___x_230_;
v_isShared_234_ = v_isSharedCheck_240_;
goto v_resetjp_232_;
}
else
{
lean_inc(v_a_231_);
lean_dec(v___x_230_);
v___x_233_ = lean_box(0);
v_isShared_234_ = v_isSharedCheck_240_;
goto v_resetjp_232_;
}
v_resetjp_232_:
{
lean_object* v___x_235_; lean_object* v___x_236_; lean_object* v___x_238_; 
v___x_235_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson___closed__9);
v___x_236_ = lean_string_append(v___x_235_, v_a_231_);
lean_dec(v_a_231_);
if (v_isShared_234_ == 0)
{
lean_ctor_set(v___x_233_, 0, v___x_236_);
v___x_238_ = v___x_233_;
goto v_reusejp_237_;
}
else
{
lean_object* v_reuseFailAlloc_239_; 
v_reuseFailAlloc_239_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_239_, 0, v___x_236_);
v___x_238_ = v_reuseFailAlloc_239_;
goto v_reusejp_237_;
}
v_reusejp_237_:
{
return v___x_238_;
}
}
}
else
{
if (lean_obj_tag(v___x_230_) == 0)
{
lean_object* v_a_241_; lean_object* v___x_243_; uint8_t v_isShared_244_; uint8_t v_isSharedCheck_248_; 
lean_dec(v_a_228_);
v_a_241_ = lean_ctor_get(v___x_230_, 0);
v_isSharedCheck_248_ = !lean_is_exclusive(v___x_230_);
if (v_isSharedCheck_248_ == 0)
{
v___x_243_ = v___x_230_;
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
else
{
lean_inc(v_a_241_);
lean_dec(v___x_230_);
v___x_243_ = lean_box(0);
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
v_resetjp_242_:
{
lean_object* v___x_246_; 
if (v_isShared_244_ == 0)
{
lean_ctor_set_tag(v___x_243_, 0);
v___x_246_ = v___x_243_;
goto v_reusejp_245_;
}
else
{
lean_object* v_reuseFailAlloc_247_; 
v_reuseFailAlloc_247_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_247_, 0, v_a_241_);
v___x_246_ = v_reuseFailAlloc_247_;
goto v_reusejp_245_;
}
v_reusejp_245_:
{
return v___x_246_;
}
}
}
else
{
lean_object* v_a_249_; lean_object* v___x_251_; uint8_t v_isShared_252_; uint8_t v_isSharedCheck_257_; 
v_a_249_ = lean_ctor_get(v___x_230_, 0);
v_isSharedCheck_257_ = !lean_is_exclusive(v___x_230_);
if (v_isSharedCheck_257_ == 0)
{
v___x_251_ = v___x_230_;
v_isShared_252_ = v_isSharedCheck_257_;
goto v_resetjp_250_;
}
else
{
lean_inc(v_a_249_);
lean_dec(v___x_230_);
v___x_251_ = lean_box(0);
v_isShared_252_ = v_isSharedCheck_257_;
goto v_resetjp_250_;
}
v_resetjp_250_:
{
lean_object* v___x_253_; lean_object* v___x_255_; 
v___x_253_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_253_, 0, v_a_228_);
lean_ctor_set(v___x_253_, 1, v_a_249_);
if (v_isShared_252_ == 0)
{
lean_ctor_set(v___x_251_, 0, v___x_253_);
v___x_255_ = v___x_251_;
goto v_reusejp_254_;
}
else
{
lean_object* v_reuseFailAlloc_256_; 
v_reuseFailAlloc_256_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_256_, 0, v___x_253_);
v___x_255_ = v_reuseFailAlloc_256_;
goto v_reusejp_254_;
}
v_reusejp_254_:
{
return v___x_255_;
}
}
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq(lean_object* v_x_260_, lean_object* v_x_261_){
_start:
{
lean_object* v_name_262_; lean_object* v_reason_263_; lean_object* v_name_264_; lean_object* v_reason_265_; uint8_t v___x_266_; 
v_name_262_ = lean_ctor_get(v_x_260_, 0);
v_reason_263_ = lean_ctor_get(v_x_260_, 1);
v_name_264_ = lean_ctor_get(v_x_261_, 0);
v_reason_265_ = lean_ctor_get(v_x_261_, 1);
v___x_266_ = lean_string_dec_eq(v_name_262_, v_name_264_);
if (v___x_266_ == 0)
{
return v___x_266_;
}
else
{
uint8_t v___x_267_; 
v___x_267_ = lean_string_dec_eq(v_reason_263_, v_reason_265_);
return v___x_267_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq___boxed(lean_object* v_x_268_, lean_object* v_x_269_){
_start:
{
uint8_t v_res_270_; lean_object* v_r_271_; 
v_res_270_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqSkipped_beq(v_x_268_, v_x_269_);
lean_dec_ref(v_x_269_);
lean_dec_ref(v_x_268_);
v_r_271_ = lean_box(v_res_270_);
return v_r_271_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson(lean_object* v_x_280_){
_start:
{
lean_object* v_code_281_; lean_object* v_message_282_; lean_object* v___x_284_; uint8_t v_isShared_285_; uint8_t v_isSharedCheck_303_; 
v_code_281_ = lean_ctor_get(v_x_280_, 0);
v_message_282_ = lean_ctor_get(v_x_280_, 1);
v_isSharedCheck_303_ = !lean_is_exclusive(v_x_280_);
if (v_isSharedCheck_303_ == 0)
{
v___x_284_ = v_x_280_;
v_isShared_285_ = v_isSharedCheck_303_;
goto v_resetjp_283_;
}
else
{
lean_inc(v_message_282_);
lean_inc(v_code_281_);
lean_dec(v_x_280_);
v___x_284_ = lean_box(0);
v_isShared_285_ = v_isSharedCheck_303_;
goto v_resetjp_283_;
}
v_resetjp_283_:
{
lean_object* v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v___x_290_; 
v___x_286_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0));
v___x_287_ = l_Lean_JsonNumber_fromNat(v_code_281_);
v___x_288_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_288_, 0, v___x_287_);
if (v_isShared_285_ == 0)
{
lean_ctor_set(v___x_284_, 1, v___x_288_);
lean_ctor_set(v___x_284_, 0, v___x_286_);
v___x_290_ = v___x_284_;
goto v_reusejp_289_;
}
else
{
lean_object* v_reuseFailAlloc_302_; 
v_reuseFailAlloc_302_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_302_, 0, v___x_286_);
lean_ctor_set(v_reuseFailAlloc_302_, 1, v___x_288_);
v___x_290_ = v_reuseFailAlloc_302_;
goto v_reusejp_289_;
}
v_reusejp_289_:
{
lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; lean_object* v___x_296_; lean_object* v___x_297_; lean_object* v___x_298_; lean_object* v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; 
v___x_291_ = lean_box(0);
v___x_292_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_292_, 0, v___x_290_);
lean_ctor_set(v___x_292_, 1, v___x_291_);
v___x_293_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1));
v___x_294_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_294_, 0, v_message_282_);
v___x_295_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_295_, 0, v___x_293_);
lean_ctor_set(v___x_295_, 1, v___x_294_);
v___x_296_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_296_, 0, v___x_295_);
lean_ctor_set(v___x_296_, 1, v___x_291_);
v___x_297_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_297_, 0, v___x_296_);
lean_ctor_set(v___x_297_, 1, v___x_291_);
v___x_298_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_298_, 0, v___x_292_);
lean_ctor_set(v___x_298_, 1, v___x_297_);
v___x_299_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson___closed__2));
v___x_300_ = lp_leanfran_x2dcpp___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Leanfran_Module_instToJsonFunction_toJson_spec__0(v___x_298_, v___x_299_);
v___x_301_ = l_Lean_Json_mkObj(v___x_300_);
lean_dec(v___x_300_);
return v___x_301_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(lean_object* v_j_306_, lean_object* v_k_307_){
_start:
{
lean_object* v___x_308_; lean_object* v___x_309_; 
v___x_308_ = l_Lean_Json_getObjValD(v_j_306_, v_k_307_);
v___x_309_ = l_Lean_Json_getNat_x3f(v___x_308_);
return v___x_309_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0___boxed(lean_object* v_j_310_, lean_object* v_k_311_){
_start:
{
lean_object* v_res_312_; 
v_res_312_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_j_310_, v_k_311_);
lean_dec_ref(v_k_311_);
return v_res_312_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2(void){
_start:
{
uint8_t v___x_318_; lean_object* v___x_319_; lean_object* v___x_320_; 
v___x_318_ = 1;
v___x_319_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__1));
v___x_320_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_319_, v___x_318_);
return v___x_320_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3(void){
_start:
{
lean_object* v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; 
v___x_321_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__5));
v___x_322_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__2);
v___x_323_ = lean_string_append(v___x_322_, v___x_321_);
return v___x_323_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5(void){
_start:
{
uint8_t v___x_326_; lean_object* v___x_327_; lean_object* v___x_328_; 
v___x_326_ = 1;
v___x_327_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__4));
v___x_328_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_327_, v___x_326_);
return v___x_328_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6(void){
_start:
{
lean_object* v___x_329_; lean_object* v___x_330_; lean_object* v___x_331_; 
v___x_329_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__5);
v___x_330_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3);
v___x_331_ = lean_string_append(v___x_330_, v___x_329_);
return v___x_331_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7(void){
_start:
{
lean_object* v___x_332_; lean_object* v___x_333_; lean_object* v___x_334_; 
v___x_332_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_333_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__6);
v___x_334_ = lean_string_append(v___x_333_, v___x_332_);
return v___x_334_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9(void){
_start:
{
uint8_t v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; 
v___x_337_ = 1;
v___x_338_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__8));
v___x_339_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_338_, v___x_337_);
return v___x_339_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10(void){
_start:
{
lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v___x_342_; 
v___x_340_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__9);
v___x_341_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__3);
v___x_342_ = lean_string_append(v___x_341_, v___x_340_);
return v___x_342_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11(void){
_start:
{
lean_object* v___x_343_; lean_object* v___x_344_; lean_object* v___x_345_; 
v___x_343_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_344_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__10);
v___x_345_ = lean_string_append(v___x_344_, v___x_343_);
return v___x_345_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson(lean_object* v_json_346_){
_start:
{
lean_object* v___x_347_; lean_object* v___x_348_; 
v___x_347_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__0));
lean_inc(v_json_346_);
v___x_348_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_json_346_, v___x_347_);
if (lean_obj_tag(v___x_348_) == 0)
{
lean_object* v_a_349_; lean_object* v___x_351_; uint8_t v_isShared_352_; uint8_t v_isSharedCheck_358_; 
lean_dec(v_json_346_);
v_a_349_ = lean_ctor_get(v___x_348_, 0);
v_isSharedCheck_358_ = !lean_is_exclusive(v___x_348_);
if (v_isSharedCheck_358_ == 0)
{
v___x_351_ = v___x_348_;
v_isShared_352_ = v_isSharedCheck_358_;
goto v_resetjp_350_;
}
else
{
lean_inc(v_a_349_);
lean_dec(v___x_348_);
v___x_351_ = lean_box(0);
v_isShared_352_ = v_isSharedCheck_358_;
goto v_resetjp_350_;
}
v_resetjp_350_:
{
lean_object* v___x_353_; lean_object* v___x_354_; lean_object* v___x_356_; 
v___x_353_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__7);
v___x_354_ = lean_string_append(v___x_353_, v_a_349_);
lean_dec(v_a_349_);
if (v_isShared_352_ == 0)
{
lean_ctor_set(v___x_351_, 0, v___x_354_);
v___x_356_ = v___x_351_;
goto v_reusejp_355_;
}
else
{
lean_object* v_reuseFailAlloc_357_; 
v_reuseFailAlloc_357_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_357_, 0, v___x_354_);
v___x_356_ = v_reuseFailAlloc_357_;
goto v_reusejp_355_;
}
v_reusejp_355_:
{
return v___x_356_;
}
}
}
else
{
if (lean_obj_tag(v___x_348_) == 0)
{
lean_object* v_a_359_; lean_object* v___x_361_; uint8_t v_isShared_362_; uint8_t v_isSharedCheck_366_; 
lean_dec(v_json_346_);
v_a_359_ = lean_ctor_get(v___x_348_, 0);
v_isSharedCheck_366_ = !lean_is_exclusive(v___x_348_);
if (v_isSharedCheck_366_ == 0)
{
v___x_361_ = v___x_348_;
v_isShared_362_ = v_isSharedCheck_366_;
goto v_resetjp_360_;
}
else
{
lean_inc(v_a_359_);
lean_dec(v___x_348_);
v___x_361_ = lean_box(0);
v_isShared_362_ = v_isSharedCheck_366_;
goto v_resetjp_360_;
}
v_resetjp_360_:
{
lean_object* v___x_364_; 
if (v_isShared_362_ == 0)
{
lean_ctor_set_tag(v___x_361_, 0);
v___x_364_ = v___x_361_;
goto v_reusejp_363_;
}
else
{
lean_object* v_reuseFailAlloc_365_; 
v_reuseFailAlloc_365_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_365_, 0, v_a_359_);
v___x_364_ = v_reuseFailAlloc_365_;
goto v_reusejp_363_;
}
v_reusejp_363_:
{
return v___x_364_;
}
}
}
else
{
lean_object* v_a_367_; lean_object* v___x_368_; lean_object* v___x_369_; 
v_a_367_ = lean_ctor_get(v___x_348_, 0);
lean_inc(v_a_367_);
lean_dec_ref_known(v___x_348_, 1);
v___x_368_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson___closed__1));
v___x_369_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_json_346_, v___x_368_);
if (lean_obj_tag(v___x_369_) == 0)
{
lean_object* v_a_370_; lean_object* v___x_372_; uint8_t v_isShared_373_; uint8_t v_isSharedCheck_379_; 
lean_dec(v_a_367_);
v_a_370_ = lean_ctor_get(v___x_369_, 0);
v_isSharedCheck_379_ = !lean_is_exclusive(v___x_369_);
if (v_isSharedCheck_379_ == 0)
{
v___x_372_ = v___x_369_;
v_isShared_373_ = v_isSharedCheck_379_;
goto v_resetjp_371_;
}
else
{
lean_inc(v_a_370_);
lean_dec(v___x_369_);
v___x_372_ = lean_box(0);
v_isShared_373_ = v_isSharedCheck_379_;
goto v_resetjp_371_;
}
v_resetjp_371_:
{
lean_object* v___x_374_; lean_object* v___x_375_; lean_object* v___x_377_; 
v___x_374_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11, &lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson___closed__11);
v___x_375_ = lean_string_append(v___x_374_, v_a_370_);
lean_dec(v_a_370_);
if (v_isShared_373_ == 0)
{
lean_ctor_set(v___x_372_, 0, v___x_375_);
v___x_377_ = v___x_372_;
goto v_reusejp_376_;
}
else
{
lean_object* v_reuseFailAlloc_378_; 
v_reuseFailAlloc_378_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_378_, 0, v___x_375_);
v___x_377_ = v_reuseFailAlloc_378_;
goto v_reusejp_376_;
}
v_reusejp_376_:
{
return v___x_377_;
}
}
}
else
{
if (lean_obj_tag(v___x_369_) == 0)
{
lean_object* v_a_380_; lean_object* v___x_382_; uint8_t v_isShared_383_; uint8_t v_isSharedCheck_387_; 
lean_dec(v_a_367_);
v_a_380_ = lean_ctor_get(v___x_369_, 0);
v_isSharedCheck_387_ = !lean_is_exclusive(v___x_369_);
if (v_isSharedCheck_387_ == 0)
{
v___x_382_ = v___x_369_;
v_isShared_383_ = v_isSharedCheck_387_;
goto v_resetjp_381_;
}
else
{
lean_inc(v_a_380_);
lean_dec(v___x_369_);
v___x_382_ = lean_box(0);
v_isShared_383_ = v_isSharedCheck_387_;
goto v_resetjp_381_;
}
v_resetjp_381_:
{
lean_object* v___x_385_; 
if (v_isShared_383_ == 0)
{
lean_ctor_set_tag(v___x_382_, 0);
v___x_385_ = v___x_382_;
goto v_reusejp_384_;
}
else
{
lean_object* v_reuseFailAlloc_386_; 
v_reuseFailAlloc_386_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_386_, 0, v_a_380_);
v___x_385_ = v_reuseFailAlloc_386_;
goto v_reusejp_384_;
}
v_reusejp_384_:
{
return v___x_385_;
}
}
}
else
{
lean_object* v_a_388_; lean_object* v___x_390_; uint8_t v_isShared_391_; uint8_t v_isSharedCheck_396_; 
v_a_388_ = lean_ctor_get(v___x_369_, 0);
v_isSharedCheck_396_ = !lean_is_exclusive(v___x_369_);
if (v_isSharedCheck_396_ == 0)
{
v___x_390_ = v___x_369_;
v_isShared_391_ = v_isSharedCheck_396_;
goto v_resetjp_389_;
}
else
{
lean_inc(v_a_388_);
lean_dec(v___x_369_);
v___x_390_ = lean_box(0);
v_isShared_391_ = v_isSharedCheck_396_;
goto v_resetjp_389_;
}
v_resetjp_389_:
{
lean_object* v___x_392_; lean_object* v___x_394_; 
v___x_392_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_392_, 0, v_a_367_);
lean_ctor_set(v___x_392_, 1, v_a_388_);
if (v_isShared_391_ == 0)
{
lean_ctor_set(v___x_390_, 0, v___x_392_);
v___x_394_ = v___x_390_;
goto v_reusejp_393_;
}
else
{
lean_object* v_reuseFailAlloc_395_; 
v_reuseFailAlloc_395_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_395_, 0, v___x_392_);
v___x_394_ = v_reuseFailAlloc_395_;
goto v_reusejp_393_;
}
v_reusejp_393_:
{
return v___x_394_;
}
}
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq(lean_object* v_x_399_, lean_object* v_x_400_){
_start:
{
lean_object* v_code_401_; lean_object* v_message_402_; lean_object* v_code_403_; lean_object* v_message_404_; uint8_t v___x_405_; 
v_code_401_ = lean_ctor_get(v_x_399_, 0);
v_message_402_ = lean_ctor_get(v_x_399_, 1);
v_code_403_ = lean_ctor_get(v_x_400_, 0);
v_message_404_ = lean_ctor_get(v_x_400_, 1);
v___x_405_ = lean_nat_dec_eq(v_code_401_, v_code_403_);
if (v___x_405_ == 0)
{
return v___x_405_;
}
else
{
uint8_t v___x_406_; 
v___x_406_ = lean_string_dec_eq(v_message_402_, v_message_404_);
return v___x_406_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq___boxed(lean_object* v_x_407_, lean_object* v_x_408_){
_start:
{
uint8_t v_res_409_; lean_object* v_r_410_; 
v_res_409_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqFailure_beq(v_x_407_, v_x_408_);
lean_dec_ref(v_x_408_);
lean_dec_ref(v_x_407_);
v_r_410_ = lean_box(v_res_409_);
return v_r_410_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1(void){
_start:
{
lean_object* v___x_420_; lean_object* v___x_421_; 
v___x_420_ = lean_box(0);
v___x_421_ = l_Lean_Json_mkObj(v___x_420_);
return v___x_421_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2(void){
_start:
{
lean_object* v___x_422_; lean_object* v___x_423_; lean_object* v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; 
v___x_422_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1);
v___x_423_ = lean_box(0);
v___x_424_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__0));
v___x_425_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0));
v___x_426_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_426_, 0, v___x_425_);
lean_ctor_set(v___x_426_, 1, v___x_424_);
lean_ctor_set(v___x_426_, 2, v___x_424_);
lean_ctor_set(v___x_426_, 3, v___x_424_);
lean_ctor_set(v___x_426_, 4, v___x_424_);
lean_ctor_set(v___x_426_, 5, v___x_423_);
lean_ctor_set(v___x_426_, 6, v___x_422_);
return v___x_426_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default(void){
_start:
{
lean_object* v___x_427_; 
v___x_427_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2, &lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__2);
return v___x_427_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary(void){
_start:
{
lean_object* v___x_428_; 
v___x_428_ = lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default;
return v___x_428_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure(lean_object* v_module_429_, uint32_t v_code_430_, lean_object* v_message_431_){
_start:
{
uint8_t v___x_432_; lean_object* v___x_433_; lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; lean_object* v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; 
v___x_432_ = 1;
v___x_433_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_429_, v___x_432_);
v___x_434_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__0));
v___x_435_ = lean_uint32_to_nat(v_code_430_);
v___x_436_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_436_, 0, v___x_435_);
lean_ctor_set(v___x_436_, 1, v_message_431_);
v___x_437_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_437_, 0, v___x_436_);
v___x_438_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default___closed__1);
v___x_439_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_439_, 0, v___x_433_);
lean_ctor_set(v___x_439_, 1, v___x_434_);
lean_ctor_set(v___x_439_, 2, v___x_434_);
lean_ctor_set(v___x_439_, 3, v___x_434_);
lean_ctor_set(v___x_439_, 4, v___x_434_);
lean_ctor_set(v___x_439_, 5, v___x_437_);
lean_ctor_set(v___x_439_, 6, v___x_438_);
return v___x_439_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure___boxed(lean_object* v_module_440_, lean_object* v_code_441_, lean_object* v_message_442_){
_start:
{
uint32_t v_code_boxed_443_; lean_object* v_res_444_; 
v_code_boxed_443_ = lean_unbox_uint32(v_code_441_);
lean_dec(v_code_441_);
v_res_444_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure(v_module_440_, v_code_boxed_443_, v_message_442_);
return v_res_444_;
}
}
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Module_Summary_code(lean_object* v_summary_445_){
_start:
{
lean_object* v_error_446_; 
v_error_446_ = lean_ctor_get(v_summary_445_, 5);
if (lean_obj_tag(v_error_446_) == 0)
{
uint32_t v___x_447_; 
v___x_447_ = 0;
return v___x_447_;
}
else
{
lean_object* v_val_448_; lean_object* v_code_449_; uint32_t v___x_450_; 
v_val_448_ = lean_ctor_get(v_error_446_, 0);
v_code_449_ = lean_ctor_get(v_val_448_, 0);
v___x_450_ = lean_uint32_of_nat(v_code_449_);
return v___x_450_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_code___boxed(lean_object* v_summary_451_){
_start:
{
uint32_t v_res_452_; lean_object* v_r_453_; 
v_res_452_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_code(v_summary_451_);
lean_dec_ref(v_summary_451_);
v_r_453_ = lean_box_uint32(v_res_452_);
return v_r_453_;
}
}
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0(lean_object* v_as_454_, size_t v_i_455_, size_t v_stop_456_, uint32_t v_b_457_){
_start:
{
uint32_t v___y_459_; uint8_t v___x_463_; 
v___x_463_ = lean_usize_dec_eq(v_i_455_, v_stop_456_);
if (v___x_463_ == 0)
{
lean_object* v___x_464_; uint32_t v___x_465_; uint8_t v___x_466_; 
v___x_464_ = lean_array_uget_borrowed(v_as_454_, v_i_455_);
v___x_465_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_code(v___x_464_);
v___x_466_ = lean_uint32_dec_le(v_b_457_, v___x_465_);
if (v___x_466_ == 0)
{
v___y_459_ = v_b_457_;
goto v___jp_458_;
}
else
{
v___y_459_ = v___x_465_;
goto v___jp_458_;
}
}
else
{
return v_b_457_;
}
v___jp_458_:
{
size_t v___x_460_; size_t v___x_461_; 
v___x_460_ = ((size_t)1ULL);
v___x_461_ = lean_usize_add(v_i_455_, v___x_460_);
v_i_455_ = v___x_461_;
v_b_457_ = v___y_459_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0___boxed(lean_object* v_as_467_, lean_object* v_i_468_, lean_object* v_stop_469_, lean_object* v_b_470_){
_start:
{
size_t v_i_boxed_471_; size_t v_stop_boxed_472_; uint32_t v_b_boxed_473_; uint32_t v_res_474_; lean_object* v_r_475_; 
v_i_boxed_471_ = lean_unbox_usize(v_i_468_);
lean_dec(v_i_468_);
v_stop_boxed_472_ = lean_unbox_usize(v_stop_469_);
lean_dec(v_stop_469_);
v_b_boxed_473_ = lean_unbox_uint32(v_b_470_);
lean_dec(v_b_470_);
v_res_474_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0(v_as_467_, v_i_boxed_471_, v_stop_boxed_472_, v_b_boxed_473_);
lean_dec_ref(v_as_467_);
v_r_475_ = lean_box_uint32(v_res_474_);
return v_r_475_;
}
}
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Module_exitCode(lean_object* v_summaries_476_){
_start:
{
uint32_t v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; uint8_t v___x_480_; 
v___x_477_ = 0;
v___x_478_ = lean_unsigned_to_nat(0u);
v___x_479_ = lean_array_get_size(v_summaries_476_);
v___x_480_ = lean_nat_dec_lt(v___x_478_, v___x_479_);
if (v___x_480_ == 0)
{
return v___x_477_;
}
else
{
uint8_t v___x_481_; 
v___x_481_ = lean_nat_dec_le(v___x_479_, v___x_479_);
if (v___x_481_ == 0)
{
if (v___x_480_ == 0)
{
return v___x_477_;
}
else
{
size_t v___x_482_; size_t v___x_483_; uint32_t v___x_484_; 
v___x_482_ = ((size_t)0ULL);
v___x_483_ = lean_usize_of_nat(v___x_479_);
v___x_484_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0(v_summaries_476_, v___x_482_, v___x_483_, v___x_477_);
return v___x_484_;
}
}
else
{
size_t v___x_485_; size_t v___x_486_; uint32_t v___x_487_; 
v___x_485_ = ((size_t)0ULL);
v___x_486_ = lean_usize_of_nat(v___x_479_);
v___x_487_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_exitCode_spec__0(v_summaries_476_, v___x_485_, v___x_486_, v___x_477_);
return v___x_487_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_exitCode___boxed(lean_object* v_summaries_488_){
_start:
{
uint32_t v_res_489_; lean_object* v_r_490_; 
v_res_489_ = lp_leanfran_x2dcpp_Leanfran_Module_exitCode(v_summaries_488_);
lean_dec_ref(v_summaries_488_);
v_r_490_ = lean_box_uint32(v_res_489_);
return v_r_490_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0(lean_object* v___f_498_, lean_object* v___x_499_, lean_object* v___x_500_, lean_object* v_s_501_){
_start:
{
lean_object* v_module_502_; lean_object* v_files_503_; lean_object* v_functions_504_; lean_object* v_externs_505_; lean_object* v_skipped_506_; lean_object* v_error_507_; lean_object* v_data_508_; lean_object* v___x_509_; lean_object* v___x_510_; lean_object* v___x_511_; lean_object* v___x_512_; lean_object* v___x_513_; lean_object* v___x_514_; lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; lean_object* v___x_520_; lean_object* v___x_521_; lean_object* v___x_522_; lean_object* v___x_523_; lean_object* v___x_524_; lean_object* v___x_525_; lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; lean_object* v___x_529_; lean_object* v___y_531_; 
v_module_502_ = lean_ctor_get(v_s_501_, 0);
lean_inc_ref(v_module_502_);
v_files_503_ = lean_ctor_get(v_s_501_, 1);
lean_inc_ref(v_files_503_);
v_functions_504_ = lean_ctor_get(v_s_501_, 2);
lean_inc_ref(v_functions_504_);
v_externs_505_ = lean_ctor_get(v_s_501_, 3);
lean_inc_ref(v_externs_505_);
v_skipped_506_ = lean_ctor_get(v_s_501_, 4);
lean_inc_ref(v_skipped_506_);
v_error_507_ = lean_ctor_get(v_s_501_, 5);
lean_inc(v_error_507_);
v_data_508_ = lean_ctor_get(v_s_501_, 6);
lean_inc(v_data_508_);
lean_dec_ref(v_s_501_);
v___x_509_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0));
v___x_510_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_510_, 0, v_module_502_);
v___x_511_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_511_, 0, v___x_509_);
lean_ctor_set(v___x_511_, 1, v___x_510_);
v___x_512_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1));
lean_inc_ref(v___f_498_);
v___x_513_ = l_Lean_Array_toJson___redArg(v___f_498_, v_files_503_);
v___x_514_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_514_, 0, v___x_512_);
lean_ctor_set(v___x_514_, 1, v___x_513_);
v___x_515_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2));
v___x_516_ = l_Lean_Array_toJson___redArg(v___x_499_, v_functions_504_);
v___x_517_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_517_, 0, v___x_515_);
lean_ctor_set(v___x_517_, 1, v___x_516_);
v___x_518_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3));
v___x_519_ = l_Lean_Array_toJson___redArg(v___f_498_, v_externs_505_);
v___x_520_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_520_, 0, v___x_518_);
lean_ctor_set(v___x_520_, 1, v___x_519_);
v___x_521_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4));
v___x_522_ = l_Lean_Array_toJson___redArg(v___x_500_, v_skipped_506_);
v___x_523_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_523_, 0, v___x_521_);
lean_ctor_set(v___x_523_, 1, v___x_522_);
v___x_524_ = lean_box(0);
v___x_525_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_525_, 0, v___x_523_);
lean_ctor_set(v___x_525_, 1, v___x_524_);
v___x_526_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_526_, 0, v___x_520_);
lean_ctor_set(v___x_526_, 1, v___x_525_);
v___x_527_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_527_, 0, v___x_517_);
lean_ctor_set(v___x_527_, 1, v___x_526_);
v___x_528_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_528_, 0, v___x_514_);
lean_ctor_set(v___x_528_, 1, v___x_527_);
v___x_529_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_529_, 0, v___x_511_);
lean_ctor_set(v___x_529_, 1, v___x_528_);
if (lean_obj_tag(v_error_507_) == 0)
{
v___y_531_ = v___x_524_;
goto v___jp_530_;
}
else
{
lean_object* v_val_538_; lean_object* v___x_539_; lean_object* v___x_540_; lean_object* v___x_541_; lean_object* v___x_542_; 
v_val_538_ = lean_ctor_get(v_error_507_, 0);
lean_inc(v_val_538_);
lean_dec_ref_known(v_error_507_, 1);
v___x_539_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6));
v___x_540_ = lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson(v_val_538_);
v___x_541_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_541_, 0, v___x_539_);
lean_ctor_set(v___x_541_, 1, v___x_540_);
v___x_542_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_542_, 0, v___x_541_);
lean_ctor_set(v___x_542_, 1, v___x_524_);
v___y_531_ = v___x_542_;
goto v___jp_530_;
}
v___jp_530_:
{
lean_object* v___x_532_; lean_object* v___x_533_; lean_object* v___x_534_; lean_object* v___x_535_; lean_object* v___x_536_; lean_object* v___x_537_; 
v___x_532_ = l_List_appendTR___redArg(v___x_529_, v___y_531_);
v___x_533_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5));
v___x_534_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_534_, 0, v___x_533_);
lean_ctor_set(v___x_534_, 1, v_data_508_);
v___x_535_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_535_, 0, v___x_534_);
lean_ctor_set(v___x_535_, 1, v___x_524_);
v___x_536_ = l_List_appendTR___redArg(v___x_532_, v___x_535_);
v___x_537_ = l_Lean_Json_mkObj(v___x_536_);
lean_dec(v___x_536_);
return v___x_537_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSummary___lam__0(lean_object* v___x_549_, lean_object* v___x_550_, lean_object* v___x_551_, lean_object* v___x_552_, lean_object* v_j_553_){
_start:
{
lean_object* v_error_555_; lean_object* v___x_639_; lean_object* v___x_640_; 
v___x_639_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6));
lean_inc(v_j_553_);
v___x_640_ = l_Lean_Json_getObjVal_x3f(v_j_553_, v___x_639_);
if (lean_obj_tag(v___x_640_) == 0)
{
lean_object* v___x_641_; 
lean_dec_ref_known(v___x_640_, 1);
v___x_641_ = lean_box(0);
v_error_555_ = v___x_641_;
goto v___jp_554_;
}
else
{
lean_object* v_a_642_; lean_object* v___x_644_; uint8_t v_isShared_645_; uint8_t v_isSharedCheck_659_; 
v_a_642_ = lean_ctor_get(v___x_640_, 0);
v_isSharedCheck_659_ = !lean_is_exclusive(v___x_640_);
if (v_isSharedCheck_659_ == 0)
{
v___x_644_ = v___x_640_;
v_isShared_645_ = v_isSharedCheck_659_;
goto v_resetjp_643_;
}
else
{
lean_inc(v_a_642_);
lean_dec(v___x_640_);
v___x_644_ = lean_box(0);
v_isShared_645_ = v_isSharedCheck_659_;
goto v_resetjp_643_;
}
v_resetjp_643_:
{
lean_object* v___x_646_; 
v___x_646_ = lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson(v_a_642_);
if (lean_obj_tag(v___x_646_) == 0)
{
lean_object* v_a_647_; lean_object* v___x_649_; uint8_t v_isShared_650_; uint8_t v_isSharedCheck_654_; 
lean_del_object(v___x_644_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_551_);
lean_dec_ref(v___x_550_);
lean_dec_ref(v___x_549_);
v_a_647_ = lean_ctor_get(v___x_646_, 0);
v_isSharedCheck_654_ = !lean_is_exclusive(v___x_646_);
if (v_isSharedCheck_654_ == 0)
{
v___x_649_ = v___x_646_;
v_isShared_650_ = v_isSharedCheck_654_;
goto v_resetjp_648_;
}
else
{
lean_inc(v_a_647_);
lean_dec(v___x_646_);
v___x_649_ = lean_box(0);
v_isShared_650_ = v_isSharedCheck_654_;
goto v_resetjp_648_;
}
v_resetjp_648_:
{
lean_object* v___x_652_; 
if (v_isShared_650_ == 0)
{
v___x_652_ = v___x_649_;
goto v_reusejp_651_;
}
else
{
lean_object* v_reuseFailAlloc_653_; 
v_reuseFailAlloc_653_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_653_, 0, v_a_647_);
v___x_652_ = v_reuseFailAlloc_653_;
goto v_reusejp_651_;
}
v_reusejp_651_:
{
return v___x_652_;
}
}
}
else
{
lean_object* v_a_655_; lean_object* v___x_657_; 
v_a_655_ = lean_ctor_get(v___x_646_, 0);
lean_inc(v_a_655_);
lean_dec_ref_known(v___x_646_, 1);
if (v_isShared_645_ == 0)
{
lean_ctor_set(v___x_644_, 0, v_a_655_);
v___x_657_ = v___x_644_;
goto v_reusejp_656_;
}
else
{
lean_object* v_reuseFailAlloc_658_; 
v_reuseFailAlloc_658_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_658_, 0, v_a_655_);
v___x_657_ = v_reuseFailAlloc_658_;
goto v_reusejp_656_;
}
v_reusejp_656_:
{
v_error_555_ = v___x_657_;
goto v___jp_554_;
}
}
}
}
v___jp_554_:
{
lean_object* v___x_556_; lean_object* v___x_557_; 
v___x_556_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5));
lean_inc(v_j_553_);
v___x_557_ = l_Lean_Json_getObjVal_x3f(v_j_553_, v___x_556_);
if (lean_obj_tag(v___x_557_) == 0)
{
lean_object* v_a_558_; lean_object* v___x_560_; uint8_t v_isShared_561_; uint8_t v_isSharedCheck_565_; 
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_551_);
lean_dec_ref(v___x_550_);
lean_dec_ref(v___x_549_);
v_a_558_ = lean_ctor_get(v___x_557_, 0);
v_isSharedCheck_565_ = !lean_is_exclusive(v___x_557_);
if (v_isSharedCheck_565_ == 0)
{
v___x_560_ = v___x_557_;
v_isShared_561_ = v_isSharedCheck_565_;
goto v_resetjp_559_;
}
else
{
lean_inc(v_a_558_);
lean_dec(v___x_557_);
v___x_560_ = lean_box(0);
v_isShared_561_ = v_isSharedCheck_565_;
goto v_resetjp_559_;
}
v_resetjp_559_:
{
lean_object* v___x_563_; 
if (v_isShared_561_ == 0)
{
v___x_563_ = v___x_560_;
goto v_reusejp_562_;
}
else
{
lean_object* v_reuseFailAlloc_564_; 
v_reuseFailAlloc_564_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_564_, 0, v_a_558_);
v___x_563_ = v_reuseFailAlloc_564_;
goto v_reusejp_562_;
}
v_reusejp_562_:
{
return v___x_563_;
}
}
}
else
{
lean_object* v_a_566_; lean_object* v___x_567_; 
v_a_566_ = lean_ctor_get(v___x_557_, 0);
lean_inc_n(v_a_566_, 2);
lean_dec_ref_known(v___x_557_, 1);
v___x_567_ = l_Lean_Json_getObj_x3f(v_a_566_);
if (lean_obj_tag(v___x_567_) == 0)
{
lean_object* v_a_568_; lean_object* v___x_570_; uint8_t v_isShared_571_; uint8_t v_isSharedCheck_575_; 
lean_dec(v_a_566_);
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_551_);
lean_dec_ref(v___x_550_);
lean_dec_ref(v___x_549_);
v_a_568_ = lean_ctor_get(v___x_567_, 0);
v_isSharedCheck_575_ = !lean_is_exclusive(v___x_567_);
if (v_isSharedCheck_575_ == 0)
{
v___x_570_ = v___x_567_;
v_isShared_571_ = v_isSharedCheck_575_;
goto v_resetjp_569_;
}
else
{
lean_inc(v_a_568_);
lean_dec(v___x_567_);
v___x_570_ = lean_box(0);
v_isShared_571_ = v_isSharedCheck_575_;
goto v_resetjp_569_;
}
v_resetjp_569_:
{
lean_object* v___x_573_; 
if (v_isShared_571_ == 0)
{
v___x_573_ = v___x_570_;
goto v_reusejp_572_;
}
else
{
lean_object* v_reuseFailAlloc_574_; 
v_reuseFailAlloc_574_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_574_, 0, v_a_568_);
v___x_573_ = v_reuseFailAlloc_574_;
goto v_reusejp_572_;
}
v_reusejp_572_:
{
return v___x_573_;
}
}
}
else
{
lean_object* v___x_576_; lean_object* v___x_577_; 
lean_dec_ref_known(v___x_567_, 1);
v___x_576_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0));
lean_inc(v_j_553_);
v___x_577_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_553_, v___x_549_, v___x_576_);
if (lean_obj_tag(v___x_577_) == 0)
{
lean_object* v_a_578_; lean_object* v___x_580_; uint8_t v_isShared_581_; uint8_t v_isSharedCheck_585_; 
lean_dec(v_a_566_);
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_551_);
lean_dec_ref(v___x_550_);
v_a_578_ = lean_ctor_get(v___x_577_, 0);
v_isSharedCheck_585_ = !lean_is_exclusive(v___x_577_);
if (v_isSharedCheck_585_ == 0)
{
v___x_580_ = v___x_577_;
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
else
{
lean_inc(v_a_578_);
lean_dec(v___x_577_);
v___x_580_ = lean_box(0);
v_isShared_581_ = v_isSharedCheck_585_;
goto v_resetjp_579_;
}
v_resetjp_579_:
{
lean_object* v___x_583_; 
if (v_isShared_581_ == 0)
{
v___x_583_ = v___x_580_;
goto v_reusejp_582_;
}
else
{
lean_object* v_reuseFailAlloc_584_; 
v_reuseFailAlloc_584_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_584_, 0, v_a_578_);
v___x_583_ = v_reuseFailAlloc_584_;
goto v_reusejp_582_;
}
v_reusejp_582_:
{
return v___x_583_;
}
}
}
else
{
lean_object* v_a_586_; lean_object* v___x_587_; lean_object* v___x_588_; 
v_a_586_ = lean_ctor_get(v___x_577_, 0);
lean_inc(v_a_586_);
lean_dec_ref_known(v___x_577_, 1);
v___x_587_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1));
lean_inc_ref(v___x_550_);
lean_inc(v_j_553_);
v___x_588_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_553_, v___x_550_, v___x_587_);
if (lean_obj_tag(v___x_588_) == 0)
{
lean_object* v_a_589_; lean_object* v___x_591_; uint8_t v_isShared_592_; uint8_t v_isSharedCheck_596_; 
lean_dec(v_a_586_);
lean_dec(v_a_566_);
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_551_);
lean_dec_ref(v___x_550_);
v_a_589_ = lean_ctor_get(v___x_588_, 0);
v_isSharedCheck_596_ = !lean_is_exclusive(v___x_588_);
if (v_isSharedCheck_596_ == 0)
{
v___x_591_ = v___x_588_;
v_isShared_592_ = v_isSharedCheck_596_;
goto v_resetjp_590_;
}
else
{
lean_inc(v_a_589_);
lean_dec(v___x_588_);
v___x_591_ = lean_box(0);
v_isShared_592_ = v_isSharedCheck_596_;
goto v_resetjp_590_;
}
v_resetjp_590_:
{
lean_object* v___x_594_; 
if (v_isShared_592_ == 0)
{
v___x_594_ = v___x_591_;
goto v_reusejp_593_;
}
else
{
lean_object* v_reuseFailAlloc_595_; 
v_reuseFailAlloc_595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_595_, 0, v_a_589_);
v___x_594_ = v_reuseFailAlloc_595_;
goto v_reusejp_593_;
}
v_reusejp_593_:
{
return v___x_594_;
}
}
}
else
{
lean_object* v_a_597_; lean_object* v___x_598_; lean_object* v___x_599_; 
v_a_597_ = lean_ctor_get(v___x_588_, 0);
lean_inc(v_a_597_);
lean_dec_ref_known(v___x_588_, 1);
v___x_598_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2));
lean_inc(v_j_553_);
v___x_599_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_553_, v___x_551_, v___x_598_);
if (lean_obj_tag(v___x_599_) == 0)
{
lean_object* v_a_600_; lean_object* v___x_602_; uint8_t v_isShared_603_; uint8_t v_isSharedCheck_607_; 
lean_dec(v_a_597_);
lean_dec(v_a_586_);
lean_dec(v_a_566_);
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
lean_dec_ref(v___x_550_);
v_a_600_ = lean_ctor_get(v___x_599_, 0);
v_isSharedCheck_607_ = !lean_is_exclusive(v___x_599_);
if (v_isSharedCheck_607_ == 0)
{
v___x_602_ = v___x_599_;
v_isShared_603_ = v_isSharedCheck_607_;
goto v_resetjp_601_;
}
else
{
lean_inc(v_a_600_);
lean_dec(v___x_599_);
v___x_602_ = lean_box(0);
v_isShared_603_ = v_isSharedCheck_607_;
goto v_resetjp_601_;
}
v_resetjp_601_:
{
lean_object* v___x_605_; 
if (v_isShared_603_ == 0)
{
v___x_605_ = v___x_602_;
goto v_reusejp_604_;
}
else
{
lean_object* v_reuseFailAlloc_606_; 
v_reuseFailAlloc_606_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_606_, 0, v_a_600_);
v___x_605_ = v_reuseFailAlloc_606_;
goto v_reusejp_604_;
}
v_reusejp_604_:
{
return v___x_605_;
}
}
}
else
{
lean_object* v_a_608_; lean_object* v___x_609_; lean_object* v___x_610_; 
v_a_608_ = lean_ctor_get(v___x_599_, 0);
lean_inc(v_a_608_);
lean_dec_ref_known(v___x_599_, 1);
v___x_609_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3));
lean_inc(v_j_553_);
v___x_610_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_553_, v___x_550_, v___x_609_);
if (lean_obj_tag(v___x_610_) == 0)
{
lean_object* v_a_611_; lean_object* v___x_613_; uint8_t v_isShared_614_; uint8_t v_isSharedCheck_618_; 
lean_dec(v_a_608_);
lean_dec(v_a_597_);
lean_dec(v_a_586_);
lean_dec(v_a_566_);
lean_dec(v_error_555_);
lean_dec(v_j_553_);
lean_dec_ref(v___x_552_);
v_a_611_ = lean_ctor_get(v___x_610_, 0);
v_isSharedCheck_618_ = !lean_is_exclusive(v___x_610_);
if (v_isSharedCheck_618_ == 0)
{
v___x_613_ = v___x_610_;
v_isShared_614_ = v_isSharedCheck_618_;
goto v_resetjp_612_;
}
else
{
lean_inc(v_a_611_);
lean_dec(v___x_610_);
v___x_613_ = lean_box(0);
v_isShared_614_ = v_isSharedCheck_618_;
goto v_resetjp_612_;
}
v_resetjp_612_:
{
lean_object* v___x_616_; 
if (v_isShared_614_ == 0)
{
v___x_616_ = v___x_613_;
goto v_reusejp_615_;
}
else
{
lean_object* v_reuseFailAlloc_617_; 
v_reuseFailAlloc_617_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_617_, 0, v_a_611_);
v___x_616_ = v_reuseFailAlloc_617_;
goto v_reusejp_615_;
}
v_reusejp_615_:
{
return v___x_616_;
}
}
}
else
{
lean_object* v_a_619_; lean_object* v___x_620_; lean_object* v___x_621_; 
v_a_619_ = lean_ctor_get(v___x_610_, 0);
lean_inc(v_a_619_);
lean_dec_ref_known(v___x_610_, 1);
v___x_620_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4));
v___x_621_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_553_, v___x_552_, v___x_620_);
if (lean_obj_tag(v___x_621_) == 0)
{
lean_object* v_a_622_; lean_object* v___x_624_; uint8_t v_isShared_625_; uint8_t v_isSharedCheck_629_; 
lean_dec(v_a_619_);
lean_dec(v_a_608_);
lean_dec(v_a_597_);
lean_dec(v_a_586_);
lean_dec(v_a_566_);
lean_dec(v_error_555_);
v_a_622_ = lean_ctor_get(v___x_621_, 0);
v_isSharedCheck_629_ = !lean_is_exclusive(v___x_621_);
if (v_isSharedCheck_629_ == 0)
{
v___x_624_ = v___x_621_;
v_isShared_625_ = v_isSharedCheck_629_;
goto v_resetjp_623_;
}
else
{
lean_inc(v_a_622_);
lean_dec(v___x_621_);
v___x_624_ = lean_box(0);
v_isShared_625_ = v_isSharedCheck_629_;
goto v_resetjp_623_;
}
v_resetjp_623_:
{
lean_object* v___x_627_; 
if (v_isShared_625_ == 0)
{
v___x_627_ = v___x_624_;
goto v_reusejp_626_;
}
else
{
lean_object* v_reuseFailAlloc_628_; 
v_reuseFailAlloc_628_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_628_, 0, v_a_622_);
v___x_627_ = v_reuseFailAlloc_628_;
goto v_reusejp_626_;
}
v_reusejp_626_:
{
return v___x_627_;
}
}
}
else
{
lean_object* v_a_630_; lean_object* v___x_632_; uint8_t v_isShared_633_; uint8_t v_isSharedCheck_638_; 
v_a_630_ = lean_ctor_get(v___x_621_, 0);
v_isSharedCheck_638_ = !lean_is_exclusive(v___x_621_);
if (v_isSharedCheck_638_ == 0)
{
v___x_632_ = v___x_621_;
v_isShared_633_ = v_isSharedCheck_638_;
goto v_resetjp_631_;
}
else
{
lean_inc(v_a_630_);
lean_dec(v___x_621_);
v___x_632_ = lean_box(0);
v_isShared_633_ = v_isSharedCheck_638_;
goto v_resetjp_631_;
}
v_resetjp_631_:
{
lean_object* v___x_634_; lean_object* v___x_636_; 
v___x_634_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_634_, 0, v_a_586_);
lean_ctor_set(v___x_634_, 1, v_a_597_);
lean_ctor_set(v___x_634_, 2, v_a_608_);
lean_ctor_set(v___x_634_, 3, v_a_619_);
lean_ctor_set(v___x_634_, 4, v_a_630_);
lean_ctor_set(v___x_634_, 5, v_error_555_);
lean_ctor_set(v___x_634_, 6, v_a_566_);
if (v_isShared_633_ == 0)
{
lean_ctor_set(v___x_632_, 0, v___x_634_);
v___x_636_ = v___x_632_;
goto v_reusejp_635_;
}
else
{
lean_object* v_reuseFailAlloc_637_; 
v_reuseFailAlloc_637_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_637_, 0, v___x_634_);
v___x_636_ = v_reuseFailAlloc_637_;
goto v_reusejp_635_;
}
v_reusejp_635_:
{
return v___x_636_;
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
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8(size_t v_sz_673_, size_t v_i_674_, lean_object* v_bs_675_){
_start:
{
uint8_t v___x_676_; 
v___x_676_ = lean_usize_dec_lt(v_i_674_, v_sz_673_);
if (v___x_676_ == 0)
{
lean_object* v___x_677_; 
v___x_677_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_677_, 0, v_bs_675_);
return v___x_677_;
}
else
{
lean_object* v_v_678_; lean_object* v___x_679_; 
v_v_678_ = lean_array_uget_borrowed(v_bs_675_, v_i_674_);
lean_inc(v_v_678_);
v___x_679_ = lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonSkipped_fromJson(v_v_678_);
if (lean_obj_tag(v___x_679_) == 0)
{
lean_object* v_a_680_; lean_object* v___x_682_; uint8_t v_isShared_683_; uint8_t v_isSharedCheck_687_; 
lean_dec_ref(v_bs_675_);
v_a_680_ = lean_ctor_get(v___x_679_, 0);
v_isSharedCheck_687_ = !lean_is_exclusive(v___x_679_);
if (v_isSharedCheck_687_ == 0)
{
v___x_682_ = v___x_679_;
v_isShared_683_ = v_isSharedCheck_687_;
goto v_resetjp_681_;
}
else
{
lean_inc(v_a_680_);
lean_dec(v___x_679_);
v___x_682_ = lean_box(0);
v_isShared_683_ = v_isSharedCheck_687_;
goto v_resetjp_681_;
}
v_resetjp_681_:
{
lean_object* v___x_685_; 
if (v_isShared_683_ == 0)
{
v___x_685_ = v___x_682_;
goto v_reusejp_684_;
}
else
{
lean_object* v_reuseFailAlloc_686_; 
v_reuseFailAlloc_686_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_686_, 0, v_a_680_);
v___x_685_ = v_reuseFailAlloc_686_;
goto v_reusejp_684_;
}
v_reusejp_684_:
{
return v___x_685_;
}
}
}
else
{
lean_object* v_a_688_; lean_object* v___x_689_; lean_object* v_bs_x27_690_; size_t v___x_691_; size_t v___x_692_; lean_object* v___x_693_; 
v_a_688_ = lean_ctor_get(v___x_679_, 0);
lean_inc(v_a_688_);
lean_dec_ref_known(v___x_679_, 1);
v___x_689_ = lean_unsigned_to_nat(0u);
v_bs_x27_690_ = lean_array_uset(v_bs_675_, v_i_674_, v___x_689_);
v___x_691_ = ((size_t)1ULL);
v___x_692_ = lean_usize_add(v_i_674_, v___x_691_);
v___x_693_ = lean_array_uset(v_bs_x27_690_, v_i_674_, v_a_688_);
v_i_674_ = v___x_692_;
v_bs_675_ = v___x_693_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8___boxed(lean_object* v_sz_695_, lean_object* v_i_696_, lean_object* v_bs_697_){
_start:
{
size_t v_sz_boxed_698_; size_t v_i_boxed_699_; lean_object* v_res_700_; 
v_sz_boxed_698_ = lean_unbox_usize(v_sz_695_);
lean_dec(v_sz_695_);
v_i_boxed_699_ = lean_unbox_usize(v_i_696_);
lean_dec(v_i_696_);
v_res_700_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8(v_sz_boxed_698_, v_i_boxed_699_, v_bs_697_);
return v_res_700_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5(lean_object* v_x_703_){
_start:
{
if (lean_obj_tag(v_x_703_) == 4)
{
lean_object* v_elems_704_; size_t v_sz_705_; size_t v___x_706_; lean_object* v___x_707_; 
v_elems_704_ = lean_ctor_get(v_x_703_, 0);
lean_inc_ref(v_elems_704_);
lean_dec_ref_known(v_x_703_, 1);
v_sz_705_ = lean_array_size(v_elems_704_);
v___x_706_ = ((size_t)0ULL);
v___x_707_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5_spec__8(v_sz_705_, v___x_706_, v_elems_704_);
return v___x_707_;
}
else
{
lean_object* v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; lean_object* v___x_712_; lean_object* v___x_713_; lean_object* v___x_714_; 
v___x_708_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0));
v___x_709_ = lean_unsigned_to_nat(80u);
v___x_710_ = l_Lean_Json_pretty(v_x_703_, v___x_709_);
v___x_711_ = lean_string_append(v___x_708_, v___x_710_);
lean_dec_ref(v___x_710_);
v___x_712_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1));
v___x_713_ = lean_string_append(v___x_711_, v___x_712_);
v___x_714_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_714_, 0, v___x_713_);
return v___x_714_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2(lean_object* v_j_715_, lean_object* v_k_716_){
_start:
{
lean_object* v___x_717_; lean_object* v___x_718_; 
v___x_717_ = l_Lean_Json_getObjValD(v_j_715_, v_k_716_);
v___x_718_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5(v___x_717_);
return v___x_718_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2___boxed(lean_object* v_j_719_, lean_object* v_k_720_){
_start:
{
lean_object* v_res_721_; 
v_res_721_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2(v_j_719_, v_k_720_);
lean_dec_ref(v_k_720_);
return v_res_721_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5(size_t v_sz_722_, size_t v_i_723_, lean_object* v_bs_724_){
_start:
{
uint8_t v___x_725_; 
v___x_725_ = lean_usize_dec_lt(v_i_723_, v_sz_722_);
if (v___x_725_ == 0)
{
lean_object* v___x_726_; 
v___x_726_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_726_, 0, v_bs_724_);
return v___x_726_;
}
else
{
lean_object* v_v_727_; lean_object* v___x_728_; 
v_v_727_ = lean_array_uget_borrowed(v_bs_724_, v_i_723_);
lean_inc(v_v_727_);
v___x_728_ = lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson(v_v_727_);
if (lean_obj_tag(v___x_728_) == 0)
{
lean_object* v_a_729_; lean_object* v___x_731_; uint8_t v_isShared_732_; uint8_t v_isSharedCheck_736_; 
lean_dec_ref(v_bs_724_);
v_a_729_ = lean_ctor_get(v___x_728_, 0);
v_isSharedCheck_736_ = !lean_is_exclusive(v___x_728_);
if (v_isSharedCheck_736_ == 0)
{
v___x_731_ = v___x_728_;
v_isShared_732_ = v_isSharedCheck_736_;
goto v_resetjp_730_;
}
else
{
lean_inc(v_a_729_);
lean_dec(v___x_728_);
v___x_731_ = lean_box(0);
v_isShared_732_ = v_isSharedCheck_736_;
goto v_resetjp_730_;
}
v_resetjp_730_:
{
lean_object* v___x_734_; 
if (v_isShared_732_ == 0)
{
v___x_734_ = v___x_731_;
goto v_reusejp_733_;
}
else
{
lean_object* v_reuseFailAlloc_735_; 
v_reuseFailAlloc_735_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_735_, 0, v_a_729_);
v___x_734_ = v_reuseFailAlloc_735_;
goto v_reusejp_733_;
}
v_reusejp_733_:
{
return v___x_734_;
}
}
}
else
{
lean_object* v_a_737_; lean_object* v___x_738_; lean_object* v_bs_x27_739_; size_t v___x_740_; size_t v___x_741_; lean_object* v___x_742_; 
v_a_737_ = lean_ctor_get(v___x_728_, 0);
lean_inc(v_a_737_);
lean_dec_ref_known(v___x_728_, 1);
v___x_738_ = lean_unsigned_to_nat(0u);
v_bs_x27_739_ = lean_array_uset(v_bs_724_, v_i_723_, v___x_738_);
v___x_740_ = ((size_t)1ULL);
v___x_741_ = lean_usize_add(v_i_723_, v___x_740_);
v___x_742_ = lean_array_uset(v_bs_x27_739_, v_i_723_, v_a_737_);
v_i_723_ = v___x_741_;
v_bs_724_ = v___x_742_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5___boxed(lean_object* v_sz_744_, lean_object* v_i_745_, lean_object* v_bs_746_){
_start:
{
size_t v_sz_boxed_747_; size_t v_i_boxed_748_; lean_object* v_res_749_; 
v_sz_boxed_747_ = lean_unbox_usize(v_sz_744_);
lean_dec(v_sz_744_);
v_i_boxed_748_ = lean_unbox_usize(v_i_745_);
lean_dec(v_i_745_);
v_res_749_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5(v_sz_boxed_747_, v_i_boxed_748_, v_bs_746_);
return v_res_749_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3(lean_object* v_x_750_){
_start:
{
if (lean_obj_tag(v_x_750_) == 4)
{
lean_object* v_elems_751_; size_t v_sz_752_; size_t v___x_753_; lean_object* v___x_754_; 
v_elems_751_ = lean_ctor_get(v_x_750_, 0);
lean_inc_ref(v_elems_751_);
lean_dec_ref_known(v_x_750_, 1);
v_sz_752_ = lean_array_size(v_elems_751_);
v___x_753_ = ((size_t)0ULL);
v___x_754_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3_spec__5(v_sz_752_, v___x_753_, v_elems_751_);
return v___x_754_;
}
else
{
lean_object* v___x_755_; lean_object* v___x_756_; lean_object* v___x_757_; lean_object* v___x_758_; lean_object* v___x_759_; lean_object* v___x_760_; lean_object* v___x_761_; 
v___x_755_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0));
v___x_756_ = lean_unsigned_to_nat(80u);
v___x_757_ = l_Lean_Json_pretty(v_x_750_, v___x_756_);
v___x_758_ = lean_string_append(v___x_755_, v___x_757_);
lean_dec_ref(v___x_757_);
v___x_759_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1));
v___x_760_ = lean_string_append(v___x_758_, v___x_759_);
v___x_761_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_761_, 0, v___x_760_);
return v___x_761_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1(lean_object* v_j_762_, lean_object* v_k_763_){
_start:
{
lean_object* v___x_764_; lean_object* v___x_765_; 
v___x_764_ = l_Lean_Json_getObjValD(v_j_762_, v_k_763_);
v___x_765_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1_spec__3(v___x_764_);
return v___x_765_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1___boxed(lean_object* v_j_766_, lean_object* v_k_767_){
_start:
{
lean_object* v_res_768_; 
v_res_768_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1(v_j_766_, v_k_767_);
lean_dec_ref(v_k_767_);
return v_res_768_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2(size_t v_sz_769_, size_t v_i_770_, lean_object* v_bs_771_){
_start:
{
uint8_t v___x_772_; 
v___x_772_ = lean_usize_dec_lt(v_i_770_, v_sz_769_);
if (v___x_772_ == 0)
{
lean_object* v___x_773_; 
v___x_773_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_773_, 0, v_bs_771_);
return v___x_773_;
}
else
{
lean_object* v_v_774_; lean_object* v___x_775_; 
v_v_774_ = lean_array_uget_borrowed(v_bs_771_, v_i_770_);
lean_inc(v_v_774_);
v___x_775_ = l_Lean_Json_getStr_x3f(v_v_774_);
if (lean_obj_tag(v___x_775_) == 0)
{
lean_object* v_a_776_; lean_object* v___x_778_; uint8_t v_isShared_779_; uint8_t v_isSharedCheck_783_; 
lean_dec_ref(v_bs_771_);
v_a_776_ = lean_ctor_get(v___x_775_, 0);
v_isSharedCheck_783_ = !lean_is_exclusive(v___x_775_);
if (v_isSharedCheck_783_ == 0)
{
v___x_778_ = v___x_775_;
v_isShared_779_ = v_isSharedCheck_783_;
goto v_resetjp_777_;
}
else
{
lean_inc(v_a_776_);
lean_dec(v___x_775_);
v___x_778_ = lean_box(0);
v_isShared_779_ = v_isSharedCheck_783_;
goto v_resetjp_777_;
}
v_resetjp_777_:
{
lean_object* v___x_781_; 
if (v_isShared_779_ == 0)
{
v___x_781_ = v___x_778_;
goto v_reusejp_780_;
}
else
{
lean_object* v_reuseFailAlloc_782_; 
v_reuseFailAlloc_782_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_782_, 0, v_a_776_);
v___x_781_ = v_reuseFailAlloc_782_;
goto v_reusejp_780_;
}
v_reusejp_780_:
{
return v___x_781_;
}
}
}
else
{
lean_object* v_a_784_; lean_object* v___x_785_; lean_object* v_bs_x27_786_; size_t v___x_787_; size_t v___x_788_; lean_object* v___x_789_; 
v_a_784_ = lean_ctor_get(v___x_775_, 0);
lean_inc(v_a_784_);
lean_dec_ref_known(v___x_775_, 1);
v___x_785_ = lean_unsigned_to_nat(0u);
v_bs_x27_786_ = lean_array_uset(v_bs_771_, v_i_770_, v___x_785_);
v___x_787_ = ((size_t)1ULL);
v___x_788_ = lean_usize_add(v_i_770_, v___x_787_);
v___x_789_ = lean_array_uset(v_bs_x27_786_, v_i_770_, v_a_784_);
v_i_770_ = v___x_788_;
v_bs_771_ = v___x_789_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2___boxed(lean_object* v_sz_791_, lean_object* v_i_792_, lean_object* v_bs_793_){
_start:
{
size_t v_sz_boxed_794_; size_t v_i_boxed_795_; lean_object* v_res_796_; 
v_sz_boxed_794_ = lean_unbox_usize(v_sz_791_);
lean_dec(v_sz_791_);
v_i_boxed_795_ = lean_unbox_usize(v_i_792_);
lean_dec(v_i_792_);
v_res_796_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2(v_sz_boxed_794_, v_i_boxed_795_, v_bs_793_);
return v_res_796_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1(lean_object* v_x_797_){
_start:
{
if (lean_obj_tag(v_x_797_) == 4)
{
lean_object* v_elems_798_; size_t v_sz_799_; size_t v___x_800_; lean_object* v___x_801_; 
v_elems_798_ = lean_ctor_get(v_x_797_, 0);
lean_inc_ref(v_elems_798_);
lean_dec_ref_known(v_x_797_, 1);
v_sz_799_ = lean_array_size(v_elems_798_);
v___x_800_ = ((size_t)0ULL);
v___x_801_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1_spec__2(v_sz_799_, v___x_800_, v_elems_798_);
return v___x_801_;
}
else
{
lean_object* v___x_802_; lean_object* v___x_803_; lean_object* v___x_804_; lean_object* v___x_805_; lean_object* v___x_806_; lean_object* v___x_807_; lean_object* v___x_808_; 
v___x_802_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0));
v___x_803_ = lean_unsigned_to_nat(80u);
v___x_804_ = l_Lean_Json_pretty(v_x_797_, v___x_803_);
v___x_805_ = lean_string_append(v___x_802_, v___x_804_);
lean_dec_ref(v___x_804_);
v___x_806_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1));
v___x_807_ = lean_string_append(v___x_805_, v___x_806_);
v___x_808_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_808_, 0, v___x_807_);
return v___x_808_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(lean_object* v_j_809_, lean_object* v_k_810_){
_start:
{
lean_object* v___x_811_; lean_object* v___x_812_; 
v___x_811_ = l_Lean_Json_getObjValD(v_j_809_, v_k_810_);
v___x_812_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1(v___x_811_);
return v___x_812_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0___boxed(lean_object* v_j_813_, lean_object* v_k_814_){
_start:
{
lean_object* v_res_815_; 
v_res_815_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(v_j_813_, v_k_814_);
lean_dec_ref(v_k_814_);
return v_res_815_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3(size_t v_sz_816_, size_t v_i_817_, lean_object* v_bs_818_){
_start:
{
uint8_t v___x_819_; 
v___x_819_ = lean_usize_dec_lt(v_i_817_, v_sz_816_);
if (v___x_819_ == 0)
{
lean_object* v___x_820_; 
v___x_820_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_820_, 0, v_bs_818_);
return v___x_820_;
}
else
{
lean_object* v_v_821_; lean_object* v___x_822_; lean_object* v_bs_x27_823_; lean_object* v_error_825_; lean_object* v___x_906_; lean_object* v___x_907_; 
v_v_821_ = lean_array_uget(v_bs_818_, v_i_817_);
v___x_822_ = lean_unsigned_to_nat(0u);
v_bs_x27_823_ = lean_array_uset(v_bs_818_, v_i_817_, v___x_822_);
v___x_906_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6));
lean_inc(v_v_821_);
v___x_907_ = l_Lean_Json_getObjVal_x3f(v_v_821_, v___x_906_);
if (lean_obj_tag(v___x_907_) == 0)
{
lean_object* v___x_908_; 
lean_dec_ref_known(v___x_907_, 1);
v___x_908_ = lean_box(0);
v_error_825_ = v___x_908_;
goto v___jp_824_;
}
else
{
lean_object* v_a_909_; lean_object* v___x_911_; uint8_t v_isShared_912_; uint8_t v_isSharedCheck_926_; 
v_a_909_ = lean_ctor_get(v___x_907_, 0);
v_isSharedCheck_926_ = !lean_is_exclusive(v___x_907_);
if (v_isSharedCheck_926_ == 0)
{
v___x_911_ = v___x_907_;
v_isShared_912_ = v_isSharedCheck_926_;
goto v_resetjp_910_;
}
else
{
lean_inc(v_a_909_);
lean_dec(v___x_907_);
v___x_911_ = lean_box(0);
v_isShared_912_ = v_isSharedCheck_926_;
goto v_resetjp_910_;
}
v_resetjp_910_:
{
lean_object* v___x_913_; 
v___x_913_ = lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFailure_fromJson(v_a_909_);
if (lean_obj_tag(v___x_913_) == 0)
{
lean_object* v_a_914_; lean_object* v___x_916_; uint8_t v_isShared_917_; uint8_t v_isSharedCheck_921_; 
lean_del_object(v___x_911_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_914_ = lean_ctor_get(v___x_913_, 0);
v_isSharedCheck_921_ = !lean_is_exclusive(v___x_913_);
if (v_isSharedCheck_921_ == 0)
{
v___x_916_ = v___x_913_;
v_isShared_917_ = v_isSharedCheck_921_;
goto v_resetjp_915_;
}
else
{
lean_inc(v_a_914_);
lean_dec(v___x_913_);
v___x_916_ = lean_box(0);
v_isShared_917_ = v_isSharedCheck_921_;
goto v_resetjp_915_;
}
v_resetjp_915_:
{
lean_object* v___x_919_; 
if (v_isShared_917_ == 0)
{
v___x_919_ = v___x_916_;
goto v_reusejp_918_;
}
else
{
lean_object* v_reuseFailAlloc_920_; 
v_reuseFailAlloc_920_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_920_, 0, v_a_914_);
v___x_919_ = v_reuseFailAlloc_920_;
goto v_reusejp_918_;
}
v_reusejp_918_:
{
return v___x_919_;
}
}
}
else
{
lean_object* v_a_922_; lean_object* v___x_924_; 
v_a_922_ = lean_ctor_get(v___x_913_, 0);
lean_inc(v_a_922_);
lean_dec_ref_known(v___x_913_, 1);
if (v_isShared_912_ == 0)
{
lean_ctor_set(v___x_911_, 0, v_a_922_);
v___x_924_ = v___x_911_;
goto v_reusejp_923_;
}
else
{
lean_object* v_reuseFailAlloc_925_; 
v_reuseFailAlloc_925_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_925_, 0, v_a_922_);
v___x_924_ = v_reuseFailAlloc_925_;
goto v_reusejp_923_;
}
v_reusejp_923_:
{
v_error_825_ = v___x_924_;
goto v___jp_824_;
}
}
}
}
v___jp_824_:
{
lean_object* v___x_826_; lean_object* v___x_827_; 
v___x_826_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5));
lean_inc(v_v_821_);
v___x_827_ = l_Lean_Json_getObjVal_x3f(v_v_821_, v___x_826_);
if (lean_obj_tag(v___x_827_) == 0)
{
lean_object* v_a_828_; lean_object* v___x_830_; uint8_t v_isShared_831_; uint8_t v_isSharedCheck_835_; 
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_828_ = lean_ctor_get(v___x_827_, 0);
v_isSharedCheck_835_ = !lean_is_exclusive(v___x_827_);
if (v_isSharedCheck_835_ == 0)
{
v___x_830_ = v___x_827_;
v_isShared_831_ = v_isSharedCheck_835_;
goto v_resetjp_829_;
}
else
{
lean_inc(v_a_828_);
lean_dec(v___x_827_);
v___x_830_ = lean_box(0);
v_isShared_831_ = v_isSharedCheck_835_;
goto v_resetjp_829_;
}
v_resetjp_829_:
{
lean_object* v___x_833_; 
if (v_isShared_831_ == 0)
{
v___x_833_ = v___x_830_;
goto v_reusejp_832_;
}
else
{
lean_object* v_reuseFailAlloc_834_; 
v_reuseFailAlloc_834_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_834_, 0, v_a_828_);
v___x_833_ = v_reuseFailAlloc_834_;
goto v_reusejp_832_;
}
v_reusejp_832_:
{
return v___x_833_;
}
}
}
else
{
lean_object* v_a_836_; lean_object* v___x_837_; 
v_a_836_ = lean_ctor_get(v___x_827_, 0);
lean_inc_n(v_a_836_, 2);
lean_dec_ref_known(v___x_827_, 1);
v___x_837_ = l_Lean_Json_getObj_x3f(v_a_836_);
if (lean_obj_tag(v___x_837_) == 0)
{
lean_object* v_a_838_; lean_object* v___x_840_; uint8_t v_isShared_841_; uint8_t v_isSharedCheck_845_; 
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_838_ = lean_ctor_get(v___x_837_, 0);
v_isSharedCheck_845_ = !lean_is_exclusive(v___x_837_);
if (v_isSharedCheck_845_ == 0)
{
v___x_840_ = v___x_837_;
v_isShared_841_ = v_isSharedCheck_845_;
goto v_resetjp_839_;
}
else
{
lean_inc(v_a_838_);
lean_dec(v___x_837_);
v___x_840_ = lean_box(0);
v_isShared_841_ = v_isSharedCheck_845_;
goto v_resetjp_839_;
}
v_resetjp_839_:
{
lean_object* v___x_843_; 
if (v_isShared_841_ == 0)
{
v___x_843_ = v___x_840_;
goto v_reusejp_842_;
}
else
{
lean_object* v_reuseFailAlloc_844_; 
v_reuseFailAlloc_844_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_844_, 0, v_a_838_);
v___x_843_ = v_reuseFailAlloc_844_;
goto v_reusejp_842_;
}
v_reusejp_842_:
{
return v___x_843_;
}
}
}
else
{
lean_object* v___x_846_; lean_object* v___x_847_; 
lean_dec_ref_known(v___x_837_, 1);
v___x_846_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0));
lean_inc(v_v_821_);
v___x_847_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_821_, v___x_846_);
if (lean_obj_tag(v___x_847_) == 0)
{
lean_object* v_a_848_; lean_object* v___x_850_; uint8_t v_isShared_851_; uint8_t v_isSharedCheck_855_; 
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_848_ = lean_ctor_get(v___x_847_, 0);
v_isSharedCheck_855_ = !lean_is_exclusive(v___x_847_);
if (v_isSharedCheck_855_ == 0)
{
v___x_850_ = v___x_847_;
v_isShared_851_ = v_isSharedCheck_855_;
goto v_resetjp_849_;
}
else
{
lean_inc(v_a_848_);
lean_dec(v___x_847_);
v___x_850_ = lean_box(0);
v_isShared_851_ = v_isSharedCheck_855_;
goto v_resetjp_849_;
}
v_resetjp_849_:
{
lean_object* v___x_853_; 
if (v_isShared_851_ == 0)
{
v___x_853_ = v___x_850_;
goto v_reusejp_852_;
}
else
{
lean_object* v_reuseFailAlloc_854_; 
v_reuseFailAlloc_854_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_854_, 0, v_a_848_);
v___x_853_ = v_reuseFailAlloc_854_;
goto v_reusejp_852_;
}
v_reusejp_852_:
{
return v___x_853_;
}
}
}
else
{
lean_object* v_a_856_; lean_object* v___x_857_; lean_object* v___x_858_; 
v_a_856_ = lean_ctor_get(v___x_847_, 0);
lean_inc(v_a_856_);
lean_dec_ref_known(v___x_847_, 1);
v___x_857_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1));
lean_inc(v_v_821_);
v___x_858_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(v_v_821_, v___x_857_);
if (lean_obj_tag(v___x_858_) == 0)
{
lean_object* v_a_859_; lean_object* v___x_861_; uint8_t v_isShared_862_; uint8_t v_isSharedCheck_866_; 
lean_dec(v_a_856_);
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_859_ = lean_ctor_get(v___x_858_, 0);
v_isSharedCheck_866_ = !lean_is_exclusive(v___x_858_);
if (v_isSharedCheck_866_ == 0)
{
v___x_861_ = v___x_858_;
v_isShared_862_ = v_isSharedCheck_866_;
goto v_resetjp_860_;
}
else
{
lean_inc(v_a_859_);
lean_dec(v___x_858_);
v___x_861_ = lean_box(0);
v_isShared_862_ = v_isSharedCheck_866_;
goto v_resetjp_860_;
}
v_resetjp_860_:
{
lean_object* v___x_864_; 
if (v_isShared_862_ == 0)
{
v___x_864_ = v___x_861_;
goto v_reusejp_863_;
}
else
{
lean_object* v_reuseFailAlloc_865_; 
v_reuseFailAlloc_865_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_865_, 0, v_a_859_);
v___x_864_ = v_reuseFailAlloc_865_;
goto v_reusejp_863_;
}
v_reusejp_863_:
{
return v___x_864_;
}
}
}
else
{
lean_object* v_a_867_; lean_object* v___x_868_; lean_object* v___x_869_; 
v_a_867_ = lean_ctor_get(v___x_858_, 0);
lean_inc(v_a_867_);
lean_dec_ref_known(v___x_858_, 1);
v___x_868_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2));
lean_inc(v_v_821_);
v___x_869_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__1(v_v_821_, v___x_868_);
if (lean_obj_tag(v___x_869_) == 0)
{
lean_object* v_a_870_; lean_object* v___x_872_; uint8_t v_isShared_873_; uint8_t v_isSharedCheck_877_; 
lean_dec(v_a_867_);
lean_dec(v_a_856_);
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_870_ = lean_ctor_get(v___x_869_, 0);
v_isSharedCheck_877_ = !lean_is_exclusive(v___x_869_);
if (v_isSharedCheck_877_ == 0)
{
v___x_872_ = v___x_869_;
v_isShared_873_ = v_isSharedCheck_877_;
goto v_resetjp_871_;
}
else
{
lean_inc(v_a_870_);
lean_dec(v___x_869_);
v___x_872_ = lean_box(0);
v_isShared_873_ = v_isSharedCheck_877_;
goto v_resetjp_871_;
}
v_resetjp_871_:
{
lean_object* v___x_875_; 
if (v_isShared_873_ == 0)
{
v___x_875_ = v___x_872_;
goto v_reusejp_874_;
}
else
{
lean_object* v_reuseFailAlloc_876_; 
v_reuseFailAlloc_876_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_876_, 0, v_a_870_);
v___x_875_ = v_reuseFailAlloc_876_;
goto v_reusejp_874_;
}
v_reusejp_874_:
{
return v___x_875_;
}
}
}
else
{
lean_object* v_a_878_; lean_object* v___x_879_; lean_object* v___x_880_; 
v_a_878_ = lean_ctor_get(v___x_869_, 0);
lean_inc(v_a_878_);
lean_dec_ref_known(v___x_869_, 1);
v___x_879_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3));
lean_inc(v_v_821_);
v___x_880_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(v_v_821_, v___x_879_);
if (lean_obj_tag(v___x_880_) == 0)
{
lean_object* v_a_881_; lean_object* v___x_883_; uint8_t v_isShared_884_; uint8_t v_isSharedCheck_888_; 
lean_dec(v_a_878_);
lean_dec(v_a_867_);
lean_dec(v_a_856_);
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
lean_dec(v_v_821_);
v_a_881_ = lean_ctor_get(v___x_880_, 0);
v_isSharedCheck_888_ = !lean_is_exclusive(v___x_880_);
if (v_isSharedCheck_888_ == 0)
{
v___x_883_ = v___x_880_;
v_isShared_884_ = v_isSharedCheck_888_;
goto v_resetjp_882_;
}
else
{
lean_inc(v_a_881_);
lean_dec(v___x_880_);
v___x_883_ = lean_box(0);
v_isShared_884_ = v_isSharedCheck_888_;
goto v_resetjp_882_;
}
v_resetjp_882_:
{
lean_object* v___x_886_; 
if (v_isShared_884_ == 0)
{
v___x_886_ = v___x_883_;
goto v_reusejp_885_;
}
else
{
lean_object* v_reuseFailAlloc_887_; 
v_reuseFailAlloc_887_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_887_, 0, v_a_881_);
v___x_886_ = v_reuseFailAlloc_887_;
goto v_reusejp_885_;
}
v_reusejp_885_:
{
return v___x_886_;
}
}
}
else
{
lean_object* v_a_889_; lean_object* v___x_890_; lean_object* v___x_891_; 
v_a_889_ = lean_ctor_get(v___x_880_, 0);
lean_inc(v_a_889_);
lean_dec_ref_known(v___x_880_, 1);
v___x_890_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4));
v___x_891_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2(v_v_821_, v___x_890_);
if (lean_obj_tag(v___x_891_) == 0)
{
lean_object* v_a_892_; lean_object* v___x_894_; uint8_t v_isShared_895_; uint8_t v_isSharedCheck_899_; 
lean_dec(v_a_889_);
lean_dec(v_a_878_);
lean_dec(v_a_867_);
lean_dec(v_a_856_);
lean_dec(v_a_836_);
lean_dec(v_error_825_);
lean_dec_ref(v_bs_x27_823_);
v_a_892_ = lean_ctor_get(v___x_891_, 0);
v_isSharedCheck_899_ = !lean_is_exclusive(v___x_891_);
if (v_isSharedCheck_899_ == 0)
{
v___x_894_ = v___x_891_;
v_isShared_895_ = v_isSharedCheck_899_;
goto v_resetjp_893_;
}
else
{
lean_inc(v_a_892_);
lean_dec(v___x_891_);
v___x_894_ = lean_box(0);
v_isShared_895_ = v_isSharedCheck_899_;
goto v_resetjp_893_;
}
v_resetjp_893_:
{
lean_object* v___x_897_; 
if (v_isShared_895_ == 0)
{
v___x_897_ = v___x_894_;
goto v_reusejp_896_;
}
else
{
lean_object* v_reuseFailAlloc_898_; 
v_reuseFailAlloc_898_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_898_, 0, v_a_892_);
v___x_897_ = v_reuseFailAlloc_898_;
goto v_reusejp_896_;
}
v_reusejp_896_:
{
return v___x_897_;
}
}
}
else
{
lean_object* v_a_900_; lean_object* v___x_901_; size_t v___x_902_; size_t v___x_903_; lean_object* v___x_904_; 
v_a_900_ = lean_ctor_get(v___x_891_, 0);
lean_inc(v_a_900_);
lean_dec_ref_known(v___x_891_, 1);
v___x_901_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_901_, 0, v_a_856_);
lean_ctor_set(v___x_901_, 1, v_a_867_);
lean_ctor_set(v___x_901_, 2, v_a_878_);
lean_ctor_set(v___x_901_, 3, v_a_889_);
lean_ctor_set(v___x_901_, 4, v_a_900_);
lean_ctor_set(v___x_901_, 5, v_error_825_);
lean_ctor_set(v___x_901_, 6, v_a_836_);
v___x_902_ = ((size_t)1ULL);
v___x_903_ = lean_usize_add(v_i_817_, v___x_902_);
v___x_904_ = lean_array_uset(v_bs_x27_823_, v_i_817_, v___x_901_);
v_i_817_ = v___x_903_;
v_bs_818_ = v___x_904_;
goto _start;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3___boxed(lean_object* v_sz_927_, lean_object* v_i_928_, lean_object* v_bs_929_){
_start:
{
size_t v_sz_boxed_930_; size_t v_i_boxed_931_; lean_object* v_res_932_; 
v_sz_boxed_930_ = lean_unbox_usize(v_sz_927_);
lean_dec(v_sz_927_);
v_i_boxed_931_ = lean_unbox_usize(v_i_928_);
lean_dec(v_i_928_);
v_res_932_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3(v_sz_boxed_930_, v_i_boxed_931_, v_bs_929_);
return v_res_932_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0(lean_object* v_x_933_){
_start:
{
if (lean_obj_tag(v_x_933_) == 4)
{
lean_object* v_elems_934_; size_t v_sz_935_; size_t v___x_936_; lean_object* v___x_937_; 
v_elems_934_ = lean_ctor_get(v_x_933_, 0);
lean_inc_ref(v_elems_934_);
lean_dec_ref_known(v_x_933_, 1);
v_sz_935_ = lean_array_size(v_elems_934_);
v___x_936_ = ((size_t)0ULL);
v___x_937_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__3(v_sz_935_, v___x_936_, v_elems_934_);
return v___x_937_;
}
else
{
lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v___x_940_; lean_object* v___x_941_; lean_object* v___x_942_; lean_object* v___x_943_; lean_object* v___x_944_; 
v___x_938_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__0));
v___x_939_ = lean_unsigned_to_nat(80u);
v___x_940_ = l_Lean_Json_pretty(v_x_933_, v___x_939_);
v___x_941_ = lean_string_append(v___x_938_, v___x_940_);
lean_dec_ref(v___x_940_);
v___x_942_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__2_spec__5___closed__1));
v___x_943_ = lean_string_append(v___x_941_, v___x_942_);
v___x_944_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_944_, 0, v___x_943_);
return v___x_944_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readSummaries(lean_object* v_text_945_){
_start:
{
lean_object* v___x_946_; 
v___x_946_ = l_Lean_Json_parse(v_text_945_);
if (lean_obj_tag(v___x_946_) == 0)
{
lean_object* v_a_947_; lean_object* v___x_949_; uint8_t v_isShared_950_; uint8_t v_isSharedCheck_954_; 
v_a_947_ = lean_ctor_get(v___x_946_, 0);
v_isSharedCheck_954_ = !lean_is_exclusive(v___x_946_);
if (v_isSharedCheck_954_ == 0)
{
v___x_949_ = v___x_946_;
v_isShared_950_ = v_isSharedCheck_954_;
goto v_resetjp_948_;
}
else
{
lean_inc(v_a_947_);
lean_dec(v___x_946_);
v___x_949_ = lean_box(0);
v_isShared_950_ = v_isSharedCheck_954_;
goto v_resetjp_948_;
}
v_resetjp_948_:
{
lean_object* v___x_952_; 
if (v_isShared_950_ == 0)
{
v___x_952_ = v___x_949_;
goto v_reusejp_951_;
}
else
{
lean_object* v_reuseFailAlloc_953_; 
v_reuseFailAlloc_953_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_953_, 0, v_a_947_);
v___x_952_ = v_reuseFailAlloc_953_;
goto v_reusejp_951_;
}
v_reusejp_951_:
{
return v___x_952_;
}
}
}
else
{
lean_object* v_a_955_; lean_object* v___x_956_; 
v_a_955_ = lean_ctor_get(v___x_946_, 0);
lean_inc(v_a_955_);
lean_dec_ref_known(v___x_946_, 1);
v___x_956_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0(v_a_955_);
return v___x_956_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text(lean_object* v_summary_961_, lean_object* v_output_x3f_962_){
_start:
{
lean_object* v___y_964_; 
if (lean_obj_tag(v_output_x3f_962_) == 0)
{
lean_object* v___x_987_; 
v___x_987_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedFunction_default___closed__0));
v___y_964_ = v___x_987_;
goto v___jp_963_;
}
else
{
lean_object* v_val_988_; lean_object* v___x_989_; lean_object* v___x_990_; 
v_val_988_ = lean_ctor_get(v_output_x3f_962_, 0);
v___x_989_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__3));
v___x_990_ = lean_string_append(v___x_989_, v_val_988_);
v___y_964_ = v___x_990_;
goto v___jp_963_;
}
v___jp_963_:
{
lean_object* v_module_965_; lean_object* v_functions_966_; lean_object* v_externs_967_; lean_object* v_skipped_968_; lean_object* v___x_969_; lean_object* v___x_970_; lean_object* v___x_971_; lean_object* v___x_972_; lean_object* v___x_973_; lean_object* v___x_974_; lean_object* v___x_975_; lean_object* v___x_976_; lean_object* v___x_977_; lean_object* v___x_978_; lean_object* v___x_979_; lean_object* v___x_980_; lean_object* v___x_981_; lean_object* v___x_982_; lean_object* v___x_983_; lean_object* v___x_984_; lean_object* v___x_985_; lean_object* v___x_986_; 
v_module_965_ = lean_ctor_get(v_summary_961_, 0);
lean_inc_ref(v_module_965_);
v_functions_966_ = lean_ctor_get(v_summary_961_, 2);
lean_inc_ref(v_functions_966_);
v_externs_967_ = lean_ctor_get(v_summary_961_, 3);
lean_inc_ref(v_externs_967_);
v_skipped_968_ = lean_ctor_get(v_summary_961_, 4);
lean_inc_ref(v_skipped_968_);
lean_dec_ref(v_summary_961_);
v___x_969_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_970_ = lean_string_append(v_module_965_, v___x_969_);
v___x_971_ = lean_array_get_size(v_functions_966_);
lean_dec_ref(v_functions_966_);
v___x_972_ = l_Nat_reprFast(v___x_971_);
v___x_973_ = lean_string_append(v___x_970_, v___x_972_);
lean_dec_ref(v___x_972_);
v___x_974_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__0));
v___x_975_ = lean_string_append(v___x_973_, v___x_974_);
v___x_976_ = lean_array_get_size(v_externs_967_);
lean_dec_ref(v_externs_967_);
v___x_977_ = l_Nat_reprFast(v___x_976_);
v___x_978_ = lean_string_append(v___x_975_, v___x_977_);
lean_dec_ref(v___x_977_);
v___x_979_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__1));
v___x_980_ = lean_string_append(v___x_978_, v___x_979_);
v___x_981_ = lean_array_get_size(v_skipped_968_);
lean_dec_ref(v_skipped_968_);
v___x_982_ = l_Nat_reprFast(v___x_981_);
v___x_983_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___closed__2));
v___x_984_ = lean_string_append(v___x_982_, v___x_983_);
v___x_985_ = lean_string_append(v___x_984_, v___y_964_);
lean_dec_ref(v___y_964_);
v___x_986_ = lean_string_append(v___x_980_, v___x_985_);
lean_dec_ref(v___x_985_);
return v___x_986_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_text___boxed(lean_object* v_summary_991_, lean_object* v_output_x3f_992_){
_start:
{
lean_object* v_res_993_; 
v_res_993_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_text(v_summary_991_, v_output_x3f_992_);
lean_dec(v_output_x3f_992_);
return v_res_993_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text(lean_object* v_skipped_995_){
_start:
{
lean_object* v_name_996_; lean_object* v_reason_997_; lean_object* v___x_998_; lean_object* v___x_999_; lean_object* v___x_1000_; lean_object* v___x_1001_; lean_object* v___x_1002_; 
v_name_996_ = lean_ctor_get(v_skipped_995_, 0);
v_reason_997_ = lean_ctor_get(v_skipped_995_, 1);
v___x_998_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___closed__0));
v___x_999_ = lean_string_append(v___x_998_, v_name_996_);
v___x_1000_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
v___x_1001_ = lean_string_append(v___x_999_, v___x_1000_);
v___x_1002_ = lean_string_append(v___x_1001_, v_reason_997_);
return v___x_1002_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text___boxed(lean_object* v_skipped_1003_){
_start:
{
lean_object* v_res_1004_; 
v_res_1004_ = lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text(v_skipped_1003_);
lean_dec_ref(v_skipped_1003_);
return v_res_1004_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3(size_t v_sz_1005_, size_t v_i_1006_, lean_object* v_bs_1007_){
_start:
{
uint8_t v___x_1008_; 
v___x_1008_ = lean_usize_dec_lt(v_i_1006_, v_sz_1005_);
if (v___x_1008_ == 0)
{
return v_bs_1007_;
}
else
{
lean_object* v_v_1009_; lean_object* v_fst_1010_; lean_object* v___x_1011_; lean_object* v_bs_x27_1012_; size_t v___x_1013_; size_t v___x_1014_; lean_object* v___x_1015_; 
v_v_1009_ = lean_array_uget_borrowed(v_bs_1007_, v_i_1006_);
v_fst_1010_ = lean_ctor_get(v_v_1009_, 0);
lean_inc(v_fst_1010_);
v___x_1011_ = lean_unsigned_to_nat(0u);
v_bs_x27_1012_ = lean_array_uset(v_bs_1007_, v_i_1006_, v___x_1011_);
v___x_1013_ = ((size_t)1ULL);
v___x_1014_ = lean_usize_add(v_i_1006_, v___x_1013_);
v___x_1015_ = lean_array_uset(v_bs_x27_1012_, v_i_1006_, v_fst_1010_);
v_i_1006_ = v___x_1014_;
v_bs_1007_ = v___x_1015_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3___boxed(lean_object* v_sz_1017_, lean_object* v_i_1018_, lean_object* v_bs_1019_){
_start:
{
size_t v_sz_boxed_1020_; size_t v_i_boxed_1021_; lean_object* v_res_1022_; 
v_sz_boxed_1020_ = lean_unbox_usize(v_sz_1017_);
lean_dec(v_sz_1017_);
v_i_boxed_1021_ = lean_unbox_usize(v_i_1018_);
lean_dec(v_i_1018_);
v_res_1022_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3(v_sz_boxed_1020_, v_i_boxed_1021_, v_bs_1019_);
return v_res_1022_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7(size_t v_sz_1023_, size_t v_i_1024_, lean_object* v_bs_1025_){
_start:
{
uint8_t v___x_1026_; 
v___x_1026_ = lean_usize_dec_lt(v_i_1024_, v_sz_1023_);
if (v___x_1026_ == 0)
{
return v_bs_1025_;
}
else
{
lean_object* v_v_1027_; lean_object* v___x_1028_; lean_object* v_bs_x27_1029_; lean_object* v___x_1030_; size_t v___x_1031_; size_t v___x_1032_; lean_object* v___x_1033_; 
v_v_1027_ = lean_array_uget(v_bs_1025_, v_i_1024_);
v___x_1028_ = lean_unsigned_to_nat(0u);
v_bs_x27_1029_ = lean_array_uset(v_bs_1025_, v_i_1024_, v___x_1028_);
v___x_1030_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1030_, 0, v_v_1027_);
v___x_1031_ = ((size_t)1ULL);
v___x_1032_ = lean_usize_add(v_i_1024_, v___x_1031_);
v___x_1033_ = lean_array_uset(v_bs_x27_1029_, v_i_1024_, v___x_1030_);
v_i_1024_ = v___x_1032_;
v_bs_1025_ = v___x_1033_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7___boxed(lean_object* v_sz_1035_, lean_object* v_i_1036_, lean_object* v_bs_1037_){
_start:
{
size_t v_sz_boxed_1038_; size_t v_i_boxed_1039_; lean_object* v_res_1040_; 
v_sz_boxed_1038_ = lean_unbox_usize(v_sz_1035_);
lean_dec(v_sz_1035_);
v_i_boxed_1039_ = lean_unbox_usize(v_i_1036_);
lean_dec(v_i_1036_);
v_res_1040_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7(v_sz_boxed_1038_, v_i_boxed_1039_, v_bs_1037_);
return v_res_1040_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(lean_object* v_a_1041_){
_start:
{
size_t v_sz_1042_; size_t v___x_1043_; lean_object* v___x_1044_; lean_object* v___x_1045_; 
v_sz_1042_ = lean_array_size(v_a_1041_);
v___x_1043_ = ((size_t)0ULL);
v___x_1044_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6_spec__7(v_sz_1042_, v___x_1043_, v_a_1041_);
v___x_1045_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1045_, 0, v___x_1044_);
return v___x_1045_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9(size_t v_sz_1046_, size_t v_i_1047_, lean_object* v_bs_1048_){
_start:
{
uint8_t v___x_1049_; 
v___x_1049_ = lean_usize_dec_lt(v_i_1047_, v_sz_1046_);
if (v___x_1049_ == 0)
{
return v_bs_1048_;
}
else
{
lean_object* v_v_1050_; lean_object* v___x_1051_; lean_object* v_bs_x27_1052_; lean_object* v___x_1053_; size_t v___x_1054_; size_t v___x_1055_; lean_object* v___x_1056_; 
v_v_1050_ = lean_array_uget(v_bs_1048_, v_i_1047_);
v___x_1051_ = lean_unsigned_to_nat(0u);
v_bs_x27_1052_ = lean_array_uset(v_bs_1048_, v_i_1047_, v___x_1051_);
v___x_1053_ = lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFunction_toJson(v_v_1050_);
v___x_1054_ = ((size_t)1ULL);
v___x_1055_ = lean_usize_add(v_i_1047_, v___x_1054_);
v___x_1056_ = lean_array_uset(v_bs_x27_1052_, v_i_1047_, v___x_1053_);
v_i_1047_ = v___x_1055_;
v_bs_1048_ = v___x_1056_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9___boxed(lean_object* v_sz_1058_, lean_object* v_i_1059_, lean_object* v_bs_1060_){
_start:
{
size_t v_sz_boxed_1061_; size_t v_i_boxed_1062_; lean_object* v_res_1063_; 
v_sz_boxed_1061_ = lean_unbox_usize(v_sz_1058_);
lean_dec(v_sz_1058_);
v_i_boxed_1062_ = lean_unbox_usize(v_i_1059_);
lean_dec(v_i_1059_);
v_res_1063_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9(v_sz_boxed_1061_, v_i_boxed_1062_, v_bs_1060_);
return v_res_1063_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7(lean_object* v_a_1064_){
_start:
{
size_t v_sz_1065_; size_t v___x_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; 
v_sz_1065_ = lean_array_size(v_a_1064_);
v___x_1066_ = ((size_t)0ULL);
v___x_1067_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7_spec__9(v_sz_1065_, v___x_1066_, v_a_1064_);
v___x_1068_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1068_, 0, v___x_1067_);
return v___x_1068_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11(size_t v_sz_1069_, size_t v_i_1070_, lean_object* v_bs_1071_){
_start:
{
uint8_t v___x_1072_; 
v___x_1072_ = lean_usize_dec_lt(v_i_1070_, v_sz_1069_);
if (v___x_1072_ == 0)
{
return v_bs_1071_;
}
else
{
lean_object* v_v_1073_; lean_object* v___x_1074_; lean_object* v_bs_x27_1075_; lean_object* v___x_1076_; size_t v___x_1077_; size_t v___x_1078_; lean_object* v___x_1079_; 
v_v_1073_ = lean_array_uget(v_bs_1071_, v_i_1070_);
v___x_1074_ = lean_unsigned_to_nat(0u);
v_bs_x27_1075_ = lean_array_uset(v_bs_1071_, v_i_1070_, v___x_1074_);
v___x_1076_ = lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSkipped_toJson(v_v_1073_);
v___x_1077_ = ((size_t)1ULL);
v___x_1078_ = lean_usize_add(v_i_1070_, v___x_1077_);
v___x_1079_ = lean_array_uset(v_bs_x27_1075_, v_i_1070_, v___x_1076_);
v_i_1070_ = v___x_1078_;
v_bs_1071_ = v___x_1079_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11___boxed(lean_object* v_sz_1081_, lean_object* v_i_1082_, lean_object* v_bs_1083_){
_start:
{
size_t v_sz_boxed_1084_; size_t v_i_boxed_1085_; lean_object* v_res_1086_; 
v_sz_boxed_1084_ = lean_unbox_usize(v_sz_1081_);
lean_dec(v_sz_1081_);
v_i_boxed_1085_ = lean_unbox_usize(v_i_1082_);
lean_dec(v_i_1082_);
v_res_1086_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11(v_sz_boxed_1084_, v_i_boxed_1085_, v_bs_1083_);
return v_res_1086_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8(lean_object* v_a_1087_){
_start:
{
size_t v_sz_1088_; size_t v___x_1089_; lean_object* v___x_1090_; lean_object* v___x_1091_; 
v_sz_1088_ = lean_array_size(v_a_1087_);
v___x_1089_ = ((size_t)0ULL);
v___x_1090_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8_spec__11(v_sz_1088_, v___x_1089_, v_a_1087_);
v___x_1091_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1091_, 0, v___x_1090_);
return v___x_1091_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9(size_t v_sz_1092_, size_t v_i_1093_, lean_object* v_bs_1094_){
_start:
{
uint8_t v___x_1095_; 
v___x_1095_ = lean_usize_dec_lt(v_i_1093_, v_sz_1092_);
if (v___x_1095_ == 0)
{
return v_bs_1094_;
}
else
{
lean_object* v_v_1096_; lean_object* v_module_1097_; lean_object* v_files_1098_; lean_object* v_functions_1099_; lean_object* v_externs_1100_; lean_object* v_skipped_1101_; lean_object* v_error_1102_; lean_object* v_data_1103_; lean_object* v___x_1104_; lean_object* v_bs_x27_1105_; lean_object* v___x_1106_; lean_object* v___x_1107_; lean_object* v___x_1108_; lean_object* v___x_1109_; lean_object* v___x_1110_; lean_object* v___x_1111_; lean_object* v___x_1112_; lean_object* v___x_1113_; lean_object* v___x_1114_; lean_object* v___x_1115_; lean_object* v___x_1116_; lean_object* v___x_1117_; lean_object* v___x_1118_; lean_object* v___x_1119_; lean_object* v___x_1120_; lean_object* v___x_1121_; lean_object* v___x_1122_; lean_object* v___x_1123_; lean_object* v___x_1124_; lean_object* v___x_1125_; lean_object* v___x_1126_; lean_object* v___y_1128_; 
v_v_1096_ = lean_array_uget_borrowed(v_bs_1094_, v_i_1093_);
v_module_1097_ = lean_ctor_get(v_v_1096_, 0);
lean_inc_ref(v_module_1097_);
v_files_1098_ = lean_ctor_get(v_v_1096_, 1);
lean_inc_ref(v_files_1098_);
v_functions_1099_ = lean_ctor_get(v_v_1096_, 2);
lean_inc_ref(v_functions_1099_);
v_externs_1100_ = lean_ctor_get(v_v_1096_, 3);
lean_inc_ref(v_externs_1100_);
v_skipped_1101_ = lean_ctor_get(v_v_1096_, 4);
lean_inc_ref(v_skipped_1101_);
v_error_1102_ = lean_ctor_get(v_v_1096_, 5);
lean_inc(v_error_1102_);
v_data_1103_ = lean_ctor_get(v_v_1096_, 6);
lean_inc(v_data_1103_);
v___x_1104_ = lean_unsigned_to_nat(0u);
v_bs_x27_1105_ = lean_array_uset(v_bs_1094_, v_i_1093_, v___x_1104_);
v___x_1106_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__0));
v___x_1107_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1107_, 0, v_module_1097_);
v___x_1108_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1108_, 0, v___x_1106_);
lean_ctor_set(v___x_1108_, 1, v___x_1107_);
v___x_1109_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__1));
v___x_1110_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(v_files_1098_);
v___x_1111_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1111_, 0, v___x_1109_);
lean_ctor_set(v___x_1111_, 1, v___x_1110_);
v___x_1112_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__2));
v___x_1113_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__7(v_functions_1099_);
v___x_1114_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1114_, 0, v___x_1112_);
lean_ctor_set(v___x_1114_, 1, v___x_1113_);
v___x_1115_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__3));
v___x_1116_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(v_externs_1100_);
v___x_1117_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1117_, 0, v___x_1115_);
lean_ctor_set(v___x_1117_, 1, v___x_1116_);
v___x_1118_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__4));
v___x_1119_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__8(v_skipped_1101_);
v___x_1120_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1120_, 0, v___x_1118_);
lean_ctor_set(v___x_1120_, 1, v___x_1119_);
v___x_1121_ = lean_box(0);
v___x_1122_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1122_, 0, v___x_1120_);
lean_ctor_set(v___x_1122_, 1, v___x_1121_);
v___x_1123_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1123_, 0, v___x_1117_);
lean_ctor_set(v___x_1123_, 1, v___x_1122_);
v___x_1124_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1124_, 0, v___x_1114_);
lean_ctor_set(v___x_1124_, 1, v___x_1123_);
v___x_1125_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1125_, 0, v___x_1111_);
lean_ctor_set(v___x_1125_, 1, v___x_1124_);
v___x_1126_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1126_, 0, v___x_1108_);
lean_ctor_set(v___x_1126_, 1, v___x_1125_);
if (lean_obj_tag(v_error_1102_) == 0)
{
v___y_1128_ = v___x_1121_;
goto v___jp_1127_;
}
else
{
lean_object* v_val_1139_; lean_object* v___x_1140_; lean_object* v___x_1141_; lean_object* v___x_1142_; lean_object* v___x_1143_; 
v_val_1139_ = lean_ctor_get(v_error_1102_, 0);
lean_inc(v_val_1139_);
lean_dec_ref_known(v_error_1102_, 1);
v___x_1140_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__6));
v___x_1141_ = lp_leanfran_x2dcpp_Leanfran_Module_instToJsonFailure_toJson(v_val_1139_);
v___x_1142_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1142_, 0, v___x_1140_);
lean_ctor_set(v___x_1142_, 1, v___x_1141_);
v___x_1143_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1143_, 0, v___x_1142_);
lean_ctor_set(v___x_1143_, 1, v___x_1121_);
v___y_1128_ = v___x_1143_;
goto v___jp_1127_;
}
v___jp_1127_:
{
lean_object* v___x_1129_; lean_object* v___x_1130_; lean_object* v___x_1131_; lean_object* v___x_1132_; lean_object* v___x_1133_; lean_object* v___x_1134_; size_t v___x_1135_; size_t v___x_1136_; lean_object* v___x_1137_; 
v___x_1129_ = l_List_appendTR___redArg(v___x_1126_, v___y_1128_);
v___x_1130_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instToJsonSummary___lam__0___closed__5));
v___x_1131_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1131_, 0, v___x_1130_);
lean_ctor_set(v___x_1131_, 1, v_data_1103_);
v___x_1132_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1132_, 0, v___x_1131_);
lean_ctor_set(v___x_1132_, 1, v___x_1121_);
v___x_1133_ = l_List_appendTR___redArg(v___x_1129_, v___x_1132_);
v___x_1134_ = l_Lean_Json_mkObj(v___x_1133_);
lean_dec(v___x_1133_);
v___x_1135_ = ((size_t)1ULL);
v___x_1136_ = lean_usize_add(v_i_1093_, v___x_1135_);
v___x_1137_ = lean_array_uset(v_bs_x27_1105_, v_i_1093_, v___x_1134_);
v_i_1093_ = v___x_1136_;
v_bs_1094_ = v___x_1137_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9___boxed(lean_object* v_sz_1144_, lean_object* v_i_1145_, lean_object* v_bs_1146_){
_start:
{
size_t v_sz_boxed_1147_; size_t v_i_boxed_1148_; lean_object* v_res_1149_; 
v_sz_boxed_1147_ = lean_unbox_usize(v_sz_1144_);
lean_dec(v_sz_1144_);
v_i_boxed_1148_ = lean_unbox_usize(v_i_1145_);
lean_dec(v_i_1145_);
v_res_1149_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9(v_sz_boxed_1147_, v_i_boxed_1148_, v_bs_1146_);
return v_res_1149_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4(lean_object* v_a_1150_){
_start:
{
size_t v_sz_1151_; size_t v___x_1152_; lean_object* v___x_1153_; lean_object* v___x_1154_; 
v_sz_1151_ = lean_array_size(v_a_1150_);
v___x_1152_ = ((size_t)0ULL);
v___x_1153_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__9(v_sz_1151_, v___x_1152_, v_a_1150_);
v___x_1154_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1154_, 0, v___x_1153_);
return v___x_1154_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(lean_object* v_as_1155_, size_t v_sz_1156_, size_t v_i_1157_, lean_object* v_b_1158_){
_start:
{
uint8_t v___x_1160_; 
v___x_1160_ = lean_usize_dec_lt(v_i_1157_, v_sz_1156_);
if (v___x_1160_ == 0)
{
lean_object* v___x_1161_; 
v___x_1161_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1161_, 0, v_b_1158_);
return v___x_1161_;
}
else
{
lean_object* v___x_1162_; lean_object* v_a_1163_; lean_object* v___x_1164_; lean_object* v___x_1165_; 
v___x_1162_ = lean_box(0);
v_a_1163_ = lean_array_uget_borrowed(v_as_1155_, v_i_1157_);
v___x_1164_ = lp_leanfran_x2dcpp_Leanfran_Module_Skipped_text(v_a_1163_);
v___x_1165_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1164_);
lean_dec_ref(v___x_1164_);
if (lean_obj_tag(v___x_1165_) == 0)
{
size_t v___x_1166_; size_t v___x_1167_; 
lean_dec_ref_known(v___x_1165_, 1);
v___x_1166_ = ((size_t)1ULL);
v___x_1167_ = lean_usize_add(v_i_1157_, v___x_1166_);
v_i_1157_ = v___x_1167_;
v_b_1158_ = v___x_1162_;
goto _start;
}
else
{
return v___x_1165_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1___boxed(lean_object* v_as_1169_, lean_object* v_sz_1170_, lean_object* v_i_1171_, lean_object* v_b_1172_, lean_object* v___y_1173_){
_start:
{
size_t v_sz_boxed_1174_; size_t v_i_boxed_1175_; lean_object* v_res_1176_; 
v_sz_boxed_1174_ = lean_unbox_usize(v_sz_1170_);
lean_dec(v_sz_1170_);
v_i_boxed_1175_ = lean_unbox_usize(v_i_1171_);
lean_dec(v_i_1171_);
v_res_1176_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(v_as_1169_, v_sz_boxed_1174_, v_i_boxed_1175_, v_b_1172_);
lean_dec_ref(v_as_1169_);
return v_res_1176_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0(lean_object* v_s_1177_){
_start:
{
lean_object* v___x_1179_; lean_object* v_putStr_1180_; lean_object* v___x_1181_; 
v___x_1179_ = lean_get_stdout();
v_putStr_1180_ = lean_ctor_get(v___x_1179_, 4);
lean_inc_ref(v_putStr_1180_);
lean_dec_ref(v___x_1179_);
v___x_1181_ = lean_apply_2(v_putStr_1180_, v_s_1177_, lean_box(0));
return v___x_1181_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0___boxed(lean_object* v_s_1182_, lean_object* v_a_1183_){
_start:
{
lean_object* v_res_1184_; 
v_res_1184_ = lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0(v_s_1182_);
return v_res_1184_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object* v_s_1185_){
_start:
{
uint32_t v___x_1187_; lean_object* v___x_1188_; lean_object* v___x_1189_; 
v___x_1187_ = 10;
v___x_1188_ = lean_string_push(v_s_1185_, v___x_1187_);
v___x_1189_ = lp_leanfran_x2dcpp_IO_print___at___00IO_println___at___00Leanfran_Module_printSummaries_spec__0_spec__0(v___x_1188_);
return v___x_1189_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0___boxed(lean_object* v_s_1190_, lean_object* v_a_1191_){
_start:
{
lean_object* v_res_1192_; 
v_res_1192_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v_s_1190_);
return v_res_1192_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3(uint8_t v_toStderr_1193_, lean_object* v_as_1194_, size_t v_sz_1195_, size_t v_i_1196_, lean_object* v_b_1197_){
_start:
{
lean_object* v_a_1200_; uint8_t v___x_1204_; 
v___x_1204_ = lean_usize_dec_lt(v_i_1196_, v_sz_1195_);
if (v___x_1204_ == 0)
{
lean_object* v___x_1205_; 
v___x_1205_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1205_, 0, v_b_1197_);
return v___x_1205_;
}
else
{
lean_object* v_a_1206_; lean_object* v_fst_1207_; lean_object* v_snd_1208_; lean_object* v_module_1209_; lean_object* v_skipped_1210_; lean_object* v_error_1211_; lean_object* v___x_1212_; lean_object* v___y_1214_; 
v_a_1206_ = lean_array_uget_borrowed(v_as_1194_, v_i_1196_);
v_fst_1207_ = lean_ctor_get(v_a_1206_, 0);
v_snd_1208_ = lean_ctor_get(v_a_1206_, 1);
v_module_1209_ = lean_ctor_get(v_fst_1207_, 0);
v_skipped_1210_ = lean_ctor_get(v_fst_1207_, 4);
v_error_1211_ = lean_ctor_get(v_fst_1207_, 5);
v___x_1212_ = lean_box(0);
if (lean_obj_tag(v_error_1211_) == 0)
{
lean_object* v___x_1218_; 
lean_inc(v_fst_1207_);
v___x_1218_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_text(v_fst_1207_, v_snd_1208_);
if (v_toStderr_1193_ == 0)
{
lean_object* v___x_1219_; 
v___x_1219_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_1218_);
v___y_1214_ = v___x_1219_;
goto v___jp_1213_;
}
else
{
lean_object* v___x_1220_; 
v___x_1220_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v___x_1218_);
v___y_1214_ = v___x_1220_;
goto v___jp_1213_;
}
}
else
{
lean_object* v_val_1221_; lean_object* v_message_1222_; lean_object* v___x_1223_; lean_object* v___x_1224_; lean_object* v___x_1225_; lean_object* v___x_1226_; 
v_val_1221_ = lean_ctor_get(v_error_1211_, 0);
v_message_1222_ = lean_ctor_get(v_val_1221_, 1);
v___x_1223_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
lean_inc_ref(v_module_1209_);
v___x_1224_ = lean_string_append(v_module_1209_, v___x_1223_);
v___x_1225_ = lean_string_append(v___x_1224_, v_message_1222_);
v___x_1226_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1225_);
lean_dec_ref(v___x_1225_);
if (lean_obj_tag(v___x_1226_) == 0)
{
lean_dec_ref_known(v___x_1226_, 1);
v_a_1200_ = v___x_1212_;
goto v___jp_1199_;
}
else
{
return v___x_1226_;
}
}
v___jp_1213_:
{
if (lean_obj_tag(v___y_1214_) == 0)
{
size_t v_sz_1215_; size_t v___x_1216_; lean_object* v___x_1217_; 
lean_dec_ref_known(v___y_1214_, 1);
v_sz_1215_ = lean_array_size(v_skipped_1210_);
v___x_1216_ = ((size_t)0ULL);
v___x_1217_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(v_skipped_1210_, v_sz_1215_, v___x_1216_, v___x_1212_);
if (lean_obj_tag(v___x_1217_) == 0)
{
lean_dec_ref_known(v___x_1217_, 1);
v_a_1200_ = v___x_1212_;
goto v___jp_1199_;
}
else
{
return v___x_1217_;
}
}
else
{
return v___y_1214_;
}
}
}
v___jp_1199_:
{
size_t v___x_1201_; size_t v___x_1202_; 
v___x_1201_ = ((size_t)1ULL);
v___x_1202_ = lean_usize_add(v_i_1196_, v___x_1201_);
v_i_1196_ = v___x_1202_;
v_b_1197_ = v_a_1200_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3___boxed(lean_object* v_toStderr_1227_, lean_object* v_as_1228_, lean_object* v_sz_1229_, lean_object* v_i_1230_, lean_object* v_b_1231_, lean_object* v___y_1232_){
_start:
{
uint8_t v_toStderr_boxed_1233_; size_t v_sz_boxed_1234_; size_t v_i_boxed_1235_; lean_object* v_res_1236_; 
v_toStderr_boxed_1233_ = lean_unbox(v_toStderr_1227_);
v_sz_boxed_1234_ = lean_unbox_usize(v_sz_1229_);
lean_dec(v_sz_1229_);
v_i_boxed_1235_ = lean_unbox_usize(v_i_1230_);
lean_dec(v_i_1230_);
v_res_1236_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3(v_toStderr_boxed_1233_, v_as_1228_, v_sz_boxed_1234_, v_i_boxed_1235_, v_b_1231_);
lean_dec_ref(v_as_1228_);
return v_res_1236_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2(uint8_t v_toStderr_1237_, lean_object* v_as_1238_, size_t v_sz_1239_, size_t v_i_1240_, lean_object* v_b_1241_){
_start:
{
lean_object* v_a_1244_; uint8_t v___x_1248_; 
v___x_1248_ = lean_usize_dec_lt(v_i_1240_, v_sz_1239_);
if (v___x_1248_ == 0)
{
lean_object* v___x_1249_; 
v___x_1249_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1249_, 0, v_b_1241_);
return v___x_1249_;
}
else
{
lean_object* v_a_1250_; lean_object* v_fst_1251_; lean_object* v_snd_1252_; lean_object* v_module_1253_; lean_object* v_skipped_1254_; lean_object* v_error_1255_; lean_object* v___x_1256_; lean_object* v___y_1258_; 
v_a_1250_ = lean_array_uget_borrowed(v_as_1238_, v_i_1240_);
v_fst_1251_ = lean_ctor_get(v_a_1250_, 0);
v_snd_1252_ = lean_ctor_get(v_a_1250_, 1);
v_module_1253_ = lean_ctor_get(v_fst_1251_, 0);
v_skipped_1254_ = lean_ctor_get(v_fst_1251_, 4);
v_error_1255_ = lean_ctor_get(v_fst_1251_, 5);
v___x_1256_ = lean_box(0);
if (lean_obj_tag(v_error_1255_) == 0)
{
lean_object* v___x_1262_; 
lean_inc(v_fst_1251_);
v___x_1262_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_text(v_fst_1251_, v_snd_1252_);
if (v_toStderr_1237_ == 0)
{
lean_object* v___x_1263_; 
v___x_1263_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_1262_);
v___y_1258_ = v___x_1263_;
goto v___jp_1257_;
}
else
{
lean_object* v___x_1264_; 
v___x_1264_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v___x_1262_);
v___y_1258_ = v___x_1264_;
goto v___jp_1257_;
}
}
else
{
lean_object* v_val_1265_; lean_object* v_message_1266_; lean_object* v___x_1267_; lean_object* v___x_1268_; lean_object* v___x_1269_; lean_object* v___x_1270_; 
v_val_1265_ = lean_ctor_get(v_error_1255_, 0);
v_message_1266_ = lean_ctor_get(v_val_1265_, 1);
v___x_1267_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_instFromJsonFunction_fromJson___closed__10));
lean_inc_ref(v_module_1253_);
v___x_1268_ = lean_string_append(v_module_1253_, v___x_1267_);
v___x_1269_ = lean_string_append(v___x_1268_, v_message_1266_);
v___x_1270_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1269_);
lean_dec_ref(v___x_1269_);
if (lean_obj_tag(v___x_1270_) == 0)
{
lean_dec_ref_known(v___x_1270_, 1);
v_a_1244_ = v___x_1256_;
goto v___jp_1243_;
}
else
{
return v___x_1270_;
}
}
v___jp_1257_:
{
if (lean_obj_tag(v___y_1258_) == 0)
{
size_t v_sz_1259_; size_t v___x_1260_; lean_object* v___x_1261_; 
lean_dec_ref_known(v___y_1258_, 1);
v_sz_1259_ = lean_array_size(v_skipped_1254_);
v___x_1260_ = ((size_t)0ULL);
v___x_1261_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__1(v_skipped_1254_, v_sz_1259_, v___x_1260_, v___x_1256_);
if (lean_obj_tag(v___x_1261_) == 0)
{
lean_dec_ref_known(v___x_1261_, 1);
v_a_1244_ = v___x_1256_;
goto v___jp_1243_;
}
else
{
return v___x_1261_;
}
}
else
{
return v___y_1258_;
}
}
}
v___jp_1243_:
{
size_t v___x_1245_; size_t v___x_1246_; lean_object* v___x_1247_; 
v___x_1245_ = ((size_t)1ULL);
v___x_1246_ = lean_usize_add(v_i_1240_, v___x_1245_);
v___x_1247_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2_spec__3(v_toStderr_1237_, v_as_1238_, v_sz_1239_, v___x_1246_, v_a_1244_);
return v___x_1247_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2___boxed(lean_object* v_toStderr_1271_, lean_object* v_as_1272_, lean_object* v_sz_1273_, lean_object* v_i_1274_, lean_object* v_b_1275_, lean_object* v___y_1276_){
_start:
{
uint8_t v_toStderr_boxed_1277_; size_t v_sz_boxed_1278_; size_t v_i_boxed_1279_; lean_object* v_res_1280_; 
v_toStderr_boxed_1277_ = lean_unbox(v_toStderr_1271_);
v_sz_boxed_1278_ = lean_unbox_usize(v_sz_1273_);
lean_dec(v_sz_1273_);
v_i_boxed_1279_ = lean_unbox_usize(v_i_1274_);
lean_dec(v_i_1274_);
v_res_1280_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2(v_toStderr_boxed_1277_, v_as_1272_, v_sz_boxed_1278_, v_i_boxed_1279_, v_b_1275_);
lean_dec_ref(v_as_1272_);
return v_res_1280_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_printSummaries(uint8_t v_json_1281_, uint8_t v_toStderr_1282_, lean_object* v_summaries_1283_){
_start:
{
if (v_json_1281_ == 0)
{
lean_object* v___x_1285_; size_t v_sz_1286_; size_t v___x_1287_; lean_object* v___x_1288_; 
v___x_1285_ = lean_box(0);
v_sz_1286_ = lean_array_size(v_summaries_1283_);
v___x_1287_ = ((size_t)0ULL);
v___x_1288_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_printSummaries_spec__2(v_toStderr_1282_, v_summaries_1283_, v_sz_1286_, v___x_1287_, v___x_1285_);
lean_dec_ref(v_summaries_1283_);
if (lean_obj_tag(v___x_1288_) == 0)
{
lean_object* v___x_1290_; uint8_t v_isShared_1291_; uint8_t v_isSharedCheck_1295_; 
v_isSharedCheck_1295_ = !lean_is_exclusive(v___x_1288_);
if (v_isSharedCheck_1295_ == 0)
{
lean_object* v_unused_1296_; 
v_unused_1296_ = lean_ctor_get(v___x_1288_, 0);
lean_dec(v_unused_1296_);
v___x_1290_ = v___x_1288_;
v_isShared_1291_ = v_isSharedCheck_1295_;
goto v_resetjp_1289_;
}
else
{
lean_dec(v___x_1288_);
v___x_1290_ = lean_box(0);
v_isShared_1291_ = v_isSharedCheck_1295_;
goto v_resetjp_1289_;
}
v_resetjp_1289_:
{
lean_object* v___x_1293_; 
if (v_isShared_1291_ == 0)
{
lean_ctor_set(v___x_1290_, 0, v___x_1285_);
v___x_1293_ = v___x_1290_;
goto v_reusejp_1292_;
}
else
{
lean_object* v_reuseFailAlloc_1294_; 
v_reuseFailAlloc_1294_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1294_, 0, v___x_1285_);
v___x_1293_ = v_reuseFailAlloc_1294_;
goto v_reusejp_1292_;
}
v_reusejp_1292_:
{
return v___x_1293_;
}
}
}
else
{
return v___x_1288_;
}
}
else
{
size_t v_sz_1297_; size_t v___x_1298_; lean_object* v___x_1299_; lean_object* v___x_1300_; lean_object* v___x_1301_; 
v_sz_1297_ = lean_array_size(v_summaries_1283_);
v___x_1298_ = ((size_t)0ULL);
v___x_1299_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_printSummaries_spec__3(v_sz_1297_, v___x_1298_, v_summaries_1283_);
v___x_1300_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4(v___x_1299_);
v___x_1301_ = l_Lean_Json_compress(v___x_1300_);
if (v_toStderr_1282_ == 0)
{
lean_object* v___x_1302_; 
v___x_1302_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_1301_);
return v___x_1302_;
}
else
{
lean_object* v___x_1303_; 
v___x_1303_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v___x_1301_);
return v___x_1303_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_printSummaries___boxed(lean_object* v_json_1304_, lean_object* v_toStderr_1305_, lean_object* v_summaries_1306_, lean_object* v_a_1307_){
_start:
{
uint8_t v_json_boxed_1308_; uint8_t v_toStderr_boxed_1309_; lean_object* v_res_1310_; 
v_json_boxed_1308_ = lean_unbox(v_json_1304_);
v_toStderr_boxed_1309_ = lean_unbox(v_toStderr_1305_);
v_res_1310_ = lp_leanfran_x2dcpp_Leanfran_Module_printSummaries(v_json_boxed_1308_, v_toStderr_boxed_1309_, v_summaries_1306_);
return v_res_1310_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Summary(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default = _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary_default);
lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary = _init_lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedSummary);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
