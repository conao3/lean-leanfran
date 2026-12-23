// Lean compiler output
// Module: Leanfran.Embed.Verify
// Imports: public import Init public meta import Init public import Leanfran.Embed.Sync public import Leanfran.Embed.Models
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
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_fset(lean_object*, lean_object*, lean_object*);
uint64_t lean_string_hash(lean_object*);
uint64_t lean_uint64_mix_hash(uint64_t, uint64_t);
uint64_t lean_uint64_shift_right(uint64_t, uint64_t);
uint64_t lean_uint64_xor(uint64_t, uint64_t);
size_t lean_uint64_to_usize(uint64_t);
size_t lean_usize_sub(size_t, size_t);
size_t lean_usize_land(size_t, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(uint8_t);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
uint8_t l_System_FilePath_isDir(lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* lean_io_remove_file(lean_object*);
lean_object* l_IO_FS_removeDirAll(lean_object*);
size_t lean_array_size(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(lean_object*, lean_object*);
lean_object* l_System_FilePath_extension(lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(lean_object*, lean_object*);
lean_object* l_System_FilePath_walkDir(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_Pos_nextn(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_array_propagate_mark(lean_object*, lean_object*);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_display(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_List_head_x3f___redArg(lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_late_spec__3(lean_object*, lean_object*, size_t, size_t);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(lean_object*, size_t, size_t, lean_object*);
uint8_t l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(lean_object*, lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
lean_object* l_List_zipWith___at___00List_zip_spec__0___redArg(lean_object*, lean_object*);
lean_object* lean_string_data(lean_object*);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* l_List_getLast_x3f___redArg(lean_object*);
lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(lean_object*, lean_object*, lean_object*);
lean_object* l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_inScope(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__1(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__2_spec__4_spec__6(lean_object*, lean_object*, lean_object*);
lean_object* l_List_getLast_x21___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(lean_object*, lean_object*);
lean_object* l_String_toName(lean_object*);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__9(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__8___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_instBEqLockInputs_beq(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_LockTheorem_before(lean_object*, lean_object*);
lean_object* lean_array_pop(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Sync_translate(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_functionRows_spec__2(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_functionRows_spec__3_spec__4___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_Row_text(lean_object*);
lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__9___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* l_Lean_Json_getArr_x3f(lean_object*);
lean_object* l_Array_zip___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* l_IO_FS_writeFile(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_readLock(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(lean_object*, size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__16(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lake"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "build"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "lib"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "ir"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ": error: "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "error: "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Proofs/"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "lean/"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0(uint32_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "+"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "calls "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = ", which is unextracted"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "not translated"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__9(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__1(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "="};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__2(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "could not build "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "model"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "label"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "specs"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lake"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Init"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Std"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lean"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__7_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43(lean_object*, uint8_t, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__18(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0;
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "import "};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "spec"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "invalid obligations check response: "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "status"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "detail"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "axioms"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "file"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "line"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = ".proof."};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "column"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__8_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Proofs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "obligations did not pass check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__5_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = " obligations check exited with "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "obligations.json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "env"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "--lang"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "obligations"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--modules"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__14_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--obligations"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__16_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "--rejected"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__18_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__18_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__19_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__20_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__21 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__21_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__22 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__22_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__23 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__23_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__24 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__24_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__24_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__25_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree(lean_object* v_path_1_){
_start:
{
uint8_t v___x_3_; 
v___x_3_ = l_System_FilePath_isDir(v_path_1_);
if (v___x_3_ == 0)
{
uint8_t v___x_4_; 
v___x_4_ = l_System_FilePath_pathExists(v_path_1_);
if (v___x_4_ == 0)
{
lean_object* v___x_5_; lean_object* v___x_6_; 
v___x_5_ = lean_box(0);
v___x_6_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_6_, 0, v___x_5_);
return v___x_6_;
}
else
{
lean_object* v___x_7_; 
v___x_7_ = lean_io_remove_file(v_path_1_);
return v___x_7_;
}
}
else
{
lean_object* v___x_8_; 
v___x_8_ = l_IO_FS_removeDirAll(v_path_1_);
return v___x_8_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree___boxed(lean_object* v_path_9_, lean_object* v_a_10_){
_start:
{
lean_object* v_res_11_; 
v_res_11_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree(v_path_9_);
lean_dec_ref(v_path_9_);
return v_res_11_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0(uint8_t v_val_12_, lean_object* v_x_13_){
_start:
{
lean_object* v___x_15_; lean_object* v___x_16_; 
v___x_15_ = lean_box(v_val_12_);
v___x_16_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_16_, 0, v___x_15_);
return v___x_16_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0___boxed(lean_object* v_val_17_, lean_object* v_x_18_, lean_object* v___y_19_){
_start:
{
uint8_t v_val_1982__boxed_20_; lean_object* v_res_21_; 
v_val_1982__boxed_20_ = lean_unbox(v_val_17_);
v_res_21_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0(v_val_1982__boxed_20_, v_x_18_);
lean_dec_ref(v_x_18_);
return v_res_21_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3(lean_object* v_dir_25_, lean_object* v_ctx_26_, lean_object* v_kept_27_, lean_object* v_as_28_, size_t v_sz_29_, size_t v_i_30_, lean_object* v_b_31_){
_start:
{
lean_object* v_a_34_; uint8_t v___x_38_; 
v___x_38_ = lean_usize_dec_lt(v_i_30_, v_sz_29_);
if (v___x_38_ == 0)
{
lean_object* v___x_39_; 
lean_dec_ref(v_ctx_26_);
lean_dec_ref(v_dir_25_);
v___x_39_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_39_, 0, v_b_31_);
return v___x_39_;
}
else
{
lean_object* v___x_40_; lean_object* v_a_41_; lean_object* v___x_47_; lean_object* v___x_48_; uint8_t v___x_49_; 
v___x_40_ = lean_box(0);
v_a_41_ = lean_array_uget_borrowed(v_as_28_, v_i_30_);
lean_inc(v_a_41_);
v___x_47_ = l_System_FilePath_extension(v_a_41_);
v___x_48_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__1));
v___x_49_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v___x_47_, v___x_48_);
lean_dec(v___x_47_);
if (v___x_49_ == 0)
{
if (v___x_49_ == 0)
{
v_a_34_ = v___x_40_;
goto v___jp_33_;
}
else
{
goto v___jp_42_;
}
}
else
{
lean_object* v___x_50_; 
lean_inc(v_a_41_);
lean_inc_ref(v_dir_25_);
v___x_50_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_25_, v_a_41_);
if (lean_obj_tag(v___x_50_) == 0)
{
goto v___jp_42_;
}
else
{
lean_object* v_val_51_; uint8_t v___x_52_; 
v_val_51_ = lean_ctor_get(v___x_50_, 0);
lean_inc(v_val_51_);
lean_dec_ref_known(v___x_50_, 1);
v___x_52_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_kept_27_, v_val_51_);
lean_dec(v_val_51_);
if (v___x_52_ == 0)
{
goto v___jp_42_;
}
else
{
v_a_34_ = v___x_40_;
goto v___jp_33_;
}
}
}
v___jp_42_:
{
lean_object* v___x_43_; 
v___x_43_ = lean_io_remove_file(v_a_41_);
if (lean_obj_tag(v___x_43_) == 0)
{
lean_object* v___x_44_; 
lean_dec_ref_known(v___x_43_, 1);
lean_inc(v_a_41_);
lean_inc_ref(v_dir_25_);
v___x_44_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_25_, v_a_41_);
if (lean_obj_tag(v___x_44_) == 1)
{
lean_object* v_val_45_; lean_object* v___x_46_; 
v_val_45_ = lean_ctor_get(v___x_44_, 0);
lean_inc(v_val_45_);
lean_dec_ref_known(v___x_44_, 1);
lean_inc_ref(v_ctx_26_);
v___x_46_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_26_, v_val_45_);
if (lean_obj_tag(v___x_46_) == 0)
{
lean_dec_ref_known(v___x_46_, 1);
v_a_34_ = v___x_40_;
goto v___jp_33_;
}
else
{
lean_dec_ref(v_ctx_26_);
lean_dec_ref(v_dir_25_);
return v___x_46_;
}
}
else
{
lean_dec(v___x_44_);
v_a_34_ = v___x_40_;
goto v___jp_33_;
}
}
else
{
lean_dec_ref(v_ctx_26_);
lean_dec_ref(v_dir_25_);
return v___x_43_;
}
}
}
v___jp_33_:
{
size_t v___x_35_; size_t v___x_36_; 
v___x_35_ = ((size_t)1ULL);
v___x_36_ = lean_usize_add(v_i_30_, v___x_35_);
v_i_30_ = v___x_36_;
v_b_31_ = v_a_34_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___boxed(lean_object* v_dir_53_, lean_object* v_ctx_54_, lean_object* v_kept_55_, lean_object* v_as_56_, lean_object* v_sz_57_, lean_object* v_i_58_, lean_object* v_b_59_, lean_object* v___y_60_){
_start:
{
size_t v_sz_boxed_61_; size_t v_i_boxed_62_; lean_object* v_res_63_; 
v_sz_boxed_61_ = lean_unbox_usize(v_sz_57_);
lean_dec(v_sz_57_);
v_i_boxed_62_ = lean_unbox_usize(v_i_58_);
lean_dec(v_i_58_);
v_res_63_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3(v_dir_53_, v_ctx_54_, v_kept_55_, v_as_56_, v_sz_boxed_61_, v_i_boxed_62_, v_b_59_);
lean_dec_ref(v_as_56_);
lean_dec_ref(v_kept_55_);
return v_res_63_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2(lean_object* v_dir_64_, lean_object* v_ctx_65_, lean_object* v_kept_66_, lean_object* v_as_67_, size_t v_sz_68_, size_t v_i_69_, lean_object* v_b_70_){
_start:
{
lean_object* v_a_73_; uint8_t v___x_77_; 
v___x_77_ = lean_usize_dec_lt(v_i_69_, v_sz_68_);
if (v___x_77_ == 0)
{
lean_object* v___x_78_; 
lean_dec_ref(v_ctx_65_);
lean_dec_ref(v_dir_64_);
v___x_78_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_78_, 0, v_b_70_);
return v___x_78_;
}
else
{
lean_object* v___x_79_; lean_object* v_a_80_; lean_object* v___x_86_; lean_object* v___x_87_; uint8_t v___x_88_; 
v___x_79_ = lean_box(0);
v_a_80_ = lean_array_uget_borrowed(v_as_67_, v_i_69_);
lean_inc(v_a_80_);
v___x_86_ = l_System_FilePath_extension(v_a_80_);
v___x_87_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__1));
v___x_88_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v___x_86_, v___x_87_);
lean_dec(v___x_86_);
if (v___x_88_ == 0)
{
if (v___x_88_ == 0)
{
v_a_73_ = v___x_79_;
goto v___jp_72_;
}
else
{
goto v___jp_81_;
}
}
else
{
lean_object* v___x_89_; 
lean_inc(v_a_80_);
lean_inc_ref(v_dir_64_);
v___x_89_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_64_, v_a_80_);
if (lean_obj_tag(v___x_89_) == 0)
{
goto v___jp_81_;
}
else
{
lean_object* v_val_90_; uint8_t v___x_91_; 
v_val_90_ = lean_ctor_get(v___x_89_, 0);
lean_inc(v_val_90_);
lean_dec_ref_known(v___x_89_, 1);
v___x_91_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_kept_66_, v_val_90_);
lean_dec(v_val_90_);
if (v___x_91_ == 0)
{
goto v___jp_81_;
}
else
{
v_a_73_ = v___x_79_;
goto v___jp_72_;
}
}
}
v___jp_81_:
{
lean_object* v___x_82_; 
v___x_82_ = lean_io_remove_file(v_a_80_);
if (lean_obj_tag(v___x_82_) == 0)
{
lean_object* v___x_83_; 
lean_dec_ref_known(v___x_82_, 1);
lean_inc(v_a_80_);
lean_inc_ref(v_dir_64_);
v___x_83_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_64_, v_a_80_);
if (lean_obj_tag(v___x_83_) == 1)
{
lean_object* v_val_84_; lean_object* v___x_85_; 
v_val_84_ = lean_ctor_get(v___x_83_, 0);
lean_inc(v_val_84_);
lean_dec_ref_known(v___x_83_, 1);
lean_inc_ref(v_ctx_65_);
v___x_85_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_65_, v_val_84_);
if (lean_obj_tag(v___x_85_) == 0)
{
lean_dec_ref_known(v___x_85_, 1);
v_a_73_ = v___x_79_;
goto v___jp_72_;
}
else
{
lean_dec_ref(v_ctx_65_);
lean_dec_ref(v_dir_64_);
return v___x_85_;
}
}
else
{
lean_dec(v___x_83_);
v_a_73_ = v___x_79_;
goto v___jp_72_;
}
}
else
{
lean_dec_ref(v_ctx_65_);
lean_dec_ref(v_dir_64_);
return v___x_82_;
}
}
}
v___jp_72_:
{
size_t v___x_74_; size_t v___x_75_; lean_object* v___x_76_; 
v___x_74_ = ((size_t)1ULL);
v___x_75_ = lean_usize_add(v_i_69_, v___x_74_);
v___x_76_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3(v_dir_64_, v_ctx_65_, v_kept_66_, v_as_67_, v_sz_68_, v___x_75_, v_a_73_);
return v___x_76_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2___boxed(lean_object* v_dir_92_, lean_object* v_ctx_93_, lean_object* v_kept_94_, lean_object* v_as_95_, lean_object* v_sz_96_, lean_object* v_i_97_, lean_object* v_b_98_, lean_object* v___y_99_){
_start:
{
size_t v_sz_boxed_100_; size_t v_i_boxed_101_; lean_object* v_res_102_; 
v_sz_boxed_100_ = lean_unbox_usize(v_sz_96_);
lean_dec(v_sz_96_);
v_i_boxed_101_ = lean_unbox_usize(v_i_97_);
lean_dec(v_i_97_);
v_res_102_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2(v_dir_92_, v_ctx_93_, v_kept_94_, v_as_95_, v_sz_boxed_100_, v_i_boxed_101_, v_b_98_);
lean_dec_ref(v_as_95_);
lean_dec_ref(v_kept_94_);
return v_res_102_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1(lean_object* v_dir_103_, lean_object* v_kept_104_, lean_object* v_as_105_, size_t v_i_106_, size_t v_stop_107_){
_start:
{
uint8_t v___x_112_; 
v___x_112_ = lean_usize_dec_eq(v_i_106_, v_stop_107_);
if (v___x_112_ == 0)
{
lean_object* v___x_113_; lean_object* v___x_114_; 
v___x_113_ = lean_array_uget_borrowed(v_as_105_, v_i_106_);
lean_inc(v___x_113_);
lean_inc_ref(v_dir_103_);
v___x_114_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_103_, v___x_113_);
if (lean_obj_tag(v___x_114_) == 0)
{
goto v___jp_108_;
}
else
{
lean_object* v_val_115_; uint8_t v___x_116_; 
v_val_115_ = lean_ctor_get(v___x_114_, 0);
lean_inc(v_val_115_);
lean_dec_ref_known(v___x_114_, 1);
v___x_116_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_kept_104_, v_val_115_);
lean_dec(v_val_115_);
if (v___x_116_ == 0)
{
goto v___jp_108_;
}
else
{
lean_dec_ref(v_dir_103_);
return v___x_116_;
}
}
}
else
{
uint8_t v___x_117_; 
lean_dec_ref(v_dir_103_);
v___x_117_ = 0;
return v___x_117_;
}
v___jp_108_:
{
size_t v___x_109_; size_t v___x_110_; 
v___x_109_ = ((size_t)1ULL);
v___x_110_ = lean_usize_add(v_i_106_, v___x_109_);
v_i_106_ = v___x_110_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1___boxed(lean_object* v_dir_118_, lean_object* v_kept_119_, lean_object* v_as_120_, lean_object* v_i_121_, lean_object* v_stop_122_){
_start:
{
size_t v_i_boxed_123_; size_t v_stop_boxed_124_; uint8_t v_res_125_; lean_object* v_r_126_; 
v_i_boxed_123_ = lean_unbox_usize(v_i_121_);
lean_dec(v_i_121_);
v_stop_boxed_124_ = lean_unbox_usize(v_stop_122_);
lean_dec(v_stop_122_);
v_res_125_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1(v_dir_118_, v_kept_119_, v_as_120_, v_i_boxed_123_, v_stop_boxed_124_);
lean_dec_ref(v_as_120_);
lean_dec_ref(v_kept_119_);
v_r_126_ = lean_box(v_res_125_);
return v_r_126_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1(lean_object* v_dir_127_, lean_object* v_kept_128_, lean_object* v_as_129_, size_t v_i_130_, size_t v_stop_131_){
_start:
{
uint8_t v___x_136_; 
v___x_136_ = lean_usize_dec_eq(v_i_130_, v_stop_131_);
if (v___x_136_ == 0)
{
lean_object* v___x_137_; lean_object* v___x_138_; 
v___x_137_ = lean_array_uget_borrowed(v_as_129_, v_i_130_);
lean_inc(v___x_137_);
lean_inc_ref(v_dir_127_);
v___x_138_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_127_, v___x_137_);
if (lean_obj_tag(v___x_138_) == 0)
{
goto v___jp_132_;
}
else
{
lean_object* v_val_139_; uint8_t v___x_140_; 
v_val_139_ = lean_ctor_get(v___x_138_, 0);
lean_inc(v_val_139_);
lean_dec_ref_known(v___x_138_, 1);
v___x_140_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_kept_128_, v_val_139_);
lean_dec(v_val_139_);
if (v___x_140_ == 0)
{
goto v___jp_132_;
}
else
{
lean_dec_ref(v_dir_127_);
return v___x_140_;
}
}
}
else
{
uint8_t v___x_141_; 
lean_dec_ref(v_dir_127_);
v___x_141_ = 0;
return v___x_141_;
}
v___jp_132_:
{
size_t v___x_133_; size_t v___x_134_; uint8_t v___x_135_; 
v___x_133_ = ((size_t)1ULL);
v___x_134_ = lean_usize_add(v_i_130_, v___x_133_);
v___x_135_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1_spec__1(v_dir_127_, v_kept_128_, v_as_129_, v___x_134_, v_stop_131_);
return v___x_135_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1___boxed(lean_object* v_dir_142_, lean_object* v_kept_143_, lean_object* v_as_144_, lean_object* v_i_145_, lean_object* v_stop_146_){
_start:
{
size_t v_i_boxed_147_; size_t v_stop_boxed_148_; uint8_t v_res_149_; lean_object* v_r_150_; 
v_i_boxed_147_ = lean_unbox_usize(v_i_145_);
lean_dec(v_i_145_);
v_stop_boxed_148_ = lean_unbox_usize(v_stop_146_);
lean_dec(v_stop_146_);
v_res_149_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1(v_dir_142_, v_kept_143_, v_as_144_, v_i_boxed_147_, v_stop_boxed_148_);
lean_dec_ref(v_as_144_);
lean_dec_ref(v_kept_143_);
v_r_150_ = lean_box(v_res_149_);
return v_r_150_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg(lean_object* v_as_x27_151_, lean_object* v_b_152_){
_start:
{
if (lean_obj_tag(v_as_x27_151_) == 0)
{
lean_object* v___x_154_; 
v___x_154_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_154_, 0, v_b_152_);
return v___x_154_;
}
else
{
lean_object* v_head_155_; lean_object* v_tail_156_; lean_object* v___x_157_; lean_object* v___x_158_; 
v_head_155_ = lean_ctor_get(v_as_x27_151_, 0);
v_tail_156_ = lean_ctor_get(v_as_x27_151_, 1);
v___x_157_ = lean_box(0);
v___x_158_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeTree(v_head_155_);
if (lean_obj_tag(v___x_158_) == 0)
{
lean_dec_ref_known(v___x_158_, 1);
v_as_x27_151_ = v_tail_156_;
v_b_152_ = v___x_157_;
goto _start;
}
else
{
return v___x_158_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg___boxed(lean_object* v_as_x27_160_, lean_object* v_b_161_, lean_object* v___y_162_){
_start:
{
lean_object* v_res_163_; 
v_res_163_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg(v_as_x27_160_, v_b_161_);
lean_dec(v_as_x27_160_);
return v_res_163_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules(lean_object* v_ctx_168_, lean_object* v_dir_169_, lean_object* v_top_170_, lean_object* v_kept_171_){
_start:
{
lean_object* v_source_173_; lean_object* v_files_203_; uint8_t v___x_221_; 
lean_inc_ref(v_top_170_);
lean_inc_ref(v_dir_169_);
v_source_173_ = l_System_FilePath_join(v_dir_169_, v_top_170_);
v___x_221_ = l_System_FilePath_isDir(v_source_173_);
if (v___x_221_ == 0)
{
lean_object* v___x_222_; lean_object* v___x_223_; lean_object* v___x_224_; 
v___x_222_ = lean_unsigned_to_nat(1u);
v___x_223_ = lean_mk_empty_array_with_capacity(v___x_222_);
lean_inc_ref(v_source_173_);
v___x_224_ = lean_array_push(v___x_223_, v_source_173_);
v_files_203_ = v___x_224_;
goto v___jp_202_;
}
else
{
lean_object* v___x_225_; lean_object* v___f_226_; lean_object* v___x_227_; 
v___x_225_ = lean_box(v___x_221_);
v___f_226_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___lam__0___boxed), 3, 1);
lean_closure_set(v___f_226_, 0, v___x_225_);
lean_inc_ref(v_source_173_);
v___x_227_ = l_System_FilePath_walkDir(v_source_173_, v___f_226_);
if (lean_obj_tag(v___x_227_) == 0)
{
lean_object* v_a_228_; 
v_a_228_ = lean_ctor_get(v___x_227_, 0);
lean_inc(v_a_228_);
lean_dec_ref_known(v___x_227_, 1);
v_files_203_ = v_a_228_;
goto v___jp_202_;
}
else
{
lean_object* v_a_229_; lean_object* v___x_231_; uint8_t v_isShared_232_; uint8_t v_isSharedCheck_236_; 
lean_dec_ref(v_source_173_);
lean_dec_ref(v_top_170_);
lean_dec_ref(v_dir_169_);
lean_dec_ref(v_ctx_168_);
v_a_229_ = lean_ctor_get(v___x_227_, 0);
v_isSharedCheck_236_ = !lean_is_exclusive(v___x_227_);
if (v_isSharedCheck_236_ == 0)
{
v___x_231_ = v___x_227_;
v_isShared_232_ = v_isSharedCheck_236_;
goto v_resetjp_230_;
}
else
{
lean_inc(v_a_229_);
lean_dec(v___x_227_);
v___x_231_ = lean_box(0);
v_isShared_232_ = v_isSharedCheck_236_;
goto v_resetjp_230_;
}
v_resetjp_230_:
{
lean_object* v___x_234_; 
if (v_isShared_232_ == 0)
{
v___x_234_ = v___x_231_;
goto v_reusejp_233_;
}
else
{
lean_object* v_reuseFailAlloc_235_; 
v_reuseFailAlloc_235_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_235_, 0, v_a_229_);
v___x_234_ = v_reuseFailAlloc_235_;
goto v_reusejp_233_;
}
v_reusejp_233_:
{
return v___x_234_;
}
}
}
}
v___jp_174_:
{
lean_object* v_workspace_175_; lean_object* v___x_176_; lean_object* v___x_177_; lean_object* v___x_178_; lean_object* v___x_179_; lean_object* v___x_180_; lean_object* v___x_181_; lean_object* v___x_182_; lean_object* v___x_183_; lean_object* v___x_184_; lean_object* v___x_185_; lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_188_; lean_object* v___x_189_; lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v___x_192_; lean_object* v___x_193_; 
v_workspace_175_ = lean_ctor_get(v_ctx_168_, 4);
lean_inc_ref(v_workspace_175_);
lean_dec_ref(v_ctx_168_);
v___x_176_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__0));
v___x_177_ = l_System_FilePath_join(v_workspace_175_, v___x_176_);
v___x_178_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1));
v___x_179_ = l_System_FilePath_join(v___x_177_, v___x_178_);
v___x_180_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__2));
lean_inc_ref(v___x_179_);
v___x_181_ = l_System_FilePath_join(v___x_179_, v___x_180_);
v___x_182_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2_spec__3___closed__0));
v___x_183_ = l_System_FilePath_join(v___x_181_, v___x_182_);
lean_inc_ref(v_top_170_);
v___x_184_ = l_System_FilePath_join(v___x_183_, v_top_170_);
v___x_185_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__3));
v___x_186_ = l_System_FilePath_join(v___x_179_, v___x_185_);
v___x_187_ = l_System_FilePath_join(v___x_186_, v_top_170_);
v___x_188_ = lean_box(0);
v___x_189_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_189_, 0, v___x_187_);
lean_ctor_set(v___x_189_, 1, v___x_188_);
v___x_190_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_190_, 0, v___x_184_);
lean_ctor_set(v___x_190_, 1, v___x_189_);
v___x_191_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_191_, 0, v_source_173_);
lean_ctor_set(v___x_191_, 1, v___x_190_);
v___x_192_ = lean_box(0);
v___x_193_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg(v___x_191_, v___x_192_);
lean_dec_ref_known(v___x_191_, 2);
if (lean_obj_tag(v___x_193_) == 0)
{
lean_object* v___x_195_; uint8_t v_isShared_196_; uint8_t v_isSharedCheck_200_; 
v_isSharedCheck_200_ = !lean_is_exclusive(v___x_193_);
if (v_isSharedCheck_200_ == 0)
{
lean_object* v_unused_201_; 
v_unused_201_ = lean_ctor_get(v___x_193_, 0);
lean_dec(v_unused_201_);
v___x_195_ = v___x_193_;
v_isShared_196_ = v_isSharedCheck_200_;
goto v_resetjp_194_;
}
else
{
lean_dec(v___x_193_);
v___x_195_ = lean_box(0);
v_isShared_196_ = v_isSharedCheck_200_;
goto v_resetjp_194_;
}
v_resetjp_194_:
{
lean_object* v___x_198_; 
if (v_isShared_196_ == 0)
{
lean_ctor_set(v___x_195_, 0, v___x_192_);
v___x_198_ = v___x_195_;
goto v_reusejp_197_;
}
else
{
lean_object* v_reuseFailAlloc_199_; 
v_reuseFailAlloc_199_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_199_, 0, v___x_192_);
v___x_198_ = v_reuseFailAlloc_199_;
goto v_reusejp_197_;
}
v_reusejp_197_:
{
return v___x_198_;
}
}
}
else
{
return v___x_193_;
}
}
v___jp_202_:
{
lean_object* v___x_204_; lean_object* v___x_205_; uint8_t v___x_206_; 
v___x_204_ = lean_unsigned_to_nat(0u);
v___x_205_ = lean_array_get_size(v_files_203_);
v___x_206_ = lean_nat_dec_lt(v___x_204_, v___x_205_);
if (v___x_206_ == 0)
{
lean_dec_ref(v_files_203_);
lean_dec_ref(v_dir_169_);
goto v___jp_174_;
}
else
{
if (v___x_206_ == 0)
{
lean_dec_ref(v_files_203_);
lean_dec_ref(v_dir_169_);
goto v___jp_174_;
}
else
{
size_t v___x_207_; size_t v___x_208_; uint8_t v___x_209_; 
v___x_207_ = ((size_t)0ULL);
v___x_208_ = lean_usize_of_nat(v___x_205_);
lean_inc_ref(v_dir_169_);
v___x_209_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__1(v_dir_169_, v_kept_171_, v_files_203_, v___x_207_, v___x_208_);
if (v___x_209_ == 0)
{
lean_dec_ref(v_files_203_);
lean_dec_ref(v_dir_169_);
goto v___jp_174_;
}
else
{
lean_object* v___x_210_; size_t v_sz_211_; lean_object* v___x_212_; 
lean_dec_ref(v_source_173_);
lean_dec_ref(v_top_170_);
v___x_210_ = lean_box(0);
v_sz_211_ = lean_array_size(v_files_203_);
v___x_212_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__2(v_dir_169_, v_ctx_168_, v_kept_171_, v_files_203_, v_sz_211_, v___x_207_, v___x_210_);
lean_dec_ref(v_files_203_);
if (lean_obj_tag(v___x_212_) == 0)
{
lean_object* v___x_214_; uint8_t v_isShared_215_; uint8_t v_isSharedCheck_219_; 
v_isSharedCheck_219_ = !lean_is_exclusive(v___x_212_);
if (v_isSharedCheck_219_ == 0)
{
lean_object* v_unused_220_; 
v_unused_220_ = lean_ctor_get(v___x_212_, 0);
lean_dec(v_unused_220_);
v___x_214_ = v___x_212_;
v_isShared_215_ = v_isSharedCheck_219_;
goto v_resetjp_213_;
}
else
{
lean_dec(v___x_212_);
v___x_214_ = lean_box(0);
v_isShared_215_ = v_isSharedCheck_219_;
goto v_resetjp_213_;
}
v_resetjp_213_:
{
lean_object* v___x_217_; 
if (v_isShared_215_ == 0)
{
lean_ctor_set(v___x_214_, 0, v___x_210_);
v___x_217_ = v___x_214_;
goto v_reusejp_216_;
}
else
{
lean_object* v_reuseFailAlloc_218_; 
v_reuseFailAlloc_218_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_218_, 0, v___x_210_);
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
return v___x_212_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___boxed(lean_object* v_ctx_237_, lean_object* v_dir_238_, lean_object* v_top_239_, lean_object* v_kept_240_, lean_object* v_a_241_){
_start:
{
lean_object* v_res_242_; 
v_res_242_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules(v_ctx_237_, v_dir_238_, v_top_239_, v_kept_240_);
lean_dec_ref(v_kept_240_);
return v_res_242_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0(lean_object* v_as_243_, lean_object* v_as_x27_244_, lean_object* v_b_245_, lean_object* v_a_246_){
_start:
{
lean_object* v___x_248_; 
v___x_248_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___redArg(v_as_x27_244_, v_b_245_);
return v___x_248_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0___boxed(lean_object* v_as_249_, lean_object* v_as_x27_250_, lean_object* v_b_251_, lean_object* v_a_252_, lean_object* v___y_253_){
_start:
{
lean_object* v_res_254_; 
v_res_254_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules_spec__0(v_as_249_, v_as_x27_250_, v_b_251_, v_a_252_);
lean_dec(v_as_x27_250_);
lean_dec(v_as_249_);
return v_res_254_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2(lean_object* v_scan_255_, lean_object* v_as_256_, size_t v_i_257_, size_t v_stop_258_, lean_object* v_b_259_){
_start:
{
lean_object* v___y_261_; uint8_t v___x_265_; 
v___x_265_ = lean_usize_dec_eq(v_i_257_, v_stop_258_);
if (v___x_265_ == 0)
{
lean_object* v_scope_266_; lean_object* v___x_267_; lean_object* v_source_268_; uint8_t v___x_269_; 
v_scope_266_ = lean_ctor_get(v_scan_255_, 0);
v___x_267_ = lean_array_uget_borrowed(v_as_256_, v_i_257_);
v_source_268_ = lean_ctor_get(v___x_267_, 1);
v___x_269_ = lp_leanfran_x2dcpp_Leanfran_Embed_inScope(v_scope_266_, v_source_268_);
if (v___x_269_ == 0)
{
lean_object* v___x_270_; 
lean_inc(v___x_267_);
v___x_270_ = lean_array_push(v_b_259_, v___x_267_);
v___y_261_ = v___x_270_;
goto v___jp_260_;
}
else
{
v___y_261_ = v_b_259_;
goto v___jp_260_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2___boxed(lean_object* v_scan_271_, lean_object* v_as_272_, lean_object* v_i_273_, lean_object* v_stop_274_, lean_object* v_b_275_){
_start:
{
size_t v_i_boxed_276_; size_t v_stop_boxed_277_; lean_object* v_res_278_; 
v_i_boxed_276_ = lean_unbox_usize(v_i_273_);
lean_dec(v_i_273_);
v_stop_boxed_277_ = lean_unbox_usize(v_stop_274_);
lean_dec(v_stop_274_);
v_res_278_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2(v_scan_271_, v_as_272_, v_i_boxed_276_, v_stop_boxed_277_, v_b_275_);
lean_dec_ref(v_as_272_);
lean_dec_ref(v_scan_271_);
return v_res_278_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0(lean_object* v_x2_279_, lean_object* v_as_280_, size_t v_i_281_, size_t v_stop_282_){
_start:
{
uint8_t v___x_283_; 
v___x_283_ = lean_usize_dec_eq(v_i_281_, v_stop_282_);
if (v___x_283_ == 0)
{
lean_object* v___x_284_; lean_object* v_id_285_; lean_object* v_id_286_; uint8_t v___x_287_; 
v___x_284_ = lean_array_uget_borrowed(v_as_280_, v_i_281_);
v_id_285_ = lean_ctor_get(v___x_284_, 0);
v_id_286_ = lean_ctor_get(v_x2_279_, 0);
v___x_287_ = lean_string_dec_eq(v_id_285_, v_id_286_);
if (v___x_287_ == 0)
{
size_t v___x_288_; size_t v___x_289_; 
v___x_288_ = ((size_t)1ULL);
v___x_289_ = lean_usize_add(v_i_281_, v___x_288_);
v_i_281_ = v___x_289_;
goto _start;
}
else
{
return v___x_287_;
}
}
else
{
uint8_t v___x_291_; 
v___x_291_ = 0;
return v___x_291_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0___boxed(lean_object* v_x2_292_, lean_object* v_as_293_, lean_object* v_i_294_, lean_object* v_stop_295_){
_start:
{
size_t v_i_boxed_296_; size_t v_stop_boxed_297_; uint8_t v_res_298_; lean_object* v_r_299_; 
v_i_boxed_296_ = lean_unbox_usize(v_i_294_);
lean_dec(v_i_294_);
v_stop_boxed_297_ = lean_unbox_usize(v_stop_295_);
lean_dec(v_stop_295_);
v_res_298_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0(v_x2_292_, v_as_293_, v_i_boxed_296_, v_stop_boxed_297_);
lean_dec_ref(v_as_293_);
lean_dec_ref(v_x2_292_);
v_r_299_ = lean_box(v_res_298_);
return v_r_299_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1(lean_object* v_val_300_, lean_object* v_as_301_, size_t v_i_302_, size_t v_stop_303_, lean_object* v_b_304_){
_start:
{
lean_object* v___y_306_; uint8_t v___x_310_; 
v___x_310_ = lean_usize_dec_eq(v_i_302_, v_stop_303_);
if (v___x_310_ == 0)
{
lean_object* v_functions_311_; lean_object* v___x_312_; lean_object* v___x_313_; lean_object* v___x_314_; uint8_t v___x_315_; 
v_functions_311_ = lean_ctor_get(v_val_300_, 3);
v___x_312_ = lean_unsigned_to_nat(0u);
v___x_313_ = lean_array_uget_borrowed(v_as_301_, v_i_302_);
v___x_314_ = lean_array_get_size(v_functions_311_);
v___x_315_ = lean_nat_dec_lt(v___x_312_, v___x_314_);
if (v___x_315_ == 0)
{
lean_object* v___x_316_; 
lean_inc(v___x_313_);
v___x_316_ = lean_array_push(v_b_304_, v___x_313_);
v___y_306_ = v___x_316_;
goto v___jp_305_;
}
else
{
if (v___x_315_ == 0)
{
lean_object* v___x_317_; 
lean_inc(v___x_313_);
v___x_317_ = lean_array_push(v_b_304_, v___x_313_);
v___y_306_ = v___x_317_;
goto v___jp_305_;
}
else
{
size_t v___x_318_; size_t v___x_319_; uint8_t v___x_320_; 
v___x_318_ = ((size_t)0ULL);
v___x_319_ = lean_usize_of_nat(v___x_314_);
v___x_320_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__0(v___x_313_, v_functions_311_, v___x_318_, v___x_319_);
if (v___x_320_ == 0)
{
lean_object* v___x_321_; 
lean_inc(v___x_313_);
v___x_321_ = lean_array_push(v_b_304_, v___x_313_);
v___y_306_ = v___x_321_;
goto v___jp_305_;
}
else
{
v___y_306_ = v_b_304_;
goto v___jp_305_;
}
}
}
}
else
{
return v_b_304_;
}
v___jp_305_:
{
size_t v___x_307_; size_t v___x_308_; 
v___x_307_ = ((size_t)1ULL);
v___x_308_ = lean_usize_add(v_i_302_, v___x_307_);
v_i_302_ = v___x_308_;
v_b_304_ = v___y_306_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1___boxed(lean_object* v_val_322_, lean_object* v_as_323_, lean_object* v_i_324_, lean_object* v_stop_325_, lean_object* v_b_326_){
_start:
{
size_t v_i_boxed_327_; size_t v_stop_boxed_328_; lean_object* v_res_329_; 
v_i_boxed_327_ = lean_unbox_usize(v_i_324_);
lean_dec(v_i_324_);
v_stop_boxed_328_ = lean_unbox_usize(v_stop_325_);
lean_dec(v_stop_325_);
v_res_329_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1(v_val_322_, v_as_323_, v_i_boxed_327_, v_stop_boxed_328_, v_b_326_);
lean_dec_ref(v_as_323_);
lean_dec_ref(v_val_322_);
return v_res_329_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions(lean_object* v_saved_332_, lean_object* v_scan_333_, lean_object* v_current_334_){
_start:
{
lean_object* v___y_336_; lean_object* v___y_337_; lean_object* v___y_338_; lean_object* v___y_339_; lean_object* v___y_343_; lean_object* v___y_344_; lean_object* v___y_345_; lean_object* v___y_346_; lean_object* v___y_347_; lean_object* v___y_348_; lean_object* v___y_349_; lean_object* v___y_352_; lean_object* v___y_353_; lean_object* v___y_354_; lean_object* v___y_355_; lean_object* v___y_356_; lean_object* v___y_357_; lean_object* v___y_358_; lean_object* v___y_361_; lean_object* v_inputs_362_; lean_object* v_blocks_x3f_363_; lean_object* v_theorems_364_; lean_object* v_functions_365_; lean_object* v___y_366_; lean_object* v___y_374_; lean_object* v_inputs_375_; lean_object* v_blocks_x3f_376_; lean_object* v_theorems_377_; lean_object* v_functions_378_; lean_object* v___y_381_; lean_object* v___y_382_; lean_object* v___y_428_; 
if (lean_obj_tag(v_saved_332_) == 0)
{
lean_object* v___x_440_; 
v___x_440_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0));
v___y_428_ = v___x_440_;
goto v___jp_427_;
}
else
{
lean_object* v_val_441_; lean_object* v_functions_442_; 
v_val_441_ = lean_ctor_get(v_saved_332_, 0);
v_functions_442_ = lean_ctor_get(v_val_441_, 3);
lean_inc_ref(v_functions_442_);
v___y_428_ = v_functions_442_;
goto v___jp_427_;
}
v___jp_335_:
{
lean_object* v___x_340_; lean_object* v___x_341_; 
v___x_340_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_340_, 0, v___y_338_);
lean_ctor_set(v___x_340_, 1, v___y_337_);
lean_ctor_set(v___x_340_, 2, v___y_336_);
lean_ctor_set(v___x_340_, 3, v___y_339_);
v___x_341_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_341_, 0, v___x_340_);
return v___x_341_;
}
v___jp_342_:
{
lean_object* v___x_350_; 
v___x_350_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__8___redArg(v___y_345_, v___y_348_, v___y_346_, v___y_349_);
lean_dec(v___y_349_);
lean_dec(v___y_345_);
v___y_336_ = v___y_343_;
v___y_337_ = v___y_344_;
v___y_338_ = v___y_347_;
v___y_339_ = v___x_350_;
goto v___jp_335_;
}
v___jp_351_:
{
uint8_t v___x_359_; 
v___x_359_ = lean_nat_dec_le(v___y_358_, v___y_356_);
if (v___x_359_ == 0)
{
lean_dec(v___y_356_);
lean_inc(v___y_358_);
v___y_343_ = v___y_352_;
v___y_344_ = v___y_354_;
v___y_345_ = v___y_353_;
v___y_346_ = v___y_358_;
v___y_347_ = v___y_355_;
v___y_348_ = v___y_357_;
v___y_349_ = v___y_358_;
goto v___jp_342_;
}
else
{
v___y_343_ = v___y_352_;
v___y_344_ = v___y_354_;
v___y_345_ = v___y_353_;
v___y_346_ = v___y_358_;
v___y_347_ = v___y_355_;
v___y_348_ = v___y_357_;
v___y_349_ = v___y_356_;
goto v___jp_342_;
}
}
v___jp_360_:
{
lean_object* v___x_367_; lean_object* v___x_368_; uint8_t v___x_369_; 
v___x_367_ = l_Array_append___redArg(v___y_366_, v_functions_365_);
lean_dec_ref(v_functions_365_);
v___x_368_ = lean_array_get_size(v___x_367_);
v___x_369_ = lean_nat_dec_eq(v___x_368_, v___y_361_);
if (v___x_369_ == 0)
{
lean_object* v___x_370_; lean_object* v___x_371_; uint8_t v___x_372_; 
v___x_370_ = lean_unsigned_to_nat(1u);
v___x_371_ = lean_nat_sub(v___x_368_, v___x_370_);
v___x_372_ = lean_nat_dec_le(v___y_361_, v___x_371_);
if (v___x_372_ == 0)
{
lean_dec(v___y_361_);
lean_inc(v___x_371_);
v___y_352_ = v_theorems_364_;
v___y_353_ = v___x_368_;
v___y_354_ = v_blocks_x3f_363_;
v___y_355_ = v_inputs_362_;
v___y_356_ = v___x_371_;
v___y_357_ = v___x_367_;
v___y_358_ = v___x_371_;
goto v___jp_351_;
}
else
{
v___y_352_ = v_theorems_364_;
v___y_353_ = v___x_368_;
v___y_354_ = v_blocks_x3f_363_;
v___y_355_ = v_inputs_362_;
v___y_356_ = v___x_371_;
v___y_357_ = v___x_367_;
v___y_358_ = v___y_361_;
goto v___jp_351_;
}
}
else
{
lean_dec(v___y_361_);
v___y_336_ = v_theorems_364_;
v___y_337_ = v_blocks_x3f_363_;
v___y_338_ = v_inputs_362_;
v___y_339_ = v___x_367_;
goto v___jp_335_;
}
}
v___jp_373_:
{
lean_object* v___x_379_; 
v___x_379_ = lean_mk_empty_array_with_capacity(v___y_374_);
v___y_361_ = v___y_374_;
v_inputs_362_ = v_inputs_375_;
v_blocks_x3f_363_ = v_blocks_x3f_376_;
v_theorems_364_ = v_theorems_377_;
v_functions_365_ = v_functions_378_;
v___y_366_ = v___x_379_;
goto v___jp_360_;
}
v___jp_380_:
{
if (lean_obj_tag(v_current_334_) == 0)
{
lean_object* v___x_383_; uint8_t v___x_384_; 
v___x_383_ = lean_array_get_size(v___y_382_);
v___x_384_ = lean_nat_dec_eq(v___x_383_, v___y_381_);
lean_dec(v___y_381_);
if (v___x_384_ == 0)
{
if (lean_obj_tag(v_saved_332_) == 0)
{
lean_dec_ref(v___y_382_);
return v_saved_332_;
}
else
{
lean_object* v_val_385_; lean_object* v___x_387_; uint8_t v_isShared_388_; uint8_t v_isSharedCheck_403_; 
v_val_385_ = lean_ctor_get(v_saved_332_, 0);
v_isSharedCheck_403_ = !lean_is_exclusive(v_saved_332_);
if (v_isSharedCheck_403_ == 0)
{
v___x_387_ = v_saved_332_;
v_isShared_388_ = v_isSharedCheck_403_;
goto v_resetjp_386_;
}
else
{
lean_inc(v_val_385_);
lean_dec(v_saved_332_);
v___x_387_ = lean_box(0);
v_isShared_388_ = v_isSharedCheck_403_;
goto v_resetjp_386_;
}
v_resetjp_386_:
{
lean_object* v_inputs_389_; lean_object* v_blocks_x3f_390_; lean_object* v_theorems_391_; lean_object* v___x_393_; uint8_t v_isShared_394_; uint8_t v_isSharedCheck_401_; 
v_inputs_389_ = lean_ctor_get(v_val_385_, 0);
v_blocks_x3f_390_ = lean_ctor_get(v_val_385_, 1);
v_theorems_391_ = lean_ctor_get(v_val_385_, 2);
v_isSharedCheck_401_ = !lean_is_exclusive(v_val_385_);
if (v_isSharedCheck_401_ == 0)
{
lean_object* v_unused_402_; 
v_unused_402_ = lean_ctor_get(v_val_385_, 3);
lean_dec(v_unused_402_);
v___x_393_ = v_val_385_;
v_isShared_394_ = v_isSharedCheck_401_;
goto v_resetjp_392_;
}
else
{
lean_inc(v_theorems_391_);
lean_inc(v_blocks_x3f_390_);
lean_inc(v_inputs_389_);
lean_dec(v_val_385_);
v___x_393_ = lean_box(0);
v_isShared_394_ = v_isSharedCheck_401_;
goto v_resetjp_392_;
}
v_resetjp_392_:
{
lean_object* v___x_396_; 
if (v_isShared_394_ == 0)
{
lean_ctor_set(v___x_393_, 3, v___y_382_);
v___x_396_ = v___x_393_;
goto v_reusejp_395_;
}
else
{
lean_object* v_reuseFailAlloc_400_; 
v_reuseFailAlloc_400_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_400_, 0, v_inputs_389_);
lean_ctor_set(v_reuseFailAlloc_400_, 1, v_blocks_x3f_390_);
lean_ctor_set(v_reuseFailAlloc_400_, 2, v_theorems_391_);
lean_ctor_set(v_reuseFailAlloc_400_, 3, v___y_382_);
v___x_396_ = v_reuseFailAlloc_400_;
goto v_reusejp_395_;
}
v_reusejp_395_:
{
lean_object* v___x_398_; 
if (v_isShared_388_ == 0)
{
lean_ctor_set(v___x_387_, 0, v___x_396_);
v___x_398_ = v___x_387_;
goto v_reusejp_397_;
}
else
{
lean_object* v_reuseFailAlloc_399_; 
v_reuseFailAlloc_399_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_399_, 0, v___x_396_);
v___x_398_ = v_reuseFailAlloc_399_;
goto v_reusejp_397_;
}
v_reusejp_397_:
{
return v___x_398_;
}
}
}
}
}
}
else
{
lean_dec_ref(v___y_382_);
lean_dec(v_saved_332_);
return v_current_334_;
}
}
else
{
if (lean_obj_tag(v_saved_332_) == 0)
{
lean_object* v_val_404_; lean_object* v_inputs_405_; lean_object* v_blocks_x3f_406_; lean_object* v_theorems_407_; lean_object* v_functions_408_; 
lean_dec_ref(v___y_382_);
v_val_404_ = lean_ctor_get(v_current_334_, 0);
lean_inc(v_val_404_);
lean_dec_ref_known(v_current_334_, 1);
v_inputs_405_ = lean_ctor_get(v_val_404_, 0);
lean_inc_ref(v_inputs_405_);
v_blocks_x3f_406_ = lean_ctor_get(v_val_404_, 1);
lean_inc(v_blocks_x3f_406_);
v_theorems_407_ = lean_ctor_get(v_val_404_, 2);
lean_inc_ref(v_theorems_407_);
v_functions_408_ = lean_ctor_get(v_val_404_, 3);
lean_inc_ref(v_functions_408_);
lean_dec(v_val_404_);
v___y_374_ = v___y_381_;
v_inputs_375_ = v_inputs_405_;
v_blocks_x3f_376_ = v_blocks_x3f_406_;
v_theorems_377_ = v_theorems_407_;
v_functions_378_ = v_functions_408_;
goto v___jp_373_;
}
else
{
lean_object* v_val_409_; lean_object* v_val_410_; lean_object* v_inputs_411_; lean_object* v_inputs_412_; lean_object* v_blocks_x3f_413_; lean_object* v_theorems_414_; lean_object* v_functions_415_; uint8_t v___x_416_; 
v_val_409_ = lean_ctor_get(v_saved_332_, 0);
lean_inc(v_val_409_);
lean_dec_ref_known(v_saved_332_, 1);
v_val_410_ = lean_ctor_get(v_current_334_, 0);
lean_inc(v_val_410_);
lean_dec_ref_known(v_current_334_, 1);
v_inputs_411_ = lean_ctor_get(v_val_409_, 0);
lean_inc_ref(v_inputs_411_);
lean_dec(v_val_409_);
v_inputs_412_ = lean_ctor_get(v_val_410_, 0);
lean_inc_ref(v_inputs_412_);
v_blocks_x3f_413_ = lean_ctor_get(v_val_410_, 1);
lean_inc(v_blocks_x3f_413_);
v_theorems_414_ = lean_ctor_get(v_val_410_, 2);
lean_inc_ref(v_theorems_414_);
v_functions_415_ = lean_ctor_get(v_val_410_, 3);
lean_inc_ref(v_functions_415_);
v___x_416_ = lp_leanfran_x2dcpp_Leanfran_Embed_instBEqLockInputs_beq(v_inputs_411_, v_inputs_412_);
lean_dec_ref(v_inputs_411_);
if (v___x_416_ == 0)
{
lean_dec(v_val_410_);
lean_dec_ref(v___y_382_);
v___y_374_ = v___y_381_;
v_inputs_375_ = v_inputs_412_;
v_blocks_x3f_376_ = v_blocks_x3f_413_;
v_theorems_377_ = v_theorems_414_;
v_functions_378_ = v_functions_415_;
goto v___jp_373_;
}
else
{
lean_object* v___x_417_; lean_object* v___x_418_; uint8_t v___x_419_; 
v___x_417_ = lean_array_get_size(v___y_382_);
v___x_418_ = lean_mk_empty_array_with_capacity(v___y_381_);
v___x_419_ = lean_nat_dec_lt(v___y_381_, v___x_417_);
if (v___x_419_ == 0)
{
lean_dec(v_val_410_);
lean_dec_ref(v___y_382_);
v___y_361_ = v___y_381_;
v_inputs_362_ = v_inputs_412_;
v_blocks_x3f_363_ = v_blocks_x3f_413_;
v_theorems_364_ = v_theorems_414_;
v_functions_365_ = v_functions_415_;
v___y_366_ = v___x_418_;
goto v___jp_360_;
}
else
{
uint8_t v___x_420_; 
v___x_420_ = lean_nat_dec_le(v___x_417_, v___x_417_);
if (v___x_420_ == 0)
{
if (v___x_419_ == 0)
{
lean_dec(v_val_410_);
lean_dec_ref(v___y_382_);
v___y_361_ = v___y_381_;
v_inputs_362_ = v_inputs_412_;
v_blocks_x3f_363_ = v_blocks_x3f_413_;
v_theorems_364_ = v_theorems_414_;
v_functions_365_ = v_functions_415_;
v___y_366_ = v___x_418_;
goto v___jp_360_;
}
else
{
size_t v___x_421_; size_t v___x_422_; lean_object* v___x_423_; 
v___x_421_ = ((size_t)0ULL);
v___x_422_ = lean_usize_of_nat(v___x_417_);
v___x_423_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1(v_val_410_, v___y_382_, v___x_421_, v___x_422_, v___x_418_);
lean_dec_ref(v___y_382_);
lean_dec(v_val_410_);
v___y_361_ = v___y_381_;
v_inputs_362_ = v_inputs_412_;
v_blocks_x3f_363_ = v_blocks_x3f_413_;
v_theorems_364_ = v_theorems_414_;
v_functions_365_ = v_functions_415_;
v___y_366_ = v___x_423_;
goto v___jp_360_;
}
}
else
{
size_t v___x_424_; size_t v___x_425_; lean_object* v___x_426_; 
v___x_424_ = ((size_t)0ULL);
v___x_425_ = lean_usize_of_nat(v___x_417_);
v___x_426_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__1(v_val_410_, v___y_382_, v___x_424_, v___x_425_, v___x_418_);
lean_dec_ref(v___y_382_);
lean_dec(v_val_410_);
v___y_361_ = v___y_381_;
v_inputs_362_ = v_inputs_412_;
v_blocks_x3f_363_ = v_blocks_x3f_413_;
v_theorems_364_ = v_theorems_414_;
v_functions_365_ = v_functions_415_;
v___y_366_ = v___x_426_;
goto v___jp_360_;
}
}
}
}
}
}
v___jp_427_:
{
lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; uint8_t v___x_432_; 
v___x_429_ = lean_unsigned_to_nat(0u);
v___x_430_ = lean_array_get_size(v___y_428_);
v___x_431_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0));
v___x_432_ = lean_nat_dec_lt(v___x_429_, v___x_430_);
if (v___x_432_ == 0)
{
lean_dec_ref(v___y_428_);
v___y_381_ = v___x_429_;
v___y_382_ = v___x_431_;
goto v___jp_380_;
}
else
{
uint8_t v___x_433_; 
v___x_433_ = lean_nat_dec_le(v___x_430_, v___x_430_);
if (v___x_433_ == 0)
{
if (v___x_432_ == 0)
{
lean_dec_ref(v___y_428_);
v___y_381_ = v___x_429_;
v___y_382_ = v___x_431_;
goto v___jp_380_;
}
else
{
size_t v___x_434_; size_t v___x_435_; lean_object* v___x_436_; 
v___x_434_ = ((size_t)0ULL);
v___x_435_ = lean_usize_of_nat(v___x_430_);
v___x_436_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2(v_scan_333_, v___y_428_, v___x_434_, v___x_435_, v___x_431_);
lean_dec_ref(v___y_428_);
v___y_381_ = v___x_429_;
v___y_382_ = v___x_436_;
goto v___jp_380_;
}
}
else
{
size_t v___x_437_; size_t v___x_438_; lean_object* v___x_439_; 
v___x_437_ = ((size_t)0ULL);
v___x_438_ = lean_usize_of_nat(v___x_430_);
v___x_439_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions_spec__2(v_scan_333_, v___y_428_, v___x_437_, v___x_438_, v___x_431_);
lean_dec_ref(v___y_428_);
v___y_381_ = v___x_429_;
v___y_382_ = v___x_439_;
goto v___jp_380_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___boxed(lean_object* v_saved_443_, lean_object* v_scan_444_, lean_object* v_current_445_){
_start:
{
lean_object* v_res_446_; 
v_res_446_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions(v_saved_443_, v_scan_444_, v_current_445_);
lean_dec_ref(v_scan_444_);
return v_res_446_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0(lean_object* v_x2_447_, lean_object* v_as_448_, size_t v_i_449_, size_t v_stop_450_){
_start:
{
uint8_t v___x_451_; 
v___x_451_ = lean_usize_dec_eq(v_i_449_, v_stop_450_);
if (v___x_451_ == 0)
{
lean_object* v___x_452_; lean_object* v_name_453_; lean_object* v_name_454_; uint8_t v___x_455_; 
v___x_452_ = lean_array_uget_borrowed(v_as_448_, v_i_449_);
v_name_453_ = lean_ctor_get(v___x_452_, 0);
v_name_454_ = lean_ctor_get(v_x2_447_, 0);
v___x_455_ = lean_string_dec_eq(v_name_453_, v_name_454_);
if (v___x_455_ == 0)
{
size_t v___x_456_; size_t v___x_457_; 
v___x_456_ = ((size_t)1ULL);
v___x_457_ = lean_usize_add(v_i_449_, v___x_456_);
v_i_449_ = v___x_457_;
goto _start;
}
else
{
return v___x_455_;
}
}
else
{
uint8_t v___x_459_; 
v___x_459_ = 0;
return v___x_459_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0___boxed(lean_object* v_x2_460_, lean_object* v_as_461_, lean_object* v_i_462_, lean_object* v_stop_463_){
_start:
{
size_t v_i_boxed_464_; size_t v_stop_boxed_465_; uint8_t v_res_466_; lean_object* v_r_467_; 
v_i_boxed_464_ = lean_unbox_usize(v_i_462_);
lean_dec(v_i_462_);
v_stop_boxed_465_ = lean_unbox_usize(v_stop_463_);
lean_dec(v_stop_463_);
v_res_466_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0(v_x2_460_, v_as_461_, v_i_boxed_464_, v_stop_boxed_465_);
lean_dec_ref(v_as_461_);
lean_dec_ref(v_x2_460_);
v_r_467_ = lean_box(v_res_466_);
return v_r_467_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5(lean_object* v_scan_468_, lean_object* v_as_469_, size_t v_i_470_, size_t v_stop_471_, lean_object* v_b_472_){
_start:
{
lean_object* v___y_474_; uint8_t v___x_478_; 
v___x_478_ = lean_usize_dec_eq(v_i_470_, v_stop_471_);
if (v___x_478_ == 0)
{
lean_object* v_scope_479_; lean_object* v_blocks_480_; lean_object* v___x_481_; lean_object* v_source_482_; uint8_t v___x_483_; 
v_scope_479_ = lean_ctor_get(v_scan_468_, 0);
v_blocks_480_ = lean_ctor_get(v_scan_468_, 3);
v___x_481_ = lean_array_uget_borrowed(v_as_469_, v_i_470_);
v_source_482_ = lean_ctor_get(v___x_481_, 1);
v___x_483_ = lp_leanfran_x2dcpp_Leanfran_Embed_inScope(v_scope_479_, v_source_482_);
if (v___x_483_ == 0)
{
lean_object* v___x_484_; lean_object* v___x_485_; uint8_t v___x_486_; 
v___x_484_ = lean_unsigned_to_nat(0u);
v___x_485_ = lean_array_get_size(v_blocks_480_);
v___x_486_ = lean_nat_dec_lt(v___x_484_, v___x_485_);
if (v___x_486_ == 0)
{
lean_object* v___x_487_; 
lean_inc(v___x_481_);
v___x_487_ = lean_array_push(v_b_472_, v___x_481_);
v___y_474_ = v___x_487_;
goto v___jp_473_;
}
else
{
if (v___x_486_ == 0)
{
lean_object* v___x_488_; 
lean_inc(v___x_481_);
v___x_488_ = lean_array_push(v_b_472_, v___x_481_);
v___y_474_ = v___x_488_;
goto v___jp_473_;
}
else
{
size_t v___x_489_; size_t v___x_490_; uint8_t v___x_491_; 
v___x_489_ = ((size_t)0ULL);
v___x_490_ = lean_usize_of_nat(v___x_485_);
v___x_491_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__0(v___x_481_, v_blocks_480_, v___x_489_, v___x_490_);
if (v___x_491_ == 0)
{
lean_object* v___x_492_; 
lean_inc(v___x_481_);
v___x_492_ = lean_array_push(v_b_472_, v___x_481_);
v___y_474_ = v___x_492_;
goto v___jp_473_;
}
else
{
v___y_474_ = v_b_472_;
goto v___jp_473_;
}
}
}
}
else
{
v___y_474_ = v_b_472_;
goto v___jp_473_;
}
}
else
{
return v_b_472_;
}
v___jp_473_:
{
size_t v___x_475_; size_t v___x_476_; 
v___x_475_ = ((size_t)1ULL);
v___x_476_ = lean_usize_add(v_i_470_, v___x_475_);
v_i_470_ = v___x_476_;
v_b_472_ = v___y_474_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5___boxed(lean_object* v_scan_493_, lean_object* v_as_494_, lean_object* v_i_495_, lean_object* v_stop_496_, lean_object* v_b_497_){
_start:
{
size_t v_i_boxed_498_; size_t v_stop_boxed_499_; lean_object* v_res_500_; 
v_i_boxed_498_ = lean_unbox_usize(v_i_495_);
lean_dec(v_i_495_);
v_stop_boxed_499_ = lean_unbox_usize(v_stop_496_);
lean_dec(v_stop_496_);
v_res_500_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5(v_scan_493_, v_as_494_, v_i_boxed_498_, v_stop_boxed_499_, v_b_497_);
lean_dec_ref(v_as_494_);
lean_dec_ref(v_scan_493_);
return v_res_500_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg(lean_object* v_hi_501_, lean_object* v_pivot_502_, lean_object* v_as_503_, lean_object* v_i_504_, lean_object* v_k_505_){
_start:
{
uint8_t v___x_506_; 
v___x_506_ = lean_nat_dec_lt(v_k_505_, v_hi_501_);
if (v___x_506_ == 0)
{
lean_object* v___x_507_; lean_object* v___x_508_; 
lean_dec(v_k_505_);
v___x_507_ = lean_array_fswap(v_as_503_, v_i_504_, v_hi_501_);
v___x_508_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_508_, 0, v_i_504_);
lean_ctor_set(v___x_508_, 1, v___x_507_);
return v___x_508_;
}
else
{
lean_object* v___x_509_; lean_object* v_name_510_; lean_object* v_name_511_; uint8_t v___x_512_; 
v___x_509_ = lean_array_fget_borrowed(v_as_503_, v_k_505_);
v_name_510_ = lean_ctor_get(v___x_509_, 0);
v_name_511_ = lean_ctor_get(v_pivot_502_, 0);
v___x_512_ = lean_string_dec_lt(v_name_510_, v_name_511_);
if (v___x_512_ == 0)
{
lean_object* v___x_513_; lean_object* v___x_514_; 
v___x_513_ = lean_unsigned_to_nat(1u);
v___x_514_ = lean_nat_add(v_k_505_, v___x_513_);
lean_dec(v_k_505_);
v_k_505_ = v___x_514_;
goto _start;
}
else
{
lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; 
v___x_516_ = lean_array_fswap(v_as_503_, v_i_504_, v_k_505_);
v___x_517_ = lean_unsigned_to_nat(1u);
v___x_518_ = lean_nat_add(v_i_504_, v___x_517_);
lean_dec(v_i_504_);
v___x_519_ = lean_nat_add(v_k_505_, v___x_517_);
lean_dec(v_k_505_);
v_as_503_ = v___x_516_;
v_i_504_ = v___x_518_;
v_k_505_ = v___x_519_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg___boxed(lean_object* v_hi_521_, lean_object* v_pivot_522_, lean_object* v_as_523_, lean_object* v_i_524_, lean_object* v_k_525_){
_start:
{
lean_object* v_res_526_; 
v_res_526_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg(v_hi_521_, v_pivot_522_, v_as_523_, v_i_524_, v_k_525_);
lean_dec_ref(v_pivot_522_);
lean_dec(v_hi_521_);
return v_res_526_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(lean_object* v_x1_527_, lean_object* v_x2_528_){
_start:
{
lean_object* v_name_529_; lean_object* v_name_530_; uint8_t v___x_531_; 
v_name_529_ = lean_ctor_get(v_x1_527_, 0);
v_name_530_ = lean_ctor_get(v_x2_528_, 0);
v___x_531_ = lean_string_dec_lt(v_name_529_, v_name_530_);
return v___x_531_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0___boxed(lean_object* v_x1_532_, lean_object* v_x2_533_){
_start:
{
uint8_t v_res_534_; lean_object* v_r_535_; 
v_res_534_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(v_x1_532_, v_x2_533_);
lean_dec_ref(v_x2_533_);
lean_dec_ref(v_x1_532_);
v_r_535_ = lean_box(v_res_534_);
return v_r_535_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(lean_object* v_n_536_, lean_object* v_as_537_, lean_object* v_lo_538_, lean_object* v_hi_539_){
_start:
{
lean_object* v___y_541_; uint8_t v___x_551_; 
v___x_551_ = lean_nat_dec_lt(v_lo_538_, v_hi_539_);
if (v___x_551_ == 0)
{
lean_dec(v_lo_538_);
return v_as_537_;
}
else
{
lean_object* v___x_552_; lean_object* v___x_553_; lean_object* v_mid_554_; lean_object* v___y_556_; lean_object* v___y_562_; lean_object* v___x_567_; lean_object* v___x_568_; uint8_t v___x_569_; 
v___x_552_ = lean_nat_add(v_lo_538_, v_hi_539_);
v___x_553_ = lean_unsigned_to_nat(1u);
v_mid_554_ = lean_nat_shiftr(v___x_552_, v___x_553_);
lean_dec(v___x_552_);
v___x_567_ = lean_array_fget_borrowed(v_as_537_, v_mid_554_);
v___x_568_ = lean_array_fget_borrowed(v_as_537_, v_lo_538_);
v___x_569_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(v___x_567_, v___x_568_);
if (v___x_569_ == 0)
{
v___y_562_ = v_as_537_;
goto v___jp_561_;
}
else
{
lean_object* v___x_570_; 
v___x_570_ = lean_array_fswap(v_as_537_, v_lo_538_, v_mid_554_);
v___y_562_ = v___x_570_;
goto v___jp_561_;
}
v___jp_555_:
{
lean_object* v___x_557_; lean_object* v___x_558_; uint8_t v___x_559_; 
v___x_557_ = lean_array_fget_borrowed(v___y_556_, v_mid_554_);
v___x_558_ = lean_array_fget_borrowed(v___y_556_, v_hi_539_);
v___x_559_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(v___x_557_, v___x_558_);
if (v___x_559_ == 0)
{
lean_dec(v_mid_554_);
v___y_541_ = v___y_556_;
goto v___jp_540_;
}
else
{
lean_object* v___x_560_; 
v___x_560_ = lean_array_fswap(v___y_556_, v_mid_554_, v_hi_539_);
lean_dec(v_mid_554_);
v___y_541_ = v___x_560_;
goto v___jp_540_;
}
}
v___jp_561_:
{
lean_object* v___x_563_; lean_object* v___x_564_; uint8_t v___x_565_; 
v___x_563_ = lean_array_fget_borrowed(v___y_562_, v_hi_539_);
v___x_564_ = lean_array_fget_borrowed(v___y_562_, v_lo_538_);
v___x_565_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___lam__0(v___x_563_, v___x_564_);
if (v___x_565_ == 0)
{
v___y_556_ = v___y_562_;
goto v___jp_555_;
}
else
{
lean_object* v___x_566_; 
v___x_566_ = lean_array_fswap(v___y_562_, v_lo_538_, v_hi_539_);
v___y_556_ = v___x_566_;
goto v___jp_555_;
}
}
}
v___jp_540_:
{
lean_object* v_pivot_542_; lean_object* v___x_543_; lean_object* v_fst_544_; lean_object* v_snd_545_; uint8_t v___x_546_; 
v_pivot_542_ = lean_array_fget(v___y_541_, v_hi_539_);
lean_inc_n(v_lo_538_, 2);
v___x_543_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg(v_hi_539_, v_pivot_542_, v___y_541_, v_lo_538_, v_lo_538_);
lean_dec(v_pivot_542_);
v_fst_544_ = lean_ctor_get(v___x_543_, 0);
lean_inc(v_fst_544_);
v_snd_545_ = lean_ctor_get(v___x_543_, 1);
lean_inc(v_snd_545_);
lean_dec_ref(v___x_543_);
v___x_546_ = lean_nat_dec_le(v_hi_539_, v_fst_544_);
if (v___x_546_ == 0)
{
lean_object* v___x_547_; lean_object* v___x_548_; lean_object* v___x_549_; 
v___x_547_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(v_n_536_, v_snd_545_, v_lo_538_, v_fst_544_);
v___x_548_ = lean_unsigned_to_nat(1u);
v___x_549_ = lean_nat_add(v_fst_544_, v___x_548_);
lean_dec(v_fst_544_);
v_as_537_ = v___x_547_;
v_lo_538_ = v___x_549_;
goto _start;
}
else
{
lean_dec(v_fst_544_);
lean_dec(v_lo_538_);
return v_snd_545_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg___boxed(lean_object* v_n_571_, lean_object* v_as_572_, lean_object* v_lo_573_, lean_object* v_hi_574_){
_start:
{
lean_object* v_res_575_; 
v_res_575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(v_n_571_, v_as_572_, v_lo_573_, v_hi_574_);
lean_dec(v_hi_574_);
lean_dec(v_n_571_);
return v_res_575_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1(lean_object* v_x2_576_, lean_object* v_as_577_, size_t v_i_578_, size_t v_stop_579_){
_start:
{
uint8_t v___x_580_; 
v___x_580_ = lean_usize_dec_eq(v_i_578_, v_stop_579_);
if (v___x_580_ == 0)
{
lean_object* v___x_581_; lean_object* v_name_582_; lean_object* v_block_583_; uint8_t v___x_584_; 
v___x_581_ = lean_array_uget_borrowed(v_as_577_, v_i_578_);
v_name_582_ = lean_ctor_get(v___x_581_, 0);
v_block_583_ = lean_ctor_get(v_x2_576_, 0);
v___x_584_ = lean_string_dec_eq(v_name_582_, v_block_583_);
if (v___x_584_ == 0)
{
size_t v___x_585_; size_t v___x_586_; 
v___x_585_ = ((size_t)1ULL);
v___x_586_ = lean_usize_add(v_i_578_, v___x_585_);
v_i_578_ = v___x_586_;
goto _start;
}
else
{
return v___x_584_;
}
}
else
{
uint8_t v___x_588_; 
v___x_588_ = 0;
return v___x_588_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1___boxed(lean_object* v_x2_589_, lean_object* v_as_590_, lean_object* v_i_591_, lean_object* v_stop_592_){
_start:
{
size_t v_i_boxed_593_; size_t v_stop_boxed_594_; uint8_t v_res_595_; lean_object* v_r_596_; 
v_i_boxed_593_ = lean_unbox_usize(v_i_591_);
lean_dec(v_i_591_);
v_stop_boxed_594_ = lean_unbox_usize(v_stop_592_);
lean_dec(v_stop_592_);
v_res_595_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1(v_x2_589_, v_as_590_, v_i_boxed_593_, v_stop_boxed_594_);
lean_dec_ref(v_as_590_);
lean_dec_ref(v_x2_589_);
v_r_596_ = lean_box(v_res_595_);
return v_r_596_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3(lean_object* v___y_597_, lean_object* v_as_598_, size_t v_i_599_, size_t v_stop_600_, lean_object* v_b_601_){
_start:
{
lean_object* v___y_603_; uint8_t v___x_607_; 
v___x_607_ = lean_usize_dec_eq(v_i_599_, v_stop_600_);
if (v___x_607_ == 0)
{
lean_object* v___x_608_; lean_object* v___x_609_; uint8_t v___x_610_; 
v___x_608_ = lean_unsigned_to_nat(0u);
v___x_609_ = lean_array_get_size(v___y_597_);
v___x_610_ = lean_nat_dec_lt(v___x_608_, v___x_609_);
if (v___x_610_ == 0)
{
v___y_603_ = v_b_601_;
goto v___jp_602_;
}
else
{
if (v___x_610_ == 0)
{
v___y_603_ = v_b_601_;
goto v___jp_602_;
}
else
{
lean_object* v___x_611_; size_t v___x_612_; size_t v___x_613_; uint8_t v___x_614_; 
v___x_611_ = lean_array_uget_borrowed(v_as_598_, v_i_599_);
v___x_612_ = ((size_t)0ULL);
v___x_613_ = lean_usize_of_nat(v___x_609_);
v___x_614_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_merge_spec__1(v___x_611_, v___y_597_, v___x_612_, v___x_613_);
if (v___x_614_ == 0)
{
v___y_603_ = v_b_601_;
goto v___jp_602_;
}
else
{
lean_object* v___x_615_; 
lean_inc(v___x_611_);
v___x_615_ = lean_array_push(v_b_601_, v___x_611_);
v___y_603_ = v___x_615_;
goto v___jp_602_;
}
}
}
}
else
{
return v_b_601_;
}
v___jp_602_:
{
size_t v___x_604_; size_t v___x_605_; 
v___x_604_ = ((size_t)1ULL);
v___x_605_ = lean_usize_add(v_i_599_, v___x_604_);
v_i_599_ = v___x_605_;
v_b_601_ = v___y_603_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3___boxed(lean_object* v___y_616_, lean_object* v_as_617_, lean_object* v_i_618_, lean_object* v_stop_619_, lean_object* v_b_620_){
_start:
{
size_t v_i_boxed_621_; size_t v_stop_boxed_622_; lean_object* v_res_623_; 
v_i_boxed_621_ = lean_unbox_usize(v_i_618_);
lean_dec(v_i_618_);
v_stop_boxed_622_ = lean_unbox_usize(v_stop_619_);
lean_dec(v_stop_619_);
v_res_623_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3(v___y_616_, v_as_617_, v_i_boxed_621_, v_stop_boxed_622_, v_b_620_);
lean_dec_ref(v_as_617_);
lean_dec_ref(v___y_616_);
return v_res_623_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg(lean_object* v_hi_624_, lean_object* v_pivot_625_, lean_object* v_as_626_, lean_object* v_i_627_, lean_object* v_k_628_){
_start:
{
uint8_t v___x_629_; 
v___x_629_ = lean_nat_dec_lt(v_k_628_, v_hi_624_);
if (v___x_629_ == 0)
{
lean_object* v___x_630_; lean_object* v___x_631_; 
lean_dec(v_k_628_);
v___x_630_ = lean_array_fswap(v_as_626_, v_i_627_, v_hi_624_);
v___x_631_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_631_, 0, v_i_627_);
lean_ctor_set(v___x_631_, 1, v___x_630_);
return v___x_631_;
}
else
{
lean_object* v___x_632_; uint8_t v___x_633_; 
v___x_632_ = lean_array_fget_borrowed(v_as_626_, v_k_628_);
v___x_633_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockTheorem_before(v___x_632_, v_pivot_625_);
if (v___x_633_ == 0)
{
lean_object* v___x_634_; lean_object* v___x_635_; 
v___x_634_ = lean_unsigned_to_nat(1u);
v___x_635_ = lean_nat_add(v_k_628_, v___x_634_);
lean_dec(v_k_628_);
v_k_628_ = v___x_635_;
goto _start;
}
else
{
lean_object* v___x_637_; lean_object* v___x_638_; lean_object* v___x_639_; lean_object* v___x_640_; 
v___x_637_ = lean_array_fswap(v_as_626_, v_i_627_, v_k_628_);
v___x_638_ = lean_unsigned_to_nat(1u);
v___x_639_ = lean_nat_add(v_i_627_, v___x_638_);
lean_dec(v_i_627_);
v___x_640_ = lean_nat_add(v_k_628_, v___x_638_);
lean_dec(v_k_628_);
v_as_626_ = v___x_637_;
v_i_627_ = v___x_639_;
v_k_628_ = v___x_640_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg___boxed(lean_object* v_hi_642_, lean_object* v_pivot_643_, lean_object* v_as_644_, lean_object* v_i_645_, lean_object* v_k_646_){
_start:
{
lean_object* v_res_647_; 
v_res_647_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg(v_hi_642_, v_pivot_643_, v_as_644_, v_i_645_, v_k_646_);
lean_dec_ref(v_pivot_643_);
lean_dec(v_hi_642_);
return v_res_647_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(lean_object* v_n_648_, lean_object* v_as_649_, lean_object* v_lo_650_, lean_object* v_hi_651_){
_start:
{
lean_object* v___y_653_; uint8_t v___x_663_; 
v___x_663_ = lean_nat_dec_lt(v_lo_650_, v_hi_651_);
if (v___x_663_ == 0)
{
lean_dec(v_lo_650_);
return v_as_649_;
}
else
{
lean_object* v___x_664_; lean_object* v___x_665_; lean_object* v_mid_666_; lean_object* v___y_668_; lean_object* v___y_674_; lean_object* v___x_679_; lean_object* v___x_680_; uint8_t v___x_681_; 
v___x_664_ = lean_nat_add(v_lo_650_, v_hi_651_);
v___x_665_ = lean_unsigned_to_nat(1u);
v_mid_666_ = lean_nat_shiftr(v___x_664_, v___x_665_);
lean_dec(v___x_664_);
v___x_679_ = lean_array_fget_borrowed(v_as_649_, v_mid_666_);
v___x_680_ = lean_array_fget_borrowed(v_as_649_, v_lo_650_);
v___x_681_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockTheorem_before(v___x_679_, v___x_680_);
if (v___x_681_ == 0)
{
v___y_674_ = v_as_649_;
goto v___jp_673_;
}
else
{
lean_object* v___x_682_; 
v___x_682_ = lean_array_fswap(v_as_649_, v_lo_650_, v_mid_666_);
v___y_674_ = v___x_682_;
goto v___jp_673_;
}
v___jp_667_:
{
lean_object* v___x_669_; lean_object* v___x_670_; uint8_t v___x_671_; 
v___x_669_ = lean_array_fget_borrowed(v___y_668_, v_mid_666_);
v___x_670_ = lean_array_fget_borrowed(v___y_668_, v_hi_651_);
v___x_671_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockTheorem_before(v___x_669_, v___x_670_);
if (v___x_671_ == 0)
{
lean_dec(v_mid_666_);
v___y_653_ = v___y_668_;
goto v___jp_652_;
}
else
{
lean_object* v___x_672_; 
v___x_672_ = lean_array_fswap(v___y_668_, v_mid_666_, v_hi_651_);
lean_dec(v_mid_666_);
v___y_653_ = v___x_672_;
goto v___jp_652_;
}
}
v___jp_673_:
{
lean_object* v___x_675_; lean_object* v___x_676_; uint8_t v___x_677_; 
v___x_675_ = lean_array_fget_borrowed(v___y_674_, v_hi_651_);
v___x_676_ = lean_array_fget_borrowed(v___y_674_, v_lo_650_);
v___x_677_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockTheorem_before(v___x_675_, v___x_676_);
if (v___x_677_ == 0)
{
v___y_668_ = v___y_674_;
goto v___jp_667_;
}
else
{
lean_object* v___x_678_; 
v___x_678_ = lean_array_fswap(v___y_674_, v_lo_650_, v_hi_651_);
v___y_668_ = v___x_678_;
goto v___jp_667_;
}
}
}
v___jp_652_:
{
lean_object* v_pivot_654_; lean_object* v___x_655_; lean_object* v_fst_656_; lean_object* v_snd_657_; uint8_t v___x_658_; 
v_pivot_654_ = lean_array_fget(v___y_653_, v_hi_651_);
lean_inc_n(v_lo_650_, 2);
v___x_655_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg(v_hi_651_, v_pivot_654_, v___y_653_, v_lo_650_, v_lo_650_);
lean_dec(v_pivot_654_);
v_fst_656_ = lean_ctor_get(v___x_655_, 0);
lean_inc(v_fst_656_);
v_snd_657_ = lean_ctor_get(v___x_655_, 1);
lean_inc(v_snd_657_);
lean_dec_ref(v___x_655_);
v___x_658_ = lean_nat_dec_le(v_hi_651_, v_fst_656_);
if (v___x_658_ == 0)
{
lean_object* v___x_659_; lean_object* v___x_660_; lean_object* v___x_661_; 
v___x_659_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(v_n_648_, v_snd_657_, v_lo_650_, v_fst_656_);
v___x_660_ = lean_unsigned_to_nat(1u);
v___x_661_ = lean_nat_add(v_fst_656_, v___x_660_);
lean_dec(v_fst_656_);
v_as_649_ = v___x_659_;
v_lo_650_ = v___x_661_;
goto _start;
}
else
{
lean_dec(v_fst_656_);
lean_dec(v_lo_650_);
return v_snd_657_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg___boxed(lean_object* v_n_683_, lean_object* v_as_684_, lean_object* v_lo_685_, lean_object* v_hi_686_){
_start:
{
lean_object* v_res_687_; 
v_res_687_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(v_n_683_, v_as_684_, v_lo_685_, v_hi_686_);
lean_dec(v_hi_686_);
lean_dec(v_n_683_);
return v_res_687_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge(lean_object* v_saved_690_, lean_object* v_scan_691_, lean_object* v_current_692_, lean_object* v_inputs_693_, lean_object* v_blocks_694_, lean_object* v_theorems_695_){
_start:
{
lean_object* v___y_697_; lean_object* v___y_698_; lean_object* v___y_699_; lean_object* v___y_700_; lean_object* v___y_704_; lean_object* v___y_705_; lean_object* v___y_706_; lean_object* v___y_707_; lean_object* v___y_708_; lean_object* v___y_709_; lean_object* v___y_710_; lean_object* v___y_713_; lean_object* v___y_714_; lean_object* v___y_715_; lean_object* v___y_716_; lean_object* v___y_717_; lean_object* v___y_718_; lean_object* v___y_719_; lean_object* v___y_722_; lean_object* v___y_723_; lean_object* v___y_724_; lean_object* v___y_725_; lean_object* v_inputs_726_; lean_object* v_functions_727_; lean_object* v_functions_734_; lean_object* v___y_736_; lean_object* v___y_737_; lean_object* v___y_738_; lean_object* v___y_739_; lean_object* v___y_745_; lean_object* v___y_746_; lean_object* v___y_747_; lean_object* v___y_748_; lean_object* v___y_749_; lean_object* v___y_761_; lean_object* v___y_762_; lean_object* v___y_763_; lean_object* v___y_764_; lean_object* v___y_769_; lean_object* v___y_770_; lean_object* v___y_771_; lean_object* v___y_772_; lean_object* v___y_776_; lean_object* v___y_777_; lean_object* v___y_778_; lean_object* v___y_779_; lean_object* v___y_780_; lean_object* v___y_781_; lean_object* v___y_782_; lean_object* v___y_785_; lean_object* v___y_786_; lean_object* v___y_787_; lean_object* v___y_788_; lean_object* v___y_789_; lean_object* v___y_790_; lean_object* v___y_791_; lean_object* v___y_794_; lean_object* v___y_795_; lean_object* v___y_803_; 
lean_inc(v_saved_690_);
v_functions_734_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions(v_saved_690_, v_scan_691_, v_current_692_);
if (lean_obj_tag(v_saved_690_) == 0)
{
goto v___jp_815_;
}
else
{
lean_object* v_val_817_; lean_object* v_blocks_x3f_818_; 
v_val_817_ = lean_ctor_get(v_saved_690_, 0);
v_blocks_x3f_818_ = lean_ctor_get(v_val_817_, 1);
if (lean_obj_tag(v_blocks_x3f_818_) == 0)
{
goto v___jp_815_;
}
else
{
lean_object* v_val_819_; 
v_val_819_ = lean_ctor_get(v_blocks_x3f_818_, 0);
lean_inc(v_val_819_);
v___y_803_ = v_val_819_;
goto v___jp_802_;
}
}
v___jp_696_:
{
lean_object* v___x_701_; lean_object* v___x_702_; 
v___x_701_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_701_, 0, v___y_698_);
lean_ctor_set(v___x_701_, 1, v___y_699_);
lean_ctor_set(v___x_701_, 2, v___y_700_);
lean_ctor_set(v___x_701_, 3, v___y_697_);
v___x_702_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_702_, 0, v___x_701_);
return v___x_702_;
}
v___jp_703_:
{
lean_object* v___x_711_; 
v___x_711_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(v___y_709_, v___y_708_, v___y_706_, v___y_710_);
lean_dec(v___y_710_);
lean_dec(v___y_709_);
v___y_697_ = v___y_704_;
v___y_698_ = v___y_705_;
v___y_699_ = v___y_707_;
v___y_700_ = v___x_711_;
goto v___jp_696_;
}
v___jp_712_:
{
uint8_t v___x_720_; 
v___x_720_ = lean_nat_dec_le(v___y_719_, v___y_714_);
if (v___x_720_ == 0)
{
lean_dec(v___y_714_);
lean_inc(v___y_719_);
v___y_704_ = v___y_713_;
v___y_705_ = v___y_715_;
v___y_706_ = v___y_719_;
v___y_707_ = v___y_717_;
v___y_708_ = v___y_716_;
v___y_709_ = v___y_718_;
v___y_710_ = v___y_719_;
goto v___jp_703_;
}
else
{
v___y_704_ = v___y_713_;
v___y_705_ = v___y_715_;
v___y_706_ = v___y_719_;
v___y_707_ = v___y_717_;
v___y_708_ = v___y_716_;
v___y_709_ = v___y_718_;
v___y_710_ = v___y_714_;
goto v___jp_703_;
}
}
v___jp_721_:
{
lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; uint8_t v___x_731_; 
v___x_728_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_728_, 0, v___y_722_);
v___x_729_ = l_Array_append___redArg(v___y_723_, v_theorems_695_);
v___x_730_ = lean_array_get_size(v___x_729_);
v___x_731_ = lean_nat_dec_eq(v___x_730_, v___y_725_);
if (v___x_731_ == 0)
{
lean_object* v___x_732_; uint8_t v___x_733_; 
v___x_732_ = lean_nat_sub(v___x_730_, v___y_724_);
v___x_733_ = lean_nat_dec_le(v___y_725_, v___x_732_);
if (v___x_733_ == 0)
{
lean_dec(v___y_725_);
lean_inc(v___x_732_);
v___y_713_ = v_functions_727_;
v___y_714_ = v___x_732_;
v___y_715_ = v_inputs_726_;
v___y_716_ = v___x_729_;
v___y_717_ = v___x_728_;
v___y_718_ = v___x_730_;
v___y_719_ = v___x_732_;
goto v___jp_712_;
}
else
{
v___y_713_ = v_functions_727_;
v___y_714_ = v___x_732_;
v___y_715_ = v_inputs_726_;
v___y_716_ = v___x_729_;
v___y_717_ = v___x_728_;
v___y_718_ = v___x_730_;
v___y_719_ = v___y_725_;
goto v___jp_712_;
}
}
else
{
lean_dec(v___y_725_);
v___y_697_ = v_functions_727_;
v___y_698_ = v_inputs_726_;
v___y_699_ = v___x_728_;
v___y_700_ = v___x_729_;
goto v___jp_696_;
}
}
v___jp_735_:
{
if (lean_obj_tag(v_functions_734_) == 0)
{
lean_object* v___x_740_; 
v___x_740_ = lean_mk_empty_array_with_capacity(v___y_738_);
v___y_722_ = v___y_736_;
v___y_723_ = v___y_739_;
v___y_724_ = v___y_737_;
v___y_725_ = v___y_738_;
v_inputs_726_ = v_inputs_693_;
v_functions_727_ = v___x_740_;
goto v___jp_721_;
}
else
{
lean_object* v_val_741_; lean_object* v_inputs_742_; lean_object* v_functions_743_; 
lean_dec_ref(v_inputs_693_);
v_val_741_ = lean_ctor_get(v_functions_734_, 0);
lean_inc(v_val_741_);
lean_dec_ref_known(v_functions_734_, 1);
v_inputs_742_ = lean_ctor_get(v_val_741_, 0);
lean_inc_ref(v_inputs_742_);
v_functions_743_ = lean_ctor_get(v_val_741_, 3);
lean_inc_ref(v_functions_743_);
lean_dec(v_val_741_);
v___y_722_ = v___y_736_;
v___y_723_ = v___y_739_;
v___y_724_ = v___y_737_;
v___y_725_ = v___y_738_;
v_inputs_726_ = v_inputs_742_;
v_functions_727_ = v_functions_743_;
goto v___jp_721_;
}
}
v___jp_744_:
{
lean_object* v___x_750_; lean_object* v___x_751_; uint8_t v___x_752_; 
v___x_750_ = lean_array_get_size(v___y_749_);
v___x_751_ = lean_mk_empty_array_with_capacity(v___y_748_);
v___x_752_ = lean_nat_dec_lt(v___y_748_, v___x_750_);
if (v___x_752_ == 0)
{
lean_dec_ref(v___y_749_);
lean_dec_ref(v___y_746_);
v___y_736_ = v___y_745_;
v___y_737_ = v___y_747_;
v___y_738_ = v___y_748_;
v___y_739_ = v___x_751_;
goto v___jp_735_;
}
else
{
uint8_t v___x_753_; 
v___x_753_ = lean_nat_dec_le(v___x_750_, v___x_750_);
if (v___x_753_ == 0)
{
if (v___x_752_ == 0)
{
lean_dec_ref(v___y_749_);
lean_dec_ref(v___y_746_);
v___y_736_ = v___y_745_;
v___y_737_ = v___y_747_;
v___y_738_ = v___y_748_;
v___y_739_ = v___x_751_;
goto v___jp_735_;
}
else
{
size_t v___x_754_; size_t v___x_755_; lean_object* v___x_756_; 
v___x_754_ = ((size_t)0ULL);
v___x_755_ = lean_usize_of_nat(v___x_750_);
v___x_756_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3(v___y_746_, v___y_749_, v___x_754_, v___x_755_, v___x_751_);
lean_dec_ref(v___y_749_);
lean_dec_ref(v___y_746_);
v___y_736_ = v___y_745_;
v___y_737_ = v___y_747_;
v___y_738_ = v___y_748_;
v___y_739_ = v___x_756_;
goto v___jp_735_;
}
}
else
{
size_t v___x_757_; size_t v___x_758_; lean_object* v___x_759_; 
v___x_757_ = ((size_t)0ULL);
v___x_758_ = lean_usize_of_nat(v___x_750_);
v___x_759_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__3(v___y_746_, v___y_749_, v___x_757_, v___x_758_, v___x_751_);
lean_dec_ref(v___y_749_);
lean_dec_ref(v___y_746_);
v___y_736_ = v___y_745_;
v___y_737_ = v___y_747_;
v___y_738_ = v___y_748_;
v___y_739_ = v___x_759_;
goto v___jp_735_;
}
}
}
v___jp_760_:
{
if (lean_obj_tag(v_saved_690_) == 0)
{
lean_object* v___x_765_; 
v___x_765_ = lean_mk_empty_array_with_capacity(v___y_764_);
v___y_745_ = v___y_761_;
v___y_746_ = v___y_762_;
v___y_747_ = v___y_763_;
v___y_748_ = v___y_764_;
v___y_749_ = v___x_765_;
goto v___jp_744_;
}
else
{
lean_object* v_val_766_; lean_object* v_theorems_767_; 
v_val_766_ = lean_ctor_get(v_saved_690_, 0);
lean_inc(v_val_766_);
lean_dec_ref_known(v_saved_690_, 1);
v_theorems_767_ = lean_ctor_get(v_val_766_, 2);
lean_inc_ref(v_theorems_767_);
lean_dec(v_val_766_);
v___y_745_ = v___y_761_;
v___y_746_ = v___y_762_;
v___y_747_ = v___y_763_;
v___y_748_ = v___y_764_;
v___y_749_ = v_theorems_767_;
goto v___jp_744_;
}
}
v___jp_768_:
{
if (lean_obj_tag(v_functions_734_) == 0)
{
lean_object* v___x_773_; uint8_t v___x_774_; 
v___x_773_ = lean_array_get_size(v___y_772_);
v___x_774_ = lean_nat_dec_eq(v___x_773_, v___y_771_);
if (v___x_774_ == 0)
{
v___y_761_ = v___y_772_;
v___y_762_ = v___y_769_;
v___y_763_ = v___y_770_;
v___y_764_ = v___y_771_;
goto v___jp_760_;
}
else
{
lean_dec_ref(v___y_772_);
lean_dec(v___y_771_);
lean_dec_ref(v___y_769_);
lean_dec_ref(v_inputs_693_);
lean_dec(v_saved_690_);
return v_functions_734_;
}
}
else
{
v___y_761_ = v___y_772_;
v___y_762_ = v___y_769_;
v___y_763_ = v___y_770_;
v___y_764_ = v___y_771_;
goto v___jp_760_;
}
}
v___jp_775_:
{
lean_object* v___x_783_; 
v___x_783_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(v___y_779_, v___y_776_, v___y_781_, v___y_782_);
lean_dec(v___y_782_);
lean_dec(v___y_779_);
v___y_769_ = v___y_777_;
v___y_770_ = v___y_778_;
v___y_771_ = v___y_780_;
v___y_772_ = v___x_783_;
goto v___jp_768_;
}
v___jp_784_:
{
uint8_t v___x_792_; 
v___x_792_ = lean_nat_dec_le(v___y_791_, v___y_790_);
if (v___x_792_ == 0)
{
lean_dec(v___y_790_);
lean_inc(v___y_791_);
v___y_776_ = v___y_785_;
v___y_777_ = v___y_786_;
v___y_778_ = v___y_787_;
v___y_779_ = v___y_788_;
v___y_780_ = v___y_789_;
v___y_781_ = v___y_791_;
v___y_782_ = v___y_791_;
goto v___jp_775_;
}
else
{
v___y_776_ = v___y_785_;
v___y_777_ = v___y_786_;
v___y_778_ = v___y_787_;
v___y_779_ = v___y_788_;
v___y_780_ = v___y_789_;
v___y_781_ = v___y_791_;
v___y_782_ = v___y_790_;
goto v___jp_775_;
}
}
v___jp_793_:
{
lean_object* v___x_796_; lean_object* v___x_797_; lean_object* v___x_798_; uint8_t v___x_799_; 
lean_inc_ref(v___y_795_);
v___x_796_ = l_Array_append___redArg(v___y_795_, v_blocks_694_);
v___x_797_ = lean_unsigned_to_nat(1u);
v___x_798_ = lean_array_get_size(v___x_796_);
v___x_799_ = lean_nat_dec_eq(v___x_798_, v___y_794_);
if (v___x_799_ == 0)
{
lean_object* v___x_800_; uint8_t v___x_801_; 
v___x_800_ = lean_nat_sub(v___x_798_, v___x_797_);
v___x_801_ = lean_nat_dec_le(v___y_794_, v___x_800_);
if (v___x_801_ == 0)
{
lean_inc(v___x_800_);
v___y_785_ = v___x_796_;
v___y_786_ = v___y_795_;
v___y_787_ = v___x_797_;
v___y_788_ = v___x_798_;
v___y_789_ = v___y_794_;
v___y_790_ = v___x_800_;
v___y_791_ = v___x_800_;
goto v___jp_784_;
}
else
{
lean_inc(v___y_794_);
v___y_785_ = v___x_796_;
v___y_786_ = v___y_795_;
v___y_787_ = v___x_797_;
v___y_788_ = v___x_798_;
v___y_789_ = v___y_794_;
v___y_790_ = v___x_800_;
v___y_791_ = v___y_794_;
goto v___jp_784_;
}
}
else
{
v___y_769_ = v___y_795_;
v___y_770_ = v___x_797_;
v___y_771_ = v___y_794_;
v___y_772_ = v___x_796_;
goto v___jp_768_;
}
}
v___jp_802_:
{
lean_object* v___x_804_; lean_object* v___x_805_; lean_object* v___x_806_; uint8_t v___x_807_; 
v___x_804_ = lean_unsigned_to_nat(0u);
v___x_805_ = lean_array_get_size(v___y_803_);
v___x_806_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___closed__0));
v___x_807_ = lean_nat_dec_lt(v___x_804_, v___x_805_);
if (v___x_807_ == 0)
{
lean_dec_ref(v___y_803_);
v___y_794_ = v___x_804_;
v___y_795_ = v___x_806_;
goto v___jp_793_;
}
else
{
uint8_t v___x_808_; 
v___x_808_ = lean_nat_dec_le(v___x_805_, v___x_805_);
if (v___x_808_ == 0)
{
if (v___x_807_ == 0)
{
lean_dec_ref(v___y_803_);
v___y_794_ = v___x_804_;
v___y_795_ = v___x_806_;
goto v___jp_793_;
}
else
{
size_t v___x_809_; size_t v___x_810_; lean_object* v___x_811_; 
v___x_809_ = ((size_t)0ULL);
v___x_810_ = lean_usize_of_nat(v___x_805_);
v___x_811_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5(v_scan_691_, v___y_803_, v___x_809_, v___x_810_, v___x_806_);
lean_dec_ref(v___y_803_);
v___y_794_ = v___x_804_;
v___y_795_ = v___x_811_;
goto v___jp_793_;
}
}
else
{
size_t v___x_812_; size_t v___x_813_; lean_object* v___x_814_; 
v___x_812_ = ((size_t)0ULL);
v___x_813_ = lean_usize_of_nat(v___x_805_);
v___x_814_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_merge_spec__5(v_scan_691_, v___y_803_, v___x_812_, v___x_813_, v___x_806_);
lean_dec_ref(v___y_803_);
v___y_794_ = v___x_804_;
v___y_795_ = v___x_814_;
goto v___jp_793_;
}
}
}
v___jp_815_:
{
lean_object* v___x_816_; 
v___x_816_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___closed__0));
v___y_803_ = v___x_816_;
goto v___jp_802_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge___boxed(lean_object* v_saved_820_, lean_object* v_scan_821_, lean_object* v_current_822_, lean_object* v_inputs_823_, lean_object* v_blocks_824_, lean_object* v_theorems_825_){
_start:
{
lean_object* v_res_826_; 
v_res_826_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_merge(v_saved_820_, v_scan_821_, v_current_822_, v_inputs_823_, v_blocks_824_, v_theorems_825_);
lean_dec_ref(v_theorems_825_);
lean_dec_ref(v_blocks_824_);
lean_dec_ref(v_scan_821_);
return v_res_826_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2(lean_object* v_n_827_, lean_object* v_as_828_, lean_object* v_lo_829_, lean_object* v_hi_830_, lean_object* v_w_831_, lean_object* v_hlo_832_, lean_object* v_hhi_833_){
_start:
{
lean_object* v___x_834_; 
v___x_834_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___redArg(v_n_827_, v_as_828_, v_lo_829_, v_hi_830_);
return v___x_834_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2___boxed(lean_object* v_n_835_, lean_object* v_as_836_, lean_object* v_lo_837_, lean_object* v_hi_838_, lean_object* v_w_839_, lean_object* v_hlo_840_, lean_object* v_hhi_841_){
_start:
{
lean_object* v_res_842_; 
v_res_842_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2(v_n_835_, v_as_836_, v_lo_837_, v_hi_838_, v_w_839_, v_hlo_840_, v_hhi_841_);
lean_dec(v_hi_838_);
lean_dec(v_n_835_);
return v_res_842_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4(lean_object* v_n_843_, lean_object* v_as_844_, lean_object* v_lo_845_, lean_object* v_hi_846_, lean_object* v_w_847_, lean_object* v_hlo_848_, lean_object* v_hhi_849_){
_start:
{
lean_object* v___x_850_; 
v___x_850_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___redArg(v_n_843_, v_as_844_, v_lo_845_, v_hi_846_);
return v___x_850_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4___boxed(lean_object* v_n_851_, lean_object* v_as_852_, lean_object* v_lo_853_, lean_object* v_hi_854_, lean_object* v_w_855_, lean_object* v_hlo_856_, lean_object* v_hhi_857_){
_start:
{
lean_object* v_res_858_; 
v_res_858_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4(v_n_851_, v_as_852_, v_lo_853_, v_hi_854_, v_w_855_, v_hlo_856_, v_hhi_857_);
lean_dec(v_hi_854_);
lean_dec(v_n_851_);
return v_res_858_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2(lean_object* v_n_859_, lean_object* v_lo_860_, lean_object* v_hi_861_, lean_object* v_hhi_862_, lean_object* v_pivot_863_, lean_object* v_as_864_, lean_object* v_i_865_, lean_object* v_k_866_, lean_object* v_ilo_867_, lean_object* v_ik_868_, lean_object* v_w_869_){
_start:
{
lean_object* v___x_870_; 
v___x_870_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___redArg(v_hi_861_, v_pivot_863_, v_as_864_, v_i_865_, v_k_866_);
return v___x_870_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2___boxed(lean_object* v_n_871_, lean_object* v_lo_872_, lean_object* v_hi_873_, lean_object* v_hhi_874_, lean_object* v_pivot_875_, lean_object* v_as_876_, lean_object* v_i_877_, lean_object* v_k_878_, lean_object* v_ilo_879_, lean_object* v_ik_880_, lean_object* v_w_881_){
_start:
{
lean_object* v_res_882_; 
v_res_882_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__2_spec__2(v_n_871_, v_lo_872_, v_hi_873_, v_hhi_874_, v_pivot_875_, v_as_876_, v_i_877_, v_k_878_, v_ilo_879_, v_ik_880_, v_w_881_);
lean_dec_ref(v_pivot_875_);
lean_dec(v_hi_873_);
lean_dec(v_lo_872_);
lean_dec(v_n_871_);
return v_res_882_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5(lean_object* v_n_883_, lean_object* v_lo_884_, lean_object* v_hi_885_, lean_object* v_hhi_886_, lean_object* v_pivot_887_, lean_object* v_as_888_, lean_object* v_i_889_, lean_object* v_k_890_, lean_object* v_ilo_891_, lean_object* v_ik_892_, lean_object* v_w_893_){
_start:
{
lean_object* v___x_894_; 
v___x_894_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___redArg(v_hi_885_, v_pivot_887_, v_as_888_, v_i_889_, v_k_890_);
return v___x_894_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5___boxed(lean_object* v_n_895_, lean_object* v_lo_896_, lean_object* v_hi_897_, lean_object* v_hhi_898_, lean_object* v_pivot_899_, lean_object* v_as_900_, lean_object* v_i_901_, lean_object* v_k_902_, lean_object* v_ilo_903_, lean_object* v_ik_904_, lean_object* v_w_905_){
_start:
{
lean_object* v_res_906_; 
v_res_906_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_merge_spec__4_spec__5(v_n_895_, v_lo_896_, v_hi_897_, v_hhi_898_, v_pivot_899_, v_as_900_, v_i_901_, v_k_902_, v_ilo_903_, v_ik_904_, v_w_905_);
lean_dec_ref(v_pivot_899_);
lean_dec(v_hi_897_);
lean_dec(v_lo_896_);
lean_dec(v_n_895_);
return v_res_906_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4(void){
_start:
{
lean_object* v___x_911_; lean_object* v___x_912_; 
v___x_911_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3));
v___x_912_ = lean_string_utf8_byte_size(v___x_911_);
return v___x_912_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine(lean_object* v_backend_914_, lean_object* v_ctx_915_, lean_object* v_scan_916_, lean_object* v_function_x3f_917_, lean_object* v_o_918_, lean_object* v_column_919_){
_start:
{
lean_object* v_detail_921_; lean_object* v_file_922_; lean_object* v_line_923_; lean_object* v___x_970_; lean_object* v___x_971_; uint8_t v___x_972_; 
v_detail_921_ = lean_ctor_get(v_o_918_, 1);
lean_inc_ref(v_detail_921_);
v_file_922_ = lean_ctor_get(v_o_918_, 3);
lean_inc_ref(v_file_922_);
v_line_923_ = lean_ctor_get(v_o_918_, 4);
lean_inc(v_line_923_);
lean_dec_ref(v_o_918_);
v___x_970_ = lean_string_utf8_byte_size(v_file_922_);
v___x_971_ = lean_unsigned_to_nat(0u);
v___x_972_ = lean_nat_dec_eq(v___x_970_, v___x_971_);
if (v___x_972_ == 0)
{
uint8_t v___x_973_; 
v___x_973_ = lean_nat_dec_eq(v_line_923_, v___x_971_);
if (v___x_973_ == 0)
{
lean_object* v___x_974_; lean_object* v___x_975_; uint8_t v___x_976_; 
lean_dec(v_function_x3f_917_);
v___x_974_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3));
v___x_975_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4);
v___x_976_ = lean_nat_dec_le(v___x_975_, v___x_970_);
if (v___x_976_ == 0)
{
goto v___jp_924_;
}
else
{
uint8_t v___x_977_; 
v___x_977_ = lean_string_memcmp(v_file_922_, v___x_974_, v___x_971_, v___x_971_, v___x_975_);
if (v___x_977_ == 0)
{
goto v___jp_924_;
}
else
{
lean_object* v___x_978_; lean_object* v___x_979_; lean_object* v___x_980_; lean_object* v___x_981_; lean_object* v___x_982_; lean_object* v___x_983_; lean_object* v___x_984_; lean_object* v___x_985_; lean_object* v___x_986_; lean_object* v___x_987_; lean_object* v___x_988_; lean_object* v___x_989_; lean_object* v___x_990_; 
lean_dec_ref(v_ctx_915_);
v___x_978_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5));
v___x_979_ = lean_string_append(v___x_978_, v_file_922_);
lean_dec_ref(v_file_922_);
v___x_980_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0));
v___x_981_ = lean_string_append(v___x_979_, v___x_980_);
v___x_982_ = l_Nat_reprFast(v_line_923_);
v___x_983_ = lean_string_append(v___x_981_, v___x_982_);
lean_dec_ref(v___x_982_);
v___x_984_ = lean_string_append(v___x_983_, v___x_980_);
v___x_985_ = l_Nat_reprFast(v_column_919_);
v___x_986_ = lean_string_append(v___x_984_, v___x_985_);
lean_dec_ref(v___x_985_);
v___x_987_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1));
v___x_988_ = lean_string_append(v___x_986_, v___x_987_);
v___x_989_ = lean_string_append(v___x_988_, v_detail_921_);
lean_dec_ref(v_detail_921_);
v___x_990_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_990_, 0, v___x_989_);
return v___x_990_;
}
}
}
else
{
lean_dec(v_line_923_);
lean_dec_ref(v_file_922_);
lean_dec(v_column_919_);
goto v___jp_941_;
}
}
else
{
lean_dec(v_line_923_);
lean_dec_ref(v_file_922_);
lean_dec(v_column_919_);
goto v___jp_941_;
}
v___jp_924_:
{
lean_object* v_root_925_; lean_object* v_workspace_926_; uint8_t v_columnUnit_927_; lean_object* v_blocks_928_; lean_object* v_workspace_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v___x_940_; 
v_root_925_ = lean_ctor_get(v_ctx_915_, 1);
lean_inc_ref(v_root_925_);
v_workspace_926_ = lean_ctor_get(v_ctx_915_, 4);
lean_inc_ref(v_workspace_926_);
lean_dec_ref(v_ctx_915_);
v_columnUnit_927_ = lean_ctor_get_uint8(v_backend_914_, sizeof(void*)*17);
v_blocks_928_ = lean_ctor_get(v_scan_916_, 3);
v_workspace_929_ = lean_ctor_get(v_scan_916_, 4);
v___x_930_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0));
v___x_931_ = lean_string_append(v_file_922_, v___x_930_);
v___x_932_ = l_Nat_reprFast(v_line_923_);
v___x_933_ = lean_string_append(v___x_931_, v___x_932_);
lean_dec_ref(v___x_932_);
v___x_934_ = lean_string_append(v___x_933_, v___x_930_);
v___x_935_ = l_Nat_reprFast(v_column_919_);
v___x_936_ = lean_string_append(v___x_934_, v___x_935_);
lean_dec_ref(v___x_935_);
v___x_937_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1));
v___x_938_ = lean_string_append(v___x_936_, v___x_937_);
v___x_939_ = lean_string_append(v___x_938_, v_detail_921_);
lean_dec_ref(v_detail_921_);
v___x_940_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(v_root_925_, v_workspace_926_, v_columnUnit_927_, v_blocks_928_, v_workspace_929_, v___x_939_);
return v___x_940_;
}
v___jp_941_:
{
if (lean_obj_tag(v_function_x3f_917_) == 1)
{
lean_object* v_val_942_; lean_object* v_origin_943_; lean_object* v_root_944_; lean_object* v_file_945_; lean_object* v_line_946_; lean_object* v_column_947_; lean_object* v___x_948_; 
v_val_942_ = lean_ctor_get(v_function_x3f_917_, 0);
lean_inc(v_val_942_);
lean_dec_ref_known(v_function_x3f_917_, 1);
v_origin_943_ = lean_ctor_get(v_val_942_, 3);
lean_inc_ref(v_origin_943_);
lean_dec(v_val_942_);
v_root_944_ = lean_ctor_get(v_ctx_915_, 1);
lean_inc_ref(v_root_944_);
lean_dec_ref(v_ctx_915_);
v_file_945_ = lean_ctor_get(v_origin_943_, 0);
lean_inc_ref(v_file_945_);
v_line_946_ = lean_ctor_get(v_origin_943_, 1);
lean_inc(v_line_946_);
v_column_947_ = lean_ctor_get(v_origin_943_, 2);
lean_inc(v_column_947_);
lean_dec_ref(v_origin_943_);
v___x_948_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_944_, v_file_945_);
if (lean_obj_tag(v___x_948_) == 0)
{
lean_object* v_a_949_; lean_object* v___x_951_; uint8_t v_isShared_952_; uint8_t v_isSharedCheck_966_; 
v_a_949_ = lean_ctor_get(v___x_948_, 0);
v_isSharedCheck_966_ = !lean_is_exclusive(v___x_948_);
if (v_isSharedCheck_966_ == 0)
{
v___x_951_ = v___x_948_;
v_isShared_952_ = v_isSharedCheck_966_;
goto v_resetjp_950_;
}
else
{
lean_inc(v_a_949_);
lean_dec(v___x_948_);
v___x_951_ = lean_box(0);
v_isShared_952_ = v_isSharedCheck_966_;
goto v_resetjp_950_;
}
v_resetjp_950_:
{
lean_object* v___x_953_; lean_object* v___x_954_; lean_object* v___x_955_; lean_object* v___x_956_; lean_object* v___x_957_; lean_object* v___x_958_; lean_object* v___x_959_; lean_object* v___x_960_; lean_object* v___x_961_; lean_object* v___x_962_; lean_object* v___x_964_; 
v___x_953_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0));
v___x_954_ = lean_string_append(v_a_949_, v___x_953_);
v___x_955_ = l_Nat_reprFast(v_line_946_);
v___x_956_ = lean_string_append(v___x_954_, v___x_955_);
lean_dec_ref(v___x_955_);
v___x_957_ = lean_string_append(v___x_956_, v___x_953_);
v___x_958_ = l_Nat_reprFast(v_column_947_);
v___x_959_ = lean_string_append(v___x_957_, v___x_958_);
lean_dec_ref(v___x_958_);
v___x_960_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__1));
v___x_961_ = lean_string_append(v___x_959_, v___x_960_);
v___x_962_ = lean_string_append(v___x_961_, v_detail_921_);
lean_dec_ref(v_detail_921_);
if (v_isShared_952_ == 0)
{
lean_ctor_set(v___x_951_, 0, v___x_962_);
v___x_964_ = v___x_951_;
goto v_reusejp_963_;
}
else
{
lean_object* v_reuseFailAlloc_965_; 
v_reuseFailAlloc_965_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_965_, 0, v___x_962_);
v___x_964_ = v_reuseFailAlloc_965_;
goto v_reusejp_963_;
}
v_reusejp_963_:
{
return v___x_964_;
}
}
}
else
{
lean_dec(v_column_947_);
lean_dec(v_line_946_);
lean_dec_ref(v_detail_921_);
return v___x_948_;
}
}
else
{
lean_object* v___x_967_; lean_object* v___x_968_; lean_object* v___x_969_; 
lean_dec(v_function_x3f_917_);
lean_dec_ref(v_ctx_915_);
v___x_967_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__2));
v___x_968_ = lean_string_append(v___x_967_, v_detail_921_);
lean_dec_ref(v_detail_921_);
v___x_969_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_969_, 0, v___x_968_);
return v___x_969_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___boxed(lean_object* v_backend_991_, lean_object* v_ctx_992_, lean_object* v_scan_993_, lean_object* v_function_x3f_994_, lean_object* v_o_995_, lean_object* v_column_996_, lean_object* v_a_997_){
_start:
{
lean_object* v_res_998_; 
v_res_998_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine(v_backend_991_, v_ctx_992_, v_scan_993_, v_function_x3f_994_, v_o_995_, v_column_996_);
lean_dec_ref(v_scan_993_);
lean_dec_ref(v_backend_991_);
return v_res_998_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(lean_object* v_mod_1002_){
_start:
{
lean_object* v___x_1003_; lean_object* v___x_1004_; lean_object* v___x_1005_; lean_object* v___x_1006_; lean_object* v___x_1007_; lean_object* v___x_1008_; lean_object* v___x_1009_; lean_object* v___x_1010_; 
v___x_1003_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__0));
v___x_1004_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_1005_ = lean_unsigned_to_nat(0u);
v___x_1006_ = lean_box(0);
v___x_1007_ = l_String_splitOnAux(v_mod_1002_, v___x_1004_, v___x_1005_, v___x_1005_, v___x_1005_, v___x_1006_);
v___x_1008_ = l_String_intercalate(v___x_1003_, v___x_1007_);
v___x_1009_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__2));
v___x_1010_ = lean_string_append(v___x_1008_, v___x_1009_);
return v___x_1010_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___boxed(lean_object* v_mod_1011_){
_start:
{
lean_object* v_res_1012_; 
v_res_1012_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(v_mod_1011_);
lean_dec_ref(v_mod_1011_);
return v_res_1012_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0(lean_object* v_a_1013_, lean_object* v_modules_1014_, lean_object* v___y_1015_, lean_object* v_as_1016_, size_t v_i_1017_, size_t v_stop_1018_){
_start:
{
uint8_t v___x_1023_; 
v___x_1023_ = lean_usize_dec_eq(v_i_1017_, v_stop_1018_);
if (v___x_1023_ == 0)
{
lean_object* v___x_1024_; uint8_t v___x_1025_; 
v___x_1024_ = lean_array_uget_borrowed(v_as_1016_, v_i_1017_);
v___x_1025_ = lean_string_dec_eq(v___x_1024_, v_a_1013_);
if (v___x_1025_ == 0)
{
uint8_t v___x_1026_; uint8_t v___y_1028_; uint8_t v___x_1029_; 
v___x_1026_ = 1;
v___x_1029_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_modules_1014_, v___x_1024_);
if (v___x_1029_ == 0)
{
v___y_1028_ = v___x_1029_;
goto v___jp_1027_;
}
else
{
uint8_t v___x_1030_; 
v___x_1030_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v___y_1015_, v___x_1024_);
if (v___x_1030_ == 0)
{
v___y_1028_ = v___x_1029_;
goto v___jp_1027_;
}
else
{
goto v___jp_1019_;
}
}
v___jp_1027_:
{
if (v___y_1028_ == 0)
{
goto v___jp_1019_;
}
else
{
return v___x_1026_;
}
}
}
else
{
goto v___jp_1019_;
}
}
else
{
uint8_t v___x_1031_; 
v___x_1031_ = 0;
return v___x_1031_;
}
v___jp_1019_:
{
size_t v___x_1020_; size_t v___x_1021_; 
v___x_1020_ = ((size_t)1ULL);
v___x_1021_ = lean_usize_add(v_i_1017_, v___x_1020_);
v_i_1017_ = v___x_1021_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0___boxed(lean_object* v_a_1032_, lean_object* v_modules_1033_, lean_object* v___y_1034_, lean_object* v_as_1035_, lean_object* v_i_1036_, lean_object* v_stop_1037_){
_start:
{
size_t v_i_boxed_1038_; size_t v_stop_boxed_1039_; uint8_t v_res_1040_; lean_object* v_r_1041_; 
v_i_boxed_1038_ = lean_unbox_usize(v_i_1036_);
lean_dec(v_i_1036_);
v_stop_boxed_1039_ = lean_unbox_usize(v_stop_1037_);
lean_dec(v_stop_1037_);
v_res_1040_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0(v_a_1032_, v_modules_1033_, v___y_1034_, v_as_1035_, v_i_boxed_1038_, v_stop_boxed_1039_);
lean_dec_ref(v_as_1035_);
lean_dec_ref(v___y_1034_);
lean_dec_ref(v_modules_1033_);
lean_dec_ref(v_a_1032_);
v_r_1041_ = lean_box(v_res_1040_);
return v_r_1041_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1(lean_object* v_modules_1044_, lean_object* v_imports_1045_, lean_object* v_as_1046_, size_t v_sz_1047_, size_t v_i_1048_, lean_object* v_b_1049_){
_start:
{
lean_object* v_a_1051_; uint8_t v___x_1055_; 
v___x_1055_ = lean_usize_dec_lt(v_i_1048_, v_sz_1047_);
if (v___x_1055_ == 0)
{
return v_b_1049_;
}
else
{
lean_object* v___x_1056_; lean_object* v_a_1057_; lean_object* v___y_1062_; lean_object* v___x_1068_; 
v___x_1056_ = lean_unsigned_to_nat(0u);
v_a_1057_ = lean_array_uget_borrowed(v_as_1046_, v_i_1048_);
v___x_1068_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v_imports_1045_, v_a_1057_);
if (lean_obj_tag(v___x_1068_) == 0)
{
lean_object* v_ordered_1069_; 
v_ordered_1069_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v___y_1062_ = v_ordered_1069_;
goto v___jp_1061_;
}
else
{
lean_object* v_val_1070_; 
v_val_1070_ = lean_ctor_get(v___x_1068_, 0);
lean_inc(v_val_1070_);
lean_dec_ref_known(v___x_1068_, 1);
v___y_1062_ = v_val_1070_;
goto v___jp_1061_;
}
v___jp_1058_:
{
uint8_t v___x_1059_; 
v___x_1059_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_b_1049_, v_a_1057_);
if (v___x_1059_ == 0)
{
lean_object* v___x_1060_; 
lean_inc(v_a_1057_);
v___x_1060_ = lean_array_push(v_b_1049_, v_a_1057_);
v_a_1051_ = v___x_1060_;
goto v___jp_1050_;
}
else
{
v_a_1051_ = v_b_1049_;
goto v___jp_1050_;
}
}
v___jp_1061_:
{
lean_object* v___x_1063_; uint8_t v___x_1064_; 
v___x_1063_ = lean_array_get_size(v___y_1062_);
v___x_1064_ = lean_nat_dec_lt(v___x_1056_, v___x_1063_);
if (v___x_1064_ == 0)
{
lean_dec_ref(v___y_1062_);
goto v___jp_1058_;
}
else
{
if (v___x_1064_ == 0)
{
lean_dec_ref(v___y_1062_);
goto v___jp_1058_;
}
else
{
size_t v___x_1065_; size_t v___x_1066_; uint8_t v___x_1067_; 
v___x_1065_ = ((size_t)0ULL);
v___x_1066_ = lean_usize_of_nat(v___x_1063_);
v___x_1067_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__0(v_a_1057_, v_modules_1044_, v_b_1049_, v___y_1062_, v___x_1065_, v___x_1066_);
lean_dec_ref(v___y_1062_);
if (v___x_1067_ == 0)
{
goto v___jp_1058_;
}
else
{
v_a_1051_ = v_b_1049_;
goto v___jp_1050_;
}
}
}
}
}
v___jp_1050_:
{
size_t v___x_1052_; size_t v___x_1053_; 
v___x_1052_ = ((size_t)1ULL);
v___x_1053_ = lean_usize_add(v_i_1048_, v___x_1052_);
v_i_1048_ = v___x_1053_;
v_b_1049_ = v_a_1051_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___boxed(lean_object* v_modules_1071_, lean_object* v_imports_1072_, lean_object* v_as_1073_, lean_object* v_sz_1074_, lean_object* v_i_1075_, lean_object* v_b_1076_){
_start:
{
size_t v_sz_boxed_1077_; size_t v_i_boxed_1078_; lean_object* v_res_1079_; 
v_sz_boxed_1077_ = lean_unbox_usize(v_sz_1074_);
lean_dec(v_sz_1074_);
v_i_boxed_1078_ = lean_unbox_usize(v_i_1075_);
lean_dec(v_i_1075_);
v_res_1079_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1(v_modules_1071_, v_imports_1072_, v_as_1073_, v_sz_boxed_1077_, v_i_boxed_1078_, v_b_1076_);
lean_dec_ref(v_as_1073_);
lean_dec_ref(v_imports_1072_);
lean_dec_ref(v_modules_1071_);
return v_res_1079_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg(lean_object* v_modules_1080_, lean_object* v_imports_1081_, size_t v_sz_1082_, size_t v_i_1083_, lean_object* v_b_1084_){
_start:
{
uint8_t v___x_1085_; 
v___x_1085_ = lean_usize_dec_lt(v_i_1083_, v_sz_1082_);
if (v___x_1085_ == 0)
{
return v_b_1084_;
}
else
{
size_t v_sz_1086_; size_t v___x_1087_; lean_object* v___x_1088_; size_t v___x_1089_; size_t v___x_1090_; 
v_sz_1086_ = lean_array_size(v_modules_1080_);
v___x_1087_ = ((size_t)0ULL);
v___x_1088_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1(v_modules_1080_, v_imports_1081_, v_modules_1080_, v_sz_1086_, v___x_1087_, v_b_1084_);
v___x_1089_ = ((size_t)1ULL);
v___x_1090_ = lean_usize_add(v_i_1083_, v___x_1089_);
v_i_1083_ = v___x_1090_;
v_b_1084_ = v___x_1088_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg___boxed(lean_object* v_modules_1092_, lean_object* v_imports_1093_, lean_object* v_sz_1094_, lean_object* v_i_1095_, lean_object* v_b_1096_){
_start:
{
size_t v_sz_boxed_1097_; size_t v_i_boxed_1098_; lean_object* v_res_1099_; 
v_sz_boxed_1097_ = lean_unbox_usize(v_sz_1094_);
lean_dec(v_sz_1094_);
v_i_boxed_1098_ = lean_unbox_usize(v_i_1095_);
lean_dec(v_i_1095_);
v_res_1099_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg(v_modules_1092_, v_imports_1093_, v_sz_boxed_1097_, v_i_boxed_1098_, v_b_1096_);
lean_dec_ref(v_imports_1093_);
lean_dec_ref(v_modules_1092_);
return v_res_1099_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder(lean_object* v_imports_1100_, lean_object* v_modules_1101_){
_start:
{
lean_object* v_ordered_1102_; size_t v_sz_1103_; size_t v___x_1104_; lean_object* v___x_1105_; 
v_ordered_1102_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v_sz_1103_ = lean_array_size(v_modules_1101_);
v___x_1104_ = ((size_t)0ULL);
v___x_1105_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg(v_modules_1101_, v_imports_1100_, v_sz_1103_, v___x_1104_, v_ordered_1102_);
return v___x_1105_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder___boxed(lean_object* v_imports_1106_, lean_object* v_modules_1107_){
_start:
{
lean_object* v_res_1108_; 
v_res_1108_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder(v_imports_1106_, v_modules_1107_);
lean_dec_ref(v_modules_1107_);
lean_dec_ref(v_imports_1106_);
return v_res_1108_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2(lean_object* v_modules_1109_, lean_object* v_imports_1110_, lean_object* v_as_1111_, size_t v_sz_1112_, size_t v_i_1113_, lean_object* v_b_1114_){
_start:
{
lean_object* v___x_1115_; 
v___x_1115_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___redArg(v_modules_1109_, v_imports_1110_, v_sz_1112_, v_i_1113_, v_b_1114_);
return v___x_1115_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2___boxed(lean_object* v_modules_1116_, lean_object* v_imports_1117_, lean_object* v_as_1118_, lean_object* v_sz_1119_, lean_object* v_i_1120_, lean_object* v_b_1121_){
_start:
{
size_t v_sz_boxed_1122_; size_t v_i_boxed_1123_; lean_object* v_res_1124_; 
v_sz_boxed_1122_ = lean_unbox_usize(v_sz_1119_);
lean_dec(v_sz_1119_);
v_i_boxed_1123_ = lean_unbox_usize(v_i_1120_);
lean_dec(v_i_1120_);
v_res_1124_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__2(v_modules_1116_, v_imports_1117_, v_as_1118_, v_sz_boxed_1122_, v_i_boxed_1123_, v_b_1121_);
lean_dec_ref(v_as_1118_);
lean_dec_ref(v_imports_1117_);
lean_dec_ref(v_modules_1116_);
return v_res_1124_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0(uint32_t v_c_1125_){
_start:
{
uint32_t v___x_1145_; uint8_t v___x_1146_; 
v___x_1145_ = 65;
v___x_1146_ = lean_uint32_dec_le(v___x_1145_, v_c_1125_);
if (v___x_1146_ == 0)
{
goto v___jp_1140_;
}
else
{
uint32_t v___x_1147_; uint8_t v___x_1148_; 
v___x_1147_ = 90;
v___x_1148_ = lean_uint32_dec_le(v_c_1125_, v___x_1147_);
if (v___x_1148_ == 0)
{
goto v___jp_1140_;
}
else
{
return v___x_1148_;
}
}
v___jp_1126_:
{
uint32_t v___x_1127_; uint8_t v___x_1128_; 
v___x_1127_ = 95;
v___x_1128_ = lean_uint32_dec_eq(v_c_1125_, v___x_1127_);
if (v___x_1128_ == 0)
{
uint32_t v___x_1129_; uint8_t v___x_1130_; 
v___x_1129_ = 39;
v___x_1130_ = lean_uint32_dec_eq(v_c_1125_, v___x_1129_);
if (v___x_1130_ == 0)
{
uint32_t v___x_1131_; uint8_t v___x_1132_; 
v___x_1131_ = 33;
v___x_1132_ = lean_uint32_dec_eq(v_c_1125_, v___x_1131_);
if (v___x_1132_ == 0)
{
uint32_t v___x_1133_; uint8_t v___x_1134_; 
v___x_1133_ = 63;
v___x_1134_ = lean_uint32_dec_eq(v_c_1125_, v___x_1133_);
return v___x_1134_;
}
else
{
return v___x_1132_;
}
}
else
{
return v___x_1130_;
}
}
else
{
return v___x_1128_;
}
}
v___jp_1135_:
{
uint32_t v___x_1136_; uint8_t v___x_1137_; 
v___x_1136_ = 48;
v___x_1137_ = lean_uint32_dec_le(v___x_1136_, v_c_1125_);
if (v___x_1137_ == 0)
{
goto v___jp_1126_;
}
else
{
uint32_t v___x_1138_; uint8_t v___x_1139_; 
v___x_1138_ = 57;
v___x_1139_ = lean_uint32_dec_le(v_c_1125_, v___x_1138_);
if (v___x_1139_ == 0)
{
goto v___jp_1126_;
}
else
{
return v___x_1139_;
}
}
}
v___jp_1140_:
{
uint32_t v___x_1141_; uint8_t v___x_1142_; 
v___x_1141_ = 97;
v___x_1142_ = lean_uint32_dec_le(v___x_1141_, v_c_1125_);
if (v___x_1142_ == 0)
{
goto v___jp_1135_;
}
else
{
uint32_t v___x_1143_; uint8_t v___x_1144_; 
v___x_1143_ = 122;
v___x_1144_ = lean_uint32_dec_le(v_c_1125_, v___x_1143_);
if (v___x_1144_ == 0)
{
goto v___jp_1135_;
}
else
{
return v___x_1144_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0___boxed(lean_object* v_c_1149_){
_start:
{
uint32_t v_c_boxed_1150_; uint8_t v_res_1151_; lean_object* v_r_1152_; 
v_c_boxed_1150_ = lean_unbox_uint32(v_c_1149_);
lean_dec(v_c_1149_);
v_res_1151_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0(v_c_boxed_1150_);
v_r_1152_ = lean_box(v_res_1151_);
return v_r_1152_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0(lean_object* v_x_1153_){
_start:
{
if (lean_obj_tag(v_x_1153_) == 0)
{
uint8_t v___x_1154_; 
v___x_1154_ = 0;
return v___x_1154_;
}
else
{
lean_object* v_head_1155_; lean_object* v_tail_1156_; lean_object* v_fst_1157_; lean_object* v_snd_1158_; uint8_t v___y_1160_; lean_object* v___x_1169_; lean_object* v___x_1170_; 
v_head_1155_ = lean_ctor_get(v_x_1153_, 0);
lean_inc(v_head_1155_);
v_tail_1156_ = lean_ctor_get(v_x_1153_, 1);
lean_inc(v_tail_1156_);
lean_dec_ref_known(v_x_1153_, 2);
v_fst_1157_ = lean_ctor_get(v_head_1155_, 0);
lean_inc(v_fst_1157_);
v_snd_1158_ = lean_ctor_get(v_head_1155_, 1);
lean_inc(v_snd_1158_);
lean_dec(v_head_1155_);
v___x_1169_ = lean_string_data(v_fst_1157_);
v___x_1170_ = l_List_getLast_x3f___redArg(v___x_1169_);
lean_dec(v___x_1169_);
if (lean_obj_tag(v___x_1170_) == 0)
{
uint8_t v___x_1171_; 
v___x_1171_ = 0;
v___y_1160_ = v___x_1171_;
goto v___jp_1159_;
}
else
{
lean_object* v_val_1172_; uint32_t v___x_1173_; uint8_t v___x_1174_; 
v_val_1172_ = lean_ctor_get(v___x_1170_, 0);
lean_inc(v_val_1172_);
lean_dec_ref_known(v___x_1170_, 1);
v___x_1173_ = lean_unbox_uint32(v_val_1172_);
lean_dec(v_val_1172_);
v___x_1174_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0(v___x_1173_);
if (v___x_1174_ == 0)
{
v___y_1160_ = v___x_1174_;
goto v___jp_1159_;
}
else
{
lean_dec(v_snd_1158_);
v_x_1153_ = v_tail_1156_;
goto _start;
}
}
v___jp_1159_:
{
lean_object* v___x_1161_; lean_object* v___x_1162_; 
v___x_1161_ = lean_string_data(v_snd_1158_);
v___x_1162_ = l_List_head_x3f___redArg(v___x_1161_);
lean_dec(v___x_1161_);
if (lean_obj_tag(v___x_1162_) == 0)
{
uint8_t v___x_1163_; 
lean_dec(v_tail_1156_);
v___x_1163_ = 1;
return v___x_1163_;
}
else
{
lean_object* v_val_1164_; uint32_t v___x_1165_; uint8_t v___x_1166_; 
v_val_1164_ = lean_ctor_get(v___x_1162_, 0);
lean_inc(v_val_1164_);
lean_dec_ref_known(v___x_1162_, 1);
v___x_1165_ = lean_unbox_uint32(v_val_1164_);
lean_dec(v_val_1164_);
v___x_1166_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___lam__0(v___x_1165_);
if (v___x_1166_ == 0)
{
uint8_t v___x_1167_; 
lean_dec(v_tail_1156_);
v___x_1167_ = 1;
return v___x_1167_;
}
else
{
if (v___y_1160_ == 0)
{
v_x_1153_ = v_tail_1156_;
goto _start;
}
else
{
lean_dec(v_tail_1156_);
return v___y_1160_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0___boxed(lean_object* v_x_1176_){
_start:
{
uint8_t v_res_1177_; lean_object* v_r_1178_; 
v_res_1177_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0(v_x_1176_);
v_r_1178_ = lean_box(v_res_1177_);
return v_r_1178_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions(lean_object* v_text_1180_, lean_object* v_name_1181_){
_start:
{
lean_object* v___y_1183_; lean_object* v___x_1188_; lean_object* v___x_1189_; lean_object* v___x_1190_; lean_object* v___x_1191_; lean_object* v___x_1192_; lean_object* v___x_1193_; lean_object* v___x_1194_; lean_object* v___x_1195_; uint8_t v___x_1196_; 
v___x_1188_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_1189_ = lean_unsigned_to_nat(0u);
v___x_1190_ = lean_string_utf8_byte_size(v_text_1180_);
v___x_1191_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1191_, 0, v_text_1180_);
lean_ctor_set(v___x_1191_, 1, v___x_1189_);
lean_ctor_set(v___x_1191_, 2, v___x_1190_);
v___x_1192_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(v___x_1191_, v___x_1188_);
v___x_1193_ = lean_string_utf8_byte_size(v___x_1192_);
v___x_1194_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1194_, 0, v___x_1192_);
lean_ctor_set(v___x_1194_, 1, v___x_1189_);
lean_ctor_set(v___x_1194_, 2, v___x_1193_);
v___x_1195_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(v___x_1194_, v___x_1188_);
v___x_1196_ = lean_string_dec_eq(v_name_1181_, v___x_1188_);
if (v___x_1196_ == 0)
{
lean_object* v___x_1197_; lean_object* v___x_1198_; 
v___x_1197_ = lean_box(0);
v___x_1198_ = l_String_splitOnAux(v___x_1195_, v_name_1181_, v___x_1189_, v___x_1189_, v___x_1189_, v___x_1197_);
lean_dec_ref(v___x_1195_);
v___y_1183_ = v___x_1198_;
goto v___jp_1182_;
}
else
{
lean_object* v___x_1199_; lean_object* v___x_1200_; 
v___x_1199_ = lean_box(0);
v___x_1200_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1200_, 0, v___x_1195_);
lean_ctor_set(v___x_1200_, 1, v___x_1199_);
v___y_1183_ = v___x_1200_;
goto v___jp_1182_;
}
v___jp_1182_:
{
lean_object* v___x_1184_; lean_object* v___x_1185_; lean_object* v___x_1186_; uint8_t v___x_1187_; 
v___x_1184_ = lean_unsigned_to_nat(1u);
v___x_1185_ = l_List_drop___redArg(v___x_1184_, v___y_1183_);
v___x_1186_ = l_List_zipWith___at___00List_zip_spec__0___redArg(v___y_1183_, v___x_1185_);
v___x_1187_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions_spec__0(v___x_1186_);
return v___x_1187_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___boxed(lean_object* v_text_1201_, lean_object* v_name_1202_){
_start:
{
uint8_t v_res_1203_; lean_object* v_r_1204_; 
v_res_1203_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions(v_text_1201_, v_name_1202_);
lean_dec_ref(v_name_1202_);
v_r_1204_ = lean_box(v_res_1203_);
return v_r_1204_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1(void){
_start:
{
lean_object* v___x_1206_; lean_object* v___x_1207_; lean_object* v___x_1208_; lean_object* v___x_1209_; 
v___x_1206_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules___closed__1));
v___x_1207_ = lean_unsigned_to_nat(2u);
v___x_1208_ = lean_mk_empty_array_with_capacity(v___x_1207_);
v___x_1209_ = lean_array_push(v___x_1208_, v___x_1206_);
return v___x_1209_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45(lean_object* v_ctx_1210_, lean_object* v_backend_1211_, lean_object* v_as_1212_, size_t v_sz_1213_, size_t v_i_1214_, lean_object* v_b_1215_){
_start:
{
lean_object* v_a_1218_; uint8_t v___x_1222_; 
v___x_1222_ = lean_usize_dec_lt(v_i_1214_, v_sz_1213_);
if (v___x_1222_ == 0)
{
lean_object* v___x_1223_; lean_object* v___x_1224_; 
lean_dec_ref(v_backend_1211_);
lean_dec_ref(v_ctx_1210_);
v___x_1223_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1223_, 0, v_b_1215_);
v___x_1224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1224_, 0, v___x_1223_);
return v___x_1224_;
}
else
{
lean_object* v_a_1225_; lean_object* v_snd_1226_; lean_object* v_fst_1227_; lean_object* v_snd_1228_; lean_object* v_fst_1229_; lean_object* v_fst_1230_; lean_object* v_snd_1231_; lean_object* v___x_1233_; uint8_t v_isShared_1234_; uint8_t v_isSharedCheck_1283_; 
v_a_1225_ = lean_array_uget_borrowed(v_as_1212_, v_i_1214_);
v_snd_1226_ = lean_ctor_get(v_b_1215_, 1);
lean_inc(v_snd_1226_);
v_fst_1227_ = lean_ctor_get(v_a_1225_, 0);
v_snd_1228_ = lean_ctor_get(v_a_1225_, 1);
v_fst_1229_ = lean_ctor_get(v_b_1215_, 0);
lean_inc(v_fst_1229_);
lean_dec_ref(v_b_1215_);
v_fst_1230_ = lean_ctor_get(v_snd_1226_, 0);
v_snd_1231_ = lean_ctor_get(v_snd_1226_, 1);
v_isSharedCheck_1283_ = !lean_is_exclusive(v_snd_1226_);
if (v_isSharedCheck_1283_ == 0)
{
v___x_1233_ = v_snd_1226_;
v_isShared_1234_ = v_isSharedCheck_1283_;
goto v_resetjp_1232_;
}
else
{
lean_inc(v_snd_1231_);
lean_inc(v_fst_1230_);
lean_dec(v_snd_1226_);
v___x_1233_ = lean_box(0);
v_isShared_1234_ = v_isSharedCheck_1283_;
goto v_resetjp_1232_;
}
v_resetjp_1232_:
{
uint32_t v___x_1235_; lean_object* v___x_1236_; lean_object* v___x_1237_; lean_object* v___x_1238_; lean_object* v___x_1239_; lean_object* v___x_1240_; 
v___x_1235_ = 0;
v___x_1236_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0));
v___x_1237_ = lean_string_append(v___x_1236_, v_fst_1227_);
v___x_1238_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1);
v___x_1239_ = lean_array_push(v___x_1238_, v___x_1237_);
lean_inc_ref(v_ctx_1210_);
v___x_1240_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1210_, v___x_1239_);
lean_dec_ref(v___x_1239_);
if (lean_obj_tag(v___x_1240_) == 0)
{
lean_object* v_a_1241_; lean_object* v_fst_1242_; lean_object* v_snd_1243_; lean_object* v___x_1245_; uint8_t v_isShared_1246_; uint8_t v_isSharedCheck_1274_; 
v_a_1241_ = lean_ctor_get(v___x_1240_, 0);
lean_inc(v_a_1241_);
lean_dec_ref_known(v___x_1240_, 1);
v_fst_1242_ = lean_ctor_get(v_a_1241_, 0);
v_snd_1243_ = lean_ctor_get(v_a_1241_, 1);
v_isSharedCheck_1274_ = !lean_is_exclusive(v_a_1241_);
if (v_isSharedCheck_1274_ == 0)
{
v___x_1245_ = v_a_1241_;
v_isShared_1246_ = v_isSharedCheck_1274_;
goto v_resetjp_1244_;
}
else
{
lean_inc(v_snd_1243_);
lean_inc(v_fst_1242_);
lean_dec(v_a_1241_);
v___x_1245_ = lean_box(0);
v_isShared_1246_ = v_isSharedCheck_1274_;
goto v_resetjp_1244_;
}
v_resetjp_1244_:
{
uint32_t v___x_1247_; uint8_t v___x_1248_; 
v___x_1247_ = lean_unbox_uint32(v_fst_1242_);
lean_dec(v_fst_1242_);
v___x_1248_ = lean_uint32_dec_eq(v___x_1247_, v___x_1235_);
if (v___x_1248_ == 0)
{
lean_object* v___x_1249_; lean_object* v___x_1250_; 
lean_inc_ref(v_ctx_1210_);
lean_inc_ref(v_backend_1211_);
v___x_1249_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(v_backend_1211_, v_ctx_1210_, v_snd_1243_);
v___x_1250_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_1249_);
if (lean_obj_tag(v___x_1250_) == 0)
{
lean_object* v___x_1251_; lean_object* v___x_1252_; lean_object* v___x_1254_; 
lean_dec_ref_known(v___x_1250_, 1);
lean_inc(v_snd_1228_);
v___x_1251_ = lean_array_push(v_fst_1230_, v_snd_1228_);
lean_inc(v_fst_1227_);
v___x_1252_ = lean_array_push(v_snd_1231_, v_fst_1227_);
if (v_isShared_1246_ == 0)
{
lean_ctor_set(v___x_1245_, 1, v___x_1252_);
lean_ctor_set(v___x_1245_, 0, v___x_1251_);
v___x_1254_ = v___x_1245_;
goto v_reusejp_1253_;
}
else
{
lean_object* v_reuseFailAlloc_1258_; 
v_reuseFailAlloc_1258_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1258_, 0, v___x_1251_);
lean_ctor_set(v_reuseFailAlloc_1258_, 1, v___x_1252_);
v___x_1254_ = v_reuseFailAlloc_1258_;
goto v_reusejp_1253_;
}
v_reusejp_1253_:
{
lean_object* v___x_1256_; 
if (v_isShared_1234_ == 0)
{
lean_ctor_set(v___x_1233_, 1, v___x_1254_);
lean_ctor_set(v___x_1233_, 0, v_fst_1229_);
v___x_1256_ = v___x_1233_;
goto v_reusejp_1255_;
}
else
{
lean_object* v_reuseFailAlloc_1257_; 
v_reuseFailAlloc_1257_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1257_, 0, v_fst_1229_);
lean_ctor_set(v_reuseFailAlloc_1257_, 1, v___x_1254_);
v___x_1256_ = v_reuseFailAlloc_1257_;
goto v_reusejp_1255_;
}
v_reusejp_1255_:
{
v_a_1218_ = v___x_1256_;
goto v___jp_1217_;
}
}
}
else
{
lean_object* v_a_1259_; lean_object* v___x_1261_; uint8_t v_isShared_1262_; uint8_t v_isSharedCheck_1266_; 
lean_del_object(v___x_1245_);
lean_del_object(v___x_1233_);
lean_dec(v_snd_1231_);
lean_dec(v_fst_1230_);
lean_dec(v_fst_1229_);
lean_dec_ref(v_backend_1211_);
lean_dec_ref(v_ctx_1210_);
v_a_1259_ = lean_ctor_get(v___x_1250_, 0);
v_isSharedCheck_1266_ = !lean_is_exclusive(v___x_1250_);
if (v_isSharedCheck_1266_ == 0)
{
v___x_1261_ = v___x_1250_;
v_isShared_1262_ = v_isSharedCheck_1266_;
goto v_resetjp_1260_;
}
else
{
lean_inc(v_a_1259_);
lean_dec(v___x_1250_);
v___x_1261_ = lean_box(0);
v_isShared_1262_ = v_isSharedCheck_1266_;
goto v_resetjp_1260_;
}
v_resetjp_1260_:
{
lean_object* v___x_1264_; 
if (v_isShared_1262_ == 0)
{
v___x_1264_ = v___x_1261_;
goto v_reusejp_1263_;
}
else
{
lean_object* v_reuseFailAlloc_1265_; 
v_reuseFailAlloc_1265_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1265_, 0, v_a_1259_);
v___x_1264_ = v_reuseFailAlloc_1265_;
goto v_reusejp_1263_;
}
v_reusejp_1263_:
{
return v___x_1264_;
}
}
}
}
else
{
lean_object* v___x_1267_; lean_object* v___x_1269_; 
lean_dec(v_snd_1243_);
lean_inc(v_fst_1227_);
v___x_1267_ = lean_array_push(v_fst_1229_, v_fst_1227_);
if (v_isShared_1246_ == 0)
{
lean_ctor_set(v___x_1245_, 1, v_snd_1231_);
lean_ctor_set(v___x_1245_, 0, v_fst_1230_);
v___x_1269_ = v___x_1245_;
goto v_reusejp_1268_;
}
else
{
lean_object* v_reuseFailAlloc_1273_; 
v_reuseFailAlloc_1273_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1273_, 0, v_fst_1230_);
lean_ctor_set(v_reuseFailAlloc_1273_, 1, v_snd_1231_);
v___x_1269_ = v_reuseFailAlloc_1273_;
goto v_reusejp_1268_;
}
v_reusejp_1268_:
{
lean_object* v___x_1271_; 
if (v_isShared_1234_ == 0)
{
lean_ctor_set(v___x_1233_, 1, v___x_1269_);
lean_ctor_set(v___x_1233_, 0, v___x_1267_);
v___x_1271_ = v___x_1233_;
goto v_reusejp_1270_;
}
else
{
lean_object* v_reuseFailAlloc_1272_; 
v_reuseFailAlloc_1272_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1272_, 0, v___x_1267_);
lean_ctor_set(v_reuseFailAlloc_1272_, 1, v___x_1269_);
v___x_1271_ = v_reuseFailAlloc_1272_;
goto v_reusejp_1270_;
}
v_reusejp_1270_:
{
v_a_1218_ = v___x_1271_;
goto v___jp_1217_;
}
}
}
}
}
else
{
lean_object* v_a_1275_; lean_object* v___x_1277_; uint8_t v_isShared_1278_; uint8_t v_isSharedCheck_1282_; 
lean_del_object(v___x_1233_);
lean_dec(v_snd_1231_);
lean_dec(v_fst_1230_);
lean_dec(v_fst_1229_);
lean_dec_ref(v_backend_1211_);
lean_dec_ref(v_ctx_1210_);
v_a_1275_ = lean_ctor_get(v___x_1240_, 0);
v_isSharedCheck_1282_ = !lean_is_exclusive(v___x_1240_);
if (v_isSharedCheck_1282_ == 0)
{
v___x_1277_ = v___x_1240_;
v_isShared_1278_ = v_isSharedCheck_1282_;
goto v_resetjp_1276_;
}
else
{
lean_inc(v_a_1275_);
lean_dec(v___x_1240_);
v___x_1277_ = lean_box(0);
v_isShared_1278_ = v_isSharedCheck_1282_;
goto v_resetjp_1276_;
}
v_resetjp_1276_:
{
lean_object* v___x_1280_; 
if (v_isShared_1278_ == 0)
{
v___x_1280_ = v___x_1277_;
goto v_reusejp_1279_;
}
else
{
lean_object* v_reuseFailAlloc_1281_; 
v_reuseFailAlloc_1281_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1281_, 0, v_a_1275_);
v___x_1280_ = v_reuseFailAlloc_1281_;
goto v_reusejp_1279_;
}
v_reusejp_1279_:
{
return v___x_1280_;
}
}
}
}
}
v___jp_1217_:
{
size_t v___x_1219_; size_t v___x_1220_; 
v___x_1219_ = ((size_t)1ULL);
v___x_1220_ = lean_usize_add(v_i_1214_, v___x_1219_);
v_i_1214_ = v___x_1220_;
v_b_1215_ = v_a_1218_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___boxed(lean_object* v_ctx_1284_, lean_object* v_backend_1285_, lean_object* v_as_1286_, lean_object* v_sz_1287_, lean_object* v_i_1288_, lean_object* v_b_1289_, lean_object* v___y_1290_){
_start:
{
size_t v_sz_boxed_1291_; size_t v_i_boxed_1292_; lean_object* v_res_1293_; 
v_sz_boxed_1291_ = lean_unbox_usize(v_sz_1287_);
lean_dec(v_sz_1287_);
v_i_boxed_1292_ = lean_unbox_usize(v_i_1288_);
lean_dec(v_i_1288_);
v_res_1293_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45(v_ctx_1284_, v_backend_1285_, v_as_1286_, v_sz_boxed_1291_, v_i_boxed_1292_, v_b_1289_);
lean_dec_ref(v_as_1286_);
return v_res_1293_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53(lean_object* v_as_1294_, size_t v_sz_1295_, size_t v_i_1296_, lean_object* v_b_1297_){
_start:
{
uint8_t v___x_1299_; 
v___x_1299_ = lean_usize_dec_lt(v_i_1296_, v_sz_1295_);
if (v___x_1299_ == 0)
{
lean_object* v___x_1300_; lean_object* v___x_1301_; 
v___x_1300_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1300_, 0, v_b_1297_);
v___x_1301_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1301_, 0, v___x_1300_);
return v___x_1301_;
}
else
{
lean_object* v_fst_1302_; lean_object* v_snd_1303_; lean_object* v___x_1305_; uint8_t v_isShared_1306_; uint8_t v_isSharedCheck_1317_; 
v_fst_1302_ = lean_ctor_get(v_b_1297_, 0);
v_snd_1303_ = lean_ctor_get(v_b_1297_, 1);
v_isSharedCheck_1317_ = !lean_is_exclusive(v_b_1297_);
if (v_isSharedCheck_1317_ == 0)
{
v___x_1305_ = v_b_1297_;
v_isShared_1306_ = v_isSharedCheck_1317_;
goto v_resetjp_1304_;
}
else
{
lean_inc(v_snd_1303_);
lean_inc(v_fst_1302_);
lean_dec(v_b_1297_);
v___x_1305_ = lean_box(0);
v_isShared_1306_ = v_isSharedCheck_1317_;
goto v_resetjp_1304_;
}
v_resetjp_1304_:
{
lean_object* v_a_1307_; lean_object* v___x_1308_; lean_object* v___x_1309_; lean_object* v___x_1310_; lean_object* v___x_1312_; 
v_a_1307_ = lean_array_uget_borrowed(v_as_1294_, v_i_1296_);
v___x_1308_ = lean_box(0);
lean_inc_n(v_a_1307_, 2);
v___x_1309_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_1302_, v_a_1307_, v___x_1308_);
v___x_1310_ = lean_array_push(v_snd_1303_, v_a_1307_);
if (v_isShared_1306_ == 0)
{
lean_ctor_set(v___x_1305_, 1, v___x_1310_);
lean_ctor_set(v___x_1305_, 0, v___x_1309_);
v___x_1312_ = v___x_1305_;
goto v_reusejp_1311_;
}
else
{
lean_object* v_reuseFailAlloc_1316_; 
v_reuseFailAlloc_1316_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1316_, 0, v___x_1309_);
lean_ctor_set(v_reuseFailAlloc_1316_, 1, v___x_1310_);
v___x_1312_ = v_reuseFailAlloc_1316_;
goto v_reusejp_1311_;
}
v_reusejp_1311_:
{
size_t v___x_1313_; size_t v___x_1314_; 
v___x_1313_ = ((size_t)1ULL);
v___x_1314_ = lean_usize_add(v_i_1296_, v___x_1313_);
v_i_1296_ = v___x_1314_;
v_b_1297_ = v___x_1312_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53___boxed(lean_object* v_as_1318_, lean_object* v_sz_1319_, lean_object* v_i_1320_, lean_object* v_b_1321_, lean_object* v___y_1322_){
_start:
{
size_t v_sz_boxed_1323_; size_t v_i_boxed_1324_; lean_object* v_res_1325_; 
v_sz_boxed_1323_ = lean_unbox_usize(v_sz_1319_);
lean_dec(v_sz_1319_);
v_i_boxed_1324_ = lean_unbox_usize(v_i_1320_);
lean_dec(v_i_1320_);
v_res_1325_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53(v_as_1318_, v_sz_boxed_1323_, v_i_boxed_1324_, v_b_1321_);
lean_dec_ref(v_as_1318_);
return v_res_1325_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20(lean_object* v_a_1326_, lean_object* v_a_1327_){
_start:
{
if (lean_obj_tag(v_a_1326_) == 0)
{
lean_object* v___x_1328_; 
v___x_1328_ = lean_array_to_list(v_a_1327_);
return v___x_1328_;
}
else
{
lean_object* v_head_1329_; lean_object* v_tail_1330_; lean_object* v_module_1331_; lean_object* v___x_1332_; lean_object* v___x_1333_; lean_object* v___x_1334_; lean_object* v___x_1335_; lean_object* v___x_1336_; 
v_head_1329_ = lean_ctor_get(v_a_1326_, 0);
v_tail_1330_ = lean_ctor_get(v_a_1326_, 1);
v_module_1331_ = lean_ctor_get(v_head_1329_, 1);
v___x_1332_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_1333_ = lean_unsigned_to_nat(0u);
v___x_1334_ = lean_box(0);
v___x_1335_ = l_String_splitOnAux(v_module_1331_, v___x_1332_, v___x_1333_, v___x_1333_, v___x_1333_, v___x_1334_);
v___x_1336_ = l_List_head_x3f___redArg(v___x_1335_);
lean_dec(v___x_1335_);
if (lean_obj_tag(v___x_1336_) == 0)
{
v_a_1326_ = v_tail_1330_;
goto _start;
}
else
{
lean_object* v_val_1338_; lean_object* v___x_1339_; 
v_val_1338_ = lean_ctor_get(v___x_1336_, 0);
lean_inc(v_val_1338_);
lean_dec_ref_known(v___x_1336_, 1);
v___x_1339_ = lean_array_push(v_a_1327_, v_val_1338_);
v_a_1326_ = v_tail_1330_;
v_a_1327_ = v___x_1339_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20___boxed(lean_object* v_a_1341_, lean_object* v_a_1342_){
_start:
{
lean_object* v_res_1343_; 
v_res_1343_ = lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20(v_a_1341_, v_a_1342_);
lean_dec(v_a_1341_);
return v_res_1343_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(lean_object* v_as_1344_, size_t v_sz_1345_, size_t v_i_1346_, lean_object* v_b_1347_){
_start:
{
uint8_t v___x_1349_; 
v___x_1349_ = lean_usize_dec_lt(v_i_1346_, v_sz_1345_);
if (v___x_1349_ == 0)
{
lean_object* v___x_1350_; lean_object* v___x_1351_; 
v___x_1350_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1350_, 0, v_b_1347_);
v___x_1351_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1351_, 0, v___x_1350_);
return v___x_1351_;
}
else
{
lean_object* v___x_1352_; lean_object* v_a_1353_; lean_object* v___x_1354_; lean_object* v___x_1355_; 
v___x_1352_ = lean_box(0);
v_a_1353_ = lean_array_uget_borrowed(v_as_1344_, v_i_1346_);
lean_inc(v_a_1353_);
v___x_1354_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_Row_text(v_a_1353_);
v___x_1355_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_1354_);
if (lean_obj_tag(v___x_1355_) == 0)
{
size_t v___x_1356_; size_t v___x_1357_; 
lean_dec_ref_known(v___x_1355_, 1);
v___x_1356_ = ((size_t)1ULL);
v___x_1357_ = lean_usize_add(v_i_1346_, v___x_1356_);
v_i_1346_ = v___x_1357_;
v_b_1347_ = v___x_1352_;
goto _start;
}
else
{
lean_object* v_a_1359_; lean_object* v___x_1361_; uint8_t v_isShared_1362_; uint8_t v_isSharedCheck_1366_; 
v_a_1359_ = lean_ctor_get(v___x_1355_, 0);
v_isSharedCheck_1366_ = !lean_is_exclusive(v___x_1355_);
if (v_isSharedCheck_1366_ == 0)
{
v___x_1361_ = v___x_1355_;
v_isShared_1362_ = v_isSharedCheck_1366_;
goto v_resetjp_1360_;
}
else
{
lean_inc(v_a_1359_);
lean_dec(v___x_1355_);
v___x_1361_ = lean_box(0);
v_isShared_1362_ = v_isSharedCheck_1366_;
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
lean_object* v_reuseFailAlloc_1365_; 
v_reuseFailAlloc_1365_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1365_, 0, v_a_1359_);
v___x_1364_ = v_reuseFailAlloc_1365_;
goto v_reusejp_1363_;
}
v_reusejp_1363_:
{
return v___x_1364_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32___boxed(lean_object* v_as_1367_, lean_object* v_sz_1368_, lean_object* v_i_1369_, lean_object* v_b_1370_, lean_object* v___y_1371_){
_start:
{
size_t v_sz_boxed_1372_; size_t v_i_boxed_1373_; lean_object* v_res_1374_; 
v_sz_boxed_1372_ = lean_unbox_usize(v_sz_1368_);
lean_dec(v_sz_1368_);
v_i_boxed_1373_ = lean_unbox_usize(v_i_1369_);
lean_dec(v_i_1369_);
v_res_1374_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(v_as_1367_, v_sz_boxed_1372_, v_i_boxed_1373_, v_b_1370_);
lean_dec_ref(v_as_1367_);
return v_res_1374_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48(lean_object* v___x_1375_, lean_object* v___x_1376_, lean_object* v_as_1377_, size_t v_i_1378_, size_t v_stop_1379_){
_start:
{
uint8_t v___x_1380_; 
v___x_1380_ = lean_usize_dec_eq(v_i_1378_, v_stop_1379_);
if (v___x_1380_ == 0)
{
lean_object* v___x_1381_; lean_object* v_fst_1382_; uint8_t v___x_1383_; uint8_t v___x_1384_; 
v___x_1381_ = lean_array_uget_borrowed(v_as_1377_, v_i_1378_);
v_fst_1382_ = lean_ctor_get(v___x_1381_, 0);
v___x_1383_ = 1;
v___x_1384_ = lean_string_dec_eq(v_fst_1382_, v___x_1375_);
if (v___x_1384_ == 0)
{
return v___x_1383_;
}
else
{
lean_object* v___x_1385_; uint8_t v_foreign_1386_; 
v___x_1385_ = lean_unsigned_to_nat(0u);
v_foreign_1386_ = lean_nat_dec_eq(v___x_1376_, v___x_1385_);
if (v_foreign_1386_ == 0)
{
size_t v___x_1387_; size_t v___x_1388_; 
v___x_1387_ = ((size_t)1ULL);
v___x_1388_ = lean_usize_add(v_i_1378_, v___x_1387_);
v_i_1378_ = v___x_1388_;
goto _start;
}
else
{
return v___x_1383_;
}
}
}
else
{
uint8_t v___x_1390_; 
v___x_1390_ = 0;
return v___x_1390_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48___boxed(lean_object* v___x_1391_, lean_object* v___x_1392_, lean_object* v_as_1393_, lean_object* v_i_1394_, lean_object* v_stop_1395_){
_start:
{
size_t v_i_boxed_1396_; size_t v_stop_boxed_1397_; uint8_t v_res_1398_; lean_object* v_r_1399_; 
v_i_boxed_1396_ = lean_unbox_usize(v_i_1394_);
lean_dec(v_i_1394_);
v_stop_boxed_1397_ = lean_unbox_usize(v_stop_1395_);
lean_dec(v_stop_1395_);
v_res_1398_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48(v___x_1391_, v___x_1392_, v_as_1393_, v_i_boxed_1396_, v_stop_boxed_1397_);
lean_dec_ref(v_as_1393_);
lean_dec(v___x_1392_);
lean_dec_ref(v___x_1391_);
v_r_1399_ = lean_box(v_res_1398_);
return v_r_1399_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13(lean_object* v___x_1403_, lean_object* v___x_1404_, uint8_t v___x_1405_, lean_object* v___x_1406_, lean_object* v_a_1407_, uint8_t v___x_1408_, lean_object* v_as_1409_, size_t v_sz_1410_, size_t v_i_1411_, lean_object* v_b_1412_){
_start:
{
lean_object* v_a_1414_; uint8_t v___x_1418_; 
v___x_1418_ = lean_usize_dec_lt(v_i_1411_, v_sz_1410_);
if (v___x_1418_ == 0)
{
lean_inc_ref(v_b_1412_);
return v_b_1412_;
}
else
{
lean_object* v___x_1419_; lean_object* v___x_1420_; lean_object* v_a_1421_; uint8_t v___y_1432_; uint8_t v___x_1436_; 
v___x_1419_ = lean_box(0);
v___x_1420_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0));
v_a_1421_ = lean_array_uget_borrowed(v_as_1409_, v_i_1411_);
v___x_1436_ = lean_string_dec_eq(v_a_1421_, v___x_1404_);
if (v___x_1436_ == 0)
{
v___y_1432_ = v___x_1408_;
goto v___jp_1431_;
}
else
{
v___y_1432_ = v___x_1405_;
goto v___jp_1431_;
}
v___jp_1422_:
{
lean_object* v___x_1423_; lean_object* v___x_1424_; lean_object* v___x_1425_; 
lean_inc(v_a_1421_);
v___x_1423_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1423_, 0, v_a_1421_);
v___x_1424_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1424_, 0, v___x_1423_);
v___x_1425_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1425_, 0, v___x_1424_);
lean_ctor_set(v___x_1425_, 1, v___x_1419_);
return v___x_1425_;
}
v___jp_1426_:
{
lean_object* v___x_1427_; 
v___x_1427_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_1403_, v_a_1421_);
if (lean_obj_tag(v___x_1427_) == 0)
{
goto v___jp_1422_;
}
else
{
lean_object* v_val_1428_; lean_object* v_dependencies_1429_; uint8_t v___x_1430_; 
v_val_1428_ = lean_ctor_get(v___x_1427_, 0);
lean_inc(v_val_1428_);
lean_dec_ref_known(v___x_1427_, 1);
v_dependencies_1429_ = lean_ctor_get(v_val_1428_, 2);
lean_inc_ref(v_dependencies_1429_);
lean_dec(v_val_1428_);
v___x_1430_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_dependencies_1429_, v___x_1404_);
lean_dec_ref(v_dependencies_1429_);
if (v___x_1430_ == 0)
{
goto v___jp_1422_;
}
else
{
if (v___x_1405_ == 0)
{
v_a_1414_ = v___x_1420_;
goto v___jp_1413_;
}
else
{
goto v___jp_1422_;
}
}
}
}
v___jp_1431_:
{
if (v___y_1432_ == 0)
{
v_a_1414_ = v___x_1420_;
goto v___jp_1413_;
}
else
{
uint8_t v___x_1433_; 
v___x_1433_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1406_, v_a_1421_);
if (v___x_1433_ == 0)
{
lean_object* v_rejected_1434_; uint8_t v___x_1435_; 
v_rejected_1434_ = lean_ctor_get(v_a_1407_, 1);
v___x_1435_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_1434_, v_a_1421_);
if (v___x_1435_ == 0)
{
v_a_1414_ = v___x_1420_;
goto v___jp_1413_;
}
else
{
goto v___jp_1426_;
}
}
else
{
goto v___jp_1426_;
}
}
}
}
v___jp_1413_:
{
size_t v___x_1415_; size_t v___x_1416_; 
v___x_1415_ = ((size_t)1ULL);
v___x_1416_ = lean_usize_add(v_i_1411_, v___x_1415_);
v_i_1411_ = v___x_1416_;
v_b_1412_ = v_a_1414_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___boxed(lean_object* v___x_1437_, lean_object* v___x_1438_, lean_object* v___x_1439_, lean_object* v___x_1440_, lean_object* v_a_1441_, lean_object* v___x_1442_, lean_object* v_as_1443_, lean_object* v_sz_1444_, lean_object* v_i_1445_, lean_object* v_b_1446_){
_start:
{
uint8_t v___x_77982__boxed_1447_; uint8_t v___x_77985__boxed_1448_; size_t v_sz_boxed_1449_; size_t v_i_boxed_1450_; lean_object* v_res_1451_; 
v___x_77982__boxed_1447_ = lean_unbox(v___x_1439_);
v___x_77985__boxed_1448_ = lean_unbox(v___x_1442_);
v_sz_boxed_1449_ = lean_unbox_usize(v_sz_1444_);
lean_dec(v_sz_1444_);
v_i_boxed_1450_ = lean_unbox_usize(v_i_1445_);
lean_dec(v_i_1445_);
v_res_1451_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13(v___x_1437_, v___x_1438_, v___x_77982__boxed_1447_, v___x_1440_, v_a_1441_, v___x_77985__boxed_1448_, v_as_1443_, v_sz_boxed_1449_, v_i_boxed_1450_, v_b_1446_);
lean_dec_ref(v_b_1446_);
lean_dec_ref(v_as_1443_);
lean_dec_ref(v_a_1441_);
lean_dec_ref(v___x_1440_);
lean_dec_ref(v___x_1438_);
lean_dec_ref(v___x_1437_);
return v_res_1451_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11(lean_object* v___x_1452_, uint8_t v___x_1453_, lean_object* v___x_1454_, lean_object* v___x_1455_, lean_object* v_a_1456_, uint8_t v___x_1457_, lean_object* v_as_1458_, size_t v_sz_1459_, size_t v_i_1460_, lean_object* v_b_1461_){
_start:
{
lean_object* v_a_1463_; uint8_t v___x_1467_; 
v___x_1467_ = lean_usize_dec_lt(v_i_1460_, v_sz_1459_);
if (v___x_1467_ == 0)
{
lean_inc_ref(v_b_1461_);
return v_b_1461_;
}
else
{
lean_object* v___x_1468_; lean_object* v___x_1469_; lean_object* v_a_1470_; uint8_t v___y_1481_; uint8_t v___x_1485_; 
v___x_1468_ = lean_box(0);
v___x_1469_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0));
v_a_1470_ = lean_array_uget_borrowed(v_as_1458_, v_i_1460_);
v___x_1485_ = lean_string_dec_eq(v_a_1470_, v___x_1454_);
if (v___x_1485_ == 0)
{
v___y_1481_ = v___x_1457_;
goto v___jp_1480_;
}
else
{
v___y_1481_ = v___x_1453_;
goto v___jp_1480_;
}
v___jp_1471_:
{
lean_object* v___x_1472_; lean_object* v___x_1473_; lean_object* v___x_1474_; 
lean_inc(v_a_1470_);
v___x_1472_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1472_, 0, v_a_1470_);
v___x_1473_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1473_, 0, v___x_1472_);
v___x_1474_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1474_, 0, v___x_1473_);
lean_ctor_set(v___x_1474_, 1, v___x_1468_);
return v___x_1474_;
}
v___jp_1475_:
{
lean_object* v___x_1476_; 
v___x_1476_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_1452_, v_a_1470_);
if (lean_obj_tag(v___x_1476_) == 0)
{
goto v___jp_1471_;
}
else
{
lean_object* v_val_1477_; lean_object* v_dependencies_1478_; uint8_t v___x_1479_; 
v_val_1477_ = lean_ctor_get(v___x_1476_, 0);
lean_inc(v_val_1477_);
lean_dec_ref_known(v___x_1476_, 1);
v_dependencies_1478_ = lean_ctor_get(v_val_1477_, 2);
lean_inc_ref(v_dependencies_1478_);
lean_dec(v_val_1477_);
v___x_1479_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_dependencies_1478_, v___x_1454_);
lean_dec_ref(v_dependencies_1478_);
if (v___x_1479_ == 0)
{
goto v___jp_1471_;
}
else
{
if (v___x_1453_ == 0)
{
v_a_1463_ = v___x_1469_;
goto v___jp_1462_;
}
else
{
goto v___jp_1471_;
}
}
}
}
v___jp_1480_:
{
if (v___y_1481_ == 0)
{
v_a_1463_ = v___x_1469_;
goto v___jp_1462_;
}
else
{
uint8_t v___x_1482_; 
v___x_1482_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1455_, v_a_1470_);
if (v___x_1482_ == 0)
{
lean_object* v_rejected_1483_; uint8_t v___x_1484_; 
v_rejected_1483_ = lean_ctor_get(v_a_1456_, 1);
v___x_1484_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_1483_, v_a_1470_);
if (v___x_1484_ == 0)
{
v_a_1463_ = v___x_1469_;
goto v___jp_1462_;
}
else
{
goto v___jp_1475_;
}
}
else
{
goto v___jp_1475_;
}
}
}
}
v___jp_1462_:
{
size_t v___x_1464_; size_t v___x_1465_; lean_object* v___x_1466_; 
v___x_1464_ = ((size_t)1ULL);
v___x_1465_ = lean_usize_add(v_i_1460_, v___x_1464_);
v___x_1466_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13(v___x_1452_, v___x_1454_, v___x_1453_, v___x_1455_, v_a_1456_, v___x_1457_, v_as_1458_, v_sz_1459_, v___x_1465_, v_a_1463_);
return v___x_1466_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11___boxed(lean_object* v___x_1486_, lean_object* v___x_1487_, lean_object* v___x_1488_, lean_object* v___x_1489_, lean_object* v_a_1490_, lean_object* v___x_1491_, lean_object* v_as_1492_, lean_object* v_sz_1493_, lean_object* v_i_1494_, lean_object* v_b_1495_){
_start:
{
uint8_t v___x_78047__boxed_1496_; uint8_t v___x_78051__boxed_1497_; size_t v_sz_boxed_1498_; size_t v_i_boxed_1499_; lean_object* v_res_1500_; 
v___x_78047__boxed_1496_ = lean_unbox(v___x_1487_);
v___x_78051__boxed_1497_ = lean_unbox(v___x_1491_);
v_sz_boxed_1498_ = lean_unbox_usize(v_sz_1493_);
lean_dec(v_sz_1493_);
v_i_boxed_1499_ = lean_unbox_usize(v_i_1494_);
lean_dec(v_i_1494_);
v_res_1500_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11(v___x_1486_, v___x_78047__boxed_1496_, v___x_1488_, v___x_1489_, v_a_1490_, v___x_78051__boxed_1497_, v_as_1492_, v_sz_boxed_1498_, v_i_boxed_1499_, v_b_1495_);
lean_dec_ref(v_b_1495_);
lean_dec_ref(v_as_1492_);
lean_dec_ref(v_a_1490_);
lean_dec_ref(v___x_1489_);
lean_dec_ref(v___x_1488_);
lean_dec_ref(v___x_1486_);
return v_res_1500_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12(lean_object* v___x_1503_, lean_object* v_a_1504_, lean_object* v___x_1505_, uint8_t v___x_1506_, lean_object* v_as_1507_, size_t v_sz_1508_, size_t v_i_1509_, lean_object* v_b_1510_){
_start:
{
lean_object* v_a_1513_; uint8_t v_grew_1517_; 
v_grew_1517_ = lean_usize_dec_lt(v_i_1509_, v_sz_1508_);
if (v_grew_1517_ == 0)
{
lean_object* v___x_1518_; lean_object* v___x_1519_; 
v___x_1518_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1518_, 0, v_b_1510_);
v___x_1519_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1519_, 0, v___x_1518_);
return v___x_1519_;
}
else
{
lean_object* v_fst_1520_; lean_object* v_snd_1521_; lean_object* v___x_1523_; uint8_t v_isShared_1524_; uint8_t v_isSharedCheck_1565_; 
v_fst_1520_ = lean_ctor_get(v_b_1510_, 0);
v_snd_1521_ = lean_ctor_get(v_b_1510_, 1);
v_isSharedCheck_1565_ = !lean_is_exclusive(v_b_1510_);
if (v_isSharedCheck_1565_ == 0)
{
v___x_1523_ = v_b_1510_;
v_isShared_1524_ = v_isSharedCheck_1565_;
goto v_resetjp_1522_;
}
else
{
lean_inc(v_snd_1521_);
lean_inc(v_fst_1520_);
lean_dec(v_b_1510_);
v___x_1523_ = lean_box(0);
v_isShared_1524_ = v_isSharedCheck_1565_;
goto v_resetjp_1522_;
}
v_resetjp_1522_:
{
lean_object* v_a_1525_; lean_object* v_id_1526_; lean_object* v_dependencies_1527_; uint8_t v___x_1528_; 
v_a_1525_ = lean_array_uget_borrowed(v_as_1507_, v_i_1509_);
v_id_1526_ = lean_ctor_get(v_a_1525_, 0);
v_dependencies_1527_ = lean_ctor_get(v_a_1525_, 2);
v___x_1528_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_fst_1520_, v_id_1526_);
if (v___x_1528_ == 0)
{
lean_object* v___x_1529_; 
v___x_1529_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_1503_, v_id_1526_);
if (lean_obj_tag(v___x_1529_) == 1)
{
lean_object* v_val_1530_; lean_object* v_val_1532_; lean_object* v___x_1548_; size_t v_sz_1549_; size_t v___x_1550_; lean_object* v___x_1551_; lean_object* v_fst_1552_; 
v_val_1530_ = lean_ctor_get(v___x_1529_, 0);
lean_inc(v_val_1530_);
lean_dec_ref_known(v___x_1529_, 1);
v___x_1548_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11_spec__13___closed__0));
v_sz_1549_ = lean_array_size(v_dependencies_1527_);
v___x_1550_ = ((size_t)0ULL);
v___x_1551_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__11(v___x_1505_, v___x_1528_, v_id_1526_, v_fst_1520_, v_a_1504_, v___x_1506_, v_dependencies_1527_, v_sz_1549_, v___x_1550_, v___x_1548_);
v_fst_1552_ = lean_ctor_get(v___x_1551_, 0);
lean_inc(v_fst_1552_);
lean_dec_ref(v___x_1551_);
if (lean_obj_tag(v_fst_1552_) == 0)
{
goto v___jp_1543_;
}
else
{
lean_object* v_val_1553_; 
v_val_1553_ = lean_ctor_get(v_fst_1552_, 0);
lean_inc(v_val_1553_);
lean_dec_ref_known(v_fst_1552_, 1);
if (lean_obj_tag(v_val_1553_) == 0)
{
goto v___jp_1543_;
}
else
{
lean_object* v_val_1554_; lean_object* v___x_1555_; lean_object* v___x_1556_; lean_object* v___x_1557_; lean_object* v___x_1558_; 
lean_dec(v_snd_1521_);
v_val_1554_ = lean_ctor_get(v_val_1553_, 0);
lean_inc(v_val_1554_);
lean_dec_ref_known(v_val_1553_, 1);
v___x_1555_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__0));
v___x_1556_ = lean_string_append(v___x_1555_, v_val_1554_);
lean_dec(v_val_1554_);
v___x_1557_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___closed__1));
v___x_1558_ = lean_string_append(v___x_1556_, v___x_1557_);
v_val_1532_ = v___x_1558_;
goto v___jp_1531_;
}
}
v___jp_1531_:
{
lean_object* v_origin_1533_; lean_object* v_file_1534_; lean_object* v_line_1535_; lean_object* v_column_1536_; lean_object* v___x_1537_; lean_object* v___x_1538_; lean_object* v___x_1539_; lean_object* v___x_1541_; 
v_origin_1533_ = lean_ctor_get(v_val_1530_, 3);
lean_inc_ref(v_origin_1533_);
lean_dec(v_val_1530_);
v_file_1534_ = lean_ctor_get(v_origin_1533_, 0);
lean_inc_ref(v_file_1534_);
v_line_1535_ = lean_ctor_get(v_origin_1533_, 1);
lean_inc(v_line_1535_);
v_column_1536_ = lean_ctor_get(v_origin_1533_, 2);
lean_inc(v_column_1536_);
lean_dec_ref(v_origin_1533_);
v___x_1537_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_1537_, 0, v_file_1534_);
lean_ctor_set(v___x_1537_, 1, v_line_1535_);
lean_ctor_set(v___x_1537_, 2, v_column_1536_);
lean_ctor_set(v___x_1537_, 3, v_val_1532_);
lean_inc_ref(v_id_1526_);
v___x_1538_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_fst_1520_, v_id_1526_, v___x_1537_);
v___x_1539_ = lean_box(v_grew_1517_);
if (v_isShared_1524_ == 0)
{
lean_ctor_set(v___x_1523_, 1, v___x_1539_);
lean_ctor_set(v___x_1523_, 0, v___x_1538_);
v___x_1541_ = v___x_1523_;
goto v_reusejp_1540_;
}
else
{
lean_object* v_reuseFailAlloc_1542_; 
v_reuseFailAlloc_1542_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1542_, 0, v___x_1538_);
lean_ctor_set(v_reuseFailAlloc_1542_, 1, v___x_1539_);
v___x_1541_ = v_reuseFailAlloc_1542_;
goto v_reusejp_1540_;
}
v_reusejp_1540_:
{
v_a_1513_ = v___x_1541_;
goto v___jp_1512_;
}
}
v___jp_1543_:
{
lean_object* v_rejected_1544_; lean_object* v___x_1545_; 
v_rejected_1544_ = lean_ctor_get(v_a_1504_, 1);
v___x_1545_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v_rejected_1544_, v_id_1526_);
if (lean_obj_tag(v___x_1545_) == 1)
{
lean_object* v_val_1546_; 
lean_dec(v_snd_1521_);
v_val_1546_ = lean_ctor_get(v___x_1545_, 0);
lean_inc(v_val_1546_);
lean_dec_ref_known(v___x_1545_, 1);
v_val_1532_ = v_val_1546_;
goto v___jp_1531_;
}
else
{
lean_object* v___x_1547_; 
lean_dec(v___x_1545_);
lean_dec(v_val_1530_);
lean_del_object(v___x_1523_);
v___x_1547_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1547_, 0, v_fst_1520_);
lean_ctor_set(v___x_1547_, 1, v_snd_1521_);
v_a_1513_ = v___x_1547_;
goto v___jp_1512_;
}
}
}
else
{
lean_object* v___x_1560_; 
lean_dec(v___x_1529_);
if (v_isShared_1524_ == 0)
{
v___x_1560_ = v___x_1523_;
goto v_reusejp_1559_;
}
else
{
lean_object* v_reuseFailAlloc_1561_; 
v_reuseFailAlloc_1561_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1561_, 0, v_fst_1520_);
lean_ctor_set(v_reuseFailAlloc_1561_, 1, v_snd_1521_);
v___x_1560_ = v_reuseFailAlloc_1561_;
goto v_reusejp_1559_;
}
v_reusejp_1559_:
{
v_a_1513_ = v___x_1560_;
goto v___jp_1512_;
}
}
}
else
{
lean_object* v___x_1563_; 
if (v_isShared_1524_ == 0)
{
v___x_1563_ = v___x_1523_;
goto v_reusejp_1562_;
}
else
{
lean_object* v_reuseFailAlloc_1564_; 
v_reuseFailAlloc_1564_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1564_, 0, v_fst_1520_);
lean_ctor_set(v_reuseFailAlloc_1564_, 1, v_snd_1521_);
v___x_1563_ = v_reuseFailAlloc_1564_;
goto v_reusejp_1562_;
}
v_reusejp_1562_:
{
v_a_1513_ = v___x_1563_;
goto v___jp_1512_;
}
}
}
}
v___jp_1512_:
{
size_t v___x_1514_; size_t v___x_1515_; 
v___x_1514_ = ((size_t)1ULL);
v___x_1515_ = lean_usize_add(v_i_1509_, v___x_1514_);
v_i_1509_ = v___x_1515_;
v_b_1510_ = v_a_1513_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12___boxed(lean_object* v___x_1566_, lean_object* v_a_1567_, lean_object* v___x_1568_, lean_object* v___x_1569_, lean_object* v_as_1570_, lean_object* v_sz_1571_, lean_object* v_i_1572_, lean_object* v_b_1573_, lean_object* v___y_1574_){
_start:
{
uint8_t v___x_78117__boxed_1575_; size_t v_sz_boxed_1576_; size_t v_i_boxed_1577_; lean_object* v_res_1578_; 
v___x_78117__boxed_1575_ = lean_unbox(v___x_1569_);
v_sz_boxed_1576_ = lean_unbox_usize(v_sz_1571_);
lean_dec(v_sz_1571_);
v_i_boxed_1577_ = lean_unbox_usize(v_i_1572_);
lean_dec(v_i_1572_);
v_res_1578_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12(v___x_1566_, v_a_1567_, v___x_1568_, v___x_78117__boxed_1575_, v_as_1570_, v_sz_boxed_1576_, v_i_boxed_1577_, v_b_1573_);
lean_dec_ref(v_as_1570_);
lean_dec_ref(v___x_1568_);
lean_dec_ref(v_a_1567_);
lean_dec_ref(v___x_1566_);
return v_res_1578_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg(lean_object* v___x_1579_, lean_object* v___x_1580_, lean_object* v___x_1581_, lean_object* v_a_1582_, lean_object* v___x_1583_, lean_object* v_a_1584_){
_start:
{
lean_object* v_snd_1586_; uint8_t v___x_1587_; 
v_snd_1586_ = lean_ctor_get(v_a_1584_, 1);
lean_inc(v_snd_1586_);
v___x_1587_ = lean_unbox(v_snd_1586_);
if (v___x_1587_ == 0)
{
lean_object* v_fst_1588_; lean_object* v___x_1590_; uint8_t v_isShared_1591_; uint8_t v_isSharedCheck_1597_; 
v_fst_1588_ = lean_ctor_get(v_a_1584_, 0);
v_isSharedCheck_1597_ = !lean_is_exclusive(v_a_1584_);
if (v_isSharedCheck_1597_ == 0)
{
lean_object* v_unused_1598_; 
v_unused_1598_ = lean_ctor_get(v_a_1584_, 1);
lean_dec(v_unused_1598_);
v___x_1590_ = v_a_1584_;
v_isShared_1591_ = v_isSharedCheck_1597_;
goto v_resetjp_1589_;
}
else
{
lean_inc(v_fst_1588_);
lean_dec(v_a_1584_);
v___x_1590_ = lean_box(0);
v_isShared_1591_ = v_isSharedCheck_1597_;
goto v_resetjp_1589_;
}
v_resetjp_1589_:
{
lean_object* v___x_1593_; 
if (v_isShared_1591_ == 0)
{
v___x_1593_ = v___x_1590_;
goto v_reusejp_1592_;
}
else
{
lean_object* v_reuseFailAlloc_1596_; 
v_reuseFailAlloc_1596_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1596_, 0, v_fst_1588_);
lean_ctor_set(v_reuseFailAlloc_1596_, 1, v_snd_1586_);
v___x_1593_ = v_reuseFailAlloc_1596_;
goto v_reusejp_1592_;
}
v_reusejp_1592_:
{
lean_object* v___x_1594_; lean_object* v___x_1595_; 
v___x_1594_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1594_, 0, v___x_1593_);
v___x_1595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1595_, 0, v___x_1594_);
return v___x_1595_;
}
}
}
else
{
lean_object* v_fst_1599_; lean_object* v___x_1601_; uint8_t v_isShared_1602_; uint8_t v_isSharedCheck_1625_; 
v_fst_1599_ = lean_ctor_get(v_a_1584_, 0);
v_isSharedCheck_1625_ = !lean_is_exclusive(v_a_1584_);
if (v_isSharedCheck_1625_ == 0)
{
lean_object* v_unused_1626_; 
v_unused_1626_ = lean_ctor_get(v_a_1584_, 1);
lean_dec(v_unused_1626_);
v___x_1601_ = v_a_1584_;
v_isShared_1602_ = v_isSharedCheck_1625_;
goto v_resetjp_1600_;
}
else
{
lean_inc(v_fst_1599_);
lean_dec(v_a_1584_);
v___x_1601_ = lean_box(0);
v_isShared_1602_ = v_isSharedCheck_1625_;
goto v_resetjp_1600_;
}
v_resetjp_1600_:
{
lean_object* v___x_1603_; uint8_t v_foreign_1604_; lean_object* v___x_1605_; lean_object* v___x_1607_; 
v___x_1603_ = lean_unsigned_to_nat(0u);
v_foreign_1604_ = lean_nat_dec_eq(v___x_1579_, v___x_1603_);
v___x_1605_ = lean_box(v_foreign_1604_);
if (v_isShared_1602_ == 0)
{
lean_ctor_set(v___x_1601_, 1, v___x_1605_);
v___x_1607_ = v___x_1601_;
goto v_reusejp_1606_;
}
else
{
lean_object* v_reuseFailAlloc_1624_; 
v_reuseFailAlloc_1624_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1624_, 0, v_fst_1599_);
lean_ctor_set(v_reuseFailAlloc_1624_, 1, v___x_1605_);
v___x_1607_ = v_reuseFailAlloc_1624_;
goto v_reusejp_1606_;
}
v_reusejp_1606_:
{
size_t v_sz_1608_; size_t v___x_1609_; uint8_t v___x_1610_; lean_object* v___x_1611_; 
v_sz_1608_ = lean_array_size(v___x_1580_);
v___x_1609_ = ((size_t)0ULL);
v___x_1610_ = lean_unbox(v_snd_1586_);
lean_dec(v_snd_1586_);
v___x_1611_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12(v___x_1581_, v_a_1582_, v___x_1583_, v___x_1610_, v___x_1580_, v_sz_1608_, v___x_1609_, v___x_1607_);
if (lean_obj_tag(v___x_1611_) == 0)
{
lean_object* v_a_1612_; 
v_a_1612_ = lean_ctor_get(v___x_1611_, 0);
lean_inc(v_a_1612_);
if (lean_obj_tag(v_a_1612_) == 0)
{
lean_dec_ref_known(v_a_1612_, 1);
return v___x_1611_;
}
else
{
lean_object* v_a_1613_; lean_object* v_fst_1614_; lean_object* v_snd_1615_; lean_object* v___x_1617_; uint8_t v_isShared_1618_; uint8_t v_isSharedCheck_1623_; 
lean_dec_ref_known(v___x_1611_, 1);
v_a_1613_ = lean_ctor_get(v_a_1612_, 0);
lean_inc(v_a_1613_);
lean_dec_ref_known(v_a_1612_, 1);
v_fst_1614_ = lean_ctor_get(v_a_1613_, 0);
v_snd_1615_ = lean_ctor_get(v_a_1613_, 1);
v_isSharedCheck_1623_ = !lean_is_exclusive(v_a_1613_);
if (v_isSharedCheck_1623_ == 0)
{
v___x_1617_ = v_a_1613_;
v_isShared_1618_ = v_isSharedCheck_1623_;
goto v_resetjp_1616_;
}
else
{
lean_inc(v_snd_1615_);
lean_inc(v_fst_1614_);
lean_dec(v_a_1613_);
v___x_1617_ = lean_box(0);
v_isShared_1618_ = v_isSharedCheck_1623_;
goto v_resetjp_1616_;
}
v_resetjp_1616_:
{
lean_object* v___x_1620_; 
if (v_isShared_1618_ == 0)
{
v___x_1620_ = v___x_1617_;
goto v_reusejp_1619_;
}
else
{
lean_object* v_reuseFailAlloc_1622_; 
v_reuseFailAlloc_1622_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1622_, 0, v_fst_1614_);
lean_ctor_set(v_reuseFailAlloc_1622_, 1, v_snd_1615_);
v___x_1620_ = v_reuseFailAlloc_1622_;
goto v_reusejp_1619_;
}
v_reusejp_1619_:
{
v_a_1584_ = v___x_1620_;
goto _start;
}
}
}
}
else
{
return v___x_1611_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg___boxed(lean_object* v___x_1627_, lean_object* v___x_1628_, lean_object* v___x_1629_, lean_object* v_a_1630_, lean_object* v___x_1631_, lean_object* v_a_1632_, lean_object* v___y_1633_){
_start:
{
lean_object* v_res_1634_; 
v_res_1634_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg(v___x_1627_, v___x_1628_, v___x_1629_, v_a_1630_, v___x_1631_, v_a_1632_);
lean_dec_ref(v___x_1631_);
lean_dec_ref(v_a_1630_);
lean_dec_ref(v___x_1629_);
lean_dec_ref(v___x_1628_);
lean_dec(v___x_1627_);
return v_res_1634_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg(lean_object* v___x_1635_, lean_object* v_a_1636_, lean_object* v___x_1637_, lean_object* v___x_1638_, lean_object* v___x_1639_, lean_object* v_a_1640_){
_start:
{
lean_object* v_snd_1642_; uint8_t v___x_1643_; 
v_snd_1642_ = lean_ctor_get(v_a_1640_, 1);
lean_inc(v_snd_1642_);
v___x_1643_ = lean_unbox(v_snd_1642_);
if (v___x_1643_ == 0)
{
lean_object* v_fst_1644_; lean_object* v___x_1646_; uint8_t v_isShared_1647_; uint8_t v_isSharedCheck_1653_; 
v_fst_1644_ = lean_ctor_get(v_a_1640_, 0);
v_isSharedCheck_1653_ = !lean_is_exclusive(v_a_1640_);
if (v_isSharedCheck_1653_ == 0)
{
lean_object* v_unused_1654_; 
v_unused_1654_ = lean_ctor_get(v_a_1640_, 1);
lean_dec(v_unused_1654_);
v___x_1646_ = v_a_1640_;
v_isShared_1647_ = v_isSharedCheck_1653_;
goto v_resetjp_1645_;
}
else
{
lean_inc(v_fst_1644_);
lean_dec(v_a_1640_);
v___x_1646_ = lean_box(0);
v_isShared_1647_ = v_isSharedCheck_1653_;
goto v_resetjp_1645_;
}
v_resetjp_1645_:
{
lean_object* v___x_1649_; 
if (v_isShared_1647_ == 0)
{
v___x_1649_ = v___x_1646_;
goto v_reusejp_1648_;
}
else
{
lean_object* v_reuseFailAlloc_1652_; 
v_reuseFailAlloc_1652_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1652_, 0, v_fst_1644_);
lean_ctor_set(v_reuseFailAlloc_1652_, 1, v_snd_1642_);
v___x_1649_ = v_reuseFailAlloc_1652_;
goto v_reusejp_1648_;
}
v_reusejp_1648_:
{
lean_object* v___x_1650_; lean_object* v___x_1651_; 
v___x_1650_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1650_, 0, v___x_1649_);
v___x_1651_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1651_, 0, v___x_1650_);
return v___x_1651_;
}
}
}
else
{
lean_object* v_fst_1655_; lean_object* v___x_1657_; uint8_t v_isShared_1658_; uint8_t v_isSharedCheck_1681_; 
v_fst_1655_ = lean_ctor_get(v_a_1640_, 0);
v_isSharedCheck_1681_ = !lean_is_exclusive(v_a_1640_);
if (v_isSharedCheck_1681_ == 0)
{
lean_object* v_unused_1682_; 
v_unused_1682_ = lean_ctor_get(v_a_1640_, 1);
lean_dec(v_unused_1682_);
v___x_1657_ = v_a_1640_;
v_isShared_1658_ = v_isSharedCheck_1681_;
goto v_resetjp_1656_;
}
else
{
lean_inc(v_fst_1655_);
lean_dec(v_a_1640_);
v___x_1657_ = lean_box(0);
v_isShared_1658_ = v_isSharedCheck_1681_;
goto v_resetjp_1656_;
}
v_resetjp_1656_:
{
lean_object* v___x_1659_; uint8_t v_foreign_1660_; lean_object* v___x_1661_; lean_object* v___x_1663_; 
v___x_1659_ = lean_unsigned_to_nat(0u);
v_foreign_1660_ = lean_nat_dec_eq(v___x_1638_, v___x_1659_);
v___x_1661_ = lean_box(v_foreign_1660_);
if (v_isShared_1658_ == 0)
{
lean_ctor_set(v___x_1657_, 1, v___x_1661_);
v___x_1663_ = v___x_1657_;
goto v_reusejp_1662_;
}
else
{
lean_object* v_reuseFailAlloc_1680_; 
v_reuseFailAlloc_1680_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1680_, 0, v_fst_1655_);
lean_ctor_set(v_reuseFailAlloc_1680_, 1, v___x_1661_);
v___x_1663_ = v_reuseFailAlloc_1680_;
goto v_reusejp_1662_;
}
v_reusejp_1662_:
{
size_t v_sz_1664_; size_t v___x_1665_; uint8_t v___x_1666_; lean_object* v___x_1667_; 
v_sz_1664_ = lean_array_size(v___x_1639_);
v___x_1665_ = ((size_t)0ULL);
v___x_1666_ = lean_unbox(v_snd_1642_);
lean_dec(v_snd_1642_);
v___x_1667_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__12(v___x_1635_, v_a_1636_, v___x_1637_, v___x_1666_, v___x_1639_, v_sz_1664_, v___x_1665_, v___x_1663_);
if (lean_obj_tag(v___x_1667_) == 0)
{
lean_object* v_a_1668_; 
v_a_1668_ = lean_ctor_get(v___x_1667_, 0);
lean_inc(v_a_1668_);
if (lean_obj_tag(v_a_1668_) == 0)
{
lean_dec_ref_known(v_a_1668_, 1);
return v___x_1667_;
}
else
{
lean_object* v_a_1669_; lean_object* v_fst_1670_; lean_object* v_snd_1671_; lean_object* v___x_1673_; uint8_t v_isShared_1674_; uint8_t v_isSharedCheck_1679_; 
lean_dec_ref_known(v___x_1667_, 1);
v_a_1669_ = lean_ctor_get(v_a_1668_, 0);
lean_inc(v_a_1669_);
lean_dec_ref_known(v_a_1668_, 1);
v_fst_1670_ = lean_ctor_get(v_a_1669_, 0);
v_snd_1671_ = lean_ctor_get(v_a_1669_, 1);
v_isSharedCheck_1679_ = !lean_is_exclusive(v_a_1669_);
if (v_isSharedCheck_1679_ == 0)
{
v___x_1673_ = v_a_1669_;
v_isShared_1674_ = v_isSharedCheck_1679_;
goto v_resetjp_1672_;
}
else
{
lean_inc(v_snd_1671_);
lean_inc(v_fst_1670_);
lean_dec(v_a_1669_);
v___x_1673_ = lean_box(0);
v_isShared_1674_ = v_isSharedCheck_1679_;
goto v_resetjp_1672_;
}
v_resetjp_1672_:
{
lean_object* v___x_1676_; 
if (v_isShared_1674_ == 0)
{
v___x_1676_ = v___x_1673_;
goto v_reusejp_1675_;
}
else
{
lean_object* v_reuseFailAlloc_1678_; 
v_reuseFailAlloc_1678_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1678_, 0, v_fst_1670_);
lean_ctor_set(v_reuseFailAlloc_1678_, 1, v_snd_1671_);
v___x_1676_ = v_reuseFailAlloc_1678_;
goto v_reusejp_1675_;
}
v_reusejp_1675_:
{
lean_object* v___x_1677_; 
v___x_1677_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg(v___x_1638_, v___x_1639_, v___x_1635_, v_a_1636_, v___x_1637_, v___x_1676_);
return v___x_1677_;
}
}
}
}
else
{
return v___x_1667_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg___boxed(lean_object* v___x_1683_, lean_object* v_a_1684_, lean_object* v___x_1685_, lean_object* v___x_1686_, lean_object* v___x_1687_, lean_object* v_a_1688_, lean_object* v___y_1689_){
_start:
{
lean_object* v_res_1690_; 
v_res_1690_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg(v___x_1683_, v_a_1684_, v___x_1685_, v___x_1686_, v___x_1687_, v_a_1688_);
lean_dec_ref(v___x_1687_);
lean_dec(v___x_1686_);
lean_dec_ref(v___x_1685_);
lean_dec_ref(v_a_1684_);
lean_dec_ref(v___x_1683_);
return v_res_1690_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16(lean_object* v___x_1692_, lean_object* v_as_1693_, size_t v_sz_1694_, size_t v_i_1695_, lean_object* v_b_1696_){
_start:
{
lean_object* v_a_1699_; uint8_t v___x_1703_; 
v___x_1703_ = lean_usize_dec_lt(v_i_1695_, v_sz_1694_);
if (v___x_1703_ == 0)
{
lean_object* v___x_1704_; lean_object* v___x_1705_; 
v___x_1704_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1704_, 0, v_b_1696_);
v___x_1705_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1705_, 0, v___x_1704_);
return v___x_1705_;
}
else
{
lean_object* v_a_1706_; lean_object* v_id_1707_; lean_object* v_origin_1708_; lean_object* v___x_1709_; 
v_a_1706_ = lean_array_uget_borrowed(v_as_1693_, v_i_1695_);
v_id_1707_ = lean_ctor_get(v_a_1706_, 0);
v_origin_1708_ = lean_ctor_get(v_a_1706_, 3);
v___x_1709_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_1692_, v_id_1707_);
if (lean_obj_tag(v___x_1709_) == 0)
{
lean_object* v_file_1710_; lean_object* v_line_1711_; lean_object* v_column_1712_; lean_object* v___x_1713_; lean_object* v___x_1714_; lean_object* v___x_1715_; 
v_file_1710_ = lean_ctor_get(v_origin_1708_, 0);
v_line_1711_ = lean_ctor_get(v_origin_1708_, 1);
v_column_1712_ = lean_ctor_get(v_origin_1708_, 2);
v___x_1713_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___closed__0));
lean_inc(v_column_1712_);
lean_inc(v_line_1711_);
lean_inc_ref(v_file_1710_);
v___x_1714_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_1714_, 0, v_file_1710_);
lean_ctor_set(v___x_1714_, 1, v_line_1711_);
lean_ctor_set(v___x_1714_, 2, v_column_1712_);
lean_ctor_set(v___x_1714_, 3, v___x_1713_);
lean_inc_ref(v_id_1707_);
v___x_1715_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_b_1696_, v_id_1707_, v___x_1714_);
v_a_1699_ = v___x_1715_;
goto v___jp_1698_;
}
else
{
lean_object* v_val_1716_; lean_object* v_error_1717_; 
v_val_1716_ = lean_ctor_get(v___x_1709_, 0);
lean_inc(v_val_1716_);
lean_dec_ref_known(v___x_1709_, 1);
v_error_1717_ = lean_ctor_get(v_val_1716_, 4);
lean_inc(v_error_1717_);
lean_dec(v_val_1716_);
if (lean_obj_tag(v_error_1717_) == 1)
{
lean_object* v_val_1718_; lean_object* v___x_1719_; 
v_val_1718_ = lean_ctor_get(v_error_1717_, 0);
lean_inc(v_val_1718_);
lean_dec_ref_known(v_error_1717_, 1);
lean_inc_ref(v_id_1707_);
v___x_1719_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_b_1696_, v_id_1707_, v_val_1718_);
v_a_1699_ = v___x_1719_;
goto v___jp_1698_;
}
else
{
lean_dec(v_error_1717_);
v_a_1699_ = v_b_1696_;
goto v___jp_1698_;
}
}
}
v___jp_1698_:
{
size_t v___x_1700_; size_t v___x_1701_; 
v___x_1700_ = ((size_t)1ULL);
v___x_1701_ = lean_usize_add(v_i_1695_, v___x_1700_);
v_i_1695_ = v___x_1701_;
v_b_1696_ = v_a_1699_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16___boxed(lean_object* v___x_1720_, lean_object* v_as_1721_, lean_object* v_sz_1722_, lean_object* v_i_1723_, lean_object* v_b_1724_, lean_object* v___y_1725_){
_start:
{
size_t v_sz_boxed_1726_; size_t v_i_boxed_1727_; lean_object* v_res_1728_; 
v_sz_boxed_1726_ = lean_unbox_usize(v_sz_1722_);
lean_dec(v_sz_1722_);
v_i_boxed_1727_ = lean_unbox_usize(v_i_1723_);
lean_dec(v_i_1723_);
v_res_1728_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16(v___x_1720_, v_as_1721_, v_sz_boxed_1726_, v_i_boxed_1727_, v_b_1724_);
lean_dec_ref(v_as_1721_);
lean_dec_ref(v___x_1720_);
return v_res_1728_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4(lean_object* v_backend_1729_, lean_object* v_as_1730_, size_t v_i_1731_, size_t v_stop_1732_, lean_object* v_b_1733_){
_start:
{
lean_object* v___y_1735_; uint8_t v___x_1739_; 
v___x_1739_ = lean_usize_dec_eq(v_i_1731_, v_stop_1732_);
if (v___x_1739_ == 0)
{
lean_object* v___x_1740_; lean_object* v_path_1741_; lean_object* v___x_1742_; lean_object* v___x_1743_; lean_object* v___x_1744_; lean_object* v___x_1745_; lean_object* v___x_1746_; lean_object* v___x_1747_; 
v___x_1740_ = lean_array_uget_borrowed(v_as_1730_, v_i_1731_);
v_path_1741_ = lean_ctor_get(v___x_1740_, 1);
lean_inc_ref(v_path_1741_);
lean_inc_ref(v_backend_1729_);
v___x_1742_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_1729_, v_path_1741_);
v___x_1743_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__0));
v___x_1744_ = lean_unsigned_to_nat(0u);
v___x_1745_ = lean_box(0);
v___x_1746_ = l_String_splitOnAux(v___x_1742_, v___x_1743_, v___x_1744_, v___x_1744_, v___x_1744_, v___x_1745_);
lean_dec_ref(v___x_1742_);
v___x_1747_ = l_List_head_x3f___redArg(v___x_1746_);
lean_dec(v___x_1746_);
if (lean_obj_tag(v___x_1747_) == 0)
{
v___y_1735_ = v_b_1733_;
goto v___jp_1734_;
}
else
{
lean_object* v_val_1748_; lean_object* v___x_1749_; 
v_val_1748_ = lean_ctor_get(v___x_1747_, 0);
lean_inc(v_val_1748_);
lean_dec_ref_known(v___x_1747_, 1);
v___x_1749_ = lean_array_push(v_b_1733_, v_val_1748_);
v___y_1735_ = v___x_1749_;
goto v___jp_1734_;
}
}
else
{
lean_dec_ref(v_backend_1729_);
return v_b_1733_;
}
v___jp_1734_:
{
size_t v___x_1736_; size_t v___x_1737_; 
v___x_1736_ = ((size_t)1ULL);
v___x_1737_ = lean_usize_add(v_i_1731_, v___x_1736_);
v_i_1731_ = v___x_1737_;
v_b_1733_ = v___y_1735_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4___boxed(lean_object* v_backend_1750_, lean_object* v_as_1751_, lean_object* v_i_1752_, lean_object* v_stop_1753_, lean_object* v_b_1754_){
_start:
{
size_t v_i_boxed_1755_; size_t v_stop_boxed_1756_; lean_object* v_res_1757_; 
v_i_boxed_1755_ = lean_unbox_usize(v_i_1752_);
lean_dec(v_i_1752_);
v_stop_boxed_1756_ = lean_unbox_usize(v_stop_1753_);
lean_dec(v_stop_1753_);
v_res_1757_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4(v_backend_1750_, v_as_1751_, v_i_boxed_1755_, v_stop_boxed_1756_, v_b_1754_);
lean_dec_ref(v_as_1751_);
return v_res_1757_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4(lean_object* v_backend_1758_, lean_object* v_as_1759_, lean_object* v_start_1760_, lean_object* v_stop_1761_){
_start:
{
lean_object* v___x_1762_; uint8_t v___x_1763_; 
v___x_1762_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v___x_1763_ = lean_nat_dec_lt(v_start_1760_, v_stop_1761_);
if (v___x_1763_ == 0)
{
lean_dec_ref(v_backend_1758_);
return v___x_1762_;
}
else
{
lean_object* v___x_1764_; uint8_t v___x_1765_; 
v___x_1764_ = lean_array_get_size(v_as_1759_);
v___x_1765_ = lean_nat_dec_le(v_stop_1761_, v___x_1764_);
if (v___x_1765_ == 0)
{
uint8_t v___x_1766_; 
v___x_1766_ = lean_nat_dec_lt(v_start_1760_, v___x_1764_);
if (v___x_1766_ == 0)
{
lean_dec_ref(v_backend_1758_);
return v___x_1762_;
}
else
{
size_t v___x_1767_; size_t v___x_1768_; lean_object* v___x_1769_; 
v___x_1767_ = lean_usize_of_nat(v_start_1760_);
v___x_1768_ = lean_usize_of_nat(v___x_1764_);
v___x_1769_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4(v_backend_1758_, v_as_1759_, v___x_1767_, v___x_1768_, v___x_1762_);
return v___x_1769_;
}
}
else
{
size_t v___x_1770_; size_t v___x_1771_; lean_object* v___x_1772_; 
v___x_1770_ = lean_usize_of_nat(v_start_1760_);
v___x_1771_ = lean_usize_of_nat(v_stop_1761_);
v___x_1772_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4_spec__4(v_backend_1758_, v_as_1759_, v___x_1770_, v___x_1771_, v___x_1762_);
return v___x_1772_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4___boxed(lean_object* v_backend_1773_, lean_object* v_as_1774_, lean_object* v_start_1775_, lean_object* v_stop_1776_){
_start:
{
lean_object* v_res_1777_; 
v_res_1777_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4(v_backend_1773_, v_as_1774_, v_start_1775_, v_stop_1776_);
lean_dec(v_stop_1776_);
lean_dec(v_start_1775_);
lean_dec_ref(v_as_1774_);
return v_res_1777_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38(lean_object* v_errors_1778_, lean_object* v_as_1779_, size_t v_i_1780_, size_t v_stop_1781_, lean_object* v_b_1782_){
_start:
{
lean_object* v___y_1784_; uint8_t v___x_1788_; 
v___x_1788_ = lean_usize_dec_eq(v_i_1780_, v_stop_1781_);
if (v___x_1788_ == 0)
{
lean_object* v___x_1789_; lean_object* v_id_1790_; uint8_t v___x_1791_; 
v___x_1789_ = lean_array_uget_borrowed(v_as_1779_, v_i_1780_);
v_id_1790_ = lean_ctor_get(v___x_1789_, 0);
v___x_1791_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_errors_1778_, v_id_1790_);
if (v___x_1791_ == 0)
{
lean_object* v___x_1792_; 
lean_inc(v___x_1789_);
v___x_1792_ = lean_array_push(v_b_1782_, v___x_1789_);
v___y_1784_ = v___x_1792_;
goto v___jp_1783_;
}
else
{
v___y_1784_ = v_b_1782_;
goto v___jp_1783_;
}
}
else
{
return v_b_1782_;
}
v___jp_1783_:
{
size_t v___x_1785_; size_t v___x_1786_; 
v___x_1785_ = ((size_t)1ULL);
v___x_1786_ = lean_usize_add(v_i_1780_, v___x_1785_);
v_i_1780_ = v___x_1786_;
v_b_1782_ = v___y_1784_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38___boxed(lean_object* v_errors_1793_, lean_object* v_as_1794_, lean_object* v_i_1795_, lean_object* v_stop_1796_, lean_object* v_b_1797_){
_start:
{
size_t v_i_boxed_1798_; size_t v_stop_boxed_1799_; lean_object* v_res_1800_; 
v_i_boxed_1798_ = lean_unbox_usize(v_i_1795_);
lean_dec(v_i_1795_);
v_stop_boxed_1799_ = lean_unbox_usize(v_stop_1796_);
lean_dec(v_stop_1796_);
v_res_1800_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38(v_errors_1793_, v_as_1794_, v_i_boxed_1798_, v_stop_boxed_1799_, v_b_1797_);
lean_dec_ref(v_as_1794_);
lean_dec_ref(v_errors_1793_);
return v_res_1800_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__9(lean_object* v_a_1801_, lean_object* v_a_1802_){
_start:
{
if (lean_obj_tag(v_a_1801_) == 0)
{
lean_object* v___x_1803_; 
v___x_1803_ = l_List_reverse___redArg(v_a_1802_);
return v___x_1803_;
}
else
{
lean_object* v_head_1804_; lean_object* v_tail_1805_; lean_object* v___x_1807_; uint8_t v_isShared_1808_; uint8_t v_isSharedCheck_1815_; 
v_head_1804_ = lean_ctor_get(v_a_1801_, 0);
v_tail_1805_ = lean_ctor_get(v_a_1801_, 1);
v_isSharedCheck_1815_ = !lean_is_exclusive(v_a_1801_);
if (v_isSharedCheck_1815_ == 0)
{
v___x_1807_ = v_a_1801_;
v_isShared_1808_ = v_isSharedCheck_1815_;
goto v_resetjp_1806_;
}
else
{
lean_inc(v_tail_1805_);
lean_inc(v_head_1804_);
lean_dec(v_a_1801_);
v___x_1807_ = lean_box(0);
v_isShared_1808_ = v_isSharedCheck_1815_;
goto v_resetjp_1806_;
}
v_resetjp_1806_:
{
lean_object* v_id_1809_; lean_object* v___x_1810_; lean_object* v___x_1812_; 
v_id_1809_ = lean_ctor_get(v_head_1804_, 0);
lean_inc_ref(v_id_1809_);
v___x_1810_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1810_, 0, v_id_1809_);
lean_ctor_set(v___x_1810_, 1, v_head_1804_);
if (v_isShared_1808_ == 0)
{
lean_ctor_set(v___x_1807_, 1, v_a_1802_);
lean_ctor_set(v___x_1807_, 0, v___x_1810_);
v___x_1812_ = v___x_1807_;
goto v_reusejp_1811_;
}
else
{
lean_object* v_reuseFailAlloc_1814_; 
v_reuseFailAlloc_1814_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1814_, 0, v___x_1810_);
lean_ctor_set(v_reuseFailAlloc_1814_, 1, v_a_1802_);
v___x_1812_ = v_reuseFailAlloc_1814_;
goto v_reusejp_1811_;
}
v_reusejp_1811_:
{
v_a_1801_ = v_tail_1805_;
v_a_1802_ = v___x_1812_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__1(lean_object* v_a_1816_, lean_object* v_a_1817_){
_start:
{
if (lean_obj_tag(v_a_1816_) == 0)
{
lean_object* v___x_1818_; 
v___x_1818_ = l_List_reverse___redArg(v_a_1817_);
return v___x_1818_;
}
else
{
lean_object* v_head_1819_; lean_object* v_tail_1820_; lean_object* v___x_1822_; uint8_t v_isShared_1823_; uint8_t v_isSharedCheck_1829_; 
v_head_1819_ = lean_ctor_get(v_a_1816_, 0);
v_tail_1820_ = lean_ctor_get(v_a_1816_, 1);
v_isSharedCheck_1829_ = !lean_is_exclusive(v_a_1816_);
if (v_isSharedCheck_1829_ == 0)
{
v___x_1822_ = v_a_1816_;
v_isShared_1823_ = v_isSharedCheck_1829_;
goto v_resetjp_1821_;
}
else
{
lean_inc(v_tail_1820_);
lean_inc(v_head_1819_);
lean_dec(v_a_1816_);
v___x_1822_ = lean_box(0);
v_isShared_1823_ = v_isSharedCheck_1829_;
goto v_resetjp_1821_;
}
v_resetjp_1821_:
{
lean_object* v_path_1824_; lean_object* v___x_1826_; 
v_path_1824_ = lean_ctor_get(v_head_1819_, 0);
lean_inc_ref(v_path_1824_);
lean_dec(v_head_1819_);
if (v_isShared_1823_ == 0)
{
lean_ctor_set(v___x_1822_, 1, v_a_1817_);
lean_ctor_set(v___x_1822_, 0, v_path_1824_);
v___x_1826_ = v___x_1822_;
goto v_reusejp_1825_;
}
else
{
lean_object* v_reuseFailAlloc_1828_; 
v_reuseFailAlloc_1828_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1828_, 0, v_path_1824_);
lean_ctor_set(v_reuseFailAlloc_1828_, 1, v_a_1817_);
v___x_1826_ = v_reuseFailAlloc_1828_;
goto v_reusejp_1825_;
}
v_reusejp_1825_:
{
v_a_1816_ = v_tail_1820_;
v_a_1817_ = v___x_1826_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34(lean_object* v_dir_1831_, size_t v_sz_1832_, size_t v_i_1833_, lean_object* v_bs_1834_){
_start:
{
uint8_t v___x_1835_; 
v___x_1835_ = lean_usize_dec_lt(v_i_1833_, v_sz_1832_);
if (v___x_1835_ == 0)
{
lean_dec_ref(v_dir_1831_);
return v_bs_1834_;
}
else
{
lean_object* v_v_1836_; lean_object* v___x_1837_; lean_object* v_bs_x27_1838_; lean_object* v___x_1839_; lean_object* v___x_1840_; lean_object* v___x_1841_; lean_object* v___x_1842_; lean_object* v___x_1843_; size_t v___x_1844_; size_t v___x_1845_; lean_object* v___x_1846_; 
v_v_1836_ = lean_array_uget(v_bs_1834_, v_i_1833_);
v___x_1837_ = lean_unsigned_to_nat(0u);
v_bs_x27_1838_ = lean_array_uset(v_bs_1834_, v_i_1833_, v___x_1837_);
v___x_1839_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___closed__0));
lean_inc(v_v_1836_);
v___x_1840_ = lean_string_append(v_v_1836_, v___x_1839_);
v___x_1841_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(v_v_1836_);
lean_dec(v_v_1836_);
lean_inc_ref(v_dir_1831_);
v___x_1842_ = l_System_FilePath_join(v_dir_1831_, v___x_1841_);
v___x_1843_ = lean_string_append(v___x_1840_, v___x_1842_);
lean_dec_ref(v___x_1842_);
v___x_1844_ = ((size_t)1ULL);
v___x_1845_ = lean_usize_add(v_i_1833_, v___x_1844_);
v___x_1846_ = lean_array_uset(v_bs_x27_1838_, v_i_1833_, v___x_1843_);
v_i_1833_ = v___x_1845_;
v_bs_1834_ = v___x_1846_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34___boxed(lean_object* v_dir_1848_, lean_object* v_sz_1849_, lean_object* v_i_1850_, lean_object* v_bs_1851_){
_start:
{
size_t v_sz_boxed_1852_; size_t v_i_boxed_1853_; lean_object* v_res_1854_; 
v_sz_boxed_1852_ = lean_unbox_usize(v_sz_1849_);
lean_dec(v_sz_1849_);
v_i_boxed_1853_ = lean_unbox_usize(v_i_1850_);
lean_dec(v_i_1850_);
v_res_1854_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34(v_dir_1848_, v_sz_boxed_1852_, v_i_boxed_1853_, v_bs_1851_);
return v_res_1854_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35(lean_object* v_ctx_1855_, lean_object* v_as_1856_, size_t v_sz_1857_, size_t v_i_1858_, lean_object* v_b_1859_){
_start:
{
uint8_t v___x_1861_; 
v___x_1861_ = lean_usize_dec_lt(v_i_1858_, v_sz_1857_);
if (v___x_1861_ == 0)
{
lean_object* v___x_1862_; lean_object* v___x_1863_; 
lean_dec_ref(v_ctx_1855_);
v___x_1862_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1862_, 0, v_b_1859_);
v___x_1863_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1863_, 0, v___x_1862_);
return v___x_1863_;
}
else
{
lean_object* v___x_1864_; lean_object* v_a_1865_; lean_object* v___x_1866_; lean_object* v___x_1867_; 
v___x_1864_ = lean_box(0);
v_a_1865_ = lean_array_uget_borrowed(v_as_1856_, v_i_1858_);
v___x_1866_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(v_a_1865_);
lean_inc_ref(v_ctx_1855_);
v___x_1867_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_1855_, v___x_1866_);
if (lean_obj_tag(v___x_1867_) == 0)
{
size_t v___x_1868_; size_t v___x_1869_; 
lean_dec_ref_known(v___x_1867_, 1);
v___x_1868_ = ((size_t)1ULL);
v___x_1869_ = lean_usize_add(v_i_1858_, v___x_1868_);
v_i_1858_ = v___x_1869_;
v_b_1859_ = v___x_1864_;
goto _start;
}
else
{
lean_object* v_a_1871_; lean_object* v___x_1873_; uint8_t v_isShared_1874_; uint8_t v_isSharedCheck_1878_; 
lean_dec_ref(v_ctx_1855_);
v_a_1871_ = lean_ctor_get(v___x_1867_, 0);
v_isSharedCheck_1878_ = !lean_is_exclusive(v___x_1867_);
if (v_isSharedCheck_1878_ == 0)
{
v___x_1873_ = v___x_1867_;
v_isShared_1874_ = v_isSharedCheck_1878_;
goto v_resetjp_1872_;
}
else
{
lean_inc(v_a_1871_);
lean_dec(v___x_1867_);
v___x_1873_ = lean_box(0);
v_isShared_1874_ = v_isSharedCheck_1878_;
goto v_resetjp_1872_;
}
v_resetjp_1872_:
{
lean_object* v___x_1876_; 
if (v_isShared_1874_ == 0)
{
v___x_1876_ = v___x_1873_;
goto v_reusejp_1875_;
}
else
{
lean_object* v_reuseFailAlloc_1877_; 
v_reuseFailAlloc_1877_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1877_, 0, v_a_1871_);
v___x_1876_ = v_reuseFailAlloc_1877_;
goto v_reusejp_1875_;
}
v_reusejp_1875_:
{
return v___x_1876_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35___boxed(lean_object* v_ctx_1879_, lean_object* v_as_1880_, lean_object* v_sz_1881_, lean_object* v_i_1882_, lean_object* v_b_1883_, lean_object* v___y_1884_){
_start:
{
size_t v_sz_boxed_1885_; size_t v_i_boxed_1886_; lean_object* v_res_1887_; 
v_sz_boxed_1885_ = lean_unbox_usize(v_sz_1881_);
lean_dec(v_sz_1881_);
v_i_boxed_1886_ = lean_unbox_usize(v_i_1882_);
lean_dec(v_i_1882_);
v_res_1887_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35(v_ctx_1879_, v_as_1880_, v_sz_boxed_1885_, v_i_boxed_1886_, v_b_1883_);
lean_dec_ref(v_as_1880_);
return v_res_1887_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__2(lean_object* v_backend_1888_, lean_object* v_a_1889_, lean_object* v_a_1890_){
_start:
{
if (lean_obj_tag(v_a_1889_) == 0)
{
lean_object* v___x_1891_; 
lean_dec_ref(v_backend_1888_);
v___x_1891_ = l_List_reverse___redArg(v_a_1890_);
return v___x_1891_;
}
else
{
lean_object* v_head_1892_; lean_object* v_tail_1893_; lean_object* v___x_1895_; uint8_t v_isShared_1896_; uint8_t v_isSharedCheck_1903_; 
v_head_1892_ = lean_ctor_get(v_a_1889_, 0);
v_tail_1893_ = lean_ctor_get(v_a_1889_, 1);
v_isSharedCheck_1903_ = !lean_is_exclusive(v_a_1889_);
if (v_isSharedCheck_1903_ == 0)
{
v___x_1895_ = v_a_1889_;
v_isShared_1896_ = v_isSharedCheck_1903_;
goto v_resetjp_1894_;
}
else
{
lean_inc(v_tail_1893_);
lean_inc(v_head_1892_);
lean_dec(v_a_1889_);
v___x_1895_ = lean_box(0);
v_isShared_1896_ = v_isSharedCheck_1903_;
goto v_resetjp_1894_;
}
v_resetjp_1894_:
{
lean_object* v_path_1897_; lean_object* v___x_1898_; lean_object* v___x_1900_; 
v_path_1897_ = lean_ctor_get(v_head_1892_, 1);
lean_inc_ref(v_path_1897_);
lean_dec(v_head_1892_);
lean_inc_ref(v_backend_1888_);
v___x_1898_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_1888_, v_path_1897_);
if (v_isShared_1896_ == 0)
{
lean_ctor_set(v___x_1895_, 1, v_a_1890_);
lean_ctor_set(v___x_1895_, 0, v___x_1898_);
v___x_1900_ = v___x_1895_;
goto v_reusejp_1899_;
}
else
{
lean_object* v_reuseFailAlloc_1902_; 
v_reuseFailAlloc_1902_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1902_, 0, v___x_1898_);
lean_ctor_set(v_reuseFailAlloc_1902_, 1, v_a_1890_);
v___x_1900_ = v_reuseFailAlloc_1902_;
goto v_reusejp_1899_;
}
v_reusejp_1899_:
{
v_a_1889_ = v_tail_1893_;
v_a_1890_ = v___x_1900_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52(lean_object* v_ctx_1905_, lean_object* v_as_1906_, size_t v_sz_1907_, size_t v_i_1908_, lean_object* v_b_1909_){
_start:
{
uint8_t v___x_1911_; 
v___x_1911_ = lean_usize_dec_lt(v_i_1908_, v_sz_1907_);
if (v___x_1911_ == 0)
{
lean_object* v___x_1912_; lean_object* v___x_1913_; 
lean_dec_ref(v_ctx_1905_);
v___x_1912_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1912_, 0, v_b_1909_);
v___x_1913_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1913_, 0, v___x_1912_);
return v___x_1913_;
}
else
{
lean_object* v_fst_1914_; lean_object* v_snd_1915_; uint32_t v___x_1916_; lean_object* v_a_1917_; lean_object* v___x_1918_; lean_object* v___x_1919_; lean_object* v___x_1920_; lean_object* v___x_1921_; lean_object* v___x_1922_; 
v_fst_1914_ = lean_ctor_get(v_b_1909_, 0);
lean_inc(v_fst_1914_);
v_snd_1915_ = lean_ctor_get(v_b_1909_, 1);
lean_inc(v_snd_1915_);
lean_dec_ref(v_b_1909_);
v___x_1916_ = 0;
v_a_1917_ = lean_array_uget_borrowed(v_as_1906_, v_i_1908_);
v___x_1918_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0));
v___x_1919_ = lean_string_append(v___x_1918_, v_a_1917_);
v___x_1920_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__1);
v___x_1921_ = lean_array_push(v___x_1920_, v___x_1919_);
lean_inc_ref(v_ctx_1905_);
v___x_1922_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1905_, v___x_1921_);
lean_dec_ref(v___x_1921_);
if (lean_obj_tag(v___x_1922_) == 0)
{
lean_object* v_a_1923_; lean_object* v_fst_1924_; lean_object* v_snd_1925_; lean_object* v___x_1927_; uint8_t v_isShared_1928_; uint8_t v_isSharedCheck_1963_; 
v_a_1923_ = lean_ctor_get(v___x_1922_, 0);
lean_inc(v_a_1923_);
lean_dec_ref_known(v___x_1922_, 1);
v_fst_1924_ = lean_ctor_get(v_a_1923_, 0);
v_snd_1925_ = lean_ctor_get(v_a_1923_, 1);
v_isSharedCheck_1963_ = !lean_is_exclusive(v_a_1923_);
if (v_isSharedCheck_1963_ == 0)
{
v___x_1927_ = v_a_1923_;
v_isShared_1928_ = v_isSharedCheck_1963_;
goto v_resetjp_1926_;
}
else
{
lean_inc(v_snd_1925_);
lean_inc(v_fst_1924_);
lean_dec(v_a_1923_);
v___x_1927_ = lean_box(0);
v_isShared_1928_ = v_isSharedCheck_1963_;
goto v_resetjp_1926_;
}
v_resetjp_1926_:
{
uint32_t v___x_1929_; uint8_t v___x_1930_; 
v___x_1929_ = lean_unbox_uint32(v_fst_1924_);
lean_dec(v_fst_1924_);
v___x_1930_ = lean_uint32_dec_eq(v___x_1929_, v___x_1916_);
if (v___x_1930_ == 0)
{
lean_object* v___x_1931_; lean_object* v___x_1932_; 
lean_del_object(v___x_1927_);
lean_dec(v_snd_1915_);
lean_dec(v_fst_1914_);
lean_dec_ref(v_ctx_1905_);
v___x_1931_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(v_snd_1925_);
lean_dec(v_snd_1925_);
v___x_1932_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_1931_);
if (lean_obj_tag(v___x_1932_) == 0)
{
lean_object* v___x_1934_; uint8_t v_isShared_1935_; uint8_t v_isSharedCheck_1944_; 
v_isSharedCheck_1944_ = !lean_is_exclusive(v___x_1932_);
if (v_isSharedCheck_1944_ == 0)
{
lean_object* v_unused_1945_; 
v_unused_1945_ = lean_ctor_get(v___x_1932_, 0);
lean_dec(v_unused_1945_);
v___x_1934_ = v___x_1932_;
v_isShared_1935_ = v_isSharedCheck_1944_;
goto v_resetjp_1933_;
}
else
{
lean_dec(v___x_1932_);
v___x_1934_ = lean_box(0);
v_isShared_1935_ = v_isSharedCheck_1944_;
goto v_resetjp_1933_;
}
v_resetjp_1933_:
{
lean_object* v___x_1936_; lean_object* v___x_1937_; lean_object* v___x_1938_; lean_object* v___x_1939_; lean_object* v___x_1940_; lean_object* v___x_1942_; 
v___x_1936_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___closed__0));
v___x_1937_ = lean_string_append(v___x_1936_, v_a_1917_);
v___x_1938_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_1939_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_1937_, v___x_1938_);
v___x_1940_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1940_, 0, v___x_1939_);
if (v_isShared_1935_ == 0)
{
lean_ctor_set(v___x_1934_, 0, v___x_1940_);
v___x_1942_ = v___x_1934_;
goto v_reusejp_1941_;
}
else
{
lean_object* v_reuseFailAlloc_1943_; 
v_reuseFailAlloc_1943_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1943_, 0, v___x_1940_);
v___x_1942_ = v_reuseFailAlloc_1943_;
goto v_reusejp_1941_;
}
v_reusejp_1941_:
{
return v___x_1942_;
}
}
}
else
{
lean_object* v_a_1946_; lean_object* v___x_1948_; uint8_t v_isShared_1949_; uint8_t v_isSharedCheck_1953_; 
v_a_1946_ = lean_ctor_get(v___x_1932_, 0);
v_isSharedCheck_1953_ = !lean_is_exclusive(v___x_1932_);
if (v_isSharedCheck_1953_ == 0)
{
v___x_1948_ = v___x_1932_;
v_isShared_1949_ = v_isSharedCheck_1953_;
goto v_resetjp_1947_;
}
else
{
lean_inc(v_a_1946_);
lean_dec(v___x_1932_);
v___x_1948_ = lean_box(0);
v_isShared_1949_ = v_isSharedCheck_1953_;
goto v_resetjp_1947_;
}
v_resetjp_1947_:
{
lean_object* v___x_1951_; 
if (v_isShared_1949_ == 0)
{
v___x_1951_ = v___x_1948_;
goto v_reusejp_1950_;
}
else
{
lean_object* v_reuseFailAlloc_1952_; 
v_reuseFailAlloc_1952_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1952_, 0, v_a_1946_);
v___x_1951_ = v_reuseFailAlloc_1952_;
goto v_reusejp_1950_;
}
v_reusejp_1950_:
{
return v___x_1951_;
}
}
}
}
else
{
lean_object* v___x_1954_; lean_object* v___x_1955_; lean_object* v___x_1956_; lean_object* v___x_1958_; 
lean_dec(v_snd_1925_);
v___x_1954_ = lean_box(0);
lean_inc_n(v_a_1917_, 2);
v___x_1955_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_1914_, v_a_1917_, v___x_1954_);
v___x_1956_ = lean_array_push(v_snd_1915_, v_a_1917_);
if (v_isShared_1928_ == 0)
{
lean_ctor_set(v___x_1927_, 1, v___x_1956_);
lean_ctor_set(v___x_1927_, 0, v___x_1955_);
v___x_1958_ = v___x_1927_;
goto v_reusejp_1957_;
}
else
{
lean_object* v_reuseFailAlloc_1962_; 
v_reuseFailAlloc_1962_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1962_, 0, v___x_1955_);
lean_ctor_set(v_reuseFailAlloc_1962_, 1, v___x_1956_);
v___x_1958_ = v_reuseFailAlloc_1962_;
goto v_reusejp_1957_;
}
v_reusejp_1957_:
{
size_t v___x_1959_; size_t v___x_1960_; 
v___x_1959_ = ((size_t)1ULL);
v___x_1960_ = lean_usize_add(v_i_1908_, v___x_1959_);
v_i_1908_ = v___x_1960_;
v_b_1909_ = v___x_1958_;
goto _start;
}
}
}
}
else
{
lean_object* v_a_1964_; lean_object* v___x_1966_; uint8_t v_isShared_1967_; uint8_t v_isSharedCheck_1971_; 
lean_dec(v_snd_1915_);
lean_dec(v_fst_1914_);
lean_dec_ref(v_ctx_1905_);
v_a_1964_ = lean_ctor_get(v___x_1922_, 0);
v_isSharedCheck_1971_ = !lean_is_exclusive(v___x_1922_);
if (v_isSharedCheck_1971_ == 0)
{
v___x_1966_ = v___x_1922_;
v_isShared_1967_ = v_isSharedCheck_1971_;
goto v_resetjp_1965_;
}
else
{
lean_inc(v_a_1964_);
lean_dec(v___x_1922_);
v___x_1966_ = lean_box(0);
v_isShared_1967_ = v_isSharedCheck_1971_;
goto v_resetjp_1965_;
}
v_resetjp_1965_:
{
lean_object* v___x_1969_; 
if (v_isShared_1967_ == 0)
{
v___x_1969_ = v___x_1966_;
goto v_reusejp_1968_;
}
else
{
lean_object* v_reuseFailAlloc_1970_; 
v_reuseFailAlloc_1970_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1970_, 0, v_a_1964_);
v___x_1969_ = v_reuseFailAlloc_1970_;
goto v_reusejp_1968_;
}
v_reusejp_1968_:
{
return v___x_1969_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___boxed(lean_object* v_ctx_1972_, lean_object* v_as_1973_, lean_object* v_sz_1974_, lean_object* v_i_1975_, lean_object* v_b_1976_, lean_object* v___y_1977_){
_start:
{
size_t v_sz_boxed_1978_; size_t v_i_boxed_1979_; lean_object* v_res_1980_; 
v_sz_boxed_1978_ = lean_unbox_usize(v_sz_1974_);
lean_dec(v_sz_1974_);
v_i_boxed_1979_ = lean_unbox_usize(v_i_1975_);
lean_dec(v_i_1975_);
v_res_1980_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52(v_ctx_1972_, v_as_1973_, v_sz_boxed_1978_, v_i_boxed_1979_, v_b_1976_);
lean_dec_ref(v_as_1973_);
return v_res_1980_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(lean_object* v___x_1981_, lean_object* v_roots_1982_, lean_object* v_x_1983_){
_start:
{
if (lean_obj_tag(v_x_1983_) == 0)
{
uint8_t v___x_1984_; 
v___x_1984_ = 0;
return v___x_1984_;
}
else
{
lean_object* v_head_1985_; lean_object* v_tail_1986_; uint8_t v___y_1988_; lean_object* v___x_1990_; uint8_t v_foreign_1991_; lean_object* v___x_1992_; lean_object* v___x_1993_; lean_object* v___x_1994_; lean_object* v___x_1995_; 
v_head_1985_ = lean_ctor_get(v_x_1983_, 0);
v_tail_1986_ = lean_ctor_get(v_x_1983_, 1);
v___x_1990_ = lean_unsigned_to_nat(0u);
v_foreign_1991_ = lean_nat_dec_eq(v___x_1981_, v___x_1990_);
v___x_1992_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_1993_ = lean_box(0);
v___x_1994_ = l_String_splitOnAux(v_head_1985_, v___x_1992_, v___x_1990_, v___x_1990_, v___x_1990_, v___x_1993_);
v___x_1995_ = l_List_head_x3f___redArg(v___x_1994_);
lean_dec(v___x_1994_);
if (lean_obj_tag(v___x_1995_) == 0)
{
v___y_1988_ = v_foreign_1991_;
goto v___jp_1987_;
}
else
{
lean_object* v_val_1996_; uint8_t v___x_1997_; 
v_val_1996_ = lean_ctor_get(v___x_1995_, 0);
lean_inc(v_val_1996_);
lean_dec_ref_known(v___x_1995_, 1);
v___x_1997_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_roots_1982_, v_val_1996_);
lean_dec(v_val_1996_);
v___y_1988_ = v___x_1997_;
goto v___jp_1987_;
}
v___jp_1987_:
{
if (v___y_1988_ == 0)
{
v_x_1983_ = v_tail_1986_;
goto _start;
}
else
{
return v___y_1988_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22___boxed(lean_object* v___x_1998_, lean_object* v_roots_1999_, lean_object* v_x_2000_){
_start:
{
uint8_t v_res_2001_; lean_object* v_r_2002_; 
v_res_2001_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_1998_, v_roots_1999_, v_x_2000_);
lean_dec(v_x_2000_);
lean_dec_ref(v_roots_1999_);
lean_dec(v___x_1998_);
v_r_2002_ = lean_box(v_res_2001_);
return v_r_2002_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60(lean_object* v___x_2003_, lean_object* v_otherLanguages_2004_, lean_object* v_as_2005_, size_t v_i_2006_, size_t v_stop_2007_, lean_object* v_b_2008_){
_start:
{
lean_object* v___y_2010_; uint8_t v___x_2014_; 
v___x_2014_ = lean_usize_dec_eq(v_i_2006_, v_stop_2007_);
if (v___x_2014_ == 0)
{
lean_object* v___x_2015_; uint8_t v___y_2017_; lean_object* v_snd_2019_; lean_object* v_snd_2020_; lean_object* v_snd_2021_; lean_object* v_buckets_2022_; lean_object* v___x_2023_; lean_object* v___x_2024_; lean_object* v___x_2025_; uint8_t v___x_2026_; 
v___x_2015_ = lean_array_uget_borrowed(v_as_2005_, v_i_2006_);
v_snd_2019_ = lean_ctor_get(v___x_2015_, 1);
v_snd_2020_ = lean_ctor_get(v_snd_2019_, 1);
v_snd_2021_ = lean_ctor_get(v_snd_2020_, 1);
v_buckets_2022_ = lean_ctor_get(v_snd_2021_, 1);
v___x_2023_ = lean_box(0);
v___x_2024_ = lean_array_get_size(v_buckets_2022_);
v___x_2025_ = lean_unsigned_to_nat(0u);
v___x_2026_ = lean_nat_dec_lt(v___x_2025_, v___x_2024_);
if (v___x_2026_ == 0)
{
uint8_t v___x_2027_; 
v___x_2027_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2003_, v_otherLanguages_2004_, v___x_2023_);
v___y_2017_ = v___x_2027_;
goto v___jp_2016_;
}
else
{
size_t v___x_2028_; size_t v___x_2029_; lean_object* v___x_2030_; uint8_t v___x_2031_; 
v___x_2028_ = lean_usize_of_nat(v___x_2024_);
v___x_2029_ = ((size_t)0ULL);
v___x_2030_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2022_, v___x_2028_, v___x_2029_, v___x_2023_);
v___x_2031_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2003_, v_otherLanguages_2004_, v___x_2030_);
lean_dec(v___x_2030_);
v___y_2017_ = v___x_2031_;
goto v___jp_2016_;
}
v___jp_2016_:
{
if (v___y_2017_ == 0)
{
v___y_2010_ = v_b_2008_;
goto v___jp_2009_;
}
else
{
lean_object* v___x_2018_; 
lean_inc(v___x_2015_);
v___x_2018_ = lean_array_push(v_b_2008_, v___x_2015_);
v___y_2010_ = v___x_2018_;
goto v___jp_2009_;
}
}
}
else
{
return v_b_2008_;
}
v___jp_2009_:
{
size_t v___x_2011_; size_t v___x_2012_; 
v___x_2011_ = ((size_t)1ULL);
v___x_2012_ = lean_usize_add(v_i_2006_, v___x_2011_);
v_i_2006_ = v___x_2012_;
v_b_2008_ = v___y_2010_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60___boxed(lean_object* v___x_2032_, lean_object* v_otherLanguages_2033_, lean_object* v_as_2034_, lean_object* v_i_2035_, lean_object* v_stop_2036_, lean_object* v_b_2037_){
_start:
{
size_t v_i_boxed_2038_; size_t v_stop_boxed_2039_; lean_object* v_res_2040_; 
v_i_boxed_2038_ = lean_unbox_usize(v_i_2035_);
lean_dec(v_i_2035_);
v_stop_boxed_2039_ = lean_unbox_usize(v_stop_2036_);
lean_dec(v_stop_2036_);
v_res_2040_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60(v___x_2032_, v_otherLanguages_2033_, v_as_2034_, v_i_boxed_2038_, v_stop_boxed_2039_, v_b_2037_);
lean_dec_ref(v_as_2034_);
lean_dec_ref(v_otherLanguages_2033_);
lean_dec(v___x_2032_);
return v_res_2040_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47(lean_object* v___x_2041_, lean_object* v_otherLanguages_2042_, lean_object* v_as_2043_, size_t v_i_2044_, size_t v_stop_2045_, lean_object* v_b_2046_){
_start:
{
lean_object* v___y_2048_; uint8_t v___x_2052_; 
v___x_2052_ = lean_usize_dec_eq(v_i_2044_, v_stop_2045_);
if (v___x_2052_ == 0)
{
lean_object* v___x_2053_; uint8_t v___y_2055_; lean_object* v_snd_2057_; lean_object* v_snd_2058_; lean_object* v_snd_2059_; lean_object* v_buckets_2060_; lean_object* v___x_2061_; lean_object* v___x_2062_; lean_object* v___x_2063_; uint8_t v___x_2064_; 
v___x_2053_ = lean_array_uget_borrowed(v_as_2043_, v_i_2044_);
v_snd_2057_ = lean_ctor_get(v___x_2053_, 1);
v_snd_2058_ = lean_ctor_get(v_snd_2057_, 1);
v_snd_2059_ = lean_ctor_get(v_snd_2058_, 1);
v_buckets_2060_ = lean_ctor_get(v_snd_2059_, 1);
v___x_2061_ = lean_box(0);
v___x_2062_ = lean_array_get_size(v_buckets_2060_);
v___x_2063_ = lean_unsigned_to_nat(0u);
v___x_2064_ = lean_nat_dec_lt(v___x_2063_, v___x_2062_);
if (v___x_2064_ == 0)
{
uint8_t v___x_2065_; 
v___x_2065_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2041_, v_otherLanguages_2042_, v___x_2061_);
v___y_2055_ = v___x_2065_;
goto v___jp_2054_;
}
else
{
size_t v___x_2066_; size_t v___x_2067_; lean_object* v___x_2068_; uint8_t v___x_2069_; 
v___x_2066_ = lean_usize_of_nat(v___x_2062_);
v___x_2067_ = ((size_t)0ULL);
v___x_2068_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2060_, v___x_2066_, v___x_2067_, v___x_2061_);
v___x_2069_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2041_, v_otherLanguages_2042_, v___x_2068_);
lean_dec(v___x_2068_);
v___y_2055_ = v___x_2069_;
goto v___jp_2054_;
}
v___jp_2054_:
{
if (v___y_2055_ == 0)
{
v___y_2048_ = v_b_2046_;
goto v___jp_2047_;
}
else
{
lean_object* v___x_2056_; 
lean_inc(v___x_2053_);
v___x_2056_ = lean_array_push(v_b_2046_, v___x_2053_);
v___y_2048_ = v___x_2056_;
goto v___jp_2047_;
}
}
}
else
{
return v_b_2046_;
}
v___jp_2047_:
{
size_t v___x_2049_; size_t v___x_2050_; lean_object* v___x_2051_; 
v___x_2049_ = ((size_t)1ULL);
v___x_2050_ = lean_usize_add(v_i_2044_, v___x_2049_);
v___x_2051_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47_spec__60(v___x_2041_, v_otherLanguages_2042_, v_as_2043_, v___x_2050_, v_stop_2045_, v___y_2048_);
return v___x_2051_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47___boxed(lean_object* v___x_2070_, lean_object* v_otherLanguages_2071_, lean_object* v_as_2072_, lean_object* v_i_2073_, lean_object* v_stop_2074_, lean_object* v_b_2075_){
_start:
{
size_t v_i_boxed_2076_; size_t v_stop_boxed_2077_; lean_object* v_res_2078_; 
v_i_boxed_2076_ = lean_unbox_usize(v_i_2073_);
lean_dec(v_i_2073_);
v_stop_boxed_2077_ = lean_unbox_usize(v_stop_2074_);
lean_dec(v_stop_2074_);
v_res_2078_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47(v___x_2070_, v_otherLanguages_2071_, v_as_2072_, v_i_boxed_2076_, v_stop_boxed_2077_, v_b_2075_);
lean_dec_ref(v_as_2072_);
lean_dec_ref(v_otherLanguages_2071_);
lean_dec(v___x_2070_);
return v_res_2078_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14(size_t v_sz_2079_, size_t v_i_2080_, lean_object* v_bs_2081_){
_start:
{
uint8_t v___x_2082_; 
v___x_2082_ = lean_usize_dec_lt(v_i_2080_, v_sz_2079_);
if (v___x_2082_ == 0)
{
return v_bs_2081_;
}
else
{
lean_object* v_v_2083_; lean_object* v_spec_2084_; lean_object* v___x_2085_; lean_object* v_bs_x27_2086_; size_t v___x_2087_; size_t v___x_2088_; lean_object* v___x_2089_; 
v_v_2083_ = lean_array_uget_borrowed(v_bs_2081_, v_i_2080_);
v_spec_2084_ = lean_ctor_get(v_v_2083_, 1);
lean_inc_ref(v_spec_2084_);
v___x_2085_ = lean_unsigned_to_nat(0u);
v_bs_x27_2086_ = lean_array_uset(v_bs_2081_, v_i_2080_, v___x_2085_);
v___x_2087_ = ((size_t)1ULL);
v___x_2088_ = lean_usize_add(v_i_2080_, v___x_2087_);
v___x_2089_ = lean_array_uset(v_bs_x27_2086_, v_i_2080_, v_spec_2084_);
v_i_2080_ = v___x_2088_;
v_bs_2081_ = v___x_2089_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14___boxed(lean_object* v_sz_2091_, lean_object* v_i_2092_, lean_object* v_bs_2093_){
_start:
{
size_t v_sz_boxed_2094_; size_t v_i_boxed_2095_; lean_object* v_res_2096_; 
v_sz_boxed_2094_ = lean_unbox_usize(v_sz_2091_);
lean_dec(v_sz_2091_);
v_i_boxed_2095_ = lean_unbox_usize(v_i_2092_);
lean_dec(v_i_2092_);
v_res_2096_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14(v_sz_boxed_2094_, v_i_boxed_2095_, v_bs_2093_);
return v_res_2096_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(lean_object* v_label_2097_, lean_object* v_as_2098_, size_t v_i_2099_, size_t v_stop_2100_, lean_object* v_b_2101_){
_start:
{
lean_object* v___y_2103_; uint8_t v___x_2107_; 
v___x_2107_ = lean_usize_dec_eq(v_i_2099_, v_stop_2100_);
if (v___x_2107_ == 0)
{
lean_object* v___x_2108_; lean_object* v_label_2109_; uint8_t v___x_2110_; 
v___x_2108_ = lean_array_uget_borrowed(v_as_2098_, v_i_2099_);
v_label_2109_ = lean_ctor_get(v___x_2108_, 0);
v___x_2110_ = lean_string_dec_eq(v_label_2109_, v_label_2097_);
if (v___x_2110_ == 0)
{
v___y_2103_ = v_b_2101_;
goto v___jp_2102_;
}
else
{
lean_object* v___x_2111_; 
lean_inc(v___x_2108_);
v___x_2111_ = lean_array_push(v_b_2101_, v___x_2108_);
v___y_2103_ = v___x_2111_;
goto v___jp_2102_;
}
}
else
{
return v_b_2101_;
}
v___jp_2102_:
{
size_t v___x_2104_; size_t v___x_2105_; 
v___x_2104_ = ((size_t)1ULL);
v___x_2105_ = lean_usize_add(v_i_2099_, v___x_2104_);
v_i_2099_ = v___x_2105_;
v_b_2101_ = v___y_2103_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13___boxed(lean_object* v_label_2112_, lean_object* v_as_2113_, lean_object* v_i_2114_, lean_object* v_stop_2115_, lean_object* v_b_2116_){
_start:
{
size_t v_i_boxed_2117_; size_t v_stop_boxed_2118_; lean_object* v_res_2119_; 
v_i_boxed_2117_ = lean_unbox_usize(v_i_2114_);
lean_dec(v_i_2114_);
v_stop_boxed_2118_ = lean_unbox_usize(v_stop_2115_);
lean_dec(v_stop_2115_);
v_res_2119_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_label_2112_, v_as_2113_, v_i_boxed_2117_, v_stop_boxed_2118_, v_b_2116_);
lean_dec_ref(v_as_2113_);
lean_dec_ref(v_label_2112_);
return v_res_2119_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44(lean_object* v___x_2125_, size_t v_sz_2126_, size_t v_i_2127_, lean_object* v_bs_2128_){
_start:
{
uint8_t v___x_2129_; 
v___x_2129_ = lean_usize_dec_lt(v_i_2127_, v_sz_2126_);
if (v___x_2129_ == 0)
{
return v_bs_2128_;
}
else
{
lean_object* v_v_2130_; lean_object* v_snd_2131_; lean_object* v_fst_2132_; lean_object* v___x_2134_; uint8_t v_isShared_2135_; uint8_t v_isSharedCheck_2193_; 
v_v_2130_ = lean_array_uget(v_bs_2128_, v_i_2127_);
v_snd_2131_ = lean_ctor_get(v_v_2130_, 1);
v_fst_2132_ = lean_ctor_get(v_v_2130_, 0);
v_isSharedCheck_2193_ = !lean_is_exclusive(v_v_2130_);
if (v_isSharedCheck_2193_ == 0)
{
v___x_2134_ = v_v_2130_;
v_isShared_2135_ = v_isSharedCheck_2193_;
goto v_resetjp_2133_;
}
else
{
lean_inc(v_snd_2131_);
lean_inc(v_fst_2132_);
lean_dec(v_v_2130_);
v___x_2134_ = lean_box(0);
v_isShared_2135_ = v_isSharedCheck_2193_;
goto v_resetjp_2133_;
}
v_resetjp_2133_:
{
lean_object* v_fst_2136_; lean_object* v_snd_2137_; lean_object* v___x_2139_; uint8_t v_isShared_2140_; uint8_t v_isSharedCheck_2192_; 
v_fst_2136_ = lean_ctor_get(v_snd_2131_, 0);
v_snd_2137_ = lean_ctor_get(v_snd_2131_, 1);
v_isSharedCheck_2192_ = !lean_is_exclusive(v_snd_2131_);
if (v_isSharedCheck_2192_ == 0)
{
v___x_2139_ = v_snd_2131_;
v_isShared_2140_ = v_isSharedCheck_2192_;
goto v_resetjp_2138_;
}
else
{
lean_inc(v_snd_2137_);
lean_inc(v_fst_2136_);
lean_dec(v_snd_2131_);
v___x_2139_ = lean_box(0);
v_isShared_2140_ = v_isSharedCheck_2192_;
goto v_resetjp_2138_;
}
v_resetjp_2138_:
{
lean_object* v___x_2141_; lean_object* v_bs_x27_2142_; lean_object* v___y_2144_; lean_object* v___y_2145_; lean_object* v___y_2153_; lean_object* v___y_2177_; lean_object* v___x_2188_; 
v___x_2141_ = lean_unsigned_to_nat(0u);
v_bs_x27_2142_ = lean_array_uset(v_bs_2128_, v_i_2127_, v___x_2141_);
v___x_2188_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_2125_, v_fst_2132_);
lean_dec(v_fst_2132_);
if (lean_obj_tag(v___x_2188_) == 0)
{
lean_object* v___x_2189_; 
v___x_2189_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___y_2177_ = v___x_2189_;
goto v___jp_2176_;
}
else
{
lean_object* v_val_2190_; lean_object* v_csimp_2191_; 
v_val_2190_ = lean_ctor_get(v___x_2188_, 0);
lean_inc(v_val_2190_);
lean_dec_ref_known(v___x_2188_, 1);
v_csimp_2191_ = lean_ctor_get(v_val_2190_, 3);
lean_inc_ref(v_csimp_2191_);
lean_dec(v_val_2190_);
v___y_2177_ = v_csimp_2191_;
goto v___jp_2176_;
}
v___jp_2143_:
{
lean_object* v___x_2146_; lean_object* v___x_2147_; size_t v___x_2148_; size_t v___x_2149_; lean_object* v___x_2150_; 
v___x_2146_ = l_List_appendTR___redArg(v___y_2144_, v___y_2145_);
v___x_2147_ = l_Lean_Json_mkObj(v___x_2146_);
lean_dec(v___x_2146_);
v___x_2148_ = ((size_t)1ULL);
v___x_2149_ = lean_usize_add(v_i_2127_, v___x_2148_);
v___x_2150_ = lean_array_uset(v_bs_x27_2142_, v_i_2127_, v___x_2147_);
v_i_2127_ = v___x_2149_;
v_bs_2128_ = v___x_2150_;
goto _start;
}
v___jp_2152_:
{
size_t v_sz_2154_; size_t v___x_2155_; lean_object* v_specs_2156_; lean_object* v___x_2157_; lean_object* v___x_2158_; lean_object* v___x_2160_; 
v_sz_2154_ = lean_array_size(v___y_2153_);
v___x_2155_ = ((size_t)0ULL);
v_specs_2156_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14(v_sz_2154_, v___x_2155_, v___y_2153_);
v___x_2157_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__0));
v___x_2158_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2158_, 0, v_fst_2136_);
if (v_isShared_2140_ == 0)
{
lean_ctor_set(v___x_2139_, 1, v___x_2158_);
lean_ctor_set(v___x_2139_, 0, v___x_2157_);
v___x_2160_ = v___x_2139_;
goto v_reusejp_2159_;
}
else
{
lean_object* v_reuseFailAlloc_2175_; 
v_reuseFailAlloc_2175_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2175_, 0, v___x_2157_);
lean_ctor_set(v_reuseFailAlloc_2175_, 1, v___x_2158_);
v___x_2160_ = v_reuseFailAlloc_2175_;
goto v_reusejp_2159_;
}
v_reusejp_2159_:
{
lean_object* v___x_2161_; lean_object* v___x_2162_; lean_object* v___x_2164_; 
v___x_2161_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1));
v___x_2162_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2162_, 0, v_snd_2137_);
if (v_isShared_2135_ == 0)
{
lean_ctor_set(v___x_2134_, 1, v___x_2162_);
lean_ctor_set(v___x_2134_, 0, v___x_2161_);
v___x_2164_ = v___x_2134_;
goto v_reusejp_2163_;
}
else
{
lean_object* v_reuseFailAlloc_2174_; 
v_reuseFailAlloc_2174_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2174_, 0, v___x_2161_);
lean_ctor_set(v_reuseFailAlloc_2174_, 1, v___x_2162_);
v___x_2164_ = v_reuseFailAlloc_2174_;
goto v_reusejp_2163_;
}
v_reusejp_2163_:
{
lean_object* v___x_2165_; lean_object* v___x_2166_; lean_object* v___x_2167_; lean_object* v___x_2168_; uint8_t v___x_2169_; 
v___x_2165_ = lean_box(0);
v___x_2166_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2166_, 0, v___x_2164_);
lean_ctor_set(v___x_2166_, 1, v___x_2165_);
v___x_2167_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2167_, 0, v___x_2160_);
lean_ctor_set(v___x_2167_, 1, v___x_2166_);
v___x_2168_ = lean_array_get_size(v_specs_2156_);
v___x_2169_ = lean_nat_dec_eq(v___x_2168_, v___x_2141_);
if (v___x_2169_ == 0)
{
lean_object* v___x_2170_; lean_object* v___x_2171_; lean_object* v___x_2172_; lean_object* v___x_2173_; 
v___x_2170_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2));
v___x_2171_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(v_specs_2156_);
v___x_2172_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2172_, 0, v___x_2170_);
lean_ctor_set(v___x_2172_, 1, v___x_2171_);
v___x_2173_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2173_, 0, v___x_2172_);
lean_ctor_set(v___x_2173_, 1, v___x_2165_);
v___y_2144_ = v___x_2167_;
v___y_2145_ = v___x_2173_;
goto v___jp_2143_;
}
else
{
lean_dec_ref(v_specs_2156_);
v___y_2144_ = v___x_2167_;
v___y_2145_ = v___x_2165_;
goto v___jp_2143_;
}
}
}
}
v___jp_2176_:
{
lean_object* v___x_2178_; lean_object* v___x_2179_; uint8_t v___x_2180_; 
v___x_2178_ = lean_array_get_size(v___y_2177_);
v___x_2179_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___x_2180_ = lean_nat_dec_lt(v___x_2141_, v___x_2178_);
if (v___x_2180_ == 0)
{
lean_dec_ref(v___y_2177_);
v___y_2153_ = v___x_2179_;
goto v___jp_2152_;
}
else
{
uint8_t v___x_2181_; 
v___x_2181_ = lean_nat_dec_le(v___x_2178_, v___x_2178_);
if (v___x_2181_ == 0)
{
if (v___x_2180_ == 0)
{
lean_dec_ref(v___y_2177_);
v___y_2153_ = v___x_2179_;
goto v___jp_2152_;
}
else
{
size_t v___x_2182_; size_t v___x_2183_; lean_object* v___x_2184_; 
v___x_2182_ = ((size_t)0ULL);
v___x_2183_ = lean_usize_of_nat(v___x_2178_);
v___x_2184_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_snd_2137_, v___y_2177_, v___x_2182_, v___x_2183_, v___x_2179_);
lean_dec_ref(v___y_2177_);
v___y_2153_ = v___x_2184_;
goto v___jp_2152_;
}
}
else
{
size_t v___x_2185_; size_t v___x_2186_; lean_object* v___x_2187_; 
v___x_2185_ = ((size_t)0ULL);
v___x_2186_ = lean_usize_of_nat(v___x_2178_);
v___x_2187_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_snd_2137_, v___y_2177_, v___x_2185_, v___x_2186_, v___x_2179_);
lean_dec_ref(v___y_2177_);
v___y_2153_ = v___x_2187_;
goto v___jp_2152_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___boxed(lean_object* v___x_2194_, lean_object* v_sz_2195_, lean_object* v_i_2196_, lean_object* v_bs_2197_){
_start:
{
size_t v_sz_boxed_2198_; size_t v_i_boxed_2199_; lean_object* v_res_2200_; 
v_sz_boxed_2198_ = lean_unbox_usize(v_sz_2195_);
lean_dec(v_sz_2195_);
v_i_boxed_2199_ = lean_unbox_usize(v_i_2196_);
lean_dec(v_i_2196_);
v_res_2200_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44(v___x_2194_, v_sz_boxed_2198_, v_i_boxed_2199_, v_bs_2197_);
lean_dec_ref(v___x_2194_);
return v_res_2200_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33(lean_object* v___x_2201_, size_t v_sz_2202_, size_t v_i_2203_, lean_object* v_bs_2204_){
_start:
{
uint8_t v___x_2205_; 
v___x_2205_ = lean_usize_dec_lt(v_i_2203_, v_sz_2202_);
if (v___x_2205_ == 0)
{
return v_bs_2204_;
}
else
{
lean_object* v_v_2206_; lean_object* v_snd_2207_; lean_object* v_fst_2208_; lean_object* v___x_2210_; uint8_t v_isShared_2211_; uint8_t v_isSharedCheck_2269_; 
v_v_2206_ = lean_array_uget(v_bs_2204_, v_i_2203_);
v_snd_2207_ = lean_ctor_get(v_v_2206_, 1);
v_fst_2208_ = lean_ctor_get(v_v_2206_, 0);
v_isSharedCheck_2269_ = !lean_is_exclusive(v_v_2206_);
if (v_isSharedCheck_2269_ == 0)
{
v___x_2210_ = v_v_2206_;
v_isShared_2211_ = v_isSharedCheck_2269_;
goto v_resetjp_2209_;
}
else
{
lean_inc(v_snd_2207_);
lean_inc(v_fst_2208_);
lean_dec(v_v_2206_);
v___x_2210_ = lean_box(0);
v_isShared_2211_ = v_isSharedCheck_2269_;
goto v_resetjp_2209_;
}
v_resetjp_2209_:
{
lean_object* v_fst_2212_; lean_object* v_snd_2213_; lean_object* v___x_2215_; uint8_t v_isShared_2216_; uint8_t v_isSharedCheck_2268_; 
v_fst_2212_ = lean_ctor_get(v_snd_2207_, 0);
v_snd_2213_ = lean_ctor_get(v_snd_2207_, 1);
v_isSharedCheck_2268_ = !lean_is_exclusive(v_snd_2207_);
if (v_isSharedCheck_2268_ == 0)
{
v___x_2215_ = v_snd_2207_;
v_isShared_2216_ = v_isSharedCheck_2268_;
goto v_resetjp_2214_;
}
else
{
lean_inc(v_snd_2213_);
lean_inc(v_fst_2212_);
lean_dec(v_snd_2207_);
v___x_2215_ = lean_box(0);
v_isShared_2216_ = v_isSharedCheck_2268_;
goto v_resetjp_2214_;
}
v_resetjp_2214_:
{
lean_object* v___x_2217_; lean_object* v_bs_x27_2218_; lean_object* v___y_2220_; lean_object* v___y_2221_; lean_object* v___y_2229_; lean_object* v___y_2253_; lean_object* v___x_2264_; 
v___x_2217_ = lean_unsigned_to_nat(0u);
v_bs_x27_2218_ = lean_array_uset(v_bs_2204_, v_i_2203_, v___x_2217_);
v___x_2264_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_2201_, v_fst_2208_);
lean_dec(v_fst_2208_);
if (lean_obj_tag(v___x_2264_) == 0)
{
lean_object* v___x_2265_; 
v___x_2265_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___y_2253_ = v___x_2265_;
goto v___jp_2252_;
}
else
{
lean_object* v_val_2266_; lean_object* v_csimp_2267_; 
v_val_2266_ = lean_ctor_get(v___x_2264_, 0);
lean_inc(v_val_2266_);
lean_dec_ref_known(v___x_2264_, 1);
v_csimp_2267_ = lean_ctor_get(v_val_2266_, 3);
lean_inc_ref(v_csimp_2267_);
lean_dec(v_val_2266_);
v___y_2253_ = v_csimp_2267_;
goto v___jp_2252_;
}
v___jp_2219_:
{
lean_object* v___x_2222_; lean_object* v___x_2223_; size_t v___x_2224_; size_t v___x_2225_; lean_object* v___x_2226_; lean_object* v___x_2227_; 
v___x_2222_ = l_List_appendTR___redArg(v___y_2220_, v___y_2221_);
v___x_2223_ = l_Lean_Json_mkObj(v___x_2222_);
lean_dec(v___x_2222_);
v___x_2224_ = ((size_t)1ULL);
v___x_2225_ = lean_usize_add(v_i_2203_, v___x_2224_);
v___x_2226_ = lean_array_uset(v_bs_x27_2218_, v_i_2203_, v___x_2223_);
v___x_2227_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44(v___x_2201_, v_sz_2202_, v___x_2225_, v___x_2226_);
return v___x_2227_;
}
v___jp_2228_:
{
size_t v_sz_2230_; size_t v___x_2231_; lean_object* v_specs_2232_; lean_object* v___x_2233_; lean_object* v___x_2234_; lean_object* v___x_2236_; 
v_sz_2230_ = lean_array_size(v___y_2229_);
v___x_2231_ = ((size_t)0ULL);
v_specs_2232_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__14(v_sz_2230_, v___x_2231_, v___y_2229_);
v___x_2233_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__0));
v___x_2234_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2234_, 0, v_fst_2212_);
if (v_isShared_2216_ == 0)
{
lean_ctor_set(v___x_2215_, 1, v___x_2234_);
lean_ctor_set(v___x_2215_, 0, v___x_2233_);
v___x_2236_ = v___x_2215_;
goto v_reusejp_2235_;
}
else
{
lean_object* v_reuseFailAlloc_2251_; 
v_reuseFailAlloc_2251_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2251_, 0, v___x_2233_);
lean_ctor_set(v_reuseFailAlloc_2251_, 1, v___x_2234_);
v___x_2236_ = v_reuseFailAlloc_2251_;
goto v_reusejp_2235_;
}
v_reusejp_2235_:
{
lean_object* v___x_2237_; lean_object* v___x_2238_; lean_object* v___x_2240_; 
v___x_2237_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1));
v___x_2238_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_2238_, 0, v_snd_2213_);
if (v_isShared_2211_ == 0)
{
lean_ctor_set(v___x_2210_, 1, v___x_2238_);
lean_ctor_set(v___x_2210_, 0, v___x_2237_);
v___x_2240_ = v___x_2210_;
goto v_reusejp_2239_;
}
else
{
lean_object* v_reuseFailAlloc_2250_; 
v_reuseFailAlloc_2250_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2250_, 0, v___x_2237_);
lean_ctor_set(v_reuseFailAlloc_2250_, 1, v___x_2238_);
v___x_2240_ = v_reuseFailAlloc_2250_;
goto v_reusejp_2239_;
}
v_reusejp_2239_:
{
lean_object* v___x_2241_; lean_object* v___x_2242_; lean_object* v___x_2243_; lean_object* v___x_2244_; uint8_t v___x_2245_; 
v___x_2241_ = lean_box(0);
v___x_2242_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2242_, 0, v___x_2240_);
lean_ctor_set(v___x_2242_, 1, v___x_2241_);
v___x_2243_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2243_, 0, v___x_2236_);
lean_ctor_set(v___x_2243_, 1, v___x_2242_);
v___x_2244_ = lean_array_get_size(v_specs_2232_);
v___x_2245_ = lean_nat_dec_eq(v___x_2244_, v___x_2217_);
if (v___x_2245_ == 0)
{
lean_object* v___x_2246_; lean_object* v___x_2247_; lean_object* v___x_2248_; lean_object* v___x_2249_; 
v___x_2246_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2));
v___x_2247_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(v_specs_2232_);
v___x_2248_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2248_, 0, v___x_2246_);
lean_ctor_set(v___x_2248_, 1, v___x_2247_);
v___x_2249_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2249_, 0, v___x_2248_);
lean_ctor_set(v___x_2249_, 1, v___x_2241_);
v___y_2220_ = v___x_2243_;
v___y_2221_ = v___x_2249_;
goto v___jp_2219_;
}
else
{
lean_dec_ref(v_specs_2232_);
v___y_2220_ = v___x_2243_;
v___y_2221_ = v___x_2241_;
goto v___jp_2219_;
}
}
}
}
v___jp_2252_:
{
lean_object* v___x_2254_; lean_object* v___x_2255_; uint8_t v___x_2256_; 
v___x_2254_ = lean_array_get_size(v___y_2253_);
v___x_2255_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___x_2256_ = lean_nat_dec_lt(v___x_2217_, v___x_2254_);
if (v___x_2256_ == 0)
{
lean_dec_ref(v___y_2253_);
v___y_2229_ = v___x_2255_;
goto v___jp_2228_;
}
else
{
uint8_t v___x_2257_; 
v___x_2257_ = lean_nat_dec_le(v___x_2254_, v___x_2254_);
if (v___x_2257_ == 0)
{
if (v___x_2256_ == 0)
{
lean_dec_ref(v___y_2253_);
v___y_2229_ = v___x_2255_;
goto v___jp_2228_;
}
else
{
size_t v___x_2258_; size_t v___x_2259_; lean_object* v___x_2260_; 
v___x_2258_ = ((size_t)0ULL);
v___x_2259_ = lean_usize_of_nat(v___x_2254_);
v___x_2260_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_snd_2213_, v___y_2253_, v___x_2258_, v___x_2259_, v___x_2255_);
lean_dec_ref(v___y_2253_);
v___y_2229_ = v___x_2260_;
goto v___jp_2228_;
}
}
else
{
size_t v___x_2261_; size_t v___x_2262_; lean_object* v___x_2263_; 
v___x_2261_ = ((size_t)0ULL);
v___x_2262_ = lean_usize_of_nat(v___x_2254_);
v___x_2263_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_snd_2213_, v___y_2253_, v___x_2261_, v___x_2262_, v___x_2255_);
lean_dec_ref(v___y_2253_);
v___y_2229_ = v___x_2263_;
goto v___jp_2228_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33___boxed(lean_object* v___x_2270_, lean_object* v_sz_2271_, lean_object* v_i_2272_, lean_object* v_bs_2273_){
_start:
{
size_t v_sz_boxed_2274_; size_t v_i_boxed_2275_; lean_object* v_res_2276_; 
v_sz_boxed_2274_ = lean_unbox_usize(v_sz_2271_);
lean_dec(v_sz_2271_);
v_i_boxed_2275_ = lean_unbox_usize(v_i_2272_);
lean_dec(v_i_2272_);
v_res_2276_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33(v___x_2270_, v_sz_boxed_2274_, v_i_boxed_2275_, v_bs_2273_);
lean_dec_ref(v___x_2270_);
return v_res_2276_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0(lean_object* v___x_2277_, lean_object* v___x_2278_, lean_object* v_seen_2279_, lean_object* v_roots_2280_){
_start:
{
lean_object* v_buckets_2281_; lean_object* v___x_2282_; lean_object* v___x_2283_; uint8_t v___x_2284_; 
v_buckets_2281_ = lean_ctor_get(v_seen_2279_, 1);
v___x_2282_ = lean_box(0);
v___x_2283_ = lean_array_get_size(v_buckets_2281_);
v___x_2284_ = lean_nat_dec_lt(v___x_2277_, v___x_2283_);
if (v___x_2284_ == 0)
{
uint8_t v___x_2285_; 
v___x_2285_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2278_, v_roots_2280_, v___x_2282_);
return v___x_2285_;
}
else
{
size_t v___x_2286_; size_t v___x_2287_; lean_object* v___x_2288_; uint8_t v___x_2289_; 
v___x_2286_ = lean_usize_of_nat(v___x_2283_);
v___x_2287_ = ((size_t)0ULL);
v___x_2288_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2281_, v___x_2286_, v___x_2287_, v___x_2282_);
v___x_2289_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2278_, v_roots_2280_, v___x_2288_);
lean_dec(v___x_2288_);
return v___x_2289_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0___boxed(lean_object* v___x_2290_, lean_object* v___x_2291_, lean_object* v_seen_2292_, lean_object* v_roots_2293_){
_start:
{
uint8_t v_res_2294_; lean_object* v_r_2295_; 
v_res_2294_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0(v___x_2290_, v___x_2291_, v_seen_2292_, v_roots_2293_);
lean_dec_ref(v_roots_2293_);
lean_dec_ref(v_seen_2292_);
lean_dec(v___x_2291_);
lean_dec(v___x_2290_);
v_r_2295_ = lean_box(v_res_2294_);
return v_r_2295_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41(lean_object* v_fst_2296_, lean_object* v_as_2297_, size_t v_i_2298_, size_t v_stop_2299_){
_start:
{
uint8_t v___x_2300_; 
v___x_2300_ = lean_usize_dec_eq(v_i_2298_, v_stop_2299_);
if (v___x_2300_ == 0)
{
lean_object* v___x_2301_; lean_object* v_snd_2302_; lean_object* v_snd_2303_; lean_object* v_snd_2304_; uint8_t v___x_2305_; 
v___x_2301_ = lean_array_uget_borrowed(v_as_2297_, v_i_2298_);
v_snd_2302_ = lean_ctor_get(v___x_2301_, 1);
v_snd_2303_ = lean_ctor_get(v_snd_2302_, 1);
v_snd_2304_ = lean_ctor_get(v_snd_2303_, 1);
v___x_2305_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_snd_2304_, v_fst_2296_);
if (v___x_2305_ == 0)
{
size_t v___x_2306_; size_t v___x_2307_; 
v___x_2306_ = ((size_t)1ULL);
v___x_2307_ = lean_usize_add(v_i_2298_, v___x_2306_);
v_i_2298_ = v___x_2307_;
goto _start;
}
else
{
return v___x_2305_;
}
}
else
{
uint8_t v___x_2309_; 
v___x_2309_ = 0;
return v___x_2309_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41___boxed(lean_object* v_fst_2310_, lean_object* v_as_2311_, lean_object* v_i_2312_, lean_object* v_stop_2313_){
_start:
{
size_t v_i_boxed_2314_; size_t v_stop_boxed_2315_; uint8_t v_res_2316_; lean_object* v_r_2317_; 
v_i_boxed_2314_ = lean_unbox_usize(v_i_2312_);
lean_dec(v_i_2312_);
v_stop_boxed_2315_ = lean_unbox_usize(v_stop_2313_);
lean_dec(v_stop_2313_);
v_res_2316_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41(v_fst_2310_, v_as_2311_, v_i_boxed_2314_, v_stop_boxed_2315_);
lean_dec_ref(v_as_2311_);
lean_dec_ref(v_fst_2310_);
v_r_2317_ = lean_box(v_res_2316_);
return v_r_2317_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0(lean_object* v___x_2318_, lean_object* v_seen_2319_, lean_object* v_roots_2320_){
_start:
{
lean_object* v_buckets_2321_; lean_object* v___x_2322_; lean_object* v___x_2323_; lean_object* v___x_2324_; uint8_t v___x_2325_; 
v_buckets_2321_ = lean_ctor_get(v_seen_2319_, 1);
v___x_2322_ = lean_box(0);
v___x_2323_ = lean_array_get_size(v_buckets_2321_);
v___x_2324_ = lean_unsigned_to_nat(0u);
v___x_2325_ = lean_nat_dec_lt(v___x_2324_, v___x_2323_);
if (v___x_2325_ == 0)
{
uint8_t v___x_2326_; 
v___x_2326_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2318_, v_roots_2320_, v___x_2322_);
return v___x_2326_;
}
else
{
size_t v___x_2327_; size_t v___x_2328_; lean_object* v___x_2329_; uint8_t v___x_2330_; 
v___x_2327_ = lean_usize_of_nat(v___x_2323_);
v___x_2328_ = ((size_t)0ULL);
v___x_2329_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2321_, v___x_2327_, v___x_2328_, v___x_2322_);
v___x_2330_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__22(v___x_2318_, v_roots_2320_, v___x_2329_);
lean_dec(v___x_2329_);
return v___x_2330_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0___boxed(lean_object* v___x_2331_, lean_object* v_seen_2332_, lean_object* v_roots_2333_){
_start:
{
uint8_t v_res_2334_; lean_object* v_r_2335_; 
v_res_2334_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0(v___x_2331_, v_seen_2332_, v_roots_2333_);
lean_dec_ref(v_roots_2333_);
lean_dec_ref(v_seen_2332_);
lean_dec(v___x_2331_);
v_r_2335_ = lean_box(v_res_2334_);
return v_r_2335_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42(lean_object* v_fst_2336_, uint8_t v___x_2337_, lean_object* v___x_2338_, lean_object* v_ownRoots_2339_, lean_object* v_otherLanguages_2340_, lean_object* v_as_2341_, size_t v_i_2342_, size_t v_stop_2343_){
_start:
{
uint8_t v___x_2344_; 
v___x_2344_ = lean_usize_dec_eq(v_i_2342_, v_stop_2343_);
if (v___x_2344_ == 0)
{
lean_object* v___x_2345_; lean_object* v_snd_2346_; lean_object* v_snd_2347_; lean_object* v_snd_2348_; uint8_t v___x_2349_; uint8_t v___y_2351_; uint8_t v___x_2355_; 
v___x_2345_ = lean_array_uget_borrowed(v_as_2341_, v_i_2342_);
v_snd_2346_ = lean_ctor_get(v___x_2345_, 1);
v_snd_2347_ = lean_ctor_get(v_snd_2346_, 1);
v_snd_2348_ = lean_ctor_get(v_snd_2347_, 1);
v___x_2349_ = 1;
v___x_2355_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_snd_2348_, v_fst_2336_);
if (v___x_2355_ == 0)
{
v___y_2351_ = v___x_2337_;
goto v___jp_2350_;
}
else
{
uint8_t v___x_2356_; 
v___x_2356_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0(v___x_2338_, v_snd_2348_, v_ownRoots_2339_);
if (v___x_2356_ == 0)
{
v___y_2351_ = v___x_2337_;
goto v___jp_2350_;
}
else
{
uint8_t v___x_2357_; 
v___x_2357_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___lam__0(v___x_2338_, v_snd_2348_, v_otherLanguages_2340_);
if (v___x_2357_ == 0)
{
return v___x_2349_;
}
else
{
v___y_2351_ = v___x_2337_;
goto v___jp_2350_;
}
}
}
v___jp_2350_:
{
if (v___y_2351_ == 0)
{
size_t v___x_2352_; size_t v___x_2353_; 
v___x_2352_ = ((size_t)1ULL);
v___x_2353_ = lean_usize_add(v_i_2342_, v___x_2352_);
v_i_2342_ = v___x_2353_;
goto _start;
}
else
{
return v___x_2349_;
}
}
}
else
{
uint8_t v___x_2358_; 
v___x_2358_ = 0;
return v___x_2358_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42___boxed(lean_object* v_fst_2359_, lean_object* v___x_2360_, lean_object* v___x_2361_, lean_object* v_ownRoots_2362_, lean_object* v_otherLanguages_2363_, lean_object* v_as_2364_, lean_object* v_i_2365_, lean_object* v_stop_2366_){
_start:
{
uint8_t v___x_79272__boxed_2367_; size_t v_i_boxed_2368_; size_t v_stop_boxed_2369_; uint8_t v_res_2370_; lean_object* v_r_2371_; 
v___x_79272__boxed_2367_ = lean_unbox(v___x_2360_);
v_i_boxed_2368_ = lean_unbox_usize(v_i_2365_);
lean_dec(v_i_2365_);
v_stop_boxed_2369_ = lean_unbox_usize(v_stop_2366_);
lean_dec(v_stop_2366_);
v_res_2370_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42(v_fst_2359_, v___x_79272__boxed_2367_, v___x_2361_, v_ownRoots_2362_, v_otherLanguages_2363_, v_as_2364_, v_i_boxed_2368_, v_stop_boxed_2369_);
lean_dec_ref(v_as_2364_);
lean_dec_ref(v_otherLanguages_2363_);
lean_dec_ref(v_ownRoots_2362_);
lean_dec(v___x_2361_);
lean_dec_ref(v_fst_2359_);
v_r_2371_ = lean_box(v_res_2370_);
return v_r_2371_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40(lean_object* v___x_2388_, uint8_t v___y_2389_, lean_object* v___x_2390_, lean_object* v_x_2391_){
_start:
{
if (lean_obj_tag(v_x_2391_) == 0)
{
uint8_t v___x_2392_; 
v___x_2392_ = 0;
return v___x_2392_;
}
else
{
lean_object* v_head_2393_; lean_object* v_tail_2394_; uint8_t v___y_2396_; uint8_t v___x_2398_; 
v_head_2393_ = lean_ctor_get(v_x_2391_, 0);
v_tail_2394_ = lean_ctor_get(v_x_2391_, 1);
v___x_2398_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_2390_, v_head_2393_);
if (v___x_2398_ == 0)
{
lean_object* v___x_2399_; uint8_t v___x_2400_; lean_object* v___x_2401_; lean_object* v___x_2402_; lean_object* v___x_2403_; lean_object* v___x_2404_; 
v___x_2399_ = lean_unsigned_to_nat(0u);
v___x_2400_ = lean_nat_dec_eq(v___x_2388_, v___x_2399_);
v___x_2401_ = lean_box(0);
v___x_2402_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_2403_ = l_String_splitOnAux(v_head_2393_, v___x_2402_, v___x_2399_, v___x_2399_, v___x_2399_, v___x_2401_);
v___x_2404_ = l_List_head_x3f___redArg(v___x_2403_);
lean_dec(v___x_2403_);
if (lean_obj_tag(v___x_2404_) == 0)
{
v___y_2396_ = v___x_2400_;
goto v___jp_2395_;
}
else
{
lean_object* v_val_2405_; lean_object* v_toolchainRoots_2406_; uint8_t v___x_2407_; 
v_val_2405_ = lean_ctor_get(v___x_2404_, 0);
lean_inc(v_val_2405_);
lean_dec_ref_known(v___x_2404_, 1);
v_toolchainRoots_2406_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___closed__7));
v___x_2407_ = l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(v_val_2405_, v_toolchainRoots_2406_);
lean_dec(v_val_2405_);
if (v___x_2407_ == 0)
{
v___y_2396_ = v___x_2400_;
goto v___jp_2395_;
}
else
{
v___y_2396_ = v___y_2389_;
goto v___jp_2395_;
}
}
}
else
{
v___y_2396_ = v___y_2389_;
goto v___jp_2395_;
}
v___jp_2395_:
{
if (v___y_2396_ == 0)
{
v_x_2391_ = v_tail_2394_;
goto _start;
}
else
{
return v___y_2396_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40___boxed(lean_object* v___x_2408_, lean_object* v___y_2409_, lean_object* v___x_2410_, lean_object* v_x_2411_){
_start:
{
uint8_t v___y_79343__boxed_2412_; uint8_t v_res_2413_; lean_object* v_r_2414_; 
v___y_79343__boxed_2412_ = lean_unbox(v___y_2409_);
v_res_2413_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40(v___x_2408_, v___y_79343__boxed_2412_, v___x_2410_, v_x_2411_);
lean_dec(v_x_2411_);
lean_dec_ref(v___x_2410_);
lean_dec(v___x_2408_);
v_r_2414_ = lean_box(v_res_2413_);
return v_r_2414_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43(lean_object* v_built_2415_, uint8_t v___y_2416_, lean_object* v___x_2417_, uint8_t v___y_2418_, lean_object* v_scan_2419_, lean_object* v___x_2420_, lean_object* v___y_2421_, lean_object* v_otherLanguages_2422_, lean_object* v_ownRoots_2423_, lean_object* v_reach_2424_, lean_object* v___x_2425_, lean_object* v_as_2426_, size_t v_sz_2427_, size_t v_i_2428_, lean_object* v_b_2429_){
_start:
{
lean_object* v_a_2432_; uint8_t v___x_2436_; 
v___x_2436_ = lean_usize_dec_lt(v_i_2428_, v_sz_2427_);
if (v___x_2436_ == 0)
{
lean_object* v___x_2437_; lean_object* v___x_2438_; 
lean_dec(v___x_2425_);
v___x_2437_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2437_, 0, v_b_2429_);
v___x_2438_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2438_, 0, v___x_2437_);
return v___x_2438_;
}
else
{
lean_object* v_a_2439_; lean_object* v_fst_2440_; lean_object* v_snd_2441_; lean_object* v_snd_2442_; lean_object* v_snd_2443_; lean_object* v___x_2445_; uint8_t v_isShared_2446_; uint8_t v_isSharedCheck_2537_; 
v_a_2439_ = lean_array_uget_borrowed(v_as_2426_, v_i_2428_);
v_fst_2440_ = lean_ctor_get(v_a_2439_, 0);
v_snd_2441_ = lean_ctor_get(v_fst_2440_, 1);
v_snd_2442_ = lean_ctor_get(v_a_2439_, 1);
lean_inc(v_snd_2442_);
v_snd_2443_ = lean_ctor_get(v_snd_2442_, 1);
v_isSharedCheck_2537_ = !lean_is_exclusive(v_snd_2442_);
if (v_isSharedCheck_2537_ == 0)
{
lean_object* v_unused_2538_; 
v_unused_2538_ = lean_ctor_get(v_snd_2442_, 0);
lean_dec(v_unused_2538_);
v___x_2445_ = v_snd_2442_;
v_isShared_2446_ = v_isSharedCheck_2537_;
goto v_resetjp_2444_;
}
else
{
lean_inc(v_snd_2443_);
lean_dec(v_snd_2442_);
v___x_2445_ = lean_box(0);
v_isShared_2446_ = v_isSharedCheck_2537_;
goto v_resetjp_2444_;
}
v_resetjp_2444_:
{
lean_object* v_snd_2447_; lean_object* v_fst_2448_; lean_object* v_snd_2449_; lean_object* v_fst_2450_; lean_object* v___x_2452_; uint8_t v_isShared_2453_; uint8_t v_isSharedCheck_2535_; 
v_snd_2447_ = lean_ctor_get(v_snd_2443_, 1);
lean_inc(v_snd_2447_);
v_fst_2448_ = lean_ctor_get(v_fst_2440_, 0);
v_snd_2449_ = lean_ctor_get(v_snd_2441_, 1);
v_fst_2450_ = lean_ctor_get(v_snd_2443_, 0);
v_isSharedCheck_2535_ = !lean_is_exclusive(v_snd_2443_);
if (v_isSharedCheck_2535_ == 0)
{
lean_object* v_unused_2536_; 
v_unused_2536_ = lean_ctor_get(v_snd_2443_, 1);
lean_dec(v_unused_2536_);
v___x_2452_ = v_snd_2443_;
v_isShared_2453_ = v_isSharedCheck_2535_;
goto v_resetjp_2451_;
}
else
{
lean_inc(v_fst_2450_);
lean_dec(v_snd_2443_);
v___x_2452_ = lean_box(0);
v_isShared_2453_ = v_isSharedCheck_2535_;
goto v_resetjp_2451_;
}
v_resetjp_2451_:
{
lean_object* v_fst_2454_; lean_object* v_snd_2455_; lean_object* v___x_2457_; uint8_t v_isShared_2458_; uint8_t v_isSharedCheck_2534_; 
v_fst_2454_ = lean_ctor_get(v_snd_2447_, 0);
v_snd_2455_ = lean_ctor_get(v_snd_2447_, 1);
v_isSharedCheck_2534_ = !lean_is_exclusive(v_snd_2447_);
if (v_isSharedCheck_2534_ == 0)
{
v___x_2457_ = v_snd_2447_;
v_isShared_2458_ = v_isSharedCheck_2534_;
goto v_resetjp_2456_;
}
else
{
lean_inc(v_snd_2455_);
lean_inc(v_fst_2454_);
lean_dec(v_snd_2447_);
v___x_2457_ = lean_box(0);
v_isShared_2458_ = v_isSharedCheck_2534_;
goto v_resetjp_2456_;
}
v_resetjp_2456_:
{
lean_object* v_fst_2459_; lean_object* v_snd_2460_; lean_object* v___x_2462_; uint8_t v_isShared_2463_; uint8_t v_isSharedCheck_2533_; 
v_fst_2459_ = lean_ctor_get(v_b_2429_, 0);
v_snd_2460_ = lean_ctor_get(v_b_2429_, 1);
v_isSharedCheck_2533_ = !lean_is_exclusive(v_b_2429_);
if (v_isSharedCheck_2533_ == 0)
{
v___x_2462_ = v_b_2429_;
v_isShared_2463_ = v_isSharedCheck_2533_;
goto v_resetjp_2461_;
}
else
{
lean_inc(v_snd_2460_);
lean_inc(v_fst_2459_);
lean_dec(v_b_2429_);
v___x_2462_ = lean_box(0);
v_isShared_2463_ = v_isSharedCheck_2533_;
goto v_resetjp_2461_;
}
v_resetjp_2461_:
{
lean_object* v___x_2481_; uint8_t v___y_2489_; uint8_t v___x_2492_; 
v___x_2481_ = lean_unsigned_to_nat(0u);
v___x_2492_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0(v___x_2481_, v___x_2417_, v_snd_2455_, v_otherLanguages_2422_);
if (v___x_2492_ == 0)
{
uint8_t v_foreign_2493_; uint8_t v___y_2498_; lean_object* v___y_2500_; uint8_t v___y_2501_; lean_object* v___y_2502_; uint8_t v___y_2505_; uint8_t v___y_2517_; uint8_t v___x_2523_; lean_object* v___y_2525_; 
v_foreign_2493_ = lean_nat_dec_eq(v___x_2417_, v___x_2481_);
v___x_2523_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___lam__0(v___x_2481_, v___x_2417_, v_snd_2455_, v_ownRoots_2423_);
if (v___x_2523_ == 0)
{
uint8_t v___x_2530_; 
v___x_2530_ = lean_nat_dec_lt(v___x_2481_, v___x_2425_);
if (v___x_2530_ == 0)
{
v___y_2517_ = v___x_2530_;
goto v___jp_2516_;
}
else
{
lean_object* v___x_2531_; uint8_t v___x_2532_; 
v___x_2531_ = lean_array_get_size(v_reach_2424_);
v___x_2532_ = lean_nat_dec_le(v___x_2425_, v___x_2531_);
if (v___x_2532_ == 0)
{
v___y_2525_ = v___x_2531_;
goto v___jp_2524_;
}
else
{
lean_inc(v___x_2425_);
v___y_2525_ = v___x_2425_;
goto v___jp_2524_;
}
}
}
else
{
lean_dec(v_snd_2455_);
goto v___jp_2494_;
}
v___jp_2494_:
{
if (v___y_2416_ == 0)
{
lean_dec(v_fst_2454_);
lean_del_object(v___x_2445_);
v___y_2489_ = v_foreign_2493_;
goto v___jp_2488_;
}
else
{
uint8_t v___x_2495_; 
v___x_2495_ = lean_unbox(v_fst_2454_);
if (v___x_2495_ == 0)
{
uint8_t v___x_2496_; 
lean_del_object(v___x_2445_);
v___x_2496_ = lean_unbox(v_fst_2454_);
lean_dec(v_fst_2454_);
v___y_2489_ = v___x_2496_;
goto v___jp_2488_;
}
else
{
lean_del_object(v___x_2462_);
lean_del_object(v___x_2457_);
lean_dec(v_fst_2454_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2477_;
}
}
}
v___jp_2497_:
{
if (v___y_2498_ == 0)
{
goto v___jp_2494_;
}
else
{
lean_del_object(v___x_2462_);
lean_del_object(v___x_2457_);
lean_dec(v_fst_2454_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2477_;
}
}
v___jp_2499_:
{
uint8_t v___x_2503_; 
v___x_2503_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__40(v___y_2500_, v___y_2501_, v___x_2420_, v___y_2502_);
lean_dec(v___y_2502_);
lean_dec(v___y_2500_);
v___y_2498_ = v___x_2503_;
goto v___jp_2497_;
}
v___jp_2504_:
{
if (v___y_2418_ == 0)
{
lean_dec(v_snd_2455_);
v___y_2498_ = v___y_2505_;
goto v___jp_2497_;
}
else
{
lean_object* v_require_2506_; lean_object* v___x_2507_; uint8_t v___x_2508_; 
v_require_2506_ = lean_ctor_get(v_scan_2419_, 1);
v___x_2507_ = lean_array_get_size(v_require_2506_);
v___x_2508_ = lean_nat_dec_eq(v___x_2507_, v___x_2481_);
if (v___x_2508_ == 0)
{
lean_dec(v_snd_2455_);
v___y_2498_ = v___y_2505_;
goto v___jp_2497_;
}
else
{
lean_object* v_buckets_2509_; lean_object* v___x_2510_; lean_object* v___x_2511_; uint8_t v___x_2512_; 
v_buckets_2509_ = lean_ctor_get(v_snd_2455_, 1);
lean_inc_ref(v_buckets_2509_);
lean_dec(v_snd_2455_);
v___x_2510_ = lean_box(0);
v___x_2511_ = lean_array_get_size(v_buckets_2509_);
v___x_2512_ = lean_nat_dec_lt(v___x_2481_, v___x_2511_);
if (v___x_2512_ == 0)
{
lean_dec_ref(v_buckets_2509_);
v___y_2500_ = v___x_2507_;
v___y_2501_ = v___y_2505_;
v___y_2502_ = v___x_2510_;
goto v___jp_2499_;
}
else
{
size_t v___x_2513_; size_t v___x_2514_; lean_object* v___x_2515_; 
v___x_2513_ = lean_usize_of_nat(v___x_2511_);
v___x_2514_ = ((size_t)0ULL);
v___x_2515_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2509_, v___x_2513_, v___x_2514_, v___x_2510_);
lean_dec_ref(v_buckets_2509_);
v___y_2500_ = v___x_2507_;
v___y_2501_ = v___y_2505_;
v___y_2502_ = v___x_2515_;
goto v___jp_2499_;
}
}
}
}
v___jp_2516_:
{
lean_object* v___x_2518_; uint8_t v___x_2519_; 
v___x_2518_ = lean_array_get_size(v___y_2421_);
v___x_2519_ = lean_nat_dec_lt(v___x_2481_, v___x_2518_);
if (v___x_2519_ == 0)
{
v___y_2505_ = v___y_2517_;
goto v___jp_2504_;
}
else
{
if (v___x_2519_ == 0)
{
v___y_2505_ = v___y_2517_;
goto v___jp_2504_;
}
else
{
size_t v___x_2520_; size_t v___x_2521_; uint8_t v___x_2522_; 
v___x_2520_ = ((size_t)0ULL);
v___x_2521_ = lean_usize_of_nat(v___x_2518_);
v___x_2522_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__41(v_fst_2448_, v___y_2421_, v___x_2520_, v___x_2521_);
if (v___x_2522_ == 0)
{
v___y_2505_ = v___y_2517_;
goto v___jp_2504_;
}
else
{
lean_del_object(v___x_2462_);
lean_del_object(v___x_2457_);
lean_dec(v_snd_2455_);
lean_dec(v_fst_2454_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2477_;
}
}
}
}
v___jp_2524_:
{
uint8_t v___x_2526_; 
v___x_2526_ = lean_nat_dec_lt(v___x_2481_, v___y_2525_);
if (v___x_2526_ == 0)
{
lean_dec(v___y_2525_);
v___y_2517_ = v___x_2526_;
goto v___jp_2516_;
}
else
{
size_t v___x_2527_; size_t v___x_2528_; uint8_t v___x_2529_; 
v___x_2527_ = ((size_t)0ULL);
v___x_2528_ = lean_usize_of_nat(v___y_2525_);
lean_dec(v___y_2525_);
v___x_2529_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__42(v_fst_2448_, v___x_2523_, v___x_2417_, v_ownRoots_2423_, v_otherLanguages_2422_, v_reach_2424_, v___x_2527_, v___x_2528_);
if (v___x_2529_ == 0)
{
v___y_2517_ = v___x_2529_;
goto v___jp_2516_;
}
else
{
lean_dec(v_snd_2455_);
goto v___jp_2494_;
}
}
}
}
else
{
lean_del_object(v___x_2462_);
lean_del_object(v___x_2457_);
lean_dec(v_snd_2455_);
lean_dec(v_fst_2454_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2477_;
}
v___jp_2464_:
{
lean_object* v___x_2465_; lean_object* v___x_2467_; 
lean_inc(v_snd_2449_);
v___x_2465_ = lean_array_push(v_fst_2459_, v_snd_2449_);
if (v_isShared_2463_ == 0)
{
lean_ctor_set(v___x_2462_, 0, v___x_2465_);
v___x_2467_ = v___x_2462_;
goto v_reusejp_2466_;
}
else
{
lean_object* v_reuseFailAlloc_2468_; 
v_reuseFailAlloc_2468_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2468_, 0, v___x_2465_);
lean_ctor_set(v_reuseFailAlloc_2468_, 1, v_snd_2460_);
v___x_2467_ = v_reuseFailAlloc_2468_;
goto v_reusejp_2466_;
}
v_reusejp_2466_:
{
v_a_2432_ = v___x_2467_;
goto v___jp_2431_;
}
}
v___jp_2469_:
{
lean_object* v___x_2471_; 
lean_inc(v_snd_2449_);
lean_inc(v_fst_2448_);
if (v_isShared_2458_ == 0)
{
lean_ctor_set(v___x_2457_, 1, v_snd_2449_);
lean_ctor_set(v___x_2457_, 0, v_fst_2448_);
v___x_2471_ = v___x_2457_;
goto v_reusejp_2470_;
}
else
{
lean_object* v_reuseFailAlloc_2476_; 
v_reuseFailAlloc_2476_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2476_, 0, v_fst_2448_);
lean_ctor_set(v_reuseFailAlloc_2476_, 1, v_snd_2449_);
v___x_2471_ = v_reuseFailAlloc_2476_;
goto v_reusejp_2470_;
}
v_reusejp_2470_:
{
lean_object* v___x_2472_; lean_object* v___x_2474_; 
v___x_2472_ = lean_array_push(v_snd_2460_, v___x_2471_);
if (v_isShared_2453_ == 0)
{
lean_ctor_set(v___x_2452_, 1, v___x_2472_);
lean_ctor_set(v___x_2452_, 0, v_fst_2459_);
v___x_2474_ = v___x_2452_;
goto v_reusejp_2473_;
}
else
{
lean_object* v_reuseFailAlloc_2475_; 
v_reuseFailAlloc_2475_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2475_, 0, v_fst_2459_);
lean_ctor_set(v_reuseFailAlloc_2475_, 1, v___x_2472_);
v___x_2474_ = v_reuseFailAlloc_2475_;
goto v_reusejp_2473_;
}
v_reusejp_2473_:
{
v_a_2432_ = v___x_2474_;
goto v___jp_2431_;
}
}
}
v___jp_2477_:
{
lean_object* v___x_2479_; 
if (v_isShared_2446_ == 0)
{
lean_ctor_set(v___x_2445_, 1, v_snd_2460_);
lean_ctor_set(v___x_2445_, 0, v_fst_2459_);
v___x_2479_ = v___x_2445_;
goto v_reusejp_2478_;
}
else
{
lean_object* v_reuseFailAlloc_2480_; 
v_reuseFailAlloc_2480_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2480_, 0, v_fst_2459_);
lean_ctor_set(v_reuseFailAlloc_2480_, 1, v_snd_2460_);
v___x_2479_ = v_reuseFailAlloc_2480_;
goto v_reusejp_2478_;
}
v_reusejp_2478_:
{
v_a_2432_ = v___x_2479_;
goto v___jp_2431_;
}
}
v___jp_2482_:
{
lean_object* v___x_2483_; uint8_t v___x_2484_; 
v___x_2483_ = lean_array_get_size(v_fst_2450_);
v___x_2484_ = lean_nat_dec_lt(v___x_2481_, v___x_2483_);
if (v___x_2484_ == 0)
{
lean_del_object(v___x_2457_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2464_;
}
else
{
if (v___x_2484_ == 0)
{
lean_del_object(v___x_2457_);
lean_del_object(v___x_2452_);
lean_dec(v_fst_2450_);
goto v___jp_2464_;
}
else
{
size_t v___x_2485_; size_t v___x_2486_; uint8_t v___x_2487_; 
v___x_2485_ = ((size_t)0ULL);
v___x_2486_ = lean_usize_of_nat(v___x_2483_);
v___x_2487_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_late_spec__3(v_built_2415_, v_fst_2450_, v___x_2485_, v___x_2486_);
lean_dec(v_fst_2450_);
if (v___x_2487_ == 0)
{
lean_del_object(v___x_2457_);
lean_del_object(v___x_2452_);
goto v___jp_2464_;
}
else
{
lean_del_object(v___x_2462_);
goto v___jp_2469_;
}
}
}
}
v___jp_2488_:
{
lean_object* v___x_2490_; uint8_t v___x_2491_; 
v___x_2490_ = lean_array_get_size(v_fst_2450_);
v___x_2491_ = lean_nat_dec_eq(v___x_2490_, v___x_2481_);
if (v___x_2491_ == 0)
{
goto v___jp_2482_;
}
else
{
if (v___y_2489_ == 0)
{
lean_del_object(v___x_2462_);
lean_dec(v_fst_2450_);
goto v___jp_2469_;
}
else
{
goto v___jp_2482_;
}
}
}
}
}
}
}
}
v___jp_2431_:
{
size_t v___x_2433_; size_t v___x_2434_; 
v___x_2433_ = ((size_t)1ULL);
v___x_2434_ = lean_usize_add(v_i_2428_, v___x_2433_);
v_i_2428_ = v___x_2434_;
v_b_2429_ = v_a_2432_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43___boxed(lean_object* v_built_2539_, lean_object* v___y_2540_, lean_object* v___x_2541_, lean_object* v___y_2542_, lean_object* v_scan_2543_, lean_object* v___x_2544_, lean_object* v___y_2545_, lean_object* v_otherLanguages_2546_, lean_object* v_ownRoots_2547_, lean_object* v_reach_2548_, lean_object* v___x_2549_, lean_object* v_as_2550_, lean_object* v_sz_2551_, lean_object* v_i_2552_, lean_object* v_b_2553_, lean_object* v___y_2554_){
_start:
{
uint8_t v___y_79399__boxed_2555_; uint8_t v___y_79401__boxed_2556_; size_t v_sz_boxed_2557_; size_t v_i_boxed_2558_; lean_object* v_res_2559_; 
v___y_79399__boxed_2555_ = lean_unbox(v___y_2540_);
v___y_79401__boxed_2556_ = lean_unbox(v___y_2542_);
v_sz_boxed_2557_ = lean_unbox_usize(v_sz_2551_);
lean_dec(v_sz_2551_);
v_i_boxed_2558_ = lean_unbox_usize(v_i_2552_);
lean_dec(v_i_2552_);
v_res_2559_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43(v_built_2539_, v___y_79399__boxed_2555_, v___x_2541_, v___y_79401__boxed_2556_, v_scan_2543_, v___x_2544_, v___y_2545_, v_otherLanguages_2546_, v_ownRoots_2547_, v_reach_2548_, v___x_2549_, v_as_2550_, v_sz_boxed_2557_, v_i_boxed_2558_, v_b_2553_);
lean_dec_ref(v_as_2550_);
lean_dec_ref(v_reach_2548_);
lean_dec_ref(v_ownRoots_2547_);
lean_dec_ref(v_otherLanguages_2546_);
lean_dec_ref(v___y_2545_);
lean_dec_ref(v___x_2544_);
lean_dec_ref(v_scan_2543_);
lean_dec(v___x_2541_);
lean_dec_ref(v_built_2539_);
return v_res_2559_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__18(lean_object* v_a_2560_, lean_object* v_a_2561_){
_start:
{
if (lean_obj_tag(v_a_2560_) == 0)
{
lean_object* v___x_2562_; 
v___x_2562_ = l_List_reverse___redArg(v_a_2561_);
return v___x_2562_;
}
else
{
lean_object* v_head_2563_; lean_object* v_snd_2564_; lean_object* v_tail_2565_; lean_object* v___x_2567_; uint8_t v_isShared_2568_; uint8_t v_isSharedCheck_2584_; 
v_head_2563_ = lean_ctor_get(v_a_2560_, 0);
lean_inc(v_head_2563_);
v_snd_2564_ = lean_ctor_get(v_head_2563_, 1);
lean_inc(v_snd_2564_);
v_tail_2565_ = lean_ctor_get(v_a_2560_, 1);
v_isSharedCheck_2584_ = !lean_is_exclusive(v_a_2560_);
if (v_isSharedCheck_2584_ == 0)
{
lean_object* v_unused_2585_; 
v_unused_2585_ = lean_ctor_get(v_a_2560_, 0);
lean_dec(v_unused_2585_);
v___x_2567_ = v_a_2560_;
v_isShared_2568_ = v_isSharedCheck_2584_;
goto v_resetjp_2566_;
}
else
{
lean_inc(v_tail_2565_);
lean_dec(v_a_2560_);
v___x_2567_ = lean_box(0);
v_isShared_2568_ = v_isSharedCheck_2584_;
goto v_resetjp_2566_;
}
v_resetjp_2566_:
{
lean_object* v_fst_2569_; lean_object* v_snd_2570_; lean_object* v___x_2572_; uint8_t v_isShared_2573_; uint8_t v_isSharedCheck_2582_; 
v_fst_2569_ = lean_ctor_get(v_head_2563_, 0);
lean_inc(v_fst_2569_);
lean_dec(v_head_2563_);
v_snd_2570_ = lean_ctor_get(v_snd_2564_, 1);
v_isSharedCheck_2582_ = !lean_is_exclusive(v_snd_2564_);
if (v_isSharedCheck_2582_ == 0)
{
lean_object* v_unused_2583_; 
v_unused_2583_ = lean_ctor_get(v_snd_2564_, 0);
lean_dec(v_unused_2583_);
v___x_2572_ = v_snd_2564_;
v_isShared_2573_ = v_isSharedCheck_2582_;
goto v_resetjp_2571_;
}
else
{
lean_inc(v_snd_2570_);
lean_dec(v_snd_2564_);
v___x_2572_ = lean_box(0);
v_isShared_2573_ = v_isSharedCheck_2582_;
goto v_resetjp_2571_;
}
v_resetjp_2571_:
{
lean_object* v___x_2574_; lean_object* v___x_2576_; 
v___x_2574_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(v_snd_2570_);
lean_dec(v_snd_2570_);
if (v_isShared_2573_ == 0)
{
lean_ctor_set(v___x_2572_, 1, v___x_2574_);
lean_ctor_set(v___x_2572_, 0, v_fst_2569_);
v___x_2576_ = v___x_2572_;
goto v_reusejp_2575_;
}
else
{
lean_object* v_reuseFailAlloc_2581_; 
v_reuseFailAlloc_2581_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2581_, 0, v_fst_2569_);
lean_ctor_set(v_reuseFailAlloc_2581_, 1, v___x_2574_);
v___x_2576_ = v_reuseFailAlloc_2581_;
goto v_reusejp_2575_;
}
v_reusejp_2575_:
{
lean_object* v___x_2578_; 
if (v_isShared_2568_ == 0)
{
lean_ctor_set(v___x_2567_, 1, v_a_2561_);
lean_ctor_set(v___x_2567_, 0, v___x_2576_);
v___x_2578_ = v___x_2567_;
goto v_reusejp_2577_;
}
else
{
lean_object* v_reuseFailAlloc_2580_; 
v_reuseFailAlloc_2580_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2580_, 0, v___x_2576_);
lean_ctor_set(v_reuseFailAlloc_2580_, 1, v_a_2561_);
v___x_2578_ = v_reuseFailAlloc_2580_;
goto v_reusejp_2577_;
}
v_reusejp_2577_:
{
v_a_2560_ = v_tail_2565_;
v_a_2561_ = v___x_2578_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49(lean_object* v_backend_2586_, lean_object* v_as_2587_, size_t v_i_2588_, size_t v_stop_2589_, lean_object* v_b_2590_){
_start:
{
lean_object* v___y_2592_; uint8_t v___x_2596_; 
v___x_2596_ = lean_usize_dec_eq(v_i_2588_, v_stop_2589_);
if (v___x_2596_ == 0)
{
lean_object* v___x_2597_; lean_object* v_name_2598_; lean_object* v_lang_2599_; uint8_t v___x_2600_; 
v___x_2597_ = lean_array_uget_borrowed(v_as_2587_, v_i_2588_);
v_name_2598_ = lean_ctor_get(v___x_2597_, 0);
v_lang_2599_ = lean_ctor_get(v_backend_2586_, 0);
v___x_2600_ = lean_string_dec_eq(v_name_2598_, v_lang_2599_);
if (v___x_2600_ == 0)
{
lean_object* v___x_2601_; 
lean_inc(v___x_2597_);
v___x_2601_ = lean_array_push(v_b_2590_, v___x_2597_);
v___y_2592_ = v___x_2601_;
goto v___jp_2591_;
}
else
{
v___y_2592_ = v_b_2590_;
goto v___jp_2591_;
}
}
else
{
return v_b_2590_;
}
v___jp_2591_:
{
size_t v___x_2593_; size_t v___x_2594_; 
v___x_2593_ = ((size_t)1ULL);
v___x_2594_ = lean_usize_add(v_i_2588_, v___x_2593_);
v_i_2588_ = v___x_2594_;
v_b_2590_ = v___y_2592_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49___boxed(lean_object* v_backend_2602_, lean_object* v_as_2603_, lean_object* v_i_2604_, lean_object* v_stop_2605_, lean_object* v_b_2606_){
_start:
{
size_t v_i_boxed_2607_; size_t v_stop_boxed_2608_; lean_object* v_res_2609_; 
v_i_boxed_2607_ = lean_unbox_usize(v_i_2604_);
lean_dec(v_i_2604_);
v_stop_boxed_2608_ = lean_unbox_usize(v_stop_2605_);
lean_dec(v_stop_2605_);
v_res_2609_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49(v_backend_2602_, v_as_2603_, v_i_boxed_2607_, v_stop_boxed_2608_, v_b_2606_);
lean_dec_ref(v_as_2603_);
lean_dec_ref(v_backend_2602_);
return v_res_2609_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15(lean_object* v___y_2610_, lean_object* v___x_2611_, size_t v_sz_2612_, size_t v_i_2613_, lean_object* v_bs_2614_){
_start:
{
uint8_t v___x_2615_; 
v___x_2615_ = lean_usize_dec_lt(v_i_2613_, v_sz_2612_);
if (v___x_2615_ == 0)
{
lean_dec_ref(v___x_2611_);
lean_dec_ref(v___y_2610_);
return v_bs_2614_;
}
else
{
lean_object* v_v_2616_; lean_object* v___x_2617_; lean_object* v_bs_x27_2618_; lean_object* v___x_2619_; lean_object* v___x_2620_; size_t v___x_2621_; size_t v___x_2622_; lean_object* v___x_2623_; 
v_v_2616_ = lean_array_uget(v_bs_2614_, v_i_2613_);
v___x_2617_ = lean_unsigned_to_nat(0u);
v_bs_x27_2618_ = lean_array_uset(v_bs_2614_, v_i_2613_, v___x_2617_);
lean_inc_ref(v___y_2610_);
v___x_2619_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2619_, 0, v___y_2610_);
lean_ctor_set(v___x_2619_, 1, v_v_2616_);
lean_inc_ref(v___x_2611_);
v___x_2620_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2620_, 0, v___x_2611_);
lean_ctor_set(v___x_2620_, 1, v___x_2619_);
v___x_2621_ = ((size_t)1ULL);
v___x_2622_ = lean_usize_add(v_i_2613_, v___x_2621_);
v___x_2623_ = lean_array_uset(v_bs_x27_2618_, v_i_2613_, v___x_2620_);
v_i_2613_ = v___x_2622_;
v_bs_2614_ = v___x_2623_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15___boxed(lean_object* v___y_2625_, lean_object* v___x_2626_, lean_object* v_sz_2627_, lean_object* v_i_2628_, lean_object* v_bs_2629_){
_start:
{
size_t v_sz_boxed_2630_; size_t v_i_boxed_2631_; lean_object* v_res_2632_; 
v_sz_boxed_2630_ = lean_unbox_usize(v_sz_2627_);
lean_dec(v_sz_2627_);
v_i_boxed_2631_ = lean_unbox_usize(v_i_2628_);
lean_dec(v_i_2628_);
v_res_2632_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15(v___y_2625_, v___x_2626_, v_sz_boxed_2630_, v_i_boxed_2631_, v_bs_2629_);
return v_res_2632_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37(lean_object* v___x_2633_, lean_object* v_as_2634_, size_t v_i_2635_, size_t v_stop_2636_, lean_object* v_b_2637_){
_start:
{
uint8_t v___x_2638_; 
v___x_2638_ = lean_usize_dec_eq(v_i_2635_, v_stop_2636_);
if (v___x_2638_ == 0)
{
lean_object* v___x_2639_; lean_object* v_id_2640_; lean_object* v_labels_2641_; lean_object* v___y_2643_; lean_object* v___x_2651_; 
v___x_2639_ = lean_array_uget_borrowed(v_as_2634_, v_i_2635_);
v_id_2640_ = lean_ctor_get(v___x_2639_, 0);
v_labels_2641_ = lean_ctor_get(v___x_2639_, 1);
v___x_2651_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_2633_, v_id_2640_);
if (lean_obj_tag(v___x_2651_) == 0)
{
lean_object* v___x_2652_; 
v___x_2652_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___y_2643_ = v___x_2652_;
goto v___jp_2642_;
}
else
{
lean_object* v_val_2653_; lean_object* v_model_2654_; 
v_val_2653_ = lean_ctor_get(v___x_2651_, 0);
lean_inc(v_val_2653_);
lean_dec_ref_known(v___x_2651_, 1);
v_model_2654_ = lean_ctor_get(v_val_2653_, 1);
lean_inc_ref(v_model_2654_);
lean_dec(v_val_2653_);
v___y_2643_ = v_model_2654_;
goto v___jp_2642_;
}
v___jp_2642_:
{
size_t v_sz_2644_; size_t v___x_2645_; lean_object* v___x_2646_; lean_object* v___x_2647_; size_t v___x_2648_; size_t v___x_2649_; 
v_sz_2644_ = lean_array_size(v_labels_2641_);
v___x_2645_ = ((size_t)0ULL);
lean_inc_ref(v_labels_2641_);
lean_inc_ref(v_id_2640_);
v___x_2646_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__15(v___y_2643_, v_id_2640_, v_sz_2644_, v___x_2645_, v_labels_2641_);
v___x_2647_ = l_Array_append___redArg(v_b_2637_, v___x_2646_);
lean_dec_ref(v___x_2646_);
v___x_2648_ = ((size_t)1ULL);
v___x_2649_ = lean_usize_add(v_i_2635_, v___x_2648_);
v_i_2635_ = v___x_2649_;
v_b_2637_ = v___x_2647_;
goto _start;
}
}
else
{
return v_b_2637_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37___boxed(lean_object* v___x_2655_, lean_object* v_as_2656_, lean_object* v_i_2657_, lean_object* v_stop_2658_, lean_object* v_b_2659_){
_start:
{
size_t v_i_boxed_2660_; size_t v_stop_boxed_2661_; lean_object* v_res_2662_; 
v_i_boxed_2660_ = lean_unbox_usize(v_i_2657_);
lean_dec(v_i_2657_);
v_stop_boxed_2661_ = lean_unbox_usize(v_stop_2658_);
lean_dec(v_stop_2658_);
v_res_2662_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37(v___x_2655_, v_as_2656_, v_i_boxed_2660_, v_stop_boxed_2661_, v_b_2659_);
lean_dec_ref(v_as_2656_);
lean_dec_ref(v___x_2655_);
return v_res_2662_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg(lean_object* v_a_2663_, lean_object* v_x_2664_){
_start:
{
if (lean_obj_tag(v_x_2664_) == 0)
{
lean_object* v___x_2665_; 
v___x_2665_ = lean_box(0);
return v___x_2665_;
}
else
{
lean_object* v_key_2666_; lean_object* v_value_2667_; lean_object* v_tail_2668_; lean_object* v_fst_2669_; lean_object* v_snd_2670_; lean_object* v_fst_2671_; lean_object* v_snd_2672_; uint8_t v___x_2673_; 
v_key_2666_ = lean_ctor_get(v_x_2664_, 0);
v_value_2667_ = lean_ctor_get(v_x_2664_, 1);
v_tail_2668_ = lean_ctor_get(v_x_2664_, 2);
v_fst_2669_ = lean_ctor_get(v_key_2666_, 0);
v_snd_2670_ = lean_ctor_get(v_key_2666_, 1);
v_fst_2671_ = lean_ctor_get(v_a_2663_, 0);
v_snd_2672_ = lean_ctor_get(v_a_2663_, 1);
v___x_2673_ = lean_string_dec_eq(v_fst_2669_, v_fst_2671_);
if (v___x_2673_ == 0)
{
v_x_2664_ = v_tail_2668_;
goto _start;
}
else
{
uint8_t v___x_2675_; 
v___x_2675_ = lean_string_dec_eq(v_snd_2670_, v_snd_2672_);
if (v___x_2675_ == 0)
{
v_x_2664_ = v_tail_2668_;
goto _start;
}
else
{
lean_object* v___x_2677_; 
lean_inc(v_value_2667_);
v___x_2677_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2677_, 0, v_value_2667_);
return v___x_2677_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg___boxed(lean_object* v_a_2678_, lean_object* v_x_2679_){
_start:
{
lean_object* v_res_2680_; 
v_res_2680_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg(v_a_2678_, v_x_2679_);
lean_dec(v_x_2679_);
lean_dec_ref(v_a_2678_);
return v_res_2680_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg(lean_object* v_m_2681_, lean_object* v_a_2682_){
_start:
{
lean_object* v_buckets_2683_; lean_object* v_fst_2684_; lean_object* v_snd_2685_; lean_object* v___x_2686_; uint64_t v___x_2687_; uint64_t v___x_2688_; uint64_t v___x_2689_; uint64_t v___x_2690_; uint64_t v___x_2691_; uint64_t v_fold_2692_; uint64_t v___x_2693_; uint64_t v___x_2694_; uint64_t v___x_2695_; size_t v___x_2696_; size_t v___x_2697_; size_t v___x_2698_; size_t v___x_2699_; size_t v___x_2700_; lean_object* v___x_2701_; lean_object* v___x_2702_; 
v_buckets_2683_ = lean_ctor_get(v_m_2681_, 1);
v_fst_2684_ = lean_ctor_get(v_a_2682_, 0);
v_snd_2685_ = lean_ctor_get(v_a_2682_, 1);
v___x_2686_ = lean_array_get_size(v_buckets_2683_);
v___x_2687_ = lean_string_hash(v_fst_2684_);
v___x_2688_ = lean_string_hash(v_snd_2685_);
v___x_2689_ = lean_uint64_mix_hash(v___x_2687_, v___x_2688_);
v___x_2690_ = 32ULL;
v___x_2691_ = lean_uint64_shift_right(v___x_2689_, v___x_2690_);
v_fold_2692_ = lean_uint64_xor(v___x_2689_, v___x_2691_);
v___x_2693_ = 16ULL;
v___x_2694_ = lean_uint64_shift_right(v_fold_2692_, v___x_2693_);
v___x_2695_ = lean_uint64_xor(v_fold_2692_, v___x_2694_);
v___x_2696_ = lean_uint64_to_usize(v___x_2695_);
v___x_2697_ = lean_usize_of_nat(v___x_2686_);
v___x_2698_ = ((size_t)1ULL);
v___x_2699_ = lean_usize_sub(v___x_2697_, v___x_2698_);
v___x_2700_ = lean_usize_land(v___x_2696_, v___x_2699_);
v___x_2701_ = lean_array_uget_borrowed(v_buckets_2683_, v___x_2700_);
v___x_2702_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg(v_a_2682_, v___x_2701_);
return v___x_2702_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg___boxed(lean_object* v_m_2703_, lean_object* v_a_2704_){
_start:
{
lean_object* v_res_2705_; 
v_res_2705_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg(v_m_2703_, v_a_2704_);
lean_dec_ref(v_a_2704_);
lean_dec_ref(v_m_2703_);
return v_res_2705_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0(void){
_start:
{
uint8_t v___x_2706_; lean_object* v___x_2707_; 
v___x_2706_ = 0;
v___x_2707_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_2706_);
return v___x_2707_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29(lean_object* v___x_2709_, uint8_t v_require_2710_, lean_object* v___x_2711_, lean_object* v_results_2712_, lean_object* v_as_2713_, size_t v_sz_2714_, size_t v_i_2715_, lean_object* v_b_2716_){
_start:
{
uint8_t v___x_2718_; 
v___x_2718_ = lean_usize_dec_lt(v_i_2715_, v_sz_2714_);
if (v___x_2718_ == 0)
{
lean_object* v___x_2719_; lean_object* v___x_2720_; 
lean_dec(v___x_2711_);
lean_dec_ref(v___x_2709_);
v___x_2719_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2719_, 0, v_b_2716_);
v___x_2720_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2720_, 0, v___x_2719_);
return v___x_2720_;
}
else
{
lean_object* v_snd_2721_; lean_object* v_fst_2722_; lean_object* v___x_2724_; uint8_t v_isShared_2725_; uint8_t v_isSharedCheck_2791_; 
v_snd_2721_ = lean_ctor_get(v_b_2716_, 1);
v_fst_2722_ = lean_ctor_get(v_b_2716_, 0);
v_isSharedCheck_2791_ = !lean_is_exclusive(v_b_2716_);
if (v_isSharedCheck_2791_ == 0)
{
v___x_2724_ = v_b_2716_;
v_isShared_2725_ = v_isSharedCheck_2791_;
goto v_resetjp_2723_;
}
else
{
lean_inc(v_snd_2721_);
lean_inc(v_fst_2722_);
lean_dec(v_b_2716_);
v___x_2724_ = lean_box(0);
v_isShared_2725_ = v_isSharedCheck_2791_;
goto v_resetjp_2723_;
}
v_resetjp_2723_:
{
lean_object* v_fst_2726_; lean_object* v_snd_2727_; lean_object* v___x_2729_; uint8_t v_isShared_2730_; uint8_t v_isSharedCheck_2790_; 
v_fst_2726_ = lean_ctor_get(v_snd_2721_, 0);
v_snd_2727_ = lean_ctor_get(v_snd_2721_, 1);
v_isSharedCheck_2790_ = !lean_is_exclusive(v_snd_2721_);
if (v_isSharedCheck_2790_ == 0)
{
v___x_2729_ = v_snd_2721_;
v_isShared_2730_ = v_isSharedCheck_2790_;
goto v_resetjp_2728_;
}
else
{
lean_inc(v_snd_2727_);
lean_inc(v_fst_2726_);
lean_dec(v_snd_2721_);
v___x_2729_ = lean_box(0);
v_isShared_2730_ = v_isSharedCheck_2790_;
goto v_resetjp_2728_;
}
v_resetjp_2728_:
{
lean_object* v___x_2731_; lean_object* v_verified_2732_; lean_object* v_a_2733_; lean_object* v___y_2735_; uint8_t v_status_2736_; uint32_t v_code_2737_; lean_object* v___y_2753_; lean_object* v___y_2757_; uint8_t v_status_2758_; 
v___x_2731_ = lean_unsigned_to_nat(0u);
v_verified_2732_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v_a_2733_ = lean_array_uget_borrowed(v_as_2713_, v_i_2715_);
if (lean_obj_tag(v___x_2711_) == 0)
{
lean_object* v___x_2765_; lean_object* v___x_2766_; 
lean_inc(v_a_2733_);
lean_inc_ref(v___x_2709_);
v___x_2765_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2765_, 0, v___x_2709_);
lean_ctor_set(v___x_2765_, 1, v_a_2733_);
v___x_2766_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg(v_results_2712_, v___x_2765_);
lean_dec_ref_known(v___x_2765_, 2);
if (lean_obj_tag(v___x_2766_) == 0)
{
uint8_t v___x_2767_; lean_object* v___x_2768_; lean_object* v___x_2769_; 
v___x_2767_ = 3;
v___x_2768_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc(v_a_2733_);
v___x_2769_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_2769_, 0, v_a_2733_);
lean_ctor_set(v___x_2769_, 1, v___x_2768_);
lean_ctor_set(v___x_2769_, 2, v_verified_2732_);
lean_ctor_set(v___x_2769_, 3, v___x_2768_);
lean_ctor_set(v___x_2769_, 4, v___x_2731_);
lean_ctor_set_uint8(v___x_2769_, sizeof(void*)*5, v___x_2767_);
v___y_2757_ = v___x_2769_;
v_status_2758_ = v___x_2767_;
goto v___jp_2756_;
}
else
{
lean_object* v_val_2770_; uint8_t v_status_2771_; 
v_val_2770_ = lean_ctor_get(v___x_2766_, 0);
lean_inc(v_val_2770_);
lean_dec_ref_known(v___x_2766_, 1);
v_status_2771_ = lean_ctor_get_uint8(v_val_2770_, sizeof(void*)*5);
v___y_2757_ = v_val_2770_;
v_status_2758_ = v_status_2771_;
goto v___jp_2756_;
}
}
else
{
lean_object* v_val_2772_; lean_object* v_file_2773_; lean_object* v_line_2774_; lean_object* v_column_2775_; lean_object* v_message_2776_; uint8_t v___x_2777_; lean_object* v___x_2778_; lean_object* v___x_2779_; lean_object* v___x_2780_; lean_object* v___x_2781_; lean_object* v___x_2782_; lean_object* v___x_2783_; lean_object* v___x_2784_; lean_object* v___x_2785_; lean_object* v___x_2786_; lean_object* v___x_2787_; lean_object* v___x_2788_; lean_object* v___x_2789_; 
v_val_2772_ = lean_ctor_get(v___x_2711_, 0);
v_file_2773_ = lean_ctor_get(v_val_2772_, 0);
v_line_2774_ = lean_ctor_get(v_val_2772_, 1);
v_column_2775_ = lean_ctor_get(v_val_2772_, 2);
v_message_2776_ = lean_ctor_get(v_val_2772_, 3);
v___x_2777_ = 6;
v___x_2778_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__0));
lean_inc_ref(v_file_2773_);
v___x_2779_ = lean_string_append(v_file_2773_, v___x_2778_);
lean_inc(v_line_2774_);
v___x_2780_ = l_Nat_reprFast(v_line_2774_);
v___x_2781_ = lean_string_append(v___x_2779_, v___x_2780_);
lean_dec_ref(v___x_2780_);
v___x_2782_ = lean_string_append(v___x_2781_, v___x_2778_);
lean_inc(v_column_2775_);
v___x_2783_ = l_Nat_reprFast(v_column_2775_);
v___x_2784_ = lean_string_append(v___x_2782_, v___x_2783_);
lean_dec_ref(v___x_2783_);
v___x_2785_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__1));
v___x_2786_ = lean_string_append(v___x_2784_, v___x_2785_);
v___x_2787_ = lean_string_append(v___x_2786_, v_message_2776_);
v___x_2788_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc(v_a_2733_);
v___x_2789_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_2789_, 0, v_a_2733_);
lean_ctor_set(v___x_2789_, 1, v___x_2787_);
lean_ctor_set(v___x_2789_, 2, v_verified_2732_);
lean_ctor_set(v___x_2789_, 3, v___x_2788_);
lean_ctor_set(v___x_2789_, 4, v___x_2731_);
lean_ctor_set_uint8(v___x_2789_, sizeof(void*)*5, v___x_2777_);
v___y_2757_ = v___x_2789_;
v_status_2758_ = v___x_2777_;
goto v___jp_2756_;
}
v___jp_2734_:
{
lean_object* v___x_2738_; lean_object* v___x_2739_; lean_object* v___x_2740_; lean_object* v___x_2741_; lean_object* v___x_2743_; 
lean_inc(v_a_2733_);
v___x_2738_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2738_, 0, v_a_2733_);
lean_inc_ref(v___x_2709_);
v___x_2739_ = lean_alloc_ctor(0, 2, 1);
lean_ctor_set(v___x_2739_, 0, v___x_2709_);
lean_ctor_set(v___x_2739_, 1, v___x_2738_);
lean_ctor_set_uint8(v___x_2739_, sizeof(void*)*2, v_status_2736_);
v___x_2740_ = lean_array_push(v_fst_2726_, v___x_2739_);
v___x_2741_ = lean_array_push(v_snd_2727_, v___y_2735_);
if (v_isShared_2730_ == 0)
{
lean_ctor_set(v___x_2729_, 1, v___x_2741_);
lean_ctor_set(v___x_2729_, 0, v___x_2740_);
v___x_2743_ = v___x_2729_;
goto v_reusejp_2742_;
}
else
{
lean_object* v_reuseFailAlloc_2751_; 
v_reuseFailAlloc_2751_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2751_, 0, v___x_2740_);
lean_ctor_set(v_reuseFailAlloc_2751_, 1, v___x_2741_);
v___x_2743_ = v_reuseFailAlloc_2751_;
goto v_reusejp_2742_;
}
v_reusejp_2742_:
{
lean_object* v___x_2744_; lean_object* v___x_2746_; 
v___x_2744_ = lean_box_uint32(v_code_2737_);
if (v_isShared_2725_ == 0)
{
lean_ctor_set(v___x_2724_, 1, v___x_2743_);
lean_ctor_set(v___x_2724_, 0, v___x_2744_);
v___x_2746_ = v___x_2724_;
goto v_reusejp_2745_;
}
else
{
lean_object* v_reuseFailAlloc_2750_; 
v_reuseFailAlloc_2750_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2750_, 0, v___x_2744_);
lean_ctor_set(v_reuseFailAlloc_2750_, 1, v___x_2743_);
v___x_2746_ = v_reuseFailAlloc_2750_;
goto v_reusejp_2745_;
}
v_reusejp_2745_:
{
size_t v___x_2747_; size_t v___x_2748_; 
v___x_2747_ = ((size_t)1ULL);
v___x_2748_ = lean_usize_add(v_i_2715_, v___x_2747_);
v_i_2715_ = v___x_2748_;
v_b_2716_ = v___x_2746_;
goto _start;
}
}
}
v___jp_2752_:
{
uint8_t v_status_2754_; uint32_t v___x_2755_; 
v_status_2754_ = lean_ctor_get_uint8(v___y_2753_, sizeof(void*)*5);
v___x_2755_ = 1;
v___y_2735_ = v___y_2753_;
v_status_2736_ = v_status_2754_;
v_code_2737_ = v___x_2755_;
goto v___jp_2734_;
}
v___jp_2756_:
{
uint8_t v___x_2759_; 
v___x_2759_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(v_status_2758_);
if (v___x_2759_ == 0)
{
if (v_require_2710_ == 0)
{
uint32_t v___x_2760_; 
v___x_2760_ = lean_unbox_uint32(v_fst_2722_);
lean_dec(v_fst_2722_);
v___y_2735_ = v___y_2757_;
v_status_2736_ = v_status_2758_;
v_code_2737_ = v___x_2760_;
goto v___jp_2734_;
}
else
{
lean_object* v___x_2761_; lean_object* v___x_2762_; uint8_t v___x_2763_; 
v___x_2761_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v_status_2758_);
v___x_2762_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___closed__0);
v___x_2763_ = lean_nat_dec_eq(v___x_2761_, v___x_2762_);
lean_dec(v___x_2761_);
if (v___x_2763_ == 0)
{
lean_dec(v_fst_2722_);
v___y_2753_ = v___y_2757_;
goto v___jp_2752_;
}
else
{
uint32_t v___x_2764_; 
v___x_2764_ = lean_unbox_uint32(v_fst_2722_);
lean_dec(v_fst_2722_);
v___y_2735_ = v___y_2757_;
v_status_2736_ = v_status_2758_;
v_code_2737_ = v___x_2764_;
goto v___jp_2734_;
}
}
}
else
{
lean_dec(v_fst_2722_);
v___y_2753_ = v___y_2757_;
goto v___jp_2752_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29___boxed(lean_object* v___x_2792_, lean_object* v_require_2793_, lean_object* v___x_2794_, lean_object* v_results_2795_, lean_object* v_as_2796_, lean_object* v_sz_2797_, lean_object* v_i_2798_, lean_object* v_b_2799_, lean_object* v___y_2800_){
_start:
{
uint8_t v_require_boxed_2801_; size_t v_sz_boxed_2802_; size_t v_i_boxed_2803_; lean_object* v_res_2804_; 
v_require_boxed_2801_ = lean_unbox(v_require_2793_);
v_sz_boxed_2802_ = lean_unbox_usize(v_sz_2797_);
lean_dec(v_sz_2797_);
v_i_boxed_2803_ = lean_unbox_usize(v_i_2798_);
lean_dec(v_i_2798_);
v_res_2804_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29(v___x_2792_, v_require_boxed_2801_, v___x_2794_, v_results_2795_, v_as_2796_, v_sz_boxed_2802_, v_i_boxed_2803_, v_b_2799_);
lean_dec_ref(v_as_2796_);
lean_dec_ref(v_results_2795_);
return v_res_2804_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg(lean_object* v_a_2805_, lean_object* v_fallback_2806_, lean_object* v_x_2807_){
_start:
{
if (lean_obj_tag(v_x_2807_) == 0)
{
lean_inc(v_fallback_2806_);
return v_fallback_2806_;
}
else
{
lean_object* v_key_2808_; lean_object* v_value_2809_; lean_object* v_tail_2810_; lean_object* v_fst_2811_; lean_object* v_snd_2812_; lean_object* v_fst_2813_; lean_object* v_snd_2814_; uint8_t v___x_2815_; 
v_key_2808_ = lean_ctor_get(v_x_2807_, 0);
v_value_2809_ = lean_ctor_get(v_x_2807_, 1);
v_tail_2810_ = lean_ctor_get(v_x_2807_, 2);
v_fst_2811_ = lean_ctor_get(v_key_2808_, 0);
v_snd_2812_ = lean_ctor_get(v_key_2808_, 1);
v_fst_2813_ = lean_ctor_get(v_a_2805_, 0);
v_snd_2814_ = lean_ctor_get(v_a_2805_, 1);
v___x_2815_ = lean_string_dec_eq(v_fst_2811_, v_fst_2813_);
if (v___x_2815_ == 0)
{
v_x_2807_ = v_tail_2810_;
goto _start;
}
else
{
uint8_t v___x_2817_; 
v___x_2817_ = lean_string_dec_eq(v_snd_2812_, v_snd_2814_);
if (v___x_2817_ == 0)
{
v_x_2807_ = v_tail_2810_;
goto _start;
}
else
{
lean_inc(v_value_2809_);
return v_value_2809_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg___boxed(lean_object* v_a_2819_, lean_object* v_fallback_2820_, lean_object* v_x_2821_){
_start:
{
lean_object* v_res_2822_; 
v_res_2822_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg(v_a_2819_, v_fallback_2820_, v_x_2821_);
lean_dec(v_x_2821_);
lean_dec(v_fallback_2820_);
lean_dec_ref(v_a_2819_);
return v_res_2822_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg(lean_object* v_m_2823_, lean_object* v_a_2824_, lean_object* v_fallback_2825_){
_start:
{
lean_object* v_buckets_2826_; lean_object* v_fst_2827_; lean_object* v_snd_2828_; lean_object* v___x_2829_; uint64_t v___x_2830_; uint64_t v___x_2831_; uint64_t v___x_2832_; uint64_t v___x_2833_; uint64_t v___x_2834_; uint64_t v_fold_2835_; uint64_t v___x_2836_; uint64_t v___x_2837_; uint64_t v___x_2838_; size_t v___x_2839_; size_t v___x_2840_; size_t v___x_2841_; size_t v___x_2842_; size_t v___x_2843_; lean_object* v___x_2844_; lean_object* v___x_2845_; 
v_buckets_2826_ = lean_ctor_get(v_m_2823_, 1);
v_fst_2827_ = lean_ctor_get(v_a_2824_, 0);
v_snd_2828_ = lean_ctor_get(v_a_2824_, 1);
v___x_2829_ = lean_array_get_size(v_buckets_2826_);
v___x_2830_ = lean_string_hash(v_fst_2827_);
v___x_2831_ = lean_string_hash(v_snd_2828_);
v___x_2832_ = lean_uint64_mix_hash(v___x_2830_, v___x_2831_);
v___x_2833_ = 32ULL;
v___x_2834_ = lean_uint64_shift_right(v___x_2832_, v___x_2833_);
v_fold_2835_ = lean_uint64_xor(v___x_2832_, v___x_2834_);
v___x_2836_ = 16ULL;
v___x_2837_ = lean_uint64_shift_right(v_fold_2835_, v___x_2836_);
v___x_2838_ = lean_uint64_xor(v_fold_2835_, v___x_2837_);
v___x_2839_ = lean_uint64_to_usize(v___x_2838_);
v___x_2840_ = lean_usize_of_nat(v___x_2829_);
v___x_2841_ = ((size_t)1ULL);
v___x_2842_ = lean_usize_sub(v___x_2840_, v___x_2841_);
v___x_2843_ = lean_usize_land(v___x_2839_, v___x_2842_);
v___x_2844_ = lean_array_uget_borrowed(v_buckets_2826_, v___x_2843_);
v___x_2845_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg(v_a_2824_, v_fallback_2825_, v___x_2844_);
return v___x_2845_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg___boxed(lean_object* v_m_2846_, lean_object* v_a_2847_, lean_object* v_fallback_2848_){
_start:
{
lean_object* v_res_2849_; 
v_res_2849_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg(v_m_2846_, v_a_2847_, v_fallback_2848_);
lean_dec(v_fallback_2848_);
lean_dec_ref(v_a_2847_);
lean_dec_ref(v_m_2846_);
return v_res_2849_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30(lean_object* v___x_2850_, lean_object* v_replaced_2851_, lean_object* v_as_2852_, size_t v_i_2853_, size_t v_stop_2854_, lean_object* v_b_2855_){
_start:
{
uint8_t v___x_2856_; 
v___x_2856_ = lean_usize_dec_eq(v_i_2853_, v_stop_2854_);
if (v___x_2856_ == 0)
{
lean_object* v___x_2857_; lean_object* v___x_2858_; lean_object* v___x_2859_; lean_object* v___x_2860_; lean_object* v___x_2861_; size_t v___x_2862_; size_t v___x_2863_; 
v___x_2857_ = lean_array_uget_borrowed(v_as_2852_, v_i_2853_);
lean_inc(v___x_2857_);
lean_inc_ref(v___x_2850_);
v___x_2858_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2858_, 0, v___x_2850_);
lean_ctor_set(v___x_2858_, 1, v___x_2857_);
v___x_2859_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___x_2860_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg(v_replaced_2851_, v___x_2858_, v___x_2859_);
lean_dec_ref_known(v___x_2858_, 2);
v___x_2861_ = l_Array_append___redArg(v_b_2855_, v___x_2860_);
lean_dec(v___x_2860_);
v___x_2862_ = ((size_t)1ULL);
v___x_2863_ = lean_usize_add(v_i_2853_, v___x_2862_);
v_i_2853_ = v___x_2863_;
v_b_2855_ = v___x_2861_;
goto _start;
}
else
{
lean_dec_ref(v___x_2850_);
return v_b_2855_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30___boxed(lean_object* v___x_2865_, lean_object* v_replaced_2866_, lean_object* v_as_2867_, lean_object* v_i_2868_, lean_object* v_stop_2869_, lean_object* v_b_2870_){
_start:
{
size_t v_i_boxed_2871_; size_t v_stop_boxed_2872_; lean_object* v_res_2873_; 
v_i_boxed_2871_ = lean_unbox_usize(v_i_2868_);
lean_dec(v_i_2868_);
v_stop_boxed_2872_ = lean_unbox_usize(v_stop_2869_);
lean_dec(v_stop_2869_);
v_res_2873_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30(v___x_2865_, v_replaced_2866_, v_as_2867_, v_i_boxed_2871_, v_stop_boxed_2872_, v_b_2870_);
lean_dec_ref(v_as_2867_);
lean_dec_ref(v_replaced_2866_);
return v_res_2873_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0(void){
_start:
{
lean_object* v___x_2874_; lean_object* v___x_2875_; 
v___x_2874_ = lean_box(0);
v___x_2875_ = l_Lean_Json_mkObj(v___x_2874_);
return v___x_2875_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41(lean_object* v___x_2878_, lean_object* v_errors_2879_, uint8_t v_require_2880_, lean_object* v_results_2881_, lean_object* v_replaced_2882_, lean_object* v___x_2883_, lean_object* v_as_2884_, size_t v_sz_2885_, size_t v_i_2886_, lean_object* v_b_2887_){
_start:
{
uint8_t v___x_2889_; 
v___x_2889_ = lean_usize_dec_lt(v_i_2886_, v_sz_2885_);
if (v___x_2889_ == 0)
{
lean_object* v___x_2890_; lean_object* v___x_2891_; 
lean_dec_ref(v___x_2883_);
v___x_2890_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2890_, 0, v_b_2887_);
v___x_2891_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2891_, 0, v___x_2890_);
return v___x_2891_;
}
else
{
lean_object* v_snd_2892_; lean_object* v_fst_2893_; lean_object* v___x_2895_; uint8_t v_isShared_2896_; uint8_t v_isSharedCheck_3050_; 
v_snd_2892_ = lean_ctor_get(v_b_2887_, 1);
v_fst_2893_ = lean_ctor_get(v_b_2887_, 0);
v_isSharedCheck_3050_ = !lean_is_exclusive(v_b_2887_);
if (v_isSharedCheck_3050_ == 0)
{
v___x_2895_ = v_b_2887_;
v_isShared_2896_ = v_isSharedCheck_3050_;
goto v_resetjp_2894_;
}
else
{
lean_inc(v_snd_2892_);
lean_inc(v_fst_2893_);
lean_dec(v_b_2887_);
v___x_2895_ = lean_box(0);
v_isShared_2896_ = v_isSharedCheck_3050_;
goto v_resetjp_2894_;
}
v_resetjp_2894_:
{
lean_object* v_fst_2897_; lean_object* v_snd_2898_; lean_object* v___x_2900_; uint8_t v_isShared_2901_; uint8_t v_isSharedCheck_3049_; 
v_fst_2897_ = lean_ctor_get(v_snd_2892_, 0);
v_snd_2898_ = lean_ctor_get(v_snd_2892_, 1);
v_isSharedCheck_3049_ = !lean_is_exclusive(v_snd_2892_);
if (v_isSharedCheck_3049_ == 0)
{
v___x_2900_ = v_snd_2892_;
v_isShared_2901_ = v_isSharedCheck_3049_;
goto v_resetjp_2899_;
}
else
{
lean_inc(v_snd_2898_);
lean_inc(v_fst_2897_);
lean_dec(v_snd_2892_);
v___x_2900_ = lean_box(0);
v_isShared_2901_ = v_isSharedCheck_3049_;
goto v_resetjp_2899_;
}
v_resetjp_2899_:
{
lean_object* v_a_2902_; lean_object* v_id_2903_; lean_object* v_labels_2904_; lean_object* v_hash_2905_; lean_object* v_origin_2906_; lean_object* v___y_2908_; lean_object* v___y_2909_; lean_object* v___y_2910_; lean_object* v___y_2911_; lean_object* v___y_2912_; lean_object* v___y_2913_; lean_object* v___y_2914_; lean_object* v___y_2915_; lean_object* v___x_2927_; lean_object* v_verified_2928_; lean_object* v___x_2929_; lean_object* v___x_2930_; lean_object* v___y_2932_; lean_object* v___y_2933_; lean_object* v___y_2934_; lean_object* v___y_2935_; lean_object* v___y_2936_; lean_object* v___y_2937_; lean_object* v___y_2938_; lean_object* v___y_2943_; lean_object* v___y_2944_; size_t v___y_2945_; lean_object* v___y_2946_; lean_object* v___y_2947_; lean_object* v___y_2948_; lean_object* v___y_2949_; lean_object* v___y_2950_; lean_object* v___y_2957_; lean_object* v___y_2958_; size_t v___y_2959_; lean_object* v___y_2960_; lean_object* v___y_2961_; lean_object* v___y_2962_; lean_object* v___y_2963_; lean_object* v___x_2966_; lean_object* v___y_2968_; lean_object* v___y_2969_; lean_object* v___y_3013_; lean_object* v___y_3014_; lean_object* v___y_3015_; lean_object* v___y_3016_; lean_object* v___y_3019_; lean_object* v___y_3020_; lean_object* v___y_3021_; lean_object* v___y_3022_; 
v_a_2902_ = lean_array_uget_borrowed(v_as_2884_, v_i_2886_);
v_id_2903_ = lean_ctor_get(v_a_2902_, 0);
v_labels_2904_ = lean_ctor_get(v_a_2902_, 1);
v_hash_2905_ = lean_ctor_get(v_a_2902_, 2);
v_origin_2906_ = lean_ctor_get(v_a_2902_, 3);
v___x_2927_ = lean_unsigned_to_nat(0u);
v_verified_2928_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v___x_2929_ = lean_unsigned_to_nat(1u);
v___x_2930_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_2878_, v_id_2903_);
v___x_2966_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v_errors_2879_, v_id_2903_);
if (lean_obj_tag(v___x_2966_) == 1)
{
lean_object* v_val_3029_; lean_object* v___x_3030_; 
v_val_3029_ = lean_ctor_get(v___x_2966_, 0);
lean_inc(v_val_3029_);
lean_inc_ref(v___x_2883_);
v___x_3030_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(v___x_2883_, v_id_2903_, v_val_3029_);
if (lean_obj_tag(v___x_3030_) == 0)
{
lean_object* v_a_3031_; lean_object* v___x_3032_; 
v_a_3031_ = lean_ctor_get(v___x_3030_, 0);
lean_inc(v_a_3031_);
lean_dec_ref_known(v___x_3030_, 1);
v___x_3032_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v_a_3031_);
if (lean_obj_tag(v___x_3032_) == 0)
{
lean_dec_ref_known(v___x_3032_, 1);
goto v___jp_3024_;
}
else
{
lean_object* v_a_3033_; lean_object* v___x_3035_; uint8_t v_isShared_3036_; uint8_t v_isSharedCheck_3040_; 
lean_dec_ref_known(v___x_2966_, 1);
lean_dec(v___x_2930_);
lean_del_object(v___x_2900_);
lean_dec(v_snd_2898_);
lean_dec(v_fst_2897_);
lean_del_object(v___x_2895_);
lean_dec(v_fst_2893_);
lean_dec_ref(v___x_2883_);
v_a_3033_ = lean_ctor_get(v___x_3032_, 0);
v_isSharedCheck_3040_ = !lean_is_exclusive(v___x_3032_);
if (v_isSharedCheck_3040_ == 0)
{
v___x_3035_ = v___x_3032_;
v_isShared_3036_ = v_isSharedCheck_3040_;
goto v_resetjp_3034_;
}
else
{
lean_inc(v_a_3033_);
lean_dec(v___x_3032_);
v___x_3035_ = lean_box(0);
v_isShared_3036_ = v_isSharedCheck_3040_;
goto v_resetjp_3034_;
}
v_resetjp_3034_:
{
lean_object* v___x_3038_; 
if (v_isShared_3036_ == 0)
{
v___x_3038_ = v___x_3035_;
goto v_reusejp_3037_;
}
else
{
lean_object* v_reuseFailAlloc_3039_; 
v_reuseFailAlloc_3039_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3039_, 0, v_a_3033_);
v___x_3038_ = v_reuseFailAlloc_3039_;
goto v_reusejp_3037_;
}
v_reusejp_3037_:
{
return v___x_3038_;
}
}
}
}
else
{
lean_object* v_a_3041_; lean_object* v___x_3043_; uint8_t v_isShared_3044_; uint8_t v_isSharedCheck_3048_; 
lean_dec_ref_known(v___x_2966_, 1);
lean_dec(v___x_2930_);
lean_del_object(v___x_2900_);
lean_dec(v_snd_2898_);
lean_dec(v_fst_2897_);
lean_del_object(v___x_2895_);
lean_dec(v_fst_2893_);
lean_dec_ref(v___x_2883_);
v_a_3041_ = lean_ctor_get(v___x_3030_, 0);
v_isSharedCheck_3048_ = !lean_is_exclusive(v___x_3030_);
if (v_isSharedCheck_3048_ == 0)
{
v___x_3043_ = v___x_3030_;
v_isShared_3044_ = v_isSharedCheck_3048_;
goto v_resetjp_3042_;
}
else
{
lean_inc(v_a_3041_);
lean_dec(v___x_3030_);
v___x_3043_ = lean_box(0);
v_isShared_3044_ = v_isSharedCheck_3048_;
goto v_resetjp_3042_;
}
v_resetjp_3042_:
{
lean_object* v___x_3046_; 
if (v_isShared_3044_ == 0)
{
v___x_3046_ = v___x_3043_;
goto v_reusejp_3045_;
}
else
{
lean_object* v_reuseFailAlloc_3047_; 
v_reuseFailAlloc_3047_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3047_, 0, v_a_3041_);
v___x_3046_ = v_reuseFailAlloc_3047_;
goto v_reusejp_3045_;
}
v_reusejp_3045_:
{
return v___x_3046_;
}
}
}
}
else
{
goto v___jp_3024_;
}
v___jp_2907_:
{
lean_object* v___x_2916_; lean_object* v___x_2917_; lean_object* v___x_2919_; 
lean_inc_ref(v_hash_2905_);
lean_inc_ref(v_id_2903_);
v___x_2916_ = lean_alloc_ctor(0, 8, 0);
lean_ctor_set(v___x_2916_, 0, v_id_2903_);
lean_ctor_set(v___x_2916_, 1, v___y_2912_);
lean_ctor_set(v___x_2916_, 2, v_hash_2905_);
lean_ctor_set(v___x_2916_, 3, v___y_2913_);
lean_ctor_set(v___x_2916_, 4, v___y_2911_);
lean_ctor_set(v___x_2916_, 5, v___y_2910_);
lean_ctor_set(v___x_2916_, 6, v___y_2909_);
lean_ctor_set(v___x_2916_, 7, v___y_2915_);
v___x_2917_ = lean_array_push(v_fst_2893_, v___x_2916_);
if (v_isShared_2901_ == 0)
{
lean_ctor_set(v___x_2900_, 1, v___y_2914_);
lean_ctor_set(v___x_2900_, 0, v___y_2908_);
v___x_2919_ = v___x_2900_;
goto v_reusejp_2918_;
}
else
{
lean_object* v_reuseFailAlloc_2926_; 
v_reuseFailAlloc_2926_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2926_, 0, v___y_2908_);
lean_ctor_set(v_reuseFailAlloc_2926_, 1, v___y_2914_);
v___x_2919_ = v_reuseFailAlloc_2926_;
goto v_reusejp_2918_;
}
v_reusejp_2918_:
{
lean_object* v___x_2921_; 
if (v_isShared_2896_ == 0)
{
lean_ctor_set(v___x_2895_, 1, v___x_2919_);
lean_ctor_set(v___x_2895_, 0, v___x_2917_);
v___x_2921_ = v___x_2895_;
goto v_reusejp_2920_;
}
else
{
lean_object* v_reuseFailAlloc_2925_; 
v_reuseFailAlloc_2925_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2925_, 0, v___x_2917_);
lean_ctor_set(v_reuseFailAlloc_2925_, 1, v___x_2919_);
v___x_2921_ = v_reuseFailAlloc_2925_;
goto v_reusejp_2920_;
}
v_reusejp_2920_:
{
size_t v___x_2922_; size_t v___x_2923_; 
v___x_2922_ = ((size_t)1ULL);
v___x_2923_ = lean_usize_add(v_i_2886_, v___x_2922_);
v_i_2886_ = v___x_2923_;
v_b_2887_ = v___x_2921_;
goto _start;
}
}
}
v___jp_2931_:
{
if (lean_obj_tag(v___x_2930_) == 0)
{
lean_object* v___x_2939_; 
v___x_2939_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0);
v___y_2908_ = v___y_2932_;
v___y_2909_ = v___y_2938_;
v___y_2910_ = v___y_2933_;
v___y_2911_ = v___y_2935_;
v___y_2912_ = v___y_2934_;
v___y_2913_ = v___y_2936_;
v___y_2914_ = v___y_2937_;
v___y_2915_ = v___x_2939_;
goto v___jp_2907_;
}
else
{
lean_object* v_val_2940_; lean_object* v_data_2941_; 
v_val_2940_ = lean_ctor_get(v___x_2930_, 0);
lean_inc(v_val_2940_);
lean_dec_ref_known(v___x_2930_, 1);
v_data_2941_ = lean_ctor_get(v_val_2940_, 5);
lean_inc(v_data_2941_);
lean_dec(v_val_2940_);
v___y_2908_ = v___y_2932_;
v___y_2909_ = v___y_2938_;
v___y_2910_ = v___y_2933_;
v___y_2911_ = v___y_2935_;
v___y_2912_ = v___y_2934_;
v___y_2913_ = v___y_2936_;
v___y_2914_ = v___y_2937_;
v___y_2915_ = v_data_2941_;
goto v___jp_2907_;
}
}
v___jp_2942_:
{
lean_object* v___x_2951_; lean_object* v___x_2952_; uint8_t v___x_2953_; 
v___x_2951_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__1));
v___x_2952_ = lean_array_get_size(v___y_2944_);
v___x_2953_ = lean_nat_dec_lt(v___x_2927_, v___x_2952_);
if (v___x_2953_ == 0)
{
lean_dec_ref(v___y_2944_);
v___y_2932_ = v___y_2943_;
v___y_2933_ = v___y_2946_;
v___y_2934_ = v___y_2947_;
v___y_2935_ = v___y_2950_;
v___y_2936_ = v___y_2948_;
v___y_2937_ = v___y_2949_;
v___y_2938_ = v___x_2951_;
goto v___jp_2931_;
}
else
{
size_t v___x_2954_; lean_object* v___x_2955_; 
v___x_2954_ = lean_usize_of_nat(v___x_2952_);
lean_inc_ref(v_id_2903_);
v___x_2955_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30(v_id_2903_, v_replaced_2882_, v___y_2944_, v___y_2945_, v___x_2954_, v___x_2951_);
lean_dec_ref(v___y_2944_);
v___y_2932_ = v___y_2943_;
v___y_2933_ = v___y_2946_;
v___y_2934_ = v___y_2947_;
v___y_2935_ = v___y_2950_;
v___y_2936_ = v___y_2948_;
v___y_2937_ = v___y_2949_;
v___y_2938_ = v___x_2955_;
goto v___jp_2931_;
}
}
v___jp_2956_:
{
if (lean_obj_tag(v___x_2930_) == 0)
{
v___y_2943_ = v___y_2957_;
v___y_2944_ = v___y_2958_;
v___y_2945_ = v___y_2959_;
v___y_2946_ = v___y_2960_;
v___y_2947_ = v___y_2961_;
v___y_2948_ = v___y_2963_;
v___y_2949_ = v___y_2962_;
v___y_2950_ = v_verified_2928_;
goto v___jp_2942_;
}
else
{
lean_object* v_val_2964_; lean_object* v_dependencies_2965_; 
v_val_2964_ = lean_ctor_get(v___x_2930_, 0);
lean_inc(v_val_2964_);
v_dependencies_2965_ = lean_ctor_get(v_val_2964_, 2);
lean_inc_ref(v_dependencies_2965_);
lean_dec(v_val_2964_);
v___y_2943_ = v___y_2957_;
v___y_2944_ = v___y_2958_;
v___y_2945_ = v___y_2959_;
v___y_2946_ = v___y_2960_;
v___y_2947_ = v___y_2961_;
v___y_2948_ = v___y_2963_;
v___y_2949_ = v___y_2962_;
v___y_2950_ = v_dependencies_2965_;
goto v___jp_2942_;
}
}
v___jp_2967_:
{
lean_object* v___x_2970_; lean_object* v___x_2971_; size_t v_sz_2972_; size_t v___x_2973_; lean_object* v___x_2974_; 
v___x_2970_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2970_, 0, v_snd_2898_);
lean_ctor_set(v___x_2970_, 1, v___y_2968_);
v___x_2971_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2971_, 0, v_fst_2897_);
lean_ctor_set(v___x_2971_, 1, v___x_2970_);
v_sz_2972_ = lean_array_size(v___y_2969_);
v___x_2973_ = ((size_t)0ULL);
lean_inc_ref(v_id_2903_);
v___x_2974_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29(v_id_2903_, v_require_2880_, v___x_2966_, v_results_2881_, v___y_2969_, v_sz_2972_, v___x_2973_, v___x_2971_);
if (lean_obj_tag(v___x_2974_) == 0)
{
lean_object* v_a_2975_; lean_object* v___x_2977_; uint8_t v_isShared_2978_; uint8_t v_isSharedCheck_3003_; 
v_a_2975_ = lean_ctor_get(v___x_2974_, 0);
v_isSharedCheck_3003_ = !lean_is_exclusive(v___x_2974_);
if (v_isSharedCheck_3003_ == 0)
{
v___x_2977_ = v___x_2974_;
v_isShared_2978_ = v_isSharedCheck_3003_;
goto v_resetjp_2976_;
}
else
{
lean_inc(v_a_2975_);
lean_dec(v___x_2974_);
v___x_2977_ = lean_box(0);
v_isShared_2978_ = v_isSharedCheck_3003_;
goto v_resetjp_2976_;
}
v_resetjp_2976_:
{
if (lean_obj_tag(v_a_2975_) == 0)
{
lean_object* v_a_2979_; lean_object* v___x_2981_; uint8_t v_isShared_2982_; uint8_t v_isSharedCheck_2989_; 
lean_dec_ref(v___y_2969_);
lean_dec(v___x_2930_);
lean_del_object(v___x_2900_);
lean_del_object(v___x_2895_);
lean_dec(v_fst_2893_);
lean_dec_ref(v___x_2883_);
v_a_2979_ = lean_ctor_get(v_a_2975_, 0);
v_isSharedCheck_2989_ = !lean_is_exclusive(v_a_2975_);
if (v_isSharedCheck_2989_ == 0)
{
v___x_2981_ = v_a_2975_;
v_isShared_2982_ = v_isSharedCheck_2989_;
goto v_resetjp_2980_;
}
else
{
lean_inc(v_a_2979_);
lean_dec(v_a_2975_);
v___x_2981_ = lean_box(0);
v_isShared_2982_ = v_isSharedCheck_2989_;
goto v_resetjp_2980_;
}
v_resetjp_2980_:
{
lean_object* v___x_2984_; 
if (v_isShared_2982_ == 0)
{
v___x_2984_ = v___x_2981_;
goto v_reusejp_2983_;
}
else
{
lean_object* v_reuseFailAlloc_2988_; 
v_reuseFailAlloc_2988_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2988_, 0, v_a_2979_);
v___x_2984_ = v_reuseFailAlloc_2988_;
goto v_reusejp_2983_;
}
v_reusejp_2983_:
{
lean_object* v___x_2986_; 
if (v_isShared_2978_ == 0)
{
lean_ctor_set(v___x_2977_, 0, v___x_2984_);
v___x_2986_ = v___x_2977_;
goto v_reusejp_2985_;
}
else
{
lean_object* v_reuseFailAlloc_2987_; 
v_reuseFailAlloc_2987_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2987_, 0, v___x_2984_);
v___x_2986_ = v_reuseFailAlloc_2987_;
goto v_reusejp_2985_;
}
v_reusejp_2985_:
{
return v___x_2986_;
}
}
}
}
else
{
lean_object* v_a_2990_; lean_object* v_snd_2991_; 
lean_del_object(v___x_2977_);
v_a_2990_ = lean_ctor_get(v_a_2975_, 0);
lean_inc(v_a_2990_);
lean_dec_ref_known(v_a_2975_, 1);
v_snd_2991_ = lean_ctor_get(v_a_2990_, 1);
lean_inc(v_snd_2991_);
if (lean_obj_tag(v___x_2930_) == 0)
{
lean_object* v_fst_2992_; lean_object* v_fst_2993_; lean_object* v_snd_2994_; lean_object* v_file_2995_; lean_object* v___x_2996_; 
v_fst_2992_ = lean_ctor_get(v_a_2990_, 0);
lean_inc(v_fst_2992_);
lean_dec(v_a_2990_);
v_fst_2993_ = lean_ctor_get(v_snd_2991_, 0);
lean_inc(v_fst_2993_);
v_snd_2994_ = lean_ctor_get(v_snd_2991_, 1);
lean_inc(v_snd_2994_);
lean_dec(v_snd_2991_);
v_file_2995_ = lean_ctor_get(v_origin_2906_, 0);
v___x_2996_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc_ref(v_file_2995_);
v___y_2957_ = v_fst_2992_;
v___y_2958_ = v___y_2969_;
v___y_2959_ = v___x_2973_;
v___y_2960_ = v_snd_2994_;
v___y_2961_ = v_file_2995_;
v___y_2962_ = v_fst_2993_;
v___y_2963_ = v___x_2996_;
goto v___jp_2956_;
}
else
{
lean_object* v_val_2997_; lean_object* v_fst_2998_; lean_object* v_fst_2999_; lean_object* v_snd_3000_; lean_object* v_file_3001_; lean_object* v_model_3002_; 
v_val_2997_ = lean_ctor_get(v___x_2930_, 0);
lean_inc(v_val_2997_);
v_fst_2998_ = lean_ctor_get(v_a_2990_, 0);
lean_inc(v_fst_2998_);
lean_dec(v_a_2990_);
v_fst_2999_ = lean_ctor_get(v_snd_2991_, 0);
lean_inc(v_fst_2999_);
v_snd_3000_ = lean_ctor_get(v_snd_2991_, 1);
lean_inc(v_snd_3000_);
lean_dec(v_snd_2991_);
v_file_3001_ = lean_ctor_get(v_origin_2906_, 0);
v_model_3002_ = lean_ctor_get(v_val_2997_, 1);
lean_inc_ref(v_model_3002_);
lean_dec(v_val_2997_);
lean_inc_ref(v_file_3001_);
v___y_2957_ = v_fst_2998_;
v___y_2958_ = v___y_2969_;
v___y_2959_ = v___x_2973_;
v___y_2960_ = v_snd_3000_;
v___y_2961_ = v_file_3001_;
v___y_2962_ = v_fst_2999_;
v___y_2963_ = v_model_3002_;
goto v___jp_2956_;
}
}
}
}
else
{
lean_object* v_a_3004_; lean_object* v___x_3006_; uint8_t v_isShared_3007_; uint8_t v_isSharedCheck_3011_; 
lean_dec_ref(v___y_2969_);
lean_dec(v___x_2930_);
lean_del_object(v___x_2900_);
lean_del_object(v___x_2895_);
lean_dec(v_fst_2893_);
lean_dec_ref(v___x_2883_);
v_a_3004_ = lean_ctor_get(v___x_2974_, 0);
v_isSharedCheck_3011_ = !lean_is_exclusive(v___x_2974_);
if (v_isSharedCheck_3011_ == 0)
{
v___x_3006_ = v___x_2974_;
v_isShared_3007_ = v_isSharedCheck_3011_;
goto v_resetjp_3005_;
}
else
{
lean_inc(v_a_3004_);
lean_dec(v___x_2974_);
v___x_3006_ = lean_box(0);
v_isShared_3007_ = v_isSharedCheck_3011_;
goto v_resetjp_3005_;
}
v_resetjp_3005_:
{
lean_object* v___x_3009_; 
if (v_isShared_3007_ == 0)
{
v___x_3009_ = v___x_3006_;
goto v_reusejp_3008_;
}
else
{
lean_object* v_reuseFailAlloc_3010_; 
v_reuseFailAlloc_3010_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3010_, 0, v_a_3004_);
v___x_3009_ = v_reuseFailAlloc_3010_;
goto v_reusejp_3008_;
}
v_reusejp_3008_:
{
return v___x_3009_;
}
}
}
}
v___jp_3012_:
{
lean_object* v___x_3017_; 
lean_inc_ref(v_labels_2904_);
v___x_3017_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v___y_3014_, v_labels_2904_, v___y_3013_, v___y_3016_);
lean_dec(v___y_3016_);
lean_dec(v___y_3014_);
v___y_2968_ = v___y_3015_;
v___y_2969_ = v___x_3017_;
goto v___jp_2967_;
}
v___jp_3018_:
{
uint8_t v___x_3023_; 
v___x_3023_ = lean_nat_dec_le(v___y_3022_, v___y_3020_);
if (v___x_3023_ == 0)
{
lean_dec(v___y_3020_);
lean_inc(v___y_3022_);
v___y_3013_ = v___y_3022_;
v___y_3014_ = v___y_3019_;
v___y_3015_ = v___y_3021_;
v___y_3016_ = v___y_3022_;
goto v___jp_3012_;
}
else
{
v___y_3013_ = v___y_3022_;
v___y_3014_ = v___y_3019_;
v___y_3015_ = v___y_3021_;
v___y_3016_ = v___y_3020_;
goto v___jp_3012_;
}
}
v___jp_3024_:
{
lean_object* v___x_3025_; uint8_t v___x_3026_; 
v___x_3025_ = lean_array_get_size(v_labels_2904_);
v___x_3026_ = lean_nat_dec_eq(v___x_3025_, v___x_2927_);
if (v___x_3026_ == 0)
{
lean_object* v___x_3027_; uint8_t v___x_3028_; 
v___x_3027_ = lean_nat_sub(v___x_3025_, v___x_2929_);
v___x_3028_ = lean_nat_dec_le(v___x_2927_, v___x_3027_);
if (v___x_3028_ == 0)
{
lean_inc(v___x_3027_);
v___y_3019_ = v___x_3025_;
v___y_3020_ = v___x_3027_;
v___y_3021_ = v_verified_2928_;
v___y_3022_ = v___x_3027_;
goto v___jp_3018_;
}
else
{
v___y_3019_ = v___x_3025_;
v___y_3020_ = v___x_3027_;
v___y_3021_ = v_verified_2928_;
v___y_3022_ = v___x_2927_;
goto v___jp_3018_;
}
}
else
{
lean_inc_ref(v_labels_2904_);
v___y_2968_ = v_verified_2928_;
v___y_2969_ = v_labels_2904_;
goto v___jp_2967_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___boxed(lean_object* v___x_3051_, lean_object* v_errors_3052_, lean_object* v_require_3053_, lean_object* v_results_3054_, lean_object* v_replaced_3055_, lean_object* v___x_3056_, lean_object* v_as_3057_, lean_object* v_sz_3058_, lean_object* v_i_3059_, lean_object* v_b_3060_, lean_object* v___y_3061_){
_start:
{
uint8_t v_require_boxed_3062_; size_t v_sz_boxed_3063_; size_t v_i_boxed_3064_; lean_object* v_res_3065_; 
v_require_boxed_3062_ = lean_unbox(v_require_3053_);
v_sz_boxed_3063_ = lean_unbox_usize(v_sz_3058_);
lean_dec(v_sz_3058_);
v_i_boxed_3064_ = lean_unbox_usize(v_i_3059_);
lean_dec(v_i_3059_);
v_res_3065_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41(v___x_3051_, v_errors_3052_, v_require_boxed_3062_, v_results_3054_, v_replaced_3055_, v___x_3056_, v_as_3057_, v_sz_boxed_3063_, v_i_boxed_3064_, v_b_3060_);
lean_dec_ref(v_as_3057_);
lean_dec_ref(v_replaced_3055_);
lean_dec_ref(v_results_3054_);
lean_dec_ref(v_errors_3052_);
lean_dec_ref(v___x_3051_);
return v_res_3065_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31(lean_object* v_replaced_3066_, lean_object* v___x_3067_, lean_object* v_errors_3068_, uint8_t v_require_3069_, lean_object* v_results_3070_, lean_object* v___x_3071_, lean_object* v_as_3072_, size_t v_sz_3073_, size_t v_i_3074_, lean_object* v_b_3075_){
_start:
{
uint8_t v___x_3077_; 
v___x_3077_ = lean_usize_dec_lt(v_i_3074_, v_sz_3073_);
if (v___x_3077_ == 0)
{
lean_object* v___x_3078_; lean_object* v___x_3079_; 
lean_dec_ref(v___x_3071_);
v___x_3078_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3078_, 0, v_b_3075_);
v___x_3079_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3079_, 0, v___x_3078_);
return v___x_3079_;
}
else
{
lean_object* v_snd_3080_; lean_object* v_fst_3081_; lean_object* v___x_3083_; uint8_t v_isShared_3084_; uint8_t v_isSharedCheck_3238_; 
v_snd_3080_ = lean_ctor_get(v_b_3075_, 1);
v_fst_3081_ = lean_ctor_get(v_b_3075_, 0);
v_isSharedCheck_3238_ = !lean_is_exclusive(v_b_3075_);
if (v_isSharedCheck_3238_ == 0)
{
v___x_3083_ = v_b_3075_;
v_isShared_3084_ = v_isSharedCheck_3238_;
goto v_resetjp_3082_;
}
else
{
lean_inc(v_snd_3080_);
lean_inc(v_fst_3081_);
lean_dec(v_b_3075_);
v___x_3083_ = lean_box(0);
v_isShared_3084_ = v_isSharedCheck_3238_;
goto v_resetjp_3082_;
}
v_resetjp_3082_:
{
lean_object* v_fst_3085_; lean_object* v_snd_3086_; lean_object* v___x_3088_; uint8_t v_isShared_3089_; uint8_t v_isSharedCheck_3237_; 
v_fst_3085_ = lean_ctor_get(v_snd_3080_, 0);
v_snd_3086_ = lean_ctor_get(v_snd_3080_, 1);
v_isSharedCheck_3237_ = !lean_is_exclusive(v_snd_3080_);
if (v_isSharedCheck_3237_ == 0)
{
v___x_3088_ = v_snd_3080_;
v_isShared_3089_ = v_isSharedCheck_3237_;
goto v_resetjp_3087_;
}
else
{
lean_inc(v_snd_3086_);
lean_inc(v_fst_3085_);
lean_dec(v_snd_3080_);
v___x_3088_ = lean_box(0);
v_isShared_3089_ = v_isSharedCheck_3237_;
goto v_resetjp_3087_;
}
v_resetjp_3087_:
{
lean_object* v_a_3090_; lean_object* v_id_3091_; lean_object* v_labels_3092_; lean_object* v_hash_3093_; lean_object* v_origin_3094_; lean_object* v___y_3096_; lean_object* v___y_3097_; lean_object* v___y_3098_; lean_object* v___y_3099_; lean_object* v___y_3100_; lean_object* v___y_3101_; lean_object* v___y_3102_; lean_object* v___y_3103_; lean_object* v___x_3115_; lean_object* v_verified_3116_; lean_object* v___x_3117_; lean_object* v___x_3118_; lean_object* v___y_3120_; lean_object* v___y_3121_; lean_object* v___y_3122_; lean_object* v___y_3123_; lean_object* v___y_3124_; lean_object* v___y_3125_; lean_object* v___y_3126_; lean_object* v___y_3131_; lean_object* v___y_3132_; size_t v___y_3133_; lean_object* v___y_3134_; lean_object* v___y_3135_; lean_object* v___y_3136_; lean_object* v___y_3137_; lean_object* v___y_3138_; lean_object* v___y_3145_; lean_object* v___y_3146_; size_t v___y_3147_; lean_object* v___y_3148_; lean_object* v___y_3149_; lean_object* v___y_3150_; lean_object* v___y_3151_; lean_object* v___x_3154_; lean_object* v___y_3156_; lean_object* v___y_3157_; lean_object* v___y_3201_; lean_object* v___y_3202_; lean_object* v___y_3203_; lean_object* v___y_3204_; lean_object* v___y_3207_; lean_object* v___y_3208_; lean_object* v___y_3209_; lean_object* v___y_3210_; 
v_a_3090_ = lean_array_uget_borrowed(v_as_3072_, v_i_3074_);
v_id_3091_ = lean_ctor_get(v_a_3090_, 0);
v_labels_3092_ = lean_ctor_get(v_a_3090_, 1);
v_hash_3093_ = lean_ctor_get(v_a_3090_, 2);
v_origin_3094_ = lean_ctor_get(v_a_3090_, 3);
v___x_3115_ = lean_unsigned_to_nat(0u);
v_verified_3116_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v___x_3117_ = lean_unsigned_to_nat(1u);
v___x_3118_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_3067_, v_id_3091_);
v___x_3154_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v_errors_3068_, v_id_3091_);
if (lean_obj_tag(v___x_3154_) == 1)
{
lean_object* v_val_3217_; lean_object* v___x_3218_; 
v_val_3217_ = lean_ctor_get(v___x_3154_, 0);
lean_inc(v_val_3217_);
lean_inc_ref(v___x_3071_);
v___x_3218_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_unextracted(v___x_3071_, v_id_3091_, v_val_3217_);
if (lean_obj_tag(v___x_3218_) == 0)
{
lean_object* v_a_3219_; lean_object* v___x_3220_; 
v_a_3219_ = lean_ctor_get(v___x_3218_, 0);
lean_inc(v_a_3219_);
lean_dec_ref_known(v___x_3218_, 1);
v___x_3220_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v_a_3219_);
if (lean_obj_tag(v___x_3220_) == 0)
{
lean_dec_ref_known(v___x_3220_, 1);
goto v___jp_3212_;
}
else
{
lean_object* v_a_3221_; lean_object* v___x_3223_; uint8_t v_isShared_3224_; uint8_t v_isSharedCheck_3228_; 
lean_dec_ref_known(v___x_3154_, 1);
lean_dec(v___x_3118_);
lean_del_object(v___x_3088_);
lean_dec(v_snd_3086_);
lean_dec(v_fst_3085_);
lean_del_object(v___x_3083_);
lean_dec(v_fst_3081_);
lean_dec_ref(v___x_3071_);
v_a_3221_ = lean_ctor_get(v___x_3220_, 0);
v_isSharedCheck_3228_ = !lean_is_exclusive(v___x_3220_);
if (v_isSharedCheck_3228_ == 0)
{
v___x_3223_ = v___x_3220_;
v_isShared_3224_ = v_isSharedCheck_3228_;
goto v_resetjp_3222_;
}
else
{
lean_inc(v_a_3221_);
lean_dec(v___x_3220_);
v___x_3223_ = lean_box(0);
v_isShared_3224_ = v_isSharedCheck_3228_;
goto v_resetjp_3222_;
}
v_resetjp_3222_:
{
lean_object* v___x_3226_; 
if (v_isShared_3224_ == 0)
{
v___x_3226_ = v___x_3223_;
goto v_reusejp_3225_;
}
else
{
lean_object* v_reuseFailAlloc_3227_; 
v_reuseFailAlloc_3227_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3227_, 0, v_a_3221_);
v___x_3226_ = v_reuseFailAlloc_3227_;
goto v_reusejp_3225_;
}
v_reusejp_3225_:
{
return v___x_3226_;
}
}
}
}
else
{
lean_object* v_a_3229_; lean_object* v___x_3231_; uint8_t v_isShared_3232_; uint8_t v_isSharedCheck_3236_; 
lean_dec_ref_known(v___x_3154_, 1);
lean_dec(v___x_3118_);
lean_del_object(v___x_3088_);
lean_dec(v_snd_3086_);
lean_dec(v_fst_3085_);
lean_del_object(v___x_3083_);
lean_dec(v_fst_3081_);
lean_dec_ref(v___x_3071_);
v_a_3229_ = lean_ctor_get(v___x_3218_, 0);
v_isSharedCheck_3236_ = !lean_is_exclusive(v___x_3218_);
if (v_isSharedCheck_3236_ == 0)
{
v___x_3231_ = v___x_3218_;
v_isShared_3232_ = v_isSharedCheck_3236_;
goto v_resetjp_3230_;
}
else
{
lean_inc(v_a_3229_);
lean_dec(v___x_3218_);
v___x_3231_ = lean_box(0);
v_isShared_3232_ = v_isSharedCheck_3236_;
goto v_resetjp_3230_;
}
v_resetjp_3230_:
{
lean_object* v___x_3234_; 
if (v_isShared_3232_ == 0)
{
v___x_3234_ = v___x_3231_;
goto v_reusejp_3233_;
}
else
{
lean_object* v_reuseFailAlloc_3235_; 
v_reuseFailAlloc_3235_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3235_, 0, v_a_3229_);
v___x_3234_ = v_reuseFailAlloc_3235_;
goto v_reusejp_3233_;
}
v_reusejp_3233_:
{
return v___x_3234_;
}
}
}
}
else
{
goto v___jp_3212_;
}
v___jp_3095_:
{
lean_object* v___x_3104_; lean_object* v___x_3105_; lean_object* v___x_3107_; 
lean_inc_ref(v_hash_3093_);
lean_inc_ref(v_id_3091_);
v___x_3104_ = lean_alloc_ctor(0, 8, 0);
lean_ctor_set(v___x_3104_, 0, v_id_3091_);
lean_ctor_set(v___x_3104_, 1, v___y_3096_);
lean_ctor_set(v___x_3104_, 2, v_hash_3093_);
lean_ctor_set(v___x_3104_, 3, v___y_3102_);
lean_ctor_set(v___x_3104_, 4, v___y_3098_);
lean_ctor_set(v___x_3104_, 5, v___y_3099_);
lean_ctor_set(v___x_3104_, 6, v___y_3101_);
lean_ctor_set(v___x_3104_, 7, v___y_3103_);
v___x_3105_ = lean_array_push(v_fst_3081_, v___x_3104_);
if (v_isShared_3089_ == 0)
{
lean_ctor_set(v___x_3088_, 1, v___y_3097_);
lean_ctor_set(v___x_3088_, 0, v___y_3100_);
v___x_3107_ = v___x_3088_;
goto v_reusejp_3106_;
}
else
{
lean_object* v_reuseFailAlloc_3114_; 
v_reuseFailAlloc_3114_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3114_, 0, v___y_3100_);
lean_ctor_set(v_reuseFailAlloc_3114_, 1, v___y_3097_);
v___x_3107_ = v_reuseFailAlloc_3114_;
goto v_reusejp_3106_;
}
v_reusejp_3106_:
{
lean_object* v___x_3109_; 
if (v_isShared_3084_ == 0)
{
lean_ctor_set(v___x_3083_, 1, v___x_3107_);
lean_ctor_set(v___x_3083_, 0, v___x_3105_);
v___x_3109_ = v___x_3083_;
goto v_reusejp_3108_;
}
else
{
lean_object* v_reuseFailAlloc_3113_; 
v_reuseFailAlloc_3113_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3113_, 0, v___x_3105_);
lean_ctor_set(v_reuseFailAlloc_3113_, 1, v___x_3107_);
v___x_3109_ = v_reuseFailAlloc_3113_;
goto v_reusejp_3108_;
}
v_reusejp_3108_:
{
size_t v___x_3110_; size_t v___x_3111_; lean_object* v___x_3112_; 
v___x_3110_ = ((size_t)1ULL);
v___x_3111_ = lean_usize_add(v_i_3074_, v___x_3110_);
v___x_3112_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41(v___x_3067_, v_errors_3068_, v_require_3069_, v_results_3070_, v_replaced_3066_, v___x_3071_, v_as_3072_, v_sz_3073_, v___x_3111_, v___x_3109_);
return v___x_3112_;
}
}
}
v___jp_3119_:
{
if (lean_obj_tag(v___x_3118_) == 0)
{
lean_object* v___x_3127_; 
v___x_3127_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__0);
v___y_3096_ = v___y_3120_;
v___y_3097_ = v___y_3121_;
v___y_3098_ = v___y_3122_;
v___y_3099_ = v___y_3123_;
v___y_3100_ = v___y_3124_;
v___y_3101_ = v___y_3126_;
v___y_3102_ = v___y_3125_;
v___y_3103_ = v___x_3127_;
goto v___jp_3095_;
}
else
{
lean_object* v_val_3128_; lean_object* v_data_3129_; 
v_val_3128_ = lean_ctor_get(v___x_3118_, 0);
lean_inc(v_val_3128_);
lean_dec_ref_known(v___x_3118_, 1);
v_data_3129_ = lean_ctor_get(v_val_3128_, 5);
lean_inc(v_data_3129_);
lean_dec(v_val_3128_);
v___y_3096_ = v___y_3120_;
v___y_3097_ = v___y_3121_;
v___y_3098_ = v___y_3122_;
v___y_3099_ = v___y_3123_;
v___y_3100_ = v___y_3124_;
v___y_3101_ = v___y_3126_;
v___y_3102_ = v___y_3125_;
v___y_3103_ = v_data_3129_;
goto v___jp_3095_;
}
}
v___jp_3130_:
{
lean_object* v___x_3139_; lean_object* v___x_3140_; uint8_t v___x_3141_; 
v___x_3139_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31_spec__41___closed__1));
v___x_3140_ = lean_array_get_size(v___y_3135_);
v___x_3141_ = lean_nat_dec_lt(v___x_3115_, v___x_3140_);
if (v___x_3141_ == 0)
{
lean_dec_ref(v___y_3135_);
v___y_3120_ = v___y_3131_;
v___y_3121_ = v___y_3132_;
v___y_3122_ = v___y_3138_;
v___y_3123_ = v___y_3134_;
v___y_3124_ = v___y_3136_;
v___y_3125_ = v___y_3137_;
v___y_3126_ = v___x_3139_;
goto v___jp_3119_;
}
else
{
size_t v___x_3142_; lean_object* v___x_3143_; 
v___x_3142_ = lean_usize_of_nat(v___x_3140_);
lean_inc_ref(v_id_3091_);
v___x_3143_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__30(v_id_3091_, v_replaced_3066_, v___y_3135_, v___y_3133_, v___x_3142_, v___x_3139_);
lean_dec_ref(v___y_3135_);
v___y_3120_ = v___y_3131_;
v___y_3121_ = v___y_3132_;
v___y_3122_ = v___y_3138_;
v___y_3123_ = v___y_3134_;
v___y_3124_ = v___y_3136_;
v___y_3125_ = v___y_3137_;
v___y_3126_ = v___x_3143_;
goto v___jp_3119_;
}
}
v___jp_3144_:
{
if (lean_obj_tag(v___x_3118_) == 0)
{
v___y_3131_ = v___y_3145_;
v___y_3132_ = v___y_3146_;
v___y_3133_ = v___y_3147_;
v___y_3134_ = v___y_3148_;
v___y_3135_ = v___y_3149_;
v___y_3136_ = v___y_3150_;
v___y_3137_ = v___y_3151_;
v___y_3138_ = v_verified_3116_;
goto v___jp_3130_;
}
else
{
lean_object* v_val_3152_; lean_object* v_dependencies_3153_; 
v_val_3152_ = lean_ctor_get(v___x_3118_, 0);
lean_inc(v_val_3152_);
v_dependencies_3153_ = lean_ctor_get(v_val_3152_, 2);
lean_inc_ref(v_dependencies_3153_);
lean_dec(v_val_3152_);
v___y_3131_ = v___y_3145_;
v___y_3132_ = v___y_3146_;
v___y_3133_ = v___y_3147_;
v___y_3134_ = v___y_3148_;
v___y_3135_ = v___y_3149_;
v___y_3136_ = v___y_3150_;
v___y_3137_ = v___y_3151_;
v___y_3138_ = v_dependencies_3153_;
goto v___jp_3130_;
}
}
v___jp_3155_:
{
lean_object* v___x_3158_; lean_object* v___x_3159_; size_t v_sz_3160_; size_t v___x_3161_; lean_object* v___x_3162_; 
v___x_3158_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3158_, 0, v_snd_3086_);
lean_ctor_set(v___x_3158_, 1, v___y_3156_);
v___x_3159_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3159_, 0, v_fst_3085_);
lean_ctor_set(v___x_3159_, 1, v___x_3158_);
v_sz_3160_ = lean_array_size(v___y_3157_);
v___x_3161_ = ((size_t)0ULL);
lean_inc_ref(v_id_3091_);
v___x_3162_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__29(v_id_3091_, v_require_3069_, v___x_3154_, v_results_3070_, v___y_3157_, v_sz_3160_, v___x_3161_, v___x_3159_);
if (lean_obj_tag(v___x_3162_) == 0)
{
lean_object* v_a_3163_; lean_object* v___x_3165_; uint8_t v_isShared_3166_; uint8_t v_isSharedCheck_3191_; 
v_a_3163_ = lean_ctor_get(v___x_3162_, 0);
v_isSharedCheck_3191_ = !lean_is_exclusive(v___x_3162_);
if (v_isSharedCheck_3191_ == 0)
{
v___x_3165_ = v___x_3162_;
v_isShared_3166_ = v_isSharedCheck_3191_;
goto v_resetjp_3164_;
}
else
{
lean_inc(v_a_3163_);
lean_dec(v___x_3162_);
v___x_3165_ = lean_box(0);
v_isShared_3166_ = v_isSharedCheck_3191_;
goto v_resetjp_3164_;
}
v_resetjp_3164_:
{
if (lean_obj_tag(v_a_3163_) == 0)
{
lean_object* v_a_3167_; lean_object* v___x_3169_; uint8_t v_isShared_3170_; uint8_t v_isSharedCheck_3177_; 
lean_dec_ref(v___y_3157_);
lean_dec(v___x_3118_);
lean_del_object(v___x_3088_);
lean_del_object(v___x_3083_);
lean_dec(v_fst_3081_);
lean_dec_ref(v___x_3071_);
v_a_3167_ = lean_ctor_get(v_a_3163_, 0);
v_isSharedCheck_3177_ = !lean_is_exclusive(v_a_3163_);
if (v_isSharedCheck_3177_ == 0)
{
v___x_3169_ = v_a_3163_;
v_isShared_3170_ = v_isSharedCheck_3177_;
goto v_resetjp_3168_;
}
else
{
lean_inc(v_a_3167_);
lean_dec(v_a_3163_);
v___x_3169_ = lean_box(0);
v_isShared_3170_ = v_isSharedCheck_3177_;
goto v_resetjp_3168_;
}
v_resetjp_3168_:
{
lean_object* v___x_3172_; 
if (v_isShared_3170_ == 0)
{
v___x_3172_ = v___x_3169_;
goto v_reusejp_3171_;
}
else
{
lean_object* v_reuseFailAlloc_3176_; 
v_reuseFailAlloc_3176_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3176_, 0, v_a_3167_);
v___x_3172_ = v_reuseFailAlloc_3176_;
goto v_reusejp_3171_;
}
v_reusejp_3171_:
{
lean_object* v___x_3174_; 
if (v_isShared_3166_ == 0)
{
lean_ctor_set(v___x_3165_, 0, v___x_3172_);
v___x_3174_ = v___x_3165_;
goto v_reusejp_3173_;
}
else
{
lean_object* v_reuseFailAlloc_3175_; 
v_reuseFailAlloc_3175_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3175_, 0, v___x_3172_);
v___x_3174_ = v_reuseFailAlloc_3175_;
goto v_reusejp_3173_;
}
v_reusejp_3173_:
{
return v___x_3174_;
}
}
}
}
else
{
lean_object* v_a_3178_; lean_object* v_snd_3179_; 
lean_del_object(v___x_3165_);
v_a_3178_ = lean_ctor_get(v_a_3163_, 0);
lean_inc(v_a_3178_);
lean_dec_ref_known(v_a_3163_, 1);
v_snd_3179_ = lean_ctor_get(v_a_3178_, 1);
lean_inc(v_snd_3179_);
if (lean_obj_tag(v___x_3118_) == 0)
{
lean_object* v_fst_3180_; lean_object* v_fst_3181_; lean_object* v_snd_3182_; lean_object* v_file_3183_; lean_object* v___x_3184_; 
v_fst_3180_ = lean_ctor_get(v_a_3178_, 0);
lean_inc(v_fst_3180_);
lean_dec(v_a_3178_);
v_fst_3181_ = lean_ctor_get(v_snd_3179_, 0);
lean_inc(v_fst_3181_);
v_snd_3182_ = lean_ctor_get(v_snd_3179_, 1);
lean_inc(v_snd_3182_);
lean_dec(v_snd_3179_);
v_file_3183_ = lean_ctor_get(v_origin_3094_, 0);
v___x_3184_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc_ref(v_file_3183_);
v___y_3145_ = v_file_3183_;
v___y_3146_ = v_fst_3181_;
v___y_3147_ = v___x_3161_;
v___y_3148_ = v_snd_3182_;
v___y_3149_ = v___y_3157_;
v___y_3150_ = v_fst_3180_;
v___y_3151_ = v___x_3184_;
goto v___jp_3144_;
}
else
{
lean_object* v_val_3185_; lean_object* v_fst_3186_; lean_object* v_fst_3187_; lean_object* v_snd_3188_; lean_object* v_file_3189_; lean_object* v_model_3190_; 
v_val_3185_ = lean_ctor_get(v___x_3118_, 0);
lean_inc(v_val_3185_);
v_fst_3186_ = lean_ctor_get(v_a_3178_, 0);
lean_inc(v_fst_3186_);
lean_dec(v_a_3178_);
v_fst_3187_ = lean_ctor_get(v_snd_3179_, 0);
lean_inc(v_fst_3187_);
v_snd_3188_ = lean_ctor_get(v_snd_3179_, 1);
lean_inc(v_snd_3188_);
lean_dec(v_snd_3179_);
v_file_3189_ = lean_ctor_get(v_origin_3094_, 0);
v_model_3190_ = lean_ctor_get(v_val_3185_, 1);
lean_inc_ref(v_model_3190_);
lean_dec(v_val_3185_);
lean_inc_ref(v_file_3189_);
v___y_3145_ = v_file_3189_;
v___y_3146_ = v_fst_3187_;
v___y_3147_ = v___x_3161_;
v___y_3148_ = v_snd_3188_;
v___y_3149_ = v___y_3157_;
v___y_3150_ = v_fst_3186_;
v___y_3151_ = v_model_3190_;
goto v___jp_3144_;
}
}
}
}
else
{
lean_object* v_a_3192_; lean_object* v___x_3194_; uint8_t v_isShared_3195_; uint8_t v_isSharedCheck_3199_; 
lean_dec_ref(v___y_3157_);
lean_dec(v___x_3118_);
lean_del_object(v___x_3088_);
lean_del_object(v___x_3083_);
lean_dec(v_fst_3081_);
lean_dec_ref(v___x_3071_);
v_a_3192_ = lean_ctor_get(v___x_3162_, 0);
v_isSharedCheck_3199_ = !lean_is_exclusive(v___x_3162_);
if (v_isSharedCheck_3199_ == 0)
{
v___x_3194_ = v___x_3162_;
v_isShared_3195_ = v_isSharedCheck_3199_;
goto v_resetjp_3193_;
}
else
{
lean_inc(v_a_3192_);
lean_dec(v___x_3162_);
v___x_3194_ = lean_box(0);
v_isShared_3195_ = v_isSharedCheck_3199_;
goto v_resetjp_3193_;
}
v_resetjp_3193_:
{
lean_object* v___x_3197_; 
if (v_isShared_3195_ == 0)
{
v___x_3197_ = v___x_3194_;
goto v_reusejp_3196_;
}
else
{
lean_object* v_reuseFailAlloc_3198_; 
v_reuseFailAlloc_3198_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3198_, 0, v_a_3192_);
v___x_3197_ = v_reuseFailAlloc_3198_;
goto v_reusejp_3196_;
}
v_reusejp_3196_:
{
return v___x_3197_;
}
}
}
}
v___jp_3200_:
{
lean_object* v___x_3205_; 
lean_inc_ref(v_labels_3092_);
v___x_3205_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Batch_filesUnder_spec__1___redArg(v___y_3203_, v_labels_3092_, v___y_3201_, v___y_3204_);
lean_dec(v___y_3204_);
lean_dec(v___y_3203_);
v___y_3156_ = v___y_3202_;
v___y_3157_ = v___x_3205_;
goto v___jp_3155_;
}
v___jp_3206_:
{
uint8_t v___x_3211_; 
v___x_3211_ = lean_nat_dec_le(v___y_3210_, v___y_3209_);
if (v___x_3211_ == 0)
{
lean_dec(v___y_3209_);
lean_inc(v___y_3210_);
v___y_3201_ = v___y_3210_;
v___y_3202_ = v___y_3207_;
v___y_3203_ = v___y_3208_;
v___y_3204_ = v___y_3210_;
goto v___jp_3200_;
}
else
{
v___y_3201_ = v___y_3210_;
v___y_3202_ = v___y_3207_;
v___y_3203_ = v___y_3208_;
v___y_3204_ = v___y_3209_;
goto v___jp_3200_;
}
}
v___jp_3212_:
{
lean_object* v___x_3213_; uint8_t v___x_3214_; 
v___x_3213_ = lean_array_get_size(v_labels_3092_);
v___x_3214_ = lean_nat_dec_eq(v___x_3213_, v___x_3115_);
if (v___x_3214_ == 0)
{
lean_object* v___x_3215_; uint8_t v___x_3216_; 
v___x_3215_ = lean_nat_sub(v___x_3213_, v___x_3117_);
v___x_3216_ = lean_nat_dec_le(v___x_3115_, v___x_3215_);
if (v___x_3216_ == 0)
{
lean_inc(v___x_3215_);
v___y_3207_ = v_verified_3116_;
v___y_3208_ = v___x_3213_;
v___y_3209_ = v___x_3215_;
v___y_3210_ = v___x_3215_;
goto v___jp_3206_;
}
else
{
v___y_3207_ = v_verified_3116_;
v___y_3208_ = v___x_3213_;
v___y_3209_ = v___x_3215_;
v___y_3210_ = v___x_3115_;
goto v___jp_3206_;
}
}
else
{
lean_inc_ref(v_labels_3092_);
v___y_3156_ = v_verified_3116_;
v___y_3157_ = v_labels_3092_;
goto v___jp_3155_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31___boxed(lean_object* v_replaced_3239_, lean_object* v___x_3240_, lean_object* v_errors_3241_, lean_object* v_require_3242_, lean_object* v_results_3243_, lean_object* v___x_3244_, lean_object* v_as_3245_, lean_object* v_sz_3246_, lean_object* v_i_3247_, lean_object* v_b_3248_, lean_object* v___y_3249_){
_start:
{
uint8_t v_require_boxed_3250_; size_t v_sz_boxed_3251_; size_t v_i_boxed_3252_; lean_object* v_res_3253_; 
v_require_boxed_3250_ = lean_unbox(v_require_3242_);
v_sz_boxed_3251_ = lean_unbox_usize(v_sz_3246_);
lean_dec(v_sz_3246_);
v_i_boxed_3252_ = lean_unbox_usize(v_i_3247_);
lean_dec(v_i_3247_);
v_res_3253_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31(v_replaced_3239_, v___x_3240_, v_errors_3241_, v_require_boxed_3250_, v_results_3243_, v___x_3244_, v_as_3245_, v_sz_boxed_3251_, v_i_boxed_3252_, v_b_3248_);
lean_dec_ref(v_as_3245_);
lean_dec_ref(v_results_3243_);
lean_dec_ref(v_errors_3241_);
lean_dec_ref(v___x_3240_);
lean_dec_ref(v_replaced_3239_);
return v_res_3253_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(lean_object* v_as_x27_3254_, lean_object* v_b_3255_){
_start:
{
if (lean_obj_tag(v_as_x27_3254_) == 0)
{
return v_b_3255_;
}
else
{
lean_object* v_head_3256_; lean_object* v_tail_3257_; lean_object* v_fst_3258_; lean_object* v_snd_3259_; lean_object* v_r_3260_; 
v_head_3256_ = lean_ctor_get(v_as_x27_3254_, 0);
v_tail_3257_ = lean_ctor_get(v_as_x27_3254_, 1);
v_fst_3258_ = lean_ctor_get(v_head_3256_, 0);
v_snd_3259_ = lean_ctor_get(v_head_3256_, 1);
lean_inc(v_snd_3259_);
lean_inc(v_fst_3258_);
v_r_3260_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_b_3255_, v_fst_3258_, v_snd_3259_);
v_as_x27_3254_ = v_tail_3257_;
v_b_3255_ = v_r_3260_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg___boxed(lean_object* v_as_x27_3262_, lean_object* v_b_3263_){
_start:
{
lean_object* v_res_3264_; 
v_res_3264_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(v_as_x27_3262_, v_b_3263_);
lean_dec(v_as_x27_3262_);
return v_res_3264_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10(lean_object* v_m_3265_, lean_object* v_l_3266_){
_start:
{
lean_object* v___x_3267_; 
v___x_3267_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(v_l_3266_, v_m_3265_);
return v___x_3267_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10___boxed(lean_object* v_m_3268_, lean_object* v_l_3269_){
_start:
{
lean_object* v_res_3270_; 
v_res_3270_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10(v_m_3268_, v_l_3269_);
lean_dec(v_l_3269_);
return v_res_3270_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__0(lean_object* v_a_3271_, lean_object* v_a_3272_){
_start:
{
if (lean_obj_tag(v_a_3271_) == 0)
{
lean_object* v___x_3273_; 
v___x_3273_ = l_List_reverse___redArg(v_a_3272_);
return v___x_3273_;
}
else
{
lean_object* v_head_3274_; lean_object* v_tail_3275_; lean_object* v___x_3277_; uint8_t v_isShared_3278_; uint8_t v_isSharedCheck_3284_; 
v_head_3274_ = lean_ctor_get(v_a_3271_, 0);
v_tail_3275_ = lean_ctor_get(v_a_3271_, 1);
v_isSharedCheck_3284_ = !lean_is_exclusive(v_a_3271_);
if (v_isSharedCheck_3284_ == 0)
{
v___x_3277_ = v_a_3271_;
v_isShared_3278_ = v_isSharedCheck_3284_;
goto v_resetjp_3276_;
}
else
{
lean_inc(v_tail_3275_);
lean_inc(v_head_3274_);
lean_dec(v_a_3271_);
v___x_3277_ = lean_box(0);
v_isShared_3278_ = v_isSharedCheck_3284_;
goto v_resetjp_3276_;
}
v_resetjp_3276_:
{
lean_object* v_path_3279_; lean_object* v___x_3281_; 
v_path_3279_ = lean_ctor_get(v_head_3274_, 2);
lean_inc_ref(v_path_3279_);
lean_dec(v_head_3274_);
if (v_isShared_3278_ == 0)
{
lean_ctor_set(v___x_3277_, 1, v_a_3272_);
lean_ctor_set(v___x_3277_, 0, v_path_3279_);
v___x_3281_ = v___x_3277_;
goto v_reusejp_3280_;
}
else
{
lean_object* v_reuseFailAlloc_3283_; 
v_reuseFailAlloc_3283_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3283_, 0, v_path_3279_);
lean_ctor_set(v_reuseFailAlloc_3283_, 1, v_a_3272_);
v___x_3281_ = v_reuseFailAlloc_3283_;
goto v_reusejp_3280_;
}
v_reusejp_3280_:
{
v_a_3271_ = v_tail_3275_;
v_a_3272_ = v___x_3281_;
goto _start;
}
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1(void){
_start:
{
lean_object* v___x_3286_; lean_object* v___x_3287_; 
v___x_3286_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0));
v___x_3287_ = lean_string_utf8_byte_size(v___x_3286_);
return v___x_3287_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8(lean_object* v_x_3288_){
_start:
{
if (lean_obj_tag(v_x_3288_) == 0)
{
uint8_t v___x_3289_; 
v___x_3289_ = 0;
return v___x_3289_;
}
else
{
lean_object* v_head_3290_; lean_object* v_tail_3291_; lean_object* v___x_3292_; lean_object* v___x_3293_; lean_object* v___x_3294_; uint8_t v___x_3295_; 
v_head_3290_ = lean_ctor_get(v_x_3288_, 0);
v_tail_3291_ = lean_ctor_get(v_x_3288_, 1);
v___x_3292_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0));
v___x_3293_ = lean_string_utf8_byte_size(v_head_3290_);
v___x_3294_ = lean_obj_once(&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1, &lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1_once, _init_lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1);
v___x_3295_ = lean_nat_dec_le(v___x_3294_, v___x_3293_);
if (v___x_3295_ == 0)
{
v_x_3288_ = v_tail_3291_;
goto _start;
}
else
{
lean_object* v___x_3297_; uint8_t v___x_3298_; 
v___x_3297_ = lean_unsigned_to_nat(0u);
v___x_3298_ = lean_string_memcmp(v_head_3290_, v___x_3292_, v___x_3297_, v___x_3297_, v___x_3294_);
if (v___x_3298_ == 0)
{
v_x_3288_ = v_tail_3291_;
goto _start;
}
else
{
return v___x_3298_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___boxed(lean_object* v_x_3300_){
_start:
{
uint8_t v_res_3301_; lean_object* v_r_3302_; 
v_res_3301_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8(v_x_3300_);
lean_dec(v_x_3300_);
v_r_3302_ = lean_box(v_res_3301_);
return v_r_3302_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7(lean_object* v_built_3303_, lean_object* v_a_3304_, lean_object* v_a_3305_){
_start:
{
if (lean_obj_tag(v_a_3304_) == 0)
{
lean_object* v___x_3306_; 
v___x_3306_ = l_List_reverse___redArg(v_a_3305_);
return v___x_3306_;
}
else
{
lean_object* v_head_3307_; lean_object* v_tail_3308_; lean_object* v___x_3310_; uint8_t v_isShared_3311_; uint8_t v_isSharedCheck_3331_; 
v_head_3307_ = lean_ctor_get(v_a_3304_, 0);
v_tail_3308_ = lean_ctor_get(v_a_3304_, 1);
v_isSharedCheck_3331_ = !lean_is_exclusive(v_a_3304_);
if (v_isSharedCheck_3331_ == 0)
{
v___x_3310_ = v_a_3304_;
v_isShared_3311_ = v_isSharedCheck_3331_;
goto v_resetjp_3309_;
}
else
{
lean_inc(v_tail_3308_);
lean_inc(v_head_3307_);
lean_dec(v_a_3304_);
v___x_3310_ = lean_box(0);
v_isShared_3311_ = v_isSharedCheck_3331_;
goto v_resetjp_3309_;
}
v_resetjp_3309_:
{
lean_object* v___x_3317_; lean_object* v___x_3318_; lean_object* v___x_3319_; uint8_t v___x_3320_; 
v___x_3317_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__0));
v___x_3318_ = lean_string_utf8_byte_size(v_head_3307_);
v___x_3319_ = lean_obj_once(&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1, &lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1_once, _init_lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8___closed__1);
v___x_3320_ = lean_nat_dec_le(v___x_3319_, v___x_3318_);
if (v___x_3320_ == 0)
{
goto v___jp_3312_;
}
else
{
lean_object* v___x_3321_; uint8_t v___x_3322_; 
v___x_3321_ = lean_unsigned_to_nat(0u);
v___x_3322_ = lean_string_memcmp(v_head_3307_, v___x_3317_, v___x_3321_, v___x_3321_, v___x_3319_);
if (v___x_3322_ == 0)
{
goto v___jp_3312_;
}
else
{
lean_object* v___x_3323_; lean_object* v___x_3324_; lean_object* v___x_3325_; lean_object* v___x_3326_; lean_object* v___x_3327_; lean_object* v___x_3328_; uint8_t v___x_3329_; 
v___x_3323_ = lean_unsigned_to_nat(7u);
lean_inc_n(v_head_3307_, 2);
v___x_3324_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_3324_, 0, v_head_3307_);
lean_ctor_set(v___x_3324_, 1, v___x_3321_);
lean_ctor_set(v___x_3324_, 2, v___x_3318_);
v___x_3325_ = l_String_Slice_Pos_nextn(v___x_3324_, v___x_3321_, v___x_3323_);
lean_dec_ref_known(v___x_3324_, 3);
v___x_3326_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_3326_, 0, v_head_3307_);
lean_ctor_set(v___x_3326_, 1, v___x_3325_);
lean_ctor_set(v___x_3326_, 2, v___x_3318_);
v___x_3327_ = l_String_Slice_trimAscii(v___x_3326_);
v___x_3328_ = l_String_Slice_toString(v___x_3327_);
lean_dec_ref(v___x_3327_);
v___x_3329_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_built_3303_, v___x_3328_);
lean_dec_ref(v___x_3328_);
if (v___x_3329_ == 0)
{
lean_del_object(v___x_3310_);
lean_dec(v_head_3307_);
v_a_3304_ = v_tail_3308_;
goto _start;
}
else
{
goto v___jp_3312_;
}
}
}
v___jp_3312_:
{
lean_object* v___x_3314_; 
if (v_isShared_3311_ == 0)
{
lean_ctor_set(v___x_3310_, 1, v_a_3305_);
v___x_3314_ = v___x_3310_;
goto v_reusejp_3313_;
}
else
{
lean_object* v_reuseFailAlloc_3316_; 
v_reuseFailAlloc_3316_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3316_, 0, v_head_3307_);
lean_ctor_set(v_reuseFailAlloc_3316_, 1, v_a_3305_);
v___x_3314_ = v_reuseFailAlloc_3316_;
goto v_reusejp_3313_;
}
v_reusejp_3313_:
{
v_a_3304_ = v_tail_3308_;
v_a_3305_ = v___x_3314_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7___boxed(lean_object* v_built_3332_, lean_object* v_a_3333_, lean_object* v_a_3334_){
_start:
{
lean_object* v_res_3335_; 
v_res_3335_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7(v_built_3332_, v_a_3333_, v_a_3334_);
lean_dec_ref(v_built_3332_);
return v_res_3335_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50(lean_object* v_built_3337_, lean_object* v_backend_3338_, lean_object* v_ctx_3339_, lean_object* v___x_3340_, lean_object* v_as_3341_, size_t v_sz_3342_, size_t v_i_3343_, lean_object* v_b_3344_){
_start:
{
lean_object* v_a_3347_; uint8_t v___x_3351_; 
v___x_3351_ = lean_usize_dec_lt(v_i_3343_, v_sz_3342_);
if (v___x_3351_ == 0)
{
lean_object* v___x_3352_; lean_object* v___x_3353_; 
lean_dec_ref(v___x_3340_);
lean_dec_ref(v_ctx_3339_);
lean_dec_ref(v_backend_3338_);
v___x_3352_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3352_, 0, v_b_3344_);
v___x_3353_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3353_, 0, v___x_3352_);
return v___x_3353_;
}
else
{
lean_object* v_a_3354_; lean_object* v_module_3355_; lean_object* v_path_3356_; lean_object* v_text_3357_; lean_object* v___x_3369_; lean_object* v___x_3370_; lean_object* v___x_3371_; lean_object* v___x_3372_; lean_object* v___x_3373_; uint8_t v___x_3374_; 
v_a_3354_ = lean_array_uget_borrowed(v_as_3341_, v_i_3343_);
v_module_3355_ = lean_ctor_get(v_a_3354_, 0);
v_path_3356_ = lean_ctor_get(v_a_3354_, 1);
v_text_3357_ = lean_ctor_get(v_a_3354_, 2);
v___x_3369_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___closed__0));
v___x_3370_ = lean_unsigned_to_nat(0u);
v___x_3371_ = lean_box(0);
v___x_3372_ = l_String_splitOnAux(v_text_3357_, v___x_3369_, v___x_3370_, v___x_3370_, v___x_3370_, v___x_3371_);
v___x_3373_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__7(v_built_3337_, v___x_3372_, v___x_3371_);
v___x_3374_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Verify_obligations_spec__8(v___x_3373_);
if (v___x_3374_ == 0)
{
lean_object* v___x_3375_; uint8_t v___x_3376_; 
lean_dec(v___x_3373_);
lean_inc_ref(v_path_3356_);
lean_inc_ref(v___x_3340_);
v___x_3375_ = l_System_FilePath_join(v___x_3340_, v_path_3356_);
v___x_3376_ = l_System_FilePath_pathExists(v___x_3375_);
if (v___x_3376_ == 0)
{
lean_dec_ref(v___x_3375_);
goto v___jp_3358_;
}
else
{
lean_object* v___x_3377_; 
v___x_3377_ = lean_io_remove_file(v___x_3375_);
lean_dec_ref(v___x_3375_);
if (lean_obj_tag(v___x_3377_) == 0)
{
lean_dec_ref_known(v___x_3377_, 1);
goto v___jp_3358_;
}
else
{
lean_object* v_a_3378_; lean_object* v___x_3380_; uint8_t v_isShared_3381_; uint8_t v_isSharedCheck_3385_; 
lean_dec_ref(v_b_3344_);
lean_dec_ref(v___x_3340_);
lean_dec_ref(v_ctx_3339_);
lean_dec_ref(v_backend_3338_);
v_a_3378_ = lean_ctor_get(v___x_3377_, 0);
v_isSharedCheck_3385_ = !lean_is_exclusive(v___x_3377_);
if (v_isSharedCheck_3385_ == 0)
{
v___x_3380_ = v___x_3377_;
v_isShared_3381_ = v_isSharedCheck_3385_;
goto v_resetjp_3379_;
}
else
{
lean_inc(v_a_3378_);
lean_dec(v___x_3377_);
v___x_3380_ = lean_box(0);
v_isShared_3381_ = v_isSharedCheck_3385_;
goto v_resetjp_3379_;
}
v_resetjp_3379_:
{
lean_object* v___x_3383_; 
if (v_isShared_3381_ == 0)
{
v___x_3383_ = v___x_3380_;
goto v_reusejp_3382_;
}
else
{
lean_object* v_reuseFailAlloc_3384_; 
v_reuseFailAlloc_3384_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3384_, 0, v_a_3378_);
v___x_3383_ = v_reuseFailAlloc_3384_;
goto v_reusejp_3382_;
}
v_reusejp_3382_:
{
return v___x_3383_;
}
}
}
}
}
else
{
lean_object* v___x_3386_; lean_object* v___x_3387_; lean_object* v___x_3388_; 
lean_inc_ref(v_path_3356_);
lean_inc_ref(v___x_3340_);
v___x_3386_ = l_System_FilePath_join(v___x_3340_, v_path_3356_);
v___x_3387_ = l_String_intercalate(v___x_3369_, v___x_3373_);
v___x_3388_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_3386_, v___x_3387_);
if (lean_obj_tag(v___x_3388_) == 0)
{
lean_object* v___x_3389_; 
lean_dec_ref_known(v___x_3388_, 1);
lean_inc_ref(v_module_3355_);
v___x_3389_ = lean_array_push(v_b_3344_, v_module_3355_);
v_a_3347_ = v___x_3389_;
goto v___jp_3346_;
}
else
{
lean_object* v_a_3390_; lean_object* v___x_3392_; uint8_t v_isShared_3393_; uint8_t v_isSharedCheck_3397_; 
lean_dec_ref(v_b_3344_);
lean_dec_ref(v___x_3340_);
lean_dec_ref(v_ctx_3339_);
lean_dec_ref(v_backend_3338_);
v_a_3390_ = lean_ctor_get(v___x_3388_, 0);
v_isSharedCheck_3397_ = !lean_is_exclusive(v___x_3388_);
if (v_isSharedCheck_3397_ == 0)
{
v___x_3392_ = v___x_3388_;
v_isShared_3393_ = v_isSharedCheck_3397_;
goto v_resetjp_3391_;
}
else
{
lean_inc(v_a_3390_);
lean_dec(v___x_3388_);
v___x_3392_ = lean_box(0);
v_isShared_3393_ = v_isSharedCheck_3397_;
goto v_resetjp_3391_;
}
v_resetjp_3391_:
{
lean_object* v___x_3395_; 
if (v_isShared_3393_ == 0)
{
v___x_3395_ = v___x_3392_;
goto v_reusejp_3394_;
}
else
{
lean_object* v_reuseFailAlloc_3396_; 
v_reuseFailAlloc_3396_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3396_, 0, v_a_3390_);
v___x_3395_ = v_reuseFailAlloc_3396_;
goto v_reusejp_3394_;
}
v_reusejp_3394_:
{
return v___x_3395_;
}
}
}
}
v___jp_3358_:
{
lean_object* v___x_3359_; lean_object* v___x_3360_; 
lean_inc_ref(v_path_3356_);
lean_inc_ref(v_backend_3338_);
v___x_3359_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_3338_, v_path_3356_);
lean_inc_ref(v_ctx_3339_);
v___x_3360_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_3339_, v___x_3359_);
if (lean_obj_tag(v___x_3360_) == 0)
{
lean_dec_ref_known(v___x_3360_, 1);
v_a_3347_ = v_b_3344_;
goto v___jp_3346_;
}
else
{
lean_object* v_a_3361_; lean_object* v___x_3363_; uint8_t v_isShared_3364_; uint8_t v_isSharedCheck_3368_; 
lean_dec_ref(v_b_3344_);
lean_dec_ref(v___x_3340_);
lean_dec_ref(v_ctx_3339_);
lean_dec_ref(v_backend_3338_);
v_a_3361_ = lean_ctor_get(v___x_3360_, 0);
v_isSharedCheck_3368_ = !lean_is_exclusive(v___x_3360_);
if (v_isSharedCheck_3368_ == 0)
{
v___x_3363_ = v___x_3360_;
v_isShared_3364_ = v_isSharedCheck_3368_;
goto v_resetjp_3362_;
}
else
{
lean_inc(v_a_3361_);
lean_dec(v___x_3360_);
v___x_3363_ = lean_box(0);
v_isShared_3364_ = v_isSharedCheck_3368_;
goto v_resetjp_3362_;
}
v_resetjp_3362_:
{
lean_object* v___x_3366_; 
if (v_isShared_3364_ == 0)
{
v___x_3366_ = v___x_3363_;
goto v_reusejp_3365_;
}
else
{
lean_object* v_reuseFailAlloc_3367_; 
v_reuseFailAlloc_3367_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3367_, 0, v_a_3361_);
v___x_3366_ = v_reuseFailAlloc_3367_;
goto v_reusejp_3365_;
}
v_reusejp_3365_:
{
return v___x_3366_;
}
}
}
}
}
v___jp_3346_:
{
size_t v___x_3348_; size_t v___x_3349_; 
v___x_3348_ = ((size_t)1ULL);
v___x_3349_ = lean_usize_add(v_i_3343_, v___x_3348_);
v_i_3343_ = v___x_3349_;
v_b_3344_ = v_a_3347_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50___boxed(lean_object* v_built_3398_, lean_object* v_backend_3399_, lean_object* v_ctx_3400_, lean_object* v___x_3401_, lean_object* v_as_3402_, lean_object* v_sz_3403_, lean_object* v_i_3404_, lean_object* v_b_3405_, lean_object* v___y_3406_){
_start:
{
size_t v_sz_boxed_3407_; size_t v_i_boxed_3408_; lean_object* v_res_3409_; 
v_sz_boxed_3407_ = lean_unbox_usize(v_sz_3403_);
lean_dec(v_sz_3403_);
v_i_boxed_3408_ = lean_unbox_usize(v_i_3404_);
lean_dec(v_i_3404_);
v_res_3409_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50(v_built_3398_, v_backend_3399_, v_ctx_3400_, v___x_3401_, v_as_3402_, v_sz_boxed_3407_, v_i_boxed_3408_, v_b_3405_);
lean_dec_ref(v_as_3402_);
lean_dec_ref(v_built_3398_);
return v_res_3409_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(lean_object* v___x_3410_, lean_object* v___x_3411_, lean_object* v___x_3412_, lean_object* v___x_3413_, lean_object* v_verified_3414_, lean_object* v_____r_3415_, lean_object* v_found_3416_, uint8_t v_foreign_3417_){
_start:
{
lean_object* v___y_3419_; lean_object* v___x_3426_; 
v___x_3426_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_3412_, v___x_3413_);
if (lean_obj_tag(v___x_3426_) == 0)
{
v___y_3419_ = v_verified_3414_;
goto v___jp_3418_;
}
else
{
lean_object* v_val_3427_; 
lean_dec_ref(v_verified_3414_);
v_val_3427_ = lean_ctor_get(v___x_3426_, 0);
lean_inc(v_val_3427_);
lean_dec_ref_known(v___x_3426_, 1);
v___y_3419_ = v_val_3427_;
goto v___jp_3418_;
}
v___jp_3418_:
{
lean_object* v___x_3420_; lean_object* v___x_3421_; lean_object* v___x_3422_; lean_object* v___x_3423_; lean_object* v___x_3424_; lean_object* v___x_3425_; 
v___x_3420_ = l_Array_append___redArg(v___x_3410_, v___y_3419_);
lean_dec_ref(v___y_3419_);
v___x_3421_ = lean_box(v_foreign_3417_);
v___x_3422_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3422_, 0, v_found_3416_);
lean_ctor_set(v___x_3422_, 1, v___x_3421_);
v___x_3423_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3423_, 0, v___x_3411_);
lean_ctor_set(v___x_3423_, 1, v___x_3422_);
v___x_3424_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3424_, 0, v___x_3420_);
lean_ctor_set(v___x_3424_, 1, v___x_3423_);
v___x_3425_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3425_, 0, v___x_3424_);
return v___x_3425_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0___boxed(lean_object* v___x_3428_, lean_object* v___x_3429_, lean_object* v___x_3430_, lean_object* v___x_3431_, lean_object* v_verified_3432_, lean_object* v_____r_3433_, lean_object* v_found_3434_, lean_object* v_foreign_3435_){
_start:
{
uint8_t v_foreign_boxed_3436_; lean_object* v_res_3437_; 
v_foreign_boxed_3436_ = lean_unbox(v_foreign_3435_);
v_res_3437_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(v___x_3428_, v___x_3429_, v___x_3430_, v___x_3431_, v_verified_3432_, v_____r_3433_, v_found_3434_, v_foreign_boxed_3436_);
lean_dec_ref(v___x_3431_);
lean_dec_ref(v___x_3430_);
return v_res_3437_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg(lean_object* v___x_3438_, lean_object* v___x_3439_, lean_object* v___x_3440_, lean_object* v_a_3441_){
_start:
{
lean_object* v___y_3443_; lean_object* v_snd_3447_; lean_object* v_snd_3448_; lean_object* v_fst_3449_; lean_object* v___x_3451_; uint8_t v_isShared_3452_; uint8_t v_isSharedCheck_3510_; 
v_snd_3447_ = lean_ctor_get(v_a_3441_, 1);
lean_inc(v_snd_3447_);
v_snd_3448_ = lean_ctor_get(v_snd_3447_, 1);
lean_inc(v_snd_3448_);
v_fst_3449_ = lean_ctor_get(v_a_3441_, 0);
v_isSharedCheck_3510_ = !lean_is_exclusive(v_a_3441_);
if (v_isSharedCheck_3510_ == 0)
{
lean_object* v_unused_3511_; 
v_unused_3511_ = lean_ctor_get(v_a_3441_, 1);
lean_dec(v_unused_3511_);
v___x_3451_ = v_a_3441_;
v_isShared_3452_ = v_isSharedCheck_3510_;
goto v_resetjp_3450_;
}
else
{
lean_inc(v_fst_3449_);
lean_dec(v_a_3441_);
v___x_3451_ = lean_box(0);
v_isShared_3452_ = v_isSharedCheck_3510_;
goto v_resetjp_3450_;
}
v___jp_3442_:
{
if (lean_obj_tag(v___y_3443_) == 0)
{
lean_object* v_a_3444_; 
v_a_3444_ = lean_ctor_get(v___y_3443_, 0);
lean_inc(v_a_3444_);
lean_dec_ref_known(v___y_3443_, 1);
return v_a_3444_;
}
else
{
lean_object* v_a_3445_; 
v_a_3445_ = lean_ctor_get(v___y_3443_, 0);
lean_inc(v_a_3445_);
lean_dec_ref_known(v___y_3443_, 1);
v_a_3441_ = v_a_3445_;
goto _start;
}
}
v_resetjp_3450_:
{
lean_object* v_fst_3453_; lean_object* v___x_3455_; uint8_t v_isShared_3456_; uint8_t v_isSharedCheck_3508_; 
v_fst_3453_ = lean_ctor_get(v_snd_3447_, 0);
v_isSharedCheck_3508_ = !lean_is_exclusive(v_snd_3447_);
if (v_isSharedCheck_3508_ == 0)
{
lean_object* v_unused_3509_; 
v_unused_3509_ = lean_ctor_get(v_snd_3447_, 1);
lean_dec(v_unused_3509_);
v___x_3455_ = v_snd_3447_;
v_isShared_3456_ = v_isSharedCheck_3508_;
goto v_resetjp_3454_;
}
else
{
lean_inc(v_fst_3453_);
lean_dec(v_snd_3447_);
v___x_3455_ = lean_box(0);
v_isShared_3456_ = v_isSharedCheck_3508_;
goto v_resetjp_3454_;
}
v_resetjp_3454_:
{
lean_object* v_fst_3457_; lean_object* v_snd_3458_; lean_object* v___x_3460_; uint8_t v_isShared_3461_; uint8_t v_isSharedCheck_3507_; 
v_fst_3457_ = lean_ctor_get(v_snd_3448_, 0);
v_snd_3458_ = lean_ctor_get(v_snd_3448_, 1);
v_isSharedCheck_3507_ = !lean_is_exclusive(v_snd_3448_);
if (v_isSharedCheck_3507_ == 0)
{
v___x_3460_ = v_snd_3448_;
v_isShared_3461_ = v_isSharedCheck_3507_;
goto v_resetjp_3459_;
}
else
{
lean_inc(v_snd_3458_);
lean_inc(v_fst_3457_);
lean_dec(v_snd_3448_);
v___x_3460_ = lean_box(0);
v_isShared_3461_ = v_isSharedCheck_3507_;
goto v_resetjp_3459_;
}
v_resetjp_3459_:
{
lean_object* v___x_3462_; lean_object* v___x_3463_; lean_object* v___x_3464_; uint8_t v_grew_3465_; 
v___x_3462_ = lean_array_get_size(v_fst_3449_);
v___x_3463_ = lean_unsigned_to_nat(1u);
v___x_3464_ = lean_nat_sub(v___x_3462_, v___x_3463_);
v_grew_3465_ = lean_nat_dec_lt(v___x_3464_, v___x_3462_);
if (v_grew_3465_ == 0)
{
lean_object* v___x_3467_; 
lean_dec(v___x_3464_);
if (v_isShared_3461_ == 0)
{
v___x_3467_ = v___x_3460_;
goto v_reusejp_3466_;
}
else
{
lean_object* v_reuseFailAlloc_3474_; 
v_reuseFailAlloc_3474_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3474_, 0, v_fst_3457_);
lean_ctor_set(v_reuseFailAlloc_3474_, 1, v_snd_3458_);
v___x_3467_ = v_reuseFailAlloc_3474_;
goto v_reusejp_3466_;
}
v_reusejp_3466_:
{
lean_object* v___x_3469_; 
if (v_isShared_3456_ == 0)
{
lean_ctor_set(v___x_3455_, 1, v___x_3467_);
v___x_3469_ = v___x_3455_;
goto v_reusejp_3468_;
}
else
{
lean_object* v_reuseFailAlloc_3473_; 
v_reuseFailAlloc_3473_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3473_, 0, v_fst_3453_);
lean_ctor_set(v_reuseFailAlloc_3473_, 1, v___x_3467_);
v___x_3469_ = v_reuseFailAlloc_3473_;
goto v_reusejp_3468_;
}
v_reusejp_3468_:
{
lean_object* v___x_3471_; 
if (v_isShared_3452_ == 0)
{
lean_ctor_set(v___x_3451_, 1, v___x_3469_);
v___x_3471_ = v___x_3451_;
goto v_reusejp_3470_;
}
else
{
lean_object* v_reuseFailAlloc_3472_; 
v_reuseFailAlloc_3472_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3472_, 0, v_fst_3449_);
lean_ctor_set(v_reuseFailAlloc_3472_, 1, v___x_3469_);
v___x_3471_ = v_reuseFailAlloc_3472_;
goto v_reusejp_3470_;
}
v_reusejp_3470_:
{
return v___x_3471_;
}
}
}
}
else
{
lean_object* v___x_3475_; lean_object* v___x_3476_; uint8_t v___x_3477_; 
v___x_3475_ = lean_array_fget(v_fst_3449_, v___x_3464_);
lean_dec(v___x_3464_);
v___x_3476_ = lean_array_pop(v_fst_3449_);
v___x_3477_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_fst_3453_, v___x_3475_);
if (v___x_3477_ == 0)
{
lean_object* v___x_3478_; lean_object* v_verified_3479_; lean_object* v___x_3480_; lean_object* v___x_3481_; uint8_t v___y_3483_; uint8_t v___x_3487_; 
lean_del_object(v___x_3460_);
lean_del_object(v___x_3455_);
lean_del_object(v___x_3451_);
v___x_3478_ = lean_unsigned_to_nat(0u);
v_verified_3479_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v___x_3480_ = lean_box(0);
lean_inc(v___x_3475_);
v___x_3481_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_3453_, v___x_3475_, v___x_3480_);
v___x_3487_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_3439_, v___x_3475_);
if (v___x_3487_ == 0)
{
lean_object* v___x_3488_; lean_object* v___x_3489_; lean_object* v___x_3490_; lean_object* v___x_3491_; 
v___x_3488_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_3489_ = lean_box(0);
v___x_3490_ = l_String_splitOnAux(v___x_3475_, v___x_3488_, v___x_3478_, v___x_3478_, v___x_3478_, v___x_3489_);
v___x_3491_ = l_List_head_x3f___redArg(v___x_3490_);
lean_dec(v___x_3490_);
if (lean_obj_tag(v___x_3491_) == 0)
{
v___y_3483_ = v___x_3487_;
goto v___jp_3482_;
}
else
{
lean_object* v_val_3492_; uint8_t v___x_3493_; 
v_val_3492_ = lean_ctor_get(v___x_3491_, 0);
lean_inc(v_val_3492_);
lean_dec_ref_known(v___x_3491_, 1);
v___x_3493_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_3440_, v_val_3492_);
lean_dec(v_val_3492_);
v___y_3483_ = v___x_3493_;
goto v___jp_3482_;
}
}
else
{
lean_object* v___x_3494_; uint8_t v___x_3495_; lean_object* v___x_3496_; 
lean_inc(v___x_3475_);
v___x_3494_ = lean_array_push(v_fst_3457_, v___x_3475_);
v___x_3495_ = lean_unbox(v_snd_3458_);
lean_dec(v_snd_3458_);
v___x_3496_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(v___x_3476_, v___x_3481_, v___x_3438_, v___x_3475_, v_verified_3479_, v___x_3480_, v___x_3494_, v___x_3495_);
lean_dec(v___x_3475_);
v___y_3443_ = v___x_3496_;
goto v___jp_3442_;
}
v___jp_3482_:
{
if (v___y_3483_ == 0)
{
uint8_t v___x_3484_; lean_object* v___x_3485_; 
v___x_3484_ = lean_unbox(v_snd_3458_);
lean_dec(v_snd_3458_);
v___x_3485_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(v___x_3476_, v___x_3481_, v___x_3438_, v___x_3475_, v_verified_3479_, v___x_3480_, v_fst_3457_, v___x_3484_);
lean_dec(v___x_3475_);
v___y_3443_ = v___x_3485_;
goto v___jp_3442_;
}
else
{
lean_object* v___x_3486_; 
lean_dec(v_snd_3458_);
v___x_3486_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___lam__0(v___x_3476_, v___x_3481_, v___x_3438_, v___x_3475_, v_verified_3479_, v___x_3480_, v_fst_3457_, v_grew_3465_);
lean_dec(v___x_3475_);
v___y_3443_ = v___x_3486_;
goto v___jp_3442_;
}
}
}
else
{
lean_object* v___x_3498_; 
lean_dec(v___x_3475_);
if (v_isShared_3461_ == 0)
{
v___x_3498_ = v___x_3460_;
goto v_reusejp_3497_;
}
else
{
lean_object* v_reuseFailAlloc_3506_; 
v_reuseFailAlloc_3506_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3506_, 0, v_fst_3457_);
lean_ctor_set(v_reuseFailAlloc_3506_, 1, v_snd_3458_);
v___x_3498_ = v_reuseFailAlloc_3506_;
goto v_reusejp_3497_;
}
v_reusejp_3497_:
{
lean_object* v___x_3500_; 
if (v_isShared_3456_ == 0)
{
lean_ctor_set(v___x_3455_, 1, v___x_3498_);
v___x_3500_ = v___x_3455_;
goto v_reusejp_3499_;
}
else
{
lean_object* v_reuseFailAlloc_3505_; 
v_reuseFailAlloc_3505_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3505_, 0, v_fst_3453_);
lean_ctor_set(v_reuseFailAlloc_3505_, 1, v___x_3498_);
v___x_3500_ = v_reuseFailAlloc_3505_;
goto v_reusejp_3499_;
}
v_reusejp_3499_:
{
lean_object* v___x_3502_; 
if (v_isShared_3452_ == 0)
{
lean_ctor_set(v___x_3451_, 1, v___x_3500_);
lean_ctor_set(v___x_3451_, 0, v___x_3476_);
v___x_3502_ = v___x_3451_;
goto v_reusejp_3501_;
}
else
{
lean_object* v_reuseFailAlloc_3504_; 
v_reuseFailAlloc_3504_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3504_, 0, v___x_3476_);
lean_ctor_set(v_reuseFailAlloc_3504_, 1, v___x_3500_);
v___x_3502_ = v_reuseFailAlloc_3504_;
goto v_reusejp_3501_;
}
v_reusejp_3501_:
{
v_a_3441_ = v___x_3502_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg___boxed(lean_object* v___x_3512_, lean_object* v___x_3513_, lean_object* v___x_3514_, lean_object* v_a_3515_){
_start:
{
lean_object* v_res_3516_; 
v_res_3516_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg(v___x_3512_, v___x_3513_, v___x_3514_, v_a_3515_);
lean_dec_ref(v___x_3514_);
lean_dec_ref(v___x_3513_);
lean_dec_ref(v___x_3512_);
return v_res_3516_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0(void){
_start:
{
lean_object* v___x_3517_; lean_object* v___x_3518_; lean_object* v___x_3519_; 
v___x_3517_ = lean_box(0);
v___x_3518_ = lean_unsigned_to_nat(16u);
v___x_3519_ = lean_mk_array(v___x_3518_, v___x_3517_);
return v___x_3519_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1(void){
_start:
{
lean_object* v___x_3520_; lean_object* v___x_3521_; lean_object* v_seen_3522_; 
v___x_3520_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__0);
v___x_3521_ = lean_unsigned_to_nat(0u);
v_seen_3522_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_seen_3522_, 0, v___x_3521_);
lean_ctor_set(v_seen_3522_, 1, v___x_3520_);
return v_seen_3522_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39(lean_object* v___x_3523_, lean_object* v___x_3524_, lean_object* v___x_3525_, lean_object* v___x_3526_, size_t v_sz_3527_, size_t v_i_3528_, lean_object* v_bs_3529_){
_start:
{
uint8_t v___x_3530_; 
v___x_3530_ = lean_usize_dec_lt(v_i_3528_, v_sz_3527_);
if (v___x_3530_ == 0)
{
return v_bs_3529_;
}
else
{
lean_object* v_v_3531_; lean_object* v_fst_3532_; lean_object* v___x_3534_; uint8_t v_isShared_3535_; uint8_t v_isSharedCheck_3582_; 
v_v_3531_ = lean_array_uget(v_bs_3529_, v_i_3528_);
v_fst_3532_ = lean_ctor_get(v_v_3531_, 0);
v_isSharedCheck_3582_ = !lean_is_exclusive(v_v_3531_);
if (v_isSharedCheck_3582_ == 0)
{
lean_object* v_unused_3583_; 
v_unused_3583_ = lean_ctor_get(v_v_3531_, 1);
lean_dec(v_unused_3583_);
v___x_3534_ = v_v_3531_;
v_isShared_3535_ = v_isSharedCheck_3582_;
goto v_resetjp_3533_;
}
else
{
lean_inc(v_fst_3532_);
lean_dec(v_v_3531_);
v___x_3534_ = lean_box(0);
v_isShared_3535_ = v_isSharedCheck_3582_;
goto v_resetjp_3533_;
}
v_resetjp_3533_:
{
lean_object* v___x_3536_; lean_object* v_verified_3537_; uint8_t v_foreign_3538_; lean_object* v___x_3539_; lean_object* v___x_3540_; lean_object* v_pending_3541_; lean_object* v_seen_3542_; lean_object* v___x_3543_; lean_object* v___x_3545_; 
v___x_3536_ = lean_unsigned_to_nat(0u);
v_verified_3537_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v_foreign_3538_ = lean_nat_dec_eq(v___x_3523_, v___x_3536_);
v___x_3539_ = lean_unsigned_to_nat(1u);
v___x_3540_ = lean_mk_empty_array_with_capacity(v___x_3539_);
lean_inc(v_fst_3532_);
v_pending_3541_ = lean_array_push(v___x_3540_, v_fst_3532_);
v_seen_3542_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1);
v___x_3543_ = lean_box(v_foreign_3538_);
if (v_isShared_3535_ == 0)
{
lean_ctor_set(v___x_3534_, 1, v___x_3543_);
lean_ctor_set(v___x_3534_, 0, v_verified_3537_);
v___x_3545_ = v___x_3534_;
goto v_reusejp_3544_;
}
else
{
lean_object* v_reuseFailAlloc_3581_; 
v_reuseFailAlloc_3581_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3581_, 0, v_verified_3537_);
lean_ctor_set(v_reuseFailAlloc_3581_, 1, v___x_3543_);
v___x_3545_ = v_reuseFailAlloc_3581_;
goto v_reusejp_3544_;
}
v_reusejp_3544_:
{
lean_object* v___x_3546_; lean_object* v___x_3547_; lean_object* v___x_3548_; lean_object* v_snd_3549_; lean_object* v___x_3551_; uint8_t v_isShared_3552_; uint8_t v_isSharedCheck_3579_; 
v___x_3546_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3546_, 0, v_seen_3542_);
lean_ctor_set(v___x_3546_, 1, v___x_3545_);
v___x_3547_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3547_, 0, v_pending_3541_);
lean_ctor_set(v___x_3547_, 1, v___x_3546_);
v___x_3548_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg(v___x_3524_, v___x_3525_, v___x_3526_, v___x_3547_);
v_snd_3549_ = lean_ctor_get(v___x_3548_, 1);
v_isSharedCheck_3579_ = !lean_is_exclusive(v___x_3548_);
if (v_isSharedCheck_3579_ == 0)
{
lean_object* v_unused_3580_; 
v_unused_3580_ = lean_ctor_get(v___x_3548_, 0);
lean_dec(v_unused_3580_);
v___x_3551_ = v___x_3548_;
v_isShared_3552_ = v_isSharedCheck_3579_;
goto v_resetjp_3550_;
}
else
{
lean_inc(v_snd_3549_);
lean_dec(v___x_3548_);
v___x_3551_ = lean_box(0);
v_isShared_3552_ = v_isSharedCheck_3579_;
goto v_resetjp_3550_;
}
v_resetjp_3550_:
{
lean_object* v_snd_3553_; lean_object* v_fst_3554_; lean_object* v___x_3556_; uint8_t v_isShared_3557_; uint8_t v_isSharedCheck_3578_; 
v_snd_3553_ = lean_ctor_get(v_snd_3549_, 1);
v_fst_3554_ = lean_ctor_get(v_snd_3549_, 0);
v_isSharedCheck_3578_ = !lean_is_exclusive(v_snd_3549_);
if (v_isSharedCheck_3578_ == 0)
{
v___x_3556_ = v_snd_3549_;
v_isShared_3557_ = v_isSharedCheck_3578_;
goto v_resetjp_3555_;
}
else
{
lean_inc(v_snd_3553_);
lean_inc(v_fst_3554_);
lean_dec(v_snd_3549_);
v___x_3556_ = lean_box(0);
v_isShared_3557_ = v_isSharedCheck_3578_;
goto v_resetjp_3555_;
}
v_resetjp_3555_:
{
lean_object* v_fst_3558_; lean_object* v_snd_3559_; lean_object* v___x_3561_; uint8_t v_isShared_3562_; uint8_t v_isSharedCheck_3577_; 
v_fst_3558_ = lean_ctor_get(v_snd_3553_, 0);
v_snd_3559_ = lean_ctor_get(v_snd_3553_, 1);
v_isSharedCheck_3577_ = !lean_is_exclusive(v_snd_3553_);
if (v_isSharedCheck_3577_ == 0)
{
v___x_3561_ = v_snd_3553_;
v_isShared_3562_ = v_isSharedCheck_3577_;
goto v_resetjp_3560_;
}
else
{
lean_inc(v_snd_3559_);
lean_inc(v_fst_3558_);
lean_dec(v_snd_3553_);
v___x_3561_ = lean_box(0);
v_isShared_3562_ = v_isSharedCheck_3577_;
goto v_resetjp_3560_;
}
v_resetjp_3560_:
{
lean_object* v_bs_x27_3563_; lean_object* v___x_3565_; 
v_bs_x27_3563_ = lean_array_uset(v_bs_3529_, v_i_3528_, v___x_3536_);
if (v_isShared_3562_ == 0)
{
lean_ctor_set(v___x_3561_, 1, v_fst_3554_);
lean_ctor_set(v___x_3561_, 0, v_snd_3559_);
v___x_3565_ = v___x_3561_;
goto v_reusejp_3564_;
}
else
{
lean_object* v_reuseFailAlloc_3576_; 
v_reuseFailAlloc_3576_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3576_, 0, v_snd_3559_);
lean_ctor_set(v_reuseFailAlloc_3576_, 1, v_fst_3554_);
v___x_3565_ = v_reuseFailAlloc_3576_;
goto v_reusejp_3564_;
}
v_reusejp_3564_:
{
lean_object* v___x_3567_; 
if (v_isShared_3557_ == 0)
{
lean_ctor_set(v___x_3556_, 1, v___x_3565_);
lean_ctor_set(v___x_3556_, 0, v_fst_3558_);
v___x_3567_ = v___x_3556_;
goto v_reusejp_3566_;
}
else
{
lean_object* v_reuseFailAlloc_3575_; 
v_reuseFailAlloc_3575_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3575_, 0, v_fst_3558_);
lean_ctor_set(v_reuseFailAlloc_3575_, 1, v___x_3565_);
v___x_3567_ = v_reuseFailAlloc_3575_;
goto v_reusejp_3566_;
}
v_reusejp_3566_:
{
lean_object* v___x_3569_; 
if (v_isShared_3552_ == 0)
{
lean_ctor_set(v___x_3551_, 1, v___x_3567_);
lean_ctor_set(v___x_3551_, 0, v_fst_3532_);
v___x_3569_ = v___x_3551_;
goto v_reusejp_3568_;
}
else
{
lean_object* v_reuseFailAlloc_3574_; 
v_reuseFailAlloc_3574_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3574_, 0, v_fst_3532_);
lean_ctor_set(v_reuseFailAlloc_3574_, 1, v___x_3567_);
v___x_3569_ = v_reuseFailAlloc_3574_;
goto v_reusejp_3568_;
}
v_reusejp_3568_:
{
size_t v___x_3570_; size_t v___x_3571_; lean_object* v___x_3572_; 
v___x_3570_ = ((size_t)1ULL);
v___x_3571_ = lean_usize_add(v_i_3528_, v___x_3570_);
v___x_3572_ = lean_array_uset(v_bs_x27_3563_, v_i_3528_, v___x_3569_);
v_i_3528_ = v___x_3571_;
v_bs_3529_ = v___x_3572_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___boxed(lean_object* v___x_3584_, lean_object* v___x_3585_, lean_object* v___x_3586_, lean_object* v___x_3587_, lean_object* v_sz_3588_, lean_object* v_i_3589_, lean_object* v_bs_3590_){
_start:
{
size_t v_sz_boxed_3591_; size_t v_i_boxed_3592_; lean_object* v_res_3593_; 
v_sz_boxed_3591_ = lean_unbox_usize(v_sz_3588_);
lean_dec(v_sz_3588_);
v_i_boxed_3592_ = lean_unbox_usize(v_i_3589_);
lean_dec(v_i_3589_);
v_res_3593_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39(v___x_3584_, v___x_3585_, v___x_3586_, v___x_3587_, v_sz_boxed_3591_, v_i_boxed_3592_, v_bs_3590_);
lean_dec_ref(v___x_3587_);
lean_dec_ref(v___x_3586_);
lean_dec_ref(v___x_3585_);
lean_dec(v___x_3584_);
return v_res_3593_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23(lean_object* v_x_3599_, lean_object* v_as_3600_, size_t v_sz_3601_, size_t v_i_3602_, lean_object* v_b_3603_){
_start:
{
lean_object* v_a_3605_; uint8_t v___x_3609_; 
v___x_3609_ = lean_usize_dec_lt(v_i_3602_, v_sz_3601_);
if (v___x_3609_ == 0)
{
lean_dec_ref(v_x_3599_);
lean_inc_ref(v_b_3603_);
return v_b_3603_;
}
else
{
lean_object* v___x_3610_; lean_object* v___x_3611_; lean_object* v_a_3612_; lean_object* v___x_3613_; lean_object* v___x_3614_; 
v___x_3610_ = lean_box(0);
v___x_3611_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__0));
v_a_3612_ = lean_array_uget_borrowed(v_as_3600_, v_i_3602_);
v___x_3613_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__1));
lean_inc(v_a_3612_);
v___x_3614_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_a_3612_, v___x_3613_);
if (lean_obj_tag(v___x_3614_) == 1)
{
lean_object* v_a_3615_; lean_object* v___x_3617_; uint8_t v_isShared_3618_; uint8_t v_isSharedCheck_3650_; 
v_a_3615_ = lean_ctor_get(v___x_3614_, 0);
v_isSharedCheck_3650_ = !lean_is_exclusive(v___x_3614_);
if (v_isSharedCheck_3650_ == 0)
{
v___x_3617_ = v___x_3614_;
v_isShared_3618_ = v_isSharedCheck_3650_;
goto v_resetjp_3616_;
}
else
{
lean_inc(v_a_3615_);
lean_dec(v___x_3614_);
v___x_3617_ = lean_box(0);
v_isShared_3618_ = v_isSharedCheck_3650_;
goto v_resetjp_3616_;
}
v_resetjp_3616_:
{
lean_object* v___x_3619_; lean_object* v___x_3620_; 
v___x_3619_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__2));
lean_inc(v_a_3612_);
v___x_3620_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_a_3612_, v___x_3619_);
if (lean_obj_tag(v___x_3620_) == 1)
{
lean_object* v_a_3621_; lean_object* v___x_3623_; uint8_t v_isShared_3624_; uint8_t v_isSharedCheck_3649_; 
v_a_3621_ = lean_ctor_get(v___x_3620_, 0);
v_isSharedCheck_3649_ = !lean_is_exclusive(v___x_3620_);
if (v_isSharedCheck_3649_ == 0)
{
v___x_3623_ = v___x_3620_;
v_isShared_3624_ = v_isSharedCheck_3649_;
goto v_resetjp_3622_;
}
else
{
lean_inc(v_a_3621_);
lean_dec(v___x_3620_);
v___x_3623_ = lean_box(0);
v_isShared_3624_ = v_isSharedCheck_3649_;
goto v_resetjp_3622_;
}
v_resetjp_3622_:
{
lean_object* v_label_3625_; lean_object* v_spec_3626_; lean_object* v_extern_3627_; lean_object* v___x_3628_; lean_object* v___x_3629_; uint8_t v___x_3630_; 
v_label_3625_ = lean_ctor_get(v_x_3599_, 0);
v_spec_3626_ = lean_ctor_get(v_x_3599_, 1);
v_extern_3627_ = lean_ctor_get(v_x_3599_, 2);
v___x_3628_ = l_String_toName(v_a_3615_);
lean_inc_ref(v_spec_3626_);
v___x_3629_ = l_String_toName(v_spec_3626_);
v___x_3630_ = lean_name_eq(v___x_3628_, v___x_3629_);
lean_dec(v___x_3629_);
lean_dec(v___x_3628_);
if (v___x_3630_ == 0)
{
lean_del_object(v___x_3623_);
lean_dec(v_a_3621_);
lean_del_object(v___x_3617_);
v_a_3605_ = v___x_3611_;
goto v___jp_3604_;
}
else
{
lean_object* v___x_3632_; uint8_t v_isShared_3633_; uint8_t v_isSharedCheck_3644_; 
lean_inc_ref(v_extern_3627_);
lean_inc_ref(v_spec_3626_);
lean_inc_ref(v_label_3625_);
v_isSharedCheck_3644_ = !lean_is_exclusive(v_x_3599_);
if (v_isSharedCheck_3644_ == 0)
{
lean_object* v_unused_3645_; lean_object* v_unused_3646_; lean_object* v_unused_3647_; lean_object* v_unused_3648_; 
v_unused_3645_ = lean_ctor_get(v_x_3599_, 3);
lean_dec(v_unused_3645_);
v_unused_3646_ = lean_ctor_get(v_x_3599_, 2);
lean_dec(v_unused_3646_);
v_unused_3647_ = lean_ctor_get(v_x_3599_, 1);
lean_dec(v_unused_3647_);
v_unused_3648_ = lean_ctor_get(v_x_3599_, 0);
lean_dec(v_unused_3648_);
v___x_3632_ = v_x_3599_;
v_isShared_3633_ = v_isSharedCheck_3644_;
goto v_resetjp_3631_;
}
else
{
lean_dec(v_x_3599_);
v___x_3632_ = lean_box(0);
v_isShared_3633_ = v_isSharedCheck_3644_;
goto v_resetjp_3631_;
}
v_resetjp_3631_:
{
lean_object* v___x_3635_; 
if (v_isShared_3633_ == 0)
{
lean_ctor_set(v___x_3632_, 3, v_a_3621_);
v___x_3635_ = v___x_3632_;
goto v_reusejp_3634_;
}
else
{
lean_object* v_reuseFailAlloc_3643_; 
v_reuseFailAlloc_3643_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_3643_, 0, v_label_3625_);
lean_ctor_set(v_reuseFailAlloc_3643_, 1, v_spec_3626_);
lean_ctor_set(v_reuseFailAlloc_3643_, 2, v_extern_3627_);
lean_ctor_set(v_reuseFailAlloc_3643_, 3, v_a_3621_);
v___x_3635_ = v_reuseFailAlloc_3643_;
goto v_reusejp_3634_;
}
v_reusejp_3634_:
{
lean_object* v___x_3637_; 
if (v_isShared_3624_ == 0)
{
lean_ctor_set(v___x_3623_, 0, v___x_3635_);
v___x_3637_ = v___x_3623_;
goto v_reusejp_3636_;
}
else
{
lean_object* v_reuseFailAlloc_3642_; 
v_reuseFailAlloc_3642_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3642_, 0, v___x_3635_);
v___x_3637_ = v_reuseFailAlloc_3642_;
goto v_reusejp_3636_;
}
v_reusejp_3636_:
{
lean_object* v___x_3639_; 
if (v_isShared_3618_ == 0)
{
lean_ctor_set(v___x_3617_, 0, v___x_3637_);
v___x_3639_ = v___x_3617_;
goto v_reusejp_3638_;
}
else
{
lean_object* v_reuseFailAlloc_3641_; 
v_reuseFailAlloc_3641_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3641_, 0, v___x_3637_);
v___x_3639_ = v_reuseFailAlloc_3641_;
goto v_reusejp_3638_;
}
v_reusejp_3638_:
{
lean_object* v___x_3640_; 
v___x_3640_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3640_, 0, v___x_3639_);
lean_ctor_set(v___x_3640_, 1, v___x_3610_);
return v___x_3640_;
}
}
}
}
}
}
}
else
{
lean_dec_ref(v___x_3620_);
lean_del_object(v___x_3617_);
lean_dec(v_a_3615_);
v_a_3605_ = v___x_3611_;
goto v___jp_3604_;
}
}
}
else
{
lean_dec_ref(v___x_3614_);
v_a_3605_ = v___x_3611_;
goto v___jp_3604_;
}
}
v___jp_3604_:
{
size_t v___x_3606_; size_t v___x_3607_; 
v___x_3606_ = ((size_t)1ULL);
v___x_3607_ = lean_usize_add(v_i_3602_, v___x_3606_);
v_i_3602_ = v___x_3607_;
v_b_3603_ = v_a_3605_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___boxed(lean_object* v_x_3651_, lean_object* v_as_3652_, lean_object* v_sz_3653_, lean_object* v_i_3654_, lean_object* v_b_3655_){
_start:
{
size_t v_sz_boxed_3656_; size_t v_i_boxed_3657_; lean_object* v_res_3658_; 
v_sz_boxed_3656_ = lean_unbox_usize(v_sz_3653_);
lean_dec(v_sz_3653_);
v_i_boxed_3657_ = lean_unbox_usize(v_i_3654_);
lean_dec(v_i_3654_);
v_res_3658_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23(v_x_3651_, v_as_3652_, v_sz_boxed_3656_, v_i_boxed_3657_, v_b_3655_);
lean_dec_ref(v_b_3655_);
lean_dec_ref(v_as_3652_);
return v_res_3658_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28(lean_object* v___y_3659_, lean_object* v_as_3660_, size_t v_i_3661_, size_t v_stop_3662_, lean_object* v_b_3663_){
_start:
{
lean_object* v___y_3665_; uint8_t v___x_3669_; 
v___x_3669_ = lean_usize_dec_eq(v_i_3661_, v_stop_3662_);
if (v___x_3669_ == 0)
{
lean_object* v___x_3670_; lean_object* v___x_3671_; size_t v_sz_3672_; size_t v___x_3673_; lean_object* v___x_3674_; lean_object* v_fst_3675_; 
v___x_3670_ = lean_array_uget_borrowed(v_as_3660_, v_i_3661_);
v___x_3671_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23___closed__0));
v_sz_3672_ = lean_array_size(v___y_3659_);
v___x_3673_ = ((size_t)0ULL);
lean_inc(v___x_3670_);
v___x_3674_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__23(v___x_3670_, v___y_3659_, v_sz_3672_, v___x_3673_, v___x_3671_);
v_fst_3675_ = lean_ctor_get(v___x_3674_, 0);
lean_inc(v_fst_3675_);
lean_dec_ref(v___x_3674_);
if (lean_obj_tag(v_fst_3675_) == 0)
{
v___y_3665_ = v_b_3663_;
goto v___jp_3664_;
}
else
{
lean_object* v_val_3676_; 
v_val_3676_ = lean_ctor_get(v_fst_3675_, 0);
lean_inc(v_val_3676_);
lean_dec_ref_known(v_fst_3675_, 1);
if (lean_obj_tag(v_val_3676_) == 0)
{
v___y_3665_ = v_b_3663_;
goto v___jp_3664_;
}
else
{
lean_object* v_val_3677_; lean_object* v___x_3678_; 
v_val_3677_ = lean_ctor_get(v_val_3676_, 0);
lean_inc(v_val_3677_);
lean_dec_ref_known(v_val_3676_, 1);
v___x_3678_ = lean_array_push(v_b_3663_, v_val_3677_);
v___y_3665_ = v___x_3678_;
goto v___jp_3664_;
}
}
}
else
{
return v_b_3663_;
}
v___jp_3664_:
{
size_t v___x_3666_; size_t v___x_3667_; 
v___x_3666_ = ((size_t)1ULL);
v___x_3667_ = lean_usize_add(v_i_3661_, v___x_3666_);
v_i_3661_ = v___x_3667_;
v_b_3663_ = v___y_3665_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28___boxed(lean_object* v___y_3679_, lean_object* v_as_3680_, lean_object* v_i_3681_, lean_object* v_stop_3682_, lean_object* v_b_3683_){
_start:
{
size_t v_i_boxed_3684_; size_t v_stop_boxed_3685_; lean_object* v_res_3686_; 
v_i_boxed_3684_ = lean_unbox_usize(v_i_3681_);
lean_dec(v_i_3681_);
v_stop_boxed_3685_ = lean_unbox_usize(v_stop_3682_);
lean_dec(v_stop_3682_);
v_res_3686_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28(v___y_3679_, v_as_3680_, v_i_boxed_3684_, v_stop_boxed_3685_, v_b_3683_);
lean_dec_ref(v_as_3680_);
lean_dec_ref(v___y_3679_);
return v_res_3686_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24(lean_object* v___y_3687_, lean_object* v_as_3688_, lean_object* v_start_3689_, lean_object* v_stop_3690_){
_start:
{
lean_object* v___x_3691_; uint8_t v___x_3692_; 
v___x_3691_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__3));
v___x_3692_ = lean_nat_dec_lt(v_start_3689_, v_stop_3690_);
if (v___x_3692_ == 0)
{
return v___x_3691_;
}
else
{
lean_object* v___x_3693_; uint8_t v___x_3694_; 
v___x_3693_ = lean_array_get_size(v_as_3688_);
v___x_3694_ = lean_nat_dec_le(v_stop_3690_, v___x_3693_);
if (v___x_3694_ == 0)
{
uint8_t v___x_3695_; 
v___x_3695_ = lean_nat_dec_lt(v_start_3689_, v___x_3693_);
if (v___x_3695_ == 0)
{
return v___x_3691_;
}
else
{
size_t v___x_3696_; size_t v___x_3697_; lean_object* v___x_3698_; 
v___x_3696_ = lean_usize_of_nat(v_start_3689_);
v___x_3697_ = lean_usize_of_nat(v___x_3693_);
v___x_3698_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28(v___y_3687_, v_as_3688_, v___x_3696_, v___x_3697_, v___x_3691_);
return v___x_3698_;
}
}
else
{
size_t v___x_3699_; size_t v___x_3700_; lean_object* v___x_3701_; 
v___x_3699_ = lean_usize_of_nat(v_start_3689_);
v___x_3700_ = lean_usize_of_nat(v_stop_3690_);
v___x_3701_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24_spec__28(v___y_3687_, v_as_3688_, v___x_3699_, v___x_3700_, v___x_3691_);
return v___x_3701_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24___boxed(lean_object* v___y_3702_, lean_object* v_as_3703_, lean_object* v_start_3704_, lean_object* v_stop_3705_){
_start:
{
lean_object* v_res_3706_; 
v_res_3706_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24(v___y_3702_, v_as_3703_, v_start_3704_, v_stop_3705_);
lean_dec(v_stop_3705_);
lean_dec(v_start_3704_);
lean_dec_ref(v_as_3703_);
lean_dec_ref(v___y_3702_);
return v_res_3706_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26(lean_object* v___x_3707_, lean_object* v_as_3708_, size_t v_i_3709_, size_t v_stop_3710_){
_start:
{
uint8_t v___x_3711_; 
v___x_3711_ = lean_usize_dec_eq(v_i_3709_, v_stop_3710_);
if (v___x_3711_ == 0)
{
lean_object* v___x_3712_; uint8_t v___x_3713_; 
v___x_3712_ = lean_array_uget_borrowed(v_as_3708_, v_i_3709_);
lean_inc(v___x_3712_);
v___x_3713_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions(v___x_3712_, v___x_3707_);
if (v___x_3713_ == 0)
{
size_t v___x_3714_; size_t v___x_3715_; 
v___x_3714_ = ((size_t)1ULL);
v___x_3715_ = lean_usize_add(v_i_3709_, v___x_3714_);
v_i_3709_ = v___x_3715_;
goto _start;
}
else
{
return v___x_3713_;
}
}
else
{
uint8_t v___x_3717_; 
v___x_3717_ = 0;
return v___x_3717_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26___boxed(lean_object* v___x_3718_, lean_object* v_as_3719_, lean_object* v_i_3720_, lean_object* v_stop_3721_){
_start:
{
size_t v_i_boxed_3722_; size_t v_stop_boxed_3723_; uint8_t v_res_3724_; lean_object* v_r_3725_; 
v_i_boxed_3722_ = lean_unbox_usize(v_i_3720_);
lean_dec(v_i_3720_);
v_stop_boxed_3723_ = lean_unbox_usize(v_stop_3721_);
lean_dec(v_stop_3721_);
v_res_3724_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26(v___x_3718_, v_as_3719_, v_i_boxed_3722_, v_stop_boxed_3723_);
lean_dec_ref(v_as_3719_);
lean_dec_ref(v___x_3718_);
v_r_3725_ = lean_box(v_res_3724_);
return v_r_3725_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61___redArg(lean_object* v_x_3726_, lean_object* v_x_3727_){
_start:
{
if (lean_obj_tag(v_x_3727_) == 0)
{
return v_x_3726_;
}
else
{
lean_object* v_key_3728_; lean_object* v_value_3729_; lean_object* v_tail_3730_; lean_object* v___x_3732_; uint8_t v_isShared_3733_; uint8_t v_isSharedCheck_3757_; 
v_key_3728_ = lean_ctor_get(v_x_3727_, 0);
v_value_3729_ = lean_ctor_get(v_x_3727_, 1);
v_tail_3730_ = lean_ctor_get(v_x_3727_, 2);
v_isSharedCheck_3757_ = !lean_is_exclusive(v_x_3727_);
if (v_isSharedCheck_3757_ == 0)
{
v___x_3732_ = v_x_3727_;
v_isShared_3733_ = v_isSharedCheck_3757_;
goto v_resetjp_3731_;
}
else
{
lean_inc(v_tail_3730_);
lean_inc(v_value_3729_);
lean_inc(v_key_3728_);
lean_dec(v_x_3727_);
v___x_3732_ = lean_box(0);
v_isShared_3733_ = v_isSharedCheck_3757_;
goto v_resetjp_3731_;
}
v_resetjp_3731_:
{
lean_object* v_fst_3734_; lean_object* v_snd_3735_; lean_object* v___x_3736_; uint64_t v___x_3737_; uint64_t v___x_3738_; uint64_t v___x_3739_; uint64_t v___x_3740_; uint64_t v___x_3741_; uint64_t v_fold_3742_; uint64_t v___x_3743_; uint64_t v___x_3744_; uint64_t v___x_3745_; size_t v___x_3746_; size_t v___x_3747_; size_t v___x_3748_; size_t v___x_3749_; size_t v___x_3750_; lean_object* v___x_3751_; lean_object* v___x_3753_; 
v_fst_3734_ = lean_ctor_get(v_key_3728_, 0);
v_snd_3735_ = lean_ctor_get(v_key_3728_, 1);
v___x_3736_ = lean_array_get_size(v_x_3726_);
v___x_3737_ = lean_string_hash(v_fst_3734_);
v___x_3738_ = lean_string_hash(v_snd_3735_);
v___x_3739_ = lean_uint64_mix_hash(v___x_3737_, v___x_3738_);
v___x_3740_ = 32ULL;
v___x_3741_ = lean_uint64_shift_right(v___x_3739_, v___x_3740_);
v_fold_3742_ = lean_uint64_xor(v___x_3739_, v___x_3741_);
v___x_3743_ = 16ULL;
v___x_3744_ = lean_uint64_shift_right(v_fold_3742_, v___x_3743_);
v___x_3745_ = lean_uint64_xor(v_fold_3742_, v___x_3744_);
v___x_3746_ = lean_uint64_to_usize(v___x_3745_);
v___x_3747_ = lean_usize_of_nat(v___x_3736_);
v___x_3748_ = ((size_t)1ULL);
v___x_3749_ = lean_usize_sub(v___x_3747_, v___x_3748_);
v___x_3750_ = lean_usize_land(v___x_3746_, v___x_3749_);
v___x_3751_ = lean_array_uget_borrowed(v_x_3726_, v___x_3750_);
lean_inc(v___x_3751_);
if (v_isShared_3733_ == 0)
{
lean_ctor_set(v___x_3732_, 2, v___x_3751_);
v___x_3753_ = v___x_3732_;
goto v_reusejp_3752_;
}
else
{
lean_object* v_reuseFailAlloc_3756_; 
v_reuseFailAlloc_3756_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_3756_, 0, v_key_3728_);
lean_ctor_set(v_reuseFailAlloc_3756_, 1, v_value_3729_);
lean_ctor_set(v_reuseFailAlloc_3756_, 2, v___x_3751_);
v___x_3753_ = v_reuseFailAlloc_3756_;
goto v_reusejp_3752_;
}
v_reusejp_3752_:
{
lean_object* v___x_3754_; 
v___x_3754_ = lean_array_uset(v_x_3726_, v___x_3750_, v___x_3753_);
v_x_3726_ = v___x_3754_;
v_x_3727_ = v_tail_3730_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32___redArg(lean_object* v_i_3758_, lean_object* v_source_3759_, lean_object* v_target_3760_){
_start:
{
lean_object* v___x_3761_; uint8_t v___x_3762_; 
v___x_3761_ = lean_array_get_size(v_source_3759_);
v___x_3762_ = lean_nat_dec_lt(v_i_3758_, v___x_3761_);
if (v___x_3762_ == 0)
{
lean_dec_ref(v_source_3759_);
lean_dec(v_i_3758_);
return v_target_3760_;
}
else
{
lean_object* v_es_3763_; lean_object* v___x_3764_; lean_object* v_source_3765_; lean_object* v_target_3766_; lean_object* v___x_3767_; lean_object* v___x_3768_; 
v_es_3763_ = lean_array_fget(v_source_3759_, v_i_3758_);
v___x_3764_ = lean_box(0);
v_source_3765_ = lean_array_fset(v_source_3759_, v_i_3758_, v___x_3764_);
v_target_3766_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61___redArg(v_target_3760_, v_es_3763_);
v___x_3767_ = lean_unsigned_to_nat(1u);
v___x_3768_ = lean_nat_add(v_i_3758_, v___x_3767_);
lean_dec(v_i_3758_);
v_i_3758_ = v___x_3768_;
v_source_3759_ = v_source_3765_;
v_target_3760_ = v_target_3766_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31___redArg(lean_object* v_data_3770_){
_start:
{
lean_object* v___x_3771_; lean_object* v___x_3772_; lean_object* v_nbuckets_3773_; lean_object* v___x_3774_; lean_object* v___x_3775_; lean_object* v___x_3776_; lean_object* v___x_3777_; lean_object* v___x_3778_; 
v___x_3771_ = lean_array_get_size(v_data_3770_);
v___x_3772_ = lean_unsigned_to_nat(2u);
v_nbuckets_3773_ = lean_nat_mul(v___x_3771_, v___x_3772_);
v___x_3774_ = lean_unsigned_to_nat(0u);
v___x_3775_ = lean_box(0);
v___x_3776_ = lean_mk_array(v_nbuckets_3773_, v___x_3775_);
v___x_3777_ = lean_array_propagate_mark(v_data_3770_, v___x_3776_);
v___x_3778_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32___redArg(v___x_3774_, v_data_3770_, v___x_3777_);
return v___x_3778_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32___redArg(lean_object* v_a_3779_, lean_object* v_b_3780_, lean_object* v_x_3781_){
_start:
{
if (lean_obj_tag(v_x_3781_) == 0)
{
lean_dec(v_b_3780_);
lean_dec_ref(v_a_3779_);
return v_x_3781_;
}
else
{
lean_object* v_key_3782_; lean_object* v_value_3783_; lean_object* v_tail_3784_; lean_object* v___x_3786_; uint8_t v_isShared_3787_; uint8_t v_isSharedCheck_3800_; 
v_key_3782_ = lean_ctor_get(v_x_3781_, 0);
v_value_3783_ = lean_ctor_get(v_x_3781_, 1);
v_tail_3784_ = lean_ctor_get(v_x_3781_, 2);
v_isSharedCheck_3800_ = !lean_is_exclusive(v_x_3781_);
if (v_isSharedCheck_3800_ == 0)
{
v___x_3786_ = v_x_3781_;
v_isShared_3787_ = v_isSharedCheck_3800_;
goto v_resetjp_3785_;
}
else
{
lean_inc(v_tail_3784_);
lean_inc(v_value_3783_);
lean_inc(v_key_3782_);
lean_dec(v_x_3781_);
v___x_3786_ = lean_box(0);
v_isShared_3787_ = v_isSharedCheck_3800_;
goto v_resetjp_3785_;
}
v_resetjp_3785_:
{
lean_object* v_fst_3793_; lean_object* v_snd_3794_; lean_object* v_fst_3795_; lean_object* v_snd_3796_; uint8_t v___x_3797_; 
v_fst_3793_ = lean_ctor_get(v_key_3782_, 0);
v_snd_3794_ = lean_ctor_get(v_key_3782_, 1);
v_fst_3795_ = lean_ctor_get(v_a_3779_, 0);
v_snd_3796_ = lean_ctor_get(v_a_3779_, 1);
v___x_3797_ = lean_string_dec_eq(v_fst_3793_, v_fst_3795_);
if (v___x_3797_ == 0)
{
goto v___jp_3788_;
}
else
{
uint8_t v___x_3798_; 
v___x_3798_ = lean_string_dec_eq(v_snd_3794_, v_snd_3796_);
if (v___x_3798_ == 0)
{
goto v___jp_3788_;
}
else
{
lean_object* v___x_3799_; 
lean_del_object(v___x_3786_);
lean_dec(v_value_3783_);
lean_dec(v_key_3782_);
v___x_3799_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_3799_, 0, v_a_3779_);
lean_ctor_set(v___x_3799_, 1, v_b_3780_);
lean_ctor_set(v___x_3799_, 2, v_tail_3784_);
return v___x_3799_;
}
}
v___jp_3788_:
{
lean_object* v___x_3789_; lean_object* v___x_3791_; 
v___x_3789_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32___redArg(v_a_3779_, v_b_3780_, v_tail_3784_);
if (v_isShared_3787_ == 0)
{
lean_ctor_set(v___x_3786_, 2, v___x_3789_);
v___x_3791_ = v___x_3786_;
goto v_reusejp_3790_;
}
else
{
lean_object* v_reuseFailAlloc_3792_; 
v_reuseFailAlloc_3792_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_3792_, 0, v_key_3782_);
lean_ctor_set(v_reuseFailAlloc_3792_, 1, v_value_3783_);
lean_ctor_set(v_reuseFailAlloc_3792_, 2, v___x_3789_);
v___x_3791_ = v_reuseFailAlloc_3792_;
goto v_reusejp_3790_;
}
v_reusejp_3790_:
{
return v___x_3791_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg(lean_object* v_a_3801_, lean_object* v_x_3802_){
_start:
{
if (lean_obj_tag(v_x_3802_) == 0)
{
uint8_t v___x_3803_; 
v___x_3803_ = 0;
return v___x_3803_;
}
else
{
lean_object* v_key_3804_; lean_object* v_tail_3805_; lean_object* v_fst_3806_; lean_object* v_snd_3807_; lean_object* v_fst_3808_; lean_object* v_snd_3809_; uint8_t v___x_3810_; 
v_key_3804_ = lean_ctor_get(v_x_3802_, 0);
v_tail_3805_ = lean_ctor_get(v_x_3802_, 2);
v_fst_3806_ = lean_ctor_get(v_key_3804_, 0);
v_snd_3807_ = lean_ctor_get(v_key_3804_, 1);
v_fst_3808_ = lean_ctor_get(v_a_3801_, 0);
v_snd_3809_ = lean_ctor_get(v_a_3801_, 1);
v___x_3810_ = lean_string_dec_eq(v_fst_3806_, v_fst_3808_);
if (v___x_3810_ == 0)
{
v_x_3802_ = v_tail_3805_;
goto _start;
}
else
{
uint8_t v___x_3812_; 
v___x_3812_ = lean_string_dec_eq(v_snd_3807_, v_snd_3809_);
if (v___x_3812_ == 0)
{
v_x_3802_ = v_tail_3805_;
goto _start;
}
else
{
return v___x_3812_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg___boxed(lean_object* v_a_3814_, lean_object* v_x_3815_){
_start:
{
uint8_t v_res_3816_; lean_object* v_r_3817_; 
v_res_3816_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg(v_a_3814_, v_x_3815_);
lean_dec(v_x_3815_);
lean_dec_ref(v_a_3814_);
v_r_3817_ = lean_box(v_res_3816_);
return v_r_3817_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(lean_object* v_m_3818_, lean_object* v_a_3819_, lean_object* v_b_3820_){
_start:
{
lean_object* v_size_3821_; lean_object* v_buckets_3822_; lean_object* v___x_3824_; uint8_t v_isShared_3825_; uint8_t v_isSharedCheck_3869_; 
v_size_3821_ = lean_ctor_get(v_m_3818_, 0);
v_buckets_3822_ = lean_ctor_get(v_m_3818_, 1);
v_isSharedCheck_3869_ = !lean_is_exclusive(v_m_3818_);
if (v_isSharedCheck_3869_ == 0)
{
v___x_3824_ = v_m_3818_;
v_isShared_3825_ = v_isSharedCheck_3869_;
goto v_resetjp_3823_;
}
else
{
lean_inc(v_buckets_3822_);
lean_inc(v_size_3821_);
lean_dec(v_m_3818_);
v___x_3824_ = lean_box(0);
v_isShared_3825_ = v_isSharedCheck_3869_;
goto v_resetjp_3823_;
}
v_resetjp_3823_:
{
lean_object* v_fst_3826_; lean_object* v_snd_3827_; lean_object* v___x_3828_; uint64_t v___x_3829_; uint64_t v___x_3830_; uint64_t v___x_3831_; uint64_t v___x_3832_; uint64_t v___x_3833_; uint64_t v_fold_3834_; uint64_t v___x_3835_; uint64_t v___x_3836_; uint64_t v___x_3837_; size_t v___x_3838_; size_t v___x_3839_; size_t v___x_3840_; size_t v___x_3841_; size_t v___x_3842_; lean_object* v_bkt_3843_; uint8_t v___x_3844_; 
v_fst_3826_ = lean_ctor_get(v_a_3819_, 0);
v_snd_3827_ = lean_ctor_get(v_a_3819_, 1);
v___x_3828_ = lean_array_get_size(v_buckets_3822_);
v___x_3829_ = lean_string_hash(v_fst_3826_);
v___x_3830_ = lean_string_hash(v_snd_3827_);
v___x_3831_ = lean_uint64_mix_hash(v___x_3829_, v___x_3830_);
v___x_3832_ = 32ULL;
v___x_3833_ = lean_uint64_shift_right(v___x_3831_, v___x_3832_);
v_fold_3834_ = lean_uint64_xor(v___x_3831_, v___x_3833_);
v___x_3835_ = 16ULL;
v___x_3836_ = lean_uint64_shift_right(v_fold_3834_, v___x_3835_);
v___x_3837_ = lean_uint64_xor(v_fold_3834_, v___x_3836_);
v___x_3838_ = lean_uint64_to_usize(v___x_3837_);
v___x_3839_ = lean_usize_of_nat(v___x_3828_);
v___x_3840_ = ((size_t)1ULL);
v___x_3841_ = lean_usize_sub(v___x_3839_, v___x_3840_);
v___x_3842_ = lean_usize_land(v___x_3838_, v___x_3841_);
v_bkt_3843_ = lean_array_uget_borrowed(v_buckets_3822_, v___x_3842_);
v___x_3844_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg(v_a_3819_, v_bkt_3843_);
if (v___x_3844_ == 0)
{
lean_object* v___x_3845_; lean_object* v_size_x27_3846_; lean_object* v___x_3847_; lean_object* v_buckets_x27_3848_; lean_object* v___x_3849_; lean_object* v___x_3850_; lean_object* v___x_3851_; lean_object* v___x_3852_; lean_object* v___x_3853_; uint8_t v___x_3854_; 
v___x_3845_ = lean_unsigned_to_nat(1u);
v_size_x27_3846_ = lean_nat_add(v_size_3821_, v___x_3845_);
lean_dec(v_size_3821_);
lean_inc(v_bkt_3843_);
v___x_3847_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_3847_, 0, v_a_3819_);
lean_ctor_set(v___x_3847_, 1, v_b_3820_);
lean_ctor_set(v___x_3847_, 2, v_bkt_3843_);
v_buckets_x27_3848_ = lean_array_uset(v_buckets_3822_, v___x_3842_, v___x_3847_);
v___x_3849_ = lean_unsigned_to_nat(4u);
v___x_3850_ = lean_nat_mul(v_size_x27_3846_, v___x_3849_);
v___x_3851_ = lean_unsigned_to_nat(3u);
v___x_3852_ = lean_nat_div(v___x_3850_, v___x_3851_);
lean_dec(v___x_3850_);
v___x_3853_ = lean_array_get_size(v_buckets_x27_3848_);
v___x_3854_ = lean_nat_dec_le(v___x_3852_, v___x_3853_);
lean_dec(v___x_3852_);
if (v___x_3854_ == 0)
{
lean_object* v_val_3855_; lean_object* v___x_3857_; 
v_val_3855_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31___redArg(v_buckets_x27_3848_);
if (v_isShared_3825_ == 0)
{
lean_ctor_set(v___x_3824_, 1, v_val_3855_);
lean_ctor_set(v___x_3824_, 0, v_size_x27_3846_);
v___x_3857_ = v___x_3824_;
goto v_reusejp_3856_;
}
else
{
lean_object* v_reuseFailAlloc_3858_; 
v_reuseFailAlloc_3858_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3858_, 0, v_size_x27_3846_);
lean_ctor_set(v_reuseFailAlloc_3858_, 1, v_val_3855_);
v___x_3857_ = v_reuseFailAlloc_3858_;
goto v_reusejp_3856_;
}
v_reusejp_3856_:
{
return v___x_3857_;
}
}
else
{
lean_object* v___x_3860_; 
if (v_isShared_3825_ == 0)
{
lean_ctor_set(v___x_3824_, 1, v_buckets_x27_3848_);
lean_ctor_set(v___x_3824_, 0, v_size_x27_3846_);
v___x_3860_ = v___x_3824_;
goto v_reusejp_3859_;
}
else
{
lean_object* v_reuseFailAlloc_3861_; 
v_reuseFailAlloc_3861_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3861_, 0, v_size_x27_3846_);
lean_ctor_set(v_reuseFailAlloc_3861_, 1, v_buckets_x27_3848_);
v___x_3860_ = v_reuseFailAlloc_3861_;
goto v_reusejp_3859_;
}
v_reusejp_3859_:
{
return v___x_3860_;
}
}
}
else
{
lean_object* v___x_3862_; lean_object* v_buckets_x27_3863_; lean_object* v___x_3864_; lean_object* v___x_3865_; lean_object* v___x_3867_; 
lean_inc(v_bkt_3843_);
v___x_3862_ = lean_box(0);
v_buckets_x27_3863_ = lean_array_uset(v_buckets_3822_, v___x_3842_, v___x_3862_);
v___x_3864_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32___redArg(v_a_3819_, v_b_3820_, v_bkt_3843_);
v___x_3865_ = lean_array_uset(v_buckets_x27_3863_, v___x_3842_, v___x_3864_);
if (v_isShared_3825_ == 0)
{
lean_ctor_set(v___x_3824_, 1, v___x_3865_);
v___x_3867_ = v___x_3824_;
goto v_reusejp_3866_;
}
else
{
lean_object* v_reuseFailAlloc_3868_; 
v_reuseFailAlloc_3868_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3868_, 0, v_size_3821_);
lean_ctor_set(v_reuseFailAlloc_3868_, 1, v___x_3865_);
v___x_3867_ = v_reuseFailAlloc_3868_;
goto v_reusejp_3866_;
}
v_reusejp_3866_:
{
return v___x_3867_;
}
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6(void){
_start:
{
uint8_t v___x_3876_; lean_object* v___x_3877_; 
v___x_3876_ = 3;
v___x_3877_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_3876_);
return v___x_3877_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9(void){
_start:
{
uint8_t v___x_3880_; lean_object* v___x_3881_; 
v___x_3880_ = 4;
v___x_3881_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_3880_);
return v___x_3881_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48(lean_object* v___x_3882_, lean_object* v_failedSources_3883_, lean_object* v___x_3884_, lean_object* v_backend_3885_, lean_object* v_ctx_3886_, lean_object* v_scan_3887_, lean_object* v___x_3888_, lean_object* v_as_3889_, size_t v_sz_3890_, size_t v_i_3891_, lean_object* v_b_3892_){
_start:
{
lean_object* v_a_3895_; uint8_t v___x_3902_; 
v___x_3902_ = lean_usize_dec_lt(v_i_3891_, v_sz_3890_);
if (v___x_3902_ == 0)
{
lean_object* v___x_3903_; lean_object* v___x_3904_; 
lean_dec_ref(v_ctx_3886_);
v___x_3903_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3903_, 0, v_b_3892_);
v___x_3904_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3904_, 0, v___x_3903_);
return v___x_3904_;
}
else
{
lean_object* v_a_3905_; lean_object* v_fst_3906_; lean_object* v_snd_3907_; lean_object* v_snd_3908_; lean_object* v_fst_3909_; lean_object* v___x_3911_; uint8_t v_isShared_3912_; uint8_t v_isSharedCheck_4082_; 
v_a_3905_ = lean_array_uget_borrowed(v_as_3889_, v_i_3891_);
v_fst_3906_ = lean_ctor_get(v_a_3905_, 0);
lean_inc(v_fst_3906_);
v_snd_3907_ = lean_ctor_get(v_fst_3906_, 1);
lean_inc(v_snd_3907_);
v_snd_3908_ = lean_ctor_get(v_a_3905_, 1);
v_fst_3909_ = lean_ctor_get(v_fst_3906_, 0);
v_isSharedCheck_4082_ = !lean_is_exclusive(v_fst_3906_);
if (v_isSharedCheck_4082_ == 0)
{
lean_object* v_unused_4083_; 
v_unused_4083_ = lean_ctor_get(v_fst_3906_, 1);
lean_dec(v_unused_4083_);
v___x_3911_ = v_fst_3906_;
v_isShared_3912_ = v_isSharedCheck_4082_;
goto v_resetjp_3910_;
}
else
{
lean_inc(v_fst_3909_);
lean_dec(v_fst_3906_);
v___x_3911_ = lean_box(0);
v_isShared_3912_ = v_isSharedCheck_4082_;
goto v_resetjp_3910_;
}
v_resetjp_3910_:
{
lean_object* v_fst_3913_; lean_object* v___x_3915_; uint8_t v_isShared_3916_; uint8_t v_isSharedCheck_4080_; 
v_fst_3913_ = lean_ctor_get(v_snd_3907_, 0);
v_isSharedCheck_4080_ = !lean_is_exclusive(v_snd_3907_);
if (v_isSharedCheck_4080_ == 0)
{
lean_object* v_unused_4081_; 
v_unused_4081_ = lean_ctor_get(v_snd_3907_, 1);
lean_dec(v_unused_4081_);
v___x_3915_ = v_snd_3907_;
v_isShared_3916_ = v_isSharedCheck_4080_;
goto v_resetjp_3914_;
}
else
{
lean_inc(v_fst_3913_);
lean_dec(v_snd_3907_);
v___x_3915_ = lean_box(0);
v_isShared_3916_ = v_isSharedCheck_4080_;
goto v_resetjp_3914_;
}
v_resetjp_3914_:
{
lean_object* v___x_3917_; lean_object* v___x_3918_; 
v___x_3917_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1));
lean_inc(v_snd_3908_);
v___x_3918_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_snd_3908_, v___x_3917_);
if (lean_obj_tag(v___x_3918_) == 0)
{
lean_object* v_a_3919_; 
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3919_ = lean_ctor_get(v___x_3918_, 0);
lean_inc(v_a_3919_);
lean_dec_ref_known(v___x_3918_, 1);
v_a_3895_ = v_a_3919_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3920_; lean_object* v___x_3921_; lean_object* v___x_3922_; 
v_a_3920_ = lean_ctor_get(v___x_3918_, 0);
lean_inc(v_a_3920_);
lean_dec_ref_known(v___x_3918_, 1);
v___x_3921_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__1));
lean_inc(v_snd_3908_);
v___x_3922_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__0(v_snd_3908_, v___x_3921_);
if (lean_obj_tag(v___x_3922_) == 0)
{
lean_object* v_a_3923_; 
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3923_ = lean_ctor_get(v___x_3922_, 0);
lean_inc(v_a_3923_);
lean_dec_ref_known(v___x_3922_, 1);
v_a_3895_ = v_a_3923_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3924_; lean_object* v___x_3925_; lean_object* v___x_3926_; lean_object* v___x_3927_; 
v_a_3924_ = lean_ctor_get(v___x_3922_, 0);
lean_inc(v_a_3924_);
lean_dec_ref_known(v___x_3922_, 1);
v___x_3925_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__2));
v___x_3926_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc(v_snd_3908_);
v___x_3927_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_snd_3908_, v___x_3925_, v___x_3926_);
if (lean_obj_tag(v___x_3927_) == 0)
{
lean_object* v_a_3928_; 
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3928_ = lean_ctor_get(v___x_3927_, 0);
lean_inc(v_a_3928_);
lean_dec_ref_known(v___x_3927_, 1);
v_a_3895_ = v_a_3928_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3929_; lean_object* v___x_3930_; lean_object* v___x_3931_; lean_object* v___x_3932_; lean_object* v___x_3933_; 
v_a_3929_ = lean_ctor_get(v___x_3927_, 0);
lean_inc(v_a_3929_);
lean_dec_ref_known(v___x_3927_, 1);
v___x_3930_ = lean_unsigned_to_nat(0u);
v___x_3931_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__3));
v___x_3932_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
lean_inc(v_snd_3908_);
v___x_3933_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__1(v_snd_3908_, v___x_3931_, v___x_3932_);
if (lean_obj_tag(v___x_3933_) == 0)
{
lean_object* v_a_3934_; 
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3934_ = lean_ctor_get(v___x_3933_, 0);
lean_inc(v_a_3934_);
lean_dec_ref_known(v___x_3933_, 1);
v_a_3895_ = v_a_3934_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3935_; lean_object* v___x_3936_; lean_object* v___x_3937_; 
v_a_3935_ = lean_ctor_get(v___x_3933_, 0);
lean_inc(v_a_3935_);
lean_dec_ref_known(v___x_3933_, 1);
v___x_3936_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__4));
lean_inc(v_snd_3908_);
v___x_3937_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_snd_3908_, v___x_3936_, v___x_3926_);
if (lean_obj_tag(v___x_3937_) == 0)
{
lean_object* v_a_3938_; 
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3938_ = lean_ctor_get(v___x_3937_, 0);
lean_inc(v_a_3938_);
lean_dec_ref_known(v___x_3937_, 1);
v_a_3895_ = v_a_3938_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3939_; uint8_t v_foreign_3940_; lean_object* v___x_3941_; lean_object* v___x_3942_; 
v_a_3939_ = lean_ctor_get(v___x_3937_, 0);
lean_inc(v_a_3939_);
lean_dec_ref_known(v___x_3937_, 1);
v_foreign_3940_ = lean_nat_dec_eq(v___x_3882_, v___x_3930_);
v___x_3941_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__5));
lean_inc(v_snd_3908_);
v___x_3942_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__2_spec__4_spec__6(v_snd_3908_, v___x_3941_, v___x_3930_);
if (lean_obj_tag(v___x_3942_) == 0)
{
lean_object* v_a_3943_; 
lean_dec(v_a_3939_);
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_del_object(v___x_3911_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_b_3892_);
lean_dec_ref(v_ctx_3886_);
v_a_3943_ = lean_ctor_get(v___x_3942_, 0);
lean_inc(v_a_3943_);
lean_dec_ref_known(v___x_3942_, 1);
v_a_3895_ = v_a_3943_;
goto v___jp_3894_;
}
else
{
lean_object* v_a_3944_; lean_object* v_fst_3945_; lean_object* v_snd_3946_; lean_object* v___x_3948_; uint8_t v_isShared_3949_; uint8_t v_isSharedCheck_4079_; 
v_a_3944_ = lean_ctor_get(v___x_3942_, 0);
lean_inc(v_a_3944_);
lean_dec_ref_known(v___x_3942_, 1);
v_fst_3945_ = lean_ctor_get(v_b_3892_, 0);
v_snd_3946_ = lean_ctor_get(v_b_3892_, 1);
v_isSharedCheck_4079_ = !lean_is_exclusive(v_b_3892_);
if (v_isSharedCheck_4079_ == 0)
{
v___x_3948_ = v_b_3892_;
v_isShared_3949_ = v_isSharedCheck_4079_;
goto v_resetjp_3947_;
}
else
{
lean_inc(v_snd_3946_);
lean_inc(v_fst_3945_);
lean_dec(v_b_3892_);
v___x_3948_ = lean_box(0);
v_isShared_3949_ = v_isSharedCheck_4079_;
goto v_resetjp_3947_;
}
v_resetjp_3947_:
{
lean_object* v___y_3951_; lean_object* v___y_3952_; lean_object* v___y_3953_; lean_object* v___y_3962_; lean_object* v___y_3963_; lean_object* v___y_3964_; lean_object* v___y_3965_; lean_object* v___y_3966_; lean_object* v___y_3967_; lean_object* v___y_3968_; uint8_t v___y_3969_; lean_object* v___x_3975_; lean_object* v___y_3977_; lean_object* v___y_3978_; lean_object* v___x_3999_; uint8_t v___x_4000_; lean_object* v___y_4002_; lean_object* v___y_4013_; lean_object* v___y_4014_; lean_object* v___y_4036_; lean_object* v___y_4043_; lean_object* v___y_4044_; lean_object* v___y_4045_; lean_object* v___y_4056_; lean_object* v___y_4057_; lean_object* v___y_4058_; lean_object* v___y_4069_; lean_object* v___x_4076_; lean_object* v___x_4077_; 
v___x_3975_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
lean_inc(v_a_3944_);
lean_inc(v_a_3939_);
lean_inc(v_a_3935_);
lean_inc(v_a_3929_);
lean_inc(v_a_3920_);
v___x_3999_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_3999_, 0, v_a_3920_);
lean_ctor_set(v___x_3999_, 1, v_a_3929_);
lean_ctor_set(v___x_3999_, 2, v_a_3935_);
lean_ctor_set(v___x_3999_, 3, v_a_3939_);
lean_ctor_set(v___x_3999_, 4, v_a_3944_);
v___x_4000_ = lean_unbox(v_a_3924_);
lean_ctor_set_uint8(v___x_3999_, sizeof(void*)*5, v___x_4000_);
v___x_4076_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2));
lean_inc(v_snd_3908_);
v___x_4077_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__9(v_snd_3908_, v___x_4076_);
if (lean_obj_tag(v___x_4077_) == 0)
{
lean_dec_ref_known(v___x_4077_, 1);
v___y_4069_ = v___x_3932_;
goto v___jp_4068_;
}
else
{
lean_object* v_a_4078_; 
v_a_4078_ = lean_ctor_get(v___x_4077_, 0);
lean_inc(v_a_4078_);
lean_dec_ref_known(v___x_4077_, 1);
v___y_4069_ = v_a_4078_;
goto v___jp_4068_;
}
v___jp_3950_:
{
lean_object* v___x_3954_; lean_object* v___x_3956_; 
v___x_3954_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(v_fst_3945_, v___y_3951_, v___y_3953_);
if (v_isShared_3949_ == 0)
{
lean_ctor_set(v___x_3948_, 1, v___y_3952_);
lean_ctor_set(v___x_3948_, 0, v___x_3954_);
v___x_3956_ = v___x_3948_;
goto v_reusejp_3955_;
}
else
{
lean_object* v_reuseFailAlloc_3960_; 
v_reuseFailAlloc_3960_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3960_, 0, v___x_3954_);
lean_ctor_set(v_reuseFailAlloc_3960_, 1, v___y_3952_);
v___x_3956_ = v_reuseFailAlloc_3960_;
goto v_reusejp_3955_;
}
v_reusejp_3955_:
{
size_t v___x_3957_; size_t v___x_3958_; 
v___x_3957_ = ((size_t)1ULL);
v___x_3958_ = lean_usize_add(v_i_3891_, v___x_3957_);
v_i_3891_ = v___x_3958_;
v_b_3892_ = v___x_3956_;
goto _start;
}
}
v___jp_3961_:
{
lean_object* v___x_3971_; 
lean_inc_ref(v___y_3966_);
if (v_isShared_3916_ == 0)
{
lean_ctor_set(v___x_3915_, 1, v___y_3966_);
lean_ctor_set(v___x_3915_, 0, v_fst_3909_);
v___x_3971_ = v___x_3915_;
goto v_reusejp_3970_;
}
else
{
lean_object* v_reuseFailAlloc_3974_; 
v_reuseFailAlloc_3974_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3974_, 0, v_fst_3909_);
lean_ctor_set(v_reuseFailAlloc_3974_, 1, v___y_3966_);
v___x_3971_ = v_reuseFailAlloc_3974_;
goto v_reusejp_3970_;
}
v_reusejp_3970_:
{
if (v___y_3969_ == 0)
{
lean_dec(v___y_3967_);
lean_dec_ref(v___y_3966_);
lean_dec_ref(v___y_3965_);
lean_dec_ref(v___y_3964_);
lean_dec_ref(v___y_3962_);
v___y_3951_ = v___x_3971_;
v___y_3952_ = v___y_3968_;
v___y_3953_ = v___y_3963_;
goto v___jp_3950_;
}
else
{
uint8_t v___x_3972_; lean_object* v___x_3973_; 
lean_dec_ref(v___y_3963_);
v___x_3972_ = 5;
v___x_3973_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_3973_, 0, v___y_3966_);
lean_ctor_set(v___x_3973_, 1, v___y_3964_);
lean_ctor_set(v___x_3973_, 2, v___y_3962_);
lean_ctor_set(v___x_3973_, 3, v___y_3965_);
lean_ctor_set(v___x_3973_, 4, v___y_3967_);
lean_ctor_set_uint8(v___x_3973_, sizeof(void*)*5, v___x_3972_);
v___y_3951_ = v___x_3971_;
v___y_3952_ = v___y_3968_;
v___y_3953_ = v___x_3973_;
goto v___jp_3950_;
}
}
}
v___jp_3976_:
{
lean_object* v___x_3979_; lean_object* v___x_3980_; lean_object* v_label_3981_; uint8_t v_status_3982_; lean_object* v_detail_3983_; lean_object* v_axioms_3984_; lean_object* v_file_3985_; lean_object* v_line_3986_; lean_object* v___x_3987_; lean_object* v___x_3988_; uint8_t v___x_3989_; 
v___x_3979_ = lean_box(0);
v___x_3980_ = l_String_splitOnAux(v_fst_3913_, v___x_3975_, v___x_3930_, v___x_3930_, v___x_3930_, v___x_3979_);
lean_dec(v_fst_3913_);
v_label_3981_ = lean_ctor_get(v___y_3978_, 0);
lean_inc_ref(v_label_3981_);
v_status_3982_ = lean_ctor_get_uint8(v___y_3978_, sizeof(void*)*5);
v_detail_3983_ = lean_ctor_get(v___y_3978_, 1);
lean_inc_ref(v_detail_3983_);
v_axioms_3984_ = lean_ctor_get(v___y_3978_, 2);
lean_inc_ref(v_axioms_3984_);
v_file_3985_ = lean_ctor_get(v___y_3978_, 3);
lean_inc_ref(v_file_3985_);
v_line_3986_ = lean_ctor_get(v___y_3978_, 4);
lean_inc(v_line_3986_);
v___x_3987_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v_status_3982_);
v___x_3988_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6);
v___x_3989_ = lean_nat_dec_eq(v___x_3987_, v___x_3988_);
lean_dec(v___x_3987_);
if (v___x_3989_ == 0)
{
lean_dec(v___x_3980_);
v___y_3962_ = v_axioms_3984_;
v___y_3963_ = v___y_3978_;
v___y_3964_ = v_detail_3983_;
v___y_3965_ = v_file_3985_;
v___y_3966_ = v_label_3981_;
v___y_3967_ = v_line_3986_;
v___y_3968_ = v___y_3977_;
v___y_3969_ = v_foreign_3940_;
goto v___jp_3961_;
}
else
{
lean_object* v___x_3990_; uint8_t v___x_3991_; 
v___x_3990_ = lean_array_get_size(v_failedSources_3883_);
v___x_3991_ = lean_nat_dec_lt(v___x_3930_, v___x_3990_);
if (v___x_3991_ == 0)
{
lean_dec(v___x_3980_);
v___y_3962_ = v_axioms_3984_;
v___y_3963_ = v___y_3978_;
v___y_3964_ = v_detail_3983_;
v___y_3965_ = v_file_3985_;
v___y_3966_ = v_label_3981_;
v___y_3967_ = v_line_3986_;
v___y_3968_ = v___y_3977_;
v___y_3969_ = v___x_3991_;
goto v___jp_3961_;
}
else
{
if (v___x_3991_ == 0)
{
lean_dec(v___x_3980_);
v___y_3962_ = v_axioms_3984_;
v___y_3963_ = v___y_3978_;
v___y_3964_ = v_detail_3983_;
v___y_3965_ = v_file_3985_;
v___y_3966_ = v_label_3981_;
v___y_3967_ = v_line_3986_;
v___y_3968_ = v___y_3977_;
v___y_3969_ = v___x_3991_;
goto v___jp_3961_;
}
else
{
lean_object* v___x_3992_; lean_object* v___x_3993_; lean_object* v___x_3994_; lean_object* v___x_3995_; size_t v___x_3996_; size_t v___x_3997_; uint8_t v___x_3998_; 
v___x_3992_ = l_List_getLast_x21___redArg(v___x_3926_, v___x_3980_);
lean_dec(v___x_3980_);
v___x_3993_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__7));
v___x_3994_ = lean_string_append(v___x_3992_, v___x_3993_);
v___x_3995_ = lean_string_append(v___x_3994_, v_label_3981_);
v___x_3996_ = ((size_t)0ULL);
v___x_3997_ = lean_usize_of_nat(v___x_3990_);
v___x_3998_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26(v___x_3995_, v_failedSources_3883_, v___x_3996_, v___x_3997_);
lean_dec_ref(v___x_3995_);
v___y_3962_ = v_axioms_3984_;
v___y_3963_ = v___y_3978_;
v___y_3964_ = v_detail_3983_;
v___y_3965_ = v_file_3985_;
v___y_3966_ = v_label_3981_;
v___y_3967_ = v_line_3986_;
v___y_3968_ = v___y_3977_;
v___y_3969_ = v___x_3998_;
goto v___jp_3961_;
}
}
}
}
v___jp_4001_:
{
lean_object* v___x_4003_; lean_object* v___x_4004_; lean_object* v___x_4005_; uint8_t v___x_4006_; 
v___x_4003_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3));
v___x_4004_ = lean_string_utf8_byte_size(v_a_3939_);
v___x_4005_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4);
v___x_4006_ = lean_nat_dec_le(v___x_4005_, v___x_4004_);
if (v___x_4006_ == 0)
{
lean_dec(v_a_3944_);
lean_dec(v_a_3939_);
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
v___y_3977_ = v___y_4002_;
v___y_3978_ = v___x_3999_;
goto v___jp_3976_;
}
else
{
uint8_t v___x_4007_; 
v___x_4007_ = lean_string_memcmp(v_a_3939_, v___x_4003_, v___x_3930_, v___x_3930_, v___x_4005_);
if (v___x_4007_ == 0)
{
lean_dec(v_a_3944_);
lean_dec(v_a_3939_);
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
v___y_3977_ = v___y_4002_;
v___y_3978_ = v___x_3999_;
goto v___jp_3976_;
}
else
{
lean_object* v___x_4008_; lean_object* v___x_4009_; lean_object* v___x_4010_; uint8_t v___x_4011_; 
lean_dec_ref_known(v___x_3999_, 5);
v___x_4008_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5));
v___x_4009_ = lean_string_append(v___x_4008_, v_a_3939_);
lean_dec(v_a_3939_);
v___x_4010_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4010_, 0, v_a_3920_);
lean_ctor_set(v___x_4010_, 1, v_a_3929_);
lean_ctor_set(v___x_4010_, 2, v_a_3935_);
lean_ctor_set(v___x_4010_, 3, v___x_4009_);
lean_ctor_set(v___x_4010_, 4, v_a_3944_);
v___x_4011_ = lean_unbox(v_a_3924_);
lean_dec(v_a_3924_);
lean_ctor_set_uint8(v___x_4010_, sizeof(void*)*5, v___x_4011_);
v___y_3977_ = v___y_4002_;
v___y_3978_ = v___x_4010_;
goto v___jp_3976_;
}
}
}
v___jp_4012_:
{
lean_object* v___x_4015_; lean_object* v___x_4016_; 
v___x_4015_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_3884_, v_fst_3909_);
lean_inc_ref(v___x_3999_);
lean_inc_ref(v_ctx_3886_);
v___x_4016_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine(v_backend_3885_, v_ctx_3886_, v_scan_3887_, v___x_4015_, v___x_3999_, v___y_4014_);
if (lean_obj_tag(v___x_4016_) == 0)
{
lean_object* v_a_4017_; lean_object* v___x_4018_; 
v_a_4017_ = lean_ctor_get(v___x_4016_, 0);
lean_inc(v_a_4017_);
lean_dec_ref_known(v___x_4016_, 1);
v___x_4018_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v_a_4017_);
if (lean_obj_tag(v___x_4018_) == 0)
{
lean_dec_ref_known(v___x_4018_, 1);
v___y_4002_ = v___y_4013_;
goto v___jp_4001_;
}
else
{
lean_object* v_a_4019_; lean_object* v___x_4021_; uint8_t v_isShared_4022_; uint8_t v_isSharedCheck_4026_; 
lean_dec_ref(v___y_4013_);
lean_dec_ref_known(v___x_3999_, 5);
lean_del_object(v___x_3948_);
lean_dec(v_fst_3945_);
lean_dec(v_a_3944_);
lean_dec(v_a_3939_);
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_ctx_3886_);
v_a_4019_ = lean_ctor_get(v___x_4018_, 0);
v_isSharedCheck_4026_ = !lean_is_exclusive(v___x_4018_);
if (v_isSharedCheck_4026_ == 0)
{
v___x_4021_ = v___x_4018_;
v_isShared_4022_ = v_isSharedCheck_4026_;
goto v_resetjp_4020_;
}
else
{
lean_inc(v_a_4019_);
lean_dec(v___x_4018_);
v___x_4021_ = lean_box(0);
v_isShared_4022_ = v_isSharedCheck_4026_;
goto v_resetjp_4020_;
}
v_resetjp_4020_:
{
lean_object* v___x_4024_; 
if (v_isShared_4022_ == 0)
{
v___x_4024_ = v___x_4021_;
goto v_reusejp_4023_;
}
else
{
lean_object* v_reuseFailAlloc_4025_; 
v_reuseFailAlloc_4025_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4025_, 0, v_a_4019_);
v___x_4024_ = v_reuseFailAlloc_4025_;
goto v_reusejp_4023_;
}
v_reusejp_4023_:
{
return v___x_4024_;
}
}
}
}
else
{
lean_object* v_a_4027_; lean_object* v___x_4029_; uint8_t v_isShared_4030_; uint8_t v_isSharedCheck_4034_; 
lean_dec_ref(v___y_4013_);
lean_dec_ref_known(v___x_3999_, 5);
lean_del_object(v___x_3948_);
lean_dec(v_fst_3945_);
lean_dec(v_a_3944_);
lean_dec(v_a_3939_);
lean_dec(v_a_3935_);
lean_dec(v_a_3929_);
lean_dec(v_a_3924_);
lean_dec(v_a_3920_);
lean_del_object(v___x_3915_);
lean_dec(v_fst_3913_);
lean_dec(v_fst_3909_);
lean_dec_ref(v_ctx_3886_);
v_a_4027_ = lean_ctor_get(v___x_4016_, 0);
v_isSharedCheck_4034_ = !lean_is_exclusive(v___x_4016_);
if (v_isSharedCheck_4034_ == 0)
{
v___x_4029_ = v___x_4016_;
v_isShared_4030_ = v_isSharedCheck_4034_;
goto v_resetjp_4028_;
}
else
{
lean_inc(v_a_4027_);
lean_dec(v___x_4016_);
v___x_4029_ = lean_box(0);
v_isShared_4030_ = v_isSharedCheck_4034_;
goto v_resetjp_4028_;
}
v_resetjp_4028_:
{
lean_object* v___x_4032_; 
if (v_isShared_4030_ == 0)
{
v___x_4032_ = v___x_4029_;
goto v_reusejp_4031_;
}
else
{
lean_object* v_reuseFailAlloc_4033_; 
v_reuseFailAlloc_4033_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4033_, 0, v_a_4027_);
v___x_4032_ = v_reuseFailAlloc_4033_;
goto v_reusejp_4031_;
}
v_reusejp_4031_:
{
return v___x_4032_;
}
}
}
}
v___jp_4035_:
{
lean_object* v___x_4037_; uint8_t v___x_4038_; 
v___x_4037_ = lean_string_utf8_byte_size(v_a_3929_);
v___x_4038_ = lean_nat_dec_eq(v___x_4037_, v___x_3930_);
if (v___x_4038_ == 0)
{
lean_object* v___x_4039_; lean_object* v___x_4040_; 
v___x_4039_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__8));
lean_inc(v_snd_3908_);
v___x_4040_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_snd_3908_, v___x_4039_);
if (lean_obj_tag(v___x_4040_) == 0)
{
lean_dec_ref_known(v___x_4040_, 1);
v___y_4013_ = v___y_4036_;
v___y_4014_ = v___x_3930_;
goto v___jp_4012_;
}
else
{
lean_object* v_a_4041_; 
v_a_4041_ = lean_ctor_get(v___x_4040_, 0);
lean_inc(v_a_4041_);
lean_dec_ref_known(v___x_4040_, 1);
v___y_4013_ = v___y_4036_;
v___y_4014_ = v_a_4041_;
goto v___jp_4012_;
}
}
else
{
v___y_4002_ = v___y_4036_;
goto v___jp_4001_;
}
}
v___jp_4042_:
{
lean_object* v___x_4046_; lean_object* v___x_4047_; lean_object* v___x_4048_; uint8_t v___x_4049_; uint8_t v___x_4050_; 
v___x_4046_ = lean_array_get_size(v___y_4045_);
v___x_4047_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24(v___y_4043_, v___y_4045_, v___x_3930_, v___x_4046_);
lean_dec_ref(v___y_4045_);
lean_dec_ref(v___y_4043_);
v___x_4048_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(v_snd_3946_, v___y_4044_, v___x_4047_);
v___x_4049_ = lean_unbox(v_a_3924_);
v___x_4050_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(v___x_4049_);
if (v___x_4050_ == 0)
{
uint8_t v___x_4051_; lean_object* v___x_4052_; lean_object* v___x_4053_; uint8_t v___x_4054_; 
v___x_4051_ = lean_unbox(v_a_3924_);
v___x_4052_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_4051_);
v___x_4053_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9);
v___x_4054_ = lean_nat_dec_eq(v___x_4052_, v___x_4053_);
lean_dec(v___x_4052_);
if (v___x_4054_ == 0)
{
v___y_4002_ = v___x_4048_;
goto v___jp_4001_;
}
else
{
v___y_4036_ = v___x_4048_;
goto v___jp_4035_;
}
}
else
{
v___y_4036_ = v___x_4048_;
goto v___jp_4035_;
}
}
v___jp_4055_:
{
lean_object* v___x_4059_; uint8_t v___x_4060_; 
v___x_4059_ = lean_array_get_size(v___y_4058_);
v___x_4060_ = lean_nat_dec_lt(v___x_3930_, v___x_4059_);
if (v___x_4060_ == 0)
{
lean_dec_ref(v___y_4058_);
v___y_4043_ = v___y_4056_;
v___y_4044_ = v___y_4057_;
v___y_4045_ = v___x_3932_;
goto v___jp_4042_;
}
else
{
uint8_t v___x_4061_; 
v___x_4061_ = lean_nat_dec_le(v___x_4059_, v___x_4059_);
if (v___x_4061_ == 0)
{
if (v___x_4060_ == 0)
{
lean_dec_ref(v___y_4058_);
v___y_4043_ = v___y_4056_;
v___y_4044_ = v___y_4057_;
v___y_4045_ = v___x_3932_;
goto v___jp_4042_;
}
else
{
size_t v___x_4062_; size_t v___x_4063_; lean_object* v___x_4064_; 
v___x_4062_ = ((size_t)0ULL);
v___x_4063_ = lean_usize_of_nat(v___x_4059_);
v___x_4064_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_a_3920_, v___y_4058_, v___x_4062_, v___x_4063_, v___x_3932_);
lean_dec_ref(v___y_4058_);
v___y_4043_ = v___y_4056_;
v___y_4044_ = v___y_4057_;
v___y_4045_ = v___x_4064_;
goto v___jp_4042_;
}
}
else
{
size_t v___x_4065_; size_t v___x_4066_; lean_object* v___x_4067_; 
v___x_4065_ = ((size_t)0ULL);
v___x_4066_ = lean_usize_of_nat(v___x_4059_);
v___x_4067_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_a_3920_, v___y_4058_, v___x_4065_, v___x_4066_, v___x_3932_);
lean_dec_ref(v___y_4058_);
v___y_4043_ = v___y_4056_;
v___y_4044_ = v___y_4057_;
v___y_4045_ = v___x_4067_;
goto v___jp_4042_;
}
}
}
v___jp_4068_:
{
lean_object* v___x_4071_; 
lean_inc(v_a_3920_);
lean_inc(v_fst_3909_);
if (v_isShared_3912_ == 0)
{
lean_ctor_set(v___x_3911_, 1, v_a_3920_);
v___x_4071_ = v___x_3911_;
goto v_reusejp_4070_;
}
else
{
lean_object* v_reuseFailAlloc_4075_; 
v_reuseFailAlloc_4075_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4075_, 0, v_fst_3909_);
lean_ctor_set(v_reuseFailAlloc_4075_, 1, v_a_3920_);
v___x_4071_ = v_reuseFailAlloc_4075_;
goto v_reusejp_4070_;
}
v_reusejp_4070_:
{
lean_object* v___x_4072_; 
v___x_4072_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_3888_, v_fst_3909_);
if (lean_obj_tag(v___x_4072_) == 0)
{
v___y_4056_ = v___y_4069_;
v___y_4057_ = v___x_4071_;
v___y_4058_ = v___x_3932_;
goto v___jp_4055_;
}
else
{
lean_object* v_val_4073_; lean_object* v_csimp_4074_; 
v_val_4073_ = lean_ctor_get(v___x_4072_, 0);
lean_inc(v_val_4073_);
lean_dec_ref_known(v___x_4072_, 1);
v_csimp_4074_ = lean_ctor_get(v_val_4073_, 3);
lean_inc_ref(v_csimp_4074_);
lean_dec(v_val_4073_);
v___y_4056_ = v___y_4069_;
v___y_4057_ = v___x_4071_;
v___y_4058_ = v_csimp_4074_;
goto v___jp_4055_;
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
v___jp_3894_:
{
lean_object* v___x_3896_; lean_object* v___x_3897_; lean_object* v___x_3898_; lean_object* v___x_3899_; lean_object* v___x_3900_; lean_object* v___x_3901_; 
v___x_3896_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0));
v___x_3897_ = lean_string_append(v___x_3896_, v_a_3895_);
lean_dec_ref(v_a_3895_);
v___x_3898_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_3899_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_3897_, v___x_3898_);
v___x_3900_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3900_, 0, v___x_3899_);
v___x_3901_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3901_, 0, v___x_3900_);
return v___x_3901_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___boxed(lean_object* v___x_4084_, lean_object* v_failedSources_4085_, lean_object* v___x_4086_, lean_object* v_backend_4087_, lean_object* v_ctx_4088_, lean_object* v_scan_4089_, lean_object* v___x_4090_, lean_object* v_as_4091_, lean_object* v_sz_4092_, lean_object* v_i_4093_, lean_object* v_b_4094_, lean_object* v___y_4095_){
_start:
{
size_t v_sz_boxed_4096_; size_t v_i_boxed_4097_; lean_object* v_res_4098_; 
v_sz_boxed_4096_ = lean_unbox_usize(v_sz_4092_);
lean_dec(v_sz_4092_);
v_i_boxed_4097_ = lean_unbox_usize(v_i_4093_);
lean_dec(v_i_4093_);
v_res_4098_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48(v___x_4084_, v_failedSources_4085_, v___x_4086_, v_backend_4087_, v_ctx_4088_, v_scan_4089_, v___x_4090_, v_as_4091_, v_sz_boxed_4096_, v_i_boxed_4097_, v_b_4094_);
lean_dec_ref(v_as_4091_);
lean_dec_ref(v___x_4090_);
lean_dec_ref(v_scan_4089_);
lean_dec_ref(v_backend_4087_);
lean_dec_ref(v___x_4086_);
lean_dec_ref(v_failedSources_4085_);
lean_dec(v___x_4084_);
return v_res_4098_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36(lean_object* v___x_4099_, lean_object* v___x_4100_, lean_object* v_failedSources_4101_, lean_object* v___x_4102_, lean_object* v_backend_4103_, lean_object* v_ctx_4104_, lean_object* v_scan_4105_, lean_object* v_as_4106_, size_t v_sz_4107_, size_t v_i_4108_, lean_object* v_b_4109_){
_start:
{
lean_object* v_a_4112_; uint8_t v___x_4119_; 
v___x_4119_ = lean_usize_dec_lt(v_i_4108_, v_sz_4107_);
if (v___x_4119_ == 0)
{
lean_object* v___x_4120_; lean_object* v___x_4121_; 
lean_dec_ref(v_ctx_4104_);
v___x_4120_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4120_, 0, v_b_4109_);
v___x_4121_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4121_, 0, v___x_4120_);
return v___x_4121_;
}
else
{
lean_object* v_a_4122_; lean_object* v_fst_4123_; lean_object* v_snd_4124_; lean_object* v_snd_4125_; lean_object* v_fst_4126_; lean_object* v___x_4128_; uint8_t v_isShared_4129_; uint8_t v_isSharedCheck_4299_; 
v_a_4122_ = lean_array_uget_borrowed(v_as_4106_, v_i_4108_);
v_fst_4123_ = lean_ctor_get(v_a_4122_, 0);
lean_inc(v_fst_4123_);
v_snd_4124_ = lean_ctor_get(v_fst_4123_, 1);
lean_inc(v_snd_4124_);
v_snd_4125_ = lean_ctor_get(v_a_4122_, 1);
v_fst_4126_ = lean_ctor_get(v_fst_4123_, 0);
v_isSharedCheck_4299_ = !lean_is_exclusive(v_fst_4123_);
if (v_isSharedCheck_4299_ == 0)
{
lean_object* v_unused_4300_; 
v_unused_4300_ = lean_ctor_get(v_fst_4123_, 1);
lean_dec(v_unused_4300_);
v___x_4128_ = v_fst_4123_;
v_isShared_4129_ = v_isSharedCheck_4299_;
goto v_resetjp_4127_;
}
else
{
lean_inc(v_fst_4126_);
lean_dec(v_fst_4123_);
v___x_4128_ = lean_box(0);
v_isShared_4129_ = v_isSharedCheck_4299_;
goto v_resetjp_4127_;
}
v_resetjp_4127_:
{
lean_object* v_fst_4130_; lean_object* v___x_4132_; uint8_t v_isShared_4133_; uint8_t v_isSharedCheck_4297_; 
v_fst_4130_ = lean_ctor_get(v_snd_4124_, 0);
v_isSharedCheck_4297_ = !lean_is_exclusive(v_snd_4124_);
if (v_isSharedCheck_4297_ == 0)
{
lean_object* v_unused_4298_; 
v_unused_4298_ = lean_ctor_get(v_snd_4124_, 1);
lean_dec(v_unused_4298_);
v___x_4132_ = v_snd_4124_;
v_isShared_4133_ = v_isSharedCheck_4297_;
goto v_resetjp_4131_;
}
else
{
lean_inc(v_fst_4130_);
lean_dec(v_snd_4124_);
v___x_4132_ = lean_box(0);
v_isShared_4133_ = v_isSharedCheck_4297_;
goto v_resetjp_4131_;
}
v_resetjp_4131_:
{
lean_object* v___x_4134_; lean_object* v___x_4135_; 
v___x_4134_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__1));
lean_inc(v_snd_4125_);
v___x_4135_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_snd_4125_, v___x_4134_);
if (lean_obj_tag(v___x_4135_) == 0)
{
lean_object* v_a_4136_; 
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4136_ = lean_ctor_get(v___x_4135_, 0);
lean_inc(v_a_4136_);
lean_dec_ref_known(v___x_4135_, 1);
v_a_4112_ = v_a_4136_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4137_; lean_object* v___x_4138_; lean_object* v___x_4139_; 
v_a_4137_ = lean_ctor_get(v___x_4135_, 0);
lean_inc(v_a_4137_);
lean_dec_ref_known(v___x_4135_, 1);
v___x_4138_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__1));
lean_inc(v_snd_4125_);
v___x_4139_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__0(v_snd_4125_, v___x_4138_);
if (lean_obj_tag(v___x_4139_) == 0)
{
lean_object* v_a_4140_; 
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4140_ = lean_ctor_get(v___x_4139_, 0);
lean_inc(v_a_4140_);
lean_dec_ref_known(v___x_4139_, 1);
v_a_4112_ = v_a_4140_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4141_; lean_object* v___x_4142_; lean_object* v___x_4143_; lean_object* v___x_4144_; 
v_a_4141_ = lean_ctor_get(v___x_4139_, 0);
lean_inc(v_a_4141_);
lean_dec_ref_known(v___x_4139_, 1);
v___x_4142_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__2));
v___x_4143_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
lean_inc(v_snd_4125_);
v___x_4144_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_snd_4125_, v___x_4142_, v___x_4143_);
if (lean_obj_tag(v___x_4144_) == 0)
{
lean_object* v_a_4145_; 
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4145_ = lean_ctor_get(v___x_4144_, 0);
lean_inc(v_a_4145_);
lean_dec_ref_known(v___x_4144_, 1);
v_a_4112_ = v_a_4145_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4146_; lean_object* v___x_4147_; lean_object* v___x_4148_; lean_object* v___x_4149_; lean_object* v___x_4150_; 
v_a_4146_ = lean_ctor_get(v___x_4144_, 0);
lean_inc(v_a_4146_);
lean_dec_ref_known(v___x_4144_, 1);
v___x_4147_ = lean_unsigned_to_nat(0u);
v___x_4148_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__3));
v___x_4149_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
lean_inc(v_snd_4125_);
v___x_4150_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__1(v_snd_4125_, v___x_4148_, v___x_4149_);
if (lean_obj_tag(v___x_4150_) == 0)
{
lean_object* v_a_4151_; 
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4151_ = lean_ctor_get(v___x_4150_, 0);
lean_inc(v_a_4151_);
lean_dec_ref_known(v___x_4150_, 1);
v_a_4112_ = v_a_4151_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4152_; lean_object* v___x_4153_; lean_object* v___x_4154_; 
v_a_4152_ = lean_ctor_get(v___x_4150_, 0);
lean_inc(v_a_4152_);
lean_dec_ref_known(v___x_4150_, 1);
v___x_4153_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__4));
lean_inc(v_snd_4125_);
v___x_4154_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Rust_instFromJsonData_fromJson_spec__1_spec__2_spec__4(v_snd_4125_, v___x_4153_, v___x_4143_);
if (lean_obj_tag(v___x_4154_) == 0)
{
lean_object* v_a_4155_; 
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4155_ = lean_ctor_get(v___x_4154_, 0);
lean_inc(v_a_4155_);
lean_dec_ref_known(v___x_4154_, 1);
v_a_4112_ = v_a_4155_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4156_; uint8_t v_foreign_4157_; lean_object* v___x_4158_; lean_object* v___x_4159_; 
v_a_4156_ = lean_ctor_get(v___x_4154_, 0);
lean_inc(v_a_4156_);
lean_dec_ref_known(v___x_4154_, 1);
v_foreign_4157_ = lean_nat_dec_eq(v___x_4100_, v___x_4147_);
v___x_4158_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__5));
lean_inc(v_snd_4125_);
v___x_4159_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Types_0__Leanfran_Embed_fieldD___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__2_spec__4_spec__6(v_snd_4125_, v___x_4158_, v___x_4147_);
if (lean_obj_tag(v___x_4159_) == 0)
{
lean_object* v_a_4160_; 
lean_dec(v_a_4156_);
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_del_object(v___x_4128_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_b_4109_);
lean_dec_ref(v_ctx_4104_);
v_a_4160_ = lean_ctor_get(v___x_4159_, 0);
lean_inc(v_a_4160_);
lean_dec_ref_known(v___x_4159_, 1);
v_a_4112_ = v_a_4160_;
goto v___jp_4111_;
}
else
{
lean_object* v_a_4161_; lean_object* v_fst_4162_; lean_object* v_snd_4163_; lean_object* v___x_4165_; uint8_t v_isShared_4166_; uint8_t v_isSharedCheck_4296_; 
v_a_4161_ = lean_ctor_get(v___x_4159_, 0);
lean_inc(v_a_4161_);
lean_dec_ref_known(v___x_4159_, 1);
v_fst_4162_ = lean_ctor_get(v_b_4109_, 0);
v_snd_4163_ = lean_ctor_get(v_b_4109_, 1);
v_isSharedCheck_4296_ = !lean_is_exclusive(v_b_4109_);
if (v_isSharedCheck_4296_ == 0)
{
v___x_4165_ = v_b_4109_;
v_isShared_4166_ = v_isSharedCheck_4296_;
goto v_resetjp_4164_;
}
else
{
lean_inc(v_snd_4163_);
lean_inc(v_fst_4162_);
lean_dec(v_b_4109_);
v___x_4165_ = lean_box(0);
v_isShared_4166_ = v_isSharedCheck_4296_;
goto v_resetjp_4164_;
}
v_resetjp_4164_:
{
lean_object* v___y_4168_; lean_object* v___y_4169_; lean_object* v___y_4170_; lean_object* v___y_4179_; lean_object* v___y_4180_; lean_object* v___y_4181_; lean_object* v___y_4182_; lean_object* v___y_4183_; lean_object* v___y_4184_; lean_object* v___y_4185_; uint8_t v___y_4186_; lean_object* v___x_4192_; lean_object* v___y_4194_; lean_object* v___y_4195_; lean_object* v___x_4216_; uint8_t v___x_4217_; lean_object* v___y_4219_; lean_object* v___y_4230_; lean_object* v___y_4231_; lean_object* v___y_4253_; lean_object* v___y_4260_; lean_object* v___y_4261_; lean_object* v___y_4262_; lean_object* v___y_4273_; lean_object* v___y_4274_; lean_object* v___y_4275_; lean_object* v___y_4286_; lean_object* v___x_4293_; lean_object* v___x_4294_; 
v___x_4192_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
lean_inc(v_a_4161_);
lean_inc(v_a_4156_);
lean_inc(v_a_4152_);
lean_inc(v_a_4146_);
lean_inc(v_a_4137_);
v___x_4216_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4216_, 0, v_a_4137_);
lean_ctor_set(v___x_4216_, 1, v_a_4146_);
lean_ctor_set(v___x_4216_, 2, v_a_4152_);
lean_ctor_set(v___x_4216_, 3, v_a_4156_);
lean_ctor_set(v___x_4216_, 4, v_a_4161_);
v___x_4217_ = lean_unbox(v_a_4141_);
lean_ctor_set_uint8(v___x_4216_, sizeof(void*)*5, v___x_4217_);
v___x_4293_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33_spec__44___closed__2));
lean_inc(v_snd_4125_);
v___x_4294_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__9(v_snd_4125_, v___x_4293_);
if (lean_obj_tag(v___x_4294_) == 0)
{
lean_dec_ref_known(v___x_4294_, 1);
v___y_4286_ = v___x_4149_;
goto v___jp_4285_;
}
else
{
lean_object* v_a_4295_; 
v_a_4295_ = lean_ctor_get(v___x_4294_, 0);
lean_inc(v_a_4295_);
lean_dec_ref_known(v___x_4294_, 1);
v___y_4286_ = v_a_4295_;
goto v___jp_4285_;
}
v___jp_4167_:
{
lean_object* v___x_4171_; lean_object* v___x_4173_; 
v___x_4171_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(v_fst_4162_, v___y_4169_, v___y_4170_);
if (v_isShared_4166_ == 0)
{
lean_ctor_set(v___x_4165_, 1, v___y_4168_);
lean_ctor_set(v___x_4165_, 0, v___x_4171_);
v___x_4173_ = v___x_4165_;
goto v_reusejp_4172_;
}
else
{
lean_object* v_reuseFailAlloc_4177_; 
v_reuseFailAlloc_4177_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4177_, 0, v___x_4171_);
lean_ctor_set(v_reuseFailAlloc_4177_, 1, v___y_4168_);
v___x_4173_ = v_reuseFailAlloc_4177_;
goto v_reusejp_4172_;
}
v_reusejp_4172_:
{
size_t v___x_4174_; size_t v___x_4175_; lean_object* v___x_4176_; 
v___x_4174_ = ((size_t)1ULL);
v___x_4175_ = lean_usize_add(v_i_4108_, v___x_4174_);
v___x_4176_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48(v___x_4100_, v_failedSources_4101_, v___x_4102_, v_backend_4103_, v_ctx_4104_, v_scan_4105_, v___x_4099_, v_as_4106_, v_sz_4107_, v___x_4175_, v___x_4173_);
return v___x_4176_;
}
}
v___jp_4178_:
{
lean_object* v___x_4188_; 
lean_inc_ref(v___y_4183_);
if (v_isShared_4133_ == 0)
{
lean_ctor_set(v___x_4132_, 1, v___y_4183_);
lean_ctor_set(v___x_4132_, 0, v_fst_4126_);
v___x_4188_ = v___x_4132_;
goto v_reusejp_4187_;
}
else
{
lean_object* v_reuseFailAlloc_4191_; 
v_reuseFailAlloc_4191_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4191_, 0, v_fst_4126_);
lean_ctor_set(v_reuseFailAlloc_4191_, 1, v___y_4183_);
v___x_4188_ = v_reuseFailAlloc_4191_;
goto v_reusejp_4187_;
}
v_reusejp_4187_:
{
if (v___y_4186_ == 0)
{
lean_dec_ref(v___y_4185_);
lean_dec_ref(v___y_4184_);
lean_dec_ref(v___y_4183_);
lean_dec_ref(v___y_4182_);
lean_dec(v___y_4181_);
v___y_4168_ = v___y_4180_;
v___y_4169_ = v___x_4188_;
v___y_4170_ = v___y_4179_;
goto v___jp_4167_;
}
else
{
uint8_t v___x_4189_; lean_object* v___x_4190_; 
lean_dec_ref(v___y_4179_);
v___x_4189_ = 5;
v___x_4190_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4190_, 0, v___y_4183_);
lean_ctor_set(v___x_4190_, 1, v___y_4184_);
lean_ctor_set(v___x_4190_, 2, v___y_4185_);
lean_ctor_set(v___x_4190_, 3, v___y_4182_);
lean_ctor_set(v___x_4190_, 4, v___y_4181_);
lean_ctor_set_uint8(v___x_4190_, sizeof(void*)*5, v___x_4189_);
v___y_4168_ = v___y_4180_;
v___y_4169_ = v___x_4188_;
v___y_4170_ = v___x_4190_;
goto v___jp_4167_;
}
}
}
v___jp_4193_:
{
lean_object* v___x_4196_; lean_object* v___x_4197_; lean_object* v_label_4198_; uint8_t v_status_4199_; lean_object* v_detail_4200_; lean_object* v_axioms_4201_; lean_object* v_file_4202_; lean_object* v_line_4203_; lean_object* v___x_4204_; lean_object* v___x_4205_; uint8_t v___x_4206_; 
v___x_4196_ = lean_box(0);
v___x_4197_ = l_String_splitOnAux(v_fst_4130_, v___x_4192_, v___x_4147_, v___x_4147_, v___x_4147_, v___x_4196_);
lean_dec(v_fst_4130_);
v_label_4198_ = lean_ctor_get(v___y_4195_, 0);
lean_inc_ref(v_label_4198_);
v_status_4199_ = lean_ctor_get_uint8(v___y_4195_, sizeof(void*)*5);
v_detail_4200_ = lean_ctor_get(v___y_4195_, 1);
lean_inc_ref(v_detail_4200_);
v_axioms_4201_ = lean_ctor_get(v___y_4195_, 2);
lean_inc_ref(v_axioms_4201_);
v_file_4202_ = lean_ctor_get(v___y_4195_, 3);
lean_inc_ref(v_file_4202_);
v_line_4203_ = lean_ctor_get(v___y_4195_, 4);
lean_inc(v_line_4203_);
v___x_4204_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v_status_4199_);
v___x_4205_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__6);
v___x_4206_ = lean_nat_dec_eq(v___x_4204_, v___x_4205_);
lean_dec(v___x_4204_);
if (v___x_4206_ == 0)
{
lean_dec(v___x_4197_);
v___y_4179_ = v___y_4195_;
v___y_4180_ = v___y_4194_;
v___y_4181_ = v_line_4203_;
v___y_4182_ = v_file_4202_;
v___y_4183_ = v_label_4198_;
v___y_4184_ = v_detail_4200_;
v___y_4185_ = v_axioms_4201_;
v___y_4186_ = v_foreign_4157_;
goto v___jp_4178_;
}
else
{
lean_object* v___x_4207_; uint8_t v___x_4208_; 
v___x_4207_ = lean_array_get_size(v_failedSources_4101_);
v___x_4208_ = lean_nat_dec_lt(v___x_4147_, v___x_4207_);
if (v___x_4208_ == 0)
{
lean_dec(v___x_4197_);
v___y_4179_ = v___y_4195_;
v___y_4180_ = v___y_4194_;
v___y_4181_ = v_line_4203_;
v___y_4182_ = v_file_4202_;
v___y_4183_ = v_label_4198_;
v___y_4184_ = v_detail_4200_;
v___y_4185_ = v_axioms_4201_;
v___y_4186_ = v___x_4208_;
goto v___jp_4178_;
}
else
{
if (v___x_4208_ == 0)
{
lean_dec(v___x_4197_);
v___y_4179_ = v___y_4195_;
v___y_4180_ = v___y_4194_;
v___y_4181_ = v_line_4203_;
v___y_4182_ = v_file_4202_;
v___y_4183_ = v_label_4198_;
v___y_4184_ = v_detail_4200_;
v___y_4185_ = v_axioms_4201_;
v___y_4186_ = v___x_4208_;
goto v___jp_4178_;
}
else
{
lean_object* v___x_4209_; lean_object* v___x_4210_; lean_object* v___x_4211_; lean_object* v___x_4212_; size_t v___x_4213_; size_t v___x_4214_; uint8_t v___x_4215_; 
v___x_4209_ = l_List_getLast_x21___redArg(v___x_4143_, v___x_4197_);
lean_dec(v___x_4197_);
v___x_4210_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__7));
v___x_4211_ = lean_string_append(v___x_4209_, v___x_4210_);
v___x_4212_ = lean_string_append(v___x_4211_, v_label_4198_);
v___x_4213_ = ((size_t)0ULL);
v___x_4214_ = lean_usize_of_nat(v___x_4207_);
v___x_4215_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__26(v___x_4212_, v_failedSources_4101_, v___x_4213_, v___x_4214_);
lean_dec_ref(v___x_4212_);
v___y_4179_ = v___y_4195_;
v___y_4180_ = v___y_4194_;
v___y_4181_ = v_line_4203_;
v___y_4182_ = v_file_4202_;
v___y_4183_ = v_label_4198_;
v___y_4184_ = v_detail_4200_;
v___y_4185_ = v_axioms_4201_;
v___y_4186_ = v___x_4215_;
goto v___jp_4178_;
}
}
}
}
v___jp_4218_:
{
lean_object* v___x_4220_; lean_object* v___x_4221_; lean_object* v___x_4222_; uint8_t v___x_4223_; 
v___x_4220_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__3));
v___x_4221_ = lean_string_utf8_byte_size(v_a_4156_);
v___x_4222_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__4);
v___x_4223_ = lean_nat_dec_le(v___x_4222_, v___x_4221_);
if (v___x_4223_ == 0)
{
lean_dec(v_a_4161_);
lean_dec(v_a_4156_);
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
v___y_4194_ = v___y_4219_;
v___y_4195_ = v___x_4216_;
goto v___jp_4193_;
}
else
{
uint8_t v___x_4224_; 
v___x_4224_ = lean_string_memcmp(v_a_4156_, v___x_4220_, v___x_4147_, v___x_4147_, v___x_4222_);
if (v___x_4224_ == 0)
{
lean_dec(v_a_4161_);
lean_dec(v_a_4156_);
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
v___y_4194_ = v___y_4219_;
v___y_4195_ = v___x_4216_;
goto v___jp_4193_;
}
else
{
lean_object* v___x_4225_; lean_object* v___x_4226_; lean_object* v___x_4227_; uint8_t v___x_4228_; 
lean_dec_ref_known(v___x_4216_, 5);
v___x_4225_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine___closed__5));
v___x_4226_ = lean_string_append(v___x_4225_, v_a_4156_);
lean_dec(v_a_4156_);
v___x_4227_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4227_, 0, v_a_4137_);
lean_ctor_set(v___x_4227_, 1, v_a_4146_);
lean_ctor_set(v___x_4227_, 2, v_a_4152_);
lean_ctor_set(v___x_4227_, 3, v___x_4226_);
lean_ctor_set(v___x_4227_, 4, v_a_4161_);
v___x_4228_ = lean_unbox(v_a_4141_);
lean_dec(v_a_4141_);
lean_ctor_set_uint8(v___x_4227_, sizeof(void*)*5, v___x_4228_);
v___y_4194_ = v___y_4219_;
v___y_4195_ = v___x_4227_;
goto v___jp_4193_;
}
}
}
v___jp_4229_:
{
lean_object* v___x_4232_; lean_object* v___x_4233_; 
v___x_4232_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_4102_, v_fst_4126_);
lean_inc_ref(v___x_4216_);
lean_inc_ref(v_ctx_4104_);
v___x_4233_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_judgementLine(v_backend_4103_, v_ctx_4104_, v_scan_4105_, v___x_4232_, v___x_4216_, v___y_4231_);
if (lean_obj_tag(v___x_4233_) == 0)
{
lean_object* v_a_4234_; lean_object* v___x_4235_; 
v_a_4234_ = lean_ctor_get(v___x_4233_, 0);
lean_inc(v_a_4234_);
lean_dec_ref_known(v___x_4233_, 1);
v___x_4235_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v_a_4234_);
if (lean_obj_tag(v___x_4235_) == 0)
{
lean_dec_ref_known(v___x_4235_, 1);
v___y_4219_ = v___y_4230_;
goto v___jp_4218_;
}
else
{
lean_object* v_a_4236_; lean_object* v___x_4238_; uint8_t v_isShared_4239_; uint8_t v_isSharedCheck_4243_; 
lean_dec_ref(v___y_4230_);
lean_dec_ref_known(v___x_4216_, 5);
lean_del_object(v___x_4165_);
lean_dec(v_fst_4162_);
lean_dec(v_a_4161_);
lean_dec(v_a_4156_);
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_ctx_4104_);
v_a_4236_ = lean_ctor_get(v___x_4235_, 0);
v_isSharedCheck_4243_ = !lean_is_exclusive(v___x_4235_);
if (v_isSharedCheck_4243_ == 0)
{
v___x_4238_ = v___x_4235_;
v_isShared_4239_ = v_isSharedCheck_4243_;
goto v_resetjp_4237_;
}
else
{
lean_inc(v_a_4236_);
lean_dec(v___x_4235_);
v___x_4238_ = lean_box(0);
v_isShared_4239_ = v_isSharedCheck_4243_;
goto v_resetjp_4237_;
}
v_resetjp_4237_:
{
lean_object* v___x_4241_; 
if (v_isShared_4239_ == 0)
{
v___x_4241_ = v___x_4238_;
goto v_reusejp_4240_;
}
else
{
lean_object* v_reuseFailAlloc_4242_; 
v_reuseFailAlloc_4242_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4242_, 0, v_a_4236_);
v___x_4241_ = v_reuseFailAlloc_4242_;
goto v_reusejp_4240_;
}
v_reusejp_4240_:
{
return v___x_4241_;
}
}
}
}
else
{
lean_object* v_a_4244_; lean_object* v___x_4246_; uint8_t v_isShared_4247_; uint8_t v_isSharedCheck_4251_; 
lean_dec_ref(v___y_4230_);
lean_dec_ref_known(v___x_4216_, 5);
lean_del_object(v___x_4165_);
lean_dec(v_fst_4162_);
lean_dec(v_a_4161_);
lean_dec(v_a_4156_);
lean_dec(v_a_4152_);
lean_dec(v_a_4146_);
lean_dec(v_a_4141_);
lean_dec(v_a_4137_);
lean_del_object(v___x_4132_);
lean_dec(v_fst_4130_);
lean_dec(v_fst_4126_);
lean_dec_ref(v_ctx_4104_);
v_a_4244_ = lean_ctor_get(v___x_4233_, 0);
v_isSharedCheck_4251_ = !lean_is_exclusive(v___x_4233_);
if (v_isSharedCheck_4251_ == 0)
{
v___x_4246_ = v___x_4233_;
v_isShared_4247_ = v_isSharedCheck_4251_;
goto v_resetjp_4245_;
}
else
{
lean_inc(v_a_4244_);
lean_dec(v___x_4233_);
v___x_4246_ = lean_box(0);
v_isShared_4247_ = v_isSharedCheck_4251_;
goto v_resetjp_4245_;
}
v_resetjp_4245_:
{
lean_object* v___x_4249_; 
if (v_isShared_4247_ == 0)
{
v___x_4249_ = v___x_4246_;
goto v_reusejp_4248_;
}
else
{
lean_object* v_reuseFailAlloc_4250_; 
v_reuseFailAlloc_4250_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4250_, 0, v_a_4244_);
v___x_4249_ = v_reuseFailAlloc_4250_;
goto v_reusejp_4248_;
}
v_reusejp_4248_:
{
return v___x_4249_;
}
}
}
}
v___jp_4252_:
{
lean_object* v___x_4254_; uint8_t v___x_4255_; 
v___x_4254_ = lean_string_utf8_byte_size(v_a_4146_);
v___x_4255_ = lean_nat_dec_eq(v___x_4254_, v___x_4147_);
if (v___x_4255_ == 0)
{
lean_object* v___x_4256_; lean_object* v___x_4257_; 
v___x_4256_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__8));
lean_inc(v_snd_4125_);
v___x_4257_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_snd_4125_, v___x_4256_);
if (lean_obj_tag(v___x_4257_) == 0)
{
lean_dec_ref_known(v___x_4257_, 1);
v___y_4230_ = v___y_4253_;
v___y_4231_ = v___x_4147_;
goto v___jp_4229_;
}
else
{
lean_object* v_a_4258_; 
v_a_4258_ = lean_ctor_get(v___x_4257_, 0);
lean_inc(v_a_4258_);
lean_dec_ref_known(v___x_4257_, 1);
v___y_4230_ = v___y_4253_;
v___y_4231_ = v_a_4258_;
goto v___jp_4229_;
}
}
else
{
v___y_4219_ = v___y_4253_;
goto v___jp_4218_;
}
}
v___jp_4259_:
{
lean_object* v___x_4263_; lean_object* v___x_4264_; lean_object* v___x_4265_; uint8_t v___x_4266_; uint8_t v___x_4267_; 
v___x_4263_ = lean_array_get_size(v___y_4262_);
v___x_4264_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__24(v___y_4261_, v___y_4262_, v___x_4147_, v___x_4263_);
lean_dec_ref(v___y_4262_);
lean_dec_ref(v___y_4261_);
v___x_4265_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(v_snd_4163_, v___y_4260_, v___x_4264_);
v___x_4266_ = lean_unbox(v_a_4141_);
v___x_4267_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(v___x_4266_);
if (v___x_4267_ == 0)
{
uint8_t v___x_4268_; lean_object* v___x_4269_; lean_object* v___x_4270_; uint8_t v___x_4271_; 
v___x_4268_ = lean_unbox(v_a_4141_);
v___x_4269_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_4268_);
v___x_4270_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__9);
v___x_4271_ = lean_nat_dec_eq(v___x_4269_, v___x_4270_);
lean_dec(v___x_4269_);
if (v___x_4271_ == 0)
{
v___y_4219_ = v___x_4265_;
goto v___jp_4218_;
}
else
{
v___y_4253_ = v___x_4265_;
goto v___jp_4252_;
}
}
else
{
v___y_4253_ = v___x_4265_;
goto v___jp_4252_;
}
}
v___jp_4272_:
{
lean_object* v___x_4276_; uint8_t v___x_4277_; 
v___x_4276_ = lean_array_get_size(v___y_4275_);
v___x_4277_ = lean_nat_dec_lt(v___x_4147_, v___x_4276_);
if (v___x_4277_ == 0)
{
lean_dec_ref(v___y_4275_);
v___y_4260_ = v___y_4273_;
v___y_4261_ = v___y_4274_;
v___y_4262_ = v___x_4149_;
goto v___jp_4259_;
}
else
{
uint8_t v___x_4278_; 
v___x_4278_ = lean_nat_dec_le(v___x_4276_, v___x_4276_);
if (v___x_4278_ == 0)
{
if (v___x_4277_ == 0)
{
lean_dec_ref(v___y_4275_);
v___y_4260_ = v___y_4273_;
v___y_4261_ = v___y_4274_;
v___y_4262_ = v___x_4149_;
goto v___jp_4259_;
}
else
{
size_t v___x_4279_; size_t v___x_4280_; lean_object* v___x_4281_; 
v___x_4279_ = ((size_t)0ULL);
v___x_4280_ = lean_usize_of_nat(v___x_4276_);
v___x_4281_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_a_4137_, v___y_4275_, v___x_4279_, v___x_4280_, v___x_4149_);
lean_dec_ref(v___y_4275_);
v___y_4260_ = v___y_4273_;
v___y_4261_ = v___y_4274_;
v___y_4262_ = v___x_4281_;
goto v___jp_4259_;
}
}
else
{
size_t v___x_4282_; size_t v___x_4283_; lean_object* v___x_4284_; 
v___x_4282_ = ((size_t)0ULL);
v___x_4283_ = lean_usize_of_nat(v___x_4276_);
v___x_4284_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__13(v_a_4137_, v___y_4275_, v___x_4282_, v___x_4283_, v___x_4149_);
lean_dec_ref(v___y_4275_);
v___y_4260_ = v___y_4273_;
v___y_4261_ = v___y_4274_;
v___y_4262_ = v___x_4284_;
goto v___jp_4259_;
}
}
}
v___jp_4285_:
{
lean_object* v___x_4288_; 
lean_inc(v_a_4137_);
lean_inc(v_fst_4126_);
if (v_isShared_4129_ == 0)
{
lean_ctor_set(v___x_4128_, 1, v_a_4137_);
v___x_4288_ = v___x_4128_;
goto v_reusejp_4287_;
}
else
{
lean_object* v_reuseFailAlloc_4292_; 
v_reuseFailAlloc_4292_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4292_, 0, v_fst_4126_);
lean_ctor_set(v_reuseFailAlloc_4292_, 1, v_a_4137_);
v___x_4288_ = v_reuseFailAlloc_4292_;
goto v_reusejp_4287_;
}
v_reusejp_4287_:
{
lean_object* v___x_4289_; 
v___x_4289_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_4099_, v_fst_4126_);
if (lean_obj_tag(v___x_4289_) == 0)
{
v___y_4273_ = v___x_4288_;
v___y_4274_ = v___y_4286_;
v___y_4275_ = v___x_4149_;
goto v___jp_4272_;
}
else
{
lean_object* v_val_4290_; lean_object* v_csimp_4291_; 
v_val_4290_ = lean_ctor_get(v___x_4289_, 0);
lean_inc(v_val_4290_);
lean_dec_ref_known(v___x_4289_, 1);
v_csimp_4291_ = lean_ctor_get(v_val_4290_, 3);
lean_inc_ref(v_csimp_4291_);
lean_dec(v_val_4290_);
v___y_4273_ = v___x_4288_;
v___y_4274_ = v___y_4286_;
v___y_4275_ = v_csimp_4291_;
goto v___jp_4272_;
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
v___jp_4111_:
{
lean_object* v___x_4113_; lean_object* v___x_4114_; lean_object* v___x_4115_; lean_object* v___x_4116_; lean_object* v___x_4117_; lean_object* v___x_4118_; 
v___x_4113_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0));
v___x_4114_ = lean_string_append(v___x_4113_, v_a_4112_);
lean_dec_ref(v_a_4112_);
v___x_4115_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_4116_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_4114_, v___x_4115_);
v___x_4117_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4117_, 0, v___x_4116_);
v___x_4118_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4118_, 0, v___x_4117_);
return v___x_4118_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36___boxed(lean_object* v___x_4301_, lean_object* v___x_4302_, lean_object* v_failedSources_4303_, lean_object* v___x_4304_, lean_object* v_backend_4305_, lean_object* v_ctx_4306_, lean_object* v_scan_4307_, lean_object* v_as_4308_, lean_object* v_sz_4309_, lean_object* v_i_4310_, lean_object* v_b_4311_, lean_object* v___y_4312_){
_start:
{
size_t v_sz_boxed_4313_; size_t v_i_boxed_4314_; lean_object* v_res_4315_; 
v_sz_boxed_4313_ = lean_unbox_usize(v_sz_4309_);
lean_dec(v_sz_4309_);
v_i_boxed_4314_ = lean_unbox_usize(v_i_4310_);
lean_dec(v_i_4310_);
v_res_4315_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36(v___x_4301_, v___x_4302_, v_failedSources_4303_, v___x_4304_, v_backend_4305_, v_ctx_4306_, v_scan_4307_, v_as_4308_, v_sz_boxed_4313_, v_i_boxed_4314_, v_b_4311_);
lean_dec_ref(v_as_4308_);
lean_dec_ref(v_scan_4307_);
lean_dec_ref(v_backend_4305_);
lean_dec_ref(v___x_4304_);
lean_dec_ref(v_failedSources_4303_);
lean_dec(v___x_4302_);
lean_dec_ref(v___x_4301_);
return v_res_4315_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44(size_t v_sz_4316_, size_t v_i_4317_, lean_object* v_bs_4318_){
_start:
{
uint8_t v___x_4319_; 
v___x_4319_ = lean_usize_dec_lt(v_i_4317_, v_sz_4316_);
if (v___x_4319_ == 0)
{
return v_bs_4318_;
}
else
{
lean_object* v_v_4320_; lean_object* v_fst_4321_; lean_object* v___x_4322_; lean_object* v_bs_x27_4323_; lean_object* v___x_4324_; lean_object* v___x_4325_; size_t v___x_4326_; size_t v___x_4327_; lean_object* v___x_4328_; 
v_v_4320_ = lean_array_uget_borrowed(v_bs_4318_, v_i_4317_);
v_fst_4321_ = lean_ctor_get(v_v_4320_, 0);
lean_inc(v_fst_4321_);
v___x_4322_ = lean_unsigned_to_nat(0u);
v_bs_x27_4323_ = lean_array_uset(v_bs_4318_, v_i_4317_, v___x_4322_);
v___x_4324_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0));
v___x_4325_ = lean_string_append(v___x_4324_, v_fst_4321_);
lean_dec(v_fst_4321_);
v___x_4326_ = ((size_t)1ULL);
v___x_4327_ = lean_usize_add(v_i_4317_, v___x_4326_);
v___x_4328_ = lean_array_uset(v_bs_x27_4323_, v_i_4317_, v___x_4325_);
v_i_4317_ = v___x_4327_;
v_bs_4318_ = v___x_4328_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44___boxed(lean_object* v_sz_4330_, lean_object* v_i_4331_, lean_object* v_bs_4332_){
_start:
{
size_t v_sz_boxed_4333_; size_t v_i_boxed_4334_; lean_object* v_res_4335_; 
v_sz_boxed_4333_ = lean_unbox_usize(v_sz_4330_);
lean_dec(v_sz_4330_);
v_i_boxed_4334_ = lean_unbox_usize(v_i_4331_);
lean_dec(v_i_4331_);
v_res_4335_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44(v_sz_boxed_4333_, v_i_boxed_4334_, v_bs_4332_);
return v_res_4335_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46(lean_object* v_as_4336_, size_t v_sz_4337_, size_t v_i_4338_, lean_object* v_b_4339_){
_start:
{
uint8_t v___x_4341_; 
v___x_4341_ = lean_usize_dec_lt(v_i_4338_, v_sz_4337_);
if (v___x_4341_ == 0)
{
lean_object* v___x_4342_; lean_object* v___x_4343_; 
v___x_4342_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4342_, 0, v_b_4339_);
v___x_4343_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4343_, 0, v___x_4342_);
return v___x_4343_;
}
else
{
lean_object* v_a_4344_; lean_object* v_fst_4345_; lean_object* v___x_4346_; size_t v___x_4347_; size_t v___x_4348_; 
v_a_4344_ = lean_array_uget_borrowed(v_as_4336_, v_i_4338_);
v_fst_4345_ = lean_ctor_get(v_a_4344_, 0);
lean_inc(v_fst_4345_);
v___x_4346_ = lean_array_push(v_b_4339_, v_fst_4345_);
v___x_4347_ = ((size_t)1ULL);
v___x_4348_ = lean_usize_add(v_i_4338_, v___x_4347_);
v_i_4338_ = v___x_4348_;
v_b_4339_ = v___x_4346_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46___boxed(lean_object* v_as_4350_, lean_object* v_sz_4351_, lean_object* v_i_4352_, lean_object* v_b_4353_, lean_object* v___y_4354_){
_start:
{
size_t v_sz_boxed_4355_; size_t v_i_boxed_4356_; lean_object* v_res_4357_; 
v_sz_boxed_4355_ = lean_unbox_usize(v_sz_4351_);
lean_dec(v_sz_4351_);
v_i_boxed_4356_ = lean_unbox_usize(v_i_4352_);
lean_dec(v_i_4352_);
v_res_4357_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46(v_as_4350_, v_sz_boxed_4355_, v_i_boxed_4356_, v_b_4353_);
lean_dec_ref(v_as_4350_);
return v_res_4357_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19(lean_object* v_a_4358_, lean_object* v_a_4359_){
_start:
{
if (lean_obj_tag(v_a_4358_) == 0)
{
lean_object* v___x_4360_; 
v___x_4360_ = lean_array_to_list(v_a_4359_);
return v___x_4360_;
}
else
{
lean_object* v_head_4361_; lean_object* v_tail_4362_; lean_object* v___x_4363_; lean_object* v___x_4364_; lean_object* v___x_4365_; lean_object* v___x_4366_; lean_object* v___x_4367_; 
v_head_4361_ = lean_ctor_get(v_a_4358_, 0);
v_tail_4362_ = lean_ctor_get(v_a_4358_, 1);
v___x_4363_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_4364_ = lean_unsigned_to_nat(0u);
v___x_4365_ = lean_box(0);
v___x_4366_ = l_String_splitOnAux(v_head_4361_, v___x_4363_, v___x_4364_, v___x_4364_, v___x_4364_, v___x_4365_);
v___x_4367_ = l_List_head_x3f___redArg(v___x_4366_);
lean_dec(v___x_4366_);
if (lean_obj_tag(v___x_4367_) == 0)
{
v_a_4358_ = v_tail_4362_;
goto _start;
}
else
{
lean_object* v_val_4369_; lean_object* v___x_4370_; 
v_val_4369_ = lean_ctor_get(v___x_4367_, 0);
lean_inc(v_val_4369_);
lean_dec_ref_known(v___x_4367_, 1);
v___x_4370_ = lean_array_push(v_a_4359_, v_val_4369_);
v_a_4358_ = v_tail_4362_;
v_a_4359_ = v___x_4370_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19___boxed(lean_object* v_a_4372_, lean_object* v_a_4373_){
_start:
{
lean_object* v_res_4374_; 
v_res_4374_ = lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19(v_a_4372_, v_a_4373_);
lean_dec(v_a_4372_);
return v_res_4374_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg(lean_object* v_ctx_4375_, lean_object* v_dir_4376_, lean_object* v_kept_4377_, lean_object* v_as_x27_4378_, lean_object* v_b_4379_){
_start:
{
if (lean_obj_tag(v_as_x27_4378_) == 0)
{
lean_object* v___x_4381_; lean_object* v___x_4382_; 
lean_dec_ref(v_dir_4376_);
lean_dec_ref(v_ctx_4375_);
v___x_4381_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4381_, 0, v_b_4379_);
v___x_4382_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4382_, 0, v___x_4381_);
return v___x_4382_;
}
else
{
lean_object* v_head_4383_; lean_object* v_tail_4384_; lean_object* v___x_4385_; lean_object* v___x_4386_; 
v_head_4383_ = lean_ctor_get(v_as_x27_4378_, 0);
v_tail_4384_ = lean_ctor_get(v_as_x27_4378_, 1);
v___x_4385_ = lean_box(0);
lean_inc(v_head_4383_);
lean_inc_ref(v_dir_4376_);
lean_inc_ref(v_ctx_4375_);
v___x_4386_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_removeModules(v_ctx_4375_, v_dir_4376_, v_head_4383_, v_kept_4377_);
if (lean_obj_tag(v___x_4386_) == 0)
{
lean_dec_ref_known(v___x_4386_, 1);
v_as_x27_4378_ = v_tail_4384_;
v_b_4379_ = v___x_4385_;
goto _start;
}
else
{
lean_object* v_a_4388_; lean_object* v___x_4390_; uint8_t v_isShared_4391_; uint8_t v_isSharedCheck_4395_; 
lean_dec_ref(v_dir_4376_);
lean_dec_ref(v_ctx_4375_);
v_a_4388_ = lean_ctor_get(v___x_4386_, 0);
v_isSharedCheck_4395_ = !lean_is_exclusive(v___x_4386_);
if (v_isSharedCheck_4395_ == 0)
{
v___x_4390_ = v___x_4386_;
v_isShared_4391_ = v_isSharedCheck_4395_;
goto v_resetjp_4389_;
}
else
{
lean_inc(v_a_4388_);
lean_dec(v___x_4386_);
v___x_4390_ = lean_box(0);
v_isShared_4391_ = v_isSharedCheck_4395_;
goto v_resetjp_4389_;
}
v_resetjp_4389_:
{
lean_object* v___x_4393_; 
if (v_isShared_4391_ == 0)
{
v___x_4393_ = v___x_4390_;
goto v_reusejp_4392_;
}
else
{
lean_object* v_reuseFailAlloc_4394_; 
v_reuseFailAlloc_4394_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4394_, 0, v_a_4388_);
v___x_4393_ = v_reuseFailAlloc_4394_;
goto v_reusejp_4392_;
}
v_reusejp_4392_:
{
return v___x_4393_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg___boxed(lean_object* v_ctx_4396_, lean_object* v_dir_4397_, lean_object* v_kept_4398_, lean_object* v_as_x27_4399_, lean_object* v_b_4400_, lean_object* v___y_4401_){
_start:
{
lean_object* v_res_4402_; 
v_res_4402_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg(v_ctx_4396_, v_dir_4397_, v_kept_4398_, v_as_x27_4399_, v_b_4400_);
lean_dec(v_as_x27_4399_);
lean_dec_ref(v_kept_4398_);
return v_res_4402_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6(lean_object* v_dir_4403_, lean_object* v_as_4404_, size_t v_sz_4405_, size_t v_i_4406_, lean_object* v_b_4407_){
_start:
{
uint8_t v___x_4409_; 
v___x_4409_ = lean_usize_dec_lt(v_i_4406_, v_sz_4405_);
if (v___x_4409_ == 0)
{
lean_object* v___x_4410_; lean_object* v___x_4411_; 
lean_dec_ref(v_dir_4403_);
v___x_4410_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4410_, 0, v_b_4407_);
v___x_4411_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4411_, 0, v___x_4410_);
return v___x_4411_;
}
else
{
lean_object* v_a_4412_; lean_object* v_snd_4413_; lean_object* v_fst_4414_; lean_object* v_snd_4415_; lean_object* v___x_4416_; lean_object* v___x_4417_; lean_object* v___x_4418_; lean_object* v___x_4419_; 
v_a_4412_ = lean_array_uget_borrowed(v_as_4404_, v_i_4406_);
v_snd_4413_ = lean_ctor_get(v_a_4412_, 1);
v_fst_4414_ = lean_ctor_get(v_a_4412_, 0);
v_snd_4415_ = lean_ctor_get(v_snd_4413_, 1);
v___x_4416_ = lean_box(0);
v___x_4417_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(v_fst_4414_);
lean_inc_ref(v_dir_4403_);
v___x_4418_ = l_System_FilePath_join(v_dir_4403_, v___x_4417_);
lean_inc(v_snd_4415_);
v___x_4419_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_4418_, v_snd_4415_);
if (lean_obj_tag(v___x_4419_) == 0)
{
size_t v___x_4420_; size_t v___x_4421_; 
lean_dec_ref_known(v___x_4419_, 1);
v___x_4420_ = ((size_t)1ULL);
v___x_4421_ = lean_usize_add(v_i_4406_, v___x_4420_);
v_i_4406_ = v___x_4421_;
v_b_4407_ = v___x_4416_;
goto _start;
}
else
{
lean_object* v_a_4423_; lean_object* v___x_4425_; uint8_t v_isShared_4426_; uint8_t v_isSharedCheck_4430_; 
lean_dec_ref(v_dir_4403_);
v_a_4423_ = lean_ctor_get(v___x_4419_, 0);
v_isSharedCheck_4430_ = !lean_is_exclusive(v___x_4419_);
if (v_isSharedCheck_4430_ == 0)
{
v___x_4425_ = v___x_4419_;
v_isShared_4426_ = v_isSharedCheck_4430_;
goto v_resetjp_4424_;
}
else
{
lean_inc(v_a_4423_);
lean_dec(v___x_4419_);
v___x_4425_ = lean_box(0);
v_isShared_4426_ = v_isSharedCheck_4430_;
goto v_resetjp_4424_;
}
v_resetjp_4424_:
{
lean_object* v___x_4428_; 
if (v_isShared_4426_ == 0)
{
v___x_4428_ = v___x_4425_;
goto v_reusejp_4427_;
}
else
{
lean_object* v_reuseFailAlloc_4429_; 
v_reuseFailAlloc_4429_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4429_, 0, v_a_4423_);
v___x_4428_ = v_reuseFailAlloc_4429_;
goto v_reusejp_4427_;
}
v_reusejp_4427_:
{
return v___x_4428_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6___boxed(lean_object* v_dir_4431_, lean_object* v_as_4432_, lean_object* v_sz_4433_, lean_object* v_i_4434_, lean_object* v_b_4435_, lean_object* v___y_4436_){
_start:
{
size_t v_sz_boxed_4437_; size_t v_i_boxed_4438_; lean_object* v_res_4439_; 
v_sz_boxed_4437_ = lean_unbox_usize(v_sz_4433_);
lean_dec(v_sz_4433_);
v_i_boxed_4438_ = lean_unbox_usize(v_i_4434_);
lean_dec(v_i_4434_);
v_res_4439_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6(v_dir_4431_, v_as_4432_, v_sz_boxed_4437_, v_i_boxed_4438_, v_b_4435_);
lean_dec_ref(v_as_4432_);
return v_res_4439_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__3(lean_object* v_a_4440_, lean_object* v_a_4441_){
_start:
{
if (lean_obj_tag(v_a_4440_) == 0)
{
lean_object* v___x_4442_; 
v___x_4442_ = l_List_reverse___redArg(v_a_4441_);
return v___x_4442_;
}
else
{
lean_object* v_head_4443_; lean_object* v_tail_4444_; lean_object* v___x_4446_; uint8_t v_isShared_4447_; uint8_t v_isSharedCheck_4454_; 
v_head_4443_ = lean_ctor_get(v_a_4440_, 0);
v_tail_4444_ = lean_ctor_get(v_a_4440_, 1);
v_isSharedCheck_4454_ = !lean_is_exclusive(v_a_4440_);
if (v_isSharedCheck_4454_ == 0)
{
v___x_4446_ = v_a_4440_;
v_isShared_4447_ = v_isSharedCheck_4454_;
goto v_resetjp_4445_;
}
else
{
lean_inc(v_tail_4444_);
lean_inc(v_head_4443_);
lean_dec(v_a_4440_);
v___x_4446_ = lean_box(0);
v_isShared_4447_ = v_isSharedCheck_4454_;
goto v_resetjp_4445_;
}
v_resetjp_4445_:
{
lean_object* v_fst_4448_; lean_object* v___x_4449_; lean_object* v___x_4451_; 
v_fst_4448_ = lean_ctor_get(v_head_4443_, 0);
lean_inc(v_fst_4448_);
lean_dec(v_head_4443_);
v___x_4449_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath(v_fst_4448_);
lean_dec(v_fst_4448_);
if (v_isShared_4447_ == 0)
{
lean_ctor_set(v___x_4446_, 1, v_a_4441_);
lean_ctor_set(v___x_4446_, 0, v___x_4449_);
v___x_4451_ = v___x_4446_;
goto v_reusejp_4450_;
}
else
{
lean_object* v_reuseFailAlloc_4453_; 
v_reuseFailAlloc_4453_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4453_, 0, v___x_4449_);
lean_ctor_set(v_reuseFailAlloc_4453_, 1, v_a_4441_);
v___x_4451_ = v_reuseFailAlloc_4453_;
goto v_reusejp_4450_;
}
v_reusejp_4450_:
{
v_a_4440_ = v_tail_4444_;
v_a_4441_ = v___x_4451_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51(size_t v_sz_4455_, size_t v_i_4456_, lean_object* v_bs_4457_){
_start:
{
uint8_t v___x_4458_; 
v___x_4458_ = lean_usize_dec_lt(v_i_4456_, v_sz_4455_);
if (v___x_4458_ == 0)
{
return v_bs_4457_;
}
else
{
lean_object* v_v_4459_; lean_object* v___x_4460_; lean_object* v_bs_x27_4461_; lean_object* v___x_4462_; lean_object* v___x_4463_; size_t v___x_4464_; size_t v___x_4465_; lean_object* v___x_4466_; 
v_v_4459_ = lean_array_uget(v_bs_4457_, v_i_4456_);
v___x_4460_ = lean_unsigned_to_nat(0u);
v_bs_x27_4461_ = lean_array_uset(v_bs_4457_, v_i_4456_, v___x_4460_);
v___x_4462_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45___closed__0));
v___x_4463_ = lean_string_append(v___x_4462_, v_v_4459_);
lean_dec(v_v_4459_);
v___x_4464_ = ((size_t)1ULL);
v___x_4465_ = lean_usize_add(v_i_4456_, v___x_4464_);
v___x_4466_ = lean_array_uset(v_bs_x27_4461_, v_i_4456_, v___x_4463_);
v_i_4456_ = v___x_4465_;
v_bs_4457_ = v___x_4466_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51___boxed(lean_object* v_sz_4468_, lean_object* v_i_4469_, lean_object* v_bs_4470_){
_start:
{
size_t v_sz_boxed_4471_; size_t v_i_boxed_4472_; lean_object* v_res_4473_; 
v_sz_boxed_4471_ = lean_unbox_usize(v_sz_4468_);
lean_dec(v_sz_4468_);
v_i_boxed_4472_ = lean_unbox_usize(v_i_4469_);
lean_dec(v_i_4469_);
v_res_4473_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51(v_sz_boxed_4471_, v_i_boxed_4472_, v_bs_4470_);
return v_res_4473_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15(void){
_start:
{
lean_object* v___x_4495_; lean_object* v___x_4496_; lean_object* v___x_4497_; lean_object* v___x_4498_; 
v___x_4495_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__10));
v___x_4496_ = lean_unsigned_to_nat(7u);
v___x_4497_ = lean_mk_empty_array_with_capacity(v___x_4496_);
v___x_4498_ = lean_array_push(v___x_4497_, v___x_4495_);
return v___x_4498_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17(void){
_start:
{
lean_object* v___x_4500_; lean_object* v___x_4501_; lean_object* v___x_4502_; lean_object* v___x_4503_; 
v___x_4500_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__16));
v___x_4501_ = lean_unsigned_to_nat(2u);
v___x_4502_ = lean_mk_empty_array_with_capacity(v___x_4501_);
v___x_4503_ = lean_array_push(v___x_4502_, v___x_4500_);
return v___x_4503_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations(lean_object* v_backend_4524_, lean_object* v_ctx_4525_, lean_object* v_state_4526_, lean_object* v_scan_4527_, lean_object* v_synced_4528_, uint8_t v_require_4529_){
_start:
{
lean_object* v_stdout_4532_; lean_object* v___x_4539_; lean_object* v___x_4540_; lean_object* v_scope_4541_; lean_object* v_blocks_4542_; lean_object* v_workspace_4543_; lean_object* v_functions_4544_; lean_object* v___x_4545_; lean_object* v___x_4546_; uint8_t v_foreign_4547_; 
v___x_4539_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_4540_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__0));
v_scope_4541_ = lean_ctor_get(v_scan_4527_, 0);
v_blocks_4542_ = lean_ctor_get(v_scan_4527_, 3);
v_workspace_4543_ = lean_ctor_get(v_scan_4527_, 4);
v_functions_4544_ = lean_ctor_get(v_scan_4527_, 7);
v___x_4545_ = lean_array_get_size(v_functions_4544_);
v___x_4546_ = lean_unsigned_to_nat(0u);
v_foreign_4547_ = lean_nat_dec_eq(v___x_4545_, v___x_4546_);
if (v_foreign_4547_ == 0)
{
uint8_t v_grew_4548_; lean_object* v___x_4549_; 
v_grew_4548_ = 1;
lean_inc_ref(v_scan_4527_);
lean_inc_ref(v_ctx_4525_);
lean_inc_ref(v_backend_4524_);
v___x_4549_ = lp_leanfran_x2dcpp_Leanfran_Embed_Sync_translate(v_backend_4524_, v_ctx_4525_, v_state_4526_, v_scan_4527_, v_synced_4528_);
if (lean_obj_tag(v___x_4549_) == 0)
{
lean_object* v_a_4550_; lean_object* v___x_4552_; uint8_t v_isShared_4553_; uint8_t v_isSharedCheck_5540_; 
v_a_4550_ = lean_ctor_get(v___x_4549_, 0);
v_isSharedCheck_5540_ = !lean_is_exclusive(v___x_4549_);
if (v_isSharedCheck_5540_ == 0)
{
v___x_4552_ = v___x_4549_;
v_isShared_4553_ = v_isSharedCheck_5540_;
goto v_resetjp_4551_;
}
else
{
lean_inc(v_a_4550_);
lean_dec(v___x_4549_);
v___x_4552_ = lean_box(0);
v_isShared_4553_ = v_isSharedCheck_5540_;
goto v_resetjp_4551_;
}
v_resetjp_4551_:
{
if (lean_obj_tag(v_a_4550_) == 0)
{
lean_object* v_a_4554_; lean_object* v___x_4556_; uint8_t v_isShared_4557_; uint8_t v_isSharedCheck_4564_; 
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4554_ = lean_ctor_get(v_a_4550_, 0);
v_isSharedCheck_4564_ = !lean_is_exclusive(v_a_4550_);
if (v_isSharedCheck_4564_ == 0)
{
v___x_4556_ = v_a_4550_;
v_isShared_4557_ = v_isSharedCheck_4564_;
goto v_resetjp_4555_;
}
else
{
lean_inc(v_a_4554_);
lean_dec(v_a_4550_);
v___x_4556_ = lean_box(0);
v_isShared_4557_ = v_isSharedCheck_4564_;
goto v_resetjp_4555_;
}
v_resetjp_4555_:
{
lean_object* v___x_4559_; 
if (v_isShared_4557_ == 0)
{
v___x_4559_ = v___x_4556_;
goto v_reusejp_4558_;
}
else
{
lean_object* v_reuseFailAlloc_4563_; 
v_reuseFailAlloc_4563_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4563_, 0, v_a_4554_);
v___x_4559_ = v_reuseFailAlloc_4563_;
goto v_reusejp_4558_;
}
v_reusejp_4558_:
{
lean_object* v___x_4561_; 
if (v_isShared_4553_ == 0)
{
lean_ctor_set(v___x_4552_, 0, v___x_4559_);
v___x_4561_ = v___x_4552_;
goto v_reusejp_4560_;
}
else
{
lean_object* v_reuseFailAlloc_4562_; 
v_reuseFailAlloc_4562_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4562_, 0, v___x_4559_);
v___x_4561_ = v_reuseFailAlloc_4562_;
goto v_reusejp_4560_;
}
v_reusejp_4560_:
{
return v___x_4561_;
}
}
}
}
else
{
lean_object* v_a_4565_; lean_object* v_lang_4566_; lean_object* v_root_4567_; lean_object* v_workspace_4568_; lean_object* v_app_4569_; lean_object* v_lake_4570_; lean_object* v___x_4571_; 
lean_del_object(v___x_4552_);
v_a_4565_ = lean_ctor_get(v_a_4550_, 0);
lean_inc(v_a_4565_);
lean_dec_ref_known(v_a_4550_, 1);
v_lang_4566_ = lean_ctor_get(v_ctx_4525_, 0);
v_root_4567_ = lean_ctor_get(v_ctx_4525_, 1);
lean_inc_ref_n(v_root_4567_, 2);
v_workspace_4568_ = lean_ctor_get(v_ctx_4525_, 4);
v_app_4569_ = lean_ctor_get(v_ctx_4525_, 5);
v_lake_4570_ = lean_ctor_get(v_ctx_4525_, 6);
v___x_4571_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(v_root_4567_);
if (lean_obj_tag(v___x_4571_) == 0)
{
lean_object* v_a_4572_; lean_object* v___x_4574_; uint8_t v_isShared_4575_; uint8_t v_isSharedCheck_5531_; 
v_a_4572_ = lean_ctor_get(v___x_4571_, 0);
v_isSharedCheck_5531_ = !lean_is_exclusive(v___x_4571_);
if (v_isSharedCheck_5531_ == 0)
{
v___x_4574_ = v___x_4571_;
v_isShared_4575_ = v_isSharedCheck_5531_;
goto v_resetjp_4573_;
}
else
{
lean_inc(v_a_4572_);
lean_dec(v___x_4571_);
v___x_4574_ = lean_box(0);
v_isShared_4575_ = v_isSharedCheck_5531_;
goto v_resetjp_4573_;
}
v_resetjp_4573_:
{
if (lean_obj_tag(v_a_4572_) == 0)
{
lean_object* v_a_4576_; lean_object* v___x_4578_; uint8_t v_isShared_4579_; uint8_t v_isSharedCheck_4586_; 
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4576_ = lean_ctor_get(v_a_4572_, 0);
v_isSharedCheck_4586_ = !lean_is_exclusive(v_a_4572_);
if (v_isSharedCheck_4586_ == 0)
{
v___x_4578_ = v_a_4572_;
v_isShared_4579_ = v_isSharedCheck_4586_;
goto v_resetjp_4577_;
}
else
{
lean_inc(v_a_4576_);
lean_dec(v_a_4572_);
v___x_4578_ = lean_box(0);
v_isShared_4579_ = v_isSharedCheck_4586_;
goto v_resetjp_4577_;
}
v_resetjp_4577_:
{
lean_object* v___x_4581_; 
if (v_isShared_4579_ == 0)
{
v___x_4581_ = v___x_4578_;
goto v_reusejp_4580_;
}
else
{
lean_object* v_reuseFailAlloc_4585_; 
v_reuseFailAlloc_4585_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4585_, 0, v_a_4576_);
v___x_4581_ = v_reuseFailAlloc_4585_;
goto v_reusejp_4580_;
}
v_reusejp_4580_:
{
lean_object* v___x_4583_; 
if (v_isShared_4575_ == 0)
{
lean_ctor_set(v___x_4574_, 0, v___x_4581_);
v___x_4583_ = v___x_4574_;
goto v_reusejp_4582_;
}
else
{
lean_object* v_reuseFailAlloc_4584_; 
v_reuseFailAlloc_4584_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4584_, 0, v___x_4581_);
v___x_4583_ = v_reuseFailAlloc_4584_;
goto v_reusejp_4582_;
}
v_reusejp_4582_:
{
return v___x_4583_;
}
}
}
}
else
{
lean_object* v_a_4587_; lean_object* v___x_4589_; uint8_t v_isShared_4590_; uint8_t v_isSharedCheck_5530_; 
lean_del_object(v___x_4574_);
v_a_4587_ = lean_ctor_get(v_a_4572_, 0);
v_isSharedCheck_5530_ = !lean_is_exclusive(v_a_4572_);
if (v_isSharedCheck_5530_ == 0)
{
v___x_4589_ = v_a_4572_;
v_isShared_4590_ = v_isSharedCheck_5530_;
goto v_resetjp_4588_;
}
else
{
lean_inc(v_a_4587_);
lean_dec(v_a_4572_);
v___x_4589_ = lean_box(0);
v_isShared_4590_ = v_isSharedCheck_5530_;
goto v_resetjp_4588_;
}
v_resetjp_4588_:
{
lean_object* v___y_4592_; lean_object* v___y_4593_; lean_object* v_languages_4622_; lean_object* v_supportFiles_4623_; lean_object* v_verificationDir_4624_; lean_object* v_modules_4625_; lean_object* v_aggregates_4626_; lean_object* v_functions_4627_; lean_object* v___x_4628_; lean_object* v___x_4629_; lean_object* v___x_4630_; lean_object* v_dir_4631_; lean_object* v___x_4632_; lean_object* v___x_4633_; lean_object* v___x_4634_; lean_object* v___x_4635_; lean_object* v___x_4636_; lean_object* v___x_4637_; lean_object* v___x_4638_; lean_object* v___x_4639_; lean_object* v___x_4640_; lean_object* v___x_4641_; lean_object* v___x_4642_; lean_object* v___x_4643_; lean_object* v_kept_4644_; lean_object* v___x_4645_; lean_object* v_tops_4646_; lean_object* v___x_4647_; lean_object* v___x_4648_; lean_object* v___x_4649_; lean_object* v___x_4650_; lean_object* v___x_4651_; lean_object* v___x_4652_; 
v_languages_4622_ = lean_ctor_get(v_backend_4524_, 3);
v_supportFiles_4623_ = lean_ctor_get(v_backend_4524_, 9);
v_verificationDir_4624_ = lean_ctor_get(v_backend_4524_, 13);
v_modules_4625_ = lean_ctor_get(v_a_4565_, 0);
v_aggregates_4626_ = lean_ctor_get(v_a_4565_, 1);
v_functions_4627_ = lean_ctor_get(v_a_4565_, 2);
lean_inc_ref(v_blocks_4542_);
v___x_4628_ = lean_array_to_list(v_blocks_4542_);
v___x_4629_ = lean_box(0);
lean_inc(v___x_4628_);
v___x_4630_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__0(v___x_4628_, v___x_4629_);
lean_inc_ref(v_verificationDir_4624_);
lean_inc_ref(v_workspace_4568_);
v_dir_4631_ = l_System_FilePath_join(v_workspace_4568_, v_verificationDir_4624_);
lean_inc_ref(v_workspace_4543_);
v___x_4632_ = l_Array_append___redArg(v_workspace_4543_, v_supportFiles_4623_);
v___x_4633_ = lean_array_to_list(v___x_4632_);
v___x_4634_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__1(v___x_4633_, v___x_4629_);
v___x_4635_ = l_List_appendTR___redArg(v___x_4630_, v___x_4634_);
lean_inc_ref(v_modules_4625_);
v___x_4636_ = l_Array_append___redArg(v_modules_4625_, v_aggregates_4626_);
lean_inc_ref(v___x_4636_);
v___x_4637_ = lean_array_to_list(v___x_4636_);
lean_inc(v___x_4637_);
lean_inc_ref_n(v_backend_4524_, 2);
v___x_4638_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__2(v_backend_4524_, v___x_4637_, v___x_4629_);
v___x_4639_ = l_List_appendTR___redArg(v___x_4635_, v___x_4638_);
lean_inc(v_a_4587_);
v___x_4640_ = lean_array_to_list(v_a_4587_);
lean_inc(v___x_4640_);
v___x_4641_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__3(v___x_4640_, v___x_4629_);
v___x_4642_ = l_List_appendTR___redArg(v___x_4639_, v___x_4641_);
v___x_4643_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39___closed__1);
v_kept_4644_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_4642_, v___x_4643_);
lean_dec(v___x_4642_);
v___x_4645_ = lean_array_get_size(v___x_4636_);
v_tops_4646_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Verify_obligations_spec__4(v_backend_4524_, v___x_4636_, v___x_4546_, v___x_4645_);
lean_dec_ref(v___x_4636_);
v___x_4647_ = lean_array_to_list(v_tops_4646_);
v___x_4648_ = lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(v___x_4647_);
v___x_4649_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__3));
v___x_4650_ = l_List_appendTR___redArg(v___x_4648_, v___x_4649_);
v___x_4651_ = lean_box(0);
lean_inc_ref(v_dir_4631_);
lean_inc_ref(v_ctx_4525_);
v___x_4652_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg(v_ctx_4525_, v_dir_4631_, v_kept_4644_, v___x_4650_, v___x_4651_);
lean_dec(v___x_4650_);
lean_dec_ref(v_kept_4644_);
if (lean_obj_tag(v___x_4652_) == 0)
{
lean_object* v_a_4653_; lean_object* v___x_4655_; uint8_t v_isShared_4656_; uint8_t v_isSharedCheck_5520_; 
v_a_4653_ = lean_ctor_get(v___x_4652_, 0);
lean_inc(v_a_4653_);
lean_dec_ref_known(v___x_4652_, 1);
v_isSharedCheck_5520_ = !lean_is_exclusive(v_a_4653_);
if (v_isSharedCheck_5520_ == 0)
{
lean_object* v_unused_5521_; 
v_unused_5521_ = lean_ctor_get(v_a_4653_, 0);
lean_dec(v_unused_5521_);
v___x_4655_ = v_a_4653_;
v_isShared_4656_ = v_isSharedCheck_5520_;
goto v_resetjp_4654_;
}
else
{
lean_dec(v_a_4653_);
v___x_4655_ = lean_box(0);
v_isShared_4656_ = v_isSharedCheck_5520_;
goto v_resetjp_4654_;
}
v_resetjp_4654_:
{
size_t v_sz_4657_; size_t v___x_4658_; lean_object* v___x_4659_; 
v_sz_4657_ = lean_array_size(v_a_4587_);
v___x_4658_ = ((size_t)0ULL);
lean_inc_ref(v_dir_4631_);
v___x_4659_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__6(v_dir_4631_, v_a_4587_, v_sz_4657_, v___x_4658_, v___x_4651_);
if (lean_obj_tag(v___x_4659_) == 0)
{
lean_object* v_a_4660_; lean_object* v___x_4662_; uint8_t v_isShared_4663_; uint8_t v_isSharedCheck_5511_; 
v_a_4660_ = lean_ctor_get(v___x_4659_, 0);
v_isSharedCheck_5511_ = !lean_is_exclusive(v___x_4659_);
if (v_isSharedCheck_5511_ == 0)
{
v___x_4662_ = v___x_4659_;
v_isShared_4663_ = v_isSharedCheck_5511_;
goto v_resetjp_4661_;
}
else
{
lean_inc(v_a_4660_);
lean_dec(v___x_4659_);
v___x_4662_ = lean_box(0);
v_isShared_4663_ = v_isSharedCheck_5511_;
goto v_resetjp_4661_;
}
v_resetjp_4661_:
{
if (lean_obj_tag(v_a_4660_) == 0)
{
lean_object* v_a_4664_; lean_object* v___x_4666_; uint8_t v_isShared_4667_; uint8_t v_isSharedCheck_4674_; 
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4664_ = lean_ctor_get(v_a_4660_, 0);
v_isSharedCheck_4674_ = !lean_is_exclusive(v_a_4660_);
if (v_isSharedCheck_4674_ == 0)
{
v___x_4666_ = v_a_4660_;
v_isShared_4667_ = v_isSharedCheck_4674_;
goto v_resetjp_4665_;
}
else
{
lean_inc(v_a_4664_);
lean_dec(v_a_4660_);
v___x_4666_ = lean_box(0);
v_isShared_4667_ = v_isSharedCheck_4674_;
goto v_resetjp_4665_;
}
v_resetjp_4665_:
{
lean_object* v___x_4669_; 
if (v_isShared_4667_ == 0)
{
v___x_4669_ = v___x_4666_;
goto v_reusejp_4668_;
}
else
{
lean_object* v_reuseFailAlloc_4673_; 
v_reuseFailAlloc_4673_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4673_, 0, v_a_4664_);
v___x_4669_ = v_reuseFailAlloc_4673_;
goto v_reusejp_4668_;
}
v_reusejp_4668_:
{
lean_object* v___x_4671_; 
if (v_isShared_4663_ == 0)
{
lean_ctor_set(v___x_4662_, 0, v___x_4669_);
v___x_4671_ = v___x_4662_;
goto v_reusejp_4670_;
}
else
{
lean_object* v_reuseFailAlloc_4672_; 
v_reuseFailAlloc_4672_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4672_, 0, v___x_4669_);
v___x_4671_ = v_reuseFailAlloc_4672_;
goto v_reusejp_4670_;
}
v_reusejp_4670_:
{
return v___x_4671_;
}
}
}
}
else
{
lean_object* v___x_4675_; 
lean_dec_ref_known(v_a_4660_, 1);
lean_del_object(v___x_4662_);
lean_inc_ref(v_modules_4625_);
lean_inc(v_a_4565_);
lean_inc_ref(v_ctx_4525_);
lean_inc_ref(v_backend_4524_);
v___x_4675_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_build(v_backend_4524_, v_ctx_4525_, v_a_4565_, v_modules_4625_);
if (lean_obj_tag(v___x_4675_) == 0)
{
lean_object* v_a_4676_; lean_object* v_modules_4677_; lean_object* v___x_4678_; lean_object* v___x_4679_; lean_object* v___x_4680_; lean_object* v___x_4681_; lean_object* v___x_4682_; lean_object* v___x_4683_; size_t v_sz_4684_; lean_object* v___x_4685_; 
v_a_4676_ = lean_ctor_get(v___x_4675_, 0);
lean_inc(v_a_4676_);
lean_dec_ref_known(v___x_4675_, 1);
v_modules_4677_ = lean_ctor_get(v_a_4676_, 0);
lean_inc_ref(v_modules_4677_);
lean_inc_ref(v_functions_4544_);
v___x_4678_ = lean_array_to_list(v_functions_4544_);
v___x_4679_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_functionRows_spec__2(v___x_4678_, v___x_4629_);
v___x_4680_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_functionRows_spec__3_spec__4___redArg(v___x_4679_, v___x_4643_);
lean_dec(v___x_4679_);
lean_inc_ref(v_functions_4627_);
v___x_4681_ = lean_array_to_list(v_functions_4627_);
v___x_4682_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__9(v___x_4681_, v___x_4629_);
v___x_4683_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(v___x_4682_, v___x_4643_);
lean_dec(v___x_4682_);
v_sz_4684_ = lean_array_size(v_functions_4544_);
v___x_4685_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__16(v___x_4683_, v_functions_4544_, v_sz_4684_, v___x_4658_, v___x_4643_);
if (lean_obj_tag(v___x_4685_) == 0)
{
lean_object* v_a_4686_; lean_object* v___x_4688_; uint8_t v_isShared_4689_; uint8_t v_isSharedCheck_5494_; 
v_a_4686_ = lean_ctor_get(v___x_4685_, 0);
v_isSharedCheck_5494_ = !lean_is_exclusive(v___x_4685_);
if (v_isSharedCheck_5494_ == 0)
{
v___x_4688_ = v___x_4685_;
v_isShared_4689_ = v_isSharedCheck_5494_;
goto v_resetjp_4687_;
}
else
{
lean_inc(v_a_4686_);
lean_dec(v___x_4685_);
v___x_4688_ = lean_box(0);
v_isShared_4689_ = v_isSharedCheck_5494_;
goto v_resetjp_4687_;
}
v_resetjp_4687_:
{
if (lean_obj_tag(v_a_4686_) == 0)
{
lean_object* v_a_4690_; lean_object* v___x_4692_; uint8_t v_isShared_4693_; uint8_t v_isSharedCheck_4700_; 
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_dec(v_a_4676_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4690_ = lean_ctor_get(v_a_4686_, 0);
v_isSharedCheck_4700_ = !lean_is_exclusive(v_a_4686_);
if (v_isSharedCheck_4700_ == 0)
{
v___x_4692_ = v_a_4686_;
v_isShared_4693_ = v_isSharedCheck_4700_;
goto v_resetjp_4691_;
}
else
{
lean_inc(v_a_4690_);
lean_dec(v_a_4686_);
v___x_4692_ = lean_box(0);
v_isShared_4693_ = v_isSharedCheck_4700_;
goto v_resetjp_4691_;
}
v_resetjp_4691_:
{
lean_object* v___x_4695_; 
if (v_isShared_4693_ == 0)
{
v___x_4695_ = v___x_4692_;
goto v_reusejp_4694_;
}
else
{
lean_object* v_reuseFailAlloc_4699_; 
v_reuseFailAlloc_4699_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4699_, 0, v_a_4690_);
v___x_4695_ = v_reuseFailAlloc_4699_;
goto v_reusejp_4694_;
}
v_reusejp_4694_:
{
lean_object* v___x_4697_; 
if (v_isShared_4689_ == 0)
{
lean_ctor_set(v___x_4688_, 0, v___x_4695_);
v___x_4697_ = v___x_4688_;
goto v_reusejp_4696_;
}
else
{
lean_object* v_reuseFailAlloc_4698_; 
v_reuseFailAlloc_4698_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4698_, 0, v___x_4695_);
v___x_4697_ = v_reuseFailAlloc_4698_;
goto v_reusejp_4696_;
}
v_reusejp_4696_:
{
return v___x_4697_;
}
}
}
}
else
{
lean_object* v_a_4701_; lean_object* v___x_4702_; lean_object* v___x_4703_; lean_object* v___x_4704_; lean_object* v___x_4706_; uint8_t v_isShared_4707_; uint8_t v_isSharedCheck_5491_; 
lean_del_object(v___x_4688_);
v_a_4701_ = lean_ctor_get(v_a_4686_, 0);
lean_inc(v_a_4701_);
lean_dec_ref_known(v_a_4686_, 1);
v___x_4702_ = lean_box(v_grew_4548_);
v___x_4703_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4703_, 0, v_a_4701_);
lean_ctor_set(v___x_4703_, 1, v___x_4702_);
v___x_4704_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg(v___x_4680_, v_a_4676_, v___x_4683_, v___x_4545_, v_functions_4627_, v___x_4703_);
v_isSharedCheck_5491_ = !lean_is_exclusive(v_a_4676_);
if (v_isSharedCheck_5491_ == 0)
{
lean_object* v_unused_5492_; lean_object* v_unused_5493_; 
v_unused_5492_ = lean_ctor_get(v_a_4676_, 1);
lean_dec(v_unused_5492_);
v_unused_5493_ = lean_ctor_get(v_a_4676_, 0);
lean_dec(v_unused_5493_);
v___x_4706_ = v_a_4676_;
v_isShared_4707_ = v_isSharedCheck_5491_;
goto v_resetjp_4705_;
}
else
{
lean_dec(v_a_4676_);
v___x_4706_ = lean_box(0);
v_isShared_4707_ = v_isSharedCheck_5491_;
goto v_resetjp_4705_;
}
v_resetjp_4705_:
{
if (lean_obj_tag(v___x_4704_) == 0)
{
lean_object* v_a_4708_; lean_object* v___x_4710_; uint8_t v_isShared_4711_; uint8_t v_isSharedCheck_5482_; 
v_a_4708_ = lean_ctor_get(v___x_4704_, 0);
v_isSharedCheck_5482_ = !lean_is_exclusive(v___x_4704_);
if (v_isSharedCheck_5482_ == 0)
{
v___x_4710_ = v___x_4704_;
v_isShared_4711_ = v_isSharedCheck_5482_;
goto v_resetjp_4709_;
}
else
{
lean_inc(v_a_4708_);
lean_dec(v___x_4704_);
v___x_4710_ = lean_box(0);
v_isShared_4711_ = v_isSharedCheck_5482_;
goto v_resetjp_4709_;
}
v_resetjp_4709_:
{
if (lean_obj_tag(v_a_4708_) == 0)
{
lean_object* v_a_4712_; lean_object* v___x_4714_; uint8_t v_isShared_4715_; uint8_t v_isSharedCheck_4722_; 
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4712_ = lean_ctor_get(v_a_4708_, 0);
v_isSharedCheck_4722_ = !lean_is_exclusive(v_a_4708_);
if (v_isSharedCheck_4722_ == 0)
{
v___x_4714_ = v_a_4708_;
v_isShared_4715_ = v_isSharedCheck_4722_;
goto v_resetjp_4713_;
}
else
{
lean_inc(v_a_4712_);
lean_dec(v_a_4708_);
v___x_4714_ = lean_box(0);
v_isShared_4715_ = v_isSharedCheck_4722_;
goto v_resetjp_4713_;
}
v_resetjp_4713_:
{
lean_object* v___x_4717_; 
if (v_isShared_4715_ == 0)
{
v___x_4717_ = v___x_4714_;
goto v_reusejp_4716_;
}
else
{
lean_object* v_reuseFailAlloc_4721_; 
v_reuseFailAlloc_4721_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4721_, 0, v_a_4712_);
v___x_4717_ = v_reuseFailAlloc_4721_;
goto v_reusejp_4716_;
}
v_reusejp_4716_:
{
lean_object* v___x_4719_; 
if (v_isShared_4711_ == 0)
{
lean_ctor_set(v___x_4710_, 0, v___x_4717_);
v___x_4719_ = v___x_4710_;
goto v_reusejp_4718_;
}
else
{
lean_object* v_reuseFailAlloc_4720_; 
v_reuseFailAlloc_4720_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4720_, 0, v___x_4717_);
v___x_4719_ = v_reuseFailAlloc_4720_;
goto v_reusejp_4718_;
}
v_reusejp_4718_:
{
return v___x_4719_;
}
}
}
}
else
{
lean_object* v_a_4723_; lean_object* v_fst_4724_; lean_object* v___x_4726_; uint8_t v_isShared_4727_; uint8_t v_isSharedCheck_5480_; 
lean_del_object(v___x_4710_);
v_a_4723_ = lean_ctor_get(v_a_4708_, 0);
lean_inc(v_a_4723_);
lean_dec_ref_known(v_a_4708_, 1);
v_fst_4724_ = lean_ctor_get(v_a_4723_, 0);
v_isSharedCheck_5480_ = !lean_is_exclusive(v_a_4723_);
if (v_isSharedCheck_5480_ == 0)
{
lean_object* v_unused_5481_; 
v_unused_5481_ = lean_ctor_get(v_a_4723_, 1);
lean_dec(v_unused_5481_);
v___x_4726_ = v_a_4723_;
v_isShared_4727_ = v_isSharedCheck_5480_;
goto v_resetjp_4725_;
}
else
{
lean_inc(v_fst_4724_);
lean_dec(v_a_4723_);
v___x_4726_ = lean_box(0);
v_isShared_4727_ = v_isSharedCheck_5480_;
goto v_resetjp_4725_;
}
v_resetjp_4725_:
{
lean_object* v___y_4729_; uint32_t v___y_4730_; lean_object* v___y_4731_; lean_object* v___y_4732_; lean_object* v___y_4733_; lean_object* v___y_4734_; lean_object* v___y_4812_; uint32_t v___y_4813_; lean_object* v___y_4814_; lean_object* v___y_4815_; lean_object* v___y_4816_; lean_object* v___y_4817_; lean_object* v___y_4818_; lean_object* v___y_4821_; uint32_t v___y_4822_; lean_object* v___y_4823_; lean_object* v___y_4824_; lean_object* v___y_4825_; lean_object* v___y_4826_; lean_object* v___y_4827_; lean_object* v_results_4830_; lean_object* v_replaced_4831_; size_t v___y_4838_; lean_object* v___y_4839_; lean_object* v___y_4840_; lean_object* v___y_4841_; lean_object* v___y_4842_; lean_object* v___y_4843_; lean_object* v___y_4844_; lean_object* v___y_4845_; lean_object* v___y_4846_; lean_object* v_verified_4989_; lean_object* v___y_4991_; lean_object* v___y_4992_; lean_object* v___y_4993_; lean_object* v___y_4994_; lean_object* v___y_4995_; lean_object* v___y_4996_; lean_object* v___y_5036_; lean_object* v___y_5037_; lean_object* v___y_5038_; lean_object* v___y_5039_; lean_object* v___y_5040_; lean_object* v___y_5041_; lean_object* v___y_5048_; lean_object* v_verified_5049_; lean_object* v_failedSources_5050_; lean_object* v_rejected_5051_; lean_object* v___y_5060_; uint8_t v___y_5061_; uint8_t v___y_5062_; lean_object* v___y_5063_; lean_object* v___y_5064_; lean_object* v___y_5065_; lean_object* v___y_5066_; lean_object* v___y_5067_; lean_object* v___y_5068_; lean_object* v___y_5069_; lean_object* v___y_5210_; lean_object* v___y_5211_; lean_object* v___y_5212_; uint8_t v___y_5213_; lean_object* v___y_5214_; lean_object* v___y_5215_; lean_object* v___y_5216_; lean_object* v___y_5217_; uint8_t v___y_5218_; lean_object* v___y_5228_; lean_object* v___y_5229_; lean_object* v___y_5230_; lean_object* v___y_5231_; lean_object* v___y_5232_; lean_object* v___y_5233_; lean_object* v___y_5234_; uint8_t v___y_5235_; lean_object* v___y_5239_; lean_object* v___y_5240_; lean_object* v___y_5241_; lean_object* v___y_5242_; lean_object* v___y_5243_; lean_object* v___y_5244_; lean_object* v___y_5245_; lean_object* v___y_5283_; lean_object* v___y_5284_; lean_object* v___y_5285_; lean_object* v___y_5286_; lean_object* v___y_5287_; lean_object* v___y_5288_; lean_object* v___y_5297_; lean_object* v___y_5298_; lean_object* v___y_5299_; lean_object* v___y_5300_; lean_object* v___y_5301_; lean_object* v___y_5302_; lean_object* v___y_5309_; lean_object* v___y_5310_; lean_object* v___y_5311_; lean_object* v___y_5312_; lean_object* v___y_5313_; lean_object* v_built_5324_; lean_object* v_verified_5325_; size_t v_sz_5335_; lean_object* v___x_5336_; 
v_verified_4989_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder_spec__1___closed__0));
v_sz_5335_ = lean_array_size(v_aggregates_4626_);
lean_inc_ref(v_workspace_4568_);
lean_inc_ref(v_ctx_4525_);
lean_inc_ref(v_backend_4524_);
v___x_5336_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__50(v_modules_4677_, v_backend_4524_, v_ctx_4525_, v_workspace_4568_, v_aggregates_4626_, v_sz_5335_, v___x_4658_, v_verified_4989_);
if (lean_obj_tag(v___x_5336_) == 0)
{
lean_object* v_a_5337_; lean_object* v___x_5339_; uint8_t v_isShared_5340_; uint8_t v_isSharedCheck_5471_; 
v_a_5337_ = lean_ctor_get(v___x_5336_, 0);
v_isSharedCheck_5471_ = !lean_is_exclusive(v___x_5336_);
if (v_isSharedCheck_5471_ == 0)
{
v___x_5339_ = v___x_5336_;
v_isShared_5340_ = v_isSharedCheck_5471_;
goto v_resetjp_5338_;
}
else
{
lean_inc(v_a_5337_);
lean_dec(v___x_5336_);
v___x_5339_ = lean_box(0);
v_isShared_5340_ = v_isSharedCheck_5471_;
goto v_resetjp_5338_;
}
v_resetjp_5338_:
{
if (lean_obj_tag(v_a_5337_) == 0)
{
lean_object* v_a_5341_; lean_object* v___x_5343_; uint8_t v_isShared_5344_; uint8_t v_isSharedCheck_5351_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5341_ = lean_ctor_get(v_a_5337_, 0);
v_isSharedCheck_5351_ = !lean_is_exclusive(v_a_5337_);
if (v_isSharedCheck_5351_ == 0)
{
v___x_5343_ = v_a_5337_;
v_isShared_5344_ = v_isSharedCheck_5351_;
goto v_resetjp_5342_;
}
else
{
lean_inc(v_a_5341_);
lean_dec(v_a_5337_);
v___x_5343_ = lean_box(0);
v_isShared_5344_ = v_isSharedCheck_5351_;
goto v_resetjp_5342_;
}
v_resetjp_5342_:
{
lean_object* v___x_5346_; 
if (v_isShared_5344_ == 0)
{
v___x_5346_ = v___x_5343_;
goto v_reusejp_5345_;
}
else
{
lean_object* v_reuseFailAlloc_5350_; 
v_reuseFailAlloc_5350_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5350_, 0, v_a_5341_);
v___x_5346_ = v_reuseFailAlloc_5350_;
goto v_reusejp_5345_;
}
v_reusejp_5345_:
{
lean_object* v___x_5348_; 
if (v_isShared_5340_ == 0)
{
lean_ctor_set(v___x_5339_, 0, v___x_5346_);
v___x_5348_ = v___x_5339_;
goto v_reusejp_5347_;
}
else
{
lean_object* v_reuseFailAlloc_5349_; 
v_reuseFailAlloc_5349_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5349_, 0, v___x_5346_);
v___x_5348_ = v_reuseFailAlloc_5349_;
goto v_reusejp_5347_;
}
v_reusejp_5347_:
{
return v___x_5348_;
}
}
}
}
else
{
lean_object* v_a_5352_; lean_object* v___x_5354_; uint8_t v_isShared_5355_; uint8_t v_isSharedCheck_5470_; 
lean_del_object(v___x_5339_);
v_a_5352_ = lean_ctor_get(v_a_5337_, 0);
v_isSharedCheck_5470_ = !lean_is_exclusive(v_a_5337_);
if (v_isSharedCheck_5470_ == 0)
{
v___x_5354_ = v_a_5337_;
v_isShared_5355_ = v_isSharedCheck_5470_;
goto v_resetjp_5353_;
}
else
{
lean_inc(v_a_5352_);
lean_dec(v_a_5337_);
v___x_5354_ = lean_box(0);
v_isShared_5355_ = v_isSharedCheck_5470_;
goto v_resetjp_5353_;
}
v_resetjp_5353_:
{
lean_object* v___x_5356_; uint8_t v___x_5357_; 
v___x_5356_ = lean_array_get_size(v_a_5352_);
v___x_5357_ = lean_nat_dec_eq(v___x_5356_, v___x_4546_);
if (v___x_5357_ == 0)
{
lean_object* v___x_5358_; lean_object* v___x_5359_; size_t v_sz_5360_; lean_object* v___x_5361_; lean_object* v___x_5362_; lean_object* v___x_5363_; 
v___x_5358_ = lean_unsigned_to_nat(1u);
v___x_5359_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__22));
v_sz_5360_ = lean_array_size(v_a_5352_);
lean_inc(v_a_5352_);
v___x_5361_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__51(v_sz_5360_, v___x_4658_, v_a_5352_);
v___x_5362_ = l_Array_append___redArg(v___x_5359_, v___x_5361_);
lean_dec_ref(v___x_5361_);
lean_inc_ref(v_ctx_4525_);
v___x_5363_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_4525_, v___x_5362_);
lean_dec_ref(v___x_5362_);
if (lean_obj_tag(v___x_5363_) == 0)
{
lean_object* v_a_5364_; lean_object* v_fst_5365_; lean_object* v_snd_5366_; lean_object* v___x_5368_; uint8_t v_isShared_5369_; uint8_t v_isSharedCheck_5461_; 
v_a_5364_ = lean_ctor_get(v___x_5363_, 0);
lean_inc(v_a_5364_);
lean_dec_ref_known(v___x_5363_, 1);
v_fst_5365_ = lean_ctor_get(v_a_5364_, 0);
v_snd_5366_ = lean_ctor_get(v_a_5364_, 1);
v_isSharedCheck_5461_ = !lean_is_exclusive(v_a_5364_);
if (v_isSharedCheck_5461_ == 0)
{
v___x_5368_ = v_a_5364_;
v_isShared_5369_ = v_isSharedCheck_5461_;
goto v_resetjp_5367_;
}
else
{
lean_inc(v_snd_5366_);
lean_inc(v_fst_5365_);
lean_dec(v_a_5364_);
v___x_5368_ = lean_box(0);
v_isShared_5369_ = v_isSharedCheck_5461_;
goto v_resetjp_5367_;
}
v_resetjp_5367_:
{
uint32_t v___x_5370_; uint32_t v___x_5371_; uint8_t v___x_5372_; 
v___x_5370_ = 0;
v___x_5371_ = lean_unbox_uint32(v_fst_5365_);
lean_dec(v_fst_5365_);
v___x_5372_ = lean_uint32_dec_eq(v___x_5371_, v___x_5370_);
if (v___x_5372_ == 0)
{
uint8_t v___x_5373_; 
v___x_5373_ = lean_nat_dec_eq(v___x_5356_, v___x_5358_);
if (v___x_5373_ == 0)
{
lean_object* v___x_5375_; 
lean_dec(v_snd_5366_);
lean_del_object(v___x_5354_);
if (v_isShared_5369_ == 0)
{
lean_ctor_set(v___x_5368_, 1, v_verified_4989_);
lean_ctor_set(v___x_5368_, 0, v_modules_4677_);
v___x_5375_ = v___x_5368_;
goto v_reusejp_5374_;
}
else
{
lean_object* v_reuseFailAlloc_5404_; 
v_reuseFailAlloc_5404_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5404_, 0, v_modules_4677_);
lean_ctor_set(v_reuseFailAlloc_5404_, 1, v_verified_4989_);
v___x_5375_ = v_reuseFailAlloc_5404_;
goto v_reusejp_5374_;
}
v_reusejp_5374_:
{
lean_object* v___x_5376_; 
lean_inc_ref(v_ctx_4525_);
v___x_5376_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52(v_ctx_4525_, v_a_5352_, v_sz_5360_, v___x_4658_, v___x_5375_);
lean_dec(v_a_5352_);
if (lean_obj_tag(v___x_5376_) == 0)
{
lean_object* v_a_5377_; lean_object* v___x_5379_; uint8_t v_isShared_5380_; uint8_t v_isSharedCheck_5395_; 
v_a_5377_ = lean_ctor_get(v___x_5376_, 0);
v_isSharedCheck_5395_ = !lean_is_exclusive(v___x_5376_);
if (v_isSharedCheck_5395_ == 0)
{
v___x_5379_ = v___x_5376_;
v_isShared_5380_ = v_isSharedCheck_5395_;
goto v_resetjp_5378_;
}
else
{
lean_inc(v_a_5377_);
lean_dec(v___x_5376_);
v___x_5379_ = lean_box(0);
v_isShared_5380_ = v_isSharedCheck_5395_;
goto v_resetjp_5378_;
}
v_resetjp_5378_:
{
if (lean_obj_tag(v_a_5377_) == 0)
{
lean_object* v_a_5381_; lean_object* v___x_5383_; uint8_t v_isShared_5384_; uint8_t v_isSharedCheck_5391_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5381_ = lean_ctor_get(v_a_5377_, 0);
v_isSharedCheck_5391_ = !lean_is_exclusive(v_a_5377_);
if (v_isSharedCheck_5391_ == 0)
{
v___x_5383_ = v_a_5377_;
v_isShared_5384_ = v_isSharedCheck_5391_;
goto v_resetjp_5382_;
}
else
{
lean_inc(v_a_5381_);
lean_dec(v_a_5377_);
v___x_5383_ = lean_box(0);
v_isShared_5384_ = v_isSharedCheck_5391_;
goto v_resetjp_5382_;
}
v_resetjp_5382_:
{
lean_object* v___x_5386_; 
if (v_isShared_5384_ == 0)
{
v___x_5386_ = v___x_5383_;
goto v_reusejp_5385_;
}
else
{
lean_object* v_reuseFailAlloc_5390_; 
v_reuseFailAlloc_5390_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5390_, 0, v_a_5381_);
v___x_5386_ = v_reuseFailAlloc_5390_;
goto v_reusejp_5385_;
}
v_reusejp_5385_:
{
lean_object* v___x_5388_; 
if (v_isShared_5380_ == 0)
{
lean_ctor_set(v___x_5379_, 0, v___x_5386_);
v___x_5388_ = v___x_5379_;
goto v_reusejp_5387_;
}
else
{
lean_object* v_reuseFailAlloc_5389_; 
v_reuseFailAlloc_5389_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5389_, 0, v___x_5386_);
v___x_5388_ = v_reuseFailAlloc_5389_;
goto v_reusejp_5387_;
}
v_reusejp_5387_:
{
return v___x_5388_;
}
}
}
}
else
{
lean_object* v_a_5392_; lean_object* v_fst_5393_; lean_object* v_snd_5394_; 
lean_del_object(v___x_5379_);
v_a_5392_ = lean_ctor_get(v_a_5377_, 0);
lean_inc(v_a_5392_);
lean_dec_ref_known(v_a_5377_, 1);
v_fst_5393_ = lean_ctor_get(v_a_5392_, 0);
lean_inc(v_fst_5393_);
v_snd_5394_ = lean_ctor_get(v_a_5392_, 1);
lean_inc(v_snd_5394_);
lean_dec(v_a_5392_);
v_built_5324_ = v_fst_5393_;
v_verified_5325_ = v_snd_5394_;
goto v___jp_5323_;
}
}
}
else
{
lean_object* v_a_5396_; lean_object* v___x_5398_; uint8_t v_isShared_5399_; uint8_t v_isSharedCheck_5403_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5396_ = lean_ctor_get(v___x_5376_, 0);
v_isSharedCheck_5403_ = !lean_is_exclusive(v___x_5376_);
if (v_isSharedCheck_5403_ == 0)
{
v___x_5398_ = v___x_5376_;
v_isShared_5399_ = v_isSharedCheck_5403_;
goto v_resetjp_5397_;
}
else
{
lean_inc(v_a_5396_);
lean_dec(v___x_5376_);
v___x_5398_ = lean_box(0);
v_isShared_5399_ = v_isSharedCheck_5403_;
goto v_resetjp_5397_;
}
v_resetjp_5397_:
{
lean_object* v___x_5401_; 
if (v_isShared_5399_ == 0)
{
v___x_5401_ = v___x_5398_;
goto v_reusejp_5400_;
}
else
{
lean_object* v_reuseFailAlloc_5402_; 
v_reuseFailAlloc_5402_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5402_, 0, v_a_5396_);
v___x_5401_ = v_reuseFailAlloc_5402_;
goto v_reusejp_5400_;
}
v_reusejp_5400_:
{
return v___x_5401_;
}
}
}
}
}
else
{
lean_object* v___x_5405_; lean_object* v___x_5406_; 
lean_del_object(v___x_5368_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v___x_5405_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(v_snd_5366_);
lean_dec(v_snd_5366_);
v___x_5406_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_5405_);
if (lean_obj_tag(v___x_5406_) == 0)
{
lean_object* v___x_5408_; uint8_t v_isShared_5409_; uint8_t v_isSharedCheck_5420_; 
v_isSharedCheck_5420_ = !lean_is_exclusive(v___x_5406_);
if (v_isSharedCheck_5420_ == 0)
{
lean_object* v_unused_5421_; 
v_unused_5421_ = lean_ctor_get(v___x_5406_, 0);
lean_dec(v_unused_5421_);
v___x_5408_ = v___x_5406_;
v_isShared_5409_ = v_isSharedCheck_5420_;
goto v_resetjp_5407_;
}
else
{
lean_dec(v___x_5406_);
v___x_5408_ = lean_box(0);
v_isShared_5409_ = v_isSharedCheck_5420_;
goto v_resetjp_5407_;
}
v_resetjp_5407_:
{
lean_object* v___x_5410_; lean_object* v___x_5411_; lean_object* v___x_5412_; lean_object* v___x_5413_; lean_object* v___x_5415_; 
v___x_5410_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__52___closed__0));
v___x_5411_ = lean_array_get(v___x_4539_, v_a_5352_, v___x_4546_);
lean_dec(v_a_5352_);
v___x_5412_ = lean_string_append(v___x_5410_, v___x_5411_);
lean_dec(v___x_5411_);
v___x_5413_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_5412_, v___x_4539_);
if (v_isShared_5355_ == 0)
{
lean_ctor_set_tag(v___x_5354_, 0);
lean_ctor_set(v___x_5354_, 0, v___x_5413_);
v___x_5415_ = v___x_5354_;
goto v_reusejp_5414_;
}
else
{
lean_object* v_reuseFailAlloc_5419_; 
v_reuseFailAlloc_5419_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5419_, 0, v___x_5413_);
v___x_5415_ = v_reuseFailAlloc_5419_;
goto v_reusejp_5414_;
}
v_reusejp_5414_:
{
lean_object* v___x_5417_; 
if (v_isShared_5409_ == 0)
{
lean_ctor_set(v___x_5408_, 0, v___x_5415_);
v___x_5417_ = v___x_5408_;
goto v_reusejp_5416_;
}
else
{
lean_object* v_reuseFailAlloc_5418_; 
v_reuseFailAlloc_5418_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5418_, 0, v___x_5415_);
v___x_5417_ = v_reuseFailAlloc_5418_;
goto v_reusejp_5416_;
}
v_reusejp_5416_:
{
return v___x_5417_;
}
}
}
}
else
{
lean_object* v_a_5422_; lean_object* v___x_5424_; uint8_t v_isShared_5425_; uint8_t v_isSharedCheck_5429_; 
lean_del_object(v___x_5354_);
lean_dec(v_a_5352_);
v_a_5422_ = lean_ctor_get(v___x_5406_, 0);
v_isSharedCheck_5429_ = !lean_is_exclusive(v___x_5406_);
if (v_isSharedCheck_5429_ == 0)
{
v___x_5424_ = v___x_5406_;
v_isShared_5425_ = v_isSharedCheck_5429_;
goto v_resetjp_5423_;
}
else
{
lean_inc(v_a_5422_);
lean_dec(v___x_5406_);
v___x_5424_ = lean_box(0);
v_isShared_5425_ = v_isSharedCheck_5429_;
goto v_resetjp_5423_;
}
v_resetjp_5423_:
{
lean_object* v___x_5427_; 
if (v_isShared_5425_ == 0)
{
v___x_5427_ = v___x_5424_;
goto v_reusejp_5426_;
}
else
{
lean_object* v_reuseFailAlloc_5428_; 
v_reuseFailAlloc_5428_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5428_, 0, v_a_5422_);
v___x_5427_ = v_reuseFailAlloc_5428_;
goto v_reusejp_5426_;
}
v_reusejp_5426_:
{
return v___x_5427_;
}
}
}
}
}
else
{
lean_object* v___x_5431_; 
lean_dec(v_snd_5366_);
lean_del_object(v___x_5354_);
if (v_isShared_5369_ == 0)
{
lean_ctor_set(v___x_5368_, 1, v_verified_4989_);
lean_ctor_set(v___x_5368_, 0, v_modules_4677_);
v___x_5431_ = v___x_5368_;
goto v_reusejp_5430_;
}
else
{
lean_object* v_reuseFailAlloc_5460_; 
v_reuseFailAlloc_5460_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5460_, 0, v_modules_4677_);
lean_ctor_set(v_reuseFailAlloc_5460_, 1, v_verified_4989_);
v___x_5431_ = v_reuseFailAlloc_5460_;
goto v_reusejp_5430_;
}
v_reusejp_5430_:
{
lean_object* v___x_5432_; 
v___x_5432_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__53(v_a_5352_, v_sz_5360_, v___x_4658_, v___x_5431_);
lean_dec(v_a_5352_);
if (lean_obj_tag(v___x_5432_) == 0)
{
lean_object* v_a_5433_; lean_object* v___x_5435_; uint8_t v_isShared_5436_; uint8_t v_isSharedCheck_5451_; 
v_a_5433_ = lean_ctor_get(v___x_5432_, 0);
v_isSharedCheck_5451_ = !lean_is_exclusive(v___x_5432_);
if (v_isSharedCheck_5451_ == 0)
{
v___x_5435_ = v___x_5432_;
v_isShared_5436_ = v_isSharedCheck_5451_;
goto v_resetjp_5434_;
}
else
{
lean_inc(v_a_5433_);
lean_dec(v___x_5432_);
v___x_5435_ = lean_box(0);
v_isShared_5436_ = v_isSharedCheck_5451_;
goto v_resetjp_5434_;
}
v_resetjp_5434_:
{
if (lean_obj_tag(v_a_5433_) == 0)
{
lean_object* v_a_5437_; lean_object* v___x_5439_; uint8_t v_isShared_5440_; uint8_t v_isSharedCheck_5447_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5437_ = lean_ctor_get(v_a_5433_, 0);
v_isSharedCheck_5447_ = !lean_is_exclusive(v_a_5433_);
if (v_isSharedCheck_5447_ == 0)
{
v___x_5439_ = v_a_5433_;
v_isShared_5440_ = v_isSharedCheck_5447_;
goto v_resetjp_5438_;
}
else
{
lean_inc(v_a_5437_);
lean_dec(v_a_5433_);
v___x_5439_ = lean_box(0);
v_isShared_5440_ = v_isSharedCheck_5447_;
goto v_resetjp_5438_;
}
v_resetjp_5438_:
{
lean_object* v___x_5442_; 
if (v_isShared_5440_ == 0)
{
v___x_5442_ = v___x_5439_;
goto v_reusejp_5441_;
}
else
{
lean_object* v_reuseFailAlloc_5446_; 
v_reuseFailAlloc_5446_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5446_, 0, v_a_5437_);
v___x_5442_ = v_reuseFailAlloc_5446_;
goto v_reusejp_5441_;
}
v_reusejp_5441_:
{
lean_object* v___x_5444_; 
if (v_isShared_5436_ == 0)
{
lean_ctor_set(v___x_5435_, 0, v___x_5442_);
v___x_5444_ = v___x_5435_;
goto v_reusejp_5443_;
}
else
{
lean_object* v_reuseFailAlloc_5445_; 
v_reuseFailAlloc_5445_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5445_, 0, v___x_5442_);
v___x_5444_ = v_reuseFailAlloc_5445_;
goto v_reusejp_5443_;
}
v_reusejp_5443_:
{
return v___x_5444_;
}
}
}
}
else
{
lean_object* v_a_5448_; lean_object* v_fst_5449_; lean_object* v_snd_5450_; 
lean_del_object(v___x_5435_);
v_a_5448_ = lean_ctor_get(v_a_5433_, 0);
lean_inc(v_a_5448_);
lean_dec_ref_known(v_a_5433_, 1);
v_fst_5449_ = lean_ctor_get(v_a_5448_, 0);
lean_inc(v_fst_5449_);
v_snd_5450_ = lean_ctor_get(v_a_5448_, 1);
lean_inc(v_snd_5450_);
lean_dec(v_a_5448_);
v_built_5324_ = v_fst_5449_;
v_verified_5325_ = v_snd_5450_;
goto v___jp_5323_;
}
}
}
else
{
lean_object* v_a_5452_; lean_object* v___x_5454_; uint8_t v_isShared_5455_; uint8_t v_isSharedCheck_5459_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5452_ = lean_ctor_get(v___x_5432_, 0);
v_isSharedCheck_5459_ = !lean_is_exclusive(v___x_5432_);
if (v_isSharedCheck_5459_ == 0)
{
v___x_5454_ = v___x_5432_;
v_isShared_5455_ = v_isSharedCheck_5459_;
goto v_resetjp_5453_;
}
else
{
lean_inc(v_a_5452_);
lean_dec(v___x_5432_);
v___x_5454_ = lean_box(0);
v_isShared_5455_ = v_isSharedCheck_5459_;
goto v_resetjp_5453_;
}
v_resetjp_5453_:
{
lean_object* v___x_5457_; 
if (v_isShared_5455_ == 0)
{
v___x_5457_ = v___x_5454_;
goto v_reusejp_5456_;
}
else
{
lean_object* v_reuseFailAlloc_5458_; 
v_reuseFailAlloc_5458_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5458_, 0, v_a_5452_);
v___x_5457_ = v_reuseFailAlloc_5458_;
goto v_reusejp_5456_;
}
v_reusejp_5456_:
{
return v___x_5457_;
}
}
}
}
}
}
}
else
{
lean_object* v_a_5462_; lean_object* v___x_5464_; uint8_t v_isShared_5465_; uint8_t v_isSharedCheck_5469_; 
lean_del_object(v___x_5354_);
lean_dec(v_a_5352_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5462_ = lean_ctor_get(v___x_5363_, 0);
v_isSharedCheck_5469_ = !lean_is_exclusive(v___x_5363_);
if (v_isSharedCheck_5469_ == 0)
{
v___x_5464_ = v___x_5363_;
v_isShared_5465_ = v_isSharedCheck_5469_;
goto v_resetjp_5463_;
}
else
{
lean_inc(v_a_5462_);
lean_dec(v___x_5363_);
v___x_5464_ = lean_box(0);
v_isShared_5465_ = v_isSharedCheck_5469_;
goto v_resetjp_5463_;
}
v_resetjp_5463_:
{
lean_object* v___x_5467_; 
if (v_isShared_5465_ == 0)
{
v___x_5467_ = v___x_5464_;
goto v_reusejp_5466_;
}
else
{
lean_object* v_reuseFailAlloc_5468_; 
v_reuseFailAlloc_5468_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5468_, 0, v_a_5462_);
v___x_5467_ = v_reuseFailAlloc_5468_;
goto v_reusejp_5466_;
}
v_reusejp_5466_:
{
return v___x_5467_;
}
}
}
}
else
{
lean_del_object(v___x_5354_);
lean_dec(v_a_5352_);
v_built_5324_ = v_modules_4677_;
v_verified_5325_ = v_verified_4989_;
goto v___jp_5323_;
}
}
}
}
}
else
{
lean_object* v_a_5472_; lean_object* v___x_5474_; uint8_t v_isShared_5475_; uint8_t v_isSharedCheck_5479_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5472_ = lean_ctor_get(v___x_5336_, 0);
v_isSharedCheck_5479_ = !lean_is_exclusive(v___x_5336_);
if (v_isSharedCheck_5479_ == 0)
{
v___x_5474_ = v___x_5336_;
v_isShared_5475_ = v_isSharedCheck_5479_;
goto v_resetjp_5473_;
}
else
{
lean_inc(v_a_5472_);
lean_dec(v___x_5336_);
v___x_5474_ = lean_box(0);
v_isShared_5475_ = v_isSharedCheck_5479_;
goto v_resetjp_5473_;
}
v_resetjp_5473_:
{
lean_object* v___x_5477_; 
if (v_isShared_5475_ == 0)
{
v___x_5477_ = v___x_5474_;
goto v_reusejp_5476_;
}
else
{
lean_object* v_reuseFailAlloc_5478_; 
v_reuseFailAlloc_5478_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5478_, 0, v_a_5472_);
v___x_5477_ = v_reuseFailAlloc_5478_;
goto v_reusejp_5476_;
}
v_reusejp_5476_:
{
return v___x_5477_;
}
}
}
v___jp_4728_:
{
lean_object* v___x_4735_; lean_object* v___x_4737_; 
v___x_4735_ = lean_box_uint32(v___y_4730_);
lean_inc_ref(v___y_4729_);
if (v_isShared_4727_ == 0)
{
lean_ctor_set(v___x_4726_, 1, v___y_4729_);
lean_ctor_set(v___x_4726_, 0, v___x_4735_);
v___x_4737_ = v___x_4726_;
goto v_reusejp_4736_;
}
else
{
lean_object* v_reuseFailAlloc_4810_; 
v_reuseFailAlloc_4810_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4810_, 0, v___x_4735_);
lean_ctor_set(v_reuseFailAlloc_4810_, 1, v___y_4729_);
v___x_4737_ = v_reuseFailAlloc_4810_;
goto v_reusejp_4736_;
}
v_reusejp_4736_:
{
lean_object* v___x_4739_; 
lean_inc_ref(v___y_4731_);
if (v_isShared_4707_ == 0)
{
lean_ctor_set(v___x_4706_, 1, v___x_4737_);
lean_ctor_set(v___x_4706_, 0, v___y_4731_);
v___x_4739_ = v___x_4706_;
goto v_reusejp_4738_;
}
else
{
lean_object* v_reuseFailAlloc_4809_; 
v_reuseFailAlloc_4809_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4809_, 0, v___y_4731_);
lean_ctor_set(v_reuseFailAlloc_4809_, 1, v___x_4737_);
v___x_4739_ = v_reuseFailAlloc_4809_;
goto v_reusejp_4738_;
}
v_reusejp_4738_:
{
size_t v_sz_4740_; lean_object* v___x_4741_; 
v_sz_4740_ = lean_array_size(v___y_4734_);
v___x_4741_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__31(v___y_4733_, v___x_4683_, v_fst_4724_, v_require_4529_, v___y_4732_, v_root_4567_, v___y_4734_, v_sz_4740_, v___x_4658_, v___x_4739_);
lean_dec_ref(v___y_4734_);
lean_dec_ref(v___y_4732_);
lean_dec(v_fst_4724_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___y_4733_);
if (lean_obj_tag(v___x_4741_) == 0)
{
lean_object* v_a_4742_; lean_object* v___x_4744_; uint8_t v_isShared_4745_; uint8_t v_isSharedCheck_4800_; 
v_a_4742_ = lean_ctor_get(v___x_4741_, 0);
v_isSharedCheck_4800_ = !lean_is_exclusive(v___x_4741_);
if (v_isSharedCheck_4800_ == 0)
{
v___x_4744_ = v___x_4741_;
v_isShared_4745_ = v_isSharedCheck_4800_;
goto v_resetjp_4743_;
}
else
{
lean_inc(v_a_4742_);
lean_dec(v___x_4741_);
v___x_4744_ = lean_box(0);
v_isShared_4745_ = v_isSharedCheck_4800_;
goto v_resetjp_4743_;
}
v_resetjp_4743_:
{
if (lean_obj_tag(v_a_4742_) == 0)
{
lean_object* v_a_4746_; lean_object* v___x_4748_; uint8_t v_isShared_4749_; uint8_t v_isSharedCheck_4756_; 
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4746_ = lean_ctor_get(v_a_4742_, 0);
v_isSharedCheck_4756_ = !lean_is_exclusive(v_a_4742_);
if (v_isSharedCheck_4756_ == 0)
{
v___x_4748_ = v_a_4742_;
v_isShared_4749_ = v_isSharedCheck_4756_;
goto v_resetjp_4747_;
}
else
{
lean_inc(v_a_4746_);
lean_dec(v_a_4742_);
v___x_4748_ = lean_box(0);
v_isShared_4749_ = v_isSharedCheck_4756_;
goto v_resetjp_4747_;
}
v_resetjp_4747_:
{
lean_object* v___x_4751_; 
if (v_isShared_4749_ == 0)
{
v___x_4751_ = v___x_4748_;
goto v_reusejp_4750_;
}
else
{
lean_object* v_reuseFailAlloc_4755_; 
v_reuseFailAlloc_4755_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4755_, 0, v_a_4746_);
v___x_4751_ = v_reuseFailAlloc_4755_;
goto v_reusejp_4750_;
}
v_reusejp_4750_:
{
lean_object* v___x_4753_; 
if (v_isShared_4745_ == 0)
{
lean_ctor_set(v___x_4744_, 0, v___x_4751_);
v___x_4753_ = v___x_4744_;
goto v_reusejp_4752_;
}
else
{
lean_object* v_reuseFailAlloc_4754_; 
v_reuseFailAlloc_4754_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4754_, 0, v___x_4751_);
v___x_4753_ = v_reuseFailAlloc_4754_;
goto v_reusejp_4752_;
}
v_reusejp_4752_:
{
return v___x_4753_;
}
}
}
}
else
{
lean_object* v_a_4757_; lean_object* v_snd_4758_; lean_object* v_fst_4759_; lean_object* v_fst_4760_; lean_object* v_snd_4761_; size_t v_sz_4762_; lean_object* v___x_4763_; 
lean_del_object(v___x_4744_);
v_a_4757_ = lean_ctor_get(v_a_4742_, 0);
lean_inc(v_a_4757_);
lean_dec_ref_known(v_a_4742_, 1);
v_snd_4758_ = lean_ctor_get(v_a_4757_, 1);
lean_inc(v_snd_4758_);
v_fst_4759_ = lean_ctor_get(v_a_4757_, 0);
lean_inc(v_fst_4759_);
lean_dec(v_a_4757_);
v_fst_4760_ = lean_ctor_get(v_snd_4758_, 0);
lean_inc(v_fst_4760_);
v_snd_4761_ = lean_ctor_get(v_snd_4758_, 1);
lean_inc(v_snd_4761_);
lean_dec(v_snd_4758_);
v_sz_4762_ = lean_array_size(v_snd_4761_);
v___x_4763_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__32(v_snd_4761_, v_sz_4762_, v___x_4658_, v___x_4651_);
lean_dec(v_snd_4761_);
if (lean_obj_tag(v___x_4763_) == 0)
{
lean_object* v_a_4764_; lean_object* v___x_4766_; uint8_t v_isShared_4767_; uint8_t v_isSharedCheck_4791_; 
v_a_4764_ = lean_ctor_get(v___x_4763_, 0);
v_isSharedCheck_4791_ = !lean_is_exclusive(v___x_4763_);
if (v_isSharedCheck_4791_ == 0)
{
v___x_4766_ = v___x_4763_;
v_isShared_4767_ = v_isSharedCheck_4791_;
goto v_resetjp_4765_;
}
else
{
lean_inc(v_a_4764_);
lean_dec(v___x_4763_);
v___x_4766_ = lean_box(0);
v_isShared_4767_ = v_isSharedCheck_4791_;
goto v_resetjp_4765_;
}
v_resetjp_4765_:
{
if (lean_obj_tag(v_a_4764_) == 0)
{
lean_object* v_a_4768_; lean_object* v___x_4770_; uint8_t v_isShared_4771_; uint8_t v_isSharedCheck_4778_; 
lean_dec(v_fst_4760_);
lean_dec(v_fst_4759_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4768_ = lean_ctor_get(v_a_4764_, 0);
v_isSharedCheck_4778_ = !lean_is_exclusive(v_a_4764_);
if (v_isSharedCheck_4778_ == 0)
{
v___x_4770_ = v_a_4764_;
v_isShared_4771_ = v_isSharedCheck_4778_;
goto v_resetjp_4769_;
}
else
{
lean_inc(v_a_4768_);
lean_dec(v_a_4764_);
v___x_4770_ = lean_box(0);
v_isShared_4771_ = v_isSharedCheck_4778_;
goto v_resetjp_4769_;
}
v_resetjp_4769_:
{
lean_object* v___x_4773_; 
if (v_isShared_4771_ == 0)
{
v___x_4773_ = v___x_4770_;
goto v_reusejp_4772_;
}
else
{
lean_object* v_reuseFailAlloc_4777_; 
v_reuseFailAlloc_4777_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4777_, 0, v_a_4768_);
v___x_4773_ = v_reuseFailAlloc_4777_;
goto v_reusejp_4772_;
}
v_reusejp_4772_:
{
lean_object* v___x_4775_; 
if (v_isShared_4767_ == 0)
{
lean_ctor_set(v___x_4766_, 0, v___x_4773_);
v___x_4775_ = v___x_4766_;
goto v_reusejp_4774_;
}
else
{
lean_object* v_reuseFailAlloc_4776_; 
v_reuseFailAlloc_4776_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4776_, 0, v___x_4773_);
v___x_4775_ = v_reuseFailAlloc_4776_;
goto v_reusejp_4774_;
}
v_reusejp_4774_:
{
return v___x_4775_;
}
}
}
}
else
{
uint32_t v___x_4779_; uint8_t v___x_4780_; 
lean_dec_ref_known(v_a_4764_, 1);
lean_del_object(v___x_4766_);
v___x_4779_ = lean_unbox_uint32(v_fst_4760_);
v___x_4780_ = lean_uint32_dec_eq(v___x_4779_, v___y_4730_);
if (v___x_4780_ == 0)
{
lean_object* v___x_4781_; lean_object* v___x_4782_; 
v___x_4781_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__4));
v___x_4782_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_4781_);
if (lean_obj_tag(v___x_4782_) == 0)
{
lean_dec_ref_known(v___x_4782_, 1);
v___y_4592_ = v_fst_4759_;
v___y_4593_ = v_fst_4760_;
goto v___jp_4591_;
}
else
{
lean_object* v_a_4783_; lean_object* v___x_4785_; uint8_t v_isShared_4786_; uint8_t v_isSharedCheck_4790_; 
lean_dec(v_fst_4760_);
lean_dec(v_fst_4759_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4783_ = lean_ctor_get(v___x_4782_, 0);
v_isSharedCheck_4790_ = !lean_is_exclusive(v___x_4782_);
if (v_isSharedCheck_4790_ == 0)
{
v___x_4785_ = v___x_4782_;
v_isShared_4786_ = v_isSharedCheck_4790_;
goto v_resetjp_4784_;
}
else
{
lean_inc(v_a_4783_);
lean_dec(v___x_4782_);
v___x_4785_ = lean_box(0);
v_isShared_4786_ = v_isSharedCheck_4790_;
goto v_resetjp_4784_;
}
v_resetjp_4784_:
{
lean_object* v___x_4788_; 
if (v_isShared_4786_ == 0)
{
v___x_4788_ = v___x_4785_;
goto v_reusejp_4787_;
}
else
{
lean_object* v_reuseFailAlloc_4789_; 
v_reuseFailAlloc_4789_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4789_, 0, v_a_4783_);
v___x_4788_ = v_reuseFailAlloc_4789_;
goto v_reusejp_4787_;
}
v_reusejp_4787_:
{
return v___x_4788_;
}
}
}
}
else
{
v___y_4592_ = v_fst_4759_;
v___y_4593_ = v_fst_4760_;
goto v___jp_4591_;
}
}
}
}
else
{
lean_object* v_a_4792_; lean_object* v___x_4794_; uint8_t v_isShared_4795_; uint8_t v_isSharedCheck_4799_; 
lean_dec(v_fst_4760_);
lean_dec(v_fst_4759_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4792_ = lean_ctor_get(v___x_4763_, 0);
v_isSharedCheck_4799_ = !lean_is_exclusive(v___x_4763_);
if (v_isSharedCheck_4799_ == 0)
{
v___x_4794_ = v___x_4763_;
v_isShared_4795_ = v_isSharedCheck_4799_;
goto v_resetjp_4793_;
}
else
{
lean_inc(v_a_4792_);
lean_dec(v___x_4763_);
v___x_4794_ = lean_box(0);
v_isShared_4795_ = v_isSharedCheck_4799_;
goto v_resetjp_4793_;
}
v_resetjp_4793_:
{
lean_object* v___x_4797_; 
if (v_isShared_4795_ == 0)
{
v___x_4797_ = v___x_4794_;
goto v_reusejp_4796_;
}
else
{
lean_object* v_reuseFailAlloc_4798_; 
v_reuseFailAlloc_4798_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4798_, 0, v_a_4792_);
v___x_4797_ = v_reuseFailAlloc_4798_;
goto v_reusejp_4796_;
}
v_reusejp_4796_:
{
return v___x_4797_;
}
}
}
}
}
}
else
{
lean_object* v_a_4801_; lean_object* v___x_4803_; uint8_t v_isShared_4804_; uint8_t v_isSharedCheck_4808_; 
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4801_ = lean_ctor_get(v___x_4741_, 0);
v_isSharedCheck_4808_ = !lean_is_exclusive(v___x_4741_);
if (v_isSharedCheck_4808_ == 0)
{
v___x_4803_ = v___x_4741_;
v_isShared_4804_ = v_isSharedCheck_4808_;
goto v_resetjp_4802_;
}
else
{
lean_inc(v_a_4801_);
lean_dec(v___x_4741_);
v___x_4803_ = lean_box(0);
v_isShared_4804_ = v_isSharedCheck_4808_;
goto v_resetjp_4802_;
}
v_resetjp_4802_:
{
lean_object* v___x_4806_; 
if (v_isShared_4804_ == 0)
{
v___x_4806_ = v___x_4803_;
goto v_reusejp_4805_;
}
else
{
lean_object* v_reuseFailAlloc_4807_; 
v_reuseFailAlloc_4807_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4807_, 0, v_a_4801_);
v___x_4806_ = v_reuseFailAlloc_4807_;
goto v_reusejp_4805_;
}
v_reusejp_4805_:
{
return v___x_4806_;
}
}
}
}
}
}
v___jp_4811_:
{
lean_object* v___x_4819_; 
lean_inc_ref(v_functions_4544_);
v___x_4819_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__9___redArg(v___x_4545_, v_functions_4544_, v___y_4812_, v___y_4818_);
lean_dec(v___y_4818_);
v___y_4729_ = v___y_4814_;
v___y_4730_ = v___y_4813_;
v___y_4731_ = v___y_4815_;
v___y_4732_ = v___y_4817_;
v___y_4733_ = v___y_4816_;
v___y_4734_ = v___x_4819_;
goto v___jp_4728_;
}
v___jp_4820_:
{
uint8_t v___x_4828_; 
v___x_4828_ = lean_nat_dec_le(v___y_4827_, v___y_4824_);
if (v___x_4828_ == 0)
{
lean_dec(v___y_4824_);
lean_inc(v___y_4827_);
v___y_4812_ = v___y_4827_;
v___y_4813_ = v___y_4822_;
v___y_4814_ = v___y_4821_;
v___y_4815_ = v___y_4823_;
v___y_4816_ = v___y_4826_;
v___y_4817_ = v___y_4825_;
v___y_4818_ = v___y_4827_;
goto v___jp_4811_;
}
else
{
v___y_4812_ = v___y_4827_;
v___y_4813_ = v___y_4822_;
v___y_4814_ = v___y_4821_;
v___y_4815_ = v___y_4823_;
v___y_4816_ = v___y_4826_;
v___y_4817_ = v___y_4825_;
v___y_4818_ = v___y_4824_;
goto v___jp_4811_;
}
}
v___jp_4829_:
{
lean_object* v_entries_4832_; uint32_t v_code_4833_; 
v_entries_4832_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mergeFunctions___closed__0));
v_code_4833_ = 0;
if (v_foreign_4547_ == 0)
{
lean_object* v___x_4834_; lean_object* v___x_4835_; uint8_t v___x_4836_; 
v___x_4834_ = lean_unsigned_to_nat(1u);
v___x_4835_ = lean_nat_sub(v___x_4545_, v___x_4834_);
v___x_4836_ = lean_nat_dec_le(v___x_4546_, v___x_4835_);
if (v___x_4836_ == 0)
{
lean_inc(v___x_4835_);
v___y_4821_ = v_entries_4832_;
v___y_4822_ = v_code_4833_;
v___y_4823_ = v_entries_4832_;
v___y_4824_ = v___x_4835_;
v___y_4825_ = v_results_4830_;
v___y_4826_ = v_replaced_4831_;
v___y_4827_ = v___x_4835_;
goto v___jp_4820_;
}
else
{
v___y_4821_ = v_entries_4832_;
v___y_4822_ = v_code_4833_;
v___y_4823_ = v_entries_4832_;
v___y_4824_ = v___x_4835_;
v___y_4825_ = v_results_4830_;
v___y_4826_ = v_replaced_4831_;
v___y_4827_ = v___x_4546_;
goto v___jp_4820_;
}
}
else
{
lean_inc_ref(v_functions_4544_);
v___y_4729_ = v_entries_4832_;
v___y_4730_ = v_code_4833_;
v___y_4731_ = v_entries_4832_;
v___y_4732_ = v_results_4830_;
v___y_4733_ = v_replaced_4831_;
v___y_4734_ = v_functions_4544_;
goto v___jp_4728_;
}
}
v___jp_4837_:
{
lean_object* v_args_4847_; lean_object* v___x_4848_; 
v_args_4847_ = l_Array_append___redArg(v___y_4840_, v___y_4846_);
lean_dec_ref(v___y_4846_);
lean_inc_ref(v_ctx_4525_);
v___x_4848_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35(v_ctx_4525_, v___y_4844_, v___y_4838_, v___x_4658_, v___x_4651_);
if (lean_obj_tag(v___x_4848_) == 0)
{
lean_object* v_a_4849_; lean_object* v___x_4851_; uint8_t v_isShared_4852_; uint8_t v_isSharedCheck_4980_; 
v_a_4849_ = lean_ctor_get(v___x_4848_, 0);
v_isSharedCheck_4980_ = !lean_is_exclusive(v___x_4848_);
if (v_isSharedCheck_4980_ == 0)
{
v___x_4851_ = v___x_4848_;
v_isShared_4852_ = v_isSharedCheck_4980_;
goto v_resetjp_4850_;
}
else
{
lean_inc(v_a_4849_);
lean_dec(v___x_4848_);
v___x_4851_ = lean_box(0);
v_isShared_4852_ = v_isSharedCheck_4980_;
goto v_resetjp_4850_;
}
v_resetjp_4850_:
{
if (lean_obj_tag(v_a_4849_) == 0)
{
lean_object* v_a_4853_; lean_object* v___x_4855_; uint8_t v_isShared_4856_; uint8_t v_isSharedCheck_4863_; 
lean_dec_ref(v_args_4847_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4844_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4853_ = lean_ctor_get(v_a_4849_, 0);
v_isSharedCheck_4863_ = !lean_is_exclusive(v_a_4849_);
if (v_isSharedCheck_4863_ == 0)
{
v___x_4855_ = v_a_4849_;
v_isShared_4856_ = v_isSharedCheck_4863_;
goto v_resetjp_4854_;
}
else
{
lean_inc(v_a_4853_);
lean_dec(v_a_4849_);
v___x_4855_ = lean_box(0);
v_isShared_4856_ = v_isSharedCheck_4863_;
goto v_resetjp_4854_;
}
v_resetjp_4854_:
{
lean_object* v___x_4858_; 
if (v_isShared_4856_ == 0)
{
v___x_4858_ = v___x_4855_;
goto v_reusejp_4857_;
}
else
{
lean_object* v_reuseFailAlloc_4862_; 
v_reuseFailAlloc_4862_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4862_, 0, v_a_4853_);
v___x_4858_ = v_reuseFailAlloc_4862_;
goto v_reusejp_4857_;
}
v_reusejp_4857_:
{
lean_object* v___x_4860_; 
if (v_isShared_4852_ == 0)
{
lean_ctor_set(v___x_4851_, 0, v___x_4858_);
v___x_4860_ = v___x_4851_;
goto v_reusejp_4859_;
}
else
{
lean_object* v_reuseFailAlloc_4861_; 
v_reuseFailAlloc_4861_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4861_, 0, v___x_4858_);
v___x_4860_ = v_reuseFailAlloc_4861_;
goto v_reusejp_4859_;
}
v_reusejp_4859_:
{
return v___x_4860_;
}
}
}
}
else
{
lean_object* v___x_4864_; lean_object* v___x_4866_; 
lean_dec_ref_known(v_a_4849_, 1);
lean_del_object(v___x_4851_);
v___x_4864_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__5));
lean_inc_ref(v_workspace_4568_);
if (v_isShared_4656_ == 0)
{
lean_ctor_set(v___x_4655_, 0, v_workspace_4568_);
v___x_4866_ = v___x_4655_;
goto v_reusejp_4865_;
}
else
{
lean_object* v_reuseFailAlloc_4979_; 
v_reuseFailAlloc_4979_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4979_, 0, v_workspace_4568_);
v___x_4866_ = v_reuseFailAlloc_4979_;
goto v_reusejp_4865_;
}
v_reusejp_4865_:
{
lean_object* v___x_4867_; lean_object* v___x_4868_; lean_object* v___x_4869_; lean_object* v___x_4870_; 
v___x_4867_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__6));
lean_inc_ref(v_lake_4570_);
v___x_4868_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_4868_, 0, v___x_4864_);
lean_ctor_set(v___x_4868_, 1, v_lake_4570_);
lean_ctor_set(v___x_4868_, 2, v_args_4847_);
lean_ctor_set(v___x_4868_, 3, v___x_4866_);
lean_ctor_set(v___x_4868_, 4, v___x_4867_);
lean_ctor_set_uint8(v___x_4868_, sizeof(void*)*5, v_grew_4548_);
lean_ctor_set_uint8(v___x_4868_, sizeof(void*)*5 + 1, v_foreign_4547_);
v___x_4869_ = lean_box(0);
v___x_4870_ = l_IO_Process_output(v___x_4868_, v___x_4869_);
if (lean_obj_tag(v___x_4870_) == 0)
{
lean_object* v_a_4871_; lean_object* v___x_4872_; 
v_a_4871_ = lean_ctor_get(v___x_4870_, 0);
lean_inc(v_a_4871_);
lean_dec_ref_known(v___x_4870_, 1);
lean_inc_ref(v_ctx_4525_);
v___x_4872_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__35(v_ctx_4525_, v___y_4844_, v___y_4838_, v___x_4658_, v___x_4651_);
lean_dec_ref(v___y_4844_);
if (lean_obj_tag(v___x_4872_) == 0)
{
lean_object* v_a_4873_; lean_object* v___x_4875_; uint8_t v_isShared_4876_; uint8_t v_isSharedCheck_4962_; 
v_a_4873_ = lean_ctor_get(v___x_4872_, 0);
v_isSharedCheck_4962_ = !lean_is_exclusive(v___x_4872_);
if (v_isSharedCheck_4962_ == 0)
{
v___x_4875_ = v___x_4872_;
v_isShared_4876_ = v_isSharedCheck_4962_;
goto v_resetjp_4874_;
}
else
{
lean_inc(v_a_4873_);
lean_dec(v___x_4872_);
v___x_4875_ = lean_box(0);
v_isShared_4876_ = v_isSharedCheck_4962_;
goto v_resetjp_4874_;
}
v_resetjp_4874_:
{
if (lean_obj_tag(v_a_4873_) == 0)
{
lean_object* v_a_4877_; lean_object* v___x_4879_; uint8_t v_isShared_4880_; uint8_t v_isSharedCheck_4887_; 
lean_dec(v_a_4871_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4877_ = lean_ctor_get(v_a_4873_, 0);
v_isSharedCheck_4887_ = !lean_is_exclusive(v_a_4873_);
if (v_isSharedCheck_4887_ == 0)
{
v___x_4879_ = v_a_4873_;
v_isShared_4880_ = v_isSharedCheck_4887_;
goto v_resetjp_4878_;
}
else
{
lean_inc(v_a_4877_);
lean_dec(v_a_4873_);
v___x_4879_ = lean_box(0);
v_isShared_4880_ = v_isSharedCheck_4887_;
goto v_resetjp_4878_;
}
v_resetjp_4878_:
{
lean_object* v___x_4882_; 
if (v_isShared_4880_ == 0)
{
v___x_4882_ = v___x_4879_;
goto v_reusejp_4881_;
}
else
{
lean_object* v_reuseFailAlloc_4886_; 
v_reuseFailAlloc_4886_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4886_, 0, v_a_4877_);
v___x_4882_ = v_reuseFailAlloc_4886_;
goto v_reusejp_4881_;
}
v_reusejp_4881_:
{
lean_object* v___x_4884_; 
if (v_isShared_4876_ == 0)
{
lean_ctor_set(v___x_4875_, 0, v___x_4882_);
v___x_4884_ = v___x_4875_;
goto v_reusejp_4883_;
}
else
{
lean_object* v_reuseFailAlloc_4885_; 
v_reuseFailAlloc_4885_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4885_, 0, v___x_4882_);
v___x_4884_ = v_reuseFailAlloc_4885_;
goto v_reusejp_4883_;
}
v_reusejp_4883_:
{
return v___x_4884_;
}
}
}
}
else
{
lean_object* v___x_4889_; uint8_t v_isShared_4890_; uint8_t v_isSharedCheck_4960_; 
v_isSharedCheck_4960_ = !lean_is_exclusive(v_a_4873_);
if (v_isSharedCheck_4960_ == 0)
{
lean_object* v_unused_4961_; 
v_unused_4961_ = lean_ctor_get(v_a_4873_, 0);
lean_dec(v_unused_4961_);
v___x_4889_ = v_a_4873_;
v_isShared_4890_ = v_isSharedCheck_4960_;
goto v_resetjp_4888_;
}
else
{
lean_dec(v_a_4873_);
v___x_4889_ = lean_box(0);
v_isShared_4890_ = v_isSharedCheck_4960_;
goto v_resetjp_4888_;
}
v_resetjp_4888_:
{
uint32_t v_exitCode_4891_; lean_object* v_stdout_4892_; lean_object* v_stderr_4893_; uint32_t v___x_4894_; uint8_t v___x_4895_; 
v_exitCode_4891_ = lean_ctor_get_uint32(v_a_4871_, sizeof(void*)*2);
v_stdout_4892_ = lean_ctor_get(v_a_4871_, 0);
lean_inc_ref(v_stdout_4892_);
v_stderr_4893_ = lean_ctor_get(v_a_4871_, 1);
lean_inc_ref(v_stderr_4893_);
lean_dec(v_a_4871_);
v___x_4894_ = 0;
v___x_4895_ = lean_uint32_dec_eq(v_exitCode_4891_, v___x_4894_);
if (v___x_4895_ == 0)
{
lean_object* v___x_4896_; lean_object* v___x_4897_; lean_object* v___x_4898_; lean_object* v___x_4899_; lean_object* v___x_4900_; lean_object* v___x_4901_; lean_object* v___x_4902_; lean_object* v___x_4903_; lean_object* v___x_4905_; 
lean_inc_ref(v_lang_4566_);
lean_dec_ref(v_stdout_4892_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v___x_4896_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__7));
v___x_4897_ = lean_string_append(v___x_4896_, v_lang_4566_);
lean_dec_ref(v_lang_4566_);
v___x_4898_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__8));
v___x_4899_ = lean_string_append(v___x_4897_, v___x_4898_);
v___x_4900_ = lean_uint32_to_nat(v_exitCode_4891_);
v___x_4901_ = l_Nat_reprFast(v___x_4900_);
v___x_4902_ = lean_string_append(v___x_4899_, v___x_4901_);
lean_dec_ref(v___x_4901_);
v___x_4903_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_4902_, v_stderr_4893_);
if (v_isShared_4890_ == 0)
{
lean_ctor_set_tag(v___x_4889_, 0);
lean_ctor_set(v___x_4889_, 0, v___x_4903_);
v___x_4905_ = v___x_4889_;
goto v_reusejp_4904_;
}
else
{
lean_object* v_reuseFailAlloc_4909_; 
v_reuseFailAlloc_4909_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4909_, 0, v___x_4903_);
v___x_4905_ = v_reuseFailAlloc_4909_;
goto v_reusejp_4904_;
}
v_reusejp_4904_:
{
lean_object* v___x_4907_; 
if (v_isShared_4876_ == 0)
{
lean_ctor_set(v___x_4875_, 0, v___x_4905_);
v___x_4907_ = v___x_4875_;
goto v_reusejp_4906_;
}
else
{
lean_object* v_reuseFailAlloc_4908_; 
v_reuseFailAlloc_4908_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4908_, 0, v___x_4905_);
v___x_4907_ = v_reuseFailAlloc_4908_;
goto v_reusejp_4906_;
}
v_reusejp_4906_:
{
return v___x_4907_;
}
}
}
else
{
lean_object* v___x_4910_; 
lean_dec_ref(v_stderr_4893_);
lean_del_object(v___x_4889_);
lean_inc_ref(v_stdout_4892_);
v___x_4910_ = l_Lean_Json_parse(v_stdout_4892_);
if (lean_obj_tag(v___x_4910_) == 0)
{
lean_dec_ref_known(v___x_4910_, 1);
lean_del_object(v___x_4875_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_stdout_4532_ = v_stdout_4892_;
goto v___jp_4531_;
}
else
{
lean_object* v_a_4911_; lean_object* v___x_4912_; 
v_a_4911_ = lean_ctor_get(v___x_4910_, 0);
lean_inc(v_a_4911_);
lean_dec_ref_known(v___x_4910_, 1);
v___x_4912_ = l_Lean_Json_getArr_x3f(v_a_4911_);
if (lean_obj_tag(v___x_4912_) == 0)
{
lean_dec_ref_known(v___x_4912_, 1);
lean_del_object(v___x_4875_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_stdout_4532_ = v_stdout_4892_;
goto v___jp_4531_;
}
else
{
lean_object* v_a_4913_; lean_object* v___x_4915_; uint8_t v_isShared_4916_; uint8_t v_isSharedCheck_4959_; 
v_a_4913_ = lean_ctor_get(v___x_4912_, 0);
v_isSharedCheck_4959_ = !lean_is_exclusive(v___x_4912_);
if (v_isSharedCheck_4959_ == 0)
{
v___x_4915_ = v___x_4912_;
v_isShared_4916_ = v_isSharedCheck_4959_;
goto v_resetjp_4914_;
}
else
{
lean_inc(v_a_4913_);
lean_dec(v___x_4912_);
v___x_4915_ = lean_box(0);
v_isShared_4916_ = v_isSharedCheck_4959_;
goto v_resetjp_4914_;
}
v_resetjp_4914_:
{
lean_object* v___x_4917_; uint8_t v___x_4918_; 
v___x_4917_ = lean_array_get_size(v_a_4913_);
v___x_4918_ = lean_nat_dec_eq(v___x_4917_, v___y_4839_);
lean_dec(v___y_4839_);
if (v___x_4918_ == 0)
{
lean_object* v___x_4919_; lean_object* v___x_4920_; lean_object* v___x_4921_; lean_object* v___x_4923_; 
lean_dec(v_a_4913_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v___x_4919_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0));
v___x_4920_ = lean_string_append(v___x_4919_, v_stdout_4892_);
lean_dec_ref(v_stdout_4892_);
v___x_4921_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_4920_, v___x_4539_);
if (v_isShared_4916_ == 0)
{
lean_ctor_set_tag(v___x_4915_, 0);
lean_ctor_set(v___x_4915_, 0, v___x_4921_);
v___x_4923_ = v___x_4915_;
goto v_reusejp_4922_;
}
else
{
lean_object* v_reuseFailAlloc_4927_; 
v_reuseFailAlloc_4927_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4927_, 0, v___x_4921_);
v___x_4923_ = v_reuseFailAlloc_4927_;
goto v_reusejp_4922_;
}
v_reusejp_4922_:
{
lean_object* v___x_4925_; 
if (v_isShared_4876_ == 0)
{
lean_ctor_set(v___x_4875_, 0, v___x_4923_);
v___x_4925_ = v___x_4875_;
goto v_reusejp_4924_;
}
else
{
lean_object* v_reuseFailAlloc_4926_; 
v_reuseFailAlloc_4926_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4926_, 0, v___x_4923_);
v___x_4925_ = v_reuseFailAlloc_4926_;
goto v_reusejp_4924_;
}
v_reusejp_4924_:
{
return v___x_4925_;
}
}
}
else
{
lean_object* v___x_4928_; lean_object* v___x_4929_; size_t v_sz_4930_; lean_object* v___x_4931_; 
lean_del_object(v___x_4915_);
lean_dec_ref(v_stdout_4892_);
lean_del_object(v___x_4875_);
v___x_4928_ = l_Array_zip___redArg(v___y_4845_, v_a_4913_);
lean_dec(v_a_4913_);
lean_dec_ref(v___y_4845_);
v___x_4929_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4929_, 0, v___y_4843_);
lean_ctor_set(v___x_4929_, 1, v___y_4841_);
v_sz_4930_ = lean_array_size(v___x_4928_);
v___x_4931_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36(v___x_4683_, v___x_4545_, v___y_4842_, v___x_4680_, v_backend_4524_, v_ctx_4525_, v_scan_4527_, v___x_4928_, v_sz_4930_, v___x_4658_, v___x_4929_);
lean_dec_ref(v___x_4928_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v___y_4842_);
if (lean_obj_tag(v___x_4931_) == 0)
{
lean_object* v_a_4932_; lean_object* v___x_4934_; uint8_t v_isShared_4935_; uint8_t v_isSharedCheck_4950_; 
v_a_4932_ = lean_ctor_get(v___x_4931_, 0);
v_isSharedCheck_4950_ = !lean_is_exclusive(v___x_4931_);
if (v_isSharedCheck_4950_ == 0)
{
v___x_4934_ = v___x_4931_;
v_isShared_4935_ = v_isSharedCheck_4950_;
goto v_resetjp_4933_;
}
else
{
lean_inc(v_a_4932_);
lean_dec(v___x_4931_);
v___x_4934_ = lean_box(0);
v_isShared_4935_ = v_isSharedCheck_4950_;
goto v_resetjp_4933_;
}
v_resetjp_4933_:
{
if (lean_obj_tag(v_a_4932_) == 0)
{
lean_object* v_a_4936_; lean_object* v___x_4938_; uint8_t v_isShared_4939_; uint8_t v_isSharedCheck_4946_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4936_ = lean_ctor_get(v_a_4932_, 0);
v_isSharedCheck_4946_ = !lean_is_exclusive(v_a_4932_);
if (v_isSharedCheck_4946_ == 0)
{
v___x_4938_ = v_a_4932_;
v_isShared_4939_ = v_isSharedCheck_4946_;
goto v_resetjp_4937_;
}
else
{
lean_inc(v_a_4936_);
lean_dec(v_a_4932_);
v___x_4938_ = lean_box(0);
v_isShared_4939_ = v_isSharedCheck_4946_;
goto v_resetjp_4937_;
}
v_resetjp_4937_:
{
lean_object* v___x_4941_; 
if (v_isShared_4939_ == 0)
{
v___x_4941_ = v___x_4938_;
goto v_reusejp_4940_;
}
else
{
lean_object* v_reuseFailAlloc_4945_; 
v_reuseFailAlloc_4945_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4945_, 0, v_a_4936_);
v___x_4941_ = v_reuseFailAlloc_4945_;
goto v_reusejp_4940_;
}
v_reusejp_4940_:
{
lean_object* v___x_4943_; 
if (v_isShared_4935_ == 0)
{
lean_ctor_set(v___x_4934_, 0, v___x_4941_);
v___x_4943_ = v___x_4934_;
goto v_reusejp_4942_;
}
else
{
lean_object* v_reuseFailAlloc_4944_; 
v_reuseFailAlloc_4944_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4944_, 0, v___x_4941_);
v___x_4943_ = v_reuseFailAlloc_4944_;
goto v_reusejp_4942_;
}
v_reusejp_4942_:
{
return v___x_4943_;
}
}
}
}
else
{
lean_object* v_a_4947_; lean_object* v_fst_4948_; lean_object* v_snd_4949_; 
lean_del_object(v___x_4934_);
v_a_4947_ = lean_ctor_get(v_a_4932_, 0);
lean_inc(v_a_4947_);
lean_dec_ref_known(v_a_4932_, 1);
v_fst_4948_ = lean_ctor_get(v_a_4947_, 0);
lean_inc(v_fst_4948_);
v_snd_4949_ = lean_ctor_get(v_a_4947_, 1);
lean_inc(v_snd_4949_);
lean_dec(v_a_4947_);
v_results_4830_ = v_fst_4948_;
v_replaced_4831_ = v_snd_4949_;
goto v___jp_4829_;
}
}
}
else
{
lean_object* v_a_4951_; lean_object* v___x_4953_; uint8_t v_isShared_4954_; uint8_t v_isSharedCheck_4958_; 
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_backend_4524_);
v_a_4951_ = lean_ctor_get(v___x_4931_, 0);
v_isSharedCheck_4958_ = !lean_is_exclusive(v___x_4931_);
if (v_isSharedCheck_4958_ == 0)
{
v___x_4953_ = v___x_4931_;
v_isShared_4954_ = v_isSharedCheck_4958_;
goto v_resetjp_4952_;
}
else
{
lean_inc(v_a_4951_);
lean_dec(v___x_4931_);
v___x_4953_ = lean_box(0);
v_isShared_4954_ = v_isSharedCheck_4958_;
goto v_resetjp_4952_;
}
v_resetjp_4952_:
{
lean_object* v___x_4956_; 
if (v_isShared_4954_ == 0)
{
v___x_4956_ = v___x_4953_;
goto v_reusejp_4955_;
}
else
{
lean_object* v_reuseFailAlloc_4957_; 
v_reuseFailAlloc_4957_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4957_, 0, v_a_4951_);
v___x_4956_ = v_reuseFailAlloc_4957_;
goto v_reusejp_4955_;
}
v_reusejp_4955_:
{
return v___x_4956_;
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
lean_object* v_a_4963_; lean_object* v___x_4965_; uint8_t v_isShared_4966_; uint8_t v_isSharedCheck_4970_; 
lean_dec(v_a_4871_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4963_ = lean_ctor_get(v___x_4872_, 0);
v_isSharedCheck_4970_ = !lean_is_exclusive(v___x_4872_);
if (v_isSharedCheck_4970_ == 0)
{
v___x_4965_ = v___x_4872_;
v_isShared_4966_ = v_isSharedCheck_4970_;
goto v_resetjp_4964_;
}
else
{
lean_inc(v_a_4963_);
lean_dec(v___x_4872_);
v___x_4965_ = lean_box(0);
v_isShared_4966_ = v_isSharedCheck_4970_;
goto v_resetjp_4964_;
}
v_resetjp_4964_:
{
lean_object* v___x_4968_; 
if (v_isShared_4966_ == 0)
{
v___x_4968_ = v___x_4965_;
goto v_reusejp_4967_;
}
else
{
lean_object* v_reuseFailAlloc_4969_; 
v_reuseFailAlloc_4969_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4969_, 0, v_a_4963_);
v___x_4968_ = v_reuseFailAlloc_4969_;
goto v_reusejp_4967_;
}
v_reusejp_4967_:
{
return v___x_4968_;
}
}
}
}
else
{
lean_object* v_a_4971_; lean_object* v___x_4973_; uint8_t v_isShared_4974_; uint8_t v_isSharedCheck_4978_; 
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4844_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4971_ = lean_ctor_get(v___x_4870_, 0);
v_isSharedCheck_4978_ = !lean_is_exclusive(v___x_4870_);
if (v_isSharedCheck_4978_ == 0)
{
v___x_4973_ = v___x_4870_;
v_isShared_4974_ = v_isSharedCheck_4978_;
goto v_resetjp_4972_;
}
else
{
lean_inc(v_a_4971_);
lean_dec(v___x_4870_);
v___x_4973_ = lean_box(0);
v_isShared_4974_ = v_isSharedCheck_4978_;
goto v_resetjp_4972_;
}
v_resetjp_4972_:
{
lean_object* v___x_4976_; 
if (v_isShared_4974_ == 0)
{
v___x_4976_ = v___x_4973_;
goto v_reusejp_4975_;
}
else
{
lean_object* v_reuseFailAlloc_4977_; 
v_reuseFailAlloc_4977_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4977_, 0, v_a_4971_);
v___x_4976_ = v_reuseFailAlloc_4977_;
goto v_reusejp_4975_;
}
v_reusejp_4975_:
{
return v___x_4976_;
}
}
}
}
}
}
}
else
{
lean_object* v_a_4981_; lean_object* v___x_4983_; uint8_t v_isShared_4984_; uint8_t v_isSharedCheck_4988_; 
lean_dec_ref(v_args_4847_);
lean_dec_ref(v___y_4845_);
lean_dec_ref(v___y_4844_);
lean_dec_ref(v___y_4843_);
lean_dec_ref(v___y_4842_);
lean_dec_ref(v___y_4841_);
lean_dec(v___y_4839_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_4981_ = lean_ctor_get(v___x_4848_, 0);
v_isSharedCheck_4988_ = !lean_is_exclusive(v___x_4848_);
if (v_isSharedCheck_4988_ == 0)
{
v___x_4983_ = v___x_4848_;
v_isShared_4984_ = v_isSharedCheck_4988_;
goto v_resetjp_4982_;
}
else
{
lean_inc(v_a_4981_);
lean_dec(v___x_4848_);
v___x_4983_ = lean_box(0);
v_isShared_4984_ = v_isSharedCheck_4988_;
goto v_resetjp_4982_;
}
v_resetjp_4982_:
{
lean_object* v___x_4986_; 
if (v_isShared_4984_ == 0)
{
v___x_4986_ = v___x_4983_;
goto v_reusejp_4985_;
}
else
{
lean_object* v_reuseFailAlloc_4987_; 
v_reuseFailAlloc_4987_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4987_, 0, v_a_4981_);
v___x_4986_ = v_reuseFailAlloc_4987_;
goto v_reusejp_4985_;
}
v_reusejp_4985_:
{
return v___x_4986_;
}
}
}
}
v___jp_4990_:
{
lean_object* v___x_4997_; uint8_t v___x_4998_; 
v___x_4997_ = lean_array_get_size(v___y_4996_);
v___x_4998_ = lean_nat_dec_eq(v___x_4997_, v___x_4546_);
if (v___x_4998_ == 0)
{
lean_object* v___x_4999_; lean_object* v_request_5000_; size_t v_sz_5001_; lean_object* v___x_5002_; lean_object* v___x_5003_; lean_object* v___x_5004_; lean_object* v___x_5005_; 
v___x_4999_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__9));
lean_inc_ref(v_workspace_4568_);
v_request_5000_ = l_System_FilePath_join(v_workspace_4568_, v___x_4999_);
v_sz_5001_ = lean_array_size(v___y_4996_);
lean_inc_ref(v___y_4996_);
v___x_5002_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__33(v___x_4683_, v_sz_5001_, v___x_4658_, v___y_4996_);
v___x_5003_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_5003_, 0, v___x_5002_);
v___x_5004_ = l_Lean_Json_compress(v___x_5003_);
v___x_5005_ = l_IO_FS_writeFile(v_request_5000_, v___x_5004_);
lean_dec_ref(v___x_5004_);
if (lean_obj_tag(v___x_5005_) == 0)
{
size_t v_sz_5006_; lean_object* v_files_5007_; lean_object* v___x_5008_; lean_object* v___x_5009_; lean_object* v___x_5010_; lean_object* v___x_5011_; lean_object* v___x_5012_; lean_object* v___x_5013_; lean_object* v___x_5014_; lean_object* v___x_5015_; lean_object* v___x_5016_; lean_object* v___x_5017_; lean_object* v___x_5018_; lean_object* v___x_5019_; lean_object* v___x_5020_; lean_object* v___x_5021_; lean_object* v___x_5022_; lean_object* v___x_5023_; uint8_t v___x_5024_; 
lean_dec_ref_known(v___x_5005_, 1);
v_sz_5006_ = lean_array_size(v___y_4995_);
lean_inc_ref(v___y_4995_);
v_files_5007_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__34(v_dir_4631_, v_sz_5006_, v___x_4658_, v___y_4995_);
v___x_5008_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__11));
v___x_5009_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__12));
v___x_5010_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__13));
v___x_5011_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__14));
v___x_5012_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15, &lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__15);
lean_inc_ref(v_app_4569_);
v___x_5013_ = lean_array_push(v___x_5012_, v_app_4569_);
v___x_5014_ = lean_array_push(v___x_5013_, v___x_5008_);
lean_inc_ref(v_lang_4566_);
v___x_5015_ = lean_array_push(v___x_5014_, v_lang_4566_);
v___x_5016_ = lean_array_push(v___x_5015_, v___x_5009_);
v___x_5017_ = lean_array_push(v___x_5016_, v___x_5010_);
v___x_5018_ = lean_array_push(v___x_5017_, v___x_5011_);
v___x_5019_ = l_Array_append___redArg(v___x_5018_, v___y_4991_);
lean_dec_ref(v___y_4991_);
v___x_5020_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17, &lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__17);
v___x_5021_ = lean_array_push(v___x_5020_, v_request_5000_);
v___x_5022_ = l_Array_append___redArg(v___x_5019_, v___x_5021_);
lean_dec_ref(v___x_5021_);
v___x_5023_ = lean_array_get_size(v_files_5007_);
v___x_5024_ = lean_nat_dec_eq(v___x_5023_, v___x_4546_);
if (v___x_5024_ == 0)
{
lean_object* v___x_5025_; lean_object* v___x_5026_; 
v___x_5025_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__19));
v___x_5026_ = l_Array_append___redArg(v___x_5025_, v_files_5007_);
lean_dec_ref(v_files_5007_);
v___y_4838_ = v_sz_5006_;
v___y_4839_ = v___x_4997_;
v___y_4840_ = v___x_5022_;
v___y_4841_ = v___y_4992_;
v___y_4842_ = v___y_4993_;
v___y_4843_ = v___y_4994_;
v___y_4844_ = v___y_4995_;
v___y_4845_ = v___y_4996_;
v___y_4846_ = v___x_5026_;
goto v___jp_4837_;
}
else
{
lean_dec_ref(v_files_5007_);
v___y_4838_ = v_sz_5006_;
v___y_4839_ = v___x_4997_;
v___y_4840_ = v___x_5022_;
v___y_4841_ = v___y_4992_;
v___y_4842_ = v___y_4993_;
v___y_4843_ = v___y_4994_;
v___y_4844_ = v___y_4995_;
v___y_4845_ = v___y_4996_;
v___y_4846_ = v_verified_4989_;
goto v___jp_4837_;
}
}
else
{
lean_object* v_a_5027_; lean_object* v___x_5029_; uint8_t v_isShared_5030_; uint8_t v_isSharedCheck_5034_; 
lean_dec_ref(v_request_5000_);
lean_dec_ref(v___y_4996_);
lean_dec_ref(v___y_4995_);
lean_dec_ref(v___y_4994_);
lean_dec_ref(v___y_4993_);
lean_dec_ref(v___y_4992_);
lean_dec_ref(v___y_4991_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5027_ = lean_ctor_get(v___x_5005_, 0);
v_isSharedCheck_5034_ = !lean_is_exclusive(v___x_5005_);
if (v_isSharedCheck_5034_ == 0)
{
v___x_5029_ = v___x_5005_;
v_isShared_5030_ = v_isSharedCheck_5034_;
goto v_resetjp_5028_;
}
else
{
lean_inc(v_a_5027_);
lean_dec(v___x_5005_);
v___x_5029_ = lean_box(0);
v_isShared_5030_ = v_isSharedCheck_5034_;
goto v_resetjp_5028_;
}
v_resetjp_5028_:
{
lean_object* v___x_5032_; 
if (v_isShared_5030_ == 0)
{
v___x_5032_ = v___x_5029_;
goto v_reusejp_5031_;
}
else
{
lean_object* v_reuseFailAlloc_5033_; 
v_reuseFailAlloc_5033_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5033_, 0, v_a_5027_);
v___x_5032_ = v_reuseFailAlloc_5033_;
goto v_reusejp_5031_;
}
v_reusejp_5031_:
{
return v___x_5032_;
}
}
}
}
else
{
lean_dec_ref(v___y_4996_);
lean_dec_ref(v___y_4995_);
lean_dec_ref(v___y_4993_);
lean_dec_ref(v___y_4991_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_dec_ref(v_ctx_4525_);
v_results_4830_ = v___y_4994_;
v_replaced_4831_ = v___y_4992_;
goto v___jp_4829_;
}
}
v___jp_5035_:
{
lean_object* v___x_5042_; lean_object* v___x_5043_; uint8_t v___x_5044_; 
v___x_5042_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__20));
v___x_5043_ = lean_array_get_size(v___y_5041_);
v___x_5044_ = lean_nat_dec_lt(v___x_4546_, v___x_5043_);
if (v___x_5044_ == 0)
{
lean_dec_ref(v___y_5041_);
v___y_4991_ = v___y_5036_;
v___y_4992_ = v___y_5037_;
v___y_4993_ = v___y_5038_;
v___y_4994_ = v___y_5040_;
v___y_4995_ = v___y_5039_;
v___y_4996_ = v___x_5042_;
goto v___jp_4990_;
}
else
{
size_t v___x_5045_; lean_object* v___x_5046_; 
v___x_5045_ = lean_usize_of_nat(v___x_5043_);
v___x_5046_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__37(v___x_4683_, v___y_5041_, v___x_4658_, v___x_5045_, v___x_5042_);
lean_dec_ref(v___y_5041_);
v___y_4991_ = v___y_5036_;
v___y_4992_ = v___y_5037_;
v___y_4993_ = v___y_5038_;
v___y_4994_ = v___y_5040_;
v___y_4995_ = v___y_5039_;
v___y_4996_ = v___x_5046_;
goto v___jp_4990_;
}
}
v___jp_5047_:
{
lean_object* v_rejected_5052_; uint8_t v___x_5053_; 
v_rejected_5052_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_inOrder(v___y_5048_, v_rejected_5051_);
lean_dec_ref(v_rejected_5051_);
lean_dec_ref(v___y_5048_);
v___x_5053_ = lean_nat_dec_lt(v___x_4546_, v___x_4545_);
if (v___x_5053_ == 0)
{
v___y_5036_ = v_verified_5049_;
v___y_5037_ = v___x_4643_;
v___y_5038_ = v_failedSources_5050_;
v___y_5039_ = v_rejected_5052_;
v___y_5040_ = v___x_4643_;
v___y_5041_ = v_verified_4989_;
goto v___jp_5035_;
}
else
{
uint8_t v___x_5054_; 
v___x_5054_ = lean_nat_dec_le(v___x_4545_, v___x_4545_);
if (v___x_5054_ == 0)
{
if (v___x_5053_ == 0)
{
v___y_5036_ = v_verified_5049_;
v___y_5037_ = v___x_4643_;
v___y_5038_ = v_failedSources_5050_;
v___y_5039_ = v_rejected_5052_;
v___y_5040_ = v___x_4643_;
v___y_5041_ = v_verified_4989_;
goto v___jp_5035_;
}
else
{
size_t v___x_5055_; lean_object* v___x_5056_; 
v___x_5055_ = lean_usize_of_nat(v___x_4545_);
v___x_5056_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38(v_fst_4724_, v_functions_4544_, v___x_4658_, v___x_5055_, v_verified_4989_);
v___y_5036_ = v_verified_5049_;
v___y_5037_ = v___x_4643_;
v___y_5038_ = v_failedSources_5050_;
v___y_5039_ = v_rejected_5052_;
v___y_5040_ = v___x_4643_;
v___y_5041_ = v___x_5056_;
goto v___jp_5035_;
}
}
else
{
size_t v___x_5057_; lean_object* v___x_5058_; 
v___x_5057_ = lean_usize_of_nat(v___x_4545_);
v___x_5058_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__38(v_fst_4724_, v_functions_4544_, v___x_4658_, v___x_5057_, v_verified_4989_);
v___y_5036_ = v_verified_5049_;
v___y_5037_ = v___x_4643_;
v___y_5038_ = v_failedSources_5050_;
v___y_5039_ = v_rejected_5052_;
v___y_5040_ = v___x_4643_;
v___y_5041_ = v___x_5058_;
goto v___jp_5035_;
}
}
}
v___jp_5059_:
{
lean_object* v___x_5070_; lean_object* v___x_5071_; size_t v_sz_5072_; lean_object* v___x_5073_; 
v___x_5070_ = l_Array_zip___redArg(v_a_4587_, v___y_5065_);
v___x_5071_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__21));
v_sz_5072_ = lean_array_size(v___x_5070_);
v___x_5073_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__43(v___y_5068_, v___y_5061_, v___x_4545_, v___y_5062_, v_scan_4527_, v___y_5064_, v___y_5069_, v___y_5063_, v___y_5066_, v___y_5065_, v___y_5067_, v___x_5070_, v_sz_5072_, v___x_4658_, v___x_5071_);
lean_dec_ref(v___x_5070_);
lean_dec_ref(v___y_5065_);
lean_dec_ref(v___y_5066_);
lean_dec_ref(v___y_5063_);
lean_dec_ref(v___y_5069_);
lean_dec_ref(v___y_5068_);
if (lean_obj_tag(v___x_5073_) == 0)
{
lean_object* v_a_5074_; lean_object* v___x_5076_; uint8_t v_isShared_5077_; uint8_t v_isSharedCheck_5200_; 
v_a_5074_ = lean_ctor_get(v___x_5073_, 0);
v_isSharedCheck_5200_ = !lean_is_exclusive(v___x_5073_);
if (v_isSharedCheck_5200_ == 0)
{
v___x_5076_ = v___x_5073_;
v_isShared_5077_ = v_isSharedCheck_5200_;
goto v_resetjp_5075_;
}
else
{
lean_inc(v_a_5074_);
lean_dec(v___x_5073_);
v___x_5076_ = lean_box(0);
v_isShared_5077_ = v_isSharedCheck_5200_;
goto v_resetjp_5075_;
}
v_resetjp_5075_:
{
if (lean_obj_tag(v_a_5074_) == 0)
{
lean_object* v_a_5078_; lean_object* v___x_5080_; uint8_t v_isShared_5081_; uint8_t v_isSharedCheck_5088_; 
lean_dec_ref(v___y_5064_);
lean_dec_ref(v___y_5060_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5078_ = lean_ctor_get(v_a_5074_, 0);
v_isSharedCheck_5088_ = !lean_is_exclusive(v_a_5074_);
if (v_isSharedCheck_5088_ == 0)
{
v___x_5080_ = v_a_5074_;
v_isShared_5081_ = v_isSharedCheck_5088_;
goto v_resetjp_5079_;
}
else
{
lean_inc(v_a_5078_);
lean_dec(v_a_5074_);
v___x_5080_ = lean_box(0);
v_isShared_5081_ = v_isSharedCheck_5088_;
goto v_resetjp_5079_;
}
v_resetjp_5079_:
{
lean_object* v___x_5083_; 
if (v_isShared_5081_ == 0)
{
v___x_5083_ = v___x_5080_;
goto v_reusejp_5082_;
}
else
{
lean_object* v_reuseFailAlloc_5087_; 
v_reuseFailAlloc_5087_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5087_, 0, v_a_5078_);
v___x_5083_ = v_reuseFailAlloc_5087_;
goto v_reusejp_5082_;
}
v_reusejp_5082_:
{
lean_object* v___x_5085_; 
if (v_isShared_5077_ == 0)
{
lean_ctor_set(v___x_5076_, 0, v___x_5083_);
v___x_5085_ = v___x_5076_;
goto v_reusejp_5084_;
}
else
{
lean_object* v_reuseFailAlloc_5086_; 
v_reuseFailAlloc_5086_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5086_, 0, v___x_5083_);
v___x_5085_ = v_reuseFailAlloc_5086_;
goto v_reusejp_5084_;
}
v_reusejp_5084_:
{
return v___x_5085_;
}
}
}
}
else
{
lean_object* v_a_5089_; lean_object* v_fst_5090_; lean_object* v_snd_5091_; lean_object* v___x_5093_; uint8_t v_isShared_5094_; uint8_t v_isSharedCheck_5199_; 
lean_del_object(v___x_5076_);
v_a_5089_ = lean_ctor_get(v_a_5074_, 0);
lean_inc(v_a_5089_);
lean_dec_ref_known(v_a_5074_, 1);
v_fst_5090_ = lean_ctor_get(v_a_5089_, 0);
v_snd_5091_ = lean_ctor_get(v_a_5089_, 1);
v_isSharedCheck_5199_ = !lean_is_exclusive(v_a_5089_);
if (v_isSharedCheck_5199_ == 0)
{
v___x_5093_ = v_a_5089_;
v_isShared_5094_ = v_isSharedCheck_5199_;
goto v_resetjp_5092_;
}
else
{
lean_inc(v_snd_5091_);
lean_inc(v_fst_5090_);
lean_dec(v_a_5089_);
v___x_5093_ = lean_box(0);
v_isShared_5094_ = v_isSharedCheck_5199_;
goto v_resetjp_5092_;
}
v_resetjp_5092_:
{
lean_object* v___x_5095_; uint8_t v___x_5096_; 
v___x_5095_ = lean_array_get_size(v_snd_5091_);
v___x_5096_ = lean_nat_dec_eq(v___x_5095_, v___x_4546_);
if (v___x_5096_ == 0)
{
lean_object* v___x_5097_; lean_object* v___x_5098_; size_t v_sz_5099_; lean_object* v___x_5100_; lean_object* v___x_5101_; lean_object* v___x_5102_; 
v___x_5097_ = lean_unsigned_to_nat(1u);
v___x_5098_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__22));
v_sz_5099_ = lean_array_size(v_snd_5091_);
lean_inc(v_snd_5091_);
v___x_5100_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__44(v_sz_5099_, v___x_4658_, v_snd_5091_);
v___x_5101_ = l_Array_append___redArg(v___x_5098_, v___x_5100_);
lean_dec_ref(v___x_5100_);
lean_inc_ref(v_ctx_4525_);
v___x_5102_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_4525_, v___x_5101_);
lean_dec_ref(v___x_5101_);
if (lean_obj_tag(v___x_5102_) == 0)
{
lean_object* v_a_5103_; lean_object* v_fst_5104_; lean_object* v_snd_5105_; lean_object* v___x_5107_; uint8_t v_isShared_5108_; uint8_t v_isSharedCheck_5190_; 
v_a_5103_ = lean_ctor_get(v___x_5102_, 0);
lean_inc(v_a_5103_);
lean_dec_ref_known(v___x_5102_, 1);
v_fst_5104_ = lean_ctor_get(v_a_5103_, 0);
v_snd_5105_ = lean_ctor_get(v_a_5103_, 1);
v_isSharedCheck_5190_ = !lean_is_exclusive(v_a_5103_);
if (v_isSharedCheck_5190_ == 0)
{
v___x_5107_ = v_a_5103_;
v_isShared_5108_ = v_isSharedCheck_5190_;
goto v_resetjp_5106_;
}
else
{
lean_inc(v_snd_5105_);
lean_inc(v_fst_5104_);
lean_dec(v_a_5103_);
v___x_5107_ = lean_box(0);
v_isShared_5108_ = v_isSharedCheck_5190_;
goto v_resetjp_5106_;
}
v_resetjp_5106_:
{
uint32_t v___x_5109_; uint32_t v___x_5110_; uint8_t v___x_5111_; 
v___x_5109_ = 0;
v___x_5110_ = lean_unbox_uint32(v_fst_5104_);
lean_dec(v_fst_5104_);
v___x_5111_ = lean_uint32_dec_eq(v___x_5110_, v___x_5109_);
if (v___x_5111_ == 0)
{
uint8_t v___x_5112_; 
v___x_5112_ = lean_nat_dec_eq(v___x_5095_, v___x_5097_);
if (v___x_5112_ == 0)
{
lean_object* v___x_5114_; 
lean_dec(v_snd_5105_);
if (v_isShared_5108_ == 0)
{
lean_ctor_set(v___x_5107_, 1, v_verified_4989_);
lean_ctor_set(v___x_5107_, 0, v_fst_5090_);
v___x_5114_ = v___x_5107_;
goto v_reusejp_5113_;
}
else
{
lean_object* v_reuseFailAlloc_5148_; 
v_reuseFailAlloc_5148_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5148_, 0, v_fst_5090_);
lean_ctor_set(v_reuseFailAlloc_5148_, 1, v_verified_4989_);
v___x_5114_ = v_reuseFailAlloc_5148_;
goto v_reusejp_5113_;
}
v_reusejp_5113_:
{
lean_object* v___x_5116_; 
if (v_isShared_5094_ == 0)
{
lean_ctor_set(v___x_5093_, 1, v___x_5114_);
lean_ctor_set(v___x_5093_, 0, v___y_5060_);
v___x_5116_ = v___x_5093_;
goto v_reusejp_5115_;
}
else
{
lean_object* v_reuseFailAlloc_5147_; 
v_reuseFailAlloc_5147_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5147_, 0, v___y_5060_);
lean_ctor_set(v_reuseFailAlloc_5147_, 1, v___x_5114_);
v___x_5116_ = v_reuseFailAlloc_5147_;
goto v_reusejp_5115_;
}
v_reusejp_5115_:
{
lean_object* v___x_5117_; 
lean_inc_ref(v_backend_4524_);
lean_inc_ref(v_ctx_4525_);
v___x_5117_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__45(v_ctx_4525_, v_backend_4524_, v_snd_5091_, v_sz_5099_, v___x_4658_, v___x_5116_);
lean_dec(v_snd_5091_);
if (lean_obj_tag(v___x_5117_) == 0)
{
lean_object* v_a_5118_; lean_object* v___x_5120_; uint8_t v_isShared_5121_; uint8_t v_isSharedCheck_5138_; 
v_a_5118_ = lean_ctor_get(v___x_5117_, 0);
v_isSharedCheck_5138_ = !lean_is_exclusive(v___x_5117_);
if (v_isSharedCheck_5138_ == 0)
{
v___x_5120_ = v___x_5117_;
v_isShared_5121_ = v_isSharedCheck_5138_;
goto v_resetjp_5119_;
}
else
{
lean_inc(v_a_5118_);
lean_dec(v___x_5117_);
v___x_5120_ = lean_box(0);
v_isShared_5121_ = v_isSharedCheck_5138_;
goto v_resetjp_5119_;
}
v_resetjp_5119_:
{
if (lean_obj_tag(v_a_5118_) == 0)
{
lean_object* v_a_5122_; lean_object* v___x_5124_; uint8_t v_isShared_5125_; uint8_t v_isSharedCheck_5132_; 
lean_dec_ref(v___y_5064_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5122_ = lean_ctor_get(v_a_5118_, 0);
v_isSharedCheck_5132_ = !lean_is_exclusive(v_a_5118_);
if (v_isSharedCheck_5132_ == 0)
{
v___x_5124_ = v_a_5118_;
v_isShared_5125_ = v_isSharedCheck_5132_;
goto v_resetjp_5123_;
}
else
{
lean_inc(v_a_5122_);
lean_dec(v_a_5118_);
v___x_5124_ = lean_box(0);
v_isShared_5125_ = v_isSharedCheck_5132_;
goto v_resetjp_5123_;
}
v_resetjp_5123_:
{
lean_object* v___x_5127_; 
if (v_isShared_5125_ == 0)
{
v___x_5127_ = v___x_5124_;
goto v_reusejp_5126_;
}
else
{
lean_object* v_reuseFailAlloc_5131_; 
v_reuseFailAlloc_5131_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5131_, 0, v_a_5122_);
v___x_5127_ = v_reuseFailAlloc_5131_;
goto v_reusejp_5126_;
}
v_reusejp_5126_:
{
lean_object* v___x_5129_; 
if (v_isShared_5121_ == 0)
{
lean_ctor_set(v___x_5120_, 0, v___x_5127_);
v___x_5129_ = v___x_5120_;
goto v_reusejp_5128_;
}
else
{
lean_object* v_reuseFailAlloc_5130_; 
v_reuseFailAlloc_5130_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5130_, 0, v___x_5127_);
v___x_5129_ = v_reuseFailAlloc_5130_;
goto v_reusejp_5128_;
}
v_reusejp_5128_:
{
return v___x_5129_;
}
}
}
}
else
{
lean_object* v_a_5133_; lean_object* v_snd_5134_; lean_object* v_fst_5135_; lean_object* v_fst_5136_; lean_object* v_snd_5137_; 
lean_del_object(v___x_5120_);
v_a_5133_ = lean_ctor_get(v_a_5118_, 0);
lean_inc(v_a_5133_);
lean_dec_ref_known(v_a_5118_, 1);
v_snd_5134_ = lean_ctor_get(v_a_5133_, 1);
lean_inc(v_snd_5134_);
v_fst_5135_ = lean_ctor_get(v_a_5133_, 0);
lean_inc(v_fst_5135_);
lean_dec(v_a_5133_);
v_fst_5136_ = lean_ctor_get(v_snd_5134_, 0);
lean_inc(v_fst_5136_);
v_snd_5137_ = lean_ctor_get(v_snd_5134_, 1);
lean_inc(v_snd_5137_);
lean_dec(v_snd_5134_);
v___y_5048_ = v___y_5064_;
v_verified_5049_ = v_fst_5135_;
v_failedSources_5050_ = v_fst_5136_;
v_rejected_5051_ = v_snd_5137_;
goto v___jp_5047_;
}
}
}
else
{
lean_object* v_a_5139_; lean_object* v___x_5141_; uint8_t v_isShared_5142_; uint8_t v_isSharedCheck_5146_; 
lean_dec_ref(v___y_5064_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5139_ = lean_ctor_get(v___x_5117_, 0);
v_isSharedCheck_5146_ = !lean_is_exclusive(v___x_5117_);
if (v_isSharedCheck_5146_ == 0)
{
v___x_5141_ = v___x_5117_;
v_isShared_5142_ = v_isSharedCheck_5146_;
goto v_resetjp_5140_;
}
else
{
lean_inc(v_a_5139_);
lean_dec(v___x_5117_);
v___x_5141_ = lean_box(0);
v_isShared_5142_ = v_isSharedCheck_5146_;
goto v_resetjp_5140_;
}
v_resetjp_5140_:
{
lean_object* v___x_5144_; 
if (v_isShared_5142_ == 0)
{
v___x_5144_ = v___x_5141_;
goto v_reusejp_5143_;
}
else
{
lean_object* v_reuseFailAlloc_5145_; 
v_reuseFailAlloc_5145_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5145_, 0, v_a_5139_);
v___x_5144_ = v_reuseFailAlloc_5145_;
goto v_reusejp_5143_;
}
v_reusejp_5143_:
{
return v___x_5144_;
}
}
}
}
}
}
else
{
lean_object* v___x_5149_; lean_object* v_fst_5150_; lean_object* v_snd_5151_; lean_object* v___x_5152_; lean_object* v___x_5153_; 
lean_del_object(v___x_5107_);
lean_del_object(v___x_5093_);
v___x_5149_ = lean_array_get(v___x_4540_, v_snd_5091_, v___x_4546_);
lean_dec(v_snd_5091_);
v_fst_5150_ = lean_ctor_get(v___x_5149_, 0);
lean_inc(v_fst_5150_);
v_snd_5151_ = lean_ctor_get(v___x_5149_, 1);
lean_inc(v_snd_5151_);
lean_dec(v___x_5149_);
lean_inc_ref(v_ctx_4525_);
lean_inc_ref(v_backend_4524_);
v___x_5152_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(v_backend_4524_, v_ctx_4525_, v_snd_5105_);
v___x_5153_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_5152_);
if (lean_obj_tag(v___x_5153_) == 0)
{
lean_object* v_failedSources_5154_; lean_object* v_rejected_5155_; 
lean_dec_ref_known(v___x_5153_, 1);
v_failedSources_5154_ = lean_array_push(v_fst_5090_, v_snd_5151_);
v_rejected_5155_ = lean_array_push(v_verified_4989_, v_fst_5150_);
v___y_5048_ = v___y_5064_;
v_verified_5049_ = v___y_5060_;
v_failedSources_5050_ = v_failedSources_5154_;
v_rejected_5051_ = v_rejected_5155_;
goto v___jp_5047_;
}
else
{
lean_object* v_a_5156_; lean_object* v___x_5158_; uint8_t v_isShared_5159_; uint8_t v_isSharedCheck_5163_; 
lean_dec(v_snd_5151_);
lean_dec(v_fst_5150_);
lean_dec(v_fst_5090_);
lean_dec_ref(v___y_5064_);
lean_dec_ref(v___y_5060_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5156_ = lean_ctor_get(v___x_5153_, 0);
v_isSharedCheck_5163_ = !lean_is_exclusive(v___x_5153_);
if (v_isSharedCheck_5163_ == 0)
{
v___x_5158_ = v___x_5153_;
v_isShared_5159_ = v_isSharedCheck_5163_;
goto v_resetjp_5157_;
}
else
{
lean_inc(v_a_5156_);
lean_dec(v___x_5153_);
v___x_5158_ = lean_box(0);
v_isShared_5159_ = v_isSharedCheck_5163_;
goto v_resetjp_5157_;
}
v_resetjp_5157_:
{
lean_object* v___x_5161_; 
if (v_isShared_5159_ == 0)
{
v___x_5161_ = v___x_5158_;
goto v_reusejp_5160_;
}
else
{
lean_object* v_reuseFailAlloc_5162_; 
v_reuseFailAlloc_5162_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5162_, 0, v_a_5156_);
v___x_5161_ = v_reuseFailAlloc_5162_;
goto v_reusejp_5160_;
}
v_reusejp_5160_:
{
return v___x_5161_;
}
}
}
}
}
else
{
lean_object* v___x_5164_; 
lean_del_object(v___x_5107_);
lean_dec(v_snd_5105_);
lean_del_object(v___x_5093_);
v___x_5164_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__46(v_snd_5091_, v_sz_5099_, v___x_4658_, v___y_5060_);
lean_dec(v_snd_5091_);
if (lean_obj_tag(v___x_5164_) == 0)
{
lean_object* v_a_5165_; lean_object* v___x_5167_; uint8_t v_isShared_5168_; uint8_t v_isSharedCheck_5181_; 
v_a_5165_ = lean_ctor_get(v___x_5164_, 0);
v_isSharedCheck_5181_ = !lean_is_exclusive(v___x_5164_);
if (v_isSharedCheck_5181_ == 0)
{
v___x_5167_ = v___x_5164_;
v_isShared_5168_ = v_isSharedCheck_5181_;
goto v_resetjp_5166_;
}
else
{
lean_inc(v_a_5165_);
lean_dec(v___x_5164_);
v___x_5167_ = lean_box(0);
v_isShared_5168_ = v_isSharedCheck_5181_;
goto v_resetjp_5166_;
}
v_resetjp_5166_:
{
if (lean_obj_tag(v_a_5165_) == 0)
{
lean_object* v_a_5169_; lean_object* v___x_5171_; uint8_t v_isShared_5172_; uint8_t v_isSharedCheck_5179_; 
lean_dec(v_fst_5090_);
lean_dec_ref(v___y_5064_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5169_ = lean_ctor_get(v_a_5165_, 0);
v_isSharedCheck_5179_ = !lean_is_exclusive(v_a_5165_);
if (v_isSharedCheck_5179_ == 0)
{
v___x_5171_ = v_a_5165_;
v_isShared_5172_ = v_isSharedCheck_5179_;
goto v_resetjp_5170_;
}
else
{
lean_inc(v_a_5169_);
lean_dec(v_a_5165_);
v___x_5171_ = lean_box(0);
v_isShared_5172_ = v_isSharedCheck_5179_;
goto v_resetjp_5170_;
}
v_resetjp_5170_:
{
lean_object* v___x_5174_; 
if (v_isShared_5172_ == 0)
{
v___x_5174_ = v___x_5171_;
goto v_reusejp_5173_;
}
else
{
lean_object* v_reuseFailAlloc_5178_; 
v_reuseFailAlloc_5178_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5178_, 0, v_a_5169_);
v___x_5174_ = v_reuseFailAlloc_5178_;
goto v_reusejp_5173_;
}
v_reusejp_5173_:
{
lean_object* v___x_5176_; 
if (v_isShared_5168_ == 0)
{
lean_ctor_set(v___x_5167_, 0, v___x_5174_);
v___x_5176_ = v___x_5167_;
goto v_reusejp_5175_;
}
else
{
lean_object* v_reuseFailAlloc_5177_; 
v_reuseFailAlloc_5177_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5177_, 0, v___x_5174_);
v___x_5176_ = v_reuseFailAlloc_5177_;
goto v_reusejp_5175_;
}
v_reusejp_5175_:
{
return v___x_5176_;
}
}
}
}
else
{
lean_object* v_a_5180_; 
lean_del_object(v___x_5167_);
v_a_5180_ = lean_ctor_get(v_a_5165_, 0);
lean_inc(v_a_5180_);
lean_dec_ref_known(v_a_5165_, 1);
v___y_5048_ = v___y_5064_;
v_verified_5049_ = v_a_5180_;
v_failedSources_5050_ = v_fst_5090_;
v_rejected_5051_ = v_verified_4989_;
goto v___jp_5047_;
}
}
}
else
{
lean_object* v_a_5182_; lean_object* v___x_5184_; uint8_t v_isShared_5185_; uint8_t v_isSharedCheck_5189_; 
lean_dec(v_fst_5090_);
lean_dec_ref(v___y_5064_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5182_ = lean_ctor_get(v___x_5164_, 0);
v_isSharedCheck_5189_ = !lean_is_exclusive(v___x_5164_);
if (v_isSharedCheck_5189_ == 0)
{
v___x_5184_ = v___x_5164_;
v_isShared_5185_ = v_isSharedCheck_5189_;
goto v_resetjp_5183_;
}
else
{
lean_inc(v_a_5182_);
lean_dec(v___x_5164_);
v___x_5184_ = lean_box(0);
v_isShared_5185_ = v_isSharedCheck_5189_;
goto v_resetjp_5183_;
}
v_resetjp_5183_:
{
lean_object* v___x_5187_; 
if (v_isShared_5185_ == 0)
{
v___x_5187_ = v___x_5184_;
goto v_reusejp_5186_;
}
else
{
lean_object* v_reuseFailAlloc_5188_; 
v_reuseFailAlloc_5188_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5188_, 0, v_a_5182_);
v___x_5187_ = v_reuseFailAlloc_5188_;
goto v_reusejp_5186_;
}
v_reusejp_5186_:
{
return v___x_5187_;
}
}
}
}
}
}
else
{
lean_object* v_a_5191_; lean_object* v___x_5193_; uint8_t v_isShared_5194_; uint8_t v_isSharedCheck_5198_; 
lean_del_object(v___x_5093_);
lean_dec(v_snd_5091_);
lean_dec(v_fst_5090_);
lean_dec_ref(v___y_5064_);
lean_dec_ref(v___y_5060_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5191_ = lean_ctor_get(v___x_5102_, 0);
v_isSharedCheck_5198_ = !lean_is_exclusive(v___x_5102_);
if (v_isSharedCheck_5198_ == 0)
{
v___x_5193_ = v___x_5102_;
v_isShared_5194_ = v_isSharedCheck_5198_;
goto v_resetjp_5192_;
}
else
{
lean_inc(v_a_5191_);
lean_dec(v___x_5102_);
v___x_5193_ = lean_box(0);
v_isShared_5194_ = v_isSharedCheck_5198_;
goto v_resetjp_5192_;
}
v_resetjp_5192_:
{
lean_object* v___x_5196_; 
if (v_isShared_5194_ == 0)
{
v___x_5196_ = v___x_5193_;
goto v_reusejp_5195_;
}
else
{
lean_object* v_reuseFailAlloc_5197_; 
v_reuseFailAlloc_5197_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5197_, 0, v_a_5191_);
v___x_5196_ = v_reuseFailAlloc_5197_;
goto v_reusejp_5195_;
}
v_reusejp_5195_:
{
return v___x_5196_;
}
}
}
}
else
{
lean_del_object(v___x_5093_);
lean_dec(v_snd_5091_);
v___y_5048_ = v___y_5064_;
v_verified_5049_ = v___y_5060_;
v_failedSources_5050_ = v_fst_5090_;
v_rejected_5051_ = v_verified_4989_;
goto v___jp_5047_;
}
}
}
}
}
else
{
lean_object* v_a_5201_; lean_object* v___x_5203_; uint8_t v_isShared_5204_; uint8_t v_isSharedCheck_5208_; 
lean_dec_ref(v___y_5064_);
lean_dec_ref(v___y_5060_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5201_ = lean_ctor_get(v___x_5073_, 0);
v_isSharedCheck_5208_ = !lean_is_exclusive(v___x_5073_);
if (v_isSharedCheck_5208_ == 0)
{
v___x_5203_ = v___x_5073_;
v_isShared_5204_ = v_isSharedCheck_5208_;
goto v_resetjp_5202_;
}
else
{
lean_inc(v_a_5201_);
lean_dec(v___x_5073_);
v___x_5203_ = lean_box(0);
v_isShared_5204_ = v_isSharedCheck_5208_;
goto v_resetjp_5202_;
}
v_resetjp_5202_:
{
lean_object* v___x_5206_; 
if (v_isShared_5204_ == 0)
{
v___x_5206_ = v___x_5203_;
goto v_reusejp_5205_;
}
else
{
lean_object* v_reuseFailAlloc_5207_; 
v_reuseFailAlloc_5207_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5207_, 0, v_a_5201_);
v___x_5206_ = v_reuseFailAlloc_5207_;
goto v_reusejp_5205_;
}
v_reusejp_5205_:
{
return v___x_5206_;
}
}
}
}
v___jp_5209_:
{
lean_object* v_reach_5219_; lean_object* v___x_5220_; uint8_t v___x_5221_; 
lean_inc(v_a_4587_);
v_reach_5219_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_obligations_spec__39(v___x_4545_, v___y_5215_, v___y_5210_, v___y_5212_, v_sz_4657_, v___x_4658_, v_a_4587_);
lean_dec_ref(v___y_5212_);
lean_dec_ref(v___y_5210_);
v___x_5220_ = lean_array_get_size(v_reach_5219_);
v___x_5221_ = lean_nat_dec_lt(v___x_4546_, v___x_5220_);
if (v___x_5221_ == 0)
{
v___y_5060_ = v___y_5211_;
v___y_5061_ = v___y_5218_;
v___y_5062_ = v___y_5213_;
v___y_5063_ = v___y_5214_;
v___y_5064_ = v___y_5215_;
v___y_5065_ = v_reach_5219_;
v___y_5066_ = v___y_5216_;
v___y_5067_ = v___x_5220_;
v___y_5068_ = v___y_5217_;
v___y_5069_ = v_verified_4989_;
goto v___jp_5059_;
}
else
{
uint8_t v___x_5222_; 
v___x_5222_ = lean_nat_dec_le(v___x_5220_, v___x_5220_);
if (v___x_5222_ == 0)
{
if (v___x_5221_ == 0)
{
v___y_5060_ = v___y_5211_;
v___y_5061_ = v___y_5218_;
v___y_5062_ = v___y_5213_;
v___y_5063_ = v___y_5214_;
v___y_5064_ = v___y_5215_;
v___y_5065_ = v_reach_5219_;
v___y_5066_ = v___y_5216_;
v___y_5067_ = v___x_5220_;
v___y_5068_ = v___y_5217_;
v___y_5069_ = v_verified_4989_;
goto v___jp_5059_;
}
else
{
size_t v___x_5223_; lean_object* v___x_5224_; 
v___x_5223_ = lean_usize_of_nat(v___x_5220_);
v___x_5224_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47(v___x_4545_, v___y_5214_, v_reach_5219_, v___x_4658_, v___x_5223_, v_verified_4989_);
v___y_5060_ = v___y_5211_;
v___y_5061_ = v___y_5218_;
v___y_5062_ = v___y_5213_;
v___y_5063_ = v___y_5214_;
v___y_5064_ = v___y_5215_;
v___y_5065_ = v_reach_5219_;
v___y_5066_ = v___y_5216_;
v___y_5067_ = v___x_5220_;
v___y_5068_ = v___y_5217_;
v___y_5069_ = v___x_5224_;
goto v___jp_5059_;
}
}
else
{
size_t v___x_5225_; lean_object* v___x_5226_; 
v___x_5225_ = lean_usize_of_nat(v___x_5220_);
v___x_5226_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__47(v___x_4545_, v___y_5214_, v_reach_5219_, v___x_4658_, v___x_5225_, v_verified_4989_);
v___y_5060_ = v___y_5211_;
v___y_5061_ = v___y_5218_;
v___y_5062_ = v___y_5213_;
v___y_5063_ = v___y_5214_;
v___y_5064_ = v___y_5215_;
v___y_5065_ = v_reach_5219_;
v___y_5066_ = v___y_5216_;
v___y_5067_ = v___x_5220_;
v___y_5068_ = v___y_5217_;
v___y_5069_ = v___x_5226_;
goto v___jp_5059_;
}
}
}
v___jp_5227_:
{
lean_object* v___x_5236_; uint8_t v___x_5237_; 
v___x_5236_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_proofPath___closed__1));
v___x_5237_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_scope_4541_, v___x_5236_);
if (v___x_5237_ == 0)
{
v___y_5210_ = v___y_5228_;
v___y_5211_ = v___y_5230_;
v___y_5212_ = v___y_5229_;
v___y_5213_ = v___y_5235_;
v___y_5214_ = v___y_5231_;
v___y_5215_ = v___y_5232_;
v___y_5216_ = v___y_5233_;
v___y_5217_ = v___y_5234_;
v___y_5218_ = v_grew_4548_;
goto v___jp_5209_;
}
else
{
v___y_5210_ = v___y_5228_;
v___y_5211_ = v___y_5230_;
v___y_5212_ = v___y_5229_;
v___y_5213_ = v___y_5235_;
v___y_5214_ = v___y_5231_;
v___y_5215_ = v___y_5232_;
v___y_5216_ = v___y_5233_;
v___y_5217_ = v___y_5234_;
v___y_5218_ = v_foreign_4547_;
goto v___jp_5209_;
}
}
v___jp_5238_:
{
lean_object* v___x_5246_; lean_object* v___x_5247_; lean_object* v___x_5248_; lean_object* v___x_5249_; lean_object* v___x_5250_; lean_object* v_ownRoots_5251_; lean_object* v___x_5252_; 
v___x_5246_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(v_backend_4524_);
v___x_5247_ = lean_array_to_list(v___x_5246_);
v___x_5248_ = l_List_appendTR___redArg(v___y_5245_, v___x_5247_);
v___x_5249_ = lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__20(v___x_4628_, v_verified_4989_);
lean_dec(v___x_4628_);
v___x_5250_ = l_List_appendTR___redArg(v___x_5248_, v___x_5249_);
v_ownRoots_5251_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_5250_, v___x_4643_);
lean_dec(v___x_5250_);
lean_inc_ref(v_root_4567_);
v___x_5252_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_readLock(v_root_4567_, v_lang_4566_);
if (lean_obj_tag(v___x_5252_) == 0)
{
lean_object* v_a_5253_; lean_object* v___x_5255_; uint8_t v_isShared_5256_; uint8_t v_isSharedCheck_5273_; 
v_a_5253_ = lean_ctor_get(v___x_5252_, 0);
v_isSharedCheck_5273_ = !lean_is_exclusive(v___x_5252_);
if (v_isSharedCheck_5273_ == 0)
{
v___x_5255_ = v___x_5252_;
v_isShared_5256_ = v_isSharedCheck_5273_;
goto v_resetjp_5254_;
}
else
{
lean_inc(v_a_5253_);
lean_dec(v___x_5252_);
v___x_5255_ = lean_box(0);
v_isShared_5256_ = v_isSharedCheck_5273_;
goto v_resetjp_5254_;
}
v_resetjp_5254_:
{
if (lean_obj_tag(v_a_5253_) == 0)
{
lean_object* v_a_5257_; lean_object* v___x_5259_; uint8_t v_isShared_5260_; uint8_t v_isSharedCheck_5267_; 
lean_dec_ref(v_ownRoots_5251_);
lean_dec_ref(v___y_5244_);
lean_dec_ref(v___y_5243_);
lean_dec_ref(v___y_5242_);
lean_dec_ref(v___y_5241_);
lean_dec_ref(v___y_5240_);
lean_dec_ref(v___y_5239_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5257_ = lean_ctor_get(v_a_5253_, 0);
v_isSharedCheck_5267_ = !lean_is_exclusive(v_a_5253_);
if (v_isSharedCheck_5267_ == 0)
{
v___x_5259_ = v_a_5253_;
v_isShared_5260_ = v_isSharedCheck_5267_;
goto v_resetjp_5258_;
}
else
{
lean_inc(v_a_5257_);
lean_dec(v_a_5253_);
v___x_5259_ = lean_box(0);
v_isShared_5260_ = v_isSharedCheck_5267_;
goto v_resetjp_5258_;
}
v_resetjp_5258_:
{
lean_object* v___x_5262_; 
if (v_isShared_5260_ == 0)
{
v___x_5262_ = v___x_5259_;
goto v_reusejp_5261_;
}
else
{
lean_object* v_reuseFailAlloc_5266_; 
v_reuseFailAlloc_5266_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5266_, 0, v_a_5257_);
v___x_5262_ = v_reuseFailAlloc_5266_;
goto v_reusejp_5261_;
}
v_reusejp_5261_:
{
lean_object* v___x_5264_; 
if (v_isShared_5256_ == 0)
{
lean_ctor_set(v___x_5255_, 0, v___x_5262_);
v___x_5264_ = v___x_5255_;
goto v_reusejp_5263_;
}
else
{
lean_object* v_reuseFailAlloc_5265_; 
v_reuseFailAlloc_5265_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5265_, 0, v___x_5262_);
v___x_5264_ = v_reuseFailAlloc_5265_;
goto v_reusejp_5263_;
}
v_reusejp_5263_:
{
return v___x_5264_;
}
}
}
}
else
{
lean_object* v_a_5268_; lean_object* v___x_5269_; uint8_t v___x_5270_; 
lean_del_object(v___x_5255_);
v_a_5268_ = lean_ctor_get(v_a_5253_, 0);
lean_inc(v_a_5268_);
lean_dec_ref_known(v_a_5253_, 1);
v___x_5269_ = lean_array_get_size(v_a_5268_);
v___x_5270_ = lean_nat_dec_lt(v___x_4546_, v___x_5269_);
if (v___x_5270_ == 0)
{
lean_dec(v_a_5268_);
v___y_5228_ = v___y_5239_;
v___y_5229_ = v___y_5241_;
v___y_5230_ = v___y_5240_;
v___y_5231_ = v___y_5242_;
v___y_5232_ = v___y_5243_;
v___y_5233_ = v_ownRoots_5251_;
v___y_5234_ = v___y_5244_;
v___y_5235_ = v___x_5270_;
goto v___jp_5227_;
}
else
{
if (v___x_5270_ == 0)
{
lean_dec(v_a_5268_);
v___y_5228_ = v___y_5239_;
v___y_5229_ = v___y_5241_;
v___y_5230_ = v___y_5240_;
v___y_5231_ = v___y_5242_;
v___y_5232_ = v___y_5243_;
v___y_5233_ = v_ownRoots_5251_;
v___y_5234_ = v___y_5244_;
v___y_5235_ = v___x_5270_;
goto v___jp_5227_;
}
else
{
size_t v___x_5271_; uint8_t v___x_5272_; 
v___x_5271_ = lean_usize_of_nat(v___x_5269_);
v___x_5272_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Verify_obligations_spec__48(v_lang_4566_, v___x_4545_, v_a_5268_, v___x_4658_, v___x_5271_);
lean_dec(v_a_5268_);
v___y_5228_ = v___y_5239_;
v___y_5229_ = v___y_5241_;
v___y_5230_ = v___y_5240_;
v___y_5231_ = v___y_5242_;
v___y_5232_ = v___y_5243_;
v___y_5233_ = v_ownRoots_5251_;
v___y_5234_ = v___y_5244_;
v___y_5235_ = v___x_5272_;
goto v___jp_5227_;
}
}
}
}
}
else
{
lean_object* v_a_5274_; lean_object* v___x_5276_; uint8_t v_isShared_5277_; uint8_t v_isSharedCheck_5281_; 
lean_dec_ref(v_ownRoots_5251_);
lean_dec_ref(v___y_5244_);
lean_dec_ref(v___y_5243_);
lean_dec_ref(v___y_5242_);
lean_dec_ref(v___y_5241_);
lean_dec_ref(v___y_5240_);
lean_dec_ref(v___y_5239_);
lean_del_object(v___x_4726_);
lean_dec(v_fst_4724_);
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_del_object(v___x_4655_);
lean_dec_ref(v_dir_4631_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5274_ = lean_ctor_get(v___x_5252_, 0);
v_isSharedCheck_5281_ = !lean_is_exclusive(v___x_5252_);
if (v_isSharedCheck_5281_ == 0)
{
v___x_5276_ = v___x_5252_;
v_isShared_5277_ = v_isSharedCheck_5281_;
goto v_resetjp_5275_;
}
else
{
lean_inc(v_a_5274_);
lean_dec(v___x_5252_);
v___x_5276_ = lean_box(0);
v_isShared_5277_ = v_isSharedCheck_5281_;
goto v_resetjp_5275_;
}
v_resetjp_5275_:
{
lean_object* v___x_5279_; 
if (v_isShared_5277_ == 0)
{
v___x_5279_ = v___x_5276_;
goto v_reusejp_5278_;
}
else
{
lean_object* v_reuseFailAlloc_5280_; 
v_reuseFailAlloc_5280_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5280_, 0, v_a_5274_);
v___x_5279_ = v_reuseFailAlloc_5280_;
goto v_reusejp_5278_;
}
v_reusejp_5278_:
{
return v___x_5279_;
}
}
}
}
v___jp_5282_:
{
lean_object* v_buckets_5289_; lean_object* v___x_5290_; lean_object* v_otherLanguages_5291_; lean_object* v___x_5292_; uint8_t v___x_5293_; 
v_buckets_5289_ = lean_ctor_get(v___y_5284_, 1);
v___x_5290_ = lean_array_to_list(v___y_5288_);
v_otherLanguages_5291_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_5290_, v___x_4643_);
lean_dec(v___x_5290_);
v___x_5292_ = lean_array_get_size(v_buckets_5289_);
v___x_5293_ = lean_nat_dec_lt(v___x_4546_, v___x_5292_);
if (v___x_5293_ == 0)
{
v___y_5239_ = v___y_5283_;
v___y_5240_ = v___y_5285_;
v___y_5241_ = v___y_5284_;
v___y_5242_ = v_otherLanguages_5291_;
v___y_5243_ = v___y_5286_;
v___y_5244_ = v___y_5287_;
v___y_5245_ = v___x_4629_;
goto v___jp_5238_;
}
else
{
size_t v___x_5294_; lean_object* v___x_5295_; 
v___x_5294_ = lean_usize_of_nat(v___x_5292_);
v___x_5295_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_5289_, v___x_5294_, v___x_4658_, v___x_4629_);
v___y_5239_ = v___y_5283_;
v___y_5240_ = v___y_5285_;
v___y_5241_ = v___y_5284_;
v___y_5242_ = v_otherLanguages_5291_;
v___y_5243_ = v___y_5286_;
v___y_5244_ = v___y_5287_;
v___y_5245_ = v___x_5295_;
goto v___jp_5238_;
}
}
v___jp_5296_:
{
lean_object* v___x_5303_; lean_object* v___x_5304_; uint8_t v___x_5305_; 
v___x_5303_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__23));
v___x_5304_ = lean_array_get_size(v___y_5302_);
v___x_5305_ = lean_nat_dec_lt(v___x_4546_, v___x_5304_);
if (v___x_5305_ == 0)
{
lean_dec_ref(v___y_5302_);
v___y_5283_ = v___y_5297_;
v___y_5284_ = v___y_5299_;
v___y_5285_ = v___y_5298_;
v___y_5286_ = v___y_5300_;
v___y_5287_ = v___y_5301_;
v___y_5288_ = v___x_5303_;
goto v___jp_5282_;
}
else
{
size_t v___x_5306_; lean_object* v___x_5307_; 
v___x_5306_ = lean_usize_of_nat(v___x_5304_);
v___x_5307_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(v___y_5302_, v___x_4658_, v___x_5306_, v___x_5303_);
lean_dec_ref(v___y_5302_);
v___y_5283_ = v___y_5297_;
v___y_5284_ = v___y_5299_;
v___y_5285_ = v___y_5298_;
v___y_5286_ = v___y_5300_;
v___y_5287_ = v___y_5301_;
v___y_5288_ = v___x_5307_;
goto v___jp_5282_;
}
}
v___jp_5308_:
{
lean_object* v___x_5314_; lean_object* v___x_5315_; lean_object* v___x_5316_; uint8_t v___x_5317_; 
v___x_5314_ = lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Verify_obligations_spec__19(v___y_5313_, v_verified_4989_);
lean_dec(v___y_5313_);
v___x_5315_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_5314_, v___x_4643_);
lean_dec(v___x_5314_);
v___x_5316_ = lean_array_get_size(v_languages_4622_);
v___x_5317_ = lean_nat_dec_lt(v___x_4546_, v___x_5316_);
if (v___x_5317_ == 0)
{
v___y_5297_ = v___y_5309_;
v___y_5298_ = v___y_5310_;
v___y_5299_ = v___x_5315_;
v___y_5300_ = v___y_5311_;
v___y_5301_ = v___y_5312_;
v___y_5302_ = v_verified_4989_;
goto v___jp_5296_;
}
else
{
uint8_t v___x_5318_; 
v___x_5318_ = lean_nat_dec_le(v___x_5316_, v___x_5316_);
if (v___x_5318_ == 0)
{
if (v___x_5317_ == 0)
{
v___y_5297_ = v___y_5309_;
v___y_5298_ = v___y_5310_;
v___y_5299_ = v___x_5315_;
v___y_5300_ = v___y_5311_;
v___y_5301_ = v___y_5312_;
v___y_5302_ = v_verified_4989_;
goto v___jp_5296_;
}
else
{
size_t v___x_5319_; lean_object* v___x_5320_; 
v___x_5319_ = lean_usize_of_nat(v___x_5316_);
v___x_5320_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49(v_backend_4524_, v_languages_4622_, v___x_4658_, v___x_5319_, v_verified_4989_);
v___y_5297_ = v___y_5309_;
v___y_5298_ = v___y_5310_;
v___y_5299_ = v___x_5315_;
v___y_5300_ = v___y_5311_;
v___y_5301_ = v___y_5312_;
v___y_5302_ = v___x_5320_;
goto v___jp_5296_;
}
}
else
{
size_t v___x_5321_; lean_object* v___x_5322_; 
v___x_5321_ = lean_usize_of_nat(v___x_5316_);
v___x_5322_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_obligations_spec__49(v_backend_4524_, v_languages_4622_, v___x_4658_, v___x_5321_, v_verified_4989_);
v___y_5297_ = v___y_5309_;
v___y_5298_ = v___y_5310_;
v___y_5299_ = v___x_5315_;
v___y_5300_ = v___y_5311_;
v___y_5301_ = v___y_5312_;
v___y_5302_ = v___x_5322_;
goto v___jp_5296_;
}
}
}
v___jp_5323_:
{
lean_object* v___x_5326_; lean_object* v___x_5327_; lean_object* v_buckets_5328_; lean_object* v___x_5329_; lean_object* v_proofImports_5330_; lean_object* v___x_5331_; uint8_t v___x_5332_; 
v___x_5326_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__16(v___x_4637_, v___x_4629_);
v___x_5327_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_5326_, v___x_4643_);
lean_dec(v___x_5326_);
v_buckets_5328_ = lean_ctor_get(v___x_5327_, 1);
lean_inc_ref(v_buckets_5328_);
v___x_5329_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Verify_obligations_spec__18(v___x_4640_, v___x_4629_);
v_proofImports_5330_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__0_spec__0___redArg(v___x_5329_, v___x_4643_);
lean_dec(v___x_5329_);
v___x_5331_ = lean_array_get_size(v_buckets_5328_);
v___x_5332_ = lean_nat_dec_lt(v___x_4546_, v___x_5331_);
if (v___x_5332_ == 0)
{
lean_dec_ref(v_buckets_5328_);
v___y_5309_ = v___x_5327_;
v___y_5310_ = v_verified_5325_;
v___y_5311_ = v_proofImports_5330_;
v___y_5312_ = v_built_5324_;
v___y_5313_ = v___x_4629_;
goto v___jp_5308_;
}
else
{
size_t v___x_5333_; lean_object* v___x_5334_; 
v___x_5333_ = lean_usize_of_nat(v___x_5331_);
v___x_5334_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_5328_, v___x_5333_, v___x_4658_, v___x_4629_);
lean_dec_ref(v_buckets_5328_);
v___y_5309_ = v___x_5327_;
v___y_5310_ = v_verified_5325_;
v___y_5311_ = v_proofImports_5330_;
v___y_5312_ = v_built_5324_;
v___y_5313_ = v___x_5334_;
goto v___jp_5308_;
}
}
}
}
}
}
else
{
lean_object* v_a_5483_; lean_object* v___x_5485_; uint8_t v_isShared_5486_; uint8_t v_isSharedCheck_5490_; 
lean_del_object(v___x_4706_);
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5483_ = lean_ctor_get(v___x_4704_, 0);
v_isSharedCheck_5490_ = !lean_is_exclusive(v___x_4704_);
if (v_isSharedCheck_5490_ == 0)
{
v___x_5485_ = v___x_4704_;
v_isShared_5486_ = v_isSharedCheck_5490_;
goto v_resetjp_5484_;
}
else
{
lean_inc(v_a_5483_);
lean_dec(v___x_4704_);
v___x_5485_ = lean_box(0);
v_isShared_5486_ = v_isSharedCheck_5490_;
goto v_resetjp_5484_;
}
v_resetjp_5484_:
{
lean_object* v___x_5488_; 
if (v_isShared_5486_ == 0)
{
v___x_5488_ = v___x_5485_;
goto v_reusejp_5487_;
}
else
{
lean_object* v_reuseFailAlloc_5489_; 
v_reuseFailAlloc_5489_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5489_, 0, v_a_5483_);
v___x_5488_ = v_reuseFailAlloc_5489_;
goto v_reusejp_5487_;
}
v_reusejp_5487_:
{
return v___x_5488_;
}
}
}
}
}
}
}
else
{
lean_object* v_a_5495_; lean_object* v___x_5497_; uint8_t v_isShared_5498_; uint8_t v_isSharedCheck_5502_; 
lean_dec_ref(v___x_4683_);
lean_dec_ref(v___x_4680_);
lean_dec_ref(v_modules_4677_);
lean_dec(v_a_4676_);
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5495_ = lean_ctor_get(v___x_4685_, 0);
v_isSharedCheck_5502_ = !lean_is_exclusive(v___x_4685_);
if (v_isSharedCheck_5502_ == 0)
{
v___x_5497_ = v___x_4685_;
v_isShared_5498_ = v_isSharedCheck_5502_;
goto v_resetjp_5496_;
}
else
{
lean_inc(v_a_5495_);
lean_dec(v___x_4685_);
v___x_5497_ = lean_box(0);
v_isShared_5498_ = v_isSharedCheck_5502_;
goto v_resetjp_5496_;
}
v_resetjp_5496_:
{
lean_object* v___x_5500_; 
if (v_isShared_5498_ == 0)
{
v___x_5500_ = v___x_5497_;
goto v_reusejp_5499_;
}
else
{
lean_object* v_reuseFailAlloc_5501_; 
v_reuseFailAlloc_5501_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5501_, 0, v_a_5495_);
v___x_5500_ = v_reuseFailAlloc_5501_;
goto v_reusejp_5499_;
}
v_reusejp_5499_:
{
return v___x_5500_;
}
}
}
}
else
{
lean_object* v_a_5503_; lean_object* v___x_5505_; uint8_t v_isShared_5506_; uint8_t v_isSharedCheck_5510_; 
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5503_ = lean_ctor_get(v___x_4675_, 0);
v_isSharedCheck_5510_ = !lean_is_exclusive(v___x_4675_);
if (v_isSharedCheck_5510_ == 0)
{
v___x_5505_ = v___x_4675_;
v_isShared_5506_ = v_isSharedCheck_5510_;
goto v_resetjp_5504_;
}
else
{
lean_inc(v_a_5503_);
lean_dec(v___x_4675_);
v___x_5505_ = lean_box(0);
v_isShared_5506_ = v_isSharedCheck_5510_;
goto v_resetjp_5504_;
}
v_resetjp_5504_:
{
lean_object* v___x_5508_; 
if (v_isShared_5506_ == 0)
{
v___x_5508_ = v___x_5505_;
goto v_reusejp_5507_;
}
else
{
lean_object* v_reuseFailAlloc_5509_; 
v_reuseFailAlloc_5509_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5509_, 0, v_a_5503_);
v___x_5508_ = v_reuseFailAlloc_5509_;
goto v_reusejp_5507_;
}
v_reusejp_5507_:
{
return v___x_5508_;
}
}
}
}
}
}
else
{
lean_object* v_a_5512_; lean_object* v___x_5514_; uint8_t v_isShared_5515_; uint8_t v_isSharedCheck_5519_; 
lean_del_object(v___x_4655_);
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5512_ = lean_ctor_get(v___x_4659_, 0);
v_isSharedCheck_5519_ = !lean_is_exclusive(v___x_4659_);
if (v_isSharedCheck_5519_ == 0)
{
v___x_5514_ = v___x_4659_;
v_isShared_5515_ = v_isSharedCheck_5519_;
goto v_resetjp_5513_;
}
else
{
lean_inc(v_a_5512_);
lean_dec(v___x_4659_);
v___x_5514_ = lean_box(0);
v_isShared_5515_ = v_isSharedCheck_5519_;
goto v_resetjp_5513_;
}
v_resetjp_5513_:
{
lean_object* v___x_5517_; 
if (v_isShared_5515_ == 0)
{
v___x_5517_ = v___x_5514_;
goto v_reusejp_5516_;
}
else
{
lean_object* v_reuseFailAlloc_5518_; 
v_reuseFailAlloc_5518_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5518_, 0, v_a_5512_);
v___x_5517_ = v_reuseFailAlloc_5518_;
goto v_reusejp_5516_;
}
v_reusejp_5516_:
{
return v___x_5517_;
}
}
}
}
}
else
{
lean_object* v_a_5522_; lean_object* v___x_5524_; uint8_t v_isShared_5525_; uint8_t v_isSharedCheck_5529_; 
lean_dec(v___x_4640_);
lean_dec(v___x_4637_);
lean_dec_ref(v_dir_4631_);
lean_dec(v___x_4628_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4587_);
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5522_ = lean_ctor_get(v___x_4652_, 0);
v_isSharedCheck_5529_ = !lean_is_exclusive(v___x_4652_);
if (v_isSharedCheck_5529_ == 0)
{
v___x_5524_ = v___x_4652_;
v_isShared_5525_ = v_isSharedCheck_5529_;
goto v_resetjp_5523_;
}
else
{
lean_inc(v_a_5522_);
lean_dec(v___x_4652_);
v___x_5524_ = lean_box(0);
v_isShared_5525_ = v_isSharedCheck_5529_;
goto v_resetjp_5523_;
}
v_resetjp_5523_:
{
lean_object* v___x_5527_; 
if (v_isShared_5525_ == 0)
{
v___x_5527_ = v___x_5524_;
goto v_reusejp_5526_;
}
else
{
lean_object* v_reuseFailAlloc_5528_; 
v_reuseFailAlloc_5528_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5528_, 0, v_a_5522_);
v___x_5527_ = v_reuseFailAlloc_5528_;
goto v_reusejp_5526_;
}
v_reusejp_5526_:
{
return v___x_5527_;
}
}
}
v___jp_4591_:
{
lean_object* v___x_4594_; 
v___x_4594_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(v_backend_4524_, v_scan_4527_, v_a_4587_);
if (lean_obj_tag(v___x_4594_) == 0)
{
lean_object* v_a_4595_; lean_object* v___x_4597_; uint8_t v_isShared_4598_; uint8_t v_isSharedCheck_4613_; 
v_a_4595_ = lean_ctor_get(v___x_4594_, 0);
v_isSharedCheck_4613_ = !lean_is_exclusive(v___x_4594_);
if (v_isSharedCheck_4613_ == 0)
{
v___x_4597_ = v___x_4594_;
v_isShared_4598_ = v_isSharedCheck_4613_;
goto v_resetjp_4596_;
}
else
{
lean_inc(v_a_4595_);
lean_dec(v___x_4594_);
v___x_4597_ = lean_box(0);
v_isShared_4598_ = v_isSharedCheck_4613_;
goto v_resetjp_4596_;
}
v_resetjp_4596_:
{
lean_object* v___x_4599_; lean_object* v___x_4600_; lean_object* v___x_4601_; lean_object* v___x_4602_; lean_object* v___x_4603_; lean_object* v___x_4604_; lean_object* v___x_4605_; uint32_t v___x_4606_; lean_object* v___x_4608_; 
v___x_4599_ = lean_box(0);
v___x_4600_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__1));
v___x_4601_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_4601_, 0, v_a_4595_);
lean_ctor_set(v___x_4601_, 1, v___x_4599_);
lean_ctor_set(v___x_4601_, 2, v___x_4600_);
lean_ctor_set(v___x_4601_, 3, v___y_4592_);
v___x_4602_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4602_, 0, v___x_4601_);
v___x_4603_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4603_, 0, v_scan_4527_);
lean_ctor_set(v___x_4603_, 1, v_a_4565_);
v___x_4604_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4604_, 0, v___x_4603_);
v___x_4605_ = lean_alloc_ctor(0, 2, 4);
lean_ctor_set(v___x_4605_, 0, v___x_4602_);
lean_ctor_set(v___x_4605_, 1, v___x_4604_);
v___x_4606_ = lean_unbox_uint32(v___y_4593_);
lean_dec(v___y_4593_);
lean_ctor_set_uint32(v___x_4605_, sizeof(void*)*2, v___x_4606_);
if (v_isShared_4590_ == 0)
{
lean_ctor_set(v___x_4589_, 0, v___x_4605_);
v___x_4608_ = v___x_4589_;
goto v_reusejp_4607_;
}
else
{
lean_object* v_reuseFailAlloc_4612_; 
v_reuseFailAlloc_4612_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4612_, 0, v___x_4605_);
v___x_4608_ = v_reuseFailAlloc_4612_;
goto v_reusejp_4607_;
}
v_reusejp_4607_:
{
lean_object* v___x_4610_; 
if (v_isShared_4598_ == 0)
{
lean_ctor_set(v___x_4597_, 0, v___x_4608_);
v___x_4610_ = v___x_4597_;
goto v_reusejp_4609_;
}
else
{
lean_object* v_reuseFailAlloc_4611_; 
v_reuseFailAlloc_4611_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4611_, 0, v___x_4608_);
v___x_4610_ = v_reuseFailAlloc_4611_;
goto v_reusejp_4609_;
}
v_reusejp_4609_:
{
return v___x_4610_;
}
}
}
}
else
{
lean_object* v_a_4614_; lean_object* v___x_4616_; uint8_t v_isShared_4617_; uint8_t v_isSharedCheck_4621_; 
lean_dec(v___y_4593_);
lean_dec(v___y_4592_);
lean_del_object(v___x_4589_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
v_a_4614_ = lean_ctor_get(v___x_4594_, 0);
v_isSharedCheck_4621_ = !lean_is_exclusive(v___x_4594_);
if (v_isSharedCheck_4621_ == 0)
{
v___x_4616_ = v___x_4594_;
v_isShared_4617_ = v_isSharedCheck_4621_;
goto v_resetjp_4615_;
}
else
{
lean_inc(v_a_4614_);
lean_dec(v___x_4594_);
v___x_4616_ = lean_box(0);
v_isShared_4617_ = v_isSharedCheck_4621_;
goto v_resetjp_4615_;
}
v_resetjp_4615_:
{
lean_object* v___x_4619_; 
if (v_isShared_4617_ == 0)
{
v___x_4619_ = v___x_4616_;
goto v_reusejp_4618_;
}
else
{
lean_object* v_reuseFailAlloc_4620_; 
v_reuseFailAlloc_4620_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4620_, 0, v_a_4614_);
v___x_4619_ = v_reuseFailAlloc_4620_;
goto v_reusejp_4618_;
}
v_reusejp_4618_:
{
return v___x_4619_;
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
lean_object* v_a_5532_; lean_object* v___x_5534_; uint8_t v_isShared_5535_; uint8_t v_isSharedCheck_5539_; 
lean_dec_ref(v_root_4567_);
lean_dec(v_a_4565_);
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5532_ = lean_ctor_get(v___x_4571_, 0);
v_isSharedCheck_5539_ = !lean_is_exclusive(v___x_4571_);
if (v_isSharedCheck_5539_ == 0)
{
v___x_5534_ = v___x_4571_;
v_isShared_5535_ = v_isSharedCheck_5539_;
goto v_resetjp_5533_;
}
else
{
lean_inc(v_a_5532_);
lean_dec(v___x_4571_);
v___x_5534_ = lean_box(0);
v_isShared_5535_ = v_isSharedCheck_5539_;
goto v_resetjp_5533_;
}
v_resetjp_5533_:
{
lean_object* v___x_5537_; 
if (v_isShared_5535_ == 0)
{
v___x_5537_ = v___x_5534_;
goto v_reusejp_5536_;
}
else
{
lean_object* v_reuseFailAlloc_5538_; 
v_reuseFailAlloc_5538_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5538_, 0, v_a_5532_);
v___x_5537_ = v_reuseFailAlloc_5538_;
goto v_reusejp_5536_;
}
v_reusejp_5536_:
{
return v___x_5537_;
}
}
}
}
}
}
else
{
lean_object* v_a_5541_; lean_object* v___x_5543_; uint8_t v_isShared_5544_; uint8_t v_isSharedCheck_5548_; 
lean_dec_ref(v_scan_4527_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v_a_5541_ = lean_ctor_get(v___x_4549_, 0);
v_isSharedCheck_5548_ = !lean_is_exclusive(v___x_4549_);
if (v_isSharedCheck_5548_ == 0)
{
v___x_5543_ = v___x_4549_;
v_isShared_5544_ = v_isSharedCheck_5548_;
goto v_resetjp_5542_;
}
else
{
lean_inc(v_a_5541_);
lean_dec(v___x_4549_);
v___x_5543_ = lean_box(0);
v_isShared_5544_ = v_isSharedCheck_5548_;
goto v_resetjp_5542_;
}
v_resetjp_5542_:
{
lean_object* v___x_5546_; 
if (v_isShared_5544_ == 0)
{
v___x_5546_ = v___x_5543_;
goto v_reusejp_5545_;
}
else
{
lean_object* v_reuseFailAlloc_5547_; 
v_reuseFailAlloc_5547_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5547_, 0, v_a_5541_);
v___x_5546_ = v_reuseFailAlloc_5547_;
goto v_reusejp_5545_;
}
v_reusejp_5545_:
{
return v___x_5546_;
}
}
}
}
else
{
lean_object* v___x_5549_; lean_object* v___x_5550_; 
lean_dec_ref(v_synced_4528_);
lean_dec_ref(v_scan_4527_);
lean_dec(v_state_4526_);
lean_dec_ref(v_ctx_4525_);
lean_dec_ref(v_backend_4524_);
v___x_5549_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___closed__25));
v___x_5550_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5550_, 0, v___x_5549_);
return v___x_5550_;
}
v___jp_4531_:
{
lean_object* v___x_4533_; lean_object* v___x_4534_; lean_object* v___x_4535_; lean_object* v___x_4536_; lean_object* v___x_4537_; lean_object* v___x_4538_; 
v___x_4533_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Verify_obligations_spec__36_spec__48___closed__0));
v___x_4534_ = lean_string_append(v___x_4533_, v_stdout_4532_);
lean_dec_ref(v_stdout_4532_);
v___x_4535_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Verify_0__Leanfran_Embed_Verify_mentions___closed__0));
v___x_4536_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_4534_, v___x_4535_);
v___x_4537_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4537_, 0, v___x_4536_);
v___x_4538_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4538_, 0, v___x_4537_);
return v___x_4538_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations___boxed(lean_object* v_backend_5551_, lean_object* v_ctx_5552_, lean_object* v_state_5553_, lean_object* v_scan_5554_, lean_object* v_synced_5555_, lean_object* v_require_5556_, lean_object* v_a_5557_){
_start:
{
uint8_t v_require_boxed_5558_; lean_object* v_res_5559_; 
v_require_boxed_5558_ = lean_unbox(v_require_5556_);
v_res_5559_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_obligations(v_backend_5551_, v_ctx_5552_, v_state_5553_, v_scan_5554_, v_synced_5555_, v_require_boxed_5558_);
return v_res_5559_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5(lean_object* v_ctx_5560_, lean_object* v_dir_5561_, lean_object* v_kept_5562_, lean_object* v_as_5563_, lean_object* v_as_x27_5564_, lean_object* v_b_5565_, lean_object* v_a_5566_){
_start:
{
lean_object* v___x_5568_; 
v___x_5568_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___redArg(v_ctx_5560_, v_dir_5561_, v_kept_5562_, v_as_x27_5564_, v_b_5565_);
return v___x_5568_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5___boxed(lean_object* v_ctx_5569_, lean_object* v_dir_5570_, lean_object* v_kept_5571_, lean_object* v_as_5572_, lean_object* v_as_x27_5573_, lean_object* v_b_5574_, lean_object* v_a_5575_, lean_object* v___y_5576_){
_start:
{
lean_object* v_res_5577_; 
v_res_5577_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Verify_obligations_spec__5(v_ctx_5569_, v_dir_5570_, v_kept_5571_, v_as_5572_, v_as_x27_5573_, v_b_5574_, v_a_5575_);
lean_dec(v_as_x27_5573_);
lean_dec(v_as_5572_);
lean_dec_ref(v_kept_5571_);
return v_res_5577_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17(lean_object* v___x_5578_, lean_object* v_a_5579_, lean_object* v___x_5580_, lean_object* v___x_5581_, lean_object* v___x_5582_, lean_object* v_inst_5583_, lean_object* v_a_5584_){
_start:
{
lean_object* v___x_5586_; 
v___x_5586_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___redArg(v___x_5578_, v_a_5579_, v___x_5580_, v___x_5581_, v___x_5582_, v_a_5584_);
return v___x_5586_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17___boxed(lean_object* v___x_5587_, lean_object* v_a_5588_, lean_object* v___x_5589_, lean_object* v___x_5590_, lean_object* v___x_5591_, lean_object* v_inst_5592_, lean_object* v_a_5593_, lean_object* v___y_5594_){
_start:
{
lean_object* v_res_5595_; 
v_res_5595_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17(v___x_5587_, v_a_5588_, v___x_5589_, v___x_5590_, v___x_5591_, v_inst_5592_, v_a_5593_);
lean_dec_ref(v___x_5591_);
lean_dec(v___x_5590_);
lean_dec_ref(v___x_5589_);
lean_dec_ref(v_a_5588_);
lean_dec_ref(v___x_5587_);
return v_res_5595_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21(lean_object* v___x_5596_, lean_object* v___x_5597_, lean_object* v___x_5598_, lean_object* v_inst_5599_, lean_object* v_a_5600_){
_start:
{
lean_object* v___x_5601_; 
v___x_5601_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___redArg(v___x_5596_, v___x_5597_, v___x_5598_, v_a_5600_);
return v___x_5601_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21___boxed(lean_object* v___x_5602_, lean_object* v___x_5603_, lean_object* v___x_5604_, lean_object* v_inst_5605_, lean_object* v_a_5606_){
_start:
{
lean_object* v_res_5607_; 
v_res_5607_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__21(v___x_5602_, v___x_5603_, v___x_5604_, v_inst_5605_, v_a_5606_);
lean_dec_ref(v___x_5604_);
lean_dec_ref(v___x_5603_);
lean_dec_ref(v___x_5602_);
return v_res_5607_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25(lean_object* v_00_u03b2_5608_, lean_object* v_m_5609_, lean_object* v_a_5610_, lean_object* v_b_5611_){
_start:
{
lean_object* v___x_5612_; 
v___x_5612_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25___redArg(v_m_5609_, v_a_5610_, v_b_5611_);
return v___x_5612_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27(lean_object* v_00_u03b2_5613_, lean_object* v_m_5614_, lean_object* v_a_5615_, lean_object* v_fallback_5616_){
_start:
{
lean_object* v___x_5617_; 
v___x_5617_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___redArg(v_m_5614_, v_a_5615_, v_fallback_5616_);
return v___x_5617_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27___boxed(lean_object* v_00_u03b2_5618_, lean_object* v_m_5619_, lean_object* v_a_5620_, lean_object* v_fallback_5621_){
_start:
{
lean_object* v_res_5622_; 
v_res_5622_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27(v_00_u03b2_5618_, v_m_5619_, v_a_5620_, v_fallback_5621_);
lean_dec(v_fallback_5621_);
lean_dec_ref(v_a_5620_);
lean_dec_ref(v_m_5619_);
return v_res_5622_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28(lean_object* v_00_u03b2_5623_, lean_object* v_m_5624_, lean_object* v_a_5625_){
_start:
{
lean_object* v___x_5626_; 
v___x_5626_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___redArg(v_m_5624_, v_a_5625_);
return v___x_5626_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28___boxed(lean_object* v_00_u03b2_5627_, lean_object* v_m_5628_, lean_object* v_a_5629_){
_start:
{
lean_object* v_res_5630_; 
v_res_5630_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28(v_00_u03b2_5627_, v_m_5628_, v_a_5629_);
lean_dec_ref(v_a_5629_);
lean_dec_ref(v_m_5628_);
return v_res_5630_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11(lean_object* v_as_5631_, lean_object* v_as_x27_5632_, lean_object* v_b_5633_, lean_object* v_a_5634_){
_start:
{
lean_object* v___x_5635_; 
v___x_5635_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___redArg(v_as_x27_5632_, v_b_5633_);
return v___x_5635_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11___boxed(lean_object* v_as_5636_, lean_object* v_as_x27_5637_, lean_object* v_b_5638_, lean_object* v_a_5639_){
_start:
{
lean_object* v_res_5640_; 
v_res_5640_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00Leanfran_Embed_Verify_obligations_spec__10_spec__11(v_as_5636_, v_as_x27_5637_, v_b_5638_, v_a_5639_);
lean_dec(v_as_x27_5637_);
lean_dec(v_as_5636_);
return v_res_5640_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20(lean_object* v___x_5641_, lean_object* v___x_5642_, lean_object* v___x_5643_, lean_object* v_a_5644_, lean_object* v___x_5645_, lean_object* v_inst_5646_, lean_object* v_a_5647_){
_start:
{
lean_object* v___x_5649_; 
v___x_5649_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___redArg(v___x_5641_, v___x_5642_, v___x_5643_, v_a_5644_, v___x_5645_, v_a_5647_);
return v___x_5649_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20___boxed(lean_object* v___x_5650_, lean_object* v___x_5651_, lean_object* v___x_5652_, lean_object* v_a_5653_, lean_object* v___x_5654_, lean_object* v_inst_5655_, lean_object* v_a_5656_, lean_object* v___y_5657_){
_start:
{
lean_object* v_res_5658_; 
v_res_5658_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Verify_obligations_spec__17_spec__20(v___x_5650_, v___x_5651_, v___x_5652_, v_a_5653_, v___x_5654_, v_inst_5655_, v_a_5656_);
lean_dec_ref(v___x_5654_);
lean_dec_ref(v_a_5653_);
lean_dec_ref(v___x_5652_);
lean_dec_ref(v___x_5651_);
lean_dec(v___x_5650_);
return v_res_5658_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30(lean_object* v_00_u03b2_5659_, lean_object* v_a_5660_, lean_object* v_x_5661_){
_start:
{
uint8_t v___x_5662_; 
v___x_5662_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___redArg(v_a_5660_, v_x_5661_);
return v___x_5662_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30___boxed(lean_object* v_00_u03b2_5663_, lean_object* v_a_5664_, lean_object* v_x_5665_){
_start:
{
uint8_t v_res_5666_; lean_object* v_r_5667_; 
v_res_5666_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__30(v_00_u03b2_5663_, v_a_5664_, v_x_5665_);
lean_dec(v_x_5665_);
lean_dec_ref(v_a_5664_);
v_r_5667_ = lean_box(v_res_5666_);
return v_r_5667_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31(lean_object* v_00_u03b2_5668_, lean_object* v_data_5669_){
_start:
{
lean_object* v___x_5670_; 
v___x_5670_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31___redArg(v_data_5669_);
return v___x_5670_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32(lean_object* v_00_u03b2_5671_, lean_object* v_a_5672_, lean_object* v_b_5673_, lean_object* v_x_5674_){
_start:
{
lean_object* v___x_5675_; 
v___x_5675_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_replace___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__32___redArg(v_a_5672_, v_b_5673_, v_x_5674_);
return v___x_5675_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35(lean_object* v_00_u03b2_5676_, lean_object* v_a_5677_, lean_object* v_fallback_5678_, lean_object* v_x_5679_){
_start:
{
lean_object* v___x_5680_; 
v___x_5680_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___redArg(v_a_5677_, v_fallback_5678_, v_x_5679_);
return v___x_5680_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35___boxed(lean_object* v_00_u03b2_5681_, lean_object* v_a_5682_, lean_object* v_fallback_5683_, lean_object* v_x_5684_){
_start:
{
lean_object* v_res_5685_; 
v_res_5685_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Embed_Verify_obligations_spec__27_spec__35(v_00_u03b2_5681_, v_a_5682_, v_fallback_5683_, v_x_5684_);
lean_dec(v_x_5684_);
lean_dec(v_fallback_5683_);
lean_dec_ref(v_a_5682_);
return v_res_5685_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37(lean_object* v_00_u03b2_5686_, lean_object* v_a_5687_, lean_object* v_x_5688_){
_start:
{
lean_object* v___x_5689_; 
v___x_5689_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___redArg(v_a_5687_, v_x_5688_);
return v___x_5689_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37___boxed(lean_object* v_00_u03b2_5690_, lean_object* v_a_5691_, lean_object* v_x_5692_){
_start:
{
lean_object* v_res_5693_; 
v_res_5693_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_get_x3f___at___00Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Leanfran_Embed_Verify_obligations_spec__28_spec__37(v_00_u03b2_5690_, v_a_5691_, v_x_5692_);
lean_dec(v_x_5692_);
lean_dec_ref(v_a_5691_);
return v_res_5693_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32(lean_object* v_00_u03b2_5694_, lean_object* v_i_5695_, lean_object* v_source_5696_, lean_object* v_target_5697_){
_start:
{
lean_object* v___x_5698_; 
v___x_5698_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32___redArg(v_i_5695_, v_source_5696_, v_target_5697_);
return v___x_5698_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61(lean_object* v_00_u03b2_5699_, lean_object* v_x_5700_, lean_object* v_x_5701_){
_start:
{
lean_object* v___x_5702_; 
v___x_5702_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insert___at___00Leanfran_Embed_Verify_obligations_spec__25_spec__31_spec__32_spec__61___redArg(v_x_5700_, v_x_5701_);
return v___x_5702_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Sync(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Models(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Verify(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Sync(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Models(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
