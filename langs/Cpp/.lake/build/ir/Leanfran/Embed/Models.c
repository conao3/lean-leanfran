// Lean compiler output
// Module: Leanfran.Embed.Models
// Imports: public import Init public meta import Init public import Leanfran.Embed.Workspace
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
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(lean_object*);
lean_object* l_String_Slice_slice_x21(lean_object*, lean_object*, lean_object*);
lean_object* lean_string_utf8_extract_fast(lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_string_utf8_next_fast(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* l_String_Slice_pos_x21(lean_object*, lean_object*);
uint8_t lean_string_get_byte_fast(lean_object*, lean_object*);
uint8_t lean_uint8_dec_eq(uint8_t, uint8_t);
lean_object* l_String_Slice_posGE___redArg(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(lean_object*, lean_object*);
lean_object* lean_array_mk(lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
uint32_t lean_string_utf8_get_fast(lean_object*, lean_object*);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_decEq___boxed(lean_object*, lean_object*);
lean_object* l_List_eraseDupsBy___redArg(lean_object*, lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_String_Slice_Pos_nextn(lean_object*, lean_object*, lean_object*);
lean_object* l_List_head_x21___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(lean_object*, lean_object*);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(lean_object*, lean_object*);
size_t lean_usize_sub(size_t, size_t);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "public "};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "import "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--no-ansi"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--verbose"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__4_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "build"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__7_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_lakeOutput_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Proofs/"};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "lean/lean/Proofs/"};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "/Proofs/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "lean/Proofs/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "error"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "Stack overflow"};
static const lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 36, .m_capacity = 36, .m_length = 35, .m_data = "Lean cannot check the translation: "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 28, .m_capacity = 28, .m_length = 27, .m_data = "it stopped without an error"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 31, .m_capacity = 31, .m_length = 30, .m_data = "Lean rejects the translation: "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 1, .m_data = "»"};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 1, .m_data = "«"};
static const lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 39, .m_capacity = 39, .m_length = 38, .m_data = "Some required targets logged failures:"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "- "};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2;
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_String_decEq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8(lean_object*, uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "+"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11(lean_object*, uint32_t, lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, uint32_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(lean_object*, lean_object*, lean_object*, lean_object*, uint32_t, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(lean_object*, lean_object*, uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(lean_object*, lean_object*, uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15(lean_object*, lean_object*, uint32_t, lean_object*, uint8_t, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13(lean_object*, uint32_t, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__7(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__16(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, uint32_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9(lean_object*, lean_object*, uint32_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5(lean_object*, lean_object*, lean_object*, lean_object*, uint32_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10(lean_object*, lean_object*, uint32_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_2_; lean_object* v___x_3_; 
v___x_2_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0));
v___x_3_ = lean_string_utf8_byte_size(v___x_2_);
return v___x_3_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg(lean_object* v_s_4_){
_start:
{
lean_object* v_str_5_; lean_object* v_startInclusive_6_; lean_object* v_endExclusive_7_; lean_object* v___x_8_; lean_object* v___x_9_; lean_object* v___x_10_; uint8_t v___x_11_; 
v_str_5_ = lean_ctor_get(v_s_4_, 0);
v_startInclusive_6_ = lean_ctor_get(v_s_4_, 1);
v_endExclusive_7_ = lean_ctor_get(v_s_4_, 2);
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0));
v___x_9_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__1);
v___x_10_ = lean_nat_sub(v_endExclusive_7_, v_startInclusive_6_);
v___x_11_ = lean_nat_dec_le(v___x_9_, v___x_10_);
lean_dec(v___x_10_);
if (v___x_11_ == 0)
{
return v_s_4_;
}
else
{
lean_object* v___x_12_; uint8_t v___x_13_; 
v___x_12_ = lean_unsigned_to_nat(0u);
v___x_13_ = lean_string_memcmp(v_str_5_, v___x_8_, v_startInclusive_6_, v___x_12_, v___x_9_);
if (v___x_13_ == 0)
{
return v_s_4_;
}
else
{
lean_object* v___x_14_; lean_object* v___x_16_; uint8_t v_isShared_17_; uint8_t v_isSharedCheck_22_; 
lean_inc(v_endExclusive_7_);
lean_inc(v_startInclusive_6_);
lean_inc_ref(v_str_5_);
v___x_14_ = l_String_Slice_pos_x21(v_s_4_, v___x_9_);
v_isSharedCheck_22_ = !lean_is_exclusive(v_s_4_);
if (v_isSharedCheck_22_ == 0)
{
lean_object* v_unused_23_; lean_object* v_unused_24_; lean_object* v_unused_25_; 
v_unused_23_ = lean_ctor_get(v_s_4_, 2);
lean_dec(v_unused_23_);
v_unused_24_ = lean_ctor_get(v_s_4_, 1);
lean_dec(v_unused_24_);
v_unused_25_ = lean_ctor_get(v_s_4_, 0);
lean_dec(v_unused_25_);
v___x_16_ = v_s_4_;
v_isShared_17_ = v_isSharedCheck_22_;
goto v_resetjp_15_;
}
else
{
lean_dec(v_s_4_);
v___x_16_ = lean_box(0);
v_isShared_17_ = v_isSharedCheck_22_;
goto v_resetjp_15_;
}
v_resetjp_15_:
{
lean_object* v___x_18_; lean_object* v___x_20_; 
v___x_18_ = lean_nat_add(v_startInclusive_6_, v___x_14_);
lean_dec(v___x_14_);
lean_dec(v_startInclusive_6_);
if (v_isShared_17_ == 0)
{
lean_ctor_set(v___x_16_, 1, v___x_18_);
v___x_20_ = v___x_16_;
goto v_reusejp_19_;
}
else
{
lean_object* v_reuseFailAlloc_21_; 
v_reuseFailAlloc_21_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_21_, 0, v_str_5_);
lean_ctor_set(v_reuseFailAlloc_21_, 1, v___x_18_);
lean_ctor_set(v_reuseFailAlloc_21_, 2, v_endExclusive_7_);
v___x_20_ = v_reuseFailAlloc_21_;
goto v_reusejp_19_;
}
v_reusejp_19_:
{
return v___x_20_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0(lean_object* v_s_26_, lean_object* v_pat_27_){
_start:
{
lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; 
v___x_28_ = lean_unsigned_to_nat(0u);
v___x_29_ = lean_string_utf8_byte_size(v_s_26_);
v___x_30_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_30_, 0, v_s_26_);
lean_ctor_set(v___x_30_, 1, v___x_28_);
lean_ctor_set(v___x_30_, 2, v___x_29_);
v___x_31_ = lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg(v___x_30_);
return v___x_31_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0___boxed(lean_object* v_s_32_, lean_object* v_pat_33_){
_start:
{
lean_object* v_res_34_; 
v_res_34_ = lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0(v_s_32_, v_pat_33_);
lean_dec_ref(v_pat_33_);
return v_res_34_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1(void){
_start:
{
lean_object* v___x_36_; lean_object* v___x_37_; 
v___x_36_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__0));
v___x_37_ = lean_string_utf8_byte_size(v___x_36_);
return v___x_37_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2(lean_object* v_as_38_, size_t v_i_39_, size_t v_stop_40_, lean_object* v_b_41_){
_start:
{
lean_object* v___y_43_; uint8_t v___x_47_; 
v___x_47_ = lean_usize_dec_eq(v_i_39_, v_stop_40_);
if (v___x_47_ == 0)
{
lean_object* v___x_48_; lean_object* v___x_49_; lean_object* v___x_50_; lean_object* v_line_51_; lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v___x_54_; uint8_t v___x_55_; 
v___x_48_ = lean_array_uget_borrowed(v_as_38_, v_i_39_);
v___x_49_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg___closed__0));
lean_inc(v___x_48_);
v___x_50_ = lp_leanfran_x2dcpp_String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0(v___x_48_, v___x_49_);
v_line_51_ = l_String_Slice_toString(v___x_50_);
lean_dec_ref(v___x_50_);
v___x_52_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__0));
v___x_53_ = lean_string_utf8_byte_size(v_line_51_);
v___x_54_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___closed__1);
v___x_55_ = lean_nat_dec_le(v___x_54_, v___x_53_);
if (v___x_55_ == 0)
{
lean_dec_ref(v_line_51_);
v___y_43_ = v_b_41_;
goto v___jp_42_;
}
else
{
lean_object* v___x_56_; uint8_t v___x_57_; 
v___x_56_ = lean_unsigned_to_nat(0u);
v___x_57_ = lean_string_memcmp(v_line_51_, v___x_52_, v___x_56_, v___x_56_, v___x_54_);
if (v___x_57_ == 0)
{
lean_dec_ref(v_line_51_);
v___y_43_ = v_b_41_;
goto v___jp_42_;
}
else
{
lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; 
v___x_58_ = lean_unsigned_to_nat(7u);
lean_inc_ref(v_line_51_);
v___x_59_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_59_, 0, v_line_51_);
lean_ctor_set(v___x_59_, 1, v___x_56_);
lean_ctor_set(v___x_59_, 2, v___x_53_);
v___x_60_ = l_String_Slice_Pos_nextn(v___x_59_, v___x_56_, v___x_58_);
lean_dec_ref_known(v___x_59_, 3);
v___x_61_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_61_, 0, v_line_51_);
lean_ctor_set(v___x_61_, 1, v___x_60_);
lean_ctor_set(v___x_61_, 2, v___x_53_);
v___x_62_ = l_String_Slice_trimAscii(v___x_61_);
v___x_63_ = l_String_Slice_toString(v___x_62_);
lean_dec_ref(v___x_62_);
v___x_64_ = lean_array_push(v_b_41_, v___x_63_);
v___y_43_ = v___x_64_;
goto v___jp_42_;
}
}
}
else
{
return v_b_41_;
}
v___jp_42_:
{
size_t v___x_44_; size_t v___x_45_; 
v___x_44_ = ((size_t)1ULL);
v___x_45_ = lean_usize_add(v_i_39_, v___x_44_);
v_i_39_ = v___x_45_;
v_b_41_ = v___y_43_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2___boxed(lean_object* v_as_65_, lean_object* v_i_66_, lean_object* v_stop_67_, lean_object* v_b_68_){
_start:
{
size_t v_i_boxed_69_; size_t v_stop_boxed_70_; lean_object* v_res_71_; 
v_i_boxed_69_ = lean_unbox_usize(v_i_66_);
lean_dec(v_i_66_);
v_stop_boxed_70_ = lean_unbox_usize(v_stop_67_);
lean_dec(v_stop_67_);
v_res_71_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2(v_as_65_, v_i_boxed_69_, v_stop_boxed_70_, v_b_68_);
lean_dec_ref(v_as_65_);
return v_res_71_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1(lean_object* v_as_74_, lean_object* v_start_75_, lean_object* v_stop_76_){
_start:
{
lean_object* v___x_77_; uint8_t v___x_78_; 
v___x_77_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___closed__0));
v___x_78_ = lean_nat_dec_lt(v_start_75_, v_stop_76_);
if (v___x_78_ == 0)
{
return v___x_77_;
}
else
{
lean_object* v___x_79_; uint8_t v___x_80_; 
v___x_79_ = lean_array_get_size(v_as_74_);
v___x_80_ = lean_nat_dec_le(v_stop_76_, v___x_79_);
if (v___x_80_ == 0)
{
uint8_t v___x_81_; 
v___x_81_ = lean_nat_dec_lt(v_start_75_, v___x_79_);
if (v___x_81_ == 0)
{
return v___x_77_;
}
else
{
size_t v___x_82_; size_t v___x_83_; lean_object* v___x_84_; 
v___x_82_ = lean_usize_of_nat(v_start_75_);
v___x_83_ = lean_usize_of_nat(v___x_79_);
v___x_84_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2(v_as_74_, v___x_82_, v___x_83_, v___x_77_);
return v___x_84_;
}
}
else
{
size_t v___x_85_; size_t v___x_86_; lean_object* v___x_87_; 
v___x_85_ = lean_usize_of_nat(v_start_75_);
v___x_86_ = lean_usize_of_nat(v_stop_76_);
v___x_87_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1_spec__2(v_as_74_, v___x_85_, v___x_86_, v___x_77_);
return v___x_87_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1___boxed(lean_object* v_as_88_, lean_object* v_start_89_, lean_object* v_stop_90_){
_start:
{
lean_object* v_res_91_; 
v_res_91_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1(v_as_88_, v_start_89_, v_stop_90_);
lean_dec(v_stop_90_);
lean_dec(v_start_89_);
lean_dec_ref(v_as_88_);
return v_res_91_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(lean_object* v_text_93_){
_start:
{
lean_object* v___x_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_98_; lean_object* v___x_99_; lean_object* v___x_100_; 
v___x_94_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_95_ = lean_unsigned_to_nat(0u);
v___x_96_ = lean_box(0);
v___x_97_ = l_String_splitOnAux(v_text_93_, v___x_94_, v___x_95_, v___x_95_, v___x_95_, v___x_96_);
v___x_98_ = lean_array_mk(v___x_97_);
v___x_99_ = lean_array_get_size(v___x_98_);
v___x_100_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Models_imports_spec__1(v___x_98_, v___x_95_, v___x_99_);
lean_dec_ref(v___x_98_);
return v___x_100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___boxed(lean_object* v_text_101_){
_start:
{
lean_object* v_res_102_; 
v_res_102_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(v_text_101_);
lean_dec_ref(v_text_101_);
return v_res_102_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0(lean_object* v_pat_103_, lean_object* v_s_104_){
_start:
{
lean_object* v___x_105_; 
v___x_105_ = lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___redArg(v_s_104_);
return v___x_105_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0___boxed(lean_object* v_pat_106_, lean_object* v_s_107_){
_start:
{
lean_object* v_res_108_; 
v_res_108_ = lp_leanfran_x2dcpp_String_Slice_dropPrefix___at___00String_dropPrefix___at___00Leanfran_Embed_Models_imports_spec__0_spec__0(v_pat_106_, v_s_107_);
lean_dec_ref(v_pat_106_);
return v_res_108_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(lean_object* v_ctx_128_, lean_object* v_args_129_){
_start:
{
lean_object* v___y_132_; lean_object* v___y_133_; uint8_t v___y_134_; lean_object* v___y_135_; lean_object* v___y_174_; lean_object* v___x_186_; lean_object* v___x_187_; uint8_t v___x_188_; 
v___x_186_ = lean_unsigned_to_nat(0u);
v___x_187_ = lean_array_get_size(v_args_129_);
v___x_188_ = lean_nat_dec_lt(v___x_186_, v___x_187_);
if (v___x_188_ == 0)
{
lean_object* v___x_189_; 
v___x_189_ = lean_box(0);
v___y_174_ = v___x_189_;
goto v___jp_173_;
}
else
{
lean_object* v___x_190_; lean_object* v___x_191_; 
v___x_190_ = lean_array_fget_borrowed(v_args_129_, v___x_186_);
lean_inc(v___x_190_);
v___x_191_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_191_, 0, v___x_190_);
v___y_174_ = v___x_191_;
goto v___jp_173_;
}
v___jp_131_:
{
lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; uint8_t v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; 
v___x_136_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__0));
lean_inc_ref(v___y_135_);
v___x_137_ = l_Array_append___redArg(v___y_135_, v_args_129_);
v___x_138_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_138_, 0, v___y_132_);
v___x_139_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__1));
v___x_140_ = 0;
v___x_141_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_141_, 0, v___x_136_);
lean_ctor_set(v___x_141_, 1, v___y_133_);
lean_ctor_set(v___x_141_, 2, v___x_137_);
lean_ctor_set(v___x_141_, 3, v___x_138_);
lean_ctor_set(v___x_141_, 4, v___x_139_);
lean_ctor_set_uint8(v___x_141_, sizeof(void*)*5, v___y_134_);
lean_ctor_set_uint8(v___x_141_, sizeof(void*)*5 + 1, v___x_140_);
v___x_142_ = lean_box(0);
v___x_143_ = l_IO_Process_output(v___x_141_, v___x_142_);
if (lean_obj_tag(v___x_143_) == 0)
{
lean_object* v_a_144_; lean_object* v___x_146_; uint8_t v_isShared_147_; uint8_t v_isSharedCheck_157_; 
v_a_144_ = lean_ctor_get(v___x_143_, 0);
v_isSharedCheck_157_ = !lean_is_exclusive(v___x_143_);
if (v_isSharedCheck_157_ == 0)
{
v___x_146_ = v___x_143_;
v_isShared_147_ = v_isSharedCheck_157_;
goto v_resetjp_145_;
}
else
{
lean_inc(v_a_144_);
lean_dec(v___x_143_);
v___x_146_ = lean_box(0);
v_isShared_147_ = v_isSharedCheck_157_;
goto v_resetjp_145_;
}
v_resetjp_145_:
{
uint32_t v_exitCode_148_; lean_object* v_stdout_149_; lean_object* v_stderr_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_155_; 
v_exitCode_148_ = lean_ctor_get_uint32(v_a_144_, sizeof(void*)*2);
v_stdout_149_ = lean_ctor_get(v_a_144_, 0);
lean_inc_ref(v_stdout_149_);
v_stderr_150_ = lean_ctor_get(v_a_144_, 1);
lean_inc_ref(v_stderr_150_);
lean_dec(v_a_144_);
v___x_151_ = lean_string_append(v_stdout_149_, v_stderr_150_);
lean_dec_ref(v_stderr_150_);
v___x_152_ = lean_box_uint32(v_exitCode_148_);
v___x_153_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_153_, 0, v___x_152_);
lean_ctor_set(v___x_153_, 1, v___x_151_);
if (v_isShared_147_ == 0)
{
lean_ctor_set(v___x_146_, 0, v___x_153_);
v___x_155_ = v___x_146_;
goto v_reusejp_154_;
}
else
{
lean_object* v_reuseFailAlloc_156_; 
v_reuseFailAlloc_156_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_156_, 0, v___x_153_);
v___x_155_ = v_reuseFailAlloc_156_;
goto v_reusejp_154_;
}
v_reusejp_154_:
{
return v___x_155_;
}
}
}
else
{
lean_object* v_a_158_; lean_object* v___x_160_; uint8_t v_isShared_161_; uint8_t v_isSharedCheck_165_; 
v_a_158_ = lean_ctor_get(v___x_143_, 0);
v_isSharedCheck_165_ = !lean_is_exclusive(v___x_143_);
if (v_isSharedCheck_165_ == 0)
{
v___x_160_ = v___x_143_;
v_isShared_161_ = v_isSharedCheck_165_;
goto v_resetjp_159_;
}
else
{
lean_inc(v_a_158_);
lean_dec(v___x_143_);
v___x_160_ = lean_box(0);
v_isShared_161_ = v_isSharedCheck_165_;
goto v_resetjp_159_;
}
v_resetjp_159_:
{
lean_object* v___x_163_; 
if (v_isShared_161_ == 0)
{
v___x_163_ = v___x_160_;
goto v_reusejp_162_;
}
else
{
lean_object* v_reuseFailAlloc_164_; 
v_reuseFailAlloc_164_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_164_, 0, v_a_158_);
v___x_163_ = v_reuseFailAlloc_164_;
goto v_reusejp_162_;
}
v_reusejp_162_:
{
return v___x_163_;
}
}
}
}
v___jp_166_:
{
lean_object* v_workspace_167_; lean_object* v_lake_168_; uint8_t v_verbose_169_; uint8_t v___x_170_; 
v_workspace_167_ = lean_ctor_get(v_ctx_128_, 4);
lean_inc_ref(v_workspace_167_);
v_lake_168_ = lean_ctor_get(v_ctx_128_, 6);
lean_inc_ref(v_lake_168_);
v_verbose_169_ = lean_ctor_get_uint8(v_ctx_128_, sizeof(void*)*11);
lean_dec_ref(v_ctx_128_);
v___x_170_ = 1;
if (v_verbose_169_ == 0)
{
lean_object* v___x_171_; 
v___x_171_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__3));
v___y_132_ = v_workspace_167_;
v___y_133_ = v_lake_168_;
v___y_134_ = v___x_170_;
v___y_135_ = v___x_171_;
goto v___jp_131_;
}
else
{
lean_object* v___x_172_; 
v___x_172_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__5));
v___y_132_ = v_workspace_167_;
v___y_133_ = v_lake_168_;
v___y_134_ = v___x_170_;
v___y_135_ = v___x_172_;
goto v___jp_131_;
}
}
v___jp_173_:
{
lean_object* v___x_175_; uint8_t v___x_176_; 
v___x_175_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__7));
v___x_176_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v___y_174_, v___x_175_);
lean_dec(v___y_174_);
if (v___x_176_ == 0)
{
goto v___jp_166_;
}
else
{
lean_object* v___x_177_; 
lean_inc_ref(v_ctx_128_);
v___x_177_ = lp_leanfran_x2dcpp_Leanfran_Embed_Support_seed(v_ctx_128_);
if (lean_obj_tag(v___x_177_) == 0)
{
lean_dec_ref_known(v___x_177_, 1);
goto v___jp_166_;
}
else
{
lean_object* v_a_178_; lean_object* v___x_180_; uint8_t v_isShared_181_; uint8_t v_isSharedCheck_185_; 
lean_dec_ref(v_ctx_128_);
v_a_178_ = lean_ctor_get(v___x_177_, 0);
v_isSharedCheck_185_ = !lean_is_exclusive(v___x_177_);
if (v_isSharedCheck_185_ == 0)
{
v___x_180_ = v___x_177_;
v_isShared_181_ = v_isSharedCheck_185_;
goto v_resetjp_179_;
}
else
{
lean_inc(v_a_178_);
lean_dec(v___x_177_);
v___x_180_ = lean_box(0);
v_isShared_181_ = v_isSharedCheck_185_;
goto v_resetjp_179_;
}
v_resetjp_179_:
{
lean_object* v___x_183_; 
if (v_isShared_181_ == 0)
{
v___x_183_ = v___x_180_;
goto v_reusejp_182_;
}
else
{
lean_object* v_reuseFailAlloc_184_; 
v_reuseFailAlloc_184_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_184_, 0, v_a_178_);
v___x_183_ = v_reuseFailAlloc_184_;
goto v_reusejp_182_;
}
v_reusejp_182_:
{
return v___x_183_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___boxed(lean_object* v_ctx_192_, lean_object* v_args_193_, lean_object* v_a_194_){
_start:
{
lean_object* v_res_195_; 
v_res_195_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_192_, v_args_193_);
lean_dec_ref(v_args_193_);
return v_res_195_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_lakeOutput_spec__0(lean_object* v_a_196_, lean_object* v_a_197_){
_start:
{
if (lean_obj_tag(v_a_196_) == 0)
{
lean_object* v___x_198_; 
v___x_198_ = l_List_reverse___redArg(v_a_197_);
return v___x_198_;
}
else
{
lean_object* v_head_199_; lean_object* v_tail_200_; lean_object* v___x_202_; uint8_t v_isShared_203_; uint8_t v_isSharedCheck_213_; 
v_head_199_ = lean_ctor_get(v_a_196_, 0);
v_tail_200_ = lean_ctor_get(v_a_196_, 1);
v_isSharedCheck_213_ = !lean_is_exclusive(v_a_196_);
if (v_isSharedCheck_213_ == 0)
{
v___x_202_ = v_a_196_;
v_isShared_203_ = v_isSharedCheck_213_;
goto v_resetjp_201_;
}
else
{
lean_inc(v_tail_200_);
lean_inc(v_head_199_);
lean_dec(v_a_196_);
v___x_202_ = lean_box(0);
v_isShared_203_ = v_isSharedCheck_213_;
goto v_resetjp_201_;
}
v_resetjp_201_:
{
lean_object* v___y_205_; lean_object* v___x_210_; 
lean_inc(v_head_199_);
v___x_210_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(v_head_199_);
if (lean_obj_tag(v___x_210_) == 0)
{
v___y_205_ = v_head_199_;
goto v___jp_204_;
}
else
{
lean_object* v_val_211_; lean_object* v___x_212_; 
lean_dec(v_head_199_);
v_val_211_ = lean_ctor_get(v___x_210_, 0);
lean_inc(v_val_211_);
lean_dec_ref_known(v___x_210_, 1);
v___x_212_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_Message_render(v_val_211_);
v___y_205_ = v___x_212_;
goto v___jp_204_;
}
v___jp_204_:
{
lean_object* v___x_207_; 
if (v_isShared_203_ == 0)
{
lean_ctor_set(v___x_202_, 1, v_a_197_);
lean_ctor_set(v___x_202_, 0, v___y_205_);
v___x_207_ = v___x_202_;
goto v_reusejp_206_;
}
else
{
lean_object* v_reuseFailAlloc_209_; 
v_reuseFailAlloc_209_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_209_, 0, v___y_205_);
lean_ctor_set(v_reuseFailAlloc_209_, 1, v_a_197_);
v___x_207_ = v_reuseFailAlloc_209_;
goto v_reusejp_206_;
}
v_reusejp_206_:
{
v_a_196_ = v_tail_200_;
v_a_197_ = v___x_207_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(lean_object* v_output_214_){
_start:
{
lean_object* v___x_215_; lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; 
v___x_215_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_216_ = lean_unsigned_to_nat(0u);
v___x_217_ = lean_box(0);
v___x_218_ = l_String_splitOnAux(v_output_214_, v___x_215_, v___x_216_, v___x_216_, v___x_216_, v___x_217_);
v___x_219_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_lakeOutput_spec__0(v___x_218_, v___x_217_);
v___x_220_ = l_String_intercalate(v___x_215_, v___x_219_);
return v___x_220_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput___boxed(lean_object* v_output_221_){
_start:
{
lean_object* v_res_222_; 
v_res_222_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(v_output_221_);
lean_dec_ref(v_output_221_);
return v_res_222_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(lean_object* v_s_223_, lean_object* v_replacement_224_, lean_object* v_a_225_, lean_object* v_b_226_){
_start:
{
lean_object* v_it_228_; lean_object* v_startPos_229_; lean_object* v_endPos_230_; lean_object* v_it_239_; 
switch(lean_obj_tag(v_a_225_))
{
case 0:
{
lean_object* v_pos_245_; lean_object* v___x_247_; uint8_t v_isShared_248_; uint8_t v_isSharedCheck_257_; 
v_pos_245_ = lean_ctor_get(v_a_225_, 0);
v_isSharedCheck_257_ = !lean_is_exclusive(v_a_225_);
if (v_isSharedCheck_257_ == 0)
{
v___x_247_ = v_a_225_;
v_isShared_248_ = v_isSharedCheck_257_;
goto v_resetjp_246_;
}
else
{
lean_inc(v_pos_245_);
lean_dec(v_a_225_);
v___x_247_ = lean_box(0);
v_isShared_248_ = v_isSharedCheck_257_;
goto v_resetjp_246_;
}
v_resetjp_246_:
{
lean_object* v_startInclusive_249_; lean_object* v_endExclusive_250_; lean_object* v___x_251_; uint8_t v_decide_252_; 
v_startInclusive_249_ = lean_ctor_get(v_s_223_, 1);
v_endExclusive_250_ = lean_ctor_get(v_s_223_, 2);
v___x_251_ = lean_nat_sub(v_endExclusive_250_, v_startInclusive_249_);
v_decide_252_ = lean_nat_dec_eq(v_pos_245_, v___x_251_);
lean_dec(v___x_251_);
if (v_decide_252_ == 0)
{
lean_object* v___x_254_; 
if (v_isShared_248_ == 0)
{
lean_ctor_set_tag(v___x_247_, 1);
v___x_254_ = v___x_247_;
goto v_reusejp_253_;
}
else
{
lean_object* v_reuseFailAlloc_255_; 
v_reuseFailAlloc_255_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_255_, 0, v_pos_245_);
v___x_254_ = v_reuseFailAlloc_255_;
goto v_reusejp_253_;
}
v_reusejp_253_:
{
v_it_239_ = v___x_254_;
goto v___jp_238_;
}
}
else
{
lean_object* v___x_256_; 
lean_del_object(v___x_247_);
lean_dec(v_pos_245_);
v___x_256_ = lean_box(3);
v_it_239_ = v___x_256_;
goto v___jp_238_;
}
}
}
case 1:
{
lean_object* v_pos_258_; lean_object* v___x_260_; uint8_t v_isShared_261_; uint8_t v_isSharedCheck_270_; 
v_pos_258_ = lean_ctor_get(v_a_225_, 0);
v_isSharedCheck_270_ = !lean_is_exclusive(v_a_225_);
if (v_isSharedCheck_270_ == 0)
{
v___x_260_ = v_a_225_;
v_isShared_261_ = v_isSharedCheck_270_;
goto v_resetjp_259_;
}
else
{
lean_inc(v_pos_258_);
lean_dec(v_a_225_);
v___x_260_ = lean_box(0);
v_isShared_261_ = v_isSharedCheck_270_;
goto v_resetjp_259_;
}
v_resetjp_259_:
{
lean_object* v_str_262_; lean_object* v_startInclusive_263_; lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_268_; 
v_str_262_ = lean_ctor_get(v_s_223_, 0);
v_startInclusive_263_ = lean_ctor_get(v_s_223_, 1);
v___x_264_ = lean_nat_add(v_startInclusive_263_, v_pos_258_);
v___x_265_ = lean_string_utf8_next_fast(v_str_262_, v___x_264_);
lean_dec(v___x_264_);
v___x_266_ = lean_nat_sub(v___x_265_, v_startInclusive_263_);
lean_inc(v___x_266_);
if (v_isShared_261_ == 0)
{
lean_ctor_set_tag(v___x_260_, 0);
lean_ctor_set(v___x_260_, 0, v___x_266_);
v___x_268_ = v___x_260_;
goto v_reusejp_267_;
}
else
{
lean_object* v_reuseFailAlloc_269_; 
v_reuseFailAlloc_269_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_269_, 0, v___x_266_);
v___x_268_ = v_reuseFailAlloc_269_;
goto v_reusejp_267_;
}
v_reusejp_267_:
{
v_it_228_ = v___x_268_;
v_startPos_229_ = v_pos_258_;
v_endPos_230_ = v___x_266_;
goto v___jp_227_;
}
}
}
case 2:
{
lean_object* v_needle_271_; lean_object* v_table_272_; lean_object* v_stackPos_273_; lean_object* v_needlePos_274_; lean_object* v___x_276_; uint8_t v_isShared_277_; uint8_t v_isSharedCheck_335_; 
v_needle_271_ = lean_ctor_get(v_a_225_, 0);
v_table_272_ = lean_ctor_get(v_a_225_, 1);
v_stackPos_273_ = lean_ctor_get(v_a_225_, 2);
v_needlePos_274_ = lean_ctor_get(v_a_225_, 3);
v_isSharedCheck_335_ = !lean_is_exclusive(v_a_225_);
if (v_isSharedCheck_335_ == 0)
{
v___x_276_ = v_a_225_;
v_isShared_277_ = v_isSharedCheck_335_;
goto v_resetjp_275_;
}
else
{
lean_inc(v_needlePos_274_);
lean_inc(v_stackPos_273_);
lean_inc(v_table_272_);
lean_inc(v_needle_271_);
lean_dec(v_a_225_);
v___x_276_ = lean_box(0);
v_isShared_277_ = v_isSharedCheck_335_;
goto v_resetjp_275_;
}
v_resetjp_275_:
{
lean_object* v_str_278_; lean_object* v_startInclusive_279_; lean_object* v_endExclusive_280_; lean_object* v_str_281_; lean_object* v_startInclusive_282_; lean_object* v_endExclusive_283_; lean_object* v_basePos_284_; lean_object* v___x_285_; lean_object* v___x_286_; lean_object* v___x_287_; uint8_t v___x_288_; 
v_str_278_ = lean_ctor_get(v_needle_271_, 0);
v_startInclusive_279_ = lean_ctor_get(v_needle_271_, 1);
v_endExclusive_280_ = lean_ctor_get(v_needle_271_, 2);
v_str_281_ = lean_ctor_get(v_s_223_, 0);
v_startInclusive_282_ = lean_ctor_get(v_s_223_, 1);
v_endExclusive_283_ = lean_ctor_get(v_s_223_, 2);
v_basePos_284_ = lean_nat_sub(v_stackPos_273_, v_needlePos_274_);
v___x_285_ = lean_nat_sub(v_endExclusive_280_, v_startInclusive_279_);
v___x_286_ = lean_nat_add(v_basePos_284_, v___x_285_);
v___x_287_ = lean_nat_sub(v_endExclusive_283_, v_startInclusive_282_);
v___x_288_ = lean_nat_dec_le(v___x_286_, v___x_287_);
lean_dec(v___x_286_);
if (v___x_288_ == 0)
{
lean_object* v___x_289_; lean_object* v___x_290_; uint8_t v___x_291_; 
lean_dec(v___x_285_);
lean_del_object(v___x_276_);
lean_dec(v_needlePos_274_);
lean_dec(v_stackPos_273_);
lean_dec_ref(v_table_272_);
lean_dec_ref(v_needle_271_);
v___x_289_ = lean_unsigned_to_nat(1u);
v___x_290_ = lean_nat_add(v_basePos_284_, v___x_289_);
v___x_291_ = lean_nat_dec_le(v___x_290_, v___x_287_);
lean_dec(v___x_290_);
if (v___x_291_ == 0)
{
lean_dec(v___x_287_);
lean_dec(v_basePos_284_);
lean_dec_ref(v_s_223_);
return v_b_226_;
}
else
{
lean_object* v___x_292_; lean_object* v___x_293_; 
v___x_292_ = l_String_Slice_pos_x21(v_s_223_, v_basePos_284_);
lean_dec(v_basePos_284_);
v___x_293_ = lean_box(3);
v_it_228_ = v___x_293_;
v_startPos_229_ = v___x_292_;
v_endPos_230_ = v___x_287_;
goto v___jp_227_;
}
}
else
{
lean_object* v___x_294_; uint8_t v_stackByte_295_; lean_object* v___x_296_; uint8_t v_patByte_297_; uint8_t v___x_298_; 
lean_dec(v___x_287_);
v___x_294_ = lean_nat_add(v_startInclusive_282_, v_stackPos_273_);
v_stackByte_295_ = lean_string_get_byte_fast(v_str_281_, v___x_294_);
v___x_296_ = lean_nat_add(v_startInclusive_279_, v_needlePos_274_);
v_patByte_297_ = lean_string_get_byte_fast(v_str_278_, v___x_296_);
v___x_298_ = lean_uint8_dec_eq(v_stackByte_295_, v_patByte_297_);
if (v___x_298_ == 0)
{
lean_object* v___x_299_; uint8_t v_decide_300_; 
lean_dec(v___x_285_);
v___x_299_ = lean_unsigned_to_nat(0u);
v_decide_300_ = lean_nat_dec_eq(v_needlePos_274_, v___x_299_);
if (v_decide_300_ == 0)
{
lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v_newNeedlePos_303_; uint8_t v___x_304_; 
v___x_301_ = lean_unsigned_to_nat(1u);
v___x_302_ = lean_nat_sub(v_needlePos_274_, v___x_301_);
lean_dec(v_needlePos_274_);
v_newNeedlePos_303_ = lean_array_fget_borrowed(v_table_272_, v___x_302_);
lean_dec(v___x_302_);
v___x_304_ = lean_nat_dec_eq(v_newNeedlePos_303_, v___x_299_);
if (v___x_304_ == 0)
{
lean_object* v_oldBasePos_305_; lean_object* v___x_306_; lean_object* v_newBasePos_307_; lean_object* v___x_309_; 
lean_inc(v_newNeedlePos_303_);
v_oldBasePos_305_ = l_String_Slice_pos_x21(v_s_223_, v_basePos_284_);
lean_dec(v_basePos_284_);
v___x_306_ = lean_nat_sub(v_stackPos_273_, v_newNeedlePos_303_);
v_newBasePos_307_ = l_String_Slice_pos_x21(v_s_223_, v___x_306_);
lean_dec(v___x_306_);
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 3, v_newNeedlePos_303_);
v___x_309_ = v___x_276_;
goto v_reusejp_308_;
}
else
{
lean_object* v_reuseFailAlloc_310_; 
v_reuseFailAlloc_310_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v_reuseFailAlloc_310_, 0, v_needle_271_);
lean_ctor_set(v_reuseFailAlloc_310_, 1, v_table_272_);
lean_ctor_set(v_reuseFailAlloc_310_, 2, v_stackPos_273_);
lean_ctor_set(v_reuseFailAlloc_310_, 3, v_newNeedlePos_303_);
v___x_309_ = v_reuseFailAlloc_310_;
goto v_reusejp_308_;
}
v_reusejp_308_:
{
v_it_228_ = v___x_309_;
v_startPos_229_ = v_oldBasePos_305_;
v_endPos_230_ = v_newBasePos_307_;
goto v___jp_227_;
}
}
else
{
lean_object* v_basePos_311_; lean_object* v_nextStackPos_312_; lean_object* v___x_314_; 
v_basePos_311_ = l_String_Slice_pos_x21(v_s_223_, v_basePos_284_);
lean_dec(v_basePos_284_);
v_nextStackPos_312_ = l_String_Slice_posGE___redArg(v_s_223_, v_stackPos_273_);
lean_inc(v_nextStackPos_312_);
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 3, v___x_299_);
lean_ctor_set(v___x_276_, 2, v_nextStackPos_312_);
v___x_314_ = v___x_276_;
goto v_reusejp_313_;
}
else
{
lean_object* v_reuseFailAlloc_315_; 
v_reuseFailAlloc_315_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v_reuseFailAlloc_315_, 0, v_needle_271_);
lean_ctor_set(v_reuseFailAlloc_315_, 1, v_table_272_);
lean_ctor_set(v_reuseFailAlloc_315_, 2, v_nextStackPos_312_);
lean_ctor_set(v_reuseFailAlloc_315_, 3, v___x_299_);
v___x_314_ = v_reuseFailAlloc_315_;
goto v_reusejp_313_;
}
v_reusejp_313_:
{
v_it_228_ = v___x_314_;
v_startPos_229_ = v_basePos_311_;
v_endPos_230_ = v_nextStackPos_312_;
goto v___jp_227_;
}
}
}
else
{
lean_object* v_basePos_316_; lean_object* v___x_317_; lean_object* v___x_318_; lean_object* v_nextStackPos_319_; lean_object* v___x_321_; 
lean_dec(v_basePos_284_);
lean_dec(v_needlePos_274_);
v_basePos_316_ = l_String_Slice_pos_x21(v_s_223_, v_stackPos_273_);
v___x_317_ = lean_unsigned_to_nat(1u);
v___x_318_ = lean_nat_add(v_stackPos_273_, v___x_317_);
lean_dec(v_stackPos_273_);
v_nextStackPos_319_ = l_String_Slice_posGE___redArg(v_s_223_, v___x_318_);
lean_inc(v_nextStackPos_319_);
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 3, v___x_299_);
lean_ctor_set(v___x_276_, 2, v_nextStackPos_319_);
v___x_321_ = v___x_276_;
goto v_reusejp_320_;
}
else
{
lean_object* v_reuseFailAlloc_322_; 
v_reuseFailAlloc_322_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v_reuseFailAlloc_322_, 0, v_needle_271_);
lean_ctor_set(v_reuseFailAlloc_322_, 1, v_table_272_);
lean_ctor_set(v_reuseFailAlloc_322_, 2, v_nextStackPos_319_);
lean_ctor_set(v_reuseFailAlloc_322_, 3, v___x_299_);
v___x_321_ = v_reuseFailAlloc_322_;
goto v_reusejp_320_;
}
v_reusejp_320_:
{
v_it_228_ = v___x_321_;
v_startPos_229_ = v_basePos_316_;
v_endPos_230_ = v_nextStackPos_319_;
goto v___jp_227_;
}
}
}
else
{
lean_object* v___x_323_; lean_object* v_nextStackPos_324_; lean_object* v_nextNeedlePos_325_; uint8_t v_decide_326_; 
lean_dec(v_basePos_284_);
v___x_323_ = lean_unsigned_to_nat(1u);
v_nextStackPos_324_ = lean_nat_add(v_stackPos_273_, v___x_323_);
lean_dec(v_stackPos_273_);
v_nextNeedlePos_325_ = lean_nat_add(v_needlePos_274_, v___x_323_);
lean_dec(v_needlePos_274_);
v_decide_326_ = lean_nat_dec_eq(v_nextNeedlePos_325_, v___x_285_);
lean_dec(v___x_285_);
if (v_decide_326_ == 0)
{
lean_object* v___x_328_; 
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 3, v_nextNeedlePos_325_);
lean_ctor_set(v___x_276_, 2, v_nextStackPos_324_);
v___x_328_ = v___x_276_;
goto v_reusejp_327_;
}
else
{
lean_object* v_reuseFailAlloc_330_; 
v_reuseFailAlloc_330_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v_reuseFailAlloc_330_, 0, v_needle_271_);
lean_ctor_set(v_reuseFailAlloc_330_, 1, v_table_272_);
lean_ctor_set(v_reuseFailAlloc_330_, 2, v_nextStackPos_324_);
lean_ctor_set(v_reuseFailAlloc_330_, 3, v_nextNeedlePos_325_);
v___x_328_ = v_reuseFailAlloc_330_;
goto v_reusejp_327_;
}
v_reusejp_327_:
{
v_a_225_ = v___x_328_;
goto _start;
}
}
else
{
lean_object* v___x_331_; lean_object* v___x_333_; 
lean_dec(v_nextNeedlePos_325_);
v___x_331_ = lean_unsigned_to_nat(0u);
if (v_isShared_277_ == 0)
{
lean_ctor_set(v___x_276_, 3, v___x_331_);
lean_ctor_set(v___x_276_, 2, v_nextStackPos_324_);
v___x_333_ = v___x_276_;
goto v_reusejp_332_;
}
else
{
lean_object* v_reuseFailAlloc_334_; 
v_reuseFailAlloc_334_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v_reuseFailAlloc_334_, 0, v_needle_271_);
lean_ctor_set(v_reuseFailAlloc_334_, 1, v_table_272_);
lean_ctor_set(v_reuseFailAlloc_334_, 2, v_nextStackPos_324_);
lean_ctor_set(v_reuseFailAlloc_334_, 3, v___x_331_);
v___x_333_ = v_reuseFailAlloc_334_;
goto v_reusejp_332_;
}
v_reusejp_332_:
{
v_it_239_ = v___x_333_;
goto v___jp_238_;
}
}
}
}
}
}
default: 
{
lean_dec_ref(v_s_223_);
return v_b_226_;
}
}
v___jp_227_:
{
lean_object* v___x_231_; lean_object* v_str_232_; lean_object* v_startInclusive_233_; lean_object* v_endExclusive_234_; lean_object* v___x_235_; lean_object* v___x_236_; 
lean_inc_ref(v_s_223_);
v___x_231_ = l_String_Slice_slice_x21(v_s_223_, v_startPos_229_, v_endPos_230_);
lean_dec(v_endPos_230_);
lean_dec(v_startPos_229_);
v_str_232_ = lean_ctor_get(v___x_231_, 0);
lean_inc_ref(v_str_232_);
v_startInclusive_233_ = lean_ctor_get(v___x_231_, 1);
lean_inc(v_startInclusive_233_);
v_endExclusive_234_ = lean_ctor_get(v___x_231_, 2);
lean_inc(v_endExclusive_234_);
lean_dec_ref(v___x_231_);
v___x_235_ = lean_string_utf8_extract_fast(v_str_232_, v_startInclusive_233_, v_endExclusive_234_);
lean_dec(v_endExclusive_234_);
lean_dec(v_startInclusive_233_);
lean_dec_ref(v_str_232_);
v___x_236_ = lean_string_append(v_b_226_, v___x_235_);
lean_dec_ref(v___x_235_);
v_a_225_ = v_it_228_;
v_b_226_ = v___x_236_;
goto _start;
}
v___jp_238_:
{
lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; 
v___x_240_ = lean_unsigned_to_nat(0u);
v___x_241_ = lean_string_utf8_byte_size(v_replacement_224_);
v___x_242_ = lean_string_utf8_extract_fast(v_replacement_224_, v___x_240_, v___x_241_);
v___x_243_ = lean_string_append(v_b_226_, v___x_242_);
lean_dec_ref(v___x_242_);
v_a_225_ = v_it_239_;
v_b_226_ = v___x_243_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg___boxed(lean_object* v_s_336_, lean_object* v_replacement_337_, lean_object* v_a_338_, lean_object* v_b_339_){
_start:
{
lean_object* v_res_340_; 
v_res_340_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_336_, v_replacement_337_, v_a_338_, v_b_339_);
lean_dec_ref(v_replacement_337_);
return v_res_340_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(lean_object* v___x_344_, lean_object* v_s_345_, lean_object* v_replacement_346_){
_start:
{
lean_object* v___x_347_; lean_object* v___x_348_; lean_object* v___x_349_; uint8_t v___x_350_; 
v___x_347_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_348_ = lean_unsigned_to_nat(0u);
v___x_349_ = lean_string_utf8_byte_size(v___x_344_);
v___x_350_ = lean_nat_dec_eq(v___x_349_, v___x_348_);
if (v___x_350_ == 0)
{
lean_object* v___x_351_; lean_object* v___x_352_; lean_object* v___x_353_; lean_object* v___x_354_; 
v___x_351_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_351_, 0, v___x_344_);
lean_ctor_set(v___x_351_, 1, v___x_348_);
lean_ctor_set(v___x_351_, 2, v___x_349_);
v___x_352_ = l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(v___x_351_);
v___x_353_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v___x_353_, 0, v___x_351_);
lean_ctor_set(v___x_353_, 1, v___x_352_);
lean_ctor_set(v___x_353_, 2, v___x_348_);
lean_ctor_set(v___x_353_, 3, v___x_348_);
v___x_354_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_345_, v_replacement_346_, v___x_353_, v___x_347_);
return v___x_354_;
}
else
{
lean_object* v___x_355_; lean_object* v___x_356_; 
lean_dec_ref(v___x_344_);
v___x_355_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1));
v___x_356_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_345_, v_replacement_346_, v___x_355_, v___x_347_);
return v___x_356_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___boxed(lean_object* v___x_357_, lean_object* v_s_358_, lean_object* v_replacement_359_){
_start:
{
lean_object* v_res_360_; 
v_res_360_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(v___x_357_, v_s_358_, v_replacement_359_);
lean_dec_ref(v_replacement_359_);
return v_res_360_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_362_; lean_object* v___x_363_; 
v___x_362_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__0));
v___x_363_ = lean_string_utf8_byte_size(v___x_362_);
return v___x_363_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_364_; lean_object* v___x_365_; uint8_t v___x_366_; 
v___x_364_ = lean_unsigned_to_nat(0u);
v___x_365_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1);
v___x_366_ = lean_nat_dec_eq(v___x_365_, v___x_364_);
return v___x_366_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3(void){
_start:
{
lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; 
v___x_367_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__1);
v___x_368_ = lean_unsigned_to_nat(0u);
v___x_369_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__0));
v___x_370_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_370_, 0, v___x_369_);
lean_ctor_set(v___x_370_, 1, v___x_368_);
lean_ctor_set(v___x_370_, 2, v___x_367_);
return v___x_370_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4(void){
_start:
{
lean_object* v___x_371_; lean_object* v___x_372_; 
v___x_371_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3);
v___x_372_ = l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(v___x_371_);
return v___x_372_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_373_; lean_object* v___x_374_; lean_object* v___x_375_; lean_object* v___x_376_; 
v___x_373_ = lean_unsigned_to_nat(0u);
v___x_374_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__4);
v___x_375_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__3);
v___x_376_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v___x_376_, 0, v___x_375_);
lean_ctor_set(v___x_376_, 1, v___x_374_);
lean_ctor_set(v___x_376_, 2, v___x_373_);
lean_ctor_set(v___x_376_, 3, v___x_373_);
return v___x_376_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg(lean_object* v_s_377_, lean_object* v_replacement_378_){
_start:
{
lean_object* v___x_379_; uint8_t v___x_380_; 
v___x_379_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_380_ = lean_uint8_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__2);
if (v___x_380_ == 0)
{
lean_object* v___x_381_; lean_object* v___x_382_; 
v___x_381_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___closed__5);
v___x_382_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_377_, v_replacement_378_, v___x_381_, v___x_379_);
return v___x_382_;
}
else
{
lean_object* v___x_383_; lean_object* v___x_384_; 
v___x_383_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1));
v___x_384_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_377_, v_replacement_378_, v___x_383_, v___x_379_);
return v___x_384_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg___boxed(lean_object* v_s_385_, lean_object* v_replacement_386_){
_start:
{
lean_object* v_res_387_; 
v_res_387_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg(v_s_385_, v_replacement_386_);
lean_dec_ref(v_replacement_386_);
return v_res_387_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1(void){
_start:
{
lean_object* v___x_389_; lean_object* v___x_390_; 
v___x_389_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__0));
v___x_390_ = lean_string_utf8_byte_size(v___x_389_);
return v___x_390_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2(void){
_start:
{
lean_object* v___x_391_; lean_object* v___x_392_; uint8_t v___x_393_; 
v___x_391_ = lean_unsigned_to_nat(0u);
v___x_392_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1);
v___x_393_ = lean_nat_dec_eq(v___x_392_, v___x_391_);
return v___x_393_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3(void){
_start:
{
lean_object* v___x_394_; lean_object* v___x_395_; lean_object* v___x_396_; lean_object* v___x_397_; 
v___x_394_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__1);
v___x_395_ = lean_unsigned_to_nat(0u);
v___x_396_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__0));
v___x_397_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_397_, 0, v___x_396_);
lean_ctor_set(v___x_397_, 1, v___x_395_);
lean_ctor_set(v___x_397_, 2, v___x_394_);
return v___x_397_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4(void){
_start:
{
lean_object* v___x_398_; lean_object* v___x_399_; 
v___x_398_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3);
v___x_399_ = l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(v___x_398_);
return v___x_399_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5(void){
_start:
{
lean_object* v___x_400_; lean_object* v___x_401_; lean_object* v___x_402_; lean_object* v___x_403_; 
v___x_400_ = lean_unsigned_to_nat(0u);
v___x_401_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__4);
v___x_402_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__3);
v___x_403_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v___x_403_, 0, v___x_402_);
lean_ctor_set(v___x_403_, 1, v___x_401_);
lean_ctor_set(v___x_403_, 2, v___x_400_);
lean_ctor_set(v___x_403_, 3, v___x_400_);
return v___x_403_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg(lean_object* v_s_404_, lean_object* v_replacement_405_){
_start:
{
lean_object* v___x_406_; uint8_t v___x_407_; 
v___x_406_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_407_ = lean_uint8_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__2);
if (v___x_407_ == 0)
{
lean_object* v___x_408_; lean_object* v___x_409_; 
v___x_408_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5, &lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___closed__5);
v___x_409_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_404_, v_replacement_405_, v___x_408_, v___x_406_);
return v___x_409_;
}
else
{
lean_object* v___x_410_; lean_object* v___x_411_; 
v___x_410_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1));
v___x_411_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_404_, v_replacement_405_, v___x_410_, v___x_406_);
return v___x_411_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg___boxed(lean_object* v_s_412_, lean_object* v_replacement_413_){
_start:
{
lean_object* v_res_414_; 
v_res_414_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg(v_s_412_, v_replacement_413_);
lean_dec_ref(v_replacement_413_);
return v_res_414_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(lean_object* v_backend_418_, lean_object* v_ctx_419_, lean_object* v_output_420_){
_start:
{
lean_object* v_verificationDir_421_; lean_object* v_workspace_422_; lean_object* v___x_423_; lean_object* v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; lean_object* v___y_428_; lean_object* v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; lean_object* v_output_440_; lean_object* v___x_441_; uint8_t v___x_442_; 
v_verificationDir_421_ = lean_ctor_get(v_backend_418_, 13);
lean_inc_ref_n(v_verificationDir_421_, 2);
lean_dec_ref(v_backend_418_);
v_workspace_422_ = lean_ctor_get(v_ctx_419_, 4);
lean_inc_ref(v_workspace_422_);
lean_dec_ref(v_ctx_419_);
v___x_423_ = l_System_FilePath_join(v_workspace_422_, v_verificationDir_421_);
v___x_424_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__0));
v___x_425_ = lean_string_append(v___x_423_, v___x_424_);
v___x_426_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__1));
v___x_437_ = lean_unsigned_to_nat(0u);
v___x_438_ = lean_string_utf8_byte_size(v_output_420_);
v___x_439_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_439_, 0, v_output_420_);
lean_ctor_set(v___x_439_, 1, v___x_437_);
lean_ctor_set(v___x_439_, 2, v___x_438_);
v_output_440_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(v___x_425_, v___x_439_, v___x_426_);
v___x_441_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput___closed__2));
v___x_442_ = lean_string_dec_eq(v_verificationDir_421_, v___x_441_);
if (v___x_442_ == 0)
{
lean_object* v___x_443_; lean_object* v___x_444_; lean_object* v___x_445_; lean_object* v___x_446_; 
v___x_443_ = lean_string_append(v_verificationDir_421_, v___x_424_);
v___x_444_ = lean_string_utf8_byte_size(v_output_440_);
v___x_445_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_445_, 0, v_output_440_);
lean_ctor_set(v___x_445_, 1, v___x_437_);
lean_ctor_set(v___x_445_, 2, v___x_444_);
v___x_446_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(v___x_443_, v___x_445_, v___x_426_);
v___y_428_ = v___x_446_;
goto v___jp_427_;
}
else
{
lean_dec_ref(v_verificationDir_421_);
v___y_428_ = v_output_440_;
goto v___jp_427_;
}
v___jp_427_:
{
lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; 
v___x_429_ = lean_unsigned_to_nat(0u);
v___x_430_ = lean_string_utf8_byte_size(v___y_428_);
v___x_431_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_431_, 0, v___y_428_);
lean_ctor_set(v___x_431_, 1, v___x_429_);
lean_ctor_set(v___x_431_, 2, v___x_430_);
v___x_432_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg(v___x_431_, v___x_426_);
v___x_433_ = lean_string_utf8_byte_size(v___x_432_);
v___x_434_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_434_, 0, v___x_432_);
lean_ctor_set(v___x_434_, 1, v___x_429_);
lean_ctor_set(v___x_434_, 2, v___x_433_);
v___x_435_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg(v___x_434_, v___x_426_);
v___x_436_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lakeOutput(v___x_435_);
lean_dec_ref(v___x_435_);
return v___x_436_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0(lean_object* v_s_447_, lean_object* v_pattern_448_, lean_object* v_replacement_449_){
_start:
{
lean_object* v___x_450_; 
v___x_450_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___redArg(v_s_447_, v_replacement_449_);
return v___x_450_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0___boxed(lean_object* v_s_451_, lean_object* v_pattern_452_, lean_object* v_replacement_453_){
_start:
{
lean_object* v_res_454_; 
v_res_454_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0(v_s_451_, v_pattern_452_, v_replacement_453_);
lean_dec_ref(v_replacement_453_);
lean_dec_ref(v_pattern_452_);
return v_res_454_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1(lean_object* v_s_455_, lean_object* v_pattern_456_, lean_object* v_replacement_457_){
_start:
{
lean_object* v___x_458_; 
v___x_458_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___redArg(v_s_455_, v_replacement_457_);
return v___x_458_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1___boxed(lean_object* v_s_459_, lean_object* v_pattern_460_, lean_object* v_replacement_461_){
_start:
{
lean_object* v_res_462_; 
v_res_462_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__1(v_s_459_, v_pattern_460_, v_replacement_461_);
lean_dec_ref(v_replacement_461_);
lean_dec_ref(v_pattern_460_);
return v_res_462_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2(lean_object* v___x_463_, lean_object* v_s_464_, lean_object* v_pattern_465_, lean_object* v_replacement_466_){
_start:
{
lean_object* v___x_467_; 
v___x_467_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg(v___x_463_, v_s_464_, v_replacement_466_);
return v___x_467_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___boxed(lean_object* v___x_468_, lean_object* v_s_469_, lean_object* v_pattern_470_, lean_object* v_replacement_471_){
_start:
{
lean_object* v_res_472_; 
v_res_472_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2(v___x_468_, v_s_469_, v_pattern_470_, v_replacement_471_);
lean_dec_ref(v_replacement_471_);
lean_dec_ref(v_pattern_470_);
return v_res_472_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0(lean_object* v_s_473_, lean_object* v_replacement_474_, lean_object* v_inst_475_, lean_object* v_R_476_, lean_object* v_a_477_, lean_object* v_b_478_, lean_object* v_c_479_){
_start:
{
lean_object* v___x_480_; 
v___x_480_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_473_, v_replacement_474_, v_a_477_, v_b_478_);
return v___x_480_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___boxed(lean_object* v_s_481_, lean_object* v_replacement_482_, lean_object* v_inst_483_, lean_object* v_R_484_, lean_object* v_a_485_, lean_object* v_b_486_, lean_object* v_c_487_){
_start:
{
lean_object* v_res_488_; 
v_res_488_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0(v_s_481_, v_replacement_482_, v_inst_483_, v_R_484_, v_a_485_, v_b_486_, v_c_487_);
lean_dec_ref(v_replacement_482_);
return v_res_488_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0(void){
_start:
{
lean_object* v___x_489_; lean_object* v___x_490_; lean_object* v___x_491_; 
v___x_489_ = lean_box(0);
v___x_490_ = lean_unsigned_to_nat(16u);
v___x_491_ = lean_mk_array(v___x_490_, v___x_489_);
return v___x_491_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1(void){
_start:
{
lean_object* v___x_492_; lean_object* v___x_493_; lean_object* v___x_494_; 
v___x_492_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__0);
v___x_493_ = lean_unsigned_to_nat(0u);
v___x_494_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_494_, 0, v___x_493_);
lean_ctor_set(v___x_494_, 1, v___x_492_);
return v___x_494_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2(void){
_start:
{
lean_object* v___x_495_; lean_object* v___x_496_; 
v___x_495_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_496_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_496_, 0, v___x_495_);
lean_ctor_set(v___x_496_, 1, v___x_495_);
return v___x_496_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default(void){
_start:
{
lean_object* v___x_497_; 
v___x_497_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2);
return v___x_497_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt(void){
_start:
{
lean_object* v___x_498_; 
v___x_498_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default;
return v___x_498_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0(lean_object* v_rejected_499_, lean_object* v___x_500_, lean_object* v_as_501_, size_t v_i_502_, size_t v_stop_503_){
_start:
{
uint8_t v___x_504_; 
v___x_504_ = lean_usize_dec_eq(v_i_502_, v_stop_503_);
if (v___x_504_ == 0)
{
uint8_t v___x_505_; lean_object* v___x_506_; uint8_t v___x_507_; 
v___x_505_ = 1;
v___x_506_ = lean_array_uget_borrowed(v_as_501_, v_i_502_);
v___x_507_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_499_, v___x_506_);
if (v___x_507_ == 0)
{
return v___x_505_;
}
else
{
lean_object* v___x_508_; uint8_t v___x_509_; 
v___x_508_ = lean_unsigned_to_nat(0u);
v___x_509_ = lean_nat_dec_eq(v___x_500_, v___x_508_);
if (v___x_509_ == 0)
{
size_t v___x_510_; size_t v___x_511_; 
v___x_510_ = ((size_t)1ULL);
v___x_511_ = lean_usize_add(v_i_502_, v___x_510_);
v_i_502_ = v___x_511_;
goto _start;
}
else
{
return v___x_505_;
}
}
}
else
{
uint8_t v___x_513_; 
v___x_513_ = 0;
return v___x_513_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0___boxed(lean_object* v_rejected_514_, lean_object* v___x_515_, lean_object* v_as_516_, lean_object* v_i_517_, lean_object* v_stop_518_){
_start:
{
size_t v_i_boxed_519_; size_t v_stop_boxed_520_; uint8_t v_res_521_; lean_object* v_r_522_; 
v_i_boxed_519_ = lean_unbox_usize(v_i_517_);
lean_dec(v_i_517_);
v_stop_boxed_520_ = lean_unbox_usize(v_stop_518_);
lean_dec(v_stop_518_);
v_res_521_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0(v_rejected_514_, v___x_515_, v_as_516_, v_i_boxed_519_, v_stop_boxed_520_);
lean_dec_ref(v_as_516_);
lean_dec(v___x_515_);
lean_dec_ref(v_rejected_514_);
v_r_522_ = lean_box(v_res_521_);
return v_r_522_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1(lean_object* v_rejected_523_, lean_object* v_as_524_, size_t v_i_525_, size_t v_stop_526_, lean_object* v_b_527_){
_start:
{
lean_object* v___y_529_; uint8_t v___x_533_; 
v___x_533_ = lean_usize_dec_eq(v_i_525_, v_stop_526_);
if (v___x_533_ == 0)
{
lean_object* v___x_534_; lean_object* v_functions_535_; lean_object* v___x_536_; lean_object* v___x_537_; uint8_t v___x_538_; 
v___x_534_ = lean_array_uget_borrowed(v_as_524_, v_i_525_);
v_functions_535_ = lean_ctor_get(v___x_534_, 1);
v___x_536_ = lean_array_get_size(v_functions_535_);
v___x_537_ = lean_unsigned_to_nat(0u);
v___x_538_ = lean_nat_dec_eq(v___x_536_, v___x_537_);
if (v___x_538_ == 0)
{
uint8_t v___x_539_; 
v___x_539_ = lean_nat_dec_lt(v___x_537_, v___x_536_);
if (v___x_539_ == 0)
{
v___y_529_ = v_b_527_;
goto v___jp_528_;
}
else
{
if (v___x_539_ == 0)
{
v___y_529_ = v_b_527_;
goto v___jp_528_;
}
else
{
size_t v___x_540_; size_t v___x_541_; uint8_t v___x_542_; 
v___x_540_ = ((size_t)0ULL);
v___x_541_ = lean_usize_of_nat(v___x_536_);
v___x_542_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__0(v_rejected_523_, v___x_536_, v_functions_535_, v___x_540_, v___x_541_);
if (v___x_542_ == 0)
{
v___y_529_ = v_b_527_;
goto v___jp_528_;
}
else
{
if (v___x_542_ == 0)
{
v___y_529_ = v_b_527_;
goto v___jp_528_;
}
else
{
lean_object* v___x_543_; 
lean_inc(v___x_534_);
v___x_543_ = lean_array_push(v_b_527_, v___x_534_);
v___y_529_ = v___x_543_;
goto v___jp_528_;
}
}
}
}
}
else
{
lean_object* v___x_544_; 
lean_inc(v___x_534_);
v___x_544_ = lean_array_push(v_b_527_, v___x_534_);
v___y_529_ = v___x_544_;
goto v___jp_528_;
}
}
else
{
return v_b_527_;
}
v___jp_528_:
{
size_t v___x_530_; size_t v___x_531_; 
v___x_530_ = ((size_t)1ULL);
v___x_531_ = lean_usize_add(v_i_525_, v___x_530_);
v_i_525_ = v___x_531_;
v_b_527_ = v___y_529_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1___boxed(lean_object* v_rejected_545_, lean_object* v_as_546_, lean_object* v_i_547_, lean_object* v_stop_548_, lean_object* v_b_549_){
_start:
{
size_t v_i_boxed_550_; size_t v_stop_boxed_551_; lean_object* v_res_552_; 
v_i_boxed_550_ = lean_unbox_usize(v_i_547_);
lean_dec(v_i_547_);
v_stop_boxed_551_ = lean_unbox_usize(v_stop_548_);
lean_dec(v_stop_548_);
v_res_552_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1(v_rejected_545_, v_as_546_, v_i_boxed_550_, v_stop_boxed_551_, v_b_549_);
lean_dec_ref(v_as_546_);
lean_dec_ref(v_rejected_545_);
return v_res_552_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(lean_object* v_m_555_, lean_object* v_rejected_556_){
_start:
{
lean_object* v_module_557_; lean_object* v_path_558_; lean_object* v_text_559_; lean_object* v_parts_560_; lean_object* v_tail_561_; lean_object* v_functions_562_; lean_object* v___x_564_; uint8_t v_isShared_565_; uint8_t v_isSharedCheck_589_; 
v_module_557_ = lean_ctor_get(v_m_555_, 0);
v_path_558_ = lean_ctor_get(v_m_555_, 1);
v_text_559_ = lean_ctor_get(v_m_555_, 2);
v_parts_560_ = lean_ctor_get(v_m_555_, 3);
v_tail_561_ = lean_ctor_get(v_m_555_, 4);
v_functions_562_ = lean_ctor_get(v_m_555_, 5);
v_isSharedCheck_589_ = !lean_is_exclusive(v_m_555_);
if (v_isSharedCheck_589_ == 0)
{
v___x_564_ = v_m_555_;
v_isShared_565_ = v_isSharedCheck_589_;
goto v_resetjp_563_;
}
else
{
lean_inc(v_functions_562_);
lean_inc(v_tail_561_);
lean_inc(v_parts_560_);
lean_inc(v_text_559_);
lean_inc(v_path_558_);
lean_inc(v_module_557_);
lean_dec(v_m_555_);
v___x_564_ = lean_box(0);
v_isShared_565_ = v_isSharedCheck_589_;
goto v_resetjp_563_;
}
v_resetjp_563_:
{
lean_object* v___x_566_; lean_object* v___x_567_; lean_object* v___x_568_; uint8_t v___x_569_; 
v___x_566_ = lean_unsigned_to_nat(0u);
v___x_567_ = lean_array_get_size(v_parts_560_);
v___x_568_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0));
v___x_569_ = lean_nat_dec_lt(v___x_566_, v___x_567_);
if (v___x_569_ == 0)
{
lean_object* v___x_571_; 
lean_dec_ref(v_parts_560_);
if (v_isShared_565_ == 0)
{
lean_ctor_set(v___x_564_, 3, v___x_568_);
v___x_571_ = v___x_564_;
goto v_reusejp_570_;
}
else
{
lean_object* v_reuseFailAlloc_572_; 
v_reuseFailAlloc_572_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_572_, 0, v_module_557_);
lean_ctor_set(v_reuseFailAlloc_572_, 1, v_path_558_);
lean_ctor_set(v_reuseFailAlloc_572_, 2, v_text_559_);
lean_ctor_set(v_reuseFailAlloc_572_, 3, v___x_568_);
lean_ctor_set(v_reuseFailAlloc_572_, 4, v_tail_561_);
lean_ctor_set(v_reuseFailAlloc_572_, 5, v_functions_562_);
v___x_571_ = v_reuseFailAlloc_572_;
goto v_reusejp_570_;
}
v_reusejp_570_:
{
return v___x_571_;
}
}
else
{
uint8_t v___x_573_; 
v___x_573_ = lean_nat_dec_le(v___x_567_, v___x_567_);
if (v___x_573_ == 0)
{
if (v___x_569_ == 0)
{
lean_object* v___x_575_; 
lean_dec_ref(v_parts_560_);
if (v_isShared_565_ == 0)
{
lean_ctor_set(v___x_564_, 3, v___x_568_);
v___x_575_ = v___x_564_;
goto v_reusejp_574_;
}
else
{
lean_object* v_reuseFailAlloc_576_; 
v_reuseFailAlloc_576_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_576_, 0, v_module_557_);
lean_ctor_set(v_reuseFailAlloc_576_, 1, v_path_558_);
lean_ctor_set(v_reuseFailAlloc_576_, 2, v_text_559_);
lean_ctor_set(v_reuseFailAlloc_576_, 3, v___x_568_);
lean_ctor_set(v_reuseFailAlloc_576_, 4, v_tail_561_);
lean_ctor_set(v_reuseFailAlloc_576_, 5, v_functions_562_);
v___x_575_ = v_reuseFailAlloc_576_;
goto v_reusejp_574_;
}
v_reusejp_574_:
{
return v___x_575_;
}
}
else
{
size_t v___x_577_; size_t v___x_578_; lean_object* v___x_579_; lean_object* v___x_581_; 
v___x_577_ = ((size_t)0ULL);
v___x_578_ = lean_usize_of_nat(v___x_567_);
v___x_579_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1(v_rejected_556_, v_parts_560_, v___x_577_, v___x_578_, v___x_568_);
lean_dec_ref(v_parts_560_);
if (v_isShared_565_ == 0)
{
lean_ctor_set(v___x_564_, 3, v___x_579_);
v___x_581_ = v___x_564_;
goto v_reusejp_580_;
}
else
{
lean_object* v_reuseFailAlloc_582_; 
v_reuseFailAlloc_582_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_582_, 0, v_module_557_);
lean_ctor_set(v_reuseFailAlloc_582_, 1, v_path_558_);
lean_ctor_set(v_reuseFailAlloc_582_, 2, v_text_559_);
lean_ctor_set(v_reuseFailAlloc_582_, 3, v___x_579_);
lean_ctor_set(v_reuseFailAlloc_582_, 4, v_tail_561_);
lean_ctor_set(v_reuseFailAlloc_582_, 5, v_functions_562_);
v___x_581_ = v_reuseFailAlloc_582_;
goto v_reusejp_580_;
}
v_reusejp_580_:
{
return v___x_581_;
}
}
}
else
{
size_t v___x_583_; size_t v___x_584_; lean_object* v___x_585_; lean_object* v___x_587_; 
v___x_583_ = ((size_t)0ULL);
v___x_584_ = lean_usize_of_nat(v___x_567_);
v___x_585_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without_spec__1(v_rejected_556_, v_parts_560_, v___x_583_, v___x_584_, v___x_568_);
lean_dec_ref(v_parts_560_);
if (v_isShared_565_ == 0)
{
lean_ctor_set(v___x_564_, 3, v___x_585_);
v___x_587_ = v___x_564_;
goto v_reusejp_586_;
}
else
{
lean_object* v_reuseFailAlloc_588_; 
v_reuseFailAlloc_588_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_588_, 0, v_module_557_);
lean_ctor_set(v_reuseFailAlloc_588_, 1, v_path_558_);
lean_ctor_set(v_reuseFailAlloc_588_, 2, v_text_559_);
lean_ctor_set(v_reuseFailAlloc_588_, 3, v___x_585_);
lean_ctor_set(v_reuseFailAlloc_588_, 4, v_tail_561_);
lean_ctor_set(v_reuseFailAlloc_588_, 5, v_functions_562_);
v___x_587_ = v_reuseFailAlloc_588_;
goto v_reusejp_586_;
}
v_reusejp_586_:
{
return v___x_587_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___boxed(lean_object* v_m_590_, lean_object* v_rejected_591_){
_start:
{
lean_object* v_res_592_; 
v_res_592_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(v_m_590_, v_rejected_591_);
lean_dec_ref(v_rejected_591_);
return v_res_592_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0(lean_object* v_part_593_, lean_object* v_as_594_, size_t v_i_595_, size_t v_stop_596_, lean_object* v_b_597_){
_start:
{
lean_object* v___y_599_; uint8_t v___x_603_; 
v___x_603_ = lean_usize_dec_eq(v_i_595_, v_stop_596_);
if (v___x_603_ == 0)
{
lean_object* v___x_604_; lean_object* v_text_605_; lean_object* v_text_606_; uint8_t v___x_607_; 
v___x_604_ = lean_array_uget_borrowed(v_as_594_, v_i_595_);
v_text_605_ = lean_ctor_get(v___x_604_, 0);
v_text_606_ = lean_ctor_get(v_part_593_, 0);
v___x_607_ = lean_string_dec_eq(v_text_605_, v_text_606_);
if (v___x_607_ == 0)
{
lean_object* v___x_608_; 
lean_inc(v___x_604_);
v___x_608_ = lean_array_push(v_b_597_, v___x_604_);
v___y_599_ = v___x_608_;
goto v___jp_598_;
}
else
{
v___y_599_ = v_b_597_;
goto v___jp_598_;
}
}
else
{
return v_b_597_;
}
v___jp_598_:
{
size_t v___x_600_; size_t v___x_601_; 
v___x_600_ = ((size_t)1ULL);
v___x_601_ = lean_usize_add(v_i_595_, v___x_600_);
v_i_595_ = v___x_601_;
v_b_597_ = v___y_599_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0___boxed(lean_object* v_part_609_, lean_object* v_as_610_, lean_object* v_i_611_, lean_object* v_stop_612_, lean_object* v_b_613_){
_start:
{
size_t v_i_boxed_614_; size_t v_stop_boxed_615_; lean_object* v_res_616_; 
v_i_boxed_614_ = lean_unbox_usize(v_i_611_);
lean_dec(v_i_611_);
v_stop_boxed_615_ = lean_unbox_usize(v_stop_612_);
lean_dec(v_stop_612_);
v_res_616_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0(v_part_609_, v_as_610_, v_i_boxed_614_, v_stop_boxed_615_, v_b_613_);
lean_dec_ref(v_as_610_);
lean_dec_ref(v_part_609_);
return v_res_616_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart(lean_object* v_m_617_, lean_object* v_part_618_){
_start:
{
lean_object* v_module_619_; lean_object* v_path_620_; lean_object* v_text_621_; lean_object* v_parts_622_; lean_object* v_tail_623_; lean_object* v_functions_624_; lean_object* v___x_626_; uint8_t v_isShared_627_; uint8_t v_isSharedCheck_651_; 
v_module_619_ = lean_ctor_get(v_m_617_, 0);
v_path_620_ = lean_ctor_get(v_m_617_, 1);
v_text_621_ = lean_ctor_get(v_m_617_, 2);
v_parts_622_ = lean_ctor_get(v_m_617_, 3);
v_tail_623_ = lean_ctor_get(v_m_617_, 4);
v_functions_624_ = lean_ctor_get(v_m_617_, 5);
v_isSharedCheck_651_ = !lean_is_exclusive(v_m_617_);
if (v_isSharedCheck_651_ == 0)
{
v___x_626_ = v_m_617_;
v_isShared_627_ = v_isSharedCheck_651_;
goto v_resetjp_625_;
}
else
{
lean_inc(v_functions_624_);
lean_inc(v_tail_623_);
lean_inc(v_parts_622_);
lean_inc(v_text_621_);
lean_inc(v_path_620_);
lean_inc(v_module_619_);
lean_dec(v_m_617_);
v___x_626_ = lean_box(0);
v_isShared_627_ = v_isSharedCheck_651_;
goto v_resetjp_625_;
}
v_resetjp_625_:
{
lean_object* v___x_628_; lean_object* v___x_629_; lean_object* v___x_630_; uint8_t v___x_631_; 
v___x_628_ = lean_unsigned_to_nat(0u);
v___x_629_ = lean_array_get_size(v_parts_622_);
v___x_630_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0));
v___x_631_ = lean_nat_dec_lt(v___x_628_, v___x_629_);
if (v___x_631_ == 0)
{
lean_object* v___x_633_; 
lean_dec_ref(v_parts_622_);
if (v_isShared_627_ == 0)
{
lean_ctor_set(v___x_626_, 3, v___x_630_);
v___x_633_ = v___x_626_;
goto v_reusejp_632_;
}
else
{
lean_object* v_reuseFailAlloc_634_; 
v_reuseFailAlloc_634_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_634_, 0, v_module_619_);
lean_ctor_set(v_reuseFailAlloc_634_, 1, v_path_620_);
lean_ctor_set(v_reuseFailAlloc_634_, 2, v_text_621_);
lean_ctor_set(v_reuseFailAlloc_634_, 3, v___x_630_);
lean_ctor_set(v_reuseFailAlloc_634_, 4, v_tail_623_);
lean_ctor_set(v_reuseFailAlloc_634_, 5, v_functions_624_);
v___x_633_ = v_reuseFailAlloc_634_;
goto v_reusejp_632_;
}
v_reusejp_632_:
{
return v___x_633_;
}
}
else
{
uint8_t v___x_635_; 
v___x_635_ = lean_nat_dec_le(v___x_629_, v___x_629_);
if (v___x_635_ == 0)
{
if (v___x_631_ == 0)
{
lean_object* v___x_637_; 
lean_dec_ref(v_parts_622_);
if (v_isShared_627_ == 0)
{
lean_ctor_set(v___x_626_, 3, v___x_630_);
v___x_637_ = v___x_626_;
goto v_reusejp_636_;
}
else
{
lean_object* v_reuseFailAlloc_638_; 
v_reuseFailAlloc_638_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_638_, 0, v_module_619_);
lean_ctor_set(v_reuseFailAlloc_638_, 1, v_path_620_);
lean_ctor_set(v_reuseFailAlloc_638_, 2, v_text_621_);
lean_ctor_set(v_reuseFailAlloc_638_, 3, v___x_630_);
lean_ctor_set(v_reuseFailAlloc_638_, 4, v_tail_623_);
lean_ctor_set(v_reuseFailAlloc_638_, 5, v_functions_624_);
v___x_637_ = v_reuseFailAlloc_638_;
goto v_reusejp_636_;
}
v_reusejp_636_:
{
return v___x_637_;
}
}
else
{
size_t v___x_639_; size_t v___x_640_; lean_object* v___x_641_; lean_object* v___x_643_; 
v___x_639_ = ((size_t)0ULL);
v___x_640_ = lean_usize_of_nat(v___x_629_);
v___x_641_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0(v_part_618_, v_parts_622_, v___x_639_, v___x_640_, v___x_630_);
lean_dec_ref(v_parts_622_);
if (v_isShared_627_ == 0)
{
lean_ctor_set(v___x_626_, 3, v___x_641_);
v___x_643_ = v___x_626_;
goto v_reusejp_642_;
}
else
{
lean_object* v_reuseFailAlloc_644_; 
v_reuseFailAlloc_644_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_644_, 0, v_module_619_);
lean_ctor_set(v_reuseFailAlloc_644_, 1, v_path_620_);
lean_ctor_set(v_reuseFailAlloc_644_, 2, v_text_621_);
lean_ctor_set(v_reuseFailAlloc_644_, 3, v___x_641_);
lean_ctor_set(v_reuseFailAlloc_644_, 4, v_tail_623_);
lean_ctor_set(v_reuseFailAlloc_644_, 5, v_functions_624_);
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
size_t v___x_645_; size_t v___x_646_; lean_object* v___x_647_; lean_object* v___x_649_; 
v___x_645_ = ((size_t)0ULL);
v___x_646_ = lean_usize_of_nat(v___x_629_);
v___x_647_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart_spec__0(v_part_618_, v_parts_622_, v___x_645_, v___x_646_, v___x_630_);
lean_dec_ref(v_parts_622_);
if (v_isShared_627_ == 0)
{
lean_ctor_set(v___x_626_, 3, v___x_647_);
v___x_649_ = v___x_626_;
goto v_reusejp_648_;
}
else
{
lean_object* v_reuseFailAlloc_650_; 
v_reuseFailAlloc_650_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_reuseFailAlloc_650_, 0, v_module_619_);
lean_ctor_set(v_reuseFailAlloc_650_, 1, v_path_620_);
lean_ctor_set(v_reuseFailAlloc_650_, 2, v_text_621_);
lean_ctor_set(v_reuseFailAlloc_650_, 3, v___x_647_);
lean_ctor_set(v_reuseFailAlloc_650_, 4, v_tail_623_);
lean_ctor_set(v_reuseFailAlloc_650_, 5, v_functions_624_);
v___x_649_ = v_reuseFailAlloc_650_;
goto v_reusejp_648_;
}
v_reusejp_648_:
{
return v___x_649_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart___boxed(lean_object* v_m_652_, lean_object* v_part_653_){
_start:
{
lean_object* v_res_654_; 
v_res_654_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart(v_m_652_, v_part_653_);
lean_dec_ref(v_part_653_);
return v_res_654_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg(lean_object* v___x_655_, lean_object* v_text_656_, lean_object* v_a_657_, lean_object* v_b_658_){
_start:
{
uint8_t v_decide_659_; 
v_decide_659_ = lean_nat_dec_eq(v_a_657_, v___x_655_);
if (v_decide_659_ == 0)
{
uint32_t v___x_660_; lean_object* v___x_661_; uint32_t v___x_662_; uint8_t v___x_663_; 
v___x_660_ = lean_string_utf8_get_fast(v_text_656_, v_a_657_);
v___x_661_ = lean_string_utf8_next_fast(v_text_656_, v_a_657_);
lean_dec(v_a_657_);
v___x_662_ = 10;
v___x_663_ = lean_uint32_dec_eq(v___x_660_, v___x_662_);
if (v___x_663_ == 0)
{
v_a_657_ = v___x_661_;
goto _start;
}
else
{
lean_object* v___x_665_; lean_object* v___x_666_; 
v___x_665_ = lean_unsigned_to_nat(1u);
v___x_666_ = lean_nat_add(v_b_658_, v___x_665_);
lean_dec(v_b_658_);
v_a_657_ = v___x_661_;
v_b_658_ = v___x_666_;
goto _start;
}
}
else
{
lean_dec(v_a_657_);
return v_b_658_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg___boxed(lean_object* v___x_668_, lean_object* v_text_669_, lean_object* v_a_670_, lean_object* v_b_671_){
_start:
{
lean_object* v_res_672_; 
v_res_672_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg(v___x_668_, v_text_669_, v_a_670_, v_b_671_);
lean_dec_ref(v_text_669_);
lean_dec(v___x_668_);
return v_res_672_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount(lean_object* v_text_673_){
_start:
{
lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; 
v___x_674_ = lean_unsigned_to_nat(0u);
v___x_675_ = lean_string_utf8_byte_size(v_text_673_);
v___x_676_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg(v___x_675_, v_text_673_, v___x_674_, v___x_674_);
return v___x_676_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount___boxed(lean_object* v_text_677_){
_start:
{
lean_object* v_res_678_; 
v_res_678_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount(v_text_677_);
lean_dec_ref(v_text_677_);
return v_res_678_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0(lean_object* v___x_679_, lean_object* v___x_680_, lean_object* v_text_681_, lean_object* v_inst_682_, lean_object* v_R_683_, lean_object* v_a_684_, lean_object* v_b_685_, lean_object* v_c_686_){
_start:
{
lean_object* v___x_687_; 
v___x_687_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___redArg(v___x_680_, v_text_681_, v_a_684_, v_b_685_);
return v___x_687_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0___boxed(lean_object* v___x_688_, lean_object* v___x_689_, lean_object* v_text_690_, lean_object* v_inst_691_, lean_object* v_R_692_, lean_object* v_a_693_, lean_object* v_b_694_, lean_object* v_c_695_){
_start:
{
lean_object* v_res_696_; 
v_res_696_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount_spec__0(v___x_688_, v___x_689_, v_text_690_, v_inst_691_, v_R_692_, v_a_693_, v_b_694_, v_c_695_);
lean_dec_ref(v_text_690_);
lean_dec(v___x_689_);
lean_dec_ref(v___x_688_);
return v_res_696_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0(lean_object* v_line_697_, lean_object* v_as_698_, size_t v_sz_699_, size_t v_i_700_, lean_object* v_b_701_){
_start:
{
uint8_t v___x_702_; 
v___x_702_ = lean_usize_dec_lt(v_i_700_, v_sz_699_);
if (v___x_702_ == 0)
{
return v_b_701_;
}
else
{
lean_object* v_snd_703_; lean_object* v___x_705_; uint8_t v_isShared_706_; uint8_t v_isSharedCheck_724_; 
v_snd_703_ = lean_ctor_get(v_b_701_, 1);
v_isSharedCheck_724_ = !lean_is_exclusive(v_b_701_);
if (v_isSharedCheck_724_ == 0)
{
lean_object* v_unused_725_; 
v_unused_725_ = lean_ctor_get(v_b_701_, 0);
lean_dec(v_unused_725_);
v___x_705_ = v_b_701_;
v_isShared_706_ = v_isSharedCheck_724_;
goto v_resetjp_704_;
}
else
{
lean_inc(v_snd_703_);
lean_dec(v_b_701_);
v___x_705_ = lean_box(0);
v_isShared_706_ = v_isSharedCheck_724_;
goto v_resetjp_704_;
}
v_resetjp_704_:
{
lean_object* v_a_707_; lean_object* v_text_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; uint8_t v___x_719_; 
v_a_707_ = lean_array_uget_borrowed(v_as_698_, v_i_700_);
v_text_708_ = lean_ctor_get(v_a_707_, 0);
v___x_709_ = lean_box(0);
v___x_710_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount(v_text_708_);
v___x_711_ = lean_nat_add(v_snd_703_, v___x_710_);
lean_dec(v___x_710_);
v___x_719_ = lean_nat_dec_le(v_snd_703_, v_line_697_);
if (v___x_719_ == 0)
{
lean_dec(v_snd_703_);
goto v___jp_712_;
}
else
{
uint8_t v___x_720_; 
v___x_720_ = lean_nat_dec_lt(v_line_697_, v___x_711_);
if (v___x_720_ == 0)
{
lean_dec(v_snd_703_);
goto v___jp_712_;
}
else
{
lean_object* v___x_721_; lean_object* v___x_722_; lean_object* v___x_723_; 
lean_dec(v___x_711_);
lean_del_object(v___x_705_);
lean_inc(v_a_707_);
v___x_721_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_721_, 0, v_a_707_);
v___x_722_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_722_, 0, v___x_721_);
v___x_723_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_723_, 0, v___x_722_);
lean_ctor_set(v___x_723_, 1, v_snd_703_);
return v___x_723_;
}
}
v___jp_712_:
{
lean_object* v___x_714_; 
if (v_isShared_706_ == 0)
{
lean_ctor_set(v___x_705_, 1, v___x_711_);
lean_ctor_set(v___x_705_, 0, v___x_709_);
v___x_714_ = v___x_705_;
goto v_reusejp_713_;
}
else
{
lean_object* v_reuseFailAlloc_718_; 
v_reuseFailAlloc_718_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_718_, 0, v___x_709_);
lean_ctor_set(v_reuseFailAlloc_718_, 1, v___x_711_);
v___x_714_ = v_reuseFailAlloc_718_;
goto v_reusejp_713_;
}
v_reusejp_713_:
{
size_t v___x_715_; size_t v___x_716_; 
v___x_715_ = ((size_t)1ULL);
v___x_716_ = lean_usize_add(v_i_700_, v___x_715_);
v_i_700_ = v___x_716_;
v_b_701_ = v___x_714_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0___boxed(lean_object* v_line_726_, lean_object* v_as_727_, lean_object* v_sz_728_, lean_object* v_i_729_, lean_object* v_b_730_){
_start:
{
size_t v_sz_boxed_731_; size_t v_i_boxed_732_; lean_object* v_res_733_; 
v_sz_boxed_731_ = lean_unbox_usize(v_sz_728_);
lean_dec(v_sz_728_);
v_i_boxed_732_ = lean_unbox_usize(v_i_729_);
lean_dec(v_i_729_);
v_res_733_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0(v_line_726_, v_as_727_, v_sz_boxed_731_, v_i_boxed_732_, v_b_730_);
lean_dec_ref(v_as_727_);
lean_dec(v_line_726_);
return v_res_733_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt(lean_object* v_m_734_, lean_object* v_line_735_){
_start:
{
lean_object* v_text_736_; lean_object* v_parts_737_; lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v_start_740_; lean_object* v___x_741_; lean_object* v___x_742_; size_t v_sz_743_; size_t v___x_744_; lean_object* v___x_745_; lean_object* v_fst_746_; 
v_text_736_ = lean_ctor_get(v_m_734_, 2);
v_parts_737_ = lean_ctor_get(v_m_734_, 3);
v___x_738_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_lineCount(v_text_736_);
v___x_739_ = lean_unsigned_to_nat(1u);
v_start_740_ = lean_nat_add(v___x_738_, v___x_739_);
lean_dec(v___x_738_);
v___x_741_ = lean_box(0);
v___x_742_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_742_, 0, v___x_741_);
lean_ctor_set(v___x_742_, 1, v_start_740_);
v_sz_743_ = lean_array_size(v_parts_737_);
v___x_744_ = ((size_t)0ULL);
v___x_745_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt_spec__0(v_line_735_, v_parts_737_, v_sz_743_, v___x_744_, v___x_742_);
v_fst_746_ = lean_ctor_get(v___x_745_, 0);
lean_inc(v_fst_746_);
lean_dec_ref(v___x_745_);
if (lean_obj_tag(v_fst_746_) == 0)
{
return v___x_741_;
}
else
{
lean_object* v_val_747_; 
v_val_747_ = lean_ctor_get(v_fst_746_, 0);
lean_inc(v_val_747_);
lean_dec_ref_known(v_fst_746_, 1);
return v_val_747_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt___boxed(lean_object* v_m_748_, lean_object* v_line_749_){
_start:
{
lean_object* v_res_750_; 
v_res_750_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt(v_m_748_, v_line_749_);
lean_dec(v_line_749_);
lean_dec_ref(v_m_748_);
return v_res_750_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__0(lean_object* v_a_751_, lean_object* v_a_752_){
_start:
{
if (lean_obj_tag(v_a_751_) == 0)
{
lean_object* v___x_753_; 
v___x_753_ = l_List_reverse___redArg(v_a_752_);
return v___x_753_;
}
else
{
lean_object* v_head_754_; lean_object* v_tail_755_; lean_object* v___x_757_; uint8_t v_isShared_758_; uint8_t v_isSharedCheck_768_; 
v_head_754_ = lean_ctor_get(v_a_751_, 0);
v_tail_755_ = lean_ctor_get(v_a_751_, 1);
v_isSharedCheck_768_ = !lean_is_exclusive(v_a_751_);
if (v_isSharedCheck_768_ == 0)
{
v___x_757_ = v_a_751_;
v_isShared_758_ = v_isSharedCheck_768_;
goto v_resetjp_756_;
}
else
{
lean_inc(v_tail_755_);
lean_inc(v_head_754_);
lean_dec(v_a_751_);
v___x_757_ = lean_box(0);
v_isShared_758_ = v_isSharedCheck_768_;
goto v_resetjp_756_;
}
v_resetjp_756_:
{
lean_object* v___x_759_; lean_object* v___x_760_; lean_object* v___x_761_; lean_object* v___x_762_; lean_object* v___x_763_; lean_object* v___x_765_; 
v___x_759_ = lean_unsigned_to_nat(0u);
v___x_760_ = lean_string_utf8_byte_size(v_head_754_);
v___x_761_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_761_, 0, v_head_754_);
lean_ctor_set(v___x_761_, 1, v___x_759_);
lean_ctor_set(v___x_761_, 2, v___x_760_);
v___x_762_ = l_String_Slice_trimAscii(v___x_761_);
v___x_763_ = l_String_Slice_toString(v___x_762_);
lean_dec_ref(v___x_762_);
if (v_isShared_758_ == 0)
{
lean_ctor_set(v___x_757_, 1, v_a_752_);
lean_ctor_set(v___x_757_, 0, v___x_763_);
v___x_765_ = v___x_757_;
goto v_reusejp_764_;
}
else
{
lean_object* v_reuseFailAlloc_767_; 
v_reuseFailAlloc_767_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_767_, 0, v___x_763_);
lean_ctor_set(v_reuseFailAlloc_767_, 1, v_a_752_);
v___x_765_ = v_reuseFailAlloc_767_;
goto v_reusejp_764_;
}
v_reusejp_764_:
{
v_a_751_ = v_tail_755_;
v_a_752_ = v___x_765_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1(lean_object* v_x_769_){
_start:
{
if (lean_obj_tag(v_x_769_) == 0)
{
lean_object* v___x_770_; 
v___x_770_ = lean_box(0);
return v___x_770_;
}
else
{
lean_object* v_head_771_; lean_object* v_tail_772_; lean_object* v___x_773_; lean_object* v___x_774_; uint8_t v___x_775_; 
v_head_771_ = lean_ctor_get(v_x_769_, 0);
v_tail_772_ = lean_ctor_get(v_x_769_, 1);
v___x_773_ = lean_string_utf8_byte_size(v_head_771_);
v___x_774_ = lean_unsigned_to_nat(0u);
v___x_775_ = lean_nat_dec_eq(v___x_773_, v___x_774_);
if (v___x_775_ == 0)
{
lean_object* v___x_776_; 
lean_inc(v_head_771_);
v___x_776_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_776_, 0, v_head_771_);
return v___x_776_;
}
else
{
v_x_769_ = v_tail_772_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1___boxed(lean_object* v_x_778_){
_start:
{
lean_object* v_res_779_; 
v_res_779_ = lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1(v_x_778_);
lean_dec(v_x_778_);
return v_res_779_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine(lean_object* v_text_780_){
_start:
{
lean_object* v___x_781_; lean_object* v___x_782_; lean_object* v___x_783_; lean_object* v___x_784_; lean_object* v___x_785_; lean_object* v___x_786_; 
v___x_781_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_782_ = lean_unsigned_to_nat(0u);
v___x_783_ = lean_box(0);
v___x_784_ = l_String_splitOnAux(v_text_780_, v___x_781_, v___x_782_, v___x_782_, v___x_782_, v___x_783_);
v___x_785_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__0(v___x_784_, v___x_783_);
v___x_786_ = lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine_spec__1(v___x_785_);
lean_dec(v___x_785_);
if (lean_obj_tag(v___x_786_) == 0)
{
lean_object* v___x_787_; 
v___x_787_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
return v___x_787_;
}
else
{
lean_object* v_val_788_; 
v_val_788_ = lean_ctor_get(v___x_786_, 0);
lean_inc(v_val_788_);
lean_dec_ref_known(v___x_786_, 1);
return v_val_788_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine___boxed(lean_object* v_text_789_){
_start:
{
lean_object* v_res_790_; 
v_res_790_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine(v_text_789_);
lean_dec_ref(v_text_789_);
return v_res_790_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0(lean_object* v_path_793_, lean_object* v_as_794_, size_t v_i_795_, size_t v_stop_796_, lean_object* v_b_797_){
_start:
{
lean_object* v___y_799_; lean_object* v___y_804_; uint8_t v___x_807_; 
v___x_807_ = lean_usize_dec_eq(v_i_795_, v_stop_796_);
if (v___x_807_ == 0)
{
lean_object* v___x_808_; lean_object* v___x_809_; 
v___x_808_ = lean_array_uget_borrowed(v_as_794_, v_i_795_);
lean_inc(v___x_808_);
v___x_809_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_parse(v___x_808_);
if (lean_obj_tag(v___x_809_) == 0)
{
v___y_804_ = v___x_809_;
goto v___jp_803_;
}
else
{
lean_object* v_val_810_; lean_object* v_path_811_; lean_object* v_severity_812_; lean_object* v___x_813_; uint8_t v___x_814_; 
v_val_810_ = lean_ctor_get(v___x_809_, 0);
lean_inc(v_val_810_);
v_path_811_ = lean_ctor_get(v_val_810_, 0);
lean_inc_ref(v_path_811_);
v_severity_812_ = lean_ctor_get(v_val_810_, 3);
lean_inc_ref(v_severity_812_);
lean_dec(v_val_810_);
v___x_813_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__0));
v___x_814_ = lean_string_dec_eq(v_severity_812_, v___x_813_);
lean_dec_ref(v_severity_812_);
if (v___x_814_ == 0)
{
lean_dec_ref(v_path_811_);
lean_dec_ref_known(v___x_809_, 1);
v___y_799_ = v_b_797_;
goto v___jp_798_;
}
else
{
uint8_t v___x_815_; 
v___x_815_ = lean_string_dec_eq(v_path_811_, v_path_793_);
if (v___x_815_ == 0)
{
lean_object* v___x_816_; lean_object* v___x_817_; lean_object* v___x_818_; lean_object* v___x_819_; uint8_t v___x_820_; 
v___x_816_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___closed__1));
v___x_817_ = lean_string_append(v___x_816_, v_path_793_);
v___x_818_ = lean_string_utf8_byte_size(v_path_811_);
v___x_819_ = lean_string_utf8_byte_size(v___x_817_);
v___x_820_ = lean_nat_dec_le(v___x_819_, v___x_818_);
if (v___x_820_ == 0)
{
lean_dec_ref(v___x_817_);
lean_dec_ref(v_path_811_);
lean_dec_ref_known(v___x_809_, 1);
v___y_799_ = v_b_797_;
goto v___jp_798_;
}
else
{
lean_object* v___x_821_; lean_object* v___x_822_; uint8_t v___x_823_; 
v___x_821_ = lean_unsigned_to_nat(0u);
v___x_822_ = lean_nat_sub(v___x_818_, v___x_819_);
v___x_823_ = lean_string_memcmp(v_path_811_, v___x_817_, v___x_822_, v___x_821_, v___x_819_);
lean_dec(v___x_822_);
lean_dec_ref(v___x_817_);
lean_dec_ref(v_path_811_);
if (v___x_823_ == 0)
{
lean_dec_ref_known(v___x_809_, 1);
v___y_799_ = v_b_797_;
goto v___jp_798_;
}
else
{
v___y_804_ = v___x_809_;
goto v___jp_803_;
}
}
}
else
{
lean_dec_ref(v_path_811_);
v___y_804_ = v___x_809_;
goto v___jp_803_;
}
}
}
}
else
{
return v_b_797_;
}
v___jp_798_:
{
size_t v___x_800_; size_t v___x_801_; 
v___x_800_ = ((size_t)1ULL);
v___x_801_ = lean_usize_add(v_i_795_, v___x_800_);
v_i_795_ = v___x_801_;
v_b_797_ = v___y_799_;
goto _start;
}
v___jp_803_:
{
if (lean_obj_tag(v___y_804_) == 0)
{
v___y_799_ = v_b_797_;
goto v___jp_798_;
}
else
{
lean_object* v_val_805_; lean_object* v___x_806_; 
v_val_805_ = lean_ctor_get(v___y_804_, 0);
lean_inc(v_val_805_);
lean_dec_ref_known(v___y_804_, 1);
v___x_806_ = lean_array_push(v_b_797_, v_val_805_);
v___y_799_ = v___x_806_;
goto v___jp_798_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0___boxed(lean_object* v_path_824_, lean_object* v_as_825_, lean_object* v_i_826_, lean_object* v_stop_827_, lean_object* v_b_828_){
_start:
{
size_t v_i_boxed_829_; size_t v_stop_boxed_830_; lean_object* v_res_831_; 
v_i_boxed_829_ = lean_unbox_usize(v_i_826_);
lean_dec(v_i_826_);
v_stop_boxed_830_ = lean_unbox_usize(v_stop_827_);
lean_dec(v_stop_827_);
v_res_831_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0(v_path_824_, v_as_825_, v_i_boxed_829_, v_stop_boxed_830_, v_b_828_);
lean_dec_ref(v_as_825_);
lean_dec_ref(v_path_824_);
return v_res_831_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0(lean_object* v_path_834_, lean_object* v_as_835_, lean_object* v_start_836_, lean_object* v_stop_837_){
_start:
{
lean_object* v___x_838_; uint8_t v___x_839_; 
v___x_838_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___closed__0));
v___x_839_ = lean_nat_dec_lt(v_start_836_, v_stop_837_);
if (v___x_839_ == 0)
{
return v___x_838_;
}
else
{
lean_object* v___x_840_; uint8_t v___x_841_; 
v___x_840_ = lean_array_get_size(v_as_835_);
v___x_841_ = lean_nat_dec_le(v_stop_837_, v___x_840_);
if (v___x_841_ == 0)
{
uint8_t v___x_842_; 
v___x_842_ = lean_nat_dec_lt(v_start_836_, v___x_840_);
if (v___x_842_ == 0)
{
return v___x_838_;
}
else
{
size_t v___x_843_; size_t v___x_844_; lean_object* v___x_845_; 
v___x_843_ = lean_usize_of_nat(v_start_836_);
v___x_844_ = lean_usize_of_nat(v___x_840_);
v___x_845_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0(v_path_834_, v_as_835_, v___x_843_, v___x_844_, v___x_838_);
return v___x_845_;
}
}
else
{
size_t v___x_846_; size_t v___x_847_; lean_object* v___x_848_; 
v___x_846_ = lean_usize_of_nat(v_start_836_);
v___x_847_ = lean_usize_of_nat(v_stop_837_);
v___x_848_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0_spec__0(v_path_834_, v_as_835_, v___x_846_, v___x_847_, v___x_838_);
return v___x_848_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0___boxed(lean_object* v_path_849_, lean_object* v_as_850_, lean_object* v_start_851_, lean_object* v_stop_852_){
_start:
{
lean_object* v_res_853_; 
v_res_853_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0(v_path_849_, v_as_850_, v_start_851_, v_stop_852_);
lean_dec(v_stop_852_);
lean_dec(v_start_851_);
lean_dec_ref(v_as_850_);
lean_dec_ref(v_path_849_);
return v_res_853_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(lean_object* v_backend_854_, lean_object* v_m_855_, lean_object* v_output_856_){
_start:
{
lean_object* v_path_857_; lean_object* v_path_858_; lean_object* v___x_859_; lean_object* v___x_860_; lean_object* v___x_861_; lean_object* v___x_862_; lean_object* v___x_863_; lean_object* v___x_864_; lean_object* v___x_865_; 
v_path_857_ = lean_ctor_get(v_m_855_, 1);
lean_inc_ref(v_path_857_);
lean_dec_ref(v_m_855_);
v_path_858_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_854_, v_path_857_);
v___x_859_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_860_ = lean_unsigned_to_nat(0u);
v___x_861_ = lean_box(0);
v___x_862_ = l_String_splitOnAux(v_output_856_, v___x_859_, v___x_860_, v___x_860_, v___x_860_, v___x_861_);
v___x_863_ = lean_array_mk(v___x_862_);
v___x_864_ = lean_array_get_size(v___x_863_);
v___x_865_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors_spec__0(v_path_858_, v___x_863_, v___x_860_, v___x_864_);
lean_dec_ref(v___x_863_);
lean_dec_ref(v_path_858_);
return v___x_865_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors___boxed(lean_object* v_backend_866_, lean_object* v_m_867_, lean_object* v_output_868_){
_start:
{
lean_object* v_res_869_; 
v_res_869_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(v_backend_866_, v_m_867_, v_output_868_);
lean_dec_ref(v_output_868_);
return v_res_869_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0(lean_object* v_x_871_){
_start:
{
if (lean_obj_tag(v_x_871_) == 0)
{
lean_object* v___x_872_; 
v___x_872_ = lean_box(0);
return v___x_872_;
}
else
{
lean_object* v_head_873_; lean_object* v_tail_874_; lean_object* v___x_875_; lean_object* v___x_876_; lean_object* v___x_877_; lean_object* v___x_878_; lean_object* v___x_879_; lean_object* v___x_880_; uint8_t v___x_881_; 
v_head_873_ = lean_ctor_get(v_x_871_, 0);
v_tail_874_ = lean_ctor_get(v_x_871_, 1);
v___x_875_ = lean_unsigned_to_nat(1u);
v___x_876_ = ((lean_object*)(lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___closed__0));
v___x_877_ = lean_unsigned_to_nat(0u);
v___x_878_ = lean_box(0);
v___x_879_ = l_String_splitOnAux(v_head_873_, v___x_876_, v___x_877_, v___x_877_, v___x_877_, v___x_878_);
v___x_880_ = l_List_lengthTR___redArg(v___x_879_);
lean_dec(v___x_879_);
v___x_881_ = lean_nat_dec_lt(v___x_875_, v___x_880_);
lean_dec(v___x_880_);
if (v___x_881_ == 0)
{
v_x_871_ = v_tail_874_;
goto _start;
}
else
{
lean_object* v___x_883_; 
lean_inc(v_head_873_);
v___x_883_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_883_, 0, v_head_873_);
return v___x_883_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0___boxed(lean_object* v_x_884_){
_start:
{
lean_object* v_res_885_; 
v_res_885_ = lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0(v_x_884_);
lean_dec(v_x_884_);
return v_res_885_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(lean_object* v_backend_889_, lean_object* v_m_890_, lean_object* v_output_891_){
_start:
{
lean_object* v___x_892_; lean_object* v___x_893_; lean_object* v___x_894_; uint8_t v___x_895_; 
v___x_892_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(v_backend_889_, v_m_890_, v_output_891_);
v___x_893_ = lean_unsigned_to_nat(0u);
v___x_894_ = lean_array_get_size(v___x_892_);
v___x_895_ = lean_nat_dec_lt(v___x_893_, v___x_894_);
if (v___x_895_ == 0)
{
lean_object* v___x_896_; lean_object* v___x_897_; lean_object* v___x_898_; lean_object* v_line_899_; lean_object* v___x_900_; lean_object* v___y_902_; 
lean_dec_ref(v___x_892_);
v___x_896_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_897_ = lean_box(0);
v___x_898_ = l_String_splitOnAux(v_output_891_, v___x_896_, v___x_893_, v___x_893_, v___x_893_, v___x_897_);
v_line_899_ = lp_leanfran_x2dcpp_List_find_x3f___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason_spec__0(v___x_898_);
lean_dec(v___x_898_);
v___x_900_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__0));
if (lean_obj_tag(v_line_899_) == 0)
{
lean_object* v___x_905_; 
v___x_905_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__1));
v___y_902_ = v___x_905_;
goto v___jp_901_;
}
else
{
lean_object* v_val_906_; 
v_val_906_ = lean_ctor_get(v_line_899_, 0);
lean_inc(v_val_906_);
lean_dec_ref_known(v_line_899_, 1);
v___y_902_ = v_val_906_;
goto v___jp_901_;
}
v___jp_901_:
{
lean_object* v___x_903_; lean_object* v___x_904_; 
v___x_903_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_firstLine(v___y_902_);
lean_dec_ref(v___y_902_);
v___x_904_ = lean_string_append(v___x_900_, v___x_903_);
lean_dec_ref(v___x_903_);
return v___x_904_;
}
}
else
{
lean_object* v___x_907_; lean_object* v_text_908_; lean_object* v___x_909_; lean_object* v___x_910_; 
v___x_907_ = lean_array_fget(v___x_892_, v___x_893_);
lean_dec_ref(v___x_892_);
v_text_908_ = lean_ctor_get(v___x_907_, 4);
lean_inc_ref(v_text_908_);
lean_dec(v___x_907_);
v___x_909_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__2));
v___x_910_ = lean_string_append(v___x_909_, v_text_908_);
lean_dec_ref(v_text_908_);
return v___x_910_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___boxed(lean_object* v_backend_911_, lean_object* v_m_912_, lean_object* v_output_913_){
_start:
{
lean_object* v_res_914_; 
v_res_914_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(v_backend_911_, v_m_912_, v_output_913_);
lean_dec_ref(v_output_913_);
return v_res_914_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1(void){
_start:
{
lean_object* v___x_916_; lean_object* v___x_917_; 
v___x_916_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__0));
v___x_917_ = lean_string_utf8_byte_size(v___x_916_);
return v___x_917_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2(void){
_start:
{
lean_object* v___x_918_; lean_object* v___x_919_; uint8_t v___x_920_; 
v___x_918_ = lean_unsigned_to_nat(0u);
v___x_919_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1);
v___x_920_ = lean_nat_dec_eq(v___x_919_, v___x_918_);
return v___x_920_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3(void){
_start:
{
lean_object* v___x_921_; lean_object* v___x_922_; lean_object* v___x_923_; lean_object* v___x_924_; 
v___x_921_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__1);
v___x_922_ = lean_unsigned_to_nat(0u);
v___x_923_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__0));
v___x_924_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_924_, 0, v___x_923_);
lean_ctor_set(v___x_924_, 1, v___x_922_);
lean_ctor_set(v___x_924_, 2, v___x_921_);
return v___x_924_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4(void){
_start:
{
lean_object* v___x_925_; lean_object* v___x_926_; 
v___x_925_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3);
v___x_926_ = l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(v___x_925_);
return v___x_926_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5(void){
_start:
{
lean_object* v___x_927_; lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; 
v___x_927_ = lean_unsigned_to_nat(0u);
v___x_928_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__4);
v___x_929_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__3);
v___x_930_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v___x_930_, 0, v___x_929_);
lean_ctor_set(v___x_930_, 1, v___x_928_);
lean_ctor_set(v___x_930_, 2, v___x_927_);
lean_ctor_set(v___x_930_, 3, v___x_927_);
return v___x_930_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(lean_object* v_s_931_, lean_object* v_replacement_932_){
_start:
{
lean_object* v___x_933_; uint8_t v___x_934_; 
v___x_933_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_934_ = lean_uint8_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__2);
if (v___x_934_ == 0)
{
lean_object* v___x_935_; lean_object* v___x_936_; 
v___x_935_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___closed__5);
v___x_936_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_931_, v_replacement_932_, v___x_935_, v___x_933_);
return v___x_936_;
}
else
{
lean_object* v___x_937_; lean_object* v___x_938_; 
v___x_937_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1));
v___x_938_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_931_, v_replacement_932_, v___x_937_, v___x_933_);
return v___x_938_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg___boxed(lean_object* v_s_939_, lean_object* v_replacement_940_){
_start:
{
lean_object* v_res_941_; 
v_res_941_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(v_s_939_, v_replacement_940_);
lean_dec_ref(v_replacement_940_);
return v_res_941_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1(void){
_start:
{
lean_object* v___x_943_; lean_object* v___x_944_; 
v___x_943_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__0));
v___x_944_ = lean_string_utf8_byte_size(v___x_943_);
return v___x_944_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_945_; lean_object* v___x_946_; uint8_t v___x_947_; 
v___x_945_ = lean_unsigned_to_nat(0u);
v___x_946_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1);
v___x_947_ = lean_nat_dec_eq(v___x_946_, v___x_945_);
return v___x_947_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3(void){
_start:
{
lean_object* v___x_948_; lean_object* v___x_949_; lean_object* v___x_950_; lean_object* v___x_951_; 
v___x_948_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__1);
v___x_949_ = lean_unsigned_to_nat(0u);
v___x_950_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__0));
v___x_951_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_951_, 0, v___x_950_);
lean_ctor_set(v___x_951_, 1, v___x_949_);
lean_ctor_set(v___x_951_, 2, v___x_948_);
return v___x_951_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4(void){
_start:
{
lean_object* v___x_952_; lean_object* v___x_953_; 
v___x_952_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3);
v___x_953_ = l_String_Slice_Pattern_ForwardSliceSearcher_buildTable(v___x_952_);
return v___x_953_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5(void){
_start:
{
lean_object* v___x_954_; lean_object* v___x_955_; lean_object* v___x_956_; lean_object* v___x_957_; 
v___x_954_ = lean_unsigned_to_nat(0u);
v___x_955_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__4);
v___x_956_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__3);
v___x_957_ = lean_alloc_ctor(2, 4, 0);
lean_ctor_set(v___x_957_, 0, v___x_956_);
lean_ctor_set(v___x_957_, 1, v___x_955_);
lean_ctor_set(v___x_957_, 2, v___x_954_);
lean_ctor_set(v___x_957_, 3, v___x_954_);
return v___x_957_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(lean_object* v_s_958_, lean_object* v_replacement_959_){
_start:
{
lean_object* v___x_960_; uint8_t v___x_961_; 
v___x_960_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_961_ = lean_uint8_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__2);
if (v___x_961_ == 0)
{
lean_object* v___x_962_; lean_object* v___x_963_; 
v___x_962_ = lean_obj_once(&lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5, &lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5_once, _init_lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___closed__5);
v___x_963_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_958_, v_replacement_959_, v___x_962_, v___x_960_);
return v___x_963_;
}
else
{
lean_object* v___x_964_; lean_object* v___x_965_; 
v___x_964_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__1));
v___x_965_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__0_spec__0___redArg(v_s_958_, v_replacement_959_, v___x_964_, v___x_960_);
return v___x_965_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg___boxed(lean_object* v_s_966_, lean_object* v_replacement_967_){
_start:
{
lean_object* v_res_968_; 
v_res_968_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(v_s_966_, v_replacement_967_);
lean_dec_ref(v_replacement_967_);
return v_res_968_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(lean_object* v_s_969_){
_start:
{
lean_object* v___x_970_; lean_object* v___x_971_; lean_object* v___x_972_; lean_object* v___x_973_; lean_object* v___x_974_; lean_object* v___x_975_; lean_object* v___x_976_; lean_object* v___x_977_; 
v___x_970_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_971_ = lean_unsigned_to_nat(0u);
v___x_972_ = lean_string_utf8_byte_size(v_s_969_);
v___x_973_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_973_, 0, v_s_969_);
lean_ctor_set(v___x_973_, 1, v___x_971_);
lean_ctor_set(v___x_973_, 2, v___x_972_);
v___x_974_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(v___x_973_, v___x_970_);
v___x_975_ = lean_string_utf8_byte_size(v___x_974_);
v___x_976_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_976_, 0, v___x_974_);
lean_ctor_set(v___x_976_, 1, v___x_971_);
lean_ctor_set(v___x_976_, 2, v___x_975_);
v___x_977_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(v___x_976_, v___x_970_);
return v___x_977_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0(lean_object* v_s_978_, lean_object* v_pattern_979_, lean_object* v_replacement_980_){
_start:
{
lean_object* v___x_981_; 
v___x_981_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___redArg(v_s_978_, v_replacement_980_);
return v___x_981_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0___boxed(lean_object* v_s_982_, lean_object* v_pattern_983_, lean_object* v_replacement_984_){
_start:
{
lean_object* v_res_985_; 
v_res_985_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__0(v_s_982_, v_pattern_983_, v_replacement_984_);
lean_dec_ref(v_replacement_984_);
lean_dec_ref(v_pattern_983_);
return v_res_985_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1(lean_object* v_s_986_, lean_object* v_pattern_987_, lean_object* v_replacement_988_){
_start:
{
lean_object* v___x_989_; 
v___x_989_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___redArg(v_s_986_, v_replacement_988_);
return v___x_989_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1___boxed(lean_object* v_s_990_, lean_object* v_pattern_991_, lean_object* v_replacement_992_){
_start:
{
lean_object* v_res_993_; 
v_res_993_ = lp_leanfran_x2dcpp_String_Slice_replace___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote_spec__1(v_s_990_, v_pattern_991_, v_replacement_992_);
lean_dec_ref(v_replacement_992_);
lean_dec_ref(v_pattern_991_);
return v_res_993_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2(void){
_start:
{
lean_object* v___x_996_; lean_object* v___x_997_; 
v___x_996_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__1));
v___x_997_ = lean_string_utf8_byte_size(v___x_996_);
return v___x_997_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg(lean_object* v_as_x27_999_, lean_object* v_b_1000_){
_start:
{
if (lean_obj_tag(v_as_x27_999_) == 0)
{
return v_b_1000_;
}
else
{
lean_object* v_head_1001_; lean_object* v_tail_1002_; lean_object* v_fst_1003_; lean_object* v_snd_1004_; lean_object* v___x_1006_; uint8_t v_isShared_1007_; uint8_t v_isSharedCheck_1048_; 
v_head_1001_ = lean_ctor_get(v_as_x27_999_, 0);
v_tail_1002_ = lean_ctor_get(v_as_x27_999_, 1);
v_fst_1003_ = lean_ctor_get(v_b_1000_, 0);
v_snd_1004_ = lean_ctor_get(v_b_1000_, 1);
v_isSharedCheck_1048_ = !lean_is_exclusive(v_b_1000_);
if (v_isSharedCheck_1048_ == 0)
{
v___x_1006_ = v_b_1000_;
v_isShared_1007_ = v_isSharedCheck_1048_;
goto v_resetjp_1005_;
}
else
{
lean_inc(v_snd_1004_);
lean_inc(v_fst_1003_);
lean_dec(v_b_1000_);
v___x_1006_ = lean_box(0);
v_isShared_1007_ = v_isSharedCheck_1048_;
goto v_resetjp_1005_;
}
v_resetjp_1005_:
{
lean_object* v___x_1008_; lean_object* v___x_1009_; lean_object* v___x_1010_; lean_object* v___x_1011_; lean_object* v___x_1012_; lean_object* v___x_1013_; uint8_t v_inList_1014_; 
v___x_1008_ = lean_unsigned_to_nat(0u);
v___x_1009_ = lean_string_utf8_byte_size(v_head_1001_);
lean_inc(v_head_1001_);
v___x_1010_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1010_, 0, v_head_1001_);
lean_ctor_set(v___x_1010_, 1, v___x_1008_);
lean_ctor_set(v___x_1010_, 2, v___x_1009_);
v___x_1011_ = l_String_Slice_trimAscii(v___x_1010_);
v___x_1012_ = l_String_Slice_toString(v___x_1011_);
lean_dec_ref(v___x_1011_);
v___x_1013_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__0));
v_inList_1014_ = lean_string_dec_eq(v___x_1012_, v___x_1013_);
if (v_inList_1014_ == 0)
{
uint8_t v___x_1021_; 
v___x_1021_ = lean_unbox(v_snd_1004_);
if (v___x_1021_ == 0)
{
lean_object* v___x_1022_; 
lean_dec_ref(v___x_1012_);
lean_del_object(v___x_1006_);
v___x_1022_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1022_, 0, v_fst_1003_);
lean_ctor_set(v___x_1022_, 1, v_snd_1004_);
v_as_x27_999_ = v_tail_1002_;
v_b_1000_ = v___x_1022_;
goto _start;
}
else
{
lean_object* v___x_1024_; lean_object* v___x_1025_; lean_object* v___x_1026_; uint8_t v___x_1027_; 
v___x_1024_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__1));
v___x_1025_ = lean_string_utf8_byte_size(v___x_1012_);
v___x_1026_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__2);
v___x_1027_ = lean_nat_dec_le(v___x_1026_, v___x_1025_);
if (v___x_1027_ == 0)
{
lean_dec_ref(v___x_1012_);
lean_dec(v_snd_1004_);
goto v___jp_1015_;
}
else
{
uint8_t v___x_1028_; 
v___x_1028_ = lean_string_memcmp(v___x_1012_, v___x_1024_, v___x_1008_, v___x_1008_, v___x_1026_);
if (v___x_1028_ == 0)
{
lean_dec_ref(v___x_1012_);
lean_dec(v_snd_1004_);
goto v___jp_1015_;
}
else
{
lean_object* v___x_1029_; lean_object* v___x_1030_; lean_object* v___x_1031_; lean_object* v___x_1032_; lean_object* v___x_1033_; lean_object* v___x_1034_; lean_object* v___x_1035_; lean_object* v___x_1036_; lean_object* v___x_1037_; lean_object* v___x_1038_; lean_object* v___x_1039_; lean_object* v___x_1040_; lean_object* v___x_1041_; lean_object* v___x_1042_; lean_object* v___x_1043_; 
lean_del_object(v___x_1006_);
v___x_1029_ = ((lean_object*)(lp_leanfran_x2dcpp_String_Slice_replace___at___00Leanfran_Embed_Models_proofOutput_spec__2___redArg___closed__0));
v___x_1030_ = lean_unsigned_to_nat(2u);
lean_inc_ref(v___x_1012_);
v___x_1031_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1031_, 0, v___x_1012_);
lean_ctor_set(v___x_1031_, 1, v___x_1008_);
lean_ctor_set(v___x_1031_, 2, v___x_1025_);
v___x_1032_ = l_String_Slice_Pos_nextn(v___x_1031_, v___x_1008_, v___x_1030_);
lean_dec_ref_known(v___x_1031_, 3);
v___x_1033_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1033_, 0, v___x_1012_);
lean_ctor_set(v___x_1033_, 1, v___x_1032_);
lean_ctor_set(v___x_1033_, 2, v___x_1025_);
v___x_1034_ = l_String_Slice_trimAscii(v___x_1033_);
v___x_1035_ = l_String_Slice_toString(v___x_1034_);
lean_dec_ref(v___x_1034_);
v___x_1036_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___closed__3));
v___x_1037_ = lean_box(0);
v___x_1038_ = l_String_splitOnAux(v___x_1035_, v___x_1036_, v___x_1008_, v___x_1008_, v___x_1008_, v___x_1037_);
lean_dec_ref(v___x_1035_);
v___x_1039_ = l_List_head_x21___redArg(v___x_1029_, v___x_1038_);
lean_dec(v___x_1038_);
v___x_1040_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v___x_1039_);
v___x_1041_ = lean_box(0);
v___x_1042_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_1003_, v___x_1040_, v___x_1041_);
v___x_1043_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1043_, 0, v___x_1042_);
lean_ctor_set(v___x_1043_, 1, v_snd_1004_);
v_as_x27_999_ = v_tail_1002_;
v_b_1000_ = v___x_1043_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_1045_; lean_object* v___x_1046_; 
lean_dec_ref(v___x_1012_);
lean_del_object(v___x_1006_);
lean_dec(v_snd_1004_);
v___x_1045_ = lean_box(v_inList_1014_);
v___x_1046_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1046_, 0, v_fst_1003_);
lean_ctor_set(v___x_1046_, 1, v___x_1045_);
v_as_x27_999_ = v_tail_1002_;
v_b_1000_ = v___x_1046_;
goto _start;
}
v___jp_1015_:
{
lean_object* v___x_1016_; lean_object* v___x_1018_; 
v___x_1016_ = lean_box(v_inList_1014_);
if (v_isShared_1007_ == 0)
{
lean_ctor_set(v___x_1006_, 1, v___x_1016_);
v___x_1018_ = v___x_1006_;
goto v_reusejp_1017_;
}
else
{
lean_object* v_reuseFailAlloc_1020_; 
v_reuseFailAlloc_1020_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1020_, 0, v_fst_1003_);
lean_ctor_set(v_reuseFailAlloc_1020_, 1, v___x_1016_);
v___x_1018_ = v_reuseFailAlloc_1020_;
goto v_reusejp_1017_;
}
v_reusejp_1017_:
{
v_as_x27_999_ = v_tail_1002_;
v_b_1000_ = v___x_1018_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg___boxed(lean_object* v_as_x27_1049_, lean_object* v_b_1050_){
_start:
{
lean_object* v_res_1051_; 
v_res_1051_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg(v_as_x27_1049_, v_b_1050_);
lean_dec(v_as_x27_1049_);
return v_res_1051_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0(void){
_start:
{
uint8_t v_inList_1052_; lean_object* v_out_1053_; lean_object* v___x_1054_; lean_object* v___x_1055_; 
v_inList_1052_ = 0;
v_out_1053_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_1054_ = lean_box(v_inList_1052_);
v___x_1055_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1055_, 0, v_out_1053_);
lean_ctor_set(v___x_1055_, 1, v___x_1054_);
return v___x_1055_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets(lean_object* v_output_1056_){
_start:
{
lean_object* v___x_1057_; lean_object* v___x_1058_; lean_object* v___x_1059_; lean_object* v___x_1060_; lean_object* v___x_1061_; lean_object* v___x_1062_; lean_object* v_fst_1063_; 
v___x_1057_ = lean_unsigned_to_nat(0u);
v___x_1058_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports___closed__0));
v___x_1059_ = lean_box(0);
v___x_1060_ = l_String_splitOnAux(v_output_1056_, v___x_1058_, v___x_1057_, v___x_1057_, v___x_1057_, v___x_1059_);
v___x_1061_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___closed__0);
v___x_1062_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg(v___x_1060_, v___x_1061_);
lean_dec(v___x_1060_);
v_fst_1063_ = lean_ctor_get(v___x_1062_, 0);
lean_inc(v_fst_1063_);
lean_dec_ref(v___x_1062_);
return v_fst_1063_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets___boxed(lean_object* v_output_1064_){
_start:
{
lean_object* v_res_1065_; 
v_res_1065_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets(v_output_1064_);
lean_dec_ref(v_output_1064_);
return v_res_1065_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0(lean_object* v_as_1066_, lean_object* v_as_x27_1067_, lean_object* v_b_1068_, lean_object* v_a_1069_){
_start:
{
lean_object* v___x_1070_; 
v___x_1070_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___redArg(v_as_x27_1067_, v_b_1068_);
return v___x_1070_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0___boxed(lean_object* v_as_1071_, lean_object* v_as_x27_1072_, lean_object* v_b_1073_, lean_object* v_a_1074_){
_start:
{
lean_object* v_res_1075_; 
v_res_1075_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets_spec__0(v_as_1071_, v_as_x27_1072_, v_b_1073_, v_a_1074_);
lean_dec(v_as_x27_1072_);
lean_dec(v_as_1071_);
return v_res_1075_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(lean_object* v_as_1077_){
_start:
{
lean_object* v___f_1078_; lean_object* v___x_1079_; 
v___f_1078_ = ((lean_object*)(lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4___closed__0));
v___x_1079_ = l_List_eraseDupsBy___redArg(v___f_1078_, v_as_1077_);
return v___x_1079_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8(lean_object* v___x_1080_, uint32_t v_fst_1081_, lean_object* v_x_1082_){
_start:
{
if (lean_obj_tag(v_x_1082_) == 0)
{
uint8_t v___x_1083_; 
v___x_1083_ = 0;
return v___x_1083_;
}
else
{
lean_object* v_head_1084_; lean_object* v_tail_1085_; uint8_t v___x_1086_; 
v_head_1084_ = lean_ctor_get(v_x_1082_, 0);
v_tail_1085_ = lean_ctor_get(v_x_1082_, 1);
v___x_1086_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1080_, v_head_1084_);
if (v___x_1086_ == 0)
{
uint8_t v___x_1087_; 
v___x_1087_ = 1;
return v___x_1087_;
}
else
{
uint32_t v___x_1088_; uint8_t v___x_1089_; 
v___x_1088_ = 0;
v___x_1089_ = lean_uint32_dec_eq(v_fst_1081_, v___x_1088_);
if (v___x_1089_ == 0)
{
v_x_1082_ = v_tail_1085_;
goto _start;
}
else
{
return v___x_1089_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8___boxed(lean_object* v___x_1091_, lean_object* v_fst_1092_, lean_object* v_x_1093_){
_start:
{
uint32_t v_fst_12895__boxed_1094_; uint8_t v_res_1095_; lean_object* v_r_1096_; 
v_fst_12895__boxed_1094_ = lean_unbox_uint32(v_fst_1092_);
lean_dec(v_fst_1092_);
v_res_1095_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8(v___x_1091_, v_fst_12895__boxed_1094_, v_x_1093_);
lean_dec(v_x_1093_);
lean_dec_ref(v___x_1091_);
v_r_1096_ = lean_box(v_res_1095_);
return v_r_1096_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0(size_t v_sz_1098_, size_t v_i_1099_, lean_object* v_bs_1100_){
_start:
{
uint8_t v___x_1101_; 
v___x_1101_ = lean_usize_dec_lt(v_i_1099_, v_sz_1098_);
if (v___x_1101_ == 0)
{
return v_bs_1100_;
}
else
{
lean_object* v_v_1102_; lean_object* v_module_1103_; lean_object* v___x_1104_; lean_object* v_bs_x27_1105_; lean_object* v___x_1106_; lean_object* v___x_1107_; size_t v___x_1108_; size_t v___x_1109_; lean_object* v___x_1110_; 
v_v_1102_ = lean_array_uget_borrowed(v_bs_1100_, v_i_1099_);
v_module_1103_ = lean_ctor_get(v_v_1102_, 0);
lean_inc_ref(v_module_1103_);
v___x_1104_ = lean_unsigned_to_nat(0u);
v_bs_x27_1105_ = lean_array_uset(v_bs_1100_, v_i_1099_, v___x_1104_);
v___x_1106_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0));
v___x_1107_ = lean_string_append(v___x_1106_, v_module_1103_);
lean_dec_ref(v_module_1103_);
v___x_1108_ = ((size_t)1ULL);
v___x_1109_ = lean_usize_add(v_i_1099_, v___x_1108_);
v___x_1110_ = lean_array_uset(v_bs_x27_1105_, v_i_1099_, v___x_1107_);
v_i_1099_ = v___x_1109_;
v_bs_1100_ = v___x_1110_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___boxed(lean_object* v_sz_1112_, lean_object* v_i_1113_, lean_object* v_bs_1114_){
_start:
{
size_t v_sz_boxed_1115_; size_t v_i_boxed_1116_; lean_object* v_res_1117_; 
v_sz_boxed_1115_ = lean_unbox_usize(v_sz_1112_);
lean_dec(v_sz_1112_);
v_i_boxed_1116_ = lean_unbox_usize(v_i_1113_);
lean_dec(v_i_1113_);
v_res_1117_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0(v_sz_boxed_1115_, v_i_boxed_1116_, v_bs_1114_);
return v_res_1117_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11(lean_object* v___x_1118_, uint32_t v_fst_1119_, lean_object* v___x_1120_, lean_object* v_as_1121_, size_t v_i_1122_, size_t v_stop_1123_){
_start:
{
uint8_t v___x_1124_; 
v___x_1124_ = lean_usize_dec_eq(v_i_1122_, v_stop_1123_);
if (v___x_1124_ == 0)
{
uint32_t v___x_1125_; uint8_t v___x_1126_; uint8_t v___x_1127_; uint8_t v___y_1129_; lean_object* v___x_1133_; lean_object* v___x_1134_; uint8_t v___x_1135_; 
v___x_1125_ = 0;
v___x_1126_ = lean_uint32_dec_eq(v_fst_1119_, v___x_1125_);
v___x_1127_ = 1;
v___x_1133_ = lean_array_uget_borrowed(v_as_1121_, v_i_1122_);
lean_inc(v___x_1133_);
v___x_1134_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v___x_1133_);
v___x_1135_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1118_, v___x_1134_);
if (v___x_1135_ == 0)
{
lean_dec_ref(v___x_1134_);
v___y_1129_ = v___x_1126_;
goto v___jp_1128_;
}
else
{
uint8_t v___x_1136_; 
v___x_1136_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1120_, v___x_1134_);
lean_dec_ref(v___x_1134_);
if (v___x_1136_ == 0)
{
v___y_1129_ = v___x_1135_;
goto v___jp_1128_;
}
else
{
v___y_1129_ = v___x_1126_;
goto v___jp_1128_;
}
}
v___jp_1128_:
{
if (v___y_1129_ == 0)
{
size_t v___x_1130_; size_t v___x_1131_; 
v___x_1130_ = ((size_t)1ULL);
v___x_1131_ = lean_usize_add(v_i_1122_, v___x_1130_);
v_i_1122_ = v___x_1131_;
goto _start;
}
else
{
return v___x_1127_;
}
}
}
else
{
uint8_t v___x_1137_; 
v___x_1137_ = 0;
return v___x_1137_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11___boxed(lean_object* v___x_1138_, lean_object* v_fst_1139_, lean_object* v___x_1140_, lean_object* v_as_1141_, lean_object* v_i_1142_, lean_object* v_stop_1143_){
_start:
{
uint32_t v_fst_12939__boxed_1144_; size_t v_i_boxed_1145_; size_t v_stop_boxed_1146_; uint8_t v_res_1147_; lean_object* v_r_1148_; 
v_fst_12939__boxed_1144_ = lean_unbox_uint32(v_fst_1139_);
lean_dec(v_fst_1139_);
v_i_boxed_1145_ = lean_unbox_usize(v_i_1142_);
lean_dec(v_i_1142_);
v_stop_boxed_1146_ = lean_unbox_usize(v_stop_1143_);
lean_dec(v_stop_1143_);
v_res_1147_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11(v___x_1138_, v_fst_12939__boxed_1144_, v___x_1140_, v_as_1141_, v_i_boxed_1145_, v_stop_boxed_1146_);
lean_dec_ref(v_as_1141_);
lean_dec_ref(v___x_1140_);
lean_dec_ref(v___x_1138_);
v_r_1148_ = lean_box(v_res_1147_);
return v_r_1148_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12(lean_object* v___x_1152_, lean_object* v_as_1153_, size_t v_sz_1154_, size_t v_i_1155_, lean_object* v_b_1156_){
_start:
{
uint8_t v___x_1157_; 
v___x_1157_ = lean_usize_dec_lt(v_i_1155_, v_sz_1154_);
if (v___x_1157_ == 0)
{
lean_inc_ref(v_b_1156_);
return v_b_1156_;
}
else
{
lean_object* v___x_1158_; lean_object* v_a_1159_; lean_object* v___x_1160_; lean_object* v___x_1161_; 
v___x_1158_ = lean_box(0);
v_a_1159_ = lean_array_uget_borrowed(v_as_1153_, v_i_1155_);
lean_inc(v_a_1159_);
v___x_1160_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_a_1159_);
v___x_1161_ = l_Std_DHashMap_Internal_Raw_u2080_Const_get_x3f___at___00Lean_manualLink_spec__0___redArg(v___x_1152_, v___x_1160_);
lean_dec_ref(v___x_1160_);
if (lean_obj_tag(v___x_1161_) == 1)
{
lean_object* v___x_1162_; lean_object* v___x_1163_; 
v___x_1162_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1162_, 0, v___x_1161_);
v___x_1163_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1163_, 0, v___x_1162_);
lean_ctor_set(v___x_1163_, 1, v___x_1158_);
return v___x_1163_;
}
else
{
lean_object* v___x_1164_; size_t v___x_1165_; size_t v___x_1166_; 
lean_dec(v___x_1161_);
v___x_1164_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0));
v___x_1165_ = ((size_t)1ULL);
v___x_1166_ = lean_usize_add(v_i_1155_, v___x_1165_);
v_i_1155_ = v___x_1166_;
v_b_1156_ = v___x_1164_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___boxed(lean_object* v___x_1168_, lean_object* v_as_1169_, lean_object* v_sz_1170_, lean_object* v_i_1171_, lean_object* v_b_1172_){
_start:
{
size_t v_sz_boxed_1173_; size_t v_i_boxed_1174_; lean_object* v_res_1175_; 
v_sz_boxed_1173_ = lean_unbox_usize(v_sz_1170_);
lean_dec(v_sz_1170_);
v_i_boxed_1174_ = lean_unbox_usize(v_i_1171_);
lean_dec(v_i_1171_);
v_res_1175_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12(v___x_1168_, v_as_1169_, v_sz_boxed_1173_, v_i_boxed_1174_, v_b_1172_);
lean_dec_ref(v_b_1172_);
lean_dec_ref(v_as_1169_);
lean_dec_ref(v___x_1168_);
return v_res_1175_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(lean_object* v_a_1176_, lean_object* v_as_1177_, size_t v_i_1178_, size_t v_stop_1179_, lean_object* v_b_1180_){
_start:
{
lean_object* v___y_1182_; uint8_t v___x_1186_; 
v___x_1186_ = lean_usize_dec_eq(v_i_1178_, v_stop_1179_);
if (v___x_1186_ == 0)
{
lean_object* v___x_1187_; lean_object* v_functions_1188_; lean_object* v___x_1189_; lean_object* v___x_1190_; uint8_t v___x_1191_; 
v___x_1187_ = lean_array_uget_borrowed(v_as_1177_, v_i_1178_);
v_functions_1188_ = lean_ctor_get(v___x_1187_, 1);
v___x_1189_ = lean_array_get_size(v_functions_1188_);
v___x_1190_ = lean_unsigned_to_nat(0u);
v___x_1191_ = lean_nat_dec_eq(v___x_1189_, v___x_1190_);
if (v___x_1191_ == 0)
{
uint8_t v___x_1192_; 
v___x_1192_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v_functions_1188_, v_a_1176_);
if (v___x_1192_ == 0)
{
v___y_1182_ = v_b_1180_;
goto v___jp_1181_;
}
else
{
lean_object* v___x_1193_; 
lean_inc(v___x_1187_);
v___x_1193_ = lean_array_push(v_b_1180_, v___x_1187_);
v___y_1182_ = v___x_1193_;
goto v___jp_1181_;
}
}
else
{
lean_object* v___x_1194_; 
lean_inc(v___x_1187_);
v___x_1194_ = lean_array_push(v_b_1180_, v___x_1187_);
v___y_1182_ = v___x_1194_;
goto v___jp_1181_;
}
}
else
{
return v_b_1180_;
}
v___jp_1181_:
{
size_t v___x_1183_; size_t v___x_1184_; 
v___x_1183_ = ((size_t)1ULL);
v___x_1184_ = lean_usize_add(v_i_1178_, v___x_1183_);
v_i_1178_ = v___x_1184_;
v_b_1180_ = v___y_1182_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3___boxed(lean_object* v_a_1195_, lean_object* v_as_1196_, lean_object* v_i_1197_, lean_object* v_stop_1198_, lean_object* v_b_1199_){
_start:
{
size_t v_i_boxed_1200_; size_t v_stop_boxed_1201_; lean_object* v_res_1202_; 
v_i_boxed_1200_ = lean_unbox_usize(v_i_1197_);
lean_dec(v_i_1197_);
v_stop_boxed_1201_ = lean_unbox_usize(v_stop_1198_);
lean_dec(v_stop_1198_);
v_res_1202_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(v_a_1195_, v_as_1196_, v_i_boxed_1200_, v_stop_boxed_1201_, v_b_1199_);
lean_dec_ref(v_as_1196_);
lean_dec_ref(v_a_1195_);
return v_res_1202_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0(void){
_start:
{
lean_object* v___x_1203_; lean_object* v___x_1204_; lean_object* v___x_1205_; lean_object* v___x_1206_; 
v___x_1203_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake___closed__6));
v___x_1204_ = lean_unsigned_to_nat(2u);
v___x_1205_ = lean_mk_empty_array_with_capacity(v___x_1204_);
v___x_1206_ = lean_array_push(v___x_1205_, v___x_1203_);
return v___x_1206_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(lean_object* v___x_1207_, lean_object* v___x_1208_, lean_object* v_backend_1209_, lean_object* v_ctx_1210_, uint32_t v_fst_1211_, lean_object* v_snd_1212_, lean_object* v_as_x27_1213_, lean_object* v_b_1214_){
_start:
{
if (lean_obj_tag(v_as_x27_1213_) == 0)
{
lean_object* v___x_1216_; 
lean_dec_ref(v_snd_1212_);
lean_dec_ref(v_ctx_1210_);
lean_dec_ref(v_backend_1209_);
lean_dec_ref(v___x_1207_);
v___x_1216_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1216_, 0, v_b_1214_);
return v___x_1216_;
}
else
{
lean_object* v_snd_1217_; lean_object* v_fst_1218_; lean_object* v___x_1220_; uint8_t v_isShared_1221_; uint8_t v_isSharedCheck_1324_; 
v_snd_1217_ = lean_ctor_get(v_b_1214_, 1);
v_fst_1218_ = lean_ctor_get(v_b_1214_, 0);
v_isSharedCheck_1324_ = !lean_is_exclusive(v_b_1214_);
if (v_isSharedCheck_1324_ == 0)
{
v___x_1220_ = v_b_1214_;
v_isShared_1221_ = v_isSharedCheck_1324_;
goto v_resetjp_1219_;
}
else
{
lean_inc(v_snd_1217_);
lean_inc(v_fst_1218_);
lean_dec(v_b_1214_);
v___x_1220_ = lean_box(0);
v_isShared_1221_ = v_isSharedCheck_1324_;
goto v_resetjp_1219_;
}
v_resetjp_1219_:
{
lean_object* v_head_1222_; lean_object* v_tail_1223_; lean_object* v_fst_1224_; lean_object* v_snd_1225_; lean_object* v___x_1227_; uint8_t v_isShared_1228_; uint8_t v_isSharedCheck_1323_; 
v_head_1222_ = lean_ctor_get(v_as_x27_1213_, 0);
v_tail_1223_ = lean_ctor_get(v_as_x27_1213_, 1);
v_fst_1224_ = lean_ctor_get(v_snd_1217_, 0);
v_snd_1225_ = lean_ctor_get(v_snd_1217_, 1);
v_isSharedCheck_1323_ = !lean_is_exclusive(v_snd_1217_);
if (v_isSharedCheck_1323_ == 0)
{
v___x_1227_ = v_snd_1217_;
v_isShared_1228_ = v_isSharedCheck_1323_;
goto v_resetjp_1226_;
}
else
{
lean_inc(v_snd_1225_);
lean_inc(v_fst_1224_);
lean_dec(v_snd_1217_);
v___x_1227_ = lean_box(0);
v_isShared_1228_ = v_isSharedCheck_1323_;
goto v_resetjp_1226_;
}
v_resetjp_1226_:
{
lean_object* v_modules_1229_; lean_object* v_rejected_1230_; uint8_t v___x_1231_; 
v_modules_1229_ = lean_ctor_get(v_fst_1218_, 0);
v_rejected_1230_ = lean_ctor_get(v_fst_1218_, 1);
v___x_1231_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_1230_, v_head_1222_);
if (v___x_1231_ == 0)
{
lean_object* v_module_1232_; lean_object* v_path_1233_; lean_object* v_text_1234_; lean_object* v_tail_1235_; lean_object* v_functions_1236_; uint32_t v___x_1237_; uint8_t v___x_1238_; lean_object* v___y_1240_; uint32_t v_fst_1241_; lean_object* v_snd_1242_; lean_object* v___x_1271_; lean_object* v___x_1272_; lean_object* v___y_1274_; lean_object* v___x_1307_; uint8_t v___x_1308_; 
v_module_1232_ = lean_ctor_get(v___x_1207_, 0);
v_path_1233_ = lean_ctor_get(v___x_1207_, 1);
v_text_1234_ = lean_ctor_get(v___x_1207_, 2);
v_tail_1235_ = lean_ctor_get(v___x_1207_, 4);
v_functions_1236_ = lean_ctor_get(v___x_1207_, 5);
v___x_1237_ = 0;
v___x_1238_ = 1;
v___x_1271_ = lean_unsigned_to_nat(0u);
v___x_1272_ = lean_array_get_size(v___x_1208_);
v___x_1307_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0));
v___x_1308_ = lean_nat_dec_lt(v___x_1271_, v___x_1272_);
if (v___x_1308_ == 0)
{
v___y_1274_ = v___x_1307_;
goto v___jp_1273_;
}
else
{
uint8_t v___x_1309_; 
v___x_1309_ = lean_nat_dec_le(v___x_1272_, v___x_1272_);
if (v___x_1309_ == 0)
{
if (v___x_1308_ == 0)
{
v___y_1274_ = v___x_1307_;
goto v___jp_1273_;
}
else
{
size_t v___x_1310_; size_t v___x_1311_; lean_object* v___x_1312_; 
v___x_1310_ = ((size_t)0ULL);
v___x_1311_ = lean_usize_of_nat(v___x_1272_);
v___x_1312_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(v_head_1222_, v___x_1208_, v___x_1310_, v___x_1311_, v___x_1307_);
v___y_1274_ = v___x_1312_;
goto v___jp_1273_;
}
}
else
{
size_t v___x_1313_; size_t v___x_1314_; lean_object* v___x_1315_; 
v___x_1313_ = ((size_t)0ULL);
v___x_1314_ = lean_usize_of_nat(v___x_1272_);
v___x_1315_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(v_head_1222_, v___x_1208_, v___x_1313_, v___x_1314_, v___x_1307_);
v___y_1274_ = v___x_1315_;
goto v___jp_1273_;
}
}
v___jp_1239_:
{
uint8_t v___x_1243_; 
v___x_1243_ = lean_uint32_dec_eq(v_fst_1241_, v___x_1237_);
if (v___x_1243_ == 0)
{
lean_object* v___x_1245_; uint8_t v_isShared_1246_; uint8_t v_isSharedCheck_1260_; 
lean_inc_ref(v_rejected_1230_);
lean_inc_ref(v_modules_1229_);
lean_dec(v_fst_1224_);
v_isSharedCheck_1260_ = !lean_is_exclusive(v_fst_1218_);
if (v_isSharedCheck_1260_ == 0)
{
lean_object* v_unused_1261_; lean_object* v_unused_1262_; 
v_unused_1261_ = lean_ctor_get(v_fst_1218_, 1);
lean_dec(v_unused_1261_);
v_unused_1262_ = lean_ctor_get(v_fst_1218_, 0);
lean_dec(v_unused_1262_);
v___x_1245_ = v_fst_1218_;
v_isShared_1246_ = v_isSharedCheck_1260_;
goto v_resetjp_1244_;
}
else
{
lean_dec(v_fst_1218_);
v___x_1245_ = lean_box(0);
v_isShared_1246_ = v_isSharedCheck_1260_;
goto v_resetjp_1244_;
}
v_resetjp_1244_:
{
lean_object* v___x_1247_; lean_object* v___x_1248_; lean_object* v___x_1250_; 
lean_inc_ref(v_backend_1209_);
v___x_1247_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(v_backend_1209_, v___y_1240_, v_snd_1242_);
lean_dec_ref(v_snd_1242_);
lean_inc(v_head_1222_);
v___x_1248_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_rejected_1230_, v_head_1222_, v___x_1247_);
if (v_isShared_1246_ == 0)
{
lean_ctor_set(v___x_1245_, 1, v___x_1248_);
v___x_1250_ = v___x_1245_;
goto v_reusejp_1249_;
}
else
{
lean_object* v_reuseFailAlloc_1259_; 
v_reuseFailAlloc_1259_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1259_, 0, v_modules_1229_);
lean_ctor_set(v_reuseFailAlloc_1259_, 1, v___x_1248_);
v___x_1250_ = v_reuseFailAlloc_1259_;
goto v_reusejp_1249_;
}
v_reusejp_1249_:
{
lean_object* v___x_1251_; lean_object* v___x_1253_; 
v___x_1251_ = lean_box(v___x_1238_);
if (v_isShared_1228_ == 0)
{
lean_ctor_set(v___x_1227_, 0, v___x_1251_);
v___x_1253_ = v___x_1227_;
goto v_reusejp_1252_;
}
else
{
lean_object* v_reuseFailAlloc_1258_; 
v_reuseFailAlloc_1258_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1258_, 0, v___x_1251_);
lean_ctor_set(v_reuseFailAlloc_1258_, 1, v_snd_1225_);
v___x_1253_ = v_reuseFailAlloc_1258_;
goto v_reusejp_1252_;
}
v_reusejp_1252_:
{
lean_object* v___x_1255_; 
if (v_isShared_1221_ == 0)
{
lean_ctor_set(v___x_1220_, 1, v___x_1253_);
lean_ctor_set(v___x_1220_, 0, v___x_1250_);
v___x_1255_ = v___x_1220_;
goto v_reusejp_1254_;
}
else
{
lean_object* v_reuseFailAlloc_1257_; 
v_reuseFailAlloc_1257_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1257_, 0, v___x_1250_);
lean_ctor_set(v_reuseFailAlloc_1257_, 1, v___x_1253_);
v___x_1255_ = v_reuseFailAlloc_1257_;
goto v_reusejp_1254_;
}
v_reusejp_1254_:
{
v_as_x27_1213_ = v_tail_1223_;
v_b_1214_ = v___x_1255_;
goto _start;
}
}
}
}
}
else
{
lean_object* v___x_1263_; lean_object* v___x_1265_; 
lean_dec_ref(v_snd_1242_);
lean_dec_ref(v___y_1240_);
lean_dec(v_snd_1225_);
v___x_1263_ = lean_box(v___x_1238_);
if (v_isShared_1228_ == 0)
{
lean_ctor_set(v___x_1227_, 1, v___x_1263_);
v___x_1265_ = v___x_1227_;
goto v_reusejp_1264_;
}
else
{
lean_object* v_reuseFailAlloc_1270_; 
v_reuseFailAlloc_1270_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1270_, 0, v_fst_1224_);
lean_ctor_set(v_reuseFailAlloc_1270_, 1, v___x_1263_);
v___x_1265_ = v_reuseFailAlloc_1270_;
goto v_reusejp_1264_;
}
v_reusejp_1264_:
{
lean_object* v___x_1267_; 
if (v_isShared_1221_ == 0)
{
lean_ctor_set(v___x_1220_, 1, v___x_1265_);
v___x_1267_ = v___x_1220_;
goto v_reusejp_1266_;
}
else
{
lean_object* v_reuseFailAlloc_1269_; 
v_reuseFailAlloc_1269_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1269_, 0, v_fst_1218_);
lean_ctor_set(v_reuseFailAlloc_1269_, 1, v___x_1265_);
v___x_1267_ = v_reuseFailAlloc_1269_;
goto v_reusejp_1266_;
}
v_reusejp_1266_:
{
v_as_x27_1213_ = v_tail_1223_;
v_b_1214_ = v___x_1267_;
goto _start;
}
}
}
}
v___jp_1273_:
{
lean_object* v___x_1275_; lean_object* v___x_1276_; uint8_t v___x_1277_; 
lean_inc_ref(v_functions_1236_);
lean_inc_ref(v_tail_1235_);
lean_inc_ref(v___y_1274_);
lean_inc_ref(v_text_1234_);
lean_inc_ref(v_path_1233_);
lean_inc_ref(v_module_1232_);
v___x_1275_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_1275_, 0, v_module_1232_);
lean_ctor_set(v___x_1275_, 1, v_path_1233_);
lean_ctor_set(v___x_1275_, 2, v_text_1234_);
lean_ctor_set(v___x_1275_, 3, v___y_1274_);
lean_ctor_set(v___x_1275_, 4, v_tail_1235_);
lean_ctor_set(v___x_1275_, 5, v_functions_1236_);
v___x_1276_ = lean_array_get_size(v___y_1274_);
lean_dec_ref(v___y_1274_);
v___x_1277_ = lean_nat_dec_eq(v___x_1276_, v___x_1272_);
if (v___x_1277_ == 0)
{
lean_object* v_workspace_1278_; lean_object* v___x_1279_; lean_object* v___x_1280_; lean_object* v___x_1281_; 
v_workspace_1278_ = lean_ctor_get(v_ctx_1210_, 4);
lean_inc_ref(v_path_1233_);
lean_inc_ref(v_workspace_1278_);
v___x_1279_ = l_System_FilePath_join(v_workspace_1278_, v_path_1233_);
lean_inc_ref(v___x_1275_);
v___x_1280_ = lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(v___x_1275_);
v___x_1281_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1279_, v___x_1280_);
if (lean_obj_tag(v___x_1281_) == 0)
{
lean_object* v___x_1282_; lean_object* v___x_1283_; lean_object* v___x_1284_; lean_object* v___x_1285_; lean_object* v___x_1286_; 
lean_dec_ref_known(v___x_1281_, 1);
v___x_1282_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0));
v___x_1283_ = lean_string_append(v___x_1282_, v_module_1232_);
v___x_1284_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0);
v___x_1285_ = lean_array_push(v___x_1284_, v___x_1283_);
lean_inc_ref(v_ctx_1210_);
v___x_1286_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1210_, v___x_1285_);
lean_dec_ref(v___x_1285_);
if (lean_obj_tag(v___x_1286_) == 0)
{
lean_object* v_a_1287_; lean_object* v_fst_1288_; lean_object* v_snd_1289_; uint32_t v___x_1290_; 
v_a_1287_ = lean_ctor_get(v___x_1286_, 0);
lean_inc(v_a_1287_);
lean_dec_ref_known(v___x_1286_, 1);
v_fst_1288_ = lean_ctor_get(v_a_1287_, 0);
lean_inc(v_fst_1288_);
v_snd_1289_ = lean_ctor_get(v_a_1287_, 1);
lean_inc(v_snd_1289_);
lean_dec(v_a_1287_);
v___x_1290_ = lean_unbox_uint32(v_fst_1288_);
lean_dec(v_fst_1288_);
v___y_1240_ = v___x_1275_;
v_fst_1241_ = v___x_1290_;
v_snd_1242_ = v_snd_1289_;
goto v___jp_1239_;
}
else
{
lean_object* v_a_1291_; lean_object* v___x_1293_; uint8_t v_isShared_1294_; uint8_t v_isSharedCheck_1298_; 
lean_dec_ref_known(v___x_1275_, 6);
lean_del_object(v___x_1227_);
lean_dec(v_snd_1225_);
lean_dec(v_fst_1224_);
lean_del_object(v___x_1220_);
lean_dec(v_fst_1218_);
lean_dec_ref(v_snd_1212_);
lean_dec_ref(v_ctx_1210_);
lean_dec_ref(v_backend_1209_);
lean_dec_ref(v___x_1207_);
v_a_1291_ = lean_ctor_get(v___x_1286_, 0);
v_isSharedCheck_1298_ = !lean_is_exclusive(v___x_1286_);
if (v_isSharedCheck_1298_ == 0)
{
v___x_1293_ = v___x_1286_;
v_isShared_1294_ = v_isSharedCheck_1298_;
goto v_resetjp_1292_;
}
else
{
lean_inc(v_a_1291_);
lean_dec(v___x_1286_);
v___x_1293_ = lean_box(0);
v_isShared_1294_ = v_isSharedCheck_1298_;
goto v_resetjp_1292_;
}
v_resetjp_1292_:
{
lean_object* v___x_1296_; 
if (v_isShared_1294_ == 0)
{
v___x_1296_ = v___x_1293_;
goto v_reusejp_1295_;
}
else
{
lean_object* v_reuseFailAlloc_1297_; 
v_reuseFailAlloc_1297_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1297_, 0, v_a_1291_);
v___x_1296_ = v_reuseFailAlloc_1297_;
goto v_reusejp_1295_;
}
v_reusejp_1295_:
{
return v___x_1296_;
}
}
}
}
else
{
lean_object* v_a_1299_; lean_object* v___x_1301_; uint8_t v_isShared_1302_; uint8_t v_isSharedCheck_1306_; 
lean_dec_ref_known(v___x_1275_, 6);
lean_del_object(v___x_1227_);
lean_dec(v_snd_1225_);
lean_dec(v_fst_1224_);
lean_del_object(v___x_1220_);
lean_dec(v_fst_1218_);
lean_dec_ref(v_snd_1212_);
lean_dec_ref(v_ctx_1210_);
lean_dec_ref(v_backend_1209_);
lean_dec_ref(v___x_1207_);
v_a_1299_ = lean_ctor_get(v___x_1281_, 0);
v_isSharedCheck_1306_ = !lean_is_exclusive(v___x_1281_);
if (v_isSharedCheck_1306_ == 0)
{
v___x_1301_ = v___x_1281_;
v_isShared_1302_ = v_isSharedCheck_1306_;
goto v_resetjp_1300_;
}
else
{
lean_inc(v_a_1299_);
lean_dec(v___x_1281_);
v___x_1301_ = lean_box(0);
v_isShared_1302_ = v_isSharedCheck_1306_;
goto v_resetjp_1300_;
}
v_resetjp_1300_:
{
lean_object* v___x_1304_; 
if (v_isShared_1302_ == 0)
{
v___x_1304_ = v___x_1301_;
goto v_reusejp_1303_;
}
else
{
lean_object* v_reuseFailAlloc_1305_; 
v_reuseFailAlloc_1305_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1305_, 0, v_a_1299_);
v___x_1304_ = v_reuseFailAlloc_1305_;
goto v_reusejp_1303_;
}
v_reusejp_1303_:
{
return v___x_1304_;
}
}
}
}
else
{
lean_inc_ref(v_snd_1212_);
v___y_1240_ = v___x_1275_;
v_fst_1241_ = v_fst_1211_;
v_snd_1242_ = v_snd_1212_;
goto v___jp_1239_;
}
}
}
else
{
lean_object* v___x_1317_; 
if (v_isShared_1228_ == 0)
{
v___x_1317_ = v___x_1227_;
goto v_reusejp_1316_;
}
else
{
lean_object* v_reuseFailAlloc_1322_; 
v_reuseFailAlloc_1322_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1322_, 0, v_fst_1224_);
lean_ctor_set(v_reuseFailAlloc_1322_, 1, v_snd_1225_);
v___x_1317_ = v_reuseFailAlloc_1322_;
goto v_reusejp_1316_;
}
v_reusejp_1316_:
{
lean_object* v___x_1319_; 
if (v_isShared_1221_ == 0)
{
lean_ctor_set(v___x_1220_, 1, v___x_1317_);
v___x_1319_ = v___x_1220_;
goto v_reusejp_1318_;
}
else
{
lean_object* v_reuseFailAlloc_1321_; 
v_reuseFailAlloc_1321_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1321_, 0, v_fst_1218_);
lean_ctor_set(v_reuseFailAlloc_1321_, 1, v___x_1317_);
v___x_1319_ = v_reuseFailAlloc_1321_;
goto v_reusejp_1318_;
}
v_reusejp_1318_:
{
v_as_x27_1213_ = v_tail_1223_;
v_b_1214_ = v___x_1319_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___boxed(lean_object* v___x_1325_, lean_object* v___x_1326_, lean_object* v_backend_1327_, lean_object* v_ctx_1328_, lean_object* v_fst_1329_, lean_object* v_snd_1330_, lean_object* v_as_x27_1331_, lean_object* v_b_1332_, lean_object* v___y_1333_){
_start:
{
uint32_t v_fst_13048__boxed_1334_; lean_object* v_res_1335_; 
v_fst_13048__boxed_1334_ = lean_unbox_uint32(v_fst_1329_);
lean_dec(v_fst_1329_);
v_res_1335_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(v___x_1325_, v___x_1326_, v_backend_1327_, v_ctx_1328_, v_fst_13048__boxed_1334_, v_snd_1330_, v_as_x27_1331_, v_b_1332_);
lean_dec(v_as_x27_1331_);
lean_dec_ref(v___x_1326_);
return v_res_1335_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(lean_object* v___x_1336_, lean_object* v___x_1337_, lean_object* v_backend_1338_, lean_object* v_ctx_1339_, uint32_t v_fst_1340_, lean_object* v_snd_1341_, lean_object* v_as_1342_, lean_object* v_as_x27_1343_, lean_object* v_b_1344_){
_start:
{
if (lean_obj_tag(v_as_x27_1343_) == 0)
{
lean_object* v___x_1346_; 
lean_dec_ref(v_snd_1341_);
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v_backend_1338_);
lean_dec_ref(v___x_1336_);
v___x_1346_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1346_, 0, v_b_1344_);
return v___x_1346_;
}
else
{
lean_object* v_snd_1347_; lean_object* v_fst_1348_; lean_object* v___x_1350_; uint8_t v_isShared_1351_; uint8_t v_isSharedCheck_1456_; 
v_snd_1347_ = lean_ctor_get(v_b_1344_, 1);
v_fst_1348_ = lean_ctor_get(v_b_1344_, 0);
v_isSharedCheck_1456_ = !lean_is_exclusive(v_b_1344_);
if (v_isSharedCheck_1456_ == 0)
{
v___x_1350_ = v_b_1344_;
v_isShared_1351_ = v_isSharedCheck_1456_;
goto v_resetjp_1349_;
}
else
{
lean_inc(v_snd_1347_);
lean_inc(v_fst_1348_);
lean_dec(v_b_1344_);
v___x_1350_ = lean_box(0);
v_isShared_1351_ = v_isSharedCheck_1456_;
goto v_resetjp_1349_;
}
v_resetjp_1349_:
{
lean_object* v_head_1352_; lean_object* v_tail_1353_; lean_object* v_fst_1354_; lean_object* v_snd_1355_; lean_object* v___x_1357_; uint8_t v_isShared_1358_; uint8_t v_isSharedCheck_1455_; 
v_head_1352_ = lean_ctor_get(v_as_x27_1343_, 0);
v_tail_1353_ = lean_ctor_get(v_as_x27_1343_, 1);
v_fst_1354_ = lean_ctor_get(v_snd_1347_, 0);
v_snd_1355_ = lean_ctor_get(v_snd_1347_, 1);
v_isSharedCheck_1455_ = !lean_is_exclusive(v_snd_1347_);
if (v_isSharedCheck_1455_ == 0)
{
v___x_1357_ = v_snd_1347_;
v_isShared_1358_ = v_isSharedCheck_1455_;
goto v_resetjp_1356_;
}
else
{
lean_inc(v_snd_1355_);
lean_inc(v_fst_1354_);
lean_dec(v_snd_1347_);
v___x_1357_ = lean_box(0);
v_isShared_1358_ = v_isSharedCheck_1455_;
goto v_resetjp_1356_;
}
v_resetjp_1356_:
{
lean_object* v_modules_1359_; lean_object* v_rejected_1360_; uint8_t v___x_1361_; 
v_modules_1359_ = lean_ctor_get(v_fst_1348_, 0);
v_rejected_1360_ = lean_ctor_get(v_fst_1348_, 1);
v___x_1361_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_1360_, v_head_1352_);
if (v___x_1361_ == 0)
{
lean_object* v_module_1362_; lean_object* v_path_1363_; lean_object* v_text_1364_; lean_object* v_tail_1365_; lean_object* v_functions_1366_; uint32_t v___x_1367_; uint8_t v___x_1368_; lean_object* v___y_1370_; uint32_t v_fst_1371_; lean_object* v_snd_1372_; lean_object* v___x_1401_; lean_object* v___x_1402_; lean_object* v___y_1404_; lean_object* v___x_1439_; uint8_t v___x_1440_; 
v_module_1362_ = lean_ctor_get(v___x_1336_, 0);
v_path_1363_ = lean_ctor_get(v___x_1336_, 1);
v_text_1364_ = lean_ctor_get(v___x_1336_, 2);
v_tail_1365_ = lean_ctor_get(v___x_1336_, 4);
v_functions_1366_ = lean_ctor_get(v___x_1336_, 5);
v___x_1367_ = 0;
v___x_1368_ = 1;
v___x_1401_ = lean_unsigned_to_nat(0u);
v___x_1402_ = lean_array_get_size(v___x_1337_);
v___x_1439_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without___closed__0));
v___x_1440_ = lean_nat_dec_lt(v___x_1401_, v___x_1402_);
if (v___x_1440_ == 0)
{
v___y_1404_ = v___x_1439_;
goto v___jp_1403_;
}
else
{
uint8_t v___x_1441_; 
v___x_1441_ = lean_nat_dec_le(v___x_1402_, v___x_1402_);
if (v___x_1441_ == 0)
{
if (v___x_1440_ == 0)
{
v___y_1404_ = v___x_1439_;
goto v___jp_1403_;
}
else
{
size_t v___x_1442_; size_t v___x_1443_; lean_object* v___x_1444_; 
v___x_1442_ = ((size_t)0ULL);
v___x_1443_ = lean_usize_of_nat(v___x_1402_);
v___x_1444_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(v_head_1352_, v___x_1337_, v___x_1442_, v___x_1443_, v___x_1439_);
v___y_1404_ = v___x_1444_;
goto v___jp_1403_;
}
}
else
{
size_t v___x_1445_; size_t v___x_1446_; lean_object* v___x_1447_; 
v___x_1445_ = ((size_t)0ULL);
v___x_1446_ = lean_usize_of_nat(v___x_1402_);
v___x_1447_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__3(v_head_1352_, v___x_1337_, v___x_1445_, v___x_1446_, v___x_1439_);
v___y_1404_ = v___x_1447_;
goto v___jp_1403_;
}
}
v___jp_1369_:
{
uint8_t v___x_1373_; 
v___x_1373_ = lean_uint32_dec_eq(v_fst_1371_, v___x_1367_);
if (v___x_1373_ == 0)
{
lean_object* v___x_1375_; uint8_t v_isShared_1376_; uint8_t v_isSharedCheck_1390_; 
lean_inc_ref(v_rejected_1360_);
lean_inc_ref(v_modules_1359_);
lean_dec(v_fst_1354_);
v_isSharedCheck_1390_ = !lean_is_exclusive(v_fst_1348_);
if (v_isSharedCheck_1390_ == 0)
{
lean_object* v_unused_1391_; lean_object* v_unused_1392_; 
v_unused_1391_ = lean_ctor_get(v_fst_1348_, 1);
lean_dec(v_unused_1391_);
v_unused_1392_ = lean_ctor_get(v_fst_1348_, 0);
lean_dec(v_unused_1392_);
v___x_1375_ = v_fst_1348_;
v_isShared_1376_ = v_isSharedCheck_1390_;
goto v_resetjp_1374_;
}
else
{
lean_dec(v_fst_1348_);
v___x_1375_ = lean_box(0);
v_isShared_1376_ = v_isSharedCheck_1390_;
goto v_resetjp_1374_;
}
v_resetjp_1374_:
{
lean_object* v___x_1377_; lean_object* v___x_1378_; lean_object* v___x_1380_; 
lean_inc_ref(v_backend_1338_);
v___x_1377_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(v_backend_1338_, v___y_1370_, v_snd_1372_);
lean_dec_ref(v_snd_1372_);
lean_inc(v_head_1352_);
v___x_1378_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_rejected_1360_, v_head_1352_, v___x_1377_);
if (v_isShared_1376_ == 0)
{
lean_ctor_set(v___x_1375_, 1, v___x_1378_);
v___x_1380_ = v___x_1375_;
goto v_reusejp_1379_;
}
else
{
lean_object* v_reuseFailAlloc_1389_; 
v_reuseFailAlloc_1389_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1389_, 0, v_modules_1359_);
lean_ctor_set(v_reuseFailAlloc_1389_, 1, v___x_1378_);
v___x_1380_ = v_reuseFailAlloc_1389_;
goto v_reusejp_1379_;
}
v_reusejp_1379_:
{
lean_object* v___x_1381_; lean_object* v___x_1383_; 
v___x_1381_ = lean_box(v___x_1368_);
if (v_isShared_1358_ == 0)
{
lean_ctor_set(v___x_1357_, 0, v___x_1381_);
v___x_1383_ = v___x_1357_;
goto v_reusejp_1382_;
}
else
{
lean_object* v_reuseFailAlloc_1388_; 
v_reuseFailAlloc_1388_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1388_, 0, v___x_1381_);
lean_ctor_set(v_reuseFailAlloc_1388_, 1, v_snd_1355_);
v___x_1383_ = v_reuseFailAlloc_1388_;
goto v_reusejp_1382_;
}
v_reusejp_1382_:
{
lean_object* v___x_1385_; 
if (v_isShared_1351_ == 0)
{
lean_ctor_set(v___x_1350_, 1, v___x_1383_);
lean_ctor_set(v___x_1350_, 0, v___x_1380_);
v___x_1385_ = v___x_1350_;
goto v_reusejp_1384_;
}
else
{
lean_object* v_reuseFailAlloc_1387_; 
v_reuseFailAlloc_1387_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1387_, 0, v___x_1380_);
lean_ctor_set(v_reuseFailAlloc_1387_, 1, v___x_1383_);
v___x_1385_ = v_reuseFailAlloc_1387_;
goto v_reusejp_1384_;
}
v_reusejp_1384_:
{
lean_object* v___x_1386_; 
v___x_1386_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(v___x_1336_, v___x_1337_, v_backend_1338_, v_ctx_1339_, v_fst_1340_, v_snd_1341_, v_tail_1353_, v___x_1385_);
return v___x_1386_;
}
}
}
}
}
else
{
lean_object* v___x_1393_; lean_object* v___x_1395_; 
lean_dec_ref(v_snd_1372_);
lean_dec_ref(v___y_1370_);
lean_dec(v_snd_1355_);
v___x_1393_ = lean_box(v___x_1368_);
if (v_isShared_1358_ == 0)
{
lean_ctor_set(v___x_1357_, 1, v___x_1393_);
v___x_1395_ = v___x_1357_;
goto v_reusejp_1394_;
}
else
{
lean_object* v_reuseFailAlloc_1400_; 
v_reuseFailAlloc_1400_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1400_, 0, v_fst_1354_);
lean_ctor_set(v_reuseFailAlloc_1400_, 1, v___x_1393_);
v___x_1395_ = v_reuseFailAlloc_1400_;
goto v_reusejp_1394_;
}
v_reusejp_1394_:
{
lean_object* v___x_1397_; 
if (v_isShared_1351_ == 0)
{
lean_ctor_set(v___x_1350_, 1, v___x_1395_);
v___x_1397_ = v___x_1350_;
goto v_reusejp_1396_;
}
else
{
lean_object* v_reuseFailAlloc_1399_; 
v_reuseFailAlloc_1399_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1399_, 0, v_fst_1348_);
lean_ctor_set(v_reuseFailAlloc_1399_, 1, v___x_1395_);
v___x_1397_ = v_reuseFailAlloc_1399_;
goto v_reusejp_1396_;
}
v_reusejp_1396_:
{
lean_object* v___x_1398_; 
v___x_1398_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(v___x_1336_, v___x_1337_, v_backend_1338_, v_ctx_1339_, v_fst_1340_, v_snd_1341_, v_tail_1353_, v___x_1397_);
return v___x_1398_;
}
}
}
}
v___jp_1403_:
{
lean_object* v___x_1405_; lean_object* v___x_1406_; uint8_t v___x_1407_; 
lean_inc_ref(v_functions_1366_);
lean_inc_ref(v_tail_1365_);
lean_inc_ref(v___y_1404_);
lean_inc_ref(v_text_1364_);
lean_inc_ref(v_path_1363_);
lean_inc_ref(v_module_1362_);
v___x_1405_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_1405_, 0, v_module_1362_);
lean_ctor_set(v___x_1405_, 1, v_path_1363_);
lean_ctor_set(v___x_1405_, 2, v_text_1364_);
lean_ctor_set(v___x_1405_, 3, v___y_1404_);
lean_ctor_set(v___x_1405_, 4, v_tail_1365_);
lean_ctor_set(v___x_1405_, 5, v_functions_1366_);
v___x_1406_ = lean_array_get_size(v___y_1404_);
lean_dec_ref(v___y_1404_);
v___x_1407_ = lean_nat_dec_eq(v___x_1406_, v___x_1402_);
if (v___x_1407_ == 0)
{
lean_object* v_workspace_1408_; lean_object* v___x_1409_; lean_object* v___x_1410_; lean_object* v___x_1411_; 
v_workspace_1408_ = lean_ctor_get(v_ctx_1339_, 4);
lean_inc_ref(v_path_1363_);
lean_inc_ref(v_workspace_1408_);
v___x_1409_ = l_System_FilePath_join(v_workspace_1408_, v_path_1363_);
lean_inc_ref(v___x_1405_);
v___x_1410_ = lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(v___x_1405_);
v___x_1411_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1409_, v___x_1410_);
if (lean_obj_tag(v___x_1411_) == 0)
{
lean_object* v___x_1412_; lean_object* v___x_1413_; lean_object* v___x_1414_; lean_object* v___x_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; 
lean_dec_ref_known(v___x_1411_, 1);
v___x_1412_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0));
v___x_1413_ = lean_string_append(v___x_1412_, v_module_1362_);
v___x_1414_ = lean_unsigned_to_nat(2u);
v___x_1415_ = lean_mk_empty_array_with_capacity(v___x_1414_);
lean_dec_ref(v___x_1415_);
v___x_1416_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0);
v___x_1417_ = lean_array_push(v___x_1416_, v___x_1413_);
lean_inc_ref(v_ctx_1339_);
v___x_1418_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1339_, v___x_1417_);
lean_dec_ref(v___x_1417_);
if (lean_obj_tag(v___x_1418_) == 0)
{
lean_object* v_a_1419_; lean_object* v_fst_1420_; lean_object* v_snd_1421_; uint32_t v___x_1422_; 
v_a_1419_ = lean_ctor_get(v___x_1418_, 0);
lean_inc(v_a_1419_);
lean_dec_ref_known(v___x_1418_, 1);
v_fst_1420_ = lean_ctor_get(v_a_1419_, 0);
lean_inc(v_fst_1420_);
v_snd_1421_ = lean_ctor_get(v_a_1419_, 1);
lean_inc(v_snd_1421_);
lean_dec(v_a_1419_);
v___x_1422_ = lean_unbox_uint32(v_fst_1420_);
lean_dec(v_fst_1420_);
v___y_1370_ = v___x_1405_;
v_fst_1371_ = v___x_1422_;
v_snd_1372_ = v_snd_1421_;
goto v___jp_1369_;
}
else
{
lean_object* v_a_1423_; lean_object* v___x_1425_; uint8_t v_isShared_1426_; uint8_t v_isSharedCheck_1430_; 
lean_dec_ref_known(v___x_1405_, 6);
lean_del_object(v___x_1357_);
lean_dec(v_snd_1355_);
lean_dec(v_fst_1354_);
lean_del_object(v___x_1350_);
lean_dec(v_fst_1348_);
lean_dec_ref(v_snd_1341_);
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v_backend_1338_);
lean_dec_ref(v___x_1336_);
v_a_1423_ = lean_ctor_get(v___x_1418_, 0);
v_isSharedCheck_1430_ = !lean_is_exclusive(v___x_1418_);
if (v_isSharedCheck_1430_ == 0)
{
v___x_1425_ = v___x_1418_;
v_isShared_1426_ = v_isSharedCheck_1430_;
goto v_resetjp_1424_;
}
else
{
lean_inc(v_a_1423_);
lean_dec(v___x_1418_);
v___x_1425_ = lean_box(0);
v_isShared_1426_ = v_isSharedCheck_1430_;
goto v_resetjp_1424_;
}
v_resetjp_1424_:
{
lean_object* v___x_1428_; 
if (v_isShared_1426_ == 0)
{
v___x_1428_ = v___x_1425_;
goto v_reusejp_1427_;
}
else
{
lean_object* v_reuseFailAlloc_1429_; 
v_reuseFailAlloc_1429_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1429_, 0, v_a_1423_);
v___x_1428_ = v_reuseFailAlloc_1429_;
goto v_reusejp_1427_;
}
v_reusejp_1427_:
{
return v___x_1428_;
}
}
}
}
else
{
lean_object* v_a_1431_; lean_object* v___x_1433_; uint8_t v_isShared_1434_; uint8_t v_isSharedCheck_1438_; 
lean_dec_ref_known(v___x_1405_, 6);
lean_del_object(v___x_1357_);
lean_dec(v_snd_1355_);
lean_dec(v_fst_1354_);
lean_del_object(v___x_1350_);
lean_dec(v_fst_1348_);
lean_dec_ref(v_snd_1341_);
lean_dec_ref(v_ctx_1339_);
lean_dec_ref(v_backend_1338_);
lean_dec_ref(v___x_1336_);
v_a_1431_ = lean_ctor_get(v___x_1411_, 0);
v_isSharedCheck_1438_ = !lean_is_exclusive(v___x_1411_);
if (v_isSharedCheck_1438_ == 0)
{
v___x_1433_ = v___x_1411_;
v_isShared_1434_ = v_isSharedCheck_1438_;
goto v_resetjp_1432_;
}
else
{
lean_inc(v_a_1431_);
lean_dec(v___x_1411_);
v___x_1433_ = lean_box(0);
v_isShared_1434_ = v_isSharedCheck_1438_;
goto v_resetjp_1432_;
}
v_resetjp_1432_:
{
lean_object* v___x_1436_; 
if (v_isShared_1434_ == 0)
{
v___x_1436_ = v___x_1433_;
goto v_reusejp_1435_;
}
else
{
lean_object* v_reuseFailAlloc_1437_; 
v_reuseFailAlloc_1437_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1437_, 0, v_a_1431_);
v___x_1436_ = v_reuseFailAlloc_1437_;
goto v_reusejp_1435_;
}
v_reusejp_1435_:
{
return v___x_1436_;
}
}
}
}
else
{
lean_inc_ref(v_snd_1341_);
v___y_1370_ = v___x_1405_;
v_fst_1371_ = v_fst_1340_;
v_snd_1372_ = v_snd_1341_;
goto v___jp_1369_;
}
}
}
else
{
lean_object* v___x_1449_; 
if (v_isShared_1358_ == 0)
{
v___x_1449_ = v___x_1357_;
goto v_reusejp_1448_;
}
else
{
lean_object* v_reuseFailAlloc_1454_; 
v_reuseFailAlloc_1454_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1454_, 0, v_fst_1354_);
lean_ctor_set(v_reuseFailAlloc_1454_, 1, v_snd_1355_);
v___x_1449_ = v_reuseFailAlloc_1454_;
goto v_reusejp_1448_;
}
v_reusejp_1448_:
{
lean_object* v___x_1451_; 
if (v_isShared_1351_ == 0)
{
lean_ctor_set(v___x_1350_, 1, v___x_1449_);
v___x_1451_ = v___x_1350_;
goto v_reusejp_1450_;
}
else
{
lean_object* v_reuseFailAlloc_1453_; 
v_reuseFailAlloc_1453_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1453_, 0, v_fst_1348_);
lean_ctor_set(v_reuseFailAlloc_1453_, 1, v___x_1449_);
v___x_1451_ = v_reuseFailAlloc_1453_;
goto v_reusejp_1450_;
}
v_reusejp_1450_:
{
lean_object* v___x_1452_; 
v___x_1452_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(v___x_1336_, v___x_1337_, v_backend_1338_, v_ctx_1339_, v_fst_1340_, v_snd_1341_, v_tail_1353_, v___x_1451_);
return v___x_1452_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg___boxed(lean_object* v___x_1457_, lean_object* v___x_1458_, lean_object* v_backend_1459_, lean_object* v_ctx_1460_, lean_object* v_fst_1461_, lean_object* v_snd_1462_, lean_object* v_as_1463_, lean_object* v_as_x27_1464_, lean_object* v_b_1465_, lean_object* v___y_1466_){
_start:
{
uint32_t v_fst_13270__boxed_1467_; lean_object* v_res_1468_; 
v_fst_13270__boxed_1467_ = lean_unbox_uint32(v_fst_1461_);
lean_dec(v_fst_1461_);
v_res_1468_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(v___x_1457_, v___x_1458_, v_backend_1459_, v_ctx_1460_, v_fst_13270__boxed_1467_, v_snd_1462_, v_as_1463_, v_as_x27_1464_, v_b_1465_);
lean_dec(v_as_x27_1464_);
lean_dec(v_as_1463_);
lean_dec_ref(v___x_1458_);
return v_res_1468_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6(lean_object* v_as_1469_, size_t v_i_1470_, size_t v_stop_1471_, lean_object* v_b_1472_){
_start:
{
uint8_t v___x_1473_; 
v___x_1473_ = lean_usize_dec_eq(v_i_1470_, v_stop_1471_);
if (v___x_1473_ == 0)
{
lean_object* v___x_1474_; lean_object* v_functions_1475_; lean_object* v___x_1476_; size_t v___x_1477_; size_t v___x_1478_; 
v___x_1474_ = lean_array_uget_borrowed(v_as_1469_, v_i_1470_);
v_functions_1475_ = lean_ctor_get(v___x_1474_, 1);
v___x_1476_ = l_Array_append___redArg(v_b_1472_, v_functions_1475_);
v___x_1477_ = ((size_t)1ULL);
v___x_1478_ = lean_usize_add(v_i_1470_, v___x_1477_);
v_i_1470_ = v___x_1478_;
v_b_1472_ = v___x_1476_;
goto _start;
}
else
{
return v_b_1472_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6___boxed(lean_object* v_as_1480_, lean_object* v_i_1481_, lean_object* v_stop_1482_, lean_object* v_b_1483_){
_start:
{
size_t v_i_boxed_1484_; size_t v_stop_boxed_1485_; lean_object* v_res_1486_; 
v_i_boxed_1484_ = lean_unbox_usize(v_i_1481_);
lean_dec(v_i_1481_);
v_stop_boxed_1485_ = lean_unbox_usize(v_stop_1482_);
lean_dec(v_stop_1482_);
v_res_1486_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6(v_as_1480_, v_i_boxed_1484_, v_stop_boxed_1485_, v_b_1483_);
lean_dec_ref(v_as_1480_);
return v_res_1486_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1(lean_object* v_a_1487_, lean_object* v_as_1488_, size_t v_sz_1489_, size_t v_i_1490_, lean_object* v_b_1491_){
_start:
{
lean_object* v_a_1494_; uint8_t v___x_1498_; 
v___x_1498_ = lean_usize_dec_lt(v_i_1490_, v_sz_1489_);
if (v___x_1498_ == 0)
{
lean_object* v___x_1499_; 
v___x_1499_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1499_, 0, v_b_1491_);
return v___x_1499_;
}
else
{
lean_object* v_fst_1500_; lean_object* v_snd_1501_; lean_object* v___x_1503_; uint8_t v_isShared_1504_; uint8_t v_isSharedCheck_1529_; 
v_fst_1500_ = lean_ctor_get(v_b_1491_, 0);
v_snd_1501_ = lean_ctor_get(v_b_1491_, 1);
v_isSharedCheck_1529_ = !lean_is_exclusive(v_b_1491_);
if (v_isSharedCheck_1529_ == 0)
{
v___x_1503_ = v_b_1491_;
v_isShared_1504_ = v_isSharedCheck_1529_;
goto v_resetjp_1502_;
}
else
{
lean_inc(v_snd_1501_);
lean_inc(v_fst_1500_);
lean_dec(v_b_1491_);
v___x_1503_ = lean_box(0);
v_isShared_1504_ = v_isSharedCheck_1529_;
goto v_resetjp_1502_;
}
v_resetjp_1502_:
{
lean_object* v_modules_1505_; lean_object* v_rejected_1506_; lean_object* v_a_1507_; uint8_t v___x_1508_; 
v_modules_1505_ = lean_ctor_get(v_fst_1500_, 0);
v_rejected_1506_ = lean_ctor_get(v_fst_1500_, 1);
v_a_1507_ = lean_array_uget_borrowed(v_as_1488_, v_i_1490_);
v___x_1508_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_1506_, v_a_1507_);
if (v___x_1508_ == 0)
{
lean_object* v___x_1510_; uint8_t v_isShared_1511_; uint8_t v_isSharedCheck_1523_; 
lean_inc_ref(v_rejected_1506_);
lean_inc_ref(v_modules_1505_);
lean_dec(v_snd_1501_);
v_isSharedCheck_1523_ = !lean_is_exclusive(v_fst_1500_);
if (v_isSharedCheck_1523_ == 0)
{
lean_object* v_unused_1524_; lean_object* v_unused_1525_; 
v_unused_1524_ = lean_ctor_get(v_fst_1500_, 1);
lean_dec(v_unused_1524_);
v_unused_1525_ = lean_ctor_get(v_fst_1500_, 0);
lean_dec(v_unused_1525_);
v___x_1510_ = v_fst_1500_;
v_isShared_1511_ = v_isSharedCheck_1523_;
goto v_resetjp_1509_;
}
else
{
lean_dec(v_fst_1500_);
v___x_1510_ = lean_box(0);
v_isShared_1511_ = v_isSharedCheck_1523_;
goto v_resetjp_1509_;
}
v_resetjp_1509_:
{
lean_object* v_text_1512_; lean_object* v___x_1513_; lean_object* v___x_1514_; lean_object* v___x_1515_; lean_object* v___x_1517_; 
v_text_1512_ = lean_ctor_get(v_a_1487_, 4);
v___x_1513_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason___closed__2));
v___x_1514_ = lean_string_append(v___x_1513_, v_text_1512_);
lean_inc(v_a_1507_);
v___x_1515_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_rejected_1506_, v_a_1507_, v___x_1514_);
if (v_isShared_1511_ == 0)
{
lean_ctor_set(v___x_1510_, 1, v___x_1515_);
v___x_1517_ = v___x_1510_;
goto v_reusejp_1516_;
}
else
{
lean_object* v_reuseFailAlloc_1522_; 
v_reuseFailAlloc_1522_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1522_, 0, v_modules_1505_);
lean_ctor_set(v_reuseFailAlloc_1522_, 1, v___x_1515_);
v___x_1517_ = v_reuseFailAlloc_1522_;
goto v_reusejp_1516_;
}
v_reusejp_1516_:
{
lean_object* v___x_1518_; lean_object* v___x_1520_; 
v___x_1518_ = lean_box(v___x_1498_);
if (v_isShared_1504_ == 0)
{
lean_ctor_set(v___x_1503_, 1, v___x_1518_);
lean_ctor_set(v___x_1503_, 0, v___x_1517_);
v___x_1520_ = v___x_1503_;
goto v_reusejp_1519_;
}
else
{
lean_object* v_reuseFailAlloc_1521_; 
v_reuseFailAlloc_1521_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1521_, 0, v___x_1517_);
lean_ctor_set(v_reuseFailAlloc_1521_, 1, v___x_1518_);
v___x_1520_ = v_reuseFailAlloc_1521_;
goto v_reusejp_1519_;
}
v_reusejp_1519_:
{
v_a_1494_ = v___x_1520_;
goto v___jp_1493_;
}
}
}
}
else
{
lean_object* v___x_1527_; 
if (v_isShared_1504_ == 0)
{
v___x_1527_ = v___x_1503_;
goto v_reusejp_1526_;
}
else
{
lean_object* v_reuseFailAlloc_1528_; 
v_reuseFailAlloc_1528_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1528_, 0, v_fst_1500_);
lean_ctor_set(v_reuseFailAlloc_1528_, 1, v_snd_1501_);
v___x_1527_ = v_reuseFailAlloc_1528_;
goto v_reusejp_1526_;
}
v_reusejp_1526_:
{
v_a_1494_ = v___x_1527_;
goto v___jp_1493_;
}
}
}
}
v___jp_1493_:
{
size_t v___x_1495_; size_t v___x_1496_; 
v___x_1495_ = ((size_t)1ULL);
v___x_1496_ = lean_usize_add(v_i_1490_, v___x_1495_);
v_i_1490_ = v___x_1496_;
v_b_1491_ = v_a_1494_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1___boxed(lean_object* v_a_1530_, lean_object* v_as_1531_, lean_object* v_sz_1532_, lean_object* v_i_1533_, lean_object* v_b_1534_, lean_object* v___y_1535_){
_start:
{
size_t v_sz_boxed_1536_; size_t v_i_boxed_1537_; lean_object* v_res_1538_; 
v_sz_boxed_1536_ = lean_unbox_usize(v_sz_1532_);
lean_dec(v_sz_1532_);
v_i_boxed_1537_ = lean_unbox_usize(v_i_1533_);
lean_dec(v_i_1533_);
v_res_1538_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1(v_a_1530_, v_as_1531_, v_sz_boxed_1536_, v_i_boxed_1537_, v_b_1534_);
lean_dec_ref(v_as_1531_);
lean_dec_ref(v_a_1530_);
return v_res_1538_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2(lean_object* v___x_1539_, lean_object* v_as_1540_, size_t v_sz_1541_, size_t v_i_1542_, lean_object* v_b_1543_){
_start:
{
lean_object* v_a_1546_; uint8_t v___x_1550_; 
v___x_1550_ = lean_usize_dec_lt(v_i_1542_, v_sz_1541_);
if (v___x_1550_ == 0)
{
lean_object* v___x_1551_; 
v___x_1551_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1551_, 0, v_b_1543_);
return v___x_1551_;
}
else
{
lean_object* v_snd_1552_; lean_object* v_fst_1553_; lean_object* v___x_1555_; uint8_t v_isShared_1556_; uint8_t v_isSharedCheck_1610_; 
v_snd_1552_ = lean_ctor_get(v_b_1543_, 1);
v_fst_1553_ = lean_ctor_get(v_b_1543_, 0);
v_isSharedCheck_1610_ = !lean_is_exclusive(v_b_1543_);
if (v_isSharedCheck_1610_ == 0)
{
v___x_1555_ = v_b_1543_;
v_isShared_1556_ = v_isSharedCheck_1610_;
goto v_resetjp_1554_;
}
else
{
lean_inc(v_snd_1552_);
lean_inc(v_fst_1553_);
lean_dec(v_b_1543_);
v___x_1555_ = lean_box(0);
v_isShared_1556_ = v_isSharedCheck_1610_;
goto v_resetjp_1554_;
}
v_resetjp_1554_:
{
lean_object* v_fst_1557_; lean_object* v_snd_1558_; lean_object* v___x_1560_; uint8_t v_isShared_1561_; uint8_t v_isSharedCheck_1609_; 
v_fst_1557_ = lean_ctor_get(v_snd_1552_, 0);
v_snd_1558_ = lean_ctor_get(v_snd_1552_, 1);
v_isSharedCheck_1609_ = !lean_is_exclusive(v_snd_1552_);
if (v_isSharedCheck_1609_ == 0)
{
v___x_1560_ = v_snd_1552_;
v_isShared_1561_ = v_isSharedCheck_1609_;
goto v_resetjp_1559_;
}
else
{
lean_inc(v_snd_1558_);
lean_inc(v_fst_1557_);
lean_dec(v_snd_1552_);
v___x_1560_ = lean_box(0);
v_isShared_1561_ = v_isSharedCheck_1609_;
goto v_resetjp_1559_;
}
v_resetjp_1559_:
{
lean_object* v_a_1562_; lean_object* v_row_1563_; lean_object* v___x_1564_; 
v_a_1562_ = lean_array_uget_borrowed(v_as_1540_, v_i_1542_);
v_row_1563_ = lean_ctor_get(v_a_1562_, 1);
v___x_1564_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_partAt(v___x_1539_, v_row_1563_);
if (lean_obj_tag(v___x_1564_) == 1)
{
lean_object* v_val_1565_; lean_object* v_functions_1566_; lean_object* v_m_1568_; uint8_t v_progress_1569_; lean_object* v___x_1598_; lean_object* v___x_1599_; uint8_t v___x_1600_; 
v_val_1565_ = lean_ctor_get(v___x_1564_, 0);
lean_inc(v_val_1565_);
lean_dec_ref_known(v___x_1564_, 1);
v_functions_1566_ = lean_ctor_get(v_val_1565_, 1);
lean_inc_ref(v_functions_1566_);
v___x_1598_ = lean_array_get_size(v_functions_1566_);
v___x_1599_ = lean_unsigned_to_nat(0u);
v___x_1600_ = lean_nat_dec_eq(v___x_1598_, v___x_1599_);
if (v___x_1600_ == 0)
{
uint8_t v___x_1601_; 
lean_dec(v_val_1565_);
v___x_1601_ = lean_unbox(v_snd_1558_);
lean_dec(v_snd_1558_);
v_m_1568_ = v_fst_1557_;
v_progress_1569_ = v___x_1601_;
goto v___jp_1567_;
}
else
{
lean_object* v___x_1602_; 
lean_dec(v_snd_1558_);
v___x_1602_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_withoutPart(v_fst_1557_, v_val_1565_);
lean_dec(v_val_1565_);
v_m_1568_ = v___x_1602_;
v_progress_1569_ = v___x_1600_;
goto v___jp_1567_;
}
v___jp_1567_:
{
lean_object* v___x_1570_; lean_object* v___x_1572_; 
v___x_1570_ = lean_box(v_progress_1569_);
if (v_isShared_1561_ == 0)
{
lean_ctor_set(v___x_1560_, 1, v___x_1570_);
lean_ctor_set(v___x_1560_, 0, v_fst_1553_);
v___x_1572_ = v___x_1560_;
goto v_reusejp_1571_;
}
else
{
lean_object* v_reuseFailAlloc_1597_; 
v_reuseFailAlloc_1597_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1597_, 0, v_fst_1553_);
lean_ctor_set(v_reuseFailAlloc_1597_, 1, v___x_1570_);
v___x_1572_ = v_reuseFailAlloc_1597_;
goto v_reusejp_1571_;
}
v_reusejp_1571_:
{
size_t v_sz_1573_; size_t v___x_1574_; lean_object* v___x_1575_; 
v_sz_1573_ = lean_array_size(v_functions_1566_);
v___x_1574_ = ((size_t)0ULL);
v___x_1575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__1(v_a_1562_, v_functions_1566_, v_sz_1573_, v___x_1574_, v___x_1572_);
lean_dec_ref(v_functions_1566_);
if (lean_obj_tag(v___x_1575_) == 0)
{
lean_object* v_a_1576_; lean_object* v_fst_1577_; lean_object* v_snd_1578_; lean_object* v___x_1580_; uint8_t v_isShared_1581_; uint8_t v_isSharedCheck_1588_; 
v_a_1576_ = lean_ctor_get(v___x_1575_, 0);
lean_inc(v_a_1576_);
lean_dec_ref_known(v___x_1575_, 1);
v_fst_1577_ = lean_ctor_get(v_a_1576_, 0);
v_snd_1578_ = lean_ctor_get(v_a_1576_, 1);
v_isSharedCheck_1588_ = !lean_is_exclusive(v_a_1576_);
if (v_isSharedCheck_1588_ == 0)
{
v___x_1580_ = v_a_1576_;
v_isShared_1581_ = v_isSharedCheck_1588_;
goto v_resetjp_1579_;
}
else
{
lean_inc(v_snd_1578_);
lean_inc(v_fst_1577_);
lean_dec(v_a_1576_);
v___x_1580_ = lean_box(0);
v_isShared_1581_ = v_isSharedCheck_1588_;
goto v_resetjp_1579_;
}
v_resetjp_1579_:
{
lean_object* v___x_1583_; 
if (v_isShared_1581_ == 0)
{
lean_ctor_set(v___x_1580_, 0, v_m_1568_);
v___x_1583_ = v___x_1580_;
goto v_reusejp_1582_;
}
else
{
lean_object* v_reuseFailAlloc_1587_; 
v_reuseFailAlloc_1587_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1587_, 0, v_m_1568_);
lean_ctor_set(v_reuseFailAlloc_1587_, 1, v_snd_1578_);
v___x_1583_ = v_reuseFailAlloc_1587_;
goto v_reusejp_1582_;
}
v_reusejp_1582_:
{
lean_object* v___x_1585_; 
if (v_isShared_1556_ == 0)
{
lean_ctor_set(v___x_1555_, 1, v___x_1583_);
lean_ctor_set(v___x_1555_, 0, v_fst_1577_);
v___x_1585_ = v___x_1555_;
goto v_reusejp_1584_;
}
else
{
lean_object* v_reuseFailAlloc_1586_; 
v_reuseFailAlloc_1586_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1586_, 0, v_fst_1577_);
lean_ctor_set(v_reuseFailAlloc_1586_, 1, v___x_1583_);
v___x_1585_ = v_reuseFailAlloc_1586_;
goto v_reusejp_1584_;
}
v_reusejp_1584_:
{
v_a_1546_ = v___x_1585_;
goto v___jp_1545_;
}
}
}
}
else
{
lean_object* v_a_1589_; lean_object* v___x_1591_; uint8_t v_isShared_1592_; uint8_t v_isSharedCheck_1596_; 
lean_dec_ref(v_m_1568_);
lean_del_object(v___x_1555_);
v_a_1589_ = lean_ctor_get(v___x_1575_, 0);
v_isSharedCheck_1596_ = !lean_is_exclusive(v___x_1575_);
if (v_isSharedCheck_1596_ == 0)
{
v___x_1591_ = v___x_1575_;
v_isShared_1592_ = v_isSharedCheck_1596_;
goto v_resetjp_1590_;
}
else
{
lean_inc(v_a_1589_);
lean_dec(v___x_1575_);
v___x_1591_ = lean_box(0);
v_isShared_1592_ = v_isSharedCheck_1596_;
goto v_resetjp_1590_;
}
v_resetjp_1590_:
{
lean_object* v___x_1594_; 
if (v_isShared_1592_ == 0)
{
v___x_1594_ = v___x_1591_;
goto v_reusejp_1593_;
}
else
{
lean_object* v_reuseFailAlloc_1595_; 
v_reuseFailAlloc_1595_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1595_, 0, v_a_1589_);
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
else
{
lean_object* v___x_1604_; 
lean_dec(v___x_1564_);
if (v_isShared_1561_ == 0)
{
v___x_1604_ = v___x_1560_;
goto v_reusejp_1603_;
}
else
{
lean_object* v_reuseFailAlloc_1608_; 
v_reuseFailAlloc_1608_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1608_, 0, v_fst_1557_);
lean_ctor_set(v_reuseFailAlloc_1608_, 1, v_snd_1558_);
v___x_1604_ = v_reuseFailAlloc_1608_;
goto v_reusejp_1603_;
}
v_reusejp_1603_:
{
lean_object* v___x_1606_; 
if (v_isShared_1556_ == 0)
{
lean_ctor_set(v___x_1555_, 1, v___x_1604_);
v___x_1606_ = v___x_1555_;
goto v_reusejp_1605_;
}
else
{
lean_object* v_reuseFailAlloc_1607_; 
v_reuseFailAlloc_1607_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1607_, 0, v_fst_1553_);
lean_ctor_set(v_reuseFailAlloc_1607_, 1, v___x_1604_);
v___x_1606_ = v_reuseFailAlloc_1607_;
goto v_reusejp_1605_;
}
v_reusejp_1605_:
{
v_a_1546_ = v___x_1606_;
goto v___jp_1545_;
}
}
}
}
}
}
v___jp_1545_:
{
size_t v___x_1547_; size_t v___x_1548_; 
v___x_1547_ = ((size_t)1ULL);
v___x_1548_ = lean_usize_add(v_i_1542_, v___x_1547_);
v_i_1542_ = v___x_1548_;
v_b_1543_ = v_a_1546_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2___boxed(lean_object* v___x_1611_, lean_object* v_as_1612_, lean_object* v_sz_1613_, lean_object* v_i_1614_, lean_object* v_b_1615_, lean_object* v___y_1616_){
_start:
{
size_t v_sz_boxed_1617_; size_t v_i_boxed_1618_; lean_object* v_res_1619_; 
v_sz_boxed_1617_ = lean_unbox_usize(v_sz_1613_);
lean_dec(v_sz_1613_);
v_i_boxed_1618_ = lean_unbox_usize(v_i_1614_);
lean_dec(v_i_1614_);
v_res_1619_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2(v___x_1611_, v_as_1612_, v_sz_boxed_1617_, v_i_boxed_1618_, v_b_1615_);
lean_dec_ref(v_as_1612_);
lean_dec_ref(v___x_1611_);
return v_res_1619_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(lean_object* v_backend_1620_, lean_object* v_fst_1621_, lean_object* v_snd_1622_, lean_object* v_fst_1623_, lean_object* v_snd_1624_, lean_object* v_____r_1625_, lean_object* v_built_1626_, uint8_t v_progress_1627_){
_start:
{
if (v_progress_1627_ == 0)
{
lean_object* v___x_1629_; lean_object* v___x_1630_; lean_object* v___x_1631_; lean_object* v___x_1632_; lean_object* v___x_1633_; lean_object* v___x_1634_; lean_object* v___x_1635_; 
lean_dec(v_snd_1624_);
lean_inc(v_fst_1621_);
v___x_1629_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_reason(v_backend_1620_, v_fst_1621_, v_snd_1622_);
v___x_1630_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1630_, 0, v___x_1629_);
v___x_1631_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1631_, 0, v_fst_1623_);
lean_ctor_set(v___x_1631_, 1, v___x_1630_);
v___x_1632_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1632_, 0, v_fst_1621_);
lean_ctor_set(v___x_1632_, 1, v___x_1631_);
v___x_1633_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1633_, 0, v_built_1626_);
lean_ctor_set(v___x_1633_, 1, v___x_1632_);
v___x_1634_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1634_, 0, v___x_1633_);
v___x_1635_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1635_, 0, v___x_1634_);
return v___x_1635_;
}
else
{
lean_object* v___x_1636_; lean_object* v___x_1637_; lean_object* v___x_1638_; lean_object* v___x_1639_; lean_object* v___x_1640_; 
lean_dec_ref(v_backend_1620_);
v___x_1636_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1636_, 0, v_fst_1623_);
lean_ctor_set(v___x_1636_, 1, v_snd_1624_);
v___x_1637_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1637_, 0, v_fst_1621_);
lean_ctor_set(v___x_1637_, 1, v___x_1636_);
v___x_1638_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1638_, 0, v_built_1626_);
lean_ctor_set(v___x_1638_, 1, v___x_1637_);
v___x_1639_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1639_, 0, v___x_1638_);
v___x_1640_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1640_, 0, v___x_1639_);
return v___x_1640_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0___boxed(lean_object* v_backend_1641_, lean_object* v_fst_1642_, lean_object* v_snd_1643_, lean_object* v_fst_1644_, lean_object* v_snd_1645_, lean_object* v_____r_1646_, lean_object* v_built_1647_, lean_object* v_progress_1648_, lean_object* v___y_1649_){
_start:
{
uint8_t v_progress_boxed_1650_; lean_object* v_res_1651_; 
v_progress_boxed_1650_ = lean_unbox(v_progress_1648_);
v_res_1651_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1641_, v_fst_1642_, v_snd_1643_, v_fst_1644_, v_snd_1645_, v_____r_1646_, v_built_1647_, v_progress_boxed_1650_);
lean_dec_ref(v_snd_1643_);
return v_res_1651_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(lean_object* v_ctx_1654_, lean_object* v_backend_1655_, uint32_t v_fst_1656_, lean_object* v_a_1657_){
_start:
{
lean_object* v___y_1660_; lean_object* v_snd_1680_; lean_object* v_snd_1681_; lean_object* v_fst_1682_; lean_object* v___x_1684_; uint8_t v_isShared_1685_; uint8_t v_isSharedCheck_1857_; 
v_snd_1680_ = lean_ctor_get(v_a_1657_, 1);
lean_inc(v_snd_1680_);
v_snd_1681_ = lean_ctor_get(v_snd_1680_, 1);
lean_inc(v_snd_1681_);
v_fst_1682_ = lean_ctor_get(v_a_1657_, 0);
v_isSharedCheck_1857_ = !lean_is_exclusive(v_a_1657_);
if (v_isSharedCheck_1857_ == 0)
{
lean_object* v_unused_1858_; 
v_unused_1858_ = lean_ctor_get(v_a_1657_, 1);
lean_dec(v_unused_1858_);
v___x_1684_ = v_a_1657_;
v_isShared_1685_ = v_isSharedCheck_1857_;
goto v_resetjp_1683_;
}
else
{
lean_inc(v_fst_1682_);
lean_dec(v_a_1657_);
v___x_1684_ = lean_box(0);
v_isShared_1685_ = v_isSharedCheck_1857_;
goto v_resetjp_1683_;
}
v___jp_1659_:
{
if (lean_obj_tag(v___y_1660_) == 0)
{
lean_object* v_a_1661_; lean_object* v___x_1663_; uint8_t v_isShared_1664_; uint8_t v_isSharedCheck_1671_; 
v_a_1661_ = lean_ctor_get(v___y_1660_, 0);
v_isSharedCheck_1671_ = !lean_is_exclusive(v___y_1660_);
if (v_isSharedCheck_1671_ == 0)
{
v___x_1663_ = v___y_1660_;
v_isShared_1664_ = v_isSharedCheck_1671_;
goto v_resetjp_1662_;
}
else
{
lean_inc(v_a_1661_);
lean_dec(v___y_1660_);
v___x_1663_ = lean_box(0);
v_isShared_1664_ = v_isSharedCheck_1671_;
goto v_resetjp_1662_;
}
v_resetjp_1662_:
{
if (lean_obj_tag(v_a_1661_) == 0)
{
lean_object* v_a_1665_; lean_object* v___x_1667_; 
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1665_ = lean_ctor_get(v_a_1661_, 0);
lean_inc(v_a_1665_);
lean_dec_ref_known(v_a_1661_, 1);
if (v_isShared_1664_ == 0)
{
lean_ctor_set(v___x_1663_, 0, v_a_1665_);
v___x_1667_ = v___x_1663_;
goto v_reusejp_1666_;
}
else
{
lean_object* v_reuseFailAlloc_1668_; 
v_reuseFailAlloc_1668_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1668_, 0, v_a_1665_);
v___x_1667_ = v_reuseFailAlloc_1668_;
goto v_reusejp_1666_;
}
v_reusejp_1666_:
{
return v___x_1667_;
}
}
else
{
lean_object* v_a_1669_; 
lean_del_object(v___x_1663_);
v_a_1669_ = lean_ctor_get(v_a_1661_, 0);
lean_inc(v_a_1669_);
lean_dec_ref_known(v_a_1661_, 1);
v_a_1657_ = v_a_1669_;
goto _start;
}
}
}
else
{
lean_object* v_a_1672_; lean_object* v___x_1674_; uint8_t v_isShared_1675_; uint8_t v_isSharedCheck_1679_; 
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1672_ = lean_ctor_get(v___y_1660_, 0);
v_isSharedCheck_1679_ = !lean_is_exclusive(v___y_1660_);
if (v_isSharedCheck_1679_ == 0)
{
v___x_1674_ = v___y_1660_;
v_isShared_1675_ = v_isSharedCheck_1679_;
goto v_resetjp_1673_;
}
else
{
lean_inc(v_a_1672_);
lean_dec(v___y_1660_);
v___x_1674_ = lean_box(0);
v_isShared_1675_ = v_isSharedCheck_1679_;
goto v_resetjp_1673_;
}
v_resetjp_1673_:
{
lean_object* v___x_1677_; 
if (v_isShared_1675_ == 0)
{
v___x_1677_ = v___x_1674_;
goto v_reusejp_1676_;
}
else
{
lean_object* v_reuseFailAlloc_1678_; 
v_reuseFailAlloc_1678_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1678_, 0, v_a_1672_);
v___x_1677_ = v_reuseFailAlloc_1678_;
goto v_reusejp_1676_;
}
v_reusejp_1676_:
{
return v___x_1677_;
}
}
}
}
v_resetjp_1683_:
{
lean_object* v_fst_1686_; lean_object* v___x_1688_; uint8_t v_isShared_1689_; uint8_t v_isSharedCheck_1855_; 
v_fst_1686_ = lean_ctor_get(v_snd_1680_, 0);
v_isSharedCheck_1855_ = !lean_is_exclusive(v_snd_1680_);
if (v_isSharedCheck_1855_ == 0)
{
lean_object* v_unused_1856_; 
v_unused_1856_ = lean_ctor_get(v_snd_1680_, 1);
lean_dec(v_unused_1856_);
v___x_1688_ = v_snd_1680_;
v_isShared_1689_ = v_isSharedCheck_1855_;
goto v_resetjp_1687_;
}
else
{
lean_inc(v_fst_1686_);
lean_dec(v_snd_1680_);
v___x_1688_ = lean_box(0);
v_isShared_1689_ = v_isSharedCheck_1855_;
goto v_resetjp_1687_;
}
v_resetjp_1687_:
{
lean_object* v_fst_1690_; lean_object* v_snd_1691_; lean_object* v___x_1693_; uint8_t v_isShared_1694_; uint8_t v_isSharedCheck_1854_; 
v_fst_1690_ = lean_ctor_get(v_snd_1681_, 0);
v_snd_1691_ = lean_ctor_get(v_snd_1681_, 1);
v_isSharedCheck_1854_ = !lean_is_exclusive(v_snd_1681_);
if (v_isSharedCheck_1854_ == 0)
{
v___x_1693_ = v_snd_1681_;
v_isShared_1694_ = v_isSharedCheck_1854_;
goto v_resetjp_1692_;
}
else
{
lean_inc(v_snd_1691_);
lean_inc(v_fst_1690_);
lean_dec(v_snd_1681_);
v___x_1693_ = lean_box(0);
v_isShared_1694_ = v_isSharedCheck_1854_;
goto v_resetjp_1692_;
}
v_resetjp_1692_:
{
uint8_t v___x_1706_; 
v___x_1706_ = lean_unbox(v_fst_1690_);
if (v___x_1706_ == 0)
{
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
goto v___jp_1695_;
}
else
{
if (lean_obj_tag(v_snd_1691_) == 0)
{
lean_object* v_modules_1707_; lean_object* v_rejected_1708_; lean_object* v_workspace_1709_; lean_object* v___x_1710_; lean_object* v_module_1711_; lean_object* v_path_1712_; uint32_t v___x_1713_; uint8_t v___x_1714_; lean_object* v___x_1715_; lean_object* v___x_1716_; lean_object* v___x_1717_; 
lean_del_object(v___x_1693_);
lean_del_object(v___x_1688_);
lean_del_object(v___x_1684_);
v_modules_1707_ = lean_ctor_get(v_fst_1682_, 0);
v_rejected_1708_ = lean_ctor_get(v_fst_1682_, 1);
v_workspace_1709_ = lean_ctor_get(v_ctx_1654_, 4);
v___x_1710_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(v_fst_1686_, v_rejected_1708_);
v_module_1711_ = lean_ctor_get(v___x_1710_, 0);
lean_inc_ref(v_module_1711_);
v_path_1712_ = lean_ctor_get(v___x_1710_, 1);
lean_inc_ref(v_path_1712_);
v___x_1713_ = 0;
v___x_1714_ = lean_uint32_dec_eq(v_fst_1656_, v___x_1713_);
lean_inc_ref(v_workspace_1709_);
v___x_1715_ = l_System_FilePath_join(v_workspace_1709_, v_path_1712_);
lean_inc_ref(v___x_1710_);
v___x_1716_ = lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(v___x_1710_);
v___x_1717_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1715_, v___x_1716_);
if (lean_obj_tag(v___x_1717_) == 0)
{
lean_object* v___x_1718_; lean_object* v___x_1719_; lean_object* v___x_1720_; lean_object* v___x_1721_; lean_object* v___x_1722_; 
lean_dec_ref_known(v___x_1717_, 1);
v___x_1718_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0));
v___x_1719_ = lean_string_append(v___x_1718_, v_module_1711_);
v___x_1720_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0);
v___x_1721_ = lean_array_push(v___x_1720_, v___x_1719_);
lean_inc_ref(v_ctx_1654_);
v___x_1722_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1654_, v___x_1721_);
lean_dec_ref(v___x_1721_);
if (lean_obj_tag(v___x_1722_) == 0)
{
lean_object* v_a_1723_; lean_object* v_fst_1724_; lean_object* v_snd_1725_; lean_object* v___x_1727_; uint8_t v_isShared_1728_; uint8_t v_isSharedCheck_1837_; 
v_a_1723_ = lean_ctor_get(v___x_1722_, 0);
lean_inc(v_a_1723_);
lean_dec_ref_known(v___x_1722_, 1);
v_fst_1724_ = lean_ctor_get(v_a_1723_, 0);
v_snd_1725_ = lean_ctor_get(v_a_1723_, 1);
v_isSharedCheck_1837_ = !lean_is_exclusive(v_a_1723_);
if (v_isSharedCheck_1837_ == 0)
{
v___x_1727_ = v_a_1723_;
v_isShared_1728_ = v_isSharedCheck_1837_;
goto v_resetjp_1726_;
}
else
{
lean_inc(v_snd_1725_);
lean_inc(v_fst_1724_);
lean_dec(v_a_1723_);
v___x_1727_ = lean_box(0);
v_isShared_1728_ = v_isSharedCheck_1837_;
goto v_resetjp_1726_;
}
v_resetjp_1726_:
{
uint32_t v___x_1729_; uint8_t v___x_1730_; 
v___x_1729_ = lean_unbox_uint32(v_fst_1724_);
v___x_1730_ = lean_uint32_dec_eq(v___x_1729_, v___x_1713_);
if (v___x_1730_ == 0)
{
lean_object* v___x_1731_; lean_object* v___x_1732_; 
lean_dec_ref(v_module_1711_);
lean_inc(v_snd_1725_);
lean_inc_ref(v_ctx_1654_);
lean_inc_ref(v_backend_1655_);
v___x_1731_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(v_backend_1655_, v_ctx_1654_, v_snd_1725_);
v___x_1732_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_1731_);
if (lean_obj_tag(v___x_1732_) == 0)
{
lean_object* v___x_1733_; lean_object* v___x_1734_; lean_object* v___x_1736_; 
lean_dec_ref_known(v___x_1732_, 1);
lean_inc_ref_n(v___x_1710_, 2);
lean_inc_ref(v_backend_1655_);
v___x_1733_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(v_backend_1655_, v___x_1710_, v_snd_1725_);
v___x_1734_ = lean_box(v___x_1730_);
if (v_isShared_1728_ == 0)
{
lean_ctor_set(v___x_1727_, 1, v___x_1734_);
lean_ctor_set(v___x_1727_, 0, v___x_1710_);
v___x_1736_ = v___x_1727_;
goto v_reusejp_1735_;
}
else
{
lean_object* v_reuseFailAlloc_1810_; 
v_reuseFailAlloc_1810_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1810_, 0, v___x_1710_);
lean_ctor_set(v_reuseFailAlloc_1810_, 1, v___x_1734_);
v___x_1736_ = v_reuseFailAlloc_1810_;
goto v_reusejp_1735_;
}
v_reusejp_1735_:
{
lean_object* v___x_1737_; size_t v_sz_1738_; size_t v___x_1739_; lean_object* v___x_1740_; 
v___x_1737_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1737_, 0, v_fst_1682_);
lean_ctor_set(v___x_1737_, 1, v___x_1736_);
v_sz_1738_ = lean_array_size(v___x_1733_);
v___x_1739_ = ((size_t)0ULL);
v___x_1740_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2(v___x_1710_, v___x_1733_, v_sz_1738_, v___x_1739_, v___x_1737_);
lean_dec_ref(v___x_1733_);
lean_dec_ref(v___x_1710_);
if (lean_obj_tag(v___x_1740_) == 0)
{
lean_object* v_a_1741_; lean_object* v_snd_1742_; lean_object* v_snd_1743_; uint8_t v___x_1744_; 
v_a_1741_ = lean_ctor_get(v___x_1740_, 0);
lean_inc(v_a_1741_);
lean_dec_ref_known(v___x_1740_, 1);
v_snd_1742_ = lean_ctor_get(v_a_1741_, 1);
lean_inc(v_snd_1742_);
v_snd_1743_ = lean_ctor_get(v_snd_1742_, 1);
lean_inc(v_snd_1743_);
v___x_1744_ = lean_unbox(v_snd_1743_);
if (v___x_1744_ == 0)
{
lean_object* v_fst_1745_; lean_object* v___x_1747_; uint8_t v_isShared_1748_; uint8_t v_isSharedCheck_1795_; 
v_fst_1745_ = lean_ctor_get(v_snd_1742_, 0);
v_isSharedCheck_1795_ = !lean_is_exclusive(v_snd_1742_);
if (v_isSharedCheck_1795_ == 0)
{
lean_object* v_unused_1796_; 
v_unused_1796_ = lean_ctor_get(v_snd_1742_, 1);
lean_dec(v_unused_1796_);
v___x_1747_ = v_snd_1742_;
v_isShared_1748_ = v_isSharedCheck_1795_;
goto v_resetjp_1746_;
}
else
{
lean_inc(v_fst_1745_);
lean_dec(v_snd_1742_);
v___x_1747_ = lean_box(0);
v_isShared_1748_ = v_isSharedCheck_1795_;
goto v_resetjp_1746_;
}
v_resetjp_1746_:
{
lean_object* v_fst_1749_; lean_object* v___x_1751_; uint8_t v_isShared_1752_; uint8_t v_isSharedCheck_1793_; 
v_fst_1749_ = lean_ctor_get(v_a_1741_, 0);
v_isSharedCheck_1793_ = !lean_is_exclusive(v_a_1741_);
if (v_isSharedCheck_1793_ == 0)
{
lean_object* v_unused_1794_; 
v_unused_1794_ = lean_ctor_get(v_a_1741_, 1);
lean_dec(v_unused_1794_);
v___x_1751_ = v_a_1741_;
v_isShared_1752_ = v_isSharedCheck_1793_;
goto v_resetjp_1750_;
}
else
{
lean_inc(v_fst_1749_);
lean_dec(v_a_1741_);
v___x_1751_ = lean_box(0);
v_isShared_1752_ = v_isSharedCheck_1793_;
goto v_resetjp_1750_;
}
v_resetjp_1750_:
{
lean_object* v_parts_1753_; lean_object* v___y_1755_; lean_object* v___x_1787_; lean_object* v___x_1788_; lean_object* v___x_1789_; uint8_t v___x_1790_; 
v_parts_1753_ = lean_ctor_get(v_fst_1745_, 3);
v___x_1787_ = lean_unsigned_to_nat(0u);
v___x_1788_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___closed__0));
v___x_1789_ = lean_array_get_size(v_parts_1753_);
v___x_1790_ = lean_nat_dec_lt(v___x_1787_, v___x_1789_);
if (v___x_1790_ == 0)
{
v___y_1755_ = v___x_1788_;
goto v___jp_1754_;
}
else
{
size_t v___x_1791_; lean_object* v___x_1792_; 
v___x_1791_ = lean_usize_of_nat(v___x_1789_);
v___x_1792_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6(v_parts_1753_, v___x_1739_, v___x_1791_, v___x_1788_);
v___y_1755_ = v___x_1792_;
goto v___jp_1754_;
}
v___jp_1754_:
{
lean_object* v___x_1756_; lean_object* v___x_1757_; lean_object* v___x_1758_; lean_object* v___x_1760_; 
v___x_1756_ = lean_array_to_list(v___y_1755_);
v___x_1757_ = lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(v___x_1756_);
v___x_1758_ = lean_box(v___x_1730_);
if (v_isShared_1748_ == 0)
{
lean_ctor_set(v___x_1747_, 1, v___x_1758_);
lean_ctor_set(v___x_1747_, 0, v_snd_1743_);
v___x_1760_ = v___x_1747_;
goto v_reusejp_1759_;
}
else
{
lean_object* v_reuseFailAlloc_1786_; 
v_reuseFailAlloc_1786_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1786_, 0, v_snd_1743_);
lean_ctor_set(v_reuseFailAlloc_1786_, 1, v___x_1758_);
v___x_1760_ = v_reuseFailAlloc_1786_;
goto v_reusejp_1759_;
}
v_reusejp_1759_:
{
lean_object* v___x_1762_; 
if (v_isShared_1752_ == 0)
{
lean_ctor_set(v___x_1751_, 1, v___x_1760_);
v___x_1762_ = v___x_1751_;
goto v_reusejp_1761_;
}
else
{
lean_object* v_reuseFailAlloc_1785_; 
v_reuseFailAlloc_1785_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1785_, 0, v_fst_1749_);
lean_ctor_set(v_reuseFailAlloc_1785_, 1, v___x_1760_);
v___x_1762_ = v_reuseFailAlloc_1785_;
goto v_reusejp_1761_;
}
v_reusejp_1761_:
{
uint32_t v___x_1763_; lean_object* v___x_1764_; 
v___x_1763_ = lean_unbox_uint32(v_fst_1724_);
lean_dec(v_fst_1724_);
lean_inc(v_snd_1725_);
lean_inc_ref(v_ctx_1654_);
lean_inc_ref(v_backend_1655_);
lean_inc(v_fst_1745_);
v___x_1764_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(v_fst_1745_, v_parts_1753_, v_backend_1655_, v_ctx_1654_, v___x_1763_, v_snd_1725_, v___x_1757_, v___x_1757_, v___x_1762_);
lean_dec(v___x_1757_);
if (lean_obj_tag(v___x_1764_) == 0)
{
lean_object* v_a_1765_; lean_object* v_snd_1766_; lean_object* v_snd_1767_; uint8_t v___x_1768_; 
v_a_1765_ = lean_ctor_get(v___x_1764_, 0);
lean_inc(v_a_1765_);
lean_dec_ref_known(v___x_1764_, 1);
v_snd_1766_ = lean_ctor_get(v_a_1765_, 1);
v_snd_1767_ = lean_ctor_get(v_snd_1766_, 1);
v___x_1768_ = lean_unbox(v_snd_1767_);
if (v___x_1768_ == 0)
{
lean_object* v_fst_1769_; lean_object* v___x_1770_; lean_object* v___x_1771_; 
v_fst_1769_ = lean_ctor_get(v_a_1765_, 0);
lean_inc(v_fst_1769_);
lean_dec(v_a_1765_);
v___x_1770_ = lean_box(0);
lean_inc_ref(v_backend_1655_);
v___x_1771_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1655_, v_fst_1745_, v_snd_1725_, v_fst_1690_, v_snd_1691_, v___x_1770_, v_fst_1769_, v___x_1730_);
lean_dec(v_snd_1725_);
v___y_1660_ = v___x_1771_;
goto v___jp_1659_;
}
else
{
lean_object* v_fst_1772_; lean_object* v_fst_1773_; lean_object* v___x_1774_; uint8_t v___x_1775_; lean_object* v___x_1776_; 
lean_inc(v_snd_1766_);
v_fst_1772_ = lean_ctor_get(v_a_1765_, 0);
lean_inc(v_fst_1772_);
lean_dec(v_a_1765_);
v_fst_1773_ = lean_ctor_get(v_snd_1766_, 0);
lean_inc(v_fst_1773_);
lean_dec(v_snd_1766_);
v___x_1774_ = lean_box(0);
v___x_1775_ = lean_unbox(v_fst_1773_);
lean_dec(v_fst_1773_);
lean_inc_ref(v_backend_1655_);
v___x_1776_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1655_, v_fst_1745_, v_snd_1725_, v_fst_1690_, v_snd_1691_, v___x_1774_, v_fst_1772_, v___x_1775_);
lean_dec(v_snd_1725_);
v___y_1660_ = v___x_1776_;
goto v___jp_1659_;
}
}
else
{
lean_object* v_a_1777_; lean_object* v___x_1779_; uint8_t v_isShared_1780_; uint8_t v_isSharedCheck_1784_; 
lean_dec(v_fst_1745_);
lean_dec(v_snd_1725_);
lean_dec(v_fst_1690_);
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1777_ = lean_ctor_get(v___x_1764_, 0);
v_isSharedCheck_1784_ = !lean_is_exclusive(v___x_1764_);
if (v_isSharedCheck_1784_ == 0)
{
v___x_1779_ = v___x_1764_;
v_isShared_1780_ = v_isSharedCheck_1784_;
goto v_resetjp_1778_;
}
else
{
lean_inc(v_a_1777_);
lean_dec(v___x_1764_);
v___x_1779_ = lean_box(0);
v_isShared_1780_ = v_isSharedCheck_1784_;
goto v_resetjp_1778_;
}
v_resetjp_1778_:
{
lean_object* v___x_1782_; 
if (v_isShared_1780_ == 0)
{
v___x_1782_ = v___x_1779_;
goto v_reusejp_1781_;
}
else
{
lean_object* v_reuseFailAlloc_1783_; 
v_reuseFailAlloc_1783_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1783_, 0, v_a_1777_);
v___x_1782_ = v_reuseFailAlloc_1783_;
goto v_reusejp_1781_;
}
v_reusejp_1781_:
{
return v___x_1782_;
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
lean_object* v_fst_1797_; lean_object* v_fst_1798_; lean_object* v___x_1799_; uint8_t v___x_1800_; lean_object* v___x_1801_; 
lean_dec(v_fst_1724_);
v_fst_1797_ = lean_ctor_get(v_a_1741_, 0);
lean_inc(v_fst_1797_);
lean_dec(v_a_1741_);
v_fst_1798_ = lean_ctor_get(v_snd_1742_, 0);
lean_inc(v_fst_1798_);
lean_dec(v_snd_1742_);
v___x_1799_ = lean_box(0);
v___x_1800_ = lean_unbox(v_snd_1743_);
lean_dec(v_snd_1743_);
lean_inc_ref(v_backend_1655_);
v___x_1801_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1655_, v_fst_1798_, v_snd_1725_, v_fst_1690_, v_snd_1691_, v___x_1799_, v_fst_1797_, v___x_1800_);
lean_dec(v_snd_1725_);
v___y_1660_ = v___x_1801_;
goto v___jp_1659_;
}
}
else
{
lean_object* v_a_1802_; lean_object* v___x_1804_; uint8_t v_isShared_1805_; uint8_t v_isSharedCheck_1809_; 
lean_dec(v_snd_1725_);
lean_dec(v_fst_1724_);
lean_dec(v_fst_1690_);
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1802_ = lean_ctor_get(v___x_1740_, 0);
v_isSharedCheck_1809_ = !lean_is_exclusive(v___x_1740_);
if (v_isSharedCheck_1809_ == 0)
{
v___x_1804_ = v___x_1740_;
v_isShared_1805_ = v_isSharedCheck_1809_;
goto v_resetjp_1803_;
}
else
{
lean_inc(v_a_1802_);
lean_dec(v___x_1740_);
v___x_1804_ = lean_box(0);
v_isShared_1805_ = v_isSharedCheck_1809_;
goto v_resetjp_1803_;
}
v_resetjp_1803_:
{
lean_object* v___x_1807_; 
if (v_isShared_1805_ == 0)
{
v___x_1807_ = v___x_1804_;
goto v_reusejp_1806_;
}
else
{
lean_object* v_reuseFailAlloc_1808_; 
v_reuseFailAlloc_1808_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1808_, 0, v_a_1802_);
v___x_1807_ = v_reuseFailAlloc_1808_;
goto v_reusejp_1806_;
}
v_reusejp_1806_:
{
return v___x_1807_;
}
}
}
}
}
else
{
lean_object* v_a_1811_; lean_object* v___x_1813_; uint8_t v_isShared_1814_; uint8_t v_isSharedCheck_1818_; 
lean_del_object(v___x_1727_);
lean_dec(v_snd_1725_);
lean_dec(v_fst_1724_);
lean_dec_ref(v___x_1710_);
lean_dec(v_fst_1690_);
lean_dec(v_fst_1682_);
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1811_ = lean_ctor_get(v___x_1732_, 0);
v_isSharedCheck_1818_ = !lean_is_exclusive(v___x_1732_);
if (v_isSharedCheck_1818_ == 0)
{
v___x_1813_ = v___x_1732_;
v_isShared_1814_ = v_isSharedCheck_1818_;
goto v_resetjp_1812_;
}
else
{
lean_inc(v_a_1811_);
lean_dec(v___x_1732_);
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
v_reuseFailAlloc_1817_ = lean_alloc_ctor(1, 1, 0);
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
}
else
{
lean_object* v___x_1820_; uint8_t v_isShared_1821_; uint8_t v_isSharedCheck_1834_; 
lean_inc_ref(v_rejected_1708_);
lean_inc_ref(v_modules_1707_);
lean_dec(v_snd_1725_);
lean_dec(v_fst_1724_);
lean_dec(v_fst_1690_);
v_isSharedCheck_1834_ = !lean_is_exclusive(v_fst_1682_);
if (v_isSharedCheck_1834_ == 0)
{
lean_object* v_unused_1835_; lean_object* v_unused_1836_; 
v_unused_1835_ = lean_ctor_get(v_fst_1682_, 1);
lean_dec(v_unused_1835_);
v_unused_1836_ = lean_ctor_get(v_fst_1682_, 0);
lean_dec(v_unused_1836_);
v___x_1820_ = v_fst_1682_;
v_isShared_1821_ = v_isSharedCheck_1834_;
goto v_resetjp_1819_;
}
else
{
lean_dec(v_fst_1682_);
v___x_1820_ = lean_box(0);
v_isShared_1821_ = v_isSharedCheck_1834_;
goto v_resetjp_1819_;
}
v_resetjp_1819_:
{
lean_object* v___x_1822_; lean_object* v___x_1823_; lean_object* v___x_1825_; 
v___x_1822_ = lean_box(0);
v___x_1823_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_modules_1707_, v_module_1711_, v___x_1822_);
if (v_isShared_1821_ == 0)
{
lean_ctor_set(v___x_1820_, 0, v___x_1823_);
v___x_1825_ = v___x_1820_;
goto v_reusejp_1824_;
}
else
{
lean_object* v_reuseFailAlloc_1833_; 
v_reuseFailAlloc_1833_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1833_, 0, v___x_1823_);
lean_ctor_set(v_reuseFailAlloc_1833_, 1, v_rejected_1708_);
v___x_1825_ = v_reuseFailAlloc_1833_;
goto v_reusejp_1824_;
}
v_reusejp_1824_:
{
lean_object* v___x_1826_; lean_object* v___x_1828_; 
v___x_1826_ = lean_box(v___x_1714_);
if (v_isShared_1728_ == 0)
{
lean_ctor_set(v___x_1727_, 1, v_snd_1691_);
lean_ctor_set(v___x_1727_, 0, v___x_1826_);
v___x_1828_ = v___x_1727_;
goto v_reusejp_1827_;
}
else
{
lean_object* v_reuseFailAlloc_1832_; 
v_reuseFailAlloc_1832_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1832_, 0, v___x_1826_);
lean_ctor_set(v_reuseFailAlloc_1832_, 1, v_snd_1691_);
v___x_1828_ = v_reuseFailAlloc_1832_;
goto v_reusejp_1827_;
}
v_reusejp_1827_:
{
lean_object* v___x_1829_; lean_object* v___x_1830_; 
v___x_1829_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1829_, 0, v___x_1710_);
lean_ctor_set(v___x_1829_, 1, v___x_1828_);
v___x_1830_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1830_, 0, v___x_1825_);
lean_ctor_set(v___x_1830_, 1, v___x_1829_);
v_a_1657_ = v___x_1830_;
goto _start;
}
}
}
}
}
}
else
{
lean_object* v_a_1838_; lean_object* v___x_1840_; uint8_t v_isShared_1841_; uint8_t v_isSharedCheck_1845_; 
lean_dec_ref(v_module_1711_);
lean_dec_ref(v___x_1710_);
lean_dec(v_fst_1690_);
lean_dec(v_fst_1682_);
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1838_ = lean_ctor_get(v___x_1722_, 0);
v_isSharedCheck_1845_ = !lean_is_exclusive(v___x_1722_);
if (v_isSharedCheck_1845_ == 0)
{
v___x_1840_ = v___x_1722_;
v_isShared_1841_ = v_isSharedCheck_1845_;
goto v_resetjp_1839_;
}
else
{
lean_inc(v_a_1838_);
lean_dec(v___x_1722_);
v___x_1840_ = lean_box(0);
v_isShared_1841_ = v_isSharedCheck_1845_;
goto v_resetjp_1839_;
}
v_resetjp_1839_:
{
lean_object* v___x_1843_; 
if (v_isShared_1841_ == 0)
{
v___x_1843_ = v___x_1840_;
goto v_reusejp_1842_;
}
else
{
lean_object* v_reuseFailAlloc_1844_; 
v_reuseFailAlloc_1844_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1844_, 0, v_a_1838_);
v___x_1843_ = v_reuseFailAlloc_1844_;
goto v_reusejp_1842_;
}
v_reusejp_1842_:
{
return v___x_1843_;
}
}
}
}
else
{
lean_object* v_a_1846_; lean_object* v___x_1848_; uint8_t v_isShared_1849_; uint8_t v_isSharedCheck_1853_; 
lean_dec_ref(v_module_1711_);
lean_dec_ref(v___x_1710_);
lean_dec(v_fst_1690_);
lean_dec(v_fst_1682_);
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
v_a_1846_ = lean_ctor_get(v___x_1717_, 0);
v_isSharedCheck_1853_ = !lean_is_exclusive(v___x_1717_);
if (v_isSharedCheck_1853_ == 0)
{
v___x_1848_ = v___x_1717_;
v_isShared_1849_ = v_isSharedCheck_1853_;
goto v_resetjp_1847_;
}
else
{
lean_inc(v_a_1846_);
lean_dec(v___x_1717_);
v___x_1848_ = lean_box(0);
v_isShared_1849_ = v_isSharedCheck_1853_;
goto v_resetjp_1847_;
}
v_resetjp_1847_:
{
lean_object* v___x_1851_; 
if (v_isShared_1849_ == 0)
{
v___x_1851_ = v___x_1848_;
goto v_reusejp_1850_;
}
else
{
lean_object* v_reuseFailAlloc_1852_; 
v_reuseFailAlloc_1852_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1852_, 0, v_a_1846_);
v___x_1851_ = v_reuseFailAlloc_1852_;
goto v_reusejp_1850_;
}
v_reusejp_1850_:
{
return v___x_1851_;
}
}
}
}
else
{
lean_dec_ref(v_backend_1655_);
lean_dec_ref(v_ctx_1654_);
goto v___jp_1695_;
}
}
v___jp_1695_:
{
lean_object* v___x_1697_; 
if (v_isShared_1694_ == 0)
{
v___x_1697_ = v___x_1693_;
goto v_reusejp_1696_;
}
else
{
lean_object* v_reuseFailAlloc_1705_; 
v_reuseFailAlloc_1705_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1705_, 0, v_fst_1690_);
lean_ctor_set(v_reuseFailAlloc_1705_, 1, v_snd_1691_);
v___x_1697_ = v_reuseFailAlloc_1705_;
goto v_reusejp_1696_;
}
v_reusejp_1696_:
{
lean_object* v___x_1699_; 
if (v_isShared_1689_ == 0)
{
lean_ctor_set(v___x_1688_, 1, v___x_1697_);
v___x_1699_ = v___x_1688_;
goto v_reusejp_1698_;
}
else
{
lean_object* v_reuseFailAlloc_1704_; 
v_reuseFailAlloc_1704_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1704_, 0, v_fst_1686_);
lean_ctor_set(v_reuseFailAlloc_1704_, 1, v___x_1697_);
v___x_1699_ = v_reuseFailAlloc_1704_;
goto v_reusejp_1698_;
}
v_reusejp_1698_:
{
lean_object* v___x_1701_; 
if (v_isShared_1685_ == 0)
{
lean_ctor_set(v___x_1684_, 1, v___x_1699_);
v___x_1701_ = v___x_1684_;
goto v_reusejp_1700_;
}
else
{
lean_object* v_reuseFailAlloc_1703_; 
v_reuseFailAlloc_1703_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1703_, 0, v_fst_1682_);
lean_ctor_set(v_reuseFailAlloc_1703_, 1, v___x_1699_);
v___x_1701_ = v_reuseFailAlloc_1703_;
goto v_reusejp_1700_;
}
v_reusejp_1700_:
{
lean_object* v___x_1702_; 
v___x_1702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1702_, 0, v___x_1701_);
return v___x_1702_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___boxed(lean_object* v_ctx_1859_, lean_object* v_backend_1860_, lean_object* v_fst_1861_, lean_object* v_a_1862_, lean_object* v___y_1863_){
_start:
{
uint32_t v_fst_13718__boxed_1864_; lean_object* v_res_1865_; 
v_fst_13718__boxed_1864_ = lean_unbox_uint32(v_fst_1861_);
lean_dec(v_fst_1861_);
v_res_1865_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(v_ctx_1859_, v_backend_1860_, v_fst_13718__boxed_1864_, v_a_1862_);
return v_res_1865_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(lean_object* v_ctx_1866_, lean_object* v_backend_1867_, uint32_t v_fst_1868_, lean_object* v_a_1869_){
_start:
{
lean_object* v___y_1872_; lean_object* v_snd_1892_; lean_object* v_snd_1893_; lean_object* v_fst_1894_; lean_object* v___x_1896_; uint8_t v_isShared_1897_; uint8_t v_isSharedCheck_2071_; 
v_snd_1892_ = lean_ctor_get(v_a_1869_, 1);
lean_inc(v_snd_1892_);
v_snd_1893_ = lean_ctor_get(v_snd_1892_, 1);
lean_inc(v_snd_1893_);
v_fst_1894_ = lean_ctor_get(v_a_1869_, 0);
v_isSharedCheck_2071_ = !lean_is_exclusive(v_a_1869_);
if (v_isSharedCheck_2071_ == 0)
{
lean_object* v_unused_2072_; 
v_unused_2072_ = lean_ctor_get(v_a_1869_, 1);
lean_dec(v_unused_2072_);
v___x_1896_ = v_a_1869_;
v_isShared_1897_ = v_isSharedCheck_2071_;
goto v_resetjp_1895_;
}
else
{
lean_inc(v_fst_1894_);
lean_dec(v_a_1869_);
v___x_1896_ = lean_box(0);
v_isShared_1897_ = v_isSharedCheck_2071_;
goto v_resetjp_1895_;
}
v___jp_1871_:
{
if (lean_obj_tag(v___y_1872_) == 0)
{
lean_object* v_a_1873_; lean_object* v___x_1875_; uint8_t v_isShared_1876_; uint8_t v_isSharedCheck_1883_; 
v_a_1873_ = lean_ctor_get(v___y_1872_, 0);
v_isSharedCheck_1883_ = !lean_is_exclusive(v___y_1872_);
if (v_isSharedCheck_1883_ == 0)
{
v___x_1875_ = v___y_1872_;
v_isShared_1876_ = v_isSharedCheck_1883_;
goto v_resetjp_1874_;
}
else
{
lean_inc(v_a_1873_);
lean_dec(v___y_1872_);
v___x_1875_ = lean_box(0);
v_isShared_1876_ = v_isSharedCheck_1883_;
goto v_resetjp_1874_;
}
v_resetjp_1874_:
{
if (lean_obj_tag(v_a_1873_) == 0)
{
lean_object* v_a_1877_; lean_object* v___x_1879_; 
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_1877_ = lean_ctor_get(v_a_1873_, 0);
lean_inc(v_a_1877_);
lean_dec_ref_known(v_a_1873_, 1);
if (v_isShared_1876_ == 0)
{
lean_ctor_set(v___x_1875_, 0, v_a_1877_);
v___x_1879_ = v___x_1875_;
goto v_reusejp_1878_;
}
else
{
lean_object* v_reuseFailAlloc_1880_; 
v_reuseFailAlloc_1880_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1880_, 0, v_a_1877_);
v___x_1879_ = v_reuseFailAlloc_1880_;
goto v_reusejp_1878_;
}
v_reusejp_1878_:
{
return v___x_1879_;
}
}
else
{
lean_object* v_a_1881_; lean_object* v___x_1882_; 
lean_del_object(v___x_1875_);
v_a_1881_ = lean_ctor_get(v_a_1873_, 0);
lean_inc(v_a_1881_);
lean_dec_ref_known(v_a_1873_, 1);
v___x_1882_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(v_ctx_1866_, v_backend_1867_, v_fst_1868_, v_a_1881_);
return v___x_1882_;
}
}
}
else
{
lean_object* v_a_1884_; lean_object* v___x_1886_; uint8_t v_isShared_1887_; uint8_t v_isSharedCheck_1891_; 
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_1884_ = lean_ctor_get(v___y_1872_, 0);
v_isSharedCheck_1891_ = !lean_is_exclusive(v___y_1872_);
if (v_isSharedCheck_1891_ == 0)
{
v___x_1886_ = v___y_1872_;
v_isShared_1887_ = v_isSharedCheck_1891_;
goto v_resetjp_1885_;
}
else
{
lean_inc(v_a_1884_);
lean_dec(v___y_1872_);
v___x_1886_ = lean_box(0);
v_isShared_1887_ = v_isSharedCheck_1891_;
goto v_resetjp_1885_;
}
v_resetjp_1885_:
{
lean_object* v___x_1889_; 
if (v_isShared_1887_ == 0)
{
v___x_1889_ = v___x_1886_;
goto v_reusejp_1888_;
}
else
{
lean_object* v_reuseFailAlloc_1890_; 
v_reuseFailAlloc_1890_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1890_, 0, v_a_1884_);
v___x_1889_ = v_reuseFailAlloc_1890_;
goto v_reusejp_1888_;
}
v_reusejp_1888_:
{
return v___x_1889_;
}
}
}
}
v_resetjp_1895_:
{
lean_object* v_fst_1898_; lean_object* v___x_1900_; uint8_t v_isShared_1901_; uint8_t v_isSharedCheck_2069_; 
v_fst_1898_ = lean_ctor_get(v_snd_1892_, 0);
v_isSharedCheck_2069_ = !lean_is_exclusive(v_snd_1892_);
if (v_isSharedCheck_2069_ == 0)
{
lean_object* v_unused_2070_; 
v_unused_2070_ = lean_ctor_get(v_snd_1892_, 1);
lean_dec(v_unused_2070_);
v___x_1900_ = v_snd_1892_;
v_isShared_1901_ = v_isSharedCheck_2069_;
goto v_resetjp_1899_;
}
else
{
lean_inc(v_fst_1898_);
lean_dec(v_snd_1892_);
v___x_1900_ = lean_box(0);
v_isShared_1901_ = v_isSharedCheck_2069_;
goto v_resetjp_1899_;
}
v_resetjp_1899_:
{
lean_object* v_fst_1902_; lean_object* v_snd_1903_; lean_object* v___x_1905_; uint8_t v_isShared_1906_; uint8_t v_isSharedCheck_2068_; 
v_fst_1902_ = lean_ctor_get(v_snd_1893_, 0);
v_snd_1903_ = lean_ctor_get(v_snd_1893_, 1);
v_isSharedCheck_2068_ = !lean_is_exclusive(v_snd_1893_);
if (v_isSharedCheck_2068_ == 0)
{
v___x_1905_ = v_snd_1893_;
v_isShared_1906_ = v_isSharedCheck_2068_;
goto v_resetjp_1904_;
}
else
{
lean_inc(v_snd_1903_);
lean_inc(v_fst_1902_);
lean_dec(v_snd_1893_);
v___x_1905_ = lean_box(0);
v_isShared_1906_ = v_isSharedCheck_2068_;
goto v_resetjp_1904_;
}
v_resetjp_1904_:
{
uint8_t v___x_1918_; 
v___x_1918_ = lean_unbox(v_fst_1902_);
if (v___x_1918_ == 0)
{
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
goto v___jp_1907_;
}
else
{
if (lean_obj_tag(v_snd_1903_) == 0)
{
lean_object* v_modules_1919_; lean_object* v_rejected_1920_; lean_object* v_workspace_1921_; lean_object* v___x_1922_; lean_object* v_module_1923_; lean_object* v_path_1924_; uint32_t v___x_1925_; uint8_t v___x_1926_; lean_object* v___x_1927_; lean_object* v___x_1928_; lean_object* v___x_1929_; 
lean_del_object(v___x_1905_);
lean_del_object(v___x_1900_);
lean_del_object(v___x_1896_);
v_modules_1919_ = lean_ctor_get(v_fst_1894_, 0);
v_rejected_1920_ = lean_ctor_get(v_fst_1894_, 1);
v_workspace_1921_ = lean_ctor_get(v_ctx_1866_, 4);
v___x_1922_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(v_fst_1898_, v_rejected_1920_);
v_module_1923_ = lean_ctor_get(v___x_1922_, 0);
lean_inc_ref(v_module_1923_);
v_path_1924_ = lean_ctor_get(v___x_1922_, 1);
lean_inc_ref(v_path_1924_);
v___x_1925_ = 0;
v___x_1926_ = lean_uint32_dec_eq(v_fst_1868_, v___x_1925_);
lean_inc_ref(v_workspace_1921_);
v___x_1927_ = l_System_FilePath_join(v_workspace_1921_, v_path_1924_);
lean_inc_ref(v___x_1922_);
v___x_1928_ = lp_leanfran_x2dcpp_Leanfran_Embed_ModelModule_source(v___x_1922_);
v___x_1929_ = lp_leanfran_x2dcpp_Leanfran_Embed_writeChanged(v___x_1927_, v___x_1928_);
if (lean_obj_tag(v___x_1929_) == 0)
{
lean_object* v___x_1930_; lean_object* v___x_1931_; lean_object* v___x_1932_; lean_object* v___x_1933_; lean_object* v___x_1934_; lean_object* v___x_1935_; lean_object* v___x_1936_; 
lean_dec_ref_known(v___x_1929_, 1);
v___x_1930_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0___closed__0));
v___x_1931_ = lean_string_append(v___x_1930_, v_module_1923_);
v___x_1932_ = lean_unsigned_to_nat(2u);
v___x_1933_ = lean_mk_empty_array_with_capacity(v___x_1932_);
lean_dec_ref(v___x_1933_);
v___x_1934_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg___closed__0);
v___x_1935_ = lean_array_push(v___x_1934_, v___x_1931_);
lean_inc_ref(v_ctx_1866_);
v___x_1936_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_1866_, v___x_1935_);
lean_dec_ref(v___x_1935_);
if (lean_obj_tag(v___x_1936_) == 0)
{
lean_object* v_a_1937_; lean_object* v_fst_1938_; lean_object* v_snd_1939_; lean_object* v___x_1941_; uint8_t v_isShared_1942_; uint8_t v_isSharedCheck_2051_; 
v_a_1937_ = lean_ctor_get(v___x_1936_, 0);
lean_inc(v_a_1937_);
lean_dec_ref_known(v___x_1936_, 1);
v_fst_1938_ = lean_ctor_get(v_a_1937_, 0);
v_snd_1939_ = lean_ctor_get(v_a_1937_, 1);
v_isSharedCheck_2051_ = !lean_is_exclusive(v_a_1937_);
if (v_isSharedCheck_2051_ == 0)
{
v___x_1941_ = v_a_1937_;
v_isShared_1942_ = v_isSharedCheck_2051_;
goto v_resetjp_1940_;
}
else
{
lean_inc(v_snd_1939_);
lean_inc(v_fst_1938_);
lean_dec(v_a_1937_);
v___x_1941_ = lean_box(0);
v_isShared_1942_ = v_isSharedCheck_2051_;
goto v_resetjp_1940_;
}
v_resetjp_1940_:
{
uint32_t v___x_1943_; uint8_t v___x_1944_; 
v___x_1943_ = lean_unbox_uint32(v_fst_1938_);
v___x_1944_ = lean_uint32_dec_eq(v___x_1943_, v___x_1925_);
if (v___x_1944_ == 0)
{
lean_object* v___x_1945_; lean_object* v___x_1946_; 
lean_dec_ref(v_module_1923_);
lean_inc(v_snd_1939_);
lean_inc_ref(v_ctx_1866_);
lean_inc_ref(v_backend_1867_);
v___x_1945_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_proofOutput(v_backend_1867_, v_ctx_1866_, v_snd_1939_);
v___x_1946_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_1945_);
if (lean_obj_tag(v___x_1946_) == 0)
{
lean_object* v___x_1947_; lean_object* v___x_1948_; lean_object* v___x_1950_; 
lean_dec_ref_known(v___x_1946_, 1);
lean_inc_ref_n(v___x_1922_, 2);
lean_inc_ref(v_backend_1867_);
v___x_1947_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_errors(v_backend_1867_, v___x_1922_, v_snd_1939_);
v___x_1948_ = lean_box(v___x_1944_);
if (v_isShared_1942_ == 0)
{
lean_ctor_set(v___x_1941_, 1, v___x_1948_);
lean_ctor_set(v___x_1941_, 0, v___x_1922_);
v___x_1950_ = v___x_1941_;
goto v_reusejp_1949_;
}
else
{
lean_object* v_reuseFailAlloc_2024_; 
v_reuseFailAlloc_2024_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2024_, 0, v___x_1922_);
lean_ctor_set(v_reuseFailAlloc_2024_, 1, v___x_1948_);
v___x_1950_ = v_reuseFailAlloc_2024_;
goto v_reusejp_1949_;
}
v_reusejp_1949_:
{
lean_object* v___x_1951_; size_t v_sz_1952_; size_t v___x_1953_; lean_object* v___x_1954_; 
v___x_1951_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1951_, 0, v_fst_1894_);
lean_ctor_set(v___x_1951_, 1, v___x_1950_);
v_sz_1952_ = lean_array_size(v___x_1947_);
v___x_1953_ = ((size_t)0ULL);
v___x_1954_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__2(v___x_1922_, v___x_1947_, v_sz_1952_, v___x_1953_, v___x_1951_);
lean_dec_ref(v___x_1947_);
lean_dec_ref(v___x_1922_);
if (lean_obj_tag(v___x_1954_) == 0)
{
lean_object* v_a_1955_; lean_object* v_snd_1956_; lean_object* v_snd_1957_; uint8_t v___x_1958_; 
v_a_1955_ = lean_ctor_get(v___x_1954_, 0);
lean_inc(v_a_1955_);
lean_dec_ref_known(v___x_1954_, 1);
v_snd_1956_ = lean_ctor_get(v_a_1955_, 1);
lean_inc(v_snd_1956_);
v_snd_1957_ = lean_ctor_get(v_snd_1956_, 1);
lean_inc(v_snd_1957_);
v___x_1958_ = lean_unbox(v_snd_1957_);
if (v___x_1958_ == 0)
{
lean_object* v_fst_1959_; lean_object* v___x_1961_; uint8_t v_isShared_1962_; uint8_t v_isSharedCheck_2009_; 
v_fst_1959_ = lean_ctor_get(v_snd_1956_, 0);
v_isSharedCheck_2009_ = !lean_is_exclusive(v_snd_1956_);
if (v_isSharedCheck_2009_ == 0)
{
lean_object* v_unused_2010_; 
v_unused_2010_ = lean_ctor_get(v_snd_1956_, 1);
lean_dec(v_unused_2010_);
v___x_1961_ = v_snd_1956_;
v_isShared_1962_ = v_isSharedCheck_2009_;
goto v_resetjp_1960_;
}
else
{
lean_inc(v_fst_1959_);
lean_dec(v_snd_1956_);
v___x_1961_ = lean_box(0);
v_isShared_1962_ = v_isSharedCheck_2009_;
goto v_resetjp_1960_;
}
v_resetjp_1960_:
{
lean_object* v_fst_1963_; lean_object* v___x_1965_; uint8_t v_isShared_1966_; uint8_t v_isSharedCheck_2007_; 
v_fst_1963_ = lean_ctor_get(v_a_1955_, 0);
v_isSharedCheck_2007_ = !lean_is_exclusive(v_a_1955_);
if (v_isSharedCheck_2007_ == 0)
{
lean_object* v_unused_2008_; 
v_unused_2008_ = lean_ctor_get(v_a_1955_, 1);
lean_dec(v_unused_2008_);
v___x_1965_ = v_a_1955_;
v_isShared_1966_ = v_isSharedCheck_2007_;
goto v_resetjp_1964_;
}
else
{
lean_inc(v_fst_1963_);
lean_dec(v_a_1955_);
v___x_1965_ = lean_box(0);
v_isShared_1966_ = v_isSharedCheck_2007_;
goto v_resetjp_1964_;
}
v_resetjp_1964_:
{
lean_object* v_parts_1967_; lean_object* v___y_1969_; lean_object* v___x_2001_; lean_object* v___x_2002_; lean_object* v___x_2003_; uint8_t v___x_2004_; 
v_parts_1967_ = lean_ctor_get(v_fst_1959_, 3);
v___x_2001_ = lean_unsigned_to_nat(0u);
v___x_2002_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg___closed__0));
v___x_2003_ = lean_array_get_size(v_parts_1967_);
v___x_2004_ = lean_nat_dec_lt(v___x_2001_, v___x_2003_);
if (v___x_2004_ == 0)
{
v___y_1969_ = v___x_2002_;
goto v___jp_1968_;
}
else
{
size_t v___x_2005_; lean_object* v___x_2006_; 
v___x_2005_ = lean_usize_of_nat(v___x_2003_);
v___x_2006_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__6(v_parts_1967_, v___x_1953_, v___x_2005_, v___x_2002_);
v___y_1969_ = v___x_2006_;
goto v___jp_1968_;
}
v___jp_1968_:
{
lean_object* v___x_1970_; lean_object* v___x_1971_; lean_object* v___x_1972_; lean_object* v___x_1974_; 
v___x_1970_ = lean_array_to_list(v___y_1969_);
v___x_1971_ = lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Embed_Models_build_spec__4(v___x_1970_);
v___x_1972_ = lean_box(v___x_1944_);
if (v_isShared_1962_ == 0)
{
lean_ctor_set(v___x_1961_, 1, v___x_1972_);
lean_ctor_set(v___x_1961_, 0, v_snd_1957_);
v___x_1974_ = v___x_1961_;
goto v_reusejp_1973_;
}
else
{
lean_object* v_reuseFailAlloc_2000_; 
v_reuseFailAlloc_2000_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2000_, 0, v_snd_1957_);
lean_ctor_set(v_reuseFailAlloc_2000_, 1, v___x_1972_);
v___x_1974_ = v_reuseFailAlloc_2000_;
goto v_reusejp_1973_;
}
v_reusejp_1973_:
{
lean_object* v___x_1976_; 
if (v_isShared_1966_ == 0)
{
lean_ctor_set(v___x_1965_, 1, v___x_1974_);
v___x_1976_ = v___x_1965_;
goto v_reusejp_1975_;
}
else
{
lean_object* v_reuseFailAlloc_1999_; 
v_reuseFailAlloc_1999_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1999_, 0, v_fst_1963_);
lean_ctor_set(v_reuseFailAlloc_1999_, 1, v___x_1974_);
v___x_1976_ = v_reuseFailAlloc_1999_;
goto v_reusejp_1975_;
}
v_reusejp_1975_:
{
uint32_t v___x_1977_; lean_object* v___x_1978_; 
v___x_1977_ = lean_unbox_uint32(v_fst_1938_);
lean_dec(v_fst_1938_);
lean_inc(v_snd_1939_);
lean_inc_ref(v_ctx_1866_);
lean_inc_ref(v_backend_1867_);
lean_inc(v_fst_1959_);
v___x_1978_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(v_fst_1959_, v_parts_1967_, v_backend_1867_, v_ctx_1866_, v___x_1977_, v_snd_1939_, v___x_1971_, v___x_1971_, v___x_1976_);
lean_dec(v___x_1971_);
if (lean_obj_tag(v___x_1978_) == 0)
{
lean_object* v_a_1979_; lean_object* v_snd_1980_; lean_object* v_snd_1981_; uint8_t v___x_1982_; 
v_a_1979_ = lean_ctor_get(v___x_1978_, 0);
lean_inc(v_a_1979_);
lean_dec_ref_known(v___x_1978_, 1);
v_snd_1980_ = lean_ctor_get(v_a_1979_, 1);
v_snd_1981_ = lean_ctor_get(v_snd_1980_, 1);
v___x_1982_ = lean_unbox(v_snd_1981_);
if (v___x_1982_ == 0)
{
lean_object* v_fst_1983_; lean_object* v___x_1984_; lean_object* v___x_1985_; 
v_fst_1983_ = lean_ctor_get(v_a_1979_, 0);
lean_inc(v_fst_1983_);
lean_dec(v_a_1979_);
v___x_1984_ = lean_box(0);
lean_inc_ref(v_backend_1867_);
v___x_1985_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1867_, v_fst_1959_, v_snd_1939_, v_fst_1902_, v_snd_1903_, v___x_1984_, v_fst_1983_, v___x_1944_);
lean_dec(v_snd_1939_);
v___y_1872_ = v___x_1985_;
goto v___jp_1871_;
}
else
{
lean_object* v_fst_1986_; lean_object* v_fst_1987_; lean_object* v___x_1988_; uint8_t v___x_1989_; lean_object* v___x_1990_; 
lean_inc(v_snd_1980_);
v_fst_1986_ = lean_ctor_get(v_a_1979_, 0);
lean_inc(v_fst_1986_);
lean_dec(v_a_1979_);
v_fst_1987_ = lean_ctor_get(v_snd_1980_, 0);
lean_inc(v_fst_1987_);
lean_dec(v_snd_1980_);
v___x_1988_ = lean_box(0);
v___x_1989_ = lean_unbox(v_fst_1987_);
lean_dec(v_fst_1987_);
lean_inc_ref(v_backend_1867_);
v___x_1990_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1867_, v_fst_1959_, v_snd_1939_, v_fst_1902_, v_snd_1903_, v___x_1988_, v_fst_1986_, v___x_1989_);
lean_dec(v_snd_1939_);
v___y_1872_ = v___x_1990_;
goto v___jp_1871_;
}
}
else
{
lean_object* v_a_1991_; lean_object* v___x_1993_; uint8_t v_isShared_1994_; uint8_t v_isSharedCheck_1998_; 
lean_dec(v_fst_1959_);
lean_dec(v_snd_1939_);
lean_dec(v_fst_1902_);
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_1991_ = lean_ctor_get(v___x_1978_, 0);
v_isSharedCheck_1998_ = !lean_is_exclusive(v___x_1978_);
if (v_isSharedCheck_1998_ == 0)
{
v___x_1993_ = v___x_1978_;
v_isShared_1994_ = v_isSharedCheck_1998_;
goto v_resetjp_1992_;
}
else
{
lean_inc(v_a_1991_);
lean_dec(v___x_1978_);
v___x_1993_ = lean_box(0);
v_isShared_1994_ = v_isSharedCheck_1998_;
goto v_resetjp_1992_;
}
v_resetjp_1992_:
{
lean_object* v___x_1996_; 
if (v_isShared_1994_ == 0)
{
v___x_1996_ = v___x_1993_;
goto v_reusejp_1995_;
}
else
{
lean_object* v_reuseFailAlloc_1997_; 
v_reuseFailAlloc_1997_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1997_, 0, v_a_1991_);
v___x_1996_ = v_reuseFailAlloc_1997_;
goto v_reusejp_1995_;
}
v_reusejp_1995_:
{
return v___x_1996_;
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
lean_object* v_fst_2011_; lean_object* v_fst_2012_; lean_object* v___x_2013_; uint8_t v___x_2014_; lean_object* v___x_2015_; 
lean_dec(v_fst_1938_);
v_fst_2011_ = lean_ctor_get(v_a_1955_, 0);
lean_inc(v_fst_2011_);
lean_dec(v_a_1955_);
v_fst_2012_ = lean_ctor_get(v_snd_1956_, 0);
lean_inc(v_fst_2012_);
lean_dec(v_snd_1956_);
v___x_2013_ = lean_box(0);
v___x_2014_ = lean_unbox(v_snd_1957_);
lean_dec(v_snd_1957_);
lean_inc_ref(v_backend_1867_);
v___x_2015_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___lam__0(v_backend_1867_, v_fst_2012_, v_snd_1939_, v_fst_1902_, v_snd_1903_, v___x_2013_, v_fst_2011_, v___x_2014_);
lean_dec(v_snd_1939_);
v___y_1872_ = v___x_2015_;
goto v___jp_1871_;
}
}
else
{
lean_object* v_a_2016_; lean_object* v___x_2018_; uint8_t v_isShared_2019_; uint8_t v_isSharedCheck_2023_; 
lean_dec(v_snd_1939_);
lean_dec(v_fst_1938_);
lean_dec(v_fst_1902_);
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_2016_ = lean_ctor_get(v___x_1954_, 0);
v_isSharedCheck_2023_ = !lean_is_exclusive(v___x_1954_);
if (v_isSharedCheck_2023_ == 0)
{
v___x_2018_ = v___x_1954_;
v_isShared_2019_ = v_isSharedCheck_2023_;
goto v_resetjp_2017_;
}
else
{
lean_inc(v_a_2016_);
lean_dec(v___x_1954_);
v___x_2018_ = lean_box(0);
v_isShared_2019_ = v_isSharedCheck_2023_;
goto v_resetjp_2017_;
}
v_resetjp_2017_:
{
lean_object* v___x_2021_; 
if (v_isShared_2019_ == 0)
{
v___x_2021_ = v___x_2018_;
goto v_reusejp_2020_;
}
else
{
lean_object* v_reuseFailAlloc_2022_; 
v_reuseFailAlloc_2022_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2022_, 0, v_a_2016_);
v___x_2021_ = v_reuseFailAlloc_2022_;
goto v_reusejp_2020_;
}
v_reusejp_2020_:
{
return v___x_2021_;
}
}
}
}
}
else
{
lean_object* v_a_2025_; lean_object* v___x_2027_; uint8_t v_isShared_2028_; uint8_t v_isSharedCheck_2032_; 
lean_del_object(v___x_1941_);
lean_dec(v_snd_1939_);
lean_dec(v_fst_1938_);
lean_dec_ref(v___x_1922_);
lean_dec(v_fst_1902_);
lean_dec(v_fst_1894_);
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_2025_ = lean_ctor_get(v___x_1946_, 0);
v_isSharedCheck_2032_ = !lean_is_exclusive(v___x_1946_);
if (v_isSharedCheck_2032_ == 0)
{
v___x_2027_ = v___x_1946_;
v_isShared_2028_ = v_isSharedCheck_2032_;
goto v_resetjp_2026_;
}
else
{
lean_inc(v_a_2025_);
lean_dec(v___x_1946_);
v___x_2027_ = lean_box(0);
v_isShared_2028_ = v_isSharedCheck_2032_;
goto v_resetjp_2026_;
}
v_resetjp_2026_:
{
lean_object* v___x_2030_; 
if (v_isShared_2028_ == 0)
{
v___x_2030_ = v___x_2027_;
goto v_reusejp_2029_;
}
else
{
lean_object* v_reuseFailAlloc_2031_; 
v_reuseFailAlloc_2031_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2031_, 0, v_a_2025_);
v___x_2030_ = v_reuseFailAlloc_2031_;
goto v_reusejp_2029_;
}
v_reusejp_2029_:
{
return v___x_2030_;
}
}
}
}
else
{
lean_object* v___x_2034_; uint8_t v_isShared_2035_; uint8_t v_isSharedCheck_2048_; 
lean_inc_ref(v_rejected_1920_);
lean_inc_ref(v_modules_1919_);
lean_dec(v_snd_1939_);
lean_dec(v_fst_1938_);
lean_dec(v_fst_1902_);
v_isSharedCheck_2048_ = !lean_is_exclusive(v_fst_1894_);
if (v_isSharedCheck_2048_ == 0)
{
lean_object* v_unused_2049_; lean_object* v_unused_2050_; 
v_unused_2049_ = lean_ctor_get(v_fst_1894_, 1);
lean_dec(v_unused_2049_);
v_unused_2050_ = lean_ctor_get(v_fst_1894_, 0);
lean_dec(v_unused_2050_);
v___x_2034_ = v_fst_1894_;
v_isShared_2035_ = v_isSharedCheck_2048_;
goto v_resetjp_2033_;
}
else
{
lean_dec(v_fst_1894_);
v___x_2034_ = lean_box(0);
v_isShared_2035_ = v_isSharedCheck_2048_;
goto v_resetjp_2033_;
}
v_resetjp_2033_:
{
lean_object* v___x_2036_; lean_object* v___x_2037_; lean_object* v___x_2039_; 
v___x_2036_ = lean_box(0);
v___x_2037_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_modules_1919_, v_module_1923_, v___x_2036_);
if (v_isShared_2035_ == 0)
{
lean_ctor_set(v___x_2034_, 0, v___x_2037_);
v___x_2039_ = v___x_2034_;
goto v_reusejp_2038_;
}
else
{
lean_object* v_reuseFailAlloc_2047_; 
v_reuseFailAlloc_2047_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2047_, 0, v___x_2037_);
lean_ctor_set(v_reuseFailAlloc_2047_, 1, v_rejected_1920_);
v___x_2039_ = v_reuseFailAlloc_2047_;
goto v_reusejp_2038_;
}
v_reusejp_2038_:
{
lean_object* v___x_2040_; lean_object* v___x_2042_; 
v___x_2040_ = lean_box(v___x_1926_);
if (v_isShared_1942_ == 0)
{
lean_ctor_set(v___x_1941_, 1, v_snd_1903_);
lean_ctor_set(v___x_1941_, 0, v___x_2040_);
v___x_2042_ = v___x_1941_;
goto v_reusejp_2041_;
}
else
{
lean_object* v_reuseFailAlloc_2046_; 
v_reuseFailAlloc_2046_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2046_, 0, v___x_2040_);
lean_ctor_set(v_reuseFailAlloc_2046_, 1, v_snd_1903_);
v___x_2042_ = v_reuseFailAlloc_2046_;
goto v_reusejp_2041_;
}
v_reusejp_2041_:
{
lean_object* v___x_2043_; lean_object* v___x_2044_; lean_object* v___x_2045_; 
v___x_2043_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2043_, 0, v___x_1922_);
lean_ctor_set(v___x_2043_, 1, v___x_2042_);
v___x_2044_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2044_, 0, v___x_2039_);
lean_ctor_set(v___x_2044_, 1, v___x_2043_);
v___x_2045_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(v_ctx_1866_, v_backend_1867_, v_fst_1868_, v___x_2044_);
return v___x_2045_;
}
}
}
}
}
}
else
{
lean_object* v_a_2052_; lean_object* v___x_2054_; uint8_t v_isShared_2055_; uint8_t v_isSharedCheck_2059_; 
lean_dec_ref(v_module_1923_);
lean_dec_ref(v___x_1922_);
lean_dec(v_fst_1902_);
lean_dec(v_fst_1894_);
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_2052_ = lean_ctor_get(v___x_1936_, 0);
v_isSharedCheck_2059_ = !lean_is_exclusive(v___x_1936_);
if (v_isSharedCheck_2059_ == 0)
{
v___x_2054_ = v___x_1936_;
v_isShared_2055_ = v_isSharedCheck_2059_;
goto v_resetjp_2053_;
}
else
{
lean_inc(v_a_2052_);
lean_dec(v___x_1936_);
v___x_2054_ = lean_box(0);
v_isShared_2055_ = v_isSharedCheck_2059_;
goto v_resetjp_2053_;
}
v_resetjp_2053_:
{
lean_object* v___x_2057_; 
if (v_isShared_2055_ == 0)
{
v___x_2057_ = v___x_2054_;
goto v_reusejp_2056_;
}
else
{
lean_object* v_reuseFailAlloc_2058_; 
v_reuseFailAlloc_2058_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2058_, 0, v_a_2052_);
v___x_2057_ = v_reuseFailAlloc_2058_;
goto v_reusejp_2056_;
}
v_reusejp_2056_:
{
return v___x_2057_;
}
}
}
}
else
{
lean_object* v_a_2060_; lean_object* v___x_2062_; uint8_t v_isShared_2063_; uint8_t v_isSharedCheck_2067_; 
lean_dec_ref(v_module_1923_);
lean_dec_ref(v___x_1922_);
lean_dec(v_fst_1902_);
lean_dec(v_fst_1894_);
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
v_a_2060_ = lean_ctor_get(v___x_1929_, 0);
v_isSharedCheck_2067_ = !lean_is_exclusive(v___x_1929_);
if (v_isSharedCheck_2067_ == 0)
{
v___x_2062_ = v___x_1929_;
v_isShared_2063_ = v_isSharedCheck_2067_;
goto v_resetjp_2061_;
}
else
{
lean_inc(v_a_2060_);
lean_dec(v___x_1929_);
v___x_2062_ = lean_box(0);
v_isShared_2063_ = v_isSharedCheck_2067_;
goto v_resetjp_2061_;
}
v_resetjp_2061_:
{
lean_object* v___x_2065_; 
if (v_isShared_2063_ == 0)
{
v___x_2065_ = v___x_2062_;
goto v_reusejp_2064_;
}
else
{
lean_object* v_reuseFailAlloc_2066_; 
v_reuseFailAlloc_2066_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2066_, 0, v_a_2060_);
v___x_2065_ = v_reuseFailAlloc_2066_;
goto v_reusejp_2064_;
}
v_reusejp_2064_:
{
return v___x_2065_;
}
}
}
}
else
{
lean_dec_ref(v_backend_1867_);
lean_dec_ref(v_ctx_1866_);
goto v___jp_1907_;
}
}
v___jp_1907_:
{
lean_object* v___x_1909_; 
if (v_isShared_1906_ == 0)
{
v___x_1909_ = v___x_1905_;
goto v_reusejp_1908_;
}
else
{
lean_object* v_reuseFailAlloc_1917_; 
v_reuseFailAlloc_1917_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1917_, 0, v_fst_1902_);
lean_ctor_set(v_reuseFailAlloc_1917_, 1, v_snd_1903_);
v___x_1909_ = v_reuseFailAlloc_1917_;
goto v_reusejp_1908_;
}
v_reusejp_1908_:
{
lean_object* v___x_1911_; 
if (v_isShared_1901_ == 0)
{
lean_ctor_set(v___x_1900_, 1, v___x_1909_);
v___x_1911_ = v___x_1900_;
goto v_reusejp_1910_;
}
else
{
lean_object* v_reuseFailAlloc_1916_; 
v_reuseFailAlloc_1916_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1916_, 0, v_fst_1898_);
lean_ctor_set(v_reuseFailAlloc_1916_, 1, v___x_1909_);
v___x_1911_ = v_reuseFailAlloc_1916_;
goto v_reusejp_1910_;
}
v_reusejp_1910_:
{
lean_object* v___x_1913_; 
if (v_isShared_1897_ == 0)
{
lean_ctor_set(v___x_1896_, 1, v___x_1911_);
v___x_1913_ = v___x_1896_;
goto v_reusejp_1912_;
}
else
{
lean_object* v_reuseFailAlloc_1915_; 
v_reuseFailAlloc_1915_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1915_, 0, v_fst_1894_);
lean_ctor_set(v_reuseFailAlloc_1915_, 1, v___x_1911_);
v___x_1913_ = v_reuseFailAlloc_1915_;
goto v_reusejp_1912_;
}
v_reusejp_1912_:
{
lean_object* v___x_1914_; 
v___x_1914_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1914_, 0, v___x_1913_);
return v___x_1914_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg___boxed(lean_object* v_ctx_2073_, lean_object* v_backend_2074_, lean_object* v_fst_2075_, lean_object* v_a_2076_, lean_object* v___y_2077_){
_start:
{
uint32_t v_fst_14089__boxed_2078_; lean_object* v_res_2079_; 
v_fst_14089__boxed_2078_ = lean_unbox_uint32(v_fst_2075_);
lean_dec(v_fst_2075_);
v_res_2079_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(v_ctx_2073_, v_backend_2074_, v_fst_14089__boxed_2078_, v_a_2076_);
return v_res_2079_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10(lean_object* v_val_2080_, lean_object* v_as_2081_, size_t v_sz_2082_, size_t v_i_2083_, lean_object* v_b_2084_){
_start:
{
lean_object* v_a_2087_; uint8_t v___x_2091_; 
v___x_2091_ = lean_usize_dec_lt(v_i_2083_, v_sz_2082_);
if (v___x_2091_ == 0)
{
lean_object* v___x_2092_; 
lean_dec_ref(v_val_2080_);
v___x_2092_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2092_, 0, v_b_2084_);
return v___x_2092_;
}
else
{
lean_object* v_modules_2093_; lean_object* v_rejected_2094_; lean_object* v_a_2095_; uint8_t v___x_2096_; 
v_modules_2093_ = lean_ctor_get(v_b_2084_, 0);
v_rejected_2094_ = lean_ctor_get(v_b_2084_, 1);
v_a_2095_ = lean_array_uget_borrowed(v_as_2081_, v_i_2083_);
v___x_2096_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_rejected_2094_, v_a_2095_);
if (v___x_2096_ == 0)
{
lean_object* v___x_2098_; uint8_t v_isShared_2099_; uint8_t v_isSharedCheck_2104_; 
lean_inc_ref(v_rejected_2094_);
lean_inc_ref(v_modules_2093_);
v_isSharedCheck_2104_ = !lean_is_exclusive(v_b_2084_);
if (v_isSharedCheck_2104_ == 0)
{
lean_object* v_unused_2105_; lean_object* v_unused_2106_; 
v_unused_2105_ = lean_ctor_get(v_b_2084_, 1);
lean_dec(v_unused_2105_);
v_unused_2106_ = lean_ctor_get(v_b_2084_, 0);
lean_dec(v_unused_2106_);
v___x_2098_ = v_b_2084_;
v_isShared_2099_ = v_isSharedCheck_2104_;
goto v_resetjp_2097_;
}
else
{
lean_dec(v_b_2084_);
v___x_2098_ = lean_box(0);
v_isShared_2099_ = v_isSharedCheck_2104_;
goto v_resetjp_2097_;
}
v_resetjp_2097_:
{
lean_object* v___x_2100_; lean_object* v___x_2102_; 
lean_inc_ref(v_val_2080_);
lean_inc(v_a_2095_);
v___x_2100_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_rejected_2094_, v_a_2095_, v_val_2080_);
if (v_isShared_2099_ == 0)
{
lean_ctor_set(v___x_2098_, 1, v___x_2100_);
v___x_2102_ = v___x_2098_;
goto v_reusejp_2101_;
}
else
{
lean_object* v_reuseFailAlloc_2103_; 
v_reuseFailAlloc_2103_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2103_, 0, v_modules_2093_);
lean_ctor_set(v_reuseFailAlloc_2103_, 1, v___x_2100_);
v___x_2102_ = v_reuseFailAlloc_2103_;
goto v_reusejp_2101_;
}
v_reusejp_2101_:
{
v_a_2087_ = v___x_2102_;
goto v___jp_2086_;
}
}
}
else
{
v_a_2087_ = v_b_2084_;
goto v___jp_2086_;
}
}
v___jp_2086_:
{
size_t v___x_2088_; size_t v___x_2089_; 
v___x_2088_ = ((size_t)1ULL);
v___x_2089_ = lean_usize_add(v_i_2083_, v___x_2088_);
v_i_2083_ = v___x_2089_;
v_b_2084_ = v_a_2087_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10___boxed(lean_object* v_val_2107_, lean_object* v_as_2108_, lean_object* v_sz_2109_, lean_object* v_i_2110_, lean_object* v_b_2111_, lean_object* v___y_2112_){
_start:
{
size_t v_sz_boxed_2113_; size_t v_i_boxed_2114_; lean_object* v_res_2115_; 
v_sz_boxed_2113_ = lean_unbox_usize(v_sz_2109_);
lean_dec(v_sz_2109_);
v_i_boxed_2114_ = lean_unbox_usize(v_i_2110_);
lean_dec(v_i_2110_);
v_res_2115_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10(v_val_2107_, v_as_2108_, v_sz_boxed_2113_, v_i_boxed_2114_, v_b_2111_);
lean_dec_ref(v_as_2108_);
return v_res_2115_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15(lean_object* v_ctx_2116_, lean_object* v_backend_2117_, uint32_t v_fst_2118_, lean_object* v___x_2119_, uint8_t v___x_2120_, lean_object* v___x_2121_, lean_object* v_as_2122_, size_t v_sz_2123_, size_t v_i_2124_, lean_object* v_b_2125_){
_start:
{
lean_object* v_a_2128_; uint8_t v___x_2132_; 
v___x_2132_ = lean_usize_dec_lt(v_i_2124_, v_sz_2123_);
if (v___x_2132_ == 0)
{
lean_object* v___x_2133_; 
lean_dec_ref(v_backend_2117_);
lean_dec_ref(v_ctx_2116_);
v___x_2133_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2133_, 0, v_b_2125_);
return v___x_2133_;
}
else
{
lean_object* v_snd_2134_; lean_object* v_fst_2135_; lean_object* v___x_2137_; uint8_t v_isShared_2138_; uint8_t v_isSharedCheck_2277_; 
v_snd_2134_ = lean_ctor_get(v_b_2125_, 1);
v_fst_2135_ = lean_ctor_get(v_b_2125_, 0);
v_isSharedCheck_2277_ = !lean_is_exclusive(v_b_2125_);
if (v_isSharedCheck_2277_ == 0)
{
v___x_2137_ = v_b_2125_;
v_isShared_2138_ = v_isSharedCheck_2277_;
goto v_resetjp_2136_;
}
else
{
lean_inc(v_snd_2134_);
lean_inc(v_fst_2135_);
lean_dec(v_b_2125_);
v___x_2137_ = lean_box(0);
v_isShared_2138_ = v_isSharedCheck_2277_;
goto v_resetjp_2136_;
}
v_resetjp_2136_:
{
lean_object* v_fst_2139_; lean_object* v_snd_2140_; lean_object* v___x_2142_; uint8_t v_isShared_2143_; uint8_t v_isSharedCheck_2276_; 
v_fst_2139_ = lean_ctor_get(v_snd_2134_, 0);
v_snd_2140_ = lean_ctor_get(v_snd_2134_, 1);
v_isSharedCheck_2276_ = !lean_is_exclusive(v_snd_2134_);
if (v_isSharedCheck_2276_ == 0)
{
v___x_2142_ = v_snd_2134_;
v_isShared_2143_ = v_isSharedCheck_2276_;
goto v_resetjp_2141_;
}
else
{
lean_inc(v_snd_2140_);
lean_inc(v_fst_2139_);
lean_dec(v_snd_2134_);
v___x_2142_ = lean_box(0);
v_isShared_2143_ = v_isSharedCheck_2276_;
goto v_resetjp_2141_;
}
v_resetjp_2141_:
{
lean_object* v_a_2144_; lean_object* v___y_2146_; lean_object* v_batchOk_2147_; lean_object* v_built_2148_; uint8_t v_pending_2149_; lean_object* v_module_2230_; lean_object* v_text_2231_; lean_object* v_parts_2232_; lean_object* v___x_2233_; lean_object* v___x_2234_; lean_object* v___x_2235_; lean_object* v___x_2236_; size_t v_sz_2237_; size_t v___x_2238_; lean_object* v___x_2239_; lean_object* v_fst_2240_; uint32_t v___x_2241_; uint8_t v___x_2242_; lean_object* v___x_2243_; lean_object* v___y_2245_; uint8_t v___y_2246_; lean_object* v___y_2270_; 
v_a_2144_ = lean_array_uget_borrowed(v_as_2122_, v_i_2124_);
v_module_2230_ = lean_ctor_get(v_a_2144_, 0);
v_text_2231_ = lean_ctor_get(v_a_2144_, 2);
v_parts_2232_ = lean_ctor_get(v_a_2144_, 3);
v___x_2233_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(v_text_2231_);
v___x_2234_ = lean_box(0);
v___x_2235_ = lean_box(0);
v___x_2236_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0));
v_sz_2237_ = lean_array_size(v___x_2233_);
v___x_2238_ = ((size_t)0ULL);
v___x_2239_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12(v_snd_2140_, v___x_2233_, v_sz_2237_, v___x_2238_, v___x_2236_);
v_fst_2240_ = lean_ctor_get(v___x_2239_, 0);
lean_inc(v_fst_2240_);
lean_dec_ref(v___x_2239_);
v___x_2241_ = 0;
v___x_2242_ = lean_uint32_dec_eq(v_fst_2118_, v___x_2241_);
v___x_2243_ = lean_unsigned_to_nat(0u);
if (lean_obj_tag(v_fst_2240_) == 0)
{
v___y_2270_ = v___x_2234_;
goto v___jp_2269_;
}
else
{
lean_object* v_val_2275_; 
v_val_2275_ = lean_ctor_get(v_fst_2240_, 0);
lean_inc(v_val_2275_);
lean_dec_ref_known(v_fst_2240_, 1);
v___y_2270_ = v_val_2275_;
goto v___jp_2269_;
}
v___jp_2145_:
{
lean_object* v___x_2150_; lean_object* v___x_2152_; 
v___x_2150_ = lean_box(v_pending_2149_);
if (v_isShared_2143_ == 0)
{
lean_ctor_set(v___x_2142_, 1, v___y_2146_);
lean_ctor_set(v___x_2142_, 0, v___x_2150_);
v___x_2152_ = v___x_2142_;
goto v_reusejp_2151_;
}
else
{
lean_object* v_reuseFailAlloc_2229_; 
v_reuseFailAlloc_2229_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2229_, 0, v___x_2150_);
lean_ctor_set(v_reuseFailAlloc_2229_, 1, v___y_2146_);
v___x_2152_ = v_reuseFailAlloc_2229_;
goto v_reusejp_2151_;
}
v_reusejp_2151_:
{
lean_object* v___x_2154_; 
lean_inc(v_a_2144_);
if (v_isShared_2138_ == 0)
{
lean_ctor_set(v___x_2137_, 1, v___x_2152_);
lean_ctor_set(v___x_2137_, 0, v_a_2144_);
v___x_2154_ = v___x_2137_;
goto v_reusejp_2153_;
}
else
{
lean_object* v_reuseFailAlloc_2228_; 
v_reuseFailAlloc_2228_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2228_, 0, v_a_2144_);
lean_ctor_set(v_reuseFailAlloc_2228_, 1, v___x_2152_);
v___x_2154_ = v_reuseFailAlloc_2228_;
goto v_reusejp_2153_;
}
v_reusejp_2153_:
{
lean_object* v___x_2155_; lean_object* v___x_2156_; 
v___x_2155_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2155_, 0, v_built_2148_);
lean_ctor_set(v___x_2155_, 1, v___x_2154_);
lean_inc_ref(v_backend_2117_);
lean_inc_ref(v_ctx_2116_);
v___x_2156_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(v_ctx_2116_, v_backend_2117_, v_fst_2118_, v___x_2155_);
if (lean_obj_tag(v___x_2156_) == 0)
{
lean_object* v_a_2157_; lean_object* v_snd_2158_; lean_object* v_snd_2159_; lean_object* v_snd_2160_; lean_object* v___x_2162_; uint8_t v_isShared_2163_; uint8_t v_isSharedCheck_2218_; 
v_a_2157_ = lean_ctor_get(v___x_2156_, 0);
lean_inc(v_a_2157_);
lean_dec_ref_known(v___x_2156_, 1);
v_snd_2158_ = lean_ctor_get(v_a_2157_, 1);
lean_inc(v_snd_2158_);
v_snd_2159_ = lean_ctor_get(v_snd_2158_, 1);
lean_inc(v_snd_2159_);
v_snd_2160_ = lean_ctor_get(v_snd_2159_, 1);
v_isSharedCheck_2218_ = !lean_is_exclusive(v_snd_2159_);
if (v_isSharedCheck_2218_ == 0)
{
lean_object* v_unused_2219_; 
v_unused_2219_ = lean_ctor_get(v_snd_2159_, 0);
lean_dec(v_unused_2219_);
v___x_2162_ = v_snd_2159_;
v_isShared_2163_ = v_isSharedCheck_2218_;
goto v_resetjp_2161_;
}
else
{
lean_inc(v_snd_2160_);
lean_dec(v_snd_2159_);
v___x_2162_ = lean_box(0);
v_isShared_2163_ = v_isSharedCheck_2218_;
goto v_resetjp_2161_;
}
v_resetjp_2161_:
{
if (lean_obj_tag(v_snd_2160_) == 1)
{
lean_object* v_fst_2164_; lean_object* v___x_2166_; uint8_t v_isShared_2167_; uint8_t v_isSharedCheck_2203_; 
v_fst_2164_ = lean_ctor_get(v_snd_2158_, 0);
v_isSharedCheck_2203_ = !lean_is_exclusive(v_snd_2158_);
if (v_isSharedCheck_2203_ == 0)
{
lean_object* v_unused_2204_; 
v_unused_2204_ = lean_ctor_get(v_snd_2158_, 1);
lean_dec(v_unused_2204_);
v___x_2166_ = v_snd_2158_;
v_isShared_2167_ = v_isSharedCheck_2203_;
goto v_resetjp_2165_;
}
else
{
lean_inc(v_fst_2164_);
lean_dec(v_snd_2158_);
v___x_2166_ = lean_box(0);
v_isShared_2167_ = v_isSharedCheck_2203_;
goto v_resetjp_2165_;
}
v_resetjp_2165_:
{
lean_object* v_fst_2168_; lean_object* v_val_2169_; lean_object* v_module_2170_; lean_object* v_path_2171_; lean_object* v_functions_2172_; lean_object* v___x_2173_; lean_object* v___x_2174_; 
v_fst_2168_ = lean_ctor_get(v_a_2157_, 0);
lean_inc(v_fst_2168_);
lean_dec(v_a_2157_);
v_val_2169_ = lean_ctor_get(v_snd_2160_, 0);
lean_inc(v_val_2169_);
lean_dec_ref_known(v_snd_2160_, 1);
v_module_2170_ = lean_ctor_get(v_fst_2164_, 0);
lean_inc_ref(v_module_2170_);
v_path_2171_ = lean_ctor_get(v_fst_2164_, 1);
lean_inc_ref(v_path_2171_);
v_functions_2172_ = lean_ctor_get(v_fst_2164_, 5);
lean_inc_ref(v_functions_2172_);
lean_dec(v_fst_2164_);
lean_inc_ref(v_backend_2117_);
v___x_2173_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_2117_, v_path_2171_);
lean_inc_ref(v_ctx_2116_);
v___x_2174_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_2116_, v___x_2173_);
if (lean_obj_tag(v___x_2174_) == 0)
{
lean_object* v___x_2175_; lean_object* v___x_2176_; size_t v_sz_2177_; size_t v___x_2178_; lean_object* v___x_2179_; 
lean_dec_ref_known(v___x_2174_, 1);
v___x_2175_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_module_2170_);
lean_inc(v_val_2169_);
v___x_2176_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_snd_2140_, v___x_2175_, v_val_2169_);
v_sz_2177_ = lean_array_size(v_functions_2172_);
v___x_2178_ = ((size_t)0ULL);
v___x_2179_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10(v_val_2169_, v_functions_2172_, v_sz_2177_, v___x_2178_, v_fst_2168_);
lean_dec_ref(v_functions_2172_);
if (lean_obj_tag(v___x_2179_) == 0)
{
lean_object* v_a_2180_; lean_object* v___x_2182_; 
v_a_2180_ = lean_ctor_get(v___x_2179_, 0);
lean_inc(v_a_2180_);
lean_dec_ref_known(v___x_2179_, 1);
if (v_isShared_2163_ == 0)
{
lean_ctor_set(v___x_2162_, 1, v___x_2176_);
lean_ctor_set(v___x_2162_, 0, v_a_2180_);
v___x_2182_ = v___x_2162_;
goto v_reusejp_2181_;
}
else
{
lean_object* v_reuseFailAlloc_2186_; 
v_reuseFailAlloc_2186_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2186_, 0, v_a_2180_);
lean_ctor_set(v_reuseFailAlloc_2186_, 1, v___x_2176_);
v___x_2182_ = v_reuseFailAlloc_2186_;
goto v_reusejp_2181_;
}
v_reusejp_2181_:
{
lean_object* v___x_2184_; 
if (v_isShared_2167_ == 0)
{
lean_ctor_set(v___x_2166_, 1, v___x_2182_);
lean_ctor_set(v___x_2166_, 0, v_batchOk_2147_);
v___x_2184_ = v___x_2166_;
goto v_reusejp_2183_;
}
else
{
lean_object* v_reuseFailAlloc_2185_; 
v_reuseFailAlloc_2185_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2185_, 0, v_batchOk_2147_);
lean_ctor_set(v_reuseFailAlloc_2185_, 1, v___x_2182_);
v___x_2184_ = v_reuseFailAlloc_2185_;
goto v_reusejp_2183_;
}
v_reusejp_2183_:
{
v_a_2128_ = v___x_2184_;
goto v___jp_2127_;
}
}
}
else
{
lean_object* v_a_2187_; lean_object* v___x_2189_; uint8_t v_isShared_2190_; uint8_t v_isSharedCheck_2194_; 
lean_dec_ref(v___x_2176_);
lean_del_object(v___x_2166_);
lean_del_object(v___x_2162_);
lean_dec_ref(v_batchOk_2147_);
lean_dec_ref(v_backend_2117_);
lean_dec_ref(v_ctx_2116_);
v_a_2187_ = lean_ctor_get(v___x_2179_, 0);
v_isSharedCheck_2194_ = !lean_is_exclusive(v___x_2179_);
if (v_isSharedCheck_2194_ == 0)
{
v___x_2189_ = v___x_2179_;
v_isShared_2190_ = v_isSharedCheck_2194_;
goto v_resetjp_2188_;
}
else
{
lean_inc(v_a_2187_);
lean_dec(v___x_2179_);
v___x_2189_ = lean_box(0);
v_isShared_2190_ = v_isSharedCheck_2194_;
goto v_resetjp_2188_;
}
v_resetjp_2188_:
{
lean_object* v___x_2192_; 
if (v_isShared_2190_ == 0)
{
v___x_2192_ = v___x_2189_;
goto v_reusejp_2191_;
}
else
{
lean_object* v_reuseFailAlloc_2193_; 
v_reuseFailAlloc_2193_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2193_, 0, v_a_2187_);
v___x_2192_ = v_reuseFailAlloc_2193_;
goto v_reusejp_2191_;
}
v_reusejp_2191_:
{
return v___x_2192_;
}
}
}
}
else
{
lean_object* v_a_2195_; lean_object* v___x_2197_; uint8_t v_isShared_2198_; uint8_t v_isSharedCheck_2202_; 
lean_dec_ref(v_functions_2172_);
lean_dec_ref(v_module_2170_);
lean_dec(v_val_2169_);
lean_dec(v_fst_2168_);
lean_del_object(v___x_2166_);
lean_del_object(v___x_2162_);
lean_dec_ref(v_batchOk_2147_);
lean_dec(v_snd_2140_);
lean_dec_ref(v_backend_2117_);
lean_dec_ref(v_ctx_2116_);
v_a_2195_ = lean_ctor_get(v___x_2174_, 0);
v_isSharedCheck_2202_ = !lean_is_exclusive(v___x_2174_);
if (v_isSharedCheck_2202_ == 0)
{
v___x_2197_ = v___x_2174_;
v_isShared_2198_ = v_isSharedCheck_2202_;
goto v_resetjp_2196_;
}
else
{
lean_inc(v_a_2195_);
lean_dec(v___x_2174_);
v___x_2197_ = lean_box(0);
v_isShared_2198_ = v_isSharedCheck_2202_;
goto v_resetjp_2196_;
}
v_resetjp_2196_:
{
lean_object* v___x_2200_; 
if (v_isShared_2198_ == 0)
{
v___x_2200_ = v___x_2197_;
goto v_reusejp_2199_;
}
else
{
lean_object* v_reuseFailAlloc_2201_; 
v_reuseFailAlloc_2201_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2201_, 0, v_a_2195_);
v___x_2200_ = v_reuseFailAlloc_2201_;
goto v_reusejp_2199_;
}
v_reusejp_2199_:
{
return v___x_2200_;
}
}
}
}
}
else
{
lean_object* v___x_2206_; uint8_t v_isShared_2207_; uint8_t v_isSharedCheck_2215_; 
lean_dec(v_snd_2160_);
v_isSharedCheck_2215_ = !lean_is_exclusive(v_snd_2158_);
if (v_isSharedCheck_2215_ == 0)
{
lean_object* v_unused_2216_; lean_object* v_unused_2217_; 
v_unused_2216_ = lean_ctor_get(v_snd_2158_, 1);
lean_dec(v_unused_2216_);
v_unused_2217_ = lean_ctor_get(v_snd_2158_, 0);
lean_dec(v_unused_2217_);
v___x_2206_ = v_snd_2158_;
v_isShared_2207_ = v_isSharedCheck_2215_;
goto v_resetjp_2205_;
}
else
{
lean_dec(v_snd_2158_);
v___x_2206_ = lean_box(0);
v_isShared_2207_ = v_isSharedCheck_2215_;
goto v_resetjp_2205_;
}
v_resetjp_2205_:
{
lean_object* v_fst_2208_; lean_object* v___x_2210_; 
v_fst_2208_ = lean_ctor_get(v_a_2157_, 0);
lean_inc(v_fst_2208_);
lean_dec(v_a_2157_);
if (v_isShared_2163_ == 0)
{
lean_ctor_set(v___x_2162_, 1, v_snd_2140_);
lean_ctor_set(v___x_2162_, 0, v_fst_2208_);
v___x_2210_ = v___x_2162_;
goto v_reusejp_2209_;
}
else
{
lean_object* v_reuseFailAlloc_2214_; 
v_reuseFailAlloc_2214_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2214_, 0, v_fst_2208_);
lean_ctor_set(v_reuseFailAlloc_2214_, 1, v_snd_2140_);
v___x_2210_ = v_reuseFailAlloc_2214_;
goto v_reusejp_2209_;
}
v_reusejp_2209_:
{
lean_object* v___x_2212_; 
if (v_isShared_2207_ == 0)
{
lean_ctor_set(v___x_2206_, 1, v___x_2210_);
lean_ctor_set(v___x_2206_, 0, v_batchOk_2147_);
v___x_2212_ = v___x_2206_;
goto v_reusejp_2211_;
}
else
{
lean_object* v_reuseFailAlloc_2213_; 
v_reuseFailAlloc_2213_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2213_, 0, v_batchOk_2147_);
lean_ctor_set(v_reuseFailAlloc_2213_, 1, v___x_2210_);
v___x_2212_ = v_reuseFailAlloc_2213_;
goto v_reusejp_2211_;
}
v_reusejp_2211_:
{
v_a_2128_ = v___x_2212_;
goto v___jp_2127_;
}
}
}
}
}
}
else
{
lean_object* v_a_2220_; lean_object* v___x_2222_; uint8_t v_isShared_2223_; uint8_t v_isSharedCheck_2227_; 
lean_dec_ref(v_batchOk_2147_);
lean_dec(v_snd_2140_);
lean_dec_ref(v_backend_2117_);
lean_dec_ref(v_ctx_2116_);
v_a_2220_ = lean_ctor_get(v___x_2156_, 0);
v_isSharedCheck_2227_ = !lean_is_exclusive(v___x_2156_);
if (v_isSharedCheck_2227_ == 0)
{
v___x_2222_ = v___x_2156_;
v_isShared_2223_ = v_isSharedCheck_2227_;
goto v_resetjp_2221_;
}
else
{
lean_inc(v_a_2220_);
lean_dec(v___x_2156_);
v___x_2222_ = lean_box(0);
v_isShared_2223_ = v_isSharedCheck_2227_;
goto v_resetjp_2221_;
}
v_resetjp_2221_:
{
lean_object* v___x_2225_; 
if (v_isShared_2223_ == 0)
{
v___x_2225_ = v___x_2222_;
goto v_reusejp_2224_;
}
else
{
lean_object* v_reuseFailAlloc_2226_; 
v_reuseFailAlloc_2226_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2226_, 0, v_a_2220_);
v___x_2225_ = v_reuseFailAlloc_2226_;
goto v_reusejp_2224_;
}
v_reusejp_2224_:
{
return v___x_2225_;
}
}
}
}
}
}
v___jp_2244_:
{
if (lean_obj_tag(v___y_2245_) == 0)
{
lean_object* v_size_2247_; uint8_t v___x_2248_; 
v_size_2247_ = lean_ctor_get(v___x_2119_, 0);
v___x_2248_ = lean_nat_dec_eq(v_size_2247_, v___x_2243_);
if (v___x_2248_ == 0)
{
if (v___x_2120_ == 0)
{
lean_object* v___x_2249_; uint8_t v___x_2250_; 
lean_inc_ref(v_module_2230_);
v___x_2249_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_module_2230_);
v___x_2250_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_2119_, v___x_2249_);
if (v___x_2250_ == 0)
{
if (v___y_2246_ == 0)
{
lean_object* v_modules_2251_; lean_object* v_rejected_2252_; lean_object* v___x_2253_; lean_object* v_parts_2254_; lean_object* v___x_2255_; lean_object* v___x_2256_; uint8_t v___x_2257_; 
v_modules_2251_ = lean_ctor_get(v_fst_2139_, 0);
v_rejected_2252_ = lean_ctor_get(v_fst_2139_, 1);
lean_inc(v_a_2144_);
v___x_2253_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(v_a_2144_, v_rejected_2252_);
v_parts_2254_ = lean_ctor_get(v___x_2253_, 3);
lean_inc_ref(v_parts_2254_);
lean_dec_ref(v___x_2253_);
v___x_2255_ = lean_array_get_size(v_parts_2254_);
lean_dec_ref(v_parts_2254_);
v___x_2256_ = lean_array_get_size(v_parts_2232_);
v___x_2257_ = lean_nat_dec_eq(v___x_2255_, v___x_2256_);
if (v___x_2257_ == 0)
{
lean_dec_ref(v___x_2249_);
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
else
{
lean_object* v___x_2259_; uint8_t v_isShared_2260_; uint8_t v_isSharedCheck_2266_; 
lean_inc_ref(v_rejected_2252_);
lean_inc_ref(v_modules_2251_);
v_isSharedCheck_2266_ = !lean_is_exclusive(v_fst_2139_);
if (v_isSharedCheck_2266_ == 0)
{
lean_object* v_unused_2267_; lean_object* v_unused_2268_; 
v_unused_2267_ = lean_ctor_get(v_fst_2139_, 1);
lean_dec(v_unused_2267_);
v_unused_2268_ = lean_ctor_get(v_fst_2139_, 0);
lean_dec(v_unused_2268_);
v___x_2259_ = v_fst_2139_;
v_isShared_2260_ = v_isSharedCheck_2266_;
goto v_resetjp_2258_;
}
else
{
lean_dec(v_fst_2139_);
v___x_2259_ = lean_box(0);
v_isShared_2260_ = v_isSharedCheck_2266_;
goto v_resetjp_2258_;
}
v_resetjp_2258_:
{
lean_object* v___x_2261_; lean_object* v___x_2263_; 
lean_inc_ref(v_module_2230_);
v___x_2261_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_modules_2251_, v_module_2230_, v___x_2235_);
if (v_isShared_2260_ == 0)
{
lean_ctor_set(v___x_2259_, 0, v___x_2261_);
v___x_2263_ = v___x_2259_;
goto v_reusejp_2262_;
}
else
{
lean_object* v_reuseFailAlloc_2265_; 
v_reuseFailAlloc_2265_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2265_, 0, v___x_2261_);
lean_ctor_set(v_reuseFailAlloc_2265_, 1, v_rejected_2252_);
v___x_2263_ = v_reuseFailAlloc_2265_;
goto v_reusejp_2262_;
}
v_reusejp_2262_:
{
lean_object* v___x_2264_; 
v___x_2264_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_2135_, v___x_2249_, v___x_2235_);
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v___x_2264_;
v_built_2148_ = v___x_2263_;
v_pending_2149_ = v___x_2242_;
goto v___jp_2145_;
}
}
}
}
else
{
lean_dec_ref(v___x_2249_);
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
}
else
{
lean_dec_ref(v___x_2249_);
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
}
else
{
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
}
else
{
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
}
else
{
v___y_2146_ = v___y_2245_;
v_batchOk_2147_ = v_fst_2135_;
v_built_2148_ = v_fst_2139_;
v_pending_2149_ = v___x_2132_;
goto v___jp_2145_;
}
}
v___jp_2269_:
{
lean_object* v___x_2271_; uint8_t v___x_2272_; 
v___x_2271_ = lean_array_get_size(v___x_2233_);
v___x_2272_ = lean_nat_dec_lt(v___x_2243_, v___x_2271_);
if (v___x_2272_ == 0)
{
lean_dec_ref(v___x_2233_);
v___y_2245_ = v___y_2270_;
v___y_2246_ = v___x_2272_;
goto v___jp_2244_;
}
else
{
if (v___x_2272_ == 0)
{
lean_dec_ref(v___x_2233_);
v___y_2245_ = v___y_2270_;
v___y_2246_ = v___x_2272_;
goto v___jp_2244_;
}
else
{
size_t v___x_2273_; uint8_t v___x_2274_; 
v___x_2273_ = lean_usize_of_nat(v___x_2271_);
v___x_2274_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11(v___x_2121_, v_fst_2118_, v_fst_2135_, v___x_2233_, v___x_2238_, v___x_2273_);
lean_dec_ref(v___x_2233_);
v___y_2245_ = v___y_2270_;
v___y_2246_ = v___x_2274_;
goto v___jp_2244_;
}
}
}
}
}
}
v___jp_2127_:
{
size_t v___x_2129_; size_t v___x_2130_; 
v___x_2129_ = ((size_t)1ULL);
v___x_2130_ = lean_usize_add(v_i_2124_, v___x_2129_);
v_i_2124_ = v___x_2130_;
v_b_2125_ = v_a_2128_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15___boxed(lean_object* v_ctx_2278_, lean_object* v_backend_2279_, lean_object* v_fst_2280_, lean_object* v___x_2281_, lean_object* v___x_2282_, lean_object* v___x_2283_, lean_object* v_as_2284_, lean_object* v_sz_2285_, lean_object* v_i_2286_, lean_object* v_b_2287_, lean_object* v___y_2288_){
_start:
{
uint32_t v_fst_14500__boxed_2289_; uint8_t v___x_14502__boxed_2290_; size_t v_sz_boxed_2291_; size_t v_i_boxed_2292_; lean_object* v_res_2293_; 
v_fst_14500__boxed_2289_ = lean_unbox_uint32(v_fst_2280_);
lean_dec(v_fst_2280_);
v___x_14502__boxed_2290_ = lean_unbox(v___x_2282_);
v_sz_boxed_2291_ = lean_unbox_usize(v_sz_2285_);
lean_dec(v_sz_2285_);
v_i_boxed_2292_ = lean_unbox_usize(v_i_2286_);
lean_dec(v_i_2286_);
v_res_2293_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15(v_ctx_2278_, v_backend_2279_, v_fst_14500__boxed_2289_, v___x_2281_, v___x_14502__boxed_2290_, v___x_2283_, v_as_2284_, v_sz_boxed_2291_, v_i_boxed_2292_, v_b_2287_);
lean_dec_ref(v_as_2284_);
lean_dec_ref(v___x_2283_);
lean_dec_ref(v___x_2281_);
return v_res_2293_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13(lean_object* v___x_2294_, uint32_t v_fst_2295_, lean_object* v_ctx_2296_, lean_object* v_backend_2297_, lean_object* v___x_2298_, uint8_t v___x_2299_, lean_object* v_as_2300_, size_t v_sz_2301_, size_t v_i_2302_, lean_object* v_b_2303_){
_start:
{
lean_object* v_a_2306_; uint8_t v___x_2310_; 
v___x_2310_ = lean_usize_dec_lt(v_i_2302_, v_sz_2301_);
if (v___x_2310_ == 0)
{
lean_object* v___x_2311_; 
lean_dec_ref(v_backend_2297_);
lean_dec_ref(v_ctx_2296_);
v___x_2311_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2311_, 0, v_b_2303_);
return v___x_2311_;
}
else
{
lean_object* v_snd_2312_; lean_object* v_fst_2313_; lean_object* v___x_2315_; uint8_t v_isShared_2316_; uint8_t v_isSharedCheck_2455_; 
v_snd_2312_ = lean_ctor_get(v_b_2303_, 1);
v_fst_2313_ = lean_ctor_get(v_b_2303_, 0);
v_isSharedCheck_2455_ = !lean_is_exclusive(v_b_2303_);
if (v_isSharedCheck_2455_ == 0)
{
v___x_2315_ = v_b_2303_;
v_isShared_2316_ = v_isSharedCheck_2455_;
goto v_resetjp_2314_;
}
else
{
lean_inc(v_snd_2312_);
lean_inc(v_fst_2313_);
lean_dec(v_b_2303_);
v___x_2315_ = lean_box(0);
v_isShared_2316_ = v_isSharedCheck_2455_;
goto v_resetjp_2314_;
}
v_resetjp_2314_:
{
lean_object* v_fst_2317_; lean_object* v_snd_2318_; lean_object* v___x_2320_; uint8_t v_isShared_2321_; uint8_t v_isSharedCheck_2454_; 
v_fst_2317_ = lean_ctor_get(v_snd_2312_, 0);
v_snd_2318_ = lean_ctor_get(v_snd_2312_, 1);
v_isSharedCheck_2454_ = !lean_is_exclusive(v_snd_2312_);
if (v_isSharedCheck_2454_ == 0)
{
v___x_2320_ = v_snd_2312_;
v_isShared_2321_ = v_isSharedCheck_2454_;
goto v_resetjp_2319_;
}
else
{
lean_inc(v_snd_2318_);
lean_inc(v_fst_2317_);
lean_dec(v_snd_2312_);
v___x_2320_ = lean_box(0);
v_isShared_2321_ = v_isSharedCheck_2454_;
goto v_resetjp_2319_;
}
v_resetjp_2319_:
{
lean_object* v_a_2322_; lean_object* v___y_2324_; lean_object* v_batchOk_2325_; lean_object* v_built_2326_; uint8_t v_pending_2327_; lean_object* v_module_2408_; lean_object* v_text_2409_; lean_object* v_parts_2410_; lean_object* v___x_2411_; lean_object* v___x_2412_; lean_object* v___x_2413_; lean_object* v___x_2414_; size_t v_sz_2415_; size_t v___x_2416_; lean_object* v___x_2417_; lean_object* v_fst_2418_; uint32_t v___x_2419_; uint8_t v___x_2420_; lean_object* v___x_2421_; lean_object* v___y_2423_; uint8_t v___y_2424_; lean_object* v___y_2448_; 
v_a_2322_ = lean_array_uget_borrowed(v_as_2300_, v_i_2302_);
v_module_2408_ = lean_ctor_get(v_a_2322_, 0);
v_text_2409_ = lean_ctor_get(v_a_2322_, 2);
v_parts_2410_ = lean_ctor_get(v_a_2322_, 3);
v___x_2411_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_imports(v_text_2409_);
v___x_2412_ = lean_box(0);
v___x_2413_ = lean_box(0);
v___x_2414_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12___closed__0));
v_sz_2415_ = lean_array_size(v___x_2411_);
v___x_2416_ = ((size_t)0ULL);
v___x_2417_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__12(v_snd_2318_, v___x_2411_, v_sz_2415_, v___x_2416_, v___x_2414_);
v_fst_2418_ = lean_ctor_get(v___x_2417_, 0);
lean_inc(v_fst_2418_);
lean_dec_ref(v___x_2417_);
v___x_2419_ = 0;
v___x_2420_ = lean_uint32_dec_eq(v_fst_2295_, v___x_2419_);
v___x_2421_ = lean_unsigned_to_nat(0u);
if (lean_obj_tag(v_fst_2418_) == 0)
{
v___y_2448_ = v___x_2412_;
goto v___jp_2447_;
}
else
{
lean_object* v_val_2453_; 
v_val_2453_ = lean_ctor_get(v_fst_2418_, 0);
lean_inc(v_val_2453_);
lean_dec_ref_known(v_fst_2418_, 1);
v___y_2448_ = v_val_2453_;
goto v___jp_2447_;
}
v___jp_2323_:
{
lean_object* v___x_2328_; lean_object* v___x_2330_; 
v___x_2328_ = lean_box(v_pending_2327_);
if (v_isShared_2321_ == 0)
{
lean_ctor_set(v___x_2320_, 1, v___y_2324_);
lean_ctor_set(v___x_2320_, 0, v___x_2328_);
v___x_2330_ = v___x_2320_;
goto v_reusejp_2329_;
}
else
{
lean_object* v_reuseFailAlloc_2407_; 
v_reuseFailAlloc_2407_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2407_, 0, v___x_2328_);
lean_ctor_set(v_reuseFailAlloc_2407_, 1, v___y_2324_);
v___x_2330_ = v_reuseFailAlloc_2407_;
goto v_reusejp_2329_;
}
v_reusejp_2329_:
{
lean_object* v___x_2332_; 
lean_inc(v_a_2322_);
if (v_isShared_2316_ == 0)
{
lean_ctor_set(v___x_2315_, 1, v___x_2330_);
lean_ctor_set(v___x_2315_, 0, v_a_2322_);
v___x_2332_ = v___x_2315_;
goto v_reusejp_2331_;
}
else
{
lean_object* v_reuseFailAlloc_2406_; 
v_reuseFailAlloc_2406_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2406_, 0, v_a_2322_);
lean_ctor_set(v_reuseFailAlloc_2406_, 1, v___x_2330_);
v___x_2332_ = v_reuseFailAlloc_2406_;
goto v_reusejp_2331_;
}
v_reusejp_2331_:
{
lean_object* v___x_2333_; lean_object* v___x_2334_; 
v___x_2333_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2333_, 0, v_built_2326_);
lean_ctor_set(v___x_2333_, 1, v___x_2332_);
lean_inc_ref(v_backend_2297_);
lean_inc_ref(v_ctx_2296_);
v___x_2334_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(v_ctx_2296_, v_backend_2297_, v_fst_2295_, v___x_2333_);
if (lean_obj_tag(v___x_2334_) == 0)
{
lean_object* v_a_2335_; lean_object* v_snd_2336_; lean_object* v_snd_2337_; lean_object* v_snd_2338_; lean_object* v___x_2340_; uint8_t v_isShared_2341_; uint8_t v_isSharedCheck_2396_; 
v_a_2335_ = lean_ctor_get(v___x_2334_, 0);
lean_inc(v_a_2335_);
lean_dec_ref_known(v___x_2334_, 1);
v_snd_2336_ = lean_ctor_get(v_a_2335_, 1);
lean_inc(v_snd_2336_);
v_snd_2337_ = lean_ctor_get(v_snd_2336_, 1);
lean_inc(v_snd_2337_);
v_snd_2338_ = lean_ctor_get(v_snd_2337_, 1);
v_isSharedCheck_2396_ = !lean_is_exclusive(v_snd_2337_);
if (v_isSharedCheck_2396_ == 0)
{
lean_object* v_unused_2397_; 
v_unused_2397_ = lean_ctor_get(v_snd_2337_, 0);
lean_dec(v_unused_2397_);
v___x_2340_ = v_snd_2337_;
v_isShared_2341_ = v_isSharedCheck_2396_;
goto v_resetjp_2339_;
}
else
{
lean_inc(v_snd_2338_);
lean_dec(v_snd_2337_);
v___x_2340_ = lean_box(0);
v_isShared_2341_ = v_isSharedCheck_2396_;
goto v_resetjp_2339_;
}
v_resetjp_2339_:
{
if (lean_obj_tag(v_snd_2338_) == 1)
{
lean_object* v_fst_2342_; lean_object* v___x_2344_; uint8_t v_isShared_2345_; uint8_t v_isSharedCheck_2381_; 
v_fst_2342_ = lean_ctor_get(v_snd_2336_, 0);
v_isSharedCheck_2381_ = !lean_is_exclusive(v_snd_2336_);
if (v_isSharedCheck_2381_ == 0)
{
lean_object* v_unused_2382_; 
v_unused_2382_ = lean_ctor_get(v_snd_2336_, 1);
lean_dec(v_unused_2382_);
v___x_2344_ = v_snd_2336_;
v_isShared_2345_ = v_isSharedCheck_2381_;
goto v_resetjp_2343_;
}
else
{
lean_inc(v_fst_2342_);
lean_dec(v_snd_2336_);
v___x_2344_ = lean_box(0);
v_isShared_2345_ = v_isSharedCheck_2381_;
goto v_resetjp_2343_;
}
v_resetjp_2343_:
{
lean_object* v_fst_2346_; lean_object* v_val_2347_; lean_object* v_module_2348_; lean_object* v_path_2349_; lean_object* v_functions_2350_; lean_object* v___x_2351_; lean_object* v___x_2352_; 
v_fst_2346_ = lean_ctor_get(v_a_2335_, 0);
lean_inc(v_fst_2346_);
lean_dec(v_a_2335_);
v_val_2347_ = lean_ctor_get(v_snd_2338_, 0);
lean_inc(v_val_2347_);
lean_dec_ref_known(v_snd_2338_, 1);
v_module_2348_ = lean_ctor_get(v_fst_2342_, 0);
lean_inc_ref(v_module_2348_);
v_path_2349_ = lean_ctor_get(v_fst_2342_, 1);
lean_inc_ref(v_path_2349_);
v_functions_2350_ = lean_ctor_get(v_fst_2342_, 5);
lean_inc_ref(v_functions_2350_);
lean_dec(v_fst_2342_);
lean_inc_ref(v_backend_2297_);
v___x_2351_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_modelPath(v_backend_2297_, v_path_2349_);
lean_inc_ref(v_ctx_2296_);
v___x_2352_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_removeArtifacts(v_ctx_2296_, v___x_2351_);
if (lean_obj_tag(v___x_2352_) == 0)
{
lean_object* v___x_2353_; lean_object* v___x_2354_; size_t v_sz_2355_; size_t v___x_2356_; lean_object* v___x_2357_; 
lean_dec_ref_known(v___x_2352_, 1);
v___x_2353_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_module_2348_);
lean_inc(v_val_2347_);
v___x_2354_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__0___redArg(v_snd_2318_, v___x_2353_, v_val_2347_);
v_sz_2355_ = lean_array_size(v_functions_2350_);
v___x_2356_ = ((size_t)0ULL);
v___x_2357_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__10(v_val_2347_, v_functions_2350_, v_sz_2355_, v___x_2356_, v_fst_2346_);
lean_dec_ref(v_functions_2350_);
if (lean_obj_tag(v___x_2357_) == 0)
{
lean_object* v_a_2358_; lean_object* v___x_2360_; 
v_a_2358_ = lean_ctor_get(v___x_2357_, 0);
lean_inc(v_a_2358_);
lean_dec_ref_known(v___x_2357_, 1);
if (v_isShared_2341_ == 0)
{
lean_ctor_set(v___x_2340_, 1, v___x_2354_);
lean_ctor_set(v___x_2340_, 0, v_a_2358_);
v___x_2360_ = v___x_2340_;
goto v_reusejp_2359_;
}
else
{
lean_object* v_reuseFailAlloc_2364_; 
v_reuseFailAlloc_2364_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2364_, 0, v_a_2358_);
lean_ctor_set(v_reuseFailAlloc_2364_, 1, v___x_2354_);
v___x_2360_ = v_reuseFailAlloc_2364_;
goto v_reusejp_2359_;
}
v_reusejp_2359_:
{
lean_object* v___x_2362_; 
if (v_isShared_2345_ == 0)
{
lean_ctor_set(v___x_2344_, 1, v___x_2360_);
lean_ctor_set(v___x_2344_, 0, v_batchOk_2325_);
v___x_2362_ = v___x_2344_;
goto v_reusejp_2361_;
}
else
{
lean_object* v_reuseFailAlloc_2363_; 
v_reuseFailAlloc_2363_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2363_, 0, v_batchOk_2325_);
lean_ctor_set(v_reuseFailAlloc_2363_, 1, v___x_2360_);
v___x_2362_ = v_reuseFailAlloc_2363_;
goto v_reusejp_2361_;
}
v_reusejp_2361_:
{
v_a_2306_ = v___x_2362_;
goto v___jp_2305_;
}
}
}
else
{
lean_object* v_a_2365_; lean_object* v___x_2367_; uint8_t v_isShared_2368_; uint8_t v_isSharedCheck_2372_; 
lean_dec_ref(v___x_2354_);
lean_del_object(v___x_2344_);
lean_del_object(v___x_2340_);
lean_dec_ref(v_batchOk_2325_);
lean_dec_ref(v_backend_2297_);
lean_dec_ref(v_ctx_2296_);
v_a_2365_ = lean_ctor_get(v___x_2357_, 0);
v_isSharedCheck_2372_ = !lean_is_exclusive(v___x_2357_);
if (v_isSharedCheck_2372_ == 0)
{
v___x_2367_ = v___x_2357_;
v_isShared_2368_ = v_isSharedCheck_2372_;
goto v_resetjp_2366_;
}
else
{
lean_inc(v_a_2365_);
lean_dec(v___x_2357_);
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
lean_dec_ref(v_functions_2350_);
lean_dec_ref(v_module_2348_);
lean_dec(v_val_2347_);
lean_dec(v_fst_2346_);
lean_del_object(v___x_2344_);
lean_del_object(v___x_2340_);
lean_dec_ref(v_batchOk_2325_);
lean_dec(v_snd_2318_);
lean_dec_ref(v_backend_2297_);
lean_dec_ref(v_ctx_2296_);
v_a_2373_ = lean_ctor_get(v___x_2352_, 0);
v_isSharedCheck_2380_ = !lean_is_exclusive(v___x_2352_);
if (v_isSharedCheck_2380_ == 0)
{
v___x_2375_ = v___x_2352_;
v_isShared_2376_ = v_isSharedCheck_2380_;
goto v_resetjp_2374_;
}
else
{
lean_inc(v_a_2373_);
lean_dec(v___x_2352_);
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
}
else
{
lean_object* v___x_2384_; uint8_t v_isShared_2385_; uint8_t v_isSharedCheck_2393_; 
lean_dec(v_snd_2338_);
v_isSharedCheck_2393_ = !lean_is_exclusive(v_snd_2336_);
if (v_isSharedCheck_2393_ == 0)
{
lean_object* v_unused_2394_; lean_object* v_unused_2395_; 
v_unused_2394_ = lean_ctor_get(v_snd_2336_, 1);
lean_dec(v_unused_2394_);
v_unused_2395_ = lean_ctor_get(v_snd_2336_, 0);
lean_dec(v_unused_2395_);
v___x_2384_ = v_snd_2336_;
v_isShared_2385_ = v_isSharedCheck_2393_;
goto v_resetjp_2383_;
}
else
{
lean_dec(v_snd_2336_);
v___x_2384_ = lean_box(0);
v_isShared_2385_ = v_isSharedCheck_2393_;
goto v_resetjp_2383_;
}
v_resetjp_2383_:
{
lean_object* v_fst_2386_; lean_object* v___x_2388_; 
v_fst_2386_ = lean_ctor_get(v_a_2335_, 0);
lean_inc(v_fst_2386_);
lean_dec(v_a_2335_);
if (v_isShared_2341_ == 0)
{
lean_ctor_set(v___x_2340_, 1, v_snd_2318_);
lean_ctor_set(v___x_2340_, 0, v_fst_2386_);
v___x_2388_ = v___x_2340_;
goto v_reusejp_2387_;
}
else
{
lean_object* v_reuseFailAlloc_2392_; 
v_reuseFailAlloc_2392_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2392_, 0, v_fst_2386_);
lean_ctor_set(v_reuseFailAlloc_2392_, 1, v_snd_2318_);
v___x_2388_ = v_reuseFailAlloc_2392_;
goto v_reusejp_2387_;
}
v_reusejp_2387_:
{
lean_object* v___x_2390_; 
if (v_isShared_2385_ == 0)
{
lean_ctor_set(v___x_2384_, 1, v___x_2388_);
lean_ctor_set(v___x_2384_, 0, v_batchOk_2325_);
v___x_2390_ = v___x_2384_;
goto v_reusejp_2389_;
}
else
{
lean_object* v_reuseFailAlloc_2391_; 
v_reuseFailAlloc_2391_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2391_, 0, v_batchOk_2325_);
lean_ctor_set(v_reuseFailAlloc_2391_, 1, v___x_2388_);
v___x_2390_ = v_reuseFailAlloc_2391_;
goto v_reusejp_2389_;
}
v_reusejp_2389_:
{
v_a_2306_ = v___x_2390_;
goto v___jp_2305_;
}
}
}
}
}
}
else
{
lean_object* v_a_2398_; lean_object* v___x_2400_; uint8_t v_isShared_2401_; uint8_t v_isSharedCheck_2405_; 
lean_dec_ref(v_batchOk_2325_);
lean_dec(v_snd_2318_);
lean_dec_ref(v_backend_2297_);
lean_dec_ref(v_ctx_2296_);
v_a_2398_ = lean_ctor_get(v___x_2334_, 0);
v_isSharedCheck_2405_ = !lean_is_exclusive(v___x_2334_);
if (v_isSharedCheck_2405_ == 0)
{
v___x_2400_ = v___x_2334_;
v_isShared_2401_ = v_isSharedCheck_2405_;
goto v_resetjp_2399_;
}
else
{
lean_inc(v_a_2398_);
lean_dec(v___x_2334_);
v___x_2400_ = lean_box(0);
v_isShared_2401_ = v_isSharedCheck_2405_;
goto v_resetjp_2399_;
}
v_resetjp_2399_:
{
lean_object* v___x_2403_; 
if (v_isShared_2401_ == 0)
{
v___x_2403_ = v___x_2400_;
goto v_reusejp_2402_;
}
else
{
lean_object* v_reuseFailAlloc_2404_; 
v_reuseFailAlloc_2404_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2404_, 0, v_a_2398_);
v___x_2403_ = v_reuseFailAlloc_2404_;
goto v_reusejp_2402_;
}
v_reusejp_2402_:
{
return v___x_2403_;
}
}
}
}
}
}
v___jp_2422_:
{
if (lean_obj_tag(v___y_2423_) == 0)
{
lean_object* v_size_2425_; uint8_t v___x_2426_; 
v_size_2425_ = lean_ctor_get(v___x_2298_, 0);
v___x_2426_ = lean_nat_dec_eq(v_size_2425_, v___x_2421_);
if (v___x_2426_ == 0)
{
if (v___x_2299_ == 0)
{
lean_object* v___x_2427_; uint8_t v___x_2428_; 
lean_inc_ref(v_module_2408_);
v___x_2427_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_module_2408_);
v___x_2428_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_2298_, v___x_2427_);
if (v___x_2428_ == 0)
{
if (v___y_2424_ == 0)
{
lean_object* v_modules_2429_; lean_object* v_rejected_2430_; lean_object* v___x_2431_; lean_object* v_parts_2432_; lean_object* v___x_2433_; lean_object* v___x_2434_; uint8_t v___x_2435_; 
v_modules_2429_ = lean_ctor_get(v_fst_2317_, 0);
v_rejected_2430_ = lean_ctor_get(v_fst_2317_, 1);
lean_inc(v_a_2322_);
v___x_2431_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_without(v_a_2322_, v_rejected_2430_);
v_parts_2432_ = lean_ctor_get(v___x_2431_, 3);
lean_inc_ref(v_parts_2432_);
lean_dec_ref(v___x_2431_);
v___x_2433_ = lean_array_get_size(v_parts_2432_);
lean_dec_ref(v_parts_2432_);
v___x_2434_ = lean_array_get_size(v_parts_2410_);
v___x_2435_ = lean_nat_dec_eq(v___x_2433_, v___x_2434_);
if (v___x_2435_ == 0)
{
lean_dec_ref(v___x_2427_);
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
else
{
lean_object* v___x_2437_; uint8_t v_isShared_2438_; uint8_t v_isSharedCheck_2444_; 
lean_inc_ref(v_rejected_2430_);
lean_inc_ref(v_modules_2429_);
v_isSharedCheck_2444_ = !lean_is_exclusive(v_fst_2317_);
if (v_isSharedCheck_2444_ == 0)
{
lean_object* v_unused_2445_; lean_object* v_unused_2446_; 
v_unused_2445_ = lean_ctor_get(v_fst_2317_, 1);
lean_dec(v_unused_2445_);
v_unused_2446_ = lean_ctor_get(v_fst_2317_, 0);
lean_dec(v_unused_2446_);
v___x_2437_ = v_fst_2317_;
v_isShared_2438_ = v_isSharedCheck_2444_;
goto v_resetjp_2436_;
}
else
{
lean_dec(v_fst_2317_);
v___x_2437_ = lean_box(0);
v_isShared_2438_ = v_isSharedCheck_2444_;
goto v_resetjp_2436_;
}
v_resetjp_2436_:
{
lean_object* v___x_2439_; lean_object* v___x_2441_; 
lean_inc_ref(v_module_2408_);
v___x_2439_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_modules_2429_, v_module_2408_, v___x_2413_);
if (v_isShared_2438_ == 0)
{
lean_ctor_set(v___x_2437_, 0, v___x_2439_);
v___x_2441_ = v___x_2437_;
goto v_reusejp_2440_;
}
else
{
lean_object* v_reuseFailAlloc_2443_; 
v_reuseFailAlloc_2443_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2443_, 0, v___x_2439_);
lean_ctor_set(v_reuseFailAlloc_2443_, 1, v_rejected_2430_);
v___x_2441_ = v_reuseFailAlloc_2443_;
goto v_reusejp_2440_;
}
v_reusejp_2440_:
{
lean_object* v___x_2442_; 
v___x_2442_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Embed_Scan_late_spec__4___redArg(v_fst_2313_, v___x_2427_, v___x_2413_);
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v___x_2442_;
v_built_2326_ = v___x_2441_;
v_pending_2327_ = v___x_2420_;
goto v___jp_2323_;
}
}
}
}
else
{
lean_dec_ref(v___x_2427_);
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
}
else
{
lean_dec_ref(v___x_2427_);
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
}
else
{
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
}
else
{
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
}
else
{
v___y_2324_ = v___y_2423_;
v_batchOk_2325_ = v_fst_2313_;
v_built_2326_ = v_fst_2317_;
v_pending_2327_ = v___x_2310_;
goto v___jp_2323_;
}
}
v___jp_2447_:
{
lean_object* v___x_2449_; uint8_t v___x_2450_; 
v___x_2449_ = lean_array_get_size(v___x_2411_);
v___x_2450_ = lean_nat_dec_lt(v___x_2421_, v___x_2449_);
if (v___x_2450_ == 0)
{
lean_dec_ref(v___x_2411_);
v___y_2423_ = v___y_2448_;
v___y_2424_ = v___x_2450_;
goto v___jp_2422_;
}
else
{
if (v___x_2450_ == 0)
{
lean_dec_ref(v___x_2411_);
v___y_2423_ = v___y_2448_;
v___y_2424_ = v___x_2450_;
goto v___jp_2422_;
}
else
{
size_t v___x_2451_; uint8_t v___x_2452_; 
v___x_2451_ = lean_usize_of_nat(v___x_2449_);
v___x_2452_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Models_build_spec__11(v___x_2294_, v_fst_2295_, v_fst_2313_, v___x_2411_, v___x_2416_, v___x_2451_);
lean_dec_ref(v___x_2411_);
v___y_2423_ = v___y_2448_;
v___y_2424_ = v___x_2452_;
goto v___jp_2422_;
}
}
}
}
}
}
v___jp_2305_:
{
size_t v___x_2307_; size_t v___x_2308_; lean_object* v___x_2309_; 
v___x_2307_ = ((size_t)1ULL);
v___x_2308_ = lean_usize_add(v_i_2302_, v___x_2307_);
v___x_2309_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13_spec__15(v_ctx_2296_, v_backend_2297_, v_fst_2295_, v___x_2298_, v___x_2299_, v___x_2294_, v_as_2300_, v_sz_2301_, v___x_2308_, v_a_2306_);
return v___x_2309_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13___boxed(lean_object* v___x_2456_, lean_object* v_fst_2457_, lean_object* v_ctx_2458_, lean_object* v_backend_2459_, lean_object* v___x_2460_, lean_object* v___x_2461_, lean_object* v_as_2462_, lean_object* v_sz_2463_, lean_object* v_i_2464_, lean_object* v_b_2465_, lean_object* v___y_2466_){
_start:
{
uint32_t v_fst_14769__boxed_2467_; uint8_t v___x_14771__boxed_2468_; size_t v_sz_boxed_2469_; size_t v_i_boxed_2470_; lean_object* v_res_2471_; 
v_fst_14769__boxed_2467_ = lean_unbox_uint32(v_fst_2457_);
lean_dec(v_fst_2457_);
v___x_14771__boxed_2468_ = lean_unbox(v___x_2461_);
v_sz_boxed_2469_ = lean_unbox_usize(v_sz_2463_);
lean_dec(v_sz_2463_);
v_i_boxed_2470_ = lean_unbox_usize(v_i_2464_);
lean_dec(v_i_2464_);
v_res_2471_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13(v___x_2456_, v_fst_14769__boxed_2467_, v_ctx_2458_, v_backend_2459_, v___x_2460_, v___x_14771__boxed_2468_, v_as_2462_, v_sz_boxed_2469_, v_i_boxed_2470_, v_b_2465_);
lean_dec_ref(v_as_2462_);
lean_dec_ref(v___x_2460_);
lean_dec_ref(v___x_2456_);
return v_res_2471_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14(lean_object* v_x_2472_, lean_object* v_x_2473_){
_start:
{
if (lean_obj_tag(v_x_2473_) == 0)
{
lean_inc(v_x_2472_);
return v_x_2472_;
}
else
{
lean_object* v_key_2474_; lean_object* v_tail_2475_; lean_object* v___x_2476_; lean_object* v___x_2477_; 
v_key_2474_ = lean_ctor_get(v_x_2473_, 0);
v_tail_2475_ = lean_ctor_get(v_x_2473_, 2);
v___x_2476_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14(v_x_2472_, v_tail_2475_);
lean_inc(v_key_2474_);
v___x_2477_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_2477_, 0, v_key_2474_);
lean_ctor_set(v___x_2477_, 1, v___x_2476_);
return v___x_2477_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14___boxed(lean_object* v_x_2478_, lean_object* v_x_2479_){
_start:
{
lean_object* v_res_2480_; 
v_res_2480_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14(v_x_2478_, v_x_2479_);
lean_dec(v_x_2479_);
lean_dec(v_x_2478_);
return v_res_2480_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(lean_object* v_as_2481_, size_t v_i_2482_, size_t v_stop_2483_, lean_object* v_b_2484_){
_start:
{
uint8_t v___x_2485_; 
v___x_2485_ = lean_usize_dec_eq(v_i_2482_, v_stop_2483_);
if (v___x_2485_ == 0)
{
size_t v___x_2486_; size_t v___x_2487_; lean_object* v___x_2488_; lean_object* v___x_2489_; 
v___x_2486_ = ((size_t)1ULL);
v___x_2487_ = lean_usize_sub(v_i_2482_, v___x_2486_);
v___x_2488_ = lean_array_uget_borrowed(v_as_2481_, v___x_2487_);
v___x_2489_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldrM___at___00Leanfran_Embed_Models_build_spec__14(v_b_2484_, v___x_2488_);
lean_dec(v_b_2484_);
v_i_2482_ = v___x_2487_;
v_b_2484_ = v___x_2489_;
goto _start;
}
else
{
return v_b_2484_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15___boxed(lean_object* v_as_2491_, lean_object* v_i_2492_, lean_object* v_stop_2493_, lean_object* v_b_2494_){
_start:
{
size_t v_i_boxed_2495_; size_t v_stop_boxed_2496_; lean_object* v_res_2497_; 
v_i_boxed_2495_ = lean_unbox_usize(v_i_2492_);
lean_dec(v_i_2492_);
v_stop_boxed_2496_ = lean_unbox_usize(v_stop_2493_);
lean_dec(v_stop_2493_);
v_res_2497_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_as_2491_, v_i_boxed_2495_, v_stop_boxed_2496_, v_b_2494_);
lean_dec_ref(v_as_2491_);
return v_res_2497_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__7(lean_object* v_a_2498_, lean_object* v_a_2499_){
_start:
{
if (lean_obj_tag(v_a_2498_) == 0)
{
lean_object* v___x_2500_; 
v___x_2500_ = l_List_reverse___redArg(v_a_2499_);
return v___x_2500_;
}
else
{
lean_object* v_head_2501_; lean_object* v_tail_2502_; lean_object* v___x_2504_; uint8_t v_isShared_2505_; uint8_t v_isSharedCheck_2512_; 
v_head_2501_ = lean_ctor_get(v_a_2498_, 0);
v_tail_2502_ = lean_ctor_get(v_a_2498_, 1);
v_isSharedCheck_2512_ = !lean_is_exclusive(v_a_2498_);
if (v_isSharedCheck_2512_ == 0)
{
v___x_2504_ = v_a_2498_;
v_isShared_2505_ = v_isSharedCheck_2512_;
goto v_resetjp_2503_;
}
else
{
lean_inc(v_tail_2502_);
lean_inc(v_head_2501_);
lean_dec(v_a_2498_);
v___x_2504_ = lean_box(0);
v_isShared_2505_ = v_isSharedCheck_2512_;
goto v_resetjp_2503_;
}
v_resetjp_2503_:
{
lean_object* v_module_2506_; lean_object* v___x_2507_; lean_object* v___x_2509_; 
v_module_2506_ = lean_ctor_get(v_head_2501_, 0);
lean_inc_ref(v_module_2506_);
lean_dec(v_head_2501_);
v___x_2507_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_unquote(v_module_2506_);
if (v_isShared_2505_ == 0)
{
lean_ctor_set(v___x_2504_, 1, v_a_2499_);
lean_ctor_set(v___x_2504_, 0, v___x_2507_);
v___x_2509_ = v___x_2504_;
goto v_reusejp_2508_;
}
else
{
lean_object* v_reuseFailAlloc_2511_; 
v_reuseFailAlloc_2511_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2511_, 0, v___x_2507_);
lean_ctor_set(v_reuseFailAlloc_2511_, 1, v_a_2499_);
v___x_2509_ = v_reuseFailAlloc_2511_;
goto v_reusejp_2508_;
}
v_reusejp_2508_:
{
v_a_2498_ = v_tail_2502_;
v_a_2499_ = v___x_2509_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__16(lean_object* v_a_2513_, lean_object* v_a_2514_){
_start:
{
if (lean_obj_tag(v_a_2513_) == 0)
{
lean_object* v___x_2515_; 
v___x_2515_ = l_List_reverse___redArg(v_a_2514_);
return v___x_2515_;
}
else
{
lean_object* v_head_2516_; lean_object* v_tail_2517_; lean_object* v___x_2519_; uint8_t v_isShared_2520_; uint8_t v_isSharedCheck_2526_; 
v_head_2516_ = lean_ctor_get(v_a_2513_, 0);
v_tail_2517_ = lean_ctor_get(v_a_2513_, 1);
v_isSharedCheck_2526_ = !lean_is_exclusive(v_a_2513_);
if (v_isSharedCheck_2526_ == 0)
{
v___x_2519_ = v_a_2513_;
v_isShared_2520_ = v_isSharedCheck_2526_;
goto v_resetjp_2518_;
}
else
{
lean_inc(v_tail_2517_);
lean_inc(v_head_2516_);
lean_dec(v_a_2513_);
v___x_2519_ = lean_box(0);
v_isShared_2520_ = v_isSharedCheck_2526_;
goto v_resetjp_2518_;
}
v_resetjp_2518_:
{
lean_object* v_module_2521_; lean_object* v___x_2523_; 
v_module_2521_ = lean_ctor_get(v_head_2516_, 0);
lean_inc_ref(v_module_2521_);
lean_dec(v_head_2516_);
if (v_isShared_2520_ == 0)
{
lean_ctor_set(v___x_2519_, 1, v_a_2514_);
lean_ctor_set(v___x_2519_, 0, v_module_2521_);
v___x_2523_ = v___x_2519_;
goto v_reusejp_2522_;
}
else
{
lean_object* v_reuseFailAlloc_2525_; 
v_reuseFailAlloc_2525_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2525_, 0, v_module_2521_);
lean_ctor_set(v_reuseFailAlloc_2525_, 1, v_a_2514_);
v___x_2523_ = v_reuseFailAlloc_2525_;
goto v_reusejp_2522_;
}
v_reusejp_2522_:
{
v_a_2513_ = v_tail_2517_;
v_a_2514_ = v___x_2523_;
goto _start;
}
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1(void){
_start:
{
lean_object* v___x_2531_; lean_object* v___x_2532_; lean_object* v___x_2533_; 
v___x_2531_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_2532_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2);
v___x_2533_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2533_, 0, v___x_2532_);
lean_ctor_set(v___x_2533_, 1, v___x_2531_);
return v___x_2533_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2(void){
_start:
{
lean_object* v___x_2534_; lean_object* v___x_2535_; lean_object* v___x_2536_; 
v___x_2534_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__1);
v___x_2535_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_2536_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2536_, 0, v___x_2535_);
lean_ctor_set(v___x_2536_, 1, v___x_2534_);
return v___x_2536_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build(lean_object* v_backend_2537_, lean_object* v_ctx_2538_, lean_object* v_translation_2539_, lean_object* v_modules_2540_){
_start:
{
lean_object* v___x_2542_; 
lean_inc_ref(v_ctx_2538_);
lean_inc_ref(v_backend_2537_);
v___x_2542_ = lp_leanfran_x2dcpp_Leanfran_Embed_Workspace_writeModels(v_backend_2537_, v_ctx_2538_, v_translation_2539_, v_modules_2540_);
if (lean_obj_tag(v___x_2542_) == 0)
{
lean_object* v___x_2544_; uint8_t v_isShared_2545_; uint8_t v_isSharedCheck_2628_; 
v_isSharedCheck_2628_ = !lean_is_exclusive(v___x_2542_);
if (v_isSharedCheck_2628_ == 0)
{
lean_object* v_unused_2629_; 
v_unused_2629_ = lean_ctor_get(v___x_2542_, 0);
lean_dec(v_unused_2629_);
v___x_2544_ = v___x_2542_;
v_isShared_2545_ = v_isSharedCheck_2628_;
goto v_resetjp_2543_;
}
else
{
lean_dec(v___x_2542_);
v___x_2544_ = lean_box(0);
v_isShared_2545_ = v_isSharedCheck_2628_;
goto v_resetjp_2543_;
}
v_resetjp_2543_:
{
lean_object* v___x_2546_; lean_object* v___x_2547_; uint8_t v___x_2548_; 
v___x_2546_ = lean_array_get_size(v_modules_2540_);
v___x_2547_ = lean_unsigned_to_nat(0u);
v___x_2548_ = lean_nat_dec_eq(v___x_2546_, v___x_2547_);
if (v___x_2548_ == 0)
{
lean_object* v___x_2549_; size_t v_sz_2550_; size_t v___x_2551_; lean_object* v___x_2552_; lean_object* v___x_2553_; lean_object* v___x_2554_; 
lean_del_object(v___x_2544_);
v___x_2549_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__0));
v_sz_2550_ = lean_array_size(v_modules_2540_);
v___x_2551_ = ((size_t)0ULL);
lean_inc_ref(v_modules_2540_);
v___x_2552_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Models_build_spec__0(v_sz_2550_, v___x_2551_, v_modules_2540_);
v___x_2553_ = l_Array_append___redArg(v___x_2549_, v___x_2552_);
lean_dec_ref(v___x_2552_);
lean_inc_ref(v_ctx_2538_);
v___x_2554_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_lake(v_ctx_2538_, v___x_2553_);
lean_dec_ref(v___x_2553_);
if (lean_obj_tag(v___x_2554_) == 0)
{
lean_object* v_a_2555_; lean_object* v___x_2557_; uint8_t v_isShared_2558_; uint8_t v_isSharedCheck_2615_; 
v_a_2555_ = lean_ctor_get(v___x_2554_, 0);
v_isSharedCheck_2615_ = !lean_is_exclusive(v___x_2554_);
if (v_isSharedCheck_2615_ == 0)
{
v___x_2557_ = v___x_2554_;
v_isShared_2558_ = v_isSharedCheck_2615_;
goto v_resetjp_2556_;
}
else
{
lean_inc(v_a_2555_);
lean_dec(v___x_2554_);
v___x_2557_ = lean_box(0);
v_isShared_2558_ = v_isSharedCheck_2615_;
goto v_resetjp_2556_;
}
v_resetjp_2556_:
{
lean_object* v_fst_2559_; lean_object* v_snd_2560_; lean_object* v___x_2562_; uint8_t v_isShared_2563_; uint8_t v_isSharedCheck_2614_; 
v_fst_2559_ = lean_ctor_get(v_a_2555_, 0);
v_snd_2560_ = lean_ctor_get(v_a_2555_, 1);
v_isSharedCheck_2614_ = !lean_is_exclusive(v_a_2555_);
if (v_isSharedCheck_2614_ == 0)
{
v___x_2562_ = v_a_2555_;
v_isShared_2563_ = v_isSharedCheck_2614_;
goto v_resetjp_2561_;
}
else
{
lean_inc(v_snd_2560_);
lean_inc(v_fst_2559_);
lean_dec(v_a_2555_);
v___x_2562_ = lean_box(0);
v_isShared_2563_ = v_isSharedCheck_2614_;
goto v_resetjp_2561_;
}
v_resetjp_2561_:
{
uint32_t v___x_2564_; uint32_t v___x_2565_; uint8_t v___x_2566_; 
v___x_2564_ = 0;
v___x_2565_ = lean_unbox_uint32(v_fst_2559_);
v___x_2566_ = lean_uint32_dec_eq(v___x_2565_, v___x_2564_);
if (v___x_2566_ == 0)
{
lean_object* v___x_2567_; lean_object* v_buckets_2568_; lean_object* v___x_2569_; lean_object* v___x_2570_; lean_object* v___x_2571_; lean_object* v___x_2572_; lean_object* v___x_2573_; lean_object* v___y_2575_; lean_object* v___x_2599_; uint8_t v___x_2600_; 
lean_del_object(v___x_2562_);
lean_del_object(v___x_2557_);
v___x_2567_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Models_0__Leanfran_Embed_Models_failedTargets(v_snd_2560_);
lean_dec(v_snd_2560_);
v_buckets_2568_ = lean_ctor_get(v___x_2567_, 1);
lean_inc_ref(v_buckets_2568_);
lean_inc_ref(v_modules_2540_);
v___x_2569_ = lean_array_to_list(v_modules_2540_);
v___x_2570_ = lean_box(0);
v___x_2571_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__7(v___x_2569_, v___x_2570_);
v___x_2572_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_2573_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_2571_, v___x_2572_);
lean_dec(v___x_2571_);
v___x_2599_ = lean_array_get_size(v_buckets_2568_);
v___x_2600_ = lean_nat_dec_lt(v___x_2547_, v___x_2599_);
if (v___x_2600_ == 0)
{
lean_dec_ref(v_buckets_2568_);
v___y_2575_ = v___x_2570_;
goto v___jp_2574_;
}
else
{
size_t v___x_2601_; lean_object* v___x_2602_; 
v___x_2601_ = lean_usize_of_nat(v___x_2599_);
v___x_2602_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldrMUnsafe_fold___at___00Leanfran_Embed_Models_build_spec__15(v_buckets_2568_, v___x_2601_, v___x_2551_, v___x_2570_);
lean_dec_ref(v_buckets_2568_);
v___y_2575_ = v___x_2602_;
goto v___jp_2574_;
}
v___jp_2574_:
{
uint32_t v___x_2576_; uint8_t v___x_2577_; lean_object* v___x_2578_; uint32_t v___x_2579_; lean_object* v___x_2580_; 
v___x_2576_ = lean_unbox_uint32(v_fst_2559_);
v___x_2577_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Embed_Models_build_spec__8(v___x_2573_, v___x_2576_, v___y_2575_);
lean_dec(v___y_2575_);
v___x_2578_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___closed__2);
v___x_2579_ = lean_unbox_uint32(v_fst_2559_);
lean_dec(v_fst_2559_);
v___x_2580_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Models_build_spec__13(v___x_2573_, v___x_2579_, v_ctx_2538_, v_backend_2537_, v___x_2567_, v___x_2577_, v_modules_2540_, v_sz_2550_, v___x_2551_, v___x_2578_);
lean_dec_ref(v_modules_2540_);
lean_dec_ref(v___x_2567_);
lean_dec_ref(v___x_2573_);
if (lean_obj_tag(v___x_2580_) == 0)
{
lean_object* v_a_2581_; lean_object* v___x_2583_; uint8_t v_isShared_2584_; uint8_t v_isSharedCheck_2590_; 
v_a_2581_ = lean_ctor_get(v___x_2580_, 0);
v_isSharedCheck_2590_ = !lean_is_exclusive(v___x_2580_);
if (v_isSharedCheck_2590_ == 0)
{
v___x_2583_ = v___x_2580_;
v_isShared_2584_ = v_isSharedCheck_2590_;
goto v_resetjp_2582_;
}
else
{
lean_inc(v_a_2581_);
lean_dec(v___x_2580_);
v___x_2583_ = lean_box(0);
v_isShared_2584_ = v_isSharedCheck_2590_;
goto v_resetjp_2582_;
}
v_resetjp_2582_:
{
lean_object* v_snd_2585_; lean_object* v_fst_2586_; lean_object* v___x_2588_; 
v_snd_2585_ = lean_ctor_get(v_a_2581_, 1);
lean_inc(v_snd_2585_);
lean_dec(v_a_2581_);
v_fst_2586_ = lean_ctor_get(v_snd_2585_, 0);
lean_inc(v_fst_2586_);
lean_dec(v_snd_2585_);
if (v_isShared_2584_ == 0)
{
lean_ctor_set(v___x_2583_, 0, v_fst_2586_);
v___x_2588_ = v___x_2583_;
goto v_reusejp_2587_;
}
else
{
lean_object* v_reuseFailAlloc_2589_; 
v_reuseFailAlloc_2589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2589_, 0, v_fst_2586_);
v___x_2588_ = v_reuseFailAlloc_2589_;
goto v_reusejp_2587_;
}
v_reusejp_2587_:
{
return v___x_2588_;
}
}
}
else
{
lean_object* v_a_2591_; lean_object* v___x_2593_; uint8_t v_isShared_2594_; uint8_t v_isSharedCheck_2598_; 
v_a_2591_ = lean_ctor_get(v___x_2580_, 0);
v_isSharedCheck_2598_ = !lean_is_exclusive(v___x_2580_);
if (v_isSharedCheck_2598_ == 0)
{
v___x_2593_ = v___x_2580_;
v_isShared_2594_ = v_isSharedCheck_2598_;
goto v_resetjp_2592_;
}
else
{
lean_inc(v_a_2591_);
lean_dec(v___x_2580_);
v___x_2593_ = lean_box(0);
v_isShared_2594_ = v_isSharedCheck_2598_;
goto v_resetjp_2592_;
}
v_resetjp_2592_:
{
lean_object* v___x_2596_; 
if (v_isShared_2594_ == 0)
{
v___x_2596_ = v___x_2593_;
goto v_reusejp_2595_;
}
else
{
lean_object* v_reuseFailAlloc_2597_; 
v_reuseFailAlloc_2597_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2597_, 0, v_a_2591_);
v___x_2596_ = v_reuseFailAlloc_2597_;
goto v_reusejp_2595_;
}
v_reusejp_2595_:
{
return v___x_2596_;
}
}
}
}
}
else
{
lean_object* v___x_2603_; lean_object* v___x_2604_; lean_object* v___x_2605_; lean_object* v___x_2606_; lean_object* v___x_2607_; lean_object* v___x_2609_; 
lean_dec(v_snd_2560_);
lean_dec(v_fst_2559_);
lean_dec_ref(v_ctx_2538_);
lean_dec_ref(v_backend_2537_);
v___x_2603_ = lean_array_to_list(v_modules_2540_);
v___x_2604_ = lean_box(0);
v___x_2605_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Models_build_spec__16(v___x_2603_, v___x_2604_);
v___x_2606_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__1);
v___x_2607_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_2605_, v___x_2606_);
lean_dec(v___x_2605_);
if (v_isShared_2563_ == 0)
{
lean_ctor_set(v___x_2562_, 1, v___x_2606_);
lean_ctor_set(v___x_2562_, 0, v___x_2607_);
v___x_2609_ = v___x_2562_;
goto v_reusejp_2608_;
}
else
{
lean_object* v_reuseFailAlloc_2613_; 
v_reuseFailAlloc_2613_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2613_, 0, v___x_2607_);
lean_ctor_set(v_reuseFailAlloc_2613_, 1, v___x_2606_);
v___x_2609_ = v_reuseFailAlloc_2613_;
goto v_reusejp_2608_;
}
v_reusejp_2608_:
{
lean_object* v___x_2611_; 
if (v_isShared_2558_ == 0)
{
lean_ctor_set(v___x_2557_, 0, v___x_2609_);
v___x_2611_ = v___x_2557_;
goto v_reusejp_2610_;
}
else
{
lean_object* v_reuseFailAlloc_2612_; 
v_reuseFailAlloc_2612_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2612_, 0, v___x_2609_);
v___x_2611_ = v_reuseFailAlloc_2612_;
goto v_reusejp_2610_;
}
v_reusejp_2610_:
{
return v___x_2611_;
}
}
}
}
}
}
else
{
lean_object* v_a_2616_; lean_object* v___x_2618_; uint8_t v_isShared_2619_; uint8_t v_isSharedCheck_2623_; 
lean_dec_ref(v_modules_2540_);
lean_dec_ref(v_ctx_2538_);
lean_dec_ref(v_backend_2537_);
v_a_2616_ = lean_ctor_get(v___x_2554_, 0);
v_isSharedCheck_2623_ = !lean_is_exclusive(v___x_2554_);
if (v_isSharedCheck_2623_ == 0)
{
v___x_2618_ = v___x_2554_;
v_isShared_2619_ = v_isSharedCheck_2623_;
goto v_resetjp_2617_;
}
else
{
lean_inc(v_a_2616_);
lean_dec(v___x_2554_);
v___x_2618_ = lean_box(0);
v_isShared_2619_ = v_isSharedCheck_2623_;
goto v_resetjp_2617_;
}
v_resetjp_2617_:
{
lean_object* v___x_2621_; 
if (v_isShared_2619_ == 0)
{
v___x_2621_ = v___x_2618_;
goto v_reusejp_2620_;
}
else
{
lean_object* v_reuseFailAlloc_2622_; 
v_reuseFailAlloc_2622_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2622_, 0, v_a_2616_);
v___x_2621_ = v_reuseFailAlloc_2622_;
goto v_reusejp_2620_;
}
v_reusejp_2620_:
{
return v___x_2621_;
}
}
}
}
else
{
lean_object* v___x_2624_; lean_object* v___x_2626_; 
lean_dec_ref(v_modules_2540_);
lean_dec_ref(v_ctx_2538_);
lean_dec_ref(v_backend_2537_);
v___x_2624_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default___closed__2);
if (v_isShared_2545_ == 0)
{
lean_ctor_set(v___x_2544_, 0, v___x_2624_);
v___x_2626_ = v___x_2544_;
goto v_reusejp_2625_;
}
else
{
lean_object* v_reuseFailAlloc_2627_; 
v_reuseFailAlloc_2627_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2627_, 0, v___x_2624_);
v___x_2626_ = v_reuseFailAlloc_2627_;
goto v_reusejp_2625_;
}
v_reusejp_2625_:
{
return v___x_2626_;
}
}
}
}
else
{
lean_object* v_a_2630_; lean_object* v___x_2632_; uint8_t v_isShared_2633_; uint8_t v_isSharedCheck_2637_; 
lean_dec_ref(v_modules_2540_);
lean_dec_ref(v_ctx_2538_);
lean_dec_ref(v_backend_2537_);
v_a_2630_ = lean_ctor_get(v___x_2542_, 0);
v_isSharedCheck_2637_ = !lean_is_exclusive(v___x_2542_);
if (v_isSharedCheck_2637_ == 0)
{
v___x_2632_ = v___x_2542_;
v_isShared_2633_ = v_isSharedCheck_2637_;
goto v_resetjp_2631_;
}
else
{
lean_inc(v_a_2630_);
lean_dec(v___x_2542_);
v___x_2632_ = lean_box(0);
v_isShared_2633_ = v_isSharedCheck_2637_;
goto v_resetjp_2631_;
}
v_resetjp_2631_:
{
lean_object* v___x_2635_; 
if (v_isShared_2633_ == 0)
{
v___x_2635_ = v___x_2632_;
goto v_reusejp_2634_;
}
else
{
lean_object* v_reuseFailAlloc_2636_; 
v_reuseFailAlloc_2636_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2636_, 0, v_a_2630_);
v___x_2635_ = v_reuseFailAlloc_2636_;
goto v_reusejp_2634_;
}
v_reusejp_2634_:
{
return v___x_2635_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Models_build___boxed(lean_object* v_backend_2638_, lean_object* v_ctx_2639_, lean_object* v_translation_2640_, lean_object* v_modules_2641_, lean_object* v_a_2642_){
_start:
{
lean_object* v_res_2643_; 
v_res_2643_ = lp_leanfran_x2dcpp_Leanfran_Embed_Models_build(v_backend_2638_, v_ctx_2639_, v_translation_2640_, v_modules_2641_);
return v_res_2643_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5(lean_object* v___x_2644_, lean_object* v___x_2645_, lean_object* v_backend_2646_, lean_object* v_ctx_2647_, uint32_t v_fst_2648_, lean_object* v_snd_2649_, lean_object* v_as_2650_, lean_object* v_as_x27_2651_, lean_object* v_b_2652_, lean_object* v_a_2653_){
_start:
{
lean_object* v___x_2655_; 
v___x_2655_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___redArg(v___x_2644_, v___x_2645_, v_backend_2646_, v_ctx_2647_, v_fst_2648_, v_snd_2649_, v_as_2650_, v_as_x27_2651_, v_b_2652_);
return v___x_2655_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5___boxed(lean_object* v___x_2656_, lean_object* v___x_2657_, lean_object* v_backend_2658_, lean_object* v_ctx_2659_, lean_object* v_fst_2660_, lean_object* v_snd_2661_, lean_object* v_as_2662_, lean_object* v_as_x27_2663_, lean_object* v_b_2664_, lean_object* v_a_2665_, lean_object* v___y_2666_){
_start:
{
uint32_t v_fst_15359__boxed_2667_; lean_object* v_res_2668_; 
v_fst_15359__boxed_2667_ = lean_unbox_uint32(v_fst_2660_);
lean_dec(v_fst_2660_);
v_res_2668_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5(v___x_2656_, v___x_2657_, v_backend_2658_, v_ctx_2659_, v_fst_15359__boxed_2667_, v_snd_2661_, v_as_2662_, v_as_x27_2663_, v_b_2664_, v_a_2665_);
lean_dec(v_as_x27_2663_);
lean_dec(v_as_2662_);
lean_dec_ref(v___x_2657_);
return v_res_2668_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9(lean_object* v_ctx_2669_, lean_object* v_backend_2670_, uint32_t v_fst_2671_, lean_object* v_inst_2672_, lean_object* v_a_2673_){
_start:
{
lean_object* v___x_2675_; 
v___x_2675_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___redArg(v_ctx_2669_, v_backend_2670_, v_fst_2671_, v_a_2673_);
return v___x_2675_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9___boxed(lean_object* v_ctx_2676_, lean_object* v_backend_2677_, lean_object* v_fst_2678_, lean_object* v_inst_2679_, lean_object* v_a_2680_, lean_object* v___y_2681_){
_start:
{
uint32_t v_fst_15377__boxed_2682_; lean_object* v_res_2683_; 
v_fst_15377__boxed_2682_ = lean_unbox_uint32(v_fst_2678_);
lean_dec(v_fst_2678_);
v_res_2683_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9(v_ctx_2676_, v_backend_2677_, v_fst_15377__boxed_2682_, v_inst_2679_, v_a_2680_);
return v_res_2683_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5(lean_object* v___x_2684_, lean_object* v___x_2685_, lean_object* v_backend_2686_, lean_object* v_ctx_2687_, uint32_t v_fst_2688_, lean_object* v_snd_2689_, lean_object* v_as_2690_, lean_object* v_as_x27_2691_, lean_object* v_b_2692_, lean_object* v_a_2693_){
_start:
{
lean_object* v___x_2695_; 
v___x_2695_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___redArg(v___x_2684_, v___x_2685_, v_backend_2686_, v_ctx_2687_, v_fst_2688_, v_snd_2689_, v_as_x27_2691_, v_b_2692_);
return v___x_2695_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5___boxed(lean_object* v___x_2696_, lean_object* v___x_2697_, lean_object* v_backend_2698_, lean_object* v_ctx_2699_, lean_object* v_fst_2700_, lean_object* v_snd_2701_, lean_object* v_as_2702_, lean_object* v_as_x27_2703_, lean_object* v_b_2704_, lean_object* v_a_2705_, lean_object* v___y_2706_){
_start:
{
uint32_t v_fst_15390__boxed_2707_; lean_object* v_res_2708_; 
v_fst_15390__boxed_2707_ = lean_unbox_uint32(v_fst_2700_);
lean_dec(v_fst_2700_);
v_res_2708_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00List_forIn_x27_loop___at___00Leanfran_Embed_Models_build_spec__5_spec__5(v___x_2696_, v___x_2697_, v_backend_2698_, v_ctx_2699_, v_fst_15390__boxed_2707_, v_snd_2701_, v_as_2702_, v_as_x27_2703_, v_b_2704_, v_a_2705_);
lean_dec(v_as_x27_2703_);
lean_dec(v_as_2702_);
lean_dec_ref(v___x_2697_);
return v_res_2708_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10(lean_object* v_ctx_2709_, lean_object* v_backend_2710_, uint32_t v_fst_2711_, lean_object* v_inst_2712_, lean_object* v_a_2713_){
_start:
{
lean_object* v___x_2715_; 
v___x_2715_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___redArg(v_ctx_2709_, v_backend_2710_, v_fst_2711_, v_a_2713_);
return v___x_2715_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10___boxed(lean_object* v_ctx_2716_, lean_object* v_backend_2717_, lean_object* v_fst_2718_, lean_object* v_inst_2719_, lean_object* v_a_2720_, lean_object* v___y_2721_){
_start:
{
uint32_t v_fst_15408__boxed_2722_; lean_object* v_res_2723_; 
v_fst_15408__boxed_2722_ = lean_unbox_uint32(v_fst_2718_);
lean_dec(v_fst_2718_);
v_res_2723_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Init_While_0__repeatM_erased___at___00Leanfran_Embed_Models_build_spec__9_spec__10(v_ctx_2716_, v_backend_2717_, v_fst_15408__boxed_2722_, v_inst_2719_, v_a_2720_);
return v_res_2723_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Workspace(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Models(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Workspace(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default = _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt_default);
lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt = _init_lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_Models_instInhabitedBuilt);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
