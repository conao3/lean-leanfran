// Lean compiler output
// Module: Leanfran.Embed.Manifest
// Imports: public import Init public meta import Init public import Leanfran.Embed.Project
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
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr4(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValD(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(lean_object*, lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t l_Array_isEqvAux___at___00Lean_Parser_instBEqParserCacheKey_beq_spec__1___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_sha256(lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_early_spec__0(lean_object*, lean_object*, size_t, size_t);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(lean_object*);
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* l_Lean_Array_fromJson_x3f(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_getObjValAs_x3f___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_inScope(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Scan_late(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Lean_Lsp_instToJsonPosition_toJson_spec__0(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "leanfran.manifest.json"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "leanfran-manifest"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__1_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__2_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 0, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__2_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__2_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__2_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "source"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "hash"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "files"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "support"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___lam__0(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getStr_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Array_fromJson_x3f, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___lam__0, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__1_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__2_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "compiler"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "Leanfran"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Embed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "Manifest"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "Section"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__1_value),LEAN_SCALAR_PTR_LITERAL(174, 29, 34, 195, 177, 79, 227, 246)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__2_value),LEAN_SCALAR_PTR_LITERAL(16, 118, 212, 221, 140, 131, 85, 102)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_2 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_1),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__3_value),LEAN_SCALAR_PTR_LITERAL(188, 133, 230, 99, 65, 170, 46, 233)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value_aux_2),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__4_value),LEAN_SCALAR_PTR_LITERAL(89, 146, 119, 244, 174, 234, 101, 79)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__7_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0_value),LEAN_SCALAR_PTR_LITERAL(25, 100, 103, 244, 164, 70, 204, 201)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "require"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14_value),LEAN_SCALAR_PTR_LITERAL(133, 47, 13, 250, 185, 150, 86, 12)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__15_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "inputs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19_value),LEAN_SCALAR_PTR_LITERAL(229, 2, 66, 31, 214, 244, 224, 60)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__20_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "blocks"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24_value),LEAN_SCALAR_PTR_LITERAL(87, 41, 126, 147, 98, 153, 87, 32)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__25_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3_value),LEAN_SCALAR_PTR_LITERAL(149, 221, 11, 85, 249, 247, 188, 198)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__29 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__29_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0(lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 0, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedSection_default___closed__1_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedManifest_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedManifest = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "invalid manifest in "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_sectionDoc(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___at___00Leanfran_Embed_Manifest_render_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___lam__0(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_sectionDoc, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___lam__0, .m_arity = 2, .m_num_fixed = 1, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Manifest_recordedHash_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3(lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "status"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "changed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "file"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "removed"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "missing"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "stale"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8(lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4___boxed(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName(void){
_start:
{
lean_object* v___x_8_; lean_object* v_name_9_; 
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile));
v_name_9_ = lean_ctor_get(v___x_8_, 0);
lean_inc_ref(v_name_9_);
return v_name_9_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq(lean_object* v_x_18_, lean_object* v_x_19_){
_start:
{
lean_object* v_name_20_; lean_object* v_source_21_; lean_object* v_hash_22_; lean_object* v_support_23_; lean_object* v_files_24_; lean_object* v_name_25_; lean_object* v_source_26_; lean_object* v_hash_27_; lean_object* v_support_28_; lean_object* v_files_29_; uint8_t v___x_30_; 
v_name_20_ = lean_ctor_get(v_x_18_, 0);
v_source_21_ = lean_ctor_get(v_x_18_, 1);
v_hash_22_ = lean_ctor_get(v_x_18_, 2);
v_support_23_ = lean_ctor_get(v_x_18_, 3);
v_files_24_ = lean_ctor_get(v_x_18_, 4);
v_name_25_ = lean_ctor_get(v_x_19_, 0);
v_source_26_ = lean_ctor_get(v_x_19_, 1);
v_hash_27_ = lean_ctor_get(v_x_19_, 2);
v_support_28_ = lean_ctor_get(v_x_19_, 3);
v_files_29_ = lean_ctor_get(v_x_19_, 4);
v___x_30_ = lean_string_dec_eq(v_name_20_, v_name_25_);
if (v___x_30_ == 0)
{
return v___x_30_;
}
else
{
uint8_t v___x_31_; 
v___x_31_ = lean_string_dec_eq(v_source_21_, v_source_26_);
if (v___x_31_ == 0)
{
return v___x_31_;
}
else
{
uint8_t v___x_32_; 
v___x_32_ = lean_string_dec_eq(v_hash_22_, v_hash_27_);
if (v___x_32_ == 0)
{
return v___x_32_;
}
else
{
uint8_t v___x_33_; 
v___x_33_ = lean_string_dec_eq(v_support_23_, v_support_28_);
if (v___x_33_ == 0)
{
return v___x_33_;
}
else
{
lean_object* v___x_34_; lean_object* v___x_35_; uint8_t v___x_36_; 
v___x_34_ = lean_array_get_size(v_files_24_);
v___x_35_ = lean_array_get_size(v_files_29_);
v___x_36_ = lean_nat_dec_eq(v___x_34_, v___x_35_);
if (v___x_36_ == 0)
{
return v___x_36_;
}
else
{
uint8_t v___x_37_; 
v___x_37_ = l_Array_isEqvAux___at___00Lean_Parser_instBEqParserCacheKey_beq_spec__1___redArg(v_files_24_, v_files_29_, v___x_34_);
return v___x_37_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq___boxed(lean_object* v_x_38_, lean_object* v_x_39_){
_start:
{
uint8_t v_res_40_; lean_object* v_r_41_; 
v_res_40_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq(v_x_38_, v_x_39_);
lean_dec_ref(v_x_39_);
lean_dec_ref(v_x_38_);
v_r_41_ = lean_box(v_res_40_);
return v_r_41_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc(lean_object* v_b_49_){
_start:
{
lean_object* v_name_50_; lean_object* v_source_51_; lean_object* v_hash_52_; lean_object* v_support_53_; lean_object* v_files_54_; lean_object* v___x_55_; lean_object* v___x_56_; lean_object* v___x_57_; lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___y_72_; lean_object* v___x_81_; lean_object* v___x_82_; uint8_t v___x_83_; 
v_name_50_ = lean_ctor_get(v_b_49_, 0);
lean_inc_ref(v_name_50_);
v_source_51_ = lean_ctor_get(v_b_49_, 1);
lean_inc_ref(v_source_51_);
v_hash_52_ = lean_ctor_get(v_b_49_, 2);
lean_inc_ref(v_hash_52_);
v_support_53_ = lean_ctor_get(v_b_49_, 3);
lean_inc_ref(v_support_53_);
v_files_54_ = lean_ctor_get(v_b_49_, 4);
lean_inc_ref(v_files_54_);
lean_dec_ref(v_b_49_);
v___x_55_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0));
v___x_56_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_56_, 0, v_name_50_);
v___x_57_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_57_, 0, v___x_56_);
v___x_58_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_58_, 0, v___x_55_);
lean_ctor_set(v___x_58_, 1, v___x_57_);
v___x_59_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1));
v___x_60_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_60_, 0, v_source_51_);
v___x_61_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_61_, 0, v___x_60_);
v___x_62_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_62_, 0, v___x_59_);
lean_ctor_set(v___x_62_, 1, v___x_61_);
v___x_63_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2));
v___x_64_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_64_, 0, v_hash_52_);
v___x_65_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_65_, 0, v___x_64_);
v___x_66_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_66_, 0, v___x_63_);
lean_ctor_set(v___x_66_, 1, v___x_65_);
v___x_67_ = lean_box(0);
v___x_68_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_68_, 0, v___x_66_);
lean_ctor_set(v___x_68_, 1, v___x_67_);
v___x_69_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_69_, 0, v___x_62_);
lean_ctor_set(v___x_69_, 1, v___x_68_);
v___x_70_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_70_, 0, v___x_58_);
lean_ctor_set(v___x_70_, 1, v___x_69_);
v___x_81_ = lean_string_utf8_byte_size(v_support_53_);
v___x_82_ = lean_unsigned_to_nat(0u);
v___x_83_ = lean_nat_dec_eq(v___x_81_, v___x_82_);
if (v___x_83_ == 0)
{
lean_object* v___x_84_; lean_object* v___x_85_; lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; 
v___x_84_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4));
v___x_85_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_85_, 0, v_support_53_);
v___x_86_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_86_, 0, v___x_85_);
v___x_87_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_87_, 0, v___x_84_);
lean_ctor_set(v___x_87_, 1, v___x_86_);
v___x_88_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_88_, 0, v___x_87_);
lean_ctor_set(v___x_88_, 1, v___x_67_);
v___y_72_ = v___x_88_;
goto v___jp_71_;
}
else
{
lean_dec_ref(v_support_53_);
v___y_72_ = v___x_67_;
goto v___jp_71_;
}
v___jp_71_:
{
lean_object* v___x_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; lean_object* v___x_78_; lean_object* v___x_79_; lean_object* v___x_80_; 
v___x_73_ = l_List_appendTR___redArg(v___x_70_, v___y_72_);
v___x_74_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
v___x_75_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_files_54_);
v___x_76_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_76_, 0, v___x_75_);
v___x_77_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_77_, 0, v___x_74_);
lean_ctor_set(v___x_77_, 1, v___x_76_);
v___x_78_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_78_, 0, v___x_77_);
lean_ctor_set(v___x_78_, 1, v___x_67_);
v___x_79_ = l_List_appendTR___redArg(v___x_73_, v___x_78_);
v___x_80_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_80_, 0, v___x_79_);
return v___x_80_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockEntry___lam__0(lean_object* v_b_89_){
_start:
{
lean_object* v___x_90_; lean_object* v___x_91_; 
v___x_90_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc(v_b_89_);
v___x_91_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v___x_90_);
return v___x_91_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonBlockEntry___lam__0(lean_object* v___x_94_, lean_object* v___x_95_, lean_object* v_j_96_){
_start:
{
lean_object* v___x_97_; lean_object* v___x_98_; 
v___x_97_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0));
lean_inc_ref(v___x_94_);
lean_inc(v_j_96_);
v___x_98_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_96_, v___x_94_, v___x_97_);
if (lean_obj_tag(v___x_98_) == 0)
{
lean_object* v_a_99_; lean_object* v___x_101_; uint8_t v_isShared_102_; uint8_t v_isSharedCheck_106_; 
lean_dec(v_j_96_);
lean_dec_ref(v___x_95_);
lean_dec_ref(v___x_94_);
v_a_99_ = lean_ctor_get(v___x_98_, 0);
v_isSharedCheck_106_ = !lean_is_exclusive(v___x_98_);
if (v_isSharedCheck_106_ == 0)
{
v___x_101_ = v___x_98_;
v_isShared_102_ = v_isSharedCheck_106_;
goto v_resetjp_100_;
}
else
{
lean_inc(v_a_99_);
lean_dec(v___x_98_);
v___x_101_ = lean_box(0);
v_isShared_102_ = v_isSharedCheck_106_;
goto v_resetjp_100_;
}
v_resetjp_100_:
{
lean_object* v___x_104_; 
if (v_isShared_102_ == 0)
{
v___x_104_ = v___x_101_;
goto v_reusejp_103_;
}
else
{
lean_object* v_reuseFailAlloc_105_; 
v_reuseFailAlloc_105_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_105_, 0, v_a_99_);
v___x_104_ = v_reuseFailAlloc_105_;
goto v_reusejp_103_;
}
v_reusejp_103_:
{
return v___x_104_;
}
}
}
else
{
lean_object* v_a_107_; lean_object* v___x_108_; lean_object* v___x_109_; 
v_a_107_ = lean_ctor_get(v___x_98_, 0);
lean_inc(v_a_107_);
lean_dec_ref_known(v___x_98_, 1);
v___x_108_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1));
lean_inc_ref(v___x_94_);
lean_inc(v_j_96_);
v___x_109_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_96_, v___x_94_, v___x_108_);
if (lean_obj_tag(v___x_109_) == 0)
{
lean_object* v_a_110_; lean_object* v___x_112_; uint8_t v_isShared_113_; uint8_t v_isSharedCheck_117_; 
lean_dec(v_a_107_);
lean_dec(v_j_96_);
lean_dec_ref(v___x_95_);
lean_dec_ref(v___x_94_);
v_a_110_ = lean_ctor_get(v___x_109_, 0);
v_isSharedCheck_117_ = !lean_is_exclusive(v___x_109_);
if (v_isSharedCheck_117_ == 0)
{
v___x_112_ = v___x_109_;
v_isShared_113_ = v_isSharedCheck_117_;
goto v_resetjp_111_;
}
else
{
lean_inc(v_a_110_);
lean_dec(v___x_109_);
v___x_112_ = lean_box(0);
v_isShared_113_ = v_isSharedCheck_117_;
goto v_resetjp_111_;
}
v_resetjp_111_:
{
lean_object* v___x_115_; 
if (v_isShared_113_ == 0)
{
v___x_115_ = v___x_112_;
goto v_reusejp_114_;
}
else
{
lean_object* v_reuseFailAlloc_116_; 
v_reuseFailAlloc_116_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_116_, 0, v_a_110_);
v___x_115_ = v_reuseFailAlloc_116_;
goto v_reusejp_114_;
}
v_reusejp_114_:
{
return v___x_115_;
}
}
}
else
{
lean_object* v_a_118_; lean_object* v___x_119_; lean_object* v___x_120_; 
v_a_118_ = lean_ctor_get(v___x_109_, 0);
lean_inc(v_a_118_);
lean_dec_ref_known(v___x_109_, 1);
v___x_119_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2));
lean_inc_ref(v___x_94_);
lean_inc(v_j_96_);
v___x_120_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_96_, v___x_94_, v___x_119_);
if (lean_obj_tag(v___x_120_) == 0)
{
lean_object* v_a_121_; lean_object* v___x_123_; uint8_t v_isShared_124_; uint8_t v_isSharedCheck_128_; 
lean_dec(v_a_118_);
lean_dec(v_a_107_);
lean_dec(v_j_96_);
lean_dec_ref(v___x_95_);
lean_dec_ref(v___x_94_);
v_a_121_ = lean_ctor_get(v___x_120_, 0);
v_isSharedCheck_128_ = !lean_is_exclusive(v___x_120_);
if (v_isSharedCheck_128_ == 0)
{
v___x_123_ = v___x_120_;
v_isShared_124_ = v_isSharedCheck_128_;
goto v_resetjp_122_;
}
else
{
lean_inc(v_a_121_);
lean_dec(v___x_120_);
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
v_reuseFailAlloc_127_ = lean_alloc_ctor(0, 1, 0);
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
else
{
lean_object* v_a_129_; lean_object* v___x_130_; lean_object* v___x_131_; 
v_a_129_ = lean_ctor_get(v___x_120_, 0);
lean_inc(v_a_129_);
lean_dec_ref_known(v___x_120_, 1);
v___x_130_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
lean_inc(v_j_96_);
v___x_131_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_96_, v___x_95_, v___x_130_);
if (lean_obj_tag(v___x_131_) == 0)
{
lean_object* v_a_132_; lean_object* v___x_134_; uint8_t v_isShared_135_; uint8_t v_isSharedCheck_139_; 
lean_dec(v_a_129_);
lean_dec(v_a_118_);
lean_dec(v_a_107_);
lean_dec(v_j_96_);
lean_dec_ref(v___x_94_);
v_a_132_ = lean_ctor_get(v___x_131_, 0);
v_isSharedCheck_139_ = !lean_is_exclusive(v___x_131_);
if (v_isSharedCheck_139_ == 0)
{
v___x_134_ = v___x_131_;
v_isShared_135_ = v_isSharedCheck_139_;
goto v_resetjp_133_;
}
else
{
lean_inc(v_a_132_);
lean_dec(v___x_131_);
v___x_134_ = lean_box(0);
v_isShared_135_ = v_isSharedCheck_139_;
goto v_resetjp_133_;
}
v_resetjp_133_:
{
lean_object* v___x_137_; 
if (v_isShared_135_ == 0)
{
v___x_137_ = v___x_134_;
goto v_reusejp_136_;
}
else
{
lean_object* v_reuseFailAlloc_138_; 
v_reuseFailAlloc_138_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_138_, 0, v_a_132_);
v___x_137_ = v_reuseFailAlloc_138_;
goto v_reusejp_136_;
}
v_reusejp_136_:
{
return v___x_137_;
}
}
}
else
{
lean_object* v_a_140_; lean_object* v___x_142_; uint8_t v_isShared_143_; uint8_t v_isSharedCheck_154_; 
v_a_140_ = lean_ctor_get(v___x_131_, 0);
v_isSharedCheck_154_ = !lean_is_exclusive(v___x_131_);
if (v_isSharedCheck_154_ == 0)
{
v___x_142_ = v___x_131_;
v_isShared_143_ = v_isSharedCheck_154_;
goto v_resetjp_141_;
}
else
{
lean_inc(v_a_140_);
lean_dec(v___x_131_);
v___x_142_ = lean_box(0);
v_isShared_143_ = v_isSharedCheck_154_;
goto v_resetjp_141_;
}
v_resetjp_141_:
{
lean_object* v___y_145_; lean_object* v___x_150_; lean_object* v___x_151_; 
v___x_150_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4));
v___x_151_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_96_, v___x_94_, v___x_150_);
if (lean_obj_tag(v___x_151_) == 0)
{
lean_object* v___x_152_; 
lean_dec_ref_known(v___x_151_, 1);
v___x_152_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0));
v___y_145_ = v___x_152_;
goto v___jp_144_;
}
else
{
lean_object* v_a_153_; 
v_a_153_ = lean_ctor_get(v___x_151_, 0);
lean_inc(v_a_153_);
lean_dec_ref_known(v___x_151_, 1);
v___y_145_ = v_a_153_;
goto v___jp_144_;
}
v___jp_144_:
{
lean_object* v___x_146_; lean_object* v___x_148_; 
v___x_146_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_146_, 0, v_a_107_);
lean_ctor_set(v___x_146_, 1, v_a_118_);
lean_ctor_set(v___x_146_, 2, v_a_129_);
lean_ctor_set(v___x_146_, 3, v___y_145_);
lean_ctor_set(v___x_146_, 4, v_a_140_);
if (v_isShared_143_ == 0)
{
lean_ctor_set(v___x_142_, 0, v___x_146_);
v___x_148_ = v___x_142_;
goto v_reusejp_147_;
}
else
{
lean_object* v_reuseFailAlloc_149_; 
v_reuseFailAlloc_149_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_149_, 0, v___x_146_);
v___x_148_ = v_reuseFailAlloc_149_;
goto v_reusejp_147_;
}
v_reusejp_147_:
{
return v___x_148_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4(size_t v_sz_162_, size_t v_i_163_, lean_object* v_bs_164_){
_start:
{
uint8_t v___x_165_; 
v___x_165_ = lean_usize_dec_lt(v_i_163_, v_sz_162_);
if (v___x_165_ == 0)
{
lean_object* v___x_166_; 
v___x_166_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_166_, 0, v_bs_164_);
return v___x_166_;
}
else
{
lean_object* v_v_167_; lean_object* v___x_168_; lean_object* v___x_169_; 
v_v_167_ = lean_array_uget(v_bs_164_, v_i_163_);
v___x_168_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0));
lean_inc(v_v_167_);
v___x_169_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_v_167_, v___x_168_);
if (lean_obj_tag(v___x_169_) == 0)
{
lean_object* v_a_170_; lean_object* v___x_172_; uint8_t v_isShared_173_; uint8_t v_isSharedCheck_177_; 
lean_dec(v_v_167_);
lean_dec_ref(v_bs_164_);
v_a_170_ = lean_ctor_get(v___x_169_, 0);
v_isSharedCheck_177_ = !lean_is_exclusive(v___x_169_);
if (v_isSharedCheck_177_ == 0)
{
v___x_172_ = v___x_169_;
v_isShared_173_ = v_isSharedCheck_177_;
goto v_resetjp_171_;
}
else
{
lean_inc(v_a_170_);
lean_dec(v___x_169_);
v___x_172_ = lean_box(0);
v_isShared_173_ = v_isSharedCheck_177_;
goto v_resetjp_171_;
}
v_resetjp_171_:
{
lean_object* v___x_175_; 
if (v_isShared_173_ == 0)
{
v___x_175_ = v___x_172_;
goto v_reusejp_174_;
}
else
{
lean_object* v_reuseFailAlloc_176_; 
v_reuseFailAlloc_176_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_176_, 0, v_a_170_);
v___x_175_ = v_reuseFailAlloc_176_;
goto v_reusejp_174_;
}
v_reusejp_174_:
{
return v___x_175_;
}
}
}
else
{
lean_object* v_a_178_; lean_object* v___x_179_; lean_object* v___x_180_; 
v_a_178_ = lean_ctor_get(v___x_169_, 0);
lean_inc(v_a_178_);
lean_dec_ref_known(v___x_169_, 1);
v___x_179_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__1));
lean_inc(v_v_167_);
v___x_180_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_v_167_, v___x_179_);
if (lean_obj_tag(v___x_180_) == 0)
{
lean_object* v_a_181_; lean_object* v___x_183_; uint8_t v_isShared_184_; uint8_t v_isSharedCheck_188_; 
lean_dec(v_a_178_);
lean_dec(v_v_167_);
lean_dec_ref(v_bs_164_);
v_a_181_ = lean_ctor_get(v___x_180_, 0);
v_isSharedCheck_188_ = !lean_is_exclusive(v___x_180_);
if (v_isSharedCheck_188_ == 0)
{
v___x_183_ = v___x_180_;
v_isShared_184_ = v_isSharedCheck_188_;
goto v_resetjp_182_;
}
else
{
lean_inc(v_a_181_);
lean_dec(v___x_180_);
v___x_183_ = lean_box(0);
v_isShared_184_ = v_isSharedCheck_188_;
goto v_resetjp_182_;
}
v_resetjp_182_:
{
lean_object* v___x_186_; 
if (v_isShared_184_ == 0)
{
v___x_186_ = v___x_183_;
goto v_reusejp_185_;
}
else
{
lean_object* v_reuseFailAlloc_187_; 
v_reuseFailAlloc_187_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_187_, 0, v_a_181_);
v___x_186_ = v_reuseFailAlloc_187_;
goto v_reusejp_185_;
}
v_reusejp_185_:
{
return v___x_186_;
}
}
}
else
{
lean_object* v_a_189_; lean_object* v___x_190_; lean_object* v___x_191_; 
v_a_189_ = lean_ctor_get(v___x_180_, 0);
lean_inc(v_a_189_);
lean_dec_ref_known(v___x_180_, 1);
v___x_190_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__2));
lean_inc(v_v_167_);
v___x_191_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_v_167_, v___x_190_);
if (lean_obj_tag(v___x_191_) == 0)
{
lean_object* v_a_192_; lean_object* v___x_194_; uint8_t v_isShared_195_; uint8_t v_isSharedCheck_199_; 
lean_dec(v_a_189_);
lean_dec(v_a_178_);
lean_dec(v_v_167_);
lean_dec_ref(v_bs_164_);
v_a_192_ = lean_ctor_get(v___x_191_, 0);
v_isSharedCheck_199_ = !lean_is_exclusive(v___x_191_);
if (v_isSharedCheck_199_ == 0)
{
v___x_194_ = v___x_191_;
v_isShared_195_ = v_isSharedCheck_199_;
goto v_resetjp_193_;
}
else
{
lean_inc(v_a_192_);
lean_dec(v___x_191_);
v___x_194_ = lean_box(0);
v_isShared_195_ = v_isSharedCheck_199_;
goto v_resetjp_193_;
}
v_resetjp_193_:
{
lean_object* v___x_197_; 
if (v_isShared_195_ == 0)
{
v___x_197_ = v___x_194_;
goto v_reusejp_196_;
}
else
{
lean_object* v_reuseFailAlloc_198_; 
v_reuseFailAlloc_198_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_198_, 0, v_a_192_);
v___x_197_ = v_reuseFailAlloc_198_;
goto v_reusejp_196_;
}
v_reusejp_196_:
{
return v___x_197_;
}
}
}
else
{
lean_object* v_a_200_; lean_object* v___x_201_; lean_object* v___x_202_; 
v_a_200_ = lean_ctor_get(v___x_191_, 0);
lean_inc(v_a_200_);
lean_dec_ref_known(v___x_191_, 1);
v___x_201_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
lean_inc(v_v_167_);
v___x_202_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_v_167_, v___x_201_);
if (lean_obj_tag(v___x_202_) == 0)
{
lean_object* v_a_203_; lean_object* v___x_205_; uint8_t v_isShared_206_; uint8_t v_isSharedCheck_210_; 
lean_dec(v_a_200_);
lean_dec(v_a_189_);
lean_dec(v_a_178_);
lean_dec(v_v_167_);
lean_dec_ref(v_bs_164_);
v_a_203_ = lean_ctor_get(v___x_202_, 0);
v_isSharedCheck_210_ = !lean_is_exclusive(v___x_202_);
if (v_isSharedCheck_210_ == 0)
{
v___x_205_ = v___x_202_;
v_isShared_206_ = v_isSharedCheck_210_;
goto v_resetjp_204_;
}
else
{
lean_inc(v_a_203_);
lean_dec(v___x_202_);
v___x_205_ = lean_box(0);
v_isShared_206_ = v_isSharedCheck_210_;
goto v_resetjp_204_;
}
v_resetjp_204_:
{
lean_object* v___x_208_; 
if (v_isShared_206_ == 0)
{
v___x_208_ = v___x_205_;
goto v_reusejp_207_;
}
else
{
lean_object* v_reuseFailAlloc_209_; 
v_reuseFailAlloc_209_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_209_, 0, v_a_203_);
v___x_208_ = v_reuseFailAlloc_209_;
goto v_reusejp_207_;
}
v_reusejp_207_:
{
return v___x_208_;
}
}
}
else
{
lean_object* v_a_211_; lean_object* v___x_212_; lean_object* v_bs_x27_213_; lean_object* v___y_215_; lean_object* v___x_221_; lean_object* v___x_222_; 
v_a_211_ = lean_ctor_get(v___x_202_, 0);
lean_inc(v_a_211_);
lean_dec_ref_known(v___x_202_, 1);
v___x_212_ = lean_unsigned_to_nat(0u);
v_bs_x27_213_ = lean_array_uset(v_bs_164_, v_i_163_, v___x_212_);
v___x_221_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__4));
v___x_222_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_v_167_, v___x_221_);
if (lean_obj_tag(v___x_222_) == 0)
{
lean_object* v___x_223_; 
lean_dec_ref_known(v___x_222_, 1);
v___x_223_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__0));
v___y_215_ = v___x_223_;
goto v___jp_214_;
}
else
{
lean_object* v_a_224_; 
v_a_224_ = lean_ctor_get(v___x_222_, 0);
lean_inc(v_a_224_);
lean_dec_ref_known(v___x_222_, 1);
v___y_215_ = v_a_224_;
goto v___jp_214_;
}
v___jp_214_:
{
lean_object* v___x_216_; size_t v___x_217_; size_t v___x_218_; lean_object* v___x_219_; 
v___x_216_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_216_, 0, v_a_178_);
lean_ctor_set(v___x_216_, 1, v_a_189_);
lean_ctor_set(v___x_216_, 2, v_a_200_);
lean_ctor_set(v___x_216_, 3, v___y_215_);
lean_ctor_set(v___x_216_, 4, v_a_211_);
v___x_217_ = ((size_t)1ULL);
v___x_218_ = lean_usize_add(v_i_163_, v___x_217_);
v___x_219_ = lean_array_uset(v_bs_x27_213_, v_i_163_, v___x_216_);
v_i_163_ = v___x_218_;
v_bs_164_ = v___x_219_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4___boxed(lean_object* v_sz_225_, lean_object* v_i_226_, lean_object* v_bs_227_){
_start:
{
size_t v_sz_boxed_228_; size_t v_i_boxed_229_; lean_object* v_res_230_; 
v_sz_boxed_228_ = lean_unbox_usize(v_sz_225_);
lean_dec(v_sz_225_);
v_i_boxed_229_ = lean_unbox_usize(v_i_226_);
lean_dec(v_i_226_);
v_res_230_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4(v_sz_boxed_228_, v_i_boxed_229_, v_bs_227_);
return v_res_230_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2(lean_object* v_x_233_){
_start:
{
if (lean_obj_tag(v_x_233_) == 4)
{
lean_object* v_elems_234_; size_t v_sz_235_; size_t v___x_236_; lean_object* v___x_237_; 
v_elems_234_ = lean_ctor_get(v_x_233_, 0);
lean_inc_ref(v_elems_234_);
lean_dec_ref_known(v_x_233_, 1);
v_sz_235_ = lean_array_size(v_elems_234_);
v___x_236_ = ((size_t)0ULL);
v___x_237_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2_spec__4(v_sz_235_, v___x_236_, v_elems_234_);
return v___x_237_;
}
else
{
lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; lean_object* v___x_244_; 
v___x_238_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__0));
v___x_239_ = lean_unsigned_to_nat(80u);
v___x_240_ = l_Lean_Json_pretty(v_x_233_, v___x_239_);
v___x_241_ = lean_string_append(v___x_238_, v___x_240_);
lean_dec_ref(v___x_240_);
v___x_242_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__1));
v___x_243_ = lean_string_append(v___x_241_, v___x_242_);
v___x_244_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_244_, 0, v___x_243_);
return v___x_244_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1(lean_object* v_j_245_, lean_object* v_k_246_){
_start:
{
lean_object* v___x_247_; lean_object* v___x_248_; 
v___x_247_ = l_Lean_Json_getObjValD(v_j_245_, v_k_246_);
v___x_248_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2(v___x_247_);
return v___x_248_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1___boxed(lean_object* v_j_249_, lean_object* v_k_250_){
_start:
{
lean_object* v_res_251_; 
v_res_251_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1(v_j_249_, v_k_250_);
lean_dec_ref(v_k_250_);
return v_res_251_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1(size_t v_sz_252_, size_t v_i_253_, lean_object* v_bs_254_){
_start:
{
uint8_t v___x_255_; 
v___x_255_ = lean_usize_dec_lt(v_i_253_, v_sz_252_);
if (v___x_255_ == 0)
{
lean_object* v___x_256_; 
v___x_256_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_256_, 0, v_bs_254_);
return v___x_256_;
}
else
{
lean_object* v_v_257_; lean_object* v___x_258_; lean_object* v_bs_x27_259_; size_t v___x_260_; size_t v___x_261_; lean_object* v___x_262_; 
v_v_257_ = lean_array_uget(v_bs_254_, v_i_253_);
v___x_258_ = lean_unsigned_to_nat(0u);
v_bs_x27_259_ = lean_array_uset(v_bs_254_, v_i_253_, v___x_258_);
v___x_260_ = ((size_t)1ULL);
v___x_261_ = lean_usize_add(v_i_253_, v___x_260_);
v___x_262_ = lean_array_uset(v_bs_x27_259_, v_i_253_, v_v_257_);
v_i_253_ = v___x_261_;
v_bs_254_ = v___x_262_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1___boxed(lean_object* v_sz_264_, lean_object* v_i_265_, lean_object* v_bs_266_){
_start:
{
size_t v_sz_boxed_267_; size_t v_i_boxed_268_; lean_object* v_res_269_; 
v_sz_boxed_267_ = lean_unbox_usize(v_sz_264_);
lean_dec(v_sz_264_);
v_i_boxed_268_ = lean_unbox_usize(v_i_265_);
lean_dec(v_i_265_);
v_res_269_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1(v_sz_boxed_267_, v_i_boxed_268_, v_bs_266_);
return v_res_269_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0(lean_object* v_x_270_){
_start:
{
if (lean_obj_tag(v_x_270_) == 4)
{
lean_object* v_elems_271_; size_t v_sz_272_; size_t v___x_273_; lean_object* v___x_274_; 
v_elems_271_ = lean_ctor_get(v_x_270_, 0);
lean_inc_ref(v_elems_271_);
lean_dec_ref_known(v_x_270_, 1);
v_sz_272_ = lean_array_size(v_elems_271_);
v___x_273_ = ((size_t)0ULL);
v___x_274_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0_spec__1(v_sz_272_, v___x_273_, v_elems_271_);
return v___x_274_;
}
else
{
lean_object* v___x_275_; lean_object* v___x_276_; lean_object* v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; lean_object* v___x_280_; lean_object* v___x_281_; 
v___x_275_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__0));
v___x_276_ = lean_unsigned_to_nat(80u);
v___x_277_ = l_Lean_Json_pretty(v_x_270_, v___x_276_);
v___x_278_ = lean_string_append(v___x_275_, v___x_277_);
lean_dec_ref(v___x_277_);
v___x_279_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1_spec__2___closed__1));
v___x_280_ = lean_string_append(v___x_278_, v___x_279_);
v___x_281_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_281_, 0, v___x_280_);
return v___x_281_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0(lean_object* v_j_282_, lean_object* v_k_283_){
_start:
{
lean_object* v___x_284_; lean_object* v___x_285_; 
v___x_284_ = l_Lean_Json_getObjValD(v_j_282_, v_k_283_);
v___x_285_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0_spec__0(v___x_284_);
return v___x_285_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0___boxed(lean_object* v_j_286_, lean_object* v_k_287_){
_start:
{
lean_object* v_res_288_; 
v_res_288_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0(v_j_286_, v_k_287_);
lean_dec_ref(v_k_287_);
return v_res_288_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6(void){
_start:
{
uint8_t v___x_299_; lean_object* v___x_300_; lean_object* v___x_301_; 
v___x_299_ = 1;
v___x_300_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__5));
v___x_301_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_300_, v___x_299_);
return v___x_301_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8(void){
_start:
{
lean_object* v___x_303_; lean_object* v___x_304_; lean_object* v___x_305_; 
v___x_303_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__7));
v___x_304_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__6);
v___x_305_ = lean_string_append(v___x_304_, v___x_303_);
return v___x_305_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10(void){
_start:
{
uint8_t v___x_308_; lean_object* v___x_309_; lean_object* v___x_310_; 
v___x_308_ = 1;
v___x_309_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__9));
v___x_310_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_309_, v___x_308_);
return v___x_310_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11(void){
_start:
{
lean_object* v___x_311_; lean_object* v___x_312_; lean_object* v___x_313_; 
v___x_311_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__10);
v___x_312_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8);
v___x_313_ = lean_string_append(v___x_312_, v___x_311_);
return v___x_313_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13(void){
_start:
{
lean_object* v___x_315_; lean_object* v___x_316_; lean_object* v___x_317_; 
v___x_315_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_316_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__11);
v___x_317_ = lean_string_append(v___x_316_, v___x_315_);
return v___x_317_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16(void){
_start:
{
uint8_t v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; 
v___x_321_ = 1;
v___x_322_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__15));
v___x_323_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_322_, v___x_321_);
return v___x_323_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17(void){
_start:
{
lean_object* v___x_324_; lean_object* v___x_325_; lean_object* v___x_326_; 
v___x_324_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__16);
v___x_325_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8);
v___x_326_ = lean_string_append(v___x_325_, v___x_324_);
return v___x_326_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18(void){
_start:
{
lean_object* v___x_327_; lean_object* v___x_328_; lean_object* v___x_329_; 
v___x_327_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_328_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__17);
v___x_329_ = lean_string_append(v___x_328_, v___x_327_);
return v___x_329_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21(void){
_start:
{
uint8_t v___x_333_; lean_object* v___x_334_; lean_object* v___x_335_; 
v___x_333_ = 1;
v___x_334_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__20));
v___x_335_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_334_, v___x_333_);
return v___x_335_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22(void){
_start:
{
lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; 
v___x_336_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__21);
v___x_337_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8);
v___x_338_ = lean_string_append(v___x_337_, v___x_336_);
return v___x_338_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23(void){
_start:
{
lean_object* v___x_339_; lean_object* v___x_340_; lean_object* v___x_341_; 
v___x_339_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_340_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__22);
v___x_341_ = lean_string_append(v___x_340_, v___x_339_);
return v___x_341_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26(void){
_start:
{
uint8_t v___x_345_; lean_object* v___x_346_; lean_object* v___x_347_; 
v___x_345_ = 1;
v___x_346_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__25));
v___x_347_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_346_, v___x_345_);
return v___x_347_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27(void){
_start:
{
lean_object* v___x_348_; lean_object* v___x_349_; lean_object* v___x_350_; 
v___x_348_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__26);
v___x_349_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8);
v___x_350_ = lean_string_append(v___x_349_, v___x_348_);
return v___x_350_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28(void){
_start:
{
lean_object* v___x_351_; lean_object* v___x_352_; lean_object* v___x_353_; 
v___x_351_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_352_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__27);
v___x_353_ = lean_string_append(v___x_352_, v___x_351_);
return v___x_353_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30(void){
_start:
{
uint8_t v___x_356_; lean_object* v___x_357_; lean_object* v___x_358_; 
v___x_356_ = 1;
v___x_357_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__29));
v___x_358_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_357_, v___x_356_);
return v___x_358_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31(void){
_start:
{
lean_object* v___x_359_; lean_object* v___x_360_; lean_object* v___x_361_; 
v___x_359_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__30);
v___x_360_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__8);
v___x_361_ = lean_string_append(v___x_360_, v___x_359_);
return v___x_361_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32(void){
_start:
{
lean_object* v___x_362_; lean_object* v___x_363_; lean_object* v___x_364_; 
v___x_362_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_363_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__31);
v___x_364_ = lean_string_append(v___x_363_, v___x_362_);
return v___x_364_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson(lean_object* v_json_365_){
_start:
{
lean_object* v___x_366_; lean_object* v___x_367_; 
v___x_366_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0));
lean_inc(v_json_365_);
v___x_367_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_json_365_, v___x_366_);
if (lean_obj_tag(v___x_367_) == 0)
{
lean_object* v_a_368_; lean_object* v___x_370_; uint8_t v_isShared_371_; uint8_t v_isSharedCheck_377_; 
lean_dec(v_json_365_);
v_a_368_ = lean_ctor_get(v___x_367_, 0);
v_isSharedCheck_377_ = !lean_is_exclusive(v___x_367_);
if (v_isSharedCheck_377_ == 0)
{
v___x_370_ = v___x_367_;
v_isShared_371_ = v_isSharedCheck_377_;
goto v_resetjp_369_;
}
else
{
lean_inc(v_a_368_);
lean_dec(v___x_367_);
v___x_370_ = lean_box(0);
v_isShared_371_ = v_isSharedCheck_377_;
goto v_resetjp_369_;
}
v_resetjp_369_:
{
lean_object* v___x_372_; lean_object* v___x_373_; lean_object* v___x_375_; 
v___x_372_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__13);
v___x_373_ = lean_string_append(v___x_372_, v_a_368_);
lean_dec(v_a_368_);
if (v_isShared_371_ == 0)
{
lean_ctor_set(v___x_370_, 0, v___x_373_);
v___x_375_ = v___x_370_;
goto v_reusejp_374_;
}
else
{
lean_object* v_reuseFailAlloc_376_; 
v_reuseFailAlloc_376_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_376_, 0, v___x_373_);
v___x_375_ = v_reuseFailAlloc_376_;
goto v_reusejp_374_;
}
v_reusejp_374_:
{
return v___x_375_;
}
}
}
else
{
if (lean_obj_tag(v___x_367_) == 0)
{
lean_object* v_a_378_; lean_object* v___x_380_; uint8_t v_isShared_381_; uint8_t v_isSharedCheck_385_; 
lean_dec(v_json_365_);
v_a_378_ = lean_ctor_get(v___x_367_, 0);
v_isSharedCheck_385_ = !lean_is_exclusive(v___x_367_);
if (v_isSharedCheck_385_ == 0)
{
v___x_380_ = v___x_367_;
v_isShared_381_ = v_isSharedCheck_385_;
goto v_resetjp_379_;
}
else
{
lean_inc(v_a_378_);
lean_dec(v___x_367_);
v___x_380_ = lean_box(0);
v_isShared_381_ = v_isSharedCheck_385_;
goto v_resetjp_379_;
}
v_resetjp_379_:
{
lean_object* v___x_383_; 
if (v_isShared_381_ == 0)
{
lean_ctor_set_tag(v___x_380_, 0);
v___x_383_ = v___x_380_;
goto v_reusejp_382_;
}
else
{
lean_object* v_reuseFailAlloc_384_; 
v_reuseFailAlloc_384_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_384_, 0, v_a_378_);
v___x_383_ = v_reuseFailAlloc_384_;
goto v_reusejp_382_;
}
v_reusejp_382_:
{
return v___x_383_;
}
}
}
else
{
lean_object* v_a_386_; lean_object* v___x_387_; lean_object* v___x_388_; 
v_a_386_ = lean_ctor_get(v___x_367_, 0);
lean_inc(v_a_386_);
lean_dec_ref_known(v___x_367_, 1);
v___x_387_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14));
lean_inc(v_json_365_);
v___x_388_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__0(v_json_365_, v___x_387_);
if (lean_obj_tag(v___x_388_) == 0)
{
lean_object* v_a_389_; lean_object* v___x_391_; uint8_t v_isShared_392_; uint8_t v_isSharedCheck_398_; 
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_389_ = lean_ctor_get(v___x_388_, 0);
v_isSharedCheck_398_ = !lean_is_exclusive(v___x_388_);
if (v_isSharedCheck_398_ == 0)
{
v___x_391_ = v___x_388_;
v_isShared_392_ = v_isSharedCheck_398_;
goto v_resetjp_390_;
}
else
{
lean_inc(v_a_389_);
lean_dec(v___x_388_);
v___x_391_ = lean_box(0);
v_isShared_392_ = v_isSharedCheck_398_;
goto v_resetjp_390_;
}
v_resetjp_390_:
{
lean_object* v___x_393_; lean_object* v___x_394_; lean_object* v___x_396_; 
v___x_393_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__18);
v___x_394_ = lean_string_append(v___x_393_, v_a_389_);
lean_dec(v_a_389_);
if (v_isShared_392_ == 0)
{
lean_ctor_set(v___x_391_, 0, v___x_394_);
v___x_396_ = v___x_391_;
goto v_reusejp_395_;
}
else
{
lean_object* v_reuseFailAlloc_397_; 
v_reuseFailAlloc_397_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_397_, 0, v___x_394_);
v___x_396_ = v_reuseFailAlloc_397_;
goto v_reusejp_395_;
}
v_reusejp_395_:
{
return v___x_396_;
}
}
}
else
{
if (lean_obj_tag(v___x_388_) == 0)
{
lean_object* v_a_399_; lean_object* v___x_401_; uint8_t v_isShared_402_; uint8_t v_isSharedCheck_406_; 
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_399_ = lean_ctor_get(v___x_388_, 0);
v_isSharedCheck_406_ = !lean_is_exclusive(v___x_388_);
if (v_isSharedCheck_406_ == 0)
{
v___x_401_ = v___x_388_;
v_isShared_402_ = v_isSharedCheck_406_;
goto v_resetjp_400_;
}
else
{
lean_inc(v_a_399_);
lean_dec(v___x_388_);
v___x_401_ = lean_box(0);
v_isShared_402_ = v_isSharedCheck_406_;
goto v_resetjp_400_;
}
v_resetjp_400_:
{
lean_object* v___x_404_; 
if (v_isShared_402_ == 0)
{
lean_ctor_set_tag(v___x_401_, 0);
v___x_404_ = v___x_401_;
goto v_reusejp_403_;
}
else
{
lean_object* v_reuseFailAlloc_405_; 
v_reuseFailAlloc_405_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_405_, 0, v_a_399_);
v___x_404_ = v_reuseFailAlloc_405_;
goto v_reusejp_403_;
}
v_reusejp_403_:
{
return v___x_404_;
}
}
}
else
{
lean_object* v_a_407_; lean_object* v___x_408_; lean_object* v___x_409_; 
v_a_407_ = lean_ctor_get(v___x_388_, 0);
lean_inc(v_a_407_);
lean_dec_ref_known(v___x_388_, 1);
v___x_408_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19));
lean_inc(v_json_365_);
v___x_409_ = l_Lean_Json_getObjValAs_x3f___at___00Lean_ErrorExplanation_instFromJsonMetadata_fromJson_spec__0(v_json_365_, v___x_408_);
if (lean_obj_tag(v___x_409_) == 0)
{
lean_object* v_a_410_; lean_object* v___x_412_; uint8_t v_isShared_413_; uint8_t v_isSharedCheck_419_; 
lean_dec(v_a_407_);
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_410_ = lean_ctor_get(v___x_409_, 0);
v_isSharedCheck_419_ = !lean_is_exclusive(v___x_409_);
if (v_isSharedCheck_419_ == 0)
{
v___x_412_ = v___x_409_;
v_isShared_413_ = v_isSharedCheck_419_;
goto v_resetjp_411_;
}
else
{
lean_inc(v_a_410_);
lean_dec(v___x_409_);
v___x_412_ = lean_box(0);
v_isShared_413_ = v_isSharedCheck_419_;
goto v_resetjp_411_;
}
v_resetjp_411_:
{
lean_object* v___x_414_; lean_object* v___x_415_; lean_object* v___x_417_; 
v___x_414_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__23);
v___x_415_ = lean_string_append(v___x_414_, v_a_410_);
lean_dec(v_a_410_);
if (v_isShared_413_ == 0)
{
lean_ctor_set(v___x_412_, 0, v___x_415_);
v___x_417_ = v___x_412_;
goto v_reusejp_416_;
}
else
{
lean_object* v_reuseFailAlloc_418_; 
v_reuseFailAlloc_418_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_418_, 0, v___x_415_);
v___x_417_ = v_reuseFailAlloc_418_;
goto v_reusejp_416_;
}
v_reusejp_416_:
{
return v___x_417_;
}
}
}
else
{
if (lean_obj_tag(v___x_409_) == 0)
{
lean_object* v_a_420_; lean_object* v___x_422_; uint8_t v_isShared_423_; uint8_t v_isSharedCheck_427_; 
lean_dec(v_a_407_);
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_420_ = lean_ctor_get(v___x_409_, 0);
v_isSharedCheck_427_ = !lean_is_exclusive(v___x_409_);
if (v_isSharedCheck_427_ == 0)
{
v___x_422_ = v___x_409_;
v_isShared_423_ = v_isSharedCheck_427_;
goto v_resetjp_421_;
}
else
{
lean_inc(v_a_420_);
lean_dec(v___x_409_);
v___x_422_ = lean_box(0);
v_isShared_423_ = v_isSharedCheck_427_;
goto v_resetjp_421_;
}
v_resetjp_421_:
{
lean_object* v___x_425_; 
if (v_isShared_423_ == 0)
{
lean_ctor_set_tag(v___x_422_, 0);
v___x_425_ = v___x_422_;
goto v_reusejp_424_;
}
else
{
lean_object* v_reuseFailAlloc_426_; 
v_reuseFailAlloc_426_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_426_, 0, v_a_420_);
v___x_425_ = v_reuseFailAlloc_426_;
goto v_reusejp_424_;
}
v_reusejp_424_:
{
return v___x_425_;
}
}
}
else
{
lean_object* v_a_428_; lean_object* v___x_429_; lean_object* v___x_430_; 
v_a_428_ = lean_ctor_get(v___x_409_, 0);
lean_inc(v_a_428_);
lean_dec_ref_known(v___x_409_, 1);
v___x_429_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24));
lean_inc(v_json_365_);
v___x_430_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_Manifest_instFromJsonSection_fromJson_spec__1(v_json_365_, v___x_429_);
if (lean_obj_tag(v___x_430_) == 0)
{
lean_object* v_a_431_; lean_object* v___x_433_; uint8_t v_isShared_434_; uint8_t v_isSharedCheck_440_; 
lean_dec(v_a_428_);
lean_dec(v_a_407_);
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_431_ = lean_ctor_get(v___x_430_, 0);
v_isSharedCheck_440_ = !lean_is_exclusive(v___x_430_);
if (v_isSharedCheck_440_ == 0)
{
v___x_433_ = v___x_430_;
v_isShared_434_ = v_isSharedCheck_440_;
goto v_resetjp_432_;
}
else
{
lean_inc(v_a_431_);
lean_dec(v___x_430_);
v___x_433_ = lean_box(0);
v_isShared_434_ = v_isSharedCheck_440_;
goto v_resetjp_432_;
}
v_resetjp_432_:
{
lean_object* v___x_435_; lean_object* v___x_436_; lean_object* v___x_438_; 
v___x_435_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__28);
v___x_436_ = lean_string_append(v___x_435_, v_a_431_);
lean_dec(v_a_431_);
if (v_isShared_434_ == 0)
{
lean_ctor_set(v___x_433_, 0, v___x_436_);
v___x_438_ = v___x_433_;
goto v_reusejp_437_;
}
else
{
lean_object* v_reuseFailAlloc_439_; 
v_reuseFailAlloc_439_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_439_, 0, v___x_436_);
v___x_438_ = v_reuseFailAlloc_439_;
goto v_reusejp_437_;
}
v_reusejp_437_:
{
return v___x_438_;
}
}
}
else
{
if (lean_obj_tag(v___x_430_) == 0)
{
lean_object* v_a_441_; lean_object* v___x_443_; uint8_t v_isShared_444_; uint8_t v_isSharedCheck_448_; 
lean_dec(v_a_428_);
lean_dec(v_a_407_);
lean_dec(v_a_386_);
lean_dec(v_json_365_);
v_a_441_ = lean_ctor_get(v___x_430_, 0);
v_isSharedCheck_448_ = !lean_is_exclusive(v___x_430_);
if (v_isSharedCheck_448_ == 0)
{
v___x_443_ = v___x_430_;
v_isShared_444_ = v_isSharedCheck_448_;
goto v_resetjp_442_;
}
else
{
lean_inc(v_a_441_);
lean_dec(v___x_430_);
v___x_443_ = lean_box(0);
v_isShared_444_ = v_isSharedCheck_448_;
goto v_resetjp_442_;
}
v_resetjp_442_:
{
lean_object* v___x_446_; 
if (v_isShared_444_ == 0)
{
lean_ctor_set_tag(v___x_443_, 0);
v___x_446_ = v___x_443_;
goto v_reusejp_445_;
}
else
{
lean_object* v_reuseFailAlloc_447_; 
v_reuseFailAlloc_447_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_447_, 0, v_a_441_);
v___x_446_ = v_reuseFailAlloc_447_;
goto v_reusejp_445_;
}
v_reusejp_445_:
{
return v___x_446_;
}
}
}
else
{
lean_object* v_a_449_; lean_object* v___x_450_; lean_object* v___x_451_; 
v_a_449_ = lean_ctor_get(v___x_430_, 0);
lean_inc(v_a_449_);
lean_dec_ref_known(v___x_430_, 1);
v___x_450_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
v___x_451_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Embed_instFromJsonTranslateBlock_fromJson_spec__0(v_json_365_, v___x_450_);
if (lean_obj_tag(v___x_451_) == 0)
{
lean_object* v_a_452_; lean_object* v___x_454_; uint8_t v_isShared_455_; uint8_t v_isSharedCheck_461_; 
lean_dec(v_a_449_);
lean_dec(v_a_428_);
lean_dec(v_a_407_);
lean_dec(v_a_386_);
v_a_452_ = lean_ctor_get(v___x_451_, 0);
v_isSharedCheck_461_ = !lean_is_exclusive(v___x_451_);
if (v_isSharedCheck_461_ == 0)
{
v___x_454_ = v___x_451_;
v_isShared_455_ = v_isSharedCheck_461_;
goto v_resetjp_453_;
}
else
{
lean_inc(v_a_452_);
lean_dec(v___x_451_);
v___x_454_ = lean_box(0);
v_isShared_455_ = v_isSharedCheck_461_;
goto v_resetjp_453_;
}
v_resetjp_453_:
{
lean_object* v___x_456_; lean_object* v___x_457_; lean_object* v___x_459_; 
v___x_456_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__32);
v___x_457_ = lean_string_append(v___x_456_, v_a_452_);
lean_dec(v_a_452_);
if (v_isShared_455_ == 0)
{
lean_ctor_set(v___x_454_, 0, v___x_457_);
v___x_459_ = v___x_454_;
goto v_reusejp_458_;
}
else
{
lean_object* v_reuseFailAlloc_460_; 
v_reuseFailAlloc_460_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_460_, 0, v___x_457_);
v___x_459_ = v_reuseFailAlloc_460_;
goto v_reusejp_458_;
}
v_reusejp_458_:
{
return v___x_459_;
}
}
}
else
{
if (lean_obj_tag(v___x_451_) == 0)
{
lean_object* v_a_462_; lean_object* v___x_464_; uint8_t v_isShared_465_; uint8_t v_isSharedCheck_469_; 
lean_dec(v_a_449_);
lean_dec(v_a_428_);
lean_dec(v_a_407_);
lean_dec(v_a_386_);
v_a_462_ = lean_ctor_get(v___x_451_, 0);
v_isSharedCheck_469_ = !lean_is_exclusive(v___x_451_);
if (v_isSharedCheck_469_ == 0)
{
v___x_464_ = v___x_451_;
v_isShared_465_ = v_isSharedCheck_469_;
goto v_resetjp_463_;
}
else
{
lean_inc(v_a_462_);
lean_dec(v___x_451_);
v___x_464_ = lean_box(0);
v_isShared_465_ = v_isSharedCheck_469_;
goto v_resetjp_463_;
}
v_resetjp_463_:
{
lean_object* v___x_467_; 
if (v_isShared_465_ == 0)
{
lean_ctor_set_tag(v___x_464_, 0);
v___x_467_ = v___x_464_;
goto v_reusejp_466_;
}
else
{
lean_object* v_reuseFailAlloc_468_; 
v_reuseFailAlloc_468_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_468_, 0, v_a_462_);
v___x_467_ = v_reuseFailAlloc_468_;
goto v_reusejp_466_;
}
v_reusejp_466_:
{
return v___x_467_;
}
}
}
else
{
lean_object* v_a_470_; lean_object* v___x_472_; uint8_t v_isShared_473_; uint8_t v_isSharedCheck_478_; 
v_a_470_ = lean_ctor_get(v___x_451_, 0);
v_isSharedCheck_478_ = !lean_is_exclusive(v___x_451_);
if (v_isSharedCheck_478_ == 0)
{
v___x_472_ = v___x_451_;
v_isShared_473_ = v_isSharedCheck_478_;
goto v_resetjp_471_;
}
else
{
lean_inc(v_a_470_);
lean_dec(v___x_451_);
v___x_472_ = lean_box(0);
v_isShared_473_ = v_isSharedCheck_478_;
goto v_resetjp_471_;
}
v_resetjp_471_:
{
lean_object* v___x_474_; lean_object* v___x_476_; 
v___x_474_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_474_, 0, v_a_386_);
lean_ctor_set(v___x_474_, 1, v_a_407_);
lean_ctor_set(v___x_474_, 2, v_a_428_);
lean_ctor_set(v___x_474_, 3, v_a_449_);
lean_ctor_set(v___x_474_, 4, v_a_470_);
if (v_isShared_473_ == 0)
{
lean_ctor_set(v___x_472_, 0, v___x_474_);
v___x_476_ = v___x_472_;
goto v_reusejp_475_;
}
else
{
lean_object* v_reuseFailAlloc_477_; 
v_reuseFailAlloc_477_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_477_, 0, v___x_474_);
v___x_476_ = v_reuseFailAlloc_477_;
goto v_reusejp_475_;
}
v_reusejp_475_:
{
return v___x_476_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0(size_t v_sz_481_, size_t v_i_482_, lean_object* v_bs_483_){
_start:
{
uint8_t v___x_484_; 
v___x_484_ = lean_usize_dec_lt(v_i_482_, v_sz_481_);
if (v___x_484_ == 0)
{
return v_bs_483_;
}
else
{
lean_object* v_v_485_; lean_object* v___x_486_; lean_object* v_bs_x27_487_; lean_object* v___x_488_; lean_object* v___x_489_; size_t v___x_490_; size_t v___x_491_; lean_object* v___x_492_; 
v_v_485_ = lean_array_uget(v_bs_483_, v_i_482_);
v___x_486_ = lean_unsigned_to_nat(0u);
v_bs_x27_487_ = lean_array_uset(v_bs_483_, v_i_482_, v___x_486_);
v___x_488_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc(v_v_485_);
v___x_489_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v___x_488_);
v___x_490_ = ((size_t)1ULL);
v___x_491_ = lean_usize_add(v_i_482_, v___x_490_);
v___x_492_ = lean_array_uset(v_bs_x27_487_, v_i_482_, v___x_489_);
v_i_482_ = v___x_491_;
v_bs_483_ = v___x_492_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0___boxed(lean_object* v_sz_494_, lean_object* v_i_495_, lean_object* v_bs_496_){
_start:
{
size_t v_sz_boxed_497_; size_t v_i_boxed_498_; lean_object* v_res_499_; 
v_sz_boxed_497_ = lean_unbox_usize(v_sz_494_);
lean_dec(v_sz_494_);
v_i_boxed_498_ = lean_unbox_usize(v_i_495_);
lean_dec(v_i_495_);
v_res_499_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0(v_sz_boxed_497_, v_i_boxed_498_, v_bs_496_);
return v_res_499_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0(lean_object* v_a_500_){
_start:
{
size_t v_sz_501_; size_t v___x_502_; lean_object* v___x_503_; lean_object* v___x_504_; 
v_sz_501_ = lean_array_size(v_a_500_);
v___x_502_ = ((size_t)0ULL);
v___x_503_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0_spec__0(v_sz_501_, v___x_502_, v_a_500_);
v___x_504_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_504_, 0, v___x_503_);
return v___x_504_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson(lean_object* v_x_507_){
_start:
{
lean_object* v_compiler_508_; lean_object* v_require_509_; lean_object* v_inputs_510_; lean_object* v_blocks_511_; lean_object* v_files_512_; lean_object* v___x_513_; lean_object* v___x_514_; lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; lean_object* v___x_520_; lean_object* v___x_521_; lean_object* v___x_522_; lean_object* v___x_523_; lean_object* v___x_524_; lean_object* v___x_525_; lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; lean_object* v___x_529_; lean_object* v___x_530_; lean_object* v___x_531_; lean_object* v___x_532_; lean_object* v___x_533_; lean_object* v___x_534_; lean_object* v___x_535_; lean_object* v___x_536_; lean_object* v___x_537_; lean_object* v___x_538_; lean_object* v___x_539_; lean_object* v___x_540_; lean_object* v___x_541_; 
v_compiler_508_ = lean_ctor_get(v_x_507_, 0);
lean_inc_ref(v_compiler_508_);
v_require_509_ = lean_ctor_get(v_x_507_, 1);
lean_inc_ref(v_require_509_);
v_inputs_510_ = lean_ctor_get(v_x_507_, 2);
lean_inc_ref(v_inputs_510_);
v_blocks_511_ = lean_ctor_get(v_x_507_, 3);
lean_inc_ref(v_blocks_511_);
v_files_512_ = lean_ctor_get(v_x_507_, 4);
lean_inc_ref(v_files_512_);
lean_dec_ref(v_x_507_);
v___x_513_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0));
v___x_514_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_514_, 0, v_compiler_508_);
v___x_515_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_515_, 0, v___x_513_);
lean_ctor_set(v___x_515_, 1, v___x_514_);
v___x_516_ = lean_box(0);
v___x_517_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_517_, 0, v___x_515_);
lean_ctor_set(v___x_517_, 1, v___x_516_);
v___x_518_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14));
v___x_519_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v_require_509_);
v___x_520_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_520_, 0, v___x_518_);
lean_ctor_set(v___x_520_, 1, v___x_519_);
v___x_521_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_521_, 0, v___x_520_);
lean_ctor_set(v___x_521_, 1, v___x_516_);
v___x_522_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19));
v___x_523_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_523_, 0, v_inputs_510_);
v___x_524_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_524_, 0, v___x_522_);
lean_ctor_set(v___x_524_, 1, v___x_523_);
v___x_525_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_525_, 0, v___x_524_);
lean_ctor_set(v___x_525_, 1, v___x_516_);
v___x_526_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24));
v___x_527_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_Manifest_instToJsonSection_toJson_spec__0(v_blocks_511_);
v___x_528_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_528_, 0, v___x_526_);
lean_ctor_set(v___x_528_, 1, v___x_527_);
v___x_529_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_529_, 0, v___x_528_);
lean_ctor_set(v___x_529_, 1, v___x_516_);
v___x_530_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
v___x_531_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_files_512_);
v___x_532_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_532_, 0, v___x_530_);
lean_ctor_set(v___x_532_, 1, v___x_531_);
v___x_533_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_533_, 0, v___x_532_);
lean_ctor_set(v___x_533_, 1, v___x_516_);
v___x_534_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_534_, 0, v___x_533_);
lean_ctor_set(v___x_534_, 1, v___x_516_);
v___x_535_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_535_, 0, v___x_529_);
lean_ctor_set(v___x_535_, 1, v___x_534_);
v___x_536_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_536_, 0, v___x_525_);
lean_ctor_set(v___x_536_, 1, v___x_535_);
v___x_537_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_537_, 0, v___x_521_);
lean_ctor_set(v___x_537_, 1, v___x_536_);
v___x_538_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_538_, 0, v___x_517_);
lean_ctor_set(v___x_538_, 1, v___x_537_);
v___x_539_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonSection_toJson___closed__0));
v___x_540_ = l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Lean_Lsp_instToJsonPosition_toJson_spec__0(v___x_538_, v___x_539_);
v___x_541_ = l_Lean_Json_mkObj(v___x_540_);
lean_dec(v___x_540_);
return v___x_541_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(lean_object* v_xs_551_, lean_object* v_ys_552_, lean_object* v_x_553_){
_start:
{
lean_object* v_zero_554_; uint8_t v_isZero_555_; 
v_zero_554_ = lean_unsigned_to_nat(0u);
v_isZero_555_ = lean_nat_dec_eq(v_x_553_, v_zero_554_);
if (v_isZero_555_ == 1)
{
lean_dec(v_x_553_);
return v_isZero_555_;
}
else
{
lean_object* v_one_556_; lean_object* v_n_557_; lean_object* v___x_558_; lean_object* v___x_559_; uint8_t v___x_560_; 
v_one_556_ = lean_unsigned_to_nat(1u);
v_n_557_ = lean_nat_sub(v_x_553_, v_one_556_);
lean_dec(v_x_553_);
v___x_558_ = lean_array_fget_borrowed(v_xs_551_, v_n_557_);
v___x_559_ = lean_array_fget_borrowed(v_ys_552_, v_n_557_);
v___x_560_ = l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(v___x_558_, v___x_559_);
if (v___x_560_ == 0)
{
lean_dec(v_n_557_);
return v___x_560_;
}
else
{
v_x_553_ = v_n_557_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg___boxed(lean_object* v_xs_562_, lean_object* v_ys_563_, lean_object* v_x_564_){
_start:
{
uint8_t v_res_565_; lean_object* v_r_566_; 
v_res_565_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(v_xs_562_, v_ys_563_, v_x_564_);
lean_dec_ref(v_ys_563_);
lean_dec_ref(v_xs_562_);
v_r_566_ = lean_box(v_res_565_);
return v_r_566_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg(lean_object* v_xs_567_, lean_object* v_ys_568_, lean_object* v_x_569_){
_start:
{
lean_object* v_zero_570_; uint8_t v_isZero_571_; 
v_zero_570_ = lean_unsigned_to_nat(0u);
v_isZero_571_ = lean_nat_dec_eq(v_x_569_, v_zero_570_);
if (v_isZero_571_ == 1)
{
lean_dec(v_x_569_);
return v_isZero_571_;
}
else
{
lean_object* v_one_572_; lean_object* v_n_573_; lean_object* v___x_574_; lean_object* v___x_575_; uint8_t v___x_576_; 
v_one_572_ = lean_unsigned_to_nat(1u);
v_n_573_ = lean_nat_sub(v_x_569_, v_one_572_);
lean_dec(v_x_569_);
v___x_574_ = lean_array_fget_borrowed(v_xs_567_, v_n_573_);
v___x_575_ = lean_array_fget_borrowed(v_ys_568_, v_n_573_);
v___x_576_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqBlockEntry_beq(v___x_574_, v___x_575_);
if (v___x_576_ == 0)
{
lean_dec(v_n_573_);
return v___x_576_;
}
else
{
v_x_569_ = v_n_573_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg___boxed(lean_object* v_xs_578_, lean_object* v_ys_579_, lean_object* v_x_580_){
_start:
{
uint8_t v_res_581_; lean_object* v_r_582_; 
v_res_581_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg(v_xs_578_, v_ys_579_, v_x_580_);
lean_dec_ref(v_ys_579_);
lean_dec_ref(v_xs_578_);
v_r_582_ = lean_box(v_res_581_);
return v_r_582_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq(lean_object* v_x_583_, lean_object* v_x_584_){
_start:
{
lean_object* v_compiler_585_; lean_object* v_require_586_; lean_object* v_inputs_587_; lean_object* v_blocks_588_; lean_object* v_files_589_; lean_object* v_compiler_590_; lean_object* v_require_591_; lean_object* v_inputs_592_; lean_object* v_blocks_593_; lean_object* v_files_594_; uint8_t v___x_595_; 
v_compiler_585_ = lean_ctor_get(v_x_583_, 0);
v_require_586_ = lean_ctor_get(v_x_583_, 1);
v_inputs_587_ = lean_ctor_get(v_x_583_, 2);
v_blocks_588_ = lean_ctor_get(v_x_583_, 3);
v_files_589_ = lean_ctor_get(v_x_583_, 4);
v_compiler_590_ = lean_ctor_get(v_x_584_, 0);
v_require_591_ = lean_ctor_get(v_x_584_, 1);
v_inputs_592_ = lean_ctor_get(v_x_584_, 2);
v_blocks_593_ = lean_ctor_get(v_x_584_, 3);
v_files_594_ = lean_ctor_get(v_x_584_, 4);
v___x_595_ = lean_string_dec_eq(v_compiler_585_, v_compiler_590_);
if (v___x_595_ == 0)
{
return v___x_595_;
}
else
{
lean_object* v___x_596_; lean_object* v___x_597_; uint8_t v___x_598_; 
v___x_596_ = lean_array_get_size(v_require_586_);
v___x_597_ = lean_array_get_size(v_require_591_);
v___x_598_ = lean_nat_dec_eq(v___x_596_, v___x_597_);
if (v___x_598_ == 0)
{
return v___x_598_;
}
else
{
uint8_t v___x_599_; 
v___x_599_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(v_require_586_, v_require_591_, v___x_596_);
if (v___x_599_ == 0)
{
return v___x_599_;
}
else
{
uint8_t v___x_600_; 
v___x_600_ = lean_string_dec_eq(v_inputs_587_, v_inputs_592_);
if (v___x_600_ == 0)
{
return v___x_600_;
}
else
{
lean_object* v___x_601_; lean_object* v___x_602_; uint8_t v___x_603_; 
v___x_601_ = lean_array_get_size(v_blocks_588_);
v___x_602_ = lean_array_get_size(v_blocks_593_);
v___x_603_ = lean_nat_dec_eq(v___x_601_, v___x_602_);
if (v___x_603_ == 0)
{
return v___x_603_;
}
else
{
uint8_t v___x_604_; 
v___x_604_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg(v_blocks_588_, v_blocks_593_, v___x_601_);
if (v___x_604_ == 0)
{
return v___x_604_;
}
else
{
lean_object* v___x_605_; lean_object* v___x_606_; uint8_t v___x_607_; 
v___x_605_ = lean_array_get_size(v_files_589_);
v___x_606_ = lean_array_get_size(v_files_594_);
v___x_607_ = lean_nat_dec_eq(v___x_605_, v___x_606_);
if (v___x_607_ == 0)
{
return v___x_607_;
}
else
{
uint8_t v___x_608_; 
v___x_608_ = l_Array_isEqvAux___at___00Lean_Parser_instBEqParserCacheKey_beq_spec__1___redArg(v_files_589_, v_files_594_, v___x_605_);
return v___x_608_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq___boxed(lean_object* v_x_609_, lean_object* v_x_610_){
_start:
{
uint8_t v_res_611_; lean_object* v_r_612_; 
v_res_611_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instBEqSection_beq(v_x_609_, v_x_610_);
lean_dec_ref(v_x_610_);
lean_dec_ref(v_x_609_);
v_r_612_ = lean_box(v_res_611_);
return v_r_612_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0(lean_object* v_xs_613_, lean_object* v_ys_614_, lean_object* v_hsz_615_, lean_object* v_x_616_, lean_object* v_x_617_){
_start:
{
uint8_t v___x_618_; 
v___x_618_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(v_xs_613_, v_ys_614_, v_x_616_);
return v___x_618_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___boxed(lean_object* v_xs_619_, lean_object* v_ys_620_, lean_object* v_hsz_621_, lean_object* v_x_622_, lean_object* v_x_623_){
_start:
{
uint8_t v_res_624_; lean_object* v_r_625_; 
v_res_624_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0(v_xs_619_, v_ys_620_, v_hsz_621_, v_x_622_, v_x_623_);
lean_dec_ref(v_ys_620_);
lean_dec_ref(v_xs_619_);
v_r_625_ = lean_box(v_res_624_);
return v_r_625_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1(lean_object* v_xs_626_, lean_object* v_ys_627_, lean_object* v_hsz_628_, lean_object* v_x_629_, lean_object* v_x_630_){
_start:
{
uint8_t v___x_631_; 
v___x_631_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___redArg(v_xs_626_, v_ys_627_, v_x_629_);
return v___x_631_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1___boxed(lean_object* v_xs_632_, lean_object* v_ys_633_, lean_object* v_hsz_634_, lean_object* v_x_635_, lean_object* v_x_636_){
_start:
{
uint8_t v_res_637_; lean_object* v_r_638_; 
v_res_637_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__1(v_xs_632_, v_ys_633_, v_hsz_634_, v_x_635_, v_x_636_);
lean_dec_ref(v_ys_633_);
lean_dec_ref(v_xs_632_);
v_r_638_ = lean_box(v_res_637_);
return v_r_638_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0(lean_object* v_lang_646_, lean_object* v_as_647_, size_t v_sz_648_, size_t v_i_649_, lean_object* v_b_650_){
_start:
{
uint8_t v___x_651_; 
v___x_651_ = lean_usize_dec_lt(v_i_649_, v_sz_648_);
if (v___x_651_ == 0)
{
lean_inc_ref(v_b_650_);
return v_b_650_;
}
else
{
lean_object* v_a_652_; lean_object* v_fst_653_; lean_object* v___x_654_; uint8_t v___x_655_; 
v_a_652_ = lean_array_uget_borrowed(v_as_647_, v_i_649_);
v_fst_653_ = lean_ctor_get(v_a_652_, 0);
v___x_654_ = lean_box(0);
v___x_655_ = lean_string_dec_eq(v_fst_653_, v_lang_646_);
if (v___x_655_ == 0)
{
lean_object* v___x_656_; size_t v___x_657_; size_t v___x_658_; 
v___x_656_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___closed__0));
v___x_657_ = ((size_t)1ULL);
v___x_658_ = lean_usize_add(v_i_649_, v___x_657_);
v_i_649_ = v___x_658_;
v_b_650_ = v___x_656_;
goto _start;
}
else
{
lean_object* v___x_660_; lean_object* v___x_661_; lean_object* v___x_662_; 
lean_inc(v_a_652_);
v___x_660_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_660_, 0, v_a_652_);
v___x_661_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_661_, 0, v___x_660_);
v___x_662_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_662_, 0, v___x_661_);
lean_ctor_set(v___x_662_, 1, v___x_654_);
return v___x_662_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___boxed(lean_object* v_lang_663_, lean_object* v_as_664_, lean_object* v_sz_665_, lean_object* v_i_666_, lean_object* v_b_667_){
_start:
{
size_t v_sz_boxed_668_; size_t v_i_boxed_669_; lean_object* v_res_670_; 
v_sz_boxed_668_ = lean_unbox_usize(v_sz_665_);
lean_dec(v_sz_665_);
v_i_boxed_669_ = lean_unbox_usize(v_i_666_);
lean_dec(v_i_666_);
v_res_670_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0(v_lang_663_, v_as_664_, v_sz_boxed_668_, v_i_boxed_669_, v_b_667_);
lean_dec_ref(v_b_667_);
lean_dec_ref(v_as_664_);
lean_dec_ref(v_lang_663_);
return v_res_670_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f(lean_object* v_manifest_671_, lean_object* v_lang_672_){
_start:
{
lean_object* v___x_673_; lean_object* v___x_674_; size_t v_sz_675_; size_t v___x_676_; lean_object* v___x_677_; lean_object* v_fst_678_; 
v___x_673_ = lean_box(0);
v___x_674_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0___closed__0));
v_sz_675_ = lean_array_size(v_manifest_671_);
v___x_676_ = ((size_t)0ULL);
v___x_677_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_Manifest_section_x3f_spec__0(v_lang_672_, v_manifest_671_, v_sz_675_, v___x_676_, v___x_674_);
v_fst_678_ = lean_ctor_get(v___x_677_, 0);
lean_inc(v_fst_678_);
lean_dec_ref(v___x_677_);
if (lean_obj_tag(v_fst_678_) == 0)
{
return v___x_673_;
}
else
{
lean_object* v_val_679_; 
v_val_679_ = lean_ctor_get(v_fst_678_, 0);
lean_inc(v_val_679_);
lean_dec_ref_known(v_fst_678_, 1);
if (lean_obj_tag(v_val_679_) == 0)
{
return v___x_673_;
}
else
{
lean_object* v_val_680_; lean_object* v___x_682_; uint8_t v_isShared_683_; uint8_t v_isSharedCheck_690_; 
v_val_680_ = lean_ctor_get(v_val_679_, 0);
v_isSharedCheck_690_ = !lean_is_exclusive(v_val_679_);
if (v_isSharedCheck_690_ == 0)
{
v___x_682_ = v_val_679_;
v_isShared_683_ = v_isSharedCheck_690_;
goto v_resetjp_681_;
}
else
{
lean_inc(v_val_680_);
lean_dec(v_val_679_);
v___x_682_ = lean_box(0);
v_isShared_683_ = v_isSharedCheck_690_;
goto v_resetjp_681_;
}
v_resetjp_681_:
{
lean_object* v_snd_684_; lean_object* v___x_685_; 
v_snd_684_ = lean_ctor_get(v_val_680_, 1);
lean_inc(v_snd_684_);
lean_dec(v_val_680_);
v___x_685_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson(v_snd_684_);
if (lean_obj_tag(v___x_685_) == 0)
{
lean_dec_ref_known(v___x_685_, 1);
lean_del_object(v___x_682_);
return v___x_673_;
}
else
{
lean_object* v_a_686_; lean_object* v___x_688_; 
v_a_686_ = lean_ctor_get(v___x_685_, 0);
lean_inc(v_a_686_);
lean_dec_ref_known(v___x_685_, 1);
if (v_isShared_683_ == 0)
{
lean_ctor_set(v___x_682_, 0, v_a_686_);
v___x_688_ = v___x_682_;
goto v_reusejp_687_;
}
else
{
lean_object* v_reuseFailAlloc_689_; 
v_reuseFailAlloc_689_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_689_, 0, v_a_686_);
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
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f___boxed(lean_object* v_manifest_691_, lean_object* v_lang_692_){
_start:
{
lean_object* v_res_693_; 
v_res_693_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f(v_manifest_691_, v_lang_692_);
lean_dec_ref(v_lang_692_);
lean_dec_ref(v_manifest_691_);
return v_res_693_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0(lean_object* v_as_694_, size_t v_i_695_, size_t v_stop_696_, lean_object* v_b_697_){
_start:
{
uint8_t v___x_698_; 
v___x_698_ = lean_usize_dec_eq(v_i_695_, v_stop_696_);
if (v___x_698_ == 0)
{
lean_object* v___x_699_; lean_object* v_files_700_; lean_object* v___x_701_; size_t v___x_702_; size_t v___x_703_; 
v___x_699_ = lean_array_uget_borrowed(v_as_694_, v_i_695_);
v_files_700_ = lean_ctor_get(v___x_699_, 4);
v___x_701_ = l_Array_append___redArg(v_b_697_, v_files_700_);
v___x_702_ = ((size_t)1ULL);
v___x_703_ = lean_usize_add(v_i_695_, v___x_702_);
v_i_695_ = v___x_703_;
v_b_697_ = v___x_701_;
goto _start;
}
else
{
return v_b_697_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0___boxed(lean_object* v_as_705_, lean_object* v_i_706_, lean_object* v_stop_707_, lean_object* v_b_708_){
_start:
{
size_t v_i_boxed_709_; size_t v_stop_boxed_710_; lean_object* v_res_711_; 
v_i_boxed_709_ = lean_unbox_usize(v_i_706_);
lean_dec(v_i_706_);
v_stop_boxed_710_ = lean_unbox_usize(v_stop_707_);
lean_dec(v_stop_707_);
v_res_711_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0(v_as_705_, v_i_boxed_709_, v_stop_boxed_710_, v_b_708_);
lean_dec_ref(v_as_705_);
return v_res_711_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(lean_object* v_manifest_714_, lean_object* v_lang_715_){
_start:
{
lean_object* v___x_716_; 
v___x_716_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f(v_manifest_714_, v_lang_715_);
if (lean_obj_tag(v___x_716_) == 0)
{
lean_object* v___x_717_; 
v___x_717_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0));
return v___x_717_;
}
else
{
lean_object* v_val_718_; lean_object* v_blocks_719_; lean_object* v_files_720_; lean_object* v___x_721_; lean_object* v___x_722_; lean_object* v___x_723_; uint8_t v___x_724_; 
v_val_718_ = lean_ctor_get(v___x_716_, 0);
lean_inc(v_val_718_);
lean_dec_ref_known(v___x_716_, 1);
v_blocks_719_ = lean_ctor_get(v_val_718_, 3);
lean_inc_ref(v_blocks_719_);
v_files_720_ = lean_ctor_get(v_val_718_, 4);
lean_inc_ref(v_files_720_);
lean_dec(v_val_718_);
v___x_721_ = lean_unsigned_to_nat(0u);
v___x_722_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instInhabitedBlockEntry_default___closed__1));
v___x_723_ = lean_array_get_size(v_blocks_719_);
v___x_724_ = lean_nat_dec_lt(v___x_721_, v___x_723_);
if (v___x_724_ == 0)
{
lean_object* v___x_725_; 
lean_dec_ref(v_blocks_719_);
v___x_725_ = l_Array_append___redArg(v_files_720_, v___x_722_);
return v___x_725_;
}
else
{
size_t v___x_726_; size_t v___x_727_; lean_object* v___x_728_; lean_object* v___x_729_; 
v___x_726_ = ((size_t)0ULL);
v___x_727_ = lean_usize_of_nat(v___x_723_);
v___x_728_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_Manifest_files_spec__0(v_blocks_719_, v___x_726_, v___x_727_, v___x_722_);
lean_dec_ref(v_blocks_719_);
v___x_729_ = l_Array_append___redArg(v_files_720_, v___x_728_);
lean_dec_ref(v___x_728_);
return v___x_729_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___boxed(lean_object* v_manifest_730_, lean_object* v_lang_731_){
_start:
{
lean_object* v_res_732_; 
v_res_732_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(v_manifest_730_, v_lang_731_);
lean_dec_ref(v_lang_731_);
lean_dec_ref(v_manifest_730_);
return v_res_732_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1(void){
_start:
{
lean_object* v___x_734_; lean_object* v___x_735_; lean_object* v___x_736_; 
v___x_734_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName;
v___x_735_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__0));
v___x_736_ = lean_string_append(v___x_735_, v___x_734_);
return v___x_736_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read(lean_object* v_root_737_){
_start:
{
lean_object* v___x_739_; lean_object* v___x_740_; lean_object* v___x_741_; lean_object* v_a_742_; lean_object* v___x_744_; uint8_t v_isShared_745_; uint8_t v_isSharedCheck_768_; 
v___x_739_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile));
v___x_740_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___closed__1);
v___x_741_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_read(v___x_739_, v_root_737_, v___x_740_);
v_a_742_ = lean_ctor_get(v___x_741_, 0);
v_isSharedCheck_768_ = !lean_is_exclusive(v___x_741_);
if (v_isSharedCheck_768_ == 0)
{
v___x_744_ = v___x_741_;
v_isShared_745_ = v_isSharedCheck_768_;
goto v_resetjp_743_;
}
else
{
lean_inc(v_a_742_);
lean_dec(v___x_741_);
v___x_744_ = lean_box(0);
v_isShared_745_ = v_isSharedCheck_768_;
goto v_resetjp_743_;
}
v_resetjp_743_:
{
if (lean_obj_tag(v_a_742_) == 0)
{
lean_object* v_a_746_; lean_object* v___x_748_; uint8_t v_isShared_749_; uint8_t v_isSharedCheck_756_; 
v_a_746_ = lean_ctor_get(v_a_742_, 0);
v_isSharedCheck_756_ = !lean_is_exclusive(v_a_742_);
if (v_isSharedCheck_756_ == 0)
{
v___x_748_ = v_a_742_;
v_isShared_749_ = v_isSharedCheck_756_;
goto v_resetjp_747_;
}
else
{
lean_inc(v_a_746_);
lean_dec(v_a_742_);
v___x_748_ = lean_box(0);
v_isShared_749_ = v_isSharedCheck_756_;
goto v_resetjp_747_;
}
v_resetjp_747_:
{
lean_object* v___x_751_; 
if (v_isShared_749_ == 0)
{
v___x_751_ = v___x_748_;
goto v_reusejp_750_;
}
else
{
lean_object* v_reuseFailAlloc_755_; 
v_reuseFailAlloc_755_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_755_, 0, v_a_746_);
v___x_751_ = v_reuseFailAlloc_755_;
goto v_reusejp_750_;
}
v_reusejp_750_:
{
lean_object* v___x_753_; 
if (v_isShared_745_ == 0)
{
lean_ctor_set(v___x_744_, 0, v___x_751_);
v___x_753_ = v___x_744_;
goto v_reusejp_752_;
}
else
{
lean_object* v_reuseFailAlloc_754_; 
v_reuseFailAlloc_754_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_754_, 0, v___x_751_);
v___x_753_ = v_reuseFailAlloc_754_;
goto v_reusejp_752_;
}
v_reusejp_752_:
{
return v___x_753_;
}
}
}
}
else
{
lean_object* v_a_757_; lean_object* v___x_759_; uint8_t v_isShared_760_; uint8_t v_isSharedCheck_767_; 
v_a_757_ = lean_ctor_get(v_a_742_, 0);
v_isSharedCheck_767_ = !lean_is_exclusive(v_a_742_);
if (v_isSharedCheck_767_ == 0)
{
v___x_759_ = v_a_742_;
v_isShared_760_ = v_isSharedCheck_767_;
goto v_resetjp_758_;
}
else
{
lean_inc(v_a_757_);
lean_dec(v_a_742_);
v___x_759_ = lean_box(0);
v_isShared_760_ = v_isSharedCheck_767_;
goto v_resetjp_758_;
}
v_resetjp_758_:
{
lean_object* v___x_762_; 
if (v_isShared_760_ == 0)
{
v___x_762_ = v___x_759_;
goto v_reusejp_761_;
}
else
{
lean_object* v_reuseFailAlloc_766_; 
v_reuseFailAlloc_766_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_766_, 0, v_a_757_);
v___x_762_ = v_reuseFailAlloc_766_;
goto v_reusejp_761_;
}
v_reusejp_761_:
{
lean_object* v___x_764_; 
if (v_isShared_745_ == 0)
{
lean_ctor_set(v___x_744_, 0, v___x_762_);
v___x_764_ = v___x_744_;
goto v_reusejp_763_;
}
else
{
lean_object* v_reuseFailAlloc_765_; 
v_reuseFailAlloc_765_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_765_, 0, v___x_762_);
v___x_764_ = v_reuseFailAlloc_765_;
goto v_reusejp_763_;
}
v_reusejp_763_:
{
return v___x_764_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read___boxed(lean_object* v_root_769_, lean_object* v_a_770_){
_start:
{
lean_object* v_res_771_; 
v_res_771_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_read(v_root_769_);
return v_res_771_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0(size_t v_sz_772_, size_t v_i_773_, lean_object* v_bs_774_){
_start:
{
uint8_t v___x_775_; 
v___x_775_ = lean_usize_dec_lt(v_i_773_, v_sz_772_);
if (v___x_775_ == 0)
{
return v_bs_774_;
}
else
{
lean_object* v_v_776_; lean_object* v___x_777_; lean_object* v_bs_x27_778_; lean_object* v___x_779_; size_t v___x_780_; size_t v___x_781_; lean_object* v___x_782_; 
v_v_776_ = lean_array_uget(v_bs_774_, v_i_773_);
v___x_777_ = lean_unsigned_to_nat(0u);
v_bs_x27_778_ = lean_array_uset(v_bs_774_, v_i_773_, v___x_777_);
v___x_779_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc(v_v_776_);
v___x_780_ = ((size_t)1ULL);
v___x_781_ = lean_usize_add(v_i_773_, v___x_780_);
v___x_782_ = lean_array_uset(v_bs_x27_778_, v_i_773_, v___x_779_);
v_i_773_ = v___x_781_;
v_bs_774_ = v___x_782_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0___boxed(lean_object* v_sz_784_, lean_object* v_i_785_, lean_object* v_bs_786_){
_start:
{
size_t v_sz_boxed_787_; size_t v_i_boxed_788_; lean_object* v_res_789_; 
v_sz_boxed_787_ = lean_unbox_usize(v_sz_784_);
lean_dec(v_sz_784_);
v_i_boxed_788_ = lean_unbox_usize(v_i_785_);
lean_dec(v_i_785_);
v_res_789_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0(v_sz_boxed_787_, v_i_boxed_788_, v_bs_786_);
return v_res_789_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_sectionDoc(lean_object* v_s_790_){
_start:
{
lean_object* v_compiler_791_; lean_object* v_require_792_; lean_object* v_inputs_793_; lean_object* v_blocks_794_; lean_object* v_files_795_; lean_object* v___x_796_; lean_object* v___x_797_; lean_object* v___x_798_; lean_object* v___x_799_; lean_object* v___x_800_; lean_object* v___x_801_; lean_object* v___x_802_; lean_object* v___x_803_; lean_object* v___x_804_; lean_object* v___x_805_; lean_object* v___x_806_; lean_object* v___x_807_; lean_object* v___x_808_; size_t v_sz_809_; size_t v___x_810_; lean_object* v___x_811_; lean_object* v___x_812_; lean_object* v___x_813_; lean_object* v___x_814_; lean_object* v___x_815_; lean_object* v___x_816_; lean_object* v___x_817_; lean_object* v___x_818_; lean_object* v___x_819_; lean_object* v___x_820_; lean_object* v___x_821_; lean_object* v___x_822_; lean_object* v___x_823_; lean_object* v___x_824_; 
v_compiler_791_ = lean_ctor_get(v_s_790_, 0);
lean_inc_ref(v_compiler_791_);
v_require_792_ = lean_ctor_get(v_s_790_, 1);
lean_inc_ref(v_require_792_);
v_inputs_793_ = lean_ctor_get(v_s_790_, 2);
lean_inc_ref(v_inputs_793_);
v_blocks_794_ = lean_ctor_get(v_s_790_, 3);
lean_inc_ref(v_blocks_794_);
v_files_795_ = lean_ctor_get(v_s_790_, 4);
lean_inc_ref(v_files_795_);
lean_dec_ref(v_s_790_);
v___x_796_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__0));
v___x_797_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_797_, 0, v_compiler_791_);
v___x_798_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_798_, 0, v___x_797_);
v___x_799_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_799_, 0, v___x_796_);
lean_ctor_set(v___x_799_, 1, v___x_798_);
v___x_800_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__14));
v___x_801_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v_require_792_);
v___x_802_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_802_, 0, v___x_801_);
v___x_803_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_803_, 0, v___x_800_);
lean_ctor_set(v___x_803_, 1, v___x_802_);
v___x_804_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__19));
v___x_805_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_805_, 0, v_inputs_793_);
v___x_806_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_806_, 0, v___x_805_);
v___x_807_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_807_, 0, v___x_804_);
lean_ctor_set(v___x_807_, 1, v___x_806_);
v___x_808_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__24));
v_sz_809_ = lean_array_size(v_blocks_794_);
v___x_810_ = ((size_t)0ULL);
v___x_811_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_sectionDoc_spec__0(v_sz_809_, v___x_810_, v_blocks_794_);
v___x_812_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_812_, 0, v___x_811_);
v___x_813_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_813_, 0, v___x_808_);
lean_ctor_set(v___x_813_, 1, v___x_812_);
v___x_814_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__3));
v___x_815_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Embed_instToJsonTranslateBlock_toJson_spec__0(v_files_795_);
v___x_816_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_816_, 0, v___x_815_);
v___x_817_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_817_, 0, v___x_814_);
lean_ctor_set(v___x_817_, 1, v___x_816_);
v___x_818_ = lean_box(0);
v___x_819_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_819_, 0, v___x_817_);
lean_ctor_set(v___x_819_, 1, v___x_818_);
v___x_820_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_820_, 0, v___x_813_);
lean_ctor_set(v___x_820_, 1, v___x_819_);
v___x_821_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_821_, 0, v___x_807_);
lean_ctor_set(v___x_821_, 1, v___x_820_);
v___x_822_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_822_, 0, v___x_803_);
lean_ctor_set(v___x_822_, 1, v___x_821_);
v___x_823_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_823_, 0, v___x_799_);
lean_ctor_set(v___x_823_, 1, v___x_822_);
v___x_824_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_824_, 0, v___x_823_);
return v___x_824_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___at___00Leanfran_Embed_Manifest_render_spec__0(lean_object* v_encode_825_, lean_object* v_value_826_){
_start:
{
lean_object* v___x_827_; 
lean_inc(v_value_826_);
v___x_827_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson(v_value_826_);
if (lean_obj_tag(v___x_827_) == 0)
{
lean_object* v___x_828_; 
lean_dec_ref_known(v___x_827_, 1);
lean_dec_ref(v_encode_825_);
v___x_828_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(v_value_826_);
return v___x_828_;
}
else
{
lean_object* v_a_829_; lean_object* v_doc_830_; lean_object* v___x_831_; uint8_t v___x_832_; 
v_a_829_ = lean_ctor_get(v___x_827_, 0);
lean_inc(v_a_829_);
lean_dec_ref_known(v___x_827_, 1);
v_doc_830_ = lean_apply_1(v_encode_825_, v_a_829_);
lean_inc_ref(v_doc_830_);
v___x_831_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v_doc_830_);
v___x_832_ = l___private_Lean_Data_Json_Basic_0__Lean_Json_beq_x27(v___x_831_, v_value_826_);
lean_dec(v___x_831_);
if (v___x_832_ == 0)
{
lean_object* v___x_833_; 
lean_dec_ref(v_doc_830_);
v___x_833_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_ofJson(v_value_826_);
return v___x_833_;
}
else
{
lean_dec(v_value_826_);
return v_doc_830_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___lam__0(lean_object* v___x_834_, lean_object* v___y_835_){
_start:
{
lean_object* v___x_836_; 
v___x_836_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_sectionDoc___at___00Leanfran_Embed_Manifest_render_spec__0(v___x_834_, v___y_835_);
return v___x_836_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render(lean_object* v_manifest_840_, lean_object* v_lang_841_, lean_object* v_s_842_){
_start:
{
lean_object* v___x_843_; lean_object* v___f_844_; 
v___x_843_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Manifest_0__Leanfran_Embed_Manifest_stateFile));
v___f_844_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___closed__1));
if (lean_obj_tag(v_s_842_) == 0)
{
lean_object* v___x_845_; lean_object* v___x_846_; 
v___x_845_ = lean_box(0);
v___x_846_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(v___x_843_, v_manifest_840_, v_lang_841_, v___x_845_, v___f_844_);
return v___x_846_;
}
else
{
lean_object* v_val_847_; lean_object* v___x_849_; uint8_t v_isShared_850_; uint8_t v_isSharedCheck_856_; 
v_val_847_ = lean_ctor_get(v_s_842_, 0);
v_isSharedCheck_856_ = !lean_is_exclusive(v_s_842_);
if (v_isSharedCheck_856_ == 0)
{
v___x_849_ = v_s_842_;
v_isShared_850_ = v_isSharedCheck_856_;
goto v_resetjp_848_;
}
else
{
lean_inc(v_val_847_);
lean_dec(v_s_842_);
v___x_849_ = lean_box(0);
v_isShared_850_ = v_isSharedCheck_856_;
goto v_resetjp_848_;
}
v_resetjp_848_:
{
lean_object* v___x_851_; lean_object* v___x_853_; 
v___x_851_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_sectionDoc(v_val_847_);
if (v_isShared_850_ == 0)
{
lean_ctor_set(v___x_849_, 0, v___x_851_);
v___x_853_ = v___x_849_;
goto v_reusejp_852_;
}
else
{
lean_object* v_reuseFailAlloc_855_; 
v_reuseFailAlloc_855_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_855_, 0, v___x_851_);
v___x_853_ = v_reuseFailAlloc_855_;
goto v_reusejp_852_;
}
v_reusejp_852_:
{
lean_object* v___x_854_; 
v___x_854_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_StateFile_render(v___x_843_, v_manifest_840_, v_lang_841_, v___x_853_, v___f_844_);
lean_dec_ref(v___x_853_);
return v___x_854_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render___boxed(lean_object* v_manifest_857_, lean_object* v_lang_858_, lean_object* v_s_859_){
_start:
{
lean_object* v_res_860_; 
v_res_860_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_render(v_manifest_857_, v_lang_858_, v_s_859_);
lean_dec_ref(v_manifest_857_);
return v_res_860_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Manifest_recordedHash_spec__0(lean_object* v_x_861_){
_start:
{
lean_object* v_fst_862_; lean_object* v_snd_863_; lean_object* v___x_864_; lean_object* v___x_865_; lean_object* v___x_866_; lean_object* v___x_867_; lean_object* v___x_868_; lean_object* v___x_869_; lean_object* v___x_870_; 
v_fst_862_ = lean_ctor_get(v_x_861_, 0);
lean_inc(v_fst_862_);
v_snd_863_ = lean_ctor_get(v_x_861_, 1);
lean_inc(v_snd_863_);
lean_dec_ref(v_x_861_);
v___x_864_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_864_, 0, v_fst_862_);
v___x_865_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__1_spec__2(v_snd_863_);
v___x_866_ = lean_unsigned_to_nat(2u);
v___x_867_ = lean_mk_empty_array_with_capacity(v___x_866_);
v___x_868_ = lean_array_push(v___x_867_, v___x_864_);
v___x_869_ = lean_array_push(v___x_868_, v___x_865_);
v___x_870_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_870_, 0, v___x_869_);
return v___x_870_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1(size_t v_sz_871_, size_t v_i_872_, lean_object* v_bs_873_){
_start:
{
uint8_t v___x_874_; 
v___x_874_ = lean_usize_dec_lt(v_i_872_, v_sz_871_);
if (v___x_874_ == 0)
{
return v_bs_873_;
}
else
{
lean_object* v_v_875_; lean_object* v_id_876_; lean_object* v_hash_877_; lean_object* v___x_878_; lean_object* v_bs_x27_879_; lean_object* v___x_880_; size_t v___x_881_; size_t v___x_882_; lean_object* v___x_883_; 
v_v_875_ = lean_array_uget_borrowed(v_bs_873_, v_i_872_);
v_id_876_ = lean_ctor_get(v_v_875_, 0);
lean_inc_ref(v_id_876_);
v_hash_877_ = lean_ctor_get(v_v_875_, 2);
lean_inc_ref(v_hash_877_);
v___x_878_ = lean_unsigned_to_nat(0u);
v_bs_x27_879_ = lean_array_uset(v_bs_873_, v_i_872_, v___x_878_);
v___x_880_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_880_, 0, v_id_876_);
lean_ctor_set(v___x_880_, 1, v_hash_877_);
v___x_881_ = ((size_t)1ULL);
v___x_882_ = lean_usize_add(v_i_872_, v___x_881_);
v___x_883_ = lean_array_uset(v_bs_x27_879_, v_i_872_, v___x_880_);
v_i_872_ = v___x_882_;
v_bs_873_ = v___x_883_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1___boxed(lean_object* v_sz_885_, lean_object* v_i_886_, lean_object* v_bs_887_){
_start:
{
size_t v_sz_boxed_888_; size_t v_i_boxed_889_; lean_object* v_res_890_; 
v_sz_boxed_888_ = lean_unbox_usize(v_sz_885_);
lean_dec(v_sz_885_);
v_i_boxed_889_ = lean_unbox_usize(v_i_886_);
lean_dec(v_i_886_);
v_res_890_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1(v_sz_boxed_888_, v_i_boxed_889_, v_bs_887_);
return v_res_890_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg(lean_object* v_hi_891_, lean_object* v_pivot_892_, lean_object* v_as_893_, lean_object* v_i_894_, lean_object* v_k_895_){
_start:
{
uint8_t v___x_896_; 
v___x_896_ = lean_nat_dec_lt(v_k_895_, v_hi_891_);
if (v___x_896_ == 0)
{
lean_object* v___x_897_; lean_object* v___x_898_; 
lean_dec(v_k_895_);
v___x_897_ = lean_array_fswap(v_as_893_, v_i_894_, v_hi_891_);
v___x_898_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_898_, 0, v_i_894_);
lean_ctor_set(v___x_898_, 1, v___x_897_);
return v___x_898_;
}
else
{
lean_object* v___x_899_; lean_object* v_fst_900_; lean_object* v_fst_901_; uint8_t v___x_902_; 
v___x_899_ = lean_array_fget_borrowed(v_as_893_, v_k_895_);
v_fst_900_ = lean_ctor_get(v___x_899_, 0);
v_fst_901_ = lean_ctor_get(v_pivot_892_, 0);
v___x_902_ = lean_string_dec_lt(v_fst_900_, v_fst_901_);
if (v___x_902_ == 0)
{
lean_object* v___x_903_; lean_object* v___x_904_; 
v___x_903_ = lean_unsigned_to_nat(1u);
v___x_904_ = lean_nat_add(v_k_895_, v___x_903_);
lean_dec(v_k_895_);
v_k_895_ = v___x_904_;
goto _start;
}
else
{
lean_object* v___x_906_; lean_object* v___x_907_; lean_object* v___x_908_; lean_object* v___x_909_; 
v___x_906_ = lean_array_fswap(v_as_893_, v_i_894_, v_k_895_);
v___x_907_ = lean_unsigned_to_nat(1u);
v___x_908_ = lean_nat_add(v_i_894_, v___x_907_);
lean_dec(v_i_894_);
v___x_909_ = lean_nat_add(v_k_895_, v___x_907_);
lean_dec(v_k_895_);
v_as_893_ = v___x_906_;
v_i_894_ = v___x_908_;
v_k_895_ = v___x_909_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg___boxed(lean_object* v_hi_911_, lean_object* v_pivot_912_, lean_object* v_as_913_, lean_object* v_i_914_, lean_object* v_k_915_){
_start:
{
lean_object* v_res_916_; 
v_res_916_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg(v_hi_911_, v_pivot_912_, v_as_913_, v_i_914_, v_k_915_);
lean_dec_ref(v_pivot_912_);
lean_dec(v_hi_911_);
return v_res_916_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(lean_object* v_x1_917_, lean_object* v_x2_918_){
_start:
{
lean_object* v_fst_919_; lean_object* v_fst_920_; uint8_t v___x_921_; 
v_fst_919_ = lean_ctor_get(v_x1_917_, 0);
v_fst_920_ = lean_ctor_get(v_x2_918_, 0);
v___x_921_ = lean_string_dec_lt(v_fst_919_, v_fst_920_);
return v___x_921_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0___boxed(lean_object* v_x1_922_, lean_object* v_x2_923_){
_start:
{
uint8_t v_res_924_; lean_object* v_r_925_; 
v_res_924_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(v_x1_922_, v_x2_923_);
lean_dec_ref(v_x2_923_);
lean_dec_ref(v_x1_922_);
v_r_925_ = lean_box(v_res_924_);
return v_r_925_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(lean_object* v_n_926_, lean_object* v_as_927_, lean_object* v_lo_928_, lean_object* v_hi_929_){
_start:
{
lean_object* v___y_931_; uint8_t v___x_941_; 
v___x_941_ = lean_nat_dec_lt(v_lo_928_, v_hi_929_);
if (v___x_941_ == 0)
{
lean_dec(v_lo_928_);
return v_as_927_;
}
else
{
lean_object* v___x_942_; lean_object* v___x_943_; lean_object* v_mid_944_; lean_object* v___y_946_; lean_object* v___y_952_; lean_object* v___x_957_; lean_object* v___x_958_; uint8_t v___x_959_; 
v___x_942_ = lean_nat_add(v_lo_928_, v_hi_929_);
v___x_943_ = lean_unsigned_to_nat(1u);
v_mid_944_ = lean_nat_shiftr(v___x_942_, v___x_943_);
lean_dec(v___x_942_);
v___x_957_ = lean_array_fget_borrowed(v_as_927_, v_mid_944_);
v___x_958_ = lean_array_fget_borrowed(v_as_927_, v_lo_928_);
v___x_959_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(v___x_957_, v___x_958_);
if (v___x_959_ == 0)
{
v___y_952_ = v_as_927_;
goto v___jp_951_;
}
else
{
lean_object* v___x_960_; 
v___x_960_ = lean_array_fswap(v_as_927_, v_lo_928_, v_mid_944_);
v___y_952_ = v___x_960_;
goto v___jp_951_;
}
v___jp_945_:
{
lean_object* v___x_947_; lean_object* v___x_948_; uint8_t v___x_949_; 
v___x_947_ = lean_array_fget_borrowed(v___y_946_, v_mid_944_);
v___x_948_ = lean_array_fget_borrowed(v___y_946_, v_hi_929_);
v___x_949_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(v___x_947_, v___x_948_);
if (v___x_949_ == 0)
{
lean_dec(v_mid_944_);
v___y_931_ = v___y_946_;
goto v___jp_930_;
}
else
{
lean_object* v___x_950_; 
v___x_950_ = lean_array_fswap(v___y_946_, v_mid_944_, v_hi_929_);
lean_dec(v_mid_944_);
v___y_931_ = v___x_950_;
goto v___jp_930_;
}
}
v___jp_951_:
{
lean_object* v___x_953_; lean_object* v___x_954_; uint8_t v___x_955_; 
v___x_953_ = lean_array_fget_borrowed(v___y_952_, v_hi_929_);
v___x_954_ = lean_array_fget_borrowed(v___y_952_, v_lo_928_);
v___x_955_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___lam__0(v___x_953_, v___x_954_);
if (v___x_955_ == 0)
{
v___y_946_ = v___y_952_;
goto v___jp_945_;
}
else
{
lean_object* v___x_956_; 
v___x_956_ = lean_array_fswap(v___y_952_, v_lo_928_, v_hi_929_);
v___y_946_ = v___x_956_;
goto v___jp_945_;
}
}
}
v___jp_930_:
{
lean_object* v_pivot_932_; lean_object* v___x_933_; lean_object* v_fst_934_; lean_object* v_snd_935_; uint8_t v___x_936_; 
v_pivot_932_ = lean_array_fget(v___y_931_, v_hi_929_);
lean_inc_n(v_lo_928_, 2);
v___x_933_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg(v_hi_929_, v_pivot_932_, v___y_931_, v_lo_928_, v_lo_928_);
lean_dec(v_pivot_932_);
v_fst_934_ = lean_ctor_get(v___x_933_, 0);
lean_inc(v_fst_934_);
v_snd_935_ = lean_ctor_get(v___x_933_, 1);
lean_inc(v_snd_935_);
lean_dec_ref(v___x_933_);
v___x_936_ = lean_nat_dec_le(v_hi_929_, v_fst_934_);
if (v___x_936_ == 0)
{
lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; 
v___x_937_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(v_n_926_, v_snd_935_, v_lo_928_, v_fst_934_);
v___x_938_ = lean_unsigned_to_nat(1u);
v___x_939_ = lean_nat_add(v_fst_934_, v___x_938_);
lean_dec(v_fst_934_);
v_as_927_ = v___x_937_;
v_lo_928_ = v___x_939_;
goto _start;
}
else
{
lean_dec(v_fst_934_);
lean_dec(v_lo_928_);
return v_snd_935_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg___boxed(lean_object* v_n_961_, lean_object* v_as_962_, lean_object* v_lo_963_, lean_object* v_hi_964_){
_start:
{
lean_object* v_res_965_; 
v_res_965_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(v_n_961_, v_as_962_, v_lo_963_, v_hi_964_);
lean_dec(v_hi_964_);
lean_dec(v_n_961_);
return v_res_965_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3(lean_object* v_block_966_, uint8_t v___x_967_, lean_object* v_as_968_, size_t v_i_969_, size_t v_stop_970_, lean_object* v_b_971_){
_start:
{
lean_object* v___y_973_; uint8_t v___x_977_; 
v___x_977_ = lean_usize_dec_eq(v_i_969_, v_stop_970_);
if (v___x_977_ == 0)
{
lean_object* v_functions_x3f_978_; lean_object* v___x_979_; uint8_t v___y_981_; 
v_functions_x3f_978_ = lean_ctor_get(v_block_966_, 12);
v___x_979_ = lean_array_uget_borrowed(v_as_968_, v_i_969_);
if (lean_obj_tag(v_functions_x3f_978_) == 0)
{
v___y_981_ = v___x_967_;
goto v___jp_980_;
}
else
{
lean_object* v_val_983_; lean_object* v_id_984_; uint8_t v___x_985_; 
v_val_983_ = lean_ctor_get(v_functions_x3f_978_, 0);
v_id_984_ = lean_ctor_get(v___x_979_, 0);
v___x_985_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v_val_983_, v_id_984_);
v___y_981_ = v___x_985_;
goto v___jp_980_;
}
v___jp_980_:
{
if (v___y_981_ == 0)
{
v___y_973_ = v_b_971_;
goto v___jp_972_;
}
else
{
lean_object* v___x_982_; 
lean_inc(v___x_979_);
v___x_982_ = lean_array_push(v_b_971_, v___x_979_);
v___y_973_ = v___x_982_;
goto v___jp_972_;
}
}
}
else
{
return v_b_971_;
}
v___jp_972_:
{
size_t v___x_974_; size_t v___x_975_; 
v___x_974_ = ((size_t)1ULL);
v___x_975_ = lean_usize_add(v_i_969_, v___x_974_);
v_i_969_ = v___x_975_;
v_b_971_ = v___y_973_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3___boxed(lean_object* v_block_986_, lean_object* v___x_987_, lean_object* v_as_988_, lean_object* v_i_989_, lean_object* v_stop_990_, lean_object* v_b_991_){
_start:
{
uint8_t v___x_951__boxed_992_; size_t v_i_boxed_993_; size_t v_stop_boxed_994_; lean_object* v_res_995_; 
v___x_951__boxed_992_ = lean_unbox(v___x_987_);
v_i_boxed_993_ = lean_unbox_usize(v_i_989_);
lean_dec(v_i_989_);
v_stop_boxed_994_ = lean_unbox_usize(v_stop_990_);
lean_dec(v_stop_990_);
v_res_995_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3(v_block_986_, v___x_951__boxed_992_, v_as_988_, v_i_boxed_993_, v_stop_boxed_994_, v_b_991_);
lean_dec_ref(v_as_988_);
lean_dec_ref(v_block_986_);
return v_res_995_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(lean_object* v_scan_998_, lean_object* v_late_999_, lean_object* v_block_1000_){
_start:
{
lean_object* v___y_1003_; lean_object* v___y_1004_; lean_object* v___y_1005_; lean_object* v___y_1012_; lean_object* v___y_1013_; lean_object* v___y_1014_; lean_object* v___y_1015_; lean_object* v___y_1016_; lean_object* v___y_1017_; lean_object* v___y_1020_; lean_object* v___y_1021_; lean_object* v___y_1022_; lean_object* v___y_1023_; lean_object* v___y_1024_; lean_object* v___y_1025_; lean_object* v___x_1030_; lean_object* v___x_1031_; uint8_t v___x_1032_; 
v___x_1030_ = lean_unsigned_to_nat(0u);
v___x_1031_ = lean_array_get_size(v_late_999_);
v___x_1032_ = lean_nat_dec_lt(v___x_1030_, v___x_1031_);
if (v___x_1032_ == 0)
{
lean_dec_ref(v_scan_998_);
goto v___jp_1027_;
}
else
{
if (v___x_1032_ == 0)
{
lean_dec_ref(v_scan_998_);
goto v___jp_1027_;
}
else
{
size_t v___x_1033_; size_t v___x_1034_; uint8_t v___x_1035_; 
v___x_1033_ = ((size_t)0ULL);
v___x_1034_ = lean_usize_of_nat(v___x_1031_);
v___x_1035_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_early_spec__0(v_block_1000_, v_late_999_, v___x_1033_, v___x_1034_);
if (v___x_1035_ == 0)
{
lean_dec_ref(v_scan_998_);
goto v___jp_1027_;
}
else
{
lean_object* v_functions_1036_; lean_object* v_proofInputs_1037_; lean_object* v___y_1039_; lean_object* v___x_1048_; lean_object* v___x_1049_; uint8_t v___x_1050_; 
v_functions_1036_ = lean_ctor_get(v_scan_998_, 7);
lean_inc_ref(v_functions_1036_);
v_proofInputs_1037_ = lean_ctor_get(v_scan_998_, 9);
lean_inc_ref(v_proofInputs_1037_);
lean_dec_ref(v_scan_998_);
v___x_1048_ = lean_array_get_size(v_functions_1036_);
v___x_1049_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___closed__0));
v___x_1050_ = lean_nat_dec_lt(v___x_1030_, v___x_1048_);
if (v___x_1050_ == 0)
{
lean_dec_ref(v_functions_1036_);
v___y_1039_ = v___x_1049_;
goto v___jp_1038_;
}
else
{
uint8_t v___x_1051_; 
v___x_1051_ = lean_nat_dec_le(v___x_1048_, v___x_1048_);
if (v___x_1051_ == 0)
{
if (v___x_1050_ == 0)
{
lean_dec_ref(v_functions_1036_);
v___y_1039_ = v___x_1049_;
goto v___jp_1038_;
}
else
{
size_t v___x_1052_; lean_object* v___x_1053_; 
v___x_1052_ = lean_usize_of_nat(v___x_1048_);
v___x_1053_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3(v_block_1000_, v___x_1035_, v_functions_1036_, v___x_1033_, v___x_1052_, v___x_1049_);
lean_dec_ref(v_functions_1036_);
v___y_1039_ = v___x_1053_;
goto v___jp_1038_;
}
}
else
{
size_t v___x_1054_; lean_object* v___x_1055_; 
v___x_1054_ = lean_usize_of_nat(v___x_1048_);
v___x_1055_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_recordedHash_spec__3(v_block_1000_, v___x_1035_, v_functions_1036_, v___x_1033_, v___x_1054_, v___x_1049_);
lean_dec_ref(v_functions_1036_);
v___y_1039_ = v___x_1055_;
goto v___jp_1038_;
}
}
v___jp_1038_:
{
lean_object* v_hash_1040_; size_t v_sz_1041_; lean_object* v___x_1042_; lean_object* v___x_1043_; uint8_t v___x_1044_; 
v_hash_1040_ = lean_ctor_get(v_block_1000_, 9);
lean_inc_ref(v_hash_1040_);
lean_dec_ref(v_block_1000_);
v_sz_1041_ = lean_array_size(v___y_1039_);
v___x_1042_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_recordedHash_spec__1(v_sz_1041_, v___x_1033_, v___y_1039_);
v___x_1043_ = lean_array_get_size(v___x_1042_);
v___x_1044_ = lean_nat_dec_eq(v___x_1043_, v___x_1030_);
if (v___x_1044_ == 0)
{
lean_object* v___x_1045_; lean_object* v___x_1046_; uint8_t v___x_1047_; 
v___x_1045_ = lean_unsigned_to_nat(1u);
v___x_1046_ = lean_nat_sub(v___x_1043_, v___x_1045_);
v___x_1047_ = lean_nat_dec_le(v___x_1030_, v___x_1046_);
if (v___x_1047_ == 0)
{
lean_inc(v___x_1046_);
v___y_1020_ = v___x_1043_;
v___y_1021_ = v_hash_1040_;
v___y_1022_ = v___x_1046_;
v___y_1023_ = v___x_1042_;
v___y_1024_ = v_proofInputs_1037_;
v___y_1025_ = v___x_1046_;
goto v___jp_1019_;
}
else
{
v___y_1020_ = v___x_1043_;
v___y_1021_ = v_hash_1040_;
v___y_1022_ = v___x_1046_;
v___y_1023_ = v___x_1042_;
v___y_1024_ = v_proofInputs_1037_;
v___y_1025_ = v___x_1030_;
goto v___jp_1019_;
}
}
else
{
v___y_1003_ = v_hash_1040_;
v___y_1004_ = v_proofInputs_1037_;
v___y_1005_ = v___x_1042_;
goto v___jp_1002_;
}
}
}
}
}
v___jp_1002_:
{
lean_object* v___x_1006_; lean_object* v___x_1007_; lean_object* v___x_1008_; lean_object* v___x_1009_; lean_object* v___x_1010_; 
v___x_1006_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1006_, 0, v___y_1004_);
lean_ctor_set(v___x_1006_, 1, v___y_1005_);
v___x_1007_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1007_, 0, v___y_1003_);
lean_ctor_set(v___x_1007_, 1, v___x_1006_);
v___x_1008_ = lp_leanfran_x2dcpp_Lean_Prod_toJson___at___00Leanfran_Embed_Manifest_recordedHash_spec__0(v___x_1007_);
v___x_1009_ = l_Lean_Json_compress(v___x_1008_);
v___x_1010_ = lp_leanfran_x2dcpp_Leanfran_Embed_sha256(v___x_1009_);
return v___x_1010_;
}
v___jp_1011_:
{
lean_object* v___x_1018_; 
v___x_1018_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(v___y_1012_, v___y_1015_, v___y_1014_, v___y_1017_);
lean_dec(v___y_1017_);
lean_dec(v___y_1012_);
v___y_1003_ = v___y_1013_;
v___y_1004_ = v___y_1016_;
v___y_1005_ = v___x_1018_;
goto v___jp_1002_;
}
v___jp_1019_:
{
uint8_t v___x_1026_; 
v___x_1026_ = lean_nat_dec_le(v___y_1025_, v___y_1022_);
if (v___x_1026_ == 0)
{
lean_dec(v___y_1022_);
lean_inc(v___y_1025_);
v___y_1012_ = v___y_1020_;
v___y_1013_ = v___y_1021_;
v___y_1014_ = v___y_1025_;
v___y_1015_ = v___y_1023_;
v___y_1016_ = v___y_1024_;
v___y_1017_ = v___y_1025_;
goto v___jp_1011_;
}
else
{
v___y_1012_ = v___y_1020_;
v___y_1013_ = v___y_1021_;
v___y_1014_ = v___y_1025_;
v___y_1015_ = v___y_1023_;
v___y_1016_ = v___y_1024_;
v___y_1017_ = v___y_1022_;
goto v___jp_1011_;
}
}
v___jp_1027_:
{
lean_object* v_hash_1028_; lean_object* v___x_1029_; 
v_hash_1028_ = lean_ctor_get(v_block_1000_, 9);
lean_inc_ref(v_hash_1028_);
lean_dec_ref(v_block_1000_);
v___x_1029_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1029_, 0, v_hash_1028_);
return v___x_1029_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash___boxed(lean_object* v_scan_1056_, lean_object* v_late_1057_, lean_object* v_block_1058_, lean_object* v_a_1059_){
_start:
{
lean_object* v_res_1060_; 
v_res_1060_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(v_scan_1056_, v_late_1057_, v_block_1058_);
lean_dec_ref(v_late_1057_);
return v_res_1060_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2(lean_object* v_n_1061_, lean_object* v_as_1062_, lean_object* v_lo_1063_, lean_object* v_hi_1064_, lean_object* v_w_1065_, lean_object* v_hlo_1066_, lean_object* v_hhi_1067_){
_start:
{
lean_object* v___x_1068_; 
v___x_1068_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___redArg(v_n_1061_, v_as_1062_, v_lo_1063_, v_hi_1064_);
return v___x_1068_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2___boxed(lean_object* v_n_1069_, lean_object* v_as_1070_, lean_object* v_lo_1071_, lean_object* v_hi_1072_, lean_object* v_w_1073_, lean_object* v_hlo_1074_, lean_object* v_hhi_1075_){
_start:
{
lean_object* v_res_1076_; 
v_res_1076_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2(v_n_1069_, v_as_1070_, v_lo_1071_, v_hi_1072_, v_w_1073_, v_hlo_1074_, v_hhi_1075_);
lean_dec(v_hi_1072_);
lean_dec(v_n_1069_);
return v_res_1076_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2(lean_object* v_n_1077_, lean_object* v_lo_1078_, lean_object* v_hi_1079_, lean_object* v_hhi_1080_, lean_object* v_pivot_1081_, lean_object* v_as_1082_, lean_object* v_i_1083_, lean_object* v_k_1084_, lean_object* v_ilo_1085_, lean_object* v_ik_1086_, lean_object* v_w_1087_){
_start:
{
lean_object* v___x_1088_; 
v___x_1088_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___redArg(v_hi_1079_, v_pivot_1081_, v_as_1082_, v_i_1083_, v_k_1084_);
return v___x_1088_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2___boxed(lean_object* v_n_1089_, lean_object* v_lo_1090_, lean_object* v_hi_1091_, lean_object* v_hhi_1092_, lean_object* v_pivot_1093_, lean_object* v_as_1094_, lean_object* v_i_1095_, lean_object* v_k_1096_, lean_object* v_ilo_1097_, lean_object* v_ik_1098_, lean_object* v_w_1099_){
_start:
{
lean_object* v_res_1100_; 
v_res_1100_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_recordedHash_spec__2_spec__2(v_n_1089_, v_lo_1090_, v_hi_1091_, v_hhi_1092_, v_pivot_1093_, v_as_1094_, v_i_1095_, v_k_1096_, v_ilo_1097_, v_ik_1098_, v_w_1099_);
lean_dec_ref(v_pivot_1093_);
lean_dec(v_hi_1091_);
lean_dec(v_lo_1090_);
lean_dec(v_n_1089_);
return v_res_1100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text(lean_object* v_row_1102_){
_start:
{
lean_object* v_name_1103_; lean_object* v_status_1104_; lean_object* v_file_x3f_1105_; lean_object* v___x_1106_; lean_object* v___x_1107_; lean_object* v___x_1108_; 
v_name_1103_ = lean_ctor_get(v_row_1102_, 0);
lean_inc_ref(v_name_1103_);
v_status_1104_ = lean_ctor_get(v_row_1102_, 1);
lean_inc_ref(v_status_1104_);
v_file_x3f_1105_ = lean_ctor_get(v_row_1102_, 2);
lean_inc(v_file_x3f_1105_);
lean_dec_ref(v_row_1102_);
v___x_1106_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instFromJsonSection_fromJson___closed__12));
v___x_1107_ = lean_string_append(v_name_1103_, v___x_1106_);
v___x_1108_ = lean_string_append(v___x_1107_, v_status_1104_);
lean_dec_ref(v_status_1104_);
if (lean_obj_tag(v_file_x3f_1105_) == 0)
{
return v___x_1108_;
}
else
{
lean_object* v_val_1109_; lean_object* v___x_1110_; lean_object* v___x_1111_; lean_object* v___x_1112_; 
v_val_1109_ = lean_ctor_get(v_file_x3f_1105_, 0);
lean_inc(v_val_1109_);
lean_dec_ref_known(v_file_x3f_1105_, 1);
v___x_1110_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockRow_text___closed__0));
v___x_1111_ = lean_string_append(v___x_1110_, v_val_1109_);
lean_dec(v_val_1109_);
v___x_1112_ = lean_string_append(v___x_1108_, v___x_1111_);
lean_dec_ref(v___x_1111_);
return v___x_1112_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0(lean_object* v_row_1116_){
_start:
{
lean_object* v___y_1118_; lean_object* v___y_1119_; lean_object* v_name_1122_; lean_object* v_status_1123_; lean_object* v_file_x3f_1124_; uint8_t v_changed_1125_; lean_object* v___x_1126_; lean_object* v___x_1127_; lean_object* v___x_1128_; lean_object* v___x_1129_; lean_object* v___x_1130_; lean_object* v___x_1131_; lean_object* v___x_1132_; lean_object* v___x_1133_; lean_object* v___x_1134_; lean_object* v___y_1136_; 
v_name_1122_ = lean_ctor_get(v_row_1116_, 0);
lean_inc_ref(v_name_1122_);
v_status_1123_ = lean_ctor_get(v_row_1116_, 1);
lean_inc_ref(v_status_1123_);
v_file_x3f_1124_ = lean_ctor_get(v_row_1116_, 2);
lean_inc(v_file_x3f_1124_);
v_changed_1125_ = lean_ctor_get_uint8(v_row_1116_, sizeof(void*)*3);
lean_dec_ref(v_row_1116_);
v___x_1126_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_BlockEntry_doc___closed__0));
v___x_1127_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1127_, 0, v_name_1122_);
v___x_1128_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1128_, 0, v___x_1126_);
lean_ctor_set(v___x_1128_, 1, v___x_1127_);
v___x_1129_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__0));
v___x_1130_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1130_, 0, v_status_1123_);
v___x_1131_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1131_, 0, v___x_1129_);
lean_ctor_set(v___x_1131_, 1, v___x_1130_);
v___x_1132_ = lean_box(0);
v___x_1133_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1133_, 0, v___x_1131_);
lean_ctor_set(v___x_1133_, 1, v___x_1132_);
v___x_1134_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1134_, 0, v___x_1128_);
lean_ctor_set(v___x_1134_, 1, v___x_1133_);
if (lean_obj_tag(v_file_x3f_1124_) == 0)
{
v___y_1136_ = v___x_1132_;
goto v___jp_1135_;
}
else
{
lean_object* v_val_1142_; lean_object* v___x_1144_; uint8_t v_isShared_1145_; uint8_t v_isSharedCheck_1152_; 
v_val_1142_ = lean_ctor_get(v_file_x3f_1124_, 0);
v_isSharedCheck_1152_ = !lean_is_exclusive(v_file_x3f_1124_);
if (v_isSharedCheck_1152_ == 0)
{
v___x_1144_ = v_file_x3f_1124_;
v_isShared_1145_ = v_isSharedCheck_1152_;
goto v_resetjp_1143_;
}
else
{
lean_inc(v_val_1142_);
lean_dec(v_file_x3f_1124_);
v___x_1144_ = lean_box(0);
v_isShared_1145_ = v_isSharedCheck_1152_;
goto v_resetjp_1143_;
}
v_resetjp_1143_:
{
lean_object* v___x_1146_; lean_object* v___x_1148_; 
v___x_1146_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__2));
if (v_isShared_1145_ == 0)
{
lean_ctor_set_tag(v___x_1144_, 3);
v___x_1148_ = v___x_1144_;
goto v_reusejp_1147_;
}
else
{
lean_object* v_reuseFailAlloc_1151_; 
v_reuseFailAlloc_1151_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1151_, 0, v_val_1142_);
v___x_1148_ = v_reuseFailAlloc_1151_;
goto v_reusejp_1147_;
}
v_reusejp_1147_:
{
lean_object* v___x_1149_; lean_object* v___x_1150_; 
v___x_1149_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1149_, 0, v___x_1146_);
lean_ctor_set(v___x_1149_, 1, v___x_1148_);
v___x_1150_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1150_, 0, v___x_1149_);
lean_ctor_set(v___x_1150_, 1, v___x_1132_);
v___y_1136_ = v___x_1150_;
goto v___jp_1135_;
}
}
}
v___jp_1117_:
{
lean_object* v___x_1120_; lean_object* v___x_1121_; 
v___x_1120_ = l_List_appendTR___redArg(v___y_1118_, v___y_1119_);
v___x_1121_ = l_Lean_Json_mkObj(v___x_1120_);
lean_dec(v___x_1120_);
return v___x_1121_;
}
v___jp_1135_:
{
lean_object* v___x_1137_; 
v___x_1137_ = l_List_appendTR___redArg(v___x_1134_, v___y_1136_);
if (v_changed_1125_ == 0)
{
v___y_1118_ = v___x_1137_;
v___y_1119_ = v___x_1132_;
goto v___jp_1117_;
}
else
{
lean_object* v___x_1138_; lean_object* v___x_1139_; lean_object* v___x_1140_; lean_object* v___x_1141_; 
v___x_1138_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_instToJsonBlockRow___lam__0___closed__1));
v___x_1139_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_1139_, 0, v_changed_1125_);
v___x_1140_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1140_, 0, v___x_1138_);
lean_ctor_set(v___x_1140_, 1, v___x_1139_);
v___x_1141_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1141_, 0, v___x_1140_);
lean_ctor_set(v___x_1141_, 1, v___x_1132_);
v___y_1118_ = v___x_1137_;
v___y_1119_ = v___x_1141_;
goto v___jp_1117_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6(lean_object* v_root_1156_, lean_object* v___x_1157_, lean_object* v_as_1158_, size_t v_sz_1159_, size_t v_i_1160_, lean_object* v_b_1161_){
_start:
{
lean_object* v_a_1164_; uint8_t v___x_1168_; 
v___x_1168_ = lean_usize_dec_lt(v_i_1160_, v_sz_1159_);
if (v___x_1168_ == 0)
{
lean_object* v___x_1169_; 
lean_dec_ref(v_root_1156_);
v___x_1169_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1169_, 0, v_b_1161_);
return v___x_1169_;
}
else
{
lean_object* v_a_1170_; lean_object* v___x_1171_; uint8_t v___x_1172_; uint8_t v___x_1173_; 
v_a_1170_ = lean_array_uget_borrowed(v_as_1158_, v_i_1160_);
lean_inc(v_a_1170_);
lean_inc_ref(v_root_1156_);
v___x_1171_ = l_System_FilePath_join(v_root_1156_, v_a_1170_);
v___x_1172_ = l_System_FilePath_pathExists(v___x_1171_);
lean_dec_ref(v___x_1171_);
v___x_1173_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v___x_1157_, v_a_1170_);
if (v___x_1173_ == 0)
{
if (v___x_1172_ == 0)
{
v_a_1164_ = v_b_1161_;
goto v___jp_1163_;
}
else
{
lean_object* v___x_1174_; lean_object* v___x_1175_; lean_object* v___x_1176_; lean_object* v___x_1177_; 
v___x_1174_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___closed__0));
v___x_1175_ = lean_box(0);
lean_inc(v_a_1170_);
v___x_1176_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1176_, 0, v_a_1170_);
lean_ctor_set(v___x_1176_, 1, v___x_1174_);
lean_ctor_set(v___x_1176_, 2, v___x_1175_);
lean_ctor_set_uint8(v___x_1176_, sizeof(void*)*3, v___x_1173_);
v___x_1177_ = lean_array_push(v_b_1161_, v___x_1176_);
v_a_1164_ = v___x_1177_;
goto v___jp_1163_;
}
}
else
{
v_a_1164_ = v_b_1161_;
goto v___jp_1163_;
}
}
v___jp_1163_:
{
size_t v___x_1165_; size_t v___x_1166_; 
v___x_1165_ = ((size_t)1ULL);
v___x_1166_ = lean_usize_add(v_i_1160_, v___x_1165_);
v_i_1160_ = v___x_1166_;
v_b_1161_ = v_a_1164_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___boxed(lean_object* v_root_1178_, lean_object* v___x_1179_, lean_object* v_as_1180_, lean_object* v_sz_1181_, lean_object* v_i_1182_, lean_object* v_b_1183_, lean_object* v___y_1184_){
_start:
{
size_t v_sz_boxed_1185_; size_t v_i_boxed_1186_; lean_object* v_res_1187_; 
v_sz_boxed_1185_ = lean_unbox_usize(v_sz_1181_);
lean_dec(v_sz_1181_);
v_i_boxed_1186_ = lean_unbox_usize(v_i_1182_);
lean_dec(v_i_1182_);
v_res_1187_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6(v_root_1178_, v___x_1179_, v_as_1180_, v_sz_boxed_1185_, v_i_boxed_1186_, v_b_1183_);
lean_dec_ref(v_as_1180_);
lean_dec_ref(v___x_1179_);
return v_res_1187_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg(lean_object* v_hi_1188_, lean_object* v_pivot_1189_, lean_object* v_as_1190_, lean_object* v_i_1191_, lean_object* v_k_1192_){
_start:
{
uint8_t v___x_1193_; 
v___x_1193_ = lean_nat_dec_lt(v_k_1192_, v_hi_1188_);
if (v___x_1193_ == 0)
{
lean_object* v___x_1194_; lean_object* v___x_1195_; 
lean_dec(v_k_1192_);
v___x_1194_ = lean_array_fswap(v_as_1190_, v_i_1191_, v_hi_1188_);
v___x_1195_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1195_, 0, v_i_1191_);
lean_ctor_set(v___x_1195_, 1, v___x_1194_);
return v___x_1195_;
}
else
{
lean_object* v___x_1196_; lean_object* v_name_1197_; lean_object* v_name_1198_; uint8_t v___x_1199_; 
v___x_1196_ = lean_array_fget_borrowed(v_as_1190_, v_k_1192_);
v_name_1197_ = lean_ctor_get(v___x_1196_, 0);
v_name_1198_ = lean_ctor_get(v_pivot_1189_, 0);
v___x_1199_ = lean_string_dec_lt(v_name_1197_, v_name_1198_);
if (v___x_1199_ == 0)
{
lean_object* v___x_1200_; lean_object* v___x_1201_; 
v___x_1200_ = lean_unsigned_to_nat(1u);
v___x_1201_ = lean_nat_add(v_k_1192_, v___x_1200_);
lean_dec(v_k_1192_);
v_k_1192_ = v___x_1201_;
goto _start;
}
else
{
lean_object* v___x_1203_; lean_object* v___x_1204_; lean_object* v___x_1205_; lean_object* v___x_1206_; 
v___x_1203_ = lean_array_fswap(v_as_1190_, v_i_1191_, v_k_1192_);
v___x_1204_ = lean_unsigned_to_nat(1u);
v___x_1205_ = lean_nat_add(v_i_1191_, v___x_1204_);
lean_dec(v_i_1191_);
v___x_1206_ = lean_nat_add(v_k_1192_, v___x_1204_);
lean_dec(v_k_1192_);
v_as_1190_ = v___x_1203_;
v_i_1191_ = v___x_1205_;
v_k_1192_ = v___x_1206_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg___boxed(lean_object* v_hi_1208_, lean_object* v_pivot_1209_, lean_object* v_as_1210_, lean_object* v_i_1211_, lean_object* v_k_1212_){
_start:
{
lean_object* v_res_1213_; 
v_res_1213_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg(v_hi_1208_, v_pivot_1209_, v_as_1210_, v_i_1211_, v_k_1212_);
lean_dec_ref(v_pivot_1209_);
lean_dec(v_hi_1208_);
return v_res_1213_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(lean_object* v_x1_1214_, lean_object* v_x2_1215_){
_start:
{
lean_object* v_name_1216_; lean_object* v_name_1217_; uint8_t v___x_1218_; 
v_name_1216_ = lean_ctor_get(v_x1_1214_, 0);
v_name_1217_ = lean_ctor_get(v_x2_1215_, 0);
v___x_1218_ = lean_string_dec_lt(v_name_1216_, v_name_1217_);
return v___x_1218_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0___boxed(lean_object* v_x1_1219_, lean_object* v_x2_1220_){
_start:
{
uint8_t v_res_1221_; lean_object* v_r_1222_; 
v_res_1221_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(v_x1_1219_, v_x2_1220_);
lean_dec_ref(v_x2_1220_);
lean_dec_ref(v_x1_1219_);
v_r_1222_ = lean_box(v_res_1221_);
return v_r_1222_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(lean_object* v_n_1223_, lean_object* v_as_1224_, lean_object* v_lo_1225_, lean_object* v_hi_1226_){
_start:
{
lean_object* v___y_1228_; uint8_t v___x_1238_; 
v___x_1238_ = lean_nat_dec_lt(v_lo_1225_, v_hi_1226_);
if (v___x_1238_ == 0)
{
lean_dec(v_lo_1225_);
return v_as_1224_;
}
else
{
lean_object* v___x_1239_; lean_object* v___x_1240_; lean_object* v_mid_1241_; lean_object* v___y_1243_; lean_object* v___y_1249_; lean_object* v___x_1254_; lean_object* v___x_1255_; uint8_t v___x_1256_; 
v___x_1239_ = lean_nat_add(v_lo_1225_, v_hi_1226_);
v___x_1240_ = lean_unsigned_to_nat(1u);
v_mid_1241_ = lean_nat_shiftr(v___x_1239_, v___x_1240_);
lean_dec(v___x_1239_);
v___x_1254_ = lean_array_fget_borrowed(v_as_1224_, v_mid_1241_);
v___x_1255_ = lean_array_fget_borrowed(v_as_1224_, v_lo_1225_);
v___x_1256_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(v___x_1254_, v___x_1255_);
if (v___x_1256_ == 0)
{
v___y_1249_ = v_as_1224_;
goto v___jp_1248_;
}
else
{
lean_object* v___x_1257_; 
v___x_1257_ = lean_array_fswap(v_as_1224_, v_lo_1225_, v_mid_1241_);
v___y_1249_ = v___x_1257_;
goto v___jp_1248_;
}
v___jp_1242_:
{
lean_object* v___x_1244_; lean_object* v___x_1245_; uint8_t v___x_1246_; 
v___x_1244_ = lean_array_fget_borrowed(v___y_1243_, v_mid_1241_);
v___x_1245_ = lean_array_fget_borrowed(v___y_1243_, v_hi_1226_);
v___x_1246_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(v___x_1244_, v___x_1245_);
if (v___x_1246_ == 0)
{
lean_dec(v_mid_1241_);
v___y_1228_ = v___y_1243_;
goto v___jp_1227_;
}
else
{
lean_object* v___x_1247_; 
v___x_1247_ = lean_array_fswap(v___y_1243_, v_mid_1241_, v_hi_1226_);
lean_dec(v_mid_1241_);
v___y_1228_ = v___x_1247_;
goto v___jp_1227_;
}
}
v___jp_1248_:
{
lean_object* v___x_1250_; lean_object* v___x_1251_; uint8_t v___x_1252_; 
v___x_1250_ = lean_array_fget_borrowed(v___y_1249_, v_hi_1226_);
v___x_1251_ = lean_array_fget_borrowed(v___y_1249_, v_lo_1225_);
v___x_1252_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___lam__0(v___x_1250_, v___x_1251_);
if (v___x_1252_ == 0)
{
v___y_1243_ = v___y_1249_;
goto v___jp_1242_;
}
else
{
lean_object* v___x_1253_; 
v___x_1253_ = lean_array_fswap(v___y_1249_, v_lo_1225_, v_hi_1226_);
v___y_1243_ = v___x_1253_;
goto v___jp_1242_;
}
}
}
v___jp_1227_:
{
lean_object* v_pivot_1229_; lean_object* v___x_1230_; lean_object* v_fst_1231_; lean_object* v_snd_1232_; uint8_t v___x_1233_; 
v_pivot_1229_ = lean_array_fget(v___y_1228_, v_hi_1226_);
lean_inc_n(v_lo_1225_, 2);
v___x_1230_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg(v_hi_1226_, v_pivot_1229_, v___y_1228_, v_lo_1225_, v_lo_1225_);
lean_dec(v_pivot_1229_);
v_fst_1231_ = lean_ctor_get(v___x_1230_, 0);
lean_inc(v_fst_1231_);
v_snd_1232_ = lean_ctor_get(v___x_1230_, 1);
lean_inc(v_snd_1232_);
lean_dec_ref(v___x_1230_);
v___x_1233_ = lean_nat_dec_le(v_hi_1226_, v_fst_1231_);
if (v___x_1233_ == 0)
{
lean_object* v___x_1234_; lean_object* v___x_1235_; lean_object* v___x_1236_; 
v___x_1234_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(v_n_1223_, v_snd_1232_, v_lo_1225_, v_fst_1231_);
v___x_1235_ = lean_unsigned_to_nat(1u);
v___x_1236_ = lean_nat_add(v_fst_1231_, v___x_1235_);
lean_dec(v_fst_1231_);
v_as_1224_ = v___x_1234_;
v_lo_1225_ = v___x_1236_;
goto _start;
}
else
{
lean_dec(v_fst_1231_);
lean_dec(v_lo_1225_);
return v_snd_1232_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg___boxed(lean_object* v_n_1258_, lean_object* v_as_1259_, lean_object* v_lo_1260_, lean_object* v_hi_1261_){
_start:
{
lean_object* v_res_1262_; 
v_res_1262_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(v_n_1258_, v_as_1259_, v_lo_1260_, v_hi_1261_);
lean_dec(v_hi_1261_);
lean_dec(v_n_1258_);
return v_res_1262_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3(lean_object* v_a_1263_, lean_object* v_as_1264_, size_t v_i_1265_, size_t v_stop_1266_){
_start:
{
uint8_t v___x_1267_; 
v___x_1267_ = lean_usize_dec_eq(v_i_1265_, v_stop_1266_);
if (v___x_1267_ == 0)
{
lean_object* v___x_1268_; lean_object* v_name_1269_; lean_object* v_name_1270_; uint8_t v___x_1271_; 
v___x_1268_ = lean_array_uget_borrowed(v_as_1264_, v_i_1265_);
v_name_1269_ = lean_ctor_get(v___x_1268_, 0);
v_name_1270_ = lean_ctor_get(v_a_1263_, 0);
v___x_1271_ = lean_string_dec_eq(v_name_1269_, v_name_1270_);
if (v___x_1271_ == 0)
{
size_t v___x_1272_; size_t v___x_1273_; 
v___x_1272_ = ((size_t)1ULL);
v___x_1273_ = lean_usize_add(v_i_1265_, v___x_1272_);
v_i_1265_ = v___x_1273_;
goto _start;
}
else
{
return v___x_1271_;
}
}
else
{
uint8_t v___x_1275_; 
v___x_1275_ = 0;
return v___x_1275_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3___boxed(lean_object* v_a_1276_, lean_object* v_as_1277_, lean_object* v_i_1278_, lean_object* v_stop_1279_){
_start:
{
size_t v_i_boxed_1280_; size_t v_stop_boxed_1281_; uint8_t v_res_1282_; lean_object* v_r_1283_; 
v_i_boxed_1280_ = lean_unbox_usize(v_i_1278_);
lean_dec(v_i_1278_);
v_stop_boxed_1281_ = lean_unbox_usize(v_stop_1279_);
lean_dec(v_stop_1279_);
v_res_1282_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3(v_a_1276_, v_as_1277_, v_i_boxed_1280_, v_stop_boxed_1281_);
lean_dec_ref(v_as_1277_);
lean_dec_ref(v_a_1276_);
v_r_1283_ = lean_box(v_res_1282_);
return v_r_1283_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10(lean_object* v_scan_1284_, lean_object* v___x_1285_, lean_object* v_as_1286_, size_t v_sz_1287_, size_t v_i_1288_, lean_object* v_b_1289_){
_start:
{
lean_object* v_a_1292_; uint8_t v___x_1296_; 
v___x_1296_ = lean_usize_dec_lt(v_i_1288_, v_sz_1287_);
if (v___x_1296_ == 0)
{
lean_object* v___x_1297_; 
v___x_1297_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1297_, 0, v_b_1289_);
return v___x_1297_;
}
else
{
lean_object* v_scope_1298_; lean_object* v_a_1299_; uint8_t v___y_1301_; lean_object* v_source_1308_; uint8_t v___x_1309_; 
v_scope_1298_ = lean_ctor_get(v_scan_1284_, 0);
v_a_1299_ = lean_array_uget_borrowed(v_as_1286_, v_i_1288_);
v_source_1308_ = lean_ctor_get(v_a_1299_, 1);
v___x_1309_ = lp_leanfran_x2dcpp_Leanfran_Embed_inScope(v_scope_1298_, v_source_1308_);
if (v___x_1309_ == 0)
{
v___y_1301_ = v___x_1309_;
goto v___jp_1300_;
}
else
{
lean_object* v___x_1310_; lean_object* v___x_1311_; uint8_t v___x_1312_; 
v___x_1310_ = lean_unsigned_to_nat(0u);
v___x_1311_ = lean_array_get_size(v___x_1285_);
v___x_1312_ = lean_nat_dec_lt(v___x_1310_, v___x_1311_);
if (v___x_1312_ == 0)
{
v___y_1301_ = v___x_1309_;
goto v___jp_1300_;
}
else
{
if (v___x_1312_ == 0)
{
v___y_1301_ = v___x_1309_;
goto v___jp_1300_;
}
else
{
size_t v___x_1313_; size_t v___x_1314_; uint8_t v___x_1315_; 
v___x_1313_ = ((size_t)0ULL);
v___x_1314_ = lean_usize_of_nat(v___x_1311_);
v___x_1315_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Manifest_blockStatus_spec__3(v_a_1299_, v___x_1285_, v___x_1313_, v___x_1314_);
if (v___x_1315_ == 0)
{
v___y_1301_ = v___x_1309_;
goto v___jp_1300_;
}
else
{
v_a_1292_ = v_b_1289_;
goto v___jp_1291_;
}
}
}
}
v___jp_1300_:
{
if (v___y_1301_ == 0)
{
v_a_1292_ = v_b_1289_;
goto v___jp_1291_;
}
else
{
lean_object* v_name_1302_; lean_object* v___x_1303_; lean_object* v___x_1304_; uint8_t v___x_1305_; lean_object* v___x_1306_; lean_object* v___x_1307_; 
v_name_1302_ = lean_ctor_get(v_a_1299_, 0);
v___x_1303_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6___closed__0));
v___x_1304_ = lean_box(0);
v___x_1305_ = 0;
lean_inc_ref(v_name_1302_);
v___x_1306_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1306_, 0, v_name_1302_);
lean_ctor_set(v___x_1306_, 1, v___x_1303_);
lean_ctor_set(v___x_1306_, 2, v___x_1304_);
lean_ctor_set_uint8(v___x_1306_, sizeof(void*)*3, v___x_1305_);
v___x_1307_ = lean_array_push(v_b_1289_, v___x_1306_);
v_a_1292_ = v___x_1307_;
goto v___jp_1291_;
}
}
}
v___jp_1291_:
{
size_t v___x_1293_; size_t v___x_1294_; 
v___x_1293_ = ((size_t)1ULL);
v___x_1294_ = lean_usize_add(v_i_1288_, v___x_1293_);
v_i_1288_ = v___x_1294_;
v_b_1289_ = v_a_1292_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10___boxed(lean_object* v_scan_1316_, lean_object* v___x_1317_, lean_object* v_as_1318_, lean_object* v_sz_1319_, lean_object* v_i_1320_, lean_object* v_b_1321_, lean_object* v___y_1322_){
_start:
{
size_t v_sz_boxed_1323_; size_t v_i_boxed_1324_; lean_object* v_res_1325_; 
v_sz_boxed_1323_ = lean_unbox_usize(v_sz_1319_);
lean_dec(v_sz_1319_);
v_i_boxed_1324_ = lean_unbox_usize(v_i_1320_);
lean_dec(v_i_1320_);
v_res_1325_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10(v_scan_1316_, v___x_1317_, v_as_1318_, v_sz_boxed_1323_, v_i_boxed_1324_, v_b_1321_);
lean_dec_ref(v_as_1318_);
lean_dec_ref(v___x_1317_);
lean_dec_ref(v_scan_1316_);
return v_res_1325_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6(lean_object* v_as_1326_, size_t v_i_1327_, size_t v_stop_1328_, lean_object* v_b_1329_){
_start:
{
lean_object* v___y_1331_; uint8_t v___x_1335_; 
v___x_1335_ = lean_usize_dec_eq(v_i_1327_, v_stop_1328_);
if (v___x_1335_ == 0)
{
lean_object* v___x_1336_; lean_object* v_output_1337_; 
v___x_1336_ = lean_array_uget_borrowed(v_as_1326_, v_i_1327_);
v_output_1337_ = lean_ctor_get(v___x_1336_, 11);
if (lean_obj_tag(v_output_1337_) == 0)
{
v___y_1331_ = v_b_1329_;
goto v___jp_1330_;
}
else
{
lean_object* v_path_1338_; lean_object* v___x_1339_; 
v_path_1338_ = lean_ctor_get(v_output_1337_, 0);
lean_inc_ref(v_path_1338_);
v___x_1339_ = lean_array_push(v_b_1329_, v_path_1338_);
v___y_1331_ = v___x_1339_;
goto v___jp_1330_;
}
}
else
{
return v_b_1329_;
}
v___jp_1330_:
{
size_t v___x_1332_; size_t v___x_1333_; 
v___x_1332_ = ((size_t)1ULL);
v___x_1333_ = lean_usize_add(v_i_1327_, v___x_1332_);
v_i_1327_ = v___x_1333_;
v_b_1329_ = v___y_1331_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6___boxed(lean_object* v_as_1340_, lean_object* v_i_1341_, lean_object* v_stop_1342_, lean_object* v_b_1343_){
_start:
{
size_t v_i_boxed_1344_; size_t v_stop_boxed_1345_; lean_object* v_res_1346_; 
v_i_boxed_1344_ = lean_unbox_usize(v_i_1341_);
lean_dec(v_i_1341_);
v_stop_boxed_1345_ = lean_unbox_usize(v_stop_1342_);
lean_dec(v_stop_1342_);
v_res_1346_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6(v_as_1340_, v_i_boxed_1344_, v_stop_boxed_1345_, v_b_1343_);
lean_dec_ref(v_as_1340_);
return v_res_1346_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5(lean_object* v_as_1347_, lean_object* v_start_1348_, lean_object* v_stop_1349_){
_start:
{
lean_object* v___x_1350_; uint8_t v___x_1351_; 
v___x_1350_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0));
v___x_1351_ = lean_nat_dec_lt(v_start_1348_, v_stop_1349_);
if (v___x_1351_ == 0)
{
return v___x_1350_;
}
else
{
lean_object* v___x_1352_; uint8_t v___x_1353_; 
v___x_1352_ = lean_array_get_size(v_as_1347_);
v___x_1353_ = lean_nat_dec_le(v_stop_1349_, v___x_1352_);
if (v___x_1353_ == 0)
{
uint8_t v___x_1354_; 
v___x_1354_ = lean_nat_dec_lt(v_start_1348_, v___x_1352_);
if (v___x_1354_ == 0)
{
return v___x_1350_;
}
else
{
size_t v___x_1355_; size_t v___x_1356_; lean_object* v___x_1357_; 
v___x_1355_ = lean_usize_of_nat(v_start_1348_);
v___x_1356_ = lean_usize_of_nat(v___x_1352_);
v___x_1357_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6(v_as_1347_, v___x_1355_, v___x_1356_, v___x_1350_);
return v___x_1357_;
}
}
else
{
size_t v___x_1358_; size_t v___x_1359_; lean_object* v___x_1360_; 
v___x_1358_ = lean_usize_of_nat(v_start_1348_);
v___x_1359_ = lean_usize_of_nat(v_stop_1349_);
v___x_1360_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5_spec__6(v_as_1347_, v___x_1358_, v___x_1359_, v___x_1350_);
return v___x_1360_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5___boxed(lean_object* v_as_1361_, lean_object* v_start_1362_, lean_object* v_stop_1363_){
_start:
{
lean_object* v_res_1364_; 
v_res_1364_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5(v_as_1361_, v_start_1362_, v_stop_1363_);
lean_dec(v_stop_1363_);
lean_dec(v_start_1362_);
lean_dec_ref(v_as_1361_);
return v_res_1364_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9(lean_object* v_root_1366_, lean_object* v_scan_1367_, lean_object* v_lang_1368_, lean_object* v_as_1369_, size_t v_sz_1370_, size_t v_i_1371_, lean_object* v_b_1372_){
_start:
{
lean_object* v_a_1375_; uint8_t v___x_1379_; 
v___x_1379_ = lean_usize_dec_lt(v_i_1371_, v_sz_1370_);
if (v___x_1379_ == 0)
{
lean_object* v___x_1380_; 
lean_dec_ref(v_lang_1368_);
lean_dec_ref(v_root_1366_);
v___x_1380_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1380_, 0, v_b_1372_);
return v___x_1380_;
}
else
{
lean_object* v_a_1381_; lean_object* v___x_1382_; uint8_t v___x_1383_; lean_object* v_scope_1384_; uint8_t v___x_1385_; 
v_a_1381_ = lean_array_uget_borrowed(v_as_1369_, v_i_1371_);
lean_inc(v_a_1381_);
lean_inc_ref(v_root_1366_);
v___x_1382_ = l_System_FilePath_join(v_root_1366_, v_a_1381_);
v___x_1383_ = l_System_FilePath_pathExists(v___x_1382_);
lean_dec_ref(v___x_1382_);
v_scope_1384_ = lean_ctor_get(v_scan_1367_, 0);
v___x_1385_ = lp_leanfran_x2dcpp_Leanfran_Embed_inScope(v_scope_1384_, v_a_1381_);
if (v___x_1385_ == 0)
{
v_a_1375_ = v_b_1372_;
goto v___jp_1374_;
}
else
{
if (v___x_1383_ == 0)
{
lean_object* v___x_1386_; lean_object* v___x_1387_; lean_object* v___x_1388_; lean_object* v___x_1389_; 
v___x_1386_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___closed__0));
lean_inc(v_a_1381_);
v___x_1387_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1387_, 0, v_a_1381_);
lean_inc_ref(v_lang_1368_);
v___x_1388_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1388_, 0, v_lang_1368_);
lean_ctor_set(v___x_1388_, 1, v___x_1386_);
lean_ctor_set(v___x_1388_, 2, v___x_1387_);
lean_ctor_set_uint8(v___x_1388_, sizeof(void*)*3, v___x_1383_);
v___x_1389_ = lean_array_push(v_b_1372_, v___x_1388_);
v_a_1375_ = v___x_1389_;
goto v___jp_1374_;
}
else
{
v_a_1375_ = v_b_1372_;
goto v___jp_1374_;
}
}
}
v___jp_1374_:
{
size_t v___x_1376_; size_t v___x_1377_; 
v___x_1376_ = ((size_t)1ULL);
v___x_1377_ = lean_usize_add(v_i_1371_, v___x_1376_);
v_i_1371_ = v___x_1377_;
v_b_1372_ = v_a_1375_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___boxed(lean_object* v_root_1390_, lean_object* v_scan_1391_, lean_object* v_lang_1392_, lean_object* v_as_1393_, lean_object* v_sz_1394_, lean_object* v_i_1395_, lean_object* v_b_1396_, lean_object* v___y_1397_){
_start:
{
size_t v_sz_boxed_1398_; size_t v_i_boxed_1399_; lean_object* v_res_1400_; 
v_sz_boxed_1398_ = lean_unbox_usize(v_sz_1394_);
lean_dec(v_sz_1394_);
v_i_boxed_1399_ = lean_unbox_usize(v_i_1395_);
lean_dec(v_i_1395_);
v_res_1400_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9(v_root_1390_, v_scan_1391_, v_lang_1392_, v_as_1393_, v_sz_boxed_1398_, v_i_boxed_1399_, v_b_1396_);
lean_dec_ref(v_as_1393_);
lean_dec_ref(v_scan_1391_);
return v_res_1400_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1(lean_object* v_a_1401_, lean_object* v_as_1402_, size_t v_i_1403_, size_t v_stop_1404_){
_start:
{
uint8_t v___x_1409_; 
v___x_1409_ = lean_usize_dec_eq(v_i_1403_, v_stop_1404_);
if (v___x_1409_ == 0)
{
lean_object* v_fst_1410_; lean_object* v_snd_1411_; lean_object* v___x_1412_; lean_object* v_fst_1413_; lean_object* v_snd_1414_; uint8_t v___x_1415_; 
v_fst_1410_ = lean_ctor_get(v_a_1401_, 0);
v_snd_1411_ = lean_ctor_get(v_a_1401_, 1);
v___x_1412_ = lean_array_uget_borrowed(v_as_1402_, v_i_1403_);
v_fst_1413_ = lean_ctor_get(v___x_1412_, 0);
v_snd_1414_ = lean_ctor_get(v___x_1412_, 1);
v___x_1415_ = lean_string_dec_eq(v_fst_1410_, v_fst_1413_);
if (v___x_1415_ == 0)
{
goto v___jp_1405_;
}
else
{
uint8_t v___x_1416_; 
v___x_1416_ = lean_string_dec_eq(v_snd_1411_, v_snd_1414_);
if (v___x_1416_ == 0)
{
goto v___jp_1405_;
}
else
{
return v___x_1416_;
}
}
}
else
{
uint8_t v___x_1417_; 
v___x_1417_ = 0;
return v___x_1417_;
}
v___jp_1405_:
{
size_t v___x_1406_; size_t v___x_1407_; 
v___x_1406_ = ((size_t)1ULL);
v___x_1407_ = lean_usize_add(v_i_1403_, v___x_1406_);
v_i_1403_ = v___x_1407_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1___boxed(lean_object* v_a_1418_, lean_object* v_as_1419_, lean_object* v_i_1420_, lean_object* v_stop_1421_){
_start:
{
size_t v_i_boxed_1422_; size_t v_stop_boxed_1423_; uint8_t v_res_1424_; lean_object* v_r_1425_; 
v_i_boxed_1422_ = lean_unbox_usize(v_i_1420_);
lean_dec(v_i_1420_);
v_stop_boxed_1423_ = lean_unbox_usize(v_stop_1421_);
lean_dec(v_stop_1421_);
v_res_1424_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1(v_a_1418_, v_as_1419_, v_i_boxed_1422_, v_stop_boxed_1423_);
lean_dec_ref(v_as_1419_);
lean_dec_ref(v_a_1418_);
v_r_1425_ = lean_box(v_res_1424_);
return v_r_1425_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1(lean_object* v_as_1426_, lean_object* v_a_1427_){
_start:
{
lean_object* v___x_1428_; lean_object* v___x_1429_; uint8_t v___x_1430_; 
v___x_1428_ = lean_unsigned_to_nat(0u);
v___x_1429_ = lean_array_get_size(v_as_1426_);
v___x_1430_ = lean_nat_dec_lt(v___x_1428_, v___x_1429_);
if (v___x_1430_ == 0)
{
return v___x_1430_;
}
else
{
if (v___x_1430_ == 0)
{
return v___x_1430_;
}
else
{
size_t v___x_1431_; size_t v___x_1432_; uint8_t v___x_1433_; 
v___x_1431_ = ((size_t)0ULL);
v___x_1432_ = lean_usize_of_nat(v___x_1429_);
v___x_1433_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1_spec__1(v_a_1427_, v_as_1426_, v___x_1431_, v___x_1432_);
return v___x_1433_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1___boxed(lean_object* v_as_1434_, lean_object* v_a_1435_){
_start:
{
uint8_t v_res_1436_; lean_object* v_r_1437_; 
v_res_1436_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1(v_as_1434_, v_a_1435_);
lean_dec_ref(v_a_1435_);
lean_dec_ref(v_as_1434_);
v_r_1437_ = lean_box(v_res_1436_);
return v_r_1437_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0(lean_object* v_a_1441_, lean_object* v_as_1442_, size_t v_sz_1443_, size_t v_i_1444_, lean_object* v_b_1445_){
_start:
{
uint8_t v___x_1446_; 
v___x_1446_ = lean_usize_dec_lt(v_i_1444_, v_sz_1443_);
if (v___x_1446_ == 0)
{
lean_inc_ref(v_b_1445_);
return v_b_1445_;
}
else
{
lean_object* v_a_1447_; lean_object* v_name_1448_; lean_object* v_name_1449_; lean_object* v___x_1450_; uint8_t v___x_1451_; 
v_a_1447_ = lean_array_uget_borrowed(v_as_1442_, v_i_1444_);
v_name_1448_ = lean_ctor_get(v_a_1447_, 0);
v_name_1449_ = lean_ctor_get(v_a_1441_, 0);
v___x_1450_ = lean_box(0);
v___x_1451_ = lean_string_dec_eq(v_name_1448_, v_name_1449_);
if (v___x_1451_ == 0)
{
lean_object* v___x_1452_; size_t v___x_1453_; size_t v___x_1454_; 
v___x_1452_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___closed__0));
v___x_1453_ = ((size_t)1ULL);
v___x_1454_ = lean_usize_add(v_i_1444_, v___x_1453_);
v_i_1444_ = v___x_1454_;
v_b_1445_ = v___x_1452_;
goto _start;
}
else
{
lean_object* v___x_1456_; lean_object* v___x_1457_; lean_object* v___x_1458_; 
lean_inc(v_a_1447_);
v___x_1456_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1456_, 0, v_a_1447_);
v___x_1457_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1457_, 0, v___x_1456_);
v___x_1458_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1458_, 0, v___x_1457_);
lean_ctor_set(v___x_1458_, 1, v___x_1450_);
return v___x_1458_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___boxed(lean_object* v_a_1459_, lean_object* v_as_1460_, lean_object* v_sz_1461_, lean_object* v_i_1462_, lean_object* v_b_1463_){
_start:
{
size_t v_sz_boxed_1464_; size_t v_i_boxed_1465_; lean_object* v_res_1466_; 
v_sz_boxed_1464_ = lean_unbox_usize(v_sz_1461_);
lean_dec(v_sz_1461_);
v_i_boxed_1465_ = lean_unbox_usize(v_i_1462_);
lean_dec(v_i_1462_);
v_res_1466_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0(v_a_1459_, v_as_1460_, v_sz_boxed_1464_, v_i_boxed_1465_, v_b_1463_);
lean_dec_ref(v_b_1463_);
lean_dec_ref(v_as_1460_);
lean_dec_ref(v_a_1459_);
return v_res_1466_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2(lean_object* v_root_1467_, lean_object* v_as_1468_, size_t v_i_1469_, size_t v_stop_1470_, lean_object* v_b_1471_){
_start:
{
lean_object* v_a_1474_; uint8_t v___x_1478_; 
v___x_1478_ = lean_usize_dec_eq(v_i_1469_, v_stop_1470_);
if (v___x_1478_ == 0)
{
lean_object* v___x_1479_; lean_object* v___x_1480_; uint8_t v___x_1481_; 
v___x_1479_ = lean_array_uget_borrowed(v_as_1468_, v_i_1469_);
lean_inc(v___x_1479_);
lean_inc_ref(v_root_1467_);
v___x_1480_ = l_System_FilePath_join(v_root_1467_, v___x_1479_);
v___x_1481_ = l_System_FilePath_pathExists(v___x_1480_);
lean_dec_ref(v___x_1480_);
if (v___x_1481_ == 0)
{
lean_object* v___x_1482_; 
lean_inc(v___x_1479_);
v___x_1482_ = lean_array_push(v_b_1471_, v___x_1479_);
v_a_1474_ = v___x_1482_;
goto v___jp_1473_;
}
else
{
v_a_1474_ = v_b_1471_;
goto v___jp_1473_;
}
}
else
{
lean_object* v___x_1483_; 
lean_dec_ref(v_root_1467_);
v___x_1483_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1483_, 0, v_b_1471_);
return v___x_1483_;
}
v___jp_1473_:
{
size_t v___x_1475_; size_t v___x_1476_; 
v___x_1475_ = ((size_t)1ULL);
v___x_1476_ = lean_usize_add(v_i_1469_, v___x_1475_);
v_i_1469_ = v___x_1476_;
v_b_1471_ = v_a_1474_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2___boxed(lean_object* v_root_1484_, lean_object* v_as_1485_, lean_object* v_i_1486_, lean_object* v_stop_1487_, lean_object* v_b_1488_, lean_object* v___y_1489_){
_start:
{
size_t v_i_boxed_1490_; size_t v_stop_boxed_1491_; lean_object* v_res_1492_; 
v_i_boxed_1490_ = lean_unbox_usize(v_i_1486_);
lean_dec(v_i_1486_);
v_stop_boxed_1491_ = lean_unbox_usize(v_stop_1487_);
lean_dec(v_stop_1487_);
v_res_1492_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2(v_root_1484_, v_as_1485_, v_i_boxed_1490_, v_stop_boxed_1491_, v_b_1488_);
lean_dec_ref(v_as_1485_);
return v_res_1492_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8(lean_object* v_s_1494_, lean_object* v_scan_1495_, lean_object* v_late_1496_, uint8_t v___y_1497_, lean_object* v_supports_1498_, lean_object* v_root_1499_, lean_object* v_as_1500_, size_t v_sz_1501_, size_t v_i_1502_, lean_object* v_b_1503_){
_start:
{
lean_object* v_a_1506_; uint8_t v___x_1510_; 
v___x_1510_ = lean_usize_dec_lt(v_i_1502_, v_sz_1501_);
if (v___x_1510_ == 0)
{
lean_object* v___x_1511_; 
lean_dec_ref(v_root_1499_);
lean_dec_ref(v_scan_1495_);
v___x_1511_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1511_, 0, v_b_1503_);
return v___x_1511_;
}
else
{
lean_object* v_a_1512_; uint8_t v___y_1514_; lean_object* v___y_1515_; lean_object* v_a_1516_; uint8_t v___y_1526_; lean_object* v___y_1527_; lean_object* v___y_1528_; 
v_a_1512_ = lean_array_uget_borrowed(v_as_1500_, v_i_1502_);
if (lean_obj_tag(v_s_1494_) == 0)
{
goto v___jp_1538_;
}
else
{
lean_object* v_val_1544_; lean_object* v_blocks_1545_; lean_object* v___x_1546_; lean_object* v___x_1547_; size_t v_sz_1548_; size_t v___x_1549_; lean_object* v___x_1550_; lean_object* v_fst_1551_; lean_object* v___x_1553_; uint8_t v_isShared_1554_; uint8_t v_isSharedCheck_1594_; 
v_val_1544_ = lean_ctor_get(v_s_1494_, 0);
v_blocks_1545_ = lean_ctor_get(v_val_1544_, 3);
v___x_1546_ = lean_box(0);
v___x_1547_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0___closed__0));
v_sz_1548_ = lean_array_size(v_blocks_1545_);
v___x_1549_ = ((size_t)0ULL);
v___x_1550_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__0(v_a_1512_, v_blocks_1545_, v_sz_1548_, v___x_1549_, v___x_1547_);
v_fst_1551_ = lean_ctor_get(v___x_1550_, 0);
v_isSharedCheck_1594_ = !lean_is_exclusive(v___x_1550_);
if (v_isSharedCheck_1594_ == 0)
{
lean_object* v_unused_1595_; 
v_unused_1595_ = lean_ctor_get(v___x_1550_, 1);
lean_dec(v_unused_1595_);
v___x_1553_ = v___x_1550_;
v_isShared_1554_ = v_isSharedCheck_1594_;
goto v_resetjp_1552_;
}
else
{
lean_inc(v_fst_1551_);
lean_dec(v___x_1550_);
v___x_1553_ = lean_box(0);
v_isShared_1554_ = v_isSharedCheck_1594_;
goto v_resetjp_1552_;
}
v_resetjp_1552_:
{
if (lean_obj_tag(v_fst_1551_) == 0)
{
lean_del_object(v___x_1553_);
goto v___jp_1538_;
}
else
{
lean_object* v_val_1555_; 
v_val_1555_ = lean_ctor_get(v_fst_1551_, 0);
lean_inc(v_val_1555_);
lean_dec_ref_known(v_fst_1551_, 1);
if (lean_obj_tag(v_val_1555_) == 0)
{
lean_del_object(v___x_1553_);
goto v___jp_1538_;
}
else
{
lean_object* v_val_1556_; lean_object* v___x_1557_; 
v_val_1556_ = lean_ctor_get(v_val_1555_, 0);
lean_inc(v_val_1556_);
lean_dec_ref_known(v_val_1555_, 1);
lean_inc(v_a_1512_);
lean_inc_ref(v_scan_1495_);
v___x_1557_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_recordedHash(v_scan_1495_, v_late_1496_, v_a_1512_);
if (lean_obj_tag(v___x_1557_) == 0)
{
lean_object* v_a_1558_; uint8_t v___y_1560_; lean_object* v_name_1565_; lean_object* v_hash_1566_; lean_object* v_support_1567_; lean_object* v_files_1568_; uint8_t v___y_1570_; uint8_t v___x_1584_; 
v_a_1558_ = lean_ctor_get(v___x_1557_, 0);
lean_inc(v_a_1558_);
lean_dec_ref_known(v___x_1557_, 1);
v_name_1565_ = lean_ctor_get(v_val_1556_, 0);
lean_inc_ref(v_name_1565_);
v_hash_1566_ = lean_ctor_get(v_val_1556_, 2);
lean_inc_ref(v_hash_1566_);
v_support_1567_ = lean_ctor_get(v_val_1556_, 3);
lean_inc_ref(v_support_1567_);
v_files_1568_ = lean_ctor_get(v_val_1556_, 4);
lean_inc_ref(v_files_1568_);
lean_dec(v_val_1556_);
v___x_1584_ = lean_string_dec_eq(v_hash_1566_, v_a_1558_);
lean_dec(v_a_1558_);
lean_dec_ref(v_hash_1566_);
if (v___x_1584_ == 0)
{
v___y_1570_ = v___x_1510_;
goto v___jp_1569_;
}
else
{
uint8_t v___x_1585_; 
v___x_1585_ = 0;
v___y_1570_ = v___x_1585_;
goto v___jp_1569_;
}
v___jp_1559_:
{
lean_object* v_name_1561_; lean_object* v___x_1562_; lean_object* v___x_1563_; lean_object* v___x_1564_; 
v_name_1561_ = lean_ctor_get(v_a_1512_, 0);
v___x_1562_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___closed__0));
lean_inc_ref(v_name_1561_);
v___x_1563_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1563_, 0, v_name_1561_);
lean_ctor_set(v___x_1563_, 1, v___x_1562_);
lean_ctor_set(v___x_1563_, 2, v___x_1546_);
lean_ctor_set_uint8(v___x_1563_, sizeof(void*)*3, v___y_1560_);
v___x_1564_ = lean_array_push(v_b_1503_, v___x_1563_);
v_a_1506_ = v___x_1564_;
goto v___jp_1505_;
}
v___jp_1569_:
{
if (v___y_1497_ == 0)
{
lean_dec_ref(v_files_1568_);
lean_dec_ref(v_support_1567_);
lean_dec_ref(v_name_1565_);
lean_del_object(v___x_1553_);
v___y_1560_ = v___y_1570_;
goto v___jp_1559_;
}
else
{
if (v___y_1570_ == 0)
{
lean_object* v___x_1572_; 
if (v_isShared_1554_ == 0)
{
lean_ctor_set(v___x_1553_, 1, v_support_1567_);
lean_ctor_set(v___x_1553_, 0, v_name_1565_);
v___x_1572_ = v___x_1553_;
goto v_reusejp_1571_;
}
else
{
lean_object* v_reuseFailAlloc_1583_; 
v_reuseFailAlloc_1583_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1583_, 0, v_name_1565_);
lean_ctor_set(v_reuseFailAlloc_1583_, 1, v_support_1567_);
v___x_1572_ = v_reuseFailAlloc_1583_;
goto v_reusejp_1571_;
}
v_reusejp_1571_:
{
uint8_t v___x_1573_; 
v___x_1573_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Embed_Manifest_blockStatus_spec__1(v_supports_1498_, v___x_1572_);
lean_dec_ref(v___x_1572_);
if (v___x_1573_ == 0)
{
lean_dec_ref(v_files_1568_);
v___y_1560_ = v___y_1570_;
goto v___jp_1559_;
}
else
{
lean_object* v___x_1574_; lean_object* v___x_1575_; lean_object* v___x_1576_; uint8_t v___x_1577_; 
v___x_1574_ = lean_unsigned_to_nat(0u);
v___x_1575_ = lean_array_get_size(v_files_1568_);
v___x_1576_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files___closed__0));
v___x_1577_ = lean_nat_dec_lt(v___x_1574_, v___x_1575_);
if (v___x_1577_ == 0)
{
lean_dec_ref(v_files_1568_);
v___y_1514_ = v___y_1570_;
v___y_1515_ = v___x_1574_;
v_a_1516_ = v___x_1576_;
goto v___jp_1513_;
}
else
{
uint8_t v___x_1578_; 
v___x_1578_ = lean_nat_dec_le(v___x_1575_, v___x_1575_);
if (v___x_1578_ == 0)
{
if (v___x_1577_ == 0)
{
lean_dec_ref(v_files_1568_);
v___y_1514_ = v___y_1570_;
v___y_1515_ = v___x_1574_;
v_a_1516_ = v___x_1576_;
goto v___jp_1513_;
}
else
{
size_t v___x_1579_; lean_object* v___x_1580_; 
v___x_1579_ = lean_usize_of_nat(v___x_1575_);
lean_inc_ref(v_root_1499_);
v___x_1580_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2(v_root_1499_, v_files_1568_, v___x_1549_, v___x_1579_, v___x_1576_);
lean_dec_ref(v_files_1568_);
v___y_1526_ = v___y_1570_;
v___y_1527_ = v___x_1574_;
v___y_1528_ = v___x_1580_;
goto v___jp_1525_;
}
}
else
{
size_t v___x_1581_; lean_object* v___x_1582_; 
v___x_1581_ = lean_usize_of_nat(v___x_1575_);
lean_inc_ref(v_root_1499_);
v___x_1582_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Manifest_blockStatus_spec__2(v_root_1499_, v_files_1568_, v___x_1549_, v___x_1581_, v___x_1576_);
lean_dec_ref(v_files_1568_);
v___y_1526_ = v___y_1570_;
v___y_1527_ = v___x_1574_;
v___y_1528_ = v___x_1582_;
goto v___jp_1525_;
}
}
}
}
}
else
{
lean_dec_ref(v_files_1568_);
lean_dec_ref(v_support_1567_);
lean_dec_ref(v_name_1565_);
lean_del_object(v___x_1553_);
v___y_1560_ = v___y_1570_;
goto v___jp_1559_;
}
}
}
}
else
{
lean_object* v_a_1586_; lean_object* v___x_1588_; uint8_t v_isShared_1589_; uint8_t v_isSharedCheck_1593_; 
lean_dec(v_val_1556_);
lean_del_object(v___x_1553_);
lean_dec_ref(v_b_1503_);
lean_dec_ref(v_root_1499_);
lean_dec_ref(v_scan_1495_);
v_a_1586_ = lean_ctor_get(v___x_1557_, 0);
v_isSharedCheck_1593_ = !lean_is_exclusive(v___x_1557_);
if (v_isSharedCheck_1593_ == 0)
{
v___x_1588_ = v___x_1557_;
v_isShared_1589_ = v_isSharedCheck_1593_;
goto v_resetjp_1587_;
}
else
{
lean_inc(v_a_1586_);
lean_dec(v___x_1557_);
v___x_1588_ = lean_box(0);
v_isShared_1589_ = v_isSharedCheck_1593_;
goto v_resetjp_1587_;
}
v_resetjp_1587_:
{
lean_object* v___x_1591_; 
if (v_isShared_1589_ == 0)
{
v___x_1591_ = v___x_1588_;
goto v_reusejp_1590_;
}
else
{
lean_object* v_reuseFailAlloc_1592_; 
v_reuseFailAlloc_1592_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1592_, 0, v_a_1586_);
v___x_1591_ = v_reuseFailAlloc_1592_;
goto v_reusejp_1590_;
}
v_reusejp_1590_:
{
return v___x_1591_;
}
}
}
}
}
}
}
v___jp_1513_:
{
lean_object* v___x_1517_; uint8_t v___x_1518_; 
v___x_1517_ = lean_array_get_size(v_a_1516_);
v___x_1518_ = lean_nat_dec_lt(v___y_1515_, v___x_1517_);
if (v___x_1518_ == 0)
{
lean_dec_ref(v_a_1516_);
v_a_1506_ = v_b_1503_;
goto v___jp_1505_;
}
else
{
lean_object* v_name_1519_; lean_object* v___x_1520_; lean_object* v___x_1521_; lean_object* v___x_1522_; lean_object* v___x_1523_; lean_object* v___x_1524_; 
v_name_1519_ = lean_ctor_get(v_a_1512_, 0);
v___x_1520_ = lean_array_fget(v_a_1516_, v___y_1515_);
lean_dec_ref(v_a_1516_);
v___x_1521_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1521_, 0, v___x_1520_);
v___x_1522_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9___closed__0));
lean_inc_ref(v_name_1519_);
v___x_1523_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1523_, 0, v_name_1519_);
lean_ctor_set(v___x_1523_, 1, v___x_1522_);
lean_ctor_set(v___x_1523_, 2, v___x_1521_);
lean_ctor_set_uint8(v___x_1523_, sizeof(void*)*3, v___y_1514_);
v___x_1524_ = lean_array_push(v_b_1503_, v___x_1523_);
v_a_1506_ = v___x_1524_;
goto v___jp_1505_;
}
}
v___jp_1525_:
{
if (lean_obj_tag(v___y_1528_) == 0)
{
lean_object* v_a_1529_; 
v_a_1529_ = lean_ctor_get(v___y_1528_, 0);
lean_inc(v_a_1529_);
lean_dec_ref_known(v___y_1528_, 1);
v___y_1514_ = v___y_1526_;
v___y_1515_ = v___y_1527_;
v_a_1516_ = v_a_1529_;
goto v___jp_1513_;
}
else
{
lean_object* v_a_1530_; lean_object* v___x_1532_; uint8_t v_isShared_1533_; uint8_t v_isSharedCheck_1537_; 
lean_dec_ref(v_b_1503_);
lean_dec_ref(v_root_1499_);
lean_dec_ref(v_scan_1495_);
v_a_1530_ = lean_ctor_get(v___y_1528_, 0);
v_isSharedCheck_1537_ = !lean_is_exclusive(v___y_1528_);
if (v_isSharedCheck_1537_ == 0)
{
v___x_1532_ = v___y_1528_;
v_isShared_1533_ = v_isSharedCheck_1537_;
goto v_resetjp_1531_;
}
else
{
lean_inc(v_a_1530_);
lean_dec(v___y_1528_);
v___x_1532_ = lean_box(0);
v_isShared_1533_ = v_isSharedCheck_1537_;
goto v_resetjp_1531_;
}
v_resetjp_1531_:
{
lean_object* v___x_1535_; 
if (v_isShared_1533_ == 0)
{
v___x_1535_ = v___x_1532_;
goto v_reusejp_1534_;
}
else
{
lean_object* v_reuseFailAlloc_1536_; 
v_reuseFailAlloc_1536_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1536_, 0, v_a_1530_);
v___x_1535_ = v_reuseFailAlloc_1536_;
goto v_reusejp_1534_;
}
v_reusejp_1534_:
{
return v___x_1535_;
}
}
}
}
v___jp_1538_:
{
lean_object* v_name_1539_; lean_object* v___x_1540_; lean_object* v___x_1541_; lean_object* v___x_1542_; lean_object* v___x_1543_; 
v_name_1539_ = lean_ctor_get(v_a_1512_, 0);
v___x_1540_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___closed__0));
v___x_1541_ = lean_box(0);
lean_inc_ref(v_name_1539_);
v___x_1542_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_1542_, 0, v_name_1539_);
lean_ctor_set(v___x_1542_, 1, v___x_1540_);
lean_ctor_set(v___x_1542_, 2, v___x_1541_);
lean_ctor_set_uint8(v___x_1542_, sizeof(void*)*3, v___x_1510_);
v___x_1543_ = lean_array_push(v_b_1503_, v___x_1542_);
v_a_1506_ = v___x_1543_;
goto v___jp_1505_;
}
}
v___jp_1505_:
{
size_t v___x_1507_; size_t v___x_1508_; 
v___x_1507_ = ((size_t)1ULL);
v___x_1508_ = lean_usize_add(v_i_1502_, v___x_1507_);
v_i_1502_ = v___x_1508_;
v_b_1503_ = v_a_1506_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8___boxed(lean_object* v_s_1596_, lean_object* v_scan_1597_, lean_object* v_late_1598_, lean_object* v___y_1599_, lean_object* v_supports_1600_, lean_object* v_root_1601_, lean_object* v_as_1602_, lean_object* v_sz_1603_, lean_object* v_i_1604_, lean_object* v_b_1605_, lean_object* v___y_1606_){
_start:
{
uint8_t v___y_6187__boxed_1607_; size_t v_sz_boxed_1608_; size_t v_i_boxed_1609_; lean_object* v_res_1610_; 
v___y_6187__boxed_1607_ = lean_unbox(v___y_1599_);
v_sz_boxed_1608_ = lean_unbox_usize(v_sz_1603_);
lean_dec(v_sz_1603_);
v_i_boxed_1609_ = lean_unbox_usize(v_i_1604_);
lean_dec(v_i_1604_);
v_res_1610_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8(v_s_1596_, v_scan_1597_, v_late_1598_, v___y_6187__boxed_1607_, v_supports_1600_, v_root_1601_, v_as_1602_, v_sz_boxed_1608_, v_i_boxed_1609_, v_b_1605_);
lean_dec_ref(v_as_1602_);
lean_dec_ref(v_supports_1600_);
lean_dec_ref(v_late_1598_);
lean_dec(v_s_1596_);
return v_res_1610_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4(size_t v_sz_1611_, size_t v_i_1612_, lean_object* v_bs_1613_){
_start:
{
uint8_t v___x_1614_; 
v___x_1614_ = lean_usize_dec_lt(v_i_1612_, v_sz_1611_);
if (v___x_1614_ == 0)
{
return v_bs_1613_;
}
else
{
lean_object* v_v_1615_; lean_object* v_path_1616_; lean_object* v___x_1617_; lean_object* v_bs_x27_1618_; size_t v___x_1619_; size_t v___x_1620_; lean_object* v___x_1621_; 
v_v_1615_ = lean_array_uget_borrowed(v_bs_1613_, v_i_1612_);
v_path_1616_ = lean_ctor_get(v_v_1615_, 0);
lean_inc_ref(v_path_1616_);
v___x_1617_ = lean_unsigned_to_nat(0u);
v_bs_x27_1618_ = lean_array_uset(v_bs_1613_, v_i_1612_, v___x_1617_);
v___x_1619_ = ((size_t)1ULL);
v___x_1620_ = lean_usize_add(v_i_1612_, v___x_1619_);
v___x_1621_ = lean_array_uset(v_bs_x27_1618_, v_i_1612_, v_path_1616_);
v_i_1612_ = v___x_1620_;
v_bs_1613_ = v___x_1621_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4___boxed(lean_object* v_sz_1623_, lean_object* v_i_1624_, lean_object* v_bs_1625_){
_start:
{
size_t v_sz_boxed_1626_; size_t v_i_boxed_1627_; lean_object* v_res_1628_; 
v_sz_boxed_1626_ = lean_unbox_usize(v_sz_1623_);
lean_dec(v_sz_1623_);
v_i_boxed_1627_ = lean_unbox_usize(v_i_1624_);
lean_dec(v_i_1624_);
v_res_1628_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4(v_sz_boxed_1626_, v_i_boxed_1627_, v_bs_1625_);
return v_res_1628_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0(void){
_start:
{
lean_object* v___x_1629_; lean_object* v___x_1630_; lean_object* v___x_1631_; 
v___x_1629_ = lean_box(0);
v___x_1630_ = lean_unsigned_to_nat(16u);
v___x_1631_ = lean_mk_array(v___x_1630_, v___x_1629_);
return v___x_1631_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus(lean_object* v_root_1634_, lean_object* v_lang_1635_, lean_object* v_compiler_1636_, lean_object* v_supports_1637_, lean_object* v_manifest_1638_, lean_object* v_scan_1639_){
_start:
{
lean_object* v___y_1642_; lean_object* v___y_1643_; lean_object* v___y_1644_; lean_object* v___y_1645_; lean_object* v___y_1649_; lean_object* v___y_1650_; lean_object* v___y_1651_; lean_object* v___y_1652_; lean_object* v___y_1655_; lean_object* v___y_1656_; lean_object* v___y_1657_; lean_object* v___y_1658_; lean_object* v_rows_1659_; lean_object* v_s_1680_; lean_object* v_late_1681_; uint8_t v___y_1683_; 
v_s_1680_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_section_x3f(v_manifest_1638_, v_lang_1635_);
v_late_1681_ = lp_leanfran_x2dcpp_Leanfran_Embed_Scan_late(v_scan_1639_);
if (lean_obj_tag(v_s_1680_) == 0)
{
uint8_t v___x_1703_; 
v___x_1703_ = 0;
v___y_1683_ = v___x_1703_;
goto v___jp_1682_;
}
else
{
lean_object* v_val_1704_; lean_object* v_compiler_1705_; lean_object* v_require_1706_; lean_object* v_inputs_1707_; uint8_t v___x_1708_; 
v_val_1704_ = lean_ctor_get(v_s_1680_, 0);
lean_inc(v_val_1704_);
v_compiler_1705_ = lean_ctor_get(v_val_1704_, 0);
lean_inc_ref(v_compiler_1705_);
v_require_1706_ = lean_ctor_get(v_val_1704_, 1);
lean_inc_ref(v_require_1706_);
v_inputs_1707_ = lean_ctor_get(v_val_1704_, 2);
lean_inc_ref(v_inputs_1707_);
lean_dec(v_val_1704_);
v___x_1708_ = lean_string_dec_eq(v_compiler_1705_, v_compiler_1636_);
lean_dec_ref(v_compiler_1705_);
if (v___x_1708_ == 0)
{
lean_dec_ref(v_inputs_1707_);
lean_dec_ref(v_require_1706_);
v___y_1683_ = v___x_1708_;
goto v___jp_1682_;
}
else
{
lean_object* v_require_1709_; lean_object* v_inputs_1710_; lean_object* v___x_1711_; lean_object* v___x_1712_; uint8_t v___x_1713_; 
v_require_1709_ = lean_ctor_get(v_scan_1639_, 1);
v_inputs_1710_ = lean_ctor_get(v_scan_1639_, 2);
v___x_1711_ = lean_array_get_size(v_require_1706_);
v___x_1712_ = lean_array_get_size(v_require_1709_);
v___x_1713_ = lean_nat_dec_eq(v___x_1711_, v___x_1712_);
if (v___x_1713_ == 0)
{
lean_dec_ref(v_inputs_1707_);
lean_dec_ref(v_require_1706_);
v___y_1683_ = v___x_1713_;
goto v___jp_1682_;
}
else
{
uint8_t v___x_1714_; 
v___x_1714_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_Manifest_instBEqSection_beq_spec__0___redArg(v_require_1706_, v_require_1709_, v___x_1711_);
lean_dec_ref(v_require_1706_);
if (v___x_1714_ == 0)
{
lean_dec_ref(v_inputs_1707_);
v___y_1683_ = v___x_1714_;
goto v___jp_1682_;
}
else
{
uint8_t v___x_1715_; 
v___x_1715_ = lean_string_dec_eq(v_inputs_1707_, v_inputs_1710_);
lean_dec_ref(v_inputs_1707_);
v___y_1683_ = v___x_1715_;
goto v___jp_1682_;
}
}
}
}
v___jp_1641_:
{
lean_object* v___x_1646_; lean_object* v___x_1647_; 
v___x_1646_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(v___y_1642_, v___y_1644_, v___y_1643_, v___y_1645_);
lean_dec(v___y_1645_);
lean_dec(v___y_1642_);
v___x_1647_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1647_, 0, v___x_1646_);
return v___x_1647_;
}
v___jp_1648_:
{
uint8_t v___x_1653_; 
v___x_1653_ = lean_nat_dec_le(v___y_1652_, v___y_1650_);
if (v___x_1653_ == 0)
{
lean_dec(v___y_1650_);
lean_inc(v___y_1652_);
v___y_1642_ = v___y_1649_;
v___y_1643_ = v___y_1652_;
v___y_1644_ = v___y_1651_;
v___y_1645_ = v___y_1652_;
goto v___jp_1641_;
}
else
{
v___y_1642_ = v___y_1649_;
v___y_1643_ = v___y_1652_;
v___y_1644_ = v___y_1651_;
v___y_1645_ = v___y_1650_;
goto v___jp_1641_;
}
}
v___jp_1654_:
{
lean_object* v___x_1660_; size_t v_sz_1661_; size_t v___x_1662_; lean_object* v___x_1663_; lean_object* v___x_1664_; lean_object* v___x_1665_; lean_object* v___x_1666_; lean_object* v___x_1667_; lean_object* v___x_1668_; lean_object* v___x_1669_; lean_object* v___x_1670_; lean_object* v___x_1671_; size_t v_sz_1672_; lean_object* v___x_1673_; 
v___x_1660_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_Manifest_files(v_manifest_1638_, v_lang_1635_);
lean_dec_ref(v_lang_1635_);
v_sz_1661_ = lean_array_size(v___y_1658_);
v___x_1662_ = ((size_t)0ULL);
v___x_1663_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Manifest_blockStatus_spec__4(v_sz_1661_, v___x_1662_, v___y_1658_);
v___x_1664_ = l_Array_append___redArg(v___x_1660_, v___x_1663_);
lean_dec_ref(v___x_1663_);
v___x_1665_ = lean_array_get_size(v___y_1657_);
v___x_1666_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Embed_Manifest_blockStatus_spec__5(v___y_1657_, v___y_1655_, v___x_1665_);
lean_dec_ref(v___y_1657_);
v___x_1667_ = l_Array_append___redArg(v___x_1664_, v___x_1666_);
lean_dec_ref(v___x_1666_);
v___x_1668_ = lean_array_to_list(v___x_1667_);
v___x_1669_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0, &lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__0);
lean_inc(v___y_1655_);
v___x_1670_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1670_, 0, v___y_1655_);
lean_ctor_set(v___x_1670_, 1, v___x_1669_);
v___x_1671_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Scan_late_spec__1_spec__1___redArg(v___x_1668_, v___x_1670_);
lean_dec(v___x_1668_);
v_sz_1672_ = lean_array_size(v___y_1656_);
v___x_1673_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__6(v_root_1634_, v___x_1671_, v___y_1656_, v_sz_1672_, v___x_1662_, v_rows_1659_);
lean_dec_ref(v___y_1656_);
lean_dec_ref(v___x_1671_);
if (lean_obj_tag(v___x_1673_) == 0)
{
lean_object* v_a_1674_; lean_object* v___x_1675_; uint8_t v___x_1676_; 
v_a_1674_ = lean_ctor_get(v___x_1673_, 0);
lean_inc(v_a_1674_);
v___x_1675_ = lean_array_get_size(v_a_1674_);
v___x_1676_ = lean_nat_dec_eq(v___x_1675_, v___y_1655_);
if (v___x_1676_ == 0)
{
lean_object* v___x_1677_; lean_object* v___x_1678_; uint8_t v___x_1679_; 
lean_dec_ref_known(v___x_1673_, 1);
v___x_1677_ = lean_unsigned_to_nat(1u);
v___x_1678_ = lean_nat_sub(v___x_1675_, v___x_1677_);
v___x_1679_ = lean_nat_dec_le(v___y_1655_, v___x_1678_);
if (v___x_1679_ == 0)
{
lean_dec(v___y_1655_);
lean_inc(v___x_1678_);
v___y_1649_ = v___x_1675_;
v___y_1650_ = v___x_1678_;
v___y_1651_ = v_a_1674_;
v___y_1652_ = v___x_1678_;
goto v___jp_1648_;
}
else
{
v___y_1649_ = v___x_1675_;
v___y_1650_ = v___x_1678_;
v___y_1651_ = v_a_1674_;
v___y_1652_ = v___y_1655_;
goto v___jp_1648_;
}
}
else
{
lean_dec(v_a_1674_);
lean_dec(v___y_1655_);
return v___x_1673_;
}
}
else
{
lean_dec(v___y_1655_);
return v___x_1673_;
}
}
v___jp_1682_:
{
lean_object* v_blocks_1684_; lean_object* v_files_1685_; lean_object* v_stray_1686_; lean_object* v___x_1687_; lean_object* v_rows_1688_; size_t v_sz_1689_; size_t v___x_1690_; lean_object* v___x_1691_; 
v_blocks_1684_ = lean_ctor_get(v_scan_1639_, 3);
lean_inc_ref(v_blocks_1684_);
v_files_1685_ = lean_ctor_get(v_scan_1639_, 5);
lean_inc_ref(v_files_1685_);
v_stray_1686_ = lean_ctor_get(v_scan_1639_, 6);
lean_inc_ref(v_stray_1686_);
v___x_1687_ = lean_unsigned_to_nat(0u);
v_rows_1688_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___closed__1));
v_sz_1689_ = lean_array_size(v_blocks_1684_);
v___x_1690_ = ((size_t)0ULL);
lean_inc_ref(v_root_1634_);
lean_inc_ref(v_scan_1639_);
v___x_1691_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__8(v_s_1680_, v_scan_1639_, v_late_1681_, v___y_1683_, v_supports_1637_, v_root_1634_, v_blocks_1684_, v_sz_1689_, v___x_1690_, v_rows_1688_);
lean_dec_ref(v_late_1681_);
if (lean_obj_tag(v___x_1691_) == 0)
{
if (lean_obj_tag(v_s_1680_) == 1)
{
lean_object* v_val_1692_; lean_object* v_a_1693_; lean_object* v_blocks_1694_; lean_object* v_files_1695_; size_t v_sz_1696_; lean_object* v___x_1697_; 
v_val_1692_ = lean_ctor_get(v_s_1680_, 0);
lean_inc(v_val_1692_);
lean_dec_ref_known(v_s_1680_, 1);
v_a_1693_ = lean_ctor_get(v___x_1691_, 0);
lean_inc(v_a_1693_);
lean_dec_ref_known(v___x_1691_, 1);
v_blocks_1694_ = lean_ctor_get(v_val_1692_, 3);
lean_inc_ref(v_blocks_1694_);
v_files_1695_ = lean_ctor_get(v_val_1692_, 4);
lean_inc_ref(v_files_1695_);
lean_dec(v_val_1692_);
v_sz_1696_ = lean_array_size(v_files_1695_);
lean_inc_ref(v_lang_1635_);
lean_inc_ref(v_root_1634_);
v___x_1697_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__9(v_root_1634_, v_scan_1639_, v_lang_1635_, v_files_1695_, v_sz_1696_, v___x_1690_, v_a_1693_);
lean_dec_ref(v_files_1695_);
if (lean_obj_tag(v___x_1697_) == 0)
{
lean_object* v_a_1698_; size_t v_sz_1699_; lean_object* v___x_1700_; 
v_a_1698_ = lean_ctor_get(v___x_1697_, 0);
lean_inc(v_a_1698_);
lean_dec_ref_known(v___x_1697_, 1);
v_sz_1699_ = lean_array_size(v_blocks_1694_);
v___x_1700_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Manifest_blockStatus_spec__10(v_scan_1639_, v_blocks_1684_, v_blocks_1694_, v_sz_1699_, v___x_1690_, v_a_1698_);
lean_dec_ref(v_blocks_1694_);
lean_dec_ref(v_scan_1639_);
if (lean_obj_tag(v___x_1700_) == 0)
{
lean_object* v_a_1701_; 
v_a_1701_ = lean_ctor_get(v___x_1700_, 0);
lean_inc(v_a_1701_);
lean_dec_ref_known(v___x_1700_, 1);
v___y_1655_ = v___x_1687_;
v___y_1656_ = v_stray_1686_;
v___y_1657_ = v_blocks_1684_;
v___y_1658_ = v_files_1685_;
v_rows_1659_ = v_a_1701_;
goto v___jp_1654_;
}
else
{
lean_dec_ref(v_stray_1686_);
lean_dec_ref(v_files_1685_);
lean_dec_ref(v_blocks_1684_);
lean_dec_ref(v_lang_1635_);
lean_dec_ref(v_root_1634_);
return v___x_1700_;
}
}
else
{
lean_dec_ref(v_blocks_1694_);
lean_dec_ref(v_stray_1686_);
lean_dec_ref(v_files_1685_);
lean_dec_ref(v_blocks_1684_);
lean_dec_ref(v_scan_1639_);
lean_dec_ref(v_lang_1635_);
lean_dec_ref(v_root_1634_);
return v___x_1697_;
}
}
else
{
lean_object* v_a_1702_; 
lean_dec(v_s_1680_);
lean_dec_ref(v_scan_1639_);
v_a_1702_ = lean_ctor_get(v___x_1691_, 0);
lean_inc(v_a_1702_);
lean_dec_ref_known(v___x_1691_, 1);
v___y_1655_ = v___x_1687_;
v___y_1656_ = v_stray_1686_;
v___y_1657_ = v_blocks_1684_;
v___y_1658_ = v_files_1685_;
v_rows_1659_ = v_a_1702_;
goto v___jp_1654_;
}
}
else
{
lean_dec_ref(v_stray_1686_);
lean_dec_ref(v_files_1685_);
lean_dec_ref(v_blocks_1684_);
lean_dec(v_s_1680_);
lean_dec_ref(v_scan_1639_);
lean_dec_ref(v_lang_1635_);
lean_dec_ref(v_root_1634_);
return v___x_1691_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus___boxed(lean_object* v_root_1716_, lean_object* v_lang_1717_, lean_object* v_compiler_1718_, lean_object* v_supports_1719_, lean_object* v_manifest_1720_, lean_object* v_scan_1721_, lean_object* v_a_1722_){
_start:
{
lean_object* v_res_1723_; 
v_res_1723_ = lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_blockStatus(v_root_1716_, v_lang_1717_, v_compiler_1718_, v_supports_1719_, v_manifest_1720_, v_scan_1721_);
lean_dec_ref(v_manifest_1720_);
lean_dec_ref(v_supports_1719_);
lean_dec_ref(v_compiler_1718_);
return v_res_1723_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7(lean_object* v_n_1724_, lean_object* v_as_1725_, lean_object* v_lo_1726_, lean_object* v_hi_1727_, lean_object* v_w_1728_, lean_object* v_hlo_1729_, lean_object* v_hhi_1730_){
_start:
{
lean_object* v___x_1731_; 
v___x_1731_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___redArg(v_n_1724_, v_as_1725_, v_lo_1726_, v_hi_1727_);
return v___x_1731_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7___boxed(lean_object* v_n_1732_, lean_object* v_as_1733_, lean_object* v_lo_1734_, lean_object* v_hi_1735_, lean_object* v_w_1736_, lean_object* v_hlo_1737_, lean_object* v_hhi_1738_){
_start:
{
lean_object* v_res_1739_; 
v_res_1739_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7(v_n_1732_, v_as_1733_, v_lo_1734_, v_hi_1735_, v_w_1736_, v_hlo_1737_, v_hhi_1738_);
lean_dec(v_hi_1735_);
lean_dec(v_n_1732_);
return v_res_1739_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9(lean_object* v_n_1740_, lean_object* v_lo_1741_, lean_object* v_hi_1742_, lean_object* v_hhi_1743_, lean_object* v_pivot_1744_, lean_object* v_as_1745_, lean_object* v_i_1746_, lean_object* v_k_1747_, lean_object* v_ilo_1748_, lean_object* v_ik_1749_, lean_object* v_w_1750_){
_start:
{
lean_object* v___x_1751_; 
v___x_1751_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___redArg(v_hi_1742_, v_pivot_1744_, v_as_1745_, v_i_1746_, v_k_1747_);
return v___x_1751_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9___boxed(lean_object* v_n_1752_, lean_object* v_lo_1753_, lean_object* v_hi_1754_, lean_object* v_hhi_1755_, lean_object* v_pivot_1756_, lean_object* v_as_1757_, lean_object* v_i_1758_, lean_object* v_k_1759_, lean_object* v_ilo_1760_, lean_object* v_ik_1761_, lean_object* v_w_1762_){
_start:
{
lean_object* v_res_1763_; 
v_res_1763_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Manifest_blockStatus_spec__7_spec__9(v_n_1752_, v_lo_1753_, v_hi_1754_, v_hhi_1755_, v_pivot_1756_, v_as_1757_, v_i_1758_, v_k_1759_, v_ilo_1760_, v_ik_1761_, v_w_1762_);
lean_dec_ref(v_pivot_1756_);
lean_dec(v_hi_1754_);
lean_dec(v_lo_1753_);
lean_dec(v_n_1752_);
return v_res_1763_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Project(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Manifest(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Project(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName = _init_lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_Manifest_fileName);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
