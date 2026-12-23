// Lean compiler output
// Module: Leanfran.Embed.Support
// Imports: public import Init public meta import Init public import Lean.Elab.ParseImportsFast public import Leanfran.Embed.Types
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
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_Pos_nextn(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lean_io_remove_file(lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* l_System_FilePath_fileName(lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_pos_x21(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_foldl___at___00Lean_moduleNameOfFileName_spec__0(lean_object*, lean_object*);
lean_object* l_System_FilePath_walkDir(lean_object*, lean_object*);
uint8_t l_System_FilePath_isDir(lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* l_Lean_parseImports_x27(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t l_Array_contains___at___00Lean_findField_x3f_spec__0(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_System_FilePath_extension(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_io_symlink_metadata(lean_object*);
uint8_t l_IO_FS_instBEqFileType_beq(uint8_t, uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_String_Slice_Pos_revSkipWhile___at___00__private_Lean_Parser_Term_Doc_0__Lean_Parser_Term_Doc_getRecommendedSpellingString_bullet_spec__2(lean_object*, lean_object*);
lean_object* lean_array_mk(lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
extern lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256Tool;
extern lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256Args;
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_IO_Process_run(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_instBEqLockObligation_beq_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_System_FilePath_addExtension(lean_object*, lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* l_IO_FS_removeDirAll(lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
extern lean_object* l_Lean_versionString;
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_IO_FS_writeFile(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(lean_object*, lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_io_rename(lean_object*, lean_object*);
lean_object* lean_io_prim_handle_mk(lean_object*, uint8_t);
lean_object* lean_io_prim_handle_lock(lean_object*, uint8_t);
lean_object* lean_io_prim_handle_unlock(lean_object*);
lean_object* l_System_FilePath_parent(lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_getRoot(lean_object*);
uint8_t l_List_elem___at___00__private_Lean_Class_0__Lean_initFn_00___x40_Lean_Class_1274053790____hygCtx___hyg_2__spec__1(lean_object*, lean_object*);
lean_object* lean_io_current_dir();
lean_object* lean_io_getenv(lean_object*);
lean_object* l_IO_FS_readBinFile(lean_object*);
lean_object* l_IO_FS_writeBinFile(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_filesHash_spec__0(size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256(lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "SHA256SUMS"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "support"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "LEANFRAN_NO_CACHE"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "1"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "LEANFRAN_CACHE_DIR"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "XDG_CACHE_HOME"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "HOME"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = ".cache"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "leanfran"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f();
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lean"};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Init"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(152, 102, 12, 179, 200, 220, 30, 26)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Std"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__2_value),LEAN_SCALAR_PTR_LITERAL(48, 144, 193, 124, 159, 137, 91, 218)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__4_value),LEAN_SCALAR_PTR_LITERAL(70, 193, 83, 126, 233, 67, 208, 165)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lake"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__6_value),LEAN_SCALAR_PTR_LITERAL(111, 69, 182, 10, 108, 181, 149, 180)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__7_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__9_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__9_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__10_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__11_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lake"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_fileOf(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = ".trace"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "+"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "tmp"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "lean-toolchain"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "leanprover/lean4:v"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "lakefile.toml"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--no-ansi"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "build"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "LAKE_ARTIFACT_CACHE"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "false"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__10_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__11_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__11_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__12_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__12_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__14_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lock"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "env"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--version"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom_spec__0(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran-support"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "-"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 41, .m_capacity = 41, .m_length = 40, .m_data = "lake could not build the support library"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 18}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 52, .m_capacity = 52, .m_length = 51, .m_data = "the cache of the support library is not available: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(lean_object* v_name_3_){
_start:
{
lean_object* v___x_5_; 
v___x_5_ = lean_io_getenv(v_name_3_);
if (lean_obj_tag(v___x_5_) == 0)
{
lean_object* v___x_6_; 
v___x_6_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_6_, 0, v___x_5_);
return v___x_6_;
}
else
{
lean_object* v_val_7_; lean_object* v___x_8_; lean_object* v___x_9_; uint8_t v___x_10_; 
v_val_7_ = lean_ctor_get(v___x_5_, 0);
lean_inc(v_val_7_);
v___x_8_ = lean_string_utf8_byte_size(v_val_7_);
lean_dec(v_val_7_);
v___x_9_ = lean_unsigned_to_nat(0u);
v___x_10_ = lean_nat_dec_eq(v___x_8_, v___x_9_);
if (v___x_10_ == 0)
{
lean_object* v___x_11_; 
v___x_11_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_11_, 0, v___x_5_);
return v___x_11_;
}
else
{
lean_object* v___x_13_; uint8_t v_isShared_14_; uint8_t v_isSharedCheck_19_; 
v_isSharedCheck_19_ = !lean_is_exclusive(v___x_5_);
if (v_isSharedCheck_19_ == 0)
{
lean_object* v_unused_20_; 
v_unused_20_ = lean_ctor_get(v___x_5_, 0);
lean_dec(v_unused_20_);
v___x_13_ = v___x_5_;
v_isShared_14_ = v_isSharedCheck_19_;
goto v_resetjp_12_;
}
else
{
lean_dec(v___x_5_);
v___x_13_ = lean_box(0);
v_isShared_14_ = v_isSharedCheck_19_;
goto v_resetjp_12_;
}
v_resetjp_12_:
{
lean_object* v___x_15_; lean_object* v___x_17_; 
v___x_15_ = lean_box(0);
if (v_isShared_14_ == 0)
{
lean_ctor_set_tag(v___x_13_, 0);
lean_ctor_set(v___x_13_, 0, v___x_15_);
v___x_17_ = v___x_13_;
goto v_reusejp_16_;
}
else
{
lean_object* v_reuseFailAlloc_18_; 
v_reuseFailAlloc_18_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_18_, 0, v___x_15_);
v___x_17_ = v_reuseFailAlloc_18_;
goto v_reusejp_16_;
}
v_reusejp_16_:
{
return v___x_17_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty___boxed(lean_object* v_name_21_, lean_object* v_a_22_){
_start:
{
lean_object* v_res_23_; 
v_res_23_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(v_name_21_);
lean_dec_ref(v_name_21_);
return v_res_23_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f(){
_start:
{
lean_object* v_val_36_; lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; uint8_t v___x_61_; 
v___x_58_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__1));
v___x_59_ = lean_io_getenv(v___x_58_);
v___x_60_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__3));
v___x_61_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(v___x_59_, v___x_60_);
lean_dec(v___x_59_);
if (v___x_61_ == 0)
{
lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v_a_64_; 
v___x_62_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__4));
v___x_63_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(v___x_62_);
v_a_64_ = lean_ctor_get(v___x_63_, 0);
lean_inc(v_a_64_);
lean_dec_ref(v___x_63_);
if (lean_obj_tag(v_a_64_) == 0)
{
lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v_a_67_; 
v___x_65_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__5));
v___x_66_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(v___x_65_);
v_a_67_ = lean_ctor_get(v___x_66_, 0);
lean_inc(v_a_67_);
lean_dec_ref(v___x_66_);
if (lean_obj_tag(v_a_67_) == 0)
{
lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v_a_70_; lean_object* v___x_72_; uint8_t v_isShared_73_; uint8_t v_isSharedCheck_83_; 
v___x_68_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__6));
v___x_69_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_nonempty(v___x_68_);
v_a_70_ = lean_ctor_get(v___x_69_, 0);
v_isSharedCheck_83_ = !lean_is_exclusive(v___x_69_);
if (v_isSharedCheck_83_ == 0)
{
v___x_72_ = v___x_69_;
v_isShared_73_ = v_isSharedCheck_83_;
goto v_resetjp_71_;
}
else
{
lean_inc(v_a_70_);
lean_dec(v___x_69_);
v___x_72_ = lean_box(0);
v_isShared_73_ = v_isSharedCheck_83_;
goto v_resetjp_71_;
}
v_resetjp_71_:
{
if (lean_obj_tag(v_a_70_) == 0)
{
lean_object* v___x_74_; lean_object* v___x_76_; 
v___x_74_ = lean_box(0);
if (v_isShared_73_ == 0)
{
lean_ctor_set(v___x_72_, 0, v___x_74_);
v___x_76_ = v___x_72_;
goto v_reusejp_75_;
}
else
{
lean_object* v_reuseFailAlloc_77_; 
v_reuseFailAlloc_77_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_77_, 0, v___x_74_);
v___x_76_ = v_reuseFailAlloc_77_;
goto v_reusejp_75_;
}
v_reusejp_75_:
{
return v___x_76_;
}
}
else
{
lean_object* v_val_78_; lean_object* v___x_79_; lean_object* v___x_80_; lean_object* v___x_81_; lean_object* v___x_82_; 
lean_del_object(v___x_72_);
v_val_78_ = lean_ctor_get(v_a_70_, 0);
lean_inc(v_val_78_);
lean_dec_ref_known(v_a_70_, 1);
v___x_79_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__7));
v___x_80_ = l_System_FilePath_join(v_val_78_, v___x_79_);
v___x_81_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__8));
v___x_82_ = l_System_FilePath_join(v___x_80_, v___x_81_);
v_val_36_ = v___x_82_;
goto v___jp_35_;
}
}
}
else
{
lean_object* v_val_84_; lean_object* v___x_85_; lean_object* v___x_86_; 
v_val_84_ = lean_ctor_get(v_a_67_, 0);
lean_inc(v_val_84_);
lean_dec_ref_known(v_a_67_, 1);
v___x_85_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__8));
v___x_86_ = l_System_FilePath_join(v_val_84_, v___x_85_);
v_val_36_ = v___x_86_;
goto v___jp_35_;
}
}
else
{
lean_object* v_val_87_; 
v_val_87_ = lean_ctor_get(v_a_64_, 0);
lean_inc(v_val_87_);
lean_dec_ref_known(v_a_64_, 1);
v_val_36_ = v_val_87_;
goto v___jp_35_;
}
}
else
{
lean_object* v___x_88_; lean_object* v___x_89_; 
v___x_88_ = lean_box(0);
v___x_89_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_89_, 0, v___x_88_);
return v___x_89_;
}
v___jp_35_:
{
lean_object* v___x_37_; 
v___x_37_ = lean_io_current_dir();
if (lean_obj_tag(v___x_37_) == 0)
{
lean_object* v_a_38_; lean_object* v___x_40_; uint8_t v_isShared_41_; uint8_t v_isSharedCheck_49_; 
v_a_38_ = lean_ctor_get(v___x_37_, 0);
v_isSharedCheck_49_ = !lean_is_exclusive(v___x_37_);
if (v_isSharedCheck_49_ == 0)
{
v___x_40_ = v___x_37_;
v_isShared_41_ = v_isSharedCheck_49_;
goto v_resetjp_39_;
}
else
{
lean_inc(v_a_38_);
lean_dec(v___x_37_);
v___x_40_ = lean_box(0);
v_isShared_41_ = v_isSharedCheck_49_;
goto v_resetjp_39_;
}
v_resetjp_39_:
{
lean_object* v___x_42_; lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; lean_object* v___x_47_; 
v___x_42_ = l_System_FilePath_join(v_a_38_, v_val_36_);
v___x_43_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___closed__0));
v___x_44_ = l_System_FilePath_join(v___x_42_, v___x_43_);
v___x_45_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_45_, 0, v___x_44_);
if (v_isShared_41_ == 0)
{
lean_ctor_set(v___x_40_, 0, v___x_45_);
v___x_47_ = v___x_40_;
goto v_reusejp_46_;
}
else
{
lean_object* v_reuseFailAlloc_48_; 
v_reuseFailAlloc_48_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_48_, 0, v___x_45_);
v___x_47_ = v_reuseFailAlloc_48_;
goto v_reusejp_46_;
}
v_reusejp_46_:
{
return v___x_47_;
}
}
}
else
{
lean_object* v_a_50_; lean_object* v___x_52_; uint8_t v_isShared_53_; uint8_t v_isSharedCheck_57_; 
lean_dec_ref(v_val_36_);
v_a_50_ = lean_ctor_get(v___x_37_, 0);
v_isSharedCheck_57_ = !lean_is_exclusive(v___x_37_);
if (v_isSharedCheck_57_ == 0)
{
v___x_52_ = v___x_37_;
v_isShared_53_ = v_isSharedCheck_57_;
goto v_resetjp_51_;
}
else
{
lean_inc(v_a_50_);
lean_dec(v___x_37_);
v___x_52_ = lean_box(0);
v_isShared_53_ = v_isSharedCheck_57_;
goto v_resetjp_51_;
}
v_resetjp_51_:
{
lean_object* v___x_55_; 
if (v_isShared_53_ == 0)
{
v___x_55_ = v___x_52_;
goto v_reusejp_54_;
}
else
{
lean_object* v_reuseFailAlloc_56_; 
v_reuseFailAlloc_56_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_56_, 0, v_a_50_);
v___x_55_ = v_reuseFailAlloc_56_;
goto v_reusejp_54_;
}
v_reusejp_54_:
{
return v___x_55_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f___boxed(lean_object* v_a_90_){
_start:
{
lean_object* v_res_91_; 
v_res_91_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f();
return v_res_91_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_93_; lean_object* v___x_94_; 
v___x_93_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0));
v___x_94_ = lean_string_utf8_byte_size(v___x_93_);
return v___x_94_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg(lean_object* v_s_95_){
_start:
{
lean_object* v_str_96_; lean_object* v_startInclusive_97_; lean_object* v_endExclusive_98_; lean_object* v___x_99_; lean_object* v___x_100_; lean_object* v___x_101_; uint8_t v___x_102_; 
v_str_96_ = lean_ctor_get(v_s_95_, 0);
v_startInclusive_97_ = lean_ctor_get(v_s_95_, 1);
v_endExclusive_98_ = lean_ctor_get(v_s_95_, 2);
v___x_99_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0));
v___x_100_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__1);
v___x_101_ = lean_nat_sub(v_endExclusive_98_, v_startInclusive_97_);
v___x_102_ = lean_nat_dec_le(v___x_100_, v___x_101_);
if (v___x_102_ == 0)
{
lean_dec(v___x_101_);
return v_s_95_;
}
else
{
lean_object* v___x_103_; lean_object* v___x_104_; lean_object* v___x_105_; uint8_t v___x_106_; 
v___x_103_ = lean_unsigned_to_nat(0u);
v___x_104_ = lean_nat_sub(v___x_101_, v___x_100_);
lean_dec(v___x_101_);
v___x_105_ = lean_nat_add(v_startInclusive_97_, v___x_104_);
v___x_106_ = lean_string_memcmp(v_str_96_, v___x_99_, v___x_105_, v___x_103_, v___x_100_);
lean_dec(v___x_105_);
if (v___x_106_ == 0)
{
lean_dec(v___x_104_);
return v_s_95_;
}
else
{
lean_object* v___x_107_; lean_object* v___x_109_; uint8_t v_isShared_110_; uint8_t v_isSharedCheck_115_; 
lean_inc(v_startInclusive_97_);
lean_inc_ref(v_str_96_);
v___x_107_ = l_String_Slice_pos_x21(v_s_95_, v___x_104_);
lean_dec(v___x_104_);
v_isSharedCheck_115_ = !lean_is_exclusive(v_s_95_);
if (v_isSharedCheck_115_ == 0)
{
lean_object* v_unused_116_; lean_object* v_unused_117_; lean_object* v_unused_118_; 
v_unused_116_ = lean_ctor_get(v_s_95_, 2);
lean_dec(v_unused_116_);
v_unused_117_ = lean_ctor_get(v_s_95_, 1);
lean_dec(v_unused_117_);
v_unused_118_ = lean_ctor_get(v_s_95_, 0);
lean_dec(v_unused_118_);
v___x_109_ = v_s_95_;
v_isShared_110_ = v_isSharedCheck_115_;
goto v_resetjp_108_;
}
else
{
lean_dec(v_s_95_);
v___x_109_ = lean_box(0);
v_isShared_110_ = v_isSharedCheck_115_;
goto v_resetjp_108_;
}
v_resetjp_108_:
{
lean_object* v___x_111_; lean_object* v___x_113_; 
v___x_111_ = lean_nat_add(v_startInclusive_97_, v___x_107_);
lean_dec(v___x_107_);
if (v_isShared_110_ == 0)
{
lean_ctor_set(v___x_109_, 2, v___x_111_);
v___x_113_ = v___x_109_;
goto v_reusejp_112_;
}
else
{
lean_object* v_reuseFailAlloc_114_; 
v_reuseFailAlloc_114_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_114_, 0, v_str_96_);
lean_ctor_set(v_reuseFailAlloc_114_, 1, v_startInclusive_97_);
lean_ctor_set(v_reuseFailAlloc_114_, 2, v___x_111_);
v___x_113_ = v_reuseFailAlloc_114_;
goto v_reusejp_112_;
}
v_reusejp_112_:
{
return v___x_113_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0(lean_object* v_s_119_, lean_object* v_pat_120_){
_start:
{
lean_object* v___x_121_; lean_object* v___x_122_; lean_object* v___x_123_; lean_object* v___x_124_; 
v___x_121_ = lean_unsigned_to_nat(0u);
v___x_122_ = lean_string_utf8_byte_size(v_s_119_);
v___x_123_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_123_, 0, v_s_119_);
lean_ctor_set(v___x_123_, 1, v___x_121_);
lean_ctor_set(v___x_123_, 2, v___x_122_);
v___x_124_ = lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg(v___x_123_);
return v___x_124_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0___boxed(lean_object* v_s_125_, lean_object* v_pat_126_){
_start:
{
lean_object* v_res_127_; 
v_res_127_ = lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0(v_s_125_, v_pat_126_);
lean_dec_ref(v_pat_126_);
return v_res_127_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName(lean_object* v_path_129_){
_start:
{
lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; lean_object* v___x_133_; lean_object* v___x_134_; lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; 
v___x_130_ = lean_box(0);
v___x_131_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg___closed__0));
v___x_132_ = lp_leanfran_x2dcpp_String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0(v_path_129_, v___x_131_);
v___x_133_ = l_String_Slice_toString(v___x_132_);
lean_dec_ref(v___x_132_);
v___x_134_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName___closed__0));
v___x_135_ = lean_unsigned_to_nat(0u);
v___x_136_ = lean_box(0);
v___x_137_ = l_String_splitOnAux(v___x_133_, v___x_134_, v___x_135_, v___x_135_, v___x_135_, v___x_136_);
lean_dec_ref(v___x_133_);
v___x_138_ = l_List_foldl___at___00Lean_moduleNameOfFileName_spec__0(v___x_130_, v___x_137_);
return v___x_138_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0(lean_object* v_pat_139_, lean_object* v_s_140_){
_start:
{
lean_object* v___x_141_; 
v___x_141_ = lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___redArg(v_s_140_);
return v___x_141_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0___boxed(lean_object* v_pat_142_, lean_object* v_s_143_){
_start:
{
lean_object* v_res_144_; 
v_res_144_ = lp_leanfran_x2dcpp_String_Slice_dropSuffix___at___00String_dropSuffix___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName_spec__0_spec__0(v_pat_142_, v_s_143_);
lean_dec_ref(v_pat_142_);
return v_res_144_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0(size_t v_sz_145_, size_t v_i_146_, lean_object* v_bs_147_){
_start:
{
uint8_t v___x_148_; 
v___x_148_ = lean_usize_dec_lt(v_i_146_, v_sz_145_);
if (v___x_148_ == 0)
{
return v_bs_147_;
}
else
{
lean_object* v_v_149_; lean_object* v_module_150_; lean_object* v___x_151_; lean_object* v_bs_x27_152_; size_t v___x_153_; size_t v___x_154_; lean_object* v___x_155_; 
v_v_149_ = lean_array_uget_borrowed(v_bs_147_, v_i_146_);
v_module_150_ = lean_ctor_get(v_v_149_, 0);
lean_inc(v_module_150_);
v___x_151_ = lean_unsigned_to_nat(0u);
v_bs_x27_152_ = lean_array_uset(v_bs_147_, v_i_146_, v___x_151_);
v___x_153_ = ((size_t)1ULL);
v___x_154_ = lean_usize_add(v_i_146_, v___x_153_);
v___x_155_ = lean_array_uset(v_bs_x27_152_, v_i_146_, v_module_150_);
v_i_146_ = v___x_154_;
v_bs_147_ = v___x_155_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0___boxed(lean_object* v_sz_157_, lean_object* v_i_158_, lean_object* v_bs_159_){
_start:
{
size_t v_sz_boxed_160_; size_t v_i_boxed_161_; lean_object* v_res_162_; 
v_sz_boxed_160_ = lean_unbox_usize(v_sz_157_);
lean_dec(v_sz_157_);
v_i_boxed_161_ = lean_unbox_usize(v_i_158_);
lean_dec(v_i_158_);
v_res_162_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0(v_sz_boxed_160_, v_i_boxed_161_, v_bs_159_);
return v_res_162_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(lean_object* v_path_163_, lean_object* v_text_164_){
_start:
{
lean_object* v___x_166_; 
v___x_166_ = l_Lean_parseImports_x27(v_text_164_, v_path_163_);
if (lean_obj_tag(v___x_166_) == 0)
{
lean_object* v_a_167_; lean_object* v___x_169_; uint8_t v_isShared_170_; uint8_t v_isSharedCheck_178_; 
v_a_167_ = lean_ctor_get(v___x_166_, 0);
v_isSharedCheck_178_ = !lean_is_exclusive(v___x_166_);
if (v_isSharedCheck_178_ == 0)
{
v___x_169_ = v___x_166_;
v_isShared_170_ = v_isSharedCheck_178_;
goto v_resetjp_168_;
}
else
{
lean_inc(v_a_167_);
lean_dec(v___x_166_);
v___x_169_ = lean_box(0);
v_isShared_170_ = v_isSharedCheck_178_;
goto v_resetjp_168_;
}
v_resetjp_168_:
{
lean_object* v_imports_171_; size_t v_sz_172_; size_t v___x_173_; lean_object* v___x_174_; lean_object* v___x_176_; 
v_imports_171_ = lean_ctor_get(v_a_167_, 0);
lean_inc_ref(v_imports_171_);
lean_dec(v_a_167_);
v_sz_172_ = lean_array_size(v_imports_171_);
v___x_173_ = ((size_t)0ULL);
v___x_174_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports_spec__0(v_sz_172_, v___x_173_, v_imports_171_);
if (v_isShared_170_ == 0)
{
lean_ctor_set(v___x_169_, 0, v___x_174_);
v___x_176_ = v___x_169_;
goto v_reusejp_175_;
}
else
{
lean_object* v_reuseFailAlloc_177_; 
v_reuseFailAlloc_177_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_177_, 0, v___x_174_);
v___x_176_ = v_reuseFailAlloc_177_;
goto v_reusejp_175_;
}
v_reusejp_175_:
{
return v___x_176_;
}
}
}
else
{
lean_object* v_a_179_; lean_object* v___x_181_; uint8_t v_isShared_182_; uint8_t v_isSharedCheck_186_; 
v_a_179_ = lean_ctor_get(v___x_166_, 0);
v_isSharedCheck_186_ = !lean_is_exclusive(v___x_166_);
if (v_isSharedCheck_186_ == 0)
{
v___x_181_ = v___x_166_;
v_isShared_182_ = v_isSharedCheck_186_;
goto v_resetjp_180_;
}
else
{
lean_inc(v_a_179_);
lean_dec(v___x_166_);
v___x_181_ = lean_box(0);
v_isShared_182_ = v_isSharedCheck_186_;
goto v_resetjp_180_;
}
v_resetjp_180_:
{
lean_object* v___x_184_; 
if (v_isShared_182_ == 0)
{
v___x_184_ = v___x_181_;
goto v_reusejp_183_;
}
else
{
lean_object* v_reuseFailAlloc_185_; 
v_reuseFailAlloc_185_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_185_, 0, v_a_179_);
v___x_184_ = v_reuseFailAlloc_185_;
goto v_reusejp_183_;
}
v_reusejp_183_:
{
return v___x_184_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports___boxed(lean_object* v_path_187_, lean_object* v_text_188_, lean_object* v_a_189_){
_start:
{
lean_object* v_res_190_; 
v_res_190_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(v_path_187_, v_text_188_);
return v_res_190_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5(size_t v_sz_191_, size_t v_i_192_, lean_object* v_bs_193_){
_start:
{
uint8_t v___x_194_; 
v___x_194_ = lean_usize_dec_lt(v_i_192_, v_sz_191_);
if (v___x_194_ == 0)
{
return v_bs_193_;
}
else
{
lean_object* v_v_195_; lean_object* v_fst_196_; lean_object* v___x_197_; lean_object* v_bs_x27_198_; size_t v___x_199_; size_t v___x_200_; lean_object* v___x_201_; 
v_v_195_ = lean_array_uget_borrowed(v_bs_193_, v_i_192_);
v_fst_196_ = lean_ctor_get(v_v_195_, 0);
lean_inc(v_fst_196_);
v___x_197_ = lean_unsigned_to_nat(0u);
v_bs_x27_198_ = lean_array_uset(v_bs_193_, v_i_192_, v___x_197_);
v___x_199_ = ((size_t)1ULL);
v___x_200_ = lean_usize_add(v_i_192_, v___x_199_);
v___x_201_ = lean_array_uset(v_bs_x27_198_, v_i_192_, v_fst_196_);
v_i_192_ = v___x_200_;
v_bs_193_ = v___x_201_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5___boxed(lean_object* v_sz_203_, lean_object* v_i_204_, lean_object* v_bs_205_){
_start:
{
size_t v_sz_boxed_206_; size_t v_i_boxed_207_; lean_object* v_res_208_; 
v_sz_boxed_206_ = lean_unbox_usize(v_sz_203_);
lean_dec(v_sz_203_);
v_i_boxed_207_ = lean_unbox_usize(v_i_204_);
lean_dec(v_i_204_);
v_res_208_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5(v_sz_boxed_206_, v_i_boxed_207_, v_bs_205_);
return v_res_208_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3(size_t v_sz_209_, size_t v_i_210_, lean_object* v_bs_211_){
_start:
{
uint8_t v___x_213_; 
v___x_213_ = lean_usize_dec_lt(v_i_210_, v_sz_209_);
if (v___x_213_ == 0)
{
lean_object* v___x_214_; 
v___x_214_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_214_, 0, v_bs_211_);
return v___x_214_;
}
else
{
lean_object* v_v_215_; lean_object* v_path_216_; lean_object* v_text_217_; lean_object* v___x_218_; lean_object* v_bs_x27_219_; lean_object* v___x_220_; 
v_v_215_ = lean_array_uget(v_bs_211_, v_i_210_);
v_path_216_ = lean_ctor_get(v_v_215_, 0);
v_text_217_ = lean_ctor_get(v_v_215_, 1);
v___x_218_ = lean_unsigned_to_nat(0u);
v_bs_x27_219_ = lean_array_uset(v_bs_211_, v_i_210_, v___x_218_);
lean_inc_ref(v_text_217_);
lean_inc_ref(v_path_216_);
v___x_220_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(v_path_216_, v_text_217_);
if (lean_obj_tag(v___x_220_) == 0)
{
lean_object* v_a_221_; lean_object* v___x_222_; size_t v___x_223_; size_t v___x_224_; lean_object* v___x_225_; 
v_a_221_ = lean_ctor_get(v___x_220_, 0);
lean_inc(v_a_221_);
lean_dec_ref_known(v___x_220_, 1);
v___x_222_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_222_, 0, v_v_215_);
lean_ctor_set(v___x_222_, 1, v_a_221_);
v___x_223_ = ((size_t)1ULL);
v___x_224_ = lean_usize_add(v_i_210_, v___x_223_);
v___x_225_ = lean_array_uset(v_bs_x27_219_, v_i_210_, v___x_222_);
v_i_210_ = v___x_224_;
v_bs_211_ = v___x_225_;
goto _start;
}
else
{
lean_object* v_a_227_; lean_object* v___x_229_; uint8_t v_isShared_230_; uint8_t v_isSharedCheck_234_; 
lean_dec_ref(v_bs_x27_219_);
lean_dec(v_v_215_);
v_a_227_ = lean_ctor_get(v___x_220_, 0);
v_isSharedCheck_234_ = !lean_is_exclusive(v___x_220_);
if (v_isSharedCheck_234_ == 0)
{
v___x_229_ = v___x_220_;
v_isShared_230_ = v_isSharedCheck_234_;
goto v_resetjp_228_;
}
else
{
lean_inc(v_a_227_);
lean_dec(v___x_220_);
v___x_229_ = lean_box(0);
v_isShared_230_ = v_isSharedCheck_234_;
goto v_resetjp_228_;
}
v_resetjp_228_:
{
lean_object* v___x_232_; 
if (v_isShared_230_ == 0)
{
v___x_232_ = v___x_229_;
goto v_reusejp_231_;
}
else
{
lean_object* v_reuseFailAlloc_233_; 
v_reuseFailAlloc_233_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_233_, 0, v_a_227_);
v___x_232_ = v_reuseFailAlloc_233_;
goto v_reusejp_231_;
}
v_reusejp_231_:
{
return v___x_232_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3___boxed(lean_object* v_sz_235_, lean_object* v_i_236_, lean_object* v_bs_237_, lean_object* v___y_238_){
_start:
{
size_t v_sz_boxed_239_; size_t v_i_boxed_240_; lean_object* v_res_241_; 
v_sz_boxed_239_ = lean_unbox_usize(v_sz_235_);
lean_dec(v_sz_235_);
v_i_boxed_240_ = lean_unbox_usize(v_i_236_);
lean_dec(v_i_236_);
v_res_241_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3(v_sz_boxed_239_, v_i_boxed_240_, v_bs_237_);
return v_res_241_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0(size_t v_sz_242_, size_t v_i_243_, lean_object* v_bs_244_){
_start:
{
uint8_t v___x_245_; 
v___x_245_ = lean_usize_dec_lt(v_i_243_, v_sz_242_);
if (v___x_245_ == 0)
{
return v_bs_244_;
}
else
{
lean_object* v_v_246_; lean_object* v_fst_247_; lean_object* v_path_248_; lean_object* v___x_249_; lean_object* v_bs_x27_250_; lean_object* v___x_251_; size_t v___x_252_; size_t v___x_253_; lean_object* v___x_254_; 
v_v_246_ = lean_array_uget_borrowed(v_bs_244_, v_i_243_);
v_fst_247_ = lean_ctor_get(v_v_246_, 0);
v_path_248_ = lean_ctor_get(v_fst_247_, 0);
lean_inc_ref(v_path_248_);
v___x_249_ = lean_unsigned_to_nat(0u);
v_bs_x27_250_ = lean_array_uset(v_bs_244_, v_i_243_, v___x_249_);
v___x_251_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName(v_path_248_);
v___x_252_ = ((size_t)1ULL);
v___x_253_ = lean_usize_add(v_i_243_, v___x_252_);
v___x_254_ = lean_array_uset(v_bs_x27_250_, v_i_243_, v___x_251_);
v_i_243_ = v___x_253_;
v_bs_244_ = v___x_254_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0___boxed(lean_object* v_sz_256_, lean_object* v_i_257_, lean_object* v_bs_258_){
_start:
{
size_t v_sz_boxed_259_; size_t v_i_boxed_260_; lean_object* v_res_261_; 
v_sz_boxed_259_ = lean_unbox_usize(v_sz_256_);
lean_dec(v_sz_256_);
v_i_boxed_260_ = lean_unbox_usize(v_i_257_);
lean_dec(v_i_257_);
v_res_261_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0(v_sz_boxed_259_, v_i_boxed_260_, v_bs_258_);
return v_res_261_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1(lean_object* v___x_286_, lean_object* v___x_287_, lean_object* v_as_288_, size_t v_i_289_, size_t v_stop_290_){
_start:
{
uint8_t v___x_295_; 
v___x_295_ = lean_usize_dec_eq(v_i_289_, v_stop_290_);
if (v___x_295_ == 0)
{
lean_object* v___x_296_; uint8_t v___x_297_; uint8_t v___x_298_; lean_object* v___x_300_; uint8_t v___x_301_; 
v___x_296_ = lean_unsigned_to_nat(0u);
v___x_297_ = lean_nat_dec_lt(v___x_296_, v___x_286_);
v___x_298_ = 1;
v___x_300_ = lean_array_uget_borrowed(v_as_288_, v_i_289_);
v___x_301_ = l_Array_contains___at___00Lean_findField_x3f_spec__0(v___x_287_, v___x_300_);
if (v___x_301_ == 0)
{
lean_object* v___x_302_; lean_object* v___x_303_; uint8_t v___x_304_; 
v___x_302_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___closed__11));
v___x_303_ = l_Lean_Name_getRoot(v___x_300_);
v___x_304_ = l_List_elem___at___00__private_Lean_Class_0__Lean_initFn_00___x40_Lean_Class_1274053790____hygCtx___hyg_2__spec__1(v___x_303_, v___x_302_);
lean_dec(v___x_303_);
if (v___x_304_ == 0)
{
goto v___jp_299_;
}
else
{
goto v___jp_291_;
}
}
else
{
if (v___x_301_ == 0)
{
goto v___jp_299_;
}
else
{
goto v___jp_291_;
}
}
v___jp_299_:
{
if (v___x_297_ == 0)
{
goto v___jp_291_;
}
else
{
return v___x_298_;
}
}
}
else
{
uint8_t v___x_305_; 
v___x_305_ = 0;
return v___x_305_;
}
v___jp_291_:
{
size_t v___x_292_; size_t v___x_293_; 
v___x_292_ = ((size_t)1ULL);
v___x_293_ = lean_usize_add(v_i_289_, v___x_292_);
v_i_289_ = v___x_293_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1___boxed(lean_object* v___x_306_, lean_object* v___x_307_, lean_object* v_as_308_, lean_object* v_i_309_, lean_object* v_stop_310_){
_start:
{
size_t v_i_boxed_311_; size_t v_stop_boxed_312_; uint8_t v_res_313_; lean_object* v_r_314_; 
v_i_boxed_311_ = lean_unbox_usize(v_i_309_);
lean_dec(v_i_309_);
v_stop_boxed_312_ = lean_unbox_usize(v_stop_310_);
lean_dec(v_stop_310_);
v_res_313_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1(v___x_306_, v___x_307_, v_as_308_, v_i_boxed_311_, v_stop_boxed_312_);
lean_dec_ref(v_as_308_);
lean_dec_ref(v___x_307_);
lean_dec(v___x_306_);
v_r_314_ = lean_box(v_res_313_);
return v_r_314_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2(lean_object* v___x_315_, lean_object* v___x_316_, lean_object* v_as_317_, size_t v_i_318_, size_t v_stop_319_, lean_object* v_b_320_){
_start:
{
lean_object* v___y_322_; uint8_t v___x_326_; 
v___x_326_ = lean_usize_dec_eq(v_i_318_, v_stop_319_);
if (v___x_326_ == 0)
{
lean_object* v___x_327_; lean_object* v_snd_328_; lean_object* v___x_329_; lean_object* v___x_330_; uint8_t v___x_331_; 
v___x_327_ = lean_array_uget_borrowed(v_as_317_, v_i_318_);
v_snd_328_ = lean_ctor_get(v___x_327_, 1);
v___x_329_ = lean_unsigned_to_nat(0u);
v___x_330_ = lean_array_get_size(v_snd_328_);
v___x_331_ = lean_nat_dec_lt(v___x_329_, v___x_330_);
if (v___x_331_ == 0)
{
lean_object* v___x_332_; 
lean_inc(v___x_327_);
v___x_332_ = lean_array_push(v_b_320_, v___x_327_);
v___y_322_ = v___x_332_;
goto v___jp_321_;
}
else
{
if (v___x_331_ == 0)
{
lean_object* v___x_333_; 
lean_inc(v___x_327_);
v___x_333_ = lean_array_push(v_b_320_, v___x_327_);
v___y_322_ = v___x_333_;
goto v___jp_321_;
}
else
{
size_t v___x_334_; size_t v___x_335_; uint8_t v___x_336_; 
v___x_334_ = ((size_t)0ULL);
v___x_335_ = lean_usize_of_nat(v___x_330_);
v___x_336_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Support_closed_spec__1(v___x_315_, v___x_316_, v_snd_328_, v___x_334_, v___x_335_);
if (v___x_336_ == 0)
{
lean_object* v___x_337_; 
lean_inc(v___x_327_);
v___x_337_ = lean_array_push(v_b_320_, v___x_327_);
v___y_322_ = v___x_337_;
goto v___jp_321_;
}
else
{
v___y_322_ = v_b_320_;
goto v___jp_321_;
}
}
}
}
else
{
return v_b_320_;
}
v___jp_321_:
{
size_t v___x_323_; size_t v___x_324_; 
v___x_323_ = ((size_t)1ULL);
v___x_324_ = lean_usize_add(v_i_318_, v___x_323_);
v_i_318_ = v___x_324_;
v_b_320_ = v___y_322_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2___boxed(lean_object* v___x_338_, lean_object* v___x_339_, lean_object* v_as_340_, lean_object* v_i_341_, lean_object* v_stop_342_, lean_object* v_b_343_){
_start:
{
size_t v_i_boxed_344_; size_t v_stop_boxed_345_; lean_object* v_res_346_; 
v_i_boxed_344_ = lean_unbox_usize(v_i_341_);
lean_dec(v_i_341_);
v_stop_boxed_345_ = lean_unbox_usize(v_stop_342_);
lean_dec(v_stop_342_);
v_res_346_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2(v___x_338_, v___x_339_, v_as_340_, v_i_boxed_344_, v_stop_boxed_345_, v_b_343_);
lean_dec_ref(v_as_340_);
lean_dec_ref(v___x_339_);
lean_dec(v___x_338_);
return v_res_346_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg(size_t v_sz_349_, size_t v_i_350_, lean_object* v_b_351_){
_start:
{
lean_object* v_a_354_; uint8_t v___x_358_; 
v___x_358_ = lean_usize_dec_lt(v_i_350_, v_sz_349_);
if (v___x_358_ == 0)
{
lean_object* v___x_359_; 
v___x_359_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_359_, 0, v_b_351_);
return v___x_359_;
}
else
{
lean_object* v___x_360_; lean_object* v___x_361_; lean_object* v___x_362_; uint8_t v___x_363_; 
v___x_360_ = lean_unsigned_to_nat(0u);
v___x_361_ = lean_array_get_size(v_b_351_);
v___x_362_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___closed__0));
v___x_363_ = lean_nat_dec_lt(v___x_360_, v___x_361_);
if (v___x_363_ == 0)
{
lean_dec_ref(v_b_351_);
v_a_354_ = v___x_362_;
goto v___jp_353_;
}
else
{
size_t v_sz_364_; size_t v___x_365_; lean_object* v___x_366_; uint8_t v___x_367_; 
v_sz_364_ = lean_array_size(v_b_351_);
v___x_365_ = ((size_t)0ULL);
lean_inc_ref(v_b_351_);
v___x_366_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__0(v_sz_364_, v___x_365_, v_b_351_);
v___x_367_ = lean_nat_dec_le(v___x_361_, v___x_361_);
if (v___x_367_ == 0)
{
if (v___x_363_ == 0)
{
lean_dec_ref(v___x_366_);
lean_dec_ref(v_b_351_);
v_a_354_ = v___x_362_;
goto v___jp_353_;
}
else
{
size_t v___x_368_; lean_object* v___x_369_; 
v___x_368_ = lean_usize_of_nat(v___x_361_);
v___x_369_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2(v___x_361_, v___x_366_, v_b_351_, v___x_365_, v___x_368_, v___x_362_);
lean_dec_ref(v_b_351_);
lean_dec_ref(v___x_366_);
v_a_354_ = v___x_369_;
goto v___jp_353_;
}
}
else
{
size_t v___x_370_; lean_object* v___x_371_; 
v___x_370_ = lean_usize_of_nat(v___x_361_);
v___x_371_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Support_closed_spec__2(v___x_361_, v___x_366_, v_b_351_, v___x_365_, v___x_370_, v___x_362_);
lean_dec_ref(v_b_351_);
lean_dec_ref(v___x_366_);
v_a_354_ = v___x_371_;
goto v___jp_353_;
}
}
}
v___jp_353_:
{
size_t v___x_355_; size_t v___x_356_; 
v___x_355_ = ((size_t)1ULL);
v___x_356_ = lean_usize_add(v_i_350_, v___x_355_);
v_i_350_ = v___x_356_;
v_b_351_ = v_a_354_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg___boxed(lean_object* v_sz_372_, lean_object* v_i_373_, lean_object* v_b_374_, lean_object* v___y_375_){
_start:
{
size_t v_sz_boxed_376_; size_t v_i_boxed_377_; lean_object* v_res_378_; 
v_sz_boxed_376_ = lean_unbox_usize(v_sz_372_);
lean_dec(v_sz_372_);
v_i_boxed_377_ = lean_unbox_usize(v_i_373_);
lean_dec(v_i_373_);
v_res_378_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg(v_sz_boxed_376_, v_i_boxed_377_, v_b_374_);
return v_res_378_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed(lean_object* v_files_379_){
_start:
{
size_t v_sz_381_; size_t v___x_382_; lean_object* v___x_383_; 
v_sz_381_ = lean_array_size(v_files_379_);
v___x_382_ = ((size_t)0ULL);
v___x_383_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__3(v_sz_381_, v___x_382_, v_files_379_);
if (lean_obj_tag(v___x_383_) == 0)
{
lean_object* v_a_384_; lean_object* v___x_385_; 
v_a_384_ = lean_ctor_get(v___x_383_, 0);
lean_inc(v_a_384_);
lean_dec_ref_known(v___x_383_, 1);
v___x_385_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg(v_sz_381_, v___x_382_, v_a_384_);
if (lean_obj_tag(v___x_385_) == 0)
{
lean_object* v_a_386_; lean_object* v___x_388_; uint8_t v_isShared_389_; uint8_t v_isSharedCheck_395_; 
v_a_386_ = lean_ctor_get(v___x_385_, 0);
v_isSharedCheck_395_ = !lean_is_exclusive(v___x_385_);
if (v_isSharedCheck_395_ == 0)
{
v___x_388_ = v___x_385_;
v_isShared_389_ = v_isSharedCheck_395_;
goto v_resetjp_387_;
}
else
{
lean_inc(v_a_386_);
lean_dec(v___x_385_);
v___x_388_ = lean_box(0);
v_isShared_389_ = v_isSharedCheck_395_;
goto v_resetjp_387_;
}
v_resetjp_387_:
{
size_t v_sz_390_; lean_object* v___x_391_; lean_object* v___x_393_; 
v_sz_390_ = lean_array_size(v_a_386_);
v___x_391_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Support_closed_spec__5(v_sz_390_, v___x_382_, v_a_386_);
if (v_isShared_389_ == 0)
{
lean_ctor_set(v___x_388_, 0, v___x_391_);
v___x_393_ = v___x_388_;
goto v_reusejp_392_;
}
else
{
lean_object* v_reuseFailAlloc_394_; 
v_reuseFailAlloc_394_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_394_, 0, v___x_391_);
v___x_393_ = v_reuseFailAlloc_394_;
goto v_reusejp_392_;
}
v_reusejp_392_:
{
return v___x_393_;
}
}
}
else
{
lean_object* v_a_396_; lean_object* v___x_398_; uint8_t v_isShared_399_; uint8_t v_isSharedCheck_403_; 
v_a_396_ = lean_ctor_get(v___x_385_, 0);
v_isSharedCheck_403_ = !lean_is_exclusive(v___x_385_);
if (v_isSharedCheck_403_ == 0)
{
v___x_398_ = v___x_385_;
v_isShared_399_ = v_isSharedCheck_403_;
goto v_resetjp_397_;
}
else
{
lean_inc(v_a_396_);
lean_dec(v___x_385_);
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
else
{
lean_object* v_a_404_; lean_object* v___x_406_; uint8_t v_isShared_407_; uint8_t v_isSharedCheck_411_; 
v_a_404_ = lean_ctor_get(v___x_383_, 0);
v_isSharedCheck_411_ = !lean_is_exclusive(v___x_383_);
if (v_isSharedCheck_411_ == 0)
{
v___x_406_ = v___x_383_;
v_isShared_407_ = v_isSharedCheck_411_;
goto v_resetjp_405_;
}
else
{
lean_inc(v_a_404_);
lean_dec(v___x_383_);
v___x_406_ = lean_box(0);
v_isShared_407_ = v_isSharedCheck_411_;
goto v_resetjp_405_;
}
v_resetjp_405_:
{
lean_object* v___x_409_; 
if (v_isShared_407_ == 0)
{
v___x_409_ = v___x_406_;
goto v_reusejp_408_;
}
else
{
lean_object* v_reuseFailAlloc_410_; 
v_reuseFailAlloc_410_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_410_, 0, v_a_404_);
v___x_409_ = v_reuseFailAlloc_410_;
goto v_reusejp_408_;
}
v_reusejp_408_:
{
return v___x_409_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed___boxed(lean_object* v_files_412_, lean_object* v_a_413_){
_start:
{
lean_object* v_res_414_; 
v_res_414_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed(v_files_412_);
return v_res_414_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4(lean_object* v_as_415_, size_t v_sz_416_, size_t v_i_417_, lean_object* v_b_418_){
_start:
{
lean_object* v___x_420_; 
v___x_420_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___redArg(v_sz_416_, v_i_417_, v_b_418_);
return v___x_420_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4___boxed(lean_object* v_as_421_, lean_object* v_sz_422_, lean_object* v_i_423_, lean_object* v_b_424_, lean_object* v___y_425_){
_start:
{
size_t v_sz_boxed_426_; size_t v_i_boxed_427_; lean_object* v_res_428_; 
v_sz_boxed_426_ = lean_unbox_usize(v_sz_422_);
lean_dec(v_sz_422_);
v_i_boxed_427_ = lean_unbox_usize(v_i_423_);
lean_dec(v_i_423_);
v_res_428_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Support_closed_spec__4(v_as_421_, v_sz_boxed_426_, v_i_boxed_427_, v_b_424_);
lean_dec_ref(v_as_421_);
return v_res_428_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0(lean_object* v_dir_432_){
_start:
{
lean_object* v___x_434_; lean_object* v___x_435_; uint8_t v___x_436_; 
v___x_434_ = l_System_FilePath_fileName(v_dir_432_);
v___x_435_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__1));
v___x_436_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(v___x_434_, v___x_435_);
lean_dec(v___x_434_);
if (v___x_436_ == 0)
{
uint8_t v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; 
v___x_437_ = 1;
v___x_438_ = lean_box(v___x_437_);
v___x_439_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_439_, 0, v___x_438_);
return v___x_439_;
}
else
{
uint8_t v___x_440_; lean_object* v___x_441_; lean_object* v___x_442_; 
v___x_440_ = 0;
v___x_441_ = lean_box(v___x_440_);
v___x_442_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_442_, 0, v___x_441_);
return v___x_442_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___boxed(lean_object* v_dir_443_, lean_object* v___y_444_){
_start:
{
lean_object* v_res_445_; 
v_res_445_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0(v_dir_443_);
return v_res_445_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1(lean_object* v_modules_446_, lean_object* v_as_447_, size_t v_i_448_, size_t v_stop_449_){
_start:
{
uint8_t v___x_450_; 
v___x_450_ = lean_usize_dec_eq(v_i_448_, v_stop_449_);
if (v___x_450_ == 0)
{
lean_object* v___x_451_; uint8_t v___x_452_; 
v___x_451_ = lean_array_uget_borrowed(v_as_447_, v_i_448_);
v___x_452_ = l_Array_contains___at___00Lean_findField_x3f_spec__0(v_modules_446_, v___x_451_);
if (v___x_452_ == 0)
{
size_t v___x_453_; size_t v___x_454_; 
v___x_453_ = ((size_t)1ULL);
v___x_454_ = lean_usize_add(v_i_448_, v___x_453_);
v_i_448_ = v___x_454_;
goto _start;
}
else
{
return v___x_452_;
}
}
else
{
uint8_t v___x_456_; 
v___x_456_ = 0;
return v___x_456_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1___boxed(lean_object* v_modules_457_, lean_object* v_as_458_, lean_object* v_i_459_, lean_object* v_stop_460_){
_start:
{
size_t v_i_boxed_461_; size_t v_stop_boxed_462_; uint8_t v_res_463_; lean_object* v_r_464_; 
v_i_boxed_461_ = lean_unbox_usize(v_i_459_);
lean_dec(v_i_459_);
v_stop_boxed_462_ = lean_unbox_usize(v_stop_460_);
lean_dec(v_stop_460_);
v_res_463_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1(v_modules_457_, v_as_458_, v_i_boxed_461_, v_stop_boxed_462_);
lean_dec_ref(v_as_458_);
lean_dec_ref(v_modules_457_);
v_r_464_ = lean_box(v_res_463_);
return v_r_464_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2(lean_object* v_workspace_465_, lean_object* v_a_466_, lean_object* v_as_467_, size_t v_i_468_, size_t v_stop_469_){
_start:
{
uint8_t v___x_470_; 
v___x_470_ = lean_usize_dec_eq(v_i_468_, v_stop_469_);
if (v___x_470_ == 0)
{
lean_object* v___x_471_; lean_object* v_path_472_; lean_object* v___x_473_; uint8_t v___x_474_; 
v___x_471_ = lean_array_uget_borrowed(v_as_467_, v_i_468_);
v_path_472_ = lean_ctor_get(v___x_471_, 0);
lean_inc_ref(v_path_472_);
lean_inc_ref(v_workspace_465_);
v___x_473_ = l_System_FilePath_join(v_workspace_465_, v_path_472_);
v___x_474_ = lean_string_dec_eq(v___x_473_, v_a_466_);
lean_dec_ref(v___x_473_);
if (v___x_474_ == 0)
{
size_t v___x_475_; size_t v___x_476_; 
v___x_475_ = ((size_t)1ULL);
v___x_476_ = lean_usize_add(v_i_468_, v___x_475_);
v_i_468_ = v___x_476_;
goto _start;
}
else
{
lean_dec_ref(v_workspace_465_);
return v___x_474_;
}
}
else
{
uint8_t v___x_478_; 
lean_dec_ref(v_workspace_465_);
v___x_478_ = 0;
return v___x_478_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2___boxed(lean_object* v_workspace_479_, lean_object* v_a_480_, lean_object* v_as_481_, lean_object* v_i_482_, lean_object* v_stop_483_){
_start:
{
size_t v_i_boxed_484_; size_t v_stop_boxed_485_; uint8_t v_res_486_; lean_object* v_r_487_; 
v_i_boxed_484_ = lean_unbox_usize(v_i_482_);
lean_dec(v_i_482_);
v_stop_boxed_485_ = lean_unbox_usize(v_stop_483_);
lean_dec(v_stop_483_);
v_res_486_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2(v_workspace_479_, v_a_480_, v_as_481_, v_i_boxed_484_, v_stop_boxed_485_);
lean_dec_ref(v_as_481_);
lean_dec_ref(v_a_480_);
v_r_487_ = lean_box(v_res_486_);
return v_r_487_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3(lean_object* v_modules_494_, lean_object* v_files_495_, lean_object* v_workspace_496_, lean_object* v_as_497_, size_t v_sz_498_, size_t v_i_499_, lean_object* v_b_500_){
_start:
{
lean_object* v_a_503_; uint8_t v___x_507_; 
v___x_507_ = lean_usize_dec_lt(v_i_499_, v_sz_498_);
if (v___x_507_ == 0)
{
lean_object* v___x_508_; 
lean_dec_ref(v_workspace_496_);
v___x_508_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_508_, 0, v_b_500_);
return v___x_508_;
}
else
{
lean_object* v___x_509_; lean_object* v___x_510_; lean_object* v_a_511_; uint8_t v___x_512_; uint8_t v___y_514_; lean_object* v___y_515_; uint8_t v___y_542_; lean_object* v___x_549_; lean_object* v___x_550_; uint8_t v___x_551_; 
lean_dec_ref(v_b_500_);
v___x_509_ = lean_box(0);
v___x_510_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0));
v_a_511_ = lean_array_uget_borrowed(v_as_497_, v_i_499_);
v___x_512_ = l_System_FilePath_isDir(v_a_511_);
lean_inc(v_a_511_);
v___x_549_ = l_System_FilePath_extension(v_a_511_);
v___x_550_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__2));
v___x_551_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(v___x_549_, v___x_550_);
lean_dec(v___x_549_);
if (v___x_551_ == 0)
{
v___y_542_ = v___x_551_;
goto v___jp_541_;
}
else
{
if (v___x_512_ == 0)
{
v___y_542_ = v___x_551_;
goto v___jp_541_;
}
else
{
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
}
v___jp_513_:
{
lean_object* v___x_516_; 
v___x_516_ = l_IO_FS_readFile(v_a_511_);
if (lean_obj_tag(v___x_516_) == 0)
{
lean_object* v_a_517_; lean_object* v___x_519_; uint8_t v_isShared_520_; uint8_t v_isSharedCheck_540_; 
v_a_517_ = lean_ctor_get(v___x_516_, 0);
v_isSharedCheck_540_ = !lean_is_exclusive(v___x_516_);
if (v_isSharedCheck_540_ == 0)
{
v___x_519_ = v___x_516_;
v_isShared_520_ = v_isSharedCheck_540_;
goto v_resetjp_518_;
}
else
{
lean_inc(v_a_517_);
lean_dec(v___x_516_);
v___x_519_ = lean_box(0);
v_isShared_520_ = v_isSharedCheck_540_;
goto v_resetjp_518_;
}
v_resetjp_518_:
{
lean_object* v___x_521_; 
lean_inc(v_a_511_);
v___x_521_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(v_a_511_, v_a_517_);
if (lean_obj_tag(v___x_521_) == 0)
{
lean_object* v_a_522_; lean_object* v___x_524_; uint8_t v_isShared_525_; uint8_t v_isSharedCheck_539_; 
v_a_522_ = lean_ctor_get(v___x_521_, 0);
v_isSharedCheck_539_ = !lean_is_exclusive(v___x_521_);
if (v_isSharedCheck_539_ == 0)
{
v___x_524_ = v___x_521_;
v_isShared_525_ = v_isSharedCheck_539_;
goto v_resetjp_523_;
}
else
{
lean_inc(v_a_522_);
lean_dec(v___x_521_);
v___x_524_ = lean_box(0);
v_isShared_525_ = v_isSharedCheck_539_;
goto v_resetjp_523_;
}
v_resetjp_523_:
{
lean_object* v___x_526_; uint8_t v___x_527_; 
v___x_526_ = lean_array_get_size(v_a_522_);
v___x_527_ = lean_nat_dec_lt(v___y_515_, v___x_526_);
if (v___x_527_ == 0)
{
lean_del_object(v___x_524_);
lean_dec(v_a_522_);
lean_del_object(v___x_519_);
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
else
{
if (v___x_527_ == 0)
{
lean_del_object(v___x_524_);
lean_dec(v_a_522_);
lean_del_object(v___x_519_);
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
else
{
size_t v___x_528_; size_t v___x_529_; uint8_t v___x_530_; 
v___x_528_ = ((size_t)0ULL);
v___x_529_ = lean_usize_of_nat(v___x_526_);
v___x_530_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1(v_modules_494_, v_a_522_, v___x_528_, v___x_529_);
lean_dec(v_a_522_);
if (v___x_530_ == 0)
{
lean_del_object(v___x_524_);
lean_del_object(v___x_519_);
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
else
{
lean_object* v___x_531_; lean_object* v___x_533_; 
lean_dec_ref(v_workspace_496_);
v___x_531_ = lean_box(v___y_514_);
if (v_isShared_520_ == 0)
{
lean_ctor_set_tag(v___x_519_, 1);
lean_ctor_set(v___x_519_, 0, v___x_531_);
v___x_533_ = v___x_519_;
goto v_reusejp_532_;
}
else
{
lean_object* v_reuseFailAlloc_538_; 
v_reuseFailAlloc_538_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_538_, 0, v___x_531_);
v___x_533_ = v_reuseFailAlloc_538_;
goto v_reusejp_532_;
}
v_reusejp_532_:
{
lean_object* v___x_534_; lean_object* v___x_536_; 
v___x_534_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_534_, 0, v___x_533_);
lean_ctor_set(v___x_534_, 1, v___x_509_);
if (v_isShared_525_ == 0)
{
lean_ctor_set(v___x_524_, 0, v___x_534_);
v___x_536_ = v___x_524_;
goto v_reusejp_535_;
}
else
{
lean_object* v_reuseFailAlloc_537_; 
v_reuseFailAlloc_537_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_537_, 0, v___x_534_);
v___x_536_ = v_reuseFailAlloc_537_;
goto v_reusejp_535_;
}
v_reusejp_535_:
{
return v___x_536_;
}
}
}
}
}
}
}
else
{
lean_dec_ref_known(v___x_521_, 1);
lean_del_object(v___x_519_);
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
}
}
else
{
lean_dec_ref_known(v___x_516_, 1);
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
}
v___jp_541_:
{
if (v___y_542_ == 0)
{
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
else
{
lean_object* v___x_543_; lean_object* v___x_544_; uint8_t v___x_545_; 
v___x_543_ = lean_unsigned_to_nat(0u);
v___x_544_ = lean_array_get_size(v_files_495_);
v___x_545_ = lean_nat_dec_lt(v___x_543_, v___x_544_);
if (v___x_545_ == 0)
{
v___y_514_ = v___y_542_;
v___y_515_ = v___x_543_;
goto v___jp_513_;
}
else
{
if (v___x_545_ == 0)
{
v___y_514_ = v___y_542_;
v___y_515_ = v___x_543_;
goto v___jp_513_;
}
else
{
size_t v___x_546_; size_t v___x_547_; uint8_t v___x_548_; 
v___x_546_ = ((size_t)0ULL);
v___x_547_ = lean_usize_of_nat(v___x_544_);
lean_inc_ref(v_workspace_496_);
v___x_548_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2(v_workspace_496_, v_a_511_, v_files_495_, v___x_546_, v___x_547_);
if (v___x_548_ == 0)
{
v___y_514_ = v___y_542_;
v___y_515_ = v___x_543_;
goto v___jp_513_;
}
else
{
v_a_503_ = v___x_510_;
goto v___jp_502_;
}
}
}
}
}
}
v___jp_502_:
{
size_t v___x_504_; size_t v___x_505_; 
v___x_504_ = ((size_t)1ULL);
v___x_505_ = lean_usize_add(v_i_499_, v___x_504_);
lean_inc_ref(v_a_503_);
v_i_499_ = v___x_505_;
v_b_500_ = v_a_503_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___boxed(lean_object* v_modules_552_, lean_object* v_files_553_, lean_object* v_workspace_554_, lean_object* v_as_555_, lean_object* v_sz_556_, lean_object* v_i_557_, lean_object* v_b_558_, lean_object* v___y_559_){
_start:
{
size_t v_sz_boxed_560_; size_t v_i_boxed_561_; lean_object* v_res_562_; 
v_sz_boxed_560_ = lean_unbox_usize(v_sz_556_);
lean_dec(v_sz_556_);
v_i_boxed_561_ = lean_unbox_usize(v_i_557_);
lean_dec(v_i_557_);
v_res_562_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3(v_modules_552_, v_files_553_, v_workspace_554_, v_as_555_, v_sz_boxed_560_, v_i_boxed_561_, v_b_558_);
lean_dec_ref(v_as_555_);
lean_dec_ref(v_files_553_);
lean_dec_ref(v_modules_552_);
return v_res_562_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3(lean_object* v_workspace_563_, lean_object* v_modules_564_, lean_object* v_files_565_, lean_object* v_as_566_, size_t v_sz_567_, size_t v_i_568_, lean_object* v_b_569_){
_start:
{
lean_object* v_a_572_; uint8_t v___x_576_; 
v___x_576_ = lean_usize_dec_lt(v_i_568_, v_sz_567_);
if (v___x_576_ == 0)
{
lean_object* v___x_577_; 
lean_dec_ref(v_workspace_563_);
v___x_577_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_577_, 0, v_b_569_);
return v___x_577_;
}
else
{
lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v_a_580_; uint8_t v___x_581_; uint8_t v___y_583_; lean_object* v___y_584_; uint8_t v___y_611_; lean_object* v___x_618_; lean_object* v___x_619_; uint8_t v___x_620_; 
lean_dec_ref(v_b_569_);
v___x_578_ = lean_box(0);
v___x_579_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0));
v_a_580_ = lean_array_uget_borrowed(v_as_566_, v_i_568_);
v___x_581_ = l_System_FilePath_isDir(v_a_580_);
lean_inc(v_a_580_);
v___x_618_ = l_System_FilePath_extension(v_a_580_);
v___x_619_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__2));
v___x_620_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(v___x_618_, v___x_619_);
lean_dec(v___x_618_);
if (v___x_620_ == 0)
{
v___y_611_ = v___x_620_;
goto v___jp_610_;
}
else
{
if (v___x_581_ == 0)
{
v___y_611_ = v___x_620_;
goto v___jp_610_;
}
else
{
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
}
v___jp_582_:
{
lean_object* v___x_585_; 
v___x_585_ = l_IO_FS_readFile(v_a_580_);
if (lean_obj_tag(v___x_585_) == 0)
{
lean_object* v_a_586_; lean_object* v___x_588_; uint8_t v_isShared_589_; uint8_t v_isSharedCheck_609_; 
v_a_586_ = lean_ctor_get(v___x_585_, 0);
v_isSharedCheck_609_ = !lean_is_exclusive(v___x_585_);
if (v_isSharedCheck_609_ == 0)
{
v___x_588_ = v___x_585_;
v_isShared_589_ = v_isSharedCheck_609_;
goto v_resetjp_587_;
}
else
{
lean_inc(v_a_586_);
lean_dec(v___x_585_);
v___x_588_ = lean_box(0);
v_isShared_589_ = v_isSharedCheck_609_;
goto v_resetjp_587_;
}
v_resetjp_587_:
{
lean_object* v___x_590_; 
lean_inc(v_a_580_);
v___x_590_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_imports(v_a_580_, v_a_586_);
if (lean_obj_tag(v___x_590_) == 0)
{
lean_object* v_a_591_; lean_object* v___x_593_; uint8_t v_isShared_594_; uint8_t v_isSharedCheck_608_; 
v_a_591_ = lean_ctor_get(v___x_590_, 0);
v_isSharedCheck_608_ = !lean_is_exclusive(v___x_590_);
if (v_isSharedCheck_608_ == 0)
{
v___x_593_ = v___x_590_;
v_isShared_594_ = v_isSharedCheck_608_;
goto v_resetjp_592_;
}
else
{
lean_inc(v_a_591_);
lean_dec(v___x_590_);
v___x_593_ = lean_box(0);
v_isShared_594_ = v_isSharedCheck_608_;
goto v_resetjp_592_;
}
v_resetjp_592_:
{
lean_object* v___x_595_; uint8_t v___x_596_; 
v___x_595_ = lean_array_get_size(v_a_591_);
v___x_596_ = lean_nat_dec_lt(v___y_584_, v___x_595_);
if (v___x_596_ == 0)
{
lean_del_object(v___x_593_);
lean_dec(v_a_591_);
lean_del_object(v___x_588_);
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
else
{
if (v___x_596_ == 0)
{
lean_del_object(v___x_593_);
lean_dec(v_a_591_);
lean_del_object(v___x_588_);
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
else
{
size_t v___x_597_; size_t v___x_598_; uint8_t v___x_599_; 
v___x_597_ = ((size_t)0ULL);
v___x_598_ = lean_usize_of_nat(v___x_595_);
v___x_599_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__1(v_modules_564_, v_a_591_, v___x_597_, v___x_598_);
lean_dec(v_a_591_);
if (v___x_599_ == 0)
{
lean_del_object(v___x_593_);
lean_del_object(v___x_588_);
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
else
{
lean_object* v___x_600_; lean_object* v___x_602_; 
lean_dec_ref(v_workspace_563_);
v___x_600_ = lean_box(v___y_583_);
if (v_isShared_589_ == 0)
{
lean_ctor_set_tag(v___x_588_, 1);
lean_ctor_set(v___x_588_, 0, v___x_600_);
v___x_602_ = v___x_588_;
goto v_reusejp_601_;
}
else
{
lean_object* v_reuseFailAlloc_607_; 
v_reuseFailAlloc_607_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_607_, 0, v___x_600_);
v___x_602_ = v_reuseFailAlloc_607_;
goto v_reusejp_601_;
}
v_reusejp_601_:
{
lean_object* v___x_603_; lean_object* v___x_605_; 
v___x_603_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_603_, 0, v___x_602_);
lean_ctor_set(v___x_603_, 1, v___x_578_);
if (v_isShared_594_ == 0)
{
lean_ctor_set(v___x_593_, 0, v___x_603_);
v___x_605_ = v___x_593_;
goto v_reusejp_604_;
}
else
{
lean_object* v_reuseFailAlloc_606_; 
v_reuseFailAlloc_606_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_606_, 0, v___x_603_);
v___x_605_ = v_reuseFailAlloc_606_;
goto v_reusejp_604_;
}
v_reusejp_604_:
{
return v___x_605_;
}
}
}
}
}
}
}
else
{
lean_dec_ref_known(v___x_590_, 1);
lean_del_object(v___x_588_);
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
}
}
else
{
lean_dec_ref_known(v___x_585_, 1);
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
}
v___jp_610_:
{
if (v___y_611_ == 0)
{
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
else
{
lean_object* v___x_612_; lean_object* v___x_613_; uint8_t v___x_614_; 
v___x_612_ = lean_unsigned_to_nat(0u);
v___x_613_ = lean_array_get_size(v_files_565_);
v___x_614_ = lean_nat_dec_lt(v___x_612_, v___x_613_);
if (v___x_614_ == 0)
{
v___y_583_ = v___y_611_;
v___y_584_ = v___x_612_;
goto v___jp_582_;
}
else
{
if (v___x_614_ == 0)
{
v___y_583_ = v___y_611_;
v___y_584_ = v___x_612_;
goto v___jp_582_;
}
else
{
size_t v___x_615_; size_t v___x_616_; uint8_t v___x_617_; 
v___x_615_ = ((size_t)0ULL);
v___x_616_ = lean_usize_of_nat(v___x_613_);
lean_inc_ref(v_workspace_563_);
v___x_617_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__2(v_workspace_563_, v_a_580_, v_files_565_, v___x_615_, v___x_616_);
if (v___x_617_ == 0)
{
v___y_583_ = v___y_611_;
v___y_584_ = v___x_612_;
goto v___jp_582_;
}
else
{
v_a_572_ = v___x_579_;
goto v___jp_571_;
}
}
}
}
}
}
v___jp_571_:
{
size_t v___x_573_; size_t v___x_574_; lean_object* v___x_575_; 
v___x_573_ = ((size_t)1ULL);
v___x_574_ = lean_usize_add(v_i_568_, v___x_573_);
lean_inc_ref(v_a_572_);
v___x_575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3(v_modules_564_, v_files_565_, v_workspace_563_, v_as_566_, v_sz_567_, v___x_574_, v_a_572_);
return v___x_575_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3___boxed(lean_object* v_workspace_621_, lean_object* v_modules_622_, lean_object* v_files_623_, lean_object* v_as_624_, lean_object* v_sz_625_, lean_object* v_i_626_, lean_object* v_b_627_, lean_object* v___y_628_){
_start:
{
size_t v_sz_boxed_629_; size_t v_i_boxed_630_; lean_object* v_res_631_; 
v_sz_boxed_629_ = lean_unbox_usize(v_sz_625_);
lean_dec(v_sz_625_);
v_i_boxed_630_ = lean_unbox_usize(v_i_626_);
lean_dec(v_i_626_);
v_res_631_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3(v_workspace_621_, v_modules_622_, v_files_623_, v_as_624_, v_sz_boxed_629_, v_i_boxed_630_, v_b_627_);
lean_dec_ref(v_as_624_);
lean_dec_ref(v_files_623_);
lean_dec_ref(v_modules_622_);
return v_res_631_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0(size_t v_sz_632_, size_t v_i_633_, lean_object* v_bs_634_){
_start:
{
uint8_t v___x_635_; 
v___x_635_ = lean_usize_dec_lt(v_i_633_, v_sz_632_);
if (v___x_635_ == 0)
{
return v_bs_634_;
}
else
{
lean_object* v_v_636_; lean_object* v_path_637_; lean_object* v___x_638_; lean_object* v_bs_x27_639_; lean_object* v___x_640_; size_t v___x_641_; size_t v___x_642_; lean_object* v___x_643_; 
v_v_636_ = lean_array_uget_borrowed(v_bs_634_, v_i_633_);
v_path_637_ = lean_ctor_get(v_v_636_, 0);
lean_inc_ref(v_path_637_);
v___x_638_ = lean_unsigned_to_nat(0u);
v_bs_x27_639_ = lean_array_uset(v_bs_634_, v_i_633_, v___x_638_);
v___x_640_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName(v_path_637_);
v___x_641_ = ((size_t)1ULL);
v___x_642_ = lean_usize_add(v_i_633_, v___x_641_);
v___x_643_ = lean_array_uset(v_bs_x27_639_, v_i_633_, v___x_640_);
v_i_633_ = v___x_642_;
v_bs_634_ = v___x_643_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0___boxed(lean_object* v_sz_645_, lean_object* v_i_646_, lean_object* v_bs_647_){
_start:
{
size_t v_sz_boxed_648_; size_t v_i_boxed_649_; lean_object* v_res_650_; 
v_sz_boxed_648_ = lean_unbox_usize(v_sz_645_);
lean_dec(v_sz_645_);
v_i_boxed_649_ = lean_unbox_usize(v_i_646_);
lean_dec(v_i_646_);
v_res_650_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0(v_sz_boxed_648_, v_i_boxed_649_, v_bs_647_);
return v_res_650_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used(lean_object* v_workspace_652_, lean_object* v_files_653_){
_start:
{
lean_object* v___f_655_; size_t v_sz_656_; size_t v___x_657_; lean_object* v_modules_658_; lean_object* v___x_659_; 
v___f_655_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___closed__0));
v_sz_656_ = lean_array_size(v_files_653_);
v___x_657_ = ((size_t)0ULL);
lean_inc_ref(v_files_653_);
v_modules_658_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__0(v_sz_656_, v___x_657_, v_files_653_);
lean_inc_ref(v_workspace_652_);
v___x_659_ = l_System_FilePath_walkDir(v_workspace_652_, v___f_655_);
if (lean_obj_tag(v___x_659_) == 0)
{
lean_object* v_a_660_; lean_object* v___x_661_; size_t v_sz_662_; lean_object* v___x_663_; 
v_a_660_ = lean_ctor_get(v___x_659_, 0);
lean_inc(v_a_660_);
lean_dec_ref_known(v___x_659_, 1);
v___x_661_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3_spec__3___closed__0));
v_sz_662_ = lean_array_size(v_a_660_);
v___x_663_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used_spec__3(v_workspace_652_, v_modules_658_, v_files_653_, v_a_660_, v_sz_662_, v___x_657_, v___x_661_);
lean_dec(v_a_660_);
lean_dec_ref(v_files_653_);
lean_dec_ref(v_modules_658_);
if (lean_obj_tag(v___x_663_) == 0)
{
lean_object* v_a_664_; lean_object* v___x_666_; uint8_t v_isShared_667_; uint8_t v_isSharedCheck_678_; 
v_a_664_ = lean_ctor_get(v___x_663_, 0);
v_isSharedCheck_678_ = !lean_is_exclusive(v___x_663_);
if (v_isSharedCheck_678_ == 0)
{
v___x_666_ = v___x_663_;
v_isShared_667_ = v_isSharedCheck_678_;
goto v_resetjp_665_;
}
else
{
lean_inc(v_a_664_);
lean_dec(v___x_663_);
v___x_666_ = lean_box(0);
v_isShared_667_ = v_isSharedCheck_678_;
goto v_resetjp_665_;
}
v_resetjp_665_:
{
lean_object* v_fst_668_; 
v_fst_668_ = lean_ctor_get(v_a_664_, 0);
lean_inc(v_fst_668_);
lean_dec(v_a_664_);
if (lean_obj_tag(v_fst_668_) == 0)
{
uint8_t v___x_669_; lean_object* v___x_670_; lean_object* v___x_672_; 
v___x_669_ = 0;
v___x_670_ = lean_box(v___x_669_);
if (v_isShared_667_ == 0)
{
lean_ctor_set(v___x_666_, 0, v___x_670_);
v___x_672_ = v___x_666_;
goto v_reusejp_671_;
}
else
{
lean_object* v_reuseFailAlloc_673_; 
v_reuseFailAlloc_673_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_673_, 0, v___x_670_);
v___x_672_ = v_reuseFailAlloc_673_;
goto v_reusejp_671_;
}
v_reusejp_671_:
{
return v___x_672_;
}
}
else
{
lean_object* v_val_674_; lean_object* v___x_676_; 
v_val_674_ = lean_ctor_get(v_fst_668_, 0);
lean_inc(v_val_674_);
lean_dec_ref_known(v_fst_668_, 1);
if (v_isShared_667_ == 0)
{
lean_ctor_set(v___x_666_, 0, v_val_674_);
v___x_676_ = v___x_666_;
goto v_reusejp_675_;
}
else
{
lean_object* v_reuseFailAlloc_677_; 
v_reuseFailAlloc_677_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_677_, 0, v_val_674_);
v___x_676_ = v_reuseFailAlloc_677_;
goto v_reusejp_675_;
}
v_reusejp_675_:
{
return v___x_676_;
}
}
}
}
else
{
lean_object* v_a_679_; lean_object* v___x_681_; uint8_t v_isShared_682_; uint8_t v_isSharedCheck_686_; 
v_a_679_ = lean_ctor_get(v___x_663_, 0);
v_isSharedCheck_686_ = !lean_is_exclusive(v___x_663_);
if (v_isSharedCheck_686_ == 0)
{
v___x_681_ = v___x_663_;
v_isShared_682_ = v_isSharedCheck_686_;
goto v_resetjp_680_;
}
else
{
lean_inc(v_a_679_);
lean_dec(v___x_663_);
v___x_681_ = lean_box(0);
v_isShared_682_ = v_isSharedCheck_686_;
goto v_resetjp_680_;
}
v_resetjp_680_:
{
lean_object* v___x_684_; 
if (v_isShared_682_ == 0)
{
v___x_684_ = v___x_681_;
goto v_reusejp_683_;
}
else
{
lean_object* v_reuseFailAlloc_685_; 
v_reuseFailAlloc_685_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_685_, 0, v_a_679_);
v___x_684_ = v_reuseFailAlloc_685_;
goto v_reusejp_683_;
}
v_reusejp_683_:
{
return v___x_684_;
}
}
}
}
else
{
lean_object* v_a_687_; lean_object* v___x_689_; uint8_t v_isShared_690_; uint8_t v_isSharedCheck_694_; 
lean_dec_ref(v_modules_658_);
lean_dec_ref(v_files_653_);
lean_dec_ref(v_workspace_652_);
v_a_687_ = lean_ctor_get(v___x_659_, 0);
v_isSharedCheck_694_ = !lean_is_exclusive(v___x_659_);
if (v_isSharedCheck_694_ == 0)
{
v___x_689_ = v___x_659_;
v_isShared_690_ = v_isSharedCheck_694_;
goto v_resetjp_688_;
}
else
{
lean_inc(v_a_687_);
lean_dec(v___x_659_);
v___x_689_ = lean_box(0);
v_isShared_690_ = v_isSharedCheck_694_;
goto v_resetjp_688_;
}
v_resetjp_688_:
{
lean_object* v___x_692_; 
if (v_isShared_690_ == 0)
{
v___x_692_ = v___x_689_;
goto v_reusejp_691_;
}
else
{
lean_object* v_reuseFailAlloc_693_; 
v_reuseFailAlloc_693_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_693_, 0, v_a_687_);
v___x_692_ = v_reuseFailAlloc_693_;
goto v_reusejp_691_;
}
v_reusejp_691_:
{
return v___x_692_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___boxed(lean_object* v_workspace_695_, lean_object* v_files_696_, lean_object* v_a_697_){
_start:
{
lean_object* v_res_698_; 
v_res_698_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used(v_workspace_695_, v_files_696_);
return v_res_698_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile(lean_object* v_path_699_){
_start:
{
lean_object* v___x_701_; 
v___x_701_ = lean_io_remove_file(v_path_699_);
if (lean_obj_tag(v___x_701_) == 0)
{
lean_object* v___x_703_; uint8_t v_isShared_704_; uint8_t v_isSharedCheck_709_; 
v_isSharedCheck_709_ = !lean_is_exclusive(v___x_701_);
if (v_isSharedCheck_709_ == 0)
{
lean_object* v_unused_710_; 
v_unused_710_ = lean_ctor_get(v___x_701_, 0);
lean_dec(v_unused_710_);
v___x_703_ = v___x_701_;
v_isShared_704_ = v_isSharedCheck_709_;
goto v_resetjp_702_;
}
else
{
lean_dec(v___x_701_);
v___x_703_ = lean_box(0);
v_isShared_704_ = v_isSharedCheck_709_;
goto v_resetjp_702_;
}
v_resetjp_702_:
{
lean_object* v___x_705_; lean_object* v___x_707_; 
v___x_705_ = lean_box(0);
if (v_isShared_704_ == 0)
{
lean_ctor_set(v___x_703_, 0, v___x_705_);
v___x_707_ = v___x_703_;
goto v_reusejp_706_;
}
else
{
lean_object* v_reuseFailAlloc_708_; 
v_reuseFailAlloc_708_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_708_, 0, v___x_705_);
v___x_707_ = v_reuseFailAlloc_708_;
goto v_reusejp_706_;
}
v_reusejp_706_:
{
return v___x_707_;
}
}
}
else
{
lean_object* v_a_711_; 
v_a_711_ = lean_ctor_get(v___x_701_, 0);
lean_inc(v_a_711_);
if (lean_obj_tag(v_a_711_) == 11)
{
lean_object* v___x_713_; uint8_t v_isShared_714_; uint8_t v_isSharedCheck_719_; 
lean_dec_ref_known(v_a_711_, 2);
v_isSharedCheck_719_ = !lean_is_exclusive(v___x_701_);
if (v_isSharedCheck_719_ == 0)
{
lean_object* v_unused_720_; 
v_unused_720_ = lean_ctor_get(v___x_701_, 0);
lean_dec(v_unused_720_);
v___x_713_ = v___x_701_;
v_isShared_714_ = v_isSharedCheck_719_;
goto v_resetjp_712_;
}
else
{
lean_dec(v___x_701_);
v___x_713_ = lean_box(0);
v_isShared_714_ = v_isSharedCheck_719_;
goto v_resetjp_712_;
}
v_resetjp_712_:
{
lean_object* v___x_715_; lean_object* v___x_717_; 
v___x_715_ = lean_box(0);
if (v_isShared_714_ == 0)
{
lean_ctor_set_tag(v___x_713_, 0);
lean_ctor_set(v___x_713_, 0, v___x_715_);
v___x_717_ = v___x_713_;
goto v_reusejp_716_;
}
else
{
lean_object* v_reuseFailAlloc_718_; 
v_reuseFailAlloc_718_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_718_, 0, v___x_715_);
v___x_717_ = v_reuseFailAlloc_718_;
goto v_reusejp_716_;
}
v_reusejp_716_:
{
return v___x_717_;
}
}
}
else
{
lean_dec(v_a_711_);
return v___x_701_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile___boxed(lean_object* v_path_721_, lean_object* v_a_722_){
_start:
{
lean_object* v_res_723_; 
v_res_723_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile(v_path_721_);
lean_dec_ref(v_path_721_);
return v_res_723_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(lean_object* v_path_724_){
_start:
{
uint8_t v___x_726_; 
v___x_726_ = l_System_FilePath_pathExists(v_path_724_);
if (v___x_726_ == 0)
{
lean_object* v___x_727_; lean_object* v___x_728_; 
v___x_727_ = lean_box(0);
v___x_728_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_728_, 0, v___x_727_);
return v___x_728_;
}
else
{
lean_object* v___x_729_; 
v___x_729_ = l_IO_FS_removeDirAll(v_path_724_);
return v___x_729_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree___boxed(lean_object* v_path_730_, lean_object* v_a_731_){
_start:
{
lean_object* v_res_732_; 
v_res_732_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(v_path_730_);
lean_dec_ref(v_path_730_);
return v_res_732_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(lean_object* v_dir_740_, lean_object* v_files_741_){
_start:
{
lean_object* v___x_743_; lean_object* v___x_744_; uint8_t v___x_745_; 
v___x_743_ = lean_array_get_size(v_files_741_);
v___x_744_ = lean_unsigned_to_nat(0u);
v___x_745_ = lean_nat_dec_eq(v___x_743_, v___x_744_);
if (v___x_745_ == 0)
{
uint8_t v___x_746_; lean_object* v___x_747_; lean_object* v___x_748_; lean_object* v___x_749_; lean_object* v___x_750_; lean_object* v___x_751_; lean_object* v___x_752_; lean_object* v___x_753_; lean_object* v___x_754_; lean_object* v___x_755_; 
v___x_746_ = 1;
v___x_747_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0));
v___x_748_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256Tool;
v___x_749_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256Args;
v___x_750_ = l_Array_append___redArg(v___x_749_, v_files_741_);
v___x_751_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_751_, 0, v_dir_740_);
v___x_752_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__1));
v___x_753_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_753_, 0, v___x_747_);
lean_ctor_set(v___x_753_, 1, v___x_748_);
lean_ctor_set(v___x_753_, 2, v___x_750_);
lean_ctor_set(v___x_753_, 3, v___x_751_);
lean_ctor_set(v___x_753_, 4, v___x_752_);
lean_ctor_set_uint8(v___x_753_, sizeof(void*)*5, v___x_746_);
lean_ctor_set_uint8(v___x_753_, sizeof(void*)*5 + 1, v___x_745_);
v___x_754_ = lean_box(0);
v___x_755_ = l_IO_Process_run(v___x_753_, v___x_754_);
if (lean_obj_tag(v___x_755_) == 0)
{
lean_object* v_a_756_; lean_object* v___x_758_; uint8_t v_isShared_759_; uint8_t v_isSharedCheck_772_; 
v_a_756_ = lean_ctor_get(v___x_755_, 0);
v_isSharedCheck_772_ = !lean_is_exclusive(v___x_755_);
if (v_isSharedCheck_772_ == 0)
{
v___x_758_ = v___x_755_;
v_isShared_759_ = v_isSharedCheck_772_;
goto v_resetjp_757_;
}
else
{
lean_inc(v_a_756_);
lean_dec(v___x_755_);
v___x_758_ = lean_box(0);
v_isShared_759_ = v_isSharedCheck_772_;
goto v_resetjp_757_;
}
v_resetjp_757_:
{
lean_object* v___x_760_; lean_object* v___x_761_; lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_764_; lean_object* v___x_765_; lean_object* v___x_766_; lean_object* v___x_767_; lean_object* v___x_768_; lean_object* v___x_770_; 
v___x_760_ = lean_string_utf8_byte_size(v_a_756_);
lean_inc(v_a_756_);
v___x_761_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_761_, 0, v_a_756_);
lean_ctor_set(v___x_761_, 1, v___x_744_);
lean_ctor_set(v___x_761_, 2, v___x_760_);
v___x_762_ = l_String_Slice_Pos_revSkipWhile___at___00__private_Lean_Parser_Term_Doc_0__Lean_Parser_Term_Doc_getRecommendedSpellingString_bullet_spec__2(v___x_761_, v___x_760_);
lean_dec_ref_known(v___x_761_, 3);
v___x_763_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_763_, 0, v_a_756_);
lean_ctor_set(v___x_763_, 1, v___x_744_);
lean_ctor_set(v___x_763_, 2, v___x_762_);
v___x_764_ = l_String_Slice_toString(v___x_763_);
lean_dec_ref_known(v___x_763_, 3);
v___x_765_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2));
v___x_766_ = lean_box(0);
v___x_767_ = l_String_splitOnAux(v___x_764_, v___x_765_, v___x_744_, v___x_744_, v___x_744_, v___x_766_);
lean_dec_ref(v___x_764_);
v___x_768_ = lean_array_mk(v___x_767_);
if (v_isShared_759_ == 0)
{
lean_ctor_set(v___x_758_, 0, v___x_768_);
v___x_770_ = v___x_758_;
goto v_reusejp_769_;
}
else
{
lean_object* v_reuseFailAlloc_771_; 
v_reuseFailAlloc_771_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_771_, 0, v___x_768_);
v___x_770_ = v_reuseFailAlloc_771_;
goto v_reusejp_769_;
}
v_reusejp_769_:
{
return v___x_770_;
}
}
}
else
{
lean_object* v_a_773_; lean_object* v___x_775_; uint8_t v_isShared_776_; uint8_t v_isSharedCheck_780_; 
v_a_773_ = lean_ctor_get(v___x_755_, 0);
v_isSharedCheck_780_ = !lean_is_exclusive(v___x_755_);
if (v_isSharedCheck_780_ == 0)
{
v___x_775_ = v___x_755_;
v_isShared_776_ = v_isSharedCheck_780_;
goto v_resetjp_774_;
}
else
{
lean_inc(v_a_773_);
lean_dec(v___x_755_);
v___x_775_ = lean_box(0);
v_isShared_776_ = v_isSharedCheck_780_;
goto v_resetjp_774_;
}
v_resetjp_774_:
{
lean_object* v___x_778_; 
if (v_isShared_776_ == 0)
{
v___x_778_ = v___x_775_;
goto v_reusejp_777_;
}
else
{
lean_object* v_reuseFailAlloc_779_; 
v_reuseFailAlloc_779_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_779_, 0, v_a_773_);
v___x_778_ = v_reuseFailAlloc_779_;
goto v_reusejp_777_;
}
v_reusejp_777_:
{
return v___x_778_;
}
}
}
}
else
{
lean_object* v___x_781_; lean_object* v___x_782_; 
lean_dec_ref(v_dir_740_);
v___x_781_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3));
v___x_782_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_782_, 0, v___x_781_);
return v___x_782_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___boxed(lean_object* v_dir_783_, lean_object* v_files_784_, lean_object* v_a_785_){
_start:
{
lean_object* v_res_786_; 
v_res_786_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(v_dir_783_, v_files_784_);
lean_dec_ref(v_files_784_);
return v_res_786_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_fileOf(lean_object* v_line_787_){
_start:
{
lean_object* v___x_788_; lean_object* v___x_789_; lean_object* v___x_790_; lean_object* v___x_791_; lean_object* v___x_792_; lean_object* v___x_793_; lean_object* v___x_794_; 
v___x_788_ = lean_unsigned_to_nat(66u);
v___x_789_ = lean_unsigned_to_nat(0u);
v___x_790_ = lean_string_utf8_byte_size(v_line_787_);
lean_inc_ref(v_line_787_);
v___x_791_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_791_, 0, v_line_787_);
lean_ctor_set(v___x_791_, 1, v___x_789_);
lean_ctor_set(v___x_791_, 2, v___x_790_);
v___x_792_ = l_String_Slice_Pos_nextn(v___x_791_, v___x_789_, v___x_788_);
lean_dec_ref_known(v___x_791_, 3);
v___x_793_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_793_, 0, v_line_787_);
lean_ctor_set(v___x_793_, 1, v___x_792_);
lean_ctor_set(v___x_793_, 2, v___x_790_);
v___x_794_ = l_String_Slice_toString(v___x_793_);
lean_dec_ref_known(v___x_793_, 3);
return v___x_794_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums(lean_object* v_entry_795_){
_start:
{
lean_object* v___x_797_; lean_object* v___x_798_; lean_object* v___x_799_; 
v___x_797_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0));
v___x_798_ = l_System_FilePath_join(v_entry_795_, v___x_797_);
v___x_799_ = l_IO_FS_readFile(v___x_798_);
lean_dec_ref(v___x_798_);
if (lean_obj_tag(v___x_799_) == 0)
{
lean_object* v_a_800_; lean_object* v___x_802_; uint8_t v_isShared_803_; uint8_t v_isSharedCheck_817_; 
v_a_800_ = lean_ctor_get(v___x_799_, 0);
v_isSharedCheck_817_ = !lean_is_exclusive(v___x_799_);
if (v_isSharedCheck_817_ == 0)
{
v___x_802_ = v___x_799_;
v_isShared_803_ = v_isSharedCheck_817_;
goto v_resetjp_801_;
}
else
{
lean_inc(v_a_800_);
lean_dec(v___x_799_);
v___x_802_ = lean_box(0);
v_isShared_803_ = v_isSharedCheck_817_;
goto v_resetjp_801_;
}
v_resetjp_801_:
{
lean_object* v___x_804_; lean_object* v___x_805_; lean_object* v___x_806_; lean_object* v___x_807_; lean_object* v___x_808_; lean_object* v___x_809_; lean_object* v___x_810_; lean_object* v___x_811_; lean_object* v___x_812_; lean_object* v___x_813_; lean_object* v___x_815_; 
v___x_804_ = lean_unsigned_to_nat(0u);
v___x_805_ = lean_string_utf8_byte_size(v_a_800_);
lean_inc(v_a_800_);
v___x_806_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_806_, 0, v_a_800_);
lean_ctor_set(v___x_806_, 1, v___x_804_);
lean_ctor_set(v___x_806_, 2, v___x_805_);
v___x_807_ = l_String_Slice_Pos_revSkipWhile___at___00__private_Lean_Parser_Term_Doc_0__Lean_Parser_Term_Doc_getRecommendedSpellingString_bullet_spec__2(v___x_806_, v___x_805_);
lean_dec_ref_known(v___x_806_, 3);
v___x_808_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_808_, 0, v_a_800_);
lean_ctor_set(v___x_808_, 1, v___x_804_);
lean_ctor_set(v___x_808_, 2, v___x_807_);
v___x_809_ = l_String_Slice_toString(v___x_808_);
lean_dec_ref_known(v___x_808_, 3);
v___x_810_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2));
v___x_811_ = lean_box(0);
v___x_812_ = l_String_splitOnAux(v___x_809_, v___x_810_, v___x_804_, v___x_804_, v___x_804_, v___x_811_);
lean_dec_ref(v___x_809_);
v___x_813_ = lean_array_mk(v___x_812_);
if (v_isShared_803_ == 0)
{
lean_ctor_set(v___x_802_, 0, v___x_813_);
v___x_815_ = v___x_802_;
goto v_reusejp_814_;
}
else
{
lean_object* v_reuseFailAlloc_816_; 
v_reuseFailAlloc_816_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_816_, 0, v___x_813_);
v___x_815_ = v_reuseFailAlloc_816_;
goto v_reusejp_814_;
}
v_reusejp_814_:
{
return v___x_815_;
}
}
}
else
{
lean_object* v_a_818_; lean_object* v___x_820_; uint8_t v_isShared_821_; uint8_t v_isSharedCheck_825_; 
v_a_818_ = lean_ctor_get(v___x_799_, 0);
v_isSharedCheck_825_ = !lean_is_exclusive(v___x_799_);
if (v_isSharedCheck_825_ == 0)
{
v___x_820_ = v___x_799_;
v_isShared_821_ = v_isSharedCheck_825_;
goto v_resetjp_819_;
}
else
{
lean_inc(v_a_818_);
lean_dec(v___x_799_);
v___x_820_ = lean_box(0);
v_isShared_821_ = v_isSharedCheck_825_;
goto v_resetjp_819_;
}
v_resetjp_819_:
{
lean_object* v___x_823_; 
if (v_isShared_821_ == 0)
{
v___x_823_ = v___x_820_;
goto v_reusejp_822_;
}
else
{
lean_object* v_reuseFailAlloc_824_; 
v_reuseFailAlloc_824_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_824_, 0, v_a_818_);
v___x_823_ = v_reuseFailAlloc_824_;
goto v_reusejp_822_;
}
v_reusejp_822_:
{
return v___x_823_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums___boxed(lean_object* v_entry_826_, lean_object* v_a_827_){
_start:
{
lean_object* v_res_828_; 
v_res_828_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums(v_entry_826_);
return v_res_828_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0(size_t v_sz_829_, size_t v_i_830_, lean_object* v_bs_831_){
_start:
{
uint8_t v___x_832_; 
v___x_832_ = lean_usize_dec_lt(v_i_830_, v_sz_829_);
if (v___x_832_ == 0)
{
return v_bs_831_;
}
else
{
lean_object* v_v_833_; lean_object* v___x_834_; lean_object* v_bs_x27_835_; lean_object* v___x_836_; size_t v___x_837_; size_t v___x_838_; lean_object* v___x_839_; 
v_v_833_ = lean_array_uget(v_bs_831_, v_i_830_);
v___x_834_ = lean_unsigned_to_nat(0u);
v_bs_x27_835_ = lean_array_uset(v_bs_831_, v_i_830_, v___x_834_);
v___x_836_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_fileOf(v_v_833_);
v___x_837_ = ((size_t)1ULL);
v___x_838_ = lean_usize_add(v_i_830_, v___x_837_);
v___x_839_ = lean_array_uset(v_bs_x27_835_, v_i_830_, v___x_836_);
v_i_830_ = v___x_838_;
v_bs_831_ = v___x_839_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0___boxed(lean_object* v_sz_841_, lean_object* v_i_842_, lean_object* v_bs_843_){
_start:
{
size_t v_sz_boxed_844_; size_t v_i_boxed_845_; lean_object* v_res_846_; 
v_sz_boxed_844_ = lean_unbox_usize(v_sz_841_);
lean_dec(v_sz_841_);
v_i_boxed_845_ = lean_unbox_usize(v_i_842_);
lean_dec(v_i_842_);
v_res_846_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0(v_sz_boxed_844_, v_i_boxed_845_, v_bs_843_);
return v_res_846_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid(lean_object* v_entry_847_){
_start:
{
lean_object* v___x_853_; 
lean_inc_ref(v_entry_847_);
v___x_853_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums(v_entry_847_);
if (lean_obj_tag(v___x_853_) == 0)
{
lean_object* v_a_854_; size_t v_sz_855_; size_t v___x_856_; lean_object* v___x_857_; lean_object* v___x_858_; 
v_a_854_ = lean_ctor_get(v___x_853_, 0);
lean_inc_n(v_a_854_, 2);
lean_dec_ref_known(v___x_853_, 1);
v_sz_855_ = lean_array_size(v_a_854_);
v___x_856_ = ((size_t)0ULL);
v___x_857_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0(v_sz_855_, v___x_856_, v_a_854_);
v___x_858_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(v_entry_847_, v___x_857_);
lean_dec_ref(v___x_857_);
if (lean_obj_tag(v___x_858_) == 0)
{
lean_object* v_a_859_; lean_object* v___x_861_; uint8_t v_isShared_862_; uint8_t v_isSharedCheck_875_; 
v_a_859_ = lean_ctor_get(v___x_858_, 0);
v_isSharedCheck_875_ = !lean_is_exclusive(v___x_858_);
if (v_isSharedCheck_875_ == 0)
{
v___x_861_ = v___x_858_;
v_isShared_862_ = v_isSharedCheck_875_;
goto v_resetjp_860_;
}
else
{
lean_inc(v_a_859_);
lean_dec(v___x_858_);
v___x_861_ = lean_box(0);
v_isShared_862_ = v_isSharedCheck_875_;
goto v_resetjp_860_;
}
v_resetjp_860_:
{
lean_object* v___x_863_; lean_object* v___x_864_; uint8_t v___x_865_; 
v___x_863_ = lean_array_get_size(v_a_854_);
v___x_864_ = lean_array_get_size(v_a_859_);
v___x_865_ = lean_nat_dec_eq(v___x_863_, v___x_864_);
if (v___x_865_ == 0)
{
lean_object* v___x_866_; lean_object* v___x_868_; 
lean_dec(v_a_859_);
lean_dec(v_a_854_);
v___x_866_ = lean_box(v___x_865_);
if (v_isShared_862_ == 0)
{
lean_ctor_set(v___x_861_, 0, v___x_866_);
v___x_868_ = v___x_861_;
goto v_reusejp_867_;
}
else
{
lean_object* v_reuseFailAlloc_869_; 
v_reuseFailAlloc_869_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_869_, 0, v___x_866_);
v___x_868_ = v_reuseFailAlloc_869_;
goto v_reusejp_867_;
}
v_reusejp_867_:
{
return v___x_868_;
}
}
else
{
uint8_t v___x_870_; lean_object* v___x_871_; lean_object* v___x_873_; 
v___x_870_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_instBEqLockObligation_beq_spec__0___redArg(v_a_854_, v_a_859_, v___x_863_);
lean_dec(v_a_859_);
lean_dec(v_a_854_);
v___x_871_ = lean_box(v___x_870_);
if (v_isShared_862_ == 0)
{
lean_ctor_set(v___x_861_, 0, v___x_871_);
v___x_873_ = v___x_861_;
goto v_reusejp_872_;
}
else
{
lean_object* v_reuseFailAlloc_874_; 
v_reuseFailAlloc_874_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_874_, 0, v___x_871_);
v___x_873_ = v_reuseFailAlloc_874_;
goto v_reusejp_872_;
}
v_reusejp_872_:
{
return v___x_873_;
}
}
}
}
else
{
lean_dec_ref_known(v___x_858_, 1);
lean_dec(v_a_854_);
goto v___jp_849_;
}
}
else
{
lean_dec_ref_known(v___x_853_, 1);
lean_dec_ref(v_entry_847_);
goto v___jp_849_;
}
v___jp_849_:
{
uint8_t v___x_850_; lean_object* v___x_851_; lean_object* v___x_852_; 
v___x_850_ = 0;
v___x_851_ = lean_box(v___x_850_);
v___x_852_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_852_, 0, v___x_851_);
return v___x_852_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid___boxed(lean_object* v_entry_876_, lean_object* v_a_877_){
_start:
{
lean_object* v_res_878_; 
v_res_878_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid(v_entry_876_);
return v_res_878_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0(lean_object* v_build_879_, lean_object* v_entry_880_, lean_object* v_as_881_, size_t v_sz_882_, size_t v_i_883_, lean_object* v_b_884_){
_start:
{
uint8_t v___x_886_; 
v___x_886_ = lean_usize_dec_lt(v_i_883_, v_sz_882_);
if (v___x_886_ == 0)
{
lean_object* v___x_887_; 
lean_dec_ref(v_entry_880_);
lean_dec_ref(v_build_879_);
v___x_887_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_887_, 0, v_b_884_);
return v___x_887_;
}
else
{
lean_object* v___x_888_; lean_object* v_a_889_; lean_object* v___x_890_; lean_object* v___x_891_; lean_object* v___x_908_; 
v___x_888_ = lean_box(0);
v_a_889_ = lean_array_uget_borrowed(v_as_881_, v_i_883_);
lean_inc(v_a_889_);
v___x_890_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_fileOf(v_a_889_);
lean_inc_ref(v___x_890_);
lean_inc_ref(v_build_879_);
v___x_891_ = l_System_FilePath_join(v_build_879_, v___x_890_);
v___x_908_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile(v___x_891_);
if (lean_obj_tag(v___x_908_) == 0)
{
lean_object* v___x_909_; 
lean_dec_ref_known(v___x_908_, 1);
lean_inc_ref(v___x_891_);
v___x_909_ = l_System_FilePath_parent(v___x_891_);
if (lean_obj_tag(v___x_909_) == 1)
{
lean_object* v_val_910_; lean_object* v___x_911_; 
v_val_910_ = lean_ctor_get(v___x_909_, 0);
lean_inc(v_val_910_);
lean_dec_ref_known(v___x_909_, 1);
v___x_911_ = l_IO_FS_createDirAll(v_val_910_);
if (lean_obj_tag(v___x_911_) == 0)
{
lean_dec_ref_known(v___x_911_, 1);
goto v___jp_892_;
}
else
{
lean_dec_ref(v___x_891_);
lean_dec_ref(v___x_890_);
lean_dec_ref(v_entry_880_);
lean_dec_ref(v_build_879_);
return v___x_911_;
}
}
else
{
lean_dec(v___x_909_);
goto v___jp_892_;
}
}
else
{
lean_dec_ref(v___x_891_);
lean_dec_ref(v___x_890_);
lean_dec_ref(v_entry_880_);
lean_dec_ref(v_build_879_);
return v___x_908_;
}
v___jp_892_:
{
lean_object* v___x_893_; lean_object* v___x_894_; 
lean_inc_ref(v_entry_880_);
v___x_893_ = l_System_FilePath_join(v_entry_880_, v___x_890_);
v___x_894_ = l_IO_FS_readBinFile(v___x_893_);
lean_dec_ref(v___x_893_);
if (lean_obj_tag(v___x_894_) == 0)
{
lean_object* v_a_895_; lean_object* v___x_896_; 
v_a_895_ = lean_ctor_get(v___x_894_, 0);
lean_inc(v_a_895_);
lean_dec_ref_known(v___x_894_, 1);
v___x_896_ = l_IO_FS_writeBinFile(v___x_891_, v_a_895_);
lean_dec(v_a_895_);
lean_dec_ref(v___x_891_);
if (lean_obj_tag(v___x_896_) == 0)
{
size_t v___x_897_; size_t v___x_898_; 
lean_dec_ref_known(v___x_896_, 1);
v___x_897_ = ((size_t)1ULL);
v___x_898_ = lean_usize_add(v_i_883_, v___x_897_);
v_i_883_ = v___x_898_;
v_b_884_ = v___x_888_;
goto _start;
}
else
{
lean_dec_ref(v_entry_880_);
lean_dec_ref(v_build_879_);
return v___x_896_;
}
}
else
{
lean_object* v_a_900_; lean_object* v___x_902_; uint8_t v_isShared_903_; uint8_t v_isSharedCheck_907_; 
lean_dec_ref(v___x_891_);
lean_dec_ref(v_entry_880_);
lean_dec_ref(v_build_879_);
v_a_900_ = lean_ctor_get(v___x_894_, 0);
v_isSharedCheck_907_ = !lean_is_exclusive(v___x_894_);
if (v_isSharedCheck_907_ == 0)
{
v___x_902_ = v___x_894_;
v_isShared_903_ = v_isSharedCheck_907_;
goto v_resetjp_901_;
}
else
{
lean_inc(v_a_900_);
lean_dec(v___x_894_);
v___x_902_ = lean_box(0);
v_isShared_903_ = v_isSharedCheck_907_;
goto v_resetjp_901_;
}
v_resetjp_901_:
{
lean_object* v___x_905_; 
if (v_isShared_903_ == 0)
{
v___x_905_ = v___x_902_;
goto v_reusejp_904_;
}
else
{
lean_object* v_reuseFailAlloc_906_; 
v_reuseFailAlloc_906_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_906_, 0, v_a_900_);
v___x_905_ = v_reuseFailAlloc_906_;
goto v_reusejp_904_;
}
v_reusejp_904_:
{
return v___x_905_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0___boxed(lean_object* v_build_912_, lean_object* v_entry_913_, lean_object* v_as_914_, lean_object* v_sz_915_, lean_object* v_i_916_, lean_object* v_b_917_, lean_object* v___y_918_){
_start:
{
size_t v_sz_boxed_919_; size_t v_i_boxed_920_; lean_object* v_res_921_; 
v_sz_boxed_919_ = lean_unbox_usize(v_sz_915_);
lean_dec(v_sz_915_);
v_i_boxed_920_ = lean_unbox_usize(v_i_916_);
lean_dec(v_i_916_);
v_res_921_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0(v_build_912_, v_entry_913_, v_as_914_, v_sz_boxed_919_, v_i_boxed_920_, v_b_917_);
lean_dec_ref(v_as_914_);
return v_res_921_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0(lean_object* v_build_922_, lean_object* v_entry_923_, lean_object* v_lines_924_){
_start:
{
lean_object* v___x_926_; size_t v_sz_927_; size_t v___x_928_; lean_object* v___x_929_; 
v___x_926_ = lean_box(0);
v_sz_927_ = lean_array_size(v_lines_924_);
v___x_928_ = ((size_t)0ULL);
lean_inc_ref(v_build_922_);
v___x_929_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__0(v_build_922_, v_entry_923_, v_lines_924_, v_sz_927_, v___x_928_, v___x_926_);
if (lean_obj_tag(v___x_929_) == 0)
{
lean_object* v___x_930_; lean_object* v___x_931_; 
lean_dec_ref_known(v___x_929_, 1);
lean_inc_ref(v_lines_924_);
v___x_930_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid_spec__0(v_sz_927_, v___x_928_, v_lines_924_);
v___x_931_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(v_build_922_, v___x_930_);
lean_dec_ref(v___x_930_);
if (lean_obj_tag(v___x_931_) == 0)
{
lean_object* v_a_932_; lean_object* v___x_934_; uint8_t v_isShared_935_; uint8_t v_isSharedCheck_948_; 
v_a_932_ = lean_ctor_get(v___x_931_, 0);
v_isSharedCheck_948_ = !lean_is_exclusive(v___x_931_);
if (v_isSharedCheck_948_ == 0)
{
v___x_934_ = v___x_931_;
v_isShared_935_ = v_isSharedCheck_948_;
goto v_resetjp_933_;
}
else
{
lean_inc(v_a_932_);
lean_dec(v___x_931_);
v___x_934_ = lean_box(0);
v_isShared_935_ = v_isSharedCheck_948_;
goto v_resetjp_933_;
}
v_resetjp_933_:
{
lean_object* v___x_936_; lean_object* v___x_937_; uint8_t v___x_938_; 
v___x_936_ = lean_array_get_size(v_lines_924_);
v___x_937_ = lean_array_get_size(v_a_932_);
v___x_938_ = lean_nat_dec_eq(v___x_936_, v___x_937_);
if (v___x_938_ == 0)
{
lean_object* v___x_939_; lean_object* v___x_941_; 
lean_dec(v_a_932_);
lean_dec_ref(v_lines_924_);
v___x_939_ = lean_box(v___x_938_);
if (v_isShared_935_ == 0)
{
lean_ctor_set(v___x_934_, 0, v___x_939_);
v___x_941_ = v___x_934_;
goto v_reusejp_940_;
}
else
{
lean_object* v_reuseFailAlloc_942_; 
v_reuseFailAlloc_942_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_942_, 0, v___x_939_);
v___x_941_ = v_reuseFailAlloc_942_;
goto v_reusejp_940_;
}
v_reusejp_940_:
{
return v___x_941_;
}
}
else
{
uint8_t v___x_943_; lean_object* v___x_944_; lean_object* v___x_946_; 
v___x_943_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_instBEqLockObligation_beq_spec__0___redArg(v_lines_924_, v_a_932_, v___x_936_);
lean_dec(v_a_932_);
lean_dec_ref(v_lines_924_);
v___x_944_ = lean_box(v___x_943_);
if (v_isShared_935_ == 0)
{
lean_ctor_set(v___x_934_, 0, v___x_944_);
v___x_946_ = v___x_934_;
goto v_reusejp_945_;
}
else
{
lean_object* v_reuseFailAlloc_947_; 
v_reuseFailAlloc_947_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_947_, 0, v___x_944_);
v___x_946_ = v_reuseFailAlloc_947_;
goto v_reusejp_945_;
}
v_reusejp_945_:
{
return v___x_946_;
}
}
}
}
else
{
lean_object* v_a_949_; lean_object* v___x_951_; uint8_t v_isShared_952_; uint8_t v_isSharedCheck_956_; 
lean_dec_ref(v_lines_924_);
v_a_949_ = lean_ctor_get(v___x_931_, 0);
v_isSharedCheck_956_ = !lean_is_exclusive(v___x_931_);
if (v_isSharedCheck_956_ == 0)
{
v___x_951_ = v___x_931_;
v_isShared_952_ = v_isSharedCheck_956_;
goto v_resetjp_950_;
}
else
{
lean_inc(v_a_949_);
lean_dec(v___x_931_);
v___x_951_ = lean_box(0);
v_isShared_952_ = v_isSharedCheck_956_;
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
lean_object* v_reuseFailAlloc_955_; 
v_reuseFailAlloc_955_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_955_, 0, v_a_949_);
v___x_954_ = v_reuseFailAlloc_955_;
goto v_reusejp_953_;
}
v_reusejp_953_:
{
return v___x_954_;
}
}
}
}
else
{
lean_object* v_a_957_; lean_object* v___x_959_; uint8_t v_isShared_960_; uint8_t v_isSharedCheck_964_; 
lean_dec_ref(v_lines_924_);
lean_dec_ref(v_build_922_);
v_a_957_ = lean_ctor_get(v___x_929_, 0);
v_isSharedCheck_964_ = !lean_is_exclusive(v___x_929_);
if (v_isSharedCheck_964_ == 0)
{
v___x_959_ = v___x_929_;
v_isShared_960_ = v_isSharedCheck_964_;
goto v_resetjp_958_;
}
else
{
lean_inc(v_a_957_);
lean_dec(v___x_929_);
v___x_959_ = lean_box(0);
v_isShared_960_ = v_isSharedCheck_964_;
goto v_resetjp_958_;
}
v_resetjp_958_:
{
lean_object* v___x_962_; 
if (v_isShared_960_ == 0)
{
v___x_962_ = v___x_959_;
goto v_reusejp_961_;
}
else
{
lean_object* v_reuseFailAlloc_963_; 
v_reuseFailAlloc_963_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_963_, 0, v_a_957_);
v___x_962_ = v_reuseFailAlloc_963_;
goto v_reusejp_961_;
}
v_reusejp_961_:
{
return v___x_962_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0___boxed(lean_object* v_build_965_, lean_object* v_entry_966_, lean_object* v_lines_967_, lean_object* v___y_968_){
_start:
{
lean_object* v_res_969_; 
v_res_969_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0(v_build_965_, v_entry_966_, v_lines_967_);
return v_res_969_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1(void){
_start:
{
lean_object* v___x_971_; lean_object* v___x_972_; 
v___x_971_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__0));
v___x_972_ = lean_string_utf8_byte_size(v___x_971_);
return v___x_972_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1(lean_object* v_as_973_, size_t v_sz_974_, size_t v_i_975_, lean_object* v_b_976_){
_start:
{
lean_object* v_a_978_; uint8_t v___x_982_; 
v___x_982_ = lean_usize_dec_lt(v_i_975_, v_sz_974_);
if (v___x_982_ == 0)
{
return v_b_976_;
}
else
{
lean_object* v_fst_983_; lean_object* v_snd_984_; lean_object* v___x_986_; uint8_t v_isShared_987_; uint8_t v_isSharedCheck_1003_; 
v_fst_983_ = lean_ctor_get(v_b_976_, 0);
v_snd_984_ = lean_ctor_get(v_b_976_, 1);
v_isSharedCheck_1003_ = !lean_is_exclusive(v_b_976_);
if (v_isSharedCheck_1003_ == 0)
{
v___x_986_ = v_b_976_;
v_isShared_987_ = v_isSharedCheck_1003_;
goto v_resetjp_985_;
}
else
{
lean_inc(v_snd_984_);
lean_inc(v_fst_983_);
lean_dec(v_b_976_);
v___x_986_ = lean_box(0);
v_isShared_987_ = v_isSharedCheck_1003_;
goto v_resetjp_985_;
}
v_resetjp_985_:
{
lean_object* v_a_988_; lean_object* v___x_994_; lean_object* v___x_995_; lean_object* v___x_996_; uint8_t v___x_997_; 
v_a_988_ = lean_array_uget_borrowed(v_as_973_, v_i_975_);
v___x_994_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__0));
v___x_995_ = lean_string_utf8_byte_size(v_a_988_);
v___x_996_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___closed__1);
v___x_997_ = lean_nat_dec_le(v___x_996_, v___x_995_);
if (v___x_997_ == 0)
{
goto v___jp_989_;
}
else
{
lean_object* v___x_998_; lean_object* v___x_999_; uint8_t v___x_1000_; 
v___x_998_ = lean_unsigned_to_nat(0u);
v___x_999_ = lean_nat_sub(v___x_995_, v___x_996_);
v___x_1000_ = lean_string_memcmp(v_a_988_, v___x_994_, v___x_999_, v___x_998_, v___x_996_);
lean_dec(v___x_999_);
if (v___x_1000_ == 0)
{
goto v___jp_989_;
}
else
{
lean_object* v___x_1001_; lean_object* v___x_1002_; 
lean_del_object(v___x_986_);
lean_inc(v_a_988_);
v___x_1001_ = lean_array_push(v_fst_983_, v_a_988_);
v___x_1002_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1002_, 0, v___x_1001_);
lean_ctor_set(v___x_1002_, 1, v_snd_984_);
v_a_978_ = v___x_1002_;
goto v___jp_977_;
}
}
v___jp_989_:
{
lean_object* v___x_990_; lean_object* v___x_992_; 
lean_inc(v_a_988_);
v___x_990_ = lean_array_push(v_snd_984_, v_a_988_);
if (v_isShared_987_ == 0)
{
lean_ctor_set(v___x_986_, 1, v___x_990_);
v___x_992_ = v___x_986_;
goto v_reusejp_991_;
}
else
{
lean_object* v_reuseFailAlloc_993_; 
v_reuseFailAlloc_993_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_993_, 0, v_fst_983_);
lean_ctor_set(v_reuseFailAlloc_993_, 1, v___x_990_);
v___x_992_ = v_reuseFailAlloc_993_;
goto v_reusejp_991_;
}
v_reusejp_991_:
{
v_a_978_ = v___x_992_;
goto v___jp_977_;
}
}
}
}
v___jp_977_:
{
size_t v___x_979_; size_t v___x_980_; 
v___x_979_ = ((size_t)1ULL);
v___x_980_ = lean_usize_add(v_i_975_, v___x_979_);
v_i_975_ = v___x_980_;
v_b_976_ = v_a_978_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1___boxed(lean_object* v_as_1004_, lean_object* v_sz_1005_, lean_object* v_i_1006_, lean_object* v_b_1007_){
_start:
{
size_t v_sz_boxed_1008_; size_t v_i_boxed_1009_; lean_object* v_res_1010_; 
v_sz_boxed_1008_ = lean_unbox_usize(v_sz_1005_);
lean_dec(v_sz_1005_);
v_i_boxed_1009_ = lean_unbox_usize(v_i_1006_);
lean_dec(v_i_1006_);
v_res_1010_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1(v_as_1004_, v_sz_boxed_1008_, v_i_boxed_1009_, v_b_1007_);
lean_dec_ref(v_as_1004_);
return v_res_1010_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2(lean_object* v_build_1011_, lean_object* v_as_1012_, size_t v_sz_1013_, size_t v_i_1014_, lean_object* v_b_1015_){
_start:
{
uint8_t v___x_1017_; 
v___x_1017_ = lean_usize_dec_lt(v_i_1014_, v_sz_1013_);
if (v___x_1017_ == 0)
{
lean_object* v___x_1018_; 
lean_dec_ref(v_build_1011_);
v___x_1018_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1018_, 0, v_b_1015_);
return v___x_1018_;
}
else
{
lean_object* v___x_1019_; lean_object* v_a_1020_; lean_object* v___x_1021_; lean_object* v___x_1022_; lean_object* v___x_1023_; 
v___x_1019_ = lean_box(0);
v_a_1020_ = lean_array_uget_borrowed(v_as_1012_, v_i_1014_);
lean_inc(v_a_1020_);
v___x_1021_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_fileOf(v_a_1020_);
lean_inc_ref(v_build_1011_);
v___x_1022_ = l_System_FilePath_join(v_build_1011_, v___x_1021_);
v___x_1023_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeFile(v___x_1022_);
lean_dec_ref(v___x_1022_);
if (lean_obj_tag(v___x_1023_) == 0)
{
size_t v___x_1024_; size_t v___x_1025_; 
lean_dec_ref_known(v___x_1023_, 1);
v___x_1024_ = ((size_t)1ULL);
v___x_1025_ = lean_usize_add(v_i_1014_, v___x_1024_);
v_i_1014_ = v___x_1025_;
v_b_1015_ = v___x_1019_;
goto _start;
}
else
{
lean_dec_ref(v_build_1011_);
return v___x_1023_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2___boxed(lean_object* v_build_1027_, lean_object* v_as_1028_, lean_object* v_sz_1029_, lean_object* v_i_1030_, lean_object* v_b_1031_, lean_object* v___y_1032_){
_start:
{
size_t v_sz_boxed_1033_; size_t v_i_boxed_1034_; lean_object* v_res_1035_; 
v_sz_boxed_1033_ = lean_unbox_usize(v_sz_1029_);
lean_dec(v_sz_1029_);
v_i_boxed_1034_ = lean_unbox_usize(v_i_1030_);
lean_dec(v_i_1030_);
v_res_1035_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2(v_build_1027_, v_as_1028_, v_sz_boxed_1033_, v_i_boxed_1034_, v_b_1031_);
lean_dec_ref(v_as_1028_);
return v_res_1035_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place(lean_object* v_entry_1038_, lean_object* v_build_1039_){
_start:
{
lean_object* v___x_1041_; 
lean_inc_ref(v_entry_1038_);
v___x_1041_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_readSums(v_entry_1038_);
if (lean_obj_tag(v___x_1041_) == 0)
{
lean_object* v_a_1042_; lean_object* v___x_1043_; size_t v_sz_1044_; size_t v___x_1045_; lean_object* v___x_1046_; lean_object* v_fst_1047_; lean_object* v_snd_1048_; lean_object* v___x_1049_; size_t v_sz_1050_; lean_object* v___x_1071_; 
v_a_1042_ = lean_ctor_get(v___x_1041_, 0);
lean_inc(v_a_1042_);
lean_dec_ref_known(v___x_1041_, 1);
v___x_1043_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___closed__0));
v_sz_1044_ = lean_array_size(v_a_1042_);
v___x_1045_ = ((size_t)0ULL);
v___x_1046_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__1(v_a_1042_, v_sz_1044_, v___x_1045_, v___x_1043_);
lean_dec(v_a_1042_);
v_fst_1047_ = lean_ctor_get(v___x_1046_, 0);
lean_inc(v_fst_1047_);
v_snd_1048_ = lean_ctor_get(v___x_1046_, 1);
lean_inc(v_snd_1048_);
lean_dec_ref(v___x_1046_);
v___x_1049_ = lean_box(0);
v_sz_1050_ = lean_array_size(v_fst_1047_);
lean_inc_ref(v_build_1039_);
v___x_1071_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2(v_build_1039_, v_fst_1047_, v_sz_1050_, v___x_1045_, v___x_1049_);
if (lean_obj_tag(v___x_1071_) == 0)
{
lean_object* v___x_1072_; 
lean_dec_ref_known(v___x_1071_, 1);
lean_inc_ref(v_entry_1038_);
lean_inc_ref(v_build_1039_);
v___x_1072_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0(v_build_1039_, v_entry_1038_, v_snd_1048_);
if (lean_obj_tag(v___x_1072_) == 0)
{
lean_object* v_a_1073_; lean_object* v___x_1074_; 
v_a_1073_ = lean_ctor_get(v___x_1072_, 0);
lean_inc(v_a_1073_);
lean_dec_ref_known(v___x_1072_, 1);
lean_inc(v_fst_1047_);
lean_inc_ref(v_build_1039_);
v___x_1074_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___lam__0(v_build_1039_, v_entry_1038_, v_fst_1047_);
if (lean_obj_tag(v___x_1074_) == 0)
{
uint8_t v___x_1075_; 
v___x_1075_ = lean_unbox(v_a_1073_);
lean_dec(v_a_1073_);
if (v___x_1075_ == 0)
{
lean_dec_ref_known(v___x_1074_, 1);
goto v___jp_1051_;
}
else
{
lean_object* v_a_1076_; lean_object* v___x_1078_; uint8_t v_isShared_1079_; uint8_t v_isSharedCheck_1084_; 
v_a_1076_ = lean_ctor_get(v___x_1074_, 0);
v_isSharedCheck_1084_ = !lean_is_exclusive(v___x_1074_);
if (v_isSharedCheck_1084_ == 0)
{
v___x_1078_ = v___x_1074_;
v_isShared_1079_ = v_isSharedCheck_1084_;
goto v_resetjp_1077_;
}
else
{
lean_inc(v_a_1076_);
lean_dec(v___x_1074_);
v___x_1078_ = lean_box(0);
v_isShared_1079_ = v_isSharedCheck_1084_;
goto v_resetjp_1077_;
}
v_resetjp_1077_:
{
uint8_t v___x_1080_; 
v___x_1080_ = lean_unbox(v_a_1076_);
if (v___x_1080_ == 1)
{
lean_object* v___x_1082_; 
lean_dec(v_fst_1047_);
lean_dec_ref(v_build_1039_);
if (v_isShared_1079_ == 0)
{
v___x_1082_ = v___x_1078_;
goto v_reusejp_1081_;
}
else
{
lean_object* v_reuseFailAlloc_1083_; 
v_reuseFailAlloc_1083_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1083_, 0, v_a_1076_);
v___x_1082_ = v_reuseFailAlloc_1083_;
goto v_reusejp_1081_;
}
v_reusejp_1081_:
{
return v___x_1082_;
}
}
else
{
lean_del_object(v___x_1078_);
lean_dec(v_a_1076_);
goto v___jp_1051_;
}
}
}
}
else
{
lean_dec_ref_known(v___x_1074_, 1);
lean_dec(v_a_1073_);
goto v___jp_1051_;
}
}
else
{
lean_dec_ref_known(v___x_1072_, 1);
lean_dec_ref(v_entry_1038_);
goto v___jp_1051_;
}
}
else
{
lean_object* v_a_1085_; lean_object* v___x_1087_; uint8_t v_isShared_1088_; uint8_t v_isSharedCheck_1092_; 
lean_dec(v_snd_1048_);
lean_dec(v_fst_1047_);
lean_dec_ref(v_build_1039_);
lean_dec_ref(v_entry_1038_);
v_a_1085_ = lean_ctor_get(v___x_1071_, 0);
v_isSharedCheck_1092_ = !lean_is_exclusive(v___x_1071_);
if (v_isSharedCheck_1092_ == 0)
{
v___x_1087_ = v___x_1071_;
v_isShared_1088_ = v_isSharedCheck_1092_;
goto v_resetjp_1086_;
}
else
{
lean_inc(v_a_1085_);
lean_dec(v___x_1071_);
v___x_1087_ = lean_box(0);
v_isShared_1088_ = v_isSharedCheck_1092_;
goto v_resetjp_1086_;
}
v_resetjp_1086_:
{
lean_object* v___x_1090_; 
if (v_isShared_1088_ == 0)
{
v___x_1090_ = v___x_1087_;
goto v_reusejp_1089_;
}
else
{
lean_object* v_reuseFailAlloc_1091_; 
v_reuseFailAlloc_1091_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1091_, 0, v_a_1085_);
v___x_1090_ = v_reuseFailAlloc_1091_;
goto v_reusejp_1089_;
}
v_reusejp_1089_:
{
return v___x_1090_;
}
}
}
v___jp_1051_:
{
uint8_t v___x_1052_; lean_object* v___x_1053_; 
v___x_1052_ = 0;
v___x_1053_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place_spec__2(v_build_1039_, v_fst_1047_, v_sz_1050_, v___x_1045_, v___x_1049_);
lean_dec(v_fst_1047_);
if (lean_obj_tag(v___x_1053_) == 0)
{
lean_object* v___x_1055_; uint8_t v_isShared_1056_; uint8_t v_isSharedCheck_1061_; 
v_isSharedCheck_1061_ = !lean_is_exclusive(v___x_1053_);
if (v_isSharedCheck_1061_ == 0)
{
lean_object* v_unused_1062_; 
v_unused_1062_ = lean_ctor_get(v___x_1053_, 0);
lean_dec(v_unused_1062_);
v___x_1055_ = v___x_1053_;
v_isShared_1056_ = v_isSharedCheck_1061_;
goto v_resetjp_1054_;
}
else
{
lean_dec(v___x_1053_);
v___x_1055_ = lean_box(0);
v_isShared_1056_ = v_isSharedCheck_1061_;
goto v_resetjp_1054_;
}
v_resetjp_1054_:
{
lean_object* v___x_1057_; lean_object* v___x_1059_; 
v___x_1057_ = lean_box(v___x_1052_);
if (v_isShared_1056_ == 0)
{
lean_ctor_set(v___x_1055_, 0, v___x_1057_);
v___x_1059_ = v___x_1055_;
goto v_reusejp_1058_;
}
else
{
lean_object* v_reuseFailAlloc_1060_; 
v_reuseFailAlloc_1060_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1060_, 0, v___x_1057_);
v___x_1059_ = v_reuseFailAlloc_1060_;
goto v_reusejp_1058_;
}
v_reusejp_1058_:
{
return v___x_1059_;
}
}
}
else
{
lean_object* v_a_1063_; lean_object* v___x_1065_; uint8_t v_isShared_1066_; uint8_t v_isSharedCheck_1070_; 
v_a_1063_ = lean_ctor_get(v___x_1053_, 0);
v_isSharedCheck_1070_ = !lean_is_exclusive(v___x_1053_);
if (v_isSharedCheck_1070_ == 0)
{
v___x_1065_ = v___x_1053_;
v_isShared_1066_ = v_isSharedCheck_1070_;
goto v_resetjp_1064_;
}
else
{
lean_inc(v_a_1063_);
lean_dec(v___x_1053_);
v___x_1065_ = lean_box(0);
v_isShared_1066_ = v_isSharedCheck_1070_;
goto v_resetjp_1064_;
}
v_resetjp_1064_:
{
lean_object* v___x_1068_; 
if (v_isShared_1066_ == 0)
{
v___x_1068_ = v___x_1065_;
goto v_reusejp_1067_;
}
else
{
lean_object* v_reuseFailAlloc_1069_; 
v_reuseFailAlloc_1069_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1069_, 0, v_a_1063_);
v___x_1068_ = v_reuseFailAlloc_1069_;
goto v_reusejp_1067_;
}
v_reusejp_1067_:
{
return v___x_1068_;
}
}
}
}
}
else
{
lean_object* v___x_1094_; uint8_t v_isShared_1095_; uint8_t v_isSharedCheck_1101_; 
lean_dec_ref(v_build_1039_);
lean_dec_ref(v_entry_1038_);
v_isSharedCheck_1101_ = !lean_is_exclusive(v___x_1041_);
if (v_isSharedCheck_1101_ == 0)
{
lean_object* v_unused_1102_; 
v_unused_1102_ = lean_ctor_get(v___x_1041_, 0);
lean_dec(v_unused_1102_);
v___x_1094_ = v___x_1041_;
v_isShared_1095_ = v_isSharedCheck_1101_;
goto v_resetjp_1093_;
}
else
{
lean_dec(v___x_1041_);
v___x_1094_ = lean_box(0);
v_isShared_1095_ = v_isSharedCheck_1101_;
goto v_resetjp_1093_;
}
v_resetjp_1093_:
{
uint8_t v___x_1096_; lean_object* v___x_1097_; lean_object* v___x_1099_; 
v___x_1096_ = 0;
v___x_1097_ = lean_box(v___x_1096_);
if (v_isShared_1095_ == 0)
{
lean_ctor_set_tag(v___x_1094_, 0);
lean_ctor_set(v___x_1094_, 0, v___x_1097_);
v___x_1099_ = v___x_1094_;
goto v_reusejp_1098_;
}
else
{
lean_object* v_reuseFailAlloc_1100_; 
v_reuseFailAlloc_1100_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1100_, 0, v___x_1097_);
v___x_1099_ = v_reuseFailAlloc_1100_;
goto v_reusejp_1098_;
}
v_reusejp_1098_:
{
return v___x_1099_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place___boxed(lean_object* v_entry_1103_, lean_object* v_build_1104_, lean_object* v_a_1105_){
_start:
{
lean_object* v_res_1106_; 
v_res_1106_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place(v_entry_1103_, v_build_1104_);
return v_res_1106_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0(lean_object* v_x_1107_){
_start:
{
uint8_t v___x_1109_; lean_object* v___x_1110_; lean_object* v___x_1111_; 
v___x_1109_ = 1;
v___x_1110_ = lean_box(v___x_1109_);
v___x_1111_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1111_, 0, v___x_1110_);
return v___x_1111_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0___boxed(lean_object* v_x_1112_, lean_object* v___y_1113_){
_start:
{
lean_object* v_res_1114_; 
v_res_1114_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___lam__0(v_x_1112_);
lean_dec_ref(v_x_1112_);
return v_res_1114_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0(lean_object* v_dir_1115_, lean_object* v_as_1116_, size_t v_sz_1117_, size_t v_i_1118_, lean_object* v_b_1119_){
_start:
{
lean_object* v_a_1122_; uint8_t v___x_1126_; 
v___x_1126_ = lean_usize_dec_lt(v_i_1118_, v_sz_1117_);
if (v___x_1126_ == 0)
{
lean_object* v___x_1127_; 
lean_dec_ref(v_dir_1115_);
v___x_1127_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1127_, 0, v_b_1119_);
return v___x_1127_;
}
else
{
lean_object* v_a_1128_; lean_object* v___x_1129_; 
v_a_1128_ = lean_array_uget_borrowed(v_as_1116_, v_i_1118_);
v___x_1129_ = lean_io_symlink_metadata(v_a_1128_);
if (lean_obj_tag(v___x_1129_) == 0)
{
lean_object* v_a_1130_; uint8_t v_type_1131_; uint8_t v___x_1132_; uint8_t v___x_1133_; 
v_a_1130_ = lean_ctor_get(v___x_1129_, 0);
lean_inc(v_a_1130_);
lean_dec_ref_known(v___x_1129_, 1);
v_type_1131_ = lean_ctor_get_uint8(v_a_1130_, sizeof(void*)*2 + 16);
lean_dec(v_a_1130_);
v___x_1132_ = 1;
v___x_1133_ = l_IO_FS_instBEqFileType_beq(v_type_1131_, v___x_1132_);
if (v___x_1133_ == 0)
{
v_a_1122_ = v_b_1119_;
goto v___jp_1121_;
}
else
{
lean_object* v___x_1134_; 
lean_inc(v_a_1128_);
lean_inc_ref(v_dir_1115_);
v___x_1134_ = lp_leanfran_x2dcpp_Leanfran_Embed_relativeTo(v_dir_1115_, v_a_1128_);
if (lean_obj_tag(v___x_1134_) == 1)
{
lean_object* v_val_1135_; lean_object* v___x_1136_; 
v_val_1135_ = lean_ctor_get(v___x_1134_, 0);
lean_inc(v_val_1135_);
lean_dec_ref_known(v___x_1134_, 1);
v___x_1136_ = lean_array_push(v_b_1119_, v_val_1135_);
v_a_1122_ = v___x_1136_;
goto v___jp_1121_;
}
else
{
lean_dec(v___x_1134_);
v_a_1122_ = v_b_1119_;
goto v___jp_1121_;
}
}
}
else
{
lean_object* v_a_1137_; lean_object* v___x_1139_; uint8_t v_isShared_1140_; uint8_t v_isSharedCheck_1144_; 
lean_dec_ref(v_b_1119_);
lean_dec_ref(v_dir_1115_);
v_a_1137_ = lean_ctor_get(v___x_1129_, 0);
v_isSharedCheck_1144_ = !lean_is_exclusive(v___x_1129_);
if (v_isSharedCheck_1144_ == 0)
{
v___x_1139_ = v___x_1129_;
v_isShared_1140_ = v_isSharedCheck_1144_;
goto v_resetjp_1138_;
}
else
{
lean_inc(v_a_1137_);
lean_dec(v___x_1129_);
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
v___jp_1121_:
{
size_t v___x_1123_; size_t v___x_1124_; 
v___x_1123_ = ((size_t)1ULL);
v___x_1124_ = lean_usize_add(v_i_1118_, v___x_1123_);
v_i_1118_ = v___x_1124_;
v_b_1119_ = v_a_1122_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0___boxed(lean_object* v_dir_1145_, lean_object* v_as_1146_, lean_object* v_sz_1147_, lean_object* v_i_1148_, lean_object* v_b_1149_, lean_object* v___y_1150_){
_start:
{
size_t v_sz_boxed_1151_; size_t v_i_boxed_1152_; lean_object* v_res_1153_; 
v_sz_boxed_1151_ = lean_unbox_usize(v_sz_1147_);
lean_dec(v_sz_1147_);
v_i_boxed_1152_ = lean_unbox_usize(v_i_1148_);
lean_dec(v_i_1148_);
v_res_1153_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0(v_dir_1145_, v_as_1146_, v_sz_boxed_1151_, v_i_boxed_1152_, v_b_1149_);
lean_dec_ref(v_as_1146_);
return v_res_1153_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder(lean_object* v_dir_1155_){
_start:
{
lean_object* v___f_1157_; lean_object* v___x_1158_; lean_object* v_files_1159_; lean_object* v___x_1160_; 
v___f_1157_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___closed__0));
v___x_1158_ = lean_unsigned_to_nat(0u);
v_files_1159_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__3));
lean_inc_ref(v_dir_1155_);
v___x_1160_ = l_System_FilePath_walkDir(v_dir_1155_, v___f_1157_);
if (lean_obj_tag(v___x_1160_) == 0)
{
lean_object* v_a_1161_; lean_object* v___x_1163_; uint8_t v_isShared_1164_; uint8_t v_isSharedCheck_1184_; 
v_a_1161_ = lean_ctor_get(v___x_1160_, 0);
v_isSharedCheck_1184_ = !lean_is_exclusive(v___x_1160_);
if (v_isSharedCheck_1184_ == 0)
{
v___x_1163_ = v___x_1160_;
v_isShared_1164_ = v_isSharedCheck_1184_;
goto v_resetjp_1162_;
}
else
{
lean_inc(v_a_1161_);
lean_dec(v___x_1160_);
v___x_1163_ = lean_box(0);
v_isShared_1164_ = v_isSharedCheck_1184_;
goto v_resetjp_1162_;
}
v_resetjp_1162_:
{
size_t v_sz_1165_; size_t v___x_1166_; lean_object* v___x_1167_; 
v_sz_1165_ = lean_array_size(v_a_1161_);
v___x_1166_ = ((size_t)0ULL);
v___x_1167_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder_spec__0(v_dir_1155_, v_a_1161_, v_sz_1165_, v___x_1166_, v_files_1159_);
lean_dec(v_a_1161_);
if (lean_obj_tag(v___x_1167_) == 0)
{
lean_object* v_a_1168_; lean_object* v___x_1169_; lean_object* v___y_1171_; lean_object* v___y_1172_; uint8_t v___x_1177_; 
v_a_1168_ = lean_ctor_get(v___x_1167_, 0);
lean_inc(v_a_1168_);
v___x_1169_ = lean_array_get_size(v_a_1168_);
v___x_1177_ = lean_nat_dec_eq(v___x_1169_, v___x_1158_);
if (v___x_1177_ == 0)
{
lean_object* v___x_1178_; lean_object* v___x_1179_; lean_object* v___y_1181_; uint8_t v___x_1183_; 
lean_dec_ref_known(v___x_1167_, 1);
v___x_1178_ = lean_unsigned_to_nat(1u);
v___x_1179_ = lean_nat_sub(v___x_1169_, v___x_1178_);
v___x_1183_ = lean_nat_dec_le(v___x_1158_, v___x_1179_);
if (v___x_1183_ == 0)
{
lean_inc(v___x_1179_);
v___y_1181_ = v___x_1179_;
goto v___jp_1180_;
}
else
{
v___y_1181_ = v___x_1158_;
goto v___jp_1180_;
}
v___jp_1180_:
{
uint8_t v___x_1182_; 
v___x_1182_ = lean_nat_dec_le(v___y_1181_, v___x_1179_);
if (v___x_1182_ == 0)
{
lean_dec(v___x_1179_);
lean_inc(v___y_1181_);
v___y_1171_ = v___y_1181_;
v___y_1172_ = v___y_1181_;
goto v___jp_1170_;
}
else
{
v___y_1171_ = v___y_1181_;
v___y_1172_ = v___x_1179_;
goto v___jp_1170_;
}
}
}
else
{
lean_dec(v_a_1168_);
lean_del_object(v___x_1163_);
return v___x_1167_;
}
v___jp_1170_:
{
lean_object* v___x_1173_; lean_object* v___x_1175_; 
v___x_1173_ = l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(v___x_1169_, v_a_1168_, v___y_1171_, v___y_1172_);
lean_dec(v___y_1172_);
if (v_isShared_1164_ == 0)
{
lean_ctor_set(v___x_1163_, 0, v___x_1173_);
v___x_1175_ = v___x_1163_;
goto v_reusejp_1174_;
}
else
{
lean_object* v_reuseFailAlloc_1176_; 
v_reuseFailAlloc_1176_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1176_, 0, v___x_1173_);
v___x_1175_ = v_reuseFailAlloc_1176_;
goto v_reusejp_1174_;
}
v_reusejp_1174_:
{
return v___x_1175_;
}
}
}
else
{
lean_del_object(v___x_1163_);
return v___x_1167_;
}
}
}
else
{
lean_object* v_a_1185_; lean_object* v___x_1187_; uint8_t v_isShared_1188_; uint8_t v_isSharedCheck_1192_; 
lean_dec_ref(v_dir_1155_);
v_a_1185_ = lean_ctor_get(v___x_1160_, 0);
v_isSharedCheck_1192_ = !lean_is_exclusive(v___x_1160_);
if (v_isSharedCheck_1192_ == 0)
{
v___x_1187_ = v___x_1160_;
v_isShared_1188_ = v_isSharedCheck_1192_;
goto v_resetjp_1186_;
}
else
{
lean_inc(v_a_1185_);
lean_dec(v___x_1160_);
v___x_1187_ = lean_box(0);
v_isShared_1188_ = v_isSharedCheck_1192_;
goto v_resetjp_1186_;
}
v_resetjp_1186_:
{
lean_object* v___x_1190_; 
if (v_isShared_1188_ == 0)
{
v___x_1190_ = v___x_1187_;
goto v_reusejp_1189_;
}
else
{
lean_object* v_reuseFailAlloc_1191_; 
v_reuseFailAlloc_1191_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1191_, 0, v_a_1185_);
v___x_1190_ = v_reuseFailAlloc_1191_;
goto v_reusejp_1189_;
}
v_reusejp_1189_:
{
return v___x_1190_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder___boxed(lean_object* v_dir_1193_, lean_object* v_a_1194_){
_start:
{
lean_object* v_res_1195_; 
v_res_1195_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder(v_dir_1193_);
return v_res_1195_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg(lean_object* v_path_1196_, lean_object* v_action_1197_){
_start:
{
uint8_t v___x_1199_; lean_object* v___x_1200_; 
v___x_1199_ = 4;
v___x_1200_ = lean_io_prim_handle_mk(v_path_1196_, v___x_1199_);
if (lean_obj_tag(v___x_1200_) == 0)
{
lean_object* v_a_1201_; uint8_t v___x_1202_; lean_object* v___x_1203_; 
v_a_1201_ = lean_ctor_get(v___x_1200_, 0);
lean_inc(v_a_1201_);
lean_dec_ref_known(v___x_1200_, 1);
v___x_1202_ = 1;
v___x_1203_ = lean_io_prim_handle_lock(v_a_1201_, v___x_1202_);
if (lean_obj_tag(v___x_1203_) == 0)
{
lean_object* v_r_1204_; 
lean_dec_ref_known(v___x_1203_, 1);
v_r_1204_ = lean_apply_1(v_action_1197_, lean_box(0));
if (lean_obj_tag(v_r_1204_) == 0)
{
lean_object* v_a_1205_; lean_object* v___x_1206_; 
v_a_1205_ = lean_ctor_get(v_r_1204_, 0);
lean_inc(v_a_1205_);
lean_dec_ref_known(v_r_1204_, 1);
v___x_1206_ = lean_io_prim_handle_unlock(v_a_1201_);
lean_dec(v_a_1201_);
if (lean_obj_tag(v___x_1206_) == 0)
{
lean_object* v___x_1208_; uint8_t v_isShared_1209_; uint8_t v_isSharedCheck_1213_; 
v_isSharedCheck_1213_ = !lean_is_exclusive(v___x_1206_);
if (v_isSharedCheck_1213_ == 0)
{
lean_object* v_unused_1214_; 
v_unused_1214_ = lean_ctor_get(v___x_1206_, 0);
lean_dec(v_unused_1214_);
v___x_1208_ = v___x_1206_;
v_isShared_1209_ = v_isSharedCheck_1213_;
goto v_resetjp_1207_;
}
else
{
lean_dec(v___x_1206_);
v___x_1208_ = lean_box(0);
v_isShared_1209_ = v_isSharedCheck_1213_;
goto v_resetjp_1207_;
}
v_resetjp_1207_:
{
lean_object* v___x_1211_; 
if (v_isShared_1209_ == 0)
{
lean_ctor_set(v___x_1208_, 0, v_a_1205_);
v___x_1211_ = v___x_1208_;
goto v_reusejp_1210_;
}
else
{
lean_object* v_reuseFailAlloc_1212_; 
v_reuseFailAlloc_1212_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1212_, 0, v_a_1205_);
v___x_1211_ = v_reuseFailAlloc_1212_;
goto v_reusejp_1210_;
}
v_reusejp_1210_:
{
return v___x_1211_;
}
}
}
else
{
lean_object* v_a_1215_; lean_object* v___x_1217_; uint8_t v_isShared_1218_; uint8_t v_isSharedCheck_1222_; 
lean_dec(v_a_1205_);
v_a_1215_ = lean_ctor_get(v___x_1206_, 0);
v_isSharedCheck_1222_ = !lean_is_exclusive(v___x_1206_);
if (v_isSharedCheck_1222_ == 0)
{
v___x_1217_ = v___x_1206_;
v_isShared_1218_ = v_isSharedCheck_1222_;
goto v_resetjp_1216_;
}
else
{
lean_inc(v_a_1215_);
lean_dec(v___x_1206_);
v___x_1217_ = lean_box(0);
v_isShared_1218_ = v_isSharedCheck_1222_;
goto v_resetjp_1216_;
}
v_resetjp_1216_:
{
lean_object* v___x_1220_; 
if (v_isShared_1218_ == 0)
{
v___x_1220_ = v___x_1217_;
goto v_reusejp_1219_;
}
else
{
lean_object* v_reuseFailAlloc_1221_; 
v_reuseFailAlloc_1221_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1221_, 0, v_a_1215_);
v___x_1220_ = v_reuseFailAlloc_1221_;
goto v_reusejp_1219_;
}
v_reusejp_1219_:
{
return v___x_1220_;
}
}
}
}
else
{
lean_object* v_a_1223_; lean_object* v___x_1224_; 
v_a_1223_ = lean_ctor_get(v_r_1204_, 0);
lean_inc(v_a_1223_);
lean_dec_ref_known(v_r_1204_, 1);
v___x_1224_ = lean_io_prim_handle_unlock(v_a_1201_);
lean_dec(v_a_1201_);
if (lean_obj_tag(v___x_1224_) == 0)
{
lean_object* v___x_1226_; uint8_t v_isShared_1227_; uint8_t v_isSharedCheck_1231_; 
v_isSharedCheck_1231_ = !lean_is_exclusive(v___x_1224_);
if (v_isSharedCheck_1231_ == 0)
{
lean_object* v_unused_1232_; 
v_unused_1232_ = lean_ctor_get(v___x_1224_, 0);
lean_dec(v_unused_1232_);
v___x_1226_ = v___x_1224_;
v_isShared_1227_ = v_isSharedCheck_1231_;
goto v_resetjp_1225_;
}
else
{
lean_dec(v___x_1224_);
v___x_1226_ = lean_box(0);
v_isShared_1227_ = v_isSharedCheck_1231_;
goto v_resetjp_1225_;
}
v_resetjp_1225_:
{
lean_object* v___x_1229_; 
if (v_isShared_1227_ == 0)
{
lean_ctor_set_tag(v___x_1226_, 1);
lean_ctor_set(v___x_1226_, 0, v_a_1223_);
v___x_1229_ = v___x_1226_;
goto v_reusejp_1228_;
}
else
{
lean_object* v_reuseFailAlloc_1230_; 
v_reuseFailAlloc_1230_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1230_, 0, v_a_1223_);
v___x_1229_ = v_reuseFailAlloc_1230_;
goto v_reusejp_1228_;
}
v_reusejp_1228_:
{
return v___x_1229_;
}
}
}
else
{
lean_object* v_a_1233_; lean_object* v___x_1235_; uint8_t v_isShared_1236_; uint8_t v_isSharedCheck_1240_; 
lean_dec(v_a_1223_);
v_a_1233_ = lean_ctor_get(v___x_1224_, 0);
v_isSharedCheck_1240_ = !lean_is_exclusive(v___x_1224_);
if (v_isSharedCheck_1240_ == 0)
{
v___x_1235_ = v___x_1224_;
v_isShared_1236_ = v_isSharedCheck_1240_;
goto v_resetjp_1234_;
}
else
{
lean_inc(v_a_1233_);
lean_dec(v___x_1224_);
v___x_1235_ = lean_box(0);
v_isShared_1236_ = v_isSharedCheck_1240_;
goto v_resetjp_1234_;
}
v_resetjp_1234_:
{
lean_object* v___x_1238_; 
if (v_isShared_1236_ == 0)
{
v___x_1238_ = v___x_1235_;
goto v_reusejp_1237_;
}
else
{
lean_object* v_reuseFailAlloc_1239_; 
v_reuseFailAlloc_1239_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1239_, 0, v_a_1233_);
v___x_1238_ = v_reuseFailAlloc_1239_;
goto v_reusejp_1237_;
}
v_reusejp_1237_:
{
return v___x_1238_;
}
}
}
}
}
else
{
lean_object* v_a_1241_; lean_object* v___x_1243_; uint8_t v_isShared_1244_; uint8_t v_isSharedCheck_1248_; 
lean_dec(v_a_1201_);
lean_dec_ref(v_action_1197_);
v_a_1241_ = lean_ctor_get(v___x_1203_, 0);
v_isSharedCheck_1248_ = !lean_is_exclusive(v___x_1203_);
if (v_isSharedCheck_1248_ == 0)
{
v___x_1243_ = v___x_1203_;
v_isShared_1244_ = v_isSharedCheck_1248_;
goto v_resetjp_1242_;
}
else
{
lean_inc(v_a_1241_);
lean_dec(v___x_1203_);
v___x_1243_ = lean_box(0);
v_isShared_1244_ = v_isSharedCheck_1248_;
goto v_resetjp_1242_;
}
v_resetjp_1242_:
{
lean_object* v___x_1246_; 
if (v_isShared_1244_ == 0)
{
v___x_1246_ = v___x_1243_;
goto v_reusejp_1245_;
}
else
{
lean_object* v_reuseFailAlloc_1247_; 
v_reuseFailAlloc_1247_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1247_, 0, v_a_1241_);
v___x_1246_ = v_reuseFailAlloc_1247_;
goto v_reusejp_1245_;
}
v_reusejp_1245_:
{
return v___x_1246_;
}
}
}
}
else
{
lean_object* v_a_1249_; lean_object* v___x_1251_; uint8_t v_isShared_1252_; uint8_t v_isSharedCheck_1256_; 
lean_dec_ref(v_action_1197_);
v_a_1249_ = lean_ctor_get(v___x_1200_, 0);
v_isSharedCheck_1256_ = !lean_is_exclusive(v___x_1200_);
if (v_isSharedCheck_1256_ == 0)
{
v___x_1251_ = v___x_1200_;
v_isShared_1252_ = v_isSharedCheck_1256_;
goto v_resetjp_1250_;
}
else
{
lean_inc(v_a_1249_);
lean_dec(v___x_1200_);
v___x_1251_ = lean_box(0);
v_isShared_1252_ = v_isSharedCheck_1256_;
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
lean_object* v_reuseFailAlloc_1255_; 
v_reuseFailAlloc_1255_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1255_, 0, v_a_1249_);
v___x_1254_ = v_reuseFailAlloc_1255_;
goto v_reusejp_1253_;
}
v_reusejp_1253_:
{
return v___x_1254_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg___boxed(lean_object* v_path_1257_, lean_object* v_action_1258_, lean_object* v_a_1259_){
_start:
{
lean_object* v_res_1260_; 
v_res_1260_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg(v_path_1257_, v_action_1258_);
lean_dec_ref(v_path_1257_);
return v_res_1260_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock(lean_object* v_00_u03b1_1261_, lean_object* v_path_1262_, lean_object* v_action_1263_){
_start:
{
lean_object* v___x_1265_; 
v___x_1265_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg(v_path_1262_, v_action_1263_);
return v___x_1265_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___boxed(lean_object* v_00_u03b1_1266_, lean_object* v_path_1267_, lean_object* v_action_1268_, lean_object* v_a_1269_){
_start:
{
lean_object* v_res_1270_; 
v_res_1270_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock(v_00_u03b1_1266_, v_path_1267_, v_action_1268_);
lean_dec_ref(v_path_1267_);
return v_res_1270_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1(size_t v_sz_1272_, size_t v_i_1273_, lean_object* v_bs_1274_){
_start:
{
uint8_t v___x_1275_; 
v___x_1275_ = lean_usize_dec_lt(v_i_1273_, v_sz_1272_);
if (v___x_1275_ == 0)
{
return v_bs_1274_;
}
else
{
lean_object* v_v_1276_; lean_object* v_path_1277_; lean_object* v___x_1278_; lean_object* v_bs_x27_1279_; lean_object* v___x_1280_; lean_object* v___x_1281_; lean_object* v___x_1282_; lean_object* v___x_1283_; size_t v___x_1284_; size_t v___x_1285_; lean_object* v___x_1286_; 
v_v_1276_ = lean_array_uget_borrowed(v_bs_1274_, v_i_1273_);
v_path_1277_ = lean_ctor_get(v_v_1276_, 0);
lean_inc_ref(v_path_1277_);
v___x_1278_ = lean_unsigned_to_nat(0u);
v_bs_x27_1279_ = lean_array_uset(v_bs_1274_, v_i_1273_, v___x_1278_);
v___x_1280_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___closed__0));
v___x_1281_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_moduleName(v_path_1277_);
v___x_1282_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_1281_, v___x_1275_);
v___x_1283_ = lean_string_append(v___x_1280_, v___x_1282_);
lean_dec_ref(v___x_1282_);
v___x_1284_ = ((size_t)1ULL);
v___x_1285_ = lean_usize_add(v_i_1273_, v___x_1284_);
v___x_1286_ = lean_array_uset(v_bs_x27_1279_, v_i_1273_, v___x_1283_);
v_i_1273_ = v___x_1285_;
v_bs_1274_ = v___x_1286_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1___boxed(lean_object* v_sz_1288_, lean_object* v_i_1289_, lean_object* v_bs_1290_){
_start:
{
size_t v_sz_boxed_1291_; size_t v_i_boxed_1292_; lean_object* v_res_1293_; 
v_sz_boxed_1291_ = lean_unbox_usize(v_sz_1288_);
lean_dec(v_sz_1288_);
v_i_boxed_1292_ = lean_unbox_usize(v_i_1289_);
lean_dec(v_i_1289_);
v_res_1293_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1(v_sz_boxed_1291_, v_i_boxed_1292_, v_bs_1290_);
return v_res_1293_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0(lean_object* v_stage_1294_, lean_object* v_as_1295_, size_t v_sz_1296_, size_t v_i_1297_, lean_object* v_b_1298_){
_start:
{
uint8_t v___x_1300_; 
v___x_1300_ = lean_usize_dec_lt(v_i_1297_, v_sz_1296_);
if (v___x_1300_ == 0)
{
lean_object* v___x_1301_; 
lean_dec_ref(v_stage_1294_);
v___x_1301_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1301_, 0, v_b_1298_);
return v___x_1301_;
}
else
{
lean_object* v_a_1302_; lean_object* v_path_1303_; lean_object* v_text_1304_; lean_object* v___x_1305_; lean_object* v___x_1306_; lean_object* v___x_1307_; 
v_a_1302_ = lean_array_uget_borrowed(v_as_1295_, v_i_1297_);
v_path_1303_ = lean_ctor_get(v_a_1302_, 0);
v_text_1304_ = lean_ctor_get(v_a_1302_, 1);
v___x_1305_ = lean_box(0);
lean_inc_ref(v_path_1303_);
lean_inc_ref(v_stage_1294_);
v___x_1306_ = l_System_FilePath_join(v_stage_1294_, v_path_1303_);
lean_inc_ref(v_text_1304_);
v___x_1307_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1306_, v_text_1304_);
if (lean_obj_tag(v___x_1307_) == 0)
{
size_t v___x_1308_; size_t v___x_1309_; 
lean_dec_ref_known(v___x_1307_, 1);
v___x_1308_ = ((size_t)1ULL);
v___x_1309_ = lean_usize_add(v_i_1297_, v___x_1308_);
v_i_1297_ = v___x_1309_;
v_b_1298_ = v___x_1305_;
goto _start;
}
else
{
lean_object* v_a_1311_; lean_object* v___x_1313_; uint8_t v_isShared_1314_; uint8_t v_isSharedCheck_1318_; 
lean_dec_ref(v_stage_1294_);
v_a_1311_ = lean_ctor_get(v___x_1307_, 0);
v_isSharedCheck_1318_ = !lean_is_exclusive(v___x_1307_);
if (v_isSharedCheck_1318_ == 0)
{
v___x_1313_ = v___x_1307_;
v_isShared_1314_ = v_isSharedCheck_1318_;
goto v_resetjp_1312_;
}
else
{
lean_inc(v_a_1311_);
lean_dec(v___x_1307_);
v___x_1313_ = lean_box(0);
v_isShared_1314_ = v_isSharedCheck_1318_;
goto v_resetjp_1312_;
}
v_resetjp_1312_:
{
lean_object* v___x_1316_; 
if (v_isShared_1314_ == 0)
{
v___x_1316_ = v___x_1313_;
goto v_reusejp_1315_;
}
else
{
lean_object* v_reuseFailAlloc_1317_; 
v_reuseFailAlloc_1317_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1317_, 0, v_a_1311_);
v___x_1316_ = v_reuseFailAlloc_1317_;
goto v_reusejp_1315_;
}
v_reusejp_1315_:
{
return v___x_1316_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0___boxed(lean_object* v_stage_1319_, lean_object* v_as_1320_, lean_object* v_sz_1321_, lean_object* v_i_1322_, lean_object* v_b_1323_, lean_object* v___y_1324_){
_start:
{
size_t v_sz_boxed_1325_; size_t v_i_boxed_1326_; lean_object* v_res_1327_; 
v_sz_boxed_1325_ = lean_unbox_usize(v_sz_1321_);
lean_dec(v_sz_1321_);
v_i_boxed_1326_ = lean_unbox_usize(v_i_1322_);
lean_dec(v_i_1322_);
v_res_1327_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0(v_stage_1319_, v_as_1320_, v_sz_boxed_1325_, v_i_boxed_1326_, v_b_1323_);
lean_dec_ref(v_as_1320_);
return v_res_1327_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3(void){
_start:
{
lean_object* v___x_1331_; lean_object* v___x_1332_; lean_object* v___x_1333_; 
v___x_1331_ = l_Lean_versionString;
v___x_1332_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__2));
v___x_1333_ = lean_string_append(v___x_1332_, v___x_1331_);
return v___x_1333_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4(void){
_start:
{
lean_object* v___x_1334_; lean_object* v___x_1335_; lean_object* v___x_1336_; 
v___x_1334_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2));
v___x_1335_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__3);
v___x_1336_ = lean_string_append(v___x_1335_, v___x_1334_);
return v___x_1336_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0(lean_object* v_entry_1360_, lean_object* v_ctx_1361_, lean_object* v_files_1362_){
_start:
{
lean_object* v___x_1364_; lean_object* v_a_1365_; lean_object* v___x_1367_; uint8_t v_isShared_1368_; uint8_t v_isSharedCheck_1495_; 
lean_inc_ref(v_entry_1360_);
v___x_1364_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_valid(v_entry_1360_);
v_a_1365_ = lean_ctor_get(v___x_1364_, 0);
v_isSharedCheck_1495_ = !lean_is_exclusive(v___x_1364_);
if (v_isSharedCheck_1495_ == 0)
{
v___x_1367_ = v___x_1364_;
v_isShared_1368_ = v_isSharedCheck_1495_;
goto v_resetjp_1366_;
}
else
{
lean_inc(v_a_1365_);
lean_dec(v___x_1364_);
v___x_1367_ = lean_box(0);
v_isShared_1368_ = v_isSharedCheck_1495_;
goto v_resetjp_1366_;
}
v_resetjp_1366_:
{
uint8_t v___x_1369_; uint8_t v___x_1370_; 
v___x_1369_ = 1;
v___x_1370_ = lean_unbox(v_a_1365_);
if (v___x_1370_ == 0)
{
lean_object* v___x_1371_; lean_object* v_stage_1372_; lean_object* v_a_1374_; lean_object* v_a_1394_; lean_object* v___x_1412_; 
lean_del_object(v___x_1367_);
v___x_1371_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__0));
lean_inc_ref(v_entry_1360_);
v_stage_1372_ = l_System_FilePath_addExtension(v_entry_1360_, v___x_1371_);
v___x_1412_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(v_stage_1372_);
if (lean_obj_tag(v___x_1412_) == 0)
{
lean_object* v___x_1413_; 
lean_dec_ref_known(v___x_1412_, 1);
lean_inc_ref(v_stage_1372_);
v___x_1413_ = l_IO_FS_createDirAll(v_stage_1372_);
if (lean_obj_tag(v___x_1413_) == 0)
{
lean_object* v___x_1414_; lean_object* v___x_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; 
lean_dec_ref_known(v___x_1413_, 1);
v___x_1414_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__1));
lean_inc_ref(v_stage_1372_);
v___x_1415_ = l_System_FilePath_join(v_stage_1372_, v___x_1414_);
v___x_1416_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__2));
v___x_1417_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__4);
v___x_1418_ = l_IO_FS_writeFile(v___x_1415_, v___x_1417_);
lean_dec_ref(v___x_1415_);
if (lean_obj_tag(v___x_1418_) == 0)
{
lean_object* v_lake_1419_; lean_object* v_lakefile_1420_; lean_object* v___x_1421_; lean_object* v___x_1422_; lean_object* v___x_1423_; 
lean_dec_ref_known(v___x_1418_, 1);
v_lake_1419_ = lean_ctor_get(v_ctx_1361_, 6);
v_lakefile_1420_ = lean_ctor_get(v_ctx_1361_, 9);
v___x_1421_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__5));
lean_inc_ref(v_stage_1372_);
v___x_1422_ = l_System_FilePath_join(v_stage_1372_, v___x_1421_);
v___x_1423_ = l_IO_FS_writeFile(v___x_1422_, v_lakefile_1420_);
lean_dec_ref(v___x_1422_);
if (lean_obj_tag(v___x_1423_) == 0)
{
lean_object* v___x_1424_; size_t v_sz_1425_; size_t v___x_1426_; lean_object* v___x_1427_; 
lean_dec_ref_known(v___x_1423_, 1);
v___x_1424_ = lean_box(0);
v_sz_1425_ = lean_array_size(v_files_1362_);
v___x_1426_ = ((size_t)0ULL);
lean_inc_ref(v_stage_1372_);
v___x_1427_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__0(v_stage_1372_, v_files_1362_, v_sz_1425_, v___x_1426_, v___x_1424_);
if (lean_obj_tag(v___x_1427_) == 0)
{
lean_object* v___x_1429_; uint8_t v_isShared_1430_; uint8_t v_isSharedCheck_1477_; 
v_isSharedCheck_1477_ = !lean_is_exclusive(v___x_1427_);
if (v_isSharedCheck_1477_ == 0)
{
lean_object* v_unused_1478_; 
v_unused_1478_ = lean_ctor_get(v___x_1427_, 0);
lean_dec(v_unused_1478_);
v___x_1429_ = v___x_1427_;
v_isShared_1430_ = v_isSharedCheck_1477_;
goto v_resetjp_1428_;
}
else
{
lean_dec(v___x_1427_);
v___x_1429_ = lean_box(0);
v_isShared_1430_ = v_isSharedCheck_1477_;
goto v_resetjp_1428_;
}
v_resetjp_1428_:
{
lean_object* v___x_1431_; lean_object* v___x_1432_; lean_object* v___x_1433_; lean_object* v___x_1434_; lean_object* v___x_1435_; lean_object* v___x_1437_; 
v___x_1431_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0));
v___x_1432_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7));
v___x_1433_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__8));
v___x_1434_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build_spec__1(v_sz_1425_, v___x_1426_, v_files_1362_);
v___x_1435_ = l_Array_append___redArg(v___x_1433_, v___x_1434_);
lean_dec_ref(v___x_1434_);
lean_inc_ref(v_stage_1372_);
if (v_isShared_1430_ == 0)
{
lean_ctor_set_tag(v___x_1429_, 1);
lean_ctor_set(v___x_1429_, 0, v_stage_1372_);
v___x_1437_ = v___x_1429_;
goto v_reusejp_1436_;
}
else
{
lean_object* v_reuseFailAlloc_1476_; 
v_reuseFailAlloc_1476_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1476_, 0, v_stage_1372_);
v___x_1437_ = v_reuseFailAlloc_1476_;
goto v_reusejp_1436_;
}
v_reusejp_1436_:
{
lean_object* v___x_1438_; lean_object* v___x_1439_; uint8_t v___x_1440_; lean_object* v___x_1441_; lean_object* v___x_1442_; 
v___x_1438_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__13));
lean_inc_ref(v_lake_1419_);
v___x_1439_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_1439_, 0, v___x_1431_);
lean_ctor_set(v___x_1439_, 1, v_lake_1419_);
lean_ctor_set(v___x_1439_, 2, v___x_1435_);
lean_ctor_set(v___x_1439_, 3, v___x_1437_);
lean_ctor_set(v___x_1439_, 4, v___x_1438_);
lean_ctor_set_uint8(v___x_1439_, sizeof(void*)*5, v___x_1369_);
v___x_1440_ = lean_unbox(v_a_1365_);
lean_ctor_set_uint8(v___x_1439_, sizeof(void*)*5 + 1, v___x_1440_);
v___x_1441_ = lean_box(0);
v___x_1442_ = l_IO_Process_output(v___x_1439_, v___x_1441_);
if (lean_obj_tag(v___x_1442_) == 0)
{
lean_object* v_a_1443_; lean_object* v___x_1445_; uint8_t v_isShared_1446_; uint8_t v_isSharedCheck_1474_; 
v_a_1443_ = lean_ctor_get(v___x_1442_, 0);
v_isSharedCheck_1474_ = !lean_is_exclusive(v___x_1442_);
if (v_isSharedCheck_1474_ == 0)
{
v___x_1445_ = v___x_1442_;
v_isShared_1446_ = v_isSharedCheck_1474_;
goto v_resetjp_1444_;
}
else
{
lean_inc(v_a_1443_);
lean_dec(v___x_1442_);
v___x_1445_ = lean_box(0);
v_isShared_1446_ = v_isSharedCheck_1474_;
goto v_resetjp_1444_;
}
v_resetjp_1444_:
{
uint32_t v_exitCode_1447_; uint32_t v___x_1448_; uint8_t v___x_1449_; 
v_exitCode_1447_ = lean_ctor_get_uint32(v_a_1443_, sizeof(void*)*2);
lean_dec(v_a_1443_);
v___x_1448_ = 0;
v___x_1449_ = lean_uint32_dec_eq(v_exitCode_1447_, v___x_1448_);
if (v___x_1449_ == 0)
{
lean_object* v___x_1451_; 
lean_dec_ref(v_entry_1360_);
if (v_isShared_1446_ == 0)
{
lean_ctor_set(v___x_1445_, 0, v_a_1365_);
v___x_1451_ = v___x_1445_;
goto v_reusejp_1450_;
}
else
{
lean_object* v_reuseFailAlloc_1452_; 
v_reuseFailAlloc_1452_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1452_, 0, v_a_1365_);
v___x_1451_ = v_reuseFailAlloc_1452_;
goto v_reusejp_1450_;
}
v_reusejp_1450_:
{
v_a_1374_ = v___x_1451_;
goto v___jp_1373_;
}
}
else
{
lean_object* v___x_1453_; lean_object* v___x_1454_; lean_object* v___x_1455_; lean_object* v___x_1456_; 
lean_del_object(v___x_1445_);
lean_dec(v_a_1365_);
v___x_1453_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0));
lean_inc_ref(v_stage_1372_);
v___x_1454_ = l_System_FilePath_join(v_stage_1372_, v___x_1453_);
v___x_1455_ = l_System_FilePath_join(v___x_1454_, v___x_1432_);
lean_inc_ref(v___x_1455_);
v___x_1456_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_filesUnder(v___x_1455_);
if (lean_obj_tag(v___x_1456_) == 0)
{
lean_object* v_a_1457_; lean_object* v___x_1458_; 
v_a_1457_ = lean_ctor_get(v___x_1456_, 0);
lean_inc(v_a_1457_);
lean_dec_ref_known(v___x_1456_, 1);
lean_inc_ref(v___x_1455_);
v___x_1458_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums(v___x_1455_, v_a_1457_);
lean_dec(v_a_1457_);
if (lean_obj_tag(v___x_1458_) == 0)
{
lean_object* v_a_1459_; lean_object* v___x_1460_; lean_object* v___x_1461_; lean_object* v___x_1462_; lean_object* v___x_1463_; lean_object* v___x_1464_; lean_object* v___x_1465_; 
v_a_1459_ = lean_ctor_get(v___x_1458_, 0);
lean_inc(v_a_1459_);
lean_dec_ref_known(v___x_1458_, 1);
v___x_1460_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sumsName___closed__0));
lean_inc_ref(v___x_1455_);
v___x_1461_ = l_System_FilePath_join(v___x_1455_, v___x_1460_);
v___x_1462_ = lean_array_to_list(v_a_1459_);
v___x_1463_ = l_String_intercalate(v___x_1416_, v___x_1462_);
v___x_1464_ = lean_string_append(v___x_1463_, v___x_1416_);
v___x_1465_ = l_IO_FS_writeFile(v___x_1461_, v___x_1464_);
lean_dec_ref(v___x_1464_);
lean_dec_ref(v___x_1461_);
if (lean_obj_tag(v___x_1465_) == 0)
{
lean_object* v___x_1466_; 
lean_dec_ref_known(v___x_1465_, 1);
v___x_1466_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(v_entry_1360_);
if (lean_obj_tag(v___x_1466_) == 0)
{
lean_object* v___x_1467_; 
lean_dec_ref_known(v___x_1466_, 1);
v___x_1467_ = lean_io_rename(v___x_1455_, v_entry_1360_);
lean_dec_ref(v_entry_1360_);
lean_dec_ref(v___x_1455_);
if (lean_obj_tag(v___x_1467_) == 0)
{
lean_object* v___x_1468_; 
lean_dec_ref_known(v___x_1467_, 1);
v___x_1468_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__14));
v_a_1374_ = v___x_1468_;
goto v___jp_1373_;
}
else
{
lean_object* v_a_1469_; 
v_a_1469_ = lean_ctor_get(v___x_1467_, 0);
lean_inc(v_a_1469_);
lean_dec_ref_known(v___x_1467_, 1);
v_a_1394_ = v_a_1469_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1470_; 
lean_dec_ref(v___x_1455_);
lean_dec_ref(v_entry_1360_);
v_a_1470_ = lean_ctor_get(v___x_1466_, 0);
lean_inc(v_a_1470_);
lean_dec_ref_known(v___x_1466_, 1);
v_a_1394_ = v_a_1470_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1471_; 
lean_dec_ref(v___x_1455_);
lean_dec_ref(v_entry_1360_);
v_a_1471_ = lean_ctor_get(v___x_1465_, 0);
lean_inc(v_a_1471_);
lean_dec_ref_known(v___x_1465_, 1);
v_a_1394_ = v_a_1471_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1472_; 
lean_dec_ref(v___x_1455_);
lean_dec_ref(v_entry_1360_);
v_a_1472_ = lean_ctor_get(v___x_1458_, 0);
lean_inc(v_a_1472_);
lean_dec_ref_known(v___x_1458_, 1);
v_a_1394_ = v_a_1472_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1473_; 
lean_dec_ref(v___x_1455_);
lean_dec_ref(v_entry_1360_);
v_a_1473_ = lean_ctor_get(v___x_1456_, 0);
lean_inc(v_a_1473_);
lean_dec_ref_known(v___x_1456_, 1);
v_a_1394_ = v_a_1473_;
goto v___jp_1393_;
}
}
}
}
else
{
lean_object* v_a_1475_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_entry_1360_);
v_a_1475_ = lean_ctor_get(v___x_1442_, 0);
lean_inc(v_a_1475_);
lean_dec_ref_known(v___x_1442_, 1);
v_a_1394_ = v_a_1475_;
goto v___jp_1393_;
}
}
}
}
else
{
lean_object* v_a_1479_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v_a_1479_ = lean_ctor_get(v___x_1427_, 0);
lean_inc(v_a_1479_);
lean_dec_ref_known(v___x_1427_, 1);
v_a_1394_ = v_a_1479_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1480_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v_a_1480_ = lean_ctor_get(v___x_1423_, 0);
lean_inc(v_a_1480_);
lean_dec_ref_known(v___x_1423_, 1);
v_a_1394_ = v_a_1480_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1481_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v_a_1481_ = lean_ctor_get(v___x_1418_, 0);
lean_inc(v_a_1481_);
lean_dec_ref_known(v___x_1418_, 1);
v_a_1394_ = v_a_1481_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1482_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v_a_1482_ = lean_ctor_get(v___x_1413_, 0);
lean_inc(v_a_1482_);
lean_dec_ref_known(v___x_1413_, 1);
v_a_1394_ = v_a_1482_;
goto v___jp_1393_;
}
}
else
{
lean_object* v_a_1483_; lean_object* v___x_1485_; uint8_t v_isShared_1486_; uint8_t v_isSharedCheck_1490_; 
lean_dec_ref(v_stage_1372_);
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v_a_1483_ = lean_ctor_get(v___x_1412_, 0);
v_isSharedCheck_1490_ = !lean_is_exclusive(v___x_1412_);
if (v_isSharedCheck_1490_ == 0)
{
v___x_1485_ = v___x_1412_;
v_isShared_1486_ = v_isSharedCheck_1490_;
goto v_resetjp_1484_;
}
else
{
lean_inc(v_a_1483_);
lean_dec(v___x_1412_);
v___x_1485_ = lean_box(0);
v_isShared_1486_ = v_isSharedCheck_1490_;
goto v_resetjp_1484_;
}
v_resetjp_1484_:
{
lean_object* v___x_1488_; 
if (v_isShared_1486_ == 0)
{
v___x_1488_ = v___x_1485_;
goto v_reusejp_1487_;
}
else
{
lean_object* v_reuseFailAlloc_1489_; 
v_reuseFailAlloc_1489_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1489_, 0, v_a_1483_);
v___x_1488_ = v_reuseFailAlloc_1489_;
goto v_reusejp_1487_;
}
v_reusejp_1487_:
{
return v___x_1488_;
}
}
}
v___jp_1373_:
{
lean_object* v___x_1375_; 
v___x_1375_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(v_stage_1372_);
lean_dec_ref(v_stage_1372_);
if (lean_obj_tag(v___x_1375_) == 0)
{
lean_object* v___x_1377_; uint8_t v_isShared_1378_; uint8_t v_isSharedCheck_1383_; 
v_isSharedCheck_1383_ = !lean_is_exclusive(v___x_1375_);
if (v_isSharedCheck_1383_ == 0)
{
lean_object* v_unused_1384_; 
v_unused_1384_ = lean_ctor_get(v___x_1375_, 0);
lean_dec(v_unused_1384_);
v___x_1377_ = v___x_1375_;
v_isShared_1378_ = v_isSharedCheck_1383_;
goto v_resetjp_1376_;
}
else
{
lean_dec(v___x_1375_);
v___x_1377_ = lean_box(0);
v_isShared_1378_ = v_isSharedCheck_1383_;
goto v_resetjp_1376_;
}
v_resetjp_1376_:
{
lean_object* v_a_1379_; lean_object* v___x_1381_; 
v_a_1379_ = lean_ctor_get(v_a_1374_, 0);
lean_inc(v_a_1379_);
lean_dec_ref(v_a_1374_);
if (v_isShared_1378_ == 0)
{
lean_ctor_set(v___x_1377_, 0, v_a_1379_);
v___x_1381_ = v___x_1377_;
goto v_reusejp_1380_;
}
else
{
lean_object* v_reuseFailAlloc_1382_; 
v_reuseFailAlloc_1382_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1382_, 0, v_a_1379_);
v___x_1381_ = v_reuseFailAlloc_1382_;
goto v_reusejp_1380_;
}
v_reusejp_1380_:
{
return v___x_1381_;
}
}
}
else
{
lean_object* v_a_1385_; lean_object* v___x_1387_; uint8_t v_isShared_1388_; uint8_t v_isSharedCheck_1392_; 
lean_dec_ref(v_a_1374_);
v_a_1385_ = lean_ctor_get(v___x_1375_, 0);
v_isSharedCheck_1392_ = !lean_is_exclusive(v___x_1375_);
if (v_isSharedCheck_1392_ == 0)
{
v___x_1387_ = v___x_1375_;
v_isShared_1388_ = v_isSharedCheck_1392_;
goto v_resetjp_1386_;
}
else
{
lean_inc(v_a_1385_);
lean_dec(v___x_1375_);
v___x_1387_ = lean_box(0);
v_isShared_1388_ = v_isSharedCheck_1392_;
goto v_resetjp_1386_;
}
v_resetjp_1386_:
{
lean_object* v___x_1390_; 
if (v_isShared_1388_ == 0)
{
v___x_1390_ = v___x_1387_;
goto v_reusejp_1389_;
}
else
{
lean_object* v_reuseFailAlloc_1391_; 
v_reuseFailAlloc_1391_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1391_, 0, v_a_1385_);
v___x_1390_ = v_reuseFailAlloc_1391_;
goto v_reusejp_1389_;
}
v_reusejp_1389_:
{
return v___x_1390_;
}
}
}
}
v___jp_1393_:
{
lean_object* v___x_1395_; 
v___x_1395_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_removeTree(v_stage_1372_);
lean_dec_ref(v_stage_1372_);
if (lean_obj_tag(v___x_1395_) == 0)
{
lean_object* v___x_1397_; uint8_t v_isShared_1398_; uint8_t v_isSharedCheck_1402_; 
v_isSharedCheck_1402_ = !lean_is_exclusive(v___x_1395_);
if (v_isSharedCheck_1402_ == 0)
{
lean_object* v_unused_1403_; 
v_unused_1403_ = lean_ctor_get(v___x_1395_, 0);
lean_dec(v_unused_1403_);
v___x_1397_ = v___x_1395_;
v_isShared_1398_ = v_isSharedCheck_1402_;
goto v_resetjp_1396_;
}
else
{
lean_dec(v___x_1395_);
v___x_1397_ = lean_box(0);
v_isShared_1398_ = v_isSharedCheck_1402_;
goto v_resetjp_1396_;
}
v_resetjp_1396_:
{
lean_object* v___x_1400_; 
if (v_isShared_1398_ == 0)
{
lean_ctor_set_tag(v___x_1397_, 1);
lean_ctor_set(v___x_1397_, 0, v_a_1394_);
v___x_1400_ = v___x_1397_;
goto v_reusejp_1399_;
}
else
{
lean_object* v_reuseFailAlloc_1401_; 
v_reuseFailAlloc_1401_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1401_, 0, v_a_1394_);
v___x_1400_ = v_reuseFailAlloc_1401_;
goto v_reusejp_1399_;
}
v_reusejp_1399_:
{
return v___x_1400_;
}
}
}
else
{
lean_object* v_a_1404_; lean_object* v___x_1406_; uint8_t v_isShared_1407_; uint8_t v_isSharedCheck_1411_; 
lean_dec(v_a_1394_);
v_a_1404_ = lean_ctor_get(v___x_1395_, 0);
v_isSharedCheck_1411_ = !lean_is_exclusive(v___x_1395_);
if (v_isSharedCheck_1411_ == 0)
{
v___x_1406_ = v___x_1395_;
v_isShared_1407_ = v_isSharedCheck_1411_;
goto v_resetjp_1405_;
}
else
{
lean_inc(v_a_1404_);
lean_dec(v___x_1395_);
v___x_1406_ = lean_box(0);
v_isShared_1407_ = v_isSharedCheck_1411_;
goto v_resetjp_1405_;
}
v_resetjp_1405_:
{
lean_object* v___x_1409_; 
if (v_isShared_1407_ == 0)
{
v___x_1409_ = v___x_1406_;
goto v_reusejp_1408_;
}
else
{
lean_object* v_reuseFailAlloc_1410_; 
v_reuseFailAlloc_1410_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1410_, 0, v_a_1404_);
v___x_1409_ = v_reuseFailAlloc_1410_;
goto v_reusejp_1408_;
}
v_reusejp_1408_:
{
return v___x_1409_;
}
}
}
}
}
else
{
lean_object* v___x_1491_; lean_object* v___x_1493_; 
lean_dec(v_a_1365_);
lean_dec_ref(v_files_1362_);
lean_dec_ref(v_entry_1360_);
v___x_1491_ = lean_box(v___x_1369_);
if (v_isShared_1368_ == 0)
{
lean_ctor_set(v___x_1367_, 0, v___x_1491_);
v___x_1493_ = v___x_1367_;
goto v_reusejp_1492_;
}
else
{
lean_object* v_reuseFailAlloc_1494_; 
v_reuseFailAlloc_1494_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1494_, 0, v___x_1491_);
v___x_1493_ = v_reuseFailAlloc_1494_;
goto v_reusejp_1492_;
}
v_reusejp_1492_:
{
return v___x_1493_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___boxed(lean_object* v_entry_1496_, lean_object* v_ctx_1497_, lean_object* v_files_1498_, lean_object* v___y_1499_){
_start:
{
lean_object* v_res_1500_; 
v_res_1500_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0(v_entry_1496_, v_ctx_1497_, v_files_1498_);
lean_dec_ref(v_ctx_1497_);
return v_res_1500_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build(lean_object* v_ctx_1502_, lean_object* v_files_1503_, lean_object* v_entry_1504_){
_start:
{
lean_object* v___f_1506_; lean_object* v___x_1511_; 
lean_inc_ref_n(v_entry_1504_, 2);
v___f_1506_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___boxed), 4, 3);
lean_closure_set(v___f_1506_, 0, v_entry_1504_);
lean_closure_set(v___f_1506_, 1, v_ctx_1502_);
lean_closure_set(v___f_1506_, 2, v_files_1503_);
v___x_1511_ = l_System_FilePath_parent(v_entry_1504_);
if (lean_obj_tag(v___x_1511_) == 1)
{
lean_object* v_val_1512_; lean_object* v___x_1513_; 
v_val_1512_ = lean_ctor_get(v___x_1511_, 0);
lean_inc(v_val_1512_);
lean_dec_ref_known(v___x_1511_, 1);
v___x_1513_ = l_IO_FS_createDirAll(v_val_1512_);
if (lean_obj_tag(v___x_1513_) == 0)
{
lean_dec_ref_known(v___x_1513_, 1);
goto v___jp_1507_;
}
else
{
lean_object* v_a_1514_; lean_object* v___x_1516_; uint8_t v_isShared_1517_; uint8_t v_isSharedCheck_1521_; 
lean_dec_ref(v___f_1506_);
lean_dec_ref(v_entry_1504_);
v_a_1514_ = lean_ctor_get(v___x_1513_, 0);
v_isSharedCheck_1521_ = !lean_is_exclusive(v___x_1513_);
if (v_isSharedCheck_1521_ == 0)
{
v___x_1516_ = v___x_1513_;
v_isShared_1517_ = v_isSharedCheck_1521_;
goto v_resetjp_1515_;
}
else
{
lean_inc(v_a_1514_);
lean_dec(v___x_1513_);
v___x_1516_ = lean_box(0);
v_isShared_1517_ = v_isSharedCheck_1521_;
goto v_resetjp_1515_;
}
v_resetjp_1515_:
{
lean_object* v___x_1519_; 
if (v_isShared_1517_ == 0)
{
v___x_1519_ = v___x_1516_;
goto v_reusejp_1518_;
}
else
{
lean_object* v_reuseFailAlloc_1520_; 
v_reuseFailAlloc_1520_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1520_, 0, v_a_1514_);
v___x_1519_ = v_reuseFailAlloc_1520_;
goto v_reusejp_1518_;
}
v_reusejp_1518_:
{
return v___x_1519_;
}
}
}
}
else
{
lean_dec(v___x_1511_);
goto v___jp_1507_;
}
v___jp_1507_:
{
lean_object* v___x_1508_; lean_object* v___x_1509_; lean_object* v___x_1510_; 
v___x_1508_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___closed__0));
v___x_1509_ = l_System_FilePath_addExtension(v_entry_1504_, v___x_1508_);
v___x_1510_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_withLock___redArg(v___x_1509_, v___f_1506_);
lean_dec_ref(v___x_1509_);
return v___x_1510_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___boxed(lean_object* v_ctx_1522_, lean_object* v_files_1523_, lean_object* v_entry_1524_, lean_object* v_a_1525_){
_start:
{
lean_object* v_res_1526_; 
v_res_1526_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build(v_ctx_1522_, v_files_1523_, v_entry_1524_);
return v_res_1526_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain(lean_object* v_ctx_1537_){
_start:
{
lean_object* v___x_1539_; lean_object* v_workspace_1540_; lean_object* v_lake_1541_; lean_object* v___x_1542_; lean_object* v___x_1543_; lean_object* v___x_1544_; uint8_t v___x_1545_; uint8_t v___x_1546_; lean_object* v___x_1547_; lean_object* v___x_1548_; lean_object* v___x_1549_; 
v___x_1539_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__0));
v_workspace_1540_ = lean_ctor_get(v_ctx_1537_, 4);
v_lake_1541_ = lean_ctor_get(v_ctx_1537_, 6);
v___x_1542_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___closed__2));
lean_inc_ref(v_workspace_1540_);
v___x_1543_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1543_, 0, v_workspace_1540_);
v___x_1544_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_sums___closed__1));
v___x_1545_ = 1;
v___x_1546_ = 0;
lean_inc_ref(v_lake_1541_);
v___x_1547_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_1547_, 0, v___x_1539_);
lean_ctor_set(v___x_1547_, 1, v_lake_1541_);
lean_ctor_set(v___x_1547_, 2, v___x_1542_);
lean_ctor_set(v___x_1547_, 3, v___x_1543_);
lean_ctor_set(v___x_1547_, 4, v___x_1544_);
lean_ctor_set_uint8(v___x_1547_, sizeof(void*)*5, v___x_1545_);
lean_ctor_set_uint8(v___x_1547_, sizeof(void*)*5 + 1, v___x_1546_);
v___x_1548_ = lean_box(0);
v___x_1549_ = l_IO_Process_run(v___x_1547_, v___x_1548_);
return v___x_1549_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain___boxed(lean_object* v_ctx_1550_, lean_object* v_a_1551_){
_start:
{
lean_object* v_res_1552_; 
v_res_1552_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain(v_ctx_1550_);
lean_dec_ref(v_ctx_1550_);
return v_res_1552_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom_spec__0(lean_object* v_x_1553_){
_start:
{
lean_object* v_fst_1554_; lean_object* v_snd_1555_; lean_object* v___x_1556_; lean_object* v___x_1557_; lean_object* v___x_1558_; lean_object* v___x_1559_; lean_object* v___x_1560_; lean_object* v___x_1561_; lean_object* v___x_1562_; 
v_fst_1554_ = lean_ctor_get(v_x_1553_, 0);
lean_inc(v_fst_1554_);
v_snd_1555_ = lean_ctor_get(v_x_1553_, 1);
lean_inc(v_snd_1555_);
lean_dec_ref(v_x_1553_);
v___x_1556_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1556_, 0, v_fst_1554_);
v___x_1557_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2(v_snd_1555_);
v___x_1558_ = lean_unsigned_to_nat(2u);
v___x_1559_ = lean_mk_empty_array_with_capacity(v___x_1558_);
v___x_1560_ = lean_array_push(v___x_1559_, v___x_1556_);
v___x_1561_ = lean_array_push(v___x_1560_, v___x_1557_);
v___x_1562_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_1562_, 0, v___x_1561_);
return v___x_1562_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom(lean_object* v_ctx_1568_, lean_object* v_directory_1569_){
_start:
{
lean_object* v_lang_1571_; lean_object* v_workspace_1572_; lean_object* v_lakefile_1573_; lean_object* v_support_1574_; lean_object* v___x_1575_; lean_object* v___x_1576_; lean_object* v___x_1577_; lean_object* v___x_1578_; lean_object* v___x_1579_; lean_object* v_marker_1580_; lean_object* v___x_1581_; size_t v_sz_1582_; size_t v___x_1583_; lean_object* v___x_1584_; lean_object* v___x_1585_; lean_object* v___x_1586_; lean_object* v___x_1587_; lean_object* v___x_1588_; lean_object* v___x_1589_; 
v_lang_1571_ = lean_ctor_get(v_ctx_1568_, 0);
v_workspace_1572_ = lean_ctor_get(v_ctx_1568_, 4);
v_lakefile_1573_ = lean_ctor_get(v_ctx_1568_, 9);
v_support_1574_ = lean_ctor_get(v_ctx_1568_, 10);
v___x_1575_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used___lam__0___closed__0));
lean_inc_ref(v_workspace_1572_);
v___x_1576_ = l_System_FilePath_join(v_workspace_1572_, v___x_1575_);
v___x_1577_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build___lam__0___closed__7));
v___x_1578_ = l_System_FilePath_join(v___x_1576_, v___x_1577_);
v___x_1579_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__0));
lean_inc_ref(v___x_1578_);
v_marker_1580_ = l_System_FilePath_join(v___x_1578_, v___x_1579_);
v___x_1581_ = l_Lean_versionString;
v_sz_1582_ = lean_array_size(v_support_1574_);
v___x_1583_ = ((size_t)0ULL);
lean_inc_ref(v_support_1574_);
v___x_1584_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_filesHash_spec__0(v_sz_1582_, v___x_1583_, v_support_1574_);
lean_inc_ref(v_lakefile_1573_);
v___x_1585_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1585_, 0, v_lakefile_1573_);
lean_ctor_set(v___x_1585_, 1, v___x_1584_);
v___x_1586_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1586_, 0, v___x_1581_);
lean_ctor_set(v___x_1586_, 1, v___x_1585_);
v___x_1587_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00__private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom_spec__0(v___x_1586_);
v___x_1588_ = l_Lean_Json_compress(v___x_1587_);
v___x_1589_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256(v___x_1588_);
if (lean_obj_tag(v___x_1589_) == 0)
{
lean_object* v_a_1590_; lean_object* v___x_1592_; uint8_t v_isShared_1593_; uint8_t v_isSharedCheck_1713_; 
v_a_1590_ = lean_ctor_get(v___x_1589_, 0);
v_isSharedCheck_1713_ = !lean_is_exclusive(v___x_1589_);
if (v_isSharedCheck_1713_ == 0)
{
v___x_1592_ = v___x_1589_;
v_isShared_1593_ = v_isSharedCheck_1713_;
goto v_resetjp_1591_;
}
else
{
lean_inc(v_a_1590_);
lean_dec(v___x_1589_);
v___x_1592_ = lean_box(0);
v_isShared_1593_ = v_isSharedCheck_1713_;
goto v_resetjp_1591_;
}
v_resetjp_1591_:
{
uint8_t v___y_1595_; lean_object* v___y_1596_; lean_object* v___y_1618_; lean_object* v___x_1703_; 
v___x_1703_ = l_IO_FS_readFile(v_marker_1580_);
if (lean_obj_tag(v___x_1703_) == 0)
{
lean_object* v_a_1704_; lean_object* v___x_1706_; uint8_t v_isShared_1707_; uint8_t v_isSharedCheck_1711_; 
v_a_1704_ = lean_ctor_get(v___x_1703_, 0);
v_isSharedCheck_1711_ = !lean_is_exclusive(v___x_1703_);
if (v_isSharedCheck_1711_ == 0)
{
v___x_1706_ = v___x_1703_;
v_isShared_1707_ = v_isSharedCheck_1711_;
goto v_resetjp_1705_;
}
else
{
lean_inc(v_a_1704_);
lean_dec(v___x_1703_);
v___x_1706_ = lean_box(0);
v_isShared_1707_ = v_isSharedCheck_1711_;
goto v_resetjp_1705_;
}
v_resetjp_1705_:
{
lean_object* v___x_1709_; 
if (v_isShared_1707_ == 0)
{
lean_ctor_set_tag(v___x_1706_, 1);
v___x_1709_ = v___x_1706_;
goto v_reusejp_1708_;
}
else
{
lean_object* v_reuseFailAlloc_1710_; 
v_reuseFailAlloc_1710_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1710_, 0, v_a_1704_);
v___x_1709_ = v_reuseFailAlloc_1710_;
goto v_reusejp_1708_;
}
v_reusejp_1708_:
{
v___y_1618_ = v___x_1709_;
goto v___jp_1617_;
}
}
}
else
{
lean_object* v___x_1712_; 
lean_dec_ref_known(v___x_1703_, 1);
v___x_1712_ = lean_box(0);
v___y_1618_ = v___x_1712_;
goto v___jp_1617_;
}
v___jp_1594_:
{
if (lean_obj_tag(v___y_1596_) == 0)
{
if (v___y_1595_ == 0)
{
lean_object* v_a_1597_; lean_object* v___x_1599_; uint8_t v_isShared_1600_; uint8_t v_isSharedCheck_1607_; 
v_a_1597_ = lean_ctor_get(v___y_1596_, 0);
v_isSharedCheck_1607_ = !lean_is_exclusive(v___y_1596_);
if (v_isSharedCheck_1607_ == 0)
{
v___x_1599_ = v___y_1596_;
v_isShared_1600_ = v_isSharedCheck_1607_;
goto v_resetjp_1598_;
}
else
{
lean_inc(v_a_1597_);
lean_dec(v___y_1596_);
v___x_1599_ = lean_box(0);
v_isShared_1600_ = v_isSharedCheck_1607_;
goto v_resetjp_1598_;
}
v_resetjp_1598_:
{
uint8_t v___x_1601_; 
v___x_1601_ = lean_unbox(v_a_1597_);
lean_dec(v_a_1597_);
if (v___x_1601_ == 0)
{
lean_object* v___x_1602_; lean_object* v___x_1604_; 
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
v___x_1602_ = lean_box(0);
if (v_isShared_1600_ == 0)
{
lean_ctor_set(v___x_1599_, 0, v___x_1602_);
v___x_1604_ = v___x_1599_;
goto v_reusejp_1603_;
}
else
{
lean_object* v_reuseFailAlloc_1605_; 
v_reuseFailAlloc_1605_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1605_, 0, v___x_1602_);
v___x_1604_ = v_reuseFailAlloc_1605_;
goto v_reusejp_1603_;
}
v_reusejp_1603_:
{
return v___x_1604_;
}
}
else
{
lean_object* v___x_1606_; 
lean_del_object(v___x_1599_);
v___x_1606_ = l_IO_FS_writeFile(v_marker_1580_, v_a_1590_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
return v___x_1606_;
}
}
}
else
{
lean_object* v___x_1608_; 
lean_dec_ref_known(v___y_1596_, 1);
v___x_1608_ = l_IO_FS_writeFile(v_marker_1580_, v_a_1590_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
return v___x_1608_;
}
}
else
{
lean_object* v_a_1609_; lean_object* v___x_1611_; uint8_t v_isShared_1612_; uint8_t v_isSharedCheck_1616_; 
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
v_a_1609_ = lean_ctor_get(v___y_1596_, 0);
v_isSharedCheck_1616_ = !lean_is_exclusive(v___y_1596_);
if (v_isSharedCheck_1616_ == 0)
{
v___x_1611_ = v___y_1596_;
v_isShared_1612_ = v_isSharedCheck_1616_;
goto v_resetjp_1610_;
}
else
{
lean_inc(v_a_1609_);
lean_dec(v___y_1596_);
v___x_1611_ = lean_box(0);
v_isShared_1612_ = v_isSharedCheck_1616_;
goto v_resetjp_1610_;
}
v_resetjp_1610_:
{
lean_object* v___x_1614_; 
if (v_isShared_1612_ == 0)
{
v___x_1614_ = v___x_1611_;
goto v_reusejp_1613_;
}
else
{
lean_object* v_reuseFailAlloc_1615_; 
v_reuseFailAlloc_1615_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1615_, 0, v_a_1609_);
v___x_1614_ = v_reuseFailAlloc_1615_;
goto v_reusejp_1613_;
}
v_reusejp_1613_:
{
return v___x_1614_;
}
}
}
}
v___jp_1617_:
{
lean_object* v___x_1619_; uint8_t v___x_1620_; 
lean_inc(v_a_1590_);
v___x_1619_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1619_, 0, v_a_1590_);
v___x_1620_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Embed_writeChanged_spec__0(v___y_1618_, v___x_1619_);
lean_dec_ref_known(v___x_1619_, 1);
lean_dec(v___y_1618_);
if (v___x_1620_ == 0)
{
lean_object* v___x_1621_; 
lean_del_object(v___x_1592_);
lean_inc_ref(v_support_1574_);
v___x_1621_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_closed(v_support_1574_);
if (lean_obj_tag(v___x_1621_) == 0)
{
lean_object* v_a_1622_; lean_object* v___x_1623_; 
v_a_1622_ = lean_ctor_get(v___x_1621_, 0);
lean_inc_n(v_a_1622_, 2);
lean_dec_ref_known(v___x_1621_, 1);
lean_inc_ref(v_workspace_1572_);
v___x_1623_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_used(v_workspace_1572_, v_a_1622_);
if (lean_obj_tag(v___x_1623_) == 0)
{
lean_object* v_a_1624_; lean_object* v___x_1626_; uint8_t v_isShared_1627_; uint8_t v_isSharedCheck_1682_; 
v_a_1624_ = lean_ctor_get(v___x_1623_, 0);
v_isSharedCheck_1682_ = !lean_is_exclusive(v___x_1623_);
if (v_isSharedCheck_1682_ == 0)
{
v___x_1626_ = v___x_1623_;
v_isShared_1627_ = v_isSharedCheck_1682_;
goto v_resetjp_1625_;
}
else
{
lean_inc(v_a_1624_);
lean_dec(v___x_1623_);
v___x_1626_ = lean_box(0);
v_isShared_1627_ = v_isSharedCheck_1682_;
goto v_resetjp_1625_;
}
v_resetjp_1625_:
{
uint8_t v___x_1628_; 
v___x_1628_ = lean_unbox(v_a_1624_);
lean_dec(v_a_1624_);
if (v___x_1628_ == 0)
{
lean_object* v___x_1629_; lean_object* v___x_1631_; 
lean_dec(v_a_1622_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v___x_1629_ = lean_box(0);
if (v_isShared_1627_ == 0)
{
lean_ctor_set(v___x_1626_, 0, v___x_1629_);
v___x_1631_ = v___x_1626_;
goto v_reusejp_1630_;
}
else
{
lean_object* v_reuseFailAlloc_1632_; 
v_reuseFailAlloc_1632_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1632_, 0, v___x_1629_);
v___x_1631_ = v_reuseFailAlloc_1632_;
goto v_reusejp_1630_;
}
v_reusejp_1630_:
{
return v___x_1631_;
}
}
else
{
lean_object* v___x_1633_; 
lean_del_object(v___x_1626_);
v___x_1633_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_toolchain(v_ctx_1568_);
if (lean_obj_tag(v___x_1633_) == 0)
{
lean_object* v_a_1634_; lean_object* v___x_1635_; lean_object* v___x_1636_; 
v_a_1634_ = lean_ctor_get(v___x_1633_, 0);
lean_inc(v_a_1634_);
lean_dec_ref_known(v___x_1633_, 1);
lean_inc(v_a_1590_);
v___x_1635_ = lean_string_append(v_a_1590_, v_a_1634_);
lean_dec(v_a_1634_);
v___x_1636_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256(v___x_1635_);
if (lean_obj_tag(v___x_1636_) == 0)
{
lean_object* v_a_1637_; lean_object* v___x_1638_; lean_object* v___x_1639_; lean_object* v___x_1640_; lean_object* v___x_1641_; lean_object* v___x_1642_; 
v_a_1637_ = lean_ctor_get(v___x_1636_, 0);
lean_inc(v_a_1637_);
lean_dec_ref_known(v___x_1636_, 1);
v___x_1638_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__1));
lean_inc_ref(v_lang_1571_);
v___x_1639_ = lean_string_append(v_lang_1571_, v___x_1638_);
v___x_1640_ = lean_string_append(v___x_1639_, v_a_1637_);
lean_dec(v_a_1637_);
v___x_1641_ = l_System_FilePath_join(v_directory_1569_, v___x_1640_);
lean_inc_ref(v___x_1578_);
lean_inc_ref(v___x_1641_);
v___x_1642_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place(v___x_1641_, v___x_1578_);
if (lean_obj_tag(v___x_1642_) == 0)
{
lean_object* v_a_1643_; lean_object* v___x_1644_; 
v_a_1643_ = lean_ctor_get(v___x_1642_, 0);
lean_inc(v_a_1643_);
lean_dec_ref_known(v___x_1642_, 1);
lean_inc_ref(v___x_1641_);
v___x_1644_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_build(v_ctx_1568_, v_a_1622_, v___x_1641_);
if (lean_obj_tag(v___x_1644_) == 0)
{
lean_object* v_a_1645_; lean_object* v___x_1647_; uint8_t v_isShared_1648_; uint8_t v_isSharedCheck_1656_; 
v_a_1645_ = lean_ctor_get(v___x_1644_, 0);
v_isSharedCheck_1656_ = !lean_is_exclusive(v___x_1644_);
if (v_isSharedCheck_1656_ == 0)
{
v___x_1647_ = v___x_1644_;
v_isShared_1648_ = v_isSharedCheck_1656_;
goto v_resetjp_1646_;
}
else
{
lean_inc(v_a_1645_);
lean_dec(v___x_1644_);
v___x_1647_ = lean_box(0);
v_isShared_1648_ = v_isSharedCheck_1656_;
goto v_resetjp_1646_;
}
v_resetjp_1646_:
{
uint8_t v___x_1649_; 
v___x_1649_ = lean_unbox(v_a_1645_);
lean_dec(v_a_1645_);
if (v___x_1649_ == 0)
{
lean_object* v___x_1650_; lean_object* v___x_1652_; 
lean_dec(v_a_1643_);
lean_dec_ref(v___x_1641_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
v___x_1650_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___closed__3));
if (v_isShared_1648_ == 0)
{
lean_ctor_set_tag(v___x_1647_, 1);
lean_ctor_set(v___x_1647_, 0, v___x_1650_);
v___x_1652_ = v___x_1647_;
goto v_reusejp_1651_;
}
else
{
lean_object* v_reuseFailAlloc_1653_; 
v_reuseFailAlloc_1653_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1653_, 0, v___x_1650_);
v___x_1652_ = v_reuseFailAlloc_1653_;
goto v_reusejp_1651_;
}
v_reusejp_1651_:
{
return v___x_1652_;
}
}
else
{
lean_object* v___x_1654_; uint8_t v___x_1655_; 
lean_del_object(v___x_1647_);
v___x_1654_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_place(v___x_1641_, v___x_1578_);
v___x_1655_ = lean_unbox(v_a_1643_);
lean_dec(v_a_1643_);
v___y_1595_ = v___x_1655_;
v___y_1596_ = v___x_1654_;
goto v___jp_1594_;
}
}
}
else
{
uint8_t v___x_1657_; 
lean_dec_ref(v___x_1641_);
lean_dec_ref(v___x_1578_);
v___x_1657_ = lean_unbox(v_a_1643_);
lean_dec(v_a_1643_);
v___y_1595_ = v___x_1657_;
v___y_1596_ = v___x_1644_;
goto v___jp_1594_;
}
}
else
{
lean_object* v_a_1658_; lean_object* v___x_1660_; uint8_t v_isShared_1661_; uint8_t v_isSharedCheck_1665_; 
lean_dec_ref(v___x_1641_);
lean_dec(v_a_1622_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_ctx_1568_);
v_a_1658_ = lean_ctor_get(v___x_1642_, 0);
v_isSharedCheck_1665_ = !lean_is_exclusive(v___x_1642_);
if (v_isSharedCheck_1665_ == 0)
{
v___x_1660_ = v___x_1642_;
v_isShared_1661_ = v_isSharedCheck_1665_;
goto v_resetjp_1659_;
}
else
{
lean_inc(v_a_1658_);
lean_dec(v___x_1642_);
v___x_1660_ = lean_box(0);
v_isShared_1661_ = v_isSharedCheck_1665_;
goto v_resetjp_1659_;
}
v_resetjp_1659_:
{
lean_object* v___x_1663_; 
if (v_isShared_1661_ == 0)
{
v___x_1663_ = v___x_1660_;
goto v_reusejp_1662_;
}
else
{
lean_object* v_reuseFailAlloc_1664_; 
v_reuseFailAlloc_1664_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1664_, 0, v_a_1658_);
v___x_1663_ = v_reuseFailAlloc_1664_;
goto v_reusejp_1662_;
}
v_reusejp_1662_:
{
return v___x_1663_;
}
}
}
}
else
{
lean_object* v_a_1666_; lean_object* v___x_1668_; uint8_t v_isShared_1669_; uint8_t v_isSharedCheck_1673_; 
lean_dec(v_a_1622_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v_a_1666_ = lean_ctor_get(v___x_1636_, 0);
v_isSharedCheck_1673_ = !lean_is_exclusive(v___x_1636_);
if (v_isSharedCheck_1673_ == 0)
{
v___x_1668_ = v___x_1636_;
v_isShared_1669_ = v_isSharedCheck_1673_;
goto v_resetjp_1667_;
}
else
{
lean_inc(v_a_1666_);
lean_dec(v___x_1636_);
v___x_1668_ = lean_box(0);
v_isShared_1669_ = v_isSharedCheck_1673_;
goto v_resetjp_1667_;
}
v_resetjp_1667_:
{
lean_object* v___x_1671_; 
if (v_isShared_1669_ == 0)
{
v___x_1671_ = v___x_1668_;
goto v_reusejp_1670_;
}
else
{
lean_object* v_reuseFailAlloc_1672_; 
v_reuseFailAlloc_1672_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1672_, 0, v_a_1666_);
v___x_1671_ = v_reuseFailAlloc_1672_;
goto v_reusejp_1670_;
}
v_reusejp_1670_:
{
return v___x_1671_;
}
}
}
}
else
{
lean_object* v_a_1674_; lean_object* v___x_1676_; uint8_t v_isShared_1677_; uint8_t v_isSharedCheck_1681_; 
lean_dec(v_a_1622_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v_a_1674_ = lean_ctor_get(v___x_1633_, 0);
v_isSharedCheck_1681_ = !lean_is_exclusive(v___x_1633_);
if (v_isSharedCheck_1681_ == 0)
{
v___x_1676_ = v___x_1633_;
v_isShared_1677_ = v_isSharedCheck_1681_;
goto v_resetjp_1675_;
}
else
{
lean_inc(v_a_1674_);
lean_dec(v___x_1633_);
v___x_1676_ = lean_box(0);
v_isShared_1677_ = v_isSharedCheck_1681_;
goto v_resetjp_1675_;
}
v_resetjp_1675_:
{
lean_object* v___x_1679_; 
if (v_isShared_1677_ == 0)
{
v___x_1679_ = v___x_1676_;
goto v_reusejp_1678_;
}
else
{
lean_object* v_reuseFailAlloc_1680_; 
v_reuseFailAlloc_1680_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1680_, 0, v_a_1674_);
v___x_1679_ = v_reuseFailAlloc_1680_;
goto v_reusejp_1678_;
}
v_reusejp_1678_:
{
return v___x_1679_;
}
}
}
}
}
}
else
{
lean_object* v_a_1683_; lean_object* v___x_1685_; uint8_t v_isShared_1686_; uint8_t v_isSharedCheck_1690_; 
lean_dec(v_a_1622_);
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v_a_1683_ = lean_ctor_get(v___x_1623_, 0);
v_isSharedCheck_1690_ = !lean_is_exclusive(v___x_1623_);
if (v_isSharedCheck_1690_ == 0)
{
v___x_1685_ = v___x_1623_;
v_isShared_1686_ = v_isSharedCheck_1690_;
goto v_resetjp_1684_;
}
else
{
lean_inc(v_a_1683_);
lean_dec(v___x_1623_);
v___x_1685_ = lean_box(0);
v_isShared_1686_ = v_isSharedCheck_1690_;
goto v_resetjp_1684_;
}
v_resetjp_1684_:
{
lean_object* v___x_1688_; 
if (v_isShared_1686_ == 0)
{
v___x_1688_ = v___x_1685_;
goto v_reusejp_1687_;
}
else
{
lean_object* v_reuseFailAlloc_1689_; 
v_reuseFailAlloc_1689_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1689_, 0, v_a_1683_);
v___x_1688_ = v_reuseFailAlloc_1689_;
goto v_reusejp_1687_;
}
v_reusejp_1687_:
{
return v___x_1688_;
}
}
}
}
else
{
lean_object* v_a_1691_; lean_object* v___x_1693_; uint8_t v_isShared_1694_; uint8_t v_isSharedCheck_1698_; 
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v_a_1691_ = lean_ctor_get(v___x_1621_, 0);
v_isSharedCheck_1698_ = !lean_is_exclusive(v___x_1621_);
if (v_isSharedCheck_1698_ == 0)
{
v___x_1693_ = v___x_1621_;
v_isShared_1694_ = v_isSharedCheck_1698_;
goto v_resetjp_1692_;
}
else
{
lean_inc(v_a_1691_);
lean_dec(v___x_1621_);
v___x_1693_ = lean_box(0);
v_isShared_1694_ = v_isSharedCheck_1698_;
goto v_resetjp_1692_;
}
v_resetjp_1692_:
{
lean_object* v___x_1696_; 
if (v_isShared_1694_ == 0)
{
v___x_1696_ = v___x_1693_;
goto v_reusejp_1695_;
}
else
{
lean_object* v_reuseFailAlloc_1697_; 
v_reuseFailAlloc_1697_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1697_, 0, v_a_1691_);
v___x_1696_ = v_reuseFailAlloc_1697_;
goto v_reusejp_1695_;
}
v_reusejp_1695_:
{
return v___x_1696_;
}
}
}
}
else
{
lean_object* v___x_1699_; lean_object* v___x_1701_; 
lean_dec(v_a_1590_);
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v___x_1699_ = lean_box(0);
if (v_isShared_1593_ == 0)
{
lean_ctor_set(v___x_1592_, 0, v___x_1699_);
v___x_1701_ = v___x_1592_;
goto v_reusejp_1700_;
}
else
{
lean_object* v_reuseFailAlloc_1702_; 
v_reuseFailAlloc_1702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1702_, 0, v___x_1699_);
v___x_1701_ = v_reuseFailAlloc_1702_;
goto v_reusejp_1700_;
}
v_reusejp_1700_:
{
return v___x_1701_;
}
}
}
}
}
else
{
lean_object* v_a_1714_; lean_object* v___x_1716_; uint8_t v_isShared_1717_; uint8_t v_isSharedCheck_1721_; 
lean_dec_ref(v_marker_1580_);
lean_dec_ref(v___x_1578_);
lean_dec_ref(v_directory_1569_);
lean_dec_ref(v_ctx_1568_);
v_a_1714_ = lean_ctor_get(v___x_1589_, 0);
v_isSharedCheck_1721_ = !lean_is_exclusive(v___x_1589_);
if (v_isSharedCheck_1721_ == 0)
{
v___x_1716_ = v___x_1589_;
v_isShared_1717_ = v_isSharedCheck_1721_;
goto v_resetjp_1715_;
}
else
{
lean_inc(v_a_1714_);
lean_dec(v___x_1589_);
v___x_1716_ = lean_box(0);
v_isShared_1717_ = v_isSharedCheck_1721_;
goto v_resetjp_1715_;
}
v_resetjp_1715_:
{
lean_object* v___x_1719_; 
if (v_isShared_1717_ == 0)
{
v___x_1719_ = v___x_1716_;
goto v_reusejp_1718_;
}
else
{
lean_object* v_reuseFailAlloc_1720_; 
v_reuseFailAlloc_1720_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1720_, 0, v_a_1714_);
v___x_1719_ = v_reuseFailAlloc_1720_;
goto v_reusejp_1718_;
}
v_reusejp_1718_:
{
return v___x_1719_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom___boxed(lean_object* v_ctx_1722_, lean_object* v_directory_1723_, lean_object* v_a_1724_){
_start:
{
lean_object* v_res_1725_; 
v_res_1725_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom(v_ctx_1722_, v_directory_1723_);
return v_res_1725_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(lean_object* v_ctx_1727_){
_start:
{
uint8_t v_verbose_1729_; lean_object* v_support_1730_; lean_object* v___x_1731_; lean_object* v___x_1732_; uint8_t v___x_1733_; 
v_verbose_1729_ = lean_ctor_get_uint8(v_ctx_1727_, sizeof(void*)*11);
v_support_1730_ = lean_ctor_get(v_ctx_1727_, 10);
v___x_1731_ = lean_array_get_size(v_support_1730_);
v___x_1732_ = lean_unsigned_to_nat(0u);
v___x_1733_ = lean_nat_dec_eq(v___x_1731_, v___x_1732_);
if (v___x_1733_ == 0)
{
lean_object* v___x_1734_; 
v___x_1734_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_directory_x3f();
if (lean_obj_tag(v___x_1734_) == 0)
{
lean_object* v_a_1735_; lean_object* v___x_1737_; uint8_t v_isShared_1738_; uint8_t v_isSharedCheck_1768_; 
v_a_1735_ = lean_ctor_get(v___x_1734_, 0);
v_isSharedCheck_1768_ = !lean_is_exclusive(v___x_1734_);
if (v_isSharedCheck_1768_ == 0)
{
v___x_1737_ = v___x_1734_;
v_isShared_1738_ = v_isSharedCheck_1768_;
goto v_resetjp_1736_;
}
else
{
lean_inc(v_a_1735_);
lean_dec(v___x_1734_);
v___x_1737_ = lean_box(0);
v_isShared_1738_ = v_isSharedCheck_1768_;
goto v_resetjp_1736_;
}
v_resetjp_1736_:
{
if (lean_obj_tag(v_a_1735_) == 1)
{
lean_object* v_val_1739_; lean_object* v___x_1740_; 
lean_del_object(v___x_1737_);
v_val_1739_ = lean_ctor_get(v_a_1735_, 0);
lean_inc(v_val_1739_);
lean_dec_ref_known(v_a_1735_, 1);
v___x_1740_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Support_0__Leanfran_Embed_Support_seedFrom(v_ctx_1727_, v_val_1739_);
if (lean_obj_tag(v___x_1740_) == 0)
{
lean_object* v___x_1742_; uint8_t v_isShared_1743_; uint8_t v_isSharedCheck_1748_; 
v_isSharedCheck_1748_ = !lean_is_exclusive(v___x_1740_);
if (v_isSharedCheck_1748_ == 0)
{
lean_object* v_unused_1749_; 
v_unused_1749_ = lean_ctor_get(v___x_1740_, 0);
lean_dec(v_unused_1749_);
v___x_1742_ = v___x_1740_;
v_isShared_1743_ = v_isSharedCheck_1748_;
goto v_resetjp_1741_;
}
else
{
lean_dec(v___x_1740_);
v___x_1742_ = lean_box(0);
v_isShared_1743_ = v_isSharedCheck_1748_;
goto v_resetjp_1741_;
}
v_resetjp_1741_:
{
lean_object* v___x_1744_; lean_object* v___x_1746_; 
v___x_1744_ = lean_box(0);
if (v_isShared_1743_ == 0)
{
lean_ctor_set(v___x_1742_, 0, v___x_1744_);
v___x_1746_ = v___x_1742_;
goto v_reusejp_1745_;
}
else
{
lean_object* v_reuseFailAlloc_1747_; 
v_reuseFailAlloc_1747_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1747_, 0, v___x_1744_);
v___x_1746_ = v_reuseFailAlloc_1747_;
goto v_reusejp_1745_;
}
v_reusejp_1745_:
{
return v___x_1746_;
}
}
}
else
{
if (v_verbose_1729_ == 0)
{
lean_object* v___x_1751_; uint8_t v_isShared_1752_; uint8_t v_isSharedCheck_1757_; 
v_isSharedCheck_1757_ = !lean_is_exclusive(v___x_1740_);
if (v_isSharedCheck_1757_ == 0)
{
lean_object* v_unused_1758_; 
v_unused_1758_ = lean_ctor_get(v___x_1740_, 0);
lean_dec(v_unused_1758_);
v___x_1751_ = v___x_1740_;
v_isShared_1752_ = v_isSharedCheck_1757_;
goto v_resetjp_1750_;
}
else
{
lean_dec(v___x_1740_);
v___x_1751_ = lean_box(0);
v_isShared_1752_ = v_isSharedCheck_1757_;
goto v_resetjp_1750_;
}
v_resetjp_1750_:
{
lean_object* v___x_1753_; lean_object* v___x_1755_; 
v___x_1753_ = lean_box(0);
if (v_isShared_1752_ == 0)
{
lean_ctor_set_tag(v___x_1751_, 0);
lean_ctor_set(v___x_1751_, 0, v___x_1753_);
v___x_1755_ = v___x_1751_;
goto v_reusejp_1754_;
}
else
{
lean_object* v_reuseFailAlloc_1756_; 
v_reuseFailAlloc_1756_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1756_, 0, v___x_1753_);
v___x_1755_ = v_reuseFailAlloc_1756_;
goto v_reusejp_1754_;
}
v_reusejp_1754_:
{
return v___x_1755_;
}
}
}
else
{
lean_object* v_a_1759_; lean_object* v___x_1760_; lean_object* v___x_1761_; lean_object* v___x_1762_; lean_object* v___x_1763_; 
v_a_1759_ = lean_ctor_get(v___x_1740_, 0);
lean_inc(v_a_1759_);
lean_dec_ref_known(v___x_1740_, 1);
v___x_1760_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___closed__0));
v___x_1761_ = lean_io_error_to_string(v_a_1759_);
v___x_1762_ = lean_string_append(v___x_1760_, v___x_1761_);
lean_dec_ref(v___x_1761_);
v___x_1763_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_1762_);
lean_dec_ref(v___x_1762_);
return v___x_1763_;
}
}
}
else
{
lean_object* v___x_1764_; lean_object* v___x_1766_; 
lean_dec(v_a_1735_);
lean_dec_ref(v_ctx_1727_);
v___x_1764_ = lean_box(0);
if (v_isShared_1738_ == 0)
{
lean_ctor_set(v___x_1737_, 0, v___x_1764_);
v___x_1766_ = v___x_1737_;
goto v_reusejp_1765_;
}
else
{
lean_object* v_reuseFailAlloc_1767_; 
v_reuseFailAlloc_1767_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1767_, 0, v___x_1764_);
v___x_1766_ = v_reuseFailAlloc_1767_;
goto v_reusejp_1765_;
}
v_reusejp_1765_:
{
return v___x_1766_;
}
}
}
}
else
{
lean_object* v_a_1769_; lean_object* v___x_1771_; uint8_t v_isShared_1772_; uint8_t v_isSharedCheck_1776_; 
lean_dec_ref(v_ctx_1727_);
v_a_1769_ = lean_ctor_get(v___x_1734_, 0);
v_isSharedCheck_1776_ = !lean_is_exclusive(v___x_1734_);
if (v_isSharedCheck_1776_ == 0)
{
v___x_1771_ = v___x_1734_;
v_isShared_1772_ = v_isSharedCheck_1776_;
goto v_resetjp_1770_;
}
else
{
lean_inc(v_a_1769_);
lean_dec(v___x_1734_);
v___x_1771_ = lean_box(0);
v_isShared_1772_ = v_isSharedCheck_1776_;
goto v_resetjp_1770_;
}
v_resetjp_1770_:
{
lean_object* v___x_1774_; 
if (v_isShared_1772_ == 0)
{
v___x_1774_ = v___x_1771_;
goto v_reusejp_1773_;
}
else
{
lean_object* v_reuseFailAlloc_1775_; 
v_reuseFailAlloc_1775_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1775_, 0, v_a_1769_);
v___x_1774_ = v_reuseFailAlloc_1775_;
goto v_reusejp_1773_;
}
v_reusejp_1773_:
{
return v___x_1774_;
}
}
}
}
else
{
lean_object* v___x_1777_; lean_object* v___x_1778_; 
lean_dec_ref(v_ctx_1727_);
v___x_1777_ = lean_box(0);
v___x_1778_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1778_, 0, v___x_1777_);
return v___x_1778_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed___boxed(lean_object* v_ctx_1779_, lean_object* v_a_1780_){
_start:
{
lean_object* v_res_1781_; 
v_res_1781_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(v_ctx_1779_);
return v_res_1781_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Elab_ParseImportsFast(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Support(uint8_t builtin) {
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
res = initialize_Lean_Elab_ParseImportsFast(builtin);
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
