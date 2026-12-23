// Lean compiler output
// Module: Leanfran.Embed.Workspace
// Imports: public import Init public meta import Init public import Leanfran.Embed.Backend public import Leanfran.Embed.Diagnostics public import Leanfran.Embed.Support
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
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_objFields(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_data(lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
extern lean_object* l_Lean_versionString;
uint8_t l_System_FilePath_isAbsolute(lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_System_FilePath_walkDir(lean_object*, lean_object*);
lean_object* l_System_FilePath_extension(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
lean_object* lean_io_remove_file(lean_object*);
lean_object* l_System_FilePath_parent(lean_object*);
uint8_t l_System_FilePath_isDir(lean_object*);
lean_object* lean_io_read_dir(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_IO_FS_DirEntry_path(lean_object*);
lean_object* l_System_FilePath_fileStem(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(lean_object*);
lean_object* lean_io_symlink_metadata(lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
uint8_t l_IO_FS_instBEqFileType_beq(uint8_t, uint8_t);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Array_toJson___at___00Lean_instToJsonPrintImportResult_toJson_spec__1(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0_spec__0(lean_object*);
lean_object* lean_io_getenv(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
lean_object* l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0___boxed(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlKey(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "{"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = " = "};
static const lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "}"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "\"\""};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__5_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagePath(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "path"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packageDirs(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packageDirs___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "lakefile.toml"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "lakefile.lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "\n[[require]]\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "could not run "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = " --version; leanfran needs Lean "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--version"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__4_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = " --version printed '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = "'; leanfran was built with Lean "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = ", so put that Lean on PATH"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "Lean version "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ")"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "version "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ","};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "lean-toolchain"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "leanprover/lean4:v"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = " selects "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = ", but leanfran was built with "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0(lean_object*, lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "lake "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = " exited with "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--no-ansi"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--verbose"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__5_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "build"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lake"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "lib"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "ir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "packagesDir = "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2(lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "leanfran-models.json"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "MATHLIB_NO_CACHE_ON_UPDATE"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "mathlib"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__2_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0(lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "packages"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "1"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "update"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "--keep-toolchain"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 48, .m_capacity = 48, .m_length = 47, .m_data = "lake exe cache get (the build cache of Mathlib)"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "exe"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "cache"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "get"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__6_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 89, .m_capacity = 89, .m_length = 88, .m_data = "lake exe cache get failed; it needs curl, a C compiler and the leantar of the toolchain "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = ", and "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "=1 builds Mathlib instead"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__12_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Workspace_build_spec__1(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "leanfran-requirements.toml"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "lake-manifest.json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0(lean_object* v_x_1_){
_start:
{
if (lean_obj_tag(v_x_1_) == 0)
{
uint8_t v___x_2_; 
v___x_2_ = 1;
return v___x_2_;
}
else
{
lean_object* v_head_3_; lean_object* v_tail_4_; uint32_t v___x_30_; uint32_t v___x_31_; uint8_t v___x_32_; 
v_head_3_ = lean_ctor_get(v_x_1_, 0);
v_tail_4_ = lean_ctor_get(v_x_1_, 1);
v___x_30_ = 65;
v___x_31_ = lean_unbox_uint32(v_head_3_);
v___x_32_ = lean_uint32_dec_le(v___x_30_, v___x_31_);
if (v___x_32_ == 0)
{
goto v___jp_22_;
}
else
{
uint32_t v___x_33_; uint32_t v___x_34_; uint8_t v___x_35_; 
v___x_33_ = 90;
v___x_34_ = lean_unbox_uint32(v_head_3_);
v___x_35_ = lean_uint32_dec_le(v___x_34_, v___x_33_);
if (v___x_35_ == 0)
{
goto v___jp_22_;
}
else
{
v_x_1_ = v_tail_4_;
goto _start;
}
}
v___jp_5_:
{
uint32_t v___x_6_; uint32_t v___x_7_; uint8_t v___x_8_; 
v___x_6_ = 95;
v___x_7_ = lean_unbox_uint32(v_head_3_);
v___x_8_ = lean_uint32_dec_eq(v___x_7_, v___x_6_);
if (v___x_8_ == 0)
{
uint32_t v___x_9_; uint32_t v___x_10_; uint8_t v___x_11_; 
v___x_9_ = 45;
v___x_10_ = lean_unbox_uint32(v_head_3_);
v___x_11_ = lean_uint32_dec_eq(v___x_10_, v___x_9_);
if (v___x_11_ == 0)
{
return v___x_11_;
}
else
{
v_x_1_ = v_tail_4_;
goto _start;
}
}
else
{
v_x_1_ = v_tail_4_;
goto _start;
}
}
v___jp_14_:
{
uint32_t v___x_15_; uint32_t v___x_16_; uint8_t v___x_17_; 
v___x_15_ = 48;
v___x_16_ = lean_unbox_uint32(v_head_3_);
v___x_17_ = lean_uint32_dec_le(v___x_15_, v___x_16_);
if (v___x_17_ == 0)
{
goto v___jp_5_;
}
else
{
uint32_t v___x_18_; uint32_t v___x_19_; uint8_t v___x_20_; 
v___x_18_ = 57;
v___x_19_ = lean_unbox_uint32(v_head_3_);
v___x_20_ = lean_uint32_dec_le(v___x_19_, v___x_18_);
if (v___x_20_ == 0)
{
goto v___jp_5_;
}
else
{
v_x_1_ = v_tail_4_;
goto _start;
}
}
}
v___jp_22_:
{
uint32_t v___x_23_; uint32_t v___x_24_; uint8_t v___x_25_; 
v___x_23_ = 97;
v___x_24_ = lean_unbox_uint32(v_head_3_);
v___x_25_ = lean_uint32_dec_le(v___x_23_, v___x_24_);
if (v___x_25_ == 0)
{
goto v___jp_14_;
}
else
{
uint32_t v___x_26_; uint32_t v___x_27_; uint8_t v___x_28_; 
v___x_26_ = 122;
v___x_27_ = lean_unbox_uint32(v_head_3_);
v___x_28_ = lean_uint32_dec_le(v___x_27_, v___x_26_);
if (v___x_28_ == 0)
{
goto v___jp_14_;
}
else
{
v_x_1_ = v_tail_4_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0___boxed(lean_object* v_x_37_){
_start:
{
uint8_t v_res_38_; lean_object* v_r_39_; 
v_res_38_ = lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0(v_x_37_);
lean_dec(v_x_37_);
v_r_39_ = lean_box(v_res_38_);
return v_r_39_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey(lean_object* v_key_40_){
_start:
{
lean_object* v___x_41_; lean_object* v___x_42_; uint8_t v___x_43_; 
v___x_41_ = lean_string_utf8_byte_size(v_key_40_);
v___x_42_ = lean_unsigned_to_nat(0u);
v___x_43_ = lean_nat_dec_eq(v___x_41_, v___x_42_);
if (v___x_43_ == 0)
{
lean_object* v___x_44_; uint8_t v___x_45_; 
v___x_44_ = lean_string_data(v_key_40_);
v___x_45_ = lp_leanfran_x2dcpp_List_all___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey_spec__0(v___x_44_);
lean_dec(v___x_44_);
return v___x_45_;
}
else
{
uint8_t v___x_46_; 
lean_dec_ref(v_key_40_);
v___x_46_ = 0;
return v___x_46_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey___boxed(lean_object* v_key_47_){
_start:
{
uint8_t v_res_48_; lean_object* v_r_49_; 
v_res_48_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey(v_key_47_);
v_r_49_ = lean_box(v_res_48_);
return v_r_49_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlKey(lean_object* v_key_50_){
_start:
{
uint8_t v___x_51_; 
lean_inc_ref(v_key_50_);
v___x_51_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_bareKey(v_key_50_);
if (v___x_51_ == 0)
{
lean_object* v___x_52_; lean_object* v___x_53_; 
v___x_52_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_52_, 0, v_key_50_);
v___x_53_ = l_Lean_Json_compress(v___x_52_);
return v___x_53_;
}
else
{
return v_key_50_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1(lean_object* v_a_59_, lean_object* v_a_60_){
_start:
{
if (lean_obj_tag(v_a_59_) == 0)
{
lean_object* v___x_61_; 
v___x_61_ = l_List_reverse___redArg(v_a_60_);
return v___x_61_;
}
else
{
lean_object* v_head_62_; lean_object* v_tail_63_; lean_object* v___x_65_; uint8_t v_isShared_66_; uint8_t v_isSharedCheck_78_; 
v_head_62_ = lean_ctor_get(v_a_59_, 0);
v_tail_63_ = lean_ctor_get(v_a_59_, 1);
v_isSharedCheck_78_ = !lean_is_exclusive(v_a_59_);
if (v_isSharedCheck_78_ == 0)
{
v___x_65_ = v_a_59_;
v_isShared_66_ = v_isSharedCheck_78_;
goto v_resetjp_64_;
}
else
{
lean_inc(v_tail_63_);
lean_inc(v_head_62_);
lean_dec(v_a_59_);
v___x_65_ = lean_box(0);
v_isShared_66_ = v_isSharedCheck_78_;
goto v_resetjp_64_;
}
v_resetjp_64_:
{
lean_object* v_fst_67_; lean_object* v_snd_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v___x_75_; 
v_fst_67_ = lean_ctor_get(v_head_62_, 0);
lean_inc(v_fst_67_);
v_snd_68_ = lean_ctor_get(v_head_62_, 1);
lean_inc(v_snd_68_);
lean_dec(v_head_62_);
v___x_69_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlKey(v_fst_67_);
v___x_70_ = ((lean_object*)(lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1___closed__0));
v___x_71_ = lean_string_append(v___x_69_, v___x_70_);
v___x_72_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(v_snd_68_);
v___x_73_ = lean_string_append(v___x_71_, v___x_72_);
lean_dec_ref(v___x_72_);
if (v_isShared_66_ == 0)
{
lean_ctor_set(v___x_65_, 1, v_a_60_);
lean_ctor_set(v___x_65_, 0, v___x_73_);
v___x_75_ = v___x_65_;
goto v_reusejp_74_;
}
else
{
lean_object* v_reuseFailAlloc_77_; 
v_reuseFailAlloc_77_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_77_, 0, v___x_73_);
lean_ctor_set(v_reuseFailAlloc_77_, 1, v_a_60_);
v___x_75_ = v_reuseFailAlloc_77_;
goto v_reusejp_74_;
}
v_reusejp_74_:
{
v_a_59_ = v_tail_63_;
v_a_60_ = v___x_75_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(lean_object* v_x_81_){
_start:
{
switch(lean_obj_tag(v_x_81_))
{
case 4:
{
lean_object* v_elems_82_; lean_object* v___x_83_; lean_object* v___x_84_; lean_object* v___x_85_; lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; lean_object* v___x_89_; lean_object* v___x_90_; lean_object* v___x_91_; 
v_elems_82_ = lean_ctor_get(v_x_81_, 0);
lean_inc_ref(v_elems_82_);
lean_dec_ref_known(v_x_81_, 1);
v___x_83_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__0));
v___x_84_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__1));
v___x_85_ = lean_array_to_list(v_elems_82_);
v___x_86_ = lean_box(0);
v___x_87_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__0(v___x_85_, v___x_86_);
v___x_88_ = l_String_intercalate(v___x_84_, v___x_87_);
v___x_89_ = lean_string_append(v___x_83_, v___x_88_);
lean_dec_ref(v___x_88_);
v___x_90_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__2));
v___x_91_ = lean_string_append(v___x_89_, v___x_90_);
return v___x_91_;
}
case 5:
{
lean_object* v___x_92_; lean_object* v___x_93_; lean_object* v___x_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_100_; lean_object* v___x_101_; 
v___x_92_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__3));
v___x_93_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__1));
v___x_94_ = lp_leanfran_x2dcpp_Leanfran_Embed_objFields(v_x_81_);
lean_dec_ref_known(v_x_81_, 1);
v___x_95_ = lean_array_to_list(v___x_94_);
v___x_96_ = lean_box(0);
v___x_97_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1(v___x_95_, v___x_96_);
v___x_98_ = l_String_intercalate(v___x_93_, v___x_97_);
v___x_99_ = lean_string_append(v___x_92_, v___x_98_);
lean_dec_ref(v___x_98_);
v___x_100_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__4));
v___x_101_ = lean_string_append(v___x_99_, v___x_100_);
return v___x_101_;
}
case 0:
{
lean_object* v___x_102_; 
v___x_102_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue___closed__5));
return v___x_102_;
}
default: 
{
lean_object* v___x_103_; 
v___x_103_ = l_Lean_Json_compress(v_x_81_);
return v___x_103_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__0(lean_object* v_a_104_, lean_object* v_a_105_){
_start:
{
if (lean_obj_tag(v_a_104_) == 0)
{
lean_object* v___x_106_; 
v___x_106_ = l_List_reverse___redArg(v_a_105_);
return v___x_106_;
}
else
{
lean_object* v_head_107_; lean_object* v_tail_108_; lean_object* v___x_110_; uint8_t v_isShared_111_; uint8_t v_isSharedCheck_117_; 
v_head_107_ = lean_ctor_get(v_a_104_, 0);
v_tail_108_ = lean_ctor_get(v_a_104_, 1);
v_isSharedCheck_117_ = !lean_is_exclusive(v_a_104_);
if (v_isSharedCheck_117_ == 0)
{
v___x_110_ = v_a_104_;
v_isShared_111_ = v_isSharedCheck_117_;
goto v_resetjp_109_;
}
else
{
lean_inc(v_tail_108_);
lean_inc(v_head_107_);
lean_dec(v_a_104_);
v___x_110_ = lean_box(0);
v_isShared_111_ = v_isSharedCheck_117_;
goto v_resetjp_109_;
}
v_resetjp_109_:
{
lean_object* v___x_112_; lean_object* v___x_114_; 
v___x_112_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(v_head_107_);
if (v_isShared_111_ == 0)
{
lean_ctor_set(v___x_110_, 1, v_a_105_);
lean_ctor_set(v___x_110_, 0, v___x_112_);
v___x_114_ = v___x_110_;
goto v_reusejp_113_;
}
else
{
lean_object* v_reuseFailAlloc_116_; 
v_reuseFailAlloc_116_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_116_, 0, v___x_112_);
lean_ctor_set(v_reuseFailAlloc_116_, 1, v_a_105_);
v___x_114_ = v_reuseFailAlloc_116_;
goto v_reusejp_113_;
}
v_reusejp_113_:
{
v_a_104_ = v_tail_108_;
v_a_105_ = v___x_114_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagePath(lean_object* v_root_118_, lean_object* v_path_119_){
_start:
{
uint8_t v___x_120_; 
lean_inc_ref(v_path_119_);
v___x_120_ = l_System_FilePath_isAbsolute(v_path_119_);
if (v___x_120_ == 0)
{
lean_object* v___x_121_; 
v___x_121_ = l_System_FilePath_join(v_root_118_, v_path_119_);
return v___x_121_;
}
else
{
lean_dec_ref(v_root_118_);
return v_path_119_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0(lean_object* v_root_123_, lean_object* v_as_124_, size_t v_i_125_, size_t v_stop_126_, lean_object* v_b_127_){
_start:
{
lean_object* v___y_129_; uint8_t v___x_133_; 
v___x_133_ = lean_usize_dec_eq(v_i_125_, v_stop_126_);
if (v___x_133_ == 0)
{
lean_object* v___x_134_; lean_object* v___x_135_; lean_object* v___x_136_; 
v___x_134_ = lean_array_uget_borrowed(v_as_124_, v_i_125_);
v___x_135_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0));
lean_inc(v___x_134_);
v___x_136_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v___x_134_, v___x_135_);
if (lean_obj_tag(v___x_136_) == 0)
{
lean_dec_ref_known(v___x_136_, 1);
v___y_129_ = v_b_127_;
goto v___jp_128_;
}
else
{
lean_object* v_a_137_; lean_object* v___x_138_; lean_object* v___x_139_; 
v_a_137_ = lean_ctor_get(v___x_136_, 0);
lean_inc(v_a_137_);
lean_dec_ref_known(v___x_136_, 1);
lean_inc_ref(v_root_123_);
v___x_138_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagePath(v_root_123_, v_a_137_);
v___x_139_ = lean_array_push(v_b_127_, v___x_138_);
v___y_129_ = v___x_139_;
goto v___jp_128_;
}
}
else
{
lean_dec_ref(v_root_123_);
return v_b_127_;
}
v___jp_128_:
{
size_t v___x_130_; size_t v___x_131_; 
v___x_130_ = ((size_t)1ULL);
v___x_131_ = lean_usize_add(v_i_125_, v___x_130_);
v_i_125_ = v___x_131_;
v_b_127_ = v___y_129_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___boxed(lean_object* v_root_140_, lean_object* v_as_141_, lean_object* v_i_142_, lean_object* v_stop_143_, lean_object* v_b_144_){
_start:
{
size_t v_i_boxed_145_; size_t v_stop_boxed_146_; lean_object* v_res_147_; 
v_i_boxed_145_ = lean_unbox_usize(v_i_142_);
lean_dec(v_i_142_);
v_stop_boxed_146_ = lean_unbox_usize(v_stop_143_);
lean_dec(v_stop_143_);
v_res_147_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0(v_root_140_, v_as_141_, v_i_boxed_145_, v_stop_boxed_146_, v_b_144_);
lean_dec_ref(v_as_141_);
return v_res_147_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0(lean_object* v_root_150_, lean_object* v_as_151_, lean_object* v_start_152_, lean_object* v_stop_153_){
_start:
{
lean_object* v___x_154_; uint8_t v___x_155_; 
v___x_154_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0));
v___x_155_ = lean_nat_dec_lt(v_start_152_, v_stop_153_);
if (v___x_155_ == 0)
{
lean_dec_ref(v_root_150_);
return v___x_154_;
}
else
{
lean_object* v___x_156_; uint8_t v___x_157_; 
v___x_156_ = lean_array_get_size(v_as_151_);
v___x_157_ = lean_nat_dec_le(v_stop_153_, v___x_156_);
if (v___x_157_ == 0)
{
uint8_t v___x_158_; 
v___x_158_ = lean_nat_dec_lt(v_start_152_, v___x_156_);
if (v___x_158_ == 0)
{
lean_dec_ref(v_root_150_);
return v___x_154_;
}
else
{
size_t v___x_159_; size_t v___x_160_; lean_object* v___x_161_; 
v___x_159_ = lean_usize_of_nat(v_start_152_);
v___x_160_ = lean_usize_of_nat(v___x_156_);
v___x_161_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0(v_root_150_, v_as_151_, v___x_159_, v___x_160_, v___x_154_);
return v___x_161_;
}
}
else
{
size_t v___x_162_; size_t v___x_163_; lean_object* v___x_164_; 
v___x_162_ = lean_usize_of_nat(v_start_152_);
v___x_163_ = lean_usize_of_nat(v_stop_153_);
v___x_164_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0(v_root_150_, v_as_151_, v___x_162_, v___x_163_, v___x_154_);
return v___x_164_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___boxed(lean_object* v_root_165_, lean_object* v_as_166_, lean_object* v_start_167_, lean_object* v_stop_168_){
_start:
{
lean_object* v_res_169_; 
v_res_169_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0(v_root_165_, v_as_166_, v_start_167_, v_stop_168_);
lean_dec(v_stop_168_);
lean_dec(v_start_167_);
lean_dec_ref(v_as_166_);
return v_res_169_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packageDirs(lean_object* v_root_170_, lean_object* v_require_171_){
_start:
{
lean_object* v___x_172_; lean_object* v___x_173_; lean_object* v___x_174_; 
v___x_172_ = lean_unsigned_to_nat(0u);
v___x_173_ = lean_array_get_size(v_require_171_);
v___x_174_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0(v_root_170_, v_require_171_, v___x_172_, v___x_173_);
return v___x_174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packageDirs___boxed(lean_object* v_root_175_, lean_object* v_require_176_){
_start:
{
lean_object* v_res_177_; 
v_res_177_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packageDirs(v_root_175_, v_require_176_);
lean_dec_ref(v_require_176_);
return v_res_177_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3(void){
_start:
{
lean_object* v___x_181_; lean_object* v___x_182_; 
v___x_181_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2));
v___x_182_ = lean_string_utf8_byte_size(v___x_181_);
return v___x_182_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped(lean_object* v_entry_183_){
_start:
{
lean_object* v___x_185_; lean_object* v___x_186_; 
lean_inc_ref(v_entry_183_);
v___x_185_ = l_IO_FS_DirEntry_path(v_entry_183_);
v___x_186_ = lean_io_symlink_metadata(v___x_185_);
if (lean_obj_tag(v___x_186_) == 0)
{
lean_object* v_a_187_; lean_object* v___x_189_; uint8_t v_isShared_190_; uint8_t v_isSharedCheck_222_; 
v_a_187_ = lean_ctor_get(v___x_186_, 0);
v_isSharedCheck_222_ = !lean_is_exclusive(v___x_186_);
if (v_isSharedCheck_222_ == 0)
{
v___x_189_ = v___x_186_;
v_isShared_190_ = v_isSharedCheck_222_;
goto v_resetjp_188_;
}
else
{
lean_inc(v_a_187_);
lean_dec(v___x_186_);
v___x_189_ = lean_box(0);
v_isShared_190_ = v_isSharedCheck_222_;
goto v_resetjp_188_;
}
v_resetjp_188_:
{
lean_object* v___x_191_; lean_object* v___x_192_; uint8_t v___x_193_; lean_object* v___x_194_; lean_object* v___x_195_; uint8_t v___x_196_; lean_object* v_fileName_213_; lean_object* v___x_214_; lean_object* v___x_215_; lean_object* v___x_216_; uint8_t v___x_217_; 
v___x_191_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0));
lean_inc_ref(v___x_185_);
v___x_192_ = l_System_FilePath_join(v___x_185_, v___x_191_);
v___x_193_ = l_System_FilePath_pathExists(v___x_192_);
lean_dec_ref(v___x_192_);
v___x_194_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__1));
v___x_195_ = l_System_FilePath_join(v___x_185_, v___x_194_);
v___x_196_ = l_System_FilePath_pathExists(v___x_195_);
lean_dec_ref(v___x_195_);
v_fileName_213_ = lean_ctor_get(v_entry_183_, 1);
lean_inc_ref(v_fileName_213_);
lean_dec_ref(v_entry_183_);
v___x_214_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2));
v___x_215_ = lean_string_utf8_byte_size(v_fileName_213_);
v___x_216_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__3);
v___x_217_ = lean_nat_dec_le(v___x_216_, v___x_215_);
if (v___x_217_ == 0)
{
lean_dec_ref(v_fileName_213_);
goto v___jp_197_;
}
else
{
lean_object* v___x_218_; uint8_t v___x_219_; 
v___x_218_ = lean_unsigned_to_nat(0u);
v___x_219_ = lean_string_memcmp(v_fileName_213_, v___x_214_, v___x_218_, v___x_218_, v___x_216_);
lean_dec_ref(v_fileName_213_);
if (v___x_219_ == 0)
{
goto v___jp_197_;
}
else
{
lean_object* v___x_220_; lean_object* v___x_221_; 
lean_del_object(v___x_189_);
lean_dec(v_a_187_);
v___x_220_ = lean_box(v___x_219_);
v___x_221_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_221_, 0, v___x_220_);
return v___x_221_;
}
}
v___jp_197_:
{
uint8_t v_type_198_; uint8_t v___x_199_; uint8_t v___x_200_; 
v_type_198_ = lean_ctor_get_uint8(v_a_187_, sizeof(void*)*2 + 16);
lean_dec(v_a_187_);
v___x_199_ = 2;
v___x_200_ = l_IO_FS_instBEqFileType_beq(v_type_198_, v___x_199_);
if (v___x_200_ == 0)
{
if (v___x_193_ == 0)
{
lean_object* v___x_201_; lean_object* v___x_203_; 
v___x_201_ = lean_box(v___x_196_);
if (v_isShared_190_ == 0)
{
lean_ctor_set(v___x_189_, 0, v___x_201_);
v___x_203_ = v___x_189_;
goto v_reusejp_202_;
}
else
{
lean_object* v_reuseFailAlloc_204_; 
v_reuseFailAlloc_204_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_204_, 0, v___x_201_);
v___x_203_ = v_reuseFailAlloc_204_;
goto v_reusejp_202_;
}
v_reusejp_202_:
{
return v___x_203_;
}
}
else
{
lean_object* v___x_205_; lean_object* v___x_207_; 
v___x_205_ = lean_box(v___x_193_);
if (v_isShared_190_ == 0)
{
lean_ctor_set(v___x_189_, 0, v___x_205_);
v___x_207_ = v___x_189_;
goto v_reusejp_206_;
}
else
{
lean_object* v_reuseFailAlloc_208_; 
v_reuseFailAlloc_208_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_208_, 0, v___x_205_);
v___x_207_ = v_reuseFailAlloc_208_;
goto v_reusejp_206_;
}
v_reusejp_206_:
{
return v___x_207_;
}
}
}
else
{
lean_object* v___x_209_; lean_object* v___x_211_; 
v___x_209_ = lean_box(v___x_200_);
if (v_isShared_190_ == 0)
{
lean_ctor_set(v___x_189_, 0, v___x_209_);
v___x_211_ = v___x_189_;
goto v_reusejp_210_;
}
else
{
lean_object* v_reuseFailAlloc_212_; 
v_reuseFailAlloc_212_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_212_, 0, v___x_209_);
v___x_211_ = v_reuseFailAlloc_212_;
goto v_reusejp_210_;
}
v_reusejp_210_:
{
return v___x_211_;
}
}
}
}
}
else
{
lean_object* v_a_223_; lean_object* v___x_225_; uint8_t v_isShared_226_; uint8_t v_isSharedCheck_230_; 
lean_dec_ref(v___x_185_);
lean_dec_ref(v_entry_183_);
v_a_223_ = lean_ctor_get(v___x_186_, 0);
v_isSharedCheck_230_ = !lean_is_exclusive(v___x_186_);
if (v_isSharedCheck_230_ == 0)
{
v___x_225_ = v___x_186_;
v_isShared_226_ = v_isSharedCheck_230_;
goto v_resetjp_224_;
}
else
{
lean_inc(v_a_223_);
lean_dec(v___x_186_);
v___x_225_ = lean_box(0);
v_isShared_226_ = v_isSharedCheck_230_;
goto v_resetjp_224_;
}
v_resetjp_224_:
{
lean_object* v___x_228_; 
if (v_isShared_226_ == 0)
{
v___x_228_ = v___x_225_;
goto v_reusejp_227_;
}
else
{
lean_object* v_reuseFailAlloc_229_; 
v_reuseFailAlloc_229_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_229_, 0, v_a_223_);
v___x_228_ = v_reuseFailAlloc_229_;
goto v_reusejp_227_;
}
v_reusejp_227_:
{
return v___x_228_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___boxed(lean_object* v_entry_231_, lean_object* v_a_232_){
_start:
{
lean_object* v_res_233_; 
v_res_233_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped(v_entry_231_);
return v_res_233_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(lean_object* v_x1_234_, lean_object* v_x2_235_){
_start:
{
lean_object* v_fst_236_; lean_object* v_fst_237_; uint8_t v___x_238_; 
v_fst_236_ = lean_ctor_get(v_x1_234_, 0);
v_fst_237_ = lean_ctor_get(v_x2_235_, 0);
v___x_238_ = lean_string_dec_lt(v_fst_236_, v_fst_237_);
return v___x_238_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0___boxed(lean_object* v_x1_239_, lean_object* v_x2_240_){
_start:
{
uint8_t v_res_241_; lean_object* v_r_242_; 
v_res_241_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(v_x1_239_, v_x2_240_);
lean_dec_ref(v_x2_240_);
lean_dec_ref(v_x1_239_);
v_r_242_ = lean_box(v_res_241_);
return v_r_242_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg(lean_object* v_hi_243_, lean_object* v_pivot_244_, lean_object* v_as_245_, lean_object* v_i_246_, lean_object* v_k_247_){
_start:
{
uint8_t v___x_248_; 
v___x_248_ = lean_nat_dec_lt(v_k_247_, v_hi_243_);
if (v___x_248_ == 0)
{
lean_object* v___x_249_; lean_object* v___x_250_; 
lean_dec(v_k_247_);
v___x_249_ = lean_array_fswap(v_as_245_, v_i_246_, v_hi_243_);
v___x_250_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_250_, 0, v_i_246_);
lean_ctor_set(v___x_250_, 1, v___x_249_);
return v___x_250_;
}
else
{
lean_object* v___x_251_; lean_object* v_fst_252_; lean_object* v_fst_253_; uint8_t v___x_254_; 
v___x_251_ = lean_array_fget_borrowed(v_as_245_, v_k_247_);
v_fst_252_ = lean_ctor_get(v___x_251_, 0);
v_fst_253_ = lean_ctor_get(v_pivot_244_, 0);
v___x_254_ = lean_string_dec_lt(v_fst_252_, v_fst_253_);
if (v___x_254_ == 0)
{
lean_object* v___x_255_; lean_object* v___x_256_; 
v___x_255_ = lean_unsigned_to_nat(1u);
v___x_256_ = lean_nat_add(v_k_247_, v___x_255_);
lean_dec(v_k_247_);
v_k_247_ = v___x_256_;
goto _start;
}
else
{
lean_object* v___x_258_; lean_object* v___x_259_; lean_object* v___x_260_; lean_object* v___x_261_; 
v___x_258_ = lean_array_fswap(v_as_245_, v_i_246_, v_k_247_);
v___x_259_ = lean_unsigned_to_nat(1u);
v___x_260_ = lean_nat_add(v_i_246_, v___x_259_);
lean_dec(v_i_246_);
v___x_261_ = lean_nat_add(v_k_247_, v___x_259_);
lean_dec(v_k_247_);
v_as_245_ = v___x_258_;
v_i_246_ = v___x_260_;
v_k_247_ = v___x_261_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg___boxed(lean_object* v_hi_263_, lean_object* v_pivot_264_, lean_object* v_as_265_, lean_object* v_i_266_, lean_object* v_k_267_){
_start:
{
lean_object* v_res_268_; 
v_res_268_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg(v_hi_263_, v_pivot_264_, v_as_265_, v_i_266_, v_k_267_);
lean_dec_ref(v_pivot_264_);
lean_dec(v_hi_263_);
return v_res_268_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(lean_object* v_n_269_, lean_object* v_as_270_, lean_object* v_lo_271_, lean_object* v_hi_272_){
_start:
{
lean_object* v___y_274_; uint8_t v___x_284_; 
v___x_284_ = lean_nat_dec_lt(v_lo_271_, v_hi_272_);
if (v___x_284_ == 0)
{
lean_dec(v_lo_271_);
return v_as_270_;
}
else
{
lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v_mid_287_; lean_object* v___y_289_; lean_object* v___y_295_; lean_object* v___x_300_; lean_object* v___x_301_; uint8_t v___x_302_; 
v___x_285_ = lean_nat_add(v_lo_271_, v_hi_272_);
v___x_286_ = lean_unsigned_to_nat(1u);
v_mid_287_ = lean_nat_shiftr(v___x_285_, v___x_286_);
lean_dec(v___x_285_);
v___x_300_ = lean_array_fget_borrowed(v_as_270_, v_mid_287_);
v___x_301_ = lean_array_fget_borrowed(v_as_270_, v_lo_271_);
v___x_302_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(v___x_300_, v___x_301_);
if (v___x_302_ == 0)
{
v___y_295_ = v_as_270_;
goto v___jp_294_;
}
else
{
lean_object* v___x_303_; 
v___x_303_ = lean_array_fswap(v_as_270_, v_lo_271_, v_mid_287_);
v___y_295_ = v___x_303_;
goto v___jp_294_;
}
v___jp_288_:
{
lean_object* v___x_290_; lean_object* v___x_291_; uint8_t v___x_292_; 
v___x_290_ = lean_array_fget_borrowed(v___y_289_, v_mid_287_);
v___x_291_ = lean_array_fget_borrowed(v___y_289_, v_hi_272_);
v___x_292_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(v___x_290_, v___x_291_);
if (v___x_292_ == 0)
{
lean_dec(v_mid_287_);
v___y_274_ = v___y_289_;
goto v___jp_273_;
}
else
{
lean_object* v___x_293_; 
v___x_293_ = lean_array_fswap(v___y_289_, v_mid_287_, v_hi_272_);
lean_dec(v_mid_287_);
v___y_274_ = v___x_293_;
goto v___jp_273_;
}
}
v___jp_294_:
{
lean_object* v___x_296_; lean_object* v___x_297_; uint8_t v___x_298_; 
v___x_296_ = lean_array_fget_borrowed(v___y_295_, v_hi_272_);
v___x_297_ = lean_array_fget_borrowed(v___y_295_, v_lo_271_);
v___x_298_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___lam__0(v___x_296_, v___x_297_);
if (v___x_298_ == 0)
{
v___y_289_ = v___y_295_;
goto v___jp_288_;
}
else
{
lean_object* v___x_299_; 
v___x_299_ = lean_array_fswap(v___y_295_, v_lo_271_, v_hi_272_);
v___y_289_ = v___x_299_;
goto v___jp_288_;
}
}
}
v___jp_273_:
{
lean_object* v_pivot_275_; lean_object* v___x_276_; lean_object* v_fst_277_; lean_object* v_snd_278_; uint8_t v___x_279_; 
v_pivot_275_ = lean_array_fget(v___y_274_, v_hi_272_);
lean_inc_n(v_lo_271_, 2);
v___x_276_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg(v_hi_272_, v_pivot_275_, v___y_274_, v_lo_271_, v_lo_271_);
lean_dec(v_pivot_275_);
v_fst_277_ = lean_ctor_get(v___x_276_, 0);
lean_inc(v_fst_277_);
v_snd_278_ = lean_ctor_get(v___x_276_, 1);
lean_inc(v_snd_278_);
lean_dec_ref(v___x_276_);
v___x_279_ = lean_nat_dec_le(v_hi_272_, v_fst_277_);
if (v___x_279_ == 0)
{
lean_object* v___x_280_; lean_object* v___x_281_; lean_object* v___x_282_; 
v___x_280_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(v_n_269_, v_snd_278_, v_lo_271_, v_fst_277_);
v___x_281_ = lean_unsigned_to_nat(1u);
v___x_282_ = lean_nat_add(v_fst_277_, v___x_281_);
lean_dec(v_fst_277_);
v_as_270_ = v___x_280_;
v_lo_271_ = v___x_282_;
goto _start;
}
else
{
lean_dec(v_fst_277_);
lean_dec(v_lo_271_);
return v_snd_278_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg___boxed(lean_object* v_n_304_, lean_object* v_as_305_, lean_object* v_lo_306_, lean_object* v_hi_307_){
_start:
{
lean_object* v_res_308_; 
v_res_308_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(v_n_304_, v_as_305_, v_lo_306_, v_hi_307_);
lean_dec(v_hi_307_);
lean_dec(v_n_304_);
return v_res_308_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0(lean_object* v_base_314_, lean_object* v_dir_315_, lean_object* v_as_316_, size_t v_sz_317_, size_t v_i_318_, lean_object* v_b_319_){
_start:
{
lean_object* v_a_322_; lean_object* v___y_327_; lean_object* v___y_328_; uint8_t v___x_331_; 
v___x_331_ = lean_usize_dec_lt(v_i_318_, v_sz_317_);
if (v___x_331_ == 0)
{
lean_object* v___x_332_; 
lean_dec_ref(v_base_314_);
v___x_332_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_332_, 0, v_b_319_);
return v___x_332_;
}
else
{
lean_object* v_a_333_; lean_object* v___x_334_; uint8_t v___x_335_; 
v_a_333_ = lean_array_uget_borrowed(v_as_316_, v_i_318_);
lean_inc(v_a_333_);
v___x_334_ = l_IO_FS_DirEntry_path(v_a_333_);
v___x_335_ = l_System_FilePath_isDir(v___x_334_);
if (v___x_335_ == 0)
{
lean_object* v___x_342_; lean_object* v___x_343_; uint8_t v___x_344_; 
lean_inc_ref(v___x_334_);
v___x_342_ = l_System_FilePath_extension(v___x_334_);
v___x_343_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1));
v___x_344_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___x_342_, v___x_343_);
lean_dec(v___x_342_);
if (v___x_344_ == 0)
{
uint8_t v___x_345_; 
v___x_345_ = lean_string_dec_eq(v_dir_315_, v_base_314_);
if (v___x_345_ == 0)
{
lean_dec_ref(v___x_334_);
v_a_322_ = v_b_319_;
goto v___jp_321_;
}
else
{
lean_object* v_fileName_346_; lean_object* v___x_347_; uint8_t v___x_348_; 
v_fileName_346_ = lean_ctor_get(v_a_333_, 1);
v___x_347_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0));
v___x_348_ = lean_string_dec_eq(v_fileName_346_, v___x_347_);
if (v___x_348_ == 0)
{
lean_dec_ref(v___x_334_);
v_a_322_ = v_b_319_;
goto v___jp_321_;
}
else
{
goto v___jp_336_;
}
}
}
else
{
goto v___jp_336_;
}
}
else
{
lean_object* v___x_349_; 
lean_inc(v_a_333_);
v___x_349_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped(v_a_333_);
if (lean_obj_tag(v___x_349_) == 0)
{
lean_object* v_a_350_; uint8_t v___x_351_; 
v_a_350_ = lean_ctor_get(v___x_349_, 0);
lean_inc(v_a_350_);
lean_dec_ref_known(v___x_349_, 1);
v___x_351_ = lean_unbox(v_a_350_);
lean_dec(v_a_350_);
if (v___x_351_ == 0)
{
lean_object* v___x_352_; 
lean_inc_ref(v_base_314_);
v___x_352_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles(v_base_314_, v___x_334_);
lean_dec_ref(v___x_334_);
if (lean_obj_tag(v___x_352_) == 0)
{
lean_object* v_a_353_; lean_object* v___x_354_; 
v_a_353_ = lean_ctor_get(v___x_352_, 0);
lean_inc(v_a_353_);
lean_dec_ref_known(v___x_352_, 1);
v___x_354_ = l_Array_append___redArg(v_b_319_, v_a_353_);
lean_dec(v_a_353_);
v_a_322_ = v___x_354_;
goto v___jp_321_;
}
else
{
lean_dec_ref(v_b_319_);
lean_dec_ref(v_base_314_);
return v___x_352_;
}
}
else
{
lean_dec_ref(v___x_334_);
v_a_322_ = v_b_319_;
goto v___jp_321_;
}
}
else
{
lean_object* v_a_355_; lean_object* v___x_357_; uint8_t v_isShared_358_; uint8_t v_isSharedCheck_362_; 
lean_dec_ref(v___x_334_);
lean_dec_ref(v_b_319_);
lean_dec_ref(v_base_314_);
v_a_355_ = lean_ctor_get(v___x_349_, 0);
v_isSharedCheck_362_ = !lean_is_exclusive(v___x_349_);
if (v_isSharedCheck_362_ == 0)
{
v___x_357_ = v___x_349_;
v_isShared_358_ = v_isSharedCheck_362_;
goto v_resetjp_356_;
}
else
{
lean_inc(v_a_355_);
lean_dec(v___x_349_);
v___x_357_ = lean_box(0);
v_isShared_358_ = v_isSharedCheck_362_;
goto v_resetjp_356_;
}
v_resetjp_356_:
{
lean_object* v___x_360_; 
if (v_isShared_358_ == 0)
{
v___x_360_ = v___x_357_;
goto v_reusejp_359_;
}
else
{
lean_object* v_reuseFailAlloc_361_; 
v_reuseFailAlloc_361_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_361_, 0, v_a_355_);
v___x_360_ = v_reuseFailAlloc_361_;
goto v_reusejp_359_;
}
v_reusejp_359_:
{
return v___x_360_;
}
}
}
}
v___jp_336_:
{
lean_object* v___x_337_; 
v___x_337_ = l_IO_FS_readFile(v___x_334_);
if (lean_obj_tag(v___x_337_) == 0)
{
lean_object* v_a_338_; lean_object* v___x_339_; 
v_a_338_ = lean_ctor_get(v___x_337_, 0);
lean_inc(v_a_338_);
lean_dec_ref_known(v___x_337_, 1);
lean_inc_ref(v_base_314_);
v___x_339_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_base_314_, v___x_334_);
if (lean_obj_tag(v___x_339_) == 0)
{
lean_object* v_fileName_340_; 
v_fileName_340_ = lean_ctor_get(v_a_333_, 1);
lean_inc_ref(v_fileName_340_);
v___y_327_ = v_a_338_;
v___y_328_ = v_fileName_340_;
goto v___jp_326_;
}
else
{
lean_object* v_val_341_; 
v_val_341_ = lean_ctor_get(v___x_339_, 0);
lean_inc(v_val_341_);
lean_dec_ref_known(v___x_339_, 1);
v___y_327_ = v_a_338_;
v___y_328_ = v_val_341_;
goto v___jp_326_;
}
}
else
{
lean_dec_ref_known(v___x_337_, 1);
lean_dec_ref(v___x_334_);
v_a_322_ = v_b_319_;
goto v___jp_321_;
}
}
}
v___jp_321_:
{
size_t v___x_323_; size_t v___x_324_; 
v___x_323_ = ((size_t)1ULL);
v___x_324_ = lean_usize_add(v_i_318_, v___x_323_);
v_i_318_ = v___x_324_;
v_b_319_ = v_a_322_;
goto _start;
}
v___jp_326_:
{
lean_object* v___x_329_; lean_object* v___x_330_; 
v___x_329_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_329_, 0, v___y_328_);
lean_ctor_set(v___x_329_, 1, v___y_327_);
v___x_330_ = lean_array_push(v_b_319_, v___x_329_);
v_a_322_ = v___x_330_;
goto v___jp_321_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles(lean_object* v_base_363_, lean_object* v_dir_364_){
_start:
{
uint8_t v___x_366_; 
v___x_366_ = l_System_FilePath_isDir(v_dir_364_);
if (v___x_366_ == 0)
{
lean_object* v___x_367_; lean_object* v___x_368_; 
lean_dec_ref(v_base_363_);
v___x_367_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___closed__0));
v___x_368_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_368_, 0, v___x_367_);
return v___x_368_;
}
else
{
lean_object* v___x_369_; lean_object* v___x_370_; lean_object* v___x_371_; 
v___x_369_ = lean_unsigned_to_nat(0u);
v___x_370_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___closed__0));
v___x_371_ = lean_io_read_dir(v_dir_364_);
if (lean_obj_tag(v___x_371_) == 0)
{
lean_object* v_a_372_; lean_object* v___x_374_; uint8_t v_isShared_375_; uint8_t v_isSharedCheck_395_; 
v_a_372_ = lean_ctor_get(v___x_371_, 0);
v_isSharedCheck_395_ = !lean_is_exclusive(v___x_371_);
if (v_isSharedCheck_395_ == 0)
{
v___x_374_ = v___x_371_;
v_isShared_375_ = v_isSharedCheck_395_;
goto v_resetjp_373_;
}
else
{
lean_inc(v_a_372_);
lean_dec(v___x_371_);
v___x_374_ = lean_box(0);
v_isShared_375_ = v_isSharedCheck_395_;
goto v_resetjp_373_;
}
v_resetjp_373_:
{
size_t v_sz_376_; size_t v___x_377_; lean_object* v___x_378_; 
v_sz_376_ = lean_array_size(v_a_372_);
v___x_377_ = ((size_t)0ULL);
v___x_378_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0(v_base_363_, v_dir_364_, v_a_372_, v_sz_376_, v___x_377_, v___x_370_);
lean_dec(v_a_372_);
if (lean_obj_tag(v___x_378_) == 0)
{
lean_object* v_a_379_; lean_object* v___x_380_; lean_object* v___y_382_; lean_object* v___y_383_; uint8_t v___x_388_; 
v_a_379_ = lean_ctor_get(v___x_378_, 0);
lean_inc(v_a_379_);
v___x_380_ = lean_array_get_size(v_a_379_);
v___x_388_ = lean_nat_dec_eq(v___x_380_, v___x_369_);
if (v___x_388_ == 0)
{
lean_object* v___x_389_; lean_object* v___x_390_; lean_object* v___y_392_; uint8_t v___x_394_; 
lean_dec_ref_known(v___x_378_, 1);
v___x_389_ = lean_unsigned_to_nat(1u);
v___x_390_ = lean_nat_sub(v___x_380_, v___x_389_);
v___x_394_ = lean_nat_dec_le(v___x_369_, v___x_390_);
if (v___x_394_ == 0)
{
lean_inc(v___x_390_);
v___y_392_ = v___x_390_;
goto v___jp_391_;
}
else
{
v___y_392_ = v___x_369_;
goto v___jp_391_;
}
v___jp_391_:
{
uint8_t v___x_393_; 
v___x_393_ = lean_nat_dec_le(v___y_392_, v___x_390_);
if (v___x_393_ == 0)
{
lean_dec(v___x_390_);
lean_inc(v___y_392_);
v___y_382_ = v___y_392_;
v___y_383_ = v___y_392_;
goto v___jp_381_;
}
else
{
v___y_382_ = v___y_392_;
v___y_383_ = v___x_390_;
goto v___jp_381_;
}
}
}
else
{
lean_dec(v_a_379_);
lean_del_object(v___x_374_);
return v___x_378_;
}
v___jp_381_:
{
lean_object* v___x_384_; lean_object* v___x_386_; 
v___x_384_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(v___x_380_, v_a_379_, v___y_382_, v___y_383_);
lean_dec(v___y_383_);
if (v_isShared_375_ == 0)
{
lean_ctor_set(v___x_374_, 0, v___x_384_);
v___x_386_ = v___x_374_;
goto v_reusejp_385_;
}
else
{
lean_object* v_reuseFailAlloc_387_; 
v_reuseFailAlloc_387_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_387_, 0, v___x_384_);
v___x_386_ = v_reuseFailAlloc_387_;
goto v_reusejp_385_;
}
v_reusejp_385_:
{
return v___x_386_;
}
}
}
else
{
lean_del_object(v___x_374_);
return v___x_378_;
}
}
}
else
{
lean_object* v_a_396_; lean_object* v___x_398_; uint8_t v_isShared_399_; uint8_t v_isSharedCheck_403_; 
lean_dec_ref(v_base_363_);
v_a_396_ = lean_ctor_get(v___x_371_, 0);
v_isSharedCheck_403_ = !lean_is_exclusive(v___x_371_);
if (v_isSharedCheck_403_ == 0)
{
v___x_398_ = v___x_371_;
v_isShared_399_ = v_isSharedCheck_403_;
goto v_resetjp_397_;
}
else
{
lean_inc(v_a_396_);
lean_dec(v___x_371_);
v___x_398_ = lean_box(0);
v_isShared_399_ = v_isSharedCheck_403_;
goto v_resetjp_397_;
}
v_resetjp_397_:
{
lean_object* v___x_401_; 
if (v_isShared_399_ == 0)
{
v___x_401_ = v___x_398_;
goto v_reusejp_400_;
}
else
{
lean_object* v_reuseFailAlloc_402_; 
v_reuseFailAlloc_402_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_402_, 0, v_a_396_);
v___x_401_ = v_reuseFailAlloc_402_;
goto v_reusejp_400_;
}
v_reusejp_400_:
{
return v___x_401_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles___boxed(lean_object* v_base_404_, lean_object* v_dir_405_, lean_object* v_a_406_){
_start:
{
lean_object* v_res_407_; 
v_res_407_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles(v_base_404_, v_dir_405_);
lean_dec_ref(v_dir_405_);
return v_res_407_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___boxed(lean_object* v_base_408_, lean_object* v_dir_409_, lean_object* v_as_410_, lean_object* v_sz_411_, lean_object* v_i_412_, lean_object* v_b_413_, lean_object* v___y_414_){
_start:
{
size_t v_sz_boxed_415_; size_t v_i_boxed_416_; lean_object* v_res_417_; 
v_sz_boxed_415_ = lean_unbox_usize(v_sz_411_);
lean_dec(v_sz_411_);
v_i_boxed_416_ = lean_unbox_usize(v_i_412_);
lean_dec(v_i_412_);
v_res_417_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0(v_base_408_, v_dir_409_, v_as_410_, v_sz_boxed_415_, v_i_boxed_416_, v_b_413_);
lean_dec_ref(v_as_410_);
lean_dec_ref(v_dir_409_);
return v_res_417_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1(lean_object* v_n_418_, lean_object* v_as_419_, lean_object* v_lo_420_, lean_object* v_hi_421_, lean_object* v_w_422_, lean_object* v_hlo_423_, lean_object* v_hhi_424_){
_start:
{
lean_object* v___x_425_; 
v___x_425_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___redArg(v_n_418_, v_as_419_, v_lo_420_, v_hi_421_);
return v___x_425_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1___boxed(lean_object* v_n_426_, lean_object* v_as_427_, lean_object* v_lo_428_, lean_object* v_hi_429_, lean_object* v_w_430_, lean_object* v_hlo_431_, lean_object* v_hhi_432_){
_start:
{
lean_object* v_res_433_; 
v_res_433_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1(v_n_426_, v_as_427_, v_lo_428_, v_hi_429_, v_w_430_, v_hlo_431_, v_hhi_432_);
lean_dec(v_hi_429_);
lean_dec(v_n_426_);
return v_res_433_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1(lean_object* v_n_434_, lean_object* v_lo_435_, lean_object* v_hi_436_, lean_object* v_hhi_437_, lean_object* v_pivot_438_, lean_object* v_as_439_, lean_object* v_i_440_, lean_object* v_k_441_, lean_object* v_ilo_442_, lean_object* v_ik_443_, lean_object* v_w_444_){
_start:
{
lean_object* v___x_445_; 
v___x_445_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___redArg(v_hi_436_, v_pivot_438_, v_as_439_, v_i_440_, v_k_441_);
return v___x_445_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1___boxed(lean_object* v_n_446_, lean_object* v_lo_447_, lean_object* v_hi_448_, lean_object* v_hhi_449_, lean_object* v_pivot_450_, lean_object* v_as_451_, lean_object* v_i_452_, lean_object* v_k_453_, lean_object* v_ilo_454_, lean_object* v_ik_455_, lean_object* v_w_456_){
_start:
{
lean_object* v_res_457_; 
v_res_457_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__1_spec__1(v_n_446_, v_lo_447_, v_hi_448_, v_hhi_449_, v_pivot_450_, v_as_451_, v_i_452_, v_k_453_, v_ilo_454_, v_ik_455_, v_w_456_);
lean_dec_ref(v_pivot_450_);
lean_dec(v_hi_448_);
lean_dec(v_lo_447_);
lean_dec(v_n_446_);
return v_res_457_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0(lean_object* v_root_458_, lean_object* v_as_459_, size_t v_i_460_, size_t v_stop_461_, lean_object* v_b_462_){
_start:
{
lean_object* v_a_465_; uint8_t v___x_469_; 
v___x_469_ = lean_usize_dec_eq(v_i_460_, v_stop_461_);
if (v___x_469_ == 0)
{
lean_object* v___x_470_; lean_object* v___x_471_; lean_object* v___x_472_; 
v___x_470_ = lean_array_uget_borrowed(v_as_459_, v_i_460_);
v___x_471_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0));
lean_inc(v___x_470_);
v___x_472_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v___x_470_, v___x_471_);
if (lean_obj_tag(v___x_472_) == 0)
{
lean_dec_ref_known(v___x_472_, 1);
v_a_465_ = v_b_462_;
goto v___jp_464_;
}
else
{
lean_object* v_a_473_; lean_object* v_dir_474_; lean_object* v___x_475_; 
v_a_473_ = lean_ctor_get(v___x_472_, 0);
lean_inc_n(v_a_473_, 2);
lean_dec_ref_known(v___x_472_, 1);
lean_inc_ref(v_root_458_);
v_dir_474_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagePath(v_root_458_, v_a_473_);
lean_inc_ref(v_dir_474_);
v___x_475_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles(v_dir_474_, v_dir_474_);
lean_dec_ref(v_dir_474_);
if (lean_obj_tag(v___x_475_) == 0)
{
lean_object* v_a_476_; lean_object* v___x_477_; lean_object* v___x_478_; 
v_a_476_ = lean_ctor_get(v___x_475_, 0);
lean_inc(v_a_476_);
lean_dec_ref_known(v___x_475_, 1);
v___x_477_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_477_, 0, v_a_473_);
lean_ctor_set(v___x_477_, 1, v_a_476_);
v___x_478_ = lean_array_push(v_b_462_, v___x_477_);
v_a_465_ = v___x_478_;
goto v___jp_464_;
}
else
{
lean_object* v_a_479_; lean_object* v___x_481_; uint8_t v_isShared_482_; uint8_t v_isSharedCheck_486_; 
lean_dec(v_a_473_);
lean_dec_ref(v_b_462_);
lean_dec_ref(v_root_458_);
v_a_479_ = lean_ctor_get(v___x_475_, 0);
v_isSharedCheck_486_ = !lean_is_exclusive(v___x_475_);
if (v_isSharedCheck_486_ == 0)
{
v___x_481_ = v___x_475_;
v_isShared_482_ = v_isSharedCheck_486_;
goto v_resetjp_480_;
}
else
{
lean_inc(v_a_479_);
lean_dec(v___x_475_);
v___x_481_ = lean_box(0);
v_isShared_482_ = v_isSharedCheck_486_;
goto v_resetjp_480_;
}
v_resetjp_480_:
{
lean_object* v___x_484_; 
if (v_isShared_482_ == 0)
{
v___x_484_ = v___x_481_;
goto v_reusejp_483_;
}
else
{
lean_object* v_reuseFailAlloc_485_; 
v_reuseFailAlloc_485_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_485_, 0, v_a_479_);
v___x_484_ = v_reuseFailAlloc_485_;
goto v_reusejp_483_;
}
v_reusejp_483_:
{
return v___x_484_;
}
}
}
}
}
else
{
lean_object* v___x_487_; 
lean_dec_ref(v_root_458_);
v___x_487_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_487_, 0, v_b_462_);
return v___x_487_;
}
v___jp_464_:
{
size_t v___x_466_; size_t v___x_467_; 
v___x_466_ = ((size_t)1ULL);
v___x_467_ = lean_usize_add(v_i_460_, v___x_466_);
v_i_460_ = v___x_467_;
v_b_462_ = v_a_465_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0___boxed(lean_object* v_root_488_, lean_object* v_as_489_, lean_object* v_i_490_, lean_object* v_stop_491_, lean_object* v_b_492_, lean_object* v___y_493_){
_start:
{
size_t v_i_boxed_494_; size_t v_stop_boxed_495_; lean_object* v_res_496_; 
v_i_boxed_494_ = lean_unbox_usize(v_i_490_);
lean_dec(v_i_490_);
v_stop_boxed_495_ = lean_unbox_usize(v_stop_491_);
lean_dec(v_stop_491_);
v_res_496_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0(v_root_488_, v_as_489_, v_i_boxed_494_, v_stop_boxed_495_, v_b_492_);
lean_dec_ref(v_as_489_);
return v_res_496_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0(lean_object* v_root_499_, lean_object* v_as_500_, lean_object* v_start_501_, lean_object* v_stop_502_){
_start:
{
lean_object* v___x_504_; uint8_t v___x_505_; 
v___x_504_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___closed__0));
v___x_505_ = lean_nat_dec_lt(v_start_501_, v_stop_502_);
if (v___x_505_ == 0)
{
lean_object* v___x_506_; 
lean_dec_ref(v_root_499_);
v___x_506_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_506_, 0, v___x_504_);
return v___x_506_;
}
else
{
lean_object* v___x_507_; uint8_t v___x_508_; 
v___x_507_ = lean_array_get_size(v_as_500_);
v___x_508_ = lean_nat_dec_le(v_stop_502_, v___x_507_);
if (v___x_508_ == 0)
{
uint8_t v___x_509_; 
v___x_509_ = lean_nat_dec_lt(v_start_501_, v___x_507_);
if (v___x_509_ == 0)
{
lean_object* v___x_510_; 
lean_dec_ref(v_root_499_);
v___x_510_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_510_, 0, v___x_504_);
return v___x_510_;
}
else
{
size_t v___x_511_; size_t v___x_512_; lean_object* v___x_513_; 
v___x_511_ = lean_usize_of_nat(v_start_501_);
v___x_512_ = lean_usize_of_nat(v___x_507_);
v___x_513_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0(v_root_499_, v_as_500_, v___x_511_, v___x_512_, v___x_504_);
return v___x_513_;
}
}
else
{
size_t v___x_514_; size_t v___x_515_; lean_object* v___x_516_; 
v___x_514_ = lean_usize_of_nat(v_start_501_);
v___x_515_ = lean_usize_of_nat(v_stop_502_);
v___x_516_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0_spec__0(v_root_499_, v_as_500_, v___x_514_, v___x_515_, v___x_504_);
return v___x_516_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0___boxed(lean_object* v_root_517_, lean_object* v_as_518_, lean_object* v_start_519_, lean_object* v_stop_520_, lean_object* v___y_521_){
_start:
{
lean_object* v_res_522_; 
v_res_522_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0(v_root_517_, v_as_518_, v_start_519_, v_stop_520_);
lean_dec(v_stop_520_);
lean_dec(v_start_519_);
lean_dec_ref(v_as_518_);
return v_res_522_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages(lean_object* v_root_523_, lean_object* v_require_524_){
_start:
{
lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; 
v___x_526_ = lean_unsigned_to_nat(0u);
v___x_527_ = lean_array_get_size(v_require_524_);
v___x_528_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packages_spec__0(v_root_523_, v_require_524_, v___x_526_, v___x_527_);
return v___x_528_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages___boxed(lean_object* v_root_529_, lean_object* v_require_530_, lean_object* v_a_531_){
_start:
{
lean_object* v_res_532_; 
v_res_532_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_packages(v_root_529_, v_require_530_);
lean_dec_ref(v_require_530_);
return v_res_532_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0(lean_object* v_root_534_, lean_object* v_as_535_, size_t v_sz_536_, size_t v_i_537_, lean_object* v_b_538_){
_start:
{
lean_object* v_a_540_; uint8_t v___x_544_; 
v___x_544_ = lean_usize_dec_lt(v_i_537_, v_sz_536_);
if (v___x_544_ == 0)
{
lean_dec_ref(v_root_534_);
return v_b_538_;
}
else
{
lean_object* v_a_545_; lean_object* v_fst_546_; lean_object* v_snd_547_; lean_object* v___y_549_; lean_object* v___x_559_; uint8_t v___x_560_; 
v_a_545_ = lean_array_uget_borrowed(v_as_535_, v_i_537_);
v_fst_546_ = lean_ctor_get(v_a_545_, 0);
v_snd_547_ = lean_ctor_get(v_a_545_, 1);
lean_inc(v_snd_547_);
v___x_559_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0_spec__0___closed__0));
v___x_560_ = lean_string_dec_eq(v_fst_546_, v___x_559_);
if (v___x_560_ == 0)
{
goto v___jp_558_;
}
else
{
if (lean_obj_tag(v_snd_547_) == 3)
{
lean_object* v_s_561_; lean_object* v___x_563_; uint8_t v_isShared_564_; uint8_t v_isSharedCheck_569_; 
v_s_561_ = lean_ctor_get(v_snd_547_, 0);
v_isSharedCheck_569_ = !lean_is_exclusive(v_snd_547_);
if (v_isSharedCheck_569_ == 0)
{
v___x_563_ = v_snd_547_;
v_isShared_564_ = v_isSharedCheck_569_;
goto v_resetjp_562_;
}
else
{
lean_inc(v_s_561_);
lean_dec(v_snd_547_);
v___x_563_ = lean_box(0);
v_isShared_564_ = v_isSharedCheck_569_;
goto v_resetjp_562_;
}
v_resetjp_562_:
{
lean_object* v___x_565_; lean_object* v___x_567_; 
lean_inc_ref(v_root_534_);
v___x_565_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagePath(v_root_534_, v_s_561_);
if (v_isShared_564_ == 0)
{
lean_ctor_set(v___x_563_, 0, v___x_565_);
v___x_567_ = v___x_563_;
goto v_reusejp_566_;
}
else
{
lean_object* v_reuseFailAlloc_568_; 
v_reuseFailAlloc_568_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_568_, 0, v___x_565_);
v___x_567_ = v_reuseFailAlloc_568_;
goto v_reusejp_566_;
}
v_reusejp_566_:
{
v___y_549_ = v___x_567_;
goto v___jp_548_;
}
}
}
else
{
goto v___jp_558_;
}
}
v___jp_548_:
{
lean_object* v___x_550_; lean_object* v___x_551_; lean_object* v___x_552_; lean_object* v___x_553_; lean_object* v___x_554_; lean_object* v___x_555_; lean_object* v___x_556_; lean_object* v___x_557_; 
lean_inc(v_fst_546_);
v___x_550_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlKey(v_fst_546_);
v___x_551_ = ((lean_object*)(lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue_spec__1___closed__0));
v___x_552_ = lean_string_append(v___x_550_, v___x_551_);
v___x_553_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(v___y_549_);
v___x_554_ = lean_string_append(v___x_552_, v___x_553_);
lean_dec_ref(v___x_553_);
v___x_555_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0));
v___x_556_ = lean_string_append(v___x_554_, v___x_555_);
v___x_557_ = lean_string_append(v_b_538_, v___x_556_);
lean_dec_ref(v___x_556_);
v_a_540_ = v___x_557_;
goto v___jp_539_;
}
v___jp_558_:
{
if (lean_obj_tag(v_snd_547_) == 0)
{
v_a_540_ = v_b_538_;
goto v___jp_539_;
}
else
{
v___y_549_ = v_snd_547_;
goto v___jp_548_;
}
}
}
v___jp_539_:
{
size_t v___x_541_; size_t v___x_542_; 
v___x_541_ = ((size_t)1ULL);
v___x_542_ = lean_usize_add(v_i_537_, v___x_541_);
v_i_537_ = v___x_542_;
v_b_538_ = v_a_540_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___boxed(lean_object* v_root_570_, lean_object* v_as_571_, lean_object* v_sz_572_, lean_object* v_i_573_, lean_object* v_b_574_){
_start:
{
size_t v_sz_boxed_575_; size_t v_i_boxed_576_; lean_object* v_res_577_; 
v_sz_boxed_575_ = lean_unbox_usize(v_sz_572_);
lean_dec(v_sz_572_);
v_i_boxed_576_ = lean_unbox_usize(v_i_573_);
lean_dec(v_i_573_);
v_res_577_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0(v_root_570_, v_as_571_, v_sz_boxed_575_, v_i_boxed_576_, v_b_574_);
lean_dec_ref(v_as_571_);
return v_res_577_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1(lean_object* v_root_579_, lean_object* v_as_580_, size_t v_sz_581_, size_t v_i_582_, lean_object* v_b_583_){
_start:
{
lean_object* v_a_585_; uint8_t v___x_589_; 
v___x_589_ = lean_usize_dec_lt(v_i_582_, v_sz_581_);
if (v___x_589_ == 0)
{
lean_dec_ref(v_root_579_);
return v_b_583_;
}
else
{
lean_object* v_a_590_; 
v_a_590_ = lean_array_uget_borrowed(v_as_580_, v_i_582_);
if (lean_obj_tag(v_a_590_) == 5)
{
lean_object* v___x_591_; lean_object* v___x_592_; lean_object* v___x_593_; size_t v_sz_594_; size_t v___x_595_; lean_object* v___x_596_; 
v___x_591_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___closed__0));
v___x_592_ = lean_string_append(v_b_583_, v___x_591_);
v___x_593_ = lp_leanfran_x2dcpp_Leanfran_Embed_objFields(v_a_590_);
v_sz_594_ = lean_array_size(v___x_593_);
v___x_595_ = ((size_t)0ULL);
lean_inc_ref(v_root_579_);
v___x_596_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0(v_root_579_, v___x_593_, v_sz_594_, v___x_595_, v___x_592_);
lean_dec_ref(v___x_593_);
v_a_585_ = v___x_596_;
goto v___jp_584_;
}
else
{
v_a_585_ = v_b_583_;
goto v___jp_584_;
}
}
v___jp_584_:
{
size_t v___x_586_; size_t v___x_587_; 
v___x_586_ = ((size_t)1ULL);
v___x_587_ = lean_usize_add(v_i_582_, v___x_586_);
v_i_582_ = v___x_587_;
v_b_583_ = v_a_585_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1___boxed(lean_object* v_root_597_, lean_object* v_as_598_, lean_object* v_sz_599_, lean_object* v_i_600_, lean_object* v_b_601_){
_start:
{
size_t v_sz_boxed_602_; size_t v_i_boxed_603_; lean_object* v_res_604_; 
v_sz_boxed_602_ = lean_unbox_usize(v_sz_599_);
lean_dec(v_sz_599_);
v_i_boxed_603_ = lean_unbox_usize(v_i_600_);
lean_dec(v_i_600_);
v_res_604_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1(v_root_597_, v_as_598_, v_sz_boxed_602_, v_i_boxed_603_, v_b_601_);
lean_dec_ref(v_as_598_);
return v_res_604_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements(lean_object* v_root_606_, lean_object* v_require_607_){
_start:
{
lean_object* v_out_608_; size_t v_sz_609_; size_t v___x_610_; lean_object* v___x_611_; 
v_out_608_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v_sz_609_ = lean_array_size(v_require_607_);
v___x_610_ = ((size_t)0ULL);
v___x_611_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__1(v_root_606_, v_require_607_, v_sz_609_, v___x_610_, v_out_608_);
return v___x_611_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___boxed(lean_object* v_root_612_, lean_object* v_require_613_){
_start:
{
lean_object* v_res_614_; 
v_res_614_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements(v_root_612_, v_require_613_);
lean_dec_ref(v_require_613_);
return v_res_614_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf(lean_object* v_cmd_631_, lean_object* v_marker_632_, lean_object* v_cwd_633_){
_start:
{
lean_object* v___x_635_; lean_object* v___x_636_; lean_object* v___x_637_; lean_object* v___x_638_; lean_object* v___x_639_; lean_object* v___x_640_; lean_object* v___x_641_; lean_object* v_missing_642_; lean_object* v___x_643_; lean_object* v___x_644_; lean_object* v___x_645_; lean_object* v___x_646_; lean_object* v___x_647_; uint8_t v___x_648_; uint8_t v___x_649_; lean_object* v___x_650_; lean_object* v___x_651_; lean_object* v___x_652_; 
v___x_635_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__0));
v___x_636_ = lean_string_append(v___x_635_, v_cmd_631_);
v___x_637_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__1));
v___x_638_ = lean_string_append(v___x_636_, v___x_637_);
v___x_639_ = l_Lean_versionString;
v___x_640_ = lean_string_append(v___x_638_, v___x_639_);
v___x_641_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v_missing_642_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_640_, v___x_641_);
v___x_643_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__2));
v___x_644_ = lean_unsigned_to_nat(1u);
v___x_645_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__4));
v___x_646_ = lean_unsigned_to_nat(0u);
v___x_647_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__5));
v___x_648_ = 1;
v___x_649_ = 0;
lean_inc_ref(v_cmd_631_);
v___x_650_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_650_, 0, v___x_643_);
lean_ctor_set(v___x_650_, 1, v_cmd_631_);
lean_ctor_set(v___x_650_, 2, v___x_645_);
lean_ctor_set(v___x_650_, 3, v_cwd_633_);
lean_ctor_set(v___x_650_, 4, v___x_647_);
lean_ctor_set_uint8(v___x_650_, sizeof(void*)*5, v___x_648_);
lean_ctor_set_uint8(v___x_650_, sizeof(void*)*5 + 1, v___x_649_);
v___x_651_ = lean_box(0);
v___x_652_ = l_IO_Process_output(v___x_650_, v___x_651_);
if (lean_obj_tag(v___x_652_) == 0)
{
lean_object* v_a_653_; lean_object* v___x_655_; uint8_t v_isShared_656_; uint8_t v_isSharedCheck_695_; 
v_a_653_ = lean_ctor_get(v___x_652_, 0);
v_isSharedCheck_695_ = !lean_is_exclusive(v___x_652_);
if (v_isSharedCheck_695_ == 0)
{
v___x_655_ = v___x_652_;
v_isShared_656_ = v_isSharedCheck_695_;
goto v_resetjp_654_;
}
else
{
lean_inc(v_a_653_);
lean_dec(v___x_652_);
v___x_655_ = lean_box(0);
v_isShared_656_ = v_isSharedCheck_695_;
goto v_resetjp_654_;
}
v_resetjp_654_:
{
uint32_t v_exitCode_657_; lean_object* v_stdout_658_; uint32_t v___x_659_; uint8_t v___x_660_; 
v_exitCode_657_ = lean_ctor_get_uint32(v_a_653_, sizeof(void*)*2);
v_stdout_658_ = lean_ctor_get(v_a_653_, 0);
lean_inc_ref(v_stdout_658_);
lean_dec(v_a_653_);
v___x_659_ = 0;
v___x_660_ = lean_uint32_dec_eq(v_exitCode_657_, v___x_659_);
if (v___x_660_ == 0)
{
lean_object* v___x_661_; lean_object* v___x_663_; 
lean_dec_ref(v_stdout_658_);
lean_dec_ref(v_cmd_631_);
v___x_661_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_661_, 0, v_missing_642_);
if (v_isShared_656_ == 0)
{
lean_ctor_set(v___x_655_, 0, v___x_661_);
v___x_663_ = v___x_655_;
goto v_reusejp_662_;
}
else
{
lean_object* v_reuseFailAlloc_664_; 
v_reuseFailAlloc_664_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_664_, 0, v___x_661_);
v___x_663_ = v_reuseFailAlloc_664_;
goto v_reusejp_662_;
}
v_reusejp_662_:
{
return v___x_663_;
}
}
else
{
lean_object* v___x_665_; lean_object* v___x_666_; lean_object* v___x_667_; lean_object* v___x_668_; lean_object* v___y_670_; uint8_t v___x_690_; 
lean_dec_ref(v_missing_642_);
v___x_665_ = lean_string_utf8_byte_size(v_stdout_658_);
v___x_666_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_666_, 0, v_stdout_658_);
lean_ctor_set(v___x_666_, 1, v___x_646_);
lean_ctor_set(v___x_666_, 2, v___x_665_);
v___x_667_ = l_String_Slice_trimAscii(v___x_666_);
v___x_668_ = l_String_Slice_toString(v___x_667_);
lean_dec_ref(v___x_667_);
v___x_690_ = lean_string_dec_eq(v_marker_632_, v___x_641_);
if (v___x_690_ == 0)
{
lean_object* v___x_691_; lean_object* v___x_692_; 
v___x_691_ = lean_box(0);
v___x_692_ = l_String_splitOnAux(v___x_668_, v_marker_632_, v___x_646_, v___x_646_, v___x_646_, v___x_691_);
v___y_670_ = v___x_692_;
goto v___jp_669_;
}
else
{
lean_object* v___x_693_; lean_object* v___x_694_; 
v___x_693_ = lean_box(0);
lean_inc_ref(v___x_668_);
v___x_694_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_694_, 0, v___x_668_);
lean_ctor_set(v___x_694_, 1, v___x_693_);
v___y_670_ = v___x_694_;
goto v___jp_669_;
}
v___jp_669_:
{
lean_object* v___x_671_; uint8_t v___x_672_; 
v___x_671_ = l_List_lengthTR___redArg(v___y_670_);
lean_dec(v___y_670_);
v___x_672_ = lean_nat_dec_lt(v___x_644_, v___x_671_);
lean_dec(v___x_671_);
if (v___x_672_ == 0)
{
lean_object* v___x_673_; lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; lean_object* v___x_677_; lean_object* v___x_678_; lean_object* v___x_679_; lean_object* v___x_680_; lean_object* v___x_681_; lean_object* v___x_682_; lean_object* v___x_684_; 
v___x_673_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__6));
v___x_674_ = lean_string_append(v_cmd_631_, v___x_673_);
v___x_675_ = lean_string_append(v___x_674_, v___x_668_);
lean_dec_ref(v___x_668_);
v___x_676_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__7));
v___x_677_ = lean_string_append(v___x_675_, v___x_676_);
v___x_678_ = lean_string_append(v___x_677_, v___x_639_);
v___x_679_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__8));
v___x_680_ = lean_string_append(v___x_678_, v___x_679_);
v___x_681_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_680_, v___x_641_);
v___x_682_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_682_, 0, v___x_681_);
if (v_isShared_656_ == 0)
{
lean_ctor_set(v___x_655_, 0, v___x_682_);
v___x_684_ = v___x_655_;
goto v_reusejp_683_;
}
else
{
lean_object* v_reuseFailAlloc_685_; 
v_reuseFailAlloc_685_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_685_, 0, v___x_682_);
v___x_684_ = v_reuseFailAlloc_685_;
goto v_reusejp_683_;
}
v_reusejp_683_:
{
return v___x_684_;
}
}
else
{
lean_object* v___x_686_; lean_object* v___x_688_; 
lean_dec_ref(v___x_668_);
lean_dec_ref(v_cmd_631_);
v___x_686_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9));
if (v_isShared_656_ == 0)
{
lean_ctor_set(v___x_655_, 0, v___x_686_);
v___x_688_ = v___x_655_;
goto v_reusejp_687_;
}
else
{
lean_object* v_reuseFailAlloc_689_; 
v_reuseFailAlloc_689_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_689_, 0, v___x_686_);
v___x_688_ = v_reuseFailAlloc_689_;
goto v_reusejp_687_;
}
v_reusejp_687_:
{
return v___x_688_;
}
}
}
}
}
}
else
{
lean_object* v___x_697_; uint8_t v_isShared_698_; uint8_t v_isSharedCheck_703_; 
lean_dec_ref(v_cmd_631_);
v_isSharedCheck_703_ = !lean_is_exclusive(v___x_652_);
if (v_isSharedCheck_703_ == 0)
{
lean_object* v_unused_704_; 
v_unused_704_ = lean_ctor_get(v___x_652_, 0);
lean_dec(v_unused_704_);
v___x_697_ = v___x_652_;
v_isShared_698_ = v_isSharedCheck_703_;
goto v_resetjp_696_;
}
else
{
lean_dec(v___x_652_);
v___x_697_ = lean_box(0);
v_isShared_698_ = v_isSharedCheck_703_;
goto v_resetjp_696_;
}
v_resetjp_696_:
{
lean_object* v___x_699_; lean_object* v___x_701_; 
v___x_699_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_699_, 0, v_missing_642_);
if (v_isShared_698_ == 0)
{
lean_ctor_set_tag(v___x_697_, 0);
lean_ctor_set(v___x_697_, 0, v___x_699_);
v___x_701_ = v___x_697_;
goto v_reusejp_700_;
}
else
{
lean_object* v_reuseFailAlloc_702_; 
v_reuseFailAlloc_702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_702_, 0, v___x_699_);
v___x_701_ = v_reuseFailAlloc_702_;
goto v_reusejp_700_;
}
v_reusejp_700_:
{
return v___x_701_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___boxed(lean_object* v_cmd_705_, lean_object* v_marker_706_, lean_object* v_cwd_707_, lean_object* v_a_708_){
_start:
{
lean_object* v_res_709_; 
v_res_709_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf(v_cmd_705_, v_marker_706_, v_cwd_707_);
lean_dec_ref(v_marker_706_);
return v_res_709_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1(void){
_start:
{
lean_object* v___x_711_; lean_object* v___x_712_; lean_object* v___x_713_; 
v___x_711_ = l_Lean_versionString;
v___x_712_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__0));
v___x_713_ = lean_string_append(v___x_712_, v___x_711_);
return v___x_713_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3(void){
_start:
{
lean_object* v___x_715_; lean_object* v___x_716_; lean_object* v___x_717_; 
v___x_715_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__2));
v___x_716_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__1);
v___x_717_ = lean_string_append(v___x_716_, v___x_715_);
return v___x_717_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake(lean_object* v_lake_718_, lean_object* v_cwd_719_){
_start:
{
lean_object* v___x_721_; lean_object* v___x_722_; 
v___x_721_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___closed__3);
v___x_722_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf(v_lake_718_, v___x_721_, v_cwd_719_);
return v___x_722_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake___boxed(lean_object* v_lake_723_, lean_object* v_cwd_724_, lean_object* v_a_725_){
_start:
{
lean_object* v_res_726_; 
v_res_726_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake(v_lake_723_, v_cwd_724_);
return v_res_726_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1(void){
_start:
{
lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; 
v___x_728_ = l_Lean_versionString;
v___x_729_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__0));
v___x_730_ = lean_string_append(v___x_729_, v___x_728_);
return v___x_730_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3(void){
_start:
{
lean_object* v___x_732_; lean_object* v___x_733_; lean_object* v___x_734_; 
v___x_732_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__2));
v___x_733_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__1);
v___x_734_ = lean_string_append(v___x_733_, v___x_732_);
return v___x_734_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6(void){
_start:
{
lean_object* v___x_737_; lean_object* v___x_738_; lean_object* v___x_739_; 
v___x_737_ = l_Lean_versionString;
v___x_738_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__5));
v___x_739_ = lean_string_append(v___x_738_, v___x_737_);
return v___x_739_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions(lean_object* v_ctx_742_){
_start:
{
lean_object* v_root_744_; lean_object* v_lake_745_; lean_object* v___x_753_; lean_object* v_toolchain_754_; uint8_t v___x_755_; 
v_root_744_ = lean_ctor_get(v_ctx_742_, 1);
lean_inc_ref(v_root_744_);
v_lake_745_ = lean_ctor_get(v_ctx_742_, 6);
lean_inc_ref(v_lake_745_);
lean_dec_ref(v_ctx_742_);
v___x_753_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__4));
v_toolchain_754_ = l_System_FilePath_join(v_root_744_, v___x_753_);
v___x_755_ = l_System_FilePath_pathExists(v_toolchain_754_);
if (v___x_755_ == 0)
{
lean_dec_ref(v_toolchain_754_);
goto v___jp_746_;
}
else
{
lean_object* v___x_756_; 
v___x_756_ = l_IO_FS_readFile(v_toolchain_754_);
if (lean_obj_tag(v___x_756_) == 0)
{
lean_object* v_a_757_; lean_object* v___x_759_; uint8_t v_isShared_760_; uint8_t v_isSharedCheck_780_; 
v_a_757_ = lean_ctor_get(v___x_756_, 0);
v_isSharedCheck_780_ = !lean_is_exclusive(v___x_756_);
if (v_isSharedCheck_780_ == 0)
{
v___x_759_ = v___x_756_;
v_isShared_760_ = v_isSharedCheck_780_;
goto v_resetjp_758_;
}
else
{
lean_inc(v_a_757_);
lean_dec(v___x_756_);
v___x_759_ = lean_box(0);
v_isShared_760_ = v_isSharedCheck_780_;
goto v_resetjp_758_;
}
v_resetjp_758_:
{
lean_object* v___x_761_; lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_764_; lean_object* v___x_765_; lean_object* v___x_766_; uint8_t v___x_767_; 
v___x_761_ = lean_unsigned_to_nat(0u);
v___x_762_ = lean_string_utf8_byte_size(v_a_757_);
v___x_763_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_763_, 0, v_a_757_);
lean_ctor_set(v___x_763_, 1, v___x_761_);
lean_ctor_set(v___x_763_, 2, v___x_762_);
v___x_764_ = l_String_Slice_trimAscii(v___x_763_);
v___x_765_ = l_String_Slice_toString(v___x_764_);
lean_dec_ref(v___x_764_);
v___x_766_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6);
v___x_767_ = lean_string_dec_eq(v___x_765_, v___x_766_);
if (v___x_767_ == 0)
{
lean_object* v___x_768_; lean_object* v___x_769_; lean_object* v___x_770_; lean_object* v___x_771_; lean_object* v___x_772_; lean_object* v___x_773_; lean_object* v___x_774_; lean_object* v___x_775_; lean_object* v___x_776_; lean_object* v___x_778_; 
lean_dec_ref(v_lake_745_);
v___x_768_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__7));
v___x_769_ = lean_string_append(v_toolchain_754_, v___x_768_);
v___x_770_ = lean_string_append(v___x_769_, v___x_765_);
lean_dec_ref(v___x_765_);
v___x_771_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__8));
v___x_772_ = lean_string_append(v___x_770_, v___x_771_);
v___x_773_ = lean_string_append(v___x_772_, v___x_766_);
v___x_774_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v___x_775_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_773_, v___x_774_);
v___x_776_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_776_, 0, v___x_775_);
if (v_isShared_760_ == 0)
{
lean_ctor_set(v___x_759_, 0, v___x_776_);
v___x_778_ = v___x_759_;
goto v_reusejp_777_;
}
else
{
lean_object* v_reuseFailAlloc_779_; 
v_reuseFailAlloc_779_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_779_, 0, v___x_776_);
v___x_778_ = v_reuseFailAlloc_779_;
goto v_reusejp_777_;
}
v_reusejp_777_:
{
return v___x_778_;
}
}
else
{
lean_dec_ref(v___x_765_);
lean_del_object(v___x_759_);
lean_dec_ref(v_toolchain_754_);
goto v___jp_746_;
}
}
}
else
{
lean_object* v_a_781_; lean_object* v___x_783_; uint8_t v_isShared_784_; uint8_t v_isSharedCheck_788_; 
lean_dec_ref(v_toolchain_754_);
lean_dec_ref(v_lake_745_);
v_a_781_ = lean_ctor_get(v___x_756_, 0);
v_isSharedCheck_788_ = !lean_is_exclusive(v___x_756_);
if (v_isSharedCheck_788_ == 0)
{
v___x_783_ = v___x_756_;
v_isShared_784_ = v_isSharedCheck_788_;
goto v_resetjp_782_;
}
else
{
lean_inc(v_a_781_);
lean_dec(v___x_756_);
v___x_783_ = lean_box(0);
v_isShared_784_ = v_isSharedCheck_788_;
goto v_resetjp_782_;
}
v_resetjp_782_:
{
lean_object* v___x_786_; 
if (v_isShared_784_ == 0)
{
v___x_786_ = v___x_783_;
goto v_reusejp_785_;
}
else
{
lean_object* v_reuseFailAlloc_787_; 
v_reuseFailAlloc_787_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_787_, 0, v_a_781_);
v___x_786_ = v_reuseFailAlloc_787_;
goto v_reusejp_785_;
}
v_reusejp_785_:
{
return v___x_786_;
}
}
}
}
v___jp_746_:
{
lean_object* v___x_747_; lean_object* v___x_748_; lean_object* v___x_749_; lean_object* v___x_750_; lean_object* v_a_751_; 
v___x_747_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0));
v___x_748_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__3);
v___x_749_ = lean_box(0);
v___x_750_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf(v___x_747_, v___x_748_, v___x_749_);
v_a_751_ = lean_ctor_get(v___x_750_, 0);
lean_inc(v_a_751_);
if (lean_obj_tag(v_a_751_) == 0)
{
lean_dec_ref_known(v_a_751_, 1);
lean_dec_ref(v_lake_745_);
return v___x_750_;
}
else
{
lean_object* v___x_752_; 
lean_dec(v_a_751_);
lean_dec_ref(v___x_750_);
v___x_752_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkLake(v_lake_745_, v___x_749_);
return v___x_752_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___boxed(lean_object* v_ctx_789_, lean_object* v_a_790_){
_start:
{
lean_object* v_res_791_; 
v_res_791_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions(v_ctx_789_);
return v_res_791_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0(lean_object* v_ctx_792_, lean_object* v_scan_793_, lean_object* v___x_794_, uint8_t v_unit_795_, uint8_t v___x_796_, lean_object* v_as_797_, size_t v_sz_798_, size_t v_i_799_, lean_object* v_b_800_){
_start:
{
lean_object* v_a_803_; uint8_t v___x_807_; 
v___x_807_ = lean_usize_dec_lt(v_i_799_, v_sz_798_);
if (v___x_807_ == 0)
{
lean_object* v___x_808_; 
lean_dec_ref(v___x_794_);
lean_dec_ref(v_ctx_792_);
v___x_808_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_808_, 0, v_b_800_);
return v___x_808_;
}
else
{
lean_object* v___x_809_; lean_object* v_a_810_; lean_object* v___x_811_; lean_object* v___x_812_; uint8_t v___x_813_; 
v___x_809_ = lean_box(0);
v_a_810_ = lean_array_uget_borrowed(v_as_797_, v_i_799_);
v___x_811_ = lean_string_utf8_byte_size(v_a_810_);
v___x_812_ = lean_unsigned_to_nat(0u);
v___x_813_ = lean_nat_dec_eq(v___x_811_, v___x_812_);
if (v___x_813_ == 0)
{
lean_object* v_root_814_; lean_object* v_blocks_815_; lean_object* v_workspace_816_; lean_object* v___x_817_; 
v_root_814_ = lean_ctor_get(v_ctx_792_, 1);
v_blocks_815_ = lean_ctor_get(v_scan_793_, 3);
v_workspace_816_ = lean_ctor_get(v_scan_793_, 4);
lean_inc_ref(v___x_794_);
lean_inc_ref(v_root_814_);
v___x_817_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remap(v_root_814_, v___x_794_, v_unit_795_, v_blocks_815_, v_workspace_816_, v___x_796_, v_a_810_);
if (lean_obj_tag(v___x_817_) == 0)
{
lean_object* v_a_818_; lean_object* v___x_819_; 
v_a_818_ = lean_ctor_get(v___x_817_, 0);
lean_inc(v_a_818_);
lean_dec_ref_known(v___x_817_, 1);
v___x_819_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v_a_818_);
if (lean_obj_tag(v___x_819_) == 0)
{
lean_dec_ref_known(v___x_819_, 1);
v_a_803_ = v___x_809_;
goto v___jp_802_;
}
else
{
lean_dec_ref(v___x_794_);
lean_dec_ref(v_ctx_792_);
return v___x_819_;
}
}
else
{
lean_object* v_a_820_; lean_object* v___x_822_; uint8_t v_isShared_823_; uint8_t v_isSharedCheck_827_; 
lean_dec_ref(v___x_794_);
lean_dec_ref(v_ctx_792_);
v_a_820_ = lean_ctor_get(v___x_817_, 0);
v_isSharedCheck_827_ = !lean_is_exclusive(v___x_817_);
if (v_isSharedCheck_827_ == 0)
{
v___x_822_ = v___x_817_;
v_isShared_823_ = v_isSharedCheck_827_;
goto v_resetjp_821_;
}
else
{
lean_inc(v_a_820_);
lean_dec(v___x_817_);
v___x_822_ = lean_box(0);
v_isShared_823_ = v_isSharedCheck_827_;
goto v_resetjp_821_;
}
v_resetjp_821_:
{
lean_object* v___x_825_; 
if (v_isShared_823_ == 0)
{
v___x_825_ = v___x_822_;
goto v_reusejp_824_;
}
else
{
lean_object* v_reuseFailAlloc_826_; 
v_reuseFailAlloc_826_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_826_, 0, v_a_820_);
v___x_825_ = v_reuseFailAlloc_826_;
goto v_reusejp_824_;
}
v_reusejp_824_:
{
return v___x_825_;
}
}
}
}
else
{
v_a_803_ = v___x_809_;
goto v___jp_802_;
}
}
v___jp_802_:
{
size_t v___x_804_; size_t v___x_805_; 
v___x_804_ = ((size_t)1ULL);
v___x_805_ = lean_usize_add(v_i_799_, v___x_804_);
v_i_799_ = v___x_805_;
v_b_800_ = v_a_803_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0___boxed(lean_object* v_ctx_828_, lean_object* v_scan_829_, lean_object* v___x_830_, lean_object* v_unit_831_, lean_object* v___x_832_, lean_object* v_as_833_, lean_object* v_sz_834_, lean_object* v_i_835_, lean_object* v_b_836_, lean_object* v___y_837_){
_start:
{
uint8_t v_unit_boxed_838_; uint8_t v___x_1336__boxed_839_; size_t v_sz_boxed_840_; size_t v_i_boxed_841_; lean_object* v_res_842_; 
v_unit_boxed_838_ = lean_unbox(v_unit_831_);
v___x_1336__boxed_839_ = lean_unbox(v___x_832_);
v_sz_boxed_840_ = lean_unbox_usize(v_sz_834_);
lean_dec(v_sz_834_);
v_i_boxed_841_ = lean_unbox_usize(v_i_835_);
lean_dec(v_i_835_);
v_res_842_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0(v_ctx_828_, v_scan_829_, v___x_830_, v_unit_boxed_838_, v___x_1336__boxed_839_, v_as_833_, v_sz_boxed_840_, v_i_boxed_841_, v_b_836_);
lean_dec_ref(v_as_833_);
lean_dec_ref(v_scan_829_);
return v_res_842_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake(lean_object* v_ctx_861_, uint8_t v_unit_862_, lean_object* v_scan_863_, lean_object* v_args_864_, lean_object* v_env_865_){
_start:
{
lean_object* v___x_867_; lean_object* v___y_869_; uint8_t v___y_870_; uint8_t v___y_871_; lean_object* v___y_872_; lean_object* v___y_873_; lean_object* v___y_950_; lean_object* v___x_962_; lean_object* v___x_963_; uint8_t v___x_964_; 
v___x_867_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v___x_962_ = lean_unsigned_to_nat(0u);
v___x_963_ = lean_array_get_size(v_args_864_);
v___x_964_ = lean_nat_dec_lt(v___x_962_, v___x_963_);
if (v___x_964_ == 0)
{
lean_object* v___x_965_; 
v___x_965_ = lean_box(0);
v___y_950_ = v___x_965_;
goto v___jp_949_;
}
else
{
lean_object* v___x_966_; lean_object* v___x_967_; 
v___x_966_ = lean_array_fget_borrowed(v_args_864_, v___x_962_);
lean_inc(v___x_966_);
v___x_967_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_967_, 0, v___x_966_);
v___y_950_ = v___x_967_;
goto v___jp_949_;
}
v___jp_868_:
{
lean_object* v___x_874_; lean_object* v___x_875_; lean_object* v___x_876_; uint8_t v___x_877_; lean_object* v_spawn_878_; lean_object* v___x_879_; lean_object* v___x_880_; 
v___x_874_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__2));
lean_inc_ref(v___y_873_);
v___x_875_ = l_Array_append___redArg(v___y_873_, v_args_864_);
lean_inc_ref(v___y_872_);
v___x_876_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_876_, 0, v___y_872_);
v___x_877_ = 0;
lean_inc_ref(v___y_869_);
v_spawn_878_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v_spawn_878_, 0, v___x_874_);
lean_ctor_set(v_spawn_878_, 1, v___y_869_);
lean_ctor_set(v_spawn_878_, 2, v___x_875_);
lean_ctor_set(v_spawn_878_, 3, v___x_876_);
lean_ctor_set(v_spawn_878_, 4, v_env_865_);
lean_ctor_set_uint8(v_spawn_878_, sizeof(void*)*5, v___y_870_);
lean_ctor_set_uint8(v_spawn_878_, sizeof(void*)*5 + 1, v___x_877_);
v___x_879_ = lean_box(0);
v___x_880_ = l_IO_Process_output(v_spawn_878_, v___x_879_);
if (lean_obj_tag(v___x_880_) == 0)
{
lean_object* v_a_881_; uint32_t v_exitCode_882_; lean_object* v_stdout_883_; lean_object* v_stderr_884_; lean_object* v___x_885_; lean_object* v___x_886_; lean_object* v___x_887_; lean_object* v___x_888_; lean_object* v___x_889_; size_t v_sz_890_; size_t v___x_891_; lean_object* v___x_892_; 
lean_dec_ref(v___y_869_);
v_a_881_ = lean_ctor_get(v___x_880_, 0);
lean_inc(v_a_881_);
lean_dec_ref_known(v___x_880_, 1);
v_exitCode_882_ = lean_ctor_get_uint32(v_a_881_, sizeof(void*)*2);
v_stdout_883_ = lean_ctor_get(v_a_881_, 0);
lean_inc_ref(v_stdout_883_);
v_stderr_884_ = lean_ctor_get(v_a_881_, 1);
lean_inc_ref(v_stderr_884_);
lean_dec(v_a_881_);
v___x_885_ = lean_unsigned_to_nat(2u);
v___x_886_ = lean_mk_empty_array_with_capacity(v___x_885_);
v___x_887_ = lean_array_push(v___x_886_, v_stdout_883_);
v___x_888_ = lean_array_push(v___x_887_, v_stderr_884_);
v___x_889_ = lean_box(0);
v_sz_890_ = lean_array_size(v___x_888_);
v___x_891_ = ((size_t)0ULL);
v___x_892_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_runLake_spec__0(v_ctx_861_, v_scan_863_, v___y_872_, v_unit_862_, v___y_871_, v___x_888_, v_sz_890_, v___x_891_, v___x_889_);
lean_dec_ref(v___x_888_);
if (lean_obj_tag(v___x_892_) == 0)
{
lean_object* v___x_894_; uint8_t v_isShared_895_; uint8_t v_isSharedCheck_916_; 
v_isSharedCheck_916_ = !lean_is_exclusive(v___x_892_);
if (v_isSharedCheck_916_ == 0)
{
lean_object* v_unused_917_; 
v_unused_917_ = lean_ctor_get(v___x_892_, 0);
lean_dec(v_unused_917_);
v___x_894_ = v___x_892_;
v_isShared_895_ = v_isSharedCheck_916_;
goto v_resetjp_893_;
}
else
{
lean_dec(v___x_892_);
v___x_894_ = lean_box(0);
v_isShared_895_ = v_isSharedCheck_916_;
goto v_resetjp_893_;
}
v_resetjp_893_:
{
uint32_t v___x_896_; uint8_t v___x_897_; 
v___x_896_ = 0;
v___x_897_ = lean_uint32_dec_eq(v_exitCode_882_, v___x_896_);
if (v___x_897_ == 0)
{
lean_object* v___x_898_; lean_object* v___x_899_; lean_object* v___x_900_; lean_object* v___x_901_; lean_object* v___x_902_; lean_object* v___x_903_; lean_object* v___x_904_; lean_object* v___x_905_; lean_object* v___x_906_; lean_object* v___x_907_; lean_object* v___x_908_; lean_object* v___x_910_; 
v___x_898_ = lean_unsigned_to_nat(0u);
v___x_899_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__0));
v___x_900_ = lean_array_get_borrowed(v___x_867_, v_args_864_, v___x_898_);
v___x_901_ = lean_string_append(v___x_899_, v___x_900_);
v___x_902_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__1));
v___x_903_ = lean_string_append(v___x_901_, v___x_902_);
v___x_904_ = lean_uint32_to_nat(v_exitCode_882_);
v___x_905_ = l_Nat_reprFast(v___x_904_);
v___x_906_ = lean_string_append(v___x_903_, v___x_905_);
lean_dec_ref(v___x_905_);
v___x_907_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_906_, v___x_867_);
v___x_908_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_908_, 0, v___x_907_);
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 0, v___x_908_);
v___x_910_ = v___x_894_;
goto v_reusejp_909_;
}
else
{
lean_object* v_reuseFailAlloc_911_; 
v_reuseFailAlloc_911_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_911_, 0, v___x_908_);
v___x_910_ = v_reuseFailAlloc_911_;
goto v_reusejp_909_;
}
v_reusejp_909_:
{
return v___x_910_;
}
}
else
{
lean_object* v___x_912_; lean_object* v___x_914_; 
v___x_912_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9));
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 0, v___x_912_);
v___x_914_ = v___x_894_;
goto v_reusejp_913_;
}
else
{
lean_object* v_reuseFailAlloc_915_; 
v_reuseFailAlloc_915_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_915_, 0, v___x_912_);
v___x_914_ = v_reuseFailAlloc_915_;
goto v_reusejp_913_;
}
v_reusejp_913_:
{
return v___x_914_;
}
}
}
}
else
{
lean_object* v_a_918_; lean_object* v___x_920_; uint8_t v_isShared_921_; uint8_t v_isSharedCheck_925_; 
v_a_918_ = lean_ctor_get(v___x_892_, 0);
v_isSharedCheck_925_ = !lean_is_exclusive(v___x_892_);
if (v_isSharedCheck_925_ == 0)
{
v___x_920_ = v___x_892_;
v_isShared_921_ = v_isSharedCheck_925_;
goto v_resetjp_919_;
}
else
{
lean_inc(v_a_918_);
lean_dec(v___x_892_);
v___x_920_ = lean_box(0);
v_isShared_921_ = v_isSharedCheck_925_;
goto v_resetjp_919_;
}
v_resetjp_919_:
{
lean_object* v___x_923_; 
if (v_isShared_921_ == 0)
{
v___x_923_ = v___x_920_;
goto v_reusejp_922_;
}
else
{
lean_object* v_reuseFailAlloc_924_; 
v_reuseFailAlloc_924_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_924_, 0, v_a_918_);
v___x_923_ = v_reuseFailAlloc_924_;
goto v_reusejp_922_;
}
v_reusejp_922_:
{
return v___x_923_;
}
}
}
}
else
{
lean_object* v_a_926_; lean_object* v___x_928_; uint8_t v_isShared_929_; uint8_t v_isSharedCheck_941_; 
lean_dec_ref(v___y_872_);
lean_dec_ref(v_ctx_861_);
v_a_926_ = lean_ctor_get(v___x_880_, 0);
v_isSharedCheck_941_ = !lean_is_exclusive(v___x_880_);
if (v_isSharedCheck_941_ == 0)
{
v___x_928_ = v___x_880_;
v_isShared_929_ = v_isSharedCheck_941_;
goto v_resetjp_927_;
}
else
{
lean_inc(v_a_926_);
lean_dec(v___x_880_);
v___x_928_ = lean_box(0);
v_isShared_929_ = v_isSharedCheck_941_;
goto v_resetjp_927_;
}
v_resetjp_927_:
{
lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v___x_939_; 
v___x_930_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__0));
v___x_931_ = lean_string_append(v___x_930_, v___y_869_);
lean_dec_ref(v___y_869_);
v___x_932_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__2));
v___x_933_ = lean_string_append(v___x_931_, v___x_932_);
v___x_934_ = lean_io_error_to_string(v_a_926_);
v___x_935_ = lean_string_append(v___x_933_, v___x_934_);
lean_dec_ref(v___x_934_);
v___x_936_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_935_, v___x_867_);
v___x_937_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_937_, 0, v___x_936_);
if (v_isShared_929_ == 0)
{
lean_ctor_set_tag(v___x_928_, 0);
lean_ctor_set(v___x_928_, 0, v___x_937_);
v___x_939_ = v___x_928_;
goto v_reusejp_938_;
}
else
{
lean_object* v_reuseFailAlloc_940_; 
v_reuseFailAlloc_940_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_940_, 0, v___x_937_);
v___x_939_ = v_reuseFailAlloc_940_;
goto v_reusejp_938_;
}
v_reusejp_938_:
{
return v___x_939_;
}
}
}
}
v___jp_942_:
{
lean_object* v_workspace_943_; lean_object* v_lake_944_; uint8_t v_verbose_945_; uint8_t v___x_946_; 
v_workspace_943_ = lean_ctor_get(v_ctx_861_, 4);
v_lake_944_ = lean_ctor_get(v_ctx_861_, 6);
v_verbose_945_ = lean_ctor_get_uint8(v_ctx_861_, sizeof(void*)*11);
v___x_946_ = 1;
if (v_verbose_945_ == 0)
{
lean_object* v___x_947_; 
v___x_947_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__4));
lean_inc_ref(v_workspace_943_);
lean_inc_ref(v_lake_944_);
v___y_869_ = v_lake_944_;
v___y_870_ = v___x_946_;
v___y_871_ = v_verbose_945_;
v___y_872_ = v_workspace_943_;
v___y_873_ = v___x_947_;
goto v___jp_868_;
}
else
{
lean_object* v___x_948_; 
v___x_948_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__6));
lean_inc_ref(v_workspace_943_);
lean_inc_ref(v_lake_944_);
v___y_869_ = v_lake_944_;
v___y_870_ = v___x_946_;
v___y_871_ = v_verbose_945_;
v___y_872_ = v_workspace_943_;
v___y_873_ = v___x_948_;
goto v___jp_868_;
}
}
v___jp_949_:
{
lean_object* v___x_951_; uint8_t v___x_952_; 
v___x_951_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__8));
v___x_952_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_950_, v___x_951_);
lean_dec(v___y_950_);
if (v___x_952_ == 0)
{
goto v___jp_942_;
}
else
{
lean_object* v___x_953_; 
lean_inc_ref(v_ctx_861_);
v___x_953_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(v_ctx_861_);
if (lean_obj_tag(v___x_953_) == 0)
{
lean_dec_ref_known(v___x_953_, 1);
goto v___jp_942_;
}
else
{
lean_object* v_a_954_; lean_object* v___x_956_; uint8_t v_isShared_957_; uint8_t v_isSharedCheck_961_; 
lean_dec_ref(v_env_865_);
lean_dec_ref(v_ctx_861_);
v_a_954_ = lean_ctor_get(v___x_953_, 0);
v_isSharedCheck_961_ = !lean_is_exclusive(v___x_953_);
if (v_isSharedCheck_961_ == 0)
{
v___x_956_ = v___x_953_;
v_isShared_957_ = v_isSharedCheck_961_;
goto v_resetjp_955_;
}
else
{
lean_inc(v_a_954_);
lean_dec(v___x_953_);
v___x_956_ = lean_box(0);
v_isShared_957_ = v_isSharedCheck_961_;
goto v_resetjp_955_;
}
v_resetjp_955_:
{
lean_object* v___x_959_; 
if (v_isShared_957_ == 0)
{
v___x_959_ = v___x_956_;
goto v_reusejp_958_;
}
else
{
lean_object* v_reuseFailAlloc_960_; 
v_reuseFailAlloc_960_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_960_, 0, v_a_954_);
v___x_959_ = v_reuseFailAlloc_960_;
goto v_reusejp_958_;
}
v_reusejp_958_:
{
return v___x_959_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___boxed(lean_object* v_ctx_968_, lean_object* v_unit_969_, lean_object* v_scan_970_, lean_object* v_args_971_, lean_object* v_env_972_, lean_object* v_a_973_){
_start:
{
uint8_t v_unit_boxed_974_; lean_object* v_res_975_; 
v_unit_boxed_974_ = lean_unbox(v_unit_969_);
v_res_975_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake(v_ctx_968_, v_unit_boxed_974_, v_scan_970_, v_args_971_, v_env_972_);
lean_dec_ref(v_args_971_);
lean_dec_ref(v_scan_970_);
return v_res_975_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0(lean_object* v___y_976_, lean_object* v_as_977_, size_t v_sz_978_, size_t v_i_979_, lean_object* v_b_980_){
_start:
{
lean_object* v_a_983_; uint8_t v___x_987_; 
v___x_987_ = lean_usize_dec_lt(v_i_979_, v_sz_978_);
if (v___x_987_ == 0)
{
lean_object* v___x_988_; 
lean_dec_ref(v___y_976_);
v___x_988_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_988_, 0, v_b_980_);
return v___x_988_;
}
else
{
lean_object* v_a_989_; lean_object* v_fileName_990_; lean_object* v___x_991_; lean_object* v___x_992_; lean_object* v___x_993_; lean_object* v___x_994_; lean_object* v___x_995_; uint8_t v___x_996_; 
v_a_989_ = lean_array_uget_borrowed(v_as_977_, v_i_979_);
v_fileName_990_ = lean_ctor_get(v_a_989_, 1);
v___x_991_ = lean_box(0);
v___x_992_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2));
lean_inc_ref(v___y_976_);
v___x_993_ = lean_string_append(v___y_976_, v___x_992_);
v___x_994_ = lean_string_utf8_byte_size(v_fileName_990_);
v___x_995_ = lean_string_utf8_byte_size(v___x_993_);
v___x_996_ = lean_nat_dec_le(v___x_995_, v___x_994_);
if (v___x_996_ == 0)
{
lean_dec_ref(v___x_993_);
v_a_983_ = v___x_991_;
goto v___jp_982_;
}
else
{
lean_object* v___x_997_; uint8_t v___x_998_; 
v___x_997_ = lean_unsigned_to_nat(0u);
v___x_998_ = lean_string_memcmp(v_fileName_990_, v___x_993_, v___x_997_, v___x_997_, v___x_995_);
lean_dec_ref(v___x_993_);
if (v___x_998_ == 0)
{
v_a_983_ = v___x_991_;
goto v___jp_982_;
}
else
{
lean_object* v___x_999_; lean_object* v___x_1000_; 
lean_inc(v_a_989_);
v___x_999_ = l_IO_FS_DirEntry_path(v_a_989_);
v___x_1000_ = lean_io_remove_file(v___x_999_);
lean_dec_ref(v___x_999_);
if (lean_obj_tag(v___x_1000_) == 0)
{
lean_dec_ref_known(v___x_1000_, 1);
v_a_983_ = v___x_991_;
goto v___jp_982_;
}
else
{
lean_dec_ref(v___y_976_);
return v___x_1000_;
}
}
}
}
v___jp_982_:
{
size_t v___x_984_; size_t v___x_985_; 
v___x_984_ = ((size_t)1ULL);
v___x_985_ = lean_usize_add(v_i_979_, v___x_984_);
v_i_979_ = v___x_985_;
v_b_980_ = v_a_983_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0___boxed(lean_object* v___y_1001_, lean_object* v_as_1002_, lean_object* v_sz_1003_, lean_object* v_i_1004_, lean_object* v_b_1005_, lean_object* v___y_1006_){
_start:
{
size_t v_sz_boxed_1007_; size_t v_i_boxed_1008_; lean_object* v_res_1009_; 
v_sz_boxed_1007_ = lean_unbox_usize(v_sz_1003_);
lean_dec(v_sz_1003_);
v_i_boxed_1008_ = lean_unbox_usize(v_i_1004_);
lean_dec(v_i_1004_);
v_res_1009_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0(v___y_1001_, v_as_1002_, v_sz_boxed_1007_, v_i_boxed_1008_, v_b_1005_);
lean_dec_ref(v_as_1002_);
return v_res_1009_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg(lean_object* v_ctx_1011_, lean_object* v_val_1012_, lean_object* v___y_1013_, lean_object* v_as_x27_1014_, lean_object* v_b_1015_){
_start:
{
if (lean_obj_tag(v_as_x27_1014_) == 0)
{
lean_object* v___x_1017_; 
lean_dec_ref(v___y_1013_);
lean_dec_ref(v_val_1012_);
lean_dec_ref(v_ctx_1011_);
v___x_1017_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1017_, 0, v_b_1015_);
return v___x_1017_;
}
else
{
lean_object* v_head_1018_; lean_object* v_tail_1019_; lean_object* v_workspace_1020_; lean_object* v___x_1021_; lean_object* v___x_1022_; lean_object* v___x_1023_; lean_object* v___x_1024_; lean_object* v___x_1025_; lean_object* v___x_1026_; lean_object* v___x_1027_; uint8_t v___x_1028_; 
v_head_1018_ = lean_ctor_get(v_as_x27_1014_, 0);
v_tail_1019_ = lean_ctor_get(v_as_x27_1014_, 1);
v_workspace_1020_ = lean_ctor_get(v_ctx_1011_, 4);
v___x_1021_ = lean_box(0);
v___x_1022_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___closed__0));
lean_inc_ref(v_workspace_1020_);
v___x_1023_ = l_System_FilePath_join(v_workspace_1020_, v___x_1022_);
v___x_1024_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake___closed__7));
v___x_1025_ = l_System_FilePath_join(v___x_1023_, v___x_1024_);
lean_inc(v_head_1018_);
v___x_1026_ = l_System_FilePath_join(v___x_1025_, v_head_1018_);
lean_inc_ref(v_val_1012_);
v___x_1027_ = l_System_FilePath_join(v___x_1026_, v_val_1012_);
v___x_1028_ = l_System_FilePath_isDir(v___x_1027_);
if (v___x_1028_ == 0)
{
lean_dec_ref(v___x_1027_);
v_as_x27_1014_ = v_tail_1019_;
v_b_1015_ = v___x_1021_;
goto _start;
}
else
{
lean_object* v___x_1030_; 
v___x_1030_ = lean_io_read_dir(v___x_1027_);
lean_dec_ref(v___x_1027_);
if (lean_obj_tag(v___x_1030_) == 0)
{
lean_object* v_a_1031_; size_t v_sz_1032_; size_t v___x_1033_; lean_object* v___x_1034_; 
v_a_1031_ = lean_ctor_get(v___x_1030_, 0);
lean_inc(v_a_1031_);
lean_dec_ref_known(v___x_1030_, 1);
v_sz_1032_ = lean_array_size(v_a_1031_);
v___x_1033_ = ((size_t)0ULL);
lean_inc_ref(v___y_1013_);
v___x_1034_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__0(v___y_1013_, v_a_1031_, v_sz_1032_, v___x_1033_, v___x_1021_);
lean_dec(v_a_1031_);
if (lean_obj_tag(v___x_1034_) == 0)
{
lean_dec_ref_known(v___x_1034_, 1);
v_as_x27_1014_ = v_tail_1019_;
v_b_1015_ = v___x_1021_;
goto _start;
}
else
{
lean_dec_ref(v___y_1013_);
lean_dec_ref(v_val_1012_);
lean_dec_ref(v_ctx_1011_);
return v___x_1034_;
}
}
else
{
lean_object* v_a_1036_; lean_object* v___x_1038_; uint8_t v_isShared_1039_; uint8_t v_isSharedCheck_1043_; 
lean_dec_ref(v___y_1013_);
lean_dec_ref(v_val_1012_);
lean_dec_ref(v_ctx_1011_);
v_a_1036_ = lean_ctor_get(v___x_1030_, 0);
v_isSharedCheck_1043_ = !lean_is_exclusive(v___x_1030_);
if (v_isSharedCheck_1043_ == 0)
{
v___x_1038_ = v___x_1030_;
v_isShared_1039_ = v_isSharedCheck_1043_;
goto v_resetjp_1037_;
}
else
{
lean_inc(v_a_1036_);
lean_dec(v___x_1030_);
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
v_reuseFailAlloc_1042_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg___boxed(lean_object* v_ctx_1044_, lean_object* v_val_1045_, lean_object* v___y_1046_, lean_object* v_as_x27_1047_, lean_object* v_b_1048_, lean_object* v___y_1049_){
_start:
{
lean_object* v_res_1050_; 
v_res_1050_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg(v_ctx_1044_, v_val_1045_, v___y_1046_, v_as_x27_1047_, v_b_1048_);
lean_dec(v_as_x27_1047_);
return v_res_1050_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1(void){
_start:
{
lean_object* v___x_1052_; lean_object* v___x_1053_; lean_object* v___x_1054_; 
v___x_1052_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__0));
v___x_1053_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__0));
v___x_1054_ = l_System_FilePath_join(v___x_1053_, v___x_1052_);
return v___x_1054_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4(void){
_start:
{
lean_object* v___x_1059_; lean_object* v___x_1060_; lean_object* v___x_1061_; 
v___x_1059_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__3));
v___x_1060_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__1);
v___x_1061_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1061_, 0, v___x_1060_);
lean_ctor_set(v___x_1061_, 1, v___x_1059_);
return v___x_1061_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(lean_object* v_ctx_1062_, lean_object* v_relative_1063_){
_start:
{
lean_object* v___x_1065_; 
lean_inc_ref(v_relative_1063_);
v___x_1065_ = l_System_FilePath_parent(v_relative_1063_);
if (lean_obj_tag(v___x_1065_) == 1)
{
lean_object* v_val_1066_; lean_object* v___y_1068_; lean_object* v___x_1080_; 
v_val_1066_ = lean_ctor_get(v___x_1065_, 0);
lean_inc(v_val_1066_);
lean_dec_ref_known(v___x_1065_, 1);
v___x_1080_ = l_System_FilePath_fileStem(v_relative_1063_);
if (lean_obj_tag(v___x_1080_) == 0)
{
lean_object* v___x_1081_; 
v___x_1081_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v___y_1068_ = v___x_1081_;
goto v___jp_1067_;
}
else
{
lean_object* v_val_1082_; 
v_val_1082_ = lean_ctor_get(v___x_1080_, 0);
lean_inc(v_val_1082_);
lean_dec_ref_known(v___x_1080_, 1);
v___y_1068_ = v_val_1082_;
goto v___jp_1067_;
}
v___jp_1067_:
{
lean_object* v___x_1069_; lean_object* v___x_1070_; lean_object* v___x_1071_; 
v___x_1069_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___closed__4);
v___x_1070_ = lean_box(0);
v___x_1071_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg(v_ctx_1062_, v_val_1066_, v___y_1068_, v___x_1069_, v___x_1070_);
if (lean_obj_tag(v___x_1071_) == 0)
{
lean_object* v___x_1073_; uint8_t v_isShared_1074_; uint8_t v_isSharedCheck_1078_; 
v_isSharedCheck_1078_ = !lean_is_exclusive(v___x_1071_);
if (v_isSharedCheck_1078_ == 0)
{
lean_object* v_unused_1079_; 
v_unused_1079_ = lean_ctor_get(v___x_1071_, 0);
lean_dec(v_unused_1079_);
v___x_1073_ = v___x_1071_;
v_isShared_1074_ = v_isSharedCheck_1078_;
goto v_resetjp_1072_;
}
else
{
lean_dec(v___x_1071_);
v___x_1073_ = lean_box(0);
v_isShared_1074_ = v_isSharedCheck_1078_;
goto v_resetjp_1072_;
}
v_resetjp_1072_:
{
lean_object* v___x_1076_; 
if (v_isShared_1074_ == 0)
{
lean_ctor_set(v___x_1073_, 0, v___x_1070_);
v___x_1076_ = v___x_1073_;
goto v_reusejp_1075_;
}
else
{
lean_object* v_reuseFailAlloc_1077_; 
v_reuseFailAlloc_1077_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1077_, 0, v___x_1070_);
v___x_1076_ = v_reuseFailAlloc_1077_;
goto v_reusejp_1075_;
}
v_reusejp_1075_:
{
return v___x_1076_;
}
}
}
else
{
return v___x_1071_;
}
}
}
else
{
lean_object* v___x_1083_; lean_object* v___x_1084_; 
lean_dec(v___x_1065_);
lean_dec_ref(v_relative_1063_);
lean_dec_ref(v_ctx_1062_);
v___x_1083_ = lean_box(0);
v___x_1084_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1084_, 0, v___x_1083_);
return v___x_1084_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts___boxed(lean_object* v_ctx_1085_, lean_object* v_relative_1086_, lean_object* v_a_1087_){
_start:
{
lean_object* v_res_1088_; 
v_res_1088_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_1085_, v_relative_1086_);
return v_res_1088_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1(lean_object* v_ctx_1089_, lean_object* v_val_1090_, lean_object* v___y_1091_, lean_object* v_as_1092_, lean_object* v_as_x27_1093_, lean_object* v_b_1094_, lean_object* v_a_1095_){
_start:
{
lean_object* v___x_1097_; 
v___x_1097_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___redArg(v_ctx_1089_, v_val_1090_, v___y_1091_, v_as_x27_1093_, v_b_1094_);
return v___x_1097_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1___boxed(lean_object* v_ctx_1098_, lean_object* v_val_1099_, lean_object* v___y_1100_, lean_object* v_as_1101_, lean_object* v_as_x27_1102_, lean_object* v_b_1103_, lean_object* v_a_1104_, lean_object* v___y_1105_){
_start:
{
lean_object* v_res_1106_; 
v_res_1106_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Workspace_removeArtifacts_spec__1(v_ctx_1098_, v_val_1099_, v___y_1100_, v_as_1101_, v_as_x27_1102_, v_b_1103_, v_a_1104_);
lean_dec(v_as_x27_1102_);
lean_dec(v_as_1101_);
return v_res_1106_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine(lean_object* v_ctx_1108_){
_start:
{
lean_object* v_settings_1109_; lean_object* v_packagesDir_x3f_1110_; 
v_settings_1109_ = lean_ctor_get(v_ctx_1108_, 7);
lean_inc_ref(v_settings_1109_);
lean_dec_ref(v_ctx_1108_);
v_packagesDir_x3f_1110_ = lean_ctor_get(v_settings_1109_, 2);
lean_inc(v_packagesDir_x3f_1110_);
lean_dec_ref(v_settings_1109_);
if (lean_obj_tag(v_packagesDir_x3f_1110_) == 0)
{
lean_object* v___x_1111_; 
v___x_1111_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
return v___x_1111_;
}
else
{
lean_object* v_val_1112_; lean_object* v___x_1114_; uint8_t v_isShared_1115_; uint8_t v_isSharedCheck_1124_; 
v_val_1112_ = lean_ctor_get(v_packagesDir_x3f_1110_, 0);
v_isSharedCheck_1124_ = !lean_is_exclusive(v_packagesDir_x3f_1110_);
if (v_isSharedCheck_1124_ == 0)
{
v___x_1114_ = v_packagesDir_x3f_1110_;
v_isShared_1115_ = v_isSharedCheck_1124_;
goto v_resetjp_1113_;
}
else
{
lean_inc(v_val_1112_);
lean_dec(v_packagesDir_x3f_1110_);
v___x_1114_ = lean_box(0);
v_isShared_1115_ = v_isSharedCheck_1124_;
goto v_resetjp_1113_;
}
v_resetjp_1113_:
{
lean_object* v___x_1116_; lean_object* v___x_1118_; 
v___x_1116_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0));
if (v_isShared_1115_ == 0)
{
lean_ctor_set_tag(v___x_1114_, 3);
v___x_1118_ = v___x_1114_;
goto v_reusejp_1117_;
}
else
{
lean_object* v_reuseFailAlloc_1123_; 
v_reuseFailAlloc_1123_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1123_, 0, v_val_1112_);
v___x_1118_ = v_reuseFailAlloc_1123_;
goto v_reusejp_1117_;
}
v_reusejp_1117_:
{
lean_object* v___x_1119_; lean_object* v___x_1120_; lean_object* v___x_1121_; lean_object* v___x_1122_; 
v___x_1119_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_tomlValue(v___x_1118_);
v___x_1120_ = lean_string_append(v___x_1116_, v___x_1119_);
lean_dec_ref(v___x_1119_);
v___x_1121_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0));
v___x_1122_ = lean_string_append(v___x_1120_, v___x_1121_);
return v___x_1122_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1(lean_object* v_ws_1125_, lean_object* v_as_1126_, size_t v_sz_1127_, size_t v_i_1128_, lean_object* v_b_1129_){
_start:
{
uint8_t v___x_1131_; 
v___x_1131_ = lean_usize_dec_lt(v_i_1128_, v_sz_1127_);
if (v___x_1131_ == 0)
{
lean_object* v___x_1132_; 
lean_dec_ref(v_ws_1125_);
v___x_1132_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1132_, 0, v_b_1129_);
return v___x_1132_;
}
else
{
lean_object* v_a_1133_; lean_object* v_path_1134_; lean_object* v_text_1135_; lean_object* v___x_1136_; lean_object* v___x_1137_; 
v_a_1133_ = lean_array_uget_borrowed(v_as_1126_, v_i_1128_);
v_path_1134_ = lean_ctor_get(v_a_1133_, 0);
v_text_1135_ = lean_ctor_get(v_a_1133_, 1);
lean_inc_ref(v_path_1134_);
lean_inc_ref(v_ws_1125_);
v___x_1136_ = l_System_FilePath_join(v_ws_1125_, v_path_1134_);
lean_inc_ref(v_text_1135_);
v___x_1137_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1136_, v_text_1135_);
if (lean_obj_tag(v___x_1137_) == 0)
{
lean_object* v___x_1138_; lean_object* v___x_1139_; size_t v___x_1140_; size_t v___x_1141_; 
lean_dec_ref_known(v___x_1137_, 1);
v___x_1138_ = lean_box(0);
lean_inc_ref(v_path_1134_);
v___x_1139_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_b_1129_, v_path_1134_, v___x_1138_);
v___x_1140_ = ((size_t)1ULL);
v___x_1141_ = lean_usize_add(v_i_1128_, v___x_1140_);
v_i_1128_ = v___x_1141_;
v_b_1129_ = v___x_1139_;
goto _start;
}
else
{
lean_object* v_a_1143_; lean_object* v___x_1145_; uint8_t v_isShared_1146_; uint8_t v_isSharedCheck_1150_; 
lean_dec_ref(v_b_1129_);
lean_dec_ref(v_ws_1125_);
v_a_1143_ = lean_ctor_get(v___x_1137_, 0);
v_isSharedCheck_1150_ = !lean_is_exclusive(v___x_1137_);
if (v_isSharedCheck_1150_ == 0)
{
v___x_1145_ = v___x_1137_;
v_isShared_1146_ = v_isSharedCheck_1150_;
goto v_resetjp_1144_;
}
else
{
lean_inc(v_a_1143_);
lean_dec(v___x_1137_);
v___x_1145_ = lean_box(0);
v_isShared_1146_ = v_isSharedCheck_1150_;
goto v_resetjp_1144_;
}
v_resetjp_1144_:
{
lean_object* v___x_1148_; 
if (v_isShared_1146_ == 0)
{
v___x_1148_ = v___x_1145_;
goto v_reusejp_1147_;
}
else
{
lean_object* v_reuseFailAlloc_1149_; 
v_reuseFailAlloc_1149_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1149_, 0, v_a_1143_);
v___x_1148_ = v_reuseFailAlloc_1149_;
goto v_reusejp_1147_;
}
v_reusejp_1147_:
{
return v___x_1148_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1___boxed(lean_object* v_ws_1151_, lean_object* v_as_1152_, lean_object* v_sz_1153_, lean_object* v_i_1154_, lean_object* v_b_1155_, lean_object* v___y_1156_){
_start:
{
size_t v_sz_boxed_1157_; size_t v_i_boxed_1158_; lean_object* v_res_1159_; 
v_sz_boxed_1157_ = lean_unbox_usize(v_sz_1153_);
lean_dec(v_sz_1153_);
v_i_boxed_1158_ = lean_unbox_usize(v_i_1154_);
lean_dec(v_i_1154_);
v_res_1159_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1(v_ws_1151_, v_as_1152_, v_sz_boxed_1157_, v_i_boxed_1158_, v_b_1155_);
lean_dec_ref(v_as_1152_);
return v_res_1159_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0(lean_object* v_ws_1160_, lean_object* v_as_1161_, size_t v_sz_1162_, size_t v_i_1163_, lean_object* v_b_1164_){
_start:
{
uint8_t v___x_1166_; 
v___x_1166_ = lean_usize_dec_lt(v_i_1163_, v_sz_1162_);
if (v___x_1166_ == 0)
{
lean_object* v___x_1167_; 
lean_dec_ref(v_ws_1160_);
v___x_1167_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1167_, 0, v_b_1164_);
return v___x_1167_;
}
else
{
lean_object* v_a_1168_; lean_object* v_path_1169_; lean_object* v_prelude_1170_; lean_object* v_text_1171_; lean_object* v_postlude_1172_; lean_object* v___x_1173_; lean_object* v___x_1174_; lean_object* v___x_1175_; lean_object* v___x_1176_; 
v_a_1168_ = lean_array_uget_borrowed(v_as_1161_, v_i_1163_);
v_path_1169_ = lean_ctor_get(v_a_1168_, 2);
v_prelude_1170_ = lean_ctor_get(v_a_1168_, 3);
v_text_1171_ = lean_ctor_get(v_a_1168_, 4);
v_postlude_1172_ = lean_ctor_get(v_a_1168_, 5);
lean_inc_ref(v_path_1169_);
lean_inc_ref(v_ws_1160_);
v___x_1173_ = l_System_FilePath_join(v_ws_1160_, v_path_1169_);
lean_inc_ref(v_prelude_1170_);
v___x_1174_ = lean_string_append(v_prelude_1170_, v_text_1171_);
v___x_1175_ = lean_string_append(v___x_1174_, v_postlude_1172_);
v___x_1176_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1173_, v___x_1175_);
if (lean_obj_tag(v___x_1176_) == 0)
{
lean_object* v___x_1177_; lean_object* v___x_1178_; size_t v___x_1179_; size_t v___x_1180_; 
lean_dec_ref_known(v___x_1176_, 1);
v___x_1177_ = lean_box(0);
lean_inc_ref(v_path_1169_);
v___x_1178_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_b_1164_, v_path_1169_, v___x_1177_);
v___x_1179_ = ((size_t)1ULL);
v___x_1180_ = lean_usize_add(v_i_1163_, v___x_1179_);
v_i_1163_ = v___x_1180_;
v_b_1164_ = v___x_1178_;
goto _start;
}
else
{
lean_object* v_a_1182_; lean_object* v___x_1184_; uint8_t v_isShared_1185_; uint8_t v_isSharedCheck_1189_; 
lean_dec_ref(v_b_1164_);
lean_dec_ref(v_ws_1160_);
v_a_1182_ = lean_ctor_get(v___x_1176_, 0);
v_isSharedCheck_1189_ = !lean_is_exclusive(v___x_1176_);
if (v_isSharedCheck_1189_ == 0)
{
v___x_1184_ = v___x_1176_;
v_isShared_1185_ = v_isSharedCheck_1189_;
goto v_resetjp_1183_;
}
else
{
lean_inc(v_a_1182_);
lean_dec(v___x_1176_);
v___x_1184_ = lean_box(0);
v_isShared_1185_ = v_isSharedCheck_1189_;
goto v_resetjp_1183_;
}
v_resetjp_1183_:
{
lean_object* v___x_1187_; 
if (v_isShared_1185_ == 0)
{
v___x_1187_ = v___x_1184_;
goto v_reusejp_1186_;
}
else
{
lean_object* v_reuseFailAlloc_1188_; 
v_reuseFailAlloc_1188_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1188_, 0, v_a_1182_);
v___x_1187_ = v_reuseFailAlloc_1188_;
goto v_reusejp_1186_;
}
v_reusejp_1186_:
{
return v___x_1187_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0___boxed(lean_object* v_ws_1190_, lean_object* v_as_1191_, lean_object* v_sz_1192_, lean_object* v_i_1193_, lean_object* v_b_1194_, lean_object* v___y_1195_){
_start:
{
size_t v_sz_boxed_1196_; size_t v_i_boxed_1197_; lean_object* v_res_1198_; 
v_sz_boxed_1196_ = lean_unbox_usize(v_sz_1192_);
lean_dec(v_sz_1192_);
v_i_boxed_1197_ = lean_unbox_usize(v_i_1193_);
lean_dec(v_i_1193_);
v_res_1198_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0(v_ws_1190_, v_as_1191_, v_sz_boxed_1196_, v_i_boxed_1197_, v_b_1194_);
lean_dec_ref(v_as_1191_);
return v_res_1198_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0(uint8_t v___x_1199_, lean_object* v_x_1200_){
_start:
{
lean_object* v___x_1202_; lean_object* v___x_1203_; 
v___x_1202_ = lean_box(v___x_1199_);
v___x_1203_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1203_, 0, v___x_1202_);
return v___x_1203_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0___boxed(lean_object* v___x_1204_, lean_object* v_x_1205_, lean_object* v___y_1206_){
_start:
{
uint8_t v___x_5104__boxed_1207_; lean_object* v_res_1208_; 
v___x_5104__boxed_1207_ = lean_unbox(v___x_1204_);
v_res_1208_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0(v___x_5104__boxed_1207_, v_x_1205_);
lean_dec_ref(v_x_1205_);
return v_res_1208_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2(lean_object* v_val_1210_, lean_object* v___x_1211_, uint8_t v___x_1212_, lean_object* v_as_1213_, size_t v_i_1214_, size_t v_stop_1215_){
_start:
{
uint8_t v___x_1216_; 
v___x_1216_ = lean_usize_dec_eq(v_i_1214_, v_stop_1215_);
if (v___x_1216_ == 0)
{
lean_object* v___x_1217_; lean_object* v_path_1218_; uint8_t v___x_1219_; uint8_t v___y_1221_; uint8_t v___x_1225_; 
v___x_1217_ = lean_array_uget_borrowed(v_as_1213_, v_i_1214_);
v_path_1218_ = lean_ctor_get(v___x_1217_, 2);
v___x_1219_ = 1;
v___x_1225_ = lean_string_dec_eq(v_path_1218_, v_val_1210_);
if (v___x_1225_ == 0)
{
lean_object* v___x_1226_; lean_object* v___x_1227_; lean_object* v___x_1228_; uint8_t v___x_1229_; 
v___x_1226_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___closed__0));
lean_inc_ref(v___x_1211_);
v___x_1227_ = lean_string_append(v___x_1211_, v___x_1226_);
v___x_1228_ = lean_string_append(v___x_1227_, v_path_1218_);
v___x_1229_ = lean_string_dec_eq(v___x_1228_, v_val_1210_);
lean_dec_ref(v___x_1228_);
v___y_1221_ = v___x_1229_;
goto v___jp_1220_;
}
else
{
v___y_1221_ = v___x_1212_;
goto v___jp_1220_;
}
v___jp_1220_:
{
if (v___y_1221_ == 0)
{
size_t v___x_1222_; size_t v___x_1223_; 
v___x_1222_ = ((size_t)1ULL);
v___x_1223_ = lean_usize_add(v_i_1214_, v___x_1222_);
v_i_1214_ = v___x_1223_;
goto _start;
}
else
{
lean_dec_ref(v___x_1211_);
return v___x_1219_;
}
}
}
else
{
uint8_t v___x_1230_; 
lean_dec_ref(v___x_1211_);
v___x_1230_ = 0;
return v___x_1230_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2___boxed(lean_object* v_val_1231_, lean_object* v___x_1232_, lean_object* v___x_1233_, lean_object* v_as_1234_, lean_object* v_i_1235_, lean_object* v_stop_1236_){
_start:
{
uint8_t v___x_5121__boxed_1237_; size_t v_i_boxed_1238_; size_t v_stop_boxed_1239_; uint8_t v_res_1240_; lean_object* v_r_1241_; 
v___x_5121__boxed_1237_ = lean_unbox(v___x_1233_);
v_i_boxed_1238_ = lean_unbox_usize(v_i_1235_);
lean_dec(v_i_1235_);
v_stop_boxed_1239_ = lean_unbox_usize(v_stop_1236_);
lean_dec(v_stop_1236_);
v_res_1240_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2(v_val_1231_, v___x_1232_, v___x_5121__boxed_1237_, v_as_1234_, v_i_boxed_1238_, v_stop_boxed_1239_);
lean_dec_ref(v_as_1234_);
lean_dec_ref(v_val_1231_);
v_r_1241_ = lean_box(v_res_1240_);
return v_r_1241_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3(lean_object* v_ws_1242_, lean_object* v_a_1243_, lean_object* v_ctx_1244_, lean_object* v_later_1245_, lean_object* v___x_1246_, lean_object* v_as_1247_, size_t v_sz_1248_, size_t v_i_1249_, lean_object* v_b_1250_){
_start:
{
lean_object* v_a_1253_; uint8_t v___x_1257_; 
v___x_1257_ = lean_usize_dec_lt(v_i_1249_, v_sz_1248_);
if (v___x_1257_ == 0)
{
lean_object* v___x_1258_; 
lean_dec_ref(v___x_1246_);
lean_dec_ref(v_ctx_1244_);
lean_dec_ref(v_ws_1242_);
v___x_1258_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1258_, 0, v_b_1250_);
return v___x_1258_;
}
else
{
lean_object* v___x_1259_; lean_object* v_a_1260_; lean_object* v___x_1261_; lean_object* v___x_1262_; uint8_t v___x_1263_; 
v___x_1259_ = lean_box(0);
v_a_1260_ = lean_array_uget_borrowed(v_as_1247_, v_i_1249_);
lean_inc(v_a_1260_);
v___x_1261_ = l_System_FilePath_extension(v_a_1260_);
v___x_1262_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1));
v___x_1263_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___x_1261_, v___x_1262_);
lean_dec(v___x_1261_);
if (v___x_1263_ == 0)
{
v_a_1253_ = v___x_1259_;
goto v___jp_1252_;
}
else
{
lean_object* v___x_1264_; 
lean_inc(v_a_1260_);
lean_inc_ref(v_ws_1242_);
v___x_1264_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_ws_1242_, v_a_1260_);
if (lean_obj_tag(v___x_1264_) == 1)
{
lean_object* v_val_1265_; uint8_t v___x_1266_; 
v_val_1265_ = lean_ctor_get(v___x_1264_, 0);
lean_inc(v_val_1265_);
lean_dec_ref_known(v___x_1264_, 1);
v___x_1266_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_a_1243_, v_val_1265_);
if (v___x_1266_ == 0)
{
lean_object* v___x_1267_; 
v___x_1267_ = lean_io_remove_file(v_a_1260_);
if (lean_obj_tag(v___x_1267_) == 0)
{
lean_object* v___x_1270_; lean_object* v___x_1271_; uint8_t v___x_1272_; 
lean_dec_ref_known(v___x_1267_, 1);
v___x_1270_ = lean_unsigned_to_nat(0u);
v___x_1271_ = lean_array_get_size(v_later_1245_);
v___x_1272_ = lean_nat_dec_lt(v___x_1270_, v___x_1271_);
if (v___x_1272_ == 0)
{
goto v___jp_1268_;
}
else
{
if (v___x_1272_ == 0)
{
goto v___jp_1268_;
}
else
{
size_t v___x_1273_; size_t v___x_1274_; uint8_t v___x_1275_; 
v___x_1273_ = ((size_t)0ULL);
v___x_1274_ = lean_usize_of_nat(v___x_1271_);
lean_inc_ref(v___x_1246_);
v___x_1275_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2(v_val_1265_, v___x_1246_, v___x_1263_, v_later_1245_, v___x_1273_, v___x_1274_);
if (v___x_1275_ == 0)
{
goto v___jp_1268_;
}
else
{
lean_dec(v_val_1265_);
v_a_1253_ = v___x_1259_;
goto v___jp_1252_;
}
}
}
v___jp_1268_:
{
lean_object* v___x_1269_; 
lean_inc_ref(v_ctx_1244_);
v___x_1269_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_1244_, v_val_1265_);
if (lean_obj_tag(v___x_1269_) == 0)
{
lean_dec_ref_known(v___x_1269_, 1);
v_a_1253_ = v___x_1259_;
goto v___jp_1252_;
}
else
{
lean_dec_ref(v___x_1246_);
lean_dec_ref(v_ctx_1244_);
lean_dec_ref(v_ws_1242_);
return v___x_1269_;
}
}
}
else
{
lean_dec(v_val_1265_);
lean_dec_ref(v___x_1246_);
lean_dec_ref(v_ctx_1244_);
lean_dec_ref(v_ws_1242_);
return v___x_1267_;
}
}
else
{
lean_dec(v_val_1265_);
v_a_1253_ = v___x_1259_;
goto v___jp_1252_;
}
}
else
{
lean_dec(v___x_1264_);
v_a_1253_ = v___x_1259_;
goto v___jp_1252_;
}
}
}
v___jp_1252_:
{
size_t v___x_1254_; size_t v___x_1255_; 
v___x_1254_ = ((size_t)1ULL);
v___x_1255_ = lean_usize_add(v_i_1249_, v___x_1254_);
v_i_1249_ = v___x_1255_;
v_b_1250_ = v_a_1253_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3___boxed(lean_object* v_ws_1276_, lean_object* v_a_1277_, lean_object* v_ctx_1278_, lean_object* v_later_1279_, lean_object* v___x_1280_, lean_object* v_as_1281_, lean_object* v_sz_1282_, lean_object* v_i_1283_, lean_object* v_b_1284_, lean_object* v___y_1285_){
_start:
{
size_t v_sz_boxed_1286_; size_t v_i_boxed_1287_; lean_object* v_res_1288_; 
v_sz_boxed_1286_ = lean_unbox_usize(v_sz_1282_);
lean_dec(v_sz_1282_);
v_i_boxed_1287_ = lean_unbox_usize(v_i_1283_);
lean_dec(v_i_1283_);
v_res_1288_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3(v_ws_1276_, v_a_1277_, v_ctx_1278_, v_later_1279_, v___x_1280_, v_as_1281_, v_sz_boxed_1286_, v_i_boxed_1287_, v_b_1284_);
lean_dec_ref(v_as_1281_);
lean_dec_ref(v_later_1279_);
lean_dec_ref(v_a_1277_);
return v_res_1288_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3(lean_object* v_ws_1289_, lean_object* v_a_1290_, lean_object* v___x_1291_, lean_object* v_ctx_1292_, lean_object* v_later_1293_, lean_object* v_as_1294_, size_t v_sz_1295_, size_t v_i_1296_, lean_object* v_b_1297_){
_start:
{
lean_object* v_a_1300_; uint8_t v___x_1304_; 
v___x_1304_ = lean_usize_dec_lt(v_i_1296_, v_sz_1295_);
if (v___x_1304_ == 0)
{
lean_object* v___x_1305_; 
lean_dec_ref(v_ctx_1292_);
lean_dec_ref(v___x_1291_);
lean_dec_ref(v_ws_1289_);
v___x_1305_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1305_, 0, v_b_1297_);
return v___x_1305_;
}
else
{
lean_object* v___x_1306_; lean_object* v_a_1307_; lean_object* v___x_1308_; lean_object* v___x_1309_; uint8_t v___x_1310_; 
v___x_1306_ = lean_box(0);
v_a_1307_ = lean_array_uget_borrowed(v_as_1294_, v_i_1296_);
lean_inc(v_a_1307_);
v___x_1308_ = l_System_FilePath_extension(v_a_1307_);
v___x_1309_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packageFiles_spec__0___closed__1));
v___x_1310_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___x_1308_, v___x_1309_);
lean_dec(v___x_1308_);
if (v___x_1310_ == 0)
{
v_a_1300_ = v___x_1306_;
goto v___jp_1299_;
}
else
{
lean_object* v___x_1311_; 
lean_inc(v_a_1307_);
lean_inc_ref(v_ws_1289_);
v___x_1311_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_ws_1289_, v_a_1307_);
if (lean_obj_tag(v___x_1311_) == 1)
{
lean_object* v_val_1312_; uint8_t v___x_1313_; 
v_val_1312_ = lean_ctor_get(v___x_1311_, 0);
lean_inc(v_val_1312_);
lean_dec_ref_known(v___x_1311_, 1);
v___x_1313_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_a_1290_, v_val_1312_);
if (v___x_1313_ == 0)
{
lean_object* v___x_1314_; 
v___x_1314_ = lean_io_remove_file(v_a_1307_);
if (lean_obj_tag(v___x_1314_) == 0)
{
lean_object* v___x_1317_; lean_object* v___x_1318_; uint8_t v___x_1319_; 
lean_dec_ref_known(v___x_1314_, 1);
v___x_1317_ = lean_unsigned_to_nat(0u);
v___x_1318_ = lean_array_get_size(v_later_1293_);
v___x_1319_ = lean_nat_dec_lt(v___x_1317_, v___x_1318_);
if (v___x_1319_ == 0)
{
goto v___jp_1315_;
}
else
{
if (v___x_1319_ == 0)
{
goto v___jp_1315_;
}
else
{
size_t v___x_1320_; size_t v___x_1321_; uint8_t v___x_1322_; 
v___x_1320_ = ((size_t)0ULL);
v___x_1321_ = lean_usize_of_nat(v___x_1318_);
lean_inc_ref(v___x_1291_);
v___x_1322_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Workspace_write_spec__2(v_val_1312_, v___x_1291_, v___x_1310_, v_later_1293_, v___x_1320_, v___x_1321_);
if (v___x_1322_ == 0)
{
goto v___jp_1315_;
}
else
{
lean_dec(v_val_1312_);
v_a_1300_ = v___x_1306_;
goto v___jp_1299_;
}
}
}
v___jp_1315_:
{
lean_object* v___x_1316_; 
lean_inc_ref(v_ctx_1292_);
v___x_1316_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_1292_, v_val_1312_);
if (lean_obj_tag(v___x_1316_) == 0)
{
lean_dec_ref_known(v___x_1316_, 1);
v_a_1300_ = v___x_1306_;
goto v___jp_1299_;
}
else
{
lean_dec_ref(v_ctx_1292_);
lean_dec_ref(v___x_1291_);
lean_dec_ref(v_ws_1289_);
return v___x_1316_;
}
}
}
else
{
lean_dec(v_val_1312_);
lean_dec_ref(v_ctx_1292_);
lean_dec_ref(v___x_1291_);
lean_dec_ref(v_ws_1289_);
return v___x_1314_;
}
}
else
{
lean_dec(v_val_1312_);
v_a_1300_ = v___x_1306_;
goto v___jp_1299_;
}
}
else
{
lean_dec(v___x_1311_);
v_a_1300_ = v___x_1306_;
goto v___jp_1299_;
}
}
}
v___jp_1299_:
{
size_t v___x_1301_; size_t v___x_1302_; lean_object* v___x_1303_; 
v___x_1301_ = ((size_t)1ULL);
v___x_1302_ = lean_usize_add(v_i_1296_, v___x_1301_);
v___x_1303_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3_spec__3(v_ws_1289_, v_a_1290_, v_ctx_1292_, v_later_1293_, v___x_1291_, v_as_1294_, v_sz_1295_, v___x_1302_, v_a_1300_);
return v___x_1303_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3___boxed(lean_object* v_ws_1323_, lean_object* v_a_1324_, lean_object* v___x_1325_, lean_object* v_ctx_1326_, lean_object* v_later_1327_, lean_object* v_as_1328_, lean_object* v_sz_1329_, lean_object* v_i_1330_, lean_object* v_b_1331_, lean_object* v___y_1332_){
_start:
{
size_t v_sz_boxed_1333_; size_t v_i_boxed_1334_; lean_object* v_res_1335_; 
v_sz_boxed_1333_ = lean_unbox_usize(v_sz_1329_);
lean_dec(v_sz_1329_);
v_i_boxed_1334_ = lean_unbox_usize(v_i_1330_);
lean_dec(v_i_1330_);
v_res_1335_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3(v_ws_1323_, v_a_1324_, v___x_1325_, v_ctx_1326_, v_later_1327_, v_as_1328_, v_sz_boxed_1333_, v_i_boxed_1334_, v_b_1331_);
lean_dec_ref(v_as_1328_);
lean_dec_ref(v_later_1327_);
lean_dec_ref(v_a_1324_);
return v_res_1335_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4(lean_object* v_ws_1336_, lean_object* v_a_1337_, lean_object* v___x_1338_, lean_object* v_ctx_1339_, lean_object* v_later_1340_, lean_object* v_as_1341_, size_t v_sz_1342_, size_t v_i_1343_, lean_object* v_b_1344_){
_start:
{
uint8_t v___x_1346_; 
v___x_1346_ = lean_usize_dec_lt(v_i_1343_, v_sz_1342_);
if (v___x_1346_ == 0)
{
lean_object* v___x_1347_; 
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v___x_1338_);
lean_dec_ref(v_ws_1336_);
v___x_1347_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1347_, 0, v_b_1344_);
return v___x_1347_;
}
else
{
lean_object* v___x_1348_; lean_object* v___f_1349_; lean_object* v___x_1350_; lean_object* v_a_1351_; lean_object* v___x_1352_; lean_object* v___x_1353_; 
v___x_1348_ = lean_box(v___x_1346_);
v___f_1349_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___lam__0___boxed), 3, 1);
lean_closure_set(v___f_1349_, 0, v___x_1348_);
v___x_1350_ = lean_box(0);
v_a_1351_ = lean_array_uget_borrowed(v_as_1341_, v_i_1343_);
lean_inc(v_a_1351_);
lean_inc_ref(v_ws_1336_);
v___x_1352_ = l_System_FilePath_join(v_ws_1336_, v_a_1351_);
lean_inc_ref(v___x_1352_);
v___x_1353_ = l_IO_FS_createDirAll(v___x_1352_);
if (lean_obj_tag(v___x_1353_) == 0)
{
lean_object* v___x_1354_; 
lean_dec_ref_known(v___x_1353_, 1);
v___x_1354_ = l_System_FilePath_walkDir(v___x_1352_, v___f_1349_);
if (lean_obj_tag(v___x_1354_) == 0)
{
lean_object* v_a_1355_; size_t v_sz_1356_; size_t v___x_1357_; lean_object* v___x_1358_; 
v_a_1355_ = lean_ctor_get(v___x_1354_, 0);
lean_inc(v_a_1355_);
lean_dec_ref_known(v___x_1354_, 1);
v_sz_1356_ = lean_array_size(v_a_1355_);
v___x_1357_ = ((size_t)0ULL);
lean_inc_ref(v_ctx_1339_);
lean_inc_ref(v___x_1338_);
lean_inc_ref(v_ws_1336_);
v___x_1358_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__3(v_ws_1336_, v_a_1337_, v___x_1338_, v_ctx_1339_, v_later_1340_, v_a_1355_, v_sz_1356_, v___x_1357_, v___x_1350_);
lean_dec(v_a_1355_);
if (lean_obj_tag(v___x_1358_) == 0)
{
size_t v___x_1359_; size_t v___x_1360_; 
lean_dec_ref_known(v___x_1358_, 1);
v___x_1359_ = ((size_t)1ULL);
v___x_1360_ = lean_usize_add(v_i_1343_, v___x_1359_);
v_i_1343_ = v___x_1360_;
v_b_1344_ = v___x_1350_;
goto _start;
}
else
{
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v___x_1338_);
lean_dec_ref(v_ws_1336_);
return v___x_1358_;
}
}
else
{
lean_object* v_a_1362_; lean_object* v___x_1364_; uint8_t v_isShared_1365_; uint8_t v_isSharedCheck_1369_; 
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v___x_1338_);
lean_dec_ref(v_ws_1336_);
v_a_1362_ = lean_ctor_get(v___x_1354_, 0);
v_isSharedCheck_1369_ = !lean_is_exclusive(v___x_1354_);
if (v_isSharedCheck_1369_ == 0)
{
v___x_1364_ = v___x_1354_;
v_isShared_1365_ = v_isSharedCheck_1369_;
goto v_resetjp_1363_;
}
else
{
lean_inc(v_a_1362_);
lean_dec(v___x_1354_);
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
v_reuseFailAlloc_1368_ = lean_alloc_ctor(1, 1, 0);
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
}
else
{
lean_dec_ref(v___x_1352_);
lean_dec_ref(v___f_1349_);
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v___x_1338_);
lean_dec_ref(v_ws_1336_);
return v___x_1353_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4___boxed(lean_object* v_ws_1370_, lean_object* v_a_1371_, lean_object* v___x_1372_, lean_object* v_ctx_1373_, lean_object* v_later_1374_, lean_object* v_as_1375_, lean_object* v_sz_1376_, lean_object* v_i_1377_, lean_object* v_b_1378_, lean_object* v___y_1379_){
_start:
{
size_t v_sz_boxed_1380_; size_t v_i_boxed_1381_; lean_object* v_res_1382_; 
v_sz_boxed_1380_ = lean_unbox_usize(v_sz_1376_);
lean_dec(v_sz_1376_);
v_i_boxed_1381_ = lean_unbox_usize(v_i_1377_);
lean_dec(v_i_1377_);
v_res_1382_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4(v_ws_1370_, v_a_1371_, v___x_1372_, v_ctx_1373_, v_later_1374_, v_as_1375_, v_sz_boxed_1380_, v_i_boxed_1381_, v_b_1378_);
lean_dec_ref(v_as_1375_);
lean_dec_ref(v_later_1374_);
lean_dec_ref(v_a_1371_);
return v_res_1382_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0(void){
_start:
{
lean_object* v___x_1383_; lean_object* v___x_1384_; lean_object* v___x_1385_; 
v___x_1383_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0));
v___x_1384_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6);
v___x_1385_ = lean_string_append(v___x_1384_, v___x_1383_);
return v___x_1385_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1(void){
_start:
{
lean_object* v___x_1386_; lean_object* v___x_1387_; lean_object* v___x_1388_; 
v___x_1386_ = lean_box(0);
v___x_1387_ = lean_unsigned_to_nat(16u);
v___x_1388_ = lean_mk_array(v___x_1387_, v___x_1386_);
return v___x_1388_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2(void){
_start:
{
lean_object* v___x_1389_; lean_object* v___x_1390_; lean_object* v___x_1391_; 
v___x_1389_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__1);
v___x_1390_ = lean_unsigned_to_nat(0u);
v___x_1391_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1391_, 0, v___x_1390_);
lean_ctor_set(v___x_1391_, 1, v___x_1389_);
return v___x_1391_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write(lean_object* v_backend_1392_, lean_object* v_ctx_1393_, lean_object* v_scan_1394_, lean_object* v_csimp_1395_, lean_object* v_later_1396_){
_start:
{
lean_object* v_root_1398_; lean_object* v_workspace_1399_; lean_object* v___x_1400_; 
v_root_1398_ = lean_ctor_get(v_ctx_1393_, 1);
v_workspace_1399_ = lean_ctor_get(v_ctx_1393_, 4);
lean_inc_ref_n(v_workspace_1399_, 2);
v___x_1400_ = l_IO_FS_createDirAll(v_workspace_1399_);
if (lean_obj_tag(v___x_1400_) == 0)
{
lean_object* v___x_1401_; lean_object* v___x_1402_; lean_object* v___x_1403_; lean_object* v___x_1404_; 
lean_dec_ref_known(v___x_1400_, 1);
v___x_1401_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__4));
lean_inc_ref(v_workspace_1399_);
v___x_1402_ = l_System_FilePath_join(v_workspace_1399_, v___x_1401_);
v___x_1403_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__0);
v___x_1404_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1402_, v___x_1403_);
if (lean_obj_tag(v___x_1404_) == 0)
{
lean_object* v_lakefile_1405_; lean_object* v_supportFiles_1406_; lean_object* v_csimp_1407_; lean_object* v_ownedDirs_1408_; lean_object* v_require_1409_; lean_object* v_blocks_1410_; lean_object* v_workspace_1411_; lean_object* v___x_1412_; lean_object* v___x_1413_; lean_object* v___x_1414_; lean_object* v___x_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; 
lean_dec_ref_known(v___x_1404_, 1);
v_lakefile_1405_ = lean_ctor_get(v_backend_1392_, 8);
lean_inc_ref(v_lakefile_1405_);
v_supportFiles_1406_ = lean_ctor_get(v_backend_1392_, 9);
lean_inc_ref(v_supportFiles_1406_);
v_csimp_1407_ = lean_ctor_get(v_backend_1392_, 10);
lean_inc_ref(v_csimp_1407_);
v_ownedDirs_1408_ = lean_ctor_get(v_backend_1392_, 11);
lean_inc_ref(v_ownedDirs_1408_);
lean_dec_ref(v_backend_1392_);
v_require_1409_ = lean_ctor_get(v_scan_1394_, 1);
lean_inc_ref(v_require_1409_);
v_blocks_1410_ = lean_ctor_get(v_scan_1394_, 3);
lean_inc_ref(v_blocks_1410_);
v_workspace_1411_ = lean_ctor_get(v_scan_1394_, 4);
lean_inc_ref(v_workspace_1411_);
lean_dec_ref(v_scan_1394_);
v___x_1412_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__0));
lean_inc_ref(v_workspace_1399_);
v___x_1413_ = l_System_FilePath_join(v_workspace_1399_, v___x_1412_);
lean_inc_ref(v_ctx_1393_);
v___x_1414_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine(v_ctx_1393_);
v___x_1415_ = lean_string_append(v___x_1414_, v_lakefile_1405_);
lean_dec_ref(v_lakefile_1405_);
lean_inc_ref(v_root_1398_);
v___x_1416_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements(v_root_1398_, v_require_1409_);
lean_dec_ref(v_require_1409_);
v___x_1417_ = lean_string_append(v___x_1415_, v___x_1416_);
lean_dec_ref(v___x_1416_);
v___x_1418_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1413_, v___x_1417_);
if (lean_obj_tag(v___x_1418_) == 0)
{
lean_object* v___x_1419_; size_t v_sz_1420_; size_t v___x_1421_; lean_object* v___x_1422_; 
lean_dec_ref_known(v___x_1418_, 1);
v___x_1419_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___closed__2);
v_sz_1420_ = lean_array_size(v_blocks_1410_);
v___x_1421_ = ((size_t)0ULL);
lean_inc_ref(v_workspace_1399_);
v___x_1422_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__0(v_workspace_1399_, v_blocks_1410_, v_sz_1420_, v___x_1421_, v___x_1419_);
lean_dec_ref(v_blocks_1410_);
if (lean_obj_tag(v___x_1422_) == 0)
{
lean_object* v_a_1423_; lean_object* v___x_1424_; lean_object* v___x_1425_; size_t v_sz_1426_; lean_object* v___x_1427_; 
v_a_1423_ = lean_ctor_get(v___x_1422_, 0);
lean_inc(v_a_1423_);
lean_dec_ref_known(v___x_1422_, 1);
v___x_1424_ = l_Array_append___redArg(v_workspace_1411_, v_supportFiles_1406_);
lean_dec_ref(v_supportFiles_1406_);
v___x_1425_ = l_Array_append___redArg(v___x_1424_, v_csimp_1395_);
v_sz_1426_ = lean_array_size(v___x_1425_);
lean_inc_ref(v_workspace_1399_);
v___x_1427_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__1(v_workspace_1399_, v___x_1425_, v_sz_1426_, v___x_1421_, v_a_1423_);
lean_dec_ref(v___x_1425_);
if (lean_obj_tag(v___x_1427_) == 0)
{
lean_object* v_a_1428_; lean_object* v___x_1429_; lean_object* v___x_1430_; size_t v_sz_1431_; lean_object* v___x_1432_; 
v_a_1428_ = lean_ctor_get(v___x_1427_, 0);
lean_inc(v_a_1428_);
lean_dec_ref_known(v___x_1427_, 1);
lean_inc_ref(v_csimp_1407_);
v___x_1429_ = lean_array_push(v_ownedDirs_1408_, v_csimp_1407_);
v___x_1430_ = lean_box(0);
v_sz_1431_ = lean_array_size(v___x_1429_);
v___x_1432_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_write_spec__4(v_workspace_1399_, v_a_1428_, v_csimp_1407_, v_ctx_1393_, v_later_1396_, v___x_1429_, v_sz_1431_, v___x_1421_, v___x_1430_);
lean_dec_ref(v___x_1429_);
lean_dec(v_a_1428_);
if (lean_obj_tag(v___x_1432_) == 0)
{
lean_object* v___x_1434_; uint8_t v_isShared_1435_; uint8_t v_isSharedCheck_1439_; 
v_isSharedCheck_1439_ = !lean_is_exclusive(v___x_1432_);
if (v_isSharedCheck_1439_ == 0)
{
lean_object* v_unused_1440_; 
v_unused_1440_ = lean_ctor_get(v___x_1432_, 0);
lean_dec(v_unused_1440_);
v___x_1434_ = v___x_1432_;
v_isShared_1435_ = v_isSharedCheck_1439_;
goto v_resetjp_1433_;
}
else
{
lean_dec(v___x_1432_);
v___x_1434_ = lean_box(0);
v_isShared_1435_ = v_isSharedCheck_1439_;
goto v_resetjp_1433_;
}
v_resetjp_1433_:
{
lean_object* v___x_1437_; 
if (v_isShared_1435_ == 0)
{
lean_ctor_set(v___x_1434_, 0, v___x_1430_);
v___x_1437_ = v___x_1434_;
goto v_reusejp_1436_;
}
else
{
lean_object* v_reuseFailAlloc_1438_; 
v_reuseFailAlloc_1438_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1438_, 0, v___x_1430_);
v___x_1437_ = v_reuseFailAlloc_1438_;
goto v_reusejp_1436_;
}
v_reusejp_1436_:
{
return v___x_1437_;
}
}
}
else
{
return v___x_1432_;
}
}
else
{
lean_object* v_a_1441_; lean_object* v___x_1443_; uint8_t v_isShared_1444_; uint8_t v_isSharedCheck_1448_; 
lean_dec_ref(v_ownedDirs_1408_);
lean_dec_ref(v_csimp_1407_);
lean_dec_ref(v_workspace_1399_);
lean_dec_ref(v_ctx_1393_);
v_a_1441_ = lean_ctor_get(v___x_1427_, 0);
v_isSharedCheck_1448_ = !lean_is_exclusive(v___x_1427_);
if (v_isSharedCheck_1448_ == 0)
{
v___x_1443_ = v___x_1427_;
v_isShared_1444_ = v_isSharedCheck_1448_;
goto v_resetjp_1442_;
}
else
{
lean_inc(v_a_1441_);
lean_dec(v___x_1427_);
v___x_1443_ = lean_box(0);
v_isShared_1444_ = v_isSharedCheck_1448_;
goto v_resetjp_1442_;
}
v_resetjp_1442_:
{
lean_object* v___x_1446_; 
if (v_isShared_1444_ == 0)
{
v___x_1446_ = v___x_1443_;
goto v_reusejp_1445_;
}
else
{
lean_object* v_reuseFailAlloc_1447_; 
v_reuseFailAlloc_1447_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1447_, 0, v_a_1441_);
v___x_1446_ = v_reuseFailAlloc_1447_;
goto v_reusejp_1445_;
}
v_reusejp_1445_:
{
return v___x_1446_;
}
}
}
}
else
{
lean_object* v_a_1449_; lean_object* v___x_1451_; uint8_t v_isShared_1452_; uint8_t v_isSharedCheck_1456_; 
lean_dec_ref(v_workspace_1411_);
lean_dec_ref(v_ownedDirs_1408_);
lean_dec_ref(v_csimp_1407_);
lean_dec_ref(v_supportFiles_1406_);
lean_dec_ref(v_workspace_1399_);
lean_dec_ref(v_ctx_1393_);
v_a_1449_ = lean_ctor_get(v___x_1422_, 0);
v_isSharedCheck_1456_ = !lean_is_exclusive(v___x_1422_);
if (v_isSharedCheck_1456_ == 0)
{
v___x_1451_ = v___x_1422_;
v_isShared_1452_ = v_isSharedCheck_1456_;
goto v_resetjp_1450_;
}
else
{
lean_inc(v_a_1449_);
lean_dec(v___x_1422_);
v___x_1451_ = lean_box(0);
v_isShared_1452_ = v_isSharedCheck_1456_;
goto v_resetjp_1450_;
}
v_resetjp_1450_:
{
lean_object* v___x_1454_; 
if (v_isShared_1452_ == 0)
{
v___x_1454_ = v___x_1451_;
goto v_reusejp_1453_;
}
else
{
lean_object* v_reuseFailAlloc_1455_; 
v_reuseFailAlloc_1455_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1455_, 0, v_a_1449_);
v___x_1454_ = v_reuseFailAlloc_1455_;
goto v_reusejp_1453_;
}
v_reusejp_1453_:
{
return v___x_1454_;
}
}
}
}
else
{
lean_object* v_a_1457_; lean_object* v___x_1459_; uint8_t v_isShared_1460_; uint8_t v_isSharedCheck_1464_; 
lean_dec_ref(v_workspace_1411_);
lean_dec_ref(v_blocks_1410_);
lean_dec_ref(v_ownedDirs_1408_);
lean_dec_ref(v_csimp_1407_);
lean_dec_ref(v_supportFiles_1406_);
lean_dec_ref(v_workspace_1399_);
lean_dec_ref(v_ctx_1393_);
v_a_1457_ = lean_ctor_get(v___x_1418_, 0);
v_isSharedCheck_1464_ = !lean_is_exclusive(v___x_1418_);
if (v_isSharedCheck_1464_ == 0)
{
v___x_1459_ = v___x_1418_;
v_isShared_1460_ = v_isSharedCheck_1464_;
goto v_resetjp_1458_;
}
else
{
lean_inc(v_a_1457_);
lean_dec(v___x_1418_);
v___x_1459_ = lean_box(0);
v_isShared_1460_ = v_isSharedCheck_1464_;
goto v_resetjp_1458_;
}
v_resetjp_1458_:
{
lean_object* v___x_1462_; 
if (v_isShared_1460_ == 0)
{
v___x_1462_ = v___x_1459_;
goto v_reusejp_1461_;
}
else
{
lean_object* v_reuseFailAlloc_1463_; 
v_reuseFailAlloc_1463_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1463_, 0, v_a_1457_);
v___x_1462_ = v_reuseFailAlloc_1463_;
goto v_reusejp_1461_;
}
v_reusejp_1461_:
{
return v___x_1462_;
}
}
}
}
else
{
lean_object* v_a_1465_; lean_object* v___x_1467_; uint8_t v_isShared_1468_; uint8_t v_isSharedCheck_1472_; 
lean_dec_ref(v_workspace_1399_);
lean_dec_ref(v_scan_1394_);
lean_dec_ref(v_ctx_1393_);
lean_dec_ref(v_backend_1392_);
v_a_1465_ = lean_ctor_get(v___x_1404_, 0);
v_isSharedCheck_1472_ = !lean_is_exclusive(v___x_1404_);
if (v_isSharedCheck_1472_ == 0)
{
v___x_1467_ = v___x_1404_;
v_isShared_1468_ = v_isSharedCheck_1472_;
goto v_resetjp_1466_;
}
else
{
lean_inc(v_a_1465_);
lean_dec(v___x_1404_);
v___x_1467_ = lean_box(0);
v_isShared_1468_ = v_isSharedCheck_1472_;
goto v_resetjp_1466_;
}
v_resetjp_1466_:
{
lean_object* v___x_1470_; 
if (v_isShared_1468_ == 0)
{
v___x_1470_ = v___x_1467_;
goto v_reusejp_1469_;
}
else
{
lean_object* v_reuseFailAlloc_1471_; 
v_reuseFailAlloc_1471_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1471_, 0, v_a_1465_);
v___x_1470_ = v_reuseFailAlloc_1471_;
goto v_reusejp_1469_;
}
v_reusejp_1469_:
{
return v___x_1470_;
}
}
}
}
else
{
lean_dec_ref(v_workspace_1399_);
lean_dec_ref(v_scan_1394_);
lean_dec_ref(v_ctx_1393_);
lean_dec_ref(v_backend_1392_);
return v___x_1400_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write___boxed(lean_object* v_backend_1473_, lean_object* v_ctx_1474_, lean_object* v_scan_1475_, lean_object* v_csimp_1476_, lean_object* v_later_1477_, lean_object* v_a_1478_){
_start:
{
lean_object* v_res_1479_; 
v_res_1479_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_write(v_backend_1473_, v_ctx_1474_, v_scan_1475_, v_csimp_1476_, v_later_1477_);
lean_dec_ref(v_later_1477_);
lean_dec_ref(v_csimp_1476_);
return v_res_1479_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(lean_object* v_backend_1480_, lean_object* v_path_1481_){
_start:
{
lean_object* v_verificationDir_1482_; lean_object* v___x_1483_; uint8_t v___x_1484_; 
v_verificationDir_1482_ = lean_ctor_get(v_backend_1480_, 13);
lean_inc_ref(v_verificationDir_1482_);
lean_dec_ref(v_backend_1480_);
v___x_1483_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_skipped___closed__2));
v___x_1484_ = lean_string_dec_eq(v_verificationDir_1482_, v___x_1483_);
if (v___x_1484_ == 0)
{
lean_object* v___x_1485_; 
lean_inc_ref(v_path_1481_);
v___x_1485_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_verificationDir_1482_, v_path_1481_);
if (lean_obj_tag(v___x_1485_) == 0)
{
return v_path_1481_;
}
else
{
lean_object* v_val_1486_; 
lean_dec_ref(v_path_1481_);
v_val_1486_ = lean_ctor_get(v___x_1485_, 0);
lean_inc(v_val_1486_);
lean_dec_ref_known(v___x_1485_, 1);
return v_val_1486_;
}
}
else
{
lean_dec_ref(v_verificationDir_1482_);
return v_path_1481_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord(lean_object* v_ctx_1488_){
_start:
{
lean_object* v_workspace_1489_; lean_object* v___x_1490_; lean_object* v___x_1491_; 
v_workspace_1489_ = lean_ctor_get(v_ctx_1488_, 4);
lean_inc_ref(v_workspace_1489_);
lean_dec_ref(v_ctx_1488_);
v___x_1490_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord___closed__0));
v___x_1491_ = l_System_FilePath_join(v_workspace_1489_, v___x_1490_);
return v___x_1491_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0(size_t v_sz_1492_, size_t v_i_1493_, lean_object* v_bs_1494_){
_start:
{
uint8_t v___x_1495_; 
v___x_1495_ = lean_usize_dec_lt(v_i_1493_, v_sz_1492_);
if (v___x_1495_ == 0)
{
return v_bs_1494_;
}
else
{
lean_object* v_v_1496_; lean_object* v_path_1497_; lean_object* v___x_1498_; lean_object* v_bs_x27_1499_; size_t v___x_1500_; size_t v___x_1501_; lean_object* v___x_1502_; 
v_v_1496_ = lean_array_uget_borrowed(v_bs_1494_, v_i_1493_);
v_path_1497_ = lean_ctor_get(v_v_1496_, 1);
lean_inc_ref(v_path_1497_);
v___x_1498_ = lean_unsigned_to_nat(0u);
v_bs_x27_1499_ = lean_array_uset(v_bs_1494_, v_i_1493_, v___x_1498_);
v___x_1500_ = ((size_t)1ULL);
v___x_1501_ = lean_usize_add(v_i_1493_, v___x_1500_);
v___x_1502_ = lean_array_uset(v_bs_x27_1499_, v_i_1493_, v_path_1497_);
v_i_1493_ = v___x_1501_;
v_bs_1494_ = v___x_1502_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0___boxed(lean_object* v_sz_1504_, lean_object* v_i_1505_, lean_object* v_bs_1506_){
_start:
{
size_t v_sz_boxed_1507_; size_t v_i_boxed_1508_; lean_object* v_res_1509_; 
v_sz_boxed_1507_ = lean_unbox_usize(v_sz_1504_);
lean_dec(v_sz_1504_);
v_i_boxed_1508_ = lean_unbox_usize(v_i_1505_);
lean_dec(v_i_1505_);
v_res_1509_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0(v_sz_boxed_1507_, v_i_boxed_1508_, v_bs_1506_);
return v_res_1509_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1(lean_object* v_backend_1510_, lean_object* v_ctx_1511_, lean_object* v___y_1512_, lean_object* v_as_1513_, size_t v_sz_1514_, size_t v_i_1515_, lean_object* v_b_1516_){
_start:
{
lean_object* v_a_1519_; uint8_t v___x_1523_; 
v___x_1523_ = lean_usize_dec_lt(v_i_1515_, v_sz_1514_);
if (v___x_1523_ == 0)
{
lean_object* v___x_1524_; 
lean_dec_ref(v_ctx_1511_);
lean_dec_ref(v_backend_1510_);
v___x_1524_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1524_, 0, v_b_1516_);
return v___x_1524_;
}
else
{
lean_object* v___x_1525_; lean_object* v_a_1526_; uint8_t v___x_1530_; 
v___x_1525_ = lean_box(0);
v_a_1526_ = lean_array_uget_borrowed(v_as_1513_, v_i_1515_);
v___x_1530_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v___y_1512_, v_a_1526_);
if (v___x_1530_ == 0)
{
lean_object* v_workspace_1531_; lean_object* v___x_1532_; uint8_t v___x_1533_; 
v_workspace_1531_ = lean_ctor_get(v_ctx_1511_, 4);
lean_inc(v_a_1526_);
lean_inc_ref(v_workspace_1531_);
v___x_1532_ = l_System_FilePath_join(v_workspace_1531_, v_a_1526_);
v___x_1533_ = l_System_FilePath_pathExists(v___x_1532_);
if (v___x_1533_ == 0)
{
lean_dec_ref(v___x_1532_);
goto v___jp_1527_;
}
else
{
lean_object* v___x_1534_; 
v___x_1534_ = lean_io_remove_file(v___x_1532_);
lean_dec_ref(v___x_1532_);
if (lean_obj_tag(v___x_1534_) == 0)
{
lean_dec_ref_known(v___x_1534_, 1);
goto v___jp_1527_;
}
else
{
lean_dec_ref(v_ctx_1511_);
lean_dec_ref(v_backend_1510_);
return v___x_1534_;
}
}
}
else
{
v_a_1519_ = v___x_1525_;
goto v___jp_1518_;
}
v___jp_1527_:
{
lean_object* v___x_1528_; lean_object* v___x_1529_; 
lean_inc(v_a_1526_);
lean_inc_ref(v_backend_1510_);
v___x_1528_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_1510_, v_a_1526_);
lean_inc_ref(v_ctx_1511_);
v___x_1529_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_1511_, v___x_1528_);
if (lean_obj_tag(v___x_1529_) == 0)
{
lean_dec_ref_known(v___x_1529_, 1);
v_a_1519_ = v___x_1525_;
goto v___jp_1518_;
}
else
{
lean_dec_ref(v_ctx_1511_);
lean_dec_ref(v_backend_1510_);
return v___x_1529_;
}
}
}
v___jp_1518_:
{
size_t v___x_1520_; size_t v___x_1521_; 
v___x_1520_ = ((size_t)1ULL);
v___x_1521_ = lean_usize_add(v_i_1515_, v___x_1520_);
v_i_1515_ = v___x_1521_;
v_b_1516_ = v_a_1519_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1___boxed(lean_object* v_backend_1535_, lean_object* v_ctx_1536_, lean_object* v___y_1537_, lean_object* v_as_1538_, lean_object* v_sz_1539_, lean_object* v_i_1540_, lean_object* v_b_1541_, lean_object* v___y_1542_){
_start:
{
size_t v_sz_boxed_1543_; size_t v_i_boxed_1544_; lean_object* v_res_1545_; 
v_sz_boxed_1543_ = lean_unbox_usize(v_sz_1539_);
lean_dec(v_sz_1539_);
v_i_boxed_1544_ = lean_unbox_usize(v_i_1540_);
lean_dec(v_i_1540_);
v_res_1545_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1(v_backend_1535_, v_ctx_1536_, v___y_1537_, v_as_1538_, v_sz_boxed_1543_, v_i_boxed_1544_, v_b_1541_);
lean_dec_ref(v_as_1538_);
lean_dec_ref(v___y_1537_);
return v_res_1545_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2(lean_object* v_ctx_1546_, lean_object* v_as_1547_, size_t v_sz_1548_, size_t v_i_1549_, lean_object* v_b_1550_){
_start:
{
uint8_t v___x_1552_; 
v___x_1552_ = lean_usize_dec_lt(v_i_1549_, v_sz_1548_);
if (v___x_1552_ == 0)
{
lean_object* v___x_1553_; 
lean_dec_ref(v_ctx_1546_);
v___x_1553_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1553_, 0, v_b_1550_);
return v___x_1553_;
}
else
{
lean_object* v_workspace_1554_; lean_object* v_a_1555_; lean_object* v_path_1556_; lean_object* v___x_1557_; lean_object* v___x_1558_; lean_object* v___x_1559_; lean_object* v___x_1560_; 
v_workspace_1554_ = lean_ctor_get(v_ctx_1546_, 4);
v_a_1555_ = lean_array_uget_borrowed(v_as_1547_, v_i_1549_);
v_path_1556_ = lean_ctor_get(v_a_1555_, 1);
v___x_1557_ = lean_box(0);
lean_inc_ref(v_path_1556_);
lean_inc_ref(v_workspace_1554_);
v___x_1558_ = l_System_FilePath_join(v_workspace_1554_, v_path_1556_);
lean_inc(v_a_1555_);
v___x_1559_ = lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(v_a_1555_);
v___x_1560_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1558_, v___x_1559_);
if (lean_obj_tag(v___x_1560_) == 0)
{
size_t v___x_1561_; size_t v___x_1562_; 
lean_dec_ref_known(v___x_1560_, 1);
v___x_1561_ = ((size_t)1ULL);
v___x_1562_ = lean_usize_add(v_i_1549_, v___x_1561_);
v_i_1549_ = v___x_1562_;
v_b_1550_ = v___x_1557_;
goto _start;
}
else
{
lean_object* v_a_1564_; lean_object* v___x_1566_; uint8_t v_isShared_1567_; uint8_t v_isSharedCheck_1571_; 
lean_dec_ref(v_ctx_1546_);
v_a_1564_ = lean_ctor_get(v___x_1560_, 0);
v_isSharedCheck_1571_ = !lean_is_exclusive(v___x_1560_);
if (v_isSharedCheck_1571_ == 0)
{
v___x_1566_ = v___x_1560_;
v_isShared_1567_ = v_isSharedCheck_1571_;
goto v_resetjp_1565_;
}
else
{
lean_inc(v_a_1564_);
lean_dec(v___x_1560_);
v___x_1566_ = lean_box(0);
v_isShared_1567_ = v_isSharedCheck_1571_;
goto v_resetjp_1565_;
}
v_resetjp_1565_:
{
lean_object* v___x_1569_; 
if (v_isShared_1567_ == 0)
{
v___x_1569_ = v___x_1566_;
goto v_reusejp_1568_;
}
else
{
lean_object* v_reuseFailAlloc_1570_; 
v_reuseFailAlloc_1570_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1570_, 0, v_a_1564_);
v___x_1569_ = v_reuseFailAlloc_1570_;
goto v_reusejp_1568_;
}
v_reusejp_1568_:
{
return v___x_1569_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2___boxed(lean_object* v_ctx_1572_, lean_object* v_as_1573_, lean_object* v_sz_1574_, lean_object* v_i_1575_, lean_object* v_b_1576_, lean_object* v___y_1577_){
_start:
{
size_t v_sz_boxed_1578_; size_t v_i_boxed_1579_; lean_object* v_res_1580_; 
v_sz_boxed_1578_ = lean_unbox_usize(v_sz_1574_);
lean_dec(v_sz_1574_);
v_i_boxed_1579_ = lean_unbox_usize(v_i_1575_);
lean_dec(v_i_1575_);
v_res_1580_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2(v_ctx_1572_, v_as_1573_, v_sz_boxed_1578_, v_i_boxed_1579_, v_b_1576_);
lean_dec_ref(v_as_1573_);
return v_res_1580_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3(lean_object* v_current_1581_, lean_object* v_as_1582_, size_t v_i_1583_, size_t v_stop_1584_, lean_object* v_b_1585_){
_start:
{
lean_object* v___y_1587_; uint8_t v___x_1591_; 
v___x_1591_ = lean_usize_dec_eq(v_i_1583_, v_stop_1584_);
if (v___x_1591_ == 0)
{
lean_object* v___x_1592_; uint8_t v___x_1593_; 
v___x_1592_ = lean_array_uget_borrowed(v_as_1582_, v_i_1583_);
v___x_1593_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v_current_1581_, v___x_1592_);
if (v___x_1593_ == 0)
{
lean_object* v___x_1594_; 
lean_inc(v___x_1592_);
v___x_1594_ = lean_array_push(v_b_1585_, v___x_1592_);
v___y_1587_ = v___x_1594_;
goto v___jp_1586_;
}
else
{
v___y_1587_ = v_b_1585_;
goto v___jp_1586_;
}
}
else
{
return v_b_1585_;
}
v___jp_1586_:
{
size_t v___x_1588_; size_t v___x_1589_; 
v___x_1588_ = ((size_t)1ULL);
v___x_1589_ = lean_usize_add(v_i_1583_, v___x_1588_);
v_i_1583_ = v___x_1589_;
v_b_1585_ = v___y_1587_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3___boxed(lean_object* v_current_1595_, lean_object* v_as_1596_, lean_object* v_i_1597_, lean_object* v_stop_1598_, lean_object* v_b_1599_){
_start:
{
size_t v_i_boxed_1600_; size_t v_stop_boxed_1601_; lean_object* v_res_1602_; 
v_i_boxed_1600_ = lean_unbox_usize(v_i_1597_);
lean_dec(v_i_1597_);
v_stop_boxed_1601_ = lean_unbox_usize(v_stop_1598_);
lean_dec(v_stop_1598_);
v_res_1602_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3(v_current_1595_, v_as_1596_, v_i_boxed_1600_, v_stop_boxed_1601_, v_b_1599_);
lean_dec_ref(v_as_1596_);
lean_dec_ref(v_current_1595_);
return v_res_1602_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels(lean_object* v_backend_1603_, lean_object* v_ctx_1604_, lean_object* v_translation_1605_, lean_object* v_modules_1606_){
_start:
{
lean_object* v_modules_1608_; lean_object* v_aggregates_1609_; lean_object* v_blocked_1610_; lean_object* v___x_1611_; size_t v_sz_1612_; size_t v___x_1613_; lean_object* v_current_1614_; lean_object* v___x_1615_; lean_object* v___y_1617_; lean_object* v___y_1618_; lean_object* v___y_1644_; lean_object* v___y_1645_; lean_object* v___y_1648_; lean_object* v___x_1662_; 
v_modules_1608_ = lean_ctor_get(v_translation_1605_, 0);
lean_inc_ref(v_modules_1608_);
v_aggregates_1609_ = lean_ctor_get(v_translation_1605_, 1);
lean_inc_ref(v_aggregates_1609_);
v_blocked_1610_ = lean_ctor_get(v_translation_1605_, 3);
lean_inc_ref(v_blocked_1610_);
lean_dec_ref(v_translation_1605_);
v___x_1611_ = l_Array_append___redArg(v_modules_1608_, v_aggregates_1609_);
lean_dec_ref(v_aggregates_1609_);
v_sz_1612_ = lean_array_size(v___x_1611_);
v___x_1613_ = ((size_t)0ULL);
v_current_1614_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Workspace_writeModels_spec__0(v_sz_1612_, v___x_1613_, v___x_1611_);
lean_inc_ref(v_ctx_1604_);
v___x_1615_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_modelsRecord(v_ctx_1604_);
v___x_1662_ = l_IO_FS_readFile(v___x_1615_);
if (lean_obj_tag(v___x_1662_) == 0)
{
lean_object* v_a_1663_; lean_object* v___x_1664_; 
v_a_1663_ = lean_ctor_get(v___x_1662_, 0);
lean_inc(v_a_1663_);
lean_dec_ref_known(v___x_1662_, 1);
v___x_1664_ = l_Lean_Json_parse(v_a_1663_);
if (lean_obj_tag(v___x_1664_) == 0)
{
lean_dec_ref_known(v___x_1664_, 1);
goto v___jp_1660_;
}
else
{
lean_object* v_a_1665_; lean_object* v___x_1666_; 
v_a_1665_ = lean_ctor_get(v___x_1664_, 0);
lean_inc(v_a_1665_);
lean_dec_ref_known(v___x_1664_, 1);
v___x_1666_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0_spec__0(v_a_1665_);
if (lean_obj_tag(v___x_1666_) == 0)
{
lean_dec_ref_known(v___x_1666_, 1);
goto v___jp_1660_;
}
else
{
lean_object* v_a_1667_; 
v_a_1667_ = lean_ctor_get(v___x_1666_, 0);
lean_inc(v_a_1667_);
lean_dec_ref_known(v___x_1666_, 1);
v___y_1648_ = v_a_1667_;
goto v___jp_1647_;
}
}
}
else
{
lean_dec_ref_known(v___x_1662_, 1);
goto v___jp_1660_;
}
v___jp_1616_:
{
lean_object* v___x_1619_; size_t v_sz_1620_; lean_object* v___x_1621_; 
v___x_1619_ = lean_box(0);
v_sz_1620_ = lean_array_size(v___y_1617_);
lean_inc_ref(v_ctx_1604_);
v___x_1621_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__1(v_backend_1603_, v_ctx_1604_, v___y_1618_, v___y_1617_, v_sz_1620_, v___x_1613_, v___x_1619_);
lean_dec_ref(v___y_1617_);
if (lean_obj_tag(v___x_1621_) == 0)
{
size_t v_sz_1622_; lean_object* v___x_1623_; 
lean_dec_ref_known(v___x_1621_, 1);
v_sz_1622_ = lean_array_size(v_modules_1606_);
v___x_1623_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_writeModels_spec__2(v_ctx_1604_, v_modules_1606_, v_sz_1622_, v___x_1613_, v___x_1619_);
if (lean_obj_tag(v___x_1623_) == 0)
{
lean_object* v___x_1624_; lean_object* v___x_1625_; lean_object* v___x_1626_; 
lean_dec_ref_known(v___x_1623_, 1);
v___x_1624_ = l_Lean_Array_toJson___at___00Lean_instToJsonPrintImportResult_toJson_spec__1(v___y_1618_);
v___x_1625_ = l_Lean_Json_compress(v___x_1624_);
v___x_1626_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1615_, v___x_1625_);
if (lean_obj_tag(v___x_1626_) == 0)
{
lean_object* v___x_1628_; uint8_t v_isShared_1629_; uint8_t v_isSharedCheck_1633_; 
v_isSharedCheck_1633_ = !lean_is_exclusive(v___x_1626_);
if (v_isSharedCheck_1633_ == 0)
{
lean_object* v_unused_1634_; 
v_unused_1634_ = lean_ctor_get(v___x_1626_, 0);
lean_dec(v_unused_1634_);
v___x_1628_ = v___x_1626_;
v_isShared_1629_ = v_isSharedCheck_1633_;
goto v_resetjp_1627_;
}
else
{
lean_dec(v___x_1626_);
v___x_1628_ = lean_box(0);
v_isShared_1629_ = v_isSharedCheck_1633_;
goto v_resetjp_1627_;
}
v_resetjp_1627_:
{
lean_object* v___x_1631_; 
if (v_isShared_1629_ == 0)
{
lean_ctor_set(v___x_1628_, 0, v___x_1619_);
v___x_1631_ = v___x_1628_;
goto v_reusejp_1630_;
}
else
{
lean_object* v_reuseFailAlloc_1632_; 
v_reuseFailAlloc_1632_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1632_, 0, v___x_1619_);
v___x_1631_ = v_reuseFailAlloc_1632_;
goto v_reusejp_1630_;
}
v_reusejp_1630_:
{
return v___x_1631_;
}
}
}
else
{
lean_object* v_a_1635_; lean_object* v___x_1637_; uint8_t v_isShared_1638_; uint8_t v_isSharedCheck_1642_; 
v_a_1635_ = lean_ctor_get(v___x_1626_, 0);
v_isSharedCheck_1642_ = !lean_is_exclusive(v___x_1626_);
if (v_isSharedCheck_1642_ == 0)
{
v___x_1637_ = v___x_1626_;
v_isShared_1638_ = v_isSharedCheck_1642_;
goto v_resetjp_1636_;
}
else
{
lean_inc(v_a_1635_);
lean_dec(v___x_1626_);
v___x_1637_ = lean_box(0);
v_isShared_1638_ = v_isSharedCheck_1642_;
goto v_resetjp_1636_;
}
v_resetjp_1636_:
{
lean_object* v___x_1640_; 
if (v_isShared_1638_ == 0)
{
v___x_1640_ = v___x_1637_;
goto v_reusejp_1639_;
}
else
{
lean_object* v_reuseFailAlloc_1641_; 
v_reuseFailAlloc_1641_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1641_, 0, v_a_1635_);
v___x_1640_ = v_reuseFailAlloc_1641_;
goto v_reusejp_1639_;
}
v_reusejp_1639_:
{
return v___x_1640_;
}
}
}
}
else
{
lean_dec_ref(v___y_1618_);
lean_dec_ref(v___x_1615_);
return v___x_1623_;
}
}
else
{
lean_dec_ref(v___y_1618_);
lean_dec_ref(v___x_1615_);
lean_dec_ref(v_ctx_1604_);
return v___x_1621_;
}
}
v___jp_1643_:
{
lean_object* v___x_1646_; 
v___x_1646_ = l_Array_append___redArg(v_current_1614_, v___y_1645_);
lean_dec_ref(v___y_1645_);
v___y_1617_ = v___y_1644_;
v___y_1618_ = v___x_1646_;
goto v___jp_1616_;
}
v___jp_1647_:
{
lean_object* v___x_1649_; lean_object* v___x_1650_; uint8_t v___x_1651_; 
v___x_1649_ = lean_array_get_size(v_blocked_1610_);
lean_dec_ref(v_blocked_1610_);
v___x_1650_ = lean_unsigned_to_nat(0u);
v___x_1651_ = lean_nat_dec_eq(v___x_1649_, v___x_1650_);
if (v___x_1651_ == 0)
{
lean_object* v___x_1652_; lean_object* v___x_1653_; uint8_t v___x_1654_; 
v___x_1652_ = lean_array_get_size(v___y_1648_);
v___x_1653_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0));
v___x_1654_ = lean_nat_dec_lt(v___x_1650_, v___x_1652_);
if (v___x_1654_ == 0)
{
v___y_1644_ = v___y_1648_;
v___y_1645_ = v___x_1653_;
goto v___jp_1643_;
}
else
{
uint8_t v___x_1655_; 
v___x_1655_ = lean_nat_dec_le(v___x_1652_, v___x_1652_);
if (v___x_1655_ == 0)
{
if (v___x_1654_ == 0)
{
v___y_1644_ = v___y_1648_;
v___y_1645_ = v___x_1653_;
goto v___jp_1643_;
}
else
{
size_t v___x_1656_; lean_object* v___x_1657_; 
v___x_1656_ = lean_usize_of_nat(v___x_1652_);
v___x_1657_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3(v_current_1614_, v___y_1648_, v___x_1613_, v___x_1656_, v___x_1653_);
v___y_1644_ = v___y_1648_;
v___y_1645_ = v___x_1657_;
goto v___jp_1643_;
}
}
else
{
size_t v___x_1658_; lean_object* v___x_1659_; 
v___x_1658_ = lean_usize_of_nat(v___x_1652_);
v___x_1659_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Workspace_writeModels_spec__3(v_current_1614_, v___y_1648_, v___x_1613_, v___x_1658_, v___x_1653_);
v___y_1644_ = v___y_1648_;
v___y_1645_ = v___x_1659_;
goto v___jp_1643_;
}
}
}
else
{
v___y_1617_ = v___y_1648_;
v___y_1618_ = v_current_1614_;
goto v___jp_1616_;
}
}
v___jp_1660_:
{
lean_object* v___x_1661_; 
v___x_1661_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Workspace_packageDirs_spec__0___closed__0));
v___y_1648_ = v___x_1661_;
goto v___jp_1647_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels___boxed(lean_object* v_backend_1668_, lean_object* v_ctx_1669_, lean_object* v_translation_1670_, lean_object* v_modules_1671_, lean_object* v_a_1672_){
_start:
{
lean_object* v_res_1673_; 
v_res_1673_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels(v_backend_1668_, v_ctx_1669_, v_translation_1670_, v_modules_1671_);
lean_dec_ref(v_modules_1671_);
return v_res_1673_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2(size_t v_sz_1676_, size_t v_i_1677_, lean_object* v_bs_1678_){
_start:
{
uint8_t v___x_1679_; 
v___x_1679_ = lean_usize_dec_lt(v_i_1677_, v_sz_1676_);
if (v___x_1679_ == 0)
{
lean_object* v___x_1680_; 
v___x_1680_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1680_, 0, v_bs_1678_);
return v___x_1680_;
}
else
{
lean_object* v_v_1681_; lean_object* v___x_1682_; lean_object* v_bs_x27_1683_; size_t v___x_1684_; size_t v___x_1685_; lean_object* v___x_1686_; 
v_v_1681_ = lean_array_uget(v_bs_1678_, v_i_1677_);
v___x_1682_ = lean_unsigned_to_nat(0u);
v_bs_x27_1683_ = lean_array_uset(v_bs_1678_, v_i_1677_, v___x_1682_);
v___x_1684_ = ((size_t)1ULL);
v___x_1685_ = lean_usize_add(v_i_1677_, v___x_1684_);
v___x_1686_ = lean_array_uset(v_bs_x27_1683_, v_i_1677_, v_v_1681_);
v_i_1677_ = v___x_1685_;
v_bs_1678_ = v___x_1686_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2___boxed(lean_object* v_sz_1688_, lean_object* v_i_1689_, lean_object* v_bs_1690_){
_start:
{
size_t v_sz_boxed_1691_; size_t v_i_boxed_1692_; lean_object* v_res_1693_; 
v_sz_boxed_1691_ = lean_unbox_usize(v_sz_1688_);
lean_dec(v_sz_1688_);
v_i_boxed_1692_ = lean_unbox_usize(v_i_1689_);
lean_dec(v_i_1689_);
v_res_1693_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2(v_sz_boxed_1691_, v_i_boxed_1692_, v_bs_1690_);
return v_res_1693_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1(lean_object* v_x_1696_){
_start:
{
if (lean_obj_tag(v_x_1696_) == 4)
{
lean_object* v_elems_1697_; size_t v_sz_1698_; size_t v___x_1699_; lean_object* v___x_1700_; 
v_elems_1697_ = lean_ctor_get(v_x_1696_, 0);
lean_inc_ref(v_elems_1697_);
lean_dec_ref_known(v_x_1696_, 1);
v_sz_1698_ = lean_array_size(v_elems_1697_);
v___x_1699_ = ((size_t)0ULL);
v___x_1700_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1_spec__2(v_sz_1698_, v___x_1699_, v_elems_1697_);
return v___x_1700_;
}
else
{
lean_object* v___x_1701_; lean_object* v___x_1702_; lean_object* v___x_1703_; lean_object* v___x_1704_; lean_object* v___x_1705_; lean_object* v___x_1706_; lean_object* v___x_1707_; 
v___x_1701_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__0));
v___x_1702_ = lean_unsigned_to_nat(80u);
v___x_1703_ = l_Lean_Json_pretty(v_x_1696_, v___x_1702_);
v___x_1704_ = lean_string_append(v___x_1701_, v___x_1703_);
lean_dec_ref(v___x_1703_);
v___x_1705_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1___closed__1));
v___x_1706_ = lean_string_append(v___x_1704_, v___x_1705_);
v___x_1707_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1707_, 0, v___x_1706_);
return v___x_1707_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1(lean_object* v_j_1708_, lean_object* v_k_1709_){
_start:
{
lean_object* v___x_1710_; lean_object* v___x_1711_; 
v___x_1710_ = l_Lean_Json_getObjValD(v_j_1708_, v_k_1709_);
v___x_1711_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1_spec__1(v___x_1710_);
return v___x_1711_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1___boxed(lean_object* v_j_1712_, lean_object* v_k_1713_){
_start:
{
lean_object* v_res_1714_; 
v_res_1714_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1(v_j_1712_, v_k_1713_);
lean_dec_ref(v_k_1713_);
return v_res_1714_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0(lean_object* v_as_1719_, size_t v_i_1720_, size_t v_stop_1721_){
_start:
{
uint8_t v___x_1722_; 
v___x_1722_ = lean_usize_dec_eq(v_i_1720_, v_stop_1721_);
if (v___x_1722_ == 0)
{
uint8_t v___x_1723_; lean_object* v___y_1725_; lean_object* v___x_1731_; lean_object* v___x_1732_; lean_object* v___x_1733_; 
v___x_1723_ = 1;
v___x_1731_ = lean_array_uget_borrowed(v_as_1719_, v_i_1720_);
v___x_1732_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__2));
lean_inc(v___x_1731_);
v___x_1733_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v___x_1731_, v___x_1732_);
if (lean_obj_tag(v___x_1733_) == 0)
{
lean_object* v___x_1734_; 
lean_dec_ref_known(v___x_1733_, 1);
v___x_1734_ = lean_box(0);
v___y_1725_ = v___x_1734_;
goto v___jp_1724_;
}
else
{
lean_object* v_a_1735_; lean_object* v___x_1737_; uint8_t v_isShared_1738_; uint8_t v_isSharedCheck_1742_; 
v_a_1735_ = lean_ctor_get(v___x_1733_, 0);
v_isSharedCheck_1742_ = !lean_is_exclusive(v___x_1733_);
if (v_isSharedCheck_1742_ == 0)
{
v___x_1737_ = v___x_1733_;
v_isShared_1738_ = v_isSharedCheck_1742_;
goto v_resetjp_1736_;
}
else
{
lean_inc(v_a_1735_);
lean_dec(v___x_1733_);
v___x_1737_ = lean_box(0);
v_isShared_1738_ = v_isSharedCheck_1742_;
goto v_resetjp_1736_;
}
v_resetjp_1736_:
{
lean_object* v___x_1740_; 
if (v_isShared_1738_ == 0)
{
v___x_1740_ = v___x_1737_;
goto v_reusejp_1739_;
}
else
{
lean_object* v_reuseFailAlloc_1741_; 
v_reuseFailAlloc_1741_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1741_, 0, v_a_1735_);
v___x_1740_ = v_reuseFailAlloc_1741_;
goto v_reusejp_1739_;
}
v_reusejp_1739_:
{
v___y_1725_ = v___x_1740_;
goto v___jp_1724_;
}
}
}
v___jp_1724_:
{
lean_object* v___x_1726_; uint8_t v___x_1727_; 
v___x_1726_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___closed__1));
v___x_1727_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_1725_, v___x_1726_);
lean_dec(v___y_1725_);
if (v___x_1727_ == 0)
{
size_t v___x_1728_; size_t v___x_1729_; 
v___x_1728_ = ((size_t)1ULL);
v___x_1729_ = lean_usize_add(v_i_1720_, v___x_1728_);
v_i_1720_ = v___x_1729_;
goto _start;
}
else
{
return v___x_1723_;
}
}
}
else
{
uint8_t v___x_1743_; 
v___x_1743_ = 0;
return v___x_1743_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0___boxed(lean_object* v_as_1744_, lean_object* v_i_1745_, lean_object* v_stop_1746_){
_start:
{
size_t v_i_boxed_1747_; size_t v_stop_boxed_1748_; uint8_t v_res_1749_; lean_object* v_r_1750_; 
v_i_boxed_1747_ = lean_unbox_usize(v_i_1745_);
lean_dec(v_i_1745_);
v_stop_boxed_1748_ = lean_unbox_usize(v_stop_1746_);
lean_dec(v_stop_1746_);
v_res_1749_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0(v_as_1744_, v_i_boxed_1747_, v_stop_boxed_1748_);
lean_dec_ref(v_as_1744_);
v_r_1750_ = lean_box(v_res_1749_);
return v_r_1750_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib(lean_object* v_manifest_1754_){
_start:
{
lean_object* v___x_1756_; 
v___x_1756_ = l_IO_FS_readFile(v_manifest_1754_);
if (lean_obj_tag(v___x_1756_) == 0)
{
lean_object* v_a_1757_; lean_object* v___x_1759_; uint8_t v_isShared_1760_; uint8_t v_isSharedCheck_1788_; 
v_a_1757_ = lean_ctor_get(v___x_1756_, 0);
v_isSharedCheck_1788_ = !lean_is_exclusive(v___x_1756_);
if (v_isSharedCheck_1788_ == 0)
{
v___x_1759_ = v___x_1756_;
v_isShared_1760_ = v_isSharedCheck_1788_;
goto v_resetjp_1758_;
}
else
{
lean_inc(v_a_1757_);
lean_dec(v___x_1756_);
v___x_1759_ = lean_box(0);
v_isShared_1760_ = v_isSharedCheck_1788_;
goto v_resetjp_1758_;
}
v_resetjp_1758_:
{
lean_object* v___y_1762_; lean_object* v___x_1783_; 
v___x_1783_ = l_Lean_Json_parse(v_a_1757_);
if (lean_obj_tag(v___x_1783_) == 0)
{
lean_dec_ref_known(v___x_1783_, 1);
goto v___jp_1781_;
}
else
{
lean_object* v_a_1784_; lean_object* v___x_1785_; lean_object* v___x_1786_; 
v_a_1784_ = lean_ctor_get(v___x_1783_, 0);
lean_inc(v_a_1784_);
lean_dec_ref_known(v___x_1783_, 1);
v___x_1785_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__1));
v___x_1786_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__1(v_a_1784_, v___x_1785_);
if (lean_obj_tag(v___x_1786_) == 0)
{
lean_dec_ref_known(v___x_1786_, 1);
goto v___jp_1781_;
}
else
{
lean_object* v_a_1787_; 
v_a_1787_ = lean_ctor_get(v___x_1786_, 0);
lean_inc(v_a_1787_);
lean_dec_ref_known(v___x_1786_, 1);
v___y_1762_ = v_a_1787_;
goto v___jp_1761_;
}
}
v___jp_1761_:
{
lean_object* v___x_1763_; lean_object* v___x_1764_; uint8_t v___x_1765_; 
v___x_1763_ = lean_unsigned_to_nat(0u);
v___x_1764_ = lean_array_get_size(v___y_1762_);
v___x_1765_ = lean_nat_dec_lt(v___x_1763_, v___x_1764_);
if (v___x_1765_ == 0)
{
lean_object* v___x_1766_; lean_object* v___x_1768_; 
lean_dec_ref(v___y_1762_);
v___x_1766_ = lean_box(v___x_1765_);
if (v_isShared_1760_ == 0)
{
lean_ctor_set(v___x_1759_, 0, v___x_1766_);
v___x_1768_ = v___x_1759_;
goto v_reusejp_1767_;
}
else
{
lean_object* v_reuseFailAlloc_1769_; 
v_reuseFailAlloc_1769_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1769_, 0, v___x_1766_);
v___x_1768_ = v_reuseFailAlloc_1769_;
goto v_reusejp_1767_;
}
v_reusejp_1767_:
{
return v___x_1768_;
}
}
else
{
if (v___x_1765_ == 0)
{
lean_object* v___x_1770_; lean_object* v___x_1772_; 
lean_dec_ref(v___y_1762_);
v___x_1770_ = lean_box(v___x_1765_);
if (v_isShared_1760_ == 0)
{
lean_ctor_set(v___x_1759_, 0, v___x_1770_);
v___x_1772_ = v___x_1759_;
goto v_reusejp_1771_;
}
else
{
lean_object* v_reuseFailAlloc_1773_; 
v_reuseFailAlloc_1773_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1773_, 0, v___x_1770_);
v___x_1772_ = v_reuseFailAlloc_1773_;
goto v_reusejp_1771_;
}
v_reusejp_1771_:
{
return v___x_1772_;
}
}
else
{
size_t v___x_1774_; size_t v___x_1775_; uint8_t v___x_1776_; lean_object* v___x_1777_; lean_object* v___x_1779_; 
v___x_1774_ = ((size_t)0ULL);
v___x_1775_ = lean_usize_of_nat(v___x_1764_);
v___x_1776_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib_spec__0(v___y_1762_, v___x_1774_, v___x_1775_);
lean_dec_ref(v___y_1762_);
v___x_1777_ = lean_box(v___x_1776_);
if (v_isShared_1760_ == 0)
{
lean_ctor_set(v___x_1759_, 0, v___x_1777_);
v___x_1779_ = v___x_1759_;
goto v_reusejp_1778_;
}
else
{
lean_object* v_reuseFailAlloc_1780_; 
v_reuseFailAlloc_1780_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1780_, 0, v___x_1777_);
v___x_1779_ = v_reuseFailAlloc_1780_;
goto v_reusejp_1778_;
}
v_reusejp_1778_:
{
return v___x_1779_;
}
}
}
}
v___jp_1781_:
{
lean_object* v___x_1782_; 
v___x_1782_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___closed__0));
v___y_1762_ = v___x_1782_;
goto v___jp_1761_;
}
}
}
else
{
lean_object* v___x_1790_; uint8_t v_isShared_1791_; uint8_t v_isSharedCheck_1797_; 
v_isSharedCheck_1797_ = !lean_is_exclusive(v___x_1756_);
if (v_isSharedCheck_1797_ == 0)
{
lean_object* v_unused_1798_; 
v_unused_1798_ = lean_ctor_get(v___x_1756_, 0);
lean_dec(v_unused_1798_);
v___x_1790_ = v___x_1756_;
v_isShared_1791_ = v_isSharedCheck_1797_;
goto v_resetjp_1789_;
}
else
{
lean_dec(v___x_1756_);
v___x_1790_ = lean_box(0);
v_isShared_1791_ = v_isSharedCheck_1797_;
goto v_resetjp_1789_;
}
v_resetjp_1789_:
{
uint8_t v___x_1792_; lean_object* v___x_1793_; lean_object* v___x_1795_; 
v___x_1792_ = 0;
v___x_1793_ = lean_box(v___x_1792_);
if (v_isShared_1791_ == 0)
{
lean_ctor_set_tag(v___x_1790_, 0);
lean_ctor_set(v___x_1790_, 0, v___x_1793_);
v___x_1795_ = v___x_1790_;
goto v_reusejp_1794_;
}
else
{
lean_object* v_reuseFailAlloc_1796_; 
v_reuseFailAlloc_1796_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1796_, 0, v___x_1793_);
v___x_1795_ = v_reuseFailAlloc_1796_;
goto v_reusejp_1794_;
}
v_reusejp_1794_:
{
return v___x_1795_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib___boxed(lean_object* v_manifest_1799_, lean_object* v_a_1800_){
_start:
{
lean_object* v_res_1801_; 
v_res_1801_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib(v_manifest_1799_);
lean_dec_ref(v_manifest_1799_);
return v_res_1801_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0(lean_object* v_backend_1812_, lean_object* v_ctx_1813_, lean_object* v_scan_1814_, lean_object* v_args_1815_){
_start:
{
uint8_t v_columnUnit_1817_; lean_object* v___x_1818_; lean_object* v___x_1819_; 
v_columnUnit_1817_ = lean_ctor_get_uint8(v_backend_1812_, sizeof(void*)*17);
v___x_1818_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__3));
v___x_1819_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake(v_ctx_1813_, v_columnUnit_1817_, v_scan_1814_, v_args_1815_, v___x_1818_);
return v___x_1819_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___boxed(lean_object* v_backend_1820_, lean_object* v_ctx_1821_, lean_object* v_scan_1822_, lean_object* v_args_1823_, lean_object* v___y_1824_){
_start:
{
lean_object* v_res_1825_; 
v_res_1825_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0(v_backend_1820_, v_ctx_1821_, v_scan_1822_, v_args_1823_);
lean_dec_ref(v_args_1823_);
lean_dec_ref(v_scan_1822_);
lean_dec_ref(v_backend_1820_);
return v_res_1825_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10(void){
_start:
{
lean_object* v___x_1848_; lean_object* v___x_1849_; lean_object* v___x_1850_; 
v___x_1848_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__9));
v___x_1849_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_checkVersions___closed__6);
v___x_1850_ = lean_string_append(v___x_1849_, v___x_1848_);
return v___x_1850_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11(void){
_start:
{
lean_object* v___x_1851_; lean_object* v___x_1852_; lean_object* v___x_1853_; 
v___x_1851_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0));
v___x_1852_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__10);
v___x_1853_ = lean_string_append(v___x_1852_, v___x_1851_);
return v___x_1853_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13(void){
_start:
{
lean_object* v___x_1855_; lean_object* v___x_1856_; lean_object* v___x_1857_; 
v___x_1855_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__12));
v___x_1856_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__11);
v___x_1857_ = lean_string_append(v___x_1856_, v___x_1855_);
return v___x_1857_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14(void){
_start:
{
lean_object* v___x_1858_; lean_object* v___x_1859_; lean_object* v___x_1860_; 
v___x_1858_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__13);
v___x_1859_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__8));
v___x_1860_ = lean_string_append(v___x_1859_, v___x_1858_);
return v___x_1860_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update(lean_object* v_backend_1861_, lean_object* v_ctx_1862_, lean_object* v_scan_1863_, lean_object* v_manifest_1864_){
_start:
{
lean_object* v___x_1866_; lean_object* v___x_1867_; 
v___x_1866_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__2));
lean_inc_ref(v_ctx_1862_);
v___x_1867_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0(v_backend_1861_, v_ctx_1862_, v_scan_1863_, v___x_1866_);
if (lean_obj_tag(v___x_1867_) == 0)
{
lean_object* v_a_1868_; 
v_a_1868_ = lean_ctor_get(v___x_1867_, 0);
lean_inc(v_a_1868_);
if (lean_obj_tag(v_a_1868_) == 0)
{
lean_dec_ref_known(v_a_1868_, 1);
lean_dec_ref(v_ctx_1862_);
return v___x_1867_;
}
else
{
lean_object* v___x_1869_; lean_object* v___x_1870_; lean_object* v___x_1871_; lean_object* v_a_1872_; lean_object* v___x_1874_; uint8_t v_isShared_1875_; uint8_t v_isSharedCheck_1921_; 
lean_dec_ref_known(v___x_1867_, 1);
lean_dec(v_a_1868_);
v___x_1869_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_noCache___closed__0));
v___x_1870_ = lean_io_getenv(v___x_1869_);
v___x_1871_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_requiresMathlib(v_manifest_1864_);
v_a_1872_ = lean_ctor_get(v___x_1871_, 0);
v_isSharedCheck_1921_ = !lean_is_exclusive(v___x_1871_);
if (v_isSharedCheck_1921_ == 0)
{
v___x_1874_ = v___x_1871_;
v_isShared_1875_ = v_isSharedCheck_1921_;
goto v_resetjp_1873_;
}
else
{
lean_inc(v_a_1872_);
lean_dec(v___x_1871_);
v___x_1874_ = lean_box(0);
v_isShared_1875_ = v_isSharedCheck_1921_;
goto v_resetjp_1873_;
}
v_resetjp_1873_:
{
uint8_t v___y_1882_; lean_object* v___x_1918_; uint8_t v___x_1919_; 
v___x_1918_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0___closed__1));
v___x_1919_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___x_1870_, v___x_1918_);
lean_dec(v___x_1870_);
if (v___x_1919_ == 0)
{
uint8_t v___x_1920_; 
v___x_1920_ = lean_unbox(v_a_1872_);
lean_dec(v_a_1872_);
if (v___x_1920_ == 0)
{
lean_dec_ref(v_ctx_1862_);
goto v___jp_1876_;
}
else
{
v___y_1882_ = v___x_1919_;
goto v___jp_1881_;
}
}
else
{
lean_dec(v_a_1872_);
v___y_1882_ = v___x_1919_;
goto v___jp_1881_;
}
v___jp_1876_:
{
lean_object* v___x_1877_; lean_object* v___x_1879_; 
v___x_1877_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9));
if (v_isShared_1875_ == 0)
{
lean_ctor_set(v___x_1874_, 0, v___x_1877_);
v___x_1879_ = v___x_1874_;
goto v_reusejp_1878_;
}
else
{
lean_object* v_reuseFailAlloc_1880_; 
v_reuseFailAlloc_1880_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1880_, 0, v___x_1877_);
v___x_1879_ = v_reuseFailAlloc_1880_;
goto v_reusejp_1878_;
}
v_reusejp_1878_:
{
return v___x_1879_;
}
}
v___jp_1881_:
{
if (v___y_1882_ == 0)
{
lean_object* v___x_1883_; lean_object* v___x_1884_; 
lean_del_object(v___x_1874_);
v___x_1883_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__3));
v___x_1884_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1883_);
if (lean_obj_tag(v___x_1884_) == 0)
{
lean_object* v___x_1885_; lean_object* v___x_1886_; 
lean_dec_ref_known(v___x_1884_, 1);
v___x_1885_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__7));
v___x_1886_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___lam__0(v_backend_1861_, v_ctx_1862_, v_scan_1863_, v___x_1885_);
if (lean_obj_tag(v___x_1886_) == 0)
{
lean_object* v_a_1887_; lean_object* v___x_1889_; uint8_t v_isShared_1890_; uint8_t v_isSharedCheck_1909_; 
v_a_1887_ = lean_ctor_get(v___x_1886_, 0);
v_isSharedCheck_1909_ = !lean_is_exclusive(v___x_1886_);
if (v_isSharedCheck_1909_ == 0)
{
v___x_1889_ = v___x_1886_;
v_isShared_1890_ = v_isSharedCheck_1909_;
goto v_resetjp_1888_;
}
else
{
lean_inc(v_a_1887_);
lean_dec(v___x_1886_);
v___x_1889_ = lean_box(0);
v_isShared_1890_ = v_isSharedCheck_1909_;
goto v_resetjp_1888_;
}
v_resetjp_1888_:
{
if (lean_obj_tag(v_a_1887_) == 0)
{
lean_object* v_a_1891_; lean_object* v___x_1893_; uint8_t v_isShared_1894_; uint8_t v_isSharedCheck_1904_; 
v_a_1891_ = lean_ctor_get(v_a_1887_, 0);
v_isSharedCheck_1904_ = !lean_is_exclusive(v_a_1887_);
if (v_isSharedCheck_1904_ == 0)
{
v___x_1893_ = v_a_1887_;
v_isShared_1894_ = v_isSharedCheck_1904_;
goto v_resetjp_1892_;
}
else
{
lean_inc(v_a_1891_);
lean_dec(v_a_1887_);
v___x_1893_ = lean_box(0);
v_isShared_1894_ = v_isSharedCheck_1904_;
goto v_resetjp_1892_;
}
v_resetjp_1892_:
{
lean_object* v_output_1895_; lean_object* v___x_1896_; lean_object* v___x_1897_; lean_object* v___x_1899_; 
v_output_1895_ = lean_ctor_get(v_a_1891_, 1);
lean_inc_ref(v_output_1895_);
lean_dec(v_a_1891_);
v___x_1896_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___closed__14);
v___x_1897_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_1896_, v_output_1895_);
if (v_isShared_1894_ == 0)
{
lean_ctor_set(v___x_1893_, 0, v___x_1897_);
v___x_1899_ = v___x_1893_;
goto v_reusejp_1898_;
}
else
{
lean_object* v_reuseFailAlloc_1903_; 
v_reuseFailAlloc_1903_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1903_, 0, v___x_1897_);
v___x_1899_ = v_reuseFailAlloc_1903_;
goto v_reusejp_1898_;
}
v_reusejp_1898_:
{
lean_object* v___x_1901_; 
if (v_isShared_1890_ == 0)
{
lean_ctor_set(v___x_1889_, 0, v___x_1899_);
v___x_1901_ = v___x_1889_;
goto v_reusejp_1900_;
}
else
{
lean_object* v_reuseFailAlloc_1902_; 
v_reuseFailAlloc_1902_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1902_, 0, v___x_1899_);
v___x_1901_ = v_reuseFailAlloc_1902_;
goto v_reusejp_1900_;
}
v_reusejp_1900_:
{
return v___x_1901_;
}
}
}
}
else
{
lean_object* v___x_1905_; lean_object* v___x_1907_; 
lean_dec(v_a_1887_);
v___x_1905_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__9));
if (v_isShared_1890_ == 0)
{
lean_ctor_set(v___x_1889_, 0, v___x_1905_);
v___x_1907_ = v___x_1889_;
goto v_reusejp_1906_;
}
else
{
lean_object* v_reuseFailAlloc_1908_; 
v_reuseFailAlloc_1908_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1908_, 0, v___x_1905_);
v___x_1907_ = v_reuseFailAlloc_1908_;
goto v_reusejp_1906_;
}
v_reusejp_1906_:
{
return v___x_1907_;
}
}
}
}
else
{
return v___x_1886_;
}
}
else
{
lean_object* v_a_1910_; lean_object* v___x_1912_; uint8_t v_isShared_1913_; uint8_t v_isSharedCheck_1917_; 
lean_dec_ref(v_ctx_1862_);
v_a_1910_ = lean_ctor_get(v___x_1884_, 0);
v_isSharedCheck_1917_ = !lean_is_exclusive(v___x_1884_);
if (v_isSharedCheck_1917_ == 0)
{
v___x_1912_ = v___x_1884_;
v_isShared_1913_ = v_isSharedCheck_1917_;
goto v_resetjp_1911_;
}
else
{
lean_inc(v_a_1910_);
lean_dec(v___x_1884_);
v___x_1912_ = lean_box(0);
v_isShared_1913_ = v_isSharedCheck_1917_;
goto v_resetjp_1911_;
}
v_resetjp_1911_:
{
lean_object* v___x_1915_; 
if (v_isShared_1913_ == 0)
{
v___x_1915_ = v___x_1912_;
goto v_reusejp_1914_;
}
else
{
lean_object* v_reuseFailAlloc_1916_; 
v_reuseFailAlloc_1916_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1916_, 0, v_a_1910_);
v___x_1915_ = v_reuseFailAlloc_1916_;
goto v_reusejp_1914_;
}
v_reusejp_1914_:
{
return v___x_1915_;
}
}
}
}
else
{
lean_dec_ref(v_ctx_1862_);
goto v___jp_1876_;
}
}
}
}
}
else
{
lean_dec_ref(v_ctx_1862_);
return v___x_1867_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update___boxed(lean_object* v_backend_1922_, lean_object* v_ctx_1923_, lean_object* v_scan_1924_, lean_object* v_manifest_1925_, lean_object* v_a_1926_){
_start:
{
lean_object* v_res_1927_; 
v_res_1927_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update(v_backend_1922_, v_ctx_1923_, v_scan_1924_, v_manifest_1925_);
lean_dec_ref(v_manifest_1925_);
lean_dec_ref(v_scan_1924_);
lean_dec_ref(v_backend_1922_);
return v_res_1927_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0(void){
_start:
{
lean_object* v___x_1928_; lean_object* v___x_1929_; 
v___x_1928_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0));
v___x_1929_ = lean_string_utf8_byte_size(v___x_1928_);
return v___x_1929_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0(lean_object* v_a_1930_, lean_object* v_a_1931_){
_start:
{
if (lean_obj_tag(v_a_1930_) == 0)
{
lean_object* v___x_1932_; 
v___x_1932_ = l_List_reverse___redArg(v_a_1931_);
return v___x_1932_;
}
else
{
lean_object* v_head_1933_; lean_object* v_tail_1934_; lean_object* v___x_1936_; uint8_t v_isShared_1937_; uint8_t v_isSharedCheck_1950_; 
v_head_1933_ = lean_ctor_get(v_a_1930_, 0);
v_tail_1934_ = lean_ctor_get(v_a_1930_, 1);
v_isSharedCheck_1950_ = !lean_is_exclusive(v_a_1930_);
if (v_isSharedCheck_1950_ == 0)
{
v___x_1936_ = v_a_1930_;
v_isShared_1937_ = v_isSharedCheck_1950_;
goto v_resetjp_1935_;
}
else
{
lean_inc(v_tail_1934_);
lean_inc(v_head_1933_);
lean_dec(v_a_1930_);
v___x_1936_ = lean_box(0);
v_isShared_1937_ = v_isSharedCheck_1950_;
goto v_resetjp_1935_;
}
v_resetjp_1935_:
{
lean_object* v___x_1938_; lean_object* v___x_1939_; lean_object* v___x_1940_; uint8_t v___x_1941_; 
v___x_1938_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine___closed__0));
v___x_1939_ = lean_string_utf8_byte_size(v_head_1933_);
v___x_1940_ = lean_obj_once(&lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0, &lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0_once, _init_lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0___closed__0);
v___x_1941_ = lean_nat_dec_le(v___x_1940_, v___x_1939_);
if (v___x_1941_ == 0)
{
lean_del_object(v___x_1936_);
lean_dec(v_head_1933_);
v_a_1930_ = v_tail_1934_;
goto _start;
}
else
{
lean_object* v___x_1943_; uint8_t v___x_1944_; 
v___x_1943_ = lean_unsigned_to_nat(0u);
v___x_1944_ = lean_string_memcmp(v_head_1933_, v___x_1938_, v___x_1943_, v___x_1943_, v___x_1940_);
if (v___x_1944_ == 0)
{
lean_del_object(v___x_1936_);
lean_dec(v_head_1933_);
v_a_1930_ = v_tail_1934_;
goto _start;
}
else
{
lean_object* v___x_1947_; 
if (v_isShared_1937_ == 0)
{
lean_ctor_set(v___x_1936_, 1, v_a_1931_);
v___x_1947_ = v___x_1936_;
goto v_reusejp_1946_;
}
else
{
lean_object* v_reuseFailAlloc_1949_; 
v_reuseFailAlloc_1949_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1949_, 0, v_head_1933_);
lean_ctor_set(v_reuseFailAlloc_1949_, 1, v_a_1931_);
v___x_1947_ = v_reuseFailAlloc_1949_;
goto v_reusejp_1946_;
}
v_reusejp_1946_:
{
v_a_1930_ = v_tail_1934_;
v_a_1931_ = v___x_1947_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Workspace_build_spec__1(lean_object* v_a_1951_, lean_object* v_a_1952_){
_start:
{
if (lean_obj_tag(v_a_1951_) == 0)
{
lean_object* v___x_1953_; 
v___x_1953_ = l_List_reverse___redArg(v_a_1952_);
return v___x_1953_;
}
else
{
lean_object* v_head_1954_; lean_object* v_tail_1955_; lean_object* v___x_1957_; uint8_t v_isShared_1958_; uint8_t v_isSharedCheck_1965_; 
v_head_1954_ = lean_ctor_get(v_a_1951_, 0);
v_tail_1955_ = lean_ctor_get(v_a_1951_, 1);
v_isSharedCheck_1965_ = !lean_is_exclusive(v_a_1951_);
if (v_isSharedCheck_1965_ == 0)
{
v___x_1957_ = v_a_1951_;
v_isShared_1958_ = v_isSharedCheck_1965_;
goto v_resetjp_1956_;
}
else
{
lean_inc(v_tail_1955_);
lean_inc(v_head_1954_);
lean_dec(v_a_1951_);
v___x_1957_ = lean_box(0);
v_isShared_1958_ = v_isSharedCheck_1965_;
goto v_resetjp_1956_;
}
v_resetjp_1956_:
{
lean_object* v___x_1959_; lean_object* v___x_1960_; lean_object* v___x_1962_; 
v___x_1959_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0));
v___x_1960_ = lean_string_append(v_head_1954_, v___x_1959_);
if (v_isShared_1958_ == 0)
{
lean_ctor_set(v___x_1957_, 1, v_a_1952_);
lean_ctor_set(v___x_1957_, 0, v___x_1960_);
v___x_1962_ = v___x_1957_;
goto v_reusejp_1961_;
}
else
{
lean_object* v_reuseFailAlloc_1964_; 
v_reuseFailAlloc_1964_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1964_, 0, v___x_1960_);
lean_ctor_set(v_reuseFailAlloc_1964_, 1, v_a_1952_);
v___x_1962_ = v_reuseFailAlloc_1964_;
goto v_reusejp_1961_;
}
v_reusejp_1961_:
{
v_a_1951_ = v_tail_1955_;
v_a_1952_ = v___x_1962_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build(lean_object* v_backend_1972_, lean_object* v_ctx_1973_, lean_object* v_scan_1974_){
_start:
{
lean_object* v_root_1981_; lean_object* v_workspace_1982_; lean_object* v_require_1983_; lean_object* v___x_1984_; lean_object* v___x_1985_; lean_object* v_requirements_1986_; lean_object* v___x_1987_; lean_object* v_installed_1988_; lean_object* v___x_1989_; lean_object* v_manifest_1990_; lean_object* v___y_2004_; lean_object* v___y_2015_; uint8_t v___y_2016_; lean_object* v___y_2017_; lean_object* v___y_2031_; uint8_t v___y_2032_; lean_object* v___y_2044_; lean_object* v___x_2049_; 
v_root_1981_ = lean_ctor_get(v_ctx_1973_, 1);
v_workspace_1982_ = lean_ctor_get(v_ctx_1973_, 4);
v_require_1983_ = lean_ctor_get(v_scan_1974_, 1);
lean_inc_ref(v_ctx_1973_);
v___x_1984_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_packagesLine(v_ctx_1973_);
lean_inc_ref(v_root_1981_);
v___x_1985_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements(v_root_1981_, v_require_1983_);
lean_inc_ref(v___x_1984_);
v_requirements_1986_ = lean_string_append(v___x_1984_, v___x_1985_);
lean_dec_ref(v___x_1985_);
v___x_1987_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__1));
lean_inc_ref_n(v_workspace_1982_, 2);
v_installed_1988_ = l_System_FilePath_join(v_workspace_1982_, v___x_1987_);
v___x_1989_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__2));
v_manifest_1990_ = l_System_FilePath_join(v_workspace_1982_, v___x_1989_);
v___x_2049_ = l_IO_FS_readFile(v_installed_1988_);
if (lean_obj_tag(v___x_2049_) == 0)
{
lean_object* v_a_2050_; lean_object* v___x_2052_; uint8_t v_isShared_2053_; uint8_t v_isSharedCheck_2057_; 
v_a_2050_ = lean_ctor_get(v___x_2049_, 0);
v_isSharedCheck_2057_ = !lean_is_exclusive(v___x_2049_);
if (v_isSharedCheck_2057_ == 0)
{
v___x_2052_ = v___x_2049_;
v_isShared_2053_ = v_isSharedCheck_2057_;
goto v_resetjp_2051_;
}
else
{
lean_inc(v_a_2050_);
lean_dec(v___x_2049_);
v___x_2052_ = lean_box(0);
v_isShared_2053_ = v_isSharedCheck_2057_;
goto v_resetjp_2051_;
}
v_resetjp_2051_:
{
lean_object* v___x_2055_; 
if (v_isShared_2053_ == 0)
{
lean_ctor_set_tag(v___x_2052_, 1);
v___x_2055_ = v___x_2052_;
goto v_reusejp_2054_;
}
else
{
lean_object* v_reuseFailAlloc_2056_; 
v_reuseFailAlloc_2056_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2056_, 0, v_a_2050_);
v___x_2055_ = v_reuseFailAlloc_2056_;
goto v_reusejp_2054_;
}
v_reusejp_2054_:
{
v___y_2044_ = v___x_2055_;
goto v___jp_2043_;
}
}
}
else
{
lean_object* v___x_2058_; 
lean_dec_ref_known(v___x_2049_, 1);
v___x_2058_ = lean_box(0);
v___y_2044_ = v___x_2058_;
goto v___jp_2043_;
}
v___jp_1976_:
{
uint8_t v_columnUnit_1977_; lean_object* v___x_1978_; lean_object* v___x_1979_; lean_object* v___x_1980_; 
v_columnUnit_1977_ = lean_ctor_get_uint8(v_backend_1972_, sizeof(void*)*17);
v___x_1978_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___closed__0));
v___x_1979_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_versionOf___closed__5));
v___x_1980_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_runLake(v_ctx_1973_, v_columnUnit_1977_, v_scan_1974_, v___x_1978_, v___x_1979_);
return v___x_1980_;
}
v___jp_1991_:
{
lean_object* v___x_1992_; 
lean_inc_ref(v_ctx_1973_);
v___x_1992_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Workspace_0__Leanfran_Embed_Workspace_update(v_backend_1972_, v_ctx_1973_, v_scan_1974_, v_manifest_1990_);
lean_dec_ref(v_manifest_1990_);
if (lean_obj_tag(v___x_1992_) == 0)
{
lean_object* v_a_1993_; 
v_a_1993_ = lean_ctor_get(v___x_1992_, 0);
lean_inc(v_a_1993_);
if (lean_obj_tag(v_a_1993_) == 0)
{
lean_dec_ref_known(v_a_1993_, 1);
lean_dec_ref(v_installed_1988_);
lean_dec_ref(v_requirements_1986_);
lean_dec_ref(v_ctx_1973_);
return v___x_1992_;
}
else
{
lean_object* v___x_1994_; 
lean_dec_ref_known(v___x_1992_, 1);
lean_dec(v_a_1993_);
v___x_1994_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v_installed_1988_, v_requirements_1986_);
if (lean_obj_tag(v___x_1994_) == 0)
{
lean_dec_ref_known(v___x_1994_, 1);
goto v___jp_1976_;
}
else
{
lean_object* v_a_1995_; lean_object* v___x_1997_; uint8_t v_isShared_1998_; uint8_t v_isSharedCheck_2002_; 
lean_dec_ref(v_ctx_1973_);
v_a_1995_ = lean_ctor_get(v___x_1994_, 0);
v_isSharedCheck_2002_ = !lean_is_exclusive(v___x_1994_);
if (v_isSharedCheck_2002_ == 0)
{
v___x_1997_ = v___x_1994_;
v_isShared_1998_ = v_isSharedCheck_2002_;
goto v_resetjp_1996_;
}
else
{
lean_inc(v_a_1995_);
lean_dec(v___x_1994_);
v___x_1997_ = lean_box(0);
v_isShared_1998_ = v_isSharedCheck_2002_;
goto v_resetjp_1996_;
}
v_resetjp_1996_:
{
lean_object* v___x_2000_; 
if (v_isShared_1998_ == 0)
{
v___x_2000_ = v___x_1997_;
goto v_reusejp_1999_;
}
else
{
lean_object* v_reuseFailAlloc_2001_; 
v_reuseFailAlloc_2001_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2001_, 0, v_a_1995_);
v___x_2000_ = v_reuseFailAlloc_2001_;
goto v_reusejp_1999_;
}
v_reusejp_1999_:
{
return v___x_2000_;
}
}
}
}
}
else
{
lean_dec_ref(v_installed_1988_);
lean_dec_ref(v_requirements_1986_);
lean_dec_ref(v_ctx_1973_);
return v___x_1992_;
}
}
v___jp_2003_:
{
if (lean_obj_tag(v___y_2004_) == 0)
{
goto v___jp_1991_;
}
else
{
lean_object* v___x_2005_; 
lean_dec_ref_known(v___y_2004_, 1);
v___x_2005_ = lean_io_remove_file(v_installed_1988_);
if (lean_obj_tag(v___x_2005_) == 0)
{
lean_dec_ref_known(v___x_2005_, 1);
goto v___jp_1991_;
}
else
{
lean_object* v_a_2006_; lean_object* v___x_2008_; uint8_t v_isShared_2009_; uint8_t v_isSharedCheck_2013_; 
lean_dec_ref(v_manifest_1990_);
lean_dec_ref(v_installed_1988_);
lean_dec_ref(v_requirements_1986_);
lean_dec_ref(v_ctx_1973_);
v_a_2006_ = lean_ctor_get(v___x_2005_, 0);
v_isSharedCheck_2013_ = !lean_is_exclusive(v___x_2005_);
if (v_isSharedCheck_2013_ == 0)
{
v___x_2008_ = v___x_2005_;
v_isShared_2009_ = v_isSharedCheck_2013_;
goto v_resetjp_2007_;
}
else
{
lean_inc(v_a_2006_);
lean_dec(v___x_2005_);
v___x_2008_ = lean_box(0);
v_isShared_2009_ = v_isSharedCheck_2013_;
goto v_resetjp_2007_;
}
v_resetjp_2007_:
{
lean_object* v___x_2011_; 
if (v_isShared_2009_ == 0)
{
v___x_2011_ = v___x_2008_;
goto v_reusejp_2010_;
}
else
{
lean_object* v_reuseFailAlloc_2012_; 
v_reuseFailAlloc_2012_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2012_, 0, v_a_2006_);
v___x_2011_ = v_reuseFailAlloc_2012_;
goto v_reusejp_2010_;
}
v_reusejp_2010_:
{
return v___x_2011_;
}
}
}
}
}
v___jp_2014_:
{
uint8_t v___x_2018_; lean_object* v___x_2019_; uint8_t v___x_2020_; 
v___x_2018_ = l_System_FilePath_pathExists(v_manifest_1990_);
v___x_2019_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2019_, 0, v___x_1984_);
v___x_2020_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_2017_, v___x_2019_);
lean_dec_ref_known(v___x_2019_, 1);
lean_dec(v___y_2017_);
if (v___x_2020_ == 0)
{
if (v___y_2016_ == 0)
{
v___y_2004_ = v___y_2015_;
goto v___jp_2003_;
}
else
{
if (v___x_2018_ == 0)
{
v___y_2004_ = v___y_2015_;
goto v___jp_2003_;
}
else
{
lean_object* v___x_2021_; 
v___x_2021_ = lean_io_remove_file(v_manifest_1990_);
if (lean_obj_tag(v___x_2021_) == 0)
{
lean_dec_ref_known(v___x_2021_, 1);
v___y_2004_ = v___y_2015_;
goto v___jp_2003_;
}
else
{
lean_object* v_a_2022_; lean_object* v___x_2024_; uint8_t v_isShared_2025_; uint8_t v_isSharedCheck_2029_; 
lean_dec(v___y_2015_);
lean_dec_ref(v_manifest_1990_);
lean_dec_ref(v_installed_1988_);
lean_dec_ref(v_requirements_1986_);
lean_dec_ref(v_ctx_1973_);
v_a_2022_ = lean_ctor_get(v___x_2021_, 0);
v_isSharedCheck_2029_ = !lean_is_exclusive(v___x_2021_);
if (v_isSharedCheck_2029_ == 0)
{
v___x_2024_ = v___x_2021_;
v_isShared_2025_ = v_isSharedCheck_2029_;
goto v_resetjp_2023_;
}
else
{
lean_inc(v_a_2022_);
lean_dec(v___x_2021_);
v___x_2024_ = lean_box(0);
v_isShared_2025_ = v_isSharedCheck_2029_;
goto v_resetjp_2023_;
}
v_resetjp_2023_:
{
lean_object* v___x_2027_; 
if (v_isShared_2025_ == 0)
{
v___x_2027_ = v___x_2024_;
goto v_reusejp_2026_;
}
else
{
lean_object* v_reuseFailAlloc_2028_; 
v_reuseFailAlloc_2028_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2028_, 0, v_a_2022_);
v___x_2027_ = v_reuseFailAlloc_2028_;
goto v_reusejp_2026_;
}
v_reusejp_2026_:
{
return v___x_2027_;
}
}
}
}
}
}
else
{
v___y_2004_ = v___y_2015_;
goto v___jp_2003_;
}
}
v___jp_2030_:
{
if (lean_obj_tag(v___y_2031_) == 0)
{
v___y_2015_ = v___y_2031_;
v___y_2016_ = v___y_2032_;
v___y_2017_ = v___y_2031_;
goto v___jp_2014_;
}
else
{
lean_object* v_val_2033_; lean_object* v___x_2034_; lean_object* v___x_2035_; lean_object* v___x_2036_; lean_object* v___x_2037_; lean_object* v___x_2038_; lean_object* v___x_2039_; lean_object* v___x_2040_; lean_object* v___x_2041_; lean_object* v___x_2042_; 
v_val_2033_ = lean_ctor_get(v___y_2031_, 0);
v___x_2034_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Workspace_requirements_spec__0___closed__0));
v___x_2035_ = lean_unsigned_to_nat(0u);
v___x_2036_ = lean_box(0);
v___x_2037_ = l_String_splitOnAux(v_val_2033_, v___x_2034_, v___x_2035_, v___x_2035_, v___x_2035_, v___x_2036_);
v___x_2038_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_Embed_Workspace_build_spec__0(v___x_2037_, v___x_2036_);
v___x_2039_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Workspace_build_spec__1(v___x_2038_, v___x_2036_);
v___x_2040_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_requirements___closed__0));
v___x_2041_ = l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(v___x_2040_, v___x_2039_);
lean_dec(v___x_2039_);
v___x_2042_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2042_, 0, v___x_2041_);
v___y_2015_ = v___y_2031_;
v___y_2016_ = v___y_2032_;
v___y_2017_ = v___x_2042_;
goto v___jp_2014_;
}
}
v___jp_2043_:
{
uint8_t v___x_2045_; 
v___x_2045_ = l_System_FilePath_pathExists(v_manifest_1990_);
if (v___x_2045_ == 0)
{
uint8_t v___x_2046_; 
v___x_2046_ = 1;
v___y_2031_ = v___y_2044_;
v___y_2032_ = v___x_2046_;
goto v___jp_2030_;
}
else
{
lean_object* v___x_2047_; uint8_t v___x_2048_; 
lean_inc_ref(v_requirements_1986_);
v___x_2047_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2047_, 0, v_requirements_1986_);
v___x_2048_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_2044_, v___x_2047_);
lean_dec_ref_known(v___x_2047_, 1);
if (v___x_2048_ == 0)
{
v___y_2031_ = v___y_2044_;
v___y_2032_ = v___x_2045_;
goto v___jp_2030_;
}
else
{
lean_dec(v___y_2044_);
lean_dec_ref(v_manifest_1990_);
lean_dec_ref(v_installed_1988_);
lean_dec_ref(v_requirements_1986_);
lean_dec_ref(v___x_1984_);
goto v___jp_1976_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build___boxed(lean_object* v_backend_2059_, lean_object* v_ctx_2060_, lean_object* v_scan_2061_, lean_object* v_a_2062_){
_start:
{
lean_object* v_res_2063_; 
v_res_2063_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_build(v_backend_2059_, v_ctx_2060_, v_scan_2061_);
lean_dec_ref(v_scan_2061_);
lean_dec_ref(v_backend_2059_);
return v_res_2063_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Diagnostics(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Support(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Workspace(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Diagnostics(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Support(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
