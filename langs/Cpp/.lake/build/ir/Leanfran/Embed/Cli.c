// Lean compiler output
// Module: Leanfran.Embed.Cli
// Imports: public import Init public meta import Init public import Leanfran.Embed.Theorems public import Leanfran.Cli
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
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256Missing();
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(lean_object*, uint8_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(lean_object*, lean_object*);
extern lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_lockName;
extern lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName;
size_t lean_array_size(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Settings_inputs(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Settings_proofInputs(lean_object*, lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Sync_sync(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(uint8_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_readLock(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_Lock_section_x3f(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text(lean_object*);
lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_writeLock(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_functionStatus(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(lean_object*, size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(uint8_t);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status(lean_object*, lean_object*, lean_object*, uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__8(lean_object*, lean_object*, size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lean_io_app_path();
lean_object* lean_io_getenv(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "status"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "changed"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "file"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "block"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "id"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "label"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "stale"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "blocks"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "theorems"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "functions"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__4_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*4 + 0, .m_other = 4, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*4 + 0, .m_other = 4, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__7_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__9_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand(lean_object*, lean_object*, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___lam__0(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0(uint8_t, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 47, .m_capacity = 47, .m_length = 46, .m_data = "theorems of the Lean blocks did not pass check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand(lean_object*, lean_object*, uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0(uint8_t, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "--dir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--verbose"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = ".leanfran/lock"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static size_t lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ".leanfran"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "LAKE"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "workspace"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lake"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--require"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__10_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "<dir>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "The project directory."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__2_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "<value>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "Print the full output of lake."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__5_value),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "proved"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 95, .m_capacity = 95, .m_length = 94, .m_data = "Exit with 1 unless the theorems of every Lean block and every function in the lock are proved."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__9_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__10_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__9_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "text"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__11_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__12_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = "The form of the rows."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__12_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__14_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "sync"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 49, .m_capacity = 49, .m_length = 48, .m_data = "Generate code for the Lean blocks of the project"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__17_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__18_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 100, .m_capacity = 100, .m_length = 99, .m_data = "Sync, then check the theorems of the blocks and the obligations of the functions and write the lock"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__19_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 79, .m_capacity = 79, .m_length = 78, .m_data = "Report out-of-date blocks and the proof status of the blocks and the functions"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__23 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__23_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commands(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "unknown command '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___redArg(lean_object* v_action_1_){
_start:
{
lean_object* v___x_3_; 
v___x_3_ = lean_apply_1(v_action_1_, lean_box(0));
return v___x_3_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___redArg___boxed(lean_object* v_action_4_, lean_object* v_a_5_){
_start:
{
lean_object* v_res_6_; 
v_res_6_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___redArg(v_action_4_);
return v_res_6_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO(lean_object* v_00_u03b1_7_, lean_object* v_action_8_){
_start:
{
lean_object* v___x_10_; 
v___x_10_ = lean_apply_1(v_action_8_, lean_box(0));
return v___x_10_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO___boxed(lean_object* v_00_u03b1_11_, lean_object* v_action_12_, lean_object* v_a_13_){
_start:
{
lean_object* v_res_14_; 
v_res_14_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_ofIO(v_00_u03b1_11_, v_action_12_);
return v_res_14_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0(lean_object* v_backend_15_, lean_object* v___x_16_, lean_object* v_as_17_, size_t v_i_18_, size_t v_stop_19_, lean_object* v_b_20_){
_start:
{
lean_object* v_a_23_; uint8_t v___x_27_; 
v___x_27_ = lean_usize_dec_eq(v_i_18_, v_stop_19_);
if (v___x_27_ == 0)
{
lean_object* v___x_28_; lean_object* v___x_29_; 
v___x_28_ = lean_array_uget_borrowed(v_as_17_, v_i_18_);
lean_inc(v___x_28_);
lean_inc_ref(v___x_16_);
lean_inc_ref(v_backend_15_);
v___x_29_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(v_backend_15_, v___x_16_, v___x_28_);
if (lean_obj_tag(v___x_29_) == 0)
{
lean_object* v_a_30_; uint8_t v___x_31_; 
v_a_30_ = lean_ctor_get(v___x_29_, 0);
lean_inc(v_a_30_);
lean_dec_ref_known(v___x_29_, 1);
v___x_31_ = lean_unbox(v_a_30_);
lean_dec(v_a_30_);
if (v___x_31_ == 0)
{
v_a_23_ = v_b_20_;
goto v___jp_22_;
}
else
{
lean_object* v___x_32_; 
lean_inc(v___x_28_);
v___x_32_ = lean_array_push(v_b_20_, v___x_28_);
v_a_23_ = v___x_32_;
goto v___jp_22_;
}
}
else
{
lean_object* v_a_33_; lean_object* v___x_35_; uint8_t v_isShared_36_; uint8_t v_isSharedCheck_40_; 
lean_dec_ref(v_b_20_);
lean_dec_ref(v___x_16_);
lean_dec_ref(v_backend_15_);
v_a_33_ = lean_ctor_get(v___x_29_, 0);
v_isSharedCheck_40_ = !lean_is_exclusive(v___x_29_);
if (v_isSharedCheck_40_ == 0)
{
v___x_35_ = v___x_29_;
v_isShared_36_ = v_isSharedCheck_40_;
goto v_resetjp_34_;
}
else
{
lean_inc(v_a_33_);
lean_dec(v___x_29_);
v___x_35_ = lean_box(0);
v_isShared_36_ = v_isSharedCheck_40_;
goto v_resetjp_34_;
}
v_resetjp_34_:
{
lean_object* v___x_38_; 
if (v_isShared_36_ == 0)
{
v___x_38_ = v___x_35_;
goto v_reusejp_37_;
}
else
{
lean_object* v_reuseFailAlloc_39_; 
v_reuseFailAlloc_39_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_39_, 0, v_a_33_);
v___x_38_ = v_reuseFailAlloc_39_;
goto v_reusejp_37_;
}
v_reusejp_37_:
{
return v___x_38_;
}
}
}
}
else
{
lean_object* v___x_41_; 
lean_dec_ref(v___x_16_);
lean_dec_ref(v_backend_15_);
v___x_41_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_41_, 0, v_b_20_);
return v___x_41_;
}
v___jp_22_:
{
size_t v___x_24_; size_t v___x_25_; 
v___x_24_ = ((size_t)1ULL);
v___x_25_ = lean_usize_add(v_i_18_, v___x_24_);
v_i_18_ = v___x_25_;
v_b_20_ = v_a_23_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0___boxed(lean_object* v_backend_42_, lean_object* v___x_43_, lean_object* v_as_44_, lean_object* v_i_45_, lean_object* v_stop_46_, lean_object* v_b_47_, lean_object* v___y_48_){
_start:
{
size_t v_i_boxed_49_; size_t v_stop_boxed_50_; lean_object* v_res_51_; 
v_i_boxed_49_ = lean_unbox_usize(v_i_45_);
lean_dec(v_i_45_);
v_stop_boxed_50_ = lean_unbox_usize(v_stop_46_);
lean_dec(v_stop_46_);
v_res_51_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0(v_backend_42_, v___x_43_, v_as_44_, v_i_boxed_49_, v_stop_boxed_50_, v_b_47_);
lean_dec_ref(v_as_44_);
return v_res_51_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(lean_object* v_backend_54_, lean_object* v_ctx_55_){
_start:
{
lean_object* v_scan_57_; lean_object* v___x_58_; 
v_scan_57_ = lean_ctor_get(v_backend_54_, 5);
lean_inc_ref(v_scan_57_);
lean_inc_ref(v_ctx_55_);
v___x_58_ = lean_apply_2(v_scan_57_, v_ctx_55_, lean_box(0));
if (lean_obj_tag(v___x_58_) == 0)
{
lean_object* v_a_59_; 
v_a_59_ = lean_ctor_get(v___x_58_, 0);
lean_inc(v_a_59_);
if (lean_obj_tag(v_a_59_) == 0)
{
lean_dec_ref_known(v_a_59_, 1);
lean_dec_ref(v_ctx_55_);
lean_dec_ref(v_backend_54_);
return v___x_58_;
}
else
{
lean_object* v_a_60_; lean_object* v___x_62_; uint8_t v_isShared_63_; uint8_t v_isSharedCheck_170_; 
lean_dec_ref_known(v___x_58_, 1);
v_a_60_ = lean_ctor_get(v_a_59_, 0);
v_isSharedCheck_170_ = !lean_is_exclusive(v_a_59_);
if (v_isSharedCheck_170_ == 0)
{
v___x_62_ = v_a_59_;
v_isShared_63_ = v_isSharedCheck_170_;
goto v_resetjp_61_;
}
else
{
lean_inc(v_a_60_);
lean_dec(v_a_59_);
v___x_62_ = lean_box(0);
v_isShared_63_ = v_isSharedCheck_170_;
goto v_resetjp_61_;
}
v_resetjp_61_:
{
lean_object* v_settings_64_; lean_object* v_fst_65_; lean_object* v_snd_66_; lean_object* v___x_68_; uint8_t v_isShared_69_; uint8_t v_isSharedCheck_169_; 
v_settings_64_ = lean_ctor_get(v_ctx_55_, 7);
lean_inc_ref(v_settings_64_);
v_fst_65_ = lean_ctor_get(v_a_60_, 0);
v_snd_66_ = lean_ctor_get(v_a_60_, 1);
v_isSharedCheck_169_ = !lean_is_exclusive(v_a_60_);
if (v_isSharedCheck_169_ == 0)
{
v___x_68_ = v_a_60_;
v_isShared_69_ = v_isSharedCheck_169_;
goto v_resetjp_67_;
}
else
{
lean_inc(v_snd_66_);
lean_inc(v_fst_65_);
lean_dec(v_a_60_);
v___x_68_ = lean_box(0);
v_isShared_69_ = v_isSharedCheck_169_;
goto v_resetjp_67_;
}
v_resetjp_67_:
{
lean_object* v_root_70_; lean_object* v_require_71_; lean_object* v___x_72_; 
v_root_70_ = lean_ctor_get(v_ctx_55_, 1);
lean_inc_ref_n(v_root_70_, 2);
lean_dec_ref(v_ctx_55_);
v_require_71_ = lean_ctor_get(v_settings_64_, 1);
lean_inc_ref(v_require_71_);
v___x_72_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages(v_root_70_, v_require_71_);
if (lean_obj_tag(v___x_72_) == 0)
{
lean_object* v_a_73_; lean_object* v_scope_74_; lean_object* v_require_75_; lean_object* v_inputs_76_; lean_object* v_blocks_77_; lean_object* v_workspace_78_; lean_object* v_files_79_; lean_object* v_stray_80_; lean_object* v_functions_81_; lean_object* v_functionsError_82_; lean_object* v_proofInputs_83_; lean_object* v_data_84_; lean_object* v___x_86_; uint8_t v_isShared_87_; uint8_t v_isSharedCheck_159_; 
v_a_73_ = lean_ctor_get(v___x_72_, 0);
lean_inc(v_a_73_);
lean_dec_ref_known(v___x_72_, 1);
v_scope_74_ = lean_ctor_get(v_fst_65_, 0);
v_require_75_ = lean_ctor_get(v_fst_65_, 1);
v_inputs_76_ = lean_ctor_get(v_fst_65_, 2);
v_blocks_77_ = lean_ctor_get(v_fst_65_, 3);
v_workspace_78_ = lean_ctor_get(v_fst_65_, 4);
v_files_79_ = lean_ctor_get(v_fst_65_, 5);
v_stray_80_ = lean_ctor_get(v_fst_65_, 6);
v_functions_81_ = lean_ctor_get(v_fst_65_, 7);
v_functionsError_82_ = lean_ctor_get(v_fst_65_, 8);
v_proofInputs_83_ = lean_ctor_get(v_fst_65_, 9);
v_data_84_ = lean_ctor_get(v_fst_65_, 11);
v_isSharedCheck_159_ = !lean_is_exclusive(v_fst_65_);
if (v_isSharedCheck_159_ == 0)
{
lean_object* v_unused_160_; 
v_unused_160_ = lean_ctor_get(v_fst_65_, 10);
lean_dec(v_unused_160_);
v___x_86_ = v_fst_65_;
v_isShared_87_ = v_isSharedCheck_159_;
goto v_resetjp_85_;
}
else
{
lean_inc(v_data_84_);
lean_inc(v_proofInputs_83_);
lean_inc(v_functionsError_82_);
lean_inc(v_functions_81_);
lean_inc(v_stray_80_);
lean_inc(v_files_79_);
lean_inc(v_workspace_78_);
lean_inc(v_blocks_77_);
lean_inc(v_inputs_76_);
lean_inc(v_require_75_);
lean_inc(v_scope_74_);
lean_dec(v_fst_65_);
v___x_86_ = lean_box(0);
v_isShared_87_ = v_isSharedCheck_159_;
goto v_resetjp_85_;
}
v_resetjp_85_:
{
lean_object* v_a_89_; lean_object* v___y_138_; lean_object* v___x_148_; lean_object* v___x_149_; lean_object* v___x_150_; uint8_t v___x_151_; 
v___x_148_ = lean_unsigned_to_nat(0u);
v___x_149_ = lean_array_get_size(v_stray_80_);
v___x_150_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___closed__0));
v___x_151_ = lean_nat_dec_lt(v___x_148_, v___x_149_);
if (v___x_151_ == 0)
{
lean_dec_ref(v_stray_80_);
lean_dec_ref(v_root_70_);
lean_dec_ref(v_backend_54_);
v_a_89_ = v___x_150_;
goto v___jp_88_;
}
else
{
uint8_t v___x_152_; 
v___x_152_ = lean_nat_dec_le(v___x_149_, v___x_149_);
if (v___x_152_ == 0)
{
if (v___x_151_ == 0)
{
lean_dec_ref(v_stray_80_);
lean_dec_ref(v_root_70_);
lean_dec_ref(v_backend_54_);
v_a_89_ = v___x_150_;
goto v___jp_88_;
}
else
{
size_t v___x_153_; size_t v___x_154_; lean_object* v___x_155_; 
v___x_153_ = ((size_t)0ULL);
v___x_154_ = lean_usize_of_nat(v___x_149_);
v___x_155_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0(v_backend_54_, v_root_70_, v_stray_80_, v___x_153_, v___x_154_, v___x_150_);
lean_dec_ref(v_stray_80_);
v___y_138_ = v___x_155_;
goto v___jp_137_;
}
}
else
{
size_t v___x_156_; size_t v___x_157_; lean_object* v___x_158_; 
v___x_156_ = ((size_t)0ULL);
v___x_157_ = lean_usize_of_nat(v___x_149_);
v___x_158_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject_spec__0(v_backend_54_, v_root_70_, v_stray_80_, v___x_156_, v___x_157_, v___x_150_);
lean_dec_ref(v_stray_80_);
v___y_138_ = v___x_158_;
goto v___jp_137_;
}
}
v___jp_88_:
{
lean_object* v___x_90_; 
lean_inc_ref(v_inputs_76_);
lean_inc(v_a_73_);
lean_inc_ref(v_settings_64_);
v___x_90_ = lp_leanfran_x2dcpp_Leanfran_Embed_Settings_inputs(v_settings_64_, v_a_73_, v_inputs_76_);
if (lean_obj_tag(v___x_90_) == 0)
{
lean_object* v_a_91_; lean_object* v___x_92_; 
v_a_91_ = lean_ctor_get(v___x_90_, 0);
lean_inc(v_a_91_);
lean_dec_ref_known(v___x_90_, 1);
lean_inc(v_a_73_);
lean_inc_ref(v_settings_64_);
v___x_92_ = lp_leanfran_x2dcpp_Leanfran_Embed_Settings_proofInputs(v_settings_64_, v_a_73_, v_proofInputs_83_);
if (lean_obj_tag(v___x_92_) == 0)
{
lean_object* v_a_93_; lean_object* v___x_94_; 
v_a_93_ = lean_ctor_get(v___x_92_, 0);
lean_inc(v_a_93_);
lean_dec_ref_known(v___x_92_, 1);
v___x_94_ = lp_leanfran_x2dcpp_Leanfran_Embed_Settings_proofInputs(v_settings_64_, v_a_73_, v_inputs_76_);
if (lean_obj_tag(v___x_94_) == 0)
{
lean_object* v_a_95_; lean_object* v___x_97_; uint8_t v_isShared_98_; uint8_t v_isSharedCheck_112_; 
v_a_95_ = lean_ctor_get(v___x_94_, 0);
v_isSharedCheck_112_ = !lean_is_exclusive(v___x_94_);
if (v_isSharedCheck_112_ == 0)
{
v___x_97_ = v___x_94_;
v_isShared_98_ = v_isSharedCheck_112_;
goto v_resetjp_96_;
}
else
{
lean_inc(v_a_95_);
lean_dec(v___x_94_);
v___x_97_ = lean_box(0);
v_isShared_98_ = v_isSharedCheck_112_;
goto v_resetjp_96_;
}
v_resetjp_96_:
{
lean_object* v___x_99_; lean_object* v___x_101_; 
v___x_99_ = l_Array_append___redArg(v_require_71_, v_require_75_);
lean_dec_ref(v_require_75_);
if (v_isShared_87_ == 0)
{
lean_ctor_set(v___x_86_, 10, v_a_95_);
lean_ctor_set(v___x_86_, 9, v_a_93_);
lean_ctor_set(v___x_86_, 6, v_a_89_);
lean_ctor_set(v___x_86_, 2, v_a_91_);
lean_ctor_set(v___x_86_, 1, v___x_99_);
v___x_101_ = v___x_86_;
goto v_reusejp_100_;
}
else
{
lean_object* v_reuseFailAlloc_111_; 
v_reuseFailAlloc_111_ = lean_alloc_ctor(0, 12, 0);
lean_ctor_set(v_reuseFailAlloc_111_, 0, v_scope_74_);
lean_ctor_set(v_reuseFailAlloc_111_, 1, v___x_99_);
lean_ctor_set(v_reuseFailAlloc_111_, 2, v_a_91_);
lean_ctor_set(v_reuseFailAlloc_111_, 3, v_blocks_77_);
lean_ctor_set(v_reuseFailAlloc_111_, 4, v_workspace_78_);
lean_ctor_set(v_reuseFailAlloc_111_, 5, v_files_79_);
lean_ctor_set(v_reuseFailAlloc_111_, 6, v_a_89_);
lean_ctor_set(v_reuseFailAlloc_111_, 7, v_functions_81_);
lean_ctor_set(v_reuseFailAlloc_111_, 8, v_functionsError_82_);
lean_ctor_set(v_reuseFailAlloc_111_, 9, v_a_93_);
lean_ctor_set(v_reuseFailAlloc_111_, 10, v_a_95_);
lean_ctor_set(v_reuseFailAlloc_111_, 11, v_data_84_);
v___x_101_ = v_reuseFailAlloc_111_;
goto v_reusejp_100_;
}
v_reusejp_100_:
{
lean_object* v___x_103_; 
if (v_isShared_69_ == 0)
{
lean_ctor_set(v___x_68_, 0, v___x_101_);
v___x_103_ = v___x_68_;
goto v_reusejp_102_;
}
else
{
lean_object* v_reuseFailAlloc_110_; 
v_reuseFailAlloc_110_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_110_, 0, v___x_101_);
lean_ctor_set(v_reuseFailAlloc_110_, 1, v_snd_66_);
v___x_103_ = v_reuseFailAlloc_110_;
goto v_reusejp_102_;
}
v_reusejp_102_:
{
lean_object* v___x_105_; 
if (v_isShared_63_ == 0)
{
lean_ctor_set(v___x_62_, 0, v___x_103_);
v___x_105_ = v___x_62_;
goto v_reusejp_104_;
}
else
{
lean_object* v_reuseFailAlloc_109_; 
v_reuseFailAlloc_109_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_109_, 0, v___x_103_);
v___x_105_ = v_reuseFailAlloc_109_;
goto v_reusejp_104_;
}
v_reusejp_104_:
{
lean_object* v___x_107_; 
if (v_isShared_98_ == 0)
{
lean_ctor_set(v___x_97_, 0, v___x_105_);
v___x_107_ = v___x_97_;
goto v_reusejp_106_;
}
else
{
lean_object* v_reuseFailAlloc_108_; 
v_reuseFailAlloc_108_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_108_, 0, v___x_105_);
v___x_107_ = v_reuseFailAlloc_108_;
goto v_reusejp_106_;
}
v_reusejp_106_:
{
return v___x_107_;
}
}
}
}
}
}
else
{
lean_object* v_a_113_; lean_object* v___x_115_; uint8_t v_isShared_116_; uint8_t v_isSharedCheck_120_; 
lean_dec(v_a_93_);
lean_dec(v_a_91_);
lean_dec_ref(v_a_89_);
lean_del_object(v___x_86_);
lean_dec(v_data_84_);
lean_dec(v_functionsError_82_);
lean_dec_ref(v_functions_81_);
lean_dec_ref(v_files_79_);
lean_dec_ref(v_workspace_78_);
lean_dec_ref(v_blocks_77_);
lean_dec_ref(v_require_75_);
lean_dec_ref(v_scope_74_);
lean_dec_ref(v_require_71_);
lean_del_object(v___x_68_);
lean_dec(v_snd_66_);
lean_del_object(v___x_62_);
v_a_113_ = lean_ctor_get(v___x_94_, 0);
v_isSharedCheck_120_ = !lean_is_exclusive(v___x_94_);
if (v_isSharedCheck_120_ == 0)
{
v___x_115_ = v___x_94_;
v_isShared_116_ = v_isSharedCheck_120_;
goto v_resetjp_114_;
}
else
{
lean_inc(v_a_113_);
lean_dec(v___x_94_);
v___x_115_ = lean_box(0);
v_isShared_116_ = v_isSharedCheck_120_;
goto v_resetjp_114_;
}
v_resetjp_114_:
{
lean_object* v___x_118_; 
if (v_isShared_116_ == 0)
{
v___x_118_ = v___x_115_;
goto v_reusejp_117_;
}
else
{
lean_object* v_reuseFailAlloc_119_; 
v_reuseFailAlloc_119_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_119_, 0, v_a_113_);
v___x_118_ = v_reuseFailAlloc_119_;
goto v_reusejp_117_;
}
v_reusejp_117_:
{
return v___x_118_;
}
}
}
}
else
{
lean_object* v_a_121_; lean_object* v___x_123_; uint8_t v_isShared_124_; uint8_t v_isSharedCheck_128_; 
lean_dec(v_a_91_);
lean_dec_ref(v_a_89_);
lean_del_object(v___x_86_);
lean_dec(v_data_84_);
lean_dec(v_functionsError_82_);
lean_dec_ref(v_functions_81_);
lean_dec_ref(v_files_79_);
lean_dec_ref(v_workspace_78_);
lean_dec_ref(v_blocks_77_);
lean_dec_ref(v_inputs_76_);
lean_dec_ref(v_require_75_);
lean_dec_ref(v_scope_74_);
lean_dec(v_a_73_);
lean_dec_ref(v_require_71_);
lean_del_object(v___x_68_);
lean_dec(v_snd_66_);
lean_dec_ref(v_settings_64_);
lean_del_object(v___x_62_);
v_a_121_ = lean_ctor_get(v___x_92_, 0);
v_isSharedCheck_128_ = !lean_is_exclusive(v___x_92_);
if (v_isSharedCheck_128_ == 0)
{
v___x_123_ = v___x_92_;
v_isShared_124_ = v_isSharedCheck_128_;
goto v_resetjp_122_;
}
else
{
lean_inc(v_a_121_);
lean_dec(v___x_92_);
v___x_123_ = lean_box(0);
v_isShared_124_ = v_isSharedCheck_128_;
goto v_resetjp_122_;
}
v_resetjp_122_:
{
lean_object* v___x_126_; 
if (v_isShared_124_ == 0)
{
v___x_126_ = v___x_123_;
goto v_reusejp_125_;
}
else
{
lean_object* v_reuseFailAlloc_127_; 
v_reuseFailAlloc_127_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_127_, 0, v_a_121_);
v___x_126_ = v_reuseFailAlloc_127_;
goto v_reusejp_125_;
}
v_reusejp_125_:
{
return v___x_126_;
}
}
}
}
else
{
lean_object* v_a_129_; lean_object* v___x_131_; uint8_t v_isShared_132_; uint8_t v_isSharedCheck_136_; 
lean_dec_ref(v_a_89_);
lean_del_object(v___x_86_);
lean_dec(v_data_84_);
lean_dec_ref(v_proofInputs_83_);
lean_dec(v_functionsError_82_);
lean_dec_ref(v_functions_81_);
lean_dec_ref(v_files_79_);
lean_dec_ref(v_workspace_78_);
lean_dec_ref(v_blocks_77_);
lean_dec_ref(v_inputs_76_);
lean_dec_ref(v_require_75_);
lean_dec_ref(v_scope_74_);
lean_dec(v_a_73_);
lean_dec_ref(v_require_71_);
lean_del_object(v___x_68_);
lean_dec(v_snd_66_);
lean_dec_ref(v_settings_64_);
lean_del_object(v___x_62_);
v_a_129_ = lean_ctor_get(v___x_90_, 0);
v_isSharedCheck_136_ = !lean_is_exclusive(v___x_90_);
if (v_isSharedCheck_136_ == 0)
{
v___x_131_ = v___x_90_;
v_isShared_132_ = v_isSharedCheck_136_;
goto v_resetjp_130_;
}
else
{
lean_inc(v_a_129_);
lean_dec(v___x_90_);
v___x_131_ = lean_box(0);
v_isShared_132_ = v_isSharedCheck_136_;
goto v_resetjp_130_;
}
v_resetjp_130_:
{
lean_object* v___x_134_; 
if (v_isShared_132_ == 0)
{
v___x_134_ = v___x_131_;
goto v_reusejp_133_;
}
else
{
lean_object* v_reuseFailAlloc_135_; 
v_reuseFailAlloc_135_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_135_, 0, v_a_129_);
v___x_134_ = v_reuseFailAlloc_135_;
goto v_reusejp_133_;
}
v_reusejp_133_:
{
return v___x_134_;
}
}
}
}
v___jp_137_:
{
if (lean_obj_tag(v___y_138_) == 0)
{
lean_object* v_a_139_; 
v_a_139_ = lean_ctor_get(v___y_138_, 0);
lean_inc(v_a_139_);
lean_dec_ref_known(v___y_138_, 1);
v_a_89_ = v_a_139_;
goto v___jp_88_;
}
else
{
lean_object* v_a_140_; lean_object* v___x_142_; uint8_t v_isShared_143_; uint8_t v_isSharedCheck_147_; 
lean_del_object(v___x_86_);
lean_dec(v_data_84_);
lean_dec_ref(v_proofInputs_83_);
lean_dec(v_functionsError_82_);
lean_dec_ref(v_functions_81_);
lean_dec_ref(v_files_79_);
lean_dec_ref(v_workspace_78_);
lean_dec_ref(v_blocks_77_);
lean_dec_ref(v_inputs_76_);
lean_dec_ref(v_require_75_);
lean_dec_ref(v_scope_74_);
lean_dec(v_a_73_);
lean_dec_ref(v_require_71_);
lean_del_object(v___x_68_);
lean_dec(v_snd_66_);
lean_dec_ref(v_settings_64_);
lean_del_object(v___x_62_);
v_a_140_ = lean_ctor_get(v___y_138_, 0);
v_isSharedCheck_147_ = !lean_is_exclusive(v___y_138_);
if (v_isSharedCheck_147_ == 0)
{
v___x_142_ = v___y_138_;
v_isShared_143_ = v_isSharedCheck_147_;
goto v_resetjp_141_;
}
else
{
lean_inc(v_a_140_);
lean_dec(v___y_138_);
v___x_142_ = lean_box(0);
v_isShared_143_ = v_isSharedCheck_147_;
goto v_resetjp_141_;
}
v_resetjp_141_:
{
lean_object* v___x_145_; 
if (v_isShared_143_ == 0)
{
v___x_145_ = v___x_142_;
goto v_reusejp_144_;
}
else
{
lean_object* v_reuseFailAlloc_146_; 
v_reuseFailAlloc_146_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_146_, 0, v_a_140_);
v___x_145_ = v_reuseFailAlloc_146_;
goto v_reusejp_144_;
}
v_reusejp_144_:
{
return v___x_145_;
}
}
}
}
}
}
else
{
lean_object* v_a_161_; lean_object* v___x_163_; uint8_t v_isShared_164_; uint8_t v_isSharedCheck_168_; 
lean_dec_ref(v_require_71_);
lean_dec_ref(v_root_70_);
lean_del_object(v___x_68_);
lean_dec(v_snd_66_);
lean_dec(v_fst_65_);
lean_dec_ref(v_settings_64_);
lean_del_object(v___x_62_);
lean_dec_ref(v_backend_54_);
v_a_161_ = lean_ctor_get(v___x_72_, 0);
v_isSharedCheck_168_ = !lean_is_exclusive(v___x_72_);
if (v_isSharedCheck_168_ == 0)
{
v___x_163_ = v___x_72_;
v_isShared_164_ = v_isSharedCheck_168_;
goto v_resetjp_162_;
}
else
{
lean_inc(v_a_161_);
lean_dec(v___x_72_);
v___x_163_ = lean_box(0);
v_isShared_164_ = v_isSharedCheck_168_;
goto v_resetjp_162_;
}
v_resetjp_162_:
{
lean_object* v___x_166_; 
if (v_isShared_164_ == 0)
{
v___x_166_ = v___x_163_;
goto v_reusejp_165_;
}
else
{
lean_object* v_reuseFailAlloc_167_; 
v_reuseFailAlloc_167_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_167_, 0, v_a_161_);
v___x_166_ = v_reuseFailAlloc_167_;
goto v_reusejp_165_;
}
v_reusejp_165_:
{
return v___x_166_;
}
}
}
}
}
}
}
else
{
lean_dec_ref(v_ctx_55_);
lean_dec_ref(v_backend_54_);
return v___x_58_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___boxed(lean_object* v_backend_171_, lean_object* v_ctx_172_, lean_object* v_a_173_){
_start:
{
lean_object* v_res_174_; 
v_res_174_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(v_backend_171_, v_ctx_172_);
return v_res_174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports(lean_object* v_backend_175_, lean_object* v_ctx_176_, lean_object* v_scan_177_, lean_object* v_saved_178_){
_start:
{
lean_object* v_root_180_; lean_object* v___x_181_; 
v_root_180_ = lean_ctor_get(v_ctx_176_, 1);
lean_inc_ref(v_root_180_);
lean_dec_ref(v_ctx_176_);
lean_inc_ref(v_scan_177_);
lean_inc_ref(v_backend_175_);
v___x_181_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied(v_backend_175_, v_root_180_, v_scan_177_, v_saved_178_);
if (lean_obj_tag(v___x_181_) == 0)
{
lean_object* v_a_182_; lean_object* v_blocks_183_; lean_object* v___x_184_; lean_object* v___x_185_; lean_object* v___y_187_; lean_object* v___y_188_; lean_object* v___x_191_; uint8_t v___x_192_; 
v_a_182_ = lean_ctor_get(v___x_181_, 0);
lean_inc(v_a_182_);
lean_dec_ref_known(v___x_181_, 1);
v_blocks_183_ = lean_ctor_get(v_scan_177_, 3);
v___x_184_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules(v_backend_175_, v_scan_177_, v_a_182_);
lean_dec(v_a_182_);
v___x_185_ = lean_array_get_size(v_blocks_183_);
v___x_191_ = lean_unsigned_to_nat(0u);
v___x_192_ = lean_nat_dec_eq(v___x_185_, v___x_191_);
if (v___x_192_ == 0)
{
lean_object* v___x_193_; lean_object* v___x_194_; lean_object* v___y_196_; uint8_t v___x_198_; 
v___x_193_ = lean_unsigned_to_nat(1u);
v___x_194_ = lean_nat_sub(v___x_185_, v___x_193_);
v___x_198_ = lean_nat_dec_le(v___x_191_, v___x_194_);
if (v___x_198_ == 0)
{
lean_inc(v___x_194_);
v___y_196_ = v___x_194_;
goto v___jp_195_;
}
else
{
v___y_196_ = v___x_191_;
goto v___jp_195_;
}
v___jp_195_:
{
uint8_t v___x_197_; 
v___x_197_ = lean_nat_dec_le(v___y_196_, v___x_194_);
if (v___x_197_ == 0)
{
lean_dec(v___x_194_);
lean_inc(v___y_196_);
v___y_187_ = v___y_196_;
v___y_188_ = v___y_196_;
goto v___jp_186_;
}
else
{
v___y_187_ = v___y_196_;
v___y_188_ = v___x_194_;
goto v___jp_186_;
}
}
}
else
{
lean_object* v___x_199_; 
lean_inc_ref(v_blocks_183_);
v___x_199_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(v_scan_177_, v___x_184_, v_blocks_183_);
lean_dec_ref(v___x_184_);
lean_dec_ref(v_scan_177_);
return v___x_199_;
}
v___jp_186_:
{
lean_object* v___x_189_; lean_object* v___x_190_; 
lean_inc_ref(v_blocks_183_);
v___x_189_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(v___x_185_, v_blocks_183_, v___y_187_, v___y_188_);
lean_dec(v___y_188_);
v___x_190_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(v_scan_177_, v___x_184_, v___x_189_);
lean_dec_ref(v___x_184_);
lean_dec_ref(v_scan_177_);
return v___x_190_;
}
}
else
{
lean_object* v_a_200_; lean_object* v___x_202_; uint8_t v_isShared_203_; uint8_t v_isSharedCheck_207_; 
lean_dec_ref(v_scan_177_);
lean_dec_ref(v_backend_175_);
v_a_200_ = lean_ctor_get(v___x_181_, 0);
v_isSharedCheck_207_ = !lean_is_exclusive(v___x_181_);
if (v_isSharedCheck_207_ == 0)
{
v___x_202_ = v___x_181_;
v_isShared_203_ = v_isSharedCheck_207_;
goto v_resetjp_201_;
}
else
{
lean_inc(v_a_200_);
lean_dec(v___x_181_);
v___x_202_ = lean_box(0);
v_isShared_203_ = v_isSharedCheck_207_;
goto v_resetjp_201_;
}
v_resetjp_201_:
{
lean_object* v___x_205_; 
if (v_isShared_203_ == 0)
{
v___x_205_ = v___x_202_;
goto v_reusejp_204_;
}
else
{
lean_object* v_reuseFailAlloc_206_; 
v_reuseFailAlloc_206_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_206_, 0, v_a_200_);
v___x_205_ = v_reuseFailAlloc_206_;
goto v_reusejp_204_;
}
v_reusejp_204_:
{
return v___x_205_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports___boxed(lean_object* v_backend_208_, lean_object* v_ctx_209_, lean_object* v_scan_210_, lean_object* v_saved_211_, lean_object* v_a_212_){
_start:
{
lean_object* v_res_213_; 
v_res_213_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports(v_backend_208_, v_ctx_209_, v_scan_210_, v_saved_211_);
lean_dec_ref(v_saved_211_);
return v_res_213_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg(lean_object* v_xs_214_, lean_object* v_ys_215_, lean_object* v_x_216_){
_start:
{
lean_object* v_zero_217_; uint8_t v_isZero_218_; 
v_zero_217_ = lean_unsigned_to_nat(0u);
v_isZero_218_ = lean_nat_dec_eq(v_x_216_, v_zero_217_);
if (v_isZero_218_ == 1)
{
lean_dec(v_x_216_);
return v_isZero_218_;
}
else
{
lean_object* v_one_219_; lean_object* v_n_220_; lean_object* v___x_221_; lean_object* v_fst_222_; lean_object* v_snd_223_; lean_object* v___x_224_; lean_object* v_fst_225_; lean_object* v_snd_226_; uint8_t v___x_227_; 
v_one_219_ = lean_unsigned_to_nat(1u);
v_n_220_ = lean_nat_sub(v_x_216_, v_one_219_);
lean_dec(v_x_216_);
v___x_221_ = lean_array_fget_borrowed(v_xs_214_, v_n_220_);
v_fst_222_ = lean_ctor_get(v___x_221_, 0);
v_snd_223_ = lean_ctor_get(v___x_221_, 1);
v___x_224_ = lean_array_fget_borrowed(v_ys_215_, v_n_220_);
v_fst_225_ = lean_ctor_get(v___x_224_, 0);
v_snd_226_ = lean_ctor_get(v___x_224_, 1);
v___x_227_ = lean_string_dec_eq(v_fst_222_, v_fst_225_);
if (v___x_227_ == 0)
{
lean_dec(v_n_220_);
return v___x_227_;
}
else
{
uint8_t v___x_228_; 
v___x_228_ = lean_string_dec_eq(v_snd_223_, v_snd_226_);
if (v___x_228_ == 0)
{
lean_dec(v_n_220_);
return v___x_228_;
}
else
{
v_x_216_ = v_n_220_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg___boxed(lean_object* v_xs_230_, lean_object* v_ys_231_, lean_object* v_x_232_){
_start:
{
uint8_t v_res_233_; lean_object* v_r_234_; 
v_res_233_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg(v_xs_230_, v_ys_231_, v_x_232_);
lean_dec_ref(v_ys_231_);
lean_dec_ref(v_xs_230_);
v_r_234_ = lean_box(v_res_233_);
return v_r_234_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0(lean_object* v_fst_235_, lean_object* v_as_236_, size_t v_i_237_, size_t v_stop_238_){
_start:
{
uint8_t v___x_239_; 
v___x_239_ = lean_usize_dec_eq(v_i_237_, v_stop_238_);
if (v___x_239_ == 0)
{
lean_object* v___x_240_; lean_object* v_fst_241_; uint8_t v___x_242_; 
v___x_240_ = lean_array_uget_borrowed(v_as_236_, v_i_237_);
v_fst_241_ = lean_ctor_get(v___x_240_, 0);
v___x_242_ = lean_string_dec_eq(v_fst_241_, v_fst_235_);
if (v___x_242_ == 0)
{
size_t v___x_243_; size_t v___x_244_; 
v___x_243_ = ((size_t)1ULL);
v___x_244_ = lean_usize_add(v_i_237_, v___x_243_);
v_i_237_ = v___x_244_;
goto _start;
}
else
{
return v___x_242_;
}
}
else
{
uint8_t v___x_246_; 
v___x_246_ = 0;
return v___x_246_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0___boxed(lean_object* v_fst_247_, lean_object* v_as_248_, lean_object* v_i_249_, lean_object* v_stop_250_){
_start:
{
size_t v_i_boxed_251_; size_t v_stop_boxed_252_; uint8_t v_res_253_; lean_object* v_r_254_; 
v_i_boxed_251_ = lean_unbox_usize(v_i_249_);
lean_dec(v_i_249_);
v_stop_boxed_252_ = lean_unbox_usize(v_stop_250_);
lean_dec(v_stop_250_);
v_res_253_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0(v_fst_247_, v_as_248_, v_i_boxed_251_, v_stop_boxed_252_);
lean_dec_ref(v_as_248_);
lean_dec_ref(v_fst_247_);
v_r_254_ = lean_box(v_res_253_);
return v_r_254_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2(lean_object* v_synced_255_, lean_object* v_as_256_, size_t v_i_257_, size_t v_stop_258_, lean_object* v_b_259_){
_start:
{
lean_object* v___y_261_; uint8_t v___x_265_; 
v___x_265_ = lean_usize_dec_eq(v_i_257_, v_stop_258_);
if (v___x_265_ == 0)
{
lean_object* v___x_266_; lean_object* v_fst_267_; lean_object* v_supports_268_; lean_object* v___x_269_; lean_object* v___x_270_; uint8_t v___x_271_; 
v___x_266_ = lean_array_uget_borrowed(v_as_256_, v_i_257_);
v_fst_267_ = lean_ctor_get(v___x_266_, 0);
v_supports_268_ = lean_ctor_get(v_synced_255_, 4);
v___x_269_ = lean_unsigned_to_nat(0u);
v___x_270_ = lean_array_get_size(v_supports_268_);
v___x_271_ = lean_nat_dec_lt(v___x_269_, v___x_270_);
if (v___x_271_ == 0)
{
v___y_261_ = v_b_259_;
goto v___jp_260_;
}
else
{
if (v___x_271_ == 0)
{
v___y_261_ = v_b_259_;
goto v___jp_260_;
}
else
{
size_t v___x_272_; size_t v___x_273_; uint8_t v___x_274_; 
v___x_272_ = ((size_t)0ULL);
v___x_273_ = lean_usize_of_nat(v___x_270_);
v___x_274_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__0(v_fst_267_, v_supports_268_, v___x_272_, v___x_273_);
if (v___x_274_ == 0)
{
v___y_261_ = v_b_259_;
goto v___jp_260_;
}
else
{
lean_object* v___x_275_; 
lean_inc(v___x_266_);
v___x_275_ = lean_array_push(v_b_259_, v___x_266_);
v___y_261_ = v___x_275_;
goto v___jp_260_;
}
}
}
}
else
{
return v_b_259_;
}
v___jp_260_:
{
size_t v___x_262_; size_t v___x_263_; 
v___x_262_ = ((size_t)1ULL);
v___x_263_ = lean_usize_add(v_i_257_, v___x_262_);
v_i_257_ = v___x_263_;
v_b_259_ = v___y_261_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2___boxed(lean_object* v_synced_276_, lean_object* v_as_277_, lean_object* v_i_278_, lean_object* v_stop_279_, lean_object* v_b_280_){
_start:
{
size_t v_i_boxed_281_; size_t v_stop_boxed_282_; lean_object* v_res_283_; 
v_i_boxed_281_ = lean_unbox_usize(v_i_278_);
lean_dec(v_i_278_);
v_stop_boxed_282_ = lean_unbox_usize(v_stop_279_);
lean_dec(v_stop_279_);
v_res_283_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2(v_synced_276_, v_as_277_, v_i_boxed_281_, v_stop_boxed_282_, v_b_280_);
lean_dec_ref(v_as_277_);
lean_dec_ref(v_synced_276_);
return v_res_283_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync(lean_object* v_backend_288_, lean_object* v_ctx_289_, lean_object* v_state_290_, lean_object* v_scan_291_, lean_object* v_saved_292_, lean_object* v_synced_293_, lean_object* v_translation_x3f_294_){
_start:
{
lean_object* v___x_296_; 
lean_inc_ref(v_scan_291_);
lean_inc_ref(v_ctx_289_);
lean_inc_ref(v_backend_288_);
v___x_296_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports(v_backend_288_, v_ctx_289_, v_scan_291_, v_saved_292_);
if (lean_obj_tag(v___x_296_) == 0)
{
lean_object* v_a_297_; lean_object* v___x_299_; uint8_t v_isShared_300_; uint8_t v_isSharedCheck_376_; 
v_a_297_ = lean_ctor_get(v___x_296_, 0);
v_isSharedCheck_376_ = !lean_is_exclusive(v___x_296_);
if (v_isSharedCheck_376_ == 0)
{
v___x_299_ = v___x_296_;
v_isShared_300_ = v_isSharedCheck_376_;
goto v_resetjp_298_;
}
else
{
lean_inc(v_a_297_);
lean_dec(v___x_296_);
v___x_299_ = lean_box(0);
v_isShared_300_ = v_isSharedCheck_376_;
goto v_resetjp_298_;
}
v_resetjp_298_:
{
lean_object* v___y_333_; lean_object* v___y_334_; lean_object* v___y_344_; lean_object* v___y_345_; lean_object* v___y_346_; lean_object* v___y_347_; lean_object* v___y_348_; lean_object* v___y_351_; lean_object* v___y_352_; lean_object* v___y_353_; lean_object* v___y_354_; lean_object* v___y_355_; lean_object* v___x_357_; lean_object* v___y_359_; lean_object* v___x_366_; lean_object* v___x_367_; uint8_t v___x_368_; 
v___x_357_ = lean_unsigned_to_nat(0u);
v___x_366_ = lean_array_get_size(v_a_297_);
v___x_367_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__1));
v___x_368_ = lean_nat_dec_lt(v___x_357_, v___x_366_);
if (v___x_368_ == 0)
{
lean_dec(v_a_297_);
v___y_359_ = v___x_367_;
goto v___jp_358_;
}
else
{
uint8_t v___x_369_; 
v___x_369_ = lean_nat_dec_le(v___x_366_, v___x_366_);
if (v___x_369_ == 0)
{
if (v___x_368_ == 0)
{
lean_dec(v_a_297_);
v___y_359_ = v___x_367_;
goto v___jp_358_;
}
else
{
size_t v___x_370_; size_t v___x_371_; lean_object* v___x_372_; 
v___x_370_ = ((size_t)0ULL);
v___x_371_ = lean_usize_of_nat(v___x_366_);
v___x_372_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2(v_synced_293_, v_a_297_, v___x_370_, v___x_371_, v___x_367_);
lean_dec(v_a_297_);
v___y_359_ = v___x_372_;
goto v___jp_358_;
}
}
else
{
size_t v___x_373_; size_t v___x_374_; lean_object* v___x_375_; 
v___x_373_ = ((size_t)0ULL);
v___x_374_ = lean_usize_of_nat(v___x_366_);
v___x_375_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__2(v_synced_293_, v_a_297_, v___x_373_, v___x_374_, v___x_367_);
lean_dec(v_a_297_);
v___y_359_ = v___x_375_;
goto v___jp_358_;
}
}
v___jp_301_:
{
lean_object* v___x_302_; lean_object* v___x_303_; 
lean_inc_ref(v_ctx_289_);
lean_inc_ref(v_backend_288_);
v___x_302_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___boxed), 3, 2);
lean_closure_set(v___x_302_, 0, v_backend_288_);
lean_closure_set(v___x_302_, 1, v_ctx_289_);
v___x_303_ = lp_leanfran_x2dcpp_Leanfran_Embed_Sync_sync(v_backend_288_, v_ctx_289_, v_state_290_, v_scan_291_, v_saved_292_, v___x_302_, v_translation_x3f_294_);
if (lean_obj_tag(v___x_303_) == 0)
{
lean_object* v_a_304_; lean_object* v___x_306_; uint8_t v_isShared_307_; uint8_t v_isSharedCheck_323_; 
v_a_304_ = lean_ctor_get(v___x_303_, 0);
v_isSharedCheck_323_ = !lean_is_exclusive(v___x_303_);
if (v_isSharedCheck_323_ == 0)
{
v___x_306_ = v___x_303_;
v_isShared_307_ = v_isSharedCheck_323_;
goto v_resetjp_305_;
}
else
{
lean_inc(v_a_304_);
lean_dec(v___x_303_);
v___x_306_ = lean_box(0);
v_isShared_307_ = v_isSharedCheck_323_;
goto v_resetjp_305_;
}
v_resetjp_305_:
{
if (lean_obj_tag(v_a_304_) == 0)
{
lean_object* v_a_308_; lean_object* v___x_310_; uint8_t v_isShared_311_; uint8_t v_isSharedCheck_318_; 
v_a_308_ = lean_ctor_get(v_a_304_, 0);
v_isSharedCheck_318_ = !lean_is_exclusive(v_a_304_);
if (v_isSharedCheck_318_ == 0)
{
v___x_310_ = v_a_304_;
v_isShared_311_ = v_isSharedCheck_318_;
goto v_resetjp_309_;
}
else
{
lean_inc(v_a_308_);
lean_dec(v_a_304_);
v___x_310_ = lean_box(0);
v_isShared_311_ = v_isSharedCheck_318_;
goto v_resetjp_309_;
}
v_resetjp_309_:
{
lean_object* v___x_313_; 
if (v_isShared_311_ == 0)
{
v___x_313_ = v___x_310_;
goto v_reusejp_312_;
}
else
{
lean_object* v_reuseFailAlloc_317_; 
v_reuseFailAlloc_317_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_317_, 0, v_a_308_);
v___x_313_ = v_reuseFailAlloc_317_;
goto v_reusejp_312_;
}
v_reusejp_312_:
{
lean_object* v___x_315_; 
if (v_isShared_307_ == 0)
{
lean_ctor_set(v___x_306_, 0, v___x_313_);
v___x_315_ = v___x_306_;
goto v_reusejp_314_;
}
else
{
lean_object* v_reuseFailAlloc_316_; 
v_reuseFailAlloc_316_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_316_, 0, v___x_313_);
v___x_315_ = v_reuseFailAlloc_316_;
goto v_reusejp_314_;
}
v_reusejp_314_:
{
return v___x_315_;
}
}
}
}
else
{
lean_object* v___x_319_; lean_object* v___x_321_; 
lean_dec_ref_known(v_a_304_, 1);
v___x_319_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__0));
if (v_isShared_307_ == 0)
{
lean_ctor_set(v___x_306_, 0, v___x_319_);
v___x_321_ = v___x_306_;
goto v_reusejp_320_;
}
else
{
lean_object* v_reuseFailAlloc_322_; 
v_reuseFailAlloc_322_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_322_, 0, v___x_319_);
v___x_321_ = v_reuseFailAlloc_322_;
goto v_reusejp_320_;
}
v_reusejp_320_:
{
return v___x_321_;
}
}
}
}
else
{
lean_object* v_a_324_; lean_object* v___x_326_; uint8_t v_isShared_327_; uint8_t v_isSharedCheck_331_; 
v_a_324_ = lean_ctor_get(v___x_303_, 0);
v_isSharedCheck_331_ = !lean_is_exclusive(v___x_303_);
if (v_isSharedCheck_331_ == 0)
{
v___x_326_ = v___x_303_;
v_isShared_327_ = v_isSharedCheck_331_;
goto v_resetjp_325_;
}
else
{
lean_inc(v_a_324_);
lean_dec(v___x_303_);
v___x_326_ = lean_box(0);
v_isShared_327_ = v_isSharedCheck_331_;
goto v_resetjp_325_;
}
v_resetjp_325_:
{
lean_object* v___x_329_; 
if (v_isShared_327_ == 0)
{
v___x_329_ = v___x_326_;
goto v_reusejp_328_;
}
else
{
lean_object* v_reuseFailAlloc_330_; 
v_reuseFailAlloc_330_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_330_, 0, v_a_324_);
v___x_329_ = v_reuseFailAlloc_330_;
goto v_reusejp_328_;
}
v_reusejp_328_:
{
return v___x_329_;
}
}
}
}
v___jp_332_:
{
lean_object* v___x_335_; lean_object* v___x_336_; uint8_t v___x_337_; 
v___x_335_ = lean_array_get_size(v___y_333_);
v___x_336_ = lean_array_get_size(v___y_334_);
v___x_337_ = lean_nat_dec_eq(v___x_335_, v___x_336_);
if (v___x_337_ == 0)
{
lean_dec_ref(v___y_334_);
lean_dec_ref(v___y_333_);
lean_del_object(v___x_299_);
goto v___jp_301_;
}
else
{
uint8_t v___x_338_; 
v___x_338_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg(v___y_333_, v___y_334_, v___x_335_);
lean_dec_ref(v___y_334_);
lean_dec_ref(v___y_333_);
if (v___x_338_ == 0)
{
lean_del_object(v___x_299_);
goto v___jp_301_;
}
else
{
lean_object* v___x_339_; lean_object* v___x_341_; 
lean_dec(v_translation_x3f_294_);
lean_dec_ref(v_saved_292_);
lean_dec_ref(v_scan_291_);
lean_dec(v_state_290_);
lean_dec_ref(v_ctx_289_);
lean_dec_ref(v_backend_288_);
v___x_339_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___closed__0));
if (v_isShared_300_ == 0)
{
lean_ctor_set(v___x_299_, 0, v___x_339_);
v___x_341_ = v___x_299_;
goto v_reusejp_340_;
}
else
{
lean_object* v_reuseFailAlloc_342_; 
v_reuseFailAlloc_342_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_342_, 0, v___x_339_);
v___x_341_ = v_reuseFailAlloc_342_;
goto v_reusejp_340_;
}
v_reusejp_340_:
{
return v___x_341_;
}
}
}
}
v___jp_343_:
{
lean_object* v___x_349_; 
v___x_349_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(v___y_347_, v___y_346_, v___y_345_, v___y_348_);
lean_dec(v___y_348_);
lean_dec(v___y_347_);
v___y_333_ = v___y_344_;
v___y_334_ = v___x_349_;
goto v___jp_332_;
}
v___jp_350_:
{
uint8_t v___x_356_; 
v___x_356_ = lean_nat_dec_le(v___y_355_, v___y_353_);
if (v___x_356_ == 0)
{
lean_dec(v___y_353_);
lean_inc(v___y_355_);
v___y_344_ = v___y_351_;
v___y_345_ = v___y_355_;
v___y_346_ = v___y_352_;
v___y_347_ = v___y_354_;
v___y_348_ = v___y_355_;
goto v___jp_343_;
}
else
{
v___y_344_ = v___y_351_;
v___y_345_ = v___y_355_;
v___y_346_ = v___y_352_;
v___y_347_ = v___y_354_;
v___y_348_ = v___y_353_;
goto v___jp_343_;
}
}
v___jp_358_:
{
lean_object* v_supports_360_; lean_object* v___x_361_; uint8_t v___x_362_; 
v_supports_360_ = lean_ctor_get(v_synced_293_, 4);
lean_inc_ref(v_supports_360_);
lean_dec_ref(v_synced_293_);
v___x_361_ = lean_array_get_size(v_supports_360_);
v___x_362_ = lean_nat_dec_eq(v___x_361_, v___x_357_);
if (v___x_362_ == 0)
{
lean_object* v___x_363_; lean_object* v___x_364_; uint8_t v___x_365_; 
v___x_363_ = lean_unsigned_to_nat(1u);
v___x_364_ = lean_nat_sub(v___x_361_, v___x_363_);
v___x_365_ = lean_nat_dec_le(v___x_357_, v___x_364_);
if (v___x_365_ == 0)
{
lean_inc(v___x_364_);
v___y_351_ = v___y_359_;
v___y_352_ = v_supports_360_;
v___y_353_ = v___x_364_;
v___y_354_ = v___x_361_;
v___y_355_ = v___x_364_;
goto v___jp_350_;
}
else
{
v___y_351_ = v___y_359_;
v___y_352_ = v_supports_360_;
v___y_353_ = v___x_364_;
v___y_354_ = v___x_361_;
v___y_355_ = v___x_357_;
goto v___jp_350_;
}
}
else
{
v___y_333_ = v___y_359_;
v___y_334_ = v_supports_360_;
goto v___jp_332_;
}
}
}
}
else
{
lean_object* v_a_377_; lean_object* v___x_379_; uint8_t v_isShared_380_; uint8_t v_isSharedCheck_384_; 
lean_dec(v_translation_x3f_294_);
lean_dec_ref(v_synced_293_);
lean_dec_ref(v_saved_292_);
lean_dec_ref(v_scan_291_);
lean_dec(v_state_290_);
lean_dec_ref(v_ctx_289_);
lean_dec_ref(v_backend_288_);
v_a_377_ = lean_ctor_get(v___x_296_, 0);
v_isSharedCheck_384_ = !lean_is_exclusive(v___x_296_);
if (v_isSharedCheck_384_ == 0)
{
v___x_379_ = v___x_296_;
v_isShared_380_ = v_isSharedCheck_384_;
goto v_resetjp_378_;
}
else
{
lean_inc(v_a_377_);
lean_dec(v___x_296_);
v___x_379_ = lean_box(0);
v_isShared_380_ = v_isSharedCheck_384_;
goto v_resetjp_378_;
}
v_resetjp_378_:
{
lean_object* v___x_382_; 
if (v_isShared_380_ == 0)
{
v___x_382_ = v___x_379_;
goto v_reusejp_381_;
}
else
{
lean_object* v_reuseFailAlloc_383_; 
v_reuseFailAlloc_383_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_383_, 0, v_a_377_);
v___x_382_ = v_reuseFailAlloc_383_;
goto v_reusejp_381_;
}
v_reusejp_381_:
{
return v___x_382_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync___boxed(lean_object* v_backend_385_, lean_object* v_ctx_386_, lean_object* v_state_387_, lean_object* v_scan_388_, lean_object* v_saved_389_, lean_object* v_synced_390_, lean_object* v_translation_x3f_391_, lean_object* v_a_392_){
_start:
{
lean_object* v_res_393_; 
v_res_393_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync(v_backend_385_, v_ctx_386_, v_state_387_, v_scan_388_, v_saved_389_, v_synced_390_, v_translation_x3f_391_);
return v_res_393_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1(lean_object* v_xs_394_, lean_object* v_ys_395_, lean_object* v_hsz_396_, lean_object* v_x_397_, lean_object* v_x_398_){
_start:
{
uint8_t v___x_399_; 
v___x_399_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___redArg(v_xs_394_, v_ys_395_, v_x_397_);
return v___x_399_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1___boxed(lean_object* v_xs_400_, lean_object* v_ys_401_, lean_object* v_hsz_402_, lean_object* v_x_403_, lean_object* v_x_404_){
_start:
{
uint8_t v_res_405_; lean_object* v_r_406_; 
v_res_405_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00__private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync_spec__1(v_xs_400_, v_ys_401_, v_hsz_402_, v_x_403_, v_x_404_);
lean_dec_ref(v_ys_401_);
lean_dec_ref(v_xs_400_);
v_r_406_ = lean_box(v_res_405_);
return v_r_406_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1(size_t v_sz_411_, size_t v_i_412_, lean_object* v_bs_413_){
_start:
{
uint8_t v___x_414_; 
v___x_414_ = lean_usize_dec_lt(v_i_412_, v_sz_411_);
if (v___x_414_ == 0)
{
return v_bs_413_;
}
else
{
lean_object* v_v_415_; lean_object* v_name_416_; lean_object* v_status_417_; lean_object* v_file_x3f_418_; uint8_t v_changed_419_; lean_object* v___x_420_; lean_object* v_bs_x27_421_; lean_object* v___y_423_; lean_object* v___y_424_; lean_object* v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; lean_object* v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; lean_object* v___y_441_; 
v_v_415_ = lean_array_uget_borrowed(v_bs_413_, v_i_412_);
v_name_416_ = lean_ctor_get(v_v_415_, 0);
lean_inc_ref(v_name_416_);
v_status_417_ = lean_ctor_get(v_v_415_, 1);
lean_inc_ref(v_status_417_);
v_file_x3f_418_ = lean_ctor_get(v_v_415_, 2);
lean_inc(v_file_x3f_418_);
v_changed_419_ = lean_ctor_get_uint8(v_v_415_, sizeof(void*)*3);
v___x_420_ = lean_unsigned_to_nat(0u);
v_bs_x27_421_ = lean_array_uset(v_bs_413_, v_i_412_, v___x_420_);
v___x_431_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__0));
v___x_432_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_432_, 0, v_name_416_);
v___x_433_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_433_, 0, v___x_431_);
lean_ctor_set(v___x_433_, 1, v___x_432_);
v___x_434_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1));
v___x_435_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_435_, 0, v_status_417_);
v___x_436_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_436_, 0, v___x_434_);
lean_ctor_set(v___x_436_, 1, v___x_435_);
v___x_437_ = lean_box(0);
v___x_438_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_438_, 0, v___x_436_);
lean_ctor_set(v___x_438_, 1, v___x_437_);
v___x_439_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_439_, 0, v___x_433_);
lean_ctor_set(v___x_439_, 1, v___x_438_);
if (lean_obj_tag(v_file_x3f_418_) == 0)
{
v___y_441_ = v___x_437_;
goto v___jp_440_;
}
else
{
lean_object* v_val_447_; lean_object* v___x_449_; uint8_t v_isShared_450_; uint8_t v_isSharedCheck_457_; 
v_val_447_ = lean_ctor_get(v_file_x3f_418_, 0);
v_isSharedCheck_457_ = !lean_is_exclusive(v_file_x3f_418_);
if (v_isSharedCheck_457_ == 0)
{
v___x_449_ = v_file_x3f_418_;
v_isShared_450_ = v_isSharedCheck_457_;
goto v_resetjp_448_;
}
else
{
lean_inc(v_val_447_);
lean_dec(v_file_x3f_418_);
v___x_449_ = lean_box(0);
v_isShared_450_ = v_isSharedCheck_457_;
goto v_resetjp_448_;
}
v_resetjp_448_:
{
lean_object* v___x_451_; lean_object* v___x_453_; 
v___x_451_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__3));
if (v_isShared_450_ == 0)
{
lean_ctor_set_tag(v___x_449_, 3);
v___x_453_ = v___x_449_;
goto v_reusejp_452_;
}
else
{
lean_object* v_reuseFailAlloc_456_; 
v_reuseFailAlloc_456_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_456_, 0, v_val_447_);
v___x_453_ = v_reuseFailAlloc_456_;
goto v_reusejp_452_;
}
v_reusejp_452_:
{
lean_object* v___x_454_; lean_object* v___x_455_; 
v___x_454_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_454_, 0, v___x_451_);
lean_ctor_set(v___x_454_, 1, v___x_453_);
v___x_455_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_455_, 0, v___x_454_);
lean_ctor_set(v___x_455_, 1, v___x_437_);
v___y_441_ = v___x_455_;
goto v___jp_440_;
}
}
}
v___jp_422_:
{
lean_object* v___x_425_; lean_object* v___x_426_; size_t v___x_427_; size_t v___x_428_; lean_object* v___x_429_; 
v___x_425_ = l_List_appendTR___redArg(v___y_423_, v___y_424_);
v___x_426_ = l_Lean_Json_mkObj(v___x_425_);
lean_dec(v___x_425_);
v___x_427_ = ((size_t)1ULL);
v___x_428_ = lean_usize_add(v_i_412_, v___x_427_);
v___x_429_ = lean_array_uset(v_bs_x27_421_, v_i_412_, v___x_426_);
v_i_412_ = v___x_428_;
v_bs_413_ = v___x_429_;
goto _start;
}
v___jp_440_:
{
lean_object* v___x_442_; 
v___x_442_ = l_List_appendTR___redArg(v___x_439_, v___y_441_);
if (v_changed_419_ == 0)
{
v___y_423_ = v___x_442_;
v___y_424_ = v___x_437_;
goto v___jp_422_;
}
else
{
lean_object* v___x_443_; lean_object* v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; 
v___x_443_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__2));
v___x_444_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_444_, 0, v_changed_419_);
v___x_445_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_445_, 0, v___x_443_);
lean_ctor_set(v___x_445_, 1, v___x_444_);
v___x_446_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_446_, 0, v___x_445_);
lean_ctor_set(v___x_446_, 1, v___x_437_);
v___y_423_ = v___x_442_;
v___y_424_ = v___x_446_;
goto v___jp_422_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___boxed(lean_object* v_sz_458_, lean_object* v_i_459_, lean_object* v_bs_460_){
_start:
{
size_t v_sz_boxed_461_; size_t v_i_boxed_462_; lean_object* v_res_463_; 
v_sz_boxed_461_ = lean_unbox_usize(v_sz_458_);
lean_dec(v_sz_458_);
v_i_boxed_462_ = lean_unbox_usize(v_i_459_);
lean_dec(v_i_459_);
v_res_463_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1(v_sz_boxed_461_, v_i_boxed_462_, v_bs_460_);
return v_res_463_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1(lean_object* v_a_464_){
_start:
{
size_t v_sz_465_; size_t v___x_466_; lean_object* v___x_467_; lean_object* v___x_468_; 
v_sz_465_ = lean_array_size(v_a_464_);
v___x_466_ = ((size_t)0ULL);
v___x_467_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1(v_sz_465_, v___x_466_, v_a_464_);
v___x_468_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_468_, 0, v___x_467_);
return v___x_468_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4(lean_object* v_as_469_, size_t v_sz_470_, size_t v_i_471_, lean_object* v_b_472_){
_start:
{
uint8_t v___x_474_; 
v___x_474_ = lean_usize_dec_lt(v_i_471_, v_sz_470_);
if (v___x_474_ == 0)
{
lean_object* v___x_475_; lean_object* v___x_476_; 
v___x_475_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_475_, 0, v_b_472_);
v___x_476_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_476_, 0, v___x_475_);
return v___x_476_;
}
else
{
lean_object* v___x_477_; lean_object* v_a_478_; lean_object* v___x_479_; lean_object* v___x_480_; 
v___x_477_ = lean_box(0);
v_a_478_ = lean_array_uget_borrowed(v_as_469_, v_i_471_);
lean_inc(v_a_478_);
v___x_479_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text(v_a_478_);
v___x_480_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_479_);
if (lean_obj_tag(v___x_480_) == 0)
{
size_t v___x_481_; size_t v___x_482_; 
lean_dec_ref_known(v___x_480_, 1);
v___x_481_ = ((size_t)1ULL);
v___x_482_ = lean_usize_add(v_i_471_, v___x_481_);
v_i_471_ = v___x_482_;
v_b_472_ = v___x_477_;
goto _start;
}
else
{
lean_object* v_a_484_; lean_object* v___x_486_; uint8_t v_isShared_487_; uint8_t v_isSharedCheck_491_; 
v_a_484_ = lean_ctor_get(v___x_480_, 0);
v_isSharedCheck_491_ = !lean_is_exclusive(v___x_480_);
if (v_isSharedCheck_491_ == 0)
{
v___x_486_ = v___x_480_;
v_isShared_487_ = v_isSharedCheck_491_;
goto v_resetjp_485_;
}
else
{
lean_inc(v_a_484_);
lean_dec(v___x_480_);
v___x_486_ = lean_box(0);
v_isShared_487_ = v_isSharedCheck_491_;
goto v_resetjp_485_;
}
v_resetjp_485_:
{
lean_object* v___x_489_; 
if (v_isShared_487_ == 0)
{
v___x_489_ = v___x_486_;
goto v_reusejp_488_;
}
else
{
lean_object* v_reuseFailAlloc_490_; 
v_reuseFailAlloc_490_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_490_, 0, v_a_484_);
v___x_489_ = v_reuseFailAlloc_490_;
goto v_reusejp_488_;
}
v_reusejp_488_:
{
return v___x_489_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4___boxed(lean_object* v_as_492_, lean_object* v_sz_493_, lean_object* v_i_494_, lean_object* v_b_495_, lean_object* v___y_496_){
_start:
{
size_t v_sz_boxed_497_; size_t v_i_boxed_498_; lean_object* v_res_499_; 
v_sz_boxed_497_ = lean_unbox_usize(v_sz_493_);
lean_dec(v_sz_493_);
v_i_boxed_498_ = lean_unbox_usize(v_i_494_);
lean_dec(v_i_494_);
v_res_499_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4(v_as_492_, v_sz_boxed_497_, v_i_boxed_498_, v_b_495_);
lean_dec_ref(v_as_492_);
return v_res_499_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3(size_t v_sz_501_, size_t v_i_502_, lean_object* v_bs_503_){
_start:
{
uint8_t v___x_504_; 
v___x_504_ = lean_usize_dec_lt(v_i_502_, v_sz_501_);
if (v___x_504_ == 0)
{
return v_bs_503_;
}
else
{
lean_object* v_v_505_; lean_object* v_block_506_; lean_object* v_name_x3f_507_; uint8_t v_status_508_; lean_object* v___x_509_; lean_object* v_bs_x27_510_; lean_object* v___x_511_; lean_object* v___x_512_; lean_object* v___x_513_; lean_object* v___x_514_; lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; lean_object* v___x_520_; lean_object* v___y_522_; 
v_v_505_ = lean_array_uget_borrowed(v_bs_503_, v_i_502_);
v_block_506_ = lean_ctor_get(v_v_505_, 0);
lean_inc_ref(v_block_506_);
v_name_x3f_507_ = lean_ctor_get(v_v_505_, 1);
lean_inc(v_name_x3f_507_);
v_status_508_ = lean_ctor_get_uint8(v_v_505_, sizeof(void*)*2);
v___x_509_ = lean_unsigned_to_nat(0u);
v_bs_x27_510_ = lean_array_uset(v_bs_503_, v_i_502_, v___x_509_);
v___x_511_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___closed__0));
v___x_512_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_512_, 0, v_block_506_);
v___x_513_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_513_, 0, v___x_511_);
lean_ctor_set(v___x_513_, 1, v___x_512_);
v___x_514_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1));
v___x_515_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_508_);
v___x_516_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_516_, 0, v___x_515_);
v___x_517_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_517_, 0, v___x_514_);
lean_ctor_set(v___x_517_, 1, v___x_516_);
v___x_518_ = lean_box(0);
v___x_519_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_519_, 0, v___x_517_);
lean_ctor_set(v___x_519_, 1, v___x_518_);
v___x_520_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_520_, 0, v___x_513_);
lean_ctor_set(v___x_520_, 1, v___x_519_);
if (lean_obj_tag(v_name_x3f_507_) == 0)
{
v___y_522_ = v___x_518_;
goto v___jp_521_;
}
else
{
lean_object* v_val_529_; lean_object* v___x_531_; uint8_t v_isShared_532_; uint8_t v_isSharedCheck_539_; 
v_val_529_ = lean_ctor_get(v_name_x3f_507_, 0);
v_isSharedCheck_539_ = !lean_is_exclusive(v_name_x3f_507_);
if (v_isSharedCheck_539_ == 0)
{
v___x_531_ = v_name_x3f_507_;
v_isShared_532_ = v_isSharedCheck_539_;
goto v_resetjp_530_;
}
else
{
lean_inc(v_val_529_);
lean_dec(v_name_x3f_507_);
v___x_531_ = lean_box(0);
v_isShared_532_ = v_isSharedCheck_539_;
goto v_resetjp_530_;
}
v_resetjp_530_:
{
lean_object* v___x_533_; lean_object* v___x_535_; 
v___x_533_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__0));
if (v_isShared_532_ == 0)
{
lean_ctor_set_tag(v___x_531_, 3);
v___x_535_ = v___x_531_;
goto v_reusejp_534_;
}
else
{
lean_object* v_reuseFailAlloc_538_; 
v_reuseFailAlloc_538_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_538_, 0, v_val_529_);
v___x_535_ = v_reuseFailAlloc_538_;
goto v_reusejp_534_;
}
v_reusejp_534_:
{
lean_object* v___x_536_; lean_object* v___x_537_; 
v___x_536_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_536_, 0, v___x_533_);
lean_ctor_set(v___x_536_, 1, v___x_535_);
v___x_537_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_537_, 0, v___x_536_);
lean_ctor_set(v___x_537_, 1, v___x_518_);
v___y_522_ = v___x_537_;
goto v___jp_521_;
}
}
}
v___jp_521_:
{
lean_object* v___x_523_; lean_object* v___x_524_; size_t v___x_525_; size_t v___x_526_; lean_object* v___x_527_; 
v___x_523_ = l_List_appendTR___redArg(v___x_520_, v___y_522_);
v___x_524_ = l_Lean_Json_mkObj(v___x_523_);
lean_dec(v___x_523_);
v___x_525_ = ((size_t)1ULL);
v___x_526_ = lean_usize_add(v_i_502_, v___x_525_);
v___x_527_ = lean_array_uset(v_bs_x27_510_, v_i_502_, v___x_524_);
v_i_502_ = v___x_526_;
v_bs_503_ = v___x_527_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3___boxed(lean_object* v_sz_540_, lean_object* v_i_541_, lean_object* v_bs_542_){
_start:
{
size_t v_sz_boxed_543_; size_t v_i_boxed_544_; lean_object* v_res_545_; 
v_sz_boxed_543_ = lean_unbox_usize(v_sz_540_);
lean_dec(v_sz_540_);
v_i_boxed_544_ = lean_unbox_usize(v_i_541_);
lean_dec(v_i_541_);
v_res_545_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3(v_sz_boxed_543_, v_i_boxed_544_, v_bs_542_);
return v_res_545_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2(lean_object* v_a_546_){
_start:
{
size_t v_sz_547_; size_t v___x_548_; lean_object* v___x_549_; lean_object* v___x_550_; 
v_sz_547_ = lean_array_size(v_a_546_);
v___x_548_ = ((size_t)0ULL);
v___x_549_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2_spec__3(v_sz_547_, v___x_548_, v_a_546_);
v___x_550_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_550_, 0, v___x_549_);
return v___x_550_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5(size_t v_sz_553_, size_t v_i_554_, lean_object* v_bs_555_){
_start:
{
uint8_t v___x_556_; 
v___x_556_ = lean_usize_dec_lt(v_i_554_, v_sz_553_);
if (v___x_556_ == 0)
{
return v_bs_555_;
}
else
{
lean_object* v_v_557_; lean_object* v_id_558_; lean_object* v_label_x3f_559_; uint8_t v_status_560_; lean_object* v___x_561_; lean_object* v_bs_x27_562_; lean_object* v___x_563_; lean_object* v___x_564_; lean_object* v___x_565_; lean_object* v___x_566_; lean_object* v___x_567_; lean_object* v___x_568_; lean_object* v___x_569_; lean_object* v___x_570_; lean_object* v___x_571_; lean_object* v___x_572_; lean_object* v___y_574_; 
v_v_557_ = lean_array_uget_borrowed(v_bs_555_, v_i_554_);
v_id_558_ = lean_ctor_get(v_v_557_, 0);
lean_inc_ref(v_id_558_);
v_label_x3f_559_ = lean_ctor_get(v_v_557_, 1);
lean_inc(v_label_x3f_559_);
v_status_560_ = lean_ctor_get_uint8(v_v_557_, sizeof(void*)*2);
v___x_561_ = lean_unsigned_to_nat(0u);
v_bs_x27_562_ = lean_array_uset(v_bs_555_, v_i_554_, v___x_561_);
v___x_563_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__0));
v___x_564_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_564_, 0, v_id_558_);
v___x_565_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_565_, 0, v___x_563_);
lean_ctor_set(v___x_565_, 1, v___x_564_);
v___x_566_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1));
v___x_567_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_560_);
v___x_568_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_568_, 0, v___x_567_);
v___x_569_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_569_, 0, v___x_566_);
lean_ctor_set(v___x_569_, 1, v___x_568_);
v___x_570_ = lean_box(0);
v___x_571_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_571_, 0, v___x_569_);
lean_ctor_set(v___x_571_, 1, v___x_570_);
v___x_572_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_572_, 0, v___x_565_);
lean_ctor_set(v___x_572_, 1, v___x_571_);
if (lean_obj_tag(v_label_x3f_559_) == 0)
{
v___y_574_ = v___x_570_;
goto v___jp_573_;
}
else
{
lean_object* v_val_581_; lean_object* v___x_583_; uint8_t v_isShared_584_; uint8_t v_isSharedCheck_591_; 
v_val_581_ = lean_ctor_get(v_label_x3f_559_, 0);
v_isSharedCheck_591_ = !lean_is_exclusive(v_label_x3f_559_);
if (v_isSharedCheck_591_ == 0)
{
v___x_583_ = v_label_x3f_559_;
v_isShared_584_ = v_isSharedCheck_591_;
goto v_resetjp_582_;
}
else
{
lean_inc(v_val_581_);
lean_dec(v_label_x3f_559_);
v___x_583_ = lean_box(0);
v_isShared_584_ = v_isSharedCheck_591_;
goto v_resetjp_582_;
}
v_resetjp_582_:
{
lean_object* v___x_585_; lean_object* v___x_587_; 
v___x_585_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___closed__1));
if (v_isShared_584_ == 0)
{
lean_ctor_set_tag(v___x_583_, 3);
v___x_587_ = v___x_583_;
goto v_reusejp_586_;
}
else
{
lean_object* v_reuseFailAlloc_590_; 
v_reuseFailAlloc_590_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_590_, 0, v_val_581_);
v___x_587_ = v_reuseFailAlloc_590_;
goto v_reusejp_586_;
}
v_reusejp_586_:
{
lean_object* v___x_588_; lean_object* v___x_589_; 
v___x_588_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_588_, 0, v___x_585_);
lean_ctor_set(v___x_588_, 1, v___x_587_);
v___x_589_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_589_, 0, v___x_588_);
lean_ctor_set(v___x_589_, 1, v___x_570_);
v___y_574_ = v___x_589_;
goto v___jp_573_;
}
}
}
v___jp_573_:
{
lean_object* v___x_575_; lean_object* v___x_576_; size_t v___x_577_; size_t v___x_578_; lean_object* v___x_579_; 
v___x_575_ = l_List_appendTR___redArg(v___x_572_, v___y_574_);
v___x_576_ = l_Lean_Json_mkObj(v___x_575_);
lean_dec(v___x_575_);
v___x_577_ = ((size_t)1ULL);
v___x_578_ = lean_usize_add(v_i_554_, v___x_577_);
v___x_579_ = lean_array_uset(v_bs_x27_562_, v_i_554_, v___x_576_);
v_i_554_ = v___x_578_;
v_bs_555_ = v___x_579_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5___boxed(lean_object* v_sz_592_, lean_object* v_i_593_, lean_object* v_bs_594_){
_start:
{
size_t v_sz_boxed_595_; size_t v_i_boxed_596_; lean_object* v_res_597_; 
v_sz_boxed_595_ = lean_unbox_usize(v_sz_592_);
lean_dec(v_sz_592_);
v_i_boxed_596_ = lean_unbox_usize(v_i_593_);
lean_dec(v_i_593_);
v_res_597_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5(v_sz_boxed_595_, v_i_boxed_596_, v_bs_594_);
return v_res_597_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3(lean_object* v_a_598_){
_start:
{
size_t v_sz_599_; size_t v___x_600_; lean_object* v___x_601_; lean_object* v___x_602_; 
v_sz_599_ = lean_array_size(v_a_598_);
v___x_600_ = ((size_t)0ULL);
v___x_601_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3_spec__5(v_sz_599_, v___x_600_, v_a_598_);
v___x_602_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_602_, 0, v___x_601_);
return v___x_602_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0(size_t v_sz_603_, size_t v_i_604_, lean_object* v_bs_605_){
_start:
{
uint8_t v___x_606_; 
v___x_606_ = lean_usize_dec_lt(v_i_604_, v_sz_603_);
if (v___x_606_ == 0)
{
return v_bs_605_;
}
else
{
lean_object* v_v_607_; lean_object* v_name_608_; lean_object* v___x_609_; lean_object* v_bs_x27_610_; size_t v___x_611_; size_t v___x_612_; lean_object* v___x_613_; 
v_v_607_ = lean_array_uget_borrowed(v_bs_605_, v_i_604_);
v_name_608_ = lean_ctor_get(v_v_607_, 0);
lean_inc_ref(v_name_608_);
v___x_609_ = lean_unsigned_to_nat(0u);
v_bs_x27_610_ = lean_array_uset(v_bs_605_, v_i_604_, v___x_609_);
v___x_611_ = ((size_t)1ULL);
v___x_612_ = lean_usize_add(v_i_604_, v___x_611_);
v___x_613_ = lean_array_uset(v_bs_x27_610_, v_i_604_, v_name_608_);
v_i_604_ = v___x_612_;
v_bs_605_ = v___x_613_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0___boxed(lean_object* v_sz_615_, lean_object* v_i_616_, lean_object* v_bs_617_){
_start:
{
size_t v_sz_boxed_618_; size_t v_i_boxed_619_; lean_object* v_res_620_; 
v_sz_boxed_618_ = lean_unbox_usize(v_sz_615_);
lean_dec(v_sz_615_);
v_i_boxed_619_ = lean_unbox_usize(v_i_616_);
lean_dec(v_i_616_);
v_res_620_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0(v_sz_boxed_618_, v_i_boxed_619_, v_bs_617_);
return v_res_620_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6(lean_object* v_as_621_, size_t v_sz_622_, size_t v_i_623_, lean_object* v_b_624_){
_start:
{
uint8_t v___x_626_; 
v___x_626_ = lean_usize_dec_lt(v_i_623_, v_sz_622_);
if (v___x_626_ == 0)
{
lean_object* v___x_627_; lean_object* v___x_628_; 
v___x_627_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_627_, 0, v_b_624_);
v___x_628_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_628_, 0, v___x_627_);
return v___x_628_;
}
else
{
lean_object* v___x_629_; lean_object* v_a_630_; lean_object* v___x_631_; lean_object* v___x_632_; 
v___x_629_ = lean_box(0);
v_a_630_ = lean_array_uget_borrowed(v_as_621_, v_i_623_);
lean_inc(v_a_630_);
v___x_631_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text(v_a_630_);
v___x_632_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_631_);
if (lean_obj_tag(v___x_632_) == 0)
{
size_t v___x_633_; size_t v___x_634_; 
lean_dec_ref_known(v___x_632_, 1);
v___x_633_ = ((size_t)1ULL);
v___x_634_ = lean_usize_add(v_i_623_, v___x_633_);
v_i_623_ = v___x_634_;
v_b_624_ = v___x_629_;
goto _start;
}
else
{
lean_object* v_a_636_; lean_object* v___x_638_; uint8_t v_isShared_639_; uint8_t v_isSharedCheck_643_; 
v_a_636_ = lean_ctor_get(v___x_632_, 0);
v_isSharedCheck_643_ = !lean_is_exclusive(v___x_632_);
if (v_isSharedCheck_643_ == 0)
{
v___x_638_ = v___x_632_;
v_isShared_639_ = v_isSharedCheck_643_;
goto v_resetjp_637_;
}
else
{
lean_inc(v_a_636_);
lean_dec(v___x_632_);
v___x_638_ = lean_box(0);
v_isShared_639_ = v_isSharedCheck_643_;
goto v_resetjp_637_;
}
v_resetjp_637_:
{
lean_object* v___x_641_; 
if (v_isShared_639_ == 0)
{
v___x_641_ = v___x_638_;
goto v_reusejp_640_;
}
else
{
lean_object* v_reuseFailAlloc_642_; 
v_reuseFailAlloc_642_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_642_, 0, v_a_636_);
v___x_641_ = v_reuseFailAlloc_642_;
goto v_reusejp_640_;
}
v_reusejp_640_:
{
return v___x_641_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6___boxed(lean_object* v_as_644_, lean_object* v_sz_645_, lean_object* v_i_646_, lean_object* v_b_647_, lean_object* v___y_648_){
_start:
{
size_t v_sz_boxed_649_; size_t v_i_boxed_650_; lean_object* v_res_651_; 
v_sz_boxed_649_ = lean_unbox_usize(v_sz_645_);
lean_dec(v_sz_645_);
v_i_boxed_650_ = lean_unbox_usize(v_i_646_);
lean_dec(v_i_646_);
v_res_651_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6(v_as_644_, v_sz_boxed_649_, v_i_boxed_650_, v_b_647_);
lean_dec_ref(v_as_644_);
return v_res_651_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5(lean_object* v_as_653_, size_t v_i_654_, size_t v_stop_655_, lean_object* v_b_656_){
_start:
{
lean_object* v___y_658_; uint8_t v___x_662_; 
v___x_662_ = lean_usize_dec_eq(v_i_654_, v_stop_655_);
if (v___x_662_ == 0)
{
lean_object* v___x_663_; lean_object* v_status_664_; lean_object* v___x_665_; uint8_t v___x_666_; 
v___x_663_ = lean_array_uget_borrowed(v_as_653_, v_i_654_);
v_status_664_ = lean_ctor_get(v___x_663_, 1);
v___x_665_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___closed__0));
v___x_666_ = lean_string_dec_eq(v_status_664_, v___x_665_);
if (v___x_666_ == 0)
{
v___y_658_ = v_b_656_;
goto v___jp_657_;
}
else
{
lean_object* v___x_667_; 
lean_inc(v___x_663_);
v___x_667_ = lean_array_push(v_b_656_, v___x_663_);
v___y_658_ = v___x_667_;
goto v___jp_657_;
}
}
else
{
return v_b_656_;
}
v___jp_657_:
{
size_t v___x_659_; size_t v___x_660_; 
v___x_659_ = ((size_t)1ULL);
v___x_660_ = lean_usize_add(v_i_654_, v___x_659_);
v_i_654_ = v___x_660_;
v_b_656_ = v___y_658_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5___boxed(lean_object* v_as_668_, lean_object* v_i_669_, lean_object* v_stop_670_, lean_object* v_b_671_){
_start:
{
size_t v_i_boxed_672_; size_t v_stop_boxed_673_; lean_object* v_res_674_; 
v_i_boxed_672_ = lean_unbox_usize(v_i_669_);
lean_dec(v_i_669_);
v_stop_boxed_673_ = lean_unbox_usize(v_stop_670_);
lean_dec(v_stop_670_);
v_res_674_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5(v_as_668_, v_i_boxed_672_, v_stop_boxed_673_, v_b_671_);
lean_dec_ref(v_as_668_);
return v_res_674_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1(void){
_start:
{
uint32_t v___x_675_; lean_object* v___x_676_; 
v___x_675_ = 0;
v___x_676_ = lean_box_uint32(v___x_675_);
return v___x_676_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0(void){
_start:
{
lean_object* v___x_677_; lean_object* v___x_678_; 
v___x_677_ = lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1;
v___x_678_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_678_, 0, v___x_677_);
return v___x_678_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1(void){
_start:
{
uint32_t v___x_679_; lean_object* v___x_680_; 
v___x_679_ = 1;
v___x_680_ = lean_box_uint32(v___x_679_);
return v___x_680_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1(void){
_start:
{
lean_object* v___x_681_; lean_object* v___x_682_; 
v___x_681_ = lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1;
v___x_682_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_682_, 0, v___x_681_);
return v___x_682_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand(lean_object* v_backend_697_, lean_object* v_ctx_698_, uint8_t v_require_699_, uint8_t v_json_700_){
_start:
{
lean_object* v___y_709_; lean_object* v___y_710_; lean_object* v___y_711_; lean_object* v_root_719_; lean_object* v_lang_720_; lean_object* v___x_721_; 
v_root_719_ = lean_ctor_get(v_ctx_698_, 1);
lean_inc_ref_n(v_root_719_, 2);
v_lang_720_ = lean_ctor_get(v_backend_697_, 0);
v___x_721_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_readLock(v_root_719_, v_lang_720_);
if (lean_obj_tag(v___x_721_) == 0)
{
lean_object* v_a_722_; lean_object* v___x_724_; uint8_t v_isShared_725_; uint8_t v_isSharedCheck_1037_; 
v_a_722_ = lean_ctor_get(v___x_721_, 0);
v_isSharedCheck_1037_ = !lean_is_exclusive(v___x_721_);
if (v_isSharedCheck_1037_ == 0)
{
v___x_724_ = v___x_721_;
v_isShared_725_ = v_isSharedCheck_1037_;
goto v_resetjp_723_;
}
else
{
lean_inc(v_a_722_);
lean_dec(v___x_721_);
v___x_724_ = lean_box(0);
v_isShared_725_ = v_isSharedCheck_1037_;
goto v_resetjp_723_;
}
v_resetjp_723_:
{
if (lean_obj_tag(v_a_722_) == 0)
{
lean_object* v_a_726_; lean_object* v___x_728_; uint8_t v_isShared_729_; uint8_t v_isSharedCheck_736_; 
lean_dec_ref(v_root_719_);
lean_dec_ref(v_ctx_698_);
lean_dec_ref(v_backend_697_);
v_a_726_ = lean_ctor_get(v_a_722_, 0);
v_isSharedCheck_736_ = !lean_is_exclusive(v_a_722_);
if (v_isSharedCheck_736_ == 0)
{
v___x_728_ = v_a_722_;
v_isShared_729_ = v_isSharedCheck_736_;
goto v_resetjp_727_;
}
else
{
lean_inc(v_a_726_);
lean_dec(v_a_722_);
v___x_728_ = lean_box(0);
v_isShared_729_ = v_isSharedCheck_736_;
goto v_resetjp_727_;
}
v_resetjp_727_:
{
lean_object* v___x_731_; 
if (v_isShared_729_ == 0)
{
v___x_731_ = v___x_728_;
goto v_reusejp_730_;
}
else
{
lean_object* v_reuseFailAlloc_735_; 
v_reuseFailAlloc_735_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_735_, 0, v_a_726_);
v___x_731_ = v_reuseFailAlloc_735_;
goto v_reusejp_730_;
}
v_reusejp_730_:
{
lean_object* v___x_733_; 
if (v_isShared_725_ == 0)
{
lean_ctor_set(v___x_724_, 0, v___x_731_);
v___x_733_ = v___x_724_;
goto v_reusejp_732_;
}
else
{
lean_object* v_reuseFailAlloc_734_; 
v_reuseFailAlloc_734_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_734_, 0, v___x_731_);
v___x_733_ = v_reuseFailAlloc_734_;
goto v_reusejp_732_;
}
v_reusejp_732_:
{
return v___x_733_;
}
}
}
}
else
{
lean_object* v_a_737_; lean_object* v___x_738_; 
lean_del_object(v___x_724_);
v_a_737_ = lean_ctor_get(v_a_722_, 0);
lean_inc(v_a_737_);
lean_dec_ref_known(v_a_722_, 1);
lean_inc_ref(v_ctx_698_);
lean_inc_ref(v_backend_697_);
v___x_738_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(v_backend_697_, v_ctx_698_);
if (lean_obj_tag(v___x_738_) == 0)
{
lean_object* v_a_739_; lean_object* v___x_741_; uint8_t v_isShared_742_; uint8_t v_isSharedCheck_1028_; 
v_a_739_ = lean_ctor_get(v___x_738_, 0);
v_isSharedCheck_1028_ = !lean_is_exclusive(v___x_738_);
if (v_isSharedCheck_1028_ == 0)
{
v___x_741_ = v___x_738_;
v_isShared_742_ = v_isSharedCheck_1028_;
goto v_resetjp_740_;
}
else
{
lean_inc(v_a_739_);
lean_dec(v___x_738_);
v___x_741_ = lean_box(0);
v_isShared_742_ = v_isSharedCheck_1028_;
goto v_resetjp_740_;
}
v_resetjp_740_:
{
if (lean_obj_tag(v_a_739_) == 0)
{
lean_object* v_a_743_; lean_object* v___x_745_; uint8_t v_isShared_746_; uint8_t v_isSharedCheck_753_; 
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_ctx_698_);
lean_dec_ref(v_backend_697_);
v_a_743_ = lean_ctor_get(v_a_739_, 0);
v_isSharedCheck_753_ = !lean_is_exclusive(v_a_739_);
if (v_isSharedCheck_753_ == 0)
{
v___x_745_ = v_a_739_;
v_isShared_746_ = v_isSharedCheck_753_;
goto v_resetjp_744_;
}
else
{
lean_inc(v_a_743_);
lean_dec(v_a_739_);
v___x_745_ = lean_box(0);
v_isShared_746_ = v_isSharedCheck_753_;
goto v_resetjp_744_;
}
v_resetjp_744_:
{
lean_object* v___x_748_; 
if (v_isShared_746_ == 0)
{
v___x_748_ = v___x_745_;
goto v_reusejp_747_;
}
else
{
lean_object* v_reuseFailAlloc_752_; 
v_reuseFailAlloc_752_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_752_, 0, v_a_743_);
v___x_748_ = v_reuseFailAlloc_752_;
goto v_reusejp_747_;
}
v_reusejp_747_:
{
lean_object* v___x_750_; 
if (v_isShared_742_ == 0)
{
lean_ctor_set(v___x_741_, 0, v___x_748_);
v___x_750_ = v___x_741_;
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
else
{
lean_object* v_a_754_; lean_object* v_fst_755_; lean_object* v___x_757_; uint8_t v_isShared_758_; uint8_t v_isSharedCheck_1026_; 
lean_del_object(v___x_741_);
v_a_754_ = lean_ctor_get(v_a_739_, 0);
lean_inc(v_a_754_);
lean_dec_ref_known(v_a_739_, 1);
v_fst_755_ = lean_ctor_get(v_a_754_, 0);
v_isSharedCheck_1026_ = !lean_is_exclusive(v_a_754_);
if (v_isSharedCheck_1026_ == 0)
{
lean_object* v_unused_1027_; 
v_unused_1027_ = lean_ctor_get(v_a_754_, 1);
lean_dec(v_unused_1027_);
v___x_757_ = v_a_754_;
v_isShared_758_ = v_isSharedCheck_1026_;
goto v_resetjp_756_;
}
else
{
lean_inc(v_fst_755_);
lean_dec(v_a_754_);
v___x_757_ = lean_box(0);
v_isShared_758_ = v_isSharedCheck_1026_;
goto v_resetjp_756_;
}
v_resetjp_756_:
{
size_t v___y_760_; lean_object* v___y_761_; lean_object* v___y_762_; lean_object* v___y_763_; lean_object* v___x_845_; size_t v___y_847_; lean_object* v___y_848_; lean_object* v___y_849_; lean_object* v___y_850_; size_t v___y_907_; lean_object* v___y_908_; lean_object* v___y_909_; lean_object* v___y_920_; 
v___x_845_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_Lock_section_x3f(v_a_737_, v_lang_720_);
if (lean_obj_tag(v___x_845_) == 0)
{
lean_object* v___x_1024_; 
v___x_1024_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__9));
v___y_920_ = v___x_1024_;
goto v___jp_919_;
}
else
{
lean_object* v_val_1025_; 
v_val_1025_ = lean_ctor_get(v___x_845_, 0);
lean_inc(v_val_1025_);
v___y_920_ = v_val_1025_;
goto v___jp_919_;
}
v___jp_759_:
{
lean_object* v___x_764_; 
v___x_764_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_functionStatus(v_backend_697_, v_root_719_, v_fst_755_, v_a_737_);
lean_dec(v_a_737_);
if (lean_obj_tag(v___x_764_) == 0)
{
lean_object* v_a_765_; lean_object* v___x_767_; uint8_t v_isShared_768_; uint8_t v_isSharedCheck_836_; 
v_a_765_ = lean_ctor_get(v___x_764_, 0);
v_isSharedCheck_836_ = !lean_is_exclusive(v___x_764_);
if (v_isSharedCheck_836_ == 0)
{
v___x_767_ = v___x_764_;
v_isShared_768_ = v_isSharedCheck_836_;
goto v_resetjp_766_;
}
else
{
lean_inc(v_a_765_);
lean_dec(v___x_764_);
v___x_767_ = lean_box(0);
v_isShared_768_ = v_isSharedCheck_836_;
goto v_resetjp_766_;
}
v_resetjp_766_:
{
if (lean_obj_tag(v_a_765_) == 0)
{
lean_object* v_a_769_; lean_object* v___x_771_; uint8_t v_isShared_772_; uint8_t v_isSharedCheck_779_; 
lean_dec_ref(v___y_762_);
lean_dec_ref(v___y_761_);
lean_del_object(v___x_757_);
v_a_769_ = lean_ctor_get(v_a_765_, 0);
v_isSharedCheck_779_ = !lean_is_exclusive(v_a_765_);
if (v_isSharedCheck_779_ == 0)
{
v___x_771_ = v_a_765_;
v_isShared_772_ = v_isSharedCheck_779_;
goto v_resetjp_770_;
}
else
{
lean_inc(v_a_769_);
lean_dec(v_a_765_);
v___x_771_ = lean_box(0);
v_isShared_772_ = v_isSharedCheck_779_;
goto v_resetjp_770_;
}
v_resetjp_770_:
{
lean_object* v___x_774_; 
if (v_isShared_772_ == 0)
{
v___x_774_ = v___x_771_;
goto v_reusejp_773_;
}
else
{
lean_object* v_reuseFailAlloc_778_; 
v_reuseFailAlloc_778_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_778_, 0, v_a_769_);
v___x_774_ = v_reuseFailAlloc_778_;
goto v_reusejp_773_;
}
v_reusejp_773_:
{
lean_object* v___x_776_; 
if (v_isShared_768_ == 0)
{
lean_ctor_set(v___x_767_, 0, v___x_774_);
v___x_776_ = v___x_767_;
goto v_reusejp_775_;
}
else
{
lean_object* v_reuseFailAlloc_777_; 
v_reuseFailAlloc_777_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_777_, 0, v___x_774_);
v___x_776_ = v_reuseFailAlloc_777_;
goto v_reusejp_775_;
}
v_reusejp_775_:
{
return v___x_776_;
}
}
}
}
else
{
lean_del_object(v___x_767_);
if (v_json_700_ == 0)
{
lean_object* v_a_780_; lean_object* v_rows_781_; size_t v_sz_782_; lean_object* v___x_783_; 
lean_del_object(v___x_757_);
v_a_780_ = lean_ctor_get(v_a_765_, 0);
lean_inc(v_a_780_);
lean_dec_ref_known(v_a_765_, 1);
v_rows_781_ = lean_ctor_get(v_a_780_, 0);
v_sz_782_ = lean_array_size(v_rows_781_);
v___x_783_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(v_rows_781_, v_sz_782_, v___y_760_, v___y_763_);
if (lean_obj_tag(v___x_783_) == 0)
{
lean_object* v_a_784_; lean_object* v___x_786_; uint8_t v_isShared_787_; uint8_t v_isSharedCheck_799_; 
v_a_784_ = lean_ctor_get(v___x_783_, 0);
v_isSharedCheck_799_ = !lean_is_exclusive(v___x_783_);
if (v_isSharedCheck_799_ == 0)
{
v___x_786_ = v___x_783_;
v_isShared_787_ = v_isSharedCheck_799_;
goto v_resetjp_785_;
}
else
{
lean_inc(v_a_784_);
lean_dec(v___x_783_);
v___x_786_ = lean_box(0);
v_isShared_787_ = v_isSharedCheck_799_;
goto v_resetjp_785_;
}
v_resetjp_785_:
{
if (lean_obj_tag(v_a_784_) == 0)
{
lean_object* v_a_788_; lean_object* v___x_790_; uint8_t v_isShared_791_; uint8_t v_isSharedCheck_798_; 
lean_dec(v_a_780_);
lean_dec_ref(v___y_762_);
lean_dec_ref(v___y_761_);
v_a_788_ = lean_ctor_get(v_a_784_, 0);
v_isSharedCheck_798_ = !lean_is_exclusive(v_a_784_);
if (v_isSharedCheck_798_ == 0)
{
v___x_790_ = v_a_784_;
v_isShared_791_ = v_isSharedCheck_798_;
goto v_resetjp_789_;
}
else
{
lean_inc(v_a_788_);
lean_dec(v_a_784_);
v___x_790_ = lean_box(0);
v_isShared_791_ = v_isSharedCheck_798_;
goto v_resetjp_789_;
}
v_resetjp_789_:
{
lean_object* v___x_793_; 
if (v_isShared_791_ == 0)
{
v___x_793_ = v___x_790_;
goto v_reusejp_792_;
}
else
{
lean_object* v_reuseFailAlloc_797_; 
v_reuseFailAlloc_797_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_797_, 0, v_a_788_);
v___x_793_ = v_reuseFailAlloc_797_;
goto v_reusejp_792_;
}
v_reusejp_792_:
{
lean_object* v___x_795_; 
if (v_isShared_787_ == 0)
{
lean_ctor_set(v___x_786_, 0, v___x_793_);
v___x_795_ = v___x_786_;
goto v_reusejp_794_;
}
else
{
lean_object* v_reuseFailAlloc_796_; 
v_reuseFailAlloc_796_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_796_, 0, v___x_793_);
v___x_795_ = v_reuseFailAlloc_796_;
goto v_reusejp_794_;
}
v_reusejp_794_:
{
return v___x_795_;
}
}
}
}
else
{
lean_dec_ref_known(v_a_784_, 1);
lean_del_object(v___x_786_);
v___y_709_ = v___y_761_;
v___y_710_ = v___y_762_;
v___y_711_ = v_a_780_;
goto v___jp_708_;
}
}
}
else
{
lean_object* v_a_800_; lean_object* v___x_802_; uint8_t v_isShared_803_; uint8_t v_isSharedCheck_807_; 
lean_dec(v_a_780_);
lean_dec_ref(v___y_762_);
lean_dec_ref(v___y_761_);
v_a_800_ = lean_ctor_get(v___x_783_, 0);
v_isSharedCheck_807_ = !lean_is_exclusive(v___x_783_);
if (v_isSharedCheck_807_ == 0)
{
v___x_802_ = v___x_783_;
v_isShared_803_ = v_isSharedCheck_807_;
goto v_resetjp_801_;
}
else
{
lean_inc(v_a_800_);
lean_dec(v___x_783_);
v___x_802_ = lean_box(0);
v_isShared_803_ = v_isSharedCheck_807_;
goto v_resetjp_801_;
}
v_resetjp_801_:
{
lean_object* v___x_805_; 
if (v_isShared_803_ == 0)
{
v___x_805_ = v___x_802_;
goto v_reusejp_804_;
}
else
{
lean_object* v_reuseFailAlloc_806_; 
v_reuseFailAlloc_806_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_806_, 0, v_a_800_);
v___x_805_ = v_reuseFailAlloc_806_;
goto v_reusejp_804_;
}
v_reusejp_804_:
{
return v___x_805_;
}
}
}
}
else
{
lean_object* v_a_808_; lean_object* v_rows_809_; lean_object* v___x_810_; lean_object* v___x_811_; lean_object* v___x_813_; 
v_a_808_ = lean_ctor_get(v_a_765_, 0);
lean_inc(v_a_808_);
lean_dec_ref_known(v_a_765_, 1);
v_rows_809_ = lean_ctor_get(v_a_808_, 0);
v___x_810_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__2));
lean_inc_ref(v___y_762_);
v___x_811_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1(v___y_762_);
if (v_isShared_758_ == 0)
{
lean_ctor_set(v___x_757_, 1, v___x_811_);
lean_ctor_set(v___x_757_, 0, v___x_810_);
v___x_813_ = v___x_757_;
goto v_reusejp_812_;
}
else
{
lean_object* v_reuseFailAlloc_835_; 
v_reuseFailAlloc_835_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_835_, 0, v___x_810_);
lean_ctor_set(v_reuseFailAlloc_835_, 1, v___x_811_);
v___x_813_ = v_reuseFailAlloc_835_;
goto v_reusejp_812_;
}
v_reusejp_812_:
{
lean_object* v___x_814_; lean_object* v___x_815_; lean_object* v___x_816_; lean_object* v___x_817_; lean_object* v___x_818_; lean_object* v___x_819_; lean_object* v___x_820_; lean_object* v___x_821_; lean_object* v___x_822_; lean_object* v___x_823_; lean_object* v___x_824_; lean_object* v___x_825_; lean_object* v___x_826_; 
v___x_814_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__3));
lean_inc_ref(v___y_761_);
v___x_815_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__2(v___y_761_);
v___x_816_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_816_, 0, v___x_814_);
lean_ctor_set(v___x_816_, 1, v___x_815_);
v___x_817_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__4));
lean_inc_ref(v_rows_809_);
v___x_818_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__3(v_rows_809_);
v___x_819_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_819_, 0, v___x_817_);
lean_ctor_set(v___x_819_, 1, v___x_818_);
v___x_820_ = lean_box(0);
v___x_821_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_821_, 0, v___x_819_);
lean_ctor_set(v___x_821_, 1, v___x_820_);
v___x_822_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_822_, 0, v___x_816_);
lean_ctor_set(v___x_822_, 1, v___x_821_);
v___x_823_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_823_, 0, v___x_813_);
lean_ctor_set(v___x_823_, 1, v___x_822_);
v___x_824_ = l_Lean_Json_mkObj(v___x_823_);
lean_dec_ref_known(v___x_823_, 2);
v___x_825_ = l_Lean_Json_compress(v___x_824_);
v___x_826_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_825_);
if (lean_obj_tag(v___x_826_) == 0)
{
lean_dec_ref_known(v___x_826_, 1);
v___y_709_ = v___y_761_;
v___y_710_ = v___y_762_;
v___y_711_ = v_a_808_;
goto v___jp_708_;
}
else
{
lean_object* v_a_827_; lean_object* v___x_829_; uint8_t v_isShared_830_; uint8_t v_isSharedCheck_834_; 
lean_dec(v_a_808_);
lean_dec_ref(v___y_762_);
lean_dec_ref(v___y_761_);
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
v_reuseFailAlloc_833_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
}
}
else
{
lean_object* v_a_837_; lean_object* v___x_839_; uint8_t v_isShared_840_; uint8_t v_isSharedCheck_844_; 
lean_dec_ref(v___y_762_);
lean_dec_ref(v___y_761_);
lean_del_object(v___x_757_);
v_a_837_ = lean_ctor_get(v___x_764_, 0);
v_isSharedCheck_844_ = !lean_is_exclusive(v___x_764_);
if (v_isSharedCheck_844_ == 0)
{
v___x_839_ = v___x_764_;
v_isShared_840_ = v_isSharedCheck_844_;
goto v_resetjp_838_;
}
else
{
lean_inc(v_a_837_);
lean_dec(v___x_764_);
v___x_839_ = lean_box(0);
v_isShared_840_ = v_isSharedCheck_844_;
goto v_resetjp_838_;
}
v_resetjp_838_:
{
lean_object* v___x_842_; 
if (v_isShared_840_ == 0)
{
v___x_842_ = v___x_839_;
goto v_reusejp_841_;
}
else
{
lean_object* v_reuseFailAlloc_843_; 
v_reuseFailAlloc_843_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_843_, 0, v_a_837_);
v___x_842_ = v_reuseFailAlloc_843_;
goto v_reusejp_841_;
}
v_reusejp_841_:
{
return v___x_842_;
}
}
}
}
v___jp_846_:
{
size_t v_sz_851_; lean_object* v_stale_852_; lean_object* v___x_853_; 
v_sz_851_ = lean_array_size(v___y_850_);
v_stale_852_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_statusCommand_spec__0(v_sz_851_, v___y_847_, v___y_850_);
lean_inc(v_fst_755_);
lean_inc_ref(v_root_719_);
lean_inc_ref(v_backend_697_);
v___x_853_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(v_backend_697_, v_root_719_, v_fst_755_);
if (lean_obj_tag(v___x_853_) == 0)
{
lean_object* v_a_854_; lean_object* v___x_856_; uint8_t v_isShared_857_; uint8_t v_isSharedCheck_897_; 
v_a_854_ = lean_ctor_get(v___x_853_, 0);
v_isSharedCheck_897_ = !lean_is_exclusive(v___x_853_);
if (v_isSharedCheck_897_ == 0)
{
v___x_856_ = v___x_853_;
v_isShared_857_ = v_isSharedCheck_897_;
goto v_resetjp_855_;
}
else
{
lean_inc(v_a_854_);
lean_dec(v___x_853_);
v___x_856_ = lean_box(0);
v_isShared_857_ = v_isSharedCheck_897_;
goto v_resetjp_855_;
}
v_resetjp_855_:
{
if (lean_obj_tag(v_a_854_) == 0)
{
lean_object* v_a_858_; lean_object* v___x_860_; uint8_t v_isShared_861_; uint8_t v_isSharedCheck_868_; 
lean_dec_ref(v_stale_852_);
lean_dec_ref(v___y_848_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_858_ = lean_ctor_get(v_a_854_, 0);
v_isSharedCheck_868_ = !lean_is_exclusive(v_a_854_);
if (v_isSharedCheck_868_ == 0)
{
v___x_860_ = v_a_854_;
v_isShared_861_ = v_isSharedCheck_868_;
goto v_resetjp_859_;
}
else
{
lean_inc(v_a_858_);
lean_dec(v_a_854_);
v___x_860_ = lean_box(0);
v_isShared_861_ = v_isSharedCheck_868_;
goto v_resetjp_859_;
}
v_resetjp_859_:
{
lean_object* v___x_863_; 
if (v_isShared_861_ == 0)
{
v___x_863_ = v___x_860_;
goto v_reusejp_862_;
}
else
{
lean_object* v_reuseFailAlloc_867_; 
v_reuseFailAlloc_867_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_867_, 0, v_a_858_);
v___x_863_ = v_reuseFailAlloc_867_;
goto v_reusejp_862_;
}
v_reusejp_862_:
{
lean_object* v___x_865_; 
if (v_isShared_857_ == 0)
{
lean_ctor_set(v___x_856_, 0, v___x_863_);
v___x_865_ = v___x_856_;
goto v_reusejp_864_;
}
else
{
lean_object* v_reuseFailAlloc_866_; 
v_reuseFailAlloc_866_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_866_, 0, v___x_863_);
v___x_865_ = v_reuseFailAlloc_866_;
goto v_reusejp_864_;
}
v_reusejp_864_:
{
return v___x_865_;
}
}
}
}
else
{
lean_object* v_a_869_; lean_object* v_theorems_870_; 
lean_del_object(v___x_856_);
v_a_869_ = lean_ctor_get(v_a_854_, 0);
lean_inc(v_a_869_);
lean_dec_ref_known(v_a_854_, 1);
v_theorems_870_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status(v___x_845_, v_a_869_, v_stale_852_, v_require_699_);
lean_dec_ref(v_stale_852_);
lean_dec(v_a_869_);
lean_dec(v___x_845_);
if (v_json_700_ == 0)
{
size_t v_sz_871_; lean_object* v___x_872_; 
v_sz_871_ = lean_array_size(v_theorems_870_);
v___x_872_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4(v_theorems_870_, v_sz_871_, v___y_847_, v___y_849_);
if (lean_obj_tag(v___x_872_) == 0)
{
lean_object* v_a_873_; lean_object* v___x_875_; uint8_t v_isShared_876_; uint8_t v_isSharedCheck_888_; 
v_a_873_ = lean_ctor_get(v___x_872_, 0);
v_isSharedCheck_888_ = !lean_is_exclusive(v___x_872_);
if (v_isSharedCheck_888_ == 0)
{
v___x_875_ = v___x_872_;
v_isShared_876_ = v_isSharedCheck_888_;
goto v_resetjp_874_;
}
else
{
lean_inc(v_a_873_);
lean_dec(v___x_872_);
v___x_875_ = lean_box(0);
v_isShared_876_ = v_isSharedCheck_888_;
goto v_resetjp_874_;
}
v_resetjp_874_:
{
if (lean_obj_tag(v_a_873_) == 0)
{
lean_object* v_a_877_; lean_object* v___x_879_; uint8_t v_isShared_880_; uint8_t v_isSharedCheck_887_; 
lean_dec_ref(v_theorems_870_);
lean_dec_ref(v___y_848_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_877_ = lean_ctor_get(v_a_873_, 0);
v_isSharedCheck_887_ = !lean_is_exclusive(v_a_873_);
if (v_isSharedCheck_887_ == 0)
{
v___x_879_ = v_a_873_;
v_isShared_880_ = v_isSharedCheck_887_;
goto v_resetjp_878_;
}
else
{
lean_inc(v_a_877_);
lean_dec(v_a_873_);
v___x_879_ = lean_box(0);
v_isShared_880_ = v_isSharedCheck_887_;
goto v_resetjp_878_;
}
v_resetjp_878_:
{
lean_object* v___x_882_; 
if (v_isShared_880_ == 0)
{
v___x_882_ = v___x_879_;
goto v_reusejp_881_;
}
else
{
lean_object* v_reuseFailAlloc_886_; 
v_reuseFailAlloc_886_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_886_, 0, v_a_877_);
v___x_882_ = v_reuseFailAlloc_886_;
goto v_reusejp_881_;
}
v_reusejp_881_:
{
lean_object* v___x_884_; 
if (v_isShared_876_ == 0)
{
lean_ctor_set(v___x_875_, 0, v___x_882_);
v___x_884_ = v___x_875_;
goto v_reusejp_883_;
}
else
{
lean_object* v_reuseFailAlloc_885_; 
v_reuseFailAlloc_885_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_885_, 0, v___x_882_);
v___x_884_ = v_reuseFailAlloc_885_;
goto v_reusejp_883_;
}
v_reusejp_883_:
{
return v___x_884_;
}
}
}
}
else
{
lean_dec_ref_known(v_a_873_, 1);
lean_del_object(v___x_875_);
v___y_760_ = v___y_847_;
v___y_761_ = v_theorems_870_;
v___y_762_ = v___y_848_;
v___y_763_ = v___y_849_;
goto v___jp_759_;
}
}
}
else
{
lean_object* v_a_889_; lean_object* v___x_891_; uint8_t v_isShared_892_; uint8_t v_isSharedCheck_896_; 
lean_dec_ref(v_theorems_870_);
lean_dec_ref(v___y_848_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_889_ = lean_ctor_get(v___x_872_, 0);
v_isSharedCheck_896_ = !lean_is_exclusive(v___x_872_);
if (v_isSharedCheck_896_ == 0)
{
v___x_891_ = v___x_872_;
v_isShared_892_ = v_isSharedCheck_896_;
goto v_resetjp_890_;
}
else
{
lean_inc(v_a_889_);
lean_dec(v___x_872_);
v___x_891_ = lean_box(0);
v_isShared_892_ = v_isSharedCheck_896_;
goto v_resetjp_890_;
}
v_resetjp_890_:
{
lean_object* v___x_894_; 
if (v_isShared_892_ == 0)
{
v___x_894_ = v___x_891_;
goto v_reusejp_893_;
}
else
{
lean_object* v_reuseFailAlloc_895_; 
v_reuseFailAlloc_895_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_895_, 0, v_a_889_);
v___x_894_ = v_reuseFailAlloc_895_;
goto v_reusejp_893_;
}
v_reusejp_893_:
{
return v___x_894_;
}
}
}
}
else
{
v___y_760_ = v___y_847_;
v___y_761_ = v_theorems_870_;
v___y_762_ = v___y_848_;
v___y_763_ = v___y_849_;
goto v___jp_759_;
}
}
}
}
else
{
lean_object* v_a_898_; lean_object* v___x_900_; uint8_t v_isShared_901_; uint8_t v_isSharedCheck_905_; 
lean_dec_ref(v_stale_852_);
lean_dec_ref(v___y_848_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_898_ = lean_ctor_get(v___x_853_, 0);
v_isSharedCheck_905_ = !lean_is_exclusive(v___x_853_);
if (v_isSharedCheck_905_ == 0)
{
v___x_900_ = v___x_853_;
v_isShared_901_ = v_isSharedCheck_905_;
goto v_resetjp_899_;
}
else
{
lean_inc(v_a_898_);
lean_dec(v___x_853_);
v___x_900_ = lean_box(0);
v_isShared_901_ = v_isSharedCheck_905_;
goto v_resetjp_899_;
}
v_resetjp_899_:
{
lean_object* v___x_903_; 
if (v_isShared_901_ == 0)
{
v___x_903_ = v___x_900_;
goto v_reusejp_902_;
}
else
{
lean_object* v_reuseFailAlloc_904_; 
v_reuseFailAlloc_904_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_904_, 0, v_a_898_);
v___x_903_ = v_reuseFailAlloc_904_;
goto v_reusejp_902_;
}
v_reusejp_902_:
{
return v___x_903_;
}
}
}
}
v___jp_906_:
{
lean_object* v___x_910_; lean_object* v___x_911_; lean_object* v___x_912_; uint8_t v___x_913_; 
v___x_910_ = lean_unsigned_to_nat(0u);
v___x_911_ = lean_array_get_size(v___y_908_);
v___x_912_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__5));
v___x_913_ = lean_nat_dec_lt(v___x_910_, v___x_911_);
if (v___x_913_ == 0)
{
v___y_847_ = v___y_907_;
v___y_848_ = v___y_908_;
v___y_849_ = v___y_909_;
v___y_850_ = v___x_912_;
goto v___jp_846_;
}
else
{
uint8_t v___x_914_; 
v___x_914_ = lean_nat_dec_le(v___x_911_, v___x_911_);
if (v___x_914_ == 0)
{
if (v___x_913_ == 0)
{
v___y_847_ = v___y_907_;
v___y_848_ = v___y_908_;
v___y_849_ = v___y_909_;
v___y_850_ = v___x_912_;
goto v___jp_846_;
}
else
{
size_t v___x_915_; lean_object* v___x_916_; 
v___x_915_ = lean_usize_of_nat(v___x_911_);
v___x_916_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5(v___y_908_, v___y_907_, v___x_915_, v___x_912_);
v___y_847_ = v___y_907_;
v___y_848_ = v___y_908_;
v___y_849_ = v___y_909_;
v___y_850_ = v___x_916_;
goto v___jp_846_;
}
}
else
{
size_t v___x_917_; lean_object* v___x_918_; 
v___x_917_ = lean_usize_of_nat(v___x_911_);
v___x_918_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_statusCommand_spec__5(v___y_908_, v___y_907_, v___x_917_, v___x_912_);
v___y_847_ = v___y_907_;
v___y_848_ = v___y_908_;
v___y_849_ = v___y_909_;
v___y_850_ = v___x_918_;
goto v___jp_846_;
}
}
}
v___jp_919_:
{
lean_object* v___x_921_; 
lean_inc(v_fst_755_);
lean_inc_ref(v_backend_697_);
v___x_921_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_currentSupports(v_backend_697_, v_ctx_698_, v_fst_755_, v___y_920_);
lean_dec_ref(v___y_920_);
if (lean_obj_tag(v___x_921_) == 0)
{
lean_object* v_a_922_; lean_object* v___x_923_; 
v_a_922_ = lean_ctor_get(v___x_921_, 0);
lean_inc(v_a_922_);
lean_dec_ref_known(v___x_921_, 1);
lean_inc_ref(v_root_719_);
v___x_923_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read(v_root_719_);
if (lean_obj_tag(v___x_923_) == 0)
{
lean_object* v_a_924_; lean_object* v___x_926_; uint8_t v_isShared_927_; uint8_t v_isSharedCheck_1007_; 
v_a_924_ = lean_ctor_get(v___x_923_, 0);
v_isSharedCheck_1007_ = !lean_is_exclusive(v___x_923_);
if (v_isSharedCheck_1007_ == 0)
{
v___x_926_ = v___x_923_;
v_isShared_927_ = v_isSharedCheck_1007_;
goto v_resetjp_925_;
}
else
{
lean_inc(v_a_924_);
lean_dec(v___x_923_);
v___x_926_ = lean_box(0);
v_isShared_927_ = v_isSharedCheck_1007_;
goto v_resetjp_925_;
}
v_resetjp_925_:
{
if (lean_obj_tag(v_a_924_) == 0)
{
lean_object* v_a_928_; lean_object* v___x_930_; uint8_t v_isShared_931_; uint8_t v_isSharedCheck_938_; 
lean_dec(v_a_922_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_928_ = lean_ctor_get(v_a_924_, 0);
v_isSharedCheck_938_ = !lean_is_exclusive(v_a_924_);
if (v_isSharedCheck_938_ == 0)
{
v___x_930_ = v_a_924_;
v_isShared_931_ = v_isSharedCheck_938_;
goto v_resetjp_929_;
}
else
{
lean_inc(v_a_928_);
lean_dec(v_a_924_);
v___x_930_ = lean_box(0);
v_isShared_931_ = v_isSharedCheck_938_;
goto v_resetjp_929_;
}
v_resetjp_929_:
{
lean_object* v___x_933_; 
if (v_isShared_931_ == 0)
{
v___x_933_ = v___x_930_;
goto v_reusejp_932_;
}
else
{
lean_object* v_reuseFailAlloc_937_; 
v_reuseFailAlloc_937_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_937_, 0, v_a_928_);
v___x_933_ = v_reuseFailAlloc_937_;
goto v_reusejp_932_;
}
v_reusejp_932_:
{
lean_object* v___x_935_; 
if (v_isShared_927_ == 0)
{
lean_ctor_set(v___x_926_, 0, v___x_933_);
v___x_935_ = v___x_926_;
goto v_reusejp_934_;
}
else
{
lean_object* v_reuseFailAlloc_936_; 
v_reuseFailAlloc_936_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_936_, 0, v___x_933_);
v___x_935_ = v_reuseFailAlloc_936_;
goto v_reusejp_934_;
}
v_reusejp_934_:
{
return v___x_935_;
}
}
}
}
else
{
lean_object* v_a_939_; lean_object* v___x_940_; lean_object* v___x_941_; size_t v_sz_942_; size_t v___x_943_; lean_object* v___x_944_; 
lean_del_object(v___x_926_);
v_a_939_ = lean_ctor_get(v_a_924_, 0);
lean_inc(v_a_939_);
lean_dec_ref_known(v_a_924_, 1);
v___x_940_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(v_a_939_, v_lang_720_);
v___x_941_ = lean_box(0);
v_sz_942_ = lean_array_size(v___x_940_);
v___x_943_ = ((size_t)0ULL);
lean_inc_ref(v_root_719_);
v___x_944_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__8(v_root_719_, v___x_940_, v_sz_942_, v___x_943_, v___x_941_);
lean_dec_ref(v___x_940_);
if (lean_obj_tag(v___x_944_) == 0)
{
lean_object* v_a_945_; lean_object* v___x_947_; uint8_t v_isShared_948_; uint8_t v_isSharedCheck_998_; 
v_a_945_ = lean_ctor_get(v___x_944_, 0);
v_isSharedCheck_998_ = !lean_is_exclusive(v___x_944_);
if (v_isSharedCheck_998_ == 0)
{
v___x_947_ = v___x_944_;
v_isShared_948_ = v_isSharedCheck_998_;
goto v_resetjp_946_;
}
else
{
lean_inc(v_a_945_);
lean_dec(v___x_944_);
v___x_947_ = lean_box(0);
v_isShared_948_ = v_isSharedCheck_998_;
goto v_resetjp_946_;
}
v_resetjp_946_:
{
if (lean_obj_tag(v_a_945_) == 0)
{
lean_object* v_a_949_; lean_object* v___x_951_; uint8_t v_isShared_952_; uint8_t v_isSharedCheck_959_; 
lean_dec(v_a_939_);
lean_dec(v_a_922_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_949_ = lean_ctor_get(v_a_945_, 0);
v_isSharedCheck_959_ = !lean_is_exclusive(v_a_945_);
if (v_isSharedCheck_959_ == 0)
{
v___x_951_ = v_a_945_;
v_isShared_952_ = v_isSharedCheck_959_;
goto v_resetjp_950_;
}
else
{
lean_inc(v_a_949_);
lean_dec(v_a_945_);
v___x_951_ = lean_box(0);
v_isShared_952_ = v_isSharedCheck_959_;
goto v_resetjp_950_;
}
v_resetjp_950_:
{
lean_object* v___x_954_; 
if (v_isShared_952_ == 0)
{
v___x_954_ = v___x_951_;
goto v_reusejp_953_;
}
else
{
lean_object* v_reuseFailAlloc_958_; 
v_reuseFailAlloc_958_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_958_, 0, v_a_949_);
v___x_954_ = v_reuseFailAlloc_958_;
goto v_reusejp_953_;
}
v_reusejp_953_:
{
lean_object* v___x_956_; 
if (v_isShared_948_ == 0)
{
lean_ctor_set(v___x_947_, 0, v___x_954_);
v___x_956_ = v___x_947_;
goto v_reusejp_955_;
}
else
{
lean_object* v_reuseFailAlloc_957_; 
v_reuseFailAlloc_957_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_957_, 0, v___x_954_);
v___x_956_ = v_reuseFailAlloc_957_;
goto v_reusejp_955_;
}
v_reusejp_955_:
{
return v___x_956_;
}
}
}
}
else
{
lean_object* v___x_960_; lean_object* v___x_961_; 
lean_dec_ref_known(v_a_945_, 1);
lean_del_object(v___x_947_);
lean_inc_ref(v_backend_697_);
v___x_960_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(v_backend_697_);
lean_inc(v_fst_755_);
lean_inc_ref(v_lang_720_);
lean_inc_ref(v_root_719_);
v___x_961_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus(v_root_719_, v_lang_720_, v___x_960_, v_a_922_, v_a_939_, v_fst_755_);
lean_dec(v_a_939_);
lean_dec(v_a_922_);
lean_dec_ref(v___x_960_);
if (lean_obj_tag(v___x_961_) == 0)
{
if (v_json_700_ == 0)
{
lean_object* v_a_962_; size_t v_sz_963_; lean_object* v___x_964_; 
v_a_962_ = lean_ctor_get(v___x_961_, 0);
lean_inc(v_a_962_);
lean_dec_ref_known(v___x_961_, 1);
v_sz_963_ = lean_array_size(v_a_962_);
v___x_964_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__6(v_a_962_, v_sz_963_, v___x_943_, v___x_941_);
if (lean_obj_tag(v___x_964_) == 0)
{
lean_object* v_a_965_; lean_object* v___x_967_; uint8_t v_isShared_968_; uint8_t v_isSharedCheck_980_; 
v_a_965_ = lean_ctor_get(v___x_964_, 0);
v_isSharedCheck_980_ = !lean_is_exclusive(v___x_964_);
if (v_isSharedCheck_980_ == 0)
{
v___x_967_ = v___x_964_;
v_isShared_968_ = v_isSharedCheck_980_;
goto v_resetjp_966_;
}
else
{
lean_inc(v_a_965_);
lean_dec(v___x_964_);
v___x_967_ = lean_box(0);
v_isShared_968_ = v_isSharedCheck_980_;
goto v_resetjp_966_;
}
v_resetjp_966_:
{
if (lean_obj_tag(v_a_965_) == 0)
{
lean_object* v_a_969_; lean_object* v___x_971_; uint8_t v_isShared_972_; uint8_t v_isSharedCheck_979_; 
lean_dec(v_a_962_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_969_ = lean_ctor_get(v_a_965_, 0);
v_isSharedCheck_979_ = !lean_is_exclusive(v_a_965_);
if (v_isSharedCheck_979_ == 0)
{
v___x_971_ = v_a_965_;
v_isShared_972_ = v_isSharedCheck_979_;
goto v_resetjp_970_;
}
else
{
lean_inc(v_a_969_);
lean_dec(v_a_965_);
v___x_971_ = lean_box(0);
v_isShared_972_ = v_isSharedCheck_979_;
goto v_resetjp_970_;
}
v_resetjp_970_:
{
lean_object* v___x_974_; 
if (v_isShared_972_ == 0)
{
v___x_974_ = v___x_971_;
goto v_reusejp_973_;
}
else
{
lean_object* v_reuseFailAlloc_978_; 
v_reuseFailAlloc_978_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_978_, 0, v_a_969_);
v___x_974_ = v_reuseFailAlloc_978_;
goto v_reusejp_973_;
}
v_reusejp_973_:
{
lean_object* v___x_976_; 
if (v_isShared_968_ == 0)
{
lean_ctor_set(v___x_967_, 0, v___x_974_);
v___x_976_ = v___x_967_;
goto v_reusejp_975_;
}
else
{
lean_object* v_reuseFailAlloc_977_; 
v_reuseFailAlloc_977_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_977_, 0, v___x_974_);
v___x_976_ = v_reuseFailAlloc_977_;
goto v_reusejp_975_;
}
v_reusejp_975_:
{
return v___x_976_;
}
}
}
}
else
{
lean_dec_ref_known(v_a_965_, 1);
lean_del_object(v___x_967_);
v___y_907_ = v___x_943_;
v___y_908_ = v_a_962_;
v___y_909_ = v___x_941_;
goto v___jp_906_;
}
}
}
else
{
lean_object* v_a_981_; lean_object* v___x_983_; uint8_t v_isShared_984_; uint8_t v_isSharedCheck_988_; 
lean_dec(v_a_962_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_981_ = lean_ctor_get(v___x_964_, 0);
v_isSharedCheck_988_ = !lean_is_exclusive(v___x_964_);
if (v_isSharedCheck_988_ == 0)
{
v___x_983_ = v___x_964_;
v_isShared_984_ = v_isSharedCheck_988_;
goto v_resetjp_982_;
}
else
{
lean_inc(v_a_981_);
lean_dec(v___x_964_);
v___x_983_ = lean_box(0);
v_isShared_984_ = v_isSharedCheck_988_;
goto v_resetjp_982_;
}
v_resetjp_982_:
{
lean_object* v___x_986_; 
if (v_isShared_984_ == 0)
{
v___x_986_ = v___x_983_;
goto v_reusejp_985_;
}
else
{
lean_object* v_reuseFailAlloc_987_; 
v_reuseFailAlloc_987_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_987_, 0, v_a_981_);
v___x_986_ = v_reuseFailAlloc_987_;
goto v_reusejp_985_;
}
v_reusejp_985_:
{
return v___x_986_;
}
}
}
}
else
{
lean_object* v_a_989_; 
v_a_989_ = lean_ctor_get(v___x_961_, 0);
lean_inc(v_a_989_);
lean_dec_ref_known(v___x_961_, 1);
v___y_907_ = v___x_943_;
v___y_908_ = v_a_989_;
v___y_909_ = v___x_941_;
goto v___jp_906_;
}
}
else
{
lean_object* v_a_990_; lean_object* v___x_992_; uint8_t v_isShared_993_; uint8_t v_isSharedCheck_997_; 
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_990_ = lean_ctor_get(v___x_961_, 0);
v_isSharedCheck_997_ = !lean_is_exclusive(v___x_961_);
if (v_isSharedCheck_997_ == 0)
{
v___x_992_ = v___x_961_;
v_isShared_993_ = v_isSharedCheck_997_;
goto v_resetjp_991_;
}
else
{
lean_inc(v_a_990_);
lean_dec(v___x_961_);
v___x_992_ = lean_box(0);
v_isShared_993_ = v_isSharedCheck_997_;
goto v_resetjp_991_;
}
v_resetjp_991_:
{
lean_object* v___x_995_; 
if (v_isShared_993_ == 0)
{
v___x_995_ = v___x_992_;
goto v_reusejp_994_;
}
else
{
lean_object* v_reuseFailAlloc_996_; 
v_reuseFailAlloc_996_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_996_, 0, v_a_990_);
v___x_995_ = v_reuseFailAlloc_996_;
goto v_reusejp_994_;
}
v_reusejp_994_:
{
return v___x_995_;
}
}
}
}
}
}
else
{
lean_object* v_a_999_; lean_object* v___x_1001_; uint8_t v_isShared_1002_; uint8_t v_isSharedCheck_1006_; 
lean_dec(v_a_939_);
lean_dec(v_a_922_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_999_ = lean_ctor_get(v___x_944_, 0);
v_isSharedCheck_1006_ = !lean_is_exclusive(v___x_944_);
if (v_isSharedCheck_1006_ == 0)
{
v___x_1001_ = v___x_944_;
v_isShared_1002_ = v_isSharedCheck_1006_;
goto v_resetjp_1000_;
}
else
{
lean_inc(v_a_999_);
lean_dec(v___x_944_);
v___x_1001_ = lean_box(0);
v_isShared_1002_ = v_isSharedCheck_1006_;
goto v_resetjp_1000_;
}
v_resetjp_1000_:
{
lean_object* v___x_1004_; 
if (v_isShared_1002_ == 0)
{
v___x_1004_ = v___x_1001_;
goto v_reusejp_1003_;
}
else
{
lean_object* v_reuseFailAlloc_1005_; 
v_reuseFailAlloc_1005_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1005_, 0, v_a_999_);
v___x_1004_ = v_reuseFailAlloc_1005_;
goto v_reusejp_1003_;
}
v_reusejp_1003_:
{
return v___x_1004_;
}
}
}
}
}
}
else
{
lean_object* v_a_1008_; lean_object* v___x_1010_; uint8_t v_isShared_1011_; uint8_t v_isSharedCheck_1015_; 
lean_dec(v_a_922_);
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_1008_ = lean_ctor_get(v___x_923_, 0);
v_isSharedCheck_1015_ = !lean_is_exclusive(v___x_923_);
if (v_isSharedCheck_1015_ == 0)
{
v___x_1010_ = v___x_923_;
v_isShared_1011_ = v_isSharedCheck_1015_;
goto v_resetjp_1009_;
}
else
{
lean_inc(v_a_1008_);
lean_dec(v___x_923_);
v___x_1010_ = lean_box(0);
v_isShared_1011_ = v_isSharedCheck_1015_;
goto v_resetjp_1009_;
}
v_resetjp_1009_:
{
lean_object* v___x_1013_; 
if (v_isShared_1011_ == 0)
{
v___x_1013_ = v___x_1010_;
goto v_reusejp_1012_;
}
else
{
lean_object* v_reuseFailAlloc_1014_; 
v_reuseFailAlloc_1014_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1014_, 0, v_a_1008_);
v___x_1013_ = v_reuseFailAlloc_1014_;
goto v_reusejp_1012_;
}
v_reusejp_1012_:
{
return v___x_1013_;
}
}
}
}
else
{
lean_object* v_a_1016_; lean_object* v___x_1018_; uint8_t v_isShared_1019_; uint8_t v_isSharedCheck_1023_; 
lean_dec(v___x_845_);
lean_del_object(v___x_757_);
lean_dec(v_fst_755_);
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_backend_697_);
v_a_1016_ = lean_ctor_get(v___x_921_, 0);
v_isSharedCheck_1023_ = !lean_is_exclusive(v___x_921_);
if (v_isSharedCheck_1023_ == 0)
{
v___x_1018_ = v___x_921_;
v_isShared_1019_ = v_isSharedCheck_1023_;
goto v_resetjp_1017_;
}
else
{
lean_inc(v_a_1016_);
lean_dec(v___x_921_);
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
v_reuseFailAlloc_1022_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
}
}
else
{
lean_object* v_a_1029_; lean_object* v___x_1031_; uint8_t v_isShared_1032_; uint8_t v_isSharedCheck_1036_; 
lean_dec(v_a_737_);
lean_dec_ref(v_root_719_);
lean_dec_ref(v_ctx_698_);
lean_dec_ref(v_backend_697_);
v_a_1029_ = lean_ctor_get(v___x_738_, 0);
v_isSharedCheck_1036_ = !lean_is_exclusive(v___x_738_);
if (v_isSharedCheck_1036_ == 0)
{
v___x_1031_ = v___x_738_;
v_isShared_1032_ = v_isSharedCheck_1036_;
goto v_resetjp_1030_;
}
else
{
lean_inc(v_a_1029_);
lean_dec(v___x_738_);
v___x_1031_ = lean_box(0);
v_isShared_1032_ = v_isSharedCheck_1036_;
goto v_resetjp_1030_;
}
v_resetjp_1030_:
{
lean_object* v___x_1034_; 
if (v_isShared_1032_ == 0)
{
v___x_1034_ = v___x_1031_;
goto v_reusejp_1033_;
}
else
{
lean_object* v_reuseFailAlloc_1035_; 
v_reuseFailAlloc_1035_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1035_, 0, v_a_1029_);
v___x_1034_ = v_reuseFailAlloc_1035_;
goto v_reusejp_1033_;
}
v_reusejp_1033_:
{
return v___x_1034_;
}
}
}
}
}
}
else
{
lean_object* v_a_1038_; lean_object* v___x_1040_; uint8_t v_isShared_1041_; uint8_t v_isSharedCheck_1045_; 
lean_dec_ref(v_root_719_);
lean_dec_ref(v_ctx_698_);
lean_dec_ref(v_backend_697_);
v_a_1038_ = lean_ctor_get(v___x_721_, 0);
v_isSharedCheck_1045_ = !lean_is_exclusive(v___x_721_);
if (v_isSharedCheck_1045_ == 0)
{
v___x_1040_ = v___x_721_;
v_isShared_1041_ = v_isSharedCheck_1045_;
goto v_resetjp_1039_;
}
else
{
lean_inc(v_a_1038_);
lean_dec(v___x_721_);
v___x_1040_ = lean_box(0);
v_isShared_1041_ = v_isSharedCheck_1045_;
goto v_resetjp_1039_;
}
v_resetjp_1039_:
{
lean_object* v___x_1043_; 
if (v_isShared_1041_ == 0)
{
v___x_1043_ = v___x_1040_;
goto v_reusejp_1042_;
}
else
{
lean_object* v_reuseFailAlloc_1044_; 
v_reuseFailAlloc_1044_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1044_, 0, v_a_1038_);
v___x_1043_ = v_reuseFailAlloc_1044_;
goto v_reusejp_1042_;
}
v_reusejp_1042_:
{
return v___x_1043_;
}
}
}
v___jp_702_:
{
lean_object* v___x_703_; lean_object* v___x_704_; 
v___x_703_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0);
v___x_704_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_704_, 0, v___x_703_);
return v___x_704_;
}
v___jp_705_:
{
lean_object* v___x_706_; lean_object* v___x_707_; 
v___x_706_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1);
v___x_707_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_707_, 0, v___x_706_);
return v___x_707_;
}
v___jp_708_:
{
lean_object* v___x_712_; lean_object* v___x_713_; uint8_t v___x_714_; 
v___x_712_ = lean_array_get_size(v___y_710_);
lean_dec_ref(v___y_710_);
v___x_713_ = lean_unsigned_to_nat(0u);
v___x_714_ = lean_nat_dec_eq(v___x_712_, v___x_713_);
if (v___x_714_ == 0)
{
lean_dec_ref(v___y_711_);
lean_dec_ref(v___y_709_);
goto v___jp_705_;
}
else
{
uint8_t v___x_715_; 
v___x_715_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(v_require_699_, v___y_709_);
lean_dec_ref(v___y_709_);
if (v___x_715_ == 0)
{
uint8_t v_stale_716_; 
v_stale_716_ = lean_ctor_get_uint8(v___y_711_, sizeof(void*)*1);
if (v_stale_716_ == 0)
{
uint8_t v_unmet_717_; 
v_unmet_717_ = lean_ctor_get_uint8(v___y_711_, sizeof(void*)*1 + 1);
if (v_unmet_717_ == 0)
{
if (v_require_699_ == 0)
{
lean_dec_ref(v___y_711_);
goto v___jp_702_;
}
else
{
uint8_t v_proved_718_; 
v_proved_718_ = lean_ctor_get_uint8(v___y_711_, sizeof(void*)*1 + 2);
lean_dec_ref(v___y_711_);
if (v_proved_718_ == 0)
{
goto v___jp_705_;
}
else
{
goto v___jp_702_;
}
}
}
else
{
lean_dec_ref(v___y_711_);
goto v___jp_705_;
}
}
else
{
lean_dec_ref(v___y_711_);
goto v___jp_705_;
}
}
else
{
lean_dec_ref(v___y_711_);
goto v___jp_705_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___boxed(lean_object* v_backend_1046_, lean_object* v_ctx_1047_, lean_object* v_require_1048_, lean_object* v_json_1049_, lean_object* v_a_1050_){
_start:
{
uint8_t v_require_boxed_1051_; uint8_t v_json_boxed_1052_; lean_object* v_res_1053_; 
v_require_boxed_1051_ = lean_unbox(v_require_1048_);
v_json_boxed_1052_ = lean_unbox(v_json_1049_);
v_res_1053_ = lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand(v_backend_1046_, v_ctx_1047_, v_require_boxed_1051_, v_json_boxed_1052_);
return v_res_1053_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___lam__0(lean_object* v_00___1054_){
_start:
{
lean_object* v___x_1055_; 
v___x_1055_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__9));
return v___x_1055_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0(uint8_t v___x_1056_, uint8_t v_check_1057_, lean_object* v_as_1058_, size_t v_i_1059_, size_t v_stop_1060_){
_start:
{
uint8_t v___x_1061_; 
v___x_1061_ = lean_usize_dec_eq(v_i_1059_, v_stop_1060_);
if (v___x_1061_ == 0)
{
lean_object* v___x_1062_; lean_object* v_csimp_1063_; uint8_t v___x_1064_; uint8_t v___y_1066_; lean_object* v___x_1070_; lean_object* v___x_1071_; uint8_t v___x_1072_; 
v___x_1062_ = lean_array_uget_borrowed(v_as_1058_, v_i_1059_);
v_csimp_1063_ = lean_ctor_get(v___x_1062_, 6);
v___x_1064_ = 1;
v___x_1070_ = lean_array_get_size(v_csimp_1063_);
v___x_1071_ = lean_unsigned_to_nat(0u);
v___x_1072_ = lean_nat_dec_eq(v___x_1070_, v___x_1071_);
if (v___x_1072_ == 0)
{
v___y_1066_ = v___x_1056_;
goto v___jp_1065_;
}
else
{
v___y_1066_ = v_check_1057_;
goto v___jp_1065_;
}
v___jp_1065_:
{
if (v___y_1066_ == 0)
{
size_t v___x_1067_; size_t v___x_1068_; 
v___x_1067_ = ((size_t)1ULL);
v___x_1068_ = lean_usize_add(v_i_1059_, v___x_1067_);
v_i_1059_ = v___x_1068_;
goto _start;
}
else
{
return v___x_1064_;
}
}
}
else
{
uint8_t v___x_1073_; 
v___x_1073_ = 0;
return v___x_1073_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0___boxed(lean_object* v___x_1074_, lean_object* v_check_1075_, lean_object* v_as_1076_, lean_object* v_i_1077_, lean_object* v_stop_1078_){
_start:
{
uint8_t v___x_7424__boxed_1079_; uint8_t v_check_boxed_1080_; size_t v_i_boxed_1081_; size_t v_stop_boxed_1082_; uint8_t v_res_1083_; lean_object* v_r_1084_; 
v___x_7424__boxed_1079_ = lean_unbox(v___x_1074_);
v_check_boxed_1080_ = lean_unbox(v_check_1075_);
v_i_boxed_1081_ = lean_unbox_usize(v_i_1077_);
lean_dec(v_i_1077_);
v_stop_boxed_1082_ = lean_unbox_usize(v_stop_1078_);
lean_dec(v_stop_1078_);
v_res_1083_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0(v___x_7424__boxed_1079_, v_check_boxed_1080_, v_as_1076_, v_i_boxed_1081_, v_stop_boxed_1082_);
lean_dec_ref(v_as_1076_);
v_r_1084_ = lean_box(v_res_1083_);
return v_r_1084_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1(void){
_start:
{
lean_object* v___x_1086_; lean_object* v___x_1087_; 
v___x_1086_ = lean_box(0);
v___x_1087_ = lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___lam__0(v___x_1086_);
return v___x_1087_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand(lean_object* v_backend_1088_, lean_object* v_ctx_1089_, uint8_t v_check_1090_, uint8_t v_require_1091_){
_start:
{
uint32_t v___y_1094_; uint32_t v___y_1099_; lean_object* v___y_1100_; lean_object* v___y_1101_; lean_object* v___y_1102_; lean_object* v___y_1103_; lean_object* v___y_1104_; lean_object* v___y_1105_; lean_object* v_root_1156_; lean_object* v_lang_1157_; lean_object* v___x_1158_; 
v_root_1156_ = lean_ctor_get(v_ctx_1089_, 1);
v_lang_1157_ = lean_ctor_get(v_backend_1088_, 0);
lean_inc_ref(v_root_1156_);
v___x_1158_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_readLock(v_root_1156_, v_lang_1157_);
if (lean_obj_tag(v___x_1158_) == 0)
{
lean_object* v_a_1159_; lean_object* v___x_1161_; uint8_t v_isShared_1162_; uint8_t v_isSharedCheck_1546_; 
v_a_1159_ = lean_ctor_get(v___x_1158_, 0);
v_isSharedCheck_1546_ = !lean_is_exclusive(v___x_1158_);
if (v_isSharedCheck_1546_ == 0)
{
v___x_1161_ = v___x_1158_;
v_isShared_1162_ = v_isSharedCheck_1546_;
goto v_resetjp_1160_;
}
else
{
lean_inc(v_a_1159_);
lean_dec(v___x_1158_);
v___x_1161_ = lean_box(0);
v_isShared_1162_ = v_isSharedCheck_1546_;
goto v_resetjp_1160_;
}
v_resetjp_1160_:
{
if (lean_obj_tag(v_a_1159_) == 0)
{
lean_object* v_a_1163_; lean_object* v___x_1165_; uint8_t v_isShared_1166_; uint8_t v_isSharedCheck_1173_; 
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1163_ = lean_ctor_get(v_a_1159_, 0);
v_isSharedCheck_1173_ = !lean_is_exclusive(v_a_1159_);
if (v_isSharedCheck_1173_ == 0)
{
v___x_1165_ = v_a_1159_;
v_isShared_1166_ = v_isSharedCheck_1173_;
goto v_resetjp_1164_;
}
else
{
lean_inc(v_a_1163_);
lean_dec(v_a_1159_);
v___x_1165_ = lean_box(0);
v_isShared_1166_ = v_isSharedCheck_1173_;
goto v_resetjp_1164_;
}
v_resetjp_1164_:
{
lean_object* v___x_1168_; 
if (v_isShared_1166_ == 0)
{
v___x_1168_ = v___x_1165_;
goto v_reusejp_1167_;
}
else
{
lean_object* v_reuseFailAlloc_1172_; 
v_reuseFailAlloc_1172_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1172_, 0, v_a_1163_);
v___x_1168_ = v_reuseFailAlloc_1172_;
goto v_reusejp_1167_;
}
v_reusejp_1167_:
{
lean_object* v___x_1170_; 
if (v_isShared_1162_ == 0)
{
lean_ctor_set(v___x_1161_, 0, v___x_1168_);
v___x_1170_ = v___x_1161_;
goto v_reusejp_1169_;
}
else
{
lean_object* v_reuseFailAlloc_1171_; 
v_reuseFailAlloc_1171_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1171_, 0, v___x_1168_);
v___x_1170_ = v_reuseFailAlloc_1171_;
goto v_reusejp_1169_;
}
v_reusejp_1169_:
{
return v___x_1170_;
}
}
}
}
else
{
lean_object* v_a_1174_; lean_object* v___x_1175_; lean_object* v___x_1176_; 
lean_del_object(v___x_1161_);
v_a_1174_ = lean_ctor_get(v_a_1159_, 0);
lean_inc(v_a_1174_);
lean_dec_ref_known(v_a_1159_, 1);
lean_inc_ref_n(v_ctx_1089_, 2);
lean_inc_ref_n(v_backend_1088_, 2);
v___x_1175_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject___boxed), 3, 2);
lean_closure_set(v___x_1175_, 0, v_backend_1088_);
lean_closure_set(v___x_1175_, 1, v_ctx_1089_);
v___x_1176_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(v_backend_1088_, v_ctx_1089_);
if (lean_obj_tag(v___x_1176_) == 0)
{
lean_object* v_a_1177_; lean_object* v___x_1179_; uint8_t v_isShared_1180_; uint8_t v_isSharedCheck_1537_; 
v_a_1177_ = lean_ctor_get(v___x_1176_, 0);
v_isSharedCheck_1537_ = !lean_is_exclusive(v___x_1176_);
if (v_isSharedCheck_1537_ == 0)
{
v___x_1179_ = v___x_1176_;
v_isShared_1180_ = v_isSharedCheck_1537_;
goto v_resetjp_1178_;
}
else
{
lean_inc(v_a_1177_);
lean_dec(v___x_1176_);
v___x_1179_ = lean_box(0);
v_isShared_1180_ = v_isSharedCheck_1537_;
goto v_resetjp_1178_;
}
v_resetjp_1178_:
{
if (lean_obj_tag(v_a_1177_) == 0)
{
lean_object* v_a_1181_; lean_object* v___x_1183_; uint8_t v_isShared_1184_; uint8_t v_isSharedCheck_1191_; 
lean_dec_ref(v___x_1175_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1181_ = lean_ctor_get(v_a_1177_, 0);
v_isSharedCheck_1191_ = !lean_is_exclusive(v_a_1177_);
if (v_isSharedCheck_1191_ == 0)
{
v___x_1183_ = v_a_1177_;
v_isShared_1184_ = v_isSharedCheck_1191_;
goto v_resetjp_1182_;
}
else
{
lean_inc(v_a_1181_);
lean_dec(v_a_1177_);
v___x_1183_ = lean_box(0);
v_isShared_1184_ = v_isSharedCheck_1191_;
goto v_resetjp_1182_;
}
v_resetjp_1182_:
{
lean_object* v___x_1186_; 
if (v_isShared_1184_ == 0)
{
v___x_1186_ = v___x_1183_;
goto v_reusejp_1185_;
}
else
{
lean_object* v_reuseFailAlloc_1190_; 
v_reuseFailAlloc_1190_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1190_, 0, v_a_1181_);
v___x_1186_ = v_reuseFailAlloc_1190_;
goto v_reusejp_1185_;
}
v_reusejp_1185_:
{
lean_object* v___x_1188_; 
if (v_isShared_1180_ == 0)
{
lean_ctor_set(v___x_1179_, 0, v___x_1186_);
v___x_1188_ = v___x_1179_;
goto v_reusejp_1187_;
}
else
{
lean_object* v_reuseFailAlloc_1189_; 
v_reuseFailAlloc_1189_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1189_, 0, v___x_1186_);
v___x_1188_ = v_reuseFailAlloc_1189_;
goto v_reusejp_1187_;
}
v_reusejp_1187_:
{
return v___x_1188_;
}
}
}
}
else
{
lean_object* v_a_1192_; lean_object* v___x_1194_; uint8_t v_isShared_1195_; uint8_t v_isSharedCheck_1536_; 
v_a_1192_ = lean_ctor_get(v_a_1177_, 0);
v_isSharedCheck_1536_ = !lean_is_exclusive(v_a_1177_);
if (v_isSharedCheck_1536_ == 0)
{
v___x_1194_ = v_a_1177_;
v_isShared_1195_ = v_isSharedCheck_1536_;
goto v_resetjp_1193_;
}
else
{
lean_inc(v_a_1192_);
lean_dec(v_a_1177_);
v___x_1194_ = lean_box(0);
v_isShared_1195_ = v_isSharedCheck_1536_;
goto v_resetjp_1193_;
}
v_resetjp_1193_:
{
lean_object* v_fst_1196_; lean_object* v_snd_1197_; lean_object* v___x_1198_; lean_object* v___y_1200_; lean_object* v___y_1201_; lean_object* v___y_1202_; lean_object* v___y_1203_; lean_object* v___y_1204_; lean_object* v___y_1205_; lean_object* v___y_1314_; lean_object* v___y_1315_; lean_object* v___y_1316_; lean_object* v___y_1317_; lean_object* v___y_1318_; lean_object* v___y_1319_; lean_object* v___y_1320_; lean_object* v___y_1321_; lean_object* v___y_1324_; lean_object* v___y_1325_; lean_object* v___y_1326_; lean_object* v___y_1327_; lean_object* v___y_1328_; lean_object* v___y_1329_; lean_object* v___y_1330_; lean_object* v___y_1331_; lean_object* v___y_1334_; lean_object* v___y_1335_; lean_object* v___y_1336_; lean_object* v___y_1396_; lean_object* v___y_1397_; lean_object* v___y_1398_; lean_object* v_fst_1399_; lean_object* v_snd_1400_; lean_object* v___y_1464_; lean_object* v___y_1465_; lean_object* v___y_1466_; lean_object* v___y_1496_; 
v_fst_1196_ = lean_ctor_get(v_a_1192_, 0);
lean_inc(v_fst_1196_);
v_snd_1197_ = lean_ctor_get(v_a_1192_, 1);
lean_inc(v_snd_1197_);
lean_dec(v_a_1192_);
v___x_1198_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_Lock_section_x3f(v_a_1174_, v_lang_1157_);
if (lean_obj_tag(v___x_1198_) == 0)
{
lean_object* v___x_1534_; 
v___x_1534_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1);
v___y_1496_ = v___x_1534_;
goto v___jp_1495_;
}
else
{
lean_object* v_val_1535_; 
v_val_1535_ = lean_ctor_get(v___x_1198_, 0);
lean_inc(v_val_1535_);
v___y_1496_ = v_val_1535_;
goto v___jp_1495_;
}
v___jp_1199_:
{
size_t v_sz_1206_; size_t v___x_1207_; lean_object* v_rows_1208_; lean_object* v___x_1209_; size_t v_sz_1210_; lean_object* v___x_1211_; 
v_sz_1206_ = lean_array_size(v___y_1205_);
v___x_1207_ = ((size_t)0ULL);
v_rows_1208_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(v_sz_1206_, v___x_1207_, v___y_1205_);
v___x_1209_ = lean_box(0);
v_sz_1210_ = lean_array_size(v_rows_1208_);
v___x_1211_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_statusCommand_spec__4(v_rows_1208_, v_sz_1210_, v___x_1207_, v___x_1209_);
if (lean_obj_tag(v___x_1211_) == 0)
{
lean_object* v_a_1212_; lean_object* v___x_1214_; uint8_t v_isShared_1215_; uint8_t v_isSharedCheck_1304_; 
v_a_1212_ = lean_ctor_get(v___x_1211_, 0);
v_isSharedCheck_1304_ = !lean_is_exclusive(v___x_1211_);
if (v_isSharedCheck_1304_ == 0)
{
v___x_1214_ = v___x_1211_;
v_isShared_1215_ = v_isSharedCheck_1304_;
goto v_resetjp_1213_;
}
else
{
lean_inc(v_a_1212_);
lean_dec(v___x_1211_);
v___x_1214_ = lean_box(0);
v_isShared_1215_ = v_isSharedCheck_1304_;
goto v_resetjp_1213_;
}
v_resetjp_1213_:
{
if (lean_obj_tag(v_a_1212_) == 0)
{
lean_object* v_a_1216_; lean_object* v___x_1218_; uint8_t v_isShared_1219_; uint8_t v_isSharedCheck_1226_; 
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1216_ = lean_ctor_get(v_a_1212_, 0);
v_isSharedCheck_1226_ = !lean_is_exclusive(v_a_1212_);
if (v_isSharedCheck_1226_ == 0)
{
v___x_1218_ = v_a_1212_;
v_isShared_1219_ = v_isSharedCheck_1226_;
goto v_resetjp_1217_;
}
else
{
lean_inc(v_a_1216_);
lean_dec(v_a_1212_);
v___x_1218_ = lean_box(0);
v_isShared_1219_ = v_isSharedCheck_1226_;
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
lean_object* v_reuseFailAlloc_1225_; 
v_reuseFailAlloc_1225_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1225_, 0, v_a_1216_);
v___x_1221_ = v_reuseFailAlloc_1225_;
goto v_reusejp_1220_;
}
v_reusejp_1220_:
{
lean_object* v___x_1223_; 
if (v_isShared_1215_ == 0)
{
lean_ctor_set(v___x_1214_, 0, v___x_1221_);
v___x_1223_ = v___x_1214_;
goto v_reusejp_1222_;
}
else
{
lean_object* v_reuseFailAlloc_1224_; 
v_reuseFailAlloc_1224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1224_, 0, v___x_1221_);
v___x_1223_ = v_reuseFailAlloc_1224_;
goto v_reusejp_1222_;
}
v_reusejp_1222_:
{
return v___x_1223_;
}
}
}
}
else
{
lean_object* v___x_1227_; 
lean_dec_ref_known(v_a_1212_, 1);
lean_del_object(v___x_1214_);
lean_inc_ref(v___y_1203_);
lean_inc_ref(v___y_1200_);
lean_inc(v___y_1201_);
lean_inc_ref(v_ctx_1089_);
lean_inc_ref(v_backend_1088_);
v___x_1227_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations(v_backend_1088_, v_ctx_1089_, v___y_1201_, v___y_1200_, v___y_1203_, v_require_1091_);
if (lean_obj_tag(v___x_1227_) == 0)
{
lean_object* v_a_1228_; lean_object* v___x_1230_; uint8_t v_isShared_1231_; uint8_t v_isSharedCheck_1295_; 
v_a_1228_ = lean_ctor_get(v___x_1227_, 0);
v_isSharedCheck_1295_ = !lean_is_exclusive(v___x_1227_);
if (v_isSharedCheck_1295_ == 0)
{
v___x_1230_ = v___x_1227_;
v_isShared_1231_ = v_isSharedCheck_1295_;
goto v_resetjp_1229_;
}
else
{
lean_inc(v_a_1228_);
lean_dec(v___x_1227_);
v___x_1230_ = lean_box(0);
v_isShared_1231_ = v_isSharedCheck_1295_;
goto v_resetjp_1229_;
}
v_resetjp_1229_:
{
if (lean_obj_tag(v_a_1228_) == 0)
{
lean_object* v_a_1232_; lean_object* v___x_1234_; uint8_t v_isShared_1235_; uint8_t v_isSharedCheck_1242_; 
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1232_ = lean_ctor_get(v_a_1228_, 0);
v_isSharedCheck_1242_ = !lean_is_exclusive(v_a_1228_);
if (v_isSharedCheck_1242_ == 0)
{
v___x_1234_ = v_a_1228_;
v_isShared_1235_ = v_isSharedCheck_1242_;
goto v_resetjp_1233_;
}
else
{
lean_inc(v_a_1232_);
lean_dec(v_a_1228_);
v___x_1234_ = lean_box(0);
v_isShared_1235_ = v_isSharedCheck_1242_;
goto v_resetjp_1233_;
}
v_resetjp_1233_:
{
lean_object* v___x_1237_; 
if (v_isShared_1235_ == 0)
{
v___x_1237_ = v___x_1234_;
goto v_reusejp_1236_;
}
else
{
lean_object* v_reuseFailAlloc_1241_; 
v_reuseFailAlloc_1241_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1241_, 0, v_a_1232_);
v___x_1237_ = v_reuseFailAlloc_1241_;
goto v_reusejp_1236_;
}
v_reusejp_1236_:
{
lean_object* v___x_1239_; 
if (v_isShared_1231_ == 0)
{
lean_ctor_set(v___x_1230_, 0, v___x_1237_);
v___x_1239_ = v___x_1230_;
goto v_reusejp_1238_;
}
else
{
lean_object* v_reuseFailAlloc_1240_; 
v_reuseFailAlloc_1240_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1240_, 0, v___x_1237_);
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
else
{
lean_object* v_a_1243_; lean_object* v___x_1244_; 
lean_del_object(v___x_1230_);
v_a_1243_ = lean_ctor_get(v_a_1228_, 0);
lean_inc(v_a_1243_);
lean_dec_ref_known(v_a_1228_, 1);
lean_inc_ref(v_root_1156_);
v___x_1244_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(v_root_1156_);
if (lean_obj_tag(v___x_1244_) == 0)
{
lean_object* v_a_1245_; lean_object* v___x_1247_; uint8_t v_isShared_1248_; uint8_t v_isSharedCheck_1286_; 
v_a_1245_ = lean_ctor_get(v___x_1244_, 0);
v_isSharedCheck_1286_ = !lean_is_exclusive(v___x_1244_);
if (v_isSharedCheck_1286_ == 0)
{
v___x_1247_ = v___x_1244_;
v_isShared_1248_ = v_isSharedCheck_1286_;
goto v_resetjp_1246_;
}
else
{
lean_inc(v_a_1245_);
lean_dec(v___x_1244_);
v___x_1247_ = lean_box(0);
v_isShared_1248_ = v_isSharedCheck_1286_;
goto v_resetjp_1246_;
}
v_resetjp_1246_:
{
if (lean_obj_tag(v_a_1245_) == 0)
{
lean_object* v_a_1249_; lean_object* v___x_1251_; uint8_t v_isShared_1252_; uint8_t v_isSharedCheck_1259_; 
lean_dec(v_a_1243_);
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1249_ = lean_ctor_get(v_a_1245_, 0);
v_isSharedCheck_1259_ = !lean_is_exclusive(v_a_1245_);
if (v_isSharedCheck_1259_ == 0)
{
v___x_1251_ = v_a_1245_;
v_isShared_1252_ = v_isSharedCheck_1259_;
goto v_resetjp_1250_;
}
else
{
lean_inc(v_a_1249_);
lean_dec(v_a_1245_);
v___x_1251_ = lean_box(0);
v_isShared_1252_ = v_isSharedCheck_1259_;
goto v_resetjp_1250_;
}
v_resetjp_1250_:
{
lean_object* v___x_1254_; 
if (v_isShared_1252_ == 0)
{
v___x_1254_ = v___x_1251_;
goto v_reusejp_1253_;
}
else
{
lean_object* v_reuseFailAlloc_1258_; 
v_reuseFailAlloc_1258_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1258_, 0, v_a_1249_);
v___x_1254_ = v_reuseFailAlloc_1258_;
goto v_reusejp_1253_;
}
v_reusejp_1253_:
{
lean_object* v___x_1256_; 
if (v_isShared_1248_ == 0)
{
lean_ctor_set(v___x_1247_, 0, v___x_1254_);
v___x_1256_ = v___x_1247_;
goto v_reusejp_1255_;
}
else
{
lean_object* v_reuseFailAlloc_1257_; 
v_reuseFailAlloc_1257_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1257_, 0, v___x_1254_);
v___x_1256_ = v_reuseFailAlloc_1257_;
goto v_reusejp_1255_;
}
v_reusejp_1255_:
{
return v___x_1256_;
}
}
}
}
else
{
lean_object* v_a_1260_; lean_object* v___x_1261_; 
lean_del_object(v___x_1247_);
v_a_1260_ = lean_ctor_get(v_a_1245_, 0);
lean_inc(v_a_1260_);
lean_dec_ref_known(v_a_1245_, 1);
lean_inc_ref(v_backend_1088_);
v___x_1261_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(v_backend_1088_, v___y_1200_, v_a_1260_);
if (lean_obj_tag(v___x_1261_) == 0)
{
lean_object* v_a_1262_; uint32_t v_code_1263_; lean_object* v_section_x3f_1264_; lean_object* v_translation_x3f_1265_; lean_object* v_section_x3f_1266_; lean_object* v___x_1267_; 
v_a_1262_ = lean_ctor_get(v___x_1261_, 0);
lean_inc(v_a_1262_);
lean_dec_ref_known(v___x_1261_, 1);
v_code_1263_ = lean_ctor_get_uint32(v_a_1243_, sizeof(void*)*2);
v_section_x3f_1264_ = lean_ctor_get(v_a_1243_, 0);
lean_inc(v_section_x3f_1264_);
v_translation_x3f_1265_ = lean_ctor_get(v_a_1243_, 1);
lean_inc(v_translation_x3f_1265_);
lean_dec(v_a_1243_);
v_section_x3f_1266_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge(v___x_1198_, v___y_1200_, v_section_x3f_1264_, v_a_1262_, v___y_1202_, v___y_1204_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1202_);
lean_inc(v_section_x3f_1266_);
lean_inc_ref(v_lang_1157_);
lean_inc_ref(v_root_1156_);
v___x_1267_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_writeLock(v_root_1156_, v_a_1174_, v_lang_1157_, v_section_x3f_1266_);
lean_dec(v_a_1174_);
if (lean_obj_tag(v___x_1267_) == 0)
{
lean_dec_ref_known(v___x_1267_, 1);
if (lean_obj_tag(v_section_x3f_1266_) == 0)
{
lean_object* v___x_1268_; 
v___x_1268_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__1);
v___y_1099_ = v_code_1263_;
v___y_1100_ = v_translation_x3f_1265_;
v___y_1101_ = v___y_1200_;
v___y_1102_ = v___y_1201_;
v___y_1103_ = v___y_1203_;
v___y_1104_ = v_rows_1208_;
v___y_1105_ = v___x_1268_;
goto v___jp_1098_;
}
else
{
lean_object* v_val_1269_; 
v_val_1269_ = lean_ctor_get(v_section_x3f_1266_, 0);
lean_inc(v_val_1269_);
lean_dec_ref_known(v_section_x3f_1266_, 1);
v___y_1099_ = v_code_1263_;
v___y_1100_ = v_translation_x3f_1265_;
v___y_1101_ = v___y_1200_;
v___y_1102_ = v___y_1201_;
v___y_1103_ = v___y_1203_;
v___y_1104_ = v_rows_1208_;
v___y_1105_ = v_val_1269_;
goto v___jp_1098_;
}
}
else
{
lean_object* v_a_1270_; lean_object* v___x_1272_; uint8_t v_isShared_1273_; uint8_t v_isSharedCheck_1277_; 
lean_dec(v_section_x3f_1266_);
lean_dec(v_translation_x3f_1265_);
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1203_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1270_ = lean_ctor_get(v___x_1267_, 0);
v_isSharedCheck_1277_ = !lean_is_exclusive(v___x_1267_);
if (v_isSharedCheck_1277_ == 0)
{
v___x_1272_ = v___x_1267_;
v_isShared_1273_ = v_isSharedCheck_1277_;
goto v_resetjp_1271_;
}
else
{
lean_inc(v_a_1270_);
lean_dec(v___x_1267_);
v___x_1272_ = lean_box(0);
v_isShared_1273_ = v_isSharedCheck_1277_;
goto v_resetjp_1271_;
}
v_resetjp_1271_:
{
lean_object* v___x_1275_; 
if (v_isShared_1273_ == 0)
{
v___x_1275_ = v___x_1272_;
goto v_reusejp_1274_;
}
else
{
lean_object* v_reuseFailAlloc_1276_; 
v_reuseFailAlloc_1276_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1276_, 0, v_a_1270_);
v___x_1275_ = v_reuseFailAlloc_1276_;
goto v_reusejp_1274_;
}
v_reusejp_1274_:
{
return v___x_1275_;
}
}
}
}
else
{
lean_object* v_a_1278_; lean_object* v___x_1280_; uint8_t v_isShared_1281_; uint8_t v_isSharedCheck_1285_; 
lean_dec(v_a_1243_);
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1278_ = lean_ctor_get(v___x_1261_, 0);
v_isSharedCheck_1285_ = !lean_is_exclusive(v___x_1261_);
if (v_isSharedCheck_1285_ == 0)
{
v___x_1280_ = v___x_1261_;
v_isShared_1281_ = v_isSharedCheck_1285_;
goto v_resetjp_1279_;
}
else
{
lean_inc(v_a_1278_);
lean_dec(v___x_1261_);
v___x_1280_ = lean_box(0);
v_isShared_1281_ = v_isSharedCheck_1285_;
goto v_resetjp_1279_;
}
v_resetjp_1279_:
{
lean_object* v___x_1283_; 
if (v_isShared_1281_ == 0)
{
v___x_1283_ = v___x_1280_;
goto v_reusejp_1282_;
}
else
{
lean_object* v_reuseFailAlloc_1284_; 
v_reuseFailAlloc_1284_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1284_, 0, v_a_1278_);
v___x_1283_ = v_reuseFailAlloc_1284_;
goto v_reusejp_1282_;
}
v_reusejp_1282_:
{
return v___x_1283_;
}
}
}
}
}
}
else
{
lean_object* v_a_1287_; lean_object* v___x_1289_; uint8_t v_isShared_1290_; uint8_t v_isSharedCheck_1294_; 
lean_dec(v_a_1243_);
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1287_ = lean_ctor_get(v___x_1244_, 0);
v_isSharedCheck_1294_ = !lean_is_exclusive(v___x_1244_);
if (v_isSharedCheck_1294_ == 0)
{
v___x_1289_ = v___x_1244_;
v_isShared_1290_ = v_isSharedCheck_1294_;
goto v_resetjp_1288_;
}
else
{
lean_inc(v_a_1287_);
lean_dec(v___x_1244_);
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
v_reuseFailAlloc_1293_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
else
{
lean_object* v_a_1296_; lean_object* v___x_1298_; uint8_t v_isShared_1299_; uint8_t v_isSharedCheck_1303_; 
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1296_ = lean_ctor_get(v___x_1227_, 0);
v_isSharedCheck_1303_ = !lean_is_exclusive(v___x_1227_);
if (v_isSharedCheck_1303_ == 0)
{
v___x_1298_ = v___x_1227_;
v_isShared_1299_ = v_isSharedCheck_1303_;
goto v_resetjp_1297_;
}
else
{
lean_inc(v_a_1296_);
lean_dec(v___x_1227_);
v___x_1298_ = lean_box(0);
v_isShared_1299_ = v_isSharedCheck_1303_;
goto v_resetjp_1297_;
}
v_resetjp_1297_:
{
lean_object* v___x_1301_; 
if (v_isShared_1299_ == 0)
{
v___x_1301_ = v___x_1298_;
goto v_reusejp_1300_;
}
else
{
lean_object* v_reuseFailAlloc_1302_; 
v_reuseFailAlloc_1302_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1302_, 0, v_a_1296_);
v___x_1301_ = v_reuseFailAlloc_1302_;
goto v_reusejp_1300_;
}
v_reusejp_1300_:
{
return v___x_1301_;
}
}
}
}
}
}
else
{
lean_object* v_a_1305_; lean_object* v___x_1307_; uint8_t v_isShared_1308_; uint8_t v_isSharedCheck_1312_; 
lean_dec_ref(v_rows_1208_);
lean_dec_ref(v___y_1204_);
lean_dec_ref(v___y_1203_);
lean_dec_ref(v___y_1202_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1305_ = lean_ctor_get(v___x_1211_, 0);
v_isSharedCheck_1312_ = !lean_is_exclusive(v___x_1211_);
if (v_isSharedCheck_1312_ == 0)
{
v___x_1307_ = v___x_1211_;
v_isShared_1308_ = v_isSharedCheck_1312_;
goto v_resetjp_1306_;
}
else
{
lean_inc(v_a_1305_);
lean_dec(v___x_1211_);
v___x_1307_ = lean_box(0);
v_isShared_1308_ = v_isSharedCheck_1312_;
goto v_resetjp_1306_;
}
v_resetjp_1306_:
{
lean_object* v___x_1310_; 
if (v_isShared_1308_ == 0)
{
v___x_1310_ = v___x_1307_;
goto v_reusejp_1309_;
}
else
{
lean_object* v_reuseFailAlloc_1311_; 
v_reuseFailAlloc_1311_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1311_, 0, v_a_1305_);
v___x_1310_ = v_reuseFailAlloc_1311_;
goto v_reusejp_1309_;
}
v_reusejp_1309_:
{
return v___x_1310_;
}
}
}
}
v___jp_1313_:
{
lean_object* v___x_1322_; 
lean_inc_ref(v___y_1319_);
v___x_1322_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(v___y_1315_, v___y_1319_, v___y_1320_, v___y_1321_);
lean_dec(v___y_1321_);
lean_dec(v___y_1315_);
v___y_1200_ = v___y_1314_;
v___y_1201_ = v___y_1316_;
v___y_1202_ = v___y_1318_;
v___y_1203_ = v___y_1317_;
v___y_1204_ = v___y_1319_;
v___y_1205_ = v___x_1322_;
goto v___jp_1199_;
}
v___jp_1323_:
{
uint8_t v___x_1332_; 
v___x_1332_ = lean_nat_dec_le(v___y_1331_, v___y_1324_);
if (v___x_1332_ == 0)
{
lean_dec(v___y_1324_);
lean_inc(v___y_1331_);
v___y_1314_ = v___y_1326_;
v___y_1315_ = v___y_1325_;
v___y_1316_ = v___y_1327_;
v___y_1317_ = v___y_1329_;
v___y_1318_ = v___y_1328_;
v___y_1319_ = v___y_1330_;
v___y_1320_ = v___y_1331_;
v___y_1321_ = v___y_1331_;
goto v___jp_1313_;
}
else
{
v___y_1314_ = v___y_1326_;
v___y_1315_ = v___y_1325_;
v___y_1316_ = v___y_1327_;
v___y_1317_ = v___y_1329_;
v___y_1318_ = v___y_1328_;
v___y_1319_ = v___y_1330_;
v___y_1320_ = v___y_1331_;
v___y_1321_ = v___y_1324_;
goto v___jp_1313_;
}
}
v___jp_1333_:
{
lean_object* v___x_1337_; 
lean_inc_ref(v___y_1334_);
lean_inc_ref(v_root_1156_);
lean_inc_ref(v_backend_1088_);
v___x_1337_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(v_backend_1088_, v_root_1156_, v___y_1334_);
if (lean_obj_tag(v___x_1337_) == 0)
{
lean_object* v_a_1338_; lean_object* v___x_1340_; uint8_t v_isShared_1341_; uint8_t v_isSharedCheck_1386_; 
v_a_1338_ = lean_ctor_get(v___x_1337_, 0);
v_isSharedCheck_1386_ = !lean_is_exclusive(v___x_1337_);
if (v_isSharedCheck_1386_ == 0)
{
v___x_1340_ = v___x_1337_;
v_isShared_1341_ = v_isSharedCheck_1386_;
goto v_resetjp_1339_;
}
else
{
lean_inc(v_a_1338_);
lean_dec(v___x_1337_);
v___x_1340_ = lean_box(0);
v_isShared_1341_ = v_isSharedCheck_1386_;
goto v_resetjp_1339_;
}
v_resetjp_1339_:
{
if (lean_obj_tag(v_a_1338_) == 0)
{
lean_object* v_a_1342_; lean_object* v___x_1344_; uint8_t v_isShared_1345_; uint8_t v_isSharedCheck_1352_; 
lean_dec_ref(v___y_1336_);
lean_dec(v___y_1335_);
lean_dec_ref(v___y_1334_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1342_ = lean_ctor_get(v_a_1338_, 0);
v_isSharedCheck_1352_ = !lean_is_exclusive(v_a_1338_);
if (v_isSharedCheck_1352_ == 0)
{
v___x_1344_ = v_a_1338_;
v_isShared_1345_ = v_isSharedCheck_1352_;
goto v_resetjp_1343_;
}
else
{
lean_inc(v_a_1342_);
lean_dec(v_a_1338_);
v___x_1344_ = lean_box(0);
v_isShared_1345_ = v_isSharedCheck_1352_;
goto v_resetjp_1343_;
}
v_resetjp_1343_:
{
lean_object* v___x_1347_; 
if (v_isShared_1345_ == 0)
{
v___x_1347_ = v___x_1344_;
goto v_reusejp_1346_;
}
else
{
lean_object* v_reuseFailAlloc_1351_; 
v_reuseFailAlloc_1351_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1351_, 0, v_a_1342_);
v___x_1347_ = v_reuseFailAlloc_1351_;
goto v_reusejp_1346_;
}
v_reusejp_1346_:
{
lean_object* v___x_1349_; 
if (v_isShared_1341_ == 0)
{
lean_ctor_set(v___x_1340_, 0, v___x_1347_);
v___x_1349_ = v___x_1340_;
goto v_reusejp_1348_;
}
else
{
lean_object* v_reuseFailAlloc_1350_; 
v_reuseFailAlloc_1350_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1350_, 0, v___x_1347_);
v___x_1349_ = v_reuseFailAlloc_1350_;
goto v_reusejp_1348_;
}
v_reusejp_1348_:
{
return v___x_1349_;
}
}
}
}
else
{
lean_object* v_a_1353_; lean_object* v___x_1354_; 
lean_del_object(v___x_1340_);
v_a_1353_ = lean_ctor_get(v_a_1338_, 0);
lean_inc(v_a_1353_);
lean_dec_ref_known(v_a_1338_, 1);
lean_inc_ref(v_ctx_1089_);
v___x_1354_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge(v_backend_1088_, v_ctx_1089_, v___y_1334_);
if (lean_obj_tag(v___x_1354_) == 0)
{
lean_object* v_a_1355_; lean_object* v___x_1357_; uint8_t v_isShared_1358_; uint8_t v_isSharedCheck_1377_; 
v_a_1355_ = lean_ctor_get(v___x_1354_, 0);
v_isSharedCheck_1377_ = !lean_is_exclusive(v___x_1354_);
if (v_isSharedCheck_1377_ == 0)
{
v___x_1357_ = v___x_1354_;
v_isShared_1358_ = v_isSharedCheck_1377_;
goto v_resetjp_1356_;
}
else
{
lean_inc(v_a_1355_);
lean_dec(v___x_1354_);
v___x_1357_ = lean_box(0);
v_isShared_1358_ = v_isSharedCheck_1377_;
goto v_resetjp_1356_;
}
v_resetjp_1356_:
{
if (lean_obj_tag(v_a_1355_) == 0)
{
lean_object* v_a_1359_; lean_object* v___x_1361_; uint8_t v_isShared_1362_; uint8_t v_isSharedCheck_1369_; 
lean_dec(v_a_1353_);
lean_dec_ref(v___y_1336_);
lean_dec(v___y_1335_);
lean_dec_ref(v___y_1334_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1359_ = lean_ctor_get(v_a_1355_, 0);
v_isSharedCheck_1369_ = !lean_is_exclusive(v_a_1355_);
if (v_isSharedCheck_1369_ == 0)
{
v___x_1361_ = v_a_1355_;
v_isShared_1362_ = v_isSharedCheck_1369_;
goto v_resetjp_1360_;
}
else
{
lean_inc(v_a_1359_);
lean_dec(v_a_1355_);
v___x_1361_ = lean_box(0);
v_isShared_1362_ = v_isSharedCheck_1369_;
goto v_resetjp_1360_;
}
v_resetjp_1360_:
{
lean_object* v___x_1364_; 
if (v_isShared_1362_ == 0)
{
v___x_1364_ = v___x_1361_;
goto v_reusejp_1363_;
}
else
{
lean_object* v_reuseFailAlloc_1368_; 
v_reuseFailAlloc_1368_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1368_, 0, v_a_1359_);
v___x_1364_ = v_reuseFailAlloc_1368_;
goto v_reusejp_1363_;
}
v_reusejp_1363_:
{
lean_object* v___x_1366_; 
if (v_isShared_1358_ == 0)
{
lean_ctor_set(v___x_1357_, 0, v___x_1364_);
v___x_1366_ = v___x_1357_;
goto v_reusejp_1365_;
}
else
{
lean_object* v_reuseFailAlloc_1367_; 
v_reuseFailAlloc_1367_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1367_, 0, v___x_1364_);
v___x_1366_ = v_reuseFailAlloc_1367_;
goto v_reusejp_1365_;
}
v_reusejp_1365_:
{
return v___x_1366_;
}
}
}
}
else
{
lean_object* v_a_1370_; lean_object* v___x_1371_; lean_object* v___x_1372_; uint8_t v___x_1373_; 
lean_del_object(v___x_1357_);
v_a_1370_ = lean_ctor_get(v_a_1355_, 0);
lean_inc(v_a_1370_);
lean_dec_ref_known(v_a_1355_, 1);
v___x_1371_ = lean_array_get_size(v_a_1370_);
v___x_1372_ = lean_unsigned_to_nat(0u);
v___x_1373_ = lean_nat_dec_eq(v___x_1371_, v___x_1372_);
if (v___x_1373_ == 0)
{
lean_object* v___x_1374_; lean_object* v___x_1375_; uint8_t v___x_1376_; 
v___x_1374_ = lean_unsigned_to_nat(1u);
v___x_1375_ = lean_nat_sub(v___x_1371_, v___x_1374_);
v___x_1376_ = lean_nat_dec_le(v___x_1372_, v___x_1375_);
if (v___x_1376_ == 0)
{
lean_inc(v___x_1375_);
v___y_1324_ = v___x_1375_;
v___y_1325_ = v___x_1371_;
v___y_1326_ = v___y_1334_;
v___y_1327_ = v___y_1335_;
v___y_1328_ = v_a_1353_;
v___y_1329_ = v___y_1336_;
v___y_1330_ = v_a_1370_;
v___y_1331_ = v___x_1375_;
goto v___jp_1323_;
}
else
{
v___y_1324_ = v___x_1375_;
v___y_1325_ = v___x_1371_;
v___y_1326_ = v___y_1334_;
v___y_1327_ = v___y_1335_;
v___y_1328_ = v_a_1353_;
v___y_1329_ = v___y_1336_;
v___y_1330_ = v_a_1370_;
v___y_1331_ = v___x_1372_;
goto v___jp_1323_;
}
}
else
{
lean_inc(v_a_1370_);
v___y_1200_ = v___y_1334_;
v___y_1201_ = v___y_1335_;
v___y_1202_ = v_a_1353_;
v___y_1203_ = v___y_1336_;
v___y_1204_ = v_a_1370_;
v___y_1205_ = v_a_1370_;
goto v___jp_1199_;
}
}
}
}
else
{
lean_object* v_a_1378_; lean_object* v___x_1380_; uint8_t v_isShared_1381_; uint8_t v_isSharedCheck_1385_; 
lean_dec(v_a_1353_);
lean_dec_ref(v___y_1336_);
lean_dec(v___y_1335_);
lean_dec_ref(v___y_1334_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1378_ = lean_ctor_get(v___x_1354_, 0);
v_isSharedCheck_1385_ = !lean_is_exclusive(v___x_1354_);
if (v_isSharedCheck_1385_ == 0)
{
v___x_1380_ = v___x_1354_;
v_isShared_1381_ = v_isSharedCheck_1385_;
goto v_resetjp_1379_;
}
else
{
lean_inc(v_a_1378_);
lean_dec(v___x_1354_);
v___x_1380_ = lean_box(0);
v_isShared_1381_ = v_isSharedCheck_1385_;
goto v_resetjp_1379_;
}
v_resetjp_1379_:
{
lean_object* v___x_1383_; 
if (v_isShared_1381_ == 0)
{
v___x_1383_ = v___x_1380_;
goto v_reusejp_1382_;
}
else
{
lean_object* v_reuseFailAlloc_1384_; 
v_reuseFailAlloc_1384_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1384_, 0, v_a_1378_);
v___x_1383_ = v_reuseFailAlloc_1384_;
goto v_reusejp_1382_;
}
v_reusejp_1382_:
{
return v___x_1383_;
}
}
}
}
}
}
else
{
lean_object* v_a_1387_; lean_object* v___x_1389_; uint8_t v_isShared_1390_; uint8_t v_isSharedCheck_1394_; 
lean_dec_ref(v___y_1336_);
lean_dec(v___y_1335_);
lean_dec_ref(v___y_1334_);
lean_dec(v___x_1198_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1387_ = lean_ctor_get(v___x_1337_, 0);
v_isSharedCheck_1394_ = !lean_is_exclusive(v___x_1337_);
if (v_isSharedCheck_1394_ == 0)
{
v___x_1389_ = v___x_1337_;
v_isShared_1390_ = v_isSharedCheck_1394_;
goto v_resetjp_1388_;
}
else
{
lean_inc(v_a_1387_);
lean_dec(v___x_1337_);
v___x_1389_ = lean_box(0);
v_isShared_1390_ = v_isSharedCheck_1394_;
goto v_resetjp_1388_;
}
v_resetjp_1388_:
{
lean_object* v___x_1392_; 
if (v_isShared_1390_ == 0)
{
v___x_1392_ = v___x_1389_;
goto v_reusejp_1391_;
}
else
{
lean_object* v_reuseFailAlloc_1393_; 
v_reuseFailAlloc_1393_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1393_, 0, v_a_1387_);
v___x_1392_ = v_reuseFailAlloc_1393_;
goto v_reusejp_1391_;
}
v_reusejp_1391_:
{
return v___x_1392_;
}
}
}
}
v___jp_1395_:
{
if (v_check_1090_ == 0)
{
lean_object* v___x_1401_; 
lean_dec(v___x_1198_);
lean_del_object(v___x_1194_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
v___x_1401_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync(v_backend_1088_, v_ctx_1089_, v_snd_1400_, v_fst_1399_, v___y_1396_, v___y_1398_, v___y_1397_);
if (lean_obj_tag(v___x_1401_) == 0)
{
lean_object* v_a_1402_; lean_object* v___x_1404_; uint8_t v_isShared_1405_; uint8_t v_isSharedCheck_1421_; 
v_a_1402_ = lean_ctor_get(v___x_1401_, 0);
v_isSharedCheck_1421_ = !lean_is_exclusive(v___x_1401_);
if (v_isSharedCheck_1421_ == 0)
{
v___x_1404_ = v___x_1401_;
v_isShared_1405_ = v_isSharedCheck_1421_;
goto v_resetjp_1403_;
}
else
{
lean_inc(v_a_1402_);
lean_dec(v___x_1401_);
v___x_1404_ = lean_box(0);
v_isShared_1405_ = v_isSharedCheck_1421_;
goto v_resetjp_1403_;
}
v_resetjp_1403_:
{
if (lean_obj_tag(v_a_1402_) == 0)
{
lean_object* v_a_1406_; lean_object* v___x_1408_; uint8_t v_isShared_1409_; uint8_t v_isSharedCheck_1416_; 
v_a_1406_ = lean_ctor_get(v_a_1402_, 0);
v_isSharedCheck_1416_ = !lean_is_exclusive(v_a_1402_);
if (v_isSharedCheck_1416_ == 0)
{
v___x_1408_ = v_a_1402_;
v_isShared_1409_ = v_isSharedCheck_1416_;
goto v_resetjp_1407_;
}
else
{
lean_inc(v_a_1406_);
lean_dec(v_a_1402_);
v___x_1408_ = lean_box(0);
v_isShared_1409_ = v_isSharedCheck_1416_;
goto v_resetjp_1407_;
}
v_resetjp_1407_:
{
lean_object* v___x_1411_; 
if (v_isShared_1409_ == 0)
{
v___x_1411_ = v___x_1408_;
goto v_reusejp_1410_;
}
else
{
lean_object* v_reuseFailAlloc_1415_; 
v_reuseFailAlloc_1415_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1415_, 0, v_a_1406_);
v___x_1411_ = v_reuseFailAlloc_1415_;
goto v_reusejp_1410_;
}
v_reusejp_1410_:
{
lean_object* v___x_1413_; 
if (v_isShared_1405_ == 0)
{
lean_ctor_set(v___x_1404_, 0, v___x_1411_);
v___x_1413_ = v___x_1404_;
goto v_reusejp_1412_;
}
else
{
lean_object* v_reuseFailAlloc_1414_; 
v_reuseFailAlloc_1414_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1414_, 0, v___x_1411_);
v___x_1413_ = v_reuseFailAlloc_1414_;
goto v_reusejp_1412_;
}
v_reusejp_1412_:
{
return v___x_1413_;
}
}
}
}
else
{
lean_object* v___x_1417_; lean_object* v___x_1419_; 
lean_dec_ref_known(v_a_1402_, 1);
v___x_1417_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0);
if (v_isShared_1405_ == 0)
{
lean_ctor_set(v___x_1404_, 0, v___x_1417_);
v___x_1419_ = v___x_1404_;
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
lean_object* v_a_1422_; lean_object* v___x_1424_; uint8_t v_isShared_1425_; uint8_t v_isSharedCheck_1429_; 
v_a_1422_ = lean_ctor_get(v___x_1401_, 0);
v_isSharedCheck_1429_ = !lean_is_exclusive(v___x_1401_);
if (v_isSharedCheck_1429_ == 0)
{
v___x_1424_ = v___x_1401_;
v_isShared_1425_ = v_isSharedCheck_1429_;
goto v_resetjp_1423_;
}
else
{
lean_inc(v_a_1422_);
lean_dec(v___x_1401_);
v___x_1424_ = lean_box(0);
v_isShared_1425_ = v_isSharedCheck_1429_;
goto v_resetjp_1423_;
}
v_resetjp_1423_:
{
lean_object* v___x_1427_; 
if (v_isShared_1425_ == 0)
{
v___x_1427_ = v___x_1424_;
goto v_reusejp_1426_;
}
else
{
lean_object* v_reuseFailAlloc_1428_; 
v_reuseFailAlloc_1428_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1428_, 0, v_a_1422_);
v___x_1427_ = v_reuseFailAlloc_1428_;
goto v_reusejp_1426_;
}
v_reusejp_1426_:
{
return v___x_1427_;
}
}
}
}
else
{
lean_object* v_functionsError_1430_; 
lean_dec(v___y_1397_);
lean_dec_ref(v___y_1396_);
v_functionsError_1430_ = lean_ctor_get(v_fst_1399_, 8);
if (lean_obj_tag(v_functionsError_1430_) == 1)
{
lean_object* v_val_1431_; lean_object* v___x_1432_; 
lean_inc_ref(v_functionsError_1430_);
lean_inc_ref(v_root_1156_);
lean_dec(v_snd_1400_);
lean_dec_ref(v_fst_1399_);
lean_dec_ref(v___y_1398_);
lean_dec(v___x_1198_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_val_1431_ = lean_ctor_get(v_functionsError_1430_, 0);
lean_inc(v_val_1431_);
lean_dec_ref_known(v_functionsError_1430_, 1);
v___x_1432_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_sourceFailure(v_root_1156_, v_val_1431_);
if (lean_obj_tag(v___x_1432_) == 0)
{
lean_object* v_a_1433_; lean_object* v___x_1435_; uint8_t v_isShared_1436_; uint8_t v_isSharedCheck_1443_; 
v_a_1433_ = lean_ctor_get(v___x_1432_, 0);
v_isSharedCheck_1443_ = !lean_is_exclusive(v___x_1432_);
if (v_isSharedCheck_1443_ == 0)
{
v___x_1435_ = v___x_1432_;
v_isShared_1436_ = v_isSharedCheck_1443_;
goto v_resetjp_1434_;
}
else
{
lean_inc(v_a_1433_);
lean_dec(v___x_1432_);
v___x_1435_ = lean_box(0);
v_isShared_1436_ = v_isSharedCheck_1443_;
goto v_resetjp_1434_;
}
v_resetjp_1434_:
{
lean_object* v___x_1438_; 
if (v_isShared_1195_ == 0)
{
lean_ctor_set_tag(v___x_1194_, 0);
lean_ctor_set(v___x_1194_, 0, v_a_1433_);
v___x_1438_ = v___x_1194_;
goto v_reusejp_1437_;
}
else
{
lean_object* v_reuseFailAlloc_1442_; 
v_reuseFailAlloc_1442_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1442_, 0, v_a_1433_);
v___x_1438_ = v_reuseFailAlloc_1442_;
goto v_reusejp_1437_;
}
v_reusejp_1437_:
{
lean_object* v___x_1440_; 
if (v_isShared_1436_ == 0)
{
lean_ctor_set(v___x_1435_, 0, v___x_1438_);
v___x_1440_ = v___x_1435_;
goto v_reusejp_1439_;
}
else
{
lean_object* v_reuseFailAlloc_1441_; 
v_reuseFailAlloc_1441_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1441_, 0, v___x_1438_);
v___x_1440_ = v_reuseFailAlloc_1441_;
goto v_reusejp_1439_;
}
v_reusejp_1439_:
{
return v___x_1440_;
}
}
}
}
else
{
lean_object* v_a_1444_; lean_object* v___x_1446_; uint8_t v_isShared_1447_; uint8_t v_isSharedCheck_1451_; 
lean_del_object(v___x_1194_);
v_a_1444_ = lean_ctor_get(v___x_1432_, 0);
v_isSharedCheck_1451_ = !lean_is_exclusive(v___x_1432_);
if (v_isSharedCheck_1451_ == 0)
{
v___x_1446_ = v___x_1432_;
v_isShared_1447_ = v_isSharedCheck_1451_;
goto v_resetjp_1445_;
}
else
{
lean_inc(v_a_1444_);
lean_dec(v___x_1432_);
v___x_1446_ = lean_box(0);
v_isShared_1447_ = v_isSharedCheck_1451_;
goto v_resetjp_1445_;
}
v_resetjp_1445_:
{
lean_object* v___x_1449_; 
if (v_isShared_1447_ == 0)
{
v___x_1449_ = v___x_1446_;
goto v_reusejp_1448_;
}
else
{
lean_object* v_reuseFailAlloc_1450_; 
v_reuseFailAlloc_1450_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1450_, 0, v_a_1444_);
v___x_1449_ = v_reuseFailAlloc_1450_;
goto v_reusejp_1448_;
}
v_reusejp_1448_:
{
return v___x_1449_;
}
}
}
}
else
{
lean_object* v_blocks_1452_; lean_object* v_functions_1453_; lean_object* v___x_1454_; lean_object* v___x_1455_; uint8_t v___x_1456_; 
lean_del_object(v___x_1194_);
v_blocks_1452_ = lean_ctor_get(v_fst_1399_, 3);
v_functions_1453_ = lean_ctor_get(v_fst_1399_, 7);
v___x_1454_ = lean_array_get_size(v_blocks_1452_);
v___x_1455_ = lean_unsigned_to_nat(0u);
v___x_1456_ = lean_nat_dec_eq(v___x_1454_, v___x_1455_);
if (v___x_1456_ == 0)
{
lean_del_object(v___x_1179_);
v___y_1334_ = v_fst_1399_;
v___y_1335_ = v_snd_1400_;
v___y_1336_ = v___y_1398_;
goto v___jp_1333_;
}
else
{
lean_object* v___x_1457_; uint8_t v___x_1458_; 
v___x_1457_ = lean_array_get_size(v_functions_1453_);
v___x_1458_ = lean_nat_dec_eq(v___x_1457_, v___x_1455_);
if (v___x_1458_ == 0)
{
lean_del_object(v___x_1179_);
v___y_1334_ = v_fst_1399_;
v___y_1335_ = v_snd_1400_;
v___y_1336_ = v___y_1398_;
goto v___jp_1333_;
}
else
{
if (lean_obj_tag(v___x_1198_) == 0)
{
lean_object* v___x_1459_; lean_object* v___x_1461_; 
lean_dec(v_snd_1400_);
lean_dec_ref(v_fst_1399_);
lean_dec_ref(v___y_1398_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v___x_1459_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0);
if (v_isShared_1180_ == 0)
{
lean_ctor_set(v___x_1179_, 0, v___x_1459_);
v___x_1461_ = v___x_1179_;
goto v_reusejp_1460_;
}
else
{
lean_object* v_reuseFailAlloc_1462_; 
v_reuseFailAlloc_1462_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1462_, 0, v___x_1459_);
v___x_1461_ = v_reuseFailAlloc_1462_;
goto v_reusejp_1460_;
}
v_reusejp_1460_:
{
return v___x_1461_;
}
}
else
{
lean_del_object(v___x_1179_);
v___y_1334_ = v_fst_1399_;
v___y_1335_ = v_snd_1400_;
v___y_1336_ = v___y_1398_;
goto v___jp_1333_;
}
}
}
}
}
}
v___jp_1463_:
{
lean_object* v___x_1467_; 
lean_inc_ref(v_ctx_1089_);
lean_inc_ref(v_backend_1088_);
v___x_1467_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_scanProject(v_backend_1088_, v_ctx_1089_);
if (lean_obj_tag(v___x_1467_) == 0)
{
lean_object* v_a_1468_; lean_object* v___x_1470_; uint8_t v_isShared_1471_; uint8_t v_isSharedCheck_1486_; 
v_a_1468_ = lean_ctor_get(v___x_1467_, 0);
v_isSharedCheck_1486_ = !lean_is_exclusive(v___x_1467_);
if (v_isSharedCheck_1486_ == 0)
{
v___x_1470_ = v___x_1467_;
v_isShared_1471_ = v_isSharedCheck_1486_;
goto v_resetjp_1469_;
}
else
{
lean_inc(v_a_1468_);
lean_dec(v___x_1467_);
v___x_1470_ = lean_box(0);
v_isShared_1471_ = v_isSharedCheck_1486_;
goto v_resetjp_1469_;
}
v_resetjp_1469_:
{
if (lean_obj_tag(v_a_1468_) == 0)
{
lean_object* v_a_1472_; lean_object* v___x_1474_; uint8_t v_isShared_1475_; uint8_t v_isSharedCheck_1482_; 
lean_dec_ref(v___y_1466_);
lean_dec(v___y_1465_);
lean_dec_ref(v___y_1464_);
lean_dec(v___x_1198_);
lean_del_object(v___x_1194_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1472_ = lean_ctor_get(v_a_1468_, 0);
v_isSharedCheck_1482_ = !lean_is_exclusive(v_a_1468_);
if (v_isSharedCheck_1482_ == 0)
{
v___x_1474_ = v_a_1468_;
v_isShared_1475_ = v_isSharedCheck_1482_;
goto v_resetjp_1473_;
}
else
{
lean_inc(v_a_1472_);
lean_dec(v_a_1468_);
v___x_1474_ = lean_box(0);
v_isShared_1475_ = v_isSharedCheck_1482_;
goto v_resetjp_1473_;
}
v_resetjp_1473_:
{
lean_object* v___x_1477_; 
if (v_isShared_1475_ == 0)
{
v___x_1477_ = v___x_1474_;
goto v_reusejp_1476_;
}
else
{
lean_object* v_reuseFailAlloc_1481_; 
v_reuseFailAlloc_1481_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1481_, 0, v_a_1472_);
v___x_1477_ = v_reuseFailAlloc_1481_;
goto v_reusejp_1476_;
}
v_reusejp_1476_:
{
lean_object* v___x_1479_; 
if (v_isShared_1471_ == 0)
{
lean_ctor_set(v___x_1470_, 0, v___x_1477_);
v___x_1479_ = v___x_1470_;
goto v_reusejp_1478_;
}
else
{
lean_object* v_reuseFailAlloc_1480_; 
v_reuseFailAlloc_1480_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1480_, 0, v___x_1477_);
v___x_1479_ = v_reuseFailAlloc_1480_;
goto v_reusejp_1478_;
}
v_reusejp_1478_:
{
return v___x_1479_;
}
}
}
}
else
{
lean_object* v_a_1483_; lean_object* v_fst_1484_; lean_object* v_snd_1485_; 
lean_del_object(v___x_1470_);
v_a_1483_ = lean_ctor_get(v_a_1468_, 0);
lean_inc(v_a_1483_);
lean_dec_ref_known(v_a_1468_, 1);
v_fst_1484_ = lean_ctor_get(v_a_1483_, 0);
lean_inc(v_fst_1484_);
v_snd_1485_ = lean_ctor_get(v_a_1483_, 1);
lean_inc(v_snd_1485_);
lean_dec(v_a_1483_);
v___y_1396_ = v___y_1464_;
v___y_1397_ = v___y_1465_;
v___y_1398_ = v___y_1466_;
v_fst_1399_ = v_fst_1484_;
v_snd_1400_ = v_snd_1485_;
goto v___jp_1395_;
}
}
}
else
{
lean_object* v_a_1487_; lean_object* v___x_1489_; uint8_t v_isShared_1490_; uint8_t v_isSharedCheck_1494_; 
lean_dec_ref(v___y_1466_);
lean_dec(v___y_1465_);
lean_dec_ref(v___y_1464_);
lean_dec(v___x_1198_);
lean_del_object(v___x_1194_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1487_ = lean_ctor_get(v___x_1467_, 0);
v_isSharedCheck_1494_ = !lean_is_exclusive(v___x_1467_);
if (v_isSharedCheck_1494_ == 0)
{
v___x_1489_ = v___x_1467_;
v_isShared_1490_ = v_isSharedCheck_1494_;
goto v_resetjp_1488_;
}
else
{
lean_inc(v_a_1487_);
lean_dec(v___x_1467_);
v___x_1489_ = lean_box(0);
v_isShared_1490_ = v_isSharedCheck_1494_;
goto v_resetjp_1488_;
}
v_resetjp_1488_:
{
lean_object* v___x_1492_; 
if (v_isShared_1490_ == 0)
{
v___x_1492_ = v___x_1489_;
goto v_reusejp_1491_;
}
else
{
lean_object* v_reuseFailAlloc_1493_; 
v_reuseFailAlloc_1493_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1493_, 0, v_a_1487_);
v___x_1492_ = v_reuseFailAlloc_1493_;
goto v_reusejp_1491_;
}
v_reusejp_1491_:
{
return v___x_1492_;
}
}
}
}
v___jp_1495_:
{
lean_object* v___x_1497_; lean_object* v___x_1498_; 
v___x_1497_ = lean_box(0);
lean_inc_ref(v___y_1496_);
lean_inc(v_fst_1196_);
lean_inc(v_snd_1197_);
lean_inc_ref(v_ctx_1089_);
lean_inc_ref(v_backend_1088_);
v___x_1498_ = lp_leanfran_x2dcpp_Leanfran_Embed_Sync_sync(v_backend_1088_, v_ctx_1089_, v_snd_1197_, v_fst_1196_, v___y_1496_, v___x_1175_, v___x_1497_);
if (lean_obj_tag(v___x_1498_) == 0)
{
lean_object* v_a_1499_; lean_object* v___x_1501_; uint8_t v_isShared_1502_; uint8_t v_isSharedCheck_1525_; 
v_a_1499_ = lean_ctor_get(v___x_1498_, 0);
v_isSharedCheck_1525_ = !lean_is_exclusive(v___x_1498_);
if (v_isSharedCheck_1525_ == 0)
{
v___x_1501_ = v___x_1498_;
v_isShared_1502_ = v_isSharedCheck_1525_;
goto v_resetjp_1500_;
}
else
{
lean_inc(v_a_1499_);
lean_dec(v___x_1498_);
v___x_1501_ = lean_box(0);
v_isShared_1502_ = v_isSharedCheck_1525_;
goto v_resetjp_1500_;
}
v_resetjp_1500_:
{
if (lean_obj_tag(v_a_1499_) == 0)
{
lean_object* v_a_1503_; lean_object* v___x_1505_; uint8_t v_isShared_1506_; uint8_t v_isSharedCheck_1513_; 
lean_dec_ref(v___y_1496_);
lean_dec(v___x_1198_);
lean_dec(v_snd_1197_);
lean_dec(v_fst_1196_);
lean_del_object(v___x_1194_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1503_ = lean_ctor_get(v_a_1499_, 0);
v_isSharedCheck_1513_ = !lean_is_exclusive(v_a_1499_);
if (v_isSharedCheck_1513_ == 0)
{
v___x_1505_ = v_a_1499_;
v_isShared_1506_ = v_isSharedCheck_1513_;
goto v_resetjp_1504_;
}
else
{
lean_inc(v_a_1503_);
lean_dec(v_a_1499_);
v___x_1505_ = lean_box(0);
v_isShared_1506_ = v_isSharedCheck_1513_;
goto v_resetjp_1504_;
}
v_resetjp_1504_:
{
lean_object* v___x_1508_; 
if (v_isShared_1506_ == 0)
{
v___x_1508_ = v___x_1505_;
goto v_reusejp_1507_;
}
else
{
lean_object* v_reuseFailAlloc_1512_; 
v_reuseFailAlloc_1512_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1512_, 0, v_a_1503_);
v___x_1508_ = v_reuseFailAlloc_1512_;
goto v_reusejp_1507_;
}
v_reusejp_1507_:
{
lean_object* v___x_1510_; 
if (v_isShared_1502_ == 0)
{
lean_ctor_set(v___x_1501_, 0, v___x_1508_);
v___x_1510_ = v___x_1501_;
goto v_reusejp_1509_;
}
else
{
lean_object* v_reuseFailAlloc_1511_; 
v_reuseFailAlloc_1511_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1511_, 0, v___x_1508_);
v___x_1510_ = v_reuseFailAlloc_1511_;
goto v_reusejp_1509_;
}
v_reusejp_1509_:
{
return v___x_1510_;
}
}
}
}
else
{
lean_object* v_functionsError_1514_; 
lean_del_object(v___x_1501_);
v_functionsError_1514_ = lean_ctor_get(v_fst_1196_, 8);
if (lean_obj_tag(v_functionsError_1514_) == 0)
{
lean_object* v_a_1515_; uint8_t v_changed_1516_; 
v_a_1515_ = lean_ctor_get(v_a_1499_, 0);
lean_inc(v_a_1515_);
lean_dec_ref_known(v_a_1499_, 1);
v_changed_1516_ = lean_ctor_get_uint8(v_a_1515_, sizeof(void*)*6);
if (v_changed_1516_ == 0)
{
v___y_1396_ = v___y_1496_;
v___y_1397_ = v___x_1497_;
v___y_1398_ = v_a_1515_;
v_fst_1399_ = v_fst_1196_;
v_snd_1400_ = v_snd_1197_;
goto v___jp_1395_;
}
else
{
if (v_check_1090_ == 0)
{
lean_object* v_functions_1517_; lean_object* v___x_1518_; lean_object* v___x_1519_; uint8_t v___x_1520_; 
v_functions_1517_ = lean_ctor_get(v___y_1496_, 3);
v___x_1518_ = lean_unsigned_to_nat(0u);
v___x_1519_ = lean_array_get_size(v_functions_1517_);
v___x_1520_ = lean_nat_dec_lt(v___x_1518_, v___x_1519_);
if (v___x_1520_ == 0)
{
v___y_1396_ = v___y_1496_;
v___y_1397_ = v___x_1497_;
v___y_1398_ = v_a_1515_;
v_fst_1399_ = v_fst_1196_;
v_snd_1400_ = v_snd_1197_;
goto v___jp_1395_;
}
else
{
if (v___x_1520_ == 0)
{
v___y_1396_ = v___y_1496_;
v___y_1397_ = v___x_1497_;
v___y_1398_ = v_a_1515_;
v_fst_1399_ = v_fst_1196_;
v_snd_1400_ = v_snd_1197_;
goto v___jp_1395_;
}
else
{
size_t v___x_1521_; size_t v___x_1522_; uint8_t v___x_1523_; 
v___x_1521_ = ((size_t)0ULL);
v___x_1522_ = lean_usize_of_nat(v___x_1519_);
v___x_1523_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_syncCommand_spec__0(v_changed_1516_, v_check_1090_, v_functions_1517_, v___x_1521_, v___x_1522_);
if (v___x_1523_ == 0)
{
v___y_1396_ = v___y_1496_;
v___y_1397_ = v___x_1497_;
v___y_1398_ = v_a_1515_;
v_fst_1399_ = v_fst_1196_;
v_snd_1400_ = v_snd_1197_;
goto v___jp_1395_;
}
else
{
lean_dec(v_snd_1197_);
lean_dec(v_fst_1196_);
v___y_1464_ = v___y_1496_;
v___y_1465_ = v___x_1497_;
v___y_1466_ = v_a_1515_;
goto v___jp_1463_;
}
}
}
}
else
{
lean_dec(v_snd_1197_);
lean_dec(v_fst_1196_);
v___y_1464_ = v___y_1496_;
v___y_1465_ = v___x_1497_;
v___y_1466_ = v_a_1515_;
goto v___jp_1463_;
}
}
}
else
{
lean_object* v_a_1524_; 
lean_dec(v_snd_1197_);
lean_dec(v_fst_1196_);
v_a_1524_ = lean_ctor_get(v_a_1499_, 0);
lean_inc(v_a_1524_);
lean_dec_ref_known(v_a_1499_, 1);
v___y_1464_ = v___y_1496_;
v___y_1465_ = v___x_1497_;
v___y_1466_ = v_a_1524_;
goto v___jp_1463_;
}
}
}
}
else
{
lean_object* v_a_1526_; lean_object* v___x_1528_; uint8_t v_isShared_1529_; uint8_t v_isSharedCheck_1533_; 
lean_dec_ref(v___y_1496_);
lean_dec(v___x_1198_);
lean_dec(v_snd_1197_);
lean_dec(v_fst_1196_);
lean_del_object(v___x_1194_);
lean_del_object(v___x_1179_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1526_ = lean_ctor_get(v___x_1498_, 0);
v_isSharedCheck_1533_ = !lean_is_exclusive(v___x_1498_);
if (v_isSharedCheck_1533_ == 0)
{
v___x_1528_ = v___x_1498_;
v_isShared_1529_ = v_isSharedCheck_1533_;
goto v_resetjp_1527_;
}
else
{
lean_inc(v_a_1526_);
lean_dec(v___x_1498_);
v___x_1528_ = lean_box(0);
v_isShared_1529_ = v_isSharedCheck_1533_;
goto v_resetjp_1527_;
}
v_resetjp_1527_:
{
lean_object* v___x_1531_; 
if (v_isShared_1529_ == 0)
{
v___x_1531_ = v___x_1528_;
goto v_reusejp_1530_;
}
else
{
lean_object* v_reuseFailAlloc_1532_; 
v_reuseFailAlloc_1532_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1532_, 0, v_a_1526_);
v___x_1531_ = v_reuseFailAlloc_1532_;
goto v_reusejp_1530_;
}
v_reusejp_1530_:
{
return v___x_1531_;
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
lean_object* v_a_1538_; lean_object* v___x_1540_; uint8_t v_isShared_1541_; uint8_t v_isSharedCheck_1545_; 
lean_dec_ref(v___x_1175_);
lean_dec(v_a_1174_);
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1538_ = lean_ctor_get(v___x_1176_, 0);
v_isSharedCheck_1545_ = !lean_is_exclusive(v___x_1176_);
if (v_isSharedCheck_1545_ == 0)
{
v___x_1540_ = v___x_1176_;
v_isShared_1541_ = v_isSharedCheck_1545_;
goto v_resetjp_1539_;
}
else
{
lean_inc(v_a_1538_);
lean_dec(v___x_1176_);
v___x_1540_ = lean_box(0);
v_isShared_1541_ = v_isSharedCheck_1545_;
goto v_resetjp_1539_;
}
v_resetjp_1539_:
{
lean_object* v___x_1543_; 
if (v_isShared_1541_ == 0)
{
v___x_1543_ = v___x_1540_;
goto v_reusejp_1542_;
}
else
{
lean_object* v_reuseFailAlloc_1544_; 
v_reuseFailAlloc_1544_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1544_, 0, v_a_1538_);
v___x_1543_ = v_reuseFailAlloc_1544_;
goto v_reusejp_1542_;
}
v_reusejp_1542_:
{
return v___x_1543_;
}
}
}
}
}
}
else
{
lean_object* v_a_1547_; lean_object* v___x_1549_; uint8_t v_isShared_1550_; uint8_t v_isSharedCheck_1554_; 
lean_dec_ref(v_ctx_1089_);
lean_dec_ref(v_backend_1088_);
v_a_1547_ = lean_ctor_get(v___x_1158_, 0);
v_isSharedCheck_1554_ = !lean_is_exclusive(v___x_1158_);
if (v_isSharedCheck_1554_ == 0)
{
v___x_1549_ = v___x_1158_;
v_isShared_1550_ = v_isSharedCheck_1554_;
goto v_resetjp_1548_;
}
else
{
lean_inc(v_a_1547_);
lean_dec(v___x_1158_);
v___x_1549_ = lean_box(0);
v_isShared_1550_ = v_isSharedCheck_1554_;
goto v_resetjp_1548_;
}
v_resetjp_1548_:
{
lean_object* v___x_1552_; 
if (v_isShared_1550_ == 0)
{
v___x_1552_ = v___x_1549_;
goto v_reusejp_1551_;
}
else
{
lean_object* v_reuseFailAlloc_1553_; 
v_reuseFailAlloc_1553_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1553_, 0, v_a_1547_);
v___x_1552_ = v_reuseFailAlloc_1553_;
goto v_reusejp_1551_;
}
v_reusejp_1551_:
{
return v___x_1552_;
}
}
}
v___jp_1093_:
{
lean_object* v___x_1095_; lean_object* v___x_1096_; lean_object* v___x_1097_; 
v___x_1095_ = lean_box_uint32(v___y_1094_);
v___x_1096_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1096_, 0, v___x_1095_);
v___x_1097_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1097_, 0, v___x_1096_);
return v___x_1097_;
}
v___jp_1098_:
{
lean_object* v___x_1106_; 
v___x_1106_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Cli_0__Leanfran_Embed_resync(v_backend_1088_, v_ctx_1089_, v___y_1102_, v___y_1101_, v___y_1105_, v___y_1103_, v___y_1100_);
if (lean_obj_tag(v___x_1106_) == 0)
{
lean_object* v_a_1107_; lean_object* v___x_1109_; uint8_t v_isShared_1110_; uint8_t v_isSharedCheck_1147_; 
v_a_1107_ = lean_ctor_get(v___x_1106_, 0);
v_isSharedCheck_1147_ = !lean_is_exclusive(v___x_1106_);
if (v_isSharedCheck_1147_ == 0)
{
v___x_1109_ = v___x_1106_;
v_isShared_1110_ = v_isSharedCheck_1147_;
goto v_resetjp_1108_;
}
else
{
lean_inc(v_a_1107_);
lean_dec(v___x_1106_);
v___x_1109_ = lean_box(0);
v_isShared_1110_ = v_isSharedCheck_1147_;
goto v_resetjp_1108_;
}
v_resetjp_1108_:
{
if (lean_obj_tag(v_a_1107_) == 0)
{
lean_object* v_a_1111_; lean_object* v___x_1113_; uint8_t v_isShared_1114_; uint8_t v_isSharedCheck_1121_; 
lean_dec_ref(v___y_1104_);
v_a_1111_ = lean_ctor_get(v_a_1107_, 0);
v_isSharedCheck_1121_ = !lean_is_exclusive(v_a_1107_);
if (v_isSharedCheck_1121_ == 0)
{
v___x_1113_ = v_a_1107_;
v_isShared_1114_ = v_isSharedCheck_1121_;
goto v_resetjp_1112_;
}
else
{
lean_inc(v_a_1111_);
lean_dec(v_a_1107_);
v___x_1113_ = lean_box(0);
v_isShared_1114_ = v_isSharedCheck_1121_;
goto v_resetjp_1112_;
}
v_resetjp_1112_:
{
lean_object* v___x_1116_; 
if (v_isShared_1114_ == 0)
{
v___x_1116_ = v___x_1113_;
goto v_reusejp_1115_;
}
else
{
lean_object* v_reuseFailAlloc_1120_; 
v_reuseFailAlloc_1120_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1120_, 0, v_a_1111_);
v___x_1116_ = v_reuseFailAlloc_1120_;
goto v_reusejp_1115_;
}
v_reusejp_1115_:
{
lean_object* v___x_1118_; 
if (v_isShared_1110_ == 0)
{
lean_ctor_set(v___x_1109_, 0, v___x_1116_);
v___x_1118_ = v___x_1109_;
goto v_reusejp_1117_;
}
else
{
lean_object* v_reuseFailAlloc_1119_; 
v_reuseFailAlloc_1119_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1119_, 0, v___x_1116_);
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
else
{
lean_object* v___x_1123_; uint8_t v_isShared_1124_; uint8_t v_isSharedCheck_1145_; 
v_isSharedCheck_1145_ = !lean_is_exclusive(v_a_1107_);
if (v_isSharedCheck_1145_ == 0)
{
lean_object* v_unused_1146_; 
v_unused_1146_ = lean_ctor_get(v_a_1107_, 0);
lean_dec(v_unused_1146_);
v___x_1123_ = v_a_1107_;
v_isShared_1124_ = v_isSharedCheck_1145_;
goto v_resetjp_1122_;
}
else
{
lean_dec(v_a_1107_);
v___x_1123_ = lean_box(0);
v_isShared_1124_ = v_isSharedCheck_1145_;
goto v_resetjp_1122_;
}
v_resetjp_1122_:
{
uint8_t v___x_1125_; 
v___x_1125_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(v_require_1091_, v___y_1104_);
lean_dec_ref(v___y_1104_);
if (v___x_1125_ == 0)
{
lean_object* v___x_1126_; lean_object* v___x_1128_; 
v___x_1126_ = lean_box_uint32(v___y_1099_);
if (v_isShared_1124_ == 0)
{
lean_ctor_set(v___x_1123_, 0, v___x_1126_);
v___x_1128_ = v___x_1123_;
goto v_reusejp_1127_;
}
else
{
lean_object* v_reuseFailAlloc_1132_; 
v_reuseFailAlloc_1132_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1132_, 0, v___x_1126_);
v___x_1128_ = v_reuseFailAlloc_1132_;
goto v_reusejp_1127_;
}
v_reusejp_1127_:
{
lean_object* v___x_1130_; 
if (v_isShared_1110_ == 0)
{
lean_ctor_set(v___x_1109_, 0, v___x_1128_);
v___x_1130_ = v___x_1109_;
goto v_reusejp_1129_;
}
else
{
lean_object* v_reuseFailAlloc_1131_; 
v_reuseFailAlloc_1131_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1131_, 0, v___x_1128_);
v___x_1130_ = v_reuseFailAlloc_1131_;
goto v_reusejp_1129_;
}
v_reusejp_1129_:
{
return v___x_1130_;
}
}
}
else
{
lean_object* v___x_1133_; lean_object* v___x_1134_; 
lean_del_object(v___x_1123_);
lean_del_object(v___x_1109_);
v___x_1133_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___closed__0));
v___x_1134_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1133_);
if (lean_obj_tag(v___x_1134_) == 0)
{
uint32_t v___x_1135_; uint8_t v___x_1136_; 
lean_dec_ref_known(v___x_1134_, 1);
v___x_1135_ = 1;
v___x_1136_ = lean_uint32_dec_le(v___y_1099_, v___x_1135_);
if (v___x_1136_ == 0)
{
v___y_1094_ = v___y_1099_;
goto v___jp_1093_;
}
else
{
v___y_1094_ = v___x_1135_;
goto v___jp_1093_;
}
}
else
{
lean_object* v_a_1137_; lean_object* v___x_1139_; uint8_t v_isShared_1140_; uint8_t v_isSharedCheck_1144_; 
v_a_1137_ = lean_ctor_get(v___x_1134_, 0);
v_isSharedCheck_1144_ = !lean_is_exclusive(v___x_1134_);
if (v_isSharedCheck_1144_ == 0)
{
v___x_1139_ = v___x_1134_;
v_isShared_1140_ = v_isSharedCheck_1144_;
goto v_resetjp_1138_;
}
else
{
lean_inc(v_a_1137_);
lean_dec(v___x_1134_);
v___x_1139_ = lean_box(0);
v_isShared_1140_ = v_isSharedCheck_1144_;
goto v_resetjp_1138_;
}
v_resetjp_1138_:
{
lean_object* v___x_1142_; 
if (v_isShared_1140_ == 0)
{
v___x_1142_ = v___x_1139_;
goto v_reusejp_1141_;
}
else
{
lean_object* v_reuseFailAlloc_1143_; 
v_reuseFailAlloc_1143_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1143_, 0, v_a_1137_);
v___x_1142_ = v_reuseFailAlloc_1143_;
goto v_reusejp_1141_;
}
v_reusejp_1141_:
{
return v___x_1142_;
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
lean_object* v_a_1148_; lean_object* v___x_1150_; uint8_t v_isShared_1151_; uint8_t v_isSharedCheck_1155_; 
lean_dec_ref(v___y_1104_);
v_a_1148_ = lean_ctor_get(v___x_1106_, 0);
v_isSharedCheck_1155_ = !lean_is_exclusive(v___x_1106_);
if (v_isSharedCheck_1155_ == 0)
{
v___x_1150_ = v___x_1106_;
v_isShared_1151_ = v_isSharedCheck_1155_;
goto v_resetjp_1149_;
}
else
{
lean_inc(v_a_1148_);
lean_dec(v___x_1106_);
v___x_1150_ = lean_box(0);
v_isShared_1151_ = v_isSharedCheck_1155_;
goto v_resetjp_1149_;
}
v_resetjp_1149_:
{
lean_object* v___x_1153_; 
if (v_isShared_1151_ == 0)
{
v___x_1153_ = v___x_1150_;
goto v_reusejp_1152_;
}
else
{
lean_object* v_reuseFailAlloc_1154_; 
v_reuseFailAlloc_1154_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1154_, 0, v_a_1148_);
v___x_1153_ = v_reuseFailAlloc_1154_;
goto v_reusejp_1152_;
}
v_reusejp_1152_:
{
return v___x_1153_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand___boxed(lean_object* v_backend_1555_, lean_object* v_ctx_1556_, lean_object* v_check_1557_, lean_object* v_require_1558_, lean_object* v_a_1559_){
_start:
{
uint8_t v_check_boxed_1560_; uint8_t v_require_boxed_1561_; lean_object* v_res_1562_; 
v_check_boxed_1560_ = lean_unbox(v_check_1557_);
v_require_boxed_1561_ = lean_unbox(v_require_1558_);
v_res_1562_ = lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand(v_backend_1555_, v_ctx_1556_, v_check_boxed_1560_, v_require_boxed_1561_);
return v_res_1562_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0(uint8_t v___x_1568_, lean_object* v_command_1569_, lean_object* v_backend_1570_, lean_object* v___x_1571_, uint8_t v___y_1572_, lean_object* v_parsed_1573_){
_start:
{
if (v___x_1568_ == 0)
{
lean_object* v___x_1575_; uint8_t v___x_1576_; 
v___x_1575_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__0));
v___x_1576_ = lean_string_dec_eq(v_command_1569_, v___x_1575_);
if (v___x_1576_ == 0)
{
lean_object* v___x_1577_; 
v___x_1577_ = lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand(v_backend_1570_, v___x_1571_, v___x_1576_, v___x_1576_);
return v___x_1577_;
}
else
{
lean_object* v___x_1578_; 
v___x_1578_ = lp_leanfran_x2dcpp_Leanfran_Embed_syncCommand(v_backend_1570_, v___x_1571_, v___x_1576_, v___y_1572_);
return v___x_1578_;
}
}
else
{
lean_object* v___x_1579_; lean_object* v___x_1580_; lean_object* v___x_1581_; uint8_t v___x_1582_; lean_object* v___x_1583_; 
v___x_1579_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__1));
v___x_1580_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_1573_, v___x_1579_);
v___x_1581_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__3));
v___x_1582_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(v___x_1580_, v___x_1581_);
lean_dec(v___x_1580_);
v___x_1583_ = lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand(v_backend_1570_, v___x_1571_, v___y_1572_, v___x_1582_);
return v___x_1583_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___boxed(lean_object* v___x_1584_, lean_object* v_command_1585_, lean_object* v_backend_1586_, lean_object* v___x_1587_, lean_object* v___y_1588_, lean_object* v_parsed_1589_, lean_object* v___y_1590_){
_start:
{
uint8_t v___x_3969__boxed_1591_; uint8_t v___y_3971__boxed_1592_; lean_object* v_res_1593_; 
v___x_3969__boxed_1591_ = lean_unbox(v___x_1584_);
v___y_3971__boxed_1592_ = lean_unbox(v___y_1588_);
v_res_1593_ = lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0(v___x_3969__boxed_1591_, v_command_1585_, v_backend_1586_, v___x_1587_, v___y_3971__boxed_1592_, v_parsed_1589_);
lean_dec_ref(v_parsed_1589_);
lean_dec_ref(v_command_1585_);
return v_res_1593_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0(lean_object* v_a_1597_, lean_object* v_as_1598_, size_t v_sz_1599_, size_t v_i_1600_, lean_object* v_b_1601_){
_start:
{
uint8_t v___x_1603_; 
v___x_1603_ = lean_usize_dec_lt(v_i_1600_, v_sz_1599_);
if (v___x_1603_ == 0)
{
lean_object* v___x_1604_; 
lean_dec_ref(v_a_1597_);
v___x_1604_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1604_, 0, v_b_1601_);
return v___x_1604_;
}
else
{
lean_object* v___x_1605_; lean_object* v___x_1606_; lean_object* v_a_1607_; lean_object* v___x_1608_; 
lean_dec_ref(v_b_1601_);
v___x_1605_ = lean_box(0);
v___x_1606_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0));
v_a_1607_ = lean_array_uget_borrowed(v_as_1598_, v_i_1600_);
lean_inc(v_a_1607_);
lean_inc_ref(v_a_1597_);
v___x_1608_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(v_a_1597_, v_a_1607_);
if (lean_obj_tag(v___x_1608_) == 0)
{
lean_object* v_a_1609_; 
v_a_1609_ = lean_ctor_get(v___x_1608_, 0);
lean_inc(v_a_1609_);
lean_dec_ref_known(v___x_1608_, 1);
if (lean_obj_tag(v_a_1609_) == 0)
{
lean_object* v_a_1610_; lean_object* v___x_1612_; uint8_t v_isShared_1613_; uint8_t v_isSharedCheck_1637_; 
lean_dec_ref(v_a_1597_);
v_a_1610_ = lean_ctor_get(v_a_1609_, 0);
v_isSharedCheck_1637_ = !lean_is_exclusive(v_a_1609_);
if (v_isSharedCheck_1637_ == 0)
{
v___x_1612_ = v_a_1609_;
v_isShared_1613_ = v_isSharedCheck_1637_;
goto v_resetjp_1611_;
}
else
{
lean_inc(v_a_1610_);
lean_dec(v_a_1609_);
v___x_1612_ = lean_box(0);
v_isShared_1613_ = v_isSharedCheck_1637_;
goto v_resetjp_1611_;
}
v_resetjp_1611_:
{
lean_object* v___x_1614_; 
v___x_1614_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(v_a_1610_);
if (lean_obj_tag(v___x_1614_) == 0)
{
lean_object* v___x_1616_; uint8_t v_isShared_1617_; uint8_t v_isSharedCheck_1627_; 
v_isSharedCheck_1627_ = !lean_is_exclusive(v___x_1614_);
if (v_isSharedCheck_1627_ == 0)
{
lean_object* v_unused_1628_; 
v_unused_1628_ = lean_ctor_get(v___x_1614_, 0);
lean_dec(v_unused_1628_);
v___x_1616_ = v___x_1614_;
v_isShared_1617_ = v_isSharedCheck_1627_;
goto v_resetjp_1615_;
}
else
{
lean_dec(v___x_1614_);
v___x_1616_ = lean_box(0);
v_isShared_1617_ = v_isSharedCheck_1627_;
goto v_resetjp_1615_;
}
v_resetjp_1615_:
{
uint32_t v_code_1618_; lean_object* v___x_1619_; lean_object* v___x_1621_; 
v_code_1618_ = lean_ctor_get_uint32(v_a_1610_, sizeof(void*)*2);
lean_dec(v_a_1610_);
v___x_1619_ = lean_box_uint32(v_code_1618_);
if (v_isShared_1613_ == 0)
{
lean_ctor_set_tag(v___x_1612_, 1);
lean_ctor_set(v___x_1612_, 0, v___x_1619_);
v___x_1621_ = v___x_1612_;
goto v_reusejp_1620_;
}
else
{
lean_object* v_reuseFailAlloc_1626_; 
v_reuseFailAlloc_1626_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1626_, 0, v___x_1619_);
v___x_1621_ = v_reuseFailAlloc_1626_;
goto v_reusejp_1620_;
}
v_reusejp_1620_:
{
lean_object* v___x_1622_; lean_object* v___x_1624_; 
v___x_1622_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1622_, 0, v___x_1621_);
lean_ctor_set(v___x_1622_, 1, v___x_1605_);
if (v_isShared_1617_ == 0)
{
lean_ctor_set(v___x_1616_, 0, v___x_1622_);
v___x_1624_ = v___x_1616_;
goto v_reusejp_1623_;
}
else
{
lean_object* v_reuseFailAlloc_1625_; 
v_reuseFailAlloc_1625_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1625_, 0, v___x_1622_);
v___x_1624_ = v_reuseFailAlloc_1625_;
goto v_reusejp_1623_;
}
v_reusejp_1623_:
{
return v___x_1624_;
}
}
}
}
else
{
lean_object* v_a_1629_; lean_object* v___x_1631_; uint8_t v_isShared_1632_; uint8_t v_isSharedCheck_1636_; 
lean_del_object(v___x_1612_);
lean_dec(v_a_1610_);
v_a_1629_ = lean_ctor_get(v___x_1614_, 0);
v_isSharedCheck_1636_ = !lean_is_exclusive(v___x_1614_);
if (v_isSharedCheck_1636_ == 0)
{
v___x_1631_ = v___x_1614_;
v_isShared_1632_ = v_isSharedCheck_1636_;
goto v_resetjp_1630_;
}
else
{
lean_inc(v_a_1629_);
lean_dec(v___x_1614_);
v___x_1631_ = lean_box(0);
v_isShared_1632_ = v_isSharedCheck_1636_;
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
lean_object* v_reuseFailAlloc_1635_; 
v_reuseFailAlloc_1635_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1635_, 0, v_a_1629_);
v___x_1634_ = v_reuseFailAlloc_1635_;
goto v_reusejp_1633_;
}
v_reusejp_1633_:
{
return v___x_1634_;
}
}
}
}
}
else
{
size_t v___x_1638_; size_t v___x_1639_; 
lean_dec(v_a_1609_);
v___x_1638_ = ((size_t)1ULL);
v___x_1639_ = lean_usize_add(v_i_1600_, v___x_1638_);
v_i_1600_ = v___x_1639_;
v_b_1601_ = v___x_1606_;
goto _start;
}
}
else
{
lean_object* v_a_1641_; lean_object* v___x_1643_; uint8_t v_isShared_1644_; uint8_t v_isSharedCheck_1648_; 
lean_dec_ref(v_a_1597_);
v_a_1641_ = lean_ctor_get(v___x_1608_, 0);
v_isSharedCheck_1648_ = !lean_is_exclusive(v___x_1608_);
if (v_isSharedCheck_1648_ == 0)
{
v___x_1643_ = v___x_1608_;
v_isShared_1644_ = v_isSharedCheck_1648_;
goto v_resetjp_1642_;
}
else
{
lean_inc(v_a_1641_);
lean_dec(v___x_1608_);
v___x_1643_ = lean_box(0);
v_isShared_1644_ = v_isSharedCheck_1648_;
goto v_resetjp_1642_;
}
v_resetjp_1642_:
{
lean_object* v___x_1646_; 
if (v_isShared_1644_ == 0)
{
v___x_1646_ = v___x_1643_;
goto v_reusejp_1645_;
}
else
{
lean_object* v_reuseFailAlloc_1647_; 
v_reuseFailAlloc_1647_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1647_, 0, v_a_1641_);
v___x_1646_ = v_reuseFailAlloc_1647_;
goto v_reusejp_1645_;
}
v_reusejp_1645_:
{
return v___x_1646_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___boxed(lean_object* v_a_1649_, lean_object* v_as_1650_, lean_object* v_sz_1651_, lean_object* v_i_1652_, lean_object* v_b_1653_, lean_object* v___y_1654_){
_start:
{
size_t v_sz_boxed_1655_; size_t v_i_boxed_1656_; lean_object* v_res_1657_; 
v_sz_boxed_1655_ = lean_unbox_usize(v_sz_1651_);
lean_dec(v_sz_1651_);
v_i_boxed_1656_ = lean_unbox_usize(v_i_1652_);
lean_dec(v_i_1652_);
v_res_1657_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0(v_a_1649_, v_as_1650_, v_sz_boxed_1655_, v_i_boxed_1656_, v_b_1653_);
lean_dec_ref(v_as_1650_);
return v_res_1657_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0(lean_object* v_a_1658_, lean_object* v_as_1659_, size_t v_sz_1660_, size_t v_i_1661_, lean_object* v_b_1662_){
_start:
{
uint8_t v___x_1664_; 
v___x_1664_ = lean_usize_dec_lt(v_i_1661_, v_sz_1660_);
if (v___x_1664_ == 0)
{
lean_object* v___x_1665_; 
lean_dec_ref(v_a_1658_);
v___x_1665_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1665_, 0, v_b_1662_);
return v___x_1665_;
}
else
{
lean_object* v___x_1666_; lean_object* v___x_1667_; lean_object* v_a_1668_; lean_object* v___x_1669_; 
lean_dec_ref(v_b_1662_);
v___x_1666_ = lean_box(0);
v___x_1667_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0));
v_a_1668_ = lean_array_uget_borrowed(v_as_1659_, v_i_1661_);
lean_inc(v_a_1668_);
lean_inc_ref(v_a_1658_);
v___x_1669_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(v_a_1658_, v_a_1668_);
if (lean_obj_tag(v___x_1669_) == 0)
{
lean_object* v_a_1670_; 
v_a_1670_ = lean_ctor_get(v___x_1669_, 0);
lean_inc(v_a_1670_);
lean_dec_ref_known(v___x_1669_, 1);
if (lean_obj_tag(v_a_1670_) == 0)
{
lean_object* v_a_1671_; lean_object* v___x_1673_; uint8_t v_isShared_1674_; uint8_t v_isSharedCheck_1698_; 
lean_dec_ref(v_a_1658_);
v_a_1671_ = lean_ctor_get(v_a_1670_, 0);
v_isSharedCheck_1698_ = !lean_is_exclusive(v_a_1670_);
if (v_isSharedCheck_1698_ == 0)
{
v___x_1673_ = v_a_1670_;
v_isShared_1674_ = v_isSharedCheck_1698_;
goto v_resetjp_1672_;
}
else
{
lean_inc(v_a_1671_);
lean_dec(v_a_1670_);
v___x_1673_ = lean_box(0);
v_isShared_1674_ = v_isSharedCheck_1698_;
goto v_resetjp_1672_;
}
v_resetjp_1672_:
{
lean_object* v___x_1675_; 
v___x_1675_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(v_a_1671_);
if (lean_obj_tag(v___x_1675_) == 0)
{
lean_object* v___x_1677_; uint8_t v_isShared_1678_; uint8_t v_isSharedCheck_1688_; 
v_isSharedCheck_1688_ = !lean_is_exclusive(v___x_1675_);
if (v_isSharedCheck_1688_ == 0)
{
lean_object* v_unused_1689_; 
v_unused_1689_ = lean_ctor_get(v___x_1675_, 0);
lean_dec(v_unused_1689_);
v___x_1677_ = v___x_1675_;
v_isShared_1678_ = v_isSharedCheck_1688_;
goto v_resetjp_1676_;
}
else
{
lean_dec(v___x_1675_);
v___x_1677_ = lean_box(0);
v_isShared_1678_ = v_isSharedCheck_1688_;
goto v_resetjp_1676_;
}
v_resetjp_1676_:
{
uint32_t v_code_1679_; lean_object* v___x_1680_; lean_object* v___x_1682_; 
v_code_1679_ = lean_ctor_get_uint32(v_a_1671_, sizeof(void*)*2);
lean_dec(v_a_1671_);
v___x_1680_ = lean_box_uint32(v_code_1679_);
if (v_isShared_1674_ == 0)
{
lean_ctor_set_tag(v___x_1673_, 1);
lean_ctor_set(v___x_1673_, 0, v___x_1680_);
v___x_1682_ = v___x_1673_;
goto v_reusejp_1681_;
}
else
{
lean_object* v_reuseFailAlloc_1687_; 
v_reuseFailAlloc_1687_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1687_, 0, v___x_1680_);
v___x_1682_ = v_reuseFailAlloc_1687_;
goto v_reusejp_1681_;
}
v_reusejp_1681_:
{
lean_object* v___x_1683_; lean_object* v___x_1685_; 
v___x_1683_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1683_, 0, v___x_1682_);
lean_ctor_set(v___x_1683_, 1, v___x_1666_);
if (v_isShared_1678_ == 0)
{
lean_ctor_set(v___x_1677_, 0, v___x_1683_);
v___x_1685_ = v___x_1677_;
goto v_reusejp_1684_;
}
else
{
lean_object* v_reuseFailAlloc_1686_; 
v_reuseFailAlloc_1686_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1686_, 0, v___x_1683_);
v___x_1685_ = v_reuseFailAlloc_1686_;
goto v_reusejp_1684_;
}
v_reusejp_1684_:
{
return v___x_1685_;
}
}
}
}
else
{
lean_object* v_a_1690_; lean_object* v___x_1692_; uint8_t v_isShared_1693_; uint8_t v_isSharedCheck_1697_; 
lean_del_object(v___x_1673_);
lean_dec(v_a_1671_);
v_a_1690_ = lean_ctor_get(v___x_1675_, 0);
v_isSharedCheck_1697_ = !lean_is_exclusive(v___x_1675_);
if (v_isSharedCheck_1697_ == 0)
{
v___x_1692_ = v___x_1675_;
v_isShared_1693_ = v_isSharedCheck_1697_;
goto v_resetjp_1691_;
}
else
{
lean_inc(v_a_1690_);
lean_dec(v___x_1675_);
v___x_1692_ = lean_box(0);
v_isShared_1693_ = v_isSharedCheck_1697_;
goto v_resetjp_1691_;
}
v_resetjp_1691_:
{
lean_object* v___x_1695_; 
if (v_isShared_1693_ == 0)
{
v___x_1695_ = v___x_1692_;
goto v_reusejp_1694_;
}
else
{
lean_object* v_reuseFailAlloc_1696_; 
v_reuseFailAlloc_1696_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1696_, 0, v_a_1690_);
v___x_1695_ = v_reuseFailAlloc_1696_;
goto v_reusejp_1694_;
}
v_reusejp_1694_:
{
return v___x_1695_;
}
}
}
}
}
else
{
size_t v___x_1699_; size_t v___x_1700_; lean_object* v___x_1701_; 
lean_dec(v_a_1670_);
v___x_1699_ = ((size_t)1ULL);
v___x_1700_ = lean_usize_add(v_i_1661_, v___x_1699_);
v___x_1701_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0(v_a_1658_, v_as_1659_, v_sz_1660_, v___x_1700_, v___x_1667_);
return v___x_1701_;
}
}
else
{
lean_object* v_a_1702_; lean_object* v___x_1704_; uint8_t v_isShared_1705_; uint8_t v_isSharedCheck_1709_; 
lean_dec_ref(v_a_1658_);
v_a_1702_ = lean_ctor_get(v___x_1669_, 0);
v_isSharedCheck_1709_ = !lean_is_exclusive(v___x_1669_);
if (v_isSharedCheck_1709_ == 0)
{
v___x_1704_ = v___x_1669_;
v_isShared_1705_ = v_isSharedCheck_1709_;
goto v_resetjp_1703_;
}
else
{
lean_inc(v_a_1702_);
lean_dec(v___x_1669_);
v___x_1704_ = lean_box(0);
v_isShared_1705_ = v_isSharedCheck_1709_;
goto v_resetjp_1703_;
}
v_resetjp_1703_:
{
lean_object* v___x_1707_; 
if (v_isShared_1705_ == 0)
{
v___x_1707_ = v___x_1704_;
goto v_reusejp_1706_;
}
else
{
lean_object* v_reuseFailAlloc_1708_; 
v_reuseFailAlloc_1708_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1708_, 0, v_a_1702_);
v___x_1707_ = v_reuseFailAlloc_1708_;
goto v_reusejp_1706_;
}
v_reusejp_1706_:
{
return v___x_1707_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0___boxed(lean_object* v_a_1710_, lean_object* v_as_1711_, lean_object* v_sz_1712_, lean_object* v_i_1713_, lean_object* v_b_1714_, lean_object* v___y_1715_){
_start:
{
size_t v_sz_boxed_1716_; size_t v_i_boxed_1717_; lean_object* v_res_1718_; 
v_sz_boxed_1716_ = lean_unbox_usize(v_sz_1712_);
lean_dec(v_sz_1712_);
v_i_boxed_1717_ = lean_unbox_usize(v_i_1713_);
lean_dec(v_i_1713_);
v_res_1718_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0(v_a_1710_, v_as_1711_, v_sz_boxed_1716_, v_i_boxed_1717_, v_b_1714_);
lean_dec_ref(v_as_1711_);
return v_res_1718_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4(void){
_start:
{
lean_object* v___x_1723_; lean_object* v___x_1724_; lean_object* v___x_1725_; lean_object* v___x_1726_; lean_object* v___x_1727_; lean_object* v___x_1728_; lean_object* v___x_1729_; lean_object* v___x_1730_; 
v___x_1723_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_lockName;
v___x_1724_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName;
v___x_1725_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__3));
v___x_1726_ = lean_unsigned_to_nat(3u);
v___x_1727_ = lean_mk_empty_array_with_capacity(v___x_1726_);
v___x_1728_ = lean_array_push(v___x_1727_, v___x_1725_);
v___x_1729_ = lean_array_push(v___x_1728_, v___x_1724_);
v___x_1730_ = lean_array_push(v___x_1729_, v___x_1723_);
return v___x_1730_;
}
}
static size_t _init_lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5(void){
_start:
{
lean_object* v___x_1731_; size_t v_sz_1732_; 
v___x_1731_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4, &lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4);
v_sz_1732_ = lean_array_size(v___x_1731_);
return v_sz_1732_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute(lean_object* v_backend_1738_, lean_object* v_command_1739_, lean_object* v_parsed_1740_){
_start:
{
lean_object* v_failure_1743_; lean_object* v___x_1763_; lean_object* v_a_1764_; 
v___x_1763_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256Missing();
v_a_1764_ = lean_ctor_get(v___x_1763_, 0);
lean_inc(v_a_1764_);
lean_dec_ref(v___x_1763_);
if (lean_obj_tag(v_a_1764_) == 1)
{
lean_object* v_val_1765_; uint32_t v___x_1766_; lean_object* v___x_1767_; 
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_val_1765_ = lean_ctor_get(v_a_1764_, 0);
lean_inc(v_val_1765_);
lean_dec_ref_known(v_a_1764_, 1);
v___x_1766_ = 255;
v___x_1767_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_1766_, v_val_1765_);
lean_dec(v_val_1765_);
return v___x_1767_;
}
else
{
lean_object* v___x_1768_; lean_object* v___x_1769_; lean_object* v___x_1770_; lean_object* v___x_1771_; lean_object* v_a_1772_; 
lean_dec(v_a_1764_);
v___x_1768_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__0));
v___x_1769_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1));
v___x_1770_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(v_parsed_1740_, v___x_1768_, v___x_1769_);
v___x_1771_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(v___x_1770_);
v_a_1772_ = lean_ctor_get(v___x_1771_, 0);
lean_inc(v_a_1772_);
lean_dec_ref(v___x_1771_);
if (lean_obj_tag(v_a_1772_) == 0)
{
lean_object* v_a_1773_; 
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1773_ = lean_ctor_get(v_a_1772_, 0);
lean_inc(v_a_1773_);
lean_dec_ref_known(v_a_1772_, 1);
v_failure_1743_ = v_a_1773_;
goto v___jp_1742_;
}
else
{
lean_object* v_a_1774_; lean_object* v_lang_1775_; lean_object* v_projectFile_x3f_1776_; lean_object* v_ready_1777_; lean_object* v_lakefile_1778_; lean_object* v_supportFiles_1779_; lean_object* v_csimp_1780_; lean_object* v___x_1781_; 
v_a_1774_ = lean_ctor_get(v_a_1772_, 0);
lean_inc_n(v_a_1774_, 2);
lean_dec_ref_known(v_a_1772_, 1);
v_lang_1775_ = lean_ctor_get(v_backend_1738_, 0);
v_projectFile_x3f_1776_ = lean_ctor_get(v_backend_1738_, 2);
v_ready_1777_ = lean_ctor_get(v_backend_1738_, 4);
v_lakefile_1778_ = lean_ctor_get(v_backend_1738_, 8);
v_supportFiles_1779_ = lean_ctor_get(v_backend_1738_, 9);
v_csimp_1780_ = lean_ctor_get(v_backend_1738_, 10);
lean_inc(v_projectFile_x3f_1776_);
v___x_1781_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_root(v_lang_1775_, v_projectFile_x3f_1776_, v_a_1774_);
if (lean_obj_tag(v___x_1781_) == 0)
{
lean_object* v_a_1782_; 
v_a_1782_ = lean_ctor_get(v___x_1781_, 0);
lean_inc(v_a_1782_);
lean_dec_ref_known(v___x_1781_, 1);
if (lean_obj_tag(v_a_1782_) == 0)
{
lean_object* v_a_1783_; 
lean_dec(v_a_1774_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1783_ = lean_ctor_get(v_a_1782_, 0);
lean_inc(v_a_1783_);
lean_dec_ref_known(v_a_1782_, 1);
v_failure_1743_ = v_a_1783_;
goto v___jp_1742_;
}
else
{
lean_object* v_a_1784_; lean_object* v___y_1786_; uint8_t v___y_1787_; lean_object* v___x_1807_; 
v_a_1784_ = lean_ctor_get(v_a_1782_, 0);
lean_inc_n(v_a_1784_, 2);
lean_dec_ref_known(v_a_1782_, 1);
lean_inc_ref(v_backend_1738_);
v___x_1807_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings(v_backend_1738_, v_a_1784_);
if (lean_obj_tag(v___x_1807_) == 0)
{
lean_object* v_a_1808_; 
v_a_1808_ = lean_ctor_get(v___x_1807_, 0);
lean_inc(v_a_1808_);
lean_dec_ref_known(v___x_1807_, 1);
if (lean_obj_tag(v_a_1808_) == 0)
{
lean_object* v_a_1809_; 
lean_dec(v_a_1784_);
lean_dec(v_a_1774_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1809_ = lean_ctor_get(v_a_1808_, 0);
lean_inc(v_a_1809_);
lean_dec_ref_known(v_a_1808_, 1);
v_failure_1743_ = v_a_1809_;
goto v___jp_1742_;
}
else
{
lean_object* v_a_1810_; uint8_t v___y_1812_; lean_object* v___y_1813_; lean_object* v___y_1814_; lean_object* v___y_1815_; lean_object* v___y_1816_; uint8_t v___y_1862_; lean_object* v___x_1882_; uint8_t v___x_1883_; 
v_a_1810_ = lean_ctor_get(v_a_1808_, 0);
lean_inc(v_a_1810_);
lean_dec_ref_known(v_a_1808_, 1);
v___x_1882_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__10));
v___x_1883_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(v_parsed_1740_, v___x_1882_);
if (v___x_1883_ == 0)
{
uint8_t v_proved_1884_; 
v_proved_1884_ = lean_ctor_get_uint8(v_a_1810_, sizeof(void*)*3);
v___y_1862_ = v_proved_1884_;
goto v___jp_1861_;
}
else
{
v___y_1862_ = v___x_1883_;
goto v___jp_1861_;
}
v___jp_1811_:
{
lean_object* v___x_1817_; uint8_t v___x_1818_; lean_object* v___x_1819_; lean_object* v___x_1820_; lean_object* v___x_1821_; size_t v_sz_1822_; size_t v___x_1823_; lean_object* v___x_1824_; 
v___x_1817_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__2));
v___x_1818_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(v_parsed_1740_, v___x_1817_);
lean_inc_ref(v_supportFiles_1779_);
lean_inc_ref(v_lakefile_1778_);
lean_inc_ref(v_csimp_1780_);
lean_inc_n(v_a_1784_, 2);
lean_inc_ref(v_lang_1775_);
v___x_1819_ = lean_alloc_ctor(0, 11, 1);
lean_ctor_set(v___x_1819_, 0, v_lang_1775_);
lean_ctor_set(v___x_1819_, 1, v_a_1784_);
lean_ctor_set(v___x_1819_, 2, v_a_1774_);
lean_ctor_set(v___x_1819_, 3, v___y_1814_);
lean_ctor_set(v___x_1819_, 4, v___y_1813_);
lean_ctor_set(v___x_1819_, 5, v___y_1815_);
lean_ctor_set(v___x_1819_, 6, v___y_1816_);
lean_ctor_set(v___x_1819_, 7, v_a_1810_);
lean_ctor_set(v___x_1819_, 8, v_csimp_1780_);
lean_ctor_set(v___x_1819_, 9, v_lakefile_1778_);
lean_ctor_set(v___x_1819_, 10, v_supportFiles_1779_);
lean_ctor_set_uint8(v___x_1819_, sizeof(void*)*11, v___x_1818_);
v___x_1820_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4, &lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__4);
v___x_1821_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0_spec__0___closed__0));
v_sz_1822_ = lean_usize_once(&lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5, &lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__5);
v___x_1823_ = ((size_t)0ULL);
v___x_1824_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_execute_spec__0(v_a_1784_, v___x_1820_, v_sz_1822_, v___x_1823_, v___x_1821_);
if (lean_obj_tag(v___x_1824_) == 0)
{
lean_object* v_a_1825_; lean_object* v___x_1827_; uint8_t v_isShared_1828_; uint8_t v_isSharedCheck_1852_; 
v_a_1825_ = lean_ctor_get(v___x_1824_, 0);
v_isSharedCheck_1852_ = !lean_is_exclusive(v___x_1824_);
if (v_isSharedCheck_1852_ == 0)
{
v___x_1827_ = v___x_1824_;
v_isShared_1828_ = v_isSharedCheck_1852_;
goto v_resetjp_1826_;
}
else
{
lean_inc(v_a_1825_);
lean_dec(v___x_1824_);
v___x_1827_ = lean_box(0);
v_isShared_1828_ = v_isSharedCheck_1852_;
goto v_resetjp_1826_;
}
v_resetjp_1826_:
{
lean_object* v_fst_1829_; 
v_fst_1829_ = lean_ctor_get(v_a_1825_, 0);
lean_inc(v_fst_1829_);
lean_dec(v_a_1825_);
if (lean_obj_tag(v_fst_1829_) == 0)
{
lean_object* v___x_1830_; 
lean_del_object(v___x_1827_);
lean_inc_ref(v_ready_1777_);
lean_inc_ref(v___x_1819_);
v___x_1830_ = lean_apply_2(v_ready_1777_, v___x_1819_, lean_box(0));
if (lean_obj_tag(v___x_1830_) == 0)
{
lean_object* v_a_1831_; 
v_a_1831_ = lean_ctor_get(v___x_1830_, 0);
lean_inc(v_a_1831_);
lean_dec_ref_known(v___x_1830_, 1);
if (lean_obj_tag(v_a_1831_) == 0)
{
lean_object* v_a_1832_; 
lean_dec_ref_known(v___x_1819_, 11);
lean_dec(v_a_1784_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1832_ = lean_ctor_get(v_a_1831_, 0);
lean_inc(v_a_1832_);
lean_dec_ref_known(v_a_1831_, 1);
v_failure_1743_ = v_a_1832_;
goto v___jp_1742_;
}
else
{
lean_object* v___x_1833_; uint8_t v___x_1834_; lean_object* v___x_1835_; lean_object* v___x_1836_; lean_object* v___y_1837_; 
lean_dec(v_a_1831_);
v___x_1833_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1));
v___x_1834_ = lean_string_dec_eq(v_command_1739_, v___x_1833_);
v___x_1835_ = lean_box(v___x_1834_);
v___x_1836_ = lean_box(v___y_1812_);
v___y_1837_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___boxed), 7, 6);
lean_closure_set(v___y_1837_, 0, v___x_1835_);
lean_closure_set(v___y_1837_, 1, v_command_1739_);
lean_closure_set(v___y_1837_, 2, v_backend_1738_);
lean_closure_set(v___y_1837_, 3, v___x_1819_);
lean_closure_set(v___y_1837_, 4, v___x_1836_);
lean_closure_set(v___y_1837_, 5, v_parsed_1740_);
if (v___x_1834_ == 0)
{
uint8_t v___x_1838_; 
v___x_1838_ = 1;
v___y_1786_ = v___y_1837_;
v___y_1787_ = v___x_1838_;
goto v___jp_1785_;
}
else
{
uint8_t v___x_1839_; 
v___x_1839_ = 0;
v___y_1786_ = v___y_1837_;
v___y_1787_ = v___x_1839_;
goto v___jp_1785_;
}
}
}
else
{
lean_object* v_a_1840_; lean_object* v___x_1842_; uint8_t v_isShared_1843_; uint8_t v_isSharedCheck_1847_; 
lean_dec_ref_known(v___x_1819_, 11);
lean_dec(v_a_1784_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1840_ = lean_ctor_get(v___x_1830_, 0);
v_isSharedCheck_1847_ = !lean_is_exclusive(v___x_1830_);
if (v_isSharedCheck_1847_ == 0)
{
v___x_1842_ = v___x_1830_;
v_isShared_1843_ = v_isSharedCheck_1847_;
goto v_resetjp_1841_;
}
else
{
lean_inc(v_a_1840_);
lean_dec(v___x_1830_);
v___x_1842_ = lean_box(0);
v_isShared_1843_ = v_isSharedCheck_1847_;
goto v_resetjp_1841_;
}
v_resetjp_1841_:
{
lean_object* v___x_1845_; 
if (v_isShared_1843_ == 0)
{
v___x_1845_ = v___x_1842_;
goto v_reusejp_1844_;
}
else
{
lean_object* v_reuseFailAlloc_1846_; 
v_reuseFailAlloc_1846_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1846_, 0, v_a_1840_);
v___x_1845_ = v_reuseFailAlloc_1846_;
goto v_reusejp_1844_;
}
v_reusejp_1844_:
{
return v___x_1845_;
}
}
}
}
else
{
lean_object* v_val_1848_; lean_object* v___x_1850_; 
lean_dec_ref_known(v___x_1819_, 11);
lean_dec(v_a_1784_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_val_1848_ = lean_ctor_get(v_fst_1829_, 0);
lean_inc(v_val_1848_);
lean_dec_ref_known(v_fst_1829_, 1);
if (v_isShared_1828_ == 0)
{
lean_ctor_set(v___x_1827_, 0, v_val_1848_);
v___x_1850_ = v___x_1827_;
goto v_reusejp_1849_;
}
else
{
lean_object* v_reuseFailAlloc_1851_; 
v_reuseFailAlloc_1851_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1851_, 0, v_val_1848_);
v___x_1850_ = v_reuseFailAlloc_1851_;
goto v_reusejp_1849_;
}
v_reusejp_1849_:
{
return v___x_1850_;
}
}
}
}
else
{
lean_object* v_a_1853_; lean_object* v___x_1855_; uint8_t v_isShared_1856_; uint8_t v_isSharedCheck_1860_; 
lean_dec_ref_known(v___x_1819_, 11);
lean_dec(v_a_1784_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1853_ = lean_ctor_get(v___x_1824_, 0);
v_isSharedCheck_1860_ = !lean_is_exclusive(v___x_1824_);
if (v_isSharedCheck_1860_ == 0)
{
v___x_1855_ = v___x_1824_;
v_isShared_1856_ = v_isSharedCheck_1860_;
goto v_resetjp_1854_;
}
else
{
lean_inc(v_a_1853_);
lean_dec(v___x_1824_);
v___x_1855_ = lean_box(0);
v_isShared_1856_ = v_isSharedCheck_1860_;
goto v_resetjp_1854_;
}
v_resetjp_1854_:
{
lean_object* v___x_1858_; 
if (v_isShared_1856_ == 0)
{
v___x_1858_ = v___x_1855_;
goto v_reusejp_1857_;
}
else
{
lean_object* v_reuseFailAlloc_1859_; 
v_reuseFailAlloc_1859_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1859_, 0, v_a_1853_);
v___x_1858_ = v_reuseFailAlloc_1859_;
goto v_reusejp_1857_;
}
v_reusejp_1857_:
{
return v___x_1858_;
}
}
}
}
v___jp_1861_:
{
lean_object* v___x_1863_; lean_object* v___x_1864_; lean_object* v___x_1865_; lean_object* v___x_1866_; 
v___x_1863_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__6));
lean_inc(v_a_1784_);
v___x_1864_ = l_System_FilePath_join(v_a_1784_, v___x_1863_);
lean_inc_ref(v_lang_1775_);
v___x_1865_ = l_System_FilePath_join(v___x_1864_, v_lang_1775_);
v___x_1866_ = lean_io_app_path();
if (lean_obj_tag(v___x_1866_) == 0)
{
lean_object* v_a_1867_; lean_object* v___x_1868_; lean_object* v___x_1869_; lean_object* v___x_1870_; lean_object* v___x_1871_; 
v_a_1867_ = lean_ctor_get(v___x_1866_, 0);
lean_inc(v_a_1867_);
lean_dec_ref_known(v___x_1866_, 1);
v___x_1868_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__7));
v___x_1869_ = lean_io_getenv(v___x_1868_);
v___x_1870_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__8));
lean_inc_ref(v___x_1865_);
v___x_1871_ = l_System_FilePath_join(v___x_1865_, v___x_1870_);
if (lean_obj_tag(v___x_1869_) == 0)
{
lean_object* v___x_1872_; 
v___x_1872_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__9));
v___y_1812_ = v___y_1862_;
v___y_1813_ = v___x_1871_;
v___y_1814_ = v___x_1865_;
v___y_1815_ = v_a_1867_;
v___y_1816_ = v___x_1872_;
goto v___jp_1811_;
}
else
{
lean_object* v_val_1873_; 
v_val_1873_ = lean_ctor_get(v___x_1869_, 0);
lean_inc(v_val_1873_);
lean_dec_ref_known(v___x_1869_, 1);
v___y_1812_ = v___y_1862_;
v___y_1813_ = v___x_1871_;
v___y_1814_ = v___x_1865_;
v___y_1815_ = v_a_1867_;
v___y_1816_ = v_val_1873_;
goto v___jp_1811_;
}
}
else
{
lean_object* v_a_1874_; lean_object* v___x_1876_; uint8_t v_isShared_1877_; uint8_t v_isSharedCheck_1881_; 
lean_dec_ref(v___x_1865_);
lean_dec(v_a_1810_);
lean_dec(v_a_1784_);
lean_dec(v_a_1774_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1874_ = lean_ctor_get(v___x_1866_, 0);
v_isSharedCheck_1881_ = !lean_is_exclusive(v___x_1866_);
if (v_isSharedCheck_1881_ == 0)
{
v___x_1876_ = v___x_1866_;
v_isShared_1877_ = v_isSharedCheck_1881_;
goto v_resetjp_1875_;
}
else
{
lean_inc(v_a_1874_);
lean_dec(v___x_1866_);
v___x_1876_ = lean_box(0);
v_isShared_1877_ = v_isSharedCheck_1881_;
goto v_resetjp_1875_;
}
v_resetjp_1875_:
{
lean_object* v___x_1879_; 
if (v_isShared_1877_ == 0)
{
v___x_1879_ = v___x_1876_;
goto v_reusejp_1878_;
}
else
{
lean_object* v_reuseFailAlloc_1880_; 
v_reuseFailAlloc_1880_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1880_, 0, v_a_1874_);
v___x_1879_ = v_reuseFailAlloc_1880_;
goto v_reusejp_1878_;
}
v_reusejp_1878_:
{
return v___x_1879_;
}
}
}
}
}
}
else
{
lean_object* v_a_1885_; lean_object* v___x_1887_; uint8_t v_isShared_1888_; uint8_t v_isSharedCheck_1892_; 
lean_dec(v_a_1784_);
lean_dec(v_a_1774_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1885_ = lean_ctor_get(v___x_1807_, 0);
v_isSharedCheck_1892_ = !lean_is_exclusive(v___x_1807_);
if (v_isSharedCheck_1892_ == 0)
{
v___x_1887_ = v___x_1807_;
v_isShared_1888_ = v_isSharedCheck_1892_;
goto v_resetjp_1886_;
}
else
{
lean_inc(v_a_1885_);
lean_dec(v___x_1807_);
v___x_1887_ = lean_box(0);
v_isShared_1888_ = v_isSharedCheck_1892_;
goto v_resetjp_1886_;
}
v_resetjp_1886_:
{
lean_object* v___x_1890_; 
if (v_isShared_1888_ == 0)
{
v___x_1890_ = v___x_1887_;
goto v_reusejp_1889_;
}
else
{
lean_object* v_reuseFailAlloc_1891_; 
v_reuseFailAlloc_1891_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1891_, 0, v_a_1885_);
v___x_1890_ = v_reuseFailAlloc_1891_;
goto v_reusejp_1889_;
}
v_reusejp_1889_:
{
return v___x_1890_;
}
}
}
v___jp_1785_:
{
lean_object* v___x_1788_; 
v___x_1788_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(v_a_1784_, v___y_1787_, v___y_1786_);
if (lean_obj_tag(v___x_1788_) == 0)
{
lean_object* v_a_1789_; lean_object* v___x_1791_; uint8_t v_isShared_1792_; uint8_t v_isSharedCheck_1798_; 
v_a_1789_ = lean_ctor_get(v___x_1788_, 0);
v_isSharedCheck_1798_ = !lean_is_exclusive(v___x_1788_);
if (v_isSharedCheck_1798_ == 0)
{
v___x_1791_ = v___x_1788_;
v_isShared_1792_ = v_isSharedCheck_1798_;
goto v_resetjp_1790_;
}
else
{
lean_inc(v_a_1789_);
lean_dec(v___x_1788_);
v___x_1791_ = lean_box(0);
v_isShared_1792_ = v_isSharedCheck_1798_;
goto v_resetjp_1790_;
}
v_resetjp_1790_:
{
if (lean_obj_tag(v_a_1789_) == 0)
{
lean_object* v_a_1793_; 
lean_del_object(v___x_1791_);
v_a_1793_ = lean_ctor_get(v_a_1789_, 0);
lean_inc(v_a_1793_);
lean_dec_ref_known(v_a_1789_, 1);
v_failure_1743_ = v_a_1793_;
goto v___jp_1742_;
}
else
{
lean_object* v_a_1794_; lean_object* v___x_1796_; 
v_a_1794_ = lean_ctor_get(v_a_1789_, 0);
lean_inc(v_a_1794_);
lean_dec_ref_known(v_a_1789_, 1);
if (v_isShared_1792_ == 0)
{
lean_ctor_set(v___x_1791_, 0, v_a_1794_);
v___x_1796_ = v___x_1791_;
goto v_reusejp_1795_;
}
else
{
lean_object* v_reuseFailAlloc_1797_; 
v_reuseFailAlloc_1797_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1797_, 0, v_a_1794_);
v___x_1796_ = v_reuseFailAlloc_1797_;
goto v_reusejp_1795_;
}
v_reusejp_1795_:
{
return v___x_1796_;
}
}
}
}
else
{
lean_object* v_a_1799_; lean_object* v___x_1801_; uint8_t v_isShared_1802_; uint8_t v_isSharedCheck_1806_; 
v_a_1799_ = lean_ctor_get(v___x_1788_, 0);
v_isSharedCheck_1806_ = !lean_is_exclusive(v___x_1788_);
if (v_isSharedCheck_1806_ == 0)
{
v___x_1801_ = v___x_1788_;
v_isShared_1802_ = v_isSharedCheck_1806_;
goto v_resetjp_1800_;
}
else
{
lean_inc(v_a_1799_);
lean_dec(v___x_1788_);
v___x_1801_ = lean_box(0);
v_isShared_1802_ = v_isSharedCheck_1806_;
goto v_resetjp_1800_;
}
v_resetjp_1800_:
{
lean_object* v___x_1804_; 
if (v_isShared_1802_ == 0)
{
v___x_1804_ = v___x_1801_;
goto v_reusejp_1803_;
}
else
{
lean_object* v_reuseFailAlloc_1805_; 
v_reuseFailAlloc_1805_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1805_, 0, v_a_1799_);
v___x_1804_ = v_reuseFailAlloc_1805_;
goto v_reusejp_1803_;
}
v_reusejp_1803_:
{
return v___x_1804_;
}
}
}
}
}
}
else
{
lean_object* v_a_1893_; lean_object* v___x_1895_; uint8_t v_isShared_1896_; uint8_t v_isSharedCheck_1900_; 
lean_dec(v_a_1774_);
lean_dec_ref(v_parsed_1740_);
lean_dec_ref(v_command_1739_);
lean_dec_ref(v_backend_1738_);
v_a_1893_ = lean_ctor_get(v___x_1781_, 0);
v_isSharedCheck_1900_ = !lean_is_exclusive(v___x_1781_);
if (v_isSharedCheck_1900_ == 0)
{
v___x_1895_ = v___x_1781_;
v_isShared_1896_ = v_isSharedCheck_1900_;
goto v_resetjp_1894_;
}
else
{
lean_inc(v_a_1893_);
lean_dec(v___x_1781_);
v___x_1895_ = lean_box(0);
v_isShared_1896_ = v_isSharedCheck_1900_;
goto v_resetjp_1894_;
}
v_resetjp_1894_:
{
lean_object* v___x_1898_; 
if (v_isShared_1896_ == 0)
{
v___x_1898_ = v___x_1895_;
goto v_reusejp_1897_;
}
else
{
lean_object* v_reuseFailAlloc_1899_; 
v_reuseFailAlloc_1899_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1899_, 0, v_a_1893_);
v___x_1898_ = v_reuseFailAlloc_1899_;
goto v_reusejp_1897_;
}
v_reusejp_1897_:
{
return v___x_1898_;
}
}
}
}
}
v___jp_1742_:
{
lean_object* v___x_1744_; 
v___x_1744_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(v_failure_1743_);
if (lean_obj_tag(v___x_1744_) == 0)
{
lean_object* v___x_1746_; uint8_t v_isShared_1747_; uint8_t v_isSharedCheck_1753_; 
v_isSharedCheck_1753_ = !lean_is_exclusive(v___x_1744_);
if (v_isSharedCheck_1753_ == 0)
{
lean_object* v_unused_1754_; 
v_unused_1754_ = lean_ctor_get(v___x_1744_, 0);
lean_dec(v_unused_1754_);
v___x_1746_ = v___x_1744_;
v_isShared_1747_ = v_isSharedCheck_1753_;
goto v_resetjp_1745_;
}
else
{
lean_dec(v___x_1744_);
v___x_1746_ = lean_box(0);
v_isShared_1747_ = v_isSharedCheck_1753_;
goto v_resetjp_1745_;
}
v_resetjp_1745_:
{
uint32_t v_code_1748_; lean_object* v___x_1749_; lean_object* v___x_1751_; 
v_code_1748_ = lean_ctor_get_uint32(v_failure_1743_, sizeof(void*)*2);
lean_dec_ref(v_failure_1743_);
v___x_1749_ = lean_box_uint32(v_code_1748_);
if (v_isShared_1747_ == 0)
{
lean_ctor_set(v___x_1746_, 0, v___x_1749_);
v___x_1751_ = v___x_1746_;
goto v_reusejp_1750_;
}
else
{
lean_object* v_reuseFailAlloc_1752_; 
v_reuseFailAlloc_1752_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1752_, 0, v___x_1749_);
v___x_1751_ = v_reuseFailAlloc_1752_;
goto v_reusejp_1750_;
}
v_reusejp_1750_:
{
return v___x_1751_;
}
}
}
else
{
lean_object* v_a_1755_; lean_object* v___x_1757_; uint8_t v_isShared_1758_; uint8_t v_isSharedCheck_1762_; 
lean_dec_ref(v_failure_1743_);
v_a_1755_ = lean_ctor_get(v___x_1744_, 0);
v_isSharedCheck_1762_ = !lean_is_exclusive(v___x_1744_);
if (v_isSharedCheck_1762_ == 0)
{
v___x_1757_ = v___x_1744_;
v_isShared_1758_ = v_isSharedCheck_1762_;
goto v_resetjp_1756_;
}
else
{
lean_inc(v_a_1755_);
lean_dec(v___x_1744_);
v___x_1757_ = lean_box(0);
v_isShared_1758_ = v_isSharedCheck_1762_;
goto v_resetjp_1756_;
}
v_resetjp_1756_:
{
lean_object* v___x_1760_; 
if (v_isShared_1758_ == 0)
{
v___x_1760_ = v___x_1757_;
goto v_reusejp_1759_;
}
else
{
lean_object* v_reuseFailAlloc_1761_; 
v_reuseFailAlloc_1761_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1761_, 0, v_a_1755_);
v___x_1760_ = v_reuseFailAlloc_1761_;
goto v_reusejp_1759_;
}
v_reusejp_1759_:
{
return v___x_1760_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_execute___boxed(lean_object* v_backend_1901_, lean_object* v_command_1902_, lean_object* v_parsed_1903_, lean_object* v_a_1904_){
_start:
{
lean_object* v_res_1905_; 
v_res_1905_ = lp_leanfran_x2dcpp_Leanfran_Embed_execute(v_backend_1901_, v_command_1902_, v_parsed_1903_);
return v_res_1905_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20(void){
_start:
{
lean_object* v_dir_1969_; lean_object* v___x_1970_; lean_object* v___x_1971_; lean_object* v___x_1972_; 
v_dir_1969_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__3));
v___x_1970_ = lean_unsigned_to_nat(3u);
v___x_1971_ = lean_mk_empty_array_with_capacity(v___x_1970_);
v___x_1972_ = lean_array_push(v___x_1971_, v_dir_1969_);
return v___x_1972_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21(void){
_start:
{
lean_object* v_verbose_1973_; lean_object* v___x_1974_; lean_object* v___x_1975_; 
v_verbose_1973_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__6));
v___x_1974_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20);
v___x_1975_ = lean_array_push(v___x_1974_, v_verbose_1973_);
return v___x_1975_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22(void){
_start:
{
lean_object* v_require_1976_; lean_object* v___x_1977_; lean_object* v___x_1978_; 
v_require_1976_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__10));
v___x_1977_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__21);
v___x_1978_ = lean_array_push(v___x_1977_, v_require_1976_);
return v___x_1978_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24(void){
_start:
{
lean_object* v_require_1980_; lean_object* v___x_1981_; lean_object* v___x_1982_; 
v_require_1980_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__10));
v___x_1981_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__20);
v___x_1982_ = lean_array_push(v___x_1981_, v_require_1980_);
return v___x_1982_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25(void){
_start:
{
lean_object* v_output_1983_; lean_object* v___x_1984_; lean_object* v___x_1985_; 
v_output_1983_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__15));
v___x_1984_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__24);
v___x_1985_ = lean_array_push(v___x_1984_, v_output_1983_);
return v___x_1985_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(lean_object* v_run_1986_, lean_object* v_each_1987_){
_start:
{
lean_object* v___x_1988_; lean_object* v___x_1989_; lean_object* v___x_1990_; lean_object* v___x_1991_; lean_object* v___x_1992_; lean_object* v___x_1993_; lean_object* v___x_1994_; lean_object* v___x_1995_; lean_object* v___x_1996_; lean_object* v___x_1997_; lean_object* v___x_1998_; lean_object* v___x_1999_; lean_object* v___x_2000_; lean_object* v___x_2001_; lean_object* v___x_2002_; lean_object* v___x_2003_; lean_object* v___x_2004_; lean_object* v___x_2005_; lean_object* v___x_2006_; lean_object* v___x_2007_; lean_object* v___x_2008_; lean_object* v___x_2009_; lean_object* v___x_2010_; lean_object* v___x_2011_; lean_object* v___x_2012_; lean_object* v___x_2013_; lean_object* v___x_2014_; lean_object* v___x_2015_; 
v___x_1988_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___closed__1));
v___x_1989_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__16));
v___x_1990_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__17));
v___x_1991_ = lean_string_append(v___x_1990_, v_each_1987_);
v___x_1992_ = lean_string_append(v___x_1991_, v___x_1988_);
v___x_1993_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__18));
v___x_1994_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6));
lean_inc_ref_n(v_run_1986_, 2);
v___x_1995_ = lean_apply_1(v_run_1986_, v___x_1989_);
v___x_1996_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_1996_, 0, v___x_1989_);
lean_ctor_set(v___x_1996_, 1, v___x_1992_);
lean_ctor_set(v___x_1996_, 2, v___x_1993_);
lean_ctor_set(v___x_1996_, 3, v___x_1994_);
lean_ctor_set(v___x_1996_, 4, v___x_1995_);
v___x_1997_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___lam__0___closed__0));
v___x_1998_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__19));
v___x_1999_ = lean_string_append(v___x_1998_, v_each_1987_);
v___x_2000_ = lean_string_append(v___x_1999_, v___x_1988_);
v___x_2001_ = lean_unsigned_to_nat(3u);
v___x_2002_ = lean_mk_empty_array_with_capacity(v___x_2001_);
v___x_2003_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__22);
v___x_2004_ = lean_apply_1(v_run_1986_, v___x_1997_);
v___x_2005_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_2005_, 0, v___x_1997_);
lean_ctor_set(v___x_2005_, 1, v___x_2000_);
lean_ctor_set(v___x_2005_, 2, v___x_2003_);
lean_ctor_set(v___x_2005_, 3, v___x_1994_);
lean_ctor_set(v___x_2005_, 4, v___x_2004_);
v___x_2006_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_statusCommand_spec__1_spec__1___closed__1));
v___x_2007_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__23));
v___x_2008_ = lean_string_append(v___x_2007_, v_each_1987_);
v___x_2009_ = lean_string_append(v___x_2008_, v___x_1988_);
v___x_2010_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25, &lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___closed__25);
v___x_2011_ = lean_apply_1(v_run_1986_, v___x_2006_);
v___x_2012_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_2012_, 0, v___x_2006_);
lean_ctor_set(v___x_2012_, 1, v___x_2009_);
lean_ctor_set(v___x_2012_, 2, v___x_2010_);
lean_ctor_set(v___x_2012_, 3, v___x_1994_);
lean_ctor_set(v___x_2012_, 4, v___x_2011_);
v___x_2013_ = lean_array_push(v___x_2002_, v___x_1996_);
v___x_2014_ = lean_array_push(v___x_2013_, v___x_2005_);
v___x_2015_ = lean_array_push(v___x_2014_, v___x_2012_);
return v___x_2015_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith___boxed(lean_object* v_run_2016_, lean_object* v_each_2017_){
_start:
{
lean_object* v_res_2018_; 
v_res_2018_ = lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(v_run_2016_, v_each_2017_);
lean_dec_ref(v_each_2017_);
return v_res_2018_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commands(lean_object* v_backend_2019_){
_start:
{
lean_object* v___x_2020_; lean_object* v___x_2021_; lean_object* v___x_2022_; 
v___x_2020_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_execute___boxed), 4, 1);
lean_closure_set(v___x_2020_, 0, v_backend_2019_);
v___x_2021_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__6));
v___x_2022_ = lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(v___x_2020_, v___x_2021_);
return v___x_2022_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0(lean_object* v_command_2026_, lean_object* v_as_2027_, size_t v_sz_2028_, size_t v_i_2029_, lean_object* v_b_2030_){
_start:
{
uint8_t v___x_2031_; 
v___x_2031_ = lean_usize_dec_lt(v_i_2029_, v_sz_2028_);
if (v___x_2031_ == 0)
{
lean_inc_ref(v_b_2030_);
return v_b_2030_;
}
else
{
lean_object* v_a_2032_; lean_object* v_name_2033_; lean_object* v___x_2034_; uint8_t v___x_2035_; 
v_a_2032_ = lean_array_uget_borrowed(v_as_2027_, v_i_2029_);
v_name_2033_ = lean_ctor_get(v_a_2032_, 0);
v___x_2034_ = lean_box(0);
v___x_2035_ = lean_string_dec_eq(v_name_2033_, v_command_2026_);
if (v___x_2035_ == 0)
{
lean_object* v___x_2036_; size_t v___x_2037_; size_t v___x_2038_; 
v___x_2036_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___closed__0));
v___x_2037_ = ((size_t)1ULL);
v___x_2038_ = lean_usize_add(v_i_2029_, v___x_2037_);
v_i_2029_ = v___x_2038_;
v_b_2030_ = v___x_2036_;
goto _start;
}
else
{
lean_object* v___x_2040_; lean_object* v___x_2041_; lean_object* v___x_2042_; 
lean_inc(v_a_2032_);
v___x_2040_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2040_, 0, v_a_2032_);
v___x_2041_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2041_, 0, v___x_2040_);
v___x_2042_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2042_, 0, v___x_2041_);
lean_ctor_set(v___x_2042_, 1, v___x_2034_);
return v___x_2042_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___boxed(lean_object* v_command_2043_, lean_object* v_as_2044_, lean_object* v_sz_2045_, lean_object* v_i_2046_, lean_object* v_b_2047_){
_start:
{
size_t v_sz_boxed_2048_; size_t v_i_boxed_2049_; lean_object* v_res_2050_; 
v_sz_boxed_2048_ = lean_unbox_usize(v_sz_2045_);
lean_dec(v_sz_2045_);
v_i_boxed_2049_ = lean_unbox_usize(v_i_2046_);
lean_dec(v_i_2046_);
v_res_2050_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0(v_command_2043_, v_as_2044_, v_sz_boxed_2048_, v_i_boxed_2049_, v_b_2047_);
lean_dec_ref(v_b_2047_);
lean_dec_ref(v_as_2044_);
lean_dec_ref(v_command_2043_);
return v_res_2050_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run(lean_object* v_backend_2054_, lean_object* v_command_2055_, lean_object* v_args_2056_){
_start:
{
lean_object* v_lang_2058_; lean_object* v___x_2059_; lean_object* v___x_2060_; size_t v_sz_2061_; size_t v___x_2062_; lean_object* v___x_2063_; lean_object* v_fst_2064_; lean_object* v___x_2065_; lean_object* v_place_2066_; 
v_lang_2058_ = lean_ctor_get(v_backend_2054_, 0);
lean_inc_ref(v_lang_2058_);
v___x_2059_ = lp_leanfran_x2dcpp_Leanfran_Embed_commands(v_backend_2054_);
v___x_2060_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0___closed__0));
v_sz_2061_ = lean_array_size(v___x_2059_);
v___x_2062_ = ((size_t)0ULL);
v___x_2063_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_run_spec__0(v_command_2055_, v___x_2059_, v_sz_2061_, v___x_2062_, v___x_2060_);
lean_dec_ref(v___x_2059_);
v_fst_2064_ = lean_ctor_get(v___x_2063_, 0);
lean_inc(v_fst_2064_);
lean_dec_ref(v___x_2063_);
v___x_2065_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__0));
v_place_2066_ = lean_string_append(v___x_2065_, v_lang_2058_);
lean_dec_ref(v_lang_2058_);
if (lean_obj_tag(v_fst_2064_) == 0)
{
lean_dec(v_args_2056_);
goto v___jp_2067_;
}
else
{
lean_object* v_val_2073_; 
v_val_2073_ = lean_ctor_get(v_fst_2064_, 0);
lean_inc(v_val_2073_);
lean_dec_ref_known(v_fst_2064_, 1);
if (lean_obj_tag(v_val_2073_) == 0)
{
lean_dec(v_args_2056_);
goto v___jp_2067_;
}
else
{
lean_object* v_val_2074_; lean_object* v___x_2075_; 
v_val_2074_ = lean_ctor_get(v_val_2073_, 0);
lean_inc(v_val_2074_);
lean_dec_ref_known(v_val_2073_, 1);
v___x_2075_ = lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(v_place_2066_, v_val_2074_, v_args_2056_);
return v___x_2075_;
}
}
v___jp_2067_:
{
lean_object* v___x_2068_; lean_object* v___x_2069_; lean_object* v___x_2070_; lean_object* v___x_2071_; lean_object* v___x_2072_; 
v___x_2068_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__1));
v___x_2069_ = lean_string_append(v___x_2068_, v_command_2055_);
v___x_2070_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_run___closed__2));
v___x_2071_ = lean_string_append(v___x_2069_, v___x_2070_);
v___x_2072_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v_place_2066_, v___x_2071_);
lean_dec_ref(v___x_2071_);
lean_dec_ref(v_place_2066_);
return v___x_2072_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_run___boxed(lean_object* v_backend_2076_, lean_object* v_command_2077_, lean_object* v_args_2078_, lean_object* v_a_2079_){
_start:
{
lean_object* v_res_2080_; 
v_res_2080_ = lp_leanfran_x2dcpp_Leanfran_Embed_run(v_backend_2076_, v_command_2077_, v_args_2078_);
lean_dec_ref(v_command_2077_);
return v_res_2080_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Theorems(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Cli(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Theorems(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__0___boxed__const__1);
lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_statusCommand___closed__1___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
