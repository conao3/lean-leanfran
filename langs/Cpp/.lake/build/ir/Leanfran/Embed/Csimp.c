// Lean compiler output
// Module: Leanfran.Embed.Csimp
// Imports: public import Init public meta import Init public import Leanfran.Embed.Lock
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
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_filesHash(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Scan_closure(lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_closure_spec__1_spec__2(lean_object*, lean_object*, size_t, size_t);
uint64_t lean_string_hash(lean_object*);
uint64_t lean_uint64_mix_hash(uint64_t, uint64_t);
uint64_t lean_uint64_shift_right(uint64_t, uint64_t);
uint64_t lean_uint64_xor(uint64_t, uint64_t);
size_t lean_uint64_to_usize(uint64_t);
size_t lean_usize_sub(size_t, size_t);
size_t lean_usize_land(size_t, size_t);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_array_propagate_mark(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_fset(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(lean_object*, lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_instBEqLockInputs_beq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Verify_functionRows(lean_object*, lean_object*, lean_object*, uint8_t);
lean_object* lean_array_to_list(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(uint8_t);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__8___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_functionStatus_spec__5(lean_object*, lean_object*, size_t, size_t, lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_string_dec_lt(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
lean_object* l_String_toName(lean_object*);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* l_Lean_Name_components(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* l_List_head_x3f___redArg(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(lean_object*);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3___redArg(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5(lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6(lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0(uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "@[extern "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "]\ndef "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " := @_root_."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "\n\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "@[csimp] theorem "};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = ".csimp :\n    @_root_."};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " = @"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = " := rfl\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__8_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_modules_spec__4(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "import "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_files_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1(lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0(uint8_t, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11___redArg(lean_object* v_x_1_, lean_object* v_x_2_){
_start:
{
if (lean_obj_tag(v_x_2_) == 0)
{
return v_x_1_;
}
else
{
lean_object* v_key_3_; lean_object* v_value_4_; lean_object* v_tail_5_; lean_object* v___x_7_; uint8_t v_isShared_8_; uint8_t v_isSharedCheck_38_; 
v_key_3_ = lean_ctor_get(v_x_2_, 0);
v_value_4_ = lean_ctor_get(v_x_2_, 1);
v_tail_5_ = lean_ctor_get(v_x_2_, 2);
v_isSharedCheck_38_ = !lean_is_exclusive(v_x_2_);
if (v_isSharedCheck_38_ == 0)
{
v___x_7_ = v_x_2_;
v_isShared_8_ = v_isSharedCheck_38_;
goto v_resetjp_6_;
}
else
{
lean_inc(v_tail_5_);
lean_inc(v_value_4_);
lean_inc(v_key_3_);
lean_dec(v_x_2_);
v___x_7_ = lean_box(0);
v_isShared_8_ = v_isSharedCheck_38_;
goto v_resetjp_6_;
}
v_resetjp_6_:
{
lean_object* v_fst_9_; lean_object* v_snd_10_; lean_object* v___x_11_; uint64_t v___x_12_; uint64_t v___y_14_; 
v_fst_9_ = lean_ctor_get(v_key_3_, 0);
v_snd_10_ = lean_ctor_get(v_key_3_, 1);
v___x_11_ = lean_array_get_size(v_x_1_);
v___x_12_ = lean_string_hash(v_fst_9_);
if (lean_obj_tag(v_snd_10_) == 0)
{
uint64_t v___x_33_; 
v___x_33_ = 11ULL;
v___y_14_ = v___x_33_;
goto v___jp_13_;
}
else
{
lean_object* v_val_34_; uint64_t v___x_35_; uint64_t v___x_36_; uint64_t v___x_37_; 
v_val_34_ = lean_ctor_get(v_snd_10_, 0);
v___x_35_ = lean_string_hash(v_val_34_);
v___x_36_ = 13ULL;
v___x_37_ = lean_uint64_mix_hash(v___x_35_, v___x_36_);
v___y_14_ = v___x_37_;
goto v___jp_13_;
}
v___jp_13_:
{
uint64_t v___x_15_; uint64_t v___x_16_; uint64_t v___x_17_; uint64_t v_fold_18_; uint64_t v___x_19_; uint64_t v___x_20_; uint64_t v___x_21_; size_t v___x_22_; size_t v___x_23_; size_t v___x_24_; size_t v___x_25_; size_t v___x_26_; lean_object* v___x_27_; lean_object* v___x_29_; 
v___x_15_ = lean_uint64_mix_hash(v___x_12_, v___y_14_);
v___x_16_ = 32ULL;
v___x_17_ = lean_uint64_shift_right(v___x_15_, v___x_16_);
v_fold_18_ = lean_uint64_xor(v___x_15_, v___x_17_);
v___x_19_ = 16ULL;
v___x_20_ = lean_uint64_shift_right(v_fold_18_, v___x_19_);
v___x_21_ = lean_uint64_xor(v_fold_18_, v___x_20_);
v___x_22_ = lean_uint64_to_usize(v___x_21_);
v___x_23_ = lean_usize_of_nat(v___x_11_);
v___x_24_ = ((size_t)1ULL);
v___x_25_ = lean_usize_sub(v___x_23_, v___x_24_);
v___x_26_ = lean_usize_land(v___x_22_, v___x_25_);
v___x_27_ = lean_array_uget_borrowed(v_x_1_, v___x_26_);
lean_inc(v___x_27_);
if (v_isShared_8_ == 0)
{
lean_ctor_set(v___x_7_, 2, v___x_27_);
v___x_29_ = v___x_7_;
goto v_reusejp_28_;
}
else
{
lean_object* v_reuseFailAlloc_32_; 
v_reuseFailAlloc_32_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_32_, 0, v_key_3_);
lean_ctor_set(v_reuseFailAlloc_32_, 1, v_value_4_);
lean_ctor_set(v_reuseFailAlloc_32_, 2, v___x_27_);
v___x_29_ = v_reuseFailAlloc_32_;
goto v_reusejp_28_;
}
v_reusejp_28_:
{
lean_object* v___x_30_; 
v___x_30_ = lean_array_uset(v_x_1_, v___x_26_, v___x_29_);
v_x_1_ = v___x_30_;
v_x_2_ = v_tail_5_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8___redArg(lean_object* v_i_39_, lean_object* v_source_40_, lean_object* v_target_41_){
_start:
{
lean_object* v___x_42_; uint8_t v___x_43_; 
v___x_42_ = lean_array_get_size(v_source_40_);
v___x_43_ = lean_nat_dec_lt(v_i_39_, v___x_42_);
if (v___x_43_ == 0)
{
lean_dec_ref(v_source_40_);
lean_dec(v_i_39_);
return v_target_41_;
}
else
{
lean_object* v_es_44_; lean_object* v___x_45_; lean_object* v_source_46_; lean_object* v_target_47_; lean_object* v___x_48_; lean_object* v___x_49_; 
v_es_44_ = lean_array_fget(v_source_40_, v_i_39_);
v___x_45_ = lean_box(0);
v_source_46_ = lean_array_fset(v_source_40_, v_i_39_, v___x_45_);
v_target_47_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11___redArg(v_target_41_, v_es_44_);
v___x_48_ = lean_unsigned_to_nat(1u);
v___x_49_ = lean_nat_add(v_i_39_, v___x_48_);
lean_dec(v_i_39_);
v_i_39_ = v___x_49_;
v_source_40_ = v_source_46_;
v_target_41_ = v_target_47_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3___redArg(lean_object* v_data_51_){
_start:
{
lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v_nbuckets_54_; lean_object* v___x_55_; lean_object* v___x_56_; lean_object* v___x_57_; lean_object* v___x_58_; lean_object* v___x_59_; 
v___x_52_ = lean_array_get_size(v_data_51_);
v___x_53_ = lean_unsigned_to_nat(2u);
v_nbuckets_54_ = lean_nat_mul(v___x_52_, v___x_53_);
v___x_55_ = lean_unsigned_to_nat(0u);
v___x_56_ = lean_box(0);
v___x_57_ = lean_mk_array(v_nbuckets_54_, v___x_56_);
v___x_58_ = lean_array_propagate_mark(v_data_51_, v___x_57_);
v___x_59_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8___redArg(v___x_55_, v_data_51_, v___x_58_);
return v___x_59_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(lean_object* v_a_60_, lean_object* v_x_61_){
_start:
{
if (lean_obj_tag(v_x_61_) == 0)
{
uint8_t v___x_62_; 
v___x_62_ = 0;
return v___x_62_;
}
else
{
lean_object* v_key_63_; lean_object* v_tail_64_; lean_object* v_fst_65_; lean_object* v_snd_66_; lean_object* v_fst_67_; lean_object* v_snd_68_; uint8_t v___x_69_; 
v_key_63_ = lean_ctor_get(v_x_61_, 0);
v_tail_64_ = lean_ctor_get(v_x_61_, 2);
v_fst_65_ = lean_ctor_get(v_key_63_, 0);
v_snd_66_ = lean_ctor_get(v_key_63_, 1);
v_fst_67_ = lean_ctor_get(v_a_60_, 0);
v_snd_68_ = lean_ctor_get(v_a_60_, 1);
v___x_69_ = lean_string_dec_eq(v_fst_65_, v_fst_67_);
if (v___x_69_ == 0)
{
v_x_61_ = v_tail_64_;
goto _start;
}
else
{
uint8_t v___x_71_; 
v___x_71_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_instBEqHeader_beq_spec__0(v_snd_66_, v_snd_68_);
if (v___x_71_ == 0)
{
v_x_61_ = v_tail_64_;
goto _start;
}
else
{
return v___x_71_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg___boxed(lean_object* v_a_73_, lean_object* v_x_74_){
_start:
{
uint8_t v_res_75_; lean_object* v_r_76_; 
v_res_75_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(v_a_73_, v_x_74_);
lean_dec(v_x_74_);
lean_dec_ref(v_a_73_);
v_r_76_ = lean_box(v_res_75_);
return v_r_76_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2___redArg(lean_object* v_m_77_, lean_object* v_a_78_, lean_object* v_b_79_){
_start:
{
lean_object* v_size_80_; lean_object* v_buckets_81_; lean_object* v_fst_82_; lean_object* v_snd_83_; lean_object* v___x_84_; uint64_t v___x_85_; uint64_t v___y_87_; 
v_size_80_ = lean_ctor_get(v_m_77_, 0);
v_buckets_81_ = lean_ctor_get(v_m_77_, 1);
v_fst_82_ = lean_ctor_get(v_a_78_, 0);
v_snd_83_ = lean_ctor_get(v_a_78_, 1);
v___x_84_ = lean_array_get_size(v_buckets_81_);
v___x_85_ = lean_string_hash(v_fst_82_);
if (lean_obj_tag(v_snd_83_) == 0)
{
uint64_t v___x_125_; 
v___x_125_ = 11ULL;
v___y_87_ = v___x_125_;
goto v___jp_86_;
}
else
{
lean_object* v_val_126_; uint64_t v___x_127_; uint64_t v___x_128_; uint64_t v___x_129_; 
v_val_126_ = lean_ctor_get(v_snd_83_, 0);
v___x_127_ = lean_string_hash(v_val_126_);
v___x_128_ = 13ULL;
v___x_129_ = lean_uint64_mix_hash(v___x_127_, v___x_128_);
v___y_87_ = v___x_129_;
goto v___jp_86_;
}
v___jp_86_:
{
uint64_t v___x_88_; uint64_t v___x_89_; uint64_t v___x_90_; uint64_t v_fold_91_; uint64_t v___x_92_; uint64_t v___x_93_; uint64_t v___x_94_; size_t v___x_95_; size_t v___x_96_; size_t v___x_97_; size_t v___x_98_; size_t v___x_99_; lean_object* v_bkt_100_; uint8_t v___x_101_; 
v___x_88_ = lean_uint64_mix_hash(v___x_85_, v___y_87_);
v___x_89_ = 32ULL;
v___x_90_ = lean_uint64_shift_right(v___x_88_, v___x_89_);
v_fold_91_ = lean_uint64_xor(v___x_88_, v___x_90_);
v___x_92_ = 16ULL;
v___x_93_ = lean_uint64_shift_right(v_fold_91_, v___x_92_);
v___x_94_ = lean_uint64_xor(v_fold_91_, v___x_93_);
v___x_95_ = lean_uint64_to_usize(v___x_94_);
v___x_96_ = lean_usize_of_nat(v___x_84_);
v___x_97_ = ((size_t)1ULL);
v___x_98_ = lean_usize_sub(v___x_96_, v___x_97_);
v___x_99_ = lean_usize_land(v___x_95_, v___x_98_);
v_bkt_100_ = lean_array_uget_borrowed(v_buckets_81_, v___x_99_);
v___x_101_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(v_a_78_, v_bkt_100_);
if (v___x_101_ == 0)
{
lean_object* v___x_103_; uint8_t v_isShared_104_; uint8_t v_isSharedCheck_122_; 
lean_inc_ref(v_buckets_81_);
lean_inc(v_size_80_);
v_isSharedCheck_122_ = !lean_is_exclusive(v_m_77_);
if (v_isSharedCheck_122_ == 0)
{
lean_object* v_unused_123_; lean_object* v_unused_124_; 
v_unused_123_ = lean_ctor_get(v_m_77_, 1);
lean_dec(v_unused_123_);
v_unused_124_ = lean_ctor_get(v_m_77_, 0);
lean_dec(v_unused_124_);
v___x_103_ = v_m_77_;
v_isShared_104_ = v_isSharedCheck_122_;
goto v_resetjp_102_;
}
else
{
lean_dec(v_m_77_);
v___x_103_ = lean_box(0);
v_isShared_104_ = v_isSharedCheck_122_;
goto v_resetjp_102_;
}
v_resetjp_102_:
{
lean_object* v___x_105_; lean_object* v_size_x27_106_; lean_object* v___x_107_; lean_object* v_buckets_x27_108_; lean_object* v___x_109_; lean_object* v___x_110_; lean_object* v___x_111_; lean_object* v___x_112_; lean_object* v___x_113_; uint8_t v___x_114_; 
v___x_105_ = lean_unsigned_to_nat(1u);
v_size_x27_106_ = lean_nat_add(v_size_80_, v___x_105_);
lean_dec(v_size_80_);
lean_inc(v_bkt_100_);
v___x_107_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_107_, 0, v_a_78_);
lean_ctor_set(v___x_107_, 1, v_b_79_);
lean_ctor_set(v___x_107_, 2, v_bkt_100_);
v_buckets_x27_108_ = lean_array_uset(v_buckets_81_, v___x_99_, v___x_107_);
v___x_109_ = lean_unsigned_to_nat(4u);
v___x_110_ = lean_nat_mul(v_size_x27_106_, v___x_109_);
v___x_111_ = lean_unsigned_to_nat(3u);
v___x_112_ = lean_nat_div(v___x_110_, v___x_111_);
lean_dec(v___x_110_);
v___x_113_ = lean_array_get_size(v_buckets_x27_108_);
v___x_114_ = lean_nat_dec_le(v___x_112_, v___x_113_);
lean_dec(v___x_112_);
if (v___x_114_ == 0)
{
lean_object* v_val_115_; lean_object* v___x_117_; 
v_val_115_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3___redArg(v_buckets_x27_108_);
if (v_isShared_104_ == 0)
{
lean_ctor_set(v___x_103_, 1, v_val_115_);
lean_ctor_set(v___x_103_, 0, v_size_x27_106_);
v___x_117_ = v___x_103_;
goto v_reusejp_116_;
}
else
{
lean_object* v_reuseFailAlloc_118_; 
v_reuseFailAlloc_118_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_118_, 0, v_size_x27_106_);
lean_ctor_set(v_reuseFailAlloc_118_, 1, v_val_115_);
v___x_117_ = v_reuseFailAlloc_118_;
goto v_reusejp_116_;
}
v_reusejp_116_:
{
return v___x_117_;
}
}
else
{
lean_object* v___x_120_; 
if (v_isShared_104_ == 0)
{
lean_ctor_set(v___x_103_, 1, v_buckets_x27_108_);
lean_ctor_set(v___x_103_, 0, v_size_x27_106_);
v___x_120_ = v___x_103_;
goto v_reusejp_119_;
}
else
{
lean_object* v_reuseFailAlloc_121_; 
v_reuseFailAlloc_121_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_121_, 0, v_size_x27_106_);
lean_ctor_set(v_reuseFailAlloc_121_, 1, v_buckets_x27_108_);
v___x_120_ = v_reuseFailAlloc_121_;
goto v_reusejp_119_;
}
v_reusejp_119_:
{
return v___x_120_;
}
}
}
}
else
{
lean_dec(v_b_79_);
lean_dec_ref(v_a_78_);
return v_m_77_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(lean_object* v_as_x27_130_, lean_object* v_b_131_){
_start:
{
if (lean_obj_tag(v_as_x27_130_) == 0)
{
return v_b_131_;
}
else
{
lean_object* v_head_132_; lean_object* v_tail_133_; lean_object* v___x_134_; lean_object* v_r_135_; 
v_head_132_ = lean_ctor_get(v_as_x27_130_, 0);
v_tail_133_ = lean_ctor_get(v_as_x27_130_, 1);
v___x_134_ = lean_box(0);
lean_inc(v_head_132_);
v_r_135_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2___redArg(v_b_131_, v_head_132_, v___x_134_);
v_as_x27_130_ = v_tail_133_;
v_b_131_ = v_r_135_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg___boxed(lean_object* v_as_x27_137_, lean_object* v_b_138_){
_start:
{
lean_object* v_res_139_; 
v_res_139_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(v_as_x27_137_, v_b_138_);
lean_dec(v_as_x27_137_);
return v_res_139_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2(lean_object* v_m_140_, lean_object* v_l_141_){
_start:
{
lean_object* v___x_142_; 
v___x_142_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(v_l_141_, v_m_140_);
return v___x_142_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2___boxed(lean_object* v_m_143_, lean_object* v_l_144_){
_start:
{
lean_object* v_res_145_; 
v_res_145_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2(v_m_143_, v_l_144_);
lean_dec(v_l_144_);
return v_res_145_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4(lean_object* v_a_146_, lean_object* v_as_147_, size_t v_i_148_, size_t v_stop_149_){
_start:
{
uint8_t v___x_150_; 
v___x_150_ = lean_usize_dec_eq(v_i_148_, v_stop_149_);
if (v___x_150_ == 0)
{
lean_object* v___x_151_; lean_object* v_spec_152_; lean_object* v_spec_153_; uint8_t v___x_154_; 
v___x_151_ = lean_array_uget_borrowed(v_as_147_, v_i_148_);
v_spec_152_ = lean_ctor_get(v___x_151_, 1);
v_spec_153_ = lean_ctor_get(v_a_146_, 1);
v___x_154_ = lean_string_dec_eq(v_spec_152_, v_spec_153_);
if (v___x_154_ == 0)
{
size_t v___x_155_; size_t v___x_156_; 
v___x_155_ = ((size_t)1ULL);
v___x_156_ = lean_usize_add(v_i_148_, v___x_155_);
v_i_148_ = v___x_156_;
goto _start;
}
else
{
return v___x_154_;
}
}
else
{
uint8_t v___x_158_; 
v___x_158_ = 0;
return v___x_158_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4___boxed(lean_object* v_a_159_, lean_object* v_as_160_, lean_object* v_i_161_, lean_object* v_stop_162_){
_start:
{
size_t v_i_boxed_163_; size_t v_stop_boxed_164_; uint8_t v_res_165_; lean_object* v_r_166_; 
v_i_boxed_163_ = lean_unbox_usize(v_i_161_);
lean_dec(v_i_161_);
v_stop_boxed_164_ = lean_unbox_usize(v_stop_162_);
lean_dec(v_stop_162_);
v_res_165_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4(v_a_159_, v_as_160_, v_i_boxed_163_, v_stop_boxed_164_);
lean_dec_ref(v_as_160_);
lean_dec_ref(v_a_159_);
v_r_166_ = lean_box(v_res_165_);
return v_r_166_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg(lean_object* v_m_167_, lean_object* v_a_168_){
_start:
{
lean_object* v_buckets_169_; lean_object* v_fst_170_; lean_object* v_snd_171_; lean_object* v___x_172_; uint64_t v___x_173_; uint64_t v___y_175_; 
v_buckets_169_ = lean_ctor_get(v_m_167_, 1);
v_fst_170_ = lean_ctor_get(v_a_168_, 0);
v_snd_171_ = lean_ctor_get(v_a_168_, 1);
v___x_172_ = lean_array_get_size(v_buckets_169_);
v___x_173_ = lean_string_hash(v_fst_170_);
if (lean_obj_tag(v_snd_171_) == 0)
{
uint64_t v___x_190_; 
v___x_190_ = 11ULL;
v___y_175_ = v___x_190_;
goto v___jp_174_;
}
else
{
lean_object* v_val_191_; uint64_t v___x_192_; uint64_t v___x_193_; uint64_t v___x_194_; 
v_val_191_ = lean_ctor_get(v_snd_171_, 0);
v___x_192_ = lean_string_hash(v_val_191_);
v___x_193_ = 13ULL;
v___x_194_ = lean_uint64_mix_hash(v___x_192_, v___x_193_);
v___y_175_ = v___x_194_;
goto v___jp_174_;
}
v___jp_174_:
{
uint64_t v___x_176_; uint64_t v___x_177_; uint64_t v___x_178_; uint64_t v_fold_179_; uint64_t v___x_180_; uint64_t v___x_181_; uint64_t v___x_182_; size_t v___x_183_; size_t v___x_184_; size_t v___x_185_; size_t v___x_186_; size_t v___x_187_; lean_object* v___x_188_; uint8_t v___x_189_; 
v___x_176_ = lean_uint64_mix_hash(v___x_173_, v___y_175_);
v___x_177_ = 32ULL;
v___x_178_ = lean_uint64_shift_right(v___x_176_, v___x_177_);
v_fold_179_ = lean_uint64_xor(v___x_176_, v___x_178_);
v___x_180_ = 16ULL;
v___x_181_ = lean_uint64_shift_right(v_fold_179_, v___x_180_);
v___x_182_ = lean_uint64_xor(v_fold_179_, v___x_181_);
v___x_183_ = lean_uint64_to_usize(v___x_182_);
v___x_184_ = lean_usize_of_nat(v___x_172_);
v___x_185_ = ((size_t)1ULL);
v___x_186_ = lean_usize_sub(v___x_184_, v___x_185_);
v___x_187_ = lean_usize_land(v___x_183_, v___x_186_);
v___x_188_ = lean_array_uget_borrowed(v_buckets_169_, v___x_187_);
v___x_189_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(v_a_168_, v___x_188_);
return v___x_189_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg___boxed(lean_object* v_m_195_, lean_object* v_a_196_){
_start:
{
uint8_t v_res_197_; lean_object* v_r_198_; 
v_res_197_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg(v_m_195_, v_a_196_);
lean_dec_ref(v_a_196_);
lean_dec_ref(v_m_195_);
v_r_198_ = lean_box(v_res_197_);
return v_r_198_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5(lean_object* v_a_199_, lean_object* v___x_200_, uint8_t v___x_201_, lean_object* v_as_202_, size_t v_sz_203_, size_t v_i_204_, lean_object* v_b_205_){
_start:
{
lean_object* v_a_208_; uint8_t v___x_212_; 
v___x_212_ = lean_usize_dec_lt(v_i_204_, v_sz_203_);
if (v___x_212_ == 0)
{
lean_object* v___x_213_; 
v___x_213_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_213_, 0, v_b_205_);
return v___x_213_;
}
else
{
lean_object* v_id_214_; lean_object* v_a_215_; uint8_t v___y_217_; lean_object* v_label_219_; lean_object* v___x_220_; lean_object* v___x_221_; uint8_t v___x_222_; 
v_id_214_ = lean_ctor_get(v_a_199_, 0);
v_a_215_ = lean_array_uget_borrowed(v_as_202_, v_i_204_);
v_label_219_ = lean_ctor_get(v_a_215_, 0);
lean_inc_ref(v_label_219_);
v___x_220_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_220_, 0, v_label_219_);
lean_inc_ref(v_id_214_);
v___x_221_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_221_, 0, v_id_214_);
lean_ctor_set(v___x_221_, 1, v___x_220_);
v___x_222_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg(v___x_200_, v___x_221_);
lean_dec_ref_known(v___x_221_, 2);
if (v___x_222_ == 0)
{
v_a_208_ = v_b_205_;
goto v___jp_207_;
}
else
{
lean_object* v___x_223_; lean_object* v___x_224_; uint8_t v___x_225_; 
v___x_223_ = lean_unsigned_to_nat(0u);
v___x_224_ = lean_array_get_size(v_b_205_);
v___x_225_ = lean_nat_dec_lt(v___x_223_, v___x_224_);
if (v___x_225_ == 0)
{
v___y_217_ = v___x_201_;
goto v___jp_216_;
}
else
{
if (v___x_225_ == 0)
{
v___y_217_ = v___x_201_;
goto v___jp_216_;
}
else
{
size_t v___x_226_; size_t v___x_227_; uint8_t v___x_228_; 
v___x_226_ = ((size_t)0ULL);
v___x_227_ = lean_usize_of_nat(v___x_224_);
v___x_228_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__4(v_a_215_, v_b_205_, v___x_226_, v___x_227_);
if (v___x_228_ == 0)
{
v___y_217_ = v___x_201_;
goto v___jp_216_;
}
else
{
v_a_208_ = v_b_205_;
goto v___jp_207_;
}
}
}
}
v___jp_216_:
{
if (v___y_217_ == 0)
{
v_a_208_ = v_b_205_;
goto v___jp_207_;
}
else
{
lean_object* v___x_218_; 
lean_inc(v_a_215_);
v___x_218_ = lean_array_push(v_b_205_, v_a_215_);
v_a_208_ = v___x_218_;
goto v___jp_207_;
}
}
}
v___jp_207_:
{
size_t v___x_209_; size_t v___x_210_; 
v___x_209_ = ((size_t)1ULL);
v___x_210_ = lean_usize_add(v_i_204_, v___x_209_);
v_i_204_ = v___x_210_;
v_b_205_ = v_a_208_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5___boxed(lean_object* v_a_229_, lean_object* v___x_230_, lean_object* v___x_231_, lean_object* v_as_232_, lean_object* v_sz_233_, lean_object* v_i_234_, lean_object* v_b_235_, lean_object* v___y_236_){
_start:
{
uint8_t v___x_3847__boxed_237_; size_t v_sz_boxed_238_; size_t v_i_boxed_239_; lean_object* v_res_240_; 
v___x_3847__boxed_237_ = lean_unbox(v___x_231_);
v_sz_boxed_238_ = lean_unbox_usize(v_sz_233_);
lean_dec(v_sz_233_);
v_i_boxed_239_ = lean_unbox_usize(v_i_234_);
lean_dec(v_i_234_);
v_res_240_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5(v_a_229_, v___x_230_, v___x_3847__boxed_237_, v_as_232_, v_sz_boxed_238_, v_i_boxed_239_, v_b_235_);
lean_dec_ref(v_as_232_);
lean_dec_ref(v___x_230_);
lean_dec_ref(v_a_229_);
return v_res_240_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6(lean_object* v___x_241_, uint8_t v___x_242_, lean_object* v_as_243_, size_t v_sz_244_, size_t v_i_245_, lean_object* v_b_246_){
_start:
{
uint8_t v___x_248_; 
v___x_248_ = lean_usize_dec_lt(v_i_245_, v_sz_244_);
if (v___x_248_ == 0)
{
lean_object* v___x_249_; 
v___x_249_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_249_, 0, v_b_246_);
return v___x_249_;
}
else
{
lean_object* v_a_250_; lean_object* v_csimp_251_; size_t v_sz_252_; size_t v___x_253_; lean_object* v___x_254_; 
v_a_250_ = lean_array_uget_borrowed(v_as_243_, v_i_245_);
v_csimp_251_ = lean_ctor_get(v_a_250_, 6);
v_sz_252_ = lean_array_size(v_csimp_251_);
v___x_253_ = ((size_t)0ULL);
v___x_254_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__5(v_a_250_, v___x_241_, v___x_242_, v_csimp_251_, v_sz_252_, v___x_253_, v_b_246_);
if (lean_obj_tag(v___x_254_) == 0)
{
lean_object* v_a_255_; size_t v___x_256_; size_t v___x_257_; 
v_a_255_ = lean_ctor_get(v___x_254_, 0);
lean_inc(v_a_255_);
lean_dec_ref_known(v___x_254_, 1);
v___x_256_ = ((size_t)1ULL);
v___x_257_ = lean_usize_add(v_i_245_, v___x_256_);
v_i_245_ = v___x_257_;
v_b_246_ = v_a_255_;
goto _start;
}
else
{
return v___x_254_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6___boxed(lean_object* v___x_259_, lean_object* v___x_260_, lean_object* v_as_261_, lean_object* v_sz_262_, lean_object* v_i_263_, lean_object* v_b_264_, lean_object* v___y_265_){
_start:
{
uint8_t v___x_3894__boxed_266_; size_t v_sz_boxed_267_; size_t v_i_boxed_268_; lean_object* v_res_269_; 
v___x_3894__boxed_266_ = lean_unbox(v___x_260_);
v_sz_boxed_267_ = lean_unbox_usize(v_sz_262_);
lean_dec(v_sz_262_);
v_i_boxed_268_ = lean_unbox_usize(v_i_263_);
lean_dec(v_i_263_);
v_res_269_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6(v___x_259_, v___x_3894__boxed_266_, v_as_261_, v_sz_boxed_267_, v_i_boxed_268_, v_b_264_);
lean_dec_ref(v_as_261_);
lean_dec_ref(v___x_259_);
return v_res_269_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0(uint8_t v___y_270_, lean_object* v_as_271_, size_t v_i_272_, size_t v_stop_273_){
_start:
{
uint8_t v___x_274_; 
v___x_274_ = lean_usize_dec_eq(v_i_272_, v_stop_273_);
if (v___x_274_ == 0)
{
lean_object* v___x_275_; lean_object* v_csimp_276_; uint8_t v___x_277_; lean_object* v___x_278_; lean_object* v___x_279_; uint8_t v___x_280_; 
v___x_275_ = lean_array_uget_borrowed(v_as_271_, v_i_272_);
v_csimp_276_ = lean_ctor_get(v___x_275_, 6);
v___x_277_ = 1;
v___x_278_ = lean_array_get_size(v_csimp_276_);
v___x_279_ = lean_unsigned_to_nat(0u);
v___x_280_ = lean_nat_dec_eq(v___x_278_, v___x_279_);
if (v___x_280_ == 0)
{
return v___x_277_;
}
else
{
if (v___y_270_ == 0)
{
size_t v___x_281_; size_t v___x_282_; 
v___x_281_ = ((size_t)1ULL);
v___x_282_ = lean_usize_add(v_i_272_, v___x_281_);
v_i_272_ = v___x_282_;
goto _start;
}
else
{
return v___x_277_;
}
}
}
else
{
uint8_t v___x_284_; 
v___x_284_ = 0;
return v___x_284_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0___boxed(lean_object* v___y_285_, lean_object* v_as_286_, lean_object* v_i_287_, lean_object* v_stop_288_){
_start:
{
uint8_t v___y_3919__boxed_289_; size_t v_i_boxed_290_; size_t v_stop_boxed_291_; uint8_t v_res_292_; lean_object* v_r_293_; 
v___y_3919__boxed_289_ = lean_unbox(v___y_285_);
v_i_boxed_290_ = lean_unbox_usize(v_i_287_);
lean_dec(v_i_287_);
v_stop_boxed_291_ = lean_unbox_usize(v_stop_288_);
lean_dec(v_stop_288_);
v_res_292_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0(v___y_3919__boxed_289_, v_as_286_, v_i_boxed_290_, v_stop_boxed_291_);
lean_dec_ref(v_as_286_);
v_r_293_ = lean_box(v_res_292_);
return v_r_293_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0(void){
_start:
{
uint8_t v___x_294_; lean_object* v___x_295_; 
v___x_294_ = 0;
v___x_295_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_294_);
return v___x_295_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1(lean_object* v_a_296_, lean_object* v_a_297_){
_start:
{
if (lean_obj_tag(v_a_296_) == 0)
{
lean_object* v___x_298_; 
v___x_298_ = lean_array_to_list(v_a_297_);
return v___x_298_;
}
else
{
lean_object* v_head_299_; lean_object* v_tail_300_; lean_object* v___x_302_; uint8_t v_isShared_303_; uint8_t v_isSharedCheck_316_; 
v_head_299_ = lean_ctor_get(v_a_296_, 0);
v_tail_300_ = lean_ctor_get(v_a_296_, 1);
v_isSharedCheck_316_ = !lean_is_exclusive(v_a_296_);
if (v_isSharedCheck_316_ == 0)
{
v___x_302_ = v_a_296_;
v_isShared_303_ = v_isSharedCheck_316_;
goto v_resetjp_301_;
}
else
{
lean_inc(v_tail_300_);
lean_inc(v_head_299_);
lean_dec(v_a_296_);
v___x_302_ = lean_box(0);
v_isShared_303_ = v_isSharedCheck_316_;
goto v_resetjp_301_;
}
v_resetjp_301_:
{
lean_object* v_id_304_; lean_object* v_label_x3f_305_; uint8_t v_status_306_; lean_object* v___x_307_; lean_object* v___x_308_; uint8_t v___x_309_; 
v_id_304_ = lean_ctor_get(v_head_299_, 0);
lean_inc_ref(v_id_304_);
v_label_x3f_305_ = lean_ctor_get(v_head_299_, 1);
lean_inc(v_label_x3f_305_);
v_status_306_ = lean_ctor_get_uint8(v_head_299_, sizeof(void*)*2);
lean_dec(v_head_299_);
v___x_307_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v_status_306_);
v___x_308_ = lean_obj_once(&lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0, &lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0_once, _init_lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1___closed__0);
v___x_309_ = lean_nat_dec_eq(v___x_307_, v___x_308_);
lean_dec(v___x_307_);
if (v___x_309_ == 0)
{
lean_dec(v_label_x3f_305_);
lean_dec_ref(v_id_304_);
lean_del_object(v___x_302_);
v_a_296_ = v_tail_300_;
goto _start;
}
else
{
lean_object* v___x_312_; 
if (v_isShared_303_ == 0)
{
lean_ctor_set_tag(v___x_302_, 0);
lean_ctor_set(v___x_302_, 1, v_label_x3f_305_);
lean_ctor_set(v___x_302_, 0, v_id_304_);
v___x_312_ = v___x_302_;
goto v_reusejp_311_;
}
else
{
lean_object* v_reuseFailAlloc_315_; 
v_reuseFailAlloc_315_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_315_, 0, v_id_304_);
lean_ctor_set(v_reuseFailAlloc_315_, 1, v_label_x3f_305_);
v___x_312_ = v_reuseFailAlloc_315_;
goto v_reusejp_311_;
}
v_reusejp_311_:
{
lean_object* v___x_313_; 
v___x_313_ = lean_array_push(v_a_297_, v___x_312_);
v_a_296_ = v_tail_300_;
v_a_297_ = v___x_313_;
goto _start;
}
}
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2(void){
_start:
{
lean_object* v___x_321_; lean_object* v___x_322_; lean_object* v___x_323_; 
v___x_321_ = lean_box(0);
v___x_322_ = lean_unsigned_to_nat(16u);
v___x_323_ = lean_mk_array(v___x_322_, v___x_321_);
return v___x_323_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3(void){
_start:
{
lean_object* v___x_324_; lean_object* v___x_325_; lean_object* v___x_326_; 
v___x_324_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2, &lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__2);
v___x_325_ = lean_unsigned_to_nat(0u);
v___x_326_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_326_, 0, v___x_325_);
lean_ctor_set(v___x_326_, 1, v___x_324_);
return v___x_326_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied(lean_object* v_backend_329_, lean_object* v_root_330_, lean_object* v_scan_331_, lean_object* v_saved_332_){
_start:
{
lean_object* v_inputs_337_; lean_object* v_functions_338_; lean_object* v___x_339_; lean_object* v___y_341_; lean_object* v___y_396_; lean_object* v___y_397_; lean_object* v___y_398_; lean_object* v___y_399_; lean_object* v___y_402_; lean_object* v___y_403_; lean_object* v___y_404_; lean_object* v___y_405_; lean_object* v___y_408_; lean_object* v___x_414_; lean_object* v___x_415_; uint8_t v___x_416_; 
v_inputs_337_ = lean_ctor_get(v_saved_332_, 0);
v_functions_338_ = lean_ctor_get(v_saved_332_, 3);
v___x_339_ = lean_unsigned_to_nat(0u);
v___x_414_ = lean_array_get_size(v_functions_338_);
v___x_415_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__4));
v___x_416_ = lean_nat_dec_lt(v___x_339_, v___x_414_);
if (v___x_416_ == 0)
{
v___y_408_ = v___x_415_;
goto v___jp_407_;
}
else
{
uint8_t v___x_417_; 
v___x_417_ = lean_nat_dec_le(v___x_414_, v___x_414_);
if (v___x_417_ == 0)
{
if (v___x_416_ == 0)
{
v___y_408_ = v___x_415_;
goto v___jp_407_;
}
else
{
size_t v___x_418_; size_t v___x_419_; lean_object* v___x_420_; 
v___x_418_ = ((size_t)0ULL);
v___x_419_ = lean_usize_of_nat(v___x_414_);
v___x_420_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_functionStatus_spec__5(v_scan_331_, v_functions_338_, v___x_418_, v___x_419_, v___x_415_);
v___y_408_ = v___x_420_;
goto v___jp_407_;
}
}
else
{
size_t v___x_421_; size_t v___x_422_; lean_object* v___x_423_; 
v___x_421_ = ((size_t)0ULL);
v___x_422_ = lean_usize_of_nat(v___x_414_);
v___x_423_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Verify_functionStatus_spec__5(v_scan_331_, v_functions_338_, v___x_421_, v___x_422_, v___x_415_);
v___y_408_ = v___x_423_;
goto v___jp_407_;
}
}
v___jp_334_:
{
lean_object* v___x_335_; lean_object* v___x_336_; 
v___x_335_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0));
v___x_336_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_336_, 0, v___x_335_);
return v___x_336_;
}
v___jp_340_:
{
lean_object* v_functionsError_342_; 
v_functionsError_342_ = lean_ctor_get(v_scan_331_, 8);
if (lean_obj_tag(v_functionsError_342_) == 0)
{
lean_object* v___x_343_; uint8_t v___x_344_; 
v___x_343_ = lean_array_get_size(v___y_341_);
v___x_344_ = lean_nat_dec_lt(v___x_339_, v___x_343_);
if (v___x_344_ == 0)
{
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_root_330_);
lean_dec_ref(v_backend_329_);
goto v___jp_334_;
}
else
{
if (v___x_344_ == 0)
{
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_root_330_);
lean_dec_ref(v_backend_329_);
goto v___jp_334_;
}
else
{
uint8_t v___x_345_; size_t v___x_346_; size_t v___x_347_; uint8_t v___x_348_; 
v___x_345_ = 0;
v___x_346_ = ((size_t)0ULL);
v___x_347_ = lean_usize_of_nat(v___x_343_);
v___x_348_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_applied_spec__0(v___x_345_, v___y_341_, v___x_346_, v___x_347_);
if (v___x_348_ == 0)
{
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_root_330_);
lean_dec_ref(v_backend_329_);
goto v___jp_334_;
}
else
{
lean_object* v___x_349_; 
v___x_349_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_proofSources(v_root_330_);
if (lean_obj_tag(v___x_349_) == 0)
{
lean_object* v_a_350_; lean_object* v___x_352_; uint8_t v_isShared_353_; uint8_t v_isSharedCheck_386_; 
v_a_350_ = lean_ctor_get(v___x_349_, 0);
v_isSharedCheck_386_ = !lean_is_exclusive(v___x_349_);
if (v_isSharedCheck_386_ == 0)
{
v___x_352_ = v___x_349_;
v_isShared_353_ = v_isSharedCheck_386_;
goto v_resetjp_351_;
}
else
{
lean_inc(v_a_350_);
lean_dec(v___x_349_);
v___x_352_ = lean_box(0);
v_isShared_353_ = v_isSharedCheck_386_;
goto v_resetjp_351_;
}
v_resetjp_351_:
{
if (lean_obj_tag(v_a_350_) == 1)
{
lean_object* v_a_354_; lean_object* v___x_355_; 
lean_del_object(v___x_352_);
v_a_354_ = lean_ctor_get(v_a_350_, 0);
lean_inc(v_a_354_);
lean_dec_ref_known(v_a_350_, 1);
lean_inc_ref(v_backend_329_);
v___x_355_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_inputs(v_backend_329_, v_scan_331_, v_a_354_);
if (lean_obj_tag(v___x_355_) == 0)
{
lean_object* v_a_356_; lean_object* v___x_358_; uint8_t v_isShared_359_; uint8_t v_isSharedCheck_373_; 
v_a_356_ = lean_ctor_get(v___x_355_, 0);
v_isSharedCheck_373_ = !lean_is_exclusive(v___x_355_);
if (v_isSharedCheck_373_ == 0)
{
v___x_358_ = v___x_355_;
v_isShared_359_ = v_isSharedCheck_373_;
goto v_resetjp_357_;
}
else
{
lean_inc(v_a_356_);
lean_dec(v___x_355_);
v___x_358_ = lean_box(0);
v_isShared_359_ = v_isSharedCheck_373_;
goto v_resetjp_357_;
}
v_resetjp_357_:
{
uint8_t v___x_360_; 
v___x_360_ = lp_leanfran_x2dcpp_Leanfran_Embed_instBEqLockInputs_beq(v_inputs_337_, v_a_356_);
lean_dec(v_a_356_);
if (v___x_360_ == 0)
{
lean_object* v___x_361_; lean_object* v___x_363_; 
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_backend_329_);
v___x_361_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0));
if (v_isShared_359_ == 0)
{
lean_ctor_set(v___x_358_, 0, v___x_361_);
v___x_363_ = v___x_358_;
goto v_reusejp_362_;
}
else
{
lean_object* v_reuseFailAlloc_364_; 
v_reuseFailAlloc_364_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_364_, 0, v___x_361_);
v___x_363_ = v_reuseFailAlloc_364_;
goto v_reusejp_362_;
}
v_reusejp_362_:
{
return v___x_363_;
}
}
else
{
lean_object* v___x_365_; lean_object* v___x_366_; lean_object* v___x_367_; lean_object* v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; size_t v_sz_371_; lean_object* v___x_372_; 
lean_del_object(v___x_358_);
lean_inc_ref(v___y_341_);
v___x_365_ = lp_leanfran_x2dcpp_Leanfran_Embed_Verify_functionRows(v_backend_329_, v_scan_331_, v___y_341_, v___x_348_);
v___x_366_ = lean_array_to_list(v___x_365_);
v___x_367_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__1));
v___x_368_ = lp_leanfran_x2dcpp_List_filterMapTR_go___at___00Leanfran_Embed_Csimp_applied_spec__1(v___x_366_, v___x_367_);
v___x_369_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__3);
v___x_370_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(v___x_368_, v___x_369_);
lean_dec(v___x_368_);
v_sz_371_ = lean_array_size(v___y_341_);
v___x_372_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_applied_spec__6(v___x_370_, v___x_360_, v___y_341_, v_sz_371_, v___x_346_, v___x_367_);
lean_dec_ref(v___y_341_);
lean_dec_ref(v___x_370_);
return v___x_372_;
}
}
}
else
{
lean_object* v_a_374_; lean_object* v___x_376_; uint8_t v_isShared_377_; uint8_t v_isSharedCheck_381_; 
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_backend_329_);
v_a_374_ = lean_ctor_get(v___x_355_, 0);
v_isSharedCheck_381_ = !lean_is_exclusive(v___x_355_);
if (v_isSharedCheck_381_ == 0)
{
v___x_376_ = v___x_355_;
v_isShared_377_ = v_isSharedCheck_381_;
goto v_resetjp_375_;
}
else
{
lean_inc(v_a_374_);
lean_dec(v___x_355_);
v___x_376_ = lean_box(0);
v_isShared_377_ = v_isSharedCheck_381_;
goto v_resetjp_375_;
}
v_resetjp_375_:
{
lean_object* v___x_379_; 
if (v_isShared_377_ == 0)
{
v___x_379_ = v___x_376_;
goto v_reusejp_378_;
}
else
{
lean_object* v_reuseFailAlloc_380_; 
v_reuseFailAlloc_380_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_380_, 0, v_a_374_);
v___x_379_ = v_reuseFailAlloc_380_;
goto v_reusejp_378_;
}
v_reusejp_378_:
{
return v___x_379_;
}
}
}
}
else
{
lean_object* v___x_382_; lean_object* v___x_384_; 
lean_dec(v_a_350_);
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_backend_329_);
v___x_382_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0));
if (v_isShared_353_ == 0)
{
lean_ctor_set(v___x_352_, 0, v___x_382_);
v___x_384_ = v___x_352_;
goto v_reusejp_383_;
}
else
{
lean_object* v_reuseFailAlloc_385_; 
v_reuseFailAlloc_385_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_385_, 0, v___x_382_);
v___x_384_ = v_reuseFailAlloc_385_;
goto v_reusejp_383_;
}
v_reusejp_383_:
{
return v___x_384_;
}
}
}
}
else
{
lean_object* v_a_387_; lean_object* v___x_389_; uint8_t v_isShared_390_; uint8_t v_isSharedCheck_394_; 
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_backend_329_);
v_a_387_ = lean_ctor_get(v___x_349_, 0);
v_isSharedCheck_394_ = !lean_is_exclusive(v___x_349_);
if (v_isSharedCheck_394_ == 0)
{
v___x_389_ = v___x_349_;
v_isShared_390_ = v_isSharedCheck_394_;
goto v_resetjp_388_;
}
else
{
lean_inc(v_a_387_);
lean_dec(v___x_349_);
v___x_389_ = lean_box(0);
v_isShared_390_ = v_isSharedCheck_394_;
goto v_resetjp_388_;
}
v_resetjp_388_:
{
lean_object* v___x_392_; 
if (v_isShared_390_ == 0)
{
v___x_392_ = v___x_389_;
goto v_reusejp_391_;
}
else
{
lean_object* v_reuseFailAlloc_393_; 
v_reuseFailAlloc_393_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_393_, 0, v_a_387_);
v___x_392_ = v_reuseFailAlloc_393_;
goto v_reusejp_391_;
}
v_reusejp_391_:
{
return v___x_392_;
}
}
}
}
}
}
}
else
{
lean_dec_ref(v___y_341_);
lean_dec_ref(v_scan_331_);
lean_dec_ref(v_root_330_);
lean_dec_ref(v_backend_329_);
goto v___jp_334_;
}
}
v___jp_395_:
{
lean_object* v___x_400_; 
v___x_400_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Verify_functionRows_spec__8___redArg(v___y_396_, v___y_398_, v___y_397_, v___y_399_);
lean_dec(v___y_399_);
lean_dec(v___y_396_);
v___y_341_ = v___x_400_;
goto v___jp_340_;
}
v___jp_401_:
{
uint8_t v___x_406_; 
v___x_406_ = lean_nat_dec_le(v___y_405_, v___y_403_);
if (v___x_406_ == 0)
{
lean_dec(v___y_403_);
lean_inc(v___y_405_);
v___y_396_ = v___y_402_;
v___y_397_ = v___y_405_;
v___y_398_ = v___y_404_;
v___y_399_ = v___y_405_;
goto v___jp_395_;
}
else
{
v___y_396_ = v___y_402_;
v___y_397_ = v___y_405_;
v___y_398_ = v___y_404_;
v___y_399_ = v___y_403_;
goto v___jp_395_;
}
}
v___jp_407_:
{
lean_object* v___x_409_; uint8_t v___x_410_; 
v___x_409_ = lean_array_get_size(v___y_408_);
v___x_410_ = lean_nat_dec_eq(v___x_409_, v___x_339_);
if (v___x_410_ == 0)
{
lean_object* v___x_411_; lean_object* v___x_412_; uint8_t v___x_413_; 
v___x_411_ = lean_unsigned_to_nat(1u);
v___x_412_ = lean_nat_sub(v___x_409_, v___x_411_);
v___x_413_ = lean_nat_dec_le(v___x_339_, v___x_412_);
if (v___x_413_ == 0)
{
lean_inc(v___x_412_);
v___y_402_ = v___x_409_;
v___y_403_ = v___x_412_;
v___y_404_ = v___y_408_;
v___y_405_ = v___x_412_;
goto v___jp_401_;
}
else
{
v___y_402_ = v___x_409_;
v___y_403_ = v___x_412_;
v___y_404_ = v___y_408_;
v___y_405_ = v___x_339_;
goto v___jp_401_;
}
}
else
{
v___y_341_ = v___y_408_;
goto v___jp_340_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___boxed(lean_object* v_backend_424_, lean_object* v_root_425_, lean_object* v_scan_426_, lean_object* v_saved_427_, lean_object* v_a_428_){
_start:
{
lean_object* v_res_429_; 
v_res_429_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied(v_backend_424_, v_root_425_, v_scan_426_, v_saved_427_);
lean_dec_ref(v_saved_427_);
return v_res_429_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3(lean_object* v_00_u03b2_430_, lean_object* v_m_431_, lean_object* v_a_432_){
_start:
{
uint8_t v___x_433_; 
v___x_433_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___redArg(v_m_431_, v_a_432_);
return v___x_433_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3___boxed(lean_object* v_00_u03b2_434_, lean_object* v_m_435_, lean_object* v_a_436_){
_start:
{
uint8_t v_res_437_; lean_object* v_r_438_; 
v_res_437_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3(v_00_u03b2_434_, v_m_435_, v_a_436_);
lean_dec_ref(v_a_436_);
lean_dec_ref(v_m_435_);
v_r_438_ = lean_box(v_res_437_);
return v_r_438_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2(lean_object* v_00_u03b2_439_, lean_object* v_m_440_, lean_object* v_a_441_, lean_object* v_b_442_){
_start:
{
lean_object* v___x_443_; 
v___x_443_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2___redArg(v_m_440_, v_a_441_, v_b_442_);
return v___x_443_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3(lean_object* v_as_444_, lean_object* v_as_x27_445_, lean_object* v_b_446_, lean_object* v_a_447_){
_start:
{
lean_object* v___x_448_; 
v___x_448_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___redArg(v_as_x27_445_, v_b_446_);
return v___x_448_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3___boxed(lean_object* v_as_449_, lean_object* v_as_x27_450_, lean_object* v_b_451_, lean_object* v_a_452_){
_start:
{
lean_object* v_res_453_; 
v_res_453_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__3(v_as_449_, v_as_x27_450_, v_b_451_, v_a_452_);
lean_dec(v_as_x27_450_);
lean_dec(v_as_449_);
return v_res_453_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5(lean_object* v_00_u03b2_454_, lean_object* v_a_455_, lean_object* v_x_456_){
_start:
{
uint8_t v___x_457_; 
v___x_457_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___redArg(v_a_455_, v_x_456_);
return v___x_457_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5___boxed(lean_object* v_00_u03b2_458_, lean_object* v_a_459_, lean_object* v_x_460_){
_start:
{
uint8_t v_res_461_; lean_object* v_r_462_; 
v_res_461_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Csimp_applied_spec__3_spec__5(v_00_u03b2_458_, v_a_459_, v_x_460_);
lean_dec(v_x_460_);
lean_dec_ref(v_a_459_);
v_r_462_ = lean_box(v_res_461_);
return v_r_462_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3(lean_object* v_00_u03b2_463_, lean_object* v_data_464_){
_start:
{
lean_object* v___x_465_; 
v___x_465_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3___redArg(v_data_464_);
return v___x_465_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8(lean_object* v_00_u03b2_466_, lean_object* v_i_467_, lean_object* v_source_468_, lean_object* v_target_469_){
_start:
{
lean_object* v___x_470_; 
v___x_470_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8___redArg(v_i_467_, v_source_468_, v_target_469_);
return v___x_470_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11(lean_object* v_00_u03b2_471_, lean_object* v_x_472_, lean_object* v_x_473_){
_start:
{
lean_object* v___x_474_; 
v___x_474_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Std_DHashMap_Internal_Raw_u2080_Const_insertManyIfNewUnit___at___00Leanfran_Embed_Csimp_applied_spec__2_spec__2_spec__3_spec__8_spec__11___redArg(v_x_472_, v_x_473_);
return v___x_474_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma(lean_object* v_lib_484_, lean_object* v_c_485_){
_start:
{
lean_object* v_spec_486_; lean_object* v_extern_487_; lean_object* v___x_488_; lean_object* v___x_489_; lean_object* v___x_490_; lean_object* v___x_491_; lean_object* v___x_492_; lean_object* v___x_493_; lean_object* v___x_494_; lean_object* v___x_495_; lean_object* v___x_496_; lean_object* v___x_497_; lean_object* v___x_498_; lean_object* v___x_499_; lean_object* v___x_500_; lean_object* v___x_501_; lean_object* v___x_502_; lean_object* v___x_503_; lean_object* v___x_504_; lean_object* v___x_505_; lean_object* v___x_506_; lean_object* v___x_507_; lean_object* v___x_508_; lean_object* v___x_509_; lean_object* v___x_510_; lean_object* v___x_511_; lean_object* v___x_512_; lean_object* v___x_513_; lean_object* v___x_514_; lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; 
v_spec_486_ = lean_ctor_get(v_c_485_, 1);
v_extern_487_ = lean_ctor_get(v_c_485_, 2);
v___x_488_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__0));
lean_inc_ref(v_extern_487_);
v___x_489_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_489_, 0, v_extern_487_);
v___x_490_ = l_Lean_Json_compress(v___x_489_);
v___x_491_ = lean_string_append(v___x_488_, v___x_490_);
lean_dec_ref(v___x_490_);
v___x_492_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__1));
v___x_493_ = lean_string_append(v___x_491_, v___x_492_);
v___x_494_ = lean_string_append(v___x_493_, v_lib_484_);
v___x_495_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__2));
v___x_496_ = lean_string_append(v___x_494_, v___x_495_);
v___x_497_ = lean_string_append(v___x_496_, v_spec_486_);
v___x_498_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__3));
v___x_499_ = lean_string_append(v___x_497_, v___x_498_);
v___x_500_ = lean_string_append(v___x_499_, v_spec_486_);
v___x_501_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__4));
v___x_502_ = lean_string_append(v___x_500_, v___x_501_);
v___x_503_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__5));
v___x_504_ = lean_string_append(v___x_503_, v_lib_484_);
v___x_505_ = lean_string_append(v___x_504_, v___x_495_);
v___x_506_ = lean_string_append(v___x_505_, v_spec_486_);
v___x_507_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__6));
v___x_508_ = lean_string_append(v___x_506_, v___x_507_);
v___x_509_ = lean_string_append(v___x_508_, v_spec_486_);
v___x_510_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__7));
v___x_511_ = lean_string_append(v___x_509_, v___x_510_);
v___x_512_ = lean_string_append(v___x_511_, v_lib_484_);
v___x_513_ = lean_string_append(v___x_512_, v___x_495_);
v___x_514_ = lean_string_append(v___x_513_, v_spec_486_);
v___x_515_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__8));
v___x_516_ = lean_string_append(v___x_514_, v___x_515_);
v___x_517_ = lean_string_append(v___x_502_, v___x_516_);
lean_dec_ref(v___x_516_);
return v___x_517_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___boxed(lean_object* v_lib_518_, lean_object* v_c_519_){
_start:
{
lean_object* v_res_520_; 
v_res_520_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma(v_lib_518_, v_c_519_);
lean_dec_ref(v_c_519_);
lean_dec_ref(v_lib_518_);
return v_res_520_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0(lean_object* v_as_521_, size_t v_sz_522_, size_t v_i_523_, lean_object* v_b_524_){
_start:
{
lean_object* v_a_526_; uint8_t v___x_530_; 
v___x_530_ = lean_usize_dec_lt(v_i_523_, v_sz_522_);
if (v___x_530_ == 0)
{
return v_b_524_;
}
else
{
lean_object* v_a_531_; lean_object* v_module_532_; uint8_t v___x_533_; 
v_a_531_ = lean_array_uget_borrowed(v_as_521_, v_i_523_);
v_module_532_ = lean_ctor_get(v_a_531_, 3);
v___x_533_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v_b_524_, v_module_532_);
if (v___x_533_ == 0)
{
lean_object* v___x_534_; 
lean_inc_ref(v_module_532_);
v___x_534_ = lean_array_push(v_b_524_, v_module_532_);
v_a_526_ = v___x_534_;
goto v___jp_525_;
}
else
{
v_a_526_ = v_b_524_;
goto v___jp_525_;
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
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0___boxed(lean_object* v_as_535_, lean_object* v_sz_536_, lean_object* v_i_537_, lean_object* v_b_538_){
_start:
{
size_t v_sz_boxed_539_; size_t v_i_boxed_540_; lean_object* v_res_541_; 
v_sz_boxed_539_ = lean_unbox_usize(v_sz_536_);
lean_dec(v_sz_536_);
v_i_boxed_540_ = lean_unbox_usize(v_i_537_);
lean_dec(v_i_537_);
v_res_541_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0(v_as_535_, v_sz_boxed_539_, v_i_boxed_540_, v_b_538_);
lean_dec_ref(v_as_535_);
return v_res_541_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg(lean_object* v_hi_542_, lean_object* v_pivot_543_, lean_object* v_as_544_, lean_object* v_i_545_, lean_object* v_k_546_){
_start:
{
uint8_t v___x_547_; 
v___x_547_ = lean_nat_dec_lt(v_k_546_, v_hi_542_);
if (v___x_547_ == 0)
{
lean_object* v___x_548_; lean_object* v___x_549_; 
lean_dec(v_k_546_);
v___x_548_ = lean_array_fswap(v_as_544_, v_i_545_, v_hi_542_);
v___x_549_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_549_, 0, v_i_545_);
lean_ctor_set(v___x_549_, 1, v___x_548_);
return v___x_549_;
}
else
{
lean_object* v___x_550_; lean_object* v_spec_551_; lean_object* v_spec_552_; uint8_t v___x_553_; 
v___x_550_ = lean_array_fget_borrowed(v_as_544_, v_k_546_);
v_spec_551_ = lean_ctor_get(v___x_550_, 1);
v_spec_552_ = lean_ctor_get(v_pivot_543_, 1);
v___x_553_ = lean_string_dec_lt(v_spec_551_, v_spec_552_);
if (v___x_553_ == 0)
{
lean_object* v___x_554_; lean_object* v___x_555_; 
v___x_554_ = lean_unsigned_to_nat(1u);
v___x_555_ = lean_nat_add(v_k_546_, v___x_554_);
lean_dec(v_k_546_);
v_k_546_ = v___x_555_;
goto _start;
}
else
{
lean_object* v___x_557_; lean_object* v___x_558_; lean_object* v___x_559_; lean_object* v___x_560_; 
v___x_557_ = lean_array_fswap(v_as_544_, v_i_545_, v_k_546_);
v___x_558_ = lean_unsigned_to_nat(1u);
v___x_559_ = lean_nat_add(v_i_545_, v___x_558_);
lean_dec(v_i_545_);
v___x_560_ = lean_nat_add(v_k_546_, v___x_558_);
lean_dec(v_k_546_);
v_as_544_ = v___x_557_;
v_i_545_ = v___x_559_;
v_k_546_ = v___x_560_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg___boxed(lean_object* v_hi_562_, lean_object* v_pivot_563_, lean_object* v_as_564_, lean_object* v_i_565_, lean_object* v_k_566_){
_start:
{
lean_object* v_res_567_; 
v_res_567_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg(v_hi_562_, v_pivot_563_, v_as_564_, v_i_565_, v_k_566_);
lean_dec_ref(v_pivot_563_);
lean_dec(v_hi_562_);
return v_res_567_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(lean_object* v_x1_568_, lean_object* v_x2_569_){
_start:
{
lean_object* v_spec_570_; lean_object* v_spec_571_; uint8_t v___x_572_; 
v_spec_570_ = lean_ctor_get(v_x1_568_, 1);
v_spec_571_ = lean_ctor_get(v_x2_569_, 1);
v___x_572_ = lean_string_dec_lt(v_spec_570_, v_spec_571_);
return v___x_572_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0___boxed(lean_object* v_x1_573_, lean_object* v_x2_574_){
_start:
{
uint8_t v_res_575_; lean_object* v_r_576_; 
v_res_575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(v_x1_573_, v_x2_574_);
lean_dec_ref(v_x2_574_);
lean_dec_ref(v_x1_573_);
v_r_576_ = lean_box(v_res_575_);
return v_r_576_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(lean_object* v_n_577_, lean_object* v_as_578_, lean_object* v_lo_579_, lean_object* v_hi_580_){
_start:
{
lean_object* v___y_582_; uint8_t v___x_592_; 
v___x_592_ = lean_nat_dec_lt(v_lo_579_, v_hi_580_);
if (v___x_592_ == 0)
{
lean_dec(v_lo_579_);
return v_as_578_;
}
else
{
lean_object* v___x_593_; lean_object* v___x_594_; lean_object* v_mid_595_; lean_object* v___y_597_; lean_object* v___y_603_; lean_object* v___x_608_; lean_object* v___x_609_; uint8_t v___x_610_; 
v___x_593_ = lean_nat_add(v_lo_579_, v_hi_580_);
v___x_594_ = lean_unsigned_to_nat(1u);
v_mid_595_ = lean_nat_shiftr(v___x_593_, v___x_594_);
lean_dec(v___x_593_);
v___x_608_ = lean_array_fget_borrowed(v_as_578_, v_mid_595_);
v___x_609_ = lean_array_fget_borrowed(v_as_578_, v_lo_579_);
v___x_610_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(v___x_608_, v___x_609_);
if (v___x_610_ == 0)
{
v___y_603_ = v_as_578_;
goto v___jp_602_;
}
else
{
lean_object* v___x_611_; 
v___x_611_ = lean_array_fswap(v_as_578_, v_lo_579_, v_mid_595_);
v___y_603_ = v___x_611_;
goto v___jp_602_;
}
v___jp_596_:
{
lean_object* v___x_598_; lean_object* v___x_599_; uint8_t v___x_600_; 
v___x_598_ = lean_array_fget_borrowed(v___y_597_, v_mid_595_);
v___x_599_ = lean_array_fget_borrowed(v___y_597_, v_hi_580_);
v___x_600_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(v___x_598_, v___x_599_);
if (v___x_600_ == 0)
{
lean_dec(v_mid_595_);
v___y_582_ = v___y_597_;
goto v___jp_581_;
}
else
{
lean_object* v___x_601_; 
v___x_601_ = lean_array_fswap(v___y_597_, v_mid_595_, v_hi_580_);
lean_dec(v_mid_595_);
v___y_582_ = v___x_601_;
goto v___jp_581_;
}
}
v___jp_602_:
{
lean_object* v___x_604_; lean_object* v___x_605_; uint8_t v___x_606_; 
v___x_604_ = lean_array_fget_borrowed(v___y_603_, v_hi_580_);
v___x_605_ = lean_array_fget_borrowed(v___y_603_, v_lo_579_);
v___x_606_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___lam__0(v___x_604_, v___x_605_);
if (v___x_606_ == 0)
{
v___y_597_ = v___y_603_;
goto v___jp_596_;
}
else
{
lean_object* v___x_607_; 
v___x_607_ = lean_array_fswap(v___y_603_, v_lo_579_, v_hi_580_);
v___y_597_ = v___x_607_;
goto v___jp_596_;
}
}
}
v___jp_581_:
{
lean_object* v_pivot_583_; lean_object* v___x_584_; lean_object* v_fst_585_; lean_object* v_snd_586_; uint8_t v___x_587_; 
v_pivot_583_ = lean_array_fget(v___y_582_, v_hi_580_);
lean_inc_n(v_lo_579_, 2);
v___x_584_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg(v_hi_580_, v_pivot_583_, v___y_582_, v_lo_579_, v_lo_579_);
lean_dec(v_pivot_583_);
v_fst_585_ = lean_ctor_get(v___x_584_, 0);
lean_inc(v_fst_585_);
v_snd_586_ = lean_ctor_get(v___x_584_, 1);
lean_inc(v_snd_586_);
lean_dec_ref(v___x_584_);
v___x_587_ = lean_nat_dec_le(v_hi_580_, v_fst_585_);
if (v___x_587_ == 0)
{
lean_object* v___x_588_; lean_object* v___x_589_; lean_object* v___x_590_; 
v___x_588_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(v_n_577_, v_snd_586_, v_lo_579_, v_fst_585_);
v___x_589_ = lean_unsigned_to_nat(1u);
v___x_590_ = lean_nat_add(v_fst_585_, v___x_589_);
lean_dec(v_fst_585_);
v_as_578_ = v___x_588_;
v_lo_579_ = v___x_590_;
goto _start;
}
else
{
lean_dec(v_fst_585_);
lean_dec(v_lo_579_);
return v_snd_586_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg___boxed(lean_object* v_n_612_, lean_object* v_as_613_, lean_object* v_lo_614_, lean_object* v_hi_615_){
_start:
{
lean_object* v_res_616_; 
v_res_616_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(v_n_612_, v_as_613_, v_lo_614_, v_hi_615_);
lean_dec(v_hi_615_);
lean_dec(v_n_612_);
return v_res_616_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3(lean_object* v_a_617_, lean_object* v_as_618_, size_t v_i_619_, size_t v_stop_620_, lean_object* v_b_621_){
_start:
{
lean_object* v___y_623_; uint8_t v___x_627_; 
v___x_627_ = lean_usize_dec_eq(v_i_619_, v_stop_620_);
if (v___x_627_ == 0)
{
lean_object* v___x_628_; lean_object* v_module_629_; uint8_t v___x_630_; 
v___x_628_ = lean_array_uget_borrowed(v_as_618_, v_i_619_);
v_module_629_ = lean_ctor_get(v___x_628_, 3);
v___x_630_ = lean_string_dec_eq(v_module_629_, v_a_617_);
if (v___x_630_ == 0)
{
v___y_623_ = v_b_621_;
goto v___jp_622_;
}
else
{
lean_object* v___x_631_; 
lean_inc(v___x_628_);
v___x_631_ = lean_array_push(v_b_621_, v___x_628_);
v___y_623_ = v___x_631_;
goto v___jp_622_;
}
}
else
{
return v_b_621_;
}
v___jp_622_:
{
size_t v___x_624_; size_t v___x_625_; 
v___x_624_ = ((size_t)1ULL);
v___x_625_ = lean_usize_add(v_i_619_, v___x_624_);
v_i_619_ = v___x_625_;
v_b_621_ = v___y_623_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3___boxed(lean_object* v_a_632_, lean_object* v_as_633_, lean_object* v_i_634_, lean_object* v_stop_635_, lean_object* v_b_636_){
_start:
{
size_t v_i_boxed_637_; size_t v_stop_boxed_638_; lean_object* v_res_639_; 
v_i_boxed_637_ = lean_unbox_usize(v_i_634_);
lean_dec(v_i_634_);
v_stop_boxed_638_ = lean_unbox_usize(v_stop_635_);
lean_dec(v_stop_635_);
v_res_639_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3(v_a_632_, v_as_633_, v_i_boxed_637_, v_stop_boxed_638_, v_b_636_);
lean_dec_ref(v_as_633_);
lean_dec_ref(v_a_632_);
return v_res_639_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5(lean_object* v_a_643_, lean_object* v_as_644_, size_t v_sz_645_, size_t v_i_646_, lean_object* v_b_647_){
_start:
{
uint8_t v___x_648_; 
v___x_648_ = lean_usize_dec_lt(v_i_646_, v_sz_645_);
if (v___x_648_ == 0)
{
lean_dec_ref(v_a_643_);
lean_inc_ref(v_b_647_);
return v_b_647_;
}
else
{
lean_object* v_a_649_; lean_object* v_module_650_; lean_object* v___x_651_; lean_object* v___x_652_; lean_object* v___x_653_; uint8_t v___x_654_; 
v_a_649_ = lean_array_uget_borrowed(v_as_644_, v_i_646_);
v_module_650_ = lean_ctor_get(v_a_649_, 1);
v___x_651_ = lean_box(0);
lean_inc_ref(v_module_650_);
v___x_652_ = l_String_toName(v_module_650_);
lean_inc_ref(v_a_643_);
v___x_653_ = l_String_toName(v_a_643_);
v___x_654_ = lean_name_eq(v___x_652_, v___x_653_);
lean_dec(v___x_653_);
lean_dec(v___x_652_);
if (v___x_654_ == 0)
{
lean_object* v___x_655_; size_t v___x_656_; size_t v___x_657_; 
v___x_655_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___closed__0));
v___x_656_ = ((size_t)1ULL);
v___x_657_ = lean_usize_add(v_i_646_, v___x_656_);
v_i_646_ = v___x_657_;
v_b_647_ = v___x_655_;
goto _start;
}
else
{
lean_object* v___x_659_; lean_object* v___x_660_; lean_object* v___x_661_; 
lean_dec_ref(v_a_643_);
lean_inc(v_a_649_);
v___x_659_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_659_, 0, v_a_649_);
v___x_660_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_660_, 0, v___x_659_);
v___x_661_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_661_, 0, v___x_660_);
lean_ctor_set(v___x_661_, 1, v___x_651_);
return v___x_661_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___boxed(lean_object* v_a_662_, lean_object* v_as_663_, lean_object* v_sz_664_, lean_object* v_i_665_, lean_object* v_b_666_){
_start:
{
size_t v_sz_boxed_667_; size_t v_i_boxed_668_; lean_object* v_res_669_; 
v_sz_boxed_667_ = lean_unbox_usize(v_sz_664_);
lean_dec(v_sz_664_);
v_i_boxed_668_ = lean_unbox_usize(v_i_665_);
lean_dec(v_i_665_);
v_res_669_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5(v_a_662_, v_as_663_, v_sz_boxed_667_, v_i_boxed_668_, v_b_666_);
lean_dec_ref(v_b_666_);
lean_dec_ref(v_as_663_);
return v_res_669_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1(lean_object* v___x_670_, size_t v_sz_671_, size_t v_i_672_, lean_object* v_bs_673_){
_start:
{
uint8_t v___x_674_; 
v___x_674_ = lean_usize_dec_lt(v_i_672_, v_sz_671_);
if (v___x_674_ == 0)
{
return v_bs_673_;
}
else
{
lean_object* v_v_675_; lean_object* v___x_676_; lean_object* v_bs_x27_677_; lean_object* v___x_678_; size_t v___x_679_; size_t v___x_680_; lean_object* v___x_681_; 
v_v_675_ = lean_array_uget(v_bs_673_, v_i_672_);
v___x_676_ = lean_unsigned_to_nat(0u);
v_bs_x27_677_ = lean_array_uset(v_bs_673_, v_i_672_, v___x_676_);
v___x_678_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma(v___x_670_, v_v_675_);
lean_dec(v_v_675_);
v___x_679_ = ((size_t)1ULL);
v___x_680_ = lean_usize_add(v_i_672_, v___x_679_);
v___x_681_ = lean_array_uset(v_bs_x27_677_, v_i_672_, v___x_678_);
v_i_672_ = v___x_680_;
v_bs_673_ = v___x_681_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1___boxed(lean_object* v___x_683_, lean_object* v_sz_684_, lean_object* v_i_685_, lean_object* v_bs_686_){
_start:
{
size_t v_sz_boxed_687_; size_t v_i_boxed_688_; lean_object* v_res_689_; 
v_sz_boxed_687_ = lean_unbox_usize(v_sz_684_);
lean_dec(v_sz_684_);
v_i_boxed_688_ = lean_unbox_usize(v_i_685_);
lean_dec(v_i_685_);
v_res_689_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1(v___x_683_, v_sz_boxed_687_, v_i_boxed_688_, v_bs_686_);
lean_dec_ref(v___x_683_);
return v_res_689_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_modules_spec__4(lean_object* v_a_690_, lean_object* v_a_691_){
_start:
{
if (lean_obj_tag(v_a_690_) == 0)
{
lean_object* v___x_692_; 
v___x_692_ = l_List_reverse___redArg(v_a_691_);
return v___x_692_;
}
else
{
lean_object* v_head_693_; lean_object* v_tail_694_; lean_object* v___x_696_; uint8_t v_isShared_697_; uint8_t v_isSharedCheck_704_; 
v_head_693_ = lean_ctor_get(v_a_690_, 0);
v_tail_694_ = lean_ctor_get(v_a_690_, 1);
v_isSharedCheck_704_ = !lean_is_exclusive(v_a_690_);
if (v_isSharedCheck_704_ == 0)
{
v___x_696_ = v_a_690_;
v_isShared_697_ = v_isSharedCheck_704_;
goto v_resetjp_695_;
}
else
{
lean_inc(v_tail_694_);
lean_inc(v_head_693_);
lean_dec(v_a_690_);
v___x_696_ = lean_box(0);
v_isShared_697_ = v_isSharedCheck_704_;
goto v_resetjp_695_;
}
v_resetjp_695_:
{
uint8_t v___x_698_; lean_object* v___x_699_; lean_object* v___x_701_; 
v___x_698_ = 0;
v___x_699_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_head_693_, v___x_698_);
if (v_isShared_697_ == 0)
{
lean_ctor_set(v___x_696_, 1, v_a_691_);
lean_ctor_set(v___x_696_, 0, v___x_699_);
v___x_701_ = v___x_696_;
goto v_reusejp_700_;
}
else
{
lean_object* v_reuseFailAlloc_703_; 
v_reuseFailAlloc_703_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_703_, 0, v___x_699_);
lean_ctor_set(v_reuseFailAlloc_703_, 1, v_a_691_);
v___x_701_ = v_reuseFailAlloc_703_;
goto v_reusejp_700_;
}
v_reusejp_700_:
{
v_a_690_ = v_tail_694_;
v_a_691_ = v___x_701_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6(lean_object* v_backend_709_, lean_object* v_applied_710_, lean_object* v_scan_711_, lean_object* v_as_712_, size_t v_sz_713_, size_t v_i_714_, lean_object* v_b_715_){
_start:
{
lean_object* v_a_717_; uint8_t v___x_721_; 
v___x_721_ = lean_usize_dec_lt(v_i_714_, v_sz_713_);
if (v___x_721_ == 0)
{
lean_dec_ref(v_backend_709_);
return v_b_715_;
}
else
{
lean_object* v_blocks_722_; lean_object* v_a_723_; lean_object* v___y_725_; lean_object* v___y_726_; lean_object* v___y_727_; lean_object* v___y_728_; lean_object* v___y_748_; lean_object* v___y_749_; lean_object* v___y_750_; lean_object* v___y_751_; lean_object* v___y_766_; lean_object* v___y_767_; lean_object* v___y_768_; lean_object* v___y_769_; lean_object* v___y_770_; lean_object* v___y_771_; lean_object* v___y_772_; lean_object* v___y_775_; lean_object* v___y_776_; lean_object* v___y_777_; lean_object* v___y_778_; lean_object* v___y_779_; lean_object* v___y_780_; lean_object* v___y_781_; lean_object* v___x_783_; lean_object* v___x_784_; size_t v_sz_785_; size_t v___x_786_; lean_object* v___x_787_; lean_object* v_fst_788_; lean_object* v___x_789_; lean_object* v___x_790_; lean_object* v___y_792_; lean_object* v___y_793_; lean_object* v___y_794_; lean_object* v___y_795_; lean_object* v___y_801_; lean_object* v___y_802_; lean_object* v___y_813_; lean_object* v___y_814_; lean_object* v___y_820_; 
v_blocks_722_ = lean_ctor_get(v_scan_711_, 3);
v_a_723_ = lean_array_uget_borrowed(v_as_712_, v_i_714_);
v___x_783_ = lean_box(0);
v___x_784_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5___closed__0));
v_sz_785_ = lean_array_size(v_blocks_722_);
v___x_786_ = ((size_t)0ULL);
lean_inc(v_a_723_);
v___x_787_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__5(v_a_723_, v_blocks_722_, v_sz_785_, v___x_786_, v___x_784_);
v_fst_788_ = lean_ctor_get(v___x_787_, 0);
lean_inc(v_fst_788_);
lean_dec_ref(v___x_787_);
v___x_789_ = lean_unsigned_to_nat(1u);
v___x_790_ = lean_unsigned_to_nat(0u);
if (lean_obj_tag(v_fst_788_) == 0)
{
v___y_820_ = v___x_783_;
goto v___jp_819_;
}
else
{
lean_object* v_val_829_; 
v_val_829_ = lean_ctor_get(v_fst_788_, 0);
lean_inc(v_val_829_);
lean_dec_ref_known(v_fst_788_, 1);
if (lean_obj_tag(v_val_829_) == 0)
{
v___y_820_ = v_val_829_;
goto v___jp_819_;
}
else
{
lean_object* v_val_830_; lean_object* v_path_831_; 
v_val_830_ = lean_ctor_get(v_val_829_, 0);
v_path_831_ = lean_ctor_get(v_val_830_, 2);
lean_inc_ref(v_path_831_);
v___y_801_ = v_val_829_;
v___y_802_ = v_path_831_;
goto v___jp_800_;
}
}
v___jp_724_:
{
lean_object* v___x_729_; lean_object* v___x_730_; lean_object* v___x_731_; lean_object* v___x_732_; lean_object* v___x_733_; lean_object* v___x_734_; lean_object* v___x_735_; lean_object* v___x_736_; lean_object* v___x_737_; lean_object* v___x_738_; lean_object* v___x_739_; lean_object* v___x_740_; lean_object* v___x_741_; lean_object* v___x_742_; lean_object* v___x_743_; lean_object* v___x_744_; lean_object* v___x_745_; lean_object* v___x_746_; 
v___x_729_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__2));
lean_inc_ref(v___y_726_);
v___x_730_ = lean_string_append(v___y_726_, v___x_729_);
v___x_731_ = lean_string_append(v___x_730_, v_a_723_);
v___x_732_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__0));
v___x_733_ = lean_string_append(v___y_726_, v___x_732_);
v___x_734_ = lean_string_append(v___x_733_, v___y_727_);
lean_dec_ref(v___y_727_);
v___x_735_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__1));
v___x_736_ = lean_string_append(v___x_735_, v_a_723_);
v___x_737_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_Csimp_0__Leanfran_Embed_Csimp_lemma___closed__4));
v___x_738_ = lean_string_append(v___x_736_, v___x_737_);
v___x_739_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2));
v___x_740_ = lean_array_to_list(v___y_725_);
v___x_741_ = l_String_intercalate(v___x_739_, v___x_740_);
v___x_742_ = lean_string_append(v___x_738_, v___x_741_);
lean_dec_ref(v___x_741_);
v___x_743_ = lean_box(0);
v___x_744_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_744_, 0, v___x_734_);
lean_ctor_set(v___x_744_, 1, v___x_742_);
lean_ctor_set(v___x_744_, 2, v___x_743_);
v___x_745_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_745_, 0, v___y_728_);
lean_ctor_set(v___x_745_, 1, v___x_731_);
lean_ctor_set(v___x_745_, 2, v___x_744_);
v___x_746_ = lean_array_push(v_b_715_, v___x_745_);
v_a_717_ = v___x_746_;
goto v___jp_716_;
}
v___jp_747_:
{
size_t v_sz_752_; size_t v___x_753_; lean_object* v___x_754_; 
v_sz_752_ = lean_array_size(v___y_751_);
v___x_753_ = ((size_t)0ULL);
v___x_754_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_modules_spec__1(v___y_749_, v_sz_752_, v___x_753_, v___y_751_);
if (lean_obj_tag(v___y_748_) == 0)
{
lean_object* v___x_755_; 
v___x_755_ = lean_box(0);
v___y_725_ = v___x_754_;
v___y_726_ = v___y_749_;
v___y_727_ = v___y_750_;
v___y_728_ = v___x_755_;
goto v___jp_724_;
}
else
{
lean_object* v_val_756_; lean_object* v___x_758_; uint8_t v_isShared_759_; uint8_t v_isSharedCheck_764_; 
v_val_756_ = lean_ctor_get(v___y_748_, 0);
v_isSharedCheck_764_ = !lean_is_exclusive(v___y_748_);
if (v_isSharedCheck_764_ == 0)
{
v___x_758_ = v___y_748_;
v_isShared_759_ = v_isSharedCheck_764_;
goto v_resetjp_757_;
}
else
{
lean_inc(v_val_756_);
lean_dec(v___y_748_);
v___x_758_ = lean_box(0);
v_isShared_759_ = v_isSharedCheck_764_;
goto v_resetjp_757_;
}
v_resetjp_757_:
{
lean_object* v_name_760_; lean_object* v___x_762_; 
v_name_760_ = lean_ctor_get(v_val_756_, 0);
lean_inc_ref(v_name_760_);
lean_dec(v_val_756_);
if (v_isShared_759_ == 0)
{
lean_ctor_set(v___x_758_, 0, v_name_760_);
v___x_762_ = v___x_758_;
goto v_reusejp_761_;
}
else
{
lean_object* v_reuseFailAlloc_763_; 
v_reuseFailAlloc_763_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_763_, 0, v_name_760_);
v___x_762_ = v_reuseFailAlloc_763_;
goto v_reusejp_761_;
}
v_reusejp_761_:
{
v___y_725_ = v___x_754_;
v___y_726_ = v___y_749_;
v___y_727_ = v___y_750_;
v___y_728_ = v___x_762_;
goto v___jp_724_;
}
}
}
}
v___jp_765_:
{
lean_object* v___x_773_; 
v___x_773_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(v___y_769_, v___y_770_, v___y_766_, v___y_772_);
lean_dec(v___y_772_);
lean_dec(v___y_769_);
v___y_748_ = v___y_768_;
v___y_749_ = v___y_767_;
v___y_750_ = v___y_771_;
v___y_751_ = v___x_773_;
goto v___jp_747_;
}
v___jp_774_:
{
uint8_t v___x_782_; 
v___x_782_ = lean_nat_dec_le(v___y_781_, v___y_779_);
if (v___x_782_ == 0)
{
lean_dec(v___y_779_);
lean_inc(v___y_781_);
v___y_766_ = v___y_781_;
v___y_767_ = v___y_776_;
v___y_768_ = v___y_775_;
v___y_769_ = v___y_777_;
v___y_770_ = v___y_778_;
v___y_771_ = v___y_780_;
v___y_772_ = v___y_781_;
goto v___jp_765_;
}
else
{
v___y_766_ = v___y_781_;
v___y_767_ = v___y_776_;
v___y_768_ = v___y_775_;
v___y_769_ = v___y_777_;
v___y_770_ = v___y_778_;
v___y_771_ = v___y_780_;
v___y_772_ = v___y_779_;
goto v___jp_765_;
}
}
v___jp_791_:
{
lean_object* v___x_796_; uint8_t v___x_797_; 
v___x_796_ = lean_array_get_size(v___y_795_);
v___x_797_ = lean_nat_dec_eq(v___x_796_, v___x_790_);
if (v___x_797_ == 0)
{
lean_object* v___x_798_; uint8_t v___x_799_; 
v___x_798_ = lean_nat_sub(v___x_796_, v___x_789_);
v___x_799_ = lean_nat_dec_le(v___x_790_, v___x_798_);
if (v___x_799_ == 0)
{
lean_inc(v___x_798_);
v___y_775_ = v___y_793_;
v___y_776_ = v___y_792_;
v___y_777_ = v___x_796_;
v___y_778_ = v___y_795_;
v___y_779_ = v___x_798_;
v___y_780_ = v___y_794_;
v___y_781_ = v___x_798_;
goto v___jp_774_;
}
else
{
v___y_775_ = v___y_793_;
v___y_776_ = v___y_792_;
v___y_777_ = v___x_796_;
v___y_778_ = v___y_795_;
v___y_779_ = v___x_798_;
v___y_780_ = v___y_794_;
v___y_781_ = v___x_790_;
goto v___jp_774_;
}
}
else
{
v___y_748_ = v___y_793_;
v___y_749_ = v___y_792_;
v___y_750_ = v___y_794_;
v___y_751_ = v___y_795_;
goto v___jp_747_;
}
}
v___jp_800_:
{
lean_object* v_csimp_803_; lean_object* v___x_804_; lean_object* v___x_805_; uint8_t v___x_806_; 
v_csimp_803_ = lean_ctor_get(v_backend_709_, 10);
v___x_804_ = lean_array_get_size(v_applied_710_);
v___x_805_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_applied___closed__0));
v___x_806_ = lean_nat_dec_lt(v___x_790_, v___x_804_);
if (v___x_806_ == 0)
{
lean_inc_ref(v_csimp_803_);
v___y_792_ = v_csimp_803_;
v___y_793_ = v___y_801_;
v___y_794_ = v___y_802_;
v___y_795_ = v___x_805_;
goto v___jp_791_;
}
else
{
uint8_t v___x_807_; 
v___x_807_ = lean_nat_dec_le(v___x_804_, v___x_804_);
if (v___x_807_ == 0)
{
if (v___x_806_ == 0)
{
lean_inc_ref(v_csimp_803_);
v___y_792_ = v_csimp_803_;
v___y_793_ = v___y_801_;
v___y_794_ = v___y_802_;
v___y_795_ = v___x_805_;
goto v___jp_791_;
}
else
{
size_t v___x_808_; lean_object* v___x_809_; 
v___x_808_ = lean_usize_of_nat(v___x_804_);
v___x_809_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3(v_a_723_, v_applied_710_, v___x_786_, v___x_808_, v___x_805_);
lean_inc_ref(v_csimp_803_);
v___y_792_ = v_csimp_803_;
v___y_793_ = v___y_801_;
v___y_794_ = v___y_802_;
v___y_795_ = v___x_809_;
goto v___jp_791_;
}
}
else
{
size_t v___x_810_; lean_object* v___x_811_; 
v___x_810_ = lean_usize_of_nat(v___x_804_);
v___x_811_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_modules_spec__3(v_a_723_, v_applied_710_, v___x_786_, v___x_810_, v___x_805_);
lean_inc_ref(v_csimp_803_);
v___y_792_ = v_csimp_803_;
v___y_793_ = v___y_801_;
v___y_794_ = v___y_802_;
v___y_795_ = v___x_811_;
goto v___jp_791_;
}
}
}
v___jp_812_:
{
lean_object* v___x_815_; lean_object* v___x_816_; lean_object* v___x_817_; lean_object* v___x_818_; 
v___x_815_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__0));
v___x_816_ = l_String_intercalate(v___x_815_, v___y_814_);
v___x_817_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__3));
v___x_818_ = lean_string_append(v___x_816_, v___x_817_);
v___y_801_ = v___y_813_;
v___y_802_ = v___x_818_;
goto v___jp_800_;
}
v___jp_819_:
{
lean_object* v___x_821_; lean_object* v___x_822_; lean_object* v___x_823_; lean_object* v___x_824_; lean_object* v___x_825_; 
lean_inc(v_a_723_);
v___x_821_ = l_String_toName(v_a_723_);
v___x_822_ = l_Lean_Name_components(v___x_821_);
v___x_823_ = lean_box(0);
v___x_824_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_modules_spec__4(v___x_822_, v___x_823_);
v___x_825_ = l_List_head_x3f___redArg(v___x_824_);
if (lean_obj_tag(v___x_825_) == 0)
{
v___y_813_ = v___y_820_;
v___y_814_ = v___x_824_;
goto v___jp_812_;
}
else
{
lean_object* v_val_826_; lean_object* v___x_827_; uint8_t v___x_828_; 
v_val_826_ = lean_ctor_get(v___x_825_, 0);
lean_inc(v_val_826_);
lean_dec_ref_known(v___x_825_, 1);
v___x_827_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(v_backend_709_);
v___x_828_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v___x_827_, v_val_826_);
lean_dec(v_val_826_);
lean_dec_ref(v___x_827_);
if (v___x_828_ == 0)
{
v___y_813_ = v___y_820_;
v___y_814_ = v___x_824_;
goto v___jp_812_;
}
else
{
lean_dec(v___x_824_);
lean_dec(v___y_820_);
v_a_717_ = v_b_715_;
goto v___jp_716_;
}
}
}
}
v___jp_716_:
{
size_t v___x_718_; size_t v___x_719_; 
v___x_718_ = ((size_t)1ULL);
v___x_719_ = lean_usize_add(v_i_714_, v___x_718_);
v_i_714_ = v___x_719_;
v_b_715_ = v_a_717_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___boxed(lean_object* v_backend_832_, lean_object* v_applied_833_, lean_object* v_scan_834_, lean_object* v_as_835_, lean_object* v_sz_836_, lean_object* v_i_837_, lean_object* v_b_838_){
_start:
{
size_t v_sz_boxed_839_; size_t v_i_boxed_840_; lean_object* v_res_841_; 
v_sz_boxed_839_ = lean_unbox_usize(v_sz_836_);
lean_dec(v_sz_836_);
v_i_boxed_840_ = lean_unbox_usize(v_i_837_);
lean_dec(v_i_837_);
v_res_841_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6(v_backend_832_, v_applied_833_, v_scan_834_, v_as_835_, v_sz_boxed_839_, v_i_boxed_840_, v_b_838_);
lean_dec_ref(v_as_835_);
lean_dec_ref(v_scan_834_);
lean_dec_ref(v_applied_833_);
return v_res_841_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules(lean_object* v_backend_844_, lean_object* v_scan_845_, lean_object* v_applied_846_){
_start:
{
lean_object* v___x_847_; lean_object* v_names_848_; size_t v_sz_849_; size_t v___x_850_; lean_object* v___x_851_; lean_object* v___y_853_; lean_object* v___x_856_; lean_object* v___y_858_; lean_object* v___y_859_; uint8_t v___x_861_; 
v___x_847_ = lean_unsigned_to_nat(0u);
v_names_848_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___closed__0));
v_sz_849_ = lean_array_size(v_applied_846_);
v___x_850_ = ((size_t)0ULL);
v___x_851_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__0(v_applied_846_, v_sz_849_, v___x_850_, v_names_848_);
v___x_856_ = lean_array_get_size(v___x_851_);
v___x_861_ = lean_nat_dec_eq(v___x_856_, v___x_847_);
if (v___x_861_ == 0)
{
lean_object* v___x_862_; lean_object* v___x_863_; lean_object* v___y_865_; uint8_t v___x_867_; 
v___x_862_ = lean_unsigned_to_nat(1u);
v___x_863_ = lean_nat_sub(v___x_856_, v___x_862_);
v___x_867_ = lean_nat_dec_le(v___x_847_, v___x_863_);
if (v___x_867_ == 0)
{
lean_inc(v___x_863_);
v___y_865_ = v___x_863_;
goto v___jp_864_;
}
else
{
v___y_865_ = v___x_847_;
goto v___jp_864_;
}
v___jp_864_:
{
uint8_t v___x_866_; 
v___x_866_ = lean_nat_dec_le(v___y_865_, v___x_863_);
if (v___x_866_ == 0)
{
lean_dec(v___x_863_);
lean_inc(v___y_865_);
v___y_858_ = v___y_865_;
v___y_859_ = v___y_865_;
goto v___jp_857_;
}
else
{
v___y_858_ = v___y_865_;
v___y_859_ = v___x_863_;
goto v___jp_857_;
}
}
}
else
{
v___y_853_ = v___x_851_;
goto v___jp_852_;
}
v___jp_852_:
{
size_t v_sz_854_; lean_object* v___x_855_; 
v_sz_854_ = lean_array_size(v___y_853_);
v___x_855_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6(v_backend_844_, v_applied_846_, v_scan_845_, v___y_853_, v_sz_854_, v___x_850_, v_names_848_);
lean_dec_ref(v___y_853_);
return v___x_855_;
}
v___jp_857_:
{
lean_object* v___x_860_; 
v___x_860_ = l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(v___x_856_, v___x_851_, v___y_858_, v___y_859_);
lean_dec(v___y_859_);
v___y_853_ = v___x_860_;
goto v___jp_852_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules___boxed(lean_object* v_backend_868_, lean_object* v_scan_869_, lean_object* v_applied_870_){
_start:
{
lean_object* v_res_871_; 
v_res_871_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_modules(v_backend_868_, v_scan_869_, v_applied_870_);
lean_dec_ref(v_applied_870_);
lean_dec_ref(v_scan_869_);
return v_res_871_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2(lean_object* v_n_872_, lean_object* v_as_873_, lean_object* v_lo_874_, lean_object* v_hi_875_, lean_object* v_w_876_, lean_object* v_hlo_877_, lean_object* v_hhi_878_){
_start:
{
lean_object* v___x_879_; 
v___x_879_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___redArg(v_n_872_, v_as_873_, v_lo_874_, v_hi_875_);
return v___x_879_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2___boxed(lean_object* v_n_880_, lean_object* v_as_881_, lean_object* v_lo_882_, lean_object* v_hi_883_, lean_object* v_w_884_, lean_object* v_hlo_885_, lean_object* v_hhi_886_){
_start:
{
lean_object* v_res_887_; 
v_res_887_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2(v_n_880_, v_as_881_, v_lo_882_, v_hi_883_, v_w_884_, v_hlo_885_, v_hhi_886_);
lean_dec(v_hi_883_);
lean_dec(v_n_880_);
return v_res_887_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2(lean_object* v_n_888_, lean_object* v_lo_889_, lean_object* v_hi_890_, lean_object* v_hhi_891_, lean_object* v_pivot_892_, lean_object* v_as_893_, lean_object* v_i_894_, lean_object* v_k_895_, lean_object* v_ilo_896_, lean_object* v_ik_897_, lean_object* v_w_898_){
_start:
{
lean_object* v___x_899_; 
v___x_899_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___redArg(v_hi_890_, v_pivot_892_, v_as_893_, v_i_894_, v_k_895_);
return v___x_899_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2___boxed(lean_object* v_n_900_, lean_object* v_lo_901_, lean_object* v_hi_902_, lean_object* v_hhi_903_, lean_object* v_pivot_904_, lean_object* v_as_905_, lean_object* v_i_906_, lean_object* v_k_907_, lean_object* v_ilo_908_, lean_object* v_ik_909_, lean_object* v_w_910_){
_start:
{
lean_object* v_res_911_; 
v_res_911_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Embed_Csimp_modules_spec__2_spec__2(v_n_900_, v_lo_901_, v_hi_902_, v_hhi_903_, v_pivot_904_, v_as_905_, v_i_906_, v_k_907_, v_ilo_908_, v_ik_909_, v_w_910_);
lean_dec_ref(v_pivot_904_);
lean_dec(v_hi_902_);
lean_dec(v_lo_901_);
lean_dec(v_n_900_);
return v_res_911_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1(size_t v_sz_912_, size_t v_i_913_, lean_object* v_bs_914_){
_start:
{
uint8_t v___x_915_; 
v___x_915_ = lean_usize_dec_lt(v_i_913_, v_sz_912_);
if (v___x_915_ == 0)
{
return v_bs_914_;
}
else
{
lean_object* v_v_916_; lean_object* v_file_917_; lean_object* v___x_918_; lean_object* v_bs_x27_919_; size_t v___x_920_; size_t v___x_921_; lean_object* v___x_922_; 
v_v_916_ = lean_array_uget_borrowed(v_bs_914_, v_i_913_);
v_file_917_ = lean_ctor_get(v_v_916_, 2);
lean_inc_ref(v_file_917_);
v___x_918_ = lean_unsigned_to_nat(0u);
v_bs_x27_919_ = lean_array_uset(v_bs_914_, v_i_913_, v___x_918_);
v___x_920_ = ((size_t)1ULL);
v___x_921_ = lean_usize_add(v_i_913_, v___x_920_);
v___x_922_ = lean_array_uset(v_bs_x27_919_, v_i_913_, v_file_917_);
v_i_913_ = v___x_921_;
v_bs_914_ = v___x_922_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1___boxed(lean_object* v_sz_924_, lean_object* v_i_925_, lean_object* v_bs_926_){
_start:
{
size_t v_sz_boxed_927_; size_t v_i_boxed_928_; lean_object* v_res_929_; 
v_sz_boxed_927_ = lean_unbox_usize(v_sz_924_);
lean_dec(v_sz_924_);
v_i_boxed_928_ = lean_unbox_usize(v_i_925_);
lean_dec(v_i_925_);
v_res_929_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1(v_sz_boxed_927_, v_i_boxed_928_, v_bs_926_);
return v_res_929_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_files_spec__0(lean_object* v_a_930_, lean_object* v_a_931_){
_start:
{
if (lean_obj_tag(v_a_930_) == 0)
{
lean_object* v___x_932_; 
v___x_932_ = l_List_reverse___redArg(v_a_931_);
return v___x_932_;
}
else
{
lean_object* v_head_933_; lean_object* v_tail_934_; lean_object* v___x_936_; uint8_t v_isShared_937_; uint8_t v_isSharedCheck_947_; 
v_head_933_ = lean_ctor_get(v_a_930_, 0);
v_tail_934_ = lean_ctor_get(v_a_930_, 1);
v_isSharedCheck_947_ = !lean_is_exclusive(v_a_930_);
if (v_isSharedCheck_947_ == 0)
{
v___x_936_ = v_a_930_;
v_isShared_937_ = v_isSharedCheck_947_;
goto v_resetjp_935_;
}
else
{
lean_inc(v_tail_934_);
lean_inc(v_head_933_);
lean_dec(v_a_930_);
v___x_936_ = lean_box(0);
v_isShared_937_ = v_isSharedCheck_947_;
goto v_resetjp_935_;
}
v_resetjp_935_:
{
lean_object* v_name_938_; lean_object* v___x_939_; lean_object* v___x_940_; lean_object* v___x_941_; lean_object* v___x_942_; lean_object* v___x_944_; 
v_name_938_ = lean_ctor_get(v_head_933_, 1);
lean_inc_ref(v_name_938_);
lean_dec(v_head_933_);
v___x_939_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__1));
v___x_940_ = lean_string_append(v___x_939_, v_name_938_);
lean_dec_ref(v_name_938_);
v___x_941_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2));
v___x_942_ = lean_string_append(v___x_940_, v___x_941_);
if (v_isShared_937_ == 0)
{
lean_ctor_set(v___x_936_, 1, v_a_931_);
lean_ctor_set(v___x_936_, 0, v___x_942_);
v___x_944_ = v___x_936_;
goto v_reusejp_943_;
}
else
{
lean_object* v_reuseFailAlloc_946_; 
v_reuseFailAlloc_946_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_946_, 0, v___x_942_);
lean_ctor_set(v_reuseFailAlloc_946_, 1, v_a_931_);
v___x_944_ = v_reuseFailAlloc_946_;
goto v_reusejp_943_;
}
v_reusejp_943_:
{
v_a_930_ = v_tail_934_;
v_a_931_ = v___x_944_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files(lean_object* v_backend_949_, lean_object* v_modules_950_){
_start:
{
lean_object* v_csimp_951_; lean_object* v___x_952_; size_t v_sz_953_; lean_object* v___x_954_; lean_object* v___x_955_; lean_object* v___x_956_; lean_object* v_root_957_; size_t v___x_958_; lean_object* v___x_959_; lean_object* v___x_960_; lean_object* v___x_961_; lean_object* v___y_963_; lean_object* v___x_967_; lean_object* v___x_968_; uint8_t v___x_969_; 
v_csimp_951_ = lean_ctor_get(v_backend_949_, 10);
lean_inc_ref(v_csimp_951_);
lean_dec_ref(v_backend_949_);
lean_inc_ref(v_modules_950_);
v___x_952_ = lean_array_to_list(v_modules_950_);
v_sz_953_ = lean_array_size(v_modules_950_);
v___x_954_ = lean_box(0);
v___x_955_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Embed_Csimp_files_spec__0(v___x_952_, v___x_954_);
v___x_956_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files___closed__0));
v_root_957_ = l_List_foldl___at___00__private_Lean_Parser_Tactic_Doc_0__Lean_Parser_Tactic_Doc_getTacticExtensionString_bullet_spec__3(v___x_956_, v___x_955_);
lean_dec(v___x_955_);
v___x_958_ = ((size_t)0ULL);
v___x_959_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1(v_sz_953_, v___x_958_, v_modules_950_);
v___x_960_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__3));
v___x_961_ = lean_string_append(v_csimp_951_, v___x_960_);
v___x_967_ = lean_string_utf8_byte_size(v_root_957_);
v___x_968_ = lean_unsigned_to_nat(0u);
v___x_969_ = lean_nat_dec_eq(v___x_967_, v___x_968_);
if (v___x_969_ == 0)
{
v___y_963_ = v_root_957_;
goto v___jp_962_;
}
else
{
lean_object* v___x_970_; 
lean_dec_ref(v_root_957_);
v___x_970_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Csimp_modules_spec__6___closed__2));
v___y_963_ = v___x_970_;
goto v___jp_962_;
}
v___jp_962_:
{
lean_object* v___x_964_; lean_object* v___x_965_; lean_object* v___x_966_; 
v___x_964_ = lean_box(0);
v___x_965_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_965_, 0, v___x_961_);
lean_ctor_set(v___x_965_, 1, v___y_963_);
lean_ctor_set(v___x_965_, 2, v___x_964_);
v___x_966_ = lean_array_push(v___x_959_, v___x_965_);
return v___x_966_;
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1(lean_object* v_as_971_, size_t v_i_972_, size_t v_stop_973_){
_start:
{
uint8_t v___x_974_; 
v___x_974_ = lean_usize_dec_eq(v_i_972_, v_stop_973_);
if (v___x_974_ == 0)
{
lean_object* v___x_975_; uint8_t v_needsModels_976_; 
v___x_975_ = lean_array_uget_borrowed(v_as_971_, v_i_972_);
v_needsModels_976_ = lean_ctor_get_uint8(v___x_975_, sizeof(void*)*13);
if (v_needsModels_976_ == 0)
{
size_t v___x_977_; size_t v___x_978_; 
v___x_977_ = ((size_t)1ULL);
v___x_978_ = lean_usize_add(v_i_972_, v___x_977_);
v_i_972_ = v___x_978_;
goto _start;
}
else
{
return v_needsModels_976_;
}
}
else
{
uint8_t v___x_980_; 
v___x_980_ = 0;
return v___x_980_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1___boxed(lean_object* v_as_981_, lean_object* v_i_982_, lean_object* v_stop_983_){
_start:
{
size_t v_i_boxed_984_; size_t v_stop_boxed_985_; uint8_t v_res_986_; lean_object* v_r_987_; 
v_i_boxed_984_ = lean_unbox_usize(v_i_982_);
lean_dec(v_i_982_);
v_stop_boxed_985_ = lean_unbox_usize(v_stop_983_);
lean_dec(v_stop_983_);
v_res_986_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1(v_as_981_, v_i_boxed_984_, v_stop_boxed_985_);
lean_dec_ref(v_as_981_);
v_r_987_ = lean_box(v_res_986_);
return v_r_987_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0(uint8_t v___y_988_, lean_object* v_reached_989_, lean_object* v___x_990_, lean_object* v_as_991_, size_t v_i_992_, size_t v_stop_993_, lean_object* v_b_994_){
_start:
{
lean_object* v___y_996_; uint8_t v___x_1000_; 
v___x_1000_ = lean_usize_dec_eq(v_i_992_, v_stop_993_);
if (v___x_1000_ == 0)
{
lean_object* v___x_1001_; 
v___x_1001_ = lean_array_uget_borrowed(v_as_991_, v_i_992_);
if (v___y_988_ == 0)
{
lean_object* v_block_x3f_1002_; 
v_block_x3f_1002_ = lean_ctor_get(v___x_1001_, 0);
if (lean_obj_tag(v_block_x3f_1002_) == 0)
{
lean_object* v___x_1003_; 
lean_inc(v___x_1001_);
v___x_1003_ = lean_array_push(v_b_994_, v___x_1001_);
v___y_996_ = v___x_1003_;
goto v___jp_995_;
}
else
{
lean_object* v_val_1004_; lean_object* v___x_1005_; lean_object* v___y_1007_; uint8_t v___x_1013_; 
v_val_1004_ = lean_ctor_get(v_block_x3f_1002_, 0);
v___x_1005_ = lean_unsigned_to_nat(0u);
v___x_1013_ = lean_nat_dec_lt(v___x_1005_, v___x_990_);
if (v___x_1013_ == 0)
{
v___y_996_ = v_b_994_;
goto v___jp_995_;
}
else
{
lean_object* v___x_1014_; uint8_t v___x_1015_; 
v___x_1014_ = lean_array_get_size(v_reached_989_);
v___x_1015_ = lean_nat_dec_le(v___x_990_, v___x_1014_);
if (v___x_1015_ == 0)
{
v___y_1007_ = v___x_1014_;
goto v___jp_1006_;
}
else
{
lean_inc(v___x_990_);
v___y_1007_ = v___x_990_;
goto v___jp_1006_;
}
}
v___jp_1006_:
{
uint8_t v___x_1008_; 
v___x_1008_ = lean_nat_dec_lt(v___x_1005_, v___y_1007_);
if (v___x_1008_ == 0)
{
lean_dec(v___y_1007_);
v___y_996_ = v_b_994_;
goto v___jp_995_;
}
else
{
size_t v___x_1009_; size_t v___x_1010_; uint8_t v___x_1011_; 
v___x_1009_ = ((size_t)0ULL);
v___x_1010_ = lean_usize_of_nat(v___y_1007_);
lean_dec(v___y_1007_);
v___x_1011_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Scan_closure_spec__1_spec__2(v_val_1004_, v_reached_989_, v___x_1009_, v___x_1010_);
if (v___x_1011_ == 0)
{
v___y_996_ = v_b_994_;
goto v___jp_995_;
}
else
{
lean_object* v___x_1012_; 
lean_inc(v___x_1001_);
v___x_1012_ = lean_array_push(v_b_994_, v___x_1001_);
v___y_996_ = v___x_1012_;
goto v___jp_995_;
}
}
}
}
}
else
{
lean_object* v___x_1016_; 
lean_inc(v___x_1001_);
v___x_1016_ = lean_array_push(v_b_994_, v___x_1001_);
v___y_996_ = v___x_1016_;
goto v___jp_995_;
}
}
else
{
lean_dec(v___x_990_);
return v_b_994_;
}
v___jp_995_:
{
size_t v___x_997_; size_t v___x_998_; 
v___x_997_ = ((size_t)1ULL);
v___x_998_ = lean_usize_add(v_i_992_, v___x_997_);
v_i_992_ = v___x_998_;
v_b_994_ = v___y_996_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0___boxed(lean_object* v___y_1017_, lean_object* v_reached_1018_, lean_object* v___x_1019_, lean_object* v_as_1020_, lean_object* v_i_1021_, lean_object* v_stop_1022_, lean_object* v_b_1023_){
_start:
{
uint8_t v___y_623__boxed_1024_; size_t v_i_boxed_1025_; size_t v_stop_boxed_1026_; lean_object* v_res_1027_; 
v___y_623__boxed_1024_ = lean_unbox(v___y_1017_);
v_i_boxed_1025_ = lean_unbox_usize(v_i_1021_);
lean_dec(v_i_1021_);
v_stop_boxed_1026_ = lean_unbox_usize(v_stop_1022_);
lean_dec(v_stop_1022_);
v_res_1027_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0(v___y_623__boxed_1024_, v_reached_1018_, v___x_1019_, v_as_1020_, v_i_boxed_1025_, v_stop_boxed_1026_, v_b_1023_);
lean_dec_ref(v_as_1020_);
lean_dec_ref(v_reached_1018_);
return v_res_1027_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support(lean_object* v_scan_1030_, lean_object* v_modules_1031_, lean_object* v_block_1032_){
_start:
{
lean_object* v___y_1035_; lean_object* v_reached_1045_; lean_object* v___x_1046_; lean_object* v___x_1047_; uint8_t v___y_1049_; uint8_t v___x_1060_; 
v_reached_1045_ = lp_leanfran_x2dcpp_Leanfran_Embed_Scan_closure(v_scan_1030_, v_block_1032_);
v___x_1046_ = lean_unsigned_to_nat(0u);
v___x_1047_ = lean_array_get_size(v_reached_1045_);
v___x_1060_ = lean_nat_dec_lt(v___x_1046_, v___x_1047_);
if (v___x_1060_ == 0)
{
v___y_1049_ = v___x_1060_;
goto v___jp_1048_;
}
else
{
if (v___x_1060_ == 0)
{
v___y_1049_ = v___x_1060_;
goto v___jp_1048_;
}
else
{
size_t v___x_1061_; size_t v___x_1062_; uint8_t v___x_1063_; 
v___x_1061_ = ((size_t)0ULL);
v___x_1062_ = lean_usize_of_nat(v___x_1047_);
v___x_1063_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Embed_Csimp_support_spec__1(v_reached_1045_, v___x_1061_, v___x_1062_);
v___y_1049_ = v___x_1063_;
goto v___jp_1048_;
}
}
v___jp_1034_:
{
lean_object* v___x_1036_; lean_object* v___x_1037_; uint8_t v___x_1038_; 
v___x_1036_ = lean_array_get_size(v___y_1035_);
v___x_1037_ = lean_unsigned_to_nat(0u);
v___x_1038_ = lean_nat_dec_eq(v___x_1036_, v___x_1037_);
if (v___x_1038_ == 0)
{
size_t v_sz_1039_; size_t v___x_1040_; lean_object* v___x_1041_; lean_object* v___x_1042_; 
v_sz_1039_ = lean_array_size(v___y_1035_);
v___x_1040_ = ((size_t)0ULL);
v___x_1041_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_files_spec__1(v_sz_1039_, v___x_1040_, v___y_1035_);
v___x_1042_ = lp_leanfran_x2dcpp_Leanfran_Embed_filesHash(v___x_1041_);
return v___x_1042_;
}
else
{
lean_object* v___x_1043_; lean_object* v___x_1044_; 
lean_dec_ref(v___y_1035_);
v___x_1043_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_files___closed__0));
v___x_1044_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1044_, 0, v___x_1043_);
return v___x_1044_;
}
}
v___jp_1048_:
{
lean_object* v___x_1050_; lean_object* v___x_1051_; uint8_t v___x_1052_; 
v___x_1050_ = lean_array_get_size(v_modules_1031_);
v___x_1051_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___closed__0));
v___x_1052_ = lean_nat_dec_lt(v___x_1046_, v___x_1050_);
if (v___x_1052_ == 0)
{
lean_dec_ref(v_reached_1045_);
v___y_1035_ = v___x_1051_;
goto v___jp_1034_;
}
else
{
uint8_t v___x_1053_; 
v___x_1053_ = lean_nat_dec_le(v___x_1050_, v___x_1050_);
if (v___x_1053_ == 0)
{
if (v___x_1052_ == 0)
{
lean_dec_ref(v_reached_1045_);
v___y_1035_ = v___x_1051_;
goto v___jp_1034_;
}
else
{
size_t v___x_1054_; size_t v___x_1055_; lean_object* v___x_1056_; 
v___x_1054_ = ((size_t)0ULL);
v___x_1055_ = lean_usize_of_nat(v___x_1050_);
v___x_1056_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0(v___y_1049_, v_reached_1045_, v___x_1047_, v_modules_1031_, v___x_1054_, v___x_1055_, v___x_1051_);
lean_dec_ref(v_reached_1045_);
v___y_1035_ = v___x_1056_;
goto v___jp_1034_;
}
}
else
{
size_t v___x_1057_; size_t v___x_1058_; lean_object* v___x_1059_; 
v___x_1057_ = ((size_t)0ULL);
v___x_1058_ = lean_usize_of_nat(v___x_1050_);
v___x_1059_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Csimp_support_spec__0(v___y_1049_, v_reached_1045_, v___x_1047_, v_modules_1031_, v___x_1057_, v___x_1058_, v___x_1051_);
lean_dec_ref(v_reached_1045_);
v___y_1035_ = v___x_1059_;
goto v___jp_1034_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support___boxed(lean_object* v_scan_1064_, lean_object* v_modules_1065_, lean_object* v_block_1066_, lean_object* v_a_1067_){
_start:
{
lean_object* v_res_1068_; 
v_res_1068_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support(v_scan_1064_, v_modules_1065_, v_block_1066_);
lean_dec_ref(v_modules_1065_);
lean_dec_ref(v_scan_1064_);
return v_res_1068_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0(lean_object* v_scan_1069_, lean_object* v_modules_1070_, size_t v_sz_1071_, size_t v_i_1072_, lean_object* v_bs_1073_){
_start:
{
uint8_t v___x_1075_; 
v___x_1075_ = lean_usize_dec_lt(v_i_1072_, v_sz_1071_);
if (v___x_1075_ == 0)
{
lean_object* v___x_1076_; 
v___x_1076_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1076_, 0, v_bs_1073_);
return v___x_1076_;
}
else
{
lean_object* v_v_1077_; lean_object* v___x_1078_; lean_object* v_bs_x27_1079_; lean_object* v___x_1080_; 
v_v_1077_ = lean_array_uget(v_bs_1073_, v_i_1072_);
v___x_1078_ = lean_unsigned_to_nat(0u);
v_bs_x27_1079_ = lean_array_uset(v_bs_1073_, v_i_1072_, v___x_1078_);
lean_inc(v_v_1077_);
v___x_1080_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_support(v_scan_1069_, v_modules_1070_, v_v_1077_);
if (lean_obj_tag(v___x_1080_) == 0)
{
lean_object* v_a_1081_; lean_object* v_name_1082_; lean_object* v___x_1083_; size_t v___x_1084_; size_t v___x_1085_; lean_object* v___x_1086_; 
v_a_1081_ = lean_ctor_get(v___x_1080_, 0);
lean_inc(v_a_1081_);
lean_dec_ref_known(v___x_1080_, 1);
v_name_1082_ = lean_ctor_get(v_v_1077_, 0);
lean_inc_ref(v_name_1082_);
lean_dec(v_v_1077_);
v___x_1083_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1083_, 0, v_name_1082_);
lean_ctor_set(v___x_1083_, 1, v_a_1081_);
v___x_1084_ = ((size_t)1ULL);
v___x_1085_ = lean_usize_add(v_i_1072_, v___x_1084_);
v___x_1086_ = lean_array_uset(v_bs_x27_1079_, v_i_1072_, v___x_1083_);
v_i_1072_ = v___x_1085_;
v_bs_1073_ = v___x_1086_;
goto _start;
}
else
{
lean_object* v_a_1088_; lean_object* v___x_1090_; uint8_t v_isShared_1091_; uint8_t v_isSharedCheck_1095_; 
lean_dec_ref(v_bs_x27_1079_);
lean_dec(v_v_1077_);
v_a_1088_ = lean_ctor_get(v___x_1080_, 0);
v_isSharedCheck_1095_ = !lean_is_exclusive(v___x_1080_);
if (v_isSharedCheck_1095_ == 0)
{
v___x_1090_ = v___x_1080_;
v_isShared_1091_ = v_isSharedCheck_1095_;
goto v_resetjp_1089_;
}
else
{
lean_inc(v_a_1088_);
lean_dec(v___x_1080_);
v___x_1090_ = lean_box(0);
v_isShared_1091_ = v_isSharedCheck_1095_;
goto v_resetjp_1089_;
}
v_resetjp_1089_:
{
lean_object* v___x_1093_; 
if (v_isShared_1091_ == 0)
{
v___x_1093_ = v___x_1090_;
goto v_reusejp_1092_;
}
else
{
lean_object* v_reuseFailAlloc_1094_; 
v_reuseFailAlloc_1094_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1094_, 0, v_a_1088_);
v___x_1093_ = v_reuseFailAlloc_1094_;
goto v_reusejp_1092_;
}
v_reusejp_1092_:
{
return v___x_1093_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0___boxed(lean_object* v_scan_1096_, lean_object* v_modules_1097_, lean_object* v_sz_1098_, lean_object* v_i_1099_, lean_object* v_bs_1100_, lean_object* v___y_1101_){
_start:
{
size_t v_sz_boxed_1102_; size_t v_i_boxed_1103_; lean_object* v_res_1104_; 
v_sz_boxed_1102_ = lean_unbox_usize(v_sz_1098_);
lean_dec(v_sz_1098_);
v_i_boxed_1103_ = lean_unbox_usize(v_i_1099_);
lean_dec(v_i_1099_);
v_res_1104_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0(v_scan_1096_, v_modules_1097_, v_sz_boxed_1102_, v_i_boxed_1103_, v_bs_1100_);
lean_dec_ref(v_modules_1097_);
lean_dec_ref(v_scan_1096_);
return v_res_1104_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(lean_object* v_scan_1105_, lean_object* v_modules_1106_, lean_object* v_blocks_1107_){
_start:
{
size_t v_sz_1109_; size_t v___x_1110_; lean_object* v___x_1111_; 
v_sz_1109_ = lean_array_size(v_blocks_1107_);
v___x_1110_ = ((size_t)0ULL);
v___x_1111_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Embed_Csimp_supports_spec__0(v_scan_1105_, v_modules_1106_, v_sz_1109_, v___x_1110_, v_blocks_1107_);
return v___x_1111_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports___boxed(lean_object* v_scan_1112_, lean_object* v_modules_1113_, lean_object* v_blocks_1114_, lean_object* v_a_1115_){
_start:
{
lean_object* v_res_1116_; 
v_res_1116_ = lp_leanfran_x2dcpp_Leanfran_Embed_Csimp_supports(v_scan_1112_, v_modules_1113_, v_blocks_1114_);
lean_dec_ref(v_modules_1113_);
lean_dec_ref(v_scan_1112_);
return v_res_1116_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Lock(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Csimp(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Lock(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
