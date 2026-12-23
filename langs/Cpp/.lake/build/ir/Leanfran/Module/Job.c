// Lean compiler output
// Module: Leanfran.Module.Job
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
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_Lean_Json_mkObj(lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* lean_get_stdout();
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_IO_FS_writeFile(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_System_FilePath_parent(lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_String_toName(lean_object*);
lean_object* l_Lean_Json_getArr_x3f(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* l_Array_zipIdx___redArg(lean_object*, lean_object*);
lean_object* l_Array_extract___redArg(lean_object*, lean_object*, lean_object*);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* l_Lean_Name_components(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_getBool_x3f___boxed(lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorIdx(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_file_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_file_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_dir_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_dir_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_path(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_path___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedTypeModule_default___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*7 + 0, .m_other = 7, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedCommon_default___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "type_modules"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "output_dir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "output_file"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "roots"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "type_group"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "path"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "namespace"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__14_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "expected an object"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "unknown key '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_known(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "' must be "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "a string"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getStr_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "a boolean"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getBool_x3f___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "a natural number"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getNat_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "an array of strings"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "an object"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "an array of objects"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "' is empty"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "' is required"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_leanName(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sortTypeModules(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "namespace '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "' is listed twice"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_typeModules(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "target"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "' is not a Lean name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "': "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "': '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 55, .m_capacity = 55, .m_length = 54, .m_data = "expected exactly one of 'output_file' and 'output_dir'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "'output_dir' is empty"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "'output_file' is empty"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_instInhabitedOutput_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "'path' is empty"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "job "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "expected at least one job"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "expected an array of jobs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_json___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_json(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_order(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Common_write___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = " is an output directory"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_write___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Common_write___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_write(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_write___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorIdx(lean_object* v_x_1_){
_start:
{
if (lean_obj_tag(v_x_1_) == 0)
{
lean_object* v___x_2_; 
v___x_2_ = lean_unsigned_to_nat(0u);
return v___x_2_;
}
else
{
lean_object* v___x_3_; 
v___x_3_ = lean_unsigned_to_nat(1u);
return v___x_3_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorIdx___boxed(lean_object* v_x_4_){
_start:
{
lean_object* v_res_5_; 
v_res_5_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorIdx(v_x_4_);
lean_dec_ref(v_x_4_);
return v_res_5_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(lean_object* v_t_6_, lean_object* v_k_7_){
_start:
{
lean_object* v_path_8_; lean_object* v___x_9_; 
v_path_8_ = lean_ctor_get(v_t_6_, 0);
lean_inc_ref(v_path_8_);
lean_dec_ref(v_t_6_);
v___x_9_ = lean_apply_1(v_k_7_, v_path_8_);
return v___x_9_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim(lean_object* v_motive_10_, lean_object* v_ctorIdx_11_, lean_object* v_t_12_, lean_object* v_h_13_, lean_object* v_k_14_){
_start:
{
lean_object* v___x_15_; 
v___x_15_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(v_t_12_, v_k_14_);
return v___x_15_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___boxed(lean_object* v_motive_16_, lean_object* v_ctorIdx_17_, lean_object* v_t_18_, lean_object* v_h_19_, lean_object* v_k_20_){
_start:
{
lean_object* v_res_21_; 
v_res_21_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim(v_motive_16_, v_ctorIdx_17_, v_t_18_, v_h_19_, v_k_20_);
lean_dec(v_ctorIdx_17_);
return v_res_21_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_file_elim___redArg(lean_object* v_t_22_, lean_object* v_file_23_){
_start:
{
lean_object* v___x_24_; 
v___x_24_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(v_t_22_, v_file_23_);
return v___x_24_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_file_elim(lean_object* v_motive_25_, lean_object* v_t_26_, lean_object* v_h_27_, lean_object* v_file_28_){
_start:
{
lean_object* v___x_29_; 
v___x_29_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(v_t_26_, v_file_28_);
return v___x_29_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_dir_elim___redArg(lean_object* v_t_30_, lean_object* v_dir_31_){
_start:
{
lean_object* v___x_32_; 
v___x_32_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(v_t_30_, v_dir_31_);
return v___x_32_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_dir_elim(lean_object* v_motive_33_, lean_object* v_t_34_, lean_object* v_h_35_, lean_object* v_dir_36_){
_start:
{
lean_object* v___x_37_; 
v___x_37_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_ctorElim___redArg(v_t_34_, v_dir_36_);
return v___x_37_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq(lean_object* v_x_38_, lean_object* v_x_39_){
_start:
{
if (lean_obj_tag(v_x_38_) == 0)
{
if (lean_obj_tag(v_x_39_) == 0)
{
lean_object* v_path_40_; lean_object* v_path_41_; uint8_t v___x_42_; 
v_path_40_ = lean_ctor_get(v_x_38_, 0);
v_path_41_ = lean_ctor_get(v_x_39_, 0);
v___x_42_ = lean_string_dec_eq(v_path_40_, v_path_41_);
return v___x_42_;
}
else
{
uint8_t v___x_43_; 
v___x_43_ = 0;
return v___x_43_;
}
}
else
{
if (lean_obj_tag(v_x_39_) == 1)
{
lean_object* v_path_44_; lean_object* v_path_45_; uint8_t v___x_46_; 
v_path_44_ = lean_ctor_get(v_x_38_, 0);
v_path_45_ = lean_ctor_get(v_x_39_, 0);
v___x_46_ = lean_string_dec_eq(v_path_44_, v_path_45_);
return v___x_46_;
}
else
{
uint8_t v___x_47_; 
v___x_47_ = 0;
return v___x_47_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq___boxed(lean_object* v_x_48_, lean_object* v_x_49_){
_start:
{
uint8_t v_res_50_; lean_object* v_r_51_; 
v_res_50_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq(v_x_48_, v_x_49_);
lean_dec_ref(v_x_49_);
lean_dec_ref(v_x_48_);
v_r_51_ = lean_box(v_res_50_);
return v_r_51_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_path(lean_object* v_x_59_){
_start:
{
lean_object* v_path_60_; 
v_path_60_ = lean_ctor_get(v_x_59_, 0);
lean_inc_ref(v_path_60_);
return v_path_60_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Output_path___boxed(lean_object* v_x_61_){
_start:
{
lean_object* v_res_62_; 
v_res_62_ = lp_leanfran_x2dcpp_Leanfran_Module_Output_path(v_x_61_);
lean_dec_ref(v_x_61_);
return v_res_62_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq(lean_object* v_x_63_, lean_object* v_x_64_){
_start:
{
lean_object* v_ns_65_; lean_object* v_target_66_; lean_object* v_ns_67_; lean_object* v_target_68_; uint8_t v___x_69_; 
v_ns_65_ = lean_ctor_get(v_x_63_, 0);
v_target_66_ = lean_ctor_get(v_x_63_, 1);
v_ns_67_ = lean_ctor_get(v_x_64_, 0);
v_target_68_ = lean_ctor_get(v_x_64_, 1);
v___x_69_ = lean_name_eq(v_ns_65_, v_ns_67_);
if (v___x_69_ == 0)
{
return v___x_69_;
}
else
{
uint8_t v___x_70_; 
v___x_70_ = lean_string_dec_eq(v_target_66_, v_target_68_);
return v___x_70_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq___boxed(lean_object* v_x_71_, lean_object* v_x_72_){
_start:
{
uint8_t v_res_73_; lean_object* v_r_74_; 
v_res_73_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq(v_x_71_, v_x_72_);
lean_dec_ref(v_x_72_);
lean_dec_ref(v_x_71_);
v_r_74_ = lean_box(v_res_73_);
return v_r_74_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1(lean_object* v_x_82_, lean_object* v_x_83_){
_start:
{
if (lean_obj_tag(v_x_82_) == 0)
{
if (lean_obj_tag(v_x_83_) == 0)
{
uint8_t v___x_84_; 
v___x_84_ = 1;
return v___x_84_;
}
else
{
uint8_t v___x_85_; 
v___x_85_ = 0;
return v___x_85_;
}
}
else
{
if (lean_obj_tag(v_x_83_) == 0)
{
uint8_t v___x_86_; 
v___x_86_ = 0;
return v___x_86_;
}
else
{
lean_object* v_val_87_; lean_object* v_val_88_; uint8_t v___x_89_; 
v_val_87_ = lean_ctor_get(v_x_82_, 0);
v_val_88_ = lean_ctor_get(v_x_83_, 0);
v___x_89_ = lean_name_eq(v_val_87_, v_val_88_);
return v___x_89_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1___boxed(lean_object* v_x_90_, lean_object* v_x_91_){
_start:
{
uint8_t v_res_92_; lean_object* v_r_93_; 
v_res_92_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1(v_x_90_, v_x_91_);
lean_dec(v_x_91_);
lean_dec(v_x_90_);
v_r_93_ = lean_box(v_res_92_);
return v_r_93_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2(lean_object* v_x_94_, lean_object* v_x_95_){
_start:
{
if (lean_obj_tag(v_x_94_) == 0)
{
if (lean_obj_tag(v_x_95_) == 0)
{
uint8_t v___x_96_; 
v___x_96_ = 1;
return v___x_96_;
}
else
{
uint8_t v___x_97_; 
v___x_97_ = 0;
return v___x_97_;
}
}
else
{
if (lean_obj_tag(v_x_95_) == 0)
{
uint8_t v___x_98_; 
v___x_98_ = 0;
return v___x_98_;
}
else
{
lean_object* v_val_99_; lean_object* v_val_100_; uint8_t v___x_101_; 
v_val_99_ = lean_ctor_get(v_x_94_, 0);
v_val_100_ = lean_ctor_get(v_x_95_, 0);
v___x_101_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqOutput_beq(v_val_99_, v_val_100_);
return v___x_101_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2___boxed(lean_object* v_x_102_, lean_object* v_x_103_){
_start:
{
uint8_t v_res_104_; lean_object* v_r_105_; 
v_res_104_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2(v_x_102_, v_x_103_);
lean_dec(v_x_103_);
lean_dec(v_x_102_);
v_r_105_ = lean_box(v_res_104_);
return v_r_105_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(lean_object* v_x_106_, lean_object* v_x_107_){
_start:
{
if (lean_obj_tag(v_x_106_) == 0)
{
if (lean_obj_tag(v_x_107_) == 0)
{
uint8_t v___x_108_; 
v___x_108_ = 1;
return v___x_108_;
}
else
{
uint8_t v___x_109_; 
v___x_109_ = 0;
return v___x_109_;
}
}
else
{
if (lean_obj_tag(v_x_107_) == 0)
{
uint8_t v___x_110_; 
v___x_110_ = 0;
return v___x_110_;
}
else
{
lean_object* v_val_111_; lean_object* v_val_112_; uint8_t v___x_113_; 
v_val_111_ = lean_ctor_get(v_x_106_, 0);
v_val_112_ = lean_ctor_get(v_x_107_, 0);
v___x_113_ = lean_string_dec_eq(v_val_111_, v_val_112_);
return v___x_113_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3___boxed(lean_object* v_x_114_, lean_object* v_x_115_){
_start:
{
uint8_t v_res_116_; lean_object* v_r_117_; 
v_res_116_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v_x_114_, v_x_115_);
lean_dec(v_x_115_);
lean_dec(v_x_114_);
v_r_117_ = lean_box(v_res_116_);
return v_r_117_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg(lean_object* v_xs_118_, lean_object* v_ys_119_, lean_object* v_x_120_){
_start:
{
lean_object* v_zero_121_; uint8_t v_isZero_122_; 
v_zero_121_ = lean_unsigned_to_nat(0u);
v_isZero_122_ = lean_nat_dec_eq(v_x_120_, v_zero_121_);
if (v_isZero_122_ == 1)
{
lean_dec(v_x_120_);
return v_isZero_122_;
}
else
{
lean_object* v_one_123_; lean_object* v_n_124_; lean_object* v___x_125_; lean_object* v___x_126_; uint8_t v___x_127_; 
v_one_123_ = lean_unsigned_to_nat(1u);
v_n_124_ = lean_nat_sub(v_x_120_, v_one_123_);
lean_dec(v_x_120_);
v___x_125_ = lean_array_fget_borrowed(v_xs_118_, v_n_124_);
v___x_126_ = lean_array_fget_borrowed(v_ys_119_, v_n_124_);
v___x_127_ = lean_name_eq(v___x_125_, v___x_126_);
if (v___x_127_ == 0)
{
lean_dec(v_n_124_);
return v___x_127_;
}
else
{
v_x_120_ = v_n_124_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg___boxed(lean_object* v_xs_129_, lean_object* v_ys_130_, lean_object* v_x_131_){
_start:
{
uint8_t v_res_132_; lean_object* v_r_133_; 
v_res_132_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg(v_xs_129_, v_ys_130_, v_x_131_);
lean_dec_ref(v_ys_130_);
lean_dec_ref(v_xs_129_);
v_r_133_ = lean_box(v_res_132_);
return v_r_133_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg(lean_object* v_xs_134_, lean_object* v_ys_135_, lean_object* v_x_136_){
_start:
{
lean_object* v_zero_137_; uint8_t v_isZero_138_; 
v_zero_137_ = lean_unsigned_to_nat(0u);
v_isZero_138_ = lean_nat_dec_eq(v_x_136_, v_zero_137_);
if (v_isZero_138_ == 1)
{
lean_dec(v_x_136_);
return v_isZero_138_;
}
else
{
lean_object* v_one_139_; lean_object* v_n_140_; lean_object* v___x_141_; lean_object* v___x_142_; uint8_t v___x_143_; 
v_one_139_ = lean_unsigned_to_nat(1u);
v_n_140_ = lean_nat_sub(v_x_136_, v_one_139_);
lean_dec(v_x_136_);
v___x_141_ = lean_array_fget_borrowed(v_xs_134_, v_n_140_);
v___x_142_ = lean_array_fget_borrowed(v_ys_135_, v_n_140_);
v___x_143_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqTypeModule_beq(v___x_141_, v___x_142_);
if (v___x_143_ == 0)
{
lean_dec(v_n_140_);
return v___x_143_;
}
else
{
v_x_136_ = v_n_140_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg___boxed(lean_object* v_xs_145_, lean_object* v_ys_146_, lean_object* v_x_147_){
_start:
{
uint8_t v_res_148_; lean_object* v_r_149_; 
v_res_148_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg(v_xs_145_, v_ys_146_, v_x_147_);
lean_dec_ref(v_ys_146_);
lean_dec_ref(v_xs_145_);
v_r_149_ = lean_box(v_res_148_);
return v_r_149_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq(lean_object* v_x_150_, lean_object* v_x_151_){
_start:
{
lean_object* v_module_152_; lean_object* v_roots_153_; lean_object* v_namespace_x3f_154_; lean_object* v_output_x3f_155_; lean_object* v_path_x3f_156_; lean_object* v_typeGroup_x3f_157_; lean_object* v_typeModules_158_; lean_object* v_module_159_; lean_object* v_roots_160_; lean_object* v_namespace_x3f_161_; lean_object* v_output_x3f_162_; lean_object* v_path_x3f_163_; lean_object* v_typeGroup_x3f_164_; lean_object* v_typeModules_165_; uint8_t v___x_166_; 
v_module_152_ = lean_ctor_get(v_x_150_, 0);
v_roots_153_ = lean_ctor_get(v_x_150_, 1);
v_namespace_x3f_154_ = lean_ctor_get(v_x_150_, 2);
v_output_x3f_155_ = lean_ctor_get(v_x_150_, 3);
v_path_x3f_156_ = lean_ctor_get(v_x_150_, 4);
v_typeGroup_x3f_157_ = lean_ctor_get(v_x_150_, 5);
v_typeModules_158_ = lean_ctor_get(v_x_150_, 6);
v_module_159_ = lean_ctor_get(v_x_151_, 0);
v_roots_160_ = lean_ctor_get(v_x_151_, 1);
v_namespace_x3f_161_ = lean_ctor_get(v_x_151_, 2);
v_output_x3f_162_ = lean_ctor_get(v_x_151_, 3);
v_path_x3f_163_ = lean_ctor_get(v_x_151_, 4);
v_typeGroup_x3f_164_ = lean_ctor_get(v_x_151_, 5);
v_typeModules_165_ = lean_ctor_get(v_x_151_, 6);
v___x_166_ = lean_name_eq(v_module_152_, v_module_159_);
if (v___x_166_ == 0)
{
return v___x_166_;
}
else
{
lean_object* v___x_167_; lean_object* v___x_168_; uint8_t v___x_169_; 
v___x_167_ = lean_array_get_size(v_roots_153_);
v___x_168_ = lean_array_get_size(v_roots_160_);
v___x_169_ = lean_nat_dec_eq(v___x_167_, v___x_168_);
if (v___x_169_ == 0)
{
return v___x_169_;
}
else
{
uint8_t v___x_170_; 
v___x_170_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg(v_roots_153_, v_roots_160_, v___x_167_);
if (v___x_170_ == 0)
{
return v___x_170_;
}
else
{
uint8_t v___x_171_; 
v___x_171_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__1(v_namespace_x3f_154_, v_namespace_x3f_161_);
if (v___x_171_ == 0)
{
return v___x_171_;
}
else
{
uint8_t v___x_172_; 
v___x_172_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__2(v_output_x3f_155_, v_output_x3f_162_);
if (v___x_172_ == 0)
{
return v___x_172_;
}
else
{
uint8_t v___x_173_; 
v___x_173_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v_path_x3f_156_, v_path_x3f_163_);
if (v___x_173_ == 0)
{
return v___x_173_;
}
else
{
uint8_t v___x_174_; 
v___x_174_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v_typeGroup_x3f_157_, v_typeGroup_x3f_164_);
if (v___x_174_ == 0)
{
return v___x_174_;
}
else
{
lean_object* v___x_175_; lean_object* v___x_176_; uint8_t v___x_177_; 
v___x_175_ = lean_array_get_size(v_typeModules_158_);
v___x_176_ = lean_array_get_size(v_typeModules_165_);
v___x_177_ = lean_nat_dec_eq(v___x_175_, v___x_176_);
if (v___x_177_ == 0)
{
return v___x_177_;
}
else
{
uint8_t v___x_178_; 
v___x_178_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg(v_typeModules_158_, v_typeModules_165_, v___x_175_);
return v___x_178_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq___boxed(lean_object* v_x_179_, lean_object* v_x_180_){
_start:
{
uint8_t v_res_181_; lean_object* v_r_182_; 
v_res_181_ = lp_leanfran_x2dcpp_Leanfran_Module_instBEqCommon_beq(v_x_179_, v_x_180_);
lean_dec_ref(v_x_180_);
lean_dec_ref(v_x_179_);
v_r_182_ = lean_box(v_res_181_);
return v_r_182_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0(lean_object* v_xs_183_, lean_object* v_ys_184_, lean_object* v_hsz_185_, lean_object* v_x_186_, lean_object* v_x_187_){
_start:
{
uint8_t v___x_188_; 
v___x_188_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___redArg(v_xs_183_, v_ys_184_, v_x_186_);
return v___x_188_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0___boxed(lean_object* v_xs_189_, lean_object* v_ys_190_, lean_object* v_hsz_191_, lean_object* v_x_192_, lean_object* v_x_193_){
_start:
{
uint8_t v_res_194_; lean_object* v_r_195_; 
v_res_194_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__0(v_xs_189_, v_ys_190_, v_hsz_191_, v_x_192_, v_x_193_);
lean_dec_ref(v_ys_190_);
lean_dec_ref(v_xs_189_);
v_r_195_ = lean_box(v_res_194_);
return v_r_195_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4(lean_object* v_xs_196_, lean_object* v_ys_197_, lean_object* v_hsz_198_, lean_object* v_x_199_, lean_object* v_x_200_){
_start:
{
uint8_t v___x_201_; 
v___x_201_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___redArg(v_xs_196_, v_ys_197_, v_x_199_);
return v___x_201_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4___boxed(lean_object* v_xs_202_, lean_object* v_ys_203_, lean_object* v_hsz_204_, lean_object* v_x_205_, lean_object* v_x_206_){
_start:
{
uint8_t v_res_207_; lean_object* v_r_208_; 
v_res_207_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Module_instBEqCommon_beq_spec__4(v_xs_202_, v_ys_203_, v_hsz_204_, v_x_205_, v_x_206_);
lean_dec_ref(v_ys_203_);
lean_dec_ref(v_xs_202_);
v_r_208_ = lean_box(v_res_207_);
return v_r_208_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys(lean_object* v_shape_257_){
_start:
{
uint8_t v_namespaces_258_; uint8_t v_path_259_; uint8_t v_outputFile_260_; uint8_t v_outputDir_261_; uint8_t v_typeModules_262_; lean_object* v___y_264_; lean_object* v___y_265_; lean_object* v___y_272_; lean_object* v___y_273_; lean_object* v___y_278_; lean_object* v___y_279_; lean_object* v___x_283_; lean_object* v___y_285_; 
v_namespaces_258_ = lean_ctor_get_uint8(v_shape_257_, 0);
v_path_259_ = lean_ctor_get_uint8(v_shape_257_, 1);
v_outputFile_260_ = lean_ctor_get_uint8(v_shape_257_, 2);
v_outputDir_261_ = lean_ctor_get_uint8(v_shape_257_, 3);
v_typeModules_262_ = lean_ctor_get_uint8(v_shape_257_, 4);
v___x_283_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__10));
if (v_namespaces_258_ == 0)
{
lean_object* v___x_289_; 
v___x_289_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
v___y_285_ = v___x_289_;
goto v___jp_284_;
}
else
{
lean_object* v___x_290_; 
v___x_290_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__14));
v___y_285_ = v___x_290_;
goto v___jp_284_;
}
v___jp_263_:
{
lean_object* v___x_266_; 
v___x_266_ = l_Array_append___redArg(v___y_264_, v___y_265_);
if (v_typeModules_262_ == 0)
{
lean_object* v___x_267_; lean_object* v___x_268_; 
v___x_267_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
v___x_268_ = l_Array_append___redArg(v___x_266_, v___x_267_);
return v___x_268_;
}
else
{
lean_object* v___x_269_; lean_object* v___x_270_; 
v___x_269_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__2));
v___x_270_ = l_Array_append___redArg(v___x_266_, v___x_269_);
return v___x_270_;
}
}
v___jp_271_:
{
lean_object* v___x_274_; 
v___x_274_ = l_Array_append___redArg(v___y_272_, v___y_273_);
if (v_outputDir_261_ == 0)
{
lean_object* v___x_275_; 
v___x_275_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
v___y_264_ = v___x_274_;
v___y_265_ = v___x_275_;
goto v___jp_263_;
}
else
{
lean_object* v___x_276_; 
v___x_276_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__4));
v___y_264_ = v___x_274_;
v___y_265_ = v___x_276_;
goto v___jp_263_;
}
}
v___jp_277_:
{
lean_object* v___x_280_; 
v___x_280_ = l_Array_append___redArg(v___y_278_, v___y_279_);
if (v_outputFile_260_ == 0)
{
lean_object* v___x_281_; 
v___x_281_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
v___y_272_ = v___x_280_;
v___y_273_ = v___x_281_;
goto v___jp_271_;
}
else
{
lean_object* v___x_282_; 
v___x_282_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__6));
v___y_272_ = v___x_280_;
v___y_273_ = v___x_282_;
goto v___jp_271_;
}
}
v___jp_284_:
{
lean_object* v___x_286_; 
v___x_286_ = l_Array_append___redArg(v___x_283_, v___y_285_);
if (v_path_259_ == 0)
{
lean_object* v___x_287_; 
v___x_287_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
v___y_278_ = v___x_286_;
v___y_279_ = v___x_287_;
goto v___jp_277_;
}
else
{
lean_object* v___x_288_; 
v___x_288_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__12));
v___y_278_ = v___x_286_;
v___y_279_ = v___x_288_;
goto v___jp_277_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___boxed(lean_object* v_shape_291_){
_start:
{
lean_object* v_res_292_; 
v_res_292_ = lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys(v_shape_291_);
lean_dec_ref(v_shape_291_);
return v_res_292_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(lean_object* v_init_293_, lean_object* v_x_294_){
_start:
{
if (lean_obj_tag(v_x_294_) == 0)
{
lean_object* v_k_295_; lean_object* v_v_296_; lean_object* v_l_297_; lean_object* v_r_298_; lean_object* v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; 
v_k_295_ = lean_ctor_get(v_x_294_, 1);
v_v_296_ = lean_ctor_get(v_x_294_, 2);
v_l_297_ = lean_ctor_get(v_x_294_, 3);
v_r_298_ = lean_ctor_get(v_x_294_, 4);
v___x_299_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(v_init_293_, v_l_297_);
lean_inc(v_v_296_);
lean_inc(v_k_295_);
v___x_300_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_300_, 0, v_k_295_);
lean_ctor_set(v___x_300_, 1, v_v_296_);
v___x_301_ = lean_array_push(v___x_299_, v___x_300_);
v_init_293_ = v___x_301_;
v_x_294_ = v_r_298_;
goto _start;
}
else
{
return v_init_293_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0___boxed(lean_object* v_init_303_, lean_object* v_x_304_){
_start:
{
lean_object* v_res_305_; 
v_res_305_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(v_init_303_, v_x_304_);
lean_dec(v_x_304_);
return v_res_305_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1(size_t v_sz_306_, size_t v_i_307_, lean_object* v_bs_308_){
_start:
{
uint8_t v___x_309_; 
v___x_309_ = lean_usize_dec_lt(v_i_307_, v_sz_306_);
if (v___x_309_ == 0)
{
return v_bs_308_;
}
else
{
lean_object* v_v_310_; lean_object* v___x_311_; lean_object* v_bs_x27_312_; size_t v___x_313_; size_t v___x_314_; lean_object* v___x_315_; 
v_v_310_ = lean_array_uget(v_bs_308_, v_i_307_);
v___x_311_ = lean_unsigned_to_nat(0u);
v_bs_x27_312_ = lean_array_uset(v_bs_308_, v_i_307_, v___x_311_);
v___x_313_ = ((size_t)1ULL);
v___x_314_ = lean_usize_add(v_i_307_, v___x_313_);
v___x_315_ = lean_array_uset(v_bs_x27_312_, v_i_307_, v_v_310_);
v_i_307_ = v___x_314_;
v_bs_308_ = v___x_315_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1___boxed(lean_object* v_sz_317_, lean_object* v_i_318_, lean_object* v_bs_319_){
_start:
{
size_t v_sz_boxed_320_; size_t v_i_boxed_321_; lean_object* v_res_322_; 
v_sz_boxed_320_ = lean_unbox_usize(v_sz_317_);
lean_dec(v_sz_317_);
v_i_boxed_321_ = lean_unbox_usize(v_i_318_);
lean_dec(v_i_318_);
v_res_322_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1(v_sz_boxed_320_, v_i_boxed_321_, v_bs_319_);
return v_res_322_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson(lean_object* v_x_326_){
_start:
{
if (lean_obj_tag(v_x_326_) == 5)
{
lean_object* v_kvPairs_327_; lean_object* v___x_329_; uint8_t v_isShared_330_; uint8_t v_isSharedCheck_343_; 
v_kvPairs_327_ = lean_ctor_get(v_x_326_, 0);
v_isSharedCheck_343_ = !lean_is_exclusive(v_x_326_);
if (v_isSharedCheck_343_ == 0)
{
v___x_329_ = v_x_326_;
v_isShared_330_ = v_isSharedCheck_343_;
goto v_resetjp_328_;
}
else
{
lean_inc(v_kvPairs_327_);
lean_dec(v_x_326_);
v___x_329_ = lean_box(0);
v_isShared_330_ = v_isSharedCheck_343_;
goto v_resetjp_328_;
}
v_resetjp_328_:
{
lean_object* v___y_332_; 
if (lean_obj_tag(v_kvPairs_327_) == 0)
{
lean_object* v_size_341_; 
v_size_341_ = lean_ctor_get(v_kvPairs_327_, 0);
lean_inc(v_size_341_);
v___y_332_ = v_size_341_;
goto v___jp_331_;
}
else
{
lean_object* v___x_342_; 
v___x_342_ = lean_unsigned_to_nat(0u);
v___y_332_ = v___x_342_;
goto v___jp_331_;
}
v___jp_331_:
{
lean_object* v___x_333_; lean_object* v___x_334_; size_t v_sz_335_; size_t v___x_336_; lean_object* v___x_337_; lean_object* v___x_339_; 
v___x_333_ = lean_mk_empty_array_with_capacity(v___y_332_);
lean_dec(v___y_332_);
v___x_334_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(v___x_333_, v_kvPairs_327_);
lean_dec(v_kvPairs_327_);
v_sz_335_ = lean_array_size(v___x_334_);
v___x_336_ = ((size_t)0ULL);
v___x_337_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_ofJson_spec__1(v_sz_335_, v___x_336_, v___x_334_);
if (v_isShared_330_ == 0)
{
lean_ctor_set_tag(v___x_329_, 1);
lean_ctor_set(v___x_329_, 0, v___x_337_);
v___x_339_ = v___x_329_;
goto v_reusejp_338_;
}
else
{
lean_object* v_reuseFailAlloc_340_; 
v_reuseFailAlloc_340_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_340_, 0, v___x_337_);
v___x_339_ = v_reuseFailAlloc_340_;
goto v_reusejp_338_;
}
v_reusejp_338_:
{
return v___x_339_;
}
}
}
}
else
{
lean_object* v___x_344_; 
lean_dec(v_x_326_);
v___x_344_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson___closed__1));
return v___x_344_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0(lean_object* v_init_345_, lean_object* v_t_346_){
_start:
{
lean_object* v___x_347_; 
v___x_347_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0_spec__0(v_init_345_, v_t_346_);
return v___x_347_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0___boxed(lean_object* v_init_348_, lean_object* v_t_349_){
_start:
{
lean_object* v_res_350_; 
v_res_350_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Module_Fields_ofJson_spec__0(v_init_348_, v_t_349_);
lean_dec(v_t_349_);
return v_res_350_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0(lean_object* v_key_354_, lean_object* v_as_355_, size_t v_sz_356_, size_t v_i_357_, lean_object* v_b_358_){
_start:
{
uint8_t v___x_359_; 
v___x_359_ = lean_usize_dec_lt(v_i_357_, v_sz_356_);
if (v___x_359_ == 0)
{
lean_inc_ref(v_b_358_);
return v_b_358_;
}
else
{
lean_object* v_a_360_; lean_object* v_fst_361_; lean_object* v___x_362_; uint8_t v___x_363_; 
v_a_360_ = lean_array_uget_borrowed(v_as_355_, v_i_357_);
v_fst_361_ = lean_ctor_get(v_a_360_, 0);
v___x_362_ = lean_box(0);
v___x_363_ = lean_string_dec_eq(v_fst_361_, v_key_354_);
if (v___x_363_ == 0)
{
lean_object* v___x_364_; size_t v___x_365_; size_t v___x_366_; 
v___x_364_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___closed__0));
v___x_365_ = ((size_t)1ULL);
v___x_366_ = lean_usize_add(v_i_357_, v___x_365_);
v_i_357_ = v___x_366_;
v_b_358_ = v___x_364_;
goto _start;
}
else
{
lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; 
lean_inc(v_a_360_);
v___x_368_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_368_, 0, v_a_360_);
v___x_369_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_369_, 0, v___x_368_);
v___x_370_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_370_, 0, v___x_369_);
lean_ctor_set(v___x_370_, 1, v___x_362_);
return v___x_370_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___boxed(lean_object* v_key_371_, lean_object* v_as_372_, lean_object* v_sz_373_, lean_object* v_i_374_, lean_object* v_b_375_){
_start:
{
size_t v_sz_boxed_376_; size_t v_i_boxed_377_; lean_object* v_res_378_; 
v_sz_boxed_376_ = lean_unbox_usize(v_sz_373_);
lean_dec(v_sz_373_);
v_i_boxed_377_ = lean_unbox_usize(v_i_374_);
lean_dec(v_i_374_);
v_res_378_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0(v_key_371_, v_as_372_, v_sz_boxed_376_, v_i_boxed_377_, v_b_375_);
lean_dec_ref(v_b_375_);
lean_dec_ref(v_as_372_);
lean_dec_ref(v_key_371_);
return v_res_378_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f(lean_object* v_fields_379_, lean_object* v_key_380_){
_start:
{
lean_object* v___x_381_; lean_object* v___x_382_; size_t v_sz_383_; size_t v___x_384_; lean_object* v___x_385_; lean_object* v_fst_386_; 
v___x_381_ = lean_box(0);
v___x_382_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0___closed__0));
v_sz_383_ = lean_array_size(v_fields_379_);
v___x_384_ = ((size_t)0ULL);
v___x_385_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_find_x3f_spec__0(v_key_380_, v_fields_379_, v_sz_383_, v___x_384_, v___x_382_);
v_fst_386_ = lean_ctor_get(v___x_385_, 0);
lean_inc(v_fst_386_);
lean_dec_ref(v___x_385_);
if (lean_obj_tag(v_fst_386_) == 0)
{
return v___x_381_;
}
else
{
lean_object* v_val_387_; 
v_val_387_ = lean_ctor_get(v_fst_386_, 0);
lean_inc(v_val_387_);
lean_dec_ref_known(v_fst_386_, 1);
if (lean_obj_tag(v_val_387_) == 0)
{
return v___x_381_;
}
else
{
lean_object* v_val_388_; lean_object* v___x_390_; uint8_t v_isShared_391_; uint8_t v_isSharedCheck_396_; 
v_val_388_ = lean_ctor_get(v_val_387_, 0);
v_isSharedCheck_396_ = !lean_is_exclusive(v_val_387_);
if (v_isSharedCheck_396_ == 0)
{
v___x_390_ = v_val_387_;
v_isShared_391_ = v_isSharedCheck_396_;
goto v_resetjp_389_;
}
else
{
lean_inc(v_val_388_);
lean_dec(v_val_387_);
v___x_390_ = lean_box(0);
v_isShared_391_ = v_isSharedCheck_396_;
goto v_resetjp_389_;
}
v_resetjp_389_:
{
lean_object* v_snd_392_; lean_object* v___x_394_; 
v_snd_392_ = lean_ctor_get(v_val_388_, 1);
lean_inc(v_snd_392_);
lean_dec(v_val_388_);
if (v_isShared_391_ == 0)
{
lean_ctor_set(v___x_390_, 0, v_snd_392_);
v___x_394_ = v___x_390_;
goto v_reusejp_393_;
}
else
{
lean_object* v_reuseFailAlloc_395_; 
v_reuseFailAlloc_395_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_395_, 0, v_snd_392_);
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f___boxed(lean_object* v_fields_397_, lean_object* v_key_398_){
_start:
{
lean_object* v_res_399_; 
v_res_399_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f(v_fields_397_, v_key_398_);
lean_dec_ref(v_key_398_);
lean_dec_ref(v_fields_397_);
return v_res_399_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0(lean_object* v_a_400_, lean_object* v_as_401_, size_t v_i_402_, size_t v_stop_403_){
_start:
{
uint8_t v___x_404_; 
v___x_404_ = lean_usize_dec_eq(v_i_402_, v_stop_403_);
if (v___x_404_ == 0)
{
lean_object* v___x_405_; uint8_t v___x_406_; 
v___x_405_ = lean_array_uget_borrowed(v_as_401_, v_i_402_);
v___x_406_ = lean_string_dec_eq(v_a_400_, v___x_405_);
if (v___x_406_ == 0)
{
size_t v___x_407_; size_t v___x_408_; 
v___x_407_ = ((size_t)1ULL);
v___x_408_ = lean_usize_add(v_i_402_, v___x_407_);
v_i_402_ = v___x_408_;
goto _start;
}
else
{
return v___x_406_;
}
}
else
{
uint8_t v___x_410_; 
v___x_410_ = 0;
return v___x_410_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0___boxed(lean_object* v_a_411_, lean_object* v_as_412_, lean_object* v_i_413_, lean_object* v_stop_414_){
_start:
{
size_t v_i_boxed_415_; size_t v_stop_boxed_416_; uint8_t v_res_417_; lean_object* v_r_418_; 
v_i_boxed_415_ = lean_unbox_usize(v_i_413_);
lean_dec(v_i_413_);
v_stop_boxed_416_ = lean_unbox_usize(v_stop_414_);
lean_dec(v_stop_414_);
v_res_417_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0(v_a_411_, v_as_412_, v_i_boxed_415_, v_stop_boxed_416_);
lean_dec_ref(v_as_412_);
lean_dec_ref(v_a_411_);
v_r_418_ = lean_box(v_res_417_);
return v_r_418_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(lean_object* v_as_419_, lean_object* v_a_420_){
_start:
{
lean_object* v___x_421_; lean_object* v___x_422_; uint8_t v___x_423_; 
v___x_421_ = lean_unsigned_to_nat(0u);
v___x_422_ = lean_array_get_size(v_as_419_);
v___x_423_ = lean_nat_dec_lt(v___x_421_, v___x_422_);
if (v___x_423_ == 0)
{
return v___x_423_;
}
else
{
if (v___x_423_ == 0)
{
return v___x_423_;
}
else
{
size_t v___x_424_; size_t v___x_425_; uint8_t v___x_426_; 
v___x_424_ = ((size_t)0ULL);
v___x_425_ = lean_usize_of_nat(v___x_422_);
v___x_426_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_Fields_known_spec__0_spec__0(v_a_420_, v_as_419_, v___x_424_, v___x_425_);
return v___x_426_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0___boxed(lean_object* v_as_427_, lean_object* v_a_428_){
_start:
{
uint8_t v_res_429_; lean_object* v_r_430_; 
v_res_429_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_as_427_, v_a_428_);
lean_dec_ref(v_a_428_);
lean_dec_ref(v_as_427_);
v_r_430_ = lean_box(v_res_429_);
return v_r_430_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1(lean_object* v_keys_433_, lean_object* v_as_434_, size_t v_sz_435_, size_t v_i_436_, lean_object* v_b_437_){
_start:
{
uint8_t v___x_438_; 
v___x_438_ = lean_usize_dec_lt(v_i_436_, v_sz_435_);
if (v___x_438_ == 0)
{
lean_object* v___x_439_; 
v___x_439_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_439_, 0, v_b_437_);
return v___x_439_;
}
else
{
lean_object* v_a_440_; lean_object* v_fst_441_; uint8_t v___x_442_; 
v_a_440_ = lean_array_uget_borrowed(v_as_434_, v_i_436_);
v_fst_441_ = lean_ctor_get(v_a_440_, 0);
v___x_442_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_keys_433_, v_fst_441_);
if (v___x_442_ == 0)
{
lean_object* v___x_443_; lean_object* v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; lean_object* v___x_447_; 
v___x_443_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__0));
v___x_444_ = lean_string_append(v___x_443_, v_fst_441_);
v___x_445_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_446_ = lean_string_append(v___x_444_, v___x_445_);
v___x_447_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_447_, 0, v___x_446_);
return v___x_447_;
}
else
{
lean_object* v___x_448_; size_t v___x_449_; size_t v___x_450_; 
v___x_448_ = lean_box(0);
v___x_449_ = ((size_t)1ULL);
v___x_450_ = lean_usize_add(v_i_436_, v___x_449_);
v_i_436_ = v___x_450_;
v_b_437_ = v___x_448_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___boxed(lean_object* v_keys_452_, lean_object* v_as_453_, lean_object* v_sz_454_, lean_object* v_i_455_, lean_object* v_b_456_){
_start:
{
size_t v_sz_boxed_457_; size_t v_i_boxed_458_; lean_object* v_res_459_; 
v_sz_boxed_457_ = lean_unbox_usize(v_sz_454_);
lean_dec(v_sz_454_);
v_i_boxed_458_ = lean_unbox_usize(v_i_455_);
lean_dec(v_i_455_);
v_res_459_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1(v_keys_452_, v_as_453_, v_sz_boxed_457_, v_i_boxed_458_, v_b_456_);
lean_dec_ref(v_as_453_);
lean_dec_ref(v_keys_452_);
return v_res_459_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_known(lean_object* v_fields_462_, lean_object* v_keys_463_){
_start:
{
lean_object* v___x_464_; size_t v_sz_465_; size_t v___x_466_; lean_object* v___x_467_; 
v___x_464_ = lean_box(0);
v_sz_465_ = lean_array_size(v_fields_462_);
v___x_466_ = ((size_t)0ULL);
v___x_467_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1(v_keys_463_, v_fields_462_, v_sz_465_, v___x_466_, v___x_464_);
if (lean_obj_tag(v___x_467_) == 0)
{
return v___x_467_;
}
else
{
lean_object* v___x_468_; 
lean_dec_ref_known(v___x_467_, 1);
v___x_468_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___closed__0));
return v___x_468_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_known___boxed(lean_object* v_fields_469_, lean_object* v_keys_470_){
_start:
{
lean_object* v_res_471_; 
v_res_471_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_known(v_fields_469_, v_keys_470_);
lean_dec_ref(v_keys_470_);
lean_dec_ref(v_fields_469_);
return v_res_471_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(lean_object* v_fields_475_, lean_object* v_key_476_, lean_object* v_expected_477_, lean_object* v_read_478_){
_start:
{
lean_object* v___x_479_; 
v___x_479_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_find_x3f(v_fields_475_, v_key_476_);
if (lean_obj_tag(v___x_479_) == 0)
{
lean_object* v___x_480_; 
lean_dec_ref(v_read_478_);
v___x_480_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__0));
return v___x_480_;
}
else
{
lean_object* v_val_481_; lean_object* v___x_483_; uint8_t v_isShared_484_; uint8_t v_isSharedCheck_510_; 
v_val_481_ = lean_ctor_get(v___x_479_, 0);
v_isSharedCheck_510_ = !lean_is_exclusive(v___x_479_);
if (v_isSharedCheck_510_ == 0)
{
v___x_483_ = v___x_479_;
v_isShared_484_ = v_isSharedCheck_510_;
goto v_resetjp_482_;
}
else
{
lean_inc(v_val_481_);
lean_dec(v___x_479_);
v___x_483_ = lean_box(0);
v_isShared_484_ = v_isSharedCheck_510_;
goto v_resetjp_482_;
}
v_resetjp_482_:
{
lean_object* v___x_485_; 
v___x_485_ = lean_apply_1(v_read_478_, v_val_481_);
if (lean_obj_tag(v___x_485_) == 0)
{
lean_object* v___x_487_; uint8_t v_isShared_488_; uint8_t v_isSharedCheck_497_; 
lean_del_object(v___x_483_);
v_isSharedCheck_497_ = !lean_is_exclusive(v___x_485_);
if (v_isSharedCheck_497_ == 0)
{
lean_object* v_unused_498_; 
v_unused_498_ = lean_ctor_get(v___x_485_, 0);
lean_dec(v_unused_498_);
v___x_487_ = v___x_485_;
v_isShared_488_ = v_isSharedCheck_497_;
goto v_resetjp_486_;
}
else
{
lean_dec(v___x_485_);
v___x_487_ = lean_box(0);
v_isShared_488_ = v_isSharedCheck_497_;
goto v_resetjp_486_;
}
v_resetjp_486_:
{
lean_object* v___x_489_; lean_object* v___x_490_; lean_object* v___x_491_; lean_object* v___x_492_; lean_object* v___x_493_; lean_object* v___x_495_; 
v___x_489_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_490_ = lean_string_append(v___x_489_, v_key_476_);
v___x_491_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___closed__1));
v___x_492_ = lean_string_append(v___x_490_, v___x_491_);
v___x_493_ = lean_string_append(v___x_492_, v_expected_477_);
if (v_isShared_488_ == 0)
{
lean_ctor_set(v___x_487_, 0, v___x_493_);
v___x_495_ = v___x_487_;
goto v_reusejp_494_;
}
else
{
lean_object* v_reuseFailAlloc_496_; 
v_reuseFailAlloc_496_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_496_, 0, v___x_493_);
v___x_495_ = v_reuseFailAlloc_496_;
goto v_reusejp_494_;
}
v_reusejp_494_:
{
return v___x_495_;
}
}
}
else
{
lean_object* v_a_499_; lean_object* v___x_501_; uint8_t v_isShared_502_; uint8_t v_isSharedCheck_509_; 
v_a_499_ = lean_ctor_get(v___x_485_, 0);
v_isSharedCheck_509_ = !lean_is_exclusive(v___x_485_);
if (v_isSharedCheck_509_ == 0)
{
v___x_501_ = v___x_485_;
v_isShared_502_ = v_isSharedCheck_509_;
goto v_resetjp_500_;
}
else
{
lean_inc(v_a_499_);
lean_dec(v___x_485_);
v___x_501_ = lean_box(0);
v_isShared_502_ = v_isSharedCheck_509_;
goto v_resetjp_500_;
}
v_resetjp_500_:
{
lean_object* v___x_504_; 
if (v_isShared_484_ == 0)
{
lean_ctor_set(v___x_483_, 0, v_a_499_);
v___x_504_ = v___x_483_;
goto v_reusejp_503_;
}
else
{
lean_object* v_reuseFailAlloc_508_; 
v_reuseFailAlloc_508_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_508_, 0, v_a_499_);
v___x_504_ = v_reuseFailAlloc_508_;
goto v_reusejp_503_;
}
v_reusejp_503_:
{
lean_object* v___x_506_; 
if (v_isShared_502_ == 0)
{
lean_ctor_set(v___x_501_, 0, v___x_504_);
v___x_506_ = v___x_501_;
goto v_reusejp_505_;
}
else
{
lean_object* v_reuseFailAlloc_507_; 
v_reuseFailAlloc_507_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_507_, 0, v___x_504_);
v___x_506_ = v_reuseFailAlloc_507_;
goto v_reusejp_505_;
}
v_reusejp_505_:
{
return v___x_506_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg___boxed(lean_object* v_fields_511_, lean_object* v_key_512_, lean_object* v_expected_513_, lean_object* v_read_514_){
_start:
{
lean_object* v_res_515_; 
v_res_515_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_511_, v_key_512_, v_expected_513_, v_read_514_);
lean_dec_ref(v_expected_513_);
lean_dec_ref(v_key_512_);
lean_dec_ref(v_fields_511_);
return v_res_515_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f(lean_object* v_00_u03b1_516_, lean_object* v_fields_517_, lean_object* v_key_518_, lean_object* v_expected_519_, lean_object* v_read_520_){
_start:
{
lean_object* v___x_521_; 
v___x_521_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_517_, v_key_518_, v_expected_519_, v_read_520_);
return v___x_521_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___boxed(lean_object* v_00_u03b1_522_, lean_object* v_fields_523_, lean_object* v_key_524_, lean_object* v_expected_525_, lean_object* v_read_526_){
_start:
{
lean_object* v_res_527_; 
v_res_527_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f(v_00_u03b1_522_, v_fields_523_, v_key_524_, v_expected_525_, v_read_526_);
lean_dec_ref(v_expected_525_);
lean_dec_ref(v_key_524_);
lean_dec_ref(v_fields_523_);
return v_res_527_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(lean_object* v_fields_530_, lean_object* v_key_531_){
_start:
{
lean_object* v___x_532_; lean_object* v___x_533_; lean_object* v___x_534_; 
v___x_532_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__0));
v___x_533_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___closed__1));
v___x_534_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_530_, v_key_531_, v___x_532_, v___x_533_);
return v___x_534_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f___boxed(lean_object* v_fields_535_, lean_object* v_key_536_){
_start:
{
lean_object* v_res_537_; 
v_res_537_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_535_, v_key_536_);
lean_dec_ref(v_key_536_);
lean_dec_ref(v_fields_535_);
return v_res_537_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f(lean_object* v_fields_540_, lean_object* v_key_541_){
_start:
{
lean_object* v___x_542_; lean_object* v___x_543_; lean_object* v___x_544_; 
v___x_542_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__0));
v___x_543_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___closed__1));
v___x_544_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_540_, v_key_541_, v___x_542_, v___x_543_);
return v___x_544_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f___boxed(lean_object* v_fields_545_, lean_object* v_key_546_){
_start:
{
lean_object* v_res_547_; 
v_res_547_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_bool_x3f(v_fields_545_, v_key_546_);
lean_dec_ref(v_key_546_);
lean_dec_ref(v_fields_545_);
return v_res_547_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f(lean_object* v_fields_550_, lean_object* v_key_551_){
_start:
{
lean_object* v___x_552_; lean_object* v___x_553_; lean_object* v___x_554_; 
v___x_552_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__0));
v___x_553_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___closed__1));
v___x_554_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_550_, v_key_551_, v___x_552_, v___x_553_);
return v___x_554_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f___boxed(lean_object* v_fields_555_, lean_object* v_key_556_){
_start:
{
lean_object* v_res_557_; 
v_res_557_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_nat_x3f(v_fields_555_, v_key_556_);
lean_dec_ref(v_key_556_);
lean_dec_ref(v_fields_555_);
return v_res_557_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0(size_t v_sz_558_, size_t v_i_559_, lean_object* v_bs_560_){
_start:
{
uint8_t v___x_561_; 
v___x_561_ = lean_usize_dec_lt(v_i_559_, v_sz_558_);
if (v___x_561_ == 0)
{
lean_object* v___x_562_; 
v___x_562_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_562_, 0, v_bs_560_);
return v___x_562_;
}
else
{
lean_object* v_v_563_; lean_object* v___x_564_; 
v_v_563_ = lean_array_uget_borrowed(v_bs_560_, v_i_559_);
lean_inc(v_v_563_);
v___x_564_ = l_Lean_Json_getStr_x3f(v_v_563_);
if (lean_obj_tag(v___x_564_) == 0)
{
lean_object* v_a_565_; lean_object* v___x_567_; uint8_t v_isShared_568_; uint8_t v_isSharedCheck_572_; 
lean_dec_ref(v_bs_560_);
v_a_565_ = lean_ctor_get(v___x_564_, 0);
v_isSharedCheck_572_ = !lean_is_exclusive(v___x_564_);
if (v_isSharedCheck_572_ == 0)
{
v___x_567_ = v___x_564_;
v_isShared_568_ = v_isSharedCheck_572_;
goto v_resetjp_566_;
}
else
{
lean_inc(v_a_565_);
lean_dec(v___x_564_);
v___x_567_ = lean_box(0);
v_isShared_568_ = v_isSharedCheck_572_;
goto v_resetjp_566_;
}
v_resetjp_566_:
{
lean_object* v___x_570_; 
if (v_isShared_568_ == 0)
{
v___x_570_ = v___x_567_;
goto v_reusejp_569_;
}
else
{
lean_object* v_reuseFailAlloc_571_; 
v_reuseFailAlloc_571_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_571_, 0, v_a_565_);
v___x_570_ = v_reuseFailAlloc_571_;
goto v_reusejp_569_;
}
v_reusejp_569_:
{
return v___x_570_;
}
}
}
else
{
lean_object* v_a_573_; lean_object* v___x_574_; lean_object* v_bs_x27_575_; size_t v___x_576_; size_t v___x_577_; lean_object* v___x_578_; 
v_a_573_ = lean_ctor_get(v___x_564_, 0);
lean_inc(v_a_573_);
lean_dec_ref_known(v___x_564_, 1);
v___x_574_ = lean_unsigned_to_nat(0u);
v_bs_x27_575_ = lean_array_uset(v_bs_560_, v_i_559_, v___x_574_);
v___x_576_ = ((size_t)1ULL);
v___x_577_ = lean_usize_add(v_i_559_, v___x_576_);
v___x_578_ = lean_array_uset(v_bs_x27_575_, v_i_559_, v_a_573_);
v_i_559_ = v___x_577_;
v_bs_560_ = v___x_578_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0___boxed(lean_object* v_sz_580_, lean_object* v_i_581_, lean_object* v_bs_582_){
_start:
{
size_t v_sz_boxed_583_; size_t v_i_boxed_584_; lean_object* v_res_585_; 
v_sz_boxed_583_ = lean_unbox_usize(v_sz_580_);
lean_dec(v_sz_580_);
v_i_boxed_584_ = lean_unbox_usize(v_i_581_);
lean_dec(v_i_581_);
v_res_585_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0(v_sz_boxed_583_, v_i_boxed_584_, v_bs_582_);
return v_res_585_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___lam__0(lean_object* v_j_586_){
_start:
{
lean_object* v___x_587_; 
v___x_587_ = l_Lean_Json_getArr_x3f(v_j_586_);
if (lean_obj_tag(v___x_587_) == 0)
{
lean_object* v_a_588_; lean_object* v___x_590_; uint8_t v_isShared_591_; uint8_t v_isSharedCheck_595_; 
v_a_588_ = lean_ctor_get(v___x_587_, 0);
v_isSharedCheck_595_ = !lean_is_exclusive(v___x_587_);
if (v_isSharedCheck_595_ == 0)
{
v___x_590_ = v___x_587_;
v_isShared_591_ = v_isSharedCheck_595_;
goto v_resetjp_589_;
}
else
{
lean_inc(v_a_588_);
lean_dec(v___x_587_);
v___x_590_ = lean_box(0);
v_isShared_591_ = v_isSharedCheck_595_;
goto v_resetjp_589_;
}
v_resetjp_589_:
{
lean_object* v___x_593_; 
if (v_isShared_591_ == 0)
{
v___x_593_ = v___x_590_;
goto v_reusejp_592_;
}
else
{
lean_object* v_reuseFailAlloc_594_; 
v_reuseFailAlloc_594_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_594_, 0, v_a_588_);
v___x_593_ = v_reuseFailAlloc_594_;
goto v_reusejp_592_;
}
v_reusejp_592_:
{
return v___x_593_;
}
}
}
else
{
lean_object* v_a_596_; size_t v_sz_597_; size_t v___x_598_; lean_object* v___x_599_; 
v_a_596_ = lean_ctor_get(v___x_587_, 0);
lean_inc(v_a_596_);
lean_dec_ref_known(v___x_587_, 1);
v_sz_597_ = lean_array_size(v_a_596_);
v___x_598_ = ((size_t)0ULL);
v___x_599_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_strings_spec__0(v_sz_597_, v___x_598_, v_a_596_);
return v___x_599_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings(lean_object* v_fields_604_, lean_object* v_key_605_){
_start:
{
lean_object* v___f_606_; lean_object* v___x_607_; lean_object* v___x_608_; 
v___f_606_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__0));
v___x_607_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__1));
v___x_608_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_604_, v_key_605_, v___x_607_, v___f_606_);
if (lean_obj_tag(v___x_608_) == 0)
{
lean_object* v_a_609_; lean_object* v___x_611_; uint8_t v_isShared_612_; uint8_t v_isSharedCheck_616_; 
v_a_609_ = lean_ctor_get(v___x_608_, 0);
v_isSharedCheck_616_ = !lean_is_exclusive(v___x_608_);
if (v_isSharedCheck_616_ == 0)
{
v___x_611_ = v___x_608_;
v_isShared_612_ = v_isSharedCheck_616_;
goto v_resetjp_610_;
}
else
{
lean_inc(v_a_609_);
lean_dec(v___x_608_);
v___x_611_ = lean_box(0);
v_isShared_612_ = v_isSharedCheck_616_;
goto v_resetjp_610_;
}
v_resetjp_610_:
{
lean_object* v___x_614_; 
if (v_isShared_612_ == 0)
{
v___x_614_ = v___x_611_;
goto v_reusejp_613_;
}
else
{
lean_object* v_reuseFailAlloc_615_; 
v_reuseFailAlloc_615_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_615_, 0, v_a_609_);
v___x_614_ = v_reuseFailAlloc_615_;
goto v_reusejp_613_;
}
v_reusejp_613_:
{
return v___x_614_;
}
}
}
else
{
lean_object* v_a_617_; lean_object* v___x_619_; uint8_t v_isShared_620_; uint8_t v_isSharedCheck_626_; 
v_a_617_ = lean_ctor_get(v___x_608_, 0);
v_isSharedCheck_626_ = !lean_is_exclusive(v___x_608_);
if (v_isSharedCheck_626_ == 0)
{
v___x_619_ = v___x_608_;
v_isShared_620_ = v_isSharedCheck_626_;
goto v_resetjp_618_;
}
else
{
lean_inc(v_a_617_);
lean_dec(v___x_608_);
v___x_619_ = lean_box(0);
v_isShared_620_ = v_isSharedCheck_626_;
goto v_resetjp_618_;
}
v_resetjp_618_:
{
if (lean_obj_tag(v_a_617_) == 0)
{
lean_object* v___x_621_; 
lean_del_object(v___x_619_);
v___x_621_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___closed__2));
return v___x_621_;
}
else
{
lean_object* v_val_622_; lean_object* v___x_624_; 
v_val_622_ = lean_ctor_get(v_a_617_, 0);
lean_inc(v_val_622_);
lean_dec_ref_known(v_a_617_, 1);
if (v_isShared_620_ == 0)
{
lean_ctor_set(v___x_619_, 0, v_val_622_);
v___x_624_ = v___x_619_;
goto v_reusejp_623_;
}
else
{
lean_object* v_reuseFailAlloc_625_; 
v_reuseFailAlloc_625_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_625_, 0, v_val_622_);
v___x_624_ = v_reuseFailAlloc_625_;
goto v_reusejp_623_;
}
v_reusejp_623_:
{
return v___x_624_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings___boxed(lean_object* v_fields_627_, lean_object* v_key_628_){
_start:
{
lean_object* v_res_629_; 
v_res_629_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings(v_fields_627_, v_key_628_);
lean_dec_ref(v_key_628_);
lean_dec_ref(v_fields_627_);
return v_res_629_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f(lean_object* v_fields_632_, lean_object* v_key_633_){
_start:
{
lean_object* v___x_634_; lean_object* v___x_635_; lean_object* v___x_636_; 
v___x_634_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__0));
v___x_635_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___closed__1));
v___x_636_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_632_, v_key_633_, v___x_634_, v___x_635_);
return v___x_636_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f___boxed(lean_object* v_fields_637_, lean_object* v_key_638_){
_start:
{
lean_object* v_res_639_; 
v_res_639_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_object_x3f(v_fields_637_, v_key_638_);
lean_dec_ref(v_key_638_);
lean_dec_ref(v_fields_637_);
return v_res_639_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0(size_t v_sz_640_, size_t v_i_641_, lean_object* v_bs_642_){
_start:
{
uint8_t v___x_643_; 
v___x_643_ = lean_usize_dec_lt(v_i_641_, v_sz_640_);
if (v___x_643_ == 0)
{
lean_object* v___x_644_; 
v___x_644_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_644_, 0, v_bs_642_);
return v___x_644_;
}
else
{
lean_object* v_v_645_; lean_object* v___x_646_; 
v_v_645_ = lean_array_uget_borrowed(v_bs_642_, v_i_641_);
lean_inc(v_v_645_);
v___x_646_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson(v_v_645_);
if (lean_obj_tag(v___x_646_) == 0)
{
lean_object* v_a_647_; lean_object* v___x_649_; uint8_t v_isShared_650_; uint8_t v_isSharedCheck_654_; 
lean_dec_ref(v_bs_642_);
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
lean_object* v_a_655_; lean_object* v___x_656_; lean_object* v_bs_x27_657_; size_t v___x_658_; size_t v___x_659_; lean_object* v___x_660_; 
v_a_655_ = lean_ctor_get(v___x_646_, 0);
lean_inc(v_a_655_);
lean_dec_ref_known(v___x_646_, 1);
v___x_656_ = lean_unsigned_to_nat(0u);
v_bs_x27_657_ = lean_array_uset(v_bs_642_, v_i_641_, v___x_656_);
v___x_658_ = ((size_t)1ULL);
v___x_659_ = lean_usize_add(v_i_641_, v___x_658_);
v___x_660_ = lean_array_uset(v_bs_x27_657_, v_i_641_, v_a_655_);
v_i_641_ = v___x_659_;
v_bs_642_ = v___x_660_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0___boxed(lean_object* v_sz_662_, lean_object* v_i_663_, lean_object* v_bs_664_){
_start:
{
size_t v_sz_boxed_665_; size_t v_i_boxed_666_; lean_object* v_res_667_; 
v_sz_boxed_665_ = lean_unbox_usize(v_sz_662_);
lean_dec(v_sz_662_);
v_i_boxed_666_ = lean_unbox_usize(v_i_663_);
lean_dec(v_i_663_);
v_res_667_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0(v_sz_boxed_665_, v_i_boxed_666_, v_bs_664_);
return v_res_667_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___lam__0(lean_object* v_j_668_){
_start:
{
lean_object* v___x_669_; 
v___x_669_ = l_Lean_Json_getArr_x3f(v_j_668_);
if (lean_obj_tag(v___x_669_) == 0)
{
lean_object* v_a_670_; lean_object* v___x_672_; uint8_t v_isShared_673_; uint8_t v_isSharedCheck_677_; 
v_a_670_ = lean_ctor_get(v___x_669_, 0);
v_isSharedCheck_677_ = !lean_is_exclusive(v___x_669_);
if (v_isSharedCheck_677_ == 0)
{
v___x_672_ = v___x_669_;
v_isShared_673_ = v_isSharedCheck_677_;
goto v_resetjp_671_;
}
else
{
lean_inc(v_a_670_);
lean_dec(v___x_669_);
v___x_672_ = lean_box(0);
v_isShared_673_ = v_isSharedCheck_677_;
goto v_resetjp_671_;
}
v_resetjp_671_:
{
lean_object* v___x_675_; 
if (v_isShared_673_ == 0)
{
v___x_675_ = v___x_672_;
goto v_reusejp_674_;
}
else
{
lean_object* v_reuseFailAlloc_676_; 
v_reuseFailAlloc_676_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_676_, 0, v_a_670_);
v___x_675_ = v_reuseFailAlloc_676_;
goto v_reusejp_674_;
}
v_reusejp_674_:
{
return v___x_675_;
}
}
}
else
{
lean_object* v_a_678_; size_t v_sz_679_; size_t v___x_680_; lean_object* v___x_681_; 
v_a_678_ = lean_ctor_get(v___x_669_, 0);
lean_inc(v_a_678_);
lean_dec_ref_known(v___x_669_, 1);
v_sz_679_ = lean_array_size(v_a_678_);
v___x_680_ = ((size_t)0ULL);
v___x_681_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Fields_objects_spec__0(v_sz_679_, v___x_680_, v_a_678_);
return v___x_681_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects(lean_object* v_fields_688_, lean_object* v_key_689_){
_start:
{
lean_object* v___f_690_; lean_object* v___x_691_; lean_object* v___x_692_; 
v___f_690_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__0));
v___x_691_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__1));
v___x_692_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_Fields_get_x3f___redArg(v_fields_688_, v_key_689_, v___x_691_, v___f_690_);
if (lean_obj_tag(v___x_692_) == 0)
{
lean_object* v_a_693_; lean_object* v___x_695_; uint8_t v_isShared_696_; uint8_t v_isSharedCheck_700_; 
v_a_693_ = lean_ctor_get(v___x_692_, 0);
v_isSharedCheck_700_ = !lean_is_exclusive(v___x_692_);
if (v_isSharedCheck_700_ == 0)
{
v___x_695_ = v___x_692_;
v_isShared_696_ = v_isSharedCheck_700_;
goto v_resetjp_694_;
}
else
{
lean_inc(v_a_693_);
lean_dec(v___x_692_);
v___x_695_ = lean_box(0);
v_isShared_696_ = v_isSharedCheck_700_;
goto v_resetjp_694_;
}
v_resetjp_694_:
{
lean_object* v___x_698_; 
if (v_isShared_696_ == 0)
{
v___x_698_ = v___x_695_;
goto v_reusejp_697_;
}
else
{
lean_object* v_reuseFailAlloc_699_; 
v_reuseFailAlloc_699_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_699_, 0, v_a_693_);
v___x_698_ = v_reuseFailAlloc_699_;
goto v_reusejp_697_;
}
v_reusejp_697_:
{
return v___x_698_;
}
}
}
else
{
lean_object* v_a_701_; lean_object* v___x_703_; uint8_t v_isShared_704_; uint8_t v_isSharedCheck_710_; 
v_a_701_ = lean_ctor_get(v___x_692_, 0);
v_isSharedCheck_710_ = !lean_is_exclusive(v___x_692_);
if (v_isSharedCheck_710_ == 0)
{
v___x_703_ = v___x_692_;
v_isShared_704_ = v_isSharedCheck_710_;
goto v_resetjp_702_;
}
else
{
lean_inc(v_a_701_);
lean_dec(v___x_692_);
v___x_703_ = lean_box(0);
v_isShared_704_ = v_isSharedCheck_710_;
goto v_resetjp_702_;
}
v_resetjp_702_:
{
if (lean_obj_tag(v_a_701_) == 0)
{
lean_object* v___x_705_; 
lean_del_object(v___x_703_);
v___x_705_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___closed__3));
return v___x_705_;
}
else
{
lean_object* v_val_706_; lean_object* v___x_708_; 
v_val_706_ = lean_ctor_get(v_a_701_, 0);
lean_inc(v_val_706_);
lean_dec_ref_known(v_a_701_, 1);
if (v_isShared_704_ == 0)
{
lean_ctor_set(v___x_703_, 0, v_val_706_);
v___x_708_ = v___x_703_;
goto v_reusejp_707_;
}
else
{
lean_object* v_reuseFailAlloc_709_; 
v_reuseFailAlloc_709_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_709_, 0, v_val_706_);
v___x_708_ = v_reuseFailAlloc_709_;
goto v_reusejp_707_;
}
v_reusejp_707_:
{
return v___x_708_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects___boxed(lean_object* v_fields_711_, lean_object* v_key_712_){
_start:
{
lean_object* v_res_713_; 
v_res_713_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects(v_fields_711_, v_key_712_);
lean_dec_ref(v_key_712_);
lean_dec_ref(v_fields_711_);
return v_res_713_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(lean_object* v_fields_716_, lean_object* v_key_717_){
_start:
{
lean_object* v___x_718_; 
v___x_718_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_716_, v_key_717_);
if (lean_obj_tag(v___x_718_) == 0)
{
lean_object* v_a_719_; lean_object* v___x_721_; uint8_t v_isShared_722_; uint8_t v_isSharedCheck_726_; 
v_a_719_ = lean_ctor_get(v___x_718_, 0);
v_isSharedCheck_726_ = !lean_is_exclusive(v___x_718_);
if (v_isSharedCheck_726_ == 0)
{
v___x_721_ = v___x_718_;
v_isShared_722_ = v_isSharedCheck_726_;
goto v_resetjp_720_;
}
else
{
lean_inc(v_a_719_);
lean_dec(v___x_718_);
v___x_721_ = lean_box(0);
v_isShared_722_ = v_isSharedCheck_726_;
goto v_resetjp_720_;
}
v_resetjp_720_:
{
lean_object* v___x_724_; 
if (v_isShared_722_ == 0)
{
v___x_724_ = v___x_721_;
goto v_reusejp_723_;
}
else
{
lean_object* v_reuseFailAlloc_725_; 
v_reuseFailAlloc_725_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_725_, 0, v_a_719_);
v___x_724_ = v_reuseFailAlloc_725_;
goto v_reusejp_723_;
}
v_reusejp_723_:
{
return v___x_724_;
}
}
}
else
{
lean_object* v_a_727_; lean_object* v___x_729_; uint8_t v_isShared_730_; uint8_t v_isSharedCheck_752_; 
v_a_727_ = lean_ctor_get(v___x_718_, 0);
v_isSharedCheck_752_ = !lean_is_exclusive(v___x_718_);
if (v_isSharedCheck_752_ == 0)
{
v___x_729_ = v___x_718_;
v_isShared_730_ = v_isSharedCheck_752_;
goto v_resetjp_728_;
}
else
{
lean_inc(v_a_727_);
lean_dec(v___x_718_);
v___x_729_ = lean_box(0);
v_isShared_730_ = v_isSharedCheck_752_;
goto v_resetjp_728_;
}
v_resetjp_728_:
{
if (lean_obj_tag(v_a_727_) == 1)
{
lean_object* v_val_731_; lean_object* v___x_732_; lean_object* v___x_733_; uint8_t v___x_734_; 
v_val_731_ = lean_ctor_get(v_a_727_, 0);
lean_inc(v_val_731_);
lean_dec_ref_known(v_a_727_, 1);
v___x_732_ = lean_string_utf8_byte_size(v_val_731_);
v___x_733_ = lean_unsigned_to_nat(0u);
v___x_734_ = lean_nat_dec_eq(v___x_732_, v___x_733_);
if (v___x_734_ == 0)
{
lean_object* v___x_736_; 
if (v_isShared_730_ == 0)
{
lean_ctor_set(v___x_729_, 0, v_val_731_);
v___x_736_ = v___x_729_;
goto v_reusejp_735_;
}
else
{
lean_object* v_reuseFailAlloc_737_; 
v_reuseFailAlloc_737_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_737_, 0, v_val_731_);
v___x_736_ = v_reuseFailAlloc_737_;
goto v_reusejp_735_;
}
v_reusejp_735_:
{
return v___x_736_;
}
}
else
{
lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v___x_740_; lean_object* v___x_741_; lean_object* v___x_743_; 
lean_dec(v_val_731_);
v___x_738_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_739_ = lean_string_append(v___x_738_, v_key_717_);
v___x_740_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__0));
v___x_741_ = lean_string_append(v___x_739_, v___x_740_);
if (v_isShared_730_ == 0)
{
lean_ctor_set_tag(v___x_729_, 0);
lean_ctor_set(v___x_729_, 0, v___x_741_);
v___x_743_ = v___x_729_;
goto v_reusejp_742_;
}
else
{
lean_object* v_reuseFailAlloc_744_; 
v_reuseFailAlloc_744_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_744_, 0, v___x_741_);
v___x_743_ = v_reuseFailAlloc_744_;
goto v_reusejp_742_;
}
v_reusejp_742_:
{
return v___x_743_;
}
}
}
else
{
lean_object* v___x_745_; lean_object* v___x_746_; lean_object* v___x_747_; lean_object* v___x_748_; lean_object* v___x_750_; 
lean_dec(v_a_727_);
v___x_745_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_746_ = lean_string_append(v___x_745_, v_key_717_);
v___x_747_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__1));
v___x_748_ = lean_string_append(v___x_746_, v___x_747_);
if (v_isShared_730_ == 0)
{
lean_ctor_set_tag(v___x_729_, 0);
lean_ctor_set(v___x_729_, 0, v___x_748_);
v___x_750_ = v___x_729_;
goto v_reusejp_749_;
}
else
{
lean_object* v_reuseFailAlloc_751_; 
v_reuseFailAlloc_751_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_751_, 0, v___x_748_);
v___x_750_ = v_reuseFailAlloc_751_;
goto v_reusejp_749_;
}
v_reusejp_749_:
{
return v___x_750_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___boxed(lean_object* v_fields_753_, lean_object* v_key_754_){
_start:
{
lean_object* v_res_755_; 
v_res_755_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(v_fields_753_, v_key_754_);
lean_dec_ref(v_key_754_);
lean_dec_ref(v_fields_753_);
return v_res_755_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_leanName(lean_object* v_text_756_){
_start:
{
lean_object* v___x_757_; 
v___x_757_ = l_String_toName(v_text_756_);
if (lean_obj_tag(v___x_757_) == 0)
{
lean_object* v___x_758_; 
v___x_758_ = lean_box(0);
return v___x_758_;
}
else
{
lean_object* v___x_759_; 
v___x_759_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_759_, 0, v___x_757_);
return v___x_759_;
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(lean_object* v_size_760_, lean_object* v_a_761_, lean_object* v_b_762_){
_start:
{
lean_object* v___x_763_; lean_object* v___x_764_; uint8_t v___x_765_; 
lean_inc_ref(v_size_760_);
lean_inc_ref(v_a_761_);
v___x_763_ = lean_apply_1(v_size_760_, v_a_761_);
lean_inc_ref(v_b_762_);
v___x_764_ = lean_apply_1(v_size_760_, v_b_762_);
v___x_765_ = lean_nat_dec_eq(v___x_763_, v___x_764_);
if (v___x_765_ == 0)
{
uint8_t v___x_766_; 
lean_dec_ref(v_b_762_);
lean_dec_ref(v_a_761_);
v___x_766_ = lean_nat_dec_lt(v___x_764_, v___x_763_);
lean_dec(v___x_763_);
lean_dec(v___x_764_);
return v___x_766_;
}
else
{
lean_object* v_ns_767_; lean_object* v_ns_768_; lean_object* v___x_769_; lean_object* v___x_770_; uint8_t v___x_771_; 
lean_dec(v___x_764_);
lean_dec(v___x_763_);
v_ns_767_ = lean_ctor_get(v_a_761_, 0);
lean_inc(v_ns_767_);
lean_dec_ref(v_a_761_);
v_ns_768_ = lean_ctor_get(v_b_762_, 0);
lean_inc(v_ns_768_);
lean_dec_ref(v_b_762_);
v___x_769_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_767_, v___x_765_);
v___x_770_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_768_, v___x_765_);
v___x_771_ = lean_string_dec_lt(v___x_769_, v___x_770_);
lean_dec_ref(v___x_770_);
lean_dec_ref(v___x_769_);
return v___x_771_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1___boxed(lean_object* v_size_772_, lean_object* v_a_773_, lean_object* v_b_774_){
_start:
{
uint8_t v_res_775_; lean_object* v_r_776_; 
v_res_775_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(v_size_772_, v_a_773_, v_b_774_);
v_r_776_ = lean_box(v_res_775_);
return v_r_776_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__0(lean_object* v_t_777_){
_start:
{
lean_object* v_ns_778_; lean_object* v___x_779_; lean_object* v___x_780_; 
v_ns_778_ = lean_ctor_get(v_t_777_, 0);
lean_inc(v_ns_778_);
lean_dec_ref(v_t_777_);
v___x_779_ = l_Lean_Name_components(v_ns_778_);
v___x_780_ = l_List_lengthTR___redArg(v___x_779_);
lean_dec(v___x_779_);
return v___x_780_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg(lean_object* v_hi_781_, lean_object* v_pivot_782_, lean_object* v_as_783_, lean_object* v_i_784_, lean_object* v_k_785_){
_start:
{
uint8_t v___y_787_; uint8_t v___x_796_; 
v___x_796_ = lean_nat_dec_lt(v_k_785_, v_hi_781_);
if (v___x_796_ == 0)
{
lean_object* v___x_797_; lean_object* v___x_798_; 
lean_dec(v_k_785_);
lean_dec_ref(v_pivot_782_);
v___x_797_ = lean_array_fswap(v_as_783_, v_i_784_, v_hi_781_);
v___x_798_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_798_, 0, v_i_784_);
lean_ctor_set(v___x_798_, 1, v___x_797_);
return v___x_798_;
}
else
{
lean_object* v___x_799_; lean_object* v___x_800_; lean_object* v___x_801_; uint8_t v___x_802_; 
v___x_799_ = lean_array_fget_borrowed(v_as_783_, v_k_785_);
lean_inc(v___x_799_);
v___x_800_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__0(v___x_799_);
lean_inc_ref(v_pivot_782_);
v___x_801_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__0(v_pivot_782_);
v___x_802_ = lean_nat_dec_eq(v___x_800_, v___x_801_);
if (v___x_802_ == 0)
{
uint8_t v___x_803_; 
v___x_803_ = lean_nat_dec_lt(v___x_801_, v___x_800_);
lean_dec(v___x_800_);
lean_dec(v___x_801_);
v___y_787_ = v___x_803_;
goto v___jp_786_;
}
else
{
lean_object* v_ns_804_; lean_object* v_ns_805_; lean_object* v___x_806_; lean_object* v___x_807_; uint8_t v___x_808_; 
lean_dec(v___x_801_);
lean_dec(v___x_800_);
v_ns_804_ = lean_ctor_get(v___x_799_, 0);
v_ns_805_ = lean_ctor_get(v_pivot_782_, 0);
lean_inc(v_ns_804_);
v___x_806_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_804_, v___x_802_);
lean_inc(v_ns_805_);
v___x_807_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_805_, v___x_802_);
v___x_808_ = lean_string_dec_lt(v___x_806_, v___x_807_);
lean_dec_ref(v___x_807_);
lean_dec_ref(v___x_806_);
v___y_787_ = v___x_808_;
goto v___jp_786_;
}
}
v___jp_786_:
{
if (v___y_787_ == 0)
{
lean_object* v___x_788_; lean_object* v___x_789_; 
v___x_788_ = lean_unsigned_to_nat(1u);
v___x_789_ = lean_nat_add(v_k_785_, v___x_788_);
lean_dec(v_k_785_);
v_k_785_ = v___x_789_;
goto _start;
}
else
{
lean_object* v___x_791_; lean_object* v___x_792_; lean_object* v___x_793_; lean_object* v___x_794_; 
v___x_791_ = lean_array_fswap(v_as_783_, v_i_784_, v_k_785_);
v___x_792_ = lean_unsigned_to_nat(1u);
v___x_793_ = lean_nat_add(v_i_784_, v___x_792_);
lean_dec(v_i_784_);
v___x_794_ = lean_nat_add(v_k_785_, v___x_792_);
lean_dec(v_k_785_);
v_as_783_ = v___x_791_;
v_i_784_ = v___x_793_;
v_k_785_ = v___x_794_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg___boxed(lean_object* v_hi_809_, lean_object* v_pivot_810_, lean_object* v_as_811_, lean_object* v_i_812_, lean_object* v_k_813_){
_start:
{
lean_object* v_res_814_; 
v_res_814_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg(v_hi_809_, v_pivot_810_, v_as_811_, v_i_812_, v_k_813_);
lean_dec(v_hi_809_);
return v_res_814_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(lean_object* v_n_816_, lean_object* v_as_817_, lean_object* v_lo_818_, lean_object* v_hi_819_){
_start:
{
lean_object* v___y_821_; uint8_t v___x_831_; 
v___x_831_ = lean_nat_dec_lt(v_lo_818_, v_hi_819_);
if (v___x_831_ == 0)
{
lean_dec(v_lo_818_);
return v_as_817_;
}
else
{
lean_object* v_size_832_; lean_object* v___x_833_; lean_object* v___x_834_; lean_object* v_mid_835_; lean_object* v___y_837_; lean_object* v___y_843_; lean_object* v___x_848_; lean_object* v___x_849_; uint8_t v___x_850_; 
v_size_832_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___closed__0));
v___x_833_ = lean_nat_add(v_lo_818_, v_hi_819_);
v___x_834_ = lean_unsigned_to_nat(1u);
v_mid_835_ = lean_nat_shiftr(v___x_833_, v___x_834_);
lean_dec(v___x_833_);
v___x_848_ = lean_array_fget_borrowed(v_as_817_, v_mid_835_);
v___x_849_ = lean_array_fget_borrowed(v_as_817_, v_lo_818_);
lean_inc(v___x_849_);
lean_inc(v___x_848_);
v___x_850_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(v_size_832_, v___x_848_, v___x_849_);
if (v___x_850_ == 0)
{
v___y_843_ = v_as_817_;
goto v___jp_842_;
}
else
{
lean_object* v___x_851_; 
v___x_851_ = lean_array_fswap(v_as_817_, v_lo_818_, v_mid_835_);
v___y_843_ = v___x_851_;
goto v___jp_842_;
}
v___jp_836_:
{
lean_object* v___x_838_; lean_object* v___x_839_; uint8_t v___x_840_; 
v___x_838_ = lean_array_fget_borrowed(v___y_837_, v_mid_835_);
v___x_839_ = lean_array_fget_borrowed(v___y_837_, v_hi_819_);
lean_inc(v___x_839_);
lean_inc(v___x_838_);
v___x_840_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(v_size_832_, v___x_838_, v___x_839_);
if (v___x_840_ == 0)
{
lean_dec(v_mid_835_);
v___y_821_ = v___y_837_;
goto v___jp_820_;
}
else
{
lean_object* v___x_841_; 
v___x_841_ = lean_array_fswap(v___y_837_, v_mid_835_, v_hi_819_);
lean_dec(v_mid_835_);
v___y_821_ = v___x_841_;
goto v___jp_820_;
}
}
v___jp_842_:
{
lean_object* v___x_844_; lean_object* v___x_845_; uint8_t v___x_846_; 
v___x_844_ = lean_array_fget_borrowed(v___y_843_, v_hi_819_);
v___x_845_ = lean_array_fget_borrowed(v___y_843_, v_lo_818_);
lean_inc(v___x_845_);
lean_inc(v___x_844_);
v___x_846_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___lam__1(v_size_832_, v___x_844_, v___x_845_);
if (v___x_846_ == 0)
{
v___y_837_ = v___y_843_;
goto v___jp_836_;
}
else
{
lean_object* v___x_847_; 
v___x_847_ = lean_array_fswap(v___y_843_, v_lo_818_, v_hi_819_);
v___y_837_ = v___x_847_;
goto v___jp_836_;
}
}
}
v___jp_820_:
{
lean_object* v_pivot_822_; lean_object* v___x_823_; lean_object* v_fst_824_; lean_object* v_snd_825_; uint8_t v___x_826_; 
v_pivot_822_ = lean_array_fget(v___y_821_, v_hi_819_);
lean_inc_n(v_lo_818_, 2);
v___x_823_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg(v_hi_819_, v_pivot_822_, v___y_821_, v_lo_818_, v_lo_818_);
v_fst_824_ = lean_ctor_get(v___x_823_, 0);
lean_inc(v_fst_824_);
v_snd_825_ = lean_ctor_get(v___x_823_, 1);
lean_inc(v_snd_825_);
lean_dec_ref(v___x_823_);
v___x_826_ = lean_nat_dec_le(v_hi_819_, v_fst_824_);
if (v___x_826_ == 0)
{
lean_object* v___x_827_; lean_object* v___x_828_; lean_object* v___x_829_; 
v___x_827_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(v_n_816_, v_snd_825_, v_lo_818_, v_fst_824_);
v___x_828_ = lean_unsigned_to_nat(1u);
v___x_829_ = lean_nat_add(v_fst_824_, v___x_828_);
lean_dec(v_fst_824_);
v_as_817_ = v___x_827_;
v_lo_818_ = v___x_829_;
goto _start;
}
else
{
lean_dec(v_fst_824_);
lean_dec(v_lo_818_);
return v_snd_825_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg___boxed(lean_object* v_n_852_, lean_object* v_as_853_, lean_object* v_lo_854_, lean_object* v_hi_855_){
_start:
{
lean_object* v_res_856_; 
v_res_856_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(v_n_852_, v_as_853_, v_lo_854_, v_hi_855_);
lean_dec(v_hi_855_);
lean_dec(v_n_852_);
return v_res_856_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sortTypeModules(lean_object* v_entries_857_){
_start:
{
lean_object* v___x_858_; lean_object* v___x_859_; uint8_t v___x_860_; 
v___x_858_ = lean_array_get_size(v_entries_857_);
v___x_859_ = lean_unsigned_to_nat(0u);
v___x_860_ = lean_nat_dec_eq(v___x_858_, v___x_859_);
if (v___x_860_ == 0)
{
lean_object* v___x_861_; lean_object* v___x_862_; lean_object* v___y_864_; uint8_t v___x_868_; 
v___x_861_ = lean_unsigned_to_nat(1u);
v___x_862_ = lean_nat_sub(v___x_858_, v___x_861_);
v___x_868_ = lean_nat_dec_le(v___x_859_, v___x_862_);
if (v___x_868_ == 0)
{
lean_inc(v___x_862_);
v___y_864_ = v___x_862_;
goto v___jp_863_;
}
else
{
v___y_864_ = v___x_859_;
goto v___jp_863_;
}
v___jp_863_:
{
uint8_t v___x_865_; 
v___x_865_ = lean_nat_dec_le(v___y_864_, v___x_862_);
if (v___x_865_ == 0)
{
lean_object* v___x_866_; 
lean_dec(v___x_862_);
lean_inc(v___y_864_);
v___x_866_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(v___x_858_, v_entries_857_, v___y_864_, v___y_864_);
lean_dec(v___y_864_);
return v___x_866_;
}
else
{
lean_object* v___x_867_; 
v___x_867_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(v___x_858_, v_entries_857_, v___y_864_, v___x_862_);
lean_dec(v___x_862_);
return v___x_867_;
}
}
}
else
{
return v_entries_857_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0(lean_object* v_n_869_, lean_object* v_as_870_, lean_object* v_lo_871_, lean_object* v_hi_872_, lean_object* v_w_873_, lean_object* v_hlo_874_, lean_object* v_hhi_875_){
_start:
{
lean_object* v___x_876_; 
v___x_876_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___redArg(v_n_869_, v_as_870_, v_lo_871_, v_hi_872_);
return v___x_876_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0___boxed(lean_object* v_n_877_, lean_object* v_as_878_, lean_object* v_lo_879_, lean_object* v_hi_880_, lean_object* v_w_881_, lean_object* v_hlo_882_, lean_object* v_hhi_883_){
_start:
{
lean_object* v_res_884_; 
v_res_884_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0(v_n_877_, v_as_878_, v_lo_879_, v_hi_880_, v_w_881_, v_hlo_882_, v_hhi_883_);
lean_dec(v_hi_880_);
lean_dec(v_n_877_);
return v_res_884_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0(lean_object* v_n_885_, lean_object* v_lo_886_, lean_object* v_hi_887_, lean_object* v_hhi_888_, lean_object* v_pivot_889_, lean_object* v_as_890_, lean_object* v_i_891_, lean_object* v_k_892_, lean_object* v_ilo_893_, lean_object* v_ik_894_, lean_object* v_w_895_){
_start:
{
lean_object* v___x_896_; 
v___x_896_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___redArg(v_hi_887_, v_pivot_889_, v_as_890_, v_i_891_, v_k_892_);
return v___x_896_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0___boxed(lean_object* v_n_897_, lean_object* v_lo_898_, lean_object* v_hi_899_, lean_object* v_hhi_900_, lean_object* v_pivot_901_, lean_object* v_as_902_, lean_object* v_i_903_, lean_object* v_k_904_, lean_object* v_ilo_905_, lean_object* v_ik_906_, lean_object* v_w_907_){
_start:
{
lean_object* v_res_908_; 
v_res_908_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_sortTypeModules_spec__0_spec__0(v_n_897_, v_lo_898_, v_hi_899_, v_hhi_900_, v_pivot_901_, v_as_902_, v_i_903_, v_k_904_, v_ilo_905_, v_ik_906_, v_w_907_);
lean_dec(v_hi_899_);
lean_dec(v_lo_898_);
lean_dec(v_n_897_);
return v_res_908_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0(lean_object* v_fst_909_, lean_object* v_as_910_, size_t v_i_911_, size_t v_stop_912_){
_start:
{
uint8_t v___x_913_; 
v___x_913_ = lean_usize_dec_eq(v_i_911_, v_stop_912_);
if (v___x_913_ == 0)
{
lean_object* v___x_914_; lean_object* v_ns_915_; lean_object* v_ns_916_; uint8_t v___x_917_; 
v___x_914_ = lean_array_uget_borrowed(v_as_910_, v_i_911_);
v_ns_915_ = lean_ctor_get(v___x_914_, 0);
v_ns_916_ = lean_ctor_get(v_fst_909_, 0);
v___x_917_ = lean_name_eq(v_ns_915_, v_ns_916_);
if (v___x_917_ == 0)
{
size_t v___x_918_; size_t v___x_919_; 
v___x_918_ = ((size_t)1ULL);
v___x_919_ = lean_usize_add(v_i_911_, v___x_918_);
v_i_911_ = v___x_919_;
goto _start;
}
else
{
return v___x_917_;
}
}
else
{
uint8_t v___x_921_; 
v___x_921_ = 0;
return v___x_921_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0___boxed(lean_object* v_fst_922_, lean_object* v_as_923_, lean_object* v_i_924_, lean_object* v_stop_925_){
_start:
{
size_t v_i_boxed_926_; size_t v_stop_boxed_927_; uint8_t v_res_928_; lean_object* v_r_929_; 
v_i_boxed_926_ = lean_unbox_usize(v_i_924_);
lean_dec(v_i_924_);
v_stop_boxed_927_ = lean_unbox_usize(v_stop_925_);
lean_dec(v_stop_925_);
v_res_928_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0(v_fst_922_, v_as_923_, v_i_boxed_926_, v_stop_boxed_927_);
lean_dec_ref(v_as_923_);
lean_dec_ref(v_fst_922_);
v_r_929_ = lean_box(v_res_928_);
return v_r_929_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1(lean_object* v_entries_932_, lean_object* v_as_933_, size_t v_sz_934_, size_t v_i_935_, lean_object* v_b_936_){
_start:
{
lean_object* v_a_938_; uint8_t v___x_942_; 
v___x_942_ = lean_usize_dec_lt(v_i_935_, v_sz_934_);
if (v___x_942_ == 0)
{
lean_object* v___x_943_; 
v___x_943_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_943_, 0, v_b_936_);
return v___x_943_;
}
else
{
lean_object* v_a_944_; lean_object* v_fst_945_; lean_object* v_snd_946_; lean_object* v___x_947_; lean_object* v___x_948_; lean_object* v___x_949_; lean_object* v___x_950_; uint8_t v___x_951_; 
v_a_944_ = lean_array_uget_borrowed(v_as_933_, v_i_935_);
v_fst_945_ = lean_ctor_get(v_a_944_, 0);
v_snd_946_ = lean_ctor_get(v_a_944_, 1);
v___x_947_ = lean_box(0);
v___x_948_ = lean_unsigned_to_nat(0u);
lean_inc(v_snd_946_);
v___x_949_ = l_Array_extract___redArg(v_entries_932_, v___x_948_, v_snd_946_);
v___x_950_ = lean_array_get_size(v___x_949_);
v___x_951_ = lean_nat_dec_lt(v___x_948_, v___x_950_);
if (v___x_951_ == 0)
{
lean_dec_ref(v___x_949_);
v_a_938_ = v___x_947_;
goto v___jp_937_;
}
else
{
if (v___x_951_ == 0)
{
lean_dec_ref(v___x_949_);
v_a_938_ = v___x_947_;
goto v___jp_937_;
}
else
{
size_t v___x_952_; size_t v___x_953_; uint8_t v___x_954_; 
v___x_952_ = ((size_t)0ULL);
v___x_953_ = lean_usize_of_nat(v___x_950_);
v___x_954_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_typeModules_spec__0(v_fst_945_, v___x_949_, v___x_952_, v___x_953_);
lean_dec_ref(v___x_949_);
if (v___x_954_ == 0)
{
v_a_938_ = v___x_947_;
goto v___jp_937_;
}
else
{
lean_object* v_ns_955_; lean_object* v___x_956_; lean_object* v___x_957_; lean_object* v___x_958_; lean_object* v___x_959_; lean_object* v___x_960_; lean_object* v___x_961_; 
v_ns_955_ = lean_ctor_get(v_fst_945_, 0);
v___x_956_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__0));
lean_inc(v_ns_955_);
v___x_957_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_955_, v___x_954_);
v___x_958_ = lean_string_append(v___x_956_, v___x_957_);
lean_dec_ref(v___x_957_);
v___x_959_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___closed__1));
v___x_960_ = lean_string_append(v___x_958_, v___x_959_);
v___x_961_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_961_, 0, v___x_960_);
return v___x_961_;
}
}
}
}
v___jp_937_:
{
size_t v___x_939_; size_t v___x_940_; 
v___x_939_ = ((size_t)1ULL);
v___x_940_ = lean_usize_add(v_i_935_, v___x_939_);
v_i_935_ = v___x_940_;
v_b_936_ = v_a_938_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1___boxed(lean_object* v_entries_962_, lean_object* v_as_963_, lean_object* v_sz_964_, lean_object* v_i_965_, lean_object* v_b_966_){
_start:
{
size_t v_sz_boxed_967_; size_t v_i_boxed_968_; lean_object* v_res_969_; 
v_sz_boxed_967_ = lean_unbox_usize(v_sz_964_);
lean_dec(v_sz_964_);
v_i_boxed_968_ = lean_unbox_usize(v_i_965_);
lean_dec(v_i_965_);
v_res_969_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1(v_entries_962_, v_as_963_, v_sz_boxed_967_, v_i_boxed_968_, v_b_966_);
lean_dec_ref(v_as_963_);
lean_dec_ref(v_entries_962_);
return v_res_969_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_typeModules(lean_object* v_entries_970_){
_start:
{
lean_object* v___x_971_; lean_object* v___x_972_; lean_object* v___x_973_; size_t v_sz_974_; size_t v___x_975_; lean_object* v___x_976_; 
v___x_971_ = lean_unsigned_to_nat(0u);
lean_inc_ref(v_entries_970_);
v___x_972_ = l_Array_zipIdx___redArg(v_entries_970_, v___x_971_);
v___x_973_ = lean_box(0);
v_sz_974_ = lean_array_size(v___x_972_);
v___x_975_ = ((size_t)0ULL);
v___x_976_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_typeModules_spec__1(v_entries_970_, v___x_972_, v_sz_974_, v___x_975_, v___x_973_);
lean_dec_ref(v___x_972_);
if (lean_obj_tag(v___x_976_) == 0)
{
lean_object* v_a_977_; lean_object* v___x_979_; uint8_t v_isShared_980_; uint8_t v_isSharedCheck_984_; 
lean_dec_ref(v_entries_970_);
v_a_977_ = lean_ctor_get(v___x_976_, 0);
v_isSharedCheck_984_ = !lean_is_exclusive(v___x_976_);
if (v_isSharedCheck_984_ == 0)
{
v___x_979_ = v___x_976_;
v_isShared_980_ = v_isSharedCheck_984_;
goto v_resetjp_978_;
}
else
{
lean_inc(v_a_977_);
lean_dec(v___x_976_);
v___x_979_ = lean_box(0);
v_isShared_980_ = v_isSharedCheck_984_;
goto v_resetjp_978_;
}
v_resetjp_978_:
{
lean_object* v___x_982_; 
if (v_isShared_980_ == 0)
{
v___x_982_ = v___x_979_;
goto v_reusejp_981_;
}
else
{
lean_object* v_reuseFailAlloc_983_; 
v_reuseFailAlloc_983_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_983_, 0, v_a_977_);
v___x_982_ = v_reuseFailAlloc_983_;
goto v_reusejp_981_;
}
v_reusejp_981_:
{
return v___x_982_;
}
}
}
else
{
lean_object* v___x_986_; uint8_t v_isShared_987_; uint8_t v_isSharedCheck_992_; 
v_isSharedCheck_992_ = !lean_is_exclusive(v___x_976_);
if (v_isSharedCheck_992_ == 0)
{
lean_object* v_unused_993_; 
v_unused_993_ = lean_ctor_get(v___x_976_, 0);
lean_dec(v_unused_993_);
v___x_986_ = v___x_976_;
v_isShared_987_ = v_isSharedCheck_992_;
goto v_resetjp_985_;
}
else
{
lean_dec(v___x_976_);
v___x_986_ = lean_box(0);
v_isShared_987_ = v_isSharedCheck_992_;
goto v_resetjp_985_;
}
v_resetjp_985_:
{
lean_object* v___x_988_; lean_object* v___x_990_; 
v___x_988_ = lp_leanfran_x2dcpp_Leanfran_Module_sortTypeModules(v_entries_970_);
if (v_isShared_987_ == 0)
{
lean_ctor_set(v___x_986_, 0, v___x_988_);
v___x_990_ = v___x_986_;
goto v_reusejp_989_;
}
else
{
lean_object* v_reuseFailAlloc_991_; 
v_reuseFailAlloc_991_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_991_, 0, v___x_988_);
v___x_990_ = v_reuseFailAlloc_991_;
goto v_reusejp_989_;
}
v_reusejp_989_:
{
return v___x_990_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule(lean_object* v_fields_1002_){
_start:
{
lean_object* v___x_1003_; lean_object* v___x_1004_; lean_object* v___x_1005_; lean_object* v___x_1006_; 
v___x_1003_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13));
v___x_1004_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0));
v___x_1005_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__1));
v___x_1006_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_known(v_fields_1002_, v___x_1005_);
if (lean_obj_tag(v___x_1006_) == 0)
{
lean_object* v_a_1007_; lean_object* v___x_1009_; uint8_t v_isShared_1010_; uint8_t v_isSharedCheck_1014_; 
v_a_1007_ = lean_ctor_get(v___x_1006_, 0);
v_isSharedCheck_1014_ = !lean_is_exclusive(v___x_1006_);
if (v_isSharedCheck_1014_ == 0)
{
v___x_1009_ = v___x_1006_;
v_isShared_1010_ = v_isSharedCheck_1014_;
goto v_resetjp_1008_;
}
else
{
lean_inc(v_a_1007_);
lean_dec(v___x_1006_);
v___x_1009_ = lean_box(0);
v_isShared_1010_ = v_isSharedCheck_1014_;
goto v_resetjp_1008_;
}
v_resetjp_1008_:
{
lean_object* v___x_1012_; 
if (v_isShared_1010_ == 0)
{
v___x_1012_ = v___x_1009_;
goto v_reusejp_1011_;
}
else
{
lean_object* v_reuseFailAlloc_1013_; 
v_reuseFailAlloc_1013_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1013_, 0, v_a_1007_);
v___x_1012_ = v_reuseFailAlloc_1013_;
goto v_reusejp_1011_;
}
v_reusejp_1011_:
{
return v___x_1012_;
}
}
}
else
{
lean_object* v___x_1015_; 
lean_dec_ref_known(v___x_1006_, 1);
v___x_1015_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(v_fields_1002_, v___x_1003_);
if (lean_obj_tag(v___x_1015_) == 0)
{
lean_object* v_a_1016_; lean_object* v___x_1018_; uint8_t v_isShared_1019_; uint8_t v_isSharedCheck_1023_; 
v_a_1016_ = lean_ctor_get(v___x_1015_, 0);
v_isSharedCheck_1023_ = !lean_is_exclusive(v___x_1015_);
if (v_isSharedCheck_1023_ == 0)
{
v___x_1018_ = v___x_1015_;
v_isShared_1019_ = v_isSharedCheck_1023_;
goto v_resetjp_1017_;
}
else
{
lean_inc(v_a_1016_);
lean_dec(v___x_1015_);
v___x_1018_ = lean_box(0);
v_isShared_1019_ = v_isSharedCheck_1023_;
goto v_resetjp_1017_;
}
v_resetjp_1017_:
{
lean_object* v___x_1021_; 
if (v_isShared_1019_ == 0)
{
v___x_1021_ = v___x_1018_;
goto v_reusejp_1020_;
}
else
{
lean_object* v_reuseFailAlloc_1022_; 
v_reuseFailAlloc_1022_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1022_, 0, v_a_1016_);
v___x_1021_ = v_reuseFailAlloc_1022_;
goto v_reusejp_1020_;
}
v_reusejp_1020_:
{
return v___x_1021_;
}
}
}
else
{
lean_object* v_a_1024_; lean_object* v___x_1026_; uint8_t v_isShared_1027_; uint8_t v_isSharedCheck_1055_; 
v_a_1024_ = lean_ctor_get(v___x_1015_, 0);
v_isSharedCheck_1055_ = !lean_is_exclusive(v___x_1015_);
if (v_isSharedCheck_1055_ == 0)
{
v___x_1026_ = v___x_1015_;
v_isShared_1027_ = v_isSharedCheck_1055_;
goto v_resetjp_1025_;
}
else
{
lean_inc(v_a_1024_);
lean_dec(v___x_1015_);
v___x_1026_ = lean_box(0);
v_isShared_1027_ = v_isSharedCheck_1055_;
goto v_resetjp_1025_;
}
v_resetjp_1025_:
{
lean_object* v___x_1028_; 
lean_inc(v_a_1024_);
v___x_1028_ = lp_leanfran_x2dcpp_Leanfran_Module_leanName(v_a_1024_);
if (lean_obj_tag(v___x_1028_) == 1)
{
lean_object* v_val_1029_; lean_object* v___x_1030_; 
lean_del_object(v___x_1026_);
lean_dec(v_a_1024_);
v_val_1029_ = lean_ctor_get(v___x_1028_, 0);
lean_inc(v_val_1029_);
lean_dec_ref_known(v___x_1028_, 1);
v___x_1030_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(v_fields_1002_, v___x_1004_);
if (lean_obj_tag(v___x_1030_) == 0)
{
lean_object* v_a_1031_; lean_object* v___x_1033_; uint8_t v_isShared_1034_; uint8_t v_isSharedCheck_1038_; 
lean_dec(v_val_1029_);
v_a_1031_ = lean_ctor_get(v___x_1030_, 0);
v_isSharedCheck_1038_ = !lean_is_exclusive(v___x_1030_);
if (v_isSharedCheck_1038_ == 0)
{
v___x_1033_ = v___x_1030_;
v_isShared_1034_ = v_isSharedCheck_1038_;
goto v_resetjp_1032_;
}
else
{
lean_inc(v_a_1031_);
lean_dec(v___x_1030_);
v___x_1033_ = lean_box(0);
v_isShared_1034_ = v_isSharedCheck_1038_;
goto v_resetjp_1032_;
}
v_resetjp_1032_:
{
lean_object* v___x_1036_; 
if (v_isShared_1034_ == 0)
{
v___x_1036_ = v___x_1033_;
goto v_reusejp_1035_;
}
else
{
lean_object* v_reuseFailAlloc_1037_; 
v_reuseFailAlloc_1037_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1037_, 0, v_a_1031_);
v___x_1036_ = v_reuseFailAlloc_1037_;
goto v_reusejp_1035_;
}
v_reusejp_1035_:
{
return v___x_1036_;
}
}
}
else
{
lean_object* v_a_1039_; lean_object* v___x_1041_; uint8_t v_isShared_1042_; uint8_t v_isSharedCheck_1047_; 
v_a_1039_ = lean_ctor_get(v___x_1030_, 0);
v_isSharedCheck_1047_ = !lean_is_exclusive(v___x_1030_);
if (v_isSharedCheck_1047_ == 0)
{
v___x_1041_ = v___x_1030_;
v_isShared_1042_ = v_isSharedCheck_1047_;
goto v_resetjp_1040_;
}
else
{
lean_inc(v_a_1039_);
lean_dec(v___x_1030_);
v___x_1041_ = lean_box(0);
v_isShared_1042_ = v_isSharedCheck_1047_;
goto v_resetjp_1040_;
}
v_resetjp_1040_:
{
lean_object* v___x_1043_; lean_object* v___x_1045_; 
v___x_1043_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1043_, 0, v_val_1029_);
lean_ctor_set(v___x_1043_, 1, v_a_1039_);
if (v_isShared_1042_ == 0)
{
lean_ctor_set(v___x_1041_, 0, v___x_1043_);
v___x_1045_ = v___x_1041_;
goto v_reusejp_1044_;
}
else
{
lean_object* v_reuseFailAlloc_1046_; 
v_reuseFailAlloc_1046_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1046_, 0, v___x_1043_);
v___x_1045_ = v_reuseFailAlloc_1046_;
goto v_reusejp_1044_;
}
v_reusejp_1044_:
{
return v___x_1045_;
}
}
}
}
else
{
lean_object* v___x_1048_; lean_object* v___x_1049_; lean_object* v___x_1050_; lean_object* v___x_1051_; lean_object* v___x_1053_; 
lean_dec(v___x_1028_);
v___x_1048_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_1049_ = lean_string_append(v___x_1048_, v_a_1024_);
lean_dec(v_a_1024_);
v___x_1050_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__2));
v___x_1051_ = lean_string_append(v___x_1049_, v___x_1050_);
if (v_isShared_1027_ == 0)
{
lean_ctor_set_tag(v___x_1026_, 0);
lean_ctor_set(v___x_1026_, 0, v___x_1051_);
v___x_1053_ = v___x_1026_;
goto v_reusejp_1052_;
}
else
{
lean_object* v_reuseFailAlloc_1054_; 
v_reuseFailAlloc_1054_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1054_, 0, v___x_1051_);
v___x_1053_ = v_reuseFailAlloc_1054_;
goto v_reusejp_1052_;
}
v_reusejp_1052_:
{
return v___x_1053_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___boxed(lean_object* v_fields_1056_){
_start:
{
lean_object* v_res_1057_; 
v_res_1057_ = lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule(v_fields_1056_);
lean_dec_ref(v_fields_1056_);
return v_res_1057_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg(lean_object* v_key_1059_, lean_object* v_result_1060_){
_start:
{
if (lean_obj_tag(v_result_1060_) == 0)
{
lean_object* v_a_1061_; lean_object* v___x_1063_; uint8_t v_isShared_1064_; uint8_t v_isSharedCheck_1073_; 
v_a_1061_ = lean_ctor_get(v_result_1060_, 0);
v_isSharedCheck_1073_ = !lean_is_exclusive(v_result_1060_);
if (v_isSharedCheck_1073_ == 0)
{
v___x_1063_ = v_result_1060_;
v_isShared_1064_ = v_isSharedCheck_1073_;
goto v_resetjp_1062_;
}
else
{
lean_inc(v_a_1061_);
lean_dec(v_result_1060_);
v___x_1063_ = lean_box(0);
v_isShared_1064_ = v_isSharedCheck_1073_;
goto v_resetjp_1062_;
}
v_resetjp_1062_:
{
lean_object* v___x_1065_; lean_object* v___x_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; lean_object* v___x_1069_; lean_object* v___x_1071_; 
v___x_1065_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_1066_ = lean_string_append(v___x_1065_, v_key_1059_);
v___x_1067_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___closed__0));
v___x_1068_ = lean_string_append(v___x_1066_, v___x_1067_);
v___x_1069_ = lean_string_append(v___x_1068_, v_a_1061_);
lean_dec(v_a_1061_);
if (v_isShared_1064_ == 0)
{
lean_ctor_set(v___x_1063_, 0, v___x_1069_);
v___x_1071_ = v___x_1063_;
goto v_reusejp_1070_;
}
else
{
lean_object* v_reuseFailAlloc_1072_; 
v_reuseFailAlloc_1072_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1072_, 0, v___x_1069_);
v___x_1071_ = v_reuseFailAlloc_1072_;
goto v_reusejp_1070_;
}
v_reusejp_1070_:
{
return v___x_1071_;
}
}
}
else
{
return v_result_1060_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg___boxed(lean_object* v_key_1074_, lean_object* v_result_1075_){
_start:
{
lean_object* v_res_1076_; 
v_res_1076_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg(v_key_1074_, v_result_1075_);
lean_dec_ref(v_key_1074_);
return v_res_1076_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named(lean_object* v_00_u03b1_1077_, lean_object* v_key_1078_, lean_object* v_result_1079_){
_start:
{
lean_object* v___x_1080_; 
v___x_1080_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg(v_key_1078_, v_result_1079_);
return v___x_1080_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___boxed(lean_object* v_00_u03b1_1081_, lean_object* v_key_1082_, lean_object* v_result_1083_){
_start:
{
lean_object* v_res_1084_; 
v_res_1084_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named(v_00_u03b1_1081_, v_key_1082_, v_result_1083_);
lean_dec_ref(v_key_1082_);
return v_res_1084_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName(lean_object* v_key_1086_, lean_object* v_text_1087_){
_start:
{
lean_object* v___x_1088_; 
lean_inc_ref(v_text_1087_);
v___x_1088_ = lp_leanfran_x2dcpp_Leanfran_Module_leanName(v_text_1087_);
if (lean_obj_tag(v___x_1088_) == 0)
{
lean_object* v___x_1089_; lean_object* v___x_1090_; lean_object* v___x_1091_; lean_object* v___x_1092_; lean_object* v___x_1093_; lean_object* v___x_1094_; lean_object* v___x_1095_; lean_object* v___x_1096_; 
v___x_1089_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
v___x_1090_ = lean_string_append(v___x_1089_, v_key_1086_);
v___x_1091_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___closed__0));
v___x_1092_ = lean_string_append(v___x_1090_, v___x_1091_);
v___x_1093_ = lean_string_append(v___x_1092_, v_text_1087_);
lean_dec_ref(v_text_1087_);
v___x_1094_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__2));
v___x_1095_ = lean_string_append(v___x_1093_, v___x_1094_);
v___x_1096_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1096_, 0, v___x_1095_);
return v___x_1096_;
}
else
{
lean_object* v_val_1097_; lean_object* v___x_1099_; uint8_t v_isShared_1100_; uint8_t v_isSharedCheck_1104_; 
lean_dec_ref(v_text_1087_);
v_val_1097_ = lean_ctor_get(v___x_1088_, 0);
v_isSharedCheck_1104_ = !lean_is_exclusive(v___x_1088_);
if (v_isSharedCheck_1104_ == 0)
{
v___x_1099_ = v___x_1088_;
v_isShared_1100_ = v_isSharedCheck_1104_;
goto v_resetjp_1098_;
}
else
{
lean_inc(v_val_1097_);
lean_dec(v___x_1088_);
v___x_1099_ = lean_box(0);
v_isShared_1100_ = v_isSharedCheck_1104_;
goto v_resetjp_1098_;
}
v_resetjp_1098_:
{
lean_object* v___x_1102_; 
if (v_isShared_1100_ == 0)
{
v___x_1102_ = v___x_1099_;
goto v_reusejp_1101_;
}
else
{
lean_object* v_reuseFailAlloc_1103_; 
v_reuseFailAlloc_1103_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1103_, 0, v_val_1097_);
v___x_1102_ = v_reuseFailAlloc_1103_;
goto v_reusejp_1101_;
}
v_reusejp_1101_:
{
return v___x_1102_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName___boxed(lean_object* v_key_1105_, lean_object* v_text_1106_){
_start:
{
lean_object* v_res_1107_; 
v_res_1107_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName(v_key_1105_, v_text_1106_);
lean_dec_ref(v_key_1105_);
return v_res_1107_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1(size_t v_sz_1108_, size_t v_i_1109_, lean_object* v_bs_1110_){
_start:
{
uint8_t v___x_1111_; 
v___x_1111_ = lean_usize_dec_lt(v_i_1109_, v_sz_1108_);
if (v___x_1111_ == 0)
{
lean_object* v___x_1112_; 
v___x_1112_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1112_, 0, v_bs_1110_);
return v___x_1112_;
}
else
{
lean_object* v_v_1113_; lean_object* v___x_1114_; 
v_v_1113_ = lean_array_uget_borrowed(v_bs_1110_, v_i_1109_);
v___x_1114_ = lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule(v_v_1113_);
if (lean_obj_tag(v___x_1114_) == 0)
{
lean_object* v_a_1115_; lean_object* v___x_1117_; uint8_t v_isShared_1118_; uint8_t v_isSharedCheck_1122_; 
lean_dec_ref(v_bs_1110_);
v_a_1115_ = lean_ctor_get(v___x_1114_, 0);
v_isSharedCheck_1122_ = !lean_is_exclusive(v___x_1114_);
if (v_isSharedCheck_1122_ == 0)
{
v___x_1117_ = v___x_1114_;
v_isShared_1118_ = v_isSharedCheck_1122_;
goto v_resetjp_1116_;
}
else
{
lean_inc(v_a_1115_);
lean_dec(v___x_1114_);
v___x_1117_ = lean_box(0);
v_isShared_1118_ = v_isSharedCheck_1122_;
goto v_resetjp_1116_;
}
v_resetjp_1116_:
{
lean_object* v___x_1120_; 
if (v_isShared_1118_ == 0)
{
v___x_1120_ = v___x_1117_;
goto v_reusejp_1119_;
}
else
{
lean_object* v_reuseFailAlloc_1121_; 
v_reuseFailAlloc_1121_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1121_, 0, v_a_1115_);
v___x_1120_ = v_reuseFailAlloc_1121_;
goto v_reusejp_1119_;
}
v_reusejp_1119_:
{
return v___x_1120_;
}
}
}
else
{
lean_object* v_a_1123_; lean_object* v___x_1124_; lean_object* v_bs_x27_1125_; size_t v___x_1126_; size_t v___x_1127_; lean_object* v___x_1128_; 
v_a_1123_ = lean_ctor_get(v___x_1114_, 0);
lean_inc(v_a_1123_);
lean_dec_ref_known(v___x_1114_, 1);
v___x_1124_ = lean_unsigned_to_nat(0u);
v_bs_x27_1125_ = lean_array_uset(v_bs_1110_, v_i_1109_, v___x_1124_);
v___x_1126_ = ((size_t)1ULL);
v___x_1127_ = lean_usize_add(v_i_1109_, v___x_1126_);
v___x_1128_ = lean_array_uset(v_bs_x27_1125_, v_i_1109_, v_a_1123_);
v_i_1109_ = v___x_1127_;
v_bs_1110_ = v___x_1128_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1___boxed(lean_object* v_sz_1130_, lean_object* v_i_1131_, lean_object* v_bs_1132_){
_start:
{
size_t v_sz_boxed_1133_; size_t v_i_boxed_1134_; lean_object* v_res_1135_; 
v_sz_boxed_1133_ = lean_unbox_usize(v_sz_1130_);
lean_dec(v_sz_1130_);
v_i_boxed_1134_ = lean_unbox_usize(v_i_1131_);
lean_dec(v_i_1131_);
v_res_1135_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1(v_sz_boxed_1133_, v_i_boxed_1134_, v_bs_1132_);
return v_res_1135_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0(size_t v_sz_1136_, size_t v_i_1137_, lean_object* v_bs_1138_){
_start:
{
uint8_t v___x_1139_; 
v___x_1139_ = lean_usize_dec_lt(v_i_1137_, v_sz_1136_);
if (v___x_1139_ == 0)
{
lean_object* v___x_1140_; 
v___x_1140_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1140_, 0, v_bs_1138_);
return v___x_1140_;
}
else
{
lean_object* v___x_1141_; lean_object* v_v_1142_; lean_object* v___x_1143_; 
v___x_1141_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8));
v_v_1142_ = lean_array_uget_borrowed(v_bs_1138_, v_i_1137_);
lean_inc(v_v_1142_);
v___x_1143_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName(v___x_1141_, v_v_1142_);
if (lean_obj_tag(v___x_1143_) == 0)
{
lean_object* v_a_1144_; lean_object* v___x_1146_; uint8_t v_isShared_1147_; uint8_t v_isSharedCheck_1151_; 
lean_dec_ref(v_bs_1138_);
v_a_1144_ = lean_ctor_get(v___x_1143_, 0);
v_isSharedCheck_1151_ = !lean_is_exclusive(v___x_1143_);
if (v_isSharedCheck_1151_ == 0)
{
v___x_1146_ = v___x_1143_;
v_isShared_1147_ = v_isSharedCheck_1151_;
goto v_resetjp_1145_;
}
else
{
lean_inc(v_a_1144_);
lean_dec(v___x_1143_);
v___x_1146_ = lean_box(0);
v_isShared_1147_ = v_isSharedCheck_1151_;
goto v_resetjp_1145_;
}
v_resetjp_1145_:
{
lean_object* v___x_1149_; 
if (v_isShared_1147_ == 0)
{
v___x_1149_ = v___x_1146_;
goto v_reusejp_1148_;
}
else
{
lean_object* v_reuseFailAlloc_1150_; 
v_reuseFailAlloc_1150_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1150_, 0, v_a_1144_);
v___x_1149_ = v_reuseFailAlloc_1150_;
goto v_reusejp_1148_;
}
v_reusejp_1148_:
{
return v___x_1149_;
}
}
}
else
{
lean_object* v_a_1152_; lean_object* v___x_1153_; lean_object* v_bs_x27_1154_; size_t v___x_1155_; size_t v___x_1156_; lean_object* v___x_1157_; 
v_a_1152_ = lean_ctor_get(v___x_1143_, 0);
lean_inc(v_a_1152_);
lean_dec_ref_known(v___x_1143_, 1);
v___x_1153_ = lean_unsigned_to_nat(0u);
v_bs_x27_1154_ = lean_array_uset(v_bs_1138_, v_i_1137_, v___x_1153_);
v___x_1155_ = ((size_t)1ULL);
v___x_1156_ = lean_usize_add(v_i_1137_, v___x_1155_);
v___x_1157_ = lean_array_uset(v_bs_x27_1154_, v_i_1137_, v_a_1152_);
v_i_1137_ = v___x_1156_;
v_bs_1138_ = v___x_1157_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0___boxed(lean_object* v_sz_1159_, lean_object* v_i_1160_, lean_object* v_bs_1161_){
_start:
{
size_t v_sz_boxed_1162_; size_t v_i_boxed_1163_; lean_object* v_res_1164_; 
v_sz_boxed_1162_ = lean_unbox_usize(v_sz_1159_);
lean_dec(v_sz_1159_);
v_i_boxed_1163_ = lean_unbox_usize(v_i_1160_);
lean_dec(v_i_1160_);
v_res_1164_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0(v_sz_boxed_1162_, v_i_boxed_1163_, v_bs_1161_);
return v_res_1164_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon(lean_object* v_shape_1179_, lean_object* v_fields_1180_){
_start:
{
lean_object* v___y_1182_; lean_object* v___y_1183_; lean_object* v___y_1189_; lean_object* v___y_1190_; lean_object* v___x_1193_; lean_object* v___x_1194_; 
v___x_1193_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7));
v___x_1194_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string(v_fields_1180_, v___x_1193_);
if (lean_obj_tag(v___x_1194_) == 0)
{
lean_object* v_a_1195_; lean_object* v___x_1197_; uint8_t v_isShared_1198_; uint8_t v_isSharedCheck_1202_; 
v_a_1195_ = lean_ctor_get(v___x_1194_, 0);
v_isSharedCheck_1202_ = !lean_is_exclusive(v___x_1194_);
if (v_isSharedCheck_1202_ == 0)
{
v___x_1197_ = v___x_1194_;
v_isShared_1198_ = v_isSharedCheck_1202_;
goto v_resetjp_1196_;
}
else
{
lean_inc(v_a_1195_);
lean_dec(v___x_1194_);
v___x_1197_ = lean_box(0);
v_isShared_1198_ = v_isSharedCheck_1202_;
goto v_resetjp_1196_;
}
v_resetjp_1196_:
{
lean_object* v___x_1200_; 
if (v_isShared_1198_ == 0)
{
v___x_1200_ = v___x_1197_;
goto v_reusejp_1199_;
}
else
{
lean_object* v_reuseFailAlloc_1201_; 
v_reuseFailAlloc_1201_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1201_, 0, v_a_1195_);
v___x_1200_ = v_reuseFailAlloc_1201_;
goto v_reusejp_1199_;
}
v_reusejp_1199_:
{
return v___x_1200_;
}
}
}
else
{
lean_object* v_a_1203_; lean_object* v___x_1204_; 
v_a_1203_ = lean_ctor_get(v___x_1194_, 0);
lean_inc(v_a_1203_);
lean_dec_ref_known(v___x_1194_, 1);
v___x_1204_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_readName(v___x_1193_, v_a_1203_);
if (lean_obj_tag(v___x_1204_) == 0)
{
lean_object* v_a_1205_; lean_object* v___x_1207_; uint8_t v_isShared_1208_; uint8_t v_isSharedCheck_1212_; 
v_a_1205_ = lean_ctor_get(v___x_1204_, 0);
v_isSharedCheck_1212_ = !lean_is_exclusive(v___x_1204_);
if (v_isSharedCheck_1212_ == 0)
{
v___x_1207_ = v___x_1204_;
v_isShared_1208_ = v_isSharedCheck_1212_;
goto v_resetjp_1206_;
}
else
{
lean_inc(v_a_1205_);
lean_dec(v___x_1204_);
v___x_1207_ = lean_box(0);
v_isShared_1208_ = v_isSharedCheck_1212_;
goto v_resetjp_1206_;
}
v_resetjp_1206_:
{
lean_object* v___x_1210_; 
if (v_isShared_1208_ == 0)
{
v___x_1210_ = v___x_1207_;
goto v_reusejp_1209_;
}
else
{
lean_object* v_reuseFailAlloc_1211_; 
v_reuseFailAlloc_1211_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1211_, 0, v_a_1205_);
v___x_1210_ = v_reuseFailAlloc_1211_;
goto v_reusejp_1209_;
}
v_reusejp_1209_:
{
return v___x_1210_;
}
}
}
else
{
lean_object* v_a_1213_; lean_object* v___x_1214_; lean_object* v___x_1215_; 
v_a_1213_ = lean_ctor_get(v___x_1204_, 0);
lean_inc(v_a_1213_);
lean_dec_ref_known(v___x_1204_, 1);
v___x_1214_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8));
v___x_1215_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_strings(v_fields_1180_, v___x_1214_);
if (lean_obj_tag(v___x_1215_) == 0)
{
lean_object* v_a_1216_; lean_object* v___x_1218_; uint8_t v_isShared_1219_; uint8_t v_isSharedCheck_1223_; 
lean_dec(v_a_1213_);
v_a_1216_ = lean_ctor_get(v___x_1215_, 0);
v_isSharedCheck_1223_ = !lean_is_exclusive(v___x_1215_);
if (v_isSharedCheck_1223_ == 0)
{
v___x_1218_ = v___x_1215_;
v_isShared_1219_ = v_isSharedCheck_1223_;
goto v_resetjp_1217_;
}
else
{
lean_inc(v_a_1216_);
lean_dec(v___x_1215_);
v___x_1218_ = lean_box(0);
v_isShared_1219_ = v_isSharedCheck_1223_;
goto v_resetjp_1217_;
}
v_resetjp_1217_:
{
lean_object* v___x_1221_; 
if (v_isShared_1219_ == 0)
{
v___x_1221_ = v___x_1218_;
goto v_reusejp_1220_;
}
else
{
lean_object* v_reuseFailAlloc_1222_; 
v_reuseFailAlloc_1222_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1222_, 0, v_a_1216_);
v___x_1221_ = v_reuseFailAlloc_1222_;
goto v_reusejp_1220_;
}
v_reusejp_1220_:
{
return v___x_1221_;
}
}
}
else
{
lean_object* v_a_1224_; size_t v_sz_1225_; size_t v___x_1226_; lean_object* v___x_1227_; 
v_a_1224_ = lean_ctor_get(v___x_1215_, 0);
lean_inc(v_a_1224_);
lean_dec_ref_known(v___x_1215_, 1);
v_sz_1225_ = lean_array_size(v_a_1224_);
v___x_1226_ = ((size_t)0ULL);
v___x_1227_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__0(v_sz_1225_, v___x_1226_, v_a_1224_);
if (lean_obj_tag(v___x_1227_) == 0)
{
lean_object* v_a_1228_; lean_object* v___x_1230_; uint8_t v_isShared_1231_; uint8_t v_isSharedCheck_1235_; 
lean_dec(v_a_1213_);
v_a_1228_ = lean_ctor_get(v___x_1227_, 0);
v_isSharedCheck_1235_ = !lean_is_exclusive(v___x_1227_);
if (v_isSharedCheck_1235_ == 0)
{
v___x_1230_ = v___x_1227_;
v_isShared_1231_ = v_isSharedCheck_1235_;
goto v_resetjp_1229_;
}
else
{
lean_inc(v_a_1228_);
lean_dec(v___x_1227_);
v___x_1230_ = lean_box(0);
v_isShared_1231_ = v_isSharedCheck_1235_;
goto v_resetjp_1229_;
}
v_resetjp_1229_:
{
lean_object* v___x_1233_; 
if (v_isShared_1231_ == 0)
{
v___x_1233_ = v___x_1230_;
goto v_reusejp_1232_;
}
else
{
lean_object* v_reuseFailAlloc_1234_; 
v_reuseFailAlloc_1234_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1234_, 0, v_a_1228_);
v___x_1233_ = v_reuseFailAlloc_1234_;
goto v_reusejp_1232_;
}
v_reusejp_1232_:
{
return v___x_1233_;
}
}
}
else
{
lean_object* v_a_1236_; lean_object* v___x_1238_; uint8_t v_isShared_1239_; uint8_t v_isSharedCheck_1381_; 
v_a_1236_ = lean_ctor_get(v___x_1227_, 0);
v_isSharedCheck_1381_ = !lean_is_exclusive(v___x_1227_);
if (v_isSharedCheck_1381_ == 0)
{
v___x_1238_ = v___x_1227_;
v_isShared_1239_ = v_isSharedCheck_1381_;
goto v_resetjp_1237_;
}
else
{
lean_inc(v_a_1236_);
lean_dec(v___x_1227_);
v___x_1238_ = lean_box(0);
v_isShared_1239_ = v_isSharedCheck_1381_;
goto v_resetjp_1237_;
}
v_resetjp_1237_:
{
lean_object* v___y_1241_; lean_object* v___y_1242_; lean_object* v___y_1243_; lean_object* v___y_1244_; lean_object* v_output_1245_; lean_object* v___y_1252_; lean_object* v___y_1253_; lean_object* v___y_1254_; lean_object* v___y_1255_; lean_object* v___y_1256_; lean_object* v___y_1319_; lean_object* v___x_1360_; lean_object* v___x_1361_; 
v___x_1360_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13));
v___x_1361_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_1180_, v___x_1360_);
if (lean_obj_tag(v___x_1361_) == 0)
{
lean_object* v_a_1362_; lean_object* v___x_1364_; uint8_t v_isShared_1365_; uint8_t v_isSharedCheck_1369_; 
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1362_ = lean_ctor_get(v___x_1361_, 0);
v_isSharedCheck_1369_ = !lean_is_exclusive(v___x_1361_);
if (v_isSharedCheck_1369_ == 0)
{
v___x_1364_ = v___x_1361_;
v_isShared_1365_ = v_isSharedCheck_1369_;
goto v_resetjp_1363_;
}
else
{
lean_inc(v_a_1362_);
lean_dec(v___x_1361_);
v___x_1364_ = lean_box(0);
v_isShared_1365_ = v_isSharedCheck_1369_;
goto v_resetjp_1363_;
}
v_resetjp_1363_:
{
lean_object* v___x_1367_; 
if (v_isShared_1365_ == 0)
{
v___x_1367_ = v___x_1364_;
goto v_reusejp_1366_;
}
else
{
lean_object* v_reuseFailAlloc_1368_; 
v_reuseFailAlloc_1368_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1368_, 0, v_a_1362_);
v___x_1367_ = v_reuseFailAlloc_1368_;
goto v_reusejp_1366_;
}
v_reusejp_1366_:
{
return v___x_1367_;
}
}
}
else
{
lean_object* v_a_1370_; 
v_a_1370_ = lean_ctor_get(v___x_1361_, 0);
lean_inc(v_a_1370_);
lean_dec_ref_known(v___x_1361_, 1);
if (lean_obj_tag(v_a_1370_) == 0)
{
lean_object* v___x_1371_; 
v___x_1371_ = lean_box(0);
v___y_1319_ = v___x_1371_;
goto v___jp_1318_;
}
else
{
lean_object* v_val_1372_; lean_object* v___x_1374_; uint8_t v_isShared_1375_; uint8_t v_isSharedCheck_1380_; 
v_val_1372_ = lean_ctor_get(v_a_1370_, 0);
v_isSharedCheck_1380_ = !lean_is_exclusive(v_a_1370_);
if (v_isSharedCheck_1380_ == 0)
{
v___x_1374_ = v_a_1370_;
v_isShared_1375_ = v_isSharedCheck_1380_;
goto v_resetjp_1373_;
}
else
{
lean_inc(v_val_1372_);
lean_dec(v_a_1370_);
v___x_1374_ = lean_box(0);
v_isShared_1375_ = v_isSharedCheck_1380_;
goto v_resetjp_1373_;
}
v_resetjp_1373_:
{
lean_object* v___x_1376_; lean_object* v___x_1378_; 
v___x_1376_ = l_String_toName(v_val_1372_);
if (v_isShared_1375_ == 0)
{
lean_ctor_set(v___x_1374_, 0, v___x_1376_);
v___x_1378_ = v___x_1374_;
goto v_reusejp_1377_;
}
else
{
lean_object* v_reuseFailAlloc_1379_; 
v_reuseFailAlloc_1379_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1379_, 0, v___x_1376_);
v___x_1378_ = v_reuseFailAlloc_1379_;
goto v_reusejp_1377_;
}
v_reusejp_1377_:
{
v___y_1319_ = v___x_1378_;
goto v___jp_1318_;
}
}
}
}
v___jp_1240_:
{
lean_object* v___x_1246_; lean_object* v___x_1247_; lean_object* v___x_1249_; 
v___x_1246_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1246_, 0, v_output_1245_);
v___x_1247_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_1247_, 0, v_a_1213_);
lean_ctor_set(v___x_1247_, 1, v_a_1236_);
lean_ctor_set(v___x_1247_, 2, v___y_1241_);
lean_ctor_set(v___x_1247_, 3, v___x_1246_);
lean_ctor_set(v___x_1247_, 4, v___y_1243_);
lean_ctor_set(v___x_1247_, 5, v___y_1242_);
lean_ctor_set(v___x_1247_, 6, v___y_1244_);
if (v_isShared_1239_ == 0)
{
lean_ctor_set(v___x_1238_, 0, v___x_1247_);
v___x_1249_ = v___x_1238_;
goto v_reusejp_1248_;
}
else
{
lean_object* v_reuseFailAlloc_1250_; 
v_reuseFailAlloc_1250_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1250_, 0, v___x_1247_);
v___x_1249_ = v_reuseFailAlloc_1250_;
goto v_reusejp_1248_;
}
v_reusejp_1248_:
{
return v___x_1249_;
}
}
v___jp_1251_:
{
lean_object* v___x_1257_; 
v___x_1257_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Job_0__Leanfran_Module_named___redArg(v___y_1255_, v___y_1256_);
if (lean_obj_tag(v___x_1257_) == 0)
{
lean_object* v_a_1258_; lean_object* v___x_1260_; uint8_t v_isShared_1261_; uint8_t v_isSharedCheck_1265_; 
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1258_ = lean_ctor_get(v___x_1257_, 0);
v_isSharedCheck_1265_ = !lean_is_exclusive(v___x_1257_);
if (v_isSharedCheck_1265_ == 0)
{
v___x_1260_ = v___x_1257_;
v_isShared_1261_ = v_isSharedCheck_1265_;
goto v_resetjp_1259_;
}
else
{
lean_inc(v_a_1258_);
lean_dec(v___x_1257_);
v___x_1260_ = lean_box(0);
v_isShared_1261_ = v_isSharedCheck_1265_;
goto v_resetjp_1259_;
}
v_resetjp_1259_:
{
lean_object* v___x_1263_; 
if (v_isShared_1261_ == 0)
{
v___x_1263_ = v___x_1260_;
goto v_reusejp_1262_;
}
else
{
lean_object* v_reuseFailAlloc_1264_; 
v_reuseFailAlloc_1264_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1264_, 0, v_a_1258_);
v___x_1263_ = v_reuseFailAlloc_1264_;
goto v_reusejp_1262_;
}
v_reusejp_1262_:
{
return v___x_1263_;
}
}
}
else
{
lean_object* v_a_1266_; lean_object* v___x_1267_; lean_object* v___x_1268_; 
v_a_1266_ = lean_ctor_get(v___x_1257_, 0);
lean_inc(v_a_1266_);
lean_dec_ref_known(v___x_1257_, 1);
v___x_1267_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5));
v___x_1268_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_1180_, v___x_1267_);
if (lean_obj_tag(v___x_1268_) == 0)
{
lean_object* v_a_1269_; lean_object* v___x_1271_; uint8_t v_isShared_1272_; uint8_t v_isSharedCheck_1276_; 
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1269_ = lean_ctor_get(v___x_1268_, 0);
v_isSharedCheck_1276_ = !lean_is_exclusive(v___x_1268_);
if (v_isSharedCheck_1276_ == 0)
{
v___x_1271_ = v___x_1268_;
v_isShared_1272_ = v_isSharedCheck_1276_;
goto v_resetjp_1270_;
}
else
{
lean_inc(v_a_1269_);
lean_dec(v___x_1268_);
v___x_1271_ = lean_box(0);
v_isShared_1272_ = v_isSharedCheck_1276_;
goto v_resetjp_1270_;
}
v_resetjp_1270_:
{
lean_object* v___x_1274_; 
if (v_isShared_1272_ == 0)
{
v___x_1274_ = v___x_1271_;
goto v_reusejp_1273_;
}
else
{
lean_object* v_reuseFailAlloc_1275_; 
v_reuseFailAlloc_1275_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1275_, 0, v_a_1269_);
v___x_1274_ = v_reuseFailAlloc_1275_;
goto v_reusejp_1273_;
}
v_reusejp_1273_:
{
return v___x_1274_;
}
}
}
else
{
lean_object* v_a_1277_; lean_object* v___x_1278_; lean_object* v___x_1279_; 
v_a_1277_ = lean_ctor_get(v___x_1268_, 0);
lean_inc(v_a_1277_);
lean_dec_ref_known(v___x_1268_, 1);
v___x_1278_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3));
v___x_1279_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_1180_, v___x_1278_);
if (lean_obj_tag(v___x_1279_) == 0)
{
lean_object* v_a_1280_; lean_object* v___x_1282_; uint8_t v_isShared_1283_; uint8_t v_isSharedCheck_1287_; 
lean_dec(v_a_1277_);
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1280_ = lean_ctor_get(v___x_1279_, 0);
v_isSharedCheck_1287_ = !lean_is_exclusive(v___x_1279_);
if (v_isSharedCheck_1287_ == 0)
{
v___x_1282_ = v___x_1279_;
v_isShared_1283_ = v_isSharedCheck_1287_;
goto v_resetjp_1281_;
}
else
{
lean_inc(v_a_1280_);
lean_dec(v___x_1279_);
v___x_1282_ = lean_box(0);
v_isShared_1283_ = v_isSharedCheck_1287_;
goto v_resetjp_1281_;
}
v_resetjp_1281_:
{
lean_object* v___x_1285_; 
if (v_isShared_1283_ == 0)
{
v___x_1285_ = v___x_1282_;
goto v_reusejp_1284_;
}
else
{
lean_object* v_reuseFailAlloc_1286_; 
v_reuseFailAlloc_1286_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1286_, 0, v_a_1280_);
v___x_1285_ = v_reuseFailAlloc_1286_;
goto v_reusejp_1284_;
}
v_reusejp_1284_:
{
return v___x_1285_;
}
}
}
else
{
if (lean_obj_tag(v_a_1277_) == 0)
{
lean_object* v_a_1288_; 
v_a_1288_ = lean_ctor_get(v___x_1279_, 0);
lean_inc(v_a_1288_);
lean_dec_ref_known(v___x_1279_, 1);
if (lean_obj_tag(v_a_1288_) == 0)
{
uint8_t v_outputFile_1289_; 
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_outputFile_1289_ = lean_ctor_get_uint8(v_shape_1179_, 2);
if (v_outputFile_1289_ == 0)
{
v___y_1189_ = v___x_1267_;
v___y_1190_ = v___x_1278_;
goto v___jp_1188_;
}
else
{
uint8_t v_outputDir_1290_; 
v_outputDir_1290_ = lean_ctor_get_uint8(v_shape_1179_, 3);
if (v_outputDir_1290_ == 0)
{
v___y_1189_ = v___x_1267_;
v___y_1190_ = v___x_1278_;
goto v___jp_1188_;
}
else
{
lean_object* v___x_1291_; 
v___x_1291_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__1));
return v___x_1291_;
}
}
}
else
{
lean_object* v_val_1292_; lean_object* v___x_1294_; uint8_t v_isShared_1295_; uint8_t v_isSharedCheck_1303_; 
v_val_1292_ = lean_ctor_get(v_a_1288_, 0);
v_isSharedCheck_1303_ = !lean_is_exclusive(v_a_1288_);
if (v_isSharedCheck_1303_ == 0)
{
v___x_1294_ = v_a_1288_;
v_isShared_1295_ = v_isSharedCheck_1303_;
goto v_resetjp_1293_;
}
else
{
lean_inc(v_val_1292_);
lean_dec(v_a_1288_);
v___x_1294_ = lean_box(0);
v_isShared_1295_ = v_isSharedCheck_1303_;
goto v_resetjp_1293_;
}
v_resetjp_1293_:
{
lean_object* v___x_1296_; lean_object* v___x_1297_; uint8_t v___x_1298_; 
v___x_1296_ = lean_string_utf8_byte_size(v_val_1292_);
v___x_1297_ = lean_unsigned_to_nat(0u);
v___x_1298_ = lean_nat_dec_eq(v___x_1296_, v___x_1297_);
if (v___x_1298_ == 0)
{
lean_object* v___x_1300_; 
if (v_isShared_1295_ == 0)
{
v___x_1300_ = v___x_1294_;
goto v_reusejp_1299_;
}
else
{
lean_object* v_reuseFailAlloc_1301_; 
v_reuseFailAlloc_1301_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1301_, 0, v_val_1292_);
v___x_1300_ = v_reuseFailAlloc_1301_;
goto v_reusejp_1299_;
}
v_reusejp_1299_:
{
v___y_1241_ = v___y_1252_;
v___y_1242_ = v___y_1253_;
v___y_1243_ = v___y_1254_;
v___y_1244_ = v_a_1266_;
v_output_1245_ = v___x_1300_;
goto v___jp_1240_;
}
}
else
{
lean_object* v___x_1302_; 
lean_del_object(v___x_1294_);
lean_dec(v_val_1292_);
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v___x_1302_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__3));
return v___x_1302_;
}
}
}
}
else
{
lean_object* v_a_1304_; 
v_a_1304_ = lean_ctor_get(v___x_1279_, 0);
lean_inc(v_a_1304_);
lean_dec_ref_known(v___x_1279_, 1);
if (lean_obj_tag(v_a_1304_) == 0)
{
lean_object* v_val_1305_; lean_object* v___x_1307_; uint8_t v_isShared_1308_; uint8_t v_isSharedCheck_1316_; 
v_val_1305_ = lean_ctor_get(v_a_1277_, 0);
v_isSharedCheck_1316_ = !lean_is_exclusive(v_a_1277_);
if (v_isSharedCheck_1316_ == 0)
{
v___x_1307_ = v_a_1277_;
v_isShared_1308_ = v_isSharedCheck_1316_;
goto v_resetjp_1306_;
}
else
{
lean_inc(v_val_1305_);
lean_dec(v_a_1277_);
v___x_1307_ = lean_box(0);
v_isShared_1308_ = v_isSharedCheck_1316_;
goto v_resetjp_1306_;
}
v_resetjp_1306_:
{
lean_object* v___x_1309_; lean_object* v___x_1310_; uint8_t v___x_1311_; 
v___x_1309_ = lean_string_utf8_byte_size(v_val_1305_);
v___x_1310_ = lean_unsigned_to_nat(0u);
v___x_1311_ = lean_nat_dec_eq(v___x_1309_, v___x_1310_);
if (v___x_1311_ == 0)
{
lean_object* v___x_1313_; 
if (v_isShared_1308_ == 0)
{
lean_ctor_set_tag(v___x_1307_, 0);
v___x_1313_ = v___x_1307_;
goto v_reusejp_1312_;
}
else
{
lean_object* v_reuseFailAlloc_1314_; 
v_reuseFailAlloc_1314_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1314_, 0, v_val_1305_);
v___x_1313_ = v_reuseFailAlloc_1314_;
goto v_reusejp_1312_;
}
v_reusejp_1312_:
{
v___y_1241_ = v___y_1252_;
v___y_1242_ = v___y_1253_;
v___y_1243_ = v___y_1254_;
v___y_1244_ = v_a_1266_;
v_output_1245_ = v___x_1313_;
goto v___jp_1240_;
}
}
else
{
lean_object* v___x_1315_; 
lean_del_object(v___x_1307_);
lean_dec(v_val_1305_);
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v___x_1315_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__5));
return v___x_1315_;
}
}
}
else
{
lean_object* v___x_1317_; 
lean_dec_ref_known(v_a_1304_, 1);
lean_dec_ref_known(v_a_1277_, 1);
lean_dec(v_a_1266_);
lean_dec(v___y_1254_);
lean_dec(v___y_1253_);
lean_dec(v___y_1252_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v___x_1317_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__1));
return v___x_1317_;
}
}
}
}
}
}
v___jp_1318_:
{
lean_object* v___x_1320_; lean_object* v___x_1321_; 
v___x_1320_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11));
v___x_1321_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_1180_, v___x_1320_);
if (lean_obj_tag(v___x_1321_) == 0)
{
lean_object* v_a_1322_; lean_object* v___x_1324_; uint8_t v_isShared_1325_; uint8_t v_isSharedCheck_1329_; 
lean_dec(v___y_1319_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1322_ = lean_ctor_get(v___x_1321_, 0);
v_isSharedCheck_1329_ = !lean_is_exclusive(v___x_1321_);
if (v_isSharedCheck_1329_ == 0)
{
v___x_1324_ = v___x_1321_;
v_isShared_1325_ = v_isSharedCheck_1329_;
goto v_resetjp_1323_;
}
else
{
lean_inc(v_a_1322_);
lean_dec(v___x_1321_);
v___x_1324_ = lean_box(0);
v_isShared_1325_ = v_isSharedCheck_1329_;
goto v_resetjp_1323_;
}
v_resetjp_1323_:
{
lean_object* v___x_1327_; 
if (v_isShared_1325_ == 0)
{
v___x_1327_ = v___x_1324_;
goto v_reusejp_1326_;
}
else
{
lean_object* v_reuseFailAlloc_1328_; 
v_reuseFailAlloc_1328_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1328_, 0, v_a_1322_);
v___x_1327_ = v_reuseFailAlloc_1328_;
goto v_reusejp_1326_;
}
v_reusejp_1326_:
{
return v___x_1327_;
}
}
}
else
{
lean_object* v_a_1330_; lean_object* v___x_1331_; uint8_t v___x_1332_; 
v_a_1330_ = lean_ctor_get(v___x_1321_, 0);
lean_inc(v_a_1330_);
lean_dec_ref_known(v___x_1321_, 1);
v___x_1331_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__6));
v___x_1332_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v_a_1330_, v___x_1331_);
if (v___x_1332_ == 0)
{
lean_object* v___x_1333_; lean_object* v___x_1334_; 
v___x_1333_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9));
v___x_1334_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_string_x3f(v_fields_1180_, v___x_1333_);
if (lean_obj_tag(v___x_1334_) == 0)
{
lean_object* v_a_1335_; lean_object* v___x_1337_; uint8_t v_isShared_1338_; uint8_t v_isSharedCheck_1342_; 
lean_dec(v_a_1330_);
lean_dec(v___y_1319_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1335_ = lean_ctor_get(v___x_1334_, 0);
v_isSharedCheck_1342_ = !lean_is_exclusive(v___x_1334_);
if (v_isSharedCheck_1342_ == 0)
{
v___x_1337_ = v___x_1334_;
v_isShared_1338_ = v_isSharedCheck_1342_;
goto v_resetjp_1336_;
}
else
{
lean_inc(v_a_1335_);
lean_dec(v___x_1334_);
v___x_1337_ = lean_box(0);
v_isShared_1338_ = v_isSharedCheck_1342_;
goto v_resetjp_1336_;
}
v_resetjp_1336_:
{
lean_object* v___x_1340_; 
if (v_isShared_1338_ == 0)
{
v___x_1340_ = v___x_1337_;
goto v_reusejp_1339_;
}
else
{
lean_object* v_reuseFailAlloc_1341_; 
v_reuseFailAlloc_1341_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1341_, 0, v_a_1335_);
v___x_1340_ = v_reuseFailAlloc_1341_;
goto v_reusejp_1339_;
}
v_reusejp_1339_:
{
return v___x_1340_;
}
}
}
else
{
lean_object* v_a_1343_; lean_object* v___x_1344_; lean_object* v___x_1345_; 
v_a_1343_ = lean_ctor_get(v___x_1334_, 0);
lean_inc(v_a_1343_);
lean_dec_ref_known(v___x_1334_, 1);
v___x_1344_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1));
v___x_1345_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_objects(v_fields_1180_, v___x_1344_);
if (lean_obj_tag(v___x_1345_) == 0)
{
lean_object* v_a_1346_; lean_object* v___x_1348_; uint8_t v_isShared_1349_; uint8_t v_isSharedCheck_1353_; 
lean_dec(v_a_1343_);
lean_dec(v_a_1330_);
lean_dec(v___y_1319_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v_a_1346_ = lean_ctor_get(v___x_1345_, 0);
v_isSharedCheck_1353_ = !lean_is_exclusive(v___x_1345_);
if (v_isSharedCheck_1353_ == 0)
{
v___x_1348_ = v___x_1345_;
v_isShared_1349_ = v_isSharedCheck_1353_;
goto v_resetjp_1347_;
}
else
{
lean_inc(v_a_1346_);
lean_dec(v___x_1345_);
v___x_1348_ = lean_box(0);
v_isShared_1349_ = v_isSharedCheck_1353_;
goto v_resetjp_1347_;
}
v_resetjp_1347_:
{
lean_object* v___x_1351_; 
if (v_isShared_1349_ == 0)
{
v___x_1351_ = v___x_1348_;
goto v_reusejp_1350_;
}
else
{
lean_object* v_reuseFailAlloc_1352_; 
v_reuseFailAlloc_1352_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1352_, 0, v_a_1346_);
v___x_1351_ = v_reuseFailAlloc_1352_;
goto v_reusejp_1350_;
}
v_reusejp_1350_:
{
return v___x_1351_;
}
}
}
else
{
lean_object* v_a_1354_; size_t v_sz_1355_; lean_object* v___x_1356_; 
v_a_1354_ = lean_ctor_get(v___x_1345_, 0);
lean_inc(v_a_1354_);
lean_dec_ref_known(v___x_1345_, 1);
v_sz_1355_ = lean_array_size(v_a_1354_);
v___x_1356_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readCommon_spec__1(v_sz_1355_, v___x_1226_, v_a_1354_);
if (lean_obj_tag(v___x_1356_) == 0)
{
v___y_1252_ = v___y_1319_;
v___y_1253_ = v_a_1343_;
v___y_1254_ = v_a_1330_;
v___y_1255_ = v___x_1344_;
v___y_1256_ = v___x_1356_;
goto v___jp_1251_;
}
else
{
lean_object* v_a_1357_; lean_object* v___x_1358_; 
v_a_1357_ = lean_ctor_get(v___x_1356_, 0);
lean_inc(v_a_1357_);
lean_dec_ref_known(v___x_1356_, 1);
v___x_1358_ = lp_leanfran_x2dcpp_Leanfran_Module_typeModules(v_a_1357_);
v___y_1252_ = v___y_1319_;
v___y_1253_ = v_a_1343_;
v___y_1254_ = v_a_1330_;
v___y_1255_ = v___x_1344_;
v___y_1256_ = v___x_1358_;
goto v___jp_1251_;
}
}
}
}
else
{
lean_object* v___x_1359_; 
lean_dec(v_a_1330_);
lean_dec(v___y_1319_);
lean_del_object(v___x_1238_);
lean_dec(v_a_1236_);
lean_dec(v_a_1213_);
v___x_1359_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readCommon___closed__8));
return v___x_1359_;
}
}
}
}
}
}
}
}
v___jp_1181_:
{
lean_object* v___x_1184_; lean_object* v___x_1185_; lean_object* v___x_1186_; lean_object* v___x_1187_; 
lean_inc_ref(v___y_1182_);
v___x_1184_ = lean_string_append(v___y_1182_, v___y_1183_);
v___x_1185_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Fields_string___closed__1));
v___x_1186_ = lean_string_append(v___x_1184_, v___x_1185_);
v___x_1187_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1187_, 0, v___x_1186_);
return v___x_1187_;
}
v___jp_1188_:
{
uint8_t v_outputDir_1191_; lean_object* v___x_1192_; 
v_outputDir_1191_ = lean_ctor_get_uint8(v_shape_1179_, 3);
v___x_1192_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_Fields_known_spec__1___closed__1));
if (v_outputDir_1191_ == 0)
{
v___y_1182_ = v___x_1192_;
v___y_1183_ = v___y_1189_;
goto v___jp_1181_;
}
else
{
v___y_1182_ = v___x_1192_;
v___y_1183_ = v___y_1190_;
goto v___jp_1181_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readCommon___boxed(lean_object* v_shape_1382_, lean_object* v_fields_1383_){
_start:
{
lean_object* v_res_1384_; 
v_res_1384_ = lp_leanfran_x2dcpp_Leanfran_Module_readCommon(v_shape_1382_, v_fields_1383_);
lean_dec_ref(v_fields_1383_);
lean_dec_ref(v_shape_1382_);
return v_res_1384_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg(lean_object* v_shape_1387_, lean_object* v_keys_1388_, lean_object* v_read_1389_, lean_object* v_check_1390_, size_t v_sz_1391_, size_t v_i_1392_, lean_object* v_bs_1393_){
_start:
{
uint8_t v___x_1394_; 
v___x_1394_ = lean_usize_dec_lt(v_i_1392_, v_sz_1391_);
if (v___x_1394_ == 0)
{
lean_object* v___x_1395_; 
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v___x_1395_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1395_, 0, v_bs_1393_);
return v___x_1395_;
}
else
{
lean_object* v_v_1396_; lean_object* v_fst_1397_; lean_object* v_snd_1398_; lean_object* v___x_1400_; uint8_t v_isShared_1401_; uint8_t v_isSharedCheck_1437_; 
v_v_1396_ = lean_array_uget(v_bs_1393_, v_i_1392_);
v_fst_1397_ = lean_ctor_get(v_v_1396_, 0);
v_snd_1398_ = lean_ctor_get(v_v_1396_, 1);
v_isSharedCheck_1437_ = !lean_is_exclusive(v_v_1396_);
if (v_isSharedCheck_1437_ == 0)
{
v___x_1400_ = v_v_1396_;
v_isShared_1401_ = v_isSharedCheck_1437_;
goto v_resetjp_1399_;
}
else
{
lean_inc(v_snd_1398_);
lean_inc(v_fst_1397_);
lean_dec(v_v_1396_);
v___x_1400_ = lean_box(0);
v_isShared_1401_ = v_isSharedCheck_1437_;
goto v_resetjp_1399_;
}
v_resetjp_1399_:
{
lean_object* v_a_1403_; lean_object* v___x_1413_; 
v___x_1413_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_ofJson(v_fst_1397_);
if (lean_obj_tag(v___x_1413_) == 0)
{
lean_object* v_a_1414_; 
lean_del_object(v___x_1400_);
lean_dec_ref(v_bs_1393_);
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v_a_1414_ = lean_ctor_get(v___x_1413_, 0);
lean_inc(v_a_1414_);
lean_dec_ref_known(v___x_1413_, 1);
v_a_1403_ = v_a_1414_;
goto v___jp_1402_;
}
else
{
lean_object* v_a_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; 
v_a_1415_ = lean_ctor_get(v___x_1413_, 0);
lean_inc(v_a_1415_);
lean_dec_ref_known(v___x_1413_, 1);
v___x_1416_ = lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys(v_shape_1387_);
v___x_1417_ = l_Array_append___redArg(v___x_1416_, v_keys_1388_);
v___x_1418_ = lp_leanfran_x2dcpp_Leanfran_Module_Fields_known(v_a_1415_, v___x_1417_);
lean_dec_ref(v___x_1417_);
if (lean_obj_tag(v___x_1418_) == 0)
{
lean_object* v_a_1419_; 
lean_dec(v_a_1415_);
lean_del_object(v___x_1400_);
lean_dec_ref(v_bs_1393_);
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v_a_1419_ = lean_ctor_get(v___x_1418_, 0);
lean_inc(v_a_1419_);
lean_dec_ref_known(v___x_1418_, 1);
v_a_1403_ = v_a_1419_;
goto v___jp_1402_;
}
else
{
lean_object* v___x_1420_; 
lean_dec_ref_known(v___x_1418_, 1);
v___x_1420_ = lp_leanfran_x2dcpp_Leanfran_Module_readCommon(v_shape_1387_, v_a_1415_);
if (lean_obj_tag(v___x_1420_) == 0)
{
lean_object* v_a_1421_; 
lean_dec(v_a_1415_);
lean_del_object(v___x_1400_);
lean_dec_ref(v_bs_1393_);
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v_a_1421_ = lean_ctor_get(v___x_1420_, 0);
lean_inc(v_a_1421_);
lean_dec_ref_known(v___x_1420_, 1);
v_a_1403_ = v_a_1421_;
goto v___jp_1402_;
}
else
{
lean_object* v_a_1422_; lean_object* v___x_1423_; 
v_a_1422_ = lean_ctor_get(v___x_1420_, 0);
lean_inc(v_a_1422_);
lean_dec_ref_known(v___x_1420_, 1);
lean_inc_ref(v_read_1389_);
v___x_1423_ = lean_apply_1(v_read_1389_, v_a_1415_);
if (lean_obj_tag(v___x_1423_) == 0)
{
lean_object* v_a_1424_; 
lean_dec(v_a_1422_);
lean_del_object(v___x_1400_);
lean_dec_ref(v_bs_1393_);
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v_a_1424_ = lean_ctor_get(v___x_1423_, 0);
lean_inc(v_a_1424_);
lean_dec_ref_known(v___x_1423_, 1);
v_a_1403_ = v_a_1424_;
goto v___jp_1402_;
}
else
{
lean_object* v_a_1425_; lean_object* v___x_1427_; 
v_a_1425_ = lean_ctor_get(v___x_1423_, 0);
lean_inc(v_a_1425_);
lean_dec_ref_known(v___x_1423_, 1);
if (v_isShared_1401_ == 0)
{
lean_ctor_set(v___x_1400_, 1, v_a_1425_);
lean_ctor_set(v___x_1400_, 0, v_a_1422_);
v___x_1427_ = v___x_1400_;
goto v_reusejp_1426_;
}
else
{
lean_object* v_reuseFailAlloc_1436_; 
v_reuseFailAlloc_1436_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1436_, 0, v_a_1422_);
lean_ctor_set(v_reuseFailAlloc_1436_, 1, v_a_1425_);
v___x_1427_ = v_reuseFailAlloc_1436_;
goto v_reusejp_1426_;
}
v_reusejp_1426_:
{
lean_object* v___x_1428_; 
lean_inc_ref(v_check_1390_);
lean_inc_ref(v___x_1427_);
v___x_1428_ = lean_apply_1(v_check_1390_, v___x_1427_);
if (lean_obj_tag(v___x_1428_) == 0)
{
lean_object* v_a_1429_; 
lean_dec_ref(v___x_1427_);
lean_dec_ref(v_bs_1393_);
lean_dec_ref(v_check_1390_);
lean_dec_ref(v_read_1389_);
v_a_1429_ = lean_ctor_get(v___x_1428_, 0);
lean_inc(v_a_1429_);
lean_dec_ref_known(v___x_1428_, 1);
v_a_1403_ = v_a_1429_;
goto v___jp_1402_;
}
else
{
lean_object* v___x_1430_; lean_object* v_bs_x27_1431_; size_t v___x_1432_; size_t v___x_1433_; lean_object* v___x_1434_; 
lean_dec_ref_known(v___x_1428_, 1);
lean_dec(v_snd_1398_);
v___x_1430_ = lean_unsigned_to_nat(0u);
v_bs_x27_1431_ = lean_array_uset(v_bs_1393_, v_i_1392_, v___x_1430_);
v___x_1432_ = ((size_t)1ULL);
v___x_1433_ = lean_usize_add(v_i_1392_, v___x_1432_);
v___x_1434_ = lean_array_uset(v_bs_x27_1431_, v_i_1392_, v___x_1427_);
v_i_1392_ = v___x_1433_;
v_bs_1393_ = v___x_1434_;
goto _start;
}
}
}
}
}
}
v___jp_1402_:
{
lean_object* v___x_1404_; lean_object* v___x_1405_; lean_object* v___x_1406_; lean_object* v___x_1407_; lean_object* v___x_1408_; lean_object* v___x_1409_; lean_object* v___x_1410_; lean_object* v___x_1411_; lean_object* v___x_1412_; 
v___x_1404_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__0));
v___x_1405_ = lean_unsigned_to_nat(1u);
v___x_1406_ = lean_nat_add(v_snd_1398_, v___x_1405_);
lean_dec(v_snd_1398_);
v___x_1407_ = l_Nat_reprFast(v___x_1406_);
v___x_1408_ = lean_string_append(v___x_1404_, v___x_1407_);
lean_dec_ref(v___x_1407_);
v___x_1409_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__1));
v___x_1410_ = lean_string_append(v___x_1408_, v___x_1409_);
v___x_1411_ = lean_string_append(v___x_1410_, v_a_1403_);
lean_dec_ref(v_a_1403_);
v___x_1412_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1412_, 0, v___x_1411_);
return v___x_1412_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___boxed(lean_object* v_shape_1438_, lean_object* v_keys_1439_, lean_object* v_read_1440_, lean_object* v_check_1441_, lean_object* v_sz_1442_, lean_object* v_i_1443_, lean_object* v_bs_1444_){
_start:
{
size_t v_sz_boxed_1445_; size_t v_i_boxed_1446_; lean_object* v_res_1447_; 
v_sz_boxed_1445_ = lean_unbox_usize(v_sz_1442_);
lean_dec(v_sz_1442_);
v_i_boxed_1446_ = lean_unbox_usize(v_i_1443_);
lean_dec(v_i_1443_);
v_res_1447_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg(v_shape_1438_, v_keys_1439_, v_read_1440_, v_check_1441_, v_sz_boxed_1445_, v_i_boxed_1446_, v_bs_1444_);
lean_dec_ref(v_keys_1439_);
lean_dec_ref(v_shape_1438_);
return v_res_1447_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(lean_object* v_shape_1454_, lean_object* v_keys_1455_, lean_object* v_read_1456_, lean_object* v_check_1457_, lean_object* v_json_1458_){
_start:
{
if (lean_obj_tag(v_json_1458_) == 4)
{
lean_object* v_elems_1459_; lean_object* v___x_1460_; lean_object* v___x_1461_; uint8_t v___x_1462_; 
v_elems_1459_ = lean_ctor_get(v_json_1458_, 0);
lean_inc_ref(v_elems_1459_);
lean_dec_ref_known(v_json_1458_, 1);
v___x_1460_ = lean_array_get_size(v_elems_1459_);
v___x_1461_ = lean_unsigned_to_nat(0u);
v___x_1462_ = lean_nat_dec_eq(v___x_1460_, v___x_1461_);
if (v___x_1462_ == 0)
{
lean_object* v___x_1463_; size_t v_sz_1464_; size_t v___x_1465_; lean_object* v___x_1466_; 
v___x_1463_ = l_Array_zipIdx___redArg(v_elems_1459_, v___x_1461_);
v_sz_1464_ = lean_array_size(v___x_1463_);
v___x_1465_ = ((size_t)0ULL);
v___x_1466_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg(v_shape_1454_, v_keys_1455_, v_read_1456_, v_check_1457_, v_sz_1464_, v___x_1465_, v___x_1463_);
return v___x_1466_;
}
else
{
lean_object* v___x_1467_; 
lean_dec_ref(v_elems_1459_);
lean_dec_ref(v_check_1457_);
lean_dec_ref(v_read_1456_);
v___x_1467_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__1));
return v___x_1467_;
}
}
else
{
lean_object* v___x_1468_; 
lean_dec(v_json_1458_);
lean_dec_ref(v_check_1457_);
lean_dec_ref(v_read_1456_);
v___x_1468_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___closed__3));
return v___x_1468_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg___boxed(lean_object* v_shape_1469_, lean_object* v_keys_1470_, lean_object* v_read_1471_, lean_object* v_check_1472_, lean_object* v_json_1473_){
_start:
{
lean_object* v_res_1474_; 
v_res_1474_ = lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(v_shape_1469_, v_keys_1470_, v_read_1471_, v_check_1472_, v_json_1473_);
lean_dec_ref(v_keys_1470_);
lean_dec_ref(v_shape_1469_);
return v_res_1474_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs(lean_object* v_00_u03b1_1475_, lean_object* v_shape_1476_, lean_object* v_keys_1477_, lean_object* v_read_1478_, lean_object* v_check_1479_, lean_object* v_json_1480_){
_start:
{
lean_object* v___x_1481_; 
v___x_1481_ = lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(v_shape_1476_, v_keys_1477_, v_read_1478_, v_check_1479_, v_json_1480_);
return v___x_1481_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___boxed(lean_object* v_00_u03b1_1482_, lean_object* v_shape_1483_, lean_object* v_keys_1484_, lean_object* v_read_1485_, lean_object* v_check_1486_, lean_object* v_json_1487_){
_start:
{
lean_object* v_res_1488_; 
v_res_1488_ = lp_leanfran_x2dcpp_Leanfran_Module_readJobs(v_00_u03b1_1482_, v_shape_1483_, v_keys_1484_, v_read_1485_, v_check_1486_, v_json_1487_);
lean_dec_ref(v_keys_1484_);
lean_dec_ref(v_shape_1483_);
return v_res_1488_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0(lean_object* v_00_u03b1_1489_, lean_object* v_shape_1490_, lean_object* v_keys_1491_, lean_object* v_read_1492_, lean_object* v_check_1493_, size_t v_sz_1494_, size_t v_i_1495_, lean_object* v_bs_1496_){
_start:
{
lean_object* v___x_1497_; 
v___x_1497_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg(v_shape_1490_, v_keys_1491_, v_read_1492_, v_check_1493_, v_sz_1494_, v_i_1495_, v_bs_1496_);
return v___x_1497_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___boxed(lean_object* v_00_u03b1_1498_, lean_object* v_shape_1499_, lean_object* v_keys_1500_, lean_object* v_read_1501_, lean_object* v_check_1502_, lean_object* v_sz_1503_, lean_object* v_i_1504_, lean_object* v_bs_1505_){
_start:
{
size_t v_sz_boxed_1506_; size_t v_i_boxed_1507_; lean_object* v_res_1508_; 
v_sz_boxed_1506_ = lean_unbox_usize(v_sz_1503_);
lean_dec(v_sz_1503_);
v_i_boxed_1507_ = lean_unbox_usize(v_i_1504_);
lean_dec(v_i_1504_);
v_res_1508_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0(v_00_u03b1_1498_, v_shape_1499_, v_keys_1500_, v_read_1501_, v_check_1502_, v_sz_boxed_1506_, v_i_boxed_1507_, v_bs_1505_);
lean_dec_ref(v_keys_1500_);
lean_dec_ref(v_shape_1499_);
return v_res_1508_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_json___lam__0(lean_object* v_key_1509_, lean_object* v_value_x3f_1510_){
_start:
{
if (lean_obj_tag(v_value_x3f_1510_) == 0)
{
lean_object* v___x_1511_; 
lean_dec_ref(v_key_1509_);
v___x_1511_ = lean_box(0);
return v___x_1511_;
}
else
{
lean_object* v_val_1512_; lean_object* v___x_1514_; uint8_t v_isShared_1515_; uint8_t v_isSharedCheck_1522_; 
v_val_1512_ = lean_ctor_get(v_value_x3f_1510_, 0);
v_isSharedCheck_1522_ = !lean_is_exclusive(v_value_x3f_1510_);
if (v_isSharedCheck_1522_ == 0)
{
v___x_1514_ = v_value_x3f_1510_;
v_isShared_1515_ = v_isSharedCheck_1522_;
goto v_resetjp_1513_;
}
else
{
lean_inc(v_val_1512_);
lean_dec(v_value_x3f_1510_);
v___x_1514_ = lean_box(0);
v_isShared_1515_ = v_isSharedCheck_1522_;
goto v_resetjp_1513_;
}
v_resetjp_1513_:
{
lean_object* v___x_1517_; 
if (v_isShared_1515_ == 0)
{
lean_ctor_set_tag(v___x_1514_, 3);
v___x_1517_ = v___x_1514_;
goto v_reusejp_1516_;
}
else
{
lean_object* v_reuseFailAlloc_1521_; 
v_reuseFailAlloc_1521_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1521_, 0, v_val_1512_);
v___x_1517_ = v_reuseFailAlloc_1521_;
goto v_reusejp_1516_;
}
v_reusejp_1516_:
{
lean_object* v___x_1518_; lean_object* v___x_1519_; lean_object* v___x_1520_; 
v___x_1518_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1518_, 0, v_key_1509_);
lean_ctor_set(v___x_1518_, 1, v___x_1517_);
v___x_1519_ = lean_box(0);
v___x_1520_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1520_, 0, v___x_1518_);
lean_ctor_set(v___x_1520_, 1, v___x_1519_);
return v___x_1520_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1(size_t v_sz_1523_, size_t v_i_1524_, lean_object* v_bs_1525_){
_start:
{
uint8_t v___x_1526_; 
v___x_1526_ = lean_usize_dec_lt(v_i_1524_, v_sz_1523_);
if (v___x_1526_ == 0)
{
return v_bs_1525_;
}
else
{
lean_object* v_v_1527_; lean_object* v___x_1528_; lean_object* v_bs_x27_1529_; lean_object* v___x_1530_; size_t v___x_1531_; size_t v___x_1532_; lean_object* v___x_1533_; 
v_v_1527_ = lean_array_uget(v_bs_1525_, v_i_1524_);
v___x_1528_ = lean_unsigned_to_nat(0u);
v_bs_x27_1529_ = lean_array_uset(v_bs_1525_, v_i_1524_, v___x_1528_);
v___x_1530_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_v_1527_, v___x_1526_);
v___x_1531_ = ((size_t)1ULL);
v___x_1532_ = lean_usize_add(v_i_1524_, v___x_1531_);
v___x_1533_ = lean_array_uset(v_bs_x27_1529_, v_i_1524_, v___x_1530_);
v_i_1524_ = v___x_1532_;
v_bs_1525_ = v___x_1533_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1___boxed(lean_object* v_sz_1535_, lean_object* v_i_1536_, lean_object* v_bs_1537_){
_start:
{
size_t v_sz_boxed_1538_; size_t v_i_boxed_1539_; lean_object* v_res_1540_; 
v_sz_boxed_1538_ = lean_unbox_usize(v_sz_1535_);
lean_dec(v_sz_1535_);
v_i_boxed_1539_ = lean_unbox_usize(v_i_1536_);
lean_dec(v_i_1536_);
v_res_1540_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1(v_sz_boxed_1538_, v_i_boxed_1539_, v_bs_1537_);
return v_res_1540_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2(size_t v_sz_1541_, size_t v_i_1542_, lean_object* v_bs_1543_){
_start:
{
uint8_t v___x_1544_; 
v___x_1544_ = lean_usize_dec_lt(v_i_1542_, v_sz_1541_);
if (v___x_1544_ == 0)
{
return v_bs_1543_;
}
else
{
lean_object* v_v_1545_; lean_object* v___x_1546_; lean_object* v_bs_x27_1547_; lean_object* v___x_1548_; size_t v___x_1549_; size_t v___x_1550_; lean_object* v___x_1551_; 
v_v_1545_ = lean_array_uget(v_bs_1543_, v_i_1542_);
v___x_1546_ = lean_unsigned_to_nat(0u);
v_bs_x27_1547_ = lean_array_uset(v_bs_1543_, v_i_1542_, v___x_1546_);
v___x_1548_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1548_, 0, v_v_1545_);
v___x_1549_ = ((size_t)1ULL);
v___x_1550_ = lean_usize_add(v_i_1542_, v___x_1549_);
v___x_1551_ = lean_array_uset(v_bs_x27_1547_, v_i_1542_, v___x_1548_);
v_i_1542_ = v___x_1550_;
v_bs_1543_ = v___x_1551_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2___boxed(lean_object* v_sz_1553_, lean_object* v_i_1554_, lean_object* v_bs_1555_){
_start:
{
size_t v_sz_boxed_1556_; size_t v_i_boxed_1557_; lean_object* v_res_1558_; 
v_sz_boxed_1556_ = lean_unbox_usize(v_sz_1553_);
lean_dec(v_sz_1553_);
v_i_boxed_1557_ = lean_unbox_usize(v_i_1554_);
lean_dec(v_i_1554_);
v_res_1558_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2(v_sz_boxed_1556_, v_i_boxed_1557_, v_bs_1555_);
return v_res_1558_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2(lean_object* v_a_1559_){
_start:
{
size_t v_sz_1560_; size_t v___x_1561_; lean_object* v___x_1562_; lean_object* v___x_1563_; 
v_sz_1560_ = lean_array_size(v_a_1559_);
v___x_1561_ = ((size_t)0ULL);
v___x_1562_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2_spec__2(v_sz_1560_, v___x_1561_, v_a_1559_);
v___x_1563_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1563_, 0, v___x_1562_);
return v___x_1563_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0(size_t v_sz_1564_, size_t v_i_1565_, lean_object* v_bs_1566_){
_start:
{
uint8_t v___x_1567_; 
v___x_1567_ = lean_usize_dec_lt(v_i_1565_, v_sz_1564_);
if (v___x_1567_ == 0)
{
return v_bs_1566_;
}
else
{
lean_object* v_v_1568_; lean_object* v_ns_1569_; lean_object* v_target_1570_; lean_object* v___x_1572_; uint8_t v_isShared_1573_; uint8_t v_isSharedCheck_1593_; 
v_v_1568_ = lean_array_uget(v_bs_1566_, v_i_1565_);
v_ns_1569_ = lean_ctor_get(v_v_1568_, 0);
v_target_1570_ = lean_ctor_get(v_v_1568_, 1);
v_isSharedCheck_1593_ = !lean_is_exclusive(v_v_1568_);
if (v_isSharedCheck_1593_ == 0)
{
v___x_1572_ = v_v_1568_;
v_isShared_1573_ = v_isSharedCheck_1593_;
goto v_resetjp_1571_;
}
else
{
lean_inc(v_target_1570_);
lean_inc(v_ns_1569_);
lean_dec(v_v_1568_);
v___x_1572_ = lean_box(0);
v_isShared_1573_ = v_isSharedCheck_1593_;
goto v_resetjp_1571_;
}
v_resetjp_1571_:
{
lean_object* v___x_1574_; lean_object* v___x_1575_; lean_object* v___x_1576_; lean_object* v_bs_x27_1577_; lean_object* v___x_1578_; lean_object* v___x_1579_; lean_object* v___x_1581_; 
v___x_1574_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13));
v___x_1575_ = lean_box(0);
v___x_1576_ = lean_unsigned_to_nat(0u);
v_bs_x27_1577_ = lean_array_uset(v_bs_1566_, v_i_1565_, v___x_1576_);
v___x_1578_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_ns_1569_, v___x_1567_);
v___x_1579_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1579_, 0, v___x_1578_);
if (v_isShared_1573_ == 0)
{
lean_ctor_set(v___x_1572_, 1, v___x_1579_);
lean_ctor_set(v___x_1572_, 0, v___x_1574_);
v___x_1581_ = v___x_1572_;
goto v_reusejp_1580_;
}
else
{
lean_object* v_reuseFailAlloc_1592_; 
v_reuseFailAlloc_1592_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1592_, 0, v___x_1574_);
lean_ctor_set(v_reuseFailAlloc_1592_, 1, v___x_1579_);
v___x_1581_ = v_reuseFailAlloc_1592_;
goto v_reusejp_1580_;
}
v_reusejp_1580_:
{
lean_object* v___x_1582_; lean_object* v___x_1583_; lean_object* v___x_1584_; lean_object* v___x_1585_; lean_object* v___x_1586_; lean_object* v___x_1587_; size_t v___x_1588_; size_t v___x_1589_; lean_object* v___x_1590_; 
v___x_1582_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_readTypeModule___closed__0));
v___x_1583_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1583_, 0, v_target_1570_);
v___x_1584_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1584_, 0, v___x_1582_);
lean_ctor_set(v___x_1584_, 1, v___x_1583_);
v___x_1585_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1585_, 0, v___x_1584_);
lean_ctor_set(v___x_1585_, 1, v___x_1575_);
v___x_1586_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1586_, 0, v___x_1581_);
lean_ctor_set(v___x_1586_, 1, v___x_1585_);
v___x_1587_ = l_Lean_Json_mkObj(v___x_1586_);
lean_dec_ref_known(v___x_1586_, 2);
v___x_1588_ = ((size_t)1ULL);
v___x_1589_ = lean_usize_add(v_i_1565_, v___x_1588_);
v___x_1590_ = lean_array_uset(v_bs_x27_1577_, v_i_1565_, v___x_1587_);
v_i_1565_ = v___x_1589_;
v_bs_1566_ = v___x_1590_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0___boxed(lean_object* v_sz_1594_, lean_object* v_i_1595_, lean_object* v_bs_1596_){
_start:
{
size_t v_sz_boxed_1597_; size_t v_i_boxed_1598_; lean_object* v_res_1599_; 
v_sz_boxed_1597_ = lean_unbox_usize(v_sz_1594_);
lean_dec(v_sz_1594_);
v_i_boxed_1598_ = lean_unbox_usize(v_i_1595_);
lean_dec(v_i_1595_);
v_res_1599_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0(v_sz_boxed_1597_, v_i_boxed_1598_, v_bs_1596_);
return v_res_1599_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_json(lean_object* v_job_1600_, lean_object* v_extra_1601_){
_start:
{
lean_object* v___y_1603_; lean_object* v___y_1604_; lean_object* v_module_1608_; lean_object* v_roots_1609_; lean_object* v_namespace_x3f_1610_; lean_object* v_output_x3f_1611_; lean_object* v_path_x3f_1612_; lean_object* v_typeGroup_x3f_1613_; lean_object* v_typeModules_1614_; lean_object* v___y_1616_; lean_object* v___y_1617_; lean_object* v___y_1618_; lean_object* v___y_1619_; lean_object* v___y_1620_; lean_object* v___y_1621_; lean_object* v___y_1622_; lean_object* v___y_1623_; lean_object* v___y_1644_; lean_object* v___y_1645_; lean_object* v___y_1646_; lean_object* v___y_1647_; lean_object* v___y_1648_; uint8_t v___y_1649_; lean_object* v___y_1650_; lean_object* v___y_1651_; lean_object* v___y_1652_; lean_object* v___y_1666_; 
v_module_1608_ = lean_ctor_get(v_job_1600_, 0);
lean_inc(v_module_1608_);
v_roots_1609_ = lean_ctor_get(v_job_1600_, 1);
lean_inc_ref(v_roots_1609_);
v_namespace_x3f_1610_ = lean_ctor_get(v_job_1600_, 2);
lean_inc(v_namespace_x3f_1610_);
v_output_x3f_1611_ = lean_ctor_get(v_job_1600_, 3);
lean_inc(v_output_x3f_1611_);
v_path_x3f_1612_ = lean_ctor_get(v_job_1600_, 4);
lean_inc(v_path_x3f_1612_);
v_typeGroup_x3f_1613_ = lean_ctor_get(v_job_1600_, 5);
lean_inc(v_typeGroup_x3f_1613_);
v_typeModules_1614_ = lean_ctor_get(v_job_1600_, 6);
lean_inc_ref(v_typeModules_1614_);
lean_dec_ref(v_job_1600_);
if (lean_obj_tag(v_output_x3f_1611_) == 0)
{
lean_object* v___x_1684_; 
v___x_1684_ = lean_box(0);
v___y_1666_ = v___x_1684_;
goto v___jp_1665_;
}
else
{
lean_object* v_val_1685_; 
v_val_1685_ = lean_ctor_get(v_output_x3f_1611_, 0);
lean_inc(v_val_1685_);
lean_dec_ref_known(v_output_x3f_1611_, 1);
if (lean_obj_tag(v_val_1685_) == 0)
{
lean_object* v_path_1686_; lean_object* v___x_1688_; uint8_t v_isShared_1689_; uint8_t v_isSharedCheck_1697_; 
v_path_1686_ = lean_ctor_get(v_val_1685_, 0);
v_isSharedCheck_1697_ = !lean_is_exclusive(v_val_1685_);
if (v_isSharedCheck_1697_ == 0)
{
v___x_1688_ = v_val_1685_;
v_isShared_1689_ = v_isSharedCheck_1697_;
goto v_resetjp_1687_;
}
else
{
lean_inc(v_path_1686_);
lean_dec(v_val_1685_);
v___x_1688_ = lean_box(0);
v_isShared_1689_ = v_isSharedCheck_1697_;
goto v_resetjp_1687_;
}
v_resetjp_1687_:
{
lean_object* v___x_1690_; lean_object* v___x_1692_; 
v___x_1690_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__5));
if (v_isShared_1689_ == 0)
{
lean_ctor_set_tag(v___x_1688_, 3);
v___x_1692_ = v___x_1688_;
goto v_reusejp_1691_;
}
else
{
lean_object* v_reuseFailAlloc_1696_; 
v_reuseFailAlloc_1696_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1696_, 0, v_path_1686_);
v___x_1692_ = v_reuseFailAlloc_1696_;
goto v_reusejp_1691_;
}
v_reusejp_1691_:
{
lean_object* v___x_1693_; lean_object* v___x_1694_; lean_object* v___x_1695_; 
v___x_1693_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1693_, 0, v___x_1690_);
lean_ctor_set(v___x_1693_, 1, v___x_1692_);
v___x_1694_ = lean_box(0);
v___x_1695_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1695_, 0, v___x_1693_);
lean_ctor_set(v___x_1695_, 1, v___x_1694_);
v___y_1666_ = v___x_1695_;
goto v___jp_1665_;
}
}
}
else
{
lean_object* v_path_1698_; lean_object* v___x_1700_; uint8_t v_isShared_1701_; uint8_t v_isSharedCheck_1709_; 
v_path_1698_ = lean_ctor_get(v_val_1685_, 0);
v_isSharedCheck_1709_ = !lean_is_exclusive(v_val_1685_);
if (v_isSharedCheck_1709_ == 0)
{
v___x_1700_ = v_val_1685_;
v_isShared_1701_ = v_isSharedCheck_1709_;
goto v_resetjp_1699_;
}
else
{
lean_inc(v_path_1698_);
lean_dec(v_val_1685_);
v___x_1700_ = lean_box(0);
v_isShared_1701_ = v_isSharedCheck_1709_;
goto v_resetjp_1699_;
}
v_resetjp_1699_:
{
lean_object* v___x_1702_; lean_object* v___x_1704_; 
v___x_1702_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__3));
if (v_isShared_1701_ == 0)
{
lean_ctor_set_tag(v___x_1700_, 3);
v___x_1704_ = v___x_1700_;
goto v_reusejp_1703_;
}
else
{
lean_object* v_reuseFailAlloc_1708_; 
v_reuseFailAlloc_1708_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1708_, 0, v_path_1698_);
v___x_1704_ = v_reuseFailAlloc_1708_;
goto v_reusejp_1703_;
}
v_reusejp_1703_:
{
lean_object* v___x_1705_; lean_object* v___x_1706_; lean_object* v___x_1707_; 
v___x_1705_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1705_, 0, v___x_1702_);
lean_ctor_set(v___x_1705_, 1, v___x_1704_);
v___x_1706_ = lean_box(0);
v___x_1707_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1707_, 0, v___x_1705_);
lean_ctor_set(v___x_1707_, 1, v___x_1706_);
v___y_1666_ = v___x_1707_;
goto v___jp_1665_;
}
}
}
}
v___jp_1602_:
{
lean_object* v___x_1605_; lean_object* v___x_1606_; lean_object* v___x_1607_; 
v___x_1605_ = l_List_appendTR___redArg(v___y_1603_, v___y_1604_);
v___x_1606_ = l_List_appendTR___redArg(v___x_1605_, v_extra_1601_);
v___x_1607_ = l_Lean_Json_mkObj(v___x_1606_);
lean_dec(v___x_1606_);
return v___x_1607_;
}
v___jp_1615_:
{
lean_object* v___x_1624_; lean_object* v___x_1625_; lean_object* v___x_1626_; lean_object* v___x_1627_; lean_object* v___x_1628_; lean_object* v___x_1629_; lean_object* v___x_1630_; lean_object* v___x_1631_; lean_object* v___x_1632_; lean_object* v___x_1633_; lean_object* v___x_1634_; uint8_t v___x_1635_; 
lean_inc_ref(v___y_1616_);
v___x_1624_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_json___lam__0(v___y_1616_, v___y_1623_);
v___x_1625_ = l_List_appendTR___redArg(v___y_1621_, v___x_1624_);
v___x_1626_ = l_List_appendTR___redArg(v___x_1625_, v___y_1620_);
v___x_1627_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__11));
v___x_1628_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_json___lam__0(v___x_1627_, v___y_1618_);
v___x_1629_ = l_List_appendTR___redArg(v___x_1626_, v___x_1628_);
v___x_1630_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__9));
v___x_1631_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_json___lam__0(v___x_1630_, v___y_1617_);
v___x_1632_ = l_List_appendTR___redArg(v___x_1629_, v___x_1631_);
v___x_1633_ = lean_array_get_size(v___y_1622_);
v___x_1634_ = lean_unsigned_to_nat(0u);
v___x_1635_ = lean_nat_dec_eq(v___x_1633_, v___x_1634_);
if (v___x_1635_ == 0)
{
lean_object* v___x_1636_; size_t v_sz_1637_; size_t v___x_1638_; lean_object* v___x_1639_; lean_object* v___x_1640_; lean_object* v___x_1641_; lean_object* v___x_1642_; 
v___x_1636_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__1));
v_sz_1637_ = lean_array_size(v___y_1622_);
v___x_1638_ = ((size_t)0ULL);
v___x_1639_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__0(v_sz_1637_, v___x_1638_, v___y_1622_);
v___x_1640_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1640_, 0, v___x_1639_);
v___x_1641_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1641_, 0, v___x_1636_);
lean_ctor_set(v___x_1641_, 1, v___x_1640_);
v___x_1642_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1642_, 0, v___x_1641_);
lean_ctor_set(v___x_1642_, 1, v___y_1619_);
v___y_1603_ = v___x_1632_;
v___y_1604_ = v___x_1642_;
goto v___jp_1602_;
}
else
{
lean_dec_ref(v___y_1622_);
v___y_1603_ = v___x_1632_;
v___y_1604_ = v___y_1619_;
goto v___jp_1602_;
}
}
v___jp_1643_:
{
lean_object* v___x_1653_; lean_object* v___x_1654_; 
v___x_1653_ = l_List_appendTR___redArg(v___y_1647_, v___y_1652_);
v___x_1654_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__13));
if (lean_obj_tag(v___y_1646_) == 0)
{
lean_object* v___x_1655_; 
v___x_1655_ = lean_box(0);
v___y_1616_ = v___x_1654_;
v___y_1617_ = v___y_1645_;
v___y_1618_ = v___y_1644_;
v___y_1619_ = v___y_1648_;
v___y_1620_ = v___y_1650_;
v___y_1621_ = v___x_1653_;
v___y_1622_ = v___y_1651_;
v___y_1623_ = v___x_1655_;
goto v___jp_1615_;
}
else
{
lean_object* v_val_1656_; lean_object* v___x_1658_; uint8_t v_isShared_1659_; uint8_t v_isSharedCheck_1664_; 
v_val_1656_ = lean_ctor_get(v___y_1646_, 0);
v_isSharedCheck_1664_ = !lean_is_exclusive(v___y_1646_);
if (v_isSharedCheck_1664_ == 0)
{
v___x_1658_ = v___y_1646_;
v_isShared_1659_ = v_isSharedCheck_1664_;
goto v_resetjp_1657_;
}
else
{
lean_inc(v_val_1656_);
lean_dec(v___y_1646_);
v___x_1658_ = lean_box(0);
v_isShared_1659_ = v_isSharedCheck_1664_;
goto v_resetjp_1657_;
}
v_resetjp_1657_:
{
lean_object* v___x_1660_; lean_object* v___x_1662_; 
v___x_1660_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_val_1656_, v___y_1649_);
if (v_isShared_1659_ == 0)
{
lean_ctor_set(v___x_1658_, 0, v___x_1660_);
v___x_1662_ = v___x_1658_;
goto v_reusejp_1661_;
}
else
{
lean_object* v_reuseFailAlloc_1663_; 
v_reuseFailAlloc_1663_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1663_, 0, v___x_1660_);
v___x_1662_ = v_reuseFailAlloc_1663_;
goto v_reusejp_1661_;
}
v_reusejp_1661_:
{
v___y_1616_ = v___x_1654_;
v___y_1617_ = v___y_1645_;
v___y_1618_ = v___y_1644_;
v___y_1619_ = v___y_1648_;
v___y_1620_ = v___y_1650_;
v___y_1621_ = v___x_1653_;
v___y_1622_ = v___y_1651_;
v___y_1623_ = v___x_1662_;
goto v___jp_1615_;
}
}
}
}
v___jp_1665_:
{
lean_object* v___x_1667_; uint8_t v___x_1668_; lean_object* v___x_1669_; lean_object* v___x_1670_; lean_object* v___x_1671_; lean_object* v___x_1672_; lean_object* v___x_1673_; lean_object* v___x_1674_; lean_object* v___x_1675_; uint8_t v___x_1676_; 
v___x_1667_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__7));
v___x_1668_ = 1;
v___x_1669_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_1608_, v___x_1668_);
v___x_1670_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1670_, 0, v___x_1669_);
v___x_1671_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1671_, 0, v___x_1667_);
lean_ctor_set(v___x_1671_, 1, v___x_1670_);
v___x_1672_ = lean_box(0);
v___x_1673_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1673_, 0, v___x_1671_);
lean_ctor_set(v___x_1673_, 1, v___x_1672_);
v___x_1674_ = lean_array_get_size(v_roots_1609_);
v___x_1675_ = lean_unsigned_to_nat(0u);
v___x_1676_ = lean_nat_dec_eq(v___x_1674_, v___x_1675_);
if (v___x_1676_ == 0)
{
lean_object* v___x_1677_; size_t v_sz_1678_; size_t v___x_1679_; lean_object* v___x_1680_; lean_object* v___x_1681_; lean_object* v___x_1682_; lean_object* v___x_1683_; 
v___x_1677_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__8));
v_sz_1678_ = lean_array_size(v_roots_1609_);
v___x_1679_ = ((size_t)0ULL);
v___x_1680_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_Common_json_spec__1(v_sz_1678_, v___x_1679_, v_roots_1609_);
v___x_1681_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Module_Common_json_spec__2(v___x_1680_);
v___x_1682_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1682_, 0, v___x_1677_);
lean_ctor_set(v___x_1682_, 1, v___x_1681_);
v___x_1683_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1683_, 0, v___x_1682_);
lean_ctor_set(v___x_1683_, 1, v___x_1672_);
v___y_1644_ = v_path_x3f_1612_;
v___y_1645_ = v_typeGroup_x3f_1613_;
v___y_1646_ = v_namespace_x3f_1610_;
v___y_1647_ = v___x_1673_;
v___y_1648_ = v___x_1672_;
v___y_1649_ = v___x_1668_;
v___y_1650_ = v___y_1666_;
v___y_1651_ = v_typeModules_1614_;
v___y_1652_ = v___x_1683_;
goto v___jp_1643_;
}
else
{
lean_dec_ref(v_roots_1609_);
v___y_1644_ = v_path_x3f_1612_;
v___y_1645_ = v_typeGroup_x3f_1613_;
v___y_1646_ = v_namespace_x3f_1610_;
v___y_1647_ = v___x_1673_;
v___y_1648_ = v___x_1672_;
v___y_1649_ = v___x_1668_;
v___y_1650_ = v___y_1666_;
v___y_1651_ = v_typeModules_1614_;
v___y_1652_ = v___x_1672_;
goto v___jp_1643_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__0(lean_object* v_index_1710_, lean_object* v_job_1711_){
_start:
{
lean_object* v_typeGroup_x3f_1712_; 
v_typeGroup_x3f_1712_ = lean_ctor_get(v_job_1711_, 5);
if (lean_obj_tag(v_typeGroup_x3f_1712_) == 0)
{
lean_object* v___x_1713_; 
lean_dec_ref(v_job_1711_);
lean_dec_ref(v_index_1710_);
v___x_1713_ = lean_unsigned_to_nat(0u);
return v___x_1713_;
}
else
{
lean_object* v_module_1714_; lean_object* v___x_1715_; 
v_module_1714_ = lean_ctor_get(v_job_1711_, 0);
lean_inc(v_module_1714_);
lean_dec_ref(v_job_1711_);
v___x_1715_ = lean_apply_1(v_index_1710_, v_module_1714_);
if (lean_obj_tag(v___x_1715_) == 0)
{
lean_object* v___x_1716_; 
v___x_1716_ = lean_unsigned_to_nat(0u);
return v___x_1716_;
}
else
{
lean_object* v_val_1717_; lean_object* v___x_1718_; lean_object* v___x_1719_; 
v_val_1717_ = lean_ctor_get(v___x_1715_, 0);
lean_inc(v_val_1717_);
lean_dec_ref_known(v___x_1715_, 1);
v___x_1718_ = lean_unsigned_to_nat(1u);
v___x_1719_ = lean_nat_add(v_val_1717_, v___x_1718_);
lean_dec(v_val_1717_);
return v___x_1719_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg(lean_object* v_index_1720_, lean_object* v_hi_1721_, lean_object* v_pivot_1722_, lean_object* v_as_1723_, lean_object* v_i_1724_, lean_object* v_k_1725_){
_start:
{
uint8_t v___y_1727_; uint8_t v___x_1736_; 
v___x_1736_ = lean_nat_dec_lt(v_k_1725_, v_hi_1721_);
if (v___x_1736_ == 0)
{
lean_object* v___x_1737_; lean_object* v___x_1738_; 
lean_dec(v_k_1725_);
lean_dec_ref(v_pivot_1722_);
lean_dec_ref(v_index_1720_);
v___x_1737_ = lean_array_fswap(v_as_1723_, v_i_1724_, v_hi_1721_);
v___x_1738_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1738_, 0, v_i_1724_);
lean_ctor_set(v___x_1738_, 1, v___x_1737_);
return v___x_1738_;
}
else
{
lean_object* v___x_1739_; lean_object* v_fst_1740_; lean_object* v_snd_1741_; lean_object* v_fst_1742_; lean_object* v_snd_1743_; lean_object* v___x_1744_; lean_object* v___x_1745_; uint8_t v___x_1746_; 
v___x_1739_ = lean_array_fget_borrowed(v_as_1723_, v_k_1725_);
v_fst_1740_ = lean_ctor_get(v___x_1739_, 0);
v_snd_1741_ = lean_ctor_get(v___x_1739_, 1);
v_fst_1742_ = lean_ctor_get(v_pivot_1722_, 0);
v_snd_1743_ = lean_ctor_get(v_pivot_1722_, 1);
lean_inc(v_fst_1740_);
lean_inc_ref_n(v_index_1720_, 2);
v___x_1744_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__0(v_index_1720_, v_fst_1740_);
lean_inc(v_fst_1742_);
v___x_1745_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__0(v_index_1720_, v_fst_1742_);
v___x_1746_ = lean_nat_dec_eq(v___x_1744_, v___x_1745_);
if (v___x_1746_ == 0)
{
uint8_t v___x_1747_; 
v___x_1747_ = lean_nat_dec_lt(v___x_1744_, v___x_1745_);
lean_dec(v___x_1745_);
lean_dec(v___x_1744_);
v___y_1727_ = v___x_1747_;
goto v___jp_1726_;
}
else
{
uint8_t v___x_1748_; 
lean_dec(v___x_1745_);
lean_dec(v___x_1744_);
v___x_1748_ = lean_nat_dec_lt(v_snd_1741_, v_snd_1743_);
v___y_1727_ = v___x_1748_;
goto v___jp_1726_;
}
}
v___jp_1726_:
{
if (v___y_1727_ == 0)
{
lean_object* v___x_1728_; lean_object* v___x_1729_; 
v___x_1728_ = lean_unsigned_to_nat(1u);
v___x_1729_ = lean_nat_add(v_k_1725_, v___x_1728_);
lean_dec(v_k_1725_);
v_k_1725_ = v___x_1729_;
goto _start;
}
else
{
lean_object* v___x_1731_; lean_object* v___x_1732_; lean_object* v___x_1733_; lean_object* v___x_1734_; 
v___x_1731_ = lean_array_fswap(v_as_1723_, v_i_1724_, v_k_1725_);
v___x_1732_ = lean_unsigned_to_nat(1u);
v___x_1733_ = lean_nat_add(v_i_1724_, v___x_1732_);
lean_dec(v_i_1724_);
v___x_1734_ = lean_nat_add(v_k_1725_, v___x_1732_);
lean_dec(v_k_1725_);
v_as_1723_ = v___x_1731_;
v_i_1724_ = v___x_1733_;
v_k_1725_ = v___x_1734_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg___boxed(lean_object* v_index_1749_, lean_object* v_hi_1750_, lean_object* v_pivot_1751_, lean_object* v_as_1752_, lean_object* v_i_1753_, lean_object* v_k_1754_){
_start:
{
lean_object* v_res_1755_; 
v_res_1755_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg(v_index_1749_, v_hi_1750_, v_pivot_1751_, v_as_1752_, v_i_1753_, v_k_1754_);
lean_dec(v_hi_1750_);
return v_res_1755_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(lean_object* v_rank_1756_, lean_object* v_x_1757_, lean_object* v_x_1758_){
_start:
{
lean_object* v_fst_1759_; lean_object* v_snd_1760_; lean_object* v_fst_1761_; lean_object* v_snd_1762_; lean_object* v___x_1763_; lean_object* v___x_1764_; uint8_t v___x_1765_; 
v_fst_1759_ = lean_ctor_get(v_x_1757_, 0);
lean_inc(v_fst_1759_);
v_snd_1760_ = lean_ctor_get(v_x_1757_, 1);
lean_inc(v_snd_1760_);
lean_dec_ref(v_x_1757_);
v_fst_1761_ = lean_ctor_get(v_x_1758_, 0);
lean_inc(v_fst_1761_);
v_snd_1762_ = lean_ctor_get(v_x_1758_, 1);
lean_inc(v_snd_1762_);
lean_dec_ref(v_x_1758_);
lean_inc_ref(v_rank_1756_);
v___x_1763_ = lean_apply_1(v_rank_1756_, v_fst_1759_);
v___x_1764_ = lean_apply_1(v_rank_1756_, v_fst_1761_);
v___x_1765_ = lean_nat_dec_eq(v___x_1763_, v___x_1764_);
if (v___x_1765_ == 0)
{
uint8_t v___x_1766_; 
lean_dec(v_snd_1762_);
lean_dec(v_snd_1760_);
v___x_1766_ = lean_nat_dec_lt(v___x_1763_, v___x_1764_);
lean_dec(v___x_1764_);
lean_dec(v___x_1763_);
return v___x_1766_;
}
else
{
uint8_t v___x_1767_; 
lean_dec(v___x_1764_);
lean_dec(v___x_1763_);
v___x_1767_ = lean_nat_dec_lt(v_snd_1760_, v_snd_1762_);
lean_dec(v_snd_1762_);
lean_dec(v_snd_1760_);
return v___x_1767_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1___boxed(lean_object* v_rank_1768_, lean_object* v_x_1769_, lean_object* v_x_1770_){
_start:
{
uint8_t v_res_1771_; lean_object* v_r_1772_; 
v_res_1771_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(v_rank_1768_, v_x_1769_, v_x_1770_);
v_r_1772_ = lean_box(v_res_1771_);
return v_r_1772_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(lean_object* v_index_1773_, lean_object* v_n_1774_, lean_object* v_as_1775_, lean_object* v_lo_1776_, lean_object* v_hi_1777_){
_start:
{
lean_object* v___y_1779_; uint8_t v___x_1789_; 
v___x_1789_ = lean_nat_dec_lt(v_lo_1776_, v_hi_1777_);
if (v___x_1789_ == 0)
{
lean_dec(v_lo_1776_);
lean_dec_ref(v_index_1773_);
return v_as_1775_;
}
else
{
lean_object* v_rank_1790_; lean_object* v___x_1791_; lean_object* v___x_1792_; lean_object* v_mid_1793_; lean_object* v___y_1795_; lean_object* v___y_1801_; lean_object* v___x_1806_; lean_object* v___x_1807_; uint8_t v___x_1808_; 
lean_inc_ref(v_index_1773_);
v_rank_1790_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__0), 2, 1);
lean_closure_set(v_rank_1790_, 0, v_index_1773_);
v___x_1791_ = lean_nat_add(v_lo_1776_, v_hi_1777_);
v___x_1792_ = lean_unsigned_to_nat(1u);
v_mid_1793_ = lean_nat_shiftr(v___x_1791_, v___x_1792_);
lean_dec(v___x_1791_);
v___x_1806_ = lean_array_fget_borrowed(v_as_1775_, v_mid_1793_);
v___x_1807_ = lean_array_fget_borrowed(v_as_1775_, v_lo_1776_);
lean_inc(v___x_1807_);
lean_inc(v___x_1806_);
lean_inc_ref(v_rank_1790_);
v___x_1808_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(v_rank_1790_, v___x_1806_, v___x_1807_);
if (v___x_1808_ == 0)
{
v___y_1801_ = v_as_1775_;
goto v___jp_1800_;
}
else
{
lean_object* v___x_1809_; 
v___x_1809_ = lean_array_fswap(v_as_1775_, v_lo_1776_, v_mid_1793_);
v___y_1801_ = v___x_1809_;
goto v___jp_1800_;
}
v___jp_1794_:
{
lean_object* v___x_1796_; lean_object* v___x_1797_; uint8_t v___x_1798_; 
v___x_1796_ = lean_array_fget_borrowed(v___y_1795_, v_mid_1793_);
v___x_1797_ = lean_array_fget_borrowed(v___y_1795_, v_hi_1777_);
lean_inc(v___x_1797_);
lean_inc(v___x_1796_);
v___x_1798_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(v_rank_1790_, v___x_1796_, v___x_1797_);
if (v___x_1798_ == 0)
{
lean_dec(v_mid_1793_);
v___y_1779_ = v___y_1795_;
goto v___jp_1778_;
}
else
{
lean_object* v___x_1799_; 
v___x_1799_ = lean_array_fswap(v___y_1795_, v_mid_1793_, v_hi_1777_);
lean_dec(v_mid_1793_);
v___y_1779_ = v___x_1799_;
goto v___jp_1778_;
}
}
v___jp_1800_:
{
lean_object* v___x_1802_; lean_object* v___x_1803_; uint8_t v___x_1804_; 
v___x_1802_ = lean_array_fget_borrowed(v___y_1801_, v_hi_1777_);
v___x_1803_ = lean_array_fget_borrowed(v___y_1801_, v_lo_1776_);
lean_inc(v___x_1803_);
lean_inc(v___x_1802_);
lean_inc_ref(v_rank_1790_);
v___x_1804_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___lam__1(v_rank_1790_, v___x_1802_, v___x_1803_);
if (v___x_1804_ == 0)
{
v___y_1795_ = v___y_1801_;
goto v___jp_1794_;
}
else
{
lean_object* v___x_1805_; 
v___x_1805_ = lean_array_fswap(v___y_1801_, v_lo_1776_, v_hi_1777_);
v___y_1795_ = v___x_1805_;
goto v___jp_1794_;
}
}
}
v___jp_1778_:
{
lean_object* v_pivot_1780_; lean_object* v___x_1781_; lean_object* v_fst_1782_; lean_object* v_snd_1783_; uint8_t v___x_1784_; 
v_pivot_1780_ = lean_array_fget(v___y_1779_, v_hi_1777_);
lean_inc_n(v_lo_1776_, 2);
lean_inc_ref(v_index_1773_);
v___x_1781_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg(v_index_1773_, v_hi_1777_, v_pivot_1780_, v___y_1779_, v_lo_1776_, v_lo_1776_);
v_fst_1782_ = lean_ctor_get(v___x_1781_, 0);
lean_inc(v_fst_1782_);
v_snd_1783_ = lean_ctor_get(v___x_1781_, 1);
lean_inc(v_snd_1783_);
lean_dec_ref(v___x_1781_);
v___x_1784_ = lean_nat_dec_le(v_hi_1777_, v_fst_1782_);
if (v___x_1784_ == 0)
{
lean_object* v___x_1785_; lean_object* v___x_1786_; lean_object* v___x_1787_; 
lean_inc_ref(v_index_1773_);
v___x_1785_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(v_index_1773_, v_n_1774_, v_snd_1783_, v_lo_1776_, v_fst_1782_);
v___x_1786_ = lean_unsigned_to_nat(1u);
v___x_1787_ = lean_nat_add(v_fst_1782_, v___x_1786_);
lean_dec(v_fst_1782_);
v_as_1775_ = v___x_1785_;
v_lo_1776_ = v___x_1787_;
goto _start;
}
else
{
lean_dec(v_fst_1782_);
lean_dec(v_lo_1776_);
lean_dec_ref(v_index_1773_);
return v_snd_1783_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg___boxed(lean_object* v_index_1810_, lean_object* v_n_1811_, lean_object* v_as_1812_, lean_object* v_lo_1813_, lean_object* v_hi_1814_){
_start:
{
lean_object* v_res_1815_; 
v_res_1815_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(v_index_1810_, v_n_1811_, v_as_1812_, v_lo_1813_, v_hi_1814_);
lean_dec(v_hi_1814_);
lean_dec(v_n_1811_);
return v_res_1815_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0(size_t v_sz_1816_, size_t v_i_1817_, lean_object* v_bs_1818_){
_start:
{
uint8_t v___x_1819_; 
v___x_1819_ = lean_usize_dec_lt(v_i_1817_, v_sz_1816_);
if (v___x_1819_ == 0)
{
return v_bs_1818_;
}
else
{
lean_object* v_v_1820_; lean_object* v_snd_1821_; lean_object* v___x_1822_; lean_object* v_bs_x27_1823_; size_t v___x_1824_; size_t v___x_1825_; lean_object* v___x_1826_; 
v_v_1820_ = lean_array_uget_borrowed(v_bs_1818_, v_i_1817_);
v_snd_1821_ = lean_ctor_get(v_v_1820_, 1);
lean_inc(v_snd_1821_);
v___x_1822_ = lean_unsigned_to_nat(0u);
v_bs_x27_1823_ = lean_array_uset(v_bs_1818_, v_i_1817_, v___x_1822_);
v___x_1824_ = ((size_t)1ULL);
v___x_1825_ = lean_usize_add(v_i_1817_, v___x_1824_);
v___x_1826_ = lean_array_uset(v_bs_x27_1823_, v_i_1817_, v_snd_1821_);
v_i_1817_ = v___x_1825_;
v_bs_1818_ = v___x_1826_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0___boxed(lean_object* v_sz_1828_, lean_object* v_i_1829_, lean_object* v_bs_1830_){
_start:
{
size_t v_sz_boxed_1831_; size_t v_i_boxed_1832_; lean_object* v_res_1833_; 
v_sz_boxed_1831_ = lean_unbox_usize(v_sz_1828_);
lean_dec(v_sz_1828_);
v_i_boxed_1832_ = lean_unbox_usize(v_i_1829_);
lean_dec(v_i_1829_);
v_res_1833_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0(v_sz_boxed_1831_, v_i_boxed_1832_, v_bs_1830_);
return v_res_1833_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_order(lean_object* v_index_1834_, lean_object* v_jobs_1835_){
_start:
{
lean_object* v___y_1837_; lean_object* v___x_1841_; lean_object* v___x_1842_; lean_object* v___x_1843_; lean_object* v___y_1845_; lean_object* v___y_1846_; uint8_t v___x_1848_; 
v___x_1841_ = lean_unsigned_to_nat(0u);
v___x_1842_ = l_Array_zipIdx___redArg(v_jobs_1835_, v___x_1841_);
v___x_1843_ = lean_array_get_size(v___x_1842_);
v___x_1848_ = lean_nat_dec_eq(v___x_1843_, v___x_1841_);
if (v___x_1848_ == 0)
{
lean_object* v___x_1849_; lean_object* v___x_1850_; lean_object* v___y_1852_; uint8_t v___x_1854_; 
v___x_1849_ = lean_unsigned_to_nat(1u);
v___x_1850_ = lean_nat_sub(v___x_1843_, v___x_1849_);
v___x_1854_ = lean_nat_dec_le(v___x_1841_, v___x_1850_);
if (v___x_1854_ == 0)
{
lean_inc(v___x_1850_);
v___y_1852_ = v___x_1850_;
goto v___jp_1851_;
}
else
{
v___y_1852_ = v___x_1841_;
goto v___jp_1851_;
}
v___jp_1851_:
{
uint8_t v___x_1853_; 
v___x_1853_ = lean_nat_dec_le(v___y_1852_, v___x_1850_);
if (v___x_1853_ == 0)
{
lean_dec(v___x_1850_);
lean_inc(v___y_1852_);
v___y_1845_ = v___y_1852_;
v___y_1846_ = v___y_1852_;
goto v___jp_1844_;
}
else
{
v___y_1845_ = v___y_1852_;
v___y_1846_ = v___x_1850_;
goto v___jp_1844_;
}
}
}
else
{
lean_dec_ref(v_index_1834_);
v___y_1837_ = v___x_1842_;
goto v___jp_1836_;
}
v___jp_1836_:
{
size_t v_sz_1838_; size_t v___x_1839_; lean_object* v___x_1840_; 
v_sz_1838_ = lean_array_size(v___y_1837_);
v___x_1839_ = ((size_t)0ULL);
v___x_1840_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_order_spec__0(v_sz_1838_, v___x_1839_, v___y_1837_);
return v___x_1840_;
}
v___jp_1844_:
{
lean_object* v___x_1847_; 
v___x_1847_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(v_index_1834_, v___x_1843_, v___x_1842_, v___y_1845_, v___y_1846_);
lean_dec(v___y_1846_);
v___y_1837_ = v___x_1847_;
goto v___jp_1836_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1(lean_object* v_index_1855_, lean_object* v_n_1856_, lean_object* v_as_1857_, lean_object* v_lo_1858_, lean_object* v_hi_1859_, lean_object* v_w_1860_, lean_object* v_hlo_1861_, lean_object* v_hhi_1862_){
_start:
{
lean_object* v___x_1863_; 
v___x_1863_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___redArg(v_index_1855_, v_n_1856_, v_as_1857_, v_lo_1858_, v_hi_1859_);
return v___x_1863_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1___boxed(lean_object* v_index_1864_, lean_object* v_n_1865_, lean_object* v_as_1866_, lean_object* v_lo_1867_, lean_object* v_hi_1868_, lean_object* v_w_1869_, lean_object* v_hlo_1870_, lean_object* v_hhi_1871_){
_start:
{
lean_object* v_res_1872_; 
v_res_1872_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1(v_index_1864_, v_n_1865_, v_as_1866_, v_lo_1867_, v_hi_1868_, v_w_1869_, v_hlo_1870_, v_hhi_1871_);
lean_dec(v_hi_1868_);
lean_dec(v_n_1865_);
return v_res_1872_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1(lean_object* v_index_1873_, lean_object* v_n_1874_, lean_object* v_lo_1875_, lean_object* v_hi_1876_, lean_object* v_hhi_1877_, lean_object* v_pivot_1878_, lean_object* v_as_1879_, lean_object* v_i_1880_, lean_object* v_k_1881_, lean_object* v_ilo_1882_, lean_object* v_ik_1883_, lean_object* v_w_1884_){
_start:
{
lean_object* v___x_1885_; 
v___x_1885_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___redArg(v_index_1873_, v_hi_1876_, v_pivot_1878_, v_as_1879_, v_i_1880_, v_k_1881_);
return v___x_1885_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1___boxed(lean_object* v_index_1886_, lean_object* v_n_1887_, lean_object* v_lo_1888_, lean_object* v_hi_1889_, lean_object* v_hhi_1890_, lean_object* v_pivot_1891_, lean_object* v_as_1892_, lean_object* v_i_1893_, lean_object* v_k_1894_, lean_object* v_ilo_1895_, lean_object* v_ik_1896_, lean_object* v_w_1897_){
_start:
{
lean_object* v_res_1898_; 
v_res_1898_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Module_order_spec__1_spec__1(v_index_1886_, v_n_1887_, v_lo_1888_, v_hi_1889_, v_hhi_1890_, v_pivot_1891_, v_as_1892_, v_i_1893_, v_k_1894_, v_ilo_1895_, v_ik_1896_, v_w_1897_);
lean_dec(v_hi_1889_);
lean_dec(v_lo_1888_);
lean_dec(v_n_1887_);
return v_res_1898_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0(lean_object* v_s_1899_){
_start:
{
lean_object* v___x_1901_; lean_object* v_putStr_1902_; lean_object* v___x_1903_; 
v___x_1901_ = lean_get_stdout();
v_putStr_1902_ = lean_ctor_get(v___x_1901_, 4);
lean_inc_ref(v_putStr_1902_);
lean_dec_ref(v___x_1901_);
v___x_1903_ = lean_apply_2(v_putStr_1902_, v_s_1899_, lean_box(0));
return v___x_1903_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0___boxed(lean_object* v_s_1904_, lean_object* v_a_1905_){
_start:
{
lean_object* v_res_1906_; 
v_res_1906_ = lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0(v_s_1904_);
return v_res_1906_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_write(lean_object* v_job_1908_, lean_object* v_source_1909_){
_start:
{
lean_object* v_output_x3f_1911_; 
v_output_x3f_1911_ = lean_ctor_get(v_job_1908_, 3);
lean_inc(v_output_x3f_1911_);
if (lean_obj_tag(v_output_x3f_1911_) == 0)
{
lean_object* v___x_1912_; 
lean_dec_ref(v_job_1908_);
v___x_1912_ = lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Module_Common_write_spec__0(v_source_1909_);
if (lean_obj_tag(v___x_1912_) == 0)
{
lean_object* v___x_1914_; uint8_t v_isShared_1915_; uint8_t v_isSharedCheck_1920_; 
v_isSharedCheck_1920_ = !lean_is_exclusive(v___x_1912_);
if (v_isSharedCheck_1920_ == 0)
{
lean_object* v_unused_1921_; 
v_unused_1921_ = lean_ctor_get(v___x_1912_, 0);
lean_dec(v_unused_1921_);
v___x_1914_ = v___x_1912_;
v_isShared_1915_ = v_isSharedCheck_1920_;
goto v_resetjp_1913_;
}
else
{
lean_dec(v___x_1912_);
v___x_1914_ = lean_box(0);
v_isShared_1915_ = v_isSharedCheck_1920_;
goto v_resetjp_1913_;
}
v_resetjp_1913_:
{
lean_object* v___x_1916_; lean_object* v___x_1918_; 
v___x_1916_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Shape_keys___closed__0));
if (v_isShared_1915_ == 0)
{
lean_ctor_set(v___x_1914_, 0, v___x_1916_);
v___x_1918_ = v___x_1914_;
goto v_reusejp_1917_;
}
else
{
lean_object* v_reuseFailAlloc_1919_; 
v_reuseFailAlloc_1919_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1919_, 0, v___x_1916_);
v___x_1918_ = v_reuseFailAlloc_1919_;
goto v_reusejp_1917_;
}
v_reusejp_1917_:
{
return v___x_1918_;
}
}
}
else
{
lean_object* v_a_1922_; lean_object* v___x_1924_; uint8_t v_isShared_1925_; uint8_t v_isSharedCheck_1929_; 
v_a_1922_ = lean_ctor_get(v___x_1912_, 0);
v_isSharedCheck_1929_ = !lean_is_exclusive(v___x_1912_);
if (v_isSharedCheck_1929_ == 0)
{
v___x_1924_ = v___x_1912_;
v_isShared_1925_ = v_isSharedCheck_1929_;
goto v_resetjp_1923_;
}
else
{
lean_inc(v_a_1922_);
lean_dec(v___x_1912_);
v___x_1924_ = lean_box(0);
v_isShared_1925_ = v_isSharedCheck_1929_;
goto v_resetjp_1923_;
}
v_resetjp_1923_:
{
lean_object* v___x_1927_; 
if (v_isShared_1925_ == 0)
{
v___x_1927_ = v___x_1924_;
goto v_reusejp_1926_;
}
else
{
lean_object* v_reuseFailAlloc_1928_; 
v_reuseFailAlloc_1928_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1928_, 0, v_a_1922_);
v___x_1927_ = v_reuseFailAlloc_1928_;
goto v_reusejp_1926_;
}
v_reusejp_1926_:
{
return v___x_1927_;
}
}
}
}
else
{
lean_object* v_val_1930_; lean_object* v___x_1932_; uint8_t v_isShared_1933_; uint8_t v_isSharedCheck_1986_; 
v_val_1930_ = lean_ctor_get(v_output_x3f_1911_, 0);
v_isSharedCheck_1986_ = !lean_is_exclusive(v_output_x3f_1911_);
if (v_isSharedCheck_1986_ == 0)
{
v___x_1932_ = v_output_x3f_1911_;
v_isShared_1933_ = v_isSharedCheck_1986_;
goto v_resetjp_1931_;
}
else
{
lean_inc(v_val_1930_);
lean_dec(v_output_x3f_1911_);
v___x_1932_ = lean_box(0);
v_isShared_1933_ = v_isSharedCheck_1986_;
goto v_resetjp_1931_;
}
v_resetjp_1931_:
{
if (lean_obj_tag(v_val_1930_) == 0)
{
lean_object* v_path_1934_; lean_object* v___x_1956_; 
lean_del_object(v___x_1932_);
lean_dec_ref(v_job_1908_);
v_path_1934_ = lean_ctor_get(v_val_1930_, 0);
lean_inc_ref_n(v_path_1934_, 2);
lean_dec_ref_known(v_val_1930_, 1);
v___x_1956_ = l_System_FilePath_parent(v_path_1934_);
if (lean_obj_tag(v___x_1956_) == 1)
{
lean_object* v_val_1957_; lean_object* v___x_1958_; 
v_val_1957_ = lean_ctor_get(v___x_1956_, 0);
lean_inc(v_val_1957_);
lean_dec_ref_known(v___x_1956_, 1);
v___x_1958_ = l_IO_FS_createDirAll(v_val_1957_);
if (lean_obj_tag(v___x_1958_) == 0)
{
lean_dec_ref_known(v___x_1958_, 1);
goto v___jp_1935_;
}
else
{
lean_object* v_a_1959_; lean_object* v___x_1961_; uint8_t v_isShared_1962_; uint8_t v_isSharedCheck_1966_; 
lean_dec_ref(v_path_1934_);
lean_dec_ref(v_source_1909_);
v_a_1959_ = lean_ctor_get(v___x_1958_, 0);
v_isSharedCheck_1966_ = !lean_is_exclusive(v___x_1958_);
if (v_isSharedCheck_1966_ == 0)
{
v___x_1961_ = v___x_1958_;
v_isShared_1962_ = v_isSharedCheck_1966_;
goto v_resetjp_1960_;
}
else
{
lean_inc(v_a_1959_);
lean_dec(v___x_1958_);
v___x_1961_ = lean_box(0);
v_isShared_1962_ = v_isSharedCheck_1966_;
goto v_resetjp_1960_;
}
v_resetjp_1960_:
{
lean_object* v___x_1964_; 
if (v_isShared_1962_ == 0)
{
v___x_1964_ = v___x_1961_;
goto v_reusejp_1963_;
}
else
{
lean_object* v_reuseFailAlloc_1965_; 
v_reuseFailAlloc_1965_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1965_, 0, v_a_1959_);
v___x_1964_ = v_reuseFailAlloc_1965_;
goto v_reusejp_1963_;
}
v_reusejp_1963_:
{
return v___x_1964_;
}
}
}
}
else
{
lean_dec(v___x_1956_);
goto v___jp_1935_;
}
v___jp_1935_:
{
lean_object* v___x_1936_; 
v___x_1936_ = l_IO_FS_writeFile(v_path_1934_, v_source_1909_);
lean_dec_ref(v_source_1909_);
if (lean_obj_tag(v___x_1936_) == 0)
{
lean_object* v___x_1938_; uint8_t v_isShared_1939_; uint8_t v_isSharedCheck_1946_; 
v_isSharedCheck_1946_ = !lean_is_exclusive(v___x_1936_);
if (v_isSharedCheck_1946_ == 0)
{
lean_object* v_unused_1947_; 
v_unused_1947_ = lean_ctor_get(v___x_1936_, 0);
lean_dec(v_unused_1947_);
v___x_1938_ = v___x_1936_;
v_isShared_1939_ = v_isSharedCheck_1946_;
goto v_resetjp_1937_;
}
else
{
lean_dec(v___x_1936_);
v___x_1938_ = lean_box(0);
v_isShared_1939_ = v_isSharedCheck_1946_;
goto v_resetjp_1937_;
}
v_resetjp_1937_:
{
lean_object* v___x_1940_; lean_object* v___x_1941_; lean_object* v___x_1942_; lean_object* v___x_1944_; 
v___x_1940_ = lean_unsigned_to_nat(1u);
v___x_1941_ = lean_mk_empty_array_with_capacity(v___x_1940_);
v___x_1942_ = lean_array_push(v___x_1941_, v_path_1934_);
if (v_isShared_1939_ == 0)
{
lean_ctor_set(v___x_1938_, 0, v___x_1942_);
v___x_1944_ = v___x_1938_;
goto v_reusejp_1943_;
}
else
{
lean_object* v_reuseFailAlloc_1945_; 
v_reuseFailAlloc_1945_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1945_, 0, v___x_1942_);
v___x_1944_ = v_reuseFailAlloc_1945_;
goto v_reusejp_1943_;
}
v_reusejp_1943_:
{
return v___x_1944_;
}
}
}
else
{
lean_object* v_a_1948_; lean_object* v___x_1950_; uint8_t v_isShared_1951_; uint8_t v_isSharedCheck_1955_; 
lean_dec_ref(v_path_1934_);
v_a_1948_ = lean_ctor_get(v___x_1936_, 0);
v_isSharedCheck_1955_ = !lean_is_exclusive(v___x_1936_);
if (v_isSharedCheck_1955_ == 0)
{
v___x_1950_ = v___x_1936_;
v_isShared_1951_ = v_isSharedCheck_1955_;
goto v_resetjp_1949_;
}
else
{
lean_inc(v_a_1948_);
lean_dec(v___x_1936_);
v___x_1950_ = lean_box(0);
v_isShared_1951_ = v_isSharedCheck_1955_;
goto v_resetjp_1949_;
}
v_resetjp_1949_:
{
lean_object* v___x_1953_; 
if (v_isShared_1951_ == 0)
{
v___x_1953_ = v___x_1950_;
goto v_reusejp_1952_;
}
else
{
lean_object* v_reuseFailAlloc_1954_; 
v_reuseFailAlloc_1954_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1954_, 0, v_a_1948_);
v___x_1953_ = v_reuseFailAlloc_1954_;
goto v_reusejp_1952_;
}
v_reusejp_1952_:
{
return v___x_1953_;
}
}
}
}
}
else
{
lean_object* v_module_1967_; lean_object* v_path_1968_; lean_object* v___x_1970_; uint8_t v_isShared_1971_; uint8_t v_isSharedCheck_1985_; 
lean_dec_ref(v_source_1909_);
v_module_1967_ = lean_ctor_get(v_job_1908_, 0);
lean_inc(v_module_1967_);
lean_dec_ref(v_job_1908_);
v_path_1968_ = lean_ctor_get(v_val_1930_, 0);
v_isSharedCheck_1985_ = !lean_is_exclusive(v_val_1930_);
if (v_isSharedCheck_1985_ == 0)
{
v___x_1970_ = v_val_1930_;
v_isShared_1971_ = v_isSharedCheck_1985_;
goto v_resetjp_1969_;
}
else
{
lean_inc(v_path_1968_);
lean_dec(v_val_1930_);
v___x_1970_ = lean_box(0);
v_isShared_1971_ = v_isSharedCheck_1985_;
goto v_resetjp_1969_;
}
v_resetjp_1969_:
{
uint8_t v___x_1972_; lean_object* v___x_1973_; lean_object* v___x_1974_; lean_object* v___x_1975_; lean_object* v___x_1976_; lean_object* v___x_1977_; lean_object* v___x_1978_; lean_object* v___x_1980_; 
v___x_1972_ = 1;
v___x_1973_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_1967_, v___x_1972_);
v___x_1974_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_readJobs_spec__0___redArg___closed__1));
v___x_1975_ = lean_string_append(v___x_1973_, v___x_1974_);
v___x_1976_ = lean_string_append(v___x_1975_, v_path_1968_);
lean_dec_ref(v_path_1968_);
v___x_1977_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Common_write___closed__0));
v___x_1978_ = lean_string_append(v___x_1976_, v___x_1977_);
if (v_isShared_1971_ == 0)
{
lean_ctor_set_tag(v___x_1970_, 18);
lean_ctor_set(v___x_1970_, 0, v___x_1978_);
v___x_1980_ = v___x_1970_;
goto v_reusejp_1979_;
}
else
{
lean_object* v_reuseFailAlloc_1984_; 
v_reuseFailAlloc_1984_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1984_, 0, v___x_1978_);
v___x_1980_ = v_reuseFailAlloc_1984_;
goto v_reusejp_1979_;
}
v_reusejp_1979_:
{
lean_object* v___x_1982_; 
if (v_isShared_1933_ == 0)
{
lean_ctor_set(v___x_1932_, 0, v___x_1980_);
v___x_1982_ = v___x_1932_;
goto v_reusejp_1981_;
}
else
{
lean_object* v_reuseFailAlloc_1983_; 
v_reuseFailAlloc_1983_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1983_, 0, v___x_1980_);
v___x_1982_ = v_reuseFailAlloc_1983_;
goto v_reusejp_1981_;
}
v_reusejp_1981_:
{
return v___x_1982_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Common_write___boxed(lean_object* v_job_1987_, lean_object* v_source_1988_, lean_object* v_a_1989_){
_start:
{
lean_object* v_res_1990_; 
v_res_1990_ = lp_leanfran_x2dcpp_Leanfran_Module_Common_write(v_job_1987_, v_source_1988_);
return v_res_1990_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Data_Json(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Job(uint8_t builtin) {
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
