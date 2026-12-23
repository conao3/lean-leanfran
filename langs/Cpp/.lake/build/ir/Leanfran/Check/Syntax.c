// Lean compiler output
// Module: Leanfran.Check.Syntax
// Imports: public import Init public meta import Init public import Lean.Elab.Do.Basic public import Lean.Elab.Do.InferControlInfo public import Lean.Elab.Term public import Lean.Meta.Coe public import Lean.Meta.Instances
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
extern lean_object* l_Lean_Elab_macroAttribute;
lean_object* l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
lean_object* l_Lean_PersistentEnvExtension_getModuleEntries___redArg(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
size_t lean_usize_add(size_t, size_t);
extern lean_object* l_Lean_Elab_Term_termElabAttribute;
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
extern lean_object* l_Lean_Elab_Do_doElemElabAttribute;
extern lean_object* l_Lean_Elab_Do_controlInfoElemAttribute;
extern lean_object* l_Lean_Elab_Command_commandElabAttribute;
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_Environment_find_x3f(lean_object*, lean_object*, uint8_t);
lean_object* l_Lean_ConstantInfo_value_x3f(lean_object*, uint8_t);
lean_object* l_Lean_Expr_consumeMData(lean_object*);
lean_object* l_Lean_Expr_getAppFn(lean_object*);
lean_object* l_Lean_Expr_constName_x3f(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_Lean_Expr_sort___override(lean_object*);
lean_object* l_Lean_Expr_getAppNumArgs(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Expr_const___override(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_Lean_Expr_name_x3f(lean_object*);
uint8_t l_Option_instBEq_beq___at___00__private_Lean_Elab_Quotation_0__Lean_Elab_Term_Quotation_quoteSyntax_spec__2(lean_object*, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr3(lean_object*, lean_object*, lean_object*);
uint8_t l_Lean_Expr_isConstOf(lean_object*, lean_object*);
uint64_t lean_string_hash(lean_object*);
uint64_t lean_uint64_mix_hash(uint64_t, uint64_t);
uint64_t lean_uint64_shift_right(uint64_t, uint64_t);
uint64_t lean_uint64_xor(uint64_t, uint64_t);
size_t lean_uint64_to_usize(uint64_t);
size_t lean_usize_of_nat(lean_object*);
size_t lean_usize_sub(size_t, size_t);
size_t lean_usize_land(size_t, size_t);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_array_propagate_mark(lean_object*, lean_object*);
lean_object* lean_array_fset(lean_object*, lean_object*, lean_object*);
extern lean_object* l_Lean_Parser_builtinParserCategoriesRef;
lean_object* lean_st_ref_get(lean_object*);
lean_object* l_Lean_PersistentHashMap_toList___at___00Lean_Compiler_LCNF_toLCNFType_spec__2___redArg(lean_object*);
lean_object* l_Lean_Name_getString_x21(lean_object*);
lean_object* l_Lean_Environment_header(lean_object*);
lean_object* l_Lean_EnvironmentHeader_moduleNames(lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
extern lean_object* l_Lean_Parser_parserExtension;
lean_object* lean_array_push(lean_object*, lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
uint8_t l_List_elem___at___00Lean_Elab_Do_bindMutVarsFromTuple_spec__0(lean_object*, lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t l_Lean_Expr_isAppOf(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* l_Lean_Meta_coerceSimple_x3f(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_coerceToSort_x3f(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_coerceToFunction_x3f(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_withLocalDeclD___at___00__private_Lean_Meta_Match_Match_0__Lean_Meta_Match_withEqs_go_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
extern lean_object* l_Lean_Meta_instanceExtension;
lean_object* l_Lean_Meta_Instances_eraseCore(lean_object*, lean_object*);
lean_object* lean_st_ref_take(lean_object*);
lean_object* l_Lean_ScopedEnvExtension_modifyState___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
lean_object* lean_st_ref_put(lean_object*, lean_object*);
lean_object* l_Lean_ConstantInfo_type(lean_object*);
lean_object* l_Lean_Meta_forallTelescope___at___00Lean_Meta_Match_getMkMatcherInputInContext_spec__6___redArg(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Environment_unlockAsync(lean_object*);
lean_object* l_Lean_setEnv___at___00Lean_Meta_addDefaultInstance_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdxFor_x3f(lean_object*, lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
uint8_t l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_NameSet_insert(lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdx_x3f(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedModuleData_default;
lean_object* lean_array_to_list(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* lean_string_append(lean_object*, lean_object*);
extern lean_object* l_Lean_Parser_ParserExtension_instInhabitedState_default;
lean_object* l_Lean_ScopedEnvExtension_getState___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_PersistentHashMap_find_x3f___at___00Lean_Meta_Simp_getSimprocDeclKeys_x3f_spec__1___redArg(lean_object*, lean_object*);
uint8_t l_Lean_PersistentHashMap_contains___at___00__private_Lean_Elab_Do_Basic_0__Lean_Elab_Do_expandNestedActionsAux_spec__2___redArg(lean_object*, lean_object*);
extern lean_object* l_Lean_Meta_instInhabitedInstances_default;
uint8_t l_Array_contains___at___00__private_Lean_Elab_Match_0__Lean_Elab_Term_generalize_spec__1(lean_object*, lean_object*);
lean_object* l_Lean_Expr_getForallBody(lean_object*);
lean_object* l_Lean_Expr_getUsedConstants(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "tactic"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__0_value),LEAN_SCALAR_PTR_LITERAL(99, 76, 33, 121, 85, 143, 17, 224)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "conv"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__2_value),LEAN_SCALAR_PTR_LITERAL(232, 67, 39, 189, 45, 247, 54, 81)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__5_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories___closed__5_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName___boxed(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "_inhabitedExprDummy"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__1_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__1_value),LEAN_SCALAR_PTR_LITERAL(37, 247, 56, 151, 29, 116, 116, 243)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "ParserDescr"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "symbol"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "nonReservedSymbol"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "node"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = "trailingNode"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "nodeWithAntiquot"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "unary"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "binary"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "orelse"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__9_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__9_value),LEAN_SCALAR_PTR_LITERAL(78, 76, 4, 51, 251, 212, 116, 5)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "andthen"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__11_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__11_value),LEAN_SCALAR_PTR_LITERAL(40, 255, 78, 30, 143, 119, 117, 174)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "atomic"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__13_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__13_value),LEAN_SCALAR_PTR_LITERAL(56, 145, 113, 208, 127, 167, 216, 55)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__14_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "patternIgnore"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__15_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__15_value),LEAN_SCALAR_PTR_LITERAL(195, 83, 213, 191, 208, 4, 123, 240)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__16_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__0_value),LEAN_SCALAR_PTR_LITERAL(70, 193, 83, 126, 233, 67, 208, 165)}};
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value_aux_1 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__1_value),LEAN_SCALAR_PTR_LITERAL(92, 191, 134, 190, 206, 60, 55, 123)}};
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value_aux_1),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__5_value),LEAN_SCALAR_PTR_LITERAL(244, 189, 49, 139, 49, 220, 81, 91)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg(uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg___boxed(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "("};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "{"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 1, .m_data = "⟨"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__3_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__6_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__7_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening___closed__7_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1(lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2(uint8_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Coe"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__0_value),LEAN_SCALAR_PTR_LITERAL(215, 70, 184, 182, 52, 50, 221, 222)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "CoeTC"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__2_value),LEAN_SCALAR_PTR_LITERAL(155, 201, 85, 89, 156, 102, 176, 23)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CoeOut"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__4_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__4_value),LEAN_SCALAR_PTR_LITERAL(71, 250, 85, 116, 106, 224, 213, 96)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CoeOTC"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__6_value),LEAN_SCALAR_PTR_LITERAL(111, 72, 226, 223, 176, 135, 249, 158)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "CoeHead"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__8_value),LEAN_SCALAR_PTR_LITERAL(81, 252, 40, 17, 86, 68, 183, 153)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CoeHTC"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__10_value),LEAN_SCALAR_PTR_LITERAL(124, 132, 21, 63, 47, 218, 4, 178)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "CoeTail"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__12_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__12_value),LEAN_SCALAR_PTR_LITERAL(173, 198, 210, 83, 180, 81, 209, 87)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "CoeHTCT"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__14_value),LEAN_SCALAR_PTR_LITERAL(175, 158, 238, 40, 175, 192, 85, 134)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__15_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CoeDep"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__16_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__16_value),LEAN_SCALAR_PTR_LITERAL(50, 156, 153, 72, 131, 30, 13, 212)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__17_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "CoeT"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__18_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__19_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__18_value),LEAN_SCALAR_PTR_LITERAL(144, 0, 82, 253, 29, 221, 45, 84)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__19 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__19_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__20_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "CoeFun"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__20 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__20_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__21_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__20_value),LEAN_SCALAR_PTR_LITERAL(224, 121, 249, 91, 203, 193, 161, 225)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__21 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__21_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__22_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "CoeSort"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__22 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__22_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__23_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__22_value),LEAN_SCALAR_PTR_LITERAL(196, 41, 56, 145, 201, 10, 66, 222)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__23 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__23_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__24_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__23_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__24 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__24_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__21_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__24_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__25_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__26_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__19_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__25_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__26 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__26_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__17_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__26_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__27 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__27_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__28_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__15_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__27_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__28 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__28_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__29_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__28_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__29 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__29_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__30_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__11_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__29_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__30 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__30_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__31_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__30_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__31 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__31_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__32_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__31_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__32 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__32_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__33_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__32_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__33 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__33_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__34_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__33_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__34 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__34_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__35_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__34_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__35 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__35_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__35_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0(lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___lam__0(lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0(lean_object*, lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "x"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(243, 101, 181, 186, 114, 114, 131, 189)}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1(lean_object*, uint8_t, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed__const__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + sizeof(size_t)*1, .m_other = 0, .m_tag = 0}, .m_objs = {(lean_object*)(size_t)(0ULL)}};
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed__const__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed__const__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg___boxed(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 12, .m_capacity = 12, .m_length = 11, .m_data = "the syntax "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " of "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 29, .m_capacity = 29, .m_length = 28, .m_data = " overlaps the syntax of Lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 36, .m_capacity = 36, .m_length = 35, .m_data = " changes the meaning of the syntax "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "the instance "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 43, .m_capacity = 43, .m_length = 42, .m_data = " changes a coercion between standard types"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares(lean_object* v_r_1_, lean_object* v_env_2_, lean_object* v_n_3_){
_start:
{
lean_object* v___x_4_; 
v___x_4_ = l_Lean_Environment_getModuleIdxFor_x3f(v_env_2_, v_n_3_);
if (lean_obj_tag(v___x_4_) == 0)
{
uint8_t v___x_5_; 
lean_dec_ref(v_r_1_);
v___x_5_ = 1;
return v___x_5_;
}
else
{
lean_object* v_val_6_; lean_object* v_ours_7_; lean_object* v___x_8_; lean_object* v___x_9_; lean_object* v___x_10_; lean_object* v___x_11_; lean_object* v___x_12_; uint8_t v___x_13_; 
v_val_6_ = lean_ctor_get(v___x_4_, 0);
lean_inc(v_val_6_);
lean_dec_ref_known(v___x_4_, 1);
v_ours_7_ = lean_ctor_get(v_r_1_, 0);
lean_inc_ref(v_ours_7_);
lean_dec_ref(v_r_1_);
v___x_8_ = lean_box(0);
v___x_9_ = l_Lean_Environment_header(v_env_2_);
v___x_10_ = l_Lean_EnvironmentHeader_moduleNames(v___x_9_);
v___x_11_ = lean_array_get(v___x_8_, v___x_10_, v_val_6_);
lean_dec(v_val_6_);
lean_dec_ref(v___x_10_);
v___x_12_ = lean_apply_1(v_ours_7_, v___x_11_);
v___x_13_ = lean_unbox(v___x_12_);
return v___x_13_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares___boxed(lean_object* v_r_14_, lean_object* v_env_15_, lean_object* v_n_16_){
_start:
{
uint8_t v_res_17_; lean_object* v_r_18_; 
v_res_17_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares(v_r_14_, v_env_15_, v_n_16_);
lean_dec(v_n_16_);
lean_dec_ref(v_env_15_);
v_r_18_ = lean_box(v_res_17_);
return v_r_18_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___redArg(lean_object* v_x_19_){
_start:
{
if (lean_obj_tag(v_x_19_) == 0)
{
lean_object* v_a_20_; 
v_a_20_ = lean_ctor_get(v_x_19_, 0);
lean_inc(v_a_20_);
return v_a_20_;
}
else
{
lean_object* v_a_21_; 
v_a_21_ = lean_ctor_get(v_x_19_, 1);
lean_inc(v_a_21_);
return v_a_21_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___redArg___boxed(lean_object* v_x_22_){
_start:
{
lean_object* v_res_23_; 
v_res_23_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___redArg(v_x_22_);
lean_dec_ref(v_x_22_);
return v_res_23_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf(lean_object* v_00_u03b1_24_, lean_object* v_x_25_){
_start:
{
if (lean_obj_tag(v_x_25_) == 0)
{
lean_object* v_a_26_; 
v_a_26_ = lean_ctor_get(v_x_25_, 0);
lean_inc(v_a_26_);
return v_a_26_;
}
else
{
lean_object* v_a_27_; 
v_a_27_ = lean_ctor_get(v_x_25_, 1);
lean_inc(v_a_27_);
return v_a_27_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf___boxed(lean_object* v_00_u03b1_28_, lean_object* v_x_29_){
_start:
{
lean_object* v_res_30_; 
v_res_30_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_entryOf(v_00_u03b1_28_, v_x_29_);
lean_dec_ref(v_x_29_);
return v_res_30_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0(size_t v_sz_31_, size_t v_i_32_, lean_object* v_bs_33_){
_start:
{
uint8_t v___x_34_; 
v___x_34_ = lean_usize_dec_lt(v_i_32_, v_sz_31_);
if (v___x_34_ == 0)
{
return v_bs_33_;
}
else
{
lean_object* v_v_35_; lean_object* v___x_36_; lean_object* v_bs_x27_37_; lean_object* v___y_39_; 
v_v_35_ = lean_array_uget(v_bs_33_, v_i_32_);
v___x_36_ = lean_unsigned_to_nat(0u);
v_bs_x27_37_ = lean_array_uset(v_bs_33_, v_i_32_, v___x_36_);
if (lean_obj_tag(v_v_35_) == 0)
{
lean_object* v_a_44_; lean_object* v_key_45_; 
v_a_44_ = lean_ctor_get(v_v_35_, 0);
lean_inc(v_a_44_);
lean_dec_ref_known(v_v_35_, 1);
v_key_45_ = lean_ctor_get(v_a_44_, 0);
lean_inc(v_key_45_);
lean_dec(v_a_44_);
v___y_39_ = v_key_45_;
goto v___jp_38_;
}
else
{
lean_object* v_a_46_; lean_object* v_key_47_; 
v_a_46_ = lean_ctor_get(v_v_35_, 1);
lean_inc(v_a_46_);
lean_dec_ref_known(v_v_35_, 2);
v_key_47_ = lean_ctor_get(v_a_46_, 0);
lean_inc(v_key_47_);
lean_dec(v_a_46_);
v___y_39_ = v_key_47_;
goto v___jp_38_;
}
v___jp_38_:
{
size_t v___x_40_; size_t v___x_41_; lean_object* v___x_42_; 
v___x_40_ = ((size_t)1ULL);
v___x_41_ = lean_usize_add(v_i_32_, v___x_40_);
v___x_42_ = lean_array_uset(v_bs_x27_37_, v_i_32_, v___y_39_);
v_i_32_ = v___x_41_;
v_bs_33_ = v___x_42_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0___boxed(lean_object* v_sz_48_, lean_object* v_i_49_, lean_object* v_bs_50_){
_start:
{
size_t v_sz_boxed_51_; size_t v_i_boxed_52_; lean_object* v_res_53_; 
v_sz_boxed_51_ = lean_unbox_usize(v_sz_48_);
lean_dec(v_sz_48_);
v_i_boxed_52_ = lean_unbox_usize(v_i_49_);
lean_dec(v_i_49_);
v_res_53_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0(v_sz_boxed_51_, v_i_boxed_52_, v_bs_50_);
return v_res_53_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0(void){
_start:
{
lean_object* v___x_54_; 
v___x_54_ = l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(lean_object* v_attr_55_, lean_object* v_env_56_, lean_object* v_index_57_){
_start:
{
lean_object* v_ext_58_; lean_object* v_ext_59_; lean_object* v___x_60_; uint8_t v___x_61_; lean_object* v___x_62_; size_t v_sz_63_; size_t v___x_64_; lean_object* v___x_65_; 
v_ext_58_ = lean_ctor_get(v_attr_55_, 2);
v_ext_59_ = lean_ctor_get(v_ext_58_, 1);
v___x_60_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0);
v___x_61_ = 0;
v___x_62_ = l_Lean_PersistentEnvExtension_getModuleEntries___redArg(v___x_60_, v_ext_59_, v_env_56_, v_index_57_, v___x_61_);
v_sz_63_ = lean_array_size(v___x_62_);
v___x_64_ = ((size_t)0ULL);
v___x_65_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed_spec__0(v_sz_63_, v___x_64_, v___x_62_);
return v___x_65_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___boxed(lean_object* v_attr_66_, lean_object* v_env_67_, lean_object* v_index_68_){
_start:
{
lean_object* v_res_69_; 
v_res_69_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v_attr_66_, v_env_67_, v_index_68_);
lean_dec(v_index_68_);
lean_dec_ref(v_env_67_);
lean_dec_ref(v_attr_66_);
return v_res_69_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed(lean_object* v_00_u03b3_70_, lean_object* v_attr_71_, lean_object* v_env_72_, lean_object* v_index_73_){
_start:
{
lean_object* v___x_74_; 
v___x_74_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v_attr_71_, v_env_72_, v_index_73_);
return v___x_74_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___boxed(lean_object* v_00_u03b3_75_, lean_object* v_attr_76_, lean_object* v_env_77_, lean_object* v_index_78_){
_start:
{
lean_object* v_res_79_; 
v_res_79_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed(v_00_u03b3_75_, v_attr_76_, v_env_77_, v_index_78_);
lean_dec(v_index_78_);
lean_dec_ref(v_env_77_);
lean_dec_ref(v_attr_76_);
return v_res_79_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated(lean_object* v_env_80_, lean_object* v_index_81_){
_start:
{
lean_object* v___x_82_; lean_object* v___x_83_; lean_object* v___x_84_; lean_object* v___x_85_; lean_object* v___x_86_; lean_object* v___x_87_; lean_object* v___x_88_; lean_object* v___x_89_; lean_object* v___x_90_; lean_object* v___x_91_; lean_object* v___x_92_; lean_object* v___x_93_; lean_object* v___x_94_; lean_object* v___x_95_; 
v___x_82_ = l_Lean_Elab_macroAttribute;
v___x_83_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v___x_82_, v_env_80_, v_index_81_);
v___x_84_ = l_Lean_Elab_Term_termElabAttribute;
v___x_85_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v___x_84_, v_env_80_, v_index_81_);
v___x_86_ = l_Array_append___redArg(v___x_83_, v___x_85_);
lean_dec_ref(v___x_85_);
v___x_87_ = l_Lean_Elab_Do_doElemElabAttribute;
v___x_88_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v___x_87_, v_env_80_, v_index_81_);
v___x_89_ = l_Array_append___redArg(v___x_86_, v___x_88_);
lean_dec_ref(v___x_88_);
v___x_90_ = l_Lean_Elab_Do_controlInfoElemAttribute;
v___x_91_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v___x_90_, v_env_80_, v_index_81_);
v___x_92_ = l_Array_append___redArg(v___x_89_, v___x_91_);
lean_dec_ref(v___x_91_);
v___x_93_ = l_Lean_Elab_Command_commandElabAttribute;
v___x_94_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg(v___x_93_, v_env_80_, v_index_81_);
v___x_95_ = l_Array_append___redArg(v___x_92_, v___x_94_);
lean_dec_ref(v___x_94_);
return v___x_95_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated___boxed(lean_object* v_env_96_, lean_object* v_index_97_){
_start:
{
lean_object* v_res_98_; 
v_res_98_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated(v_env_96_, v_index_97_);
lean_dec(v_index_97_);
lean_dec_ref(v_env_96_);
return v_res_98_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0(lean_object* v_categories_112_, lean_object* v_kind_113_, lean_object* v_x_114_){
_start:
{
if (lean_obj_tag(v_x_114_) == 0)
{
uint8_t v___x_115_; 
v___x_115_ = 0;
return v___x_115_;
}
else
{
lean_object* v_head_116_; lean_object* v_tail_117_; lean_object* v___x_118_; 
v_head_116_ = lean_ctor_get(v_x_114_, 0);
v_tail_117_ = lean_ctor_get(v_x_114_, 1);
v___x_118_ = l_Lean_PersistentHashMap_find_x3f___at___00Lean_Meta_Simp_getSimprocDeclKeys_x3f_spec__1___redArg(v_categories_112_, v_head_116_);
if (lean_obj_tag(v___x_118_) == 0)
{
v_x_114_ = v_tail_117_;
goto _start;
}
else
{
lean_object* v_val_120_; lean_object* v_kinds_121_; uint8_t v___x_122_; 
v_val_120_ = lean_ctor_get(v___x_118_, 0);
lean_inc(v_val_120_);
lean_dec_ref_known(v___x_118_, 1);
v_kinds_121_ = lean_ctor_get(v_val_120_, 1);
lean_inc_ref(v_kinds_121_);
lean_dec(v_val_120_);
v___x_122_ = l_Lean_PersistentHashMap_contains___at___00__private_Lean_Elab_Do_Basic_0__Lean_Elab_Do_expandNestedActionsAux_spec__2___redArg(v_kinds_121_, v_kind_113_);
lean_dec_ref(v_kinds_121_);
if (v___x_122_ == 0)
{
v_x_114_ = v_tail_117_;
goto _start;
}
else
{
return v___x_122_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0___boxed(lean_object* v_categories_124_, lean_object* v_kind_125_, lean_object* v_x_126_){
_start:
{
uint8_t v_res_127_; lean_object* v_r_128_; 
v_res_127_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0(v_categories_124_, v_kind_125_, v_x_126_);
lean_dec(v_x_126_);
lean_dec(v_kind_125_);
lean_dec_ref(v_categories_124_);
v_r_128_ = lean_box(v_res_127_);
return v_r_128_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs(lean_object* v_env_129_, lean_object* v_kind_130_){
_start:
{
lean_object* v___x_131_; lean_object* v_ext_132_; lean_object* v_toEnvExtension_133_; lean_object* v_asyncMode_134_; lean_object* v___x_135_; lean_object* v___x_136_; lean_object* v_categories_137_; lean_object* v___x_138_; uint8_t v___x_139_; 
v___x_131_ = l_Lean_Parser_parserExtension;
v_ext_132_ = lean_ctor_get(v___x_131_, 1);
v_toEnvExtension_133_ = lean_ctor_get(v_ext_132_, 0);
v_asyncMode_134_ = lean_ctor_get(v_toEnvExtension_133_, 2);
v___x_135_ = l_Lean_Parser_ParserExtension_instInhabitedState_default;
v___x_136_ = l_Lean_ScopedEnvExtension_getState___redArg(v___x_135_, v___x_131_, v_env_129_, v_asyncMode_134_);
v_categories_137_ = lean_ctor_get(v___x_136_, 2);
lean_inc_ref(v_categories_137_);
lean_dec(v___x_136_);
v___x_138_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories));
v___x_139_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs_spec__0(v_categories_137_, v_kind_130_, v___x_138_);
lean_dec_ref(v_categories_137_);
return v___x_139_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs___boxed(lean_object* v_env_140_, lean_object* v_kind_141_){
_start:
{
uint8_t v_res_142_; lean_object* v_r_143_; 
v_res_142_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs(v_env_140_, v_kind_141_);
lean_dec(v_kind_141_);
v_r_143_ = lean_box(v_res_142_);
return v_r_143_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(lean_object* v_e_144_, lean_object* v_n_145_){
_start:
{
lean_object* v___x_146_; lean_object* v___x_147_; uint8_t v___x_148_; 
v___x_146_ = l_Lean_Expr_name_x3f(v_e_144_);
v___x_147_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_147_, 0, v_n_145_);
v___x_148_ = l_Option_instBEq_beq___at___00__private_Lean_Elab_Quotation_0__Lean_Elab_Term_Quotation_quoteSyntax_spec__2(v___x_146_, v___x_147_);
lean_dec_ref_known(v___x_147_, 1);
lean_dec(v___x_146_);
return v___x_148_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName___boxed(lean_object* v_e_149_, lean_object* v_n_150_){
_start:
{
uint8_t v_res_151_; lean_object* v_r_152_; 
v_res_151_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(v_e_149_, v_n_150_);
v_r_152_ = lean_box(v_res_151_);
return v_r_152_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0(void){
_start:
{
lean_object* v___x_153_; lean_object* v_dummy_154_; 
v___x_153_ = lean_box(0);
v_dummy_154_ = l_Lean_Expr_sort___override(v___x_153_);
return v_dummy_154_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3(void){
_start:
{
lean_object* v___x_158_; lean_object* v___x_159_; lean_object* v___x_160_; 
v___x_158_ = lean_box(0);
v___x_159_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__2));
v___x_160_ = l_Lean_Expr_const___override(v___x_159_, v___x_158_);
return v___x_160_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(lean_object* v_e_161_, lean_object* v_n_162_){
_start:
{
lean_object* v_dummy_163_; lean_object* v_nargs_164_; lean_object* v___x_165_; lean_object* v___x_166_; lean_object* v___x_167_; lean_object* v___x_168_; lean_object* v___x_169_; uint8_t v___x_170_; 
v_dummy_163_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0);
v_nargs_164_ = l_Lean_Expr_getAppNumArgs(v_e_161_);
lean_inc(v_nargs_164_);
v___x_165_ = lean_mk_array(v_nargs_164_, v_dummy_163_);
v___x_166_ = lean_unsigned_to_nat(1u);
v___x_167_ = lean_nat_sub(v_nargs_164_, v___x_166_);
lean_dec(v_nargs_164_);
v___x_168_ = l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(v_e_161_, v___x_165_, v___x_167_);
v___x_169_ = lean_array_get_size(v___x_168_);
v___x_170_ = lean_nat_dec_lt(v_n_162_, v___x_169_);
if (v___x_170_ == 0)
{
lean_object* v___x_171_; 
lean_dec_ref(v___x_168_);
v___x_171_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3, &lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__3);
return v___x_171_;
}
else
{
lean_object* v___x_172_; 
v___x_172_ = lean_array_fget(v___x_168_, v_n_162_);
lean_dec_ref(v___x_168_);
return v___x_172_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___boxed(lean_object* v_e_173_, lean_object* v_n_174_){
_start:
{
lean_object* v_res_175_; 
v_res_175_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_173_, v_n_174_);
lean_dec(v_n_174_);
return v_res_175_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens(lean_object* v_e_197_){
_start:
{
lean_object* v_e_198_; lean_object* v___x_199_; lean_object* v___x_200_; 
v_e_198_ = l_Lean_Expr_consumeMData(v_e_197_);
lean_dec_ref(v_e_197_);
v___x_199_ = l_Lean_Expr_getAppFn(v_e_198_);
v___x_200_ = l_Lean_Expr_constName_x3f(v___x_199_);
lean_dec_ref(v___x_199_);
if (lean_obj_tag(v___x_200_) == 1)
{
lean_object* v_val_201_; lean_object* v___x_203_; uint8_t v_isShared_204_; uint8_t v_isSharedCheck_297_; 
v_val_201_ = lean_ctor_get(v___x_200_, 0);
v_isSharedCheck_297_ = !lean_is_exclusive(v___x_200_);
if (v_isSharedCheck_297_ == 0)
{
v___x_203_ = v___x_200_;
v_isShared_204_ = v_isSharedCheck_297_;
goto v_resetjp_202_;
}
else
{
lean_inc(v_val_201_);
lean_dec(v___x_200_);
v___x_203_ = lean_box(0);
v_isShared_204_ = v_isSharedCheck_297_;
goto v_resetjp_202_;
}
v_resetjp_202_:
{
if (lean_obj_tag(v_val_201_) == 1)
{
lean_object* v_pre_205_; 
v_pre_205_ = lean_ctor_get(v_val_201_, 0);
lean_inc(v_pre_205_);
if (lean_obj_tag(v_pre_205_) == 1)
{
lean_object* v_pre_206_; 
v_pre_206_ = lean_ctor_get(v_pre_205_, 0);
lean_inc(v_pre_206_);
if (lean_obj_tag(v_pre_206_) == 1)
{
lean_object* v_pre_207_; 
v_pre_207_ = lean_ctor_get(v_pre_206_, 0);
if (lean_obj_tag(v_pre_207_) == 0)
{
lean_object* v_str_208_; lean_object* v_str_209_; lean_object* v_str_210_; lean_object* v___x_211_; uint8_t v___x_212_; 
v_str_208_ = lean_ctor_get(v_val_201_, 1);
lean_inc_ref(v_str_208_);
lean_dec_ref_known(v_val_201_, 2);
v_str_209_ = lean_ctor_get(v_pre_205_, 1);
lean_inc_ref(v_str_209_);
lean_dec_ref_known(v_pre_205_, 2);
v_str_210_ = lean_ctor_get(v_pre_206_, 1);
lean_inc_ref(v_str_210_);
lean_dec_ref_known(v_pre_206_, 2);
v___x_211_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__0));
v___x_212_ = lean_string_dec_eq(v_str_210_, v___x_211_);
lean_dec_ref(v_str_210_);
if (v___x_212_ == 0)
{
lean_object* v___x_213_; 
lean_dec_ref(v_str_209_);
lean_dec_ref(v_str_208_);
lean_del_object(v___x_203_);
lean_dec_ref(v_e_198_);
v___x_213_ = lean_box(0);
return v___x_213_;
}
else
{
lean_object* v___x_214_; uint8_t v___x_215_; 
v___x_214_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__1));
v___x_215_ = lean_string_dec_eq(v_str_209_, v___x_214_);
lean_dec_ref(v_str_209_);
if (v___x_215_ == 0)
{
lean_object* v___x_216_; 
lean_dec_ref(v_str_208_);
lean_del_object(v___x_203_);
lean_dec_ref(v_e_198_);
v___x_216_ = lean_box(0);
return v___x_216_;
}
else
{
uint8_t v___y_218_; lean_object* v___x_243_; uint8_t v___x_244_; 
v___x_243_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__2));
v___x_244_ = lean_string_dec_eq(v_str_208_, v___x_243_);
if (v___x_244_ == 0)
{
lean_object* v___x_245_; uint8_t v___x_246_; 
v___x_245_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__3));
v___x_246_ = lean_string_dec_eq(v_str_208_, v___x_245_);
if (v___x_246_ == 0)
{
lean_object* v___x_247_; uint8_t v___x_248_; 
lean_del_object(v___x_203_);
v___x_247_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__4));
v___x_248_ = lean_string_dec_eq(v_str_208_, v___x_247_);
if (v___x_248_ == 0)
{
lean_object* v___x_249_; uint8_t v___x_250_; 
v___x_249_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__5));
v___x_250_ = lean_string_dec_eq(v_str_208_, v___x_249_);
if (v___x_250_ == 0)
{
lean_object* v___x_251_; uint8_t v___x_252_; 
v___x_251_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__6));
v___x_252_ = lean_string_dec_eq(v_str_208_, v___x_251_);
if (v___x_252_ == 0)
{
lean_object* v___x_253_; uint8_t v___x_254_; 
v___x_253_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__7));
v___x_254_ = lean_string_dec_eq(v_str_208_, v___x_253_);
if (v___x_254_ == 0)
{
lean_object* v___x_255_; uint8_t v___x_256_; 
v___x_255_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__8));
v___x_256_ = lean_string_dec_eq(v_str_208_, v___x_255_);
lean_dec_ref(v_str_208_);
if (v___x_256_ == 0)
{
lean_object* v___x_257_; 
lean_dec_ref(v_e_198_);
v___x_257_ = lean_box(0);
return v___x_257_;
}
else
{
lean_object* v___x_258_; lean_object* v___x_259_; lean_object* v___x_260_; uint8_t v___x_261_; 
v___x_258_ = lean_unsigned_to_nat(0u);
lean_inc_ref(v_e_198_);
v___x_259_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_258_);
v___x_260_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__10));
lean_inc_ref(v___x_259_);
v___x_261_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(v___x_259_, v___x_260_);
if (v___x_261_ == 0)
{
lean_object* v___x_262_; uint8_t v___x_263_; 
v___x_262_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__12));
v___x_263_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(v___x_259_, v___x_262_);
if (v___x_263_ == 0)
{
lean_object* v___x_264_; 
lean_dec_ref(v_e_198_);
v___x_264_ = lean_box(0);
return v___x_264_;
}
else
{
lean_object* v___x_265_; lean_object* v___x_266_; 
v___x_265_ = lean_unsigned_to_nat(1u);
v___x_266_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_265_);
v_e_197_ = v___x_266_;
goto _start;
}
}
else
{
lean_object* v___x_268_; lean_object* v___x_269_; lean_object* v___x_270_; 
lean_dec_ref(v___x_259_);
v___x_268_ = lean_unsigned_to_nat(1u);
lean_inc_ref(v_e_198_);
v___x_269_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_268_);
v___x_270_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens(v___x_269_);
if (lean_obj_tag(v___x_270_) == 0)
{
lean_dec_ref(v_e_198_);
return v___x_270_;
}
else
{
lean_object* v_val_271_; lean_object* v___x_272_; lean_object* v___x_273_; lean_object* v___x_274_; 
v_val_271_ = lean_ctor_get(v___x_270_, 0);
lean_inc(v_val_271_);
lean_dec_ref_known(v___x_270_, 1);
v___x_272_ = lean_unsigned_to_nat(2u);
v___x_273_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_272_);
v___x_274_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens(v___x_273_);
if (lean_obj_tag(v___x_274_) == 0)
{
lean_dec(v_val_271_);
return v___x_274_;
}
else
{
lean_object* v_val_275_; lean_object* v___x_277_; uint8_t v_isShared_278_; uint8_t v_isSharedCheck_283_; 
v_val_275_ = lean_ctor_get(v___x_274_, 0);
v_isSharedCheck_283_ = !lean_is_exclusive(v___x_274_);
if (v_isSharedCheck_283_ == 0)
{
v___x_277_ = v___x_274_;
v_isShared_278_ = v_isSharedCheck_283_;
goto v_resetjp_276_;
}
else
{
lean_inc(v_val_275_);
lean_dec(v___x_274_);
v___x_277_ = lean_box(0);
v_isShared_278_ = v_isSharedCheck_283_;
goto v_resetjp_276_;
}
v_resetjp_276_:
{
lean_object* v___x_279_; lean_object* v___x_281_; 
v___x_279_ = l_List_appendTR___redArg(v_val_271_, v_val_275_);
if (v_isShared_278_ == 0)
{
lean_ctor_set(v___x_277_, 0, v___x_279_);
v___x_281_ = v___x_277_;
goto v_reusejp_280_;
}
else
{
lean_object* v_reuseFailAlloc_282_; 
v_reuseFailAlloc_282_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_282_, 0, v___x_279_);
v___x_281_ = v_reuseFailAlloc_282_;
goto v_reusejp_280_;
}
v_reusejp_280_:
{
return v___x_281_;
}
}
}
}
}
}
}
else
{
lean_object* v___x_284_; lean_object* v___x_285_; lean_object* v___x_286_; uint8_t v___x_287_; 
lean_dec_ref(v_str_208_);
v___x_284_ = lean_unsigned_to_nat(0u);
lean_inc_ref(v_e_198_);
v___x_285_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_284_);
v___x_286_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__14));
lean_inc_ref(v___x_285_);
v___x_287_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(v___x_285_, v___x_286_);
if (v___x_287_ == 0)
{
lean_object* v___x_288_; uint8_t v___x_289_; 
v___x_288_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___closed__16));
v___x_289_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens_isName(v___x_285_, v___x_288_);
v___y_218_ = v___x_289_;
goto v___jp_217_;
}
else
{
lean_dec_ref(v___x_285_);
v___y_218_ = v___x_287_;
goto v___jp_217_;
}
}
}
else
{
lean_dec_ref(v_str_208_);
goto v___jp_223_;
}
}
else
{
lean_object* v___x_290_; lean_object* v___x_291_; 
lean_dec_ref(v_str_208_);
v___x_290_ = lean_unsigned_to_nat(3u);
v___x_291_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_290_);
v_e_197_ = v___x_291_;
goto _start;
}
}
else
{
lean_dec_ref(v_str_208_);
goto v___jp_223_;
}
}
else
{
lean_dec_ref(v_str_208_);
goto v___jp_227_;
}
}
else
{
lean_dec_ref(v_str_208_);
goto v___jp_227_;
}
v___jp_217_:
{
if (v___y_218_ == 0)
{
lean_object* v___x_219_; 
lean_dec_ref(v_e_198_);
v___x_219_ = lean_box(0);
return v___x_219_;
}
else
{
lean_object* v___x_220_; lean_object* v___x_221_; 
v___x_220_ = lean_unsigned_to_nat(1u);
v___x_221_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_220_);
v_e_197_ = v___x_221_;
goto _start;
}
}
v___jp_223_:
{
lean_object* v___x_224_; lean_object* v___x_225_; 
v___x_224_ = lean_unsigned_to_nat(2u);
v___x_225_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_224_);
v_e_197_ = v___x_225_;
goto _start;
}
v___jp_227_:
{
lean_object* v___x_228_; lean_object* v___x_229_; 
v___x_228_ = lean_unsigned_to_nat(0u);
v___x_229_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0(v_e_198_, v___x_228_);
if (lean_obj_tag(v___x_229_) == 9)
{
lean_object* v_a_230_; 
v_a_230_ = lean_ctor_get(v___x_229_, 0);
lean_inc_ref(v_a_230_);
lean_dec_ref_known(v___x_229_, 1);
if (lean_obj_tag(v_a_230_) == 1)
{
lean_object* v_val_231_; lean_object* v___x_232_; lean_object* v___x_233_; lean_object* v___x_234_; lean_object* v___x_235_; lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_239_; 
v_val_231_ = lean_ctor_get(v_a_230_, 0);
lean_inc_ref(v_val_231_);
lean_dec_ref_known(v_a_230_, 1);
v___x_232_ = lean_string_utf8_byte_size(v_val_231_);
v___x_233_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_233_, 0, v_val_231_);
lean_ctor_set(v___x_233_, 1, v___x_228_);
lean_ctor_set(v___x_233_, 2, v___x_232_);
v___x_234_ = l_String_Slice_trimAscii(v___x_233_);
v___x_235_ = l_String_Slice_toString(v___x_234_);
lean_dec_ref(v___x_234_);
v___x_236_ = lean_box(0);
v___x_237_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_237_, 0, v___x_235_);
lean_ctor_set(v___x_237_, 1, v___x_236_);
if (v_isShared_204_ == 0)
{
lean_ctor_set(v___x_203_, 0, v___x_237_);
v___x_239_ = v___x_203_;
goto v_reusejp_238_;
}
else
{
lean_object* v_reuseFailAlloc_240_; 
v_reuseFailAlloc_240_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_240_, 0, v___x_237_);
v___x_239_ = v_reuseFailAlloc_240_;
goto v_reusejp_238_;
}
v_reusejp_238_:
{
return v___x_239_;
}
}
else
{
lean_object* v___x_241_; 
lean_dec_ref(v_a_230_);
lean_del_object(v___x_203_);
v___x_241_ = lean_box(0);
return v___x_241_;
}
}
else
{
lean_object* v___x_242_; 
lean_dec_ref(v___x_229_);
lean_del_object(v___x_203_);
v___x_242_ = lean_box(0);
return v___x_242_;
}
}
}
}
}
else
{
lean_object* v___x_293_; 
lean_dec_ref_known(v_pre_206_, 2);
lean_dec_ref_known(v_pre_205_, 2);
lean_dec_ref_known(v_val_201_, 2);
lean_del_object(v___x_203_);
lean_dec_ref(v_e_198_);
v___x_293_ = lean_box(0);
return v___x_293_;
}
}
else
{
lean_object* v___x_294_; 
lean_dec(v_pre_206_);
lean_dec_ref_known(v_pre_205_, 2);
lean_dec_ref_known(v_val_201_, 2);
lean_del_object(v___x_203_);
lean_dec_ref(v_e_198_);
v___x_294_ = lean_box(0);
return v___x_294_;
}
}
else
{
lean_object* v___x_295_; 
lean_dec(v_pre_205_);
lean_dec_ref_known(v_val_201_, 2);
lean_del_object(v___x_203_);
lean_dec_ref(v_e_198_);
v___x_295_ = lean_box(0);
return v___x_295_;
}
}
else
{
lean_object* v___x_296_; 
lean_del_object(v___x_203_);
lean_dec(v_val_201_);
lean_dec_ref(v_e_198_);
v___x_296_ = lean_box(0);
return v___x_296_;
}
}
}
else
{
lean_object* v___x_298_; 
lean_dec(v___x_200_);
lean_dec_ref(v_e_198_);
v___x_298_ = lean_box(0);
return v___x_298_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0(lean_object* v_as_299_, size_t v_i_300_, size_t v_stop_301_, lean_object* v_b_302_){
_start:
{
lean_object* v___y_304_; lean_object* v___y_309_; uint8_t v___x_314_; 
v___x_314_ = lean_usize_dec_eq(v_i_300_, v_stop_301_);
if (v___x_314_ == 0)
{
lean_object* v___x_315_; 
v___x_315_ = lean_array_uget_borrowed(v_as_299_, v_i_300_);
if (lean_obj_tag(v___x_315_) == 0)
{
lean_object* v_a_316_; 
v_a_316_ = lean_ctor_get(v___x_315_, 0);
v___y_309_ = v_a_316_;
goto v___jp_308_;
}
else
{
lean_object* v_a_317_; 
v_a_317_ = lean_ctor_get(v___x_315_, 1);
v___y_309_ = v_a_317_;
goto v___jp_308_;
}
}
else
{
return v_b_302_;
}
v___jp_303_:
{
size_t v___x_305_; size_t v___x_306_; 
v___x_305_ = ((size_t)1ULL);
v___x_306_ = lean_usize_add(v_i_300_, v___x_305_);
v_i_300_ = v___x_306_;
v_b_302_ = v___y_304_;
goto _start;
}
v___jp_308_:
{
if (lean_obj_tag(v___y_309_) == 3)
{
lean_object* v_catName_310_; lean_object* v_declName_311_; lean_object* v___x_312_; lean_object* v___x_313_; 
v_catName_310_ = lean_ctor_get(v___y_309_, 0);
v_declName_311_ = lean_ctor_get(v___y_309_, 1);
lean_inc(v_declName_311_);
lean_inc(v_catName_310_);
v___x_312_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_312_, 0, v_catName_310_);
lean_ctor_set(v___x_312_, 1, v_declName_311_);
v___x_313_ = lean_array_push(v_b_302_, v___x_312_);
v___y_304_ = v___x_313_;
goto v___jp_303_;
}
else
{
v___y_304_ = v_b_302_;
goto v___jp_303_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0___boxed(lean_object* v_as_318_, lean_object* v_i_319_, lean_object* v_stop_320_, lean_object* v_b_321_){
_start:
{
size_t v_i_boxed_322_; size_t v_stop_boxed_323_; lean_object* v_res_324_; 
v_i_boxed_322_ = lean_unbox_usize(v_i_319_);
lean_dec(v_i_319_);
v_stop_boxed_323_ = lean_unbox_usize(v_stop_320_);
lean_dec(v_stop_320_);
v_res_324_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0(v_as_318_, v_i_boxed_322_, v_stop_boxed_323_, v_b_321_);
lean_dec_ref(v_as_318_);
return v_res_324_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0(lean_object* v_as_327_, lean_object* v_start_328_, lean_object* v_stop_329_){
_start:
{
lean_object* v___x_330_; uint8_t v___x_331_; 
v___x_330_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___closed__0));
v___x_331_ = lean_nat_dec_lt(v_start_328_, v_stop_329_);
if (v___x_331_ == 0)
{
return v___x_330_;
}
else
{
lean_object* v___x_332_; uint8_t v___x_333_; 
v___x_332_ = lean_array_get_size(v_as_327_);
v___x_333_ = lean_nat_dec_le(v_stop_329_, v___x_332_);
if (v___x_333_ == 0)
{
uint8_t v___x_334_; 
v___x_334_ = lean_nat_dec_lt(v_start_328_, v___x_332_);
if (v___x_334_ == 0)
{
return v___x_330_;
}
else
{
size_t v___x_335_; size_t v___x_336_; lean_object* v___x_337_; 
v___x_335_ = lean_usize_of_nat(v_start_328_);
v___x_336_ = lean_usize_of_nat(v___x_332_);
v___x_337_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0(v_as_327_, v___x_335_, v___x_336_, v___x_330_);
return v___x_337_;
}
}
else
{
size_t v___x_338_; size_t v___x_339_; lean_object* v___x_340_; 
v___x_338_ = lean_usize_of_nat(v_start_328_);
v___x_339_ = lean_usize_of_nat(v_stop_329_);
v___x_340_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0_spec__0(v_as_327_, v___x_338_, v___x_339_, v___x_330_);
return v___x_340_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___boxed(lean_object* v_as_341_, lean_object* v_start_342_, lean_object* v_stop_343_){
_start:
{
lean_object* v_res_344_; 
v_res_344_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0(v_as_341_, v_start_342_, v_stop_343_);
lean_dec(v_stop_343_);
lean_dec(v_start_342_);
lean_dec_ref(v_as_341_);
return v_res_344_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers(lean_object* v_env_345_, lean_object* v_index_346_){
_start:
{
lean_object* v___x_347_; lean_object* v_ext_348_; lean_object* v___x_349_; uint8_t v___x_350_; lean_object* v___x_351_; lean_object* v___x_352_; lean_object* v___x_353_; lean_object* v___x_354_; 
v___x_347_ = l_Lean_Parser_parserExtension;
v_ext_348_ = lean_ctor_get(v___x_347_, 1);
v___x_349_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_keyed___redArg___closed__0);
v___x_350_ = 0;
v___x_351_ = l_Lean_PersistentEnvExtension_getModuleEntries___redArg(v___x_349_, v_ext_348_, v_env_345_, v_index_346_, v___x_350_);
v___x_352_ = lean_unsigned_to_nat(0u);
v___x_353_ = lean_array_get_size(v___x_351_);
v___x_354_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0(v___x_351_, v___x_352_, v___x_353_);
lean_dec_ref(v___x_351_);
return v___x_354_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers___boxed(lean_object* v_env_355_, lean_object* v_index_356_){
_start:
{
lean_object* v_res_357_; 
v_res_357_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers(v_env_355_, v_index_356_);
lean_dec(v_index_356_);
lean_dec_ref(v_env_355_);
return v_res_357_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr(lean_object* v_env_366_, lean_object* v_decl_367_){
_start:
{
uint8_t v___x_370_; lean_object* v___x_371_; 
v___x_370_ = 0;
v___x_371_ = l_Lean_Environment_find_x3f(v_env_366_, v_decl_367_, v___x_370_);
if (lean_obj_tag(v___x_371_) == 0)
{
goto v___jp_368_;
}
else
{
lean_object* v_val_372_; uint8_t v___x_373_; lean_object* v___x_374_; 
v_val_372_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_val_372_);
lean_dec_ref_known(v___x_371_, 1);
v___x_373_ = 1;
v___x_374_ = l_Lean_ConstantInfo_value_x3f(v_val_372_, v___x_373_);
if (lean_obj_tag(v___x_374_) == 0)
{
goto v___jp_368_;
}
else
{
lean_object* v_val_375_; uint8_t v___y_377_; lean_object* v___x_381_; lean_object* v___x_382_; uint8_t v___x_383_; 
v_val_375_ = lean_ctor_get(v___x_374_, 0);
lean_inc(v_val_375_);
lean_dec_ref_known(v___x_374_, 1);
v___x_381_ = l_Lean_Expr_getAppFn(v_val_375_);
v___x_382_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__1));
v___x_383_ = l_Lean_Expr_isConstOf(v___x_381_, v___x_382_);
lean_dec_ref(v___x_381_);
if (v___x_383_ == 0)
{
v___y_377_ = v___x_373_;
goto v___jp_376_;
}
else
{
v___y_377_ = v___x_370_;
goto v___jp_376_;
}
v___jp_376_:
{
lean_object* v___x_378_; lean_object* v___x_379_; lean_object* v___x_380_; 
v___x_378_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens(v_val_375_);
v___x_379_ = lean_box(v___y_377_);
v___x_380_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_380_, 0, v___x_379_);
lean_ctor_set(v___x_380_, 1, v___x_378_);
return v___x_380_;
}
}
}
v___jp_368_:
{
lean_object* v___x_369_; 
v___x_369_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr___closed__0));
return v___x_369_;
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(lean_object* v_a_384_, lean_object* v_x_385_){
_start:
{
if (lean_obj_tag(v_x_385_) == 0)
{
uint8_t v___x_386_; 
v___x_386_ = 0;
return v___x_386_;
}
else
{
lean_object* v_key_387_; lean_object* v_tail_388_; uint8_t v___y_390_; lean_object* v_fst_392_; lean_object* v_snd_393_; lean_object* v_fst_394_; lean_object* v_snd_395_; uint8_t v___x_396_; 
v_key_387_ = lean_ctor_get(v_x_385_, 0);
v_tail_388_ = lean_ctor_get(v_x_385_, 2);
v_fst_392_ = lean_ctor_get(v_key_387_, 0);
v_snd_393_ = lean_ctor_get(v_key_387_, 1);
v_fst_394_ = lean_ctor_get(v_a_384_, 0);
v_snd_395_ = lean_ctor_get(v_a_384_, 1);
v___x_396_ = lean_name_eq(v_fst_392_, v_fst_394_);
if (v___x_396_ == 0)
{
v___y_390_ = v___x_396_;
goto v___jp_389_;
}
else
{
lean_object* v_fst_397_; lean_object* v_snd_398_; lean_object* v_fst_399_; lean_object* v_snd_400_; uint8_t v___y_402_; uint8_t v___x_405_; 
v_fst_397_ = lean_ctor_get(v_snd_393_, 0);
v_snd_398_ = lean_ctor_get(v_snd_393_, 1);
v_fst_399_ = lean_ctor_get(v_snd_395_, 0);
v_snd_400_ = lean_ctor_get(v_snd_395_, 1);
v___x_405_ = lean_unbox(v_fst_399_);
if (v___x_405_ == 0)
{
uint8_t v___x_406_; 
v___x_406_ = lean_unbox(v_fst_397_);
if (v___x_406_ == 0)
{
v___y_402_ = v___x_396_;
goto v___jp_401_;
}
else
{
v_x_385_ = v_tail_388_;
goto _start;
}
}
else
{
uint8_t v___x_408_; 
v___x_408_ = lean_unbox(v_fst_397_);
v___y_402_ = v___x_408_;
goto v___jp_401_;
}
v___jp_401_:
{
if (v___y_402_ == 0)
{
v_x_385_ = v_tail_388_;
goto _start;
}
else
{
uint8_t v___x_404_; 
v___x_404_ = lean_string_dec_eq(v_snd_398_, v_snd_400_);
v___y_390_ = v___x_404_;
goto v___jp_389_;
}
}
}
v___jp_389_:
{
if (v___y_390_ == 0)
{
v_x_385_ = v_tail_388_;
goto _start;
}
else
{
return v___y_390_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg___boxed(lean_object* v_a_409_, lean_object* v_x_410_){
_start:
{
uint8_t v_res_411_; lean_object* v_r_412_; 
v_res_411_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(v_a_409_, v_x_410_);
lean_dec(v_x_410_);
lean_dec_ref(v_a_409_);
v_r_412_ = lean_box(v_res_411_);
return v_r_412_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10___redArg(lean_object* v_x_413_, lean_object* v_x_414_){
_start:
{
if (lean_obj_tag(v_x_414_) == 0)
{
return v_x_413_;
}
else
{
lean_object* v_key_415_; lean_object* v_value_416_; lean_object* v_tail_417_; lean_object* v___x_419_; uint8_t v_isShared_420_; uint8_t v_isSharedCheck_458_; 
v_key_415_ = lean_ctor_get(v_x_414_, 0);
v_value_416_ = lean_ctor_get(v_x_414_, 1);
v_tail_417_ = lean_ctor_get(v_x_414_, 2);
v_isSharedCheck_458_ = !lean_is_exclusive(v_x_414_);
if (v_isSharedCheck_458_ == 0)
{
v___x_419_ = v_x_414_;
v_isShared_420_ = v_isSharedCheck_458_;
goto v_resetjp_418_;
}
else
{
lean_inc(v_tail_417_);
lean_inc(v_value_416_);
lean_inc(v_key_415_);
lean_dec(v_x_414_);
v___x_419_ = lean_box(0);
v_isShared_420_ = v_isSharedCheck_458_;
goto v_resetjp_418_;
}
v_resetjp_418_:
{
lean_object* v_fst_421_; lean_object* v_snd_422_; lean_object* v___x_423_; lean_object* v___y_425_; uint64_t v___y_426_; uint64_t v___y_427_; uint64_t v___y_449_; 
v_fst_421_ = lean_ctor_get(v_key_415_, 0);
v_snd_422_ = lean_ctor_get(v_key_415_, 1);
v___x_423_ = lean_array_get_size(v_x_413_);
if (lean_obj_tag(v_fst_421_) == 0)
{
uint64_t v___x_456_; 
v___x_456_ = 1723ULL;
v___y_449_ = v___x_456_;
goto v___jp_448_;
}
else
{
uint64_t v_hash_457_; 
v_hash_457_ = lean_ctor_get_uint64(v_fst_421_, sizeof(void*)*2);
v___y_449_ = v_hash_457_;
goto v___jp_448_;
}
v___jp_424_:
{
uint64_t v___x_428_; uint64_t v___x_429_; uint64_t v___x_430_; uint64_t v___x_431_; uint64_t v___x_432_; uint64_t v_fold_433_; uint64_t v___x_434_; uint64_t v___x_435_; uint64_t v___x_436_; size_t v___x_437_; size_t v___x_438_; size_t v___x_439_; size_t v___x_440_; size_t v___x_441_; lean_object* v___x_442_; lean_object* v___x_444_; 
v___x_428_ = lean_string_hash(v___y_425_);
lean_dec_ref(v___y_425_);
v___x_429_ = lean_uint64_mix_hash(v___y_427_, v___x_428_);
v___x_430_ = lean_uint64_mix_hash(v___y_426_, v___x_429_);
v___x_431_ = 32ULL;
v___x_432_ = lean_uint64_shift_right(v___x_430_, v___x_431_);
v_fold_433_ = lean_uint64_xor(v___x_430_, v___x_432_);
v___x_434_ = 16ULL;
v___x_435_ = lean_uint64_shift_right(v_fold_433_, v___x_434_);
v___x_436_ = lean_uint64_xor(v_fold_433_, v___x_435_);
v___x_437_ = lean_uint64_to_usize(v___x_436_);
v___x_438_ = lean_usize_of_nat(v___x_423_);
v___x_439_ = ((size_t)1ULL);
v___x_440_ = lean_usize_sub(v___x_438_, v___x_439_);
v___x_441_ = lean_usize_land(v___x_437_, v___x_440_);
v___x_442_ = lean_array_uget_borrowed(v_x_413_, v___x_441_);
lean_inc(v___x_442_);
if (v_isShared_420_ == 0)
{
lean_ctor_set(v___x_419_, 2, v___x_442_);
v___x_444_ = v___x_419_;
goto v_reusejp_443_;
}
else
{
lean_object* v_reuseFailAlloc_447_; 
v_reuseFailAlloc_447_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v_reuseFailAlloc_447_, 0, v_key_415_);
lean_ctor_set(v_reuseFailAlloc_447_, 1, v_value_416_);
lean_ctor_set(v_reuseFailAlloc_447_, 2, v___x_442_);
v___x_444_ = v_reuseFailAlloc_447_;
goto v_reusejp_443_;
}
v_reusejp_443_:
{
lean_object* v___x_445_; 
v___x_445_ = lean_array_uset(v_x_413_, v___x_441_, v___x_444_);
v_x_413_ = v___x_445_;
v_x_414_ = v_tail_417_;
goto _start;
}
}
v___jp_448_:
{
lean_object* v_fst_450_; uint8_t v___x_451_; 
v_fst_450_ = lean_ctor_get(v_snd_422_, 0);
v___x_451_ = lean_unbox(v_fst_450_);
if (v___x_451_ == 0)
{
lean_object* v_snd_452_; uint64_t v___x_453_; 
v_snd_452_ = lean_ctor_get(v_snd_422_, 1);
v___x_453_ = 13ULL;
lean_inc(v_snd_452_);
v___y_425_ = v_snd_452_;
v___y_426_ = v___y_449_;
v___y_427_ = v___x_453_;
goto v___jp_424_;
}
else
{
lean_object* v_snd_454_; uint64_t v___x_455_; 
v_snd_454_ = lean_ctor_get(v_snd_422_, 1);
v___x_455_ = 11ULL;
lean_inc(v_snd_454_);
v___y_425_ = v_snd_454_;
v___y_426_ = v___y_449_;
v___y_427_ = v___x_455_;
goto v___jp_424_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2___redArg(lean_object* v_i_459_, lean_object* v_source_460_, lean_object* v_target_461_){
_start:
{
lean_object* v___x_462_; uint8_t v___x_463_; 
v___x_462_ = lean_array_get_size(v_source_460_);
v___x_463_ = lean_nat_dec_lt(v_i_459_, v___x_462_);
if (v___x_463_ == 0)
{
lean_dec_ref(v_source_460_);
lean_dec(v_i_459_);
return v_target_461_;
}
else
{
lean_object* v_es_464_; lean_object* v___x_465_; lean_object* v_source_466_; lean_object* v_target_467_; lean_object* v___x_468_; lean_object* v___x_469_; 
v_es_464_ = lean_array_fget(v_source_460_, v_i_459_);
v___x_465_ = lean_box(0);
v_source_466_ = lean_array_fset(v_source_460_, v_i_459_, v___x_465_);
v_target_467_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10___redArg(v_target_461_, v_es_464_);
v___x_468_ = lean_unsigned_to_nat(1u);
v___x_469_ = lean_nat_add(v_i_459_, v___x_468_);
lean_dec(v_i_459_);
v_i_459_ = v___x_469_;
v_source_460_ = v_source_466_;
v_target_461_ = v_target_467_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1___redArg(lean_object* v_data_471_){
_start:
{
lean_object* v___x_472_; lean_object* v___x_473_; lean_object* v_nbuckets_474_; lean_object* v___x_475_; lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; 
v___x_472_ = lean_array_get_size(v_data_471_);
v___x_473_ = lean_unsigned_to_nat(2u);
v_nbuckets_474_ = lean_nat_mul(v___x_472_, v___x_473_);
v___x_475_ = lean_unsigned_to_nat(0u);
v___x_476_ = lean_box(0);
v___x_477_ = lean_mk_array(v_nbuckets_474_, v___x_476_);
v___x_478_ = lean_array_propagate_mark(v_data_471_, v___x_477_);
v___x_479_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2___redArg(v___x_475_, v_data_471_, v___x_478_);
return v___x_479_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(lean_object* v_m_480_, lean_object* v_a_481_, lean_object* v_b_482_){
_start:
{
lean_object* v_size_483_; lean_object* v_buckets_484_; lean_object* v_fst_485_; lean_object* v_snd_486_; lean_object* v___x_487_; uint64_t v___y_489_; lean_object* v___y_490_; uint64_t v___y_491_; uint64_t v___y_532_; 
v_size_483_ = lean_ctor_get(v_m_480_, 0);
v_buckets_484_ = lean_ctor_get(v_m_480_, 1);
v_fst_485_ = lean_ctor_get(v_a_481_, 0);
v_snd_486_ = lean_ctor_get(v_a_481_, 1);
v___x_487_ = lean_array_get_size(v_buckets_484_);
if (lean_obj_tag(v_fst_485_) == 0)
{
uint64_t v___x_539_; 
v___x_539_ = 1723ULL;
v___y_532_ = v___x_539_;
goto v___jp_531_;
}
else
{
uint64_t v_hash_540_; 
v_hash_540_ = lean_ctor_get_uint64(v_fst_485_, sizeof(void*)*2);
v___y_532_ = v_hash_540_;
goto v___jp_531_;
}
v___jp_488_:
{
uint64_t v___x_492_; uint64_t v___x_493_; uint64_t v___x_494_; uint64_t v___x_495_; uint64_t v___x_496_; uint64_t v_fold_497_; uint64_t v___x_498_; uint64_t v___x_499_; uint64_t v___x_500_; size_t v___x_501_; size_t v___x_502_; size_t v___x_503_; size_t v___x_504_; size_t v___x_505_; lean_object* v_bkt_506_; uint8_t v___x_507_; 
v___x_492_ = lean_string_hash(v___y_490_);
lean_dec_ref(v___y_490_);
v___x_493_ = lean_uint64_mix_hash(v___y_491_, v___x_492_);
v___x_494_ = lean_uint64_mix_hash(v___y_489_, v___x_493_);
v___x_495_ = 32ULL;
v___x_496_ = lean_uint64_shift_right(v___x_494_, v___x_495_);
v_fold_497_ = lean_uint64_xor(v___x_494_, v___x_496_);
v___x_498_ = 16ULL;
v___x_499_ = lean_uint64_shift_right(v_fold_497_, v___x_498_);
v___x_500_ = lean_uint64_xor(v_fold_497_, v___x_499_);
v___x_501_ = lean_uint64_to_usize(v___x_500_);
v___x_502_ = lean_usize_of_nat(v___x_487_);
v___x_503_ = ((size_t)1ULL);
v___x_504_ = lean_usize_sub(v___x_502_, v___x_503_);
v___x_505_ = lean_usize_land(v___x_501_, v___x_504_);
v_bkt_506_ = lean_array_uget_borrowed(v_buckets_484_, v___x_505_);
v___x_507_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(v_a_481_, v_bkt_506_);
if (v___x_507_ == 0)
{
lean_object* v___x_509_; uint8_t v_isShared_510_; uint8_t v_isSharedCheck_528_; 
lean_inc_ref(v_buckets_484_);
lean_inc(v_size_483_);
v_isSharedCheck_528_ = !lean_is_exclusive(v_m_480_);
if (v_isSharedCheck_528_ == 0)
{
lean_object* v_unused_529_; lean_object* v_unused_530_; 
v_unused_529_ = lean_ctor_get(v_m_480_, 1);
lean_dec(v_unused_529_);
v_unused_530_ = lean_ctor_get(v_m_480_, 0);
lean_dec(v_unused_530_);
v___x_509_ = v_m_480_;
v_isShared_510_ = v_isSharedCheck_528_;
goto v_resetjp_508_;
}
else
{
lean_dec(v_m_480_);
v___x_509_ = lean_box(0);
v_isShared_510_ = v_isSharedCheck_528_;
goto v_resetjp_508_;
}
v_resetjp_508_:
{
lean_object* v___x_511_; lean_object* v_size_x27_512_; lean_object* v___x_513_; lean_object* v_buckets_x27_514_; lean_object* v___x_515_; lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; uint8_t v___x_520_; 
v___x_511_ = lean_unsigned_to_nat(1u);
v_size_x27_512_ = lean_nat_add(v_size_483_, v___x_511_);
lean_dec(v_size_483_);
lean_inc(v_bkt_506_);
v___x_513_ = lean_alloc_ctor(1, 3, 0);
lean_ctor_set(v___x_513_, 0, v_a_481_);
lean_ctor_set(v___x_513_, 1, v_b_482_);
lean_ctor_set(v___x_513_, 2, v_bkt_506_);
v_buckets_x27_514_ = lean_array_uset(v_buckets_484_, v___x_505_, v___x_513_);
v___x_515_ = lean_unsigned_to_nat(4u);
v___x_516_ = lean_nat_mul(v_size_x27_512_, v___x_515_);
v___x_517_ = lean_unsigned_to_nat(3u);
v___x_518_ = lean_nat_div(v___x_516_, v___x_517_);
lean_dec(v___x_516_);
v___x_519_ = lean_array_get_size(v_buckets_x27_514_);
v___x_520_ = lean_nat_dec_le(v___x_518_, v___x_519_);
lean_dec(v___x_518_);
if (v___x_520_ == 0)
{
lean_object* v_val_521_; lean_object* v___x_523_; 
v_val_521_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1___redArg(v_buckets_x27_514_);
if (v_isShared_510_ == 0)
{
lean_ctor_set(v___x_509_, 1, v_val_521_);
lean_ctor_set(v___x_509_, 0, v_size_x27_512_);
v___x_523_ = v___x_509_;
goto v_reusejp_522_;
}
else
{
lean_object* v_reuseFailAlloc_524_; 
v_reuseFailAlloc_524_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_524_, 0, v_size_x27_512_);
lean_ctor_set(v_reuseFailAlloc_524_, 1, v_val_521_);
v___x_523_ = v_reuseFailAlloc_524_;
goto v_reusejp_522_;
}
v_reusejp_522_:
{
return v___x_523_;
}
}
else
{
lean_object* v___x_526_; 
if (v_isShared_510_ == 0)
{
lean_ctor_set(v___x_509_, 1, v_buckets_x27_514_);
lean_ctor_set(v___x_509_, 0, v_size_x27_512_);
v___x_526_ = v___x_509_;
goto v_reusejp_525_;
}
else
{
lean_object* v_reuseFailAlloc_527_; 
v_reuseFailAlloc_527_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_527_, 0, v_size_x27_512_);
lean_ctor_set(v_reuseFailAlloc_527_, 1, v_buckets_x27_514_);
v___x_526_ = v_reuseFailAlloc_527_;
goto v_reusejp_525_;
}
v_reusejp_525_:
{
return v___x_526_;
}
}
}
}
else
{
lean_dec(v_b_482_);
lean_dec_ref(v_a_481_);
return v_m_480_;
}
}
v___jp_531_:
{
lean_object* v_fst_533_; uint8_t v___x_534_; 
v_fst_533_ = lean_ctor_get(v_snd_486_, 0);
v___x_534_ = lean_unbox(v_fst_533_);
if (v___x_534_ == 0)
{
lean_object* v_snd_535_; uint64_t v___x_536_; 
v_snd_535_ = lean_ctor_get(v_snd_486_, 1);
v___x_536_ = 13ULL;
lean_inc(v_snd_535_);
v___y_489_ = v___y_532_;
v___y_490_ = v_snd_535_;
v___y_491_ = v___x_536_;
goto v___jp_488_;
}
else
{
lean_object* v_snd_537_; uint64_t v___x_538_; 
v_snd_537_ = lean_ctor_get(v_snd_486_, 1);
v___x_538_ = 11ULL;
lean_inc(v_snd_537_);
v___y_489_ = v___y_532_;
v___y_490_ = v_snd_537_;
v___y_491_ = v___x_538_;
goto v___jp_488_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg(uint8_t v_fst_541_, lean_object* v_fst_542_, lean_object* v_as_x27_543_, lean_object* v_b_544_){
_start:
{
if (lean_obj_tag(v_as_x27_543_) == 0)
{
lean_object* v___x_546_; 
lean_dec(v_fst_542_);
v___x_546_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_546_, 0, v_b_544_);
return v___x_546_;
}
else
{
lean_object* v_head_547_; lean_object* v_tail_548_; lean_object* v___x_549_; lean_object* v___x_550_; lean_object* v___x_551_; lean_object* v___x_552_; lean_object* v___x_553_; 
v_head_547_ = lean_ctor_get(v_as_x27_543_, 0);
v_tail_548_ = lean_ctor_get(v_as_x27_543_, 1);
v___x_549_ = lean_box(v_fst_541_);
lean_inc(v_head_547_);
v___x_550_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_550_, 0, v___x_549_);
lean_ctor_set(v___x_550_, 1, v_head_547_);
lean_inc(v_fst_542_);
v___x_551_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_551_, 0, v_fst_542_);
lean_ctor_set(v___x_551_, 1, v___x_550_);
v___x_552_ = lean_box(0);
v___x_553_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(v_b_544_, v___x_551_, v___x_552_);
v_as_x27_543_ = v_tail_548_;
v_b_544_ = v___x_553_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg___boxed(lean_object* v_fst_555_, lean_object* v_fst_556_, lean_object* v_as_x27_557_, lean_object* v_b_558_, lean_object* v___y_559_){
_start:
{
uint8_t v_fst_3922__boxed_560_; lean_object* v_res_561_; 
v_fst_3922__boxed_560_ = lean_unbox(v_fst_555_);
v_res_561_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg(v_fst_3922__boxed_560_, v_fst_556_, v_as_x27_557_, v_b_558_);
lean_dec(v_as_x27_557_);
return v_res_561_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6(lean_object* v_env_562_, lean_object* v_as_563_, size_t v_sz_564_, size_t v_i_565_, lean_object* v_b_566_){
_start:
{
uint8_t v___x_568_; 
v___x_568_ = lean_usize_dec_lt(v_i_565_, v_sz_564_);
if (v___x_568_ == 0)
{
lean_object* v___x_569_; 
lean_dec_ref(v_env_562_);
v___x_569_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_569_, 0, v_b_566_);
return v___x_569_;
}
else
{
lean_object* v_a_570_; lean_object* v_fst_571_; lean_object* v_snd_572_; lean_object* v___x_573_; lean_object* v_fst_574_; lean_object* v_snd_575_; lean_object* v___y_577_; 
v_a_570_ = lean_array_uget_borrowed(v_as_563_, v_i_565_);
v_fst_571_ = lean_ctor_get(v_a_570_, 0);
v_snd_572_ = lean_ctor_get(v_a_570_, 1);
lean_inc(v_snd_572_);
lean_inc_ref(v_env_562_);
v___x_573_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr(v_env_562_, v_snd_572_);
v_fst_574_ = lean_ctor_get(v___x_573_, 0);
lean_inc(v_fst_574_);
v_snd_575_ = lean_ctor_get(v___x_573_, 1);
lean_inc(v_snd_575_);
lean_dec_ref(v___x_573_);
if (lean_obj_tag(v_snd_575_) == 0)
{
lean_object* v___x_584_; 
v___x_584_ = lean_box(0);
v___y_577_ = v___x_584_;
goto v___jp_576_;
}
else
{
lean_object* v_val_585_; 
v_val_585_ = lean_ctor_get(v_snd_575_, 0);
lean_inc(v_val_585_);
lean_dec_ref_known(v_snd_575_, 1);
v___y_577_ = v_val_585_;
goto v___jp_576_;
}
v___jp_576_:
{
uint8_t v___x_578_; lean_object* v___x_579_; 
v___x_578_ = lean_unbox(v_fst_574_);
lean_dec(v_fst_574_);
lean_inc(v_fst_571_);
v___x_579_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg(v___x_578_, v_fst_571_, v___y_577_, v_b_566_);
lean_dec(v___y_577_);
if (lean_obj_tag(v___x_579_) == 0)
{
lean_object* v_a_580_; size_t v___x_581_; size_t v___x_582_; 
v_a_580_ = lean_ctor_get(v___x_579_, 0);
lean_inc(v_a_580_);
lean_dec_ref_known(v___x_579_, 1);
v___x_581_ = ((size_t)1ULL);
v___x_582_ = lean_usize_add(v_i_565_, v___x_581_);
v_i_565_ = v___x_582_;
v_b_566_ = v_a_580_;
goto _start;
}
else
{
lean_dec_ref(v_env_562_);
return v___x_579_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6___boxed(lean_object* v_env_586_, lean_object* v_as_587_, lean_object* v_sz_588_, lean_object* v_i_589_, lean_object* v_b_590_, lean_object* v___y_591_){
_start:
{
size_t v_sz_boxed_592_; size_t v_i_boxed_593_; lean_object* v_res_594_; 
v_sz_boxed_592_ = lean_unbox_usize(v_sz_588_);
lean_dec(v_sz_588_);
v_i_boxed_593_ = lean_unbox_usize(v_i_589_);
lean_dec(v_i_589_);
v_res_594_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6(v_env_586_, v_as_587_, v_sz_boxed_592_, v_i_boxed_593_, v_b_590_);
lean_dec_ref(v_as_587_);
return v_res_594_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg(lean_object* v_r_595_, lean_object* v___x_596_, lean_object* v_env_597_, lean_object* v_range_598_, lean_object* v_b_599_, lean_object* v_i_600_){
_start:
{
lean_object* v_stop_602_; lean_object* v_step_603_; lean_object* v_a_605_; uint8_t v___x_608_; 
v_stop_602_ = lean_ctor_get(v_range_598_, 1);
v_step_603_ = lean_ctor_get(v_range_598_, 2);
v___x_608_ = lean_nat_dec_lt(v_i_600_, v_stop_602_);
if (v___x_608_ == 0)
{
lean_object* v___x_609_; 
lean_dec(v_i_600_);
lean_dec_ref(v_env_597_);
lean_dec_ref(v_r_595_);
v___x_609_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_609_, 0, v_b_599_);
return v___x_609_;
}
else
{
lean_object* v_ours_610_; lean_object* v___x_611_; lean_object* v___x_612_; lean_object* v___x_613_; uint8_t v___x_614_; 
v_ours_610_ = lean_ctor_get(v_r_595_, 0);
v___x_611_ = lean_box(0);
v___x_612_ = lean_array_get_borrowed(v___x_611_, v___x_596_, v_i_600_);
lean_inc_ref(v_ours_610_);
lean_inc(v___x_612_);
v___x_613_ = lean_apply_1(v_ours_610_, v___x_612_);
v___x_614_ = lean_unbox(v___x_613_);
if (v___x_614_ == 0)
{
v_a_605_ = v_b_599_;
goto v___jp_604_;
}
else
{
lean_object* v___x_615_; size_t v_sz_616_; size_t v___x_617_; lean_object* v___x_618_; 
v___x_615_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers(v_env_597_, v_i_600_);
v_sz_616_ = lean_array_size(v___x_615_);
v___x_617_ = ((size_t)0ULL);
lean_inc_ref(v_env_597_);
v___x_618_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_tokens_spec__6(v_env_597_, v___x_615_, v_sz_616_, v___x_617_, v_b_599_);
lean_dec_ref(v___x_615_);
if (lean_obj_tag(v___x_618_) == 0)
{
lean_object* v_a_619_; 
v_a_619_ = lean_ctor_get(v___x_618_, 0);
lean_inc(v_a_619_);
lean_dec_ref_known(v___x_618_, 1);
v_a_605_ = v_a_619_;
goto v___jp_604_;
}
else
{
lean_dec(v_i_600_);
lean_dec_ref(v_env_597_);
lean_dec_ref(v_r_595_);
return v___x_618_;
}
}
}
v___jp_604_:
{
lean_object* v___x_606_; 
v___x_606_ = lean_nat_add(v_i_600_, v_step_603_);
lean_dec(v_i_600_);
v_b_599_ = v_a_605_;
v_i_600_ = v___x_606_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg___boxed(lean_object* v_r_620_, lean_object* v___x_621_, lean_object* v_env_622_, lean_object* v_range_623_, lean_object* v_b_624_, lean_object* v_i_625_, lean_object* v___y_626_){
_start:
{
lean_object* v_res_627_; 
v_res_627_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg(v_r_620_, v___x_621_, v_env_622_, v_range_623_, v_b_624_, v_i_625_);
lean_dec_ref(v_range_623_);
lean_dec_ref(v___x_621_);
return v_res_627_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(lean_object* v_init_628_, lean_object* v_x_629_){
_start:
{
if (lean_obj_tag(v_x_629_) == 0)
{
lean_object* v_k_630_; lean_object* v_v_631_; lean_object* v_l_632_; lean_object* v_r_633_; lean_object* v___x_634_; lean_object* v___x_635_; lean_object* v___x_636_; 
v_k_630_ = lean_ctor_get(v_x_629_, 1);
v_v_631_ = lean_ctor_get(v_x_629_, 2);
v_l_632_ = lean_ctor_get(v_x_629_, 3);
v_r_633_ = lean_ctor_get(v_x_629_, 4);
v___x_634_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(v_init_628_, v_r_633_);
lean_inc(v_v_631_);
lean_inc(v_k_630_);
v___x_635_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_635_, 0, v_k_630_);
lean_ctor_set(v___x_635_, 1, v_v_631_);
v___x_636_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_636_, 0, v___x_635_);
lean_ctor_set(v___x_636_, 1, v___x_634_);
v_init_628_ = v___x_636_;
v_x_629_ = v_l_632_;
goto _start;
}
else
{
return v_init_628_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1___boxed(lean_object* v_init_638_, lean_object* v_x_639_){
_start:
{
lean_object* v_res_640_; 
v_res_640_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(v_init_638_, v_x_639_);
lean_dec(v_x_639_);
return v_res_640_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg(lean_object* v_fst_641_, lean_object* v_as_x27_642_, lean_object* v_b_643_){
_start:
{
if (lean_obj_tag(v_as_x27_642_) == 0)
{
lean_object* v___x_645_; 
lean_dec(v_fst_641_);
v___x_645_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_645_, 0, v_b_643_);
return v___x_645_;
}
else
{
lean_object* v_head_646_; lean_object* v_tail_647_; lean_object* v_fst_648_; uint8_t v___x_649_; lean_object* v___x_650_; lean_object* v___x_651_; lean_object* v___x_652_; lean_object* v___x_653_; lean_object* v___x_654_; lean_object* v___x_655_; 
v_head_646_ = lean_ctor_get(v_as_x27_642_, 0);
v_tail_647_ = lean_ctor_get(v_as_x27_642_, 1);
v_fst_648_ = lean_ctor_get(v_head_646_, 0);
v___x_649_ = 1;
v___x_650_ = l_Lean_Name_getString_x21(v_fst_648_);
v___x_651_ = lean_box(v___x_649_);
v___x_652_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_652_, 0, v___x_651_);
lean_ctor_set(v___x_652_, 1, v___x_650_);
lean_inc(v_fst_641_);
v___x_653_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_653_, 0, v_fst_641_);
lean_ctor_set(v___x_653_, 1, v___x_652_);
v___x_654_ = lean_box(0);
v___x_655_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(v_b_643_, v___x_653_, v___x_654_);
v_as_x27_642_ = v_tail_647_;
v_b_643_ = v___x_655_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg___boxed(lean_object* v_fst_657_, lean_object* v_as_x27_658_, lean_object* v_b_659_, lean_object* v___y_660_){
_start:
{
lean_object* v_res_661_; 
v_res_661_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg(v_fst_657_, v_as_x27_658_, v_b_659_);
lean_dec(v_as_x27_658_);
return v_res_661_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg(lean_object* v_fst_662_, lean_object* v_as_x27_663_, lean_object* v_b_664_){
_start:
{
if (lean_obj_tag(v_as_x27_663_) == 0)
{
lean_object* v___x_666_; 
lean_dec(v_fst_662_);
v___x_666_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_666_, 0, v_b_664_);
return v___x_666_;
}
else
{
lean_object* v_head_667_; lean_object* v_tail_668_; lean_object* v_fst_669_; uint8_t v___x_670_; lean_object* v___x_671_; lean_object* v___x_672_; lean_object* v___x_673_; lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_676_; 
v_head_667_ = lean_ctor_get(v_as_x27_663_, 0);
v_tail_668_ = lean_ctor_get(v_as_x27_663_, 1);
v_fst_669_ = lean_ctor_get(v_head_667_, 0);
v___x_670_ = 0;
v___x_671_ = l_Lean_Name_getString_x21(v_fst_669_);
v___x_672_ = lean_box(v___x_670_);
v___x_673_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_673_, 0, v___x_672_);
lean_ctor_set(v___x_673_, 1, v___x_671_);
lean_inc(v_fst_662_);
v___x_674_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_674_, 0, v_fst_662_);
lean_ctor_set(v___x_674_, 1, v___x_673_);
v___x_675_ = lean_box(0);
v___x_676_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(v_b_664_, v___x_674_, v___x_675_);
v_as_x27_663_ = v_tail_668_;
v_b_664_ = v___x_676_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg___boxed(lean_object* v_fst_678_, lean_object* v_as_x27_679_, lean_object* v_b_680_, lean_object* v___y_681_){
_start:
{
lean_object* v_res_682_; 
v_res_682_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg(v_fst_678_, v_as_x27_679_, v_b_680_);
lean_dec(v_as_x27_679_);
return v_res_682_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg(lean_object* v_as_x27_683_, lean_object* v_b_684_){
_start:
{
if (lean_obj_tag(v_as_x27_683_) == 0)
{
lean_object* v___x_686_; 
v___x_686_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_686_, 0, v_b_684_);
return v___x_686_;
}
else
{
lean_object* v_head_687_; lean_object* v_snd_688_; lean_object* v_tables_689_; lean_object* v_tail_690_; lean_object* v_fst_691_; lean_object* v_leadingTable_692_; lean_object* v_trailingTable_693_; lean_object* v___x_694_; lean_object* v___x_695_; lean_object* v___x_696_; lean_object* v_a_697_; lean_object* v___x_698_; lean_object* v___x_699_; lean_object* v_a_700_; 
v_head_687_ = lean_ctor_get(v_as_x27_683_, 0);
v_snd_688_ = lean_ctor_get(v_head_687_, 1);
v_tables_689_ = lean_ctor_get(v_snd_688_, 2);
v_tail_690_ = lean_ctor_get(v_as_x27_683_, 1);
v_fst_691_ = lean_ctor_get(v_head_687_, 0);
v_leadingTable_692_ = lean_ctor_get(v_tables_689_, 0);
v_trailingTable_693_ = lean_ctor_get(v_tables_689_, 2);
v___x_694_ = lean_box(0);
v___x_695_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(v___x_694_, v_leadingTable_692_);
lean_inc_n(v_fst_691_, 2);
v___x_696_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg(v_fst_691_, v___x_695_, v_b_684_);
lean_dec(v___x_695_);
v_a_697_ = lean_ctor_get(v___x_696_, 0);
lean_inc(v_a_697_);
lean_dec_ref(v___x_696_);
v___x_698_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_Reading_tokens_spec__1(v___x_694_, v_trailingTable_693_);
v___x_699_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg(v_fst_691_, v___x_698_, v_a_697_);
lean_dec(v___x_698_);
v_a_700_ = lean_ctor_get(v___x_699_, 0);
lean_inc(v_a_700_);
lean_dec_ref(v___x_699_);
v_as_x27_683_ = v_tail_690_;
v_b_684_ = v_a_700_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg___boxed(lean_object* v_as_x27_702_, lean_object* v_b_703_, lean_object* v___y_704_){
_start:
{
lean_object* v_res_705_; 
v_res_705_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg(v_as_x27_702_, v_b_703_);
lean_dec(v_as_x27_702_);
return v_res_705_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0(void){
_start:
{
lean_object* v___x_706_; lean_object* v___x_707_; lean_object* v___x_708_; 
v___x_706_ = lean_box(0);
v___x_707_ = lean_unsigned_to_nat(16u);
v___x_708_ = lean_mk_array(v___x_707_, v___x_706_);
return v___x_708_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1(void){
_start:
{
lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v_tokens_711_; 
v___x_709_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0, &lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__0);
v___x_710_ = lean_unsigned_to_nat(0u);
v_tokens_711_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_tokens_711_, 0, v___x_710_);
lean_ctor_set(v_tokens_711_, 1, v___x_709_);
return v_tokens_711_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens(lean_object* v_r_712_, lean_object* v_env_713_){
_start:
{
lean_object* v___x_715_; lean_object* v_tokens_716_; lean_object* v___x_717_; lean_object* v___x_718_; lean_object* v___x_719_; lean_object* v___x_720_; lean_object* v_a_721_; lean_object* v___x_722_; lean_object* v___x_723_; lean_object* v___x_724_; lean_object* v___x_725_; lean_object* v___x_726_; lean_object* v___x_727_; 
v___x_715_ = lean_unsigned_to_nat(0u);
v_tokens_716_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1, &lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___closed__1);
v___x_717_ = l_Lean_Parser_builtinParserCategoriesRef;
v___x_718_ = lean_st_ref_get(v___x_717_);
v___x_719_ = l_Lean_PersistentHashMap_toList___at___00Lean_Compiler_LCNF_toLCNFType_spec__2___redArg(v___x_718_);
lean_dec(v___x_718_);
v___x_720_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg(v___x_719_, v_tokens_716_);
lean_dec(v___x_719_);
v_a_721_ = lean_ctor_get(v___x_720_, 0);
lean_inc(v_a_721_);
lean_dec_ref(v___x_720_);
v___x_722_ = l_Lean_Environment_header(v_env_713_);
v___x_723_ = l_Lean_EnvironmentHeader_moduleNames(v___x_722_);
v___x_724_ = lean_array_get_size(v___x_723_);
v___x_725_ = lean_unsigned_to_nat(1u);
v___x_726_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_726_, 0, v___x_715_);
lean_ctor_set(v___x_726_, 1, v___x_724_);
lean_ctor_set(v___x_726_, 2, v___x_725_);
v___x_727_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg(v_r_712_, v___x_723_, v_env_713_, v___x_726_, v_a_721_, v___x_715_);
lean_dec_ref_known(v___x_726_, 3);
lean_dec_ref(v___x_723_);
return v___x_727_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens___boxed(lean_object* v_r_728_, lean_object* v_env_729_, lean_object* v_a_730_){
_start:
{
lean_object* v_res_731_; 
v_res_731_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens(v_r_728_, v_env_729_);
return v_res_731_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0(lean_object* v_00_u03b2_732_, lean_object* v_m_733_, lean_object* v_a_734_, lean_object* v_b_735_){
_start:
{
lean_object* v___x_736_; 
v___x_736_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0___redArg(v_m_733_, v_a_734_, v_b_735_);
return v___x_736_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2(lean_object* v_fst_737_, lean_object* v_as_738_, lean_object* v_as_x27_739_, lean_object* v_b_740_, lean_object* v_a_741_){
_start:
{
lean_object* v___x_743_; 
v___x_743_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___redArg(v_fst_737_, v_as_x27_739_, v_b_740_);
return v___x_743_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2___boxed(lean_object* v_fst_744_, lean_object* v_as_745_, lean_object* v_as_x27_746_, lean_object* v_b_747_, lean_object* v_a_748_, lean_object* v___y_749_){
_start:
{
lean_object* v_res_750_; 
v_res_750_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__2(v_fst_744_, v_as_745_, v_as_x27_746_, v_b_747_, v_a_748_);
lean_dec(v_as_x27_746_);
lean_dec(v_as_745_);
return v_res_750_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3(lean_object* v_fst_751_, lean_object* v_as_752_, lean_object* v_as_x27_753_, lean_object* v_b_754_, lean_object* v_a_755_){
_start:
{
lean_object* v___x_757_; 
v___x_757_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___redArg(v_fst_751_, v_as_x27_753_, v_b_754_);
return v___x_757_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3___boxed(lean_object* v_fst_758_, lean_object* v_as_759_, lean_object* v_as_x27_760_, lean_object* v_b_761_, lean_object* v_a_762_, lean_object* v___y_763_){
_start:
{
lean_object* v_res_764_; 
v_res_764_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__3(v_fst_758_, v_as_759_, v_as_x27_760_, v_b_761_, v_a_762_);
lean_dec(v_as_x27_760_);
lean_dec(v_as_759_);
return v_res_764_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4(uint8_t v_fst_765_, lean_object* v_fst_766_, lean_object* v_as_767_, lean_object* v_as_x27_768_, lean_object* v_b_769_, lean_object* v_a_770_){
_start:
{
lean_object* v___x_772_; 
v___x_772_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___redArg(v_fst_765_, v_fst_766_, v_as_x27_768_, v_b_769_);
return v___x_772_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4___boxed(lean_object* v_fst_773_, lean_object* v_fst_774_, lean_object* v_as_775_, lean_object* v_as_x27_776_, lean_object* v_b_777_, lean_object* v_a_778_, lean_object* v___y_779_){
_start:
{
uint8_t v_fst_4202__boxed_780_; lean_object* v_res_781_; 
v_fst_4202__boxed_780_ = lean_unbox(v_fst_773_);
v_res_781_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__4(v_fst_4202__boxed_780_, v_fst_774_, v_as_775_, v_as_x27_776_, v_b_777_, v_a_778_);
lean_dec(v_as_x27_776_);
lean_dec(v_as_775_);
return v_res_781_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5(lean_object* v_as_782_, lean_object* v_as_x27_783_, lean_object* v_b_784_, lean_object* v_a_785_){
_start:
{
lean_object* v___x_787_; 
v___x_787_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___redArg(v_as_x27_783_, v_b_784_);
return v___x_787_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5___boxed(lean_object* v_as_788_, lean_object* v_as_x27_789_, lean_object* v_b_790_, lean_object* v_a_791_, lean_object* v___y_792_){
_start:
{
lean_object* v_res_793_; 
v_res_793_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__5(v_as_788_, v_as_x27_789_, v_b_790_, v_a_791_);
lean_dec(v_as_x27_789_);
lean_dec(v_as_788_);
return v_res_793_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7(lean_object* v_r_794_, lean_object* v___x_795_, lean_object* v_env_796_, lean_object* v_range_797_, lean_object* v_b_798_, lean_object* v_i_799_, lean_object* v_hs_800_, lean_object* v_hl_801_){
_start:
{
lean_object* v___x_803_; 
v___x_803_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___redArg(v_r_794_, v___x_795_, v_env_796_, v_range_797_, v_b_798_, v_i_799_);
return v___x_803_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7___boxed(lean_object* v_r_804_, lean_object* v___x_805_, lean_object* v_env_806_, lean_object* v_range_807_, lean_object* v_b_808_, lean_object* v_i_809_, lean_object* v_hs_810_, lean_object* v_hl_811_, lean_object* v___y_812_){
_start:
{
lean_object* v_res_813_; 
v_res_813_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_Check_Reading_tokens_spec__7(v_r_804_, v___x_805_, v_env_806_, v_range_807_, v_b_808_, v_i_809_, v_hs_810_, v_hl_811_);
lean_dec_ref(v_range_807_);
lean_dec_ref(v___x_805_);
return v_res_813_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0(lean_object* v_00_u03b2_814_, lean_object* v_a_815_, lean_object* v_x_816_){
_start:
{
uint8_t v___x_817_; 
v___x_817_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(v_a_815_, v_x_816_);
return v___x_817_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___boxed(lean_object* v_00_u03b2_818_, lean_object* v_a_819_, lean_object* v_x_820_){
_start:
{
uint8_t v_res_821_; lean_object* v_r_822_; 
v_res_821_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0(v_00_u03b2_818_, v_a_819_, v_x_820_);
lean_dec(v_x_820_);
lean_dec_ref(v_a_819_);
v_r_822_ = lean_box(v_res_821_);
return v_r_822_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1(lean_object* v_00_u03b2_823_, lean_object* v_data_824_){
_start:
{
lean_object* v___x_825_; 
v___x_825_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1___redArg(v_data_824_);
return v___x_825_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2(lean_object* v_00_u03b2_826_, lean_object* v_i_827_, lean_object* v_source_828_, lean_object* v_target_829_){
_start:
{
lean_object* v___x_830_; 
v___x_830_ = lp_leanfran_x2dcpp___private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2___redArg(v_i_827_, v_source_828_, v_target_829_);
return v___x_830_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10(lean_object* v_00_u03b2_831_, lean_object* v_x_832_, lean_object* v_x_833_){
_start:
{
lean_object* v___x_834_; 
v___x_834_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00__private_Std_Data_DHashMap_Internal_Defs_0__Std_DHashMap_Internal_Raw_u2080_expand_go___at___00Std_DHashMap_Internal_Raw_u2080_expand___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__1_spec__2_spec__10___redArg(v_x_832_, v_x_833_);
return v___x_834_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1(lean_object* v_token_852_, uint8_t v___x_853_, lean_object* v_x_854_){
_start:
{
if (lean_obj_tag(v_x_854_) == 0)
{
uint8_t v___x_855_; 
v___x_855_ = 0;
return v___x_855_;
}
else
{
lean_object* v_head_856_; lean_object* v_tail_857_; uint8_t v___y_859_; uint8_t v___x_861_; 
v_head_856_ = lean_ctor_get(v_x_854_, 0);
v_tail_857_ = lean_ctor_get(v_x_854_, 1);
v___x_861_ = lean_string_dec_eq(v_token_852_, v_head_856_);
if (v___x_861_ == 0)
{
lean_object* v___x_862_; lean_object* v___x_863_; uint8_t v___x_864_; 
v___x_862_ = lean_string_utf8_byte_size(v_token_852_);
v___x_863_ = lean_string_utf8_byte_size(v_head_856_);
v___x_864_ = lean_nat_dec_le(v___x_863_, v___x_862_);
if (v___x_864_ == 0)
{
v_x_854_ = v_tail_857_;
goto _start;
}
else
{
lean_object* v___x_866_; uint8_t v___x_867_; 
v___x_866_ = lean_unsigned_to_nat(0u);
v___x_867_ = lean_string_memcmp(v_token_852_, v_head_856_, v___x_866_, v___x_866_, v___x_863_);
v___y_859_ = v___x_867_;
goto v___jp_858_;
}
}
else
{
v___y_859_ = v___x_853_;
goto v___jp_858_;
}
v___jp_858_:
{
if (v___y_859_ == 0)
{
v_x_854_ = v_tail_857_;
goto _start;
}
else
{
return v___y_859_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1___boxed(lean_object* v_token_868_, lean_object* v___x_869_, lean_object* v_x_870_){
_start:
{
uint8_t v___x_1030__boxed_871_; uint8_t v_res_872_; lean_object* v_r_873_; 
v___x_1030__boxed_871_ = lean_unbox(v___x_869_);
v_res_872_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1(v_token_868_, v___x_1030__boxed_871_, v_x_870_);
lean_dec(v_x_870_);
lean_dec_ref(v_token_868_);
v_r_873_ = lean_box(v_res_872_);
return v_r_873_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg(lean_object* v_m_874_, lean_object* v_a_875_){
_start:
{
lean_object* v_buckets_876_; lean_object* v_fst_877_; lean_object* v_snd_878_; lean_object* v___x_879_; uint64_t v___y_881_; lean_object* v___y_882_; uint64_t v___y_883_; uint64_t v___y_901_; 
v_buckets_876_ = lean_ctor_get(v_m_874_, 1);
v_fst_877_ = lean_ctor_get(v_a_875_, 0);
v_snd_878_ = lean_ctor_get(v_a_875_, 1);
v___x_879_ = lean_array_get_size(v_buckets_876_);
if (lean_obj_tag(v_fst_877_) == 0)
{
uint64_t v___x_908_; 
v___x_908_ = 1723ULL;
v___y_901_ = v___x_908_;
goto v___jp_900_;
}
else
{
uint64_t v_hash_909_; 
v_hash_909_ = lean_ctor_get_uint64(v_fst_877_, sizeof(void*)*2);
v___y_901_ = v_hash_909_;
goto v___jp_900_;
}
v___jp_880_:
{
uint64_t v___x_884_; uint64_t v___x_885_; uint64_t v___x_886_; uint64_t v___x_887_; uint64_t v___x_888_; uint64_t v_fold_889_; uint64_t v___x_890_; uint64_t v___x_891_; uint64_t v___x_892_; size_t v___x_893_; size_t v___x_894_; size_t v___x_895_; size_t v___x_896_; size_t v___x_897_; lean_object* v___x_898_; uint8_t v___x_899_; 
v___x_884_ = lean_string_hash(v___y_882_);
v___x_885_ = lean_uint64_mix_hash(v___y_883_, v___x_884_);
v___x_886_ = lean_uint64_mix_hash(v___y_881_, v___x_885_);
v___x_887_ = 32ULL;
v___x_888_ = lean_uint64_shift_right(v___x_886_, v___x_887_);
v_fold_889_ = lean_uint64_xor(v___x_886_, v___x_888_);
v___x_890_ = 16ULL;
v___x_891_ = lean_uint64_shift_right(v_fold_889_, v___x_890_);
v___x_892_ = lean_uint64_xor(v_fold_889_, v___x_891_);
v___x_893_ = lean_uint64_to_usize(v___x_892_);
v___x_894_ = lean_usize_of_nat(v___x_879_);
v___x_895_ = ((size_t)1ULL);
v___x_896_ = lean_usize_sub(v___x_894_, v___x_895_);
v___x_897_ = lean_usize_land(v___x_893_, v___x_896_);
v___x_898_ = lean_array_uget_borrowed(v_buckets_876_, v___x_897_);
v___x_899_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_contains___at___00Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00Leanfran_Check_Reading_tokens_spec__0_spec__0___redArg(v_a_875_, v___x_898_);
return v___x_899_;
}
v___jp_900_:
{
lean_object* v_fst_902_; uint8_t v___x_903_; 
v_fst_902_ = lean_ctor_get(v_snd_878_, 0);
v___x_903_ = lean_unbox(v_fst_902_);
if (v___x_903_ == 0)
{
lean_object* v_snd_904_; uint64_t v___x_905_; 
v_snd_904_ = lean_ctor_get(v_snd_878_, 1);
v___x_905_ = 13ULL;
v___y_881_ = v___y_901_;
v___y_882_ = v_snd_904_;
v___y_883_ = v___x_905_;
goto v___jp_880_;
}
else
{
lean_object* v_snd_906_; uint64_t v___x_907_; 
v_snd_906_ = lean_ctor_get(v_snd_878_, 1);
v___x_907_ = 11ULL;
v___y_881_ = v___y_901_;
v___y_882_ = v_snd_906_;
v___y_883_ = v___x_907_;
goto v___jp_880_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg___boxed(lean_object* v_m_910_, lean_object* v_a_911_){
_start:
{
uint8_t v_res_912_; lean_object* v_r_913_; 
v_res_912_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg(v_m_910_, v_a_911_);
lean_dec_ref(v_a_911_);
lean_dec_ref(v_m_910_);
v_r_913_ = lean_box(v_res_912_);
return v_r_913_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2(uint8_t v_fst_914_, lean_object* v_fst_915_, lean_object* v_tokens_916_, lean_object* v_x_917_){
_start:
{
if (lean_obj_tag(v_x_917_) == 0)
{
uint8_t v___x_918_; 
lean_dec(v_fst_915_);
v___x_918_ = 0;
return v___x_918_;
}
else
{
lean_object* v_head_919_; lean_object* v_tail_920_; lean_object* v___x_922_; uint8_t v_isShared_923_; uint8_t v_isSharedCheck_935_; 
v_head_919_ = lean_ctor_get(v_x_917_, 0);
v_tail_920_ = lean_ctor_get(v_x_917_, 1);
v_isSharedCheck_935_ = !lean_is_exclusive(v_x_917_);
if (v_isSharedCheck_935_ == 0)
{
v___x_922_ = v_x_917_;
v_isShared_923_ = v_isSharedCheck_935_;
goto v_resetjp_921_;
}
else
{
lean_inc(v_tail_920_);
lean_inc(v_head_919_);
lean_dec(v_x_917_);
v___x_922_ = lean_box(0);
v_isShared_923_ = v_isSharedCheck_935_;
goto v_resetjp_921_;
}
v_resetjp_921_:
{
uint8_t v___y_925_; lean_object* v___x_927_; lean_object* v___x_929_; 
v___x_927_ = lean_box(v_fst_914_);
lean_inc(v_head_919_);
if (v_isShared_923_ == 0)
{
lean_ctor_set_tag(v___x_922_, 0);
lean_ctor_set(v___x_922_, 1, v_head_919_);
lean_ctor_set(v___x_922_, 0, v___x_927_);
v___x_929_ = v___x_922_;
goto v_reusejp_928_;
}
else
{
lean_object* v_reuseFailAlloc_934_; 
v_reuseFailAlloc_934_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_934_, 0, v___x_927_);
lean_ctor_set(v_reuseFailAlloc_934_, 1, v_head_919_);
v___x_929_ = v_reuseFailAlloc_934_;
goto v_reusejp_928_;
}
v___jp_924_:
{
if (v___y_925_ == 0)
{
v_x_917_ = v_tail_920_;
goto _start;
}
else
{
lean_dec(v_tail_920_);
lean_dec(v_fst_915_);
return v___y_925_;
}
}
v_reusejp_928_:
{
lean_object* v___x_930_; uint8_t v___x_931_; 
lean_inc(v_fst_915_);
v___x_930_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_930_, 0, v_fst_915_);
lean_ctor_set(v___x_930_, 1, v___x_929_);
v___x_931_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg(v_tokens_916_, v___x_930_);
lean_dec_ref_known(v___x_930_, 2);
if (v___x_931_ == 0)
{
lean_object* v___x_932_; uint8_t v___x_933_; 
v___x_932_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_opening));
v___x_933_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__1(v_head_919_, v___x_931_, v___x_932_);
lean_dec(v_head_919_);
v___y_925_ = v___x_933_;
goto v___jp_924_;
}
else
{
lean_dec(v_head_919_);
v___y_925_ = v___x_931_;
goto v___jp_924_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2___boxed(lean_object* v_fst_936_, lean_object* v_fst_937_, lean_object* v_tokens_938_, lean_object* v_x_939_){
_start:
{
uint8_t v_fst_1126__boxed_940_; uint8_t v_res_941_; lean_object* v_r_942_; 
v_fst_1126__boxed_940_ = lean_unbox(v_fst_936_);
v_res_941_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2(v_fst_1126__boxed_940_, v_fst_937_, v_tokens_938_, v_x_939_);
lean_dec_ref(v_tokens_938_);
v_r_942_ = lean_box(v_res_941_);
return v_r_942_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3(lean_object* v_env_946_, lean_object* v_tokens_947_, lean_object* v_as_948_, size_t v_sz_949_, size_t v_i_950_, lean_object* v_b_951_){
_start:
{
lean_object* v_a_953_; uint8_t v___x_957_; 
v___x_957_ = lean_usize_dec_lt(v_i_950_, v_sz_949_);
if (v___x_957_ == 0)
{
lean_dec_ref(v_env_946_);
lean_inc_ref(v_b_951_);
return v_b_951_;
}
else
{
lean_object* v_a_958_; lean_object* v_fst_959_; lean_object* v_snd_960_; lean_object* v___x_961_; lean_object* v_fst_962_; lean_object* v_snd_963_; lean_object* v___x_965_; uint8_t v_isShared_966_; uint8_t v_isSharedCheck_980_; 
v_a_958_ = lean_array_uget_borrowed(v_as_948_, v_i_950_);
v_fst_959_ = lean_ctor_get(v_a_958_, 0);
v_snd_960_ = lean_ctor_get(v_a_958_, 1);
lean_inc(v_snd_960_);
lean_inc_ref(v_env_946_);
v___x_961_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_descr(v_env_946_, v_snd_960_);
v_fst_962_ = lean_ctor_get(v___x_961_, 0);
v_snd_963_ = lean_ctor_get(v___x_961_, 1);
v_isSharedCheck_980_ = !lean_is_exclusive(v___x_961_);
if (v_isSharedCheck_980_ == 0)
{
v___x_965_ = v___x_961_;
v_isShared_966_ = v_isSharedCheck_980_;
goto v_resetjp_964_;
}
else
{
lean_inc(v_snd_963_);
lean_inc(v_fst_962_);
lean_dec(v___x_961_);
v___x_965_ = lean_box(0);
v_isShared_966_ = v_isSharedCheck_980_;
goto v_resetjp_964_;
}
v_resetjp_964_:
{
lean_object* v___x_967_; lean_object* v___x_974_; lean_object* v___x_975_; uint8_t v___x_976_; 
v___x_967_ = lean_box(0);
v___x_974_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0));
v___x_975_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_proofCategories));
v___x_976_ = l_List_elem___at___00Lean_Elab_Do_bindMutVarsFromTuple_spec__0(v_fst_959_, v___x_975_);
if (v___x_976_ == 0)
{
if (lean_obj_tag(v_snd_963_) == 0)
{
lean_dec(v_fst_962_);
lean_dec_ref(v_env_946_);
goto v___jp_968_;
}
else
{
lean_object* v_val_977_; uint8_t v___x_978_; uint8_t v___x_979_; 
v_val_977_ = lean_ctor_get(v_snd_963_, 0);
lean_inc(v_val_977_);
lean_dec_ref_known(v_snd_963_, 1);
v___x_978_ = lean_unbox(v_fst_962_);
lean_dec(v_fst_962_);
lean_inc(v_fst_959_);
v___x_979_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__2(v___x_978_, v_fst_959_, v_tokens_947_, v_val_977_);
if (v___x_979_ == 0)
{
lean_del_object(v___x_965_);
v_a_953_ = v___x_974_;
goto v___jp_952_;
}
else
{
lean_dec_ref(v_env_946_);
goto v___jp_968_;
}
}
}
else
{
lean_del_object(v___x_965_);
lean_dec(v_snd_963_);
lean_dec(v_fst_962_);
v_a_953_ = v___x_974_;
goto v___jp_952_;
}
v___jp_968_:
{
lean_object* v___x_969_; lean_object* v___x_970_; lean_object* v___x_972_; 
lean_inc(v_snd_960_);
v___x_969_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_969_, 0, v_snd_960_);
v___x_970_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_970_, 0, v___x_969_);
if (v_isShared_966_ == 0)
{
lean_ctor_set(v___x_965_, 1, v___x_967_);
lean_ctor_set(v___x_965_, 0, v___x_970_);
v___x_972_ = v___x_965_;
goto v_reusejp_971_;
}
else
{
lean_object* v_reuseFailAlloc_973_; 
v_reuseFailAlloc_973_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_973_, 0, v___x_970_);
lean_ctor_set(v_reuseFailAlloc_973_, 1, v___x_967_);
v___x_972_ = v_reuseFailAlloc_973_;
goto v_reusejp_971_;
}
v_reusejp_971_:
{
return v___x_972_;
}
}
}
}
v___jp_952_:
{
size_t v___x_954_; size_t v___x_955_; 
v___x_954_ = ((size_t)1ULL);
v___x_955_ = lean_usize_add(v_i_950_, v___x_954_);
v_i_950_ = v___x_955_;
v_b_951_ = v_a_953_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___boxed(lean_object* v_env_981_, lean_object* v_tokens_982_, lean_object* v_as_983_, lean_object* v_sz_984_, lean_object* v_i_985_, lean_object* v_b_986_){
_start:
{
size_t v_sz_boxed_987_; size_t v_i_boxed_988_; lean_object* v_res_989_; 
v_sz_boxed_987_ = lean_unbox_usize(v_sz_984_);
lean_dec(v_sz_984_);
v_i_boxed_988_ = lean_unbox_usize(v_i_985_);
lean_dec(v_i_985_);
v_res_989_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3(v_env_981_, v_tokens_982_, v_as_983_, v_sz_boxed_987_, v_i_boxed_988_, v_b_986_);
lean_dec_ref(v_b_986_);
lean_dec_ref(v_as_983_);
lean_dec_ref(v_tokens_982_);
return v_res_989_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed(lean_object* v_tokens_990_, lean_object* v_env_991_, lean_object* v_index_992_){
_start:
{
lean_object* v___x_993_; lean_object* v___x_994_; lean_object* v___x_995_; size_t v_sz_996_; size_t v___x_997_; lean_object* v___x_998_; lean_object* v_fst_999_; 
v___x_993_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers(v_env_991_, v_index_992_);
v___x_994_ = lean_box(0);
v___x_995_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0));
v_sz_996_ = lean_array_size(v___x_993_);
v___x_997_ = ((size_t)0ULL);
v___x_998_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3(v_env_991_, v_tokens_990_, v___x_993_, v_sz_996_, v___x_997_, v___x_995_);
lean_dec_ref(v___x_993_);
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
return v_val_1000_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed___boxed(lean_object* v_tokens_1001_, lean_object* v_env_1002_, lean_object* v_index_1003_){
_start:
{
lean_object* v_res_1004_; 
v_res_1004_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed(v_tokens_1001_, v_env_1002_, v_index_1003_);
lean_dec(v_index_1003_);
lean_dec_ref(v_tokens_1001_);
return v_res_1004_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0(lean_object* v_00_u03b2_1005_, lean_object* v_m_1006_, lean_object* v_a_1007_){
_start:
{
uint8_t v___x_1008_; 
v___x_1008_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___redArg(v_m_1006_, v_a_1007_);
return v___x_1008_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0___boxed(lean_object* v_00_u03b2_1009_, lean_object* v_m_1010_, lean_object* v_a_1011_){
_start:
{
uint8_t v_res_1012_; lean_object* v_r_1013_; 
v_res_1012_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__0(v_00_u03b2_1009_, v_m_1010_, v_a_1011_);
lean_dec_ref(v_a_1011_);
lean_dec_ref(v_m_1010_);
v_r_1013_ = lean_box(v_res_1012_);
return v_r_1013_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0(lean_object* v_r_1087_, lean_object* v___x_1088_, uint8_t v___x_1089_, lean_object* v_as_1090_, size_t v_i_1091_, size_t v_stop_1092_){
_start:
{
uint8_t v___x_1097_; 
v___x_1097_ = lean_usize_dec_eq(v_i_1091_, v_stop_1092_);
if (v___x_1097_ == 0)
{
lean_object* v___x_1098_; uint8_t v___x_1099_; 
v___x_1098_ = lean_array_uget_borrowed(v_as_1090_, v_i_1091_);
lean_inc_ref(v_r_1087_);
v___x_1099_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares(v_r_1087_, v___x_1088_, v___x_1098_);
if (v___x_1099_ == 0)
{
if (v___x_1089_ == 0)
{
goto v___jp_1093_;
}
else
{
lean_dec_ref(v_r_1087_);
return v___x_1089_;
}
}
else
{
goto v___jp_1093_;
}
}
else
{
uint8_t v___x_1100_; 
lean_dec_ref(v_r_1087_);
v___x_1100_ = 0;
return v___x_1100_;
}
v___jp_1093_:
{
size_t v___x_1094_; size_t v___x_1095_; 
v___x_1094_ = ((size_t)1ULL);
v___x_1095_ = lean_usize_add(v_i_1091_, v___x_1094_);
v_i_1091_ = v___x_1095_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0___boxed(lean_object* v_r_1101_, lean_object* v___x_1102_, lean_object* v___x_1103_, lean_object* v_as_1104_, lean_object* v_i_1105_, lean_object* v_stop_1106_){
_start:
{
uint8_t v___x_9014__boxed_1107_; size_t v_i_boxed_1108_; size_t v_stop_boxed_1109_; uint8_t v_res_1110_; lean_object* v_r_1111_; 
v___x_9014__boxed_1107_ = lean_unbox(v___x_1103_);
v_i_boxed_1108_ = lean_unbox_usize(v_i_1105_);
lean_dec(v_i_1105_);
v_stop_boxed_1109_ = lean_unbox_usize(v_stop_1106_);
lean_dec(v_stop_1106_);
v_res_1110_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0(v_r_1101_, v___x_1102_, v___x_9014__boxed_1107_, v_as_1104_, v_i_boxed_1108_, v_stop_boxed_1109_);
lean_dec_ref(v_as_1104_);
lean_dec_ref(v___x_1102_);
v_r_1111_ = lean_box(v_res_1110_);
return v_r_1111_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg(lean_object* v___x_1112_, lean_object* v_modules_1113_, lean_object* v_r_1114_, lean_object* v_as_x27_1115_, lean_object* v_b_1116_){
_start:
{
if (lean_obj_tag(v_as_x27_1115_) == 0)
{
lean_object* v___x_1118_; 
lean_dec_ref(v_r_1114_);
lean_dec_ref(v___x_1112_);
v___x_1118_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1118_, 0, v_b_1116_);
return v___x_1118_;
}
else
{
lean_object* v_head_1119_; lean_object* v_tail_1120_; lean_object* v_fst_1121_; lean_object* v___x_1122_; 
v_head_1119_ = lean_ctor_get(v_as_x27_1115_, 0);
v_tail_1120_ = lean_ctor_get(v_as_x27_1115_, 1);
v_fst_1121_ = lean_ctor_get(v_head_1119_, 0);
v___x_1122_ = l_Lean_Environment_getModuleIdxFor_x3f(v___x_1112_, v_fst_1121_);
if (lean_obj_tag(v___x_1122_) == 1)
{
lean_object* v_val_1123_; lean_object* v___x_1124_; lean_object* v___x_1125_; lean_object* v___x_1126_; lean_object* v___x_1127_; uint8_t v___x_1132_; 
v_val_1123_ = lean_ctor_get(v___x_1122_, 0);
lean_inc(v_val_1123_);
lean_dec_ref_known(v___x_1122_, 1);
v___x_1124_ = lean_box(0);
v___x_1125_ = l_Lean_Environment_header(v___x_1112_);
v___x_1126_ = l_Lean_EnvironmentHeader_moduleNames(v___x_1125_);
v___x_1127_ = lean_array_get(v___x_1124_, v___x_1126_, v_val_1123_);
lean_dec(v_val_1123_);
lean_dec_ref(v___x_1126_);
v___x_1132_ = l_Array_contains___at___00__private_Lean_Elab_Match_0__Lean_Elab_Term_generalize_spec__1(v_modules_1113_, v___x_1127_);
if (v___x_1132_ == 0)
{
lean_dec(v___x_1127_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
else
{
uint8_t v___x_1134_; lean_object* v___x_1135_; 
v___x_1134_ = 0;
lean_inc(v_fst_1121_);
lean_inc_ref(v___x_1112_);
v___x_1135_ = l_Lean_Environment_find_x3f(v___x_1112_, v_fst_1121_, v___x_1134_);
if (lean_obj_tag(v___x_1135_) == 1)
{
lean_object* v_val_1136_; lean_object* v___x_1137_; lean_object* v___x_1138_; lean_object* v___x_1139_; lean_object* v___x_1140_; 
v_val_1136_ = lean_ctor_get(v___x_1135_, 0);
lean_inc(v_val_1136_);
lean_dec_ref_known(v___x_1135_, 1);
v___x_1137_ = l_Lean_ConstantInfo_type(v_val_1136_);
lean_dec(v_val_1136_);
v___x_1138_ = l_Lean_Expr_getForallBody(v___x_1137_);
lean_dec_ref(v___x_1137_);
v___x_1139_ = l_Lean_Expr_getAppFn(v___x_1138_);
v___x_1140_ = l_Lean_Expr_constName_x3f(v___x_1139_);
lean_dec_ref(v___x_1139_);
if (lean_obj_tag(v___x_1140_) == 0)
{
lean_dec_ref(v___x_1138_);
lean_dec(v___x_1127_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
else
{
lean_object* v_val_1142_; lean_object* v___x_1143_; uint8_t v___x_1144_; 
v_val_1142_ = lean_ctor_get(v___x_1140_, 0);
lean_inc(v_val_1142_);
lean_dec_ref_known(v___x_1140_, 1);
v___x_1143_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses));
v___x_1144_ = l_List_elem___at___00Lean_Elab_Do_bindMutVarsFromTuple_spec__0(v_val_1142_, v___x_1143_);
lean_dec(v_val_1142_);
if (v___x_1144_ == 0)
{
lean_dec_ref(v___x_1138_);
lean_dec(v___x_1127_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
else
{
lean_object* v___x_1146_; lean_object* v___x_1147_; lean_object* v___x_1148_; uint8_t v___x_1149_; 
v___x_1146_ = l_Lean_Expr_getUsedConstants(v___x_1138_);
v___x_1147_ = lean_unsigned_to_nat(0u);
v___x_1148_ = lean_array_get_size(v___x_1146_);
v___x_1149_ = lean_nat_dec_lt(v___x_1147_, v___x_1148_);
if (v___x_1149_ == 0)
{
lean_dec_ref(v___x_1146_);
goto v___jp_1128_;
}
else
{
if (v___x_1149_ == 0)
{
lean_dec_ref(v___x_1146_);
goto v___jp_1128_;
}
else
{
size_t v___x_1150_; size_t v___x_1151_; uint8_t v___x_1152_; 
v___x_1150_ = ((size_t)0ULL);
v___x_1151_ = lean_usize_of_nat(v___x_1148_);
lean_inc_ref(v_r_1114_);
v___x_1152_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_Reading_coercion_spec__0(v_r_1114_, v___x_1112_, v___x_1144_, v___x_1146_, v___x_1150_, v___x_1151_);
lean_dec_ref(v___x_1146_);
if (v___x_1152_ == 0)
{
goto v___jp_1128_;
}
else
{
lean_dec(v___x_1127_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
}
}
}
}
}
else
{
lean_dec(v___x_1135_);
lean_dec(v___x_1127_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
}
v___jp_1128_:
{
lean_object* v___x_1129_; lean_object* v___x_1130_; 
lean_inc(v_fst_1121_);
v___x_1129_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1129_, 0, v_fst_1121_);
lean_ctor_set(v___x_1129_, 1, v___x_1127_);
v___x_1130_ = lean_array_push(v_b_1116_, v___x_1129_);
v_as_x27_1115_ = v_tail_1120_;
v_b_1116_ = v___x_1130_;
goto _start;
}
}
else
{
lean_dec(v___x_1122_);
v_as_x27_1115_ = v_tail_1120_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg___boxed(lean_object* v___x_1156_, lean_object* v_modules_1157_, lean_object* v_r_1158_, lean_object* v_as_x27_1159_, lean_object* v_b_1160_, lean_object* v___y_1161_){
_start:
{
lean_object* v_res_1162_; 
v_res_1162_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg(v___x_1156_, v_modules_1157_, v_r_1158_, v_as_x27_1159_, v_b_1160_);
lean_dec(v_as_x27_1159_);
lean_dec_ref(v_modules_1157_);
return v_res_1162_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg(lean_object* v_env_1163_, lean_object* v_x_1164_, lean_object* v___y_1165_, lean_object* v___y_1166_, lean_object* v___y_1167_, lean_object* v___y_1168_){
_start:
{
lean_object* v___x_1170_; lean_object* v_env_1171_; lean_object* v_a_1173_; lean_object* v___x_1183_; lean_object* v___x_1184_; 
v___x_1170_ = lean_st_ref_get(v___y_1168_);
v_env_1171_ = lean_ctor_get(v___x_1170_, 0);
lean_inc_ref(v_env_1171_);
lean_dec(v___x_1170_);
v___x_1183_ = l_Lean_setEnv___at___00Lean_Meta_addDefaultInstance_spec__0___redArg(v_env_1163_, v___y_1166_, v___y_1168_);
lean_dec_ref(v___x_1183_);
lean_inc(v___y_1168_);
lean_inc_ref(v___y_1167_);
lean_inc(v___y_1166_);
lean_inc_ref(v___y_1165_);
v___x_1184_ = lean_apply_5(v_x_1164_, v___y_1165_, v___y_1166_, v___y_1167_, v___y_1168_, lean_box(0));
if (lean_obj_tag(v___x_1184_) == 0)
{
lean_object* v_a_1185_; lean_object* v___x_1186_; lean_object* v___x_1188_; uint8_t v_isShared_1189_; uint8_t v_isSharedCheck_1193_; 
v_a_1185_ = lean_ctor_get(v___x_1184_, 0);
lean_inc(v_a_1185_);
lean_dec_ref_known(v___x_1184_, 1);
v___x_1186_ = l_Lean_setEnv___at___00Lean_Meta_addDefaultInstance_spec__0___redArg(v_env_1171_, v___y_1166_, v___y_1168_);
v_isSharedCheck_1193_ = !lean_is_exclusive(v___x_1186_);
if (v_isSharedCheck_1193_ == 0)
{
lean_object* v_unused_1194_; 
v_unused_1194_ = lean_ctor_get(v___x_1186_, 0);
lean_dec(v_unused_1194_);
v___x_1188_ = v___x_1186_;
v_isShared_1189_ = v_isSharedCheck_1193_;
goto v_resetjp_1187_;
}
else
{
lean_dec(v___x_1186_);
v___x_1188_ = lean_box(0);
v_isShared_1189_ = v_isSharedCheck_1193_;
goto v_resetjp_1187_;
}
v_resetjp_1187_:
{
lean_object* v___x_1191_; 
if (v_isShared_1189_ == 0)
{
lean_ctor_set(v___x_1188_, 0, v_a_1185_);
v___x_1191_ = v___x_1188_;
goto v_reusejp_1190_;
}
else
{
lean_object* v_reuseFailAlloc_1192_; 
v_reuseFailAlloc_1192_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1192_, 0, v_a_1185_);
v___x_1191_ = v_reuseFailAlloc_1192_;
goto v_reusejp_1190_;
}
v_reusejp_1190_:
{
return v___x_1191_;
}
}
}
else
{
lean_object* v_a_1195_; 
v_a_1195_ = lean_ctor_get(v___x_1184_, 0);
lean_inc(v_a_1195_);
lean_dec_ref_known(v___x_1184_, 1);
v_a_1173_ = v_a_1195_;
goto v___jp_1172_;
}
v___jp_1172_:
{
lean_object* v___x_1174_; lean_object* v___x_1176_; uint8_t v_isShared_1177_; uint8_t v_isSharedCheck_1181_; 
v___x_1174_ = l_Lean_setEnv___at___00Lean_Meta_addDefaultInstance_spec__0___redArg(v_env_1171_, v___y_1166_, v___y_1168_);
v_isSharedCheck_1181_ = !lean_is_exclusive(v___x_1174_);
if (v_isSharedCheck_1181_ == 0)
{
lean_object* v_unused_1182_; 
v_unused_1182_ = lean_ctor_get(v___x_1174_, 0);
lean_dec(v_unused_1182_);
v___x_1176_ = v___x_1174_;
v_isShared_1177_ = v_isSharedCheck_1181_;
goto v_resetjp_1175_;
}
else
{
lean_dec(v___x_1174_);
v___x_1176_ = lean_box(0);
v_isShared_1177_ = v_isSharedCheck_1181_;
goto v_resetjp_1175_;
}
v_resetjp_1175_:
{
lean_object* v___x_1179_; 
if (v_isShared_1177_ == 0)
{
lean_ctor_set_tag(v___x_1176_, 1);
lean_ctor_set(v___x_1176_, 0, v_a_1173_);
v___x_1179_ = v___x_1176_;
goto v_reusejp_1178_;
}
else
{
lean_object* v_reuseFailAlloc_1180_; 
v_reuseFailAlloc_1180_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1180_, 0, v_a_1173_);
v___x_1179_ = v_reuseFailAlloc_1180_;
goto v_reusejp_1178_;
}
v_reusejp_1178_:
{
return v___x_1179_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg___boxed(lean_object* v_env_1196_, lean_object* v_x_1197_, lean_object* v___y_1198_, lean_object* v___y_1199_, lean_object* v___y_1200_, lean_object* v___y_1201_, lean_object* v___y_1202_){
_start:
{
lean_object* v_res_1203_; 
v_res_1203_ = lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg(v_env_1196_, v_x_1197_, v___y_1198_, v___y_1199_, v___y_1200_, v___y_1201_);
lean_dec(v___y_1201_);
lean_dec_ref(v___y_1200_);
lean_dec(v___y_1199_);
lean_dec_ref(v___y_1198_);
return v_res_1203_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___lam__0(lean_object* v_fst_1204_, lean_object* v_x_1205_){
_start:
{
lean_object* v___x_1206_; 
v___x_1206_ = l_Lean_Meta_Instances_eraseCore(v_x_1205_, v_fst_1204_);
return v___x_1206_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0(void){
_start:
{
lean_object* v___x_1207_; 
v___x_1207_ = l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
return v___x_1207_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1(void){
_start:
{
lean_object* v___x_1208_; lean_object* v___x_1209_; 
v___x_1208_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__0);
v___x_1209_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1209_, 0, v___x_1208_);
return v___x_1209_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2(void){
_start:
{
lean_object* v___x_1210_; lean_object* v___x_1211_; 
v___x_1210_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1);
v___x_1211_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1211_, 0, v___x_1210_);
lean_ctor_set(v___x_1211_, 1, v___x_1210_);
return v___x_1211_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3(void){
_start:
{
lean_object* v___x_1212_; lean_object* v___x_1213_; 
v___x_1212_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__1);
v___x_1213_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_1213_, 0, v___x_1212_);
lean_ctor_set(v___x_1213_, 1, v___x_1212_);
lean_ctor_set(v___x_1213_, 2, v___x_1212_);
lean_ctor_set(v___x_1213_, 3, v___x_1212_);
lean_ctor_set(v___x_1213_, 4, v___x_1212_);
lean_ctor_set(v___x_1213_, 5, v___x_1212_);
return v___x_1213_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg(lean_object* v_as_1214_, size_t v_sz_1215_, size_t v_i_1216_, lean_object* v_b_1217_, lean_object* v___y_1218_, lean_object* v___y_1219_){
_start:
{
uint8_t v___x_1221_; 
v___x_1221_ = lean_usize_dec_lt(v_i_1216_, v_sz_1215_);
if (v___x_1221_ == 0)
{
lean_object* v___x_1222_; 
v___x_1222_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1222_, 0, v_b_1217_);
return v___x_1222_;
}
else
{
lean_object* v_a_1223_; lean_object* v_fst_1224_; lean_object* v___x_1225_; lean_object* v___x_1226_; lean_object* v___f_1227_; lean_object* v___x_1228_; lean_object* v_env_1229_; lean_object* v_nextMacroScope_1230_; lean_object* v_ngen_1231_; lean_object* v_auxDeclNGen_1232_; lean_object* v_traceState_1233_; lean_object* v_messages_1234_; lean_object* v_infoState_1235_; lean_object* v_snapshotTasks_1236_; lean_object* v___x_1238_; uint8_t v_isShared_1239_; uint8_t v_isSharedCheck_1264_; 
v_a_1223_ = lean_array_uget_borrowed(v_as_1214_, v_i_1216_);
v_fst_1224_ = lean_ctor_get(v_a_1223_, 0);
v___x_1225_ = l_Lean_Meta_instanceExtension;
v___x_1226_ = lean_box(0);
lean_inc(v_fst_1224_);
v___f_1227_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___lam__0), 2, 1);
lean_closure_set(v___f_1227_, 0, v_fst_1224_);
v___x_1228_ = lean_st_ref_take(v___y_1219_);
v_env_1229_ = lean_ctor_get(v___x_1228_, 0);
v_nextMacroScope_1230_ = lean_ctor_get(v___x_1228_, 1);
v_ngen_1231_ = lean_ctor_get(v___x_1228_, 2);
v_auxDeclNGen_1232_ = lean_ctor_get(v___x_1228_, 3);
v_traceState_1233_ = lean_ctor_get(v___x_1228_, 4);
v_messages_1234_ = lean_ctor_get(v___x_1228_, 6);
v_infoState_1235_ = lean_ctor_get(v___x_1228_, 7);
v_snapshotTasks_1236_ = lean_ctor_get(v___x_1228_, 8);
v_isSharedCheck_1264_ = !lean_is_exclusive(v___x_1228_);
if (v_isSharedCheck_1264_ == 0)
{
lean_object* v_unused_1265_; 
v_unused_1265_ = lean_ctor_get(v___x_1228_, 5);
lean_dec(v_unused_1265_);
v___x_1238_ = v___x_1228_;
v_isShared_1239_ = v_isSharedCheck_1264_;
goto v_resetjp_1237_;
}
else
{
lean_inc(v_snapshotTasks_1236_);
lean_inc(v_infoState_1235_);
lean_inc(v_messages_1234_);
lean_inc(v_traceState_1233_);
lean_inc(v_auxDeclNGen_1232_);
lean_inc(v_ngen_1231_);
lean_inc(v_nextMacroScope_1230_);
lean_inc(v_env_1229_);
lean_dec(v___x_1228_);
v___x_1238_ = lean_box(0);
v_isShared_1239_ = v_isSharedCheck_1264_;
goto v_resetjp_1237_;
}
v_resetjp_1237_:
{
lean_object* v___x_1240_; lean_object* v___x_1241_; lean_object* v___x_1243_; 
v___x_1240_ = l_Lean_ScopedEnvExtension_modifyState___redArg(v___x_1225_, v_env_1229_, v___f_1227_);
v___x_1241_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__2);
if (v_isShared_1239_ == 0)
{
lean_ctor_set(v___x_1238_, 5, v___x_1241_);
lean_ctor_set(v___x_1238_, 0, v___x_1240_);
v___x_1243_ = v___x_1238_;
goto v_reusejp_1242_;
}
else
{
lean_object* v_reuseFailAlloc_1263_; 
v_reuseFailAlloc_1263_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_1263_, 0, v___x_1240_);
lean_ctor_set(v_reuseFailAlloc_1263_, 1, v_nextMacroScope_1230_);
lean_ctor_set(v_reuseFailAlloc_1263_, 2, v_ngen_1231_);
lean_ctor_set(v_reuseFailAlloc_1263_, 3, v_auxDeclNGen_1232_);
lean_ctor_set(v_reuseFailAlloc_1263_, 4, v_traceState_1233_);
lean_ctor_set(v_reuseFailAlloc_1263_, 5, v___x_1241_);
lean_ctor_set(v_reuseFailAlloc_1263_, 6, v_messages_1234_);
lean_ctor_set(v_reuseFailAlloc_1263_, 7, v_infoState_1235_);
lean_ctor_set(v_reuseFailAlloc_1263_, 8, v_snapshotTasks_1236_);
v___x_1243_ = v_reuseFailAlloc_1263_;
goto v_reusejp_1242_;
}
v_reusejp_1242_:
{
lean_object* v___x_1244_; lean_object* v___x_1245_; lean_object* v_mctx_1246_; lean_object* v_zetaDeltaFVarIds_1247_; lean_object* v_postponed_1248_; lean_object* v_diag_1249_; lean_object* v___x_1251_; uint8_t v_isShared_1252_; uint8_t v_isSharedCheck_1261_; 
v___x_1244_ = lean_st_ref_put(v___y_1219_, v___x_1243_);
v___x_1245_ = lean_st_ref_take(v___y_1218_);
v_mctx_1246_ = lean_ctor_get(v___x_1245_, 0);
v_zetaDeltaFVarIds_1247_ = lean_ctor_get(v___x_1245_, 2);
v_postponed_1248_ = lean_ctor_get(v___x_1245_, 3);
v_diag_1249_ = lean_ctor_get(v___x_1245_, 4);
v_isSharedCheck_1261_ = !lean_is_exclusive(v___x_1245_);
if (v_isSharedCheck_1261_ == 0)
{
lean_object* v_unused_1262_; 
v_unused_1262_ = lean_ctor_get(v___x_1245_, 1);
lean_dec(v_unused_1262_);
v___x_1251_ = v___x_1245_;
v_isShared_1252_ = v_isSharedCheck_1261_;
goto v_resetjp_1250_;
}
else
{
lean_inc(v_diag_1249_);
lean_inc(v_postponed_1248_);
lean_inc(v_zetaDeltaFVarIds_1247_);
lean_inc(v_mctx_1246_);
lean_dec(v___x_1245_);
v___x_1251_ = lean_box(0);
v_isShared_1252_ = v_isSharedCheck_1261_;
goto v_resetjp_1250_;
}
v_resetjp_1250_:
{
lean_object* v___x_1253_; lean_object* v___x_1255_; 
v___x_1253_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___closed__3);
if (v_isShared_1252_ == 0)
{
lean_ctor_set(v___x_1251_, 1, v___x_1253_);
v___x_1255_ = v___x_1251_;
goto v_reusejp_1254_;
}
else
{
lean_object* v_reuseFailAlloc_1260_; 
v_reuseFailAlloc_1260_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v_reuseFailAlloc_1260_, 0, v_mctx_1246_);
lean_ctor_set(v_reuseFailAlloc_1260_, 1, v___x_1253_);
lean_ctor_set(v_reuseFailAlloc_1260_, 2, v_zetaDeltaFVarIds_1247_);
lean_ctor_set(v_reuseFailAlloc_1260_, 3, v_postponed_1248_);
lean_ctor_set(v_reuseFailAlloc_1260_, 4, v_diag_1249_);
v___x_1255_ = v_reuseFailAlloc_1260_;
goto v_reusejp_1254_;
}
v_reusejp_1254_:
{
lean_object* v___x_1256_; size_t v___x_1257_; size_t v___x_1258_; 
v___x_1256_ = lean_st_ref_put(v___y_1218_, v___x_1255_);
v___x_1257_ = ((size_t)1ULL);
v___x_1258_ = lean_usize_add(v_i_1216_, v___x_1257_);
v_i_1216_ = v___x_1258_;
v_b_1217_ = v___x_1226_;
goto _start;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg___boxed(lean_object* v_as_1266_, lean_object* v_sz_1267_, lean_object* v_i_1268_, lean_object* v_b_1269_, lean_object* v___y_1270_, lean_object* v___y_1271_, lean_object* v___y_1272_){
_start:
{
size_t v_sz_boxed_1273_; size_t v_i_boxed_1274_; lean_object* v_res_1275_; 
v_sz_boxed_1273_ = lean_unbox_usize(v_sz_1267_);
lean_dec(v_sz_1267_);
v_i_boxed_1274_ = lean_unbox_usize(v_i_1268_);
lean_dec(v_i_1268_);
v_res_1275_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg(v_as_1266_, v_sz_boxed_1273_, v_i_boxed_1274_, v_b_1269_, v___y_1270_, v___y_1271_);
lean_dec(v___y_1271_);
lean_dec(v___y_1270_);
lean_dec_ref(v_as_1266_);
return v_res_1275_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2(lean_object* v_a_1276_, size_t v_sz_1277_, size_t v___x_1278_, lean_object* v___x_1279_, lean_object* v_val_1280_, lean_object* v___f_1281_, uint8_t v___x_1282_, lean_object* v___y_1283_, lean_object* v___y_1284_, lean_object* v___y_1285_, lean_object* v___y_1286_){
_start:
{
lean_object* v___x_1288_; 
v___x_1288_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg(v_a_1276_, v_sz_1277_, v___x_1278_, v___x_1279_, v___y_1284_, v___y_1286_);
if (lean_obj_tag(v___x_1288_) == 0)
{
lean_object* v___x_1289_; lean_object* v___x_1290_; 
lean_dec_ref_known(v___x_1288_, 1);
v___x_1289_ = l_Lean_ConstantInfo_type(v_val_1280_);
v___x_1290_ = l_Lean_Meta_forallTelescope___at___00Lean_Meta_Match_getMkMatcherInputInContext_spec__6___redArg(v___x_1289_, v___f_1281_, v___x_1282_, v___y_1283_, v___y_1284_, v___y_1285_, v___y_1286_);
return v___x_1290_;
}
else
{
lean_object* v_a_1291_; lean_object* v___x_1293_; uint8_t v_isShared_1294_; uint8_t v_isSharedCheck_1298_; 
lean_dec_ref(v___f_1281_);
v_a_1291_ = lean_ctor_get(v___x_1288_, 0);
v_isSharedCheck_1298_ = !lean_is_exclusive(v___x_1288_);
if (v_isSharedCheck_1298_ == 0)
{
v___x_1293_ = v___x_1288_;
v_isShared_1294_ = v_isSharedCheck_1298_;
goto v_resetjp_1292_;
}
else
{
lean_inc(v_a_1291_);
lean_dec(v___x_1288_);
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
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2___boxed(lean_object* v_a_1299_, lean_object* v_sz_1300_, lean_object* v___x_1301_, lean_object* v___x_1302_, lean_object* v_val_1303_, lean_object* v___f_1304_, lean_object* v___x_1305_, lean_object* v___y_1306_, lean_object* v___y_1307_, lean_object* v___y_1308_, lean_object* v___y_1309_, lean_object* v___y_1310_){
_start:
{
size_t v_sz_boxed_1311_; size_t v___x_9303__boxed_1312_; uint8_t v___x_9307__boxed_1313_; lean_object* v_res_1314_; 
v_sz_boxed_1311_ = lean_unbox_usize(v_sz_1300_);
lean_dec(v_sz_1300_);
v___x_9303__boxed_1312_ = lean_unbox_usize(v___x_1301_);
lean_dec(v___x_1301_);
v___x_9307__boxed_1313_ = lean_unbox(v___x_1305_);
v_res_1314_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2(v_a_1299_, v_sz_boxed_1311_, v___x_9303__boxed_1312_, v___x_1302_, v_val_1303_, v___f_1304_, v___x_9307__boxed_1313_, v___y_1306_, v___y_1307_, v___y_1308_, v___y_1309_);
lean_dec(v___y_1309_);
lean_dec_ref(v___y_1308_);
lean_dec(v___y_1307_);
lean_dec_ref(v___y_1306_);
lean_dec_ref(v_val_1303_);
lean_dec_ref(v_a_1299_);
return v_res_1314_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0(lean_object* v_target_1315_, lean_object* v___x_1316_, lean_object* v___x_1317_, uint8_t v___x_1318_, uint8_t v___x_1319_, lean_object* v_x_1320_, lean_object* v___y_1321_, lean_object* v___y_1322_, lean_object* v___y_1323_, lean_object* v___y_1324_){
_start:
{
lean_object* v___x_1326_; uint8_t v___x_1327_; 
v___x_1326_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__21));
v___x_1327_ = l_Lean_Expr_isAppOf(v_target_1315_, v___x_1326_);
if (v___x_1327_ == 0)
{
lean_object* v___x_1328_; uint8_t v___x_1329_; 
v___x_1328_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_coercionClasses___closed__23));
v___x_1329_ = l_Lean_Expr_isAppOf(v_target_1315_, v___x_1328_);
if (v___x_1329_ == 0)
{
lean_object* v___x_1330_; lean_object* v___x_1331_; uint8_t v___x_1332_; 
v___x_1330_ = lean_array_get_size(v___x_1316_);
v___x_1331_ = lean_nat_sub(v___x_1330_, v___x_1317_);
v___x_1332_ = lean_nat_dec_lt(v___x_1331_, v___x_1330_);
if (v___x_1332_ == 0)
{
lean_object* v___x_1333_; lean_object* v___x_1334_; 
lean_dec(v___x_1331_);
lean_dec_ref(v_x_1320_);
v___x_1333_ = lean_box(v___x_1329_);
v___x_1334_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1334_, 0, v___x_1333_);
return v___x_1334_;
}
else
{
lean_object* v___x_1335_; lean_object* v___x_1336_; 
v___x_1335_ = lean_array_fget_borrowed(v___x_1316_, v___x_1331_);
lean_dec(v___x_1331_);
lean_inc(v___x_1335_);
v___x_1336_ = l_Lean_Meta_coerceSimple_x3f(v_x_1320_, v___x_1335_, v___y_1321_, v___y_1322_, v___y_1323_, v___y_1324_);
if (lean_obj_tag(v___x_1336_) == 0)
{
lean_object* v_a_1337_; lean_object* v___x_1339_; uint8_t v_isShared_1340_; uint8_t v_isSharedCheck_1349_; 
v_a_1337_ = lean_ctor_get(v___x_1336_, 0);
v_isSharedCheck_1349_ = !lean_is_exclusive(v___x_1336_);
if (v_isSharedCheck_1349_ == 0)
{
v___x_1339_ = v___x_1336_;
v_isShared_1340_ = v_isSharedCheck_1349_;
goto v_resetjp_1338_;
}
else
{
lean_inc(v_a_1337_);
lean_dec(v___x_1336_);
v___x_1339_ = lean_box(0);
v_isShared_1340_ = v_isSharedCheck_1349_;
goto v_resetjp_1338_;
}
v_resetjp_1338_:
{
if (lean_obj_tag(v_a_1337_) == 1)
{
lean_object* v___x_1341_; lean_object* v___x_1343_; 
lean_dec_ref_known(v_a_1337_, 1);
v___x_1341_ = lean_box(v___x_1318_);
if (v_isShared_1340_ == 0)
{
lean_ctor_set(v___x_1339_, 0, v___x_1341_);
v___x_1343_ = v___x_1339_;
goto v_reusejp_1342_;
}
else
{
lean_object* v_reuseFailAlloc_1344_; 
v_reuseFailAlloc_1344_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1344_, 0, v___x_1341_);
v___x_1343_ = v_reuseFailAlloc_1344_;
goto v_reusejp_1342_;
}
v_reusejp_1342_:
{
return v___x_1343_;
}
}
else
{
lean_object* v___x_1345_; lean_object* v___x_1347_; 
lean_dec(v_a_1337_);
v___x_1345_ = lean_box(v___x_1329_);
if (v_isShared_1340_ == 0)
{
lean_ctor_set(v___x_1339_, 0, v___x_1345_);
v___x_1347_ = v___x_1339_;
goto v_reusejp_1346_;
}
else
{
lean_object* v_reuseFailAlloc_1348_; 
v_reuseFailAlloc_1348_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1348_, 0, v___x_1345_);
v___x_1347_ = v_reuseFailAlloc_1348_;
goto v_reusejp_1346_;
}
v_reusejp_1346_:
{
return v___x_1347_;
}
}
}
}
else
{
lean_object* v_a_1350_; lean_object* v___x_1352_; uint8_t v_isShared_1353_; uint8_t v_isSharedCheck_1357_; 
v_a_1350_ = lean_ctor_get(v___x_1336_, 0);
v_isSharedCheck_1357_ = !lean_is_exclusive(v___x_1336_);
if (v_isSharedCheck_1357_ == 0)
{
v___x_1352_ = v___x_1336_;
v_isShared_1353_ = v_isSharedCheck_1357_;
goto v_resetjp_1351_;
}
else
{
lean_inc(v_a_1350_);
lean_dec(v___x_1336_);
v___x_1352_ = lean_box(0);
v_isShared_1353_ = v_isSharedCheck_1357_;
goto v_resetjp_1351_;
}
v_resetjp_1351_:
{
lean_object* v___x_1355_; 
if (v_isShared_1353_ == 0)
{
v___x_1355_ = v___x_1352_;
goto v_reusejp_1354_;
}
else
{
lean_object* v_reuseFailAlloc_1356_; 
v_reuseFailAlloc_1356_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1356_, 0, v_a_1350_);
v___x_1355_ = v_reuseFailAlloc_1356_;
goto v_reusejp_1354_;
}
v_reusejp_1354_:
{
return v___x_1355_;
}
}
}
}
}
else
{
lean_object* v___x_1358_; 
v___x_1358_ = l_Lean_Meta_coerceToSort_x3f(v_x_1320_, v___y_1321_, v___y_1322_, v___y_1323_, v___y_1324_);
if (lean_obj_tag(v___x_1358_) == 0)
{
lean_object* v_a_1359_; lean_object* v___x_1361_; uint8_t v_isShared_1362_; uint8_t v_isSharedCheck_1371_; 
v_a_1359_ = lean_ctor_get(v___x_1358_, 0);
v_isSharedCheck_1371_ = !lean_is_exclusive(v___x_1358_);
if (v_isSharedCheck_1371_ == 0)
{
v___x_1361_ = v___x_1358_;
v_isShared_1362_ = v_isSharedCheck_1371_;
goto v_resetjp_1360_;
}
else
{
lean_inc(v_a_1359_);
lean_dec(v___x_1358_);
v___x_1361_ = lean_box(0);
v_isShared_1362_ = v_isSharedCheck_1371_;
goto v_resetjp_1360_;
}
v_resetjp_1360_:
{
if (lean_obj_tag(v_a_1359_) == 0)
{
lean_object* v___x_1363_; lean_object* v___x_1365_; 
v___x_1363_ = lean_box(v___x_1327_);
if (v_isShared_1362_ == 0)
{
lean_ctor_set(v___x_1361_, 0, v___x_1363_);
v___x_1365_ = v___x_1361_;
goto v_reusejp_1364_;
}
else
{
lean_object* v_reuseFailAlloc_1366_; 
v_reuseFailAlloc_1366_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1366_, 0, v___x_1363_);
v___x_1365_ = v_reuseFailAlloc_1366_;
goto v_reusejp_1364_;
}
v_reusejp_1364_:
{
return v___x_1365_;
}
}
else
{
lean_object* v___x_1367_; lean_object* v___x_1369_; 
lean_dec_ref_known(v_a_1359_, 1);
v___x_1367_ = lean_box(v___x_1329_);
if (v_isShared_1362_ == 0)
{
lean_ctor_set(v___x_1361_, 0, v___x_1367_);
v___x_1369_ = v___x_1361_;
goto v_reusejp_1368_;
}
else
{
lean_object* v_reuseFailAlloc_1370_; 
v_reuseFailAlloc_1370_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1370_, 0, v___x_1367_);
v___x_1369_ = v_reuseFailAlloc_1370_;
goto v_reusejp_1368_;
}
v_reusejp_1368_:
{
return v___x_1369_;
}
}
}
}
else
{
lean_object* v_a_1372_; lean_object* v___x_1374_; uint8_t v_isShared_1375_; uint8_t v_isSharedCheck_1379_; 
v_a_1372_ = lean_ctor_get(v___x_1358_, 0);
v_isSharedCheck_1379_ = !lean_is_exclusive(v___x_1358_);
if (v_isSharedCheck_1379_ == 0)
{
v___x_1374_ = v___x_1358_;
v_isShared_1375_ = v_isSharedCheck_1379_;
goto v_resetjp_1373_;
}
else
{
lean_inc(v_a_1372_);
lean_dec(v___x_1358_);
v___x_1374_ = lean_box(0);
v_isShared_1375_ = v_isSharedCheck_1379_;
goto v_resetjp_1373_;
}
v_resetjp_1373_:
{
lean_object* v___x_1377_; 
if (v_isShared_1375_ == 0)
{
v___x_1377_ = v___x_1374_;
goto v_reusejp_1376_;
}
else
{
lean_object* v_reuseFailAlloc_1378_; 
v_reuseFailAlloc_1378_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1378_, 0, v_a_1372_);
v___x_1377_ = v_reuseFailAlloc_1378_;
goto v_reusejp_1376_;
}
v_reusejp_1376_:
{
return v___x_1377_;
}
}
}
}
}
else
{
lean_object* v___x_1380_; 
v___x_1380_ = l_Lean_Meta_coerceToFunction_x3f(v_x_1320_, v___y_1321_, v___y_1322_, v___y_1323_, v___y_1324_);
if (lean_obj_tag(v___x_1380_) == 0)
{
lean_object* v_a_1381_; lean_object* v___x_1383_; uint8_t v_isShared_1384_; uint8_t v_isSharedCheck_1393_; 
v_a_1381_ = lean_ctor_get(v___x_1380_, 0);
v_isSharedCheck_1393_ = !lean_is_exclusive(v___x_1380_);
if (v_isSharedCheck_1393_ == 0)
{
v___x_1383_ = v___x_1380_;
v_isShared_1384_ = v_isSharedCheck_1393_;
goto v_resetjp_1382_;
}
else
{
lean_inc(v_a_1381_);
lean_dec(v___x_1380_);
v___x_1383_ = lean_box(0);
v_isShared_1384_ = v_isSharedCheck_1393_;
goto v_resetjp_1382_;
}
v_resetjp_1382_:
{
if (lean_obj_tag(v_a_1381_) == 0)
{
lean_object* v___x_1385_; lean_object* v___x_1387_; 
v___x_1385_ = lean_box(v___x_1319_);
if (v_isShared_1384_ == 0)
{
lean_ctor_set(v___x_1383_, 0, v___x_1385_);
v___x_1387_ = v___x_1383_;
goto v_reusejp_1386_;
}
else
{
lean_object* v_reuseFailAlloc_1388_; 
v_reuseFailAlloc_1388_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1388_, 0, v___x_1385_);
v___x_1387_ = v_reuseFailAlloc_1388_;
goto v_reusejp_1386_;
}
v_reusejp_1386_:
{
return v___x_1387_;
}
}
else
{
lean_object* v___x_1389_; lean_object* v___x_1391_; 
lean_dec_ref_known(v_a_1381_, 1);
v___x_1389_ = lean_box(v___x_1327_);
if (v_isShared_1384_ == 0)
{
lean_ctor_set(v___x_1383_, 0, v___x_1389_);
v___x_1391_ = v___x_1383_;
goto v_reusejp_1390_;
}
else
{
lean_object* v_reuseFailAlloc_1392_; 
v_reuseFailAlloc_1392_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1392_, 0, v___x_1389_);
v___x_1391_ = v_reuseFailAlloc_1392_;
goto v_reusejp_1390_;
}
v_reusejp_1390_:
{
return v___x_1391_;
}
}
}
}
else
{
lean_object* v_a_1394_; lean_object* v___x_1396_; uint8_t v_isShared_1397_; uint8_t v_isSharedCheck_1401_; 
v_a_1394_ = lean_ctor_get(v___x_1380_, 0);
v_isSharedCheck_1401_ = !lean_is_exclusive(v___x_1380_);
if (v_isSharedCheck_1401_ == 0)
{
v___x_1396_ = v___x_1380_;
v_isShared_1397_ = v_isSharedCheck_1401_;
goto v_resetjp_1395_;
}
else
{
lean_inc(v_a_1394_);
lean_dec(v___x_1380_);
v___x_1396_ = lean_box(0);
v_isShared_1397_ = v_isSharedCheck_1401_;
goto v_resetjp_1395_;
}
v_resetjp_1395_:
{
lean_object* v___x_1399_; 
if (v_isShared_1397_ == 0)
{
v___x_1399_ = v___x_1396_;
goto v_reusejp_1398_;
}
else
{
lean_object* v_reuseFailAlloc_1400_; 
v_reuseFailAlloc_1400_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1400_, 0, v_a_1394_);
v___x_1399_ = v_reuseFailAlloc_1400_;
goto v_reusejp_1398_;
}
v_reusejp_1398_:
{
return v___x_1399_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0___boxed(lean_object* v_target_1402_, lean_object* v___x_1403_, lean_object* v___x_1404_, lean_object* v___x_1405_, lean_object* v___x_1406_, lean_object* v_x_1407_, lean_object* v___y_1408_, lean_object* v___y_1409_, lean_object* v___y_1410_, lean_object* v___y_1411_, lean_object* v___y_1412_){
_start:
{
uint8_t v___x_9366__boxed_1413_; uint8_t v___x_9367__boxed_1414_; lean_object* v_res_1415_; 
v___x_9366__boxed_1413_ = lean_unbox(v___x_1405_);
v___x_9367__boxed_1414_ = lean_unbox(v___x_1406_);
v_res_1415_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0(v_target_1402_, v___x_1403_, v___x_1404_, v___x_9366__boxed_1413_, v___x_9367__boxed_1414_, v_x_1407_, v___y_1408_, v___y_1409_, v___y_1410_, v___y_1411_);
lean_dec(v___y_1411_);
lean_dec_ref(v___y_1410_);
lean_dec(v___y_1409_);
lean_dec_ref(v___y_1408_);
lean_dec(v___x_1404_);
lean_dec_ref(v___x_1403_);
lean_dec_ref(v_target_1402_);
return v_res_1415_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1(lean_object* v___x_1419_, uint8_t v___x_1420_, uint8_t v___x_1421_, lean_object* v_x_1422_, lean_object* v_target_1423_, lean_object* v___y_1424_, lean_object* v___y_1425_, lean_object* v___y_1426_, lean_object* v___y_1427_){
_start:
{
lean_object* v_dummy_1429_; lean_object* v_nargs_1430_; lean_object* v___x_1431_; lean_object* v___x_1432_; lean_object* v___x_1433_; lean_object* v___x_1434_; lean_object* v___x_1435_; uint8_t v___x_1436_; 
v_dummy_1429_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_firstTokens___lam__0___closed__0);
v_nargs_1430_ = l_Lean_Expr_getAppNumArgs(v_target_1423_);
lean_inc(v_nargs_1430_);
v___x_1431_ = lean_mk_array(v_nargs_1430_, v_dummy_1429_);
v___x_1432_ = lean_unsigned_to_nat(1u);
v___x_1433_ = lean_nat_sub(v_nargs_1430_, v___x_1432_);
lean_dec(v_nargs_1430_);
lean_inc_ref(v_target_1423_);
v___x_1434_ = l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(v_target_1423_, v___x_1431_, v___x_1433_);
v___x_1435_ = lean_array_get_size(v___x_1434_);
v___x_1436_ = lean_nat_dec_lt(v___x_1419_, v___x_1435_);
if (v___x_1436_ == 0)
{
lean_object* v___x_1437_; lean_object* v___x_1438_; 
lean_dec_ref(v___x_1434_);
lean_dec_ref(v_target_1423_);
v___x_1437_ = lean_box(v___x_1420_);
v___x_1438_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1438_, 0, v___x_1437_);
return v___x_1438_;
}
else
{
lean_object* v___x_1439_; lean_object* v___x_1440_; lean_object* v___f_1441_; lean_object* v___x_1442_; lean_object* v___x_1443_; lean_object* v___x_1444_; 
v___x_1439_ = lean_box(v___x_1421_);
v___x_1440_ = lean_box(v___x_1420_);
lean_inc_ref(v___x_1434_);
v___f_1441_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__0___boxed), 11, 5);
lean_closure_set(v___f_1441_, 0, v_target_1423_);
lean_closure_set(v___f_1441_, 1, v___x_1434_);
lean_closure_set(v___f_1441_, 2, v___x_1432_);
lean_closure_set(v___f_1441_, 3, v___x_1439_);
lean_closure_set(v___f_1441_, 4, v___x_1440_);
v___x_1442_ = lean_array_fget(v___x_1434_, v___x_1419_);
lean_dec_ref(v___x_1434_);
v___x_1443_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___closed__1));
v___x_1444_ = l_Lean_Meta_withLocalDeclD___at___00__private_Lean_Meta_Match_Match_0__Lean_Meta_Match_withEqs_go_spec__0___redArg(v___x_1443_, v___x_1442_, v___f_1441_, v___y_1424_, v___y_1425_, v___y_1426_, v___y_1427_);
return v___x_1444_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___boxed(lean_object* v___x_1445_, lean_object* v___x_1446_, lean_object* v___x_1447_, lean_object* v_x_1448_, lean_object* v_target_1449_, lean_object* v___y_1450_, lean_object* v___y_1451_, lean_object* v___y_1452_, lean_object* v___y_1453_, lean_object* v___y_1454_){
_start:
{
uint8_t v___x_9556__boxed_1455_; uint8_t v___x_9557__boxed_1456_; lean_object* v_res_1457_; 
v___x_9556__boxed_1455_ = lean_unbox(v___x_1446_);
v___x_9557__boxed_1456_ = lean_unbox(v___x_1447_);
v_res_1457_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1(v___x_1445_, v___x_9556__boxed_1455_, v___x_9557__boxed_1456_, v_x_1448_, v_target_1449_, v___y_1450_, v___y_1451_, v___y_1452_, v___y_1453_);
lean_dec(v___y_1453_);
lean_dec_ref(v___y_1452_);
lean_dec(v___y_1451_);
lean_dec_ref(v___y_1450_);
lean_dec_ref(v_x_1448_);
lean_dec(v___x_1445_);
return v_res_1457_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4(lean_object* v___x_1463_, lean_object* v___x_1464_, lean_object* v_a_1465_, lean_object* v_as_1466_, size_t v_sz_1467_, size_t v_i_1468_, lean_object* v_b_1469_, lean_object* v___y_1470_, lean_object* v___y_1471_, lean_object* v___y_1472_, lean_object* v___y_1473_){
_start:
{
lean_object* v_a_1476_; uint8_t v___x_1480_; 
v___x_1480_ = lean_usize_dec_lt(v_i_1468_, v_sz_1467_);
if (v___x_1480_ == 0)
{
lean_object* v___x_1481_; 
lean_dec_ref(v_a_1465_);
lean_dec_ref(v___x_1463_);
v___x_1481_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1481_, 0, v_b_1469_);
return v___x_1481_;
}
else
{
lean_object* v_a_1482_; lean_object* v_fst_1483_; lean_object* v___x_1484_; uint8_t v___x_1485_; lean_object* v___x_1486_; lean_object* v___x_1487_; lean_object* v___x_1488_; 
lean_dec_ref(v_b_1469_);
v_a_1482_ = lean_array_uget(v_as_1466_, v_i_1468_);
v_fst_1483_ = lean_ctor_get(v_a_1482_, 0);
v___x_1484_ = lean_unsigned_to_nat(0u);
v___x_1485_ = lean_nat_dec_eq(v___x_1464_, v___x_1484_);
v___x_1486_ = lean_box(0);
v___x_1487_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___closed__0));
lean_inc(v_fst_1483_);
lean_inc_ref(v___x_1463_);
v___x_1488_ = l_Lean_Environment_find_x3f(v___x_1463_, v_fst_1483_, v___x_1485_);
if (lean_obj_tag(v___x_1488_) == 1)
{
lean_object* v_val_1489_; lean_object* v___x_1491_; uint8_t v_isShared_1492_; uint8_t v_isSharedCheck_1535_; 
v_val_1489_ = lean_ctor_get(v___x_1488_, 0);
v_isSharedCheck_1535_ = !lean_is_exclusive(v___x_1488_);
if (v_isSharedCheck_1535_ == 0)
{
v___x_1491_ = v___x_1488_;
v_isShared_1492_ = v_isSharedCheck_1535_;
goto v_resetjp_1490_;
}
else
{
lean_inc(v_val_1489_);
lean_dec(v___x_1488_);
v___x_1491_ = lean_box(0);
v_isShared_1492_ = v_isSharedCheck_1535_;
goto v_resetjp_1490_;
}
v_resetjp_1490_:
{
lean_object* v___x_1493_; lean_object* v___x_1494_; lean_object* v___f_1495_; size_t v_sz_1496_; lean_object* v___x_1497_; lean_object* v___x_1498_; lean_object* v___x_1499_; lean_object* v___f_1500_; lean_object* v___x_1501_; lean_object* v_env_1502_; lean_object* v___x_1503_; lean_object* v___x_1504_; 
v___x_1493_ = lean_box(v___x_1485_);
v___x_1494_ = lean_box(v___x_1480_);
v___f_1495_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__1___boxed), 10, 3);
lean_closure_set(v___f_1495_, 0, v___x_1484_);
lean_closure_set(v___f_1495_, 1, v___x_1493_);
lean_closure_set(v___f_1495_, 2, v___x_1494_);
v_sz_1496_ = lean_array_size(v_a_1465_);
v___x_1497_ = lean_box_usize(v_sz_1496_);
v___x_1498_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed__const__1));
v___x_1499_ = lean_box(v___x_1485_);
lean_inc_ref(v_a_1465_);
v___f_1500_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___lam__2___boxed), 12, 7);
lean_closure_set(v___f_1500_, 0, v_a_1465_);
lean_closure_set(v___f_1500_, 1, v___x_1497_);
lean_closure_set(v___f_1500_, 2, v___x_1498_);
lean_closure_set(v___f_1500_, 3, v___x_1486_);
lean_closure_set(v___f_1500_, 4, v_val_1489_);
lean_closure_set(v___f_1500_, 5, v___f_1495_);
lean_closure_set(v___f_1500_, 6, v___x_1499_);
v___x_1501_ = lean_st_ref_get(v___y_1473_);
v_env_1502_ = lean_ctor_get(v___x_1501_, 0);
lean_inc_ref(v_env_1502_);
lean_dec(v___x_1501_);
v___x_1503_ = l_Lean_Environment_unlockAsync(v_env_1502_);
v___x_1504_ = lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg(v___x_1503_, v___f_1500_, v___y_1470_, v___y_1471_, v___y_1472_, v___y_1473_);
if (lean_obj_tag(v___x_1504_) == 0)
{
lean_object* v_a_1505_; lean_object* v___x_1507_; uint8_t v_isShared_1508_; uint8_t v_isSharedCheck_1526_; 
v_a_1505_ = lean_ctor_get(v___x_1504_, 0);
v_isSharedCheck_1526_ = !lean_is_exclusive(v___x_1504_);
if (v_isSharedCheck_1526_ == 0)
{
v___x_1507_ = v___x_1504_;
v_isShared_1508_ = v_isSharedCheck_1526_;
goto v_resetjp_1506_;
}
else
{
lean_inc(v_a_1505_);
lean_dec(v___x_1504_);
v___x_1507_ = lean_box(0);
v_isShared_1508_ = v_isSharedCheck_1526_;
goto v_resetjp_1506_;
}
v_resetjp_1506_:
{
uint8_t v___x_1509_; 
v___x_1509_ = lean_unbox(v_a_1505_);
lean_dec(v_a_1505_);
if (v___x_1509_ == 0)
{
lean_del_object(v___x_1507_);
lean_del_object(v___x_1491_);
lean_dec(v_a_1482_);
v_a_1476_ = v___x_1487_;
goto v___jp_1475_;
}
else
{
lean_object* v___x_1511_; 
lean_dec_ref(v_a_1465_);
lean_dec_ref(v___x_1463_);
lean_inc(v_a_1482_);
if (v_isShared_1492_ == 0)
{
lean_ctor_set(v___x_1491_, 0, v_a_1482_);
v___x_1511_ = v___x_1491_;
goto v_reusejp_1510_;
}
else
{
lean_object* v_reuseFailAlloc_1525_; 
v_reuseFailAlloc_1525_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1525_, 0, v_a_1482_);
v___x_1511_ = v_reuseFailAlloc_1525_;
goto v_reusejp_1510_;
}
v_reusejp_1510_:
{
lean_object* v___x_1513_; uint8_t v_isShared_1514_; uint8_t v_isSharedCheck_1522_; 
v_isSharedCheck_1522_ = !lean_is_exclusive(v_a_1482_);
if (v_isSharedCheck_1522_ == 0)
{
lean_object* v_unused_1523_; lean_object* v_unused_1524_; 
v_unused_1523_ = lean_ctor_get(v_a_1482_, 1);
lean_dec(v_unused_1523_);
v_unused_1524_ = lean_ctor_get(v_a_1482_, 0);
lean_dec(v_unused_1524_);
v___x_1513_ = v_a_1482_;
v_isShared_1514_ = v_isSharedCheck_1522_;
goto v_resetjp_1512_;
}
else
{
lean_dec(v_a_1482_);
v___x_1513_ = lean_box(0);
v_isShared_1514_ = v_isSharedCheck_1522_;
goto v_resetjp_1512_;
}
v_resetjp_1512_:
{
lean_object* v___x_1515_; lean_object* v___x_1517_; 
v___x_1515_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1515_, 0, v___x_1511_);
if (v_isShared_1514_ == 0)
{
lean_ctor_set(v___x_1513_, 1, v___x_1486_);
lean_ctor_set(v___x_1513_, 0, v___x_1515_);
v___x_1517_ = v___x_1513_;
goto v_reusejp_1516_;
}
else
{
lean_object* v_reuseFailAlloc_1521_; 
v_reuseFailAlloc_1521_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1521_, 0, v___x_1515_);
lean_ctor_set(v_reuseFailAlloc_1521_, 1, v___x_1486_);
v___x_1517_ = v_reuseFailAlloc_1521_;
goto v_reusejp_1516_;
}
v_reusejp_1516_:
{
lean_object* v___x_1519_; 
if (v_isShared_1508_ == 0)
{
lean_ctor_set(v___x_1507_, 0, v___x_1517_);
v___x_1519_ = v___x_1507_;
goto v_reusejp_1518_;
}
else
{
lean_object* v_reuseFailAlloc_1520_; 
v_reuseFailAlloc_1520_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1520_, 0, v___x_1517_);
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
}
}
}
else
{
lean_object* v_a_1527_; lean_object* v___x_1529_; uint8_t v_isShared_1530_; uint8_t v_isSharedCheck_1534_; 
lean_del_object(v___x_1491_);
lean_dec(v_a_1482_);
lean_dec_ref(v_a_1465_);
lean_dec_ref(v___x_1463_);
v_a_1527_ = lean_ctor_get(v___x_1504_, 0);
v_isSharedCheck_1534_ = !lean_is_exclusive(v___x_1504_);
if (v_isSharedCheck_1534_ == 0)
{
v___x_1529_ = v___x_1504_;
v_isShared_1530_ = v_isSharedCheck_1534_;
goto v_resetjp_1528_;
}
else
{
lean_inc(v_a_1527_);
lean_dec(v___x_1504_);
v___x_1529_ = lean_box(0);
v_isShared_1530_ = v_isSharedCheck_1534_;
goto v_resetjp_1528_;
}
v_resetjp_1528_:
{
lean_object* v___x_1532_; 
if (v_isShared_1530_ == 0)
{
v___x_1532_ = v___x_1529_;
goto v_reusejp_1531_;
}
else
{
lean_object* v_reuseFailAlloc_1533_; 
v_reuseFailAlloc_1533_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1533_, 0, v_a_1527_);
v___x_1532_ = v_reuseFailAlloc_1533_;
goto v_reusejp_1531_;
}
v_reusejp_1531_:
{
return v___x_1532_;
}
}
}
}
}
else
{
lean_dec(v___x_1488_);
lean_dec(v_a_1482_);
v_a_1476_ = v___x_1487_;
goto v___jp_1475_;
}
}
v___jp_1475_:
{
size_t v___x_1477_; size_t v___x_1478_; 
v___x_1477_ = ((size_t)1ULL);
v___x_1478_ = lean_usize_add(v_i_1468_, v___x_1477_);
lean_inc_ref(v_a_1476_);
v_i_1468_ = v___x_1478_;
v_b_1469_ = v_a_1476_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___boxed(lean_object* v___x_1536_, lean_object* v___x_1537_, lean_object* v_a_1538_, lean_object* v_as_1539_, lean_object* v_sz_1540_, lean_object* v_i_1541_, lean_object* v_b_1542_, lean_object* v___y_1543_, lean_object* v___y_1544_, lean_object* v___y_1545_, lean_object* v___y_1546_, lean_object* v___y_1547_){
_start:
{
size_t v_sz_boxed_1548_; size_t v_i_boxed_1549_; lean_object* v_res_1550_; 
v_sz_boxed_1548_ = lean_unbox_usize(v_sz_1540_);
lean_dec(v_sz_1540_);
v_i_boxed_1549_ = lean_unbox_usize(v_i_1541_);
lean_dec(v_i_1541_);
v_res_1550_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4(v___x_1536_, v___x_1537_, v_a_1538_, v_as_1539_, v_sz_boxed_1548_, v_i_boxed_1549_, v_b_1542_, v___y_1543_, v___y_1544_, v___y_1545_, v___y_1546_);
lean_dec(v___y_1546_);
lean_dec_ref(v___y_1545_);
lean_dec(v___y_1544_);
lean_dec_ref(v___y_1543_);
lean_dec_ref(v_as_1539_);
lean_dec(v___x_1537_);
return v_res_1550_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion(lean_object* v_r_1551_, lean_object* v_modules_1552_, lean_object* v_a_1553_, lean_object* v_a_1554_, lean_object* v_a_1555_, lean_object* v_a_1556_){
_start:
{
lean_object* v___x_1558_; lean_object* v___x_1559_; lean_object* v_env_1560_; lean_object* v___x_1561_; lean_object* v_ext_1562_; lean_object* v_toEnvExtension_1563_; lean_object* v_asyncMode_1564_; lean_object* v___x_1565_; lean_object* v_instanceNames_1566_; lean_object* v___x_1567_; lean_object* v___x_1568_; lean_object* v___x_1569_; lean_object* v___x_1570_; lean_object* v_a_1571_; lean_object* v___x_1573_; uint8_t v_isShared_1574_; uint8_t v_isSharedCheck_1607_; 
v___x_1558_ = l_Lean_Meta_instInhabitedInstances_default;
v___x_1559_ = lean_st_ref_get(v_a_1556_);
v_env_1560_ = lean_ctor_get(v___x_1559_, 0);
lean_inc_ref_n(v_env_1560_, 3);
lean_dec(v___x_1559_);
v___x_1561_ = l_Lean_Meta_instanceExtension;
v_ext_1562_ = lean_ctor_get(v___x_1561_, 1);
v_toEnvExtension_1563_ = lean_ctor_get(v_ext_1562_, 0);
v_asyncMode_1564_ = lean_ctor_get(v_toEnvExtension_1563_, 2);
v___x_1565_ = l_Lean_ScopedEnvExtension_getState___redArg(v___x_1558_, v___x_1561_, v_env_1560_, v_asyncMode_1564_);
v_instanceNames_1566_ = lean_ctor_get(v___x_1565_, 1);
lean_inc_ref(v_instanceNames_1566_);
lean_dec(v___x_1565_);
v___x_1567_ = lean_unsigned_to_nat(0u);
v___x_1568_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsers_spec__0___closed__0));
v___x_1569_ = l_Lean_PersistentHashMap_toList___at___00Lean_Compiler_LCNF_toLCNFType_spec__2___redArg(v_instanceNames_1566_);
lean_dec_ref(v_instanceNames_1566_);
v___x_1570_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg(v_env_1560_, v_modules_1552_, v_r_1551_, v___x_1569_, v___x_1568_);
lean_dec(v___x_1569_);
v_a_1571_ = lean_ctor_get(v___x_1570_, 0);
v_isSharedCheck_1607_ = !lean_is_exclusive(v___x_1570_);
if (v_isSharedCheck_1607_ == 0)
{
v___x_1573_ = v___x_1570_;
v_isShared_1574_ = v_isSharedCheck_1607_;
goto v_resetjp_1572_;
}
else
{
lean_inc(v_a_1571_);
lean_dec(v___x_1570_);
v___x_1573_ = lean_box(0);
v_isShared_1574_ = v_isSharedCheck_1607_;
goto v_resetjp_1572_;
}
v_resetjp_1572_:
{
lean_object* v___x_1575_; uint8_t v___x_1576_; 
v___x_1575_ = lean_array_get_size(v_a_1571_);
v___x_1576_ = lean_nat_dec_eq(v___x_1575_, v___x_1567_);
if (v___x_1576_ == 0)
{
lean_object* v___x_1577_; lean_object* v___x_1578_; size_t v_sz_1579_; size_t v___x_1580_; lean_object* v___x_1581_; 
lean_del_object(v___x_1573_);
v___x_1577_ = lean_box(0);
v___x_1578_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4___closed__0));
v_sz_1579_ = lean_array_size(v_a_1571_);
v___x_1580_ = ((size_t)0ULL);
lean_inc(v_a_1571_);
v___x_1581_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__4(v_env_1560_, v___x_1575_, v_a_1571_, v_a_1571_, v_sz_1579_, v___x_1580_, v___x_1578_, v_a_1553_, v_a_1554_, v_a_1555_, v_a_1556_);
lean_dec(v_a_1571_);
if (lean_obj_tag(v___x_1581_) == 0)
{
lean_object* v_a_1582_; lean_object* v___x_1584_; uint8_t v_isShared_1585_; uint8_t v_isSharedCheck_1594_; 
v_a_1582_ = lean_ctor_get(v___x_1581_, 0);
v_isSharedCheck_1594_ = !lean_is_exclusive(v___x_1581_);
if (v_isSharedCheck_1594_ == 0)
{
v___x_1584_ = v___x_1581_;
v_isShared_1585_ = v_isSharedCheck_1594_;
goto v_resetjp_1583_;
}
else
{
lean_inc(v_a_1582_);
lean_dec(v___x_1581_);
v___x_1584_ = lean_box(0);
v_isShared_1585_ = v_isSharedCheck_1594_;
goto v_resetjp_1583_;
}
v_resetjp_1583_:
{
lean_object* v_fst_1586_; 
v_fst_1586_ = lean_ctor_get(v_a_1582_, 0);
lean_inc(v_fst_1586_);
lean_dec(v_a_1582_);
if (lean_obj_tag(v_fst_1586_) == 0)
{
lean_object* v___x_1588_; 
if (v_isShared_1585_ == 0)
{
lean_ctor_set(v___x_1584_, 0, v___x_1577_);
v___x_1588_ = v___x_1584_;
goto v_reusejp_1587_;
}
else
{
lean_object* v_reuseFailAlloc_1589_; 
v_reuseFailAlloc_1589_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1589_, 0, v___x_1577_);
v___x_1588_ = v_reuseFailAlloc_1589_;
goto v_reusejp_1587_;
}
v_reusejp_1587_:
{
return v___x_1588_;
}
}
else
{
lean_object* v_val_1590_; lean_object* v___x_1592_; 
v_val_1590_ = lean_ctor_get(v_fst_1586_, 0);
lean_inc(v_val_1590_);
lean_dec_ref_known(v_fst_1586_, 1);
if (v_isShared_1585_ == 0)
{
lean_ctor_set(v___x_1584_, 0, v_val_1590_);
v___x_1592_ = v___x_1584_;
goto v_reusejp_1591_;
}
else
{
lean_object* v_reuseFailAlloc_1593_; 
v_reuseFailAlloc_1593_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1593_, 0, v_val_1590_);
v___x_1592_ = v_reuseFailAlloc_1593_;
goto v_reusejp_1591_;
}
v_reusejp_1591_:
{
return v___x_1592_;
}
}
}
}
else
{
lean_object* v_a_1595_; lean_object* v___x_1597_; uint8_t v_isShared_1598_; uint8_t v_isSharedCheck_1602_; 
v_a_1595_ = lean_ctor_get(v___x_1581_, 0);
v_isSharedCheck_1602_ = !lean_is_exclusive(v___x_1581_);
if (v_isSharedCheck_1602_ == 0)
{
v___x_1597_ = v___x_1581_;
v_isShared_1598_ = v_isSharedCheck_1602_;
goto v_resetjp_1596_;
}
else
{
lean_inc(v_a_1595_);
lean_dec(v___x_1581_);
v___x_1597_ = lean_box(0);
v_isShared_1598_ = v_isSharedCheck_1602_;
goto v_resetjp_1596_;
}
v_resetjp_1596_:
{
lean_object* v___x_1600_; 
if (v_isShared_1598_ == 0)
{
v___x_1600_ = v___x_1597_;
goto v_reusejp_1599_;
}
else
{
lean_object* v_reuseFailAlloc_1601_; 
v_reuseFailAlloc_1601_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1601_, 0, v_a_1595_);
v___x_1600_ = v_reuseFailAlloc_1601_;
goto v_reusejp_1599_;
}
v_reusejp_1599_:
{
return v___x_1600_;
}
}
}
}
else
{
lean_object* v___x_1603_; lean_object* v___x_1605_; 
lean_dec(v_a_1571_);
lean_dec_ref(v_env_1560_);
v___x_1603_ = lean_box(0);
if (v_isShared_1574_ == 0)
{
lean_ctor_set(v___x_1573_, 0, v___x_1603_);
v___x_1605_ = v___x_1573_;
goto v_reusejp_1604_;
}
else
{
lean_object* v_reuseFailAlloc_1606_; 
v_reuseFailAlloc_1606_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1606_, 0, v___x_1603_);
v___x_1605_ = v_reuseFailAlloc_1606_;
goto v_reusejp_1604_;
}
v_reusejp_1604_:
{
return v___x_1605_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion___boxed(lean_object* v_r_1608_, lean_object* v_modules_1609_, lean_object* v_a_1610_, lean_object* v_a_1611_, lean_object* v_a_1612_, lean_object* v_a_1613_, lean_object* v_a_1614_){
_start:
{
lean_object* v_res_1615_; 
v_res_1615_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion(v_r_1608_, v_modules_1609_, v_a_1610_, v_a_1611_, v_a_1612_, v_a_1613_);
lean_dec(v_a_1613_);
lean_dec_ref(v_a_1612_);
lean_dec(v_a_1611_);
lean_dec_ref(v_a_1610_);
lean_dec_ref(v_modules_1609_);
return v_res_1615_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1(lean_object* v___x_1616_, lean_object* v_modules_1617_, lean_object* v_r_1618_, lean_object* v_as_1619_, lean_object* v_as_x27_1620_, lean_object* v_b_1621_, lean_object* v_a_1622_, lean_object* v___y_1623_, lean_object* v___y_1624_, lean_object* v___y_1625_, lean_object* v___y_1626_){
_start:
{
lean_object* v___x_1628_; 
v___x_1628_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___redArg(v___x_1616_, v_modules_1617_, v_r_1618_, v_as_x27_1620_, v_b_1621_);
return v___x_1628_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1___boxed(lean_object* v___x_1629_, lean_object* v_modules_1630_, lean_object* v_r_1631_, lean_object* v_as_1632_, lean_object* v_as_x27_1633_, lean_object* v_b_1634_, lean_object* v_a_1635_, lean_object* v___y_1636_, lean_object* v___y_1637_, lean_object* v___y_1638_, lean_object* v___y_1639_, lean_object* v___y_1640_){
_start:
{
lean_object* v_res_1641_; 
v_res_1641_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_Check_Reading_coercion_spec__1(v___x_1629_, v_modules_1630_, v_r_1631_, v_as_1632_, v_as_x27_1633_, v_b_1634_, v_a_1635_, v___y_1636_, v___y_1637_, v___y_1638_, v___y_1639_);
lean_dec(v___y_1639_);
lean_dec_ref(v___y_1638_);
lean_dec(v___y_1637_);
lean_dec_ref(v___y_1636_);
lean_dec(v_as_x27_1633_);
lean_dec(v_as_1632_);
lean_dec_ref(v_modules_1630_);
return v_res_1641_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2(lean_object* v_as_1642_, size_t v_sz_1643_, size_t v_i_1644_, lean_object* v_b_1645_, lean_object* v___y_1646_, lean_object* v___y_1647_, lean_object* v___y_1648_, lean_object* v___y_1649_){
_start:
{
lean_object* v___x_1651_; 
v___x_1651_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___redArg(v_as_1642_, v_sz_1643_, v_i_1644_, v_b_1645_, v___y_1647_, v___y_1649_);
return v___x_1651_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2___boxed(lean_object* v_as_1652_, lean_object* v_sz_1653_, lean_object* v_i_1654_, lean_object* v_b_1655_, lean_object* v___y_1656_, lean_object* v___y_1657_, lean_object* v___y_1658_, lean_object* v___y_1659_, lean_object* v___y_1660_){
_start:
{
size_t v_sz_boxed_1661_; size_t v_i_boxed_1662_; lean_object* v_res_1663_; 
v_sz_boxed_1661_ = lean_unbox_usize(v_sz_1653_);
lean_dec(v_sz_1653_);
v_i_boxed_1662_ = lean_unbox_usize(v_i_1654_);
lean_dec(v_i_1654_);
v_res_1663_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_coercion_spec__2(v_as_1652_, v_sz_boxed_1661_, v_i_boxed_1662_, v_b_1655_, v___y_1656_, v___y_1657_, v___y_1658_, v___y_1659_);
lean_dec(v___y_1659_);
lean_dec_ref(v___y_1658_);
lean_dec(v___y_1657_);
lean_dec_ref(v___y_1656_);
lean_dec_ref(v_as_1652_);
return v_res_1663_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3(lean_object* v_00_u03b1_1664_, lean_object* v_env_1665_, lean_object* v_x_1666_, lean_object* v___y_1667_, lean_object* v___y_1668_, lean_object* v___y_1669_, lean_object* v___y_1670_){
_start:
{
lean_object* v___x_1672_; 
v___x_1672_ = lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___redArg(v_env_1665_, v_x_1666_, v___y_1667_, v___y_1668_, v___y_1669_, v___y_1670_);
return v___x_1672_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3___boxed(lean_object* v_00_u03b1_1673_, lean_object* v_env_1674_, lean_object* v_x_1675_, lean_object* v___y_1676_, lean_object* v___y_1677_, lean_object* v___y_1678_, lean_object* v___y_1679_, lean_object* v___y_1680_){
_start:
{
lean_object* v_res_1681_; 
v_res_1681_ = lp_leanfran_x2dcpp_Lean_withEnv___at___00Leanfran_Check_Reading_coercion_spec__3(v_00_u03b1_1673_, v_env_1674_, v_x_1675_, v___y_1676_, v___y_1677_, v___y_1678_, v___y_1679_);
lean_dec(v___y_1679_);
lean_dec_ref(v___y_1678_);
lean_dec(v___y_1677_);
lean_dec_ref(v___y_1676_);
return v_res_1681_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0(size_t v_sz_1682_, size_t v_i_1683_, lean_object* v_bs_1684_){
_start:
{
uint8_t v___x_1685_; 
v___x_1685_ = lean_usize_dec_lt(v_i_1683_, v_sz_1682_);
if (v___x_1685_ == 0)
{
return v_bs_1684_;
}
else
{
lean_object* v_v_1686_; lean_object* v_module_1687_; lean_object* v___x_1688_; lean_object* v_bs_x27_1689_; size_t v___x_1690_; size_t v___x_1691_; lean_object* v___x_1692_; 
v_v_1686_ = lean_array_uget_borrowed(v_bs_1684_, v_i_1683_);
v_module_1687_ = lean_ctor_get(v_v_1686_, 0);
lean_inc(v_module_1687_);
v___x_1688_ = lean_unsigned_to_nat(0u);
v_bs_x27_1689_ = lean_array_uset(v_bs_1684_, v_i_1683_, v___x_1688_);
v___x_1690_ = ((size_t)1ULL);
v___x_1691_ = lean_usize_add(v_i_1683_, v___x_1690_);
v___x_1692_ = lean_array_uset(v_bs_x27_1689_, v_i_1683_, v_module_1687_);
v_i_1683_ = v___x_1691_;
v_bs_1684_ = v___x_1692_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0___boxed(lean_object* v_sz_1694_, lean_object* v_i_1695_, lean_object* v_bs_1696_){
_start:
{
size_t v_sz_boxed_1697_; size_t v_i_boxed_1698_; lean_object* v_res_1699_; 
v_sz_boxed_1697_ = lean_unbox_usize(v_sz_1694_);
lean_dec(v_sz_1694_);
v_i_boxed_1698_ = lean_unbox_usize(v_i_1695_);
lean_dec(v_i_1695_);
v_res_1699_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0(v_sz_boxed_1697_, v_i_boxed_1698_, v_bs_1696_);
return v_res_1699_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg(lean_object* v_env_1700_, lean_object* v_a_1701_){
_start:
{
lean_object* v_snd_1702_; lean_object* v_fst_1703_; lean_object* v___x_1705_; uint8_t v_isShared_1706_; uint8_t v_isSharedCheck_1763_; 
v_snd_1702_ = lean_ctor_get(v_a_1701_, 1);
v_fst_1703_ = lean_ctor_get(v_a_1701_, 0);
v_isSharedCheck_1763_ = !lean_is_exclusive(v_a_1701_);
if (v_isSharedCheck_1763_ == 0)
{
v___x_1705_ = v_a_1701_;
v_isShared_1706_ = v_isSharedCheck_1763_;
goto v_resetjp_1704_;
}
else
{
lean_inc(v_snd_1702_);
lean_inc(v_fst_1703_);
lean_dec(v_a_1701_);
v___x_1705_ = lean_box(0);
v_isShared_1706_ = v_isSharedCheck_1763_;
goto v_resetjp_1704_;
}
v_resetjp_1704_:
{
if (lean_obj_tag(v_fst_1703_) == 1)
{
lean_object* v_fst_1707_; lean_object* v_snd_1708_; lean_object* v___x_1710_; uint8_t v_isShared_1711_; uint8_t v_isSharedCheck_1750_; 
v_fst_1707_ = lean_ctor_get(v_snd_1702_, 0);
v_snd_1708_ = lean_ctor_get(v_snd_1702_, 1);
v_isSharedCheck_1750_ = !lean_is_exclusive(v_snd_1702_);
if (v_isSharedCheck_1750_ == 0)
{
v___x_1710_ = v_snd_1702_;
v_isShared_1711_ = v_isSharedCheck_1750_;
goto v_resetjp_1709_;
}
else
{
lean_inc(v_snd_1708_);
lean_inc(v_fst_1707_);
lean_dec(v_snd_1702_);
v___x_1710_ = lean_box(0);
v_isShared_1711_ = v_isSharedCheck_1750_;
goto v_resetjp_1709_;
}
v_resetjp_1709_:
{
lean_object* v_head_1712_; lean_object* v_tail_1713_; uint8_t v___x_1714_; 
v_head_1712_ = lean_ctor_get(v_fst_1703_, 0);
lean_inc(v_head_1712_);
v_tail_1713_ = lean_ctor_get(v_fst_1703_, 1);
lean_inc(v_tail_1713_);
lean_dec_ref_known(v_fst_1703_, 2);
v___x_1714_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_head_1712_, v_fst_1707_);
if (v___x_1714_ == 0)
{
lean_object* v___x_1715_; lean_object* v___x_1716_; 
lean_inc(v_head_1712_);
v___x_1715_ = l_Lean_NameSet_insert(v_fst_1707_, v_head_1712_);
v___x_1716_ = l_Lean_Environment_getModuleIdx_x3f(v_env_1700_, v_head_1712_);
if (lean_obj_tag(v___x_1716_) == 1)
{
lean_object* v_val_1717_; lean_object* v___x_1718_; lean_object* v_moduleData_1719_; lean_object* v___x_1720_; lean_object* v___x_1721_; lean_object* v_imports_1722_; lean_object* v___x_1723_; size_t v_sz_1724_; size_t v___x_1725_; lean_object* v___x_1726_; lean_object* v___x_1727_; lean_object* v___x_1728_; lean_object* v___x_1730_; 
v_val_1717_ = lean_ctor_get(v___x_1716_, 0);
lean_inc(v_val_1717_);
lean_dec_ref_known(v___x_1716_, 1);
v___x_1718_ = l_Lean_Environment_header(v_env_1700_);
v_moduleData_1719_ = lean_ctor_get(v___x_1718_, 6);
lean_inc_ref(v_moduleData_1719_);
lean_dec_ref(v___x_1718_);
v___x_1720_ = l_Lean_instInhabitedModuleData_default;
v___x_1721_ = lean_array_get(v___x_1720_, v_moduleData_1719_, v_val_1717_);
lean_dec(v_val_1717_);
lean_dec_ref(v_moduleData_1719_);
v_imports_1722_ = lean_ctor_get(v___x_1721_, 0);
lean_inc_ref(v_imports_1722_);
lean_dec(v___x_1721_);
v___x_1723_ = lean_array_push(v_snd_1708_, v_head_1712_);
v_sz_1724_ = lean_array_size(v_imports_1722_);
v___x_1725_ = ((size_t)0ULL);
v___x_1726_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__0(v_sz_1724_, v___x_1725_, v_imports_1722_);
v___x_1727_ = lean_array_to_list(v___x_1726_);
v___x_1728_ = l_List_appendTR___redArg(v___x_1727_, v_tail_1713_);
if (v_isShared_1711_ == 0)
{
lean_ctor_set(v___x_1710_, 1, v___x_1723_);
lean_ctor_set(v___x_1710_, 0, v___x_1715_);
v___x_1730_ = v___x_1710_;
goto v_reusejp_1729_;
}
else
{
lean_object* v_reuseFailAlloc_1735_; 
v_reuseFailAlloc_1735_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1735_, 0, v___x_1715_);
lean_ctor_set(v_reuseFailAlloc_1735_, 1, v___x_1723_);
v___x_1730_ = v_reuseFailAlloc_1735_;
goto v_reusejp_1729_;
}
v_reusejp_1729_:
{
lean_object* v___x_1732_; 
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 1, v___x_1730_);
lean_ctor_set(v___x_1705_, 0, v___x_1728_);
v___x_1732_ = v___x_1705_;
goto v_reusejp_1731_;
}
else
{
lean_object* v_reuseFailAlloc_1734_; 
v_reuseFailAlloc_1734_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1734_, 0, v___x_1728_);
lean_ctor_set(v_reuseFailAlloc_1734_, 1, v___x_1730_);
v___x_1732_ = v_reuseFailAlloc_1734_;
goto v_reusejp_1731_;
}
v_reusejp_1731_:
{
v_a_1701_ = v___x_1732_;
goto _start;
}
}
}
else
{
lean_object* v___x_1737_; 
lean_dec(v___x_1716_);
lean_dec(v_head_1712_);
if (v_isShared_1711_ == 0)
{
lean_ctor_set(v___x_1710_, 0, v___x_1715_);
v___x_1737_ = v___x_1710_;
goto v_reusejp_1736_;
}
else
{
lean_object* v_reuseFailAlloc_1742_; 
v_reuseFailAlloc_1742_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1742_, 0, v___x_1715_);
lean_ctor_set(v_reuseFailAlloc_1742_, 1, v_snd_1708_);
v___x_1737_ = v_reuseFailAlloc_1742_;
goto v_reusejp_1736_;
}
v_reusejp_1736_:
{
lean_object* v___x_1739_; 
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 1, v___x_1737_);
lean_ctor_set(v___x_1705_, 0, v_tail_1713_);
v___x_1739_ = v___x_1705_;
goto v_reusejp_1738_;
}
else
{
lean_object* v_reuseFailAlloc_1741_; 
v_reuseFailAlloc_1741_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1741_, 0, v_tail_1713_);
lean_ctor_set(v_reuseFailAlloc_1741_, 1, v___x_1737_);
v___x_1739_ = v_reuseFailAlloc_1741_;
goto v_reusejp_1738_;
}
v_reusejp_1738_:
{
v_a_1701_ = v___x_1739_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_1744_; 
lean_dec(v_head_1712_);
if (v_isShared_1711_ == 0)
{
v___x_1744_ = v___x_1710_;
goto v_reusejp_1743_;
}
else
{
lean_object* v_reuseFailAlloc_1749_; 
v_reuseFailAlloc_1749_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1749_, 0, v_fst_1707_);
lean_ctor_set(v_reuseFailAlloc_1749_, 1, v_snd_1708_);
v___x_1744_ = v_reuseFailAlloc_1749_;
goto v_reusejp_1743_;
}
v_reusejp_1743_:
{
lean_object* v___x_1746_; 
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 1, v___x_1744_);
lean_ctor_set(v___x_1705_, 0, v_tail_1713_);
v___x_1746_ = v___x_1705_;
goto v_reusejp_1745_;
}
else
{
lean_object* v_reuseFailAlloc_1748_; 
v_reuseFailAlloc_1748_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1748_, 0, v_tail_1713_);
lean_ctor_set(v_reuseFailAlloc_1748_, 1, v___x_1744_);
v___x_1746_ = v_reuseFailAlloc_1748_;
goto v_reusejp_1745_;
}
v_reusejp_1745_:
{
v_a_1701_ = v___x_1746_;
goto _start;
}
}
}
}
}
else
{
lean_object* v_fst_1751_; lean_object* v_snd_1752_; lean_object* v___x_1754_; uint8_t v_isShared_1755_; uint8_t v_isSharedCheck_1762_; 
v_fst_1751_ = lean_ctor_get(v_snd_1702_, 0);
v_snd_1752_ = lean_ctor_get(v_snd_1702_, 1);
v_isSharedCheck_1762_ = !lean_is_exclusive(v_snd_1702_);
if (v_isSharedCheck_1762_ == 0)
{
v___x_1754_ = v_snd_1702_;
v_isShared_1755_ = v_isSharedCheck_1762_;
goto v_resetjp_1753_;
}
else
{
lean_inc(v_snd_1752_);
lean_inc(v_fst_1751_);
lean_dec(v_snd_1702_);
v___x_1754_ = lean_box(0);
v_isShared_1755_ = v_isSharedCheck_1762_;
goto v_resetjp_1753_;
}
v_resetjp_1753_:
{
lean_object* v___x_1757_; 
if (v_isShared_1755_ == 0)
{
v___x_1757_ = v___x_1754_;
goto v_reusejp_1756_;
}
else
{
lean_object* v_reuseFailAlloc_1761_; 
v_reuseFailAlloc_1761_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1761_, 0, v_fst_1751_);
lean_ctor_set(v_reuseFailAlloc_1761_, 1, v_snd_1752_);
v___x_1757_ = v_reuseFailAlloc_1761_;
goto v_reusejp_1756_;
}
v_reusejp_1756_:
{
lean_object* v___x_1759_; 
if (v_isShared_1706_ == 0)
{
lean_ctor_set(v___x_1705_, 1, v___x_1757_);
v___x_1759_ = v___x_1705_;
goto v_reusejp_1758_;
}
else
{
lean_object* v_reuseFailAlloc_1760_; 
v_reuseFailAlloc_1760_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1760_, 0, v_fst_1703_);
lean_ctor_set(v_reuseFailAlloc_1760_, 1, v___x_1757_);
v___x_1759_ = v_reuseFailAlloc_1760_;
goto v_reusejp_1758_;
}
v_reusejp_1758_:
{
return v___x_1759_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg___boxed(lean_object* v_env_1764_, lean_object* v_a_1765_){
_start:
{
lean_object* v_res_1766_; 
v_res_1766_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg(v_env_1764_, v_a_1765_);
lean_dec_ref(v_env_1764_);
return v_res_1766_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported(lean_object* v_env_1772_, lean_object* v_module_1773_){
_start:
{
lean_object* v___x_1774_; lean_object* v_todo_1775_; lean_object* v___x_1776_; lean_object* v___x_1777_; lean_object* v___x_1778_; lean_object* v_snd_1779_; lean_object* v_snd_1780_; 
v___x_1774_ = lean_box(0);
v_todo_1775_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_todo_1775_, 0, v_module_1773_);
lean_ctor_set(v_todo_1775_, 1, v___x_1774_);
v___x_1776_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__1));
v___x_1777_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1777_, 0, v_todo_1775_);
lean_ctor_set(v___x_1777_, 1, v___x_1776_);
v___x_1778_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg(v_env_1772_, v___x_1777_);
v_snd_1779_ = lean_ctor_get(v___x_1778_, 1);
lean_inc(v_snd_1779_);
lean_dec_ref(v___x_1778_);
v_snd_1780_ = lean_ctor_get(v_snd_1779_, 1);
lean_inc(v_snd_1780_);
lean_dec(v_snd_1779_);
return v_snd_1780_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___boxed(lean_object* v_env_1781_, lean_object* v_module_1782_){
_start:
{
lean_object* v_res_1783_; 
v_res_1783_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported(v_env_1781_, v_module_1782_);
lean_dec_ref(v_env_1781_);
return v_res_1783_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1(lean_object* v_env_1784_, lean_object* v_inst_1785_, lean_object* v_a_1786_){
_start:
{
lean_object* v___x_1787_; 
v___x_1787_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___redArg(v_env_1784_, v_a_1786_);
return v___x_1787_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1___boxed(lean_object* v_env_1788_, lean_object* v_inst_1789_, lean_object* v_a_1790_){
_start:
{
lean_object* v_res_1791_; 
v_res_1791_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_imported_spec__1(v_env_1788_, v_inst_1789_, v_a_1790_);
lean_dec_ref(v_env_1788_);
return v_res_1791_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2(lean_object* v___x_1792_, lean_object* v_as_1793_, size_t v_i_1794_, size_t v_stop_1795_, lean_object* v_b_1796_){
_start:
{
lean_object* v___y_1798_; uint8_t v___x_1802_; 
v___x_1802_ = lean_usize_dec_eq(v_i_1794_, v_stop_1795_);
if (v___x_1802_ == 0)
{
lean_object* v___x_1803_; lean_object* v___x_1804_; uint8_t v___x_1805_; 
v___x_1803_ = lean_array_uget_borrowed(v_as_1793_, v_i_1794_);
lean_inc_ref(v___x_1792_);
lean_inc(v___x_1803_);
v___x_1804_ = lean_apply_1(v___x_1792_, v___x_1803_);
v___x_1805_ = lean_unbox(v___x_1804_);
if (v___x_1805_ == 0)
{
v___y_1798_ = v_b_1796_;
goto v___jp_1797_;
}
else
{
lean_object* v___x_1806_; 
lean_inc(v___x_1803_);
v___x_1806_ = lean_array_push(v_b_1796_, v___x_1803_);
v___y_1798_ = v___x_1806_;
goto v___jp_1797_;
}
}
else
{
lean_dec_ref(v___x_1792_);
return v_b_1796_;
}
v___jp_1797_:
{
size_t v___x_1799_; size_t v___x_1800_; 
v___x_1799_ = ((size_t)1ULL);
v___x_1800_ = lean_usize_add(v_i_1794_, v___x_1799_);
v_i_1794_ = v___x_1800_;
v_b_1796_ = v___y_1798_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2___boxed(lean_object* v___x_1807_, lean_object* v_as_1808_, lean_object* v_i_1809_, lean_object* v_stop_1810_, lean_object* v_b_1811_){
_start:
{
size_t v_i_boxed_1812_; size_t v_stop_boxed_1813_; lean_object* v_res_1814_; 
v_i_boxed_1812_ = lean_unbox_usize(v_i_1809_);
lean_dec(v_i_1809_);
v_stop_boxed_1813_ = lean_unbox_usize(v_stop_1810_);
lean_dec(v_stop_1810_);
v_res_1814_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2(v___x_1807_, v_as_1808_, v_i_boxed_1812_, v_stop_boxed_1813_, v_b_1811_);
lean_dec_ref(v_as_1808_);
return v_res_1814_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0(lean_object* v_r_1815_, lean_object* v___x_1816_, lean_object* v_as_1817_, size_t v_sz_1818_, size_t v_i_1819_, lean_object* v_b_1820_){
_start:
{
lean_object* v_a_1822_; uint8_t v___x_1826_; 
v___x_1826_ = lean_usize_dec_lt(v_i_1819_, v_sz_1818_);
if (v___x_1826_ == 0)
{
lean_dec_ref(v___x_1816_);
lean_dec_ref(v_r_1815_);
lean_inc_ref(v_b_1820_);
return v_b_1820_;
}
else
{
lean_object* v___x_1827_; lean_object* v___x_1828_; lean_object* v_a_1829_; uint8_t v___y_1831_; uint8_t v___x_1835_; 
v___x_1827_ = lean_box(0);
v___x_1828_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed_spec__3___closed__0));
v_a_1829_ = lean_array_uget_borrowed(v_as_1817_, v_i_1819_);
lean_inc_ref(v_r_1815_);
v___x_1835_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_Reading_declares(v_r_1815_, v___x_1816_, v_a_1829_);
if (v___x_1835_ == 0)
{
v___y_1831_ = v___x_1835_;
goto v___jp_1830_;
}
else
{
uint8_t v___x_1836_; 
lean_inc_ref(v___x_1816_);
v___x_1836_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_inProofs(v___x_1816_, v_a_1829_);
if (v___x_1836_ == 0)
{
v___y_1831_ = v___x_1835_;
goto v___jp_1830_;
}
else
{
v_a_1822_ = v___x_1828_;
goto v___jp_1821_;
}
}
v___jp_1830_:
{
if (v___y_1831_ == 0)
{
v_a_1822_ = v___x_1828_;
goto v___jp_1821_;
}
else
{
lean_object* v___x_1832_; lean_object* v___x_1833_; lean_object* v___x_1834_; 
lean_dec_ref(v___x_1816_);
lean_dec_ref(v_r_1815_);
lean_inc(v_a_1829_);
v___x_1832_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1832_, 0, v_a_1829_);
v___x_1833_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1833_, 0, v___x_1832_);
v___x_1834_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1834_, 0, v___x_1833_);
lean_ctor_set(v___x_1834_, 1, v___x_1827_);
return v___x_1834_;
}
}
}
v___jp_1821_:
{
size_t v___x_1823_; size_t v___x_1824_; 
v___x_1823_ = ((size_t)1ULL);
v___x_1824_ = lean_usize_add(v_i_1819_, v___x_1823_);
v_i_1819_ = v___x_1824_;
v_b_1820_ = v_a_1822_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0___boxed(lean_object* v_r_1837_, lean_object* v___x_1838_, lean_object* v_as_1839_, lean_object* v_sz_1840_, lean_object* v_i_1841_, lean_object* v_b_1842_){
_start:
{
size_t v_sz_boxed_1843_; size_t v_i_boxed_1844_; lean_object* v_res_1845_; 
v_sz_boxed_1843_ = lean_unbox_usize(v_sz_1840_);
lean_dec(v_sz_1840_);
v_i_boxed_1844_ = lean_unbox_usize(v_i_1841_);
lean_dec(v_i_1841_);
v_res_1845_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0(v_r_1837_, v___x_1838_, v_as_1839_, v_sz_boxed_1843_, v_i_boxed_1844_, v_b_1842_);
lean_dec_ref(v_b_1842_);
lean_dec_ref(v_as_1839_);
return v_res_1845_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg(lean_object* v___x_1853_, lean_object* v_tokens_1854_, lean_object* v_r_1855_, lean_object* v_as_1856_, size_t v_sz_1857_, size_t v_i_1858_, lean_object* v_b_1859_){
_start:
{
lean_object* v_a_1862_; uint8_t v___x_1866_; 
v___x_1866_ = lean_usize_dec_lt(v_i_1858_, v_sz_1857_);
if (v___x_1866_ == 0)
{
lean_object* v___x_1867_; 
lean_dec_ref(v_r_1855_);
lean_dec_ref(v___x_1853_);
v___x_1867_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1867_, 0, v_b_1859_);
return v___x_1867_;
}
else
{
lean_object* v___x_1868_; lean_object* v___x_1869_; lean_object* v_a_1870_; lean_object* v___x_1871_; 
lean_dec_ref(v_b_1859_);
v___x_1868_ = lean_box(0);
v___x_1869_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__0));
v_a_1870_ = lean_array_uget_borrowed(v_as_1856_, v_i_1858_);
v___x_1871_ = l_Lean_Environment_getModuleIdx_x3f(v___x_1853_, v_a_1870_);
if (lean_obj_tag(v___x_1871_) == 1)
{
lean_object* v_val_1872_; lean_object* v___x_1874_; uint8_t v_isShared_1875_; uint8_t v_isSharedCheck_1935_; 
v_val_1872_ = lean_ctor_get(v___x_1871_, 0);
v_isSharedCheck_1935_ = !lean_is_exclusive(v___x_1871_);
if (v_isSharedCheck_1935_ == 0)
{
v___x_1874_ = v___x_1871_;
v_isShared_1875_ = v_isSharedCheck_1935_;
goto v_resetjp_1873_;
}
else
{
lean_inc(v_val_1872_);
lean_dec(v___x_1871_);
v___x_1874_ = lean_box(0);
v_isShared_1875_ = v_isSharedCheck_1935_;
goto v_resetjp_1873_;
}
v_resetjp_1873_:
{
lean_object* v___x_1900_; size_t v_sz_1901_; size_t v___x_1902_; lean_object* v___x_1903_; lean_object* v_fst_1904_; lean_object* v___x_1906_; uint8_t v_isShared_1907_; uint8_t v_isSharedCheck_1933_; 
v___x_1900_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_elaborated(v___x_1853_, v_val_1872_);
v_sz_1901_ = lean_array_size(v___x_1900_);
v___x_1902_ = ((size_t)0ULL);
lean_inc_ref(v___x_1853_);
lean_inc_ref(v_r_1855_);
v___x_1903_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__0(v_r_1855_, v___x_1853_, v___x_1900_, v_sz_1901_, v___x_1902_, v___x_1869_);
lean_dec_ref(v___x_1900_);
v_fst_1904_ = lean_ctor_get(v___x_1903_, 0);
v_isSharedCheck_1933_ = !lean_is_exclusive(v___x_1903_);
if (v_isSharedCheck_1933_ == 0)
{
lean_object* v_unused_1934_; 
v_unused_1934_ = lean_ctor_get(v___x_1903_, 1);
lean_dec(v_unused_1934_);
v___x_1906_ = v___x_1903_;
v_isShared_1907_ = v_isSharedCheck_1933_;
goto v_resetjp_1905_;
}
else
{
lean_inc(v_fst_1904_);
lean_dec(v___x_1903_);
v___x_1906_ = lean_box(0);
v_isShared_1907_ = v_isSharedCheck_1933_;
goto v_resetjp_1905_;
}
v___jp_1876_:
{
lean_object* v___x_1877_; 
lean_inc_ref(v___x_1853_);
v___x_1877_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_parsed(v_tokens_1854_, v___x_1853_, v_val_1872_);
lean_dec(v_val_1872_);
if (lean_obj_tag(v___x_1877_) == 1)
{
lean_object* v_val_1878_; lean_object* v___x_1880_; uint8_t v_isShared_1881_; uint8_t v_isSharedCheck_1899_; 
lean_dec_ref(v_r_1855_);
lean_dec_ref(v___x_1853_);
v_val_1878_ = lean_ctor_get(v___x_1877_, 0);
v_isSharedCheck_1899_ = !lean_is_exclusive(v___x_1877_);
if (v_isSharedCheck_1899_ == 0)
{
v___x_1880_ = v___x_1877_;
v_isShared_1881_ = v_isSharedCheck_1899_;
goto v_resetjp_1879_;
}
else
{
lean_inc(v_val_1878_);
lean_dec(v___x_1877_);
v___x_1880_ = lean_box(0);
v_isShared_1881_ = v_isSharedCheck_1899_;
goto v_resetjp_1879_;
}
v_resetjp_1879_:
{
lean_object* v___x_1882_; lean_object* v___x_1883_; lean_object* v___x_1884_; lean_object* v___x_1885_; lean_object* v___x_1886_; lean_object* v___x_1887_; lean_object* v___x_1888_; lean_object* v___x_1889_; lean_object* v___x_1890_; lean_object* v___x_1892_; 
v___x_1882_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__1));
v___x_1883_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_val_1878_, v___x_1866_);
v___x_1884_ = lean_string_append(v___x_1882_, v___x_1883_);
lean_dec_ref(v___x_1883_);
v___x_1885_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__2));
v___x_1886_ = lean_string_append(v___x_1884_, v___x_1885_);
lean_inc(v_a_1870_);
v___x_1887_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_a_1870_, v___x_1866_);
v___x_1888_ = lean_string_append(v___x_1886_, v___x_1887_);
lean_dec_ref(v___x_1887_);
v___x_1889_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__3));
v___x_1890_ = lean_string_append(v___x_1888_, v___x_1889_);
if (v_isShared_1881_ == 0)
{
lean_ctor_set(v___x_1880_, 0, v___x_1890_);
v___x_1892_ = v___x_1880_;
goto v_reusejp_1891_;
}
else
{
lean_object* v_reuseFailAlloc_1898_; 
v_reuseFailAlloc_1898_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1898_, 0, v___x_1890_);
v___x_1892_ = v_reuseFailAlloc_1898_;
goto v_reusejp_1891_;
}
v_reusejp_1891_:
{
lean_object* v___x_1894_; 
if (v_isShared_1875_ == 0)
{
lean_ctor_set(v___x_1874_, 0, v___x_1892_);
v___x_1894_ = v___x_1874_;
goto v_reusejp_1893_;
}
else
{
lean_object* v_reuseFailAlloc_1897_; 
v_reuseFailAlloc_1897_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1897_, 0, v___x_1892_);
v___x_1894_ = v_reuseFailAlloc_1897_;
goto v_reusejp_1893_;
}
v_reusejp_1893_:
{
lean_object* v___x_1895_; lean_object* v___x_1896_; 
v___x_1895_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1895_, 0, v___x_1894_);
lean_ctor_set(v___x_1895_, 1, v___x_1868_);
v___x_1896_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1896_, 0, v___x_1895_);
return v___x_1896_;
}
}
}
}
else
{
lean_dec(v___x_1877_);
lean_del_object(v___x_1874_);
v_a_1862_ = v___x_1869_;
goto v___jp_1861_;
}
}
v_resetjp_1905_:
{
if (lean_obj_tag(v_fst_1904_) == 0)
{
lean_del_object(v___x_1906_);
goto v___jp_1876_;
}
else
{
lean_object* v_val_1908_; lean_object* v___x_1910_; uint8_t v_isShared_1911_; uint8_t v_isSharedCheck_1932_; 
v_val_1908_ = lean_ctor_get(v_fst_1904_, 0);
v_isSharedCheck_1932_ = !lean_is_exclusive(v_fst_1904_);
if (v_isSharedCheck_1932_ == 0)
{
v___x_1910_ = v_fst_1904_;
v_isShared_1911_ = v_isSharedCheck_1932_;
goto v_resetjp_1909_;
}
else
{
lean_inc(v_val_1908_);
lean_dec(v_fst_1904_);
v___x_1910_ = lean_box(0);
v_isShared_1911_ = v_isSharedCheck_1932_;
goto v_resetjp_1909_;
}
v_resetjp_1909_:
{
if (lean_obj_tag(v_val_1908_) == 1)
{
lean_object* v_val_1912_; lean_object* v___x_1914_; uint8_t v_isShared_1915_; uint8_t v_isSharedCheck_1931_; 
lean_del_object(v___x_1874_);
lean_dec(v_val_1872_);
lean_dec_ref(v_r_1855_);
lean_dec_ref(v___x_1853_);
v_val_1912_ = lean_ctor_get(v_val_1908_, 0);
v_isSharedCheck_1931_ = !lean_is_exclusive(v_val_1908_);
if (v_isSharedCheck_1931_ == 0)
{
v___x_1914_ = v_val_1908_;
v_isShared_1915_ = v_isSharedCheck_1931_;
goto v_resetjp_1913_;
}
else
{
lean_inc(v_val_1912_);
lean_dec(v_val_1908_);
v___x_1914_ = lean_box(0);
v_isShared_1915_ = v_isSharedCheck_1931_;
goto v_resetjp_1913_;
}
v_resetjp_1913_:
{
lean_object* v___x_1916_; lean_object* v___x_1917_; lean_object* v___x_1918_; lean_object* v___x_1919_; lean_object* v___x_1920_; lean_object* v___x_1922_; 
lean_inc(v_a_1870_);
v___x_1916_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_a_1870_, v___x_1866_);
v___x_1917_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__4));
v___x_1918_ = lean_string_append(v___x_1916_, v___x_1917_);
v___x_1919_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_val_1912_, v___x_1866_);
v___x_1920_ = lean_string_append(v___x_1918_, v___x_1919_);
lean_dec_ref(v___x_1919_);
if (v_isShared_1915_ == 0)
{
lean_ctor_set(v___x_1914_, 0, v___x_1920_);
v___x_1922_ = v___x_1914_;
goto v_reusejp_1921_;
}
else
{
lean_object* v_reuseFailAlloc_1930_; 
v_reuseFailAlloc_1930_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1930_, 0, v___x_1920_);
v___x_1922_ = v_reuseFailAlloc_1930_;
goto v_reusejp_1921_;
}
v_reusejp_1921_:
{
lean_object* v___x_1924_; 
if (v_isShared_1911_ == 0)
{
lean_ctor_set(v___x_1910_, 0, v___x_1922_);
v___x_1924_ = v___x_1910_;
goto v_reusejp_1923_;
}
else
{
lean_object* v_reuseFailAlloc_1929_; 
v_reuseFailAlloc_1929_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1929_, 0, v___x_1922_);
v___x_1924_ = v_reuseFailAlloc_1929_;
goto v_reusejp_1923_;
}
v_reusejp_1923_:
{
lean_object* v___x_1926_; 
if (v_isShared_1907_ == 0)
{
lean_ctor_set(v___x_1906_, 1, v___x_1868_);
lean_ctor_set(v___x_1906_, 0, v___x_1924_);
v___x_1926_ = v___x_1906_;
goto v_reusejp_1925_;
}
else
{
lean_object* v_reuseFailAlloc_1928_; 
v_reuseFailAlloc_1928_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1928_, 0, v___x_1924_);
lean_ctor_set(v_reuseFailAlloc_1928_, 1, v___x_1868_);
v___x_1926_ = v_reuseFailAlloc_1928_;
goto v_reusejp_1925_;
}
v_reusejp_1925_:
{
lean_object* v___x_1927_; 
v___x_1927_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1927_, 0, v___x_1926_);
return v___x_1927_;
}
}
}
}
}
else
{
lean_del_object(v___x_1910_);
lean_dec(v_val_1908_);
lean_del_object(v___x_1906_);
goto v___jp_1876_;
}
}
}
}
}
}
else
{
lean_dec(v___x_1871_);
v_a_1862_ = v___x_1869_;
goto v___jp_1861_;
}
}
v___jp_1861_:
{
size_t v___x_1863_; size_t v___x_1864_; 
v___x_1863_ = ((size_t)1ULL);
v___x_1864_ = lean_usize_add(v_i_1858_, v___x_1863_);
lean_inc_ref(v_a_1862_);
v_i_1858_ = v___x_1864_;
v_b_1859_ = v_a_1862_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___boxed(lean_object* v___x_1936_, lean_object* v_tokens_1937_, lean_object* v_r_1938_, lean_object* v_as_1939_, lean_object* v_sz_1940_, lean_object* v_i_1941_, lean_object* v_b_1942_, lean_object* v___y_1943_){
_start:
{
size_t v_sz_boxed_1944_; size_t v_i_boxed_1945_; lean_object* v_res_1946_; 
v_sz_boxed_1944_ = lean_unbox_usize(v_sz_1940_);
lean_dec(v_sz_1940_);
v_i_boxed_1945_ = lean_unbox_usize(v_i_1941_);
lean_dec(v_i_1941_);
v_res_1946_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg(v___x_1936_, v_tokens_1937_, v_r_1938_, v_as_1939_, v_sz_boxed_1944_, v_i_boxed_1945_, v_b_1942_);
lean_dec_ref(v_as_1939_);
lean_dec_ref(v_tokens_1937_);
return v_res_1946_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change(lean_object* v_r_1949_, lean_object* v_tokens_1950_, lean_object* v_module_1951_, lean_object* v_a_1952_, lean_object* v_a_1953_, lean_object* v_a_1954_, lean_object* v_a_1955_){
_start:
{
lean_object* v___x_1957_; lean_object* v_env_1958_; lean_object* v___y_1960_; lean_object* v___x_2024_; lean_object* v___x_2025_; lean_object* v___x_2026_; lean_object* v___x_2027_; uint8_t v___x_2028_; 
v___x_1957_ = lean_st_ref_get(v_a_1955_);
v_env_1958_ = lean_ctor_get(v___x_1957_, 0);
lean_inc_ref(v_env_1958_);
lean_dec(v___x_1957_);
v___x_2024_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported(v_env_1958_, v_module_1951_);
v___x_2025_ = lean_unsigned_to_nat(0u);
v___x_2026_ = lean_array_get_size(v___x_2024_);
v___x_2027_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_Syntax_0__Leanfran_Check_imported___closed__0));
v___x_2028_ = lean_nat_dec_lt(v___x_2025_, v___x_2026_);
if (v___x_2028_ == 0)
{
lean_dec_ref(v___x_2024_);
v___y_1960_ = v___x_2027_;
goto v___jp_1959_;
}
else
{
lean_object* v_blocks_2029_; uint8_t v___x_2030_; 
v_blocks_2029_ = lean_ctor_get(v_r_1949_, 1);
v___x_2030_ = lean_nat_dec_le(v___x_2026_, v___x_2026_);
if (v___x_2030_ == 0)
{
if (v___x_2028_ == 0)
{
lean_dec_ref(v___x_2024_);
v___y_1960_ = v___x_2027_;
goto v___jp_1959_;
}
else
{
size_t v___x_2031_; size_t v___x_2032_; lean_object* v___x_2033_; 
v___x_2031_ = ((size_t)0ULL);
v___x_2032_ = lean_usize_of_nat(v___x_2026_);
lean_inc_ref(v_blocks_2029_);
v___x_2033_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2(v_blocks_2029_, v___x_2024_, v___x_2031_, v___x_2032_, v___x_2027_);
lean_dec_ref(v___x_2024_);
v___y_1960_ = v___x_2033_;
goto v___jp_1959_;
}
}
else
{
size_t v___x_2034_; size_t v___x_2035_; lean_object* v___x_2036_; 
v___x_2034_ = ((size_t)0ULL);
v___x_2035_ = lean_usize_of_nat(v___x_2026_);
lean_inc_ref(v_blocks_2029_);
v___x_2036_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Reading_change_spec__2(v_blocks_2029_, v___x_2024_, v___x_2034_, v___x_2035_, v___x_2027_);
lean_dec_ref(v___x_2024_);
v___y_1960_ = v___x_2036_;
goto v___jp_1959_;
}
}
v___jp_1959_:
{
lean_object* v___x_1961_; lean_object* v___x_1962_; size_t v_sz_1963_; size_t v___x_1964_; lean_object* v___x_1965_; 
v___x_1961_ = lean_box(0);
v___x_1962_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__0));
v_sz_1963_ = lean_array_size(v___y_1960_);
v___x_1964_ = ((size_t)0ULL);
lean_inc_ref(v_r_1949_);
v___x_1965_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg(v_env_1958_, v_tokens_1950_, v_r_1949_, v___y_1960_, v_sz_1963_, v___x_1964_, v___x_1962_);
if (lean_obj_tag(v___x_1965_) == 0)
{
lean_object* v_a_1966_; lean_object* v___x_1968_; uint8_t v_isShared_1969_; uint8_t v_isSharedCheck_2015_; 
v_a_1966_ = lean_ctor_get(v___x_1965_, 0);
v_isSharedCheck_2015_ = !lean_is_exclusive(v___x_1965_);
if (v_isSharedCheck_2015_ == 0)
{
v___x_1968_ = v___x_1965_;
v_isShared_1969_ = v_isSharedCheck_2015_;
goto v_resetjp_1967_;
}
else
{
lean_inc(v_a_1966_);
lean_dec(v___x_1965_);
v___x_1968_ = lean_box(0);
v_isShared_1969_ = v_isSharedCheck_2015_;
goto v_resetjp_1967_;
}
v_resetjp_1967_:
{
lean_object* v_fst_1970_; 
v_fst_1970_ = lean_ctor_get(v_a_1966_, 0);
lean_inc(v_fst_1970_);
lean_dec(v_a_1966_);
if (lean_obj_tag(v_fst_1970_) == 0)
{
lean_object* v___x_1971_; 
lean_del_object(v___x_1968_);
v___x_1971_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_coercion(v_r_1949_, v___y_1960_, v_a_1952_, v_a_1953_, v_a_1954_, v_a_1955_);
lean_dec_ref(v___y_1960_);
if (lean_obj_tag(v___x_1971_) == 0)
{
lean_object* v_a_1972_; lean_object* v___x_1974_; uint8_t v_isShared_1975_; uint8_t v_isSharedCheck_2002_; 
v_a_1972_ = lean_ctor_get(v___x_1971_, 0);
v_isSharedCheck_2002_ = !lean_is_exclusive(v___x_1971_);
if (v_isSharedCheck_2002_ == 0)
{
v___x_1974_ = v___x_1971_;
v_isShared_1975_ = v_isSharedCheck_2002_;
goto v_resetjp_1973_;
}
else
{
lean_inc(v_a_1972_);
lean_dec(v___x_1971_);
v___x_1974_ = lean_box(0);
v_isShared_1975_ = v_isSharedCheck_2002_;
goto v_resetjp_1973_;
}
v_resetjp_1973_:
{
if (lean_obj_tag(v_a_1972_) == 1)
{
lean_object* v_val_1976_; lean_object* v___x_1978_; uint8_t v_isShared_1979_; uint8_t v_isSharedCheck_1998_; 
v_val_1976_ = lean_ctor_get(v_a_1972_, 0);
v_isSharedCheck_1998_ = !lean_is_exclusive(v_a_1972_);
if (v_isSharedCheck_1998_ == 0)
{
v___x_1978_ = v_a_1972_;
v_isShared_1979_ = v_isSharedCheck_1998_;
goto v_resetjp_1977_;
}
else
{
lean_inc(v_val_1976_);
lean_dec(v_a_1972_);
v___x_1978_ = lean_box(0);
v_isShared_1979_ = v_isSharedCheck_1998_;
goto v_resetjp_1977_;
}
v_resetjp_1977_:
{
lean_object* v_fst_1980_; lean_object* v_snd_1981_; lean_object* v___x_1982_; uint8_t v___x_1983_; lean_object* v___x_1984_; lean_object* v___x_1985_; lean_object* v___x_1986_; lean_object* v___x_1987_; lean_object* v___x_1988_; lean_object* v___x_1989_; lean_object* v___x_1990_; lean_object* v___x_1991_; lean_object* v___x_1993_; 
v_fst_1980_ = lean_ctor_get(v_val_1976_, 0);
lean_inc(v_fst_1980_);
v_snd_1981_ = lean_ctor_get(v_val_1976_, 1);
lean_inc(v_snd_1981_);
lean_dec(v_val_1976_);
v___x_1982_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__0));
v___x_1983_ = 1;
v___x_1984_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_fst_1980_, v___x_1983_);
v___x_1985_ = lean_string_append(v___x_1982_, v___x_1984_);
lean_dec_ref(v___x_1984_);
v___x_1986_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg___closed__2));
v___x_1987_ = lean_string_append(v___x_1985_, v___x_1986_);
v___x_1988_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_snd_1981_, v___x_1983_);
v___x_1989_ = lean_string_append(v___x_1987_, v___x_1988_);
lean_dec_ref(v___x_1988_);
v___x_1990_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___closed__1));
v___x_1991_ = lean_string_append(v___x_1989_, v___x_1990_);
if (v_isShared_1979_ == 0)
{
lean_ctor_set(v___x_1978_, 0, v___x_1991_);
v___x_1993_ = v___x_1978_;
goto v_reusejp_1992_;
}
else
{
lean_object* v_reuseFailAlloc_1997_; 
v_reuseFailAlloc_1997_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1997_, 0, v___x_1991_);
v___x_1993_ = v_reuseFailAlloc_1997_;
goto v_reusejp_1992_;
}
v_reusejp_1992_:
{
lean_object* v___x_1995_; 
if (v_isShared_1975_ == 0)
{
lean_ctor_set(v___x_1974_, 0, v___x_1993_);
v___x_1995_ = v___x_1974_;
goto v_reusejp_1994_;
}
else
{
lean_object* v_reuseFailAlloc_1996_; 
v_reuseFailAlloc_1996_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1996_, 0, v___x_1993_);
v___x_1995_ = v_reuseFailAlloc_1996_;
goto v_reusejp_1994_;
}
v_reusejp_1994_:
{
return v___x_1995_;
}
}
}
}
else
{
lean_object* v___x_2000_; 
lean_dec(v_a_1972_);
if (v_isShared_1975_ == 0)
{
lean_ctor_set(v___x_1974_, 0, v___x_1961_);
v___x_2000_ = v___x_1974_;
goto v_reusejp_1999_;
}
else
{
lean_object* v_reuseFailAlloc_2001_; 
v_reuseFailAlloc_2001_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2001_, 0, v___x_1961_);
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
else
{
lean_object* v_a_2003_; lean_object* v___x_2005_; uint8_t v_isShared_2006_; uint8_t v_isSharedCheck_2010_; 
v_a_2003_ = lean_ctor_get(v___x_1971_, 0);
v_isSharedCheck_2010_ = !lean_is_exclusive(v___x_1971_);
if (v_isSharedCheck_2010_ == 0)
{
v___x_2005_ = v___x_1971_;
v_isShared_2006_ = v_isSharedCheck_2010_;
goto v_resetjp_2004_;
}
else
{
lean_inc(v_a_2003_);
lean_dec(v___x_1971_);
v___x_2005_ = lean_box(0);
v_isShared_2006_ = v_isSharedCheck_2010_;
goto v_resetjp_2004_;
}
v_resetjp_2004_:
{
lean_object* v___x_2008_; 
if (v_isShared_2006_ == 0)
{
v___x_2008_ = v___x_2005_;
goto v_reusejp_2007_;
}
else
{
lean_object* v_reuseFailAlloc_2009_; 
v_reuseFailAlloc_2009_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2009_, 0, v_a_2003_);
v___x_2008_ = v_reuseFailAlloc_2009_;
goto v_reusejp_2007_;
}
v_reusejp_2007_:
{
return v___x_2008_;
}
}
}
}
else
{
lean_object* v_val_2011_; lean_object* v___x_2013_; 
lean_dec_ref(v___y_1960_);
lean_dec_ref(v_r_1949_);
v_val_2011_ = lean_ctor_get(v_fst_1970_, 0);
lean_inc(v_val_2011_);
lean_dec_ref_known(v_fst_1970_, 1);
if (v_isShared_1969_ == 0)
{
lean_ctor_set(v___x_1968_, 0, v_val_2011_);
v___x_2013_ = v___x_1968_;
goto v_reusejp_2012_;
}
else
{
lean_object* v_reuseFailAlloc_2014_; 
v_reuseFailAlloc_2014_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2014_, 0, v_val_2011_);
v___x_2013_ = v_reuseFailAlloc_2014_;
goto v_reusejp_2012_;
}
v_reusejp_2012_:
{
return v___x_2013_;
}
}
}
}
else
{
lean_object* v_a_2016_; lean_object* v___x_2018_; uint8_t v_isShared_2019_; uint8_t v_isSharedCheck_2023_; 
lean_dec_ref(v___y_1960_);
lean_dec_ref(v_r_1949_);
v_a_2016_ = lean_ctor_get(v___x_1965_, 0);
v_isSharedCheck_2023_ = !lean_is_exclusive(v___x_1965_);
if (v_isSharedCheck_2023_ == 0)
{
v___x_2018_ = v___x_1965_;
v_isShared_2019_ = v_isSharedCheck_2023_;
goto v_resetjp_2017_;
}
else
{
lean_inc(v_a_2016_);
lean_dec(v___x_1965_);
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
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change___boxed(lean_object* v_r_2037_, lean_object* v_tokens_2038_, lean_object* v_module_2039_, lean_object* v_a_2040_, lean_object* v_a_2041_, lean_object* v_a_2042_, lean_object* v_a_2043_, lean_object* v_a_2044_){
_start:
{
lean_object* v_res_2045_; 
v_res_2045_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_change(v_r_2037_, v_tokens_2038_, v_module_2039_, v_a_2040_, v_a_2041_, v_a_2042_, v_a_2043_);
lean_dec(v_a_2043_);
lean_dec_ref(v_a_2042_);
lean_dec(v_a_2041_);
lean_dec_ref(v_a_2040_);
lean_dec_ref(v_tokens_2038_);
return v_res_2045_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1(lean_object* v___x_2046_, lean_object* v_tokens_2047_, lean_object* v_r_2048_, lean_object* v_as_2049_, size_t v_sz_2050_, size_t v_i_2051_, lean_object* v_b_2052_, lean_object* v___y_2053_, lean_object* v___y_2054_, lean_object* v___y_2055_, lean_object* v___y_2056_){
_start:
{
lean_object* v___x_2058_; 
v___x_2058_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___redArg(v___x_2046_, v_tokens_2047_, v_r_2048_, v_as_2049_, v_sz_2050_, v_i_2051_, v_b_2052_);
return v___x_2058_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1___boxed(lean_object* v___x_2059_, lean_object* v_tokens_2060_, lean_object* v_r_2061_, lean_object* v_as_2062_, lean_object* v_sz_2063_, lean_object* v_i_2064_, lean_object* v_b_2065_, lean_object* v___y_2066_, lean_object* v___y_2067_, lean_object* v___y_2068_, lean_object* v___y_2069_, lean_object* v___y_2070_){
_start:
{
size_t v_sz_boxed_2071_; size_t v_i_boxed_2072_; lean_object* v_res_2073_; 
v_sz_boxed_2071_ = lean_unbox_usize(v_sz_2063_);
lean_dec(v_sz_2063_);
v_i_boxed_2072_ = lean_unbox_usize(v_i_2064_);
lean_dec(v_i_2064_);
v_res_2073_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_Reading_change_spec__1(v___x_2059_, v_tokens_2060_, v_r_2061_, v_as_2062_, v_sz_boxed_2071_, v_i_boxed_2072_, v_b_2065_, v___y_2066_, v___y_2067_, v___y_2068_, v___y_2069_);
lean_dec(v___y_2069_);
lean_dec_ref(v___y_2068_);
lean_dec(v___y_2067_);
lean_dec_ref(v___y_2066_);
lean_dec_ref(v_as_2062_);
lean_dec_ref(v_tokens_2060_);
return v_res_2073_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Elab_Do_Basic(uint8_t builtin);
lean_object* initialize_Lean_Elab_Do_InferControlInfo(uint8_t builtin);
lean_object* initialize_Lean_Elab_Term(uint8_t builtin);
lean_object* initialize_Lean_Meta_Coe(uint8_t builtin);
lean_object* initialize_Lean_Meta_Instances(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Check_Syntax(uint8_t builtin) {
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
res = initialize_Lean_Elab_Do_Basic(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Elab_Do_InferControlInfo(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Elab_Term(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_Coe(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_Instances(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
