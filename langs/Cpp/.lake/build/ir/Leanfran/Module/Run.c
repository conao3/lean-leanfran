// Lean compiler output
// Module: Leanfran.Module.Run
// Imports: public import Init public meta import Init public import Lean.CoreM public import Leanfran.Cli public import Leanfran.Module.Job public import Leanfran.Module.SearchPath public import Leanfran.Module.Summary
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
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_leanName(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_typeModules(lean_object*);
lean_object* l_String_toName(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll(lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t, lean_object*);
lean_object* l_Lean_Environment_getModuleIdx_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_order(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure(lean_object*, uint32_t, lean_object*);
extern lean_object* l_Lean_instInhabitedFileMap_default;
extern lean_object* l_Lean_Options_empty;
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
lean_object* lean_io_get_num_heartbeats();
lean_object* lean_st_mk_ref(lean_object*);
extern lean_object* l_Lean_inheritedTraceOptions;
lean_object* lean_st_ref_get(lean_object*);
extern lean_object* l_Lean_diagnostics;
uint8_t l_Lean_Option_get___at___00Lean_useDiagnosticMsg_spec__0(lean_object*, lean_object*);
extern lean_object* l_Lean_maxRecDepth;
lean_object* l_Lean_Option_get___at___00Lean_Core_getMaxHeartbeats_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_MessageData_toString(lean_object*);
lean_object* l_Lean_InternalExceptionId_getName(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_st_ref_take(lean_object*);
lean_object* l_Lean_Kernel_enableDiag(lean_object*, uint8_t);
lean_object* lean_st_ref_put(lean_object*, lean_object*);
uint8_t l_Lean_Kernel_isDiagnosticsEnabled(lean_object*);
lean_object* lean_array_set(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object*, lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_Array_zip___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_printSummaries(uint8_t, uint8_t, lean_object*);
uint32_t lp_leanfran_x2dcpp_Leanfran_Module_exitCode(lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--module-name"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "<Name>"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 56, .m_capacity = 56, .m_length = 55, .m_data = "Lean module to generate from (required unless --batch)."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__3_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "--roots"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 73, .m_capacity = 73, .m_length = 72, .m_data = "Definitions to generate (default: the public definitions of the module)."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__6_value),LEAN_SCALAR_PTR_LITERAL(2, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "--namespace"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 73, .m_capacity = 73, .m_length = 72, .m_data = "Lean namespace removed from the public names (default: the module name)."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__10_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--output-file"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "<path>"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 64, .m_capacity = 64, .m_length = 63, .m_data = "Write the generated module here (default: the standard output)."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__12_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__13_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__14_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "--output-dir"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "<dir>"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__17_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 45, .m_capacity = 45, .m_length = 44, .m_data = "Write the generated files in this directory."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__18_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__17_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__18_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__19_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--type-module"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "<Name>="};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__21 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__21_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 53, .m_capacity = 53, .m_length = 52, .m_data = "Types in the Lean namespace are those of the target."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__22 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__22_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "--batch"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "<file>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 30, .m_capacity = 30, .m_length = 29, .m_data = "Run the jobs of a JSON array."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__2_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--import"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "More modules to import"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--search-path"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "More .olean search directories."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__17_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__8_value),LEAN_SCALAR_PTR_LITERAL(2, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "<value>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__14_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "text"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__15_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__15_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "Format of the summary."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__17_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__11_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__12_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__14_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__16_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__17_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__18_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__18_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__19_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "': '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "' is not a Lean name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "expected '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = " <Name>=<target>', got '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "="};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "'--type-module': "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = "--output-dir is required"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 51, .m_capacity = 51, .m_length = 50, .m_data = "'--output-dir' cannot be used with '--output-file'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "--module-name is required"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "<leanfran>"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "_uniq"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__1_value),LEAN_SCALAR_PTR_LITERAL(237, 141, 162, 170, 202, 74, 55, 55)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__2_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__4_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__13_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "internal exception "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "internal exception #"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__17_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = " (unknown)"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__18_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg___boxed(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7(lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = " module generate"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "' cannot be used with '--batch'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_command___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "module generate"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_command___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_command___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_command___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_command(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(uint8_t v_condition_3_, lean_object* v_opt_4_){
_start:
{
if (v_condition_3_ == 0)
{
lean_object* v___x_5_; 
lean_dec_ref(v_opt_4_);
v___x_5_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___closed__0));
return v___x_5_;
}
else
{
lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; 
v___x_6_ = lean_unsigned_to_nat(1u);
v___x_7_ = lean_mk_empty_array_with_capacity(v___x_6_);
v___x_8_ = lean_array_push(v___x_7_, v_opt_4_);
return v___x_8_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when___boxed(lean_object* v_condition_9_, lean_object* v_opt_10_){
_start:
{
uint8_t v_condition_boxed_11_; lean_object* v_res_12_; 
v_condition_boxed_11_ = lean_unbox(v_condition_9_);
v_res_12_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(v_condition_boxed_11_, v_opt_10_);
return v_res_12_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg(lean_object* v_l_77_){
_start:
{
lean_object* v_shape_78_; lean_object* v_pathOption_x3f_79_; lean_object* v_target_80_; lean_object* v_jobOptions_81_; uint8_t v_namespaces_82_; uint8_t v_outputFile_83_; uint8_t v_outputDir_84_; uint8_t v_typeModules_85_; uint8_t v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; uint8_t v___x_89_; lean_object* v___x_90_; lean_object* v___x_91_; lean_object* v___x_92_; lean_object* v___x_93_; lean_object* v___y_95_; 
v_shape_78_ = lean_ctor_get(v_l_77_, 2);
lean_inc_ref(v_shape_78_);
v_pathOption_x3f_79_ = lean_ctor_get(v_l_77_, 3);
lean_inc(v_pathOption_x3f_79_);
v_target_80_ = lean_ctor_get(v_l_77_, 4);
lean_inc_ref(v_target_80_);
v_jobOptions_81_ = lean_ctor_get(v_l_77_, 5);
lean_inc_ref(v_jobOptions_81_);
lean_dec_ref(v_l_77_);
v_namespaces_82_ = lean_ctor_get_uint8(v_shape_78_, 0);
v_outputFile_83_ = lean_ctor_get_uint8(v_shape_78_, 2);
v_outputDir_84_ = lean_ctor_get_uint8(v_shape_78_, 3);
v_typeModules_85_ = lean_ctor_get_uint8(v_shape_78_, 4);
lean_dec_ref(v_shape_78_);
v___x_86_ = 0;
v___x_87_ = lean_box(0);
v___x_88_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2));
v___x_89_ = 2;
v___x_90_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__8));
v___x_91_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__11));
v___x_92_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(v_namespaces_82_, v___x_91_);
v___x_93_ = l_Array_append___redArg(v___x_90_, v___x_92_);
lean_dec_ref(v___x_92_);
if (lean_obj_tag(v_pathOption_x3f_79_) == 0)
{
v___y_95_ = v___x_88_;
goto v___jp_94_;
}
else
{
lean_object* v_val_111_; lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; 
v_val_111_ = lean_ctor_get(v_pathOption_x3f_79_, 0);
lean_inc(v_val_111_);
lean_dec_ref_known(v_pathOption_x3f_79_, 1);
v___x_112_ = lean_unsigned_to_nat(1u);
v___x_113_ = lean_mk_empty_array_with_capacity(v___x_112_);
v___x_114_ = lean_array_push(v___x_113_, v_val_111_);
v___y_95_ = v___x_114_;
goto v___jp_94_;
}
v___jp_94_:
{
lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_100_; lean_object* v___x_101_; lean_object* v___x_102_; lean_object* v___x_103_; lean_object* v___x_104_; lean_object* v___x_105_; lean_object* v___x_106_; lean_object* v___x_107_; lean_object* v___x_108_; lean_object* v___x_109_; lean_object* v___x_110_; 
v___x_96_ = l_Array_append___redArg(v___x_93_, v___y_95_);
lean_dec_ref(v___y_95_);
v___x_97_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__15));
v___x_98_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(v_outputFile_83_, v___x_97_);
v___x_99_ = l_Array_append___redArg(v___x_96_, v___x_98_);
lean_dec_ref(v___x_98_);
v___x_100_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__19));
v___x_101_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(v_outputDir_84_, v___x_100_);
v___x_102_ = l_Array_append___redArg(v___x_99_, v___x_101_);
lean_dec_ref(v___x_101_);
v___x_103_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20));
v___x_104_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__21));
v___x_105_ = lean_string_append(v___x_104_, v_target_80_);
lean_dec_ref(v_target_80_);
v___x_106_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__22));
v___x_107_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_107_, 0, v___x_103_);
lean_ctor_set(v___x_107_, 1, v___x_105_);
lean_ctor_set(v___x_107_, 2, v___x_87_);
lean_ctor_set(v___x_107_, 3, v___x_88_);
lean_ctor_set(v___x_107_, 4, v___x_106_);
lean_ctor_set_uint8(v___x_107_, sizeof(void*)*5, v___x_89_);
lean_ctor_set_uint8(v___x_107_, sizeof(void*)*5 + 1, v___x_86_);
v___x_108_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_when(v_typeModules_85_, v___x_107_);
v___x_109_ = l_Array_append___redArg(v___x_102_, v___x_108_);
lean_dec_ref(v___x_108_);
v___x_110_ = l_Array_append___redArg(v___x_109_, v_jobOptions_81_);
lean_dec_ref(v_jobOptions_81_);
return v___x_110_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions(lean_object* v_00_u03b1_115_, lean_object* v_l_116_){
_start:
{
lean_object* v___x_117_; 
v___x_117_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg(v_l_116_);
return v___x_117_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10(void){
_start:
{
lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; 
v___x_142_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__3));
v___x_143_ = lean_unsigned_to_nat(3u);
v___x_144_ = lean_mk_empty_array_with_capacity(v___x_143_);
v___x_145_ = lean_array_push(v___x_144_, v___x_142_);
return v___x_145_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg(lean_object* v_l_171_){
_start:
{
lean_object* v_runOptions_172_; lean_object* v_csimp_173_; lean_object* v___x_174_; uint8_t v___x_175_; lean_object* v___x_176_; lean_object* v___x_177_; lean_object* v___x_178_; uint8_t v___x_179_; lean_object* v___x_180_; lean_object* v___x_181_; lean_object* v___x_182_; lean_object* v___x_183_; lean_object* v___x_184_; lean_object* v___x_185_; lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; lean_object* v___x_193_; 
v_runOptions_172_ = lean_ctor_get(v_l_171_, 6);
lean_inc_ref(v_runOptions_172_);
v_csimp_173_ = lean_ctor_get(v_l_171_, 7);
lean_inc_ref(v_csimp_173_);
v___x_174_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg(v_l_171_);
v___x_175_ = 0;
v___x_176_ = lean_box(0);
v___x_177_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2));
v___x_178_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4));
v___x_179_ = 2;
v___x_180_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__1));
v___x_181_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__5));
v___x_182_ = lean_string_append(v___x_181_, v_csimp_173_);
lean_dec_ref(v_csimp_173_);
v___x_183_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__6));
v___x_184_ = lean_string_append(v___x_182_, v___x_183_);
v___x_185_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_185_, 0, v___x_178_);
lean_ctor_set(v___x_185_, 1, v___x_180_);
lean_ctor_set(v___x_185_, 2, v___x_176_);
lean_ctor_set(v___x_185_, 3, v___x_177_);
lean_ctor_set(v___x_185_, 4, v___x_184_);
lean_ctor_set_uint8(v___x_185_, sizeof(void*)*5, v___x_179_);
lean_ctor_set_uint8(v___x_185_, sizeof(void*)*5 + 1, v___x_175_);
v___x_186_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__9));
v___x_187_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10, &lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__10);
v___x_188_ = lean_array_push(v___x_187_, v___x_185_);
v___x_189_ = lean_array_push(v___x_188_, v___x_186_);
v___x_190_ = l_Array_append___redArg(v___x_174_, v___x_189_);
lean_dec_ref(v___x_189_);
v___x_191_ = l_Array_append___redArg(v___x_190_, v_runOptions_172_);
lean_dec_ref(v_runOptions_172_);
v___x_192_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__19));
v___x_193_ = l_Array_append___redArg(v___x_191_, v___x_192_);
return v___x_193_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_options(lean_object* v_00_u03b1_194_, lean_object* v_l_195_){
_start:
{
lean_object* v___x_196_; 
v___x_196_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg(v_l_195_);
return v___x_196_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(lean_object* v_l_198_){
_start:
{
lean_object* v_lang_199_; lean_object* v___x_200_; lean_object* v___x_201_; 
v_lang_199_ = lean_ctor_get(v_l_198_, 0);
v___x_200_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___closed__0));
v___x_201_ = lean_string_append(v___x_200_, v_lang_199_);
return v___x_201_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg___boxed(lean_object* v_l_202_){
_start:
{
lean_object* v_res_203_; 
v_res_203_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(v_l_202_);
lean_dec_ref(v_l_202_);
return v_res_203_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place(lean_object* v_00_u03b1_204_, lean_object* v_l_205_){
_start:
{
lean_object* v___x_206_; 
v___x_206_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(v_l_205_);
return v___x_206_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_Language_place___boxed(lean_object* v_00_u03b1_207_, lean_object* v_l_208_){
_start:
{
lean_object* v_res_209_; 
v_res_209_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place(v_00_u03b1_207_, v_l_208_);
lean_dec_ref(v_l_208_);
return v_res_209_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName(lean_object* v_option_213_, lean_object* v_text_214_){
_start:
{
lean_object* v___x_215_; 
lean_inc_ref(v_text_214_);
v___x_215_ = lp_leanfran_x2dcpp_Leanfran_Module_leanName(v_text_214_);
if (lean_obj_tag(v___x_215_) == 0)
{
lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; 
v___x_216_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0));
v___x_217_ = lean_string_append(v___x_216_, v_option_213_);
v___x_218_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__1));
v___x_219_ = lean_string_append(v___x_217_, v___x_218_);
v___x_220_ = lean_string_append(v___x_219_, v_text_214_);
lean_dec_ref(v_text_214_);
v___x_221_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__2));
v___x_222_ = lean_string_append(v___x_220_, v___x_221_);
v___x_223_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_223_, 0, v___x_222_);
return v___x_223_;
}
else
{
lean_object* v_val_224_; lean_object* v___x_226_; uint8_t v_isShared_227_; uint8_t v_isSharedCheck_231_; 
lean_dec_ref(v_text_214_);
v_val_224_ = lean_ctor_get(v___x_215_, 0);
v_isSharedCheck_231_ = !lean_is_exclusive(v___x_215_);
if (v_isSharedCheck_231_ == 0)
{
v___x_226_ = v___x_215_;
v_isShared_227_ = v_isSharedCheck_231_;
goto v_resetjp_225_;
}
else
{
lean_inc(v_val_224_);
lean_dec(v___x_215_);
v___x_226_ = lean_box(0);
v_isShared_227_ = v_isSharedCheck_231_;
goto v_resetjp_225_;
}
v_resetjp_225_:
{
lean_object* v___x_229_; 
if (v_isShared_227_ == 0)
{
v___x_229_ = v___x_226_;
goto v_reusejp_228_;
}
else
{
lean_object* v_reuseFailAlloc_230_; 
v_reuseFailAlloc_230_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_230_, 0, v_val_224_);
v___x_229_ = v_reuseFailAlloc_230_;
goto v_reusejp_228_;
}
v_reusejp_228_:
{
return v___x_229_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName___boxed(lean_object* v_option_232_, lean_object* v_text_233_){
_start:
{
lean_object* v_res_234_; 
v_res_234_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v_option_232_, v_text_233_);
lean_dec_ref(v_option_232_);
return v_res_234_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(lean_object* v_option_238_, lean_object* v_text_239_){
_start:
{
lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; lean_object* v___x_244_; lean_object* v___x_245_; lean_object* v___x_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; 
v___x_240_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__0));
v___x_241_ = lean_string_append(v___x_240_, v_option_238_);
v___x_242_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__1));
v___x_243_ = lean_string_append(v___x_241_, v___x_242_);
v___x_244_ = lean_string_append(v___x_243_, v_option_238_);
v___x_245_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___closed__2));
v___x_246_ = lean_string_append(v___x_244_, v___x_245_);
v___x_247_ = lean_string_append(v___x_246_, v_text_239_);
v___x_248_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0));
v___x_249_ = lean_string_append(v___x_247_, v___x_248_);
return v___x_249_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected___boxed(lean_object* v_option_250_, lean_object* v_text_251_){
_start:
{
lean_object* v_res_252_; 
v_res_252_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(v_option_250_, v_text_251_);
lean_dec_ref(v_text_251_);
lean_dec_ref(v_option_250_);
return v_res_252_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule(lean_object* v_option_254_, lean_object* v_text_255_){
_start:
{
lean_object* v___x_259_; lean_object* v___x_260_; lean_object* v___x_261_; lean_object* v___x_262_; 
v___x_259_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___closed__0));
v___x_260_ = lean_unsigned_to_nat(0u);
v___x_261_ = lean_box(0);
v___x_262_ = l_String_splitOnAux(v_text_255_, v___x_259_, v___x_260_, v___x_260_, v___x_260_, v___x_261_);
if (lean_obj_tag(v___x_262_) == 1)
{
lean_object* v_tail_263_; 
v_tail_263_ = lean_ctor_get(v___x_262_, 1);
lean_inc(v_tail_263_);
if (lean_obj_tag(v_tail_263_) == 1)
{
lean_object* v_tail_264_; 
v_tail_264_ = lean_ctor_get(v_tail_263_, 1);
if (lean_obj_tag(v_tail_264_) == 0)
{
lean_object* v_head_265_; lean_object* v_head_266_; lean_object* v___x_268_; uint8_t v_isShared_269_; uint8_t v_isSharedCheck_290_; 
v_head_265_ = lean_ctor_get(v___x_262_, 0);
lean_inc(v_head_265_);
lean_dec_ref_known(v___x_262_, 2);
v_head_266_ = lean_ctor_get(v_tail_263_, 0);
v_isSharedCheck_290_ = !lean_is_exclusive(v_tail_263_);
if (v_isSharedCheck_290_ == 0)
{
lean_object* v_unused_291_; 
v_unused_291_ = lean_ctor_get(v_tail_263_, 1);
lean_dec(v_unused_291_);
v___x_268_ = v_tail_263_;
v_isShared_269_ = v_isSharedCheck_290_;
goto v_resetjp_267_;
}
else
{
lean_inc(v_head_266_);
lean_dec(v_tail_263_);
v___x_268_ = lean_box(0);
v_isShared_269_ = v_isSharedCheck_290_;
goto v_resetjp_267_;
}
v_resetjp_267_:
{
lean_object* v___x_270_; 
v___x_270_ = lp_leanfran_x2dcpp_Leanfran_Module_leanName(v_head_265_);
if (lean_obj_tag(v___x_270_) == 0)
{
lean_object* v___x_271_; lean_object* v___x_272_; 
lean_del_object(v___x_268_);
lean_dec(v_head_266_);
v___x_271_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(v_option_254_, v_text_255_);
v___x_272_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_272_, 0, v___x_271_);
return v___x_272_;
}
else
{
lean_object* v_val_273_; lean_object* v___x_275_; uint8_t v_isShared_276_; uint8_t v_isSharedCheck_289_; 
v_val_273_ = lean_ctor_get(v___x_270_, 0);
v_isSharedCheck_289_ = !lean_is_exclusive(v___x_270_);
if (v_isSharedCheck_289_ == 0)
{
v___x_275_ = v___x_270_;
v_isShared_276_ = v_isSharedCheck_289_;
goto v_resetjp_274_;
}
else
{
lean_inc(v_val_273_);
lean_dec(v___x_270_);
v___x_275_ = lean_box(0);
v_isShared_276_ = v_isSharedCheck_289_;
goto v_resetjp_274_;
}
v_resetjp_274_:
{
lean_object* v___x_277_; uint8_t v___x_278_; 
v___x_277_ = lean_string_utf8_byte_size(v_head_266_);
v___x_278_ = lean_nat_dec_eq(v___x_277_, v___x_260_);
if (v___x_278_ == 0)
{
lean_object* v___x_280_; 
if (v_isShared_269_ == 0)
{
lean_ctor_set_tag(v___x_268_, 0);
lean_ctor_set(v___x_268_, 1, v_head_266_);
lean_ctor_set(v___x_268_, 0, v_val_273_);
v___x_280_ = v___x_268_;
goto v_reusejp_279_;
}
else
{
lean_object* v_reuseFailAlloc_284_; 
v_reuseFailAlloc_284_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_284_, 0, v_val_273_);
lean_ctor_set(v_reuseFailAlloc_284_, 1, v_head_266_);
v___x_280_ = v_reuseFailAlloc_284_;
goto v_reusejp_279_;
}
v_reusejp_279_:
{
lean_object* v___x_282_; 
if (v_isShared_276_ == 0)
{
lean_ctor_set(v___x_275_, 0, v___x_280_);
v___x_282_ = v___x_275_;
goto v_reusejp_281_;
}
else
{
lean_object* v_reuseFailAlloc_283_; 
v_reuseFailAlloc_283_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_283_, 0, v___x_280_);
v___x_282_ = v_reuseFailAlloc_283_;
goto v_reusejp_281_;
}
v_reusejp_281_:
{
return v___x_282_;
}
}
}
else
{
lean_object* v___x_285_; lean_object* v___x_287_; 
lean_dec(v_val_273_);
lean_del_object(v___x_268_);
lean_dec(v_head_266_);
v___x_285_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(v_option_254_, v_text_255_);
if (v_isShared_276_ == 0)
{
lean_ctor_set_tag(v___x_275_, 0);
lean_ctor_set(v___x_275_, 0, v___x_285_);
v___x_287_ = v___x_275_;
goto v_reusejp_286_;
}
else
{
lean_object* v_reuseFailAlloc_288_; 
v_reuseFailAlloc_288_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_288_, 0, v___x_285_);
v___x_287_ = v_reuseFailAlloc_288_;
goto v_reusejp_286_;
}
v_reusejp_286_:
{
return v___x_287_;
}
}
}
}
}
}
else
{
lean_dec_ref_known(v_tail_263_, 2);
lean_dec_ref_known(v___x_262_, 2);
goto v___jp_256_;
}
}
else
{
lean_dec_ref_known(v___x_262_, 2);
lean_dec(v_tail_263_);
goto v___jp_256_;
}
}
else
{
lean_dec(v___x_262_);
goto v___jp_256_;
}
v___jp_256_:
{
lean_object* v___x_257_; lean_object* v___x_258_; 
v___x_257_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule_expected(v_option_254_, v_text_255_);
v___x_258_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_258_, 0, v___x_257_);
return v___x_258_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule___boxed(lean_object* v_option_292_, lean_object* v_text_293_){
_start:
{
lean_object* v_res_294_; 
v_res_294_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule(v_option_292_, v_text_293_);
lean_dec_ref(v_text_293_);
lean_dec_ref(v_option_292_);
return v_res_294_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0(size_t v_sz_295_, size_t v_i_296_, lean_object* v_bs_297_){
_start:
{
uint8_t v___x_298_; 
v___x_298_ = lean_usize_dec_lt(v_i_296_, v_sz_295_);
if (v___x_298_ == 0)
{
lean_object* v___x_299_; 
v___x_299_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_299_, 0, v_bs_297_);
return v___x_299_;
}
else
{
lean_object* v___x_300_; lean_object* v_v_301_; lean_object* v___x_302_; 
v___x_300_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5));
v_v_301_ = lean_array_uget_borrowed(v_bs_297_, v_i_296_);
lean_inc(v_v_301_);
v___x_302_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v___x_300_, v_v_301_);
if (lean_obj_tag(v___x_302_) == 0)
{
lean_object* v_a_303_; lean_object* v___x_305_; uint8_t v_isShared_306_; uint8_t v_isSharedCheck_310_; 
lean_dec_ref(v_bs_297_);
v_a_303_ = lean_ctor_get(v___x_302_, 0);
v_isSharedCheck_310_ = !lean_is_exclusive(v___x_302_);
if (v_isSharedCheck_310_ == 0)
{
v___x_305_ = v___x_302_;
v_isShared_306_ = v_isSharedCheck_310_;
goto v_resetjp_304_;
}
else
{
lean_inc(v_a_303_);
lean_dec(v___x_302_);
v___x_305_ = lean_box(0);
v_isShared_306_ = v_isSharedCheck_310_;
goto v_resetjp_304_;
}
v_resetjp_304_:
{
lean_object* v___x_308_; 
if (v_isShared_306_ == 0)
{
v___x_308_ = v___x_305_;
goto v_reusejp_307_;
}
else
{
lean_object* v_reuseFailAlloc_309_; 
v_reuseFailAlloc_309_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_309_, 0, v_a_303_);
v___x_308_ = v_reuseFailAlloc_309_;
goto v_reusejp_307_;
}
v_reusejp_307_:
{
return v___x_308_;
}
}
}
else
{
lean_object* v_a_311_; lean_object* v___x_312_; lean_object* v_bs_x27_313_; size_t v___x_314_; size_t v___x_315_; lean_object* v___x_316_; 
v_a_311_ = lean_ctor_get(v___x_302_, 0);
lean_inc(v_a_311_);
lean_dec_ref_known(v___x_302_, 1);
v___x_312_ = lean_unsigned_to_nat(0u);
v_bs_x27_313_ = lean_array_uset(v_bs_297_, v_i_296_, v___x_312_);
v___x_314_ = ((size_t)1ULL);
v___x_315_ = lean_usize_add(v_i_296_, v___x_314_);
v___x_316_ = lean_array_uset(v_bs_x27_313_, v_i_296_, v_a_311_);
v_i_296_ = v___x_315_;
v_bs_297_ = v___x_316_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0___boxed(lean_object* v_sz_318_, lean_object* v_i_319_, lean_object* v_bs_320_){
_start:
{
size_t v_sz_boxed_321_; size_t v_i_boxed_322_; lean_object* v_res_323_; 
v_sz_boxed_321_ = lean_unbox_usize(v_sz_318_);
lean_dec(v_sz_318_);
v_i_boxed_322_ = lean_unbox_usize(v_i_319_);
lean_dec(v_i_319_);
v_res_323_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0(v_sz_boxed_321_, v_i_boxed_322_, v_bs_320_);
return v_res_323_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1(size_t v_sz_324_, size_t v_i_325_, lean_object* v_bs_326_){
_start:
{
uint8_t v___x_327_; 
v___x_327_ = lean_usize_dec_lt(v_i_325_, v_sz_324_);
if (v___x_327_ == 0)
{
lean_object* v___x_328_; 
v___x_328_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_328_, 0, v_bs_326_);
return v___x_328_;
}
else
{
lean_object* v___x_329_; lean_object* v_v_330_; lean_object* v___x_331_; 
v___x_329_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20));
v_v_330_ = lean_array_uget_borrowed(v_bs_326_, v_i_325_);
v___x_331_ = lp_leanfran_x2dcpp_Leanfran_Module_optionTypeModule(v___x_329_, v_v_330_);
if (lean_obj_tag(v___x_331_) == 0)
{
lean_object* v_a_332_; lean_object* v___x_334_; uint8_t v_isShared_335_; uint8_t v_isSharedCheck_339_; 
lean_dec_ref(v_bs_326_);
v_a_332_ = lean_ctor_get(v___x_331_, 0);
v_isSharedCheck_339_ = !lean_is_exclusive(v___x_331_);
if (v_isSharedCheck_339_ == 0)
{
v___x_334_ = v___x_331_;
v_isShared_335_ = v_isSharedCheck_339_;
goto v_resetjp_333_;
}
else
{
lean_inc(v_a_332_);
lean_dec(v___x_331_);
v___x_334_ = lean_box(0);
v_isShared_335_ = v_isSharedCheck_339_;
goto v_resetjp_333_;
}
v_resetjp_333_:
{
lean_object* v___x_337_; 
if (v_isShared_335_ == 0)
{
v___x_337_ = v___x_334_;
goto v_reusejp_336_;
}
else
{
lean_object* v_reuseFailAlloc_338_; 
v_reuseFailAlloc_338_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_338_, 0, v_a_332_);
v___x_337_ = v_reuseFailAlloc_338_;
goto v_reusejp_336_;
}
v_reusejp_336_:
{
return v___x_337_;
}
}
}
else
{
lean_object* v_a_340_; lean_object* v___x_341_; lean_object* v_bs_x27_342_; size_t v___x_343_; size_t v___x_344_; lean_object* v___x_345_; 
v_a_340_ = lean_ctor_get(v___x_331_, 0);
lean_inc(v_a_340_);
lean_dec_ref_known(v___x_331_, 1);
v___x_341_ = lean_unsigned_to_nat(0u);
v_bs_x27_342_ = lean_array_uset(v_bs_326_, v_i_325_, v___x_341_);
v___x_343_ = ((size_t)1ULL);
v___x_344_ = lean_usize_add(v_i_325_, v___x_343_);
v___x_345_ = lean_array_uset(v_bs_x27_342_, v_i_325_, v_a_340_);
v_i_325_ = v___x_344_;
v_bs_326_ = v___x_345_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1___boxed(lean_object* v_sz_347_, lean_object* v_i_348_, lean_object* v_bs_349_){
_start:
{
size_t v_sz_boxed_350_; size_t v_i_boxed_351_; lean_object* v_res_352_; 
v_sz_boxed_350_ = lean_unbox_usize(v_sz_347_);
lean_dec(v_sz_347_);
v_i_boxed_351_ = lean_unbox_usize(v_i_348_);
lean_dec(v_i_348_);
v_res_352_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1(v_sz_boxed_350_, v_i_boxed_351_, v_bs_349_);
return v_res_352_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg(lean_object* v_l_363_, lean_object* v_parsed_364_){
_start:
{
lean_object* v___x_365_; lean_object* v___x_366_; 
v___x_365_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__0));
v___x_366_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v___x_365_);
if (lean_obj_tag(v___x_366_) == 1)
{
lean_object* v_val_367_; lean_object* v___x_369_; uint8_t v_isShared_370_; uint8_t v_isSharedCheck_519_; 
v_val_367_ = lean_ctor_get(v___x_366_, 0);
v_isSharedCheck_519_ = !lean_is_exclusive(v___x_366_);
if (v_isSharedCheck_519_ == 0)
{
v___x_369_ = v___x_366_;
v_isShared_370_ = v_isSharedCheck_519_;
goto v_resetjp_368_;
}
else
{
lean_inc(v_val_367_);
lean_dec(v___x_366_);
v___x_369_ = lean_box(0);
v_isShared_370_ = v_isSharedCheck_519_;
goto v_resetjp_368_;
}
v_resetjp_368_:
{
lean_object* v___x_371_; 
v___x_371_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v___x_365_, v_val_367_);
if (lean_obj_tag(v___x_371_) == 0)
{
lean_object* v_a_372_; lean_object* v___x_374_; uint8_t v_isShared_375_; uint8_t v_isSharedCheck_379_; 
lean_del_object(v___x_369_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v_a_372_ = lean_ctor_get(v___x_371_, 0);
v_isSharedCheck_379_ = !lean_is_exclusive(v___x_371_);
if (v_isSharedCheck_379_ == 0)
{
v___x_374_ = v___x_371_;
v_isShared_375_ = v_isSharedCheck_379_;
goto v_resetjp_373_;
}
else
{
lean_inc(v_a_372_);
lean_dec(v___x_371_);
v___x_374_ = lean_box(0);
v_isShared_375_ = v_isSharedCheck_379_;
goto v_resetjp_373_;
}
v_resetjp_373_:
{
lean_object* v___x_377_; 
if (v_isShared_375_ == 0)
{
v___x_377_ = v___x_374_;
goto v_reusejp_376_;
}
else
{
lean_object* v_reuseFailAlloc_378_; 
v_reuseFailAlloc_378_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_378_, 0, v_a_372_);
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
lean_object* v_a_380_; lean_object* v___x_381_; lean_object* v___x_382_; size_t v_sz_383_; size_t v___x_384_; lean_object* v___x_385_; 
v_a_380_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_a_380_);
lean_dec_ref_known(v___x_371_, 1);
v___x_381_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__5));
v___x_382_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_364_, v___x_381_);
v_sz_383_ = lean_array_size(v___x_382_);
v___x_384_ = ((size_t)0ULL);
v___x_385_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__0(v_sz_383_, v___x_384_, v___x_382_);
if (lean_obj_tag(v___x_385_) == 0)
{
lean_object* v_a_386_; lean_object* v___x_388_; uint8_t v_isShared_389_; uint8_t v_isSharedCheck_393_; 
lean_dec(v_a_380_);
lean_del_object(v___x_369_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v_a_386_ = lean_ctor_get(v___x_385_, 0);
v_isSharedCheck_393_ = !lean_is_exclusive(v___x_385_);
if (v_isSharedCheck_393_ == 0)
{
v___x_388_ = v___x_385_;
v_isShared_389_ = v_isSharedCheck_393_;
goto v_resetjp_387_;
}
else
{
lean_inc(v_a_386_);
lean_dec(v___x_385_);
v___x_388_ = lean_box(0);
v_isShared_389_ = v_isSharedCheck_393_;
goto v_resetjp_387_;
}
v_resetjp_387_:
{
lean_object* v___x_391_; 
if (v_isShared_389_ == 0)
{
v___x_391_ = v___x_388_;
goto v_reusejp_390_;
}
else
{
lean_object* v_reuseFailAlloc_392_; 
v_reuseFailAlloc_392_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_392_, 0, v_a_386_);
v___x_391_ = v_reuseFailAlloc_392_;
goto v_reusejp_390_;
}
v_reusejp_390_:
{
return v___x_391_;
}
}
}
else
{
lean_object* v_a_394_; lean_object* v___y_396_; lean_object* v___y_397_; lean_object* v_output_x3f_398_; lean_object* v___y_465_; lean_object* v___y_466_; lean_object* v___y_501_; lean_object* v___x_507_; lean_object* v___x_508_; 
v_a_394_ = lean_ctor_get(v___x_385_, 0);
lean_inc(v_a_394_);
lean_dec_ref_known(v___x_385_, 1);
v___x_507_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__9));
v___x_508_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v___x_507_);
if (lean_obj_tag(v___x_508_) == 0)
{
lean_object* v___x_509_; 
v___x_509_ = lean_box(0);
v___y_501_ = v___x_509_;
goto v___jp_500_;
}
else
{
lean_object* v_val_510_; lean_object* v___x_512_; uint8_t v_isShared_513_; uint8_t v_isSharedCheck_518_; 
v_val_510_ = lean_ctor_get(v___x_508_, 0);
v_isSharedCheck_518_ = !lean_is_exclusive(v___x_508_);
if (v_isSharedCheck_518_ == 0)
{
v___x_512_ = v___x_508_;
v_isShared_513_ = v_isSharedCheck_518_;
goto v_resetjp_511_;
}
else
{
lean_inc(v_val_510_);
lean_dec(v___x_508_);
v___x_512_ = lean_box(0);
v_isShared_513_ = v_isSharedCheck_518_;
goto v_resetjp_511_;
}
v_resetjp_511_:
{
lean_object* v___x_514_; lean_object* v___x_516_; 
v___x_514_ = l_String_toName(v_val_510_);
if (v_isShared_513_ == 0)
{
lean_ctor_set(v___x_512_, 0, v___x_514_);
v___x_516_ = v___x_512_;
goto v_reusejp_515_;
}
else
{
lean_object* v_reuseFailAlloc_517_; 
v_reuseFailAlloc_517_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_517_, 0, v___x_514_);
v___x_516_ = v_reuseFailAlloc_517_;
goto v_reusejp_515_;
}
v_reusejp_515_:
{
v___y_501_ = v___x_516_;
goto v___jp_500_;
}
}
}
v___jp_395_:
{
lean_object* v___x_399_; lean_object* v___x_400_; size_t v_sz_401_; lean_object* v___x_402_; 
v___x_399_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__20));
v___x_400_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_364_, v___x_399_);
v_sz_401_ = lean_array_size(v___x_400_);
v___x_402_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_optionJob_spec__1(v_sz_401_, v___x_384_, v___x_400_);
if (lean_obj_tag(v___x_402_) == 0)
{
lean_object* v_a_403_; lean_object* v___x_405_; uint8_t v_isShared_406_; uint8_t v_isSharedCheck_410_; 
lean_dec(v_output_x3f_398_);
lean_dec(v___y_397_);
lean_dec(v___y_396_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v_a_403_ = lean_ctor_get(v___x_402_, 0);
v_isSharedCheck_410_ = !lean_is_exclusive(v___x_402_);
if (v_isSharedCheck_410_ == 0)
{
v___x_405_ = v___x_402_;
v_isShared_406_ = v_isSharedCheck_410_;
goto v_resetjp_404_;
}
else
{
lean_inc(v_a_403_);
lean_dec(v___x_402_);
v___x_405_ = lean_box(0);
v_isShared_406_ = v_isSharedCheck_410_;
goto v_resetjp_404_;
}
v_resetjp_404_:
{
lean_object* v___x_408_; 
if (v_isShared_406_ == 0)
{
v___x_408_ = v___x_405_;
goto v_reusejp_407_;
}
else
{
lean_object* v_reuseFailAlloc_409_; 
v_reuseFailAlloc_409_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_409_, 0, v_a_403_);
v___x_408_ = v_reuseFailAlloc_409_;
goto v_reusejp_407_;
}
v_reusejp_407_:
{
return v___x_408_;
}
}
}
else
{
lean_object* v_a_411_; lean_object* v___x_412_; 
v_a_411_ = lean_ctor_get(v___x_402_, 0);
lean_inc(v_a_411_);
lean_dec_ref_known(v___x_402_, 1);
v___x_412_ = lp_leanfran_x2dcpp_Leanfran_Module_typeModules(v_a_411_);
if (lean_obj_tag(v___x_412_) == 0)
{
lean_object* v_a_413_; lean_object* v___x_415_; uint8_t v_isShared_416_; uint8_t v_isSharedCheck_422_; 
lean_dec(v_output_x3f_398_);
lean_dec(v___y_397_);
lean_dec(v___y_396_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v_a_413_ = lean_ctor_get(v___x_412_, 0);
v_isSharedCheck_422_ = !lean_is_exclusive(v___x_412_);
if (v_isSharedCheck_422_ == 0)
{
v___x_415_ = v___x_412_;
v_isShared_416_ = v_isSharedCheck_422_;
goto v_resetjp_414_;
}
else
{
lean_inc(v_a_413_);
lean_dec(v___x_412_);
v___x_415_ = lean_box(0);
v_isShared_416_ = v_isSharedCheck_422_;
goto v_resetjp_414_;
}
v_resetjp_414_:
{
lean_object* v___x_417_; lean_object* v___x_418_; lean_object* v___x_420_; 
v___x_417_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__0));
v___x_418_ = lean_string_append(v___x_417_, v_a_413_);
lean_dec(v_a_413_);
if (v_isShared_416_ == 0)
{
lean_ctor_set(v___x_415_, 0, v___x_418_);
v___x_420_ = v___x_415_;
goto v_reusejp_419_;
}
else
{
lean_object* v_reuseFailAlloc_421_; 
v_reuseFailAlloc_421_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_421_, 0, v___x_418_);
v___x_420_ = v_reuseFailAlloc_421_;
goto v_reusejp_419_;
}
v_reusejp_419_:
{
return v___x_420_;
}
}
}
else
{
if (lean_obj_tag(v___x_412_) == 0)
{
lean_object* v_a_423_; lean_object* v___x_425_; uint8_t v_isShared_426_; uint8_t v_isSharedCheck_430_; 
lean_dec(v_output_x3f_398_);
lean_dec(v___y_397_);
lean_dec(v___y_396_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v_a_423_ = lean_ctor_get(v___x_412_, 0);
v_isSharedCheck_430_ = !lean_is_exclusive(v___x_412_);
if (v_isSharedCheck_430_ == 0)
{
v___x_425_ = v___x_412_;
v_isShared_426_ = v_isSharedCheck_430_;
goto v_resetjp_424_;
}
else
{
lean_inc(v_a_423_);
lean_dec(v___x_412_);
v___x_425_ = lean_box(0);
v_isShared_426_ = v_isSharedCheck_430_;
goto v_resetjp_424_;
}
v_resetjp_424_:
{
lean_object* v___x_428_; 
if (v_isShared_426_ == 0)
{
lean_ctor_set_tag(v___x_425_, 0);
v___x_428_ = v___x_425_;
goto v_reusejp_427_;
}
else
{
lean_object* v_reuseFailAlloc_429_; 
v_reuseFailAlloc_429_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_429_, 0, v_a_423_);
v___x_428_ = v_reuseFailAlloc_429_;
goto v_reusejp_427_;
}
v_reusejp_427_:
{
return v___x_428_;
}
}
}
else
{
lean_object* v_a_431_; lean_object* v_parse_432_; lean_object* v_check_433_; lean_object* v___x_434_; 
v_a_431_ = lean_ctor_get(v___x_412_, 0);
lean_inc(v_a_431_);
lean_dec_ref_known(v___x_412_, 1);
v_parse_432_ = lean_ctor_get(v_l_363_, 11);
lean_inc_ref(v_parse_432_);
v_check_433_ = lean_ctor_get(v_l_363_, 12);
lean_inc_ref(v_check_433_);
lean_dec_ref(v_l_363_);
v___x_434_ = lean_apply_1(v_parse_432_, v_parsed_364_);
if (lean_obj_tag(v___x_434_) == 0)
{
lean_object* v_a_435_; lean_object* v___x_437_; uint8_t v_isShared_438_; uint8_t v_isSharedCheck_442_; 
lean_dec_ref(v_check_433_);
lean_dec(v_a_431_);
lean_dec(v_output_x3f_398_);
lean_dec(v___y_397_);
lean_dec(v___y_396_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
v_a_435_ = lean_ctor_get(v___x_434_, 0);
v_isSharedCheck_442_ = !lean_is_exclusive(v___x_434_);
if (v_isSharedCheck_442_ == 0)
{
v___x_437_ = v___x_434_;
v_isShared_438_ = v_isSharedCheck_442_;
goto v_resetjp_436_;
}
else
{
lean_inc(v_a_435_);
lean_dec(v___x_434_);
v___x_437_ = lean_box(0);
v_isShared_438_ = v_isSharedCheck_442_;
goto v_resetjp_436_;
}
v_resetjp_436_:
{
lean_object* v___x_440_; 
if (v_isShared_438_ == 0)
{
v___x_440_ = v___x_437_;
goto v_reusejp_439_;
}
else
{
lean_object* v_reuseFailAlloc_441_; 
v_reuseFailAlloc_441_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_441_, 0, v_a_435_);
v___x_440_ = v_reuseFailAlloc_441_;
goto v_reusejp_439_;
}
v_reusejp_439_:
{
return v___x_440_;
}
}
}
else
{
lean_object* v_a_443_; lean_object* v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; lean_object* v___x_447_; 
v_a_443_ = lean_ctor_get(v___x_434_, 0);
lean_inc(v_a_443_);
lean_dec_ref_known(v___x_434_, 1);
v___x_444_ = lean_box(0);
v___x_445_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v___x_445_, 0, v_a_380_);
lean_ctor_set(v___x_445_, 1, v_a_394_);
lean_ctor_set(v___x_445_, 2, v___y_396_);
lean_ctor_set(v___x_445_, 3, v_output_x3f_398_);
lean_ctor_set(v___x_445_, 4, v___y_397_);
lean_ctor_set(v___x_445_, 5, v___x_444_);
lean_ctor_set(v___x_445_, 6, v_a_431_);
v___x_446_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_446_, 0, v___x_445_);
lean_ctor_set(v___x_446_, 1, v_a_443_);
lean_inc_ref(v___x_446_);
v___x_447_ = lean_apply_1(v_check_433_, v___x_446_);
if (lean_obj_tag(v___x_447_) == 0)
{
lean_object* v_a_448_; lean_object* v___x_450_; uint8_t v_isShared_451_; uint8_t v_isSharedCheck_455_; 
lean_dec_ref_known(v___x_446_, 2);
v_a_448_ = lean_ctor_get(v___x_447_, 0);
v_isSharedCheck_455_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_455_ == 0)
{
v___x_450_ = v___x_447_;
v_isShared_451_ = v_isSharedCheck_455_;
goto v_resetjp_449_;
}
else
{
lean_inc(v_a_448_);
lean_dec(v___x_447_);
v___x_450_ = lean_box(0);
v_isShared_451_ = v_isSharedCheck_455_;
goto v_resetjp_449_;
}
v_resetjp_449_:
{
lean_object* v___x_453_; 
if (v_isShared_451_ == 0)
{
v___x_453_ = v___x_450_;
goto v_reusejp_452_;
}
else
{
lean_object* v_reuseFailAlloc_454_; 
v_reuseFailAlloc_454_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_454_, 0, v_a_448_);
v___x_453_ = v_reuseFailAlloc_454_;
goto v_reusejp_452_;
}
v_reusejp_452_:
{
return v___x_453_;
}
}
}
else
{
lean_object* v___x_457_; uint8_t v_isShared_458_; uint8_t v_isSharedCheck_462_; 
v_isSharedCheck_462_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_462_ == 0)
{
lean_object* v_unused_463_; 
v_unused_463_ = lean_ctor_get(v___x_447_, 0);
lean_dec(v_unused_463_);
v___x_457_ = v___x_447_;
v_isShared_458_ = v_isSharedCheck_462_;
goto v_resetjp_456_;
}
else
{
lean_dec(v___x_447_);
v___x_457_ = lean_box(0);
v_isShared_458_ = v_isSharedCheck_462_;
goto v_resetjp_456_;
}
v_resetjp_456_:
{
lean_object* v___x_460_; 
if (v_isShared_458_ == 0)
{
lean_ctor_set(v___x_457_, 0, v___x_446_);
v___x_460_ = v___x_457_;
goto v_reusejp_459_;
}
else
{
lean_object* v_reuseFailAlloc_461_; 
v_reuseFailAlloc_461_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_461_, 0, v___x_446_);
v___x_460_ = v_reuseFailAlloc_461_;
goto v_reusejp_459_;
}
v_reusejp_459_:
{
return v___x_460_;
}
}
}
}
}
}
}
}
v___jp_464_:
{
lean_object* v___x_467_; lean_object* v___x_468_; 
v___x_467_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__12));
v___x_468_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v___x_467_);
if (lean_obj_tag(v___x_468_) == 0)
{
lean_object* v___x_469_; lean_object* v___x_470_; 
v___x_469_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16));
v___x_470_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v___x_469_);
if (lean_obj_tag(v___x_470_) == 0)
{
lean_object* v_shape_471_; uint8_t v_outputFile_472_; 
lean_del_object(v___x_369_);
v_shape_471_ = lean_ctor_get(v_l_363_, 2);
v_outputFile_472_ = lean_ctor_get_uint8(v_shape_471_, 2);
if (v_outputFile_472_ == 0)
{
lean_object* v___x_473_; 
lean_dec(v___y_466_);
lean_dec(v___y_465_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v___x_473_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__2));
return v___x_473_;
}
else
{
lean_object* v___x_474_; 
v___x_474_ = lean_box(0);
v___y_396_ = v___y_465_;
v___y_397_ = v___y_466_;
v_output_x3f_398_ = v___x_474_;
goto v___jp_395_;
}
}
else
{
lean_object* v_val_475_; lean_object* v___x_477_; uint8_t v_isShared_478_; uint8_t v_isSharedCheck_485_; 
v_val_475_ = lean_ctor_get(v___x_470_, 0);
v_isSharedCheck_485_ = !lean_is_exclusive(v___x_470_);
if (v_isSharedCheck_485_ == 0)
{
v___x_477_ = v___x_470_;
v_isShared_478_ = v_isSharedCheck_485_;
goto v_resetjp_476_;
}
else
{
lean_inc(v_val_475_);
lean_dec(v___x_470_);
v___x_477_ = lean_box(0);
v_isShared_478_ = v_isSharedCheck_485_;
goto v_resetjp_476_;
}
v_resetjp_476_:
{
lean_object* v___x_480_; 
if (v_isShared_370_ == 0)
{
lean_ctor_set(v___x_369_, 0, v_val_475_);
v___x_480_ = v___x_369_;
goto v_reusejp_479_;
}
else
{
lean_object* v_reuseFailAlloc_484_; 
v_reuseFailAlloc_484_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_484_, 0, v_val_475_);
v___x_480_ = v_reuseFailAlloc_484_;
goto v_reusejp_479_;
}
v_reusejp_479_:
{
lean_object* v___x_482_; 
if (v_isShared_478_ == 0)
{
lean_ctor_set(v___x_477_, 0, v___x_480_);
v___x_482_ = v___x_477_;
goto v_reusejp_481_;
}
else
{
lean_object* v_reuseFailAlloc_483_; 
v_reuseFailAlloc_483_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_483_, 0, v___x_480_);
v___x_482_ = v_reuseFailAlloc_483_;
goto v_reusejp_481_;
}
v_reusejp_481_:
{
v___y_396_ = v___y_465_;
v___y_397_ = v___y_466_;
v_output_x3f_398_ = v___x_482_;
goto v___jp_395_;
}
}
}
}
}
else
{
lean_object* v_val_486_; lean_object* v___x_488_; uint8_t v_isShared_489_; uint8_t v_isSharedCheck_499_; 
v_val_486_ = lean_ctor_get(v___x_468_, 0);
v_isSharedCheck_499_ = !lean_is_exclusive(v___x_468_);
if (v_isSharedCheck_499_ == 0)
{
v___x_488_ = v___x_468_;
v_isShared_489_ = v_isSharedCheck_499_;
goto v_resetjp_487_;
}
else
{
lean_inc(v_val_486_);
lean_dec(v___x_468_);
v___x_488_ = lean_box(0);
v_isShared_489_ = v_isSharedCheck_499_;
goto v_resetjp_487_;
}
v_resetjp_487_:
{
lean_object* v___x_490_; lean_object* v___x_491_; 
v___x_490_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__16));
v___x_491_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v___x_490_);
if (lean_obj_tag(v___x_491_) == 0)
{
lean_object* v___x_493_; 
if (v_isShared_370_ == 0)
{
lean_ctor_set_tag(v___x_369_, 0);
lean_ctor_set(v___x_369_, 0, v_val_486_);
v___x_493_ = v___x_369_;
goto v_reusejp_492_;
}
else
{
lean_object* v_reuseFailAlloc_497_; 
v_reuseFailAlloc_497_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_497_, 0, v_val_486_);
v___x_493_ = v_reuseFailAlloc_497_;
goto v_reusejp_492_;
}
v_reusejp_492_:
{
lean_object* v___x_495_; 
if (v_isShared_489_ == 0)
{
lean_ctor_set(v___x_488_, 0, v___x_493_);
v___x_495_ = v___x_488_;
goto v_reusejp_494_;
}
else
{
lean_object* v_reuseFailAlloc_496_; 
v_reuseFailAlloc_496_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_496_, 0, v___x_493_);
v___x_495_ = v_reuseFailAlloc_496_;
goto v_reusejp_494_;
}
v_reusejp_494_:
{
v___y_396_ = v___y_465_;
v___y_397_ = v___y_466_;
v_output_x3f_398_ = v___x_495_;
goto v___jp_395_;
}
}
}
else
{
lean_object* v___x_498_; 
lean_dec_ref_known(v___x_491_, 1);
lean_del_object(v___x_488_);
lean_dec(v_val_486_);
lean_dec(v___y_466_);
lean_dec(v___y_465_);
lean_dec(v_a_394_);
lean_dec(v_a_380_);
lean_del_object(v___x_369_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v___x_498_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__4));
return v___x_498_;
}
}
}
}
v___jp_500_:
{
lean_object* v_pathOption_x3f_502_; 
v_pathOption_x3f_502_ = lean_ctor_get(v_l_363_, 3);
if (lean_obj_tag(v_pathOption_x3f_502_) == 0)
{
lean_object* v___x_503_; 
v___x_503_ = lean_box(0);
v___y_465_ = v___y_501_;
v___y_466_ = v___x_503_;
goto v___jp_464_;
}
else
{
lean_object* v_val_504_; lean_object* v_name_505_; lean_object* v___x_506_; 
v_val_504_ = lean_ctor_get(v_pathOption_x3f_502_, 0);
v_name_505_ = lean_ctor_get(v_val_504_, 0);
v___x_506_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_364_, v_name_505_);
v___y_465_ = v___y_501_;
v___y_466_ = v___x_506_;
goto v___jp_464_;
}
}
}
}
}
}
else
{
lean_object* v___x_520_; 
lean_dec(v___x_366_);
lean_dec_ref(v_parsed_364_);
lean_dec_ref(v_l_363_);
v___x_520_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg___closed__6));
return v___x_520_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionJob(lean_object* v_00_u03b1_521_, lean_object* v_l_522_, lean_object* v_parsed_523_){
_start:
{
lean_object* v___x_524_; 
v___x_524_ = lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg(v_l_522_, v_parsed_523_);
return v___x_524_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0(lean_object* v_parsed_528_, lean_object* v_as_529_, size_t v_sz_530_, size_t v_i_531_, lean_object* v_b_532_){
_start:
{
uint8_t v___x_533_; 
v___x_533_ = lean_usize_dec_lt(v_i_531_, v_sz_530_);
if (v___x_533_ == 0)
{
lean_inc_ref(v_b_532_);
return v_b_532_;
}
else
{
lean_object* v_a_534_; lean_object* v_name_535_; lean_object* v___x_536_; uint8_t v___x_537_; 
v_a_534_ = lean_array_uget_borrowed(v_as_529_, v_i_531_);
v_name_535_ = lean_ctor_get(v_a_534_, 0);
v___x_536_ = lean_box(0);
v___x_537_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(v_parsed_528_, v_name_535_);
if (v___x_537_ == 0)
{
lean_object* v___x_538_; size_t v___x_539_; size_t v___x_540_; 
v___x_538_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___closed__0));
v___x_539_ = ((size_t)1ULL);
v___x_540_ = lean_usize_add(v_i_531_, v___x_539_);
v_i_531_ = v___x_540_;
v_b_532_ = v___x_538_;
goto _start;
}
else
{
lean_object* v___x_542_; lean_object* v___x_543_; lean_object* v___x_544_; 
lean_inc_ref(v_name_535_);
v___x_542_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_542_, 0, v_name_535_);
v___x_543_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_543_, 0, v___x_542_);
v___x_544_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_544_, 0, v___x_543_);
lean_ctor_set(v___x_544_, 1, v___x_536_);
return v___x_544_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___boxed(lean_object* v_parsed_545_, lean_object* v_as_546_, lean_object* v_sz_547_, lean_object* v_i_548_, lean_object* v_b_549_){
_start:
{
size_t v_sz_boxed_550_; size_t v_i_boxed_551_; lean_object* v_res_552_; 
v_sz_boxed_550_ = lean_unbox_usize(v_sz_547_);
lean_dec(v_sz_547_);
v_i_boxed_551_ = lean_unbox_usize(v_i_548_);
lean_dec(v_i_548_);
v_res_552_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0(v_parsed_545_, v_as_546_, v_sz_boxed_550_, v_i_boxed_551_, v_b_549_);
lean_dec_ref(v_b_549_);
lean_dec_ref(v_as_546_);
lean_dec_ref(v_parsed_545_);
return v_res_552_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg(lean_object* v_l_553_, lean_object* v_parsed_554_){
_start:
{
lean_object* v___x_555_; lean_object* v___x_556_; lean_object* v___x_557_; size_t v_sz_558_; size_t v___x_559_; lean_object* v___x_560_; lean_object* v_fst_561_; 
v___x_555_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg(v_l_553_);
v___x_556_ = lean_box(0);
v___x_557_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0___closed__0));
v_sz_558_ = lean_array_size(v___x_555_);
v___x_559_ = ((size_t)0ULL);
v___x_560_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_batchConflict_x3f_spec__0(v_parsed_554_, v___x_555_, v_sz_558_, v___x_559_, v___x_557_);
lean_dec_ref(v___x_555_);
v_fst_561_ = lean_ctor_get(v___x_560_, 0);
lean_inc(v_fst_561_);
lean_dec_ref(v___x_560_);
if (lean_obj_tag(v_fst_561_) == 0)
{
return v___x_556_;
}
else
{
lean_object* v_val_562_; 
v_val_562_ = lean_ctor_get(v_fst_561_, 0);
lean_inc(v_val_562_);
lean_dec_ref_known(v_fst_561_, 1);
return v_val_562_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg___boxed(lean_object* v_l_563_, lean_object* v_parsed_564_){
_start:
{
lean_object* v_res_565_; 
v_res_565_ = lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg(v_l_563_, v_parsed_564_);
lean_dec_ref(v_parsed_564_);
return v_res_565_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f(lean_object* v_00_u03b1_566_, lean_object* v_l_567_, lean_object* v_parsed_568_){
_start:
{
lean_object* v___x_569_; 
v___x_569_ = lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg(v_l_567_, v_parsed_568_);
return v___x_569_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___boxed(lean_object* v_00_u03b1_570_, lean_object* v_l_571_, lean_object* v_parsed_572_){
_start:
{
lean_object* v_res_573_; 
v_res_573_ = lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f(v_00_u03b1_570_, v_l_571_, v_parsed_572_);
lean_dec_ref(v_parsed_572_);
return v_res_573_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1(void){
_start:
{
uint32_t v___x_575_; lean_object* v___x_576_; 
v___x_575_ = 252;
v___x_576_ = lean_box_uint32(v___x_575_);
return v___x_576_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2(void){
_start:
{
uint32_t v___x_577_; lean_object* v___x_578_; 
v___x_577_ = 254;
v___x_578_ = lean_box_uint32(v___x_577_);
return v___x_578_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg(lean_object* v_l_579_, lean_object* v_parsed_580_, lean_object* v_file_581_){
_start:
{
lean_object* v___x_583_; 
v___x_583_ = l_IO_FS_readFile(v_file_581_);
if (lean_obj_tag(v___x_583_) == 0)
{
lean_object* v_a_584_; lean_object* v___x_586_; uint8_t v_isShared_587_; uint8_t v_isSharedCheck_624_; 
v_a_584_ = lean_ctor_get(v___x_583_, 0);
v_isSharedCheck_624_ = !lean_is_exclusive(v___x_583_);
if (v_isSharedCheck_624_ == 0)
{
v___x_586_ = v___x_583_;
v_isShared_587_ = v_isSharedCheck_624_;
goto v_resetjp_585_;
}
else
{
lean_inc(v_a_584_);
lean_dec(v___x_583_);
v___x_586_ = lean_box(0);
v_isShared_587_ = v_isSharedCheck_624_;
goto v_resetjp_585_;
}
v_resetjp_585_:
{
lean_object* v_a_589_; lean_object* v___x_599_; 
v___x_599_ = l_Lean_Json_parse(v_a_584_);
if (lean_obj_tag(v___x_599_) == 0)
{
lean_object* v_a_600_; 
lean_dec_ref(v_parsed_580_);
lean_dec_ref(v_l_579_);
v_a_600_ = lean_ctor_get(v___x_599_, 0);
lean_inc(v_a_600_);
lean_dec_ref_known(v___x_599_, 1);
v_a_589_ = v_a_600_;
goto v___jp_588_;
}
else
{
lean_object* v_a_601_; lean_object* v___x_603_; uint8_t v_isShared_604_; uint8_t v_isSharedCheck_623_; 
v_a_601_ = lean_ctor_get(v___x_599_, 0);
v_isSharedCheck_623_ = !lean_is_exclusive(v___x_599_);
if (v_isSharedCheck_623_ == 0)
{
v___x_603_ = v___x_599_;
v_isShared_604_ = v_isSharedCheck_623_;
goto v_resetjp_602_;
}
else
{
lean_inc(v_a_601_);
lean_dec(v___x_599_);
v___x_603_ = lean_box(0);
v_isShared_604_ = v_isSharedCheck_623_;
goto v_resetjp_602_;
}
v_resetjp_602_:
{
lean_object* v_shape_605_; lean_object* v_keys_606_; lean_object* v_read_607_; lean_object* v_check_608_; lean_object* v___x_609_; lean_object* v___x_610_; 
v_shape_605_ = lean_ctor_get(v_l_579_, 2);
lean_inc_ref(v_shape_605_);
v_keys_606_ = lean_ctor_get(v_l_579_, 9);
lean_inc_ref(v_keys_606_);
v_read_607_ = lean_ctor_get(v_l_579_, 10);
lean_inc_ref(v_read_607_);
v_check_608_ = lean_ctor_get(v_l_579_, 12);
lean_inc_ref(v_check_608_);
lean_dec_ref(v_l_579_);
v___x_609_ = lean_apply_1(v_read_607_, v_parsed_580_);
v___x_610_ = lp_leanfran_x2dcpp_Leanfran_Module_readJobs___redArg(v_shape_605_, v_keys_606_, v___x_609_, v_check_608_, v_a_601_);
lean_dec_ref(v_keys_606_);
lean_dec_ref(v_shape_605_);
if (lean_obj_tag(v___x_610_) == 0)
{
lean_object* v_a_611_; 
lean_del_object(v___x_603_);
v_a_611_ = lean_ctor_get(v___x_610_, 0);
lean_inc(v_a_611_);
lean_dec_ref_known(v___x_610_, 1);
v_a_589_ = v_a_611_;
goto v___jp_588_;
}
else
{
lean_object* v_a_612_; lean_object* v___x_614_; uint8_t v_isShared_615_; uint8_t v_isSharedCheck_622_; 
lean_del_object(v___x_586_);
lean_dec_ref(v_file_581_);
v_a_612_ = lean_ctor_get(v___x_610_, 0);
v_isSharedCheck_622_ = !lean_is_exclusive(v___x_610_);
if (v_isSharedCheck_622_ == 0)
{
v___x_614_ = v___x_610_;
v_isShared_615_ = v_isSharedCheck_622_;
goto v_resetjp_613_;
}
else
{
lean_inc(v_a_612_);
lean_dec(v___x_610_);
v___x_614_ = lean_box(0);
v_isShared_615_ = v_isSharedCheck_622_;
goto v_resetjp_613_;
}
v_resetjp_613_:
{
lean_object* v___x_617_; 
if (v_isShared_615_ == 0)
{
v___x_617_ = v___x_614_;
goto v_reusejp_616_;
}
else
{
lean_object* v_reuseFailAlloc_621_; 
v_reuseFailAlloc_621_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_621_, 0, v_a_612_);
v___x_617_ = v_reuseFailAlloc_621_;
goto v_reusejp_616_;
}
v_reusejp_616_:
{
lean_object* v___x_619_; 
if (v_isShared_604_ == 0)
{
lean_ctor_set_tag(v___x_603_, 0);
lean_ctor_set(v___x_603_, 0, v___x_617_);
v___x_619_ = v___x_603_;
goto v_reusejp_618_;
}
else
{
lean_object* v_reuseFailAlloc_620_; 
v_reuseFailAlloc_620_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_620_, 0, v___x_617_);
v___x_619_ = v_reuseFailAlloc_620_;
goto v_reusejp_618_;
}
v_reusejp_618_:
{
return v___x_619_;
}
}
}
}
}
}
v___jp_588_:
{
lean_object* v___x_590_; lean_object* v___x_591_; lean_object* v___x_592_; lean_object* v___x_593_; lean_object* v___x_594_; lean_object* v___x_595_; lean_object* v___x_597_; 
v___x_590_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___closed__0));
v___x_591_ = lean_string_append(v_file_581_, v___x_590_);
v___x_592_ = lean_string_append(v___x_591_, v_a_589_);
lean_dec_ref(v_a_589_);
v___x_593_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1;
v___x_594_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_594_, 0, v___x_593_);
lean_ctor_set(v___x_594_, 1, v___x_592_);
v___x_595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_595_, 0, v___x_594_);
if (v_isShared_587_ == 0)
{
lean_ctor_set(v___x_586_, 0, v___x_595_);
v___x_597_ = v___x_586_;
goto v_reusejp_596_;
}
else
{
lean_object* v_reuseFailAlloc_598_; 
v_reuseFailAlloc_598_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_598_, 0, v___x_595_);
v___x_597_ = v_reuseFailAlloc_598_;
goto v_reusejp_596_;
}
v_reusejp_596_:
{
return v___x_597_;
}
}
}
}
else
{
lean_object* v_a_625_; lean_object* v___x_627_; uint8_t v_isShared_628_; uint8_t v_isSharedCheck_636_; 
lean_dec_ref(v_parsed_580_);
lean_dec_ref(v_l_579_);
v_a_625_ = lean_ctor_get(v___x_583_, 0);
v_isSharedCheck_636_ = !lean_is_exclusive(v___x_583_);
if (v_isSharedCheck_636_ == 0)
{
v___x_627_ = v___x_583_;
v_isShared_628_ = v_isSharedCheck_636_;
goto v_resetjp_626_;
}
else
{
lean_inc(v_a_625_);
lean_dec(v___x_583_);
v___x_627_ = lean_box(0);
v_isShared_628_ = v_isSharedCheck_636_;
goto v_resetjp_626_;
}
v_resetjp_626_:
{
lean_object* v___x_629_; lean_object* v___x_630_; lean_object* v___x_631_; lean_object* v___x_632_; lean_object* v___x_634_; 
v___x_629_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(v_file_581_, v_a_625_);
v___x_630_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2;
v___x_631_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_631_, 0, v___x_630_);
lean_ctor_set(v___x_631_, 1, v___x_629_);
v___x_632_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_632_, 0, v___x_631_);
if (v_isShared_628_ == 0)
{
lean_ctor_set_tag(v___x_627_, 0);
lean_ctor_set(v___x_627_, 0, v___x_632_);
v___x_634_ = v___x_627_;
goto v_reusejp_633_;
}
else
{
lean_object* v_reuseFailAlloc_635_; 
v_reuseFailAlloc_635_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_635_, 0, v___x_632_);
v___x_634_ = v_reuseFailAlloc_635_;
goto v_reusejp_633_;
}
v_reusejp_633_:
{
return v___x_634_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed(lean_object* v_l_637_, lean_object* v_parsed_638_, lean_object* v_file_639_, lean_object* v_a_640_){
_start:
{
lean_object* v_res_641_; 
v_res_641_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg(v_l_637_, v_parsed_638_, v_file_639_);
return v_res_641_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs(lean_object* v_00_u03b1_642_, lean_object* v_l_643_, lean_object* v_parsed_644_, lean_object* v_file_645_){
_start:
{
lean_object* v___x_647_; 
v___x_647_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg(v_l_643_, v_parsed_644_, v_file_645_);
return v___x_647_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___boxed(lean_object* v_00_u03b1_648_, lean_object* v_l_649_, lean_object* v_parsed_650_, lean_object* v_file_651_, lean_object* v_a_652_){
_start:
{
lean_object* v_res_653_; 
v_res_653_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs(v_00_u03b1_648_, v_l_649_, v_parsed_650_, v_file_651_);
return v_res_653_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5(void){
_start:
{
lean_object* v___x_665_; lean_object* v___x_666_; lean_object* v___x_667_; 
v___x_665_ = lean_unsigned_to_nat(32u);
v___x_666_ = lean_mk_empty_array_with_capacity(v___x_665_);
v___x_667_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_667_, 0, v___x_666_);
return v___x_667_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6(void){
_start:
{
size_t v___x_668_; lean_object* v___x_669_; lean_object* v___x_670_; lean_object* v___x_671_; lean_object* v___x_672_; lean_object* v___x_673_; 
v___x_668_ = ((size_t)5ULL);
v___x_669_ = lean_unsigned_to_nat(0u);
v___x_670_ = lean_unsigned_to_nat(32u);
v___x_671_ = lean_mk_empty_array_with_capacity(v___x_670_);
v___x_672_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__5);
v___x_673_ = lean_alloc_ctor(0, 4, sizeof(size_t)*1);
lean_ctor_set(v___x_673_, 0, v___x_672_);
lean_ctor_set(v___x_673_, 1, v___x_671_);
lean_ctor_set(v___x_673_, 2, v___x_669_);
lean_ctor_set(v___x_673_, 3, v___x_669_);
lean_ctor_set_usize(v___x_673_, 4, v___x_668_);
return v___x_673_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7(void){
_start:
{
lean_object* v___x_674_; uint64_t v___x_675_; lean_object* v___x_676_; 
v___x_674_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6);
v___x_675_ = 0ULL;
v___x_676_ = lean_alloc_ctor(0, 1, 8);
lean_ctor_set(v___x_676_, 0, v___x_674_);
lean_ctor_set_uint64(v___x_676_, sizeof(void*)*1, v___x_675_);
return v___x_676_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8(void){
_start:
{
lean_object* v___x_677_; 
v___x_677_ = l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
return v___x_677_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9(void){
_start:
{
lean_object* v___x_678_; lean_object* v___x_679_; 
v___x_678_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__8);
v___x_679_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_679_, 0, v___x_678_);
return v___x_679_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10(void){
_start:
{
lean_object* v___x_680_; lean_object* v___x_681_; 
v___x_680_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9);
v___x_681_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_681_, 0, v___x_680_);
lean_ctor_set(v___x_681_, 1, v___x_680_);
return v___x_681_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11(void){
_start:
{
lean_object* v___x_682_; lean_object* v___x_683_; lean_object* v___x_684_; 
v___x_682_ = lean_box(1);
v___x_683_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6);
v___x_684_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_684_, 0, v___x_683_);
lean_ctor_set(v___x_684_, 1, v___x_683_);
lean_ctor_set(v___x_684_, 2, v___x_682_);
return v___x_684_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12(void){
_start:
{
lean_object* v___x_685_; lean_object* v___x_686_; uint8_t v___x_687_; lean_object* v___x_688_; 
v___x_685_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__6);
v___x_686_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__9);
v___x_687_ = 1;
v___x_688_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_688_, 0, v___x_686_);
lean_ctor_set(v___x_688_, 1, v___x_686_);
lean_ctor_set(v___x_688_, 2, v___x_685_);
lean_ctor_set_uint8(v___x_688_, sizeof(void*)*3, v___x_687_);
return v___x_688_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14(void){
_start:
{
lean_object* v___x_691_; lean_object* v___x_692_; uint8_t v___x_693_; 
v___x_691_ = l_Lean_diagnostics;
v___x_692_ = l_Lean_Options_empty;
v___x_693_ = l_Lean_Option_get___at___00Lean_useDiagnosticMsg_spec__0(v___x_692_, v___x_691_);
return v___x_693_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15(void){
_start:
{
lean_object* v___x_694_; lean_object* v___x_695_; lean_object* v___x_696_; 
v___x_694_ = l_Lean_maxRecDepth;
v___x_695_ = l_Lean_Options_empty;
v___x_696_ = l_Lean_Option_get___at___00Lean_Core_getMaxHeartbeats_spec__0(v___x_695_, v___x_694_);
return v___x_696_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg(lean_object* v_env_700_, lean_object* v_emit_701_, lean_object* v_job_702_){
_start:
{
lean_object* v_a_705_; lean_object* v_a_713_; lean_object* v___x_715_; lean_object* v___x_716_; lean_object* v___x_717_; lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_721_; lean_object* v___x_722_; lean_object* v___x_723_; uint8_t v___x_724_; lean_object* v___x_725_; lean_object* v___x_726_; lean_object* v___x_727_; lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; uint8_t v___x_731_; lean_object* v___x_732_; lean_object* v___x_733_; lean_object* v___x_734_; lean_object* v___x_735_; lean_object* v___x_736_; lean_object* v___x_737_; lean_object* v___x_738_; uint8_t v___x_739_; lean_object* v___y_741_; lean_object* v___x_770_; uint8_t v___y_772_; lean_object* v_env_792_; uint8_t v___x_793_; 
v___x_715_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__0));
v___x_716_ = l_Lean_instInhabitedFileMap_default;
v___x_717_ = l_Lean_Options_empty;
v___x_718_ = lean_box(0);
v___x_719_ = lean_box(0);
v___x_720_ = lean_unsigned_to_nat(0u);
v___x_721_ = lean_unsigned_to_nat(1u);
v___x_722_ = lean_box(0);
v___x_723_ = lean_box(0);
v___x_724_ = 0;
v___x_725_ = lean_unsigned_to_nat(2u);
v___x_726_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__3));
v___x_727_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__4));
v___x_728_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__7);
v___x_729_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__10);
v___x_730_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__11);
v___x_731_ = 1;
v___x_732_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__12);
v___x_733_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__13));
v___x_734_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_734_, 0, v_env_700_);
lean_ctor_set(v___x_734_, 1, v___x_725_);
lean_ctor_set(v___x_734_, 2, v___x_726_);
lean_ctor_set(v___x_734_, 3, v___x_727_);
lean_ctor_set(v___x_734_, 4, v___x_728_);
lean_ctor_set(v___x_734_, 5, v___x_729_);
lean_ctor_set(v___x_734_, 6, v___x_730_);
lean_ctor_set(v___x_734_, 7, v___x_732_);
lean_ctor_set(v___x_734_, 8, v___x_733_);
v___x_735_ = lean_io_get_num_heartbeats();
v___x_736_ = lean_st_mk_ref(v___x_734_);
v___x_737_ = l_Lean_inheritedTraceOptions;
v___x_738_ = lean_st_ref_get(v___x_737_);
v___x_739_ = lean_uint8_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__14);
v___x_770_ = lean_st_ref_get(v___x_736_);
v_env_792_ = lean_ctor_get(v___x_770_, 0);
lean_inc_ref(v_env_792_);
lean_dec(v___x_770_);
v___x_793_ = l_Lean_Kernel_isDiagnosticsEnabled(v_env_792_);
lean_dec_ref(v_env_792_);
if (v___x_739_ == 0)
{
if (v___x_793_ == 0)
{
lean_inc(v___x_736_);
v___y_741_ = v___x_736_;
goto v___jp_740_;
}
else
{
v___y_772_ = v___x_739_;
goto v___jp_771_;
}
}
else
{
v___y_772_ = v___x_793_;
goto v___jp_771_;
}
v___jp_704_:
{
lean_object* v_toCommon_706_; lean_object* v_module_707_; uint32_t v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; 
v_toCommon_706_ = lean_ctor_get(v_job_702_, 0);
lean_inc_ref(v_toCommon_706_);
lean_dec_ref(v_job_702_);
v_module_707_ = lean_ctor_get(v_toCommon_706_, 0);
lean_inc(v_module_707_);
lean_dec_ref(v_toCommon_706_);
v___x_708_ = 255;
v___x_709_ = lean_io_error_to_string(v_a_705_);
v___x_710_ = lp_leanfran_x2dcpp_Leanfran_Module_Summary_failure(v_module_707_, v___x_708_, v___x_709_);
v___x_711_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_711_, 0, v___x_710_);
return v___x_711_;
}
v___jp_712_:
{
lean_object* v___x_714_; 
v___x_714_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_714_, 0, v_a_713_);
v_a_705_ = v___x_714_;
goto v___jp_704_;
}
v___jp_740_:
{
lean_object* v___x_742_; lean_object* v___x_743_; lean_object* v___x_744_; lean_object* v___x_745_; 
v___x_742_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15, &lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__15);
v___x_743_ = lean_alloc_ctor(0, 12, 0);
lean_ctor_set(v___x_743_, 0, v___x_715_);
lean_ctor_set(v___x_743_, 1, v___x_716_);
lean_ctor_set(v___x_743_, 2, v___x_717_);
lean_ctor_set(v___x_743_, 3, v___x_742_);
lean_ctor_set(v___x_743_, 4, v___x_718_);
lean_ctor_set(v___x_743_, 5, v___x_719_);
lean_ctor_set(v___x_743_, 6, v___x_735_);
lean_ctor_set(v___x_743_, 7, v___x_720_);
lean_ctor_set(v___x_743_, 8, v___x_718_);
lean_ctor_set(v___x_743_, 9, v___x_721_);
lean_ctor_set(v___x_743_, 10, v___x_722_);
lean_ctor_set(v___x_743_, 11, v___x_738_);
v___x_744_ = lean_alloc_ctor(0, 3, 2);
lean_ctor_set(v___x_744_, 0, v___x_743_);
lean_ctor_set(v___x_744_, 1, v___x_720_);
lean_ctor_set(v___x_744_, 2, v___x_723_);
lean_ctor_set_uint8(v___x_744_, sizeof(void*)*3, v___x_739_);
lean_ctor_set_uint8(v___x_744_, sizeof(void*)*3 + 1, v___x_724_);
lean_inc_ref(v_job_702_);
v___x_745_ = lean_apply_4(v_emit_701_, v_job_702_, v___x_744_, v___y_741_, lean_box(0));
if (lean_obj_tag(v___x_745_) == 0)
{
lean_object* v_a_746_; lean_object* v___x_748_; uint8_t v_isShared_749_; uint8_t v_isSharedCheck_754_; 
lean_dec_ref(v_job_702_);
v_a_746_ = lean_ctor_get(v___x_745_, 0);
v_isSharedCheck_754_ = !lean_is_exclusive(v___x_745_);
if (v_isSharedCheck_754_ == 0)
{
v___x_748_ = v___x_745_;
v_isShared_749_ = v_isSharedCheck_754_;
goto v_resetjp_747_;
}
else
{
lean_inc(v_a_746_);
lean_dec(v___x_745_);
v___x_748_ = lean_box(0);
v_isShared_749_ = v_isSharedCheck_754_;
goto v_resetjp_747_;
}
v_resetjp_747_:
{
lean_object* v___x_750_; lean_object* v___x_752_; 
v___x_750_ = lean_st_ref_get(v___x_736_);
lean_dec(v___x_736_);
lean_dec(v___x_750_);
if (v_isShared_749_ == 0)
{
v___x_752_ = v___x_748_;
goto v_reusejp_751_;
}
else
{
lean_object* v_reuseFailAlloc_753_; 
v_reuseFailAlloc_753_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_753_, 0, v_a_746_);
v___x_752_ = v_reuseFailAlloc_753_;
goto v_reusejp_751_;
}
v_reusejp_751_:
{
return v___x_752_;
}
}
}
else
{
lean_object* v_a_755_; 
lean_dec(v___x_736_);
v_a_755_ = lean_ctor_get(v___x_745_, 0);
lean_inc(v_a_755_);
lean_dec_ref_known(v___x_745_, 1);
if (lean_obj_tag(v_a_755_) == 0)
{
lean_object* v_msg_756_; lean_object* v___x_757_; lean_object* v___x_758_; 
v_msg_756_ = lean_ctor_get(v_a_755_, 1);
lean_inc_ref(v_msg_756_);
lean_dec_ref_known(v_a_755_, 2);
v___x_757_ = l_Lean_MessageData_toString(v_msg_756_);
v___x_758_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_758_, 0, v___x_757_);
v_a_705_ = v___x_758_;
goto v___jp_704_;
}
else
{
lean_object* v_id_759_; lean_object* v___x_760_; 
v_id_759_ = lean_ctor_get(v_a_755_, 0);
lean_inc(v_id_759_);
lean_dec_ref_known(v_a_755_, 2);
v___x_760_ = l_Lean_InternalExceptionId_getName(v_id_759_);
if (lean_obj_tag(v___x_760_) == 0)
{
lean_object* v_a_761_; lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_764_; 
lean_dec(v_id_759_);
v_a_761_ = lean_ctor_get(v___x_760_, 0);
lean_inc(v_a_761_);
lean_dec_ref_known(v___x_760_, 1);
v___x_762_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__16));
v___x_763_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_a_761_, v___x_731_);
v___x_764_ = lean_string_append(v___x_762_, v___x_763_);
lean_dec_ref(v___x_763_);
v_a_713_ = v___x_764_;
goto v___jp_712_;
}
else
{
lean_object* v___x_765_; lean_object* v___x_766_; lean_object* v___x_767_; lean_object* v___x_768_; lean_object* v___x_769_; 
lean_dec_ref_known(v___x_760_, 1);
v___x_765_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__17));
v___x_766_ = l_Nat_reprFast(v_id_759_);
v___x_767_ = lean_string_append(v___x_765_, v___x_766_);
lean_dec_ref(v___x_766_);
v___x_768_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___closed__18));
v___x_769_ = lean_string_append(v___x_767_, v___x_768_);
v_a_713_ = v___x_769_;
goto v___jp_712_;
}
}
}
}
v___jp_771_:
{
if (v___y_772_ == 0)
{
lean_object* v___x_773_; lean_object* v_env_774_; lean_object* v_nextMacroScope_775_; lean_object* v_ngen_776_; lean_object* v_auxDeclNGen_777_; lean_object* v_traceState_778_; lean_object* v_messages_779_; lean_object* v_infoState_780_; lean_object* v_snapshotTasks_781_; lean_object* v___x_783_; uint8_t v_isShared_784_; uint8_t v_isSharedCheck_790_; 
v___x_773_ = lean_st_ref_take(v___x_736_);
v_env_774_ = lean_ctor_get(v___x_773_, 0);
v_nextMacroScope_775_ = lean_ctor_get(v___x_773_, 1);
v_ngen_776_ = lean_ctor_get(v___x_773_, 2);
v_auxDeclNGen_777_ = lean_ctor_get(v___x_773_, 3);
v_traceState_778_ = lean_ctor_get(v___x_773_, 4);
v_messages_779_ = lean_ctor_get(v___x_773_, 6);
v_infoState_780_ = lean_ctor_get(v___x_773_, 7);
v_snapshotTasks_781_ = lean_ctor_get(v___x_773_, 8);
v_isSharedCheck_790_ = !lean_is_exclusive(v___x_773_);
if (v_isSharedCheck_790_ == 0)
{
lean_object* v_unused_791_; 
v_unused_791_ = lean_ctor_get(v___x_773_, 5);
lean_dec(v_unused_791_);
v___x_783_ = v___x_773_;
v_isShared_784_ = v_isSharedCheck_790_;
goto v_resetjp_782_;
}
else
{
lean_inc(v_snapshotTasks_781_);
lean_inc(v_infoState_780_);
lean_inc(v_messages_779_);
lean_inc(v_traceState_778_);
lean_inc(v_auxDeclNGen_777_);
lean_inc(v_ngen_776_);
lean_inc(v_nextMacroScope_775_);
lean_inc(v_env_774_);
lean_dec(v___x_773_);
v___x_783_ = lean_box(0);
v_isShared_784_ = v_isSharedCheck_790_;
goto v_resetjp_782_;
}
v_resetjp_782_:
{
lean_object* v___x_785_; lean_object* v___x_787_; 
v___x_785_ = l_Lean_Kernel_enableDiag(v_env_774_, v___x_739_);
if (v_isShared_784_ == 0)
{
lean_ctor_set(v___x_783_, 5, v___x_729_);
lean_ctor_set(v___x_783_, 0, v___x_785_);
v___x_787_ = v___x_783_;
goto v_reusejp_786_;
}
else
{
lean_object* v_reuseFailAlloc_789_; 
v_reuseFailAlloc_789_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_789_, 0, v___x_785_);
lean_ctor_set(v_reuseFailAlloc_789_, 1, v_nextMacroScope_775_);
lean_ctor_set(v_reuseFailAlloc_789_, 2, v_ngen_776_);
lean_ctor_set(v_reuseFailAlloc_789_, 3, v_auxDeclNGen_777_);
lean_ctor_set(v_reuseFailAlloc_789_, 4, v_traceState_778_);
lean_ctor_set(v_reuseFailAlloc_789_, 5, v___x_729_);
lean_ctor_set(v_reuseFailAlloc_789_, 6, v_messages_779_);
lean_ctor_set(v_reuseFailAlloc_789_, 7, v_infoState_780_);
lean_ctor_set(v_reuseFailAlloc_789_, 8, v_snapshotTasks_781_);
v___x_787_ = v_reuseFailAlloc_789_;
goto v_reusejp_786_;
}
v_reusejp_786_:
{
lean_object* v___x_788_; 
v___x_788_ = lean_st_ref_put(v___x_736_, v___x_787_);
lean_inc(v___x_736_);
v___y_741_ = v___x_736_;
goto v___jp_740_;
}
}
}
else
{
lean_inc(v___x_736_);
v___y_741_ = v___x_736_;
goto v___jp_740_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg___boxed(lean_object* v_env_794_, lean_object* v_emit_795_, lean_object* v_job_796_, lean_object* v_a_797_){
_start:
{
lean_object* v_res_798_; 
v_res_798_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg(v_env_794_, v_emit_795_, v_job_796_);
return v_res_798_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob(lean_object* v_00_u03b1_799_, lean_object* v_env_800_, lean_object* v_emit_801_, lean_object* v_job_802_){
_start:
{
lean_object* v___x_804_; 
v___x_804_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg(v_env_800_, v_emit_801_, v_job_802_);
return v___x_804_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___boxed(lean_object* v_00_u03b1_805_, lean_object* v_env_806_, lean_object* v_emit_807_, lean_object* v_job_808_, lean_object* v_a_809_){
_start:
{
lean_object* v_res_810_; 
v_res_810_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob(v_00_u03b1_805_, v_env_806_, v_emit_807_, v_job_808_);
return v_res_810_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0(lean_object* v_a_811_, lean_object* v_module_812_){
_start:
{
lean_object* v___x_813_; 
v___x_813_ = l_Lean_Environment_getModuleIdx_x3f(v_a_811_, v_module_812_);
return v___x_813_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0___boxed(lean_object* v_a_814_, lean_object* v_module_815_){
_start:
{
lean_object* v_res_816_; 
v_res_816_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0(v_a_814_, v_module_815_);
lean_dec(v_module_815_);
lean_dec_ref(v_a_814_);
return v_res_816_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg(size_t v_sz_817_, size_t v_i_818_, lean_object* v_bs_819_){
_start:
{
uint8_t v___x_820_; 
v___x_820_ = lean_usize_dec_lt(v_i_818_, v_sz_817_);
if (v___x_820_ == 0)
{
return v_bs_819_;
}
else
{
lean_object* v_v_821_; lean_object* v_toCommon_822_; lean_object* v_module_823_; lean_object* v___x_824_; lean_object* v_bs_x27_825_; size_t v___x_826_; size_t v___x_827_; lean_object* v___x_828_; 
v_v_821_ = lean_array_uget_borrowed(v_bs_819_, v_i_818_);
v_toCommon_822_ = lean_ctor_get(v_v_821_, 0);
v_module_823_ = lean_ctor_get(v_toCommon_822_, 0);
lean_inc(v_module_823_);
v___x_824_ = lean_unsigned_to_nat(0u);
v_bs_x27_825_ = lean_array_uset(v_bs_819_, v_i_818_, v___x_824_);
v___x_826_ = ((size_t)1ULL);
v___x_827_ = lean_usize_add(v_i_818_, v___x_826_);
v___x_828_ = lean_array_uset(v_bs_x27_825_, v_i_818_, v_module_823_);
v_i_818_ = v___x_827_;
v_bs_819_ = v___x_828_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg___boxed(lean_object* v_sz_830_, lean_object* v_i_831_, lean_object* v_bs_832_){
_start:
{
size_t v_sz_boxed_833_; size_t v_i_boxed_834_; lean_object* v_res_835_; 
v_sz_boxed_833_ = lean_unbox_usize(v_sz_830_);
lean_dec(v_sz_830_);
v_i_boxed_834_ = lean_unbox_usize(v_i_831_);
lean_dec(v_i_831_);
v_res_835_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg(v_sz_boxed_833_, v_i_boxed_834_, v_bs_832_);
return v_res_835_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(size_t v_sz_836_, size_t v_i_837_, lean_object* v_bs_838_){
_start:
{
uint8_t v___x_839_; 
v___x_839_ = lean_usize_dec_lt(v_i_837_, v_sz_836_);
if (v___x_839_ == 0)
{
return v_bs_838_;
}
else
{
lean_object* v_v_840_; lean_object* v___x_841_; lean_object* v_bs_x27_842_; size_t v___x_843_; size_t v___x_844_; lean_object* v___x_845_; 
v_v_840_ = lean_array_uget(v_bs_838_, v_i_837_);
v___x_841_ = lean_unsigned_to_nat(0u);
v_bs_x27_842_ = lean_array_uset(v_bs_838_, v_i_837_, v___x_841_);
v___x_843_ = ((size_t)1ULL);
v___x_844_ = lean_usize_add(v_i_837_, v___x_843_);
v___x_845_ = lean_array_uset(v_bs_x27_842_, v_i_837_, v_v_840_);
v_i_837_ = v___x_844_;
v_bs_838_ = v___x_845_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1___boxed(lean_object* v_sz_847_, lean_object* v_i_848_, lean_object* v_bs_849_){
_start:
{
size_t v_sz_boxed_850_; size_t v_i_boxed_851_; lean_object* v_res_852_; 
v_sz_boxed_850_ = lean_unbox_usize(v_sz_847_);
lean_dec(v_sz_847_);
v_i_boxed_851_ = lean_unbox_usize(v_i_848_);
lean_dec(v_i_848_);
v_res_852_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(v_sz_boxed_850_, v_i_boxed_851_, v_bs_849_);
return v_res_852_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg(size_t v_sz_853_, size_t v_i_854_, lean_object* v_bs_855_){
_start:
{
uint8_t v___x_856_; 
v___x_856_ = lean_usize_dec_lt(v_i_854_, v_sz_853_);
if (v___x_856_ == 0)
{
return v_bs_855_;
}
else
{
lean_object* v_v_857_; lean_object* v_toCommon_858_; lean_object* v_output_x3f_859_; lean_object* v___x_860_; lean_object* v_bs_x27_861_; lean_object* v___y_863_; 
v_v_857_ = lean_array_uget_borrowed(v_bs_855_, v_i_854_);
v_toCommon_858_ = lean_ctor_get(v_v_857_, 0);
v_output_x3f_859_ = lean_ctor_get(v_toCommon_858_, 3);
lean_inc(v_output_x3f_859_);
v___x_860_ = lean_unsigned_to_nat(0u);
v_bs_x27_861_ = lean_array_uset(v_bs_855_, v_i_854_, v___x_860_);
if (lean_obj_tag(v_output_x3f_859_) == 0)
{
lean_object* v___x_868_; 
v___x_868_ = lean_box(0);
v___y_863_ = v___x_868_;
goto v___jp_862_;
}
else
{
lean_object* v_val_869_; lean_object* v___x_871_; uint8_t v_isShared_872_; uint8_t v_isSharedCheck_877_; 
v_val_869_ = lean_ctor_get(v_output_x3f_859_, 0);
v_isSharedCheck_877_ = !lean_is_exclusive(v_output_x3f_859_);
if (v_isSharedCheck_877_ == 0)
{
v___x_871_ = v_output_x3f_859_;
v_isShared_872_ = v_isSharedCheck_877_;
goto v_resetjp_870_;
}
else
{
lean_inc(v_val_869_);
lean_dec(v_output_x3f_859_);
v___x_871_ = lean_box(0);
v_isShared_872_ = v_isSharedCheck_877_;
goto v_resetjp_870_;
}
v_resetjp_870_:
{
lean_object* v_path_873_; lean_object* v___x_875_; 
v_path_873_ = lean_ctor_get(v_val_869_, 0);
lean_inc_ref(v_path_873_);
lean_dec(v_val_869_);
if (v_isShared_872_ == 0)
{
lean_ctor_set(v___x_871_, 0, v_path_873_);
v___x_875_ = v___x_871_;
goto v_reusejp_874_;
}
else
{
lean_object* v_reuseFailAlloc_876_; 
v_reuseFailAlloc_876_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_876_, 0, v_path_873_);
v___x_875_ = v_reuseFailAlloc_876_;
goto v_reusejp_874_;
}
v_reusejp_874_:
{
v___y_863_ = v___x_875_;
goto v___jp_862_;
}
}
}
v___jp_862_:
{
size_t v___x_864_; size_t v___x_865_; lean_object* v___x_866_; 
v___x_864_ = ((size_t)1ULL);
v___x_865_ = lean_usize_add(v_i_854_, v___x_864_);
v___x_866_ = lean_array_uset(v_bs_x27_861_, v_i_854_, v___y_863_);
v_i_854_ = v___x_865_;
v_bs_855_ = v___x_866_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg___boxed(lean_object* v_sz_878_, lean_object* v_i_879_, lean_object* v_bs_880_){
_start:
{
size_t v_sz_boxed_881_; size_t v_i_boxed_882_; lean_object* v_res_883_; 
v_sz_boxed_881_ = lean_unbox_usize(v_sz_878_);
lean_dec(v_sz_878_);
v_i_boxed_882_ = lean_unbox_usize(v_i_879_);
lean_dec(v_i_879_);
v_res_883_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg(v_sz_boxed_881_, v_i_boxed_882_, v_bs_880_);
return v_res_883_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0(void){
_start:
{
lean_object* v___x_884_; lean_object* v___x_885_; 
v___x_884_ = lean_box(0);
v___x_885_ = l_Lean_Json_mkObj(v___x_884_);
return v___x_885_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg(size_t v_sz_886_, size_t v_i_887_, lean_object* v_bs_888_){
_start:
{
uint8_t v___x_889_; 
v___x_889_ = lean_usize_dec_lt(v_i_887_, v_sz_886_);
if (v___x_889_ == 0)
{
return v_bs_888_;
}
else
{
lean_object* v_v_890_; lean_object* v_toCommon_891_; lean_object* v_module_892_; lean_object* v___x_894_; uint8_t v_isShared_895_; uint8_t v_isSharedCheck_909_; 
v_v_890_ = lean_array_uget_borrowed(v_bs_888_, v_i_887_);
v_toCommon_891_ = lean_ctor_get(v_v_890_, 0);
lean_inc_ref(v_toCommon_891_);
v_module_892_ = lean_ctor_get(v_toCommon_891_, 0);
v_isSharedCheck_909_ = !lean_is_exclusive(v_toCommon_891_);
if (v_isSharedCheck_909_ == 0)
{
lean_object* v_unused_910_; lean_object* v_unused_911_; lean_object* v_unused_912_; lean_object* v_unused_913_; lean_object* v_unused_914_; lean_object* v_unused_915_; 
v_unused_910_ = lean_ctor_get(v_toCommon_891_, 6);
lean_dec(v_unused_910_);
v_unused_911_ = lean_ctor_get(v_toCommon_891_, 5);
lean_dec(v_unused_911_);
v_unused_912_ = lean_ctor_get(v_toCommon_891_, 4);
lean_dec(v_unused_912_);
v_unused_913_ = lean_ctor_get(v_toCommon_891_, 3);
lean_dec(v_unused_913_);
v_unused_914_ = lean_ctor_get(v_toCommon_891_, 2);
lean_dec(v_unused_914_);
v_unused_915_ = lean_ctor_get(v_toCommon_891_, 1);
lean_dec(v_unused_915_);
v___x_894_ = v_toCommon_891_;
v_isShared_895_ = v_isSharedCheck_909_;
goto v_resetjp_893_;
}
else
{
lean_inc(v_module_892_);
lean_dec(v_toCommon_891_);
v___x_894_ = lean_box(0);
v_isShared_895_ = v_isSharedCheck_909_;
goto v_resetjp_893_;
}
v_resetjp_893_:
{
lean_object* v___x_896_; lean_object* v_bs_x27_897_; lean_object* v___x_898_; lean_object* v___x_899_; lean_object* v___x_900_; lean_object* v___x_901_; lean_object* v___x_903_; 
v___x_896_ = lean_unsigned_to_nat(0u);
v_bs_x27_897_ = lean_array_uset(v_bs_888_, v_i_887_, v___x_896_);
v___x_898_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_892_, v___x_889_);
v___x_899_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_Language_ownOptions___redArg___closed__2));
v___x_900_ = lean_box(0);
v___x_901_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___closed__0);
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 6, v___x_901_);
lean_ctor_set(v___x_894_, 5, v___x_900_);
lean_ctor_set(v___x_894_, 4, v___x_899_);
lean_ctor_set(v___x_894_, 3, v___x_899_);
lean_ctor_set(v___x_894_, 2, v___x_899_);
lean_ctor_set(v___x_894_, 1, v___x_899_);
lean_ctor_set(v___x_894_, 0, v___x_898_);
v___x_903_ = v___x_894_;
goto v_reusejp_902_;
}
else
{
lean_object* v_reuseFailAlloc_908_; 
v_reuseFailAlloc_908_ = lean_alloc_ctor(0, 7, 0);
lean_ctor_set(v_reuseFailAlloc_908_, 0, v___x_898_);
lean_ctor_set(v_reuseFailAlloc_908_, 1, v___x_899_);
lean_ctor_set(v_reuseFailAlloc_908_, 2, v___x_899_);
lean_ctor_set(v_reuseFailAlloc_908_, 3, v___x_899_);
lean_ctor_set(v_reuseFailAlloc_908_, 4, v___x_899_);
lean_ctor_set(v_reuseFailAlloc_908_, 5, v___x_900_);
lean_ctor_set(v_reuseFailAlloc_908_, 6, v___x_901_);
v___x_903_ = v_reuseFailAlloc_908_;
goto v_reusejp_902_;
}
v_reusejp_902_:
{
size_t v___x_904_; size_t v___x_905_; lean_object* v___x_906_; 
v___x_904_ = ((size_t)1ULL);
v___x_905_ = lean_usize_add(v_i_887_, v___x_904_);
v___x_906_ = lean_array_uset(v_bs_x27_897_, v_i_887_, v___x_903_);
v_i_887_ = v___x_905_;
v_bs_888_ = v___x_906_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg___boxed(lean_object* v_sz_916_, lean_object* v_i_917_, lean_object* v_bs_918_){
_start:
{
size_t v_sz_boxed_919_; size_t v_i_boxed_920_; lean_object* v_res_921_; 
v_sz_boxed_919_ = lean_unbox_usize(v_sz_916_);
lean_dec(v_sz_916_);
v_i_boxed_920_ = lean_unbox_usize(v_i_917_);
lean_dec(v_i_917_);
v_res_921_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg(v_sz_boxed_919_, v_i_boxed_920_, v_bs_918_);
return v_res_921_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg(size_t v_sz_922_, size_t v_i_923_, lean_object* v_bs_924_){
_start:
{
uint8_t v___x_925_; 
v___x_925_ = lean_usize_dec_lt(v_i_923_, v_sz_922_);
if (v___x_925_ == 0)
{
return v_bs_924_;
}
else
{
lean_object* v_v_926_; lean_object* v_toCommon_927_; lean_object* v___x_928_; lean_object* v_bs_x27_929_; size_t v___x_930_; size_t v___x_931_; lean_object* v___x_932_; 
v_v_926_ = lean_array_uget_borrowed(v_bs_924_, v_i_923_);
v_toCommon_927_ = lean_ctor_get(v_v_926_, 0);
lean_inc_ref(v_toCommon_927_);
v___x_928_ = lean_unsigned_to_nat(0u);
v_bs_x27_929_ = lean_array_uset(v_bs_924_, v_i_923_, v___x_928_);
v___x_930_ = ((size_t)1ULL);
v___x_931_ = lean_usize_add(v_i_923_, v___x_930_);
v___x_932_ = lean_array_uset(v_bs_x27_929_, v_i_923_, v_toCommon_927_);
v_i_923_ = v___x_931_;
v_bs_924_ = v___x_932_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg___boxed(lean_object* v_sz_934_, lean_object* v_i_935_, lean_object* v_bs_936_){
_start:
{
size_t v_sz_boxed_937_; size_t v_i_boxed_938_; lean_object* v_res_939_; 
v_sz_boxed_937_ = lean_unbox_usize(v_sz_934_);
lean_dec(v_sz_934_);
v_i_boxed_938_ = lean_unbox_usize(v_i_935_);
lean_dec(v_i_935_);
v_res_939_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg(v_sz_boxed_937_, v_i_boxed_938_, v_bs_936_);
return v_res_939_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7(lean_object* v_as_940_, size_t v_i_941_, size_t v_stop_942_){
_start:
{
uint8_t v___x_943_; 
v___x_943_ = lean_usize_dec_eq(v_i_941_, v_stop_942_);
if (v___x_943_ == 0)
{
lean_object* v___x_944_; 
v___x_944_ = lean_array_uget_borrowed(v_as_940_, v_i_941_);
if (lean_obj_tag(v___x_944_) == 0)
{
size_t v___x_945_; size_t v___x_946_; 
v___x_945_ = ((size_t)1ULL);
v___x_946_ = lean_usize_add(v_i_941_, v___x_945_);
v_i_941_ = v___x_946_;
goto _start;
}
else
{
uint8_t v___x_948_; 
v___x_948_ = 1;
return v___x_948_;
}
}
else
{
uint8_t v___x_949_; 
v___x_949_ = 0;
return v___x_949_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7___boxed(lean_object* v_as_950_, lean_object* v_i_951_, lean_object* v_stop_952_){
_start:
{
size_t v_i_boxed_953_; size_t v_stop_boxed_954_; uint8_t v_res_955_; lean_object* v_r_956_; 
v_i_boxed_953_ = lean_unbox_usize(v_i_951_);
lean_dec(v_i_951_);
v_stop_boxed_954_ = lean_unbox_usize(v_stop_952_);
lean_dec(v_stop_952_);
v_res_955_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7(v_as_950_, v_i_boxed_953_, v_stop_boxed_954_);
lean_dec_ref(v_as_950_);
v_r_956_ = lean_box(v_res_955_);
return v_r_956_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg(lean_object* v_jobs_957_, lean_object* v_a_958_, lean_object* v_a_959_, lean_object* v_as_960_, size_t v_sz_961_, size_t v_i_962_, lean_object* v_b_963_){
_start:
{
lean_object* v_a_966_; uint8_t v___x_970_; 
v___x_970_ = lean_usize_dec_lt(v_i_962_, v_sz_961_);
if (v___x_970_ == 0)
{
lean_object* v___x_971_; 
lean_dec_ref(v_a_959_);
lean_dec_ref(v_a_958_);
v___x_971_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_971_, 0, v_b_963_);
return v___x_971_;
}
else
{
lean_object* v_a_972_; lean_object* v___x_973_; uint8_t v___x_974_; 
v_a_972_ = lean_array_uget_borrowed(v_as_960_, v_i_962_);
v___x_973_ = lean_array_get_size(v_jobs_957_);
v___x_974_ = lean_nat_dec_lt(v_a_972_, v___x_973_);
if (v___x_974_ == 0)
{
v_a_966_ = v_b_963_;
goto v___jp_965_;
}
else
{
lean_object* v___x_975_; lean_object* v___x_976_; 
v___x_975_ = lean_array_fget_borrowed(v_jobs_957_, v_a_972_);
lean_inc(v___x_975_);
lean_inc_ref(v_a_959_);
lean_inc_ref(v_a_958_);
v___x_976_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_emitJob___redArg(v_a_958_, v_a_959_, v___x_975_);
if (lean_obj_tag(v___x_976_) == 0)
{
lean_object* v_a_977_; lean_object* v___x_978_; 
v_a_977_ = lean_ctor_get(v___x_976_, 0);
lean_inc(v_a_977_);
lean_dec_ref_known(v___x_976_, 1);
v___x_978_ = lean_array_set(v_b_963_, v_a_972_, v_a_977_);
v_a_966_ = v___x_978_;
goto v___jp_965_;
}
else
{
lean_object* v_a_979_; lean_object* v___x_981_; uint8_t v_isShared_982_; uint8_t v_isSharedCheck_986_; 
lean_dec_ref(v_b_963_);
lean_dec_ref(v_a_959_);
lean_dec_ref(v_a_958_);
v_a_979_ = lean_ctor_get(v___x_976_, 0);
v_isSharedCheck_986_ = !lean_is_exclusive(v___x_976_);
if (v_isSharedCheck_986_ == 0)
{
v___x_981_ = v___x_976_;
v_isShared_982_ = v_isSharedCheck_986_;
goto v_resetjp_980_;
}
else
{
lean_inc(v_a_979_);
lean_dec(v___x_976_);
v___x_981_ = lean_box(0);
v_isShared_982_ = v_isSharedCheck_986_;
goto v_resetjp_980_;
}
v_resetjp_980_:
{
lean_object* v___x_984_; 
if (v_isShared_982_ == 0)
{
v___x_984_ = v___x_981_;
goto v_reusejp_983_;
}
else
{
lean_object* v_reuseFailAlloc_985_; 
v_reuseFailAlloc_985_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_985_, 0, v_a_979_);
v___x_984_ = v_reuseFailAlloc_985_;
goto v_reusejp_983_;
}
v_reusejp_983_:
{
return v___x_984_;
}
}
}
}
}
v___jp_965_:
{
size_t v___x_967_; size_t v___x_968_; 
v___x_967_ = ((size_t)1ULL);
v___x_968_ = lean_usize_add(v_i_962_, v___x_967_);
v_i_962_ = v___x_968_;
v_b_963_ = v_a_966_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg___boxed(lean_object* v_jobs_987_, lean_object* v_a_988_, lean_object* v_a_989_, lean_object* v_as_990_, lean_object* v_sz_991_, lean_object* v_i_992_, lean_object* v_b_993_, lean_object* v___y_994_){
_start:
{
size_t v_sz_boxed_995_; size_t v_i_boxed_996_; lean_object* v_res_997_; 
v_sz_boxed_995_ = lean_unbox_usize(v_sz_991_);
lean_dec(v_sz_991_);
v_i_boxed_996_ = lean_unbox_usize(v_i_992_);
lean_dec(v_i_992_);
v_res_997_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg(v_jobs_987_, v_a_988_, v_a_989_, v_as_990_, v_sz_boxed_995_, v_i_boxed_996_, v_b_993_);
lean_dec_ref(v_as_990_);
lean_dec_ref(v_jobs_987_);
return v_res_997_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0(size_t v_sz_998_, size_t v_i_999_, lean_object* v_bs_1000_){
_start:
{
uint8_t v___x_1001_; 
v___x_1001_ = lean_usize_dec_lt(v_i_999_, v_sz_998_);
if (v___x_1001_ == 0)
{
lean_object* v___x_1002_; 
v___x_1002_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1002_, 0, v_bs_1000_);
return v___x_1002_;
}
else
{
lean_object* v___x_1003_; lean_object* v_v_1004_; lean_object* v___x_1005_; 
v___x_1003_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4));
v_v_1004_ = lean_array_uget_borrowed(v_bs_1000_, v_i_999_);
lean_inc(v_v_1004_);
v___x_1005_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v___x_1003_, v_v_1004_);
if (lean_obj_tag(v___x_1005_) == 0)
{
lean_object* v_a_1006_; lean_object* v___x_1008_; uint8_t v_isShared_1009_; uint8_t v_isSharedCheck_1013_; 
lean_dec_ref(v_bs_1000_);
v_a_1006_ = lean_ctor_get(v___x_1005_, 0);
v_isSharedCheck_1013_ = !lean_is_exclusive(v___x_1005_);
if (v_isSharedCheck_1013_ == 0)
{
v___x_1008_ = v___x_1005_;
v_isShared_1009_ = v_isSharedCheck_1013_;
goto v_resetjp_1007_;
}
else
{
lean_inc(v_a_1006_);
lean_dec(v___x_1005_);
v___x_1008_ = lean_box(0);
v_isShared_1009_ = v_isSharedCheck_1013_;
goto v_resetjp_1007_;
}
v_resetjp_1007_:
{
lean_object* v___x_1011_; 
if (v_isShared_1009_ == 0)
{
v___x_1011_ = v___x_1008_;
goto v_reusejp_1010_;
}
else
{
lean_object* v_reuseFailAlloc_1012_; 
v_reuseFailAlloc_1012_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1012_, 0, v_a_1006_);
v___x_1011_ = v_reuseFailAlloc_1012_;
goto v_reusejp_1010_;
}
v_reusejp_1010_:
{
return v___x_1011_;
}
}
}
else
{
lean_object* v_a_1014_; lean_object* v___x_1015_; lean_object* v_bs_x27_1016_; size_t v___x_1017_; size_t v___x_1018_; lean_object* v___x_1019_; 
v_a_1014_ = lean_ctor_get(v___x_1005_, 0);
lean_inc(v_a_1014_);
lean_dec_ref_known(v___x_1005_, 1);
v___x_1015_ = lean_unsigned_to_nat(0u);
v_bs_x27_1016_ = lean_array_uset(v_bs_1000_, v_i_999_, v___x_1015_);
v___x_1017_ = ((size_t)1ULL);
v___x_1018_ = lean_usize_add(v_i_999_, v___x_1017_);
v___x_1019_ = lean_array_uset(v_bs_x27_1016_, v_i_999_, v_a_1014_);
v_i_999_ = v___x_1018_;
v_bs_1000_ = v___x_1019_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0___boxed(lean_object* v_sz_1021_, lean_object* v_i_1022_, lean_object* v_bs_1023_){
_start:
{
size_t v_sz_boxed_1024_; size_t v_i_boxed_1025_; lean_object* v_res_1026_; 
v_sz_boxed_1024_ = lean_unbox_usize(v_sz_1021_);
lean_dec(v_sz_1021_);
v_i_boxed_1025_ = lean_unbox_usize(v_i_1022_);
lean_dec(v_i_1022_);
v_res_1026_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0(v_sz_boxed_1024_, v_i_boxed_1025_, v_bs_1023_);
return v_res_1026_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(lean_object* v_l_1028_, lean_object* v_parsed_1029_, lean_object* v_jobs_1030_){
_start:
{
lean_object* v___x_1032_; lean_object* v___x_1033_; size_t v_sz_1034_; size_t v___x_1035_; lean_object* v___x_1036_; 
v___x_1032_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__4));
v___x_1033_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_1029_, v___x_1032_);
v_sz_1034_ = lean_array_size(v___x_1033_);
v___x_1035_ = ((size_t)0ULL);
v___x_1036_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__0(v_sz_1034_, v___x_1035_, v___x_1033_);
if (lean_obj_tag(v___x_1036_) == 0)
{
lean_object* v_a_1037_; lean_object* v___x_1038_; lean_object* v___x_1039_; lean_object* v___x_1040_; lean_object* v___x_1041_; 
lean_dec_ref(v_jobs_1030_);
lean_dec_ref(v_parsed_1029_);
v_a_1037_ = lean_ctor_get(v___x_1036_, 0);
lean_inc(v_a_1037_);
lean_dec_ref_known(v___x_1036_, 1);
v___x_1038_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(v_l_1028_);
lean_dec_ref(v_l_1028_);
v___x_1039_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0));
v___x_1040_ = lean_string_append(v___x_1038_, v___x_1039_);
v___x_1041_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_1040_, v_a_1037_);
lean_dec(v_a_1037_);
lean_dec_ref(v___x_1040_);
return v___x_1041_;
}
else
{
lean_object* v_a_1042_; lean_object* v___x_1043_; lean_object* v___x_1044_; size_t v_sz_1045_; lean_object* v_loadExts_1046_; lean_object* v_emit_1047_; lean_object* v___x_1048_; size_t v_sz_1049_; lean_object* v___x_1050_; lean_object* v___x_1051_; lean_object* v___x_1052_; lean_object* v___x_1053_; uint8_t v___x_1054_; lean_object* v___x_1055_; 
v_a_1042_ = lean_ctor_get(v___x_1036_, 0);
lean_inc(v_a_1042_);
lean_dec_ref_known(v___x_1036_, 1);
v___x_1043_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__7));
v___x_1044_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_1029_, v___x_1043_);
v_sz_1045_ = lean_array_size(v___x_1044_);
v_loadExts_1046_ = lean_ctor_get(v_l_1028_, 13);
lean_inc_ref(v_loadExts_1046_);
v_emit_1047_ = lean_ctor_get(v_l_1028_, 14);
lean_inc_ref(v_emit_1047_);
lean_dec_ref(v_l_1028_);
v___x_1048_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(v_sz_1045_, v___x_1035_, v___x_1044_);
v_sz_1049_ = lean_array_size(v_jobs_1030_);
lean_inc_ref_n(v_jobs_1030_, 2);
v___x_1050_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg(v_sz_1049_, v___x_1035_, v_jobs_1030_);
v___x_1051_ = l_Array_append___redArg(v___x_1050_, v_a_1042_);
lean_dec(v_a_1042_);
v___x_1052_ = lean_apply_1(v_loadExts_1046_, v_jobs_1030_);
v___x_1053_ = lean_box(0);
v___x_1054_ = lean_unbox(v___x_1052_);
v___x_1055_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v___x_1048_, v___x_1051_, v___x_1054_, v___x_1053_);
lean_dec_ref(v___x_1051_);
if (lean_obj_tag(v___x_1055_) == 0)
{
lean_object* v_a_1056_; 
v_a_1056_ = lean_ctor_get(v___x_1055_, 0);
lean_inc(v_a_1056_);
lean_dec_ref_known(v___x_1055_, 1);
if (lean_obj_tag(v_a_1056_) == 0)
{
lean_object* v_a_1057_; uint32_t v___x_1058_; lean_object* v___x_1059_; lean_object* v___x_1060_; 
lean_dec_ref(v_emit_1047_);
lean_dec_ref(v_jobs_1030_);
lean_dec_ref(v_parsed_1029_);
v_a_1057_ = lean_ctor_get(v_a_1056_, 0);
lean_inc(v_a_1057_);
lean_dec_ref_known(v_a_1056_, 1);
v___x_1058_ = 254;
v___x_1059_ = lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(v_a_1057_);
v___x_1060_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_1058_, v___x_1059_);
lean_dec_ref(v___x_1059_);
return v___x_1060_;
}
else
{
lean_object* v_a_1061_; lean_object* v___f_1062_; lean_object* v___x_1063_; 
v_a_1061_ = lean_ctor_get(v_a_1056_, 0);
lean_inc_n(v_a_1061_, 2);
lean_dec_ref_known(v_a_1056_, 1);
v___f_1062_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___lam__0___boxed), 2, 1);
lean_closure_set(v___f_1062_, 0, v_a_1061_);
lean_inc_ref(v_parsed_1029_);
v___x_1063_ = lean_apply_2(v_emit_1047_, v_parsed_1029_, lean_box(0));
if (lean_obj_tag(v___x_1063_) == 0)
{
lean_object* v_a_1064_; lean_object* v___x_1065_; lean_object* v___x_1066_; lean_object* v___x_1067_; size_t v_sz_1068_; lean_object* v___x_1069_; 
v_a_1064_ = lean_ctor_get(v___x_1063_, 0);
lean_inc(v_a_1064_);
lean_dec_ref_known(v___x_1063_, 1);
lean_inc_ref_n(v_jobs_1030_, 2);
v___x_1065_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg(v_sz_1049_, v___x_1035_, v_jobs_1030_);
v___x_1066_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg(v_sz_1049_, v___x_1035_, v_jobs_1030_);
v___x_1067_ = lp_leanfran_x2dcpp_Leanfran_Module_order(v___f_1062_, v___x_1066_);
v_sz_1068_ = lean_array_size(v___x_1067_);
v___x_1069_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg(v_jobs_1030_, v_a_1061_, v_a_1064_, v___x_1067_, v_sz_1068_, v___x_1035_, v___x_1065_);
lean_dec_ref(v___x_1067_);
if (lean_obj_tag(v___x_1069_) == 0)
{
lean_object* v_a_1070_; lean_object* v___x_1071_; lean_object* v___x_1072_; lean_object* v___x_1073_; lean_object* v___x_1074_; uint8_t v___x_1075_; uint8_t v___y_1077_; lean_object* v___x_1098_; lean_object* v___x_1099_; uint8_t v___x_1100_; 
v_a_1070_ = lean_ctor_get(v___x_1069_, 0);
lean_inc(v_a_1070_);
lean_dec_ref_known(v___x_1069_, 1);
v___x_1071_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg(v_sz_1049_, v___x_1035_, v_jobs_1030_);
v___x_1072_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__11));
v___x_1073_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__13));
v___x_1074_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(v_parsed_1029_, v___x_1072_, v___x_1073_);
lean_dec_ref(v_parsed_1029_);
v___x_1075_ = lean_string_dec_eq(v___x_1074_, v___x_1073_);
lean_dec_ref(v___x_1074_);
v___x_1098_ = lean_unsigned_to_nat(0u);
v___x_1099_ = lean_array_get_size(v___x_1071_);
v___x_1100_ = lean_nat_dec_lt(v___x_1098_, v___x_1099_);
if (v___x_1100_ == 0)
{
uint8_t v___x_1101_; 
v___x_1101_ = 1;
v___y_1077_ = v___x_1101_;
goto v___jp_1076_;
}
else
{
if (v___x_1100_ == 0)
{
v___y_1077_ = v___x_1100_;
goto v___jp_1076_;
}
else
{
size_t v___x_1102_; uint8_t v___x_1103_; 
v___x_1102_ = lean_usize_of_nat(v___x_1099_);
v___x_1103_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Module_runJobs_spec__7(v___x_1071_, v___x_1035_, v___x_1102_);
if (v___x_1103_ == 0)
{
v___y_1077_ = v___x_1100_;
goto v___jp_1076_;
}
else
{
uint8_t v___x_1104_; 
v___x_1104_ = 0;
v___y_1077_ = v___x_1104_;
goto v___jp_1076_;
}
}
}
v___jp_1076_:
{
lean_object* v___x_1078_; lean_object* v___x_1079_; 
v___x_1078_ = l_Array_zip___redArg(v_a_1070_, v___x_1071_);
lean_dec_ref(v___x_1071_);
v___x_1079_ = lp_leanfran_x2dcpp_Leanfran_Module_printSummaries(v___x_1075_, v___y_1077_, v___x_1078_);
if (lean_obj_tag(v___x_1079_) == 0)
{
lean_object* v___x_1081_; uint8_t v_isShared_1082_; uint8_t v_isSharedCheck_1088_; 
v_isSharedCheck_1088_ = !lean_is_exclusive(v___x_1079_);
if (v_isSharedCheck_1088_ == 0)
{
lean_object* v_unused_1089_; 
v_unused_1089_ = lean_ctor_get(v___x_1079_, 0);
lean_dec(v_unused_1089_);
v___x_1081_ = v___x_1079_;
v_isShared_1082_ = v_isSharedCheck_1088_;
goto v_resetjp_1080_;
}
else
{
lean_dec(v___x_1079_);
v___x_1081_ = lean_box(0);
v_isShared_1082_ = v_isSharedCheck_1088_;
goto v_resetjp_1080_;
}
v_resetjp_1080_:
{
uint32_t v___x_1083_; lean_object* v___x_1084_; lean_object* v___x_1086_; 
v___x_1083_ = lp_leanfran_x2dcpp_Leanfran_Module_exitCode(v_a_1070_);
lean_dec(v_a_1070_);
v___x_1084_ = lean_box_uint32(v___x_1083_);
if (v_isShared_1082_ == 0)
{
lean_ctor_set(v___x_1081_, 0, v___x_1084_);
v___x_1086_ = v___x_1081_;
goto v_reusejp_1085_;
}
else
{
lean_object* v_reuseFailAlloc_1087_; 
v_reuseFailAlloc_1087_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1087_, 0, v___x_1084_);
v___x_1086_ = v_reuseFailAlloc_1087_;
goto v_reusejp_1085_;
}
v_reusejp_1085_:
{
return v___x_1086_;
}
}
}
else
{
lean_object* v_a_1090_; lean_object* v___x_1092_; uint8_t v_isShared_1093_; uint8_t v_isSharedCheck_1097_; 
lean_dec(v_a_1070_);
v_a_1090_ = lean_ctor_get(v___x_1079_, 0);
v_isSharedCheck_1097_ = !lean_is_exclusive(v___x_1079_);
if (v_isSharedCheck_1097_ == 0)
{
v___x_1092_ = v___x_1079_;
v_isShared_1093_ = v_isSharedCheck_1097_;
goto v_resetjp_1091_;
}
else
{
lean_inc(v_a_1090_);
lean_dec(v___x_1079_);
v___x_1092_ = lean_box(0);
v_isShared_1093_ = v_isSharedCheck_1097_;
goto v_resetjp_1091_;
}
v_resetjp_1091_:
{
lean_object* v___x_1095_; 
if (v_isShared_1093_ == 0)
{
v___x_1095_ = v___x_1092_;
goto v_reusejp_1094_;
}
else
{
lean_object* v_reuseFailAlloc_1096_; 
v_reuseFailAlloc_1096_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1096_, 0, v_a_1090_);
v___x_1095_ = v_reuseFailAlloc_1096_;
goto v_reusejp_1094_;
}
v_reusejp_1094_:
{
return v___x_1095_;
}
}
}
}
}
else
{
lean_object* v_a_1105_; lean_object* v___x_1107_; uint8_t v_isShared_1108_; uint8_t v_isSharedCheck_1112_; 
lean_dec_ref(v_jobs_1030_);
lean_dec_ref(v_parsed_1029_);
v_a_1105_ = lean_ctor_get(v___x_1069_, 0);
v_isSharedCheck_1112_ = !lean_is_exclusive(v___x_1069_);
if (v_isSharedCheck_1112_ == 0)
{
v___x_1107_ = v___x_1069_;
v_isShared_1108_ = v_isSharedCheck_1112_;
goto v_resetjp_1106_;
}
else
{
lean_inc(v_a_1105_);
lean_dec(v___x_1069_);
v___x_1107_ = lean_box(0);
v_isShared_1108_ = v_isSharedCheck_1112_;
goto v_resetjp_1106_;
}
v_resetjp_1106_:
{
lean_object* v___x_1110_; 
if (v_isShared_1108_ == 0)
{
v___x_1110_ = v___x_1107_;
goto v_reusejp_1109_;
}
else
{
lean_object* v_reuseFailAlloc_1111_; 
v_reuseFailAlloc_1111_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1111_, 0, v_a_1105_);
v___x_1110_ = v_reuseFailAlloc_1111_;
goto v_reusejp_1109_;
}
v_reusejp_1109_:
{
return v___x_1110_;
}
}
}
}
else
{
lean_object* v_a_1113_; lean_object* v___x_1115_; uint8_t v_isShared_1116_; uint8_t v_isSharedCheck_1120_; 
lean_dec_ref(v___f_1062_);
lean_dec(v_a_1061_);
lean_dec_ref(v_jobs_1030_);
lean_dec_ref(v_parsed_1029_);
v_a_1113_ = lean_ctor_get(v___x_1063_, 0);
v_isSharedCheck_1120_ = !lean_is_exclusive(v___x_1063_);
if (v_isSharedCheck_1120_ == 0)
{
v___x_1115_ = v___x_1063_;
v_isShared_1116_ = v_isSharedCheck_1120_;
goto v_resetjp_1114_;
}
else
{
lean_inc(v_a_1113_);
lean_dec(v___x_1063_);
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
v_reuseFailAlloc_1119_ = lean_alloc_ctor(1, 1, 0);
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
}
}
else
{
lean_object* v_a_1121_; lean_object* v___x_1123_; uint8_t v_isShared_1124_; uint8_t v_isSharedCheck_1128_; 
lean_dec_ref(v_emit_1047_);
lean_dec_ref(v_jobs_1030_);
lean_dec_ref(v_parsed_1029_);
v_a_1121_ = lean_ctor_get(v___x_1055_, 0);
v_isSharedCheck_1128_ = !lean_is_exclusive(v___x_1055_);
if (v_isSharedCheck_1128_ == 0)
{
v___x_1123_ = v___x_1055_;
v_isShared_1124_ = v_isSharedCheck_1128_;
goto v_resetjp_1122_;
}
else
{
lean_inc(v_a_1121_);
lean_dec(v___x_1055_);
v___x_1123_ = lean_box(0);
v_isShared_1124_ = v_isSharedCheck_1128_;
goto v_resetjp_1122_;
}
v_resetjp_1122_:
{
lean_object* v___x_1126_; 
if (v_isShared_1124_ == 0)
{
v___x_1126_ = v___x_1123_;
goto v_reusejp_1125_;
}
else
{
lean_object* v_reuseFailAlloc_1127_; 
v_reuseFailAlloc_1127_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1127_, 0, v_a_1121_);
v___x_1126_ = v_reuseFailAlloc_1127_;
goto v_reusejp_1125_;
}
v_reusejp_1125_:
{
return v___x_1126_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___boxed(lean_object* v_l_1129_, lean_object* v_parsed_1130_, lean_object* v_jobs_1131_, lean_object* v_a_1132_){
_start:
{
lean_object* v_res_1133_; 
v_res_1133_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(v_l_1129_, v_parsed_1130_, v_jobs_1131_);
return v_res_1133_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs(lean_object* v_00_u03b1_1134_, lean_object* v_l_1135_, lean_object* v_parsed_1136_, lean_object* v_jobs_1137_){
_start:
{
lean_object* v___x_1139_; 
v___x_1139_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(v_l_1135_, v_parsed_1136_, v_jobs_1137_);
return v___x_1139_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_runJobs___boxed(lean_object* v_00_u03b1_1140_, lean_object* v_l_1141_, lean_object* v_parsed_1142_, lean_object* v_jobs_1143_, lean_object* v_a_1144_){
_start:
{
lean_object* v_res_1145_; 
v_res_1145_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs(v_00_u03b1_1140_, v_l_1141_, v_parsed_1142_, v_jobs_1143_);
return v_res_1145_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2(lean_object* v_00_u03b1_1146_, size_t v_sz_1147_, size_t v_i_1148_, lean_object* v_bs_1149_){
_start:
{
lean_object* v___x_1150_; 
v___x_1150_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___redArg(v_sz_1147_, v_i_1148_, v_bs_1149_);
return v___x_1150_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2___boxed(lean_object* v_00_u03b1_1151_, lean_object* v_sz_1152_, lean_object* v_i_1153_, lean_object* v_bs_1154_){
_start:
{
size_t v_sz_boxed_1155_; size_t v_i_boxed_1156_; lean_object* v_res_1157_; 
v_sz_boxed_1155_ = lean_unbox_usize(v_sz_1152_);
lean_dec(v_sz_1152_);
v_i_boxed_1156_ = lean_unbox_usize(v_i_1153_);
lean_dec(v_i_1153_);
v_res_1157_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__2(v_00_u03b1_1151_, v_sz_boxed_1155_, v_i_boxed_1156_, v_bs_1154_);
return v_res_1157_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3(lean_object* v_00_u03b1_1158_, size_t v_sz_1159_, size_t v_i_1160_, lean_object* v_bs_1161_){
_start:
{
lean_object* v___x_1162_; 
v___x_1162_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___redArg(v_sz_1159_, v_i_1160_, v_bs_1161_);
return v___x_1162_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3___boxed(lean_object* v_00_u03b1_1163_, lean_object* v_sz_1164_, lean_object* v_i_1165_, lean_object* v_bs_1166_){
_start:
{
size_t v_sz_boxed_1167_; size_t v_i_boxed_1168_; lean_object* v_res_1169_; 
v_sz_boxed_1167_ = lean_unbox_usize(v_sz_1164_);
lean_dec(v_sz_1164_);
v_i_boxed_1168_ = lean_unbox_usize(v_i_1165_);
lean_dec(v_i_1165_);
v_res_1169_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__3(v_00_u03b1_1163_, v_sz_boxed_1167_, v_i_boxed_1168_, v_bs_1166_);
return v_res_1169_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4(lean_object* v_00_u03b1_1170_, size_t v_sz_1171_, size_t v_i_1172_, lean_object* v_bs_1173_){
_start:
{
lean_object* v___x_1174_; 
v___x_1174_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___redArg(v_sz_1171_, v_i_1172_, v_bs_1173_);
return v___x_1174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4___boxed(lean_object* v_00_u03b1_1175_, lean_object* v_sz_1176_, lean_object* v_i_1177_, lean_object* v_bs_1178_){
_start:
{
size_t v_sz_boxed_1179_; size_t v_i_boxed_1180_; lean_object* v_res_1181_; 
v_sz_boxed_1179_ = lean_unbox_usize(v_sz_1176_);
lean_dec(v_sz_1176_);
v_i_boxed_1180_ = lean_unbox_usize(v_i_1177_);
lean_dec(v_i_1177_);
v_res_1181_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__4(v_00_u03b1_1175_, v_sz_boxed_1179_, v_i_boxed_1180_, v_bs_1178_);
return v_res_1181_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5(lean_object* v_00_u03b1_1182_, lean_object* v_jobs_1183_, lean_object* v_a_1184_, lean_object* v_a_1185_, lean_object* v_as_1186_, size_t v_sz_1187_, size_t v_i_1188_, lean_object* v_b_1189_){
_start:
{
lean_object* v___x_1191_; 
v___x_1191_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___redArg(v_jobs_1183_, v_a_1184_, v_a_1185_, v_as_1186_, v_sz_1187_, v_i_1188_, v_b_1189_);
return v___x_1191_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5___boxed(lean_object* v_00_u03b1_1192_, lean_object* v_jobs_1193_, lean_object* v_a_1194_, lean_object* v_a_1195_, lean_object* v_as_1196_, lean_object* v_sz_1197_, lean_object* v_i_1198_, lean_object* v_b_1199_, lean_object* v___y_1200_){
_start:
{
size_t v_sz_boxed_1201_; size_t v_i_boxed_1202_; lean_object* v_res_1203_; 
v_sz_boxed_1201_ = lean_unbox_usize(v_sz_1197_);
lean_dec(v_sz_1197_);
v_i_boxed_1202_ = lean_unbox_usize(v_i_1198_);
lean_dec(v_i_1198_);
v_res_1203_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_runJobs_spec__5(v_00_u03b1_1192_, v_jobs_1193_, v_a_1194_, v_a_1195_, v_as_1196_, v_sz_boxed_1201_, v_i_boxed_1202_, v_b_1199_);
lean_dec_ref(v_as_1196_);
lean_dec_ref(v_jobs_1193_);
return v_res_1203_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6(lean_object* v_00_u03b1_1204_, size_t v_sz_1205_, size_t v_i_1206_, lean_object* v_bs_1207_){
_start:
{
lean_object* v___x_1208_; 
v___x_1208_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___redArg(v_sz_1205_, v_i_1206_, v_bs_1207_);
return v___x_1208_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6___boxed(lean_object* v_00_u03b1_1209_, lean_object* v_sz_1210_, lean_object* v_i_1211_, lean_object* v_bs_1212_){
_start:
{
size_t v_sz_boxed_1213_; size_t v_i_boxed_1214_; lean_object* v_res_1215_; 
v_sz_boxed_1213_ = lean_unbox_usize(v_sz_1210_);
lean_dec(v_sz_1210_);
v_i_boxed_1214_ = lean_unbox_usize(v_i_1211_);
lean_dec(v_i_1211_);
v_res_1215_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__6(v_00_u03b1_1209_, v_sz_boxed_1213_, v_i_boxed_1214_, v_bs_1212_);
return v_res_1215_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___redArg(lean_object* v_l_1217_, lean_object* v_parsed_1218_){
_start:
{
lean_object* v___x_1220_; lean_object* v___x_1221_; 
v___x_1220_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg___closed__0));
v___x_1221_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_1218_, v___x_1220_);
if (lean_obj_tag(v___x_1221_) == 0)
{
lean_object* v___x_1222_; 
lean_inc_ref(v_parsed_1218_);
lean_inc_ref(v_l_1217_);
v___x_1222_ = lp_leanfran_x2dcpp_Leanfran_Module_optionJob___redArg(v_l_1217_, v_parsed_1218_);
if (lean_obj_tag(v___x_1222_) == 0)
{
lean_object* v_a_1223_; lean_object* v___x_1224_; lean_object* v___x_1225_; lean_object* v___x_1226_; lean_object* v___x_1227_; 
lean_dec_ref(v_parsed_1218_);
v_a_1223_ = lean_ctor_get(v___x_1222_, 0);
lean_inc(v_a_1223_);
lean_dec_ref_known(v___x_1222_, 1);
v___x_1224_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(v_l_1217_);
lean_dec_ref(v_l_1217_);
v___x_1225_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0));
v___x_1226_ = lean_string_append(v___x_1224_, v___x_1225_);
v___x_1227_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_1226_, v_a_1223_);
lean_dec(v_a_1223_);
lean_dec_ref(v___x_1226_);
return v___x_1227_;
}
else
{
lean_object* v_a_1228_; lean_object* v___x_1229_; lean_object* v___x_1230_; lean_object* v___x_1231_; lean_object* v___x_1232_; 
v_a_1228_ = lean_ctor_get(v___x_1222_, 0);
lean_inc(v_a_1228_);
lean_dec_ref_known(v___x_1222_, 1);
v___x_1229_ = lean_unsigned_to_nat(1u);
v___x_1230_ = lean_mk_empty_array_with_capacity(v___x_1229_);
v___x_1231_ = lean_array_push(v___x_1230_, v_a_1228_);
v___x_1232_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(v_l_1217_, v_parsed_1218_, v___x_1231_);
return v___x_1232_;
}
}
else
{
lean_object* v_val_1233_; lean_object* v___x_1234_; 
v_val_1233_ = lean_ctor_get(v___x_1221_, 0);
lean_inc(v_val_1233_);
lean_dec_ref_known(v___x_1221_, 1);
lean_inc_ref(v_l_1217_);
v___x_1234_ = lp_leanfran_x2dcpp_Leanfran_Module_batchConflict_x3f___redArg(v_l_1217_, v_parsed_1218_);
if (lean_obj_tag(v___x_1234_) == 1)
{
lean_object* v_val_1235_; lean_object* v___x_1236_; lean_object* v___x_1237_; lean_object* v___x_1238_; lean_object* v___x_1239_; lean_object* v___x_1240_; lean_object* v___x_1241_; lean_object* v___x_1242_; lean_object* v___x_1243_; 
lean_dec(v_val_1233_);
lean_dec_ref(v_parsed_1218_);
v_val_1235_ = lean_ctor_get(v___x_1234_, 0);
lean_inc(v_val_1235_);
lean_dec_ref_known(v___x_1234_, 1);
v___x_1236_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_place___redArg(v_l_1217_);
lean_dec_ref(v_l_1217_);
v___x_1237_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg___closed__0));
v___x_1238_ = lean_string_append(v___x_1236_, v___x_1237_);
v___x_1239_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_optionName___closed__0));
v___x_1240_ = lean_string_append(v___x_1239_, v_val_1235_);
lean_dec(v_val_1235_);
v___x_1241_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___closed__0));
v___x_1242_ = lean_string_append(v___x_1240_, v___x_1241_);
v___x_1243_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_1238_, v___x_1242_);
lean_dec_ref(v___x_1242_);
lean_dec_ref(v___x_1238_);
return v___x_1243_;
}
else
{
lean_object* v___x_1244_; lean_object* v_a_1245_; 
lean_dec(v___x_1234_);
lean_inc_ref(v_parsed_1218_);
lean_inc_ref(v_l_1217_);
v___x_1244_ = lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg(v_l_1217_, v_parsed_1218_, v_val_1233_);
v_a_1245_ = lean_ctor_get(v___x_1244_, 0);
lean_inc(v_a_1245_);
lean_dec_ref(v___x_1244_);
if (lean_obj_tag(v_a_1245_) == 0)
{
lean_object* v_a_1246_; lean_object* v_fst_1247_; lean_object* v_snd_1248_; uint32_t v___x_1249_; lean_object* v___x_1250_; 
lean_dec_ref(v_parsed_1218_);
lean_dec_ref(v_l_1217_);
v_a_1246_ = lean_ctor_get(v_a_1245_, 0);
lean_inc(v_a_1246_);
lean_dec_ref_known(v_a_1245_, 1);
v_fst_1247_ = lean_ctor_get(v_a_1246_, 0);
lean_inc(v_fst_1247_);
v_snd_1248_ = lean_ctor_get(v_a_1246_, 1);
lean_inc(v_snd_1248_);
lean_dec(v_a_1246_);
v___x_1249_ = lean_unbox_uint32(v_fst_1247_);
lean_dec(v_fst_1247_);
v___x_1250_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_1249_, v_snd_1248_);
lean_dec(v_snd_1248_);
return v___x_1250_;
}
else
{
lean_object* v_a_1251_; lean_object* v___x_1252_; 
v_a_1251_ = lean_ctor_get(v_a_1245_, 0);
lean_inc(v_a_1251_);
lean_dec_ref_known(v_a_1245_, 1);
v___x_1252_ = lp_leanfran_x2dcpp_Leanfran_Module_runJobs___redArg(v_l_1217_, v_parsed_1218_, v_a_1251_);
return v___x_1252_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___redArg___boxed(lean_object* v_l_1253_, lean_object* v_parsed_1254_, lean_object* v_a_1255_){
_start:
{
lean_object* v_res_1256_; 
v_res_1256_ = lp_leanfran_x2dcpp_Leanfran_Module_run___redArg(v_l_1253_, v_parsed_1254_);
return v_res_1256_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run(lean_object* v_00_u03b1_1257_, lean_object* v_l_1258_, lean_object* v_parsed_1259_){
_start:
{
lean_object* v___x_1261_; 
v___x_1261_ = lp_leanfran_x2dcpp_Leanfran_Module_run___redArg(v_l_1258_, v_parsed_1259_);
return v___x_1261_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_run___boxed(lean_object* v_00_u03b1_1262_, lean_object* v_l_1263_, lean_object* v_parsed_1264_, lean_object* v_a_1265_){
_start:
{
lean_object* v_res_1266_; 
v_res_1266_ = lp_leanfran_x2dcpp_Leanfran_Module_run(v_00_u03b1_1262_, v_l_1263_, v_parsed_1264_);
return v_res_1266_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_command___redArg(lean_object* v_l_1268_){
_start:
{
lean_object* v_summary_1269_; lean_object* v_details_1270_; lean_object* v___x_1271_; lean_object* v___x_1272_; lean_object* v___x_1273_; lean_object* v___x_1274_; 
v_summary_1269_ = lean_ctor_get(v_l_1268_, 1);
lean_inc_ref(v_summary_1269_);
v_details_1270_ = lean_ctor_get(v_l_1268_, 8);
lean_inc_ref(v_details_1270_);
v___x_1271_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_command___redArg___closed__0));
lean_inc_ref(v_l_1268_);
v___x_1272_ = lp_leanfran_x2dcpp_Leanfran_Module_Language_options___redArg(v_l_1268_);
v___x_1273_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Module_run___boxed), 4, 2);
lean_closure_set(v___x_1273_, 0, lean_box(0));
lean_closure_set(v___x_1273_, 1, v_l_1268_);
v___x_1274_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_1274_, 0, v___x_1271_);
lean_ctor_set(v___x_1274_, 1, v_summary_1269_);
lean_ctor_set(v___x_1274_, 2, v___x_1272_);
lean_ctor_set(v___x_1274_, 3, v_details_1270_);
lean_ctor_set(v___x_1274_, 4, v___x_1273_);
return v___x_1274_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_command(lean_object* v_00_u03b1_1275_, lean_object* v_l_1276_){
_start:
{
lean_object* v___x_1277_; 
v___x_1277_ = lp_leanfran_x2dcpp_Leanfran_Module_command___redArg(v_l_1276_);
return v___x_1277_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_CoreM(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Job(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_SearchPath(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Summary(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Run(uint8_t builtin) {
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
res = initialize_Lean_CoreM(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_Job(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_SearchPath(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_Summary(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1 = _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__1);
lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2 = _init_lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2();
lean_mark_persistent(lp_leanfran_x2dcpp___private_Leanfran_Module_Run_0__Leanfran_Module_batchJobs___redArg___boxed__const__2);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
