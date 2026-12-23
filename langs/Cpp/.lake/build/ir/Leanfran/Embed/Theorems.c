// Lean compiler output
// Module: Leanfran.Embed.Theorems
// Imports: public import Init public meta import Init public import Leanfran.Embed.Verify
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
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(uint8_t);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(lean_object*, lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
size_t lean_array_size(lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(uint8_t, lean_object*, lean_object*, lean_object*);
lean_object* l_String_dropPrefix___at___00String_stripPrefix_spec__0(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*);
lean_object* l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_IO_Process_output(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lean_uint32_to_nat(uint32_t);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2_spec__3(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Scan_late(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__1___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Scan_closure(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__1___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2_spec__3_spec__4(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256(lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_early_spec__0(lean_object*, lean_object*, size_t, size_t);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_filesHash(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_inputs_spec__0(size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(uint8_t);
lean_object* l_Lean_Json_getObjValAs_x3f___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* l_Lean_Array_fromJson_x3f(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonStatus___lam__1(lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* l_Lean_Json_getNat_x3f(lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " ["};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "]: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "theorems"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "block"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "status"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem___boxed(lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0(uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3_spec__4(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status(lean_object*, lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "line"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "column"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "axioms"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "detail"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__5_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getStr_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_instFromJsonStatus___lam__1, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getNat_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__2_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Array_fromJson_x3f, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__3_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0, .m_arity = 5, .m_num_fixed = 4, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__3_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__4_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "namespace"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2(lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 34, .m_capacity = 34, .m_length = 33, .m_data = "invalid theorems check response: "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ": error: "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "env"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "--lang"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--modules"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 8, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 29, .m_capacity = 29, .m_length = 28, .m_data = " theorems check exited with "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__11_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__12_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text(lean_object* v_row_4_){
_start:
{
lean_object* v_block_5_; lean_object* v_name_x3f_6_; uint8_t v_status_7_; lean_object* v___x_8_; lean_object* v___x_9_; lean_object* v___y_11_; 
v_block_5_ = lean_ctor_get(v_row_4_, 0);
lean_inc_ref(v_block_5_);
v_name_x3f_6_ = lean_ctor_get(v_row_4_, 1);
lean_inc(v_name_x3f_6_);
v_status_7_ = lean_ctor_get_uint8(v_row_4_, sizeof(void*)*2);
lean_dec_ref(v_row_4_);
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__0));
v___x_9_ = lean_string_append(v_block_5_, v___x_8_);
if (lean_obj_tag(v_name_x3f_6_) == 0)
{
lean_object* v___x_17_; 
v___x_17_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__2));
v___y_11_ = v___x_17_;
goto v___jp_10_;
}
else
{
lean_object* v_val_18_; 
v_val_18_ = lean_ctor_get(v_name_x3f_6_, 0);
lean_inc(v_val_18_);
lean_dec_ref_known(v_name_x3f_6_, 1);
v___y_11_ = v_val_18_;
goto v___jp_10_;
}
v___jp_10_:
{
lean_object* v___x_12_; lean_object* v___x_13_; lean_object* v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; 
v___x_12_ = lean_string_append(v___x_9_, v___y_11_);
lean_dec_ref(v___y_11_);
v___x_13_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__1));
v___x_14_ = lean_string_append(v___x_12_, v___x_13_);
v___x_15_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_7_);
v___x_16_ = lean_string_append(v___x_14_, v___x_15_);
lean_dec_ref(v___x_15_);
return v___x_16_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0(lean_object* v_row_22_){
_start:
{
lean_object* v_block_23_; lean_object* v_name_x3f_24_; uint8_t v_status_25_; lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; lean_object* v___x_32_; lean_object* v___x_33_; lean_object* v___x_34_; lean_object* v___x_35_; lean_object* v___y_37_; 
v_block_23_ = lean_ctor_get(v_row_22_, 0);
lean_inc_ref(v_block_23_);
v_name_x3f_24_ = lean_ctor_get(v_row_22_, 1);
lean_inc(v_name_x3f_24_);
v_status_25_ = lean_ctor_get_uint8(v_row_22_, sizeof(void*)*2);
lean_dec_ref(v_row_22_);
v___x_26_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__0));
v___x_27_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_27_, 0, v_block_23_);
v___x_28_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_28_, 0, v___x_26_);
lean_ctor_set(v___x_28_, 1, v___x_27_);
v___x_29_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1));
v___x_30_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_25_);
v___x_31_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_31_, 0, v___x_30_);
v___x_32_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_32_, 0, v___x_29_);
lean_ctor_set(v___x_32_, 1, v___x_31_);
v___x_33_ = lean_box(0);
v___x_34_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_34_, 0, v___x_32_);
lean_ctor_set(v___x_34_, 1, v___x_33_);
v___x_35_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_35_, 0, v___x_28_);
lean_ctor_set(v___x_35_, 1, v___x_34_);
if (lean_obj_tag(v_name_x3f_24_) == 0)
{
v___y_37_ = v___x_33_;
goto v___jp_36_;
}
else
{
lean_object* v_val_40_; lean_object* v___x_42_; uint8_t v_isShared_43_; uint8_t v_isSharedCheck_50_; 
v_val_40_ = lean_ctor_get(v_name_x3f_24_, 0);
v_isSharedCheck_50_ = !lean_is_exclusive(v_name_x3f_24_);
if (v_isSharedCheck_50_ == 0)
{
v___x_42_ = v_name_x3f_24_;
v_isShared_43_ = v_isSharedCheck_50_;
goto v_resetjp_41_;
}
else
{
lean_inc(v_val_40_);
lean_dec(v_name_x3f_24_);
v___x_42_ = lean_box(0);
v_isShared_43_ = v_isSharedCheck_50_;
goto v_resetjp_41_;
}
v_resetjp_41_:
{
lean_object* v___x_44_; lean_object* v___x_46_; 
v___x_44_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2));
if (v_isShared_43_ == 0)
{
lean_ctor_set_tag(v___x_42_, 3);
v___x_46_ = v___x_42_;
goto v_reusejp_45_;
}
else
{
lean_object* v_reuseFailAlloc_49_; 
v_reuseFailAlloc_49_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_49_, 0, v_val_40_);
v___x_46_ = v_reuseFailAlloc_49_;
goto v_reusejp_45_;
}
v_reusejp_45_:
{
lean_object* v___x_47_; lean_object* v___x_48_; 
v___x_47_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_47_, 0, v___x_44_);
lean_ctor_set(v___x_47_, 1, v___x_46_);
v___x_48_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_48_, 0, v___x_47_);
lean_ctor_set(v___x_48_, 1, v___x_33_);
v___y_37_ = v___x_48_;
goto v___jp_36_;
}
}
}
v___jp_36_:
{
lean_object* v___x_38_; lean_object* v___x_39_; 
v___x_38_ = l_List_appendTR___redArg(v___x_35_, v___y_37_);
v___x_39_ = l_Lean_Json_mkObj(v___x_38_);
lean_dec(v___x_38_);
return v___x_39_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem(lean_object* v_t_53_){
_start:
{
lean_object* v_block_54_; lean_object* v_name_55_; uint8_t v_status_56_; lean_object* v___x_57_; lean_object* v___x_58_; 
v_block_54_ = lean_ctor_get(v_t_53_, 0);
v_name_55_ = lean_ctor_get(v_t_53_, 1);
v_status_56_ = lean_ctor_get_uint8(v_t_53_, sizeof(void*)*6);
lean_inc_ref(v_name_55_);
v___x_57_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_57_, 0, v_name_55_);
lean_inc_ref(v_block_54_);
v___x_58_ = lean_alloc_ctor(0, 2, 1);
lean_ctor_set(v___x_58_, 0, v_block_54_);
lean_ctor_set(v___x_58_, 1, v___x_57_);
lean_ctor_set_uint8(v___x_58_, sizeof(void*)*2, v_status_56_);
return v___x_58_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem___boxed(lean_object* v_t_59_){
_start:
{
lean_object* v_res_60_; 
v_res_60_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem(v_t_59_);
lean_dec_ref(v_t_59_);
return v_res_60_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0(void){
_start:
{
uint8_t v___x_61_; lean_object* v___x_62_; 
v___x_61_ = 7;
v___x_62_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_61_);
return v___x_62_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0(uint8_t v_require_63_, lean_object* v_as_64_, size_t v_i_65_, size_t v_stop_66_){
_start:
{
uint8_t v___x_67_; 
v___x_67_ = lean_usize_dec_eq(v_i_65_, v_stop_66_);
if (v___x_67_ == 0)
{
uint8_t v___x_68_; uint8_t v___y_70_; 
v___x_68_ = 1;
if (v_require_63_ == 0)
{
lean_object* v___x_74_; uint8_t v_status_75_; uint8_t v___x_76_; 
v___x_74_ = lean_array_uget_borrowed(v_as_64_, v_i_65_);
v_status_75_ = lean_ctor_get_uint8(v___x_74_, sizeof(void*)*2);
v___x_76_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(v_status_75_);
if (v___x_76_ == 0)
{
lean_object* v___x_77_; lean_object* v___x_78_; uint8_t v___x_79_; 
v___x_77_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v_status_75_);
v___x_78_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___closed__0);
v___x_79_ = lean_nat_dec_eq(v___x_77_, v___x_78_);
lean_dec(v___x_77_);
v___y_70_ = v___x_79_;
goto v___jp_69_;
}
else
{
v___y_70_ = v___x_76_;
goto v___jp_69_;
}
}
else
{
return v___x_68_;
}
v___jp_69_:
{
if (v___y_70_ == 0)
{
size_t v___x_71_; size_t v___x_72_; 
v___x_71_ = ((size_t)1ULL);
v___x_72_ = lean_usize_add(v_i_65_, v___x_71_);
v_i_65_ = v___x_72_;
goto _start;
}
else
{
return v___x_68_;
}
}
}
else
{
uint8_t v___x_80_; 
v___x_80_ = 0;
return v___x_80_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0___boxed(lean_object* v_require_81_, lean_object* v_as_82_, lean_object* v_i_83_, lean_object* v_stop_84_){
_start:
{
uint8_t v_require_boxed_85_; size_t v_i_boxed_86_; size_t v_stop_boxed_87_; uint8_t v_res_88_; lean_object* v_r_89_; 
v_require_boxed_85_ = lean_unbox(v_require_81_);
v_i_boxed_86_ = lean_unbox_usize(v_i_83_);
lean_dec(v_i_83_);
v_stop_boxed_87_ = lean_unbox_usize(v_stop_84_);
lean_dec(v_stop_84_);
v_res_88_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0(v_require_boxed_85_, v_as_82_, v_i_boxed_86_, v_stop_boxed_87_);
lean_dec_ref(v_as_82_);
v_r_89_ = lean_box(v_res_88_);
return v_r_89_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(uint8_t v_require_90_, lean_object* v_rows_91_){
_start:
{
lean_object* v___x_92_; lean_object* v___x_93_; uint8_t v___x_94_; 
v___x_92_ = lean_unsigned_to_nat(0u);
v___x_93_ = lean_array_get_size(v_rows_91_);
v___x_94_ = lean_nat_dec_lt(v___x_92_, v___x_93_);
if (v___x_94_ == 0)
{
return v___x_94_;
}
else
{
if (v___x_94_ == 0)
{
return v___x_94_;
}
else
{
size_t v___x_95_; size_t v___x_96_; uint8_t v___x_97_; 
v___x_95_ = ((size_t)0ULL);
v___x_96_ = lean_usize_of_nat(v___x_93_);
v___x_97_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_unmet_spec__0(v_require_90_, v_rows_91_, v___x_95_, v___x_96_);
return v___x_97_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet___boxed(lean_object* v_require_98_, lean_object* v_rows_99_){
_start:
{
uint8_t v_require_boxed_100_; uint8_t v_res_101_; lean_object* v_r_102_; 
v_require_boxed_100_ = lean_unbox(v_require_98_);
v_res_101_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_unmet(v_require_boxed_100_, v_rows_99_);
lean_dec_ref(v_rows_99_);
v_r_102_ = lean_box(v_res_101_);
return v_r_102_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(lean_object* v_as_103_, size_t v_i_104_, size_t v_stop_105_, lean_object* v_b_106_){
_start:
{
lean_object* v___y_108_; uint8_t v___x_112_; 
v___x_112_ = lean_usize_dec_eq(v_i_104_, v_stop_105_);
if (v___x_112_ == 0)
{
lean_object* v___x_113_; uint8_t v_theorems_114_; 
v___x_113_ = lean_array_uget_borrowed(v_as_103_, v_i_104_);
v_theorems_114_ = lean_ctor_get_uint8(v___x_113_, sizeof(void*)*13 + 1);
if (v_theorems_114_ == 0)
{
v___y_108_ = v_b_106_;
goto v___jp_107_;
}
else
{
lean_object* v___x_115_; 
lean_inc(v___x_113_);
v___x_115_ = lean_array_push(v_b_106_, v___x_113_);
v___y_108_ = v___x_115_;
goto v___jp_107_;
}
}
else
{
return v_b_106_;
}
v___jp_107_:
{
size_t v___x_109_; size_t v___x_110_; 
v___x_109_ = ((size_t)1ULL);
v___x_110_ = lean_usize_add(v_i_104_, v___x_109_);
v_i_104_ = v___x_110_;
v_b_106_ = v___y_108_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4___boxed(lean_object* v_as_116_, lean_object* v_i_117_, lean_object* v_stop_118_, lean_object* v_b_119_){
_start:
{
size_t v_i_boxed_120_; size_t v_stop_boxed_121_; lean_object* v_res_122_; 
v_i_boxed_120_ = lean_unbox_usize(v_i_117_);
lean_dec(v_i_117_);
v_stop_boxed_121_ = lean_unbox_usize(v_stop_118_);
lean_dec(v_stop_118_);
v_res_122_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(v_as_116_, v_i_boxed_120_, v_stop_boxed_121_, v_b_119_);
lean_dec_ref(v_as_116_);
return v_res_122_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2(lean_object* v_x_123_){
_start:
{
lean_object* v_fst_124_; lean_object* v_snd_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; lean_object* v___x_132_; 
v_fst_124_ = lean_ctor_get(v_x_123_, 0);
v_snd_125_ = lean_ctor_get(v_x_123_, 1);
lean_inc(v_fst_124_);
v___x_126_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_126_, 0, v_fst_124_);
v___x_127_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2_spec__3_spec__4(v_snd_125_);
v___x_128_ = lean_unsigned_to_nat(2u);
v___x_129_ = lean_mk_empty_array_with_capacity(v___x_128_);
v___x_130_ = lean_array_push(v___x_129_, v___x_126_);
v___x_131_ = lean_array_push(v___x_130_, v___x_127_);
v___x_132_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_132_, 0, v___x_131_);
return v___x_132_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2___boxed(lean_object* v_x_133_){
_start:
{
lean_object* v_res_134_; 
v_res_134_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2(v_x_133_);
lean_dec_ref(v_x_133_);
return v_res_134_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3_spec__4(lean_object* v_x_135_){
_start:
{
lean_object* v_fst_136_; lean_object* v_snd_137_; lean_object* v___x_138_; lean_object* v___x_139_; lean_object* v___x_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; 
v_fst_136_ = lean_ctor_get(v_x_135_, 0);
lean_inc(v_fst_136_);
v_snd_137_ = lean_ctor_get(v_x_135_, 1);
lean_inc(v_snd_137_);
lean_dec_ref(v_x_135_);
v___x_138_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2_spec__3(v_fst_136_);
v___x_139_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2_spec__3(v_snd_137_);
v___x_140_ = lean_unsigned_to_nat(2u);
v___x_141_ = lean_mk_empty_array_with_capacity(v___x_140_);
v___x_142_ = lean_array_push(v___x_141_, v___x_138_);
v___x_143_ = lean_array_push(v___x_142_, v___x_139_);
v___x_144_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_144_, 0, v___x_143_);
return v___x_144_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3(lean_object* v_x_145_){
_start:
{
lean_object* v_fst_146_; lean_object* v_snd_147_; lean_object* v___x_148_; lean_object* v___x_149_; lean_object* v___x_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; 
v_fst_146_ = lean_ctor_get(v_x_145_, 0);
lean_inc(v_fst_146_);
v_snd_147_ = lean_ctor_get(v_x_145_, 1);
lean_inc(v_snd_147_);
lean_dec_ref(v_x_145_);
v___x_148_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3_spec__4(v_snd_147_);
v___x_149_ = lean_unsigned_to_nat(2u);
v___x_150_ = lean_mk_empty_array_with_capacity(v___x_149_);
v___x_151_ = lean_array_push(v___x_150_, v_fst_146_);
v___x_152_ = lean_array_push(v___x_151_, v___x_148_);
v___x_153_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_153_, 0, v___x_152_);
return v___x_153_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2(lean_object* v_x_154_){
_start:
{
lean_object* v_fst_155_; lean_object* v_snd_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; lean_object* v___x_160_; lean_object* v___x_161_; lean_object* v___x_162_; lean_object* v___x_163_; 
v_fst_155_ = lean_ctor_get(v_x_154_, 0);
lean_inc(v_fst_155_);
v_snd_156_ = lean_ctor_get(v_x_154_, 1);
lean_inc(v_snd_156_);
lean_dec_ref(v_x_154_);
v___x_157_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__2(v_fst_155_);
lean_dec(v_fst_155_);
v___x_158_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2_spec__3(v_snd_156_);
v___x_159_ = lean_unsigned_to_nat(2u);
v___x_160_ = lean_mk_empty_array_with_capacity(v___x_159_);
v___x_161_ = lean_array_push(v___x_160_, v___x_157_);
v___x_162_ = lean_array_push(v___x_161_, v___x_158_);
v___x_163_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_163_, 0, v___x_162_);
return v___x_163_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1(lean_object* v___x_165_, size_t v_sz_166_, size_t v_i_167_, lean_object* v_bs_168_){
_start:
{
uint8_t v___x_169_; 
v___x_169_ = lean_usize_dec_lt(v_i_167_, v_sz_166_);
if (v___x_169_ == 0)
{
return v_bs_168_;
}
else
{
lean_object* v_v_170_; lean_object* v_name_171_; lean_object* v___x_172_; lean_object* v_bs_x27_173_; lean_object* v___x_174_; lean_object* v___x_175_; lean_object* v___x_176_; size_t v___x_177_; size_t v___x_178_; lean_object* v___x_179_; 
v_v_170_ = lean_array_uget_borrowed(v_bs_168_, v_i_167_);
v_name_171_ = lean_ctor_get(v_v_170_, 0);
lean_inc_ref(v_name_171_);
v___x_172_ = lean_unsigned_to_nat(0u);
v_bs_x27_173_ = lean_array_uset(v_bs_168_, v_i_167_, v___x_172_);
v___x_174_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0));
v___x_175_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00__private_Leanfran_Embed_Sync_0__Leanfran_Embed_Sync_install_spec__1___redArg(v___x_165_, v_name_171_, v___x_174_);
v___x_176_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_176_, 0, v_name_171_);
lean_ctor_set(v___x_176_, 1, v___x_175_);
v___x_177_ = ((size_t)1ULL);
v___x_178_ = lean_usize_add(v_i_167_, v___x_177_);
v___x_179_ = lean_array_uset(v_bs_x27_173_, v_i_167_, v___x_176_);
v_i_167_ = v___x_178_;
v_bs_168_ = v___x_179_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___boxed(lean_object* v___x_181_, lean_object* v_sz_182_, lean_object* v_i_183_, lean_object* v_bs_184_){
_start:
{
size_t v_sz_boxed_185_; size_t v_i_boxed_186_; lean_object* v_res_187_; 
v_sz_boxed_185_ = lean_unbox_usize(v_sz_182_);
lean_dec(v_sz_182_);
v_i_boxed_186_ = lean_unbox_usize(v_i_183_);
lean_dec(v_i_183_);
v_res_187_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1(v___x_181_, v_sz_boxed_185_, v_i_boxed_186_, v_bs_184_);
lean_dec_ref(v___x_181_);
return v_res_187_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3(lean_object* v_scan_190_, lean_object* v___x_191_, lean_object* v_backend_192_, lean_object* v_a_193_, lean_object* v_late_194_, lean_object* v_proofs_195_, lean_object* v_as_196_, size_t v_sz_197_, size_t v_i_198_, lean_object* v_b_199_){
_start:
{
uint8_t v___x_201_; 
v___x_201_ = lean_usize_dec_lt(v_i_198_, v_sz_197_);
if (v___x_201_ == 0)
{
lean_object* v___x_202_; 
lean_dec_ref(v_proofs_195_);
lean_dec_ref(v_a_193_);
lean_dec_ref(v_backend_192_);
lean_dec_ref(v_scan_190_);
v___x_202_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_202_, 0, v_b_199_);
return v___x_202_;
}
else
{
lean_object* v___x_203_; lean_object* v___x_204_; lean_object* v_a_205_; lean_object* v___x_206_; size_t v_sz_207_; size_t v___x_208_; lean_object* v___x_209_; lean_object* v___y_211_; lean_object* v___x_249_; uint8_t v___x_250_; 
v___x_203_ = lean_unsigned_to_nat(0u);
v___x_204_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___closed__0));
v_a_205_ = lean_array_uget_borrowed(v_as_196_, v_i_198_);
lean_inc(v_a_205_);
v___x_206_ = lp_leanfran_x2dcpp_Leanfran_Embed_Scan_closure(v_scan_190_, v_a_205_);
v_sz_207_ = lean_array_size(v___x_206_);
v___x_208_ = ((size_t)0ULL);
v___x_209_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1(v___x_191_, v_sz_207_, v___x_208_, v___x_206_);
v___x_249_ = lean_array_get_size(v_late_194_);
v___x_250_ = lean_nat_dec_lt(v___x_203_, v___x_249_);
if (v___x_250_ == 0)
{
v___y_211_ = v___x_204_;
goto v___jp_210_;
}
else
{
if (v___x_250_ == 0)
{
v___y_211_ = v___x_204_;
goto v___jp_210_;
}
else
{
size_t v___x_251_; uint8_t v___x_252_; 
v___x_251_ = lean_usize_of_nat(v___x_249_);
v___x_252_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_early_spec__0(v_a_205_, v_late_194_, v___x_208_, v___x_251_);
if (v___x_252_ == 0)
{
v___y_211_ = v___x_204_;
goto v___jp_210_;
}
else
{
lean_inc_ref(v_proofs_195_);
v___y_211_ = v_proofs_195_;
goto v___jp_210_;
}
}
}
v___jp_210_:
{
lean_object* v_require_212_; lean_object* v_theoremInputs_213_; lean_object* v___x_214_; lean_object* v___x_215_; lean_object* v___x_216_; lean_object* v___x_217_; lean_object* v___x_218_; lean_object* v___x_219_; lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; 
v_require_212_ = lean_ctor_get(v_scan_190_, 1);
v_theoremInputs_213_ = lean_ctor_get(v_scan_190_, 10);
lean_inc_ref(v_backend_192_);
v___x_214_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(v_backend_192_);
lean_inc_ref(v_theoremInputs_213_);
lean_inc_ref(v_a_193_);
v___x_215_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_215_, 0, v_a_193_);
lean_ctor_set(v___x_215_, 1, v_theoremInputs_213_);
v___x_216_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_216_, 0, v___x_214_);
lean_ctor_set(v___x_216_, 1, v___x_215_);
lean_inc_ref(v_require_212_);
v___x_217_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v_require_212_);
v___x_218_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_218_, 0, v___x_209_);
lean_ctor_set(v___x_218_, 1, v___y_211_);
v___x_219_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_219_, 0, v___x_217_);
lean_ctor_set(v___x_219_, 1, v___x_218_);
v___x_220_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_220_, 0, v___x_216_);
lean_ctor_set(v___x_220_, 1, v___x_219_);
v___x_221_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Theorems_blocks_spec__2(v___x_220_);
v___x_222_ = l_Lean_Json_compress(v___x_221_);
v___x_223_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256(v___x_222_);
if (lean_obj_tag(v___x_223_) == 0)
{
lean_object* v_origin_224_; lean_object* v_a_225_; lean_object* v_name_226_; lean_object* v_file_227_; lean_object* v___x_229_; uint8_t v_isShared_230_; uint8_t v_isSharedCheck_238_; 
v_origin_224_ = lean_ctor_get(v_a_205_, 7);
lean_inc_ref(v_origin_224_);
v_a_225_ = lean_ctor_get(v___x_223_, 0);
lean_inc(v_a_225_);
lean_dec_ref_known(v___x_223_, 1);
v_name_226_ = lean_ctor_get(v_a_205_, 0);
v_file_227_ = lean_ctor_get(v_origin_224_, 0);
v_isSharedCheck_238_ = !lean_is_exclusive(v_origin_224_);
if (v_isSharedCheck_238_ == 0)
{
lean_object* v_unused_239_; lean_object* v_unused_240_; 
v_unused_239_ = lean_ctor_get(v_origin_224_, 2);
lean_dec(v_unused_239_);
v_unused_240_ = lean_ctor_get(v_origin_224_, 1);
lean_dec(v_unused_240_);
v___x_229_ = v_origin_224_;
v_isShared_230_ = v_isSharedCheck_238_;
goto v_resetjp_228_;
}
else
{
lean_inc(v_file_227_);
lean_dec(v_origin_224_);
v___x_229_ = lean_box(0);
v_isShared_230_ = v_isSharedCheck_238_;
goto v_resetjp_228_;
}
v_resetjp_228_:
{
lean_object* v___x_232_; 
lean_inc_ref(v_name_226_);
if (v_isShared_230_ == 0)
{
lean_ctor_set(v___x_229_, 2, v_a_225_);
lean_ctor_set(v___x_229_, 1, v_file_227_);
lean_ctor_set(v___x_229_, 0, v_name_226_);
v___x_232_ = v___x_229_;
goto v_reusejp_231_;
}
else
{
lean_object* v_reuseFailAlloc_237_; 
v_reuseFailAlloc_237_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v_reuseFailAlloc_237_, 0, v_name_226_);
lean_ctor_set(v_reuseFailAlloc_237_, 1, v_file_227_);
lean_ctor_set(v_reuseFailAlloc_237_, 2, v_a_225_);
v___x_232_ = v_reuseFailAlloc_237_;
goto v_reusejp_231_;
}
v_reusejp_231_:
{
lean_object* v___x_233_; size_t v___x_234_; size_t v___x_235_; 
v___x_233_ = lean_array_push(v_b_199_, v___x_232_);
v___x_234_ = ((size_t)1ULL);
v___x_235_ = lean_usize_add(v_i_198_, v___x_234_);
v_i_198_ = v___x_235_;
v_b_199_ = v___x_233_;
goto _start;
}
}
}
else
{
lean_object* v_a_241_; lean_object* v___x_243_; uint8_t v_isShared_244_; uint8_t v_isSharedCheck_248_; 
lean_dec_ref(v_b_199_);
lean_dec_ref(v_proofs_195_);
lean_dec_ref(v_a_193_);
lean_dec_ref(v_backend_192_);
lean_dec_ref(v_scan_190_);
v_a_241_ = lean_ctor_get(v___x_223_, 0);
v_isSharedCheck_248_ = !lean_is_exclusive(v___x_223_);
if (v_isSharedCheck_248_ == 0)
{
v___x_243_ = v___x_223_;
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
else
{
lean_inc(v_a_241_);
lean_dec(v___x_223_);
v___x_243_ = lean_box(0);
v_isShared_244_ = v_isSharedCheck_248_;
goto v_resetjp_242_;
}
v_resetjp_242_:
{
lean_object* v___x_246_; 
if (v_isShared_244_ == 0)
{
v___x_246_ = v___x_243_;
goto v_reusejp_245_;
}
else
{
lean_object* v_reuseFailAlloc_247_; 
v_reuseFailAlloc_247_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___boxed(lean_object* v_scan_253_, lean_object* v___x_254_, lean_object* v_backend_255_, lean_object* v_a_256_, lean_object* v_late_257_, lean_object* v_proofs_258_, lean_object* v_as_259_, lean_object* v_sz_260_, lean_object* v_i_261_, lean_object* v_b_262_, lean_object* v___y_263_){
_start:
{
size_t v_sz_boxed_264_; size_t v_i_boxed_265_; lean_object* v_res_266_; 
v_sz_boxed_264_ = lean_unbox_usize(v_sz_260_);
lean_dec(v_sz_260_);
v_i_boxed_265_ = lean_unbox_usize(v_i_261_);
lean_dec(v_i_261_);
v_res_266_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3(v_scan_253_, v___x_254_, v_backend_255_, v_a_256_, v_late_257_, v_proofs_258_, v_as_259_, v_sz_boxed_264_, v_i_boxed_265_, v_b_262_);
lean_dec_ref(v_as_259_);
lean_dec_ref(v_late_257_);
lean_dec_ref(v___x_254_);
return v_res_266_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0(lean_object* v_scan_267_, lean_object* v_late_268_, lean_object* v_x_269_, lean_object* v_x_270_){
_start:
{
if (lean_obj_tag(v_x_269_) == 0)
{
lean_object* v___x_272_; lean_object* v___x_273_; 
lean_dec_ref(v_scan_267_);
v___x_272_ = l_List_reverse___redArg(v_x_270_);
v___x_273_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_273_, 0, v___x_272_);
return v___x_273_;
}
else
{
lean_object* v_head_274_; lean_object* v_tail_275_; lean_object* v___x_277_; uint8_t v_isShared_278_; uint8_t v_isSharedCheck_295_; 
v_head_274_ = lean_ctor_get(v_x_269_, 0);
v_tail_275_ = lean_ctor_get(v_x_269_, 1);
v_isSharedCheck_295_ = !lean_is_exclusive(v_x_269_);
if (v_isSharedCheck_295_ == 0)
{
v___x_277_ = v_x_269_;
v_isShared_278_ = v_isSharedCheck_295_;
goto v_resetjp_276_;
}
else
{
lean_inc(v_tail_275_);
lean_inc(v_head_274_);
lean_dec(v_x_269_);
v___x_277_ = lean_box(0);
v_isShared_278_ = v_isSharedCheck_295_;
goto v_resetjp_276_;
}
v_resetjp_276_:
{
lean_object* v___x_279_; 
lean_inc(v_head_274_);
lean_inc_ref(v_scan_267_);
v___x_279_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(v_scan_267_, v_late_268_, v_head_274_);
if (lean_obj_tag(v___x_279_) == 0)
{
lean_object* v_a_280_; lean_object* v_name_281_; lean_object* v___x_282_; lean_object* v___x_284_; 
v_a_280_ = lean_ctor_get(v___x_279_, 0);
lean_inc(v_a_280_);
lean_dec_ref_known(v___x_279_, 1);
v_name_281_ = lean_ctor_get(v_head_274_, 0);
lean_inc_ref(v_name_281_);
lean_dec(v_head_274_);
v___x_282_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_282_, 0, v_name_281_);
lean_ctor_set(v___x_282_, 1, v_a_280_);
if (v_isShared_278_ == 0)
{
lean_ctor_set(v___x_277_, 1, v_x_270_);
lean_ctor_set(v___x_277_, 0, v___x_282_);
v___x_284_ = v___x_277_;
goto v_reusejp_283_;
}
else
{
lean_object* v_reuseFailAlloc_286_; 
v_reuseFailAlloc_286_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_286_, 0, v___x_282_);
lean_ctor_set(v_reuseFailAlloc_286_, 1, v_x_270_);
v___x_284_ = v_reuseFailAlloc_286_;
goto v_reusejp_283_;
}
v_reusejp_283_:
{
v_x_269_ = v_tail_275_;
v_x_270_ = v___x_284_;
goto _start;
}
}
else
{
lean_object* v_a_287_; lean_object* v___x_289_; uint8_t v_isShared_290_; uint8_t v_isSharedCheck_294_; 
lean_del_object(v___x_277_);
lean_dec(v_tail_275_);
lean_dec(v_head_274_);
lean_dec(v_x_270_);
lean_dec_ref(v_scan_267_);
v_a_287_ = lean_ctor_get(v___x_279_, 0);
v_isSharedCheck_294_ = !lean_is_exclusive(v___x_279_);
if (v_isSharedCheck_294_ == 0)
{
v___x_289_ = v___x_279_;
v_isShared_290_ = v_isSharedCheck_294_;
goto v_resetjp_288_;
}
else
{
lean_inc(v_a_287_);
lean_dec(v___x_279_);
v___x_289_ = lean_box(0);
v_isShared_290_ = v_isSharedCheck_294_;
goto v_resetjp_288_;
}
v_resetjp_288_:
{
lean_object* v___x_292_; 
if (v_isShared_290_ == 0)
{
v___x_292_ = v___x_289_;
goto v_reusejp_291_;
}
else
{
lean_object* v_reuseFailAlloc_293_; 
v_reuseFailAlloc_293_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_293_, 0, v_a_287_);
v___x_292_ = v_reuseFailAlloc_293_;
goto v_reusejp_291_;
}
v_reusejp_291_:
{
return v___x_292_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0___boxed(lean_object* v_scan_296_, lean_object* v_late_297_, lean_object* v_x_298_, lean_object* v_x_299_, lean_object* v___y_300_){
_start:
{
lean_object* v_res_301_; 
v_res_301_ = lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0(v_scan_296_, v_late_297_, v_x_298_, v_x_299_);
lean_dec_ref(v_late_297_);
return v_res_301_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0(void){
_start:
{
lean_object* v___x_302_; lean_object* v___x_303_; lean_object* v___x_304_; 
v___x_302_ = lean_box(0);
v___x_303_ = lean_unsigned_to_nat(16u);
v___x_304_ = lean_mk_array(v___x_303_, v___x_302_);
return v___x_304_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1(void){
_start:
{
lean_object* v___x_305_; lean_object* v___x_306_; lean_object* v___x_307_; 
v___x_305_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__0);
v___x_306_ = lean_unsigned_to_nat(0u);
v___x_307_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_307_, 0, v___x_306_);
lean_ctor_set(v___x_307_, 1, v___x_305_);
return v___x_307_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(lean_object* v_backend_312_, lean_object* v_root_313_, lean_object* v_scan_314_){
_start:
{
lean_object* v_blocks_316_; lean_object* v___x_317_; lean_object* v___x_318_; uint8_t v___x_319_; 
v_blocks_316_ = lean_ctor_get(v_scan_314_, 3);
v___x_317_ = lean_array_get_size(v_blocks_316_);
v___x_318_ = lean_unsigned_to_nat(0u);
v___x_319_ = lean_nat_dec_eq(v___x_317_, v___x_318_);
if (v___x_319_ == 0)
{
lean_object* v_late_320_; lean_object* v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; 
v_late_320_ = lp_leanfran_x2dcpp_Leanfran_Embed_Scan_late(v_scan_314_);
lean_inc_ref(v_blocks_316_);
v___x_321_ = lean_array_to_list(v_blocks_316_);
v___x_322_ = lean_box(0);
lean_inc_ref(v_scan_314_);
v___x_323_ = lp_leanfran_x2dcpp_List_mapM_loop___at___00Leanfran_Embed_Theorems_blocks_spec__0(v_scan_314_, v_late_320_, v___x_321_, v___x_322_);
if (lean_obj_tag(v___x_323_) == 0)
{
lean_object* v_a_324_; lean_object* v___x_325_; lean_object* v___x_326_; lean_object* v___y_328_; lean_object* v___y_329_; lean_object* v___y_330_; lean_object* v___y_331_; lean_object* v___y_353_; lean_object* v___y_354_; lean_object* v___y_355_; lean_object* v___y_356_; lean_object* v___y_357_; lean_object* v___y_358_; lean_object* v___y_359_; lean_object* v___y_362_; lean_object* v___y_363_; lean_object* v___y_364_; lean_object* v___y_365_; lean_object* v___y_366_; lean_object* v___y_367_; lean_object* v___y_368_; lean_object* v___y_371_; lean_object* v___y_372_; lean_object* v___y_373_; lean_object* v___y_374_; lean_object* v_proofs_381_; lean_object* v___x_402_; uint8_t v___x_403_; 
v_a_324_ = lean_ctor_get(v___x_323_, 0);
lean_inc(v_a_324_);
lean_dec_ref_known(v___x_323_, 1);
v___x_325_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__1);
v___x_326_ = l_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertMany___at___00__private_Lean_DocString_Links_0__Lean_domainMap_spec__0_spec__1___redArg(v_a_324_, v___x_325_);
lean_dec(v_a_324_);
v___x_402_ = lean_array_get_size(v_late_320_);
v___x_403_ = lean_nat_dec_eq(v___x_402_, v___x_318_);
if (v___x_403_ == 0)
{
lean_object* v___x_404_; 
v___x_404_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(v_root_313_);
if (lean_obj_tag(v___x_404_) == 0)
{
lean_object* v_a_405_; lean_object* v___x_407_; uint8_t v_isShared_408_; uint8_t v_isSharedCheck_424_; 
v_a_405_ = lean_ctor_get(v___x_404_, 0);
v_isSharedCheck_424_ = !lean_is_exclusive(v___x_404_);
if (v_isSharedCheck_424_ == 0)
{
v___x_407_ = v___x_404_;
v_isShared_408_ = v_isSharedCheck_424_;
goto v_resetjp_406_;
}
else
{
lean_inc(v_a_405_);
lean_dec(v___x_404_);
v___x_407_ = lean_box(0);
v_isShared_408_ = v_isSharedCheck_424_;
goto v_resetjp_406_;
}
v_resetjp_406_:
{
if (lean_obj_tag(v_a_405_) == 0)
{
lean_object* v_a_409_; lean_object* v___x_411_; uint8_t v_isShared_412_; uint8_t v_isSharedCheck_419_; 
lean_dec_ref(v___x_326_);
lean_dec_ref(v_late_320_);
lean_dec_ref(v_scan_314_);
lean_dec_ref(v_backend_312_);
v_a_409_ = lean_ctor_get(v_a_405_, 0);
v_isSharedCheck_419_ = !lean_is_exclusive(v_a_405_);
if (v_isSharedCheck_419_ == 0)
{
v___x_411_ = v_a_405_;
v_isShared_412_ = v_isSharedCheck_419_;
goto v_resetjp_410_;
}
else
{
lean_inc(v_a_409_);
lean_dec(v_a_405_);
v___x_411_ = lean_box(0);
v_isShared_412_ = v_isSharedCheck_419_;
goto v_resetjp_410_;
}
v_resetjp_410_:
{
lean_object* v___x_414_; 
if (v_isShared_412_ == 0)
{
v___x_414_ = v___x_411_;
goto v_reusejp_413_;
}
else
{
lean_object* v_reuseFailAlloc_418_; 
v_reuseFailAlloc_418_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_418_, 0, v_a_409_);
v___x_414_ = v_reuseFailAlloc_418_;
goto v_reusejp_413_;
}
v_reusejp_413_:
{
lean_object* v___x_416_; 
if (v_isShared_408_ == 0)
{
lean_ctor_set(v___x_407_, 0, v___x_414_);
v___x_416_ = v___x_407_;
goto v_reusejp_415_;
}
else
{
lean_object* v_reuseFailAlloc_417_; 
v_reuseFailAlloc_417_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_417_, 0, v___x_414_);
v___x_416_ = v_reuseFailAlloc_417_;
goto v_reusejp_415_;
}
v_reusejp_415_:
{
return v___x_416_;
}
}
}
}
else
{
lean_object* v_a_420_; size_t v_sz_421_; size_t v___x_422_; lean_object* v___x_423_; 
lean_del_object(v___x_407_);
v_a_420_ = lean_ctor_get(v_a_405_, 0);
lean_inc(v_a_420_);
lean_dec_ref_known(v_a_405_, 1);
v_sz_421_ = lean_array_size(v_a_420_);
v___x_422_ = ((size_t)0ULL);
v___x_423_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Verify_inputs_spec__0(v_sz_421_, v___x_422_, v_a_420_);
v_proofs_381_ = v___x_423_;
goto v___jp_380_;
}
}
}
else
{
lean_object* v_a_425_; lean_object* v___x_427_; uint8_t v_isShared_428_; uint8_t v_isSharedCheck_432_; 
lean_dec_ref(v___x_326_);
lean_dec_ref(v_late_320_);
lean_dec_ref(v_scan_314_);
lean_dec_ref(v_backend_312_);
v_a_425_ = lean_ctor_get(v___x_404_, 0);
v_isSharedCheck_432_ = !lean_is_exclusive(v___x_404_);
if (v_isSharedCheck_432_ == 0)
{
v___x_427_ = v___x_404_;
v_isShared_428_ = v_isSharedCheck_432_;
goto v_resetjp_426_;
}
else
{
lean_inc(v_a_425_);
lean_dec(v___x_404_);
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
else
{
lean_object* v___x_433_; 
lean_dec_ref(v_root_313_);
v___x_433_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3___closed__0));
v_proofs_381_ = v___x_433_;
goto v___jp_380_;
}
v___jp_327_:
{
size_t v_sz_332_; size_t v___x_333_; lean_object* v___x_334_; 
v_sz_332_ = lean_array_size(v___y_331_);
v___x_333_ = ((size_t)0ULL);
v___x_334_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_blocks_spec__3(v_scan_314_, v___x_326_, v_backend_312_, v___y_329_, v_late_320_, v___y_330_, v___y_331_, v_sz_332_, v___x_333_, v___y_328_);
lean_dec_ref(v___y_331_);
lean_dec_ref(v_late_320_);
lean_dec_ref(v___x_326_);
if (lean_obj_tag(v___x_334_) == 0)
{
lean_object* v_a_335_; lean_object* v___x_337_; uint8_t v_isShared_338_; uint8_t v_isSharedCheck_343_; 
v_a_335_ = lean_ctor_get(v___x_334_, 0);
v_isSharedCheck_343_ = !lean_is_exclusive(v___x_334_);
if (v_isSharedCheck_343_ == 0)
{
v___x_337_ = v___x_334_;
v_isShared_338_ = v_isSharedCheck_343_;
goto v_resetjp_336_;
}
else
{
lean_inc(v_a_335_);
lean_dec(v___x_334_);
v___x_337_ = lean_box(0);
v_isShared_338_ = v_isSharedCheck_343_;
goto v_resetjp_336_;
}
v_resetjp_336_:
{
lean_object* v___x_339_; lean_object* v___x_341_; 
v___x_339_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_339_, 0, v_a_335_);
if (v_isShared_338_ == 0)
{
lean_ctor_set(v___x_337_, 0, v___x_339_);
v___x_341_ = v___x_337_;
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
else
{
lean_object* v_a_344_; lean_object* v___x_346_; uint8_t v_isShared_347_; uint8_t v_isSharedCheck_351_; 
v_a_344_ = lean_ctor_get(v___x_334_, 0);
v_isSharedCheck_351_ = !lean_is_exclusive(v___x_334_);
if (v_isSharedCheck_351_ == 0)
{
v___x_346_ = v___x_334_;
v_isShared_347_ = v_isSharedCheck_351_;
goto v_resetjp_345_;
}
else
{
lean_inc(v_a_344_);
lean_dec(v___x_334_);
v___x_346_ = lean_box(0);
v_isShared_347_ = v_isSharedCheck_351_;
goto v_resetjp_345_;
}
v_resetjp_345_:
{
lean_object* v___x_349_; 
if (v_isShared_347_ == 0)
{
v___x_349_ = v___x_346_;
goto v_reusejp_348_;
}
else
{
lean_object* v_reuseFailAlloc_350_; 
v_reuseFailAlloc_350_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_350_, 0, v_a_344_);
v___x_349_ = v_reuseFailAlloc_350_;
goto v_reusejp_348_;
}
v_reusejp_348_:
{
return v___x_349_;
}
}
}
}
v___jp_352_:
{
lean_object* v___x_360_; 
v___x_360_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Scan_closure_spec__3___redArg(v___y_355_, v___y_356_, v___y_357_, v___y_359_);
lean_dec(v___y_359_);
lean_dec(v___y_355_);
v___y_328_ = v___y_353_;
v___y_329_ = v___y_354_;
v___y_330_ = v___y_358_;
v___y_331_ = v___x_360_;
goto v___jp_327_;
}
v___jp_361_:
{
uint8_t v___x_369_; 
v___x_369_ = lean_nat_dec_le(v___y_368_, v___y_365_);
if (v___x_369_ == 0)
{
lean_dec(v___y_365_);
lean_inc(v___y_368_);
v___y_353_ = v___y_362_;
v___y_354_ = v___y_363_;
v___y_355_ = v___y_364_;
v___y_356_ = v___y_366_;
v___y_357_ = v___y_368_;
v___y_358_ = v___y_367_;
v___y_359_ = v___y_368_;
goto v___jp_352_;
}
else
{
v___y_353_ = v___y_362_;
v___y_354_ = v___y_363_;
v___y_355_ = v___y_364_;
v___y_356_ = v___y_366_;
v___y_357_ = v___y_368_;
v___y_358_ = v___y_367_;
v___y_359_ = v___y_365_;
goto v___jp_352_;
}
}
v___jp_370_:
{
lean_object* v___x_375_; uint8_t v___x_376_; 
v___x_375_ = lean_array_get_size(v___y_374_);
v___x_376_ = lean_nat_dec_eq(v___x_375_, v___x_318_);
if (v___x_376_ == 0)
{
lean_object* v___x_377_; lean_object* v___x_378_; uint8_t v___x_379_; 
v___x_377_ = lean_unsigned_to_nat(1u);
v___x_378_ = lean_nat_sub(v___x_375_, v___x_377_);
v___x_379_ = lean_nat_dec_le(v___x_318_, v___x_378_);
if (v___x_379_ == 0)
{
lean_inc(v___x_378_);
v___y_362_ = v___y_371_;
v___y_363_ = v___y_372_;
v___y_364_ = v___x_375_;
v___y_365_ = v___x_378_;
v___y_366_ = v___y_374_;
v___y_367_ = v___y_373_;
v___y_368_ = v___x_378_;
goto v___jp_361_;
}
else
{
v___y_362_ = v___y_371_;
v___y_363_ = v___y_372_;
v___y_364_ = v___x_375_;
v___y_365_ = v___x_378_;
v___y_366_ = v___y_374_;
v___y_367_ = v___y_373_;
v___y_368_ = v___x_318_;
goto v___jp_361_;
}
}
else
{
v___y_328_ = v___y_371_;
v___y_329_ = v___y_372_;
v___y_330_ = v___y_373_;
v___y_331_ = v___y_374_;
goto v___jp_327_;
}
}
v___jp_380_:
{
lean_object* v_supportFiles_382_; lean_object* v___x_383_; 
v_supportFiles_382_ = lean_ctor_get(v_backend_312_, 9);
lean_inc_ref(v_supportFiles_382_);
v___x_383_ = lp_leanfran_x2dcpp_Leanfran_Embed_filesHash(v_supportFiles_382_);
if (lean_obj_tag(v___x_383_) == 0)
{
lean_object* v_a_384_; lean_object* v___x_385_; uint8_t v___x_386_; 
v_a_384_ = lean_ctor_get(v___x_383_, 0);
lean_inc(v_a_384_);
lean_dec_ref_known(v___x_383_, 1);
v___x_385_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2));
v___x_386_ = lean_nat_dec_lt(v___x_318_, v___x_317_);
if (v___x_386_ == 0)
{
v___y_371_ = v___x_385_;
v___y_372_ = v_a_384_;
v___y_373_ = v_proofs_381_;
v___y_374_ = v___x_385_;
goto v___jp_370_;
}
else
{
uint8_t v___x_387_; 
v___x_387_ = lean_nat_dec_le(v___x_317_, v___x_317_);
if (v___x_387_ == 0)
{
if (v___x_386_ == 0)
{
v___y_371_ = v___x_385_;
v___y_372_ = v_a_384_;
v___y_373_ = v_proofs_381_;
v___y_374_ = v___x_385_;
goto v___jp_370_;
}
else
{
size_t v___x_388_; size_t v___x_389_; lean_object* v___x_390_; 
v___x_388_ = ((size_t)0ULL);
v___x_389_ = lean_usize_of_nat(v___x_317_);
v___x_390_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(v_blocks_316_, v___x_388_, v___x_389_, v___x_385_);
v___y_371_ = v___x_385_;
v___y_372_ = v_a_384_;
v___y_373_ = v_proofs_381_;
v___y_374_ = v___x_390_;
goto v___jp_370_;
}
}
else
{
size_t v___x_391_; size_t v___x_392_; lean_object* v___x_393_; 
v___x_391_ = ((size_t)0ULL);
v___x_392_ = lean_usize_of_nat(v___x_317_);
v___x_393_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(v_blocks_316_, v___x_391_, v___x_392_, v___x_385_);
v___y_371_ = v___x_385_;
v___y_372_ = v_a_384_;
v___y_373_ = v_proofs_381_;
v___y_374_ = v___x_393_;
goto v___jp_370_;
}
}
}
else
{
lean_object* v_a_394_; lean_object* v___x_396_; uint8_t v_isShared_397_; uint8_t v_isSharedCheck_401_; 
lean_dec_ref(v_proofs_381_);
lean_dec_ref(v___x_326_);
lean_dec_ref(v_late_320_);
lean_dec_ref(v_scan_314_);
lean_dec_ref(v_backend_312_);
v_a_394_ = lean_ctor_get(v___x_383_, 0);
v_isSharedCheck_401_ = !lean_is_exclusive(v___x_383_);
if (v_isSharedCheck_401_ == 0)
{
v___x_396_ = v___x_383_;
v_isShared_397_ = v_isSharedCheck_401_;
goto v_resetjp_395_;
}
else
{
lean_inc(v_a_394_);
lean_dec(v___x_383_);
v___x_396_ = lean_box(0);
v_isShared_397_ = v_isSharedCheck_401_;
goto v_resetjp_395_;
}
v_resetjp_395_:
{
lean_object* v___x_399_; 
if (v_isShared_397_ == 0)
{
v___x_399_ = v___x_396_;
goto v_reusejp_398_;
}
else
{
lean_object* v_reuseFailAlloc_400_; 
v_reuseFailAlloc_400_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_400_, 0, v_a_394_);
v___x_399_ = v_reuseFailAlloc_400_;
goto v_reusejp_398_;
}
v_reusejp_398_:
{
return v___x_399_;
}
}
}
}
}
else
{
lean_object* v_a_434_; lean_object* v___x_436_; uint8_t v_isShared_437_; uint8_t v_isSharedCheck_441_; 
lean_dec_ref(v_late_320_);
lean_dec_ref(v_scan_314_);
lean_dec_ref(v_root_313_);
lean_dec_ref(v_backend_312_);
v_a_434_ = lean_ctor_get(v___x_323_, 0);
v_isSharedCheck_441_ = !lean_is_exclusive(v___x_323_);
if (v_isSharedCheck_441_ == 0)
{
v___x_436_ = v___x_323_;
v_isShared_437_ = v_isSharedCheck_441_;
goto v_resetjp_435_;
}
else
{
lean_inc(v_a_434_);
lean_dec(v___x_323_);
v___x_436_ = lean_box(0);
v_isShared_437_ = v_isSharedCheck_441_;
goto v_resetjp_435_;
}
v_resetjp_435_:
{
lean_object* v___x_439_; 
if (v_isShared_437_ == 0)
{
v___x_439_ = v___x_436_;
goto v_reusejp_438_;
}
else
{
lean_object* v_reuseFailAlloc_440_; 
v_reuseFailAlloc_440_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_440_, 0, v_a_434_);
v___x_439_ = v_reuseFailAlloc_440_;
goto v_reusejp_438_;
}
v_reusejp_438_:
{
return v___x_439_;
}
}
}
}
else
{
lean_object* v___x_442_; lean_object* v___x_443_; 
lean_dec_ref(v_scan_314_);
lean_dec_ref(v_root_313_);
lean_dec_ref(v_backend_312_);
v___x_442_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__3));
v___x_443_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_443_, 0, v___x_442_);
return v___x_443_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___boxed(lean_object* v_backend_444_, lean_object* v_root_445_, lean_object* v_scan_446_, lean_object* v_a_447_){
_start:
{
lean_object* v_res_448_; 
v_res_448_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks(v_backend_444_, v_root_445_, v_scan_446_);
return v_res_448_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1(lean_object* v_a_449_, lean_object* v_as_450_, size_t v_i_451_, size_t v_stop_452_, lean_object* v_b_453_){
_start:
{
lean_object* v___y_455_; uint8_t v___x_459_; 
v___x_459_ = lean_usize_dec_eq(v_i_451_, v_stop_452_);
if (v___x_459_ == 0)
{
lean_object* v___x_460_; lean_object* v_block_461_; lean_object* v_name_462_; uint8_t v___x_463_; 
v___x_460_ = lean_array_uget_borrowed(v_as_450_, v_i_451_);
v_block_461_ = lean_ctor_get(v___x_460_, 0);
v_name_462_ = lean_ctor_get(v_a_449_, 0);
v___x_463_ = lean_string_dec_eq(v_block_461_, v_name_462_);
if (v___x_463_ == 0)
{
v___y_455_ = v_b_453_;
goto v___jp_454_;
}
else
{
lean_object* v___x_464_; 
lean_inc(v___x_460_);
v___x_464_ = lean_array_push(v_b_453_, v___x_460_);
v___y_455_ = v___x_464_;
goto v___jp_454_;
}
}
else
{
return v_b_453_;
}
v___jp_454_:
{
size_t v___x_456_; size_t v___x_457_; 
v___x_456_ = ((size_t)1ULL);
v___x_457_ = lean_usize_add(v_i_451_, v___x_456_);
v_i_451_ = v___x_457_;
v_b_453_ = v___y_455_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1___boxed(lean_object* v_a_465_, lean_object* v_as_466_, lean_object* v_i_467_, lean_object* v_stop_468_, lean_object* v_b_469_){
_start:
{
size_t v_i_boxed_470_; size_t v_stop_boxed_471_; lean_object* v_res_472_; 
v_i_boxed_470_ = lean_unbox_usize(v_i_467_);
lean_dec(v_i_467_);
v_stop_boxed_471_ = lean_unbox_usize(v_stop_468_);
lean_dec(v_stop_468_);
v_res_472_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1(v_a_465_, v_as_466_, v_i_boxed_470_, v_stop_boxed_471_, v_b_469_);
lean_dec_ref(v_as_466_);
lean_dec_ref(v_a_465_);
return v_res_472_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2(lean_object* v_a_473_, lean_object* v_as_474_, size_t v_i_475_, size_t v_stop_476_){
_start:
{
uint8_t v___x_481_; 
v___x_481_ = lean_usize_dec_eq(v_i_475_, v_stop_476_);
if (v___x_481_ == 0)
{
lean_object* v___x_482_; lean_object* v_name_483_; lean_object* v_hash_484_; lean_object* v_name_485_; lean_object* v_hash_486_; uint8_t v___x_487_; 
v___x_482_ = lean_array_uget_borrowed(v_as_474_, v_i_475_);
v_name_483_ = lean_ctor_get(v___x_482_, 0);
v_hash_484_ = lean_ctor_get(v___x_482_, 2);
v_name_485_ = lean_ctor_get(v_a_473_, 0);
v_hash_486_ = lean_ctor_get(v_a_473_, 2);
v___x_487_ = lean_string_dec_eq(v_name_483_, v_name_485_);
if (v___x_487_ == 0)
{
goto v___jp_477_;
}
else
{
uint8_t v___x_488_; 
v___x_488_ = lean_string_dec_eq(v_hash_484_, v_hash_486_);
if (v___x_488_ == 0)
{
goto v___jp_477_;
}
else
{
return v___x_488_;
}
}
}
else
{
uint8_t v___x_489_; 
v___x_489_ = 0;
return v___x_489_;
}
v___jp_477_:
{
size_t v___x_478_; size_t v___x_479_; 
v___x_478_ = ((size_t)1ULL);
v___x_479_ = lean_usize_add(v_i_475_, v___x_478_);
v_i_475_ = v___x_479_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2___boxed(lean_object* v_a_490_, lean_object* v_as_491_, lean_object* v_i_492_, lean_object* v_stop_493_){
_start:
{
size_t v_i_boxed_494_; size_t v_stop_boxed_495_; uint8_t v_res_496_; lean_object* v_r_497_; 
v_i_boxed_494_ = lean_unbox_usize(v_i_492_);
lean_dec(v_i_492_);
v_stop_boxed_495_ = lean_unbox_usize(v_stop_493_);
lean_dec(v_stop_493_);
v_res_496_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2(v_a_490_, v_as_491_, v_i_boxed_494_, v_stop_boxed_495_);
lean_dec_ref(v_as_491_);
lean_dec_ref(v_a_490_);
v_r_497_ = lean_box(v_res_496_);
return v_r_497_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(size_t v_sz_498_, size_t v_i_499_, lean_object* v_bs_500_){
_start:
{
uint8_t v___x_501_; 
v___x_501_ = lean_usize_dec_lt(v_i_499_, v_sz_498_);
if (v___x_501_ == 0)
{
return v_bs_500_;
}
else
{
lean_object* v_v_502_; lean_object* v___x_503_; lean_object* v_bs_x27_504_; lean_object* v___x_505_; size_t v___x_506_; size_t v___x_507_; lean_object* v___x_508_; 
v_v_502_ = lean_array_uget(v_bs_500_, v_i_499_);
v___x_503_ = lean_unsigned_to_nat(0u);
v_bs_x27_504_ = lean_array_uset(v_bs_500_, v_i_499_, v___x_503_);
v___x_505_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_ofTheorem(v_v_502_);
lean_dec(v_v_502_);
v___x_506_ = ((size_t)1ULL);
v___x_507_ = lean_usize_add(v_i_499_, v___x_506_);
v___x_508_ = lean_array_uset(v_bs_x27_504_, v_i_499_, v___x_505_);
v_i_499_ = v___x_507_;
v_bs_500_ = v___x_508_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0___boxed(lean_object* v_sz_510_, lean_object* v_i_511_, lean_object* v_bs_512_){
_start:
{
size_t v_sz_boxed_513_; size_t v_i_boxed_514_; lean_object* v_res_515_; 
v_sz_boxed_513_ = lean_unbox_usize(v_sz_510_);
lean_dec(v_sz_510_);
v_i_boxed_514_ = lean_unbox_usize(v_i_511_);
lean_dec(v_i_511_);
v_res_515_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(v_sz_boxed_513_, v_i_boxed_514_, v_bs_512_);
return v_res_515_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3(lean_object* v_stale_518_, lean_object* v___y_519_, lean_object* v_section_x3f_520_, lean_object* v_as_521_, size_t v_sz_522_, size_t v_i_523_, lean_object* v_b_524_){
_start:
{
lean_object* v_a_526_; lean_object* v___y_531_; uint8_t v___x_536_; 
v___x_536_ = lean_usize_dec_lt(v_i_523_, v_sz_522_);
if (v___x_536_ == 0)
{
return v_b_524_;
}
else
{
lean_object* v_a_537_; lean_object* v___x_545_; lean_object* v___y_547_; lean_object* v___x_558_; uint8_t v___x_559_; 
v_a_537_ = lean_array_uget_borrowed(v_as_521_, v_i_523_);
v___x_545_ = lean_unsigned_to_nat(0u);
v___x_558_ = lean_array_get_size(v___y_519_);
v___x_559_ = lean_nat_dec_lt(v___x_545_, v___x_558_);
if (v___x_559_ == 0)
{
goto v___jp_538_;
}
else
{
if (v___x_559_ == 0)
{
goto v___jp_538_;
}
else
{
size_t v___x_560_; size_t v___x_561_; uint8_t v___x_562_; 
v___x_560_ = ((size_t)0ULL);
v___x_561_ = lean_usize_of_nat(v___x_558_);
v___x_562_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Theorems_status_spec__2(v_a_537_, v___y_519_, v___x_560_, v___x_561_);
if (v___x_562_ == 0)
{
goto v___jp_538_;
}
else
{
if (lean_obj_tag(v_section_x3f_520_) == 0)
{
lean_object* v___x_563_; 
v___x_563_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0));
v___y_547_ = v___x_563_;
goto v___jp_546_;
}
else
{
lean_object* v_val_564_; lean_object* v_theorems_565_; 
v_val_564_ = lean_ctor_get(v_section_x3f_520_, 0);
v_theorems_565_ = lean_ctor_get(v_val_564_, 2);
v___y_547_ = v_theorems_565_;
goto v___jp_546_;
}
}
}
}
v___jp_538_:
{
lean_object* v_name_539_; uint8_t v___x_540_; 
v_name_539_ = lean_ctor_get(v_a_537_, 0);
v___x_540_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_Fields_known_spec__0(v_stale_518_, v_name_539_);
if (v___x_540_ == 0)
{
lean_object* v___x_541_; uint8_t v___x_542_; lean_object* v___x_543_; lean_object* v___x_544_; 
v___x_541_ = lean_box(0);
v___x_542_ = 7;
lean_inc_ref(v_name_539_);
v___x_543_ = lean_alloc_ctor(0, 2, 1);
lean_ctor_set(v___x_543_, 0, v_name_539_);
lean_ctor_set(v___x_543_, 1, v___x_541_);
lean_ctor_set_uint8(v___x_543_, sizeof(void*)*2, v___x_542_);
v___x_544_ = lean_array_push(v_b_524_, v___x_543_);
v_a_526_ = v___x_544_;
goto v___jp_525_;
}
else
{
v_a_526_ = v_b_524_;
goto v___jp_525_;
}
}
v___jp_546_:
{
lean_object* v___x_548_; lean_object* v___x_549_; uint8_t v___x_550_; 
v___x_548_ = lean_array_get_size(v___y_547_);
v___x_549_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___closed__0));
v___x_550_ = lean_nat_dec_lt(v___x_545_, v___x_548_);
if (v___x_550_ == 0)
{
v___y_531_ = v___x_549_;
goto v___jp_530_;
}
else
{
uint8_t v___x_551_; 
v___x_551_ = lean_nat_dec_le(v___x_548_, v___x_548_);
if (v___x_551_ == 0)
{
if (v___x_550_ == 0)
{
v___y_531_ = v___x_549_;
goto v___jp_530_;
}
else
{
size_t v___x_552_; size_t v___x_553_; lean_object* v___x_554_; 
v___x_552_ = ((size_t)0ULL);
v___x_553_ = lean_usize_of_nat(v___x_548_);
v___x_554_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1(v_a_537_, v___y_547_, v___x_552_, v___x_553_, v___x_549_);
v___y_531_ = v___x_554_;
goto v___jp_530_;
}
}
else
{
size_t v___x_555_; size_t v___x_556_; lean_object* v___x_557_; 
v___x_555_ = ((size_t)0ULL);
v___x_556_ = lean_usize_of_nat(v___x_548_);
v___x_557_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_status_spec__1(v_a_537_, v___y_547_, v___x_555_, v___x_556_, v___x_549_);
v___y_531_ = v___x_557_;
goto v___jp_530_;
}
}
}
}
v___jp_525_:
{
size_t v___x_527_; size_t v___x_528_; 
v___x_527_ = ((size_t)1ULL);
v___x_528_ = lean_usize_add(v_i_523_, v___x_527_);
v_i_523_ = v___x_528_;
v_b_524_ = v_a_526_;
goto _start;
}
v___jp_530_:
{
size_t v_sz_532_; size_t v___x_533_; lean_object* v___x_534_; lean_object* v___x_535_; 
v_sz_532_ = lean_array_size(v___y_531_);
v___x_533_ = ((size_t)0ULL);
v___x_534_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_status_spec__0(v_sz_532_, v___x_533_, v___y_531_);
v___x_535_ = l_Array_append___redArg(v_b_524_, v___x_534_);
lean_dec_ref(v___x_534_);
v_a_526_ = v___x_535_;
goto v___jp_525_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3___boxed(lean_object* v_stale_566_, lean_object* v___y_567_, lean_object* v_section_x3f_568_, lean_object* v_as_569_, lean_object* v_sz_570_, lean_object* v_i_571_, lean_object* v_b_572_){
_start:
{
size_t v_sz_boxed_573_; size_t v_i_boxed_574_; lean_object* v_res_575_; 
v_sz_boxed_573_ = lean_unbox_usize(v_sz_570_);
lean_dec(v_sz_570_);
v_i_boxed_574_ = lean_unbox_usize(v_i_571_);
lean_dec(v_i_571_);
v_res_575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3(v_stale_566_, v___y_567_, v_section_x3f_568_, v_as_569_, v_sz_boxed_573_, v_i_boxed_574_, v_b_572_);
lean_dec_ref(v_as_569_);
lean_dec(v_section_x3f_568_);
lean_dec_ref(v___y_567_);
lean_dec_ref(v_stale_566_);
return v_res_575_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status(lean_object* v_section_x3f_578_, lean_object* v_current_579_, lean_object* v_stale_580_, uint8_t v_require_581_){
_start:
{
lean_object* v___y_583_; 
if (lean_obj_tag(v_section_x3f_578_) == 0)
{
if (v_require_581_ == 0)
{
lean_object* v___x_594_; 
v___x_594_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___closed__0));
return v___x_594_;
}
else
{
goto v___jp_590_;
}
}
else
{
goto v___jp_590_;
}
v___jp_582_:
{
lean_object* v_rows_584_; size_t v_sz_585_; size_t v___x_586_; lean_object* v___x_587_; 
v_rows_584_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___closed__0));
v_sz_585_ = lean_array_size(v_current_579_);
v___x_586_ = ((size_t)0ULL);
v___x_587_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_status_spec__3(v_stale_580_, v___y_583_, v_section_x3f_578_, v_current_579_, v_sz_585_, v___x_586_, v_rows_584_);
return v___x_587_;
}
v___jp_588_:
{
lean_object* v___x_589_; 
v___x_589_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_blocks___closed__2));
v___y_583_ = v___x_589_;
goto v___jp_582_;
}
v___jp_590_:
{
if (lean_obj_tag(v_section_x3f_578_) == 0)
{
goto v___jp_588_;
}
else
{
lean_object* v_val_591_; lean_object* v_blocks_x3f_592_; 
v_val_591_ = lean_ctor_get(v_section_x3f_578_, 0);
v_blocks_x3f_592_ = lean_ctor_get(v_val_591_, 1);
if (lean_obj_tag(v_blocks_x3f_592_) == 0)
{
goto v___jp_588_;
}
else
{
lean_object* v_val_593_; 
v_val_593_ = lean_ctor_get(v_blocks_x3f_592_, 0);
v___y_583_ = v_val_593_;
goto v___jp_582_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status___boxed(lean_object* v_section_x3f_595_, lean_object* v_current_596_, lean_object* v_stale_597_, lean_object* v_require_598_){
_start:
{
uint8_t v_require_boxed_599_; lean_object* v_res_600_; 
v_require_boxed_599_ = lean_unbox(v_require_598_);
v_res_600_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_status(v_section_x3f_595_, v_current_596_, v_stale_597_, v_require_boxed_599_);
lean_dec_ref(v_stale_597_);
lean_dec_ref(v_current_596_);
lean_dec(v_section_x3f_595_);
return v_res_600_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0(lean_object* v___x_608_, lean_object* v___f_609_, lean_object* v___x_610_, lean_object* v___x_611_, lean_object* v_j_612_){
_start:
{
lean_object* v___x_613_; lean_object* v___x_614_; 
v___x_613_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__0));
lean_inc_ref(v___x_608_);
lean_inc(v_j_612_);
v___x_614_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_608_, v___x_613_);
if (lean_obj_tag(v___x_614_) == 0)
{
lean_object* v_a_615_; lean_object* v___x_617_; uint8_t v_isShared_618_; uint8_t v_isSharedCheck_622_; 
lean_dec(v_j_612_);
lean_dec_ref(v___x_611_);
lean_dec_ref(v___x_610_);
lean_dec_ref(v___f_609_);
lean_dec_ref(v___x_608_);
v_a_615_ = lean_ctor_get(v___x_614_, 0);
v_isSharedCheck_622_ = !lean_is_exclusive(v___x_614_);
if (v_isSharedCheck_622_ == 0)
{
v___x_617_ = v___x_614_;
v_isShared_618_ = v_isSharedCheck_622_;
goto v_resetjp_616_;
}
else
{
lean_inc(v_a_615_);
lean_dec(v___x_614_);
v___x_617_ = lean_box(0);
v_isShared_618_ = v_isSharedCheck_622_;
goto v_resetjp_616_;
}
v_resetjp_616_:
{
lean_object* v___x_620_; 
if (v_isShared_618_ == 0)
{
v___x_620_ = v___x_617_;
goto v_reusejp_619_;
}
else
{
lean_object* v_reuseFailAlloc_621_; 
v_reuseFailAlloc_621_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_621_, 0, v_a_615_);
v___x_620_ = v_reuseFailAlloc_621_;
goto v_reusejp_619_;
}
v_reusejp_619_:
{
return v___x_620_;
}
}
}
else
{
lean_object* v_a_623_; lean_object* v___x_624_; lean_object* v___x_625_; 
v_a_623_ = lean_ctor_get(v___x_614_, 0);
lean_inc(v_a_623_);
lean_dec_ref_known(v___x_614_, 1);
v___x_624_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2));
lean_inc_ref(v___x_608_);
lean_inc(v_j_612_);
v___x_625_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_608_, v___x_624_);
if (lean_obj_tag(v___x_625_) == 0)
{
lean_object* v_a_626_; lean_object* v___x_628_; uint8_t v_isShared_629_; uint8_t v_isSharedCheck_633_; 
lean_dec(v_a_623_);
lean_dec(v_j_612_);
lean_dec_ref(v___x_611_);
lean_dec_ref(v___x_610_);
lean_dec_ref(v___f_609_);
lean_dec_ref(v___x_608_);
v_a_626_ = lean_ctor_get(v___x_625_, 0);
v_isSharedCheck_633_ = !lean_is_exclusive(v___x_625_);
if (v_isSharedCheck_633_ == 0)
{
v___x_628_ = v___x_625_;
v_isShared_629_ = v_isSharedCheck_633_;
goto v_resetjp_627_;
}
else
{
lean_inc(v_a_626_);
lean_dec(v___x_625_);
v___x_628_ = lean_box(0);
v_isShared_629_ = v_isSharedCheck_633_;
goto v_resetjp_627_;
}
v_resetjp_627_:
{
lean_object* v___x_631_; 
if (v_isShared_629_ == 0)
{
v___x_631_ = v___x_628_;
goto v_reusejp_630_;
}
else
{
lean_object* v_reuseFailAlloc_632_; 
v_reuseFailAlloc_632_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_632_, 0, v_a_626_);
v___x_631_ = v_reuseFailAlloc_632_;
goto v_reusejp_630_;
}
v_reusejp_630_:
{
return v___x_631_;
}
}
}
else
{
lean_object* v_a_634_; lean_object* v___x_635_; lean_object* v___x_636_; 
v_a_634_ = lean_ctor_get(v___x_625_, 0);
lean_inc(v_a_634_);
lean_dec_ref_known(v___x_625_, 1);
v___x_635_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1));
lean_inc(v_j_612_);
v___x_636_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___f_609_, v___x_635_);
if (lean_obj_tag(v___x_636_) == 0)
{
lean_object* v_a_637_; lean_object* v___x_639_; uint8_t v_isShared_640_; uint8_t v_isSharedCheck_644_; 
lean_dec(v_a_634_);
lean_dec(v_a_623_);
lean_dec(v_j_612_);
lean_dec_ref(v___x_611_);
lean_dec_ref(v___x_610_);
lean_dec_ref(v___x_608_);
v_a_637_ = lean_ctor_get(v___x_636_, 0);
v_isSharedCheck_644_ = !lean_is_exclusive(v___x_636_);
if (v_isSharedCheck_644_ == 0)
{
v___x_639_ = v___x_636_;
v_isShared_640_ = v_isSharedCheck_644_;
goto v_resetjp_638_;
}
else
{
lean_inc(v_a_637_);
lean_dec(v___x_636_);
v___x_639_ = lean_box(0);
v_isShared_640_ = v_isSharedCheck_644_;
goto v_resetjp_638_;
}
v_resetjp_638_:
{
lean_object* v___x_642_; 
if (v_isShared_640_ == 0)
{
v___x_642_ = v___x_639_;
goto v_reusejp_641_;
}
else
{
lean_object* v_reuseFailAlloc_643_; 
v_reuseFailAlloc_643_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_643_, 0, v_a_637_);
v___x_642_ = v_reuseFailAlloc_643_;
goto v_reusejp_641_;
}
v_reusejp_641_:
{
return v___x_642_;
}
}
}
else
{
lean_object* v_a_645_; lean_object* v___x_646_; lean_object* v___x_647_; 
v_a_645_ = lean_ctor_get(v___x_636_, 0);
lean_inc(v_a_645_);
lean_dec_ref_known(v___x_636_, 1);
v___x_646_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__1));
lean_inc_ref(v___x_610_);
lean_inc(v_j_612_);
v___x_647_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_610_, v___x_646_);
if (lean_obj_tag(v___x_647_) == 0)
{
lean_object* v_a_648_; lean_object* v___x_650_; uint8_t v_isShared_651_; uint8_t v_isSharedCheck_655_; 
lean_dec(v_a_645_);
lean_dec(v_a_634_);
lean_dec(v_a_623_);
lean_dec(v_j_612_);
lean_dec_ref(v___x_611_);
lean_dec_ref(v___x_610_);
lean_dec_ref(v___x_608_);
v_a_648_ = lean_ctor_get(v___x_647_, 0);
v_isSharedCheck_655_ = !lean_is_exclusive(v___x_647_);
if (v_isSharedCheck_655_ == 0)
{
v___x_650_ = v___x_647_;
v_isShared_651_ = v_isSharedCheck_655_;
goto v_resetjp_649_;
}
else
{
lean_inc(v_a_648_);
lean_dec(v___x_647_);
v___x_650_ = lean_box(0);
v_isShared_651_ = v_isSharedCheck_655_;
goto v_resetjp_649_;
}
v_resetjp_649_:
{
lean_object* v___x_653_; 
if (v_isShared_651_ == 0)
{
v___x_653_ = v___x_650_;
goto v_reusejp_652_;
}
else
{
lean_object* v_reuseFailAlloc_654_; 
v_reuseFailAlloc_654_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_654_, 0, v_a_648_);
v___x_653_ = v_reuseFailAlloc_654_;
goto v_reusejp_652_;
}
v_reusejp_652_:
{
return v___x_653_;
}
}
}
else
{
lean_object* v_a_656_; lean_object* v___x_657_; lean_object* v___x_658_; 
v_a_656_ = lean_ctor_get(v___x_647_, 0);
lean_inc(v_a_656_);
lean_dec_ref_known(v___x_647_, 1);
v___x_657_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__2));
lean_inc(v_j_612_);
v___x_658_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_610_, v___x_657_);
if (lean_obj_tag(v___x_658_) == 0)
{
lean_object* v_a_659_; lean_object* v___x_661_; uint8_t v_isShared_662_; uint8_t v_isSharedCheck_666_; 
lean_dec(v_a_656_);
lean_dec(v_a_645_);
lean_dec(v_a_634_);
lean_dec(v_a_623_);
lean_dec(v_j_612_);
lean_dec_ref(v___x_611_);
lean_dec_ref(v___x_608_);
v_a_659_ = lean_ctor_get(v___x_658_, 0);
v_isSharedCheck_666_ = !lean_is_exclusive(v___x_658_);
if (v_isSharedCheck_666_ == 0)
{
v___x_661_ = v___x_658_;
v_isShared_662_ = v_isSharedCheck_666_;
goto v_resetjp_660_;
}
else
{
lean_inc(v_a_659_);
lean_dec(v___x_658_);
v___x_661_ = lean_box(0);
v_isShared_662_ = v_isSharedCheck_666_;
goto v_resetjp_660_;
}
v_resetjp_660_:
{
lean_object* v___x_664_; 
if (v_isShared_662_ == 0)
{
v___x_664_ = v___x_661_;
goto v_reusejp_663_;
}
else
{
lean_object* v_reuseFailAlloc_665_; 
v_reuseFailAlloc_665_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_665_, 0, v_a_659_);
v___x_664_ = v_reuseFailAlloc_665_;
goto v_reusejp_663_;
}
v_reusejp_663_:
{
return v___x_664_;
}
}
}
else
{
lean_object* v_a_667_; lean_object* v___x_669_; uint8_t v_isShared_670_; uint8_t v_isSharedCheck_689_; 
v_a_667_ = lean_ctor_get(v___x_658_, 0);
v_isSharedCheck_689_ = !lean_is_exclusive(v___x_658_);
if (v_isSharedCheck_689_ == 0)
{
v___x_669_ = v___x_658_;
v_isShared_670_ = v_isSharedCheck_689_;
goto v_resetjp_668_;
}
else
{
lean_inc(v_a_667_);
lean_dec(v___x_658_);
v___x_669_ = lean_box(0);
v_isShared_670_ = v_isSharedCheck_689_;
goto v_resetjp_668_;
}
v_resetjp_668_:
{
lean_object* v___y_672_; lean_object* v___y_673_; lean_object* v___y_680_; lean_object* v___x_685_; lean_object* v___x_686_; 
v___x_685_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__5));
lean_inc(v_j_612_);
v___x_686_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_608_, v___x_685_);
if (lean_obj_tag(v___x_686_) == 0)
{
lean_object* v___x_687_; 
lean_dec_ref_known(v___x_686_, 1);
v___x_687_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0));
v___y_680_ = v___x_687_;
goto v___jp_679_;
}
else
{
lean_object* v_a_688_; 
v_a_688_ = lean_ctor_get(v___x_686_, 0);
lean_inc(v_a_688_);
lean_dec_ref_known(v___x_686_, 1);
v___y_680_ = v_a_688_;
goto v___jp_679_;
}
v___jp_671_:
{
lean_object* v___x_674_; uint8_t v___x_675_; lean_object* v___x_677_; 
v___x_674_ = lean_alloc_ctor(0, 6, 1);
lean_ctor_set(v___x_674_, 0, v_a_623_);
lean_ctor_set(v___x_674_, 1, v_a_634_);
lean_ctor_set(v___x_674_, 2, v___y_672_);
lean_ctor_set(v___x_674_, 3, v___y_673_);
lean_ctor_set(v___x_674_, 4, v_a_656_);
lean_ctor_set(v___x_674_, 5, v_a_667_);
v___x_675_ = lean_unbox(v_a_645_);
lean_dec(v_a_645_);
lean_ctor_set_uint8(v___x_674_, sizeof(void*)*6, v___x_675_);
if (v_isShared_670_ == 0)
{
lean_ctor_set(v___x_669_, 0, v___x_674_);
v___x_677_ = v___x_669_;
goto v_reusejp_676_;
}
else
{
lean_object* v_reuseFailAlloc_678_; 
v_reuseFailAlloc_678_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_678_, 0, v___x_674_);
v___x_677_ = v_reuseFailAlloc_678_;
goto v_reusejp_676_;
}
v_reusejp_676_:
{
return v___x_677_;
}
}
v___jp_679_:
{
lean_object* v___x_681_; lean_object* v___x_682_; 
v___x_681_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__3));
v___x_682_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_612_, v___x_611_, v___x_681_);
if (lean_obj_tag(v___x_682_) == 0)
{
lean_object* v___x_683_; 
lean_dec_ref_known(v___x_682_, 1);
v___x_683_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__4));
v___y_672_ = v___y_680_;
v___y_673_ = v___x_683_;
goto v___jp_671_;
}
else
{
lean_object* v_a_684_; 
v_a_684_ = lean_ctor_get(v___x_682_, 0);
lean_inc(v_a_684_);
lean_dec_ref_known(v___x_682_, 1);
v___y_672_ = v___y_680_;
v___y_673_ = v_a_684_;
goto v___jp_671_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName(lean_object* v_block_703_, lean_object* v_name_704_){
_start:
{
lean_object* v_job_705_; lean_object* v___x_706_; lean_object* v___x_707_; 
v_job_705_ = lean_ctor_get(v_block_703_, 10);
lean_inc(v_job_705_);
lean_dec_ref(v_block_703_);
v___x_706_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__0));
v___x_707_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_job_705_, v___x_706_);
if (lean_obj_tag(v___x_707_) == 0)
{
lean_dec_ref_known(v___x_707_, 1);
return v_name_704_;
}
else
{
lean_object* v_a_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; lean_object* v___x_712_; 
v_a_708_ = lean_ctor_get(v___x_707_, 0);
lean_inc(v_a_708_);
lean_dec_ref_known(v___x_707_, 1);
v___x_709_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName___closed__1));
v___x_710_ = lean_string_append(v_a_708_, v___x_709_);
v___x_711_ = l_String_dropPrefix___at___00String_stripPrefix_spec__0(v___x_710_, v_name_704_, v___x_710_);
lean_dec_ref(v___x_710_);
v___x_712_ = l_String_Slice_toString(v___x_711_);
lean_dec_ref(v___x_711_);
return v___x_712_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0(size_t v_sz_713_, size_t v_i_714_, lean_object* v_bs_715_){
_start:
{
uint8_t v___x_716_; 
v___x_716_ = lean_usize_dec_lt(v_i_714_, v_sz_713_);
if (v___x_716_ == 0)
{
return v_bs_715_;
}
else
{
lean_object* v_v_717_; lean_object* v_module_718_; lean_object* v___x_719_; lean_object* v_bs_x27_720_; size_t v___x_721_; size_t v___x_722_; lean_object* v___x_723_; 
v_v_717_ = lean_array_uget_borrowed(v_bs_715_, v_i_714_);
v_module_718_ = lean_ctor_get(v_v_717_, 1);
lean_inc_ref(v_module_718_);
v___x_719_ = lean_unsigned_to_nat(0u);
v_bs_x27_720_ = lean_array_uset(v_bs_715_, v_i_714_, v___x_719_);
v___x_721_ = ((size_t)1ULL);
v___x_722_ = lean_usize_add(v_i_714_, v___x_721_);
v___x_723_ = lean_array_uset(v_bs_x27_720_, v_i_714_, v_module_718_);
v_i_714_ = v___x_722_;
v_bs_715_ = v___x_723_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0___boxed(lean_object* v_sz_725_, lean_object* v_i_726_, lean_object* v_bs_727_){
_start:
{
size_t v_sz_boxed_728_; size_t v_i_boxed_729_; lean_object* v_res_730_; 
v_sz_boxed_728_ = lean_unbox_usize(v_sz_725_);
lean_dec(v_sz_725_);
v_i_boxed_729_ = lean_unbox_usize(v_i_726_);
lean_dec(v_i_726_);
v_res_730_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0(v_sz_boxed_728_, v_i_boxed_729_, v_bs_727_);
return v_res_730_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2(size_t v_sz_731_, size_t v_i_732_, lean_object* v_bs_733_){
_start:
{
uint8_t v___x_734_; 
v___x_734_ = lean_usize_dec_lt(v_i_732_, v_sz_731_);
if (v___x_734_ == 0)
{
lean_object* v___x_735_; 
v___x_735_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_735_, 0, v_bs_733_);
return v___x_735_;
}
else
{
lean_object* v_v_736_; lean_object* v___x_737_; lean_object* v___x_738_; 
v_v_736_ = lean_array_uget(v_bs_733_, v_i_732_);
v___x_737_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__0));
lean_inc(v_v_736_);
v___x_738_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_736_, v___x_737_);
if (lean_obj_tag(v___x_738_) == 0)
{
lean_object* v_a_739_; lean_object* v___x_741_; uint8_t v_isShared_742_; uint8_t v_isSharedCheck_746_; 
lean_dec(v_v_736_);
lean_dec_ref(v_bs_733_);
v_a_739_ = lean_ctor_get(v___x_738_, 0);
v_isSharedCheck_746_ = !lean_is_exclusive(v___x_738_);
if (v_isSharedCheck_746_ == 0)
{
v___x_741_ = v___x_738_;
v_isShared_742_ = v_isSharedCheck_746_;
goto v_resetjp_740_;
}
else
{
lean_inc(v_a_739_);
lean_dec(v___x_738_);
v___x_741_ = lean_box(0);
v_isShared_742_ = v_isSharedCheck_746_;
goto v_resetjp_740_;
}
v_resetjp_740_:
{
lean_object* v___x_744_; 
if (v_isShared_742_ == 0)
{
v___x_744_ = v___x_741_;
goto v_reusejp_743_;
}
else
{
lean_object* v_reuseFailAlloc_745_; 
v_reuseFailAlloc_745_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_745_, 0, v_a_739_);
v___x_744_ = v_reuseFailAlloc_745_;
goto v_reusejp_743_;
}
v_reusejp_743_:
{
return v___x_744_;
}
}
}
else
{
lean_object* v_a_747_; lean_object* v___x_748_; lean_object* v___x_749_; 
v_a_747_ = lean_ctor_get(v___x_738_, 0);
lean_inc(v_a_747_);
lean_dec_ref_known(v___x_738_, 1);
v___x_748_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__2));
lean_inc(v_v_736_);
v___x_749_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_736_, v___x_748_);
if (lean_obj_tag(v___x_749_) == 0)
{
lean_object* v_a_750_; lean_object* v___x_752_; uint8_t v_isShared_753_; uint8_t v_isSharedCheck_757_; 
lean_dec(v_a_747_);
lean_dec(v_v_736_);
lean_dec_ref(v_bs_733_);
v_a_750_ = lean_ctor_get(v___x_749_, 0);
v_isSharedCheck_757_ = !lean_is_exclusive(v___x_749_);
if (v_isSharedCheck_757_ == 0)
{
v___x_752_ = v___x_749_;
v_isShared_753_ = v_isSharedCheck_757_;
goto v_resetjp_751_;
}
else
{
lean_inc(v_a_750_);
lean_dec(v___x_749_);
v___x_752_ = lean_box(0);
v_isShared_753_ = v_isSharedCheck_757_;
goto v_resetjp_751_;
}
v_resetjp_751_:
{
lean_object* v___x_755_; 
if (v_isShared_753_ == 0)
{
v___x_755_ = v___x_752_;
goto v_reusejp_754_;
}
else
{
lean_object* v_reuseFailAlloc_756_; 
v_reuseFailAlloc_756_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_756_, 0, v_a_750_);
v___x_755_ = v_reuseFailAlloc_756_;
goto v_reusejp_754_;
}
v_reusejp_754_:
{
return v___x_755_;
}
}
}
else
{
lean_object* v_a_758_; lean_object* v___x_759_; lean_object* v___x_760_; 
v_a_758_ = lean_ctor_get(v___x_749_, 0);
lean_inc(v_a_758_);
lean_dec_ref_known(v___x_749_, 1);
v___x_759_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instToJsonRow___lam__0___closed__1));
lean_inc(v_v_736_);
v___x_760_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Verify_Lock_section_x3f_spec__0(v_v_736_, v___x_759_);
if (lean_obj_tag(v___x_760_) == 0)
{
lean_object* v_a_761_; lean_object* v___x_763_; uint8_t v_isShared_764_; uint8_t v_isSharedCheck_768_; 
lean_dec(v_a_758_);
lean_dec(v_a_747_);
lean_dec(v_v_736_);
lean_dec_ref(v_bs_733_);
v_a_761_ = lean_ctor_get(v___x_760_, 0);
v_isSharedCheck_768_ = !lean_is_exclusive(v___x_760_);
if (v_isSharedCheck_768_ == 0)
{
v___x_763_ = v___x_760_;
v_isShared_764_ = v_isSharedCheck_768_;
goto v_resetjp_762_;
}
else
{
lean_inc(v_a_761_);
lean_dec(v___x_760_);
v___x_763_ = lean_box(0);
v_isShared_764_ = v_isSharedCheck_768_;
goto v_resetjp_762_;
}
v_resetjp_762_:
{
lean_object* v___x_766_; 
if (v_isShared_764_ == 0)
{
v___x_766_ = v___x_763_;
goto v_reusejp_765_;
}
else
{
lean_object* v_reuseFailAlloc_767_; 
v_reuseFailAlloc_767_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_767_, 0, v_a_761_);
v___x_766_ = v_reuseFailAlloc_767_;
goto v_reusejp_765_;
}
v_reusejp_765_:
{
return v___x_766_;
}
}
}
else
{
lean_object* v_a_769_; lean_object* v___x_770_; lean_object* v___x_771_; 
v_a_769_ = lean_ctor_get(v___x_760_, 0);
lean_inc(v_a_769_);
lean_dec_ref_known(v___x_760_, 1);
v___x_770_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__1));
lean_inc(v_v_736_);
v___x_771_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_v_736_, v___x_770_);
if (lean_obj_tag(v___x_771_) == 0)
{
lean_object* v_a_772_; lean_object* v___x_774_; uint8_t v_isShared_775_; uint8_t v_isSharedCheck_779_; 
lean_dec(v_a_769_);
lean_dec(v_a_758_);
lean_dec(v_a_747_);
lean_dec(v_v_736_);
lean_dec_ref(v_bs_733_);
v_a_772_ = lean_ctor_get(v___x_771_, 0);
v_isSharedCheck_779_ = !lean_is_exclusive(v___x_771_);
if (v_isSharedCheck_779_ == 0)
{
v___x_774_ = v___x_771_;
v_isShared_775_ = v_isSharedCheck_779_;
goto v_resetjp_773_;
}
else
{
lean_inc(v_a_772_);
lean_dec(v___x_771_);
v___x_774_ = lean_box(0);
v_isShared_775_ = v_isSharedCheck_779_;
goto v_resetjp_773_;
}
v_resetjp_773_:
{
lean_object* v___x_777_; 
if (v_isShared_775_ == 0)
{
v___x_777_ = v___x_774_;
goto v_reusejp_776_;
}
else
{
lean_object* v_reuseFailAlloc_778_; 
v_reuseFailAlloc_778_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_778_, 0, v_a_772_);
v___x_777_ = v_reuseFailAlloc_778_;
goto v_reusejp_776_;
}
v_reusejp_776_:
{
return v___x_777_;
}
}
}
else
{
lean_object* v_a_780_; lean_object* v___x_781_; lean_object* v___x_782_; 
v_a_780_ = lean_ctor_get(v___x_771_, 0);
lean_inc(v_a_780_);
lean_dec_ref_known(v___x_771_, 1);
v___x_781_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__2));
lean_inc(v_v_736_);
v___x_782_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFailure_fromJson_spec__0(v_v_736_, v___x_781_);
if (lean_obj_tag(v___x_782_) == 0)
{
lean_object* v_a_783_; lean_object* v___x_785_; uint8_t v_isShared_786_; uint8_t v_isSharedCheck_790_; 
lean_dec(v_a_780_);
lean_dec(v_a_769_);
lean_dec(v_a_758_);
lean_dec(v_a_747_);
lean_dec(v_v_736_);
lean_dec_ref(v_bs_733_);
v_a_783_ = lean_ctor_get(v___x_782_, 0);
v_isSharedCheck_790_ = !lean_is_exclusive(v___x_782_);
if (v_isSharedCheck_790_ == 0)
{
v___x_785_ = v___x_782_;
v_isShared_786_ = v_isSharedCheck_790_;
goto v_resetjp_784_;
}
else
{
lean_inc(v_a_783_);
lean_dec(v___x_782_);
v___x_785_ = lean_box(0);
v_isShared_786_ = v_isSharedCheck_790_;
goto v_resetjp_784_;
}
v_resetjp_784_:
{
lean_object* v___x_788_; 
if (v_isShared_786_ == 0)
{
v___x_788_ = v___x_785_;
goto v_reusejp_787_;
}
else
{
lean_object* v_reuseFailAlloc_789_; 
v_reuseFailAlloc_789_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_789_, 0, v_a_783_);
v___x_788_ = v_reuseFailAlloc_789_;
goto v_reusejp_787_;
}
v_reusejp_787_:
{
return v___x_788_;
}
}
}
else
{
lean_object* v_a_791_; lean_object* v___x_792_; lean_object* v_bs_x27_793_; lean_object* v___y_795_; lean_object* v___y_796_; lean_object* v___y_804_; lean_object* v___x_809_; lean_object* v___x_810_; 
v_a_791_ = lean_ctor_get(v___x_782_, 0);
lean_inc(v_a_791_);
lean_dec_ref_known(v___x_782_, 1);
v___x_792_ = lean_unsigned_to_nat(0u);
v_bs_x27_793_ = lean_array_uset(v_bs_733_, v_i_732_, v___x_792_);
v___x_809_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__5));
lean_inc(v_v_736_);
v___x_810_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_736_, v___x_809_);
if (lean_obj_tag(v___x_810_) == 0)
{
lean_object* v___x_811_; 
lean_dec_ref_known(v___x_810_, 1);
v___x_811_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0));
v___y_804_ = v___x_811_;
goto v___jp_803_;
}
else
{
lean_object* v_a_812_; 
v_a_812_ = lean_ctor_get(v___x_810_, 0);
lean_inc(v_a_812_);
lean_dec_ref_known(v___x_810_, 1);
v___y_804_ = v_a_812_;
goto v___jp_803_;
}
v___jp_794_:
{
lean_object* v___x_797_; uint8_t v___x_798_; size_t v___x_799_; size_t v___x_800_; lean_object* v___x_801_; 
v___x_797_ = lean_alloc_ctor(0, 6, 1);
lean_ctor_set(v___x_797_, 0, v_a_747_);
lean_ctor_set(v___x_797_, 1, v_a_758_);
lean_ctor_set(v___x_797_, 2, v___y_795_);
lean_ctor_set(v___x_797_, 3, v___y_796_);
lean_ctor_set(v___x_797_, 4, v_a_780_);
lean_ctor_set(v___x_797_, 5, v_a_791_);
v___x_798_ = lean_unbox(v_a_769_);
lean_dec(v_a_769_);
lean_ctor_set_uint8(v___x_797_, sizeof(void*)*6, v___x_798_);
v___x_799_ = ((size_t)1ULL);
v___x_800_ = lean_usize_add(v_i_732_, v___x_799_);
v___x_801_ = lean_array_uset(v_bs_x27_793_, v_i_732_, v___x_797_);
v_i_732_ = v___x_800_;
v_bs_733_ = v___x_801_;
goto _start;
}
v___jp_803_:
{
lean_object* v___x_805_; lean_object* v___x_806_; 
v___x_805_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__3));
v___x_806_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0(v_v_736_, v___x_805_);
if (lean_obj_tag(v___x_806_) == 0)
{
lean_object* v___x_807_; 
lean_dec_ref_known(v___x_806_, 1);
v___x_807_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_instFromJsonJudgement___lam__0___closed__4));
v___y_795_ = v___y_804_;
v___y_796_ = v___x_807_;
goto v___jp_794_;
}
else
{
lean_object* v_a_808_; 
v_a_808_ = lean_ctor_get(v___x_806_, 0);
lean_inc(v_a_808_);
lean_dec_ref_known(v___x_806_, 1);
v___y_795_ = v___y_804_;
v___y_796_ = v_a_808_;
goto v___jp_794_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2___boxed(lean_object* v_sz_813_, lean_object* v_i_814_, lean_object* v_bs_815_){
_start:
{
size_t v_sz_boxed_816_; size_t v_i_boxed_817_; lean_object* v_res_818_; 
v_sz_boxed_816_ = lean_unbox_usize(v_sz_813_);
lean_dec(v_sz_813_);
v_i_boxed_817_ = lean_unbox_usize(v_i_814_);
lean_dec(v_i_814_);
v_res_818_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2(v_sz_boxed_816_, v_i_boxed_817_, v_bs_815_);
return v_res_818_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2(lean_object* v_x_821_){
_start:
{
if (lean_obj_tag(v_x_821_) == 4)
{
lean_object* v_elems_822_; size_t v_sz_823_; size_t v___x_824_; lean_object* v___x_825_; 
v_elems_822_ = lean_ctor_get(v_x_821_, 0);
lean_inc_ref(v_elems_822_);
lean_dec_ref_known(v_x_821_, 1);
v_sz_823_ = lean_array_size(v_elems_822_);
v___x_824_ = ((size_t)0ULL);
v___x_825_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2_spec__2(v_sz_823_, v___x_824_, v_elems_822_);
return v___x_825_;
}
else
{
lean_object* v___x_826_; lean_object* v___x_827_; lean_object* v___x_828_; lean_object* v___x_829_; lean_object* v___x_830_; lean_object* v___x_831_; lean_object* v___x_832_; 
v___x_826_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__0));
v___x_827_ = lean_unsigned_to_nat(80u);
v___x_828_ = l_Lean_Json_pretty(v_x_821_, v___x_827_);
v___x_829_ = lean_string_append(v___x_826_, v___x_828_);
lean_dec_ref(v___x_828_);
v___x_830_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2___closed__1));
v___x_831_ = lean_string_append(v___x_829_, v___x_830_);
v___x_832_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_832_, 0, v___x_831_);
return v___x_832_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1(lean_object* v_a_836_, lean_object* v_as_837_, size_t v_sz_838_, size_t v_i_839_, lean_object* v_b_840_){
_start:
{
uint8_t v___x_841_; 
v___x_841_ = lean_usize_dec_lt(v_i_839_, v_sz_838_);
if (v___x_841_ == 0)
{
lean_inc_ref(v_b_840_);
return v_b_840_;
}
else
{
lean_object* v_a_842_; lean_object* v_module_843_; lean_object* v_module_844_; lean_object* v___x_845_; uint8_t v___x_846_; 
v_a_842_ = lean_array_uget_borrowed(v_as_837_, v_i_839_);
v_module_843_ = lean_ctor_get(v_a_842_, 1);
v_module_844_ = lean_ctor_get(v_a_836_, 0);
v___x_845_ = lean_box(0);
v___x_846_ = lean_string_dec_eq(v_module_843_, v_module_844_);
if (v___x_846_ == 0)
{
lean_object* v___x_847_; size_t v___x_848_; size_t v___x_849_; 
v___x_847_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___closed__0));
v___x_848_ = ((size_t)1ULL);
v___x_849_ = lean_usize_add(v_i_839_, v___x_848_);
v_i_839_ = v___x_849_;
v_b_840_ = v___x_847_;
goto _start;
}
else
{
lean_object* v___x_851_; lean_object* v___x_852_; lean_object* v___x_853_; 
lean_inc(v_a_842_);
v___x_851_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_851_, 0, v_a_842_);
v___x_852_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_852_, 0, v___x_851_);
v___x_853_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_853_, 0, v___x_852_);
lean_ctor_set(v___x_853_, 1, v___x_845_);
return v___x_853_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___boxed(lean_object* v_a_854_, lean_object* v_as_855_, lean_object* v_sz_856_, lean_object* v_i_857_, lean_object* v_b_858_){
_start:
{
size_t v_sz_boxed_859_; size_t v_i_boxed_860_; lean_object* v_res_861_; 
v_sz_boxed_859_ = lean_unbox_usize(v_sz_856_);
lean_dec(v_sz_856_);
v_i_boxed_860_ = lean_unbox_usize(v_i_857_);
lean_dec(v_i_857_);
v_res_861_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1(v_a_854_, v_as_855_, v_sz_boxed_859_, v_i_boxed_860_, v_b_858_);
lean_dec_ref(v_b_858_);
lean_dec_ref(v_as_855_);
lean_dec_ref(v_a_854_);
return v_res_861_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3(lean_object* v_a_865_, lean_object* v___x_866_, lean_object* v_backend_867_, lean_object* v_ctx_868_, lean_object* v_scan_869_, lean_object* v___x_870_, lean_object* v_as_871_, size_t v_sz_872_, size_t v_i_873_, lean_object* v_b_874_){
_start:
{
uint8_t v___x_884_; 
v___x_884_ = lean_usize_dec_lt(v_i_873_, v_sz_872_);
if (v___x_884_ == 0)
{
lean_object* v___x_885_; lean_object* v___x_886_; 
lean_dec_ref(v___x_870_);
lean_dec_ref(v_ctx_868_);
v___x_885_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_885_, 0, v_b_874_);
v___x_886_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_886_, 0, v___x_885_);
return v___x_886_;
}
else
{
lean_object* v_a_887_; lean_object* v___x_888_; size_t v_sz_889_; size_t v___x_890_; lean_object* v___x_891_; lean_object* v_fst_892_; 
v_a_887_ = lean_array_uget(v_as_871_, v_i_873_);
v___x_888_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1___closed__0));
v_sz_889_ = lean_array_size(v___x_866_);
v___x_890_ = ((size_t)0ULL);
v___x_891_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__1(v_a_887_, v___x_866_, v_sz_889_, v___x_890_, v___x_888_);
v_fst_892_ = lean_ctor_get(v___x_891_, 0);
lean_inc(v_fst_892_);
lean_dec_ref(v___x_891_);
if (lean_obj_tag(v_fst_892_) == 0)
{
lean_dec(v_a_887_);
lean_dec_ref(v_b_874_);
lean_dec_ref(v___x_870_);
lean_dec_ref(v_ctx_868_);
goto v___jp_876_;
}
else
{
lean_object* v_val_893_; 
v_val_893_ = lean_ctor_get(v_fst_892_, 0);
lean_inc(v_val_893_);
lean_dec_ref_known(v_fst_892_, 1);
if (lean_obj_tag(v_val_893_) == 1)
{
lean_object* v_val_894_; uint8_t v_status_921_; lean_object* v_detail_922_; lean_object* v_line_923_; lean_object* v_column_924_; uint8_t v___x_925_; 
v_val_894_ = lean_ctor_get(v_val_893_, 0);
lean_inc(v_val_894_);
lean_dec_ref_known(v_val_893_, 1);
v_status_921_ = lean_ctor_get_uint8(v_a_887_, sizeof(void*)*6);
v_detail_922_ = lean_ctor_get(v_a_887_, 2);
v_line_923_ = lean_ctor_get(v_a_887_, 4);
v_column_924_ = lean_ctor_get(v_a_887_, 5);
v___x_925_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_unmet(v_status_921_);
if (v___x_925_ == 0)
{
goto v___jp_895_;
}
else
{
lean_object* v_root_926_; uint8_t v_columnUnit_927_; lean_object* v_workspace_928_; lean_object* v_path_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v___x_940_; 
v_root_926_ = lean_ctor_get(v_ctx_868_, 1);
v_columnUnit_927_ = lean_ctor_get_uint8(v_backend_867_, sizeof(void*)*17);
v_workspace_928_ = lean_ctor_get(v_scan_869_, 4);
v_path_929_ = lean_ctor_get(v_val_894_, 2);
v___x_930_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__1));
lean_inc_ref(v_path_929_);
v___x_931_ = lean_string_append(v_path_929_, v___x_930_);
lean_inc(v_line_923_);
v___x_932_ = l_Nat_reprFast(v_line_923_);
v___x_933_ = lean_string_append(v___x_931_, v___x_932_);
lean_dec_ref(v___x_932_);
v___x_934_ = lean_string_append(v___x_933_, v___x_930_);
lean_inc(v_column_924_);
v___x_935_ = l_Nat_reprFast(v_column_924_);
v___x_936_ = lean_string_append(v___x_934_, v___x_935_);
lean_dec_ref(v___x_935_);
v___x_937_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__2));
v___x_938_ = lean_string_append(v___x_936_, v___x_937_);
v___x_939_ = lean_string_append(v___x_938_, v_detail_922_);
lean_inc_ref(v___x_870_);
lean_inc_ref(v_root_926_);
v___x_940_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_remapLine(v_root_926_, v___x_870_, v_columnUnit_927_, v___x_866_, v_workspace_928_, v___x_939_);
if (lean_obj_tag(v___x_940_) == 0)
{
lean_object* v_a_941_; lean_object* v___x_942_; 
v_a_941_ = lean_ctor_get(v___x_940_, 0);
lean_inc(v_a_941_);
lean_dec_ref_known(v___x_940_, 1);
v___x_942_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v_a_941_);
if (lean_obj_tag(v___x_942_) == 0)
{
lean_dec_ref_known(v___x_942_, 1);
goto v___jp_895_;
}
else
{
lean_object* v_a_943_; lean_object* v___x_945_; uint8_t v_isShared_946_; uint8_t v_isSharedCheck_950_; 
lean_dec(v_val_894_);
lean_dec(v_a_887_);
lean_dec_ref(v_b_874_);
lean_dec_ref(v___x_870_);
lean_dec_ref(v_ctx_868_);
v_a_943_ = lean_ctor_get(v___x_942_, 0);
v_isSharedCheck_950_ = !lean_is_exclusive(v___x_942_);
if (v_isSharedCheck_950_ == 0)
{
v___x_945_ = v___x_942_;
v_isShared_946_ = v_isSharedCheck_950_;
goto v_resetjp_944_;
}
else
{
lean_inc(v_a_943_);
lean_dec(v___x_942_);
v___x_945_ = lean_box(0);
v_isShared_946_ = v_isSharedCheck_950_;
goto v_resetjp_944_;
}
v_resetjp_944_:
{
lean_object* v___x_948_; 
if (v_isShared_946_ == 0)
{
v___x_948_ = v___x_945_;
goto v_reusejp_947_;
}
else
{
lean_object* v_reuseFailAlloc_949_; 
v_reuseFailAlloc_949_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_949_, 0, v_a_943_);
v___x_948_ = v_reuseFailAlloc_949_;
goto v_reusejp_947_;
}
v_reusejp_947_:
{
return v___x_948_;
}
}
}
}
else
{
lean_object* v_a_951_; lean_object* v___x_953_; uint8_t v_isShared_954_; uint8_t v_isSharedCheck_958_; 
lean_dec(v_val_894_);
lean_dec(v_a_887_);
lean_dec_ref(v_b_874_);
lean_dec_ref(v___x_870_);
lean_dec_ref(v_ctx_868_);
v_a_951_ = lean_ctor_get(v___x_940_, 0);
v_isSharedCheck_958_ = !lean_is_exclusive(v___x_940_);
if (v_isSharedCheck_958_ == 0)
{
v___x_953_ = v___x_940_;
v_isShared_954_ = v_isSharedCheck_958_;
goto v_resetjp_952_;
}
else
{
lean_inc(v_a_951_);
lean_dec(v___x_940_);
v___x_953_ = lean_box(0);
v_isShared_954_ = v_isSharedCheck_958_;
goto v_resetjp_952_;
}
v_resetjp_952_:
{
lean_object* v___x_956_; 
if (v_isShared_954_ == 0)
{
v___x_956_ = v___x_953_;
goto v_reusejp_955_;
}
else
{
lean_object* v_reuseFailAlloc_957_; 
v_reuseFailAlloc_957_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_957_, 0, v_a_951_);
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
v___jp_895_:
{
lean_object* v_origin_896_; uint8_t v_columnUnit_897_; lean_object* v_name_898_; uint8_t v_status_899_; lean_object* v_detail_900_; lean_object* v_axioms_901_; lean_object* v_line_902_; lean_object* v_column_903_; lean_object* v___x_905_; uint8_t v_isShared_906_; uint8_t v_isSharedCheck_919_; 
v_origin_896_ = lean_ctor_get(v_val_894_, 7);
v_columnUnit_897_ = lean_ctor_get_uint8(v_backend_867_, sizeof(void*)*17);
v_name_898_ = lean_ctor_get(v_a_887_, 1);
v_status_899_ = lean_ctor_get_uint8(v_a_887_, sizeof(void*)*6);
v_detail_900_ = lean_ctor_get(v_a_887_, 2);
v_axioms_901_ = lean_ctor_get(v_a_887_, 3);
v_line_902_ = lean_ctor_get(v_a_887_, 4);
v_column_903_ = lean_ctor_get(v_a_887_, 5);
v_isSharedCheck_919_ = !lean_is_exclusive(v_a_887_);
if (v_isSharedCheck_919_ == 0)
{
lean_object* v_unused_920_; 
v_unused_920_ = lean_ctor_get(v_a_887_, 0);
lean_dec(v_unused_920_);
v___x_905_ = v_a_887_;
v_isShared_906_ = v_isSharedCheck_919_;
goto v_resetjp_904_;
}
else
{
lean_inc(v_column_903_);
lean_inc(v_line_902_);
lean_inc(v_axioms_901_);
lean_inc(v_detail_900_);
lean_inc(v_name_898_);
lean_dec(v_a_887_);
v___x_905_ = lean_box(0);
v_isShared_906_ = v_isSharedCheck_919_;
goto v_resetjp_904_;
}
v_resetjp_904_:
{
lean_object* v_name_907_; lean_object* v_file_908_; lean_object* v___x_909_; lean_object* v_line_910_; lean_object* v___x_911_; lean_object* v___x_913_; 
v_name_907_ = lean_ctor_get(v_val_894_, 0);
lean_inc_ref(v_name_907_);
v_file_908_ = lean_ctor_get(v_origin_896_, 0);
lean_inc_ref(v_file_908_);
lean_inc(v_val_894_);
v___x_909_ = lp_leanfran_x2dcpp_Leanfran_Embed_Diagnostics_locate(v_columnUnit_897_, v_val_894_, v_line_902_, v_column_903_);
v_line_910_ = lean_ctor_get(v___x_909_, 0);
lean_inc(v_line_910_);
lean_dec_ref(v___x_909_);
v___x_911_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Theorems_0__Leanfran_Embed_Theorems_localName(v_val_894_, v_name_898_);
if (v_isShared_906_ == 0)
{
lean_ctor_set(v___x_905_, 5, v_line_910_);
lean_ctor_set(v___x_905_, 4, v_file_908_);
lean_ctor_set(v___x_905_, 1, v___x_911_);
lean_ctor_set(v___x_905_, 0, v_name_907_);
v___x_913_ = v___x_905_;
goto v_reusejp_912_;
}
else
{
lean_object* v_reuseFailAlloc_918_; 
v_reuseFailAlloc_918_ = lean_alloc_ctor(0, 6, 1);
lean_ctor_set(v_reuseFailAlloc_918_, 0, v_name_907_);
lean_ctor_set(v_reuseFailAlloc_918_, 1, v___x_911_);
lean_ctor_set(v_reuseFailAlloc_918_, 2, v_detail_900_);
lean_ctor_set(v_reuseFailAlloc_918_, 3, v_axioms_901_);
lean_ctor_set(v_reuseFailAlloc_918_, 4, v_file_908_);
lean_ctor_set(v_reuseFailAlloc_918_, 5, v_line_910_);
lean_ctor_set_uint8(v_reuseFailAlloc_918_, sizeof(void*)*6, v_status_899_);
v___x_913_ = v_reuseFailAlloc_918_;
goto v_reusejp_912_;
}
v_reusejp_912_:
{
lean_object* v___x_914_; size_t v___x_915_; size_t v___x_916_; 
v___x_914_ = lean_array_push(v_b_874_, v___x_913_);
v___x_915_ = ((size_t)1ULL);
v___x_916_ = lean_usize_add(v_i_873_, v___x_915_);
v_i_873_ = v___x_916_;
v_b_874_ = v___x_914_;
goto _start;
}
}
}
}
else
{
lean_dec(v_val_893_);
lean_dec(v_a_887_);
lean_dec_ref(v_b_874_);
lean_dec_ref(v___x_870_);
lean_dec_ref(v_ctx_868_);
goto v___jp_876_;
}
}
}
v___jp_876_:
{
lean_object* v_stdout_877_; lean_object* v___x_878_; lean_object* v___x_879_; lean_object* v___x_880_; lean_object* v___x_881_; lean_object* v___x_882_; lean_object* v___x_883_; 
v_stdout_877_ = lean_ctor_get(v_a_865_, 0);
v___x_878_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__0));
v___x_879_ = lean_string_append(v___x_878_, v_stdout_877_);
v___x_880_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0));
v___x_881_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_879_, v___x_880_);
v___x_882_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_882_, 0, v___x_881_);
v___x_883_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_883_, 0, v___x_882_);
return v___x_883_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___boxed(lean_object* v_a_959_, lean_object* v___x_960_, lean_object* v_backend_961_, lean_object* v_ctx_962_, lean_object* v_scan_963_, lean_object* v___x_964_, lean_object* v_as_965_, lean_object* v_sz_966_, lean_object* v_i_967_, lean_object* v_b_968_, lean_object* v___y_969_){
_start:
{
size_t v_sz_boxed_970_; size_t v_i_boxed_971_; lean_object* v_res_972_; 
v_sz_boxed_970_ = lean_unbox_usize(v_sz_966_);
lean_dec(v_sz_966_);
v_i_boxed_971_ = lean_unbox_usize(v_i_967_);
lean_dec(v_i_967_);
v_res_972_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3(v_a_959_, v___x_960_, v_backend_961_, v_ctx_962_, v_scan_963_, v___x_964_, v_as_965_, v_sz_boxed_970_, v_i_boxed_971_, v_b_968_);
lean_dec_ref(v_as_965_);
lean_dec_ref(v_scan_963_);
lean_dec_ref(v_backend_961_);
lean_dec_ref(v___x_960_);
lean_dec_ref(v_a_959_);
return v_res_972_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6(void){
_start:
{
lean_object* v___x_979_; lean_object* v___x_980_; lean_object* v___x_981_; lean_object* v___x_982_; 
v___x_979_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__0));
v___x_980_ = lean_unsigned_to_nat(9u);
v___x_981_ = lean_mk_empty_array_with_capacity(v___x_980_);
v___x_982_ = lean_array_push(v___x_981_, v___x_979_);
return v___x_982_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge(lean_object* v_backend_993_, lean_object* v_ctx_994_, lean_object* v_scan_995_){
_start:
{
lean_object* v_stdout_998_; lean_object* v_blocks_1005_; lean_object* v___y_1007_; lean_object* v___y_1008_; lean_object* v_stdout_1009_; lean_object* v___y_1010_; size_t v___y_1011_; lean_object* v___y_1020_; lean_object* v___x_1088_; lean_object* v___x_1089_; lean_object* v___x_1090_; uint8_t v___x_1091_; 
v_blocks_1005_ = lean_ctor_get(v_scan_995_, 3);
v___x_1088_ = lean_unsigned_to_nat(0u);
v___x_1089_ = lean_array_get_size(v_blocks_1005_);
v___x_1090_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__12));
v___x_1091_ = lean_nat_dec_lt(v___x_1088_, v___x_1089_);
if (v___x_1091_ == 0)
{
v___y_1020_ = v___x_1090_;
goto v___jp_1019_;
}
else
{
uint8_t v___x_1092_; 
v___x_1092_ = lean_nat_dec_le(v___x_1089_, v___x_1089_);
if (v___x_1092_ == 0)
{
if (v___x_1091_ == 0)
{
v___y_1020_ = v___x_1090_;
goto v___jp_1019_;
}
else
{
size_t v___x_1093_; size_t v___x_1094_; lean_object* v___x_1095_; 
v___x_1093_ = ((size_t)0ULL);
v___x_1094_ = lean_usize_of_nat(v___x_1089_);
v___x_1095_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(v_blocks_1005_, v___x_1093_, v___x_1094_, v___x_1090_);
v___y_1020_ = v___x_1095_;
goto v___jp_1019_;
}
}
else
{
size_t v___x_1096_; size_t v___x_1097_; lean_object* v___x_1098_; 
v___x_1096_ = ((size_t)0ULL);
v___x_1097_ = lean_usize_of_nat(v___x_1089_);
v___x_1098_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Theorems_blocks_spec__4(v_blocks_1005_, v___x_1096_, v___x_1097_, v___x_1090_);
v___y_1020_ = v___x_1098_;
goto v___jp_1019_;
}
}
v___jp_997_:
{
lean_object* v___x_999_; lean_object* v___x_1000_; lean_object* v___x_1001_; lean_object* v___x_1002_; lean_object* v___x_1003_; lean_object* v___x_1004_; 
v___x_999_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3___closed__0));
v___x_1000_ = lean_string_append(v___x_999_, v_stdout_998_);
lean_dec_ref(v_stdout_998_);
v___x_1001_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_blocks_spec__1___closed__0));
v___x_1002_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_1000_, v___x_1001_);
v___x_1003_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1003_, 0, v___x_1002_);
v___x_1004_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1004_, 0, v___x_1003_);
return v___x_1004_;
}
v___jp_1006_:
{
lean_object* v___x_1012_; 
lean_inc_ref(v_stdout_1009_);
v___x_1012_ = l_Lean_Json_parse(v_stdout_1009_);
if (lean_obj_tag(v___x_1012_) == 0)
{
lean_dec_ref_known(v___x_1012_, 1);
lean_dec_ref(v___y_1010_);
lean_dec_ref(v___y_1008_);
lean_dec_ref(v_ctx_994_);
v_stdout_998_ = v_stdout_1009_;
goto v___jp_997_;
}
else
{
lean_object* v_a_1013_; lean_object* v___x_1014_; 
v_a_1013_ = lean_ctor_get(v___x_1012_, 0);
lean_inc(v_a_1013_);
lean_dec_ref_known(v___x_1012_, 1);
v___x_1014_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Embed_Theorems_judge_spec__2(v_a_1013_);
if (lean_obj_tag(v___x_1014_) == 0)
{
lean_dec_ref_known(v___x_1014_, 1);
lean_dec_ref(v___y_1010_);
lean_dec_ref(v___y_1008_);
lean_dec_ref(v_ctx_994_);
v_stdout_998_ = v_stdout_1009_;
goto v___jp_997_;
}
else
{
lean_object* v_a_1015_; lean_object* v_result_1016_; size_t v_sz_1017_; lean_object* v___x_1018_; 
lean_dec_ref(v_stdout_1009_);
v_a_1015_ = lean_ctor_get(v___x_1014_, 0);
lean_inc(v_a_1015_);
lean_dec_ref_known(v___x_1014_, 1);
v_result_1016_ = lean_mk_empty_array_with_capacity(v___y_1007_);
v_sz_1017_ = lean_array_size(v_a_1015_);
v___x_1018_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Theorems_judge_spec__3(v___y_1008_, v_blocks_1005_, v_backend_993_, v_ctx_994_, v_scan_995_, v___y_1010_, v_a_1015_, v_sz_1017_, v___y_1011_, v_result_1016_);
lean_dec(v_a_1015_);
lean_dec_ref(v___y_1008_);
return v___x_1018_;
}
}
}
v___jp_1019_:
{
size_t v_sz_1021_; size_t v___x_1022_; lean_object* v_modules_1023_; lean_object* v___x_1024_; lean_object* v___x_1025_; uint8_t v___x_1026_; 
v_sz_1021_ = lean_array_size(v___y_1020_);
v___x_1022_ = ((size_t)0ULL);
v_modules_1023_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Theorems_judge_spec__0(v_sz_1021_, v___x_1022_, v___y_1020_);
v___x_1024_ = lean_array_get_size(v_modules_1023_);
v___x_1025_ = lean_unsigned_to_nat(0u);
v___x_1026_ = lean_nat_dec_eq(v___x_1024_, v___x_1025_);
if (v___x_1026_ == 0)
{
lean_object* v_lang_1027_; lean_object* v_workspace_1028_; lean_object* v_app_1029_; lean_object* v_lake_1030_; uint8_t v___x_1031_; lean_object* v___x_1032_; lean_object* v___x_1033_; lean_object* v___x_1034_; lean_object* v___x_1035_; lean_object* v___x_1036_; lean_object* v___x_1037_; lean_object* v___x_1038_; lean_object* v___x_1039_; lean_object* v___x_1040_; lean_object* v___x_1041_; lean_object* v___x_1042_; lean_object* v___x_1043_; lean_object* v___x_1044_; lean_object* v___x_1045_; lean_object* v___x_1046_; lean_object* v_args_1047_; lean_object* v___x_1048_; lean_object* v___x_1049_; lean_object* v___x_1050_; lean_object* v___x_1051_; lean_object* v___x_1052_; lean_object* v___x_1053_; 
v_lang_1027_ = lean_ctor_get(v_ctx_994_, 0);
v_workspace_1028_ = lean_ctor_get(v_ctx_994_, 4);
v_app_1029_ = lean_ctor_get(v_ctx_994_, 5);
v_lake_1030_ = lean_ctor_get(v_ctx_994_, 6);
v___x_1031_ = 1;
v___x_1032_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__1));
v___x_1033_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_Row_text___closed__2));
v___x_1034_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__2));
v___x_1035_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__3));
v___x_1036_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__4));
v___x_1037_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__5));
v___x_1038_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__6);
lean_inc_ref(v_app_1029_);
v___x_1039_ = lean_array_push(v___x_1038_, v_app_1029_);
v___x_1040_ = lean_array_push(v___x_1039_, v___x_1032_);
lean_inc_ref(v_lang_1027_);
v___x_1041_ = lean_array_push(v___x_1040_, v_lang_1027_);
v___x_1042_ = lean_array_push(v___x_1041_, v___x_1033_);
v___x_1043_ = lean_array_push(v___x_1042_, v___x_1034_);
v___x_1044_ = lean_array_push(v___x_1043_, v___x_1035_);
v___x_1045_ = lean_array_push(v___x_1044_, v___x_1036_);
v___x_1046_ = lean_array_push(v___x_1045_, v___x_1037_);
v_args_1047_ = l_Array_append___redArg(v___x_1046_, v_modules_1023_);
lean_dec_ref(v_modules_1023_);
v___x_1048_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__7));
lean_inc_ref(v_workspace_1028_);
v___x_1049_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1049_, 0, v_workspace_1028_);
v___x_1050_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__8));
lean_inc_ref(v_lake_1030_);
v___x_1051_ = lean_alloc_ctor(0, 5, 2);
lean_ctor_set(v___x_1051_, 0, v___x_1048_);
lean_ctor_set(v___x_1051_, 1, v_lake_1030_);
lean_ctor_set(v___x_1051_, 2, v_args_1047_);
lean_ctor_set(v___x_1051_, 3, v___x_1049_);
lean_ctor_set(v___x_1051_, 4, v___x_1050_);
lean_ctor_set_uint8(v___x_1051_, sizeof(void*)*5, v___x_1031_);
lean_ctor_set_uint8(v___x_1051_, sizeof(void*)*5 + 1, v___x_1026_);
v___x_1052_ = lean_box(0);
v___x_1053_ = l_IO_Process_output(v___x_1051_, v___x_1052_);
if (lean_obj_tag(v___x_1053_) == 0)
{
lean_object* v_a_1054_; lean_object* v___x_1056_; uint8_t v_isShared_1057_; uint8_t v_isSharedCheck_1077_; 
v_a_1054_ = lean_ctor_get(v___x_1053_, 0);
v_isSharedCheck_1077_ = !lean_is_exclusive(v___x_1053_);
if (v_isSharedCheck_1077_ == 0)
{
v___x_1056_ = v___x_1053_;
v_isShared_1057_ = v_isSharedCheck_1077_;
goto v_resetjp_1055_;
}
else
{
lean_inc(v_a_1054_);
lean_dec(v___x_1053_);
v___x_1056_ = lean_box(0);
v_isShared_1057_ = v_isSharedCheck_1077_;
goto v_resetjp_1055_;
}
v_resetjp_1055_:
{
uint32_t v_exitCode_1058_; lean_object* v_stdout_1059_; lean_object* v_stderr_1060_; uint32_t v___x_1061_; uint8_t v___x_1062_; 
v_exitCode_1058_ = lean_ctor_get_uint32(v_a_1054_, sizeof(void*)*2);
v_stdout_1059_ = lean_ctor_get(v_a_1054_, 0);
lean_inc_ref(v_stdout_1059_);
v_stderr_1060_ = lean_ctor_get(v_a_1054_, 1);
v___x_1061_ = 0;
v___x_1062_ = lean_uint32_dec_eq(v_exitCode_1058_, v___x_1061_);
if (v___x_1062_ == 0)
{
uint32_t v___x_1063_; uint8_t v___x_1064_; 
v___x_1063_ = 1;
v___x_1064_ = lean_uint32_dec_eq(v_exitCode_1058_, v___x_1063_);
if (v___x_1064_ == 0)
{
lean_object* v___x_1065_; lean_object* v___x_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; lean_object* v___x_1069_; lean_object* v___x_1070_; lean_object* v___x_1071_; lean_object* v___x_1072_; lean_object* v___x_1073_; lean_object* v___x_1075_; 
lean_inc_ref(v_stderr_1060_);
lean_inc_ref(v_lang_1027_);
lean_dec_ref(v_stdout_1059_);
lean_dec(v_a_1054_);
lean_dec_ref(v_ctx_994_);
v___x_1065_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__9));
v___x_1066_ = lean_string_append(v___x_1065_, v_lang_1027_);
lean_dec_ref(v_lang_1027_);
v___x_1067_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__10));
v___x_1068_ = lean_string_append(v___x_1066_, v___x_1067_);
v___x_1069_ = lean_uint32_to_nat(v_exitCode_1058_);
v___x_1070_ = l_Nat_reprFast(v___x_1069_);
v___x_1071_ = lean_string_append(v___x_1068_, v___x_1070_);
lean_dec_ref(v___x_1070_);
v___x_1072_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_environment(v___x_1071_, v_stderr_1060_);
v___x_1073_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1073_, 0, v___x_1072_);
if (v_isShared_1057_ == 0)
{
lean_ctor_set(v___x_1056_, 0, v___x_1073_);
v___x_1075_ = v___x_1056_;
goto v_reusejp_1074_;
}
else
{
lean_object* v_reuseFailAlloc_1076_; 
v_reuseFailAlloc_1076_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1076_, 0, v___x_1073_);
v___x_1075_ = v_reuseFailAlloc_1076_;
goto v_reusejp_1074_;
}
v_reusejp_1074_:
{
return v___x_1075_;
}
}
else
{
lean_del_object(v___x_1056_);
lean_inc_ref(v_workspace_1028_);
v___y_1007_ = v___x_1025_;
v___y_1008_ = v_a_1054_;
v_stdout_1009_ = v_stdout_1059_;
v___y_1010_ = v_workspace_1028_;
v___y_1011_ = v___x_1022_;
goto v___jp_1006_;
}
}
else
{
lean_del_object(v___x_1056_);
lean_inc_ref(v_workspace_1028_);
v___y_1007_ = v___x_1025_;
v___y_1008_ = v_a_1054_;
v_stdout_1009_ = v_stdout_1059_;
v___y_1010_ = v_workspace_1028_;
v___y_1011_ = v___x_1022_;
goto v___jp_1006_;
}
}
}
else
{
lean_object* v_a_1078_; lean_object* v___x_1080_; uint8_t v_isShared_1081_; uint8_t v_isSharedCheck_1085_; 
lean_dec_ref(v_ctx_994_);
v_a_1078_ = lean_ctor_get(v___x_1053_, 0);
v_isSharedCheck_1085_ = !lean_is_exclusive(v___x_1053_);
if (v_isSharedCheck_1085_ == 0)
{
v___x_1080_ = v___x_1053_;
v_isShared_1081_ = v_isSharedCheck_1085_;
goto v_resetjp_1079_;
}
else
{
lean_inc(v_a_1078_);
lean_dec(v___x_1053_);
v___x_1080_ = lean_box(0);
v_isShared_1081_ = v_isSharedCheck_1085_;
goto v_resetjp_1079_;
}
v_resetjp_1079_:
{
lean_object* v___x_1083_; 
if (v_isShared_1081_ == 0)
{
v___x_1083_ = v___x_1080_;
goto v_reusejp_1082_;
}
else
{
lean_object* v_reuseFailAlloc_1084_; 
v_reuseFailAlloc_1084_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1084_, 0, v_a_1078_);
v___x_1083_ = v_reuseFailAlloc_1084_;
goto v_reusejp_1082_;
}
v_reusejp_1082_:
{
return v___x_1083_;
}
}
}
}
else
{
lean_object* v___x_1086_; lean_object* v___x_1087_; 
lean_dec_ref(v_modules_1023_);
lean_dec_ref(v_ctx_994_);
v___x_1086_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___closed__11));
v___x_1087_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1087_, 0, v___x_1086_);
return v___x_1087_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge___boxed(lean_object* v_backend_1099_, lean_object* v_ctx_1100_, lean_object* v_scan_1101_, lean_object* v_a_1102_){
_start:
{
lean_object* v_res_1103_; 
v_res_1103_ = lp_leanfran_x2dcpp_Leanfran_Embed_Theorems_judge(v_backend_1099_, v_ctx_1100_, v_scan_1101_);
lean_dec_ref(v_scan_1101_);
lean_dec_ref(v_backend_1099_);
return v_res_1103_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Verify(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Theorems(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Verify(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
