// Lean compiler output
// Module: Leanfran.Config
// Imports: public import Init public meta import Init public import Lake.Toml.Load public import Leanfran.Embed.Types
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
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_instBEqLockObligation_beq_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_FileMap_ofString(lean_object*);
lean_object* l_Lean_FileMap_toPosition(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_Lean_Syntax_getPos_x3f(lean_object*, uint8_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
uint32_t lean_string_utf8_get_fast(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* lean_string_utf8_next_fast(lean_object*, lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
uint8_t l_System_FilePath_isAbsolute(lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l___private_Lean_Data_Name_0__Lean_Name_quickCmpImpl___boxed(lean_object*, lean_object*);
lean_object* l_Lake_Toml_RBDict_findEntry_x3f___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_string_utf8_extract(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_Pos_revSkipWhile___at___00Lean_Parser_Tactic_Doc_getTacticExtensionString_spec__1(lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_Pos_prevn(lean_object*, lean_object*, lean_object*);
uint8_t l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Name_str___override(lean_object*, lean_object*);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lean_string_utf8_set(lean_object*, lean_object*, uint32_t);
lean_object* l_Char_utf8Size(uint32_t);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
uint32_t lean_uint32_add(uint32_t, uint32_t);
lean_object* l_List_head_x3f___redArg(lean_object*);
lean_object* l_Lean_JsonNumber_fromInt(lean_object*);
lean_object* l_Lean_JsonNumber_fromFloat_x3f(double);
lean_object* l_Sum_elim___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lake_Toml_DateTime_toString(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* l_Lean_Parser_mkInputContext___redArg(lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* l_Lake_Toml_loadToml(lean_object*);
lean_object* l_Lean_MessageLog_toList(lean_object*);
lean_object* l_Lean_MessageData_toString(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_display(lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "leanfran.toml"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_fileName = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ": error: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "="};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyString(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "unknown key '"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_known(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_known___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = "' must be a string"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l___private_Lean_Data_Name_0__Lean_Name_quickCmpImpl___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_string___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "' is required"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_string___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = "' must be an array of tables ([["};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "]])"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "' must be a table (["};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "])"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__1(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Config_json___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_json___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Config_json___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Config_json___lam__1, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_json___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Config_json_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorIdx(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_string_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_string_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_strings_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_strings_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_paths_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_paths_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_patterns_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_patterns_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_outputDir_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_outputDir_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_choices_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_choices_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind_default;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Embed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Models"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Csimp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Lib"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Model"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__4_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*5, .m_other = 0, .m_tag = 246}, .m_size = 5, .m_capacity = 5, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__5_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static size_t lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "rust"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "paths"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__1_value),((lean_object*)(((size_t)(2) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "LeanRustGen"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "LeanRustCsimp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__5_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "python"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Python"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "typescript"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "tag-key"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__13_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__14_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "option"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "null"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__16_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "undefined"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__17_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__16_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__17_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__18_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 5}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__18_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__19_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__15_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__19_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__20_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__14_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__20_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__21 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__21_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "Ts"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__22 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__22_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "clojure"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__25_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LeanCljEmbed"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__28 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__28_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LeanCljCsimp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__29 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__29_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__30_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "LeanCljModel"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__30 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__30_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__31_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Clj"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__31 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__31_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 246}, .m_size = 4, .m_capacity = 4, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__28_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__29_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__30_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__31_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__32 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__32_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__34_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "php"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__34 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__34_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__35_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Php"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__35 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__35_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__38_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "go"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__38 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__38_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__39_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "Go"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__39 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__39_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__42_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "c"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__42 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__42_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "sources"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__44_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43_value),((lean_object*)(((size_t)(3) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__44 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__44_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "lean-files"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__46_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45_value),((lean_object*)(((size_t)(3) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__46 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__46_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "cflags"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__48_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__48 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__48_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__49_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "output-dir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__49 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__49_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__50_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__49_value),((lean_object*)(((size_t)(4) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__50 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__50_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__51_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 246}, .m_size = 4, .m_capacity = 4, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__44_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__46_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__48_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__50_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__51 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__51_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__52_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "LeanfranBlocks"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__52 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__52_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__53_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "LeanCCsimp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__53 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__53_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__54_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "LeanfranExport"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__54 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__54_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__55_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "LeanfranModels"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__55 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__55_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__56_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = "LeanfranProject"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__56 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__56_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__57_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "LeanfranC"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__57 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__57_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__58_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "LeanCLib"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__58 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__58_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__59_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "LeanCModel"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__59 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__59_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__60_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*8, .m_other = 0, .m_tag = 246}, .m_size = 8, .m_capacity = 8, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__52_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__53_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__54_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__55_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__56_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__57_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__58_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__59_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__60 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__60_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__61_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__42_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__51_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__60_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__61 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__61_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__62_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "java"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__62 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__62_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__63_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "classpath"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__63 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__63_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__64_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__63_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__64 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__64_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__66_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Java"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__66 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__66_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__69_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "ruby"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__69 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__69_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__70_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Ruby"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__70 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__70_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__73_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "swift"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__73 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__73_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__74_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "Swift"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__74 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__74_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__77_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "csharp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__77 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__77_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__78_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "cli"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__78 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__78_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__79_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__78_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__79 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__79_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__81_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CSharp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__81 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__81_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__84_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "elixir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__84 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__84_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__85_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "ebin"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__85 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__85_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__86_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__85_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__86 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__86_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__88_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Elixir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__88 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__88_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__91_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "kotlin"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__91 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__91_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__92_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "compiler"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__92 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__92_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__93_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__92_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__93 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__93_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__94_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "libraries"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__94 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__94_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__95_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__94_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__95 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__95_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__96_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "language-version"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__96 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__96_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__97_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__96_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__97 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__97_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__98_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*5, .m_other = 0, .m_tag = 246}, .m_size = 5, .m_capacity = 5, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__64_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__93_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__95_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__97_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__98 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__98_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__99_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Kotlin"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__99 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__99_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__102_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "cpp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__102 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__102_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__103_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "namespace"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__103 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__103_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__104_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__103_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__104 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__104_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__105_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "compile-commands"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__105 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__105_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__106_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__105_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__106 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__106_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__107_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "cxxflags"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__107 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__107_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__108_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__107_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__108 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__108_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__109_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "clang"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__109 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__109_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__110_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__109_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__110 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__110_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__111_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*6, .m_other = 0, .m_tag = 246}, .m_size = 6, .m_capacity = 6, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__44_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__50_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__104_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__106_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__108_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__110_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__111 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__111_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__112_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Cpp"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__112 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__112_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedEmbed_default___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__0_value),LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedConfig_default___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ".."};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 42, .m_capacity = 42, .m_length = 41, .m_data = "expected a path inside the project, got '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 30, .m_capacity = 30, .m_length = 29, .m_data = "' must be an array of strings"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_mapAux___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5(uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "' is empty"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " or "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "' must be "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ".leanfran"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = ".git"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "reserved output path '"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "' must be a table ([embed."};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 42, .m_capacity = 42, .m_length = 41, .m_data = "' is not a language of [embed]; expected "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "embed"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__0_value),LEAN_SCALAR_PTR_LITERAL(135, 170, 146, 65, 201, 241, 167, 229)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__0_value),LEAN_SCALAR_PTR_LITERAL(84, 246, 234, 130, 97, 205, 144, 82)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "path"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__2_value),LEAN_SCALAR_PTR_LITERAL(13, 173, 251, 55, 140, 124, 51, 22)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0(size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "require"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0_value),LEAN_SCALAR_PTR_LITERAL(133, 47, 13, 250, 185, 150, 86, 12)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "'require' must be \"proved\""};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "check"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__1_value),LEAN_SCALAR_PTR_LITERAL(158, 105, 224, 152, 247, 148, 58, 69)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "proved"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__5_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "'packages-dir' must be a string"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lake"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__1_value),LEAN_SCALAR_PTR_LITERAL(83, 223, 95, 213, 131, 226, 164, 70)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "packages-dir"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__3_value),LEAN_SCALAR_PTR_LITERAL(6, 203, 240, 172, 187, 255, 100, 190)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "'packages-dir' is empty"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 59, .m_capacity = 59, .m_length = 58, .m_data = "move the leanfran settings to leanfran.toml ([embed.c]): '"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "' is '"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "' of [embed.c]"};
static const lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__43_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__45_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__47_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "out-dir"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__49_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__4_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "generate"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__0_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_read___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__0_value),LEAN_SCALAR_PTR_LITERAL(18, 236, 248, 173, 166, 236, 87, 45)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_read___closed__6_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_parse(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_parse___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Config_load___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Config_load___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error(lean_object* v_source_10_, lean_object* v_pos_11_, lean_object* v_message_12_){
_start:
{
lean_object* v_file_13_; lean_object* v_text_14_; lean_object* v___x_15_; lean_object* v_pos_16_; lean_object* v_line_17_; lean_object* v_column_18_; lean_object* v___x_19_; lean_object* v___x_20_; lean_object* v___x_21_; lean_object* v___x_22_; lean_object* v___x_23_; lean_object* v___x_24_; lean_object* v___x_25_; lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; 
v_file_13_ = lean_ctor_get(v_source_10_, 0);
lean_inc_ref(v_file_13_);
v_text_14_ = lean_ctor_get(v_source_10_, 1);
lean_inc_ref(v_text_14_);
lean_dec_ref(v_source_10_);
v___x_15_ = l_Lean_FileMap_ofString(v_text_14_);
v_pos_16_ = l_Lean_FileMap_toPosition(v___x_15_, v_pos_11_);
v_line_17_ = lean_ctor_get(v_pos_16_, 0);
lean_inc(v_line_17_);
v_column_18_ = lean_ctor_get(v_pos_16_, 1);
lean_inc(v_column_18_);
lean_dec_ref(v_pos_16_);
v___x_19_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__0));
v___x_20_ = lean_string_append(v_file_13_, v___x_19_);
v___x_21_ = l_Nat_reprFast(v_line_17_);
v___x_22_ = lean_string_append(v___x_20_, v___x_21_);
lean_dec_ref(v___x_21_);
v___x_23_ = lean_string_append(v___x_22_, v___x_19_);
v___x_24_ = lean_unsigned_to_nat(1u);
v___x_25_ = lean_nat_add(v_column_18_, v___x_24_);
lean_dec(v_column_18_);
v___x_26_ = l_Nat_reprFast(v___x_25_);
v___x_27_ = lean_string_append(v___x_23_, v___x_26_);
lean_dec_ref(v___x_26_);
v___x_28_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__1));
v___x_29_ = lean_string_append(v___x_27_, v___x_28_);
v___x_30_ = lean_string_append(v___x_29_, v_message_12_);
return v___x_30_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Source_error___boxed(lean_object* v_source_31_, lean_object* v_pos_32_, lean_object* v_message_33_){
_start:
{
lean_object* v_res_34_; 
v_res_34_ = lp_leanfran_x2dcpp_Leanfran_Config_Source_error(v_source_31_, v_pos_32_, v_message_33_);
lean_dec_ref(v_message_33_);
lean_dec(v_pos_32_);
return v_res_34_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(lean_object* v_ref_35_, lean_object* v_message_36_, lean_object* v_a_37_){
_start:
{
lean_object* v___y_39_; uint8_t v___x_42_; lean_object* v___x_43_; 
v___x_42_ = 0;
v___x_43_ = l_Lean_Syntax_getPos_x3f(v_ref_35_, v___x_42_);
if (lean_obj_tag(v___x_43_) == 0)
{
lean_object* v___x_44_; 
v___x_44_ = lean_unsigned_to_nat(0u);
v___y_39_ = v___x_44_;
goto v___jp_38_;
}
else
{
lean_object* v_val_45_; 
v_val_45_ = lean_ctor_get(v___x_43_, 0);
lean_inc(v_val_45_);
lean_dec_ref_known(v___x_43_, 1);
v___y_39_ = v_val_45_;
goto v___jp_38_;
}
v___jp_38_:
{
lean_object* v___x_40_; lean_object* v___x_41_; 
lean_inc_ref(v_a_37_);
v___x_40_ = lp_leanfran_x2dcpp_Leanfran_Config_Source_error(v_a_37_, v___y_39_, v_message_36_);
lean_dec(v___y_39_);
v___x_41_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_41_, 0, v___x_40_);
return v___x_41_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg___boxed(lean_object* v_ref_46_, lean_object* v_message_47_, lean_object* v_a_48_){
_start:
{
lean_object* v_res_49_; 
v_res_49_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_46_, v_message_47_, v_a_48_);
lean_dec_ref(v_a_48_);
lean_dec_ref(v_message_47_);
lean_dec(v_ref_46_);
return v_res_49_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt(lean_object* v_00_u03b1_50_, lean_object* v_ref_51_, lean_object* v_message_52_, lean_object* v_a_53_){
_start:
{
lean_object* v___x_54_; 
v___x_54_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_51_, v_message_52_, v_a_53_);
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failAt___boxed(lean_object* v_00_u03b1_55_, lean_object* v_ref_56_, lean_object* v_message_57_, lean_object* v_a_58_){
_start:
{
lean_object* v_res_59_; 
v_res_59_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt(v_00_u03b1_55_, v_ref_56_, v_message_57_, v_a_58_);
lean_dec_ref(v_a_58_);
lean_dec_ref(v_message_57_);
lean_dec(v_ref_56_);
return v_res_59_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1(void){
_start:
{
lean_object* v___x_61_; lean_object* v___x_62_; 
v___x_61_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__0));
v___x_62_ = lean_string_utf8_byte_size(v___x_61_);
return v___x_62_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos(lean_object* v_text_63_, lean_object* v_key_64_, lean_object* v_ref_65_){
_start:
{
lean_object* v___y_67_; uint8_t v___x_93_; lean_object* v___x_94_; 
v___x_93_ = 0;
v___x_94_ = l_Lean_Syntax_getPos_x3f(v_ref_65_, v___x_93_);
if (lean_obj_tag(v___x_94_) == 0)
{
lean_object* v___x_95_; 
v___x_95_ = lean_unsigned_to_nat(0u);
v___y_67_ = v___x_95_;
goto v___jp_66_;
}
else
{
lean_object* v_val_96_; 
v_val_96_ = lean_ctor_get(v___x_94_, 0);
lean_inc(v_val_96_);
lean_dec_ref_known(v___x_94_, 1);
v___y_67_ = v_val_96_;
goto v___jp_66_;
}
v___jp_66_:
{
lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; lean_object* v___x_72_; lean_object* v___x_73_; lean_object* v_before_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; uint8_t v___x_78_; 
v___x_68_ = lean_unsigned_to_nat(0u);
v___x_69_ = lean_string_utf8_extract(v_text_63_, v___x_68_, v___y_67_);
v___x_70_ = lean_string_utf8_byte_size(v___x_69_);
lean_inc_ref(v___x_69_);
v___x_71_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_71_, 0, v___x_69_);
lean_ctor_set(v___x_71_, 1, v___x_68_);
lean_ctor_set(v___x_71_, 2, v___x_70_);
v___x_72_ = l_String_Slice_Pos_revSkipWhile___at___00Lean_Parser_Tactic_Doc_getTacticExtensionString_spec__1(v___x_71_, v___x_70_);
lean_dec_ref_known(v___x_71_, 3);
v___x_73_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_73_, 0, v___x_69_);
lean_ctor_set(v___x_73_, 1, v___x_68_);
lean_ctor_set(v___x_73_, 2, v___x_72_);
v_before_74_ = l_String_Slice_toString(v___x_73_);
lean_dec_ref_known(v___x_73_, 3);
v___x_75_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__0));
v___x_76_ = lean_string_utf8_byte_size(v_before_74_);
v___x_77_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1, &lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_keyPos___closed__1);
v___x_78_ = lean_nat_dec_le(v___x_77_, v___x_76_);
if (v___x_78_ == 0)
{
lean_dec_ref(v_before_74_);
return v___y_67_;
}
else
{
lean_object* v___x_79_; uint8_t v___x_80_; 
v___x_79_ = lean_nat_sub(v___x_76_, v___x_77_);
v___x_80_ = lean_string_memcmp(v_before_74_, v___x_75_, v___x_79_, v___x_68_, v___x_77_);
lean_dec(v___x_79_);
if (v___x_80_ == 0)
{
lean_dec_ref(v_before_74_);
return v___y_67_;
}
else
{
lean_object* v___x_81_; lean_object* v___x_82_; lean_object* v___x_83_; lean_object* v___x_84_; lean_object* v___x_85_; lean_object* v___x_86_; lean_object* v_before_87_; lean_object* v___x_88_; lean_object* v___x_89_; uint8_t v___x_90_; 
v___x_81_ = lean_unsigned_to_nat(1u);
lean_inc_ref_n(v_before_74_, 2);
v___x_82_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_82_, 0, v_before_74_);
lean_ctor_set(v___x_82_, 1, v___x_68_);
lean_ctor_set(v___x_82_, 2, v___x_76_);
v___x_83_ = l_String_Slice_Pos_prevn(v___x_82_, v___x_76_, v___x_81_);
lean_dec_ref_known(v___x_82_, 3);
lean_inc(v___x_83_);
v___x_84_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_84_, 0, v_before_74_);
lean_ctor_set(v___x_84_, 1, v___x_68_);
lean_ctor_set(v___x_84_, 2, v___x_83_);
v___x_85_ = l_String_Slice_Pos_revSkipWhile___at___00Lean_Parser_Tactic_Doc_getTacticExtensionString_spec__1(v___x_84_, v___x_83_);
lean_dec_ref_known(v___x_84_, 3);
v___x_86_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_86_, 0, v_before_74_);
lean_ctor_set(v___x_86_, 1, v___x_68_);
lean_ctor_set(v___x_86_, 2, v___x_85_);
v_before_87_ = l_String_Slice_toString(v___x_86_);
lean_dec_ref_known(v___x_86_, 3);
v___x_88_ = lean_string_utf8_byte_size(v_before_87_);
v___x_89_ = lean_string_utf8_byte_size(v_key_64_);
v___x_90_ = lean_nat_dec_le(v___x_89_, v___x_88_);
if (v___x_90_ == 0)
{
lean_dec_ref(v_before_87_);
return v___y_67_;
}
else
{
lean_object* v___x_91_; uint8_t v___x_92_; 
v___x_91_ = lean_nat_sub(v___x_88_, v___x_89_);
v___x_92_ = lean_string_memcmp(v_before_87_, v_key_64_, v___x_91_, v___x_68_, v___x_89_);
lean_dec_ref(v_before_87_);
if (v___x_92_ == 0)
{
lean_dec(v___x_91_);
return v___y_67_;
}
else
{
lean_dec(v___y_67_);
return v___x_91_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyPos___boxed(lean_object* v_text_97_, lean_object* v_key_98_, lean_object* v_ref_99_){
_start:
{
lean_object* v_res_100_; 
v_res_100_ = lp_leanfran_x2dcpp_Leanfran_Config_keyPos(v_text_97_, v_key_98_, v_ref_99_);
lean_dec(v_ref_99_);
lean_dec_ref(v_key_98_);
lean_dec_ref(v_text_97_);
return v_res_100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(lean_object* v_key_101_, lean_object* v_ref_102_, lean_object* v_message_103_, lean_object* v_a_104_){
_start:
{
lean_object* v_text_105_; lean_object* v___x_106_; lean_object* v___x_107_; lean_object* v___x_108_; 
v_text_105_ = lean_ctor_get(v_a_104_, 1);
v___x_106_ = lp_leanfran_x2dcpp_Leanfran_Config_keyPos(v_text_105_, v_key_101_, v_ref_102_);
lean_inc_ref(v_a_104_);
v___x_107_ = lp_leanfran_x2dcpp_Leanfran_Config_Source_error(v_a_104_, v___x_106_, v_message_103_);
lean_dec(v___x_106_);
v___x_108_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_108_, 0, v___x_107_);
return v___x_108_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg___boxed(lean_object* v_key_109_, lean_object* v_ref_110_, lean_object* v_message_111_, lean_object* v_a_112_){
_start:
{
lean_object* v_res_113_; 
v_res_113_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(v_key_109_, v_ref_110_, v_message_111_, v_a_112_);
lean_dec_ref(v_a_112_);
lean_dec_ref(v_message_111_);
lean_dec(v_ref_110_);
lean_dec_ref(v_key_109_);
return v_res_113_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey(lean_object* v_00_u03b1_114_, lean_object* v_key_115_, lean_object* v_ref_116_, lean_object* v_message_117_, lean_object* v_a_118_){
_start:
{
lean_object* v___x_119_; 
v___x_119_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(v_key_115_, v_ref_116_, v_message_117_, v_a_118_);
return v___x_119_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_failKey___boxed(lean_object* v_00_u03b1_120_, lean_object* v_key_121_, lean_object* v_ref_122_, lean_object* v_message_123_, lean_object* v_a_124_){
_start:
{
lean_object* v_res_125_; 
v_res_125_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey(v_00_u03b1_120_, v_key_121_, v_ref_122_, v_message_123_, v_a_124_);
lean_dec_ref(v_a_124_);
lean_dec_ref(v_message_123_);
lean_dec(v_ref_122_);
lean_dec_ref(v_key_121_);
return v_res_125_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_keyString(lean_object* v_x_126_){
_start:
{
lean_object* v_n_128_; 
if (lean_obj_tag(v_x_126_) == 1)
{
lean_object* v_pre_131_; 
v_pre_131_ = lean_ctor_get(v_x_126_, 0);
if (lean_obj_tag(v_pre_131_) == 0)
{
lean_object* v_str_132_; 
v_str_132_ = lean_ctor_get(v_x_126_, 1);
lean_inc_ref(v_str_132_);
lean_dec_ref_known(v_x_126_, 2);
return v_str_132_;
}
else
{
v_n_128_ = v_x_126_;
goto v___jp_127_;
}
}
else
{
v_n_128_ = v_x_126_;
goto v___jp_127_;
}
v___jp_127_:
{
uint8_t v___x_129_; lean_object* v___x_130_; 
v___x_129_ = 0;
v___x_130_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_n_128_, v___x_129_);
return v___x_130_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0(lean_object* v_keys_135_, lean_object* v_as_136_, size_t v_sz_137_, size_t v_i_138_, lean_object* v_b_139_, lean_object* v___y_140_){
_start:
{
lean_object* v_a_142_; uint8_t v___x_146_; 
v___x_146_ = lean_usize_dec_lt(v_i_138_, v_sz_137_);
if (v___x_146_ == 0)
{
lean_object* v___x_147_; 
v___x_147_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_147_, 0, v_b_139_);
return v___x_147_;
}
else
{
lean_object* v_a_148_; lean_object* v_fst_149_; lean_object* v_snd_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___y_154_; uint8_t v___x_160_; 
v_a_148_ = lean_array_uget_borrowed(v_as_136_, v_i_138_);
v_fst_149_ = lean_ctor_get(v_a_148_, 0);
v_snd_150_ = lean_ctor_get(v_a_148_, 1);
v___x_151_ = lean_box(0);
lean_inc(v_fst_149_);
v___x_152_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_fst_149_);
v___x_160_ = l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(v___x_152_, v_keys_135_);
if (v___x_160_ == 0)
{
lean_object* v_ref_161_; 
v_ref_161_ = lean_ctor_get(v_snd_150_, 0);
lean_inc(v_ref_161_);
v___y_154_ = v_ref_161_;
goto v___jp_153_;
}
else
{
lean_dec_ref(v___x_152_);
v_a_142_ = v___x_151_;
goto v___jp_141_;
}
v___jp_153_:
{
lean_object* v___x_155_; lean_object* v___x_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; 
v___x_155_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__0));
v___x_156_ = lean_string_append(v___x_155_, v___x_152_);
v___x_157_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_158_ = lean_string_append(v___x_156_, v___x_157_);
v___x_159_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(v___x_152_, v___y_154_, v___x_158_, v___y_140_);
lean_dec_ref(v___x_158_);
lean_dec(v___y_154_);
lean_dec_ref(v___x_152_);
if (lean_obj_tag(v___x_159_) == 0)
{
return v___x_159_;
}
else
{
lean_dec_ref_known(v___x_159_, 1);
v_a_142_ = v___x_151_;
goto v___jp_141_;
}
}
}
v___jp_141_:
{
size_t v___x_143_; size_t v___x_144_; 
v___x_143_ = ((size_t)1ULL);
v___x_144_ = lean_usize_add(v_i_138_, v___x_143_);
v_i_138_ = v___x_144_;
v_b_139_ = v_a_142_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___boxed(lean_object* v_keys_162_, lean_object* v_as_163_, lean_object* v_sz_164_, lean_object* v_i_165_, lean_object* v_b_166_, lean_object* v___y_167_){
_start:
{
size_t v_sz_boxed_168_; size_t v_i_boxed_169_; lean_object* v_res_170_; 
v_sz_boxed_168_ = lean_unbox_usize(v_sz_164_);
lean_dec(v_sz_164_);
v_i_boxed_169_ = lean_unbox_usize(v_i_165_);
lean_dec(v_i_165_);
v_res_170_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0(v_keys_162_, v_as_163_, v_sz_boxed_168_, v_i_boxed_169_, v_b_166_, v___y_167_);
lean_dec_ref(v___y_167_);
lean_dec_ref(v_as_163_);
lean_dec(v_keys_162_);
return v_res_170_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_known(lean_object* v_table_173_, lean_object* v_keys_174_, lean_object* v_a_175_){
_start:
{
lean_object* v_items_176_; lean_object* v___x_177_; size_t v_sz_178_; size_t v___x_179_; lean_object* v___x_180_; 
v_items_176_ = lean_ctor_get(v_table_173_, 0);
v___x_177_ = lean_box(0);
v_sz_178_ = lean_array_size(v_items_176_);
v___x_179_ = ((size_t)0ULL);
v___x_180_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0(v_keys_174_, v_items_176_, v_sz_178_, v___x_179_, v___x_177_, v_a_175_);
if (lean_obj_tag(v___x_180_) == 0)
{
return v___x_180_;
}
else
{
lean_object* v___x_181_; 
lean_dec_ref_known(v___x_180_, 1);
v___x_181_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_181_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_known___boxed(lean_object* v_table_182_, lean_object* v_keys_183_, lean_object* v_a_184_){
_start:
{
lean_object* v_res_185_; 
v_res_185_ = lp_leanfran_x2dcpp_Leanfran_Config_known(v_table_182_, v_keys_183_, v_a_184_);
lean_dec_ref(v_a_184_);
lean_dec(v_keys_183_);
lean_dec_ref(v_table_182_);
return v_res_185_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f(lean_object* v_table_190_, lean_object* v_key_191_, lean_object* v_a_192_){
_start:
{
lean_object* v___y_194_; lean_object* v___x_201_; lean_object* v___x_202_; 
v___x_201_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
lean_inc(v_key_191_);
v___x_202_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_201_, v_key_191_, v_table_190_);
if (lean_obj_tag(v___x_202_) == 0)
{
lean_object* v___x_203_; 
lean_dec(v_key_191_);
v___x_203_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2));
return v___x_203_;
}
else
{
lean_object* v_val_204_; lean_object* v___x_206_; uint8_t v_isShared_207_; uint8_t v_isSharedCheck_215_; 
v_val_204_ = lean_ctor_get(v___x_202_, 0);
v_isSharedCheck_215_ = !lean_is_exclusive(v___x_202_);
if (v_isSharedCheck_215_ == 0)
{
v___x_206_ = v___x_202_;
v_isShared_207_ = v_isSharedCheck_215_;
goto v_resetjp_205_;
}
else
{
lean_inc(v_val_204_);
lean_dec(v___x_202_);
v___x_206_ = lean_box(0);
v_isShared_207_ = v_isSharedCheck_215_;
goto v_resetjp_205_;
}
v_resetjp_205_:
{
lean_object* v_snd_208_; 
v_snd_208_ = lean_ctor_get(v_val_204_, 1);
lean_inc(v_snd_208_);
lean_dec(v_val_204_);
if (lean_obj_tag(v_snd_208_) == 0)
{
lean_object* v_s_209_; lean_object* v___x_211_; 
lean_dec(v_key_191_);
v_s_209_ = lean_ctor_get(v_snd_208_, 1);
lean_inc_ref(v_s_209_);
lean_dec_ref_known(v_snd_208_, 2);
if (v_isShared_207_ == 0)
{
lean_ctor_set(v___x_206_, 0, v_s_209_);
v___x_211_ = v___x_206_;
goto v_reusejp_210_;
}
else
{
lean_object* v_reuseFailAlloc_213_; 
v_reuseFailAlloc_213_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_213_, 0, v_s_209_);
v___x_211_ = v_reuseFailAlloc_213_;
goto v_reusejp_210_;
}
v_reusejp_210_:
{
lean_object* v___x_212_; 
v___x_212_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_212_, 0, v___x_211_);
return v___x_212_;
}
}
else
{
lean_object* v_ref_214_; 
lean_del_object(v___x_206_);
v_ref_214_ = lean_ctor_get(v_snd_208_, 0);
lean_inc(v_ref_214_);
lean_dec(v_snd_208_);
v___y_194_ = v_ref_214_;
goto v___jp_193_;
}
}
}
v___jp_193_:
{
lean_object* v___x_195_; lean_object* v___x_196_; lean_object* v___x_197_; lean_object* v___x_198_; lean_object* v___x_199_; lean_object* v___x_200_; 
v___x_195_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_196_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_key_191_);
v___x_197_ = lean_string_append(v___x_195_, v___x_196_);
lean_dec_ref(v___x_196_);
v___x_198_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0));
v___x_199_ = lean_string_append(v___x_197_, v___x_198_);
v___x_200_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_194_, v___x_199_, v_a_192_);
lean_dec_ref(v___x_199_);
lean_dec(v___y_194_);
return v___x_200_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___boxed(lean_object* v_table_216_, lean_object* v_key_217_, lean_object* v_a_218_){
_start:
{
lean_object* v_res_219_; 
v_res_219_ = lp_leanfran_x2dcpp_Leanfran_Config_string_x3f(v_table_216_, v_key_217_, v_a_218_);
lean_dec_ref(v_a_218_);
return v_res_219_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string(lean_object* v_ref_221_, lean_object* v_table_222_, lean_object* v_key_223_, lean_object* v_a_224_){
_start:
{
lean_object* v___x_225_; 
lean_inc(v_key_223_);
v___x_225_ = lp_leanfran_x2dcpp_Leanfran_Config_string_x3f(v_table_222_, v_key_223_, v_a_224_);
if (lean_obj_tag(v___x_225_) == 0)
{
lean_object* v_a_226_; lean_object* v___x_228_; uint8_t v_isShared_229_; uint8_t v_isSharedCheck_233_; 
lean_dec(v_key_223_);
v_a_226_ = lean_ctor_get(v___x_225_, 0);
v_isSharedCheck_233_ = !lean_is_exclusive(v___x_225_);
if (v_isSharedCheck_233_ == 0)
{
v___x_228_ = v___x_225_;
v_isShared_229_ = v_isSharedCheck_233_;
goto v_resetjp_227_;
}
else
{
lean_inc(v_a_226_);
lean_dec(v___x_225_);
v___x_228_ = lean_box(0);
v_isShared_229_ = v_isSharedCheck_233_;
goto v_resetjp_227_;
}
v_resetjp_227_:
{
lean_object* v___x_231_; 
if (v_isShared_229_ == 0)
{
v___x_231_ = v___x_228_;
goto v_reusejp_230_;
}
else
{
lean_object* v_reuseFailAlloc_232_; 
v_reuseFailAlloc_232_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_232_, 0, v_a_226_);
v___x_231_ = v_reuseFailAlloc_232_;
goto v_reusejp_230_;
}
v_reusejp_230_:
{
return v___x_231_;
}
}
}
else
{
lean_object* v_a_234_; lean_object* v___x_236_; uint8_t v_isShared_237_; uint8_t v_isSharedCheck_248_; 
v_a_234_ = lean_ctor_get(v___x_225_, 0);
v_isSharedCheck_248_ = !lean_is_exclusive(v___x_225_);
if (v_isSharedCheck_248_ == 0)
{
v___x_236_ = v___x_225_;
v_isShared_237_ = v_isSharedCheck_248_;
goto v_resetjp_235_;
}
else
{
lean_inc(v_a_234_);
lean_dec(v___x_225_);
v___x_236_ = lean_box(0);
v_isShared_237_ = v_isSharedCheck_248_;
goto v_resetjp_235_;
}
v_resetjp_235_:
{
if (lean_obj_tag(v_a_234_) == 0)
{
lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; 
lean_del_object(v___x_236_);
v___x_238_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_239_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_key_223_);
v___x_240_ = lean_string_append(v___x_238_, v___x_239_);
lean_dec_ref(v___x_239_);
v___x_241_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string___closed__0));
v___x_242_ = lean_string_append(v___x_240_, v___x_241_);
v___x_243_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_221_, v___x_242_, v_a_224_);
lean_dec_ref(v___x_242_);
return v___x_243_;
}
else
{
lean_object* v_val_244_; lean_object* v___x_246_; 
lean_dec(v_key_223_);
v_val_244_ = lean_ctor_get(v_a_234_, 0);
lean_inc(v_val_244_);
lean_dec_ref_known(v_a_234_, 1);
if (v_isShared_237_ == 0)
{
lean_ctor_set(v___x_236_, 0, v_val_244_);
v___x_246_ = v___x_236_;
goto v_reusejp_245_;
}
else
{
lean_object* v_reuseFailAlloc_247_; 
v_reuseFailAlloc_247_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_247_, 0, v_val_244_);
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_string___boxed(lean_object* v_ref_249_, lean_object* v_table_250_, lean_object* v_key_251_, lean_object* v_a_252_){
_start:
{
lean_object* v_res_253_; 
v_res_253_ = lp_leanfran_x2dcpp_Leanfran_Config_string(v_ref_249_, v_table_250_, v_key_251_, v_a_252_);
lean_dec_ref(v_a_252_);
lean_dec(v_ref_249_);
return v_res_253_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0(lean_object* v_key_256_, lean_object* v_00_u03b1_257_, lean_object* v_ref_258_, lean_object* v___y_259_){
_start:
{
lean_object* v___x_260_; lean_object* v___x_261_; lean_object* v___x_262_; lean_object* v___x_263_; lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_267_; lean_object* v___x_268_; 
v___x_260_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_261_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_key_256_);
v___x_262_ = lean_string_append(v___x_260_, v___x_261_);
v___x_263_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__0));
v___x_264_ = lean_string_append(v___x_262_, v___x_263_);
v___x_265_ = lean_string_append(v___x_264_, v___x_261_);
lean_dec_ref(v___x_261_);
v___x_266_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__1));
v___x_267_ = lean_string_append(v___x_265_, v___x_266_);
v___x_268_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_258_, v___x_267_, v___y_259_);
lean_dec_ref(v___x_267_);
return v___x_268_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___boxed(lean_object* v_key_269_, lean_object* v_00_u03b1_270_, lean_object* v_ref_271_, lean_object* v___y_272_){
_start:
{
lean_object* v_res_273_; 
v_res_273_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0(v_key_269_, v_00_u03b1_270_, v_ref_271_, v___y_272_);
lean_dec_ref(v___y_272_);
lean_dec(v_ref_271_);
return v_res_273_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0(lean_object* v_key_274_, size_t v_sz_275_, size_t v_i_276_, lean_object* v_bs_277_, lean_object* v___y_278_){
_start:
{
uint8_t v___x_279_; 
v___x_279_ = lean_usize_dec_lt(v_i_276_, v_sz_275_);
if (v___x_279_ == 0)
{
lean_object* v___x_280_; 
lean_dec(v_key_274_);
v___x_280_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_280_, 0, v_bs_277_);
return v___x_280_;
}
else
{
lean_object* v_v_281_; lean_object* v___x_282_; lean_object* v_bs_x27_283_; lean_object* v_a_285_; lean_object* v___y_291_; 
v_v_281_ = lean_array_uget(v_bs_277_, v_i_276_);
v___x_282_ = lean_unsigned_to_nat(0u);
v_bs_x27_283_ = lean_array_uset(v_bs_277_, v_i_276_, v___x_282_);
if (lean_obj_tag(v_v_281_) == 6)
{
lean_object* v_ref_301_; lean_object* v_xs_302_; lean_object* v___x_304_; uint8_t v_isShared_305_; uint8_t v_isSharedCheck_309_; 
v_ref_301_ = lean_ctor_get(v_v_281_, 0);
v_xs_302_ = lean_ctor_get(v_v_281_, 1);
v_isSharedCheck_309_ = !lean_is_exclusive(v_v_281_);
if (v_isSharedCheck_309_ == 0)
{
v___x_304_ = v_v_281_;
v_isShared_305_ = v_isSharedCheck_309_;
goto v_resetjp_303_;
}
else
{
lean_inc(v_xs_302_);
lean_inc(v_ref_301_);
lean_dec(v_v_281_);
v___x_304_ = lean_box(0);
v_isShared_305_ = v_isSharedCheck_309_;
goto v_resetjp_303_;
}
v_resetjp_303_:
{
lean_object* v___x_307_; 
if (v_isShared_305_ == 0)
{
lean_ctor_set_tag(v___x_304_, 0);
v___x_307_ = v___x_304_;
goto v_reusejp_306_;
}
else
{
lean_object* v_reuseFailAlloc_308_; 
v_reuseFailAlloc_308_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_308_, 0, v_ref_301_);
lean_ctor_set(v_reuseFailAlloc_308_, 1, v_xs_302_);
v___x_307_ = v_reuseFailAlloc_308_;
goto v_reusejp_306_;
}
v_reusejp_306_:
{
v_a_285_ = v___x_307_;
goto v___jp_284_;
}
}
}
else
{
lean_object* v_ref_310_; lean_object* v___x_311_; 
v_ref_310_ = lean_ctor_get(v_v_281_, 0);
lean_inc(v_ref_310_);
lean_dec(v_v_281_);
lean_inc(v_key_274_);
v___x_311_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0(v_key_274_, lean_box(0), v_ref_310_, v___y_278_);
lean_dec(v_ref_310_);
v___y_291_ = v___x_311_;
goto v___jp_290_;
}
v___jp_284_:
{
size_t v___x_286_; size_t v___x_287_; lean_object* v___x_288_; 
v___x_286_ = ((size_t)1ULL);
v___x_287_ = lean_usize_add(v_i_276_, v___x_286_);
v___x_288_ = lean_array_uset(v_bs_x27_283_, v_i_276_, v_a_285_);
v_i_276_ = v___x_287_;
v_bs_277_ = v___x_288_;
goto _start;
}
v___jp_290_:
{
if (lean_obj_tag(v___y_291_) == 0)
{
lean_object* v_a_292_; lean_object* v___x_294_; uint8_t v_isShared_295_; uint8_t v_isSharedCheck_299_; 
lean_dec_ref(v_bs_x27_283_);
lean_dec(v_key_274_);
v_a_292_ = lean_ctor_get(v___y_291_, 0);
v_isSharedCheck_299_ = !lean_is_exclusive(v___y_291_);
if (v_isSharedCheck_299_ == 0)
{
v___x_294_ = v___y_291_;
v_isShared_295_ = v_isSharedCheck_299_;
goto v_resetjp_293_;
}
else
{
lean_inc(v_a_292_);
lean_dec(v___y_291_);
v___x_294_ = lean_box(0);
v_isShared_295_ = v_isSharedCheck_299_;
goto v_resetjp_293_;
}
v_resetjp_293_:
{
lean_object* v___x_297_; 
if (v_isShared_295_ == 0)
{
v___x_297_ = v___x_294_;
goto v_reusejp_296_;
}
else
{
lean_object* v_reuseFailAlloc_298_; 
v_reuseFailAlloc_298_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_298_, 0, v_a_292_);
v___x_297_ = v_reuseFailAlloc_298_;
goto v_reusejp_296_;
}
v_reusejp_296_:
{
return v___x_297_;
}
}
}
else
{
lean_object* v_a_300_; 
v_a_300_ = lean_ctor_get(v___y_291_, 0);
lean_inc(v_a_300_);
lean_dec_ref_known(v___y_291_, 1);
v_a_285_ = v_a_300_;
goto v___jp_284_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___boxed(lean_object* v_key_312_, lean_object* v_sz_313_, lean_object* v_i_314_, lean_object* v_bs_315_, lean_object* v___y_316_){
_start:
{
size_t v_sz_boxed_317_; size_t v_i_boxed_318_; lean_object* v_res_319_; 
v_sz_boxed_317_ = lean_unbox_usize(v_sz_313_);
lean_dec(v_sz_313_);
v_i_boxed_318_ = lean_unbox_usize(v_i_314_);
lean_dec(v_i_314_);
v_res_319_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0(v_key_312_, v_sz_boxed_317_, v_i_boxed_318_, v_bs_315_, v___y_316_);
lean_dec_ref(v___y_316_);
return v_res_319_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables(lean_object* v_table_324_, lean_object* v_key_325_, lean_object* v_a_326_){
_start:
{
lean_object* v_ref_328_; lean_object* v___y_329_; lean_object* v___x_339_; lean_object* v___x_340_; 
v___x_339_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
lean_inc(v_key_325_);
v___x_340_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_339_, v_key_325_, v_table_324_);
if (lean_obj_tag(v___x_340_) == 0)
{
lean_object* v___x_341_; 
lean_dec(v_key_325_);
v___x_341_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_tables___closed__1));
return v___x_341_;
}
else
{
lean_object* v_val_342_; lean_object* v_snd_343_; 
v_val_342_ = lean_ctor_get(v___x_340_, 0);
lean_inc(v_val_342_);
lean_dec_ref_known(v___x_340_, 1);
v_snd_343_ = lean_ctor_get(v_val_342_, 1);
lean_inc(v_snd_343_);
lean_dec(v_val_342_);
if (lean_obj_tag(v_snd_343_) == 5)
{
lean_object* v_xs_344_; size_t v_sz_345_; size_t v___x_346_; lean_object* v___x_347_; 
v_xs_344_ = lean_ctor_get(v_snd_343_, 1);
lean_inc_ref(v_xs_344_);
lean_dec_ref_known(v_snd_343_, 2);
v_sz_345_ = lean_array_size(v_xs_344_);
v___x_346_ = ((size_t)0ULL);
v___x_347_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0(v_key_325_, v_sz_345_, v___x_346_, v_xs_344_, v_a_326_);
return v___x_347_;
}
else
{
lean_object* v_ref_348_; 
v_ref_348_ = lean_ctor_get(v_snd_343_, 0);
lean_inc(v_ref_348_);
lean_dec(v_snd_343_);
v_ref_328_ = v_ref_348_;
v___y_329_ = v_a_326_;
goto v___jp_327_;
}
}
v___jp_327_:
{
lean_object* v___x_330_; lean_object* v___x_331_; lean_object* v___x_332_; lean_object* v___x_333_; lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; 
v___x_330_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_331_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_key_325_);
v___x_332_ = lean_string_append(v___x_330_, v___x_331_);
v___x_333_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__0));
v___x_334_ = lean_string_append(v___x_332_, v___x_333_);
v___x_335_ = lean_string_append(v___x_334_, v___x_331_);
lean_dec_ref(v___x_331_);
v___x_336_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_tables_spec__0___lam__0___closed__1));
v___x_337_ = lean_string_append(v___x_335_, v___x_336_);
v___x_338_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_328_, v___x_337_, v___y_329_);
lean_dec_ref(v___x_337_);
lean_dec(v_ref_328_);
return v___x_338_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_tables___boxed(lean_object* v_table_349_, lean_object* v_key_350_, lean_object* v_a_351_){
_start:
{
lean_object* v_res_352_; 
v_res_352_ = lp_leanfran_x2dcpp_Leanfran_Config_tables(v_table_349_, v_key_350_, v_a_351_);
lean_dec_ref(v_a_351_);
return v_res_352_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(lean_object* v_table_357_, lean_object* v_key_358_, lean_object* v_a_359_){
_start:
{
lean_object* v___y_361_; lean_object* v___x_371_; lean_object* v___x_372_; 
v___x_371_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
lean_inc(v_key_358_);
v___x_372_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_371_, v_key_358_, v_table_357_);
if (lean_obj_tag(v___x_372_) == 0)
{
lean_object* v___x_373_; 
lean_dec(v_key_358_);
v___x_373_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__2));
return v___x_373_;
}
else
{
lean_object* v_val_374_; lean_object* v___x_376_; uint8_t v_isShared_377_; uint8_t v_isSharedCheck_394_; 
v_val_374_ = lean_ctor_get(v___x_372_, 0);
v_isSharedCheck_394_ = !lean_is_exclusive(v___x_372_);
if (v_isSharedCheck_394_ == 0)
{
v___x_376_ = v___x_372_;
v_isShared_377_ = v_isSharedCheck_394_;
goto v_resetjp_375_;
}
else
{
lean_inc(v_val_374_);
lean_dec(v___x_372_);
v___x_376_ = lean_box(0);
v_isShared_377_ = v_isSharedCheck_394_;
goto v_resetjp_375_;
}
v_resetjp_375_:
{
lean_object* v_snd_378_; lean_object* v___x_380_; uint8_t v_isShared_381_; uint8_t v_isSharedCheck_392_; 
v_snd_378_ = lean_ctor_get(v_val_374_, 1);
v_isSharedCheck_392_ = !lean_is_exclusive(v_val_374_);
if (v_isSharedCheck_392_ == 0)
{
lean_object* v_unused_393_; 
v_unused_393_ = lean_ctor_get(v_val_374_, 0);
lean_dec(v_unused_393_);
v___x_380_ = v_val_374_;
v_isShared_381_ = v_isSharedCheck_392_;
goto v_resetjp_379_;
}
else
{
lean_inc(v_snd_378_);
lean_dec(v_val_374_);
v___x_380_ = lean_box(0);
v_isShared_381_ = v_isSharedCheck_392_;
goto v_resetjp_379_;
}
v_resetjp_379_:
{
if (lean_obj_tag(v_snd_378_) == 6)
{
lean_object* v_ref_382_; lean_object* v_xs_383_; lean_object* v___x_385_; 
lean_dec(v_key_358_);
v_ref_382_ = lean_ctor_get(v_snd_378_, 0);
lean_inc(v_ref_382_);
v_xs_383_ = lean_ctor_get(v_snd_378_, 1);
lean_inc_ref(v_xs_383_);
lean_dec_ref_known(v_snd_378_, 2);
if (v_isShared_381_ == 0)
{
lean_ctor_set(v___x_380_, 1, v_xs_383_);
lean_ctor_set(v___x_380_, 0, v_ref_382_);
v___x_385_ = v___x_380_;
goto v_reusejp_384_;
}
else
{
lean_object* v_reuseFailAlloc_390_; 
v_reuseFailAlloc_390_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_390_, 0, v_ref_382_);
lean_ctor_set(v_reuseFailAlloc_390_, 1, v_xs_383_);
v___x_385_ = v_reuseFailAlloc_390_;
goto v_reusejp_384_;
}
v_reusejp_384_:
{
lean_object* v___x_387_; 
if (v_isShared_377_ == 0)
{
lean_ctor_set(v___x_376_, 0, v___x_385_);
v___x_387_ = v___x_376_;
goto v_reusejp_386_;
}
else
{
lean_object* v_reuseFailAlloc_389_; 
v_reuseFailAlloc_389_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_389_, 0, v___x_385_);
v___x_387_ = v_reuseFailAlloc_389_;
goto v_reusejp_386_;
}
v_reusejp_386_:
{
lean_object* v___x_388_; 
v___x_388_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_388_, 0, v___x_387_);
return v___x_388_;
}
}
}
else
{
lean_object* v_ref_391_; 
lean_del_object(v___x_380_);
lean_del_object(v___x_376_);
v_ref_391_ = lean_ctor_get(v_snd_378_, 0);
lean_inc(v_ref_391_);
lean_dec(v_snd_378_);
v___y_361_ = v_ref_391_;
goto v___jp_360_;
}
}
}
}
v___jp_360_:
{
lean_object* v___x_362_; lean_object* v___x_363_; lean_object* v___x_364_; lean_object* v___x_365_; lean_object* v___x_366_; lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; 
v___x_362_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_363_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_key_358_);
v___x_364_ = lean_string_append(v___x_362_, v___x_363_);
v___x_365_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__0));
v___x_366_ = lean_string_append(v___x_364_, v___x_365_);
v___x_367_ = lean_string_append(v___x_366_, v___x_363_);
lean_dec_ref(v___x_363_);
v___x_368_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__1));
v___x_369_ = lean_string_append(v___x_367_, v___x_368_);
v___x_370_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_361_, v___x_369_, v_a_359_);
lean_dec_ref(v___x_369_);
lean_dec(v___y_361_);
return v___x_370_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___boxed(lean_object* v_table_395_, lean_object* v_key_396_, lean_object* v_a_397_){
_start:
{
lean_object* v_res_398_; 
v_res_398_ = lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(v_table_395_, v_key_396_, v_a_397_);
lean_dec_ref(v_a_397_);
return v_res_398_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0(lean_object* v_x_399_){
_start:
{
lean_object* v___x_400_; 
v___x_400_ = lean_box(0);
return v___x_400_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0___boxed(lean_object* v_x_401_){
_start:
{
lean_object* v_res_402_; 
v_res_402_ = lp_leanfran_x2dcpp_Leanfran_Config_json___lam__0(v_x_401_);
lean_dec_ref(v_x_401_);
return v_res_402_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json___lam__1(lean_object* v_n_403_){
_start:
{
lean_object* v___x_404_; 
v___x_404_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_404_, 0, v_n_403_);
return v___x_404_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0(size_t v_sz_407_, size_t v_i_408_, lean_object* v_bs_409_){
_start:
{
uint8_t v___x_410_; 
v___x_410_ = lean_usize_dec_lt(v_i_408_, v_sz_407_);
if (v___x_410_ == 0)
{
return v_bs_409_;
}
else
{
lean_object* v_v_411_; lean_object* v___x_412_; lean_object* v_bs_x27_413_; lean_object* v___x_414_; size_t v___x_415_; size_t v___x_416_; lean_object* v___x_417_; 
v_v_411_ = lean_array_uget(v_bs_409_, v_i_408_);
v___x_412_ = lean_unsigned_to_nat(0u);
v_bs_x27_413_ = lean_array_uset(v_bs_409_, v_i_408_, v___x_412_);
v___x_414_ = lp_leanfran_x2dcpp_Leanfran_Config_json(v_v_411_);
v___x_415_ = ((size_t)1ULL);
v___x_416_ = lean_usize_add(v_i_408_, v___x_415_);
v___x_417_ = lean_array_uset(v_bs_x27_413_, v_i_408_, v___x_414_);
v_i_408_ = v___x_416_;
v_bs_409_ = v___x_417_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_json(lean_object* v_x_419_){
_start:
{
switch(lean_obj_tag(v_x_419_))
{
case 0:
{
lean_object* v_s_420_; lean_object* v___x_421_; 
v_s_420_ = lean_ctor_get(v_x_419_, 1);
lean_inc_ref(v_s_420_);
lean_dec_ref_known(v_x_419_, 2);
v___x_421_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_421_, 0, v_s_420_);
return v___x_421_;
}
case 1:
{
lean_object* v_n_422_; lean_object* v___x_423_; lean_object* v___x_424_; 
v_n_422_ = lean_ctor_get(v_x_419_, 1);
lean_inc(v_n_422_);
lean_dec_ref_known(v_x_419_, 2);
v___x_423_ = l_Lean_JsonNumber_fromInt(v_n_422_);
v___x_424_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_424_, 0, v___x_423_);
return v___x_424_;
}
case 2:
{
double v_n_425_; lean_object* v___f_426_; lean_object* v___f_427_; lean_object* v___x_428_; lean_object* v___x_429_; 
v_n_425_ = lean_ctor_get_float(v_x_419_, sizeof(void*)*1);
lean_dec_ref_known(v_x_419_, 1);
v___f_426_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_json___closed__0));
v___f_427_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_json___closed__1));
v___x_428_ = l_Lean_JsonNumber_fromFloat_x3f(v_n_425_);
v___x_429_ = l_Sum_elim___redArg(v___f_426_, v___f_427_, v___x_428_);
return v___x_429_;
}
case 3:
{
uint8_t v_b_430_; lean_object* v___x_431_; 
v_b_430_ = lean_ctor_get_uint8(v_x_419_, sizeof(void*)*1);
lean_dec_ref_known(v_x_419_, 1);
v___x_431_ = lean_alloc_ctor(1, 0, 1);
lean_ctor_set_uint8(v___x_431_, 0, v_b_430_);
return v___x_431_;
}
case 4:
{
lean_object* v_dt_432_; lean_object* v___x_433_; lean_object* v___x_434_; 
v_dt_432_ = lean_ctor_get(v_x_419_, 1);
lean_inc_ref(v_dt_432_);
lean_dec_ref_known(v_x_419_, 2);
v___x_433_ = l_Lake_Toml_DateTime_toString(v_dt_432_);
v___x_434_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_434_, 0, v___x_433_);
return v___x_434_;
}
case 5:
{
lean_object* v_xs_435_; size_t v_sz_436_; size_t v___x_437_; lean_object* v___x_438_; lean_object* v___x_439_; 
v_xs_435_ = lean_ctor_get(v_x_419_, 1);
lean_inc_ref(v_xs_435_);
lean_dec_ref_known(v_x_419_, 2);
v_sz_436_ = lean_array_size(v_xs_435_);
v___x_437_ = ((size_t)0ULL);
v___x_438_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0(v_sz_436_, v___x_437_, v_xs_435_);
v___x_439_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_439_, 0, v___x_438_);
return v___x_439_;
}
default: 
{
lean_object* v_xs_440_; lean_object* v_items_441_; lean_object* v___x_442_; lean_object* v___x_443_; lean_object* v___x_444_; lean_object* v___x_445_; 
v_xs_440_ = lean_ctor_get(v_x_419_, 1);
lean_inc_ref(v_xs_440_);
lean_dec_ref_known(v_x_419_, 2);
v_items_441_ = lean_ctor_get(v_xs_440_, 0);
lean_inc_ref(v_items_441_);
lean_dec_ref(v_xs_440_);
v___x_442_ = lean_array_to_list(v_items_441_);
v___x_443_ = lean_box(0);
v___x_444_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Config_json_spec__1(v___x_442_, v___x_443_);
v___x_445_ = l_Lean_Json_mkObj(v___x_444_);
lean_dec(v___x_444_);
return v___x_445_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Config_json_spec__1(lean_object* v_a_446_, lean_object* v_a_447_){
_start:
{
if (lean_obj_tag(v_a_446_) == 0)
{
lean_object* v___x_448_; 
v___x_448_ = l_List_reverse___redArg(v_a_447_);
return v___x_448_;
}
else
{
lean_object* v_head_449_; lean_object* v_tail_450_; lean_object* v___x_452_; uint8_t v_isShared_453_; uint8_t v_isSharedCheck_469_; 
v_head_449_ = lean_ctor_get(v_a_446_, 0);
v_tail_450_ = lean_ctor_get(v_a_446_, 1);
v_isSharedCheck_469_ = !lean_is_exclusive(v_a_446_);
if (v_isSharedCheck_469_ == 0)
{
v___x_452_ = v_a_446_;
v_isShared_453_ = v_isSharedCheck_469_;
goto v_resetjp_451_;
}
else
{
lean_inc(v_tail_450_);
lean_inc(v_head_449_);
lean_dec(v_a_446_);
v___x_452_ = lean_box(0);
v_isShared_453_ = v_isSharedCheck_469_;
goto v_resetjp_451_;
}
v_resetjp_451_:
{
lean_object* v_fst_454_; lean_object* v_snd_455_; lean_object* v___x_457_; uint8_t v_isShared_458_; uint8_t v_isSharedCheck_468_; 
v_fst_454_ = lean_ctor_get(v_head_449_, 0);
v_snd_455_ = lean_ctor_get(v_head_449_, 1);
v_isSharedCheck_468_ = !lean_is_exclusive(v_head_449_);
if (v_isSharedCheck_468_ == 0)
{
v___x_457_ = v_head_449_;
v_isShared_458_ = v_isSharedCheck_468_;
goto v_resetjp_456_;
}
else
{
lean_inc(v_snd_455_);
lean_inc(v_fst_454_);
lean_dec(v_head_449_);
v___x_457_ = lean_box(0);
v_isShared_458_ = v_isSharedCheck_468_;
goto v_resetjp_456_;
}
v_resetjp_456_:
{
lean_object* v___x_459_; lean_object* v___x_460_; lean_object* v___x_462_; 
v___x_459_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_fst_454_);
v___x_460_ = lp_leanfran_x2dcpp_Leanfran_Config_json(v_snd_455_);
if (v_isShared_458_ == 0)
{
lean_ctor_set(v___x_457_, 1, v___x_460_);
lean_ctor_set(v___x_457_, 0, v___x_459_);
v___x_462_ = v___x_457_;
goto v_reusejp_461_;
}
else
{
lean_object* v_reuseFailAlloc_467_; 
v_reuseFailAlloc_467_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_467_, 0, v___x_459_);
lean_ctor_set(v_reuseFailAlloc_467_, 1, v___x_460_);
v___x_462_ = v_reuseFailAlloc_467_;
goto v_reusejp_461_;
}
v_reusejp_461_:
{
lean_object* v___x_464_; 
if (v_isShared_453_ == 0)
{
lean_ctor_set(v___x_452_, 1, v_a_447_);
lean_ctor_set(v___x_452_, 0, v___x_462_);
v___x_464_ = v___x_452_;
goto v_reusejp_463_;
}
else
{
lean_object* v_reuseFailAlloc_466_; 
v_reuseFailAlloc_466_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_466_, 0, v___x_462_);
lean_ctor_set(v_reuseFailAlloc_466_, 1, v_a_447_);
v___x_464_ = v_reuseFailAlloc_466_;
goto v_reusejp_463_;
}
v_reusejp_463_:
{
v_a_446_ = v_tail_450_;
v_a_447_ = v___x_464_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0___boxed(lean_object* v_sz_470_, lean_object* v_i_471_, lean_object* v_bs_472_){
_start:
{
size_t v_sz_boxed_473_; size_t v_i_boxed_474_; lean_object* v_res_475_; 
v_sz_boxed_473_ = lean_unbox_usize(v_sz_470_);
lean_dec(v_sz_470_);
v_i_boxed_474_ = lean_unbox_usize(v_i_471_);
lean_dec(v_i_471_);
v_res_475_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_json_spec__0(v_sz_boxed_473_, v_i_boxed_474_, v_bs_472_);
return v_res_475_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorIdx(lean_object* v_x_476_){
_start:
{
switch(lean_obj_tag(v_x_476_))
{
case 0:
{
lean_object* v___x_477_; 
v___x_477_ = lean_unsigned_to_nat(0u);
return v___x_477_;
}
case 1:
{
lean_object* v___x_478_; 
v___x_478_ = lean_unsigned_to_nat(1u);
return v___x_478_;
}
case 2:
{
lean_object* v___x_479_; 
v___x_479_ = lean_unsigned_to_nat(2u);
return v___x_479_;
}
case 3:
{
lean_object* v___x_480_; 
v___x_480_ = lean_unsigned_to_nat(3u);
return v___x_480_;
}
case 4:
{
lean_object* v___x_481_; 
v___x_481_ = lean_unsigned_to_nat(4u);
return v___x_481_;
}
default: 
{
lean_object* v___x_482_; 
v___x_482_ = lean_unsigned_to_nat(5u);
return v___x_482_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorIdx___boxed(lean_object* v_x_483_){
_start:
{
lean_object* v_res_484_; 
v_res_484_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorIdx(v_x_483_);
lean_dec(v_x_483_);
return v_res_484_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(lean_object* v_t_485_, lean_object* v_k_486_){
_start:
{
if (lean_obj_tag(v_t_485_) == 5)
{
lean_object* v_values_487_; lean_object* v___x_488_; 
v_values_487_ = lean_ctor_get(v_t_485_, 0);
lean_inc_ref(v_values_487_);
lean_dec_ref_known(v_t_485_, 1);
v___x_488_ = lean_apply_1(v_k_486_, v_values_487_);
return v___x_488_;
}
else
{
lean_dec(v_t_485_);
return v_k_486_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim(lean_object* v_motive_489_, lean_object* v_ctorIdx_490_, lean_object* v_t_491_, lean_object* v_h_492_, lean_object* v_k_493_){
_start:
{
lean_object* v___x_494_; 
v___x_494_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_491_, v_k_493_);
return v___x_494_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___boxed(lean_object* v_motive_495_, lean_object* v_ctorIdx_496_, lean_object* v_t_497_, lean_object* v_h_498_, lean_object* v_k_499_){
_start:
{
lean_object* v_res_500_; 
v_res_500_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim(v_motive_495_, v_ctorIdx_496_, v_t_497_, v_h_498_, v_k_499_);
lean_dec(v_ctorIdx_496_);
return v_res_500_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_string_elim___redArg(lean_object* v_t_501_, lean_object* v_string_502_){
_start:
{
lean_object* v___x_503_; 
v___x_503_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_501_, v_string_502_);
return v___x_503_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_string_elim(lean_object* v_motive_504_, lean_object* v_t_505_, lean_object* v_h_506_, lean_object* v_string_507_){
_start:
{
lean_object* v___x_508_; 
v___x_508_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_505_, v_string_507_);
return v___x_508_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_strings_elim___redArg(lean_object* v_t_509_, lean_object* v_strings_510_){
_start:
{
lean_object* v___x_511_; 
v___x_511_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_509_, v_strings_510_);
return v___x_511_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_strings_elim(lean_object* v_motive_512_, lean_object* v_t_513_, lean_object* v_h_514_, lean_object* v_strings_515_){
_start:
{
lean_object* v___x_516_; 
v___x_516_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_513_, v_strings_515_);
return v___x_516_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_paths_elim___redArg(lean_object* v_t_517_, lean_object* v_paths_518_){
_start:
{
lean_object* v___x_519_; 
v___x_519_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_517_, v_paths_518_);
return v___x_519_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_paths_elim(lean_object* v_motive_520_, lean_object* v_t_521_, lean_object* v_h_522_, lean_object* v_paths_523_){
_start:
{
lean_object* v___x_524_; 
v___x_524_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_521_, v_paths_523_);
return v___x_524_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_patterns_elim___redArg(lean_object* v_t_525_, lean_object* v_patterns_526_){
_start:
{
lean_object* v___x_527_; 
v___x_527_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_525_, v_patterns_526_);
return v___x_527_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_patterns_elim(lean_object* v_motive_528_, lean_object* v_t_529_, lean_object* v_h_530_, lean_object* v_patterns_531_){
_start:
{
lean_object* v___x_532_; 
v___x_532_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_529_, v_patterns_531_);
return v___x_532_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_outputDir_elim___redArg(lean_object* v_t_533_, lean_object* v_outputDir_534_){
_start:
{
lean_object* v___x_535_; 
v___x_535_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_533_, v_outputDir_534_);
return v___x_535_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_outputDir_elim(lean_object* v_motive_536_, lean_object* v_t_537_, lean_object* v_h_538_, lean_object* v_outputDir_539_){
_start:
{
lean_object* v___x_540_; 
v___x_540_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_537_, v_outputDir_539_);
return v___x_540_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_choices_elim___redArg(lean_object* v_t_541_, lean_object* v_choices_542_){
_start:
{
lean_object* v___x_543_; 
v___x_543_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_541_, v_choices_542_);
return v___x_543_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Kind_choices_elim(lean_object* v_motive_544_, lean_object* v_t_545_, lean_object* v_h_546_, lean_object* v_choices_547_){
_start:
{
lean_object* v___x_548_; 
v___x_548_ = lp_leanfran_x2dcpp_Leanfran_Config_Kind_ctorElim___redArg(v_t_545_, v_choices_547_);
return v___x_548_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq(lean_object* v_x_549_, lean_object* v_x_550_){
_start:
{
switch(lean_obj_tag(v_x_549_))
{
case 0:
{
if (lean_obj_tag(v_x_550_) == 0)
{
uint8_t v___x_551_; 
v___x_551_ = 1;
return v___x_551_;
}
else
{
uint8_t v___x_552_; 
v___x_552_ = 0;
return v___x_552_;
}
}
case 1:
{
if (lean_obj_tag(v_x_550_) == 1)
{
uint8_t v___x_553_; 
v___x_553_ = 1;
return v___x_553_;
}
else
{
uint8_t v___x_554_; 
v___x_554_ = 0;
return v___x_554_;
}
}
case 2:
{
if (lean_obj_tag(v_x_550_) == 2)
{
uint8_t v___x_555_; 
v___x_555_ = 1;
return v___x_555_;
}
else
{
uint8_t v___x_556_; 
v___x_556_ = 0;
return v___x_556_;
}
}
case 3:
{
if (lean_obj_tag(v_x_550_) == 3)
{
uint8_t v___x_557_; 
v___x_557_ = 1;
return v___x_557_;
}
else
{
uint8_t v___x_558_; 
v___x_558_ = 0;
return v___x_558_;
}
}
case 4:
{
if (lean_obj_tag(v_x_550_) == 4)
{
uint8_t v___x_559_; 
v___x_559_ = 1;
return v___x_559_;
}
else
{
uint8_t v___x_560_; 
v___x_560_ = 0;
return v___x_560_;
}
}
default: 
{
if (lean_obj_tag(v_x_550_) == 5)
{
lean_object* v_values_561_; lean_object* v_values_562_; lean_object* v___x_563_; lean_object* v___x_564_; uint8_t v___x_565_; 
v_values_561_ = lean_ctor_get(v_x_549_, 0);
v_values_562_ = lean_ctor_get(v_x_550_, 0);
v___x_563_ = lean_array_get_size(v_values_561_);
v___x_564_ = lean_array_get_size(v_values_562_);
v___x_565_ = lean_nat_dec_eq(v___x_563_, v___x_564_);
if (v___x_565_ == 0)
{
return v___x_565_;
}
else
{
uint8_t v___x_566_; 
v___x_566_ = lp_leanfran_x2dcpp_Array_isEqvAux___at___00Leanfran_Embed_instBEqLockObligation_beq_spec__0___redArg(v_values_561_, v_values_562_, v___x_563_);
return v___x_566_;
}
}
else
{
uint8_t v___x_567_; 
v___x_567_ = 0;
return v___x_567_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq___boxed(lean_object* v_x_568_, lean_object* v_x_569_){
_start:
{
uint8_t v_res_570_; lean_object* v_r_571_; 
v_res_570_ = lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq(v_x_568_, v_x_569_);
lean_dec(v_x_569_);
lean_dec(v_x_568_);
v_r_571_ = lean_box(v_res_570_);
return v_r_571_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind_default(void){
_start:
{
lean_object* v___x_574_; 
v___x_574_ = lean_box(0);
return v___x_574_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind(void){
_start:
{
lean_object* v___x_575_; 
v___x_575_ = lean_box(0);
return v___x_575_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0(lean_object* v_language_577_, size_t v_sz_578_, size_t v_i_579_, lean_object* v_bs_580_){
_start:
{
uint8_t v___x_581_; 
v___x_581_ = lean_usize_dec_lt(v_i_579_, v_sz_578_);
if (v___x_581_ == 0)
{
return v_bs_580_;
}
else
{
lean_object* v_v_582_; lean_object* v___x_583_; lean_object* v_bs_x27_584_; lean_object* v___x_585_; lean_object* v___x_586_; lean_object* v___x_587_; size_t v___x_588_; size_t v___x_589_; lean_object* v___x_590_; 
v_v_582_ = lean_array_uget(v_bs_580_, v_i_579_);
v___x_583_ = lean_unsigned_to_nat(0u);
v_bs_x27_584_ = lean_array_uset(v_bs_580_, v_i_579_, v___x_583_);
v___x_585_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___closed__0));
v___x_586_ = lean_string_append(v___x_585_, v_language_577_);
v___x_587_ = lean_string_append(v___x_586_, v_v_582_);
lean_dec(v_v_582_);
v___x_588_ = ((size_t)1ULL);
v___x_589_ = lean_usize_add(v_i_579_, v___x_588_);
v___x_590_ = lean_array_uset(v_bs_x27_584_, v_i_579_, v___x_587_);
v_i_579_ = v___x_589_;
v_bs_580_ = v___x_590_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0___boxed(lean_object* v_language_592_, lean_object* v_sz_593_, lean_object* v_i_594_, lean_object* v_bs_595_){
_start:
{
size_t v_sz_boxed_596_; size_t v_i_boxed_597_; lean_object* v_res_598_; 
v_sz_boxed_596_ = lean_unbox_usize(v_sz_593_);
lean_dec(v_sz_593_);
v_i_boxed_597_ = lean_unbox_usize(v_i_594_);
lean_dec(v_i_594_);
v_res_598_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0(v_language_592_, v_sz_boxed_596_, v_i_boxed_597_, v_bs_595_);
lean_dec_ref(v_language_592_);
return v_res_598_;
}
}
static size_t _init_lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6(void){
_start:
{
lean_object* v___x_616_; size_t v_sz_617_; 
v___x_616_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__5));
v_sz_617_ = lean_array_size(v___x_616_);
return v_sz_617_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(lean_object* v_language_618_){
_start:
{
lean_object* v___x_619_; size_t v_sz_620_; size_t v___x_621_; lean_object* v___x_622_; 
v___x_619_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__5));
v_sz_620_ = lean_usize_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6, &lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___closed__6);
v___x_621_ = ((size_t)0ULL);
v___x_622_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Config_languages_hosted_spec__0(v_language_618_, v_sz_620_, v___x_621_, v___x_619_);
return v___x_622_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted___boxed(lean_object* v_language_623_){
_start:
{
lean_object* v_res_624_; 
v_res_624_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v_language_623_);
lean_dec_ref(v_language_623_);
return v_res_624_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10(void){
_start:
{
lean_object* v___x_648_; lean_object* v___x_649_; 
v___x_648_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__9));
v___x_649_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_648_);
return v___x_649_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11(void){
_start:
{
lean_object* v___x_650_; lean_object* v___x_651_; lean_object* v___x_652_; lean_object* v___x_653_; 
v___x_650_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__10);
v___x_651_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3));
v___x_652_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__8));
v___x_653_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_653_, 0, v___x_652_);
lean_ctor_set(v___x_653_, 1, v___x_651_);
lean_ctor_set(v___x_653_, 2, v___x_650_);
return v___x_653_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23(void){
_start:
{
lean_object* v___x_682_; lean_object* v___x_683_; 
v___x_682_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__22));
v___x_683_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_682_);
return v___x_683_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24(void){
_start:
{
lean_object* v___x_684_; lean_object* v___x_685_; lean_object* v___x_686_; lean_object* v___x_687_; 
v___x_684_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__23);
v___x_685_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__21));
v___x_686_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__12));
v___x_687_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_687_, 0, v___x_686_);
lean_ctor_set(v___x_687_, 1, v___x_685_);
lean_ctor_set(v___x_687_, 2, v___x_684_);
return v___x_687_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26(void){
_start:
{
lean_object* v___x_689_; lean_object* v___x_690_; lean_object* v___x_691_; lean_object* v___x_692_; 
v___x_689_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__2));
v___x_690_ = lean_unsigned_to_nat(2u);
v___x_691_ = lean_mk_empty_array_with_capacity(v___x_690_);
v___x_692_ = lean_array_push(v___x_691_, v___x_689_);
return v___x_692_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27(void){
_start:
{
lean_object* v___x_693_; lean_object* v___x_694_; lean_object* v___x_695_; 
v___x_693_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__14));
v___x_694_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26);
v___x_695_ = lean_array_push(v___x_694_, v___x_693_);
return v___x_695_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33(void){
_start:
{
lean_object* v___x_710_; lean_object* v___x_711_; lean_object* v___x_712_; lean_object* v___x_713_; 
v___x_710_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__32));
v___x_711_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__27);
v___x_712_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__25));
v___x_713_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_713_, 0, v___x_712_);
lean_ctor_set(v___x_713_, 1, v___x_711_);
lean_ctor_set(v___x_713_, 2, v___x_710_);
return v___x_713_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36(void){
_start:
{
lean_object* v___x_716_; lean_object* v___x_717_; 
v___x_716_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__35));
v___x_717_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_716_);
return v___x_717_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37(void){
_start:
{
lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v___x_721_; 
v___x_718_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__36);
v___x_719_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3));
v___x_720_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__34));
v___x_721_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_721_, 0, v___x_720_);
lean_ctor_set(v___x_721_, 1, v___x_719_);
lean_ctor_set(v___x_721_, 2, v___x_718_);
return v___x_721_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40(void){
_start:
{
lean_object* v___x_724_; lean_object* v___x_725_; 
v___x_724_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__39));
v___x_725_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_724_);
return v___x_725_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41(void){
_start:
{
lean_object* v___x_726_; lean_object* v___x_727_; lean_object* v___x_728_; lean_object* v___x_729_; 
v___x_726_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__40);
v___x_727_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3));
v___x_728_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__38));
v___x_729_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_729_, 0, v___x_728_);
lean_ctor_set(v___x_729_, 1, v___x_727_);
lean_ctor_set(v___x_729_, 2, v___x_726_);
return v___x_729_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65(void){
_start:
{
lean_object* v___x_792_; lean_object* v___x_793_; lean_object* v___x_794_; 
v___x_792_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__64));
v___x_793_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26);
v___x_794_ = lean_array_push(v___x_793_, v___x_792_);
return v___x_794_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67(void){
_start:
{
lean_object* v___x_796_; lean_object* v___x_797_; 
v___x_796_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__66));
v___x_797_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_796_);
return v___x_797_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68(void){
_start:
{
lean_object* v___x_798_; lean_object* v___x_799_; lean_object* v___x_800_; lean_object* v___x_801_; 
v___x_798_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__67);
v___x_799_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__65);
v___x_800_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__62));
v___x_801_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_801_, 0, v___x_800_);
lean_ctor_set(v___x_801_, 1, v___x_799_);
lean_ctor_set(v___x_801_, 2, v___x_798_);
return v___x_801_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71(void){
_start:
{
lean_object* v___x_804_; lean_object* v___x_805_; 
v___x_804_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__70));
v___x_805_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_804_);
return v___x_805_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72(void){
_start:
{
lean_object* v___x_806_; lean_object* v___x_807_; lean_object* v___x_808_; lean_object* v___x_809_; 
v___x_806_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__71);
v___x_807_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3));
v___x_808_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__69));
v___x_809_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_809_, 0, v___x_808_);
lean_ctor_set(v___x_809_, 1, v___x_807_);
lean_ctor_set(v___x_809_, 2, v___x_806_);
return v___x_809_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75(void){
_start:
{
lean_object* v___x_812_; lean_object* v___x_813_; 
v___x_812_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__74));
v___x_813_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_812_);
return v___x_813_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76(void){
_start:
{
lean_object* v___x_814_; lean_object* v___x_815_; lean_object* v___x_816_; lean_object* v___x_817_; 
v___x_814_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__75);
v___x_815_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__3));
v___x_816_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__73));
v___x_817_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_817_, 0, v___x_816_);
lean_ctor_set(v___x_817_, 1, v___x_815_);
lean_ctor_set(v___x_817_, 2, v___x_814_);
return v___x_817_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80(void){
_start:
{
lean_object* v___x_823_; lean_object* v___x_824_; lean_object* v___x_825_; 
v___x_823_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__79));
v___x_824_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26);
v___x_825_ = lean_array_push(v___x_824_, v___x_823_);
return v___x_825_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82(void){
_start:
{
lean_object* v___x_827_; lean_object* v___x_828_; 
v___x_827_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__81));
v___x_828_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_827_);
return v___x_828_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83(void){
_start:
{
lean_object* v___x_829_; lean_object* v___x_830_; lean_object* v___x_831_; lean_object* v___x_832_; 
v___x_829_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__82);
v___x_830_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__80);
v___x_831_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__77));
v___x_832_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_832_, 0, v___x_831_);
lean_ctor_set(v___x_832_, 1, v___x_830_);
lean_ctor_set(v___x_832_, 2, v___x_829_);
return v___x_832_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87(void){
_start:
{
lean_object* v___x_838_; lean_object* v___x_839_; lean_object* v___x_840_; 
v___x_838_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__86));
v___x_839_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__26);
v___x_840_ = lean_array_push(v___x_839_, v___x_838_);
return v___x_840_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89(void){
_start:
{
lean_object* v___x_842_; lean_object* v___x_843_; 
v___x_842_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__88));
v___x_843_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_842_);
return v___x_843_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90(void){
_start:
{
lean_object* v___x_844_; lean_object* v___x_845_; lean_object* v___x_846_; lean_object* v___x_847_; 
v___x_844_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__89);
v___x_845_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__87);
v___x_846_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__84));
v___x_847_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_847_, 0, v___x_846_);
lean_ctor_set(v___x_847_, 1, v___x_845_);
lean_ctor_set(v___x_847_, 2, v___x_844_);
return v___x_847_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100(void){
_start:
{
lean_object* v___x_874_; lean_object* v___x_875_; 
v___x_874_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__99));
v___x_875_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_874_);
return v___x_875_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101(void){
_start:
{
lean_object* v___x_876_; lean_object* v___x_877_; lean_object* v___x_878_; lean_object* v___x_879_; 
v___x_876_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__100);
v___x_877_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__98));
v___x_878_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__91));
v___x_879_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_879_, 0, v___x_878_);
lean_ctor_set(v___x_879_, 1, v___x_877_);
lean_ctor_set(v___x_879_, 2, v___x_876_);
return v___x_879_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113(void){
_start:
{
lean_object* v___x_912_; lean_object* v___x_913_; 
v___x_912_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__112));
v___x_913_ = lp_leanfran_x2dcpp_Leanfran_Config_languages_hosted(v___x_912_);
return v___x_913_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114(void){
_start:
{
lean_object* v___x_914_; lean_object* v___x_915_; lean_object* v___x_916_; lean_object* v___x_917_; 
v___x_914_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__113);
v___x_915_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__111));
v___x_916_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__102));
v___x_917_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_917_, 0, v___x_916_);
lean_ctor_set(v___x_917_, 1, v___x_915_);
lean_ctor_set(v___x_917_, 2, v___x_914_);
return v___x_917_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115(void){
_start:
{
lean_object* v___x_918_; lean_object* v___x_919_; lean_object* v___x_920_; lean_object* v___x_921_; lean_object* v___x_922_; lean_object* v___x_923_; lean_object* v___x_924_; lean_object* v___x_925_; lean_object* v___x_926_; lean_object* v___x_927_; lean_object* v___x_928_; lean_object* v___x_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_933_; lean_object* v___x_934_; lean_object* v___x_935_; lean_object* v___x_936_; lean_object* v___x_937_; lean_object* v___x_938_; lean_object* v___x_939_; lean_object* v___x_940_; lean_object* v___x_941_; lean_object* v___x_942_; lean_object* v___x_943_; lean_object* v___x_944_; lean_object* v___x_945_; lean_object* v___x_946_; lean_object* v___x_947_; 
v___x_918_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__114);
v___x_919_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__101);
v___x_920_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__90);
v___x_921_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__83);
v___x_922_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__76);
v___x_923_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__72);
v___x_924_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__68);
v___x_925_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__61));
v___x_926_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__41);
v___x_927_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__37);
v___x_928_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__33);
v___x_929_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__24);
v___x_930_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__11);
v___x_931_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__7));
v___x_932_ = lean_unsigned_to_nat(14u);
v___x_933_ = lean_mk_empty_array_with_capacity(v___x_932_);
v___x_934_ = lean_array_push(v___x_933_, v___x_931_);
v___x_935_ = lean_array_push(v___x_934_, v___x_930_);
v___x_936_ = lean_array_push(v___x_935_, v___x_929_);
v___x_937_ = lean_array_push(v___x_936_, v___x_928_);
v___x_938_ = lean_array_push(v___x_937_, v___x_927_);
v___x_939_ = lean_array_push(v___x_938_, v___x_926_);
v___x_940_ = lean_array_push(v___x_939_, v___x_925_);
v___x_941_ = lean_array_push(v___x_940_, v___x_924_);
v___x_942_ = lean_array_push(v___x_941_, v___x_923_);
v___x_943_ = lean_array_push(v___x_942_, v___x_922_);
v___x_944_ = lean_array_push(v___x_943_, v___x_921_);
v___x_945_ = lean_array_push(v___x_944_, v___x_920_);
v___x_946_ = lean_array_push(v___x_945_, v___x_919_);
v___x_947_ = lean_array_push(v___x_946_, v___x_918_);
return v___x_947_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Config_languages(void){
_start:
{
lean_object* v___x_948_; 
v___x_948_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115, &lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115_once, _init_lp_leanfran_x2dcpp_Leanfran_Config_languages___closed__115);
return v___x_948_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0(lean_object* v_lang_966_, lean_object* v_as_967_, size_t v_sz_968_, size_t v_i_969_, lean_object* v_b_970_){
_start:
{
uint8_t v___x_971_; 
v___x_971_ = lean_usize_dec_lt(v_i_969_, v_sz_968_);
if (v___x_971_ == 0)
{
lean_inc_ref(v_b_970_);
return v_b_970_;
}
else
{
lean_object* v_a_972_; lean_object* v_lang_973_; lean_object* v___x_974_; uint8_t v___x_975_; 
v_a_972_ = lean_array_uget_borrowed(v_as_967_, v_i_969_);
v_lang_973_ = lean_ctor_get(v_a_972_, 0);
v___x_974_ = lean_box(0);
v___x_975_ = lean_string_dec_eq(v_lang_973_, v_lang_966_);
if (v___x_975_ == 0)
{
lean_object* v___x_976_; size_t v___x_977_; size_t v___x_978_; 
v___x_976_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___closed__0));
v___x_977_ = ((size_t)1ULL);
v___x_978_ = lean_usize_add(v_i_969_, v___x_977_);
v_i_969_ = v___x_978_;
v_b_970_ = v___x_976_;
goto _start;
}
else
{
lean_object* v___x_980_; lean_object* v___x_981_; lean_object* v___x_982_; 
lean_inc(v_a_972_);
v___x_980_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_980_, 0, v_a_972_);
v___x_981_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_981_, 0, v___x_980_);
v___x_982_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_982_, 0, v___x_981_);
lean_ctor_set(v___x_982_, 1, v___x_974_);
return v___x_982_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___boxed(lean_object* v_lang_983_, lean_object* v_as_984_, lean_object* v_sz_985_, lean_object* v_i_986_, lean_object* v_b_987_){
_start:
{
size_t v_sz_boxed_988_; size_t v_i_boxed_989_; lean_object* v_res_990_; 
v_sz_boxed_988_ = lean_unbox_usize(v_sz_985_);
lean_dec(v_sz_985_);
v_i_boxed_989_ = lean_unbox_usize(v_i_986_);
lean_dec(v_i_986_);
v_res_990_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0(v_lang_983_, v_as_984_, v_sz_boxed_988_, v_i_boxed_989_, v_b_987_);
lean_dec_ref(v_b_987_);
lean_dec_ref(v_as_984_);
lean_dec_ref(v_lang_983_);
return v_res_990_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f(lean_object* v_config_991_, lean_object* v_lang_992_){
_start:
{
lean_object* v_embed_993_; lean_object* v___x_994_; lean_object* v___x_995_; size_t v_sz_996_; size_t v___x_997_; lean_object* v___x_998_; lean_object* v_fst_999_; 
v_embed_993_ = lean_ctor_get(v_config_991_, 3);
v___x_994_ = lean_box(0);
v___x_995_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0___closed__0));
v_sz_996_ = lean_array_size(v_embed_993_);
v___x_997_ = ((size_t)0ULL);
v___x_998_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_Config_embed_x3f_spec__0(v_lang_992_, v_embed_993_, v_sz_996_, v___x_997_, v___x_995_);
v_fst_999_ = lean_ctor_get(v___x_998_, 0);
lean_inc(v_fst_999_);
lean_dec_ref(v___x_998_);
if (lean_obj_tag(v_fst_999_) == 0)
{
return v___x_994_;
}
else
{
lean_object* v_val_1000_; 
v_val_1000_ = lean_ctor_get(v_fst_999_, 0);
lean_inc(v_val_1000_);
lean_dec_ref_known(v_fst_999_, 1);
if (lean_obj_tag(v_val_1000_) == 0)
{
return v___x_994_;
}
else
{
lean_object* v_val_1001_; lean_object* v___x_1003_; uint8_t v_isShared_1004_; uint8_t v_isSharedCheck_1009_; 
v_val_1001_ = lean_ctor_get(v_val_1000_, 0);
v_isSharedCheck_1009_ = !lean_is_exclusive(v_val_1000_);
if (v_isSharedCheck_1009_ == 0)
{
v___x_1003_ = v_val_1000_;
v_isShared_1004_ = v_isSharedCheck_1009_;
goto v_resetjp_1002_;
}
else
{
lean_inc(v_val_1001_);
lean_dec(v_val_1000_);
v___x_1003_ = lean_box(0);
v_isShared_1004_ = v_isSharedCheck_1009_;
goto v_resetjp_1002_;
}
v_resetjp_1002_:
{
lean_object* v_config_1005_; lean_object* v___x_1007_; 
v_config_1005_ = lean_ctor_get(v_val_1001_, 1);
lean_inc(v_config_1005_);
lean_dec(v_val_1001_);
if (v_isShared_1004_ == 0)
{
lean_ctor_set(v___x_1003_, 0, v_config_1005_);
v___x_1007_ = v___x_1003_;
goto v_reusejp_1006_;
}
else
{
lean_object* v_reuseFailAlloc_1008_; 
v_reuseFailAlloc_1008_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1008_, 0, v_config_1005_);
v___x_1007_ = v_reuseFailAlloc_1008_;
goto v_reusejp_1006_;
}
v_reusejp_1006_:
{
return v___x_1007_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f___boxed(lean_object* v_config_1010_, lean_object* v_lang_1011_){
_start:
{
lean_object* v_res_1012_; 
v_res_1012_ = lp_leanfran_x2dcpp_Leanfran_Config_Config_embed_x3f(v_config_1010_, v_lang_1011_);
lean_dec_ref(v_lang_1011_);
lean_dec_ref(v_config_1010_);
return v_res_1012_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1(lean_object* v_a_1014_, lean_object* v_a_1015_){
_start:
{
if (lean_obj_tag(v_a_1014_) == 0)
{
lean_object* v___x_1016_; 
v___x_1016_ = l_List_reverse___redArg(v_a_1015_);
return v___x_1016_;
}
else
{
lean_object* v_head_1017_; lean_object* v_tail_1018_; lean_object* v___x_1020_; uint8_t v_isShared_1021_; uint8_t v_isSharedCheck_1029_; 
v_head_1017_ = lean_ctor_get(v_a_1014_, 0);
v_tail_1018_ = lean_ctor_get(v_a_1014_, 1);
v_isSharedCheck_1029_ = !lean_is_exclusive(v_a_1014_);
if (v_isSharedCheck_1029_ == 0)
{
v___x_1020_ = v_a_1014_;
v_isShared_1021_ = v_isSharedCheck_1029_;
goto v_resetjp_1019_;
}
else
{
lean_inc(v_tail_1018_);
lean_inc(v_head_1017_);
lean_dec(v_a_1014_);
v___x_1020_ = lean_box(0);
v_isShared_1021_ = v_isSharedCheck_1029_;
goto v_resetjp_1019_;
}
v_resetjp_1019_:
{
lean_object* v___x_1022_; uint8_t v___x_1023_; 
v___x_1022_ = ((lean_object*)(lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1___closed__0));
v___x_1023_ = lean_string_dec_eq(v_head_1017_, v___x_1022_);
if (v___x_1023_ == 0)
{
lean_object* v___x_1025_; 
if (v_isShared_1021_ == 0)
{
lean_ctor_set(v___x_1020_, 1, v_a_1015_);
v___x_1025_ = v___x_1020_;
goto v_reusejp_1024_;
}
else
{
lean_object* v_reuseFailAlloc_1027_; 
v_reuseFailAlloc_1027_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1027_, 0, v_head_1017_);
lean_ctor_set(v_reuseFailAlloc_1027_, 1, v_a_1015_);
v___x_1025_ = v_reuseFailAlloc_1027_;
goto v_reusejp_1024_;
}
v_reusejp_1024_:
{
v_a_1014_ = v_tail_1018_;
v_a_1015_ = v___x_1025_;
goto _start;
}
}
else
{
lean_del_object(v___x_1020_);
lean_dec(v_head_1017_);
v_a_1014_ = v_tail_1018_;
goto _start;
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg(lean_object* v_s_1030_, lean_object* v_a_1031_, uint8_t v_b_1032_){
_start:
{
lean_object* v_str_1033_; lean_object* v_startInclusive_1034_; lean_object* v_endExclusive_1035_; lean_object* v___x_1036_; uint8_t v_decide_1037_; 
v_str_1033_ = lean_ctor_get(v_s_1030_, 0);
v_startInclusive_1034_ = lean_ctor_get(v_s_1030_, 1);
v_endExclusive_1035_ = lean_ctor_get(v_s_1030_, 2);
v___x_1036_ = lean_nat_sub(v_endExclusive_1035_, v_startInclusive_1034_);
v_decide_1037_ = lean_nat_dec_eq(v_a_1031_, v___x_1036_);
lean_dec(v___x_1036_);
if (v_decide_1037_ == 0)
{
lean_object* v___x_1038_; uint32_t v___x_1039_; uint32_t v___x_1040_; uint8_t v___x_1041_; 
v___x_1038_ = lean_nat_add(v_startInclusive_1034_, v_a_1031_);
lean_dec(v_a_1031_);
v___x_1039_ = lean_string_utf8_get_fast(v_str_1033_, v___x_1038_);
v___x_1040_ = 0;
v___x_1041_ = lean_uint32_dec_eq(v___x_1039_, v___x_1040_);
if (v___x_1041_ == 0)
{
lean_object* v___x_1042_; lean_object* v___x_1043_; 
v___x_1042_ = lean_string_utf8_next_fast(v_str_1033_, v___x_1038_);
lean_dec(v___x_1038_);
v___x_1043_ = lean_nat_sub(v___x_1042_, v_startInclusive_1034_);
v_a_1031_ = v___x_1043_;
v_b_1032_ = v___x_1041_;
goto _start;
}
else
{
lean_dec(v___x_1038_);
return v___x_1041_;
}
}
else
{
lean_dec(v_a_1031_);
return v_b_1032_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg___boxed(lean_object* v_s_1045_, lean_object* v_a_1046_, lean_object* v_b_1047_){
_start:
{
uint8_t v_b_boxed_1048_; uint8_t v_res_1049_; lean_object* v_r_1050_; 
v_b_boxed_1048_ = lean_unbox(v_b_1047_);
v_res_1049_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg(v_s_1045_, v_a_1046_, v_b_boxed_1048_);
lean_dec_ref(v_s_1045_);
v_r_1050_ = lean_box(v_res_1049_);
return v_r_1050_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(lean_object* v_s_1051_){
_start:
{
lean_object* v_searcher_1052_; uint8_t v___x_1053_; uint8_t v___x_1054_; 
v_searcher_1052_ = lean_unsigned_to_nat(0u);
v___x_1053_ = 0;
v___x_1054_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg(v_s_1051_, v_searcher_1052_, v___x_1053_);
return v___x_1054_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0___boxed(lean_object* v_s_1055_){
_start:
{
uint8_t v_res_1056_; lean_object* v_r_1057_; 
v_res_1056_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(v_s_1055_);
lean_dec_ref(v_s_1055_);
v_r_1057_ = lean_box(v_res_1056_);
return v_r_1057_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2(lean_object* v_x_1059_){
_start:
{
if (lean_obj_tag(v_x_1059_) == 0)
{
uint8_t v___x_1060_; 
v___x_1060_ = 0;
return v___x_1060_;
}
else
{
lean_object* v_head_1061_; lean_object* v_tail_1062_; lean_object* v___x_1063_; lean_object* v___x_1064_; uint8_t v___x_1065_; 
v_head_1061_ = lean_ctor_get(v_x_1059_, 0);
v_tail_1062_ = lean_ctor_get(v_x_1059_, 1);
v___x_1063_ = lean_string_utf8_byte_size(v_head_1061_);
v___x_1064_ = lean_unsigned_to_nat(0u);
v___x_1065_ = lean_nat_dec_eq(v___x_1063_, v___x_1064_);
if (v___x_1065_ == 0)
{
lean_object* v___x_1066_; uint8_t v___x_1067_; 
v___x_1066_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___closed__0));
v___x_1067_ = lean_string_dec_eq(v_head_1061_, v___x_1066_);
if (v___x_1067_ == 0)
{
lean_object* v___x_1068_; uint8_t v___x_1069_; 
lean_inc(v_head_1061_);
v___x_1068_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_1068_, 0, v_head_1061_);
lean_ctor_set(v___x_1068_, 1, v___x_1064_);
lean_ctor_set(v___x_1068_, 2, v___x_1063_);
v___x_1069_ = lp_leanfran_x2dcpp_String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0(v___x_1068_);
lean_dec_ref_known(v___x_1068_, 3);
if (v___x_1069_ == 0)
{
v_x_1059_ = v_tail_1062_;
goto _start;
}
else
{
return v___x_1069_;
}
}
else
{
return v___x_1067_;
}
}
else
{
return v___x_1065_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2___boxed(lean_object* v_x_1071_){
_start:
{
uint8_t v_res_1072_; lean_object* v_r_1073_; 
v_res_1072_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2(v_x_1071_);
lean_dec(v_x_1071_);
v_r_1073_ = lean_box(v_res_1072_);
return v_r_1073_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(lean_object* v_ref_1076_, lean_object* v_path_1077_, uint8_t v_root_1078_, lean_object* v_a_1079_){
_start:
{
lean_object* v___x_1086_; lean_object* v___x_1087_; lean_object* v___x_1088_; lean_object* v___x_1089_; lean_object* v_parts_1090_; uint8_t v___y_1095_; uint8_t v___y_1097_; uint8_t v___x_1099_; 
v___x_1086_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__1));
v___x_1087_ = lean_unsigned_to_nat(0u);
v___x_1088_ = lean_box(0);
v___x_1089_ = l_String_splitOnAux(v_path_1077_, v___x_1086_, v___x_1087_, v___x_1087_, v___x_1087_, v___x_1088_);
v_parts_1090_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1(v___x_1089_, v___x_1088_);
lean_inc_ref(v_path_1077_);
v___x_1099_ = l_System_FilePath_isAbsolute(v_path_1077_);
if (v___x_1099_ == 0)
{
lean_object* v___x_1100_; uint8_t v___x_1101_; 
v___x_1100_ = lean_string_utf8_byte_size(v_path_1077_);
v___x_1101_ = lean_nat_dec_eq(v___x_1100_, v___x_1087_);
v___y_1097_ = v___x_1101_;
goto v___jp_1096_;
}
else
{
v___y_1097_ = v___x_1099_;
goto v___jp_1096_;
}
v___jp_1080_:
{
lean_object* v___x_1081_; lean_object* v___x_1082_; lean_object* v___x_1083_; lean_object* v___x_1084_; lean_object* v___x_1085_; 
v___x_1081_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__0));
v___x_1082_ = lean_string_append(v___x_1081_, v_path_1077_);
lean_dec_ref(v_path_1077_);
v___x_1083_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1084_ = lean_string_append(v___x_1082_, v___x_1083_);
v___x_1085_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1076_, v___x_1084_, v_a_1079_);
lean_dec_ref(v___x_1084_);
return v___x_1085_;
}
v___jp_1091_:
{
uint8_t v___x_1092_; 
v___x_1092_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__2(v_parts_1090_);
lean_dec(v_parts_1090_);
if (v___x_1092_ == 0)
{
lean_object* v___x_1093_; 
lean_dec_ref(v_path_1077_);
v___x_1093_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1093_;
}
else
{
goto v___jp_1080_;
}
}
v___jp_1094_:
{
if (v___y_1095_ == 0)
{
goto v___jp_1091_;
}
else
{
lean_dec(v_parts_1090_);
goto v___jp_1080_;
}
}
v___jp_1096_:
{
if (v___y_1097_ == 0)
{
uint8_t v___x_1098_; 
v___x_1098_ = l_List_isEmpty___redArg(v_parts_1090_);
if (v___x_1098_ == 0)
{
v___y_1095_ = v___x_1098_;
goto v___jp_1094_;
}
else
{
if (v_root_1078_ == 0)
{
v___y_1095_ = v___x_1098_;
goto v___jp_1094_;
}
else
{
goto v___jp_1091_;
}
}
}
else
{
lean_dec(v_parts_1090_);
goto v___jp_1080_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___boxed(lean_object* v_ref_1102_, lean_object* v_path_1103_, lean_object* v_root_1104_, lean_object* v_a_1105_){
_start:
{
uint8_t v_root_boxed_1106_; lean_object* v_res_1107_; 
v_root_boxed_1106_ = lean_unbox(v_root_1104_);
v_res_1107_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(v_ref_1102_, v_path_1103_, v_root_boxed_1106_, v_a_1105_);
lean_dec_ref(v_a_1105_);
lean_dec(v_ref_1102_);
return v_res_1107_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0(lean_object* v_s_1108_, lean_object* v_inst_1109_, lean_object* v_R_1110_, lean_object* v_a_1111_, uint8_t v_b_1112_, lean_object* v_c_1113_){
_start:
{
uint8_t v___x_1114_; 
v___x_1114_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___redArg(v_s_1108_, v_a_1111_, v_b_1112_);
return v___x_1114_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0___boxed(lean_object* v_s_1115_, lean_object* v_inst_1116_, lean_object* v_R_1117_, lean_object* v_a_1118_, lean_object* v_b_1119_, lean_object* v_c_1120_){
_start:
{
uint8_t v_b_boxed_1121_; uint8_t v_res_1122_; lean_object* v_r_1123_; 
v_b_boxed_1121_ = lean_unbox(v_b_1119_);
v_res_1122_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00String_Slice_contains___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__0_spec__0(v_s_1115_, v_inst_1116_, v_R_1117_, v_a_1118_, v_b_boxed_1121_, v_c_1120_);
lean_dec_ref(v_s_1115_);
v_r_1123_ = lean_box(v_res_1122_);
return v_r_1123_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0(lean_object* v_name_1125_, lean_object* v_00_u03b1_1126_, lean_object* v_ref_1127_, lean_object* v___y_1128_){
_start:
{
lean_object* v___x_1129_; lean_object* v___x_1130_; lean_object* v___x_1131_; lean_object* v___x_1132_; lean_object* v___x_1133_; 
v___x_1129_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1130_ = lean_string_append(v___x_1129_, v_name_1125_);
v___x_1131_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___closed__0));
v___x_1132_ = lean_string_append(v___x_1130_, v___x_1131_);
v___x_1133_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1127_, v___x_1132_, v___y_1128_);
lean_dec_ref(v___x_1132_);
return v___x_1133_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___boxed(lean_object* v_name_1134_, lean_object* v_00_u03b1_1135_, lean_object* v_ref_1136_, lean_object* v___y_1137_){
_start:
{
lean_object* v_res_1138_; 
v_res_1138_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0(v_name_1134_, v_00_u03b1_1135_, v_ref_1136_, v___y_1137_);
lean_dec_ref(v___y_1137_);
lean_dec(v_ref_1136_);
lean_dec_ref(v_name_1134_);
return v_res_1138_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0(lean_object* v_key_1139_, lean_object* v_00_u03b1_1140_, lean_object* v_ref_1141_, lean_object* v___y_1142_){
_start:
{
lean_object* v_name_1143_; lean_object* v___x_1144_; lean_object* v___x_1145_; lean_object* v___x_1146_; lean_object* v___x_1147_; lean_object* v___x_1148_; 
v_name_1143_ = lean_ctor_get(v_key_1139_, 0);
v___x_1144_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1145_ = lean_string_append(v___x_1144_, v_name_1143_);
v___x_1146_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___closed__0));
v___x_1147_ = lean_string_append(v___x_1145_, v___x_1146_);
v___x_1148_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1141_, v___x_1147_, v___y_1142_);
lean_dec_ref(v___x_1147_);
return v___x_1148_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0___boxed(lean_object* v_key_1149_, lean_object* v_00_u03b1_1150_, lean_object* v_ref_1151_, lean_object* v___y_1152_){
_start:
{
lean_object* v_res_1153_; 
v_res_1153_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0(v_key_1149_, v_00_u03b1_1150_, v_ref_1151_, v___y_1152_);
lean_dec_ref(v___y_1152_);
lean_dec(v_ref_1151_);
lean_dec_ref(v_key_1149_);
return v_res_1153_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0(lean_object* v_key_1154_, size_t v_sz_1155_, size_t v_i_1156_, lean_object* v_bs_1157_, lean_object* v___y_1158_){
_start:
{
uint8_t v___x_1159_; 
v___x_1159_ = lean_usize_dec_lt(v_i_1156_, v_sz_1155_);
if (v___x_1159_ == 0)
{
lean_object* v___x_1160_; 
v___x_1160_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1160_, 0, v_bs_1157_);
return v___x_1160_;
}
else
{
lean_object* v_v_1161_; lean_object* v___x_1162_; lean_object* v_bs_x27_1163_; lean_object* v_a_1165_; lean_object* v___y_1171_; 
v_v_1161_ = lean_array_uget(v_bs_1157_, v_i_1156_);
v___x_1162_ = lean_unsigned_to_nat(0u);
v_bs_x27_1163_ = lean_array_uset(v_bs_1157_, v_i_1156_, v___x_1162_);
if (lean_obj_tag(v_v_1161_) == 0)
{
lean_object* v_ref_1181_; lean_object* v_s_1182_; lean_object* v___x_1184_; uint8_t v_isShared_1185_; uint8_t v_isSharedCheck_1189_; 
v_ref_1181_ = lean_ctor_get(v_v_1161_, 0);
v_s_1182_ = lean_ctor_get(v_v_1161_, 1);
v_isSharedCheck_1189_ = !lean_is_exclusive(v_v_1161_);
if (v_isSharedCheck_1189_ == 0)
{
v___x_1184_ = v_v_1161_;
v_isShared_1185_ = v_isSharedCheck_1189_;
goto v_resetjp_1183_;
}
else
{
lean_inc(v_s_1182_);
lean_inc(v_ref_1181_);
lean_dec(v_v_1161_);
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
v_reuseFailAlloc_1188_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1188_, 0, v_ref_1181_);
lean_ctor_set(v_reuseFailAlloc_1188_, 1, v_s_1182_);
v___x_1187_ = v_reuseFailAlloc_1188_;
goto v_reusejp_1186_;
}
v_reusejp_1186_:
{
v_a_1165_ = v___x_1187_;
goto v___jp_1164_;
}
}
}
else
{
lean_object* v_ref_1190_; lean_object* v___x_1191_; 
v_ref_1190_ = lean_ctor_get(v_v_1161_, 0);
lean_inc(v_ref_1190_);
lean_dec(v_v_1161_);
v___x_1191_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___lam__0(v_key_1154_, lean_box(0), v_ref_1190_, v___y_1158_);
lean_dec(v_ref_1190_);
v___y_1171_ = v___x_1191_;
goto v___jp_1170_;
}
v___jp_1164_:
{
size_t v___x_1166_; size_t v___x_1167_; lean_object* v___x_1168_; 
v___x_1166_ = ((size_t)1ULL);
v___x_1167_ = lean_usize_add(v_i_1156_, v___x_1166_);
v___x_1168_ = lean_array_uset(v_bs_x27_1163_, v_i_1156_, v_a_1165_);
v_i_1156_ = v___x_1167_;
v_bs_1157_ = v___x_1168_;
goto _start;
}
v___jp_1170_:
{
if (lean_obj_tag(v___y_1171_) == 0)
{
lean_object* v_a_1172_; lean_object* v___x_1174_; uint8_t v_isShared_1175_; uint8_t v_isSharedCheck_1179_; 
lean_dec_ref(v_bs_x27_1163_);
v_a_1172_ = lean_ctor_get(v___y_1171_, 0);
v_isSharedCheck_1179_ = !lean_is_exclusive(v___y_1171_);
if (v_isSharedCheck_1179_ == 0)
{
v___x_1174_ = v___y_1171_;
v_isShared_1175_ = v_isSharedCheck_1179_;
goto v_resetjp_1173_;
}
else
{
lean_inc(v_a_1172_);
lean_dec(v___y_1171_);
v___x_1174_ = lean_box(0);
v_isShared_1175_ = v_isSharedCheck_1179_;
goto v_resetjp_1173_;
}
v_resetjp_1173_:
{
lean_object* v___x_1177_; 
if (v_isShared_1175_ == 0)
{
v___x_1177_ = v___x_1174_;
goto v_reusejp_1176_;
}
else
{
lean_object* v_reuseFailAlloc_1178_; 
v_reuseFailAlloc_1178_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1178_, 0, v_a_1172_);
v___x_1177_ = v_reuseFailAlloc_1178_;
goto v_reusejp_1176_;
}
v_reusejp_1176_:
{
return v___x_1177_;
}
}
}
else
{
lean_object* v_a_1180_; 
v_a_1180_ = lean_ctor_get(v___y_1171_, 0);
lean_inc(v_a_1180_);
lean_dec_ref_known(v___y_1171_, 1);
v_a_1165_ = v_a_1180_;
goto v___jp_1164_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0___boxed(lean_object* v_key_1192_, lean_object* v_sz_1193_, lean_object* v_i_1194_, lean_object* v_bs_1195_, lean_object* v___y_1196_){
_start:
{
size_t v_sz_boxed_1197_; size_t v_i_boxed_1198_; lean_object* v_res_1199_; 
v_sz_boxed_1197_ = lean_unbox_usize(v_sz_1193_);
lean_dec(v_sz_1193_);
v_i_boxed_1198_ = lean_unbox_usize(v_i_1194_);
lean_dec(v_i_1194_);
v_res_1199_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0(v_key_1192_, v_sz_boxed_1197_, v_i_boxed_1198_, v_bs_1195_, v___y_1196_);
lean_dec_ref(v___y_1196_);
lean_dec_ref(v_key_1192_);
return v_res_1199_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(lean_object* v_key_1200_, lean_object* v_expected_1201_, lean_object* v_value_1202_, lean_object* v___y_1203_){
_start:
{
if (lean_obj_tag(v_value_1202_) == 5)
{
lean_object* v_xs_1204_; size_t v_sz_1205_; size_t v___x_1206_; lean_object* v___x_1207_; 
lean_dec_ref(v_expected_1201_);
v_xs_1204_ = lean_ctor_get(v_value_1202_, 1);
lean_inc_ref(v_xs_1204_);
lean_dec_ref_known(v_value_1202_, 2);
v_sz_1205_ = lean_array_size(v_xs_1204_);
v___x_1206_ = ((size_t)0ULL);
v___x_1207_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__0(v_key_1200_, v_sz_1205_, v___x_1206_, v_xs_1204_, v___y_1203_);
return v___x_1207_;
}
else
{
lean_object* v_ref_1208_; lean_object* v___x_1209_; 
v_ref_1208_ = lean_ctor_get(v_value_1202_, 0);
lean_inc(v_ref_1208_);
lean_dec_ref(v_value_1202_);
lean_inc_ref(v___y_1203_);
v___x_1209_ = lean_apply_3(v_expected_1201_, lean_box(0), v_ref_1208_, v___y_1203_);
return v___x_1209_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1___boxed(lean_object* v_key_1210_, lean_object* v_expected_1211_, lean_object* v_value_1212_, lean_object* v___y_1213_){
_start:
{
lean_object* v_res_1214_; 
v_res_1214_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(v_key_1210_, v_expected_1211_, v_value_1212_, v___y_1213_);
lean_dec_ref(v___y_1213_);
lean_dec_ref(v_key_1210_);
return v_res_1214_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_String_mapAux___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__4(lean_object* v_s_1215_, lean_object* v_p_1216_){
_start:
{
uint32_t v___y_1218_; lean_object* v___x_1223_; uint8_t v_decide_1224_; 
v___x_1223_ = lean_string_utf8_byte_size(v_s_1215_);
v_decide_1224_ = lean_nat_dec_eq(v_p_1216_, v___x_1223_);
if (v_decide_1224_ == 0)
{
uint32_t v___x_1225_; uint32_t v___x_1226_; uint8_t v___x_1227_; 
v___x_1225_ = lean_string_utf8_get_fast(v_s_1215_, v_p_1216_);
v___x_1226_ = 65;
v___x_1227_ = lean_uint32_dec_le(v___x_1226_, v___x_1225_);
if (v___x_1227_ == 0)
{
v___y_1218_ = v___x_1225_;
goto v___jp_1217_;
}
else
{
uint32_t v___x_1228_; uint8_t v___x_1229_; 
v___x_1228_ = 90;
v___x_1229_ = lean_uint32_dec_le(v___x_1225_, v___x_1228_);
if (v___x_1229_ == 0)
{
v___y_1218_ = v___x_1225_;
goto v___jp_1217_;
}
else
{
uint32_t v___x_1230_; uint32_t v___x_1231_; 
v___x_1230_ = 32;
v___x_1231_ = lean_uint32_add(v___x_1225_, v___x_1230_);
v___y_1218_ = v___x_1231_;
goto v___jp_1217_;
}
}
}
else
{
lean_dec(v_p_1216_);
return v_s_1215_;
}
v___jp_1217_:
{
lean_object* v___x_1219_; lean_object* v___x_1220_; lean_object* v___x_1221_; 
lean_inc(v_p_1216_);
v___x_1219_ = lean_string_utf8_set(v_s_1215_, v_p_1216_, v___y_1218_);
v___x_1220_ = l_Char_utf8Size(v___y_1218_);
v___x_1221_ = lean_nat_add(v_p_1216_, v___x_1220_);
lean_dec(v___x_1220_);
lean_dec(v_p_1216_);
v_s_1215_ = v___x_1219_;
v_p_1216_ = v___x_1221_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5(uint8_t v___x_1232_, lean_object* v_a_1233_, lean_object* v_a_1234_){
_start:
{
if (lean_obj_tag(v_a_1233_) == 0)
{
lean_object* v___x_1235_; 
v___x_1235_ = l_List_reverse___redArg(v_a_1234_);
return v___x_1235_;
}
else
{
lean_object* v_head_1236_; lean_object* v_tail_1237_; lean_object* v___x_1239_; uint8_t v_isShared_1240_; uint8_t v_isSharedCheck_1249_; 
v_head_1236_ = lean_ctor_get(v_a_1233_, 0);
v_tail_1237_ = lean_ctor_get(v_a_1233_, 1);
v_isSharedCheck_1249_ = !lean_is_exclusive(v_a_1233_);
if (v_isSharedCheck_1249_ == 0)
{
v___x_1239_ = v_a_1233_;
v_isShared_1240_ = v_isSharedCheck_1249_;
goto v_resetjp_1238_;
}
else
{
lean_inc(v_tail_1237_);
lean_inc(v_head_1236_);
lean_dec(v_a_1233_);
v___x_1239_ = lean_box(0);
v_isShared_1240_ = v_isSharedCheck_1249_;
goto v_resetjp_1238_;
}
v_resetjp_1238_:
{
lean_object* v___x_1241_; uint8_t v___x_1242_; 
v___x_1241_ = ((lean_object*)(lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_inProject_spec__1___closed__0));
v___x_1242_ = lean_string_dec_eq(v_head_1236_, v___x_1241_);
if (v___x_1242_ == 0)
{
if (v___x_1232_ == 0)
{
lean_del_object(v___x_1239_);
lean_dec(v_head_1236_);
v_a_1233_ = v_tail_1237_;
goto _start;
}
else
{
lean_object* v___x_1245_; 
if (v_isShared_1240_ == 0)
{
lean_ctor_set(v___x_1239_, 1, v_a_1234_);
v___x_1245_ = v___x_1239_;
goto v_reusejp_1244_;
}
else
{
lean_object* v_reuseFailAlloc_1247_; 
v_reuseFailAlloc_1247_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1247_, 0, v_head_1236_);
lean_ctor_set(v_reuseFailAlloc_1247_, 1, v_a_1234_);
v___x_1245_ = v_reuseFailAlloc_1247_;
goto v_reusejp_1244_;
}
v_reusejp_1244_:
{
v_a_1233_ = v_tail_1237_;
v_a_1234_ = v___x_1245_;
goto _start;
}
}
}
else
{
lean_del_object(v___x_1239_);
lean_dec(v_head_1236_);
v_a_1233_ = v_tail_1237_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5___boxed(lean_object* v___x_1250_, lean_object* v_a_1251_, lean_object* v_a_1252_){
_start:
{
uint8_t v___x_4361__boxed_1253_; lean_object* v_res_1254_; 
v___x_4361__boxed_1253_ = lean_unbox(v___x_1250_);
v_res_1254_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5(v___x_4361__boxed_1253_, v_a_1251_, v_a_1252_);
return v_res_1254_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__3(lean_object* v_a_1255_, lean_object* v_a_1256_){
_start:
{
if (lean_obj_tag(v_a_1255_) == 0)
{
lean_object* v___x_1257_; 
v___x_1257_ = l_List_reverse___redArg(v_a_1256_);
return v___x_1257_;
}
else
{
lean_object* v_head_1258_; lean_object* v_tail_1259_; lean_object* v___x_1261_; uint8_t v_isShared_1262_; uint8_t v_isSharedCheck_1269_; 
v_head_1258_ = lean_ctor_get(v_a_1255_, 0);
v_tail_1259_ = lean_ctor_get(v_a_1255_, 1);
v_isSharedCheck_1269_ = !lean_is_exclusive(v_a_1255_);
if (v_isSharedCheck_1269_ == 0)
{
v___x_1261_ = v_a_1255_;
v_isShared_1262_ = v_isSharedCheck_1269_;
goto v_resetjp_1260_;
}
else
{
lean_inc(v_tail_1259_);
lean_inc(v_head_1258_);
lean_dec(v_a_1255_);
v___x_1261_ = lean_box(0);
v_isShared_1262_ = v_isSharedCheck_1269_;
goto v_resetjp_1260_;
}
v_resetjp_1260_:
{
lean_object* v___x_1263_; lean_object* v___x_1264_; lean_object* v___x_1266_; 
v___x_1263_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_1263_, 0, v_head_1258_);
v___x_1264_ = l_Lean_Json_compress(v___x_1263_);
if (v_isShared_1262_ == 0)
{
lean_ctor_set(v___x_1261_, 1, v_a_1256_);
lean_ctor_set(v___x_1261_, 0, v___x_1264_);
v___x_1266_ = v___x_1261_;
goto v_reusejp_1265_;
}
else
{
lean_object* v_reuseFailAlloc_1268_; 
v_reuseFailAlloc_1268_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1268_, 0, v___x_1264_);
lean_ctor_set(v_reuseFailAlloc_1268_, 1, v_a_1256_);
v___x_1266_ = v_reuseFailAlloc_1268_;
goto v_reusejp_1265_;
}
v_reusejp_1265_:
{
v_a_1255_ = v_tail_1259_;
v_a_1256_ = v___x_1266_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2(lean_object* v_as_1270_, size_t v_sz_1271_, size_t v_i_1272_, lean_object* v_b_1273_, lean_object* v___y_1274_){
_start:
{
uint8_t v___x_1275_; 
v___x_1275_ = lean_usize_dec_lt(v_i_1272_, v_sz_1271_);
if (v___x_1275_ == 0)
{
lean_object* v___x_1276_; 
v___x_1276_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1276_, 0, v_b_1273_);
return v___x_1276_;
}
else
{
lean_object* v_a_1277_; lean_object* v_fst_1278_; lean_object* v_snd_1279_; uint8_t v___x_1280_; lean_object* v___x_1281_; 
v_a_1277_ = lean_array_uget_borrowed(v_as_1270_, v_i_1272_);
v_fst_1278_ = lean_ctor_get(v_a_1277_, 0);
v_snd_1279_ = lean_ctor_get(v_a_1277_, 1);
v___x_1280_ = 0;
lean_inc(v_snd_1279_);
v___x_1281_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(v_fst_1278_, v_snd_1279_, v___x_1280_, v___y_1274_);
if (lean_obj_tag(v___x_1281_) == 0)
{
return v___x_1281_;
}
else
{
lean_object* v___x_1282_; size_t v___x_1283_; size_t v___x_1284_; 
lean_dec_ref_known(v___x_1281_, 1);
v___x_1282_ = lean_box(0);
v___x_1283_ = ((size_t)1ULL);
v___x_1284_ = lean_usize_add(v_i_1272_, v___x_1283_);
v_i_1272_ = v___x_1284_;
v_b_1273_ = v___x_1282_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2___boxed(lean_object* v_as_1286_, lean_object* v_sz_1287_, lean_object* v_i_1288_, lean_object* v_b_1289_, lean_object* v___y_1290_){
_start:
{
size_t v_sz_boxed_1291_; size_t v_i_boxed_1292_; lean_object* v_res_1293_; 
v_sz_boxed_1291_ = lean_unbox_usize(v_sz_1287_);
lean_dec(v_sz_1287_);
v_i_boxed_1292_ = lean_unbox_usize(v_i_1288_);
lean_dec(v_i_1288_);
v_res_1293_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2(v_as_1286_, v_sz_boxed_1291_, v_i_boxed_1292_, v_b_1289_, v___y_1290_);
lean_dec_ref(v___y_1290_);
lean_dec_ref(v_as_1286_);
return v_res_1293_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1(lean_object* v_as_1294_, size_t v_sz_1295_, size_t v_i_1296_, lean_object* v_b_1297_, lean_object* v___y_1298_){
_start:
{
uint8_t v___x_1299_; 
v___x_1299_ = lean_usize_dec_lt(v_i_1296_, v_sz_1295_);
if (v___x_1299_ == 0)
{
lean_object* v___x_1300_; 
v___x_1300_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1300_, 0, v_b_1297_);
return v___x_1300_;
}
else
{
lean_object* v_a_1301_; lean_object* v_fst_1302_; lean_object* v_snd_1303_; lean_object* v___x_1304_; 
v_a_1301_ = lean_array_uget_borrowed(v_as_1294_, v_i_1296_);
v_fst_1302_ = lean_ctor_get(v_a_1301_, 0);
v_snd_1303_ = lean_ctor_get(v_a_1301_, 1);
lean_inc(v_snd_1303_);
v___x_1304_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(v_fst_1302_, v_snd_1303_, v___x_1299_, v___y_1298_);
if (lean_obj_tag(v___x_1304_) == 0)
{
return v___x_1304_;
}
else
{
lean_object* v___x_1305_; size_t v___x_1306_; size_t v___x_1307_; 
lean_dec_ref_known(v___x_1304_, 1);
v___x_1305_ = lean_box(0);
v___x_1306_ = ((size_t)1ULL);
v___x_1307_ = lean_usize_add(v_i_1296_, v___x_1306_);
v_i_1296_ = v___x_1307_;
v_b_1297_ = v___x_1305_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1___boxed(lean_object* v_as_1309_, lean_object* v_sz_1310_, lean_object* v_i_1311_, lean_object* v_b_1312_, lean_object* v___y_1313_){
_start:
{
size_t v_sz_boxed_1314_; size_t v_i_boxed_1315_; lean_object* v_res_1316_; 
v_sz_boxed_1314_ = lean_unbox_usize(v_sz_1310_);
lean_dec(v_sz_1310_);
v_i_boxed_1315_ = lean_unbox_usize(v_i_1311_);
lean_dec(v_i_1311_);
v_res_1316_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1(v_as_1309_, v_sz_boxed_1314_, v_i_boxed_1315_, v_b_1312_, v___y_1313_);
lean_dec_ref(v___y_1313_);
lean_dec_ref(v_as_1309_);
return v_res_1316_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey(lean_object* v_key_1332_, lean_object* v_value_1333_, lean_object* v_a_1334_){
_start:
{
lean_object* v_name_1335_; lean_object* v_kind_1336_; lean_object* v___y_1338_; lean_object* v___y_1345_; lean_object* v_expected_1351_; 
v_name_1335_ = lean_ctor_get(v_key_1332_, 0);
v_kind_1336_ = lean_ctor_get(v_key_1332_, 1);
lean_inc_ref(v_name_1335_);
v_expected_1351_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__0___boxed), 4, 1);
lean_closure_set(v_expected_1351_, 0, v_name_1335_);
switch(lean_obj_tag(v_kind_1336_))
{
case 1:
{
lean_object* v___x_1352_; 
v___x_1352_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(v_key_1332_, v_expected_1351_, v_value_1333_, v_a_1334_);
lean_dec_ref(v_key_1332_);
if (lean_obj_tag(v___x_1352_) == 0)
{
lean_object* v_a_1353_; lean_object* v___x_1355_; uint8_t v_isShared_1356_; uint8_t v_isSharedCheck_1360_; 
v_a_1353_ = lean_ctor_get(v___x_1352_, 0);
v_isSharedCheck_1360_ = !lean_is_exclusive(v___x_1352_);
if (v_isSharedCheck_1360_ == 0)
{
v___x_1355_ = v___x_1352_;
v_isShared_1356_ = v_isSharedCheck_1360_;
goto v_resetjp_1354_;
}
else
{
lean_inc(v_a_1353_);
lean_dec(v___x_1352_);
v___x_1355_ = lean_box(0);
v_isShared_1356_ = v_isSharedCheck_1360_;
goto v_resetjp_1354_;
}
v_resetjp_1354_:
{
lean_object* v___x_1358_; 
if (v_isShared_1356_ == 0)
{
v___x_1358_ = v___x_1355_;
goto v_reusejp_1357_;
}
else
{
lean_object* v_reuseFailAlloc_1359_; 
v_reuseFailAlloc_1359_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1359_, 0, v_a_1353_);
v___x_1358_ = v_reuseFailAlloc_1359_;
goto v_reusejp_1357_;
}
v_reusejp_1357_:
{
return v___x_1358_;
}
}
}
else
{
lean_object* v___x_1361_; 
lean_dec_ref_known(v___x_1352_, 1);
v___x_1361_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1361_;
}
}
case 2:
{
lean_object* v___x_1362_; 
lean_inc_ref(v_name_1335_);
lean_inc_ref(v_value_1333_);
v___x_1362_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(v_key_1332_, v_expected_1351_, v_value_1333_, v_a_1334_);
lean_dec_ref(v_key_1332_);
if (lean_obj_tag(v___x_1362_) == 0)
{
lean_object* v_a_1363_; lean_object* v___x_1365_; uint8_t v_isShared_1366_; uint8_t v_isSharedCheck_1370_; 
lean_dec_ref(v_name_1335_);
lean_dec_ref(v_value_1333_);
v_a_1363_ = lean_ctor_get(v___x_1362_, 0);
v_isSharedCheck_1370_ = !lean_is_exclusive(v___x_1362_);
if (v_isSharedCheck_1370_ == 0)
{
v___x_1365_ = v___x_1362_;
v_isShared_1366_ = v_isSharedCheck_1370_;
goto v_resetjp_1364_;
}
else
{
lean_inc(v_a_1363_);
lean_dec(v___x_1362_);
v___x_1365_ = lean_box(0);
v_isShared_1366_ = v_isSharedCheck_1370_;
goto v_resetjp_1364_;
}
v_resetjp_1364_:
{
lean_object* v___x_1368_; 
if (v_isShared_1366_ == 0)
{
v___x_1368_ = v___x_1365_;
goto v_reusejp_1367_;
}
else
{
lean_object* v_reuseFailAlloc_1369_; 
v_reuseFailAlloc_1369_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1369_, 0, v_a_1363_);
v___x_1368_ = v_reuseFailAlloc_1369_;
goto v_reusejp_1367_;
}
v_reusejp_1367_:
{
return v___x_1368_;
}
}
}
else
{
lean_object* v_a_1371_; lean_object* v___y_1373_; lean_object* v___y_1380_; lean_object* v___x_1386_; lean_object* v___x_1387_; uint8_t v___x_1388_; 
v_a_1371_ = lean_ctor_get(v___x_1362_, 0);
lean_inc(v_a_1371_);
lean_dec_ref_known(v___x_1362_, 1);
v___x_1386_ = lean_array_get_size(v_a_1371_);
v___x_1387_ = lean_unsigned_to_nat(0u);
v___x_1388_ = lean_nat_dec_eq(v___x_1386_, v___x_1387_);
if (v___x_1388_ == 0)
{
lean_dec_ref(v_name_1335_);
lean_dec_ref(v_value_1333_);
v___y_1373_ = v_a_1334_;
goto v___jp_1372_;
}
else
{
lean_object* v_ref_1389_; 
lean_dec(v_a_1371_);
v_ref_1389_ = lean_ctor_get(v_value_1333_, 0);
lean_inc(v_ref_1389_);
lean_dec_ref(v_value_1333_);
v___y_1380_ = v_ref_1389_;
goto v___jp_1379_;
}
v___jp_1372_:
{
lean_object* v___x_1374_; size_t v_sz_1375_; size_t v___x_1376_; lean_object* v___x_1377_; 
v___x_1374_ = lean_box(0);
v_sz_1375_ = lean_array_size(v_a_1371_);
v___x_1376_ = ((size_t)0ULL);
v___x_1377_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__1(v_a_1371_, v_sz_1375_, v___x_1376_, v___x_1374_, v___y_1373_);
lean_dec(v_a_1371_);
if (lean_obj_tag(v___x_1377_) == 0)
{
return v___x_1377_;
}
else
{
lean_object* v___x_1378_; 
lean_dec_ref_known(v___x_1377_, 1);
v___x_1378_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1378_;
}
}
v___jp_1379_:
{
lean_object* v___x_1381_; lean_object* v___x_1382_; lean_object* v___x_1383_; lean_object* v___x_1384_; lean_object* v___x_1385_; 
v___x_1381_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1382_ = lean_string_append(v___x_1381_, v_name_1335_);
lean_dec_ref(v_name_1335_);
v___x_1383_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__0));
v___x_1384_ = lean_string_append(v___x_1382_, v___x_1383_);
v___x_1385_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1380_, v___x_1384_, v_a_1334_);
lean_dec_ref(v___x_1384_);
lean_dec(v___y_1380_);
return v___x_1385_;
}
}
}
case 3:
{
lean_object* v___x_1390_; 
v___x_1390_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___lam__1(v_key_1332_, v_expected_1351_, v_value_1333_, v_a_1334_);
lean_dec_ref(v_key_1332_);
if (lean_obj_tag(v___x_1390_) == 0)
{
lean_object* v_a_1391_; lean_object* v___x_1393_; uint8_t v_isShared_1394_; uint8_t v_isSharedCheck_1398_; 
v_a_1391_ = lean_ctor_get(v___x_1390_, 0);
v_isSharedCheck_1398_ = !lean_is_exclusive(v___x_1390_);
if (v_isSharedCheck_1398_ == 0)
{
v___x_1393_ = v___x_1390_;
v_isShared_1394_ = v_isSharedCheck_1398_;
goto v_resetjp_1392_;
}
else
{
lean_inc(v_a_1391_);
lean_dec(v___x_1390_);
v___x_1393_ = lean_box(0);
v_isShared_1394_ = v_isSharedCheck_1398_;
goto v_resetjp_1392_;
}
v_resetjp_1392_:
{
lean_object* v___x_1396_; 
if (v_isShared_1394_ == 0)
{
v___x_1396_ = v___x_1393_;
goto v_reusejp_1395_;
}
else
{
lean_object* v_reuseFailAlloc_1397_; 
v_reuseFailAlloc_1397_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1397_, 0, v_a_1391_);
v___x_1396_ = v_reuseFailAlloc_1397_;
goto v_reusejp_1395_;
}
v_reusejp_1395_:
{
return v___x_1396_;
}
}
}
else
{
lean_object* v_a_1399_; lean_object* v___x_1400_; size_t v_sz_1401_; size_t v___x_1402_; lean_object* v___x_1403_; 
v_a_1399_ = lean_ctor_get(v___x_1390_, 0);
lean_inc(v_a_1399_);
lean_dec_ref_known(v___x_1390_, 1);
v___x_1400_ = lean_box(0);
v_sz_1401_ = lean_array_size(v_a_1399_);
v___x_1402_ = ((size_t)0ULL);
v___x_1403_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__2(v_a_1399_, v_sz_1401_, v___x_1402_, v___x_1400_, v_a_1334_);
lean_dec(v_a_1399_);
if (lean_obj_tag(v___x_1403_) == 0)
{
return v___x_1403_;
}
else
{
lean_object* v___x_1404_; 
lean_dec_ref_known(v___x_1403_, 1);
v___x_1404_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1404_;
}
}
}
case 5:
{
lean_inc_ref(v_kind_1336_);
lean_inc_ref(v_name_1335_);
lean_dec_ref(v_expected_1351_);
lean_dec_ref(v_key_1332_);
if (lean_obj_tag(v_value_1333_) == 0)
{
lean_object* v_values_1405_; lean_object* v_ref_1406_; lean_object* v_s_1407_; uint8_t v___x_1408_; 
v_values_1405_ = lean_ctor_get(v_kind_1336_, 0);
lean_inc_ref(v_values_1405_);
lean_dec_ref_known(v_kind_1336_, 1);
v_ref_1406_ = lean_ctor_get(v_value_1333_, 0);
lean_inc(v_ref_1406_);
v_s_1407_ = lean_ctor_get(v_value_1333_, 1);
lean_inc_ref(v_s_1407_);
lean_dec_ref_known(v_value_1333_, 2);
v___x_1408_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v_values_1405_, v_s_1407_);
lean_dec_ref(v_s_1407_);
if (v___x_1408_ == 0)
{
lean_object* v___x_1409_; lean_object* v___x_1410_; lean_object* v___x_1411_; lean_object* v___x_1412_; lean_object* v_expected_1413_; lean_object* v___x_1414_; lean_object* v___x_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; lean_object* v___x_1419_; 
v___x_1409_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__1));
v___x_1410_ = lean_array_to_list(v_values_1405_);
v___x_1411_ = lean_box(0);
v___x_1412_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__3(v___x_1410_, v___x_1411_);
v_expected_1413_ = l_String_intercalate(v___x_1409_, v___x_1412_);
v___x_1414_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1415_ = lean_string_append(v___x_1414_, v_name_1335_);
lean_dec_ref(v_name_1335_);
v___x_1416_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__2));
v___x_1417_ = lean_string_append(v___x_1415_, v___x_1416_);
v___x_1418_ = lean_string_append(v___x_1417_, v_expected_1413_);
lean_dec_ref(v_expected_1413_);
v___x_1419_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1406_, v___x_1418_, v_a_1334_);
lean_dec_ref(v___x_1418_);
lean_dec(v_ref_1406_);
return v___x_1419_;
}
else
{
lean_object* v___x_1420_; 
lean_dec(v_ref_1406_);
lean_dec_ref(v_values_1405_);
lean_dec_ref(v_name_1335_);
v___x_1420_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1420_;
}
}
else
{
lean_object* v_ref_1421_; 
lean_dec_ref_known(v_kind_1336_, 1);
v_ref_1421_ = lean_ctor_get(v_value_1333_, 0);
lean_inc(v_ref_1421_);
lean_dec_ref(v_value_1333_);
v___y_1345_ = v_ref_1421_;
goto v___jp_1344_;
}
}
default: 
{
lean_inc(v_kind_1336_);
lean_inc_ref(v_name_1335_);
lean_dec_ref(v_expected_1351_);
lean_dec_ref(v_key_1332_);
if (lean_obj_tag(v_value_1333_) == 0)
{
lean_object* v_ref_1422_; lean_object* v_s_1423_; lean_object* v___y_1425_; lean_object* v___x_1436_; uint8_t v___x_1437_; 
lean_dec_ref(v_name_1335_);
v_ref_1422_ = lean_ctor_get(v_value_1333_, 0);
lean_inc(v_ref_1422_);
v_s_1423_ = lean_ctor_get(v_value_1333_, 1);
lean_inc_ref(v_s_1423_);
lean_dec_ref_known(v_value_1333_, 2);
v___x_1436_ = lean_box(4);
v___x_1437_ = lp_leanfran_x2dcpp_Leanfran_Config_instBEqKind_beq(v_kind_1336_, v___x_1436_);
lean_dec(v_kind_1336_);
if (v___x_1437_ == 0)
{
lean_object* v___x_1438_; 
lean_dec_ref(v_s_1423_);
lean_dec(v_ref_1422_);
v___x_1438_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1438_;
}
else
{
uint8_t v___x_1439_; lean_object* v___x_1440_; 
v___x_1439_ = 0;
lean_inc_ref(v_s_1423_);
v___x_1440_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject(v_ref_1422_, v_s_1423_, v___x_1439_, v_a_1334_);
if (lean_obj_tag(v___x_1440_) == 0)
{
lean_dec_ref(v_s_1423_);
lean_dec(v_ref_1422_);
return v___x_1440_;
}
else
{
lean_object* v___x_1441_; lean_object* v___x_1442_; lean_object* v___x_1443_; lean_object* v___x_1444_; lean_object* v___x_1445_; lean_object* v___x_1446_; 
lean_dec_ref_known(v___x_1440_, 1);
v___x_1441_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_inProject___closed__1));
v___x_1442_ = lean_unsigned_to_nat(0u);
v___x_1443_ = lean_box(0);
v___x_1444_ = l_String_splitOnAux(v_s_1423_, v___x_1441_, v___x_1442_, v___x_1442_, v___x_1442_, v___x_1443_);
v___x_1445_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__5(v___x_1437_, v___x_1444_, v___x_1443_);
v___x_1446_ = l_List_head_x3f___redArg(v___x_1445_);
lean_dec(v___x_1445_);
if (lean_obj_tag(v___x_1446_) == 0)
{
lean_object* v___x_1447_; 
v___x_1447_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedSource_default___closed__0));
v___y_1425_ = v___x_1447_;
goto v___jp_1424_;
}
else
{
lean_object* v_val_1448_; 
v_val_1448_ = lean_ctor_get(v___x_1446_, 0);
lean_inc(v_val_1448_);
lean_dec_ref_known(v___x_1446_, 1);
v___y_1425_ = v_val_1448_;
goto v___jp_1424_;
}
}
}
v___jp_1424_:
{
lean_object* v___x_1426_; lean_object* v___x_1427_; lean_object* v___x_1428_; uint8_t v___x_1429_; 
v___x_1426_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__7));
v___x_1427_ = lean_unsigned_to_nat(0u);
v___x_1428_ = lp_leanfran_x2dcpp_String_mapAux___at___00__private_Leanfran_Config_0__Leanfran_Config_checkKey_spec__4(v___y_1425_, v___x_1427_);
v___x_1429_ = l_List_elem___at___00Lean_isAutoDeclOrPrivate__Internal_spec__0(v___x_1428_, v___x_1426_);
lean_dec_ref(v___x_1428_);
if (v___x_1429_ == 0)
{
lean_object* v___x_1430_; 
lean_dec_ref(v_s_1423_);
lean_dec(v_ref_1422_);
v___x_1430_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1430_;
}
else
{
lean_object* v___x_1431_; lean_object* v___x_1432_; lean_object* v___x_1433_; lean_object* v___x_1434_; lean_object* v___x_1435_; 
v___x_1431_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___closed__8));
v___x_1432_ = lean_string_append(v___x_1431_, v_s_1423_);
lean_dec_ref(v_s_1423_);
v___x_1433_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1434_ = lean_string_append(v___x_1432_, v___x_1433_);
v___x_1435_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1422_, v___x_1434_, v_a_1334_);
lean_dec_ref(v___x_1434_);
lean_dec(v_ref_1422_);
return v___x_1435_;
}
}
}
else
{
lean_object* v_ref_1449_; 
lean_dec(v_kind_1336_);
v_ref_1449_ = lean_ctor_get(v_value_1333_, 0);
lean_inc(v_ref_1449_);
lean_dec_ref(v_value_1333_);
v___y_1338_ = v_ref_1449_;
goto v___jp_1337_;
}
}
}
v___jp_1337_:
{
lean_object* v___x_1339_; lean_object* v___x_1340_; lean_object* v___x_1341_; lean_object* v___x_1342_; lean_object* v___x_1343_; 
v___x_1339_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1340_ = lean_string_append(v___x_1339_, v_name_1335_);
lean_dec_ref(v_name_1335_);
v___x_1341_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0));
v___x_1342_ = lean_string_append(v___x_1340_, v___x_1341_);
v___x_1343_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1338_, v___x_1342_, v_a_1334_);
lean_dec_ref(v___x_1342_);
lean_dec(v___y_1338_);
return v___x_1343_;
}
v___jp_1344_:
{
lean_object* v___x_1346_; lean_object* v___x_1347_; lean_object* v___x_1348_; lean_object* v___x_1349_; lean_object* v___x_1350_; 
v___x_1346_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1347_ = lean_string_append(v___x_1346_, v_name_1335_);
lean_dec_ref(v_name_1335_);
v___x_1348_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__0));
v___x_1349_ = lean_string_append(v___x_1347_, v___x_1348_);
v___x_1350_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1345_, v___x_1349_, v_a_1334_);
lean_dec_ref(v___x_1349_);
lean_dec(v___y_1345_);
return v___x_1350_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey___boxed(lean_object* v_key_1450_, lean_object* v_value_1451_, lean_object* v_a_1452_){
_start:
{
lean_object* v_res_1453_; 
v_res_1453_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey(v_key_1450_, v_value_1451_, v_a_1452_);
lean_dec_ref(v_a_1452_);
return v_res_1453_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0(size_t v_sz_1454_, size_t v_i_1455_, lean_object* v_bs_1456_){
_start:
{
uint8_t v___x_1457_; 
v___x_1457_ = lean_usize_dec_lt(v_i_1455_, v_sz_1454_);
if (v___x_1457_ == 0)
{
return v_bs_1456_;
}
else
{
lean_object* v_v_1458_; lean_object* v_name_1459_; lean_object* v___x_1460_; lean_object* v_bs_x27_1461_; size_t v___x_1462_; size_t v___x_1463_; lean_object* v___x_1464_; 
v_v_1458_ = lean_array_uget_borrowed(v_bs_1456_, v_i_1455_);
v_name_1459_ = lean_ctor_get(v_v_1458_, 0);
lean_inc_ref(v_name_1459_);
v___x_1460_ = lean_unsigned_to_nat(0u);
v_bs_x27_1461_ = lean_array_uset(v_bs_1456_, v_i_1455_, v___x_1460_);
v___x_1462_ = ((size_t)1ULL);
v___x_1463_ = lean_usize_add(v_i_1455_, v___x_1462_);
v___x_1464_ = lean_array_uset(v_bs_x27_1461_, v_i_1455_, v_name_1459_);
v_i_1455_ = v___x_1463_;
v_bs_1456_ = v___x_1464_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0___boxed(lean_object* v_sz_1466_, lean_object* v_i_1467_, lean_object* v_bs_1468_){
_start:
{
size_t v_sz_boxed_1469_; size_t v_i_boxed_1470_; lean_object* v_res_1471_; 
v_sz_boxed_1469_ = lean_unbox_usize(v_sz_1466_);
lean_dec(v_sz_1466_);
v_i_boxed_1470_ = lean_unbox_usize(v_i_1467_);
lean_dec(v_i_1467_);
v_res_1471_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0(v_sz_boxed_1469_, v_i_boxed_1470_, v_bs_1468_);
return v_res_1471_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2(size_t v_sz_1472_, size_t v_i_1473_, lean_object* v_bs_1474_){
_start:
{
uint8_t v___x_1475_; 
v___x_1475_ = lean_usize_dec_lt(v_i_1473_, v_sz_1472_);
if (v___x_1475_ == 0)
{
return v_bs_1474_;
}
else
{
lean_object* v_v_1476_; lean_object* v_name_1477_; lean_object* v___x_1478_; lean_object* v_bs_x27_1479_; size_t v___x_1480_; size_t v___x_1481_; lean_object* v___x_1482_; 
v_v_1476_ = lean_array_uget_borrowed(v_bs_1474_, v_i_1473_);
v_name_1477_ = lean_ctor_get(v_v_1476_, 0);
lean_inc_ref(v_name_1477_);
v___x_1478_ = lean_unsigned_to_nat(0u);
v_bs_x27_1479_ = lean_array_uset(v_bs_1474_, v_i_1473_, v___x_1478_);
v___x_1480_ = ((size_t)1ULL);
v___x_1481_ = lean_usize_add(v_i_1473_, v___x_1480_);
v___x_1482_ = lean_array_uset(v_bs_x27_1479_, v_i_1473_, v_name_1477_);
v_i_1473_ = v___x_1481_;
v_bs_1474_ = v___x_1482_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2___boxed(lean_object* v_sz_1484_, lean_object* v_i_1485_, lean_object* v_bs_1486_){
_start:
{
size_t v_sz_boxed_1487_; size_t v_i_boxed_1488_; lean_object* v_res_1489_; 
v_sz_boxed_1487_ = lean_unbox_usize(v_sz_1484_);
lean_dec(v_sz_1484_);
v_i_boxed_1488_ = lean_unbox_usize(v_i_1485_);
lean_dec(v_i_1485_);
v_res_1489_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2(v_sz_boxed_1487_, v_i_boxed_1488_, v_bs_1486_);
return v_res_1489_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1(lean_object* v___x_1493_, lean_object* v_as_1494_, size_t v_sz_1495_, size_t v_i_1496_, lean_object* v_b_1497_){
_start:
{
uint8_t v___x_1498_; 
v___x_1498_ = lean_usize_dec_lt(v_i_1496_, v_sz_1495_);
if (v___x_1498_ == 0)
{
lean_inc_ref(v_b_1497_);
return v_b_1497_;
}
else
{
lean_object* v_a_1499_; lean_object* v_name_1500_; lean_object* v___x_1501_; uint8_t v___x_1502_; 
v_a_1499_ = lean_array_uget_borrowed(v_as_1494_, v_i_1496_);
v_name_1500_ = lean_ctor_get(v_a_1499_, 0);
v___x_1501_ = lean_box(0);
v___x_1502_ = lean_string_dec_eq(v_name_1500_, v___x_1493_);
if (v___x_1502_ == 0)
{
lean_object* v___x_1503_; size_t v___x_1504_; size_t v___x_1505_; 
v___x_1503_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___closed__0));
v___x_1504_ = ((size_t)1ULL);
v___x_1505_ = lean_usize_add(v_i_1496_, v___x_1504_);
v_i_1496_ = v___x_1505_;
v_b_1497_ = v___x_1503_;
goto _start;
}
else
{
lean_object* v___x_1507_; lean_object* v___x_1508_; lean_object* v___x_1509_; 
lean_inc(v_a_1499_);
v___x_1507_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1507_, 0, v_a_1499_);
v___x_1508_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1508_, 0, v___x_1507_);
v___x_1509_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1509_, 0, v___x_1508_);
lean_ctor_set(v___x_1509_, 1, v___x_1501_);
return v___x_1509_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___boxed(lean_object* v___x_1510_, lean_object* v_as_1511_, lean_object* v_sz_1512_, lean_object* v_i_1513_, lean_object* v_b_1514_){
_start:
{
size_t v_sz_boxed_1515_; size_t v_i_boxed_1516_; lean_object* v_res_1517_; 
v_sz_boxed_1515_ = lean_unbox_usize(v_sz_1512_);
lean_dec(v_sz_1512_);
v_i_boxed_1516_ = lean_unbox_usize(v_i_1513_);
lean_dec(v_i_1513_);
v_res_1517_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1(v___x_1510_, v_as_1511_, v_sz_boxed_1515_, v_i_boxed_1516_, v_b_1514_);
lean_dec_ref(v_b_1514_);
lean_dec_ref(v_as_1511_);
lean_dec_ref(v___x_1510_);
return v_res_1517_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3(lean_object* v_xs_1518_, lean_object* v_as_1519_, size_t v_sz_1520_, size_t v_i_1521_, lean_object* v_b_1522_, lean_object* v___y_1523_){
_start:
{
lean_object* v_a_1525_; uint8_t v___x_1529_; 
v___x_1529_ = lean_usize_dec_lt(v_i_1521_, v_sz_1520_);
if (v___x_1529_ == 0)
{
lean_object* v___x_1530_; 
lean_dec_ref(v_xs_1518_);
v___x_1530_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1530_, 0, v_b_1522_);
return v___x_1530_;
}
else
{
lean_object* v_a_1531_; lean_object* v_name_1532_; lean_object* v___x_1533_; lean_object* v___x_1534_; lean_object* v___x_1535_; lean_object* v___x_1536_; lean_object* v___x_1537_; 
v_a_1531_ = lean_array_uget_borrowed(v_as_1519_, v_i_1521_);
v_name_1532_ = lean_ctor_get(v_a_1531_, 0);
v___x_1533_ = lean_box(0);
v___x_1534_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
v___x_1535_ = lean_box(0);
lean_inc_ref(v_name_1532_);
v___x_1536_ = l_Lean_Name_str___override(v___x_1535_, v_name_1532_);
lean_inc_ref(v_xs_1518_);
v___x_1537_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_1534_, v___x_1536_, v_xs_1518_);
if (lean_obj_tag(v___x_1537_) == 0)
{
v_a_1525_ = v___x_1533_;
goto v___jp_1524_;
}
else
{
lean_object* v_val_1538_; lean_object* v_snd_1539_; lean_object* v___x_1540_; 
v_val_1538_ = lean_ctor_get(v___x_1537_, 0);
lean_inc(v_val_1538_);
lean_dec_ref_known(v___x_1537_, 1);
v_snd_1539_ = lean_ctor_get(v_val_1538_, 1);
lean_inc(v_snd_1539_);
lean_dec(v_val_1538_);
lean_inc(v_a_1531_);
v___x_1540_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_checkKey(v_a_1531_, v_snd_1539_, v___y_1523_);
if (lean_obj_tag(v___x_1540_) == 0)
{
lean_dec_ref(v_xs_1518_);
return v___x_1540_;
}
else
{
lean_dec_ref_known(v___x_1540_, 1);
v_a_1525_ = v___x_1533_;
goto v___jp_1524_;
}
}
}
v___jp_1524_:
{
size_t v___x_1526_; size_t v___x_1527_; 
v___x_1526_ = ((size_t)1ULL);
v___x_1527_ = lean_usize_add(v_i_1521_, v___x_1526_);
v_i_1521_ = v___x_1527_;
v_b_1522_ = v_a_1525_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3___boxed(lean_object* v_xs_1541_, lean_object* v_as_1542_, lean_object* v_sz_1543_, lean_object* v_i_1544_, lean_object* v_b_1545_, lean_object* v___y_1546_){
_start:
{
size_t v_sz_boxed_1547_; size_t v_i_boxed_1548_; lean_object* v_res_1549_; 
v_sz_boxed_1547_ = lean_unbox_usize(v_sz_1543_);
lean_dec(v_sz_1543_);
v_i_boxed_1548_ = lean_unbox_usize(v_i_1544_);
lean_dec(v_i_1544_);
v_res_1549_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3(v_xs_1541_, v_as_1542_, v_sz_boxed_1547_, v_i_boxed_1548_, v_b_1545_, v___y_1546_);
lean_dec_ref(v___y_1546_);
lean_dec_ref(v_as_1542_);
return v_res_1549_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4(lean_object* v_languages_1553_, size_t v_sz_1554_, size_t v_i_1555_, lean_object* v_bs_1556_, lean_object* v___y_1557_){
_start:
{
uint8_t v___x_1558_; 
v___x_1558_ = lean_usize_dec_lt(v_i_1555_, v_sz_1554_);
if (v___x_1558_ == 0)
{
lean_object* v___x_1559_; 
lean_dec_ref(v_languages_1553_);
v___x_1559_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1559_, 0, v_bs_1556_);
return v___x_1559_;
}
else
{
lean_object* v_v_1560_; lean_object* v_fst_1561_; lean_object* v_snd_1562_; lean_object* v___x_1563_; lean_object* v___x_1564_; lean_object* v___x_1565_; size_t v_sz_1566_; size_t v___x_1567_; lean_object* v___x_1568_; lean_object* v_fst_1569_; lean_object* v___x_1571_; uint8_t v_isShared_1572_; uint8_t v_isSharedCheck_1646_; 
v_v_1560_ = lean_array_uget_borrowed(v_bs_1556_, v_i_1555_);
v_fst_1561_ = lean_ctor_get(v_v_1560_, 0);
v_snd_1562_ = lean_ctor_get(v_v_1560_, 1);
lean_inc(v_snd_1562_);
lean_inc(v_fst_1561_);
v___x_1563_ = lp_leanfran_x2dcpp_Leanfran_Config_keyString(v_fst_1561_);
v___x_1564_ = lean_box(0);
v___x_1565_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1___closed__0));
v_sz_1566_ = lean_array_size(v_languages_1553_);
v___x_1567_ = ((size_t)0ULL);
v___x_1568_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__1(v___x_1563_, v_languages_1553_, v_sz_1566_, v___x_1567_, v___x_1565_);
v_fst_1569_ = lean_ctor_get(v___x_1568_, 0);
v_isSharedCheck_1646_ = !lean_is_exclusive(v___x_1568_);
if (v_isSharedCheck_1646_ == 0)
{
lean_object* v_unused_1647_; 
v_unused_1647_ = lean_ctor_get(v___x_1568_, 1);
lean_dec(v_unused_1647_);
v___x_1571_ = v___x_1568_;
v_isShared_1572_ = v_isSharedCheck_1646_;
goto v_resetjp_1570_;
}
else
{
lean_inc(v_fst_1569_);
lean_dec(v___x_1568_);
v___x_1571_ = lean_box(0);
v_isShared_1572_ = v_isSharedCheck_1646_;
goto v_resetjp_1570_;
}
v_resetjp_1570_:
{
lean_object* v___x_1573_; lean_object* v_bs_x27_1574_; lean_object* v_a_1576_; lean_object* v___y_1582_; lean_object* v___y_1593_; lean_object* v___y_1603_; 
v___x_1573_ = lean_unsigned_to_nat(0u);
v_bs_x27_1574_ = lean_array_uset(v_bs_1556_, v_i_1555_, v___x_1573_);
if (lean_obj_tag(v_fst_1569_) == 0)
{
lean_del_object(v___x_1571_);
goto v___jp_1614_;
}
else
{
lean_object* v_val_1616_; 
v_val_1616_ = lean_ctor_get(v_fst_1569_, 0);
lean_inc(v_val_1616_);
lean_dec_ref_known(v_fst_1569_, 1);
if (lean_obj_tag(v_val_1616_) == 1)
{
if (lean_obj_tag(v_snd_1562_) == 6)
{
lean_object* v_val_1617_; lean_object* v_xs_1618_; lean_object* v_keys_1619_; size_t v_sz_1620_; lean_object* v___x_1621_; lean_object* v___x_1622_; lean_object* v___x_1623_; 
v_val_1617_ = lean_ctor_get(v_val_1616_, 0);
lean_inc(v_val_1617_);
lean_dec_ref_known(v_val_1616_, 1);
v_xs_1618_ = lean_ctor_get(v_snd_1562_, 1);
v_keys_1619_ = lean_ctor_get(v_val_1617_, 1);
lean_inc_ref_n(v_keys_1619_, 2);
lean_dec(v_val_1617_);
v_sz_1620_ = lean_array_size(v_keys_1619_);
v___x_1621_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__2(v_sz_1620_, v___x_1567_, v_keys_1619_);
v___x_1622_ = lean_array_to_list(v___x_1621_);
v___x_1623_ = lp_leanfran_x2dcpp_Leanfran_Config_known(v_xs_1618_, v___x_1622_, v___y_1557_);
lean_dec(v___x_1622_);
if (lean_obj_tag(v___x_1623_) == 0)
{
lean_object* v_a_1624_; lean_object* v___x_1626_; uint8_t v_isShared_1627_; uint8_t v_isSharedCheck_1631_; 
lean_dec_ref(v_keys_1619_);
lean_dec_ref_known(v_snd_1562_, 2);
lean_dec_ref(v_bs_x27_1574_);
lean_del_object(v___x_1571_);
lean_dec_ref(v___x_1563_);
lean_dec_ref(v_languages_1553_);
v_a_1624_ = lean_ctor_get(v___x_1623_, 0);
v_isSharedCheck_1631_ = !lean_is_exclusive(v___x_1623_);
if (v_isSharedCheck_1631_ == 0)
{
v___x_1626_ = v___x_1623_;
v_isShared_1627_ = v_isSharedCheck_1631_;
goto v_resetjp_1625_;
}
else
{
lean_inc(v_a_1624_);
lean_dec(v___x_1623_);
v___x_1626_ = lean_box(0);
v_isShared_1627_ = v_isSharedCheck_1631_;
goto v_resetjp_1625_;
}
v_resetjp_1625_:
{
lean_object* v___x_1629_; 
if (v_isShared_1627_ == 0)
{
v___x_1629_ = v___x_1626_;
goto v_reusejp_1628_;
}
else
{
lean_object* v_reuseFailAlloc_1630_; 
v_reuseFailAlloc_1630_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1630_, 0, v_a_1624_);
v___x_1629_ = v_reuseFailAlloc_1630_;
goto v_reusejp_1628_;
}
v_reusejp_1628_:
{
return v___x_1629_;
}
}
}
else
{
lean_object* v___x_1632_; 
lean_dec_ref_known(v___x_1623_, 1);
lean_inc_ref(v_xs_1618_);
v___x_1632_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__3(v_xs_1618_, v_keys_1619_, v_sz_1620_, v___x_1567_, v___x_1564_, v___y_1557_);
lean_dec_ref(v_keys_1619_);
if (lean_obj_tag(v___x_1632_) == 0)
{
lean_object* v_a_1633_; lean_object* v___x_1635_; uint8_t v_isShared_1636_; uint8_t v_isSharedCheck_1640_; 
lean_dec_ref_known(v_snd_1562_, 2);
lean_dec_ref(v_bs_x27_1574_);
lean_del_object(v___x_1571_);
lean_dec_ref(v___x_1563_);
lean_dec_ref(v_languages_1553_);
v_a_1633_ = lean_ctor_get(v___x_1632_, 0);
v_isSharedCheck_1640_ = !lean_is_exclusive(v___x_1632_);
if (v_isSharedCheck_1640_ == 0)
{
v___x_1635_ = v___x_1632_;
v_isShared_1636_ = v_isSharedCheck_1640_;
goto v_resetjp_1634_;
}
else
{
lean_inc(v_a_1633_);
lean_dec(v___x_1632_);
v___x_1635_ = lean_box(0);
v_isShared_1636_ = v_isSharedCheck_1640_;
goto v_resetjp_1634_;
}
v_resetjp_1634_:
{
lean_object* v___x_1638_; 
if (v_isShared_1636_ == 0)
{
v___x_1638_ = v___x_1635_;
goto v_reusejp_1637_;
}
else
{
lean_object* v_reuseFailAlloc_1639_; 
v_reuseFailAlloc_1639_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1639_, 0, v_a_1633_);
v___x_1638_ = v_reuseFailAlloc_1639_;
goto v_reusejp_1637_;
}
v_reusejp_1637_:
{
return v___x_1638_;
}
}
}
else
{
lean_object* v___x_1641_; lean_object* v___x_1643_; 
lean_dec_ref_known(v___x_1632_, 1);
v___x_1641_ = lp_leanfran_x2dcpp_Leanfran_Config_json(v_snd_1562_);
if (v_isShared_1572_ == 0)
{
lean_ctor_set(v___x_1571_, 1, v___x_1641_);
lean_ctor_set(v___x_1571_, 0, v___x_1563_);
v___x_1643_ = v___x_1571_;
goto v_reusejp_1642_;
}
else
{
lean_object* v_reuseFailAlloc_1644_; 
v_reuseFailAlloc_1644_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1644_, 0, v___x_1563_);
lean_ctor_set(v_reuseFailAlloc_1644_, 1, v___x_1641_);
v___x_1643_ = v_reuseFailAlloc_1644_;
goto v_reusejp_1642_;
}
v_reusejp_1642_:
{
v_a_1576_ = v___x_1643_;
goto v___jp_1575_;
}
}
}
}
else
{
lean_object* v_ref_1645_; 
lean_dec_ref_known(v_val_1616_, 1);
lean_del_object(v___x_1571_);
v_ref_1645_ = lean_ctor_get(v_snd_1562_, 0);
lean_inc(v_ref_1645_);
lean_dec(v_snd_1562_);
v___y_1593_ = v_ref_1645_;
goto v___jp_1592_;
}
}
else
{
lean_dec(v_val_1616_);
lean_del_object(v___x_1571_);
goto v___jp_1614_;
}
}
v___jp_1575_:
{
size_t v___x_1577_; size_t v___x_1578_; lean_object* v___x_1579_; 
v___x_1577_ = ((size_t)1ULL);
v___x_1578_ = lean_usize_add(v_i_1555_, v___x_1577_);
v___x_1579_ = lean_array_uset(v_bs_x27_1574_, v_i_1555_, v_a_1576_);
v_i_1555_ = v___x_1578_;
v_bs_1556_ = v___x_1579_;
goto _start;
}
v___jp_1581_:
{
if (lean_obj_tag(v___y_1582_) == 0)
{
lean_object* v_a_1583_; lean_object* v___x_1585_; uint8_t v_isShared_1586_; uint8_t v_isSharedCheck_1590_; 
lean_dec_ref(v_bs_x27_1574_);
lean_dec_ref(v_languages_1553_);
v_a_1583_ = lean_ctor_get(v___y_1582_, 0);
v_isSharedCheck_1590_ = !lean_is_exclusive(v___y_1582_);
if (v_isSharedCheck_1590_ == 0)
{
v___x_1585_ = v___y_1582_;
v_isShared_1586_ = v_isSharedCheck_1590_;
goto v_resetjp_1584_;
}
else
{
lean_inc(v_a_1583_);
lean_dec(v___y_1582_);
v___x_1585_ = lean_box(0);
v_isShared_1586_ = v_isSharedCheck_1590_;
goto v_resetjp_1584_;
}
v_resetjp_1584_:
{
lean_object* v___x_1588_; 
if (v_isShared_1586_ == 0)
{
v___x_1588_ = v___x_1585_;
goto v_reusejp_1587_;
}
else
{
lean_object* v_reuseFailAlloc_1589_; 
v_reuseFailAlloc_1589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1589_, 0, v_a_1583_);
v___x_1588_ = v_reuseFailAlloc_1589_;
goto v_reusejp_1587_;
}
v_reusejp_1587_:
{
return v___x_1588_;
}
}
}
else
{
lean_object* v_a_1591_; 
v_a_1591_ = lean_ctor_get(v___y_1582_, 0);
lean_inc(v_a_1591_);
lean_dec_ref_known(v___y_1582_, 1);
v_a_1576_ = v_a_1591_;
goto v___jp_1575_;
}
}
v___jp_1592_:
{
lean_object* v___x_1594_; lean_object* v___x_1595_; lean_object* v___x_1596_; lean_object* v___x_1597_; lean_object* v___x_1598_; lean_object* v___x_1599_; lean_object* v___x_1600_; lean_object* v___x_1601_; 
v___x_1594_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1595_ = lean_string_append(v___x_1594_, v___x_1563_);
v___x_1596_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__0));
v___x_1597_ = lean_string_append(v___x_1595_, v___x_1596_);
v___x_1598_ = lean_string_append(v___x_1597_, v___x_1563_);
lean_dec_ref(v___x_1563_);
v___x_1599_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_table_x3f___closed__1));
v___x_1600_ = lean_string_append(v___x_1598_, v___x_1599_);
v___x_1601_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1593_, v___x_1600_, v___y_1557_);
lean_dec_ref(v___x_1600_);
lean_dec(v___y_1593_);
v___y_1582_ = v___x_1601_;
goto v___jp_1581_;
}
v___jp_1602_:
{
lean_object* v___x_1604_; lean_object* v___x_1605_; lean_object* v___x_1606_; lean_object* v___x_1607_; lean_object* v___x_1608_; lean_object* v___x_1609_; lean_object* v___x_1610_; lean_object* v___x_1611_; lean_object* v___x_1612_; lean_object* v___x_1613_; 
v___x_1604_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Config_known_spec__0___closed__1));
v___x_1605_ = lean_string_append(v___x_1604_, v___x_1563_);
v___x_1606_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__1));
v___x_1607_ = lean_string_append(v___x_1605_, v___x_1606_);
v___x_1608_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___closed__2));
lean_inc_ref(v_languages_1553_);
v___x_1609_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__0(v_sz_1566_, v___x_1567_, v_languages_1553_);
v___x_1610_ = lean_array_to_list(v___x_1609_);
v___x_1611_ = l_String_intercalate(v___x_1608_, v___x_1610_);
v___x_1612_ = lean_string_append(v___x_1607_, v___x_1611_);
lean_dec_ref(v___x_1611_);
v___x_1613_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(v___x_1563_, v___y_1603_, v___x_1612_, v___y_1557_);
lean_dec_ref(v___x_1612_);
lean_dec(v___y_1603_);
lean_dec_ref(v___x_1563_);
v___y_1582_ = v___x_1613_;
goto v___jp_1581_;
}
v___jp_1614_:
{
lean_object* v_ref_1615_; 
v_ref_1615_ = lean_ctor_get(v_snd_1562_, 0);
lean_inc(v_ref_1615_);
lean_dec(v_snd_1562_);
v___y_1603_ = v_ref_1615_;
goto v___jp_1602_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4___boxed(lean_object* v_languages_1648_, lean_object* v_sz_1649_, lean_object* v_i_1650_, lean_object* v_bs_1651_, lean_object* v___y_1652_){
_start:
{
size_t v_sz_boxed_1653_; size_t v_i_boxed_1654_; lean_object* v_res_1655_; 
v_sz_boxed_1653_ = lean_unbox_usize(v_sz_1649_);
lean_dec(v_sz_1649_);
v_i_boxed_1654_ = lean_unbox_usize(v_i_1650_);
lean_dec(v_i_1650_);
v_res_1655_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4(v_languages_1648_, v_sz_boxed_1653_, v_i_boxed_1654_, v_bs_1651_, v___y_1652_);
lean_dec_ref(v___y_1652_);
return v_res_1655_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable(lean_object* v_languages_1663_, lean_object* v_table_1664_, lean_object* v_a_1665_){
_start:
{
lean_object* v___x_1666_; lean_object* v___x_1667_; 
v___x_1666_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__1));
v___x_1667_ = lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(v_table_1664_, v___x_1666_, v_a_1665_);
if (lean_obj_tag(v___x_1667_) == 0)
{
lean_object* v_a_1668_; lean_object* v___x_1670_; uint8_t v_isShared_1671_; uint8_t v_isSharedCheck_1675_; 
lean_dec_ref(v_languages_1663_);
v_a_1668_ = lean_ctor_get(v___x_1667_, 0);
v_isSharedCheck_1675_ = !lean_is_exclusive(v___x_1667_);
if (v_isSharedCheck_1675_ == 0)
{
v___x_1670_ = v___x_1667_;
v_isShared_1671_ = v_isSharedCheck_1675_;
goto v_resetjp_1669_;
}
else
{
lean_inc(v_a_1668_);
lean_dec(v___x_1667_);
v___x_1670_ = lean_box(0);
v_isShared_1671_ = v_isSharedCheck_1675_;
goto v_resetjp_1669_;
}
v_resetjp_1669_:
{
lean_object* v___x_1673_; 
if (v_isShared_1671_ == 0)
{
v___x_1673_ = v___x_1670_;
goto v_reusejp_1672_;
}
else
{
lean_object* v_reuseFailAlloc_1674_; 
v_reuseFailAlloc_1674_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1674_, 0, v_a_1668_);
v___x_1673_ = v_reuseFailAlloc_1674_;
goto v_reusejp_1672_;
}
v_reusejp_1672_:
{
return v___x_1673_;
}
}
}
else
{
lean_object* v_a_1676_; 
v_a_1676_ = lean_ctor_get(v___x_1667_, 0);
lean_inc(v_a_1676_);
lean_dec_ref_known(v___x_1667_, 1);
if (lean_obj_tag(v_a_1676_) == 1)
{
lean_object* v_val_1677_; lean_object* v_snd_1678_; lean_object* v_items_1679_; size_t v_sz_1680_; size_t v___x_1681_; lean_object* v___x_1682_; 
v_val_1677_ = lean_ctor_get(v_a_1676_, 0);
lean_inc(v_val_1677_);
lean_dec_ref_known(v_a_1676_, 1);
v_snd_1678_ = lean_ctor_get(v_val_1677_, 1);
lean_inc(v_snd_1678_);
lean_dec(v_val_1677_);
v_items_1679_ = lean_ctor_get(v_snd_1678_, 0);
lean_inc_ref(v_items_1679_);
lean_dec(v_snd_1678_);
v_sz_1680_ = lean_array_size(v_items_1679_);
v___x_1681_ = ((size_t)0ULL);
v___x_1682_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_embedTable_spec__4(v_languages_1663_, v_sz_1680_, v___x_1681_, v_items_1679_, v_a_1665_);
return v___x_1682_;
}
else
{
lean_object* v___x_1683_; 
lean_dec(v_a_1676_);
lean_dec_ref(v_languages_1663_);
v___x_1683_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___closed__3));
return v___x_1683_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable___boxed(lean_object* v_languages_1684_, lean_object* v_table_1685_, lean_object* v_a_1686_){
_start:
{
lean_object* v_res_1687_; 
v_res_1687_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable(v_languages_1684_, v_table_1685_, v_a_1686_);
lean_dec_ref(v_a_1686_);
return v_res_1687_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0(size_t v_sz_1694_, size_t v_i_1695_, lean_object* v_bs_1696_, lean_object* v___y_1697_){
_start:
{
uint8_t v___x_1698_; 
v___x_1698_ = lean_usize_dec_lt(v_i_1695_, v_sz_1694_);
if (v___x_1698_ == 0)
{
lean_object* v___x_1699_; 
v___x_1699_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1699_, 0, v_bs_1696_);
return v___x_1699_;
}
else
{
lean_object* v_v_1700_; lean_object* v_fst_1701_; lean_object* v_snd_1702_; lean_object* v___x_1704_; uint8_t v_isShared_1705_; uint8_t v_isSharedCheck_1736_; 
v_v_1700_ = lean_array_uget(v_bs_1696_, v_i_1695_);
v_fst_1701_ = lean_ctor_get(v_v_1700_, 0);
v_snd_1702_ = lean_ctor_get(v_v_1700_, 1);
v_isSharedCheck_1736_ = !lean_is_exclusive(v_v_1700_);
if (v_isSharedCheck_1736_ == 0)
{
v___x_1704_ = v_v_1700_;
v_isShared_1705_ = v_isSharedCheck_1736_;
goto v_resetjp_1703_;
}
else
{
lean_inc(v_snd_1702_);
lean_inc(v_fst_1701_);
lean_dec(v_v_1700_);
v___x_1704_ = lean_box(0);
v_isShared_1705_ = v_isSharedCheck_1736_;
goto v_resetjp_1703_;
}
v_resetjp_1703_:
{
lean_object* v___x_1706_; lean_object* v___x_1707_; 
v___x_1706_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__1));
lean_inc(v_snd_1702_);
v___x_1707_ = lp_leanfran_x2dcpp_Leanfran_Config_string(v_fst_1701_, v_snd_1702_, v___x_1706_, v___y_1697_);
if (lean_obj_tag(v___x_1707_) == 0)
{
lean_object* v_a_1708_; lean_object* v___x_1710_; uint8_t v_isShared_1711_; uint8_t v_isSharedCheck_1715_; 
lean_del_object(v___x_1704_);
lean_dec(v_snd_1702_);
lean_dec(v_fst_1701_);
lean_dec_ref(v_bs_1696_);
v_a_1708_ = lean_ctor_get(v___x_1707_, 0);
v_isSharedCheck_1715_ = !lean_is_exclusive(v___x_1707_);
if (v_isSharedCheck_1715_ == 0)
{
v___x_1710_ = v___x_1707_;
v_isShared_1711_ = v_isSharedCheck_1715_;
goto v_resetjp_1709_;
}
else
{
lean_inc(v_a_1708_);
lean_dec(v___x_1707_);
v___x_1710_ = lean_box(0);
v_isShared_1711_ = v_isSharedCheck_1715_;
goto v_resetjp_1709_;
}
v_resetjp_1709_:
{
lean_object* v___x_1713_; 
if (v_isShared_1711_ == 0)
{
v___x_1713_ = v___x_1710_;
goto v_reusejp_1712_;
}
else
{
lean_object* v_reuseFailAlloc_1714_; 
v_reuseFailAlloc_1714_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1714_, 0, v_a_1708_);
v___x_1713_ = v_reuseFailAlloc_1714_;
goto v_reusejp_1712_;
}
v_reusejp_1712_:
{
return v___x_1713_;
}
}
}
else
{
lean_object* v___x_1716_; lean_object* v___x_1717_; 
lean_dec_ref_known(v___x_1707_, 1);
v___x_1716_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___closed__3));
lean_inc(v_snd_1702_);
v___x_1717_ = lp_leanfran_x2dcpp_Leanfran_Config_string_x3f(v_snd_1702_, v___x_1716_, v___y_1697_);
if (lean_obj_tag(v___x_1717_) == 0)
{
lean_object* v_a_1718_; lean_object* v___x_1720_; uint8_t v_isShared_1721_; uint8_t v_isSharedCheck_1725_; 
lean_del_object(v___x_1704_);
lean_dec(v_snd_1702_);
lean_dec(v_fst_1701_);
lean_dec_ref(v_bs_1696_);
v_a_1718_ = lean_ctor_get(v___x_1717_, 0);
v_isSharedCheck_1725_ = !lean_is_exclusive(v___x_1717_);
if (v_isSharedCheck_1725_ == 0)
{
v___x_1720_ = v___x_1717_;
v_isShared_1721_ = v_isSharedCheck_1725_;
goto v_resetjp_1719_;
}
else
{
lean_inc(v_a_1718_);
lean_dec(v___x_1717_);
v___x_1720_ = lean_box(0);
v_isShared_1721_ = v_isSharedCheck_1725_;
goto v_resetjp_1719_;
}
v_resetjp_1719_:
{
lean_object* v___x_1723_; 
if (v_isShared_1721_ == 0)
{
v___x_1723_ = v___x_1720_;
goto v_reusejp_1722_;
}
else
{
lean_object* v_reuseFailAlloc_1724_; 
v_reuseFailAlloc_1724_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1724_, 0, v_a_1718_);
v___x_1723_ = v_reuseFailAlloc_1724_;
goto v_reusejp_1722_;
}
v_reusejp_1722_:
{
return v___x_1723_;
}
}
}
else
{
lean_object* v___x_1726_; lean_object* v_bs_x27_1727_; lean_object* v___x_1729_; 
lean_dec_ref_known(v___x_1717_, 1);
v___x_1726_ = lean_unsigned_to_nat(0u);
v_bs_x27_1727_ = lean_array_uset(v_bs_1696_, v_i_1695_, v___x_1726_);
if (v_isShared_1705_ == 0)
{
lean_ctor_set_tag(v___x_1704_, 6);
v___x_1729_ = v___x_1704_;
goto v_reusejp_1728_;
}
else
{
lean_object* v_reuseFailAlloc_1735_; 
v_reuseFailAlloc_1735_ = lean_alloc_ctor(6, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1735_, 0, v_fst_1701_);
lean_ctor_set(v_reuseFailAlloc_1735_, 1, v_snd_1702_);
v___x_1729_ = v_reuseFailAlloc_1735_;
goto v_reusejp_1728_;
}
v_reusejp_1728_:
{
lean_object* v___x_1730_; size_t v___x_1731_; size_t v___x_1732_; lean_object* v___x_1733_; 
v___x_1730_ = lp_leanfran_x2dcpp_Leanfran_Config_json(v___x_1729_);
v___x_1731_ = ((size_t)1ULL);
v___x_1732_ = lean_usize_add(v_i_1695_, v___x_1731_);
v___x_1733_ = lean_array_uset(v_bs_x27_1727_, v_i_1695_, v___x_1730_);
v_i_1695_ = v___x_1732_;
v_bs_1696_ = v___x_1733_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0___boxed(lean_object* v_sz_1737_, lean_object* v_i_1738_, lean_object* v_bs_1739_, lean_object* v___y_1740_){
_start:
{
size_t v_sz_boxed_1741_; size_t v_i_boxed_1742_; lean_object* v_res_1743_; 
v_sz_boxed_1741_ = lean_unbox_usize(v_sz_1737_);
lean_dec(v_sz_1737_);
v_i_boxed_1742_ = lean_unbox_usize(v_i_1738_);
lean_dec(v_i_1738_);
v_res_1743_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0(v_sz_boxed_1741_, v_i_boxed_1742_, v_bs_1739_, v___y_1740_);
lean_dec_ref(v___y_1740_);
return v_res_1743_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables(lean_object* v_table_1747_, lean_object* v_a_1748_){
_start:
{
lean_object* v___x_1749_; lean_object* v___x_1750_; 
v___x_1749_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__1));
v___x_1750_ = lp_leanfran_x2dcpp_Leanfran_Config_tables(v_table_1747_, v___x_1749_, v_a_1748_);
if (lean_obj_tag(v___x_1750_) == 0)
{
lean_object* v_a_1751_; lean_object* v___x_1753_; uint8_t v_isShared_1754_; uint8_t v_isSharedCheck_1758_; 
v_a_1751_ = lean_ctor_get(v___x_1750_, 0);
v_isSharedCheck_1758_ = !lean_is_exclusive(v___x_1750_);
if (v_isSharedCheck_1758_ == 0)
{
v___x_1753_ = v___x_1750_;
v_isShared_1754_ = v_isSharedCheck_1758_;
goto v_resetjp_1752_;
}
else
{
lean_inc(v_a_1751_);
lean_dec(v___x_1750_);
v___x_1753_ = lean_box(0);
v_isShared_1754_ = v_isSharedCheck_1758_;
goto v_resetjp_1752_;
}
v_resetjp_1752_:
{
lean_object* v___x_1756_; 
if (v_isShared_1754_ == 0)
{
v___x_1756_ = v___x_1753_;
goto v_reusejp_1755_;
}
else
{
lean_object* v_reuseFailAlloc_1757_; 
v_reuseFailAlloc_1757_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1757_, 0, v_a_1751_);
v___x_1756_ = v_reuseFailAlloc_1757_;
goto v_reusejp_1755_;
}
v_reusejp_1755_:
{
return v___x_1756_;
}
}
}
else
{
lean_object* v_a_1759_; size_t v_sz_1760_; size_t v___x_1761_; lean_object* v___x_1762_; 
v_a_1759_ = lean_ctor_get(v___x_1750_, 0);
lean_inc(v_a_1759_);
lean_dec_ref_known(v___x_1750_, 1);
v_sz_1760_ = lean_array_size(v_a_1759_);
v___x_1761_ = ((size_t)0ULL);
v___x_1762_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Config_0__Leanfran_Config_requireTables_spec__0(v_sz_1760_, v___x_1761_, v_a_1759_, v_a_1748_);
return v___x_1762_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___boxed(lean_object* v_table_1763_, lean_object* v_a_1764_){
_start:
{
lean_object* v_res_1765_; 
v_res_1765_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables(v_table_1763_, v_a_1764_);
lean_dec_ref(v_a_1764_);
return v_res_1765_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check(lean_object* v_table_1777_, lean_object* v_a_1778_){
_start:
{
lean_object* v___y_1780_; lean_object* v___y_1781_; lean_object* v___x_1784_; lean_object* v___x_1785_; 
v___x_1784_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__2));
v___x_1785_ = lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(v_table_1777_, v___x_1784_, v_a_1778_);
if (lean_obj_tag(v___x_1785_) == 0)
{
lean_object* v_a_1786_; lean_object* v___x_1788_; uint8_t v_isShared_1789_; uint8_t v_isSharedCheck_1793_; 
v_a_1786_ = lean_ctor_get(v___x_1785_, 0);
v_isSharedCheck_1793_ = !lean_is_exclusive(v___x_1785_);
if (v_isSharedCheck_1793_ == 0)
{
v___x_1788_ = v___x_1785_;
v_isShared_1789_ = v_isSharedCheck_1793_;
goto v_resetjp_1787_;
}
else
{
lean_inc(v_a_1786_);
lean_dec(v___x_1785_);
v___x_1788_ = lean_box(0);
v_isShared_1789_ = v_isSharedCheck_1793_;
goto v_resetjp_1787_;
}
v_resetjp_1787_:
{
lean_object* v___x_1791_; 
if (v_isShared_1789_ == 0)
{
v___x_1791_ = v___x_1788_;
goto v_reusejp_1790_;
}
else
{
lean_object* v_reuseFailAlloc_1792_; 
v_reuseFailAlloc_1792_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1792_, 0, v_a_1786_);
v___x_1791_ = v_reuseFailAlloc_1792_;
goto v_reusejp_1790_;
}
v_reusejp_1790_:
{
return v___x_1791_;
}
}
}
else
{
lean_object* v_a_1794_; 
v_a_1794_ = lean_ctor_get(v___x_1785_, 0);
lean_inc(v_a_1794_);
lean_dec_ref_known(v___x_1785_, 1);
if (lean_obj_tag(v_a_1794_) == 1)
{
lean_object* v_val_1795_; lean_object* v_snd_1796_; lean_object* v___x_1797_; lean_object* v___x_1798_; 
v_val_1795_ = lean_ctor_get(v_a_1794_, 0);
lean_inc(v_val_1795_);
lean_dec_ref_known(v_a_1794_, 1);
v_snd_1796_ = lean_ctor_get(v_val_1795_, 1);
lean_inc(v_snd_1796_);
lean_dec(v_val_1795_);
v___x_1797_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__3));
v___x_1798_ = lp_leanfran_x2dcpp_Leanfran_Config_known(v_snd_1796_, v___x_1797_, v_a_1778_);
if (lean_obj_tag(v___x_1798_) == 0)
{
lean_object* v_a_1799_; lean_object* v___x_1801_; uint8_t v_isShared_1802_; uint8_t v_isSharedCheck_1806_; 
lean_dec(v_snd_1796_);
v_a_1799_ = lean_ctor_get(v___x_1798_, 0);
v_isSharedCheck_1806_ = !lean_is_exclusive(v___x_1798_);
if (v_isSharedCheck_1806_ == 0)
{
v___x_1801_ = v___x_1798_;
v_isShared_1802_ = v_isSharedCheck_1806_;
goto v_resetjp_1800_;
}
else
{
lean_inc(v_a_1799_);
lean_dec(v___x_1798_);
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
v_reuseFailAlloc_1805_ = lean_alloc_ctor(0, 1, 0);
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
else
{
lean_object* v___x_1808_; uint8_t v_isShared_1809_; uint8_t v_isSharedCheck_1826_; 
v_isSharedCheck_1826_ = !lean_is_exclusive(v___x_1798_);
if (v_isSharedCheck_1826_ == 0)
{
lean_object* v_unused_1827_; 
v_unused_1827_ = lean_ctor_get(v___x_1798_, 0);
lean_dec(v_unused_1827_);
v___x_1808_ = v___x_1798_;
v_isShared_1809_ = v_isSharedCheck_1826_;
goto v_resetjp_1807_;
}
else
{
lean_dec(v___x_1798_);
v___x_1808_ = lean_box(0);
v_isShared_1809_ = v_isSharedCheck_1826_;
goto v_resetjp_1807_;
}
v_resetjp_1807_:
{
lean_object* v___x_1810_; lean_object* v___x_1811_; lean_object* v___x_1812_; 
v___x_1810_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
v___x_1811_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables___closed__1));
v___x_1812_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_1810_, v___x_1811_, v_snd_1796_);
if (lean_obj_tag(v___x_1812_) == 0)
{
lean_object* v___x_1813_; 
lean_del_object(v___x_1808_);
v___x_1813_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__4));
return v___x_1813_;
}
else
{
lean_object* v_val_1814_; lean_object* v_snd_1815_; lean_object* v___y_1817_; 
v_val_1814_ = lean_ctor_get(v___x_1812_, 0);
lean_inc(v_val_1814_);
lean_dec_ref_known(v___x_1812_, 1);
v_snd_1815_ = lean_ctor_get(v_val_1814_, 1);
lean_inc(v_snd_1815_);
lean_dec(v_val_1814_);
if (lean_obj_tag(v_snd_1815_) == 0)
{
lean_object* v_s_1819_; lean_object* v___x_1820_; uint8_t v___x_1821_; 
v_s_1819_ = lean_ctor_get(v_snd_1815_, 1);
v___x_1820_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__5));
v___x_1821_ = lean_string_dec_eq(v_s_1819_, v___x_1820_);
if (v___x_1821_ == 0)
{
lean_del_object(v___x_1808_);
v___y_1817_ = v_a_1778_;
goto v___jp_1816_;
}
else
{
lean_object* v___x_1822_; lean_object* v___x_1824_; 
lean_dec_ref_known(v_snd_1815_, 2);
v___x_1822_ = lean_box(v___x_1821_);
if (v_isShared_1809_ == 0)
{
lean_ctor_set(v___x_1808_, 0, v___x_1822_);
v___x_1824_ = v___x_1808_;
goto v_reusejp_1823_;
}
else
{
lean_object* v_reuseFailAlloc_1825_; 
v_reuseFailAlloc_1825_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1825_, 0, v___x_1822_);
v___x_1824_ = v_reuseFailAlloc_1825_;
goto v_reusejp_1823_;
}
v_reusejp_1823_:
{
return v___x_1824_;
}
}
}
else
{
lean_del_object(v___x_1808_);
v___y_1817_ = v_a_1778_;
goto v___jp_1816_;
}
v___jp_1816_:
{
lean_object* v_ref_1818_; 
v_ref_1818_ = lean_ctor_get(v_snd_1815_, 0);
lean_inc(v_ref_1818_);
lean_dec(v_snd_1815_);
v___y_1780_ = v___y_1817_;
v___y_1781_ = v_ref_1818_;
goto v___jp_1779_;
}
}
}
}
}
else
{
lean_object* v___x_1828_; 
lean_dec(v_a_1794_);
v___x_1828_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__4));
return v___x_1828_;
}
}
v___jp_1779_:
{
lean_object* v___x_1782_; lean_object* v___x_1783_; 
v___x_1782_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___closed__0));
v___x_1783_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1781_, v___x_1782_, v___y_1780_);
lean_dec(v___y_1781_);
return v___x_1783_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check___boxed(lean_object* v_table_1829_, lean_object* v_a_1830_){
_start:
{
lean_object* v_res_1831_; 
v_res_1831_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check(v_table_1829_, v_a_1830_);
lean_dec_ref(v_a_1830_);
return v_res_1831_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake(lean_object* v_table_1843_, lean_object* v_a_1844_){
_start:
{
lean_object* v___y_1846_; lean_object* v___x_1849_; lean_object* v___x_1850_; 
v___x_1849_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__2));
v___x_1850_ = lp_leanfran_x2dcpp_Leanfran_Config_table_x3f(v_table_1843_, v___x_1849_, v_a_1844_);
if (lean_obj_tag(v___x_1850_) == 0)
{
lean_object* v_a_1851_; lean_object* v___x_1853_; uint8_t v_isShared_1854_; uint8_t v_isSharedCheck_1858_; 
v_a_1851_ = lean_ctor_get(v___x_1850_, 0);
v_isSharedCheck_1858_ = !lean_is_exclusive(v___x_1850_);
if (v_isSharedCheck_1858_ == 0)
{
v___x_1853_ = v___x_1850_;
v_isShared_1854_ = v_isSharedCheck_1858_;
goto v_resetjp_1852_;
}
else
{
lean_inc(v_a_1851_);
lean_dec(v___x_1850_);
v___x_1853_ = lean_box(0);
v_isShared_1854_ = v_isSharedCheck_1858_;
goto v_resetjp_1852_;
}
v_resetjp_1852_:
{
lean_object* v___x_1856_; 
if (v_isShared_1854_ == 0)
{
v___x_1856_ = v___x_1853_;
goto v_reusejp_1855_;
}
else
{
lean_object* v_reuseFailAlloc_1857_; 
v_reuseFailAlloc_1857_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1857_, 0, v_a_1851_);
v___x_1856_ = v_reuseFailAlloc_1857_;
goto v_reusejp_1855_;
}
v_reusejp_1855_:
{
return v___x_1856_;
}
}
}
else
{
lean_object* v_a_1859_; 
v_a_1859_ = lean_ctor_get(v___x_1850_, 0);
lean_inc(v_a_1859_);
lean_dec_ref_known(v___x_1850_, 1);
if (lean_obj_tag(v_a_1859_) == 1)
{
lean_object* v_val_1860_; lean_object* v_snd_1861_; lean_object* v___x_1862_; lean_object* v___x_1863_; 
v_val_1860_ = lean_ctor_get(v_a_1859_, 0);
lean_inc(v_val_1860_);
lean_dec_ref_known(v_a_1859_, 1);
v_snd_1861_ = lean_ctor_get(v_val_1860_, 1);
lean_inc(v_snd_1861_);
lean_dec(v_val_1860_);
v___x_1862_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__4));
v___x_1863_ = lp_leanfran_x2dcpp_Leanfran_Config_known(v_snd_1861_, v___x_1862_, v_a_1844_);
if (lean_obj_tag(v___x_1863_) == 0)
{
lean_object* v_a_1864_; lean_object* v___x_1866_; uint8_t v_isShared_1867_; uint8_t v_isSharedCheck_1871_; 
lean_dec(v_snd_1861_);
v_a_1864_ = lean_ctor_get(v___x_1863_, 0);
v_isSharedCheck_1871_ = !lean_is_exclusive(v___x_1863_);
if (v_isSharedCheck_1871_ == 0)
{
v___x_1866_ = v___x_1863_;
v_isShared_1867_ = v_isSharedCheck_1871_;
goto v_resetjp_1865_;
}
else
{
lean_inc(v_a_1864_);
lean_dec(v___x_1863_);
v___x_1866_ = lean_box(0);
v_isShared_1867_ = v_isSharedCheck_1871_;
goto v_resetjp_1865_;
}
v_resetjp_1865_:
{
lean_object* v___x_1869_; 
if (v_isShared_1867_ == 0)
{
v___x_1869_ = v___x_1866_;
goto v_reusejp_1868_;
}
else
{
lean_object* v_reuseFailAlloc_1870_; 
v_reuseFailAlloc_1870_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1870_, 0, v_a_1864_);
v___x_1869_ = v_reuseFailAlloc_1870_;
goto v_reusejp_1868_;
}
v_reusejp_1868_:
{
return v___x_1869_;
}
}
}
else
{
lean_object* v___x_1873_; uint8_t v_isShared_1874_; uint8_t v_isSharedCheck_1908_; 
v_isSharedCheck_1908_ = !lean_is_exclusive(v___x_1863_);
if (v_isSharedCheck_1908_ == 0)
{
lean_object* v_unused_1909_; 
v_unused_1909_ = lean_ctor_get(v___x_1863_, 0);
lean_dec(v_unused_1909_);
v___x_1873_ = v___x_1863_;
v_isShared_1874_ = v_isSharedCheck_1908_;
goto v_resetjp_1872_;
}
else
{
lean_dec(v___x_1863_);
v___x_1873_ = lean_box(0);
v_isShared_1874_ = v_isSharedCheck_1908_;
goto v_resetjp_1872_;
}
v_resetjp_1872_:
{
lean_object* v___x_1875_; lean_object* v___x_1876_; lean_object* v___x_1877_; 
v___x_1875_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
v___x_1876_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__5));
v___x_1877_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_1875_, v___x_1876_, v_snd_1861_);
if (lean_obj_tag(v___x_1877_) == 0)
{
lean_object* v___x_1878_; 
lean_del_object(v___x_1873_);
v___x_1878_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2));
return v___x_1878_;
}
else
{
lean_object* v_val_1879_; lean_object* v___x_1881_; uint8_t v_isShared_1882_; uint8_t v_isSharedCheck_1907_; 
v_val_1879_ = lean_ctor_get(v___x_1877_, 0);
v_isSharedCheck_1907_ = !lean_is_exclusive(v___x_1877_);
if (v_isSharedCheck_1907_ == 0)
{
v___x_1881_ = v___x_1877_;
v_isShared_1882_ = v_isSharedCheck_1907_;
goto v_resetjp_1880_;
}
else
{
lean_inc(v_val_1879_);
lean_dec(v___x_1877_);
v___x_1881_ = lean_box(0);
v_isShared_1882_ = v_isSharedCheck_1907_;
goto v_resetjp_1880_;
}
v_resetjp_1880_:
{
lean_object* v_snd_1883_; 
v_snd_1883_ = lean_ctor_get(v_val_1879_, 1);
lean_inc(v_snd_1883_);
lean_dec(v_val_1879_);
if (lean_obj_tag(v_snd_1883_) == 0)
{
lean_object* v_ref_1884_; lean_object* v_s_1885_; lean_object* v___x_1893_; lean_object* v___x_1894_; uint8_t v___x_1895_; 
v_ref_1884_ = lean_ctor_get(v_snd_1883_, 0);
lean_inc(v_ref_1884_);
v_s_1885_ = lean_ctor_get(v_snd_1883_, 1);
lean_inc_ref(v_s_1885_);
lean_dec_ref_known(v_snd_1883_, 2);
v___x_1893_ = lean_string_utf8_byte_size(v_s_1885_);
v___x_1894_ = lean_unsigned_to_nat(0u);
v___x_1895_ = lean_nat_dec_eq(v___x_1893_, v___x_1894_);
if (v___x_1895_ == 0)
{
lean_dec(v_ref_1884_);
goto v___jp_1886_;
}
else
{
lean_object* v___x_1896_; lean_object* v___x_1897_; lean_object* v_a_1898_; lean_object* v___x_1900_; uint8_t v_isShared_1901_; uint8_t v_isSharedCheck_1905_; 
lean_dec_ref(v_s_1885_);
lean_del_object(v___x_1881_);
lean_del_object(v___x_1873_);
v___x_1896_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__6));
v___x_1897_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v_ref_1884_, v___x_1896_, v_a_1844_);
lean_dec(v_ref_1884_);
v_a_1898_ = lean_ctor_get(v___x_1897_, 0);
v_isSharedCheck_1905_ = !lean_is_exclusive(v___x_1897_);
if (v_isSharedCheck_1905_ == 0)
{
v___x_1900_ = v___x_1897_;
v_isShared_1901_ = v_isSharedCheck_1905_;
goto v_resetjp_1899_;
}
else
{
lean_inc(v_a_1898_);
lean_dec(v___x_1897_);
v___x_1900_ = lean_box(0);
v_isShared_1901_ = v_isSharedCheck_1905_;
goto v_resetjp_1899_;
}
v_resetjp_1899_:
{
lean_object* v___x_1903_; 
if (v_isShared_1901_ == 0)
{
v___x_1903_ = v___x_1900_;
goto v_reusejp_1902_;
}
else
{
lean_object* v_reuseFailAlloc_1904_; 
v_reuseFailAlloc_1904_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1904_, 0, v_a_1898_);
v___x_1903_ = v_reuseFailAlloc_1904_;
goto v_reusejp_1902_;
}
v_reusejp_1902_:
{
return v___x_1903_;
}
}
}
v___jp_1886_:
{
lean_object* v___x_1888_; 
if (v_isShared_1882_ == 0)
{
lean_ctor_set(v___x_1881_, 0, v_s_1885_);
v___x_1888_ = v___x_1881_;
goto v_reusejp_1887_;
}
else
{
lean_object* v_reuseFailAlloc_1892_; 
v_reuseFailAlloc_1892_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1892_, 0, v_s_1885_);
v___x_1888_ = v_reuseFailAlloc_1892_;
goto v_reusejp_1887_;
}
v_reusejp_1887_:
{
lean_object* v___x_1890_; 
if (v_isShared_1874_ == 0)
{
lean_ctor_set(v___x_1873_, 0, v___x_1888_);
v___x_1890_ = v___x_1873_;
goto v_reusejp_1889_;
}
else
{
lean_object* v_reuseFailAlloc_1891_; 
v_reuseFailAlloc_1891_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1891_, 0, v___x_1888_);
v___x_1890_ = v_reuseFailAlloc_1891_;
goto v_reusejp_1889_;
}
v_reusejp_1889_:
{
return v___x_1890_;
}
}
}
}
else
{
lean_object* v_ref_1906_; 
lean_del_object(v___x_1881_);
lean_del_object(v___x_1873_);
v_ref_1906_ = lean_ctor_get(v_snd_1883_, 0);
lean_inc(v_ref_1906_);
lean_dec(v_snd_1883_);
v___y_1846_ = v_ref_1906_;
goto v___jp_1845_;
}
}
}
}
}
}
else
{
lean_object* v___x_1910_; 
lean_dec(v_a_1859_);
v___x_1910_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__2));
return v___x_1910_;
}
}
v___jp_1845_:
{
lean_object* v___x_1847_; lean_object* v___x_1848_; 
v___x_1847_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___closed__0));
v___x_1848_ = lp_leanfran_x2dcpp_Leanfran_Config_failAt___redArg(v___y_1846_, v___x_1847_, v_a_1844_);
lean_dec(v___y_1846_);
return v___x_1848_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake___boxed(lean_object* v_table_1911_, lean_object* v_a_1912_){
_start:
{
lean_object* v_res_1913_; 
v_res_1913_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake(v_table_1911_, v_a_1912_);
lean_dec_ref(v_a_1912_);
return v_res_1913_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg(lean_object* v_table_1917_, lean_object* v_as_x27_1918_, lean_object* v_b_1919_, lean_object* v___y_1920_){
_start:
{
if (lean_obj_tag(v_as_x27_1918_) == 0)
{
lean_object* v___x_1921_; 
lean_dec_ref(v_table_1917_);
v___x_1921_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1921_, 0, v_b_1919_);
return v___x_1921_;
}
else
{
lean_object* v_head_1922_; lean_object* v_tail_1923_; lean_object* v_fst_1924_; lean_object* v_snd_1925_; lean_object* v___x_1926_; lean_object* v___y_1928_; lean_object* v___x_1937_; lean_object* v___x_1938_; lean_object* v___x_1939_; lean_object* v___x_1940_; 
v_head_1922_ = lean_ctor_get(v_as_x27_1918_, 0);
v_tail_1923_ = lean_ctor_get(v_as_x27_1918_, 1);
v_fst_1924_ = lean_ctor_get(v_head_1922_, 0);
v_snd_1925_ = lean_ctor_get(v_head_1922_, 1);
v___x_1926_ = lean_box(0);
v___x_1937_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_string_x3f___closed__1));
v___x_1938_ = lean_box(0);
lean_inc(v_fst_1924_);
v___x_1939_ = l_Lean_Name_str___override(v___x_1938_, v_fst_1924_);
lean_inc_ref(v_table_1917_);
v___x_1940_ = l_Lake_Toml_RBDict_findEntry_x3f___redArg(v___x_1937_, v___x_1939_, v_table_1917_);
if (lean_obj_tag(v___x_1940_) == 0)
{
v_as_x27_1918_ = v_tail_1923_;
v_b_1919_ = v___x_1926_;
goto _start;
}
else
{
lean_object* v_val_1942_; lean_object* v_snd_1943_; lean_object* v_ref_1944_; 
lean_dec_ref(v_table_1917_);
v_val_1942_ = lean_ctor_get(v___x_1940_, 0);
lean_inc(v_val_1942_);
lean_dec_ref_known(v___x_1940_, 1);
v_snd_1943_ = lean_ctor_get(v_val_1942_, 1);
lean_inc(v_snd_1943_);
lean_dec(v_val_1942_);
v_ref_1944_ = lean_ctor_get(v_snd_1943_, 0);
lean_inc(v_ref_1944_);
lean_dec(v_snd_1943_);
v___y_1928_ = v_ref_1944_;
goto v___jp_1927_;
}
v___jp_1927_:
{
lean_object* v___x_1929_; lean_object* v___x_1930_; lean_object* v___x_1931_; lean_object* v___x_1932_; lean_object* v___x_1933_; lean_object* v___x_1934_; lean_object* v___x_1935_; lean_object* v___x_1936_; 
v___x_1929_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__0));
v___x_1930_ = lean_string_append(v___x_1929_, v_fst_1924_);
v___x_1931_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__1));
v___x_1932_ = lean_string_append(v___x_1930_, v___x_1931_);
v___x_1933_ = lean_string_append(v___x_1932_, v_snd_1925_);
v___x_1934_ = ((lean_object*)(lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___closed__2));
v___x_1935_ = lean_string_append(v___x_1933_, v___x_1934_);
v___x_1936_ = lp_leanfran_x2dcpp_Leanfran_Config_failKey___redArg(v_fst_1924_, v___y_1928_, v___x_1935_, v___y_1920_);
lean_dec_ref(v___x_1935_);
lean_dec(v___y_1928_);
return v___x_1936_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg___boxed(lean_object* v_table_1945_, lean_object* v_as_x27_1946_, lean_object* v_b_1947_, lean_object* v___y_1948_){
_start:
{
lean_object* v_res_1949_; 
v_res_1949_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg(v_table_1945_, v_as_x27_1946_, v_b_1947_, v___y_1948_);
lean_dec_ref(v___y_1948_);
lean_dec(v_as_x27_1946_);
return v_res_1949_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved(lean_object* v_table_1972_, lean_object* v_a_1973_){
_start:
{
lean_object* v___x_1974_; lean_object* v___x_1975_; lean_object* v___x_1976_; 
v___x_1974_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___closed__8));
v___x_1975_ = lean_box(0);
v___x_1976_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg(v_table_1972_, v___x_1974_, v___x_1975_, v_a_1973_);
if (lean_obj_tag(v___x_1976_) == 0)
{
return v___x_1976_;
}
else
{
lean_object* v___x_1977_; 
lean_dec_ref_known(v___x_1976_, 1);
v___x_1977_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_known___closed__0));
return v___x_1977_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved___boxed(lean_object* v_table_1978_, lean_object* v_a_1979_){
_start:
{
lean_object* v_res_1980_; 
v_res_1980_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved(v_table_1978_, v_a_1979_);
lean_dec_ref(v_a_1979_);
return v_res_1980_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0(lean_object* v_table_1981_, lean_object* v_as_1982_, lean_object* v_as_x27_1983_, lean_object* v_b_1984_, lean_object* v_a_1985_, lean_object* v___y_1986_){
_start:
{
lean_object* v___x_1987_; 
v___x_1987_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___redArg(v_table_1981_, v_as_x27_1983_, v_b_1984_, v___y_1986_);
return v___x_1987_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0___boxed(lean_object* v_table_1988_, lean_object* v_as_1989_, lean_object* v_as_x27_1990_, lean_object* v_b_1991_, lean_object* v_a_1992_, lean_object* v___y_1993_){
_start:
{
lean_object* v_res_1994_; 
v_res_1994_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00__private_Leanfran_Config_0__Leanfran_Config_moved_spec__0(v_table_1988_, v_as_1989_, v_as_x27_1990_, v_b_1991_, v_a_1992_, v___y_1993_);
lean_dec_ref(v___y_1993_);
lean_dec(v_as_x27_1990_);
lean_dec(v_as_1989_);
return v_res_1994_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read(lean_object* v_languages_2013_, lean_object* v_table_2014_, lean_object* v_a_2015_){
_start:
{
lean_object* v___x_2016_; 
lean_inc_ref(v_table_2014_);
v___x_2016_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_moved(v_table_2014_, v_a_2015_);
if (lean_obj_tag(v___x_2016_) == 0)
{
lean_object* v_a_2017_; lean_object* v___x_2019_; uint8_t v_isShared_2020_; uint8_t v_isSharedCheck_2024_; 
lean_dec_ref(v_table_2014_);
lean_dec_ref(v_languages_2013_);
v_a_2017_ = lean_ctor_get(v___x_2016_, 0);
v_isSharedCheck_2024_ = !lean_is_exclusive(v___x_2016_);
if (v_isSharedCheck_2024_ == 0)
{
v___x_2019_ = v___x_2016_;
v_isShared_2020_ = v_isSharedCheck_2024_;
goto v_resetjp_2018_;
}
else
{
lean_inc(v_a_2017_);
lean_dec(v___x_2016_);
v___x_2019_ = lean_box(0);
v_isShared_2020_ = v_isSharedCheck_2024_;
goto v_resetjp_2018_;
}
v_resetjp_2018_:
{
lean_object* v___x_2022_; 
if (v_isShared_2020_ == 0)
{
v___x_2022_ = v___x_2019_;
goto v_reusejp_2021_;
}
else
{
lean_object* v_reuseFailAlloc_2023_; 
v_reuseFailAlloc_2023_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2023_, 0, v_a_2017_);
v___x_2022_ = v_reuseFailAlloc_2023_;
goto v_reusejp_2021_;
}
v_reusejp_2021_:
{
return v___x_2022_;
}
}
}
else
{
lean_object* v___x_2025_; lean_object* v___x_2026_; 
lean_dec_ref_known(v___x_2016_, 1);
v___x_2025_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_read___closed__5));
v___x_2026_ = lp_leanfran_x2dcpp_Leanfran_Config_known(v_table_2014_, v___x_2025_, v_a_2015_);
if (lean_obj_tag(v___x_2026_) == 0)
{
lean_object* v_a_2027_; lean_object* v___x_2029_; uint8_t v_isShared_2030_; uint8_t v_isSharedCheck_2034_; 
lean_dec_ref(v_table_2014_);
lean_dec_ref(v_languages_2013_);
v_a_2027_ = lean_ctor_get(v___x_2026_, 0);
v_isSharedCheck_2034_ = !lean_is_exclusive(v___x_2026_);
if (v_isSharedCheck_2034_ == 0)
{
v___x_2029_ = v___x_2026_;
v_isShared_2030_ = v_isSharedCheck_2034_;
goto v_resetjp_2028_;
}
else
{
lean_inc(v_a_2027_);
lean_dec(v___x_2026_);
v___x_2029_ = lean_box(0);
v_isShared_2030_ = v_isSharedCheck_2034_;
goto v_resetjp_2028_;
}
v_resetjp_2028_:
{
lean_object* v___x_2032_; 
if (v_isShared_2030_ == 0)
{
v___x_2032_ = v___x_2029_;
goto v_reusejp_2031_;
}
else
{
lean_object* v_reuseFailAlloc_2033_; 
v_reuseFailAlloc_2033_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2033_, 0, v_a_2027_);
v___x_2032_ = v_reuseFailAlloc_2033_;
goto v_reusejp_2031_;
}
v_reusejp_2031_:
{
return v___x_2032_;
}
}
}
else
{
lean_object* v___x_2035_; 
lean_dec_ref_known(v___x_2026_, 1);
lean_inc_ref(v_table_2014_);
v___x_2035_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_check(v_table_2014_, v_a_2015_);
if (lean_obj_tag(v___x_2035_) == 0)
{
lean_object* v_a_2036_; lean_object* v___x_2038_; uint8_t v_isShared_2039_; uint8_t v_isSharedCheck_2043_; 
lean_dec_ref(v_table_2014_);
lean_dec_ref(v_languages_2013_);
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
lean_object* v_a_2044_; lean_object* v___x_2045_; 
v_a_2044_ = lean_ctor_get(v___x_2035_, 0);
lean_inc(v_a_2044_);
lean_dec_ref_known(v___x_2035_, 1);
lean_inc_ref(v_table_2014_);
v___x_2045_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_requireTables(v_table_2014_, v_a_2015_);
if (lean_obj_tag(v___x_2045_) == 0)
{
lean_object* v_a_2046_; lean_object* v___x_2048_; uint8_t v_isShared_2049_; uint8_t v_isSharedCheck_2053_; 
lean_dec(v_a_2044_);
lean_dec_ref(v_table_2014_);
lean_dec_ref(v_languages_2013_);
v_a_2046_ = lean_ctor_get(v___x_2045_, 0);
v_isSharedCheck_2053_ = !lean_is_exclusive(v___x_2045_);
if (v_isSharedCheck_2053_ == 0)
{
v___x_2048_ = v___x_2045_;
v_isShared_2049_ = v_isSharedCheck_2053_;
goto v_resetjp_2047_;
}
else
{
lean_inc(v_a_2046_);
lean_dec(v___x_2045_);
v___x_2048_ = lean_box(0);
v_isShared_2049_ = v_isSharedCheck_2053_;
goto v_resetjp_2047_;
}
v_resetjp_2047_:
{
lean_object* v___x_2051_; 
if (v_isShared_2049_ == 0)
{
v___x_2051_ = v___x_2048_;
goto v_reusejp_2050_;
}
else
{
lean_object* v_reuseFailAlloc_2052_; 
v_reuseFailAlloc_2052_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2052_, 0, v_a_2046_);
v___x_2051_ = v_reuseFailAlloc_2052_;
goto v_reusejp_2050_;
}
v_reusejp_2050_:
{
return v___x_2051_;
}
}
}
else
{
lean_object* v_a_2054_; lean_object* v___x_2055_; 
v_a_2054_ = lean_ctor_get(v___x_2045_, 0);
lean_inc(v_a_2054_);
lean_dec_ref_known(v___x_2045_, 1);
lean_inc_ref(v_table_2014_);
v___x_2055_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_lake(v_table_2014_, v_a_2015_);
if (lean_obj_tag(v___x_2055_) == 0)
{
lean_object* v_a_2056_; lean_object* v___x_2058_; uint8_t v_isShared_2059_; uint8_t v_isSharedCheck_2063_; 
lean_dec(v_a_2054_);
lean_dec(v_a_2044_);
lean_dec_ref(v_table_2014_);
lean_dec_ref(v_languages_2013_);
v_a_2056_ = lean_ctor_get(v___x_2055_, 0);
v_isSharedCheck_2063_ = !lean_is_exclusive(v___x_2055_);
if (v_isSharedCheck_2063_ == 0)
{
v___x_2058_ = v___x_2055_;
v_isShared_2059_ = v_isSharedCheck_2063_;
goto v_resetjp_2057_;
}
else
{
lean_inc(v_a_2056_);
lean_dec(v___x_2055_);
v___x_2058_ = lean_box(0);
v_isShared_2059_ = v_isSharedCheck_2063_;
goto v_resetjp_2057_;
}
v_resetjp_2057_:
{
lean_object* v___x_2061_; 
if (v_isShared_2059_ == 0)
{
v___x_2061_ = v___x_2058_;
goto v_reusejp_2060_;
}
else
{
lean_object* v_reuseFailAlloc_2062_; 
v_reuseFailAlloc_2062_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2062_, 0, v_a_2056_);
v___x_2061_ = v_reuseFailAlloc_2062_;
goto v_reusejp_2060_;
}
v_reusejp_2060_:
{
return v___x_2061_;
}
}
}
else
{
lean_object* v_a_2064_; lean_object* v___x_2065_; 
v_a_2064_ = lean_ctor_get(v___x_2055_, 0);
lean_inc(v_a_2064_);
lean_dec_ref_known(v___x_2055_, 1);
lean_inc_ref(v_table_2014_);
v___x_2065_ = lp_leanfran_x2dcpp___private_Leanfran_Config_0__Leanfran_Config_embedTable(v_languages_2013_, v_table_2014_, v_a_2015_);
if (lean_obj_tag(v___x_2065_) == 0)
{
lean_object* v_a_2066_; lean_object* v___x_2068_; uint8_t v_isShared_2069_; uint8_t v_isSharedCheck_2073_; 
lean_dec(v_a_2064_);
lean_dec(v_a_2054_);
lean_dec(v_a_2044_);
lean_dec_ref(v_table_2014_);
v_a_2066_ = lean_ctor_get(v___x_2065_, 0);
v_isSharedCheck_2073_ = !lean_is_exclusive(v___x_2065_);
if (v_isSharedCheck_2073_ == 0)
{
v___x_2068_ = v___x_2065_;
v_isShared_2069_ = v_isSharedCheck_2073_;
goto v_resetjp_2067_;
}
else
{
lean_inc(v_a_2066_);
lean_dec(v___x_2065_);
v___x_2068_ = lean_box(0);
v_isShared_2069_ = v_isSharedCheck_2073_;
goto v_resetjp_2067_;
}
v_resetjp_2067_:
{
lean_object* v___x_2071_; 
if (v_isShared_2069_ == 0)
{
v___x_2071_ = v___x_2068_;
goto v_reusejp_2070_;
}
else
{
lean_object* v_reuseFailAlloc_2072_; 
v_reuseFailAlloc_2072_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2072_, 0, v_a_2066_);
v___x_2071_ = v_reuseFailAlloc_2072_;
goto v_reusejp_2070_;
}
v_reusejp_2070_:
{
return v___x_2071_;
}
}
}
else
{
lean_object* v_a_2074_; lean_object* v___x_2075_; lean_object* v___x_2076_; 
v_a_2074_ = lean_ctor_get(v___x_2065_, 0);
lean_inc(v_a_2074_);
lean_dec_ref_known(v___x_2065_, 1);
v___x_2075_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_read___closed__6));
v___x_2076_ = lp_leanfran_x2dcpp_Leanfran_Config_tables(v_table_2014_, v___x_2075_, v_a_2015_);
if (lean_obj_tag(v___x_2076_) == 0)
{
lean_object* v_a_2077_; lean_object* v___x_2079_; uint8_t v_isShared_2080_; uint8_t v_isSharedCheck_2084_; 
lean_dec(v_a_2074_);
lean_dec(v_a_2064_);
lean_dec(v_a_2054_);
lean_dec(v_a_2044_);
v_a_2077_ = lean_ctor_get(v___x_2076_, 0);
v_isSharedCheck_2084_ = !lean_is_exclusive(v___x_2076_);
if (v_isSharedCheck_2084_ == 0)
{
v___x_2079_ = v___x_2076_;
v_isShared_2080_ = v_isSharedCheck_2084_;
goto v_resetjp_2078_;
}
else
{
lean_inc(v_a_2077_);
lean_dec(v___x_2076_);
v___x_2079_ = lean_box(0);
v_isShared_2080_ = v_isSharedCheck_2084_;
goto v_resetjp_2078_;
}
v_resetjp_2078_:
{
lean_object* v___x_2082_; 
if (v_isShared_2080_ == 0)
{
v___x_2082_ = v___x_2079_;
goto v_reusejp_2081_;
}
else
{
lean_object* v_reuseFailAlloc_2083_; 
v_reuseFailAlloc_2083_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2083_, 0, v_a_2077_);
v___x_2082_ = v_reuseFailAlloc_2083_;
goto v_reusejp_2081_;
}
v_reusejp_2081_:
{
return v___x_2082_;
}
}
}
else
{
lean_object* v_a_2085_; lean_object* v___x_2087_; uint8_t v_isShared_2088_; uint8_t v_isSharedCheck_2094_; 
v_a_2085_ = lean_ctor_get(v___x_2076_, 0);
v_isSharedCheck_2094_ = !lean_is_exclusive(v___x_2076_);
if (v_isSharedCheck_2094_ == 0)
{
v___x_2087_ = v___x_2076_;
v_isShared_2088_ = v_isSharedCheck_2094_;
goto v_resetjp_2086_;
}
else
{
lean_inc(v_a_2085_);
lean_dec(v___x_2076_);
v___x_2087_ = lean_box(0);
v_isShared_2088_ = v_isSharedCheck_2094_;
goto v_resetjp_2086_;
}
v_resetjp_2086_:
{
lean_object* v___x_2089_; uint8_t v___x_2090_; lean_object* v___x_2092_; 
lean_inc_ref(v_a_2015_);
v___x_2089_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_2089_, 0, v_a_2015_);
lean_ctor_set(v___x_2089_, 1, v_a_2054_);
lean_ctor_set(v___x_2089_, 2, v_a_2064_);
lean_ctor_set(v___x_2089_, 3, v_a_2074_);
lean_ctor_set(v___x_2089_, 4, v_a_2085_);
v___x_2090_ = lean_unbox(v_a_2044_);
lean_dec(v_a_2044_);
lean_ctor_set_uint8(v___x_2089_, sizeof(void*)*5, v___x_2090_);
if (v_isShared_2088_ == 0)
{
lean_ctor_set(v___x_2087_, 0, v___x_2089_);
v___x_2092_ = v___x_2087_;
goto v_reusejp_2091_;
}
else
{
lean_object* v_reuseFailAlloc_2093_; 
v_reuseFailAlloc_2093_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2093_, 0, v___x_2089_);
v___x_2092_ = v_reuseFailAlloc_2093_;
goto v_reusejp_2091_;
}
v_reusejp_2091_:
{
return v___x_2092_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_read___boxed(lean_object* v_languages_2095_, lean_object* v_table_2096_, lean_object* v_a_2097_){
_start:
{
lean_object* v_res_2098_; 
v_res_2098_ = lp_leanfran_x2dcpp_Leanfran_Config_read(v_languages_2095_, v_table_2096_, v_a_2097_);
lean_dec_ref(v_a_2097_);
return v_res_2098_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg(lean_object* v_source_2099_, lean_object* v_as_x27_2100_, lean_object* v_b_2101_){
_start:
{
if (lean_obj_tag(v_as_x27_2100_) == 0)
{
lean_object* v___x_2103_; 
lean_dec_ref(v_source_2099_);
v___x_2103_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2103_, 0, v_b_2101_);
return v___x_2103_;
}
else
{
lean_object* v_head_2104_; lean_object* v_tail_2105_; lean_object* v_pos_2106_; lean_object* v_data_2107_; lean_object* v___x_2108_; lean_object* v_file_2109_; lean_object* v_line_2110_; lean_object* v_column_2111_; lean_object* v___x_2112_; lean_object* v___x_2113_; lean_object* v___x_2114_; lean_object* v___x_2115_; lean_object* v___x_2116_; lean_object* v___x_2117_; lean_object* v___x_2118_; lean_object* v___x_2119_; lean_object* v___x_2120_; lean_object* v___x_2121_; lean_object* v___x_2122_; lean_object* v___x_2123_; lean_object* v___x_2124_; lean_object* v___x_2125_; lean_object* v___x_2126_; lean_object* v___x_2127_; lean_object* v___x_2128_; lean_object* v___x_2129_; 
v_head_2104_ = lean_ctor_get(v_as_x27_2100_, 0);
v_tail_2105_ = lean_ctor_get(v_as_x27_2100_, 1);
v_pos_2106_ = lean_ctor_get(v_head_2104_, 1);
v_data_2107_ = lean_ctor_get(v_head_2104_, 4);
lean_inc(v_data_2107_);
v___x_2108_ = l_Lean_MessageData_toString(v_data_2107_);
v_file_2109_ = lean_ctor_get(v_source_2099_, 0);
v_line_2110_ = lean_ctor_get(v_pos_2106_, 0);
v_column_2111_ = lean_ctor_get(v_pos_2106_, 1);
v___x_2112_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__0));
lean_inc_ref(v_file_2109_);
v___x_2113_ = lean_string_append(v_file_2109_, v___x_2112_);
lean_inc(v_line_2110_);
v___x_2114_ = l_Nat_reprFast(v_line_2110_);
v___x_2115_ = lean_string_append(v___x_2113_, v___x_2114_);
lean_dec_ref(v___x_2114_);
v___x_2116_ = lean_string_append(v___x_2115_, v___x_2112_);
v___x_2117_ = lean_unsigned_to_nat(1u);
v___x_2118_ = lean_nat_add(v_column_2111_, v___x_2117_);
v___x_2119_ = l_Nat_reprFast(v___x_2118_);
v___x_2120_ = lean_string_append(v___x_2116_, v___x_2119_);
lean_dec_ref(v___x_2119_);
v___x_2121_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_Source_error___closed__1));
v___x_2122_ = lean_string_append(v___x_2120_, v___x_2121_);
v___x_2123_ = lean_unsigned_to_nat(0u);
v___x_2124_ = lean_string_utf8_byte_size(v___x_2108_);
v___x_2125_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_2125_, 0, v___x_2108_);
lean_ctor_set(v___x_2125_, 1, v___x_2123_);
lean_ctor_set(v___x_2125_, 2, v___x_2124_);
v___x_2126_ = l_String_Slice_trimAscii(v___x_2125_);
v___x_2127_ = l_String_Slice_toString(v___x_2126_);
lean_dec_ref(v___x_2126_);
v___x_2128_ = lean_string_append(v___x_2122_, v___x_2127_);
lean_dec_ref(v___x_2127_);
v___x_2129_ = lean_array_push(v_b_2101_, v___x_2128_);
v_as_x27_2100_ = v_tail_2105_;
v_b_2101_ = v___x_2129_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg___boxed(lean_object* v_source_2131_, lean_object* v_as_x27_2132_, lean_object* v_b_2133_, lean_object* v___y_2134_){
_start:
{
lean_object* v_res_2135_; 
v_res_2135_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg(v_source_2131_, v_as_x27_2132_, v_b_2133_);
lean_dec(v_as_x27_2132_);
return v_res_2135_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages(lean_object* v_source_2139_, lean_object* v_log_2140_){
_start:
{
lean_object* v_lines_2142_; lean_object* v___x_2143_; lean_object* v___x_2144_; lean_object* v_a_2145_; lean_object* v___x_2147_; uint8_t v_isShared_2148_; uint8_t v_isSharedCheck_2155_; 
v_lines_2142_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__0));
v___x_2143_ = l_Lean_MessageLog_toList(v_log_2140_);
v___x_2144_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg(v_source_2139_, v___x_2143_, v_lines_2142_);
lean_dec(v___x_2143_);
v_a_2145_ = lean_ctor_get(v___x_2144_, 0);
v_isSharedCheck_2155_ = !lean_is_exclusive(v___x_2144_);
if (v_isSharedCheck_2155_ == 0)
{
v___x_2147_ = v___x_2144_;
v_isShared_2148_ = v_isSharedCheck_2155_;
goto v_resetjp_2146_;
}
else
{
lean_inc(v_a_2145_);
lean_dec(v___x_2144_);
v___x_2147_ = lean_box(0);
v_isShared_2148_ = v_isSharedCheck_2155_;
goto v_resetjp_2146_;
}
v_resetjp_2146_:
{
lean_object* v___x_2149_; lean_object* v___x_2150_; lean_object* v___x_2151_; lean_object* v___x_2153_; 
v___x_2149_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_messages___closed__1));
v___x_2150_ = lean_array_to_list(v_a_2145_);
v___x_2151_ = l_String_intercalate(v___x_2149_, v___x_2150_);
if (v_isShared_2148_ == 0)
{
lean_ctor_set(v___x_2147_, 0, v___x_2151_);
v___x_2153_ = v___x_2147_;
goto v_reusejp_2152_;
}
else
{
lean_object* v_reuseFailAlloc_2154_; 
v_reuseFailAlloc_2154_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2154_, 0, v___x_2151_);
v___x_2153_ = v_reuseFailAlloc_2154_;
goto v_reusejp_2152_;
}
v_reusejp_2152_:
{
return v___x_2153_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_messages___boxed(lean_object* v_source_2156_, lean_object* v_log_2157_, lean_object* v_a_2158_){
_start:
{
lean_object* v_res_2159_; 
v_res_2159_ = lp_leanfran_x2dcpp_Leanfran_Config_messages(v_source_2156_, v_log_2157_);
lean_dec_ref(v_log_2157_);
return v_res_2159_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0(lean_object* v_source_2160_, lean_object* v_as_2161_, lean_object* v_as_x27_2162_, lean_object* v_b_2163_, lean_object* v_a_2164_){
_start:
{
lean_object* v___x_2166_; 
v___x_2166_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___redArg(v_source_2160_, v_as_x27_2162_, v_b_2163_);
return v___x_2166_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0___boxed(lean_object* v_source_2167_, lean_object* v_as_2168_, lean_object* v_as_x27_2169_, lean_object* v_b_2170_, lean_object* v_a_2171_, lean_object* v___y_2172_){
_start:
{
lean_object* v_res_2173_; 
v_res_2173_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Config_messages_spec__0(v_source_2167_, v_as_2168_, v_as_x27_2169_, v_b_2170_, v_a_2171_);
lean_dec(v_as_x27_2169_);
lean_dec(v_as_2168_);
return v_res_2173_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_parse(lean_object* v_source_2174_, lean_object* v_languages_2175_){
_start:
{
lean_object* v_file_2177_; lean_object* v_text_2178_; uint8_t v___x_2179_; lean_object* v___x_2180_; lean_object* v___x_2181_; lean_object* v___x_2182_; 
v_file_2177_ = lean_ctor_get(v_source_2174_, 0);
v_text_2178_ = lean_ctor_get(v_source_2174_, 1);
v___x_2179_ = 1;
v___x_2180_ = lean_string_utf8_byte_size(v_text_2178_);
lean_inc_ref(v_file_2177_);
lean_inc_ref(v_text_2178_);
v___x_2181_ = l_Lean_Parser_mkInputContext___redArg(v_text_2178_, v_file_2177_, v___x_2179_, v___x_2180_);
v___x_2182_ = l_Lake_Toml_loadToml(v___x_2181_);
if (lean_obj_tag(v___x_2182_) == 0)
{
lean_object* v_a_2183_; lean_object* v___x_2185_; uint8_t v_isShared_2186_; uint8_t v_isSharedCheck_2191_; 
v_a_2183_ = lean_ctor_get(v___x_2182_, 0);
v_isSharedCheck_2191_ = !lean_is_exclusive(v___x_2182_);
if (v_isSharedCheck_2191_ == 0)
{
v___x_2185_ = v___x_2182_;
v_isShared_2186_ = v_isSharedCheck_2191_;
goto v_resetjp_2184_;
}
else
{
lean_inc(v_a_2183_);
lean_dec(v___x_2182_);
v___x_2185_ = lean_box(0);
v_isShared_2186_ = v_isSharedCheck_2191_;
goto v_resetjp_2184_;
}
v_resetjp_2184_:
{
lean_object* v___x_2187_; lean_object* v___x_2189_; 
v___x_2187_ = lp_leanfran_x2dcpp_Leanfran_Config_read(v_languages_2175_, v_a_2183_, v_source_2174_);
lean_dec_ref(v_source_2174_);
if (v_isShared_2186_ == 0)
{
lean_ctor_set(v___x_2185_, 0, v___x_2187_);
v___x_2189_ = v___x_2185_;
goto v_reusejp_2188_;
}
else
{
lean_object* v_reuseFailAlloc_2190_; 
v_reuseFailAlloc_2190_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2190_, 0, v___x_2187_);
v___x_2189_ = v_reuseFailAlloc_2190_;
goto v_reusejp_2188_;
}
v_reusejp_2188_:
{
return v___x_2189_;
}
}
}
else
{
lean_object* v_a_2192_; lean_object* v___x_2193_; 
lean_dec_ref(v_languages_2175_);
v_a_2192_ = lean_ctor_get(v___x_2182_, 0);
lean_inc(v_a_2192_);
lean_dec_ref_known(v___x_2182_, 1);
v___x_2193_ = lp_leanfran_x2dcpp_Leanfran_Config_messages(v_source_2174_, v_a_2192_);
lean_dec(v_a_2192_);
if (lean_obj_tag(v___x_2193_) == 0)
{
lean_object* v_a_2194_; lean_object* v___x_2196_; uint8_t v_isShared_2197_; uint8_t v_isSharedCheck_2202_; 
v_a_2194_ = lean_ctor_get(v___x_2193_, 0);
v_isSharedCheck_2202_ = !lean_is_exclusive(v___x_2193_);
if (v_isSharedCheck_2202_ == 0)
{
v___x_2196_ = v___x_2193_;
v_isShared_2197_ = v_isSharedCheck_2202_;
goto v_resetjp_2195_;
}
else
{
lean_inc(v_a_2194_);
lean_dec(v___x_2193_);
v___x_2196_ = lean_box(0);
v_isShared_2197_ = v_isSharedCheck_2202_;
goto v_resetjp_2195_;
}
v_resetjp_2195_:
{
lean_object* v___x_2198_; lean_object* v___x_2200_; 
v___x_2198_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2198_, 0, v_a_2194_);
if (v_isShared_2197_ == 0)
{
lean_ctor_set(v___x_2196_, 0, v___x_2198_);
v___x_2200_ = v___x_2196_;
goto v_reusejp_2199_;
}
else
{
lean_object* v_reuseFailAlloc_2201_; 
v_reuseFailAlloc_2201_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2201_, 0, v___x_2198_);
v___x_2200_ = v_reuseFailAlloc_2201_;
goto v_reusejp_2199_;
}
v_reusejp_2199_:
{
return v___x_2200_;
}
}
}
else
{
lean_object* v_a_2203_; lean_object* v___x_2205_; uint8_t v_isShared_2206_; uint8_t v_isSharedCheck_2210_; 
v_a_2203_ = lean_ctor_get(v___x_2193_, 0);
v_isSharedCheck_2210_ = !lean_is_exclusive(v___x_2193_);
if (v_isSharedCheck_2210_ == 0)
{
v___x_2205_ = v___x_2193_;
v_isShared_2206_ = v_isSharedCheck_2210_;
goto v_resetjp_2204_;
}
else
{
lean_inc(v_a_2203_);
lean_dec(v___x_2193_);
v___x_2205_ = lean_box(0);
v_isShared_2206_ = v_isSharedCheck_2210_;
goto v_resetjp_2204_;
}
v_resetjp_2204_:
{
lean_object* v___x_2208_; 
if (v_isShared_2206_ == 0)
{
v___x_2208_ = v___x_2205_;
goto v_reusejp_2207_;
}
else
{
lean_object* v_reuseFailAlloc_2209_; 
v_reuseFailAlloc_2209_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2209_, 0, v_a_2203_);
v___x_2208_ = v_reuseFailAlloc_2209_;
goto v_reusejp_2207_;
}
v_reusejp_2207_:
{
return v___x_2208_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_parse___boxed(lean_object* v_source_2211_, lean_object* v_languages_2212_, lean_object* v_a_2213_){
_start:
{
lean_object* v_res_2214_; 
v_res_2214_ = lp_leanfran_x2dcpp_Leanfran_Config_parse(v_source_2211_, v_languages_2212_);
return v_res_2214_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load(lean_object* v_root_2217_, lean_object* v_languages_2218_){
_start:
{
lean_object* v___x_2220_; lean_object* v_path_2221_; uint8_t v___x_2222_; 
v___x_2220_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_fileName___closed__0));
lean_inc_ref(v_root_2217_);
v_path_2221_ = l_System_FilePath_join(v_root_2217_, v___x_2220_);
v___x_2222_ = l_System_FilePath_pathExists(v_path_2221_);
if (v___x_2222_ == 0)
{
lean_object* v___x_2223_; lean_object* v___x_2224_; 
lean_dec_ref(v_path_2221_);
lean_dec_ref(v_languages_2218_);
lean_dec_ref(v_root_2217_);
v___x_2223_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Config_load___closed__0));
v___x_2224_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2224_, 0, v___x_2223_);
return v___x_2224_;
}
else
{
lean_object* v___x_2225_; 
v___x_2225_ = lp_leanfran_x2dcpp_Leanfran_Embed_display(v_root_2217_, v___x_2220_);
if (lean_obj_tag(v___x_2225_) == 0)
{
lean_object* v_a_2226_; lean_object* v___x_2227_; 
v_a_2226_ = lean_ctor_get(v___x_2225_, 0);
lean_inc(v_a_2226_);
lean_dec_ref_known(v___x_2225_, 1);
v___x_2227_ = l_IO_FS_readFile(v_path_2221_);
lean_dec_ref(v_path_2221_);
if (lean_obj_tag(v___x_2227_) == 0)
{
lean_object* v_a_2228_; lean_object* v___x_2229_; lean_object* v___x_2230_; 
v_a_2228_ = lean_ctor_get(v___x_2227_, 0);
lean_inc(v_a_2228_);
lean_dec_ref_known(v___x_2227_, 1);
v___x_2229_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2229_, 0, v_a_2226_);
lean_ctor_set(v___x_2229_, 1, v_a_2228_);
v___x_2230_ = lp_leanfran_x2dcpp_Leanfran_Config_parse(v___x_2229_, v_languages_2218_);
if (lean_obj_tag(v___x_2230_) == 0)
{
lean_object* v_a_2231_; lean_object* v___x_2233_; uint8_t v_isShared_2234_; uint8_t v_isSharedCheck_2258_; 
v_a_2231_ = lean_ctor_get(v___x_2230_, 0);
v_isSharedCheck_2258_ = !lean_is_exclusive(v___x_2230_);
if (v_isSharedCheck_2258_ == 0)
{
v___x_2233_ = v___x_2230_;
v_isShared_2234_ = v_isSharedCheck_2258_;
goto v_resetjp_2232_;
}
else
{
lean_inc(v_a_2231_);
lean_dec(v___x_2230_);
v___x_2233_ = lean_box(0);
v_isShared_2234_ = v_isSharedCheck_2258_;
goto v_resetjp_2232_;
}
v_resetjp_2232_:
{
if (lean_obj_tag(v_a_2231_) == 0)
{
lean_object* v_a_2235_; lean_object* v___x_2237_; uint8_t v_isShared_2238_; uint8_t v_isSharedCheck_2245_; 
v_a_2235_ = lean_ctor_get(v_a_2231_, 0);
v_isSharedCheck_2245_ = !lean_is_exclusive(v_a_2231_);
if (v_isSharedCheck_2245_ == 0)
{
v___x_2237_ = v_a_2231_;
v_isShared_2238_ = v_isSharedCheck_2245_;
goto v_resetjp_2236_;
}
else
{
lean_inc(v_a_2235_);
lean_dec(v_a_2231_);
v___x_2237_ = lean_box(0);
v_isShared_2238_ = v_isSharedCheck_2245_;
goto v_resetjp_2236_;
}
v_resetjp_2236_:
{
lean_object* v___x_2240_; 
if (v_isShared_2238_ == 0)
{
v___x_2240_ = v___x_2237_;
goto v_reusejp_2239_;
}
else
{
lean_object* v_reuseFailAlloc_2244_; 
v_reuseFailAlloc_2244_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2244_, 0, v_a_2235_);
v___x_2240_ = v_reuseFailAlloc_2244_;
goto v_reusejp_2239_;
}
v_reusejp_2239_:
{
lean_object* v___x_2242_; 
if (v_isShared_2234_ == 0)
{
lean_ctor_set(v___x_2233_, 0, v___x_2240_);
v___x_2242_ = v___x_2233_;
goto v_reusejp_2241_;
}
else
{
lean_object* v_reuseFailAlloc_2243_; 
v_reuseFailAlloc_2243_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2243_, 0, v___x_2240_);
v___x_2242_ = v_reuseFailAlloc_2243_;
goto v_reusejp_2241_;
}
v_reusejp_2241_:
{
return v___x_2242_;
}
}
}
}
else
{
lean_object* v_a_2246_; lean_object* v___x_2248_; uint8_t v_isShared_2249_; uint8_t v_isSharedCheck_2257_; 
v_a_2246_ = lean_ctor_get(v_a_2231_, 0);
v_isSharedCheck_2257_ = !lean_is_exclusive(v_a_2231_);
if (v_isSharedCheck_2257_ == 0)
{
v___x_2248_ = v_a_2231_;
v_isShared_2249_ = v_isSharedCheck_2257_;
goto v_resetjp_2247_;
}
else
{
lean_inc(v_a_2246_);
lean_dec(v_a_2231_);
v___x_2248_ = lean_box(0);
v_isShared_2249_ = v_isSharedCheck_2257_;
goto v_resetjp_2247_;
}
v_resetjp_2247_:
{
lean_object* v___x_2250_; lean_object* v___x_2252_; 
v___x_2250_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2250_, 0, v_a_2246_);
if (v_isShared_2249_ == 0)
{
lean_ctor_set(v___x_2248_, 0, v___x_2250_);
v___x_2252_ = v___x_2248_;
goto v_reusejp_2251_;
}
else
{
lean_object* v_reuseFailAlloc_2256_; 
v_reuseFailAlloc_2256_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2256_, 0, v___x_2250_);
v___x_2252_ = v_reuseFailAlloc_2256_;
goto v_reusejp_2251_;
}
v_reusejp_2251_:
{
lean_object* v___x_2254_; 
if (v_isShared_2234_ == 0)
{
lean_ctor_set(v___x_2233_, 0, v___x_2252_);
v___x_2254_ = v___x_2233_;
goto v_reusejp_2253_;
}
else
{
lean_object* v_reuseFailAlloc_2255_; 
v_reuseFailAlloc_2255_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2255_, 0, v___x_2252_);
v___x_2254_ = v_reuseFailAlloc_2255_;
goto v_reusejp_2253_;
}
v_reusejp_2253_:
{
return v___x_2254_;
}
}
}
}
}
}
else
{
lean_object* v_a_2259_; lean_object* v___x_2261_; uint8_t v_isShared_2262_; uint8_t v_isSharedCheck_2266_; 
v_a_2259_ = lean_ctor_get(v___x_2230_, 0);
v_isSharedCheck_2266_ = !lean_is_exclusive(v___x_2230_);
if (v_isSharedCheck_2266_ == 0)
{
v___x_2261_ = v___x_2230_;
v_isShared_2262_ = v_isSharedCheck_2266_;
goto v_resetjp_2260_;
}
else
{
lean_inc(v_a_2259_);
lean_dec(v___x_2230_);
v___x_2261_ = lean_box(0);
v_isShared_2262_ = v_isSharedCheck_2266_;
goto v_resetjp_2260_;
}
v_resetjp_2260_:
{
lean_object* v___x_2264_; 
if (v_isShared_2262_ == 0)
{
v___x_2264_ = v___x_2261_;
goto v_reusejp_2263_;
}
else
{
lean_object* v_reuseFailAlloc_2265_; 
v_reuseFailAlloc_2265_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2265_, 0, v_a_2259_);
v___x_2264_ = v_reuseFailAlloc_2265_;
goto v_reusejp_2263_;
}
v_reusejp_2263_:
{
return v___x_2264_;
}
}
}
}
else
{
lean_object* v_a_2267_; lean_object* v___x_2269_; uint8_t v_isShared_2270_; uint8_t v_isSharedCheck_2274_; 
lean_dec(v_a_2226_);
lean_dec_ref(v_languages_2218_);
v_a_2267_ = lean_ctor_get(v___x_2227_, 0);
v_isSharedCheck_2274_ = !lean_is_exclusive(v___x_2227_);
if (v_isSharedCheck_2274_ == 0)
{
v___x_2269_ = v___x_2227_;
v_isShared_2270_ = v_isSharedCheck_2274_;
goto v_resetjp_2268_;
}
else
{
lean_inc(v_a_2267_);
lean_dec(v___x_2227_);
v___x_2269_ = lean_box(0);
v_isShared_2270_ = v_isSharedCheck_2274_;
goto v_resetjp_2268_;
}
v_resetjp_2268_:
{
lean_object* v___x_2272_; 
if (v_isShared_2270_ == 0)
{
v___x_2272_ = v___x_2269_;
goto v_reusejp_2271_;
}
else
{
lean_object* v_reuseFailAlloc_2273_; 
v_reuseFailAlloc_2273_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2273_, 0, v_a_2267_);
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
lean_object* v_a_2275_; lean_object* v___x_2277_; uint8_t v_isShared_2278_; uint8_t v_isSharedCheck_2282_; 
lean_dec_ref(v_path_2221_);
lean_dec_ref(v_languages_2218_);
v_a_2275_ = lean_ctor_get(v___x_2225_, 0);
v_isSharedCheck_2282_ = !lean_is_exclusive(v___x_2225_);
if (v_isSharedCheck_2282_ == 0)
{
v___x_2277_ = v___x_2225_;
v_isShared_2278_ = v_isSharedCheck_2282_;
goto v_resetjp_2276_;
}
else
{
lean_inc(v_a_2275_);
lean_dec(v___x_2225_);
v___x_2277_ = lean_box(0);
v_isShared_2278_ = v_isSharedCheck_2282_;
goto v_resetjp_2276_;
}
v_resetjp_2276_:
{
lean_object* v___x_2280_; 
if (v_isShared_2278_ == 0)
{
v___x_2280_ = v___x_2277_;
goto v_reusejp_2279_;
}
else
{
lean_object* v_reuseFailAlloc_2281_; 
v_reuseFailAlloc_2281_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2281_, 0, v_a_2275_);
v___x_2280_ = v_reuseFailAlloc_2281_;
goto v_reusejp_2279_;
}
v_reusejp_2279_:
{
return v___x_2280_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load___boxed(lean_object* v_root_2283_, lean_object* v_languages_2284_, lean_object* v_a_2285_){
_start:
{
lean_object* v_res_2286_; 
v_res_2286_ = lp_leanfran_x2dcpp_Leanfran_Config_load(v_root_2283_, v_languages_2284_);
return v_res_2286_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lake_Toml_Load(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Config(uint8_t builtin) {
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
res = initialize_Lake_Toml_Load(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Types(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind_default = _init_lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind_default();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind_default);
lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind = _init_lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Config_instInhabitedKind);
lp_leanfran_x2dcpp_Leanfran_Config_languages = _init_lp_leanfran_x2dcpp_Leanfran_Config_languages();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Config_languages);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
