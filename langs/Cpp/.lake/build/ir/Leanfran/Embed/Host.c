// Lean compiler output
// Module: Leanfran.Embed.Host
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
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_Json_getObjVal_x3f(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonSourceError_fromJson(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonOrigin_fromJson(lean_object*);
lean_object* l_Lean_Json_getArr_x3f(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4_spec__5(lean_object*, lean_object*);
lean_object* l_Lean_Json_getBool_x3f(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_withOptional(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonOrigin_toJson(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonTranslateBlock_toJson(lean_object*);
lean_object* l_Lean_Json_setObjVal_x21(lean_object*, lean_object*, lean_object*);
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
extern lean_object* l_Lean_versionString;
lean_object* lean_io_process_spawn(lean_object*);
lean_object* lean_io_process_child_take_stdin(lean_object*, lean_object*);
lean_object* l_IO_FS_Handle_readToEnd(lean_object*);
lean_object* lean_io_as_task(lean_object*, lean_object*);
lean_object* lean_task_get_own(lean_object*);
lean_object* l_IO_ofExcept___at___00IO_Process_output_spec__0___redArg(lean_object*);
lean_object* lean_io_process_child_wait(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__1(lean_object*, lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lean_io_prim_handle_put_str(lean_object*, lean_object*);
lean_object* lean_io_prim_handle_flush(lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
uint8_t l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonSourceError_toJson(lean_object*);
lean_object* l_instToStringString___lam__0___boxed(lean_object*);
lean_object* l_IO_FS_Handle_readToEnd___boxed(lean_object*, lean_object*);
lean_object* l_EIO_toBaseIO___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_IO_ofExcept___redArg(lean_object*, lean_object*);
lean_object* l_IO_eprint___redArg(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = ", but this compiler is "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 56, .m_capacity = 56, .m_length = 55, .m_data = "; install the package of this compiler's release with `"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "`"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 36, .m_capacity = 36, .m_length = 35, .m_data = " of an earlier release is installed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " is installed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LEANFRAN_CLI"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "LEANFRAN_VERSION"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "LEANFRAN_GENERATOR_VERSION"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "LEANFRAN_LEAN_VERSION"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "LEANFRAN_AUTO_SYNC"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "0"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "PYTHONDONTWRITEBYTECODE"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "1"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__11_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__12_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__10_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__12_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__13_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 44, .m_capacity = 44, .m_length = 43, .m_data = " printed output that leanfran cannot read: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " exited with "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lean_io_error_to_string, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__2_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_instToStringString___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(2, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "could not start "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "format"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "root"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "config"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "require"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "id"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "labels"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "hash"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "origin"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "data"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "path"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "text"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "block"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "expected [offset, line, column]"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "dir"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "file"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 39, .m_capacity = 39, .m_length = 38, .m_data = "expected {\"dir\": ...} or {\"file\": ...}"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "prelude"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "postlude"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "map"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "uses"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "job"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "output"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "needs_models"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "functions"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "theorems"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__10_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "expected format 1"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "scope"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "inputs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "blocks"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "workspace"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "files"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "stray"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "functions_error"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "proof_inputs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__9_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "scan"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Host_translate_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "parts"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "tail"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "label"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "spec"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "extern"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "model"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "dependencies"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "csimp"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "error"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "modules"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "aggregates"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "blocked"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "translate"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch(lean_object* v_package_8_, lean_object* v_version_9_, lean_object* v_install_10_, lean_object* v_found_11_){
_start:
{
lean_object* v___y_13_; 
if (lean_obj_tag(v_found_11_) == 0)
{
lean_object* v___x_24_; lean_object* v___x_25_; 
v___x_24_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__4));
v___x_25_ = lean_string_append(v_package_8_, v___x_24_);
v___y_13_ = v___x_25_;
goto v___jp_12_;
}
else
{
lean_object* v_val_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; 
v_val_26_ = lean_ctor_get(v_found_11_, 0);
v___x_27_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5));
v___x_28_ = lean_string_append(v_package_8_, v___x_27_);
v___x_29_ = lean_string_append(v___x_28_, v_val_26_);
v___x_30_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__6));
v___x_31_ = lean_string_append(v___x_29_, v___x_30_);
v___y_13_ = v___x_31_;
goto v___jp_12_;
}
v___jp_12_:
{
lean_object* v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; lean_object* v___x_20_; lean_object* v___x_21_; lean_object* v___x_22_; lean_object* v___x_23_; 
v___x_14_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__0));
v___x_15_ = lean_string_append(v___y_13_, v___x_14_);
v___x_16_ = lean_string_append(v___x_15_, v_version_9_);
v___x_17_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__1));
v___x_18_ = lean_string_append(v___x_16_, v___x_17_);
v___x_19_ = lean_string_append(v___x_18_, v_install_10_);
v___x_20_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__2));
v___x_21_ = lean_string_append(v___x_19_, v___x_20_);
v___x_22_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___x_23_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_21_, v___x_22_);
return v___x_23_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___boxed(lean_object* v_package_32_, lean_object* v_version_33_, lean_object* v_install_34_, lean_object* v_found_35_){
_start:
{
lean_object* v_res_36_; 
v_res_36_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch(v_package_32_, v_version_33_, v_install_34_, v_found_35_);
lean_dec(v_found_35_);
lean_dec_ref(v_install_34_);
lean_dec_ref(v_version_33_);
return v_res_36_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4(void){
_start:
{
lean_object* v___x_41_; lean_object* v___x_42_; 
v___x_41_ = l_Lean_versionString;
v___x_42_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_42_, 0, v___x_41_);
return v___x_42_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5(void){
_start:
{
lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; 
v___x_43_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__4);
v___x_44_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__3));
v___x_45_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_45_, 0, v___x_44_);
lean_ctor_set(v___x_45_, 1, v___x_43_);
return v___x_45_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(lean_object* v_ctx_60_, lean_object* v_version_61_, lean_object* v_generatorVersion_62_){
_start:
{
lean_object* v_app_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; lean_object* v___x_78_; lean_object* v___x_79_; lean_object* v___x_80_; lean_object* v___x_81_; lean_object* v___x_82_; lean_object* v___x_83_; 
v_app_63_ = lean_ctor_get(v_ctx_60_, 5);
v___x_64_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__0));
lean_inc_ref(v_app_63_);
v___x_65_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_65_, 0, v_app_63_);
v___x_66_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_66_, 0, v___x_64_);
lean_ctor_set(v___x_66_, 1, v___x_65_);
v___x_67_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__1));
v___x_68_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_68_, 0, v_version_61_);
v___x_69_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_69_, 0, v___x_67_);
lean_ctor_set(v___x_69_, 1, v___x_68_);
v___x_70_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__2));
v___x_71_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_71_, 0, v_generatorVersion_62_);
v___x_72_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_72_, 0, v___x_70_);
lean_ctor_set(v___x_72_, 1, v___x_71_);
v___x_73_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__5);
v___x_74_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__9));
v___x_75_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___closed__13));
v___x_76_ = lean_unsigned_to_nat(6u);
v___x_77_ = lean_mk_empty_array_with_capacity(v___x_76_);
v___x_78_ = lean_array_push(v___x_77_, v___x_66_);
v___x_79_ = lean_array_push(v___x_78_, v___x_69_);
v___x_80_ = lean_array_push(v___x_79_, v___x_72_);
v___x_81_ = lean_array_push(v___x_80_, v___x_73_);
v___x_82_ = lean_array_push(v___x_81_, v___x_74_);
v___x_83_ = lean_array_push(v___x_82_, v___x_75_);
return v___x_83_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment___boxed(lean_object* v_ctx_84_, lean_object* v_version_85_, lean_object* v_generatorVersion_86_){
_start:
{
lean_object* v_res_87_; 
v_res_87_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(v_ctx_84_, v_version_85_, v_generatorVersion_86_);
lean_dec_ref(v_ctx_84_);
return v_res_87_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg(lean_object* v_inst_99_, lean_object* v_launch_100_, lean_object* v_version_101_, lean_object* v_generatorVersion_102_, lean_object* v_ctx_103_, lean_object* v_command_104_, lean_object* v_input_105_){
_start:
{
lean_object* v___y_108_; lean_object* v___y_109_; lean_object* v_a_110_; lean_object* v___y_118_; lean_object* v___y_119_; uint32_t v___y_120_; uint32_t v___y_125_; uint8_t v___y_126_; lean_object* v___y_127_; lean_object* v___y_128_; uint32_t v___y_131_; uint8_t v___y_132_; lean_object* v___y_133_; lean_object* v___y_134_; uint32_t v___y_141_; uint8_t v___y_142_; lean_object* v___y_143_; lean_object* v___y_144_; lean_object* v___y_155_; lean_object* v___x_158_; lean_object* v___f_159_; lean_object* v___x_160_; 
v___x_158_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__2));
v___f_159_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__3));
lean_inc_ref(v_ctx_103_);
v___x_160_ = lean_apply_2(v_launch_100_, v_ctx_103_, lean_box(0));
if (lean_obj_tag(v___x_160_) == 0)
{
lean_object* v_a_161_; lean_object* v___x_163_; uint8_t v_isShared_164_; uint8_t v_isSharedCheck_301_; 
v_a_161_ = lean_ctor_get(v___x_160_, 0);
v_isSharedCheck_301_ = !lean_is_exclusive(v___x_160_);
if (v_isSharedCheck_301_ == 0)
{
v___x_163_ = v___x_160_;
v_isShared_164_ = v_isSharedCheck_301_;
goto v_resetjp_162_;
}
else
{
lean_inc(v_a_161_);
lean_dec(v___x_160_);
v___x_163_ = lean_box(0);
v_isShared_164_ = v_isSharedCheck_301_;
goto v_resetjp_162_;
}
v_resetjp_162_:
{
if (lean_obj_tag(v_a_161_) == 0)
{
lean_object* v_a_165_; lean_object* v___x_167_; uint8_t v_isShared_168_; uint8_t v_isSharedCheck_175_; 
lean_dec(v_input_105_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_ctx_103_);
lean_dec_ref(v_generatorVersion_102_);
lean_dec_ref(v_version_101_);
lean_dec_ref(v_inst_99_);
v_a_165_ = lean_ctor_get(v_a_161_, 0);
v_isSharedCheck_175_ = !lean_is_exclusive(v_a_161_);
if (v_isSharedCheck_175_ == 0)
{
v___x_167_ = v_a_161_;
v_isShared_168_ = v_isSharedCheck_175_;
goto v_resetjp_166_;
}
else
{
lean_inc(v_a_165_);
lean_dec(v_a_161_);
v___x_167_ = lean_box(0);
v_isShared_168_ = v_isSharedCheck_175_;
goto v_resetjp_166_;
}
v_resetjp_166_:
{
lean_object* v___x_170_; 
if (v_isShared_168_ == 0)
{
v___x_170_ = v___x_167_;
goto v_reusejp_169_;
}
else
{
lean_object* v_reuseFailAlloc_174_; 
v_reuseFailAlloc_174_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_174_, 0, v_a_165_);
v___x_170_ = v_reuseFailAlloc_174_;
goto v_reusejp_169_;
}
v_reusejp_169_:
{
lean_object* v___x_172_; 
if (v_isShared_164_ == 0)
{
lean_ctor_set(v___x_163_, 0, v___x_170_);
v___x_172_ = v___x_163_;
goto v_reusejp_171_;
}
else
{
lean_object* v_reuseFailAlloc_173_; 
v_reuseFailAlloc_173_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_173_, 0, v___x_170_);
v___x_172_ = v_reuseFailAlloc_173_;
goto v_reusejp_171_;
}
v_reusejp_171_:
{
return v___x_172_;
}
}
}
}
else
{
lean_object* v_a_176_; lean_object* v___x_178_; uint8_t v_isShared_179_; uint8_t v_isSharedCheck_300_; 
lean_del_object(v___x_163_);
v_a_176_ = lean_ctor_get(v_a_161_, 0);
v_isSharedCheck_300_ = !lean_is_exclusive(v_a_161_);
if (v_isSharedCheck_300_ == 0)
{
v___x_178_ = v_a_161_;
v_isShared_179_ = v_isSharedCheck_300_;
goto v_resetjp_177_;
}
else
{
lean_inc(v_a_176_);
lean_dec(v_a_161_);
v___x_178_ = lean_box(0);
v_isShared_179_ = v_isSharedCheck_300_;
goto v_resetjp_177_;
}
v_resetjp_177_:
{
lean_object* v_fst_180_; lean_object* v_snd_181_; lean_object* v___x_182_; lean_object* v_root_183_; lean_object* v___x_184_; lean_object* v___x_185_; lean_object* v___x_186_; uint8_t v___x_187_; uint8_t v___x_188_; lean_object* v___x_189_; lean_object* v___x_190_; 
v_fst_180_ = lean_ctor_get(v_a_176_, 0);
lean_inc_n(v_fst_180_, 2);
v_snd_181_ = lean_ctor_get(v_a_176_, 1);
lean_inc(v_snd_181_);
lean_dec(v_a_176_);
v___x_182_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4));
v_root_183_ = lean_ctor_get(v_ctx_103_, 1);
lean_inc_ref(v_command_104_);
v___x_184_ = lean_array_push(v_snd_181_, v_command_104_);
lean_inc_ref(v_root_183_);
v___x_185_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_185_, 0, v_root_183_);
v___x_186_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(v_ctx_103_, v_version_101_, v_generatorVersion_102_);
lean_dec_ref(v_ctx_103_);
v___x_187_ = 1;
v___x_188_ = 0;
v___x_189_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_189_, 0, v___x_182_);
lean_ctor_set(v___x_189_, 1, v_fst_180_);
lean_ctor_set(v___x_189_, 2, v___x_184_);
lean_ctor_set(v___x_189_, 3, v___x_185_);
lean_ctor_set(v___x_189_, 4, v___x_186_);
lean_ctor_set_uint8(v___x_189_, sizeof(void*)*5, v___x_187_);
lean_ctor_set_uint8(v___x_189_, sizeof(void*)*5 + 1, v___x_188_);
v___x_190_ = lean_io_process_spawn(v___x_189_);
if (lean_obj_tag(v___x_190_) == 0)
{
lean_object* v_a_191_; lean_object* v___x_192_; 
lean_del_object(v___x_178_);
v_a_191_ = lean_ctor_get(v___x_190_, 0);
lean_inc(v_a_191_);
lean_dec_ref_known(v___x_190_, 1);
v___x_192_ = lean_io_process_child_take_stdin(v___x_182_, v_a_191_);
if (lean_obj_tag(v___x_192_) == 0)
{
lean_object* v_a_193_; lean_object* v_fst_194_; lean_object* v_snd_195_; lean_object* v___y_269_; lean_object* v___x_270_; lean_object* v___x_271_; 
v_a_193_ = lean_ctor_get(v___x_192_, 0);
lean_inc(v_a_193_);
lean_dec_ref_known(v___x_192_, 1);
v_fst_194_ = lean_ctor_get(v_a_193_, 0);
lean_inc(v_fst_194_);
v_snd_195_ = lean_ctor_get(v_a_193_, 1);
lean_inc(v_snd_195_);
lean_dec(v_a_193_);
v___x_270_ = l_Lean_Json_compress(v_input_105_);
v___x_271_ = lean_io_prim_handle_put_str(v_fst_194_, v___x_270_);
lean_dec_ref(v___x_270_);
if (lean_obj_tag(v___x_271_) == 0)
{
lean_object* v___x_272_; 
lean_dec_ref_known(v___x_271_, 1);
v___x_272_ = lean_io_prim_handle_flush(v_fst_194_);
lean_dec(v_fst_194_);
v___y_269_ = v___x_272_;
goto v___jp_268_;
}
else
{
lean_dec(v_fst_194_);
v___y_269_ = v___x_271_;
goto v___jp_268_;
}
v___jp_196_:
{
lean_object* v_stdout_197_; lean_object* v_stderr_198_; lean_object* v___x_199_; lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_203_; 
v_stdout_197_ = lean_ctor_get(v_snd_195_, 1);
v_stderr_198_ = lean_ctor_get(v_snd_195_, 2);
lean_inc(v_stdout_197_);
v___x_199_ = lean_alloc_closure((void*)(l_IO_FS_Handle_readToEnd___boxed), 2, 1);
lean_closure_set(v___x_199_, 0, v_stdout_197_);
v___x_200_ = lean_unsigned_to_nat(9u);
v___x_201_ = lean_alloc_closure((void*)(l_EIO_toBaseIO___boxed), 4, 3);
lean_closure_set(v___x_201_, 0, lean_box(0));
lean_closure_set(v___x_201_, 1, lean_box(0));
lean_closure_set(v___x_201_, 2, v___x_199_);
v___x_202_ = lean_io_as_task(v___x_201_, v___x_200_);
v___x_203_ = l_IO_FS_Handle_readToEnd(v_stderr_198_);
if (lean_obj_tag(v___x_203_) == 0)
{
lean_object* v_a_204_; lean_object* v___x_205_; lean_object* v___x_206_; 
v_a_204_ = lean_ctor_get(v___x_203_, 0);
lean_inc(v_a_204_);
lean_dec_ref_known(v___x_203_, 1);
v___x_205_ = lean_task_get_own(v___x_202_);
v___x_206_ = l_IO_ofExcept___redArg(v___x_158_, v___x_205_);
if (lean_obj_tag(v___x_206_) == 0)
{
lean_object* v_a_207_; lean_object* v___x_208_; lean_object* v___x_209_; 
v_a_207_ = lean_ctor_get(v___x_206_, 0);
lean_inc(v_a_207_);
lean_dec_ref_known(v___x_206_, 1);
v___x_208_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5));
v___x_209_ = lean_io_process_child_wait(v___x_208_, v_snd_195_);
lean_dec(v_snd_195_);
if (lean_obj_tag(v___x_209_) == 0)
{
lean_object* v_a_210_; lean_object* v___x_211_; lean_object* v___x_212_; lean_object* v___x_213_; uint32_t v___x_214_; uint32_t v___x_215_; uint8_t v___x_216_; 
v_a_210_ = lean_ctor_get(v___x_209_, 0);
lean_inc(v_a_210_);
lean_dec_ref_known(v___x_209_, 1);
v___x_211_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5));
v___x_212_ = lean_string_append(v_fst_180_, v___x_211_);
v___x_213_ = lean_string_append(v___x_212_, v_command_104_);
lean_dec_ref(v_command_104_);
v___x_214_ = 0;
v___x_215_ = lean_unbox_uint32(v_a_210_);
v___x_216_ = lean_uint32_dec_eq(v___x_215_, v___x_214_);
if (v___x_216_ == 0)
{
uint32_t v___x_217_; uint32_t v___x_218_; uint8_t v___x_219_; 
lean_dec(v_a_207_);
lean_dec_ref(v_inst_99_);
v___x_217_ = 254;
v___x_218_ = lean_unbox_uint32(v_a_210_);
v___x_219_ = lean_uint32_dec_eq(v___x_218_, v___x_217_);
if (v___x_219_ == 0)
{
uint32_t v___x_220_; uint32_t v___x_221_; uint8_t v___x_222_; 
v___x_220_ = 255;
v___x_221_ = lean_unbox_uint32(v_a_210_);
v___x_222_ = lean_uint32_dec_eq(v___x_221_, v___x_220_);
if (v___x_222_ == 0)
{
uint32_t v___x_223_; 
v___x_223_ = lean_unbox_uint32(v_a_210_);
lean_dec(v_a_210_);
v___y_131_ = v___x_223_;
v___y_132_ = v___x_219_;
v___y_133_ = v___x_213_;
v___y_134_ = v_a_204_;
goto v___jp_130_;
}
else
{
uint32_t v___x_224_; 
v___x_224_ = lean_unbox_uint32(v_a_210_);
lean_dec(v_a_210_);
v___y_141_ = v___x_224_;
v___y_142_ = v___x_219_;
v___y_143_ = v___x_213_;
v___y_144_ = v_a_204_;
goto v___jp_140_;
}
}
else
{
uint32_t v___x_225_; 
v___x_225_ = lean_unbox_uint32(v_a_210_);
lean_dec(v_a_210_);
v___y_141_ = v___x_225_;
v___y_142_ = v___x_219_;
v___y_143_ = v___x_213_;
v___y_144_ = v_a_204_;
goto v___jp_140_;
}
}
else
{
lean_object* v___x_226_; 
lean_dec(v_a_210_);
v___x_226_ = l_Lean_Json_parse(v_a_207_);
if (lean_obj_tag(v___x_226_) == 0)
{
lean_object* v_a_227_; 
lean_dec_ref(v_inst_99_);
v_a_227_ = lean_ctor_get(v___x_226_, 0);
lean_inc(v_a_227_);
lean_dec_ref_known(v___x_226_, 1);
v___y_108_ = v___x_213_;
v___y_109_ = v_a_204_;
v_a_110_ = v_a_227_;
goto v___jp_107_;
}
else
{
lean_object* v_a_228_; lean_object* v___x_229_; 
v_a_228_ = lean_ctor_get(v___x_226_, 0);
lean_inc(v_a_228_);
lean_dec_ref_known(v___x_226_, 1);
v___x_229_ = lean_apply_1(v_inst_99_, v_a_228_);
if (lean_obj_tag(v___x_229_) == 0)
{
lean_object* v_a_230_; 
v_a_230_ = lean_ctor_get(v___x_229_, 0);
lean_inc(v_a_230_);
lean_dec_ref_known(v___x_229_, 1);
v___y_108_ = v___x_213_;
v___y_109_ = v_a_204_;
v_a_110_ = v_a_230_;
goto v___jp_107_;
}
else
{
lean_object* v_a_231_; lean_object* v___x_232_; lean_object* v___x_233_; uint8_t v___x_234_; 
lean_dec_ref(v___x_213_);
v_a_231_ = lean_ctor_get(v___x_229_, 0);
lean_inc(v_a_231_);
lean_dec_ref_known(v___x_229_, 1);
v___x_232_ = lean_string_utf8_byte_size(v_a_204_);
v___x_233_ = lean_unsigned_to_nat(0u);
v___x_234_ = lean_nat_dec_eq(v___x_232_, v___x_233_);
if (v___x_234_ == 0)
{
lean_object* v___x_235_; 
v___x_235_ = l_IO_eprint___redArg(v___f_159_, v_a_204_);
if (lean_obj_tag(v___x_235_) == 0)
{
lean_dec_ref_known(v___x_235_, 1);
v___y_155_ = v_a_231_;
goto v___jp_154_;
}
else
{
lean_object* v_a_236_; lean_object* v___x_238_; uint8_t v_isShared_239_; uint8_t v_isSharedCheck_243_; 
lean_dec(v_a_231_);
v_a_236_ = lean_ctor_get(v___x_235_, 0);
v_isSharedCheck_243_ = !lean_is_exclusive(v___x_235_);
if (v_isSharedCheck_243_ == 0)
{
v___x_238_ = v___x_235_;
v_isShared_239_ = v_isSharedCheck_243_;
goto v_resetjp_237_;
}
else
{
lean_inc(v_a_236_);
lean_dec(v___x_235_);
v___x_238_ = lean_box(0);
v_isShared_239_ = v_isSharedCheck_243_;
goto v_resetjp_237_;
}
v_resetjp_237_:
{
lean_object* v___x_241_; 
if (v_isShared_239_ == 0)
{
v___x_241_ = v___x_238_;
goto v_reusejp_240_;
}
else
{
lean_object* v_reuseFailAlloc_242_; 
v_reuseFailAlloc_242_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_242_, 0, v_a_236_);
v___x_241_ = v_reuseFailAlloc_242_;
goto v_reusejp_240_;
}
v_reusejp_240_:
{
return v___x_241_;
}
}
}
}
else
{
lean_dec(v_a_204_);
v___y_155_ = v_a_231_;
goto v___jp_154_;
}
}
}
}
}
else
{
lean_object* v_a_244_; lean_object* v___x_246_; uint8_t v_isShared_247_; uint8_t v_isSharedCheck_251_; 
lean_dec(v_a_207_);
lean_dec(v_a_204_);
lean_dec(v_fst_180_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_inst_99_);
v_a_244_ = lean_ctor_get(v___x_209_, 0);
v_isSharedCheck_251_ = !lean_is_exclusive(v___x_209_);
if (v_isSharedCheck_251_ == 0)
{
v___x_246_ = v___x_209_;
v_isShared_247_ = v_isSharedCheck_251_;
goto v_resetjp_245_;
}
else
{
lean_inc(v_a_244_);
lean_dec(v___x_209_);
v___x_246_ = lean_box(0);
v_isShared_247_ = v_isSharedCheck_251_;
goto v_resetjp_245_;
}
v_resetjp_245_:
{
lean_object* v___x_249_; 
if (v_isShared_247_ == 0)
{
v___x_249_ = v___x_246_;
goto v_reusejp_248_;
}
else
{
lean_object* v_reuseFailAlloc_250_; 
v_reuseFailAlloc_250_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_250_, 0, v_a_244_);
v___x_249_ = v_reuseFailAlloc_250_;
goto v_reusejp_248_;
}
v_reusejp_248_:
{
return v___x_249_;
}
}
}
}
else
{
lean_object* v_a_252_; lean_object* v___x_254_; uint8_t v_isShared_255_; uint8_t v_isSharedCheck_259_; 
lean_dec(v_a_204_);
lean_dec(v_snd_195_);
lean_dec(v_fst_180_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_inst_99_);
v_a_252_ = lean_ctor_get(v___x_206_, 0);
v_isSharedCheck_259_ = !lean_is_exclusive(v___x_206_);
if (v_isSharedCheck_259_ == 0)
{
v___x_254_ = v___x_206_;
v_isShared_255_ = v_isSharedCheck_259_;
goto v_resetjp_253_;
}
else
{
lean_inc(v_a_252_);
lean_dec(v___x_206_);
v___x_254_ = lean_box(0);
v_isShared_255_ = v_isSharedCheck_259_;
goto v_resetjp_253_;
}
v_resetjp_253_:
{
lean_object* v___x_257_; 
if (v_isShared_255_ == 0)
{
v___x_257_ = v___x_254_;
goto v_reusejp_256_;
}
else
{
lean_object* v_reuseFailAlloc_258_; 
v_reuseFailAlloc_258_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_258_, 0, v_a_252_);
v___x_257_ = v_reuseFailAlloc_258_;
goto v_reusejp_256_;
}
v_reusejp_256_:
{
return v___x_257_;
}
}
}
}
else
{
lean_object* v_a_260_; lean_object* v___x_262_; uint8_t v_isShared_263_; uint8_t v_isSharedCheck_267_; 
lean_dec_ref(v___x_202_);
lean_dec(v_snd_195_);
lean_dec(v_fst_180_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_inst_99_);
v_a_260_ = lean_ctor_get(v___x_203_, 0);
v_isSharedCheck_267_ = !lean_is_exclusive(v___x_203_);
if (v_isSharedCheck_267_ == 0)
{
v___x_262_ = v___x_203_;
v_isShared_263_ = v_isSharedCheck_267_;
goto v_resetjp_261_;
}
else
{
lean_inc(v_a_260_);
lean_dec(v___x_203_);
v___x_262_ = lean_box(0);
v_isShared_263_ = v_isSharedCheck_267_;
goto v_resetjp_261_;
}
v_resetjp_261_:
{
lean_object* v___x_265_; 
if (v_isShared_263_ == 0)
{
v___x_265_ = v___x_262_;
goto v_reusejp_264_;
}
else
{
lean_object* v_reuseFailAlloc_266_; 
v_reuseFailAlloc_266_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_266_, 0, v_a_260_);
v___x_265_ = v_reuseFailAlloc_266_;
goto v_reusejp_264_;
}
v_reusejp_264_:
{
return v___x_265_;
}
}
}
}
v___jp_268_:
{
lean_dec_ref(v___y_269_);
goto v___jp_196_;
}
}
else
{
lean_object* v_a_273_; lean_object* v___x_275_; uint8_t v_isShared_276_; uint8_t v_isSharedCheck_280_; 
lean_dec(v_fst_180_);
lean_dec(v_input_105_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_inst_99_);
v_a_273_ = lean_ctor_get(v___x_192_, 0);
v_isSharedCheck_280_ = !lean_is_exclusive(v___x_192_);
if (v_isSharedCheck_280_ == 0)
{
v___x_275_ = v___x_192_;
v_isShared_276_ = v_isSharedCheck_280_;
goto v_resetjp_274_;
}
else
{
lean_inc(v_a_273_);
lean_dec(v___x_192_);
v___x_275_ = lean_box(0);
v_isShared_276_ = v_isSharedCheck_280_;
goto v_resetjp_274_;
}
v_resetjp_274_:
{
lean_object* v___x_278_; 
if (v_isShared_276_ == 0)
{
v___x_278_ = v___x_275_;
goto v_reusejp_277_;
}
else
{
lean_object* v_reuseFailAlloc_279_; 
v_reuseFailAlloc_279_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_279_, 0, v_a_273_);
v___x_278_ = v_reuseFailAlloc_279_;
goto v_reusejp_277_;
}
v_reusejp_277_:
{
return v___x_278_;
}
}
}
}
else
{
lean_object* v_a_281_; lean_object* v___x_283_; uint8_t v_isShared_284_; uint8_t v_isSharedCheck_299_; 
lean_dec(v_input_105_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_inst_99_);
v_a_281_ = lean_ctor_get(v___x_190_, 0);
v_isSharedCheck_299_ = !lean_is_exclusive(v___x_190_);
if (v_isSharedCheck_299_ == 0)
{
v___x_283_ = v___x_190_;
v_isShared_284_ = v_isSharedCheck_299_;
goto v_resetjp_282_;
}
else
{
lean_inc(v_a_281_);
lean_dec(v___x_190_);
v___x_283_ = lean_box(0);
v_isShared_284_ = v_isSharedCheck_299_;
goto v_resetjp_282_;
}
v_resetjp_282_:
{
lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v___x_289_; lean_object* v___x_290_; lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_294_; 
v___x_285_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6));
v___x_286_ = lean_string_append(v___x_285_, v_fst_180_);
lean_dec(v_fst_180_);
v___x_287_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7));
v___x_288_ = lean_string_append(v___x_286_, v___x_287_);
v___x_289_ = lean_io_error_to_string(v_a_281_);
v___x_290_ = lean_string_append(v___x_288_, v___x_289_);
lean_dec_ref(v___x_289_);
v___x_291_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___x_292_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_290_, v___x_291_);
if (v_isShared_179_ == 0)
{
lean_ctor_set_tag(v___x_178_, 0);
lean_ctor_set(v___x_178_, 0, v___x_292_);
v___x_294_ = v___x_178_;
goto v_reusejp_293_;
}
else
{
lean_object* v_reuseFailAlloc_298_; 
v_reuseFailAlloc_298_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_298_, 0, v___x_292_);
v___x_294_ = v_reuseFailAlloc_298_;
goto v_reusejp_293_;
}
v_reusejp_293_:
{
lean_object* v___x_296_; 
if (v_isShared_284_ == 0)
{
lean_ctor_set_tag(v___x_283_, 0);
lean_ctor_set(v___x_283_, 0, v___x_294_);
v___x_296_ = v___x_283_;
goto v_reusejp_295_;
}
else
{
lean_object* v_reuseFailAlloc_297_; 
v_reuseFailAlloc_297_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_297_, 0, v___x_294_);
v___x_296_ = v_reuseFailAlloc_297_;
goto v_reusejp_295_;
}
v_reusejp_295_:
{
return v___x_296_;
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
lean_object* v_a_302_; lean_object* v___x_304_; uint8_t v_isShared_305_; uint8_t v_isSharedCheck_309_; 
lean_dec(v_input_105_);
lean_dec_ref(v_command_104_);
lean_dec_ref(v_ctx_103_);
lean_dec_ref(v_generatorVersion_102_);
lean_dec_ref(v_version_101_);
lean_dec_ref(v_inst_99_);
v_a_302_ = lean_ctor_get(v___x_160_, 0);
v_isSharedCheck_309_ = !lean_is_exclusive(v___x_160_);
if (v_isSharedCheck_309_ == 0)
{
v___x_304_ = v___x_160_;
v_isShared_305_ = v_isSharedCheck_309_;
goto v_resetjp_303_;
}
else
{
lean_inc(v_a_302_);
lean_dec(v___x_160_);
v___x_304_ = lean_box(0);
v_isShared_305_ = v_isSharedCheck_309_;
goto v_resetjp_303_;
}
v_resetjp_303_:
{
lean_object* v___x_307_; 
if (v_isShared_305_ == 0)
{
v___x_307_ = v___x_304_;
goto v_reusejp_306_;
}
else
{
lean_object* v_reuseFailAlloc_308_; 
v_reuseFailAlloc_308_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_308_, 0, v_a_302_);
v___x_307_ = v_reuseFailAlloc_308_;
goto v_reusejp_306_;
}
v_reusejp_306_:
{
return v___x_307_;
}
}
}
v___jp_107_:
{
lean_object* v___x_111_; lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; 
v___x_111_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0));
v___x_112_ = lean_string_append(v___y_108_, v___x_111_);
v___x_113_ = lean_string_append(v___x_112_, v_a_110_);
lean_dec_ref(v_a_110_);
v___x_114_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_113_, v___y_109_);
v___x_115_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_115_, 0, v___x_114_);
v___x_116_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_116_, 0, v___x_115_);
return v___x_116_;
}
v___jp_117_:
{
lean_object* v___x_121_; lean_object* v___x_122_; lean_object* v___x_123_; 
v___x_121_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_121_, 0, v___y_119_);
lean_ctor_set(v___x_121_, 1, v___y_118_);
lean_ctor_set_uint32(v___x_121_, sizeof(void*)*2, v___y_120_);
v___x_122_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_122_, 0, v___x_121_);
v___x_123_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_123_, 0, v___x_122_);
return v___x_123_;
}
v___jp_124_:
{
if (v___y_126_ == 0)
{
uint32_t v___x_129_; 
v___x_129_ = 255;
v___y_118_ = v___y_127_;
v___y_119_ = v___y_128_;
v___y_120_ = v___x_129_;
goto v___jp_117_;
}
else
{
v___y_118_ = v___y_127_;
v___y_119_ = v___y_128_;
v___y_120_ = v___y_125_;
goto v___jp_117_;
}
}
v___jp_130_:
{
lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; 
v___x_135_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1));
v___x_136_ = lean_string_append(v___y_133_, v___x_135_);
v___x_137_ = lean_uint32_to_nat(v___y_131_);
v___x_138_ = l_Nat_reprFast(v___x_137_);
v___x_139_ = lean_string_append(v___x_136_, v___x_138_);
lean_dec_ref(v___x_138_);
v___y_125_ = v___y_131_;
v___y_126_ = v___y_132_;
v___y_127_ = v___y_134_;
v___y_128_ = v___x_139_;
goto v___jp_124_;
}
v___jp_140_:
{
lean_object* v___x_145_; lean_object* v___x_146_; lean_object* v___x_147_; lean_object* v___x_148_; lean_object* v_startInclusive_149_; lean_object* v_endExclusive_150_; lean_object* v___x_151_; uint8_t v___x_152_; 
v___x_145_ = lean_unsigned_to_nat(0u);
v___x_146_ = lean_string_utf8_byte_size(v___y_144_);
lean_inc_ref(v___y_144_);
v___x_147_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_147_, 0, v___y_144_);
lean_ctor_set(v___x_147_, 1, v___x_145_);
lean_ctor_set(v___x_147_, 2, v___x_146_);
v___x_148_ = l_String_Slice_trimAscii(v___x_147_);
v_startInclusive_149_ = lean_ctor_get(v___x_148_, 1);
lean_inc(v_startInclusive_149_);
v_endExclusive_150_ = lean_ctor_get(v___x_148_, 2);
lean_inc(v_endExclusive_150_);
lean_dec_ref(v___x_148_);
v___x_151_ = lean_nat_sub(v_endExclusive_150_, v_startInclusive_149_);
lean_dec(v_startInclusive_149_);
lean_dec(v_endExclusive_150_);
v___x_152_ = lean_nat_dec_eq(v___x_151_, v___x_145_);
lean_dec(v___x_151_);
if (v___x_152_ == 0)
{
lean_object* v___x_153_; 
lean_dec_ref(v___y_143_);
v___x_153_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___y_125_ = v___y_141_;
v___y_126_ = v___y_142_;
v___y_127_ = v___y_144_;
v___y_128_ = v___x_153_;
goto v___jp_124_;
}
else
{
v___y_131_ = v___y_141_;
v___y_132_ = v___y_142_;
v___y_133_ = v___y_143_;
v___y_134_ = v___y_144_;
goto v___jp_130_;
}
}
v___jp_154_:
{
lean_object* v___x_156_; lean_object* v___x_157_; 
v___x_156_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_156_, 0, v___y_155_);
v___x_157_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_157_, 0, v___x_156_);
return v___x_157_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___boxed(lean_object* v_inst_310_, lean_object* v_launch_311_, lean_object* v_version_312_, lean_object* v_generatorVersion_313_, lean_object* v_ctx_314_, lean_object* v_command_315_, lean_object* v_input_316_, lean_object* v_a_317_){
_start:
{
lean_object* v_res_318_; 
v_res_318_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg(v_inst_310_, v_launch_311_, v_version_312_, v_generatorVersion_313_, v_ctx_314_, v_command_315_, v_input_316_);
return v_res_318_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call(lean_object* v_00_u03b1_319_, lean_object* v_inst_320_, lean_object* v_launch_321_, lean_object* v_version_322_, lean_object* v_generatorVersion_323_, lean_object* v_ctx_324_, lean_object* v_command_325_, lean_object* v_input_326_){
_start:
{
lean_object* v___x_328_; 
v___x_328_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg(v_inst_320_, v_launch_321_, v_version_322_, v_generatorVersion_323_, v_ctx_324_, v_command_325_, v_input_326_);
return v___x_328_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___boxed(lean_object* v_00_u03b1_329_, lean_object* v_inst_330_, lean_object* v_launch_331_, lean_object* v_version_332_, lean_object* v_generatorVersion_333_, lean_object* v_ctx_334_, lean_object* v_command_335_, lean_object* v_input_336_, lean_object* v_a_337_){
_start:
{
lean_object* v_res_338_; 
v_res_338_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call(v_00_u03b1_329_, v_inst_330_, v_launch_331_, v_version_332_, v_generatorVersion_333_, v_ctx_334_, v_command_335_, v_input_336_);
return v_res_338_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1(void){
_start:
{
lean_object* v___x_340_; lean_object* v___x_341_; 
v___x_340_ = lean_unsigned_to_nat(1u);
v___x_341_ = l_Lean_JsonNumber_fromNat(v___x_340_);
return v___x_341_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2(void){
_start:
{
lean_object* v___x_342_; lean_object* v___x_343_; 
v___x_342_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__1);
v___x_343_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_343_, 0, v___x_342_);
return v___x_343_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3(void){
_start:
{
lean_object* v___x_344_; lean_object* v___x_345_; lean_object* v___x_346_; 
v___x_344_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__2);
v___x_345_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0));
v___x_346_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_346_, 0, v___x_345_);
lean_ctor_set(v___x_346_, 1, v___x_344_);
return v___x_346_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput(lean_object* v_ctx_350_){
_start:
{
lean_object* v_settings_351_; lean_object* v_root_352_; lean_object* v_config_353_; lean_object* v_require_354_; lean_object* v___x_355_; lean_object* v___x_356_; lean_object* v___x_357_; lean_object* v___x_358_; lean_object* v___x_359_; lean_object* v___x_360_; lean_object* v___x_361_; lean_object* v___x_362_; lean_object* v___x_363_; lean_object* v___x_364_; lean_object* v___x_365_; lean_object* v___x_366_; lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; 
v_settings_351_ = lean_ctor_get(v_ctx_350_, 7);
lean_inc_ref(v_settings_351_);
v_root_352_ = lean_ctor_get(v_ctx_350_, 1);
lean_inc_ref(v_root_352_);
lean_dec_ref(v_ctx_350_);
v_config_353_ = lean_ctor_get(v_settings_351_, 0);
lean_inc(v_config_353_);
v_require_354_ = lean_ctor_get(v_settings_351_, 1);
lean_inc_ref(v_require_354_);
lean_dec_ref(v_settings_351_);
v___x_355_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3);
v___x_356_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__4));
v___x_357_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_357_, 0, v_root_352_);
v___x_358_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_358_, 0, v___x_356_);
lean_ctor_set(v___x_358_, 1, v___x_357_);
v___x_359_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__5));
v___x_360_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_360_, 0, v___x_359_);
lean_ctor_set(v___x_360_, 1, v_config_353_);
v___x_361_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6));
v___x_362_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v_require_354_);
v___x_363_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_363_, 0, v___x_361_);
lean_ctor_set(v___x_363_, 1, v___x_362_);
v___x_364_ = lean_box(0);
v___x_365_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_365_, 0, v___x_363_);
lean_ctor_set(v___x_365_, 1, v___x_364_);
v___x_366_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_366_, 0, v___x_360_);
lean_ctor_set(v___x_366_, 1, v___x_365_);
v___x_367_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_367_, 0, v___x_358_);
lean_ctor_set(v___x_367_, 1, v___x_366_);
v___x_368_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_368_, 0, v___x_355_);
lean_ctor_set(v___x_368_, 1, v___x_367_);
v___x_369_ = l_Lean_Json_mkObj(v___x_368_);
lean_dec_ref_known(v___x_368_, 2);
return v___x_369_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5(lean_object* v_j_372_, lean_object* v_key_373_){
_start:
{
lean_object* v___x_374_; 
v___x_374_ = l_Lean_Json_getObjVal_x3f(v_j_372_, v_key_373_);
if (lean_obj_tag(v___x_374_) == 0)
{
lean_object* v___x_375_; 
lean_dec_ref_known(v___x_374_, 1);
v___x_375_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___closed__0));
return v___x_375_;
}
else
{
lean_object* v_a_376_; lean_object* v___x_378_; uint8_t v_isShared_379_; uint8_t v_isSharedCheck_401_; 
v_a_376_ = lean_ctor_get(v___x_374_, 0);
v_isSharedCheck_401_ = !lean_is_exclusive(v___x_374_);
if (v_isSharedCheck_401_ == 0)
{
v___x_378_ = v___x_374_;
v_isShared_379_ = v_isSharedCheck_401_;
goto v_resetjp_377_;
}
else
{
lean_inc(v_a_376_);
lean_dec(v___x_374_);
v___x_378_ = lean_box(0);
v_isShared_379_ = v_isSharedCheck_401_;
goto v_resetjp_377_;
}
v_resetjp_377_:
{
if (lean_obj_tag(v_a_376_) == 0)
{
lean_object* v___x_380_; 
lean_del_object(v___x_378_);
v___x_380_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___closed__0));
return v___x_380_;
}
else
{
lean_object* v___x_381_; 
v___x_381_ = lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonSourceError_fromJson(v_a_376_);
if (lean_obj_tag(v___x_381_) == 0)
{
lean_object* v_a_382_; lean_object* v___x_384_; uint8_t v_isShared_385_; uint8_t v_isSharedCheck_389_; 
lean_del_object(v___x_378_);
v_a_382_ = lean_ctor_get(v___x_381_, 0);
v_isSharedCheck_389_ = !lean_is_exclusive(v___x_381_);
if (v_isSharedCheck_389_ == 0)
{
v___x_384_ = v___x_381_;
v_isShared_385_ = v_isSharedCheck_389_;
goto v_resetjp_383_;
}
else
{
lean_inc(v_a_382_);
lean_dec(v___x_381_);
v___x_384_ = lean_box(0);
v_isShared_385_ = v_isSharedCheck_389_;
goto v_resetjp_383_;
}
v_resetjp_383_:
{
lean_object* v___x_387_; 
if (v_isShared_385_ == 0)
{
v___x_387_ = v___x_384_;
goto v_reusejp_386_;
}
else
{
lean_object* v_reuseFailAlloc_388_; 
v_reuseFailAlloc_388_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_388_, 0, v_a_382_);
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
lean_object* v_a_390_; lean_object* v___x_392_; uint8_t v_isShared_393_; uint8_t v_isSharedCheck_400_; 
v_a_390_ = lean_ctor_get(v___x_381_, 0);
v_isSharedCheck_400_ = !lean_is_exclusive(v___x_381_);
if (v_isSharedCheck_400_ == 0)
{
v___x_392_ = v___x_381_;
v_isShared_393_ = v_isSharedCheck_400_;
goto v_resetjp_391_;
}
else
{
lean_inc(v_a_390_);
lean_dec(v___x_381_);
v___x_392_ = lean_box(0);
v_isShared_393_ = v_isSharedCheck_400_;
goto v_resetjp_391_;
}
v_resetjp_391_:
{
lean_object* v___x_395_; 
if (v_isShared_379_ == 0)
{
lean_ctor_set(v___x_378_, 0, v_a_390_);
v___x_395_ = v___x_378_;
goto v_reusejp_394_;
}
else
{
lean_object* v_reuseFailAlloc_399_; 
v_reuseFailAlloc_399_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_399_, 0, v_a_390_);
v___x_395_ = v_reuseFailAlloc_399_;
goto v_reusejp_394_;
}
v_reusejp_394_:
{
lean_object* v___x_397_; 
if (v_isShared_393_ == 0)
{
lean_ctor_set(v___x_392_, 0, v___x_395_);
v___x_397_ = v___x_392_;
goto v_reusejp_396_;
}
else
{
lean_object* v_reuseFailAlloc_398_; 
v_reuseFailAlloc_398_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_398_, 0, v___x_395_);
v___x_397_ = v_reuseFailAlloc_398_;
goto v_reusejp_396_;
}
v_reusejp_396_:
{
return v___x_397_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5___boxed(lean_object* v_j_402_, lean_object* v_key_403_){
_start:
{
lean_object* v_res_404_; 
v_res_404_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5(v_j_402_, v_key_403_);
lean_dec_ref(v_key_403_);
return v_res_404_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12(lean_object* v_j_407_, lean_object* v_key_408_){
_start:
{
lean_object* v___x_409_; 
v___x_409_ = l_Lean_Json_getObjVal_x3f(v_j_407_, v_key_408_);
if (lean_obj_tag(v___x_409_) == 0)
{
lean_object* v___x_410_; 
lean_dec_ref_known(v___x_409_, 1);
v___x_410_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___closed__0));
return v___x_410_;
}
else
{
lean_object* v_a_411_; 
v_a_411_ = lean_ctor_get(v___x_409_, 0);
lean_inc(v_a_411_);
if (lean_obj_tag(v_a_411_) == 0)
{
lean_object* v___x_412_; 
lean_dec_ref_known(v___x_409_, 1);
v___x_412_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___closed__0));
return v___x_412_;
}
else
{
lean_dec(v_a_411_);
if (lean_obj_tag(v___x_409_) == 0)
{
lean_object* v_a_413_; lean_object* v___x_415_; uint8_t v_isShared_416_; uint8_t v_isSharedCheck_420_; 
v_a_413_ = lean_ctor_get(v___x_409_, 0);
v_isSharedCheck_420_ = !lean_is_exclusive(v___x_409_);
if (v_isSharedCheck_420_ == 0)
{
v___x_415_ = v___x_409_;
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
else
{
lean_inc(v_a_413_);
lean_dec(v___x_409_);
v___x_415_ = lean_box(0);
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
v_resetjp_414_:
{
lean_object* v___x_418_; 
if (v_isShared_416_ == 0)
{
lean_ctor_set_tag(v___x_415_, 0);
v___x_418_ = v___x_415_;
goto v_reusejp_417_;
}
else
{
lean_object* v_reuseFailAlloc_419_; 
v_reuseFailAlloc_419_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_419_, 0, v_a_413_);
v___x_418_ = v_reuseFailAlloc_419_;
goto v_reusejp_417_;
}
v_reusejp_417_:
{
return v___x_418_;
}
}
}
else
{
lean_object* v_a_421_; lean_object* v___x_423_; uint8_t v_isShared_424_; uint8_t v_isSharedCheck_429_; 
v_a_421_ = lean_ctor_get(v___x_409_, 0);
v_isSharedCheck_429_ = !lean_is_exclusive(v___x_409_);
if (v_isSharedCheck_429_ == 0)
{
v___x_423_ = v___x_409_;
v_isShared_424_ = v_isSharedCheck_429_;
goto v_resetjp_422_;
}
else
{
lean_inc(v_a_421_);
lean_dec(v___x_409_);
v___x_423_ = lean_box(0);
v_isShared_424_ = v_isSharedCheck_429_;
goto v_resetjp_422_;
}
v_resetjp_422_:
{
lean_object* v___x_425_; lean_object* v___x_427_; 
v___x_425_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_425_, 0, v_a_421_);
if (v_isShared_424_ == 0)
{
lean_ctor_set(v___x_423_, 0, v___x_425_);
v___x_427_ = v___x_423_;
goto v_reusejp_426_;
}
else
{
lean_object* v_reuseFailAlloc_428_; 
v_reuseFailAlloc_428_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_428_, 0, v___x_425_);
v___x_427_ = v_reuseFailAlloc_428_;
goto v_reusejp_426_;
}
v_reusejp_426_:
{
return v___x_427_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12___boxed(lean_object* v_j_430_, lean_object* v_key_431_){
_start:
{
lean_object* v_res_432_; 
v_res_432_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12(v_j_430_, v_key_431_);
lean_dec_ref(v_key_431_);
return v_res_432_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(lean_object* v_j_433_, lean_object* v_key_434_, lean_object* v_default_435_){
_start:
{
lean_object* v___x_436_; 
v___x_436_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6_spec__12(v_j_433_, v_key_434_);
if (lean_obj_tag(v___x_436_) == 0)
{
lean_object* v_a_437_; lean_object* v___x_439_; uint8_t v_isShared_440_; uint8_t v_isSharedCheck_444_; 
lean_dec(v_default_435_);
v_a_437_ = lean_ctor_get(v___x_436_, 0);
v_isSharedCheck_444_ = !lean_is_exclusive(v___x_436_);
if (v_isSharedCheck_444_ == 0)
{
v___x_439_ = v___x_436_;
v_isShared_440_ = v_isSharedCheck_444_;
goto v_resetjp_438_;
}
else
{
lean_inc(v_a_437_);
lean_dec(v___x_436_);
v___x_439_ = lean_box(0);
v_isShared_440_ = v_isSharedCheck_444_;
goto v_resetjp_438_;
}
v_resetjp_438_:
{
lean_object* v___x_442_; 
if (v_isShared_440_ == 0)
{
v___x_442_ = v___x_439_;
goto v_reusejp_441_;
}
else
{
lean_object* v_reuseFailAlloc_443_; 
v_reuseFailAlloc_443_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_443_, 0, v_a_437_);
v___x_442_ = v_reuseFailAlloc_443_;
goto v_reusejp_441_;
}
v_reusejp_441_:
{
return v___x_442_;
}
}
}
else
{
lean_object* v_a_445_; lean_object* v___x_447_; uint8_t v_isShared_448_; uint8_t v_isSharedCheck_456_; 
v_a_445_ = lean_ctor_get(v___x_436_, 0);
v_isSharedCheck_456_ = !lean_is_exclusive(v___x_436_);
if (v_isSharedCheck_456_ == 0)
{
v___x_447_ = v___x_436_;
v_isShared_448_ = v_isSharedCheck_456_;
goto v_resetjp_446_;
}
else
{
lean_inc(v_a_445_);
lean_dec(v___x_436_);
v___x_447_ = lean_box(0);
v_isShared_448_ = v_isSharedCheck_456_;
goto v_resetjp_446_;
}
v_resetjp_446_:
{
if (lean_obj_tag(v_a_445_) == 0)
{
lean_object* v___x_450_; 
if (v_isShared_448_ == 0)
{
lean_ctor_set(v___x_447_, 0, v_default_435_);
v___x_450_ = v___x_447_;
goto v_reusejp_449_;
}
else
{
lean_object* v_reuseFailAlloc_451_; 
v_reuseFailAlloc_451_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_451_, 0, v_default_435_);
v___x_450_ = v_reuseFailAlloc_451_;
goto v_reusejp_449_;
}
v_reusejp_449_:
{
return v___x_450_;
}
}
else
{
lean_object* v_val_452_; lean_object* v___x_454_; 
lean_dec(v_default_435_);
v_val_452_ = lean_ctor_get(v_a_445_, 0);
lean_inc(v_val_452_);
lean_dec_ref_known(v_a_445_, 1);
if (v_isShared_448_ == 0)
{
lean_ctor_set(v___x_447_, 0, v_val_452_);
v___x_454_ = v___x_447_;
goto v_reusejp_453_;
}
else
{
lean_object* v_reuseFailAlloc_455_; 
v_reuseFailAlloc_455_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_455_, 0, v_val_452_);
v___x_454_ = v_reuseFailAlloc_455_;
goto v_reusejp_453_;
}
v_reusejp_453_:
{
return v___x_454_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6___boxed(lean_object* v_j_457_, lean_object* v_key_458_, lean_object* v_default_459_){
_start:
{
lean_object* v_res_460_; 
v_res_460_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(v_j_457_, v_key_458_, v_default_459_);
lean_dec_ref(v_key_458_);
return v_res_460_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7(lean_object* v_j_461_, lean_object* v_k_462_){
_start:
{
lean_object* v___x_463_; lean_object* v___x_464_; 
v___x_463_ = l_Lean_Json_getObjValD(v_j_461_, v_k_462_);
v___x_464_ = lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonOrigin_fromJson(v___x_463_);
return v___x_464_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7___boxed(lean_object* v_j_465_, lean_object* v_k_466_){
_start:
{
lean_object* v_res_467_; 
v_res_467_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7(v_j_465_, v_k_466_);
lean_dec_ref(v_k_466_);
return v_res_467_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5(void){
_start:
{
lean_object* v___x_473_; lean_object* v___x_474_; 
v___x_473_ = lean_box(0);
v___x_474_ = l_Lean_Json_mkObj(v___x_473_);
return v___x_474_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21(size_t v_sz_475_, size_t v_i_476_, lean_object* v_bs_477_){
_start:
{
uint8_t v___x_478_; 
v___x_478_ = lean_usize_dec_lt(v_i_476_, v_sz_475_);
if (v___x_478_ == 0)
{
lean_object* v___x_479_; 
v___x_479_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_479_, 0, v_bs_477_);
return v___x_479_;
}
else
{
lean_object* v_v_480_; lean_object* v___x_481_; lean_object* v___x_482_; 
v_v_480_ = lean_array_uget_borrowed(v_bs_477_, v_i_476_);
v___x_481_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0));
lean_inc(v_v_480_);
v___x_482_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_480_, v___x_481_);
if (lean_obj_tag(v___x_482_) == 0)
{
lean_object* v_a_483_; lean_object* v___x_485_; uint8_t v_isShared_486_; uint8_t v_isSharedCheck_490_; 
lean_dec_ref(v_bs_477_);
v_a_483_ = lean_ctor_get(v___x_482_, 0);
v_isSharedCheck_490_ = !lean_is_exclusive(v___x_482_);
if (v_isSharedCheck_490_ == 0)
{
v___x_485_ = v___x_482_;
v_isShared_486_ = v_isSharedCheck_490_;
goto v_resetjp_484_;
}
else
{
lean_inc(v_a_483_);
lean_dec(v___x_482_);
v___x_485_ = lean_box(0);
v_isShared_486_ = v_isSharedCheck_490_;
goto v_resetjp_484_;
}
v_resetjp_484_:
{
lean_object* v___x_488_; 
if (v_isShared_486_ == 0)
{
v___x_488_ = v___x_485_;
goto v_reusejp_487_;
}
else
{
lean_object* v_reuseFailAlloc_489_; 
v_reuseFailAlloc_489_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_489_, 0, v_a_483_);
v___x_488_ = v_reuseFailAlloc_489_;
goto v_reusejp_487_;
}
v_reusejp_487_:
{
return v___x_488_;
}
}
}
else
{
lean_object* v_a_491_; lean_object* v___x_492_; lean_object* v___x_493_; 
v_a_491_ = lean_ctor_get(v___x_482_, 0);
lean_inc(v_a_491_);
lean_dec_ref_known(v___x_482_, 1);
v___x_492_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__1));
lean_inc(v_v_480_);
v___x_493_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_v_480_, v___x_492_);
if (lean_obj_tag(v___x_493_) == 0)
{
lean_object* v_a_494_; lean_object* v___x_496_; uint8_t v_isShared_497_; uint8_t v_isSharedCheck_501_; 
lean_dec(v_a_491_);
lean_dec_ref(v_bs_477_);
v_a_494_ = lean_ctor_get(v___x_493_, 0);
v_isSharedCheck_501_ = !lean_is_exclusive(v___x_493_);
if (v_isSharedCheck_501_ == 0)
{
v___x_496_ = v___x_493_;
v_isShared_497_ = v_isSharedCheck_501_;
goto v_resetjp_495_;
}
else
{
lean_inc(v_a_494_);
lean_dec(v___x_493_);
v___x_496_ = lean_box(0);
v_isShared_497_ = v_isSharedCheck_501_;
goto v_resetjp_495_;
}
v_resetjp_495_:
{
lean_object* v___x_499_; 
if (v_isShared_497_ == 0)
{
v___x_499_ = v___x_496_;
goto v_reusejp_498_;
}
else
{
lean_object* v_reuseFailAlloc_500_; 
v_reuseFailAlloc_500_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_500_, 0, v_a_494_);
v___x_499_ = v_reuseFailAlloc_500_;
goto v_reusejp_498_;
}
v_reusejp_498_:
{
return v___x_499_;
}
}
}
else
{
lean_object* v_a_502_; lean_object* v___x_503_; lean_object* v___x_504_; 
v_a_502_ = lean_ctor_get(v___x_493_, 0);
lean_inc(v_a_502_);
lean_dec_ref_known(v___x_493_, 1);
v___x_503_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2));
lean_inc(v_v_480_);
v___x_504_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_480_, v___x_503_);
if (lean_obj_tag(v___x_504_) == 0)
{
lean_object* v_a_505_; lean_object* v___x_507_; uint8_t v_isShared_508_; uint8_t v_isSharedCheck_512_; 
lean_dec(v_a_502_);
lean_dec(v_a_491_);
lean_dec_ref(v_bs_477_);
v_a_505_ = lean_ctor_get(v___x_504_, 0);
v_isSharedCheck_512_ = !lean_is_exclusive(v___x_504_);
if (v_isSharedCheck_512_ == 0)
{
v___x_507_ = v___x_504_;
v_isShared_508_ = v_isSharedCheck_512_;
goto v_resetjp_506_;
}
else
{
lean_inc(v_a_505_);
lean_dec(v___x_504_);
v___x_507_ = lean_box(0);
v_isShared_508_ = v_isSharedCheck_512_;
goto v_resetjp_506_;
}
v_resetjp_506_:
{
lean_object* v___x_510_; 
if (v_isShared_508_ == 0)
{
v___x_510_ = v___x_507_;
goto v_reusejp_509_;
}
else
{
lean_object* v_reuseFailAlloc_511_; 
v_reuseFailAlloc_511_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_511_, 0, v_a_505_);
v___x_510_ = v_reuseFailAlloc_511_;
goto v_reusejp_509_;
}
v_reusejp_509_:
{
return v___x_510_;
}
}
}
else
{
lean_object* v_a_513_; lean_object* v___x_514_; lean_object* v___x_515_; 
v_a_513_ = lean_ctor_get(v___x_504_, 0);
lean_inc(v_a_513_);
lean_dec_ref_known(v___x_504_, 1);
v___x_514_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
lean_inc(v_v_480_);
v___x_515_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7(v_v_480_, v___x_514_);
if (lean_obj_tag(v___x_515_) == 0)
{
lean_object* v_a_516_; lean_object* v___x_518_; uint8_t v_isShared_519_; uint8_t v_isSharedCheck_523_; 
lean_dec(v_a_513_);
lean_dec(v_a_502_);
lean_dec(v_a_491_);
lean_dec_ref(v_bs_477_);
v_a_516_ = lean_ctor_get(v___x_515_, 0);
v_isSharedCheck_523_ = !lean_is_exclusive(v___x_515_);
if (v_isSharedCheck_523_ == 0)
{
v___x_518_ = v___x_515_;
v_isShared_519_ = v_isSharedCheck_523_;
goto v_resetjp_517_;
}
else
{
lean_inc(v_a_516_);
lean_dec(v___x_515_);
v___x_518_ = lean_box(0);
v_isShared_519_ = v_isSharedCheck_523_;
goto v_resetjp_517_;
}
v_resetjp_517_:
{
lean_object* v___x_521_; 
if (v_isShared_519_ == 0)
{
v___x_521_ = v___x_518_;
goto v_reusejp_520_;
}
else
{
lean_object* v_reuseFailAlloc_522_; 
v_reuseFailAlloc_522_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_522_, 0, v_a_516_);
v___x_521_ = v_reuseFailAlloc_522_;
goto v_reusejp_520_;
}
v_reusejp_520_:
{
return v___x_521_;
}
}
}
else
{
lean_object* v_a_524_; lean_object* v___x_525_; lean_object* v___x_526_; lean_object* v___x_527_; 
v_a_524_ = lean_ctor_get(v___x_515_, 0);
lean_inc(v_a_524_);
lean_dec_ref_known(v___x_515_, 1);
v___x_525_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4));
v___x_526_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5);
lean_inc(v_v_480_);
v___x_527_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(v_v_480_, v___x_525_, v___x_526_);
if (lean_obj_tag(v___x_527_) == 0)
{
lean_object* v_a_528_; lean_object* v___x_530_; uint8_t v_isShared_531_; uint8_t v_isSharedCheck_535_; 
lean_dec(v_a_524_);
lean_dec(v_a_513_);
lean_dec(v_a_502_);
lean_dec(v_a_491_);
lean_dec_ref(v_bs_477_);
v_a_528_ = lean_ctor_get(v___x_527_, 0);
v_isSharedCheck_535_ = !lean_is_exclusive(v___x_527_);
if (v_isSharedCheck_535_ == 0)
{
v___x_530_ = v___x_527_;
v_isShared_531_ = v_isSharedCheck_535_;
goto v_resetjp_529_;
}
else
{
lean_inc(v_a_528_);
lean_dec(v___x_527_);
v___x_530_ = lean_box(0);
v_isShared_531_ = v_isSharedCheck_535_;
goto v_resetjp_529_;
}
v_resetjp_529_:
{
lean_object* v___x_533_; 
if (v_isShared_531_ == 0)
{
v___x_533_ = v___x_530_;
goto v_reusejp_532_;
}
else
{
lean_object* v_reuseFailAlloc_534_; 
v_reuseFailAlloc_534_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_534_, 0, v_a_528_);
v___x_533_ = v_reuseFailAlloc_534_;
goto v_reusejp_532_;
}
v_reusejp_532_:
{
return v___x_533_;
}
}
}
else
{
lean_object* v_a_536_; lean_object* v___x_537_; lean_object* v_bs_x27_538_; lean_object* v___x_539_; size_t v___x_540_; size_t v___x_541_; lean_object* v___x_542_; 
v_a_536_ = lean_ctor_get(v___x_527_, 0);
lean_inc(v_a_536_);
lean_dec_ref_known(v___x_527_, 1);
v___x_537_ = lean_unsigned_to_nat(0u);
v_bs_x27_538_ = lean_array_uset(v_bs_477_, v_i_476_, v___x_537_);
v___x_539_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_539_, 0, v_a_491_);
lean_ctor_set(v___x_539_, 1, v_a_502_);
lean_ctor_set(v___x_539_, 2, v_a_513_);
lean_ctor_set(v___x_539_, 3, v_a_524_);
lean_ctor_set(v___x_539_, 4, v_a_536_);
v___x_540_ = ((size_t)1ULL);
v___x_541_ = lean_usize_add(v_i_476_, v___x_540_);
v___x_542_ = lean_array_uset(v_bs_x27_538_, v_i_476_, v___x_539_);
v_i_476_ = v___x_541_;
v_bs_477_ = v___x_542_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___boxed(lean_object* v_sz_544_, lean_object* v_i_545_, lean_object* v_bs_546_){
_start:
{
size_t v_sz_boxed_547_; size_t v_i_boxed_548_; lean_object* v_res_549_; 
v_sz_boxed_547_ = lean_unbox_usize(v_sz_544_);
lean_dec(v_sz_544_);
v_i_boxed_548_ = lean_unbox_usize(v_i_545_);
lean_dec(v_i_545_);
v_res_549_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21(v_sz_boxed_547_, v_i_boxed_548_, v_bs_546_);
return v_res_549_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9(lean_object* v_x_552_){
_start:
{
if (lean_obj_tag(v_x_552_) == 4)
{
lean_object* v_elems_553_; size_t v_sz_554_; size_t v___x_555_; lean_object* v___x_556_; 
v_elems_553_ = lean_ctor_get(v_x_552_, 0);
lean_inc_ref(v_elems_553_);
lean_dec_ref_known(v_x_552_, 1);
v_sz_554_ = lean_array_size(v_elems_553_);
v___x_555_ = ((size_t)0ULL);
v___x_556_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21(v_sz_554_, v___x_555_, v_elems_553_);
return v___x_556_;
}
else
{
lean_object* v___x_557_; lean_object* v___x_558_; lean_object* v___x_559_; lean_object* v___x_560_; lean_object* v___x_561_; lean_object* v___x_562_; lean_object* v___x_563_; 
v___x_557_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_558_ = lean_unsigned_to_nat(80u);
v___x_559_ = l_Lean_Json_pretty(v_x_552_, v___x_558_);
v___x_560_ = lean_string_append(v___x_557_, v___x_559_);
lean_dec_ref(v___x_559_);
v___x_561_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_562_ = lean_string_append(v___x_560_, v___x_561_);
v___x_563_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_563_, 0, v___x_562_);
return v___x_563_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4(lean_object* v_j_564_, lean_object* v_k_565_){
_start:
{
lean_object* v___x_566_; lean_object* v___x_567_; 
v___x_566_ = l_Lean_Json_getObjValD(v_j_564_, v_k_565_);
v___x_567_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9(v___x_566_);
return v___x_567_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4___boxed(lean_object* v_j_568_, lean_object* v_k_569_){
_start:
{
lean_object* v_res_570_; 
v_res_570_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4(v_j_568_, v_k_569_);
lean_dec_ref(v_k_569_);
return v_res_570_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14(lean_object* v_j_573_, lean_object* v_key_574_){
_start:
{
lean_object* v___x_575_; 
v___x_575_ = l_Lean_Json_getObjVal_x3f(v_j_573_, v_key_574_);
if (lean_obj_tag(v___x_575_) == 0)
{
lean_object* v___x_576_; 
lean_dec_ref_known(v___x_575_, 1);
v___x_576_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___closed__0));
return v___x_576_;
}
else
{
lean_object* v_a_577_; lean_object* v___x_579_; uint8_t v_isShared_580_; uint8_t v_isSharedCheck_602_; 
v_a_577_ = lean_ctor_get(v___x_575_, 0);
v_isSharedCheck_602_ = !lean_is_exclusive(v___x_575_);
if (v_isSharedCheck_602_ == 0)
{
v___x_579_ = v___x_575_;
v_isShared_580_ = v_isSharedCheck_602_;
goto v_resetjp_578_;
}
else
{
lean_inc(v_a_577_);
lean_dec(v___x_575_);
v___x_579_ = lean_box(0);
v_isShared_580_ = v_isSharedCheck_602_;
goto v_resetjp_578_;
}
v_resetjp_578_:
{
if (lean_obj_tag(v_a_577_) == 0)
{
lean_object* v___x_581_; 
lean_del_object(v___x_579_);
v___x_581_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___closed__0));
return v___x_581_;
}
else
{
lean_object* v___x_582_; 
v___x_582_ = lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonOrigin_fromJson(v_a_577_);
if (lean_obj_tag(v___x_582_) == 0)
{
lean_object* v_a_583_; lean_object* v___x_585_; uint8_t v_isShared_586_; uint8_t v_isSharedCheck_590_; 
lean_del_object(v___x_579_);
v_a_583_ = lean_ctor_get(v___x_582_, 0);
v_isSharedCheck_590_ = !lean_is_exclusive(v___x_582_);
if (v_isSharedCheck_590_ == 0)
{
v___x_585_ = v___x_582_;
v_isShared_586_ = v_isSharedCheck_590_;
goto v_resetjp_584_;
}
else
{
lean_inc(v_a_583_);
lean_dec(v___x_582_);
v___x_585_ = lean_box(0);
v_isShared_586_ = v_isSharedCheck_590_;
goto v_resetjp_584_;
}
v_resetjp_584_:
{
lean_object* v___x_588_; 
if (v_isShared_586_ == 0)
{
v___x_588_ = v___x_585_;
goto v_reusejp_587_;
}
else
{
lean_object* v_reuseFailAlloc_589_; 
v_reuseFailAlloc_589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_589_, 0, v_a_583_);
v___x_588_ = v_reuseFailAlloc_589_;
goto v_reusejp_587_;
}
v_reusejp_587_:
{
return v___x_588_;
}
}
}
else
{
lean_object* v_a_591_; lean_object* v___x_593_; uint8_t v_isShared_594_; uint8_t v_isSharedCheck_601_; 
v_a_591_ = lean_ctor_get(v___x_582_, 0);
v_isSharedCheck_601_ = !lean_is_exclusive(v___x_582_);
if (v_isSharedCheck_601_ == 0)
{
v___x_593_ = v___x_582_;
v_isShared_594_ = v_isSharedCheck_601_;
goto v_resetjp_592_;
}
else
{
lean_inc(v_a_591_);
lean_dec(v___x_582_);
v___x_593_ = lean_box(0);
v_isShared_594_ = v_isSharedCheck_601_;
goto v_resetjp_592_;
}
v_resetjp_592_:
{
lean_object* v___x_596_; 
if (v_isShared_580_ == 0)
{
lean_ctor_set(v___x_579_, 0, v_a_591_);
v___x_596_ = v___x_579_;
goto v_reusejp_595_;
}
else
{
lean_object* v_reuseFailAlloc_600_; 
v_reuseFailAlloc_600_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_600_, 0, v_a_591_);
v___x_596_ = v_reuseFailAlloc_600_;
goto v_reusejp_595_;
}
v_reusejp_595_:
{
lean_object* v___x_598_; 
if (v_isShared_594_ == 0)
{
lean_ctor_set(v___x_593_, 0, v___x_596_);
v___x_598_ = v___x_593_;
goto v_reusejp_597_;
}
else
{
lean_object* v_reuseFailAlloc_599_; 
v_reuseFailAlloc_599_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_599_, 0, v___x_596_);
v___x_598_ = v_reuseFailAlloc_599_;
goto v_reusejp_597_;
}
v_reusejp_597_:
{
return v___x_598_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14___boxed(lean_object* v_j_603_, lean_object* v_key_604_){
_start:
{
lean_object* v_res_605_; 
v_res_605_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14(v_j_603_, v_key_604_);
lean_dec_ref(v_key_604_);
return v_res_605_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15(size_t v_sz_608_, size_t v_i_609_, lean_object* v_bs_610_){
_start:
{
uint8_t v___x_611_; 
v___x_611_ = lean_usize_dec_lt(v_i_609_, v_sz_608_);
if (v___x_611_ == 0)
{
lean_object* v___x_612_; 
v___x_612_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_612_, 0, v_bs_610_);
return v___x_612_;
}
else
{
lean_object* v_v_613_; lean_object* v___x_614_; lean_object* v___x_615_; 
v_v_613_ = lean_array_uget_borrowed(v_bs_610_, v_i_609_);
v___x_614_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
lean_inc(v_v_613_);
v___x_615_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_613_, v___x_614_);
if (lean_obj_tag(v___x_615_) == 0)
{
lean_object* v_a_616_; lean_object* v___x_618_; uint8_t v_isShared_619_; uint8_t v_isSharedCheck_623_; 
lean_dec_ref(v_bs_610_);
v_a_616_ = lean_ctor_get(v___x_615_, 0);
v_isSharedCheck_623_ = !lean_is_exclusive(v___x_615_);
if (v_isSharedCheck_623_ == 0)
{
v___x_618_ = v___x_615_;
v_isShared_619_ = v_isSharedCheck_623_;
goto v_resetjp_617_;
}
else
{
lean_inc(v_a_616_);
lean_dec(v___x_615_);
v___x_618_ = lean_box(0);
v_isShared_619_ = v_isSharedCheck_623_;
goto v_resetjp_617_;
}
v_resetjp_617_:
{
lean_object* v___x_621_; 
if (v_isShared_619_ == 0)
{
v___x_621_ = v___x_618_;
goto v_reusejp_620_;
}
else
{
lean_object* v_reuseFailAlloc_622_; 
v_reuseFailAlloc_622_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_622_, 0, v_a_616_);
v___x_621_ = v_reuseFailAlloc_622_;
goto v_reusejp_620_;
}
v_reusejp_620_:
{
return v___x_621_;
}
}
}
else
{
lean_object* v_a_624_; lean_object* v___x_625_; lean_object* v___x_626_; 
v_a_624_ = lean_ctor_get(v___x_615_, 0);
lean_inc(v_a_624_);
lean_dec_ref_known(v___x_615_, 1);
v___x_625_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
lean_inc(v_v_613_);
v___x_626_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_613_, v___x_625_);
if (lean_obj_tag(v___x_626_) == 0)
{
lean_object* v_a_627_; lean_object* v___x_629_; uint8_t v_isShared_630_; uint8_t v_isSharedCheck_634_; 
lean_dec(v_a_624_);
lean_dec_ref(v_bs_610_);
v_a_627_ = lean_ctor_get(v___x_626_, 0);
v_isSharedCheck_634_ = !lean_is_exclusive(v___x_626_);
if (v_isSharedCheck_634_ == 0)
{
v___x_629_ = v___x_626_;
v_isShared_630_ = v_isSharedCheck_634_;
goto v_resetjp_628_;
}
else
{
lean_inc(v_a_627_);
lean_dec(v___x_626_);
v___x_629_ = lean_box(0);
v_isShared_630_ = v_isSharedCheck_634_;
goto v_resetjp_628_;
}
v_resetjp_628_:
{
lean_object* v___x_632_; 
if (v_isShared_630_ == 0)
{
v___x_632_ = v___x_629_;
goto v_reusejp_631_;
}
else
{
lean_object* v_reuseFailAlloc_633_; 
v_reuseFailAlloc_633_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_633_, 0, v_a_627_);
v___x_632_ = v_reuseFailAlloc_633_;
goto v_reusejp_631_;
}
v_reusejp_631_:
{
return v___x_632_;
}
}
}
else
{
lean_object* v_a_635_; lean_object* v___x_636_; lean_object* v___x_637_; 
v_a_635_ = lean_ctor_get(v___x_626_, 0);
lean_inc(v_a_635_);
lean_dec_ref_known(v___x_626_, 1);
v___x_636_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
lean_inc(v_v_613_);
v___x_637_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__14(v_v_613_, v___x_636_);
if (lean_obj_tag(v___x_637_) == 0)
{
lean_object* v_a_638_; lean_object* v___x_640_; uint8_t v_isShared_641_; uint8_t v_isSharedCheck_645_; 
lean_dec(v_a_635_);
lean_dec(v_a_624_);
lean_dec_ref(v_bs_610_);
v_a_638_ = lean_ctor_get(v___x_637_, 0);
v_isSharedCheck_645_ = !lean_is_exclusive(v___x_637_);
if (v_isSharedCheck_645_ == 0)
{
v___x_640_ = v___x_637_;
v_isShared_641_ = v_isSharedCheck_645_;
goto v_resetjp_639_;
}
else
{
lean_inc(v_a_638_);
lean_dec(v___x_637_);
v___x_640_ = lean_box(0);
v_isShared_641_ = v_isSharedCheck_645_;
goto v_resetjp_639_;
}
v_resetjp_639_:
{
lean_object* v___x_643_; 
if (v_isShared_641_ == 0)
{
v___x_643_ = v___x_640_;
goto v_reusejp_642_;
}
else
{
lean_object* v_reuseFailAlloc_644_; 
v_reuseFailAlloc_644_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_644_, 0, v_a_638_);
v___x_643_ = v_reuseFailAlloc_644_;
goto v_reusejp_642_;
}
v_reusejp_642_:
{
return v___x_643_;
}
}
}
else
{
lean_object* v_a_646_; lean_object* v___x_647_; lean_object* v_bs_x27_648_; lean_object* v___x_649_; size_t v___x_650_; size_t v___x_651_; lean_object* v___x_652_; 
v_a_646_ = lean_ctor_get(v___x_637_, 0);
lean_inc(v_a_646_);
lean_dec_ref_known(v___x_637_, 1);
v___x_647_ = lean_unsigned_to_nat(0u);
v_bs_x27_648_ = lean_array_uset(v_bs_610_, v_i_609_, v___x_647_);
v___x_649_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_649_, 0, v_a_624_);
lean_ctor_set(v___x_649_, 1, v_a_635_);
lean_ctor_set(v___x_649_, 2, v_a_646_);
v___x_650_ = ((size_t)1ULL);
v___x_651_ = lean_usize_add(v_i_609_, v___x_650_);
v___x_652_ = lean_array_uset(v_bs_x27_648_, v_i_609_, v___x_649_);
v_i_609_ = v___x_651_;
v_bs_610_ = v___x_652_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___boxed(lean_object* v_sz_654_, lean_object* v_i_655_, lean_object* v_bs_656_){
_start:
{
size_t v_sz_boxed_657_; size_t v_i_boxed_658_; lean_object* v_res_659_; 
v_sz_boxed_657_ = lean_unbox_usize(v_sz_654_);
lean_dec(v_sz_654_);
v_i_boxed_658_ = lean_unbox_usize(v_i_655_);
lean_dec(v_i_655_);
v_res_659_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15(v_sz_boxed_657_, v_i_boxed_658_, v_bs_656_);
return v_res_659_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5(lean_object* v_x_660_){
_start:
{
if (lean_obj_tag(v_x_660_) == 4)
{
lean_object* v_elems_661_; size_t v_sz_662_; size_t v___x_663_; lean_object* v___x_664_; 
v_elems_661_ = lean_ctor_get(v_x_660_, 0);
lean_inc_ref(v_elems_661_);
lean_dec_ref_known(v_x_660_, 1);
v_sz_662_ = lean_array_size(v_elems_661_);
v___x_663_ = ((size_t)0ULL);
v___x_664_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15(v_sz_662_, v___x_663_, v_elems_661_);
return v___x_664_;
}
else
{
lean_object* v___x_665_; lean_object* v___x_666_; lean_object* v___x_667_; lean_object* v___x_668_; lean_object* v___x_669_; lean_object* v___x_670_; lean_object* v___x_671_; 
v___x_665_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_666_ = lean_unsigned_to_nat(80u);
v___x_667_ = l_Lean_Json_pretty(v_x_660_, v___x_666_);
v___x_668_ = lean_string_append(v___x_665_, v___x_667_);
lean_dec_ref(v___x_667_);
v___x_669_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_670_ = lean_string_append(v___x_668_, v___x_669_);
v___x_671_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_671_, 0, v___x_670_);
return v___x_671_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2(lean_object* v_j_672_, lean_object* v_k_673_){
_start:
{
lean_object* v___x_674_; lean_object* v___x_675_; 
v___x_674_ = l_Lean_Json_getObjValD(v_j_672_, v_k_673_);
v___x_675_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5(v___x_674_);
return v___x_675_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2___boxed(lean_object* v_j_676_, lean_object* v_k_677_){
_start:
{
lean_object* v_res_678_; 
v_res_678_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2(v_j_676_, v_k_677_);
lean_dec_ref(v_k_677_);
return v_res_678_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18(size_t v_sz_680_, size_t v_i_681_, lean_object* v_bs_682_){
_start:
{
uint8_t v___x_683_; 
v___x_683_ = lean_usize_dec_lt(v_i_681_, v_sz_680_);
if (v___x_683_ == 0)
{
lean_object* v___x_684_; 
v___x_684_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_684_, 0, v_bs_682_);
return v___x_684_;
}
else
{
lean_object* v_v_685_; lean_object* v___x_686_; lean_object* v___x_687_; 
v_v_685_ = lean_array_uget_borrowed(v_bs_682_, v_i_681_);
v___x_686_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
lean_inc(v_v_685_);
v___x_687_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_685_, v___x_686_);
if (lean_obj_tag(v___x_687_) == 0)
{
lean_object* v_a_688_; lean_object* v___x_690_; uint8_t v_isShared_691_; uint8_t v_isSharedCheck_695_; 
lean_dec_ref(v_bs_682_);
v_a_688_ = lean_ctor_get(v___x_687_, 0);
v_isSharedCheck_695_ = !lean_is_exclusive(v___x_687_);
if (v_isSharedCheck_695_ == 0)
{
v___x_690_ = v___x_687_;
v_isShared_691_ = v_isSharedCheck_695_;
goto v_resetjp_689_;
}
else
{
lean_inc(v_a_688_);
lean_dec(v___x_687_);
v___x_690_ = lean_box(0);
v_isShared_691_ = v_isSharedCheck_695_;
goto v_resetjp_689_;
}
v_resetjp_689_:
{
lean_object* v___x_693_; 
if (v_isShared_691_ == 0)
{
v___x_693_ = v___x_690_;
goto v_reusejp_692_;
}
else
{
lean_object* v_reuseFailAlloc_694_; 
v_reuseFailAlloc_694_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_694_, 0, v_a_688_);
v___x_693_ = v_reuseFailAlloc_694_;
goto v_reusejp_692_;
}
v_reusejp_692_:
{
return v___x_693_;
}
}
}
else
{
lean_object* v_a_696_; lean_object* v___x_697_; lean_object* v___x_698_; 
v_a_696_ = lean_ctor_get(v___x_687_, 0);
lean_inc(v_a_696_);
lean_dec_ref_known(v___x_687_, 1);
v___x_697_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
lean_inc(v_v_685_);
v___x_698_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_685_, v___x_697_);
if (lean_obj_tag(v___x_698_) == 0)
{
lean_object* v_a_699_; lean_object* v___x_701_; uint8_t v_isShared_702_; uint8_t v_isSharedCheck_706_; 
lean_dec(v_a_696_);
lean_dec_ref(v_bs_682_);
v_a_699_ = lean_ctor_get(v___x_698_, 0);
v_isSharedCheck_706_ = !lean_is_exclusive(v___x_698_);
if (v_isSharedCheck_706_ == 0)
{
v___x_701_ = v___x_698_;
v_isShared_702_ = v_isSharedCheck_706_;
goto v_resetjp_700_;
}
else
{
lean_inc(v_a_699_);
lean_dec(v___x_698_);
v___x_701_ = lean_box(0);
v_isShared_702_ = v_isSharedCheck_706_;
goto v_resetjp_700_;
}
v_resetjp_700_:
{
lean_object* v___x_704_; 
if (v_isShared_702_ == 0)
{
v___x_704_ = v___x_701_;
goto v_reusejp_703_;
}
else
{
lean_object* v_reuseFailAlloc_705_; 
v_reuseFailAlloc_705_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_705_, 0, v_a_699_);
v___x_704_ = v_reuseFailAlloc_705_;
goto v_reusejp_703_;
}
v_reusejp_703_:
{
return v___x_704_;
}
}
}
else
{
lean_object* v_a_707_; lean_object* v___x_708_; lean_object* v___x_709_; 
v_a_707_ = lean_ctor_get(v___x_698_, 0);
lean_inc(v_a_707_);
lean_dec_ref_known(v___x_698_, 1);
v___x_708_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___closed__0));
lean_inc(v_v_685_);
v___x_709_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4_spec__5(v_v_685_, v___x_708_);
if (lean_obj_tag(v___x_709_) == 0)
{
lean_object* v_a_710_; lean_object* v___x_712_; uint8_t v_isShared_713_; uint8_t v_isSharedCheck_717_; 
lean_dec(v_a_707_);
lean_dec(v_a_696_);
lean_dec_ref(v_bs_682_);
v_a_710_ = lean_ctor_get(v___x_709_, 0);
v_isSharedCheck_717_ = !lean_is_exclusive(v___x_709_);
if (v_isSharedCheck_717_ == 0)
{
v___x_712_ = v___x_709_;
v_isShared_713_ = v_isSharedCheck_717_;
goto v_resetjp_711_;
}
else
{
lean_inc(v_a_710_);
lean_dec(v___x_709_);
v___x_712_ = lean_box(0);
v_isShared_713_ = v_isSharedCheck_717_;
goto v_resetjp_711_;
}
v_resetjp_711_:
{
lean_object* v___x_715_; 
if (v_isShared_713_ == 0)
{
v___x_715_ = v___x_712_;
goto v_reusejp_714_;
}
else
{
lean_object* v_reuseFailAlloc_716_; 
v_reuseFailAlloc_716_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_716_, 0, v_a_710_);
v___x_715_ = v_reuseFailAlloc_716_;
goto v_reusejp_714_;
}
v_reusejp_714_:
{
return v___x_715_;
}
}
}
else
{
lean_object* v_a_718_; lean_object* v___x_719_; lean_object* v_bs_x27_720_; lean_object* v___x_721_; lean_object* v___x_722_; size_t v___x_723_; size_t v___x_724_; lean_object* v___x_725_; 
v_a_718_ = lean_ctor_get(v___x_709_, 0);
lean_inc(v_a_718_);
lean_dec_ref_known(v___x_709_, 1);
v___x_719_ = lean_unsigned_to_nat(0u);
v_bs_x27_720_ = lean_array_uset(v_bs_682_, v_i_681_, v___x_719_);
v___x_721_ = lean_box(0);
v___x_722_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_722_, 0, v_a_696_);
lean_ctor_set(v___x_722_, 1, v_a_707_);
lean_ctor_set(v___x_722_, 2, v_a_718_);
lean_ctor_set(v___x_722_, 3, v___x_721_);
v___x_723_ = ((size_t)1ULL);
v___x_724_ = lean_usize_add(v_i_681_, v___x_723_);
v___x_725_ = lean_array_uset(v_bs_x27_720_, v_i_681_, v___x_722_);
v_i_681_ = v___x_724_;
v_bs_682_ = v___x_725_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___boxed(lean_object* v_sz_727_, lean_object* v_i_728_, lean_object* v_bs_729_){
_start:
{
size_t v_sz_boxed_730_; size_t v_i_boxed_731_; lean_object* v_res_732_; 
v_sz_boxed_730_ = lean_unbox_usize(v_sz_727_);
lean_dec(v_sz_727_);
v_i_boxed_731_ = lean_unbox_usize(v_i_728_);
lean_dec(v_i_728_);
v_res_732_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18(v_sz_boxed_730_, v_i_boxed_731_, v_bs_729_);
return v_res_732_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7(lean_object* v_x_733_){
_start:
{
if (lean_obj_tag(v_x_733_) == 4)
{
lean_object* v_elems_734_; size_t v_sz_735_; size_t v___x_736_; lean_object* v___x_737_; 
v_elems_734_ = lean_ctor_get(v_x_733_, 0);
lean_inc_ref(v_elems_734_);
lean_dec_ref_known(v_x_733_, 1);
v_sz_735_ = lean_array_size(v_elems_734_);
v___x_736_ = ((size_t)0ULL);
v___x_737_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18(v_sz_735_, v___x_736_, v_elems_734_);
return v___x_737_;
}
else
{
lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v___x_740_; lean_object* v___x_741_; lean_object* v___x_742_; lean_object* v___x_743_; lean_object* v___x_744_; 
v___x_738_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_739_ = lean_unsigned_to_nat(80u);
v___x_740_ = l_Lean_Json_pretty(v_x_733_, v___x_739_);
v___x_741_ = lean_string_append(v___x_738_, v___x_740_);
lean_dec_ref(v___x_740_);
v___x_742_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_743_ = lean_string_append(v___x_741_, v___x_742_);
v___x_744_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_744_, 0, v___x_743_);
return v___x_744_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3(lean_object* v_j_745_, lean_object* v_k_746_){
_start:
{
lean_object* v___x_747_; lean_object* v___x_748_; 
v___x_747_ = l_Lean_Json_getObjValD(v_j_745_, v_k_746_);
v___x_748_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7(v___x_747_);
return v___x_748_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3___boxed(lean_object* v_j_749_, lean_object* v_k_750_){
_start:
{
lean_object* v_res_751_; 
v_res_751_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3(v_j_749_, v_k_750_);
lean_dec_ref(v_k_750_);
return v_res_751_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17(lean_object* v_j_754_, lean_object* v_key_755_){
_start:
{
lean_object* v___x_756_; 
v___x_756_ = l_Lean_Json_getObjVal_x3f(v_j_754_, v_key_755_);
if (lean_obj_tag(v___x_756_) == 0)
{
lean_object* v___x_757_; 
lean_dec_ref_known(v___x_756_, 1);
v___x_757_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___closed__0));
return v___x_757_;
}
else
{
lean_object* v_a_758_; lean_object* v___x_760_; uint8_t v_isShared_761_; uint8_t v_isSharedCheck_783_; 
v_a_758_ = lean_ctor_get(v___x_756_, 0);
v_isSharedCheck_783_ = !lean_is_exclusive(v___x_756_);
if (v_isSharedCheck_783_ == 0)
{
v___x_760_ = v___x_756_;
v_isShared_761_ = v_isSharedCheck_783_;
goto v_resetjp_759_;
}
else
{
lean_inc(v_a_758_);
lean_dec(v___x_756_);
v___x_760_ = lean_box(0);
v_isShared_761_ = v_isSharedCheck_783_;
goto v_resetjp_759_;
}
v_resetjp_759_:
{
if (lean_obj_tag(v_a_758_) == 0)
{
lean_object* v___x_762_; 
lean_del_object(v___x_760_);
v___x_762_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___closed__0));
return v___x_762_;
}
else
{
lean_object* v___x_763_; 
v___x_763_ = l_Lean_Json_getBool_x3f(v_a_758_);
lean_dec(v_a_758_);
if (lean_obj_tag(v___x_763_) == 0)
{
lean_object* v_a_764_; lean_object* v___x_766_; uint8_t v_isShared_767_; uint8_t v_isSharedCheck_771_; 
lean_del_object(v___x_760_);
v_a_764_ = lean_ctor_get(v___x_763_, 0);
v_isSharedCheck_771_ = !lean_is_exclusive(v___x_763_);
if (v_isSharedCheck_771_ == 0)
{
v___x_766_ = v___x_763_;
v_isShared_767_ = v_isSharedCheck_771_;
goto v_resetjp_765_;
}
else
{
lean_inc(v_a_764_);
lean_dec(v___x_763_);
v___x_766_ = lean_box(0);
v_isShared_767_ = v_isSharedCheck_771_;
goto v_resetjp_765_;
}
v_resetjp_765_:
{
lean_object* v___x_769_; 
if (v_isShared_767_ == 0)
{
v___x_769_ = v___x_766_;
goto v_reusejp_768_;
}
else
{
lean_object* v_reuseFailAlloc_770_; 
v_reuseFailAlloc_770_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_770_, 0, v_a_764_);
v___x_769_ = v_reuseFailAlloc_770_;
goto v_reusejp_768_;
}
v_reusejp_768_:
{
return v___x_769_;
}
}
}
else
{
lean_object* v_a_772_; lean_object* v___x_774_; uint8_t v_isShared_775_; uint8_t v_isSharedCheck_782_; 
v_a_772_ = lean_ctor_get(v___x_763_, 0);
v_isSharedCheck_782_ = !lean_is_exclusive(v___x_763_);
if (v_isSharedCheck_782_ == 0)
{
v___x_774_ = v___x_763_;
v_isShared_775_ = v_isSharedCheck_782_;
goto v_resetjp_773_;
}
else
{
lean_inc(v_a_772_);
lean_dec(v___x_763_);
v___x_774_ = lean_box(0);
v_isShared_775_ = v_isSharedCheck_782_;
goto v_resetjp_773_;
}
v_resetjp_773_:
{
lean_object* v___x_777_; 
if (v_isShared_761_ == 0)
{
lean_ctor_set(v___x_760_, 0, v_a_772_);
v___x_777_ = v___x_760_;
goto v_reusejp_776_;
}
else
{
lean_object* v_reuseFailAlloc_781_; 
v_reuseFailAlloc_781_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_781_, 0, v_a_772_);
v___x_777_ = v_reuseFailAlloc_781_;
goto v_reusejp_776_;
}
v_reusejp_776_:
{
lean_object* v___x_779_; 
if (v_isShared_775_ == 0)
{
lean_ctor_set(v___x_774_, 0, v___x_777_);
v___x_779_ = v___x_774_;
goto v_reusejp_778_;
}
else
{
lean_object* v_reuseFailAlloc_780_; 
v_reuseFailAlloc_780_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_780_, 0, v___x_777_);
v___x_779_ = v_reuseFailAlloc_780_;
goto v_reusejp_778_;
}
v_reusejp_778_:
{
return v___x_779_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17___boxed(lean_object* v_j_784_, lean_object* v_key_785_){
_start:
{
lean_object* v_res_786_; 
v_res_786_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17(v_j_784_, v_key_785_);
lean_dec_ref(v_key_785_);
return v_res_786_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9(lean_object* v_j_787_, lean_object* v_key_788_, uint8_t v_default_789_){
_start:
{
lean_object* v___x_790_; 
v___x_790_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9_spec__17(v_j_787_, v_key_788_);
if (lean_obj_tag(v___x_790_) == 0)
{
lean_object* v_a_791_; lean_object* v___x_793_; uint8_t v_isShared_794_; uint8_t v_isSharedCheck_798_; 
v_a_791_ = lean_ctor_get(v___x_790_, 0);
v_isSharedCheck_798_ = !lean_is_exclusive(v___x_790_);
if (v_isSharedCheck_798_ == 0)
{
v___x_793_ = v___x_790_;
v_isShared_794_ = v_isSharedCheck_798_;
goto v_resetjp_792_;
}
else
{
lean_inc(v_a_791_);
lean_dec(v___x_790_);
v___x_793_ = lean_box(0);
v_isShared_794_ = v_isSharedCheck_798_;
goto v_resetjp_792_;
}
v_resetjp_792_:
{
lean_object* v___x_796_; 
if (v_isShared_794_ == 0)
{
v___x_796_ = v___x_793_;
goto v_reusejp_795_;
}
else
{
lean_object* v_reuseFailAlloc_797_; 
v_reuseFailAlloc_797_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_797_, 0, v_a_791_);
v___x_796_ = v_reuseFailAlloc_797_;
goto v_reusejp_795_;
}
v_reusejp_795_:
{
return v___x_796_;
}
}
}
else
{
lean_object* v_a_799_; lean_object* v___x_801_; uint8_t v_isShared_802_; uint8_t v_isSharedCheck_811_; 
v_a_799_ = lean_ctor_get(v___x_790_, 0);
v_isSharedCheck_811_ = !lean_is_exclusive(v___x_790_);
if (v_isSharedCheck_811_ == 0)
{
v___x_801_ = v___x_790_;
v_isShared_802_ = v_isSharedCheck_811_;
goto v_resetjp_800_;
}
else
{
lean_inc(v_a_799_);
lean_dec(v___x_790_);
v___x_801_ = lean_box(0);
v_isShared_802_ = v_isSharedCheck_811_;
goto v_resetjp_800_;
}
v_resetjp_800_:
{
if (lean_obj_tag(v_a_799_) == 0)
{
lean_object* v___x_803_; lean_object* v___x_805_; 
v___x_803_ = lean_box(v_default_789_);
if (v_isShared_802_ == 0)
{
lean_ctor_set(v___x_801_, 0, v___x_803_);
v___x_805_ = v___x_801_;
goto v_reusejp_804_;
}
else
{
lean_object* v_reuseFailAlloc_806_; 
v_reuseFailAlloc_806_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_806_, 0, v___x_803_);
v___x_805_ = v_reuseFailAlloc_806_;
goto v_reusejp_804_;
}
v_reusejp_804_:
{
return v___x_805_;
}
}
else
{
lean_object* v_val_807_; lean_object* v___x_809_; 
v_val_807_ = lean_ctor_get(v_a_799_, 0);
lean_inc(v_val_807_);
lean_dec_ref_known(v_a_799_, 1);
if (v_isShared_802_ == 0)
{
lean_ctor_set(v___x_801_, 0, v_val_807_);
v___x_809_ = v___x_801_;
goto v_reusejp_808_;
}
else
{
lean_object* v_reuseFailAlloc_810_; 
v_reuseFailAlloc_810_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_810_, 0, v_val_807_);
v___x_809_ = v_reuseFailAlloc_810_;
goto v_reusejp_808_;
}
v_reusejp_808_:
{
return v___x_809_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9___boxed(lean_object* v_j_812_, lean_object* v_key_813_, lean_object* v_default_814_){
_start:
{
uint8_t v_default_boxed_815_; lean_object* v_res_816_; 
v_default_boxed_815_ = lean_unbox(v_default_814_);
v_res_816_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9(v_j_812_, v_key_813_, v_default_boxed_815_);
lean_dec_ref(v_key_813_);
return v_res_816_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19(size_t v_sz_820_, size_t v_i_821_, lean_object* v_bs_822_){
_start:
{
uint8_t v___x_823_; 
v___x_823_ = lean_usize_dec_lt(v_i_821_, v_sz_820_);
if (v___x_823_ == 0)
{
lean_object* v___x_824_; 
v___x_824_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_824_, 0, v_bs_822_);
return v___x_824_;
}
else
{
lean_object* v_v_825_; lean_object* v___x_826_; 
v_v_825_ = lean_array_uget_borrowed(v_bs_822_, v_i_821_);
lean_inc(v_v_825_);
v___x_826_ = l_Lean_Json_getArr_x3f(v_v_825_);
if (lean_obj_tag(v___x_826_) == 0)
{
lean_object* v_a_827_; lean_object* v___x_829_; uint8_t v_isShared_830_; uint8_t v_isSharedCheck_834_; 
lean_dec_ref(v_bs_822_);
v_a_827_ = lean_ctor_get(v___x_826_, 0);
v_isSharedCheck_834_ = !lean_is_exclusive(v___x_826_);
if (v_isSharedCheck_834_ == 0)
{
v___x_829_ = v___x_826_;
v_isShared_830_ = v_isSharedCheck_834_;
goto v_resetjp_828_;
}
else
{
lean_inc(v_a_827_);
lean_dec(v___x_826_);
v___x_829_ = lean_box(0);
v_isShared_830_ = v_isSharedCheck_834_;
goto v_resetjp_828_;
}
v_resetjp_828_:
{
lean_object* v___x_832_; 
if (v_isShared_830_ == 0)
{
v___x_832_ = v___x_829_;
goto v_reusejp_831_;
}
else
{
lean_object* v_reuseFailAlloc_833_; 
v_reuseFailAlloc_833_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_833_, 0, v_a_827_);
v___x_832_ = v_reuseFailAlloc_833_;
goto v_reusejp_831_;
}
v_reusejp_831_:
{
return v___x_832_;
}
}
}
else
{
lean_object* v_a_835_; lean_object* v___x_836_; lean_object* v___x_837_; uint8_t v___x_838_; 
v_a_835_ = lean_ctor_get(v___x_826_, 0);
lean_inc(v_a_835_);
lean_dec_ref_known(v___x_826_, 1);
v___x_836_ = lean_array_get_size(v_a_835_);
v___x_837_ = lean_unsigned_to_nat(3u);
v___x_838_ = lean_nat_dec_eq(v___x_836_, v___x_837_);
if (v___x_838_ == 0)
{
lean_object* v___x_839_; 
lean_dec(v_a_835_);
lean_dec_ref(v_bs_822_);
v___x_839_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___closed__1));
return v___x_839_;
}
else
{
lean_object* v___x_840_; lean_object* v___x_841_; lean_object* v___x_842_; 
v___x_840_ = lean_unsigned_to_nat(0u);
v___x_841_ = lean_array_fget_borrowed(v_a_835_, v___x_840_);
lean_inc(v___x_841_);
v___x_842_ = l_Lean_Json_getNat_x3f(v___x_841_);
if (lean_obj_tag(v___x_842_) == 0)
{
lean_object* v_a_843_; lean_object* v___x_845_; uint8_t v_isShared_846_; uint8_t v_isSharedCheck_850_; 
lean_dec(v_a_835_);
lean_dec_ref(v_bs_822_);
v_a_843_ = lean_ctor_get(v___x_842_, 0);
v_isSharedCheck_850_ = !lean_is_exclusive(v___x_842_);
if (v_isSharedCheck_850_ == 0)
{
v___x_845_ = v___x_842_;
v_isShared_846_ = v_isSharedCheck_850_;
goto v_resetjp_844_;
}
else
{
lean_inc(v_a_843_);
lean_dec(v___x_842_);
v___x_845_ = lean_box(0);
v_isShared_846_ = v_isSharedCheck_850_;
goto v_resetjp_844_;
}
v_resetjp_844_:
{
lean_object* v___x_848_; 
if (v_isShared_846_ == 0)
{
v___x_848_ = v___x_845_;
goto v_reusejp_847_;
}
else
{
lean_object* v_reuseFailAlloc_849_; 
v_reuseFailAlloc_849_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_849_, 0, v_a_843_);
v___x_848_ = v_reuseFailAlloc_849_;
goto v_reusejp_847_;
}
v_reusejp_847_:
{
return v___x_848_;
}
}
}
else
{
lean_object* v_a_851_; lean_object* v___x_852_; lean_object* v___x_853_; lean_object* v___x_854_; 
v_a_851_ = lean_ctor_get(v___x_842_, 0);
lean_inc(v_a_851_);
lean_dec_ref_known(v___x_842_, 1);
v___x_852_ = lean_unsigned_to_nat(1u);
v___x_853_ = lean_array_fget_borrowed(v_a_835_, v___x_852_);
lean_inc(v___x_853_);
v___x_854_ = l_Lean_Json_getNat_x3f(v___x_853_);
if (lean_obj_tag(v___x_854_) == 0)
{
lean_object* v_a_855_; lean_object* v___x_857_; uint8_t v_isShared_858_; uint8_t v_isSharedCheck_862_; 
lean_dec(v_a_851_);
lean_dec(v_a_835_);
lean_dec_ref(v_bs_822_);
v_a_855_ = lean_ctor_get(v___x_854_, 0);
v_isSharedCheck_862_ = !lean_is_exclusive(v___x_854_);
if (v_isSharedCheck_862_ == 0)
{
v___x_857_ = v___x_854_;
v_isShared_858_ = v_isSharedCheck_862_;
goto v_resetjp_856_;
}
else
{
lean_inc(v_a_855_);
lean_dec(v___x_854_);
v___x_857_ = lean_box(0);
v_isShared_858_ = v_isSharedCheck_862_;
goto v_resetjp_856_;
}
v_resetjp_856_:
{
lean_object* v___x_860_; 
if (v_isShared_858_ == 0)
{
v___x_860_ = v___x_857_;
goto v_reusejp_859_;
}
else
{
lean_object* v_reuseFailAlloc_861_; 
v_reuseFailAlloc_861_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_861_, 0, v_a_855_);
v___x_860_ = v_reuseFailAlloc_861_;
goto v_reusejp_859_;
}
v_reusejp_859_:
{
return v___x_860_;
}
}
}
else
{
lean_object* v_a_863_; lean_object* v___x_864_; lean_object* v___x_865_; lean_object* v___x_866_; 
v_a_863_ = lean_ctor_get(v___x_854_, 0);
lean_inc(v_a_863_);
lean_dec_ref_known(v___x_854_, 1);
v___x_864_ = lean_unsigned_to_nat(2u);
v___x_865_ = lean_array_fget(v_a_835_, v___x_864_);
lean_dec(v_a_835_);
v___x_866_ = l_Lean_Json_getNat_x3f(v___x_865_);
if (lean_obj_tag(v___x_866_) == 0)
{
lean_object* v_a_867_; lean_object* v___x_869_; uint8_t v_isShared_870_; uint8_t v_isSharedCheck_874_; 
lean_dec(v_a_863_);
lean_dec(v_a_851_);
lean_dec_ref(v_bs_822_);
v_a_867_ = lean_ctor_get(v___x_866_, 0);
v_isSharedCheck_874_ = !lean_is_exclusive(v___x_866_);
if (v_isSharedCheck_874_ == 0)
{
v___x_869_ = v___x_866_;
v_isShared_870_ = v_isSharedCheck_874_;
goto v_resetjp_868_;
}
else
{
lean_inc(v_a_867_);
lean_dec(v___x_866_);
v___x_869_ = lean_box(0);
v_isShared_870_ = v_isSharedCheck_874_;
goto v_resetjp_868_;
}
v_resetjp_868_:
{
lean_object* v___x_872_; 
if (v_isShared_870_ == 0)
{
v___x_872_ = v___x_869_;
goto v_reusejp_871_;
}
else
{
lean_object* v_reuseFailAlloc_873_; 
v_reuseFailAlloc_873_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_873_, 0, v_a_867_);
v___x_872_ = v_reuseFailAlloc_873_;
goto v_reusejp_871_;
}
v_reusejp_871_:
{
return v___x_872_;
}
}
}
else
{
lean_object* v_a_875_; lean_object* v_bs_x27_876_; lean_object* v___x_877_; size_t v___x_878_; size_t v___x_879_; lean_object* v___x_880_; 
v_a_875_ = lean_ctor_get(v___x_866_, 0);
lean_inc(v_a_875_);
lean_dec_ref_known(v___x_866_, 1);
v_bs_x27_876_ = lean_array_uset(v_bs_822_, v_i_821_, v___x_840_);
v___x_877_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_877_, 0, v_a_851_);
lean_ctor_set(v___x_877_, 1, v_a_863_);
lean_ctor_set(v___x_877_, 2, v_a_875_);
v___x_878_ = ((size_t)1ULL);
v___x_879_ = lean_usize_add(v_i_821_, v___x_878_);
v___x_880_ = lean_array_uset(v_bs_x27_876_, v_i_821_, v___x_877_);
v_i_821_ = v___x_879_;
v_bs_822_ = v___x_880_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19___boxed(lean_object* v_sz_882_, lean_object* v_i_883_, lean_object* v_bs_884_){
_start:
{
size_t v_sz_boxed_885_; size_t v_i_boxed_886_; lean_object* v_res_887_; 
v_sz_boxed_885_ = lean_unbox_usize(v_sz_882_);
lean_dec(v_sz_882_);
v_i_boxed_886_ = lean_unbox_usize(v_i_883_);
lean_dec(v_i_883_);
v_res_887_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19(v_sz_boxed_885_, v_i_boxed_886_, v_bs_884_);
return v_res_887_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13(lean_object* v_x_888_){
_start:
{
if (lean_obj_tag(v_x_888_) == 4)
{
lean_object* v_elems_889_; size_t v_sz_890_; size_t v___x_891_; lean_object* v___x_892_; 
v_elems_889_ = lean_ctor_get(v_x_888_, 0);
lean_inc_ref(v_elems_889_);
lean_dec_ref_known(v_x_888_, 1);
v_sz_890_ = lean_array_size(v_elems_889_);
v___x_891_ = ((size_t)0ULL);
v___x_892_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13_spec__19(v_sz_890_, v___x_891_, v_elems_889_);
return v___x_892_;
}
else
{
lean_object* v___x_893_; lean_object* v___x_894_; lean_object* v___x_895_; lean_object* v___x_896_; lean_object* v___x_897_; lean_object* v___x_898_; lean_object* v___x_899_; 
v___x_893_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_894_ = lean_unsigned_to_nat(80u);
v___x_895_ = l_Lean_Json_pretty(v_x_888_, v___x_894_);
v___x_896_ = lean_string_append(v___x_893_, v___x_895_);
lean_dec_ref(v___x_895_);
v___x_897_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_898_ = lean_string_append(v___x_896_, v___x_897_);
v___x_899_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_899_, 0, v___x_898_);
return v___x_899_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6(lean_object* v_j_900_, lean_object* v_k_901_){
_start:
{
lean_object* v___x_902_; lean_object* v___x_903_; 
v___x_902_ = l_Lean_Json_getObjValD(v_j_900_, v_k_901_);
v___x_903_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6_spec__13(v___x_902_);
return v___x_903_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6___boxed(lean_object* v_j_904_, lean_object* v_k_905_){
_start:
{
lean_object* v_res_906_; 
v_res_906_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6(v_j_904_, v_k_905_);
lean_dec_ref(v_k_905_);
return v_res_906_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10(lean_object* v_j_909_, lean_object* v_key_910_){
_start:
{
lean_object* v___x_911_; 
v___x_911_ = l_Lean_Json_getObjVal_x3f(v_j_909_, v_key_910_);
if (lean_obj_tag(v___x_911_) == 0)
{
lean_object* v___x_912_; 
lean_dec_ref_known(v___x_911_, 1);
v___x_912_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___closed__0));
return v___x_912_;
}
else
{
lean_object* v_a_913_; lean_object* v___x_915_; uint8_t v_isShared_916_; uint8_t v_isSharedCheck_938_; 
v_a_913_ = lean_ctor_get(v___x_911_, 0);
v_isSharedCheck_938_ = !lean_is_exclusive(v___x_911_);
if (v_isSharedCheck_938_ == 0)
{
v___x_915_ = v___x_911_;
v_isShared_916_ = v_isSharedCheck_938_;
goto v_resetjp_914_;
}
else
{
lean_inc(v_a_913_);
lean_dec(v___x_911_);
v___x_915_ = lean_box(0);
v_isShared_916_ = v_isSharedCheck_938_;
goto v_resetjp_914_;
}
v_resetjp_914_:
{
if (lean_obj_tag(v_a_913_) == 0)
{
lean_object* v___x_917_; 
lean_del_object(v___x_915_);
v___x_917_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___closed__0));
return v___x_917_;
}
else
{
lean_object* v___x_918_; 
v___x_918_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0_spec__0(v_a_913_);
if (lean_obj_tag(v___x_918_) == 0)
{
lean_object* v_a_919_; lean_object* v___x_921_; uint8_t v_isShared_922_; uint8_t v_isSharedCheck_926_; 
lean_del_object(v___x_915_);
v_a_919_ = lean_ctor_get(v___x_918_, 0);
v_isSharedCheck_926_ = !lean_is_exclusive(v___x_918_);
if (v_isSharedCheck_926_ == 0)
{
v___x_921_ = v___x_918_;
v_isShared_922_ = v_isSharedCheck_926_;
goto v_resetjp_920_;
}
else
{
lean_inc(v_a_919_);
lean_dec(v___x_918_);
v___x_921_ = lean_box(0);
v_isShared_922_ = v_isSharedCheck_926_;
goto v_resetjp_920_;
}
v_resetjp_920_:
{
lean_object* v___x_924_; 
if (v_isShared_922_ == 0)
{
v___x_924_ = v___x_921_;
goto v_reusejp_923_;
}
else
{
lean_object* v_reuseFailAlloc_925_; 
v_reuseFailAlloc_925_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_925_, 0, v_a_919_);
v___x_924_ = v_reuseFailAlloc_925_;
goto v_reusejp_923_;
}
v_reusejp_923_:
{
return v___x_924_;
}
}
}
else
{
lean_object* v_a_927_; lean_object* v___x_929_; uint8_t v_isShared_930_; uint8_t v_isSharedCheck_937_; 
v_a_927_ = lean_ctor_get(v___x_918_, 0);
v_isSharedCheck_937_ = !lean_is_exclusive(v___x_918_);
if (v_isSharedCheck_937_ == 0)
{
v___x_929_ = v___x_918_;
v_isShared_930_ = v_isSharedCheck_937_;
goto v_resetjp_928_;
}
else
{
lean_inc(v_a_927_);
lean_dec(v___x_918_);
v___x_929_ = lean_box(0);
v_isShared_930_ = v_isSharedCheck_937_;
goto v_resetjp_928_;
}
v_resetjp_928_:
{
lean_object* v___x_932_; 
if (v_isShared_916_ == 0)
{
lean_ctor_set(v___x_915_, 0, v_a_927_);
v___x_932_ = v___x_915_;
goto v_reusejp_931_;
}
else
{
lean_object* v_reuseFailAlloc_936_; 
v_reuseFailAlloc_936_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_936_, 0, v_a_927_);
v___x_932_ = v_reuseFailAlloc_936_;
goto v_reusejp_931_;
}
v_reusejp_931_:
{
lean_object* v___x_934_; 
if (v_isShared_930_ == 0)
{
lean_ctor_set(v___x_929_, 0, v___x_932_);
v___x_934_ = v___x_929_;
goto v_reusejp_933_;
}
else
{
lean_object* v_reuseFailAlloc_935_; 
v_reuseFailAlloc_935_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_935_, 0, v___x_932_);
v___x_934_ = v_reuseFailAlloc_935_;
goto v_reusejp_933_;
}
v_reusejp_933_:
{
return v___x_934_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10___boxed(lean_object* v_j_939_, lean_object* v_key_940_){
_start:
{
lean_object* v_res_941_; 
v_res_941_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10(v_j_939_, v_key_940_);
lean_dec_ref(v_key_940_);
return v_res_941_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8(lean_object* v_j_947_, lean_object* v_k_948_){
_start:
{
lean_object* v___x_949_; lean_object* v___x_950_; lean_object* v___x_951_; 
v___x_949_ = l_Lean_Json_getObjValD(v_j_947_, v_k_948_);
v___x_950_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__0));
lean_inc(v___x_949_);
v___x_951_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4_spec__5(v___x_949_, v___x_950_);
if (lean_obj_tag(v___x_951_) == 0)
{
lean_object* v_a_952_; lean_object* v___x_954_; uint8_t v_isShared_955_; uint8_t v_isSharedCheck_959_; 
lean_dec(v___x_949_);
v_a_952_ = lean_ctor_get(v___x_951_, 0);
v_isSharedCheck_959_ = !lean_is_exclusive(v___x_951_);
if (v_isSharedCheck_959_ == 0)
{
v___x_954_ = v___x_951_;
v_isShared_955_ = v_isSharedCheck_959_;
goto v_resetjp_953_;
}
else
{
lean_inc(v_a_952_);
lean_dec(v___x_951_);
v___x_954_ = lean_box(0);
v_isShared_955_ = v_isSharedCheck_959_;
goto v_resetjp_953_;
}
v_resetjp_953_:
{
lean_object* v___x_957_; 
if (v_isShared_955_ == 0)
{
v___x_957_ = v___x_954_;
goto v_reusejp_956_;
}
else
{
lean_object* v_reuseFailAlloc_958_; 
v_reuseFailAlloc_958_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_958_, 0, v_a_952_);
v___x_957_ = v_reuseFailAlloc_958_;
goto v_reusejp_956_;
}
v_reusejp_956_:
{
return v___x_957_;
}
}
}
else
{
lean_object* v_a_960_; lean_object* v___x_962_; uint8_t v_isShared_963_; uint8_t v_isSharedCheck_1002_; 
v_a_960_ = lean_ctor_get(v___x_951_, 0);
v_isSharedCheck_1002_ = !lean_is_exclusive(v___x_951_);
if (v_isSharedCheck_1002_ == 0)
{
v___x_962_ = v___x_951_;
v_isShared_963_ = v_isSharedCheck_1002_;
goto v_resetjp_961_;
}
else
{
lean_inc(v_a_960_);
lean_dec(v___x_951_);
v___x_962_ = lean_box(0);
v_isShared_963_ = v_isSharedCheck_1002_;
goto v_resetjp_961_;
}
v_resetjp_961_:
{
if (lean_obj_tag(v_a_960_) == 1)
{
lean_object* v_val_964_; lean_object* v___x_966_; uint8_t v_isShared_967_; uint8_t v_isSharedCheck_974_; 
lean_dec(v___x_949_);
v_val_964_ = lean_ctor_get(v_a_960_, 0);
v_isSharedCheck_974_ = !lean_is_exclusive(v_a_960_);
if (v_isSharedCheck_974_ == 0)
{
v___x_966_ = v_a_960_;
v_isShared_967_ = v_isSharedCheck_974_;
goto v_resetjp_965_;
}
else
{
lean_inc(v_val_964_);
lean_dec(v_a_960_);
v___x_966_ = lean_box(0);
v_isShared_967_ = v_isSharedCheck_974_;
goto v_resetjp_965_;
}
v_resetjp_965_:
{
lean_object* v___x_969_; 
if (v_isShared_967_ == 0)
{
lean_ctor_set_tag(v___x_966_, 0);
v___x_969_ = v___x_966_;
goto v_reusejp_968_;
}
else
{
lean_object* v_reuseFailAlloc_973_; 
v_reuseFailAlloc_973_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_973_, 0, v_val_964_);
v___x_969_ = v_reuseFailAlloc_973_;
goto v_reusejp_968_;
}
v_reusejp_968_:
{
lean_object* v___x_971_; 
if (v_isShared_963_ == 0)
{
lean_ctor_set(v___x_962_, 0, v___x_969_);
v___x_971_ = v___x_962_;
goto v_reusejp_970_;
}
else
{
lean_object* v_reuseFailAlloc_972_; 
v_reuseFailAlloc_972_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_972_, 0, v___x_969_);
v___x_971_ = v_reuseFailAlloc_972_;
goto v_reusejp_970_;
}
v_reusejp_970_:
{
return v___x_971_;
}
}
}
}
else
{
lean_object* v___x_975_; lean_object* v___x_976_; 
lean_del_object(v___x_962_);
lean_dec(v_a_960_);
v___x_975_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__1));
v___x_976_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4_spec__5(v___x_949_, v___x_975_);
if (lean_obj_tag(v___x_976_) == 0)
{
lean_object* v_a_977_; lean_object* v___x_979_; uint8_t v_isShared_980_; uint8_t v_isSharedCheck_984_; 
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
lean_object* v_a_985_; lean_object* v___x_987_; uint8_t v_isShared_988_; uint8_t v_isSharedCheck_1001_; 
v_a_985_ = lean_ctor_get(v___x_976_, 0);
v_isSharedCheck_1001_ = !lean_is_exclusive(v___x_976_);
if (v_isSharedCheck_1001_ == 0)
{
v___x_987_ = v___x_976_;
v_isShared_988_ = v_isSharedCheck_1001_;
goto v_resetjp_986_;
}
else
{
lean_inc(v_a_985_);
lean_dec(v___x_976_);
v___x_987_ = lean_box(0);
v_isShared_988_ = v_isSharedCheck_1001_;
goto v_resetjp_986_;
}
v_resetjp_986_:
{
if (lean_obj_tag(v_a_985_) == 1)
{
lean_object* v_val_989_; lean_object* v___x_991_; uint8_t v_isShared_992_; uint8_t v_isSharedCheck_999_; 
v_val_989_ = lean_ctor_get(v_a_985_, 0);
v_isSharedCheck_999_ = !lean_is_exclusive(v_a_985_);
if (v_isSharedCheck_999_ == 0)
{
v___x_991_ = v_a_985_;
v_isShared_992_ = v_isSharedCheck_999_;
goto v_resetjp_990_;
}
else
{
lean_inc(v_val_989_);
lean_dec(v_a_985_);
v___x_991_ = lean_box(0);
v_isShared_992_ = v_isSharedCheck_999_;
goto v_resetjp_990_;
}
v_resetjp_990_:
{
lean_object* v___x_994_; 
if (v_isShared_992_ == 0)
{
v___x_994_ = v___x_991_;
goto v_reusejp_993_;
}
else
{
lean_object* v_reuseFailAlloc_998_; 
v_reuseFailAlloc_998_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_998_, 0, v_val_989_);
v___x_994_ = v_reuseFailAlloc_998_;
goto v_reusejp_993_;
}
v_reusejp_993_:
{
lean_object* v___x_996_; 
if (v_isShared_988_ == 0)
{
lean_ctor_set(v___x_987_, 0, v___x_994_);
v___x_996_ = v___x_987_;
goto v_reusejp_995_;
}
else
{
lean_object* v_reuseFailAlloc_997_; 
v_reuseFailAlloc_997_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_997_, 0, v___x_994_);
v___x_996_ = v_reuseFailAlloc_997_;
goto v_reusejp_995_;
}
v_reusejp_995_:
{
return v___x_996_;
}
}
}
}
else
{
lean_object* v___x_1000_; 
lean_del_object(v___x_987_);
lean_dec(v_a_985_);
v___x_1000_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__3));
return v___x_1000_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___boxed(lean_object* v_j_1003_, lean_object* v_k_1004_){
_start:
{
lean_object* v_res_1005_; 
v_res_1005_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8(v_j_1003_, v_k_1004_);
lean_dec_ref(v_k_1004_);
return v_res_1005_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11(size_t v_sz_1017_, size_t v_i_1018_, lean_object* v_bs_1019_){
_start:
{
uint8_t v___x_1020_; 
v___x_1020_ = lean_usize_dec_lt(v_i_1018_, v_sz_1017_);
if (v___x_1020_ == 0)
{
lean_object* v___x_1021_; 
v___x_1021_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1021_, 0, v_bs_1019_);
return v___x_1021_;
}
else
{
lean_object* v_v_1022_; lean_object* v___x_1023_; lean_object* v___x_1024_; 
v_v_1022_ = lean_array_uget_borrowed(v_bs_1019_, v_i_1018_);
v___x_1023_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__0));
lean_inc(v_v_1022_);
v___x_1024_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1023_);
if (lean_obj_tag(v___x_1024_) == 0)
{
lean_object* v_a_1025_; lean_object* v___x_1027_; uint8_t v_isShared_1028_; uint8_t v_isSharedCheck_1032_; 
lean_dec_ref(v_bs_1019_);
v_a_1025_ = lean_ctor_get(v___x_1024_, 0);
v_isSharedCheck_1032_ = !lean_is_exclusive(v___x_1024_);
if (v_isSharedCheck_1032_ == 0)
{
v___x_1027_ = v___x_1024_;
v_isShared_1028_ = v_isSharedCheck_1032_;
goto v_resetjp_1026_;
}
else
{
lean_inc(v_a_1025_);
lean_dec(v___x_1024_);
v___x_1027_ = lean_box(0);
v_isShared_1028_ = v_isSharedCheck_1032_;
goto v_resetjp_1026_;
}
v_resetjp_1026_:
{
lean_object* v___x_1030_; 
if (v_isShared_1028_ == 0)
{
v___x_1030_ = v___x_1027_;
goto v_reusejp_1029_;
}
else
{
lean_object* v_reuseFailAlloc_1031_; 
v_reuseFailAlloc_1031_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1031_, 0, v_a_1025_);
v___x_1030_ = v_reuseFailAlloc_1031_;
goto v_reusejp_1029_;
}
v_reusejp_1029_:
{
return v___x_1030_;
}
}
}
else
{
lean_object* v_a_1033_; lean_object* v___x_1034_; lean_object* v___x_1035_; 
v_a_1033_ = lean_ctor_get(v___x_1024_, 0);
lean_inc(v_a_1033_);
lean_dec_ref_known(v___x_1024_, 1);
v___x_1034_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1));
lean_inc(v_v_1022_);
v___x_1035_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1034_);
if (lean_obj_tag(v___x_1035_) == 0)
{
lean_object* v_a_1036_; lean_object* v___x_1038_; uint8_t v_isShared_1039_; uint8_t v_isSharedCheck_1043_; 
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1036_ = lean_ctor_get(v___x_1035_, 0);
v_isSharedCheck_1043_ = !lean_is_exclusive(v___x_1035_);
if (v_isSharedCheck_1043_ == 0)
{
v___x_1038_ = v___x_1035_;
v_isShared_1039_ = v_isSharedCheck_1043_;
goto v_resetjp_1037_;
}
else
{
lean_inc(v_a_1036_);
lean_dec(v___x_1035_);
v___x_1038_ = lean_box(0);
v_isShared_1039_ = v_isSharedCheck_1043_;
goto v_resetjp_1037_;
}
v_resetjp_1037_:
{
lean_object* v___x_1041_; 
if (v_isShared_1039_ == 0)
{
v___x_1041_ = v___x_1038_;
goto v_reusejp_1040_;
}
else
{
lean_object* v_reuseFailAlloc_1042_; 
v_reuseFailAlloc_1042_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1042_, 0, v_a_1036_);
v___x_1041_ = v_reuseFailAlloc_1042_;
goto v_reusejp_1040_;
}
v_reusejp_1040_:
{
return v___x_1041_;
}
}
}
else
{
lean_object* v_a_1044_; lean_object* v___x_1045_; lean_object* v___x_1046_; 
v_a_1044_ = lean_ctor_get(v___x_1035_, 0);
lean_inc(v_a_1044_);
lean_dec_ref_known(v___x_1035_, 1);
v___x_1045_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
lean_inc(v_v_1022_);
v___x_1046_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1045_);
if (lean_obj_tag(v___x_1046_) == 0)
{
lean_object* v_a_1047_; lean_object* v___x_1049_; uint8_t v_isShared_1050_; uint8_t v_isSharedCheck_1054_; 
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1047_ = lean_ctor_get(v___x_1046_, 0);
v_isSharedCheck_1054_ = !lean_is_exclusive(v___x_1046_);
if (v_isSharedCheck_1054_ == 0)
{
v___x_1049_ = v___x_1046_;
v_isShared_1050_ = v_isSharedCheck_1054_;
goto v_resetjp_1048_;
}
else
{
lean_inc(v_a_1047_);
lean_dec(v___x_1046_);
v___x_1049_ = lean_box(0);
v_isShared_1050_ = v_isSharedCheck_1054_;
goto v_resetjp_1048_;
}
v_resetjp_1048_:
{
lean_object* v___x_1052_; 
if (v_isShared_1050_ == 0)
{
v___x_1052_ = v___x_1049_;
goto v_reusejp_1051_;
}
else
{
lean_object* v_reuseFailAlloc_1053_; 
v_reuseFailAlloc_1053_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1053_, 0, v_a_1047_);
v___x_1052_ = v_reuseFailAlloc_1053_;
goto v_reusejp_1051_;
}
v_reusejp_1051_:
{
return v___x_1052_;
}
}
}
else
{
lean_object* v_a_1055_; lean_object* v___x_1056_; lean_object* v___x_1057_; 
v_a_1055_ = lean_ctor_get(v___x_1046_, 0);
lean_inc(v_a_1055_);
lean_dec_ref_known(v___x_1046_, 1);
v___x_1056_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__2));
lean_inc(v_v_1022_);
v___x_1057_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1056_);
if (lean_obj_tag(v___x_1057_) == 0)
{
lean_object* v_a_1058_; lean_object* v___x_1060_; uint8_t v_isShared_1061_; uint8_t v_isSharedCheck_1065_; 
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1058_ = lean_ctor_get(v___x_1057_, 0);
v_isSharedCheck_1065_ = !lean_is_exclusive(v___x_1057_);
if (v_isSharedCheck_1065_ == 0)
{
v___x_1060_ = v___x_1057_;
v_isShared_1061_ = v_isSharedCheck_1065_;
goto v_resetjp_1059_;
}
else
{
lean_inc(v_a_1058_);
lean_dec(v___x_1057_);
v___x_1060_ = lean_box(0);
v_isShared_1061_ = v_isSharedCheck_1065_;
goto v_resetjp_1059_;
}
v_resetjp_1059_:
{
lean_object* v___x_1063_; 
if (v_isShared_1061_ == 0)
{
v___x_1063_ = v___x_1060_;
goto v_reusejp_1062_;
}
else
{
lean_object* v_reuseFailAlloc_1064_; 
v_reuseFailAlloc_1064_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1064_, 0, v_a_1058_);
v___x_1063_ = v_reuseFailAlloc_1064_;
goto v_reusejp_1062_;
}
v_reusejp_1062_:
{
return v___x_1063_;
}
}
}
else
{
lean_object* v_a_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; 
v_a_1066_ = lean_ctor_get(v___x_1057_, 0);
lean_inc(v_a_1066_);
lean_dec_ref_known(v___x_1057_, 1);
v___x_1067_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
lean_inc(v_v_1022_);
v___x_1068_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1067_);
if (lean_obj_tag(v___x_1068_) == 0)
{
lean_object* v_a_1069_; lean_object* v___x_1071_; uint8_t v_isShared_1072_; uint8_t v_isSharedCheck_1076_; 
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1069_ = lean_ctor_get(v___x_1068_, 0);
v_isSharedCheck_1076_ = !lean_is_exclusive(v___x_1068_);
if (v_isSharedCheck_1076_ == 0)
{
v___x_1071_ = v___x_1068_;
v_isShared_1072_ = v_isSharedCheck_1076_;
goto v_resetjp_1070_;
}
else
{
lean_inc(v_a_1069_);
lean_dec(v___x_1068_);
v___x_1071_ = lean_box(0);
v_isShared_1072_ = v_isSharedCheck_1076_;
goto v_resetjp_1070_;
}
v_resetjp_1070_:
{
lean_object* v___x_1074_; 
if (v_isShared_1072_ == 0)
{
v___x_1074_ = v___x_1071_;
goto v_reusejp_1073_;
}
else
{
lean_object* v_reuseFailAlloc_1075_; 
v_reuseFailAlloc_1075_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1075_, 0, v_a_1069_);
v___x_1074_ = v_reuseFailAlloc_1075_;
goto v_reusejp_1073_;
}
v_reusejp_1073_:
{
return v___x_1074_;
}
}
}
else
{
lean_object* v_a_1077_; lean_object* v___x_1078_; lean_object* v___x_1079_; 
v_a_1077_ = lean_ctor_get(v___x_1068_, 0);
lean_inc(v_a_1077_);
lean_dec_ref_known(v___x_1068_, 1);
v___x_1078_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__3));
lean_inc(v_v_1022_);
v___x_1079_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1078_);
if (lean_obj_tag(v___x_1079_) == 0)
{
lean_object* v_a_1080_; lean_object* v___x_1082_; uint8_t v_isShared_1083_; uint8_t v_isSharedCheck_1087_; 
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1080_ = lean_ctor_get(v___x_1079_, 0);
v_isSharedCheck_1087_ = !lean_is_exclusive(v___x_1079_);
if (v_isSharedCheck_1087_ == 0)
{
v___x_1082_ = v___x_1079_;
v_isShared_1083_ = v_isSharedCheck_1087_;
goto v_resetjp_1081_;
}
else
{
lean_inc(v_a_1080_);
lean_dec(v___x_1079_);
v___x_1082_ = lean_box(0);
v_isShared_1083_ = v_isSharedCheck_1087_;
goto v_resetjp_1081_;
}
v_resetjp_1081_:
{
lean_object* v___x_1085_; 
if (v_isShared_1083_ == 0)
{
v___x_1085_ = v___x_1082_;
goto v_reusejp_1084_;
}
else
{
lean_object* v_reuseFailAlloc_1086_; 
v_reuseFailAlloc_1086_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1086_, 0, v_a_1080_);
v___x_1085_ = v_reuseFailAlloc_1086_;
goto v_reusejp_1084_;
}
v_reusejp_1084_:
{
return v___x_1085_;
}
}
}
else
{
lean_object* v_a_1088_; lean_object* v___x_1089_; lean_object* v___x_1090_; 
v_a_1088_ = lean_ctor_get(v___x_1079_, 0);
lean_inc(v_a_1088_);
lean_dec_ref_known(v___x_1079_, 1);
v___x_1089_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__4));
lean_inc(v_v_1022_);
v___x_1090_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__6(v_v_1022_, v___x_1089_);
if (lean_obj_tag(v___x_1090_) == 0)
{
lean_object* v_a_1091_; lean_object* v___x_1093_; uint8_t v_isShared_1094_; uint8_t v_isSharedCheck_1098_; 
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1091_ = lean_ctor_get(v___x_1090_, 0);
v_isSharedCheck_1098_ = !lean_is_exclusive(v___x_1090_);
if (v_isSharedCheck_1098_ == 0)
{
v___x_1093_ = v___x_1090_;
v_isShared_1094_ = v_isSharedCheck_1098_;
goto v_resetjp_1092_;
}
else
{
lean_inc(v_a_1091_);
lean_dec(v___x_1090_);
v___x_1093_ = lean_box(0);
v_isShared_1094_ = v_isSharedCheck_1098_;
goto v_resetjp_1092_;
}
v_resetjp_1092_:
{
lean_object* v___x_1096_; 
if (v_isShared_1094_ == 0)
{
v___x_1096_ = v___x_1093_;
goto v_reusejp_1095_;
}
else
{
lean_object* v_reuseFailAlloc_1097_; 
v_reuseFailAlloc_1097_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1097_, 0, v_a_1091_);
v___x_1096_ = v_reuseFailAlloc_1097_;
goto v_reusejp_1095_;
}
v_reusejp_1095_:
{
return v___x_1096_;
}
}
}
else
{
lean_object* v_a_1099_; lean_object* v___x_1100_; lean_object* v___x_1101_; 
v_a_1099_ = lean_ctor_get(v___x_1090_, 0);
lean_inc(v_a_1099_);
lean_dec_ref_known(v___x_1090_, 1);
v___x_1100_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
lean_inc(v_v_1022_);
v___x_1101_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__7(v_v_1022_, v___x_1100_);
if (lean_obj_tag(v___x_1101_) == 0)
{
lean_object* v_a_1102_; lean_object* v___x_1104_; uint8_t v_isShared_1105_; uint8_t v_isSharedCheck_1109_; 
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1102_ = lean_ctor_get(v___x_1101_, 0);
v_isSharedCheck_1109_ = !lean_is_exclusive(v___x_1101_);
if (v_isSharedCheck_1109_ == 0)
{
v___x_1104_ = v___x_1101_;
v_isShared_1105_ = v_isSharedCheck_1109_;
goto v_resetjp_1103_;
}
else
{
lean_inc(v_a_1102_);
lean_dec(v___x_1101_);
v___x_1104_ = lean_box(0);
v_isShared_1105_ = v_isSharedCheck_1109_;
goto v_resetjp_1103_;
}
v_resetjp_1103_:
{
lean_object* v___x_1107_; 
if (v_isShared_1105_ == 0)
{
v___x_1107_ = v___x_1104_;
goto v_reusejp_1106_;
}
else
{
lean_object* v_reuseFailAlloc_1108_; 
v_reuseFailAlloc_1108_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1108_, 0, v_a_1102_);
v___x_1107_ = v_reuseFailAlloc_1108_;
goto v_reusejp_1106_;
}
v_reusejp_1106_:
{
return v___x_1107_;
}
}
}
else
{
lean_object* v_a_1110_; lean_object* v___x_1111_; lean_object* v___x_1112_; 
v_a_1110_ = lean_ctor_get(v___x_1101_, 0);
lean_inc(v_a_1110_);
lean_dec_ref_known(v___x_1101_, 1);
v___x_1111_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__5));
lean_inc(v_v_1022_);
v___x_1112_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_v_1022_, v___x_1111_);
if (lean_obj_tag(v___x_1112_) == 0)
{
lean_object* v_a_1113_; lean_object* v___x_1115_; uint8_t v_isShared_1116_; uint8_t v_isSharedCheck_1120_; 
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1113_ = lean_ctor_get(v___x_1112_, 0);
v_isSharedCheck_1120_ = !lean_is_exclusive(v___x_1112_);
if (v_isSharedCheck_1120_ == 0)
{
v___x_1115_ = v___x_1112_;
v_isShared_1116_ = v_isSharedCheck_1120_;
goto v_resetjp_1114_;
}
else
{
lean_inc(v_a_1113_);
lean_dec(v___x_1112_);
v___x_1115_ = lean_box(0);
v_isShared_1116_ = v_isSharedCheck_1120_;
goto v_resetjp_1114_;
}
v_resetjp_1114_:
{
lean_object* v___x_1118_; 
if (v_isShared_1116_ == 0)
{
v___x_1118_ = v___x_1115_;
goto v_reusejp_1117_;
}
else
{
lean_object* v_reuseFailAlloc_1119_; 
v_reuseFailAlloc_1119_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1119_, 0, v_a_1113_);
v___x_1118_ = v_reuseFailAlloc_1119_;
goto v_reusejp_1117_;
}
v_reusejp_1117_:
{
return v___x_1118_;
}
}
}
else
{
lean_object* v_a_1121_; lean_object* v___x_1122_; lean_object* v___x_1123_; 
v_a_1121_ = lean_ctor_get(v___x_1112_, 0);
lean_inc(v_a_1121_);
lean_dec_ref_known(v___x_1112_, 1);
v___x_1122_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2));
lean_inc(v_v_1022_);
v___x_1123_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1022_, v___x_1122_);
if (lean_obj_tag(v___x_1123_) == 0)
{
lean_object* v_a_1124_; lean_object* v___x_1126_; uint8_t v_isShared_1127_; uint8_t v_isSharedCheck_1131_; 
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1124_ = lean_ctor_get(v___x_1123_, 0);
v_isSharedCheck_1131_ = !lean_is_exclusive(v___x_1123_);
if (v_isSharedCheck_1131_ == 0)
{
v___x_1126_ = v___x_1123_;
v_isShared_1127_ = v_isSharedCheck_1131_;
goto v_resetjp_1125_;
}
else
{
lean_inc(v_a_1124_);
lean_dec(v___x_1123_);
v___x_1126_ = lean_box(0);
v_isShared_1127_ = v_isSharedCheck_1131_;
goto v_resetjp_1125_;
}
v_resetjp_1125_:
{
lean_object* v___x_1129_; 
if (v_isShared_1127_ == 0)
{
v___x_1129_ = v___x_1126_;
goto v_reusejp_1128_;
}
else
{
lean_object* v_reuseFailAlloc_1130_; 
v_reuseFailAlloc_1130_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1130_, 0, v_a_1124_);
v___x_1129_ = v_reuseFailAlloc_1130_;
goto v_reusejp_1128_;
}
v_reusejp_1128_:
{
return v___x_1129_;
}
}
}
else
{
lean_object* v_a_1132_; lean_object* v___x_1133_; lean_object* v___x_1134_; 
v_a_1132_ = lean_ctor_get(v___x_1123_, 0);
lean_inc(v_a_1132_);
lean_dec_ref_known(v___x_1123_, 1);
v___x_1133_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__6));
lean_inc(v_v_1022_);
v___x_1134_ = l_Lean_Json_getObjVal_x3f(v_v_1022_, v___x_1133_);
if (lean_obj_tag(v___x_1134_) == 0)
{
lean_object* v_a_1135_; lean_object* v___x_1137_; uint8_t v_isShared_1138_; uint8_t v_isSharedCheck_1142_; 
lean_dec(v_a_1132_);
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1135_ = lean_ctor_get(v___x_1134_, 0);
v_isSharedCheck_1142_ = !lean_is_exclusive(v___x_1134_);
if (v_isSharedCheck_1142_ == 0)
{
v___x_1137_ = v___x_1134_;
v_isShared_1138_ = v_isSharedCheck_1142_;
goto v_resetjp_1136_;
}
else
{
lean_inc(v_a_1135_);
lean_dec(v___x_1134_);
v___x_1137_ = lean_box(0);
v_isShared_1138_ = v_isSharedCheck_1142_;
goto v_resetjp_1136_;
}
v_resetjp_1136_:
{
lean_object* v___x_1140_; 
if (v_isShared_1138_ == 0)
{
v___x_1140_ = v___x_1137_;
goto v_reusejp_1139_;
}
else
{
lean_object* v_reuseFailAlloc_1141_; 
v_reuseFailAlloc_1141_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1141_, 0, v_a_1135_);
v___x_1140_ = v_reuseFailAlloc_1141_;
goto v_reusejp_1139_;
}
v_reusejp_1139_:
{
return v___x_1140_;
}
}
}
else
{
lean_object* v_a_1143_; lean_object* v___x_1144_; lean_object* v___x_1145_; 
v_a_1143_ = lean_ctor_get(v___x_1134_, 0);
lean_inc(v_a_1143_);
lean_dec_ref_known(v___x_1134_, 1);
v___x_1144_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__7));
lean_inc(v_v_1022_);
v___x_1145_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8(v_v_1022_, v___x_1144_);
if (lean_obj_tag(v___x_1145_) == 0)
{
lean_object* v_a_1146_; lean_object* v___x_1148_; uint8_t v_isShared_1149_; uint8_t v_isSharedCheck_1153_; 
lean_dec(v_a_1143_);
lean_dec(v_a_1132_);
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1146_ = lean_ctor_get(v___x_1145_, 0);
v_isSharedCheck_1153_ = !lean_is_exclusive(v___x_1145_);
if (v_isSharedCheck_1153_ == 0)
{
v___x_1148_ = v___x_1145_;
v_isShared_1149_ = v_isSharedCheck_1153_;
goto v_resetjp_1147_;
}
else
{
lean_inc(v_a_1146_);
lean_dec(v___x_1145_);
v___x_1148_ = lean_box(0);
v_isShared_1149_ = v_isSharedCheck_1153_;
goto v_resetjp_1147_;
}
v_resetjp_1147_:
{
lean_object* v___x_1151_; 
if (v_isShared_1149_ == 0)
{
v___x_1151_ = v___x_1148_;
goto v_reusejp_1150_;
}
else
{
lean_object* v_reuseFailAlloc_1152_; 
v_reuseFailAlloc_1152_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1152_, 0, v_a_1146_);
v___x_1151_ = v_reuseFailAlloc_1152_;
goto v_reusejp_1150_;
}
v_reusejp_1150_:
{
return v___x_1151_;
}
}
}
else
{
lean_object* v_a_1154_; lean_object* v___x_1155_; uint8_t v___x_1156_; lean_object* v___x_1157_; 
v_a_1154_ = lean_ctor_get(v___x_1145_, 0);
lean_inc(v_a_1154_);
lean_dec_ref_known(v___x_1145_, 1);
v___x_1155_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__8));
v___x_1156_ = 0;
lean_inc(v_v_1022_);
v___x_1157_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9(v_v_1022_, v___x_1155_, v___x_1156_);
if (lean_obj_tag(v___x_1157_) == 0)
{
lean_object* v_a_1158_; lean_object* v___x_1160_; uint8_t v_isShared_1161_; uint8_t v_isSharedCheck_1165_; 
lean_dec(v_a_1154_);
lean_dec(v_a_1143_);
lean_dec(v_a_1132_);
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1158_ = lean_ctor_get(v___x_1157_, 0);
v_isSharedCheck_1165_ = !lean_is_exclusive(v___x_1157_);
if (v_isSharedCheck_1165_ == 0)
{
v___x_1160_ = v___x_1157_;
v_isShared_1161_ = v_isSharedCheck_1165_;
goto v_resetjp_1159_;
}
else
{
lean_inc(v_a_1158_);
lean_dec(v___x_1157_);
v___x_1160_ = lean_box(0);
v_isShared_1161_ = v_isSharedCheck_1165_;
goto v_resetjp_1159_;
}
v_resetjp_1159_:
{
lean_object* v___x_1163_; 
if (v_isShared_1161_ == 0)
{
v___x_1163_ = v___x_1160_;
goto v_reusejp_1162_;
}
else
{
lean_object* v_reuseFailAlloc_1164_; 
v_reuseFailAlloc_1164_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1164_, 0, v_a_1158_);
v___x_1163_ = v_reuseFailAlloc_1164_;
goto v_reusejp_1162_;
}
v_reusejp_1162_:
{
return v___x_1163_;
}
}
}
else
{
lean_object* v_a_1166_; lean_object* v___x_1167_; lean_object* v___x_1168_; 
v_a_1166_ = lean_ctor_get(v___x_1157_, 0);
lean_inc(v_a_1166_);
lean_dec_ref_known(v___x_1157_, 1);
v___x_1167_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
lean_inc(v_v_1022_);
v___x_1168_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10(v_v_1022_, v___x_1167_);
if (lean_obj_tag(v___x_1168_) == 0)
{
lean_object* v_a_1169_; lean_object* v___x_1171_; uint8_t v_isShared_1172_; uint8_t v_isSharedCheck_1176_; 
lean_dec(v_a_1166_);
lean_dec(v_a_1154_);
lean_dec(v_a_1143_);
lean_dec(v_a_1132_);
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1169_ = lean_ctor_get(v___x_1168_, 0);
v_isSharedCheck_1176_ = !lean_is_exclusive(v___x_1168_);
if (v_isSharedCheck_1176_ == 0)
{
v___x_1171_ = v___x_1168_;
v_isShared_1172_ = v_isSharedCheck_1176_;
goto v_resetjp_1170_;
}
else
{
lean_inc(v_a_1169_);
lean_dec(v___x_1168_);
v___x_1171_ = lean_box(0);
v_isShared_1172_ = v_isSharedCheck_1176_;
goto v_resetjp_1170_;
}
v_resetjp_1170_:
{
lean_object* v___x_1174_; 
if (v_isShared_1172_ == 0)
{
v___x_1174_ = v___x_1171_;
goto v_reusejp_1173_;
}
else
{
lean_object* v_reuseFailAlloc_1175_; 
v_reuseFailAlloc_1175_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1175_, 0, v_a_1169_);
v___x_1174_ = v_reuseFailAlloc_1175_;
goto v_reusejp_1173_;
}
v_reusejp_1173_:
{
return v___x_1174_;
}
}
}
else
{
lean_object* v_a_1177_; lean_object* v___x_1178_; lean_object* v___x_1179_; 
v_a_1177_ = lean_ctor_get(v___x_1168_, 0);
lean_inc(v_a_1177_);
lean_dec_ref_known(v___x_1168_, 1);
v___x_1178_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__10));
lean_inc(v_v_1022_);
v___x_1179_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__9(v_v_1022_, v___x_1178_, v___x_1020_);
if (lean_obj_tag(v___x_1179_) == 0)
{
lean_object* v_a_1180_; lean_object* v___x_1182_; uint8_t v_isShared_1183_; uint8_t v_isSharedCheck_1187_; 
lean_dec(v_a_1177_);
lean_dec(v_a_1166_);
lean_dec(v_a_1154_);
lean_dec(v_a_1143_);
lean_dec(v_a_1132_);
lean_dec(v_a_1121_);
lean_dec(v_a_1110_);
lean_dec(v_a_1099_);
lean_dec(v_a_1088_);
lean_dec(v_a_1077_);
lean_dec(v_a_1066_);
lean_dec(v_a_1055_);
lean_dec(v_a_1044_);
lean_dec(v_a_1033_);
lean_dec_ref(v_bs_1019_);
v_a_1180_ = lean_ctor_get(v___x_1179_, 0);
v_isSharedCheck_1187_ = !lean_is_exclusive(v___x_1179_);
if (v_isSharedCheck_1187_ == 0)
{
v___x_1182_ = v___x_1179_;
v_isShared_1183_ = v_isSharedCheck_1187_;
goto v_resetjp_1181_;
}
else
{
lean_inc(v_a_1180_);
lean_dec(v___x_1179_);
v___x_1182_ = lean_box(0);
v_isShared_1183_ = v_isSharedCheck_1187_;
goto v_resetjp_1181_;
}
v_resetjp_1181_:
{
lean_object* v___x_1185_; 
if (v_isShared_1183_ == 0)
{
v___x_1185_ = v___x_1182_;
goto v_reusejp_1184_;
}
else
{
lean_object* v_reuseFailAlloc_1186_; 
v_reuseFailAlloc_1186_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1186_, 0, v_a_1180_);
v___x_1185_ = v_reuseFailAlloc_1186_;
goto v_reusejp_1184_;
}
v_reusejp_1184_:
{
return v___x_1185_;
}
}
}
else
{
lean_object* v_a_1188_; lean_object* v___x_1189_; lean_object* v_bs_x27_1190_; lean_object* v___x_1191_; uint8_t v___x_1192_; uint8_t v___x_1193_; size_t v___x_1194_; size_t v___x_1195_; lean_object* v___x_1196_; 
v_a_1188_ = lean_ctor_get(v___x_1179_, 0);
lean_inc(v_a_1188_);
lean_dec_ref_known(v___x_1179_, 1);
v___x_1189_ = lean_unsigned_to_nat(0u);
v_bs_x27_1190_ = lean_array_uset(v_bs_1019_, v_i_1018_, v___x_1189_);
v___x_1191_ = lean_alloc_ctor(0, 13, 2);
lean_ctor_set(v___x_1191_, 0, v_a_1033_);
lean_ctor_set(v___x_1191_, 1, v_a_1044_);
lean_ctor_set(v___x_1191_, 2, v_a_1055_);
lean_ctor_set(v___x_1191_, 3, v_a_1066_);
lean_ctor_set(v___x_1191_, 4, v_a_1077_);
lean_ctor_set(v___x_1191_, 5, v_a_1088_);
lean_ctor_set(v___x_1191_, 6, v_a_1099_);
lean_ctor_set(v___x_1191_, 7, v_a_1110_);
lean_ctor_set(v___x_1191_, 8, v_a_1121_);
lean_ctor_set(v___x_1191_, 9, v_a_1132_);
lean_ctor_set(v___x_1191_, 10, v_a_1143_);
lean_ctor_set(v___x_1191_, 11, v_a_1154_);
lean_ctor_set(v___x_1191_, 12, v_a_1177_);
v___x_1192_ = lean_unbox(v_a_1166_);
lean_dec(v_a_1166_);
lean_ctor_set_uint8(v___x_1191_, sizeof(void*)*13, v___x_1192_);
v___x_1193_ = lean_unbox(v_a_1188_);
lean_dec(v_a_1188_);
lean_ctor_set_uint8(v___x_1191_, sizeof(void*)*13 + 1, v___x_1193_);
v___x_1194_ = ((size_t)1ULL);
v___x_1195_ = lean_usize_add(v_i_1018_, v___x_1194_);
v___x_1196_ = lean_array_uset(v_bs_x27_1190_, v_i_1018_, v___x_1191_);
v_i_1018_ = v___x_1195_;
v_bs_1019_ = v___x_1196_;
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
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___boxed(lean_object* v_sz_1198_, lean_object* v_i_1199_, lean_object* v_bs_1200_){
_start:
{
size_t v_sz_boxed_1201_; size_t v_i_boxed_1202_; lean_object* v_res_1203_; 
v_sz_boxed_1201_ = lean_unbox_usize(v_sz_1198_);
lean_dec(v_sz_1198_);
v_i_boxed_1202_ = lean_unbox_usize(v_i_1199_);
lean_dec(v_i_1199_);
v_res_1203_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11(v_sz_boxed_1201_, v_i_boxed_1202_, v_bs_1200_);
return v_res_1203_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3(lean_object* v_x_1204_){
_start:
{
if (lean_obj_tag(v_x_1204_) == 4)
{
lean_object* v_elems_1205_; size_t v_sz_1206_; size_t v___x_1207_; lean_object* v___x_1208_; 
v_elems_1205_ = lean_ctor_get(v_x_1204_, 0);
lean_inc_ref(v_elems_1205_);
lean_dec_ref_known(v_x_1204_, 1);
v_sz_1206_ = lean_array_size(v_elems_1205_);
v___x_1207_ = ((size_t)0ULL);
v___x_1208_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11(v_sz_1206_, v___x_1207_, v_elems_1205_);
return v___x_1208_;
}
else
{
lean_object* v___x_1209_; lean_object* v___x_1210_; lean_object* v___x_1211_; lean_object* v___x_1212_; lean_object* v___x_1213_; lean_object* v___x_1214_; lean_object* v___x_1215_; 
v___x_1209_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_1210_ = lean_unsigned_to_nat(80u);
v___x_1211_ = l_Lean_Json_pretty(v_x_1204_, v___x_1210_);
v___x_1212_ = lean_string_append(v___x_1209_, v___x_1211_);
lean_dec_ref(v___x_1211_);
v___x_1213_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_1214_ = lean_string_append(v___x_1212_, v___x_1213_);
v___x_1215_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1215_, 0, v___x_1214_);
return v___x_1215_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1(lean_object* v_j_1216_, lean_object* v_k_1217_){
_start:
{
lean_object* v___x_1218_; lean_object* v___x_1219_; 
v___x_1218_ = l_Lean_Json_getObjValD(v_j_1216_, v_k_1217_);
v___x_1219_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3(v___x_1218_);
return v___x_1219_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1___boxed(lean_object* v_j_1220_, lean_object* v_k_1221_){
_start:
{
lean_object* v_res_1222_; 
v_res_1222_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1(v_j_1220_, v_k_1221_);
lean_dec_ref(v_k_1221_);
return v_res_1222_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0(lean_object* v_stdout_1223_){
_start:
{
lean_object* v___x_1225_; 
v___x_1225_ = l_IO_FS_Handle_readToEnd(v_stdout_1223_);
if (lean_obj_tag(v___x_1225_) == 0)
{
lean_object* v_a_1226_; lean_object* v___x_1228_; uint8_t v_isShared_1229_; uint8_t v_isSharedCheck_1233_; 
v_a_1226_ = lean_ctor_get(v___x_1225_, 0);
v_isSharedCheck_1233_ = !lean_is_exclusive(v___x_1225_);
if (v_isSharedCheck_1233_ == 0)
{
v___x_1228_ = v___x_1225_;
v_isShared_1229_ = v_isSharedCheck_1233_;
goto v_resetjp_1227_;
}
else
{
lean_inc(v_a_1226_);
lean_dec(v___x_1225_);
v___x_1228_ = lean_box(0);
v_isShared_1229_ = v_isSharedCheck_1233_;
goto v_resetjp_1227_;
}
v_resetjp_1227_:
{
lean_object* v___x_1231_; 
if (v_isShared_1229_ == 0)
{
lean_ctor_set_tag(v___x_1228_, 1);
v___x_1231_ = v___x_1228_;
goto v_reusejp_1230_;
}
else
{
lean_object* v_reuseFailAlloc_1232_; 
v_reuseFailAlloc_1232_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1232_, 0, v_a_1226_);
v___x_1231_ = v_reuseFailAlloc_1232_;
goto v_reusejp_1230_;
}
v_reusejp_1230_:
{
return v___x_1231_;
}
}
}
else
{
lean_object* v_a_1234_; lean_object* v___x_1236_; uint8_t v_isShared_1237_; uint8_t v_isSharedCheck_1241_; 
v_a_1234_ = lean_ctor_get(v___x_1225_, 0);
v_isSharedCheck_1241_ = !lean_is_exclusive(v___x_1225_);
if (v_isSharedCheck_1241_ == 0)
{
v___x_1236_ = v___x_1225_;
v_isShared_1237_ = v_isSharedCheck_1241_;
goto v_resetjp_1235_;
}
else
{
lean_inc(v_a_1234_);
lean_dec(v___x_1225_);
v___x_1236_ = lean_box(0);
v_isShared_1237_ = v_isSharedCheck_1241_;
goto v_resetjp_1235_;
}
v_resetjp_1235_:
{
lean_object* v___x_1239_; 
if (v_isShared_1237_ == 0)
{
lean_ctor_set_tag(v___x_1236_, 0);
v___x_1239_ = v___x_1236_;
goto v_reusejp_1238_;
}
else
{
lean_object* v_reuseFailAlloc_1240_; 
v_reuseFailAlloc_1240_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1240_, 0, v_a_1234_);
v___x_1239_ = v_reuseFailAlloc_1240_;
goto v_reusejp_1238_;
}
v_reusejp_1238_:
{
return v___x_1239_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0___boxed(lean_object* v_stdout_1242_, lean_object* v___y_1243_){
_start:
{
lean_object* v_res_1244_; 
v_res_1244_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0(v_stdout_1242_);
lean_dec(v_stdout_1242_);
return v_res_1244_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10(size_t v_sz_1245_, size_t v_i_1246_, lean_object* v_bs_1247_){
_start:
{
uint8_t v___x_1248_; 
v___x_1248_ = lean_usize_dec_lt(v_i_1246_, v_sz_1245_);
if (v___x_1248_ == 0)
{
lean_object* v___x_1249_; 
v___x_1249_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1249_, 0, v_bs_1247_);
return v___x_1249_;
}
else
{
lean_object* v_v_1250_; lean_object* v___x_1251_; lean_object* v_bs_x27_1252_; size_t v___x_1253_; size_t v___x_1254_; lean_object* v___x_1255_; 
v_v_1250_ = lean_array_uget(v_bs_1247_, v_i_1246_);
v___x_1251_ = lean_unsigned_to_nat(0u);
v_bs_x27_1252_ = lean_array_uset(v_bs_1247_, v_i_1246_, v___x_1251_);
v___x_1253_ = ((size_t)1ULL);
v___x_1254_ = lean_usize_add(v_i_1246_, v___x_1253_);
v___x_1255_ = lean_array_uset(v_bs_x27_1252_, v_i_1246_, v_v_1250_);
v_i_1246_ = v___x_1254_;
v_bs_1247_ = v___x_1255_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10___boxed(lean_object* v_sz_1257_, lean_object* v_i_1258_, lean_object* v_bs_1259_){
_start:
{
size_t v_sz_boxed_1260_; size_t v_i_boxed_1261_; lean_object* v_res_1262_; 
v_sz_boxed_1260_ = lean_unbox_usize(v_sz_1257_);
lean_dec(v_sz_1257_);
v_i_boxed_1261_ = lean_unbox_usize(v_i_1258_);
lean_dec(v_i_1258_);
v_res_1262_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10(v_sz_boxed_1260_, v_i_boxed_1261_, v_bs_1259_);
return v_res_1262_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3(lean_object* v_x_1263_){
_start:
{
if (lean_obj_tag(v_x_1263_) == 4)
{
lean_object* v_elems_1264_; size_t v_sz_1265_; size_t v___x_1266_; lean_object* v___x_1267_; 
v_elems_1264_ = lean_ctor_get(v_x_1263_, 0);
lean_inc_ref(v_elems_1264_);
lean_dec_ref_known(v_x_1263_, 1);
v_sz_1265_ = lean_array_size(v_elems_1264_);
v___x_1266_ = ((size_t)0ULL);
v___x_1267_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3_spec__10(v_sz_1265_, v___x_1266_, v_elems_1264_);
return v___x_1267_;
}
else
{
lean_object* v___x_1268_; lean_object* v___x_1269_; lean_object* v___x_1270_; lean_object* v___x_1271_; lean_object* v___x_1272_; lean_object* v___x_1273_; lean_object* v___x_1274_; 
v___x_1268_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_1269_ = lean_unsigned_to_nat(80u);
v___x_1270_ = l_Lean_Json_pretty(v_x_1263_, v___x_1269_);
v___x_1271_ = lean_string_append(v___x_1268_, v___x_1270_);
lean_dec_ref(v___x_1270_);
v___x_1272_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_1273_ = lean_string_append(v___x_1271_, v___x_1272_);
v___x_1274_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1274_, 0, v___x_1273_);
return v___x_1274_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1(lean_object* v_j_1277_, lean_object* v_key_1278_){
_start:
{
lean_object* v___x_1279_; 
v___x_1279_ = l_Lean_Json_getObjVal_x3f(v_j_1277_, v_key_1278_);
if (lean_obj_tag(v___x_1279_) == 0)
{
lean_object* v___x_1280_; 
lean_dec_ref_known(v___x_1279_, 1);
v___x_1280_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___closed__0));
return v___x_1280_;
}
else
{
lean_object* v_a_1281_; lean_object* v___x_1283_; uint8_t v_isShared_1284_; uint8_t v_isSharedCheck_1306_; 
v_a_1281_ = lean_ctor_get(v___x_1279_, 0);
v_isSharedCheck_1306_ = !lean_is_exclusive(v___x_1279_);
if (v_isSharedCheck_1306_ == 0)
{
v___x_1283_ = v___x_1279_;
v_isShared_1284_ = v_isSharedCheck_1306_;
goto v_resetjp_1282_;
}
else
{
lean_inc(v_a_1281_);
lean_dec(v___x_1279_);
v___x_1283_ = lean_box(0);
v_isShared_1284_ = v_isSharedCheck_1306_;
goto v_resetjp_1282_;
}
v_resetjp_1282_:
{
if (lean_obj_tag(v_a_1281_) == 0)
{
lean_object* v___x_1285_; 
lean_del_object(v___x_1283_);
v___x_1285_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___closed__0));
return v___x_1285_;
}
else
{
lean_object* v___x_1286_; 
v___x_1286_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1_spec__3(v_a_1281_);
if (lean_obj_tag(v___x_1286_) == 0)
{
lean_object* v_a_1287_; lean_object* v___x_1289_; uint8_t v_isShared_1290_; uint8_t v_isSharedCheck_1294_; 
lean_del_object(v___x_1283_);
v_a_1287_ = lean_ctor_get(v___x_1286_, 0);
v_isSharedCheck_1294_ = !lean_is_exclusive(v___x_1286_);
if (v_isSharedCheck_1294_ == 0)
{
v___x_1289_ = v___x_1286_;
v_isShared_1290_ = v_isSharedCheck_1294_;
goto v_resetjp_1288_;
}
else
{
lean_inc(v_a_1287_);
lean_dec(v___x_1286_);
v___x_1289_ = lean_box(0);
v_isShared_1290_ = v_isSharedCheck_1294_;
goto v_resetjp_1288_;
}
v_resetjp_1288_:
{
lean_object* v___x_1292_; 
if (v_isShared_1290_ == 0)
{
v___x_1292_ = v___x_1289_;
goto v_reusejp_1291_;
}
else
{
lean_object* v_reuseFailAlloc_1293_; 
v_reuseFailAlloc_1293_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1293_, 0, v_a_1287_);
v___x_1292_ = v_reuseFailAlloc_1293_;
goto v_reusejp_1291_;
}
v_reusejp_1291_:
{
return v___x_1292_;
}
}
}
else
{
lean_object* v_a_1295_; lean_object* v___x_1297_; uint8_t v_isShared_1298_; uint8_t v_isSharedCheck_1305_; 
v_a_1295_ = lean_ctor_get(v___x_1286_, 0);
v_isSharedCheck_1305_ = !lean_is_exclusive(v___x_1286_);
if (v_isSharedCheck_1305_ == 0)
{
v___x_1297_ = v___x_1286_;
v_isShared_1298_ = v_isSharedCheck_1305_;
goto v_resetjp_1296_;
}
else
{
lean_inc(v_a_1295_);
lean_dec(v___x_1286_);
v___x_1297_ = lean_box(0);
v_isShared_1298_ = v_isSharedCheck_1305_;
goto v_resetjp_1296_;
}
v_resetjp_1296_:
{
lean_object* v___x_1300_; 
if (v_isShared_1284_ == 0)
{
lean_ctor_set(v___x_1283_, 0, v_a_1295_);
v___x_1300_ = v___x_1283_;
goto v_reusejp_1299_;
}
else
{
lean_object* v_reuseFailAlloc_1304_; 
v_reuseFailAlloc_1304_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1304_, 0, v_a_1295_);
v___x_1300_ = v_reuseFailAlloc_1304_;
goto v_reusejp_1299_;
}
v_reusejp_1299_:
{
lean_object* v___x_1302_; 
if (v_isShared_1298_ == 0)
{
lean_ctor_set(v___x_1297_, 0, v___x_1300_);
v___x_1302_ = v___x_1297_;
goto v_reusejp_1301_;
}
else
{
lean_object* v_reuseFailAlloc_1303_; 
v_reuseFailAlloc_1303_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1303_, 0, v___x_1300_);
v___x_1302_ = v_reuseFailAlloc_1303_;
goto v_reusejp_1301_;
}
v_reusejp_1301_:
{
return v___x_1302_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1___boxed(lean_object* v_j_1307_, lean_object* v_key_1308_){
_start:
{
lean_object* v_res_1309_; 
v_res_1309_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1(v_j_1307_, v_key_1308_);
lean_dec_ref(v_key_1308_);
return v_res_1309_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0(lean_object* v_j_1310_, lean_object* v_key_1311_, lean_object* v_default_1312_){
_start:
{
lean_object* v___x_1313_; 
v___x_1313_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0_spec__1(v_j_1310_, v_key_1311_);
if (lean_obj_tag(v___x_1313_) == 0)
{
lean_object* v_a_1314_; lean_object* v___x_1316_; uint8_t v_isShared_1317_; uint8_t v_isSharedCheck_1321_; 
lean_dec_ref(v_default_1312_);
v_a_1314_ = lean_ctor_get(v___x_1313_, 0);
v_isSharedCheck_1321_ = !lean_is_exclusive(v___x_1313_);
if (v_isSharedCheck_1321_ == 0)
{
v___x_1316_ = v___x_1313_;
v_isShared_1317_ = v_isSharedCheck_1321_;
goto v_resetjp_1315_;
}
else
{
lean_inc(v_a_1314_);
lean_dec(v___x_1313_);
v___x_1316_ = lean_box(0);
v_isShared_1317_ = v_isSharedCheck_1321_;
goto v_resetjp_1315_;
}
v_resetjp_1315_:
{
lean_object* v___x_1319_; 
if (v_isShared_1317_ == 0)
{
v___x_1319_ = v___x_1316_;
goto v_reusejp_1318_;
}
else
{
lean_object* v_reuseFailAlloc_1320_; 
v_reuseFailAlloc_1320_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1320_, 0, v_a_1314_);
v___x_1319_ = v_reuseFailAlloc_1320_;
goto v_reusejp_1318_;
}
v_reusejp_1318_:
{
return v___x_1319_;
}
}
}
else
{
lean_object* v_a_1322_; lean_object* v___x_1324_; uint8_t v_isShared_1325_; uint8_t v_isSharedCheck_1333_; 
v_a_1322_ = lean_ctor_get(v___x_1313_, 0);
v_isSharedCheck_1333_ = !lean_is_exclusive(v___x_1313_);
if (v_isSharedCheck_1333_ == 0)
{
v___x_1324_ = v___x_1313_;
v_isShared_1325_ = v_isSharedCheck_1333_;
goto v_resetjp_1323_;
}
else
{
lean_inc(v_a_1322_);
lean_dec(v___x_1313_);
v___x_1324_ = lean_box(0);
v_isShared_1325_ = v_isSharedCheck_1333_;
goto v_resetjp_1323_;
}
v_resetjp_1323_:
{
if (lean_obj_tag(v_a_1322_) == 0)
{
lean_object* v___x_1327_; 
if (v_isShared_1325_ == 0)
{
lean_ctor_set(v___x_1324_, 0, v_default_1312_);
v___x_1327_ = v___x_1324_;
goto v_reusejp_1326_;
}
else
{
lean_object* v_reuseFailAlloc_1328_; 
v_reuseFailAlloc_1328_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1328_, 0, v_default_1312_);
v___x_1327_ = v_reuseFailAlloc_1328_;
goto v_reusejp_1326_;
}
v_reusejp_1326_:
{
return v___x_1327_;
}
}
else
{
lean_object* v_val_1329_; lean_object* v___x_1331_; 
lean_dec_ref(v_default_1312_);
v_val_1329_ = lean_ctor_get(v_a_1322_, 0);
lean_inc(v_val_1329_);
lean_dec_ref_known(v_a_1322_, 1);
if (v_isShared_1325_ == 0)
{
lean_ctor_set(v___x_1324_, 0, v_val_1329_);
v___x_1331_ = v___x_1324_;
goto v_reusejp_1330_;
}
else
{
lean_object* v_reuseFailAlloc_1332_; 
v_reuseFailAlloc_1332_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1332_, 0, v_val_1329_);
v___x_1331_ = v_reuseFailAlloc_1332_;
goto v_reusejp_1330_;
}
v_reusejp_1330_:
{
return v___x_1331_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0___boxed(lean_object* v_j_1334_, lean_object* v_key_1335_, lean_object* v_default_1336_){
_start:
{
lean_object* v_res_1337_; 
v_res_1337_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0(v_j_1334_, v_key_1335_, v_default_1336_);
lean_dec_ref(v_key_1335_);
return v_res_1337_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0(lean_object* v_launch_1349_, lean_object* v_version_1350_, lean_object* v_generatorVersion_1351_, lean_object* v_ctx_1352_, lean_object* v_command_1353_, lean_object* v_input_1354_){
_start:
{
lean_object* v___y_1357_; lean_object* v___y_1361_; lean_object* v___y_1362_; uint32_t v___y_1363_; uint8_t v___y_1368_; lean_object* v___y_1369_; uint32_t v___y_1370_; lean_object* v___y_1371_; uint8_t v___y_1374_; lean_object* v___y_1375_; lean_object* v___y_1376_; uint32_t v___y_1377_; uint8_t v___y_1384_; lean_object* v___y_1385_; lean_object* v___y_1386_; uint32_t v___y_1387_; lean_object* v___y_1398_; lean_object* v___y_1399_; lean_object* v_a_1400_; lean_object* v___x_1407_; 
lean_inc_ref(v_ctx_1352_);
v___x_1407_ = lean_apply_2(v_launch_1349_, v_ctx_1352_, lean_box(0));
if (lean_obj_tag(v___x_1407_) == 0)
{
lean_object* v_a_1408_; lean_object* v___x_1410_; uint8_t v_isShared_1411_; uint8_t v_isSharedCheck_1599_; 
v_a_1408_ = lean_ctor_get(v___x_1407_, 0);
v_isSharedCheck_1599_ = !lean_is_exclusive(v___x_1407_);
if (v_isSharedCheck_1599_ == 0)
{
v___x_1410_ = v___x_1407_;
v_isShared_1411_ = v_isSharedCheck_1599_;
goto v_resetjp_1409_;
}
else
{
lean_inc(v_a_1408_);
lean_dec(v___x_1407_);
v___x_1410_ = lean_box(0);
v_isShared_1411_ = v_isSharedCheck_1599_;
goto v_resetjp_1409_;
}
v_resetjp_1409_:
{
if (lean_obj_tag(v_a_1408_) == 0)
{
lean_object* v_a_1412_; lean_object* v___x_1414_; uint8_t v_isShared_1415_; uint8_t v_isSharedCheck_1422_; 
lean_dec(v_input_1354_);
lean_dec_ref(v_command_1353_);
lean_dec_ref(v_ctx_1352_);
lean_dec_ref(v_generatorVersion_1351_);
lean_dec_ref(v_version_1350_);
v_a_1412_ = lean_ctor_get(v_a_1408_, 0);
v_isSharedCheck_1422_ = !lean_is_exclusive(v_a_1408_);
if (v_isSharedCheck_1422_ == 0)
{
v___x_1414_ = v_a_1408_;
v_isShared_1415_ = v_isSharedCheck_1422_;
goto v_resetjp_1413_;
}
else
{
lean_inc(v_a_1412_);
lean_dec(v_a_1408_);
v___x_1414_ = lean_box(0);
v_isShared_1415_ = v_isSharedCheck_1422_;
goto v_resetjp_1413_;
}
v_resetjp_1413_:
{
lean_object* v___x_1417_; 
if (v_isShared_1415_ == 0)
{
v___x_1417_ = v___x_1414_;
goto v_reusejp_1416_;
}
else
{
lean_object* v_reuseFailAlloc_1421_; 
v_reuseFailAlloc_1421_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1421_, 0, v_a_1412_);
v___x_1417_ = v_reuseFailAlloc_1421_;
goto v_reusejp_1416_;
}
v_reusejp_1416_:
{
lean_object* v___x_1419_; 
if (v_isShared_1411_ == 0)
{
lean_ctor_set(v___x_1410_, 0, v___x_1417_);
v___x_1419_ = v___x_1410_;
goto v_reusejp_1418_;
}
else
{
lean_object* v_reuseFailAlloc_1420_; 
v_reuseFailAlloc_1420_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1420_, 0, v___x_1417_);
v___x_1419_ = v_reuseFailAlloc_1420_;
goto v_reusejp_1418_;
}
v_reusejp_1418_:
{
return v___x_1419_;
}
}
}
}
else
{
lean_object* v_a_1423_; lean_object* v___x_1425_; uint8_t v_isShared_1426_; uint8_t v_isSharedCheck_1598_; 
lean_del_object(v___x_1410_);
v_a_1423_ = lean_ctor_get(v_a_1408_, 0);
v_isSharedCheck_1598_ = !lean_is_exclusive(v_a_1408_);
if (v_isSharedCheck_1598_ == 0)
{
v___x_1425_ = v_a_1408_;
v_isShared_1426_ = v_isSharedCheck_1598_;
goto v_resetjp_1424_;
}
else
{
lean_inc(v_a_1423_);
lean_dec(v_a_1408_);
v___x_1425_ = lean_box(0);
v_isShared_1426_ = v_isSharedCheck_1598_;
goto v_resetjp_1424_;
}
v_resetjp_1424_:
{
lean_object* v_fst_1427_; lean_object* v_snd_1428_; lean_object* v___x_1429_; lean_object* v_root_1430_; lean_object* v___x_1431_; lean_object* v___x_1432_; lean_object* v___x_1433_; uint8_t v___x_1434_; uint8_t v___x_1435_; lean_object* v___x_1436_; lean_object* v___x_1437_; 
v_fst_1427_ = lean_ctor_get(v_a_1423_, 0);
lean_inc_n(v_fst_1427_, 2);
v_snd_1428_ = lean_ctor_get(v_a_1423_, 1);
lean_inc(v_snd_1428_);
lean_dec(v_a_1423_);
v___x_1429_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4));
v_root_1430_ = lean_ctor_get(v_ctx_1352_, 1);
lean_inc_ref(v_command_1353_);
v___x_1431_ = lean_array_push(v_snd_1428_, v_command_1353_);
lean_inc_ref(v_root_1430_);
v___x_1432_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1432_, 0, v_root_1430_);
v___x_1433_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(v_ctx_1352_, v_version_1350_, v_generatorVersion_1351_);
lean_dec_ref(v_ctx_1352_);
v___x_1434_ = 1;
v___x_1435_ = 0;
v___x_1436_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_1436_, 0, v___x_1429_);
lean_ctor_set(v___x_1436_, 1, v_fst_1427_);
lean_ctor_set(v___x_1436_, 2, v___x_1431_);
lean_ctor_set(v___x_1436_, 3, v___x_1432_);
lean_ctor_set(v___x_1436_, 4, v___x_1433_);
lean_ctor_set_uint8(v___x_1436_, sizeof(void*)*5, v___x_1434_);
lean_ctor_set_uint8(v___x_1436_, sizeof(void*)*5 + 1, v___x_1435_);
v___x_1437_ = lean_io_process_spawn(v___x_1436_);
if (lean_obj_tag(v___x_1437_) == 0)
{
lean_object* v_a_1438_; lean_object* v___x_1439_; 
lean_del_object(v___x_1425_);
v_a_1438_ = lean_ctor_get(v___x_1437_, 0);
lean_inc(v_a_1438_);
lean_dec_ref_known(v___x_1437_, 1);
v___x_1439_ = lean_io_process_child_take_stdin(v___x_1429_, v_a_1438_);
if (lean_obj_tag(v___x_1439_) == 0)
{
lean_object* v_a_1440_; lean_object* v_fst_1441_; lean_object* v_snd_1442_; lean_object* v___y_1567_; lean_object* v___x_1568_; lean_object* v___x_1569_; 
v_a_1440_ = lean_ctor_get(v___x_1439_, 0);
lean_inc(v_a_1440_);
lean_dec_ref_known(v___x_1439_, 1);
v_fst_1441_ = lean_ctor_get(v_a_1440_, 0);
lean_inc(v_fst_1441_);
v_snd_1442_ = lean_ctor_get(v_a_1440_, 1);
lean_inc(v_snd_1442_);
lean_dec(v_a_1440_);
v___x_1568_ = l_Lean_Json_compress(v_input_1354_);
v___x_1569_ = lean_io_prim_handle_put_str(v_fst_1441_, v___x_1568_);
lean_dec_ref(v___x_1568_);
if (lean_obj_tag(v___x_1569_) == 0)
{
lean_object* v___x_1570_; 
lean_dec_ref_known(v___x_1569_, 1);
v___x_1570_ = lean_io_prim_handle_flush(v_fst_1441_);
lean_dec(v_fst_1441_);
v___y_1567_ = v___x_1570_;
goto v___jp_1566_;
}
else
{
lean_dec(v_fst_1441_);
v___y_1567_ = v___x_1569_;
goto v___jp_1566_;
}
v___jp_1443_:
{
lean_object* v_stdout_1444_; lean_object* v_stderr_1445_; lean_object* v___f_1446_; lean_object* v___x_1447_; lean_object* v___x_1448_; lean_object* v___x_1449_; 
v_stdout_1444_ = lean_ctor_get(v_snd_1442_, 1);
v_stderr_1445_ = lean_ctor_get(v_snd_1442_, 2);
lean_inc(v_stdout_1444_);
v___f_1446_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1446_, 0, v_stdout_1444_);
v___x_1447_ = lean_unsigned_to_nat(9u);
v___x_1448_ = lean_io_as_task(v___f_1446_, v___x_1447_);
v___x_1449_ = l_IO_FS_Handle_readToEnd(v_stderr_1445_);
if (lean_obj_tag(v___x_1449_) == 0)
{
lean_object* v_a_1450_; lean_object* v___x_1451_; lean_object* v___x_1452_; 
v_a_1450_ = lean_ctor_get(v___x_1449_, 0);
lean_inc(v_a_1450_);
lean_dec_ref_known(v___x_1449_, 1);
v___x_1451_ = lean_task_get_own(v___x_1448_);
v___x_1452_ = l_IO_ofExcept___at___00IO_Process_output_spec__0___redArg(v___x_1451_);
if (lean_obj_tag(v___x_1452_) == 0)
{
lean_object* v_a_1453_; lean_object* v___x_1454_; lean_object* v___x_1455_; 
v_a_1453_ = lean_ctor_get(v___x_1452_, 0);
lean_inc(v_a_1453_);
lean_dec_ref_known(v___x_1452_, 1);
v___x_1454_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5));
v___x_1455_ = lean_io_process_child_wait(v___x_1454_, v_snd_1442_);
lean_dec(v_snd_1442_);
if (lean_obj_tag(v___x_1455_) == 0)
{
lean_object* v_a_1456_; lean_object* v___x_1457_; lean_object* v___x_1458_; lean_object* v___x_1459_; uint32_t v___x_1460_; uint32_t v___x_1461_; uint8_t v___x_1462_; 
v_a_1456_ = lean_ctor_get(v___x_1455_, 0);
lean_inc(v_a_1456_);
lean_dec_ref_known(v___x_1455_, 1);
v___x_1457_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5));
v___x_1458_ = lean_string_append(v_fst_1427_, v___x_1457_);
v___x_1459_ = lean_string_append(v___x_1458_, v_command_1353_);
lean_dec_ref(v_command_1353_);
v___x_1460_ = 0;
v___x_1461_ = lean_unbox_uint32(v_a_1456_);
v___x_1462_ = lean_uint32_dec_eq(v___x_1461_, v___x_1460_);
if (v___x_1462_ == 0)
{
uint32_t v___x_1463_; uint32_t v___x_1464_; uint8_t v___x_1465_; 
lean_dec(v_a_1453_);
v___x_1463_ = 254;
v___x_1464_ = lean_unbox_uint32(v_a_1456_);
v___x_1465_ = lean_uint32_dec_eq(v___x_1464_, v___x_1463_);
if (v___x_1465_ == 0)
{
uint32_t v___x_1466_; uint32_t v___x_1467_; uint8_t v___x_1468_; 
v___x_1466_ = 255;
v___x_1467_ = lean_unbox_uint32(v_a_1456_);
v___x_1468_ = lean_uint32_dec_eq(v___x_1467_, v___x_1466_);
if (v___x_1468_ == 0)
{
uint32_t v___x_1469_; 
v___x_1469_ = lean_unbox_uint32(v_a_1456_);
lean_dec(v_a_1456_);
v___y_1374_ = v___x_1465_;
v___y_1375_ = v___x_1459_;
v___y_1376_ = v_a_1450_;
v___y_1377_ = v___x_1469_;
goto v___jp_1373_;
}
else
{
uint32_t v___x_1470_; 
v___x_1470_ = lean_unbox_uint32(v_a_1456_);
lean_dec(v_a_1456_);
v___y_1384_ = v___x_1465_;
v___y_1385_ = v___x_1459_;
v___y_1386_ = v_a_1450_;
v___y_1387_ = v___x_1470_;
goto v___jp_1383_;
}
}
else
{
uint32_t v___x_1471_; 
v___x_1471_ = lean_unbox_uint32(v_a_1456_);
lean_dec(v_a_1456_);
v___y_1384_ = v___x_1465_;
v___y_1385_ = v___x_1459_;
v___y_1386_ = v_a_1450_;
v___y_1387_ = v___x_1471_;
goto v___jp_1383_;
}
}
else
{
lean_object* v___x_1472_; 
lean_dec(v_a_1456_);
v___x_1472_ = l_Lean_Json_parse(v_a_1453_);
if (lean_obj_tag(v___x_1472_) == 0)
{
lean_object* v_a_1473_; 
v_a_1473_ = lean_ctor_get(v___x_1472_, 0);
lean_inc(v_a_1473_);
lean_dec_ref_known(v___x_1472_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1473_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1474_; lean_object* v___x_1475_; lean_object* v___x_1476_; 
v_a_1474_ = lean_ctor_get(v___x_1472_, 0);
lean_inc_n(v_a_1474_, 2);
lean_dec_ref_known(v___x_1472_, 1);
v___x_1475_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0));
v___x_1476_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__1(v_a_1474_, v___x_1475_);
if (lean_obj_tag(v___x_1476_) == 0)
{
lean_object* v_a_1477_; 
lean_dec(v_a_1474_);
v_a_1477_ = lean_ctor_get(v___x_1476_, 0);
lean_inc(v_a_1477_);
lean_dec_ref_known(v___x_1476_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1477_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1478_; lean_object* v___x_1479_; uint8_t v___x_1480_; 
v_a_1478_ = lean_ctor_get(v___x_1476_, 0);
lean_inc(v_a_1478_);
lean_dec_ref_known(v___x_1476_, 1);
v___x_1479_ = lean_unsigned_to_nat(1u);
v___x_1480_ = lean_nat_dec_eq(v_a_1478_, v___x_1479_);
lean_dec(v_a_1478_);
if (v___x_1480_ == 0)
{
lean_object* v___x_1481_; 
lean_dec(v_a_1474_);
v___x_1481_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__0));
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v___x_1481_;
goto v___jp_1397_;
}
else
{
lean_object* v___x_1482_; lean_object* v___x_1483_; 
v___x_1482_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__1));
lean_inc(v_a_1474_);
v___x_1483_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_a_1474_, v___x_1482_);
if (lean_obj_tag(v___x_1483_) == 0)
{
lean_object* v_a_1484_; 
lean_dec(v_a_1474_);
v_a_1484_ = lean_ctor_get(v___x_1483_, 0);
lean_inc(v_a_1484_);
lean_dec_ref_known(v___x_1483_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1484_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1485_; lean_object* v___x_1486_; lean_object* v___x_1487_; lean_object* v___x_1488_; lean_object* v___x_1489_; 
v_a_1485_ = lean_ctor_get(v___x_1483_, 0);
lean_inc(v_a_1485_);
lean_dec_ref_known(v___x_1483_, 1);
v___x_1486_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6));
v___x_1487_ = lean_unsigned_to_nat(0u);
v___x_1488_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__2));
lean_inc(v_a_1474_);
v___x_1489_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__0(v_a_1474_, v___x_1486_, v___x_1488_);
if (lean_obj_tag(v___x_1489_) == 0)
{
lean_object* v_a_1490_; 
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1490_ = lean_ctor_get(v___x_1489_, 0);
lean_inc(v_a_1490_);
lean_dec_ref_known(v___x_1489_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1490_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1491_; lean_object* v___x_1492_; lean_object* v___x_1493_; 
v_a_1491_ = lean_ctor_get(v___x_1489_, 0);
lean_inc(v_a_1491_);
lean_dec_ref_known(v___x_1489_, 1);
v___x_1492_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__3));
lean_inc(v_a_1474_);
v___x_1493_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_a_1474_, v___x_1492_);
if (lean_obj_tag(v___x_1493_) == 0)
{
lean_object* v_a_1494_; 
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1494_ = lean_ctor_get(v___x_1493_, 0);
lean_inc(v_a_1494_);
lean_dec_ref_known(v___x_1493_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1494_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1495_; lean_object* v___x_1496_; lean_object* v___x_1497_; 
v_a_1495_ = lean_ctor_get(v___x_1493_, 0);
lean_inc(v_a_1495_);
lean_dec_ref_known(v___x_1493_, 1);
v___x_1496_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__4));
lean_inc(v_a_1474_);
v___x_1497_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1(v_a_1474_, v___x_1496_);
if (lean_obj_tag(v___x_1497_) == 0)
{
lean_object* v_a_1498_; 
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1498_ = lean_ctor_get(v___x_1497_, 0);
lean_inc(v_a_1498_);
lean_dec_ref_known(v___x_1497_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1498_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1499_; lean_object* v___x_1500_; lean_object* v___x_1501_; 
v_a_1499_ = lean_ctor_get(v___x_1497_, 0);
lean_inc(v_a_1499_);
lean_dec_ref_known(v___x_1497_, 1);
v___x_1500_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__5));
lean_inc(v_a_1474_);
v___x_1501_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2(v_a_1474_, v___x_1500_);
if (lean_obj_tag(v___x_1501_) == 0)
{
lean_object* v_a_1502_; 
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1502_ = lean_ctor_get(v___x_1501_, 0);
lean_inc(v_a_1502_);
lean_dec_ref_known(v___x_1501_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1502_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1503_; lean_object* v___x_1504_; lean_object* v___x_1505_; 
v_a_1503_ = lean_ctor_get(v___x_1501_, 0);
lean_inc(v_a_1503_);
lean_dec_ref_known(v___x_1501_, 1);
v___x_1504_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__6));
lean_inc(v_a_1474_);
v___x_1505_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3(v_a_1474_, v___x_1504_);
if (lean_obj_tag(v___x_1505_) == 0)
{
lean_object* v_a_1506_; 
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1506_ = lean_ctor_get(v___x_1505_, 0);
lean_inc(v_a_1506_);
lean_dec_ref_known(v___x_1505_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1506_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1507_; lean_object* v___x_1508_; lean_object* v___x_1509_; 
v_a_1507_ = lean_ctor_get(v___x_1505_, 0);
lean_inc(v_a_1507_);
lean_dec_ref_known(v___x_1505_, 1);
v___x_1508_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__7));
lean_inc(v_a_1474_);
v___x_1509_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_a_1474_, v___x_1508_);
if (lean_obj_tag(v___x_1509_) == 0)
{
lean_object* v_a_1510_; 
lean_dec(v_a_1507_);
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1510_ = lean_ctor_get(v___x_1509_, 0);
lean_inc(v_a_1510_);
lean_dec_ref_known(v___x_1509_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1510_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1511_; lean_object* v___x_1512_; lean_object* v___x_1513_; 
v_a_1511_ = lean_ctor_get(v___x_1509_, 0);
lean_inc(v_a_1511_);
lean_dec_ref_known(v___x_1509_, 1);
v___x_1512_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
lean_inc(v_a_1474_);
v___x_1513_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4(v_a_1474_, v___x_1512_);
if (lean_obj_tag(v___x_1513_) == 0)
{
lean_object* v_a_1514_; 
lean_dec(v_a_1511_);
lean_dec(v_a_1507_);
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1514_ = lean_ctor_get(v___x_1513_, 0);
lean_inc(v_a_1514_);
lean_dec_ref_known(v___x_1513_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1514_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1515_; lean_object* v___x_1516_; lean_object* v___x_1517_; 
v_a_1515_ = lean_ctor_get(v___x_1513_, 0);
lean_inc(v_a_1515_);
lean_dec_ref_known(v___x_1513_, 1);
v___x_1516_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__8));
lean_inc(v_a_1474_);
v___x_1517_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5(v_a_1474_, v___x_1516_);
if (lean_obj_tag(v___x_1517_) == 0)
{
lean_object* v_a_1518_; 
lean_dec(v_a_1515_);
lean_dec(v_a_1511_);
lean_dec(v_a_1507_);
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1518_ = lean_ctor_get(v___x_1517_, 0);
lean_inc(v_a_1518_);
lean_dec_ref_known(v___x_1517_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1518_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1519_; lean_object* v___x_1520_; lean_object* v___x_1521_; 
v_a_1519_ = lean_ctor_get(v___x_1517_, 0);
lean_inc(v_a_1519_);
lean_dec_ref_known(v___x_1517_, 1);
v___x_1520_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__9));
lean_inc(v_a_1474_);
v___x_1521_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_a_1474_, v___x_1520_);
if (lean_obj_tag(v___x_1521_) == 0)
{
lean_object* v_a_1522_; 
lean_dec(v_a_1519_);
lean_dec(v_a_1515_);
lean_dec(v_a_1511_);
lean_dec(v_a_1507_);
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
lean_dec(v_a_1474_);
v_a_1522_ = lean_ctor_get(v___x_1521_, 0);
lean_inc(v_a_1522_);
lean_dec_ref_known(v___x_1521_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1522_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1523_; lean_object* v___x_1524_; lean_object* v___x_1525_; lean_object* v___x_1526_; 
v_a_1523_ = lean_ctor_get(v___x_1521_, 0);
lean_inc(v_a_1523_);
lean_dec_ref_known(v___x_1521_, 1);
v___x_1524_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4));
v___x_1525_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5);
v___x_1526_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(v_a_1474_, v___x_1524_, v___x_1525_);
if (lean_obj_tag(v___x_1526_) == 0)
{
lean_object* v_a_1527_; 
lean_dec(v_a_1523_);
lean_dec(v_a_1519_);
lean_dec(v_a_1515_);
lean_dec(v_a_1511_);
lean_dec(v_a_1507_);
lean_dec(v_a_1503_);
lean_dec(v_a_1499_);
lean_dec(v_a_1495_);
lean_dec(v_a_1491_);
lean_dec(v_a_1485_);
v_a_1527_ = lean_ctor_get(v___x_1526_, 0);
lean_inc(v_a_1527_);
lean_dec_ref_known(v___x_1526_, 1);
v___y_1398_ = v___x_1459_;
v___y_1399_ = v_a_1450_;
v_a_1400_ = v_a_1527_;
goto v___jp_1397_;
}
else
{
lean_object* v_a_1528_; lean_object* v___x_1529_; lean_object* v___x_1530_; lean_object* v___x_1531_; uint8_t v___x_1532_; 
lean_dec_ref(v___x_1459_);
v_a_1528_ = lean_ctor_get(v___x_1526_, 0);
lean_inc(v_a_1528_);
lean_dec_ref_known(v___x_1526_, 1);
v___x_1529_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___x_1530_ = lean_alloc_ctor(0, 12, 0);
lean_ctor_set(v___x_1530_, 0, v_a_1485_);
lean_ctor_set(v___x_1530_, 1, v_a_1491_);
lean_ctor_set(v___x_1530_, 2, v_a_1495_);
lean_ctor_set(v___x_1530_, 3, v_a_1499_);
lean_ctor_set(v___x_1530_, 4, v_a_1503_);
lean_ctor_set(v___x_1530_, 5, v_a_1507_);
lean_ctor_set(v___x_1530_, 6, v_a_1511_);
lean_ctor_set(v___x_1530_, 7, v_a_1515_);
lean_ctor_set(v___x_1530_, 8, v_a_1519_);
lean_ctor_set(v___x_1530_, 9, v_a_1523_);
lean_ctor_set(v___x_1530_, 10, v___x_1529_);
lean_ctor_set(v___x_1530_, 11, v_a_1528_);
v___x_1531_ = lean_string_utf8_byte_size(v_a_1450_);
v___x_1532_ = lean_nat_dec_eq(v___x_1531_, v___x_1487_);
if (v___x_1532_ == 0)
{
lean_object* v___x_1533_; 
v___x_1533_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v_a_1450_);
if (lean_obj_tag(v___x_1533_) == 0)
{
lean_dec_ref_known(v___x_1533_, 1);
v___y_1357_ = v___x_1530_;
goto v___jp_1356_;
}
else
{
lean_object* v_a_1534_; lean_object* v___x_1536_; uint8_t v_isShared_1537_; uint8_t v_isSharedCheck_1541_; 
lean_dec_ref_known(v___x_1530_, 12);
v_a_1534_ = lean_ctor_get(v___x_1533_, 0);
v_isSharedCheck_1541_ = !lean_is_exclusive(v___x_1533_);
if (v_isSharedCheck_1541_ == 0)
{
v___x_1536_ = v___x_1533_;
v_isShared_1537_ = v_isSharedCheck_1541_;
goto v_resetjp_1535_;
}
else
{
lean_inc(v_a_1534_);
lean_dec(v___x_1533_);
v___x_1536_ = lean_box(0);
v_isShared_1537_ = v_isSharedCheck_1541_;
goto v_resetjp_1535_;
}
v_resetjp_1535_:
{
lean_object* v___x_1539_; 
if (v_isShared_1537_ == 0)
{
v___x_1539_ = v___x_1536_;
goto v_reusejp_1538_;
}
else
{
lean_object* v_reuseFailAlloc_1540_; 
v_reuseFailAlloc_1540_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1540_, 0, v_a_1534_);
v___x_1539_ = v_reuseFailAlloc_1540_;
goto v_reusejp_1538_;
}
v_reusejp_1538_:
{
return v___x_1539_;
}
}
}
}
else
{
lean_dec(v_a_1450_);
v___y_1357_ = v___x_1530_;
goto v___jp_1356_;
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
}
}
}
}
}
else
{
lean_object* v_a_1542_; lean_object* v___x_1544_; uint8_t v_isShared_1545_; uint8_t v_isSharedCheck_1549_; 
lean_dec(v_a_1453_);
lean_dec(v_a_1450_);
lean_dec(v_fst_1427_);
lean_dec_ref(v_command_1353_);
v_a_1542_ = lean_ctor_get(v___x_1455_, 0);
v_isSharedCheck_1549_ = !lean_is_exclusive(v___x_1455_);
if (v_isSharedCheck_1549_ == 0)
{
v___x_1544_ = v___x_1455_;
v_isShared_1545_ = v_isSharedCheck_1549_;
goto v_resetjp_1543_;
}
else
{
lean_inc(v_a_1542_);
lean_dec(v___x_1455_);
v___x_1544_ = lean_box(0);
v_isShared_1545_ = v_isSharedCheck_1549_;
goto v_resetjp_1543_;
}
v_resetjp_1543_:
{
lean_object* v___x_1547_; 
if (v_isShared_1545_ == 0)
{
v___x_1547_ = v___x_1544_;
goto v_reusejp_1546_;
}
else
{
lean_object* v_reuseFailAlloc_1548_; 
v_reuseFailAlloc_1548_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1548_, 0, v_a_1542_);
v___x_1547_ = v_reuseFailAlloc_1548_;
goto v_reusejp_1546_;
}
v_reusejp_1546_:
{
return v___x_1547_;
}
}
}
}
else
{
lean_object* v_a_1550_; lean_object* v___x_1552_; uint8_t v_isShared_1553_; uint8_t v_isSharedCheck_1557_; 
lean_dec(v_a_1450_);
lean_dec(v_snd_1442_);
lean_dec(v_fst_1427_);
lean_dec_ref(v_command_1353_);
v_a_1550_ = lean_ctor_get(v___x_1452_, 0);
v_isSharedCheck_1557_ = !lean_is_exclusive(v___x_1452_);
if (v_isSharedCheck_1557_ == 0)
{
v___x_1552_ = v___x_1452_;
v_isShared_1553_ = v_isSharedCheck_1557_;
goto v_resetjp_1551_;
}
else
{
lean_inc(v_a_1550_);
lean_dec(v___x_1452_);
v___x_1552_ = lean_box(0);
v_isShared_1553_ = v_isSharedCheck_1557_;
goto v_resetjp_1551_;
}
v_resetjp_1551_:
{
lean_object* v___x_1555_; 
if (v_isShared_1553_ == 0)
{
v___x_1555_ = v___x_1552_;
goto v_reusejp_1554_;
}
else
{
lean_object* v_reuseFailAlloc_1556_; 
v_reuseFailAlloc_1556_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1556_, 0, v_a_1550_);
v___x_1555_ = v_reuseFailAlloc_1556_;
goto v_reusejp_1554_;
}
v_reusejp_1554_:
{
return v___x_1555_;
}
}
}
}
else
{
lean_object* v_a_1558_; lean_object* v___x_1560_; uint8_t v_isShared_1561_; uint8_t v_isSharedCheck_1565_; 
lean_dec_ref(v___x_1448_);
lean_dec(v_snd_1442_);
lean_dec(v_fst_1427_);
lean_dec_ref(v_command_1353_);
v_a_1558_ = lean_ctor_get(v___x_1449_, 0);
v_isSharedCheck_1565_ = !lean_is_exclusive(v___x_1449_);
if (v_isSharedCheck_1565_ == 0)
{
v___x_1560_ = v___x_1449_;
v_isShared_1561_ = v_isSharedCheck_1565_;
goto v_resetjp_1559_;
}
else
{
lean_inc(v_a_1558_);
lean_dec(v___x_1449_);
v___x_1560_ = lean_box(0);
v_isShared_1561_ = v_isSharedCheck_1565_;
goto v_resetjp_1559_;
}
v_resetjp_1559_:
{
lean_object* v___x_1563_; 
if (v_isShared_1561_ == 0)
{
v___x_1563_ = v___x_1560_;
goto v_reusejp_1562_;
}
else
{
lean_object* v_reuseFailAlloc_1564_; 
v_reuseFailAlloc_1564_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1564_, 0, v_a_1558_);
v___x_1563_ = v_reuseFailAlloc_1564_;
goto v_reusejp_1562_;
}
v_reusejp_1562_:
{
return v___x_1563_;
}
}
}
}
v___jp_1566_:
{
lean_dec_ref(v___y_1567_);
goto v___jp_1443_;
}
}
else
{
lean_object* v_a_1571_; lean_object* v___x_1573_; uint8_t v_isShared_1574_; uint8_t v_isSharedCheck_1578_; 
lean_dec(v_fst_1427_);
lean_dec(v_input_1354_);
lean_dec_ref(v_command_1353_);
v_a_1571_ = lean_ctor_get(v___x_1439_, 0);
v_isSharedCheck_1578_ = !lean_is_exclusive(v___x_1439_);
if (v_isSharedCheck_1578_ == 0)
{
v___x_1573_ = v___x_1439_;
v_isShared_1574_ = v_isSharedCheck_1578_;
goto v_resetjp_1572_;
}
else
{
lean_inc(v_a_1571_);
lean_dec(v___x_1439_);
v___x_1573_ = lean_box(0);
v_isShared_1574_ = v_isSharedCheck_1578_;
goto v_resetjp_1572_;
}
v_resetjp_1572_:
{
lean_object* v___x_1576_; 
if (v_isShared_1574_ == 0)
{
v___x_1576_ = v___x_1573_;
goto v_reusejp_1575_;
}
else
{
lean_object* v_reuseFailAlloc_1577_; 
v_reuseFailAlloc_1577_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1577_, 0, v_a_1571_);
v___x_1576_ = v_reuseFailAlloc_1577_;
goto v_reusejp_1575_;
}
v_reusejp_1575_:
{
return v___x_1576_;
}
}
}
}
else
{
lean_object* v_a_1579_; lean_object* v___x_1581_; uint8_t v_isShared_1582_; uint8_t v_isSharedCheck_1597_; 
lean_dec(v_input_1354_);
lean_dec_ref(v_command_1353_);
v_a_1579_ = lean_ctor_get(v___x_1437_, 0);
v_isSharedCheck_1597_ = !lean_is_exclusive(v___x_1437_);
if (v_isSharedCheck_1597_ == 0)
{
v___x_1581_ = v___x_1437_;
v_isShared_1582_ = v_isSharedCheck_1597_;
goto v_resetjp_1580_;
}
else
{
lean_inc(v_a_1579_);
lean_dec(v___x_1437_);
v___x_1581_ = lean_box(0);
v_isShared_1582_ = v_isSharedCheck_1597_;
goto v_resetjp_1580_;
}
v_resetjp_1580_:
{
lean_object* v___x_1583_; lean_object* v___x_1584_; lean_object* v___x_1585_; lean_object* v___x_1586_; lean_object* v___x_1587_; lean_object* v___x_1588_; lean_object* v___x_1589_; lean_object* v___x_1590_; lean_object* v___x_1592_; 
v___x_1583_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6));
v___x_1584_ = lean_string_append(v___x_1583_, v_fst_1427_);
lean_dec(v_fst_1427_);
v___x_1585_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7));
v___x_1586_ = lean_string_append(v___x_1584_, v___x_1585_);
v___x_1587_ = lean_io_error_to_string(v_a_1579_);
v___x_1588_ = lean_string_append(v___x_1586_, v___x_1587_);
lean_dec_ref(v___x_1587_);
v___x_1589_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___x_1590_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_1588_, v___x_1589_);
if (v_isShared_1426_ == 0)
{
lean_ctor_set_tag(v___x_1425_, 0);
lean_ctor_set(v___x_1425_, 0, v___x_1590_);
v___x_1592_ = v___x_1425_;
goto v_reusejp_1591_;
}
else
{
lean_object* v_reuseFailAlloc_1596_; 
v_reuseFailAlloc_1596_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1596_, 0, v___x_1590_);
v___x_1592_ = v_reuseFailAlloc_1596_;
goto v_reusejp_1591_;
}
v_reusejp_1591_:
{
lean_object* v___x_1594_; 
if (v_isShared_1582_ == 0)
{
lean_ctor_set_tag(v___x_1581_, 0);
lean_ctor_set(v___x_1581_, 0, v___x_1592_);
v___x_1594_ = v___x_1581_;
goto v_reusejp_1593_;
}
else
{
lean_object* v_reuseFailAlloc_1595_; 
v_reuseFailAlloc_1595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1595_, 0, v___x_1592_);
v___x_1594_ = v_reuseFailAlloc_1595_;
goto v_reusejp_1593_;
}
v_reusejp_1593_:
{
return v___x_1594_;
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
lean_object* v_a_1600_; lean_object* v___x_1602_; uint8_t v_isShared_1603_; uint8_t v_isSharedCheck_1607_; 
lean_dec(v_input_1354_);
lean_dec_ref(v_command_1353_);
lean_dec_ref(v_ctx_1352_);
lean_dec_ref(v_generatorVersion_1351_);
lean_dec_ref(v_version_1350_);
v_a_1600_ = lean_ctor_get(v___x_1407_, 0);
v_isSharedCheck_1607_ = !lean_is_exclusive(v___x_1407_);
if (v_isSharedCheck_1607_ == 0)
{
v___x_1602_ = v___x_1407_;
v_isShared_1603_ = v_isSharedCheck_1607_;
goto v_resetjp_1601_;
}
else
{
lean_inc(v_a_1600_);
lean_dec(v___x_1407_);
v___x_1602_ = lean_box(0);
v_isShared_1603_ = v_isSharedCheck_1607_;
goto v_resetjp_1601_;
}
v_resetjp_1601_:
{
lean_object* v___x_1605_; 
if (v_isShared_1603_ == 0)
{
v___x_1605_ = v___x_1602_;
goto v_reusejp_1604_;
}
else
{
lean_object* v_reuseFailAlloc_1606_; 
v_reuseFailAlloc_1606_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1606_, 0, v_a_1600_);
v___x_1605_ = v_reuseFailAlloc_1606_;
goto v_reusejp_1604_;
}
v_reusejp_1604_:
{
return v___x_1605_;
}
}
}
v___jp_1356_:
{
lean_object* v___x_1358_; lean_object* v___x_1359_; 
v___x_1358_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1358_, 0, v___y_1357_);
v___x_1359_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1359_, 0, v___x_1358_);
return v___x_1359_;
}
v___jp_1360_:
{
lean_object* v___x_1364_; lean_object* v___x_1365_; lean_object* v___x_1366_; 
v___x_1364_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_1364_, 0, v___y_1361_);
lean_ctor_set(v___x_1364_, 1, v___y_1362_);
lean_ctor_set_uint32(v___x_1364_, sizeof(void*)*2, v___y_1363_);
v___x_1365_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1365_, 0, v___x_1364_);
v___x_1366_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1366_, 0, v___x_1365_);
return v___x_1366_;
}
v___jp_1367_:
{
if (v___y_1368_ == 0)
{
uint32_t v___x_1372_; 
v___x_1372_ = 255;
v___y_1361_ = v___y_1371_;
v___y_1362_ = v___y_1369_;
v___y_1363_ = v___x_1372_;
goto v___jp_1360_;
}
else
{
v___y_1361_ = v___y_1371_;
v___y_1362_ = v___y_1369_;
v___y_1363_ = v___y_1370_;
goto v___jp_1360_;
}
}
v___jp_1373_:
{
lean_object* v___x_1378_; lean_object* v___x_1379_; lean_object* v___x_1380_; lean_object* v___x_1381_; lean_object* v___x_1382_; 
v___x_1378_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1));
v___x_1379_ = lean_string_append(v___y_1375_, v___x_1378_);
v___x_1380_ = lean_uint32_to_nat(v___y_1377_);
v___x_1381_ = l_Nat_reprFast(v___x_1380_);
v___x_1382_ = lean_string_append(v___x_1379_, v___x_1381_);
lean_dec_ref(v___x_1381_);
v___y_1368_ = v___y_1374_;
v___y_1369_ = v___y_1376_;
v___y_1370_ = v___y_1377_;
v___y_1371_ = v___x_1382_;
goto v___jp_1367_;
}
v___jp_1383_:
{
lean_object* v___x_1388_; lean_object* v___x_1389_; lean_object* v___x_1390_; lean_object* v___x_1391_; lean_object* v_startInclusive_1392_; lean_object* v_endExclusive_1393_; lean_object* v___x_1394_; uint8_t v___x_1395_; 
v___x_1388_ = lean_unsigned_to_nat(0u);
v___x_1389_ = lean_string_utf8_byte_size(v___y_1386_);
lean_inc_ref(v___y_1386_);
v___x_1390_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1390_, 0, v___y_1386_);
lean_ctor_set(v___x_1390_, 1, v___x_1388_);
lean_ctor_set(v___x_1390_, 2, v___x_1389_);
v___x_1391_ = l_String_Slice_trimAscii(v___x_1390_);
v_startInclusive_1392_ = lean_ctor_get(v___x_1391_, 1);
lean_inc(v_startInclusive_1392_);
v_endExclusive_1393_ = lean_ctor_get(v___x_1391_, 2);
lean_inc(v_endExclusive_1393_);
lean_dec_ref(v___x_1391_);
v___x_1394_ = lean_nat_sub(v_endExclusive_1393_, v_startInclusive_1392_);
lean_dec(v_startInclusive_1392_);
lean_dec(v_endExclusive_1393_);
v___x_1395_ = lean_nat_dec_eq(v___x_1394_, v___x_1388_);
lean_dec(v___x_1394_);
if (v___x_1395_ == 0)
{
lean_object* v___x_1396_; 
lean_dec_ref(v___y_1385_);
v___x_1396_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___y_1368_ = v___y_1384_;
v___y_1369_ = v___y_1386_;
v___y_1370_ = v___y_1387_;
v___y_1371_ = v___x_1396_;
goto v___jp_1367_;
}
else
{
v___y_1374_ = v___y_1384_;
v___y_1375_ = v___y_1385_;
v___y_1376_ = v___y_1386_;
v___y_1377_ = v___y_1387_;
goto v___jp_1373_;
}
}
v___jp_1397_:
{
lean_object* v___x_1401_; lean_object* v___x_1402_; lean_object* v___x_1403_; lean_object* v___x_1404_; lean_object* v___x_1405_; lean_object* v___x_1406_; 
v___x_1401_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0));
v___x_1402_ = lean_string_append(v___y_1398_, v___x_1401_);
v___x_1403_ = lean_string_append(v___x_1402_, v_a_1400_);
lean_dec_ref(v_a_1400_);
v___x_1404_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_1403_, v___y_1399_);
v___x_1405_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1405_, 0, v___x_1404_);
v___x_1406_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1406_, 0, v___x_1405_);
return v___x_1406_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___boxed(lean_object* v_launch_1608_, lean_object* v_version_1609_, lean_object* v_generatorVersion_1610_, lean_object* v_ctx_1611_, lean_object* v_command_1612_, lean_object* v_input_1613_, lean_object* v_a_1614_){
_start:
{
lean_object* v_res_1615_; 
v_res_1615_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0(v_launch_1608_, v_version_1609_, v_generatorVersion_1610_, v_ctx_1611_, v_command_1612_, v_input_1613_);
return v_res_1615_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan(lean_object* v_launch_1617_, lean_object* v_version_1618_, lean_object* v_generatorVersion_1619_, lean_object* v_ctx_1620_){
_start:
{
lean_object* v_input_1622_; lean_object* v___x_1623_; lean_object* v___x_1624_; 
lean_inc_ref(v_ctx_1620_);
v_input_1622_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput(v_ctx_1620_);
v___x_1623_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___closed__0));
v___x_1624_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0(v_launch_1617_, v_version_1618_, v_generatorVersion_1619_, v_ctx_1620_, v___x_1623_, v_input_1622_);
if (lean_obj_tag(v___x_1624_) == 0)
{
lean_object* v_a_1625_; lean_object* v___x_1627_; uint8_t v_isShared_1628_; uint8_t v_isSharedCheck_1653_; 
v_a_1625_ = lean_ctor_get(v___x_1624_, 0);
v_isSharedCheck_1653_ = !lean_is_exclusive(v___x_1624_);
if (v_isSharedCheck_1653_ == 0)
{
v___x_1627_ = v___x_1624_;
v_isShared_1628_ = v_isSharedCheck_1653_;
goto v_resetjp_1626_;
}
else
{
lean_inc(v_a_1625_);
lean_dec(v___x_1624_);
v___x_1627_ = lean_box(0);
v_isShared_1628_ = v_isSharedCheck_1653_;
goto v_resetjp_1626_;
}
v_resetjp_1626_:
{
if (lean_obj_tag(v_a_1625_) == 0)
{
lean_object* v_a_1629_; lean_object* v___x_1631_; uint8_t v_isShared_1632_; uint8_t v_isSharedCheck_1639_; 
v_a_1629_ = lean_ctor_get(v_a_1625_, 0);
v_isSharedCheck_1639_ = !lean_is_exclusive(v_a_1625_);
if (v_isSharedCheck_1639_ == 0)
{
v___x_1631_ = v_a_1625_;
v_isShared_1632_ = v_isSharedCheck_1639_;
goto v_resetjp_1630_;
}
else
{
lean_inc(v_a_1629_);
lean_dec(v_a_1625_);
v___x_1631_ = lean_box(0);
v_isShared_1632_ = v_isSharedCheck_1639_;
goto v_resetjp_1630_;
}
v_resetjp_1630_:
{
lean_object* v___x_1634_; 
if (v_isShared_1632_ == 0)
{
v___x_1634_ = v___x_1631_;
goto v_reusejp_1633_;
}
else
{
lean_object* v_reuseFailAlloc_1638_; 
v_reuseFailAlloc_1638_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1638_, 0, v_a_1629_);
v___x_1634_ = v_reuseFailAlloc_1638_;
goto v_reusejp_1633_;
}
v_reusejp_1633_:
{
lean_object* v___x_1636_; 
if (v_isShared_1628_ == 0)
{
lean_ctor_set(v___x_1627_, 0, v___x_1634_);
v___x_1636_ = v___x_1627_;
goto v_reusejp_1635_;
}
else
{
lean_object* v_reuseFailAlloc_1637_; 
v_reuseFailAlloc_1637_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1637_, 0, v___x_1634_);
v___x_1636_ = v_reuseFailAlloc_1637_;
goto v_reusejp_1635_;
}
v_reusejp_1635_:
{
return v___x_1636_;
}
}
}
}
else
{
lean_object* v_a_1640_; lean_object* v___x_1642_; uint8_t v_isShared_1643_; uint8_t v_isSharedCheck_1652_; 
v_a_1640_ = lean_ctor_get(v_a_1625_, 0);
v_isSharedCheck_1652_ = !lean_is_exclusive(v_a_1625_);
if (v_isSharedCheck_1652_ == 0)
{
v___x_1642_ = v_a_1625_;
v_isShared_1643_ = v_isSharedCheck_1652_;
goto v_resetjp_1641_;
}
else
{
lean_inc(v_a_1640_);
lean_dec(v_a_1625_);
v___x_1642_ = lean_box(0);
v_isShared_1643_ = v_isSharedCheck_1652_;
goto v_resetjp_1641_;
}
v_resetjp_1641_:
{
lean_object* v___x_1644_; lean_object* v___x_1645_; lean_object* v___x_1647_; 
v___x_1644_ = lean_box(0);
v___x_1645_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1645_, 0, v_a_1640_);
lean_ctor_set(v___x_1645_, 1, v___x_1644_);
if (v_isShared_1643_ == 0)
{
lean_ctor_set(v___x_1642_, 0, v___x_1645_);
v___x_1647_ = v___x_1642_;
goto v_reusejp_1646_;
}
else
{
lean_object* v_reuseFailAlloc_1651_; 
v_reuseFailAlloc_1651_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1651_, 0, v___x_1645_);
v___x_1647_ = v_reuseFailAlloc_1651_;
goto v_reusejp_1646_;
}
v_reusejp_1646_:
{
lean_object* v___x_1649_; 
if (v_isShared_1628_ == 0)
{
lean_ctor_set(v___x_1627_, 0, v___x_1647_);
v___x_1649_ = v___x_1627_;
goto v_reusejp_1648_;
}
else
{
lean_object* v_reuseFailAlloc_1650_; 
v_reuseFailAlloc_1650_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1650_, 0, v___x_1647_);
v___x_1649_ = v_reuseFailAlloc_1650_;
goto v_reusejp_1648_;
}
v_reusejp_1648_:
{
return v___x_1649_;
}
}
}
}
}
}
else
{
lean_object* v_a_1654_; lean_object* v___x_1656_; uint8_t v_isShared_1657_; uint8_t v_isSharedCheck_1661_; 
v_a_1654_ = lean_ctor_get(v___x_1624_, 0);
v_isSharedCheck_1661_ = !lean_is_exclusive(v___x_1624_);
if (v_isSharedCheck_1661_ == 0)
{
v___x_1656_ = v___x_1624_;
v_isShared_1657_ = v_isSharedCheck_1661_;
goto v_resetjp_1655_;
}
else
{
lean_inc(v_a_1654_);
lean_dec(v___x_1624_);
v___x_1656_ = lean_box(0);
v_isShared_1657_ = v_isSharedCheck_1661_;
goto v_resetjp_1655_;
}
v_resetjp_1655_:
{
lean_object* v___x_1659_; 
if (v_isShared_1657_ == 0)
{
v___x_1659_ = v___x_1656_;
goto v_reusejp_1658_;
}
else
{
lean_object* v_reuseFailAlloc_1660_; 
v_reuseFailAlloc_1660_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1660_, 0, v_a_1654_);
v___x_1659_ = v_reuseFailAlloc_1660_;
goto v_reusejp_1658_;
}
v_reusejp_1658_:
{
return v___x_1659_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___boxed(lean_object* v_launch_1662_, lean_object* v_version_1663_, lean_object* v_generatorVersion_1664_, lean_object* v_ctx_1665_, lean_object* v_a_1666_){
_start:
{
lean_object* v_res_1667_; 
v_res_1667_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan(v_launch_1662_, v_version_1663_, v_generatorVersion_1664_, v_ctx_1665_);
return v_res_1667_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Host_translate_spec__4(lean_object* v_a_1668_, lean_object* v_a_1669_){
_start:
{
if (lean_obj_tag(v_a_1668_) == 0)
{
lean_object* v___x_1670_; 
v___x_1670_ = l_List_reverse___redArg(v_a_1669_);
return v___x_1670_;
}
else
{
lean_object* v_head_1671_; lean_object* v_tail_1672_; lean_object* v___x_1674_; uint8_t v_isShared_1675_; uint8_t v_isSharedCheck_1690_; 
v_head_1671_ = lean_ctor_get(v_a_1668_, 0);
v_tail_1672_ = lean_ctor_get(v_a_1668_, 1);
v_isSharedCheck_1690_ = !lean_is_exclusive(v_a_1668_);
if (v_isSharedCheck_1690_ == 0)
{
v___x_1674_ = v_a_1668_;
v_isShared_1675_ = v_isSharedCheck_1690_;
goto v_resetjp_1673_;
}
else
{
lean_inc(v_tail_1672_);
lean_inc(v_head_1671_);
lean_dec(v_a_1668_);
v___x_1674_ = lean_box(0);
v_isShared_1675_ = v_isSharedCheck_1690_;
goto v_resetjp_1673_;
}
v_resetjp_1673_:
{
lean_object* v_fst_1676_; lean_object* v_snd_1677_; lean_object* v___x_1679_; uint8_t v_isShared_1680_; uint8_t v_isSharedCheck_1689_; 
v_fst_1676_ = lean_ctor_get(v_head_1671_, 0);
v_snd_1677_ = lean_ctor_get(v_head_1671_, 1);
v_isSharedCheck_1689_ = !lean_is_exclusive(v_head_1671_);
if (v_isSharedCheck_1689_ == 0)
{
v___x_1679_ = v_head_1671_;
v_isShared_1680_ = v_isSharedCheck_1689_;
goto v_resetjp_1678_;
}
else
{
lean_inc(v_snd_1677_);
lean_inc(v_fst_1676_);
lean_dec(v_head_1671_);
v___x_1679_ = lean_box(0);
v_isShared_1680_ = v_isSharedCheck_1689_;
goto v_resetjp_1678_;
}
v_resetjp_1678_:
{
lean_object* v___x_1681_; lean_object* v___x_1683_; 
v___x_1681_ = lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonTranslateBlock_toJson(v_snd_1677_);
if (v_isShared_1680_ == 0)
{
lean_ctor_set(v___x_1679_, 1, v___x_1681_);
v___x_1683_ = v___x_1679_;
goto v_reusejp_1682_;
}
else
{
lean_object* v_reuseFailAlloc_1688_; 
v_reuseFailAlloc_1688_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1688_, 0, v_fst_1676_);
lean_ctor_set(v_reuseFailAlloc_1688_, 1, v___x_1681_);
v___x_1683_ = v_reuseFailAlloc_1688_;
goto v_reusejp_1682_;
}
v_reusejp_1682_:
{
lean_object* v___x_1685_; 
if (v_isShared_1675_ == 0)
{
lean_ctor_set(v___x_1674_, 1, v_a_1669_);
lean_ctor_set(v___x_1674_, 0, v___x_1683_);
v___x_1685_ = v___x_1674_;
goto v_reusejp_1684_;
}
else
{
lean_object* v_reuseFailAlloc_1687_; 
v_reuseFailAlloc_1687_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1687_, 0, v___x_1683_);
lean_ctor_set(v_reuseFailAlloc_1687_, 1, v_a_1669_);
v___x_1685_ = v_reuseFailAlloc_1687_;
goto v_reusejp_1684_;
}
v_reusejp_1684_:
{
v_a_1668_ = v_tail_1672_;
v_a_1669_ = v___x_1685_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(lean_object* v_j_1691_, lean_object* v_key_1692_, lean_object* v_default_1693_){
_start:
{
lean_object* v___x_1694_; 
v___x_1694_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__10(v_j_1691_, v_key_1692_);
if (lean_obj_tag(v___x_1694_) == 0)
{
lean_object* v_a_1695_; lean_object* v___x_1697_; uint8_t v_isShared_1698_; uint8_t v_isSharedCheck_1702_; 
lean_dec_ref(v_default_1693_);
v_a_1695_ = lean_ctor_get(v___x_1694_, 0);
v_isSharedCheck_1702_ = !lean_is_exclusive(v___x_1694_);
if (v_isSharedCheck_1702_ == 0)
{
v___x_1697_ = v___x_1694_;
v_isShared_1698_ = v_isSharedCheck_1702_;
goto v_resetjp_1696_;
}
else
{
lean_inc(v_a_1695_);
lean_dec(v___x_1694_);
v___x_1697_ = lean_box(0);
v_isShared_1698_ = v_isSharedCheck_1702_;
goto v_resetjp_1696_;
}
v_resetjp_1696_:
{
lean_object* v___x_1700_; 
if (v_isShared_1698_ == 0)
{
v___x_1700_ = v___x_1697_;
goto v_reusejp_1699_;
}
else
{
lean_object* v_reuseFailAlloc_1701_; 
v_reuseFailAlloc_1701_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1701_, 0, v_a_1695_);
v___x_1700_ = v_reuseFailAlloc_1701_;
goto v_reusejp_1699_;
}
v_reusejp_1699_:
{
return v___x_1700_;
}
}
}
else
{
lean_object* v_a_1703_; lean_object* v___x_1705_; uint8_t v_isShared_1706_; uint8_t v_isSharedCheck_1714_; 
v_a_1703_ = lean_ctor_get(v___x_1694_, 0);
v_isSharedCheck_1714_ = !lean_is_exclusive(v___x_1694_);
if (v_isSharedCheck_1714_ == 0)
{
v___x_1705_ = v___x_1694_;
v_isShared_1706_ = v_isSharedCheck_1714_;
goto v_resetjp_1704_;
}
else
{
lean_inc(v_a_1703_);
lean_dec(v___x_1694_);
v___x_1705_ = lean_box(0);
v_isShared_1706_ = v_isSharedCheck_1714_;
goto v_resetjp_1704_;
}
v_resetjp_1704_:
{
if (lean_obj_tag(v_a_1703_) == 0)
{
lean_object* v___x_1708_; 
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 0, v_default_1693_);
v___x_1708_ = v___x_1705_;
goto v_reusejp_1707_;
}
else
{
lean_object* v_reuseFailAlloc_1709_; 
v_reuseFailAlloc_1709_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1709_, 0, v_default_1693_);
v___x_1708_ = v_reuseFailAlloc_1709_;
goto v_reusejp_1707_;
}
v_reusejp_1707_:
{
return v___x_1708_;
}
}
else
{
lean_object* v_val_1710_; lean_object* v___x_1712_; 
lean_dec_ref(v_default_1693_);
v_val_1710_ = lean_ctor_get(v_a_1703_, 0);
lean_inc(v_val_1710_);
lean_dec_ref_known(v_a_1703_, 1);
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 0, v_val_1710_);
v___x_1712_ = v___x_1705_;
goto v_reusejp_1711_;
}
else
{
lean_object* v_reuseFailAlloc_1713_; 
v_reuseFailAlloc_1713_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1713_, 0, v_val_1710_);
v___x_1712_ = v_reuseFailAlloc_1713_;
goto v_reusejp_1711_;
}
v_reusejp_1711_:
{
return v___x_1712_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12___boxed(lean_object* v_j_1715_, lean_object* v_key_1716_, lean_object* v_default_1717_){
_start:
{
lean_object* v_res_1718_; 
v_res_1718_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(v_j_1715_, v_key_1716_, v_default_1717_);
lean_dec_ref(v_key_1716_);
return v_res_1718_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22(size_t v_sz_1719_, size_t v_i_1720_, lean_object* v_bs_1721_){
_start:
{
uint8_t v___x_1722_; 
v___x_1722_ = lean_usize_dec_lt(v_i_1720_, v_sz_1719_);
if (v___x_1722_ == 0)
{
lean_object* v___x_1723_; 
v___x_1723_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1723_, 0, v_bs_1721_);
return v___x_1723_;
}
else
{
lean_object* v_v_1724_; lean_object* v___x_1725_; lean_object* v___x_1726_; 
v_v_1724_ = lean_array_uget_borrowed(v_bs_1721_, v_i_1720_);
v___x_1725_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
lean_inc(v_v_1724_);
v___x_1726_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1724_, v___x_1725_);
if (lean_obj_tag(v___x_1726_) == 0)
{
lean_object* v_a_1727_; lean_object* v___x_1729_; uint8_t v_isShared_1730_; uint8_t v_isSharedCheck_1734_; 
lean_dec_ref(v_bs_1721_);
v_a_1727_ = lean_ctor_get(v___x_1726_, 0);
v_isSharedCheck_1734_ = !lean_is_exclusive(v___x_1726_);
if (v_isSharedCheck_1734_ == 0)
{
v___x_1729_ = v___x_1726_;
v_isShared_1730_ = v_isSharedCheck_1734_;
goto v_resetjp_1728_;
}
else
{
lean_inc(v_a_1727_);
lean_dec(v___x_1726_);
v___x_1729_ = lean_box(0);
v_isShared_1730_ = v_isSharedCheck_1734_;
goto v_resetjp_1728_;
}
v_resetjp_1728_:
{
lean_object* v___x_1732_; 
if (v_isShared_1730_ == 0)
{
v___x_1732_ = v___x_1729_;
goto v_reusejp_1731_;
}
else
{
lean_object* v_reuseFailAlloc_1733_; 
v_reuseFailAlloc_1733_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1733_, 0, v_a_1727_);
v___x_1732_ = v_reuseFailAlloc_1733_;
goto v_reusejp_1731_;
}
v_reusejp_1731_:
{
return v___x_1732_;
}
}
}
else
{
lean_object* v_a_1735_; lean_object* v___x_1736_; lean_object* v___x_1737_; 
v_a_1735_ = lean_ctor_get(v___x_1726_, 0);
lean_inc(v_a_1735_);
lean_dec_ref_known(v___x_1726_, 1);
v___x_1736_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
lean_inc(v_v_1724_);
v___x_1737_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_v_1724_, v___x_1736_);
if (lean_obj_tag(v___x_1737_) == 0)
{
lean_object* v_a_1738_; lean_object* v___x_1740_; uint8_t v_isShared_1741_; uint8_t v_isSharedCheck_1745_; 
lean_dec(v_a_1735_);
lean_dec_ref(v_bs_1721_);
v_a_1738_ = lean_ctor_get(v___x_1737_, 0);
v_isSharedCheck_1745_ = !lean_is_exclusive(v___x_1737_);
if (v_isSharedCheck_1745_ == 0)
{
v___x_1740_ = v___x_1737_;
v_isShared_1741_ = v_isSharedCheck_1745_;
goto v_resetjp_1739_;
}
else
{
lean_inc(v_a_1738_);
lean_dec(v___x_1737_);
v___x_1740_ = lean_box(0);
v_isShared_1741_ = v_isSharedCheck_1745_;
goto v_resetjp_1739_;
}
v_resetjp_1739_:
{
lean_object* v___x_1743_; 
if (v_isShared_1741_ == 0)
{
v___x_1743_ = v___x_1740_;
goto v_reusejp_1742_;
}
else
{
lean_object* v_reuseFailAlloc_1744_; 
v_reuseFailAlloc_1744_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1744_, 0, v_a_1738_);
v___x_1743_ = v_reuseFailAlloc_1744_;
goto v_reusejp_1742_;
}
v_reusejp_1742_:
{
return v___x_1743_;
}
}
}
else
{
lean_object* v_a_1746_; lean_object* v___x_1747_; lean_object* v_bs_x27_1748_; lean_object* v___x_1749_; size_t v___x_1750_; size_t v___x_1751_; lean_object* v___x_1752_; 
v_a_1746_ = lean_ctor_get(v___x_1737_, 0);
lean_inc(v_a_1746_);
lean_dec_ref_known(v___x_1737_, 1);
v___x_1747_ = lean_unsigned_to_nat(0u);
v_bs_x27_1748_ = lean_array_uset(v_bs_1721_, v_i_1720_, v___x_1747_);
v___x_1749_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1749_, 0, v_a_1735_);
lean_ctor_set(v___x_1749_, 1, v_a_1746_);
v___x_1750_ = ((size_t)1ULL);
v___x_1751_ = lean_usize_add(v_i_1720_, v___x_1750_);
v___x_1752_ = lean_array_uset(v_bs_x27_1748_, v_i_1720_, v___x_1749_);
v_i_1720_ = v___x_1751_;
v_bs_1721_ = v___x_1752_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22___boxed(lean_object* v_sz_1754_, lean_object* v_i_1755_, lean_object* v_bs_1756_){
_start:
{
size_t v_sz_boxed_1757_; size_t v_i_boxed_1758_; lean_object* v_res_1759_; 
v_sz_boxed_1757_ = lean_unbox_usize(v_sz_1754_);
lean_dec(v_sz_1754_);
v_i_boxed_1758_ = lean_unbox_usize(v_i_1755_);
lean_dec(v_i_1755_);
v_res_1759_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22(v_sz_boxed_1757_, v_i_boxed_1758_, v_bs_1756_);
return v_res_1759_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18(lean_object* v_x_1760_){
_start:
{
if (lean_obj_tag(v_x_1760_) == 4)
{
lean_object* v_elems_1761_; size_t v_sz_1762_; size_t v___x_1763_; lean_object* v___x_1764_; 
v_elems_1761_ = lean_ctor_get(v_x_1760_, 0);
lean_inc_ref(v_elems_1761_);
lean_dec_ref_known(v_x_1760_, 1);
v_sz_1762_ = lean_array_size(v_elems_1761_);
v___x_1763_ = ((size_t)0ULL);
v___x_1764_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18_spec__22(v_sz_1762_, v___x_1763_, v_elems_1761_);
return v___x_1764_;
}
else
{
lean_object* v___x_1765_; lean_object* v___x_1766_; lean_object* v___x_1767_; lean_object* v___x_1768_; lean_object* v___x_1769_; lean_object* v___x_1770_; lean_object* v___x_1771_; 
v___x_1765_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_1766_ = lean_unsigned_to_nat(80u);
v___x_1767_ = l_Lean_Json_pretty(v_x_1760_, v___x_1766_);
v___x_1768_ = lean_string_append(v___x_1765_, v___x_1767_);
lean_dec_ref(v___x_1767_);
v___x_1769_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_1770_ = lean_string_append(v___x_1768_, v___x_1769_);
v___x_1771_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1771_, 0, v___x_1770_);
return v___x_1771_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16(lean_object* v_j_1774_, lean_object* v_key_1775_){
_start:
{
lean_object* v___x_1776_; 
v___x_1776_ = l_Lean_Json_getObjVal_x3f(v_j_1774_, v_key_1775_);
if (lean_obj_tag(v___x_1776_) == 0)
{
lean_object* v___x_1777_; 
lean_dec_ref_known(v___x_1776_, 1);
v___x_1777_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___closed__0));
return v___x_1777_;
}
else
{
lean_object* v_a_1778_; lean_object* v___x_1780_; uint8_t v_isShared_1781_; uint8_t v_isSharedCheck_1803_; 
v_a_1778_ = lean_ctor_get(v___x_1776_, 0);
v_isSharedCheck_1803_ = !lean_is_exclusive(v___x_1776_);
if (v_isSharedCheck_1803_ == 0)
{
v___x_1780_ = v___x_1776_;
v_isShared_1781_ = v_isSharedCheck_1803_;
goto v_resetjp_1779_;
}
else
{
lean_inc(v_a_1778_);
lean_dec(v___x_1776_);
v___x_1780_ = lean_box(0);
v_isShared_1781_ = v_isSharedCheck_1803_;
goto v_resetjp_1779_;
}
v_resetjp_1779_:
{
if (lean_obj_tag(v_a_1778_) == 0)
{
lean_object* v___x_1782_; 
lean_del_object(v___x_1780_);
v___x_1782_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___closed__0));
return v___x_1782_;
}
else
{
lean_object* v___x_1783_; 
v___x_1783_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16_spec__18(v_a_1778_);
if (lean_obj_tag(v___x_1783_) == 0)
{
lean_object* v_a_1784_; lean_object* v___x_1786_; uint8_t v_isShared_1787_; uint8_t v_isSharedCheck_1791_; 
lean_del_object(v___x_1780_);
v_a_1784_ = lean_ctor_get(v___x_1783_, 0);
v_isSharedCheck_1791_ = !lean_is_exclusive(v___x_1783_);
if (v_isSharedCheck_1791_ == 0)
{
v___x_1786_ = v___x_1783_;
v_isShared_1787_ = v_isSharedCheck_1791_;
goto v_resetjp_1785_;
}
else
{
lean_inc(v_a_1784_);
lean_dec(v___x_1783_);
v___x_1786_ = lean_box(0);
v_isShared_1787_ = v_isSharedCheck_1791_;
goto v_resetjp_1785_;
}
v_resetjp_1785_:
{
lean_object* v___x_1789_; 
if (v_isShared_1787_ == 0)
{
v___x_1789_ = v___x_1786_;
goto v_reusejp_1788_;
}
else
{
lean_object* v_reuseFailAlloc_1790_; 
v_reuseFailAlloc_1790_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1790_, 0, v_a_1784_);
v___x_1789_ = v_reuseFailAlloc_1790_;
goto v_reusejp_1788_;
}
v_reusejp_1788_:
{
return v___x_1789_;
}
}
}
else
{
lean_object* v_a_1792_; lean_object* v___x_1794_; uint8_t v_isShared_1795_; uint8_t v_isSharedCheck_1802_; 
v_a_1792_ = lean_ctor_get(v___x_1783_, 0);
v_isSharedCheck_1802_ = !lean_is_exclusive(v___x_1783_);
if (v_isSharedCheck_1802_ == 0)
{
v___x_1794_ = v___x_1783_;
v_isShared_1795_ = v_isSharedCheck_1802_;
goto v_resetjp_1793_;
}
else
{
lean_inc(v_a_1792_);
lean_dec(v___x_1783_);
v___x_1794_ = lean_box(0);
v_isShared_1795_ = v_isSharedCheck_1802_;
goto v_resetjp_1793_;
}
v_resetjp_1793_:
{
lean_object* v___x_1797_; 
if (v_isShared_1781_ == 0)
{
lean_ctor_set(v___x_1780_, 0, v_a_1792_);
v___x_1797_ = v___x_1780_;
goto v_reusejp_1796_;
}
else
{
lean_object* v_reuseFailAlloc_1801_; 
v_reuseFailAlloc_1801_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1801_, 0, v_a_1792_);
v___x_1797_ = v_reuseFailAlloc_1801_;
goto v_reusejp_1796_;
}
v_reusejp_1796_:
{
lean_object* v___x_1799_; 
if (v_isShared_1795_ == 0)
{
lean_ctor_set(v___x_1794_, 0, v___x_1797_);
v___x_1799_ = v___x_1794_;
goto v_reusejp_1798_;
}
else
{
lean_object* v_reuseFailAlloc_1800_; 
v_reuseFailAlloc_1800_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1800_, 0, v___x_1797_);
v___x_1799_ = v_reuseFailAlloc_1800_;
goto v_reusejp_1798_;
}
v_reusejp_1798_:
{
return v___x_1799_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16___boxed(lean_object* v_j_1804_, lean_object* v_key_1805_){
_start:
{
lean_object* v_res_1806_; 
v_res_1806_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16(v_j_1804_, v_key_1805_);
lean_dec_ref(v_key_1805_);
return v_res_1806_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13(lean_object* v_j_1807_, lean_object* v_key_1808_, lean_object* v_default_1809_){
_start:
{
lean_object* v___x_1810_; 
v___x_1810_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13_spec__16(v_j_1807_, v_key_1808_);
if (lean_obj_tag(v___x_1810_) == 0)
{
lean_object* v_a_1811_; lean_object* v___x_1813_; uint8_t v_isShared_1814_; uint8_t v_isSharedCheck_1818_; 
lean_dec_ref(v_default_1809_);
v_a_1811_ = lean_ctor_get(v___x_1810_, 0);
v_isSharedCheck_1818_ = !lean_is_exclusive(v___x_1810_);
if (v_isSharedCheck_1818_ == 0)
{
v___x_1813_ = v___x_1810_;
v_isShared_1814_ = v_isSharedCheck_1818_;
goto v_resetjp_1812_;
}
else
{
lean_inc(v_a_1811_);
lean_dec(v___x_1810_);
v___x_1813_ = lean_box(0);
v_isShared_1814_ = v_isSharedCheck_1818_;
goto v_resetjp_1812_;
}
v_resetjp_1812_:
{
lean_object* v___x_1816_; 
if (v_isShared_1814_ == 0)
{
v___x_1816_ = v___x_1813_;
goto v_reusejp_1815_;
}
else
{
lean_object* v_reuseFailAlloc_1817_; 
v_reuseFailAlloc_1817_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1817_, 0, v_a_1811_);
v___x_1816_ = v_reuseFailAlloc_1817_;
goto v_reusejp_1815_;
}
v_reusejp_1815_:
{
return v___x_1816_;
}
}
}
else
{
lean_object* v_a_1819_; lean_object* v___x_1821_; uint8_t v_isShared_1822_; uint8_t v_isSharedCheck_1830_; 
v_a_1819_ = lean_ctor_get(v___x_1810_, 0);
v_isSharedCheck_1830_ = !lean_is_exclusive(v___x_1810_);
if (v_isSharedCheck_1830_ == 0)
{
v___x_1821_ = v___x_1810_;
v_isShared_1822_ = v_isSharedCheck_1830_;
goto v_resetjp_1820_;
}
else
{
lean_inc(v_a_1819_);
lean_dec(v___x_1810_);
v___x_1821_ = lean_box(0);
v_isShared_1822_ = v_isSharedCheck_1830_;
goto v_resetjp_1820_;
}
v_resetjp_1820_:
{
if (lean_obj_tag(v_a_1819_) == 0)
{
lean_object* v___x_1824_; 
if (v_isShared_1822_ == 0)
{
lean_ctor_set(v___x_1821_, 0, v_default_1809_);
v___x_1824_ = v___x_1821_;
goto v_reusejp_1823_;
}
else
{
lean_object* v_reuseFailAlloc_1825_; 
v_reuseFailAlloc_1825_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1825_, 0, v_default_1809_);
v___x_1824_ = v_reuseFailAlloc_1825_;
goto v_reusejp_1823_;
}
v_reusejp_1823_:
{
return v___x_1824_;
}
}
else
{
lean_object* v_val_1826_; lean_object* v___x_1828_; 
lean_dec_ref(v_default_1809_);
v_val_1826_ = lean_ctor_get(v_a_1819_, 0);
lean_inc(v_val_1826_);
lean_dec_ref_known(v_a_1819_, 1);
if (v_isShared_1822_ == 0)
{
lean_ctor_set(v___x_1821_, 0, v_val_1826_);
v___x_1828_ = v___x_1821_;
goto v_reusejp_1827_;
}
else
{
lean_object* v_reuseFailAlloc_1829_; 
v_reuseFailAlloc_1829_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1829_, 0, v_val_1826_);
v___x_1828_ = v_reuseFailAlloc_1829_;
goto v_reusejp_1827_;
}
v_reusejp_1827_:
{
return v___x_1828_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13___boxed(lean_object* v_j_1831_, lean_object* v_key_1832_, lean_object* v_default_1833_){
_start:
{
lean_object* v_res_1834_; 
v_res_1834_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13(v_j_1831_, v_key_1832_, v_default_1833_);
lean_dec_ref(v_key_1832_);
return v_res_1834_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14(size_t v_sz_1839_, size_t v_i_1840_, lean_object* v_bs_1841_){
_start:
{
uint8_t v___x_1842_; 
v___x_1842_ = lean_usize_dec_lt(v_i_1840_, v_sz_1839_);
if (v___x_1842_ == 0)
{
lean_object* v___x_1843_; 
v___x_1843_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1843_, 0, v_bs_1841_);
return v___x_1843_;
}
else
{
lean_object* v_v_1844_; lean_object* v___x_1845_; lean_object* v___x_1846_; 
v_v_1844_ = lean_array_uget_borrowed(v_bs_1841_, v_i_1840_);
v___x_1845_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1));
lean_inc(v_v_1844_);
v___x_1846_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1844_, v___x_1845_);
if (lean_obj_tag(v___x_1846_) == 0)
{
lean_object* v_a_1847_; lean_object* v___x_1849_; uint8_t v_isShared_1850_; uint8_t v_isSharedCheck_1854_; 
lean_dec_ref(v_bs_1841_);
v_a_1847_ = lean_ctor_get(v___x_1846_, 0);
v_isSharedCheck_1854_ = !lean_is_exclusive(v___x_1846_);
if (v_isSharedCheck_1854_ == 0)
{
v___x_1849_ = v___x_1846_;
v_isShared_1850_ = v_isSharedCheck_1854_;
goto v_resetjp_1848_;
}
else
{
lean_inc(v_a_1847_);
lean_dec(v___x_1846_);
v___x_1849_ = lean_box(0);
v_isShared_1850_ = v_isSharedCheck_1854_;
goto v_resetjp_1848_;
}
v_resetjp_1848_:
{
lean_object* v___x_1852_; 
if (v_isShared_1850_ == 0)
{
v___x_1852_ = v___x_1849_;
goto v_reusejp_1851_;
}
else
{
lean_object* v_reuseFailAlloc_1853_; 
v_reuseFailAlloc_1853_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1853_, 0, v_a_1847_);
v___x_1852_ = v_reuseFailAlloc_1853_;
goto v_reusejp_1851_;
}
v_reusejp_1851_:
{
return v___x_1852_;
}
}
}
else
{
lean_object* v_a_1855_; lean_object* v___x_1856_; lean_object* v___x_1857_; 
v_a_1855_ = lean_ctor_get(v___x_1846_, 0);
lean_inc(v_a_1855_);
lean_dec_ref_known(v___x_1846_, 1);
v___x_1856_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
lean_inc(v_v_1844_);
v___x_1857_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1844_, v___x_1856_);
if (lean_obj_tag(v___x_1857_) == 0)
{
lean_object* v_a_1858_; lean_object* v___x_1860_; uint8_t v_isShared_1861_; uint8_t v_isSharedCheck_1865_; 
lean_dec(v_a_1855_);
lean_dec_ref(v_bs_1841_);
v_a_1858_ = lean_ctor_get(v___x_1857_, 0);
v_isSharedCheck_1865_ = !lean_is_exclusive(v___x_1857_);
if (v_isSharedCheck_1865_ == 0)
{
v___x_1860_ = v___x_1857_;
v_isShared_1861_ = v_isSharedCheck_1865_;
goto v_resetjp_1859_;
}
else
{
lean_inc(v_a_1858_);
lean_dec(v___x_1857_);
v___x_1860_ = lean_box(0);
v_isShared_1861_ = v_isSharedCheck_1865_;
goto v_resetjp_1859_;
}
v_resetjp_1859_:
{
lean_object* v___x_1863_; 
if (v_isShared_1861_ == 0)
{
v___x_1863_ = v___x_1860_;
goto v_reusejp_1862_;
}
else
{
lean_object* v_reuseFailAlloc_1864_; 
v_reuseFailAlloc_1864_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1864_, 0, v_a_1858_);
v___x_1863_ = v_reuseFailAlloc_1864_;
goto v_reusejp_1862_;
}
v_reusejp_1862_:
{
return v___x_1863_;
}
}
}
else
{
lean_object* v_a_1866_; lean_object* v___x_1867_; lean_object* v___x_1868_; 
v_a_1866_ = lean_ctor_get(v___x_1857_, 0);
lean_inc(v_a_1866_);
lean_dec_ref_known(v___x_1857_, 1);
v___x_1867_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
lean_inc(v_v_1844_);
v___x_1868_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1844_, v___x_1867_);
if (lean_obj_tag(v___x_1868_) == 0)
{
lean_object* v_a_1869_; lean_object* v___x_1871_; uint8_t v_isShared_1872_; uint8_t v_isSharedCheck_1876_; 
lean_dec(v_a_1866_);
lean_dec(v_a_1855_);
lean_dec_ref(v_bs_1841_);
v_a_1869_ = lean_ctor_get(v___x_1868_, 0);
v_isSharedCheck_1876_ = !lean_is_exclusive(v___x_1868_);
if (v_isSharedCheck_1876_ == 0)
{
v___x_1871_ = v___x_1868_;
v_isShared_1872_ = v_isSharedCheck_1876_;
goto v_resetjp_1870_;
}
else
{
lean_inc(v_a_1869_);
lean_dec(v___x_1868_);
v___x_1871_ = lean_box(0);
v_isShared_1872_ = v_isSharedCheck_1876_;
goto v_resetjp_1870_;
}
v_resetjp_1870_:
{
lean_object* v___x_1874_; 
if (v_isShared_1872_ == 0)
{
v___x_1874_ = v___x_1871_;
goto v_reusejp_1873_;
}
else
{
lean_object* v_reuseFailAlloc_1875_; 
v_reuseFailAlloc_1875_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1875_, 0, v_a_1869_);
v___x_1874_ = v_reuseFailAlloc_1875_;
goto v_reusejp_1873_;
}
v_reusejp_1873_:
{
return v___x_1874_;
}
}
}
else
{
lean_object* v_a_1877_; lean_object* v___x_1878_; lean_object* v___x_1879_; lean_object* v___x_1880_; lean_object* v___x_1881_; 
v_a_1877_ = lean_ctor_get(v___x_1868_, 0);
lean_inc(v_a_1877_);
lean_dec_ref_known(v___x_1868_, 1);
v___x_1878_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__0));
v___x_1879_ = lean_unsigned_to_nat(0u);
v___x_1880_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__1));
lean_inc(v_v_1844_);
v___x_1881_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__13(v_v_1844_, v___x_1878_, v___x_1880_);
if (lean_obj_tag(v___x_1881_) == 0)
{
lean_object* v_a_1882_; lean_object* v___x_1884_; uint8_t v_isShared_1885_; uint8_t v_isSharedCheck_1889_; 
lean_dec(v_a_1877_);
lean_dec(v_a_1866_);
lean_dec(v_a_1855_);
lean_dec_ref(v_bs_1841_);
v_a_1882_ = lean_ctor_get(v___x_1881_, 0);
v_isSharedCheck_1889_ = !lean_is_exclusive(v___x_1881_);
if (v_isSharedCheck_1889_ == 0)
{
v___x_1884_ = v___x_1881_;
v_isShared_1885_ = v_isSharedCheck_1889_;
goto v_resetjp_1883_;
}
else
{
lean_inc(v_a_1882_);
lean_dec(v___x_1881_);
v___x_1884_ = lean_box(0);
v_isShared_1885_ = v_isSharedCheck_1889_;
goto v_resetjp_1883_;
}
v_resetjp_1883_:
{
lean_object* v___x_1887_; 
if (v_isShared_1885_ == 0)
{
v___x_1887_ = v___x_1884_;
goto v_reusejp_1886_;
}
else
{
lean_object* v_reuseFailAlloc_1888_; 
v_reuseFailAlloc_1888_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1888_, 0, v_a_1882_);
v___x_1887_ = v_reuseFailAlloc_1888_;
goto v_reusejp_1886_;
}
v_reusejp_1886_:
{
return v___x_1887_;
}
}
}
else
{
lean_object* v_a_1890_; lean_object* v___x_1891_; lean_object* v___x_1892_; lean_object* v___x_1893_; 
v_a_1890_ = lean_ctor_get(v___x_1881_, 0);
lean_inc(v_a_1890_);
lean_dec_ref_known(v___x_1881_, 1);
v___x_1891_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___closed__2));
v___x_1892_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
lean_inc(v_v_1844_);
v___x_1893_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_v_1844_, v___x_1891_, v___x_1892_);
if (lean_obj_tag(v___x_1893_) == 0)
{
lean_object* v_a_1894_; lean_object* v___x_1896_; uint8_t v_isShared_1897_; uint8_t v_isSharedCheck_1901_; 
lean_dec(v_a_1890_);
lean_dec(v_a_1877_);
lean_dec(v_a_1866_);
lean_dec(v_a_1855_);
lean_dec_ref(v_bs_1841_);
v_a_1894_ = lean_ctor_get(v___x_1893_, 0);
v_isSharedCheck_1901_ = !lean_is_exclusive(v___x_1893_);
if (v_isSharedCheck_1901_ == 0)
{
v___x_1896_ = v___x_1893_;
v_isShared_1897_ = v_isSharedCheck_1901_;
goto v_resetjp_1895_;
}
else
{
lean_inc(v_a_1894_);
lean_dec(v___x_1893_);
v___x_1896_ = lean_box(0);
v_isShared_1897_ = v_isSharedCheck_1901_;
goto v_resetjp_1895_;
}
v_resetjp_1895_:
{
lean_object* v___x_1899_; 
if (v_isShared_1897_ == 0)
{
v___x_1899_ = v___x_1896_;
goto v_reusejp_1898_;
}
else
{
lean_object* v_reuseFailAlloc_1900_; 
v_reuseFailAlloc_1900_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1900_, 0, v_a_1894_);
v___x_1899_ = v_reuseFailAlloc_1900_;
goto v_reusejp_1898_;
}
v_reusejp_1898_:
{
return v___x_1899_;
}
}
}
else
{
lean_object* v_a_1902_; lean_object* v___x_1903_; lean_object* v___x_1904_; 
v_a_1902_ = lean_ctor_get(v___x_1893_, 0);
lean_inc(v_a_1902_);
lean_dec_ref_known(v___x_1893_, 1);
v___x_1903_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
lean_inc(v_v_1844_);
v___x_1904_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(v_v_1844_, v___x_1903_, v___x_1880_);
if (lean_obj_tag(v___x_1904_) == 0)
{
lean_object* v_a_1905_; lean_object* v___x_1907_; uint8_t v_isShared_1908_; uint8_t v_isSharedCheck_1912_; 
lean_dec(v_a_1902_);
lean_dec(v_a_1890_);
lean_dec(v_a_1877_);
lean_dec(v_a_1866_);
lean_dec(v_a_1855_);
lean_dec_ref(v_bs_1841_);
v_a_1905_ = lean_ctor_get(v___x_1904_, 0);
v_isSharedCheck_1912_ = !lean_is_exclusive(v___x_1904_);
if (v_isSharedCheck_1912_ == 0)
{
v___x_1907_ = v___x_1904_;
v_isShared_1908_ = v_isSharedCheck_1912_;
goto v_resetjp_1906_;
}
else
{
lean_inc(v_a_1905_);
lean_dec(v___x_1904_);
v___x_1907_ = lean_box(0);
v_isShared_1908_ = v_isSharedCheck_1912_;
goto v_resetjp_1906_;
}
v_resetjp_1906_:
{
lean_object* v___x_1910_; 
if (v_isShared_1908_ == 0)
{
v___x_1910_ = v___x_1907_;
goto v_reusejp_1909_;
}
else
{
lean_object* v_reuseFailAlloc_1911_; 
v_reuseFailAlloc_1911_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1911_, 0, v_a_1905_);
v___x_1910_ = v_reuseFailAlloc_1911_;
goto v_reusejp_1909_;
}
v_reusejp_1909_:
{
return v___x_1910_;
}
}
}
else
{
lean_object* v_a_1913_; lean_object* v_bs_x27_1914_; lean_object* v___x_1915_; size_t v___x_1916_; size_t v___x_1917_; lean_object* v___x_1918_; 
v_a_1913_ = lean_ctor_get(v___x_1904_, 0);
lean_inc(v_a_1913_);
lean_dec_ref_known(v___x_1904_, 1);
v_bs_x27_1914_ = lean_array_uset(v_bs_1841_, v_i_1840_, v___x_1879_);
v___x_1915_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_1915_, 0, v_a_1855_);
lean_ctor_set(v___x_1915_, 1, v_a_1866_);
lean_ctor_set(v___x_1915_, 2, v_a_1877_);
lean_ctor_set(v___x_1915_, 3, v_a_1890_);
lean_ctor_set(v___x_1915_, 4, v_a_1902_);
lean_ctor_set(v___x_1915_, 5, v_a_1913_);
v___x_1916_ = ((size_t)1ULL);
v___x_1917_ = lean_usize_add(v_i_1840_, v___x_1916_);
v___x_1918_ = lean_array_uset(v_bs_x27_1914_, v_i_1840_, v___x_1915_);
v_i_1840_ = v___x_1917_;
v_bs_1841_ = v___x_1918_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14___boxed(lean_object* v_sz_1920_, lean_object* v_i_1921_, lean_object* v_bs_1922_){
_start:
{
size_t v_sz_boxed_1923_; size_t v_i_boxed_1924_; lean_object* v_res_1925_; 
v_sz_boxed_1923_ = lean_unbox_usize(v_sz_1920_);
lean_dec(v_sz_1920_);
v_i_boxed_1924_ = lean_unbox_usize(v_i_1921_);
lean_dec(v_i_1921_);
v_res_1925_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14(v_sz_boxed_1923_, v_i_boxed_1924_, v_bs_1922_);
return v_res_1925_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12(lean_object* v_x_1926_){
_start:
{
if (lean_obj_tag(v_x_1926_) == 4)
{
lean_object* v_elems_1927_; size_t v_sz_1928_; size_t v___x_1929_; lean_object* v___x_1930_; 
v_elems_1927_ = lean_ctor_get(v_x_1926_, 0);
lean_inc_ref(v_elems_1927_);
lean_dec_ref_known(v_x_1926_, 1);
v_sz_1928_ = lean_array_size(v_elems_1927_);
v___x_1929_ = ((size_t)0ULL);
v___x_1930_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12_spec__14(v_sz_1928_, v___x_1929_, v_elems_1927_);
return v___x_1930_;
}
else
{
lean_object* v___x_1931_; lean_object* v___x_1932_; lean_object* v___x_1933_; lean_object* v___x_1934_; lean_object* v___x_1935_; lean_object* v___x_1936_; lean_object* v___x_1937_; 
v___x_1931_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_1932_ = lean_unsigned_to_nat(80u);
v___x_1933_ = l_Lean_Json_pretty(v_x_1926_, v___x_1932_);
v___x_1934_ = lean_string_append(v___x_1931_, v___x_1933_);
lean_dec_ref(v___x_1933_);
v___x_1935_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_1936_ = lean_string_append(v___x_1934_, v___x_1935_);
v___x_1937_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1937_, 0, v___x_1936_);
return v___x_1937_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10(lean_object* v_j_1938_, lean_object* v_k_1939_){
_start:
{
lean_object* v___x_1940_; lean_object* v___x_1941_; 
v___x_1940_ = l_Lean_Json_getObjValD(v_j_1938_, v_k_1939_);
v___x_1941_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10_spec__12(v___x_1940_);
return v___x_1941_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10___boxed(lean_object* v_j_1942_, lean_object* v_k_1943_){
_start:
{
lean_object* v_res_1944_; 
v_res_1944_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10(v_j_1942_, v_k_1943_);
lean_dec_ref(v_k_1943_);
return v_res_1944_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25(size_t v_sz_1948_, size_t v_i_1949_, lean_object* v_bs_1950_){
_start:
{
uint8_t v___x_1951_; 
v___x_1951_ = lean_usize_dec_lt(v_i_1949_, v_sz_1948_);
if (v___x_1951_ == 0)
{
lean_object* v___x_1952_; 
v___x_1952_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1952_, 0, v_bs_1950_);
return v___x_1952_;
}
else
{
lean_object* v_v_1953_; lean_object* v___x_1954_; lean_object* v___x_1955_; 
v_v_1953_ = lean_array_uget_borrowed(v_bs_1950_, v_i_1949_);
v___x_1954_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__0));
lean_inc(v_v_1953_);
v___x_1955_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1953_, v___x_1954_);
if (lean_obj_tag(v___x_1955_) == 0)
{
lean_object* v_a_1956_; lean_object* v___x_1958_; uint8_t v_isShared_1959_; uint8_t v_isSharedCheck_1963_; 
lean_dec_ref(v_bs_1950_);
v_a_1956_ = lean_ctor_get(v___x_1955_, 0);
v_isSharedCheck_1963_ = !lean_is_exclusive(v___x_1955_);
if (v_isSharedCheck_1963_ == 0)
{
v___x_1958_ = v___x_1955_;
v_isShared_1959_ = v_isSharedCheck_1963_;
goto v_resetjp_1957_;
}
else
{
lean_inc(v_a_1956_);
lean_dec(v___x_1955_);
v___x_1958_ = lean_box(0);
v_isShared_1959_ = v_isSharedCheck_1963_;
goto v_resetjp_1957_;
}
v_resetjp_1957_:
{
lean_object* v___x_1961_; 
if (v_isShared_1959_ == 0)
{
v___x_1961_ = v___x_1958_;
goto v_reusejp_1960_;
}
else
{
lean_object* v_reuseFailAlloc_1962_; 
v_reuseFailAlloc_1962_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1962_, 0, v_a_1956_);
v___x_1961_ = v_reuseFailAlloc_1962_;
goto v_reusejp_1960_;
}
v_reusejp_1960_:
{
return v___x_1961_;
}
}
}
else
{
lean_object* v_a_1964_; lean_object* v___x_1965_; lean_object* v___x_1966_; 
v_a_1964_ = lean_ctor_get(v___x_1955_, 0);
lean_inc(v_a_1964_);
lean_dec_ref_known(v___x_1955_, 1);
v___x_1965_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__1));
lean_inc(v_v_1953_);
v___x_1966_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1953_, v___x_1965_);
if (lean_obj_tag(v___x_1966_) == 0)
{
lean_object* v_a_1967_; lean_object* v___x_1969_; uint8_t v_isShared_1970_; uint8_t v_isSharedCheck_1974_; 
lean_dec(v_a_1964_);
lean_dec_ref(v_bs_1950_);
v_a_1967_ = lean_ctor_get(v___x_1966_, 0);
v_isSharedCheck_1974_ = !lean_is_exclusive(v___x_1966_);
if (v_isSharedCheck_1974_ == 0)
{
v___x_1969_ = v___x_1966_;
v_isShared_1970_ = v_isSharedCheck_1974_;
goto v_resetjp_1968_;
}
else
{
lean_inc(v_a_1967_);
lean_dec(v___x_1966_);
v___x_1969_ = lean_box(0);
v_isShared_1970_ = v_isSharedCheck_1974_;
goto v_resetjp_1968_;
}
v_resetjp_1968_:
{
lean_object* v___x_1972_; 
if (v_isShared_1970_ == 0)
{
v___x_1972_ = v___x_1969_;
goto v_reusejp_1971_;
}
else
{
lean_object* v_reuseFailAlloc_1973_; 
v_reuseFailAlloc_1973_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1973_, 0, v_a_1967_);
v___x_1972_ = v_reuseFailAlloc_1973_;
goto v_reusejp_1971_;
}
v_reusejp_1971_:
{
return v___x_1972_;
}
}
}
else
{
lean_object* v_a_1975_; lean_object* v___x_1976_; lean_object* v___x_1977_; 
v_a_1975_ = lean_ctor_get(v___x_1966_, 0);
lean_inc(v_a_1975_);
lean_dec_ref_known(v___x_1966_, 1);
v___x_1976_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___closed__2));
lean_inc(v_v_1953_);
v___x_1977_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_1953_, v___x_1976_);
if (lean_obj_tag(v___x_1977_) == 0)
{
lean_object* v_a_1978_; lean_object* v___x_1980_; uint8_t v_isShared_1981_; uint8_t v_isSharedCheck_1985_; 
lean_dec(v_a_1975_);
lean_dec(v_a_1964_);
lean_dec_ref(v_bs_1950_);
v_a_1978_ = lean_ctor_get(v___x_1977_, 0);
v_isSharedCheck_1985_ = !lean_is_exclusive(v___x_1977_);
if (v_isSharedCheck_1985_ == 0)
{
v___x_1980_ = v___x_1977_;
v_isShared_1981_ = v_isSharedCheck_1985_;
goto v_resetjp_1979_;
}
else
{
lean_inc(v_a_1978_);
lean_dec(v___x_1977_);
v___x_1980_ = lean_box(0);
v_isShared_1981_ = v_isSharedCheck_1985_;
goto v_resetjp_1979_;
}
v_resetjp_1979_:
{
lean_object* v___x_1983_; 
if (v_isShared_1981_ == 0)
{
v___x_1983_ = v___x_1980_;
goto v_reusejp_1982_;
}
else
{
lean_object* v_reuseFailAlloc_1984_; 
v_reuseFailAlloc_1984_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1984_, 0, v_a_1978_);
v___x_1983_ = v_reuseFailAlloc_1984_;
goto v_reusejp_1982_;
}
v_reusejp_1982_:
{
return v___x_1983_;
}
}
}
else
{
lean_object* v_a_1986_; lean_object* v___x_1987_; lean_object* v___x_1988_; lean_object* v___x_1989_; 
v_a_1986_ = lean_ctor_get(v___x_1977_, 0);
lean_inc(v_a_1986_);
lean_dec_ref_known(v___x_1977_, 1);
v___x_1987_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1));
v___x_1988_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
lean_inc(v_v_1953_);
v___x_1989_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_v_1953_, v___x_1987_, v___x_1988_);
if (lean_obj_tag(v___x_1989_) == 0)
{
lean_object* v_a_1990_; lean_object* v___x_1992_; uint8_t v_isShared_1993_; uint8_t v_isSharedCheck_1997_; 
lean_dec(v_a_1986_);
lean_dec(v_a_1975_);
lean_dec(v_a_1964_);
lean_dec_ref(v_bs_1950_);
v_a_1990_ = lean_ctor_get(v___x_1989_, 0);
v_isSharedCheck_1997_ = !lean_is_exclusive(v___x_1989_);
if (v_isSharedCheck_1997_ == 0)
{
v___x_1992_ = v___x_1989_;
v_isShared_1993_ = v_isSharedCheck_1997_;
goto v_resetjp_1991_;
}
else
{
lean_inc(v_a_1990_);
lean_dec(v___x_1989_);
v___x_1992_ = lean_box(0);
v_isShared_1993_ = v_isSharedCheck_1997_;
goto v_resetjp_1991_;
}
v_resetjp_1991_:
{
lean_object* v___x_1995_; 
if (v_isShared_1993_ == 0)
{
v___x_1995_ = v___x_1992_;
goto v_reusejp_1994_;
}
else
{
lean_object* v_reuseFailAlloc_1996_; 
v_reuseFailAlloc_1996_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1996_, 0, v_a_1990_);
v___x_1995_ = v_reuseFailAlloc_1996_;
goto v_reusejp_1994_;
}
v_reusejp_1994_:
{
return v___x_1995_;
}
}
}
else
{
lean_object* v_a_1998_; lean_object* v___x_1999_; lean_object* v_bs_x27_2000_; lean_object* v___x_2001_; size_t v___x_2002_; size_t v___x_2003_; lean_object* v___x_2004_; 
v_a_1998_ = lean_ctor_get(v___x_1989_, 0);
lean_inc(v_a_1998_);
lean_dec_ref_known(v___x_1989_, 1);
v___x_1999_ = lean_unsigned_to_nat(0u);
v_bs_x27_2000_ = lean_array_uset(v_bs_1950_, v_i_1949_, v___x_1999_);
v___x_2001_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2001_, 0, v_a_1964_);
lean_ctor_set(v___x_2001_, 1, v_a_1975_);
lean_ctor_set(v___x_2001_, 2, v_a_1986_);
lean_ctor_set(v___x_2001_, 3, v_a_1998_);
v___x_2002_ = ((size_t)1ULL);
v___x_2003_ = lean_usize_add(v_i_1949_, v___x_2002_);
v___x_2004_ = lean_array_uset(v_bs_x27_2000_, v_i_1949_, v___x_2001_);
v_i_1949_ = v___x_2003_;
v_bs_1950_ = v___x_2004_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25___boxed(lean_object* v_sz_2006_, lean_object* v_i_2007_, lean_object* v_bs_2008_){
_start:
{
size_t v_sz_boxed_2009_; size_t v_i_boxed_2010_; lean_object* v_res_2011_; 
v_sz_boxed_2009_ = lean_unbox_usize(v_sz_2006_);
lean_dec(v_sz_2006_);
v_i_boxed_2010_ = lean_unbox_usize(v_i_2007_);
lean_dec(v_i_2007_);
v_res_2011_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25(v_sz_boxed_2009_, v_i_boxed_2010_, v_bs_2008_);
return v_res_2011_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22(lean_object* v_x_2012_){
_start:
{
if (lean_obj_tag(v_x_2012_) == 4)
{
lean_object* v_elems_2013_; size_t v_sz_2014_; size_t v___x_2015_; lean_object* v___x_2016_; 
v_elems_2013_ = lean_ctor_get(v_x_2012_, 0);
lean_inc_ref(v_elems_2013_);
lean_dec_ref_known(v_x_2012_, 1);
v_sz_2014_ = lean_array_size(v_elems_2013_);
v___x_2015_ = ((size_t)0ULL);
v___x_2016_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22_spec__25(v_sz_2014_, v___x_2015_, v_elems_2013_);
return v___x_2016_;
}
else
{
lean_object* v___x_2017_; lean_object* v___x_2018_; lean_object* v___x_2019_; lean_object* v___x_2020_; lean_object* v___x_2021_; lean_object* v___x_2022_; lean_object* v___x_2023_; 
v___x_2017_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_2018_ = lean_unsigned_to_nat(80u);
v___x_2019_ = l_Lean_Json_pretty(v_x_2012_, v___x_2018_);
v___x_2020_ = lean_string_append(v___x_2017_, v___x_2019_);
lean_dec_ref(v___x_2019_);
v___x_2021_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_2022_ = lean_string_append(v___x_2020_, v___x_2021_);
v___x_2023_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2023_, 0, v___x_2022_);
return v___x_2023_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20(lean_object* v_j_2026_, lean_object* v_key_2027_){
_start:
{
lean_object* v___x_2028_; 
v___x_2028_ = l_Lean_Json_getObjVal_x3f(v_j_2026_, v_key_2027_);
if (lean_obj_tag(v___x_2028_) == 0)
{
lean_object* v___x_2029_; 
lean_dec_ref_known(v___x_2028_, 1);
v___x_2029_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___closed__0));
return v___x_2029_;
}
else
{
lean_object* v_a_2030_; lean_object* v___x_2032_; uint8_t v_isShared_2033_; uint8_t v_isSharedCheck_2055_; 
v_a_2030_ = lean_ctor_get(v___x_2028_, 0);
v_isSharedCheck_2055_ = !lean_is_exclusive(v___x_2028_);
if (v_isSharedCheck_2055_ == 0)
{
v___x_2032_ = v___x_2028_;
v_isShared_2033_ = v_isSharedCheck_2055_;
goto v_resetjp_2031_;
}
else
{
lean_inc(v_a_2030_);
lean_dec(v___x_2028_);
v___x_2032_ = lean_box(0);
v_isShared_2033_ = v_isSharedCheck_2055_;
goto v_resetjp_2031_;
}
v_resetjp_2031_:
{
if (lean_obj_tag(v_a_2030_) == 0)
{
lean_object* v___x_2034_; 
lean_del_object(v___x_2032_);
v___x_2034_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___closed__0));
return v___x_2034_;
}
else
{
lean_object* v___x_2035_; 
v___x_2035_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20_spec__22(v_a_2030_);
if (lean_obj_tag(v___x_2035_) == 0)
{
lean_object* v_a_2036_; lean_object* v___x_2038_; uint8_t v_isShared_2039_; uint8_t v_isSharedCheck_2043_; 
lean_del_object(v___x_2032_);
v_a_2036_ = lean_ctor_get(v___x_2035_, 0);
v_isSharedCheck_2043_ = !lean_is_exclusive(v___x_2035_);
if (v_isSharedCheck_2043_ == 0)
{
v___x_2038_ = v___x_2035_;
v_isShared_2039_ = v_isSharedCheck_2043_;
goto v_resetjp_2037_;
}
else
{
lean_inc(v_a_2036_);
lean_dec(v___x_2035_);
v___x_2038_ = lean_box(0);
v_isShared_2039_ = v_isSharedCheck_2043_;
goto v_resetjp_2037_;
}
v_resetjp_2037_:
{
lean_object* v___x_2041_; 
if (v_isShared_2039_ == 0)
{
v___x_2041_ = v___x_2038_;
goto v_reusejp_2040_;
}
else
{
lean_object* v_reuseFailAlloc_2042_; 
v_reuseFailAlloc_2042_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2042_, 0, v_a_2036_);
v___x_2041_ = v_reuseFailAlloc_2042_;
goto v_reusejp_2040_;
}
v_reusejp_2040_:
{
return v___x_2041_;
}
}
}
else
{
lean_object* v_a_2044_; lean_object* v___x_2046_; uint8_t v_isShared_2047_; uint8_t v_isSharedCheck_2054_; 
v_a_2044_ = lean_ctor_get(v___x_2035_, 0);
v_isSharedCheck_2054_ = !lean_is_exclusive(v___x_2035_);
if (v_isSharedCheck_2054_ == 0)
{
v___x_2046_ = v___x_2035_;
v_isShared_2047_ = v_isSharedCheck_2054_;
goto v_resetjp_2045_;
}
else
{
lean_inc(v_a_2044_);
lean_dec(v___x_2035_);
v___x_2046_ = lean_box(0);
v_isShared_2047_ = v_isSharedCheck_2054_;
goto v_resetjp_2045_;
}
v_resetjp_2045_:
{
lean_object* v___x_2049_; 
if (v_isShared_2033_ == 0)
{
lean_ctor_set(v___x_2032_, 0, v_a_2044_);
v___x_2049_ = v___x_2032_;
goto v_reusejp_2048_;
}
else
{
lean_object* v_reuseFailAlloc_2053_; 
v_reuseFailAlloc_2053_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2053_, 0, v_a_2044_);
v___x_2049_ = v_reuseFailAlloc_2053_;
goto v_reusejp_2048_;
}
v_reusejp_2048_:
{
lean_object* v___x_2051_; 
if (v_isShared_2047_ == 0)
{
lean_ctor_set(v___x_2046_, 0, v___x_2049_);
v___x_2051_ = v___x_2046_;
goto v_reusejp_2050_;
}
else
{
lean_object* v_reuseFailAlloc_2052_; 
v_reuseFailAlloc_2052_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2052_, 0, v___x_2049_);
v___x_2051_ = v_reuseFailAlloc_2052_;
goto v_reusejp_2050_;
}
v_reusejp_2050_:
{
return v___x_2051_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20___boxed(lean_object* v_j_2056_, lean_object* v_key_2057_){
_start:
{
lean_object* v_res_2058_; 
v_res_2058_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20(v_j_2056_, v_key_2057_);
lean_dec_ref(v_key_2057_);
return v_res_2058_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17(lean_object* v_j_2059_, lean_object* v_key_2060_, lean_object* v_default_2061_){
_start:
{
lean_object* v___x_2062_; 
v___x_2062_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17_spec__20(v_j_2059_, v_key_2060_);
if (lean_obj_tag(v___x_2062_) == 0)
{
lean_object* v_a_2063_; lean_object* v___x_2065_; uint8_t v_isShared_2066_; uint8_t v_isSharedCheck_2070_; 
lean_dec_ref(v_default_2061_);
v_a_2063_ = lean_ctor_get(v___x_2062_, 0);
v_isSharedCheck_2070_ = !lean_is_exclusive(v___x_2062_);
if (v_isSharedCheck_2070_ == 0)
{
v___x_2065_ = v___x_2062_;
v_isShared_2066_ = v_isSharedCheck_2070_;
goto v_resetjp_2064_;
}
else
{
lean_inc(v_a_2063_);
lean_dec(v___x_2062_);
v___x_2065_ = lean_box(0);
v_isShared_2066_ = v_isSharedCheck_2070_;
goto v_resetjp_2064_;
}
v_resetjp_2064_:
{
lean_object* v___x_2068_; 
if (v_isShared_2066_ == 0)
{
v___x_2068_ = v___x_2065_;
goto v_reusejp_2067_;
}
else
{
lean_object* v_reuseFailAlloc_2069_; 
v_reuseFailAlloc_2069_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2069_, 0, v_a_2063_);
v___x_2068_ = v_reuseFailAlloc_2069_;
goto v_reusejp_2067_;
}
v_reusejp_2067_:
{
return v___x_2068_;
}
}
}
else
{
lean_object* v_a_2071_; lean_object* v___x_2073_; uint8_t v_isShared_2074_; uint8_t v_isSharedCheck_2082_; 
v_a_2071_ = lean_ctor_get(v___x_2062_, 0);
v_isSharedCheck_2082_ = !lean_is_exclusive(v___x_2062_);
if (v_isSharedCheck_2082_ == 0)
{
v___x_2073_ = v___x_2062_;
v_isShared_2074_ = v_isSharedCheck_2082_;
goto v_resetjp_2072_;
}
else
{
lean_inc(v_a_2071_);
lean_dec(v___x_2062_);
v___x_2073_ = lean_box(0);
v_isShared_2074_ = v_isSharedCheck_2082_;
goto v_resetjp_2072_;
}
v_resetjp_2072_:
{
if (lean_obj_tag(v_a_2071_) == 0)
{
lean_object* v___x_2076_; 
if (v_isShared_2074_ == 0)
{
lean_ctor_set(v___x_2073_, 0, v_default_2061_);
v___x_2076_ = v___x_2073_;
goto v_reusejp_2075_;
}
else
{
lean_object* v_reuseFailAlloc_2077_; 
v_reuseFailAlloc_2077_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2077_, 0, v_default_2061_);
v___x_2076_ = v_reuseFailAlloc_2077_;
goto v_reusejp_2075_;
}
v_reusejp_2075_:
{
return v___x_2076_;
}
}
else
{
lean_object* v_val_2078_; lean_object* v___x_2080_; 
lean_dec_ref(v_default_2061_);
v_val_2078_ = lean_ctor_get(v_a_2071_, 0);
lean_inc(v_val_2078_);
lean_dec_ref_known(v_a_2071_, 1);
if (v_isShared_2074_ == 0)
{
lean_ctor_set(v___x_2073_, 0, v_val_2078_);
v___x_2080_ = v___x_2073_;
goto v_reusejp_2079_;
}
else
{
lean_object* v_reuseFailAlloc_2081_; 
v_reuseFailAlloc_2081_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2081_, 0, v_val_2078_);
v___x_2080_ = v_reuseFailAlloc_2081_;
goto v_reusejp_2079_;
}
v_reusejp_2079_:
{
return v___x_2080_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17___boxed(lean_object* v_j_2083_, lean_object* v_key_2084_, lean_object* v_default_2085_){
_start:
{
lean_object* v_res_2086_; 
v_res_2086_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17(v_j_2083_, v_key_2084_, v_default_2085_);
lean_dec_ref(v_key_2084_);
return v_res_2086_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18(size_t v_sz_2093_, size_t v_i_2094_, lean_object* v_bs_2095_){
_start:
{
uint8_t v___x_2096_; 
v___x_2096_ = lean_usize_dec_lt(v_i_2094_, v_sz_2093_);
if (v___x_2096_ == 0)
{
lean_object* v___x_2097_; 
v___x_2097_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2097_, 0, v_bs_2095_);
return v___x_2097_;
}
else
{
lean_object* v_v_2098_; lean_object* v___x_2099_; lean_object* v___x_2100_; 
v_v_2098_ = lean_array_uget_borrowed(v_bs_2095_, v_i_2094_);
v___x_2099_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0));
lean_inc(v_v_2098_);
v___x_2100_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_2098_, v___x_2099_);
if (lean_obj_tag(v___x_2100_) == 0)
{
lean_object* v_a_2101_; lean_object* v___x_2103_; uint8_t v_isShared_2104_; uint8_t v_isSharedCheck_2108_; 
lean_dec_ref(v_bs_2095_);
v_a_2101_ = lean_ctor_get(v___x_2100_, 0);
v_isSharedCheck_2108_ = !lean_is_exclusive(v___x_2100_);
if (v_isSharedCheck_2108_ == 0)
{
v___x_2103_ = v___x_2100_;
v_isShared_2104_ = v_isSharedCheck_2108_;
goto v_resetjp_2102_;
}
else
{
lean_inc(v_a_2101_);
lean_dec(v___x_2100_);
v___x_2103_ = lean_box(0);
v_isShared_2104_ = v_isSharedCheck_2108_;
goto v_resetjp_2102_;
}
v_resetjp_2102_:
{
lean_object* v___x_2106_; 
if (v_isShared_2104_ == 0)
{
v___x_2106_ = v___x_2103_;
goto v_reusejp_2105_;
}
else
{
lean_object* v_reuseFailAlloc_2107_; 
v_reuseFailAlloc_2107_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2107_, 0, v_a_2101_);
v___x_2106_ = v_reuseFailAlloc_2107_;
goto v_reusejp_2105_;
}
v_reusejp_2105_:
{
return v___x_2106_;
}
}
}
else
{
lean_object* v_a_2109_; lean_object* v___x_2110_; lean_object* v___x_2111_; 
v_a_2109_ = lean_ctor_get(v___x_2100_, 0);
lean_inc(v_a_2109_);
lean_dec_ref_known(v___x_2100_, 1);
v___x_2110_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__0));
lean_inc(v_v_2098_);
v___x_2111_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__0(v_v_2098_, v___x_2110_);
if (lean_obj_tag(v___x_2111_) == 0)
{
lean_object* v_a_2112_; lean_object* v___x_2114_; uint8_t v_isShared_2115_; uint8_t v_isSharedCheck_2119_; 
lean_dec(v_a_2109_);
lean_dec_ref(v_bs_2095_);
v_a_2112_ = lean_ctor_get(v___x_2111_, 0);
v_isSharedCheck_2119_ = !lean_is_exclusive(v___x_2111_);
if (v_isSharedCheck_2119_ == 0)
{
v___x_2114_ = v___x_2111_;
v_isShared_2115_ = v_isSharedCheck_2119_;
goto v_resetjp_2113_;
}
else
{
lean_inc(v_a_2112_);
lean_dec(v___x_2111_);
v___x_2114_ = lean_box(0);
v_isShared_2115_ = v_isSharedCheck_2119_;
goto v_resetjp_2113_;
}
v_resetjp_2113_:
{
lean_object* v___x_2117_; 
if (v_isShared_2115_ == 0)
{
v___x_2117_ = v___x_2114_;
goto v_reusejp_2116_;
}
else
{
lean_object* v_reuseFailAlloc_2118_; 
v_reuseFailAlloc_2118_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2118_, 0, v_a_2112_);
v___x_2117_ = v_reuseFailAlloc_2118_;
goto v_reusejp_2116_;
}
v_reusejp_2116_:
{
return v___x_2117_;
}
}
}
else
{
lean_object* v_a_2120_; lean_object* v___x_2121_; lean_object* v___x_2122_; lean_object* v___x_2123_; lean_object* v___x_2124_; 
v_a_2120_ = lean_ctor_get(v___x_2111_, 0);
lean_inc(v_a_2120_);
lean_dec_ref_known(v___x_2111_, 1);
v___x_2121_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__1));
v___x_2122_ = lean_unsigned_to_nat(0u);
v___x_2123_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__2));
lean_inc(v_v_2098_);
v___x_2124_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(v_v_2098_, v___x_2121_, v___x_2123_);
if (lean_obj_tag(v___x_2124_) == 0)
{
lean_object* v_a_2125_; lean_object* v___x_2127_; uint8_t v_isShared_2128_; uint8_t v_isSharedCheck_2132_; 
lean_dec(v_a_2120_);
lean_dec(v_a_2109_);
lean_dec_ref(v_bs_2095_);
v_a_2125_ = lean_ctor_get(v___x_2124_, 0);
v_isSharedCheck_2132_ = !lean_is_exclusive(v___x_2124_);
if (v_isSharedCheck_2132_ == 0)
{
v___x_2127_ = v___x_2124_;
v_isShared_2128_ = v_isSharedCheck_2132_;
goto v_resetjp_2126_;
}
else
{
lean_inc(v_a_2125_);
lean_dec(v___x_2124_);
v___x_2127_ = lean_box(0);
v_isShared_2128_ = v_isSharedCheck_2132_;
goto v_resetjp_2126_;
}
v_resetjp_2126_:
{
lean_object* v___x_2130_; 
if (v_isShared_2128_ == 0)
{
v___x_2130_ = v___x_2127_;
goto v_reusejp_2129_;
}
else
{
lean_object* v_reuseFailAlloc_2131_; 
v_reuseFailAlloc_2131_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2131_, 0, v_a_2125_);
v___x_2130_ = v_reuseFailAlloc_2131_;
goto v_reusejp_2129_;
}
v_reusejp_2129_:
{
return v___x_2130_;
}
}
}
else
{
lean_object* v_a_2133_; lean_object* v___x_2134_; lean_object* v___x_2135_; 
v_a_2133_ = lean_ctor_get(v___x_2124_, 0);
lean_inc(v_a_2133_);
lean_dec_ref_known(v___x_2124_, 1);
v___x_2134_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__3));
lean_inc(v_v_2098_);
v___x_2135_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__17(v_v_2098_, v___x_2134_, v___x_2123_);
if (lean_obj_tag(v___x_2135_) == 0)
{
lean_object* v_a_2136_; lean_object* v___x_2138_; uint8_t v_isShared_2139_; uint8_t v_isSharedCheck_2143_; 
lean_dec(v_a_2133_);
lean_dec(v_a_2120_);
lean_dec(v_a_2109_);
lean_dec_ref(v_bs_2095_);
v_a_2136_ = lean_ctor_get(v___x_2135_, 0);
v_isSharedCheck_2143_ = !lean_is_exclusive(v___x_2135_);
if (v_isSharedCheck_2143_ == 0)
{
v___x_2138_ = v___x_2135_;
v_isShared_2139_ = v_isSharedCheck_2143_;
goto v_resetjp_2137_;
}
else
{
lean_inc(v_a_2136_);
lean_dec(v___x_2135_);
v___x_2138_ = lean_box(0);
v_isShared_2139_ = v_isSharedCheck_2143_;
goto v_resetjp_2137_;
}
v_resetjp_2137_:
{
lean_object* v___x_2141_; 
if (v_isShared_2139_ == 0)
{
v___x_2141_ = v___x_2138_;
goto v_reusejp_2140_;
}
else
{
lean_object* v_reuseFailAlloc_2142_; 
v_reuseFailAlloc_2142_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2142_, 0, v_a_2136_);
v___x_2141_ = v_reuseFailAlloc_2142_;
goto v_reusejp_2140_;
}
v_reusejp_2140_:
{
return v___x_2141_;
}
}
}
else
{
lean_object* v_a_2144_; lean_object* v___x_2145_; lean_object* v___x_2146_; 
v_a_2144_ = lean_ctor_get(v___x_2135_, 0);
lean_inc(v_a_2144_);
lean_dec_ref_known(v___x_2135_, 1);
v___x_2145_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__4));
lean_inc(v_v_2098_);
v___x_2146_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_field_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__5(v_v_2098_, v___x_2145_);
if (lean_obj_tag(v___x_2146_) == 0)
{
lean_object* v_a_2147_; lean_object* v___x_2149_; uint8_t v_isShared_2150_; uint8_t v_isSharedCheck_2154_; 
lean_dec(v_a_2144_);
lean_dec(v_a_2133_);
lean_dec(v_a_2120_);
lean_dec(v_a_2109_);
lean_dec_ref(v_bs_2095_);
v_a_2147_ = lean_ctor_get(v___x_2146_, 0);
v_isSharedCheck_2154_ = !lean_is_exclusive(v___x_2146_);
if (v_isSharedCheck_2154_ == 0)
{
v___x_2149_ = v___x_2146_;
v_isShared_2150_ = v_isSharedCheck_2154_;
goto v_resetjp_2148_;
}
else
{
lean_inc(v_a_2147_);
lean_dec(v___x_2146_);
v___x_2149_ = lean_box(0);
v_isShared_2150_ = v_isSharedCheck_2154_;
goto v_resetjp_2148_;
}
v_resetjp_2148_:
{
lean_object* v___x_2152_; 
if (v_isShared_2150_ == 0)
{
v___x_2152_ = v___x_2149_;
goto v_reusejp_2151_;
}
else
{
lean_object* v_reuseFailAlloc_2153_; 
v_reuseFailAlloc_2153_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2153_, 0, v_a_2147_);
v___x_2152_ = v_reuseFailAlloc_2153_;
goto v_reusejp_2151_;
}
v_reusejp_2151_:
{
return v___x_2152_;
}
}
}
else
{
lean_object* v_a_2155_; lean_object* v___x_2156_; lean_object* v___x_2157_; lean_object* v___x_2158_; 
v_a_2155_ = lean_ctor_get(v___x_2146_, 0);
lean_inc(v_a_2155_);
lean_dec_ref_known(v___x_2146_, 1);
v___x_2156_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4));
v___x_2157_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5);
lean_inc(v_v_2098_);
v___x_2158_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__6(v_v_2098_, v___x_2156_, v___x_2157_);
if (lean_obj_tag(v___x_2158_) == 0)
{
lean_object* v_a_2159_; lean_object* v___x_2161_; uint8_t v_isShared_2162_; uint8_t v_isSharedCheck_2166_; 
lean_dec(v_a_2155_);
lean_dec(v_a_2144_);
lean_dec(v_a_2133_);
lean_dec(v_a_2120_);
lean_dec(v_a_2109_);
lean_dec_ref(v_bs_2095_);
v_a_2159_ = lean_ctor_get(v___x_2158_, 0);
v_isSharedCheck_2166_ = !lean_is_exclusive(v___x_2158_);
if (v_isSharedCheck_2166_ == 0)
{
v___x_2161_ = v___x_2158_;
v_isShared_2162_ = v_isSharedCheck_2166_;
goto v_resetjp_2160_;
}
else
{
lean_inc(v_a_2159_);
lean_dec(v___x_2158_);
v___x_2161_ = lean_box(0);
v_isShared_2162_ = v_isSharedCheck_2166_;
goto v_resetjp_2160_;
}
v_resetjp_2160_:
{
lean_object* v___x_2164_; 
if (v_isShared_2162_ == 0)
{
v___x_2164_ = v___x_2161_;
goto v_reusejp_2163_;
}
else
{
lean_object* v_reuseFailAlloc_2165_; 
v_reuseFailAlloc_2165_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2165_, 0, v_a_2159_);
v___x_2164_ = v_reuseFailAlloc_2165_;
goto v_reusejp_2163_;
}
v_reusejp_2163_:
{
return v___x_2164_;
}
}
}
else
{
lean_object* v_a_2167_; lean_object* v_bs_x27_2168_; lean_object* v___x_2169_; size_t v___x_2170_; size_t v___x_2171_; lean_object* v___x_2172_; 
v_a_2167_ = lean_ctor_get(v___x_2158_, 0);
lean_inc(v_a_2167_);
lean_dec_ref_known(v___x_2158_, 1);
v_bs_x27_2168_ = lean_array_uset(v_bs_2095_, v_i_2094_, v___x_2122_);
v___x_2169_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_2169_, 0, v_a_2109_);
lean_ctor_set(v___x_2169_, 1, v_a_2120_);
lean_ctor_set(v___x_2169_, 2, v_a_2133_);
lean_ctor_set(v___x_2169_, 3, v_a_2144_);
lean_ctor_set(v___x_2169_, 4, v_a_2155_);
lean_ctor_set(v___x_2169_, 5, v_a_2167_);
v___x_2170_ = ((size_t)1ULL);
v___x_2171_ = lean_usize_add(v_i_2094_, v___x_2170_);
v___x_2172_ = lean_array_uset(v_bs_x27_2168_, v_i_2094_, v___x_2169_);
v_i_2094_ = v___x_2171_;
v_bs_2095_ = v___x_2172_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___boxed(lean_object* v_sz_2174_, lean_object* v_i_2175_, lean_object* v_bs_2176_){
_start:
{
size_t v_sz_boxed_2177_; size_t v_i_boxed_2178_; lean_object* v_res_2179_; 
v_sz_boxed_2177_ = lean_unbox_usize(v_sz_2174_);
lean_dec(v_sz_2174_);
v_i_boxed_2178_ = lean_unbox_usize(v_i_2175_);
lean_dec(v_i_2175_);
v_res_2179_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18(v_sz_boxed_2177_, v_i_boxed_2178_, v_bs_2176_);
return v_res_2179_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14(lean_object* v_x_2180_){
_start:
{
if (lean_obj_tag(v_x_2180_) == 4)
{
lean_object* v_elems_2181_; size_t v_sz_2182_; size_t v___x_2183_; lean_object* v___x_2184_; 
v_elems_2181_ = lean_ctor_get(v_x_2180_, 0);
lean_inc_ref(v_elems_2181_);
lean_dec_ref_known(v_x_2180_, 1);
v_sz_2182_ = lean_array_size(v_elems_2181_);
v___x_2183_ = ((size_t)0ULL);
v___x_2184_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18(v_sz_2182_, v___x_2183_, v_elems_2181_);
return v___x_2184_;
}
else
{
lean_object* v___x_2185_; lean_object* v___x_2186_; lean_object* v___x_2187_; lean_object* v___x_2188_; lean_object* v___x_2189_; lean_object* v___x_2190_; lean_object* v___x_2191_; 
v___x_2185_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__0));
v___x_2186_ = lean_unsigned_to_nat(80u);
v___x_2187_ = l_Lean_Json_pretty(v_x_2180_, v___x_2186_);
v___x_2188_ = lean_string_append(v___x_2185_, v___x_2187_);
lean_dec_ref(v___x_2187_);
v___x_2189_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9___closed__1));
v___x_2190_ = lean_string_append(v___x_2188_, v___x_2189_);
v___x_2191_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2191_, 0, v___x_2190_);
return v___x_2191_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11(lean_object* v_j_2192_, lean_object* v_k_2193_){
_start:
{
lean_object* v___x_2194_; lean_object* v___x_2195_; 
v___x_2194_ = l_Lean_Json_getObjValD(v_j_2192_, v_k_2193_);
v___x_2195_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14(v___x_2194_);
return v___x_2195_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11___boxed(lean_object* v_j_2196_, lean_object* v_k_2197_){
_start:
{
lean_object* v_res_2198_; 
v_res_2198_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11(v_j_2196_, v_k_2197_);
lean_dec_ref(v_k_2197_);
return v_res_2198_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5(lean_object* v_launch_2202_, lean_object* v_version_2203_, lean_object* v_generatorVersion_2204_, lean_object* v_ctx_2205_, lean_object* v_command_2206_, lean_object* v_input_2207_){
_start:
{
lean_object* v___y_2210_; lean_object* v___y_2214_; lean_object* v___y_2215_; uint32_t v___y_2216_; uint32_t v___y_2221_; uint8_t v___y_2222_; lean_object* v___y_2223_; lean_object* v___y_2224_; lean_object* v___y_2227_; uint32_t v___y_2228_; lean_object* v___y_2229_; uint8_t v___y_2230_; lean_object* v___y_2237_; uint32_t v___y_2238_; uint8_t v___y_2239_; lean_object* v___y_2240_; lean_object* v___y_2251_; lean_object* v___y_2252_; lean_object* v_a_2253_; lean_object* v___x_2260_; 
lean_inc_ref(v_ctx_2205_);
v___x_2260_ = lean_apply_2(v_launch_2202_, v_ctx_2205_, lean_box(0));
if (lean_obj_tag(v___x_2260_) == 0)
{
lean_object* v_a_2261_; lean_object* v___x_2263_; uint8_t v_isShared_2264_; uint8_t v_isSharedCheck_2422_; 
v_a_2261_ = lean_ctor_get(v___x_2260_, 0);
v_isSharedCheck_2422_ = !lean_is_exclusive(v___x_2260_);
if (v_isSharedCheck_2422_ == 0)
{
v___x_2263_ = v___x_2260_;
v_isShared_2264_ = v_isSharedCheck_2422_;
goto v_resetjp_2262_;
}
else
{
lean_inc(v_a_2261_);
lean_dec(v___x_2260_);
v___x_2263_ = lean_box(0);
v_isShared_2264_ = v_isSharedCheck_2422_;
goto v_resetjp_2262_;
}
v_resetjp_2262_:
{
if (lean_obj_tag(v_a_2261_) == 0)
{
lean_object* v_a_2265_; lean_object* v___x_2267_; uint8_t v_isShared_2268_; uint8_t v_isSharedCheck_2275_; 
lean_dec(v_input_2207_);
lean_dec_ref(v_command_2206_);
lean_dec_ref(v_ctx_2205_);
lean_dec_ref(v_generatorVersion_2204_);
lean_dec_ref(v_version_2203_);
v_a_2265_ = lean_ctor_get(v_a_2261_, 0);
v_isSharedCheck_2275_ = !lean_is_exclusive(v_a_2261_);
if (v_isSharedCheck_2275_ == 0)
{
v___x_2267_ = v_a_2261_;
v_isShared_2268_ = v_isSharedCheck_2275_;
goto v_resetjp_2266_;
}
else
{
lean_inc(v_a_2265_);
lean_dec(v_a_2261_);
v___x_2267_ = lean_box(0);
v_isShared_2268_ = v_isSharedCheck_2275_;
goto v_resetjp_2266_;
}
v_resetjp_2266_:
{
lean_object* v___x_2270_; 
if (v_isShared_2268_ == 0)
{
v___x_2270_ = v___x_2267_;
goto v_reusejp_2269_;
}
else
{
lean_object* v_reuseFailAlloc_2274_; 
v_reuseFailAlloc_2274_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2274_, 0, v_a_2265_);
v___x_2270_ = v_reuseFailAlloc_2274_;
goto v_reusejp_2269_;
}
v_reusejp_2269_:
{
lean_object* v___x_2272_; 
if (v_isShared_2264_ == 0)
{
lean_ctor_set(v___x_2263_, 0, v___x_2270_);
v___x_2272_ = v___x_2263_;
goto v_reusejp_2271_;
}
else
{
lean_object* v_reuseFailAlloc_2273_; 
v_reuseFailAlloc_2273_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2273_, 0, v___x_2270_);
v___x_2272_ = v_reuseFailAlloc_2273_;
goto v_reusejp_2271_;
}
v_reusejp_2271_:
{
return v___x_2272_;
}
}
}
}
else
{
lean_object* v_a_2276_; lean_object* v___x_2278_; uint8_t v_isShared_2279_; uint8_t v_isSharedCheck_2421_; 
lean_del_object(v___x_2263_);
v_a_2276_ = lean_ctor_get(v_a_2261_, 0);
v_isSharedCheck_2421_ = !lean_is_exclusive(v_a_2261_);
if (v_isSharedCheck_2421_ == 0)
{
v___x_2278_ = v_a_2261_;
v_isShared_2279_ = v_isSharedCheck_2421_;
goto v_resetjp_2277_;
}
else
{
lean_inc(v_a_2276_);
lean_dec(v_a_2261_);
v___x_2278_ = lean_box(0);
v_isShared_2279_ = v_isSharedCheck_2421_;
goto v_resetjp_2277_;
}
v_resetjp_2277_:
{
lean_object* v_fst_2280_; lean_object* v_snd_2281_; lean_object* v___x_2282_; lean_object* v_root_2283_; lean_object* v___x_2284_; lean_object* v___x_2285_; lean_object* v___x_2286_; uint8_t v___x_2287_; uint8_t v___x_2288_; lean_object* v___x_2289_; lean_object* v___x_2290_; 
v_fst_2280_ = lean_ctor_get(v_a_2276_, 0);
lean_inc_n(v_fst_2280_, 2);
v_snd_2281_ = lean_ctor_get(v_a_2276_, 1);
lean_inc(v_snd_2281_);
lean_dec(v_a_2276_);
v___x_2282_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__4));
v_root_2283_ = lean_ctor_get(v_ctx_2205_, 1);
lean_inc_ref(v_command_2206_);
v___x_2284_ = lean_array_push(v_snd_2281_, v_command_2206_);
lean_inc_ref(v_root_2283_);
v___x_2285_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2285_, 0, v_root_2283_);
v___x_2286_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_environment(v_ctx_2205_, v_version_2203_, v_generatorVersion_2204_);
lean_dec_ref(v_ctx_2205_);
v___x_2287_ = 1;
v___x_2288_ = 0;
v___x_2289_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_2289_, 0, v___x_2282_);
lean_ctor_set(v___x_2289_, 1, v_fst_2280_);
lean_ctor_set(v___x_2289_, 2, v___x_2284_);
lean_ctor_set(v___x_2289_, 3, v___x_2285_);
lean_ctor_set(v___x_2289_, 4, v___x_2286_);
lean_ctor_set_uint8(v___x_2289_, sizeof(void*)*5, v___x_2287_);
lean_ctor_set_uint8(v___x_2289_, sizeof(void*)*5 + 1, v___x_2288_);
v___x_2290_ = lean_io_process_spawn(v___x_2289_);
if (lean_obj_tag(v___x_2290_) == 0)
{
lean_object* v_a_2291_; lean_object* v___x_2292_; 
lean_del_object(v___x_2278_);
v_a_2291_ = lean_ctor_get(v___x_2290_, 0);
lean_inc(v_a_2291_);
lean_dec_ref_known(v___x_2290_, 1);
v___x_2292_ = lean_io_process_child_take_stdin(v___x_2282_, v_a_2291_);
if (lean_obj_tag(v___x_2292_) == 0)
{
lean_object* v_a_2293_; lean_object* v_fst_2294_; lean_object* v_snd_2295_; lean_object* v___y_2390_; lean_object* v___x_2391_; lean_object* v___x_2392_; 
v_a_2293_ = lean_ctor_get(v___x_2292_, 0);
lean_inc(v_a_2293_);
lean_dec_ref_known(v___x_2292_, 1);
v_fst_2294_ = lean_ctor_get(v_a_2293_, 0);
lean_inc(v_fst_2294_);
v_snd_2295_ = lean_ctor_get(v_a_2293_, 1);
lean_inc(v_snd_2295_);
lean_dec(v_a_2293_);
v___x_2391_ = l_Lean_Json_compress(v_input_2207_);
v___x_2392_ = lean_io_prim_handle_put_str(v_fst_2294_, v___x_2391_);
lean_dec_ref(v___x_2391_);
if (lean_obj_tag(v___x_2392_) == 0)
{
lean_object* v___x_2393_; 
lean_dec_ref_known(v___x_2392_, 1);
v___x_2393_ = lean_io_prim_handle_flush(v_fst_2294_);
lean_dec(v_fst_2294_);
v___y_2390_ = v___x_2393_;
goto v___jp_2389_;
}
else
{
lean_dec(v_fst_2294_);
v___y_2390_ = v___x_2392_;
goto v___jp_2389_;
}
v___jp_2296_:
{
lean_object* v_stdout_2297_; lean_object* v_stderr_2298_; lean_object* v___f_2299_; lean_object* v___x_2300_; lean_object* v___x_2301_; lean_object* v___x_2302_; 
v_stdout_2297_ = lean_ctor_get(v_snd_2295_, 1);
v_stderr_2298_ = lean_ctor_get(v_snd_2295_, 2);
lean_inc(v_stdout_2297_);
v___f_2299_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___lam__0___boxed), 2, 1);
lean_closure_set(v___f_2299_, 0, v_stdout_2297_);
v___x_2300_ = lean_unsigned_to_nat(9u);
v___x_2301_ = lean_io_as_task(v___f_2299_, v___x_2300_);
v___x_2302_ = l_IO_FS_Handle_readToEnd(v_stderr_2298_);
if (lean_obj_tag(v___x_2302_) == 0)
{
lean_object* v_a_2303_; lean_object* v___x_2304_; lean_object* v___x_2305_; 
v_a_2303_ = lean_ctor_get(v___x_2302_, 0);
lean_inc(v_a_2303_);
lean_dec_ref_known(v___x_2302_, 1);
v___x_2304_ = lean_task_get_own(v___x_2301_);
v___x_2305_ = l_IO_ofExcept___at___00IO_Process_output_spec__0___redArg(v___x_2304_);
if (lean_obj_tag(v___x_2305_) == 0)
{
lean_object* v_a_2306_; lean_object* v___x_2307_; lean_object* v___x_2308_; 
v_a_2306_ = lean_ctor_get(v___x_2305_, 0);
lean_inc(v_a_2306_);
lean_dec_ref_known(v___x_2305_, 1);
v___x_2307_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__5));
v___x_2308_ = lean_io_process_child_wait(v___x_2307_, v_snd_2295_);
lean_dec(v_snd_2295_);
if (lean_obj_tag(v___x_2308_) == 0)
{
lean_object* v_a_2309_; lean_object* v___x_2310_; lean_object* v___x_2311_; lean_object* v___x_2312_; uint32_t v___x_2313_; uint32_t v___x_2314_; uint8_t v___x_2315_; 
v_a_2309_ = lean_ctor_get(v___x_2308_, 0);
lean_inc(v_a_2309_);
lean_dec_ref_known(v___x_2308_, 1);
v___x_2310_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__5));
v___x_2311_ = lean_string_append(v_fst_2280_, v___x_2310_);
v___x_2312_ = lean_string_append(v___x_2311_, v_command_2206_);
lean_dec_ref(v_command_2206_);
v___x_2313_ = 0;
v___x_2314_ = lean_unbox_uint32(v_a_2309_);
v___x_2315_ = lean_uint32_dec_eq(v___x_2314_, v___x_2313_);
if (v___x_2315_ == 0)
{
uint32_t v___x_2316_; uint32_t v___x_2317_; uint8_t v___x_2318_; 
lean_dec(v_a_2306_);
v___x_2316_ = 254;
v___x_2317_ = lean_unbox_uint32(v_a_2309_);
v___x_2318_ = lean_uint32_dec_eq(v___x_2317_, v___x_2316_);
if (v___x_2318_ == 0)
{
uint32_t v___x_2319_; uint32_t v___x_2320_; uint8_t v___x_2321_; 
v___x_2319_ = 255;
v___x_2320_ = lean_unbox_uint32(v_a_2309_);
v___x_2321_ = lean_uint32_dec_eq(v___x_2320_, v___x_2319_);
if (v___x_2321_ == 0)
{
uint32_t v___x_2322_; 
v___x_2322_ = lean_unbox_uint32(v_a_2309_);
lean_dec(v_a_2309_);
v___y_2227_ = v___x_2312_;
v___y_2228_ = v___x_2322_;
v___y_2229_ = v_a_2303_;
v___y_2230_ = v___x_2318_;
goto v___jp_2226_;
}
else
{
uint32_t v___x_2323_; 
v___x_2323_ = lean_unbox_uint32(v_a_2309_);
lean_dec(v_a_2309_);
v___y_2237_ = v___x_2312_;
v___y_2238_ = v___x_2323_;
v___y_2239_ = v___x_2318_;
v___y_2240_ = v_a_2303_;
goto v___jp_2236_;
}
}
else
{
uint32_t v___x_2324_; 
v___x_2324_ = lean_unbox_uint32(v_a_2309_);
lean_dec(v_a_2309_);
v___y_2237_ = v___x_2312_;
v___y_2238_ = v___x_2324_;
v___y_2239_ = v___x_2318_;
v___y_2240_ = v_a_2303_;
goto v___jp_2236_;
}
}
else
{
lean_object* v___x_2325_; 
lean_dec(v_a_2309_);
v___x_2325_ = l_Lean_Json_parse(v_a_2306_);
if (lean_obj_tag(v___x_2325_) == 0)
{
lean_object* v_a_2326_; 
v_a_2326_ = lean_ctor_get(v___x_2325_, 0);
lean_inc(v_a_2326_);
lean_dec_ref_known(v___x_2325_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2326_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2327_; lean_object* v___x_2328_; lean_object* v___x_2329_; 
v_a_2327_ = lean_ctor_get(v___x_2325_, 0);
lean_inc_n(v_a_2327_, 2);
lean_dec_ref_known(v___x_2325_, 1);
v___x_2328_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__0));
v___x_2329_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonOrigin_fromJson_spec__1(v_a_2327_, v___x_2328_);
if (lean_obj_tag(v___x_2329_) == 0)
{
lean_object* v_a_2330_; 
lean_dec(v_a_2327_);
v_a_2330_ = lean_ctor_get(v___x_2329_, 0);
lean_inc(v_a_2330_);
lean_dec_ref_known(v___x_2329_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2330_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2331_; lean_object* v___x_2332_; uint8_t v___x_2333_; 
v_a_2331_ = lean_ctor_get(v___x_2329_, 0);
lean_inc(v_a_2331_);
lean_dec_ref_known(v___x_2329_, 1);
v___x_2332_ = lean_unsigned_to_nat(1u);
v___x_2333_ = lean_nat_dec_eq(v_a_2331_, v___x_2332_);
lean_dec(v_a_2331_);
if (v___x_2333_ == 0)
{
lean_object* v___x_2334_; 
lean_dec(v_a_2327_);
v___x_2334_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__0));
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v___x_2334_;
goto v___jp_2250_;
}
else
{
lean_object* v___x_2335_; lean_object* v___x_2336_; 
v___x_2335_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__0));
lean_inc(v_a_2327_);
v___x_2336_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10(v_a_2327_, v___x_2335_);
if (lean_obj_tag(v___x_2336_) == 0)
{
lean_object* v_a_2337_; 
lean_dec(v_a_2327_);
v_a_2337_ = lean_ctor_get(v___x_2336_, 0);
lean_inc(v_a_2337_);
lean_dec_ref_known(v___x_2336_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2337_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2338_; lean_object* v___x_2339_; lean_object* v___x_2340_; 
v_a_2338_ = lean_ctor_get(v___x_2336_, 0);
lean_inc(v_a_2338_);
lean_dec_ref_known(v___x_2336_, 1);
v___x_2339_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__1));
lean_inc(v_a_2327_);
v___x_2340_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__10(v_a_2327_, v___x_2339_);
if (lean_obj_tag(v___x_2340_) == 0)
{
lean_object* v_a_2341_; 
lean_dec(v_a_2338_);
lean_dec(v_a_2327_);
v_a_2341_ = lean_ctor_get(v___x_2340_, 0);
lean_inc(v_a_2341_);
lean_dec_ref_known(v___x_2340_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2341_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2342_; lean_object* v___x_2343_; lean_object* v___x_2344_; 
v_a_2342_ = lean_ctor_get(v___x_2340_, 0);
lean_inc(v_a_2342_);
lean_dec_ref_known(v___x_2340_, 1);
v___x_2343_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
lean_inc(v_a_2327_);
v___x_2344_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11(v_a_2327_, v___x_2343_);
if (lean_obj_tag(v___x_2344_) == 0)
{
lean_object* v_a_2345_; 
lean_dec(v_a_2342_);
lean_dec(v_a_2338_);
lean_dec(v_a_2327_);
v_a_2345_ = lean_ctor_get(v___x_2344_, 0);
lean_inc(v_a_2345_);
lean_dec_ref_known(v___x_2344_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2345_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2346_; lean_object* v___x_2347_; lean_object* v___x_2348_; lean_object* v___x_2349_; lean_object* v___x_2350_; 
v_a_2346_ = lean_ctor_get(v___x_2344_, 0);
lean_inc(v_a_2346_);
lean_dec_ref_known(v___x_2344_, 1);
v___x_2347_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___closed__2));
v___x_2348_ = lean_unsigned_to_nat(0u);
v___x_2349_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__11_spec__14_spec__18___closed__2));
v___x_2350_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5_spec__12(v_a_2327_, v___x_2347_, v___x_2349_);
if (lean_obj_tag(v___x_2350_) == 0)
{
lean_object* v_a_2351_; 
lean_dec(v_a_2346_);
lean_dec(v_a_2342_);
lean_dec(v_a_2338_);
v_a_2351_ = lean_ctor_get(v___x_2350_, 0);
lean_inc(v_a_2351_);
lean_dec_ref_known(v___x_2350_, 1);
v___y_2251_ = v___x_2312_;
v___y_2252_ = v_a_2303_;
v_a_2253_ = v_a_2351_;
goto v___jp_2250_;
}
else
{
lean_object* v_a_2352_; lean_object* v___x_2353_; lean_object* v___x_2354_; uint8_t v___x_2355_; 
lean_dec_ref(v___x_2312_);
v_a_2352_ = lean_ctor_get(v___x_2350_, 0);
lean_inc(v_a_2352_);
lean_dec_ref_known(v___x_2350_, 1);
v___x_2353_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_2353_, 0, v_a_2338_);
lean_ctor_set(v___x_2353_, 1, v_a_2342_);
lean_ctor_set(v___x_2353_, 2, v_a_2346_);
lean_ctor_set(v___x_2353_, 3, v_a_2352_);
v___x_2354_ = lean_string_utf8_byte_size(v_a_2303_);
v___x_2355_ = lean_nat_dec_eq(v___x_2354_, v___x_2348_);
if (v___x_2355_ == 0)
{
lean_object* v___x_2356_; 
v___x_2356_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v_a_2303_);
if (lean_obj_tag(v___x_2356_) == 0)
{
lean_dec_ref_known(v___x_2356_, 1);
v___y_2210_ = v___x_2353_;
goto v___jp_2209_;
}
else
{
lean_object* v_a_2357_; lean_object* v___x_2359_; uint8_t v_isShared_2360_; uint8_t v_isSharedCheck_2364_; 
lean_dec_ref_known(v___x_2353_, 4);
v_a_2357_ = lean_ctor_get(v___x_2356_, 0);
v_isSharedCheck_2364_ = !lean_is_exclusive(v___x_2356_);
if (v_isSharedCheck_2364_ == 0)
{
v___x_2359_ = v___x_2356_;
v_isShared_2360_ = v_isSharedCheck_2364_;
goto v_resetjp_2358_;
}
else
{
lean_inc(v_a_2357_);
lean_dec(v___x_2356_);
v___x_2359_ = lean_box(0);
v_isShared_2360_ = v_isSharedCheck_2364_;
goto v_resetjp_2358_;
}
v_resetjp_2358_:
{
lean_object* v___x_2362_; 
if (v_isShared_2360_ == 0)
{
v___x_2362_ = v___x_2359_;
goto v_reusejp_2361_;
}
else
{
lean_object* v_reuseFailAlloc_2363_; 
v_reuseFailAlloc_2363_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2363_, 0, v_a_2357_);
v___x_2362_ = v_reuseFailAlloc_2363_;
goto v_reusejp_2361_;
}
v_reusejp_2361_:
{
return v___x_2362_;
}
}
}
}
else
{
lean_dec(v_a_2303_);
v___y_2210_ = v___x_2353_;
goto v___jp_2209_;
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
lean_object* v_a_2365_; lean_object* v___x_2367_; uint8_t v_isShared_2368_; uint8_t v_isSharedCheck_2372_; 
lean_dec(v_a_2306_);
lean_dec(v_a_2303_);
lean_dec(v_fst_2280_);
lean_dec_ref(v_command_2206_);
v_a_2365_ = lean_ctor_get(v___x_2308_, 0);
v_isSharedCheck_2372_ = !lean_is_exclusive(v___x_2308_);
if (v_isSharedCheck_2372_ == 0)
{
v___x_2367_ = v___x_2308_;
v_isShared_2368_ = v_isSharedCheck_2372_;
goto v_resetjp_2366_;
}
else
{
lean_inc(v_a_2365_);
lean_dec(v___x_2308_);
v___x_2367_ = lean_box(0);
v_isShared_2368_ = v_isSharedCheck_2372_;
goto v_resetjp_2366_;
}
v_resetjp_2366_:
{
lean_object* v___x_2370_; 
if (v_isShared_2368_ == 0)
{
v___x_2370_ = v___x_2367_;
goto v_reusejp_2369_;
}
else
{
lean_object* v_reuseFailAlloc_2371_; 
v_reuseFailAlloc_2371_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2371_, 0, v_a_2365_);
v___x_2370_ = v_reuseFailAlloc_2371_;
goto v_reusejp_2369_;
}
v_reusejp_2369_:
{
return v___x_2370_;
}
}
}
}
else
{
lean_object* v_a_2373_; lean_object* v___x_2375_; uint8_t v_isShared_2376_; uint8_t v_isSharedCheck_2380_; 
lean_dec(v_a_2303_);
lean_dec(v_snd_2295_);
lean_dec(v_fst_2280_);
lean_dec_ref(v_command_2206_);
v_a_2373_ = lean_ctor_get(v___x_2305_, 0);
v_isSharedCheck_2380_ = !lean_is_exclusive(v___x_2305_);
if (v_isSharedCheck_2380_ == 0)
{
v___x_2375_ = v___x_2305_;
v_isShared_2376_ = v_isSharedCheck_2380_;
goto v_resetjp_2374_;
}
else
{
lean_inc(v_a_2373_);
lean_dec(v___x_2305_);
v___x_2375_ = lean_box(0);
v_isShared_2376_ = v_isSharedCheck_2380_;
goto v_resetjp_2374_;
}
v_resetjp_2374_:
{
lean_object* v___x_2378_; 
if (v_isShared_2376_ == 0)
{
v___x_2378_ = v___x_2375_;
goto v_reusejp_2377_;
}
else
{
lean_object* v_reuseFailAlloc_2379_; 
v_reuseFailAlloc_2379_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2379_, 0, v_a_2373_);
v___x_2378_ = v_reuseFailAlloc_2379_;
goto v_reusejp_2377_;
}
v_reusejp_2377_:
{
return v___x_2378_;
}
}
}
}
else
{
lean_object* v_a_2381_; lean_object* v___x_2383_; uint8_t v_isShared_2384_; uint8_t v_isSharedCheck_2388_; 
lean_dec_ref(v___x_2301_);
lean_dec(v_snd_2295_);
lean_dec(v_fst_2280_);
lean_dec_ref(v_command_2206_);
v_a_2381_ = lean_ctor_get(v___x_2302_, 0);
v_isSharedCheck_2388_ = !lean_is_exclusive(v___x_2302_);
if (v_isSharedCheck_2388_ == 0)
{
v___x_2383_ = v___x_2302_;
v_isShared_2384_ = v_isSharedCheck_2388_;
goto v_resetjp_2382_;
}
else
{
lean_inc(v_a_2381_);
lean_dec(v___x_2302_);
v___x_2383_ = lean_box(0);
v_isShared_2384_ = v_isSharedCheck_2388_;
goto v_resetjp_2382_;
}
v_resetjp_2382_:
{
lean_object* v___x_2386_; 
if (v_isShared_2384_ == 0)
{
v___x_2386_ = v___x_2383_;
goto v_reusejp_2385_;
}
else
{
lean_object* v_reuseFailAlloc_2387_; 
v_reuseFailAlloc_2387_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2387_, 0, v_a_2381_);
v___x_2386_ = v_reuseFailAlloc_2387_;
goto v_reusejp_2385_;
}
v_reusejp_2385_:
{
return v___x_2386_;
}
}
}
}
v___jp_2389_:
{
lean_dec_ref(v___y_2390_);
goto v___jp_2296_;
}
}
else
{
lean_object* v_a_2394_; lean_object* v___x_2396_; uint8_t v_isShared_2397_; uint8_t v_isSharedCheck_2401_; 
lean_dec(v_fst_2280_);
lean_dec(v_input_2207_);
lean_dec_ref(v_command_2206_);
v_a_2394_ = lean_ctor_get(v___x_2292_, 0);
v_isSharedCheck_2401_ = !lean_is_exclusive(v___x_2292_);
if (v_isSharedCheck_2401_ == 0)
{
v___x_2396_ = v___x_2292_;
v_isShared_2397_ = v_isSharedCheck_2401_;
goto v_resetjp_2395_;
}
else
{
lean_inc(v_a_2394_);
lean_dec(v___x_2292_);
v___x_2396_ = lean_box(0);
v_isShared_2397_ = v_isSharedCheck_2401_;
goto v_resetjp_2395_;
}
v_resetjp_2395_:
{
lean_object* v___x_2399_; 
if (v_isShared_2397_ == 0)
{
v___x_2399_ = v___x_2396_;
goto v_reusejp_2398_;
}
else
{
lean_object* v_reuseFailAlloc_2400_; 
v_reuseFailAlloc_2400_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2400_, 0, v_a_2394_);
v___x_2399_ = v_reuseFailAlloc_2400_;
goto v_reusejp_2398_;
}
v_reusejp_2398_:
{
return v___x_2399_;
}
}
}
}
else
{
lean_object* v_a_2402_; lean_object* v___x_2404_; uint8_t v_isShared_2405_; uint8_t v_isSharedCheck_2420_; 
lean_dec(v_input_2207_);
lean_dec_ref(v_command_2206_);
v_a_2402_ = lean_ctor_get(v___x_2290_, 0);
v_isSharedCheck_2420_ = !lean_is_exclusive(v___x_2290_);
if (v_isSharedCheck_2420_ == 0)
{
v___x_2404_ = v___x_2290_;
v_isShared_2405_ = v_isSharedCheck_2420_;
goto v_resetjp_2403_;
}
else
{
lean_inc(v_a_2402_);
lean_dec(v___x_2290_);
v___x_2404_ = lean_box(0);
v_isShared_2405_ = v_isSharedCheck_2420_;
goto v_resetjp_2403_;
}
v_resetjp_2403_:
{
lean_object* v___x_2406_; lean_object* v___x_2407_; lean_object* v___x_2408_; lean_object* v___x_2409_; lean_object* v___x_2410_; lean_object* v___x_2411_; lean_object* v___x_2412_; lean_object* v___x_2413_; lean_object* v___x_2415_; 
v___x_2406_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__6));
v___x_2407_ = lean_string_append(v___x_2406_, v_fst_2280_);
lean_dec(v_fst_2280_);
v___x_2408_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__7));
v___x_2409_ = lean_string_append(v___x_2407_, v___x_2408_);
v___x_2410_ = lean_io_error_to_string(v_a_2402_);
v___x_2411_ = lean_string_append(v___x_2409_, v___x_2410_);
lean_dec_ref(v___x_2410_);
v___x_2412_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___x_2413_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_2411_, v___x_2412_);
if (v_isShared_2279_ == 0)
{
lean_ctor_set_tag(v___x_2278_, 0);
lean_ctor_set(v___x_2278_, 0, v___x_2413_);
v___x_2415_ = v___x_2278_;
goto v_reusejp_2414_;
}
else
{
lean_object* v_reuseFailAlloc_2419_; 
v_reuseFailAlloc_2419_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2419_, 0, v___x_2413_);
v___x_2415_ = v_reuseFailAlloc_2419_;
goto v_reusejp_2414_;
}
v_reusejp_2414_:
{
lean_object* v___x_2417_; 
if (v_isShared_2405_ == 0)
{
lean_ctor_set_tag(v___x_2404_, 0);
lean_ctor_set(v___x_2404_, 0, v___x_2415_);
v___x_2417_ = v___x_2404_;
goto v_reusejp_2416_;
}
else
{
lean_object* v_reuseFailAlloc_2418_; 
v_reuseFailAlloc_2418_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2418_, 0, v___x_2415_);
v___x_2417_ = v_reuseFailAlloc_2418_;
goto v_reusejp_2416_;
}
v_reusejp_2416_:
{
return v___x_2417_;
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
lean_object* v_a_2423_; lean_object* v___x_2425_; uint8_t v_isShared_2426_; uint8_t v_isSharedCheck_2430_; 
lean_dec(v_input_2207_);
lean_dec_ref(v_command_2206_);
lean_dec_ref(v_ctx_2205_);
lean_dec_ref(v_generatorVersion_2204_);
lean_dec_ref(v_version_2203_);
v_a_2423_ = lean_ctor_get(v___x_2260_, 0);
v_isSharedCheck_2430_ = !lean_is_exclusive(v___x_2260_);
if (v_isSharedCheck_2430_ == 0)
{
v___x_2425_ = v___x_2260_;
v_isShared_2426_ = v_isSharedCheck_2430_;
goto v_resetjp_2424_;
}
else
{
lean_inc(v_a_2423_);
lean_dec(v___x_2260_);
v___x_2425_ = lean_box(0);
v_isShared_2426_ = v_isSharedCheck_2430_;
goto v_resetjp_2424_;
}
v_resetjp_2424_:
{
lean_object* v___x_2428_; 
if (v_isShared_2426_ == 0)
{
v___x_2428_ = v___x_2425_;
goto v_reusejp_2427_;
}
else
{
lean_object* v_reuseFailAlloc_2429_; 
v_reuseFailAlloc_2429_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2429_, 0, v_a_2423_);
v___x_2428_ = v_reuseFailAlloc_2429_;
goto v_reusejp_2427_;
}
v_reusejp_2427_:
{
return v___x_2428_;
}
}
}
v___jp_2209_:
{
lean_object* v___x_2211_; lean_object* v___x_2212_; 
v___x_2211_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2211_, 0, v___y_2210_);
v___x_2212_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2212_, 0, v___x_2211_);
return v___x_2212_;
}
v___jp_2213_:
{
lean_object* v___x_2217_; lean_object* v___x_2218_; lean_object* v___x_2219_; 
v___x_2217_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_2217_, 0, v___y_2214_);
lean_ctor_set(v___x_2217_, 1, v___y_2215_);
lean_ctor_set_uint32(v___x_2217_, sizeof(void*)*2, v___y_2216_);
v___x_2218_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2218_, 0, v___x_2217_);
v___x_2219_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2219_, 0, v___x_2218_);
return v___x_2219_;
}
v___jp_2220_:
{
if (v___y_2222_ == 0)
{
uint32_t v___x_2225_; 
v___x_2225_ = 255;
v___y_2214_ = v___y_2224_;
v___y_2215_ = v___y_2223_;
v___y_2216_ = v___x_2225_;
goto v___jp_2213_;
}
else
{
v___y_2214_ = v___y_2224_;
v___y_2215_ = v___y_2223_;
v___y_2216_ = v___y_2221_;
goto v___jp_2213_;
}
}
v___jp_2226_:
{
lean_object* v___x_2231_; lean_object* v___x_2232_; lean_object* v___x_2233_; lean_object* v___x_2234_; lean_object* v___x_2235_; 
v___x_2231_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__1));
v___x_2232_ = lean_string_append(v___y_2227_, v___x_2231_);
v___x_2233_ = lean_uint32_to_nat(v___y_2228_);
v___x_2234_ = l_Nat_reprFast(v___x_2233_);
v___x_2235_ = lean_string_append(v___x_2232_, v___x_2234_);
lean_dec_ref(v___x_2234_);
v___y_2221_ = v___y_2228_;
v___y_2222_ = v___y_2230_;
v___y_2223_ = v___y_2229_;
v___y_2224_ = v___x_2235_;
goto v___jp_2220_;
}
v___jp_2236_:
{
lean_object* v___x_2241_; lean_object* v___x_2242_; lean_object* v___x_2243_; lean_object* v___x_2244_; lean_object* v_startInclusive_2245_; lean_object* v_endExclusive_2246_; lean_object* v___x_2247_; uint8_t v___x_2248_; 
v___x_2241_ = lean_unsigned_to_nat(0u);
v___x_2242_ = lean_string_utf8_byte_size(v___y_2240_);
lean_inc_ref(v___y_2240_);
v___x_2243_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_2243_, 0, v___y_2240_);
lean_ctor_set(v___x_2243_, 1, v___x_2241_);
lean_ctor_set(v___x_2243_, 2, v___x_2242_);
v___x_2244_ = l_String_Slice_trimAscii(v___x_2243_);
v_startInclusive_2245_ = lean_ctor_get(v___x_2244_, 1);
lean_inc(v_startInclusive_2245_);
v_endExclusive_2246_ = lean_ctor_get(v___x_2244_, 2);
lean_inc(v_endExclusive_2246_);
lean_dec_ref(v___x_2244_);
v___x_2247_ = lean_nat_sub(v_endExclusive_2246_, v_startInclusive_2245_);
lean_dec(v_startInclusive_2245_);
lean_dec(v_endExclusive_2246_);
v___x_2248_ = lean_nat_dec_eq(v___x_2247_, v___x_2241_);
lean_dec(v___x_2247_);
if (v___x_2248_ == 0)
{
lean_object* v___x_2249_; 
lean_dec_ref(v___y_2237_);
v___x_2249_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_mismatch___closed__3));
v___y_2221_ = v___y_2238_;
v___y_2222_ = v___y_2239_;
v___y_2223_ = v___y_2240_;
v___y_2224_ = v___x_2249_;
goto v___jp_2220_;
}
else
{
v___y_2227_ = v___y_2237_;
v___y_2228_ = v___y_2238_;
v___y_2229_ = v___y_2240_;
v___y_2230_ = v___y_2239_;
goto v___jp_2226_;
}
}
v___jp_2250_:
{
lean_object* v___x_2254_; lean_object* v___x_2255_; lean_object* v___x_2256_; lean_object* v___x_2257_; lean_object* v___x_2258_; lean_object* v___x_2259_; 
v___x_2254_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___redArg___closed__0));
v___x_2255_ = lean_string_append(v___y_2251_, v___x_2254_);
v___x_2256_ = lean_string_append(v___x_2255_, v_a_2253_);
lean_dec_ref(v_a_2253_);
v___x_2257_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_2256_, v___y_2252_);
v___x_2258_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2258_, 0, v___x_2257_);
v___x_2259_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2259_, 0, v___x_2258_);
return v___x_2259_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5___boxed(lean_object* v_launch_2431_, lean_object* v_version_2432_, lean_object* v_generatorVersion_2433_, lean_object* v_ctx_2434_, lean_object* v_command_2435_, lean_object* v_input_2436_, lean_object* v_a_2437_){
_start:
{
lean_object* v_res_2438_; 
v_res_2438_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5(v_launch_2431_, v_version_2432_, v_generatorVersion_2433_, v_ctx_2434_, v_command_2435_, v_input_2436_);
return v_res_2438_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1(size_t v_sz_2439_, size_t v_i_2440_, lean_object* v_bs_2441_){
_start:
{
uint8_t v___x_2442_; 
v___x_2442_ = lean_usize_dec_lt(v_i_2440_, v_sz_2439_);
if (v___x_2442_ == 0)
{
return v_bs_2441_;
}
else
{
lean_object* v_v_2443_; lean_object* v_offset_2444_; lean_object* v_line_2445_; lean_object* v_column_2446_; lean_object* v___x_2447_; lean_object* v_bs_x27_2448_; lean_object* v___x_2449_; lean_object* v___x_2450_; lean_object* v___x_2451_; lean_object* v___x_2452_; lean_object* v___x_2453_; lean_object* v___x_2454_; lean_object* v___x_2455_; lean_object* v___x_2456_; lean_object* v___x_2457_; lean_object* v___x_2458_; lean_object* v___x_2459_; lean_object* v___x_2460_; size_t v___x_2461_; size_t v___x_2462_; lean_object* v___x_2463_; 
v_v_2443_ = lean_array_uget_borrowed(v_bs_2441_, v_i_2440_);
v_offset_2444_ = lean_ctor_get(v_v_2443_, 0);
lean_inc(v_offset_2444_);
v_line_2445_ = lean_ctor_get(v_v_2443_, 1);
lean_inc(v_line_2445_);
v_column_2446_ = lean_ctor_get(v_v_2443_, 2);
lean_inc(v_column_2446_);
v___x_2447_ = lean_unsigned_to_nat(0u);
v_bs_x27_2448_ = lean_array_uset(v_bs_2441_, v_i_2440_, v___x_2447_);
v___x_2449_ = l_Lean_JsonNumber_fromNat(v_offset_2444_);
v___x_2450_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_2450_, 0, v___x_2449_);
v___x_2451_ = l_Lean_JsonNumber_fromNat(v_line_2445_);
v___x_2452_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_2452_, 0, v___x_2451_);
v___x_2453_ = l_Lean_JsonNumber_fromNat(v_column_2446_);
v___x_2454_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_2454_, 0, v___x_2453_);
v___x_2455_ = lean_unsigned_to_nat(3u);
v___x_2456_ = lean_mk_empty_array_with_capacity(v___x_2455_);
v___x_2457_ = lean_array_push(v___x_2456_, v___x_2450_);
v___x_2458_ = lean_array_push(v___x_2457_, v___x_2452_);
v___x_2459_ = lean_array_push(v___x_2458_, v___x_2454_);
v___x_2460_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2460_, 0, v___x_2459_);
v___x_2461_ = ((size_t)1ULL);
v___x_2462_ = lean_usize_add(v_i_2440_, v___x_2461_);
v___x_2463_ = lean_array_uset(v_bs_x27_2448_, v_i_2440_, v___x_2460_);
v_i_2440_ = v___x_2462_;
v_bs_2441_ = v___x_2463_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1___boxed(lean_object* v_sz_2465_, lean_object* v_i_2466_, lean_object* v_bs_2467_){
_start:
{
size_t v_sz_boxed_2468_; size_t v_i_boxed_2469_; lean_object* v_res_2470_; 
v_sz_boxed_2468_ = lean_unbox_usize(v_sz_2465_);
lean_dec(v_sz_2465_);
v_i_boxed_2469_ = lean_unbox_usize(v_i_2466_);
lean_dec(v_i_2466_);
v_res_2470_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1(v_sz_boxed_2468_, v_i_boxed_2469_, v_bs_2467_);
return v_res_2470_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0(lean_object* v_a_2471_){
_start:
{
size_t v_sz_2472_; size_t v___x_2473_; lean_object* v___x_2474_; lean_object* v___x_2475_; 
v_sz_2472_ = lean_array_size(v_a_2471_);
v___x_2473_ = ((size_t)0ULL);
v___x_2474_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0_spec__1(v_sz_2472_, v___x_2473_, v_a_2471_);
v___x_2475_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2475_, 0, v___x_2474_);
return v___x_2475_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1(size_t v_sz_2476_, size_t v_i_2477_, lean_object* v_bs_2478_){
_start:
{
uint8_t v___x_2479_; 
v___x_2479_ = lean_usize_dec_lt(v_i_2477_, v_sz_2476_);
if (v___x_2479_ == 0)
{
return v_bs_2478_;
}
else
{
lean_object* v_v_2480_; lean_object* v_name_2481_; lean_object* v_module_2482_; lean_object* v_path_2483_; lean_object* v_prelude_2484_; lean_object* v_text_2485_; lean_object* v_postlude_2486_; lean_object* v_map_2487_; lean_object* v_origin_2488_; lean_object* v_uses_2489_; lean_object* v_hash_2490_; lean_object* v_job_2491_; lean_object* v_output_2492_; uint8_t v_needsModels_2493_; lean_object* v_functions_x3f_2494_; uint8_t v_theorems_2495_; lean_object* v___x_2496_; lean_object* v_bs_x27_2497_; lean_object* v___y_2499_; lean_object* v___y_2500_; lean_object* v___y_2501_; lean_object* v___y_2502_; lean_object* v___y_2503_; lean_object* v___y_2515_; lean_object* v___y_2516_; lean_object* v___y_2517_; lean_object* v___y_2518_; lean_object* v___y_2525_; lean_object* v___y_2526_; lean_object* v___y_2527_; lean_object* v___x_2540_; lean_object* v___x_2541_; lean_object* v___x_2542_; lean_object* v___x_2543_; lean_object* v___x_2544_; lean_object* v___x_2545_; lean_object* v___x_2546_; lean_object* v___x_2547_; lean_object* v___x_2548_; lean_object* v___x_2549_; lean_object* v___x_2550_; lean_object* v___x_2551_; lean_object* v___x_2552_; lean_object* v___x_2553_; lean_object* v___x_2554_; lean_object* v___x_2555_; lean_object* v___x_2556_; lean_object* v___x_2557_; lean_object* v___x_2558_; lean_object* v___x_2559_; lean_object* v___x_2560_; lean_object* v___x_2561_; lean_object* v___x_2562_; lean_object* v___x_2563_; lean_object* v___x_2564_; lean_object* v___x_2565_; lean_object* v___x_2566_; lean_object* v___x_2567_; lean_object* v___x_2568_; lean_object* v___x_2569_; lean_object* v___x_2570_; lean_object* v___x_2571_; lean_object* v___x_2572_; lean_object* v___y_2574_; 
v_v_2480_ = lean_array_uget_borrowed(v_bs_2478_, v_i_2477_);
v_name_2481_ = lean_ctor_get(v_v_2480_, 0);
lean_inc_ref(v_name_2481_);
v_module_2482_ = lean_ctor_get(v_v_2480_, 1);
lean_inc_ref(v_module_2482_);
v_path_2483_ = lean_ctor_get(v_v_2480_, 2);
lean_inc_ref(v_path_2483_);
v_prelude_2484_ = lean_ctor_get(v_v_2480_, 3);
lean_inc_ref(v_prelude_2484_);
v_text_2485_ = lean_ctor_get(v_v_2480_, 4);
lean_inc_ref(v_text_2485_);
v_postlude_2486_ = lean_ctor_get(v_v_2480_, 5);
lean_inc_ref(v_postlude_2486_);
v_map_2487_ = lean_ctor_get(v_v_2480_, 6);
lean_inc_ref(v_map_2487_);
v_origin_2488_ = lean_ctor_get(v_v_2480_, 7);
lean_inc_ref(v_origin_2488_);
v_uses_2489_ = lean_ctor_get(v_v_2480_, 8);
lean_inc_ref(v_uses_2489_);
v_hash_2490_ = lean_ctor_get(v_v_2480_, 9);
lean_inc_ref(v_hash_2490_);
v_job_2491_ = lean_ctor_get(v_v_2480_, 10);
lean_inc(v_job_2491_);
v_output_2492_ = lean_ctor_get(v_v_2480_, 11);
lean_inc_ref(v_output_2492_);
v_needsModels_2493_ = lean_ctor_get_uint8(v_v_2480_, sizeof(void*)*13);
v_functions_x3f_2494_ = lean_ctor_get(v_v_2480_, 12);
lean_inc(v_functions_x3f_2494_);
v_theorems_2495_ = lean_ctor_get_uint8(v_v_2480_, sizeof(void*)*13 + 1);
v___x_2496_ = lean_unsigned_to_nat(0u);
v_bs_x27_2497_ = lean_array_uset(v_bs_2478_, v_i_2477_, v___x_2496_);
v___x_2540_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__0));
v___x_2541_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2541_, 0, v_name_2481_);
v___x_2542_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2542_, 0, v___x_2540_);
lean_ctor_set(v___x_2542_, 1, v___x_2541_);
v___x_2543_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__1));
v___x_2544_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2544_, 0, v_module_2482_);
v___x_2545_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2545_, 0, v___x_2543_);
lean_ctor_set(v___x_2545_, 1, v___x_2544_);
v___x_2546_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
v___x_2547_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2547_, 0, v_path_2483_);
v___x_2548_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2548_, 0, v___x_2546_);
lean_ctor_set(v___x_2548_, 1, v___x_2547_);
v___x_2549_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__2));
v___x_2550_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2550_, 0, v_prelude_2484_);
v___x_2551_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2551_, 0, v___x_2549_);
lean_ctor_set(v___x_2551_, 1, v___x_2550_);
v___x_2552_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
v___x_2553_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2553_, 0, v_text_2485_);
v___x_2554_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2554_, 0, v___x_2552_);
lean_ctor_set(v___x_2554_, 1, v___x_2553_);
v___x_2555_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__3));
v___x_2556_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2556_, 0, v_postlude_2486_);
v___x_2557_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2557_, 0, v___x_2555_);
lean_ctor_set(v___x_2557_, 1, v___x_2556_);
v___x_2558_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__4));
v___x_2559_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__0(v_map_2487_);
v___x_2560_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2560_, 0, v___x_2558_);
lean_ctor_set(v___x_2560_, 1, v___x_2559_);
v___x_2561_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
v___x_2562_ = lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonOrigin_toJson(v_origin_2488_);
v___x_2563_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2563_, 0, v___x_2561_);
lean_ctor_set(v___x_2563_, 1, v___x_2562_);
v___x_2564_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__5));
v___x_2565_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_uses_2489_);
v___x_2566_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2566_, 0, v___x_2564_);
lean_ctor_set(v___x_2566_, 1, v___x_2565_);
v___x_2567_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2));
v___x_2568_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2568_, 0, v_hash_2490_);
v___x_2569_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2569_, 0, v___x_2567_);
lean_ctor_set(v___x_2569_, 1, v___x_2568_);
v___x_2570_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__6));
v___x_2571_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2571_, 0, v___x_2570_);
lean_ctor_set(v___x_2571_, 1, v_job_2491_);
v___x_2572_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__7));
if (lean_obj_tag(v_output_2492_) == 0)
{
lean_object* v_path_2593_; lean_object* v___x_2595_; uint8_t v_isShared_2596_; uint8_t v_isSharedCheck_2605_; 
v_path_2593_ = lean_ctor_get(v_output_2492_, 0);
v_isSharedCheck_2605_ = !lean_is_exclusive(v_output_2492_);
if (v_isSharedCheck_2605_ == 0)
{
v___x_2595_ = v_output_2492_;
v_isShared_2596_ = v_isSharedCheck_2605_;
goto v_resetjp_2594_;
}
else
{
lean_inc(v_path_2593_);
lean_dec(v_output_2492_);
v___x_2595_ = lean_box(0);
v_isShared_2596_ = v_isSharedCheck_2605_;
goto v_resetjp_2594_;
}
v_resetjp_2594_:
{
lean_object* v___x_2597_; lean_object* v___x_2599_; 
v___x_2597_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__0));
if (v_isShared_2596_ == 0)
{
lean_ctor_set_tag(v___x_2595_, 3);
v___x_2599_ = v___x_2595_;
goto v_reusejp_2598_;
}
else
{
lean_object* v_reuseFailAlloc_2604_; 
v_reuseFailAlloc_2604_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2604_, 0, v_path_2593_);
v___x_2599_ = v_reuseFailAlloc_2604_;
goto v_reusejp_2598_;
}
v_reusejp_2598_:
{
lean_object* v___x_2600_; lean_object* v___x_2601_; lean_object* v___x_2602_; lean_object* v___x_2603_; 
v___x_2600_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2600_, 0, v___x_2597_);
lean_ctor_set(v___x_2600_, 1, v___x_2599_);
v___x_2601_ = lean_box(0);
v___x_2602_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2602_, 0, v___x_2600_);
lean_ctor_set(v___x_2602_, 1, v___x_2601_);
v___x_2603_ = l_Lean_Json_mkObj(v___x_2602_);
lean_dec_ref_known(v___x_2602_, 2);
v___y_2574_ = v___x_2603_;
goto v___jp_2573_;
}
}
}
else
{
lean_object* v_path_2606_; lean_object* v___x_2608_; uint8_t v_isShared_2609_; uint8_t v_isSharedCheck_2618_; 
v_path_2606_ = lean_ctor_get(v_output_2492_, 0);
v_isSharedCheck_2618_ = !lean_is_exclusive(v_output_2492_);
if (v_isSharedCheck_2618_ == 0)
{
v___x_2608_ = v_output_2492_;
v_isShared_2609_ = v_isSharedCheck_2618_;
goto v_resetjp_2607_;
}
else
{
lean_inc(v_path_2606_);
lean_dec(v_output_2492_);
v___x_2608_ = lean_box(0);
v_isShared_2609_ = v_isSharedCheck_2618_;
goto v_resetjp_2607_;
}
v_resetjp_2607_:
{
lean_object* v___x_2610_; lean_object* v___x_2612_; 
v___x_2610_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__8___closed__1));
if (v_isShared_2609_ == 0)
{
lean_ctor_set_tag(v___x_2608_, 3);
v___x_2612_ = v___x_2608_;
goto v_reusejp_2611_;
}
else
{
lean_object* v_reuseFailAlloc_2617_; 
v_reuseFailAlloc_2617_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2617_, 0, v_path_2606_);
v___x_2612_ = v_reuseFailAlloc_2617_;
goto v_reusejp_2611_;
}
v_reusejp_2611_:
{
lean_object* v___x_2613_; lean_object* v___x_2614_; lean_object* v___x_2615_; lean_object* v___x_2616_; 
v___x_2613_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2613_, 0, v___x_2610_);
lean_ctor_set(v___x_2613_, 1, v___x_2612_);
v___x_2614_ = lean_box(0);
v___x_2615_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2615_, 0, v___x_2613_);
lean_ctor_set(v___x_2615_, 1, v___x_2614_);
v___x_2616_ = l_Lean_Json_mkObj(v___x_2615_);
lean_dec_ref_known(v___x_2615_, 2);
v___y_2574_ = v___x_2616_;
goto v___jp_2573_;
}
}
}
v___jp_2498_:
{
lean_object* v___x_2504_; lean_object* v___x_2505_; lean_object* v___x_2506_; lean_object* v___x_2507_; lean_object* v___x_2508_; lean_object* v___x_2509_; size_t v___x_2510_; size_t v___x_2511_; lean_object* v___x_2512_; 
lean_inc_ref(v___y_2500_);
v___x_2504_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2504_, 0, v___y_2500_);
lean_ctor_set(v___x_2504_, 1, v___y_2503_);
v___x_2505_ = lean_box(0);
v___x_2506_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2506_, 0, v___x_2504_);
lean_ctor_set(v___x_2506_, 1, v___x_2505_);
v___x_2507_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2507_, 0, v___y_2502_);
lean_ctor_set(v___x_2507_, 1, v___x_2506_);
v___x_2508_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2508_, 0, v___y_2499_);
lean_ctor_set(v___x_2508_, 1, v___x_2507_);
v___x_2509_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_withOptional(v___y_2501_, v___x_2508_);
v___x_2510_ = ((size_t)1ULL);
v___x_2511_ = lean_usize_add(v_i_2477_, v___x_2510_);
v___x_2512_ = lean_array_uset(v_bs_x27_2497_, v_i_2477_, v___x_2509_);
v_i_2477_ = v___x_2511_;
v_bs_2478_ = v___x_2512_;
goto _start;
}
v___jp_2514_:
{
lean_object* v___x_2519_; lean_object* v___x_2520_; 
lean_inc_ref(v___y_2517_);
v___x_2519_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2519_, 0, v___y_2517_);
lean_ctor_set(v___x_2519_, 1, v___y_2518_);
v___x_2520_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__10));
if (v_theorems_2495_ == 0)
{
lean_object* v___x_2521_; lean_object* v___x_2522_; 
v___x_2521_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_2521_, 0, v_theorems_2495_);
v___x_2522_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2522_, 0, v___x_2521_);
v___y_2499_ = v___y_2515_;
v___y_2500_ = v___x_2520_;
v___y_2501_ = v___y_2516_;
v___y_2502_ = v___x_2519_;
v___y_2503_ = v___x_2522_;
goto v___jp_2498_;
}
else
{
lean_object* v___x_2523_; 
v___x_2523_ = lean_box(0);
v___y_2499_ = v___y_2515_;
v___y_2500_ = v___x_2520_;
v___y_2501_ = v___y_2516_;
v___y_2502_ = v___x_2519_;
v___y_2503_ = v___x_2523_;
goto v___jp_2498_;
}
}
v___jp_2524_:
{
lean_object* v___x_2528_; lean_object* v___x_2529_; 
lean_inc_ref(v___y_2526_);
v___x_2528_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2528_, 0, v___y_2526_);
lean_ctor_set(v___x_2528_, 1, v___y_2527_);
v___x_2529_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
if (lean_obj_tag(v_functions_x3f_2494_) == 0)
{
lean_object* v___x_2530_; 
v___x_2530_ = lean_box(0);
v___y_2515_ = v___x_2528_;
v___y_2516_ = v___y_2525_;
v___y_2517_ = v___x_2529_;
v___y_2518_ = v___x_2530_;
goto v___jp_2514_;
}
else
{
lean_object* v_val_2531_; lean_object* v___x_2533_; uint8_t v_isShared_2534_; uint8_t v_isSharedCheck_2539_; 
v_val_2531_ = lean_ctor_get(v_functions_x3f_2494_, 0);
v_isSharedCheck_2539_ = !lean_is_exclusive(v_functions_x3f_2494_);
if (v_isSharedCheck_2539_ == 0)
{
v___x_2533_ = v_functions_x3f_2494_;
v_isShared_2534_ = v_isSharedCheck_2539_;
goto v_resetjp_2532_;
}
else
{
lean_inc(v_val_2531_);
lean_dec(v_functions_x3f_2494_);
v___x_2533_ = lean_box(0);
v_isShared_2534_ = v_isSharedCheck_2539_;
goto v_resetjp_2532_;
}
v_resetjp_2532_:
{
lean_object* v___x_2535_; lean_object* v___x_2537_; 
v___x_2535_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_val_2531_);
if (v_isShared_2534_ == 0)
{
lean_ctor_set(v___x_2533_, 0, v___x_2535_);
v___x_2537_ = v___x_2533_;
goto v_reusejp_2536_;
}
else
{
lean_object* v_reuseFailAlloc_2538_; 
v_reuseFailAlloc_2538_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2538_, 0, v___x_2535_);
v___x_2537_ = v_reuseFailAlloc_2538_;
goto v_reusejp_2536_;
}
v_reusejp_2536_:
{
v___y_2515_ = v___x_2528_;
v___y_2516_ = v___y_2525_;
v___y_2517_ = v___x_2529_;
v___y_2518_ = v___x_2537_;
goto v___jp_2514_;
}
}
}
}
v___jp_2573_:
{
lean_object* v___x_2575_; lean_object* v___x_2576_; lean_object* v___x_2577_; lean_object* v___x_2578_; lean_object* v___x_2579_; lean_object* v___x_2580_; lean_object* v___x_2581_; lean_object* v___x_2582_; lean_object* v___x_2583_; lean_object* v___x_2584_; lean_object* v___x_2585_; lean_object* v___x_2586_; lean_object* v___x_2587_; lean_object* v___x_2588_; lean_object* v___x_2589_; 
v___x_2575_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2575_, 0, v___x_2572_);
lean_ctor_set(v___x_2575_, 1, v___y_2574_);
v___x_2576_ = lean_box(0);
v___x_2577_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2577_, 0, v___x_2575_);
lean_ctor_set(v___x_2577_, 1, v___x_2576_);
v___x_2578_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2578_, 0, v___x_2571_);
lean_ctor_set(v___x_2578_, 1, v___x_2577_);
v___x_2579_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2579_, 0, v___x_2569_);
lean_ctor_set(v___x_2579_, 1, v___x_2578_);
v___x_2580_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2580_, 0, v___x_2566_);
lean_ctor_set(v___x_2580_, 1, v___x_2579_);
v___x_2581_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2581_, 0, v___x_2563_);
lean_ctor_set(v___x_2581_, 1, v___x_2580_);
v___x_2582_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2582_, 0, v___x_2560_);
lean_ctor_set(v___x_2582_, 1, v___x_2581_);
v___x_2583_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2583_, 0, v___x_2557_);
lean_ctor_set(v___x_2583_, 1, v___x_2582_);
v___x_2584_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2584_, 0, v___x_2554_);
lean_ctor_set(v___x_2584_, 1, v___x_2583_);
v___x_2585_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2585_, 0, v___x_2551_);
lean_ctor_set(v___x_2585_, 1, v___x_2584_);
v___x_2586_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2586_, 0, v___x_2548_);
lean_ctor_set(v___x_2586_, 1, v___x_2585_);
v___x_2587_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2587_, 0, v___x_2545_);
lean_ctor_set(v___x_2587_, 1, v___x_2586_);
v___x_2588_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2588_, 0, v___x_2542_);
lean_ctor_set(v___x_2588_, 1, v___x_2587_);
v___x_2589_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__8));
if (v_needsModels_2493_ == 0)
{
lean_object* v___x_2590_; 
v___x_2590_ = lean_box(0);
v___y_2525_ = v___x_2588_;
v___y_2526_ = v___x_2589_;
v___y_2527_ = v___x_2590_;
goto v___jp_2524_;
}
else
{
lean_object* v___x_2591_; lean_object* v___x_2592_; 
v___x_2591_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_2591_, 0, v_needsModels_2493_);
v___x_2592_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2592_, 0, v___x_2591_);
v___y_2525_ = v___x_2588_;
v___y_2526_ = v___x_2589_;
v___y_2527_ = v___x_2592_;
goto v___jp_2524_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1___boxed(lean_object* v_sz_2619_, lean_object* v_i_2620_, lean_object* v_bs_2621_){
_start:
{
size_t v_sz_boxed_2622_; size_t v_i_boxed_2623_; lean_object* v_res_2624_; 
v_sz_boxed_2622_ = lean_unbox_usize(v_sz_2619_);
lean_dec(v_sz_2619_);
v_i_boxed_2623_ = lean_unbox_usize(v_i_2620_);
lean_dec(v_i_2620_);
v_res_2624_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1(v_sz_boxed_2622_, v_i_boxed_2623_, v_bs_2621_);
return v_res_2624_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0(lean_object* v_a_2625_){
_start:
{
size_t v_sz_2626_; size_t v___x_2627_; lean_object* v___x_2628_; lean_object* v___x_2629_; 
v_sz_2626_ = lean_array_size(v_a_2625_);
v___x_2627_ = ((size_t)0ULL);
v___x_2628_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0_spec__1(v_sz_2626_, v___x_2627_, v_a_2625_);
v___x_2629_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2629_, 0, v___x_2628_);
return v___x_2629_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5(size_t v_sz_2630_, size_t v_i_2631_, lean_object* v_bs_2632_){
_start:
{
uint8_t v___x_2633_; 
v___x_2633_ = lean_usize_dec_lt(v_i_2631_, v_sz_2630_);
if (v___x_2633_ == 0)
{
return v_bs_2632_;
}
else
{
lean_object* v_v_2634_; lean_object* v_path_2635_; lean_object* v_text_2636_; lean_object* v_block_2637_; lean_object* v___x_2638_; lean_object* v_bs_x27_2639_; lean_object* v___x_2640_; lean_object* v___x_2641_; lean_object* v___x_2642_; lean_object* v___x_2643_; lean_object* v___x_2644_; lean_object* v___x_2645_; lean_object* v___x_2646_; lean_object* v___x_2647_; lean_object* v___x_2648_; lean_object* v___x_2649_; lean_object* v___y_2651_; 
v_v_2634_ = lean_array_uget_borrowed(v_bs_2632_, v_i_2631_);
v_path_2635_ = lean_ctor_get(v_v_2634_, 0);
lean_inc_ref(v_path_2635_);
v_text_2636_ = lean_ctor_get(v_v_2634_, 1);
lean_inc_ref(v_text_2636_);
v_block_2637_ = lean_ctor_get(v_v_2634_, 2);
lean_inc(v_block_2637_);
v___x_2638_ = lean_unsigned_to_nat(0u);
v_bs_x27_2639_ = lean_array_uset(v_bs_2632_, v_i_2631_, v___x_2638_);
v___x_2640_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
v___x_2641_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2641_, 0, v_path_2635_);
v___x_2642_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2642_, 0, v___x_2640_);
lean_ctor_set(v___x_2642_, 1, v___x_2641_);
v___x_2643_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
v___x_2644_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2644_, 0, v_text_2636_);
v___x_2645_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2645_, 0, v___x_2643_);
lean_ctor_set(v___x_2645_, 1, v___x_2644_);
v___x_2646_ = lean_box(0);
v___x_2647_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2647_, 0, v___x_2645_);
lean_ctor_set(v___x_2647_, 1, v___x_2646_);
v___x_2648_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2648_, 0, v___x_2642_);
lean_ctor_set(v___x_2648_, 1, v___x_2647_);
v___x_2649_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__3_spec__7_spec__18___closed__0));
if (lean_obj_tag(v_block_2637_) == 0)
{
lean_object* v___x_2659_; 
v___x_2659_ = lean_box(0);
v___y_2651_ = v___x_2659_;
goto v___jp_2650_;
}
else
{
lean_object* v_val_2660_; lean_object* v___x_2662_; uint8_t v_isShared_2663_; uint8_t v_isSharedCheck_2668_; 
v_val_2660_ = lean_ctor_get(v_block_2637_, 0);
v_isSharedCheck_2668_ = !lean_is_exclusive(v_block_2637_);
if (v_isSharedCheck_2668_ == 0)
{
v___x_2662_ = v_block_2637_;
v_isShared_2663_ = v_isSharedCheck_2668_;
goto v_resetjp_2661_;
}
else
{
lean_inc(v_val_2660_);
lean_dec(v_block_2637_);
v___x_2662_ = lean_box(0);
v_isShared_2663_ = v_isSharedCheck_2668_;
goto v_resetjp_2661_;
}
v_resetjp_2661_:
{
lean_object* v___x_2664_; lean_object* v___x_2666_; 
v___x_2664_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2664_, 0, v_val_2660_);
if (v_isShared_2663_ == 0)
{
lean_ctor_set(v___x_2662_, 0, v___x_2664_);
v___x_2666_ = v___x_2662_;
goto v_reusejp_2665_;
}
else
{
lean_object* v_reuseFailAlloc_2667_; 
v_reuseFailAlloc_2667_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2667_, 0, v___x_2664_);
v___x_2666_ = v_reuseFailAlloc_2667_;
goto v_reusejp_2665_;
}
v_reusejp_2665_:
{
v___y_2651_ = v___x_2666_;
goto v___jp_2650_;
}
}
}
v___jp_2650_:
{
lean_object* v___x_2652_; lean_object* v___x_2653_; lean_object* v___x_2654_; size_t v___x_2655_; size_t v___x_2656_; lean_object* v___x_2657_; 
v___x_2652_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2652_, 0, v___x_2649_);
lean_ctor_set(v___x_2652_, 1, v___y_2651_);
v___x_2653_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2653_, 0, v___x_2652_);
lean_ctor_set(v___x_2653_, 1, v___x_2646_);
v___x_2654_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_withOptional(v___x_2648_, v___x_2653_);
v___x_2655_ = ((size_t)1ULL);
v___x_2656_ = lean_usize_add(v_i_2631_, v___x_2655_);
v___x_2657_ = lean_array_uset(v_bs_x27_2639_, v_i_2631_, v___x_2654_);
v_i_2631_ = v___x_2656_;
v_bs_2632_ = v___x_2657_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5___boxed(lean_object* v_sz_2669_, lean_object* v_i_2670_, lean_object* v_bs_2671_){
_start:
{
size_t v_sz_boxed_2672_; size_t v_i_boxed_2673_; lean_object* v_res_2674_; 
v_sz_boxed_2672_ = lean_unbox_usize(v_sz_2669_);
lean_dec(v_sz_2669_);
v_i_boxed_2673_ = lean_unbox_usize(v_i_2670_);
lean_dec(v_i_2670_);
v_res_2674_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5(v_sz_boxed_2672_, v_i_boxed_2673_, v_bs_2671_);
return v_res_2674_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2(lean_object* v_a_2675_){
_start:
{
size_t v_sz_2676_; size_t v___x_2677_; lean_object* v___x_2678_; lean_object* v___x_2679_; 
v_sz_2676_ = lean_array_size(v_a_2675_);
v___x_2677_ = ((size_t)0ULL);
v___x_2678_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2_spec__5(v_sz_2676_, v___x_2677_, v_a_2675_);
v___x_2679_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2679_, 0, v___x_2678_);
return v___x_2679_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3(size_t v_sz_2680_, size_t v_i_2681_, lean_object* v_bs_2682_){
_start:
{
uint8_t v___x_2683_; 
v___x_2683_ = lean_usize_dec_lt(v_i_2681_, v_sz_2680_);
if (v___x_2683_ == 0)
{
return v_bs_2682_;
}
else
{
lean_object* v_v_2684_; lean_object* v_path_2685_; lean_object* v_text_2686_; lean_object* v_origin_2687_; lean_object* v___x_2688_; lean_object* v_bs_x27_2689_; lean_object* v___x_2690_; lean_object* v___x_2691_; lean_object* v___x_2692_; lean_object* v___x_2693_; lean_object* v___x_2694_; lean_object* v___x_2695_; lean_object* v___x_2696_; lean_object* v___x_2697_; lean_object* v___x_2698_; lean_object* v___x_2699_; lean_object* v___y_2701_; 
v_v_2684_ = lean_array_uget_borrowed(v_bs_2682_, v_i_2681_);
v_path_2685_ = lean_ctor_get(v_v_2684_, 0);
lean_inc_ref(v_path_2685_);
v_text_2686_ = lean_ctor_get(v_v_2684_, 1);
lean_inc_ref(v_text_2686_);
v_origin_2687_ = lean_ctor_get(v_v_2684_, 2);
lean_inc(v_origin_2687_);
v___x_2688_ = lean_unsigned_to_nat(0u);
v_bs_x27_2689_ = lean_array_uset(v_bs_2682_, v_i_2681_, v___x_2688_);
v___x_2690_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__0));
v___x_2691_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2691_, 0, v_path_2685_);
v___x_2692_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2692_, 0, v___x_2690_);
lean_ctor_set(v___x_2692_, 1, v___x_2691_);
v___x_2693_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__2_spec__5_spec__15___closed__1));
v___x_2694_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2694_, 0, v_text_2686_);
v___x_2695_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2695_, 0, v___x_2693_);
lean_ctor_set(v___x_2695_, 1, v___x_2694_);
v___x_2696_ = lean_box(0);
v___x_2697_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2697_, 0, v___x_2695_);
lean_ctor_set(v___x_2697_, 1, v___x_2696_);
v___x_2698_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2698_, 0, v___x_2692_);
lean_ctor_set(v___x_2698_, 1, v___x_2697_);
v___x_2699_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
if (lean_obj_tag(v_origin_2687_) == 0)
{
lean_object* v___x_2709_; 
v___x_2709_ = lean_box(0);
v___y_2701_ = v___x_2709_;
goto v___jp_2700_;
}
else
{
lean_object* v_val_2710_; lean_object* v___x_2712_; uint8_t v_isShared_2713_; uint8_t v_isSharedCheck_2718_; 
v_val_2710_ = lean_ctor_get(v_origin_2687_, 0);
v_isSharedCheck_2718_ = !lean_is_exclusive(v_origin_2687_);
if (v_isSharedCheck_2718_ == 0)
{
v___x_2712_ = v_origin_2687_;
v_isShared_2713_ = v_isSharedCheck_2718_;
goto v_resetjp_2711_;
}
else
{
lean_inc(v_val_2710_);
lean_dec(v_origin_2687_);
v___x_2712_ = lean_box(0);
v_isShared_2713_ = v_isSharedCheck_2718_;
goto v_resetjp_2711_;
}
v_resetjp_2711_:
{
lean_object* v___x_2714_; lean_object* v___x_2716_; 
v___x_2714_ = lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonOrigin_toJson(v_val_2710_);
if (v_isShared_2713_ == 0)
{
lean_ctor_set(v___x_2712_, 0, v___x_2714_);
v___x_2716_ = v___x_2712_;
goto v_reusejp_2715_;
}
else
{
lean_object* v_reuseFailAlloc_2717_; 
v_reuseFailAlloc_2717_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2717_, 0, v___x_2714_);
v___x_2716_ = v_reuseFailAlloc_2717_;
goto v_reusejp_2715_;
}
v_reusejp_2715_:
{
v___y_2701_ = v___x_2716_;
goto v___jp_2700_;
}
}
}
v___jp_2700_:
{
lean_object* v___x_2702_; lean_object* v___x_2703_; lean_object* v___x_2704_; size_t v___x_2705_; size_t v___x_2706_; lean_object* v___x_2707_; 
v___x_2702_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2702_, 0, v___x_2699_);
lean_ctor_set(v___x_2702_, 1, v___y_2701_);
v___x_2703_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2703_, 0, v___x_2702_);
lean_ctor_set(v___x_2703_, 1, v___x_2696_);
v___x_2704_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_withOptional(v___x_2698_, v___x_2703_);
v___x_2705_ = ((size_t)1ULL);
v___x_2706_ = lean_usize_add(v_i_2681_, v___x_2705_);
v___x_2707_ = lean_array_uset(v_bs_x27_2689_, v_i_2681_, v___x_2704_);
v_i_2681_ = v___x_2706_;
v_bs_2682_ = v___x_2707_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3___boxed(lean_object* v_sz_2719_, lean_object* v_i_2720_, lean_object* v_bs_2721_){
_start:
{
size_t v_sz_boxed_2722_; size_t v_i_boxed_2723_; lean_object* v_res_2724_; 
v_sz_boxed_2722_ = lean_unbox_usize(v_sz_2719_);
lean_dec(v_sz_2719_);
v_i_boxed_2723_ = lean_unbox_usize(v_i_2720_);
lean_dec(v_i_2720_);
v_res_2724_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3(v_sz_boxed_2722_, v_i_boxed_2723_, v_bs_2721_);
return v_res_2724_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1(lean_object* v_a_2725_){
_start:
{
size_t v_sz_2726_; size_t v___x_2727_; lean_object* v___x_2728_; lean_object* v___x_2729_; 
v_sz_2726_ = lean_array_size(v_a_2725_);
v___x_2727_ = ((size_t)0ULL);
v___x_2728_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1_spec__3(v_sz_2726_, v___x_2727_, v_a_2725_);
v___x_2729_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2729_, 0, v___x_2728_);
return v___x_2729_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7(size_t v_sz_2730_, size_t v_i_2731_, lean_object* v_bs_2732_){
_start:
{
uint8_t v___x_2733_; 
v___x_2733_ = lean_usize_dec_lt(v_i_2731_, v_sz_2730_);
if (v___x_2733_ == 0)
{
return v_bs_2732_;
}
else
{
lean_object* v_v_2734_; lean_object* v_id_2735_; lean_object* v_labels_2736_; lean_object* v_hash_2737_; lean_object* v_origin_2738_; lean_object* v_data_2739_; lean_object* v___x_2740_; lean_object* v_bs_x27_2741_; lean_object* v___x_2742_; lean_object* v___x_2743_; lean_object* v___x_2744_; lean_object* v___x_2745_; lean_object* v___x_2746_; lean_object* v___x_2747_; lean_object* v___x_2748_; lean_object* v___x_2749_; lean_object* v___x_2750_; lean_object* v___x_2751_; lean_object* v___x_2752_; lean_object* v___x_2753_; lean_object* v___x_2754_; lean_object* v___x_2755_; lean_object* v___x_2756_; lean_object* v___x_2757_; lean_object* v___x_2758_; lean_object* v___x_2759_; lean_object* v___x_2760_; lean_object* v___x_2761_; lean_object* v___x_2762_; size_t v___x_2763_; size_t v___x_2764_; lean_object* v___x_2765_; 
v_v_2734_ = lean_array_uget_borrowed(v_bs_2732_, v_i_2731_);
v_id_2735_ = lean_ctor_get(v_v_2734_, 0);
lean_inc_ref(v_id_2735_);
v_labels_2736_ = lean_ctor_get(v_v_2734_, 1);
lean_inc_ref(v_labels_2736_);
v_hash_2737_ = lean_ctor_get(v_v_2734_, 2);
lean_inc_ref(v_hash_2737_);
v_origin_2738_ = lean_ctor_get(v_v_2734_, 3);
lean_inc_ref(v_origin_2738_);
v_data_2739_ = lean_ctor_get(v_v_2734_, 4);
lean_inc(v_data_2739_);
v___x_2740_ = lean_unsigned_to_nat(0u);
v_bs_x27_2741_ = lean_array_uset(v_bs_2732_, v_i_2731_, v___x_2740_);
v___x_2742_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__0));
v___x_2743_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2743_, 0, v_id_2735_);
v___x_2744_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2744_, 0, v___x_2742_);
lean_ctor_set(v___x_2744_, 1, v___x_2743_);
v___x_2745_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__1));
v___x_2746_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_labels_2736_);
v___x_2747_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2747_, 0, v___x_2745_);
lean_ctor_set(v___x_2747_, 1, v___x_2746_);
v___x_2748_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__2));
v___x_2749_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2749_, 0, v_hash_2737_);
v___x_2750_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2750_, 0, v___x_2748_);
lean_ctor_set(v___x_2750_, 1, v___x_2749_);
v___x_2751_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__3));
v___x_2752_ = lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonOrigin_toJson(v_origin_2738_);
v___x_2753_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2753_, 0, v___x_2751_);
lean_ctor_set(v___x_2753_, 1, v___x_2752_);
v___x_2754_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4));
v___x_2755_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2755_, 0, v___x_2754_);
lean_ctor_set(v___x_2755_, 1, v_data_2739_);
v___x_2756_ = lean_box(0);
v___x_2757_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2757_, 0, v___x_2755_);
lean_ctor_set(v___x_2757_, 1, v___x_2756_);
v___x_2758_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2758_, 0, v___x_2753_);
lean_ctor_set(v___x_2758_, 1, v___x_2757_);
v___x_2759_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2759_, 0, v___x_2750_);
lean_ctor_set(v___x_2759_, 1, v___x_2758_);
v___x_2760_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2760_, 0, v___x_2747_);
lean_ctor_set(v___x_2760_, 1, v___x_2759_);
v___x_2761_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2761_, 0, v___x_2744_);
lean_ctor_set(v___x_2761_, 1, v___x_2760_);
v___x_2762_ = l_Lean_Json_mkObj(v___x_2761_);
lean_dec_ref_known(v___x_2761_, 2);
v___x_2763_ = ((size_t)1ULL);
v___x_2764_ = lean_usize_add(v_i_2731_, v___x_2763_);
v___x_2765_ = lean_array_uset(v_bs_x27_2741_, v_i_2731_, v___x_2762_);
v_i_2731_ = v___x_2764_;
v_bs_2732_ = v___x_2765_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7___boxed(lean_object* v_sz_2767_, lean_object* v_i_2768_, lean_object* v_bs_2769_){
_start:
{
size_t v_sz_boxed_2770_; size_t v_i_boxed_2771_; lean_object* v_res_2772_; 
v_sz_boxed_2770_ = lean_unbox_usize(v_sz_2767_);
lean_dec(v_sz_2767_);
v_i_boxed_2771_ = lean_unbox_usize(v_i_2768_);
lean_dec(v_i_2768_);
v_res_2772_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7(v_sz_boxed_2770_, v_i_boxed_2771_, v_bs_2769_);
return v_res_2772_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3(lean_object* v_a_2773_){
_start:
{
size_t v_sz_2774_; size_t v___x_2775_; lean_object* v___x_2776_; lean_object* v___x_2777_; 
v_sz_2774_ = lean_array_size(v_a_2773_);
v___x_2775_ = ((size_t)0ULL);
v___x_2776_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3_spec__7(v_sz_2774_, v___x_2775_, v_a_2773_);
v___x_2777_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_2777_, 0, v___x_2776_);
return v___x_2777_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg(lean_object* v_launch_2779_, lean_object* v_version_2780_, lean_object* v_generatorVersion_2781_, lean_object* v_ctx_2782_, lean_object* v_input_2783_){
_start:
{
lean_object* v_scan_2785_; lean_object* v_workspace_2786_; lean_object* v_blocks_2787_; lean_object* v_scope_2788_; lean_object* v_require_2789_; lean_object* v_inputs_2790_; lean_object* v_blocks_2791_; lean_object* v_workspace_2792_; lean_object* v_files_2793_; lean_object* v_stray_2794_; lean_object* v_functions_2795_; lean_object* v_functionsError_2796_; lean_object* v_proofInputs_2797_; lean_object* v_data_2798_; lean_object* v___x_2799_; lean_object* v___x_2800_; lean_object* v___x_2801_; lean_object* v___x_2802_; lean_object* v___x_2803_; lean_object* v___x_2804_; lean_object* v___x_2805_; lean_object* v___x_2806_; lean_object* v___x_2807_; lean_object* v___x_2808_; lean_object* v___x_2809_; lean_object* v___x_2810_; lean_object* v___x_2811_; lean_object* v___x_2812_; lean_object* v___x_2813_; lean_object* v___x_2814_; lean_object* v___x_2815_; lean_object* v___x_2816_; lean_object* v___x_2817_; lean_object* v___x_2818_; lean_object* v___x_2819_; lean_object* v___x_2820_; lean_object* v___x_2821_; lean_object* v___x_2822_; lean_object* v___x_2823_; lean_object* v___x_2824_; lean_object* v___x_2825_; lean_object* v___x_2826_; lean_object* v___x_2827_; lean_object* v___x_2828_; lean_object* v___x_2829_; lean_object* v___x_2830_; lean_object* v___x_2831_; lean_object* v___x_2832_; lean_object* v___x_2833_; lean_object* v___x_2834_; lean_object* v___x_2835_; lean_object* v___x_2836_; lean_object* v___x_2837_; lean_object* v___x_2838_; lean_object* v___x_2839_; lean_object* v___x_2840_; lean_object* v___y_2842_; lean_object* v___y_2843_; lean_object* v___y_2844_; lean_object* v___x_2869_; lean_object* v___y_2871_; 
v_scan_2785_ = lean_ctor_get(v_input_2783_, 1);
lean_inc_ref(v_scan_2785_);
v_workspace_2786_ = lean_ctor_get(v_input_2783_, 0);
lean_inc_ref(v_workspace_2786_);
v_blocks_2787_ = lean_ctor_get(v_input_2783_, 2);
lean_inc_ref(v_blocks_2787_);
lean_dec_ref(v_input_2783_);
v_scope_2788_ = lean_ctor_get(v_scan_2785_, 0);
lean_inc_ref(v_scope_2788_);
v_require_2789_ = lean_ctor_get(v_scan_2785_, 1);
lean_inc_ref(v_require_2789_);
v_inputs_2790_ = lean_ctor_get(v_scan_2785_, 2);
lean_inc_ref(v_inputs_2790_);
v_blocks_2791_ = lean_ctor_get(v_scan_2785_, 3);
lean_inc_ref(v_blocks_2791_);
v_workspace_2792_ = lean_ctor_get(v_scan_2785_, 4);
lean_inc_ref(v_workspace_2792_);
v_files_2793_ = lean_ctor_get(v_scan_2785_, 5);
lean_inc_ref(v_files_2793_);
v_stray_2794_ = lean_ctor_get(v_scan_2785_, 6);
lean_inc_ref(v_stray_2794_);
v_functions_2795_ = lean_ctor_get(v_scan_2785_, 7);
lean_inc_ref(v_functions_2795_);
v_functionsError_2796_ = lean_ctor_get(v_scan_2785_, 8);
lean_inc(v_functionsError_2796_);
v_proofInputs_2797_ = lean_ctor_get(v_scan_2785_, 9);
lean_inc_ref(v_proofInputs_2797_);
v_data_2798_ = lean_ctor_get(v_scan_2785_, 11);
lean_inc(v_data_2798_);
lean_dec_ref(v_scan_2785_);
v___x_2799_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__3);
v___x_2800_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__5));
v___x_2801_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2801_, 0, v_workspace_2786_);
v___x_2802_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2802_, 0, v___x_2800_);
lean_ctor_set(v___x_2802_, 1, v___x_2801_);
v___x_2803_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scan___closed__0));
v___x_2804_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__1));
v___x_2805_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_scope_2788_);
v___x_2806_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2806_, 0, v___x_2804_);
lean_ctor_set(v___x_2806_, 1, v___x_2805_);
v___x_2807_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__6));
v___x_2808_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v_require_2789_);
v___x_2809_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2809_, 0, v___x_2807_);
lean_ctor_set(v___x_2809_, 1, v___x_2808_);
v___x_2810_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__3));
v___x_2811_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2811_, 0, v_inputs_2790_);
v___x_2812_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2812_, 0, v___x_2810_);
lean_ctor_set(v___x_2812_, 1, v___x_2811_);
v___x_2813_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__4));
v___x_2814_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__0(v_blocks_2791_);
v___x_2815_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2815_, 0, v___x_2813_);
lean_ctor_set(v___x_2815_, 1, v___x_2814_);
v___x_2816_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__1(v_workspace_2792_);
v___x_2817_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2817_, 0, v___x_2800_);
lean_ctor_set(v___x_2817_, 1, v___x_2816_);
v___x_2818_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__6));
v___x_2819_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__2(v_files_2793_);
v___x_2820_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2820_, 0, v___x_2818_);
lean_ctor_set(v___x_2820_, 1, v___x_2819_);
v___x_2821_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__7));
v___x_2822_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_stray_2794_);
v___x_2823_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2823_, 0, v___x_2821_);
lean_ctor_set(v___x_2823_, 1, v___x_2822_);
v___x_2824_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__1_spec__3_spec__11___closed__9));
v___x_2825_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Host_translate_spec__3(v_functions_2795_);
v___x_2826_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2826_, 0, v___x_2824_);
lean_ctor_set(v___x_2826_, 1, v___x_2825_);
v___x_2827_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__9));
v___x_2828_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2828_, 0, v_proofInputs_2797_);
v___x_2829_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2829_, 0, v___x_2827_);
lean_ctor_set(v___x_2829_, 1, v___x_2828_);
v___x_2830_ = lean_box(0);
v___x_2831_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2831_, 0, v___x_2829_);
lean_ctor_set(v___x_2831_, 1, v___x_2830_);
v___x_2832_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2832_, 0, v___x_2826_);
lean_ctor_set(v___x_2832_, 1, v___x_2831_);
v___x_2833_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2833_, 0, v___x_2823_);
lean_ctor_set(v___x_2833_, 1, v___x_2832_);
v___x_2834_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2834_, 0, v___x_2820_);
lean_ctor_set(v___x_2834_, 1, v___x_2833_);
v___x_2835_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2835_, 0, v___x_2817_);
lean_ctor_set(v___x_2835_, 1, v___x_2834_);
v___x_2836_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2836_, 0, v___x_2815_);
lean_ctor_set(v___x_2836_, 1, v___x_2835_);
v___x_2837_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2837_, 0, v___x_2812_);
lean_ctor_set(v___x_2837_, 1, v___x_2836_);
v___x_2838_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2838_, 0, v___x_2809_);
lean_ctor_set(v___x_2838_, 1, v___x_2837_);
v___x_2839_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2839_, 0, v___x_2806_);
lean_ctor_set(v___x_2839_, 1, v___x_2838_);
v___x_2840_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2840_, 0, v___x_2799_);
lean_ctor_set(v___x_2840_, 1, v___x_2839_);
v___x_2869_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0___closed__8));
if (lean_obj_tag(v_functionsError_2796_) == 0)
{
lean_object* v___x_2878_; 
v___x_2878_ = lean_box(0);
v___y_2871_ = v___x_2878_;
goto v___jp_2870_;
}
else
{
lean_object* v_val_2879_; lean_object* v___x_2881_; uint8_t v_isShared_2882_; uint8_t v_isSharedCheck_2887_; 
v_val_2879_ = lean_ctor_get(v_functionsError_2796_, 0);
v_isSharedCheck_2887_ = !lean_is_exclusive(v_functionsError_2796_);
if (v_isSharedCheck_2887_ == 0)
{
v___x_2881_ = v_functionsError_2796_;
v_isShared_2882_ = v_isSharedCheck_2887_;
goto v_resetjp_2880_;
}
else
{
lean_inc(v_val_2879_);
lean_dec(v_functionsError_2796_);
v___x_2881_ = lean_box(0);
v_isShared_2882_ = v_isSharedCheck_2887_;
goto v_resetjp_2880_;
}
v_resetjp_2880_:
{
lean_object* v___x_2883_; lean_object* v___x_2885_; 
v___x_2883_ = lp_leanfran_x2dcpp_Leanfran_Embed_instToJsonSourceError_toJson(v_val_2879_);
if (v_isShared_2882_ == 0)
{
lean_ctor_set(v___x_2881_, 0, v___x_2883_);
v___x_2885_ = v___x_2881_;
goto v_reusejp_2884_;
}
else
{
lean_object* v_reuseFailAlloc_2886_; 
v_reuseFailAlloc_2886_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2886_, 0, v___x_2883_);
v___x_2885_ = v_reuseFailAlloc_2886_;
goto v_reusejp_2884_;
}
v_reusejp_2884_:
{
v___y_2871_ = v___x_2885_;
goto v___jp_2870_;
}
}
}
v___jp_2841_:
{
lean_object* v_settings_2845_; lean_object* v_root_2846_; lean_object* v_config_2847_; lean_object* v___x_2848_; lean_object* v___x_2849_; lean_object* v___x_2850_; lean_object* v___x_2851_; lean_object* v___x_2852_; lean_object* v___x_2853_; lean_object* v___x_2854_; lean_object* v___x_2855_; lean_object* v___x_2856_; lean_object* v___x_2857_; lean_object* v___x_2858_; lean_object* v___x_2859_; lean_object* v___x_2860_; lean_object* v___x_2861_; lean_object* v___x_2862_; lean_object* v___x_2863_; lean_object* v___x_2864_; lean_object* v___x_2865_; lean_object* v_input_2866_; lean_object* v___x_2867_; lean_object* v___x_2868_; 
v_settings_2845_ = lean_ctor_get(v_ctx_2782_, 7);
v_root_2846_ = lean_ctor_get(v_ctx_2782_, 1);
v_config_2847_ = lean_ctor_get(v_settings_2845_, 0);
v___x_2848_ = lean_array_to_list(v_blocks_2787_);
v___x_2849_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Host_translate_spec__4(v___x_2848_, v___x_2830_);
lean_inc_ref(v___y_2843_);
v___x_2850_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2850_, 0, v___y_2843_);
lean_ctor_set(v___x_2850_, 1, v___y_2844_);
v___x_2851_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2851_, 0, v___x_2850_);
lean_ctor_set(v___x_2851_, 1, v___x_2830_);
v___x_2852_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2852_, 0, v___y_2842_);
lean_ctor_set(v___x_2852_, 1, v___x_2851_);
v___x_2853_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_withOptional(v___x_2840_, v___x_2852_);
v___x_2854_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2854_, 0, v___x_2803_);
lean_ctor_set(v___x_2854_, 1, v___x_2853_);
v___x_2855_ = l_Lean_Json_mkObj(v___x_2849_);
lean_dec(v___x_2849_);
v___x_2856_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2856_, 0, v___x_2813_);
lean_ctor_set(v___x_2856_, 1, v___x_2855_);
v___x_2857_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2857_, 0, v___x_2856_);
lean_ctor_set(v___x_2857_, 1, v___x_2830_);
v___x_2858_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2858_, 0, v___x_2854_);
lean_ctor_set(v___x_2858_, 1, v___x_2857_);
v___x_2859_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2859_, 0, v___x_2802_);
lean_ctor_set(v___x_2859_, 1, v___x_2858_);
v___x_2860_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2860_, 0, v___x_2799_);
lean_ctor_set(v___x_2860_, 1, v___x_2859_);
v___x_2861_ = l_Lean_Json_mkObj(v___x_2860_);
lean_dec_ref_known(v___x_2860_, 2);
v___x_2862_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__4));
lean_inc_ref(v_root_2846_);
v___x_2863_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2863_, 0, v_root_2846_);
v___x_2864_ = l_Lean_Json_setObjVal_x21(v___x_2861_, v___x_2862_, v___x_2863_);
v___x_2865_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_scanInput___closed__5));
lean_inc(v_config_2847_);
v_input_2866_ = l_Lean_Json_setObjVal_x21(v___x_2864_, v___x_2865_, v_config_2847_);
v___x_2867_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___closed__0));
v___x_2868_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_translate_spec__5(v_launch_2779_, v_version_2780_, v_generatorVersion_2781_, v_ctx_2782_, v___x_2867_, v_input_2866_);
return v___x_2868_;
}
v___jp_2870_:
{
lean_object* v___x_2872_; lean_object* v___x_2873_; lean_object* v___x_2874_; uint8_t v___x_2875_; 
v___x_2872_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2872_, 0, v___x_2869_);
lean_ctor_set(v___x_2872_, 1, v___y_2871_);
v___x_2873_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__4));
v___x_2874_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Host_call___at___00Leanfran_Embed_Host_scan_spec__0_spec__4_spec__9_spec__21___closed__5);
v___x_2875_ = l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(v_data_2798_, v___x_2874_);
if (v___x_2875_ == 0)
{
lean_object* v___x_2876_; 
v___x_2876_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2876_, 0, v_data_2798_);
v___y_2842_ = v___x_2872_;
v___y_2843_ = v___x_2873_;
v___y_2844_ = v___x_2876_;
goto v___jp_2841_;
}
else
{
lean_object* v___x_2877_; 
lean_dec(v_data_2798_);
v___x_2877_ = lean_box(0);
v___y_2842_ = v___x_2872_;
v___y_2843_ = v___x_2873_;
v___y_2844_ = v___x_2877_;
goto v___jp_2841_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg___boxed(lean_object* v_launch_2888_, lean_object* v_version_2889_, lean_object* v_generatorVersion_2890_, lean_object* v_ctx_2891_, lean_object* v_input_2892_, lean_object* v_a_2893_){
_start:
{
lean_object* v_res_2894_; 
v_res_2894_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg(v_launch_2888_, v_version_2889_, v_generatorVersion_2890_, v_ctx_2891_, v_input_2892_);
return v_res_2894_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate(lean_object* v_launch_2895_, lean_object* v_version_2896_, lean_object* v_generatorVersion_2897_, lean_object* v_ctx_2898_, lean_object* v_x_2899_, lean_object* v_input_2900_){
_start:
{
lean_object* v___x_2902_; 
v___x_2902_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___redArg(v_launch_2895_, v_version_2896_, v_generatorVersion_2897_, v_ctx_2898_, v_input_2900_);
return v___x_2902_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate___boxed(lean_object* v_launch_2903_, lean_object* v_version_2904_, lean_object* v_generatorVersion_2905_, lean_object* v_ctx_2906_, lean_object* v_x_2907_, lean_object* v_input_2908_, lean_object* v_a_2909_){
_start:
{
lean_object* v_res_2910_; 
v_res_2910_ = lp_leanfran_x2dcpp_Leanfran_Embed_Host_translate(v_launch_2903_, v_version_2904_, v_generatorVersion_2905_, v_ctx_2906_, v_x_2907_, v_input_2908_);
return v_res_2910_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Host(uint8_t builtin) {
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
