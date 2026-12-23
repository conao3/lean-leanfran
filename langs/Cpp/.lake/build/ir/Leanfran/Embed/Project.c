// Lean compiler output
// Module: Leanfran.Embed.Project
// Imports: public import Init public meta import Init public import Leanfran.Embed.Backend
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
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* l_System_FilePath_parent(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_pos_x21(lean_object*, lean_object*);
lean_object* lean_io_read_dir(lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_IO_FS_DirEntry_path(lean_object*);
uint8_t l_System_FilePath_isDir(lean_object*);
lean_object* l_System_FilePath_extension(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f(lean_object*, lean_object*);
lean_object* lean_string_length(lean_object*);
lean_object* lean_io_symlink_metadata(lean_object*);
uint8_t l_IO_FS_instBEqFileType_beq(uint8_t, uint8_t);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* lean_io_remove_file(lean_object*);
uint32_t lean_io_process_get_pid();
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_io_prim_handle_mk(lean_object*, uint8_t);
lean_object* lean_io_prim_handle_write(lean_object*, lean_object*);
lean_object* lean_io_prim_handle_flush(lean_object*);
lean_object* lean_io_rename(lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Embed_objFields_spec__0_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
uint8_t l_Option_instBEq_beq___at___00__private_Lean_Compiler_LCNF_Basic_0__Lean_Compiler_LCNF_eqImp_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjVal_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValAs_x3f___at___00Lean_Lsp_instFromJsonPosition_fromJson_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(lean_object*, lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_System_FilePath_fileName(lean_object*);
uint8_t l_System_FilePath_isAbsolute(lean_object*);
uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(lean_object*, lean_object*);
lean_object* l_IO_FS_writeFile(lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
uint8_t l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(lean_object*);
uint8_t l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(lean_object*, lean_object*);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_render(lean_object*, lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_io_prim_handle_lock(lean_object*, uint8_t);
lean_object* lean_io_prim_handle_unlock(lean_object*);
lean_object* lean_io_realpath(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "unsupported version of "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "; expected "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "languages"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "version"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "format"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__7_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = "expected a project directory at "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ".."};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 45, .m_capacity = 45, .m_length = 44, .m_data = "expected a project-relative file path, got '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 28, .m_capacity = 28, .m_length = 27, .m_data = "expected a regular file at "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "/."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = ".leanfran-"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = ".tmp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "*."};
static const lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 29, .m_capacity = 29, .m_length = 28, .m_data = " has several project files: "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "; "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "create leanfran.toml with an [embed."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 28, .m_capacity = 28, .m_length = 27, .m_data = "] table in the project root"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__5_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "not a directory: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "no leanfran.toml in "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 53, .m_capacity = 53, .m_length = 52, .m_data = " or a directory above it; create one with an [embed."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "] table"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "no leanfran.toml or "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " in "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = " or a directory above it"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "leanfran.toml"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ".leanfran"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = ".leanfran/.gitignore"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = ".gitignore"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "/lock"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lock"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read(lean_object* v_file_11_, lean_object* v_root_12_, lean_object* v_invalid_13_){
_start:
{
lean_object* v_name_20_; lean_object* v_format_21_; lean_object* v_version_22_; lean_object* v___x_23_; lean_object* v___x_24_; 
v_name_20_ = lean_ctor_get(v_file_11_, 0);
lean_inc_ref_n(v_name_20_, 2);
v_format_21_ = lean_ctor_get(v_file_11_, 1);
lean_inc_ref(v_format_21_);
v_version_22_ = lean_ctor_get(v_file_11_, 2);
lean_inc(v_version_22_);
lean_dec_ref(v_file_11_);
v___x_23_ = l_System_FilePath_join(v_root_12_, v_name_20_);
v___x_24_ = l_IO_FS_readFile(v___x_23_);
lean_dec_ref(v___x_23_);
if (lean_obj_tag(v___x_24_) == 0)
{
lean_object* v_a_25_; lean_object* v___x_27_; uint8_t v_isShared_28_; uint8_t v_isSharedCheck_98_; 
v_a_25_ = lean_ctor_get(v___x_24_, 0);
v_isSharedCheck_98_ = !lean_is_exclusive(v___x_24_);
if (v_isSharedCheck_98_ == 0)
{
v___x_27_ = v___x_24_;
v_isShared_28_ = v_isSharedCheck_98_;
goto v_resetjp_26_;
}
else
{
lean_inc(v_a_25_);
lean_dec(v___x_24_);
v___x_27_ = lean_box(0);
v_isShared_28_ = v_isSharedCheck_98_;
goto v_resetjp_26_;
}
v_resetjp_26_:
{
lean_object* v___y_30_; lean_object* v___y_31_; lean_object* v___x_38_; 
v___x_38_ = l_Lean_Json_parse(v_a_25_);
if (lean_obj_tag(v___x_38_) == 1)
{
lean_object* v_a_39_; lean_object* v___x_41_; uint8_t v_isShared_42_; uint8_t v_isSharedCheck_93_; 
v_a_39_ = lean_ctor_get(v___x_38_, 0);
v_isSharedCheck_93_ = !lean_is_exclusive(v___x_38_);
if (v_isSharedCheck_93_ == 0)
{
v___x_41_ = v___x_38_;
v_isShared_42_ = v_isSharedCheck_93_;
goto v_resetjp_40_;
}
else
{
lean_inc(v_a_39_);
lean_dec(v___x_38_);
v___x_41_ = lean_box(0);
v_isShared_42_ = v_isSharedCheck_93_;
goto v_resetjp_40_;
}
v_resetjp_40_:
{
lean_object* v___y_44_; lean_object* v___y_66_; lean_object* v___x_82_; lean_object* v___x_83_; 
v___x_82_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__7));
lean_inc(v_a_39_);
v___x_83_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_a_39_, v___x_82_);
if (lean_obj_tag(v___x_83_) == 0)
{
lean_object* v___x_84_; 
lean_dec_ref_known(v___x_83_, 1);
v___x_84_ = lean_box(0);
v___y_66_ = v___x_84_;
goto v___jp_65_;
}
else
{
lean_object* v_a_85_; lean_object* v___x_87_; uint8_t v_isShared_88_; uint8_t v_isSharedCheck_92_; 
v_a_85_ = lean_ctor_get(v___x_83_, 0);
v_isSharedCheck_92_ = !lean_is_exclusive(v___x_83_);
if (v_isSharedCheck_92_ == 0)
{
v___x_87_ = v___x_83_;
v_isShared_88_ = v_isSharedCheck_92_;
goto v_resetjp_86_;
}
else
{
lean_inc(v_a_85_);
lean_dec(v___x_83_);
v___x_87_ = lean_box(0);
v_isShared_88_ = v_isSharedCheck_92_;
goto v_resetjp_86_;
}
v_resetjp_86_:
{
lean_object* v___x_90_; 
if (v_isShared_88_ == 0)
{
v___x_90_ = v___x_87_;
goto v_reusejp_89_;
}
else
{
lean_object* v_reuseFailAlloc_91_; 
v_reuseFailAlloc_91_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_91_, 0, v_a_85_);
v___x_90_ = v_reuseFailAlloc_91_;
goto v_reusejp_89_;
}
v_reusejp_89_:
{
v___y_66_ = v___x_90_;
goto v___jp_65_;
}
}
}
v___jp_43_:
{
lean_object* v___x_45_; uint8_t v___x_46_; 
lean_inc(v_version_22_);
v___x_45_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_45_, 0, v_version_22_);
v___x_46_ = l_Option_instBEq_beq___at___00__private_Lean_Compiler_LCNF_Basic_0__Lean_Compiler_LCNF_eqImp_spec__0(v___y_44_, v___x_45_);
lean_dec_ref_known(v___x_45_, 1);
lean_dec(v___y_44_);
if (v___x_46_ == 0)
{
lean_object* v___x_47_; lean_object* v___x_48_; lean_object* v___x_49_; lean_object* v___x_50_; lean_object* v___x_51_; lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v___x_54_; lean_object* v___x_56_; 
lean_dec(v_a_39_);
lean_del_object(v___x_27_);
lean_dec_ref(v_invalid_13_);
v___x_47_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__1));
v___x_48_ = lean_string_append(v___x_47_, v_name_20_);
lean_dec_ref(v_name_20_);
v___x_49_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__2));
v___x_50_ = lean_string_append(v___x_48_, v___x_49_);
v___x_51_ = l_Nat_reprFast(v_version_22_);
v___x_52_ = lean_string_append(v___x_50_, v___x_51_);
lean_dec_ref(v___x_51_);
v___x_53_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_54_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_52_, v___x_53_);
if (v_isShared_42_ == 0)
{
lean_ctor_set_tag(v___x_41_, 0);
lean_ctor_set(v___x_41_, 0, v___x_54_);
v___x_56_ = v___x_41_;
goto v_reusejp_55_;
}
else
{
lean_object* v_reuseFailAlloc_58_; 
v_reuseFailAlloc_58_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_58_, 0, v___x_54_);
v___x_56_ = v_reuseFailAlloc_58_;
goto v_reusejp_55_;
}
v_reusejp_55_:
{
lean_object* v___x_57_; 
v___x_57_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_57_, 0, v___x_56_);
return v___x_57_;
}
}
else
{
lean_object* v___x_59_; lean_object* v___x_60_; 
lean_del_object(v___x_41_);
lean_dec(v_version_22_);
lean_dec_ref(v_name_20_);
v___x_59_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__3));
v___x_60_ = l_Lean_Json_getObjVal_x3f(v_a_39_, v___x_59_);
if (lean_obj_tag(v___x_60_) == 1)
{
lean_object* v_a_61_; 
v_a_61_ = lean_ctor_get(v___x_60_, 0);
lean_inc(v_a_61_);
lean_dec_ref_known(v___x_60_, 1);
if (lean_obj_tag(v_a_61_) == 5)
{
lean_object* v_kvPairs_62_; 
lean_dec_ref(v_invalid_13_);
v_kvPairs_62_ = lean_ctor_get(v_a_61_, 0);
lean_inc(v_kvPairs_62_);
lean_dec_ref_known(v_a_61_, 1);
if (lean_obj_tag(v_kvPairs_62_) == 0)
{
lean_object* v_size_63_; 
v_size_63_ = lean_ctor_get(v_kvPairs_62_, 0);
lean_inc(v_size_63_);
v___y_30_ = v_kvPairs_62_;
v___y_31_ = v_size_63_;
goto v___jp_29_;
}
else
{
lean_object* v___x_64_; 
v___x_64_ = lean_unsigned_to_nat(0u);
v___y_30_ = v_kvPairs_62_;
v___y_31_ = v___x_64_;
goto v___jp_29_;
}
}
else
{
lean_dec(v_a_61_);
lean_del_object(v___x_27_);
goto v___jp_15_;
}
}
else
{
lean_dec_ref(v___x_60_);
lean_del_object(v___x_27_);
goto v___jp_15_;
}
}
}
v___jp_65_:
{
lean_object* v___x_67_; uint8_t v___x_68_; 
v___x_67_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_67_, 0, v_format_21_);
v___x_68_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_66_, v___x_67_);
lean_dec_ref_known(v___x_67_, 1);
lean_dec(v___y_66_);
if (v___x_68_ == 0)
{
lean_object* v___x_69_; lean_object* v___x_70_; 
lean_del_object(v___x_41_);
lean_dec(v_a_39_);
lean_del_object(v___x_27_);
lean_dec(v_version_22_);
lean_dec_ref(v_name_20_);
lean_dec_ref(v_invalid_13_);
v___x_69_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__5));
v___x_70_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_70_, 0, v___x_69_);
return v___x_70_;
}
else
{
lean_object* v___x_71_; lean_object* v___x_72_; 
v___x_71_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__6));
lean_inc(v_a_39_);
v___x_72_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_Lsp_instFromJsonPosition_fromJson_spec__0(v_a_39_, v___x_71_);
if (lean_obj_tag(v___x_72_) == 0)
{
lean_object* v___x_73_; 
lean_dec_ref_known(v___x_72_, 1);
v___x_73_ = lean_box(0);
v___y_44_ = v___x_73_;
goto v___jp_43_;
}
else
{
lean_object* v_a_74_; lean_object* v___x_76_; uint8_t v_isShared_77_; uint8_t v_isSharedCheck_81_; 
v_a_74_ = lean_ctor_get(v___x_72_, 0);
v_isSharedCheck_81_ = !lean_is_exclusive(v___x_72_);
if (v_isSharedCheck_81_ == 0)
{
v___x_76_ = v___x_72_;
v_isShared_77_ = v_isSharedCheck_81_;
goto v_resetjp_75_;
}
else
{
lean_inc(v_a_74_);
lean_dec(v___x_72_);
v___x_76_ = lean_box(0);
v_isShared_77_ = v_isSharedCheck_81_;
goto v_resetjp_75_;
}
v_resetjp_75_:
{
lean_object* v___x_79_; 
if (v_isShared_77_ == 0)
{
v___x_79_ = v___x_76_;
goto v_reusejp_78_;
}
else
{
lean_object* v_reuseFailAlloc_80_; 
v_reuseFailAlloc_80_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_80_, 0, v_a_74_);
v___x_79_ = v_reuseFailAlloc_80_;
goto v_reusejp_78_;
}
v_reusejp_78_:
{
v___y_44_ = v___x_79_;
goto v___jp_43_;
}
}
}
}
}
}
}
else
{
lean_object* v___x_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; 
lean_dec_ref(v___x_38_);
lean_del_object(v___x_27_);
lean_dec(v_version_22_);
lean_dec_ref(v_format_21_);
lean_dec_ref(v_name_20_);
v___x_94_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_95_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v_invalid_13_, v___x_94_);
v___x_96_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_96_, 0, v___x_95_);
v___x_97_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_97_, 0, v___x_96_);
return v___x_97_;
}
v___jp_29_:
{
lean_object* v___x_32_; lean_object* v___x_33_; lean_object* v___x_34_; lean_object* v___x_36_; 
v___x_32_ = lean_mk_empty_array_with_capacity(v___y_31_);
lean_dec(v___y_31_);
v___x_33_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Embed_objFields_spec__0_spec__0(v___x_32_, v___y_30_);
lean_dec(v___y_30_);
v___x_34_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_34_, 0, v___x_33_);
if (v_isShared_28_ == 0)
{
lean_ctor_set(v___x_27_, 0, v___x_34_);
v___x_36_ = v___x_27_;
goto v_reusejp_35_;
}
else
{
lean_object* v_reuseFailAlloc_37_; 
v_reuseFailAlloc_37_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_37_, 0, v___x_34_);
v___x_36_ = v_reuseFailAlloc_37_;
goto v_reusejp_35_;
}
v_reusejp_35_:
{
return v___x_36_;
}
}
}
}
else
{
lean_object* v_a_99_; lean_object* v___x_101_; uint8_t v_isShared_102_; uint8_t v_isSharedCheck_114_; 
lean_dec(v_version_22_);
lean_dec_ref(v_format_21_);
lean_dec_ref(v_name_20_);
lean_dec_ref(v_invalid_13_);
v_a_99_ = lean_ctor_get(v___x_24_, 0);
v_isSharedCheck_114_ = !lean_is_exclusive(v___x_24_);
if (v_isSharedCheck_114_ == 0)
{
v___x_101_ = v___x_24_;
v_isShared_102_ = v_isSharedCheck_114_;
goto v_resetjp_100_;
}
else
{
lean_inc(v_a_99_);
lean_dec(v___x_24_);
v___x_101_ = lean_box(0);
v_isShared_102_ = v_isSharedCheck_114_;
goto v_resetjp_100_;
}
v_resetjp_100_:
{
if (lean_obj_tag(v_a_99_) == 11)
{
lean_object* v___x_103_; lean_object* v___x_105_; 
lean_dec_ref_known(v_a_99_, 2);
v___x_103_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__5));
if (v_isShared_102_ == 0)
{
lean_ctor_set_tag(v___x_101_, 0);
lean_ctor_set(v___x_101_, 0, v___x_103_);
v___x_105_ = v___x_101_;
goto v_reusejp_104_;
}
else
{
lean_object* v_reuseFailAlloc_106_; 
v_reuseFailAlloc_106_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_106_, 0, v___x_103_);
v___x_105_ = v_reuseFailAlloc_106_;
goto v_reusejp_104_;
}
v_reusejp_104_:
{
return v___x_105_;
}
}
else
{
lean_object* v___x_107_; lean_object* v___x_108_; lean_object* v___x_109_; lean_object* v___x_110_; lean_object* v___x_112_; 
v___x_107_ = lean_io_error_to_string(v_a_99_);
v___x_108_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_109_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_107_, v___x_108_);
v___x_110_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_110_, 0, v___x_109_);
if (v_isShared_102_ == 0)
{
lean_ctor_set_tag(v___x_101_, 0);
lean_ctor_set(v___x_101_, 0, v___x_110_);
v___x_112_ = v___x_101_;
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
}
v___jp_15_:
{
lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; lean_object* v___x_19_; 
v___x_16_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_17_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v_invalid_13_, v___x_16_);
v___x_18_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_18_, 0, v___x_17_);
v___x_19_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_19_, 0, v___x_18_);
return v___x_19_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___boxed(lean_object* v_file_115_, lean_object* v_root_116_, lean_object* v_invalid_117_, lean_object* v_a_118_){
_start:
{
lean_object* v_res_119_; 
v_res_119_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read(v_file_115_, v_root_116_, v_invalid_117_);
return v_res_119_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___redArg(lean_object* v_inst_120_, lean_object* v_encode_121_, lean_object* v_value_122_){
_start:
{
lean_object* v___x_123_; 
lean_inc(v_value_122_);
v___x_123_ = lean_apply_1(v_inst_120_, v_value_122_);
if (lean_obj_tag(v___x_123_) == 0)
{
lean_object* v___x_124_; 
lean_dec_ref_known(v___x_123_, 1);
lean_dec_ref(v_encode_121_);
v___x_124_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(v_value_122_);
return v___x_124_;
}
else
{
lean_object* v_a_125_; lean_object* v_doc_126_; lean_object* v___x_127_; uint8_t v___x_128_; 
v_a_125_ = lean_ctor_get(v___x_123_, 0);
lean_inc(v_a_125_);
lean_dec_ref_known(v___x_123_, 1);
v_doc_126_ = lean_apply_1(v_encode_121_, v_a_125_);
lean_inc_ref(v_doc_126_);
v___x_127_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v_doc_126_);
v___x_128_ = l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(v___x_127_, v_value_122_);
lean_dec(v___x_127_);
if (v___x_128_ == 0)
{
lean_object* v___x_129_; 
lean_dec_ref(v_doc_126_);
v___x_129_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(v_value_122_);
return v___x_129_;
}
else
{
lean_dec(v_value_122_);
return v_doc_126_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc(lean_object* v_00_u03b1_130_, lean_object* v_inst_131_, lean_object* v_encode_132_, lean_object* v_value_133_){
_start:
{
lean_object* v___x_134_; 
v___x_134_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___redArg(v_inst_131_, v_encode_132_, v_value_133_);
return v___x_134_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2(lean_object* v_lang_135_, lean_object* v_as_136_, size_t v_i_137_, size_t v_stop_138_, lean_object* v_b_139_){
_start:
{
lean_object* v___y_141_; uint8_t v___x_145_; 
v___x_145_ = lean_usize_dec_eq(v_i_137_, v_stop_138_);
if (v___x_145_ == 0)
{
lean_object* v___x_146_; lean_object* v_fst_147_; uint8_t v___x_148_; 
v___x_146_ = lean_array_uget_borrowed(v_as_136_, v_i_137_);
v_fst_147_ = lean_ctor_get(v___x_146_, 0);
v___x_148_ = lean_string_dec_eq(v_fst_147_, v_lang_135_);
if (v___x_148_ == 0)
{
lean_object* v___x_149_; 
lean_inc(v___x_146_);
v___x_149_ = lean_array_push(v_b_139_, v___x_146_);
v___y_141_ = v___x_149_;
goto v___jp_140_;
}
else
{
v___y_141_ = v_b_139_;
goto v___jp_140_;
}
}
else
{
return v_b_139_;
}
v___jp_140_:
{
size_t v___x_142_; size_t v___x_143_; 
v___x_142_ = ((size_t)1ULL);
v___x_143_ = lean_usize_add(v_i_137_, v___x_142_);
v_i_137_ = v___x_143_;
v_b_139_ = v___y_141_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2___boxed(lean_object* v_lang_150_, lean_object* v_as_151_, lean_object* v_i_152_, lean_object* v_stop_153_, lean_object* v_b_154_){
_start:
{
size_t v_i_boxed_155_; size_t v_stop_boxed_156_; lean_object* v_res_157_; 
v_i_boxed_155_ = lean_unbox_usize(v_i_152_);
lean_dec(v_i_152_);
v_stop_boxed_156_ = lean_unbox_usize(v_stop_153_);
lean_dec(v_stop_153_);
v_res_157_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2(v_lang_150_, v_as_151_, v_i_boxed_155_, v_stop_boxed_156_, v_b_154_);
lean_dec_ref(v_as_151_);
lean_dec_ref(v_lang_150_);
return v_res_157_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0(lean_object* v_decode_158_, size_t v_sz_159_, size_t v_i_160_, lean_object* v_bs_161_){
_start:
{
uint8_t v___x_162_; 
v___x_162_ = lean_usize_dec_lt(v_i_160_, v_sz_159_);
if (v___x_162_ == 0)
{
lean_dec_ref(v_decode_158_);
return v_bs_161_;
}
else
{
lean_object* v_v_163_; lean_object* v_fst_164_; lean_object* v_snd_165_; lean_object* v___x_167_; uint8_t v_isShared_168_; uint8_t v_isSharedCheck_179_; 
v_v_163_ = lean_array_uget(v_bs_161_, v_i_160_);
v_fst_164_ = lean_ctor_get(v_v_163_, 0);
v_snd_165_ = lean_ctor_get(v_v_163_, 1);
v_isSharedCheck_179_ = !lean_is_exclusive(v_v_163_);
if (v_isSharedCheck_179_ == 0)
{
v___x_167_ = v_v_163_;
v_isShared_168_ = v_isSharedCheck_179_;
goto v_resetjp_166_;
}
else
{
lean_inc(v_snd_165_);
lean_inc(v_fst_164_);
lean_dec(v_v_163_);
v___x_167_ = lean_box(0);
v_isShared_168_ = v_isSharedCheck_179_;
goto v_resetjp_166_;
}
v_resetjp_166_:
{
lean_object* v___x_169_; lean_object* v_bs_x27_170_; lean_object* v___x_171_; lean_object* v___x_173_; 
v___x_169_ = lean_unsigned_to_nat(0u);
v_bs_x27_170_ = lean_array_uset(v_bs_161_, v_i_160_, v___x_169_);
lean_inc_ref(v_decode_158_);
v___x_171_ = lean_apply_1(v_decode_158_, v_snd_165_);
if (v_isShared_168_ == 0)
{
lean_ctor_set(v___x_167_, 1, v___x_171_);
v___x_173_ = v___x_167_;
goto v_reusejp_172_;
}
else
{
lean_object* v_reuseFailAlloc_178_; 
v_reuseFailAlloc_178_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_178_, 0, v_fst_164_);
lean_ctor_set(v_reuseFailAlloc_178_, 1, v___x_171_);
v___x_173_ = v_reuseFailAlloc_178_;
goto v_reusejp_172_;
}
v_reusejp_172_:
{
size_t v___x_174_; size_t v___x_175_; lean_object* v___x_176_; 
v___x_174_ = ((size_t)1ULL);
v___x_175_ = lean_usize_add(v_i_160_, v___x_174_);
v___x_176_ = lean_array_uset(v_bs_x27_170_, v_i_160_, v___x_173_);
v_i_160_ = v___x_175_;
v_bs_161_ = v___x_176_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0___boxed(lean_object* v_decode_180_, lean_object* v_sz_181_, lean_object* v_i_182_, lean_object* v_bs_183_){
_start:
{
size_t v_sz_boxed_184_; size_t v_i_boxed_185_; lean_object* v_res_186_; 
v_sz_boxed_184_ = lean_unbox_usize(v_sz_181_);
lean_dec(v_sz_181_);
v_i_boxed_185_ = lean_unbox_usize(v_i_182_);
lean_dec(v_i_182_);
v_res_186_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0(v_decode_180_, v_sz_boxed_184_, v_i_boxed_185_, v_bs_183_);
return v_res_186_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(lean_object* v_x1_187_, lean_object* v_x2_188_){
_start:
{
lean_object* v_fst_189_; lean_object* v_fst_190_; uint8_t v___x_191_; 
v_fst_189_ = lean_ctor_get(v_x1_187_, 0);
v_fst_190_ = lean_ctor_get(v_x2_188_, 0);
v___x_191_ = lean_string_dec_lt(v_fst_189_, v_fst_190_);
return v___x_191_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0___boxed(lean_object* v_x1_192_, lean_object* v_x2_193_){
_start:
{
uint8_t v_res_194_; lean_object* v_r_195_; 
v_res_194_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(v_x1_192_, v_x2_193_);
lean_dec_ref(v_x2_193_);
lean_dec_ref(v_x1_192_);
v_r_195_ = lean_box(v_res_194_);
return v_r_195_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg(lean_object* v_hi_196_, lean_object* v_pivot_197_, lean_object* v_as_198_, lean_object* v_i_199_, lean_object* v_k_200_){
_start:
{
uint8_t v___x_201_; 
v___x_201_ = lean_nat_dec_lt(v_k_200_, v_hi_196_);
if (v___x_201_ == 0)
{
lean_object* v___x_202_; lean_object* v___x_203_; 
lean_dec(v_k_200_);
v___x_202_ = lean_array_fswap(v_as_198_, v_i_199_, v_hi_196_);
v___x_203_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_203_, 0, v_i_199_);
lean_ctor_set(v___x_203_, 1, v___x_202_);
return v___x_203_;
}
else
{
lean_object* v___x_204_; lean_object* v_fst_205_; lean_object* v_fst_206_; uint8_t v___x_207_; 
v___x_204_ = lean_array_fget_borrowed(v_as_198_, v_k_200_);
v_fst_205_ = lean_ctor_get(v___x_204_, 0);
v_fst_206_ = lean_ctor_get(v_pivot_197_, 0);
v___x_207_ = lean_string_dec_lt(v_fst_205_, v_fst_206_);
if (v___x_207_ == 0)
{
lean_object* v___x_208_; lean_object* v___x_209_; 
v___x_208_ = lean_unsigned_to_nat(1u);
v___x_209_ = lean_nat_add(v_k_200_, v___x_208_);
lean_dec(v_k_200_);
v_k_200_ = v___x_209_;
goto _start;
}
else
{
lean_object* v___x_211_; lean_object* v___x_212_; lean_object* v___x_213_; lean_object* v___x_214_; 
v___x_211_ = lean_array_fswap(v_as_198_, v_i_199_, v_k_200_);
v___x_212_ = lean_unsigned_to_nat(1u);
v___x_213_ = lean_nat_add(v_i_199_, v___x_212_);
lean_dec(v_i_199_);
v___x_214_ = lean_nat_add(v_k_200_, v___x_212_);
lean_dec(v_k_200_);
v_as_198_ = v___x_211_;
v_i_199_ = v___x_213_;
v_k_200_ = v___x_214_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg___boxed(lean_object* v_hi_216_, lean_object* v_pivot_217_, lean_object* v_as_218_, lean_object* v_i_219_, lean_object* v_k_220_){
_start:
{
lean_object* v_res_221_; 
v_res_221_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg(v_hi_216_, v_pivot_217_, v_as_218_, v_i_219_, v_k_220_);
lean_dec_ref(v_pivot_217_);
lean_dec(v_hi_216_);
return v_res_221_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(lean_object* v_n_222_, lean_object* v_as_223_, lean_object* v_lo_224_, lean_object* v_hi_225_){
_start:
{
lean_object* v___y_227_; uint8_t v___x_237_; 
v___x_237_ = lean_nat_dec_lt(v_lo_224_, v_hi_225_);
if (v___x_237_ == 0)
{
lean_dec(v_lo_224_);
return v_as_223_;
}
else
{
lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v_mid_240_; lean_object* v___y_242_; lean_object* v___y_248_; lean_object* v___x_253_; lean_object* v___x_254_; uint8_t v___x_255_; 
v___x_238_ = lean_nat_add(v_lo_224_, v_hi_225_);
v___x_239_ = lean_unsigned_to_nat(1u);
v_mid_240_ = lean_nat_shiftr(v___x_238_, v___x_239_);
lean_dec(v___x_238_);
v___x_253_ = lean_array_fget_borrowed(v_as_223_, v_mid_240_);
v___x_254_ = lean_array_fget_borrowed(v_as_223_, v_lo_224_);
v___x_255_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(v___x_253_, v___x_254_);
if (v___x_255_ == 0)
{
v___y_248_ = v_as_223_;
goto v___jp_247_;
}
else
{
lean_object* v___x_256_; 
v___x_256_ = lean_array_fswap(v_as_223_, v_lo_224_, v_mid_240_);
v___y_248_ = v___x_256_;
goto v___jp_247_;
}
v___jp_241_:
{
lean_object* v___x_243_; lean_object* v___x_244_; uint8_t v___x_245_; 
v___x_243_ = lean_array_fget_borrowed(v___y_242_, v_mid_240_);
v___x_244_ = lean_array_fget_borrowed(v___y_242_, v_hi_225_);
v___x_245_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(v___x_243_, v___x_244_);
if (v___x_245_ == 0)
{
lean_dec(v_mid_240_);
v___y_227_ = v___y_242_;
goto v___jp_226_;
}
else
{
lean_object* v___x_246_; 
v___x_246_ = lean_array_fswap(v___y_242_, v_mid_240_, v_hi_225_);
lean_dec(v_mid_240_);
v___y_227_ = v___x_246_;
goto v___jp_226_;
}
}
v___jp_247_:
{
lean_object* v___x_249_; lean_object* v___x_250_; uint8_t v___x_251_; 
v___x_249_ = lean_array_fget_borrowed(v___y_248_, v_hi_225_);
v___x_250_ = lean_array_fget_borrowed(v___y_248_, v_lo_224_);
v___x_251_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___lam__0(v___x_249_, v___x_250_);
if (v___x_251_ == 0)
{
v___y_242_ = v___y_248_;
goto v___jp_241_;
}
else
{
lean_object* v___x_252_; 
v___x_252_ = lean_array_fswap(v___y_248_, v_lo_224_, v_hi_225_);
v___y_242_ = v___x_252_;
goto v___jp_241_;
}
}
}
v___jp_226_:
{
lean_object* v_pivot_228_; lean_object* v___x_229_; lean_object* v_fst_230_; lean_object* v_snd_231_; uint8_t v___x_232_; 
v_pivot_228_ = lean_array_fget(v___y_227_, v_hi_225_);
lean_inc_n(v_lo_224_, 2);
v___x_229_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg(v_hi_225_, v_pivot_228_, v___y_227_, v_lo_224_, v_lo_224_);
lean_dec(v_pivot_228_);
v_fst_230_ = lean_ctor_get(v___x_229_, 0);
lean_inc(v_fst_230_);
v_snd_231_ = lean_ctor_get(v___x_229_, 1);
lean_inc(v_snd_231_);
lean_dec_ref(v___x_229_);
v___x_232_ = lean_nat_dec_le(v_hi_225_, v_fst_230_);
if (v___x_232_ == 0)
{
lean_object* v___x_233_; lean_object* v___x_234_; lean_object* v___x_235_; 
v___x_233_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(v_n_222_, v_snd_231_, v_lo_224_, v_fst_230_);
v___x_234_ = lean_unsigned_to_nat(1u);
v___x_235_ = lean_nat_add(v_fst_230_, v___x_234_);
lean_dec(v_fst_230_);
v_as_223_ = v___x_233_;
v_lo_224_ = v___x_235_;
goto _start;
}
else
{
lean_dec(v_fst_230_);
lean_dec(v_lo_224_);
return v_snd_231_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg___boxed(lean_object* v_n_257_, lean_object* v_as_258_, lean_object* v_lo_259_, lean_object* v_hi_260_){
_start:
{
lean_object* v_res_261_; 
v_res_261_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(v_n_257_, v_as_258_, v_lo_259_, v_hi_260_);
lean_dec(v_hi_260_);
lean_dec(v_n_257_);
return v_res_261_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(lean_object* v_file_265_, lean_object* v_sections_266_, lean_object* v_lang_267_, lean_object* v_mine_268_, lean_object* v_decode_269_){
_start:
{
lean_object* v___y_271_; lean_object* v___y_297_; lean_object* v___y_298_; lean_object* v___y_299_; lean_object* v___y_300_; lean_object* v___y_303_; lean_object* v___y_304_; lean_object* v___y_305_; lean_object* v___y_306_; lean_object* v___x_308_; lean_object* v___y_310_; lean_object* v___y_311_; lean_object* v___y_319_; lean_object* v___x_329_; lean_object* v___x_330_; uint8_t v___x_331_; 
v___x_308_ = lean_unsigned_to_nat(0u);
v___x_329_ = lean_array_get_size(v_sections_266_);
v___x_330_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__4));
v___x_331_ = lean_nat_dec_lt(v___x_308_, v___x_329_);
if (v___x_331_ == 0)
{
v___y_319_ = v___x_330_;
goto v___jp_318_;
}
else
{
uint8_t v___x_332_; 
v___x_332_ = lean_nat_dec_le(v___x_329_, v___x_329_);
if (v___x_332_ == 0)
{
if (v___x_331_ == 0)
{
v___y_319_ = v___x_330_;
goto v___jp_318_;
}
else
{
size_t v___x_333_; size_t v___x_334_; lean_object* v___x_335_; 
v___x_333_ = ((size_t)0ULL);
v___x_334_ = lean_usize_of_nat(v___x_329_);
v___x_335_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2(v_lang_267_, v_sections_266_, v___x_333_, v___x_334_, v___x_330_);
v___y_319_ = v___x_335_;
goto v___jp_318_;
}
}
else
{
size_t v___x_336_; size_t v___x_337_; lean_object* v___x_338_; 
v___x_336_ = ((size_t)0ULL);
v___x_337_ = lean_usize_of_nat(v___x_329_);
v___x_338_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_StateFile_render_spec__2(v_lang_267_, v_sections_266_, v___x_336_, v___x_337_, v___x_330_);
v___y_319_ = v___x_338_;
goto v___jp_318_;
}
}
v___jp_270_:
{
lean_object* v_format_272_; lean_object* v_version_273_; lean_object* v___x_274_; lean_object* v___x_275_; lean_object* v___x_276_; lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; lean_object* v___x_280_; lean_object* v___x_281_; lean_object* v___x_282_; lean_object* v___x_283_; lean_object* v___x_284_; lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v___x_289_; lean_object* v___x_290_; lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; 
v_format_272_ = lean_ctor_get(v_file_265_, 1);
lean_inc_ref(v_format_272_);
v_version_273_ = lean_ctor_get(v_file_265_, 2);
lean_inc(v_version_273_);
lean_dec_ref(v_file_265_);
v___x_274_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__7));
v___x_275_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_275_, 0, v_format_272_);
v___x_276_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_276_, 0, v___x_275_);
v___x_277_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_277_, 0, v___x_274_);
lean_ctor_set(v___x_277_, 1, v___x_276_);
v___x_278_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__6));
v___x_279_ = l_Lean_JsonNumber_fromNat(v_version_273_);
v___x_280_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_280_, 0, v___x_279_);
v___x_281_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_281_, 0, v___x_280_);
v___x_282_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_282_, 0, v___x_278_);
lean_ctor_set(v___x_282_, 1, v___x_281_);
v___x_283_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__3));
v___x_284_ = lean_array_to_list(v___y_271_);
v___x_285_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_285_, 0, v___x_284_);
v___x_286_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_286_, 0, v___x_283_);
lean_ctor_set(v___x_286_, 1, v___x_285_);
v___x_287_ = lean_box(0);
v___x_288_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_288_, 0, v___x_286_);
lean_ctor_set(v___x_288_, 1, v___x_287_);
v___x_289_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_289_, 0, v___x_282_);
lean_ctor_set(v___x_289_, 1, v___x_288_);
v___x_290_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_290_, 0, v___x_277_);
lean_ctor_set(v___x_290_, 1, v___x_289_);
v___x_291_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_291_, 0, v___x_290_);
v___x_292_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_293_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_render(v___x_291_, v___x_292_);
v___x_294_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0));
v___x_295_ = lean_string_append(v___x_293_, v___x_294_);
return v___x_295_;
}
v___jp_296_:
{
lean_object* v___x_301_; 
v___x_301_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(v___y_299_, v___y_298_, v___y_297_, v___y_300_);
lean_dec(v___y_300_);
lean_dec(v___y_299_);
v___y_271_ = v___x_301_;
goto v___jp_270_;
}
v___jp_302_:
{
uint8_t v___x_307_; 
v___x_307_ = lean_nat_dec_le(v___y_306_, v___y_303_);
if (v___x_307_ == 0)
{
lean_dec(v___y_303_);
lean_inc(v___y_306_);
v___y_297_ = v___y_306_;
v___y_298_ = v___y_304_;
v___y_299_ = v___y_305_;
v___y_300_ = v___y_306_;
goto v___jp_296_;
}
else
{
v___y_297_ = v___y_306_;
v___y_298_ = v___y_304_;
v___y_299_ = v___y_305_;
v___y_300_ = v___y_303_;
goto v___jp_296_;
}
}
v___jp_309_:
{
lean_object* v___x_312_; lean_object* v___x_313_; uint8_t v___x_314_; 
v___x_312_ = l_Array_append___redArg(v___y_310_, v___y_311_);
lean_dec_ref(v___y_311_);
v___x_313_ = lean_array_get_size(v___x_312_);
v___x_314_ = lean_nat_dec_eq(v___x_313_, v___x_308_);
if (v___x_314_ == 0)
{
lean_object* v___x_315_; lean_object* v___x_316_; uint8_t v___x_317_; 
v___x_315_ = lean_unsigned_to_nat(1u);
v___x_316_ = lean_nat_sub(v___x_313_, v___x_315_);
v___x_317_ = lean_nat_dec_le(v___x_308_, v___x_316_);
if (v___x_317_ == 0)
{
lean_inc(v___x_316_);
v___y_303_ = v___x_316_;
v___y_304_ = v___x_312_;
v___y_305_ = v___x_313_;
v___y_306_ = v___x_316_;
goto v___jp_302_;
}
else
{
v___y_303_ = v___x_316_;
v___y_304_ = v___x_312_;
v___y_305_ = v___x_313_;
v___y_306_ = v___x_308_;
goto v___jp_302_;
}
}
else
{
v___y_271_ = v___x_312_;
goto v___jp_270_;
}
}
v___jp_318_:
{
size_t v_sz_320_; size_t v___x_321_; lean_object* v_others_322_; 
v_sz_320_ = lean_array_size(v___y_319_);
v___x_321_ = ((size_t)0ULL);
v_others_322_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Project_StateFile_render_spec__0(v_decode_269_, v_sz_320_, v___x_321_, v___y_319_);
if (lean_obj_tag(v_mine_268_) == 0)
{
lean_object* v___x_323_; 
lean_dec_ref(v_lang_267_);
v___x_323_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__1));
v___y_310_ = v_others_322_;
v___y_311_ = v___x_323_;
goto v___jp_309_;
}
else
{
lean_object* v_val_324_; lean_object* v___x_325_; lean_object* v___x_326_; lean_object* v___x_327_; lean_object* v___x_328_; 
v_val_324_ = lean_ctor_get(v_mine_268_, 0);
lean_inc(v_val_324_);
v___x_325_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_325_, 0, v_lang_267_);
lean_ctor_set(v___x_325_, 1, v_val_324_);
v___x_326_ = lean_unsigned_to_nat(1u);
v___x_327_ = lean_mk_empty_array_with_capacity(v___x_326_);
v___x_328_ = lean_array_push(v___x_327_, v___x_325_);
v___y_310_ = v_others_322_;
v___y_311_ = v___x_328_;
goto v___jp_309_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___boxed(lean_object* v_file_339_, lean_object* v_sections_340_, lean_object* v_lang_341_, lean_object* v_mine_342_, lean_object* v_decode_343_){
_start:
{
lean_object* v_res_344_; 
v_res_344_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(v_file_339_, v_sections_340_, v_lang_341_, v_mine_342_, v_decode_343_);
lean_dec(v_mine_342_);
lean_dec_ref(v_sections_340_);
return v_res_344_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1(lean_object* v_n_345_, lean_object* v_as_346_, lean_object* v_lo_347_, lean_object* v_hi_348_, lean_object* v_w_349_, lean_object* v_hlo_350_, lean_object* v_hhi_351_){
_start:
{
lean_object* v___x_352_; 
v___x_352_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___redArg(v_n_345_, v_as_346_, v_lo_347_, v_hi_348_);
return v___x_352_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1___boxed(lean_object* v_n_353_, lean_object* v_as_354_, lean_object* v_lo_355_, lean_object* v_hi_356_, lean_object* v_w_357_, lean_object* v_hlo_358_, lean_object* v_hhi_359_){
_start:
{
lean_object* v_res_360_; 
v_res_360_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1(v_n_353_, v_as_354_, v_lo_355_, v_hi_356_, v_w_357_, v_hlo_358_, v_hhi_359_);
lean_dec(v_hi_356_);
lean_dec(v_n_353_);
return v_res_360_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1(lean_object* v_n_361_, lean_object* v_lo_362_, lean_object* v_hi_363_, lean_object* v_hhi_364_, lean_object* v_pivot_365_, lean_object* v_as_366_, lean_object* v_i_367_, lean_object* v_k_368_, lean_object* v_ilo_369_, lean_object* v_ik_370_, lean_object* v_w_371_){
_start:
{
lean_object* v___x_372_; 
v___x_372_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___redArg(v_hi_363_, v_pivot_365_, v_as_366_, v_i_367_, v_k_368_);
return v___x_372_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1___boxed(lean_object* v_n_373_, lean_object* v_lo_374_, lean_object* v_hi_375_, lean_object* v_hhi_376_, lean_object* v_pivot_377_, lean_object* v_as_378_, lean_object* v_i_379_, lean_object* v_k_380_, lean_object* v_ilo_381_, lean_object* v_ik_382_, lean_object* v_w_383_){
_start:
{
lean_object* v_res_384_; 
v_res_384_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Project_StateFile_render_spec__1_spec__1(v_n_373_, v_lo_374_, v_hi_375_, v_hhi_376_, v_pivot_377_, v_as_378_, v_i_379_, v_k_380_, v_ilo_381_, v_ik_382_, v_w_383_);
lean_dec_ref(v_pivot_377_);
lean_dec(v_hi_375_);
lean_dec(v_lo_374_);
lean_dec(v_n_373_);
return v_res_384_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0(lean_object* v_snd_385_, lean_object* v___x_386_, lean_object* v_____r_387_){
_start:
{
lean_object* v___x_389_; 
lean_inc(v_snd_385_);
v___x_389_ = l_System_FilePath_parent(v_snd_385_);
if (lean_obj_tag(v___x_389_) == 1)
{
lean_object* v_val_390_; lean_object* v___x_392_; uint8_t v_isShared_393_; uint8_t v_isSharedCheck_399_; 
lean_dec(v_snd_385_);
v_val_390_ = lean_ctor_get(v___x_389_, 0);
v_isSharedCheck_399_ = !lean_is_exclusive(v___x_389_);
if (v_isSharedCheck_399_ == 0)
{
v___x_392_ = v___x_389_;
v_isShared_393_ = v_isSharedCheck_399_;
goto v_resetjp_391_;
}
else
{
lean_inc(v_val_390_);
lean_dec(v___x_389_);
v___x_392_ = lean_box(0);
v_isShared_393_ = v_isSharedCheck_399_;
goto v_resetjp_391_;
}
v_resetjp_391_:
{
lean_object* v___x_394_; lean_object* v___x_396_; 
v___x_394_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_394_, 0, v___x_386_);
lean_ctor_set(v___x_394_, 1, v_val_390_);
if (v_isShared_393_ == 0)
{
lean_ctor_set(v___x_392_, 0, v___x_394_);
v___x_396_ = v___x_392_;
goto v_reusejp_395_;
}
else
{
lean_object* v_reuseFailAlloc_398_; 
v_reuseFailAlloc_398_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_398_, 0, v___x_394_);
v___x_396_ = v_reuseFailAlloc_398_;
goto v_reusejp_395_;
}
v_reusejp_395_:
{
lean_object* v___x_397_; 
v___x_397_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_397_, 0, v___x_396_);
return v___x_397_;
}
}
}
else
{
lean_object* v___x_400_; lean_object* v___x_401_; lean_object* v___x_402_; 
lean_dec(v___x_389_);
v___x_400_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_400_, 0, v___x_386_);
lean_ctor_set(v___x_400_, 1, v_snd_385_);
v___x_401_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_401_, 0, v___x_400_);
v___x_402_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_402_, 0, v___x_401_);
return v___x_402_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0___boxed(lean_object* v_snd_403_, lean_object* v___x_404_, lean_object* v_____r_405_, lean_object* v___y_406_){
_start:
{
lean_object* v_res_407_; 
v_res_407_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0(v_snd_403_, v___x_404_, v_____r_405_);
return v_res_407_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg(lean_object* v_root_409_, lean_object* v_a_410_){
_start:
{
lean_object* v___y_413_; lean_object* v_snd_433_; lean_object* v___x_435_; uint8_t v_isShared_436_; uint8_t v_isSharedCheck_484_; 
v_snd_433_ = lean_ctor_get(v_a_410_, 1);
v_isSharedCheck_484_ = !lean_is_exclusive(v_a_410_);
if (v_isSharedCheck_484_ == 0)
{
lean_object* v_unused_485_; 
v_unused_485_ = lean_ctor_get(v_a_410_, 0);
lean_dec(v_unused_485_);
v___x_435_ = v_a_410_;
v_isShared_436_ = v_isSharedCheck_484_;
goto v_resetjp_434_;
}
else
{
lean_inc(v_snd_433_);
lean_dec(v_a_410_);
v___x_435_ = lean_box(0);
v_isShared_436_ = v_isSharedCheck_484_;
goto v_resetjp_434_;
}
v___jp_412_:
{
if (lean_obj_tag(v___y_413_) == 0)
{
lean_object* v_a_414_; lean_object* v___x_416_; uint8_t v_isShared_417_; uint8_t v_isSharedCheck_424_; 
v_a_414_ = lean_ctor_get(v___y_413_, 0);
v_isSharedCheck_424_ = !lean_is_exclusive(v___y_413_);
if (v_isSharedCheck_424_ == 0)
{
v___x_416_ = v___y_413_;
v_isShared_417_ = v_isSharedCheck_424_;
goto v_resetjp_415_;
}
else
{
lean_inc(v_a_414_);
lean_dec(v___y_413_);
v___x_416_ = lean_box(0);
v_isShared_417_ = v_isSharedCheck_424_;
goto v_resetjp_415_;
}
v_resetjp_415_:
{
if (lean_obj_tag(v_a_414_) == 0)
{
lean_object* v_a_418_; lean_object* v___x_420_; 
v_a_418_ = lean_ctor_get(v_a_414_, 0);
lean_inc(v_a_418_);
lean_dec_ref_known(v_a_414_, 1);
if (v_isShared_417_ == 0)
{
lean_ctor_set(v___x_416_, 0, v_a_418_);
v___x_420_ = v___x_416_;
goto v_reusejp_419_;
}
else
{
lean_object* v_reuseFailAlloc_421_; 
v_reuseFailAlloc_421_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_421_, 0, v_a_418_);
v___x_420_ = v_reuseFailAlloc_421_;
goto v_reusejp_419_;
}
v_reusejp_419_:
{
return v___x_420_;
}
}
else
{
lean_object* v_a_422_; 
lean_del_object(v___x_416_);
v_a_422_ = lean_ctor_get(v_a_414_, 0);
lean_inc(v_a_422_);
lean_dec_ref_known(v_a_414_, 1);
v_a_410_ = v_a_422_;
goto _start;
}
}
}
else
{
lean_object* v_a_425_; lean_object* v___x_427_; uint8_t v_isShared_428_; uint8_t v_isSharedCheck_432_; 
v_a_425_ = lean_ctor_get(v___y_413_, 0);
v_isSharedCheck_432_ = !lean_is_exclusive(v___y_413_);
if (v_isSharedCheck_432_ == 0)
{
v___x_427_ = v___y_413_;
v_isShared_428_ = v_isSharedCheck_432_;
goto v_resetjp_426_;
}
else
{
lean_inc(v_a_425_);
lean_dec(v___y_413_);
v___x_427_ = lean_box(0);
v_isShared_428_ = v_isSharedCheck_432_;
goto v_resetjp_426_;
}
v_resetjp_426_:
{
lean_object* v___x_430_; 
if (v_isShared_428_ == 0)
{
v___x_430_ = v___x_427_;
goto v_reusejp_429_;
}
else
{
lean_object* v_reuseFailAlloc_431_; 
v_reuseFailAlloc_431_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_431_, 0, v_a_425_);
v___x_430_ = v_reuseFailAlloc_431_;
goto v_reusejp_429_;
}
v_reusejp_429_:
{
return v___x_430_;
}
}
}
}
v_resetjp_434_:
{
lean_object* v___x_437_; uint8_t v___x_443_; 
v___x_437_ = lean_box(0);
v___x_443_ = lean_string_dec_eq(v_snd_433_, v_root_409_);
if (v___x_443_ == 0)
{
lean_object* v___x_444_; lean_object* v___x_445_; uint8_t v___x_446_; 
v___x_444_ = lean_string_length(v_root_409_);
v___x_445_ = lean_string_length(v_snd_433_);
v___x_446_ = lean_nat_dec_lt(v___x_444_, v___x_445_);
if (v___x_446_ == 0)
{
goto v___jp_438_;
}
else
{
lean_object* v___x_447_; 
lean_del_object(v___x_435_);
v___x_447_ = lean_io_symlink_metadata(v_snd_433_);
if (lean_obj_tag(v___x_447_) == 0)
{
lean_object* v_a_448_; lean_object* v___x_450_; uint8_t v_isShared_451_; uint8_t v_isSharedCheck_467_; 
v_a_448_ = lean_ctor_get(v___x_447_, 0);
v_isSharedCheck_467_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_467_ == 0)
{
v___x_450_ = v___x_447_;
v_isShared_451_ = v_isSharedCheck_467_;
goto v_resetjp_449_;
}
else
{
lean_inc(v_a_448_);
lean_dec(v___x_447_);
v___x_450_ = lean_box(0);
v_isShared_451_ = v_isSharedCheck_467_;
goto v_resetjp_449_;
}
v_resetjp_449_:
{
uint8_t v_type_452_; uint8_t v___x_453_; uint8_t v___x_454_; 
v_type_452_ = lean_ctor_get_uint8(v_a_448_, sizeof(void*)*2 + 16);
lean_dec(v_a_448_);
v___x_453_ = 0;
v___x_454_ = l_IO_FS_instBEqFileType_beq(v_type_452_, v___x_453_);
if (v___x_454_ == 0)
{
lean_object* v___x_455_; lean_object* v___x_456_; lean_object* v___x_457_; lean_object* v___x_458_; lean_object* v___x_459_; lean_object* v___x_460_; lean_object* v___x_461_; lean_object* v___x_463_; 
v___x_455_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___closed__0));
v___x_456_ = lean_string_append(v___x_455_, v_snd_433_);
v___x_457_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_458_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_456_, v___x_457_);
v___x_459_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_459_, 0, v___x_458_);
v___x_460_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_460_, 0, v___x_459_);
v___x_461_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_461_, 0, v___x_460_);
lean_ctor_set(v___x_461_, 1, v_snd_433_);
if (v_isShared_451_ == 0)
{
lean_ctor_set(v___x_450_, 0, v___x_461_);
v___x_463_ = v___x_450_;
goto v_reusejp_462_;
}
else
{
lean_object* v_reuseFailAlloc_464_; 
v_reuseFailAlloc_464_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_464_, 0, v___x_461_);
v___x_463_ = v_reuseFailAlloc_464_;
goto v_reusejp_462_;
}
v_reusejp_462_:
{
return v___x_463_;
}
}
else
{
lean_object* v___x_465_; lean_object* v___x_466_; 
lean_del_object(v___x_450_);
v___x_465_ = lean_box(0);
v___x_466_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0(v_snd_433_, v___x_437_, v___x_465_);
v___y_413_ = v___x_466_;
goto v___jp_412_;
}
}
}
else
{
lean_object* v_a_468_; lean_object* v___x_470_; uint8_t v_isShared_471_; uint8_t v_isSharedCheck_483_; 
v_a_468_ = lean_ctor_get(v___x_447_, 0);
v_isSharedCheck_483_ = !lean_is_exclusive(v___x_447_);
if (v_isSharedCheck_483_ == 0)
{
v___x_470_ = v___x_447_;
v_isShared_471_ = v_isSharedCheck_483_;
goto v_resetjp_469_;
}
else
{
lean_inc(v_a_468_);
lean_dec(v___x_447_);
v___x_470_ = lean_box(0);
v_isShared_471_ = v_isSharedCheck_483_;
goto v_resetjp_469_;
}
v_resetjp_469_:
{
if (lean_obj_tag(v_a_468_) == 11)
{
lean_object* v___x_472_; lean_object* v___x_473_; 
lean_dec_ref_known(v_a_468_, 2);
lean_del_object(v___x_470_);
v___x_472_ = lean_box(0);
v___x_473_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___lam__0(v_snd_433_, v___x_437_, v___x_472_);
v___y_413_ = v___x_473_;
goto v___jp_412_;
}
else
{
lean_object* v___x_474_; lean_object* v___x_475_; lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; lean_object* v___x_481_; 
v___x_474_ = lean_io_error_to_string(v_a_468_);
v___x_475_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_476_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_474_, v___x_475_);
v___x_477_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_477_, 0, v___x_476_);
v___x_478_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_478_, 0, v___x_477_);
v___x_479_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_479_, 0, v___x_478_);
lean_ctor_set(v___x_479_, 1, v_snd_433_);
if (v_isShared_471_ == 0)
{
lean_ctor_set_tag(v___x_470_, 0);
lean_ctor_set(v___x_470_, 0, v___x_479_);
v___x_481_ = v___x_470_;
goto v_reusejp_480_;
}
else
{
lean_object* v_reuseFailAlloc_482_; 
v_reuseFailAlloc_482_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_482_, 0, v___x_479_);
v___x_481_ = v_reuseFailAlloc_482_;
goto v_reusejp_480_;
}
v_reusejp_480_:
{
return v___x_481_;
}
}
}
}
}
}
else
{
goto v___jp_438_;
}
v___jp_438_:
{
lean_object* v___x_440_; 
if (v_isShared_436_ == 0)
{
lean_ctor_set(v___x_435_, 0, v___x_437_);
v___x_440_ = v___x_435_;
goto v_reusejp_439_;
}
else
{
lean_object* v_reuseFailAlloc_442_; 
v_reuseFailAlloc_442_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_442_, 0, v___x_437_);
lean_ctor_set(v_reuseFailAlloc_442_, 1, v_snd_433_);
v___x_440_ = v_reuseFailAlloc_442_;
goto v_reusejp_439_;
}
v_reusejp_439_:
{
lean_object* v___x_441_; 
v___x_441_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_441_, 0, v___x_440_);
return v___x_441_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg___boxed(lean_object* v_root_486_, lean_object* v_a_487_, lean_object* v___y_488_){
_start:
{
lean_object* v_res_489_; 
v_res_489_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg(v_root_486_, v_a_487_);
lean_dec_ref(v_root_486_);
return v_res_489_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory(lean_object* v_root_492_, lean_object* v_path_493_){
_start:
{
lean_object* v___x_495_; lean_object* v___x_496_; lean_object* v___x_497_; 
v___x_495_ = lean_box(0);
v___x_496_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_496_, 0, v___x_495_);
lean_ctor_set(v___x_496_, 1, v_path_493_);
v___x_497_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg(v_root_492_, v___x_496_);
if (lean_obj_tag(v___x_497_) == 0)
{
lean_object* v_a_498_; lean_object* v___x_500_; uint8_t v_isShared_501_; uint8_t v_isSharedCheck_511_; 
v_a_498_ = lean_ctor_get(v___x_497_, 0);
v_isSharedCheck_511_ = !lean_is_exclusive(v___x_497_);
if (v_isSharedCheck_511_ == 0)
{
v___x_500_ = v___x_497_;
v_isShared_501_ = v_isSharedCheck_511_;
goto v_resetjp_499_;
}
else
{
lean_inc(v_a_498_);
lean_dec(v___x_497_);
v___x_500_ = lean_box(0);
v_isShared_501_ = v_isSharedCheck_511_;
goto v_resetjp_499_;
}
v_resetjp_499_:
{
lean_object* v_fst_502_; 
v_fst_502_ = lean_ctor_get(v_a_498_, 0);
lean_inc(v_fst_502_);
lean_dec(v_a_498_);
if (lean_obj_tag(v_fst_502_) == 0)
{
lean_object* v___x_503_; lean_object* v___x_505_; 
v___x_503_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0));
if (v_isShared_501_ == 0)
{
lean_ctor_set(v___x_500_, 0, v___x_503_);
v___x_505_ = v___x_500_;
goto v_reusejp_504_;
}
else
{
lean_object* v_reuseFailAlloc_506_; 
v_reuseFailAlloc_506_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_506_, 0, v___x_503_);
v___x_505_ = v_reuseFailAlloc_506_;
goto v_reusejp_504_;
}
v_reusejp_504_:
{
return v___x_505_;
}
}
else
{
lean_object* v_val_507_; lean_object* v___x_509_; 
v_val_507_ = lean_ctor_get(v_fst_502_, 0);
lean_inc(v_val_507_);
lean_dec_ref_known(v_fst_502_, 1);
if (v_isShared_501_ == 0)
{
lean_ctor_set(v___x_500_, 0, v_val_507_);
v___x_509_ = v___x_500_;
goto v_reusejp_508_;
}
else
{
lean_object* v_reuseFailAlloc_510_; 
v_reuseFailAlloc_510_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_510_, 0, v_val_507_);
v___x_509_ = v_reuseFailAlloc_510_;
goto v_reusejp_508_;
}
v_reusejp_508_:
{
return v___x_509_;
}
}
}
}
else
{
lean_object* v_a_512_; lean_object* v___x_514_; uint8_t v_isShared_515_; uint8_t v_isSharedCheck_519_; 
v_a_512_ = lean_ctor_get(v___x_497_, 0);
v_isSharedCheck_519_ = !lean_is_exclusive(v___x_497_);
if (v_isSharedCheck_519_ == 0)
{
v___x_514_ = v___x_497_;
v_isShared_515_ = v_isSharedCheck_519_;
goto v_resetjp_513_;
}
else
{
lean_inc(v_a_512_);
lean_dec(v___x_497_);
v___x_514_ = lean_box(0);
v_isShared_515_ = v_isSharedCheck_519_;
goto v_resetjp_513_;
}
v_resetjp_513_:
{
lean_object* v___x_517_; 
if (v_isShared_515_ == 0)
{
v___x_517_ = v___x_514_;
goto v_reusejp_516_;
}
else
{
lean_object* v_reuseFailAlloc_518_; 
v_reuseFailAlloc_518_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_518_, 0, v_a_512_);
v___x_517_ = v_reuseFailAlloc_518_;
goto v_reusejp_516_;
}
v_reusejp_516_:
{
return v___x_517_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___boxed(lean_object* v_root_520_, lean_object* v_path_521_, lean_object* v_a_522_){
_start:
{
lean_object* v_res_523_; 
v_res_523_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory(v_root_520_, v_path_521_);
lean_dec_ref(v_root_520_);
return v_res_523_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0(lean_object* v_root_524_, lean_object* v_inst_525_, lean_object* v_a_526_){
_start:
{
lean_object* v___x_528_; 
v___x_528_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___redArg(v_root_524_, v_a_526_);
return v___x_528_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0___boxed(lean_object* v_root_529_, lean_object* v_inst_530_, lean_object* v_a_531_, lean_object* v___y_532_){
_start:
{
lean_object* v_res_533_; 
v_res_533_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Project_checkDirectory_spec__0(v_root_529_, v_inst_530_, v_a_531_);
lean_dec_ref(v_root_529_);
return v_res_533_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0(lean_object* v_x_535_){
_start:
{
if (lean_obj_tag(v_x_535_) == 0)
{
uint8_t v___x_536_; 
v___x_536_ = 0;
return v___x_536_;
}
else
{
lean_object* v_head_537_; lean_object* v_tail_538_; lean_object* v___x_539_; uint8_t v___x_540_; 
v_head_537_ = lean_ctor_get(v_x_535_, 0);
v_tail_538_ = lean_ctor_get(v_x_535_, 1);
v___x_539_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___closed__0));
v___x_540_ = lean_string_dec_eq(v_head_537_, v___x_539_);
if (v___x_540_ == 0)
{
lean_object* v___x_541_; lean_object* v___x_542_; uint8_t v___x_543_; 
v___x_541_ = lean_string_utf8_byte_size(v_head_537_);
v___x_542_ = lean_unsigned_to_nat(0u);
v___x_543_ = lean_nat_dec_eq(v___x_541_, v___x_542_);
if (v___x_543_ == 0)
{
v_x_535_ = v_tail_538_;
goto _start;
}
else
{
return v___x_543_;
}
}
else
{
return v___x_540_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0___boxed(lean_object* v_x_545_){
_start:
{
uint8_t v_res_546_; lean_object* v_r_547_; 
v_res_546_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0(v_x_545_);
lean_dec(v_x_545_);
v_r_547_ = lean_box(v_res_546_);
return v_r_547_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6(void){
_start:
{
lean_object* v___x_554_; lean_object* v___x_555_; 
v___x_554_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__5));
v___x_555_ = lean_string_utf8_byte_size(v___x_554_);
return v___x_555_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(lean_object* v_root_556_, lean_object* v_name_557_){
_start:
{
lean_object* v___y_572_; lean_object* v___y_573_; uint8_t v___y_621_; uint8_t v___x_634_; 
lean_inc_ref(v_name_557_);
v___x_634_ = l_System_FilePath_isAbsolute(v_name_557_);
if (v___x_634_ == 0)
{
lean_object* v___x_635_; lean_object* v___x_636_; lean_object* v___x_637_; uint8_t v___x_638_; 
v___x_635_ = lean_unsigned_to_nat(0u);
v___x_636_ = lean_string_utf8_byte_size(v_name_557_);
lean_inc_ref(v_name_557_);
v___x_637_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_637_, 0, v_name_557_);
lean_ctor_set(v___x_637_, 1, v___x_635_);
lean_ctor_set(v___x_637_, 2, v___x_636_);
v___x_638_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(v___x_637_);
lean_dec_ref_known(v___x_637_, 3);
v___y_621_ = v___x_638_;
goto v___jp_620_;
}
else
{
v___y_621_ = v___x_634_;
goto v___jp_620_;
}
v___jp_559_:
{
lean_object* v___x_560_; lean_object* v___x_561_; lean_object* v___x_562_; lean_object* v___x_563_; lean_object* v___x_564_; lean_object* v___x_565_; lean_object* v___x_566_; lean_object* v___x_567_; 
v___x_560_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__0));
v___x_561_ = lean_string_append(v___x_560_, v_name_557_);
lean_dec_ref(v_name_557_);
v___x_562_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__1));
v___x_563_ = lean_string_append(v___x_561_, v___x_562_);
v___x_564_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_565_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_563_, v___x_564_);
v___x_566_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_566_, 0, v___x_565_);
v___x_567_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_567_, 0, v___x_566_);
return v___x_567_;
}
v___jp_568_:
{
lean_object* v___x_569_; lean_object* v___x_570_; 
v___x_569_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0));
v___x_570_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_570_, 0, v___x_569_);
return v___x_570_;
}
v___jp_571_:
{
lean_object* v___x_574_; 
v___x_574_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory(v_root_556_, v___y_573_);
lean_dec_ref(v_root_556_);
if (lean_obj_tag(v___x_574_) == 0)
{
lean_object* v_a_575_; 
v_a_575_ = lean_ctor_get(v___x_574_, 0);
lean_inc(v_a_575_);
if (lean_obj_tag(v_a_575_) == 0)
{
lean_dec_ref_known(v_a_575_, 1);
lean_dec_ref(v___y_572_);
return v___x_574_;
}
else
{
lean_object* v___x_577_; uint8_t v_isShared_578_; uint8_t v_isSharedCheck_612_; 
lean_dec(v_a_575_);
v_isSharedCheck_612_ = !lean_is_exclusive(v___x_574_);
if (v_isSharedCheck_612_ == 0)
{
lean_object* v_unused_613_; 
v_unused_613_ = lean_ctor_get(v___x_574_, 0);
lean_dec(v_unused_613_);
v___x_577_ = v___x_574_;
v_isShared_578_ = v_isSharedCheck_612_;
goto v_resetjp_576_;
}
else
{
lean_dec(v___x_574_);
v___x_577_ = lean_box(0);
v_isShared_578_ = v_isSharedCheck_612_;
goto v_resetjp_576_;
}
v_resetjp_576_:
{
lean_object* v___x_579_; 
v___x_579_ = lean_io_symlink_metadata(v___y_572_);
if (lean_obj_tag(v___x_579_) == 0)
{
lean_object* v_a_580_; lean_object* v___x_582_; uint8_t v_isShared_583_; uint8_t v_isSharedCheck_597_; 
v_a_580_ = lean_ctor_get(v___x_579_, 0);
v_isSharedCheck_597_ = !lean_is_exclusive(v___x_579_);
if (v_isSharedCheck_597_ == 0)
{
v___x_582_ = v___x_579_;
v_isShared_583_ = v_isSharedCheck_597_;
goto v_resetjp_581_;
}
else
{
lean_inc(v_a_580_);
lean_dec(v___x_579_);
v___x_582_ = lean_box(0);
v_isShared_583_ = v_isSharedCheck_597_;
goto v_resetjp_581_;
}
v_resetjp_581_:
{
uint8_t v_type_584_; uint8_t v___x_585_; uint8_t v___x_586_; 
v_type_584_ = lean_ctor_get_uint8(v_a_580_, sizeof(void*)*2 + 16);
lean_dec(v_a_580_);
v___x_585_ = 1;
v___x_586_ = l_IO_FS_instBEqFileType_beq(v_type_584_, v___x_585_);
if (v___x_586_ == 0)
{
lean_object* v___x_587_; lean_object* v___x_588_; lean_object* v___x_589_; lean_object* v___x_590_; lean_object* v___x_592_; 
v___x_587_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__2));
v___x_588_ = lean_string_append(v___x_587_, v___y_572_);
lean_dec_ref(v___y_572_);
v___x_589_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_590_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_588_, v___x_589_);
if (v_isShared_578_ == 0)
{
lean_ctor_set(v___x_577_, 0, v___x_590_);
v___x_592_ = v___x_577_;
goto v_reusejp_591_;
}
else
{
lean_object* v_reuseFailAlloc_596_; 
v_reuseFailAlloc_596_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_596_, 0, v___x_590_);
v___x_592_ = v_reuseFailAlloc_596_;
goto v_reusejp_591_;
}
v_reusejp_591_:
{
lean_object* v___x_594_; 
if (v_isShared_583_ == 0)
{
lean_ctor_set(v___x_582_, 0, v___x_592_);
v___x_594_ = v___x_582_;
goto v_reusejp_593_;
}
else
{
lean_object* v_reuseFailAlloc_595_; 
v_reuseFailAlloc_595_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_595_, 0, v___x_592_);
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
lean_del_object(v___x_582_);
lean_del_object(v___x_577_);
lean_dec_ref(v___y_572_);
goto v___jp_568_;
}
}
}
else
{
lean_object* v_a_598_; lean_object* v___x_600_; uint8_t v_isShared_601_; uint8_t v_isSharedCheck_611_; 
lean_dec_ref(v___y_572_);
v_a_598_ = lean_ctor_get(v___x_579_, 0);
v_isSharedCheck_611_ = !lean_is_exclusive(v___x_579_);
if (v_isSharedCheck_611_ == 0)
{
v___x_600_ = v___x_579_;
v_isShared_601_ = v_isSharedCheck_611_;
goto v_resetjp_599_;
}
else
{
lean_inc(v_a_598_);
lean_dec(v___x_579_);
v___x_600_ = lean_box(0);
v_isShared_601_ = v_isSharedCheck_611_;
goto v_resetjp_599_;
}
v_resetjp_599_:
{
if (lean_obj_tag(v_a_598_) == 11)
{
lean_dec_ref_known(v_a_598_, 2);
lean_del_object(v___x_600_);
lean_del_object(v___x_577_);
goto v___jp_568_;
}
else
{
lean_object* v___x_602_; lean_object* v___x_603_; lean_object* v___x_604_; lean_object* v___x_606_; 
v___x_602_ = lean_io_error_to_string(v_a_598_);
v___x_603_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_604_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_602_, v___x_603_);
if (v_isShared_578_ == 0)
{
lean_ctor_set(v___x_577_, 0, v___x_604_);
v___x_606_ = v___x_577_;
goto v_reusejp_605_;
}
else
{
lean_object* v_reuseFailAlloc_610_; 
v_reuseFailAlloc_610_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_610_, 0, v___x_604_);
v___x_606_ = v_reuseFailAlloc_610_;
goto v_reusejp_605_;
}
v_reusejp_605_:
{
lean_object* v___x_608_; 
if (v_isShared_601_ == 0)
{
lean_ctor_set_tag(v___x_600_, 0);
lean_ctor_set(v___x_600_, 0, v___x_606_);
v___x_608_ = v___x_600_;
goto v_reusejp_607_;
}
else
{
lean_object* v_reuseFailAlloc_609_; 
v_reuseFailAlloc_609_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_609_, 0, v___x_606_);
v___x_608_ = v_reuseFailAlloc_609_;
goto v_reusejp_607_;
}
v_reusejp_607_:
{
return v___x_608_;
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
lean_dec_ref(v___y_572_);
return v___x_574_;
}
}
v___jp_614_:
{
lean_object* v___x_615_; uint8_t v___x_616_; 
v___x_615_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__3));
v___x_616_ = lean_string_dec_eq(v_name_557_, v___x_615_);
if (v___x_616_ == 0)
{
lean_object* v_dest_617_; lean_object* v___x_618_; 
lean_inc_ref(v_root_556_);
v_dest_617_ = l_System_FilePath_join(v_root_556_, v_name_557_);
lean_inc_ref(v_dest_617_);
v___x_618_ = l_System_FilePath_parent(v_dest_617_);
if (lean_obj_tag(v___x_618_) == 0)
{
lean_inc_ref(v_root_556_);
v___y_572_ = v_dest_617_;
v___y_573_ = v_root_556_;
goto v___jp_571_;
}
else
{
lean_object* v_val_619_; 
v_val_619_ = lean_ctor_get(v___x_618_, 0);
lean_inc(v_val_619_);
lean_dec_ref_known(v___x_618_, 1);
v___y_572_ = v_dest_617_;
v___y_573_ = v_val_619_;
goto v___jp_571_;
}
}
else
{
lean_dec_ref(v_root_556_);
goto v___jp_559_;
}
}
v___jp_620_:
{
if (v___y_621_ == 0)
{
lean_object* v___x_622_; lean_object* v___x_623_; lean_object* v___x_624_; lean_object* v___x_625_; uint8_t v___x_626_; 
v___x_622_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__4));
v___x_623_ = lean_unsigned_to_nat(0u);
v___x_624_ = lean_box(0);
v___x_625_ = l_String_splitOnAux(v_name_557_, v___x_622_, v___x_623_, v___x_623_, v___x_623_, v___x_624_);
v___x_626_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Project_checkFile_spec__0(v___x_625_);
lean_dec(v___x_625_);
if (v___x_626_ == 0)
{
lean_object* v___x_627_; 
lean_inc_ref(v_name_557_);
v___x_627_ = l_System_FilePath_fileName(v_name_557_);
if (lean_obj_tag(v___x_627_) == 0)
{
lean_dec_ref(v_root_556_);
goto v___jp_559_;
}
else
{
lean_object* v___x_628_; lean_object* v___x_629_; lean_object* v___x_630_; uint8_t v___x_631_; 
lean_dec_ref_known(v___x_627_, 1);
v___x_628_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__5));
v___x_629_ = lean_string_utf8_byte_size(v_name_557_);
v___x_630_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__6);
v___x_631_ = lean_nat_dec_le(v___x_630_, v___x_629_);
if (v___x_631_ == 0)
{
goto v___jp_614_;
}
else
{
lean_object* v___x_632_; uint8_t v___x_633_; 
v___x_632_ = lean_nat_sub(v___x_629_, v___x_630_);
v___x_633_ = lean_string_memcmp(v_name_557_, v___x_628_, v___x_632_, v___x_623_, v___x_630_);
lean_dec(v___x_632_);
if (v___x_633_ == 0)
{
goto v___jp_614_;
}
else
{
lean_dec_ref(v_root_556_);
goto v___jp_559_;
}
}
}
}
else
{
lean_dec_ref(v_root_556_);
goto v___jp_559_;
}
}
else
{
lean_dec_ref(v_root_556_);
goto v___jp_559_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___boxed(lean_object* v_root_639_, lean_object* v_name_640_, lean_object* v_a_641_){
_start:
{
lean_object* v_res_642_; 
v_res_642_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(v_root_639_, v_name_640_);
return v_res_642_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(lean_object* v_dest_645_, lean_object* v_bytes_646_){
_start:
{
lean_object* v___y_649_; lean_object* v___y_650_; uint32_t v___x_669_; lean_object* v___y_671_; lean_object* v___x_693_; 
v___x_669_ = lean_io_process_get_pid();
lean_inc_ref(v_dest_645_);
v___x_693_ = l_System_FilePath_parent(v_dest_645_);
if (lean_obj_tag(v___x_693_) == 0)
{
lean_object* v___x_694_; 
v___x_694_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile___closed__3));
v___y_671_ = v___x_694_;
goto v___jp_670_;
}
else
{
lean_object* v_val_695_; 
v_val_695_ = lean_ctor_get(v___x_693_, 0);
lean_inc(v_val_695_);
lean_dec_ref_known(v___x_693_, 1);
v___y_671_ = v_val_695_;
goto v___jp_670_;
}
v___jp_648_:
{
if (lean_obj_tag(v___y_650_) == 0)
{
lean_dec_ref(v___y_649_);
return v___y_650_;
}
else
{
lean_object* v_a_651_; lean_object* v___x_652_; 
v_a_651_ = lean_ctor_get(v___y_650_, 0);
lean_inc(v_a_651_);
lean_dec_ref_known(v___y_650_, 1);
v___x_652_ = lean_io_remove_file(v___y_649_);
lean_dec_ref(v___y_649_);
if (lean_obj_tag(v___x_652_) == 0)
{
if (lean_obj_tag(v___x_652_) == 0)
{
lean_object* v___x_654_; uint8_t v_isShared_655_; uint8_t v_isSharedCheck_659_; 
v_isSharedCheck_659_ = !lean_is_exclusive(v___x_652_);
if (v_isSharedCheck_659_ == 0)
{
lean_object* v_unused_660_; 
v_unused_660_ = lean_ctor_get(v___x_652_, 0);
lean_dec(v_unused_660_);
v___x_654_ = v___x_652_;
v_isShared_655_ = v_isSharedCheck_659_;
goto v_resetjp_653_;
}
else
{
lean_dec(v___x_652_);
v___x_654_ = lean_box(0);
v_isShared_655_ = v_isSharedCheck_659_;
goto v_resetjp_653_;
}
v_resetjp_653_:
{
lean_object* v___x_657_; 
if (v_isShared_655_ == 0)
{
lean_ctor_set_tag(v___x_654_, 1);
lean_ctor_set(v___x_654_, 0, v_a_651_);
v___x_657_ = v___x_654_;
goto v_reusejp_656_;
}
else
{
lean_object* v_reuseFailAlloc_658_; 
v_reuseFailAlloc_658_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_658_, 0, v_a_651_);
v___x_657_ = v_reuseFailAlloc_658_;
goto v_reusejp_656_;
}
v_reusejp_656_:
{
return v___x_657_;
}
}
}
else
{
lean_dec(v_a_651_);
return v___x_652_;
}
}
else
{
lean_object* v___x_662_; uint8_t v_isShared_663_; uint8_t v_isSharedCheck_667_; 
v_isSharedCheck_667_ = !lean_is_exclusive(v___x_652_);
if (v_isSharedCheck_667_ == 0)
{
lean_object* v_unused_668_; 
v_unused_668_ = lean_ctor_get(v___x_652_, 0);
lean_dec(v_unused_668_);
v___x_662_ = v___x_652_;
v_isShared_663_ = v_isSharedCheck_667_;
goto v_resetjp_661_;
}
else
{
lean_dec(v___x_652_);
v___x_662_ = lean_box(0);
v_isShared_663_ = v_isSharedCheck_667_;
goto v_resetjp_661_;
}
v_resetjp_661_:
{
lean_object* v___x_665_; 
if (v_isShared_663_ == 0)
{
lean_ctor_set(v___x_662_, 0, v_a_651_);
v___x_665_ = v___x_662_;
goto v_reusejp_664_;
}
else
{
lean_object* v_reuseFailAlloc_666_; 
v_reuseFailAlloc_666_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_666_, 0, v_a_651_);
v___x_665_ = v_reuseFailAlloc_666_;
goto v_reusejp_664_;
}
v_reusejp_664_:
{
return v___x_665_;
}
}
}
}
}
v___jp_670_:
{
lean_object* v___x_672_; lean_object* v___x_673_; lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; lean_object* v___x_677_; lean_object* v___x_678_; uint8_t v___x_679_; lean_object* v___x_680_; 
v___x_672_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__0));
v___x_673_ = lean_uint32_to_nat(v___x_669_);
v___x_674_ = l_Nat_reprFast(v___x_673_);
v___x_675_ = lean_string_append(v___x_672_, v___x_674_);
lean_dec_ref(v___x_674_);
v___x_676_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___closed__1));
v___x_677_ = lean_string_append(v___x_675_, v___x_676_);
v___x_678_ = l_System_FilePath_join(v___y_671_, v___x_677_);
v___x_679_ = 2;
v___x_680_ = lean_io_prim_handle_mk(v___x_678_, v___x_679_);
if (lean_obj_tag(v___x_680_) == 0)
{
lean_object* v_a_681_; lean_object* v___x_682_; 
v_a_681_ = lean_ctor_get(v___x_680_, 0);
lean_inc(v_a_681_);
lean_dec_ref_known(v___x_680_, 1);
v___x_682_ = lean_io_prim_handle_write(v_a_681_, v_bytes_646_);
if (lean_obj_tag(v___x_682_) == 0)
{
lean_object* v___x_683_; 
lean_dec_ref_known(v___x_682_, 1);
v___x_683_ = lean_io_prim_handle_flush(v_a_681_);
lean_dec(v_a_681_);
if (lean_obj_tag(v___x_683_) == 0)
{
lean_object* v___x_684_; 
lean_dec_ref_known(v___x_683_, 1);
v___x_684_ = lean_io_rename(v___x_678_, v_dest_645_);
lean_dec_ref(v_dest_645_);
v___y_649_ = v___x_678_;
v___y_650_ = v___x_684_;
goto v___jp_648_;
}
else
{
lean_dec_ref(v_dest_645_);
v___y_649_ = v___x_678_;
v___y_650_ = v___x_683_;
goto v___jp_648_;
}
}
else
{
lean_dec(v_a_681_);
lean_dec_ref(v_dest_645_);
v___y_649_ = v___x_678_;
v___y_650_ = v___x_682_;
goto v___jp_648_;
}
}
else
{
lean_object* v_a_685_; lean_object* v___x_687_; uint8_t v_isShared_688_; uint8_t v_isSharedCheck_692_; 
lean_dec_ref(v___x_678_);
lean_dec_ref(v_dest_645_);
v_a_685_ = lean_ctor_get(v___x_680_, 0);
v_isSharedCheck_692_ = !lean_is_exclusive(v___x_680_);
if (v_isSharedCheck_692_ == 0)
{
v___x_687_ = v___x_680_;
v_isShared_688_ = v_isSharedCheck_692_;
goto v_resetjp_686_;
}
else
{
lean_inc(v_a_685_);
lean_dec(v___x_680_);
v___x_687_ = lean_box(0);
v_isShared_688_ = v_isSharedCheck_692_;
goto v_resetjp_686_;
}
v_resetjp_686_:
{
lean_object* v___x_690_; 
if (v_isShared_688_ == 0)
{
v___x_690_ = v___x_687_;
goto v_reusejp_689_;
}
else
{
lean_object* v_reuseFailAlloc_691_; 
v_reuseFailAlloc_691_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_691_, 0, v_a_685_);
v___x_690_ = v_reuseFailAlloc_691_;
goto v_reusejp_689_;
}
v_reusejp_689_:
{
return v___x_690_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile___boxed(lean_object* v_dest_696_, lean_object* v_bytes_697_, lean_object* v_a_698_){
_start:
{
lean_object* v_res_699_; 
v_res_699_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(v_dest_696_, v_bytes_697_);
lean_dec_ref(v_bytes_697_);
return v_res_699_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(lean_object* v_file_700_, lean_object* v_dir_701_){
_start:
{
lean_object* v___x_703_; uint8_t v___x_704_; 
lean_inc_ref(v_file_700_);
lean_inc_ref(v_dir_701_);
v___x_703_ = l_System_FilePath_join(v_dir_701_, v_file_700_);
v___x_704_ = l_System_FilePath_pathExists(v___x_703_);
lean_dec_ref(v___x_703_);
if (v___x_704_ == 0)
{
lean_object* v___x_705_; 
lean_inc_ref(v_dir_701_);
v___x_705_ = l_System_FilePath_parent(v_dir_701_);
if (lean_obj_tag(v___x_705_) == 0)
{
lean_object* v___x_706_; 
lean_dec_ref(v_dir_701_);
lean_dec_ref(v_file_700_);
v___x_706_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_706_, 0, v___x_705_);
return v___x_706_;
}
else
{
lean_object* v_val_707_; lean_object* v___x_709_; uint8_t v_isShared_710_; uint8_t v_isSharedCheck_717_; 
v_val_707_ = lean_ctor_get(v___x_705_, 0);
v_isSharedCheck_717_ = !lean_is_exclusive(v___x_705_);
if (v_isSharedCheck_717_ == 0)
{
v___x_709_ = v___x_705_;
v_isShared_710_ = v_isSharedCheck_717_;
goto v_resetjp_708_;
}
else
{
lean_inc(v_val_707_);
lean_dec(v___x_705_);
v___x_709_ = lean_box(0);
v_isShared_710_ = v_isSharedCheck_717_;
goto v_resetjp_708_;
}
v_resetjp_708_:
{
uint8_t v___x_711_; 
v___x_711_ = lean_string_dec_eq(v_val_707_, v_dir_701_);
lean_dec_ref(v_dir_701_);
if (v___x_711_ == 0)
{
lean_del_object(v___x_709_);
v_dir_701_ = v_val_707_;
goto _start;
}
else
{
lean_object* v___x_713_; lean_object* v___x_715_; 
lean_dec(v_val_707_);
lean_dec_ref(v_file_700_);
v___x_713_ = lean_box(0);
if (v_isShared_710_ == 0)
{
lean_ctor_set_tag(v___x_709_, 0);
lean_ctor_set(v___x_709_, 0, v___x_713_);
v___x_715_ = v___x_709_;
goto v_reusejp_714_;
}
else
{
lean_object* v_reuseFailAlloc_716_; 
v_reuseFailAlloc_716_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_716_, 0, v___x_713_);
v___x_715_ = v_reuseFailAlloc_716_;
goto v_reusejp_714_;
}
v_reusejp_714_:
{
return v___x_715_;
}
}
}
}
}
else
{
lean_object* v___x_718_; lean_object* v___x_719_; 
lean_dec_ref(v_file_700_);
v___x_718_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_718_, 0, v_dir_701_);
v___x_719_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_719_, 0, v___x_718_);
return v___x_719_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp___boxed(lean_object* v_file_720_, lean_object* v_dir_721_, lean_object* v_a_722_){
_start:
{
lean_object* v_res_723_; 
v_res_723_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(v_file_720_, v_dir_721_);
return v_res_723_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_725_; lean_object* v___x_726_; 
v___x_725_ = ((lean_object*)(lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__0));
v___x_726_ = lean_string_utf8_byte_size(v___x_725_);
return v___x_726_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg(lean_object* v_s_727_){
_start:
{
lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; uint8_t v___x_731_; 
v___x_728_ = ((lean_object*)(lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__0));
v___x_729_ = lean_string_utf8_byte_size(v_s_727_);
v___x_730_ = lean_obj_once(&lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg___closed__1);
v___x_731_ = lean_nat_dec_le(v___x_730_, v___x_729_);
if (v___x_731_ == 0)
{
lean_object* v___x_732_; 
lean_dec_ref(v_s_727_);
v___x_732_ = lean_box(0);
return v___x_732_;
}
else
{
lean_object* v___x_733_; uint8_t v___x_734_; 
v___x_733_ = lean_unsigned_to_nat(0u);
v___x_734_ = lean_string_memcmp(v_s_727_, v___x_728_, v___x_733_, v___x_733_, v___x_730_);
if (v___x_734_ == 0)
{
lean_object* v___x_735_; 
lean_dec_ref(v_s_727_);
v___x_735_ = lean_box(0);
return v___x_735_;
}
else
{
lean_object* v___x_736_; lean_object* v___x_737_; lean_object* v___x_738_; lean_object* v___x_739_; 
lean_inc_ref(v_s_727_);
v___x_736_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_736_, 0, v_s_727_);
lean_ctor_set(v___x_736_, 1, v___x_733_);
lean_ctor_set(v___x_736_, 2, v___x_729_);
v___x_737_ = l_String_Slice_pos_x21(v___x_736_, v___x_730_);
lean_dec_ref_known(v___x_736_, 3);
v___x_738_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_738_, 0, v_s_727_);
lean_ctor_set(v___x_738_, 1, v___x_737_);
lean_ctor_set(v___x_738_, 2, v___x_729_);
v___x_739_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_739_, 0, v___x_738_);
return v___x_739_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0(lean_object* v_s_740_, lean_object* v_pat_741_){
_start:
{
lean_object* v___x_742_; 
v___x_742_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg(v_s_740_);
return v___x_742_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___boxed(lean_object* v_s_743_, lean_object* v_pat_744_){
_start:
{
lean_object* v_res_745_; 
v_res_745_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0(v_s_743_, v_pat_744_);
lean_dec_ref(v_pat_744_);
return v_res_745_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1(size_t v_sz_746_, size_t v_i_747_, lean_object* v_bs_748_){
_start:
{
uint8_t v___x_749_; 
v___x_749_ = lean_usize_dec_lt(v_i_747_, v_sz_746_);
if (v___x_749_ == 0)
{
return v_bs_748_;
}
else
{
lean_object* v_v_750_; lean_object* v_fileName_751_; lean_object* v___x_752_; lean_object* v_bs_x27_753_; size_t v___x_754_; size_t v___x_755_; lean_object* v___x_756_; 
v_v_750_ = lean_array_uget_borrowed(v_bs_748_, v_i_747_);
v_fileName_751_ = lean_ctor_get(v_v_750_, 1);
lean_inc_ref(v_fileName_751_);
v___x_752_ = lean_unsigned_to_nat(0u);
v_bs_x27_753_ = lean_array_uset(v_bs_748_, v_i_747_, v___x_752_);
v___x_754_ = ((size_t)1ULL);
v___x_755_ = lean_usize_add(v_i_747_, v___x_754_);
v___x_756_ = lean_array_uset(v_bs_x27_753_, v_i_747_, v_fileName_751_);
v_i_747_ = v___x_755_;
v_bs_748_ = v___x_756_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1___boxed(lean_object* v_sz_758_, lean_object* v_i_759_, lean_object* v_bs_760_){
_start:
{
size_t v_sz_boxed_761_; size_t v_i_boxed_762_; lean_object* v_res_763_; 
v_sz_boxed_761_ = lean_unbox_usize(v_sz_758_);
lean_dec(v_sz_758_);
v_i_boxed_762_ = lean_unbox_usize(v_i_759_);
lean_dec(v_i_759_);
v_res_763_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1(v_sz_boxed_761_, v_i_boxed_762_, v_bs_760_);
return v_res_763_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2(lean_object* v_val_764_, lean_object* v_as_765_, size_t v_i_766_, size_t v_stop_767_, lean_object* v_b_768_){
_start:
{
lean_object* v_a_771_; uint8_t v___x_775_; 
v___x_775_ = lean_usize_dec_eq(v_i_766_, v_stop_767_);
if (v___x_775_ == 0)
{
lean_object* v___x_776_; uint8_t v_a_778_; lean_object* v___x_780_; uint8_t v___x_781_; lean_object* v___x_782_; lean_object* v___x_783_; lean_object* v___x_784_; uint8_t v___x_785_; 
v___x_776_ = lean_array_uget_borrowed(v_as_765_, v_i_766_);
lean_inc(v___x_776_);
v___x_780_ = l_IO_FS_DirEntry_path(v___x_776_);
v___x_781_ = l_System_FilePath_isDir(v___x_780_);
v___x_782_ = l_System_FilePath_extension(v___x_780_);
v___x_783_ = l_String_Slice_toString(v_val_764_);
v___x_784_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_784_, 0, v___x_783_);
v___x_785_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___x_782_, v___x_784_);
lean_dec_ref_known(v___x_784_, 1);
lean_dec(v___x_782_);
if (v___x_785_ == 0)
{
v_a_778_ = v___x_785_;
goto v___jp_777_;
}
else
{
if (v___x_781_ == 0)
{
v_a_778_ = v___x_785_;
goto v___jp_777_;
}
else
{
v_a_771_ = v_b_768_;
goto v___jp_770_;
}
}
v___jp_777_:
{
if (v_a_778_ == 0)
{
v_a_771_ = v_b_768_;
goto v___jp_770_;
}
else
{
lean_object* v___x_779_; 
lean_inc(v___x_776_);
v___x_779_ = lean_array_push(v_b_768_, v___x_776_);
v_a_771_ = v___x_779_;
goto v___jp_770_;
}
}
}
else
{
lean_object* v___x_786_; 
v___x_786_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_786_, 0, v_b_768_);
return v___x_786_;
}
v___jp_770_:
{
size_t v___x_772_; size_t v___x_773_; 
v___x_772_ = ((size_t)1ULL);
v___x_773_ = lean_usize_add(v_i_766_, v___x_772_);
v_i_766_ = v___x_773_;
v_b_768_ = v_a_771_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2___boxed(lean_object* v_val_787_, lean_object* v_as_788_, lean_object* v_i_789_, lean_object* v_stop_790_, lean_object* v_b_791_, lean_object* v___y_792_){
_start:
{
size_t v_i_boxed_793_; size_t v_stop_boxed_794_; lean_object* v_res_795_; 
v_i_boxed_793_ = lean_unbox_usize(v_i_789_);
lean_dec(v_i_789_);
v_stop_boxed_794_ = lean_unbox_usize(v_stop_790_);
lean_dec(v_stop_790_);
v_res_795_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2(v_val_787_, v_as_788_, v_i_boxed_793_, v_stop_boxed_794_, v_b_791_);
lean_dec_ref(v_as_788_);
lean_dec_ref(v_val_787_);
return v_res_795_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching(lean_object* v_file_800_, lean_object* v_dir_801_){
_start:
{
lean_object* v___y_804_; lean_object* v___y_805_; lean_object* v___y_806_; lean_object* v___y_807_; lean_object* v___y_811_; lean_object* v___y_812_; lean_object* v___y_813_; lean_object* v___y_814_; lean_object* v___x_816_; 
lean_inc_ref(v_file_800_);
v___x_816_ = lp_leanfran_x2dcpp_String_dropPrefix_x3f___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__0___redArg(v_file_800_);
if (lean_obj_tag(v___x_816_) == 1)
{
lean_object* v_val_817_; lean_object* v___x_818_; 
lean_dec_ref(v_file_800_);
v_val_817_ = lean_ctor_get(v___x_816_, 0);
lean_inc(v_val_817_);
lean_dec_ref_known(v___x_816_, 1);
v___x_818_ = lean_io_read_dir(v_dir_801_);
lean_dec_ref(v_dir_801_);
if (lean_obj_tag(v___x_818_) == 0)
{
lean_object* v_a_819_; lean_object* v___x_821_; uint8_t v_isShared_822_; uint8_t v_isSharedCheck_858_; 
v_a_819_ = lean_ctor_get(v___x_818_, 0);
v_isSharedCheck_858_ = !lean_is_exclusive(v___x_818_);
if (v_isSharedCheck_858_ == 0)
{
v___x_821_ = v___x_818_;
v_isShared_822_ = v_isSharedCheck_858_;
goto v_resetjp_820_;
}
else
{
lean_inc(v_a_819_);
lean_dec(v___x_818_);
v___x_821_ = lean_box(0);
v_isShared_822_ = v_isSharedCheck_858_;
goto v_resetjp_820_;
}
v_resetjp_820_:
{
lean_object* v___x_823_; lean_object* v_a_825_; lean_object* v___y_838_; lean_object* v___x_848_; lean_object* v___x_849_; uint8_t v___x_850_; 
v___x_823_ = lean_unsigned_to_nat(0u);
v___x_848_ = lean_array_get_size(v_a_819_);
v___x_849_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__0));
v___x_850_ = lean_nat_dec_lt(v___x_823_, v___x_848_);
if (v___x_850_ == 0)
{
lean_dec(v_a_819_);
lean_dec(v_val_817_);
v_a_825_ = v___x_849_;
goto v___jp_824_;
}
else
{
uint8_t v___x_851_; 
v___x_851_ = lean_nat_dec_le(v___x_848_, v___x_848_);
if (v___x_851_ == 0)
{
if (v___x_850_ == 0)
{
lean_dec(v_a_819_);
lean_dec(v_val_817_);
v_a_825_ = v___x_849_;
goto v___jp_824_;
}
else
{
size_t v___x_852_; size_t v___x_853_; lean_object* v___x_854_; 
v___x_852_ = ((size_t)0ULL);
v___x_853_ = lean_usize_of_nat(v___x_848_);
v___x_854_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2(v_val_817_, v_a_819_, v___x_852_, v___x_853_, v___x_849_);
lean_dec(v_a_819_);
lean_dec(v_val_817_);
v___y_838_ = v___x_854_;
goto v___jp_837_;
}
}
else
{
size_t v___x_855_; size_t v___x_856_; lean_object* v___x_857_; 
v___x_855_ = ((size_t)0ULL);
v___x_856_ = lean_usize_of_nat(v___x_848_);
v___x_857_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__2(v_val_817_, v_a_819_, v___x_855_, v___x_856_, v___x_849_);
lean_dec(v_a_819_);
lean_dec(v_val_817_);
v___y_838_ = v___x_857_;
goto v___jp_837_;
}
}
v___jp_824_:
{
size_t v_sz_826_; size_t v___x_827_; lean_object* v___x_828_; lean_object* v___x_829_; uint8_t v___x_830_; 
v_sz_826_ = lean_array_size(v_a_825_);
v___x_827_ = ((size_t)0ULL);
v___x_828_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching_spec__1(v_sz_826_, v___x_827_, v_a_825_);
v___x_829_ = lean_array_get_size(v___x_828_);
v___x_830_ = lean_nat_dec_eq(v___x_829_, v___x_823_);
if (v___x_830_ == 0)
{
lean_object* v___x_831_; lean_object* v___x_832_; uint8_t v___x_833_; 
lean_del_object(v___x_821_);
v___x_831_ = lean_unsigned_to_nat(1u);
v___x_832_ = lean_nat_sub(v___x_829_, v___x_831_);
v___x_833_ = lean_nat_dec_le(v___x_823_, v___x_832_);
if (v___x_833_ == 0)
{
lean_inc(v___x_832_);
v___y_811_ = v___x_829_;
v___y_812_ = v___x_828_;
v___y_813_ = v___x_832_;
v___y_814_ = v___x_832_;
goto v___jp_810_;
}
else
{
v___y_811_ = v___x_829_;
v___y_812_ = v___x_828_;
v___y_813_ = v___x_832_;
v___y_814_ = v___x_823_;
goto v___jp_810_;
}
}
else
{
lean_object* v___x_835_; 
if (v_isShared_822_ == 0)
{
lean_ctor_set(v___x_821_, 0, v___x_828_);
v___x_835_ = v___x_821_;
goto v_reusejp_834_;
}
else
{
lean_object* v_reuseFailAlloc_836_; 
v_reuseFailAlloc_836_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_836_, 0, v___x_828_);
v___x_835_ = v_reuseFailAlloc_836_;
goto v_reusejp_834_;
}
v_reusejp_834_:
{
return v___x_835_;
}
}
}
v___jp_837_:
{
if (lean_obj_tag(v___y_838_) == 0)
{
lean_object* v_a_839_; 
v_a_839_ = lean_ctor_get(v___y_838_, 0);
lean_inc(v_a_839_);
lean_dec_ref_known(v___y_838_, 1);
v_a_825_ = v_a_839_;
goto v___jp_824_;
}
else
{
lean_object* v_a_840_; lean_object* v___x_842_; uint8_t v_isShared_843_; uint8_t v_isSharedCheck_847_; 
lean_del_object(v___x_821_);
v_a_840_ = lean_ctor_get(v___y_838_, 0);
v_isSharedCheck_847_ = !lean_is_exclusive(v___y_838_);
if (v_isSharedCheck_847_ == 0)
{
v___x_842_ = v___y_838_;
v_isShared_843_ = v_isSharedCheck_847_;
goto v_resetjp_841_;
}
else
{
lean_inc(v_a_840_);
lean_dec(v___y_838_);
v___x_842_ = lean_box(0);
v_isShared_843_ = v_isSharedCheck_847_;
goto v_resetjp_841_;
}
v_resetjp_841_:
{
lean_object* v___x_845_; 
if (v_isShared_843_ == 0)
{
v___x_845_ = v___x_842_;
goto v_reusejp_844_;
}
else
{
lean_object* v_reuseFailAlloc_846_; 
v_reuseFailAlloc_846_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_846_, 0, v_a_840_);
v___x_845_ = v_reuseFailAlloc_846_;
goto v_reusejp_844_;
}
v_reusejp_844_:
{
return v___x_845_;
}
}
}
}
}
}
else
{
lean_object* v___x_860_; uint8_t v_isShared_861_; uint8_t v_isSharedCheck_866_; 
lean_dec(v_val_817_);
v_isSharedCheck_866_ = !lean_is_exclusive(v___x_818_);
if (v_isSharedCheck_866_ == 0)
{
lean_object* v_unused_867_; 
v_unused_867_ = lean_ctor_get(v___x_818_, 0);
lean_dec(v_unused_867_);
v___x_860_ = v___x_818_;
v_isShared_861_ = v_isSharedCheck_866_;
goto v_resetjp_859_;
}
else
{
lean_dec(v___x_818_);
v___x_860_ = lean_box(0);
v_isShared_861_ = v_isSharedCheck_866_;
goto v_resetjp_859_;
}
v_resetjp_859_:
{
lean_object* v___x_862_; lean_object* v___x_864_; 
v___x_862_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1));
if (v_isShared_861_ == 0)
{
lean_ctor_set_tag(v___x_860_, 0);
lean_ctor_set(v___x_860_, 0, v___x_862_);
v___x_864_ = v___x_860_;
goto v_reusejp_863_;
}
else
{
lean_object* v_reuseFailAlloc_865_; 
v_reuseFailAlloc_865_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_865_, 0, v___x_862_);
v___x_864_ = v_reuseFailAlloc_865_;
goto v_reusejp_863_;
}
v_reusejp_863_:
{
return v___x_864_;
}
}
}
}
else
{
lean_object* v___x_868_; uint8_t v___x_869_; 
lean_dec(v___x_816_);
lean_inc_ref(v_file_800_);
v___x_868_ = l_System_FilePath_join(v_dir_801_, v_file_800_);
v___x_869_ = l_System_FilePath_pathExists(v___x_868_);
lean_dec_ref(v___x_868_);
if (v___x_869_ == 0)
{
lean_object* v___x_870_; lean_object* v___x_871_; 
lean_dec_ref(v_file_800_);
v___x_870_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1));
v___x_871_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_871_, 0, v___x_870_);
return v___x_871_;
}
else
{
lean_object* v___x_872_; lean_object* v___x_873_; lean_object* v___x_874_; lean_object* v___x_875_; 
v___x_872_ = lean_unsigned_to_nat(1u);
v___x_873_ = lean_mk_empty_array_with_capacity(v___x_872_);
v___x_874_ = lean_array_push(v___x_873_, v_file_800_);
v___x_875_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_875_, 0, v___x_874_);
return v___x_875_;
}
}
v___jp_803_:
{
lean_object* v___x_808_; lean_object* v___x_809_; 
v___x_808_ = l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(v___y_804_, v___y_805_, v___y_806_, v___y_807_);
lean_dec(v___y_807_);
lean_dec(v___y_804_);
v___x_809_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_809_, 0, v___x_808_);
return v___x_809_;
}
v___jp_810_:
{
uint8_t v___x_815_; 
v___x_815_ = lean_nat_dec_le(v___y_814_, v___y_813_);
if (v___x_815_ == 0)
{
lean_dec(v___y_813_);
lean_inc(v___y_814_);
v___y_804_ = v___y_811_;
v___y_805_ = v___y_812_;
v___y_806_ = v___y_814_;
v___y_807_ = v___y_814_;
goto v___jp_803_;
}
else
{
v___y_804_ = v___y_811_;
v___y_805_ = v___y_812_;
v___y_806_ = v___y_814_;
v___y_807_ = v___y_813_;
goto v___jp_803_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___boxed(lean_object* v_file_876_, lean_object* v_dir_877_, lean_object* v_a_878_){
_start:
{
lean_object* v_res_879_; 
v_res_879_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching(v_file_876_, v_dir_877_);
return v_res_879_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject(lean_object* v_lang_887_, lean_object* v_file_888_, lean_object* v_dir_889_){
_start:
{
lean_object* v___x_891_; 
lean_inc_ref(v_dir_889_);
lean_inc_ref(v_file_888_);
v___x_891_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching(v_file_888_, v_dir_889_);
if (lean_obj_tag(v___x_891_) == 0)
{
lean_object* v_a_892_; lean_object* v___x_894_; uint8_t v_isShared_895_; uint8_t v_isSharedCheck_936_; 
v_a_892_ = lean_ctor_get(v___x_891_, 0);
v_isSharedCheck_936_ = !lean_is_exclusive(v___x_891_);
if (v_isSharedCheck_936_ == 0)
{
v___x_894_ = v___x_891_;
v_isShared_895_ = v_isSharedCheck_936_;
goto v_resetjp_893_;
}
else
{
lean_inc(v_a_892_);
lean_dec(v___x_891_);
v___x_894_ = lean_box(0);
v_isShared_895_ = v_isSharedCheck_936_;
goto v_resetjp_893_;
}
v_resetjp_893_:
{
lean_object* v___x_896_; lean_object* v___x_897_; uint8_t v___x_898_; 
v___x_896_ = lean_unsigned_to_nat(1u);
v___x_897_ = lean_array_get_size(v_a_892_);
v___x_898_ = lean_nat_dec_lt(v___x_896_, v___x_897_);
if (v___x_898_ == 0)
{
uint8_t v___x_899_; 
lean_dec(v_a_892_);
v___x_899_ = lean_nat_dec_eq(v___x_897_, v___x_896_);
if (v___x_899_ == 0)
{
lean_object* v___x_900_; 
lean_inc_ref(v_dir_889_);
v___x_900_ = l_System_FilePath_parent(v_dir_889_);
if (lean_obj_tag(v___x_900_) == 0)
{
lean_object* v___x_901_; lean_object* v___x_903_; 
lean_dec_ref(v_dir_889_);
lean_dec_ref(v_file_888_);
v___x_901_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_901_, 0, v___x_900_);
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 0, v___x_901_);
v___x_903_ = v___x_894_;
goto v_reusejp_902_;
}
else
{
lean_object* v_reuseFailAlloc_904_; 
v_reuseFailAlloc_904_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_904_, 0, v___x_901_);
v___x_903_ = v_reuseFailAlloc_904_;
goto v_reusejp_902_;
}
v_reusejp_902_:
{
return v___x_903_;
}
}
else
{
lean_object* v_val_905_; uint8_t v___x_906_; 
v_val_905_ = lean_ctor_get(v___x_900_, 0);
lean_inc(v_val_905_);
lean_dec_ref_known(v___x_900_, 1);
v___x_906_ = lean_string_dec_eq(v_val_905_, v_dir_889_);
lean_dec_ref(v_dir_889_);
if (v___x_906_ == 0)
{
lean_del_object(v___x_894_);
v_dir_889_ = v_val_905_;
goto _start;
}
else
{
lean_object* v___x_908_; lean_object* v___x_910_; 
lean_dec(v_val_905_);
lean_dec_ref(v_file_888_);
v___x_908_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__0));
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
}
}
else
{
lean_object* v___x_912_; lean_object* v___x_913_; lean_object* v___x_915_; 
lean_dec_ref(v_file_888_);
v___x_912_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_912_, 0, v_dir_889_);
v___x_913_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_913_, 0, v___x_912_);
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 0, v___x_913_);
v___x_915_ = v___x_894_;
goto v_reusejp_914_;
}
else
{
lean_object* v_reuseFailAlloc_916_; 
v_reuseFailAlloc_916_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_916_, 0, v___x_913_);
v___x_915_ = v_reuseFailAlloc_916_;
goto v_reusejp_914_;
}
v_reusejp_914_:
{
return v___x_915_;
}
}
}
else
{
lean_object* v___x_917_; lean_object* v___x_918_; lean_object* v___x_919_; lean_object* v___x_920_; lean_object* v___x_921_; lean_object* v___x_922_; lean_object* v___x_923_; lean_object* v___x_924_; lean_object* v___x_925_; lean_object* v___x_926_; lean_object* v___x_927_; lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_934_; 
lean_dec_ref(v_file_888_);
v___x_917_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__1));
v___x_918_ = lean_string_append(v_dir_889_, v___x_917_);
v___x_919_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__2));
v___x_920_ = lean_array_to_list(v_a_892_);
v___x_921_ = l_String_intercalate(v___x_919_, v___x_920_);
v___x_922_ = lean_string_append(v___x_918_, v___x_921_);
lean_dec_ref(v___x_921_);
v___x_923_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__3));
v___x_924_ = lean_string_append(v___x_922_, v___x_923_);
v___x_925_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__4));
v___x_926_ = lean_string_append(v___x_925_, v_lang_887_);
v___x_927_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___closed__5));
v___x_928_ = lean_string_append(v___x_926_, v___x_927_);
v___x_929_ = lean_string_append(v___x_924_, v___x_928_);
lean_dec_ref(v___x_928_);
v___x_930_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_931_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_929_, v___x_930_);
v___x_932_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_932_, 0, v___x_931_);
if (v_isShared_895_ == 0)
{
lean_ctor_set(v___x_894_, 0, v___x_932_);
v___x_934_ = v___x_894_;
goto v_reusejp_933_;
}
else
{
lean_object* v_reuseFailAlloc_935_; 
v_reuseFailAlloc_935_ = lean_alloc_ctor(0, 1, 0);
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
else
{
lean_object* v_a_937_; lean_object* v___x_939_; uint8_t v_isShared_940_; uint8_t v_isSharedCheck_944_; 
lean_dec_ref(v_dir_889_);
lean_dec_ref(v_file_888_);
v_a_937_ = lean_ctor_get(v___x_891_, 0);
v_isSharedCheck_944_ = !lean_is_exclusive(v___x_891_);
if (v_isSharedCheck_944_ == 0)
{
v___x_939_ = v___x_891_;
v_isShared_940_ = v_isSharedCheck_944_;
goto v_resetjp_938_;
}
else
{
lean_inc(v_a_937_);
lean_dec(v___x_891_);
v___x_939_ = lean_box(0);
v_isShared_940_ = v_isSharedCheck_944_;
goto v_resetjp_938_;
}
v_resetjp_938_:
{
lean_object* v___x_942_; 
if (v_isShared_940_ == 0)
{
v___x_942_ = v___x_939_;
goto v_reusejp_941_;
}
else
{
lean_object* v_reuseFailAlloc_943_; 
v_reuseFailAlloc_943_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_943_, 0, v_a_937_);
v___x_942_ = v_reuseFailAlloc_943_;
goto v_reusejp_941_;
}
v_reusejp_941_:
{
return v___x_942_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject___boxed(lean_object* v_lang_945_, lean_object* v_file_946_, lean_object* v_dir_947_, lean_object* v_a_948_){
_start:
{
lean_object* v_res_949_; 
v_res_949_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject(v_lang_945_, v_file_946_, v_dir_947_);
lean_dec_ref(v_lang_945_);
return v_res_949_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(lean_object* v_dir_951_){
_start:
{
lean_object* v___x_960_; 
lean_inc_ref(v_dir_951_);
v___x_960_ = lean_io_realpath(v_dir_951_);
if (lean_obj_tag(v___x_960_) == 0)
{
lean_object* v_a_961_; lean_object* v___x_963_; uint8_t v_isShared_964_; uint8_t v_isSharedCheck_970_; 
v_a_961_ = lean_ctor_get(v___x_960_, 0);
v_isSharedCheck_970_ = !lean_is_exclusive(v___x_960_);
if (v_isSharedCheck_970_ == 0)
{
v___x_963_ = v___x_960_;
v_isShared_964_ = v_isSharedCheck_970_;
goto v_resetjp_962_;
}
else
{
lean_inc(v_a_961_);
lean_dec(v___x_960_);
v___x_963_ = lean_box(0);
v_isShared_964_ = v_isSharedCheck_970_;
goto v_resetjp_962_;
}
v_resetjp_962_:
{
uint8_t v___x_965_; 
v___x_965_ = l_System_FilePath_isDir(v_a_961_);
if (v___x_965_ == 0)
{
lean_del_object(v___x_963_);
lean_dec(v_a_961_);
goto v___jp_953_;
}
else
{
lean_object* v___x_966_; lean_object* v___x_968_; 
lean_dec_ref(v_dir_951_);
v___x_966_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_966_, 0, v_a_961_);
if (v_isShared_964_ == 0)
{
lean_ctor_set(v___x_963_, 0, v___x_966_);
v___x_968_ = v___x_963_;
goto v_reusejp_967_;
}
else
{
lean_object* v_reuseFailAlloc_969_; 
v_reuseFailAlloc_969_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_969_, 0, v___x_966_);
v___x_968_ = v_reuseFailAlloc_969_;
goto v_reusejp_967_;
}
v_reusejp_967_:
{
return v___x_968_;
}
}
}
}
else
{
lean_dec_ref_known(v___x_960_, 1);
goto v___jp_953_;
}
v___jp_953_:
{
lean_object* v___x_954_; lean_object* v___x_955_; lean_object* v___x_956_; lean_object* v___x_957_; lean_object* v___x_958_; lean_object* v___x_959_; 
v___x_954_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___closed__0));
v___x_955_ = lean_string_append(v___x_954_, v_dir_951_);
lean_dec_ref(v_dir_951_);
v___x_956_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_957_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_955_, v___x_956_);
v___x_958_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_958_, 0, v___x_957_);
v___x_959_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_959_, 0, v___x_958_);
return v___x_959_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start___boxed(lean_object* v_dir_971_, lean_object* v_a_972_){
_start:
{
lean_object* v_res_973_; 
v_res_973_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(v_dir_971_);
return v_res_973_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root(lean_object* v_lang_981_, lean_object* v_projectFile_x3f_982_, lean_object* v_dir_983_){
_start:
{
lean_object* v_root_986_; lean_object* v___x_1019_; lean_object* v___x_1020_; 
v___x_1019_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__6));
lean_inc_ref(v_dir_983_);
v___x_1020_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(v___x_1019_, v_dir_983_);
if (lean_obj_tag(v___x_1020_) == 0)
{
lean_object* v_a_1021_; 
v_a_1021_ = lean_ctor_get(v___x_1020_, 0);
lean_inc(v_a_1021_);
lean_dec_ref_known(v___x_1020_, 1);
if (lean_obj_tag(v_a_1021_) == 1)
{
lean_object* v_val_1022_; 
lean_dec_ref(v_dir_983_);
lean_dec(v_projectFile_x3f_982_);
v_val_1022_ = lean_ctor_get(v_a_1021_, 0);
lean_inc(v_val_1022_);
lean_dec_ref_known(v_a_1021_, 1);
v_root_986_ = v_val_1022_;
goto v___jp_985_;
}
else
{
lean_dec(v_a_1021_);
if (lean_obj_tag(v_projectFile_x3f_982_) == 1)
{
lean_object* v_val_1023_; lean_object* v___x_1024_; 
v_val_1023_ = lean_ctor_get(v_projectFile_x3f_982_, 0);
lean_inc_ref(v_dir_983_);
lean_inc(v_val_1023_);
v___x_1024_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_findProject(v_lang_981_, v_val_1023_, v_dir_983_);
if (lean_obj_tag(v___x_1024_) == 0)
{
lean_object* v_a_1025_; lean_object* v___x_1027_; uint8_t v_isShared_1028_; uint8_t v_isSharedCheck_1042_; 
v_a_1025_ = lean_ctor_get(v___x_1024_, 0);
v_isSharedCheck_1042_ = !lean_is_exclusive(v___x_1024_);
if (v_isSharedCheck_1042_ == 0)
{
v___x_1027_ = v___x_1024_;
v_isShared_1028_ = v_isSharedCheck_1042_;
goto v_resetjp_1026_;
}
else
{
lean_inc(v_a_1025_);
lean_dec(v___x_1024_);
v___x_1027_ = lean_box(0);
v_isShared_1028_ = v_isSharedCheck_1042_;
goto v_resetjp_1026_;
}
v_resetjp_1026_:
{
if (lean_obj_tag(v_a_1025_) == 0)
{
lean_object* v_a_1029_; lean_object* v___x_1031_; uint8_t v_isShared_1032_; uint8_t v_isSharedCheck_1039_; 
lean_dec_ref_known(v_projectFile_x3f_982_, 1);
lean_dec_ref(v_dir_983_);
v_a_1029_ = lean_ctor_get(v_a_1025_, 0);
v_isSharedCheck_1039_ = !lean_is_exclusive(v_a_1025_);
if (v_isSharedCheck_1039_ == 0)
{
v___x_1031_ = v_a_1025_;
v_isShared_1032_ = v_isSharedCheck_1039_;
goto v_resetjp_1030_;
}
else
{
lean_inc(v_a_1029_);
lean_dec(v_a_1025_);
v___x_1031_ = lean_box(0);
v_isShared_1032_ = v_isSharedCheck_1039_;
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
lean_object* v_reuseFailAlloc_1038_; 
v_reuseFailAlloc_1038_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1038_, 0, v_a_1029_);
v___x_1034_ = v_reuseFailAlloc_1038_;
goto v_reusejp_1033_;
}
v_reusejp_1033_:
{
lean_object* v___x_1036_; 
if (v_isShared_1028_ == 0)
{
lean_ctor_set(v___x_1027_, 0, v___x_1034_);
v___x_1036_ = v___x_1027_;
goto v_reusejp_1035_;
}
else
{
lean_object* v_reuseFailAlloc_1037_; 
v_reuseFailAlloc_1037_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1037_, 0, v___x_1034_);
v___x_1036_ = v_reuseFailAlloc_1037_;
goto v_reusejp_1035_;
}
v_reusejp_1035_:
{
return v___x_1036_;
}
}
}
}
else
{
lean_object* v_a_1040_; 
lean_del_object(v___x_1027_);
v_a_1040_ = lean_ctor_get(v_a_1025_, 0);
lean_inc(v_a_1040_);
lean_dec_ref_known(v_a_1025_, 1);
if (lean_obj_tag(v_a_1040_) == 0)
{
goto v___jp_989_;
}
else
{
lean_object* v_val_1041_; 
lean_dec_ref_known(v_projectFile_x3f_982_, 1);
lean_dec_ref(v_dir_983_);
v_val_1041_ = lean_ctor_get(v_a_1040_, 0);
lean_inc(v_val_1041_);
lean_dec_ref_known(v_a_1040_, 1);
v_root_986_ = v_val_1041_;
goto v___jp_985_;
}
}
}
}
else
{
lean_object* v_a_1043_; lean_object* v___x_1045_; uint8_t v_isShared_1046_; uint8_t v_isSharedCheck_1050_; 
lean_dec_ref_known(v_projectFile_x3f_982_, 1);
lean_dec_ref(v_dir_983_);
v_a_1043_ = lean_ctor_get(v___x_1024_, 0);
v_isSharedCheck_1050_ = !lean_is_exclusive(v___x_1024_);
if (v_isSharedCheck_1050_ == 0)
{
v___x_1045_ = v___x_1024_;
v_isShared_1046_ = v_isSharedCheck_1050_;
goto v_resetjp_1044_;
}
else
{
lean_inc(v_a_1043_);
lean_dec(v___x_1024_);
v___x_1045_ = lean_box(0);
v_isShared_1046_ = v_isSharedCheck_1050_;
goto v_resetjp_1044_;
}
v_resetjp_1044_:
{
lean_object* v___x_1048_; 
if (v_isShared_1046_ == 0)
{
v___x_1048_ = v___x_1045_;
goto v_reusejp_1047_;
}
else
{
lean_object* v_reuseFailAlloc_1049_; 
v_reuseFailAlloc_1049_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1049_, 0, v_a_1043_);
v___x_1048_ = v_reuseFailAlloc_1049_;
goto v_reusejp_1047_;
}
v_reusejp_1047_:
{
return v___x_1048_;
}
}
}
}
else
{
goto v___jp_989_;
}
}
}
else
{
lean_object* v_a_1051_; lean_object* v___x_1053_; uint8_t v_isShared_1054_; uint8_t v_isSharedCheck_1058_; 
lean_dec_ref(v_dir_983_);
lean_dec(v_projectFile_x3f_982_);
v_a_1051_ = lean_ctor_get(v___x_1020_, 0);
v_isSharedCheck_1058_ = !lean_is_exclusive(v___x_1020_);
if (v_isSharedCheck_1058_ == 0)
{
v___x_1053_ = v___x_1020_;
v_isShared_1054_ = v_isSharedCheck_1058_;
goto v_resetjp_1052_;
}
else
{
lean_inc(v_a_1051_);
lean_dec(v___x_1020_);
v___x_1053_ = lean_box(0);
v_isShared_1054_ = v_isSharedCheck_1058_;
goto v_resetjp_1052_;
}
v_resetjp_1052_:
{
lean_object* v___x_1056_; 
if (v_isShared_1054_ == 0)
{
v___x_1056_ = v___x_1053_;
goto v_reusejp_1055_;
}
else
{
lean_object* v_reuseFailAlloc_1057_; 
v_reuseFailAlloc_1057_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1057_, 0, v_a_1051_);
v___x_1056_ = v_reuseFailAlloc_1057_;
goto v_reusejp_1055_;
}
v_reusejp_1055_:
{
return v___x_1056_;
}
}
}
v___jp_985_:
{
lean_object* v___x_987_; lean_object* v___x_988_; 
v___x_987_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_987_, 0, v_root_986_);
v___x_988_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_988_, 0, v___x_987_);
return v___x_988_;
}
v___jp_989_:
{
if (lean_obj_tag(v_projectFile_x3f_982_) == 0)
{
lean_object* v___x_990_; lean_object* v___x_991_; lean_object* v___x_992_; lean_object* v___x_993_; lean_object* v___x_994_; lean_object* v___x_995_; lean_object* v___x_996_; lean_object* v___x_997_; lean_object* v___x_998_; lean_object* v___x_999_; lean_object* v___x_1000_; 
v___x_990_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__0));
v___x_991_ = lean_string_append(v___x_990_, v_dir_983_);
lean_dec_ref(v_dir_983_);
v___x_992_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__1));
v___x_993_ = lean_string_append(v___x_991_, v___x_992_);
v___x_994_ = lean_string_append(v___x_993_, v_lang_981_);
v___x_995_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__2));
v___x_996_ = lean_string_append(v___x_994_, v___x_995_);
v___x_997_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_998_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_996_, v___x_997_);
v___x_999_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_999_, 0, v___x_998_);
v___x_1000_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1000_, 0, v___x_999_);
return v___x_1000_;
}
else
{
lean_object* v_val_1001_; lean_object* v___x_1003_; uint8_t v_isShared_1004_; uint8_t v_isSharedCheck_1018_; 
v_val_1001_ = lean_ctor_get(v_projectFile_x3f_982_, 0);
v_isSharedCheck_1018_ = !lean_is_exclusive(v_projectFile_x3f_982_);
if (v_isSharedCheck_1018_ == 0)
{
v___x_1003_ = v_projectFile_x3f_982_;
v_isShared_1004_ = v_isSharedCheck_1018_;
goto v_resetjp_1002_;
}
else
{
lean_inc(v_val_1001_);
lean_dec(v_projectFile_x3f_982_);
v___x_1003_ = lean_box(0);
v_isShared_1004_ = v_isSharedCheck_1018_;
goto v_resetjp_1002_;
}
v_resetjp_1002_:
{
lean_object* v___x_1005_; lean_object* v___x_1006_; lean_object* v___x_1007_; lean_object* v___x_1008_; lean_object* v___x_1009_; lean_object* v___x_1010_; lean_object* v___x_1011_; lean_object* v___x_1012_; lean_object* v___x_1013_; lean_object* v___x_1015_; 
v___x_1005_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__3));
v___x_1006_ = lean_string_append(v___x_1005_, v_val_1001_);
lean_dec(v_val_1001_);
v___x_1007_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__4));
v___x_1008_ = lean_string_append(v___x_1006_, v___x_1007_);
v___x_1009_ = lean_string_append(v___x_1008_, v_dir_983_);
lean_dec_ref(v_dir_983_);
v___x_1010_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___closed__5));
v___x_1011_ = lean_string_append(v___x_1009_, v___x_1010_);
v___x_1012_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_1013_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_1011_, v___x_1012_);
if (v_isShared_1004_ == 0)
{
lean_ctor_set_tag(v___x_1003_, 0);
lean_ctor_set(v___x_1003_, 0, v___x_1013_);
v___x_1015_ = v___x_1003_;
goto v_reusejp_1014_;
}
else
{
lean_object* v_reuseFailAlloc_1017_; 
v_reuseFailAlloc_1017_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1017_, 0, v___x_1013_);
v___x_1015_ = v_reuseFailAlloc_1017_;
goto v_reusejp_1014_;
}
v_reusejp_1014_:
{
lean_object* v___x_1016_; 
v___x_1016_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1016_, 0, v___x_1015_);
return v___x_1016_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_root___boxed(lean_object* v_lang_1059_, lean_object* v_projectFile_x3f_1060_, lean_object* v_dir_1061_, lean_object* v_a_1062_){
_start:
{
lean_object* v_res_1063_; 
v_res_1063_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_root(v_lang_1059_, v_projectFile_x3f_1060_, v_dir_1061_);
lean_dec_ref(v_lang_1059_);
return v_res_1063_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0(void){
_start:
{
lean_object* v___x_1064_; lean_object* v___x_1065_; 
v___x_1064_ = lean_box(0);
v___x_1065_ = l_Lean_Json_mkObj(v___x_1064_);
return v___x_1065_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2(void){
_start:
{
uint8_t v___x_1068_; lean_object* v___x_1069_; lean_object* v___x_1070_; lean_object* v___x_1071_; lean_object* v___x_1072_; 
v___x_1068_ = 0;
v___x_1069_ = lean_box(0);
v___x_1070_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__1));
v___x_1071_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0);
v___x_1072_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1072_, 0, v___x_1071_);
lean_ctor_set(v___x_1072_, 1, v___x_1070_);
lean_ctor_set(v___x_1072_, 2, v___x_1069_);
lean_ctor_set_uint8(v___x_1072_, sizeof(void*)*3, v___x_1068_);
return v___x_1072_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3(void){
_start:
{
lean_object* v___x_1073_; lean_object* v___x_1074_; 
v___x_1073_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__2);
v___x_1074_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1074_, 0, v___x_1073_);
return v___x_1074_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings(lean_object* v_lang_1075_, lean_object* v_languages_1076_, lean_object* v_root_1077_){
_start:
{
lean_object* v___x_1079_; 
lean_inc_ref(v_root_1077_);
v___x_1079_ = lp_leanfran_x2dcpp_Leanfran_Config_load(v_root_1077_, v_languages_1076_);
if (lean_obj_tag(v___x_1079_) == 0)
{
lean_object* v_a_1080_; lean_object* v___x_1082_; uint8_t v_isShared_1083_; uint8_t v_isSharedCheck_1129_; 
v_a_1080_ = lean_ctor_get(v___x_1079_, 0);
v_isSharedCheck_1129_ = !lean_is_exclusive(v___x_1079_);
if (v_isSharedCheck_1129_ == 0)
{
v___x_1082_ = v___x_1079_;
v_isShared_1083_ = v_isSharedCheck_1129_;
goto v_resetjp_1081_;
}
else
{
lean_inc(v_a_1080_);
lean_dec(v___x_1079_);
v___x_1082_ = lean_box(0);
v_isShared_1083_ = v_isSharedCheck_1129_;
goto v_resetjp_1081_;
}
v_resetjp_1081_:
{
lean_object* v___y_1085_; uint8_t v___y_1086_; lean_object* v___y_1087_; lean_object* v___y_1088_; 
if (lean_obj_tag(v_a_1080_) == 0)
{
lean_object* v_a_1094_; lean_object* v___x_1096_; uint8_t v_isShared_1097_; uint8_t v_isSharedCheck_1104_; 
lean_del_object(v___x_1082_);
lean_dec_ref(v_root_1077_);
v_a_1094_ = lean_ctor_get(v_a_1080_, 0);
v_isSharedCheck_1104_ = !lean_is_exclusive(v_a_1080_);
if (v_isSharedCheck_1104_ == 0)
{
v___x_1096_ = v_a_1080_;
v_isShared_1097_ = v_isSharedCheck_1104_;
goto v_resetjp_1095_;
}
else
{
lean_inc(v_a_1094_);
lean_dec(v_a_1080_);
v___x_1096_ = lean_box(0);
v_isShared_1097_ = v_isSharedCheck_1104_;
goto v_resetjp_1095_;
}
v_resetjp_1095_:
{
lean_object* v___x_1098_; lean_object* v___x_1099_; lean_object* v___x_1101_; 
v___x_1098_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_1099_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_1098_, v_a_1094_);
if (v_isShared_1097_ == 0)
{
lean_ctor_set(v___x_1096_, 0, v___x_1099_);
v___x_1101_ = v___x_1096_;
goto v_reusejp_1100_;
}
else
{
lean_object* v_reuseFailAlloc_1103_; 
v_reuseFailAlloc_1103_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1103_, 0, v___x_1099_);
v___x_1101_ = v_reuseFailAlloc_1103_;
goto v_reusejp_1100_;
}
v_reusejp_1100_:
{
lean_object* v___x_1102_; 
v___x_1102_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1102_, 0, v___x_1101_);
return v___x_1102_;
}
}
}
else
{
lean_object* v_a_1105_; 
v_a_1105_ = lean_ctor_get(v_a_1080_, 0);
lean_inc(v_a_1105_);
lean_dec_ref_known(v_a_1080_, 1);
if (lean_obj_tag(v_a_1105_) == 0)
{
lean_object* v___x_1106_; lean_object* v___x_1107_; 
lean_del_object(v___x_1082_);
lean_dec_ref(v_root_1077_);
v___x_1106_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__3);
v___x_1107_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1107_, 0, v___x_1106_);
return v___x_1107_;
}
else
{
lean_object* v_val_1108_; lean_object* v___y_1110_; lean_object* v___x_1126_; 
v_val_1108_ = lean_ctor_get(v_a_1105_, 0);
lean_inc(v_val_1108_);
lean_dec_ref_known(v_a_1105_, 1);
v___x_1126_ = lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f(v_val_1108_, v_lang_1075_);
if (lean_obj_tag(v___x_1126_) == 0)
{
lean_object* v___x_1127_; 
v___x_1127_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___closed__0);
v___y_1110_ = v___x_1127_;
goto v___jp_1109_;
}
else
{
lean_object* v_val_1128_; 
v_val_1128_ = lean_ctor_get(v___x_1126_, 0);
lean_inc(v_val_1128_);
lean_dec_ref_known(v___x_1126_, 1);
v___y_1110_ = v_val_1128_;
goto v___jp_1109_;
}
v___jp_1109_:
{
lean_object* v_packagesDir_x3f_1111_; 
v_packagesDir_x3f_1111_ = lean_ctor_get(v_val_1108_, 2);
lean_inc(v_packagesDir_x3f_1111_);
if (lean_obj_tag(v_packagesDir_x3f_1111_) == 0)
{
uint8_t v_proved_1112_; lean_object* v_require_1113_; lean_object* v___x_1114_; 
lean_dec_ref(v_root_1077_);
v_proved_1112_ = lean_ctor_get_uint8(v_val_1108_, sizeof(void*)*5);
v_require_1113_ = lean_ctor_get(v_val_1108_, 1);
lean_inc_ref(v_require_1113_);
lean_dec(v_val_1108_);
v___x_1114_ = lean_box(0);
v___y_1085_ = v___y_1110_;
v___y_1086_ = v_proved_1112_;
v___y_1087_ = v_require_1113_;
v___y_1088_ = v___x_1114_;
goto v___jp_1084_;
}
else
{
uint8_t v_proved_1115_; lean_object* v_require_1116_; lean_object* v_val_1117_; lean_object* v___x_1119_; uint8_t v_isShared_1120_; uint8_t v_isSharedCheck_1125_; 
v_proved_1115_ = lean_ctor_get_uint8(v_val_1108_, sizeof(void*)*5);
v_require_1116_ = lean_ctor_get(v_val_1108_, 1);
lean_inc_ref(v_require_1116_);
lean_dec(v_val_1108_);
v_val_1117_ = lean_ctor_get(v_packagesDir_x3f_1111_, 0);
v_isSharedCheck_1125_ = !lean_is_exclusive(v_packagesDir_x3f_1111_);
if (v_isSharedCheck_1125_ == 0)
{
v___x_1119_ = v_packagesDir_x3f_1111_;
v_isShared_1120_ = v_isSharedCheck_1125_;
goto v_resetjp_1118_;
}
else
{
lean_inc(v_val_1117_);
lean_dec(v_packagesDir_x3f_1111_);
v___x_1119_ = lean_box(0);
v_isShared_1120_ = v_isSharedCheck_1125_;
goto v_resetjp_1118_;
}
v_resetjp_1118_:
{
lean_object* v___x_1121_; lean_object* v___x_1123_; 
v___x_1121_ = l_System_FilePath_join(v_root_1077_, v_val_1117_);
if (v_isShared_1120_ == 0)
{
lean_ctor_set(v___x_1119_, 0, v___x_1121_);
v___x_1123_ = v___x_1119_;
goto v_reusejp_1122_;
}
else
{
lean_object* v_reuseFailAlloc_1124_; 
v_reuseFailAlloc_1124_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1124_, 0, v___x_1121_);
v___x_1123_ = v_reuseFailAlloc_1124_;
goto v_reusejp_1122_;
}
v_reusejp_1122_:
{
v___y_1085_ = v___y_1110_;
v___y_1086_ = v_proved_1115_;
v___y_1087_ = v_require_1116_;
v___y_1088_ = v___x_1123_;
goto v___jp_1084_;
}
}
}
}
}
}
v___jp_1084_:
{
lean_object* v___x_1089_; lean_object* v___x_1090_; lean_object* v___x_1092_; 
v___x_1089_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1089_, 0, v___y_1085_);
lean_ctor_set(v___x_1089_, 1, v___y_1087_);
lean_ctor_set(v___x_1089_, 2, v___y_1088_);
lean_ctor_set_uint8(v___x_1089_, sizeof(void*)*3, v___y_1086_);
v___x_1090_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1090_, 0, v___x_1089_);
if (v_isShared_1083_ == 0)
{
lean_ctor_set(v___x_1082_, 0, v___x_1090_);
v___x_1092_ = v___x_1082_;
goto v_reusejp_1091_;
}
else
{
lean_object* v_reuseFailAlloc_1093_; 
v_reuseFailAlloc_1093_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1093_, 0, v___x_1090_);
v___x_1092_ = v_reuseFailAlloc_1093_;
goto v_reusejp_1091_;
}
v_reusejp_1091_:
{
return v___x_1092_;
}
}
}
}
else
{
lean_object* v_a_1130_; lean_object* v___x_1132_; uint8_t v_isShared_1133_; uint8_t v_isSharedCheck_1137_; 
lean_dec_ref(v_root_1077_);
v_a_1130_ = lean_ctor_get(v___x_1079_, 0);
v_isSharedCheck_1137_ = !lean_is_exclusive(v___x_1079_);
if (v_isSharedCheck_1137_ == 0)
{
v___x_1132_ = v___x_1079_;
v_isShared_1133_ = v_isSharedCheck_1137_;
goto v_resetjp_1131_;
}
else
{
lean_inc(v_a_1130_);
lean_dec(v___x_1079_);
v___x_1132_ = lean_box(0);
v_isShared_1133_ = v_isSharedCheck_1137_;
goto v_resetjp_1131_;
}
v_resetjp_1131_:
{
lean_object* v___x_1135_; 
if (v_isShared_1133_ == 0)
{
v___x_1135_ = v___x_1132_;
goto v_reusejp_1134_;
}
else
{
lean_object* v_reuseFailAlloc_1136_; 
v_reuseFailAlloc_1136_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1136_, 0, v_a_1130_);
v___x_1135_ = v_reuseFailAlloc_1136_;
goto v_reusejp_1134_;
}
v_reusejp_1134_:
{
return v___x_1135_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings___boxed(lean_object* v_lang_1138_, lean_object* v_languages_1139_, lean_object* v_root_1140_, lean_object* v_a_1141_){
_start:
{
lean_object* v_res_1142_; 
v_res_1142_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings(v_lang_1138_, v_languages_1139_, v_root_1140_);
lean_dec_ref(v_lang_1138_);
return v_res_1142_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings(lean_object* v_backend_1143_, lean_object* v_root_1144_){
_start:
{
lean_object* v_lang_1146_; lean_object* v_languages_1147_; lean_object* v___x_1148_; 
v_lang_1146_ = lean_ctor_get(v_backend_1143_, 0);
lean_inc_ref(v_lang_1146_);
v_languages_1147_ = lean_ctor_get(v_backend_1143_, 3);
lean_inc_ref(v_languages_1147_);
lean_dec_ref(v_backend_1143_);
v___x_1148_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_loadSettings(v_lang_1146_, v_languages_1147_, v_root_1144_);
lean_dec_ref(v_lang_1146_);
return v___x_1148_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings___boxed(lean_object* v_backend_1149_, lean_object* v_root_1150_, lean_object* v_a_1151_){
_start:
{
lean_object* v_res_1152_; 
v_res_1152_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_settings(v_backend_1149_, v_root_1150_);
return v_res_1152_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir(lean_object* v_root_1154_){
_start:
{
lean_object* v___x_1155_; lean_object* v___x_1156_; 
v___x_1155_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir___closed__0));
v___x_1156_ = l_System_FilePath_join(v_root_1154_, v___x_1155_);
return v___x_1156_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__0(lean_object* v_a_1157_, lean_object* v_a_1158_){
_start:
{
if (lean_obj_tag(v_a_1157_) == 0)
{
lean_object* v___x_1159_; 
v___x_1159_ = l_List_reverse___redArg(v_a_1158_);
return v___x_1159_;
}
else
{
lean_object* v_head_1160_; lean_object* v_tail_1161_; lean_object* v___x_1163_; uint8_t v_isShared_1164_; uint8_t v_isSharedCheck_1171_; 
v_head_1160_ = lean_ctor_get(v_a_1157_, 0);
v_tail_1161_ = lean_ctor_get(v_a_1157_, 1);
v_isSharedCheck_1171_ = !lean_is_exclusive(v_a_1157_);
if (v_isSharedCheck_1171_ == 0)
{
v___x_1163_ = v_a_1157_;
v_isShared_1164_ = v_isSharedCheck_1171_;
goto v_resetjp_1162_;
}
else
{
lean_inc(v_tail_1161_);
lean_inc(v_head_1160_);
lean_dec(v_a_1157_);
v___x_1163_ = lean_box(0);
v_isShared_1164_ = v_isSharedCheck_1171_;
goto v_resetjp_1162_;
}
v_resetjp_1162_:
{
lean_object* v___x_1165_; lean_object* v___x_1166_; lean_object* v___x_1168_; 
v___x_1165_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0));
v___x_1166_ = lean_string_append(v_head_1160_, v___x_1165_);
if (v_isShared_1164_ == 0)
{
lean_ctor_set(v___x_1163_, 1, v_a_1158_);
lean_ctor_set(v___x_1163_, 0, v___x_1166_);
v___x_1168_ = v___x_1163_;
goto v_reusejp_1167_;
}
else
{
lean_object* v_reuseFailAlloc_1170_; 
v_reuseFailAlloc_1170_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1170_, 0, v___x_1166_);
lean_ctor_set(v_reuseFailAlloc_1170_, 1, v_a_1158_);
v___x_1168_ = v_reuseFailAlloc_1170_;
goto v_reusejp_1167_;
}
v_reusejp_1167_:
{
v_a_1157_ = v_tail_1161_;
v_a_1158_ = v___x_1168_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__1(lean_object* v_a_1172_, lean_object* v_a_1173_){
_start:
{
if (lean_obj_tag(v_a_1172_) == 0)
{
lean_object* v___x_1174_; 
v___x_1174_ = l_List_reverse___redArg(v_a_1173_);
return v___x_1174_;
}
else
{
lean_object* v_head_1175_; lean_object* v_tail_1176_; lean_object* v___x_1178_; uint8_t v_isShared_1179_; uint8_t v_isSharedCheck_1189_; 
v_head_1175_ = lean_ctor_get(v_a_1172_, 0);
v_tail_1176_ = lean_ctor_get(v_a_1172_, 1);
v_isSharedCheck_1189_ = !lean_is_exclusive(v_a_1172_);
if (v_isSharedCheck_1189_ == 0)
{
v___x_1178_ = v_a_1172_;
v_isShared_1179_ = v_isSharedCheck_1189_;
goto v_resetjp_1177_;
}
else
{
lean_inc(v_tail_1176_);
lean_inc(v_head_1175_);
lean_dec(v_a_1172_);
v___x_1178_ = lean_box(0);
v_isShared_1179_ = v_isSharedCheck_1189_;
goto v_resetjp_1177_;
}
v_resetjp_1177_:
{
lean_object* v___x_1180_; lean_object* v___x_1181_; lean_object* v___x_1182_; lean_object* v___x_1183_; lean_object* v___x_1184_; lean_object* v___x_1186_; 
v___x_1180_ = lean_unsigned_to_nat(0u);
v___x_1181_ = lean_string_utf8_byte_size(v_head_1175_);
v___x_1182_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1182_, 0, v_head_1175_);
lean_ctor_set(v___x_1182_, 1, v___x_1180_);
lean_ctor_set(v___x_1182_, 2, v___x_1181_);
v___x_1183_ = l_String_Slice_trimAscii(v___x_1182_);
v___x_1184_ = l_String_Slice_toString(v___x_1183_);
lean_dec_ref(v___x_1183_);
if (v_isShared_1179_ == 0)
{
lean_ctor_set(v___x_1178_, 1, v_a_1173_);
lean_ctor_set(v___x_1178_, 0, v___x_1184_);
v___x_1186_ = v___x_1178_;
goto v_reusejp_1185_;
}
else
{
lean_object* v_reuseFailAlloc_1188_; 
v_reuseFailAlloc_1188_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1188_, 0, v___x_1184_);
lean_ctor_set(v_reuseFailAlloc_1188_, 1, v_a_1173_);
v___x_1186_ = v_reuseFailAlloc_1188_;
goto v_reusejp_1185_;
}
v_reusejp_1185_:
{
v_a_1172_ = v_tail_1176_;
v_a_1173_ = v___x_1186_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2(lean_object* v___x_1190_, lean_object* v_as_1191_, size_t v_i_1192_, size_t v_stop_1193_, lean_object* v_b_1194_){
_start:
{
lean_object* v___y_1196_; uint8_t v___x_1200_; 
v___x_1200_ = lean_usize_dec_eq(v_i_1192_, v_stop_1193_);
if (v___x_1200_ == 0)
{
lean_object* v___x_1201_; uint8_t v___x_1202_; 
v___x_1201_ = lean_array_uget_borrowed(v_as_1191_, v_i_1192_);
v___x_1202_ = l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(v___x_1201_, v___x_1190_);
if (v___x_1202_ == 0)
{
lean_object* v___x_1203_; 
lean_inc(v___x_1201_);
v___x_1203_ = lean_array_push(v_b_1194_, v___x_1201_);
v___y_1196_ = v___x_1203_;
goto v___jp_1195_;
}
else
{
v___y_1196_ = v_b_1194_;
goto v___jp_1195_;
}
}
else
{
return v_b_1194_;
}
v___jp_1195_:
{
size_t v___x_1197_; size_t v___x_1198_; 
v___x_1197_ = ((size_t)1ULL);
v___x_1198_ = lean_usize_add(v_i_1192_, v___x_1197_);
v_i_1192_ = v___x_1198_;
v_b_1194_ = v___y_1196_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2___boxed(lean_object* v___x_1204_, lean_object* v_as_1205_, lean_object* v_i_1206_, lean_object* v_stop_1207_, lean_object* v_b_1208_){
_start:
{
size_t v_i_boxed_1209_; size_t v_stop_boxed_1210_; lean_object* v_res_1211_; 
v_i_boxed_1209_ = lean_unbox_usize(v_i_1206_);
lean_dec(v_i_1206_);
v_stop_boxed_1210_ = lean_unbox_usize(v_stop_1207_);
lean_dec(v_stop_1207_);
v_res_1211_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2(v___x_1204_, v_as_1205_, v_i_boxed_1209_, v_stop_boxed_1210_, v_b_1208_);
lean_dec_ref(v_as_1205_);
lean_dec(v___x_1204_);
return v_res_1211_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare(lean_object* v_backend_1219_, lean_object* v_ctx_1220_){
_start:
{
lean_object* v_failure_1223_; lean_object* v_root_1229_; lean_object* v_workspace_1230_; lean_object* v___x_1231_; 
v_root_1229_ = lean_ctor_get(v_ctx_1220_, 1);
lean_inc_ref(v_root_1229_);
v_workspace_1230_ = lean_ctor_get(v_ctx_1220_, 4);
lean_inc_ref(v_workspace_1230_);
lean_dec_ref(v_ctx_1220_);
v___x_1231_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory(v_root_1229_, v_workspace_1230_);
if (lean_obj_tag(v___x_1231_) == 0)
{
lean_object* v_a_1232_; 
v_a_1232_ = lean_ctor_get(v___x_1231_, 0);
lean_inc(v_a_1232_);
lean_dec_ref_known(v___x_1231_, 1);
if (lean_obj_tag(v_a_1232_) == 0)
{
lean_object* v_a_1233_; 
lean_dec_ref(v_root_1229_);
v_a_1233_ = lean_ctor_get(v_a_1232_, 0);
lean_inc(v_a_1233_);
lean_dec_ref_known(v_a_1232_, 1);
v_failure_1223_ = v_a_1233_;
goto v___jp_1222_;
}
else
{
lean_object* v___x_1234_; lean_object* v___x_1235_; 
lean_dec(v_a_1232_);
lean_inc_ref(v_root_1229_);
v___x_1234_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir(v_root_1229_);
lean_inc_ref(v___x_1234_);
v___x_1235_ = l_IO_FS_createDirAll(v___x_1234_);
if (lean_obj_tag(v___x_1235_) == 0)
{
lean_object* v___x_1236_; lean_object* v___x_1237_; 
lean_dec_ref_known(v___x_1235_, 1);
v___x_1236_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__0));
v___x_1237_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkFile(v_root_1229_, v___x_1236_);
if (lean_obj_tag(v___x_1237_) == 0)
{
lean_object* v_a_1238_; 
v_a_1238_ = lean_ctor_get(v___x_1237_, 0);
lean_inc(v_a_1238_);
lean_dec_ref_known(v___x_1237_, 1);
if (lean_obj_tag(v_a_1238_) == 0)
{
lean_object* v_a_1239_; 
lean_dec_ref(v___x_1234_);
v_a_1239_ = lean_ctor_get(v_a_1238_, 0);
lean_inc(v_a_1239_);
lean_dec_ref_known(v_a_1238_, 1);
v_failure_1223_ = v_a_1239_;
goto v___jp_1222_;
}
else
{
lean_object* v___x_1240_; lean_object* v___x_1241_; lean_object* v___y_1243_; lean_object* v___y_1244_; lean_object* v___y_1261_; lean_object* v___y_1262_; lean_object* v___y_1263_; lean_object* v___y_1266_; lean_object* v___y_1267_; lean_object* v___y_1268_; lean_object* v_current_1279_; lean_object* v___x_1298_; 
lean_dec(v_a_1238_);
v___x_1240_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__1));
v___x_1241_ = l_System_FilePath_join(v___x_1234_, v___x_1240_);
v___x_1298_ = l_IO_FS_readFile(v___x_1241_);
if (lean_obj_tag(v___x_1298_) == 0)
{
lean_object* v_a_1299_; 
v_a_1299_ = lean_ctor_get(v___x_1298_, 0);
lean_inc(v_a_1299_);
lean_dec_ref_known(v___x_1298_, 1);
v_current_1279_ = v_a_1299_;
goto v___jp_1278_;
}
else
{
lean_object* v___x_1300_; 
lean_dec_ref_known(v___x_1298_, 1);
v___x_1300_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v_current_1279_ = v___x_1300_;
goto v___jp_1278_;
}
v___jp_1242_:
{
lean_object* v___x_1245_; lean_object* v___x_1246_; lean_object* v___x_1247_; lean_object* v___x_1248_; lean_object* v___x_1249_; lean_object* v___x_1250_; lean_object* v___x_1251_; 
v___x_1245_ = lean_array_to_list(v___y_1243_);
v___x_1246_ = lean_box(0);
v___x_1247_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__0(v___x_1245_, v___x_1246_);
v___x_1248_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read___closed__0));
v___x_1249_ = l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(v___x_1248_, v___x_1247_);
lean_dec(v___x_1247_);
v___x_1250_ = lean_string_append(v___y_1244_, v___x_1249_);
lean_dec_ref(v___x_1249_);
v___x_1251_ = l_IO_FS_writeFile(v___x_1241_, v___x_1250_);
lean_dec_ref(v___x_1250_);
lean_dec_ref(v___x_1241_);
if (lean_obj_tag(v___x_1251_) == 0)
{
lean_dec_ref_known(v___x_1251_, 1);
goto v___jp_1226_;
}
else
{
lean_object* v_a_1252_; lean_object* v___x_1254_; uint8_t v_isShared_1255_; uint8_t v_isSharedCheck_1259_; 
v_a_1252_ = lean_ctor_get(v___x_1251_, 0);
v_isSharedCheck_1259_ = !lean_is_exclusive(v___x_1251_);
if (v_isSharedCheck_1259_ == 0)
{
v___x_1254_ = v___x_1251_;
v_isShared_1255_ = v_isSharedCheck_1259_;
goto v_resetjp_1253_;
}
else
{
lean_inc(v_a_1252_);
lean_dec(v___x_1251_);
v___x_1254_ = lean_box(0);
v_isShared_1255_ = v_isSharedCheck_1259_;
goto v_resetjp_1253_;
}
v_resetjp_1253_:
{
lean_object* v___x_1257_; 
if (v_isShared_1255_ == 0)
{
v___x_1257_ = v___x_1254_;
goto v_reusejp_1256_;
}
else
{
lean_object* v_reuseFailAlloc_1258_; 
v_reuseFailAlloc_1258_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1258_, 0, v_a_1252_);
v___x_1257_ = v_reuseFailAlloc_1258_;
goto v_reusejp_1256_;
}
v_reusejp_1256_:
{
return v___x_1257_;
}
}
}
}
v___jp_1260_:
{
lean_object* v___x_1264_; 
v___x_1264_ = lean_string_append(v___y_1262_, v___y_1261_);
v___y_1243_ = v___y_1263_;
v___y_1244_ = v___x_1264_;
goto v___jp_1242_;
}
v___jp_1265_:
{
lean_object* v___x_1269_; lean_object* v___x_1270_; uint8_t v___x_1271_; 
v___x_1269_ = lean_array_get_size(v___y_1268_);
v___x_1270_ = lean_unsigned_to_nat(0u);
v___x_1271_ = lean_nat_dec_eq(v___x_1269_, v___x_1270_);
if (v___x_1271_ == 0)
{
lean_object* v___x_1272_; uint8_t v___x_1273_; 
v___x_1272_ = lean_string_utf8_byte_size(v___y_1267_);
v___x_1273_ = lean_nat_dec_eq(v___x_1272_, v___x_1270_);
if (v___x_1273_ == 0)
{
lean_object* v___x_1274_; uint8_t v___x_1275_; 
v___x_1274_ = lean_string_utf8_byte_size(v___y_1266_);
v___x_1275_ = lean_nat_dec_le(v___x_1274_, v___x_1272_);
if (v___x_1275_ == 0)
{
v___y_1261_ = v___y_1266_;
v___y_1262_ = v___y_1267_;
v___y_1263_ = v___y_1268_;
goto v___jp_1260_;
}
else
{
lean_object* v___x_1276_; uint8_t v___x_1277_; 
v___x_1276_ = lean_nat_sub(v___x_1272_, v___x_1274_);
v___x_1277_ = lean_string_memcmp(v___y_1267_, v___y_1266_, v___x_1276_, v___x_1270_, v___x_1274_);
lean_dec(v___x_1276_);
if (v___x_1277_ == 0)
{
v___y_1261_ = v___y_1266_;
v___y_1262_ = v___y_1267_;
v___y_1263_ = v___y_1268_;
goto v___jp_1260_;
}
else
{
v___y_1243_ = v___y_1268_;
v___y_1244_ = v___y_1267_;
goto v___jp_1242_;
}
}
}
else
{
v___y_1243_ = v___y_1268_;
v___y_1244_ = v___y_1267_;
goto v___jp_1242_;
}
}
else
{
lean_dec_ref(v___y_1268_);
lean_dec_ref(v___y_1267_);
lean_dec_ref(v___x_1241_);
goto v___jp_1226_;
}
}
v___jp_1278_:
{
lean_object* v___x_1280_; lean_object* v___x_1281_; lean_object* v___x_1282_; lean_object* v___x_1283_; lean_object* v_ignored_1284_; lean_object* v___x_1285_; lean_object* v___x_1286_; lean_object* v___x_1287_; lean_object* v___x_1288_; uint8_t v___x_1289_; 
v___x_1280_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render___closed__0));
v___x_1281_ = lean_unsigned_to_nat(0u);
v___x_1282_ = lean_box(0);
v___x_1283_ = l_String_splitOnAux(v_current_1279_, v___x_1280_, v___x_1281_, v___x_1281_, v___x_1281_, v___x_1282_);
v_ignored_1284_ = lean_ctor_get(v_backend_1219_, 12);
v___x_1285_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___closed__3));
v___x_1286_ = l_Array_append___redArg(v___x_1285_, v_ignored_1284_);
v___x_1287_ = lean_array_get_size(v___x_1286_);
v___x_1288_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Project_0__Leanfran_Embed_Project_matching___closed__1));
v___x_1289_ = lean_nat_dec_lt(v___x_1281_, v___x_1287_);
if (v___x_1289_ == 0)
{
lean_dec_ref(v___x_1286_);
lean_dec(v___x_1283_);
v___y_1266_ = v___x_1280_;
v___y_1267_ = v_current_1279_;
v___y_1268_ = v___x_1288_;
goto v___jp_1265_;
}
else
{
lean_object* v___x_1290_; uint8_t v___x_1291_; 
v___x_1290_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Project_prepare_spec__1(v___x_1283_, v___x_1282_);
v___x_1291_ = lean_nat_dec_le(v___x_1287_, v___x_1287_);
if (v___x_1291_ == 0)
{
if (v___x_1289_ == 0)
{
lean_dec(v___x_1290_);
lean_dec_ref(v___x_1286_);
v___y_1266_ = v___x_1280_;
v___y_1267_ = v_current_1279_;
v___y_1268_ = v___x_1288_;
goto v___jp_1265_;
}
else
{
size_t v___x_1292_; size_t v___x_1293_; lean_object* v___x_1294_; 
v___x_1292_ = ((size_t)0ULL);
v___x_1293_ = lean_usize_of_nat(v___x_1287_);
v___x_1294_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2(v___x_1290_, v___x_1286_, v___x_1292_, v___x_1293_, v___x_1288_);
lean_dec_ref(v___x_1286_);
lean_dec(v___x_1290_);
v___y_1266_ = v___x_1280_;
v___y_1267_ = v_current_1279_;
v___y_1268_ = v___x_1294_;
goto v___jp_1265_;
}
}
else
{
size_t v___x_1295_; size_t v___x_1296_; lean_object* v___x_1297_; 
v___x_1295_ = ((size_t)0ULL);
v___x_1296_ = lean_usize_of_nat(v___x_1287_);
v___x_1297_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Project_prepare_spec__2(v___x_1290_, v___x_1286_, v___x_1295_, v___x_1296_, v___x_1288_);
lean_dec_ref(v___x_1286_);
lean_dec(v___x_1290_);
v___y_1266_ = v___x_1280_;
v___y_1267_ = v_current_1279_;
v___y_1268_ = v___x_1297_;
goto v___jp_1265_;
}
}
}
}
}
else
{
lean_dec_ref(v___x_1234_);
return v___x_1237_;
}
}
else
{
lean_object* v_a_1301_; lean_object* v___x_1303_; uint8_t v_isShared_1304_; uint8_t v_isSharedCheck_1308_; 
lean_dec_ref(v___x_1234_);
lean_dec_ref(v_root_1229_);
v_a_1301_ = lean_ctor_get(v___x_1235_, 0);
v_isSharedCheck_1308_ = !lean_is_exclusive(v___x_1235_);
if (v_isSharedCheck_1308_ == 0)
{
v___x_1303_ = v___x_1235_;
v_isShared_1304_ = v_isSharedCheck_1308_;
goto v_resetjp_1302_;
}
else
{
lean_inc(v_a_1301_);
lean_dec(v___x_1235_);
v___x_1303_ = lean_box(0);
v_isShared_1304_ = v_isSharedCheck_1308_;
goto v_resetjp_1302_;
}
v_resetjp_1302_:
{
lean_object* v___x_1306_; 
if (v_isShared_1304_ == 0)
{
v___x_1306_ = v___x_1303_;
goto v_reusejp_1305_;
}
else
{
lean_object* v_reuseFailAlloc_1307_; 
v_reuseFailAlloc_1307_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1307_, 0, v_a_1301_);
v___x_1306_ = v_reuseFailAlloc_1307_;
goto v_reusejp_1305_;
}
v_reusejp_1305_:
{
return v___x_1306_;
}
}
}
}
}
else
{
lean_dec_ref(v_root_1229_);
return v___x_1231_;
}
v___jp_1222_:
{
lean_object* v___x_1224_; lean_object* v___x_1225_; 
v___x_1224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1224_, 0, v_failure_1223_);
v___x_1225_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1225_, 0, v___x_1224_);
return v___x_1225_;
}
v___jp_1226_:
{
lean_object* v___x_1227_; lean_object* v___x_1228_; 
v___x_1227_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_checkDirectory___closed__0));
v___x_1228_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1228_, 0, v___x_1227_);
return v___x_1228_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare___boxed(lean_object* v_backend_1309_, lean_object* v_ctx_1310_, lean_object* v_a_1311_){
_start:
{
lean_object* v_res_1312_; 
v_res_1312_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_prepare(v_backend_1309_, v_ctx_1310_);
lean_dec_ref(v_backend_1309_);
return v_res_1312_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(lean_object* v_root_1314_, uint8_t v_exclusive_1315_, lean_object* v_action_1316_){
_start:
{
lean_object* v_dir_1318_; lean_object* v___x_1319_; lean_object* v___x_1320_; uint8_t v___x_1321_; 
v_dir_1318_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_stateDir(v_root_1314_);
v___x_1319_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___closed__0));
lean_inc_ref(v_dir_1318_);
v___x_1320_ = l_System_FilePath_join(v_dir_1318_, v___x_1319_);
v___x_1321_ = l_System_FilePath_pathExists(v___x_1320_);
if (v_exclusive_1315_ == 0)
{
if (v___x_1321_ == 0)
{
lean_object* v___x_1389_; 
lean_dec_ref(v___x_1320_);
lean_dec_ref(v_dir_1318_);
v___x_1389_ = lean_apply_1(v_action_1316_, lean_box(0));
return v___x_1389_;
}
else
{
goto v___jp_1322_;
}
}
else
{
goto v___jp_1322_;
}
v___jp_1322_:
{
lean_object* v___x_1323_; 
v___x_1323_ = l_IO_FS_createDirAll(v_dir_1318_);
if (lean_obj_tag(v___x_1323_) == 0)
{
uint8_t v___x_1324_; lean_object* v___x_1325_; 
lean_dec_ref_known(v___x_1323_, 1);
v___x_1324_ = 4;
v___x_1325_ = lean_io_prim_handle_mk(v___x_1320_, v___x_1324_);
lean_dec_ref(v___x_1320_);
if (lean_obj_tag(v___x_1325_) == 0)
{
lean_object* v_a_1326_; lean_object* v___x_1327_; 
v_a_1326_ = lean_ctor_get(v___x_1325_, 0);
lean_inc(v_a_1326_);
lean_dec_ref_known(v___x_1325_, 1);
v___x_1327_ = lean_io_prim_handle_lock(v_a_1326_, v_exclusive_1315_);
if (lean_obj_tag(v___x_1327_) == 0)
{
lean_object* v_r_1328_; 
lean_dec_ref_known(v___x_1327_, 1);
v_r_1328_ = lean_apply_1(v_action_1316_, lean_box(0));
if (lean_obj_tag(v_r_1328_) == 0)
{
lean_object* v_a_1329_; lean_object* v___x_1330_; 
v_a_1329_ = lean_ctor_get(v_r_1328_, 0);
lean_inc(v_a_1329_);
lean_dec_ref_known(v_r_1328_, 1);
v___x_1330_ = lean_io_prim_handle_unlock(v_a_1326_);
lean_dec(v_a_1326_);
if (lean_obj_tag(v___x_1330_) == 0)
{
lean_object* v___x_1332_; uint8_t v_isShared_1333_; uint8_t v_isSharedCheck_1337_; 
v_isSharedCheck_1337_ = !lean_is_exclusive(v___x_1330_);
if (v_isSharedCheck_1337_ == 0)
{
lean_object* v_unused_1338_; 
v_unused_1338_ = lean_ctor_get(v___x_1330_, 0);
lean_dec(v_unused_1338_);
v___x_1332_ = v___x_1330_;
v_isShared_1333_ = v_isSharedCheck_1337_;
goto v_resetjp_1331_;
}
else
{
lean_dec(v___x_1330_);
v___x_1332_ = lean_box(0);
v_isShared_1333_ = v_isSharedCheck_1337_;
goto v_resetjp_1331_;
}
v_resetjp_1331_:
{
lean_object* v___x_1335_; 
if (v_isShared_1333_ == 0)
{
lean_ctor_set(v___x_1332_, 0, v_a_1329_);
v___x_1335_ = v___x_1332_;
goto v_reusejp_1334_;
}
else
{
lean_object* v_reuseFailAlloc_1336_; 
v_reuseFailAlloc_1336_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1336_, 0, v_a_1329_);
v___x_1335_ = v_reuseFailAlloc_1336_;
goto v_reusejp_1334_;
}
v_reusejp_1334_:
{
return v___x_1335_;
}
}
}
else
{
lean_object* v_a_1339_; lean_object* v___x_1341_; uint8_t v_isShared_1342_; uint8_t v_isSharedCheck_1346_; 
lean_dec(v_a_1329_);
v_a_1339_ = lean_ctor_get(v___x_1330_, 0);
v_isSharedCheck_1346_ = !lean_is_exclusive(v___x_1330_);
if (v_isSharedCheck_1346_ == 0)
{
v___x_1341_ = v___x_1330_;
v_isShared_1342_ = v_isSharedCheck_1346_;
goto v_resetjp_1340_;
}
else
{
lean_inc(v_a_1339_);
lean_dec(v___x_1330_);
v___x_1341_ = lean_box(0);
v_isShared_1342_ = v_isSharedCheck_1346_;
goto v_resetjp_1340_;
}
v_resetjp_1340_:
{
lean_object* v___x_1344_; 
if (v_isShared_1342_ == 0)
{
v___x_1344_ = v___x_1341_;
goto v_reusejp_1343_;
}
else
{
lean_object* v_reuseFailAlloc_1345_; 
v_reuseFailAlloc_1345_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1345_, 0, v_a_1339_);
v___x_1344_ = v_reuseFailAlloc_1345_;
goto v_reusejp_1343_;
}
v_reusejp_1343_:
{
return v___x_1344_;
}
}
}
}
else
{
lean_object* v_a_1347_; lean_object* v___x_1348_; 
v_a_1347_ = lean_ctor_get(v_r_1328_, 0);
lean_inc(v_a_1347_);
lean_dec_ref_known(v_r_1328_, 1);
v___x_1348_ = lean_io_prim_handle_unlock(v_a_1326_);
lean_dec(v_a_1326_);
if (lean_obj_tag(v___x_1348_) == 0)
{
lean_object* v___x_1350_; uint8_t v_isShared_1351_; uint8_t v_isSharedCheck_1355_; 
v_isSharedCheck_1355_ = !lean_is_exclusive(v___x_1348_);
if (v_isSharedCheck_1355_ == 0)
{
lean_object* v_unused_1356_; 
v_unused_1356_ = lean_ctor_get(v___x_1348_, 0);
lean_dec(v_unused_1356_);
v___x_1350_ = v___x_1348_;
v_isShared_1351_ = v_isSharedCheck_1355_;
goto v_resetjp_1349_;
}
else
{
lean_dec(v___x_1348_);
v___x_1350_ = lean_box(0);
v_isShared_1351_ = v_isSharedCheck_1355_;
goto v_resetjp_1349_;
}
v_resetjp_1349_:
{
lean_object* v___x_1353_; 
if (v_isShared_1351_ == 0)
{
lean_ctor_set_tag(v___x_1350_, 1);
lean_ctor_set(v___x_1350_, 0, v_a_1347_);
v___x_1353_ = v___x_1350_;
goto v_reusejp_1352_;
}
else
{
lean_object* v_reuseFailAlloc_1354_; 
v_reuseFailAlloc_1354_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1354_, 0, v_a_1347_);
v___x_1353_ = v_reuseFailAlloc_1354_;
goto v_reusejp_1352_;
}
v_reusejp_1352_:
{
return v___x_1353_;
}
}
}
else
{
lean_object* v_a_1357_; lean_object* v___x_1359_; uint8_t v_isShared_1360_; uint8_t v_isSharedCheck_1364_; 
lean_dec(v_a_1347_);
v_a_1357_ = lean_ctor_get(v___x_1348_, 0);
v_isSharedCheck_1364_ = !lean_is_exclusive(v___x_1348_);
if (v_isSharedCheck_1364_ == 0)
{
v___x_1359_ = v___x_1348_;
v_isShared_1360_ = v_isSharedCheck_1364_;
goto v_resetjp_1358_;
}
else
{
lean_inc(v_a_1357_);
lean_dec(v___x_1348_);
v___x_1359_ = lean_box(0);
v_isShared_1360_ = v_isSharedCheck_1364_;
goto v_resetjp_1358_;
}
v_resetjp_1358_:
{
lean_object* v___x_1362_; 
if (v_isShared_1360_ == 0)
{
v___x_1362_ = v___x_1359_;
goto v_reusejp_1361_;
}
else
{
lean_object* v_reuseFailAlloc_1363_; 
v_reuseFailAlloc_1363_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1363_, 0, v_a_1357_);
v___x_1362_ = v_reuseFailAlloc_1363_;
goto v_reusejp_1361_;
}
v_reusejp_1361_:
{
return v___x_1362_;
}
}
}
}
}
else
{
lean_object* v_a_1365_; lean_object* v___x_1367_; uint8_t v_isShared_1368_; uint8_t v_isSharedCheck_1372_; 
lean_dec(v_a_1326_);
lean_dec_ref(v_action_1316_);
v_a_1365_ = lean_ctor_get(v___x_1327_, 0);
v_isSharedCheck_1372_ = !lean_is_exclusive(v___x_1327_);
if (v_isSharedCheck_1372_ == 0)
{
v___x_1367_ = v___x_1327_;
v_isShared_1368_ = v_isSharedCheck_1372_;
goto v_resetjp_1366_;
}
else
{
lean_inc(v_a_1365_);
lean_dec(v___x_1327_);
v___x_1367_ = lean_box(0);
v_isShared_1368_ = v_isSharedCheck_1372_;
goto v_resetjp_1366_;
}
v_resetjp_1366_:
{
lean_object* v___x_1370_; 
if (v_isShared_1368_ == 0)
{
v___x_1370_ = v___x_1367_;
goto v_reusejp_1369_;
}
else
{
lean_object* v_reuseFailAlloc_1371_; 
v_reuseFailAlloc_1371_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1371_, 0, v_a_1365_);
v___x_1370_ = v_reuseFailAlloc_1371_;
goto v_reusejp_1369_;
}
v_reusejp_1369_:
{
return v___x_1370_;
}
}
}
}
else
{
lean_object* v_a_1373_; lean_object* v___x_1375_; uint8_t v_isShared_1376_; uint8_t v_isSharedCheck_1380_; 
lean_dec_ref(v_action_1316_);
v_a_1373_ = lean_ctor_get(v___x_1325_, 0);
v_isSharedCheck_1380_ = !lean_is_exclusive(v___x_1325_);
if (v_isSharedCheck_1380_ == 0)
{
v___x_1375_ = v___x_1325_;
v_isShared_1376_ = v_isSharedCheck_1380_;
goto v_resetjp_1374_;
}
else
{
lean_inc(v_a_1373_);
lean_dec(v___x_1325_);
v___x_1375_ = lean_box(0);
v_isShared_1376_ = v_isSharedCheck_1380_;
goto v_resetjp_1374_;
}
v_resetjp_1374_:
{
lean_object* v___x_1378_; 
if (v_isShared_1376_ == 0)
{
v___x_1378_ = v___x_1375_;
goto v_reusejp_1377_;
}
else
{
lean_object* v_reuseFailAlloc_1379_; 
v_reuseFailAlloc_1379_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1379_, 0, v_a_1373_);
v___x_1378_ = v_reuseFailAlloc_1379_;
goto v_reusejp_1377_;
}
v_reusejp_1377_:
{
return v___x_1378_;
}
}
}
}
else
{
lean_object* v_a_1381_; lean_object* v___x_1383_; uint8_t v_isShared_1384_; uint8_t v_isSharedCheck_1388_; 
lean_dec_ref(v___x_1320_);
lean_dec_ref(v_action_1316_);
v_a_1381_ = lean_ctor_get(v___x_1323_, 0);
v_isSharedCheck_1388_ = !lean_is_exclusive(v___x_1323_);
if (v_isSharedCheck_1388_ == 0)
{
v___x_1383_ = v___x_1323_;
v_isShared_1384_ = v_isSharedCheck_1388_;
goto v_resetjp_1382_;
}
else
{
lean_inc(v_a_1381_);
lean_dec(v___x_1323_);
v___x_1383_ = lean_box(0);
v_isShared_1384_ = v_isSharedCheck_1388_;
goto v_resetjp_1382_;
}
v_resetjp_1382_:
{
lean_object* v___x_1386_; 
if (v_isShared_1384_ == 0)
{
v___x_1386_ = v___x_1383_;
goto v_reusejp_1385_;
}
else
{
lean_object* v_reuseFailAlloc_1387_; 
v_reuseFailAlloc_1387_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1387_, 0, v_a_1381_);
v___x_1386_ = v_reuseFailAlloc_1387_;
goto v_reusejp_1385_;
}
v_reusejp_1385_:
{
return v___x_1386_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg___boxed(lean_object* v_root_1390_, lean_object* v_exclusive_1391_, lean_object* v_action_1392_, lean_object* v_a_1393_){
_start:
{
uint8_t v_exclusive_boxed_1394_; lean_object* v_res_1395_; 
v_exclusive_boxed_1394_ = lean_unbox(v_exclusive_1391_);
v_res_1395_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(v_root_1390_, v_exclusive_boxed_1394_, v_action_1392_);
return v_res_1395_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock(lean_object* v_00_u03b1_1396_, lean_object* v_root_1397_, uint8_t v_exclusive_1398_, lean_object* v_action_1399_){
_start:
{
lean_object* v___x_1401_; 
v___x_1401_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___redArg(v_root_1397_, v_exclusive_1398_, v_action_1399_);
return v___x_1401_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock___boxed(lean_object* v_00_u03b1_1402_, lean_object* v_root_1403_, lean_object* v_exclusive_1404_, lean_object* v_action_1405_, lean_object* v_a_1406_){
_start:
{
uint8_t v_exclusive_boxed_1407_; lean_object* v_res_1408_; 
v_exclusive_boxed_1407_ = lean_unbox(v_exclusive_1404_);
v_res_1408_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_withLock(v_00_u03b1_1402_, v_root_1403_, v_exclusive_boxed_1407_, v_action_1405_);
return v_res_1408_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Project(uint8_t builtin) {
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
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
