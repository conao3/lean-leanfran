// Lean compiler output
// Module: Leanfran.Check
// Imports: public import Init public meta import Init public import Lean.Compiler.ImplementedByAttr public import Lean.Compiler.Old public import Lean.Elab.Term public import Lean.Meta.Instances public import Lean.Replay public import Lean.Util.CollectAxioms public import Leanfran.Check.Rejected public import Leanfran.Check.Syntax public import Leanfran.Cli public import Leanfran.Embed.Types public import Leanfran.Module.Job public import Leanfran.Module.Run public import Leanfran.Module.SearchPath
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
lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_st_ref_get(lean_object*);
lean_object* l_Lean_Environment_find_x3f(lean_object*, lean_object*, uint8_t);
lean_object* l_Lean_ConstantInfo_value_x3f(lean_object*, uint8_t);
lean_object* l_Lean_ConstantInfo_levelParams(lean_object*);
lean_object* l_List_mapM_loop___at___00Lean_Meta_SimpTheorem_getValue_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_mkConstWithFreshMVarLevels(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_Context_config(lean_object*);
uint8_t l_Lean_Meta_instBEqTransparencyMode_beq(uint8_t, uint8_t);
lean_object* l_Lean_Meta_ConfigWithKey_setTransparency(uint8_t, lean_object*);
lean_object* l_Lean_Meta_isExprDefEq(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr1(lean_object*);
lean_object* l_Lean_Expr_const___override(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t l_Array_isEqvAux___at___00Lean_Meta_instBEqAbstractMVarsResult_beq_spec__1___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_infer_type(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_whnf(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_expr_instantiate1(lean_object*, lean_object*);
lean_object* l_Lean_stringToMessageData(lean_object*);
lean_object* l_Lean_throwError___at___00Lean_Meta_getProdFields_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Array_zip___redArg(lean_object*, lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
uint8_t l_Array_contains___at___00__private_Lean_Elab_Match_0__Lean_Elab_Term_ToDepElimPattern_normalize_addVar_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Meta_whnfR(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Expr_appArg_x21(lean_object*);
lean_object* l_Lean_Expr_instantiateLevelParams(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Meta_forallMetaTelescope(lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Expr_consumeMData(lean_object*);
uint8_t l_Lean_Expr_isAppOfArity(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Expr_appFn_x21(lean_object*);
lean_object* l_Lean_instantiateMVars___at___00__private_Lean_Elab_InfoTree_Util_0__Lean_Elab_Info_fmtHover_x3f_fmtTermAndModule_x3f_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Expr_getAppFn(lean_object*);
uint8_t l_Lean_Expr_isConstOf(lean_object*, lean_object*);
lean_object* l_Lean_Expr_sort___override(lean_object*);
lean_object* l_Lean_Expr_getAppNumArgs(lean_object*);
lean_object* lean_mk_array(lean_object*, lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(lean_object*, lean_object*, lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
lean_object* l_Lean_mkAppN(lean_object*, lean_object*);
lean_object* l_Lean_Expr_getAppFnArgs(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
lean_object* l_Lean_Expr_constName_x3f(lean_object*);
uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(lean_object*, lean_object*);
lean_object* l_Lean_Meta_forallTelescope___at___00Lean_Meta_Match_getMkMatcherInputInContext_spec__6___redArg(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Name_mkStr2(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(uint8_t);
lean_object* l_Lean_JsonNumber_fromNat(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_Id_instMonad___lam__6(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__3(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__2___boxed(lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Id_instMonad___lam__0(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_optionName(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(uint8_t);
uint8_t l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(lean_object*, lean_object*);
uint8_t l_Lean_Name_isPrefixOf(lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdxFor_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Environment_header(lean_object*);
lean_object* l_Lean_EnvironmentHeader_moduleNames(lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_NameSet_insert(lean_object*, lean_object*);
lean_object* l_Lean_Name_components(lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
extern lean_object* l_Lean_builtinDeclRanges;
lean_object* l_Std_DTreeMap_Internal_Impl_Const_get_x3f___at___00Lean_NameMap_find_x3f_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_isRec___at___00__private_Lean_Meta_DiscrTree_Main_0__Lean_Meta_DiscrTree_getKeyArgs_spec__2___redArg(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedDeclarationRanges_default;
extern lean_object* l_Lean_declRangeExt;
lean_object* l_Lean_MapDeclarationExtension_find_x3f___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
uint8_t l_Lean_isAuxRecursor(lean_object*, lean_object*);
uint8_t l_Lean_isNoConfusion(lean_object*, lean_object*);
uint8_t l_Lean_Name_isAnonymous(lean_object*);
lean_object* l_Lean_findOLean(lean_object*);
uint8_t lean_string_memcmp(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_array_fswap(lean_object*, lean_object*, lean_object*);
uint8_t l_Lean_Name_lt(lean_object*, lean_object*);
uint8_t l_Lean_Position_lt(lean_object*, lean_object*);
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Elab_Term_addAutoBoundImplicitsInlayHint_spec__3(size_t, size_t, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_decEq___boxed(lean_object*, lean_object*);
lean_object* l_List_eraseDupsBy___redArg(lean_object*, lean_object*);
lean_object* lean_array_mk(lean_object*);
uint8_t l_Lean_ConstantInfo_isUnsafe(lean_object*);
lean_object* l_Lean_ConstantInfo_type(lean_object*);
lean_object* l_Lean_Expr_getUsedConstants(lean_object*);
extern lean_object* l___private_Lean_Util_CollectAxioms_0__Lean_instInhabitedExportedAxiomsState;
lean_object* l_Lean_Environment_setExporting(lean_object*, uint8_t);
extern lean_object* l___private_Lean_Util_CollectAxioms_0__Lean_exportedAxiomsExt;
lean_object* l_Lean_PersistentEnvExtension_getState___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l___private_Lean_Util_CollectAxioms_0__Lean_ExportedAxiomsState_find_x3f___boxed(lean_object*, lean_object*, lean_object*);
lean_object* l___private_Lean_Util_CollectAxioms_0__Lean_CollectAxioms_collectAndGet___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l___private_Lean_Util_CollectAxioms_0__Lean_CollectAxioms_runM___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Name_replacePrefix(lean_object*, lean_object*, lean_object*);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Lean_Elab_Do_declareMutVar_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_ConstantInfo_getUsedConstantsAsSet(lean_object*);
lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(lean_object*, lean_object*);
uint8_t l_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Lean_Elab_PatternVar_0__Lean_Elab_Term_CollectPatternVars_throwInvalidNamedArgs_spec__0___redArg(lean_object*, lean_object*);
lean_object* lean_environment_find(lean_object*, lean_object*);
lean_object* l_Lean_Kernel_Environment_replay(lean_object*, lean_object*);
lean_object* lean_st_ref_swap(lean_object*, lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* l_String_Slice_Pos_nextn(lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_toString(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_Slice_trimAscii(lean_object*);
lean_object* l_Lean_MessageData_ofFormat(lean_object*);
lean_object* l_Lean_privateToUserName_x3f(lean_object*);
lean_object* l_Lean_Meta_isInstance___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Expr_getForallBody(lean_object*);
lean_object* l_Lean_Compiler_mkUnsafeRecName(lean_object*);
uint8_t l_Lean_Environment_contains(lean_object*, lean_object*, uint8_t);
lean_object* l_Lean_Compiler_getImplementedBy_x3f(lean_object*, lean_object*);
lean_object* l_System_FilePath_components(lean_object*);
lean_object* l_List_drop___redArg(lean_object*, lean_object*);
lean_object* l_List_zipWith___at___00List_zip_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdx_x3f(lean_object*, lean_object*);
uint64_t lean_uint64_shift_right(uint64_t, uint64_t);
uint64_t lean_uint64_xor(uint64_t, uint64_t);
size_t lean_uint64_to_usize(uint64_t);
size_t lean_usize_sub(size_t, size_t);
size_t lean_usize_land(size_t, size_t);
lean_object* l_Lean_Name_append(lean_object*, lean_object*);
lean_object* l_List_foldl___at___00Lean_moduleNameOfFileName_spec__0(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Check_hasError(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_NameSet_contains___boxed(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_change(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* lean_st_ref_take(lean_object*);
lean_object* l_Std_DTreeMap_Internal_Impl_insert___at___00Lean_NameMap_insert_spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_st_ref_put(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens(lean_object*, lean_object*);
lean_object* l_Lean_Meta_ppExpr(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Std_Format_pretty(lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_Lean_Exception_isInterrupt(lean_object*);
uint8_t l_Lean_Exception_isRuntime(lean_object*);
uint8_t lean_expr_eqv(lean_object*, lean_object*);
lean_object* l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll(lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(size_t, size_t, lean_object*);
extern lean_object* l_Lean_Options_empty;
lean_object* l_Lean_importModules(lean_object*, lean_object*, uint32_t, lean_object*, uint8_t, uint8_t, uint8_t, lean_object*);
lean_object* lean_elab_environment_to_kernel_env(lean_object*);
lean_object* lean_st_mk_ref(lean_object*);
lean_object* l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(lean_object*, size_t, size_t, lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedFileMap_default;
uint64_t l___private_Lean_Meta_Basic_0__Lean_Meta_Config_toKey(lean_object*);
lean_object* lean_io_get_num_heartbeats();
extern lean_object* l_Lean_inheritedTraceOptions;
extern lean_object* l_Lean_diagnostics;
uint8_t l_Lean_Option_get___at___00Lean_logAt___at___00Lean_logErrorAt___at___00Lean_Elab_Do_DoElemCont_ensureHasTypeAt_spec__0_spec__0_spec__1(lean_object*, lean_object*);
extern lean_object* l_Lean_maxRecDepth;
lean_object* l_Lean_Option_get___at___00__private_Lean_Language_Lean_0__Lean_Language_Lean_process_parseCmd_spec__3(lean_object*, lean_object*);
lean_object* l_Lean_MessageData_toString(lean_object*);
lean_object* l_Lean_InternalExceptionId_getName(lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* l_Lean_Kernel_enableDiag(lean_object*, uint8_t);
uint8_t l_Lean_Kernel_isDiagnosticsEnabled(lean_object*);
lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(lean_object*, lean_object*);
lean_object* l_String_toName(lean_object*);
lean_object* l_Lean_Json_getObjVal_x3f(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1(lean_object*);
lean_object* l_Lean_Json_pretty(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(lean_object*, lean_object*);
uint8_t l_List_isEmpty___redArg(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t, lean_object*);
lean_object* l_Lean_Json_setObjVal_x21(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_LockObligation_doc(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(lean_object*);
lean_object* l_Lean_initSearchPath(lean_object*, lean_object*);
lean_object* l_Lean_findSysroot(lean_object*);
lean_object* l_Lean_Array_toJson___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(size_t, size_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedPosition_default;
lean_object* l_Lean_Json_getStr_x3f(lean_object*);
lean_object* l_Lean_Json_getObjValAs_x3f___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___redArg(lean_object*, lean_object*, size_t, size_t, lean_object*);
lean_object* l_Lean_Array_fromJson_x3f___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_instToJsonString___lam__0(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "propext"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__0_value),LEAN_SCALAR_PTR_LITERAL(53, 150, 49, 30, 125, 3, 39, 172)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "Quot"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "sound"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__2_value),LEAN_SCALAR_PTR_LITERAL(91, 127, 250, 116, 111, 99, 160, 200)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__3_value),LEAN_SCALAR_PTR_LITERAL(255, 255, 230, 69, 40, 79, 199, 28)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "Classical"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "choice"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__5_value),LEAN_SCALAR_PTR_LITERAL(40, 236, 220, 79, 38, 141, 161, 150)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__6_value),LEAN_SCALAR_PTR_LITERAL(76, 246, 154, 249, 193, 98, 251, 55)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__8_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms___closed__8_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0(lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "sorryAx"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__0_value),LEAN_SCALAR_PTR_LITERAL(196, 190, 164, 146, 38, 179, 69, 72)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__1_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0___boxed, .m_arity = 7, .m_num_fixed = 1, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "Except"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "ok"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__3_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4_value_aux_0 = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__2_value),LEAN_SCALAR_PTR_LITERAL(238, 113, 136, 33, 237, 151, 233, 210)}};
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4_value_aux_0),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__3_value),LEAN_SCALAR_PTR_LITERAL(74, 14, 41, 241, 190, 206, 243, 19)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__4_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*4 + 8, .m_other = 4, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__1_value),LEAN_SCALAR_PTR_LITERAL(1, 1, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__6_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__6_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "obligation"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__0_value),LEAN_SCALAR_PTR_LITERAL(18, 87, 19, 73, 128, 42, 191, 51)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "proof"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__0_value),LEAN_SCALAR_PTR_LITERAL(244, 102, 34, 179, 153, 11, 175, 136)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "model"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "label"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__0, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__2_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__1___boxed, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__3_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__2___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__4_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__3, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__5_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__4___boxed, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__6_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__5___boxed, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__7_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Id_instMonad___lam__6, .m_arity = 4, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__3_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__9_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 0, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__5_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__10_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__8_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "specs"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0(lean_object*, lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_String_toName, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_Json_getStr_x3f, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__1_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0, .m_arity = 3, .m_num_fixed = 2, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__2_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "spec"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "module"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_specsJson(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "column"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "lib"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_moduleFile_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lean"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0___redArg(lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unchecked(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Check_replayProblem_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "the kernel rejected "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 28, .m_capacity = 28, .m_length = 27, .m_data = " or a declaration it uses: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = ".lake"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "packages"};
static const lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__2_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0(lean_object*, uint8_t, lean_object*, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0(lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1(lean_object*, lean_object*, uint8_t, uint8_t, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2(uint8_t, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "Lean rejects the proof "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 45, .m_capacity = 45, .m_length = 44, .m_data = "the translated definition uses the instance "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = " from "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = " on standard types"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = " : "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = " is not defined"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__7_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_runs_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runs(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replaceable(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "not a function"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Nat"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Int"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "ofNat"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "cast"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1_value),LEAN_SCALAR_PTR_LITERAL(61, 25, 98, 154, 117, 127, 69, 97)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__0_value),LEAN_SCALAR_PTR_LITERAL(155, 221, 223, 104, 58, 13, 204, 158)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "Eq"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__2_value),LEAN_SCALAR_PTR_LITERAL(143, 37, 101, 248, 9, 246, 191, 223)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "<leanfran>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*0 + 24, .m_other = 0, .m_tag = 0}, .m_objs = {LEAN_SCALAR_PTR_LITERAL(0, 0, 0, 0, 0, 1, 1, 0),LEAN_SCALAR_PTR_LITERAL(1, 1, 0, 1, 1, 1, 2, 1),LEAN_SCALAR_PTR_LITERAL(1, 1, 1, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__1_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static uint64_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "_uniq"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__15_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__15_value),LEAN_SCALAR_PTR_LITERAL(237, 141, 162, 170, 202, 74, 55, 55)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__16_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__17_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__16_value),((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__17 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__17_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__18_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__18 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__18_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__25_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = "internal exception "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__25 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__25_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__26_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "internal exception #"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__26 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__26_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__27_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = " (unknown)"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__27 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__27_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 27, .m_capacity = 27, .m_length = 26, .m_data = "expected JSON array, got '"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--modules"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "<Name>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 47, .m_capacity = 47, .m_length = 46, .m_data = "Modules with the obligations and their proofs."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__2_value),LEAN_SCALAR_PTR_LITERAL(2, 1, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--obligations"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "<file>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 81, .m_capacity = 81, .m_length = 80, .m_data = "JSON array of {\"model\": <Lean name>, \"label\": <label>, \"specs\"\?: [<Lean name>]}."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__6_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__5_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__6_value),LEAN_SCALAR_PTR_LITERAL(1, 1, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "--rejected"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "<Name>=<file>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 101, .m_capacity = 101, .m_length = 100, .m_data = "Modules with proofs, and their files, that Lean rejects: those of their proofs without errors count."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__10_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__9_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__10_value),LEAN_SCALAR_PTR_LITERAL(2, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "--search-path"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "<dir>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__13_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__14_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "More .olean search directories."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__14 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__14_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__15_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__13_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__14_value),LEAN_SCALAR_PTR_LITERAL(2, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__15 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__15_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_options___closed__16_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*4, .m_other = 0, .m_tag = 246}, .m_size = 4, .m_capacity = 4, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__11_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__15_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options___closed__16 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__16_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_options = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__16_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_check_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_check___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_check___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_moduleNames(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_moduleNames___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "="};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 54, .m_capacity = 54, .m_length = 53, .m_data = "expected '--rejected <Name>=<file>', got '--rejected "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_run___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "leanfran --lang "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_run___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_run___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 19, .m_capacity = 19, .m_length = 18, .m_data = " obligations check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_run___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_command___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "obligations check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_command___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_command___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_command___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "Check the proofs of the obligations."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_command___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_command___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_command___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 229, .m_capacity = 229, .m_length = 228, .m_data = "Prints a JSON array of {\"model\", \"label\", \"status\", \"detail\"\?, \"axioms\"\?, \"file\"\?, \"line\"\?, \"column\"\?, \"specs\"\?}.\n\"specs\" has the {\"spec\", \"module\"} of the specs that the generated code may replace when the obligation is proved."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_command___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_command___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_command(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00Leanfran_Check_declarations_spec__4(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "_proof_"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2(lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_declarations___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_declarations___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_declarations___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_declarations(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_declarations___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "name"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "status"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "line"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "axioms"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "detail"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_Lean_instToJsonString___lam__0, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__0_value;
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0, .m_arity = 2, .m_num_fixed = 1, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__0_value)} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___closed__1_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2_once = LEAN_ONCE_CELL_INITIALIZER;
static size_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ":"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ": error: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)l_String_decEq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg(lean_object*, size_t, size_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2(lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0(lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 16, .m_capacity = 16, .m_length = 15, .m_data = " theorems check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__2_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "theorems check"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 94, .m_capacity = 94, .m_length = 93, .m_data = "Check that the theorems of Lean modules, and the proofs inside their definitions, are proved."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 32, .m_capacity = 32, .m_length = 31, .m_data = "Lean modules with the theorems."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__2_value),LEAN_SCALAR_PTR_LITERAL(2, 1, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "<value>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "text"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__5_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__6_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*2, .m_other = 0, .m_tag = 246}, .m_size = 2, .m_capacity = 2, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__5_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 24, .m_capacity = 24, .m_length = 23, .m_data = "The form of the output."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__8_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__1_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__4_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__6_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__7_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__8_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__9_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*3, .m_other = 0, .m_tag = 246}, .m_size = 3, .m_capacity = 3, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__3_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__9_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_options___closed__15_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__10_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 207, .m_capacity = 207, .m_length = 206, .m_data = "Prints each declaration that is not proved, as a line `<file>:<line>:<column>: error: <name>: <status>` or as an\nelement {\"module\", \"name\", \"status\", \"line\", \"column\", \"detail\"\?, \"axioms\"\?} of a JSON array."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__11_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0(lean_object* v___x_23_, uint8_t v___x_24_, lean_object* v_as_25_, size_t v_i_26_, size_t v_stop_27_){
_start:
{
uint8_t v___x_28_; 
v___x_28_ = lean_usize_dec_eq(v_i_26_, v_stop_27_);
if (v___x_28_ == 0)
{
lean_object* v___x_29_; uint8_t v___x_30_; uint8_t v___y_32_; lean_object* v___x_36_; uint8_t v___x_37_; 
v___x_29_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms));
v___x_30_ = 1;
v___x_36_ = lean_array_uget_borrowed(v_as_25_, v_i_26_);
v___x_37_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(v___x_29_, v___x_36_);
if (v___x_37_ == 0)
{
lean_object* v___x_38_; uint8_t v___x_39_; 
v___x_38_ = lean_unsigned_to_nat(0u);
v___x_39_ = lean_nat_dec_lt(v___x_38_, v___x_23_);
v___y_32_ = v___x_39_;
goto v___jp_31_;
}
else
{
v___y_32_ = v___x_24_;
goto v___jp_31_;
}
v___jp_31_:
{
if (v___y_32_ == 0)
{
size_t v___x_33_; size_t v___x_34_; 
v___x_33_ = ((size_t)1ULL);
v___x_34_ = lean_usize_add(v_i_26_, v___x_33_);
v_i_26_ = v___x_34_;
goto _start;
}
else
{
return v___x_30_;
}
}
}
else
{
uint8_t v___x_40_; 
v___x_40_ = 0;
return v___x_40_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0___boxed(lean_object* v___x_41_, lean_object* v___x_42_, lean_object* v_as_43_, lean_object* v_i_44_, lean_object* v_stop_45_){
_start:
{
uint8_t v___x_248__boxed_46_; size_t v_i_boxed_47_; size_t v_stop_boxed_48_; uint8_t v_res_49_; lean_object* v_r_50_; 
v___x_248__boxed_46_ = lean_unbox(v___x_42_);
v_i_boxed_47_ = lean_unbox_usize(v_i_44_);
lean_dec(v_i_44_);
v_stop_boxed_48_ = lean_unbox_usize(v_stop_45_);
lean_dec(v_stop_45_);
v_res_49_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0(v___x_41_, v___x_248__boxed_46_, v_as_43_, v_i_boxed_47_, v_stop_boxed_48_);
lean_dec_ref(v_as_43_);
lean_dec(v___x_41_);
v_r_50_ = lean_box(v_res_49_);
return v_r_50_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus(lean_object* v_axioms_54_){
_start:
{
lean_object* v___x_55_; uint8_t v___x_56_; 
v___x_55_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__1));
v___x_56_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(v_axioms_54_, v___x_55_);
if (v___x_56_ == 0)
{
lean_object* v___x_57_; lean_object* v___x_58_; uint8_t v___x_59_; 
v___x_57_ = lean_unsigned_to_nat(0u);
v___x_58_ = lean_array_get_size(v_axioms_54_);
v___x_59_ = lean_nat_dec_lt(v___x_57_, v___x_58_);
if (v___x_59_ == 0)
{
uint8_t v___x_60_; 
v___x_60_ = 0;
return v___x_60_;
}
else
{
if (v___x_59_ == 0)
{
uint8_t v___x_61_; 
v___x_61_ = 0;
return v___x_61_;
}
else
{
size_t v___x_62_; size_t v___x_63_; uint8_t v___x_64_; 
v___x_62_ = ((size_t)0ULL);
v___x_63_ = lean_usize_of_nat(v___x_58_);
v___x_64_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_axiomStatus_spec__0(v___x_58_, v___x_56_, v_axioms_54_, v___x_62_, v___x_63_);
if (v___x_64_ == 0)
{
uint8_t v___x_65_; 
v___x_65_ = 0;
return v___x_65_;
}
else
{
if (v___x_56_ == 0)
{
uint8_t v___x_66_; 
v___x_66_ = 2;
return v___x_66_;
}
else
{
uint8_t v___x_67_; 
v___x_67_ = 0;
return v___x_67_;
}
}
}
}
}
else
{
uint8_t v___x_68_; 
v___x_68_ = 1;
return v___x_68_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___boxed(lean_object* v_axioms_69_){
_start:
{
uint8_t v_res_70_; lean_object* v_r_71_; 
v_res_70_ = lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus(v_axioms_69_);
lean_dec_ref(v_axioms_69_);
v_r_71_ = lean_box(v_res_70_);
return v_r_71_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0(uint8_t v___x_72_, lean_object* v_x_73_, lean_object* v___y_74_, lean_object* v___y_75_, lean_object* v___y_76_, lean_object* v___y_77_){
_start:
{
lean_object* v___x_79_; lean_object* v___x_80_; 
v___x_79_ = lean_box(v___x_72_);
v___x_80_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_80_, 0, v___x_79_);
return v___x_80_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0___boxed(lean_object* v___x_81_, lean_object* v_x_82_, lean_object* v___y_83_, lean_object* v___y_84_, lean_object* v___y_85_, lean_object* v___y_86_, lean_object* v___y_87_){
_start:
{
uint8_t v___x_144__boxed_88_; lean_object* v_res_89_; 
v___x_144__boxed_88_ = lean_unbox(v___x_81_);
v_res_89_ = lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___lam__0(v___x_144__boxed_88_, v_x_82_, v___y_83_, v___y_84_, v___y_85_, v___y_86_);
lean_dec(v___y_86_);
lean_dec_ref(v___y_85_);
lean_dec(v___y_84_);
lean_dec_ref(v___y_83_);
lean_dec(v_x_82_);
return v_res_89_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName(lean_object* v_o_112_){
_start:
{
lean_object* v_label_113_; lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; lean_object* v___x_119_; 
v_label_113_ = lean_ctor_get(v_o_112_, 1);
v___x_114_ = lean_box(0);
v___x_115_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___closed__0));
v___x_116_ = lean_unsigned_to_nat(0u);
v___x_117_ = lean_box(0);
v___x_118_ = l_String_splitOnAux(v_label_113_, v___x_115_, v___x_116_, v___x_116_, v___x_116_, v___x_117_);
v___x_119_ = l_List_foldl___at___00Lean_moduleNameOfFileName_spec__0(v___x_114_, v___x_118_);
return v___x_119_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName___boxed(lean_object* v_o_120_){
_start:
{
lean_object* v_res_121_; 
v_res_121_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName(v_o_120_);
lean_dec_ref(v_o_120_);
return v_res_121_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement(lean_object* v_o_125_){
_start:
{
lean_object* v_model_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; 
v_model_126_ = lean_ctor_get(v_o_125_, 0);
v___x_127_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement___closed__1));
lean_inc(v_model_126_);
v___x_128_ = l_Lean_Name_append(v_model_126_, v___x_127_);
v___x_129_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName(v_o_125_);
lean_dec_ref(v_o_125_);
v___x_130_ = l_Lean_Name_append(v___x_128_, v___x_129_);
return v___x_130_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof(lean_object* v_o_134_){
_start:
{
lean_object* v_model_135_; lean_object* v___x_136_; lean_object* v___x_137_; lean_object* v___x_138_; lean_object* v___x_139_; 
v_model_135_ = lean_ctor_get(v_o_134_, 0);
v___x_136_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof___closed__1));
lean_inc(v_model_135_);
v___x_137_ = l_Lean_Name_append(v_model_135_, v___x_136_);
v___x_138_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_labelName(v_o_134_);
lean_dec_ref(v_o_134_);
v___x_139_ = l_Lean_Name_append(v___x_137_, v___x_138_);
return v___x_139_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0(lean_object* v___x_164_, lean_object* v___f_165_, lean_object* v_j_166_){
_start:
{
lean_object* v_specs_168_; lean_object* v___x_204_; lean_object* v___x_205_; 
v___x_204_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12));
lean_inc(v_j_166_);
v___x_205_ = l_Lean_Json_getObjVal_x3f(v_j_166_, v___x_204_);
if (lean_obj_tag(v___x_205_) == 0)
{
lean_object* v___x_206_; 
lean_dec_ref_known(v___x_205_, 1);
v___x_206_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v_specs_168_ = v___x_206_;
goto v___jp_167_;
}
else
{
lean_object* v_a_207_; lean_object* v___x_208_; 
v_a_207_ = lean_ctor_get(v___x_205_, 0);
lean_inc(v_a_207_);
lean_dec_ref_known(v___x_205_, 1);
lean_inc_ref(v___x_164_);
v___x_208_ = l_Lean_Array_fromJson_x3f___redArg(v___x_164_, v_a_207_);
if (lean_obj_tag(v___x_208_) == 0)
{
lean_object* v_a_209_; lean_object* v___x_211_; uint8_t v_isShared_212_; uint8_t v_isSharedCheck_216_; 
lean_dec(v_j_166_);
lean_dec_ref(v___f_165_);
lean_dec_ref(v___x_164_);
v_a_209_ = lean_ctor_get(v___x_208_, 0);
v_isSharedCheck_216_ = !lean_is_exclusive(v___x_208_);
if (v_isSharedCheck_216_ == 0)
{
v___x_211_ = v___x_208_;
v_isShared_212_ = v_isSharedCheck_216_;
goto v_resetjp_210_;
}
else
{
lean_inc(v_a_209_);
lean_dec(v___x_208_);
v___x_211_ = lean_box(0);
v_isShared_212_ = v_isSharedCheck_216_;
goto v_resetjp_210_;
}
v_resetjp_210_:
{
lean_object* v___x_214_; 
if (v_isShared_212_ == 0)
{
v___x_214_ = v___x_211_;
goto v_reusejp_213_;
}
else
{
lean_object* v_reuseFailAlloc_215_; 
v_reuseFailAlloc_215_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_215_, 0, v_a_209_);
v___x_214_ = v_reuseFailAlloc_215_;
goto v_reusejp_213_;
}
v_reusejp_213_:
{
return v___x_214_;
}
}
}
else
{
lean_object* v_a_217_; 
v_a_217_ = lean_ctor_get(v___x_208_, 0);
lean_inc(v_a_217_);
lean_dec_ref_known(v___x_208_, 1);
v_specs_168_ = v_a_217_;
goto v___jp_167_;
}
}
v___jp_167_:
{
lean_object* v___x_169_; lean_object* v___x_170_; 
v___x_169_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0));
lean_inc_ref(v___x_164_);
lean_inc(v_j_166_);
v___x_170_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_166_, v___x_164_, v___x_169_);
if (lean_obj_tag(v___x_170_) == 0)
{
lean_object* v_a_171_; lean_object* v___x_173_; uint8_t v_isShared_174_; uint8_t v_isSharedCheck_178_; 
lean_dec_ref(v_specs_168_);
lean_dec(v_j_166_);
lean_dec_ref(v___f_165_);
lean_dec_ref(v___x_164_);
v_a_171_ = lean_ctor_get(v___x_170_, 0);
v_isSharedCheck_178_ = !lean_is_exclusive(v___x_170_);
if (v_isSharedCheck_178_ == 0)
{
v___x_173_ = v___x_170_;
v_isShared_174_ = v_isSharedCheck_178_;
goto v_resetjp_172_;
}
else
{
lean_inc(v_a_171_);
lean_dec(v___x_170_);
v___x_173_ = lean_box(0);
v_isShared_174_ = v_isSharedCheck_178_;
goto v_resetjp_172_;
}
v_resetjp_172_:
{
lean_object* v___x_176_; 
if (v_isShared_174_ == 0)
{
v___x_176_ = v___x_173_;
goto v_reusejp_175_;
}
else
{
lean_object* v_reuseFailAlloc_177_; 
v_reuseFailAlloc_177_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_177_, 0, v_a_171_);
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
lean_object* v_a_179_; lean_object* v___x_180_; lean_object* v___x_181_; 
v_a_179_ = lean_ctor_get(v___x_170_, 0);
lean_inc(v_a_179_);
lean_dec_ref_known(v___x_170_, 1);
v___x_180_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__1));
v___x_181_ = l_Lean_Json_getObjValAs_x3f___redArg(v_j_166_, v___x_164_, v___x_180_);
if (lean_obj_tag(v___x_181_) == 0)
{
lean_object* v_a_182_; lean_object* v___x_184_; uint8_t v_isShared_185_; uint8_t v_isSharedCheck_189_; 
lean_dec(v_a_179_);
lean_dec_ref(v_specs_168_);
lean_dec_ref(v___f_165_);
v_a_182_ = lean_ctor_get(v___x_181_, 0);
v_isSharedCheck_189_ = !lean_is_exclusive(v___x_181_);
if (v_isSharedCheck_189_ == 0)
{
v___x_184_ = v___x_181_;
v_isShared_185_ = v_isSharedCheck_189_;
goto v_resetjp_183_;
}
else
{
lean_inc(v_a_182_);
lean_dec(v___x_181_);
v___x_184_ = lean_box(0);
v_isShared_185_ = v_isSharedCheck_189_;
goto v_resetjp_183_;
}
v_resetjp_183_:
{
lean_object* v___x_187_; 
if (v_isShared_185_ == 0)
{
v___x_187_ = v___x_184_;
goto v_reusejp_186_;
}
else
{
lean_object* v_reuseFailAlloc_188_; 
v_reuseFailAlloc_188_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_188_, 0, v_a_182_);
v___x_187_ = v_reuseFailAlloc_188_;
goto v_reusejp_186_;
}
v_reusejp_186_:
{
return v___x_187_;
}
}
}
else
{
lean_object* v_a_190_; lean_object* v___x_192_; uint8_t v_isShared_193_; uint8_t v_isSharedCheck_203_; 
v_a_190_ = lean_ctor_get(v___x_181_, 0);
v_isSharedCheck_203_ = !lean_is_exclusive(v___x_181_);
if (v_isSharedCheck_203_ == 0)
{
v___x_192_ = v___x_181_;
v_isShared_193_ = v_isSharedCheck_203_;
goto v_resetjp_191_;
}
else
{
lean_inc(v_a_190_);
lean_dec(v___x_181_);
v___x_192_ = lean_box(0);
v_isShared_193_ = v_isSharedCheck_203_;
goto v_resetjp_191_;
}
v_resetjp_191_:
{
lean_object* v___x_194_; lean_object* v___x_195_; size_t v_sz_196_; size_t v___x_197_; lean_object* v___x_198_; lean_object* v___x_199_; lean_object* v___x_201_; 
v___x_194_ = l_String_toName(v_a_179_);
v___x_195_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__11));
v_sz_196_ = lean_array_size(v_specs_168_);
v___x_197_ = ((size_t)0ULL);
v___x_198_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___redArg(v___x_195_, v___f_165_, v_sz_196_, v___x_197_, v_specs_168_);
v___x_199_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_199_, 0, v___x_194_);
lean_ctor_set(v___x_199_, 1, v_a_190_);
lean_ctor_set(v___x_199_, 2, v___x_198_);
if (v_isShared_193_ == 0)
{
lean_ctor_set(v___x_192_, 0, v___x_199_);
v___x_201_ = v___x_192_;
goto v_reusejp_200_;
}
else
{
lean_object* v_reuseFailAlloc_202_; 
v_reuseFailAlloc_202_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_202_, 0, v___x_199_);
v___x_201_ = v_reuseFailAlloc_202_;
goto v_reusejp_200_;
}
v_reusejp_200_:
{
return v___x_201_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0(size_t v_sz_226_, size_t v_i_227_, lean_object* v_bs_228_){
_start:
{
uint8_t v___x_229_; 
v___x_229_ = lean_usize_dec_lt(v_i_227_, v_sz_226_);
if (v___x_229_ == 0)
{
return v_bs_228_;
}
else
{
lean_object* v_v_230_; lean_object* v_fst_231_; lean_object* v_snd_232_; lean_object* v___x_234_; uint8_t v_isShared_235_; uint8_t v_isSharedCheck_256_; 
v_v_230_ = lean_array_uget(v_bs_228_, v_i_227_);
v_fst_231_ = lean_ctor_get(v_v_230_, 0);
v_snd_232_ = lean_ctor_get(v_v_230_, 1);
v_isSharedCheck_256_ = !lean_is_exclusive(v_v_230_);
if (v_isSharedCheck_256_ == 0)
{
v___x_234_ = v_v_230_;
v_isShared_235_ = v_isSharedCheck_256_;
goto v_resetjp_233_;
}
else
{
lean_inc(v_snd_232_);
lean_inc(v_fst_231_);
lean_dec(v_v_230_);
v___x_234_ = lean_box(0);
v_isShared_235_ = v_isSharedCheck_256_;
goto v_resetjp_233_;
}
v_resetjp_233_:
{
lean_object* v___x_236_; lean_object* v_bs_x27_237_; lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_240_; lean_object* v___x_242_; 
v___x_236_ = lean_unsigned_to_nat(0u);
v_bs_x27_237_ = lean_array_uset(v_bs_228_, v_i_227_, v___x_236_);
v___x_238_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__0));
v___x_239_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_fst_231_, v___x_229_);
v___x_240_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_240_, 0, v___x_239_);
if (v_isShared_235_ == 0)
{
lean_ctor_set(v___x_234_, 1, v___x_240_);
lean_ctor_set(v___x_234_, 0, v___x_238_);
v___x_242_ = v___x_234_;
goto v_reusejp_241_;
}
else
{
lean_object* v_reuseFailAlloc_255_; 
v_reuseFailAlloc_255_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_255_, 0, v___x_238_);
lean_ctor_set(v_reuseFailAlloc_255_, 1, v___x_240_);
v___x_242_ = v_reuseFailAlloc_255_;
goto v_reusejp_241_;
}
v_reusejp_241_:
{
lean_object* v___x_243_; lean_object* v___x_244_; lean_object* v___x_245_; lean_object* v___x_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; lean_object* v___x_250_; size_t v___x_251_; size_t v___x_252_; lean_object* v___x_253_; 
v___x_243_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1));
v___x_244_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_snd_232_, v___x_229_);
v___x_245_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_245_, 0, v___x_244_);
v___x_246_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_246_, 0, v___x_243_);
lean_ctor_set(v___x_246_, 1, v___x_245_);
v___x_247_ = lean_box(0);
v___x_248_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_248_, 0, v___x_246_);
lean_ctor_set(v___x_248_, 1, v___x_247_);
v___x_249_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_249_, 0, v___x_242_);
lean_ctor_set(v___x_249_, 1, v___x_248_);
v___x_250_ = l_Lean_Json_mkObj(v___x_249_);
lean_dec_ref_known(v___x_249_, 2);
v___x_251_ = ((size_t)1ULL);
v___x_252_ = lean_usize_add(v_i_227_, v___x_251_);
v___x_253_ = lean_array_uset(v_bs_x27_237_, v_i_227_, v___x_250_);
v_i_227_ = v___x_252_;
v_bs_228_ = v___x_253_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___boxed(lean_object* v_sz_257_, lean_object* v_i_258_, lean_object* v_bs_259_){
_start:
{
size_t v_sz_boxed_260_; size_t v_i_boxed_261_; lean_object* v_res_262_; 
v_sz_boxed_260_ = lean_unbox_usize(v_sz_257_);
lean_dec(v_sz_257_);
v_i_boxed_261_ = lean_unbox_usize(v_i_258_);
lean_dec(v_i_258_);
v_res_262_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0(v_sz_boxed_260_, v_i_boxed_261_, v_bs_259_);
return v_res_262_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_specsJson(lean_object* v_specs_263_){
_start:
{
size_t v_sz_264_; size_t v___x_265_; lean_object* v___x_266_; lean_object* v___x_267_; 
v_sz_264_ = lean_array_size(v_specs_263_);
v___x_265_ = ((size_t)0ULL);
v___x_266_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0(v_sz_264_, v___x_265_, v_specs_263_);
v___x_267_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00__private_Leanfran_Embed_Types_0__Leanfran_Embed_Settings_hashWith_spec__0(v___x_266_);
return v___x_267_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0(lean_object* v_j_269_){
_start:
{
lean_object* v_model_270_; lean_object* v_obligation_271_; lean_object* v_column_272_; lean_object* v_specs_273_; lean_object* v___y_275_; lean_object* v___x_283_; lean_object* v___x_284_; lean_object* v___x_285_; uint8_t v___x_286_; lean_object* v___x_287_; lean_object* v___x_288_; lean_object* v_json_289_; lean_object* v___x_290_; lean_object* v___x_291_; uint8_t v___x_292_; 
v_model_270_ = lean_ctor_get(v_j_269_, 0);
lean_inc(v_model_270_);
v_obligation_271_ = lean_ctor_get(v_j_269_, 1);
lean_inc_ref_n(v_obligation_271_, 2);
v_column_272_ = lean_ctor_get(v_j_269_, 2);
lean_inc(v_column_272_);
v_specs_273_ = lean_ctor_get(v_j_269_, 3);
lean_inc_ref(v_specs_273_);
lean_dec_ref(v_j_269_);
v___x_283_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockObligation_doc(v_obligation_271_);
v___x_284_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v___x_283_);
v___x_285_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0));
v___x_286_ = 1;
v___x_287_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_model_270_, v___x_286_);
v___x_288_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_288_, 0, v___x_287_);
v_json_289_ = l_Lean_Json_setObjVal_x21(v___x_284_, v___x_285_, v___x_288_);
v___x_290_ = lean_array_get_size(v_specs_273_);
v___x_291_ = lean_unsigned_to_nat(0u);
v___x_292_ = lean_nat_dec_eq(v___x_290_, v___x_291_);
if (v___x_292_ == 0)
{
lean_object* v___x_293_; lean_object* v___x_294_; lean_object* v___x_295_; 
v___x_293_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12));
v___x_294_ = lp_leanfran_x2dcpp_Leanfran_Check_specsJson(v_specs_273_);
v___x_295_ = l_Lean_Json_setObjVal_x21(v_json_289_, v___x_293_, v___x_294_);
v___y_275_ = v___x_295_;
goto v___jp_274_;
}
else
{
lean_dec_ref(v_specs_273_);
v___y_275_ = v_json_289_;
goto v___jp_274_;
}
v___jp_274_:
{
lean_object* v_line_276_; lean_object* v___x_277_; uint8_t v___x_278_; 
v_line_276_ = lean_ctor_get(v_obligation_271_, 4);
lean_inc(v_line_276_);
lean_dec_ref(v_obligation_271_);
v___x_277_ = lean_unsigned_to_nat(0u);
v___x_278_ = lean_nat_dec_eq(v_line_276_, v___x_277_);
lean_dec(v_line_276_);
if (v___x_278_ == 0)
{
lean_object* v___x_279_; lean_object* v___x_280_; lean_object* v___x_281_; lean_object* v___x_282_; 
v___x_279_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0));
v___x_280_ = l_Lean_JsonNumber_fromNat(v_column_272_);
v___x_281_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_281_, 0, v___x_280_);
v___x_282_ = l_Lean_Json_setObjVal_x21(v___y_275_, v___x_279_, v___x_281_);
return v___x_282_;
}
else
{
lean_dec(v_column_272_);
return v___y_275_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0(lean_object* v_lib_298_, lean_object* v_as_299_, size_t v_i_300_, size_t v_stop_301_, lean_object* v_b_302_){
_start:
{
lean_object* v_a_305_; uint8_t v___x_309_; 
v___x_309_ = lean_usize_dec_eq(v_i_300_, v_stop_301_);
if (v___x_309_ == 0)
{
lean_object* v___x_310_; lean_object* v___x_311_; 
v___x_310_ = lean_array_uget_borrowed(v_as_299_, v_i_300_);
lean_inc(v___x_310_);
v___x_311_ = l_Lean_findOLean(v___x_310_);
if (lean_obj_tag(v___x_311_) == 0)
{
lean_object* v_a_312_; lean_object* v___x_313_; lean_object* v___x_314_; uint8_t v___x_315_; 
v_a_312_ = lean_ctor_get(v___x_311_, 0);
lean_inc(v_a_312_);
lean_dec_ref_known(v___x_311_, 1);
v___x_313_ = lean_string_utf8_byte_size(v_a_312_);
v___x_314_ = lean_string_utf8_byte_size(v_lib_298_);
v___x_315_ = lean_nat_dec_le(v___x_314_, v___x_313_);
if (v___x_315_ == 0)
{
lean_dec(v_a_312_);
v_a_305_ = v_b_302_;
goto v___jp_304_;
}
else
{
lean_object* v___x_316_; uint8_t v___x_317_; 
v___x_316_ = lean_unsigned_to_nat(0u);
v___x_317_ = lean_string_memcmp(v_a_312_, v_lib_298_, v___x_316_, v___x_316_, v___x_314_);
lean_dec(v_a_312_);
if (v___x_317_ == 0)
{
v_a_305_ = v_b_302_;
goto v___jp_304_;
}
else
{
lean_object* v___x_318_; 
lean_inc(v___x_310_);
v___x_318_ = lean_array_push(v_b_302_, v___x_310_);
v_a_305_ = v___x_318_;
goto v___jp_304_;
}
}
}
else
{
lean_object* v_a_319_; lean_object* v___x_321_; uint8_t v_isShared_322_; uint8_t v_isSharedCheck_326_; 
lean_dec_ref(v_b_302_);
v_a_319_ = lean_ctor_get(v___x_311_, 0);
v_isSharedCheck_326_ = !lean_is_exclusive(v___x_311_);
if (v_isSharedCheck_326_ == 0)
{
v___x_321_ = v___x_311_;
v_isShared_322_ = v_isSharedCheck_326_;
goto v_resetjp_320_;
}
else
{
lean_inc(v_a_319_);
lean_dec(v___x_311_);
v___x_321_ = lean_box(0);
v_isShared_322_ = v_isSharedCheck_326_;
goto v_resetjp_320_;
}
v_resetjp_320_:
{
lean_object* v___x_324_; 
if (v_isShared_322_ == 0)
{
v___x_324_ = v___x_321_;
goto v_reusejp_323_;
}
else
{
lean_object* v_reuseFailAlloc_325_; 
v_reuseFailAlloc_325_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_325_, 0, v_a_319_);
v___x_324_ = v_reuseFailAlloc_325_;
goto v_reusejp_323_;
}
v_reusejp_323_:
{
return v___x_324_;
}
}
}
}
else
{
lean_object* v___x_327_; 
v___x_327_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_327_, 0, v_b_302_);
return v___x_327_;
}
v___jp_304_:
{
size_t v___x_306_; size_t v___x_307_; 
v___x_306_ = ((size_t)1ULL);
v___x_307_ = lean_usize_add(v_i_300_, v___x_306_);
v_i_300_ = v___x_307_;
v_b_302_ = v_a_305_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0___boxed(lean_object* v_lib_328_, lean_object* v_as_329_, lean_object* v_i_330_, lean_object* v_stop_331_, lean_object* v_b_332_, lean_object* v___y_333_){
_start:
{
size_t v_i_boxed_334_; size_t v_stop_boxed_335_; lean_object* v_res_336_; 
v_i_boxed_334_ = lean_unbox_usize(v_i_330_);
lean_dec(v_i_330_);
v_stop_boxed_335_ = lean_unbox_usize(v_stop_331_);
lean_dec(v_stop_331_);
v_res_336_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0(v_lib_328_, v_as_329_, v_i_boxed_334_, v_stop_boxed_335_, v_b_332_);
lean_dec_ref(v_as_329_);
lean_dec_ref(v_lib_328_);
return v_res_336_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new(lean_object* v_policy_344_, lean_object* v_sysroot_345_, lean_object* v_env_346_, lean_object* v_rejected_347_){
_start:
{
lean_object* v___y_350_; lean_object* v___y_351_; lean_object* v___y_352_; lean_object* v___y_353_; lean_object* v___x_356_; lean_object* v___x_357_; lean_object* v___x_358_; lean_object* v___y_360_; lean_object* v___y_361_; lean_object* v_a_394_; lean_object* v___y_398_; lean_object* v___x_408_; lean_object* v___x_409_; uint8_t v___x_410_; 
v___x_356_ = l_Lean_Environment_header(v_env_346_);
v___x_357_ = l_Lean_EnvironmentHeader_moduleNames(v___x_356_);
v___x_358_ = lean_unsigned_to_nat(0u);
v___x_408_ = lean_array_get_size(v___x_357_);
v___x_409_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
v___x_410_ = lean_nat_dec_lt(v___x_358_, v___x_408_);
if (v___x_410_ == 0)
{
lean_dec_ref(v___x_357_);
lean_dec_ref(v_sysroot_345_);
v_a_394_ = v___x_409_;
goto v___jp_393_;
}
else
{
lean_object* v___x_411_; lean_object* v___x_412_; lean_object* v___x_413_; lean_object* v___x_414_; lean_object* v___x_415_; lean_object* v_lib_416_; uint8_t v___x_417_; 
v___x_411_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__2));
v___x_412_ = l_System_FilePath_join(v_sysroot_345_, v___x_411_);
v___x_413_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3));
v___x_414_ = l_System_FilePath_join(v___x_412_, v___x_413_);
v___x_415_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__4));
v_lib_416_ = lean_string_append(v___x_414_, v___x_415_);
v___x_417_ = lean_nat_dec_le(v___x_408_, v___x_408_);
if (v___x_417_ == 0)
{
if (v___x_410_ == 0)
{
lean_dec_ref(v_lib_416_);
lean_dec_ref(v___x_357_);
v_a_394_ = v___x_409_;
goto v___jp_393_;
}
else
{
size_t v___x_418_; size_t v___x_419_; lean_object* v___x_420_; 
v___x_418_ = ((size_t)0ULL);
v___x_419_ = lean_usize_of_nat(v___x_408_);
v___x_420_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0(v_lib_416_, v___x_357_, v___x_418_, v___x_419_, v___x_409_);
lean_dec_ref(v___x_357_);
lean_dec_ref(v_lib_416_);
v___y_398_ = v___x_420_;
goto v___jp_397_;
}
}
else
{
size_t v___x_421_; size_t v___x_422_; lean_object* v___x_423_; 
v___x_421_ = ((size_t)0ULL);
v___x_422_ = lean_usize_of_nat(v___x_408_);
v___x_423_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_Judge_new_spec__0(v_lib_416_, v___x_357_, v___x_421_, v___x_422_, v___x_409_);
lean_dec_ref(v___x_357_);
lean_dec_ref(v_lib_416_);
v___y_398_ = v___x_423_;
goto v___jp_397_;
}
}
v___jp_349_:
{
lean_object* v___x_354_; lean_object* v___x_355_; 
v___x_354_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_354_, 0, v_policy_344_);
lean_ctor_set(v___x_354_, 1, v___y_353_);
lean_ctor_set(v___x_354_, 2, v_rejected_347_);
lean_ctor_set(v___x_354_, 3, v___y_352_);
lean_ctor_set(v___x_354_, 4, v___y_350_);
lean_ctor_set(v___x_354_, 5, v___y_351_);
v___x_355_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_355_, 0, v___x_354_);
return v___x_355_;
}
v___jp_359_:
{
size_t v_sz_362_; size_t v___x_363_; lean_object* v___x_364_; lean_object* v___x_365_; uint32_t v___x_366_; lean_object* v___x_367_; uint8_t v___x_368_; uint8_t v___x_369_; lean_object* v___x_370_; lean_object* v___x_371_; 
v_sz_362_ = lean_array_size(v___y_361_);
v___x_363_ = ((size_t)0ULL);
v___x_364_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(v_sz_362_, v___x_363_, v___y_361_);
v___x_365_ = l_Lean_Options_empty;
v___x_366_ = 0;
v___x_367_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__0));
v___x_368_ = 0;
v___x_369_ = 2;
v___x_370_ = lean_box(1);
v___x_371_ = l_Lean_importModules(v___x_364_, v___x_365_, v___x_366_, v___x_367_, v___x_368_, v___x_368_, v___x_369_, v___x_370_);
if (lean_obj_tag(v___x_371_) == 0)
{
lean_object* v_a_372_; lean_object* v___x_373_; lean_object* v___x_374_; lean_object* v___x_375_; lean_object* v___x_376_; lean_object* v___x_377_; lean_object* v___x_378_; uint8_t v___x_379_; 
v_a_372_ = lean_ctor_get(v___x_371_, 0);
lean_inc(v_a_372_);
lean_dec_ref_known(v___x_371_, 1);
v___x_373_ = lean_elab_environment_to_kernel_env(v_a_372_);
v___x_374_ = lean_st_mk_ref(v___x_373_);
v___x_375_ = lean_box(0);
v___x_376_ = lean_st_mk_ref(v___x_375_);
v___x_377_ = lean_st_mk_ref(v___x_370_);
v___x_378_ = lean_array_get_size(v___y_360_);
v___x_379_ = lean_nat_dec_lt(v___x_358_, v___x_378_);
if (v___x_379_ == 0)
{
lean_dec_ref(v___y_360_);
v___y_350_ = v___x_376_;
v___y_351_ = v___x_377_;
v___y_352_ = v___x_374_;
v___y_353_ = v___x_370_;
goto v___jp_349_;
}
else
{
uint8_t v___x_380_; 
v___x_380_ = lean_nat_dec_le(v___x_378_, v___x_378_);
if (v___x_380_ == 0)
{
if (v___x_379_ == 0)
{
lean_dec_ref(v___y_360_);
v___y_350_ = v___x_376_;
v___y_351_ = v___x_377_;
v___y_352_ = v___x_374_;
v___y_353_ = v___x_370_;
goto v___jp_349_;
}
else
{
size_t v___x_381_; lean_object* v___x_382_; 
v___x_381_ = lean_usize_of_nat(v___x_378_);
v___x_382_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v___y_360_, v___x_363_, v___x_381_, v___x_370_);
lean_dec_ref(v___y_360_);
v___y_350_ = v___x_376_;
v___y_351_ = v___x_377_;
v___y_352_ = v___x_374_;
v___y_353_ = v___x_382_;
goto v___jp_349_;
}
}
else
{
size_t v___x_383_; lean_object* v___x_384_; 
v___x_383_ = lean_usize_of_nat(v___x_378_);
v___x_384_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v___y_360_, v___x_363_, v___x_383_, v___x_370_);
lean_dec_ref(v___y_360_);
v___y_350_ = v___x_376_;
v___y_351_ = v___x_377_;
v___y_352_ = v___x_374_;
v___y_353_ = v___x_384_;
goto v___jp_349_;
}
}
}
else
{
lean_object* v_a_385_; lean_object* v___x_387_; uint8_t v_isShared_388_; uint8_t v_isSharedCheck_392_; 
lean_dec_ref(v___y_360_);
lean_dec(v_rejected_347_);
lean_dec_ref(v_policy_344_);
v_a_385_ = lean_ctor_get(v___x_371_, 0);
v_isSharedCheck_392_ = !lean_is_exclusive(v___x_371_);
if (v_isSharedCheck_392_ == 0)
{
v___x_387_ = v___x_371_;
v_isShared_388_ = v_isSharedCheck_392_;
goto v_resetjp_386_;
}
else
{
lean_inc(v_a_385_);
lean_dec(v___x_371_);
v___x_387_ = lean_box(0);
v_isShared_388_ = v_isSharedCheck_392_;
goto v_resetjp_386_;
}
v_resetjp_386_:
{
lean_object* v___x_390_; 
if (v_isShared_388_ == 0)
{
v___x_390_ = v___x_387_;
goto v_reusejp_389_;
}
else
{
lean_object* v_reuseFailAlloc_391_; 
v_reuseFailAlloc_391_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_391_, 0, v_a_385_);
v___x_390_ = v_reuseFailAlloc_391_;
goto v_reusejp_389_;
}
v_reusejp_389_:
{
return v___x_390_;
}
}
}
}
v___jp_393_:
{
uint8_t v_replay_395_; 
v_replay_395_ = lean_ctor_get_uint8(v_policy_344_, sizeof(void*)*4);
if (v_replay_395_ == 0)
{
lean_object* v___x_396_; 
v___x_396_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
v___y_360_ = v_a_394_;
v___y_361_ = v___x_396_;
goto v___jp_359_;
}
else
{
lean_inc_ref(v_a_394_);
v___y_360_ = v_a_394_;
v___y_361_ = v_a_394_;
goto v___jp_359_;
}
}
v___jp_397_:
{
if (lean_obj_tag(v___y_398_) == 0)
{
lean_object* v_a_399_; 
v_a_399_ = lean_ctor_get(v___y_398_, 0);
lean_inc(v_a_399_);
lean_dec_ref_known(v___y_398_, 1);
v_a_394_ = v_a_399_;
goto v___jp_393_;
}
else
{
lean_object* v_a_400_; lean_object* v___x_402_; uint8_t v_isShared_403_; uint8_t v_isSharedCheck_407_; 
lean_dec(v_rejected_347_);
lean_dec_ref(v_policy_344_);
v_a_400_ = lean_ctor_get(v___y_398_, 0);
v_isSharedCheck_407_ = !lean_is_exclusive(v___y_398_);
if (v_isSharedCheck_407_ == 0)
{
v___x_402_ = v___y_398_;
v_isShared_403_ = v_isSharedCheck_407_;
goto v_resetjp_401_;
}
else
{
lean_inc(v_a_400_);
lean_dec(v___y_398_);
v___x_402_ = lean_box(0);
v_isShared_403_ = v_isSharedCheck_407_;
goto v_resetjp_401_;
}
v_resetjp_401_:
{
lean_object* v___x_405_; 
if (v_isShared_403_ == 0)
{
v___x_405_ = v___x_402_;
goto v_reusejp_404_;
}
else
{
lean_object* v_reuseFailAlloc_406_; 
v_reuseFailAlloc_406_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_406_, 0, v_a_400_);
v___x_405_ = v_reuseFailAlloc_406_;
goto v_reusejp_404_;
}
v_reusejp_404_:
{
return v___x_405_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___boxed(lean_object* v_policy_424_, lean_object* v_sysroot_425_, lean_object* v_env_426_, lean_object* v_rejected_427_, lean_object* v_a_428_){
_start:
{
lean_object* v_res_429_; 
v_res_429_ = lp_leanfran_x2dcpp_Leanfran_Check_Judge_new(v_policy_424_, v_sysroot_425_, v_env_426_, v_rejected_427_);
lean_dec_ref(v_env_426_);
return v_res_429_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(lean_object* v_env_430_, lean_object* v_n_431_){
_start:
{
lean_object* v___x_432_; 
v___x_432_ = l_Lean_Environment_getModuleIdxFor_x3f(v_env_430_, v_n_431_);
if (lean_obj_tag(v___x_432_) == 0)
{
lean_object* v___x_433_; 
v___x_433_ = lean_box(0);
return v___x_433_;
}
else
{
lean_object* v_val_434_; lean_object* v___x_436_; uint8_t v_isShared_437_; uint8_t v_isSharedCheck_445_; 
v_val_434_ = lean_ctor_get(v___x_432_, 0);
v_isSharedCheck_445_ = !lean_is_exclusive(v___x_432_);
if (v_isSharedCheck_445_ == 0)
{
v___x_436_ = v___x_432_;
v_isShared_437_ = v_isSharedCheck_445_;
goto v_resetjp_435_;
}
else
{
lean_inc(v_val_434_);
lean_dec(v___x_432_);
v___x_436_ = lean_box(0);
v_isShared_437_ = v_isSharedCheck_445_;
goto v_resetjp_435_;
}
v_resetjp_435_:
{
lean_object* v___x_438_; lean_object* v___x_439_; lean_object* v___x_440_; lean_object* v___x_441_; lean_object* v___x_443_; 
v___x_438_ = lean_box(0);
v___x_439_ = l_Lean_Environment_header(v_env_430_);
v___x_440_ = l_Lean_EnvironmentHeader_moduleNames(v___x_439_);
v___x_441_ = lean_array_get(v___x_438_, v___x_440_, v_val_434_);
lean_dec(v_val_434_);
lean_dec_ref(v___x_440_);
if (v_isShared_437_ == 0)
{
lean_ctor_set(v___x_436_, 0, v___x_441_);
v___x_443_ = v___x_436_;
goto v_reusejp_442_;
}
else
{
lean_object* v_reuseFailAlloc_444_; 
v_reuseFailAlloc_444_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_444_, 0, v___x_441_);
v___x_443_ = v_reuseFailAlloc_444_;
goto v_reusejp_442_;
}
v_reusejp_442_:
{
return v___x_443_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf___boxed(lean_object* v_env_446_, lean_object* v_n_447_){
_start:
{
lean_object* v_res_448_; 
v_res_448_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_446_, v_n_447_);
lean_dec(v_n_447_);
lean_dec_ref(v_env_446_);
return v_res_448_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0(lean_object* v_module_449_, lean_object* v_as_450_, size_t v_i_451_, size_t v_stop_452_){
_start:
{
uint8_t v___x_453_; 
v___x_453_ = lean_usize_dec_eq(v_i_451_, v_stop_452_);
if (v___x_453_ == 0)
{
lean_object* v___x_454_; uint8_t v___x_455_; 
v___x_454_ = lean_array_uget_borrowed(v_as_450_, v_i_451_);
v___x_455_ = l_Lean_Name_isPrefixOf(v___x_454_, v_module_449_);
if (v___x_455_ == 0)
{
size_t v___x_456_; size_t v___x_457_; 
v___x_456_ = ((size_t)1ULL);
v___x_457_ = lean_usize_add(v_i_451_, v___x_456_);
v_i_451_ = v___x_457_;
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
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0___boxed(lean_object* v_module_460_, lean_object* v_as_461_, lean_object* v_i_462_, lean_object* v_stop_463_){
_start:
{
size_t v_i_boxed_464_; size_t v_stop_boxed_465_; uint8_t v_res_466_; lean_object* v_r_467_; 
v_i_boxed_464_ = lean_unbox_usize(v_i_462_);
lean_dec(v_i_462_);
v_stop_boxed_465_ = lean_unbox_usize(v_stop_463_);
lean_dec(v_stop_463_);
v_res_466_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0(v_module_460_, v_as_461_, v_i_boxed_464_, v_stop_boxed_465_);
lean_dec_ref(v_as_461_);
lean_dec(v_module_460_);
v_r_467_ = lean_box(v_res_466_);
return v_r_467_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(lean_object* v_prefixes_468_, lean_object* v_module_469_){
_start:
{
lean_object* v___x_470_; lean_object* v___x_471_; uint8_t v___x_472_; 
v___x_470_ = lean_unsigned_to_nat(0u);
v___x_471_ = lean_array_get_size(v_prefixes_468_);
v___x_472_ = lean_nat_dec_lt(v___x_470_, v___x_471_);
if (v___x_472_ == 0)
{
return v___x_472_;
}
else
{
if (v___x_472_ == 0)
{
return v___x_472_;
}
else
{
size_t v___x_473_; size_t v___x_474_; uint8_t v___x_475_; 
v___x_473_ = ((size_t)0ULL);
v___x_474_ = lean_usize_of_nat(v___x_471_);
v___x_475_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Leanfran_Check_0__Leanfran_Check_within_spec__0(v_module_469_, v_prefixes_468_, v___x_473_, v___x_474_);
return v___x_475_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within___boxed(lean_object* v_prefixes_476_, lean_object* v_module_477_){
_start:
{
uint8_t v_res_478_; lean_object* v_r_479_; 
v_res_478_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_prefixes_476_, v_module_477_);
lean_dec(v_module_477_);
lean_dec_ref(v_prefixes_476_);
v_r_479_ = lean_box(v_res_478_);
return v_r_479_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_moduleFile_spec__0(lean_object* v_a_480_, lean_object* v_a_481_){
_start:
{
if (lean_obj_tag(v_a_480_) == 0)
{
lean_object* v___x_482_; 
v___x_482_ = l_List_reverse___redArg(v_a_481_);
return v___x_482_;
}
else
{
lean_object* v_head_483_; lean_object* v_tail_484_; lean_object* v___x_486_; uint8_t v_isShared_487_; uint8_t v_isSharedCheck_494_; 
v_head_483_ = lean_ctor_get(v_a_480_, 0);
v_tail_484_ = lean_ctor_get(v_a_480_, 1);
v_isSharedCheck_494_ = !lean_is_exclusive(v_a_480_);
if (v_isSharedCheck_494_ == 0)
{
v___x_486_ = v_a_480_;
v_isShared_487_ = v_isSharedCheck_494_;
goto v_resetjp_485_;
}
else
{
lean_inc(v_tail_484_);
lean_inc(v_head_483_);
lean_dec(v_a_480_);
v___x_486_ = lean_box(0);
v_isShared_487_ = v_isSharedCheck_494_;
goto v_resetjp_485_;
}
v_resetjp_485_:
{
uint8_t v___x_488_; lean_object* v___x_489_; lean_object* v___x_491_; 
v___x_488_ = 1;
v___x_489_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_head_483_, v___x_488_);
if (v_isShared_487_ == 0)
{
lean_ctor_set(v___x_486_, 1, v_a_481_);
lean_ctor_set(v___x_486_, 0, v___x_489_);
v___x_491_ = v___x_486_;
goto v_reusejp_490_;
}
else
{
lean_object* v_reuseFailAlloc_493_; 
v_reuseFailAlloc_493_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_493_, 0, v___x_489_);
lean_ctor_set(v_reuseFailAlloc_493_, 1, v_a_481_);
v___x_491_ = v_reuseFailAlloc_493_;
goto v_reusejp_490_;
}
v_reusejp_490_:
{
v_a_480_ = v_tail_484_;
v_a_481_ = v___x_491_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile(lean_object* v_module_496_){
_start:
{
lean_object* v___x_497_; lean_object* v___x_498_; lean_object* v___x_499_; lean_object* v___x_500_; lean_object* v___x_501_; lean_object* v___x_502_; lean_object* v___x_503_; 
v___x_497_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__4));
v___x_498_ = l_Lean_Name_components(v_module_496_);
v___x_499_ = lean_box(0);
v___x_500_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_moduleFile_spec__0(v___x_498_, v___x_499_);
v___x_501_ = l_String_intercalate(v___x_497_, v___x_500_);
v___x_502_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile___closed__0));
v___x_503_ = lean_string_append(v___x_501_, v___x_502_);
return v___x_503_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0___redArg(lean_object* v_env_504_, lean_object* v_checked_505_, lean_object* v_a_506_){
_start:
{
lean_object* v_fst_507_; 
v_fst_507_ = lean_ctor_get(v_a_506_, 0);
lean_inc(v_fst_507_);
if (lean_obj_tag(v_fst_507_) == 1)
{
lean_object* v_snd_508_; lean_object* v___x_510_; uint8_t v_isShared_511_; uint8_t v_isSharedCheck_557_; 
v_snd_508_ = lean_ctor_get(v_a_506_, 1);
v_isSharedCheck_557_ = !lean_is_exclusive(v_a_506_);
if (v_isSharedCheck_557_ == 0)
{
lean_object* v_unused_558_; 
v_unused_558_ = lean_ctor_get(v_a_506_, 0);
lean_dec(v_unused_558_);
v___x_510_ = v_a_506_;
v_isShared_511_ = v_isSharedCheck_557_;
goto v_resetjp_509_;
}
else
{
lean_inc(v_snd_508_);
lean_dec(v_a_506_);
v___x_510_ = lean_box(0);
v_isShared_511_ = v_isSharedCheck_557_;
goto v_resetjp_509_;
}
v_resetjp_509_:
{
lean_object* v_head_512_; lean_object* v_tail_513_; lean_object* v___x_515_; uint8_t v_isShared_516_; uint8_t v_isSharedCheck_556_; 
v_head_512_ = lean_ctor_get(v_fst_507_, 0);
v_tail_513_ = lean_ctor_get(v_fst_507_, 1);
v_isSharedCheck_556_ = !lean_is_exclusive(v_fst_507_);
if (v_isSharedCheck_556_ == 0)
{
v___x_515_ = v_fst_507_;
v_isShared_516_ = v_isSharedCheck_556_;
goto v_resetjp_514_;
}
else
{
lean_inc(v_tail_513_);
lean_inc(v_head_512_);
lean_dec(v_fst_507_);
v___x_515_ = lean_box(0);
v_isShared_516_ = v_isSharedCheck_556_;
goto v_resetjp_514_;
}
v_resetjp_514_:
{
uint8_t v___y_523_; uint8_t v___x_554_; 
v___x_554_ = l_Std_DHashMap_Internal_Raw_u2080_contains___at___00__private_Lean_Elab_PatternVar_0__Lean_Elab_Term_CollectPatternVars_throwInvalidNamedArgs_spec__0___redArg(v_snd_508_, v_head_512_);
if (v___x_554_ == 0)
{
lean_object* v___x_555_; 
lean_inc(v_head_512_);
lean_inc_ref(v_checked_505_);
v___x_555_ = lean_environment_find(v_checked_505_, v_head_512_);
if (lean_obj_tag(v___x_555_) == 0)
{
v___y_523_ = v___x_554_;
goto v___jp_522_;
}
else
{
lean_dec_ref_known(v___x_555_, 1);
lean_del_object(v___x_515_);
lean_dec(v_head_512_);
goto v___jp_517_;
}
}
else
{
v___y_523_ = v___x_554_;
goto v___jp_522_;
}
v___jp_517_:
{
lean_object* v___x_519_; 
if (v_isShared_511_ == 0)
{
lean_ctor_set(v___x_510_, 0, v_tail_513_);
v___x_519_ = v___x_510_;
goto v_reusejp_518_;
}
else
{
lean_object* v_reuseFailAlloc_521_; 
v_reuseFailAlloc_521_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_521_, 0, v_tail_513_);
lean_ctor_set(v_reuseFailAlloc_521_, 1, v_snd_508_);
v___x_519_ = v_reuseFailAlloc_521_;
goto v_reusejp_518_;
}
v_reusejp_518_:
{
v_a_506_ = v___x_519_;
goto _start;
}
}
v___jp_522_:
{
if (v___y_523_ == 0)
{
lean_object* v___x_524_; 
lean_del_object(v___x_510_);
lean_inc(v_head_512_);
lean_inc_ref(v_env_504_);
v___x_524_ = l_Lean_Environment_find_x3f(v_env_504_, v_head_512_, v___y_523_);
if (lean_obj_tag(v___x_524_) == 1)
{
lean_object* v_val_525_; lean_object* v___x_526_; lean_object* v___x_527_; lean_object* v___x_528_; lean_object* v___x_529_; lean_object* v___x_530_; 
v_val_525_ = lean_ctor_get(v___x_524_, 0);
lean_inc_n(v_val_525_, 3);
lean_dec_ref_known(v___x_524_, 1);
v___x_526_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Lean_Elab_Do_declareMutVar_spec__0___redArg(v_snd_508_, v_head_512_, v_val_525_);
v___x_527_ = l_Lean_ConstantInfo_getUsedConstantsAsSet(v_val_525_);
v___x_528_ = lean_box(0);
v___x_529_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(v___x_528_, v___x_527_);
lean_dec(v___x_527_);
v___x_530_ = l_List_appendTR___redArg(v___x_529_, v_tail_513_);
switch(lean_obj_tag(v_val_525_))
{
case 5:
{
lean_object* v_val_531_; lean_object* v_all_532_; lean_object* v_ctors_533_; lean_object* v___x_534_; lean_object* v___x_535_; lean_object* v___x_536_; 
lean_del_object(v___x_515_);
v_val_531_ = lean_ctor_get(v_val_525_, 0);
lean_inc_ref(v_val_531_);
lean_dec_ref_known(v_val_525_, 1);
v_all_532_ = lean_ctor_get(v_val_531_, 3);
lean_inc(v_all_532_);
v_ctors_533_ = lean_ctor_get(v_val_531_, 4);
lean_inc(v_ctors_533_);
lean_dec_ref(v_val_531_);
v___x_534_ = l_List_appendTR___redArg(v_all_532_, v_ctors_533_);
v___x_535_ = l_List_appendTR___redArg(v___x_534_, v___x_530_);
v___x_536_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_536_, 0, v___x_535_);
lean_ctor_set(v___x_536_, 1, v___x_526_);
v_a_506_ = v___x_536_;
goto _start;
}
case 6:
{
lean_object* v_val_538_; lean_object* v_induct_539_; lean_object* v___x_541_; 
v_val_538_ = lean_ctor_get(v_val_525_, 0);
lean_inc_ref(v_val_538_);
lean_dec_ref_known(v_val_525_, 1);
v_induct_539_ = lean_ctor_get(v_val_538_, 1);
lean_inc(v_induct_539_);
lean_dec_ref(v_val_538_);
if (v_isShared_516_ == 0)
{
lean_ctor_set(v___x_515_, 1, v___x_530_);
lean_ctor_set(v___x_515_, 0, v_induct_539_);
v___x_541_ = v___x_515_;
goto v_reusejp_540_;
}
else
{
lean_object* v_reuseFailAlloc_544_; 
v_reuseFailAlloc_544_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_544_, 0, v_induct_539_);
lean_ctor_set(v_reuseFailAlloc_544_, 1, v___x_530_);
v___x_541_ = v_reuseFailAlloc_544_;
goto v_reusejp_540_;
}
v_reusejp_540_:
{
lean_object* v___x_542_; 
v___x_542_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_542_, 0, v___x_541_);
lean_ctor_set(v___x_542_, 1, v___x_526_);
v_a_506_ = v___x_542_;
goto _start;
}
}
case 7:
{
lean_object* v_val_545_; lean_object* v_all_546_; lean_object* v___x_547_; lean_object* v___x_548_; 
lean_del_object(v___x_515_);
v_val_545_ = lean_ctor_get(v_val_525_, 0);
lean_inc_ref(v_val_545_);
lean_dec_ref_known(v_val_525_, 1);
v_all_546_ = lean_ctor_get(v_val_545_, 1);
lean_inc(v_all_546_);
lean_dec_ref(v_val_545_);
v___x_547_ = l_List_appendTR___redArg(v_all_546_, v___x_530_);
v___x_548_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_548_, 0, v___x_547_);
lean_ctor_set(v___x_548_, 1, v___x_526_);
v_a_506_ = v___x_548_;
goto _start;
}
default: 
{
lean_object* v___x_550_; 
lean_dec(v_val_525_);
lean_del_object(v___x_515_);
v___x_550_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_550_, 0, v___x_530_);
lean_ctor_set(v___x_550_, 1, v___x_526_);
v_a_506_ = v___x_550_;
goto _start;
}
}
}
else
{
lean_object* v___x_552_; 
lean_dec(v___x_524_);
lean_del_object(v___x_515_);
lean_dec(v_head_512_);
v___x_552_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_552_, 0, v_tail_513_);
lean_ctor_set(v___x_552_, 1, v_snd_508_);
v_a_506_ = v___x_552_;
goto _start;
}
}
else
{
lean_del_object(v___x_515_);
lean_dec(v_head_512_);
goto v___jp_517_;
}
}
}
}
}
else
{
lean_object* v_snd_559_; lean_object* v___x_561_; uint8_t v_isShared_562_; uint8_t v_isSharedCheck_566_; 
lean_dec_ref(v_checked_505_);
lean_dec_ref(v_env_504_);
v_snd_559_ = lean_ctor_get(v_a_506_, 1);
v_isSharedCheck_566_ = !lean_is_exclusive(v_a_506_);
if (v_isSharedCheck_566_ == 0)
{
lean_object* v_unused_567_; 
v_unused_567_ = lean_ctor_get(v_a_506_, 0);
lean_dec(v_unused_567_);
v___x_561_ = v_a_506_;
v_isShared_562_ = v_isSharedCheck_566_;
goto v_resetjp_560_;
}
else
{
lean_inc(v_snd_559_);
lean_dec(v_a_506_);
v___x_561_ = lean_box(0);
v_isShared_562_ = v_isSharedCheck_566_;
goto v_resetjp_560_;
}
v_resetjp_560_:
{
lean_object* v___x_564_; 
if (v_isShared_562_ == 0)
{
v___x_564_ = v___x_561_;
goto v_reusejp_563_;
}
else
{
lean_object* v_reuseFailAlloc_565_; 
v_reuseFailAlloc_565_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_565_, 0, v_fst_507_);
lean_ctor_set(v_reuseFailAlloc_565_, 1, v_snd_559_);
v___x_564_ = v_reuseFailAlloc_565_;
goto v_reusejp_563_;
}
v_reusejp_563_:
{
return v___x_564_;
}
}
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0(void){
_start:
{
lean_object* v___x_568_; lean_object* v___x_569_; lean_object* v___x_570_; 
v___x_568_ = lean_box(0);
v___x_569_ = lean_unsigned_to_nat(16u);
v___x_570_ = lean_mk_array(v___x_569_, v___x_568_);
return v___x_570_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1(void){
_start:
{
lean_object* v___x_571_; lean_object* v___x_572_; lean_object* v_found_573_; 
v___x_571_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0, &lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__0);
v___x_572_ = lean_unsigned_to_nat(0u);
v_found_573_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_found_573_, 0, v___x_572_);
lean_ctor_set(v_found_573_, 1, v___x_571_);
return v_found_573_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unchecked(lean_object* v_env_574_, lean_object* v_checked_575_, lean_object* v_roots_576_){
_start:
{
lean_object* v_found_577_; lean_object* v___x_578_; lean_object* v___x_579_; lean_object* v_snd_580_; 
v_found_577_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1, &lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1);
v___x_578_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_578_, 0, v_roots_576_);
lean_ctor_set(v___x_578_, 1, v_found_577_);
v___x_579_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0___redArg(v_env_574_, v_checked_575_, v___x_578_);
v_snd_580_ = lean_ctor_get(v___x_579_, 1);
lean_inc(v_snd_580_);
lean_dec_ref(v___x_579_);
return v_snd_580_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0(lean_object* v_env_581_, lean_object* v_checked_582_, lean_object* v_inst_583_, lean_object* v_a_584_){
_start:
{
lean_object* v___x_585_; 
v___x_585_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_unchecked_spec__0___redArg(v_env_581_, v_checked_582_, v_a_584_);
return v___x_585_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Check_replayProblem_spec__0(lean_object* v_a_586_, lean_object* v_a_587_){
_start:
{
if (lean_obj_tag(v_a_586_) == 0)
{
lean_object* v___x_588_; 
v___x_588_ = l_List_reverse___redArg(v_a_587_);
return v___x_588_;
}
else
{
lean_object* v_head_589_; lean_object* v_tail_590_; lean_object* v___x_592_; uint8_t v_isShared_593_; uint8_t v_isSharedCheck_603_; 
v_head_589_ = lean_ctor_get(v_a_586_, 0);
v_tail_590_ = lean_ctor_get(v_a_586_, 1);
v_isSharedCheck_603_ = !lean_is_exclusive(v_a_586_);
if (v_isSharedCheck_603_ == 0)
{
v___x_592_ = v_a_586_;
v_isShared_593_ = v_isSharedCheck_603_;
goto v_resetjp_591_;
}
else
{
lean_inc(v_tail_590_);
lean_inc(v_head_589_);
lean_dec(v_a_586_);
v___x_592_ = lean_box(0);
v_isShared_593_ = v_isSharedCheck_603_;
goto v_resetjp_591_;
}
v_resetjp_591_:
{
lean_object* v___x_594_; lean_object* v___x_595_; lean_object* v___x_596_; lean_object* v___x_597_; lean_object* v___x_598_; lean_object* v___x_600_; 
v___x_594_ = lean_unsigned_to_nat(0u);
v___x_595_ = lean_string_utf8_byte_size(v_head_589_);
v___x_596_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_596_, 0, v_head_589_);
lean_ctor_set(v___x_596_, 1, v___x_594_);
lean_ctor_set(v___x_596_, 2, v___x_595_);
v___x_597_ = l_String_Slice_trimAscii(v___x_596_);
v___x_598_ = l_String_Slice_toString(v___x_597_);
lean_dec_ref(v___x_597_);
if (v_isShared_593_ == 0)
{
lean_ctor_set(v___x_592_, 1, v_a_587_);
lean_ctor_set(v___x_592_, 0, v___x_598_);
v___x_600_ = v___x_592_;
goto v_reusejp_599_;
}
else
{
lean_object* v_reuseFailAlloc_602_; 
v_reuseFailAlloc_602_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_602_, 0, v___x_598_);
lean_ctor_set(v_reuseFailAlloc_602_, 1, v_a_587_);
v___x_600_ = v_reuseFailAlloc_602_;
goto v_reusejp_599_;
}
v_reusejp_599_:
{
v_a_586_ = v_tail_590_;
v_a_587_ = v___x_600_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem(lean_object* v_judge_606_, lean_object* v_env_607_, lean_object* v_names_608_){
_start:
{
lean_object* v_checked_610_; lean_object* v___x_611_; lean_object* v___x_612_; lean_object* v___x_613_; 
v_checked_610_ = lean_ctor_get(v_judge_606_, 3);
v___x_611_ = lean_st_ref_get(v_checked_610_);
lean_inc(v___x_611_);
v___x_612_ = lp_leanfran_x2dcpp_Leanfran_Check_unchecked(v_env_607_, v___x_611_, v_names_608_);
v___x_613_ = l_Lean_Kernel_Environment_replay(v___x_612_, v___x_611_);
lean_dec_ref(v___x_612_);
if (lean_obj_tag(v___x_613_) == 0)
{
lean_object* v_a_614_; lean_object* v___x_616_; uint8_t v_isShared_617_; uint8_t v_isSharedCheck_623_; 
v_a_614_ = lean_ctor_get(v___x_613_, 0);
v_isSharedCheck_623_ = !lean_is_exclusive(v___x_613_);
if (v_isSharedCheck_623_ == 0)
{
v___x_616_ = v___x_613_;
v_isShared_617_ = v_isSharedCheck_623_;
goto v_resetjp_615_;
}
else
{
lean_inc(v_a_614_);
lean_dec(v___x_613_);
v___x_616_ = lean_box(0);
v_isShared_617_ = v_isSharedCheck_623_;
goto v_resetjp_615_;
}
v_resetjp_615_:
{
lean_object* v___x_618_; lean_object* v___x_619_; lean_object* v___x_621_; 
v___x_618_ = lean_st_ref_swap(v_checked_610_, v_a_614_);
lean_dec(v___x_618_);
v___x_619_ = lean_box(0);
if (v_isShared_617_ == 0)
{
lean_ctor_set(v___x_616_, 0, v___x_619_);
v___x_621_ = v___x_616_;
goto v_reusejp_620_;
}
else
{
lean_object* v_reuseFailAlloc_622_; 
v_reuseFailAlloc_622_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_622_, 0, v___x_619_);
v___x_621_ = v_reuseFailAlloc_622_;
goto v_reusejp_620_;
}
v_reusejp_620_:
{
return v___x_621_;
}
}
}
else
{
lean_object* v_a_624_; lean_object* v___x_626_; uint8_t v_isShared_627_; uint8_t v_isSharedCheck_646_; 
v_a_624_ = lean_ctor_get(v___x_613_, 0);
v_isSharedCheck_646_ = !lean_is_exclusive(v___x_613_);
if (v_isSharedCheck_646_ == 0)
{
v___x_626_ = v___x_613_;
v_isShared_627_ = v_isSharedCheck_646_;
goto v_resetjp_625_;
}
else
{
lean_inc(v_a_624_);
lean_dec(v___x_613_);
v___x_626_ = lean_box(0);
v_isShared_627_ = v_isSharedCheck_646_;
goto v_resetjp_625_;
}
v_resetjp_625_:
{
lean_object* v___x_628_; lean_object* v___x_629_; lean_object* v___x_630_; lean_object* v___x_631_; lean_object* v___x_632_; lean_object* v___x_633_; lean_object* v___x_634_; lean_object* v___x_635_; lean_object* v___x_636_; lean_object* v___x_637_; lean_object* v___x_638_; lean_object* v___x_639_; lean_object* v___x_640_; lean_object* v___x_641_; lean_object* v___x_642_; lean_object* v___x_644_; 
v___x_628_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__0));
v___x_629_ = lean_io_error_to_string(v_a_624_);
v___x_630_ = lean_unsigned_to_nat(1000u);
v___x_631_ = lean_unsigned_to_nat(0u);
v___x_632_ = lean_string_utf8_byte_size(v___x_629_);
lean_inc_ref(v___x_629_);
v___x_633_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_633_, 0, v___x_629_);
lean_ctor_set(v___x_633_, 1, v___x_631_);
lean_ctor_set(v___x_633_, 2, v___x_632_);
v___x_634_ = l_String_Slice_Pos_nextn(v___x_633_, v___x_631_, v___x_630_);
lean_dec_ref_known(v___x_633_, 3);
v___x_635_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_635_, 0, v___x_629_);
lean_ctor_set(v___x_635_, 1, v___x_631_);
lean_ctor_set(v___x_635_, 2, v___x_634_);
v___x_636_ = l_String_Slice_toString(v___x_635_);
lean_dec_ref_known(v___x_635_, 3);
v___x_637_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___closed__1));
v___x_638_ = lean_box(0);
v___x_639_ = l_String_splitOnAux(v___x_636_, v___x_637_, v___x_631_, v___x_631_, v___x_631_, v___x_638_);
lean_dec_ref(v___x_636_);
v___x_640_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Check_replayProblem_spec__0(v___x_639_, v___x_638_);
v___x_641_ = l_String_intercalate(v___x_628_, v___x_640_);
v___x_642_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_642_, 0, v___x_641_);
if (v_isShared_627_ == 0)
{
lean_ctor_set_tag(v___x_626_, 0);
lean_ctor_set(v___x_626_, 0, v___x_642_);
v___x_644_ = v___x_626_;
goto v_reusejp_643_;
}
else
{
lean_object* v_reuseFailAlloc_645_; 
v_reuseFailAlloc_645_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_645_, 0, v___x_642_);
v___x_644_ = v_reuseFailAlloc_645_;
goto v_reusejp_643_;
}
v_reusejp_643_:
{
return v___x_644_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replayProblem___boxed(lean_object* v_judge_647_, lean_object* v_env_648_, lean_object* v_names_649_, lean_object* v_a_650_){
_start:
{
lean_object* v_res_651_; 
v_res_651_ = lp_leanfran_x2dcpp_Leanfran_Check_replayProblem(v_judge_647_, v_env_648_, v_names_649_);
lean_dec_ref(v_judge_647_);
return v_res_651_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection(lean_object* v_judge_654_, lean_object* v_env_655_, lean_object* v_thm_656_, lean_object* v_uses_657_){
_start:
{
lean_object* v___x_659_; lean_object* v___x_660_; lean_object* v_a_661_; 
lean_inc(v_thm_656_);
v___x_659_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_659_, 0, v_thm_656_);
lean_ctor_set(v___x_659_, 1, v_uses_657_);
v___x_660_ = lp_leanfran_x2dcpp_Leanfran_Check_replayProblem(v_judge_654_, v_env_655_, v___x_659_);
v_a_661_ = lean_ctor_get(v___x_660_, 0);
lean_inc(v_a_661_);
if (lean_obj_tag(v_a_661_) == 0)
{
lean_dec(v_thm_656_);
return v___x_660_;
}
else
{
lean_object* v___x_663_; uint8_t v_isShared_664_; uint8_t v_isSharedCheck_683_; 
v_isSharedCheck_683_ = !lean_is_exclusive(v___x_660_);
if (v_isSharedCheck_683_ == 0)
{
lean_object* v_unused_684_; 
v_unused_684_ = lean_ctor_get(v___x_660_, 0);
lean_dec(v_unused_684_);
v___x_663_ = v___x_660_;
v_isShared_664_ = v_isSharedCheck_683_;
goto v_resetjp_662_;
}
else
{
lean_dec(v___x_660_);
v___x_663_ = lean_box(0);
v_isShared_664_ = v_isSharedCheck_683_;
goto v_resetjp_662_;
}
v_resetjp_662_:
{
lean_object* v_val_665_; lean_object* v___x_667_; uint8_t v_isShared_668_; uint8_t v_isSharedCheck_682_; 
v_val_665_ = lean_ctor_get(v_a_661_, 0);
v_isSharedCheck_682_ = !lean_is_exclusive(v_a_661_);
if (v_isSharedCheck_682_ == 0)
{
v___x_667_ = v_a_661_;
v_isShared_668_ = v_isSharedCheck_682_;
goto v_resetjp_666_;
}
else
{
lean_inc(v_val_665_);
lean_dec(v_a_661_);
v___x_667_ = lean_box(0);
v_isShared_668_ = v_isSharedCheck_682_;
goto v_resetjp_666_;
}
v_resetjp_666_:
{
lean_object* v___x_669_; uint8_t v___x_670_; lean_object* v___x_671_; lean_object* v___x_672_; lean_object* v___x_673_; lean_object* v___x_674_; lean_object* v___x_675_; lean_object* v___x_677_; 
v___x_669_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__0));
v___x_670_ = 1;
v___x_671_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_thm_656_, v___x_670_);
v___x_672_ = lean_string_append(v___x_669_, v___x_671_);
lean_dec_ref(v___x_671_);
v___x_673_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_rejection___closed__1));
v___x_674_ = lean_string_append(v___x_672_, v___x_673_);
v___x_675_ = lean_string_append(v___x_674_, v_val_665_);
lean_dec(v_val_665_);
if (v_isShared_668_ == 0)
{
lean_ctor_set(v___x_667_, 0, v___x_675_);
v___x_677_ = v___x_667_;
goto v_reusejp_676_;
}
else
{
lean_object* v_reuseFailAlloc_681_; 
v_reuseFailAlloc_681_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_681_, 0, v___x_675_);
v___x_677_ = v_reuseFailAlloc_681_;
goto v_reusejp_676_;
}
v_reusejp_676_:
{
lean_object* v___x_679_; 
if (v_isShared_664_ == 0)
{
lean_ctor_set(v___x_663_, 0, v___x_677_);
v___x_679_ = v___x_663_;
goto v_reusejp_678_;
}
else
{
lean_object* v_reuseFailAlloc_680_; 
v_reuseFailAlloc_680_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_680_, 0, v___x_677_);
v___x_679_ = v_reuseFailAlloc_680_;
goto v_reusejp_678_;
}
v_reusejp_678_:
{
return v___x_679_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejection___boxed(lean_object* v_judge_685_, lean_object* v_env_686_, lean_object* v_thm_687_, lean_object* v_uses_688_, lean_object* v_a_689_){
_start:
{
lean_object* v_res_690_; 
v_res_690_ = lp_leanfran_x2dcpp_Leanfran_Check_rejection(v_judge_685_, v_env_686_, v_thm_687_, v_uses_688_);
lean_dec_ref(v_judge_685_);
return v_res_690_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1(void){
_start:
{
lean_object* v___x_692_; lean_object* v___x_693_; 
v___x_692_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__0));
v___x_693_ = lean_string_utf8_byte_size(v___x_692_);
return v___x_693_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0(lean_object* v_x_695_){
_start:
{
if (lean_obj_tag(v_x_695_) == 0)
{
uint8_t v___x_696_; 
v___x_696_ = 0;
return v___x_696_;
}
else
{
lean_object* v_head_697_; lean_object* v_tail_698_; uint8_t v___y_700_; lean_object* v_fst_702_; lean_object* v_snd_703_; lean_object* v___x_704_; lean_object* v___x_705_; lean_object* v___x_706_; uint8_t v___x_707_; 
v_head_697_ = lean_ctor_get(v_x_695_, 0);
v_tail_698_ = lean_ctor_get(v_x_695_, 1);
v_fst_702_ = lean_ctor_get(v_head_697_, 0);
v_snd_703_ = lean_ctor_get(v_head_697_, 1);
v___x_704_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__0));
v___x_705_ = lean_string_utf8_byte_size(v_fst_702_);
v___x_706_ = lean_obj_once(&lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1, &lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1_once, _init_lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__1);
v___x_707_ = lean_nat_dec_le(v___x_706_, v___x_705_);
if (v___x_707_ == 0)
{
v_x_695_ = v_tail_698_;
goto _start;
}
else
{
lean_object* v___x_709_; uint8_t v___x_710_; 
v___x_709_ = lean_unsigned_to_nat(0u);
v___x_710_ = lean_string_memcmp(v_fst_702_, v___x_704_, v___x_709_, v___x_709_, v___x_706_);
if (v___x_710_ == 0)
{
v___y_700_ = v___x_710_;
goto v___jp_699_;
}
else
{
lean_object* v___x_711_; uint8_t v___x_712_; 
v___x_711_ = ((lean_object*)(lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___closed__2));
v___x_712_ = lean_string_dec_eq(v_snd_703_, v___x_711_);
v___y_700_ = v___x_712_;
goto v___jp_699_;
}
}
v___jp_699_:
{
if (v___y_700_ == 0)
{
v_x_695_ = v_tail_698_;
goto _start;
}
else
{
return v___y_700_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0___boxed(lean_object* v_x_713_){
_start:
{
uint8_t v_res_714_; lean_object* v_r_715_; 
v_res_714_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0(v_x_713_);
lean_dec(v_x_713_);
v_r_715_ = lean_box(v_res_714_);
return v_r_715_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule(lean_object* v_module_716_){
_start:
{
lean_object* v___x_718_; 
v___x_718_ = l_Lean_findOLean(v_module_716_);
if (lean_obj_tag(v___x_718_) == 0)
{
lean_object* v_a_719_; lean_object* v___x_721_; uint8_t v_isShared_722_; uint8_t v_isSharedCheck_732_; 
v_a_719_ = lean_ctor_get(v___x_718_, 0);
v_isSharedCheck_732_ = !lean_is_exclusive(v___x_718_);
if (v_isSharedCheck_732_ == 0)
{
v___x_721_ = v___x_718_;
v_isShared_722_ = v_isSharedCheck_732_;
goto v_resetjp_720_;
}
else
{
lean_inc(v_a_719_);
lean_dec(v___x_718_);
v___x_721_ = lean_box(0);
v_isShared_722_ = v_isSharedCheck_732_;
goto v_resetjp_720_;
}
v_resetjp_720_:
{
lean_object* v___x_723_; lean_object* v___x_724_; lean_object* v___x_725_; lean_object* v___x_726_; uint8_t v___x_727_; lean_object* v___x_728_; lean_object* v___x_730_; 
v___x_723_ = l_System_FilePath_components(v_a_719_);
v___x_724_ = lean_unsigned_to_nat(1u);
v___x_725_ = l_List_drop___redArg(v___x_724_, v___x_723_);
v___x_726_ = l_List_zipWith___at___00List_zip_spec__0___redArg(v___x_723_, v___x_725_);
v___x_727_ = lp_leanfran_x2dcpp_List_any___at___00__private_Leanfran_Check_0__Leanfran_Check_packageModule_spec__0(v___x_726_);
lean_dec(v___x_726_);
v___x_728_ = lean_box(v___x_727_);
if (v_isShared_722_ == 0)
{
lean_ctor_set(v___x_721_, 0, v___x_728_);
v___x_730_ = v___x_721_;
goto v_reusejp_729_;
}
else
{
lean_object* v_reuseFailAlloc_731_; 
v_reuseFailAlloc_731_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_731_, 0, v___x_728_);
v___x_730_ = v_reuseFailAlloc_731_;
goto v_reusejp_729_;
}
v_reusejp_729_:
{
return v___x_730_;
}
}
}
else
{
lean_object* v_a_733_; lean_object* v___x_735_; uint8_t v_isShared_736_; uint8_t v_isSharedCheck_740_; 
v_a_733_ = lean_ctor_get(v___x_718_, 0);
v_isSharedCheck_740_ = !lean_is_exclusive(v___x_718_);
if (v_isSharedCheck_740_ == 0)
{
v___x_735_ = v___x_718_;
v_isShared_736_ = v_isSharedCheck_740_;
goto v_resetjp_734_;
}
else
{
lean_inc(v_a_733_);
lean_dec(v___x_718_);
v___x_735_ = lean_box(0);
v_isShared_736_ = v_isSharedCheck_740_;
goto v_resetjp_734_;
}
v_resetjp_734_:
{
lean_object* v___x_738_; 
if (v_isShared_736_ == 0)
{
v___x_738_ = v___x_735_;
goto v_reusejp_737_;
}
else
{
lean_object* v_reuseFailAlloc_739_; 
v_reuseFailAlloc_739_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_739_, 0, v_a_733_);
v___x_738_ = v_reuseFailAlloc_739_;
goto v_reusejp_737_;
}
v_reusejp_737_:
{
return v___x_738_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule___boxed(lean_object* v_module_741_, lean_object* v_a_742_){
_start:
{
lean_object* v_res_743_; 
v_res_743_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule(v_module_741_);
return v_res_743_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0(lean_object* v_judge_744_, lean_object* v_m_745_){
_start:
{
lean_object* v_policy_746_; lean_object* v_toolchain_747_; uint8_t v___x_748_; 
v_policy_746_ = lean_ctor_get(v_judge_744_, 0);
v_toolchain_747_ = lean_ctor_get(v_judge_744_, 1);
v___x_748_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_m_745_, v_toolchain_747_);
if (v___x_748_ == 0)
{
lean_object* v_library_749_; uint8_t v___x_750_; 
v_library_749_ = lean_ctor_get(v_policy_746_, 0);
v___x_750_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_749_, v_m_745_);
return v___x_750_;
}
else
{
return v___x_748_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0___boxed(lean_object* v_judge_751_, lean_object* v_m_752_){
_start:
{
uint8_t v_res_753_; lean_object* v_r_754_; 
v_res_753_ = lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0(v_judge_751_, v_m_752_);
lean_dec(v_m_752_);
lean_dec_ref(v_judge_751_);
v_r_754_ = lean_box(v_res_753_);
return v_r_754_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg(lean_object* v_judge_755_, lean_object* v_as_756_, size_t v_sz_757_, size_t v_i_758_, lean_object* v_b_759_, lean_object* v___y_760_){
_start:
{
lean_object* v_a_763_; uint8_t v___x_767_; 
v___x_767_ = lean_usize_dec_lt(v_i_758_, v_sz_757_);
if (v___x_767_ == 0)
{
lean_object* v___x_768_; 
v___x_768_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_768_, 0, v_b_759_);
return v___x_768_;
}
else
{
lean_object* v_ref_769_; lean_object* v_a_770_; lean_object* v___x_771_; 
v_ref_769_ = lean_ctor_get(v___y_760_, 2);
v_a_770_ = lean_array_uget_borrowed(v_as_756_, v_i_758_);
lean_inc(v_a_770_);
v___x_771_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule(v_a_770_);
if (lean_obj_tag(v___x_771_) == 0)
{
lean_object* v_a_772_; lean_object* v_policy_773_; lean_object* v_toolchain_774_; uint8_t v___y_776_; uint8_t v___x_781_; 
v_a_772_ = lean_ctor_get(v___x_771_, 0);
lean_inc(v_a_772_);
lean_dec_ref_known(v___x_771_, 1);
v_policy_773_ = lean_ctor_get(v_judge_755_, 0);
v_toolchain_774_ = lean_ctor_get(v_judge_755_, 1);
v___x_781_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_a_770_, v_toolchain_774_);
if (v___x_781_ == 0)
{
lean_object* v_library_782_; uint8_t v___x_783_; 
v_library_782_ = lean_ctor_get(v_policy_773_, 0);
v___x_783_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_782_, v_a_770_);
v___y_776_ = v___x_783_;
goto v___jp_775_;
}
else
{
v___y_776_ = v___x_781_;
goto v___jp_775_;
}
v___jp_775_:
{
if (v___y_776_ == 0)
{
lean_object* v_models_777_; uint8_t v___x_778_; 
v_models_777_ = lean_ctor_get(v_policy_773_, 1);
v___x_778_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_models_777_, v_a_770_);
if (v___x_778_ == 0)
{
uint8_t v___x_779_; 
v___x_779_ = lean_unbox(v_a_772_);
lean_dec(v_a_772_);
if (v___x_779_ == 0)
{
lean_object* v___x_780_; 
lean_inc(v_a_770_);
v___x_780_ = l_Lean_NameSet_insert(v_b_759_, v_a_770_);
v_a_763_ = v___x_780_;
goto v___jp_762_;
}
else
{
v_a_763_ = v_b_759_;
goto v___jp_762_;
}
}
else
{
lean_dec(v_a_772_);
v_a_763_ = v_b_759_;
goto v___jp_762_;
}
}
else
{
lean_dec(v_a_772_);
v_a_763_ = v_b_759_;
goto v___jp_762_;
}
}
}
else
{
lean_object* v_a_784_; lean_object* v___x_786_; uint8_t v_isShared_787_; uint8_t v_isSharedCheck_795_; 
lean_dec(v_b_759_);
v_a_784_ = lean_ctor_get(v___x_771_, 0);
v_isSharedCheck_795_ = !lean_is_exclusive(v___x_771_);
if (v_isSharedCheck_795_ == 0)
{
v___x_786_ = v___x_771_;
v_isShared_787_ = v_isSharedCheck_795_;
goto v_resetjp_785_;
}
else
{
lean_inc(v_a_784_);
lean_dec(v___x_771_);
v___x_786_ = lean_box(0);
v_isShared_787_ = v_isSharedCheck_795_;
goto v_resetjp_785_;
}
v_resetjp_785_:
{
lean_object* v___x_788_; lean_object* v___x_789_; lean_object* v___x_790_; lean_object* v___x_791_; lean_object* v___x_793_; 
v___x_788_ = lean_io_error_to_string(v_a_784_);
v___x_789_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_789_, 0, v___x_788_);
v___x_790_ = l_Lean_MessageData_ofFormat(v___x_789_);
lean_inc(v_ref_769_);
v___x_791_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_791_, 0, v_ref_769_);
lean_ctor_set(v___x_791_, 1, v___x_790_);
if (v_isShared_787_ == 0)
{
lean_ctor_set(v___x_786_, 0, v___x_791_);
v___x_793_ = v___x_786_;
goto v_reusejp_792_;
}
else
{
lean_object* v_reuseFailAlloc_794_; 
v_reuseFailAlloc_794_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_794_, 0, v___x_791_);
v___x_793_ = v_reuseFailAlloc_794_;
goto v_reusejp_792_;
}
v_reusejp_792_:
{
return v___x_793_;
}
}
}
}
v___jp_762_:
{
size_t v___x_764_; size_t v___x_765_; 
v___x_764_ = ((size_t)1ULL);
v___x_765_ = lean_usize_add(v_i_758_, v___x_764_);
v_i_758_ = v___x_765_;
v_b_759_ = v_a_763_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg___boxed(lean_object* v_judge_796_, lean_object* v_as_797_, lean_object* v_sz_798_, lean_object* v_i_799_, lean_object* v_b_800_, lean_object* v___y_801_, lean_object* v___y_802_){
_start:
{
size_t v_sz_boxed_803_; size_t v_i_boxed_804_; lean_object* v_res_805_; 
v_sz_boxed_803_ = lean_unbox_usize(v_sz_798_);
lean_dec(v_sz_798_);
v_i_boxed_804_ = lean_unbox_usize(v_i_799_);
lean_dec(v_i_799_);
v_res_805_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg(v_judge_796_, v_as_797_, v_sz_boxed_803_, v_i_boxed_804_, v_b_800_, v___y_801_);
lean_dec_ref(v___y_801_);
lean_dec_ref(v_as_797_);
lean_dec_ref(v_judge_796_);
return v_res_805_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0(lean_object* v_judge_806_, lean_object* v_as_807_, size_t v_sz_808_, size_t v_i_809_, lean_object* v_b_810_, lean_object* v___y_811_, lean_object* v___y_812_, lean_object* v___y_813_, lean_object* v___y_814_){
_start:
{
lean_object* v_a_817_; uint8_t v___x_821_; 
v___x_821_ = lean_usize_dec_lt(v_i_809_, v_sz_808_);
if (v___x_821_ == 0)
{
lean_object* v___x_822_; 
v___x_822_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_822_, 0, v_b_810_);
return v___x_822_;
}
else
{
lean_object* v_ref_823_; lean_object* v_a_824_; lean_object* v___x_825_; 
v_ref_823_ = lean_ctor_get(v___y_813_, 2);
v_a_824_ = lean_array_uget_borrowed(v_as_807_, v_i_809_);
lean_inc(v_a_824_);
v___x_825_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_packageModule(v_a_824_);
if (lean_obj_tag(v___x_825_) == 0)
{
lean_object* v_a_826_; lean_object* v_policy_827_; lean_object* v_toolchain_828_; uint8_t v___y_830_; uint8_t v___x_835_; 
v_a_826_ = lean_ctor_get(v___x_825_, 0);
lean_inc(v_a_826_);
lean_dec_ref_known(v___x_825_, 1);
v_policy_827_ = lean_ctor_get(v_judge_806_, 0);
v_toolchain_828_ = lean_ctor_get(v_judge_806_, 1);
v___x_835_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_a_824_, v_toolchain_828_);
if (v___x_835_ == 0)
{
lean_object* v_library_836_; uint8_t v___x_837_; 
v_library_836_ = lean_ctor_get(v_policy_827_, 0);
v___x_837_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_836_, v_a_824_);
v___y_830_ = v___x_837_;
goto v___jp_829_;
}
else
{
v___y_830_ = v___x_835_;
goto v___jp_829_;
}
v___jp_829_:
{
if (v___y_830_ == 0)
{
lean_object* v_models_831_; uint8_t v___x_832_; 
v_models_831_ = lean_ctor_get(v_policy_827_, 1);
v___x_832_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_models_831_, v_a_824_);
if (v___x_832_ == 0)
{
uint8_t v___x_833_; 
v___x_833_ = lean_unbox(v_a_826_);
lean_dec(v_a_826_);
if (v___x_833_ == 0)
{
lean_object* v___x_834_; 
lean_inc(v_a_824_);
v___x_834_ = l_Lean_NameSet_insert(v_b_810_, v_a_824_);
v_a_817_ = v___x_834_;
goto v___jp_816_;
}
else
{
v_a_817_ = v_b_810_;
goto v___jp_816_;
}
}
else
{
lean_dec(v_a_826_);
v_a_817_ = v_b_810_;
goto v___jp_816_;
}
}
else
{
lean_dec(v_a_826_);
v_a_817_ = v_b_810_;
goto v___jp_816_;
}
}
}
else
{
lean_object* v_a_838_; lean_object* v___x_840_; uint8_t v_isShared_841_; uint8_t v_isSharedCheck_849_; 
lean_dec(v_b_810_);
v_a_838_ = lean_ctor_get(v___x_825_, 0);
v_isSharedCheck_849_ = !lean_is_exclusive(v___x_825_);
if (v_isSharedCheck_849_ == 0)
{
v___x_840_ = v___x_825_;
v_isShared_841_ = v_isSharedCheck_849_;
goto v_resetjp_839_;
}
else
{
lean_inc(v_a_838_);
lean_dec(v___x_825_);
v___x_840_ = lean_box(0);
v_isShared_841_ = v_isSharedCheck_849_;
goto v_resetjp_839_;
}
v_resetjp_839_:
{
lean_object* v___x_842_; lean_object* v___x_843_; lean_object* v___x_844_; lean_object* v___x_845_; lean_object* v___x_847_; 
v___x_842_ = lean_io_error_to_string(v_a_838_);
v___x_843_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_843_, 0, v___x_842_);
v___x_844_ = l_Lean_MessageData_ofFormat(v___x_843_);
lean_inc(v_ref_823_);
v___x_845_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_845_, 0, v_ref_823_);
lean_ctor_set(v___x_845_, 1, v___x_844_);
if (v_isShared_841_ == 0)
{
lean_ctor_set(v___x_840_, 0, v___x_845_);
v___x_847_ = v___x_840_;
goto v_reusejp_846_;
}
else
{
lean_object* v_reuseFailAlloc_848_; 
v_reuseFailAlloc_848_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_848_, 0, v___x_845_);
v___x_847_ = v_reuseFailAlloc_848_;
goto v_reusejp_846_;
}
v_reusejp_846_:
{
return v___x_847_;
}
}
}
}
v___jp_816_:
{
size_t v___x_818_; size_t v___x_819_; lean_object* v___x_820_; 
v___x_818_ = ((size_t)1ULL);
v___x_819_ = lean_usize_add(v_i_809_, v___x_818_);
v___x_820_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg(v_judge_806_, v_as_807_, v_sz_808_, v___x_819_, v_a_817_, v___y_813_);
return v___x_820_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0___boxed(lean_object* v_judge_850_, lean_object* v_as_851_, lean_object* v_sz_852_, lean_object* v_i_853_, lean_object* v_b_854_, lean_object* v___y_855_, lean_object* v___y_856_, lean_object* v___y_857_, lean_object* v___y_858_, lean_object* v___y_859_){
_start:
{
size_t v_sz_boxed_860_; size_t v_i_boxed_861_; lean_object* v_res_862_; 
v_sz_boxed_860_ = lean_unbox_usize(v_sz_852_);
lean_dec(v_sz_852_);
v_i_boxed_861_ = lean_unbox_usize(v_i_853_);
lean_dec(v_i_853_);
v_res_862_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0(v_judge_850_, v_as_851_, v_sz_boxed_860_, v_i_boxed_861_, v_b_854_, v___y_855_, v___y_856_, v___y_857_, v___y_858_);
lean_dec(v___y_858_);
lean_dec_ref(v___y_857_);
lean_dec(v___y_856_);
lean_dec_ref(v___y_855_);
lean_dec_ref(v_as_851_);
lean_dec_ref(v_judge_850_);
return v_res_862_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax(lean_object* v_judge_863_, lean_object* v_stmt_864_, lean_object* v_a_865_, lean_object* v_a_866_, lean_object* v_a_867_, lean_object* v_a_868_){
_start:
{
lean_object* v___f_870_; lean_object* v___x_871_; lean_object* v_env_872_; lean_object* v___x_873_; 
lean_inc_ref(v_judge_863_);
v___f_870_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___lam__0___boxed), 2, 1);
lean_closure_set(v___f_870_, 0, v_judge_863_);
v___x_871_ = lean_st_ref_get(v_a_868_);
v_env_872_ = lean_ctor_get(v___x_871_, 0);
lean_inc_ref(v_env_872_);
lean_dec(v___x_871_);
v___x_873_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_872_, v_stmt_864_);
if (lean_obj_tag(v___x_873_) == 1)
{
lean_object* v_val_874_; lean_object* v___x_876_; uint8_t v_isShared_877_; uint8_t v_isSharedCheck_946_; 
v_val_874_ = lean_ctor_get(v___x_873_, 0);
v_isSharedCheck_946_ = !lean_is_exclusive(v___x_873_);
if (v_isSharedCheck_946_ == 0)
{
v___x_876_ = v___x_873_;
v_isShared_877_ = v_isSharedCheck_946_;
goto v_resetjp_875_;
}
else
{
lean_inc(v_val_874_);
lean_dec(v___x_873_);
v___x_876_ = lean_box(0);
v_isShared_877_ = v_isSharedCheck_946_;
goto v_resetjp_875_;
}
v_resetjp_875_:
{
lean_object* v_tokens_878_; lean_object* v_changes_879_; lean_object* v___x_880_; lean_object* v___x_881_; 
v_tokens_878_ = lean_ctor_get(v_judge_863_, 4);
lean_inc(v_tokens_878_);
v_changes_879_ = lean_ctor_get(v_judge_863_, 5);
lean_inc(v_changes_879_);
v___x_880_ = lean_st_ref_get(v_changes_879_);
v___x_881_ = l_Std_DTreeMap_Internal_Impl_Const_get_x3f___at___00Lean_NameMap_find_x3f_spec__0___redArg(v___x_880_, v_val_874_);
lean_dec(v___x_880_);
if (lean_obj_tag(v___x_881_) == 1)
{
lean_object* v_val_882_; lean_object* v___x_884_; uint8_t v_isShared_885_; uint8_t v_isSharedCheck_889_; 
lean_dec(v_changes_879_);
lean_dec(v_tokens_878_);
lean_del_object(v___x_876_);
lean_dec(v_val_874_);
lean_dec_ref(v_env_872_);
lean_dec_ref(v___f_870_);
lean_dec_ref(v_judge_863_);
v_val_882_ = lean_ctor_get(v___x_881_, 0);
v_isSharedCheck_889_ = !lean_is_exclusive(v___x_881_);
if (v_isSharedCheck_889_ == 0)
{
v___x_884_ = v___x_881_;
v_isShared_885_ = v_isSharedCheck_889_;
goto v_resetjp_883_;
}
else
{
lean_inc(v_val_882_);
lean_dec(v___x_881_);
v___x_884_ = lean_box(0);
v_isShared_885_ = v_isSharedCheck_889_;
goto v_resetjp_883_;
}
v_resetjp_883_:
{
lean_object* v___x_887_; 
if (v_isShared_885_ == 0)
{
lean_ctor_set_tag(v___x_884_, 0);
v___x_887_ = v___x_884_;
goto v_reusejp_886_;
}
else
{
lean_object* v_reuseFailAlloc_888_; 
v_reuseFailAlloc_888_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_888_, 0, v_val_882_);
v___x_887_ = v_reuseFailAlloc_888_;
goto v_reusejp_886_;
}
v_reusejp_886_:
{
return v___x_887_;
}
}
}
else
{
lean_object* v___x_890_; lean_object* v___x_891_; lean_object* v___x_892_; size_t v_sz_893_; size_t v___x_894_; lean_object* v___x_895_; 
lean_dec(v___x_881_);
v___x_890_ = lean_box(1);
v___x_891_ = l_Lean_Environment_header(v_env_872_);
v___x_892_ = l_Lean_EnvironmentHeader_moduleNames(v___x_891_);
v_sz_893_ = lean_array_size(v___x_892_);
v___x_894_ = ((size_t)0ULL);
v___x_895_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0(v_judge_863_, v___x_892_, v_sz_893_, v___x_894_, v___x_890_, v_a_865_, v_a_866_, v_a_867_, v_a_868_);
lean_dec_ref(v___x_892_);
lean_dec_ref(v_judge_863_);
if (lean_obj_tag(v___x_895_) == 0)
{
lean_object* v_a_896_; lean_object* v___x_897_; lean_object* v___x_898_; lean_object* v_tokens_900_; lean_object* v___y_901_; lean_object* v___y_902_; lean_object* v___y_903_; lean_object* v___y_904_; lean_object* v___x_917_; 
v_a_896_ = lean_ctor_get(v___x_895_, 0);
lean_inc(v_a_896_);
lean_dec_ref_known(v___x_895_, 1);
v___x_897_ = lean_alloc_closure((void*)(l_Lean_NameSet_contains___boxed), 2, 1);
lean_closure_set(v___x_897_, 0, v_a_896_);
v___x_898_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_898_, 0, v___f_870_);
lean_ctor_set(v___x_898_, 1, v___x_897_);
v___x_917_ = lean_st_ref_get(v_tokens_878_);
if (lean_obj_tag(v___x_917_) == 0)
{
lean_object* v_ref_918_; lean_object* v___x_919_; 
v_ref_918_ = lean_ctor_get(v_a_867_, 2);
lean_inc_ref(v___x_898_);
v___x_919_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_tokens(v___x_898_, v_env_872_);
if (lean_obj_tag(v___x_919_) == 0)
{
lean_object* v_a_920_; lean_object* v___x_922_; 
v_a_920_ = lean_ctor_get(v___x_919_, 0);
lean_inc_n(v_a_920_, 2);
lean_dec_ref_known(v___x_919_, 1);
if (v_isShared_877_ == 0)
{
lean_ctor_set(v___x_876_, 0, v_a_920_);
v___x_922_ = v___x_876_;
goto v_reusejp_921_;
}
else
{
lean_object* v_reuseFailAlloc_924_; 
v_reuseFailAlloc_924_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_924_, 0, v_a_920_);
v___x_922_ = v_reuseFailAlloc_924_;
goto v_reusejp_921_;
}
v_reusejp_921_:
{
lean_object* v___x_923_; 
v___x_923_ = lean_st_ref_swap(v_tokens_878_, v___x_922_);
lean_dec(v_tokens_878_);
lean_dec(v___x_923_);
v_tokens_900_ = v_a_920_;
v___y_901_ = v_a_865_;
v___y_902_ = v_a_866_;
v___y_903_ = v_a_867_;
v___y_904_ = v_a_868_;
goto v___jp_899_;
}
}
else
{
lean_object* v_a_925_; lean_object* v___x_927_; uint8_t v_isShared_928_; uint8_t v_isSharedCheck_936_; 
lean_dec_ref_known(v___x_898_, 2);
lean_dec(v_changes_879_);
lean_dec(v_tokens_878_);
lean_del_object(v___x_876_);
lean_dec(v_val_874_);
v_a_925_ = lean_ctor_get(v___x_919_, 0);
v_isSharedCheck_936_ = !lean_is_exclusive(v___x_919_);
if (v_isSharedCheck_936_ == 0)
{
v___x_927_ = v___x_919_;
v_isShared_928_ = v_isSharedCheck_936_;
goto v_resetjp_926_;
}
else
{
lean_inc(v_a_925_);
lean_dec(v___x_919_);
v___x_927_ = lean_box(0);
v_isShared_928_ = v_isSharedCheck_936_;
goto v_resetjp_926_;
}
v_resetjp_926_:
{
lean_object* v___x_929_; lean_object* v___x_930_; lean_object* v___x_931_; lean_object* v___x_932_; lean_object* v___x_934_; 
v___x_929_ = lean_io_error_to_string(v_a_925_);
v___x_930_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_930_, 0, v___x_929_);
v___x_931_ = l_Lean_MessageData_ofFormat(v___x_930_);
lean_inc(v_ref_918_);
v___x_932_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_932_, 0, v_ref_918_);
lean_ctor_set(v___x_932_, 1, v___x_931_);
if (v_isShared_928_ == 0)
{
lean_ctor_set(v___x_927_, 0, v___x_932_);
v___x_934_ = v___x_927_;
goto v_reusejp_933_;
}
else
{
lean_object* v_reuseFailAlloc_935_; 
v_reuseFailAlloc_935_ = lean_alloc_ctor(1, 1, 0);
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
lean_object* v_val_937_; 
lean_dec(v_tokens_878_);
lean_del_object(v___x_876_);
lean_dec_ref(v_env_872_);
v_val_937_ = lean_ctor_get(v___x_917_, 0);
lean_inc(v_val_937_);
lean_dec_ref_known(v___x_917_, 1);
v_tokens_900_ = v_val_937_;
v___y_901_ = v_a_865_;
v___y_902_ = v_a_866_;
v___y_903_ = v_a_867_;
v___y_904_ = v_a_868_;
goto v___jp_899_;
}
v___jp_899_:
{
lean_object* v___x_905_; 
lean_inc(v_val_874_);
v___x_905_ = lp_leanfran_x2dcpp_Leanfran_Check_Reading_change(v___x_898_, v_tokens_900_, v_val_874_, v___y_901_, v___y_902_, v___y_903_, v___y_904_);
lean_dec_ref(v_tokens_900_);
if (lean_obj_tag(v___x_905_) == 0)
{
lean_object* v_a_906_; lean_object* v___x_908_; uint8_t v_isShared_909_; uint8_t v_isSharedCheck_916_; 
v_a_906_ = lean_ctor_get(v___x_905_, 0);
v_isSharedCheck_916_ = !lean_is_exclusive(v___x_905_);
if (v_isSharedCheck_916_ == 0)
{
v___x_908_ = v___x_905_;
v_isShared_909_ = v_isSharedCheck_916_;
goto v_resetjp_907_;
}
else
{
lean_inc(v_a_906_);
lean_dec(v___x_905_);
v___x_908_ = lean_box(0);
v_isShared_909_ = v_isSharedCheck_916_;
goto v_resetjp_907_;
}
v_resetjp_907_:
{
lean_object* v___x_910_; lean_object* v___x_911_; lean_object* v___x_912_; lean_object* v___x_914_; 
v___x_910_ = lean_st_ref_take(v_changes_879_);
lean_inc(v_a_906_);
v___x_911_ = l_Std_DTreeMap_Internal_Impl_insert___at___00Lean_NameMap_insert_spec__0___redArg(v_val_874_, v_a_906_, v___x_910_);
v___x_912_ = lean_st_ref_put(v_changes_879_, v___x_911_);
lean_dec(v_changes_879_);
if (v_isShared_909_ == 0)
{
v___x_914_ = v___x_908_;
goto v_reusejp_913_;
}
else
{
lean_object* v_reuseFailAlloc_915_; 
v_reuseFailAlloc_915_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_915_, 0, v_a_906_);
v___x_914_ = v_reuseFailAlloc_915_;
goto v_reusejp_913_;
}
v_reusejp_913_:
{
return v___x_914_;
}
}
}
else
{
lean_dec(v_changes_879_);
lean_dec(v_val_874_);
return v___x_905_;
}
}
}
else
{
lean_object* v_a_938_; lean_object* v___x_940_; uint8_t v_isShared_941_; uint8_t v_isSharedCheck_945_; 
lean_dec(v_changes_879_);
lean_dec(v_tokens_878_);
lean_del_object(v___x_876_);
lean_dec(v_val_874_);
lean_dec_ref(v_env_872_);
lean_dec_ref(v___f_870_);
v_a_938_ = lean_ctor_get(v___x_895_, 0);
v_isSharedCheck_945_ = !lean_is_exclusive(v___x_895_);
if (v_isSharedCheck_945_ == 0)
{
v___x_940_ = v___x_895_;
v_isShared_941_ = v_isSharedCheck_945_;
goto v_resetjp_939_;
}
else
{
lean_inc(v_a_938_);
lean_dec(v___x_895_);
v___x_940_ = lean_box(0);
v_isShared_941_ = v_isSharedCheck_945_;
goto v_resetjp_939_;
}
v_resetjp_939_:
{
lean_object* v___x_943_; 
if (v_isShared_941_ == 0)
{
v___x_943_ = v___x_940_;
goto v_reusejp_942_;
}
else
{
lean_object* v_reuseFailAlloc_944_; 
v_reuseFailAlloc_944_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_944_, 0, v_a_938_);
v___x_943_ = v_reuseFailAlloc_944_;
goto v_reusejp_942_;
}
v_reusejp_942_:
{
return v___x_943_;
}
}
}
}
}
}
else
{
lean_object* v___x_947_; lean_object* v___x_948_; 
lean_dec(v___x_873_);
lean_dec_ref(v_env_872_);
lean_dec_ref(v___f_870_);
lean_dec_ref(v_judge_863_);
v___x_947_ = lean_box(0);
v___x_948_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_948_, 0, v___x_947_);
return v___x_948_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax___boxed(lean_object* v_judge_949_, lean_object* v_stmt_950_, lean_object* v_a_951_, lean_object* v_a_952_, lean_object* v_a_953_, lean_object* v_a_954_, lean_object* v_a_955_){
_start:
{
lean_object* v_res_956_; 
v_res_956_ = lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax(v_judge_949_, v_stmt_950_, v_a_951_, v_a_952_, v_a_953_, v_a_954_);
lean_dec(v_a_954_);
lean_dec_ref(v_a_953_);
lean_dec(v_a_952_);
lean_dec_ref(v_a_951_);
lean_dec(v_stmt_950_);
return v_res_956_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0(lean_object* v_judge_957_, lean_object* v_as_958_, size_t v_sz_959_, size_t v_i_960_, lean_object* v_b_961_, lean_object* v___y_962_, lean_object* v___y_963_, lean_object* v___y_964_, lean_object* v___y_965_){
_start:
{
lean_object* v___x_967_; 
v___x_967_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___redArg(v_judge_957_, v_as_958_, v_sz_959_, v_i_960_, v_b_961_, v___y_964_);
return v___x_967_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0___boxed(lean_object* v_judge_968_, lean_object* v_as_969_, lean_object* v_sz_970_, lean_object* v_i_971_, lean_object* v_b_972_, lean_object* v___y_973_, lean_object* v___y_974_, lean_object* v___y_975_, lean_object* v___y_976_, lean_object* v___y_977_){
_start:
{
size_t v_sz_boxed_978_; size_t v_i_boxed_979_; lean_object* v_res_980_; 
v_sz_boxed_978_ = lean_unbox_usize(v_sz_970_);
lean_dec(v_sz_970_);
v_i_boxed_979_ = lean_unbox_usize(v_i_971_);
lean_dec(v_i_971_);
v_res_980_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_changedSyntax_spec__0_spec__0(v_judge_968_, v_as_969_, v_sz_boxed_978_, v_i_boxed_979_, v_b_972_, v___y_973_, v___y_974_, v___y_975_, v___y_976_);
lean_dec(v___y_976_);
lean_dec_ref(v___y_975_);
lean_dec(v___y_974_);
lean_dec_ref(v___y_973_);
lean_dec_ref(v_as_969_);
lean_dec_ref(v_judge_968_);
return v_res_980_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0(lean_object* v___x_981_, uint8_t v_a_982_, lean_object* v_judge_983_, uint8_t v___x_984_, lean_object* v_as_985_, size_t v_i_986_, size_t v_stop_987_){
_start:
{
uint8_t v___x_988_; 
v___x_988_ = lean_usize_dec_eq(v_i_986_, v_stop_987_);
if (v___x_988_ == 0)
{
uint8_t v___x_989_; uint8_t v___y_991_; lean_object* v___x_995_; lean_object* v___x_996_; 
v___x_989_ = 1;
v___x_995_ = lean_array_uget_borrowed(v_as_985_, v_i_986_);
v___x_996_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v___x_981_, v___x_995_);
if (lean_obj_tag(v___x_996_) == 0)
{
v___y_991_ = v_a_982_;
goto v___jp_990_;
}
else
{
lean_object* v_val_997_; lean_object* v_policy_998_; lean_object* v_toolchain_999_; uint8_t v___x_1000_; 
v_val_997_ = lean_ctor_get(v___x_996_, 0);
lean_inc(v_val_997_);
lean_dec_ref_known(v___x_996_, 1);
v_policy_998_ = lean_ctor_get(v_judge_983_, 0);
v_toolchain_999_ = lean_ctor_get(v_judge_983_, 1);
v___x_1000_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_val_997_, v_toolchain_999_);
if (v___x_1000_ == 0)
{
lean_object* v_library_1001_; uint8_t v___x_1002_; 
v_library_1001_ = lean_ctor_get(v_policy_998_, 0);
v___x_1002_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_1001_, v_val_997_);
lean_dec(v_val_997_);
if (v___x_1002_ == 0)
{
v___y_991_ = v_a_982_;
goto v___jp_990_;
}
else
{
v___y_991_ = v___x_984_;
goto v___jp_990_;
}
}
else
{
lean_dec(v_val_997_);
if (v___x_1000_ == 0)
{
v___y_991_ = v_a_982_;
goto v___jp_990_;
}
else
{
v___y_991_ = v___x_984_;
goto v___jp_990_;
}
}
}
v___jp_990_:
{
if (v___y_991_ == 0)
{
size_t v___x_992_; size_t v___x_993_; 
v___x_992_ = ((size_t)1ULL);
v___x_993_ = lean_usize_add(v_i_986_, v___x_992_);
v_i_986_ = v___x_993_;
goto _start;
}
else
{
return v___x_989_;
}
}
}
else
{
uint8_t v___x_1003_; 
v___x_1003_ = 0;
return v___x_1003_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0___boxed(lean_object* v___x_1004_, lean_object* v_a_1005_, lean_object* v_judge_1006_, lean_object* v___x_1007_, lean_object* v_as_1008_, lean_object* v_i_1009_, lean_object* v_stop_1010_){
_start:
{
uint8_t v_a_6263__boxed_1011_; uint8_t v___x_6264__boxed_1012_; size_t v_i_boxed_1013_; size_t v_stop_boxed_1014_; uint8_t v_res_1015_; lean_object* v_r_1016_; 
v_a_6263__boxed_1011_ = lean_unbox(v_a_1005_);
v___x_6264__boxed_1012_ = lean_unbox(v___x_1007_);
v_i_boxed_1013_ = lean_unbox_usize(v_i_1009_);
lean_dec(v_i_1009_);
v_stop_boxed_1014_ = lean_unbox_usize(v_stop_1010_);
lean_dec(v_stop_1010_);
v_res_1015_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0(v___x_1004_, v_a_6263__boxed_1011_, v_judge_1006_, v___x_6264__boxed_1012_, v_as_1008_, v_i_boxed_1013_, v_stop_boxed_1014_);
lean_dec_ref(v_as_1008_);
lean_dec_ref(v_judge_1006_);
lean_dec_ref(v___x_1004_);
v_r_1016_ = lean_box(v_res_1015_);
return v_r_1016_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0(lean_object* v___x_1017_, lean_object* v_judge_1018_, uint8_t v_a_1019_, uint8_t v___x_1020_, lean_object* v_as_1021_, size_t v_i_1022_, size_t v_stop_1023_){
_start:
{
uint8_t v___x_1024_; 
v___x_1024_ = lean_usize_dec_eq(v_i_1022_, v_stop_1023_);
if (v___x_1024_ == 0)
{
uint8_t v___x_1025_; uint8_t v___y_1027_; lean_object* v___x_1031_; lean_object* v___x_1032_; 
v___x_1025_ = 1;
v___x_1031_ = lean_array_uget_borrowed(v_as_1021_, v_i_1022_);
v___x_1032_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v___x_1017_, v___x_1031_);
if (lean_obj_tag(v___x_1032_) == 0)
{
v___y_1027_ = v_a_1019_;
goto v___jp_1026_;
}
else
{
lean_object* v_val_1033_; lean_object* v_policy_1034_; lean_object* v_toolchain_1035_; uint8_t v___x_1036_; 
v_val_1033_ = lean_ctor_get(v___x_1032_, 0);
lean_inc(v_val_1033_);
lean_dec_ref_known(v___x_1032_, 1);
v_policy_1034_ = lean_ctor_get(v_judge_1018_, 0);
v_toolchain_1035_ = lean_ctor_get(v_judge_1018_, 1);
v___x_1036_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_val_1033_, v_toolchain_1035_);
if (v___x_1036_ == 0)
{
lean_object* v_library_1037_; uint8_t v___x_1038_; 
v_library_1037_ = lean_ctor_get(v_policy_1034_, 0);
v___x_1038_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_1037_, v_val_1033_);
lean_dec(v_val_1033_);
if (v___x_1038_ == 0)
{
v___y_1027_ = v_a_1019_;
goto v___jp_1026_;
}
else
{
v___y_1027_ = v___x_1020_;
goto v___jp_1026_;
}
}
else
{
lean_dec(v_val_1033_);
if (v___x_1036_ == 0)
{
v___y_1027_ = v_a_1019_;
goto v___jp_1026_;
}
else
{
v___y_1027_ = v___x_1020_;
goto v___jp_1026_;
}
}
}
v___jp_1026_:
{
if (v___y_1027_ == 0)
{
size_t v___x_1028_; size_t v___x_1029_; uint8_t v___x_1030_; 
v___x_1028_ = ((size_t)1ULL);
v___x_1029_ = lean_usize_add(v_i_1022_, v___x_1028_);
v___x_1030_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00__private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0_spec__0(v___x_1017_, v_a_1019_, v_judge_1018_, v___x_1020_, v_as_1021_, v___x_1029_, v_stop_1023_);
return v___x_1030_;
}
else
{
return v___x_1025_;
}
}
}
else
{
uint8_t v___x_1039_; 
v___x_1039_ = 0;
return v___x_1039_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0___boxed(lean_object* v___x_1040_, lean_object* v_judge_1041_, lean_object* v_a_1042_, lean_object* v___x_1043_, lean_object* v_as_1044_, lean_object* v_i_1045_, lean_object* v_stop_1046_){
_start:
{
uint8_t v_a_6298__boxed_1047_; uint8_t v___x_6299__boxed_1048_; size_t v_i_boxed_1049_; size_t v_stop_boxed_1050_; uint8_t v_res_1051_; lean_object* v_r_1052_; 
v_a_6298__boxed_1047_ = lean_unbox(v_a_1042_);
v___x_6299__boxed_1048_ = lean_unbox(v___x_1043_);
v_i_boxed_1049_ = lean_unbox_usize(v_i_1045_);
lean_dec(v_i_1045_);
v_stop_boxed_1050_ = lean_unbox_usize(v_stop_1046_);
lean_dec(v_stop_1046_);
v_res_1051_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0(v___x_1040_, v_judge_1041_, v_a_6298__boxed_1047_, v___x_6299__boxed_1048_, v_as_1044_, v_i_boxed_1049_, v_stop_boxed_1050_);
lean_dec_ref(v_as_1044_);
lean_dec_ref(v_judge_1041_);
lean_dec_ref(v___x_1040_);
v_r_1052_ = lean_box(v_res_1051_);
return v_r_1052_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1(lean_object* v___x_1053_, lean_object* v_judge_1054_, uint8_t v_a_1055_, uint8_t v___x_1056_, lean_object* v_as_1057_, size_t v_i_1058_, size_t v_stop_1059_){
_start:
{
uint8_t v___x_1064_; 
v___x_1064_ = lean_usize_dec_eq(v_i_1058_, v_stop_1059_);
if (v___x_1064_ == 0)
{
lean_object* v___x_1065_; lean_object* v___x_1066_; lean_object* v___x_1067_; lean_object* v___x_1068_; uint8_t v___x_1069_; 
v___x_1065_ = lean_array_uget_borrowed(v_as_1057_, v_i_1058_);
lean_inc(v___x_1065_);
v___x_1066_ = l_Lean_Expr_getUsedConstants(v___x_1065_);
v___x_1067_ = lean_unsigned_to_nat(0u);
v___x_1068_ = lean_array_get_size(v___x_1066_);
v___x_1069_ = lean_nat_dec_lt(v___x_1067_, v___x_1068_);
if (v___x_1069_ == 0)
{
lean_dec_ref(v___x_1066_);
goto v___jp_1060_;
}
else
{
if (v___x_1069_ == 0)
{
lean_dec_ref(v___x_1066_);
goto v___jp_1060_;
}
else
{
size_t v___x_1070_; size_t v___x_1071_; uint8_t v___x_1072_; 
v___x_1070_ = ((size_t)0ULL);
v___x_1071_ = lean_usize_of_nat(v___x_1068_);
v___x_1072_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__0(v___x_1053_, v_judge_1054_, v_a_1055_, v___x_1056_, v___x_1066_, v___x_1070_, v___x_1071_);
lean_dec_ref(v___x_1066_);
if (v___x_1072_ == 0)
{
goto v___jp_1060_;
}
else
{
return v___x_1072_;
}
}
}
}
else
{
uint8_t v___x_1073_; 
v___x_1073_ = 0;
return v___x_1073_;
}
v___jp_1060_:
{
size_t v___x_1061_; size_t v___x_1062_; 
v___x_1061_ = ((size_t)1ULL);
v___x_1062_ = lean_usize_add(v_i_1058_, v___x_1061_);
v_i_1058_ = v___x_1062_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1___boxed(lean_object* v___x_1074_, lean_object* v_judge_1075_, lean_object* v_a_1076_, lean_object* v___x_1077_, lean_object* v_as_1078_, lean_object* v_i_1079_, lean_object* v_stop_1080_){
_start:
{
uint8_t v_a_6333__boxed_1081_; uint8_t v___x_6334__boxed_1082_; size_t v_i_boxed_1083_; size_t v_stop_boxed_1084_; uint8_t v_res_1085_; lean_object* v_r_1086_; 
v_a_6333__boxed_1081_ = lean_unbox(v_a_1076_);
v___x_6334__boxed_1082_ = lean_unbox(v___x_1077_);
v_i_boxed_1083_ = lean_unbox_usize(v_i_1079_);
lean_dec(v_i_1079_);
v_stop_boxed_1084_ = lean_unbox_usize(v_stop_1080_);
lean_dec(v_stop_1080_);
v_res_1085_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1(v___x_1074_, v_judge_1075_, v_a_6333__boxed_1081_, v___x_6334__boxed_1082_, v_as_1078_, v_i_boxed_1083_, v_stop_boxed_1084_);
lean_dec_ref(v_as_1078_);
lean_dec_ref(v_judge_1075_);
lean_dec_ref(v___x_1074_);
v_r_1086_ = lean_box(v_res_1085_);
return v_r_1086_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0(void){
_start:
{
lean_object* v___x_1087_; lean_object* v_dummy_1088_; 
v___x_1087_ = lean_box(0);
v_dummy_1088_ = l_Lean_Expr_sort___override(v___x_1087_);
return v_dummy_1088_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(lean_object* v___x_1089_, lean_object* v_judge_1090_, lean_object* v_init_1091_, lean_object* v_x_1092_, lean_object* v___y_1093_){
_start:
{
lean_object* v_d_1096_; 
if (lean_obj_tag(v_x_1092_) == 0)
{
lean_object* v_k_1099_; lean_object* v_l_1100_; lean_object* v_r_1101_; lean_object* v___x_1102_; lean_object* v___x_1103_; 
v_k_1099_ = lean_ctor_get(v_x_1092_, 1);
lean_inc(v_k_1099_);
v_l_1100_ = lean_ctor_get(v_x_1092_, 3);
lean_inc(v_l_1100_);
v_r_1101_ = lean_ctor_get(v_x_1092_, 4);
lean_inc(v_r_1101_);
lean_dec_ref_known(v_x_1092_, 5);
v___x_1102_ = lean_box(0);
lean_inc_ref(v___x_1089_);
v___x_1103_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1089_, v_judge_1090_, v_init_1091_, v_l_1100_, v___y_1093_);
if (lean_obj_tag(v___x_1103_) == 0)
{
lean_object* v_a_1104_; 
v_a_1104_ = lean_ctor_get(v___x_1103_, 0);
lean_inc(v_a_1104_);
lean_dec_ref_known(v___x_1103_, 1);
if (lean_obj_tag(v_a_1104_) == 0)
{
lean_object* v_a_1105_; 
lean_dec(v_r_1101_);
lean_dec(v_k_1099_);
lean_dec_ref(v___x_1089_);
v_a_1105_ = lean_ctor_get(v_a_1104_, 0);
lean_inc(v_a_1105_);
lean_dec_ref_known(v_a_1104_, 1);
v_d_1096_ = v_a_1105_;
goto v___jp_1095_;
}
else
{
lean_object* v_a_1106_; lean_object* v___x_1108_; uint8_t v_isShared_1109_; uint8_t v_isSharedCheck_1179_; 
v_a_1106_ = lean_ctor_get(v_a_1104_, 0);
v_isSharedCheck_1179_ = !lean_is_exclusive(v_a_1104_);
if (v_isSharedCheck_1179_ == 0)
{
v___x_1108_ = v_a_1104_;
v_isShared_1109_ = v_isSharedCheck_1179_;
goto v_resetjp_1107_;
}
else
{
lean_inc(v_a_1106_);
lean_dec(v_a_1104_);
v___x_1108_ = lean_box(0);
v_isShared_1109_ = v_isSharedCheck_1179_;
goto v_resetjp_1107_;
}
v_resetjp_1107_:
{
lean_object* v_snd_1110_; lean_object* v___x_1112_; uint8_t v_isShared_1113_; uint8_t v_isSharedCheck_1177_; 
v_snd_1110_ = lean_ctor_get(v_a_1106_, 1);
v_isSharedCheck_1177_ = !lean_is_exclusive(v_a_1106_);
if (v_isSharedCheck_1177_ == 0)
{
lean_object* v_unused_1178_; 
v_unused_1178_ = lean_ctor_get(v_a_1106_, 0);
lean_dec(v_unused_1178_);
v___x_1112_ = v_a_1106_;
v_isShared_1113_ = v_isSharedCheck_1177_;
goto v_resetjp_1111_;
}
else
{
lean_inc(v_snd_1110_);
lean_dec(v_a_1106_);
v___x_1112_ = lean_box(0);
v_isShared_1113_ = v_isSharedCheck_1177_;
goto v_resetjp_1111_;
}
v_resetjp_1111_:
{
lean_object* v___x_1120_; 
v___x_1120_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v___x_1089_, v_k_1099_);
if (lean_obj_tag(v___x_1120_) == 0)
{
lean_del_object(v___x_1108_);
goto v___jp_1114_;
}
else
{
lean_object* v_policy_1121_; lean_object* v_val_1122_; lean_object* v_toolchain_1123_; lean_object* v_library_1124_; lean_object* v_models_1125_; uint8_t v___x_1126_; 
v_policy_1121_ = lean_ctor_get(v_judge_1090_, 0);
v_val_1122_ = lean_ctor_get(v___x_1120_, 0);
lean_inc(v_val_1122_);
v_toolchain_1123_ = lean_ctor_get(v_judge_1090_, 1);
v_library_1124_ = lean_ctor_get(v_policy_1121_, 0);
v_models_1125_ = lean_ctor_get(v_policy_1121_, 1);
v___x_1126_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_models_1125_, v_val_1122_);
lean_dec(v_val_1122_);
if (v___x_1126_ == 0)
{
lean_object* v___x_1127_; lean_object* v_a_1128_; lean_object* v___x_1130_; uint8_t v_isShared_1131_; uint8_t v_isSharedCheck_1176_; 
lean_del_object(v___x_1112_);
v___x_1127_ = l_Lean_Meta_isInstance___redArg(v_k_1099_, v___y_1093_);
v_a_1128_ = lean_ctor_get(v___x_1127_, 0);
v_isSharedCheck_1176_ = !lean_is_exclusive(v___x_1127_);
if (v_isSharedCheck_1176_ == 0)
{
v___x_1130_ = v___x_1127_;
v_isShared_1131_ = v_isSharedCheck_1176_;
goto v_resetjp_1129_;
}
else
{
lean_inc(v_a_1128_);
lean_dec(v___x_1127_);
v___x_1130_ = lean_box(0);
v_isShared_1131_ = v_isSharedCheck_1176_;
goto v_resetjp_1129_;
}
v_resetjp_1129_:
{
lean_object* v___y_1136_; uint8_t v___y_1172_; 
if (lean_obj_tag(v___x_1120_) == 0)
{
v___y_1172_ = v___x_1126_;
goto v___jp_1171_;
}
else
{
lean_object* v_val_1173_; uint8_t v___x_1174_; 
v_val_1173_ = lean_ctor_get(v___x_1120_, 0);
lean_inc(v_val_1173_);
v___x_1174_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_val_1173_, v_toolchain_1123_);
if (v___x_1174_ == 0)
{
uint8_t v___x_1175_; 
v___x_1175_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_1124_, v_val_1173_);
lean_dec(v_val_1173_);
v___y_1172_ = v___x_1175_;
goto v___jp_1171_;
}
else
{
lean_dec(v_val_1173_);
v___y_1172_ = v___x_1174_;
goto v___jp_1171_;
}
}
v___jp_1132_:
{
lean_object* v___x_1133_; 
v___x_1133_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1133_, 0, v___x_1102_);
lean_ctor_set(v___x_1133_, 1, v_snd_1110_);
v_init_1091_ = v___x_1133_;
v_x_1092_ = v_r_1101_;
goto _start;
}
v___jp_1135_:
{
lean_object* v___x_1137_; lean_object* v___x_1139_; 
v___x_1137_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1137_, 0, v_k_1099_);
lean_ctor_set(v___x_1137_, 1, v___y_1136_);
if (v_isShared_1131_ == 0)
{
lean_ctor_set_tag(v___x_1130_, 1);
lean_ctor_set(v___x_1130_, 0, v___x_1137_);
v___x_1139_ = v___x_1130_;
goto v_reusejp_1138_;
}
else
{
lean_object* v_reuseFailAlloc_1144_; 
v_reuseFailAlloc_1144_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1144_, 0, v___x_1137_);
v___x_1139_ = v_reuseFailAlloc_1144_;
goto v_reusejp_1138_;
}
v_reusejp_1138_:
{
lean_object* v___x_1141_; 
if (v_isShared_1109_ == 0)
{
lean_ctor_set(v___x_1108_, 0, v___x_1139_);
v___x_1141_ = v___x_1108_;
goto v_reusejp_1140_;
}
else
{
lean_object* v_reuseFailAlloc_1143_; 
v_reuseFailAlloc_1143_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1143_, 0, v___x_1139_);
v___x_1141_ = v_reuseFailAlloc_1143_;
goto v_reusejp_1140_;
}
v_reusejp_1140_:
{
lean_object* v___x_1142_; 
v___x_1142_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1142_, 0, v___x_1141_);
lean_ctor_set(v___x_1142_, 1, v_snd_1110_);
v_d_1096_ = v___x_1142_;
goto v___jp_1095_;
}
}
}
v___jp_1145_:
{
if (lean_obj_tag(v___x_1120_) == 0)
{
lean_object* v___x_1146_; 
v___x_1146_ = lean_box(0);
v___y_1136_ = v___x_1146_;
goto v___jp_1135_;
}
else
{
lean_object* v_val_1147_; 
v_val_1147_ = lean_ctor_get(v___x_1120_, 0);
lean_inc(v_val_1147_);
lean_dec_ref_known(v___x_1120_, 1);
v___y_1136_ = v_val_1147_;
goto v___jp_1135_;
}
}
v___jp_1148_:
{
uint8_t v___x_1149_; 
v___x_1149_ = lean_unbox(v_a_1128_);
if (v___x_1149_ == 0)
{
lean_del_object(v___x_1130_);
lean_dec(v_a_1128_);
lean_dec_ref_known(v___x_1120_, 1);
lean_del_object(v___x_1108_);
lean_dec(v_k_1099_);
goto v___jp_1132_;
}
else
{
lean_object* v___x_1150_; 
lean_inc(v_k_1099_);
lean_inc_ref(v___x_1089_);
v___x_1150_ = l_Lean_Environment_find_x3f(v___x_1089_, v_k_1099_, v___x_1126_);
if (lean_obj_tag(v___x_1150_) == 1)
{
lean_object* v_val_1151_; lean_object* v___x_1152_; lean_object* v___x_1153_; lean_object* v_dummy_1154_; lean_object* v_nargs_1155_; lean_object* v___x_1156_; lean_object* v___x_1157_; lean_object* v___x_1158_; lean_object* v___x_1159_; lean_object* v___x_1160_; lean_object* v___x_1161_; uint8_t v___x_1162_; 
v_val_1151_ = lean_ctor_get(v___x_1150_, 0);
lean_inc(v_val_1151_);
lean_dec_ref_known(v___x_1150_, 1);
v___x_1152_ = l_Lean_ConstantInfo_type(v_val_1151_);
lean_dec(v_val_1151_);
v___x_1153_ = l_Lean_Expr_getForallBody(v___x_1152_);
lean_dec_ref(v___x_1152_);
v_dummy_1154_ = lean_obj_once(&lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0);
v_nargs_1155_ = l_Lean_Expr_getAppNumArgs(v___x_1153_);
lean_inc(v_nargs_1155_);
v___x_1156_ = lean_mk_array(v_nargs_1155_, v_dummy_1154_);
v___x_1157_ = lean_unsigned_to_nat(1u);
v___x_1158_ = lean_nat_sub(v_nargs_1155_, v___x_1157_);
lean_dec(v_nargs_1155_);
v___x_1159_ = l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(v___x_1153_, v___x_1156_, v___x_1158_);
v___x_1160_ = lean_unsigned_to_nat(0u);
v___x_1161_ = lean_array_get_size(v___x_1159_);
v___x_1162_ = lean_nat_dec_lt(v___x_1160_, v___x_1161_);
if (v___x_1162_ == 0)
{
lean_dec_ref(v___x_1159_);
lean_dec(v_a_1128_);
lean_dec(v_r_1101_);
lean_dec_ref(v___x_1089_);
goto v___jp_1145_;
}
else
{
if (v___x_1162_ == 0)
{
lean_dec_ref(v___x_1159_);
lean_dec(v_a_1128_);
lean_dec(v_r_1101_);
lean_dec_ref(v___x_1089_);
goto v___jp_1145_;
}
else
{
size_t v___x_1163_; size_t v___x_1164_; uint8_t v___x_1165_; uint8_t v___x_1166_; 
v___x_1163_ = ((size_t)0ULL);
v___x_1164_ = lean_usize_of_nat(v___x_1161_);
v___x_1165_ = lean_unbox(v_a_1128_);
lean_dec(v_a_1128_);
v___x_1166_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1(v___x_1089_, v_judge_1090_, v___x_1165_, v___x_1126_, v___x_1159_, v___x_1163_, v___x_1164_);
lean_dec_ref(v___x_1159_);
if (v___x_1166_ == 0)
{
lean_dec(v_r_1101_);
lean_dec_ref(v___x_1089_);
goto v___jp_1145_;
}
else
{
lean_object* v___x_1167_; 
lean_del_object(v___x_1130_);
lean_dec_ref_known(v___x_1120_, 1);
lean_del_object(v___x_1108_);
lean_dec(v_k_1099_);
v___x_1167_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1167_, 0, v___x_1102_);
lean_ctor_set(v___x_1167_, 1, v_snd_1110_);
v_init_1091_ = v___x_1167_;
v_x_1092_ = v_r_1101_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_1169_; 
lean_dec(v___x_1150_);
lean_del_object(v___x_1130_);
lean_dec(v_a_1128_);
lean_dec_ref_known(v___x_1120_, 1);
lean_del_object(v___x_1108_);
lean_dec(v_k_1099_);
v___x_1169_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1169_, 0, v___x_1102_);
lean_ctor_set(v___x_1169_, 1, v_snd_1110_);
v_init_1091_ = v___x_1169_;
v_x_1092_ = v_r_1101_;
goto _start;
}
}
}
v___jp_1171_:
{
if (v___y_1172_ == 0)
{
goto v___jp_1148_;
}
else
{
if (v___x_1126_ == 0)
{
lean_del_object(v___x_1130_);
lean_dec(v_a_1128_);
lean_dec_ref_known(v___x_1120_, 1);
lean_del_object(v___x_1108_);
lean_dec(v_k_1099_);
goto v___jp_1132_;
}
else
{
goto v___jp_1148_;
}
}
}
}
}
else
{
lean_dec_ref_known(v___x_1120_, 1);
lean_del_object(v___x_1108_);
goto v___jp_1114_;
}
}
v___jp_1114_:
{
lean_object* v___x_1115_; lean_object* v___x_1117_; 
v___x_1115_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1115_, 0, v_k_1099_);
lean_ctor_set(v___x_1115_, 1, v_snd_1110_);
if (v_isShared_1113_ == 0)
{
lean_ctor_set(v___x_1112_, 1, v___x_1115_);
lean_ctor_set(v___x_1112_, 0, v___x_1102_);
v___x_1117_ = v___x_1112_;
goto v_reusejp_1116_;
}
else
{
lean_object* v_reuseFailAlloc_1119_; 
v_reuseFailAlloc_1119_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1119_, 0, v___x_1102_);
lean_ctor_set(v_reuseFailAlloc_1119_, 1, v___x_1115_);
v___x_1117_ = v_reuseFailAlloc_1119_;
goto v_reusejp_1116_;
}
v_reusejp_1116_:
{
v_init_1091_ = v___x_1117_;
v_x_1092_ = v_r_1101_;
goto _start;
}
}
}
}
}
}
else
{
lean_dec(v_r_1101_);
lean_dec(v_k_1099_);
lean_dec_ref(v___x_1089_);
return v___x_1103_;
}
}
else
{
lean_object* v___x_1180_; lean_object* v___x_1181_; 
lean_dec_ref(v___x_1089_);
v___x_1180_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1180_, 0, v_init_1091_);
v___x_1181_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1181_, 0, v___x_1180_);
return v___x_1181_;
}
v___jp_1095_:
{
lean_object* v___x_1097_; lean_object* v___x_1098_; 
v___x_1097_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1097_, 0, v_d_1096_);
v___x_1098_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1098_, 0, v___x_1097_);
return v___x_1098_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___boxed(lean_object* v___x_1182_, lean_object* v_judge_1183_, lean_object* v_init_1184_, lean_object* v_x_1185_, lean_object* v___y_1186_, lean_object* v___y_1187_){
_start:
{
lean_object* v_res_1188_; 
v_res_1188_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1182_, v_judge_1183_, v_init_1184_, v_x_1185_, v___y_1186_);
lean_dec(v___y_1186_);
lean_dec_ref(v_judge_1183_);
return v_res_1188_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2(lean_object* v___x_1189_, lean_object* v_judge_1190_, lean_object* v_init_1191_, lean_object* v_x_1192_, lean_object* v___y_1193_, lean_object* v___y_1194_, lean_object* v___y_1195_, lean_object* v___y_1196_){
_start:
{
lean_object* v_d_1199_; 
if (lean_obj_tag(v_x_1192_) == 0)
{
lean_object* v_k_1202_; lean_object* v_l_1203_; lean_object* v_r_1204_; lean_object* v___x_1205_; lean_object* v___x_1206_; 
v_k_1202_ = lean_ctor_get(v_x_1192_, 1);
lean_inc(v_k_1202_);
v_l_1203_ = lean_ctor_get(v_x_1192_, 3);
lean_inc(v_l_1203_);
v_r_1204_ = lean_ctor_get(v_x_1192_, 4);
lean_inc(v_r_1204_);
lean_dec_ref_known(v_x_1192_, 5);
v___x_1205_ = lean_box(0);
lean_inc_ref(v___x_1189_);
v___x_1206_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1189_, v_judge_1190_, v_init_1191_, v_l_1203_, v___y_1196_);
if (lean_obj_tag(v___x_1206_) == 0)
{
lean_object* v_a_1207_; 
v_a_1207_ = lean_ctor_get(v___x_1206_, 0);
lean_inc(v_a_1207_);
lean_dec_ref_known(v___x_1206_, 1);
if (lean_obj_tag(v_a_1207_) == 0)
{
lean_object* v_a_1208_; 
lean_dec(v_r_1204_);
lean_dec(v_k_1202_);
lean_dec_ref(v___x_1189_);
v_a_1208_ = lean_ctor_get(v_a_1207_, 0);
lean_inc(v_a_1208_);
lean_dec_ref_known(v_a_1207_, 1);
v_d_1199_ = v_a_1208_;
goto v___jp_1198_;
}
else
{
lean_object* v_a_1209_; lean_object* v___x_1211_; uint8_t v_isShared_1212_; uint8_t v_isSharedCheck_1282_; 
v_a_1209_ = lean_ctor_get(v_a_1207_, 0);
v_isSharedCheck_1282_ = !lean_is_exclusive(v_a_1207_);
if (v_isSharedCheck_1282_ == 0)
{
v___x_1211_ = v_a_1207_;
v_isShared_1212_ = v_isSharedCheck_1282_;
goto v_resetjp_1210_;
}
else
{
lean_inc(v_a_1209_);
lean_dec(v_a_1207_);
v___x_1211_ = lean_box(0);
v_isShared_1212_ = v_isSharedCheck_1282_;
goto v_resetjp_1210_;
}
v_resetjp_1210_:
{
lean_object* v_snd_1213_; lean_object* v___x_1215_; uint8_t v_isShared_1216_; uint8_t v_isSharedCheck_1280_; 
v_snd_1213_ = lean_ctor_get(v_a_1209_, 1);
v_isSharedCheck_1280_ = !lean_is_exclusive(v_a_1209_);
if (v_isSharedCheck_1280_ == 0)
{
lean_object* v_unused_1281_; 
v_unused_1281_ = lean_ctor_get(v_a_1209_, 0);
lean_dec(v_unused_1281_);
v___x_1215_ = v_a_1209_;
v_isShared_1216_ = v_isSharedCheck_1280_;
goto v_resetjp_1214_;
}
else
{
lean_inc(v_snd_1213_);
lean_dec(v_a_1209_);
v___x_1215_ = lean_box(0);
v_isShared_1216_ = v_isSharedCheck_1280_;
goto v_resetjp_1214_;
}
v_resetjp_1214_:
{
lean_object* v___x_1223_; 
v___x_1223_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v___x_1189_, v_k_1202_);
if (lean_obj_tag(v___x_1223_) == 0)
{
lean_del_object(v___x_1211_);
goto v___jp_1217_;
}
else
{
lean_object* v_policy_1224_; lean_object* v_val_1225_; lean_object* v_toolchain_1226_; lean_object* v_library_1227_; lean_object* v_models_1228_; uint8_t v___x_1229_; 
v_policy_1224_ = lean_ctor_get(v_judge_1190_, 0);
v_val_1225_ = lean_ctor_get(v___x_1223_, 0);
lean_inc(v_val_1225_);
v_toolchain_1226_ = lean_ctor_get(v_judge_1190_, 1);
v_library_1227_ = lean_ctor_get(v_policy_1224_, 0);
v_models_1228_ = lean_ctor_get(v_policy_1224_, 1);
v___x_1229_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_models_1228_, v_val_1225_);
lean_dec(v_val_1225_);
if (v___x_1229_ == 0)
{
lean_object* v___x_1230_; lean_object* v_a_1231_; lean_object* v___x_1233_; uint8_t v_isShared_1234_; uint8_t v_isSharedCheck_1279_; 
lean_del_object(v___x_1215_);
v___x_1230_ = l_Lean_Meta_isInstance___redArg(v_k_1202_, v___y_1196_);
v_a_1231_ = lean_ctor_get(v___x_1230_, 0);
v_isSharedCheck_1279_ = !lean_is_exclusive(v___x_1230_);
if (v_isSharedCheck_1279_ == 0)
{
v___x_1233_ = v___x_1230_;
v_isShared_1234_ = v_isSharedCheck_1279_;
goto v_resetjp_1232_;
}
else
{
lean_inc(v_a_1231_);
lean_dec(v___x_1230_);
v___x_1233_ = lean_box(0);
v_isShared_1234_ = v_isSharedCheck_1279_;
goto v_resetjp_1232_;
}
v_resetjp_1232_:
{
lean_object* v___y_1239_; uint8_t v___y_1275_; 
if (lean_obj_tag(v___x_1223_) == 0)
{
v___y_1275_ = v___x_1229_;
goto v___jp_1274_;
}
else
{
lean_object* v_val_1276_; uint8_t v___x_1277_; 
v_val_1276_ = lean_ctor_get(v___x_1223_, 0);
lean_inc(v_val_1276_);
v___x_1277_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_val_1276_, v_toolchain_1226_);
if (v___x_1277_ == 0)
{
uint8_t v___x_1278_; 
v___x_1278_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_within(v_library_1227_, v_val_1276_);
lean_dec(v_val_1276_);
v___y_1275_ = v___x_1278_;
goto v___jp_1274_;
}
else
{
lean_dec(v_val_1276_);
v___y_1275_ = v___x_1277_;
goto v___jp_1274_;
}
}
v___jp_1235_:
{
lean_object* v___x_1236_; lean_object* v___x_1237_; 
v___x_1236_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1236_, 0, v___x_1205_);
lean_ctor_set(v___x_1236_, 1, v_snd_1213_);
v___x_1237_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1189_, v_judge_1190_, v___x_1236_, v_r_1204_, v___y_1196_);
return v___x_1237_;
}
v___jp_1238_:
{
lean_object* v___x_1240_; lean_object* v___x_1242_; 
v___x_1240_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1240_, 0, v_k_1202_);
lean_ctor_set(v___x_1240_, 1, v___y_1239_);
if (v_isShared_1234_ == 0)
{
lean_ctor_set_tag(v___x_1233_, 1);
lean_ctor_set(v___x_1233_, 0, v___x_1240_);
v___x_1242_ = v___x_1233_;
goto v_reusejp_1241_;
}
else
{
lean_object* v_reuseFailAlloc_1247_; 
v_reuseFailAlloc_1247_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1247_, 0, v___x_1240_);
v___x_1242_ = v_reuseFailAlloc_1247_;
goto v_reusejp_1241_;
}
v_reusejp_1241_:
{
lean_object* v___x_1244_; 
if (v_isShared_1212_ == 0)
{
lean_ctor_set(v___x_1211_, 0, v___x_1242_);
v___x_1244_ = v___x_1211_;
goto v_reusejp_1243_;
}
else
{
lean_object* v_reuseFailAlloc_1246_; 
v_reuseFailAlloc_1246_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1246_, 0, v___x_1242_);
v___x_1244_ = v_reuseFailAlloc_1246_;
goto v_reusejp_1243_;
}
v_reusejp_1243_:
{
lean_object* v___x_1245_; 
v___x_1245_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1245_, 0, v___x_1244_);
lean_ctor_set(v___x_1245_, 1, v_snd_1213_);
v_d_1199_ = v___x_1245_;
goto v___jp_1198_;
}
}
}
v___jp_1248_:
{
if (lean_obj_tag(v___x_1223_) == 0)
{
lean_object* v___x_1249_; 
v___x_1249_ = lean_box(0);
v___y_1239_ = v___x_1249_;
goto v___jp_1238_;
}
else
{
lean_object* v_val_1250_; 
v_val_1250_ = lean_ctor_get(v___x_1223_, 0);
lean_inc(v_val_1250_);
lean_dec_ref_known(v___x_1223_, 1);
v___y_1239_ = v_val_1250_;
goto v___jp_1238_;
}
}
v___jp_1251_:
{
uint8_t v___x_1252_; 
v___x_1252_ = lean_unbox(v_a_1231_);
if (v___x_1252_ == 0)
{
lean_del_object(v___x_1233_);
lean_dec(v_a_1231_);
lean_dec_ref_known(v___x_1223_, 1);
lean_del_object(v___x_1211_);
lean_dec(v_k_1202_);
goto v___jp_1235_;
}
else
{
lean_object* v___x_1253_; 
lean_inc(v_k_1202_);
lean_inc_ref(v___x_1189_);
v___x_1253_ = l_Lean_Environment_find_x3f(v___x_1189_, v_k_1202_, v___x_1229_);
if (lean_obj_tag(v___x_1253_) == 1)
{
lean_object* v_val_1254_; lean_object* v___x_1255_; lean_object* v___x_1256_; lean_object* v_dummy_1257_; lean_object* v_nargs_1258_; lean_object* v___x_1259_; lean_object* v___x_1260_; lean_object* v___x_1261_; lean_object* v___x_1262_; lean_object* v___x_1263_; lean_object* v___x_1264_; uint8_t v___x_1265_; 
v_val_1254_ = lean_ctor_get(v___x_1253_, 0);
lean_inc(v_val_1254_);
lean_dec_ref_known(v___x_1253_, 1);
v___x_1255_ = l_Lean_ConstantInfo_type(v_val_1254_);
lean_dec(v_val_1254_);
v___x_1256_ = l_Lean_Expr_getForallBody(v___x_1255_);
lean_dec_ref(v___x_1255_);
v_dummy_1257_ = lean_obj_once(&lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0);
v_nargs_1258_ = l_Lean_Expr_getAppNumArgs(v___x_1256_);
lean_inc(v_nargs_1258_);
v___x_1259_ = lean_mk_array(v_nargs_1258_, v_dummy_1257_);
v___x_1260_ = lean_unsigned_to_nat(1u);
v___x_1261_ = lean_nat_sub(v_nargs_1258_, v___x_1260_);
lean_dec(v_nargs_1258_);
v___x_1262_ = l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(v___x_1256_, v___x_1259_, v___x_1261_);
v___x_1263_ = lean_unsigned_to_nat(0u);
v___x_1264_ = lean_array_get_size(v___x_1262_);
v___x_1265_ = lean_nat_dec_lt(v___x_1263_, v___x_1264_);
if (v___x_1265_ == 0)
{
lean_dec_ref(v___x_1262_);
lean_dec(v_a_1231_);
lean_dec(v_r_1204_);
lean_dec_ref(v___x_1189_);
goto v___jp_1248_;
}
else
{
if (v___x_1265_ == 0)
{
lean_dec_ref(v___x_1262_);
lean_dec(v_a_1231_);
lean_dec(v_r_1204_);
lean_dec_ref(v___x_1189_);
goto v___jp_1248_;
}
else
{
size_t v___x_1266_; size_t v___x_1267_; uint8_t v___x_1268_; uint8_t v___x_1269_; 
v___x_1266_ = ((size_t)0ULL);
v___x_1267_ = lean_usize_of_nat(v___x_1264_);
v___x_1268_ = lean_unbox(v_a_1231_);
lean_dec(v_a_1231_);
v___x_1269_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_orphanInstance_spec__1(v___x_1189_, v_judge_1190_, v___x_1268_, v___x_1229_, v___x_1262_, v___x_1266_, v___x_1267_);
lean_dec_ref(v___x_1262_);
if (v___x_1269_ == 0)
{
lean_dec(v_r_1204_);
lean_dec_ref(v___x_1189_);
goto v___jp_1248_;
}
else
{
lean_object* v___x_1270_; lean_object* v___x_1271_; 
lean_del_object(v___x_1233_);
lean_dec_ref_known(v___x_1223_, 1);
lean_del_object(v___x_1211_);
lean_dec(v_k_1202_);
v___x_1270_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1270_, 0, v___x_1205_);
lean_ctor_set(v___x_1270_, 1, v_snd_1213_);
v___x_1271_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1189_, v_judge_1190_, v___x_1270_, v_r_1204_, v___y_1196_);
return v___x_1271_;
}
}
}
}
else
{
lean_object* v___x_1272_; lean_object* v___x_1273_; 
lean_dec(v___x_1253_);
lean_del_object(v___x_1233_);
lean_dec(v_a_1231_);
lean_dec_ref_known(v___x_1223_, 1);
lean_del_object(v___x_1211_);
lean_dec(v_k_1202_);
v___x_1272_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1272_, 0, v___x_1205_);
lean_ctor_set(v___x_1272_, 1, v_snd_1213_);
v___x_1273_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1189_, v_judge_1190_, v___x_1272_, v_r_1204_, v___y_1196_);
return v___x_1273_;
}
}
}
v___jp_1274_:
{
if (v___y_1275_ == 0)
{
goto v___jp_1251_;
}
else
{
if (v___x_1229_ == 0)
{
lean_del_object(v___x_1233_);
lean_dec(v_a_1231_);
lean_dec_ref_known(v___x_1223_, 1);
lean_del_object(v___x_1211_);
lean_dec(v_k_1202_);
goto v___jp_1235_;
}
else
{
goto v___jp_1251_;
}
}
}
}
}
else
{
lean_dec_ref_known(v___x_1223_, 1);
lean_del_object(v___x_1211_);
goto v___jp_1217_;
}
}
v___jp_1217_:
{
lean_object* v___x_1218_; lean_object* v___x_1220_; 
v___x_1218_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1218_, 0, v_k_1202_);
lean_ctor_set(v___x_1218_, 1, v_snd_1213_);
if (v_isShared_1216_ == 0)
{
lean_ctor_set(v___x_1215_, 1, v___x_1218_);
lean_ctor_set(v___x_1215_, 0, v___x_1205_);
v___x_1220_ = v___x_1215_;
goto v_reusejp_1219_;
}
else
{
lean_object* v_reuseFailAlloc_1222_; 
v_reuseFailAlloc_1222_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1222_, 0, v___x_1205_);
lean_ctor_set(v_reuseFailAlloc_1222_, 1, v___x_1218_);
v___x_1220_ = v_reuseFailAlloc_1222_;
goto v_reusejp_1219_;
}
v_reusejp_1219_:
{
lean_object* v___x_1221_; 
v___x_1221_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1189_, v_judge_1190_, v___x_1220_, v_r_1204_, v___y_1196_);
return v___x_1221_;
}
}
}
}
}
}
else
{
lean_dec(v_r_1204_);
lean_dec(v_k_1202_);
lean_dec_ref(v___x_1189_);
return v___x_1206_;
}
}
else
{
lean_object* v___x_1283_; lean_object* v___x_1284_; 
lean_dec_ref(v___x_1189_);
v___x_1283_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1283_, 0, v_init_1191_);
v___x_1284_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1284_, 0, v___x_1283_);
return v___x_1284_;
}
v___jp_1198_:
{
lean_object* v___x_1200_; lean_object* v___x_1201_; 
v___x_1200_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1200_, 0, v_d_1199_);
v___x_1201_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1201_, 0, v___x_1200_);
return v___x_1201_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2___boxed(lean_object* v___x_1285_, lean_object* v_judge_1286_, lean_object* v_init_1287_, lean_object* v_x_1288_, lean_object* v___y_1289_, lean_object* v___y_1290_, lean_object* v___y_1291_, lean_object* v___y_1292_, lean_object* v___y_1293_){
_start:
{
lean_object* v_res_1294_; 
v_res_1294_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2(v___x_1285_, v_judge_1286_, v_init_1287_, v_x_1288_, v___y_1289_, v___y_1290_, v___y_1291_, v___y_1292_);
lean_dec(v___y_1292_);
lean_dec_ref(v___y_1291_);
lean_dec(v___y_1290_);
lean_dec_ref(v___y_1289_);
lean_dec_ref(v_judge_1286_);
return v_res_1294_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg(lean_object* v___x_1295_, lean_object* v_judge_1296_, lean_object* v_a_1297_, lean_object* v___y_1298_, lean_object* v___y_1299_, lean_object* v___y_1300_, lean_object* v___y_1301_){
_start:
{
lean_object* v_snd_1303_; lean_object* v___x_1305_; uint8_t v_isShared_1306_; uint8_t v_isSharedCheck_1396_; 
v_snd_1303_ = lean_ctor_get(v_a_1297_, 1);
v_isSharedCheck_1396_ = !lean_is_exclusive(v_a_1297_);
if (v_isSharedCheck_1396_ == 0)
{
lean_object* v_unused_1397_; 
v_unused_1397_ = lean_ctor_get(v_a_1297_, 0);
lean_dec(v_unused_1397_);
v___x_1305_ = v_a_1297_;
v_isShared_1306_ = v_isSharedCheck_1396_;
goto v_resetjp_1304_;
}
else
{
lean_inc(v_snd_1303_);
lean_dec(v_a_1297_);
v___x_1305_ = lean_box(0);
v_isShared_1306_ = v_isSharedCheck_1396_;
goto v_resetjp_1304_;
}
v_resetjp_1304_:
{
lean_object* v_fst_1307_; lean_object* v_snd_1308_; lean_object* v___x_1310_; uint8_t v_isShared_1311_; uint8_t v_isSharedCheck_1395_; 
v_fst_1307_ = lean_ctor_get(v_snd_1303_, 0);
v_snd_1308_ = lean_ctor_get(v_snd_1303_, 1);
v_isSharedCheck_1395_ = !lean_is_exclusive(v_snd_1303_);
if (v_isSharedCheck_1395_ == 0)
{
v___x_1310_ = v_snd_1303_;
v_isShared_1311_ = v_isSharedCheck_1395_;
goto v_resetjp_1309_;
}
else
{
lean_inc(v_snd_1308_);
lean_inc(v_fst_1307_);
lean_dec(v_snd_1303_);
v___x_1310_ = lean_box(0);
v_isShared_1311_ = v_isSharedCheck_1395_;
goto v_resetjp_1309_;
}
v_resetjp_1309_:
{
lean_object* v___x_1312_; 
v___x_1312_ = lean_box(0);
if (lean_obj_tag(v_fst_1307_) == 1)
{
lean_object* v_head_1313_; lean_object* v_tail_1314_; lean_object* v___x_1316_; uint8_t v_isShared_1317_; uint8_t v_isSharedCheck_1387_; 
v_head_1313_ = lean_ctor_get(v_fst_1307_, 0);
v_tail_1314_ = lean_ctor_get(v_fst_1307_, 1);
v_isSharedCheck_1387_ = !lean_is_exclusive(v_fst_1307_);
if (v_isSharedCheck_1387_ == 0)
{
v___x_1316_ = v_fst_1307_;
v_isShared_1317_ = v_isSharedCheck_1387_;
goto v_resetjp_1315_;
}
else
{
lean_inc(v_tail_1314_);
lean_inc(v_head_1313_);
lean_dec(v_fst_1307_);
v___x_1316_ = lean_box(0);
v_isShared_1317_ = v_isSharedCheck_1387_;
goto v_resetjp_1315_;
}
v_resetjp_1315_:
{
uint8_t v___x_1318_; 
v___x_1318_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_head_1313_, v_snd_1308_);
if (v___x_1318_ == 0)
{
lean_object* v___x_1319_; lean_object* v_a_1321_; lean_object* v___x_1356_; 
lean_inc(v_head_1313_);
v___x_1319_ = l_Lean_NameSet_insert(v_snd_1308_, v_head_1313_);
lean_inc_ref(v___x_1295_);
v___x_1356_ = l_Lean_Environment_find_x3f(v___x_1295_, v_head_1313_, v___x_1318_);
if (lean_obj_tag(v___x_1356_) == 1)
{
lean_object* v_val_1357_; lean_object* v___x_1358_; lean_object* v___x_1360_; 
lean_del_object(v___x_1316_);
v_val_1357_ = lean_ctor_get(v___x_1356_, 0);
lean_inc(v_val_1357_);
lean_dec_ref_known(v___x_1356_, 1);
v___x_1358_ = l_Lean_ConstantInfo_getUsedConstantsAsSet(v_val_1357_);
if (v_isShared_1306_ == 0)
{
lean_ctor_set(v___x_1305_, 1, v_tail_1314_);
lean_ctor_set(v___x_1305_, 0, v___x_1312_);
v___x_1360_ = v___x_1305_;
goto v_reusejp_1359_;
}
else
{
lean_object* v_reuseFailAlloc_1372_; 
v_reuseFailAlloc_1372_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1372_, 0, v___x_1312_);
lean_ctor_set(v_reuseFailAlloc_1372_, 1, v_tail_1314_);
v___x_1360_ = v_reuseFailAlloc_1372_;
goto v_reusejp_1359_;
}
v_reusejp_1359_:
{
lean_object* v___x_1361_; 
lean_inc_ref(v___x_1295_);
v___x_1361_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2(v___x_1295_, v_judge_1296_, v___x_1360_, v___x_1358_, v___y_1298_, v___y_1299_, v___y_1300_, v___y_1301_);
if (lean_obj_tag(v___x_1361_) == 0)
{
lean_object* v_a_1362_; lean_object* v_a_1363_; 
v_a_1362_ = lean_ctor_get(v___x_1361_, 0);
lean_inc(v_a_1362_);
lean_dec_ref_known(v___x_1361_, 1);
v_a_1363_ = lean_ctor_get(v_a_1362_, 0);
lean_inc(v_a_1363_);
lean_dec(v_a_1362_);
v_a_1321_ = v_a_1363_;
goto v___jp_1320_;
}
else
{
lean_object* v_a_1364_; lean_object* v___x_1366_; uint8_t v_isShared_1367_; uint8_t v_isSharedCheck_1371_; 
lean_dec(v___x_1319_);
lean_del_object(v___x_1310_);
lean_dec_ref(v___x_1295_);
v_a_1364_ = lean_ctor_get(v___x_1361_, 0);
v_isSharedCheck_1371_ = !lean_is_exclusive(v___x_1361_);
if (v_isSharedCheck_1371_ == 0)
{
v___x_1366_ = v___x_1361_;
v_isShared_1367_ = v_isSharedCheck_1371_;
goto v_resetjp_1365_;
}
else
{
lean_inc(v_a_1364_);
lean_dec(v___x_1361_);
v___x_1366_ = lean_box(0);
v_isShared_1367_ = v_isSharedCheck_1371_;
goto v_resetjp_1365_;
}
v_resetjp_1365_:
{
lean_object* v___x_1369_; 
if (v_isShared_1367_ == 0)
{
v___x_1369_ = v___x_1366_;
goto v_reusejp_1368_;
}
else
{
lean_object* v_reuseFailAlloc_1370_; 
v_reuseFailAlloc_1370_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1370_, 0, v_a_1364_);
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
}
else
{
lean_object* v___x_1374_; 
lean_dec(v___x_1356_);
lean_del_object(v___x_1310_);
if (v_isShared_1306_ == 0)
{
lean_ctor_set(v___x_1305_, 1, v___x_1319_);
lean_ctor_set(v___x_1305_, 0, v_tail_1314_);
v___x_1374_ = v___x_1305_;
goto v_reusejp_1373_;
}
else
{
lean_object* v_reuseFailAlloc_1379_; 
v_reuseFailAlloc_1379_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1379_, 0, v_tail_1314_);
lean_ctor_set(v_reuseFailAlloc_1379_, 1, v___x_1319_);
v___x_1374_ = v_reuseFailAlloc_1379_;
goto v_reusejp_1373_;
}
v_reusejp_1373_:
{
lean_object* v___x_1376_; 
if (v_isShared_1317_ == 0)
{
lean_ctor_set_tag(v___x_1316_, 0);
lean_ctor_set(v___x_1316_, 1, v___x_1374_);
lean_ctor_set(v___x_1316_, 0, v___x_1312_);
v___x_1376_ = v___x_1316_;
goto v_reusejp_1375_;
}
else
{
lean_object* v_reuseFailAlloc_1378_; 
v_reuseFailAlloc_1378_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1378_, 0, v___x_1312_);
lean_ctor_set(v_reuseFailAlloc_1378_, 1, v___x_1374_);
v___x_1376_ = v_reuseFailAlloc_1378_;
goto v_reusejp_1375_;
}
v_reusejp_1375_:
{
v_a_1297_ = v___x_1376_;
goto _start;
}
}
}
v___jp_1320_:
{
lean_object* v_fst_1322_; 
v_fst_1322_ = lean_ctor_get(v_a_1321_, 0);
lean_inc(v_fst_1322_);
if (lean_obj_tag(v_fst_1322_) == 0)
{
lean_object* v_snd_1323_; lean_object* v___x_1325_; uint8_t v_isShared_1326_; uint8_t v_isSharedCheck_1334_; 
v_snd_1323_ = lean_ctor_get(v_a_1321_, 1);
v_isSharedCheck_1334_ = !lean_is_exclusive(v_a_1321_);
if (v_isSharedCheck_1334_ == 0)
{
lean_object* v_unused_1335_; 
v_unused_1335_ = lean_ctor_get(v_a_1321_, 0);
lean_dec(v_unused_1335_);
v___x_1325_ = v_a_1321_;
v_isShared_1326_ = v_isSharedCheck_1334_;
goto v_resetjp_1324_;
}
else
{
lean_inc(v_snd_1323_);
lean_dec(v_a_1321_);
v___x_1325_ = lean_box(0);
v_isShared_1326_ = v_isSharedCheck_1334_;
goto v_resetjp_1324_;
}
v_resetjp_1324_:
{
lean_object* v___x_1328_; 
if (v_isShared_1326_ == 0)
{
lean_ctor_set(v___x_1325_, 1, v___x_1319_);
lean_ctor_set(v___x_1325_, 0, v_snd_1323_);
v___x_1328_ = v___x_1325_;
goto v_reusejp_1327_;
}
else
{
lean_object* v_reuseFailAlloc_1333_; 
v_reuseFailAlloc_1333_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1333_, 0, v_snd_1323_);
lean_ctor_set(v_reuseFailAlloc_1333_, 1, v___x_1319_);
v___x_1328_ = v_reuseFailAlloc_1333_;
goto v_reusejp_1327_;
}
v_reusejp_1327_:
{
lean_object* v___x_1330_; 
if (v_isShared_1311_ == 0)
{
lean_ctor_set(v___x_1310_, 1, v___x_1328_);
lean_ctor_set(v___x_1310_, 0, v___x_1312_);
v___x_1330_ = v___x_1310_;
goto v_reusejp_1329_;
}
else
{
lean_object* v_reuseFailAlloc_1332_; 
v_reuseFailAlloc_1332_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1332_, 0, v___x_1312_);
lean_ctor_set(v_reuseFailAlloc_1332_, 1, v___x_1328_);
v___x_1330_ = v_reuseFailAlloc_1332_;
goto v_reusejp_1329_;
}
v_reusejp_1329_:
{
v_a_1297_ = v___x_1330_;
goto _start;
}
}
}
}
else
{
lean_object* v_snd_1336_; lean_object* v___x_1338_; uint8_t v_isShared_1339_; uint8_t v_isSharedCheck_1354_; 
lean_dec_ref(v___x_1295_);
v_snd_1336_ = lean_ctor_get(v_a_1321_, 1);
v_isSharedCheck_1354_ = !lean_is_exclusive(v_a_1321_);
if (v_isSharedCheck_1354_ == 0)
{
lean_object* v_unused_1355_; 
v_unused_1355_ = lean_ctor_get(v_a_1321_, 0);
lean_dec(v_unused_1355_);
v___x_1338_ = v_a_1321_;
v_isShared_1339_ = v_isSharedCheck_1354_;
goto v_resetjp_1337_;
}
else
{
lean_inc(v_snd_1336_);
lean_dec(v_a_1321_);
v___x_1338_ = lean_box(0);
v_isShared_1339_ = v_isSharedCheck_1354_;
goto v_resetjp_1337_;
}
v_resetjp_1337_:
{
lean_object* v___x_1341_; 
if (v_isShared_1339_ == 0)
{
lean_ctor_set(v___x_1338_, 1, v___x_1319_);
lean_ctor_set(v___x_1338_, 0, v_snd_1336_);
v___x_1341_ = v___x_1338_;
goto v_reusejp_1340_;
}
else
{
lean_object* v_reuseFailAlloc_1353_; 
v_reuseFailAlloc_1353_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1353_, 0, v_snd_1336_);
lean_ctor_set(v_reuseFailAlloc_1353_, 1, v___x_1319_);
v___x_1341_ = v_reuseFailAlloc_1353_;
goto v_reusejp_1340_;
}
v_reusejp_1340_:
{
lean_object* v___x_1343_; 
lean_inc_ref(v_fst_1322_);
if (v_isShared_1311_ == 0)
{
lean_ctor_set(v___x_1310_, 1, v___x_1341_);
lean_ctor_set(v___x_1310_, 0, v_fst_1322_);
v___x_1343_ = v___x_1310_;
goto v_reusejp_1342_;
}
else
{
lean_object* v_reuseFailAlloc_1352_; 
v_reuseFailAlloc_1352_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1352_, 0, v_fst_1322_);
lean_ctor_set(v_reuseFailAlloc_1352_, 1, v___x_1341_);
v___x_1343_ = v_reuseFailAlloc_1352_;
goto v_reusejp_1342_;
}
v_reusejp_1342_:
{
lean_object* v___x_1345_; uint8_t v_isShared_1346_; uint8_t v_isSharedCheck_1350_; 
v_isSharedCheck_1350_ = !lean_is_exclusive(v_fst_1322_);
if (v_isSharedCheck_1350_ == 0)
{
lean_object* v_unused_1351_; 
v_unused_1351_ = lean_ctor_get(v_fst_1322_, 0);
lean_dec(v_unused_1351_);
v___x_1345_ = v_fst_1322_;
v_isShared_1346_ = v_isSharedCheck_1350_;
goto v_resetjp_1344_;
}
else
{
lean_dec(v_fst_1322_);
v___x_1345_ = lean_box(0);
v_isShared_1346_ = v_isSharedCheck_1350_;
goto v_resetjp_1344_;
}
v_resetjp_1344_:
{
lean_object* v___x_1348_; 
if (v_isShared_1346_ == 0)
{
lean_ctor_set_tag(v___x_1345_, 0);
lean_ctor_set(v___x_1345_, 0, v___x_1343_);
v___x_1348_ = v___x_1345_;
goto v_reusejp_1347_;
}
else
{
lean_object* v_reuseFailAlloc_1349_; 
v_reuseFailAlloc_1349_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1349_, 0, v___x_1343_);
v___x_1348_ = v_reuseFailAlloc_1349_;
goto v_reusejp_1347_;
}
v_reusejp_1347_:
{
return v___x_1348_;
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
lean_object* v___x_1381_; 
lean_del_object(v___x_1316_);
lean_dec(v_head_1313_);
if (v_isShared_1311_ == 0)
{
lean_ctor_set(v___x_1310_, 0, v_tail_1314_);
v___x_1381_ = v___x_1310_;
goto v_reusejp_1380_;
}
else
{
lean_object* v_reuseFailAlloc_1386_; 
v_reuseFailAlloc_1386_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1386_, 0, v_tail_1314_);
lean_ctor_set(v_reuseFailAlloc_1386_, 1, v_snd_1308_);
v___x_1381_ = v_reuseFailAlloc_1386_;
goto v_reusejp_1380_;
}
v_reusejp_1380_:
{
lean_object* v___x_1383_; 
if (v_isShared_1306_ == 0)
{
lean_ctor_set(v___x_1305_, 1, v___x_1381_);
lean_ctor_set(v___x_1305_, 0, v___x_1312_);
v___x_1383_ = v___x_1305_;
goto v_reusejp_1382_;
}
else
{
lean_object* v_reuseFailAlloc_1385_; 
v_reuseFailAlloc_1385_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1385_, 0, v___x_1312_);
lean_ctor_set(v_reuseFailAlloc_1385_, 1, v___x_1381_);
v___x_1383_ = v_reuseFailAlloc_1385_;
goto v_reusejp_1382_;
}
v_reusejp_1382_:
{
v_a_1297_ = v___x_1383_;
goto _start;
}
}
}
}
}
else
{
lean_object* v___x_1389_; 
lean_dec_ref(v___x_1295_);
if (v_isShared_1311_ == 0)
{
v___x_1389_ = v___x_1310_;
goto v_reusejp_1388_;
}
else
{
lean_object* v_reuseFailAlloc_1394_; 
v_reuseFailAlloc_1394_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1394_, 0, v_fst_1307_);
lean_ctor_set(v_reuseFailAlloc_1394_, 1, v_snd_1308_);
v___x_1389_ = v_reuseFailAlloc_1394_;
goto v_reusejp_1388_;
}
v_reusejp_1388_:
{
lean_object* v___x_1391_; 
if (v_isShared_1306_ == 0)
{
lean_ctor_set(v___x_1305_, 1, v___x_1389_);
lean_ctor_set(v___x_1305_, 0, v___x_1312_);
v___x_1391_ = v___x_1305_;
goto v_reusejp_1390_;
}
else
{
lean_object* v_reuseFailAlloc_1393_; 
v_reuseFailAlloc_1393_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1393_, 0, v___x_1312_);
lean_ctor_set(v_reuseFailAlloc_1393_, 1, v___x_1389_);
v___x_1391_ = v_reuseFailAlloc_1393_;
goto v_reusejp_1390_;
}
v_reusejp_1390_:
{
lean_object* v___x_1392_; 
v___x_1392_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1392_, 0, v___x_1391_);
return v___x_1392_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg___boxed(lean_object* v___x_1398_, lean_object* v_judge_1399_, lean_object* v_a_1400_, lean_object* v___y_1401_, lean_object* v___y_1402_, lean_object* v___y_1403_, lean_object* v___y_1404_, lean_object* v___y_1405_){
_start:
{
lean_object* v_res_1406_; 
v_res_1406_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg(v___x_1398_, v_judge_1399_, v_a_1400_, v___y_1401_, v___y_1402_, v___y_1403_, v___y_1404_);
lean_dec(v___y_1404_);
lean_dec_ref(v___y_1403_);
lean_dec(v___y_1402_);
lean_dec_ref(v___y_1401_);
lean_dec_ref(v_judge_1399_);
return v_res_1406_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance(lean_object* v_judge_1407_, lean_object* v_stmt_1408_, lean_object* v_a_1409_, lean_object* v_a_1410_, lean_object* v_a_1411_, lean_object* v_a_1412_){
_start:
{
lean_object* v___x_1414_; lean_object* v_env_1415_; lean_object* v___x_1416_; lean_object* v___x_1417_; lean_object* v___x_1418_; lean_object* v___x_1419_; lean_object* v___x_1420_; lean_object* v___x_1421_; lean_object* v___x_1422_; 
v___x_1414_ = lean_st_ref_get(v_a_1412_);
v_env_1415_ = lean_ctor_get(v___x_1414_, 0);
lean_inc_ref(v_env_1415_);
lean_dec(v___x_1414_);
v___x_1416_ = lean_box(0);
v___x_1417_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1417_, 0, v_stmt_1408_);
lean_ctor_set(v___x_1417_, 1, v___x_1416_);
v___x_1418_ = lean_box(1);
v___x_1419_ = lean_box(0);
v___x_1420_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1420_, 0, v___x_1417_);
lean_ctor_set(v___x_1420_, 1, v___x_1418_);
v___x_1421_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_1421_, 0, v___x_1419_);
lean_ctor_set(v___x_1421_, 1, v___x_1420_);
v___x_1422_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg(v_env_1415_, v_judge_1407_, v___x_1421_, v_a_1409_, v_a_1410_, v_a_1411_, v_a_1412_);
if (lean_obj_tag(v___x_1422_) == 0)
{
lean_object* v_a_1423_; lean_object* v___x_1425_; uint8_t v_isShared_1426_; uint8_t v_isSharedCheck_1435_; 
v_a_1423_ = lean_ctor_get(v___x_1422_, 0);
v_isSharedCheck_1435_ = !lean_is_exclusive(v___x_1422_);
if (v_isSharedCheck_1435_ == 0)
{
v___x_1425_ = v___x_1422_;
v_isShared_1426_ = v_isSharedCheck_1435_;
goto v_resetjp_1424_;
}
else
{
lean_inc(v_a_1423_);
lean_dec(v___x_1422_);
v___x_1425_ = lean_box(0);
v_isShared_1426_ = v_isSharedCheck_1435_;
goto v_resetjp_1424_;
}
v_resetjp_1424_:
{
lean_object* v_fst_1427_; 
v_fst_1427_ = lean_ctor_get(v_a_1423_, 0);
lean_inc(v_fst_1427_);
lean_dec(v_a_1423_);
if (lean_obj_tag(v_fst_1427_) == 0)
{
lean_object* v___x_1429_; 
if (v_isShared_1426_ == 0)
{
lean_ctor_set(v___x_1425_, 0, v___x_1419_);
v___x_1429_ = v___x_1425_;
goto v_reusejp_1428_;
}
else
{
lean_object* v_reuseFailAlloc_1430_; 
v_reuseFailAlloc_1430_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1430_, 0, v___x_1419_);
v___x_1429_ = v_reuseFailAlloc_1430_;
goto v_reusejp_1428_;
}
v_reusejp_1428_:
{
return v___x_1429_;
}
}
else
{
lean_object* v_val_1431_; lean_object* v___x_1433_; 
v_val_1431_ = lean_ctor_get(v_fst_1427_, 0);
lean_inc(v_val_1431_);
lean_dec_ref_known(v_fst_1427_, 1);
if (v_isShared_1426_ == 0)
{
lean_ctor_set(v___x_1425_, 0, v_val_1431_);
v___x_1433_ = v___x_1425_;
goto v_reusejp_1432_;
}
else
{
lean_object* v_reuseFailAlloc_1434_; 
v_reuseFailAlloc_1434_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1434_, 0, v_val_1431_);
v___x_1433_ = v_reuseFailAlloc_1434_;
goto v_reusejp_1432_;
}
v_reusejp_1432_:
{
return v___x_1433_;
}
}
}
}
else
{
lean_object* v_a_1436_; lean_object* v___x_1438_; uint8_t v_isShared_1439_; uint8_t v_isSharedCheck_1443_; 
v_a_1436_ = lean_ctor_get(v___x_1422_, 0);
v_isSharedCheck_1443_ = !lean_is_exclusive(v___x_1422_);
if (v_isSharedCheck_1443_ == 0)
{
v___x_1438_ = v___x_1422_;
v_isShared_1439_ = v_isSharedCheck_1443_;
goto v_resetjp_1437_;
}
else
{
lean_inc(v_a_1436_);
lean_dec(v___x_1422_);
v___x_1438_ = lean_box(0);
v_isShared_1439_ = v_isSharedCheck_1443_;
goto v_resetjp_1437_;
}
v_resetjp_1437_:
{
lean_object* v___x_1441_; 
if (v_isShared_1439_ == 0)
{
v___x_1441_ = v___x_1438_;
goto v_reusejp_1440_;
}
else
{
lean_object* v_reuseFailAlloc_1442_; 
v_reuseFailAlloc_1442_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1442_, 0, v_a_1436_);
v___x_1441_ = v_reuseFailAlloc_1442_;
goto v_reusejp_1440_;
}
v_reusejp_1440_:
{
return v___x_1441_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance___boxed(lean_object* v_judge_1444_, lean_object* v_stmt_1445_, lean_object* v_a_1446_, lean_object* v_a_1447_, lean_object* v_a_1448_, lean_object* v_a_1449_, lean_object* v_a_1450_){
_start:
{
lean_object* v_res_1451_; 
v_res_1451_ = lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance(v_judge_1444_, v_stmt_1445_, v_a_1446_, v_a_1447_, v_a_1448_, v_a_1449_);
lean_dec(v_a_1449_);
lean_dec_ref(v_a_1448_);
lean_dec(v_a_1447_);
lean_dec_ref(v_a_1446_);
lean_dec_ref(v_judge_1444_);
return v_res_1451_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3(lean_object* v___x_1452_, lean_object* v_judge_1453_, lean_object* v_inst_1454_, lean_object* v_a_1455_, lean_object* v___y_1456_, lean_object* v___y_1457_, lean_object* v___y_1458_, lean_object* v___y_1459_){
_start:
{
lean_object* v___x_1461_; 
v___x_1461_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___redArg(v___x_1452_, v_judge_1453_, v_a_1455_, v___y_1456_, v___y_1457_, v___y_1458_, v___y_1459_);
return v___x_1461_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3___boxed(lean_object* v___x_1462_, lean_object* v_judge_1463_, lean_object* v_inst_1464_, lean_object* v_a_1465_, lean_object* v___y_1466_, lean_object* v___y_1467_, lean_object* v___y_1468_, lean_object* v___y_1469_, lean_object* v___y_1470_){
_start:
{
lean_object* v_res_1471_; 
v_res_1471_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_orphanInstance_spec__3(v___x_1462_, v_judge_1463_, v_inst_1464_, v_a_1465_, v___y_1466_, v___y_1467_, v___y_1468_, v___y_1469_);
lean_dec(v___y_1469_);
lean_dec_ref(v___y_1468_);
lean_dec(v___y_1467_);
lean_dec_ref(v___y_1466_);
lean_dec_ref(v_judge_1463_);
return v_res_1471_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3(lean_object* v___x_1472_, lean_object* v_judge_1473_, lean_object* v_init_1474_, lean_object* v_x_1475_, lean_object* v___y_1476_, lean_object* v___y_1477_, lean_object* v___y_1478_, lean_object* v___y_1479_){
_start:
{
lean_object* v___x_1481_; 
v___x_1481_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg(v___x_1472_, v_judge_1473_, v_init_1474_, v_x_1475_, v___y_1479_);
return v___x_1481_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___boxed(lean_object* v___x_1482_, lean_object* v_judge_1483_, lean_object* v_init_1484_, lean_object* v_x_1485_, lean_object* v___y_1486_, lean_object* v___y_1487_, lean_object* v___y_1488_, lean_object* v___y_1489_, lean_object* v___y_1490_){
_start:
{
lean_object* v_res_1491_; 
v_res_1491_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3(v___x_1482_, v_judge_1483_, v_init_1484_, v_x_1485_, v___y_1486_, v___y_1487_, v___y_1488_, v___y_1489_);
lean_dec(v___y_1489_);
lean_dec_ref(v___y_1488_);
lean_dec(v___y_1487_);
lean_dec_ref(v___y_1486_);
lean_dec_ref(v_judge_1483_);
return v_res_1491_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(lean_object* v_constName_1492_, lean_object* v___y_1493_){
_start:
{
lean_object* v___x_1495_; lean_object* v___x_1496_; lean_object* v_env_1497_; uint8_t v___x_1498_; lean_object* v_privateEnv_1499_; lean_object* v___x_1500_; lean_object* v___x_1501_; lean_object* v___x_1502_; lean_object* v_s_1503_; lean_object* v___x_1504_; lean_object* v___x_1505_; lean_object* v___x_1506_; lean_object* v___x_1507_; 
v___x_1495_ = l___private_Lean_Util_CollectAxioms_0__Lean_instInhabitedExportedAxiomsState;
v___x_1496_ = lean_st_ref_get(v___y_1493_);
v_env_1497_ = lean_ctor_get(v___x_1496_, 0);
lean_inc_ref_n(v_env_1497_, 2);
lean_dec(v___x_1496_);
v___x_1498_ = 0;
v_privateEnv_1499_ = l_Lean_Environment_setExporting(v_env_1497_, v___x_1498_);
v___x_1500_ = l___private_Lean_Util_CollectAxioms_0__Lean_exportedAxiomsExt;
v___x_1501_ = lean_box(2);
v___x_1502_ = lean_box(0);
v_s_1503_ = l_Lean_PersistentEnvExtension_getState___redArg(v___x_1495_, v___x_1500_, v_env_1497_, v___x_1501_, v___x_1502_);
v___x_1504_ = lean_alloc_closure((void*)(l___private_Lean_Util_CollectAxioms_0__Lean_ExportedAxiomsState_find_x3f___boxed), 3, 1);
lean_closure_set(v___x_1504_, 0, v_s_1503_);
v___x_1505_ = lean_alloc_closure((void*)(l___private_Lean_Util_CollectAxioms_0__Lean_CollectAxioms_collectAndGet___boxed), 4, 2);
lean_closure_set(v___x_1505_, 0, v___x_1504_);
lean_closure_set(v___x_1505_, 1, v_constName_1492_);
v___x_1506_ = l___private_Lean_Util_CollectAxioms_0__Lean_CollectAxioms_runM___redArg(v_privateEnv_1499_, v___x_1505_);
v___x_1507_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1507_, 0, v___x_1506_);
return v___x_1507_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg___boxed(lean_object* v_constName_1508_, lean_object* v___y_1509_, lean_object* v___y_1510_){
_start:
{
lean_object* v_res_1511_; 
v_res_1511_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(v_constName_1508_, v___y_1509_);
lean_dec(v___y_1509_);
return v_res_1511_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1(lean_object* v_constName_1512_, lean_object* v___y_1513_, lean_object* v___y_1514_, lean_object* v___y_1515_, lean_object* v___y_1516_){
_start:
{
lean_object* v___x_1518_; 
v___x_1518_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(v_constName_1512_, v___y_1516_);
return v___x_1518_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___boxed(lean_object* v_constName_1519_, lean_object* v___y_1520_, lean_object* v___y_1521_, lean_object* v___y_1522_, lean_object* v___y_1523_, lean_object* v___y_1524_){
_start:
{
lean_object* v_res_1525_; 
v_res_1525_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1(v_constName_1519_, v___y_1520_, v___y_1521_, v___y_1522_, v___y_1523_);
lean_dec(v___y_1523_);
lean_dec_ref(v___y_1522_);
lean_dec(v___y_1521_);
lean_dec_ref(v___y_1520_);
return v_res_1525_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0(lean_object* v___y_1528_, lean_object* v_model_1529_, lean_object* v_obligation_1530_){
_start:
{
lean_object* v_column_1531_; lean_object* v___x_1532_; lean_object* v___x_1533_; 
v_column_1531_ = lean_ctor_get(v___y_1528_, 1);
v___x_1532_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0));
lean_inc(v_column_1531_);
v___x_1533_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v___x_1533_, 0, v_model_1529_);
lean_ctor_set(v___x_1533_, 1, v_obligation_1530_);
lean_ctor_set(v___x_1533_, 2, v_column_1531_);
lean_ctor_set(v___x_1533_, 3, v___x_1532_);
return v___x_1533_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___boxed(lean_object* v___y_1534_, lean_object* v_model_1535_, lean_object* v_obligation_1536_){
_start:
{
lean_object* v_res_1537_; 
v_res_1537_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0(v___y_1534_, v_model_1535_, v_obligation_1536_);
lean_dec_ref(v___y_1534_);
return v_res_1537_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2(uint8_t v_same_1538_, size_t v_sz_1539_, size_t v_i_1540_, lean_object* v_bs_1541_){
_start:
{
uint8_t v___x_1542_; 
v___x_1542_ = lean_usize_dec_lt(v_i_1540_, v_sz_1539_);
if (v___x_1542_ == 0)
{
return v_bs_1541_;
}
else
{
lean_object* v_v_1543_; lean_object* v___x_1544_; lean_object* v_bs_x27_1545_; lean_object* v___x_1546_; size_t v___x_1547_; size_t v___x_1548_; lean_object* v___x_1549_; 
v_v_1543_ = lean_array_uget(v_bs_1541_, v_i_1540_);
v___x_1544_ = lean_unsigned_to_nat(0u);
v_bs_x27_1545_ = lean_array_uset(v_bs_1541_, v_i_1540_, v___x_1544_);
v___x_1546_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_v_1543_, v_same_1538_);
v___x_1547_ = ((size_t)1ULL);
v___x_1548_ = lean_usize_add(v_i_1540_, v___x_1547_);
v___x_1549_ = lean_array_uset(v_bs_x27_1545_, v_i_1540_, v___x_1546_);
v_i_1540_ = v___x_1548_;
v_bs_1541_ = v___x_1549_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2___boxed(lean_object* v_same_1551_, lean_object* v_sz_1552_, lean_object* v_i_1553_, lean_object* v_bs_1554_){
_start:
{
uint8_t v_same_boxed_1555_; size_t v_sz_boxed_1556_; size_t v_i_boxed_1557_; lean_object* v_res_1558_; 
v_same_boxed_1555_ = lean_unbox(v_same_1551_);
v_sz_boxed_1556_ = lean_unbox_usize(v_sz_1552_);
lean_dec(v_sz_1552_);
v_i_boxed_1557_ = lean_unbox_usize(v_i_1553_);
lean_dec(v_i_1553_);
v_res_1558_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2(v_same_boxed_1555_, v_sz_boxed_1556_, v_i_boxed_1557_, v_bs_1554_);
return v_res_1558_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(lean_object* v_declName_1559_, lean_object* v___y_1560_){
_start:
{
lean_object* v___x_1562_; lean_object* v___x_1563_; lean_object* v_env_1564_; lean_object* v___x_1565_; lean_object* v_env_1566_; lean_object* v___x_1567_; lean_object* v_toEnvExtension_1568_; lean_object* v_asyncMode_1569_; uint8_t v___x_1570_; lean_object* v___x_1571_; 
v___x_1562_ = l_Lean_instInhabitedDeclarationRanges_default;
v___x_1563_ = lean_st_ref_get(v___y_1560_);
v_env_1564_ = lean_ctor_get(v___x_1563_, 0);
lean_inc_ref(v_env_1564_);
lean_dec(v___x_1563_);
v___x_1565_ = lean_st_ref_get(v___y_1560_);
v_env_1566_ = lean_ctor_get(v___x_1565_, 0);
lean_inc_ref(v_env_1566_);
lean_dec(v___x_1565_);
v___x_1567_ = l_Lean_declRangeExt;
v_toEnvExtension_1568_ = lean_ctor_get(v___x_1567_, 0);
v_asyncMode_1569_ = lean_ctor_get(v_toEnvExtension_1568_, 2);
v___x_1570_ = 0;
lean_inc(v_declName_1559_);
v___x_1571_ = l_Lean_MapDeclarationExtension_find_x3f___redArg(v___x_1562_, v___x_1567_, v_env_1564_, v_declName_1559_, v_asyncMode_1569_, v___x_1570_);
if (lean_obj_tag(v___x_1571_) == 0)
{
uint8_t v___x_1572_; lean_object* v___x_1573_; lean_object* v___x_1574_; 
v___x_1572_ = 1;
v___x_1573_ = l_Lean_MapDeclarationExtension_find_x3f___redArg(v___x_1562_, v___x_1567_, v_env_1566_, v_declName_1559_, v_asyncMode_1569_, v___x_1572_);
v___x_1574_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1574_, 0, v___x_1573_);
return v___x_1574_;
}
else
{
lean_object* v___x_1575_; 
lean_dec_ref(v_env_1566_);
lean_dec(v_declName_1559_);
v___x_1575_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1575_, 0, v___x_1571_);
return v___x_1575_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg___boxed(lean_object* v_declName_1576_, lean_object* v___y_1577_, lean_object* v___y_1578_){
_start:
{
lean_object* v_res_1579_; 
v_res_1579_ = lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(v_declName_1576_, v___y_1577_);
lean_dec(v___y_1577_);
return v_res_1579_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(lean_object* v_declName_1580_, lean_object* v___y_1581_, lean_object* v___y_1582_, lean_object* v___y_1583_, lean_object* v___y_1584_){
_start:
{
lean_object* v_ranges_1587_; lean_object* v___x_1593_; lean_object* v_env_1594_; lean_object* v___x_1595_; lean_object* v_a_1596_; lean_object* v___y_1598_; uint8_t v___y_1604_; uint8_t v___x_1608_; 
v___x_1593_ = lean_st_ref_get(v___y_1584_);
v_env_1594_ = lean_ctor_get(v___x_1593_, 0);
lean_inc_ref_n(v_env_1594_, 2);
lean_dec(v___x_1593_);
lean_inc_n(v_declName_1580_, 2);
v___x_1595_ = l_Lean_isRec___at___00__private_Lean_Meta_DiscrTree_Main_0__Lean_Meta_DiscrTree_getKeyArgs_spec__2___redArg(v_declName_1580_, v___y_1584_);
v_a_1596_ = lean_ctor_get(v___x_1595_, 0);
lean_inc(v_a_1596_);
lean_dec_ref(v___x_1595_);
v___x_1608_ = l_Lean_isAuxRecursor(v_env_1594_, v_declName_1580_);
if (v___x_1608_ == 0)
{
uint8_t v___x_1609_; 
lean_inc(v_declName_1580_);
v___x_1609_ = l_Lean_isNoConfusion(v_env_1594_, v_declName_1580_);
v___y_1604_ = v___x_1609_;
goto v___jp_1603_;
}
else
{
lean_dec_ref(v_env_1594_);
v___y_1604_ = v___x_1608_;
goto v___jp_1603_;
}
v___jp_1586_:
{
if (lean_obj_tag(v_ranges_1587_) == 0)
{
lean_object* v___x_1588_; lean_object* v___x_1589_; lean_object* v___x_1590_; lean_object* v___x_1591_; 
v___x_1588_ = l_Lean_builtinDeclRanges;
v___x_1589_ = lean_st_ref_get(v___x_1588_);
v___x_1590_ = l_Std_DTreeMap_Internal_Impl_Const_get_x3f___at___00Lean_NameMap_find_x3f_spec__0___redArg(v___x_1589_, v_declName_1580_);
lean_dec(v_declName_1580_);
lean_dec(v___x_1589_);
v___x_1591_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1591_, 0, v___x_1590_);
return v___x_1591_;
}
else
{
lean_object* v___x_1592_; 
lean_dec(v_declName_1580_);
v___x_1592_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1592_, 0, v_ranges_1587_);
return v___x_1592_;
}
}
v___jp_1597_:
{
lean_object* v___x_1599_; lean_object* v_a_1600_; 
v___x_1599_ = lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(v___y_1598_, v___y_1584_);
v_a_1600_ = lean_ctor_get(v___x_1599_, 0);
lean_inc(v_a_1600_);
lean_dec_ref(v___x_1599_);
v_ranges_1587_ = v_a_1600_;
goto v___jp_1586_;
}
v___jp_1601_:
{
if (lean_obj_tag(v_declName_1580_) == 0)
{
v___y_1598_ = v_declName_1580_;
goto v___jp_1597_;
}
else
{
lean_object* v_pre_1602_; 
v_pre_1602_ = lean_ctor_get(v_declName_1580_, 0);
lean_inc(v_pre_1602_);
v___y_1598_ = v_pre_1602_;
goto v___jp_1597_;
}
}
v___jp_1603_:
{
if (v___y_1604_ == 0)
{
uint8_t v___x_1605_; 
v___x_1605_ = lean_unbox(v_a_1596_);
lean_dec(v_a_1596_);
if (v___x_1605_ == 0)
{
lean_object* v___x_1606_; lean_object* v_a_1607_; 
lean_inc(v_declName_1580_);
v___x_1606_ = lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(v_declName_1580_, v___y_1584_);
v_a_1607_ = lean_ctor_get(v___x_1606_, 0);
lean_inc(v_a_1607_);
lean_dec_ref(v___x_1606_);
v_ranges_1587_ = v_a_1607_;
goto v___jp_1586_;
}
else
{
goto v___jp_1601_;
}
}
else
{
lean_dec(v_a_1596_);
goto v___jp_1601_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0___boxed(lean_object* v_declName_1610_, lean_object* v___y_1611_, lean_object* v___y_1612_, lean_object* v___y_1613_, lean_object* v___y_1614_, lean_object* v___y_1615_){
_start:
{
lean_object* v_res_1616_; 
v_res_1616_ = lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(v_declName_1610_, v___y_1611_, v___y_1612_, v___y_1613_, v___y_1614_);
lean_dec(v___y_1614_);
lean_dec_ref(v___y_1613_);
lean_dec(v___y_1612_);
lean_dec_ref(v___y_1611_);
return v_res_1616_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation(lean_object* v_judge_1626_, lean_object* v_o_1627_, lean_object* v_a_1628_, lean_object* v_a_1629_, lean_object* v_a_1630_, lean_object* v_a_1631_){
_start:
{
lean_object* v___x_1633_; lean_object* v_env_1634_; lean_object* v_model_1635_; lean_object* v_label_1636_; lean_object* v___y_1638_; lean_object* v___y_1639_; lean_object* v___y_1640_; lean_object* v___y_1641_; uint8_t v___y_1642_; lean_object* v___y_1643_; lean_object* v___y_1648_; lean_object* v___y_1649_; lean_object* v___y_1650_; lean_object* v___y_1651_; lean_object* v___y_1652_; lean_object* v___y_1653_; lean_object* v___y_1654_; uint8_t v___y_1655_; lean_object* v___y_1656_; lean_object* v___y_1659_; lean_object* v___y_1660_; lean_object* v___y_1661_; lean_object* v___y_1662_; lean_object* v___y_1663_; lean_object* v___y_1664_; lean_object* v___y_1665_; uint8_t v___y_1666_; lean_object* v___y_1667_; lean_object* v___x_1669_; lean_object* v___x_1670_; lean_object* v___y_1672_; uint8_t v___y_1673_; lean_object* v___y_1674_; lean_object* v___y_1675_; lean_object* v___y_1676_; lean_object* v___y_1677_; lean_object* v___y_1678_; lean_object* v___y_1679_; lean_object* v___y_1704_; uint8_t v___y_1705_; lean_object* v___y_1706_; lean_object* v___y_1707_; lean_object* v___y_1708_; lean_object* v___y_1709_; lean_object* v___y_1710_; lean_object* v___y_1711_; lean_object* v___y_1770_; lean_object* v___y_1771_; uint8_t v___y_1772_; lean_object* v___y_1773_; lean_object* v___y_1774_; uint8_t v_same_1775_; lean_object* v___y_1776_; lean_object* v___y_1777_; lean_object* v___y_1778_; lean_object* v___y_1779_; lean_object* v___y_1828_; lean_object* v___y_1829_; uint8_t v___y_1830_; uint8_t v___y_1831_; lean_object* v___y_1832_; lean_object* v___y_1833_; lean_object* v___y_1834_; uint8_t v___y_1835_; lean_object* v___y_1838_; lean_object* v___y_1839_; uint8_t v___y_1840_; uint8_t v___y_1841_; lean_object* v___y_1842_; lean_object* v___y_1843_; lean_object* v___y_1844_; lean_object* v___x_1850_; 
v___x_1633_ = lean_st_ref_get(v_a_1631_);
v_env_1634_ = lean_ctor_get(v___x_1633_, 0);
lean_inc_ref(v_env_1634_);
lean_dec(v___x_1633_);
v_model_1635_ = lean_ctor_get(v_o_1627_, 0);
lean_inc(v_model_1635_);
v_label_1636_ = lean_ctor_get(v_o_1627_, 1);
lean_inc_ref(v_label_1636_);
lean_inc_ref(v_o_1627_);
v___x_1669_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement(v_o_1627_);
v___x_1670_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_proof(v_o_1627_);
lean_inc(v___x_1670_);
v___x_1850_ = lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(v___x_1670_, v_a_1628_, v_a_1629_, v_a_1630_, v_a_1631_);
if (lean_obj_tag(v___x_1850_) == 0)
{
lean_object* v_a_1851_; lean_object* v___x_1853_; uint8_t v_isShared_1854_; uint8_t v_isSharedCheck_1923_; 
v_a_1851_ = lean_ctor_get(v___x_1850_, 0);
v_isSharedCheck_1923_ = !lean_is_exclusive(v___x_1850_);
if (v_isSharedCheck_1923_ == 0)
{
v___x_1853_ = v___x_1850_;
v_isShared_1854_ = v_isSharedCheck_1923_;
goto v_resetjp_1852_;
}
else
{
lean_inc(v_a_1851_);
lean_dec(v___x_1850_);
v___x_1853_ = lean_box(0);
v_isShared_1854_ = v_isSharedCheck_1923_;
goto v_resetjp_1852_;
}
v_resetjp_1852_:
{
lean_object* v___y_1856_; uint8_t v___y_1857_; uint8_t v___y_1858_; lean_object* v___y_1859_; lean_object* v___y_1860_; lean_object* v___y_1861_; lean_object* v___y_1886_; 
if (lean_obj_tag(v_a_1851_) == 0)
{
lean_object* v___x_1919_; 
v___x_1919_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__7));
v___y_1886_ = v___x_1919_;
goto v___jp_1885_;
}
else
{
lean_object* v_val_1920_; lean_object* v_range_1921_; lean_object* v_pos_1922_; 
v_val_1920_ = lean_ctor_get(v_a_1851_, 0);
lean_inc(v_val_1920_);
lean_dec_ref_known(v_a_1851_, 1);
v_range_1921_ = lean_ctor_get(v_val_1920_, 0);
lean_inc_ref(v_range_1921_);
lean_dec(v_val_1920_);
v_pos_1922_ = lean_ctor_get(v_range_1921_, 0);
lean_inc_ref(v_pos_1922_);
lean_dec_ref(v_range_1921_);
v___y_1886_ = v_pos_1922_;
goto v___jp_1885_;
}
v___jp_1855_:
{
lean_object* v___x_1862_; lean_object* v___x_1863_; lean_object* v___x_1864_; uint8_t v___x_1865_; 
v___x_1862_ = lean_box(0);
lean_inc(v___x_1669_);
v___x_1863_ = l_Lean_Expr_const___override(v___x_1669_, v___x_1862_);
v___x_1864_ = l_Lean_ConstantInfo_type(v___y_1860_);
v___x_1865_ = lean_expr_eqv(v___x_1864_, v___x_1863_);
if (v___x_1865_ == 0)
{
lean_object* v___x_1866_; uint8_t v_transparency_1867_; uint8_t v___x_1868_; uint8_t v___x_1869_; 
v___x_1866_ = l_Lean_Meta_Context_config(v_a_1628_);
v_transparency_1867_ = lean_ctor_get_uint8(v___x_1866_, 9);
lean_dec_ref(v___x_1866_);
v___x_1868_ = 1;
v___x_1869_ = l_Lean_Meta_instBEqTransparencyMode_beq(v_transparency_1867_, v___x_1868_);
if (v___x_1869_ == 0)
{
lean_object* v_keyedConfig_1870_; uint8_t v_trackZetaDelta_1871_; lean_object* v_zetaDeltaSet_1872_; lean_object* v_lctx_1873_; lean_object* v_localInstances_1874_; lean_object* v_defEqCtx_x3f_1875_; lean_object* v_synthPendingDepth_1876_; lean_object* v_customCanUnfoldPredicate_x3f_1877_; uint8_t v_univApprox_1878_; uint8_t v_inTypeClassResolution_1879_; uint8_t v_cacheInferType_1880_; lean_object* v___x_1881_; lean_object* v___x_1882_; lean_object* v___x_1883_; 
v_keyedConfig_1870_ = lean_ctor_get(v_a_1628_, 0);
v_trackZetaDelta_1871_ = lean_ctor_get_uint8(v_a_1628_, sizeof(void*)*7);
v_zetaDeltaSet_1872_ = lean_ctor_get(v_a_1628_, 1);
v_lctx_1873_ = lean_ctor_get(v_a_1628_, 2);
v_localInstances_1874_ = lean_ctor_get(v_a_1628_, 3);
v_defEqCtx_x3f_1875_ = lean_ctor_get(v_a_1628_, 4);
v_synthPendingDepth_1876_ = lean_ctor_get(v_a_1628_, 5);
v_customCanUnfoldPredicate_x3f_1877_ = lean_ctor_get(v_a_1628_, 6);
v_univApprox_1878_ = lean_ctor_get_uint8(v_a_1628_, sizeof(void*)*7 + 1);
v_inTypeClassResolution_1879_ = lean_ctor_get_uint8(v_a_1628_, sizeof(void*)*7 + 2);
v_cacheInferType_1880_ = lean_ctor_get_uint8(v_a_1628_, sizeof(void*)*7 + 3);
lean_inc_ref(v_keyedConfig_1870_);
v___x_1881_ = l_Lean_Meta_ConfigWithKey_setTransparency(v___x_1868_, v_keyedConfig_1870_);
lean_inc(v_customCanUnfoldPredicate_x3f_1877_);
lean_inc(v_synthPendingDepth_1876_);
lean_inc(v_defEqCtx_x3f_1875_);
lean_inc_ref(v_localInstances_1874_);
lean_inc_ref(v_lctx_1873_);
lean_inc(v_zetaDeltaSet_1872_);
v___x_1882_ = lean_alloc_ctor(0, 7, 4);
lean_ctor_set(v___x_1882_, 0, v___x_1881_);
lean_ctor_set(v___x_1882_, 1, v_zetaDeltaSet_1872_);
lean_ctor_set(v___x_1882_, 2, v_lctx_1873_);
lean_ctor_set(v___x_1882_, 3, v_localInstances_1874_);
lean_ctor_set(v___x_1882_, 4, v_defEqCtx_x3f_1875_);
lean_ctor_set(v___x_1882_, 5, v_synthPendingDepth_1876_);
lean_ctor_set(v___x_1882_, 6, v_customCanUnfoldPredicate_x3f_1877_);
lean_ctor_set_uint8(v___x_1882_, sizeof(void*)*7, v_trackZetaDelta_1871_);
lean_ctor_set_uint8(v___x_1882_, sizeof(void*)*7 + 1, v_univApprox_1878_);
lean_ctor_set_uint8(v___x_1882_, sizeof(void*)*7 + 2, v_inTypeClassResolution_1879_);
lean_ctor_set_uint8(v___x_1882_, sizeof(void*)*7 + 3, v_cacheInferType_1880_);
v___x_1883_ = l_Lean_Meta_isExprDefEq(v___x_1864_, v___x_1863_, v___x_1882_, v_a_1629_, v_a_1630_, v_a_1631_);
lean_dec_ref_known(v___x_1882_, 7);
v___y_1838_ = v___y_1861_;
v___y_1839_ = v___y_1856_;
v___y_1840_ = v___x_1865_;
v___y_1841_ = v___y_1858_;
v___y_1842_ = v___y_1859_;
v___y_1843_ = v___y_1860_;
v___y_1844_ = v___x_1883_;
goto v___jp_1837_;
}
else
{
lean_object* v___x_1884_; 
v___x_1884_ = l_Lean_Meta_isExprDefEq(v___x_1864_, v___x_1863_, v_a_1628_, v_a_1629_, v_a_1630_, v_a_1631_);
v___y_1838_ = v___y_1861_;
v___y_1839_ = v___y_1856_;
v___y_1840_ = v___x_1865_;
v___y_1841_ = v___y_1858_;
v___y_1842_ = v___y_1859_;
v___y_1843_ = v___y_1860_;
v___y_1844_ = v___x_1884_;
goto v___jp_1837_;
}
}
else
{
lean_dec_ref(v___x_1864_);
lean_dec_ref(v___x_1863_);
v___y_1770_ = v___y_1861_;
v___y_1771_ = v___y_1856_;
v___y_1772_ = v___y_1858_;
v___y_1773_ = v___y_1859_;
v___y_1774_ = v___y_1860_;
v_same_1775_ = v___y_1857_;
v___y_1776_ = v_a_1628_;
v___y_1777_ = v_a_1629_;
v___y_1778_ = v_a_1630_;
v___y_1779_ = v_a_1631_;
goto v___jp_1769_;
}
}
v___jp_1885_:
{
lean_object* v___f_1887_; uint8_t v___x_1888_; uint8_t v___x_1889_; 
lean_inc(v_model_1635_);
lean_inc_ref(v___y_1886_);
v___f_1887_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___boxed), 3, 2);
lean_closure_set(v___f_1887_, 0, v___y_1886_);
lean_closure_set(v___f_1887_, 1, v_model_1635_);
v___x_1888_ = 1;
lean_inc(v___x_1669_);
lean_inc_ref(v_env_1634_);
v___x_1889_ = l_Lean_Environment_contains(v_env_1634_, v___x_1669_, v___x_1888_);
if (v___x_1889_ == 0)
{
uint8_t v___x_1890_; lean_object* v___x_1891_; lean_object* v___x_1892_; lean_object* v___x_1893_; lean_object* v___x_1894_; lean_object* v___x_1895_; lean_object* v___x_1896_; lean_object* v___x_1897_; lean_object* v___x_1898_; lean_object* v___x_1900_; 
lean_dec_ref(v___f_1887_);
lean_dec(v___x_1670_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v___x_1890_ = 6;
v___x_1891_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_1669_, v___x_1888_);
v___x_1892_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__6));
v___x_1893_ = lean_string_append(v___x_1891_, v___x_1892_);
v___x_1894_ = lean_unsigned_to_nat(0u);
v___x_1895_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1896_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___x_1897_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1897_, 0, v_label_1636_);
lean_ctor_set(v___x_1897_, 1, v___x_1893_);
lean_ctor_set(v___x_1897_, 2, v___x_1895_);
lean_ctor_set(v___x_1897_, 3, v___x_1896_);
lean_ctor_set(v___x_1897_, 4, v___x_1894_);
lean_ctor_set_uint8(v___x_1897_, sizeof(void*)*5, v___x_1890_);
v___x_1898_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0(v___y_1886_, v_model_1635_, v___x_1897_);
lean_dec_ref(v___y_1886_);
if (v_isShared_1854_ == 0)
{
lean_ctor_set(v___x_1853_, 0, v___x_1898_);
v___x_1900_ = v___x_1853_;
goto v_reusejp_1899_;
}
else
{
lean_object* v_reuseFailAlloc_1901_; 
v_reuseFailAlloc_1901_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1901_, 0, v___x_1898_);
v___x_1900_ = v_reuseFailAlloc_1901_;
goto v_reusejp_1899_;
}
v_reusejp_1899_:
{
return v___x_1900_;
}
}
else
{
uint8_t v___x_1902_; lean_object* v___x_1903_; 
v___x_1902_ = 0;
lean_inc(v___x_1670_);
lean_inc_ref(v_env_1634_);
v___x_1903_ = l_Lean_Environment_find_x3f(v_env_1634_, v___x_1670_, v___x_1902_);
if (lean_obj_tag(v___x_1903_) == 1)
{
lean_object* v_val_1904_; lean_object* v_line_1905_; lean_object* v___x_1906_; 
lean_del_object(v___x_1853_);
lean_dec(v_model_1635_);
v_val_1904_ = lean_ctor_get(v___x_1903_, 0);
lean_inc(v_val_1904_);
lean_dec_ref_known(v___x_1903_, 1);
v_line_1905_ = lean_ctor_get(v___y_1886_, 0);
lean_inc(v_line_1905_);
lean_dec_ref(v___y_1886_);
v___x_1906_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_1634_, v___x_1670_);
if (lean_obj_tag(v___x_1906_) == 0)
{
lean_object* v___x_1907_; 
v___x_1907_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___y_1856_ = v___f_1887_;
v___y_1857_ = v___x_1888_;
v___y_1858_ = v___x_1889_;
v___y_1859_ = v_line_1905_;
v___y_1860_ = v_val_1904_;
v___y_1861_ = v___x_1907_;
goto v___jp_1855_;
}
else
{
lean_object* v_val_1908_; lean_object* v___x_1909_; 
v_val_1908_ = lean_ctor_get(v___x_1906_, 0);
lean_inc(v_val_1908_);
lean_dec_ref_known(v___x_1906_, 1);
v___x_1909_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile(v_val_1908_);
v___y_1856_ = v___f_1887_;
v___y_1857_ = v___x_1888_;
v___y_1858_ = v___x_1889_;
v___y_1859_ = v_line_1905_;
v___y_1860_ = v_val_1904_;
v___y_1861_ = v___x_1909_;
goto v___jp_1855_;
}
}
else
{
uint8_t v___x_1910_; lean_object* v___x_1911_; lean_object* v___x_1912_; lean_object* v___x_1913_; lean_object* v___x_1914_; lean_object* v___x_1915_; lean_object* v___x_1917_; 
lean_dec(v___x_1903_);
lean_dec_ref(v___f_1887_);
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v___x_1910_ = 3;
v___x_1911_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___x_1912_ = lean_unsigned_to_nat(0u);
v___x_1913_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1914_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1914_, 0, v_label_1636_);
lean_ctor_set(v___x_1914_, 1, v___x_1911_);
lean_ctor_set(v___x_1914_, 2, v___x_1913_);
lean_ctor_set(v___x_1914_, 3, v___x_1911_);
lean_ctor_set(v___x_1914_, 4, v___x_1912_);
lean_ctor_set_uint8(v___x_1914_, sizeof(void*)*5, v___x_1910_);
v___x_1915_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0(v___y_1886_, v_model_1635_, v___x_1914_);
lean_dec_ref(v___y_1886_);
if (v_isShared_1854_ == 0)
{
lean_ctor_set(v___x_1853_, 0, v___x_1915_);
v___x_1917_ = v___x_1853_;
goto v_reusejp_1916_;
}
else
{
lean_object* v_reuseFailAlloc_1918_; 
v_reuseFailAlloc_1918_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1918_, 0, v___x_1915_);
v___x_1917_ = v_reuseFailAlloc_1918_;
goto v_reusejp_1916_;
}
v_reusejp_1916_:
{
return v___x_1917_;
}
}
}
}
}
}
else
{
lean_object* v_a_1924_; lean_object* v___x_1926_; uint8_t v_isShared_1927_; uint8_t v_isSharedCheck_1931_; 
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_label_1636_);
lean_dec(v_model_1635_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_a_1924_ = lean_ctor_get(v___x_1850_, 0);
v_isSharedCheck_1931_ = !lean_is_exclusive(v___x_1850_);
if (v_isSharedCheck_1931_ == 0)
{
v___x_1926_ = v___x_1850_;
v_isShared_1927_ = v_isSharedCheck_1931_;
goto v_resetjp_1925_;
}
else
{
lean_inc(v_a_1924_);
lean_dec(v___x_1850_);
v___x_1926_ = lean_box(0);
v_isShared_1927_ = v_isSharedCheck_1931_;
goto v_resetjp_1925_;
}
v_resetjp_1925_:
{
lean_object* v___x_1929_; 
if (v_isShared_1927_ == 0)
{
v___x_1929_ = v___x_1926_;
goto v_reusejp_1928_;
}
else
{
lean_object* v_reuseFailAlloc_1930_; 
v_reuseFailAlloc_1930_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1930_, 0, v_a_1924_);
v___x_1929_ = v_reuseFailAlloc_1930_;
goto v_reusejp_1928_;
}
v_reusejp_1928_:
{
return v___x_1929_;
}
}
}
v___jp_1637_:
{
lean_object* v___x_1644_; lean_object* v___x_1645_; lean_object* v___x_1646_; 
lean_inc_ref(v___y_1639_);
v___x_1644_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1644_, 0, v_label_1636_);
lean_ctor_set(v___x_1644_, 1, v___y_1639_);
lean_ctor_set(v___x_1644_, 2, v___y_1643_);
lean_ctor_set(v___x_1644_, 3, v___y_1638_);
lean_ctor_set(v___x_1644_, 4, v___y_1641_);
lean_ctor_set_uint8(v___x_1644_, sizeof(void*)*5, v___y_1642_);
v___x_1645_ = lean_apply_1(v___y_1640_, v___x_1644_);
v___x_1646_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1646_, 0, v___x_1645_);
return v___x_1646_;
}
v___jp_1647_:
{
lean_object* v___x_1657_; 
v___x_1657_ = l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(v___y_1649_, v___y_1653_, v___y_1654_, v___y_1656_);
lean_dec(v___y_1656_);
lean_dec(v___y_1649_);
v___y_1638_ = v___y_1648_;
v___y_1639_ = v___y_1650_;
v___y_1640_ = v___y_1651_;
v___y_1641_ = v___y_1652_;
v___y_1642_ = v___y_1655_;
v___y_1643_ = v___x_1657_;
goto v___jp_1637_;
}
v___jp_1658_:
{
uint8_t v___x_1668_; 
v___x_1668_ = lean_nat_dec_le(v___y_1667_, v___y_1663_);
if (v___x_1668_ == 0)
{
lean_dec(v___y_1663_);
lean_inc(v___y_1667_);
v___y_1648_ = v___y_1659_;
v___y_1649_ = v___y_1660_;
v___y_1650_ = v___y_1661_;
v___y_1651_ = v___y_1662_;
v___y_1652_ = v___y_1664_;
v___y_1653_ = v___y_1665_;
v___y_1654_ = v___y_1667_;
v___y_1655_ = v___y_1666_;
v___y_1656_ = v___y_1667_;
goto v___jp_1647_;
}
else
{
v___y_1648_ = v___y_1659_;
v___y_1649_ = v___y_1660_;
v___y_1650_ = v___y_1661_;
v___y_1651_ = v___y_1662_;
v___y_1652_ = v___y_1664_;
v___y_1653_ = v___y_1665_;
v___y_1654_ = v___y_1667_;
v___y_1655_ = v___y_1666_;
v___y_1656_ = v___y_1663_;
goto v___jp_1647_;
}
}
v___jp_1671_:
{
lean_object* v_rejected_1680_; uint8_t v___x_1681_; 
v_rejected_1680_ = lean_ctor_get(v_judge_1626_, 2);
lean_inc(v_rejected_1680_);
lean_dec_ref(v_judge_1626_);
lean_inc(v___x_1670_);
v___x_1681_ = lp_leanfran_x2dcpp_Leanfran_Check_hasError(v_env_1634_, v_rejected_1680_, v___x_1670_);
lean_dec(v_rejected_1680_);
if (v___x_1681_ == 0)
{
lean_object* v___x_1682_; lean_object* v_a_1683_; uint8_t v___x_1684_; lean_object* v___x_1685_; size_t v_sz_1686_; size_t v___x_1687_; lean_object* v___x_1688_; lean_object* v___x_1689_; lean_object* v___x_1690_; uint8_t v___x_1691_; 
v___x_1682_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(v___x_1670_, v___y_1679_);
v_a_1683_ = lean_ctor_get(v___x_1682_, 0);
lean_inc(v_a_1683_);
lean_dec_ref(v___x_1682_);
v___x_1684_ = lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus(v_a_1683_);
v___x_1685_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v_sz_1686_ = lean_array_size(v_a_1683_);
v___x_1687_ = ((size_t)0ULL);
v___x_1688_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_checkObligation_spec__2(v___y_1673_, v_sz_1686_, v___x_1687_, v_a_1683_);
v___x_1689_ = lean_array_get_size(v___x_1688_);
v___x_1690_ = lean_unsigned_to_nat(0u);
v___x_1691_ = lean_nat_dec_eq(v___x_1689_, v___x_1690_);
if (v___x_1691_ == 0)
{
lean_object* v___x_1692_; lean_object* v___x_1693_; uint8_t v___x_1694_; 
v___x_1692_ = lean_unsigned_to_nat(1u);
v___x_1693_ = lean_nat_sub(v___x_1689_, v___x_1692_);
v___x_1694_ = lean_nat_dec_le(v___x_1690_, v___x_1693_);
if (v___x_1694_ == 0)
{
lean_inc(v___x_1693_);
v___y_1659_ = v___y_1672_;
v___y_1660_ = v___x_1689_;
v___y_1661_ = v___x_1685_;
v___y_1662_ = v___y_1674_;
v___y_1663_ = v___x_1693_;
v___y_1664_ = v___y_1675_;
v___y_1665_ = v___x_1688_;
v___y_1666_ = v___x_1684_;
v___y_1667_ = v___x_1693_;
goto v___jp_1658_;
}
else
{
v___y_1659_ = v___y_1672_;
v___y_1660_ = v___x_1689_;
v___y_1661_ = v___x_1685_;
v___y_1662_ = v___y_1674_;
v___y_1663_ = v___x_1693_;
v___y_1664_ = v___y_1675_;
v___y_1665_ = v___x_1688_;
v___y_1666_ = v___x_1684_;
v___y_1667_ = v___x_1690_;
goto v___jp_1658_;
}
}
else
{
v___y_1638_ = v___y_1672_;
v___y_1639_ = v___x_1685_;
v___y_1640_ = v___y_1674_;
v___y_1641_ = v___y_1675_;
v___y_1642_ = v___x_1684_;
v___y_1643_ = v___x_1688_;
goto v___jp_1637_;
}
}
else
{
uint8_t v___x_1695_; lean_object* v___x_1696_; lean_object* v___x_1697_; lean_object* v___x_1698_; lean_object* v___x_1699_; lean_object* v___x_1700_; lean_object* v___x_1701_; lean_object* v___x_1702_; 
v___x_1695_ = 5;
v___x_1696_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__1));
v___x_1697_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_1670_, v___x_1681_);
v___x_1698_ = lean_string_append(v___x_1696_, v___x_1697_);
lean_dec_ref(v___x_1697_);
v___x_1699_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1700_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1700_, 0, v_label_1636_);
lean_ctor_set(v___x_1700_, 1, v___x_1698_);
lean_ctor_set(v___x_1700_, 2, v___x_1699_);
lean_ctor_set(v___x_1700_, 3, v___y_1672_);
lean_ctor_set(v___x_1700_, 4, v___y_1675_);
lean_ctor_set_uint8(v___x_1700_, sizeof(void*)*5, v___x_1695_);
v___x_1701_ = lean_apply_1(v___y_1674_, v___x_1700_);
v___x_1702_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_1702_, 0, v___x_1701_);
return v___x_1702_;
}
}
v___jp_1703_:
{
lean_object* v_policy_1712_; uint8_t v_instances_1713_; 
v_policy_1712_ = lean_ctor_get(v_judge_1626_, 0);
v_instances_1713_ = lean_ctor_get_uint8(v_policy_1712_, sizeof(void*)*4 + 1);
if (v_instances_1713_ == 0)
{
lean_dec(v___x_1669_);
v___y_1672_ = v___y_1704_;
v___y_1673_ = v___y_1705_;
v___y_1674_ = v___y_1706_;
v___y_1675_ = v___y_1707_;
v___y_1676_ = v___y_1708_;
v___y_1677_ = v___y_1709_;
v___y_1678_ = v___y_1710_;
v___y_1679_ = v___y_1711_;
goto v___jp_1671_;
}
else
{
lean_object* v___x_1714_; 
lean_inc(v___x_1669_);
v___x_1714_ = lp_leanfran_x2dcpp_Leanfran_Check_orphanInstance(v_judge_1626_, v___x_1669_, v___y_1708_, v___y_1709_, v___y_1710_, v___y_1711_);
if (lean_obj_tag(v___x_1714_) == 0)
{
lean_object* v_a_1715_; lean_object* v___x_1717_; uint8_t v_isShared_1718_; uint8_t v_isSharedCheck_1760_; 
v_a_1715_ = lean_ctor_get(v___x_1714_, 0);
v_isSharedCheck_1760_ = !lean_is_exclusive(v___x_1714_);
if (v_isSharedCheck_1760_ == 0)
{
v___x_1717_ = v___x_1714_;
v_isShared_1718_ = v_isSharedCheck_1760_;
goto v_resetjp_1716_;
}
else
{
lean_inc(v_a_1715_);
lean_dec(v___x_1714_);
v___x_1717_ = lean_box(0);
v_isShared_1718_ = v_isSharedCheck_1760_;
goto v_resetjp_1716_;
}
v_resetjp_1716_:
{
if (lean_obj_tag(v_a_1715_) == 1)
{
lean_object* v_val_1719_; lean_object* v_fst_1720_; lean_object* v_snd_1721_; lean_object* v___x_1722_; lean_object* v___x_1723_; lean_object* v___x_1724_; lean_object* v___x_1725_; lean_object* v___x_1726_; lean_object* v___x_1727_; lean_object* v___x_1728_; lean_object* v___x_1729_; lean_object* v___x_1730_; uint8_t v___x_1731_; lean_object* v___x_1732_; lean_object* v___x_1733_; lean_object* v___x_1734_; lean_object* v___x_1736_; 
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_val_1719_ = lean_ctor_get(v_a_1715_, 0);
lean_inc(v_val_1719_);
lean_dec_ref_known(v_a_1715_, 1);
v_fst_1720_ = lean_ctor_get(v_val_1719_, 0);
lean_inc(v_fst_1720_);
v_snd_1721_ = lean_ctor_get(v_val_1719_, 1);
lean_inc(v_snd_1721_);
lean_dec(v_val_1719_);
v___x_1722_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__2));
v___x_1723_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_fst_1720_, v_instances_1713_);
v___x_1724_ = lean_string_append(v___x_1722_, v___x_1723_);
lean_dec_ref(v___x_1723_);
v___x_1725_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__3));
v___x_1726_ = lean_string_append(v___x_1724_, v___x_1725_);
v___x_1727_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_snd_1721_, v_instances_1713_);
v___x_1728_ = lean_string_append(v___x_1726_, v___x_1727_);
lean_dec_ref(v___x_1727_);
v___x_1729_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__4));
v___x_1730_ = lean_string_append(v___x_1728_, v___x_1729_);
v___x_1731_ = 6;
v___x_1732_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1733_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1733_, 0, v_label_1636_);
lean_ctor_set(v___x_1733_, 1, v___x_1730_);
lean_ctor_set(v___x_1733_, 2, v___x_1732_);
lean_ctor_set(v___x_1733_, 3, v___y_1704_);
lean_ctor_set(v___x_1733_, 4, v___y_1707_);
lean_ctor_set_uint8(v___x_1733_, sizeof(void*)*5, v___x_1731_);
v___x_1734_ = lean_apply_1(v___y_1706_, v___x_1733_);
if (v_isShared_1718_ == 0)
{
lean_ctor_set(v___x_1717_, 0, v___x_1734_);
v___x_1736_ = v___x_1717_;
goto v_reusejp_1735_;
}
else
{
lean_object* v_reuseFailAlloc_1737_; 
v_reuseFailAlloc_1737_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1737_, 0, v___x_1734_);
v___x_1736_ = v_reuseFailAlloc_1737_;
goto v_reusejp_1735_;
}
v_reusejp_1735_:
{
return v___x_1736_;
}
}
else
{
lean_object* v___x_1738_; 
lean_del_object(v___x_1717_);
lean_dec(v_a_1715_);
lean_inc_ref(v_judge_1626_);
v___x_1738_ = lp_leanfran_x2dcpp_Leanfran_Check_changedSyntax(v_judge_1626_, v___x_1669_, v___y_1708_, v___y_1709_, v___y_1710_, v___y_1711_);
lean_dec(v___x_1669_);
if (lean_obj_tag(v___x_1738_) == 0)
{
lean_object* v_a_1739_; lean_object* v___x_1741_; uint8_t v_isShared_1742_; uint8_t v_isSharedCheck_1751_; 
v_a_1739_ = lean_ctor_get(v___x_1738_, 0);
v_isSharedCheck_1751_ = !lean_is_exclusive(v___x_1738_);
if (v_isSharedCheck_1751_ == 0)
{
v___x_1741_ = v___x_1738_;
v_isShared_1742_ = v_isSharedCheck_1751_;
goto v_resetjp_1740_;
}
else
{
lean_inc(v_a_1739_);
lean_dec(v___x_1738_);
v___x_1741_ = lean_box(0);
v_isShared_1742_ = v_isSharedCheck_1751_;
goto v_resetjp_1740_;
}
v_resetjp_1740_:
{
if (lean_obj_tag(v_a_1739_) == 1)
{
lean_object* v_val_1743_; uint8_t v___x_1744_; lean_object* v___x_1745_; lean_object* v___x_1746_; lean_object* v___x_1747_; lean_object* v___x_1749_; 
lean_dec(v___x_1670_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_val_1743_ = lean_ctor_get(v_a_1739_, 0);
lean_inc(v_val_1743_);
lean_dec_ref_known(v_a_1739_, 1);
v___x_1744_ = 6;
v___x_1745_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1746_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1746_, 0, v_label_1636_);
lean_ctor_set(v___x_1746_, 1, v_val_1743_);
lean_ctor_set(v___x_1746_, 2, v___x_1745_);
lean_ctor_set(v___x_1746_, 3, v___y_1704_);
lean_ctor_set(v___x_1746_, 4, v___y_1707_);
lean_ctor_set_uint8(v___x_1746_, sizeof(void*)*5, v___x_1744_);
v___x_1747_ = lean_apply_1(v___y_1706_, v___x_1746_);
if (v_isShared_1742_ == 0)
{
lean_ctor_set(v___x_1741_, 0, v___x_1747_);
v___x_1749_ = v___x_1741_;
goto v_reusejp_1748_;
}
else
{
lean_object* v_reuseFailAlloc_1750_; 
v_reuseFailAlloc_1750_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1750_, 0, v___x_1747_);
v___x_1749_ = v_reuseFailAlloc_1750_;
goto v_reusejp_1748_;
}
v_reusejp_1748_:
{
return v___x_1749_;
}
}
else
{
lean_del_object(v___x_1741_);
lean_dec(v_a_1739_);
v___y_1672_ = v___y_1704_;
v___y_1673_ = v___y_1705_;
v___y_1674_ = v___y_1706_;
v___y_1675_ = v___y_1707_;
v___y_1676_ = v___y_1708_;
v___y_1677_ = v___y_1709_;
v___y_1678_ = v___y_1710_;
v___y_1679_ = v___y_1711_;
goto v___jp_1671_;
}
}
}
else
{
lean_object* v_a_1752_; lean_object* v___x_1754_; uint8_t v_isShared_1755_; uint8_t v_isSharedCheck_1759_; 
lean_dec(v___y_1707_);
lean_dec_ref(v___y_1706_);
lean_dec_ref(v___y_1704_);
lean_dec(v___x_1670_);
lean_dec_ref(v_label_1636_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_a_1752_ = lean_ctor_get(v___x_1738_, 0);
v_isSharedCheck_1759_ = !lean_is_exclusive(v___x_1738_);
if (v_isSharedCheck_1759_ == 0)
{
v___x_1754_ = v___x_1738_;
v_isShared_1755_ = v_isSharedCheck_1759_;
goto v_resetjp_1753_;
}
else
{
lean_inc(v_a_1752_);
lean_dec(v___x_1738_);
v___x_1754_ = lean_box(0);
v_isShared_1755_ = v_isSharedCheck_1759_;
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
lean_object* v_reuseFailAlloc_1758_; 
v_reuseFailAlloc_1758_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1758_, 0, v_a_1752_);
v___x_1757_ = v_reuseFailAlloc_1758_;
goto v_reusejp_1756_;
}
v_reusejp_1756_:
{
return v___x_1757_;
}
}
}
}
}
}
else
{
lean_object* v_a_1761_; lean_object* v___x_1763_; uint8_t v_isShared_1764_; uint8_t v_isSharedCheck_1768_; 
lean_dec(v___y_1707_);
lean_dec_ref(v___y_1706_);
lean_dec_ref(v___y_1704_);
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_label_1636_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_a_1761_ = lean_ctor_get(v___x_1714_, 0);
v_isSharedCheck_1768_ = !lean_is_exclusive(v___x_1714_);
if (v_isSharedCheck_1768_ == 0)
{
v___x_1763_ = v___x_1714_;
v_isShared_1764_ = v_isSharedCheck_1768_;
goto v_resetjp_1762_;
}
else
{
lean_inc(v_a_1761_);
lean_dec(v___x_1714_);
v___x_1763_ = lean_box(0);
v_isShared_1764_ = v_isSharedCheck_1768_;
goto v_resetjp_1762_;
}
v_resetjp_1762_:
{
lean_object* v___x_1766_; 
if (v_isShared_1764_ == 0)
{
v___x_1766_ = v___x_1763_;
goto v_reusejp_1765_;
}
else
{
lean_object* v_reuseFailAlloc_1767_; 
v_reuseFailAlloc_1767_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1767_, 0, v_a_1761_);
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
}
v___jp_1769_:
{
if (v_same_1775_ == 0)
{
lean_object* v___x_1780_; lean_object* v___x_1781_; 
lean_dec(v___x_1669_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v___x_1780_ = l_Lean_ConstantInfo_type(v___y_1774_);
lean_dec_ref(v___y_1774_);
v___x_1781_ = l_Lean_Meta_ppExpr(v___x_1780_, v___y_1776_, v___y_1777_, v___y_1778_, v___y_1779_);
if (lean_obj_tag(v___x_1781_) == 0)
{
lean_object* v_a_1782_; lean_object* v___x_1784_; uint8_t v_isShared_1785_; uint8_t v_isSharedCheck_1800_; 
v_a_1782_ = lean_ctor_get(v___x_1781_, 0);
v_isSharedCheck_1800_ = !lean_is_exclusive(v___x_1781_);
if (v_isSharedCheck_1800_ == 0)
{
v___x_1784_ = v___x_1781_;
v_isShared_1785_ = v_isSharedCheck_1800_;
goto v_resetjp_1783_;
}
else
{
lean_inc(v_a_1782_);
lean_dec(v___x_1781_);
v___x_1784_ = lean_box(0);
v_isShared_1785_ = v_isSharedCheck_1800_;
goto v_resetjp_1783_;
}
v_resetjp_1783_:
{
uint8_t v___x_1786_; lean_object* v___x_1787_; lean_object* v___x_1788_; lean_object* v___x_1789_; lean_object* v___x_1790_; lean_object* v___x_1791_; lean_object* v___x_1792_; lean_object* v___x_1793_; lean_object* v___x_1794_; lean_object* v___x_1795_; lean_object* v___x_1796_; lean_object* v___x_1798_; 
v___x_1786_ = 4;
v___x_1787_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_1670_, v___y_1772_);
v___x_1788_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__5));
v___x_1789_ = lean_string_append(v___x_1787_, v___x_1788_);
v___x_1790_ = lean_unsigned_to_nat(120u);
v___x_1791_ = lean_unsigned_to_nat(0u);
v___x_1792_ = l_Std_Format_pretty(v_a_1782_, v___x_1790_, v___x_1791_, v___x_1791_);
v___x_1793_ = lean_string_append(v___x_1789_, v___x_1792_);
lean_dec_ref(v___x_1792_);
v___x_1794_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1795_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1795_, 0, v_label_1636_);
lean_ctor_set(v___x_1795_, 1, v___x_1793_);
lean_ctor_set(v___x_1795_, 2, v___x_1794_);
lean_ctor_set(v___x_1795_, 3, v___y_1770_);
lean_ctor_set(v___x_1795_, 4, v___y_1773_);
lean_ctor_set_uint8(v___x_1795_, sizeof(void*)*5, v___x_1786_);
v___x_1796_ = lean_apply_1(v___y_1771_, v___x_1795_);
if (v_isShared_1785_ == 0)
{
lean_ctor_set(v___x_1784_, 0, v___x_1796_);
v___x_1798_ = v___x_1784_;
goto v_reusejp_1797_;
}
else
{
lean_object* v_reuseFailAlloc_1799_; 
v_reuseFailAlloc_1799_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1799_, 0, v___x_1796_);
v___x_1798_ = v_reuseFailAlloc_1799_;
goto v_reusejp_1797_;
}
v_reusejp_1797_:
{
return v___x_1798_;
}
}
}
else
{
lean_object* v_a_1801_; lean_object* v___x_1803_; uint8_t v_isShared_1804_; uint8_t v_isSharedCheck_1808_; 
lean_dec(v___y_1773_);
lean_dec_ref(v___y_1771_);
lean_dec_ref(v___y_1770_);
lean_dec(v___x_1670_);
lean_dec_ref(v_label_1636_);
v_a_1801_ = lean_ctor_get(v___x_1781_, 0);
v_isSharedCheck_1808_ = !lean_is_exclusive(v___x_1781_);
if (v_isSharedCheck_1808_ == 0)
{
v___x_1803_ = v___x_1781_;
v_isShared_1804_ = v_isSharedCheck_1808_;
goto v_resetjp_1802_;
}
else
{
lean_inc(v_a_1801_);
lean_dec(v___x_1781_);
v___x_1803_ = lean_box(0);
v_isShared_1804_ = v_isSharedCheck_1808_;
goto v_resetjp_1802_;
}
v_resetjp_1802_:
{
lean_object* v___x_1806_; 
if (v_isShared_1804_ == 0)
{
v___x_1806_ = v___x_1803_;
goto v_reusejp_1805_;
}
else
{
lean_object* v_reuseFailAlloc_1807_; 
v_reuseFailAlloc_1807_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1807_, 0, v_a_1801_);
v___x_1806_ = v_reuseFailAlloc_1807_;
goto v_reusejp_1805_;
}
v_reusejp_1805_:
{
return v___x_1806_;
}
}
}
}
else
{
lean_object* v_policy_1809_; uint8_t v_replay_1810_; 
lean_dec_ref(v___y_1774_);
v_policy_1809_ = lean_ctor_get(v_judge_1626_, 0);
v_replay_1810_ = lean_ctor_get_uint8(v_policy_1809_, sizeof(void*)*4);
if (v_replay_1810_ == 0)
{
v___y_1704_ = v___y_1770_;
v___y_1705_ = v_same_1775_;
v___y_1706_ = v___y_1771_;
v___y_1707_ = v___y_1773_;
v___y_1708_ = v___y_1776_;
v___y_1709_ = v___y_1777_;
v___y_1710_ = v___y_1778_;
v___y_1711_ = v___y_1779_;
goto v___jp_1703_;
}
else
{
lean_object* v___x_1811_; lean_object* v___x_1812_; lean_object* v___x_1813_; lean_object* v_a_1814_; lean_object* v___x_1816_; uint8_t v_isShared_1817_; uint8_t v_isSharedCheck_1826_; 
v___x_1811_ = lean_box(0);
lean_inc(v___x_1669_);
v___x_1812_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1812_, 0, v___x_1669_);
lean_ctor_set(v___x_1812_, 1, v___x_1811_);
lean_inc(v___x_1670_);
lean_inc_ref(v_env_1634_);
v___x_1813_ = lp_leanfran_x2dcpp_Leanfran_Check_rejection(v_judge_1626_, v_env_1634_, v___x_1670_, v___x_1812_);
v_a_1814_ = lean_ctor_get(v___x_1813_, 0);
v_isSharedCheck_1826_ = !lean_is_exclusive(v___x_1813_);
if (v_isSharedCheck_1826_ == 0)
{
v___x_1816_ = v___x_1813_;
v_isShared_1817_ = v_isSharedCheck_1826_;
goto v_resetjp_1815_;
}
else
{
lean_inc(v_a_1814_);
lean_dec(v___x_1813_);
v___x_1816_ = lean_box(0);
v_isShared_1817_ = v_isSharedCheck_1826_;
goto v_resetjp_1815_;
}
v_resetjp_1815_:
{
if (lean_obj_tag(v_a_1814_) == 1)
{
lean_object* v_val_1818_; uint8_t v___x_1819_; lean_object* v___x_1820_; lean_object* v___x_1821_; lean_object* v___x_1822_; lean_object* v___x_1824_; 
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v_val_1818_ = lean_ctor_get(v_a_1814_, 0);
lean_inc(v_val_1818_);
lean_dec_ref_known(v_a_1814_, 1);
v___x_1819_ = 5;
v___x_1820_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_1821_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_1821_, 0, v_label_1636_);
lean_ctor_set(v___x_1821_, 1, v_val_1818_);
lean_ctor_set(v___x_1821_, 2, v___x_1820_);
lean_ctor_set(v___x_1821_, 3, v___y_1770_);
lean_ctor_set(v___x_1821_, 4, v___y_1773_);
lean_ctor_set_uint8(v___x_1821_, sizeof(void*)*5, v___x_1819_);
v___x_1822_ = lean_apply_1(v___y_1771_, v___x_1821_);
if (v_isShared_1817_ == 0)
{
lean_ctor_set(v___x_1816_, 0, v___x_1822_);
v___x_1824_ = v___x_1816_;
goto v_reusejp_1823_;
}
else
{
lean_object* v_reuseFailAlloc_1825_; 
v_reuseFailAlloc_1825_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_1825_, 0, v___x_1822_);
v___x_1824_ = v_reuseFailAlloc_1825_;
goto v_reusejp_1823_;
}
v_reusejp_1823_:
{
return v___x_1824_;
}
}
else
{
lean_del_object(v___x_1816_);
lean_dec(v_a_1814_);
v___y_1704_ = v___y_1770_;
v___y_1705_ = v_same_1775_;
v___y_1706_ = v___y_1771_;
v___y_1707_ = v___y_1773_;
v___y_1708_ = v___y_1776_;
v___y_1709_ = v___y_1777_;
v___y_1710_ = v___y_1778_;
v___y_1711_ = v___y_1779_;
goto v___jp_1703_;
}
}
}
}
}
v___jp_1827_:
{
if (v___y_1835_ == 0)
{
lean_dec_ref(v___y_1834_);
v___y_1770_ = v___y_1828_;
v___y_1771_ = v___y_1829_;
v___y_1772_ = v___y_1830_;
v___y_1773_ = v___y_1832_;
v___y_1774_ = v___y_1833_;
v_same_1775_ = v___y_1831_;
v___y_1776_ = v_a_1628_;
v___y_1777_ = v_a_1629_;
v___y_1778_ = v_a_1630_;
v___y_1779_ = v_a_1631_;
goto v___jp_1769_;
}
else
{
lean_object* v___x_1836_; 
lean_dec_ref(v___y_1833_);
lean_dec(v___y_1832_);
lean_dec_ref(v___y_1829_);
lean_dec_ref(v___y_1828_);
lean_dec(v___x_1670_);
lean_dec(v___x_1669_);
lean_dec_ref(v_label_1636_);
lean_dec_ref(v_env_1634_);
lean_dec_ref(v_judge_1626_);
v___x_1836_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_1836_, 0, v___y_1834_);
return v___x_1836_;
}
}
v___jp_1837_:
{
if (lean_obj_tag(v___y_1844_) == 0)
{
lean_object* v_a_1845_; uint8_t v___x_1846_; 
v_a_1845_ = lean_ctor_get(v___y_1844_, 0);
lean_inc(v_a_1845_);
lean_dec_ref_known(v___y_1844_, 1);
v___x_1846_ = lean_unbox(v_a_1845_);
lean_dec(v_a_1845_);
v___y_1770_ = v___y_1838_;
v___y_1771_ = v___y_1839_;
v___y_1772_ = v___y_1841_;
v___y_1773_ = v___y_1842_;
v___y_1774_ = v___y_1843_;
v_same_1775_ = v___x_1846_;
v___y_1776_ = v_a_1628_;
v___y_1777_ = v_a_1629_;
v___y_1778_ = v_a_1630_;
v___y_1779_ = v_a_1631_;
goto v___jp_1769_;
}
else
{
lean_object* v_a_1847_; uint8_t v___x_1848_; 
v_a_1847_ = lean_ctor_get(v___y_1844_, 0);
lean_inc(v_a_1847_);
lean_dec_ref_known(v___y_1844_, 1);
v___x_1848_ = l_Lean_Exception_isInterrupt(v_a_1847_);
if (v___x_1848_ == 0)
{
uint8_t v___x_1849_; 
lean_inc(v_a_1847_);
v___x_1849_ = l_Lean_Exception_isRuntime(v_a_1847_);
v___y_1828_ = v___y_1838_;
v___y_1829_ = v___y_1839_;
v___y_1830_ = v___y_1841_;
v___y_1831_ = v___y_1840_;
v___y_1832_ = v___y_1842_;
v___y_1833_ = v___y_1843_;
v___y_1834_ = v_a_1847_;
v___y_1835_ = v___x_1849_;
goto v___jp_1827_;
}
else
{
v___y_1828_ = v___y_1838_;
v___y_1829_ = v___y_1839_;
v___y_1830_ = v___y_1841_;
v___y_1831_ = v___y_1840_;
v___y_1832_ = v___y_1842_;
v___y_1833_ = v___y_1843_;
v___y_1834_ = v_a_1847_;
v___y_1835_ = v___x_1848_;
goto v___jp_1827_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___boxed(lean_object* v_judge_1932_, lean_object* v_o_1933_, lean_object* v_a_1934_, lean_object* v_a_1935_, lean_object* v_a_1936_, lean_object* v_a_1937_, lean_object* v_a_1938_){
_start:
{
lean_object* v_res_1939_; 
v_res_1939_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation(v_judge_1932_, v_o_1933_, v_a_1934_, v_a_1935_, v_a_1936_, v_a_1937_);
lean_dec(v_a_1937_);
lean_dec_ref(v_a_1936_);
lean_dec(v_a_1935_);
lean_dec_ref(v_a_1934_);
return v_res_1939_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0(lean_object* v_declName_1940_, lean_object* v___y_1941_, lean_object* v___y_1942_, lean_object* v___y_1943_, lean_object* v___y_1944_){
_start:
{
lean_object* v___x_1946_; 
v___x_1946_ = lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___redArg(v_declName_1940_, v___y_1944_);
return v___x_1946_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0___boxed(lean_object* v_declName_1947_, lean_object* v___y_1948_, lean_object* v___y_1949_, lean_object* v___y_1950_, lean_object* v___y_1951_, lean_object* v___y_1952_){
_start:
{
lean_object* v_res_1953_; 
v_res_1953_ = lp_leanfran_x2dcpp_Lean_findDeclarationRangesCore_x3f___at___00Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0_spec__0(v_declName_1947_, v___y_1948_, v___y_1949_, v___y_1950_, v___y_1951_);
lean_dec(v___y_1951_);
lean_dec_ref(v___y_1950_);
lean_dec(v___y_1949_);
lean_dec_ref(v___y_1948_);
return v_res_1953_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_runs_spec__0(lean_object* v_env_1954_, lean_object* v_a_1955_, lean_object* v_a_1956_){
_start:
{
if (lean_obj_tag(v_a_1955_) == 0)
{
lean_object* v___x_1957_; 
lean_dec_ref(v_env_1954_);
v___x_1957_ = l_List_reverse___redArg(v_a_1956_);
return v___x_1957_;
}
else
{
lean_object* v_head_1958_; lean_object* v_tail_1959_; lean_object* v___x_1961_; uint8_t v_isShared_1962_; uint8_t v_isSharedCheck_1970_; 
v_head_1958_ = lean_ctor_get(v_a_1955_, 0);
v_tail_1959_ = lean_ctor_get(v_a_1955_, 1);
v_isSharedCheck_1970_ = !lean_is_exclusive(v_a_1955_);
if (v_isSharedCheck_1970_ == 0)
{
v___x_1961_ = v_a_1955_;
v_isShared_1962_ = v_isSharedCheck_1970_;
goto v_resetjp_1960_;
}
else
{
lean_inc(v_tail_1959_);
lean_inc(v_head_1958_);
lean_dec(v_a_1955_);
v___x_1961_ = lean_box(0);
v_isShared_1962_ = v_isSharedCheck_1970_;
goto v_resetjp_1960_;
}
v_resetjp_1960_:
{
uint8_t v___x_1963_; uint8_t v___x_1964_; 
v___x_1963_ = 1;
lean_inc(v_head_1958_);
lean_inc_ref(v_env_1954_);
v___x_1964_ = l_Lean_Environment_contains(v_env_1954_, v_head_1958_, v___x_1963_);
if (v___x_1964_ == 0)
{
lean_del_object(v___x_1961_);
lean_dec(v_head_1958_);
v_a_1955_ = v_tail_1959_;
goto _start;
}
else
{
lean_object* v___x_1967_; 
if (v_isShared_1962_ == 0)
{
lean_ctor_set(v___x_1961_, 1, v_a_1956_);
v___x_1967_ = v___x_1961_;
goto v_reusejp_1966_;
}
else
{
lean_object* v_reuseFailAlloc_1969_; 
v_reuseFailAlloc_1969_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_1969_, 0, v_head_1958_);
lean_ctor_set(v_reuseFailAlloc_1969_, 1, v_a_1956_);
v___x_1967_ = v_reuseFailAlloc_1969_;
goto v_reusejp_1966_;
}
v_reusejp_1966_:
{
v_a_1955_ = v_tail_1959_;
v_a_1956_ = v___x_1967_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runs(lean_object* v_env_1971_, lean_object* v_c_1972_){
_start:
{
lean_object* v___y_1974_; lean_object* v___y_1975_; lean_object* v___y_1983_; uint8_t v___x_1989_; lean_object* v___x_1990_; 
v___x_1989_ = 0;
lean_inc(v_c_1972_);
lean_inc_ref(v_env_1971_);
v___x_1990_ = l_Lean_Environment_find_x3f(v_env_1971_, v_c_1972_, v___x_1989_);
if (lean_obj_tag(v___x_1990_) == 0)
{
lean_object* v___x_1991_; 
v___x_1991_ = lean_box(0);
v___y_1983_ = v___x_1991_;
goto v___jp_1982_;
}
else
{
lean_object* v_val_1992_; 
v_val_1992_ = lean_ctor_get(v___x_1990_, 0);
lean_inc(v_val_1992_);
lean_dec_ref_known(v___x_1990_, 1);
if (lean_obj_tag(v_val_1992_) == 2)
{
lean_object* v___x_1993_; 
lean_dec_ref_known(v_val_1992_, 1);
v___x_1993_ = lean_box(0);
v___y_1983_ = v___x_1993_;
goto v___jp_1982_;
}
else
{
lean_object* v___x_1994_; lean_object* v___x_1995_; lean_object* v___x_1996_; uint8_t v___x_1997_; lean_object* v___x_1998_; 
v___x_1994_ = l_Lean_ConstantInfo_type(v_val_1992_);
v___x_1995_ = l_Lean_Expr_getUsedConstants(v___x_1994_);
v___x_1996_ = lean_array_to_list(v___x_1995_);
v___x_1997_ = 1;
v___x_1998_ = l_Lean_ConstantInfo_value_x3f(v_val_1992_, v___x_1997_);
if (lean_obj_tag(v___x_1998_) == 0)
{
lean_object* v___x_1999_; lean_object* v___x_2000_; 
v___x_1999_ = lean_box(0);
v___x_2000_ = l_List_appendTR___redArg(v___x_1996_, v___x_1999_);
v___y_1983_ = v___x_2000_;
goto v___jp_1982_;
}
else
{
lean_object* v_val_2001_; lean_object* v___x_2002_; lean_object* v___x_2003_; lean_object* v___x_2004_; 
v_val_2001_ = lean_ctor_get(v___x_1998_, 0);
lean_inc(v_val_2001_);
lean_dec_ref_known(v___x_1998_, 1);
v___x_2002_ = l_Lean_Expr_getUsedConstants(v_val_2001_);
v___x_2003_ = lean_array_to_list(v___x_2002_);
v___x_2004_ = l_List_appendTR___redArg(v___x_1996_, v___x_2003_);
v___y_1983_ = v___x_2004_;
goto v___jp_1982_;
}
}
}
v___jp_1973_:
{
lean_object* v___x_1976_; lean_object* v___x_1977_; lean_object* v___x_1978_; lean_object* v_implementations_1979_; lean_object* v___x_1980_; lean_object* v___x_1981_; 
v___x_1976_ = l_Lean_Compiler_mkUnsafeRecName(v_c_1972_);
v___x_1977_ = lean_box(0);
v___x_1978_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1978_, 0, v___x_1976_);
lean_ctor_set(v___x_1978_, 1, v___x_1977_);
v_implementations_1979_ = l_List_appendTR___redArg(v___y_1975_, v___x_1978_);
v___x_1980_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_runs_spec__0(v_env_1971_, v_implementations_1979_, v___x_1977_);
v___x_1981_ = l_List_appendTR___redArg(v___y_1974_, v___x_1980_);
return v___x_1981_;
}
v___jp_1982_:
{
lean_object* v___x_1984_; 
lean_inc(v_c_1972_);
lean_inc_ref(v_env_1971_);
v___x_1984_ = l_Lean_Compiler_getImplementedBy_x3f(v_env_1971_, v_c_1972_);
if (lean_obj_tag(v___x_1984_) == 0)
{
lean_object* v___x_1985_; 
v___x_1985_ = lean_box(0);
v___y_1974_ = v___y_1983_;
v___y_1975_ = v___x_1985_;
goto v___jp_1973_;
}
else
{
lean_object* v_val_1986_; lean_object* v___x_1987_; lean_object* v___x_1988_; 
v_val_1986_ = lean_ctor_get(v___x_1984_, 0);
lean_inc(v_val_1986_);
lean_dec_ref_known(v___x_1984_, 1);
v___x_1987_ = lean_box(0);
v___x_1988_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_1988_, 0, v_val_1986_);
lean_ctor_set(v___x_1988_, 1, v___x_1987_);
v___y_1974_ = v___y_1983_;
v___y_1975_ = v___x_1988_;
goto v___jp_1973_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg(lean_object* v_specs_2005_, lean_object* v_env_2006_, lean_object* v_modules_2007_, lean_object* v_a_2008_){
_start:
{
lean_object* v_snd_2009_; lean_object* v___x_2011_; uint8_t v_isShared_2012_; uint8_t v_isSharedCheck_2067_; 
v_snd_2009_ = lean_ctor_get(v_a_2008_, 1);
v_isSharedCheck_2067_ = !lean_is_exclusive(v_a_2008_);
if (v_isSharedCheck_2067_ == 0)
{
lean_object* v_unused_2068_; 
v_unused_2068_ = lean_ctor_get(v_a_2008_, 0);
lean_dec(v_unused_2068_);
v___x_2011_ = v_a_2008_;
v_isShared_2012_ = v_isSharedCheck_2067_;
goto v_resetjp_2010_;
}
else
{
lean_inc(v_snd_2009_);
lean_dec(v_a_2008_);
v___x_2011_ = lean_box(0);
v_isShared_2012_ = v_isSharedCheck_2067_;
goto v_resetjp_2010_;
}
v_resetjp_2010_:
{
lean_object* v_fst_2013_; lean_object* v_snd_2014_; lean_object* v___x_2016_; uint8_t v_isShared_2017_; uint8_t v_isSharedCheck_2066_; 
v_fst_2013_ = lean_ctor_get(v_snd_2009_, 0);
v_snd_2014_ = lean_ctor_get(v_snd_2009_, 1);
v_isSharedCheck_2066_ = !lean_is_exclusive(v_snd_2009_);
if (v_isSharedCheck_2066_ == 0)
{
v___x_2016_ = v_snd_2009_;
v_isShared_2017_ = v_isSharedCheck_2066_;
goto v_resetjp_2015_;
}
else
{
lean_inc(v_snd_2014_);
lean_inc(v_fst_2013_);
lean_dec(v_snd_2009_);
v___x_2016_ = lean_box(0);
v_isShared_2017_ = v_isSharedCheck_2066_;
goto v_resetjp_2015_;
}
v_resetjp_2015_:
{
lean_object* v___x_2018_; 
v___x_2018_ = lean_box(0);
if (lean_obj_tag(v_fst_2013_) == 1)
{
lean_object* v_head_2019_; lean_object* v_tail_2020_; uint8_t v___x_2021_; 
v_head_2019_ = lean_ctor_get(v_fst_2013_, 0);
lean_inc(v_head_2019_);
v_tail_2020_ = lean_ctor_get(v_fst_2013_, 1);
lean_inc(v_tail_2020_);
lean_dec_ref_known(v_fst_2013_, 2);
v___x_2021_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_head_2019_, v_specs_2005_);
if (v___x_2021_ == 0)
{
uint8_t v___x_2022_; 
v___x_2022_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_head_2019_, v_snd_2014_);
if (v___x_2022_ == 0)
{
lean_object* v___x_2023_; uint8_t v___y_2025_; lean_object* v___x_2042_; 
lean_inc(v_head_2019_);
v___x_2023_ = l_Lean_NameSet_insert(v_snd_2014_, v_head_2019_);
v___x_2042_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_2006_, v_head_2019_);
if (lean_obj_tag(v___x_2042_) == 0)
{
v___y_2025_ = v___x_2022_;
goto v___jp_2024_;
}
else
{
lean_object* v_val_2043_; uint8_t v___x_2044_; 
v_val_2043_ = lean_ctor_get(v___x_2042_, 0);
lean_inc(v_val_2043_);
lean_dec_ref_known(v___x_2042_, 1);
v___x_2044_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_val_2043_, v_modules_2007_);
lean_dec(v_val_2043_);
v___y_2025_ = v___x_2044_;
goto v___jp_2024_;
}
v___jp_2024_:
{
if (v___y_2025_ == 0)
{
lean_object* v___x_2027_; 
lean_dec(v_head_2019_);
if (v_isShared_2017_ == 0)
{
lean_ctor_set(v___x_2016_, 1, v___x_2023_);
lean_ctor_set(v___x_2016_, 0, v_tail_2020_);
v___x_2027_ = v___x_2016_;
goto v_reusejp_2026_;
}
else
{
lean_object* v_reuseFailAlloc_2032_; 
v_reuseFailAlloc_2032_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2032_, 0, v_tail_2020_);
lean_ctor_set(v_reuseFailAlloc_2032_, 1, v___x_2023_);
v___x_2027_ = v_reuseFailAlloc_2032_;
goto v_reusejp_2026_;
}
v_reusejp_2026_:
{
lean_object* v___x_2029_; 
if (v_isShared_2012_ == 0)
{
lean_ctor_set(v___x_2011_, 1, v___x_2027_);
lean_ctor_set(v___x_2011_, 0, v___x_2018_);
v___x_2029_ = v___x_2011_;
goto v_reusejp_2028_;
}
else
{
lean_object* v_reuseFailAlloc_2031_; 
v_reuseFailAlloc_2031_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2031_, 0, v___x_2018_);
lean_ctor_set(v_reuseFailAlloc_2031_, 1, v___x_2027_);
v___x_2029_ = v_reuseFailAlloc_2031_;
goto v_reusejp_2028_;
}
v_reusejp_2028_:
{
v_a_2008_ = v___x_2029_;
goto _start;
}
}
}
else
{
lean_object* v___x_2033_; lean_object* v___x_2034_; lean_object* v___x_2036_; 
lean_inc_ref(v_env_2006_);
v___x_2033_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runs(v_env_2006_, v_head_2019_);
v___x_2034_ = l_List_appendTR___redArg(v___x_2033_, v_tail_2020_);
if (v_isShared_2017_ == 0)
{
lean_ctor_set(v___x_2016_, 1, v___x_2023_);
lean_ctor_set(v___x_2016_, 0, v___x_2034_);
v___x_2036_ = v___x_2016_;
goto v_reusejp_2035_;
}
else
{
lean_object* v_reuseFailAlloc_2041_; 
v_reuseFailAlloc_2041_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2041_, 0, v___x_2034_);
lean_ctor_set(v_reuseFailAlloc_2041_, 1, v___x_2023_);
v___x_2036_ = v_reuseFailAlloc_2041_;
goto v_reusejp_2035_;
}
v_reusejp_2035_:
{
lean_object* v___x_2038_; 
if (v_isShared_2012_ == 0)
{
lean_ctor_set(v___x_2011_, 1, v___x_2036_);
lean_ctor_set(v___x_2011_, 0, v___x_2018_);
v___x_2038_ = v___x_2011_;
goto v_reusejp_2037_;
}
else
{
lean_object* v_reuseFailAlloc_2040_; 
v_reuseFailAlloc_2040_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2040_, 0, v___x_2018_);
lean_ctor_set(v_reuseFailAlloc_2040_, 1, v___x_2036_);
v___x_2038_ = v_reuseFailAlloc_2040_;
goto v_reusejp_2037_;
}
v_reusejp_2037_:
{
v_a_2008_ = v___x_2038_;
goto _start;
}
}
}
}
}
else
{
lean_object* v___x_2046_; 
lean_dec(v_head_2019_);
if (v_isShared_2017_ == 0)
{
lean_ctor_set(v___x_2016_, 0, v_tail_2020_);
v___x_2046_ = v___x_2016_;
goto v_reusejp_2045_;
}
else
{
lean_object* v_reuseFailAlloc_2051_; 
v_reuseFailAlloc_2051_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2051_, 0, v_tail_2020_);
lean_ctor_set(v_reuseFailAlloc_2051_, 1, v_snd_2014_);
v___x_2046_ = v_reuseFailAlloc_2051_;
goto v_reusejp_2045_;
}
v_reusejp_2045_:
{
lean_object* v___x_2048_; 
if (v_isShared_2012_ == 0)
{
lean_ctor_set(v___x_2011_, 1, v___x_2046_);
lean_ctor_set(v___x_2011_, 0, v___x_2018_);
v___x_2048_ = v___x_2011_;
goto v_reusejp_2047_;
}
else
{
lean_object* v_reuseFailAlloc_2050_; 
v_reuseFailAlloc_2050_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2050_, 0, v___x_2018_);
lean_ctor_set(v_reuseFailAlloc_2050_, 1, v___x_2046_);
v___x_2048_ = v_reuseFailAlloc_2050_;
goto v_reusejp_2047_;
}
v_reusejp_2047_:
{
v_a_2008_ = v___x_2048_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_2052_; lean_object* v___x_2053_; lean_object* v___x_2055_; 
lean_dec(v_head_2019_);
lean_dec_ref(v_env_2006_);
v___x_2052_ = lean_box(v___x_2021_);
v___x_2053_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2053_, 0, v___x_2052_);
if (v_isShared_2017_ == 0)
{
lean_ctor_set(v___x_2016_, 0, v_tail_2020_);
v___x_2055_ = v___x_2016_;
goto v_reusejp_2054_;
}
else
{
lean_object* v_reuseFailAlloc_2059_; 
v_reuseFailAlloc_2059_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2059_, 0, v_tail_2020_);
lean_ctor_set(v_reuseFailAlloc_2059_, 1, v_snd_2014_);
v___x_2055_ = v_reuseFailAlloc_2059_;
goto v_reusejp_2054_;
}
v_reusejp_2054_:
{
lean_object* v___x_2057_; 
if (v_isShared_2012_ == 0)
{
lean_ctor_set(v___x_2011_, 1, v___x_2055_);
lean_ctor_set(v___x_2011_, 0, v___x_2053_);
v___x_2057_ = v___x_2011_;
goto v_reusejp_2056_;
}
else
{
lean_object* v_reuseFailAlloc_2058_; 
v_reuseFailAlloc_2058_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2058_, 0, v___x_2053_);
lean_ctor_set(v_reuseFailAlloc_2058_, 1, v___x_2055_);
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
lean_object* v___x_2061_; 
lean_dec_ref(v_env_2006_);
if (v_isShared_2017_ == 0)
{
v___x_2061_ = v___x_2016_;
goto v_reusejp_2060_;
}
else
{
lean_object* v_reuseFailAlloc_2065_; 
v_reuseFailAlloc_2065_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2065_, 0, v_fst_2013_);
lean_ctor_set(v_reuseFailAlloc_2065_, 1, v_snd_2014_);
v___x_2061_ = v_reuseFailAlloc_2065_;
goto v_reusejp_2060_;
}
v_reusejp_2060_:
{
lean_object* v___x_2063_; 
if (v_isShared_2012_ == 0)
{
lean_ctor_set(v___x_2011_, 1, v___x_2061_);
lean_ctor_set(v___x_2011_, 0, v___x_2018_);
v___x_2063_ = v___x_2011_;
goto v_reusejp_2062_;
}
else
{
lean_object* v_reuseFailAlloc_2064_; 
v_reuseFailAlloc_2064_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2064_, 0, v___x_2018_);
lean_ctor_set(v_reuseFailAlloc_2064_, 1, v___x_2061_);
v___x_2063_ = v_reuseFailAlloc_2064_;
goto v_reusejp_2062_;
}
v_reusejp_2062_:
{
return v___x_2063_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg___boxed(lean_object* v_specs_2069_, lean_object* v_env_2070_, lean_object* v_modules_2071_, lean_object* v_a_2072_){
_start:
{
lean_object* v_res_2073_; 
v_res_2073_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg(v_specs_2069_, v_env_2070_, v_modules_2071_, v_a_2072_);
lean_dec(v_modules_2071_);
lean_dec(v_specs_2069_);
return v_res_2073_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec(lean_object* v_env_2074_, lean_object* v_modules_2075_, lean_object* v_specs_2076_, lean_object* v_model_2077_){
_start:
{
lean_object* v___x_2078_; lean_object* v_todo_2079_; lean_object* v_seen_2080_; lean_object* v___x_2081_; lean_object* v___x_2082_; lean_object* v___x_2083_; lean_object* v___x_2084_; lean_object* v_fst_2085_; 
v___x_2078_ = lean_box(0);
v_todo_2079_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_todo_2079_, 0, v_model_2077_);
lean_ctor_set(v_todo_2079_, 1, v___x_2078_);
v_seen_2080_ = lean_box(1);
v___x_2081_ = lean_box(0);
v___x_2082_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2082_, 0, v_todo_2079_);
lean_ctor_set(v___x_2082_, 1, v_seen_2080_);
v___x_2083_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2083_, 0, v___x_2081_);
lean_ctor_set(v___x_2083_, 1, v___x_2082_);
v___x_2084_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg(v_specs_2076_, v_env_2074_, v_modules_2075_, v___x_2083_);
v_fst_2085_ = lean_ctor_get(v___x_2084_, 0);
lean_inc(v_fst_2085_);
lean_dec_ref(v___x_2084_);
if (lean_obj_tag(v_fst_2085_) == 0)
{
uint8_t v___x_2086_; 
v___x_2086_ = 0;
return v___x_2086_;
}
else
{
lean_object* v_val_2087_; uint8_t v___x_2088_; 
v_val_2087_ = lean_ctor_get(v_fst_2085_, 0);
lean_inc(v_val_2087_);
lean_dec_ref_known(v_fst_2085_, 1);
v___x_2088_ = lean_unbox(v_val_2087_);
lean_dec(v_val_2087_);
return v___x_2088_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec___boxed(lean_object* v_env_2089_, lean_object* v_modules_2090_, lean_object* v_specs_2091_, lean_object* v_model_2092_){
_start:
{
uint8_t v_res_2093_; lean_object* v_r_2094_; 
v_res_2093_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec(v_env_2089_, v_modules_2090_, v_specs_2091_, v_model_2092_);
lean_dec(v_specs_2091_);
lean_dec(v_modules_2090_);
v_r_2094_ = lean_box(v_res_2093_);
return v_r_2094_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0(lean_object* v_specs_2095_, lean_object* v_env_2096_, lean_object* v_modules_2097_, lean_object* v_inst_2098_, lean_object* v_a_2099_){
_start:
{
lean_object* v___x_2100_; 
v___x_2100_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___redArg(v_specs_2095_, v_env_2096_, v_modules_2097_, v_a_2099_);
return v___x_2100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0___boxed(lean_object* v_specs_2101_, lean_object* v_env_2102_, lean_object* v_modules_2103_, lean_object* v_inst_2104_, lean_object* v_a_2105_){
_start:
{
lean_object* v_res_2106_; 
v_res_2106_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00__private_Leanfran_Check_0__Leanfran_Check_runsSpec_spec__0(v_specs_2101_, v_env_2102_, v_modules_2103_, v_inst_2104_, v_a_2105_);
lean_dec(v_modules_2103_);
lean_dec(v_specs_2101_);
return v_res_2106_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(lean_object* v_env_2107_, lean_object* v_init_2108_, lean_object* v_x_2109_){
_start:
{
if (lean_obj_tag(v_x_2109_) == 0)
{
lean_object* v_k_2110_; lean_object* v_l_2111_; lean_object* v_r_2112_; lean_object* v___x_2113_; lean_object* v___x_2114_; 
v_k_2110_ = lean_ctor_get(v_x_2109_, 1);
v_l_2111_ = lean_ctor_get(v_x_2109_, 3);
v_r_2112_ = lean_ctor_get(v_x_2109_, 4);
v___x_2113_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(v_env_2107_, v_init_2108_, v_l_2111_);
v___x_2114_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_2107_, v_k_2110_);
if (lean_obj_tag(v___x_2114_) == 0)
{
v_init_2108_ = v___x_2113_;
v_x_2109_ = v_r_2112_;
goto _start;
}
else
{
lean_object* v_val_2116_; lean_object* v___x_2117_; 
v_val_2116_ = lean_ctor_get(v___x_2114_, 0);
lean_inc(v_val_2116_);
lean_dec_ref_known(v___x_2114_, 1);
v___x_2117_ = l_Lean_NameSet_insert(v___x_2113_, v_val_2116_);
v_init_2108_ = v___x_2117_;
v_x_2109_ = v_r_2112_;
goto _start;
}
}
else
{
return v_init_2108_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1___boxed(lean_object* v_env_2119_, lean_object* v_init_2120_, lean_object* v_x_2121_){
_start:
{
lean_object* v_res_2122_; 
v_res_2122_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(v_env_2119_, v_init_2120_, v_x_2121_);
lean_dec(v_x_2121_);
lean_dec_ref(v_env_2119_);
return v_res_2122_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5(lean_object* v_as_2123_, size_t v_i_2124_, size_t v_stop_2125_, lean_object* v_b_2126_){
_start:
{
lean_object* v___y_2128_; uint8_t v___x_2132_; 
v___x_2132_ = lean_usize_dec_eq(v_i_2124_, v_stop_2125_);
if (v___x_2132_ == 0)
{
lean_object* v___x_2133_; lean_object* v_specs_2134_; lean_object* v___x_2135_; lean_object* v___x_2136_; uint8_t v___x_2137_; 
v___x_2133_ = lean_array_uget_borrowed(v_as_2123_, v_i_2124_);
v_specs_2134_ = lean_ctor_get(v___x_2133_, 2);
v___x_2135_ = lean_unsigned_to_nat(0u);
v___x_2136_ = lean_array_get_size(v_specs_2134_);
v___x_2137_ = lean_nat_dec_lt(v___x_2135_, v___x_2136_);
if (v___x_2137_ == 0)
{
v___y_2128_ = v_b_2126_;
goto v___jp_2127_;
}
else
{
uint8_t v___x_2138_; 
v___x_2138_ = lean_nat_dec_le(v___x_2136_, v___x_2136_);
if (v___x_2138_ == 0)
{
if (v___x_2137_ == 0)
{
v___y_2128_ = v_b_2126_;
goto v___jp_2127_;
}
else
{
size_t v___x_2139_; size_t v___x_2140_; lean_object* v___x_2141_; 
v___x_2139_ = ((size_t)0ULL);
v___x_2140_ = lean_usize_of_nat(v___x_2136_);
v___x_2141_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v_specs_2134_, v___x_2139_, v___x_2140_, v_b_2126_);
v___y_2128_ = v___x_2141_;
goto v___jp_2127_;
}
}
else
{
size_t v___x_2142_; size_t v___x_2143_; lean_object* v___x_2144_; 
v___x_2142_ = ((size_t)0ULL);
v___x_2143_ = lean_usize_of_nat(v___x_2136_);
v___x_2144_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v_specs_2134_, v___x_2142_, v___x_2143_, v_b_2126_);
v___y_2128_ = v___x_2144_;
goto v___jp_2127_;
}
}
}
else
{
return v_b_2126_;
}
v___jp_2127_:
{
size_t v___x_2129_; size_t v___x_2130_; 
v___x_2129_ = ((size_t)1ULL);
v___x_2130_ = lean_usize_add(v_i_2124_, v___x_2129_);
v_i_2124_ = v___x_2130_;
v_b_2126_ = v___y_2128_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5___boxed(lean_object* v_as_2145_, lean_object* v_i_2146_, lean_object* v_stop_2147_, lean_object* v_b_2148_){
_start:
{
size_t v_i_boxed_2149_; size_t v_stop_boxed_2150_; lean_object* v_res_2151_; 
v_i_boxed_2149_ = lean_unbox_usize(v_i_2146_);
lean_dec(v_i_2146_);
v_stop_boxed_2150_ = lean_unbox_usize(v_stop_2147_);
lean_dec(v_stop_2147_);
v_res_2151_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5(v_as_2145_, v_i_boxed_2149_, v_stop_boxed_2150_, v_b_2148_);
lean_dec_ref(v_as_2145_);
return v_res_2151_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4(lean_object* v_env_2152_, lean_object* v_as_2153_, size_t v_i_2154_, size_t v_stop_2155_, lean_object* v_b_2156_){
_start:
{
lean_object* v___y_2158_; uint8_t v___x_2162_; 
v___x_2162_ = lean_usize_dec_eq(v_i_2154_, v_stop_2155_);
if (v___x_2162_ == 0)
{
lean_object* v___x_2163_; lean_object* v___x_2164_; 
v___x_2163_ = lean_array_uget_borrowed(v_as_2153_, v_i_2154_);
v___x_2164_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleOf(v_env_2152_, v___x_2163_);
if (lean_obj_tag(v___x_2164_) == 0)
{
v___y_2158_ = v_b_2156_;
goto v___jp_2157_;
}
else
{
lean_object* v_val_2165_; lean_object* v___x_2166_; lean_object* v___x_2167_; 
v_val_2165_ = lean_ctor_get(v___x_2164_, 0);
lean_inc(v_val_2165_);
lean_dec_ref_known(v___x_2164_, 1);
lean_inc(v___x_2163_);
v___x_2166_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2166_, 0, v___x_2163_);
lean_ctor_set(v___x_2166_, 1, v_val_2165_);
v___x_2167_ = lean_array_push(v_b_2156_, v___x_2166_);
v___y_2158_ = v___x_2167_;
goto v___jp_2157_;
}
}
else
{
return v_b_2156_;
}
v___jp_2157_:
{
size_t v___x_2159_; size_t v___x_2160_; 
v___x_2159_ = ((size_t)1ULL);
v___x_2160_ = lean_usize_add(v_i_2154_, v___x_2159_);
v_i_2154_ = v___x_2160_;
v_b_2156_ = v___y_2158_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4___boxed(lean_object* v_env_2168_, lean_object* v_as_2169_, lean_object* v_i_2170_, lean_object* v_stop_2171_, lean_object* v_b_2172_){
_start:
{
size_t v_i_boxed_2173_; size_t v_stop_boxed_2174_; lean_object* v_res_2175_; 
v_i_boxed_2173_ = lean_unbox_usize(v_i_2170_);
lean_dec(v_i_2170_);
v_stop_boxed_2174_ = lean_unbox_usize(v_stop_2171_);
lean_dec(v_stop_2171_);
v_res_2175_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4(v_env_2168_, v_as_2169_, v_i_boxed_2173_, v_stop_boxed_2174_, v_b_2172_);
lean_dec_ref(v_as_2169_);
lean_dec_ref(v_env_2168_);
return v_res_2175_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3(lean_object* v_env_2176_, lean_object* v_as_2177_, lean_object* v_start_2178_, lean_object* v_stop_2179_){
_start:
{
lean_object* v___x_2180_; uint8_t v___x_2181_; 
v___x_2180_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0));
v___x_2181_ = lean_nat_dec_lt(v_start_2178_, v_stop_2179_);
if (v___x_2181_ == 0)
{
return v___x_2180_;
}
else
{
lean_object* v___x_2182_; uint8_t v___x_2183_; 
v___x_2182_ = lean_array_get_size(v_as_2177_);
v___x_2183_ = lean_nat_dec_le(v_stop_2179_, v___x_2182_);
if (v___x_2183_ == 0)
{
uint8_t v___x_2184_; 
v___x_2184_ = lean_nat_dec_lt(v_start_2178_, v___x_2182_);
if (v___x_2184_ == 0)
{
return v___x_2180_;
}
else
{
size_t v___x_2185_; size_t v___x_2186_; lean_object* v___x_2187_; 
v___x_2185_ = lean_usize_of_nat(v_start_2178_);
v___x_2186_ = lean_usize_of_nat(v___x_2182_);
v___x_2187_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4(v_env_2176_, v_as_2177_, v___x_2185_, v___x_2186_, v___x_2180_);
return v___x_2187_;
}
}
else
{
size_t v___x_2188_; size_t v___x_2189_; lean_object* v___x_2190_; 
v___x_2188_ = lean_usize_of_nat(v_start_2178_);
v___x_2189_ = lean_usize_of_nat(v_stop_2179_);
v___x_2190_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3_spec__4(v_env_2176_, v_as_2177_, v___x_2188_, v___x_2189_, v___x_2180_);
return v___x_2190_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3___boxed(lean_object* v_env_2191_, lean_object* v_as_2192_, lean_object* v_start_2193_, lean_object* v_stop_2194_){
_start:
{
lean_object* v_res_2195_; 
v_res_2195_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3(v_env_2191_, v_as_2192_, v_start_2193_, v_stop_2194_);
lean_dec(v_stop_2194_);
lean_dec(v_start_2193_);
lean_dec_ref(v_as_2192_);
lean_dec_ref(v_env_2191_);
return v_res_2195_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4(lean_object* v_env_2196_, lean_object* v___x_2197_, lean_object* v___y_2198_, size_t v_sz_2199_, size_t v_i_2200_, lean_object* v_bs_2201_){
_start:
{
uint8_t v___x_2202_; 
v___x_2202_ = lean_usize_dec_lt(v_i_2200_, v_sz_2199_);
if (v___x_2202_ == 0)
{
lean_dec_ref(v_env_2196_);
return v_bs_2201_;
}
else
{
lean_object* v_v_2203_; lean_object* v_model_2204_; lean_object* v_specs_2205_; lean_object* v___x_2206_; lean_object* v_bs_x27_2207_; lean_object* v___y_2209_; lean_object* v___x_2216_; uint8_t v___x_2217_; 
v_v_2203_ = lean_array_uget_borrowed(v_bs_2201_, v_i_2200_);
v_model_2204_ = lean_ctor_get(v_v_2203_, 0);
lean_inc(v_model_2204_);
v_specs_2205_ = lean_ctor_get(v_v_2203_, 2);
lean_inc_ref(v_specs_2205_);
v___x_2206_ = lean_unsigned_to_nat(0u);
v_bs_x27_2207_ = lean_array_uset(v_bs_2201_, v_i_2200_, v___x_2206_);
v___x_2216_ = lean_array_get_size(v_specs_2205_);
v___x_2217_ = lean_nat_dec_eq(v___x_2216_, v___x_2206_);
if (v___x_2217_ == 0)
{
uint8_t v___x_2218_; 
lean_inc(v_model_2204_);
lean_inc_ref(v_env_2196_);
v___x_2218_ = l_Lean_Environment_contains(v_env_2196_, v_model_2204_, v___x_2202_);
if (v___x_2218_ == 0)
{
lean_dec_ref(v_specs_2205_);
lean_dec(v_model_2204_);
goto v___jp_2214_;
}
else
{
uint8_t v___x_2219_; 
lean_inc_ref(v_env_2196_);
v___x_2219_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_runsSpec(v_env_2196_, v___x_2197_, v___y_2198_, v_model_2204_);
if (v___x_2219_ == 0)
{
lean_object* v___x_2220_; 
v___x_2220_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_replaceable_spec__3(v_env_2196_, v_specs_2205_, v___x_2206_, v___x_2216_);
lean_dec_ref(v_specs_2205_);
v___y_2209_ = v___x_2220_;
goto v___jp_2208_;
}
else
{
lean_dec_ref(v_specs_2205_);
goto v___jp_2214_;
}
}
}
else
{
lean_dec_ref(v_specs_2205_);
lean_dec(v_model_2204_);
goto v___jp_2214_;
}
v___jp_2208_:
{
size_t v___x_2210_; size_t v___x_2211_; lean_object* v___x_2212_; 
v___x_2210_ = ((size_t)1ULL);
v___x_2211_ = lean_usize_add(v_i_2200_, v___x_2210_);
v___x_2212_ = lean_array_uset(v_bs_x27_2207_, v_i_2200_, v___y_2209_);
v_i_2200_ = v___x_2211_;
v_bs_2201_ = v___x_2212_;
goto _start;
}
v___jp_2214_:
{
lean_object* v___x_2215_; 
v___x_2215_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0));
v___y_2209_ = v___x_2215_;
goto v___jp_2208_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4___boxed(lean_object* v_env_2221_, lean_object* v___x_2222_, lean_object* v___y_2223_, lean_object* v_sz_2224_, lean_object* v_i_2225_, lean_object* v_bs_2226_){
_start:
{
size_t v_sz_boxed_2227_; size_t v_i_boxed_2228_; lean_object* v_res_2229_; 
v_sz_boxed_2227_ = lean_unbox_usize(v_sz_2224_);
lean_dec(v_sz_2224_);
v_i_boxed_2228_ = lean_unbox_usize(v_i_2225_);
lean_dec(v_i_2225_);
v_res_2229_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4(v_env_2221_, v___x_2222_, v___y_2223_, v_sz_boxed_2227_, v_i_boxed_2228_, v_bs_2226_);
lean_dec(v___y_2223_);
lean_dec(v___x_2222_);
return v_res_2229_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0(lean_object* v___y_2230_, lean_object* v_as_2231_, size_t v_i_2232_, size_t v_stop_2233_){
_start:
{
uint8_t v___x_2234_; 
v___x_2234_ = lean_usize_dec_eq(v_i_2232_, v_stop_2233_);
if (v___x_2234_ == 0)
{
lean_object* v___x_2235_; lean_object* v_module_2236_; uint8_t v___x_2237_; 
v___x_2235_ = lean_array_uget_borrowed(v_as_2231_, v_i_2232_);
v_module_2236_ = lean_ctor_get(v___x_2235_, 0);
v___x_2237_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_module_2236_, v___y_2230_);
if (v___x_2237_ == 0)
{
size_t v___x_2238_; size_t v___x_2239_; 
v___x_2238_ = ((size_t)1ULL);
v___x_2239_ = lean_usize_add(v_i_2232_, v___x_2238_);
v_i_2232_ = v___x_2239_;
goto _start;
}
else
{
return v___x_2237_;
}
}
else
{
uint8_t v___x_2241_; 
v___x_2241_ = 0;
return v___x_2241_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0___boxed(lean_object* v___y_2242_, lean_object* v_as_2243_, lean_object* v_i_2244_, lean_object* v_stop_2245_){
_start:
{
size_t v_i_boxed_2246_; size_t v_stop_boxed_2247_; uint8_t v_res_2248_; lean_object* v_r_2249_; 
v_i_boxed_2246_ = lean_unbox_usize(v_i_2244_);
lean_dec(v_i_2244_);
v_stop_boxed_2247_ = lean_unbox_usize(v_stop_2245_);
lean_dec(v_stop_2245_);
v_res_2248_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0(v___y_2242_, v_as_2243_, v_i_boxed_2246_, v_stop_boxed_2247_);
lean_dec_ref(v_as_2243_);
lean_dec(v___y_2242_);
v_r_2249_ = lean_box(v_res_2248_);
return v_r_2249_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2(lean_object* v_as_2250_, size_t v_sz_2251_, size_t v_i_2252_, lean_object* v_b_2253_){
_start:
{
lean_object* v_a_2255_; uint8_t v___x_2259_; 
v___x_2259_ = lean_usize_dec_lt(v_i_2252_, v_sz_2251_);
if (v___x_2259_ == 0)
{
return v_b_2253_;
}
else
{
lean_object* v_a_2260_; lean_object* v_snd_2261_; lean_object* v_fst_2262_; lean_object* v_imports_2263_; lean_object* v___x_2264_; lean_object* v___x_2265_; uint8_t v___x_2266_; 
v_a_2260_ = lean_array_uget_borrowed(v_as_2250_, v_i_2252_);
v_snd_2261_ = lean_ctor_get(v_a_2260_, 1);
v_fst_2262_ = lean_ctor_get(v_a_2260_, 0);
v_imports_2263_ = lean_ctor_get(v_snd_2261_, 0);
v___x_2264_ = lean_unsigned_to_nat(0u);
v___x_2265_ = lean_array_get_size(v_imports_2263_);
v___x_2266_ = lean_nat_dec_lt(v___x_2264_, v___x_2265_);
if (v___x_2266_ == 0)
{
v_a_2255_ = v_b_2253_;
goto v___jp_2254_;
}
else
{
if (v___x_2266_ == 0)
{
v_a_2255_ = v_b_2253_;
goto v___jp_2254_;
}
else
{
size_t v___x_2267_; size_t v___x_2268_; uint8_t v___x_2269_; 
v___x_2267_ = ((size_t)0ULL);
v___x_2268_ = lean_usize_of_nat(v___x_2265_);
v___x_2269_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_replaceable_spec__0(v_b_2253_, v_imports_2263_, v___x_2267_, v___x_2268_);
if (v___x_2269_ == 0)
{
v_a_2255_ = v_b_2253_;
goto v___jp_2254_;
}
else
{
lean_object* v___x_2270_; 
lean_inc(v_fst_2262_);
v___x_2270_ = l_Lean_NameSet_insert(v_b_2253_, v_fst_2262_);
v_a_2255_ = v___x_2270_;
goto v___jp_2254_;
}
}
}
}
v___jp_2254_:
{
size_t v___x_2256_; size_t v___x_2257_; 
v___x_2256_ = ((size_t)1ULL);
v___x_2257_ = lean_usize_add(v_i_2252_, v___x_2256_);
v_i_2252_ = v___x_2257_;
v_b_2253_ = v_a_2255_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2___boxed(lean_object* v_as_2271_, lean_object* v_sz_2272_, lean_object* v_i_2273_, lean_object* v_b_2274_){
_start:
{
size_t v_sz_boxed_2275_; size_t v_i_boxed_2276_; lean_object* v_res_2277_; 
v_sz_boxed_2275_ = lean_unbox_usize(v_sz_2272_);
lean_dec(v_sz_2272_);
v_i_boxed_2276_ = lean_unbox_usize(v_i_2273_);
lean_dec(v_i_2273_);
v_res_2277_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2(v_as_2271_, v_sz_boxed_2275_, v_i_boxed_2276_, v_b_2274_);
lean_dec_ref(v_as_2271_);
return v_res_2277_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_replaceable(lean_object* v_env_2278_, lean_object* v_refs_2279_){
_start:
{
lean_object* v___x_2280_; lean_object* v___y_2282_; lean_object* v___x_2293_; lean_object* v___x_2294_; uint8_t v___x_2295_; 
v___x_2280_ = lean_box(1);
v___x_2293_ = lean_unsigned_to_nat(0u);
v___x_2294_ = lean_array_get_size(v_refs_2279_);
v___x_2295_ = lean_nat_dec_lt(v___x_2293_, v___x_2294_);
if (v___x_2295_ == 0)
{
v___y_2282_ = v___x_2280_;
goto v___jp_2281_;
}
else
{
uint8_t v___x_2296_; 
v___x_2296_ = lean_nat_dec_le(v___x_2294_, v___x_2294_);
if (v___x_2296_ == 0)
{
if (v___x_2295_ == 0)
{
v___y_2282_ = v___x_2280_;
goto v___jp_2281_;
}
else
{
size_t v___x_2297_; size_t v___x_2298_; lean_object* v___x_2299_; 
v___x_2297_ = ((size_t)0ULL);
v___x_2298_ = lean_usize_of_nat(v___x_2294_);
v___x_2299_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5(v_refs_2279_, v___x_2297_, v___x_2298_, v___x_2280_);
v___y_2282_ = v___x_2299_;
goto v___jp_2281_;
}
}
else
{
size_t v___x_2300_; size_t v___x_2301_; lean_object* v___x_2302_; 
v___x_2300_ = ((size_t)0ULL);
v___x_2301_ = lean_usize_of_nat(v___x_2294_);
v___x_2302_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_replaceable_spec__5(v_refs_2279_, v___x_2300_, v___x_2301_, v___x_2280_);
v___y_2282_ = v___x_2302_;
goto v___jp_2281_;
}
}
v___jp_2281_:
{
lean_object* v___x_2283_; lean_object* v_moduleData_2284_; lean_object* v_modules_2285_; lean_object* v___x_2286_; lean_object* v___x_2287_; size_t v_sz_2288_; size_t v___x_2289_; lean_object* v___x_2290_; size_t v_sz_2291_; lean_object* v___x_2292_; 
v___x_2283_ = l_Lean_Environment_header(v_env_2278_);
v_moduleData_2284_ = lean_ctor_get(v___x_2283_, 6);
lean_inc_ref(v_moduleData_2284_);
v_modules_2285_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(v_env_2278_, v___x_2280_, v___y_2282_);
v___x_2286_ = l_Lean_EnvironmentHeader_moduleNames(v___x_2283_);
v___x_2287_ = l_Array_zip___redArg(v___x_2286_, v_moduleData_2284_);
lean_dec_ref(v_moduleData_2284_);
lean_dec_ref(v___x_2286_);
v_sz_2288_ = lean_array_size(v___x_2287_);
v___x_2289_ = ((size_t)0ULL);
v___x_2290_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_replaceable_spec__2(v___x_2287_, v_sz_2288_, v___x_2289_, v_modules_2285_);
lean_dec_ref(v___x_2287_);
v_sz_2291_ = lean_array_size(v_refs_2279_);
v___x_2292_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_replaceable_spec__4(v_env_2278_, v___x_2290_, v___y_2282_, v_sz_2291_, v___x_2289_, v_refs_2279_);
lean_dec(v___y_2282_);
lean_dec(v___x_2290_);
return v___x_2292_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1(lean_object* v_env_2303_, lean_object* v_init_2304_, lean_object* v_t_2305_){
_start:
{
lean_object* v___x_2306_; 
v___x_2306_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldlM___at___00Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1_spec__1(v_env_2303_, v_init_2304_, v_t_2305_);
return v___x_2306_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1___boxed(lean_object* v_env_2307_, lean_object* v_init_2308_, lean_object* v_t_2309_){
_start:
{
lean_object* v_res_2310_; 
v_res_2310_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldl___at___00Leanfran_Check_replaceable_spec__1(v_env_2307_, v_init_2308_, v_t_2309_);
lean_dec(v_t_2309_);
lean_dec_ref(v_env_2307_);
return v_res_2310_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(lean_object* v_a_2311_, lean_object* v_b_2312_, lean_object* v_a_2313_, lean_object* v_a_2314_, lean_object* v_a_2315_, lean_object* v_a_2316_){
_start:
{
lean_object* v___y_2319_; lean_object* v___x_2336_; uint8_t v_transparency_2337_; uint8_t v___x_2338_; uint8_t v___x_2339_; 
v___x_2336_ = l_Lean_Meta_Context_config(v_a_2313_);
v_transparency_2337_ = lean_ctor_get_uint8(v___x_2336_, 9);
lean_dec_ref(v___x_2336_);
v___x_2338_ = 2;
v___x_2339_ = l_Lean_Meta_instBEqTransparencyMode_beq(v_transparency_2337_, v___x_2338_);
if (v___x_2339_ == 0)
{
lean_object* v_keyedConfig_2340_; uint8_t v_trackZetaDelta_2341_; lean_object* v_zetaDeltaSet_2342_; lean_object* v_lctx_2343_; lean_object* v_localInstances_2344_; lean_object* v_defEqCtx_x3f_2345_; lean_object* v_synthPendingDepth_2346_; lean_object* v_customCanUnfoldPredicate_x3f_2347_; uint8_t v_univApprox_2348_; uint8_t v_inTypeClassResolution_2349_; uint8_t v_cacheInferType_2350_; lean_object* v___x_2351_; lean_object* v___x_2352_; lean_object* v___x_2353_; 
v_keyedConfig_2340_ = lean_ctor_get(v_a_2313_, 0);
v_trackZetaDelta_2341_ = lean_ctor_get_uint8(v_a_2313_, sizeof(void*)*7);
v_zetaDeltaSet_2342_ = lean_ctor_get(v_a_2313_, 1);
v_lctx_2343_ = lean_ctor_get(v_a_2313_, 2);
v_localInstances_2344_ = lean_ctor_get(v_a_2313_, 3);
v_defEqCtx_x3f_2345_ = lean_ctor_get(v_a_2313_, 4);
v_synthPendingDepth_2346_ = lean_ctor_get(v_a_2313_, 5);
v_customCanUnfoldPredicate_x3f_2347_ = lean_ctor_get(v_a_2313_, 6);
v_univApprox_2348_ = lean_ctor_get_uint8(v_a_2313_, sizeof(void*)*7 + 1);
v_inTypeClassResolution_2349_ = lean_ctor_get_uint8(v_a_2313_, sizeof(void*)*7 + 2);
v_cacheInferType_2350_ = lean_ctor_get_uint8(v_a_2313_, sizeof(void*)*7 + 3);
lean_inc_ref(v_keyedConfig_2340_);
v___x_2351_ = l_Lean_Meta_ConfigWithKey_setTransparency(v___x_2338_, v_keyedConfig_2340_);
lean_inc(v_customCanUnfoldPredicate_x3f_2347_);
lean_inc(v_synthPendingDepth_2346_);
lean_inc(v_defEqCtx_x3f_2345_);
lean_inc_ref(v_localInstances_2344_);
lean_inc_ref(v_lctx_2343_);
lean_inc(v_zetaDeltaSet_2342_);
v___x_2352_ = lean_alloc_ctor(0, 7, 4);
lean_ctor_set(v___x_2352_, 0, v___x_2351_);
lean_ctor_set(v___x_2352_, 1, v_zetaDeltaSet_2342_);
lean_ctor_set(v___x_2352_, 2, v_lctx_2343_);
lean_ctor_set(v___x_2352_, 3, v_localInstances_2344_);
lean_ctor_set(v___x_2352_, 4, v_defEqCtx_x3f_2345_);
lean_ctor_set(v___x_2352_, 5, v_synthPendingDepth_2346_);
lean_ctor_set(v___x_2352_, 6, v_customCanUnfoldPredicate_x3f_2347_);
lean_ctor_set_uint8(v___x_2352_, sizeof(void*)*7, v_trackZetaDelta_2341_);
lean_ctor_set_uint8(v___x_2352_, sizeof(void*)*7 + 1, v_univApprox_2348_);
lean_ctor_set_uint8(v___x_2352_, sizeof(void*)*7 + 2, v_inTypeClassResolution_2349_);
lean_ctor_set_uint8(v___x_2352_, sizeof(void*)*7 + 3, v_cacheInferType_2350_);
v___x_2353_ = l_Lean_Meta_isExprDefEq(v_a_2311_, v_b_2312_, v___x_2352_, v_a_2314_, v_a_2315_, v_a_2316_);
lean_dec_ref_known(v___x_2352_, 7);
v___y_2319_ = v___x_2353_;
goto v___jp_2318_;
}
else
{
lean_object* v___x_2354_; 
v___x_2354_ = l_Lean_Meta_isExprDefEq(v_a_2311_, v_b_2312_, v_a_2313_, v_a_2314_, v_a_2315_, v_a_2316_);
v___y_2319_ = v___x_2354_;
goto v___jp_2318_;
}
v___jp_2318_:
{
if (lean_obj_tag(v___y_2319_) == 0)
{
lean_object* v_a_2320_; lean_object* v___x_2322_; uint8_t v_isShared_2323_; uint8_t v_isSharedCheck_2327_; 
v_a_2320_ = lean_ctor_get(v___y_2319_, 0);
v_isSharedCheck_2327_ = !lean_is_exclusive(v___y_2319_);
if (v_isSharedCheck_2327_ == 0)
{
v___x_2322_ = v___y_2319_;
v_isShared_2323_ = v_isSharedCheck_2327_;
goto v_resetjp_2321_;
}
else
{
lean_inc(v_a_2320_);
lean_dec(v___y_2319_);
v___x_2322_ = lean_box(0);
v_isShared_2323_ = v_isSharedCheck_2327_;
goto v_resetjp_2321_;
}
v_resetjp_2321_:
{
lean_object* v___x_2325_; 
if (v_isShared_2323_ == 0)
{
v___x_2325_ = v___x_2322_;
goto v_reusejp_2324_;
}
else
{
lean_object* v_reuseFailAlloc_2326_; 
v_reuseFailAlloc_2326_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2326_, 0, v_a_2320_);
v___x_2325_ = v_reuseFailAlloc_2326_;
goto v_reusejp_2324_;
}
v_reusejp_2324_:
{
return v___x_2325_;
}
}
}
else
{
lean_object* v_a_2328_; lean_object* v___x_2330_; uint8_t v_isShared_2331_; uint8_t v_isSharedCheck_2335_; 
v_a_2328_ = lean_ctor_get(v___y_2319_, 0);
v_isSharedCheck_2335_ = !lean_is_exclusive(v___y_2319_);
if (v_isSharedCheck_2335_ == 0)
{
v___x_2330_ = v___y_2319_;
v_isShared_2331_ = v_isSharedCheck_2335_;
goto v_resetjp_2329_;
}
else
{
lean_inc(v_a_2328_);
lean_dec(v___y_2319_);
v___x_2330_ = lean_box(0);
v_isShared_2331_ = v_isSharedCheck_2335_;
goto v_resetjp_2329_;
}
v_resetjp_2329_:
{
lean_object* v___x_2333_; 
if (v_isShared_2331_ == 0)
{
v___x_2333_ = v___x_2330_;
goto v_reusejp_2332_;
}
else
{
lean_object* v_reuseFailAlloc_2334_; 
v_reuseFailAlloc_2334_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2334_, 0, v_a_2328_);
v___x_2333_ = v_reuseFailAlloc_2334_;
goto v_reusejp_2332_;
}
v_reusejp_2332_:
{
return v___x_2333_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType___boxed(lean_object* v_a_2355_, lean_object* v_b_2356_, lean_object* v_a_2357_, lean_object* v_a_2358_, lean_object* v_a_2359_, lean_object* v_a_2360_, lean_object* v_a_2361_){
_start:
{
lean_object* v_res_2362_; 
v_res_2362_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(v_a_2355_, v_b_2356_, v_a_2357_, v_a_2358_, v_a_2359_, v_a_2360_);
lean_dec(v_a_2360_);
lean_dec_ref(v_a_2359_);
lean_dec(v_a_2358_);
lean_dec_ref(v_a_2357_);
return v_res_2362_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1(void){
_start:
{
lean_object* v___x_2364_; lean_object* v___x_2365_; 
v___x_2364_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__0));
v___x_2365_ = l_Lean_stringToMessageData(v___x_2364_);
return v___x_2365_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0(lean_object* v_as_2366_, size_t v_sz_2367_, size_t v_i_2368_, lean_object* v_b_2369_, lean_object* v___y_2370_, lean_object* v___y_2371_, lean_object* v___y_2372_, lean_object* v___y_2373_){
_start:
{
lean_object* v_a_2376_; uint8_t v___x_2380_; 
v___x_2380_ = lean_usize_dec_lt(v_i_2368_, v_sz_2367_);
if (v___x_2380_ == 0)
{
lean_object* v___x_2381_; 
v___x_2381_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2381_, 0, v_b_2369_);
return v___x_2381_;
}
else
{
lean_object* v_fst_2382_; lean_object* v_snd_2383_; lean_object* v___x_2385_; uint8_t v_isShared_2386_; uint8_t v_isSharedCheck_2418_; 
v_fst_2382_ = lean_ctor_get(v_b_2369_, 0);
v_snd_2383_ = lean_ctor_get(v_b_2369_, 1);
v_isSharedCheck_2418_ = !lean_is_exclusive(v_b_2369_);
if (v_isSharedCheck_2418_ == 0)
{
v___x_2385_ = v_b_2369_;
v_isShared_2386_ = v_isSharedCheck_2418_;
goto v_resetjp_2384_;
}
else
{
lean_inc(v_snd_2383_);
lean_inc(v_fst_2382_);
lean_dec(v_b_2369_);
v___x_2385_ = lean_box(0);
v_isShared_2386_ = v_isSharedCheck_2418_;
goto v_resetjp_2384_;
}
v_resetjp_2384_:
{
lean_object* v_a_2387_; lean_object* v___x_2388_; 
v_a_2387_ = lean_array_uget_borrowed(v_as_2366_, v_i_2368_);
lean_inc(v___y_2373_);
lean_inc_ref(v___y_2372_);
lean_inc(v___y_2371_);
lean_inc_ref(v___y_2370_);
lean_inc(v_fst_2382_);
v___x_2388_ = lean_whnf(v_fst_2382_, v___y_2370_, v___y_2371_, v___y_2372_, v___y_2373_);
if (lean_obj_tag(v___x_2388_) == 0)
{
lean_object* v_a_2389_; 
v_a_2389_ = lean_ctor_get(v___x_2388_, 0);
lean_inc(v_a_2389_);
lean_dec_ref_known(v___x_2388_, 1);
if (lean_obj_tag(v_a_2389_) == 7)
{
lean_object* v_binderType_2390_; lean_object* v_body_2391_; lean_object* v___x_2392_; lean_object* v___x_2393_; lean_object* v___x_2395_; 
lean_dec(v_fst_2382_);
v_binderType_2390_ = lean_ctor_get(v_a_2389_, 1);
lean_inc_ref(v_binderType_2390_);
v_body_2391_ = lean_ctor_get(v_a_2389_, 2);
lean_inc_ref(v_body_2391_);
lean_dec_ref_known(v_a_2389_, 3);
v___x_2392_ = lean_array_push(v_snd_2383_, v_binderType_2390_);
v___x_2393_ = lean_expr_instantiate1(v_body_2391_, v_a_2387_);
lean_dec_ref(v_body_2391_);
if (v_isShared_2386_ == 0)
{
lean_ctor_set(v___x_2385_, 1, v___x_2392_);
lean_ctor_set(v___x_2385_, 0, v___x_2393_);
v___x_2395_ = v___x_2385_;
goto v_reusejp_2394_;
}
else
{
lean_object* v_reuseFailAlloc_2396_; 
v_reuseFailAlloc_2396_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2396_, 0, v___x_2393_);
lean_ctor_set(v_reuseFailAlloc_2396_, 1, v___x_2392_);
v___x_2395_ = v_reuseFailAlloc_2396_;
goto v_reusejp_2394_;
}
v_reusejp_2394_:
{
v_a_2376_ = v___x_2395_;
goto v___jp_2375_;
}
}
else
{
lean_object* v___x_2397_; lean_object* v___x_2398_; 
lean_dec(v_a_2389_);
v___x_2397_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___closed__1);
v___x_2398_ = l_Lean_throwError___at___00Lean_Meta_getProdFields_spec__0___redArg(v___x_2397_, v___y_2370_, v___y_2371_, v___y_2372_, v___y_2373_);
if (lean_obj_tag(v___x_2398_) == 0)
{
lean_object* v___x_2400_; 
lean_dec_ref_known(v___x_2398_, 1);
if (v_isShared_2386_ == 0)
{
v___x_2400_ = v___x_2385_;
goto v_reusejp_2399_;
}
else
{
lean_object* v_reuseFailAlloc_2401_; 
v_reuseFailAlloc_2401_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2401_, 0, v_fst_2382_);
lean_ctor_set(v_reuseFailAlloc_2401_, 1, v_snd_2383_);
v___x_2400_ = v_reuseFailAlloc_2401_;
goto v_reusejp_2399_;
}
v_reusejp_2399_:
{
v_a_2376_ = v___x_2400_;
goto v___jp_2375_;
}
}
else
{
lean_object* v_a_2402_; lean_object* v___x_2404_; uint8_t v_isShared_2405_; uint8_t v_isSharedCheck_2409_; 
lean_del_object(v___x_2385_);
lean_dec(v_snd_2383_);
lean_dec(v_fst_2382_);
v_a_2402_ = lean_ctor_get(v___x_2398_, 0);
v_isSharedCheck_2409_ = !lean_is_exclusive(v___x_2398_);
if (v_isSharedCheck_2409_ == 0)
{
v___x_2404_ = v___x_2398_;
v_isShared_2405_ = v_isSharedCheck_2409_;
goto v_resetjp_2403_;
}
else
{
lean_inc(v_a_2402_);
lean_dec(v___x_2398_);
v___x_2404_ = lean_box(0);
v_isShared_2405_ = v_isSharedCheck_2409_;
goto v_resetjp_2403_;
}
v_resetjp_2403_:
{
lean_object* v___x_2407_; 
if (v_isShared_2405_ == 0)
{
v___x_2407_ = v___x_2404_;
goto v_reusejp_2406_;
}
else
{
lean_object* v_reuseFailAlloc_2408_; 
v_reuseFailAlloc_2408_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2408_, 0, v_a_2402_);
v___x_2407_ = v_reuseFailAlloc_2408_;
goto v_reusejp_2406_;
}
v_reusejp_2406_:
{
return v___x_2407_;
}
}
}
}
}
else
{
lean_object* v_a_2410_; lean_object* v___x_2412_; uint8_t v_isShared_2413_; uint8_t v_isSharedCheck_2417_; 
lean_del_object(v___x_2385_);
lean_dec(v_snd_2383_);
lean_dec(v_fst_2382_);
v_a_2410_ = lean_ctor_get(v___x_2388_, 0);
v_isSharedCheck_2417_ = !lean_is_exclusive(v___x_2388_);
if (v_isSharedCheck_2417_ == 0)
{
v___x_2412_ = v___x_2388_;
v_isShared_2413_ = v_isSharedCheck_2417_;
goto v_resetjp_2411_;
}
else
{
lean_inc(v_a_2410_);
lean_dec(v___x_2388_);
v___x_2412_ = lean_box(0);
v_isShared_2413_ = v_isSharedCheck_2417_;
goto v_resetjp_2411_;
}
v_resetjp_2411_:
{
lean_object* v___x_2415_; 
if (v_isShared_2413_ == 0)
{
v___x_2415_ = v___x_2412_;
goto v_reusejp_2414_;
}
else
{
lean_object* v_reuseFailAlloc_2416_; 
v_reuseFailAlloc_2416_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2416_, 0, v_a_2410_);
v___x_2415_ = v_reuseFailAlloc_2416_;
goto v_reusejp_2414_;
}
v_reusejp_2414_:
{
return v___x_2415_;
}
}
}
}
}
v___jp_2375_:
{
size_t v___x_2377_; size_t v___x_2378_; 
v___x_2377_ = ((size_t)1ULL);
v___x_2378_ = lean_usize_add(v_i_2368_, v___x_2377_);
v_i_2368_ = v___x_2378_;
v_b_2369_ = v_a_2376_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0___boxed(lean_object* v_as_2419_, lean_object* v_sz_2420_, lean_object* v_i_2421_, lean_object* v_b_2422_, lean_object* v___y_2423_, lean_object* v___y_2424_, lean_object* v___y_2425_, lean_object* v___y_2426_, lean_object* v___y_2427_){
_start:
{
size_t v_sz_boxed_2428_; size_t v_i_boxed_2429_; lean_object* v_res_2430_; 
v_sz_boxed_2428_ = lean_unbox_usize(v_sz_2420_);
lean_dec(v_sz_2420_);
v_i_boxed_2429_ = lean_unbox_usize(v_i_2421_);
lean_dec(v_i_2421_);
v_res_2430_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0(v_as_2419_, v_sz_boxed_2428_, v_i_boxed_2429_, v_b_2422_, v___y_2423_, v___y_2424_, v___y_2425_, v___y_2426_);
lean_dec(v___y_2426_);
lean_dec_ref(v___y_2425_);
lean_dec(v___y_2424_);
lean_dec_ref(v___y_2423_);
lean_dec_ref(v_as_2419_);
return v_res_2430_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains(lean_object* v_fn_2433_, lean_object* v_args_2434_, lean_object* v_a_2435_, lean_object* v_a_2436_, lean_object* v_a_2437_, lean_object* v_a_2438_){
_start:
{
lean_object* v___x_2440_; 
lean_inc(v_a_2438_);
lean_inc_ref(v_a_2437_);
lean_inc(v_a_2436_);
lean_inc_ref(v_a_2435_);
v___x_2440_ = lean_infer_type(v_fn_2433_, v_a_2435_, v_a_2436_, v_a_2437_, v_a_2438_);
if (lean_obj_tag(v___x_2440_) == 0)
{
lean_object* v_a_2441_; lean_object* v___x_2442_; lean_object* v___x_2443_; size_t v_sz_2444_; size_t v___x_2445_; lean_object* v___x_2446_; 
v_a_2441_ = lean_ctor_get(v___x_2440_, 0);
lean_inc(v_a_2441_);
lean_dec_ref_known(v___x_2440_, 1);
v___x_2442_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___closed__0));
v___x_2443_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_2443_, 0, v_a_2441_);
lean_ctor_set(v___x_2443_, 1, v___x_2442_);
v_sz_2444_ = lean_array_size(v_args_2434_);
v___x_2445_ = ((size_t)0ULL);
v___x_2446_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Leanfran_Check_0__Leanfran_Check_domains_spec__0(v_args_2434_, v_sz_2444_, v___x_2445_, v___x_2443_, v_a_2435_, v_a_2436_, v_a_2437_, v_a_2438_);
if (lean_obj_tag(v___x_2446_) == 0)
{
lean_object* v_a_2447_; lean_object* v___x_2449_; uint8_t v_isShared_2450_; uint8_t v_isSharedCheck_2455_; 
v_a_2447_ = lean_ctor_get(v___x_2446_, 0);
v_isSharedCheck_2455_ = !lean_is_exclusive(v___x_2446_);
if (v_isSharedCheck_2455_ == 0)
{
v___x_2449_ = v___x_2446_;
v_isShared_2450_ = v_isSharedCheck_2455_;
goto v_resetjp_2448_;
}
else
{
lean_inc(v_a_2447_);
lean_dec(v___x_2446_);
v___x_2449_ = lean_box(0);
v_isShared_2450_ = v_isSharedCheck_2455_;
goto v_resetjp_2448_;
}
v_resetjp_2448_:
{
lean_object* v_snd_2451_; lean_object* v___x_2453_; 
v_snd_2451_ = lean_ctor_get(v_a_2447_, 1);
lean_inc(v_snd_2451_);
lean_dec(v_a_2447_);
if (v_isShared_2450_ == 0)
{
lean_ctor_set(v___x_2449_, 0, v_snd_2451_);
v___x_2453_ = v___x_2449_;
goto v_reusejp_2452_;
}
else
{
lean_object* v_reuseFailAlloc_2454_; 
v_reuseFailAlloc_2454_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2454_, 0, v_snd_2451_);
v___x_2453_ = v_reuseFailAlloc_2454_;
goto v_reusejp_2452_;
}
v_reusejp_2452_:
{
return v___x_2453_;
}
}
}
else
{
lean_object* v_a_2456_; lean_object* v___x_2458_; uint8_t v_isShared_2459_; uint8_t v_isSharedCheck_2463_; 
v_a_2456_ = lean_ctor_get(v___x_2446_, 0);
v_isSharedCheck_2463_ = !lean_is_exclusive(v___x_2446_);
if (v_isSharedCheck_2463_ == 0)
{
v___x_2458_ = v___x_2446_;
v_isShared_2459_ = v_isSharedCheck_2463_;
goto v_resetjp_2457_;
}
else
{
lean_inc(v_a_2456_);
lean_dec(v___x_2446_);
v___x_2458_ = lean_box(0);
v_isShared_2459_ = v_isSharedCheck_2463_;
goto v_resetjp_2457_;
}
v_resetjp_2457_:
{
lean_object* v___x_2461_; 
if (v_isShared_2459_ == 0)
{
v___x_2461_ = v___x_2458_;
goto v_reusejp_2460_;
}
else
{
lean_object* v_reuseFailAlloc_2462_; 
v_reuseFailAlloc_2462_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2462_, 0, v_a_2456_);
v___x_2461_ = v_reuseFailAlloc_2462_;
goto v_reusejp_2460_;
}
v_reusejp_2460_:
{
return v___x_2461_;
}
}
}
}
else
{
lean_object* v_a_2464_; lean_object* v___x_2466_; uint8_t v_isShared_2467_; uint8_t v_isSharedCheck_2471_; 
v_a_2464_ = lean_ctor_get(v___x_2440_, 0);
v_isSharedCheck_2471_ = !lean_is_exclusive(v___x_2440_);
if (v_isSharedCheck_2471_ == 0)
{
v___x_2466_ = v___x_2440_;
v_isShared_2467_ = v_isSharedCheck_2471_;
goto v_resetjp_2465_;
}
else
{
lean_inc(v_a_2464_);
lean_dec(v___x_2440_);
v___x_2466_ = lean_box(0);
v_isShared_2467_ = v_isSharedCheck_2471_;
goto v_resetjp_2465_;
}
v_resetjp_2465_:
{
lean_object* v___x_2469_; 
if (v_isShared_2467_ == 0)
{
v___x_2469_ = v___x_2466_;
goto v_reusejp_2468_;
}
else
{
lean_object* v_reuseFailAlloc_2470_; 
v_reuseFailAlloc_2470_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2470_, 0, v_a_2464_);
v___x_2469_ = v_reuseFailAlloc_2470_;
goto v_reusejp_2468_;
}
v_reusejp_2468_:
{
return v___x_2469_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___boxed(lean_object* v_fn_2472_, lean_object* v_args_2473_, lean_object* v_a_2474_, lean_object* v_a_2475_, lean_object* v_a_2476_, lean_object* v_a_2477_, lean_object* v_a_2478_){
_start:
{
lean_object* v_res_2479_; 
v_res_2479_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains(v_fn_2472_, v_args_2473_, v_a_2474_, v_a_2475_, v_a_2476_, v_a_2477_);
lean_dec(v_a_2477_);
lean_dec_ref(v_a_2476_);
lean_dec(v_a_2475_);
lean_dec_ref(v_a_2474_);
lean_dec_ref(v_args_2473_);
return v_res_2479_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f(lean_object* v_e_2484_){
_start:
{
lean_object* v___x_2485_; lean_object* v_fst_2486_; 
v___x_2485_ = l_Lean_Expr_getAppFnArgs(v_e_2484_);
v_fst_2486_ = lean_ctor_get(v___x_2485_, 0);
lean_inc(v_fst_2486_);
if (lean_obj_tag(v_fst_2486_) == 1)
{
lean_object* v_pre_2487_; 
v_pre_2487_ = lean_ctor_get(v_fst_2486_, 0);
lean_inc(v_pre_2487_);
if (lean_obj_tag(v_pre_2487_) == 1)
{
lean_object* v_pre_2488_; 
v_pre_2488_ = lean_ctor_get(v_pre_2487_, 0);
if (lean_obj_tag(v_pre_2488_) == 0)
{
lean_object* v_snd_2489_; lean_object* v_str_2490_; lean_object* v_str_2491_; lean_object* v___x_2492_; uint8_t v___x_2493_; 
v_snd_2489_ = lean_ctor_get(v___x_2485_, 1);
lean_inc(v_snd_2489_);
lean_dec_ref(v___x_2485_);
v_str_2490_ = lean_ctor_get(v_fst_2486_, 1);
lean_inc_ref(v_str_2490_);
lean_dec_ref_known(v_fst_2486_, 2);
v_str_2491_ = lean_ctor_get(v_pre_2487_, 1);
lean_inc_ref(v_str_2491_);
lean_dec_ref_known(v_pre_2487_, 2);
v___x_2492_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__0));
v___x_2493_ = lean_string_dec_eq(v_str_2491_, v___x_2492_);
if (v___x_2493_ == 0)
{
lean_object* v___x_2494_; uint8_t v___x_2495_; 
v___x_2494_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1));
v___x_2495_ = lean_string_dec_eq(v_str_2491_, v___x_2494_);
lean_dec_ref(v_str_2491_);
if (v___x_2495_ == 0)
{
lean_object* v___x_2496_; 
lean_dec_ref(v_str_2490_);
lean_dec(v_snd_2489_);
v___x_2496_ = lean_box(0);
return v___x_2496_;
}
else
{
lean_object* v___x_2497_; uint8_t v___x_2498_; 
v___x_2497_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__2));
v___x_2498_ = lean_string_dec_eq(v_str_2490_, v___x_2497_);
lean_dec_ref(v_str_2490_);
if (v___x_2498_ == 0)
{
lean_object* v___x_2499_; 
lean_dec(v_snd_2489_);
v___x_2499_ = lean_box(0);
return v___x_2499_;
}
else
{
lean_object* v___x_2500_; lean_object* v___x_2501_; uint8_t v___x_2502_; 
v___x_2500_ = lean_array_get_size(v_snd_2489_);
v___x_2501_ = lean_unsigned_to_nat(1u);
v___x_2502_ = lean_nat_dec_eq(v___x_2500_, v___x_2501_);
if (v___x_2502_ == 0)
{
lean_object* v___x_2503_; 
lean_dec(v_snd_2489_);
v___x_2503_ = lean_box(0);
return v___x_2503_;
}
else
{
lean_object* v___x_2504_; lean_object* v___x_2505_; lean_object* v___x_2506_; 
v___x_2504_ = lean_unsigned_to_nat(0u);
v___x_2505_ = lean_array_fget(v_snd_2489_, v___x_2504_);
lean_dec(v_snd_2489_);
v___x_2506_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2506_, 0, v___x_2505_);
return v___x_2506_;
}
}
}
}
else
{
lean_object* v___x_2507_; uint8_t v___x_2508_; 
lean_dec_ref(v_str_2491_);
v___x_2507_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__3));
v___x_2508_ = lean_string_dec_eq(v_str_2490_, v___x_2507_);
lean_dec_ref(v_str_2490_);
if (v___x_2508_ == 0)
{
lean_object* v___x_2509_; 
lean_dec(v_snd_2489_);
v___x_2509_ = lean_box(0);
return v___x_2509_;
}
else
{
lean_object* v___x_2510_; lean_object* v___x_2511_; uint8_t v___x_2512_; 
v___x_2510_ = lean_array_get_size(v_snd_2489_);
v___x_2511_ = lean_unsigned_to_nat(3u);
v___x_2512_ = lean_nat_dec_eq(v___x_2510_, v___x_2511_);
if (v___x_2512_ == 0)
{
lean_object* v___x_2513_; 
lean_dec(v_snd_2489_);
v___x_2513_ = lean_box(0);
return v___x_2513_;
}
else
{
lean_object* v___x_2514_; lean_object* v___x_2515_; 
v___x_2514_ = lean_unsigned_to_nat(0u);
v___x_2515_ = lean_array_fget_borrowed(v_snd_2489_, v___x_2514_);
if (lean_obj_tag(v___x_2515_) == 4)
{
lean_object* v_declName_2516_; 
v_declName_2516_ = lean_ctor_get(v___x_2515_, 0);
if (lean_obj_tag(v_declName_2516_) == 1)
{
lean_object* v_pre_2517_; 
v_pre_2517_ = lean_ctor_get(v_declName_2516_, 0);
if (lean_obj_tag(v_pre_2517_) == 0)
{
lean_object* v_us_2518_; lean_object* v_str_2519_; lean_object* v___x_2520_; uint8_t v___x_2521_; 
v_us_2518_ = lean_ctor_get(v___x_2515_, 1);
v_str_2519_ = lean_ctor_get(v_declName_2516_, 1);
v___x_2520_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f___closed__1));
v___x_2521_ = lean_string_dec_eq(v_str_2519_, v___x_2520_);
if (v___x_2521_ == 0)
{
lean_object* v___x_2522_; 
lean_dec(v_snd_2489_);
v___x_2522_ = lean_box(0);
return v___x_2522_;
}
else
{
if (lean_obj_tag(v_us_2518_) == 0)
{
lean_object* v___x_2523_; lean_object* v___x_2524_; lean_object* v___x_2525_; 
v___x_2523_ = lean_unsigned_to_nat(2u);
v___x_2524_ = lean_array_fget(v_snd_2489_, v___x_2523_);
lean_dec(v_snd_2489_);
v___x_2525_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2525_, 0, v___x_2524_);
return v___x_2525_;
}
else
{
lean_object* v___x_2526_; 
lean_dec(v_snd_2489_);
v___x_2526_ = lean_box(0);
return v___x_2526_;
}
}
}
else
{
lean_object* v___x_2527_; 
lean_dec(v_snd_2489_);
v___x_2527_ = lean_box(0);
return v___x_2527_;
}
}
else
{
lean_object* v___x_2528_; 
lean_dec(v_snd_2489_);
v___x_2528_ = lean_box(0);
return v___x_2528_;
}
}
else
{
lean_object* v___x_2529_; 
lean_dec(v_snd_2489_);
v___x_2529_ = lean_box(0);
return v___x_2529_;
}
}
}
}
}
else
{
lean_object* v___x_2530_; 
lean_dec_ref_known(v_pre_2487_, 2);
lean_dec_ref_known(v_fst_2486_, 2);
lean_dec_ref(v___x_2485_);
v___x_2530_ = lean_box(0);
return v___x_2530_;
}
}
else
{
lean_object* v___x_2531_; 
lean_dec_ref_known(v_fst_2486_, 2);
lean_dec(v_pre_2487_);
lean_dec_ref(v___x_2485_);
v___x_2531_ = lean_box(0);
return v___x_2531_;
}
}
else
{
lean_object* v___x_2532_; 
lean_dec(v_fst_2486_);
lean_dec_ref(v___x_2485_);
v___x_2532_ = lean_box(0);
return v___x_2532_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1(lean_object* v_ys_2533_, lean_object* v_as_2534_, size_t v_i_2535_, size_t v_stop_2536_, lean_object* v_b_2537_){
_start:
{
lean_object* v___y_2539_; uint8_t v___x_2543_; 
v___x_2543_ = lean_usize_dec_eq(v_i_2535_, v_stop_2536_);
if (v___x_2543_ == 0)
{
lean_object* v___x_2544_; uint8_t v___x_2545_; 
v___x_2544_ = lean_array_uget_borrowed(v_as_2534_, v_i_2535_);
v___x_2545_ = l_Array_contains___at___00__private_Lean_Elab_Match_0__Lean_Elab_Term_ToDepElimPattern_normalize_addVar_spec__0(v_ys_2533_, v___x_2544_);
if (v___x_2545_ == 0)
{
v___y_2539_ = v_b_2537_;
goto v___jp_2538_;
}
else
{
lean_object* v___x_2546_; 
lean_inc(v___x_2544_);
v___x_2546_ = lean_array_push(v_b_2537_, v___x_2544_);
v___y_2539_ = v___x_2546_;
goto v___jp_2538_;
}
}
else
{
return v_b_2537_;
}
v___jp_2538_:
{
size_t v___x_2540_; size_t v___x_2541_; 
v___x_2540_ = ((size_t)1ULL);
v___x_2541_ = lean_usize_add(v_i_2535_, v___x_2540_);
v_i_2535_ = v___x_2541_;
v_b_2537_ = v___y_2539_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1___boxed(lean_object* v_ys_2547_, lean_object* v_as_2548_, lean_object* v_i_2549_, lean_object* v_stop_2550_, lean_object* v_b_2551_){
_start:
{
size_t v_i_boxed_2552_; size_t v_stop_boxed_2553_; lean_object* v_res_2554_; 
v_i_boxed_2552_ = lean_unbox_usize(v_i_2549_);
lean_dec(v_i_2549_);
v_stop_boxed_2553_ = lean_unbox_usize(v_stop_2550_);
lean_dec(v_stop_2550_);
v_res_2554_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1(v_ys_2547_, v_as_2548_, v_i_boxed_2552_, v_stop_boxed_2553_, v_b_2551_);
lean_dec_ref(v_as_2548_);
lean_dec_ref(v_ys_2547_);
return v_res_2554_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0(lean_object* v_ys_2558_, lean_object* v_as_2559_, size_t v_sz_2560_, size_t v_i_2561_, lean_object* v_b_2562_, lean_object* v___y_2563_, lean_object* v___y_2564_, lean_object* v___y_2565_, lean_object* v___y_2566_){
_start:
{
lean_object* v_a_2569_; uint8_t v___x_2573_; 
v___x_2573_ = lean_usize_dec_lt(v_i_2561_, v_sz_2560_);
if (v___x_2573_ == 0)
{
lean_object* v___x_2574_; 
v___x_2574_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2574_, 0, v_b_2562_);
return v___x_2574_;
}
else
{
lean_object* v_a_2575_; lean_object* v_fst_2576_; lean_object* v_snd_2577_; lean_object* v___x_2579_; uint8_t v_isShared_2580_; uint8_t v_isSharedCheck_2616_; 
lean_dec_ref(v_b_2562_);
v_a_2575_ = lean_array_uget(v_as_2559_, v_i_2561_);
v_fst_2576_ = lean_ctor_get(v_a_2575_, 0);
v_snd_2577_ = lean_ctor_get(v_a_2575_, 1);
v_isSharedCheck_2616_ = !lean_is_exclusive(v_a_2575_);
if (v_isSharedCheck_2616_ == 0)
{
v___x_2579_ = v_a_2575_;
v_isShared_2580_ = v_isSharedCheck_2616_;
goto v_resetjp_2578_;
}
else
{
lean_inc(v_snd_2577_);
lean_inc(v_fst_2576_);
lean_dec(v_a_2575_);
v___x_2579_ = lean_box(0);
v_isShared_2580_ = v_isSharedCheck_2616_;
goto v_resetjp_2578_;
}
v_resetjp_2578_:
{
lean_object* v___x_2581_; lean_object* v___x_2582_; uint8_t v___x_2583_; 
v___x_2581_ = lean_box(0);
v___x_2582_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___closed__0));
v___x_2583_ = l_Array_contains___at___00__private_Lean_Elab_Match_0__Lean_Elab_Term_ToDepElimPattern_normalize_addVar_spec__0(v_ys_2558_, v_fst_2576_);
if (v___x_2583_ == 0)
{
lean_del_object(v___x_2579_);
lean_dec(v_snd_2577_);
lean_dec(v_fst_2576_);
v_a_2569_ = v___x_2582_;
goto v___jp_2568_;
}
else
{
lean_object* v___x_2584_; 
lean_inc(v___y_2566_);
lean_inc_ref(v___y_2565_);
lean_inc(v___y_2564_);
lean_inc_ref(v___y_2563_);
v___x_2584_ = lean_infer_type(v_fst_2576_, v___y_2563_, v___y_2564_, v___y_2565_, v___y_2566_);
if (lean_obj_tag(v___x_2584_) == 0)
{
lean_object* v_a_2585_; lean_object* v___x_2586_; 
v_a_2585_ = lean_ctor_get(v___x_2584_, 0);
lean_inc(v_a_2585_);
lean_dec_ref_known(v___x_2584_, 1);
v___x_2586_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(v_snd_2577_, v_a_2585_, v___y_2563_, v___y_2564_, v___y_2565_, v___y_2566_);
if (lean_obj_tag(v___x_2586_) == 0)
{
lean_object* v_a_2587_; lean_object* v___x_2589_; uint8_t v_isShared_2590_; uint8_t v_isSharedCheck_2599_; 
v_a_2587_ = lean_ctor_get(v___x_2586_, 0);
v_isSharedCheck_2599_ = !lean_is_exclusive(v___x_2586_);
if (v_isSharedCheck_2599_ == 0)
{
v___x_2589_ = v___x_2586_;
v_isShared_2590_ = v_isSharedCheck_2599_;
goto v_resetjp_2588_;
}
else
{
lean_inc(v_a_2587_);
lean_dec(v___x_2586_);
v___x_2589_ = lean_box(0);
v_isShared_2590_ = v_isSharedCheck_2599_;
goto v_resetjp_2588_;
}
v_resetjp_2588_:
{
uint8_t v___x_2591_; 
v___x_2591_ = lean_unbox(v_a_2587_);
if (v___x_2591_ == 0)
{
lean_object* v___x_2592_; lean_object* v___x_2594_; 
v___x_2592_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2592_, 0, v_a_2587_);
if (v_isShared_2580_ == 0)
{
lean_ctor_set(v___x_2579_, 1, v___x_2581_);
lean_ctor_set(v___x_2579_, 0, v___x_2592_);
v___x_2594_ = v___x_2579_;
goto v_reusejp_2593_;
}
else
{
lean_object* v_reuseFailAlloc_2598_; 
v_reuseFailAlloc_2598_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_2598_, 0, v___x_2592_);
lean_ctor_set(v_reuseFailAlloc_2598_, 1, v___x_2581_);
v___x_2594_ = v_reuseFailAlloc_2598_;
goto v_reusejp_2593_;
}
v_reusejp_2593_:
{
lean_object* v___x_2596_; 
if (v_isShared_2590_ == 0)
{
lean_ctor_set(v___x_2589_, 0, v___x_2594_);
v___x_2596_ = v___x_2589_;
goto v_reusejp_2595_;
}
else
{
lean_object* v_reuseFailAlloc_2597_; 
v_reuseFailAlloc_2597_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2597_, 0, v___x_2594_);
v___x_2596_ = v_reuseFailAlloc_2597_;
goto v_reusejp_2595_;
}
v_reusejp_2595_:
{
return v___x_2596_;
}
}
}
else
{
lean_del_object(v___x_2589_);
lean_dec(v_a_2587_);
lean_del_object(v___x_2579_);
v_a_2569_ = v___x_2582_;
goto v___jp_2568_;
}
}
}
else
{
lean_object* v_a_2600_; lean_object* v___x_2602_; uint8_t v_isShared_2603_; uint8_t v_isSharedCheck_2607_; 
lean_del_object(v___x_2579_);
v_a_2600_ = lean_ctor_get(v___x_2586_, 0);
v_isSharedCheck_2607_ = !lean_is_exclusive(v___x_2586_);
if (v_isSharedCheck_2607_ == 0)
{
v___x_2602_ = v___x_2586_;
v_isShared_2603_ = v_isSharedCheck_2607_;
goto v_resetjp_2601_;
}
else
{
lean_inc(v_a_2600_);
lean_dec(v___x_2586_);
v___x_2602_ = lean_box(0);
v_isShared_2603_ = v_isSharedCheck_2607_;
goto v_resetjp_2601_;
}
v_resetjp_2601_:
{
lean_object* v___x_2605_; 
if (v_isShared_2603_ == 0)
{
v___x_2605_ = v___x_2602_;
goto v_reusejp_2604_;
}
else
{
lean_object* v_reuseFailAlloc_2606_; 
v_reuseFailAlloc_2606_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2606_, 0, v_a_2600_);
v___x_2605_ = v_reuseFailAlloc_2606_;
goto v_reusejp_2604_;
}
v_reusejp_2604_:
{
return v___x_2605_;
}
}
}
}
else
{
lean_object* v_a_2608_; lean_object* v___x_2610_; uint8_t v_isShared_2611_; uint8_t v_isSharedCheck_2615_; 
lean_del_object(v___x_2579_);
lean_dec(v_snd_2577_);
v_a_2608_ = lean_ctor_get(v___x_2584_, 0);
v_isSharedCheck_2615_ = !lean_is_exclusive(v___x_2584_);
if (v_isSharedCheck_2615_ == 0)
{
v___x_2610_ = v___x_2584_;
v_isShared_2611_ = v_isSharedCheck_2615_;
goto v_resetjp_2609_;
}
else
{
lean_inc(v_a_2608_);
lean_dec(v___x_2584_);
v___x_2610_ = lean_box(0);
v_isShared_2611_ = v_isSharedCheck_2615_;
goto v_resetjp_2609_;
}
v_resetjp_2609_:
{
lean_object* v___x_2613_; 
if (v_isShared_2611_ == 0)
{
v___x_2613_ = v___x_2610_;
goto v_reusejp_2612_;
}
else
{
lean_object* v_reuseFailAlloc_2614_; 
v_reuseFailAlloc_2614_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2614_, 0, v_a_2608_);
v___x_2613_ = v_reuseFailAlloc_2614_;
goto v_reusejp_2612_;
}
v_reusejp_2612_:
{
return v___x_2613_;
}
}
}
}
}
}
v___jp_2568_:
{
size_t v___x_2570_; size_t v___x_2571_; 
v___x_2570_ = ((size_t)1ULL);
v___x_2571_ = lean_usize_add(v_i_2561_, v___x_2570_);
lean_inc_ref(v_a_2569_);
v_i_2561_ = v___x_2571_;
v_b_2562_ = v_a_2569_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___boxed(lean_object* v_ys_2617_, lean_object* v_as_2618_, lean_object* v_sz_2619_, lean_object* v_i_2620_, lean_object* v_b_2621_, lean_object* v___y_2622_, lean_object* v___y_2623_, lean_object* v___y_2624_, lean_object* v___y_2625_, lean_object* v___y_2626_){
_start:
{
size_t v_sz_boxed_2627_; size_t v_i_boxed_2628_; lean_object* v_res_2629_; 
v_sz_boxed_2627_ = lean_unbox_usize(v_sz_2619_);
lean_dec(v_sz_2619_);
v_i_boxed_2628_ = lean_unbox_usize(v_i_2620_);
lean_dec(v_i_2620_);
v_res_2629_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0(v_ys_2617_, v_as_2618_, v_sz_boxed_2627_, v_i_boxed_2628_, v_b_2621_, v___y_2622_, v___y_2623_, v___y_2624_, v___y_2625_);
lean_dec(v___y_2625_);
lean_dec_ref(v___y_2624_);
lean_dec(v___y_2623_);
lean_dec_ref(v___y_2622_);
lean_dec_ref(v_as_2618_);
lean_dec_ref(v_ys_2617_);
return v_res_2629_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0(lean_object* v___x_2637_, lean_object* v_val_2638_, lean_object* v___x_2639_, lean_object* v_a_2640_, lean_object* v_model_2641_, lean_object* v_a_2642_, uint8_t v___x_2643_, lean_object* v_ok_2644_, lean_object* v_ys_2645_, lean_object* v_result_2646_, lean_object* v___y_2647_, lean_object* v___y_2648_, lean_object* v___y_2649_, lean_object* v___y_2650_){
_start:
{
lean_object* v___y_2653_; lean_object* v_returned_2654_; lean_object* v___y_2673_; uint8_t v___y_2674_; lean_object* v___y_2675_; lean_object* v___y_2676_; lean_object* v___y_2677_; lean_object* v___y_2678_; lean_object* v___x_2743_; uint8_t v___x_2744_; lean_object* v___x_2745_; 
v___x_2743_ = l_Lean_Expr_instantiateLevelParams(v_val_2638_, v___x_2639_, v_a_2640_);
v___x_2744_ = 0;
v___x_2745_ = l_Lean_Meta_forallMetaTelescope(v___x_2743_, v___x_2744_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2745_) == 0)
{
lean_object* v_a_2746_; lean_object* v___x_2748_; uint8_t v_isShared_2749_; uint8_t v_isSharedCheck_2852_; 
v_a_2746_ = lean_ctor_get(v___x_2745_, 0);
v_isSharedCheck_2852_ = !lean_is_exclusive(v___x_2745_);
if (v_isSharedCheck_2852_ == 0)
{
v___x_2748_ = v___x_2745_;
v_isShared_2749_ = v_isSharedCheck_2852_;
goto v_resetjp_2747_;
}
else
{
lean_inc(v_a_2746_);
lean_dec(v___x_2745_);
v___x_2748_ = lean_box(0);
v_isShared_2749_ = v_isSharedCheck_2852_;
goto v_resetjp_2747_;
}
v_resetjp_2747_:
{
lean_object* v_snd_2750_; lean_object* v_snd_2751_; lean_object* v___x_2752_; lean_object* v___x_2753_; lean_object* v___x_2754_; uint8_t v___x_2755_; 
v_snd_2750_ = lean_ctor_get(v_a_2746_, 1);
lean_inc(v_snd_2750_);
lean_dec(v_a_2746_);
v_snd_2751_ = lean_ctor_get(v_snd_2750_, 1);
lean_inc(v_snd_2751_);
lean_dec(v_snd_2750_);
v___x_2752_ = l_Lean_Expr_consumeMData(v_snd_2751_);
lean_dec(v_snd_2751_);
v___x_2753_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__3));
v___x_2754_ = lean_unsigned_to_nat(3u);
v___x_2755_ = l_Lean_Expr_isAppOfArity(v___x_2752_, v___x_2753_, v___x_2754_);
if (v___x_2755_ == 0)
{
lean_object* v___x_2756_; lean_object* v___x_2758_; 
lean_dec_ref(v___x_2752_);
lean_dec_ref(v_result_2646_);
lean_dec_ref(v_a_2642_);
lean_dec(v___x_2637_);
v___x_2756_ = lean_box(v___x_2755_);
if (v_isShared_2749_ == 0)
{
lean_ctor_set(v___x_2748_, 0, v___x_2756_);
v___x_2758_ = v___x_2748_;
goto v_reusejp_2757_;
}
else
{
lean_object* v_reuseFailAlloc_2759_; 
v_reuseFailAlloc_2759_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2759_, 0, v___x_2756_);
v___x_2758_ = v_reuseFailAlloc_2759_;
goto v_reusejp_2757_;
}
v_reusejp_2757_:
{
return v___x_2758_;
}
}
else
{
lean_object* v___x_2760_; lean_object* v___x_2761_; uint8_t v___y_2763_; lean_object* v___y_2764_; lean_object* v___y_2765_; uint8_t v___y_2814_; lean_object* v___y_2815_; lean_object* v___y_2816_; lean_object* v___y_2817_; uint8_t v___y_2839_; lean_object* v___y_2840_; lean_object* v___x_2844_; lean_object* v___x_2845_; lean_object* v___x_2846_; lean_object* v___x_2847_; 
lean_del_object(v___x_2748_);
v___x_2760_ = l_Lean_Expr_appFn_x21(v___x_2752_);
v___x_2761_ = l_Lean_Expr_appArg_x21(v___x_2760_);
lean_dec_ref(v___x_2760_);
v___x_2844_ = l_Lean_Expr_appArg_x21(v___x_2752_);
lean_dec_ref(v___x_2752_);
v___x_2845_ = l_Lean_Expr_consumeMData(v___x_2844_);
lean_dec_ref(v___x_2844_);
v___x_2846_ = l_Lean_Expr_getAppFn(v___x_2845_);
v___x_2847_ = l_Lean_Expr_constName_x3f(v___x_2846_);
lean_dec_ref(v___x_2846_);
if (lean_obj_tag(v___x_2847_) == 0)
{
v___y_2839_ = v___x_2643_;
v___y_2840_ = v___x_2845_;
goto v___jp_2838_;
}
else
{
lean_object* v_val_2848_; uint8_t v___x_2849_; 
v_val_2848_ = lean_ctor_get(v___x_2847_, 0);
lean_inc(v_val_2848_);
lean_dec_ref_known(v___x_2847_, 1);
v___x_2849_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(v_ok_2644_, v_val_2848_);
lean_dec(v_val_2848_);
if (v___x_2849_ == 0)
{
v___y_2839_ = v___x_2849_;
v___y_2840_ = v___x_2845_;
goto v___jp_2838_;
}
else
{
lean_object* v___x_2850_; lean_object* v___x_2851_; 
v___x_2850_ = l_Lean_Expr_appArg_x21(v___x_2845_);
lean_dec_ref(v___x_2845_);
v___x_2851_ = l_Lean_Expr_consumeMData(v___x_2850_);
lean_dec_ref(v___x_2850_);
v___y_2839_ = v___x_2849_;
v___y_2840_ = v___x_2851_;
goto v___jp_2838_;
}
}
v___jp_2762_:
{
if (lean_obj_tag(v___y_2765_) == 0)
{
lean_object* v_a_2766_; lean_object* v___x_2768_; uint8_t v_isShared_2769_; uint8_t v_isSharedCheck_2804_; 
v_a_2766_ = lean_ctor_get(v___y_2765_, 0);
v_isSharedCheck_2804_ = !lean_is_exclusive(v___y_2765_);
if (v_isSharedCheck_2804_ == 0)
{
v___x_2768_ = v___y_2765_;
v_isShared_2769_ = v_isSharedCheck_2804_;
goto v_resetjp_2767_;
}
else
{
lean_inc(v_a_2766_);
lean_dec(v___y_2765_);
v___x_2768_ = lean_box(0);
v_isShared_2769_ = v_isSharedCheck_2804_;
goto v_resetjp_2767_;
}
v_resetjp_2767_:
{
uint8_t v___x_2770_; 
v___x_2770_ = lean_unbox(v_a_2766_);
if (v___x_2770_ == 0)
{
lean_object* v___x_2772_; 
lean_dec(v___y_2764_);
lean_dec_ref(v___x_2761_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
if (v_isShared_2769_ == 0)
{
v___x_2772_ = v___x_2768_;
goto v_reusejp_2771_;
}
else
{
lean_object* v_reuseFailAlloc_2773_; 
v_reuseFailAlloc_2773_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2773_, 0, v_a_2766_);
v___x_2772_ = v_reuseFailAlloc_2773_;
goto v_reusejp_2771_;
}
v_reusejp_2771_:
{
return v___x_2772_;
}
}
else
{
lean_object* v___x_2774_; lean_object* v___x_2775_; lean_object* v_a_2776_; lean_object* v___x_2778_; uint8_t v_isShared_2779_; uint8_t v_isSharedCheck_2803_; 
lean_del_object(v___x_2768_);
lean_dec(v_a_2766_);
v___x_2774_ = l_Lean_Expr_consumeMData(v___x_2761_);
lean_dec_ref(v___x_2761_);
v___x_2775_ = l_Lean_instantiateMVars___at___00__private_Lean_Elab_InfoTree_Util_0__Lean_Elab_Info_fmtHover_x3f_fmtTermAndModule_x3f_spec__0___redArg(v___x_2774_, v___y_2648_);
v_a_2776_ = lean_ctor_get(v___x_2775_, 0);
v_isSharedCheck_2803_ = !lean_is_exclusive(v___x_2775_);
if (v_isSharedCheck_2803_ == 0)
{
v___x_2778_ = v___x_2775_;
v_isShared_2779_ = v_isSharedCheck_2803_;
goto v_resetjp_2777_;
}
else
{
lean_inc(v_a_2776_);
lean_dec(v___x_2775_);
v___x_2778_ = lean_box(0);
v_isShared_2779_ = v_isSharedCheck_2803_;
goto v_resetjp_2777_;
}
v_resetjp_2777_:
{
lean_object* v___x_2780_; uint8_t v___x_2781_; 
v___x_2780_ = l_Lean_Expr_getAppFn(v_a_2776_);
v___x_2781_ = l_Lean_Expr_isConstOf(v___x_2780_, v_model_2641_);
if (v___x_2781_ == 0)
{
lean_object* v___x_2782_; lean_object* v___x_2784_; 
lean_dec_ref(v___x_2780_);
lean_dec(v_a_2776_);
lean_dec(v___y_2764_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v___x_2782_ = lean_box(v___x_2781_);
if (v_isShared_2779_ == 0)
{
lean_ctor_set(v___x_2778_, 0, v___x_2782_);
v___x_2784_ = v___x_2778_;
goto v_reusejp_2783_;
}
else
{
lean_object* v_reuseFailAlloc_2785_; 
v_reuseFailAlloc_2785_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2785_, 0, v___x_2782_);
v___x_2784_ = v_reuseFailAlloc_2785_;
goto v_reusejp_2783_;
}
v_reusejp_2783_:
{
return v___x_2784_;
}
}
else
{
lean_object* v_dummy_2786_; lean_object* v_nargs_2787_; lean_object* v___x_2788_; lean_object* v___x_2789_; lean_object* v___x_2790_; lean_object* v___x_2791_; lean_object* v___x_2792_; lean_object* v___x_2793_; lean_object* v___x_2794_; uint8_t v___x_2795_; 
lean_del_object(v___x_2778_);
v_dummy_2786_ = lean_obj_once(&lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_forInStep___at___00Std_DTreeMap_Internal_Impl_forInStep___at___00Leanfran_Check_orphanInstance_spec__2_spec__3___redArg___closed__0);
v_nargs_2787_ = l_Lean_Expr_getAppNumArgs(v_a_2776_);
lean_inc(v_nargs_2787_);
v___x_2788_ = lean_mk_array(v_nargs_2787_, v_dummy_2786_);
v___x_2789_ = lean_unsigned_to_nat(1u);
v___x_2790_ = lean_nat_sub(v_nargs_2787_, v___x_2789_);
lean_dec(v_nargs_2787_);
lean_inc(v_a_2776_);
v___x_2791_ = l___private_Lean_Expr_0__Lean_Expr_getAppArgsAux(v_a_2776_, v___x_2788_, v___x_2790_);
v___x_2792_ = lean_unsigned_to_nat(0u);
v___x_2793_ = lean_array_get_size(v___x_2791_);
v___x_2794_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains___closed__0));
v___x_2795_ = lean_nat_dec_lt(v___x_2792_, v___x_2793_);
if (v___x_2795_ == 0)
{
v___y_2673_ = v___x_2791_;
v___y_2674_ = v___y_2763_;
v___y_2675_ = v___x_2780_;
v___y_2676_ = v___y_2764_;
v___y_2677_ = v_a_2776_;
v___y_2678_ = v___x_2794_;
goto v___jp_2672_;
}
else
{
uint8_t v___x_2796_; 
v___x_2796_ = lean_nat_dec_le(v___x_2793_, v___x_2793_);
if (v___x_2796_ == 0)
{
if (v___x_2795_ == 0)
{
v___y_2673_ = v___x_2791_;
v___y_2674_ = v___y_2763_;
v___y_2675_ = v___x_2780_;
v___y_2676_ = v___y_2764_;
v___y_2677_ = v_a_2776_;
v___y_2678_ = v___x_2794_;
goto v___jp_2672_;
}
else
{
size_t v___x_2797_; size_t v___x_2798_; lean_object* v___x_2799_; 
v___x_2797_ = ((size_t)0ULL);
v___x_2798_ = lean_usize_of_nat(v___x_2793_);
v___x_2799_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1(v_ys_2645_, v___x_2791_, v___x_2797_, v___x_2798_, v___x_2794_);
v___y_2673_ = v___x_2791_;
v___y_2674_ = v___y_2763_;
v___y_2675_ = v___x_2780_;
v___y_2676_ = v___y_2764_;
v___y_2677_ = v_a_2776_;
v___y_2678_ = v___x_2799_;
goto v___jp_2672_;
}
}
else
{
size_t v___x_2800_; size_t v___x_2801_; lean_object* v___x_2802_; 
v___x_2800_ = ((size_t)0ULL);
v___x_2801_ = lean_usize_of_nat(v___x_2793_);
v___x_2802_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_sameValues_spec__1(v_ys_2645_, v___x_2791_, v___x_2800_, v___x_2801_, v___x_2794_);
v___y_2673_ = v___x_2791_;
v___y_2674_ = v___y_2763_;
v___y_2675_ = v___x_2780_;
v___y_2676_ = v___y_2764_;
v___y_2677_ = v_a_2776_;
v___y_2678_ = v___x_2802_;
goto v___jp_2672_;
}
}
}
}
}
}
}
else
{
lean_object* v_a_2805_; lean_object* v___x_2807_; uint8_t v_isShared_2808_; uint8_t v_isSharedCheck_2812_; 
lean_dec(v___y_2764_);
lean_dec_ref(v___x_2761_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_a_2805_ = lean_ctor_get(v___y_2765_, 0);
v_isSharedCheck_2812_ = !lean_is_exclusive(v___y_2765_);
if (v_isSharedCheck_2812_ == 0)
{
v___x_2807_ = v___y_2765_;
v_isShared_2808_ = v_isSharedCheck_2812_;
goto v_resetjp_2806_;
}
else
{
lean_inc(v_a_2805_);
lean_dec(v___y_2765_);
v___x_2807_ = lean_box(0);
v_isShared_2808_ = v_isSharedCheck_2812_;
goto v_resetjp_2806_;
}
v_resetjp_2806_:
{
lean_object* v___x_2810_; 
if (v_isShared_2808_ == 0)
{
v___x_2810_ = v___x_2807_;
goto v_reusejp_2809_;
}
else
{
lean_object* v_reuseFailAlloc_2811_; 
v_reuseFailAlloc_2811_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2811_, 0, v_a_2805_);
v___x_2810_ = v_reuseFailAlloc_2811_;
goto v_reusejp_2809_;
}
v_reusejp_2809_:
{
return v___x_2810_;
}
}
}
}
v___jp_2813_:
{
lean_object* v___x_2818_; uint8_t v_transparency_2819_; lean_object* v___x_2820_; uint8_t v___x_2821_; uint8_t v___x_2822_; 
v___x_2818_ = l_Lean_Meta_Context_config(v___y_2647_);
v_transparency_2819_ = lean_ctor_get_uint8(v___x_2818_, 9);
lean_dec_ref(v___x_2818_);
v___x_2820_ = l_Lean_Expr_consumeMData(v___y_2817_);
lean_dec_ref(v___y_2817_);
v___x_2821_ = 2;
v___x_2822_ = l_Lean_Meta_instBEqTransparencyMode_beq(v_transparency_2819_, v___x_2821_);
if (v___x_2822_ == 0)
{
lean_object* v_keyedConfig_2823_; uint8_t v_trackZetaDelta_2824_; lean_object* v_zetaDeltaSet_2825_; lean_object* v_lctx_2826_; lean_object* v_localInstances_2827_; lean_object* v_defEqCtx_x3f_2828_; lean_object* v_synthPendingDepth_2829_; lean_object* v_customCanUnfoldPredicate_x3f_2830_; uint8_t v_univApprox_2831_; uint8_t v_inTypeClassResolution_2832_; uint8_t v_cacheInferType_2833_; lean_object* v___x_2834_; lean_object* v___x_2835_; lean_object* v___x_2836_; 
v_keyedConfig_2823_ = lean_ctor_get(v___y_2647_, 0);
v_trackZetaDelta_2824_ = lean_ctor_get_uint8(v___y_2647_, sizeof(void*)*7);
v_zetaDeltaSet_2825_ = lean_ctor_get(v___y_2647_, 1);
v_lctx_2826_ = lean_ctor_get(v___y_2647_, 2);
v_localInstances_2827_ = lean_ctor_get(v___y_2647_, 3);
v_defEqCtx_x3f_2828_ = lean_ctor_get(v___y_2647_, 4);
v_synthPendingDepth_2829_ = lean_ctor_get(v___y_2647_, 5);
v_customCanUnfoldPredicate_x3f_2830_ = lean_ctor_get(v___y_2647_, 6);
v_univApprox_2831_ = lean_ctor_get_uint8(v___y_2647_, sizeof(void*)*7 + 1);
v_inTypeClassResolution_2832_ = lean_ctor_get_uint8(v___y_2647_, sizeof(void*)*7 + 2);
v_cacheInferType_2833_ = lean_ctor_get_uint8(v___y_2647_, sizeof(void*)*7 + 3);
lean_inc_ref(v_keyedConfig_2823_);
v___x_2834_ = l_Lean_Meta_ConfigWithKey_setTransparency(v___x_2821_, v_keyedConfig_2823_);
lean_inc(v_customCanUnfoldPredicate_x3f_2830_);
lean_inc(v_synthPendingDepth_2829_);
lean_inc(v_defEqCtx_x3f_2828_);
lean_inc_ref(v_localInstances_2827_);
lean_inc_ref(v_lctx_2826_);
lean_inc(v_zetaDeltaSet_2825_);
v___x_2835_ = lean_alloc_ctor(0, 7, 4);
lean_ctor_set(v___x_2835_, 0, v___x_2834_);
lean_ctor_set(v___x_2835_, 1, v_zetaDeltaSet_2825_);
lean_ctor_set(v___x_2835_, 2, v_lctx_2826_);
lean_ctor_set(v___x_2835_, 3, v_localInstances_2827_);
lean_ctor_set(v___x_2835_, 4, v_defEqCtx_x3f_2828_);
lean_ctor_set(v___x_2835_, 5, v_synthPendingDepth_2829_);
lean_ctor_set(v___x_2835_, 6, v_customCanUnfoldPredicate_x3f_2830_);
lean_ctor_set_uint8(v___x_2835_, sizeof(void*)*7, v_trackZetaDelta_2824_);
lean_ctor_set_uint8(v___x_2835_, sizeof(void*)*7 + 1, v_univApprox_2831_);
lean_ctor_set_uint8(v___x_2835_, sizeof(void*)*7 + 2, v_inTypeClassResolution_2832_);
lean_ctor_set_uint8(v___x_2835_, sizeof(void*)*7 + 3, v_cacheInferType_2833_);
v___x_2836_ = l_Lean_Meta_isExprDefEq(v___x_2820_, v___y_2815_, v___x_2835_, v___y_2648_, v___y_2649_, v___y_2650_);
lean_dec_ref_known(v___x_2835_, 7);
v___y_2763_ = v___y_2814_;
v___y_2764_ = v___y_2816_;
v___y_2765_ = v___x_2836_;
goto v___jp_2762_;
}
else
{
lean_object* v___x_2837_; 
v___x_2837_ = l_Lean_Meta_isExprDefEq(v___x_2820_, v___y_2815_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
v___y_2763_ = v___y_2814_;
v___y_2764_ = v___y_2816_;
v___y_2765_ = v___x_2837_;
goto v___jp_2762_;
}
}
v___jp_2838_:
{
lean_object* v___x_2841_; lean_object* v___x_2842_; 
v___x_2841_ = l_Lean_mkAppN(v_a_2642_, v_ys_2645_);
lean_inc_ref(v___y_2840_);
v___x_2842_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_natOfInt_x3f(v___y_2840_);
if (lean_obj_tag(v___x_2842_) == 0)
{
v___y_2814_ = v___y_2839_;
v___y_2815_ = v___x_2841_;
v___y_2816_ = v___x_2842_;
v___y_2817_ = v___y_2840_;
goto v___jp_2813_;
}
else
{
lean_object* v_val_2843_; 
lean_dec_ref(v___y_2840_);
v_val_2843_ = lean_ctor_get(v___x_2842_, 0);
lean_inc(v_val_2843_);
v___y_2814_ = v___y_2839_;
v___y_2815_ = v___x_2841_;
v___y_2816_ = v___x_2842_;
v___y_2817_ = v_val_2843_;
goto v___jp_2813_;
}
}
}
}
}
else
{
lean_object* v_a_2853_; lean_object* v___x_2855_; uint8_t v_isShared_2856_; uint8_t v_isSharedCheck_2860_; 
lean_dec_ref(v_result_2646_);
lean_dec_ref(v_a_2642_);
lean_dec(v___x_2637_);
v_a_2853_ = lean_ctor_get(v___x_2745_, 0);
v_isSharedCheck_2860_ = !lean_is_exclusive(v___x_2745_);
if (v_isSharedCheck_2860_ == 0)
{
v___x_2855_ = v___x_2745_;
v_isShared_2856_ = v_isSharedCheck_2860_;
goto v_resetjp_2854_;
}
else
{
lean_inc(v_a_2853_);
lean_dec(v___x_2745_);
v___x_2855_ = lean_box(0);
v_isShared_2856_ = v_isSharedCheck_2860_;
goto v_resetjp_2854_;
}
v_resetjp_2854_:
{
lean_object* v___x_2858_; 
if (v_isShared_2856_ == 0)
{
v___x_2858_ = v___x_2855_;
goto v_reusejp_2857_;
}
else
{
lean_object* v_reuseFailAlloc_2859_; 
v_reuseFailAlloc_2859_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2859_, 0, v_a_2853_);
v___x_2858_ = v_reuseFailAlloc_2859_;
goto v_reusejp_2857_;
}
v_reusejp_2857_:
{
return v___x_2858_;
}
}
}
v___jp_2652_:
{
if (lean_obj_tag(v___y_2653_) == 0)
{
lean_object* v___x_2655_; 
lean_dec(v___x_2637_);
v___x_2655_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(v_returned_2654_, v_result_2646_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
return v___x_2655_;
}
else
{
lean_object* v___x_2656_; lean_object* v___x_2657_; lean_object* v___x_2658_; 
lean_dec_ref_known(v___y_2653_, 1);
v___x_2656_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__0));
lean_inc(v___x_2637_);
v___x_2657_ = l_Lean_Expr_const___override(v___x_2656_, v___x_2637_);
v___x_2658_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(v_returned_2654_, v___x_2657_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2658_) == 0)
{
lean_object* v_a_2659_; lean_object* v___x_2660_; lean_object* v___x_2661_; lean_object* v___x_2662_; 
v_a_2659_ = lean_ctor_get(v___x_2658_, 0);
lean_inc(v_a_2659_);
lean_dec_ref_known(v___x_2658_, 1);
v___x_2660_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___closed__1));
v___x_2661_ = l_Lean_Expr_const___override(v___x_2660_, v___x_2637_);
v___x_2662_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_sameType(v_result_2646_, v___x_2661_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2662_) == 0)
{
uint8_t v___x_2663_; 
v___x_2663_ = lean_unbox(v_a_2659_);
if (v___x_2663_ == 0)
{
lean_object* v___x_2665_; uint8_t v_isShared_2666_; uint8_t v_isSharedCheck_2670_; 
v_isSharedCheck_2670_ = !lean_is_exclusive(v___x_2662_);
if (v_isSharedCheck_2670_ == 0)
{
lean_object* v_unused_2671_; 
v_unused_2671_ = lean_ctor_get(v___x_2662_, 0);
lean_dec(v_unused_2671_);
v___x_2665_ = v___x_2662_;
v_isShared_2666_ = v_isSharedCheck_2670_;
goto v_resetjp_2664_;
}
else
{
lean_dec(v___x_2662_);
v___x_2665_ = lean_box(0);
v_isShared_2666_ = v_isSharedCheck_2670_;
goto v_resetjp_2664_;
}
v_resetjp_2664_:
{
lean_object* v___x_2668_; 
if (v_isShared_2666_ == 0)
{
lean_ctor_set(v___x_2665_, 0, v_a_2659_);
v___x_2668_ = v___x_2665_;
goto v_reusejp_2667_;
}
else
{
lean_object* v_reuseFailAlloc_2669_; 
v_reuseFailAlloc_2669_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2669_, 0, v_a_2659_);
v___x_2668_ = v_reuseFailAlloc_2669_;
goto v_reusejp_2667_;
}
v_reusejp_2667_:
{
return v___x_2668_;
}
}
}
else
{
lean_dec(v_a_2659_);
return v___x_2662_;
}
}
else
{
lean_dec(v_a_2659_);
return v___x_2662_;
}
}
else
{
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
return v___x_2658_;
}
}
}
v___jp_2672_:
{
lean_object* v___x_2679_; lean_object* v___x_2680_; uint8_t v___x_2681_; 
v___x_2679_ = lean_array_get_size(v___y_2678_);
v___x_2680_ = lean_array_get_size(v_ys_2645_);
v___x_2681_ = lean_nat_dec_eq(v___x_2679_, v___x_2680_);
if (v___x_2681_ == 0)
{
lean_object* v___x_2682_; lean_object* v___x_2683_; 
lean_dec_ref(v___y_2678_);
lean_dec_ref(v___y_2677_);
lean_dec(v___y_2676_);
lean_dec_ref(v___y_2675_);
lean_dec_ref(v___y_2673_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v___x_2682_ = lean_box(v___x_2681_);
v___x_2683_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2683_, 0, v___x_2682_);
return v___x_2683_;
}
else
{
uint8_t v___x_2684_; 
v___x_2684_ = l_Array_isEqvAux___at___00Lean_Meta_instBEqAbstractMVarsResult_beq_spec__1___redArg(v___y_2678_, v_ys_2645_, v___x_2679_);
lean_dec_ref(v___y_2678_);
if (v___x_2684_ == 0)
{
lean_object* v___x_2685_; lean_object* v___x_2686_; 
lean_dec_ref(v___y_2677_);
lean_dec(v___y_2676_);
lean_dec_ref(v___y_2675_);
lean_dec_ref(v___y_2673_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v___x_2685_ = lean_box(v___x_2684_);
v___x_2686_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2686_, 0, v___x_2685_);
return v___x_2686_;
}
else
{
lean_object* v___x_2687_; 
v___x_2687_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_domains(v___y_2675_, v___y_2673_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2687_) == 0)
{
lean_object* v_a_2688_; lean_object* v___x_2689_; lean_object* v___x_2690_; size_t v_sz_2691_; size_t v___x_2692_; lean_object* v___x_2693_; 
v_a_2688_ = lean_ctor_get(v___x_2687_, 0);
lean_inc(v_a_2688_);
lean_dec_ref_known(v___x_2687_, 1);
v___x_2689_ = l_Array_zip___redArg(v___y_2673_, v_a_2688_);
lean_dec(v_a_2688_);
lean_dec_ref(v___y_2673_);
v___x_2690_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0___closed__0));
v_sz_2691_ = lean_array_size(v___x_2689_);
v___x_2692_ = ((size_t)0ULL);
v___x_2693_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_sameValues_spec__0(v_ys_2645_, v___x_2689_, v_sz_2691_, v___x_2692_, v___x_2690_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
lean_dec_ref(v___x_2689_);
if (lean_obj_tag(v___x_2693_) == 0)
{
lean_object* v_a_2694_; lean_object* v___x_2696_; uint8_t v_isShared_2697_; uint8_t v_isSharedCheck_2726_; 
v_a_2694_ = lean_ctor_get(v___x_2693_, 0);
v_isSharedCheck_2726_ = !lean_is_exclusive(v___x_2693_);
if (v_isSharedCheck_2726_ == 0)
{
v___x_2696_ = v___x_2693_;
v_isShared_2697_ = v_isSharedCheck_2726_;
goto v_resetjp_2695_;
}
else
{
lean_inc(v_a_2694_);
lean_dec(v___x_2693_);
v___x_2696_ = lean_box(0);
v_isShared_2697_ = v_isSharedCheck_2726_;
goto v_resetjp_2695_;
}
v_resetjp_2695_:
{
lean_object* v_fst_2698_; 
v_fst_2698_ = lean_ctor_get(v_a_2694_, 0);
lean_inc(v_fst_2698_);
lean_dec(v_a_2694_);
if (lean_obj_tag(v_fst_2698_) == 0)
{
lean_object* v___x_2699_; 
lean_del_object(v___x_2696_);
lean_inc(v___y_2650_);
lean_inc_ref(v___y_2649_);
lean_inc(v___y_2648_);
lean_inc_ref(v___y_2647_);
v___x_2699_ = lean_infer_type(v___y_2677_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2699_) == 0)
{
if (v___y_2674_ == 0)
{
lean_object* v_a_2700_; 
v_a_2700_ = lean_ctor_get(v___x_2699_, 0);
lean_inc(v_a_2700_);
lean_dec_ref_known(v___x_2699_, 1);
v___y_2653_ = v___y_2676_;
v_returned_2654_ = v_a_2700_;
goto v___jp_2652_;
}
else
{
lean_object* v_a_2701_; lean_object* v___x_2702_; 
v_a_2701_ = lean_ctor_get(v___x_2699_, 0);
lean_inc(v_a_2701_);
lean_dec_ref_known(v___x_2699_, 1);
v___x_2702_ = l_Lean_Meta_whnfR(v_a_2701_, v___y_2647_, v___y_2648_, v___y_2649_, v___y_2650_);
if (lean_obj_tag(v___x_2702_) == 0)
{
lean_object* v_a_2703_; lean_object* v___x_2704_; 
v_a_2703_ = lean_ctor_get(v___x_2702_, 0);
lean_inc(v_a_2703_);
lean_dec_ref_known(v___x_2702_, 1);
v___x_2704_ = l_Lean_Expr_appArg_x21(v_a_2703_);
lean_dec(v_a_2703_);
v___y_2653_ = v___y_2676_;
v_returned_2654_ = v___x_2704_;
goto v___jp_2652_;
}
else
{
if (lean_obj_tag(v___x_2702_) == 0)
{
lean_object* v_a_2705_; 
v_a_2705_ = lean_ctor_get(v___x_2702_, 0);
lean_inc(v_a_2705_);
lean_dec_ref_known(v___x_2702_, 1);
v___y_2653_ = v___y_2676_;
v_returned_2654_ = v_a_2705_;
goto v___jp_2652_;
}
else
{
lean_object* v_a_2706_; lean_object* v___x_2708_; uint8_t v_isShared_2709_; uint8_t v_isSharedCheck_2713_; 
lean_dec(v___y_2676_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_a_2706_ = lean_ctor_get(v___x_2702_, 0);
v_isSharedCheck_2713_ = !lean_is_exclusive(v___x_2702_);
if (v_isSharedCheck_2713_ == 0)
{
v___x_2708_ = v___x_2702_;
v_isShared_2709_ = v_isSharedCheck_2713_;
goto v_resetjp_2707_;
}
else
{
lean_inc(v_a_2706_);
lean_dec(v___x_2702_);
v___x_2708_ = lean_box(0);
v_isShared_2709_ = v_isSharedCheck_2713_;
goto v_resetjp_2707_;
}
v_resetjp_2707_:
{
lean_object* v___x_2711_; 
if (v_isShared_2709_ == 0)
{
v___x_2711_ = v___x_2708_;
goto v_reusejp_2710_;
}
else
{
lean_object* v_reuseFailAlloc_2712_; 
v_reuseFailAlloc_2712_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2712_, 0, v_a_2706_);
v___x_2711_ = v_reuseFailAlloc_2712_;
goto v_reusejp_2710_;
}
v_reusejp_2710_:
{
return v___x_2711_;
}
}
}
}
}
}
else
{
lean_object* v_a_2714_; lean_object* v___x_2716_; uint8_t v_isShared_2717_; uint8_t v_isSharedCheck_2721_; 
lean_dec(v___y_2676_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_a_2714_ = lean_ctor_get(v___x_2699_, 0);
v_isSharedCheck_2721_ = !lean_is_exclusive(v___x_2699_);
if (v_isSharedCheck_2721_ == 0)
{
v___x_2716_ = v___x_2699_;
v_isShared_2717_ = v_isSharedCheck_2721_;
goto v_resetjp_2715_;
}
else
{
lean_inc(v_a_2714_);
lean_dec(v___x_2699_);
v___x_2716_ = lean_box(0);
v_isShared_2717_ = v_isSharedCheck_2721_;
goto v_resetjp_2715_;
}
v_resetjp_2715_:
{
lean_object* v___x_2719_; 
if (v_isShared_2717_ == 0)
{
v___x_2719_ = v___x_2716_;
goto v_reusejp_2718_;
}
else
{
lean_object* v_reuseFailAlloc_2720_; 
v_reuseFailAlloc_2720_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2720_, 0, v_a_2714_);
v___x_2719_ = v_reuseFailAlloc_2720_;
goto v_reusejp_2718_;
}
v_reusejp_2718_:
{
return v___x_2719_;
}
}
}
}
else
{
lean_object* v_val_2722_; lean_object* v___x_2724_; 
lean_dec_ref(v___y_2677_);
lean_dec(v___y_2676_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_val_2722_ = lean_ctor_get(v_fst_2698_, 0);
lean_inc(v_val_2722_);
lean_dec_ref_known(v_fst_2698_, 1);
if (v_isShared_2697_ == 0)
{
lean_ctor_set(v___x_2696_, 0, v_val_2722_);
v___x_2724_ = v___x_2696_;
goto v_reusejp_2723_;
}
else
{
lean_object* v_reuseFailAlloc_2725_; 
v_reuseFailAlloc_2725_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2725_, 0, v_val_2722_);
v___x_2724_ = v_reuseFailAlloc_2725_;
goto v_reusejp_2723_;
}
v_reusejp_2723_:
{
return v___x_2724_;
}
}
}
}
else
{
lean_object* v_a_2727_; lean_object* v___x_2729_; uint8_t v_isShared_2730_; uint8_t v_isSharedCheck_2734_; 
lean_dec_ref(v___y_2677_);
lean_dec(v___y_2676_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_a_2727_ = lean_ctor_get(v___x_2693_, 0);
v_isSharedCheck_2734_ = !lean_is_exclusive(v___x_2693_);
if (v_isSharedCheck_2734_ == 0)
{
v___x_2729_ = v___x_2693_;
v_isShared_2730_ = v_isSharedCheck_2734_;
goto v_resetjp_2728_;
}
else
{
lean_inc(v_a_2727_);
lean_dec(v___x_2693_);
v___x_2729_ = lean_box(0);
v_isShared_2730_ = v_isSharedCheck_2734_;
goto v_resetjp_2728_;
}
v_resetjp_2728_:
{
lean_object* v___x_2732_; 
if (v_isShared_2730_ == 0)
{
v___x_2732_ = v___x_2729_;
goto v_reusejp_2731_;
}
else
{
lean_object* v_reuseFailAlloc_2733_; 
v_reuseFailAlloc_2733_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2733_, 0, v_a_2727_);
v___x_2732_ = v_reuseFailAlloc_2733_;
goto v_reusejp_2731_;
}
v_reusejp_2731_:
{
return v___x_2732_;
}
}
}
}
else
{
lean_object* v_a_2735_; lean_object* v___x_2737_; uint8_t v_isShared_2738_; uint8_t v_isSharedCheck_2742_; 
lean_dec_ref(v___y_2677_);
lean_dec(v___y_2676_);
lean_dec_ref(v___y_2673_);
lean_dec_ref(v_result_2646_);
lean_dec(v___x_2637_);
v_a_2735_ = lean_ctor_get(v___x_2687_, 0);
v_isSharedCheck_2742_ = !lean_is_exclusive(v___x_2687_);
if (v_isSharedCheck_2742_ == 0)
{
v___x_2737_ = v___x_2687_;
v_isShared_2738_ = v_isSharedCheck_2742_;
goto v_resetjp_2736_;
}
else
{
lean_inc(v_a_2735_);
lean_dec(v___x_2687_);
v___x_2737_ = lean_box(0);
v_isShared_2738_ = v_isSharedCheck_2742_;
goto v_resetjp_2736_;
}
v_resetjp_2736_:
{
lean_object* v___x_2740_; 
if (v_isShared_2738_ == 0)
{
v___x_2740_ = v___x_2737_;
goto v_reusejp_2739_;
}
else
{
lean_object* v_reuseFailAlloc_2741_; 
v_reuseFailAlloc_2741_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2741_, 0, v_a_2735_);
v___x_2740_ = v_reuseFailAlloc_2741_;
goto v_reusejp_2739_;
}
v_reusejp_2739_:
{
return v___x_2740_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___boxed(lean_object* v___x_2861_, lean_object* v_val_2862_, lean_object* v___x_2863_, lean_object* v_a_2864_, lean_object* v_model_2865_, lean_object* v_a_2866_, lean_object* v___x_2867_, lean_object* v_ok_2868_, lean_object* v_ys_2869_, lean_object* v_result_2870_, lean_object* v___y_2871_, lean_object* v___y_2872_, lean_object* v___y_2873_, lean_object* v___y_2874_, lean_object* v___y_2875_){
_start:
{
uint8_t v___x_9873__boxed_2876_; lean_object* v_res_2877_; 
v___x_9873__boxed_2876_ = lean_unbox(v___x_2867_);
v_res_2877_ = lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0(v___x_2861_, v_val_2862_, v___x_2863_, v_a_2864_, v_model_2865_, v_a_2866_, v___x_9873__boxed_2876_, v_ok_2868_, v_ys_2869_, v_result_2870_, v___y_2871_, v___y_2872_, v___y_2873_, v___y_2874_);
lean_dec(v___y_2874_);
lean_dec_ref(v___y_2873_);
lean_dec(v___y_2872_);
lean_dec_ref(v___y_2871_);
lean_dec_ref(v_ys_2869_);
lean_dec_ref(v_ok_2868_);
lean_dec(v_model_2865_);
lean_dec_ref(v_val_2862_);
return v_res_2877_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues(lean_object* v_ok_2878_, lean_object* v_statement_2879_, lean_object* v_model_2880_, lean_object* v_spec_2881_, lean_object* v_a_2882_, lean_object* v_a_2883_, lean_object* v_a_2884_, lean_object* v_a_2885_){
_start:
{
lean_object* v___x_2887_; lean_object* v_env_2888_; uint8_t v___x_2889_; lean_object* v___x_2890_; 
v___x_2887_ = lean_st_ref_get(v_a_2885_);
v_env_2888_ = lean_ctor_get(v___x_2887_, 0);
lean_inc_ref(v_env_2888_);
lean_dec(v___x_2887_);
v___x_2889_ = 0;
v___x_2890_ = l_Lean_Environment_find_x3f(v_env_2888_, v_statement_2879_, v___x_2889_);
if (lean_obj_tag(v___x_2890_) == 1)
{
lean_object* v_val_2891_; lean_object* v___x_2893_; uint8_t v_isShared_2894_; uint8_t v_isSharedCheck_2936_; 
v_val_2891_ = lean_ctor_get(v___x_2890_, 0);
v_isSharedCheck_2936_ = !lean_is_exclusive(v___x_2890_);
if (v_isSharedCheck_2936_ == 0)
{
v___x_2893_ = v___x_2890_;
v_isShared_2894_ = v_isSharedCheck_2936_;
goto v_resetjp_2892_;
}
else
{
lean_inc(v_val_2891_);
lean_dec(v___x_2890_);
v___x_2893_ = lean_box(0);
v_isShared_2894_ = v_isSharedCheck_2936_;
goto v_resetjp_2892_;
}
v_resetjp_2892_:
{
lean_object* v___x_2895_; 
lean_inc(v_val_2891_);
v___x_2895_ = l_Lean_ConstantInfo_value_x3f(v_val_2891_, v___x_2889_);
if (lean_obj_tag(v___x_2895_) == 1)
{
lean_object* v_val_2896_; lean_object* v___x_2897_; lean_object* v___x_2898_; lean_object* v___x_2899_; 
lean_del_object(v___x_2893_);
v_val_2896_ = lean_ctor_get(v___x_2895_, 0);
lean_inc(v_val_2896_);
lean_dec_ref_known(v___x_2895_, 1);
v___x_2897_ = l_Lean_ConstantInfo_levelParams(v_val_2891_);
lean_dec(v_val_2891_);
v___x_2898_ = lean_box(0);
lean_inc(v___x_2897_);
v___x_2899_ = l_List_mapM_loop___at___00Lean_Meta_SimpTheorem_getValue_spec__1(v___x_2897_, v___x_2898_, v_a_2882_, v_a_2883_, v_a_2884_, v_a_2885_);
if (lean_obj_tag(v___x_2899_) == 0)
{
lean_object* v_a_2900_; lean_object* v___x_2901_; 
v_a_2900_ = lean_ctor_get(v___x_2899_, 0);
lean_inc(v_a_2900_);
lean_dec_ref_known(v___x_2899_, 1);
v___x_2901_ = l_Lean_Meta_mkConstWithFreshMVarLevels(v_spec_2881_, v_a_2882_, v_a_2883_, v_a_2884_, v_a_2885_);
if (lean_obj_tag(v___x_2901_) == 0)
{
lean_object* v_a_2902_; lean_object* v___x_2903_; lean_object* v___f_2904_; lean_object* v___x_2905_; 
v_a_2902_ = lean_ctor_get(v___x_2901_, 0);
lean_inc_n(v_a_2902_, 2);
lean_dec_ref_known(v___x_2901_, 1);
v___x_2903_ = lean_box(v___x_2889_);
v___f_2904_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Check_sameValues___lam__0___boxed), 15, 8);
lean_closure_set(v___f_2904_, 0, v___x_2898_);
lean_closure_set(v___f_2904_, 1, v_val_2896_);
lean_closure_set(v___f_2904_, 2, v___x_2897_);
lean_closure_set(v___f_2904_, 3, v_a_2900_);
lean_closure_set(v___f_2904_, 4, v_model_2880_);
lean_closure_set(v___f_2904_, 5, v_a_2902_);
lean_closure_set(v___f_2904_, 6, v___x_2903_);
lean_closure_set(v___f_2904_, 7, v_ok_2878_);
lean_inc(v_a_2885_);
lean_inc_ref(v_a_2884_);
lean_inc(v_a_2883_);
lean_inc_ref(v_a_2882_);
v___x_2905_ = lean_infer_type(v_a_2902_, v_a_2882_, v_a_2883_, v_a_2884_, v_a_2885_);
if (lean_obj_tag(v___x_2905_) == 0)
{
lean_object* v_a_2906_; lean_object* v___x_2907_; 
v_a_2906_ = lean_ctor_get(v___x_2905_, 0);
lean_inc(v_a_2906_);
lean_dec_ref_known(v___x_2905_, 1);
v___x_2907_ = l_Lean_Meta_forallTelescope___at___00Lean_Meta_Match_getMkMatcherInputInContext_spec__6___redArg(v_a_2906_, v___f_2904_, v___x_2889_, v_a_2882_, v_a_2883_, v_a_2884_, v_a_2885_);
return v___x_2907_;
}
else
{
lean_object* v_a_2908_; lean_object* v___x_2910_; uint8_t v_isShared_2911_; uint8_t v_isSharedCheck_2915_; 
lean_dec_ref(v___f_2904_);
v_a_2908_ = lean_ctor_get(v___x_2905_, 0);
v_isSharedCheck_2915_ = !lean_is_exclusive(v___x_2905_);
if (v_isSharedCheck_2915_ == 0)
{
v___x_2910_ = v___x_2905_;
v_isShared_2911_ = v_isSharedCheck_2915_;
goto v_resetjp_2909_;
}
else
{
lean_inc(v_a_2908_);
lean_dec(v___x_2905_);
v___x_2910_ = lean_box(0);
v_isShared_2911_ = v_isSharedCheck_2915_;
goto v_resetjp_2909_;
}
v_resetjp_2909_:
{
lean_object* v___x_2913_; 
if (v_isShared_2911_ == 0)
{
v___x_2913_ = v___x_2910_;
goto v_reusejp_2912_;
}
else
{
lean_object* v_reuseFailAlloc_2914_; 
v_reuseFailAlloc_2914_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2914_, 0, v_a_2908_);
v___x_2913_ = v_reuseFailAlloc_2914_;
goto v_reusejp_2912_;
}
v_reusejp_2912_:
{
return v___x_2913_;
}
}
}
}
else
{
lean_object* v_a_2916_; lean_object* v___x_2918_; uint8_t v_isShared_2919_; uint8_t v_isSharedCheck_2923_; 
lean_dec(v_a_2900_);
lean_dec(v___x_2897_);
lean_dec(v_val_2896_);
lean_dec(v_model_2880_);
lean_dec_ref(v_ok_2878_);
v_a_2916_ = lean_ctor_get(v___x_2901_, 0);
v_isSharedCheck_2923_ = !lean_is_exclusive(v___x_2901_);
if (v_isSharedCheck_2923_ == 0)
{
v___x_2918_ = v___x_2901_;
v_isShared_2919_ = v_isSharedCheck_2923_;
goto v_resetjp_2917_;
}
else
{
lean_inc(v_a_2916_);
lean_dec(v___x_2901_);
v___x_2918_ = lean_box(0);
v_isShared_2919_ = v_isSharedCheck_2923_;
goto v_resetjp_2917_;
}
v_resetjp_2917_:
{
lean_object* v___x_2921_; 
if (v_isShared_2919_ == 0)
{
v___x_2921_ = v___x_2918_;
goto v_reusejp_2920_;
}
else
{
lean_object* v_reuseFailAlloc_2922_; 
v_reuseFailAlloc_2922_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2922_, 0, v_a_2916_);
v___x_2921_ = v_reuseFailAlloc_2922_;
goto v_reusejp_2920_;
}
v_reusejp_2920_:
{
return v___x_2921_;
}
}
}
}
else
{
lean_object* v_a_2924_; lean_object* v___x_2926_; uint8_t v_isShared_2927_; uint8_t v_isSharedCheck_2931_; 
lean_dec(v___x_2897_);
lean_dec(v_val_2896_);
lean_dec(v_spec_2881_);
lean_dec(v_model_2880_);
lean_dec_ref(v_ok_2878_);
v_a_2924_ = lean_ctor_get(v___x_2899_, 0);
v_isSharedCheck_2931_ = !lean_is_exclusive(v___x_2899_);
if (v_isSharedCheck_2931_ == 0)
{
v___x_2926_ = v___x_2899_;
v_isShared_2927_ = v_isSharedCheck_2931_;
goto v_resetjp_2925_;
}
else
{
lean_inc(v_a_2924_);
lean_dec(v___x_2899_);
v___x_2926_ = lean_box(0);
v_isShared_2927_ = v_isSharedCheck_2931_;
goto v_resetjp_2925_;
}
v_resetjp_2925_:
{
lean_object* v___x_2929_; 
if (v_isShared_2927_ == 0)
{
v___x_2929_ = v___x_2926_;
goto v_reusejp_2928_;
}
else
{
lean_object* v_reuseFailAlloc_2930_; 
v_reuseFailAlloc_2930_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2930_, 0, v_a_2924_);
v___x_2929_ = v_reuseFailAlloc_2930_;
goto v_reusejp_2928_;
}
v_reusejp_2928_:
{
return v___x_2929_;
}
}
}
}
else
{
lean_object* v___x_2932_; lean_object* v___x_2934_; 
lean_dec(v___x_2895_);
lean_dec(v_val_2891_);
lean_dec(v_spec_2881_);
lean_dec(v_model_2880_);
lean_dec_ref(v_ok_2878_);
v___x_2932_ = lean_box(v___x_2889_);
if (v_isShared_2894_ == 0)
{
lean_ctor_set_tag(v___x_2893_, 0);
lean_ctor_set(v___x_2893_, 0, v___x_2932_);
v___x_2934_ = v___x_2893_;
goto v_reusejp_2933_;
}
else
{
lean_object* v_reuseFailAlloc_2935_; 
v_reuseFailAlloc_2935_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_2935_, 0, v___x_2932_);
v___x_2934_ = v_reuseFailAlloc_2935_;
goto v_reusejp_2933_;
}
v_reusejp_2933_:
{
return v___x_2934_;
}
}
}
}
else
{
lean_object* v___x_2937_; lean_object* v___x_2938_; 
lean_dec(v___x_2890_);
lean_dec(v_spec_2881_);
lean_dec(v_model_2880_);
lean_dec_ref(v_ok_2878_);
v___x_2937_ = lean_box(v___x_2889_);
v___x_2938_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2938_, 0, v___x_2937_);
return v___x_2938_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_sameValues___boxed(lean_object* v_ok_2939_, lean_object* v_statement_2940_, lean_object* v_model_2941_, lean_object* v_spec_2942_, lean_object* v_a_2943_, lean_object* v_a_2944_, lean_object* v_a_2945_, lean_object* v_a_2946_, lean_object* v_a_2947_){
_start:
{
lean_object* v_res_2948_; 
v_res_2948_ = lp_leanfran_x2dcpp_Leanfran_Check_sameValues(v_ok_2939_, v_statement_2940_, v_model_2941_, v_spec_2942_, v_a_2943_, v_a_2944_, v_a_2945_, v_a_2946_);
lean_dec(v_a_2946_);
lean_dec_ref(v_a_2945_);
lean_dec(v_a_2944_);
lean_dec_ref(v_a_2943_);
return v_res_2948_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(lean_object* v_policy_2949_, lean_object* v_fst_2950_, lean_object* v_as_2951_, size_t v_i_2952_, size_t v_stop_2953_, lean_object* v_b_2954_, lean_object* v___y_2955_, lean_object* v___y_2956_, lean_object* v___y_2957_, lean_object* v___y_2958_){
_start:
{
lean_object* v_a_2961_; lean_object* v___y_2966_; uint8_t v___y_2967_; uint8_t v___x_2969_; 
v___x_2969_ = lean_usize_dec_eq(v_i_2952_, v_stop_2953_);
if (v___x_2969_ == 0)
{
lean_object* v___x_2970_; lean_object* v___y_2972_; lean_object* v_fst_2979_; lean_object* v_ok_2980_; lean_object* v_replaces_2981_; lean_object* v_model_2982_; lean_object* v___x_2983_; lean_object* v___x_2984_; 
v___x_2970_ = lean_array_uget_borrowed(v_as_2951_, v_i_2952_);
v_fst_2979_ = lean_ctor_get(v___x_2970_, 0);
v_ok_2980_ = lean_ctor_get(v_policy_2949_, 2);
v_replaces_2981_ = lean_ctor_get(v_policy_2949_, 3);
v_model_2982_ = lean_ctor_get(v_fst_2950_, 0);
lean_inc_ref(v_fst_2950_);
v___x_2983_ = lp_leanfran_x2dcpp_Leanfran_Check_ObligationRef_statement(v_fst_2950_);
lean_inc(v_fst_2979_);
lean_inc(v_model_2982_);
lean_inc_ref(v_ok_2980_);
v___x_2984_ = lp_leanfran_x2dcpp_Leanfran_Check_sameValues(v_ok_2980_, v___x_2983_, v_model_2982_, v_fst_2979_, v___y_2955_, v___y_2956_, v___y_2957_, v___y_2958_);
if (lean_obj_tag(v___x_2984_) == 0)
{
lean_object* v_a_2985_; uint8_t v___x_2986_; 
v_a_2985_ = lean_ctor_get(v___x_2984_, 0);
lean_inc(v_a_2985_);
v___x_2986_ = lean_unbox(v_a_2985_);
lean_dec(v_a_2985_);
if (v___x_2986_ == 0)
{
v___y_2972_ = v___x_2984_;
goto v___jp_2971_;
}
else
{
lean_object* v___x_2987_; 
lean_dec_ref_known(v___x_2984_, 1);
lean_inc_ref(v_replaces_2981_);
lean_inc(v___y_2958_);
lean_inc_ref(v___y_2957_);
lean_inc(v___y_2956_);
lean_inc_ref(v___y_2955_);
lean_inc(v_fst_2979_);
v___x_2987_ = lean_apply_6(v_replaces_2981_, v_fst_2979_, v___y_2955_, v___y_2956_, v___y_2957_, v___y_2958_, lean_box(0));
v___y_2972_ = v___x_2987_;
goto v___jp_2971_;
}
}
else
{
v___y_2972_ = v___x_2984_;
goto v___jp_2971_;
}
v___jp_2971_:
{
if (lean_obj_tag(v___y_2972_) == 0)
{
lean_object* v_a_2973_; uint8_t v___x_2974_; 
v_a_2973_ = lean_ctor_get(v___y_2972_, 0);
lean_inc(v_a_2973_);
lean_dec_ref_known(v___y_2972_, 1);
v___x_2974_ = lean_unbox(v_a_2973_);
lean_dec(v_a_2973_);
if (v___x_2974_ == 0)
{
v_a_2961_ = v_b_2954_;
goto v___jp_2960_;
}
else
{
lean_object* v___x_2975_; 
lean_inc(v___x_2970_);
v___x_2975_ = lean_array_push(v_b_2954_, v___x_2970_);
v_a_2961_ = v___x_2975_;
goto v___jp_2960_;
}
}
else
{
lean_object* v_a_2976_; uint8_t v___x_2977_; 
v_a_2976_ = lean_ctor_get(v___y_2972_, 0);
lean_inc(v_a_2976_);
lean_dec_ref_known(v___y_2972_, 1);
v___x_2977_ = l_Lean_Exception_isInterrupt(v_a_2976_);
if (v___x_2977_ == 0)
{
uint8_t v___x_2978_; 
lean_inc(v_a_2976_);
v___x_2978_ = l_Lean_Exception_isRuntime(v_a_2976_);
v___y_2966_ = v_a_2976_;
v___y_2967_ = v___x_2978_;
goto v___jp_2965_;
}
else
{
v___y_2966_ = v_a_2976_;
v___y_2967_ = v___x_2977_;
goto v___jp_2965_;
}
}
}
}
else
{
lean_object* v___x_2988_; 
lean_dec_ref(v_fst_2950_);
lean_dec_ref(v_policy_2949_);
v___x_2988_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_2988_, 0, v_b_2954_);
return v___x_2988_;
}
v___jp_2960_:
{
size_t v___x_2962_; size_t v___x_2963_; 
v___x_2962_ = ((size_t)1ULL);
v___x_2963_ = lean_usize_add(v_i_2952_, v___x_2962_);
v_i_2952_ = v___x_2963_;
v_b_2954_ = v_a_2961_;
goto _start;
}
v___jp_2965_:
{
if (v___y_2967_ == 0)
{
lean_dec_ref(v___y_2966_);
v_a_2961_ = v_b_2954_;
goto v___jp_2960_;
}
else
{
lean_object* v___x_2968_; 
lean_dec_ref(v_b_2954_);
lean_dec_ref(v_fst_2950_);
lean_dec_ref(v_policy_2949_);
v___x_2968_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_2968_, 0, v___y_2966_);
return v___x_2968_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0___boxed(lean_object* v_policy_2989_, lean_object* v_fst_2990_, lean_object* v_as_2991_, lean_object* v_i_2992_, lean_object* v_stop_2993_, lean_object* v_b_2994_, lean_object* v___y_2995_, lean_object* v___y_2996_, lean_object* v___y_2997_, lean_object* v___y_2998_, lean_object* v___y_2999_){
_start:
{
size_t v_i_boxed_3000_; size_t v_stop_boxed_3001_; lean_object* v_res_3002_; 
v_i_boxed_3000_ = lean_unbox_usize(v_i_2992_);
lean_dec(v_i_2992_);
v_stop_boxed_3001_ = lean_unbox_usize(v_stop_2993_);
lean_dec(v_stop_2993_);
v_res_3002_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(v_policy_2989_, v_fst_2990_, v_as_2991_, v_i_boxed_3000_, v_stop_boxed_3001_, v_b_2994_, v___y_2995_, v___y_2996_, v___y_2997_, v___y_2998_);
lean_dec(v___y_2998_);
lean_dec_ref(v___y_2997_);
lean_dec(v___y_2996_);
lean_dec_ref(v___y_2995_);
lean_dec_ref(v_as_2991_);
return v_res_3002_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1(lean_object* v_a_3003_, lean_object* v_policy_3004_, size_t v_sz_3005_, size_t v_i_3006_, lean_object* v_bs_3007_, lean_object* v___y_3008_, lean_object* v___y_3009_, lean_object* v___y_3010_, lean_object* v___y_3011_){
_start:
{
uint8_t v___x_3013_; 
v___x_3013_ = lean_usize_dec_lt(v_i_3006_, v_sz_3005_);
if (v___x_3013_ == 0)
{
lean_object* v___x_3014_; 
lean_dec_ref(v_policy_3004_);
lean_dec_ref(v_a_3003_);
v___x_3014_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3014_, 0, v_bs_3007_);
return v___x_3014_;
}
else
{
lean_object* v_v_3015_; lean_object* v_fst_3016_; lean_object* v_snd_3017_; lean_object* v___x_3018_; lean_object* v_bs_x27_3019_; lean_object* v_a_3021_; lean_object* v_a_3027_; lean_object* v___y_3051_; lean_object* v___x_3061_; lean_object* v___x_3062_; uint8_t v___x_3063_; 
v_v_3015_ = lean_array_uget_borrowed(v_bs_3007_, v_i_3006_);
v_fst_3016_ = lean_ctor_get(v_v_3015_, 0);
lean_inc(v_fst_3016_);
v_snd_3017_ = lean_ctor_get(v_v_3015_, 1);
lean_inc(v_snd_3017_);
v___x_3018_ = lean_unsigned_to_nat(0u);
v_bs_x27_3019_ = lean_array_uset(v_bs_3007_, v_i_3006_, v___x_3018_);
v___x_3061_ = lean_array_get_size(v_snd_3017_);
v___x_3062_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0));
v___x_3063_ = lean_nat_dec_lt(v___x_3018_, v___x_3061_);
if (v___x_3063_ == 0)
{
lean_dec(v_snd_3017_);
v_a_3027_ = v___x_3062_;
goto v___jp_3026_;
}
else
{
uint8_t v___x_3064_; 
v___x_3064_ = lean_nat_dec_le(v___x_3061_, v___x_3061_);
if (v___x_3064_ == 0)
{
if (v___x_3063_ == 0)
{
lean_dec(v_snd_3017_);
v_a_3027_ = v___x_3062_;
goto v___jp_3026_;
}
else
{
size_t v___x_3065_; size_t v___x_3066_; lean_object* v___x_3067_; 
v___x_3065_ = ((size_t)0ULL);
v___x_3066_ = lean_usize_of_nat(v___x_3061_);
lean_inc(v_fst_3016_);
lean_inc_ref(v_policy_3004_);
v___x_3067_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(v_policy_3004_, v_fst_3016_, v_snd_3017_, v___x_3065_, v___x_3066_, v___x_3062_, v___y_3008_, v___y_3009_, v___y_3010_, v___y_3011_);
lean_dec(v_snd_3017_);
v___y_3051_ = v___x_3067_;
goto v___jp_3050_;
}
}
else
{
size_t v___x_3068_; size_t v___x_3069_; lean_object* v___x_3070_; 
v___x_3068_ = ((size_t)0ULL);
v___x_3069_ = lean_usize_of_nat(v___x_3061_);
lean_inc(v_fst_3016_);
lean_inc_ref(v_policy_3004_);
v___x_3070_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(v_policy_3004_, v_fst_3016_, v_snd_3017_, v___x_3068_, v___x_3069_, v___x_3062_, v___y_3008_, v___y_3009_, v___y_3010_, v___y_3011_);
lean_dec(v_snd_3017_);
v___y_3051_ = v___x_3070_;
goto v___jp_3050_;
}
}
v___jp_3020_:
{
size_t v___x_3022_; size_t v___x_3023_; lean_object* v___x_3024_; 
v___x_3022_ = ((size_t)1ULL);
v___x_3023_ = lean_usize_add(v_i_3006_, v___x_3022_);
v___x_3024_ = lean_array_uset(v_bs_x27_3019_, v_i_3006_, v_a_3021_);
v_i_3006_ = v___x_3023_;
v_bs_3007_ = v___x_3024_;
goto _start;
}
v___jp_3026_:
{
lean_object* v___x_3028_; 
lean_inc_ref(v_a_3003_);
v___x_3028_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation(v_a_3003_, v_fst_3016_, v___y_3008_, v___y_3009_, v___y_3010_, v___y_3011_);
if (lean_obj_tag(v___x_3028_) == 0)
{
lean_object* v_a_3029_; lean_object* v_model_3030_; lean_object* v_obligation_3031_; lean_object* v_column_3032_; lean_object* v___x_3034_; uint8_t v_isShared_3035_; uint8_t v_isSharedCheck_3039_; 
v_a_3029_ = lean_ctor_get(v___x_3028_, 0);
lean_inc(v_a_3029_);
lean_dec_ref_known(v___x_3028_, 1);
v_model_3030_ = lean_ctor_get(v_a_3029_, 0);
v_obligation_3031_ = lean_ctor_get(v_a_3029_, 1);
v_column_3032_ = lean_ctor_get(v_a_3029_, 2);
v_isSharedCheck_3039_ = !lean_is_exclusive(v_a_3029_);
if (v_isSharedCheck_3039_ == 0)
{
lean_object* v_unused_3040_; 
v_unused_3040_ = lean_ctor_get(v_a_3029_, 3);
lean_dec(v_unused_3040_);
v___x_3034_ = v_a_3029_;
v_isShared_3035_ = v_isSharedCheck_3039_;
goto v_resetjp_3033_;
}
else
{
lean_inc(v_column_3032_);
lean_inc(v_obligation_3031_);
lean_inc(v_model_3030_);
lean_dec(v_a_3029_);
v___x_3034_ = lean_box(0);
v_isShared_3035_ = v_isSharedCheck_3039_;
goto v_resetjp_3033_;
}
v_resetjp_3033_:
{
lean_object* v___x_3037_; 
if (v_isShared_3035_ == 0)
{
lean_ctor_set(v___x_3034_, 3, v_a_3027_);
v___x_3037_ = v___x_3034_;
goto v_reusejp_3036_;
}
else
{
lean_object* v_reuseFailAlloc_3038_; 
v_reuseFailAlloc_3038_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_3038_, 0, v_model_3030_);
lean_ctor_set(v_reuseFailAlloc_3038_, 1, v_obligation_3031_);
lean_ctor_set(v_reuseFailAlloc_3038_, 2, v_column_3032_);
lean_ctor_set(v_reuseFailAlloc_3038_, 3, v_a_3027_);
v___x_3037_ = v_reuseFailAlloc_3038_;
goto v_reusejp_3036_;
}
v_reusejp_3036_:
{
v_a_3021_ = v___x_3037_;
goto v___jp_3020_;
}
}
}
else
{
lean_dec_ref(v_a_3027_);
if (lean_obj_tag(v___x_3028_) == 0)
{
lean_object* v_a_3041_; 
v_a_3041_ = lean_ctor_get(v___x_3028_, 0);
lean_inc(v_a_3041_);
lean_dec_ref_known(v___x_3028_, 1);
v_a_3021_ = v_a_3041_;
goto v___jp_3020_;
}
else
{
lean_object* v_a_3042_; lean_object* v___x_3044_; uint8_t v_isShared_3045_; uint8_t v_isSharedCheck_3049_; 
lean_dec_ref(v_bs_x27_3019_);
lean_dec_ref(v_policy_3004_);
lean_dec_ref(v_a_3003_);
v_a_3042_ = lean_ctor_get(v___x_3028_, 0);
v_isSharedCheck_3049_ = !lean_is_exclusive(v___x_3028_);
if (v_isSharedCheck_3049_ == 0)
{
v___x_3044_ = v___x_3028_;
v_isShared_3045_ = v_isSharedCheck_3049_;
goto v_resetjp_3043_;
}
else
{
lean_inc(v_a_3042_);
lean_dec(v___x_3028_);
v___x_3044_ = lean_box(0);
v_isShared_3045_ = v_isSharedCheck_3049_;
goto v_resetjp_3043_;
}
v_resetjp_3043_:
{
lean_object* v___x_3047_; 
if (v_isShared_3045_ == 0)
{
v___x_3047_ = v___x_3044_;
goto v_reusejp_3046_;
}
else
{
lean_object* v_reuseFailAlloc_3048_; 
v_reuseFailAlloc_3048_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3048_, 0, v_a_3042_);
v___x_3047_ = v_reuseFailAlloc_3048_;
goto v_reusejp_3046_;
}
v_reusejp_3046_:
{
return v___x_3047_;
}
}
}
}
}
v___jp_3050_:
{
if (lean_obj_tag(v___y_3051_) == 0)
{
lean_object* v_a_3052_; 
v_a_3052_ = lean_ctor_get(v___y_3051_, 0);
lean_inc(v_a_3052_);
lean_dec_ref_known(v___y_3051_, 1);
v_a_3027_ = v_a_3052_;
goto v___jp_3026_;
}
else
{
lean_object* v_a_3053_; lean_object* v___x_3055_; uint8_t v_isShared_3056_; uint8_t v_isSharedCheck_3060_; 
lean_dec_ref(v_bs_x27_3019_);
lean_dec(v_fst_3016_);
lean_dec_ref(v_policy_3004_);
lean_dec_ref(v_a_3003_);
v_a_3053_ = lean_ctor_get(v___y_3051_, 0);
v_isSharedCheck_3060_ = !lean_is_exclusive(v___y_3051_);
if (v_isSharedCheck_3060_ == 0)
{
v___x_3055_ = v___y_3051_;
v_isShared_3056_ = v_isSharedCheck_3060_;
goto v_resetjp_3054_;
}
else
{
lean_inc(v_a_3053_);
lean_dec(v___y_3051_);
v___x_3055_ = lean_box(0);
v_isShared_3056_ = v_isSharedCheck_3060_;
goto v_resetjp_3054_;
}
v_resetjp_3054_:
{
lean_object* v___x_3058_; 
if (v_isShared_3056_ == 0)
{
v___x_3058_ = v___x_3055_;
goto v_reusejp_3057_;
}
else
{
lean_object* v_reuseFailAlloc_3059_; 
v_reuseFailAlloc_3059_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3059_, 0, v_a_3053_);
v___x_3058_ = v_reuseFailAlloc_3059_;
goto v_reusejp_3057_;
}
v_reusejp_3057_:
{
return v___x_3058_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1___boxed(lean_object* v_a_3071_, lean_object* v_policy_3072_, lean_object* v_sz_3073_, lean_object* v_i_3074_, lean_object* v_bs_3075_, lean_object* v___y_3076_, lean_object* v___y_3077_, lean_object* v___y_3078_, lean_object* v___y_3079_, lean_object* v___y_3080_){
_start:
{
size_t v_sz_boxed_3081_; size_t v_i_boxed_3082_; lean_object* v_res_3083_; 
v_sz_boxed_3081_ = lean_unbox_usize(v_sz_3073_);
lean_dec(v_sz_3073_);
v_i_boxed_3082_ = lean_unbox_usize(v_i_3074_);
lean_dec(v_i_3074_);
v_res_3083_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1(v_a_3071_, v_policy_3072_, v_sz_boxed_3081_, v_i_boxed_3082_, v_bs_3075_, v___y_3076_, v___y_3077_, v___y_3078_, v___y_3079_);
lean_dec(v___y_3079_);
lean_dec_ref(v___y_3078_);
lean_dec(v___y_3077_);
lean_dec_ref(v___y_3076_);
return v_res_3083_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1(lean_object* v_policy_3084_, lean_object* v_a_3085_, size_t v_sz_3086_, size_t v_i_3087_, lean_object* v_bs_3088_, lean_object* v___y_3089_, lean_object* v___y_3090_, lean_object* v___y_3091_, lean_object* v___y_3092_){
_start:
{
uint8_t v___x_3094_; 
v___x_3094_ = lean_usize_dec_lt(v_i_3087_, v_sz_3086_);
if (v___x_3094_ == 0)
{
lean_object* v___x_3095_; 
lean_dec_ref(v_a_3085_);
lean_dec_ref(v_policy_3084_);
v___x_3095_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3095_, 0, v_bs_3088_);
return v___x_3095_;
}
else
{
lean_object* v_v_3096_; lean_object* v_fst_3097_; lean_object* v_snd_3098_; lean_object* v___x_3099_; lean_object* v_bs_x27_3100_; lean_object* v_a_3102_; lean_object* v_a_3108_; lean_object* v___y_3132_; lean_object* v___x_3142_; lean_object* v___x_3143_; uint8_t v___x_3144_; 
v_v_3096_ = lean_array_uget_borrowed(v_bs_3088_, v_i_3087_);
v_fst_3097_ = lean_ctor_get(v_v_3096_, 0);
lean_inc(v_fst_3097_);
v_snd_3098_ = lean_ctor_get(v_v_3096_, 1);
lean_inc(v_snd_3098_);
v___x_3099_ = lean_unsigned_to_nat(0u);
v_bs_x27_3100_ = lean_array_uset(v_bs_3088_, v_i_3087_, v___x_3099_);
v___x_3142_ = lean_array_get_size(v_snd_3098_);
v___x_3143_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___lam__0___closed__0));
v___x_3144_ = lean_nat_dec_lt(v___x_3099_, v___x_3142_);
if (v___x_3144_ == 0)
{
lean_dec(v_snd_3098_);
v_a_3108_ = v___x_3143_;
goto v___jp_3107_;
}
else
{
uint8_t v___x_3145_; 
v___x_3145_ = lean_nat_dec_le(v___x_3142_, v___x_3142_);
if (v___x_3145_ == 0)
{
if (v___x_3144_ == 0)
{
lean_dec(v_snd_3098_);
v_a_3108_ = v___x_3143_;
goto v___jp_3107_;
}
else
{
size_t v___x_3146_; size_t v___x_3147_; lean_object* v___x_3148_; 
v___x_3146_ = ((size_t)0ULL);
v___x_3147_ = lean_usize_of_nat(v___x_3142_);
lean_inc(v_fst_3097_);
lean_inc_ref(v_policy_3084_);
v___x_3148_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(v_policy_3084_, v_fst_3097_, v_snd_3098_, v___x_3146_, v___x_3147_, v___x_3143_, v___y_3089_, v___y_3090_, v___y_3091_, v___y_3092_);
lean_dec(v_snd_3098_);
v___y_3132_ = v___x_3148_;
goto v___jp_3131_;
}
}
else
{
size_t v___x_3149_; size_t v___x_3150_; lean_object* v___x_3151_; 
v___x_3149_ = ((size_t)0ULL);
v___x_3150_ = lean_usize_of_nat(v___x_3142_);
lean_inc(v_fst_3097_);
lean_inc_ref(v_policy_3084_);
v___x_3151_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_judgeAll_spec__0(v_policy_3084_, v_fst_3097_, v_snd_3098_, v___x_3149_, v___x_3150_, v___x_3143_, v___y_3089_, v___y_3090_, v___y_3091_, v___y_3092_);
lean_dec(v_snd_3098_);
v___y_3132_ = v___x_3151_;
goto v___jp_3131_;
}
}
v___jp_3101_:
{
size_t v___x_3103_; size_t v___x_3104_; lean_object* v___x_3105_; lean_object* v___x_3106_; 
v___x_3103_ = ((size_t)1ULL);
v___x_3104_ = lean_usize_add(v_i_3087_, v___x_3103_);
v___x_3105_ = lean_array_uset(v_bs_x27_3100_, v_i_3087_, v_a_3102_);
v___x_3106_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00__private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1_spec__1(v_a_3085_, v_policy_3084_, v_sz_3086_, v___x_3104_, v___x_3105_, v___y_3089_, v___y_3090_, v___y_3091_, v___y_3092_);
return v___x_3106_;
}
v___jp_3107_:
{
lean_object* v___x_3109_; 
lean_inc_ref(v_a_3085_);
v___x_3109_ = lp_leanfran_x2dcpp_Leanfran_Check_checkObligation(v_a_3085_, v_fst_3097_, v___y_3089_, v___y_3090_, v___y_3091_, v___y_3092_);
if (lean_obj_tag(v___x_3109_) == 0)
{
lean_object* v_a_3110_; lean_object* v_model_3111_; lean_object* v_obligation_3112_; lean_object* v_column_3113_; lean_object* v___x_3115_; uint8_t v_isShared_3116_; uint8_t v_isSharedCheck_3120_; 
v_a_3110_ = lean_ctor_get(v___x_3109_, 0);
lean_inc(v_a_3110_);
lean_dec_ref_known(v___x_3109_, 1);
v_model_3111_ = lean_ctor_get(v_a_3110_, 0);
v_obligation_3112_ = lean_ctor_get(v_a_3110_, 1);
v_column_3113_ = lean_ctor_get(v_a_3110_, 2);
v_isSharedCheck_3120_ = !lean_is_exclusive(v_a_3110_);
if (v_isSharedCheck_3120_ == 0)
{
lean_object* v_unused_3121_; 
v_unused_3121_ = lean_ctor_get(v_a_3110_, 3);
lean_dec(v_unused_3121_);
v___x_3115_ = v_a_3110_;
v_isShared_3116_ = v_isSharedCheck_3120_;
goto v_resetjp_3114_;
}
else
{
lean_inc(v_column_3113_);
lean_inc(v_obligation_3112_);
lean_inc(v_model_3111_);
lean_dec(v_a_3110_);
v___x_3115_ = lean_box(0);
v_isShared_3116_ = v_isSharedCheck_3120_;
goto v_resetjp_3114_;
}
v_resetjp_3114_:
{
lean_object* v___x_3118_; 
if (v_isShared_3116_ == 0)
{
lean_ctor_set(v___x_3115_, 3, v_a_3108_);
v___x_3118_ = v___x_3115_;
goto v_reusejp_3117_;
}
else
{
lean_object* v_reuseFailAlloc_3119_; 
v_reuseFailAlloc_3119_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_3119_, 0, v_model_3111_);
lean_ctor_set(v_reuseFailAlloc_3119_, 1, v_obligation_3112_);
lean_ctor_set(v_reuseFailAlloc_3119_, 2, v_column_3113_);
lean_ctor_set(v_reuseFailAlloc_3119_, 3, v_a_3108_);
v___x_3118_ = v_reuseFailAlloc_3119_;
goto v_reusejp_3117_;
}
v_reusejp_3117_:
{
v_a_3102_ = v___x_3118_;
goto v___jp_3101_;
}
}
}
else
{
lean_dec_ref(v_a_3108_);
if (lean_obj_tag(v___x_3109_) == 0)
{
lean_object* v_a_3122_; 
v_a_3122_ = lean_ctor_get(v___x_3109_, 0);
lean_inc(v_a_3122_);
lean_dec_ref_known(v___x_3109_, 1);
v_a_3102_ = v_a_3122_;
goto v___jp_3101_;
}
else
{
lean_object* v_a_3123_; lean_object* v___x_3125_; uint8_t v_isShared_3126_; uint8_t v_isSharedCheck_3130_; 
lean_dec_ref(v_bs_x27_3100_);
lean_dec_ref(v_a_3085_);
lean_dec_ref(v_policy_3084_);
v_a_3123_ = lean_ctor_get(v___x_3109_, 0);
v_isSharedCheck_3130_ = !lean_is_exclusive(v___x_3109_);
if (v_isSharedCheck_3130_ == 0)
{
v___x_3125_ = v___x_3109_;
v_isShared_3126_ = v_isSharedCheck_3130_;
goto v_resetjp_3124_;
}
else
{
lean_inc(v_a_3123_);
lean_dec(v___x_3109_);
v___x_3125_ = lean_box(0);
v_isShared_3126_ = v_isSharedCheck_3130_;
goto v_resetjp_3124_;
}
v_resetjp_3124_:
{
lean_object* v___x_3128_; 
if (v_isShared_3126_ == 0)
{
v___x_3128_ = v___x_3125_;
goto v_reusejp_3127_;
}
else
{
lean_object* v_reuseFailAlloc_3129_; 
v_reuseFailAlloc_3129_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3129_, 0, v_a_3123_);
v___x_3128_ = v_reuseFailAlloc_3129_;
goto v_reusejp_3127_;
}
v_reusejp_3127_:
{
return v___x_3128_;
}
}
}
}
}
v___jp_3131_:
{
if (lean_obj_tag(v___y_3132_) == 0)
{
lean_object* v_a_3133_; 
v_a_3133_ = lean_ctor_get(v___y_3132_, 0);
lean_inc(v_a_3133_);
lean_dec_ref_known(v___y_3132_, 1);
v_a_3108_ = v_a_3133_;
goto v___jp_3107_;
}
else
{
lean_object* v_a_3134_; lean_object* v___x_3136_; uint8_t v_isShared_3137_; uint8_t v_isSharedCheck_3141_; 
lean_dec_ref(v_bs_x27_3100_);
lean_dec(v_fst_3097_);
lean_dec_ref(v_a_3085_);
lean_dec_ref(v_policy_3084_);
v_a_3134_ = lean_ctor_get(v___y_3132_, 0);
v_isSharedCheck_3141_ = !lean_is_exclusive(v___y_3132_);
if (v_isSharedCheck_3141_ == 0)
{
v___x_3136_ = v___y_3132_;
v_isShared_3137_ = v_isSharedCheck_3141_;
goto v_resetjp_3135_;
}
else
{
lean_inc(v_a_3134_);
lean_dec(v___y_3132_);
v___x_3136_ = lean_box(0);
v_isShared_3137_ = v_isSharedCheck_3141_;
goto v_resetjp_3135_;
}
v_resetjp_3135_:
{
lean_object* v___x_3139_; 
if (v_isShared_3137_ == 0)
{
v___x_3139_ = v___x_3136_;
goto v_reusejp_3138_;
}
else
{
lean_object* v_reuseFailAlloc_3140_; 
v_reuseFailAlloc_3140_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3140_, 0, v_a_3134_);
v___x_3139_ = v_reuseFailAlloc_3140_;
goto v_reusejp_3138_;
}
v_reusejp_3138_:
{
return v___x_3139_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1___boxed(lean_object* v_policy_3152_, lean_object* v_a_3153_, lean_object* v_sz_3154_, lean_object* v_i_3155_, lean_object* v_bs_3156_, lean_object* v___y_3157_, lean_object* v___y_3158_, lean_object* v___y_3159_, lean_object* v___y_3160_, lean_object* v___y_3161_){
_start:
{
size_t v_sz_boxed_3162_; size_t v_i_boxed_3163_; lean_object* v_res_3164_; 
v_sz_boxed_3162_ = lean_unbox_usize(v_sz_3154_);
lean_dec(v_sz_3154_);
v_i_boxed_3163_ = lean_unbox_usize(v_i_3155_);
lean_dec(v_i_3155_);
v_res_3164_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1(v_policy_3152_, v_a_3153_, v_sz_boxed_3162_, v_i_boxed_3163_, v_bs_3156_, v___y_3157_, v___y_3158_, v___y_3159_, v___y_3160_);
lean_dec(v___y_3160_);
lean_dec_ref(v___y_3159_);
lean_dec(v___y_3158_);
lean_dec_ref(v___y_3157_);
return v_res_3164_;
}
}
static uint64_t _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2(void){
_start:
{
lean_object* v___x_3172_; uint64_t v___x_3173_; 
v___x_3172_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__1));
v___x_3173_ = l___private_Lean_Meta_Basic_0__Lean_Meta_Config_toKey(v___x_3172_);
return v___x_3173_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3(void){
_start:
{
uint64_t v___x_3174_; lean_object* v___x_3175_; lean_object* v___x_3176_; 
v___x_3174_ = lean_uint64_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__2);
v___x_3175_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__1));
v___x_3176_ = lean_alloc_ctor(0, 1, 8);
lean_ctor_set(v___x_3176_, 0, v___x_3175_);
lean_ctor_set_uint64(v___x_3176_, sizeof(void*)*1, v___x_3174_);
return v___x_3176_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4(void){
_start:
{
lean_object* v___x_3177_; 
v___x_3177_ = l_Lean_PersistentHashMap_mkEmptyEntriesArray___redArg();
return v___x_3177_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5(void){
_start:
{
lean_object* v___x_3178_; lean_object* v___x_3179_; 
v___x_3178_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__4);
v___x_3179_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3179_, 0, v___x_3178_);
return v___x_3179_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6(void){
_start:
{
lean_object* v___x_3180_; lean_object* v___x_3181_; lean_object* v___x_3182_; 
v___x_3180_ = lean_unsigned_to_nat(32u);
v___x_3181_ = lean_mk_empty_array_with_capacity(v___x_3180_);
v___x_3182_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3182_, 0, v___x_3181_);
return v___x_3182_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7(void){
_start:
{
size_t v___x_3183_; lean_object* v___x_3184_; lean_object* v___x_3185_; lean_object* v___x_3186_; lean_object* v___x_3187_; lean_object* v___x_3188_; 
v___x_3183_ = ((size_t)5ULL);
v___x_3184_ = lean_unsigned_to_nat(0u);
v___x_3185_ = lean_unsigned_to_nat(32u);
v___x_3186_ = lean_mk_empty_array_with_capacity(v___x_3185_);
v___x_3187_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__6);
v___x_3188_ = lean_alloc_ctor(0, 4, sizeof(size_t)*1);
lean_ctor_set(v___x_3188_, 0, v___x_3187_);
lean_ctor_set(v___x_3188_, 1, v___x_3186_);
lean_ctor_set(v___x_3188_, 2, v___x_3184_);
lean_ctor_set(v___x_3188_, 3, v___x_3184_);
lean_ctor_set_usize(v___x_3188_, 4, v___x_3183_);
return v___x_3188_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8(void){
_start:
{
lean_object* v___x_3189_; lean_object* v___x_3190_; lean_object* v___x_3191_; lean_object* v___x_3192_; 
v___x_3189_ = lean_box(1);
v___x_3190_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7);
v___x_3191_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3192_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_3192_, 0, v___x_3191_);
lean_ctor_set(v___x_3192_, 1, v___x_3190_);
lean_ctor_set(v___x_3192_, 2, v___x_3189_);
return v___x_3192_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10(void){
_start:
{
uint8_t v___x_3195_; lean_object* v___x_3196_; lean_object* v___x_3197_; lean_object* v___x_3198_; lean_object* v___x_3199_; lean_object* v___x_3200_; uint8_t v___x_3201_; lean_object* v___x_3202_; lean_object* v___x_3203_; 
v___x_3195_ = 1;
v___x_3196_ = lean_unsigned_to_nat(0u);
v___x_3197_ = lean_box(0);
v___x_3198_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9));
v___x_3199_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__8);
v___x_3200_ = lean_box(1);
v___x_3201_ = 0;
v___x_3202_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__3);
v___x_3203_ = lean_alloc_ctor(0, 7, 4);
lean_ctor_set(v___x_3203_, 0, v___x_3202_);
lean_ctor_set(v___x_3203_, 1, v___x_3200_);
lean_ctor_set(v___x_3203_, 2, v___x_3199_);
lean_ctor_set(v___x_3203_, 3, v___x_3198_);
lean_ctor_set(v___x_3203_, 4, v___x_3197_);
lean_ctor_set(v___x_3203_, 5, v___x_3196_);
lean_ctor_set(v___x_3203_, 6, v___x_3197_);
lean_ctor_set_uint8(v___x_3203_, sizeof(void*)*7, v___x_3201_);
lean_ctor_set_uint8(v___x_3203_, sizeof(void*)*7 + 1, v___x_3201_);
lean_ctor_set_uint8(v___x_3203_, sizeof(void*)*7 + 2, v___x_3201_);
lean_ctor_set_uint8(v___x_3203_, sizeof(void*)*7 + 3, v___x_3195_);
return v___x_3203_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11(void){
_start:
{
lean_object* v___x_3204_; lean_object* v___x_3205_; lean_object* v___x_3206_; 
v___x_3204_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3205_ = lean_unsigned_to_nat(0u);
v___x_3206_ = lean_alloc_ctor(0, 11, 0);
lean_ctor_set(v___x_3206_, 0, v___x_3205_);
lean_ctor_set(v___x_3206_, 1, v___x_3205_);
lean_ctor_set(v___x_3206_, 2, v___x_3205_);
lean_ctor_set(v___x_3206_, 3, v___x_3205_);
lean_ctor_set(v___x_3206_, 4, v___x_3204_);
lean_ctor_set(v___x_3206_, 5, v___x_3204_);
lean_ctor_set(v___x_3206_, 6, v___x_3204_);
lean_ctor_set(v___x_3206_, 7, v___x_3204_);
lean_ctor_set(v___x_3206_, 8, v___x_3204_);
lean_ctor_set(v___x_3206_, 9, v___x_3204_);
lean_ctor_set(v___x_3206_, 10, v___x_3204_);
return v___x_3206_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12(void){
_start:
{
lean_object* v___x_3207_; lean_object* v___x_3208_; 
v___x_3207_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3208_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v___x_3208_, 0, v___x_3207_);
lean_ctor_set(v___x_3208_, 1, v___x_3207_);
lean_ctor_set(v___x_3208_, 2, v___x_3207_);
lean_ctor_set(v___x_3208_, 3, v___x_3207_);
lean_ctor_set(v___x_3208_, 4, v___x_3207_);
lean_ctor_set(v___x_3208_, 5, v___x_3207_);
return v___x_3208_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13(void){
_start:
{
lean_object* v___x_3209_; lean_object* v___x_3210_; 
v___x_3209_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3210_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_3210_, 0, v___x_3209_);
lean_ctor_set(v___x_3210_, 1, v___x_3209_);
lean_ctor_set(v___x_3210_, 2, v___x_3209_);
lean_ctor_set(v___x_3210_, 3, v___x_3209_);
lean_ctor_set(v___x_3210_, 4, v___x_3209_);
return v___x_3210_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14(void){
_start:
{
lean_object* v___x_3211_; lean_object* v___x_3212_; lean_object* v___x_3213_; lean_object* v___x_3214_; lean_object* v___x_3215_; lean_object* v___x_3216_; 
v___x_3211_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__13);
v___x_3212_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7);
v___x_3213_ = lean_box(1);
v___x_3214_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__12);
v___x_3215_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__11);
v___x_3216_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_3216_, 0, v___x_3215_);
lean_ctor_set(v___x_3216_, 1, v___x_3214_);
lean_ctor_set(v___x_3216_, 2, v___x_3213_);
lean_ctor_set(v___x_3216_, 3, v___x_3212_);
lean_ctor_set(v___x_3216_, 4, v___x_3211_);
return v___x_3216_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19(void){
_start:
{
lean_object* v___x_3227_; uint64_t v___x_3228_; lean_object* v___x_3229_; 
v___x_3227_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7);
v___x_3228_ = 0ULL;
v___x_3229_ = lean_alloc_ctor(0, 1, 8);
lean_ctor_set(v___x_3229_, 0, v___x_3227_);
lean_ctor_set_uint64(v___x_3229_, sizeof(void*)*1, v___x_3228_);
return v___x_3229_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20(void){
_start:
{
lean_object* v___x_3230_; lean_object* v___x_3231_; 
v___x_3230_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3231_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3231_, 0, v___x_3230_);
lean_ctor_set(v___x_3231_, 1, v___x_3230_);
return v___x_3231_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21(void){
_start:
{
lean_object* v___x_3232_; lean_object* v___x_3233_; lean_object* v___x_3234_; 
v___x_3232_ = lean_box(1);
v___x_3233_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7);
v___x_3234_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_3234_, 0, v___x_3233_);
lean_ctor_set(v___x_3234_, 1, v___x_3233_);
lean_ctor_set(v___x_3234_, 2, v___x_3232_);
return v___x_3234_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22(void){
_start:
{
lean_object* v___x_3235_; lean_object* v___x_3236_; uint8_t v___x_3237_; lean_object* v___x_3238_; 
v___x_3235_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__7);
v___x_3236_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__5);
v___x_3237_ = 1;
v___x_3238_ = lean_alloc_ctor(0, 3, 1);
lean_ctor_set(v___x_3238_, 0, v___x_3236_);
lean_ctor_set(v___x_3238_, 1, v___x_3236_);
lean_ctor_set(v___x_3238_, 2, v___x_3235_);
lean_ctor_set_uint8(v___x_3238_, sizeof(void*)*3, v___x_3237_);
return v___x_3238_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23(void){
_start:
{
lean_object* v___x_3239_; lean_object* v___x_3240_; uint8_t v___x_3241_; 
v___x_3239_ = l_Lean_diagnostics;
v___x_3240_ = l_Lean_Options_empty;
v___x_3241_ = l_Lean_Option_get___at___00Lean_logAt___at___00Lean_logErrorAt___at___00Lean_Elab_Do_DoElemCont_ensureHasTypeAt_spec__0_spec__0_spec__1(v___x_3240_, v___x_3239_);
return v___x_3241_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24(void){
_start:
{
lean_object* v___x_3242_; lean_object* v___x_3243_; lean_object* v___x_3244_; 
v___x_3242_ = l_Lean_maxRecDepth;
v___x_3243_ = l_Lean_Options_empty;
v___x_3244_ = l_Lean_Option_get___at___00__private_Lean_Language_Lean_0__Lean_Language_Lean_process_parseCmd_spec__3(v___x_3243_, v___x_3242_);
return v___x_3244_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll(lean_object* v_policy_3248_, lean_object* v_sysroot_3249_, lean_object* v_env_3250_, lean_object* v_refs_3251_, lean_object* v_rejected_3252_){
_start:
{
lean_object* v_a_3255_; lean_object* v___x_3258_; 
lean_inc_ref(v_policy_3248_);
v___x_3258_ = lp_leanfran_x2dcpp_Leanfran_Check_Judge_new(v_policy_3248_, v_sysroot_3249_, v_env_3250_, v_rejected_3252_);
if (lean_obj_tag(v___x_3258_) == 0)
{
lean_object* v_a_3259_; lean_object* v___x_3261_; uint8_t v_isShared_3262_; uint8_t v_isSharedCheck_3356_; 
v_a_3259_ = lean_ctor_get(v___x_3258_, 0);
v_isSharedCheck_3356_ = !lean_is_exclusive(v___x_3258_);
if (v_isSharedCheck_3356_ == 0)
{
v___x_3261_ = v___x_3258_;
v_isShared_3262_ = v_isSharedCheck_3356_;
goto v_resetjp_3260_;
}
else
{
lean_inc(v_a_3259_);
lean_dec(v___x_3258_);
v___x_3261_ = lean_box(0);
v_isShared_3262_ = v_isSharedCheck_3356_;
goto v_resetjp_3260_;
}
v_resetjp_3260_:
{
lean_object* v___x_3263_; lean_object* v___x_3264_; lean_object* v___x_3265_; lean_object* v___x_3266_; lean_object* v___x_3267_; lean_object* v___x_3268_; lean_object* v___x_3269_; lean_object* v___x_3270_; lean_object* v___x_3271_; uint8_t v___x_3272_; lean_object* v___x_3273_; lean_object* v___x_3274_; uint8_t v___x_3275_; lean_object* v___x_3276_; lean_object* v___x_3277_; lean_object* v___x_3278_; lean_object* v___x_3279_; lean_object* v___x_3280_; lean_object* v___x_3281_; lean_object* v___x_3282_; lean_object* v___x_3283_; lean_object* v___x_3284_; lean_object* v___x_3285_; lean_object* v___x_3286_; lean_object* v___x_3287_; lean_object* v___x_3288_; lean_object* v_a_3290_; lean_object* v___x_3295_; lean_object* v___x_3296_; uint8_t v___x_3297_; lean_object* v___y_3299_; lean_object* v___x_3332_; uint8_t v___y_3334_; lean_object* v_env_3354_; uint8_t v___x_3355_; 
v___x_3263_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__0));
v___x_3264_ = l_Lean_instInhabitedFileMap_default;
v___x_3265_ = l_Lean_Options_empty;
v___x_3266_ = lean_box(0);
v___x_3267_ = lean_box(0);
v___x_3268_ = lean_unsigned_to_nat(0u);
v___x_3269_ = lean_unsigned_to_nat(1u);
v___x_3270_ = lean_box(0);
v___x_3271_ = lean_box(0);
v___x_3272_ = 0;
lean_inc_ref(v_refs_3251_);
lean_inc_ref(v_env_3250_);
v___x_3273_ = lp_leanfran_x2dcpp_Leanfran_Check_replaceable(v_env_3250_, v_refs_3251_);
v___x_3274_ = l_Array_zip___redArg(v_refs_3251_, v___x_3273_);
lean_dec_ref(v___x_3273_);
lean_dec_ref(v_refs_3251_);
v___x_3275_ = 1;
v___x_3276_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9));
v___x_3277_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10);
v___x_3278_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14);
v___x_3279_ = lean_unsigned_to_nat(2u);
v___x_3280_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__17));
v___x_3281_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__18));
v___x_3282_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19);
v___x_3283_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20);
v___x_3284_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21);
v___x_3285_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22);
v___x_3286_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_3286_, 0, v_env_3250_);
lean_ctor_set(v___x_3286_, 1, v___x_3279_);
lean_ctor_set(v___x_3286_, 2, v___x_3280_);
lean_ctor_set(v___x_3286_, 3, v___x_3281_);
lean_ctor_set(v___x_3286_, 4, v___x_3282_);
lean_ctor_set(v___x_3286_, 5, v___x_3283_);
lean_ctor_set(v___x_3286_, 6, v___x_3284_);
lean_ctor_set(v___x_3286_, 7, v___x_3285_);
lean_ctor_set(v___x_3286_, 8, v___x_3276_);
v___x_3287_ = lean_io_get_num_heartbeats();
v___x_3288_ = lean_st_mk_ref(v___x_3286_);
v___x_3295_ = l_Lean_inheritedTraceOptions;
v___x_3296_ = lean_st_ref_get(v___x_3295_);
v___x_3297_ = lean_uint8_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23);
v___x_3332_ = lean_st_ref_get(v___x_3288_);
v_env_3354_ = lean_ctor_get(v___x_3332_, 0);
lean_inc_ref(v_env_3354_);
lean_dec(v___x_3332_);
v___x_3355_ = l_Lean_Kernel_isDiagnosticsEnabled(v_env_3354_);
lean_dec_ref(v_env_3354_);
if (v___x_3297_ == 0)
{
if (v___x_3355_ == 0)
{
lean_inc(v___x_3288_);
v___y_3299_ = v___x_3288_;
goto v___jp_3298_;
}
else
{
v___y_3334_ = v___x_3297_;
goto v___jp_3333_;
}
}
else
{
v___y_3334_ = v___x_3355_;
goto v___jp_3333_;
}
v___jp_3289_:
{
lean_object* v___x_3291_; lean_object* v___x_3293_; 
v___x_3291_ = lean_st_ref_get(v___x_3288_);
lean_dec(v___x_3288_);
lean_dec(v___x_3291_);
if (v_isShared_3262_ == 0)
{
lean_ctor_set(v___x_3261_, 0, v_a_3290_);
v___x_3293_ = v___x_3261_;
goto v_reusejp_3292_;
}
else
{
lean_object* v_reuseFailAlloc_3294_; 
v_reuseFailAlloc_3294_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3294_, 0, v_a_3290_);
v___x_3293_ = v_reuseFailAlloc_3294_;
goto v_reusejp_3292_;
}
v_reusejp_3292_:
{
return v___x_3293_;
}
}
v___jp_3298_:
{
lean_object* v___x_3300_; lean_object* v___x_3301_; lean_object* v___x_3302_; lean_object* v___x_3303_; size_t v_sz_3304_; size_t v___x_3305_; lean_object* v___x_3306_; 
v___x_3300_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24);
v___x_3301_ = lean_alloc_ctor(0, 12, 0);
lean_ctor_set(v___x_3301_, 0, v___x_3263_);
lean_ctor_set(v___x_3301_, 1, v___x_3264_);
lean_ctor_set(v___x_3301_, 2, v___x_3265_);
lean_ctor_set(v___x_3301_, 3, v___x_3300_);
lean_ctor_set(v___x_3301_, 4, v___x_3266_);
lean_ctor_set(v___x_3301_, 5, v___x_3267_);
lean_ctor_set(v___x_3301_, 6, v___x_3287_);
lean_ctor_set(v___x_3301_, 7, v___x_3268_);
lean_ctor_set(v___x_3301_, 8, v___x_3266_);
lean_ctor_set(v___x_3301_, 9, v___x_3269_);
lean_ctor_set(v___x_3301_, 10, v___x_3270_);
lean_ctor_set(v___x_3301_, 11, v___x_3296_);
v___x_3302_ = lean_alloc_ctor(0, 3, 2);
lean_ctor_set(v___x_3302_, 0, v___x_3301_);
lean_ctor_set(v___x_3302_, 1, v___x_3268_);
lean_ctor_set(v___x_3302_, 2, v___x_3271_);
lean_ctor_set_uint8(v___x_3302_, sizeof(void*)*3, v___x_3297_);
lean_ctor_set_uint8(v___x_3302_, sizeof(void*)*3 + 1, v___x_3272_);
v___x_3303_ = lean_st_mk_ref(v___x_3278_);
v_sz_3304_ = lean_array_size(v___x_3274_);
v___x_3305_ = ((size_t)0ULL);
v___x_3306_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_judgeAll_spec__1(v_policy_3248_, v_a_3259_, v_sz_3304_, v___x_3305_, v___x_3274_, v___x_3277_, v___x_3303_, v___x_3302_, v___y_3299_);
lean_dec(v___y_3299_);
lean_dec_ref_known(v___x_3302_, 3);
if (lean_obj_tag(v___x_3306_) == 0)
{
lean_object* v_a_3307_; lean_object* v___x_3308_; 
v_a_3307_ = lean_ctor_get(v___x_3306_, 0);
lean_inc(v_a_3307_);
lean_dec_ref_known(v___x_3306_, 1);
v___x_3308_ = lean_st_ref_get(v___x_3303_);
lean_dec(v___x_3303_);
lean_dec(v___x_3308_);
v_a_3290_ = v_a_3307_;
goto v___jp_3289_;
}
else
{
lean_dec(v___x_3303_);
if (lean_obj_tag(v___x_3306_) == 0)
{
lean_object* v_a_3309_; 
v_a_3309_ = lean_ctor_get(v___x_3306_, 0);
lean_inc(v_a_3309_);
lean_dec_ref_known(v___x_3306_, 1);
v_a_3290_ = v_a_3309_;
goto v___jp_3289_;
}
else
{
lean_object* v_a_3310_; lean_object* v___x_3312_; uint8_t v_isShared_3313_; uint8_t v_isSharedCheck_3331_; 
lean_dec(v___x_3288_);
lean_del_object(v___x_3261_);
v_a_3310_ = lean_ctor_get(v___x_3306_, 0);
v_isSharedCheck_3331_ = !lean_is_exclusive(v___x_3306_);
if (v_isSharedCheck_3331_ == 0)
{
v___x_3312_ = v___x_3306_;
v_isShared_3313_ = v_isSharedCheck_3331_;
goto v_resetjp_3311_;
}
else
{
lean_inc(v_a_3310_);
lean_dec(v___x_3306_);
v___x_3312_ = lean_box(0);
v_isShared_3313_ = v_isSharedCheck_3331_;
goto v_resetjp_3311_;
}
v_resetjp_3311_:
{
if (lean_obj_tag(v_a_3310_) == 0)
{
lean_object* v_msg_3314_; lean_object* v___x_3315_; lean_object* v___x_3316_; lean_object* v___x_3318_; 
v_msg_3314_ = lean_ctor_get(v_a_3310_, 1);
lean_inc_ref(v_msg_3314_);
lean_dec_ref_known(v_a_3310_, 2);
v___x_3315_ = l_Lean_MessageData_toString(v_msg_3314_);
v___x_3316_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_3316_, 0, v___x_3315_);
if (v_isShared_3313_ == 0)
{
lean_ctor_set(v___x_3312_, 0, v___x_3316_);
v___x_3318_ = v___x_3312_;
goto v_reusejp_3317_;
}
else
{
lean_object* v_reuseFailAlloc_3319_; 
v_reuseFailAlloc_3319_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3319_, 0, v___x_3316_);
v___x_3318_ = v_reuseFailAlloc_3319_;
goto v_reusejp_3317_;
}
v_reusejp_3317_:
{
return v___x_3318_;
}
}
else
{
lean_object* v_id_3320_; lean_object* v___x_3321_; 
lean_del_object(v___x_3312_);
v_id_3320_ = lean_ctor_get(v_a_3310_, 0);
lean_inc(v_id_3320_);
lean_dec_ref_known(v_a_3310_, 2);
v___x_3321_ = l_Lean_InternalExceptionId_getName(v_id_3320_);
if (lean_obj_tag(v___x_3321_) == 0)
{
lean_object* v_a_3322_; lean_object* v___x_3323_; lean_object* v___x_3324_; lean_object* v___x_3325_; 
lean_dec(v_id_3320_);
v_a_3322_ = lean_ctor_get(v___x_3321_, 0);
lean_inc(v_a_3322_);
lean_dec_ref_known(v___x_3321_, 1);
v___x_3323_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__25));
v___x_3324_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_a_3322_, v___x_3275_);
v___x_3325_ = lean_string_append(v___x_3323_, v___x_3324_);
lean_dec_ref(v___x_3324_);
v_a_3255_ = v___x_3325_;
goto v___jp_3254_;
}
else
{
lean_object* v___x_3326_; lean_object* v___x_3327_; lean_object* v___x_3328_; lean_object* v___x_3329_; lean_object* v___x_3330_; 
lean_dec_ref_known(v___x_3321_, 1);
v___x_3326_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__26));
v___x_3327_ = l_Nat_reprFast(v_id_3320_);
v___x_3328_ = lean_string_append(v___x_3326_, v___x_3327_);
lean_dec_ref(v___x_3327_);
v___x_3329_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__27));
v___x_3330_ = lean_string_append(v___x_3328_, v___x_3329_);
v_a_3255_ = v___x_3330_;
goto v___jp_3254_;
}
}
}
}
}
}
v___jp_3333_:
{
if (v___y_3334_ == 0)
{
lean_object* v___x_3335_; lean_object* v_env_3336_; lean_object* v_nextMacroScope_3337_; lean_object* v_ngen_3338_; lean_object* v_auxDeclNGen_3339_; lean_object* v_traceState_3340_; lean_object* v_messages_3341_; lean_object* v_infoState_3342_; lean_object* v_snapshotTasks_3343_; lean_object* v___x_3345_; uint8_t v_isShared_3346_; uint8_t v_isSharedCheck_3352_; 
v___x_3335_ = lean_st_ref_take(v___x_3288_);
v_env_3336_ = lean_ctor_get(v___x_3335_, 0);
v_nextMacroScope_3337_ = lean_ctor_get(v___x_3335_, 1);
v_ngen_3338_ = lean_ctor_get(v___x_3335_, 2);
v_auxDeclNGen_3339_ = lean_ctor_get(v___x_3335_, 3);
v_traceState_3340_ = lean_ctor_get(v___x_3335_, 4);
v_messages_3341_ = lean_ctor_get(v___x_3335_, 6);
v_infoState_3342_ = lean_ctor_get(v___x_3335_, 7);
v_snapshotTasks_3343_ = lean_ctor_get(v___x_3335_, 8);
v_isSharedCheck_3352_ = !lean_is_exclusive(v___x_3335_);
if (v_isSharedCheck_3352_ == 0)
{
lean_object* v_unused_3353_; 
v_unused_3353_ = lean_ctor_get(v___x_3335_, 5);
lean_dec(v_unused_3353_);
v___x_3345_ = v___x_3335_;
v_isShared_3346_ = v_isSharedCheck_3352_;
goto v_resetjp_3344_;
}
else
{
lean_inc(v_snapshotTasks_3343_);
lean_inc(v_infoState_3342_);
lean_inc(v_messages_3341_);
lean_inc(v_traceState_3340_);
lean_inc(v_auxDeclNGen_3339_);
lean_inc(v_ngen_3338_);
lean_inc(v_nextMacroScope_3337_);
lean_inc(v_env_3336_);
lean_dec(v___x_3335_);
v___x_3345_ = lean_box(0);
v_isShared_3346_ = v_isSharedCheck_3352_;
goto v_resetjp_3344_;
}
v_resetjp_3344_:
{
lean_object* v___x_3347_; lean_object* v___x_3349_; 
v___x_3347_ = l_Lean_Kernel_enableDiag(v_env_3336_, v___x_3297_);
if (v_isShared_3346_ == 0)
{
lean_ctor_set(v___x_3345_, 5, v___x_3283_);
lean_ctor_set(v___x_3345_, 0, v___x_3347_);
v___x_3349_ = v___x_3345_;
goto v_reusejp_3348_;
}
else
{
lean_object* v_reuseFailAlloc_3351_; 
v_reuseFailAlloc_3351_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_3351_, 0, v___x_3347_);
lean_ctor_set(v_reuseFailAlloc_3351_, 1, v_nextMacroScope_3337_);
lean_ctor_set(v_reuseFailAlloc_3351_, 2, v_ngen_3338_);
lean_ctor_set(v_reuseFailAlloc_3351_, 3, v_auxDeclNGen_3339_);
lean_ctor_set(v_reuseFailAlloc_3351_, 4, v_traceState_3340_);
lean_ctor_set(v_reuseFailAlloc_3351_, 5, v___x_3283_);
lean_ctor_set(v_reuseFailAlloc_3351_, 6, v_messages_3341_);
lean_ctor_set(v_reuseFailAlloc_3351_, 7, v_infoState_3342_);
lean_ctor_set(v_reuseFailAlloc_3351_, 8, v_snapshotTasks_3343_);
v___x_3349_ = v_reuseFailAlloc_3351_;
goto v_reusejp_3348_;
}
v_reusejp_3348_:
{
lean_object* v___x_3350_; 
v___x_3350_ = lean_st_ref_put(v___x_3288_, v___x_3349_);
lean_inc(v___x_3288_);
v___y_3299_ = v___x_3288_;
goto v___jp_3298_;
}
}
}
else
{
lean_inc(v___x_3288_);
v___y_3299_ = v___x_3288_;
goto v___jp_3298_;
}
}
}
}
else
{
lean_object* v_a_3357_; lean_object* v___x_3359_; uint8_t v_isShared_3360_; uint8_t v_isSharedCheck_3364_; 
lean_dec_ref(v_refs_3251_);
lean_dec_ref(v_env_3250_);
lean_dec_ref(v_policy_3248_);
v_a_3357_ = lean_ctor_get(v___x_3258_, 0);
v_isSharedCheck_3364_ = !lean_is_exclusive(v___x_3258_);
if (v_isSharedCheck_3364_ == 0)
{
v___x_3359_ = v___x_3258_;
v_isShared_3360_ = v_isSharedCheck_3364_;
goto v_resetjp_3358_;
}
else
{
lean_inc(v_a_3357_);
lean_dec(v___x_3258_);
v___x_3359_ = lean_box(0);
v_isShared_3360_ = v_isSharedCheck_3364_;
goto v_resetjp_3358_;
}
v_resetjp_3358_:
{
lean_object* v___x_3362_; 
if (v_isShared_3360_ == 0)
{
v___x_3362_ = v___x_3359_;
goto v_reusejp_3361_;
}
else
{
lean_object* v_reuseFailAlloc_3363_; 
v_reuseFailAlloc_3363_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3363_, 0, v_a_3357_);
v___x_3362_ = v_reuseFailAlloc_3363_;
goto v_reusejp_3361_;
}
v_reusejp_3361_:
{
return v___x_3362_;
}
}
}
v___jp_3254_:
{
lean_object* v___x_3256_; lean_object* v___x_3257_; 
v___x_3256_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_3256_, 0, v_a_3255_);
v___x_3257_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3257_, 0, v___x_3256_);
return v___x_3257_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___boxed(lean_object* v_policy_3365_, lean_object* v_sysroot_3366_, lean_object* v_env_3367_, lean_object* v_refs_3368_, lean_object* v_rejected_3369_, lean_object* v_a_3370_){
_start:
{
lean_object* v_res_3371_; 
v_res_3371_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeAll(v_policy_3365_, v_sysroot_3366_, v_env_3367_, v_refs_3368_, v_rejected_3369_);
return v_res_3371_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0(size_t v_sz_3372_, size_t v_i_3373_, lean_object* v_bs_3374_){
_start:
{
uint8_t v___x_3375_; 
v___x_3375_ = lean_usize_dec_lt(v_i_3373_, v_sz_3372_);
if (v___x_3375_ == 0)
{
return v_bs_3374_;
}
else
{
lean_object* v_v_3376_; lean_object* v___x_3377_; lean_object* v_bs_x27_3378_; lean_object* v___x_3379_; size_t v___x_3380_; size_t v___x_3381_; lean_object* v___x_3382_; 
v_v_3376_ = lean_array_uget(v_bs_3374_, v_i_3373_);
v___x_3377_ = lean_unsigned_to_nat(0u);
v_bs_x27_3378_ = lean_array_uset(v_bs_3374_, v_i_3373_, v___x_3377_);
v___x_3379_ = l_String_toName(v_v_3376_);
v___x_3380_ = ((size_t)1ULL);
v___x_3381_ = lean_usize_add(v_i_3373_, v___x_3380_);
v___x_3382_ = lean_array_uset(v_bs_x27_3378_, v_i_3373_, v___x_3379_);
v_i_3373_ = v___x_3381_;
v_bs_3374_ = v___x_3382_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0___boxed(lean_object* v_sz_3384_, lean_object* v_i_3385_, lean_object* v_bs_3386_){
_start:
{
size_t v_sz_boxed_3387_; size_t v_i_boxed_3388_; lean_object* v_res_3389_; 
v_sz_boxed_3387_ = lean_unbox_usize(v_sz_3384_);
lean_dec(v_sz_3384_);
v_i_boxed_3388_ = lean_unbox_usize(v_i_3385_);
lean_dec(v_i_3385_);
v_res_3389_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0(v_sz_boxed_3387_, v_i_boxed_3388_, v_bs_3386_);
return v_res_3389_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1(size_t v_sz_3390_, size_t v_i_3391_, lean_object* v_bs_3392_){
_start:
{
uint8_t v___x_3393_; 
v___x_3393_ = lean_usize_dec_lt(v_i_3391_, v_sz_3390_);
if (v___x_3393_ == 0)
{
lean_object* v___x_3394_; 
v___x_3394_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3394_, 0, v_bs_3392_);
return v___x_3394_;
}
else
{
lean_object* v_v_3395_; lean_object* v___x_3396_; lean_object* v_bs_x27_3397_; lean_object* v_specs_3399_; lean_object* v___x_3431_; lean_object* v___x_3432_; 
v_v_3395_ = lean_array_uget(v_bs_3392_, v_i_3391_);
v___x_3396_ = lean_unsigned_to_nat(0u);
v_bs_x27_3397_ = lean_array_uset(v_bs_3392_, v_i_3391_, v___x_3396_);
v___x_3431_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12));
lean_inc(v_v_3395_);
v___x_3432_ = l_Lean_Json_getObjVal_x3f(v_v_3395_, v___x_3431_);
if (lean_obj_tag(v___x_3432_) == 0)
{
lean_object* v___x_3433_; 
lean_dec_ref_known(v___x_3432_, 1);
v___x_3433_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v_specs_3399_ = v___x_3433_;
goto v___jp_3398_;
}
else
{
lean_object* v_a_3434_; lean_object* v___x_3435_; 
v_a_3434_ = lean_ctor_get(v___x_3432_, 0);
lean_inc(v_a_3434_);
lean_dec_ref_known(v___x_3432_, 1);
v___x_3435_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Lean_Json_getObjValAs_x3f___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Module_readSummaries_spec__0_spec__0_spec__1(v_a_3434_);
if (lean_obj_tag(v___x_3435_) == 0)
{
lean_object* v_a_3436_; lean_object* v___x_3438_; uint8_t v_isShared_3439_; uint8_t v_isSharedCheck_3443_; 
lean_dec_ref(v_bs_x27_3397_);
lean_dec(v_v_3395_);
v_a_3436_ = lean_ctor_get(v___x_3435_, 0);
v_isSharedCheck_3443_ = !lean_is_exclusive(v___x_3435_);
if (v_isSharedCheck_3443_ == 0)
{
v___x_3438_ = v___x_3435_;
v_isShared_3439_ = v_isSharedCheck_3443_;
goto v_resetjp_3437_;
}
else
{
lean_inc(v_a_3436_);
lean_dec(v___x_3435_);
v___x_3438_ = lean_box(0);
v_isShared_3439_ = v_isSharedCheck_3443_;
goto v_resetjp_3437_;
}
v_resetjp_3437_:
{
lean_object* v___x_3441_; 
if (v_isShared_3439_ == 0)
{
v___x_3441_ = v___x_3438_;
goto v_reusejp_3440_;
}
else
{
lean_object* v_reuseFailAlloc_3442_; 
v_reuseFailAlloc_3442_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3442_, 0, v_a_3436_);
v___x_3441_ = v_reuseFailAlloc_3442_;
goto v_reusejp_3440_;
}
v_reusejp_3440_:
{
return v___x_3441_;
}
}
}
else
{
lean_object* v_a_3444_; 
v_a_3444_ = lean_ctor_get(v___x_3435_, 0);
lean_inc(v_a_3444_);
lean_dec_ref_known(v___x_3435_, 1);
v_specs_3399_ = v_a_3444_;
goto v___jp_3398_;
}
}
v___jp_3398_:
{
lean_object* v___x_3400_; lean_object* v___x_3401_; 
v___x_3400_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0));
lean_inc(v_v_3395_);
v___x_3401_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_3395_, v___x_3400_);
if (lean_obj_tag(v___x_3401_) == 0)
{
lean_object* v_a_3402_; lean_object* v___x_3404_; uint8_t v_isShared_3405_; uint8_t v_isSharedCheck_3409_; 
lean_dec_ref(v_specs_3399_);
lean_dec_ref(v_bs_x27_3397_);
lean_dec(v_v_3395_);
v_a_3402_ = lean_ctor_get(v___x_3401_, 0);
v_isSharedCheck_3409_ = !lean_is_exclusive(v___x_3401_);
if (v_isSharedCheck_3409_ == 0)
{
v___x_3404_ = v___x_3401_;
v_isShared_3405_ = v_isSharedCheck_3409_;
goto v_resetjp_3403_;
}
else
{
lean_inc(v_a_3402_);
lean_dec(v___x_3401_);
v___x_3404_ = lean_box(0);
v_isShared_3405_ = v_isSharedCheck_3409_;
goto v_resetjp_3403_;
}
v_resetjp_3403_:
{
lean_object* v___x_3407_; 
if (v_isShared_3405_ == 0)
{
v___x_3407_ = v___x_3404_;
goto v_reusejp_3406_;
}
else
{
lean_object* v_reuseFailAlloc_3408_; 
v_reuseFailAlloc_3408_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3408_, 0, v_a_3402_);
v___x_3407_ = v_reuseFailAlloc_3408_;
goto v_reusejp_3406_;
}
v_reusejp_3406_:
{
return v___x_3407_;
}
}
}
else
{
lean_object* v_a_3410_; lean_object* v___x_3411_; lean_object* v___x_3412_; 
v_a_3410_ = lean_ctor_get(v___x_3401_, 0);
lean_inc(v_a_3410_);
lean_dec_ref_known(v___x_3401_, 1);
v___x_3411_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__1));
v___x_3412_ = lp_leanfran_x2dcpp_Lean_Json_getObjValAs_x3f___at___00Leanfran_Module_instFromJsonFunction_fromJson_spec__0(v_v_3395_, v___x_3411_);
if (lean_obj_tag(v___x_3412_) == 0)
{
lean_object* v_a_3413_; lean_object* v___x_3415_; uint8_t v_isShared_3416_; uint8_t v_isSharedCheck_3420_; 
lean_dec(v_a_3410_);
lean_dec_ref(v_specs_3399_);
lean_dec_ref(v_bs_x27_3397_);
v_a_3413_ = lean_ctor_get(v___x_3412_, 0);
v_isSharedCheck_3420_ = !lean_is_exclusive(v___x_3412_);
if (v_isSharedCheck_3420_ == 0)
{
v___x_3415_ = v___x_3412_;
v_isShared_3416_ = v_isSharedCheck_3420_;
goto v_resetjp_3414_;
}
else
{
lean_inc(v_a_3413_);
lean_dec(v___x_3412_);
v___x_3415_ = lean_box(0);
v_isShared_3416_ = v_isSharedCheck_3420_;
goto v_resetjp_3414_;
}
v_resetjp_3414_:
{
lean_object* v___x_3418_; 
if (v_isShared_3416_ == 0)
{
v___x_3418_ = v___x_3415_;
goto v_reusejp_3417_;
}
else
{
lean_object* v_reuseFailAlloc_3419_; 
v_reuseFailAlloc_3419_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3419_, 0, v_a_3413_);
v___x_3418_ = v_reuseFailAlloc_3419_;
goto v_reusejp_3417_;
}
v_reusejp_3417_:
{
return v___x_3418_;
}
}
}
else
{
lean_object* v_a_3421_; lean_object* v___x_3422_; size_t v_sz_3423_; size_t v___x_3424_; lean_object* v___x_3425_; lean_object* v___x_3426_; size_t v___x_3427_; size_t v___x_3428_; lean_object* v___x_3429_; 
v_a_3421_ = lean_ctor_get(v___x_3412_, 0);
lean_inc(v_a_3421_);
lean_dec_ref_known(v___x_3412_, 1);
v___x_3422_ = l_String_toName(v_a_3410_);
v_sz_3423_ = lean_array_size(v_specs_3399_);
v___x_3424_ = ((size_t)0ULL);
v___x_3425_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__0(v_sz_3423_, v___x_3424_, v_specs_3399_);
v___x_3426_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_3426_, 0, v___x_3422_);
lean_ctor_set(v___x_3426_, 1, v_a_3421_);
lean_ctor_set(v___x_3426_, 2, v___x_3425_);
v___x_3427_ = ((size_t)1ULL);
v___x_3428_ = lean_usize_add(v_i_3391_, v___x_3427_);
v___x_3429_ = lean_array_uset(v_bs_x27_3397_, v_i_3391_, v___x_3426_);
v_i_3391_ = v___x_3428_;
v_bs_3392_ = v___x_3429_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1___boxed(lean_object* v_sz_3445_, lean_object* v_i_3446_, lean_object* v_bs_3447_){
_start:
{
size_t v_sz_boxed_3448_; size_t v_i_boxed_3449_; lean_object* v_res_3450_; 
v_sz_boxed_3448_ = lean_unbox_usize(v_sz_3445_);
lean_dec(v_sz_3445_);
v_i_boxed_3449_ = lean_unbox_usize(v_i_3446_);
lean_dec(v_i_3446_);
v_res_3450_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1(v_sz_boxed_3448_, v_i_boxed_3449_, v_bs_3447_);
return v_res_3450_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0(lean_object* v_x_3453_){
_start:
{
if (lean_obj_tag(v_x_3453_) == 4)
{
lean_object* v_elems_3454_; size_t v_sz_3455_; size_t v___x_3456_; lean_object* v___x_3457_; 
v_elems_3454_ = lean_ctor_get(v_x_3453_, 0);
lean_inc_ref(v_elems_3454_);
lean_dec_ref_known(v_x_3453_, 1);
v_sz_3455_ = lean_array_size(v_elems_3454_);
v___x_3456_ = ((size_t)0ULL);
v___x_3457_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0_spec__1(v_sz_3455_, v___x_3456_, v_elems_3454_);
return v___x_3457_;
}
else
{
lean_object* v___x_3458_; lean_object* v___x_3459_; lean_object* v___x_3460_; lean_object* v___x_3461_; lean_object* v___x_3462_; lean_object* v___x_3463_; lean_object* v___x_3464_; 
v___x_3458_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__0));
v___x_3459_ = lean_unsigned_to_nat(80u);
v___x_3460_ = l_Lean_Json_pretty(v_x_3453_, v___x_3459_);
v___x_3461_ = lean_string_append(v___x_3458_, v___x_3460_);
lean_dec_ref(v___x_3460_);
v___x_3462_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1));
v___x_3463_ = lean_string_append(v___x_3461_, v___x_3462_);
v___x_3464_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3464_, 0, v___x_3463_);
return v___x_3464_;
}
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1(void){
_start:
{
uint32_t v___x_3466_; lean_object* v___x_3467_; 
v___x_3466_ = 252;
v___x_3467_ = lean_box_uint32(v___x_3466_);
return v___x_3467_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2(void){
_start:
{
uint32_t v___x_3468_; lean_object* v___x_3469_; 
v___x_3468_ = 254;
v___x_3469_ = lean_box_uint32(v___x_3468_);
return v___x_3469_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs(lean_object* v_file_3470_){
_start:
{
lean_object* v___x_3472_; 
v___x_3472_ = l_IO_FS_readFile(v_file_3470_);
if (lean_obj_tag(v___x_3472_) == 0)
{
lean_object* v_a_3473_; lean_object* v___x_3475_; uint8_t v_isShared_3476_; uint8_t v_isSharedCheck_3508_; 
v_a_3473_ = lean_ctor_get(v___x_3472_, 0);
v_isSharedCheck_3508_ = !lean_is_exclusive(v___x_3472_);
if (v_isSharedCheck_3508_ == 0)
{
v___x_3475_ = v___x_3472_;
v_isShared_3476_ = v_isSharedCheck_3508_;
goto v_resetjp_3474_;
}
else
{
lean_inc(v_a_3473_);
lean_dec(v___x_3472_);
v___x_3475_ = lean_box(0);
v_isShared_3476_ = v_isSharedCheck_3508_;
goto v_resetjp_3474_;
}
v_resetjp_3474_:
{
lean_object* v_a_3478_; lean_object* v___x_3488_; 
v___x_3488_ = l_Lean_Json_parse(v_a_3473_);
if (lean_obj_tag(v___x_3488_) == 0)
{
lean_object* v_a_3489_; 
v_a_3489_ = lean_ctor_get(v___x_3488_, 0);
lean_inc(v_a_3489_);
lean_dec_ref_known(v___x_3488_, 1);
v_a_3478_ = v_a_3489_;
goto v___jp_3477_;
}
else
{
lean_object* v_a_3490_; lean_object* v___x_3492_; uint8_t v_isShared_3493_; uint8_t v_isSharedCheck_3507_; 
v_a_3490_ = lean_ctor_get(v___x_3488_, 0);
v_isSharedCheck_3507_ = !lean_is_exclusive(v___x_3488_);
if (v_isSharedCheck_3507_ == 0)
{
v___x_3492_ = v___x_3488_;
v_isShared_3493_ = v_isSharedCheck_3507_;
goto v_resetjp_3491_;
}
else
{
lean_inc(v_a_3490_);
lean_dec(v___x_3488_);
v___x_3492_ = lean_box(0);
v_isShared_3493_ = v_isSharedCheck_3507_;
goto v_resetjp_3491_;
}
v_resetjp_3491_:
{
lean_object* v___x_3494_; 
v___x_3494_ = lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0(v_a_3490_);
if (lean_obj_tag(v___x_3494_) == 0)
{
lean_object* v_a_3495_; 
lean_del_object(v___x_3492_);
v_a_3495_ = lean_ctor_get(v___x_3494_, 0);
lean_inc(v_a_3495_);
lean_dec_ref_known(v___x_3494_, 1);
v_a_3478_ = v_a_3495_;
goto v___jp_3477_;
}
else
{
lean_object* v_a_3496_; lean_object* v___x_3498_; uint8_t v_isShared_3499_; uint8_t v_isSharedCheck_3506_; 
lean_del_object(v___x_3475_);
lean_dec_ref(v_file_3470_);
v_a_3496_ = lean_ctor_get(v___x_3494_, 0);
v_isSharedCheck_3506_ = !lean_is_exclusive(v___x_3494_);
if (v_isSharedCheck_3506_ == 0)
{
v___x_3498_ = v___x_3494_;
v_isShared_3499_ = v_isSharedCheck_3506_;
goto v_resetjp_3497_;
}
else
{
lean_inc(v_a_3496_);
lean_dec(v___x_3494_);
v___x_3498_ = lean_box(0);
v_isShared_3499_ = v_isSharedCheck_3506_;
goto v_resetjp_3497_;
}
v_resetjp_3497_:
{
lean_object* v___x_3501_; 
if (v_isShared_3499_ == 0)
{
v___x_3501_ = v___x_3498_;
goto v_reusejp_3500_;
}
else
{
lean_object* v_reuseFailAlloc_3505_; 
v_reuseFailAlloc_3505_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3505_, 0, v_a_3496_);
v___x_3501_ = v_reuseFailAlloc_3505_;
goto v_reusejp_3500_;
}
v_reusejp_3500_:
{
lean_object* v___x_3503_; 
if (v_isShared_3493_ == 0)
{
lean_ctor_set_tag(v___x_3492_, 0);
lean_ctor_set(v___x_3492_, 0, v___x_3501_);
v___x_3503_ = v___x_3492_;
goto v_reusejp_3502_;
}
else
{
lean_object* v_reuseFailAlloc_3504_; 
v_reuseFailAlloc_3504_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3504_, 0, v___x_3501_);
v___x_3503_ = v_reuseFailAlloc_3504_;
goto v_reusejp_3502_;
}
v_reusejp_3502_:
{
return v___x_3503_;
}
}
}
}
}
}
v___jp_3477_:
{
lean_object* v___x_3479_; lean_object* v___x_3480_; lean_object* v___x_3481_; lean_object* v___x_3482_; lean_object* v___x_3483_; lean_object* v___x_3484_; lean_object* v___x_3486_; 
v___x_3479_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0));
v___x_3480_ = lean_string_append(v_file_3470_, v___x_3479_);
v___x_3481_ = lean_string_append(v___x_3480_, v_a_3478_);
lean_dec_ref(v_a_3478_);
v___x_3482_ = lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1;
v___x_3483_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3483_, 0, v___x_3482_);
lean_ctor_set(v___x_3483_, 1, v___x_3481_);
v___x_3484_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3484_, 0, v___x_3483_);
if (v_isShared_3476_ == 0)
{
lean_ctor_set(v___x_3475_, 0, v___x_3484_);
v___x_3486_ = v___x_3475_;
goto v_reusejp_3485_;
}
else
{
lean_object* v_reuseFailAlloc_3487_; 
v_reuseFailAlloc_3487_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3487_, 0, v___x_3484_);
v___x_3486_ = v_reuseFailAlloc_3487_;
goto v_reusejp_3485_;
}
v_reusejp_3485_:
{
return v___x_3486_;
}
}
}
}
else
{
lean_object* v_a_3509_; lean_object* v___x_3511_; uint8_t v_isShared_3512_; uint8_t v_isSharedCheck_3520_; 
v_a_3509_ = lean_ctor_get(v___x_3472_, 0);
v_isSharedCheck_3520_ = !lean_is_exclusive(v___x_3472_);
if (v_isSharedCheck_3520_ == 0)
{
v___x_3511_ = v___x_3472_;
v_isShared_3512_ = v_isSharedCheck_3520_;
goto v_resetjp_3510_;
}
else
{
lean_inc(v_a_3509_);
lean_dec(v___x_3472_);
v___x_3511_ = lean_box(0);
v_isShared_3512_ = v_isSharedCheck_3520_;
goto v_resetjp_3510_;
}
v_resetjp_3510_:
{
lean_object* v___x_3513_; lean_object* v___x_3514_; lean_object* v___x_3515_; lean_object* v___x_3516_; lean_object* v___x_3518_; 
v___x_3513_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(v_file_3470_, v_a_3509_);
v___x_3514_ = lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2;
v___x_3515_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_3515_, 0, v___x_3514_);
lean_ctor_set(v___x_3515_, 1, v___x_3513_);
v___x_3516_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3516_, 0, v___x_3515_);
if (v_isShared_3512_ == 0)
{
lean_ctor_set_tag(v___x_3511_, 0);
lean_ctor_set(v___x_3511_, 0, v___x_3516_);
v___x_3518_ = v___x_3511_;
goto v_reusejp_3517_;
}
else
{
lean_object* v_reuseFailAlloc_3519_; 
v_reuseFailAlloc_3519_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3519_, 0, v___x_3516_);
v___x_3518_ = v_reuseFailAlloc_3519_;
goto v_reusejp_3517_;
}
v_reusejp_3517_:
{
return v___x_3518_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed(lean_object* v_file_3521_, lean_object* v_a_3522_){
_start:
{
lean_object* v_res_3523_; 
v_res_3523_ = lp_leanfran_x2dcpp_Leanfran_Check_readRefs(v_file_3521_);
return v_res_3523_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0(size_t v_sz_3579_, size_t v_i_3580_, lean_object* v_bs_3581_){
_start:
{
uint8_t v___x_3582_; 
v___x_3582_ = lean_usize_dec_lt(v_i_3580_, v_sz_3579_);
if (v___x_3582_ == 0)
{
return v_bs_3581_;
}
else
{
lean_object* v_v_3583_; lean_object* v_name_3584_; lean_object* v___x_3585_; lean_object* v_bs_x27_3586_; size_t v___x_3587_; size_t v___x_3588_; lean_object* v___x_3589_; 
v_v_3583_ = lean_array_uget_borrowed(v_bs_3581_, v_i_3580_);
v_name_3584_ = lean_ctor_get(v_v_3583_, 0);
lean_inc(v_name_3584_);
v___x_3585_ = lean_unsigned_to_nat(0u);
v_bs_x27_3586_ = lean_array_uset(v_bs_3581_, v_i_3580_, v___x_3585_);
v___x_3587_ = ((size_t)1ULL);
v___x_3588_ = lean_usize_add(v_i_3580_, v___x_3587_);
v___x_3589_ = lean_array_uset(v_bs_x27_3586_, v_i_3580_, v_name_3584_);
v_i_3580_ = v___x_3588_;
v_bs_3581_ = v___x_3589_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0___boxed(lean_object* v_sz_3591_, lean_object* v_i_3592_, lean_object* v_bs_3593_){
_start:
{
size_t v_sz_boxed_3594_; size_t v_i_boxed_3595_; lean_object* v_res_3596_; 
v_sz_boxed_3594_ = lean_unbox_usize(v_sz_3591_);
lean_dec(v_sz_3591_);
v_i_boxed_3595_ = lean_unbox_usize(v_i_3592_);
lean_dec(v_i_3592_);
v_res_3596_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0(v_sz_boxed_3594_, v_i_boxed_3595_, v_bs_3593_);
return v_res_3596_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1(size_t v_sz_3597_, size_t v_i_3598_, lean_object* v_bs_3599_){
_start:
{
uint8_t v___x_3600_; 
v___x_3600_ = lean_usize_dec_lt(v_i_3598_, v_sz_3597_);
if (v___x_3600_ == 0)
{
return v_bs_3599_;
}
else
{
lean_object* v_v_3601_; lean_object* v_model_3602_; lean_object* v_obligation_3603_; lean_object* v_column_3604_; lean_object* v_specs_3605_; lean_object* v___x_3606_; lean_object* v_bs_x27_3607_; lean_object* v___y_3609_; lean_object* v___y_3615_; lean_object* v___x_3622_; lean_object* v___x_3623_; lean_object* v___x_3624_; lean_object* v___x_3625_; lean_object* v___x_3626_; lean_object* v_json_3627_; lean_object* v___x_3628_; uint8_t v___x_3629_; 
v_v_3601_ = lean_array_uget_borrowed(v_bs_3599_, v_i_3598_);
v_model_3602_ = lean_ctor_get(v_v_3601_, 0);
lean_inc(v_model_3602_);
v_obligation_3603_ = lean_ctor_get(v_v_3601_, 1);
lean_inc_ref_n(v_obligation_3603_, 2);
v_column_3604_ = lean_ctor_get(v_v_3601_, 2);
lean_inc(v_column_3604_);
v_specs_3605_ = lean_ctor_get(v_v_3601_, 3);
lean_inc_ref(v_specs_3605_);
v___x_3606_ = lean_unsigned_to_nat(0u);
v_bs_x27_3607_ = lean_array_uset(v_bs_3599_, v_i_3598_, v___x_3606_);
v___x_3622_ = lp_leanfran_x2dcpp_Leanfran_Embed_LockObligation_doc(v_obligation_3603_);
v___x_3623_ = lp_leanfran_x2dcpp_Leanfran_Embed_Doc_toJson(v___x_3622_);
v___x_3624_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__0));
v___x_3625_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_model_3602_, v___x_3600_);
v___x_3626_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_3626_, 0, v___x_3625_);
v_json_3627_ = l_Lean_Json_setObjVal_x21(v___x_3623_, v___x_3624_, v___x_3626_);
v___x_3628_ = lean_array_get_size(v_specs_3605_);
v___x_3629_ = lean_nat_dec_eq(v___x_3628_, v___x_3606_);
if (v___x_3629_ == 0)
{
lean_object* v___x_3630_; lean_object* v___x_3631_; lean_object* v___x_3632_; 
v___x_3630_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__12));
v___x_3631_ = lp_leanfran_x2dcpp_Leanfran_Check_specsJson(v_specs_3605_);
v___x_3632_ = l_Lean_Json_setObjVal_x21(v_json_3627_, v___x_3630_, v___x_3631_);
v___y_3615_ = v___x_3632_;
goto v___jp_3614_;
}
else
{
lean_dec_ref(v_specs_3605_);
v___y_3615_ = v_json_3627_;
goto v___jp_3614_;
}
v___jp_3608_:
{
size_t v___x_3610_; size_t v___x_3611_; lean_object* v___x_3612_; 
v___x_3610_ = ((size_t)1ULL);
v___x_3611_ = lean_usize_add(v_i_3598_, v___x_3610_);
v___x_3612_ = lean_array_uset(v_bs_x27_3607_, v_i_3598_, v___y_3609_);
v_i_3598_ = v___x_3611_;
v_bs_3599_ = v___x_3612_;
goto _start;
}
v___jp_3614_:
{
lean_object* v_line_3616_; uint8_t v___x_3617_; 
v_line_3616_ = lean_ctor_get(v_obligation_3603_, 4);
lean_inc(v_line_3616_);
lean_dec_ref(v_obligation_3603_);
v___x_3617_ = lean_nat_dec_eq(v_line_3616_, v___x_3606_);
lean_dec(v_line_3616_);
if (v___x_3617_ == 0)
{
lean_object* v___x_3618_; lean_object* v___x_3619_; lean_object* v___x_3620_; lean_object* v___x_3621_; 
v___x_3618_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0));
v___x_3619_ = l_Lean_JsonNumber_fromNat(v_column_3604_);
v___x_3620_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_3620_, 0, v___x_3619_);
v___x_3621_ = l_Lean_Json_setObjVal_x21(v___y_3615_, v___x_3618_, v___x_3620_);
v___y_3609_ = v___x_3621_;
goto v___jp_3608_;
}
else
{
lean_dec(v_column_3604_);
v___y_3609_ = v___y_3615_;
goto v___jp_3608_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1___boxed(lean_object* v_sz_3633_, lean_object* v_i_3634_, lean_object* v_bs_3635_){
_start:
{
size_t v_sz_boxed_3636_; size_t v_i_boxed_3637_; lean_object* v_res_3638_; 
v_sz_boxed_3636_ = lean_unbox_usize(v_sz_3633_);
lean_dec(v_sz_3633_);
v_i_boxed_3637_ = lean_unbox_usize(v_i_3634_);
lean_dec(v_i_3634_);
v_res_3638_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1(v_sz_boxed_3636_, v_i_boxed_3637_, v_bs_3635_);
return v_res_3638_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_check_spec__1(lean_object* v_a_3639_){
_start:
{
size_t v_sz_3640_; size_t v___x_3641_; lean_object* v___x_3642_; lean_object* v___x_3643_; 
v_sz_3640_ = lean_array_size(v_a_3639_);
v___x_3641_ = ((size_t)0ULL);
v___x_3642_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_check_spec__1_spec__1(v_sz_3640_, v___x_3641_, v_a_3639_);
v___x_3643_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_3643_, 0, v___x_3642_);
return v___x_3643_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2(lean_object* v_as_3644_, size_t v_i_3645_, size_t v_stop_3646_, lean_object* v_b_3647_){
_start:
{
lean_object* v_a_3650_; uint8_t v___x_3654_; 
v___x_3654_ = lean_usize_dec_eq(v_i_3645_, v_stop_3646_);
if (v___x_3654_ == 0)
{
lean_object* v___x_3655_; lean_object* v___x_3656_; 
v___x_3655_ = lean_array_uget_borrowed(v_as_3644_, v_i_3645_);
lean_inc(v___x_3655_);
v___x_3656_ = lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate(v___x_3655_);
if (lean_obj_tag(v___x_3656_) == 0)
{
lean_object* v_a_3657_; uint8_t v___x_3658_; 
v_a_3657_ = lean_ctor_get(v___x_3656_, 0);
lean_inc(v_a_3657_);
lean_dec_ref_known(v___x_3656_, 1);
v___x_3658_ = lean_unbox(v_a_3657_);
lean_dec(v_a_3657_);
if (v___x_3658_ == 0)
{
v_a_3650_ = v_b_3647_;
goto v___jp_3649_;
}
else
{
lean_object* v___x_3659_; 
lean_inc(v___x_3655_);
v___x_3659_ = lean_array_push(v_b_3647_, v___x_3655_);
v_a_3650_ = v___x_3659_;
goto v___jp_3649_;
}
}
else
{
lean_object* v_a_3660_; lean_object* v___x_3662_; uint8_t v_isShared_3663_; uint8_t v_isSharedCheck_3667_; 
lean_dec_ref(v_b_3647_);
v_a_3660_ = lean_ctor_get(v___x_3656_, 0);
v_isSharedCheck_3667_ = !lean_is_exclusive(v___x_3656_);
if (v_isSharedCheck_3667_ == 0)
{
v___x_3662_ = v___x_3656_;
v_isShared_3663_ = v_isSharedCheck_3667_;
goto v_resetjp_3661_;
}
else
{
lean_inc(v_a_3660_);
lean_dec(v___x_3656_);
v___x_3662_ = lean_box(0);
v_isShared_3663_ = v_isSharedCheck_3667_;
goto v_resetjp_3661_;
}
v_resetjp_3661_:
{
lean_object* v___x_3665_; 
if (v_isShared_3663_ == 0)
{
v___x_3665_ = v___x_3662_;
goto v_reusejp_3664_;
}
else
{
lean_object* v_reuseFailAlloc_3666_; 
v_reuseFailAlloc_3666_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3666_, 0, v_a_3660_);
v___x_3665_ = v_reuseFailAlloc_3666_;
goto v_reusejp_3664_;
}
v_reusejp_3664_:
{
return v___x_3665_;
}
}
}
}
else
{
lean_object* v___x_3668_; 
v___x_3668_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3668_, 0, v_b_3647_);
return v___x_3668_;
}
v___jp_3649_:
{
size_t v___x_3651_; size_t v___x_3652_; 
v___x_3651_ = ((size_t)1ULL);
v___x_3652_ = lean_usize_add(v_i_3645_, v___x_3651_);
v_i_3645_ = v___x_3652_;
v_b_3647_ = v_a_3650_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2___boxed(lean_object* v_as_3669_, lean_object* v_i_3670_, lean_object* v_stop_3671_, lean_object* v_b_3672_, lean_object* v___y_3673_){
_start:
{
size_t v_i_boxed_3674_; size_t v_stop_boxed_3675_; lean_object* v_res_3676_; 
v_i_boxed_3674_ = lean_unbox_usize(v_i_3670_);
lean_dec(v_i_3670_);
v_stop_boxed_3675_ = lean_unbox_usize(v_stop_3671_);
lean_dec(v_stop_3671_);
v_res_3676_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2(v_as_3669_, v_i_boxed_3674_, v_stop_boxed_3675_, v_b_3672_);
lean_dec_ref(v_as_3669_);
return v_res_3676_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1(void){
_start:
{
uint32_t v___x_3679_; lean_object* v___x_3680_; 
v___x_3679_ = 0;
v___x_3680_ = lean_box_uint32(v___x_3679_);
return v___x_3680_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check(lean_object* v_policy_3681_, lean_object* v_obligations_3682_, lean_object* v_modules_3683_, lean_object* v_searchPath_3684_, lean_object* v_sysroot_x3f_3685_, lean_object* v_rejected_3686_){
_start:
{
lean_object* v___x_3688_; lean_object* v_a_3689_; 
v___x_3688_ = lp_leanfran_x2dcpp_Leanfran_Check_readRefs(v_obligations_3682_);
v_a_3689_ = lean_ctor_get(v___x_3688_, 0);
lean_inc(v_a_3689_);
lean_dec_ref(v___x_3688_);
if (lean_obj_tag(v_a_3689_) == 0)
{
lean_object* v_a_3690_; lean_object* v_fst_3691_; lean_object* v_snd_3692_; uint32_t v___x_3693_; lean_object* v___x_3694_; 
lean_dec(v_sysroot_x3f_3685_);
lean_dec_ref(v_searchPath_3684_);
lean_dec_ref(v_modules_3683_);
lean_dec_ref(v_policy_3681_);
v_a_3690_ = lean_ctor_get(v_a_3689_, 0);
lean_inc(v_a_3690_);
lean_dec_ref_known(v_a_3689_, 1);
v_fst_3691_ = lean_ctor_get(v_a_3690_, 0);
lean_inc(v_fst_3691_);
v_snd_3692_ = lean_ctor_get(v_a_3690_, 1);
lean_inc(v_snd_3692_);
lean_dec(v_a_3690_);
v___x_3693_ = lean_unbox_uint32(v_fst_3691_);
lean_dec(v_fst_3691_);
v___x_3694_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_3693_, v_snd_3692_);
lean_dec(v_snd_3692_);
return v___x_3694_;
}
else
{
lean_object* v_a_3695_; lean_object* v___x_3697_; uint8_t v_isShared_3698_; uint8_t v_isSharedCheck_3816_; 
v_a_3695_ = lean_ctor_get(v_a_3689_, 0);
v_isSharedCheck_3816_ = !lean_is_exclusive(v_a_3689_);
if (v_isSharedCheck_3816_ == 0)
{
v___x_3697_ = v_a_3689_;
v_isShared_3698_ = v_isSharedCheck_3816_;
goto v_resetjp_3696_;
}
else
{
lean_inc(v_a_3695_);
lean_dec(v_a_3689_);
v___x_3697_ = lean_box(0);
v_isShared_3698_ = v_isSharedCheck_3816_;
goto v_resetjp_3696_;
}
v_resetjp_3696_:
{
lean_object* v___y_3700_; lean_object* v___y_3701_; lean_object* v___y_3702_; lean_object* v___y_3734_; lean_object* v___y_3735_; lean_object* v_a_3736_; lean_object* v___y_3769_; lean_object* v___y_3770_; lean_object* v___y_3771_; lean_object* v_a_3782_; 
if (lean_obj_tag(v_sysroot_x3f_3685_) == 0)
{
lean_object* v___x_3804_; lean_object* v___x_3805_; 
v___x_3804_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3));
v___x_3805_ = l_Lean_findSysroot(v___x_3804_);
if (lean_obj_tag(v___x_3805_) == 0)
{
lean_object* v_a_3806_; 
v_a_3806_ = lean_ctor_get(v___x_3805_, 0);
lean_inc(v_a_3806_);
lean_dec_ref_known(v___x_3805_, 1);
v_a_3782_ = v_a_3806_;
goto v___jp_3781_;
}
else
{
lean_object* v_a_3807_; lean_object* v___x_3809_; uint8_t v_isShared_3810_; uint8_t v_isSharedCheck_3814_; 
lean_del_object(v___x_3697_);
lean_dec(v_a_3695_);
lean_dec_ref(v_searchPath_3684_);
lean_dec_ref(v_modules_3683_);
lean_dec_ref(v_policy_3681_);
v_a_3807_ = lean_ctor_get(v___x_3805_, 0);
v_isSharedCheck_3814_ = !lean_is_exclusive(v___x_3805_);
if (v_isSharedCheck_3814_ == 0)
{
v___x_3809_ = v___x_3805_;
v_isShared_3810_ = v_isSharedCheck_3814_;
goto v_resetjp_3808_;
}
else
{
lean_inc(v_a_3807_);
lean_dec(v___x_3805_);
v___x_3809_ = lean_box(0);
v_isShared_3810_ = v_isSharedCheck_3814_;
goto v_resetjp_3808_;
}
v_resetjp_3808_:
{
lean_object* v___x_3812_; 
if (v_isShared_3810_ == 0)
{
v___x_3812_ = v___x_3809_;
goto v_reusejp_3811_;
}
else
{
lean_object* v_reuseFailAlloc_3813_; 
v_reuseFailAlloc_3813_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3813_, 0, v_a_3807_);
v___x_3812_ = v_reuseFailAlloc_3813_;
goto v_reusejp_3811_;
}
v_reusejp_3811_:
{
return v___x_3812_;
}
}
}
}
else
{
lean_object* v_val_3815_; 
v_val_3815_ = lean_ctor_get(v_sysroot_x3f_3685_, 0);
lean_inc(v_val_3815_);
lean_dec_ref_known(v_sysroot_x3f_3685_, 1);
v_a_3782_ = v_val_3815_;
goto v___jp_3781_;
}
v___jp_3699_:
{
lean_object* v___x_3703_; 
v___x_3703_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeAll(v_policy_3681_, v___y_3700_, v___y_3701_, v_a_3695_, v___y_3702_);
if (lean_obj_tag(v___x_3703_) == 0)
{
lean_object* v_a_3704_; lean_object* v___x_3705_; lean_object* v___x_3706_; lean_object* v___x_3707_; 
v_a_3704_ = lean_ctor_get(v___x_3703_, 0);
lean_inc(v_a_3704_);
lean_dec_ref_known(v___x_3703_, 1);
v___x_3705_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_check_spec__1(v_a_3704_);
v___x_3706_ = l_Lean_Json_compress(v___x_3705_);
v___x_3707_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_3706_);
if (lean_obj_tag(v___x_3707_) == 0)
{
lean_object* v___x_3709_; uint8_t v_isShared_3710_; uint8_t v_isSharedCheck_3715_; 
v_isSharedCheck_3715_ = !lean_is_exclusive(v___x_3707_);
if (v_isSharedCheck_3715_ == 0)
{
lean_object* v_unused_3716_; 
v_unused_3716_ = lean_ctor_get(v___x_3707_, 0);
lean_dec(v_unused_3716_);
v___x_3709_ = v___x_3707_;
v_isShared_3710_ = v_isSharedCheck_3715_;
goto v_resetjp_3708_;
}
else
{
lean_dec(v___x_3707_);
v___x_3709_ = lean_box(0);
v_isShared_3710_ = v_isSharedCheck_3715_;
goto v_resetjp_3708_;
}
v_resetjp_3708_:
{
lean_object* v___x_3711_; lean_object* v___x_3713_; 
v___x_3711_ = lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1;
if (v_isShared_3710_ == 0)
{
lean_ctor_set(v___x_3709_, 0, v___x_3711_);
v___x_3713_ = v___x_3709_;
goto v_reusejp_3712_;
}
else
{
lean_object* v_reuseFailAlloc_3714_; 
v_reuseFailAlloc_3714_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3714_, 0, v___x_3711_);
v___x_3713_ = v_reuseFailAlloc_3714_;
goto v_reusejp_3712_;
}
v_reusejp_3712_:
{
return v___x_3713_;
}
}
}
else
{
lean_object* v_a_3717_; lean_object* v___x_3719_; uint8_t v_isShared_3720_; uint8_t v_isSharedCheck_3724_; 
v_a_3717_ = lean_ctor_get(v___x_3707_, 0);
v_isSharedCheck_3724_ = !lean_is_exclusive(v___x_3707_);
if (v_isSharedCheck_3724_ == 0)
{
v___x_3719_ = v___x_3707_;
v_isShared_3720_ = v_isSharedCheck_3724_;
goto v_resetjp_3718_;
}
else
{
lean_inc(v_a_3717_);
lean_dec(v___x_3707_);
v___x_3719_ = lean_box(0);
v_isShared_3720_ = v_isSharedCheck_3724_;
goto v_resetjp_3718_;
}
v_resetjp_3718_:
{
lean_object* v___x_3722_; 
if (v_isShared_3720_ == 0)
{
v___x_3722_ = v___x_3719_;
goto v_reusejp_3721_;
}
else
{
lean_object* v_reuseFailAlloc_3723_; 
v_reuseFailAlloc_3723_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3723_, 0, v_a_3717_);
v___x_3722_ = v_reuseFailAlloc_3723_;
goto v_reusejp_3721_;
}
v_reusejp_3721_:
{
return v___x_3722_;
}
}
}
}
else
{
lean_object* v_a_3725_; lean_object* v___x_3727_; uint8_t v_isShared_3728_; uint8_t v_isSharedCheck_3732_; 
v_a_3725_ = lean_ctor_get(v___x_3703_, 0);
v_isSharedCheck_3732_ = !lean_is_exclusive(v___x_3703_);
if (v_isSharedCheck_3732_ == 0)
{
v___x_3727_ = v___x_3703_;
v_isShared_3728_ = v_isSharedCheck_3732_;
goto v_resetjp_3726_;
}
else
{
lean_inc(v_a_3725_);
lean_dec(v___x_3703_);
v___x_3727_ = lean_box(0);
v_isShared_3728_ = v_isSharedCheck_3732_;
goto v_resetjp_3726_;
}
v_resetjp_3726_:
{
lean_object* v___x_3730_; 
if (v_isShared_3728_ == 0)
{
v___x_3730_ = v___x_3727_;
goto v_reusejp_3729_;
}
else
{
lean_object* v_reuseFailAlloc_3731_; 
v_reuseFailAlloc_3731_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3731_, 0, v_a_3725_);
v___x_3730_ = v_reuseFailAlloc_3731_;
goto v_reusejp_3729_;
}
v_reusejp_3729_:
{
return v___x_3730_;
}
}
}
}
v___jp_3733_:
{
size_t v_sz_3737_; size_t v___x_3738_; lean_object* v___x_3739_; lean_object* v___x_3740_; uint8_t v___x_3741_; lean_object* v___x_3743_; 
v_sz_3737_ = lean_array_size(v_a_3736_);
v___x_3738_ = ((size_t)0ULL);
v___x_3739_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_check_spec__0(v_sz_3737_, v___x_3738_, v_a_3736_);
v___x_3740_ = l_Array_append___redArg(v_modules_3683_, v___x_3739_);
v___x_3741_ = 1;
lean_inc_ref(v___y_3735_);
if (v_isShared_3698_ == 0)
{
lean_ctor_set(v___x_3697_, 0, v___y_3735_);
v___x_3743_ = v___x_3697_;
goto v_reusejp_3742_;
}
else
{
lean_object* v_reuseFailAlloc_3767_; 
v_reuseFailAlloc_3767_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3767_, 0, v___y_3735_);
v___x_3743_ = v_reuseFailAlloc_3767_;
goto v_reusejp_3742_;
}
v_reusejp_3742_:
{
lean_object* v___x_3744_; 
v___x_3744_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v_searchPath_3684_, v___x_3740_, v___x_3741_, v___x_3743_);
lean_dec_ref(v___x_3740_);
if (lean_obj_tag(v___x_3744_) == 0)
{
lean_object* v_a_3745_; 
v_a_3745_ = lean_ctor_get(v___x_3744_, 0);
lean_inc(v_a_3745_);
lean_dec_ref_known(v___x_3744_, 1);
if (lean_obj_tag(v_a_3745_) == 0)
{
lean_object* v_a_3746_; uint32_t v___x_3747_; lean_object* v___x_3748_; lean_object* v___x_3749_; 
lean_dec_ref(v___x_3739_);
lean_dec_ref(v___y_3735_);
lean_dec(v_a_3695_);
lean_dec_ref(v_policy_3681_);
v_a_3746_ = lean_ctor_get(v_a_3745_, 0);
lean_inc(v_a_3746_);
lean_dec_ref_known(v_a_3745_, 1);
v___x_3747_ = 254;
v___x_3748_ = lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(v_a_3746_);
v___x_3749_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_3747_, v___x_3748_);
lean_dec_ref(v___x_3748_);
return v___x_3749_;
}
else
{
lean_object* v_a_3750_; lean_object* v___x_3751_; lean_object* v___x_3752_; uint8_t v___x_3753_; 
v_a_3750_ = lean_ctor_get(v_a_3745_, 0);
lean_inc(v_a_3750_);
lean_dec_ref_known(v_a_3745_, 1);
v___x_3751_ = lean_box(1);
v___x_3752_ = lean_array_get_size(v___x_3739_);
v___x_3753_ = lean_nat_dec_lt(v___y_3734_, v___x_3752_);
if (v___x_3753_ == 0)
{
lean_dec_ref(v___x_3739_);
v___y_3700_ = v___y_3735_;
v___y_3701_ = v_a_3750_;
v___y_3702_ = v___x_3751_;
goto v___jp_3699_;
}
else
{
uint8_t v___x_3754_; 
v___x_3754_ = lean_nat_dec_le(v___x_3752_, v___x_3752_);
if (v___x_3754_ == 0)
{
if (v___x_3753_ == 0)
{
lean_dec_ref(v___x_3739_);
v___y_3700_ = v___y_3735_;
v___y_3701_ = v_a_3750_;
v___y_3702_ = v___x_3751_;
goto v___jp_3699_;
}
else
{
size_t v___x_3755_; lean_object* v___x_3756_; 
v___x_3755_ = lean_usize_of_nat(v___x_3752_);
v___x_3756_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v___x_3739_, v___x_3738_, v___x_3755_, v___x_3751_);
lean_dec_ref(v___x_3739_);
v___y_3700_ = v___y_3735_;
v___y_3701_ = v_a_3750_;
v___y_3702_ = v___x_3756_;
goto v___jp_3699_;
}
}
else
{
size_t v___x_3757_; lean_object* v___x_3758_; 
v___x_3757_ = lean_usize_of_nat(v___x_3752_);
v___x_3758_ = l___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Lean_Elab_Do_InferControlInfo_ofLetOrReassign_spec__21(v___x_3739_, v___x_3738_, v___x_3757_, v___x_3751_);
lean_dec_ref(v___x_3739_);
v___y_3700_ = v___y_3735_;
v___y_3701_ = v_a_3750_;
v___y_3702_ = v___x_3758_;
goto v___jp_3699_;
}
}
}
}
else
{
lean_object* v_a_3759_; lean_object* v___x_3761_; uint8_t v_isShared_3762_; uint8_t v_isSharedCheck_3766_; 
lean_dec_ref(v___x_3739_);
lean_dec_ref(v___y_3735_);
lean_dec(v_a_3695_);
lean_dec_ref(v_policy_3681_);
v_a_3759_ = lean_ctor_get(v___x_3744_, 0);
v_isSharedCheck_3766_ = !lean_is_exclusive(v___x_3744_);
if (v_isSharedCheck_3766_ == 0)
{
v___x_3761_ = v___x_3744_;
v_isShared_3762_ = v_isSharedCheck_3766_;
goto v_resetjp_3760_;
}
else
{
lean_inc(v_a_3759_);
lean_dec(v___x_3744_);
v___x_3761_ = lean_box(0);
v_isShared_3762_ = v_isSharedCheck_3766_;
goto v_resetjp_3760_;
}
v_resetjp_3760_:
{
lean_object* v___x_3764_; 
if (v_isShared_3762_ == 0)
{
v___x_3764_ = v___x_3761_;
goto v_reusejp_3763_;
}
else
{
lean_object* v_reuseFailAlloc_3765_; 
v_reuseFailAlloc_3765_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3765_, 0, v_a_3759_);
v___x_3764_ = v_reuseFailAlloc_3765_;
goto v_reusejp_3763_;
}
v_reusejp_3763_:
{
return v___x_3764_;
}
}
}
}
}
v___jp_3768_:
{
if (lean_obj_tag(v___y_3771_) == 0)
{
lean_object* v_a_3772_; 
v_a_3772_ = lean_ctor_get(v___y_3771_, 0);
lean_inc(v_a_3772_);
lean_dec_ref_known(v___y_3771_, 1);
v___y_3734_ = v___y_3769_;
v___y_3735_ = v___y_3770_;
v_a_3736_ = v_a_3772_;
goto v___jp_3733_;
}
else
{
lean_object* v_a_3773_; lean_object* v___x_3775_; uint8_t v_isShared_3776_; uint8_t v_isSharedCheck_3780_; 
lean_dec_ref(v___y_3770_);
lean_del_object(v___x_3697_);
lean_dec(v_a_3695_);
lean_dec_ref(v_searchPath_3684_);
lean_dec_ref(v_modules_3683_);
lean_dec_ref(v_policy_3681_);
v_a_3773_ = lean_ctor_get(v___y_3771_, 0);
v_isSharedCheck_3780_ = !lean_is_exclusive(v___y_3771_);
if (v_isSharedCheck_3780_ == 0)
{
v___x_3775_ = v___y_3771_;
v_isShared_3776_ = v_isSharedCheck_3780_;
goto v_resetjp_3774_;
}
else
{
lean_inc(v_a_3773_);
lean_dec(v___y_3771_);
v___x_3775_ = lean_box(0);
v_isShared_3776_ = v_isSharedCheck_3780_;
goto v_resetjp_3774_;
}
v_resetjp_3774_:
{
lean_object* v___x_3778_; 
if (v_isShared_3776_ == 0)
{
v___x_3778_ = v___x_3775_;
goto v_reusejp_3777_;
}
else
{
lean_object* v_reuseFailAlloc_3779_; 
v_reuseFailAlloc_3779_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3779_, 0, v_a_3773_);
v___x_3778_ = v_reuseFailAlloc_3779_;
goto v_reusejp_3777_;
}
v_reusejp_3777_:
{
return v___x_3778_;
}
}
}
}
v___jp_3781_:
{
lean_object* v___x_3783_; lean_object* v___x_3784_; 
lean_inc_ref(v_searchPath_3684_);
v___x_3783_ = lean_array_to_list(v_searchPath_3684_);
lean_inc_ref(v_a_3782_);
v___x_3784_ = l_Lean_initSearchPath(v_a_3782_, v___x_3783_);
if (lean_obj_tag(v___x_3784_) == 0)
{
lean_object* v___x_3785_; lean_object* v___x_3786_; lean_object* v___x_3787_; uint8_t v___x_3788_; 
lean_dec_ref_known(v___x_3784_, 1);
v___x_3785_ = lean_unsigned_to_nat(0u);
v___x_3786_ = lean_array_get_size(v_rejected_3686_);
v___x_3787_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_check___closed__0));
v___x_3788_ = lean_nat_dec_lt(v___x_3785_, v___x_3786_);
if (v___x_3788_ == 0)
{
v___y_3734_ = v___x_3785_;
v___y_3735_ = v_a_3782_;
v_a_3736_ = v___x_3787_;
goto v___jp_3733_;
}
else
{
uint8_t v___x_3789_; 
v___x_3789_ = lean_nat_dec_le(v___x_3786_, v___x_3786_);
if (v___x_3789_ == 0)
{
if (v___x_3788_ == 0)
{
v___y_3734_ = v___x_3785_;
v___y_3735_ = v_a_3782_;
v_a_3736_ = v___x_3787_;
goto v___jp_3733_;
}
else
{
size_t v___x_3790_; size_t v___x_3791_; lean_object* v___x_3792_; 
v___x_3790_ = ((size_t)0ULL);
v___x_3791_ = lean_usize_of_nat(v___x_3786_);
v___x_3792_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2(v_rejected_3686_, v___x_3790_, v___x_3791_, v___x_3787_);
v___y_3769_ = v___x_3785_;
v___y_3770_ = v_a_3782_;
v___y_3771_ = v___x_3792_;
goto v___jp_3768_;
}
}
else
{
size_t v___x_3793_; size_t v___x_3794_; lean_object* v___x_3795_; 
v___x_3793_ = ((size_t)0ULL);
v___x_3794_ = lean_usize_of_nat(v___x_3786_);
v___x_3795_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_check_spec__2(v_rejected_3686_, v___x_3793_, v___x_3794_, v___x_3787_);
v___y_3769_ = v___x_3785_;
v___y_3770_ = v_a_3782_;
v___y_3771_ = v___x_3795_;
goto v___jp_3768_;
}
}
}
else
{
lean_object* v_a_3796_; lean_object* v___x_3798_; uint8_t v_isShared_3799_; uint8_t v_isSharedCheck_3803_; 
lean_dec_ref(v_a_3782_);
lean_del_object(v___x_3697_);
lean_dec(v_a_3695_);
lean_dec_ref(v_searchPath_3684_);
lean_dec_ref(v_modules_3683_);
lean_dec_ref(v_policy_3681_);
v_a_3796_ = lean_ctor_get(v___x_3784_, 0);
v_isSharedCheck_3803_ = !lean_is_exclusive(v___x_3784_);
if (v_isSharedCheck_3803_ == 0)
{
v___x_3798_ = v___x_3784_;
v_isShared_3799_ = v_isSharedCheck_3803_;
goto v_resetjp_3797_;
}
else
{
lean_inc(v_a_3796_);
lean_dec(v___x_3784_);
v___x_3798_ = lean_box(0);
v_isShared_3799_ = v_isSharedCheck_3803_;
goto v_resetjp_3797_;
}
v_resetjp_3797_:
{
lean_object* v___x_3801_; 
if (v_isShared_3799_ == 0)
{
v___x_3801_ = v___x_3798_;
goto v_reusejp_3800_;
}
else
{
lean_object* v_reuseFailAlloc_3802_; 
v_reuseFailAlloc_3802_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3802_, 0, v_a_3796_);
v___x_3801_ = v_reuseFailAlloc_3802_;
goto v_reusejp_3800_;
}
v_reusejp_3800_:
{
return v___x_3801_;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_check___boxed(lean_object* v_policy_3817_, lean_object* v_obligations_3818_, lean_object* v_modules_3819_, lean_object* v_searchPath_3820_, lean_object* v_sysroot_x3f_3821_, lean_object* v_rejected_3822_, lean_object* v_a_3823_){
_start:
{
lean_object* v_res_3824_; 
v_res_3824_ = lp_leanfran_x2dcpp_Leanfran_Check_check(v_policy_3817_, v_obligations_3818_, v_modules_3819_, v_searchPath_3820_, v_sysroot_x3f_3821_, v_rejected_3822_);
lean_dec_ref(v_rejected_3822_);
return v_res_3824_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0(size_t v_sz_3825_, size_t v_i_3826_, lean_object* v_bs_3827_){
_start:
{
uint8_t v___x_3828_; 
v___x_3828_ = lean_usize_dec_lt(v_i_3826_, v_sz_3825_);
if (v___x_3828_ == 0)
{
lean_object* v___x_3829_; 
v___x_3829_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3829_, 0, v_bs_3827_);
return v___x_3829_;
}
else
{
lean_object* v___x_3830_; lean_object* v_v_3831_; lean_object* v___x_3832_; 
v___x_3830_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0));
v_v_3831_ = lean_array_uget_borrowed(v_bs_3827_, v_i_3826_);
lean_inc(v_v_3831_);
v___x_3832_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v___x_3830_, v_v_3831_);
if (lean_obj_tag(v___x_3832_) == 0)
{
lean_object* v_a_3833_; lean_object* v___x_3835_; uint8_t v_isShared_3836_; uint8_t v_isSharedCheck_3840_; 
lean_dec_ref(v_bs_3827_);
v_a_3833_ = lean_ctor_get(v___x_3832_, 0);
v_isSharedCheck_3840_ = !lean_is_exclusive(v___x_3832_);
if (v_isSharedCheck_3840_ == 0)
{
v___x_3835_ = v___x_3832_;
v_isShared_3836_ = v_isSharedCheck_3840_;
goto v_resetjp_3834_;
}
else
{
lean_inc(v_a_3833_);
lean_dec(v___x_3832_);
v___x_3835_ = lean_box(0);
v_isShared_3836_ = v_isSharedCheck_3840_;
goto v_resetjp_3834_;
}
v_resetjp_3834_:
{
lean_object* v___x_3838_; 
if (v_isShared_3836_ == 0)
{
v___x_3838_ = v___x_3835_;
goto v_reusejp_3837_;
}
else
{
lean_object* v_reuseFailAlloc_3839_; 
v_reuseFailAlloc_3839_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3839_, 0, v_a_3833_);
v___x_3838_ = v_reuseFailAlloc_3839_;
goto v_reusejp_3837_;
}
v_reusejp_3837_:
{
return v___x_3838_;
}
}
}
else
{
lean_object* v_a_3841_; lean_object* v___x_3842_; lean_object* v_bs_x27_3843_; size_t v___x_3844_; size_t v___x_3845_; lean_object* v___x_3846_; 
v_a_3841_ = lean_ctor_get(v___x_3832_, 0);
lean_inc(v_a_3841_);
lean_dec_ref_known(v___x_3832_, 1);
v___x_3842_ = lean_unsigned_to_nat(0u);
v_bs_x27_3843_ = lean_array_uset(v_bs_3827_, v_i_3826_, v___x_3842_);
v___x_3844_ = ((size_t)1ULL);
v___x_3845_ = lean_usize_add(v_i_3826_, v___x_3844_);
v___x_3846_ = lean_array_uset(v_bs_x27_3843_, v_i_3826_, v_a_3841_);
v_i_3826_ = v___x_3845_;
v_bs_3827_ = v___x_3846_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0___boxed(lean_object* v_sz_3848_, lean_object* v_i_3849_, lean_object* v_bs_3850_){
_start:
{
size_t v_sz_boxed_3851_; size_t v_i_boxed_3852_; lean_object* v_res_3853_; 
v_sz_boxed_3851_ = lean_unbox_usize(v_sz_3848_);
lean_dec(v_sz_3848_);
v_i_boxed_3852_ = lean_unbox_usize(v_i_3849_);
lean_dec(v_i_3849_);
v_res_3853_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0(v_sz_boxed_3851_, v_i_boxed_3852_, v_bs_3850_);
return v_res_3853_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_moduleNames(lean_object* v_parsed_3854_){
_start:
{
lean_object* v___x_3855_; lean_object* v___x_3856_; size_t v_sz_3857_; size_t v___x_3858_; lean_object* v___x_3859_; 
v___x_3855_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__0));
v___x_3856_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_3854_, v___x_3855_);
v_sz_3857_ = lean_array_size(v___x_3856_);
v___x_3858_ = ((size_t)0ULL);
v___x_3859_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_moduleNames_spec__0(v_sz_3857_, v___x_3858_, v___x_3856_);
return v___x_3859_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_moduleNames___boxed(lean_object* v_parsed_3860_){
_start:
{
lean_object* v_res_3861_; 
v_res_3861_ = lp_leanfran_x2dcpp_Leanfran_Check_moduleNames(v_parsed_3860_);
lean_dec_ref(v_parsed_3860_);
return v_res_3861_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0(size_t v_sz_3864_, size_t v_i_3865_, lean_object* v_bs_3866_){
_start:
{
uint8_t v___x_3867_; 
v___x_3867_ = lean_usize_dec_lt(v_i_3865_, v_sz_3864_);
if (v___x_3867_ == 0)
{
lean_object* v___x_3868_; 
v___x_3868_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_3868_, 0, v_bs_3866_);
return v___x_3868_;
}
else
{
lean_object* v_v_3869_; lean_object* v___x_3870_; lean_object* v___x_3871_; lean_object* v___x_3872_; lean_object* v___x_3873_; 
v_v_3869_ = lean_array_uget_borrowed(v_bs_3866_, v_i_3865_);
v___x_3870_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__0));
v___x_3871_ = lean_unsigned_to_nat(0u);
v___x_3872_ = lean_box(0);
v___x_3873_ = l_String_splitOnAux(v_v_3869_, v___x_3870_, v___x_3871_, v___x_3871_, v___x_3871_, v___x_3872_);
if (lean_obj_tag(v___x_3873_) == 1)
{
lean_object* v_head_3874_; lean_object* v_tail_3875_; lean_object* v___x_3877_; uint8_t v_isShared_3878_; uint8_t v_isSharedCheck_3905_; 
v_head_3874_ = lean_ctor_get(v___x_3873_, 0);
v_tail_3875_ = lean_ctor_get(v___x_3873_, 1);
v_isSharedCheck_3905_ = !lean_is_exclusive(v___x_3873_);
if (v_isSharedCheck_3905_ == 0)
{
v___x_3877_ = v___x_3873_;
v_isShared_3878_ = v_isSharedCheck_3905_;
goto v_resetjp_3876_;
}
else
{
lean_inc(v_tail_3875_);
lean_inc(v_head_3874_);
lean_dec(v___x_3873_);
v___x_3877_ = lean_box(0);
v_isShared_3878_ = v_isSharedCheck_3905_;
goto v_resetjp_3876_;
}
v_resetjp_3876_:
{
uint8_t v___x_3879_; 
v___x_3879_ = l_List_isEmpty___redArg(v_tail_3875_);
if (v___x_3879_ == 0)
{
lean_object* v___x_3880_; lean_object* v___x_3881_; 
v___x_3880_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8));
v___x_3881_ = lp_leanfran_x2dcpp_Leanfran_Module_optionName(v___x_3880_, v_head_3874_);
if (lean_obj_tag(v___x_3881_) == 0)
{
lean_object* v_a_3882_; lean_object* v___x_3884_; uint8_t v_isShared_3885_; uint8_t v_isSharedCheck_3889_; 
lean_del_object(v___x_3877_);
lean_dec(v_tail_3875_);
lean_dec_ref(v_bs_3866_);
v_a_3882_ = lean_ctor_get(v___x_3881_, 0);
v_isSharedCheck_3889_ = !lean_is_exclusive(v___x_3881_);
if (v_isSharedCheck_3889_ == 0)
{
v___x_3884_ = v___x_3881_;
v_isShared_3885_ = v_isSharedCheck_3889_;
goto v_resetjp_3883_;
}
else
{
lean_inc(v_a_3882_);
lean_dec(v___x_3881_);
v___x_3884_ = lean_box(0);
v_isShared_3885_ = v_isSharedCheck_3889_;
goto v_resetjp_3883_;
}
v_resetjp_3883_:
{
lean_object* v___x_3887_; 
if (v_isShared_3885_ == 0)
{
v___x_3887_ = v___x_3884_;
goto v_reusejp_3886_;
}
else
{
lean_object* v_reuseFailAlloc_3888_; 
v_reuseFailAlloc_3888_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_3888_, 0, v_a_3882_);
v___x_3887_ = v_reuseFailAlloc_3888_;
goto v_reusejp_3886_;
}
v_reusejp_3886_:
{
return v___x_3887_;
}
}
}
else
{
lean_object* v_a_3890_; lean_object* v_bs_x27_3891_; lean_object* v___x_3892_; lean_object* v___x_3894_; 
v_a_3890_ = lean_ctor_get(v___x_3881_, 0);
lean_inc(v_a_3890_);
lean_dec_ref_known(v___x_3881_, 1);
v_bs_x27_3891_ = lean_array_uset(v_bs_3866_, v_i_3865_, v___x_3871_);
v___x_3892_ = l_String_intercalate(v___x_3870_, v_tail_3875_);
if (v_isShared_3878_ == 0)
{
lean_ctor_set_tag(v___x_3877_, 0);
lean_ctor_set(v___x_3877_, 1, v___x_3892_);
lean_ctor_set(v___x_3877_, 0, v_a_3890_);
v___x_3894_ = v___x_3877_;
goto v_reusejp_3893_;
}
else
{
lean_object* v_reuseFailAlloc_3899_; 
v_reuseFailAlloc_3899_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_3899_, 0, v_a_3890_);
lean_ctor_set(v_reuseFailAlloc_3899_, 1, v___x_3892_);
v___x_3894_ = v_reuseFailAlloc_3899_;
goto v_reusejp_3893_;
}
v_reusejp_3893_:
{
size_t v___x_3895_; size_t v___x_3896_; lean_object* v___x_3897_; 
v___x_3895_ = ((size_t)1ULL);
v___x_3896_ = lean_usize_add(v_i_3865_, v___x_3895_);
v___x_3897_ = lean_array_uset(v_bs_x27_3891_, v_i_3865_, v___x_3894_);
v_i_3865_ = v___x_3896_;
v_bs_3866_ = v___x_3897_;
goto _start;
}
}
}
else
{
lean_object* v___x_3900_; lean_object* v___x_3901_; lean_object* v___x_3902_; lean_object* v___x_3903_; lean_object* v___x_3904_; 
lean_inc(v_v_3869_);
lean_del_object(v___x_3877_);
lean_dec(v_tail_3875_);
lean_dec(v_head_3874_);
lean_dec_ref(v_bs_3866_);
v___x_3900_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__1));
v___x_3901_ = lean_string_append(v___x_3900_, v_v_3869_);
lean_dec(v_v_3869_);
v___x_3902_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1));
v___x_3903_ = lean_string_append(v___x_3901_, v___x_3902_);
v___x_3904_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3904_, 0, v___x_3903_);
return v___x_3904_;
}
}
}
else
{
lean_object* v___x_3906_; lean_object* v___x_3907_; lean_object* v___x_3908_; lean_object* v___x_3909_; lean_object* v___x_3910_; 
lean_inc(v_v_3869_);
lean_dec(v___x_3873_);
lean_dec_ref(v_bs_3866_);
v___x_3906_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___closed__1));
v___x_3907_ = lean_string_append(v___x_3906_, v_v_3869_);
lean_dec(v_v_3869_);
v___x_3908_ = ((lean_object*)(lp_leanfran_x2dcpp_Lean_Array_fromJson_x3f___at___00Leanfran_Check_readRefs_spec__0___closed__1));
v___x_3909_ = lean_string_append(v___x_3907_, v___x_3908_);
v___x_3910_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3910_, 0, v___x_3909_);
return v___x_3910_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0___boxed(lean_object* v_sz_3911_, lean_object* v_i_3912_, lean_object* v_bs_3913_){
_start:
{
size_t v_sz_boxed_3914_; size_t v_i_boxed_3915_; lean_object* v_res_3916_; 
v_sz_boxed_3914_ = lean_unbox_usize(v_sz_3911_);
lean_dec(v_sz_3911_);
v_i_boxed_3915_ = lean_unbox_usize(v_i_3912_);
lean_dec(v_i_3912_);
v_res_3916_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0(v_sz_boxed_3914_, v_i_boxed_3915_, v_bs_3913_);
return v_res_3916_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules(lean_object* v_parsed_3917_){
_start:
{
lean_object* v___x_3918_; lean_object* v___x_3919_; size_t v_sz_3920_; size_t v___x_3921_; lean_object* v___x_3922_; 
v___x_3918_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__8));
v___x_3919_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_3917_, v___x_3918_);
v_sz_3920_ = lean_array_size(v___x_3919_);
v___x_3921_ = ((size_t)0ULL);
v___x_3922_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_rejectedModules_spec__0(v_sz_3920_, v___x_3921_, v___x_3919_);
return v___x_3922_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules___boxed(lean_object* v_parsed_3923_){
_start:
{
lean_object* v_res_3924_; 
v_res_3924_ = lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules(v_parsed_3923_);
lean_dec_ref(v_parsed_3923_);
return v_res_3924_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run(lean_object* v_lang_3927_, lean_object* v_policy_3928_, lean_object* v_parsed_3929_){
_start:
{
lean_object* v_a_3932_; lean_object* v___x_3938_; 
v___x_3938_ = lp_leanfran_x2dcpp_Leanfran_Check_moduleNames(v_parsed_3929_);
if (lean_obj_tag(v___x_3938_) == 0)
{
lean_object* v_a_3939_; 
lean_dec_ref(v_policy_3928_);
v_a_3939_ = lean_ctor_get(v___x_3938_, 0);
lean_inc(v_a_3939_);
lean_dec_ref_known(v___x_3938_, 1);
v_a_3932_ = v_a_3939_;
goto v___jp_3931_;
}
else
{
lean_object* v_a_3940_; lean_object* v___x_3941_; 
v_a_3940_ = lean_ctor_get(v___x_3938_, 0);
lean_inc(v_a_3940_);
lean_dec_ref_known(v___x_3938_, 1);
v___x_3941_ = lp_leanfran_x2dcpp_Leanfran_Check_rejectedModules(v_parsed_3929_);
if (lean_obj_tag(v___x_3941_) == 0)
{
lean_object* v_a_3942_; 
lean_dec(v_a_3940_);
lean_dec_ref(v_policy_3928_);
v_a_3942_ = lean_ctor_get(v___x_3941_, 0);
lean_inc(v_a_3942_);
lean_dec_ref_known(v___x_3941_, 1);
v_a_3932_ = v_a_3942_;
goto v___jp_3931_;
}
else
{
lean_object* v_a_3943_; lean_object* v___x_3944_; lean_object* v___x_3945_; lean_object* v___x_3946_; lean_object* v___x_3947_; lean_object* v___x_3948_; size_t v_sz_3949_; size_t v___x_3950_; lean_object* v___x_3951_; lean_object* v___x_3952_; lean_object* v___x_3953_; 
v_a_3943_ = lean_ctor_get(v___x_3941_, 0);
lean_inc(v_a_3943_);
lean_dec_ref_known(v___x_3941_, 1);
v___x_3944_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__4));
v___x_3945_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___x_3946_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(v_parsed_3929_, v___x_3944_, v___x_3945_);
v___x_3947_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12));
v___x_3948_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_3929_, v___x_3947_);
v_sz_3949_ = lean_array_size(v___x_3948_);
v___x_3950_ = ((size_t)0ULL);
v___x_3951_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(v_sz_3949_, v___x_3950_, v___x_3948_);
v___x_3952_ = lean_box(0);
v___x_3953_ = lp_leanfran_x2dcpp_Leanfran_Check_check(v_policy_3928_, v___x_3946_, v_a_3940_, v___x_3951_, v___x_3952_, v_a_3943_);
lean_dec(v_a_3943_);
return v___x_3953_;
}
}
v___jp_3931_:
{
lean_object* v___x_3933_; lean_object* v___x_3934_; lean_object* v___x_3935_; lean_object* v___x_3936_; lean_object* v___x_3937_; 
v___x_3933_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_run___closed__0));
v___x_3934_ = lean_string_append(v___x_3933_, v_lang_3927_);
v___x_3935_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_run___closed__1));
v___x_3936_ = lean_string_append(v___x_3934_, v___x_3935_);
v___x_3937_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_3936_, v_a_3932_);
lean_dec_ref(v_a_3932_);
lean_dec_ref(v___x_3936_);
return v___x_3937_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_run___boxed(lean_object* v_lang_3954_, lean_object* v_policy_3955_, lean_object* v_parsed_3956_, lean_object* v_a_3957_){
_start:
{
lean_object* v_res_3958_; 
v_res_3958_ = lp_leanfran_x2dcpp_Leanfran_Check_run(v_lang_3954_, v_policy_3955_, v_parsed_3956_);
lean_dec_ref(v_parsed_3956_);
lean_dec_ref(v_lang_3954_);
return v_res_3958_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_command(lean_object* v_lang_3962_, lean_object* v_policy_3963_){
_start:
{
lean_object* v___x_3964_; lean_object* v___x_3965_; lean_object* v___x_3966_; lean_object* v___x_3967_; lean_object* v___x_3968_; lean_object* v___x_3969_; 
v___x_3964_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_command___closed__0));
v___x_3965_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_command___closed__1));
v___x_3966_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options));
v___x_3967_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_command___closed__2));
v___x_3968_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Check_run___boxed), 4, 2);
lean_closure_set(v___x_3968_, 0, v_lang_3962_);
lean_closure_set(v___x_3968_, 1, v_policy_3963_);
v___x_3969_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_3969_, 0, v___x_3964_);
lean_ctor_set(v___x_3969_, 1, v___x_3965_);
lean_ctor_set(v___x_3969_, 2, v___x_3966_);
lean_ctor_set(v___x_3969_, 3, v___x_3967_);
lean_ctor_set(v___x_3969_, 4, v___x_3968_);
return v___x_3969_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart(lean_object* v_x_3970_){
_start:
{
if (lean_obj_tag(v_x_3970_) == 1)
{
lean_object* v_str_3971_; 
v_str_3971_ = lean_ctor_get(v_x_3970_, 1);
lean_inc_ref(v_str_3971_);
return v_str_3971_;
}
else
{
lean_object* v___x_3972_; 
v___x_3972_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
return v___x_3972_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart___boxed(lean_object* v_x_3973_){
_start:
{
lean_object* v_res_3974_; 
v_res_3974_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart(v_x_3973_);
lean_dec(v_x_3973_);
return v_res_3974_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00Leanfran_Check_declarations_spec__4(lean_object* v_x_3975_, lean_object* v_x_3976_){
_start:
{
if (lean_obj_tag(v_x_3976_) == 0)
{
return v_x_3975_;
}
else
{
lean_object* v_value_3977_; lean_object* v_tail_3978_; lean_object* v___x_3979_; 
v_value_3977_ = lean_ctor_get(v_x_3976_, 1);
lean_inc(v_value_3977_);
v_tail_3978_ = lean_ctor_get(v_x_3976_, 2);
lean_inc(v_tail_3978_);
lean_dec_ref_known(v_x_3976_, 3);
v___x_3979_ = lean_array_push(v_x_3975_, v_value_3977_);
v_x_3975_ = v___x_3979_;
v_x_3976_ = v_tail_3978_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5(lean_object* v_as_3981_, size_t v_i_3982_, size_t v_stop_3983_, lean_object* v_b_3984_){
_start:
{
uint8_t v___x_3985_; 
v___x_3985_ = lean_usize_dec_eq(v_i_3982_, v_stop_3983_);
if (v___x_3985_ == 0)
{
lean_object* v___x_3986_; lean_object* v___x_3987_; size_t v___x_3988_; size_t v___x_3989_; 
v___x_3986_ = lean_array_uget_borrowed(v_as_3981_, v_i_3982_);
lean_inc(v___x_3986_);
v___x_3987_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_foldlM___at___00Leanfran_Check_declarations_spec__4(v_b_3984_, v___x_3986_);
v___x_3988_ = ((size_t)1ULL);
v___x_3989_ = lean_usize_add(v_i_3982_, v___x_3988_);
v_i_3982_ = v___x_3989_;
v_b_3984_ = v___x_3987_;
goto _start;
}
else
{
return v_b_3984_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5___boxed(lean_object* v_as_3991_, lean_object* v_i_3992_, lean_object* v_stop_3993_, lean_object* v_b_3994_){
_start:
{
size_t v_i_boxed_3995_; size_t v_stop_boxed_3996_; lean_object* v_res_3997_; 
v_i_boxed_3995_ = lean_unbox_usize(v_i_3992_);
lean_dec(v_i_3992_);
v_stop_boxed_3996_ = lean_unbox_usize(v_stop_3993_);
lean_dec(v_stop_3993_);
v_res_3997_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5(v_as_3991_, v_i_boxed_3995_, v_stop_boxed_3996_, v_b_3994_);
lean_dec_ref(v_as_3991_);
return v_res_3997_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg(lean_object* v_a_3998_, lean_object* v_fallback_3999_, lean_object* v_x_4000_){
_start:
{
if (lean_obj_tag(v_x_4000_) == 0)
{
lean_inc(v_fallback_3999_);
return v_fallback_3999_;
}
else
{
lean_object* v_key_4001_; lean_object* v_value_4002_; lean_object* v_tail_4003_; uint8_t v___x_4004_; 
v_key_4001_ = lean_ctor_get(v_x_4000_, 0);
v_value_4002_ = lean_ctor_get(v_x_4000_, 1);
v_tail_4003_ = lean_ctor_get(v_x_4000_, 2);
v___x_4004_ = lean_name_eq(v_key_4001_, v_a_3998_);
if (v___x_4004_ == 0)
{
v_x_4000_ = v_tail_4003_;
goto _start;
}
else
{
lean_inc(v_value_4002_);
return v_value_4002_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg___boxed(lean_object* v_a_4006_, lean_object* v_fallback_4007_, lean_object* v_x_4008_){
_start:
{
lean_object* v_res_4009_; 
v_res_4009_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg(v_a_4006_, v_fallback_4007_, v_x_4008_);
lean_dec(v_x_4008_);
lean_dec(v_fallback_4007_);
lean_dec(v_a_4006_);
return v_res_4009_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg(lean_object* v_m_4010_, lean_object* v_a_4011_, lean_object* v_fallback_4012_){
_start:
{
lean_object* v_buckets_4013_; lean_object* v___x_4014_; uint64_t v___y_4016_; 
v_buckets_4013_ = lean_ctor_get(v_m_4010_, 1);
v___x_4014_ = lean_array_get_size(v_buckets_4013_);
if (lean_obj_tag(v_a_4011_) == 0)
{
uint64_t v___x_4030_; 
v___x_4030_ = 1723ULL;
v___y_4016_ = v___x_4030_;
goto v___jp_4015_;
}
else
{
uint64_t v_hash_4031_; 
v_hash_4031_ = lean_ctor_get_uint64(v_a_4011_, sizeof(void*)*2);
v___y_4016_ = v_hash_4031_;
goto v___jp_4015_;
}
v___jp_4015_:
{
uint64_t v___x_4017_; uint64_t v___x_4018_; uint64_t v_fold_4019_; uint64_t v___x_4020_; uint64_t v___x_4021_; uint64_t v___x_4022_; size_t v___x_4023_; size_t v___x_4024_; size_t v___x_4025_; size_t v___x_4026_; size_t v___x_4027_; lean_object* v___x_4028_; lean_object* v___x_4029_; 
v___x_4017_ = 32ULL;
v___x_4018_ = lean_uint64_shift_right(v___y_4016_, v___x_4017_);
v_fold_4019_ = lean_uint64_xor(v___y_4016_, v___x_4018_);
v___x_4020_ = 16ULL;
v___x_4021_ = lean_uint64_shift_right(v_fold_4019_, v___x_4020_);
v___x_4022_ = lean_uint64_xor(v_fold_4019_, v___x_4021_);
v___x_4023_ = lean_uint64_to_usize(v___x_4022_);
v___x_4024_ = lean_usize_of_nat(v___x_4014_);
v___x_4025_ = ((size_t)1ULL);
v___x_4026_ = lean_usize_sub(v___x_4024_, v___x_4025_);
v___x_4027_ = lean_usize_land(v___x_4023_, v___x_4026_);
v___x_4028_ = lean_array_uget_borrowed(v_buckets_4013_, v___x_4027_);
v___x_4029_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg(v_a_4011_, v_fallback_4012_, v___x_4028_);
return v___x_4029_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg___boxed(lean_object* v_m_4032_, lean_object* v_a_4033_, lean_object* v_fallback_4034_){
_start:
{
lean_object* v_res_4035_; 
v_res_4035_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg(v_m_4032_, v_a_4033_, v_fallback_4034_);
lean_dec(v_fallback_4034_);
lean_dec(v_a_4033_);
lean_dec_ref(v_m_4032_);
return v_res_4035_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg(uint8_t v___y_4036_, lean_object* v_a_4037_, lean_object* v___y_4038_, lean_object* v___y_4039_, lean_object* v___y_4040_, lean_object* v___y_4041_){
_start:
{
lean_object* v___x_4043_; 
lean_inc(v_a_4037_);
v___x_4043_ = lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(v_a_4037_, v___y_4038_, v___y_4039_, v___y_4040_, v___y_4041_);
if (lean_obj_tag(v___x_4043_) == 0)
{
lean_object* v_a_4044_; lean_object* v___x_4046_; uint8_t v_isShared_4047_; uint8_t v_isSharedCheck_4061_; 
v_a_4044_ = lean_ctor_get(v___x_4043_, 0);
v_isSharedCheck_4061_ = !lean_is_exclusive(v___x_4043_);
if (v_isSharedCheck_4061_ == 0)
{
v___x_4046_ = v___x_4043_;
v_isShared_4047_ = v_isSharedCheck_4061_;
goto v_resetjp_4045_;
}
else
{
lean_inc(v_a_4044_);
lean_dec(v___x_4043_);
v___x_4046_ = lean_box(0);
v_isShared_4047_ = v_isSharedCheck_4061_;
goto v_resetjp_4045_;
}
v_resetjp_4045_:
{
if (lean_obj_tag(v_a_4044_) == 0)
{
if (v___y_4036_ == 0)
{
lean_object* v___x_4049_; 
if (v_isShared_4047_ == 0)
{
lean_ctor_set(v___x_4046_, 0, v_a_4037_);
v___x_4049_ = v___x_4046_;
goto v_reusejp_4048_;
}
else
{
lean_object* v_reuseFailAlloc_4050_; 
v_reuseFailAlloc_4050_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4050_, 0, v_a_4037_);
v___x_4049_ = v_reuseFailAlloc_4050_;
goto v_reusejp_4048_;
}
v_reusejp_4048_:
{
return v___x_4049_;
}
}
else
{
uint8_t v___x_4051_; 
v___x_4051_ = l_Lean_Name_isAnonymous(v_a_4037_);
if (v___x_4051_ == 0)
{
lean_del_object(v___x_4046_);
if (lean_obj_tag(v_a_4037_) == 0)
{
goto _start;
}
else
{
lean_object* v_pre_4053_; 
v_pre_4053_ = lean_ctor_get(v_a_4037_, 0);
lean_inc(v_pre_4053_);
lean_dec(v_a_4037_);
v_a_4037_ = v_pre_4053_;
goto _start;
}
}
else
{
lean_object* v___x_4056_; 
if (v_isShared_4047_ == 0)
{
lean_ctor_set(v___x_4046_, 0, v_a_4037_);
v___x_4056_ = v___x_4046_;
goto v_reusejp_4055_;
}
else
{
lean_object* v_reuseFailAlloc_4057_; 
v_reuseFailAlloc_4057_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4057_, 0, v_a_4037_);
v___x_4056_ = v_reuseFailAlloc_4057_;
goto v_reusejp_4055_;
}
v_reusejp_4055_:
{
return v___x_4056_;
}
}
}
}
else
{
lean_object* v___x_4059_; 
lean_dec_ref_known(v_a_4044_, 1);
if (v_isShared_4047_ == 0)
{
lean_ctor_set(v___x_4046_, 0, v_a_4037_);
v___x_4059_ = v___x_4046_;
goto v_reusejp_4058_;
}
else
{
lean_object* v_reuseFailAlloc_4060_; 
v_reuseFailAlloc_4060_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4060_, 0, v_a_4037_);
v___x_4059_ = v_reuseFailAlloc_4060_;
goto v_reusejp_4058_;
}
v_reusejp_4058_:
{
return v___x_4059_;
}
}
}
}
else
{
lean_object* v_a_4062_; lean_object* v___x_4064_; uint8_t v_isShared_4065_; uint8_t v_isSharedCheck_4069_; 
lean_dec(v_a_4037_);
v_a_4062_ = lean_ctor_get(v___x_4043_, 0);
v_isSharedCheck_4069_ = !lean_is_exclusive(v___x_4043_);
if (v_isSharedCheck_4069_ == 0)
{
v___x_4064_ = v___x_4043_;
v_isShared_4065_ = v_isSharedCheck_4069_;
goto v_resetjp_4063_;
}
else
{
lean_inc(v_a_4062_);
lean_dec(v___x_4043_);
v___x_4064_ = lean_box(0);
v_isShared_4065_ = v_isSharedCheck_4069_;
goto v_resetjp_4063_;
}
v_resetjp_4063_:
{
lean_object* v___x_4067_; 
if (v_isShared_4065_ == 0)
{
v___x_4067_ = v___x_4064_;
goto v_reusejp_4066_;
}
else
{
lean_object* v_reuseFailAlloc_4068_; 
v_reuseFailAlloc_4068_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4068_, 0, v_a_4062_);
v___x_4067_ = v_reuseFailAlloc_4068_;
goto v_reusejp_4066_;
}
v_reusejp_4066_:
{
return v___x_4067_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg___boxed(lean_object* v___y_4070_, lean_object* v_a_4071_, lean_object* v___y_4072_, lean_object* v___y_4073_, lean_object* v___y_4074_, lean_object* v___y_4075_, lean_object* v___y_4076_){
_start:
{
uint8_t v___y_5919__boxed_4077_; lean_object* v_res_4078_; 
v___y_5919__boxed_4077_ = lean_unbox(v___y_4070_);
v_res_4078_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg(v___y_5919__boxed_4077_, v_a_4071_, v___y_4072_, v___y_4073_, v___y_4074_, v___y_4075_);
lean_dec(v___y_4075_);
lean_dec_ref(v___y_4074_);
lean_dec(v___y_4073_);
lean_dec_ref(v___y_4072_);
return v_res_4078_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1(void){
_start:
{
lean_object* v___x_4080_; lean_object* v___x_4081_; 
v___x_4080_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__0));
v___x_4081_ = lean_string_utf8_byte_size(v___x_4080_);
return v___x_4081_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2(lean_object* v___x_4082_, lean_object* v_val_4083_, lean_object* v___x_4084_, lean_object* v_as_4085_, size_t v_sz_4086_, size_t v_i_4087_, lean_object* v_b_4088_, lean_object* v___y_4089_, lean_object* v___y_4090_, lean_object* v___y_4091_, lean_object* v___y_4092_){
_start:
{
lean_object* v_a_4095_; lean_object* v___y_4100_; lean_object* v___y_4101_; uint8_t v___x_4103_; 
v___x_4103_ = lean_usize_dec_lt(v_i_4087_, v_sz_4086_);
if (v___x_4103_ == 0)
{
lean_object* v___x_4104_; 
lean_dec_ref(v___x_4082_);
v___x_4104_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4104_, 0, v_b_4088_);
return v___x_4104_;
}
else
{
lean_object* v_a_4105_; uint8_t v___y_4107_; lean_object* v_name_4108_; lean_object* v___y_4109_; lean_object* v___y_4110_; lean_object* v___y_4111_; lean_object* v___y_4112_; uint8_t v___y_4163_; uint8_t v___y_4164_; uint8_t v___y_4176_; uint8_t v___y_4185_; uint8_t v___y_4186_; uint8_t v___x_4187_; lean_object* v___x_4188_; 
v_a_4105_ = lean_array_uget_borrowed(v_as_4085_, v_i_4087_);
v___x_4187_ = 0;
lean_inc(v_a_4105_);
lean_inc_ref(v___x_4082_);
v___x_4188_ = l_Lean_Environment_find_x3f(v___x_4082_, v_a_4105_, v___x_4187_);
if (lean_obj_tag(v___x_4188_) == 1)
{
lean_object* v_val_4189_; uint8_t v___x_4190_; uint8_t v___y_4192_; 
v_val_4189_ = lean_ctor_get(v___x_4188_, 0);
lean_inc(v_val_4189_);
lean_dec_ref_known(v___x_4188_, 1);
v___x_4190_ = lean_nat_dec_lt(v_val_4083_, v___x_4084_);
if (lean_obj_tag(v_val_4189_) == 2)
{
if (v___x_4190_ == 0)
{
v___y_4192_ = v___x_4190_;
goto v___jp_4191_;
}
else
{
lean_dec_ref_known(v_val_4189_, 1);
v___y_4176_ = v___x_4190_;
goto v___jp_4175_;
}
}
else
{
v___y_4192_ = v___x_4187_;
goto v___jp_4191_;
}
v___jp_4191_:
{
switch(lean_obj_tag(v_val_4189_))
{
case 1:
{
lean_dec_ref_known(v_val_4189_, 1);
v___y_4185_ = v___y_4192_;
v___y_4186_ = v___x_4190_;
goto v___jp_4184_;
}
case 3:
{
lean_dec_ref_known(v_val_4189_, 1);
v___y_4185_ = v___y_4192_;
v___y_4186_ = v___x_4190_;
goto v___jp_4184_;
}
default: 
{
lean_dec(v_val_4189_);
v_a_4095_ = v_b_4088_;
goto v___jp_4094_;
}
}
}
}
else
{
lean_dec(v___x_4188_);
v_a_4095_ = v_b_4088_;
goto v___jp_4094_;
}
v___jp_4106_:
{
lean_object* v___x_4113_; 
lean_inc(v_name_4108_);
v___x_4113_ = lp_leanfran_x2dcpp_Lean_findDeclarationRanges_x3f___at___00Leanfran_Check_checkObligation_spec__0(v_name_4108_, v___y_4109_, v___y_4110_, v___y_4111_, v___y_4112_);
if (lean_obj_tag(v___x_4113_) == 0)
{
lean_object* v_a_4114_; 
v_a_4114_ = lean_ctor_get(v___x_4113_, 0);
lean_inc(v_a_4114_);
lean_dec_ref_known(v___x_4113_, 1);
if (lean_obj_tag(v_a_4114_) == 1)
{
lean_object* v_val_4115_; lean_object* v_selectionRange_4116_; lean_object* v_pos_4117_; lean_object* v___x_4119_; uint8_t v_isShared_4120_; uint8_t v_isSharedCheck_4150_; 
v_val_4115_ = lean_ctor_get(v_a_4114_, 0);
lean_inc(v_val_4115_);
lean_dec_ref_known(v_a_4114_, 1);
v_selectionRange_4116_ = lean_ctor_get(v_val_4115_, 1);
lean_inc_ref(v_selectionRange_4116_);
lean_dec(v_val_4115_);
v_pos_4117_ = lean_ctor_get(v_selectionRange_4116_, 0);
v_isSharedCheck_4150_ = !lean_is_exclusive(v_selectionRange_4116_);
if (v_isSharedCheck_4150_ == 0)
{
lean_object* v_unused_4151_; lean_object* v_unused_4152_; lean_object* v_unused_4153_; 
v_unused_4151_ = lean_ctor_get(v_selectionRange_4116_, 3);
lean_dec(v_unused_4151_);
v_unused_4152_ = lean_ctor_get(v_selectionRange_4116_, 2);
lean_dec(v_unused_4152_);
v_unused_4153_ = lean_ctor_get(v_selectionRange_4116_, 1);
lean_dec(v_unused_4153_);
v___x_4119_ = v_selectionRange_4116_;
v_isShared_4120_ = v_isSharedCheck_4150_;
goto v_resetjp_4118_;
}
else
{
lean_inc(v_pos_4117_);
lean_dec(v_selectionRange_4116_);
v___x_4119_ = lean_box(0);
v_isShared_4120_ = v_isSharedCheck_4150_;
goto v_resetjp_4118_;
}
v_resetjp_4118_:
{
lean_object* v___x_4121_; lean_object* v___x_4123_; 
v___x_4121_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
lean_inc(v_name_4108_);
if (v_isShared_4120_ == 0)
{
lean_ctor_set(v___x_4119_, 3, v___x_4121_);
lean_ctor_set(v___x_4119_, 2, v___x_4121_);
lean_ctor_set(v___x_4119_, 1, v_pos_4117_);
lean_ctor_set(v___x_4119_, 0, v_name_4108_);
v___x_4123_ = v___x_4119_;
goto v_reusejp_4122_;
}
else
{
lean_object* v_reuseFailAlloc_4149_; 
v_reuseFailAlloc_4149_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_4149_, 0, v_name_4108_);
lean_ctor_set(v_reuseFailAlloc_4149_, 1, v_pos_4117_);
lean_ctor_set(v_reuseFailAlloc_4149_, 2, v___x_4121_);
lean_ctor_set(v_reuseFailAlloc_4149_, 3, v___x_4121_);
v___x_4123_ = v_reuseFailAlloc_4149_;
goto v_reusejp_4122_;
}
v_reusejp_4122_:
{
lean_object* v___x_4124_; 
v___x_4124_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg(v_b_4088_, v_name_4108_, v___x_4123_);
lean_dec_ref(v___x_4123_);
if (v___y_4107_ == 0)
{
lean_object* v_name_4125_; lean_object* v_position_4126_; lean_object* v_theorems_4127_; lean_object* v_values_4128_; lean_object* v___x_4130_; uint8_t v_isShared_4131_; uint8_t v_isSharedCheck_4136_; 
v_name_4125_ = lean_ctor_get(v___x_4124_, 0);
v_position_4126_ = lean_ctor_get(v___x_4124_, 1);
v_theorems_4127_ = lean_ctor_get(v___x_4124_, 2);
v_values_4128_ = lean_ctor_get(v___x_4124_, 3);
v_isSharedCheck_4136_ = !lean_is_exclusive(v___x_4124_);
if (v_isSharedCheck_4136_ == 0)
{
v___x_4130_ = v___x_4124_;
v_isShared_4131_ = v_isSharedCheck_4136_;
goto v_resetjp_4129_;
}
else
{
lean_inc(v_values_4128_);
lean_inc(v_theorems_4127_);
lean_inc(v_position_4126_);
lean_inc(v_name_4125_);
lean_dec(v___x_4124_);
v___x_4130_ = lean_box(0);
v_isShared_4131_ = v_isSharedCheck_4136_;
goto v_resetjp_4129_;
}
v_resetjp_4129_:
{
lean_object* v___x_4132_; lean_object* v___x_4134_; 
lean_inc(v_a_4105_);
v___x_4132_ = lean_array_push(v_values_4128_, v_a_4105_);
if (v_isShared_4131_ == 0)
{
lean_ctor_set(v___x_4130_, 3, v___x_4132_);
v___x_4134_ = v___x_4130_;
goto v_reusejp_4133_;
}
else
{
lean_object* v_reuseFailAlloc_4135_; 
v_reuseFailAlloc_4135_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_4135_, 0, v_name_4125_);
lean_ctor_set(v_reuseFailAlloc_4135_, 1, v_position_4126_);
lean_ctor_set(v_reuseFailAlloc_4135_, 2, v_theorems_4127_);
lean_ctor_set(v_reuseFailAlloc_4135_, 3, v___x_4132_);
v___x_4134_ = v_reuseFailAlloc_4135_;
goto v_reusejp_4133_;
}
v_reusejp_4133_:
{
v___y_4100_ = v_name_4108_;
v___y_4101_ = v___x_4134_;
goto v___jp_4099_;
}
}
}
else
{
lean_object* v_name_4137_; lean_object* v_position_4138_; lean_object* v_theorems_4139_; lean_object* v_values_4140_; lean_object* v___x_4142_; uint8_t v_isShared_4143_; uint8_t v_isSharedCheck_4148_; 
v_name_4137_ = lean_ctor_get(v___x_4124_, 0);
v_position_4138_ = lean_ctor_get(v___x_4124_, 1);
v_theorems_4139_ = lean_ctor_get(v___x_4124_, 2);
v_values_4140_ = lean_ctor_get(v___x_4124_, 3);
v_isSharedCheck_4148_ = !lean_is_exclusive(v___x_4124_);
if (v_isSharedCheck_4148_ == 0)
{
v___x_4142_ = v___x_4124_;
v_isShared_4143_ = v_isSharedCheck_4148_;
goto v_resetjp_4141_;
}
else
{
lean_inc(v_values_4140_);
lean_inc(v_theorems_4139_);
lean_inc(v_position_4138_);
lean_inc(v_name_4137_);
lean_dec(v___x_4124_);
v___x_4142_ = lean_box(0);
v_isShared_4143_ = v_isSharedCheck_4148_;
goto v_resetjp_4141_;
}
v_resetjp_4141_:
{
lean_object* v___x_4144_; lean_object* v___x_4146_; 
lean_inc(v_a_4105_);
v___x_4144_ = lean_array_push(v_theorems_4139_, v_a_4105_);
if (v_isShared_4143_ == 0)
{
lean_ctor_set(v___x_4142_, 2, v___x_4144_);
v___x_4146_ = v___x_4142_;
goto v_reusejp_4145_;
}
else
{
lean_object* v_reuseFailAlloc_4147_; 
v_reuseFailAlloc_4147_ = lean_alloc_ctor(0, 4, 0);
lean_ctor_set(v_reuseFailAlloc_4147_, 0, v_name_4137_);
lean_ctor_set(v_reuseFailAlloc_4147_, 1, v_position_4138_);
lean_ctor_set(v_reuseFailAlloc_4147_, 2, v___x_4144_);
lean_ctor_set(v_reuseFailAlloc_4147_, 3, v_values_4140_);
v___x_4146_ = v_reuseFailAlloc_4147_;
goto v_reusejp_4145_;
}
v_reusejp_4145_:
{
v___y_4100_ = v_name_4108_;
v___y_4101_ = v___x_4146_;
goto v___jp_4099_;
}
}
}
}
}
}
else
{
lean_dec(v_a_4114_);
lean_dec(v_name_4108_);
v_a_4095_ = v_b_4088_;
goto v___jp_4094_;
}
}
else
{
lean_object* v_a_4154_; lean_object* v___x_4156_; uint8_t v_isShared_4157_; uint8_t v_isSharedCheck_4161_; 
lean_dec(v_name_4108_);
lean_dec_ref(v_b_4088_);
lean_dec_ref(v___x_4082_);
v_a_4154_ = lean_ctor_get(v___x_4113_, 0);
v_isSharedCheck_4161_ = !lean_is_exclusive(v___x_4113_);
if (v_isSharedCheck_4161_ == 0)
{
v___x_4156_ = v___x_4113_;
v_isShared_4157_ = v_isSharedCheck_4161_;
goto v_resetjp_4155_;
}
else
{
lean_inc(v_a_4154_);
lean_dec(v___x_4113_);
v___x_4156_ = lean_box(0);
v_isShared_4157_ = v_isSharedCheck_4161_;
goto v_resetjp_4155_;
}
v_resetjp_4155_:
{
lean_object* v___x_4159_; 
if (v_isShared_4157_ == 0)
{
v___x_4159_ = v___x_4156_;
goto v_reusejp_4158_;
}
else
{
lean_object* v_reuseFailAlloc_4160_; 
v_reuseFailAlloc_4160_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4160_, 0, v_a_4154_);
v___x_4159_ = v_reuseFailAlloc_4160_;
goto v_reusejp_4158_;
}
v_reusejp_4158_:
{
return v___x_4159_;
}
}
}
}
v___jp_4162_:
{
lean_object* v___x_4165_; 
lean_inc(v_a_4105_);
v___x_4165_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg(v___y_4164_, v_a_4105_, v___y_4089_, v___y_4090_, v___y_4091_, v___y_4092_);
if (lean_obj_tag(v___x_4165_) == 0)
{
lean_object* v_a_4166_; 
v_a_4166_ = lean_ctor_get(v___x_4165_, 0);
lean_inc(v_a_4166_);
lean_dec_ref_known(v___x_4165_, 1);
v___y_4107_ = v___y_4163_;
v_name_4108_ = v_a_4166_;
v___y_4109_ = v___y_4089_;
v___y_4110_ = v___y_4090_;
v___y_4111_ = v___y_4091_;
v___y_4112_ = v___y_4092_;
goto v___jp_4106_;
}
else
{
lean_object* v_a_4167_; lean_object* v___x_4169_; uint8_t v_isShared_4170_; uint8_t v_isSharedCheck_4174_; 
lean_dec_ref(v_b_4088_);
lean_dec_ref(v___x_4082_);
v_a_4167_ = lean_ctor_get(v___x_4165_, 0);
v_isSharedCheck_4174_ = !lean_is_exclusive(v___x_4165_);
if (v_isSharedCheck_4174_ == 0)
{
v___x_4169_ = v___x_4165_;
v_isShared_4170_ = v_isSharedCheck_4174_;
goto v_resetjp_4168_;
}
else
{
lean_inc(v_a_4167_);
lean_dec(v___x_4165_);
v___x_4169_ = lean_box(0);
v_isShared_4170_ = v_isSharedCheck_4174_;
goto v_resetjp_4168_;
}
v_resetjp_4168_:
{
lean_object* v___x_4172_; 
if (v_isShared_4170_ == 0)
{
v___x_4172_ = v___x_4169_;
goto v_reusejp_4171_;
}
else
{
lean_object* v_reuseFailAlloc_4173_; 
v_reuseFailAlloc_4173_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4173_, 0, v_a_4167_);
v___x_4172_ = v_reuseFailAlloc_4173_;
goto v_reusejp_4171_;
}
v_reusejp_4171_:
{
return v___x_4172_;
}
}
}
}
v___jp_4175_:
{
lean_object* v___x_4177_; lean_object* v___x_4178_; lean_object* v___x_4179_; lean_object* v___x_4180_; uint8_t v___x_4181_; 
v___x_4177_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_lastPart(v_a_4105_);
v___x_4178_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__0));
v___x_4179_ = lean_string_utf8_byte_size(v___x_4177_);
v___x_4180_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___closed__1);
v___x_4181_ = lean_nat_dec_le(v___x_4180_, v___x_4179_);
if (v___x_4181_ == 0)
{
lean_dec_ref(v___x_4177_);
lean_inc(v_a_4105_);
v___y_4107_ = v___y_4176_;
v_name_4108_ = v_a_4105_;
v___y_4109_ = v___y_4089_;
v___y_4110_ = v___y_4090_;
v___y_4111_ = v___y_4091_;
v___y_4112_ = v___y_4092_;
goto v___jp_4106_;
}
else
{
lean_object* v___x_4182_; uint8_t v___x_4183_; 
v___x_4182_ = lean_unsigned_to_nat(0u);
v___x_4183_ = lean_string_memcmp(v___x_4177_, v___x_4178_, v___x_4182_, v___x_4182_, v___x_4180_);
lean_dec_ref(v___x_4177_);
if (v___x_4183_ == 0)
{
lean_inc(v_a_4105_);
v___y_4107_ = v___y_4176_;
v_name_4108_ = v_a_4105_;
v___y_4109_ = v___y_4089_;
v___y_4110_ = v___y_4090_;
v___y_4111_ = v___y_4091_;
v___y_4112_ = v___y_4092_;
goto v___jp_4106_;
}
else
{
v___y_4163_ = v___y_4176_;
v___y_4164_ = v___x_4183_;
goto v___jp_4162_;
}
}
}
v___jp_4184_:
{
if (v___y_4186_ == 0)
{
v___y_4176_ = v___y_4185_;
goto v___jp_4175_;
}
else
{
v___y_4163_ = v___y_4185_;
v___y_4164_ = v___y_4186_;
goto v___jp_4162_;
}
}
}
v___jp_4094_:
{
size_t v___x_4096_; size_t v___x_4097_; 
v___x_4096_ = ((size_t)1ULL);
v___x_4097_ = lean_usize_add(v_i_4087_, v___x_4096_);
v_i_4087_ = v___x_4097_;
v_b_4088_ = v_a_4095_;
goto _start;
}
v___jp_4099_:
{
lean_object* v___x_4102_; 
v___x_4102_ = l_Std_DHashMap_Internal_Raw_u2080_insert___at___00Lean_Elab_Do_declareMutVar_spec__0___redArg(v_b_4088_, v___y_4100_, v___y_4101_);
v_a_4095_ = v___x_4102_;
goto v___jp_4094_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2___boxed(lean_object* v___x_4193_, lean_object* v_val_4194_, lean_object* v___x_4195_, lean_object* v_as_4196_, lean_object* v_sz_4197_, lean_object* v_i_4198_, lean_object* v_b_4199_, lean_object* v___y_4200_, lean_object* v___y_4201_, lean_object* v___y_4202_, lean_object* v___y_4203_, lean_object* v___y_4204_){
_start:
{
size_t v_sz_boxed_4205_; size_t v_i_boxed_4206_; lean_object* v_res_4207_; 
v_sz_boxed_4205_ = lean_unbox_usize(v_sz_4197_);
lean_dec(v_sz_4197_);
v_i_boxed_4206_ = lean_unbox_usize(v_i_4198_);
lean_dec(v_i_4198_);
v_res_4207_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2(v___x_4193_, v_val_4194_, v___x_4195_, v_as_4196_, v_sz_boxed_4205_, v_i_boxed_4206_, v_b_4199_, v___y_4200_, v___y_4201_, v___y_4202_, v___y_4203_);
lean_dec(v___y_4203_);
lean_dec_ref(v___y_4202_);
lean_dec(v___y_4201_);
lean_dec_ref(v___y_4200_);
lean_dec_ref(v_as_4196_);
lean_dec(v___x_4195_);
lean_dec(v_val_4194_);
return v_res_4207_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(lean_object* v_a_4208_, lean_object* v_b_4209_){
_start:
{
lean_object* v_name_4210_; lean_object* v_position_4211_; lean_object* v_name_4212_; lean_object* v_position_4213_; uint8_t v___x_4214_; 
v_name_4210_ = lean_ctor_get(v_a_4208_, 0);
lean_inc(v_name_4210_);
v_position_4211_ = lean_ctor_get(v_a_4208_, 1);
lean_inc_ref_n(v_position_4211_, 2);
lean_dec_ref(v_a_4208_);
v_name_4212_ = lean_ctor_get(v_b_4209_, 0);
lean_inc(v_name_4212_);
v_position_4213_ = lean_ctor_get(v_b_4209_, 1);
lean_inc_ref_n(v_position_4213_, 2);
lean_dec_ref(v_b_4209_);
v___x_4214_ = l_Lean_Position_lt(v_position_4211_, v_position_4213_);
if (v___x_4214_ == 0)
{
uint8_t v___x_4215_; 
v___x_4215_ = l_Lean_Position_lt(v_position_4213_, v_position_4211_);
if (v___x_4215_ == 0)
{
uint8_t v___x_4216_; 
v___x_4216_ = l_Lean_Name_lt(v_name_4210_, v_name_4212_);
lean_dec(v_name_4212_);
lean_dec(v_name_4210_);
return v___x_4216_;
}
else
{
if (v___x_4214_ == 0)
{
lean_dec(v_name_4212_);
lean_dec(v_name_4210_);
return v___x_4214_;
}
else
{
uint8_t v___x_4217_; 
v___x_4217_ = l_Lean_Name_lt(v_name_4210_, v_name_4212_);
lean_dec(v_name_4212_);
lean_dec(v_name_4210_);
return v___x_4217_;
}
}
}
else
{
lean_dec_ref(v_position_4213_);
lean_dec(v_name_4212_);
lean_dec_ref(v_position_4211_);
lean_dec(v_name_4210_);
return v___x_4214_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0___boxed(lean_object* v_a_4218_, lean_object* v_b_4219_){
_start:
{
uint8_t v_res_4220_; lean_object* v_r_4221_; 
v_res_4220_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(v_a_4218_, v_b_4219_);
v_r_4221_ = lean_box(v_res_4220_);
return v_r_4221_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg(lean_object* v_hi_4222_, lean_object* v_pivot_4223_, lean_object* v_as_4224_, lean_object* v_i_4225_, lean_object* v_k_4226_){
_start:
{
uint8_t v___y_4228_; uint8_t v___x_4237_; 
v___x_4237_ = lean_nat_dec_lt(v_k_4226_, v_hi_4222_);
if (v___x_4237_ == 0)
{
lean_object* v___x_4238_; lean_object* v___x_4239_; 
lean_dec(v_k_4226_);
lean_dec_ref(v_pivot_4223_);
v___x_4238_ = lean_array_fswap(v_as_4224_, v_i_4225_, v_hi_4222_);
v___x_4239_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4239_, 0, v_i_4225_);
lean_ctor_set(v___x_4239_, 1, v___x_4238_);
return v___x_4239_;
}
else
{
lean_object* v___x_4240_; lean_object* v_position_4241_; lean_object* v_name_4242_; lean_object* v_position_4243_; uint8_t v___x_4247_; 
v___x_4240_ = lean_array_fget_borrowed(v_as_4224_, v_k_4226_);
v_position_4241_ = lean_ctor_get(v___x_4240_, 1);
v_name_4242_ = lean_ctor_get(v_pivot_4223_, 0);
v_position_4243_ = lean_ctor_get(v_pivot_4223_, 1);
lean_inc_ref(v_position_4243_);
lean_inc_ref(v_position_4241_);
v___x_4247_ = l_Lean_Position_lt(v_position_4241_, v_position_4243_);
if (v___x_4247_ == 0)
{
uint8_t v___x_4248_; 
lean_inc_ref(v_position_4241_);
lean_inc_ref(v_position_4243_);
v___x_4248_ = l_Lean_Position_lt(v_position_4243_, v_position_4241_);
if (v___x_4248_ == 0)
{
goto v___jp_4244_;
}
else
{
if (v___x_4247_ == 0)
{
v___y_4228_ = v___x_4247_;
goto v___jp_4227_;
}
else
{
goto v___jp_4244_;
}
}
}
else
{
v___y_4228_ = v___x_4247_;
goto v___jp_4227_;
}
v___jp_4244_:
{
lean_object* v_name_4245_; uint8_t v___x_4246_; 
v_name_4245_ = lean_ctor_get(v___x_4240_, 0);
v___x_4246_ = l_Lean_Name_lt(v_name_4245_, v_name_4242_);
v___y_4228_ = v___x_4246_;
goto v___jp_4227_;
}
}
v___jp_4227_:
{
if (v___y_4228_ == 0)
{
lean_object* v___x_4229_; lean_object* v___x_4230_; 
v___x_4229_ = lean_unsigned_to_nat(1u);
v___x_4230_ = lean_nat_add(v_k_4226_, v___x_4229_);
lean_dec(v_k_4226_);
v_k_4226_ = v___x_4230_;
goto _start;
}
else
{
lean_object* v___x_4232_; lean_object* v___x_4233_; lean_object* v___x_4234_; lean_object* v___x_4235_; 
v___x_4232_ = lean_array_fswap(v_as_4224_, v_i_4225_, v_k_4226_);
v___x_4233_ = lean_unsigned_to_nat(1u);
v___x_4234_ = lean_nat_add(v_i_4225_, v___x_4233_);
lean_dec(v_i_4225_);
v___x_4235_ = lean_nat_add(v_k_4226_, v___x_4233_);
lean_dec(v_k_4226_);
v_as_4224_ = v___x_4232_;
v_i_4225_ = v___x_4234_;
v_k_4226_ = v___x_4235_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg___boxed(lean_object* v_hi_4249_, lean_object* v_pivot_4250_, lean_object* v_as_4251_, lean_object* v_i_4252_, lean_object* v_k_4253_){
_start:
{
lean_object* v_res_4254_; 
v_res_4254_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg(v_hi_4249_, v_pivot_4250_, v_as_4251_, v_i_4252_, v_k_4253_);
lean_dec(v_hi_4249_);
return v_res_4254_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(lean_object* v_n_4255_, lean_object* v_as_4256_, lean_object* v_lo_4257_, lean_object* v_hi_4258_){
_start:
{
lean_object* v___y_4260_; uint8_t v___x_4270_; 
v___x_4270_ = lean_nat_dec_lt(v_lo_4257_, v_hi_4258_);
if (v___x_4270_ == 0)
{
lean_dec(v_lo_4257_);
return v_as_4256_;
}
else
{
lean_object* v___x_4271_; lean_object* v___x_4272_; lean_object* v_mid_4273_; lean_object* v___y_4275_; lean_object* v___y_4281_; lean_object* v___x_4286_; lean_object* v___x_4287_; uint8_t v___x_4288_; 
v___x_4271_ = lean_nat_add(v_lo_4257_, v_hi_4258_);
v___x_4272_ = lean_unsigned_to_nat(1u);
v_mid_4273_ = lean_nat_shiftr(v___x_4271_, v___x_4272_);
lean_dec(v___x_4271_);
v___x_4286_ = lean_array_fget_borrowed(v_as_4256_, v_mid_4273_);
v___x_4287_ = lean_array_fget_borrowed(v_as_4256_, v_lo_4257_);
lean_inc(v___x_4287_);
lean_inc(v___x_4286_);
v___x_4288_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(v___x_4286_, v___x_4287_);
if (v___x_4288_ == 0)
{
v___y_4281_ = v_as_4256_;
goto v___jp_4280_;
}
else
{
lean_object* v___x_4289_; 
v___x_4289_ = lean_array_fswap(v_as_4256_, v_lo_4257_, v_mid_4273_);
v___y_4281_ = v___x_4289_;
goto v___jp_4280_;
}
v___jp_4274_:
{
lean_object* v___x_4276_; lean_object* v___x_4277_; uint8_t v___x_4278_; 
v___x_4276_ = lean_array_fget_borrowed(v___y_4275_, v_mid_4273_);
v___x_4277_ = lean_array_fget_borrowed(v___y_4275_, v_hi_4258_);
lean_inc(v___x_4277_);
lean_inc(v___x_4276_);
v___x_4278_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(v___x_4276_, v___x_4277_);
if (v___x_4278_ == 0)
{
lean_dec(v_mid_4273_);
v___y_4260_ = v___y_4275_;
goto v___jp_4259_;
}
else
{
lean_object* v___x_4279_; 
v___x_4279_ = lean_array_fswap(v___y_4275_, v_mid_4273_, v_hi_4258_);
lean_dec(v_mid_4273_);
v___y_4260_ = v___x_4279_;
goto v___jp_4259_;
}
}
v___jp_4280_:
{
lean_object* v___x_4282_; lean_object* v___x_4283_; uint8_t v___x_4284_; 
v___x_4282_ = lean_array_fget_borrowed(v___y_4281_, v_hi_4258_);
v___x_4283_ = lean_array_fget_borrowed(v___y_4281_, v_lo_4257_);
lean_inc(v___x_4283_);
lean_inc(v___x_4282_);
v___x_4284_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___lam__0(v___x_4282_, v___x_4283_);
if (v___x_4284_ == 0)
{
v___y_4275_ = v___y_4281_;
goto v___jp_4274_;
}
else
{
lean_object* v___x_4285_; 
v___x_4285_ = lean_array_fswap(v___y_4281_, v_lo_4257_, v_hi_4258_);
v___y_4275_ = v___x_4285_;
goto v___jp_4274_;
}
}
}
v___jp_4259_:
{
lean_object* v_pivot_4261_; lean_object* v___x_4262_; lean_object* v_fst_4263_; lean_object* v_snd_4264_; uint8_t v___x_4265_; 
v_pivot_4261_ = lean_array_fget(v___y_4260_, v_hi_4258_);
lean_inc_n(v_lo_4257_, 2);
v___x_4262_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg(v_hi_4258_, v_pivot_4261_, v___y_4260_, v_lo_4257_, v_lo_4257_);
v_fst_4263_ = lean_ctor_get(v___x_4262_, 0);
lean_inc(v_fst_4263_);
v_snd_4264_ = lean_ctor_get(v___x_4262_, 1);
lean_inc(v_snd_4264_);
lean_dec_ref(v___x_4262_);
v___x_4265_ = lean_nat_dec_le(v_hi_4258_, v_fst_4263_);
if (v___x_4265_ == 0)
{
lean_object* v___x_4266_; lean_object* v___x_4267_; lean_object* v___x_4268_; 
v___x_4266_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(v_n_4255_, v_snd_4264_, v_lo_4257_, v_fst_4263_);
v___x_4267_ = lean_unsigned_to_nat(1u);
v___x_4268_ = lean_nat_add(v_fst_4263_, v___x_4267_);
lean_dec(v_fst_4263_);
v_as_4256_ = v___x_4266_;
v_lo_4257_ = v___x_4268_;
goto _start;
}
else
{
lean_dec(v_fst_4263_);
lean_dec(v_lo_4257_);
return v_snd_4264_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg___boxed(lean_object* v_n_4290_, lean_object* v_as_4291_, lean_object* v_lo_4292_, lean_object* v_hi_4293_){
_start:
{
lean_object* v_res_4294_; 
v_res_4294_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(v_n_4290_, v_as_4291_, v_lo_4292_, v_hi_4293_);
lean_dec(v_hi_4293_);
lean_dec(v_n_4290_);
return v_res_4294_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_declarations(lean_object* v_module_4297_, lean_object* v_a_4298_, lean_object* v_a_4299_, lean_object* v_a_4300_, lean_object* v_a_4301_){
_start:
{
lean_object* v___x_4303_; lean_object* v_env_4304_; lean_object* v___x_4305_; 
v___x_4303_ = lean_st_ref_get(v_a_4301_);
v_env_4304_ = lean_ctor_get(v___x_4303_, 0);
lean_inc_ref(v_env_4304_);
lean_dec(v___x_4303_);
v___x_4305_ = l_Lean_Environment_getModuleIdx_x3f(v_env_4304_, v_module_4297_);
if (lean_obj_tag(v___x_4305_) == 1)
{
lean_object* v_val_4306_; lean_object* v___x_4308_; uint8_t v_isShared_4309_; uint8_t v_isSharedCheck_4370_; 
v_val_4306_ = lean_ctor_get(v___x_4305_, 0);
v_isSharedCheck_4370_ = !lean_is_exclusive(v___x_4305_);
if (v_isSharedCheck_4370_ == 0)
{
v___x_4308_ = v___x_4305_;
v_isShared_4309_ = v_isSharedCheck_4370_;
goto v_resetjp_4307_;
}
else
{
lean_inc(v_val_4306_);
lean_dec(v___x_4305_);
v___x_4308_ = lean_box(0);
v_isShared_4309_ = v_isSharedCheck_4370_;
goto v_resetjp_4307_;
}
v_resetjp_4307_:
{
lean_object* v___x_4310_; lean_object* v_moduleData_4311_; lean_object* v___x_4312_; uint8_t v___x_4313_; 
v___x_4310_ = l_Lean_Environment_header(v_env_4304_);
v_moduleData_4311_ = lean_ctor_get(v___x_4310_, 6);
lean_inc_ref(v_moduleData_4311_);
lean_dec_ref(v___x_4310_);
v___x_4312_ = lean_array_get_size(v_moduleData_4311_);
v___x_4313_ = lean_nat_dec_lt(v_val_4306_, v___x_4312_);
if (v___x_4313_ == 0)
{
lean_object* v___x_4314_; lean_object* v___x_4316_; 
lean_dec_ref(v_moduleData_4311_);
lean_dec(v_val_4306_);
lean_dec_ref(v_env_4304_);
v___x_4314_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_declarations___closed__0));
if (v_isShared_4309_ == 0)
{
lean_ctor_set_tag(v___x_4308_, 0);
lean_ctor_set(v___x_4308_, 0, v___x_4314_);
v___x_4316_ = v___x_4308_;
goto v_reusejp_4315_;
}
else
{
lean_object* v_reuseFailAlloc_4317_; 
v_reuseFailAlloc_4317_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4317_, 0, v___x_4314_);
v___x_4316_ = v_reuseFailAlloc_4317_;
goto v_reusejp_4315_;
}
v_reusejp_4315_:
{
return v___x_4316_;
}
}
else
{
lean_object* v___x_4318_; lean_object* v_constNames_4319_; lean_object* v___x_4320_; lean_object* v___x_4321_; size_t v_sz_4322_; size_t v___x_4323_; lean_object* v___x_4324_; 
v___x_4318_ = lean_array_fget(v_moduleData_4311_, v_val_4306_);
lean_dec_ref(v_moduleData_4311_);
v_constNames_4319_ = lean_ctor_get(v___x_4318_, 1);
lean_inc_ref(v_constNames_4319_);
lean_dec(v___x_4318_);
v___x_4320_ = lean_unsigned_to_nat(0u);
v___x_4321_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1, &lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_unchecked___closed__1);
v_sz_4322_ = lean_array_size(v_constNames_4319_);
v___x_4323_ = ((size_t)0ULL);
v___x_4324_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_declarations_spec__2(v_env_4304_, v_val_4306_, v___x_4312_, v_constNames_4319_, v_sz_4322_, v___x_4323_, v___x_4321_, v_a_4298_, v_a_4299_, v_a_4300_, v_a_4301_);
lean_dec_ref(v_constNames_4319_);
lean_dec(v_val_4306_);
if (lean_obj_tag(v___x_4324_) == 0)
{
lean_object* v_a_4325_; lean_object* v___x_4327_; uint8_t v_isShared_4328_; uint8_t v_isSharedCheck_4361_; 
v_a_4325_ = lean_ctor_get(v___x_4324_, 0);
v_isSharedCheck_4361_ = !lean_is_exclusive(v___x_4324_);
if (v_isSharedCheck_4361_ == 0)
{
v___x_4327_ = v___x_4324_;
v_isShared_4328_ = v_isSharedCheck_4361_;
goto v_resetjp_4326_;
}
else
{
lean_inc(v_a_4325_);
lean_dec(v___x_4324_);
v___x_4327_ = lean_box(0);
v_isShared_4328_ = v_isSharedCheck_4361_;
goto v_resetjp_4326_;
}
v_resetjp_4326_:
{
lean_object* v___y_4330_; lean_object* v___y_4331_; lean_object* v___y_4332_; lean_object* v___y_4333_; lean_object* v___y_4339_; lean_object* v___y_4340_; lean_object* v___y_4341_; lean_object* v___y_4342_; lean_object* v___y_4345_; lean_object* v_size_4354_; lean_object* v_buckets_4355_; lean_object* v___x_4356_; lean_object* v___x_4357_; uint8_t v___x_4358_; 
v_size_4354_ = lean_ctor_get(v_a_4325_, 0);
lean_inc(v_size_4354_);
v_buckets_4355_ = lean_ctor_get(v_a_4325_, 1);
lean_inc_ref(v_buckets_4355_);
lean_dec(v_a_4325_);
v___x_4356_ = lean_mk_empty_array_with_capacity(v_size_4354_);
lean_dec(v_size_4354_);
v___x_4357_ = lean_array_get_size(v_buckets_4355_);
v___x_4358_ = lean_nat_dec_lt(v___x_4320_, v___x_4357_);
if (v___x_4358_ == 0)
{
lean_dec_ref(v_buckets_4355_);
v___y_4345_ = v___x_4356_;
goto v___jp_4344_;
}
else
{
size_t v___x_4359_; lean_object* v___x_4360_; 
v___x_4359_ = lean_usize_of_nat(v___x_4357_);
v___x_4360_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_declarations_spec__5(v_buckets_4355_, v___x_4323_, v___x_4359_, v___x_4356_);
lean_dec_ref(v_buckets_4355_);
v___y_4345_ = v___x_4360_;
goto v___jp_4344_;
}
v___jp_4329_:
{
lean_object* v___x_4334_; lean_object* v___x_4336_; 
v___x_4334_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(v___y_4330_, v___y_4332_, v___y_4331_, v___y_4333_);
lean_dec(v___y_4333_);
lean_dec(v___y_4330_);
if (v_isShared_4328_ == 0)
{
lean_ctor_set(v___x_4327_, 0, v___x_4334_);
v___x_4336_ = v___x_4327_;
goto v_reusejp_4335_;
}
else
{
lean_object* v_reuseFailAlloc_4337_; 
v_reuseFailAlloc_4337_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4337_, 0, v___x_4334_);
v___x_4336_ = v_reuseFailAlloc_4337_;
goto v_reusejp_4335_;
}
v_reusejp_4335_:
{
return v___x_4336_;
}
}
v___jp_4338_:
{
uint8_t v___x_4343_; 
v___x_4343_ = lean_nat_dec_le(v___y_4342_, v___y_4339_);
if (v___x_4343_ == 0)
{
lean_dec(v___y_4339_);
lean_inc(v___y_4342_);
v___y_4330_ = v___y_4340_;
v___y_4331_ = v___y_4342_;
v___y_4332_ = v___y_4341_;
v___y_4333_ = v___y_4342_;
goto v___jp_4329_;
}
else
{
v___y_4330_ = v___y_4340_;
v___y_4331_ = v___y_4342_;
v___y_4332_ = v___y_4341_;
v___y_4333_ = v___y_4339_;
goto v___jp_4329_;
}
}
v___jp_4344_:
{
lean_object* v___x_4346_; uint8_t v___x_4347_; 
v___x_4346_ = lean_array_get_size(v___y_4345_);
v___x_4347_ = lean_nat_dec_eq(v___x_4346_, v___x_4320_);
if (v___x_4347_ == 0)
{
lean_object* v___x_4348_; lean_object* v___x_4349_; uint8_t v___x_4350_; 
lean_del_object(v___x_4308_);
v___x_4348_ = lean_unsigned_to_nat(1u);
v___x_4349_ = lean_nat_sub(v___x_4346_, v___x_4348_);
v___x_4350_ = lean_nat_dec_le(v___x_4320_, v___x_4349_);
if (v___x_4350_ == 0)
{
lean_inc(v___x_4349_);
v___y_4339_ = v___x_4349_;
v___y_4340_ = v___x_4346_;
v___y_4341_ = v___y_4345_;
v___y_4342_ = v___x_4349_;
goto v___jp_4338_;
}
else
{
v___y_4339_ = v___x_4349_;
v___y_4340_ = v___x_4346_;
v___y_4341_ = v___y_4345_;
v___y_4342_ = v___x_4320_;
goto v___jp_4338_;
}
}
else
{
lean_object* v___x_4352_; 
lean_del_object(v___x_4327_);
if (v_isShared_4309_ == 0)
{
lean_ctor_set_tag(v___x_4308_, 0);
lean_ctor_set(v___x_4308_, 0, v___y_4345_);
v___x_4352_ = v___x_4308_;
goto v_reusejp_4351_;
}
else
{
lean_object* v_reuseFailAlloc_4353_; 
v_reuseFailAlloc_4353_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4353_, 0, v___y_4345_);
v___x_4352_ = v_reuseFailAlloc_4353_;
goto v_reusejp_4351_;
}
v_reusejp_4351_:
{
return v___x_4352_;
}
}
}
}
}
else
{
lean_object* v_a_4362_; lean_object* v___x_4364_; uint8_t v_isShared_4365_; uint8_t v_isSharedCheck_4369_; 
lean_del_object(v___x_4308_);
v_a_4362_ = lean_ctor_get(v___x_4324_, 0);
v_isSharedCheck_4369_ = !lean_is_exclusive(v___x_4324_);
if (v_isSharedCheck_4369_ == 0)
{
v___x_4364_ = v___x_4324_;
v_isShared_4365_ = v_isSharedCheck_4369_;
goto v_resetjp_4363_;
}
else
{
lean_inc(v_a_4362_);
lean_dec(v___x_4324_);
v___x_4364_ = lean_box(0);
v_isShared_4365_ = v_isSharedCheck_4369_;
goto v_resetjp_4363_;
}
v_resetjp_4363_:
{
lean_object* v___x_4367_; 
if (v_isShared_4365_ == 0)
{
v___x_4367_ = v___x_4364_;
goto v_reusejp_4366_;
}
else
{
lean_object* v_reuseFailAlloc_4368_; 
v_reuseFailAlloc_4368_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4368_, 0, v_a_4362_);
v___x_4367_ = v_reuseFailAlloc_4368_;
goto v_reusejp_4366_;
}
v_reusejp_4366_:
{
return v___x_4367_;
}
}
}
}
}
}
else
{
lean_object* v___x_4371_; lean_object* v___x_4372_; 
lean_dec(v___x_4305_);
lean_dec_ref(v_env_4304_);
v___x_4371_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_declarations___closed__0));
v___x_4372_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4372_, 0, v___x_4371_);
return v___x_4372_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_declarations___boxed(lean_object* v_module_4373_, lean_object* v_a_4374_, lean_object* v_a_4375_, lean_object* v_a_4376_, lean_object* v_a_4377_, lean_object* v_a_4378_){
_start:
{
lean_object* v_res_4379_; 
v_res_4379_ = lp_leanfran_x2dcpp_Leanfran_Check_declarations(v_module_4373_, v_a_4374_, v_a_4375_, v_a_4376_, v_a_4377_);
lean_dec(v_a_4377_);
lean_dec_ref(v_a_4376_);
lean_dec(v_a_4375_);
lean_dec_ref(v_a_4374_);
lean_dec(v_module_4373_);
return v_res_4379_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0(lean_object* v_00_u03b2_4380_, lean_object* v_m_4381_, lean_object* v_a_4382_, lean_object* v_fallback_4383_){
_start:
{
lean_object* v___x_4384_; 
v___x_4384_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___redArg(v_m_4381_, v_a_4382_, v_fallback_4383_);
return v___x_4384_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0___boxed(lean_object* v_00_u03b2_4385_, lean_object* v_m_4386_, lean_object* v_a_4387_, lean_object* v_fallback_4388_){
_start:
{
lean_object* v_res_4389_; 
v_res_4389_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0(v_00_u03b2_4385_, v_m_4386_, v_a_4387_, v_fallback_4388_);
lean_dec(v_fallback_4388_);
lean_dec(v_a_4387_);
lean_dec_ref(v_m_4386_);
return v_res_4389_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1(uint8_t v___y_4390_, lean_object* v_inst_4391_, lean_object* v_a_4392_, lean_object* v___y_4393_, lean_object* v___y_4394_, lean_object* v___y_4395_, lean_object* v___y_4396_){
_start:
{
lean_object* v___x_4398_; 
v___x_4398_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___redArg(v___y_4390_, v_a_4392_, v___y_4393_, v___y_4394_, v___y_4395_, v___y_4396_);
return v___x_4398_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1___boxed(lean_object* v___y_4399_, lean_object* v_inst_4400_, lean_object* v_a_4401_, lean_object* v___y_4402_, lean_object* v___y_4403_, lean_object* v___y_4404_, lean_object* v___y_4405_, lean_object* v___y_4406_){
_start:
{
uint8_t v___y_6456__boxed_4407_; lean_object* v_res_4408_; 
v___y_6456__boxed_4407_ = lean_unbox(v___y_4399_);
v_res_4408_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_declarations_spec__1(v___y_6456__boxed_4407_, v_inst_4400_, v_a_4401_, v___y_4402_, v___y_4403_, v___y_4404_, v___y_4405_);
lean_dec(v___y_4405_);
lean_dec_ref(v___y_4404_);
lean_dec(v___y_4403_);
lean_dec_ref(v___y_4402_);
return v_res_4408_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3(lean_object* v_n_4409_, lean_object* v_as_4410_, lean_object* v_lo_4411_, lean_object* v_hi_4412_, lean_object* v_w_4413_, lean_object* v_hlo_4414_, lean_object* v_hhi_4415_){
_start:
{
lean_object* v___x_4416_; 
v___x_4416_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___redArg(v_n_4409_, v_as_4410_, v_lo_4411_, v_hi_4412_);
return v___x_4416_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3___boxed(lean_object* v_n_4417_, lean_object* v_as_4418_, lean_object* v_lo_4419_, lean_object* v_hi_4420_, lean_object* v_w_4421_, lean_object* v_hlo_4422_, lean_object* v_hhi_4423_){
_start:
{
lean_object* v_res_4424_; 
v_res_4424_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3(v_n_4417_, v_as_4418_, v_lo_4419_, v_hi_4420_, v_w_4421_, v_hlo_4422_, v_hhi_4423_);
lean_dec(v_hi_4420_);
lean_dec(v_n_4417_);
return v_res_4424_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0(lean_object* v_00_u03b2_4425_, lean_object* v_a_4426_, lean_object* v_fallback_4427_, lean_object* v_x_4428_){
_start:
{
lean_object* v___x_4429_; 
v___x_4429_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___redArg(v_a_4426_, v_fallback_4427_, v_x_4428_);
return v___x_4429_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0___boxed(lean_object* v_00_u03b2_4430_, lean_object* v_a_4431_, lean_object* v_fallback_4432_, lean_object* v_x_4433_){
_start:
{
lean_object* v_res_4434_; 
v_res_4434_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_AssocList_getD___at___00Std_DHashMap_Internal_Raw_u2080_Const_getD___at___00Leanfran_Check_declarations_spec__0_spec__0(v_00_u03b2_4430_, v_a_4431_, v_fallback_4432_, v_x_4433_);
lean_dec(v_x_4433_);
lean_dec(v_fallback_4432_);
lean_dec(v_a_4431_);
return v_res_4434_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4(lean_object* v_n_4435_, lean_object* v_lo_4436_, lean_object* v_hi_4437_, lean_object* v_hhi_4438_, lean_object* v_pivot_4439_, lean_object* v_as_4440_, lean_object* v_i_4441_, lean_object* v_k_4442_, lean_object* v_ilo_4443_, lean_object* v_ik_4444_, lean_object* v_w_4445_){
_start:
{
lean_object* v___x_4446_; 
v___x_4446_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___redArg(v_hi_4437_, v_pivot_4439_, v_as_4440_, v_i_4441_, v_k_4442_);
return v___x_4446_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4___boxed(lean_object* v_n_4447_, lean_object* v_lo_4448_, lean_object* v_hi_4449_, lean_object* v_hhi_4450_, lean_object* v_pivot_4451_, lean_object* v_as_4452_, lean_object* v_i_4453_, lean_object* v_k_4454_, lean_object* v_ilo_4455_, lean_object* v_ik_4456_, lean_object* v_w_4457_){
_start:
{
lean_object* v_res_4458_; 
v_res_4458_ = lp_leanfran_x2dcpp___private_Init_Data_Array_QSort_Basic_0__Array_qpartition_loop___at___00__private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Leanfran_Check_declarations_spec__3_spec__4(v_n_4447_, v_lo_4448_, v_hi_4449_, v_hhi_4450_, v_pivot_4451_, v_as_4452_, v_i_4453_, v_k_4454_, v_ilo_4455_, v_ik_4456_, v_w_4457_);
lean_dec(v_hi_4449_);
lean_dec(v_lo_4448_);
lean_dec(v_n_4447_);
return v_res_4458_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0(lean_object* v_as_4459_, size_t v_i_4460_, size_t v_stop_4461_, lean_object* v_b_4462_){
_start:
{
lean_object* v___y_4464_; uint8_t v___x_4468_; 
v___x_4468_ = lean_usize_dec_eq(v_i_4460_, v_stop_4461_);
if (v___x_4468_ == 0)
{
lean_object* v___x_4469_; lean_object* v___x_4470_; uint8_t v___x_4471_; 
v___x_4469_ = lean_array_uget_borrowed(v_as_4459_, v_i_4460_);
v___x_4470_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus___closed__1));
v___x_4471_ = lean_name_eq(v___x_4469_, v___x_4470_);
if (v___x_4471_ == 0)
{
v___y_4464_ = v_b_4462_;
goto v___jp_4463_;
}
else
{
lean_object* v___x_4472_; 
lean_inc(v___x_4469_);
v___x_4472_ = lean_array_push(v_b_4462_, v___x_4469_);
v___y_4464_ = v___x_4472_;
goto v___jp_4463_;
}
}
else
{
return v_b_4462_;
}
v___jp_4463_:
{
size_t v___x_4465_; size_t v___x_4466_; 
v___x_4465_ = ((size_t)1ULL);
v___x_4466_ = lean_usize_add(v_i_4460_, v___x_4465_);
v_i_4460_ = v___x_4466_;
v_b_4462_ = v___y_4464_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0___boxed(lean_object* v_as_4473_, lean_object* v_i_4474_, lean_object* v_stop_4475_, lean_object* v_b_4476_){
_start:
{
size_t v_i_boxed_4477_; size_t v_stop_boxed_4478_; lean_object* v_res_4479_; 
v_i_boxed_4477_ = lean_unbox_usize(v_i_4474_);
lean_dec(v_i_4474_);
v_stop_boxed_4478_ = lean_unbox_usize(v_stop_4475_);
lean_dec(v_stop_4475_);
v_res_4479_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0(v_as_4473_, v_i_boxed_4477_, v_stop_boxed_4478_, v_b_4476_);
lean_dec_ref(v_as_4473_);
return v_res_4479_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(lean_object* v___x_4480_, lean_object* v_as_4481_, size_t v_i_4482_, size_t v_stop_4483_, lean_object* v_b_4484_, lean_object* v___y_4485_){
_start:
{
lean_object* v_a_4488_; uint8_t v___x_4492_; 
v___x_4492_ = lean_usize_dec_eq(v_i_4482_, v_stop_4483_);
if (v___x_4492_ == 0)
{
lean_object* v___x_4493_; lean_object* v___x_4494_; 
v___x_4493_ = lean_array_uget_borrowed(v_as_4481_, v_i_4482_);
lean_inc(v___x_4493_);
lean_inc_ref(v___x_4480_);
v___x_4494_ = l_Lean_Environment_find_x3f(v___x_4480_, v___x_4493_, v___x_4492_);
if (lean_obj_tag(v___x_4494_) == 1)
{
lean_object* v_val_4495_; 
v_val_4495_ = lean_ctor_get(v___x_4494_, 0);
lean_inc(v_val_4495_);
lean_dec_ref_known(v___x_4494_, 1);
switch(lean_obj_tag(v_val_4495_))
{
case 0:
{
lean_object* v___x_4496_; 
lean_dec_ref_known(v_val_4495_, 1);
lean_inc(v___x_4493_);
v___x_4496_ = lean_array_push(v_b_4484_, v___x_4493_);
v_a_4488_ = v___x_4496_;
goto v___jp_4487_;
}
case 2:
{
lean_object* v___x_4497_; 
lean_dec_ref_known(v_val_4495_, 1);
lean_inc(v___x_4493_);
v___x_4497_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(v___x_4493_, v___y_4485_);
if (lean_obj_tag(v___x_4497_) == 0)
{
lean_object* v_a_4498_; lean_object* v___x_4499_; 
v_a_4498_ = lean_ctor_get(v___x_4497_, 0);
lean_inc(v_a_4498_);
lean_dec_ref_known(v___x_4497_, 1);
v___x_4499_ = l_Array_append___redArg(v_b_4484_, v_a_4498_);
lean_dec(v_a_4498_);
v_a_4488_ = v___x_4499_;
goto v___jp_4487_;
}
else
{
lean_dec_ref(v_b_4484_);
if (lean_obj_tag(v___x_4497_) == 0)
{
lean_object* v_a_4500_; 
v_a_4500_ = lean_ctor_get(v___x_4497_, 0);
lean_inc(v_a_4500_);
lean_dec_ref_known(v___x_4497_, 1);
v_a_4488_ = v_a_4500_;
goto v___jp_4487_;
}
else
{
lean_dec_ref(v___x_4480_);
return v___x_4497_;
}
}
}
default: 
{
lean_dec(v_val_4495_);
v_a_4488_ = v_b_4484_;
goto v___jp_4487_;
}
}
}
else
{
lean_dec(v___x_4494_);
v_a_4488_ = v_b_4484_;
goto v___jp_4487_;
}
}
else
{
lean_object* v___x_4501_; 
lean_dec_ref(v___x_4480_);
v___x_4501_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4501_, 0, v_b_4484_);
return v___x_4501_;
}
v___jp_4487_:
{
size_t v___x_4489_; size_t v___x_4490_; 
v___x_4489_ = ((size_t)1ULL);
v___x_4490_ = lean_usize_add(v_i_4482_, v___x_4489_);
v_i_4482_ = v___x_4490_;
v_b_4484_ = v_a_4488_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg___boxed(lean_object* v___x_4502_, lean_object* v_as_4503_, lean_object* v_i_4504_, lean_object* v_stop_4505_, lean_object* v_b_4506_, lean_object* v___y_4507_, lean_object* v___y_4508_){
_start:
{
size_t v_i_boxed_4509_; size_t v_stop_boxed_4510_; lean_object* v_res_4511_; 
v_i_boxed_4509_ = lean_unbox_usize(v_i_4504_);
lean_dec(v_i_4504_);
v_stop_boxed_4510_ = lean_unbox_usize(v_stop_4505_);
lean_dec(v_stop_4505_);
v_res_4511_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(v___x_4502_, v_as_4503_, v_i_boxed_4509_, v_stop_boxed_4510_, v_b_4506_, v___y_4507_);
lean_dec(v___y_4507_);
lean_dec_ref(v_as_4503_);
return v_res_4511_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms(lean_object* v_constant_4512_, lean_object* v_a_4513_, lean_object* v_a_4514_, lean_object* v_a_4515_, lean_object* v_a_4516_){
_start:
{
lean_object* v___x_4518_; lean_object* v_env_4519_; uint8_t v___x_4520_; lean_object* v___x_4521_; 
v___x_4518_ = lean_st_ref_get(v_a_4516_);
v_env_4519_ = lean_ctor_get(v___x_4518_, 0);
lean_inc_ref_n(v_env_4519_, 2);
lean_dec(v___x_4518_);
v___x_4520_ = 0;
v___x_4521_ = l_Lean_Environment_find_x3f(v_env_4519_, v_constant_4512_, v___x_4520_);
if (lean_obj_tag(v___x_4521_) == 1)
{
lean_object* v_val_4522_; lean_object* v___x_4524_; uint8_t v_isShared_4525_; uint8_t v_isSharedCheck_4581_; 
v_val_4522_ = lean_ctor_get(v___x_4521_, 0);
v_isSharedCheck_4581_ = !lean_is_exclusive(v___x_4521_);
if (v_isSharedCheck_4581_ == 0)
{
v___x_4524_ = v___x_4521_;
v_isShared_4525_ = v_isSharedCheck_4581_;
goto v_resetjp_4523_;
}
else
{
lean_inc(v_val_4522_);
lean_dec(v___x_4521_);
v___x_4524_ = lean_box(0);
v_isShared_4525_ = v_isSharedCheck_4581_;
goto v_resetjp_4523_;
}
v_resetjp_4523_:
{
lean_object* v___y_4527_; lean_object* v___y_4528_; lean_object* v___y_4529_; lean_object* v_a_4530_; lean_object* v___y_4554_; lean_object* v___y_4555_; lean_object* v___y_4556_; lean_object* v___y_4559_; uint8_t v___x_4576_; lean_object* v___x_4577_; 
v___x_4576_ = 1;
lean_inc(v_val_4522_);
v___x_4577_ = l_Lean_ConstantInfo_value_x3f(v_val_4522_, v___x_4576_);
if (lean_obj_tag(v___x_4577_) == 0)
{
lean_object* v___x_4578_; 
v___x_4578_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
v___y_4559_ = v___x_4578_;
goto v___jp_4558_;
}
else
{
lean_object* v_val_4579_; lean_object* v___x_4580_; 
v_val_4579_ = lean_ctor_get(v___x_4577_, 0);
lean_inc(v_val_4579_);
lean_dec_ref_known(v___x_4577_, 1);
v___x_4580_ = l_Lean_Expr_getUsedConstants(v_val_4579_);
v___y_4559_ = v___x_4580_;
goto v___jp_4558_;
}
v___jp_4526_:
{
uint8_t v___x_4531_; 
v___x_4531_ = l_Lean_ConstantInfo_isUnsafe(v_val_4522_);
lean_dec(v_val_4522_);
if (v___x_4531_ == 0)
{
lean_dec_ref(v_a_4530_);
lean_dec_ref(v___y_4527_);
lean_del_object(v___x_4524_);
return v___y_4529_;
}
else
{
lean_object* v___x_4532_; uint8_t v___x_4533_; 
lean_dec_ref(v___y_4529_);
v___x_4532_ = lean_array_get_size(v_a_4530_);
v___x_4533_ = lean_nat_dec_lt(v___y_4528_, v___x_4532_);
if (v___x_4533_ == 0)
{
lean_object* v___x_4535_; 
lean_dec_ref(v_a_4530_);
if (v_isShared_4525_ == 0)
{
lean_ctor_set_tag(v___x_4524_, 0);
lean_ctor_set(v___x_4524_, 0, v___y_4527_);
v___x_4535_ = v___x_4524_;
goto v_reusejp_4534_;
}
else
{
lean_object* v_reuseFailAlloc_4536_; 
v_reuseFailAlloc_4536_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4536_, 0, v___y_4527_);
v___x_4535_ = v_reuseFailAlloc_4536_;
goto v_reusejp_4534_;
}
v_reusejp_4534_:
{
return v___x_4535_;
}
}
else
{
uint8_t v___x_4537_; 
v___x_4537_ = lean_nat_dec_le(v___x_4532_, v___x_4532_);
if (v___x_4537_ == 0)
{
if (v___x_4533_ == 0)
{
lean_object* v___x_4539_; 
lean_dec_ref(v_a_4530_);
if (v_isShared_4525_ == 0)
{
lean_ctor_set_tag(v___x_4524_, 0);
lean_ctor_set(v___x_4524_, 0, v___y_4527_);
v___x_4539_ = v___x_4524_;
goto v_reusejp_4538_;
}
else
{
lean_object* v_reuseFailAlloc_4540_; 
v_reuseFailAlloc_4540_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4540_, 0, v___y_4527_);
v___x_4539_ = v_reuseFailAlloc_4540_;
goto v_reusejp_4538_;
}
v_reusejp_4538_:
{
return v___x_4539_;
}
}
else
{
size_t v___x_4541_; size_t v___x_4542_; lean_object* v___x_4543_; lean_object* v___x_4545_; 
v___x_4541_ = ((size_t)0ULL);
v___x_4542_ = lean_usize_of_nat(v___x_4532_);
v___x_4543_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0(v_a_4530_, v___x_4541_, v___x_4542_, v___y_4527_);
lean_dec_ref(v_a_4530_);
if (v_isShared_4525_ == 0)
{
lean_ctor_set_tag(v___x_4524_, 0);
lean_ctor_set(v___x_4524_, 0, v___x_4543_);
v___x_4545_ = v___x_4524_;
goto v_reusejp_4544_;
}
else
{
lean_object* v_reuseFailAlloc_4546_; 
v_reuseFailAlloc_4546_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4546_, 0, v___x_4543_);
v___x_4545_ = v_reuseFailAlloc_4546_;
goto v_reusejp_4544_;
}
v_reusejp_4544_:
{
return v___x_4545_;
}
}
}
else
{
size_t v___x_4547_; size_t v___x_4548_; lean_object* v___x_4549_; lean_object* v___x_4551_; 
v___x_4547_ = ((size_t)0ULL);
v___x_4548_ = lean_usize_of_nat(v___x_4532_);
v___x_4549_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__0(v_a_4530_, v___x_4547_, v___x_4548_, v___y_4527_);
lean_dec_ref(v_a_4530_);
if (v_isShared_4525_ == 0)
{
lean_ctor_set_tag(v___x_4524_, 0);
lean_ctor_set(v___x_4524_, 0, v___x_4549_);
v___x_4551_ = v___x_4524_;
goto v_reusejp_4550_;
}
else
{
lean_object* v_reuseFailAlloc_4552_; 
v_reuseFailAlloc_4552_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4552_, 0, v___x_4549_);
v___x_4551_ = v_reuseFailAlloc_4552_;
goto v_reusejp_4550_;
}
v_reusejp_4550_:
{
return v___x_4551_;
}
}
}
}
}
v___jp_4553_:
{
if (lean_obj_tag(v___y_4556_) == 0)
{
lean_object* v_a_4557_; 
v_a_4557_ = lean_ctor_get(v___y_4556_, 0);
lean_inc(v_a_4557_);
v___y_4527_ = v___y_4554_;
v___y_4528_ = v___y_4555_;
v___y_4529_ = v___y_4556_;
v_a_4530_ = v_a_4557_;
goto v___jp_4526_;
}
else
{
lean_dec_ref(v___y_4554_);
lean_del_object(v___x_4524_);
lean_dec(v_val_4522_);
return v___y_4556_;
}
}
v___jp_4558_:
{
lean_object* v___x_4560_; lean_object* v___x_4561_; lean_object* v___x_4562_; lean_object* v___x_4563_; lean_object* v___x_4564_; lean_object* v___x_4565_; uint8_t v___x_4566_; 
v___x_4560_ = lean_unsigned_to_nat(0u);
v___x_4561_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
v___x_4562_ = l_Lean_ConstantInfo_type(v_val_4522_);
v___x_4563_ = l_Lean_Expr_getUsedConstants(v___x_4562_);
v___x_4564_ = l_Array_append___redArg(v___x_4563_, v___y_4559_);
lean_dec_ref(v___y_4559_);
v___x_4565_ = lean_array_get_size(v___x_4564_);
v___x_4566_ = lean_nat_dec_lt(v___x_4560_, v___x_4565_);
if (v___x_4566_ == 0)
{
lean_object* v___x_4567_; 
lean_dec_ref(v___x_4564_);
lean_dec_ref(v_env_4519_);
v___x_4567_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4567_, 0, v___x_4561_);
v___y_4527_ = v___x_4561_;
v___y_4528_ = v___x_4560_;
v___y_4529_ = v___x_4567_;
v_a_4530_ = v___x_4561_;
goto v___jp_4526_;
}
else
{
uint8_t v___x_4568_; 
v___x_4568_ = lean_nat_dec_le(v___x_4565_, v___x_4565_);
if (v___x_4568_ == 0)
{
if (v___x_4566_ == 0)
{
lean_object* v___x_4569_; 
lean_dec_ref(v___x_4564_);
lean_dec_ref(v_env_4519_);
v___x_4569_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4569_, 0, v___x_4561_);
v___y_4527_ = v___x_4561_;
v___y_4528_ = v___x_4560_;
v___y_4529_ = v___x_4569_;
v_a_4530_ = v___x_4561_;
goto v___jp_4526_;
}
else
{
size_t v___x_4570_; size_t v___x_4571_; lean_object* v___x_4572_; 
v___x_4570_ = ((size_t)0ULL);
v___x_4571_ = lean_usize_of_nat(v___x_4565_);
v___x_4572_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(v_env_4519_, v___x_4564_, v___x_4570_, v___x_4571_, v___x_4561_, v_a_4516_);
lean_dec_ref(v___x_4564_);
v___y_4554_ = v___x_4561_;
v___y_4555_ = v___x_4560_;
v___y_4556_ = v___x_4572_;
goto v___jp_4553_;
}
}
else
{
size_t v___x_4573_; size_t v___x_4574_; lean_object* v___x_4575_; 
v___x_4573_ = ((size_t)0ULL);
v___x_4574_ = lean_usize_of_nat(v___x_4565_);
v___x_4575_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(v_env_4519_, v___x_4564_, v___x_4573_, v___x_4574_, v___x_4561_, v_a_4516_);
lean_dec_ref(v___x_4564_);
v___y_4554_ = v___x_4561_;
v___y_4555_ = v___x_4560_;
v___y_4556_ = v___x_4575_;
goto v___jp_4553_;
}
}
}
}
}
else
{
lean_object* v___x_4582_; lean_object* v___x_4583_; 
lean_dec(v___x_4521_);
lean_dec_ref(v_env_4519_);
v___x_4582_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__1));
v___x_4583_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4583_, 0, v___x_4582_);
return v___x_4583_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms___boxed(lean_object* v_constant_4584_, lean_object* v_a_4585_, lean_object* v_a_4586_, lean_object* v_a_4587_, lean_object* v_a_4588_, lean_object* v_a_4589_){
_start:
{
lean_object* v_res_4590_; 
v_res_4590_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms(v_constant_4584_, v_a_4585_, v_a_4586_, v_a_4587_, v_a_4588_);
lean_dec(v_a_4588_);
lean_dec_ref(v_a_4587_);
lean_dec(v_a_4586_);
lean_dec_ref(v_a_4585_);
return v_res_4590_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1(lean_object* v___x_4591_, lean_object* v_as_4592_, size_t v_i_4593_, size_t v_stop_4594_, lean_object* v_b_4595_, lean_object* v___y_4596_, lean_object* v___y_4597_, lean_object* v___y_4598_, lean_object* v___y_4599_){
_start:
{
lean_object* v___x_4601_; 
v___x_4601_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___redArg(v___x_4591_, v_as_4592_, v_i_4593_, v_stop_4594_, v_b_4595_, v___y_4599_);
return v___x_4601_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1___boxed(lean_object* v___x_4602_, lean_object* v_as_4603_, lean_object* v_i_4604_, lean_object* v_stop_4605_, lean_object* v_b_4606_, lean_object* v___y_4607_, lean_object* v___y_4608_, lean_object* v___y_4609_, lean_object* v___y_4610_, lean_object* v___y_4611_){
_start:
{
size_t v_i_boxed_4612_; size_t v_stop_boxed_4613_; lean_object* v_res_4614_; 
v_i_boxed_4612_ = lean_unbox_usize(v_i_4604_);
lean_dec(v_i_4604_);
v_stop_boxed_4613_ = lean_unbox_usize(v_stop_4605_);
lean_dec(v_stop_4605_);
v_res_4614_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_proofAxioms_spec__1(v___x_4602_, v_as_4603_, v_i_boxed_4612_, v_stop_boxed_4613_, v_b_4606_, v___y_4607_, v___y_4608_, v___y_4609_, v___y_4610_);
lean_dec(v___y_4610_);
lean_dec_ref(v___y_4609_);
lean_dec(v___y_4608_);
lean_dec_ref(v___y_4607_);
lean_dec_ref(v_as_4603_);
return v_res_4614_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0(void){
_start:
{
lean_object* v___x_4615_; lean_object* v___x_4616_; lean_object* v___x_4617_; uint8_t v___x_4618_; lean_object* v___x_4619_; lean_object* v___x_4620_; 
v___x_4615_ = l_Lean_instInhabitedPosition_default;
v___x_4616_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_4617_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___x_4618_ = 0;
v___x_4619_ = lean_box(0);
v___x_4620_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4620_, 0, v___x_4619_);
lean_ctor_set(v___x_4620_, 1, v___x_4619_);
lean_ctor_set(v___x_4620_, 2, v___x_4617_);
lean_ctor_set(v___x_4620_, 3, v___x_4616_);
lean_ctor_set(v___x_4620_, 4, v___x_4615_);
lean_ctor_set_uint8(v___x_4620_, sizeof(void*)*5, v___x_4618_);
return v___x_4620_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default(void){
_start:
{
lean_object* v___x_4621_; 
v___x_4621_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0, &lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default___closed__0);
return v___x_4621_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement(void){
_start:
{
lean_object* v___x_4622_; 
v___x_4622_ = lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default;
return v___x_4622_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0(lean_object* v___f_4628_, lean_object* v_j_4629_){
_start:
{
lean_object* v___y_4631_; lean_object* v___y_4632_; lean_object* v_position_4635_; lean_object* v_module_4636_; lean_object* v_name_4637_; uint8_t v_status_4638_; lean_object* v_detail_4639_; lean_object* v_axioms_4640_; lean_object* v_line_4641_; lean_object* v_column_4642_; lean_object* v___x_4644_; uint8_t v_isShared_4645_; uint8_t v_isSharedCheck_4692_; 
v_position_4635_ = lean_ctor_get(v_j_4629_, 4);
lean_inc_ref(v_position_4635_);
v_module_4636_ = lean_ctor_get(v_j_4629_, 0);
lean_inc(v_module_4636_);
v_name_4637_ = lean_ctor_get(v_j_4629_, 1);
lean_inc(v_name_4637_);
v_status_4638_ = lean_ctor_get_uint8(v_j_4629_, sizeof(void*)*5);
v_detail_4639_ = lean_ctor_get(v_j_4629_, 2);
lean_inc_ref(v_detail_4639_);
v_axioms_4640_ = lean_ctor_get(v_j_4629_, 3);
lean_inc_ref(v_axioms_4640_);
lean_dec_ref(v_j_4629_);
v_line_4641_ = lean_ctor_get(v_position_4635_, 0);
v_column_4642_ = lean_ctor_get(v_position_4635_, 1);
v_isSharedCheck_4692_ = !lean_is_exclusive(v_position_4635_);
if (v_isSharedCheck_4692_ == 0)
{
v___x_4644_ = v_position_4635_;
v_isShared_4645_ = v_isSharedCheck_4692_;
goto v_resetjp_4643_;
}
else
{
lean_inc(v_column_4642_);
lean_inc(v_line_4641_);
lean_dec(v_position_4635_);
v___x_4644_ = lean_box(0);
v_isShared_4645_ = v_isSharedCheck_4692_;
goto v_resetjp_4643_;
}
v___jp_4630_:
{
lean_object* v___x_4633_; lean_object* v___x_4634_; 
v___x_4633_ = l_List_appendTR___redArg(v___y_4631_, v___y_4632_);
v___x_4634_ = l_Lean_Json_mkObj(v___x_4633_);
lean_dec(v___x_4633_);
return v___x_4634_;
}
v_resetjp_4643_:
{
uint8_t v___x_4646_; lean_object* v___x_4647_; lean_object* v___x_4648_; lean_object* v___x_4649_; lean_object* v___x_4651_; 
v___x_4646_ = 1;
v___x_4647_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_4636_, v___x_4646_);
v___x_4648_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1));
v___x_4649_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_4649_, 0, v___x_4647_);
if (v_isShared_4645_ == 0)
{
lean_ctor_set(v___x_4644_, 1, v___x_4649_);
lean_ctor_set(v___x_4644_, 0, v___x_4648_);
v___x_4651_ = v___x_4644_;
goto v_reusejp_4650_;
}
else
{
lean_object* v_reuseFailAlloc_4691_; 
v_reuseFailAlloc_4691_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_4691_, 0, v___x_4648_);
lean_ctor_set(v_reuseFailAlloc_4691_, 1, v___x_4649_);
v___x_4651_ = v_reuseFailAlloc_4691_;
goto v_reusejp_4650_;
}
v_reusejp_4650_:
{
lean_object* v___x_4652_; lean_object* v___x_4653_; lean_object* v___x_4654_; lean_object* v___x_4655_; lean_object* v___x_4656_; lean_object* v___x_4657_; lean_object* v___x_4658_; lean_object* v___x_4659_; lean_object* v___x_4660_; lean_object* v___x_4661_; lean_object* v___x_4662_; lean_object* v___x_4663_; lean_object* v___x_4664_; lean_object* v___x_4665_; lean_object* v___x_4666_; lean_object* v___x_4667_; lean_object* v___x_4668_; lean_object* v___x_4669_; lean_object* v___x_4670_; lean_object* v___x_4671_; lean_object* v___x_4672_; lean_object* v___x_4673_; lean_object* v___y_4675_; lean_object* v___x_4684_; lean_object* v___x_4685_; uint8_t v___x_4686_; 
v___x_4652_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__0));
v___x_4653_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_name_4637_, v___x_4646_);
v___x_4654_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_4654_, 0, v___x_4653_);
v___x_4655_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4655_, 0, v___x_4652_);
lean_ctor_set(v___x_4655_, 1, v___x_4654_);
v___x_4656_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__1));
v___x_4657_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_4638_);
v___x_4658_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_4658_, 0, v___x_4657_);
v___x_4659_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4659_, 0, v___x_4656_);
lean_ctor_set(v___x_4659_, 1, v___x_4658_);
v___x_4660_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__2));
v___x_4661_ = l_Lean_JsonNumber_fromNat(v_line_4641_);
v___x_4662_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_4662_, 0, v___x_4661_);
v___x_4663_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4663_, 0, v___x_4660_);
lean_ctor_set(v___x_4663_, 1, v___x_4662_);
v___x_4664_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0));
v___x_4665_ = l_Lean_JsonNumber_fromNat(v_column_4642_);
v___x_4666_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_4666_, 0, v___x_4665_);
v___x_4667_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4667_, 0, v___x_4664_);
lean_ctor_set(v___x_4667_, 1, v___x_4666_);
v___x_4668_ = lean_box(0);
v___x_4669_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4669_, 0, v___x_4667_);
lean_ctor_set(v___x_4669_, 1, v___x_4668_);
v___x_4670_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4670_, 0, v___x_4663_);
lean_ctor_set(v___x_4670_, 1, v___x_4669_);
v___x_4671_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4671_, 0, v___x_4659_);
lean_ctor_set(v___x_4671_, 1, v___x_4670_);
v___x_4672_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4672_, 0, v___x_4655_);
lean_ctor_set(v___x_4672_, 1, v___x_4671_);
v___x_4673_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4673_, 0, v___x_4651_);
lean_ctor_set(v___x_4673_, 1, v___x_4672_);
v___x_4684_ = lean_string_utf8_byte_size(v_detail_4639_);
v___x_4685_ = lean_unsigned_to_nat(0u);
v___x_4686_ = lean_nat_dec_eq(v___x_4684_, v___x_4685_);
if (v___x_4686_ == 0)
{
lean_object* v___x_4687_; lean_object* v___x_4688_; lean_object* v___x_4689_; lean_object* v___x_4690_; 
v___x_4687_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__4));
v___x_4688_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_4688_, 0, v_detail_4639_);
v___x_4689_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4689_, 0, v___x_4687_);
lean_ctor_set(v___x_4689_, 1, v___x_4688_);
v___x_4690_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4690_, 0, v___x_4689_);
lean_ctor_set(v___x_4690_, 1, v___x_4668_);
v___y_4675_ = v___x_4690_;
goto v___jp_4674_;
}
else
{
lean_dec_ref(v_detail_4639_);
v___y_4675_ = v___x_4668_;
goto v___jp_4674_;
}
v___jp_4674_:
{
lean_object* v___x_4676_; lean_object* v___x_4677_; lean_object* v___x_4678_; uint8_t v___x_4679_; 
v___x_4676_ = l_List_appendTR___redArg(v___x_4673_, v___y_4675_);
v___x_4677_ = lean_array_get_size(v_axioms_4640_);
v___x_4678_ = lean_unsigned_to_nat(0u);
v___x_4679_ = lean_nat_dec_eq(v___x_4677_, v___x_4678_);
if (v___x_4679_ == 0)
{
lean_object* v___x_4680_; lean_object* v___x_4681_; lean_object* v___x_4682_; lean_object* v___x_4683_; 
v___x_4680_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__3));
v___x_4681_ = l_Lean_Array_toJson___redArg(v___f_4628_, v_axioms_4640_);
v___x_4682_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4682_, 0, v___x_4680_);
lean_ctor_set(v___x_4682_, 1, v___x_4681_);
v___x_4683_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_4683_, 0, v___x_4682_);
lean_ctor_set(v___x_4683_, 1, v___x_4668_);
v___y_4631_ = v___x_4676_;
v___y_4632_ = v___x_4683_;
goto v___jp_4630_;
}
else
{
lean_dec_ref(v_axioms_4640_);
lean_dec_ref(v___f_4628_);
v___y_4631_ = v___x_4676_;
v___y_4632_ = v___x_4668_;
goto v___jp_4630_;
}
}
}
}
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0(lean_object* v_x2_4697_, lean_object* v_as_4698_, size_t v_i_4699_, size_t v_stop_4700_){
_start:
{
uint8_t v___x_4701_; 
v___x_4701_ = lean_usize_dec_eq(v_i_4699_, v_stop_4700_);
if (v___x_4701_ == 0)
{
uint8_t v___x_4702_; lean_object* v___x_4703_; lean_object* v___x_4704_; uint8_t v___x_4705_; 
v___x_4702_ = 1;
v___x_4703_ = lean_array_uget_borrowed(v_as_4698_, v_i_4699_);
lean_inc(v___x_4703_);
v___x_4704_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v___x_4703_, v___x_4702_);
v___x_4705_ = lean_string_dec_eq(v___x_4704_, v_x2_4697_);
lean_dec_ref(v___x_4704_);
if (v___x_4705_ == 0)
{
size_t v___x_4706_; size_t v___x_4707_; 
v___x_4706_ = ((size_t)1ULL);
v___x_4707_ = lean_usize_add(v_i_4699_, v___x_4706_);
v_i_4699_ = v___x_4707_;
goto _start;
}
else
{
return v___x_4702_;
}
}
else
{
uint8_t v___x_4709_; 
v___x_4709_ = 0;
return v___x_4709_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0___boxed(lean_object* v_x2_4710_, lean_object* v_as_4711_, lean_object* v_i_4712_, lean_object* v_stop_4713_){
_start:
{
size_t v_i_boxed_4714_; size_t v_stop_boxed_4715_; uint8_t v_res_4716_; lean_object* v_r_4717_; 
v_i_boxed_4714_ = lean_unbox_usize(v_i_4712_);
lean_dec(v_i_4712_);
v_stop_boxed_4715_ = lean_unbox_usize(v_stop_4713_);
lean_dec(v_stop_4713_);
v_res_4716_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0(v_x2_4710_, v_as_4711_, v_i_boxed_4714_, v_stop_boxed_4715_);
lean_dec_ref(v_as_4711_);
lean_dec_ref(v_x2_4710_);
v_r_4717_ = lean_box(v_res_4716_);
return v_r_4717_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0(void){
_start:
{
lean_object* v___x_4718_; lean_object* v___x_4719_; 
v___x_4718_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms));
v___x_4719_ = lean_array_get_size(v___x_4718_);
return v___x_4719_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1(void){
_start:
{
lean_object* v___x_4720_; lean_object* v___x_4721_; uint8_t v___x_4722_; 
v___x_4720_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0);
v___x_4721_ = lean_unsigned_to_nat(0u);
v___x_4722_ = lean_nat_dec_lt(v___x_4721_, v___x_4720_);
return v___x_4722_;
}
}
static size_t _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2(void){
_start:
{
lean_object* v___x_4723_; size_t v___x_4724_; 
v___x_4723_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__0);
v___x_4724_ = lean_usize_of_nat(v___x_4723_);
return v___x_4724_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1(lean_object* v_as_4725_, size_t v_i_4726_, size_t v_stop_4727_, lean_object* v_b_4728_){
_start:
{
lean_object* v___y_4730_; uint8_t v___x_4734_; 
v___x_4734_ = lean_usize_dec_eq(v_i_4726_, v_stop_4727_);
if (v___x_4734_ == 0)
{
lean_object* v___x_4735_; lean_object* v___x_4736_; uint8_t v___x_4737_; 
v___x_4735_ = lean_array_uget_borrowed(v_as_4725_, v_i_4726_);
v___x_4736_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_standardAxioms));
v___x_4737_ = lean_uint8_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__1);
if (v___x_4737_ == 0)
{
lean_object* v___x_4738_; 
lean_inc(v___x_4735_);
v___x_4738_ = lean_array_push(v_b_4728_, v___x_4735_);
v___y_4730_ = v___x_4738_;
goto v___jp_4729_;
}
else
{
if (v___x_4737_ == 0)
{
lean_object* v___x_4739_; 
lean_inc(v___x_4735_);
v___x_4739_ = lean_array_push(v_b_4728_, v___x_4735_);
v___y_4730_ = v___x_4739_;
goto v___jp_4729_;
}
else
{
size_t v___x_4740_; size_t v___x_4741_; uint8_t v___x_4742_; 
v___x_4740_ = ((size_t)0ULL);
v___x_4741_ = lean_usize_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___closed__2);
v___x_4742_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Check_TheoremJudgement_text_spec__0(v___x_4735_, v___x_4736_, v___x_4740_, v___x_4741_);
if (v___x_4742_ == 0)
{
lean_object* v___x_4743_; 
lean_inc(v___x_4735_);
v___x_4743_ = lean_array_push(v_b_4728_, v___x_4735_);
v___y_4730_ = v___x_4743_;
goto v___jp_4729_;
}
else
{
v___y_4730_ = v_b_4728_;
goto v___jp_4729_;
}
}
}
}
else
{
return v_b_4728_;
}
v___jp_4729_:
{
size_t v___x_4731_; size_t v___x_4732_; 
v___x_4731_ = ((size_t)1ULL);
v___x_4732_ = lean_usize_add(v_i_4726_, v___x_4731_);
v_i_4726_ = v___x_4732_;
v_b_4728_ = v___y_4730_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1___boxed(lean_object* v_as_4744_, lean_object* v_i_4745_, lean_object* v_stop_4746_, lean_object* v_b_4747_){
_start:
{
size_t v_i_boxed_4748_; size_t v_stop_boxed_4749_; lean_object* v_res_4750_; 
v_i_boxed_4748_ = lean_unbox_usize(v_i_4745_);
lean_dec(v_i_4745_);
v_stop_boxed_4749_ = lean_unbox_usize(v_stop_4746_);
lean_dec(v_stop_4746_);
v_res_4750_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1(v_as_4744_, v_i_boxed_4748_, v_stop_boxed_4749_, v_b_4747_);
lean_dec_ref(v_as_4744_);
return v_res_4750_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text(lean_object* v_j_4754_){
_start:
{
lean_object* v_module_4755_; lean_object* v_name_4756_; uint8_t v_status_4757_; lean_object* v_detail_4758_; lean_object* v_axioms_4759_; lean_object* v_position_4760_; lean_object* v___y_4762_; 
v_module_4755_ = lean_ctor_get(v_j_4754_, 0);
lean_inc(v_module_4755_);
v_name_4756_ = lean_ctor_get(v_j_4754_, 1);
lean_inc(v_name_4756_);
v_status_4757_ = lean_ctor_get_uint8(v_j_4754_, sizeof(void*)*5);
v_detail_4758_ = lean_ctor_get(v_j_4754_, 2);
lean_inc_ref(v_detail_4758_);
v_axioms_4759_ = lean_ctor_get(v_j_4754_, 3);
lean_inc_ref(v_axioms_4759_);
v_position_4760_ = lean_ctor_get(v_j_4754_, 4);
lean_inc_ref(v_position_4760_);
lean_dec_ref(v_j_4754_);
switch(v_status_4757_)
{
case 5:
{
lean_object* v___x_4783_; lean_object* v___x_4784_; 
lean_dec_ref(v_axioms_4759_);
v___x_4783_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0));
v___x_4784_ = lean_string_append(v___x_4783_, v_detail_4758_);
lean_dec_ref(v_detail_4758_);
v___y_4762_ = v___x_4784_;
goto v___jp_4761_;
}
case 2:
{
lean_object* v___x_4785_; lean_object* v___x_4786_; lean_object* v___y_4788_; lean_object* v___x_4792_; lean_object* v___x_4793_; lean_object* v___x_4794_; uint8_t v___x_4795_; 
lean_dec_ref(v_detail_4758_);
v___x_4785_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0));
v___x_4786_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__2));
v___x_4792_ = lean_unsigned_to_nat(0u);
v___x_4793_ = lean_array_get_size(v_axioms_4759_);
v___x_4794_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
v___x_4795_ = lean_nat_dec_lt(v___x_4792_, v___x_4793_);
if (v___x_4795_ == 0)
{
lean_dec_ref(v_axioms_4759_);
v___y_4788_ = v___x_4794_;
goto v___jp_4787_;
}
else
{
uint8_t v___x_4796_; 
v___x_4796_ = lean_nat_dec_le(v___x_4793_, v___x_4793_);
if (v___x_4796_ == 0)
{
if (v___x_4795_ == 0)
{
lean_dec_ref(v_axioms_4759_);
v___y_4788_ = v___x_4794_;
goto v___jp_4787_;
}
else
{
size_t v___x_4797_; size_t v___x_4798_; lean_object* v___x_4799_; 
v___x_4797_ = ((size_t)0ULL);
v___x_4798_ = lean_usize_of_nat(v___x_4793_);
v___x_4799_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1(v_axioms_4759_, v___x_4797_, v___x_4798_, v___x_4794_);
lean_dec_ref(v_axioms_4759_);
v___y_4788_ = v___x_4799_;
goto v___jp_4787_;
}
}
else
{
size_t v___x_4800_; size_t v___x_4801_; lean_object* v___x_4802_; 
v___x_4800_ = ((size_t)0ULL);
v___x_4801_ = lean_usize_of_nat(v___x_4793_);
v___x_4802_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_TheoremJudgement_text_spec__1(v_axioms_4759_, v___x_4800_, v___x_4801_, v___x_4794_);
lean_dec_ref(v_axioms_4759_);
v___y_4788_ = v___x_4802_;
goto v___jp_4787_;
}
}
v___jp_4787_:
{
lean_object* v___x_4789_; lean_object* v___x_4790_; lean_object* v___x_4791_; 
v___x_4789_ = lean_array_to_list(v___y_4788_);
v___x_4790_ = l_String_intercalate(v___x_4786_, v___x_4789_);
v___x_4791_ = lean_string_append(v___x_4785_, v___x_4790_);
lean_dec_ref(v___x_4790_);
v___y_4762_ = v___x_4791_;
goto v___jp_4761_;
}
}
default: 
{
lean_object* v___x_4803_; 
lean_dec_ref(v_axioms_4759_);
lean_dec_ref(v_detail_4758_);
v___x_4803_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___y_4762_ = v___x_4803_;
goto v___jp_4761_;
}
}
v___jp_4761_:
{
lean_object* v_line_4763_; lean_object* v_column_4764_; lean_object* v___x_4765_; lean_object* v___x_4766_; lean_object* v___x_4767_; lean_object* v___x_4768_; lean_object* v___x_4769_; lean_object* v___x_4770_; lean_object* v___x_4771_; lean_object* v___x_4772_; lean_object* v___x_4773_; lean_object* v___x_4774_; uint8_t v___x_4775_; lean_object* v___x_4776_; lean_object* v___x_4777_; lean_object* v___x_4778_; lean_object* v___x_4779_; lean_object* v___x_4780_; lean_object* v___x_4781_; lean_object* v___x_4782_; 
v_line_4763_ = lean_ctor_get(v_position_4760_, 0);
lean_inc(v_line_4763_);
v_column_4764_ = lean_ctor_get(v_position_4760_, 1);
lean_inc(v_column_4764_);
lean_dec_ref(v_position_4760_);
v___x_4765_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_moduleFile(v_module_4755_);
v___x_4766_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__0));
v___x_4767_ = lean_string_append(v___x_4765_, v___x_4766_);
v___x_4768_ = l_Nat_reprFast(v_line_4763_);
v___x_4769_ = lean_string_append(v___x_4767_, v___x_4768_);
lean_dec_ref(v___x_4768_);
v___x_4770_ = lean_string_append(v___x_4769_, v___x_4766_);
v___x_4771_ = l_Nat_reprFast(v_column_4764_);
v___x_4772_ = lean_string_append(v___x_4770_, v___x_4771_);
lean_dec_ref(v___x_4771_);
v___x_4773_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text___closed__1));
v___x_4774_ = lean_string_append(v___x_4772_, v___x_4773_);
v___x_4775_ = 1;
v___x_4776_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_name_4756_, v___x_4775_);
v___x_4777_ = lean_string_append(v___x_4774_, v___x_4776_);
lean_dec_ref(v___x_4776_);
v___x_4778_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___closed__0));
v___x_4779_ = lean_string_append(v___x_4777_, v___x_4778_);
v___x_4780_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_4757_);
v___x_4781_ = lean_string_append(v___x_4779_, v___x_4780_);
lean_dec_ref(v___x_4780_);
v___x_4782_ = lean_string_append(v___x_4781_, v___y_4762_);
lean_dec_ref(v___y_4762_);
return v___x_4782_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0(lean_object* v_as_4805_){
_start:
{
lean_object* v___f_4806_; lean_object* v___x_4807_; 
v___f_4806_ = ((lean_object*)(lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0___closed__0));
v___x_4807_ = l_List_eraseDupsBy___redArg(v___f_4806_, v_as_4805_);
return v___x_4807_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1(lean_object* v_as_4808_, size_t v_i_4809_, size_t v_stop_4810_, lean_object* v_b_4811_, lean_object* v___y_4812_, lean_object* v___y_4813_, lean_object* v___y_4814_, lean_object* v___y_4815_){
_start:
{
lean_object* v_a_4818_; uint8_t v___x_4822_; 
v___x_4822_ = lean_usize_dec_eq(v_i_4809_, v_stop_4810_);
if (v___x_4822_ == 0)
{
lean_object* v___x_4823_; lean_object* v___x_4824_; 
v___x_4823_ = lean_array_uget_borrowed(v_as_4808_, v_i_4809_);
lean_inc(v___x_4823_);
v___x_4824_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_proofAxioms(v___x_4823_, v___y_4812_, v___y_4813_, v___y_4814_, v___y_4815_);
if (lean_obj_tag(v___x_4824_) == 0)
{
lean_object* v_a_4825_; lean_object* v___x_4826_; 
v_a_4825_ = lean_ctor_get(v___x_4824_, 0);
lean_inc(v_a_4825_);
lean_dec_ref_known(v___x_4824_, 1);
v___x_4826_ = l_Array_append___redArg(v_b_4811_, v_a_4825_);
lean_dec(v_a_4825_);
v_a_4818_ = v___x_4826_;
goto v___jp_4817_;
}
else
{
lean_dec_ref(v_b_4811_);
if (lean_obj_tag(v___x_4824_) == 0)
{
lean_object* v_a_4827_; 
v_a_4827_ = lean_ctor_get(v___x_4824_, 0);
lean_inc(v_a_4827_);
lean_dec_ref_known(v___x_4824_, 1);
v_a_4818_ = v_a_4827_;
goto v___jp_4817_;
}
else
{
return v___x_4824_;
}
}
}
else
{
lean_object* v___x_4828_; 
v___x_4828_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4828_, 0, v_b_4811_);
return v___x_4828_;
}
v___jp_4817_:
{
size_t v___x_4819_; size_t v___x_4820_; 
v___x_4819_ = ((size_t)1ULL);
v___x_4820_ = lean_usize_add(v_i_4809_, v___x_4819_);
v_i_4809_ = v___x_4820_;
v_b_4811_ = v_a_4818_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1___boxed(lean_object* v_as_4829_, lean_object* v_i_4830_, lean_object* v_stop_4831_, lean_object* v_b_4832_, lean_object* v___y_4833_, lean_object* v___y_4834_, lean_object* v___y_4835_, lean_object* v___y_4836_, lean_object* v___y_4837_){
_start:
{
size_t v_i_boxed_4838_; size_t v_stop_boxed_4839_; lean_object* v_res_4840_; 
v_i_boxed_4838_ = lean_unbox_usize(v_i_4830_);
lean_dec(v_i_4830_);
v_stop_boxed_4839_ = lean_unbox_usize(v_stop_4831_);
lean_dec(v_stop_4831_);
v_res_4840_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1(v_as_4829_, v_i_boxed_4838_, v_stop_boxed_4839_, v_b_4832_, v___y_4833_, v___y_4834_, v___y_4835_, v___y_4836_);
lean_dec(v___y_4836_);
lean_dec_ref(v___y_4835_);
lean_dec(v___y_4834_);
lean_dec_ref(v___y_4833_);
lean_dec_ref(v_as_4829_);
return v_res_4840_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg(lean_object* v_judge_4844_, lean_object* v_d_4845_, lean_object* v_module_4846_, lean_object* v_name_4847_, lean_object* v_as_4848_, size_t v_sz_4849_, size_t v_i_4850_, lean_object* v_b_4851_, lean_object* v___y_4852_, lean_object* v___y_4853_){
_start:
{
uint8_t v___x_4855_; 
v___x_4855_ = lean_usize_dec_lt(v_i_4850_, v_sz_4849_);
if (v___x_4855_ == 0)
{
lean_object* v___x_4856_; 
lean_dec(v_name_4847_);
lean_dec(v_module_4846_);
v___x_4856_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4856_, 0, v_b_4851_);
return v___x_4856_;
}
else
{
lean_object* v___x_4857_; lean_object* v___x_4858_; lean_object* v_a_4859_; lean_object* v___x_4860_; lean_object* v_env_4861_; lean_object* v_ref_4862_; lean_object* v___x_4863_; lean_object* v___x_4864_; 
lean_dec_ref(v_b_4851_);
v___x_4857_ = lean_box(0);
v___x_4858_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___closed__0));
v_a_4859_ = lean_array_uget_borrowed(v_as_4848_, v_i_4850_);
v___x_4860_ = lean_st_ref_get(v___y_4853_);
v_env_4861_ = lean_ctor_get(v___x_4860_, 0);
lean_inc_ref(v_env_4861_);
lean_dec(v___x_4860_);
v_ref_4862_ = lean_ctor_get(v___y_4852_, 2);
v___x_4863_ = lean_box(0);
lean_inc(v_a_4859_);
v___x_4864_ = lp_leanfran_x2dcpp_Leanfran_Check_rejection(v_judge_4844_, v_env_4861_, v_a_4859_, v___x_4863_);
if (lean_obj_tag(v___x_4864_) == 0)
{
lean_object* v_a_4865_; lean_object* v___x_4867_; uint8_t v_isShared_4868_; uint8_t v_isSharedCheck_4889_; 
v_a_4865_ = lean_ctor_get(v___x_4864_, 0);
v_isSharedCheck_4889_ = !lean_is_exclusive(v___x_4864_);
if (v_isSharedCheck_4889_ == 0)
{
v___x_4867_ = v___x_4864_;
v_isShared_4868_ = v_isSharedCheck_4889_;
goto v_resetjp_4866_;
}
else
{
lean_inc(v_a_4865_);
lean_dec(v___x_4864_);
v___x_4867_ = lean_box(0);
v_isShared_4868_ = v_isSharedCheck_4889_;
goto v_resetjp_4866_;
}
v_resetjp_4866_:
{
if (lean_obj_tag(v_a_4865_) == 1)
{
lean_object* v_val_4869_; lean_object* v___x_4871_; uint8_t v_isShared_4872_; uint8_t v_isSharedCheck_4885_; 
v_val_4869_ = lean_ctor_get(v_a_4865_, 0);
v_isSharedCheck_4885_ = !lean_is_exclusive(v_a_4865_);
if (v_isSharedCheck_4885_ == 0)
{
v___x_4871_ = v_a_4865_;
v_isShared_4872_ = v_isSharedCheck_4885_;
goto v_resetjp_4870_;
}
else
{
lean_inc(v_val_4869_);
lean_dec(v_a_4865_);
v___x_4871_ = lean_box(0);
v_isShared_4872_ = v_isSharedCheck_4885_;
goto v_resetjp_4870_;
}
v_resetjp_4870_:
{
lean_object* v_position_4873_; uint8_t v___x_4874_; lean_object* v___x_4875_; lean_object* v___x_4876_; lean_object* v___x_4878_; 
v_position_4873_ = lean_ctor_get(v_d_4845_, 1);
v___x_4874_ = 5;
v___x_4875_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instFromJsonObligationRef___lam__0___closed__13));
lean_inc_ref(v_position_4873_);
v___x_4876_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4876_, 0, v_module_4846_);
lean_ctor_set(v___x_4876_, 1, v_name_4847_);
lean_ctor_set(v___x_4876_, 2, v_val_4869_);
lean_ctor_set(v___x_4876_, 3, v___x_4875_);
lean_ctor_set(v___x_4876_, 4, v_position_4873_);
lean_ctor_set_uint8(v___x_4876_, sizeof(void*)*5, v___x_4874_);
if (v_isShared_4872_ == 0)
{
lean_ctor_set(v___x_4871_, 0, v___x_4876_);
v___x_4878_ = v___x_4871_;
goto v_reusejp_4877_;
}
else
{
lean_object* v_reuseFailAlloc_4884_; 
v_reuseFailAlloc_4884_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4884_, 0, v___x_4876_);
v___x_4878_ = v_reuseFailAlloc_4884_;
goto v_reusejp_4877_;
}
v_reusejp_4877_:
{
lean_object* v___x_4879_; lean_object* v___x_4880_; lean_object* v___x_4882_; 
v___x_4879_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4879_, 0, v___x_4878_);
v___x_4880_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4880_, 0, v___x_4879_);
lean_ctor_set(v___x_4880_, 1, v___x_4857_);
if (v_isShared_4868_ == 0)
{
lean_ctor_set(v___x_4867_, 0, v___x_4880_);
v___x_4882_ = v___x_4867_;
goto v_reusejp_4881_;
}
else
{
lean_object* v_reuseFailAlloc_4883_; 
v_reuseFailAlloc_4883_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4883_, 0, v___x_4880_);
v___x_4882_ = v_reuseFailAlloc_4883_;
goto v_reusejp_4881_;
}
v_reusejp_4881_:
{
return v___x_4882_;
}
}
}
}
else
{
size_t v___x_4886_; size_t v___x_4887_; 
lean_del_object(v___x_4867_);
lean_dec(v_a_4865_);
v___x_4886_ = ((size_t)1ULL);
v___x_4887_ = lean_usize_add(v_i_4850_, v___x_4886_);
v_i_4850_ = v___x_4887_;
v_b_4851_ = v___x_4858_;
goto _start;
}
}
}
else
{
lean_object* v_a_4890_; lean_object* v___x_4892_; uint8_t v_isShared_4893_; uint8_t v_isSharedCheck_4901_; 
lean_dec(v_name_4847_);
lean_dec(v_module_4846_);
v_a_4890_ = lean_ctor_get(v___x_4864_, 0);
v_isSharedCheck_4901_ = !lean_is_exclusive(v___x_4864_);
if (v_isSharedCheck_4901_ == 0)
{
v___x_4892_ = v___x_4864_;
v_isShared_4893_ = v_isSharedCheck_4901_;
goto v_resetjp_4891_;
}
else
{
lean_inc(v_a_4890_);
lean_dec(v___x_4864_);
v___x_4892_ = lean_box(0);
v_isShared_4893_ = v_isSharedCheck_4901_;
goto v_resetjp_4891_;
}
v_resetjp_4891_:
{
lean_object* v___x_4894_; lean_object* v___x_4895_; lean_object* v___x_4896_; lean_object* v___x_4897_; lean_object* v___x_4899_; 
v___x_4894_ = lean_io_error_to_string(v_a_4890_);
v___x_4895_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_4895_, 0, v___x_4894_);
v___x_4896_ = l_Lean_MessageData_ofFormat(v___x_4895_);
lean_inc(v_ref_4862_);
v___x_4897_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_4897_, 0, v_ref_4862_);
lean_ctor_set(v___x_4897_, 1, v___x_4896_);
if (v_isShared_4893_ == 0)
{
lean_ctor_set(v___x_4892_, 0, v___x_4897_);
v___x_4899_ = v___x_4892_;
goto v_reusejp_4898_;
}
else
{
lean_object* v_reuseFailAlloc_4900_; 
v_reuseFailAlloc_4900_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_4900_, 0, v___x_4897_);
v___x_4899_ = v_reuseFailAlloc_4900_;
goto v_reusejp_4898_;
}
v_reusejp_4898_:
{
return v___x_4899_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___boxed(lean_object* v_judge_4902_, lean_object* v_d_4903_, lean_object* v_module_4904_, lean_object* v_name_4905_, lean_object* v_as_4906_, lean_object* v_sz_4907_, lean_object* v_i_4908_, lean_object* v_b_4909_, lean_object* v___y_4910_, lean_object* v___y_4911_, lean_object* v___y_4912_){
_start:
{
size_t v_sz_boxed_4913_; size_t v_i_boxed_4914_; lean_object* v_res_4915_; 
v_sz_boxed_4913_ = lean_unbox_usize(v_sz_4907_);
lean_dec(v_sz_4907_);
v_i_boxed_4914_ = lean_unbox_usize(v_i_4908_);
lean_dec(v_i_4908_);
v_res_4915_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg(v_judge_4902_, v_d_4903_, v_module_4904_, v_name_4905_, v_as_4906_, v_sz_boxed_4913_, v_i_boxed_4914_, v_b_4909_, v___y_4910_, v___y_4911_);
lean_dec(v___y_4911_);
lean_dec_ref(v___y_4910_);
lean_dec_ref(v_as_4906_);
lean_dec_ref(v_d_4903_);
lean_dec_ref(v_judge_4902_);
return v_res_4915_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg(lean_object* v_as_4916_, size_t v_i_4917_, size_t v_stop_4918_, lean_object* v_b_4919_, lean_object* v___y_4920_){
_start:
{
lean_object* v_a_4923_; uint8_t v___x_4927_; 
v___x_4927_ = lean_usize_dec_eq(v_i_4917_, v_stop_4918_);
if (v___x_4927_ == 0)
{
lean_object* v___x_4928_; lean_object* v___x_4929_; 
v___x_4928_ = lean_array_uget_borrowed(v_as_4916_, v_i_4917_);
lean_inc(v___x_4928_);
v___x_4929_ = lp_leanfran_x2dcpp_Lean_collectAxioms___at___00Leanfran_Check_checkObligation_spec__1___redArg(v___x_4928_, v___y_4920_);
if (lean_obj_tag(v___x_4929_) == 0)
{
lean_object* v_a_4930_; lean_object* v___x_4931_; 
v_a_4930_ = lean_ctor_get(v___x_4929_, 0);
lean_inc(v_a_4930_);
lean_dec_ref_known(v___x_4929_, 1);
v___x_4931_ = l_Array_append___redArg(v_b_4919_, v_a_4930_);
lean_dec(v_a_4930_);
v_a_4923_ = v___x_4931_;
goto v___jp_4922_;
}
else
{
lean_dec_ref(v_b_4919_);
if (lean_obj_tag(v___x_4929_) == 0)
{
lean_object* v_a_4932_; 
v_a_4932_ = lean_ctor_get(v___x_4929_, 0);
lean_inc(v_a_4932_);
lean_dec_ref_known(v___x_4929_, 1);
v_a_4923_ = v_a_4932_;
goto v___jp_4922_;
}
else
{
return v___x_4929_;
}
}
}
else
{
lean_object* v___x_4933_; 
v___x_4933_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4933_, 0, v_b_4919_);
return v___x_4933_;
}
v___jp_4922_:
{
size_t v___x_4924_; size_t v___x_4925_; 
v___x_4924_ = ((size_t)1ULL);
v___x_4925_ = lean_usize_add(v_i_4917_, v___x_4924_);
v_i_4917_ = v___x_4925_;
v_b_4919_ = v_a_4923_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg___boxed(lean_object* v_as_4934_, lean_object* v_i_4935_, lean_object* v_stop_4936_, lean_object* v_b_4937_, lean_object* v___y_4938_, lean_object* v___y_4939_){
_start:
{
size_t v_i_boxed_4940_; size_t v_stop_boxed_4941_; lean_object* v_res_4942_; 
v_i_boxed_4940_ = lean_unbox_usize(v_i_4935_);
lean_dec(v_i_4935_);
v_stop_boxed_4941_ = lean_unbox_usize(v_stop_4936_);
lean_dec(v_stop_4936_);
v_res_4942_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg(v_as_4934_, v_i_boxed_4940_, v_stop_boxed_4941_, v_b_4937_, v___y_4938_);
lean_dec(v___y_4938_);
lean_dec_ref(v_as_4934_);
return v_res_4942_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0(void){
_start:
{
uint8_t v___x_4943_; lean_object* v___x_4944_; 
v___x_4943_ = 0;
v___x_4944_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_4943_);
return v___x_4944_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration(lean_object* v_judge_4945_, lean_object* v_module_4946_, lean_object* v_d_4947_, lean_object* v_a_4948_, lean_object* v_a_4949_, lean_object* v_a_4950_, lean_object* v_a_4951_){
_start:
{
lean_object* v_name_4953_; lean_object* v_position_4954_; lean_object* v_theorems_4955_; lean_object* v_values_4956_; uint8_t v___y_4958_; lean_object* v___y_4959_; lean_object* v___y_4960_; uint8_t v___y_4966_; lean_object* v___y_4967_; lean_object* v___y_4968_; lean_object* v___y_4969_; lean_object* v___y_4970_; lean_object* v___y_4971_; uint8_t v___y_4974_; lean_object* v___y_4975_; lean_object* v___y_4976_; lean_object* v___y_4977_; lean_object* v___y_4978_; lean_object* v___y_4979_; lean_object* v___y_4982_; lean_object* v___y_4983_; lean_object* v_a_4984_; lean_object* v___y_5005_; lean_object* v___y_5006_; lean_object* v___y_5007_; lean_object* v___y_5008_; lean_object* v___y_5009_; lean_object* v_a_5010_; lean_object* v___y_5028_; lean_object* v___y_5029_; lean_object* v___y_5030_; lean_object* v___y_5031_; lean_object* v___y_5032_; lean_object* v___y_5050_; lean_object* v___x_5077_; 
v_name_4953_ = lean_ctor_get(v_d_4947_, 0);
v_position_4954_ = lean_ctor_get(v_d_4947_, 1);
lean_inc_ref(v_position_4954_);
v_theorems_4955_ = lean_ctor_get(v_d_4947_, 2);
lean_inc_ref(v_theorems_4955_);
v_values_4956_ = lean_ctor_get(v_d_4947_, 3);
lean_inc_ref(v_values_4956_);
lean_inc(v_name_4953_);
v___x_5077_ = l_Lean_privateToUserName_x3f(v_name_4953_);
if (lean_obj_tag(v___x_5077_) == 0)
{
lean_inc(v_name_4953_);
v___y_5050_ = v_name_4953_;
goto v___jp_5049_;
}
else
{
lean_object* v_val_5078_; 
v_val_5078_ = lean_ctor_get(v___x_5077_, 0);
lean_inc(v_val_5078_);
lean_dec_ref_known(v___x_5077_, 1);
v___y_5050_ = v_val_5078_;
goto v___jp_5049_;
}
v___jp_4957_:
{
lean_object* v___x_4961_; lean_object* v___x_4962_; lean_object* v___x_4963_; lean_object* v___x_4964_; 
v___x_4961_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_checkObligation___closed__0));
v___x_4962_ = lean_alloc_ctor(0, 5, 1);
lean_ctor_set(v___x_4962_, 0, v_module_4946_);
lean_ctor_set(v___x_4962_, 1, v___y_4959_);
lean_ctor_set(v___x_4962_, 2, v___x_4961_);
lean_ctor_set(v___x_4962_, 3, v___y_4960_);
lean_ctor_set(v___x_4962_, 4, v_position_4954_);
lean_ctor_set_uint8(v___x_4962_, sizeof(void*)*5, v___y_4958_);
v___x_4963_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_4963_, 0, v___x_4962_);
v___x_4964_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_4964_, 0, v___x_4963_);
return v___x_4964_;
}
v___jp_4965_:
{
lean_object* v___x_4972_; 
v___x_4972_ = l___private_Init_Data_Array_QSort_Basic_0__Array_qsort_sort___at___00Lean_Parser_Error_toString_spec__1___redArg(v___y_4969_, v___y_4970_, v___y_4968_, v___y_4971_);
lean_dec(v___y_4971_);
lean_dec(v___y_4969_);
v___y_4958_ = v___y_4966_;
v___y_4959_ = v___y_4967_;
v___y_4960_ = v___x_4972_;
goto v___jp_4957_;
}
v___jp_4973_:
{
uint8_t v___x_4980_; 
v___x_4980_ = lean_nat_dec_le(v___y_4979_, v___y_4976_);
if (v___x_4980_ == 0)
{
lean_dec(v___y_4976_);
lean_inc(v___y_4979_);
v___y_4966_ = v___y_4974_;
v___y_4967_ = v___y_4975_;
v___y_4968_ = v___y_4979_;
v___y_4969_ = v___y_4977_;
v___y_4970_ = v___y_4978_;
v___y_4971_ = v___y_4979_;
goto v___jp_4965_;
}
else
{
v___y_4966_ = v___y_4974_;
v___y_4967_ = v___y_4975_;
v___y_4968_ = v___y_4979_;
v___y_4969_ = v___y_4977_;
v___y_4970_ = v___y_4978_;
v___y_4971_ = v___y_4976_;
goto v___jp_4965_;
}
}
v___jp_4981_:
{
lean_object* v___x_4985_; uint8_t v___x_4986_; lean_object* v___x_4987_; lean_object* v___x_4988_; uint8_t v___x_4989_; 
v___x_4985_ = l_Array_append___redArg(v___y_4983_, v_a_4984_);
lean_dec_ref(v_a_4984_);
v___x_4986_ = lp_leanfran_x2dcpp_Leanfran_Check_axiomStatus(v___x_4985_);
v___x_4987_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_ctorIdx(v___x_4986_);
v___x_4988_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0, &lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___closed__0);
v___x_4989_ = lean_nat_dec_eq(v___x_4987_, v___x_4988_);
lean_dec(v___x_4987_);
if (v___x_4989_ == 0)
{
size_t v_sz_4990_; size_t v___x_4991_; lean_object* v___x_4992_; lean_object* v___x_4993_; lean_object* v___x_4994_; lean_object* v___x_4995_; lean_object* v___x_4996_; lean_object* v___x_4997_; uint8_t v___x_4998_; 
v_sz_4990_ = lean_array_size(v___x_4985_);
v___x_4991_ = ((size_t)0ULL);
v___x_4992_ = l___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Elab_Term_addAutoBoundImplicitsInlayHint_spec__3(v_sz_4990_, v___x_4991_, v___x_4985_);
v___x_4993_ = lean_array_to_list(v___x_4992_);
v___x_4994_ = lp_leanfran_x2dcpp_List_eraseDups___at___00Leanfran_Check_checkDeclaration_spec__0(v___x_4993_);
v___x_4995_ = lean_array_mk(v___x_4994_);
v___x_4996_ = lean_array_get_size(v___x_4995_);
v___x_4997_ = lean_unsigned_to_nat(0u);
v___x_4998_ = lean_nat_dec_eq(v___x_4996_, v___x_4997_);
if (v___x_4998_ == 0)
{
lean_object* v___x_4999_; lean_object* v___x_5000_; uint8_t v___x_5001_; 
v___x_4999_ = lean_unsigned_to_nat(1u);
v___x_5000_ = lean_nat_sub(v___x_4996_, v___x_4999_);
v___x_5001_ = lean_nat_dec_le(v___x_4997_, v___x_5000_);
if (v___x_5001_ == 0)
{
lean_inc(v___x_5000_);
v___y_4974_ = v___x_4986_;
v___y_4975_ = v___y_4982_;
v___y_4976_ = v___x_5000_;
v___y_4977_ = v___x_4996_;
v___y_4978_ = v___x_4995_;
v___y_4979_ = v___x_5000_;
goto v___jp_4973_;
}
else
{
v___y_4974_ = v___x_4986_;
v___y_4975_ = v___y_4982_;
v___y_4976_ = v___x_5000_;
v___y_4977_ = v___x_4996_;
v___y_4978_ = v___x_4995_;
v___y_4979_ = v___x_4997_;
goto v___jp_4973_;
}
}
else
{
v___y_4958_ = v___x_4986_;
v___y_4959_ = v___y_4982_;
v___y_4960_ = v___x_4995_;
goto v___jp_4957_;
}
}
else
{
lean_object* v___x_5002_; lean_object* v___x_5003_; 
lean_dec_ref(v___x_4985_);
lean_dec(v___y_4982_);
lean_dec_ref(v_position_4954_);
lean_dec(v_module_4946_);
v___x_5002_ = lean_box(0);
v___x_5003_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5003_, 0, v___x_5002_);
return v___x_5003_;
}
}
v___jp_5004_:
{
lean_object* v___x_5011_; lean_object* v___x_5012_; lean_object* v___x_5013_; uint8_t v___x_5014_; 
v___x_5011_ = lean_unsigned_to_nat(0u);
v___x_5012_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0));
v___x_5013_ = lean_array_get_size(v_values_4956_);
v___x_5014_ = lean_nat_dec_lt(v___x_5011_, v___x_5013_);
if (v___x_5014_ == 0)
{
lean_dec_ref(v_values_4956_);
v___y_4982_ = v___y_5006_;
v___y_4983_ = v_a_5010_;
v_a_4984_ = v___x_5012_;
goto v___jp_4981_;
}
else
{
size_t v___x_5015_; size_t v___x_5016_; lean_object* v___x_5017_; 
v___x_5015_ = ((size_t)0ULL);
v___x_5016_ = lean_usize_of_nat(v___x_5013_);
v___x_5017_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__1(v_values_4956_, v___x_5015_, v___x_5016_, v___x_5012_, v___y_5009_, v___y_5008_, v___y_5005_, v___y_5007_);
lean_dec_ref(v_values_4956_);
if (lean_obj_tag(v___x_5017_) == 0)
{
lean_object* v_a_5018_; 
v_a_5018_ = lean_ctor_get(v___x_5017_, 0);
lean_inc(v_a_5018_);
lean_dec_ref_known(v___x_5017_, 1);
v___y_4982_ = v___y_5006_;
v___y_4983_ = v_a_5010_;
v_a_4984_ = v_a_5018_;
goto v___jp_4981_;
}
else
{
lean_object* v_a_5019_; lean_object* v___x_5021_; uint8_t v_isShared_5022_; uint8_t v_isSharedCheck_5026_; 
lean_dec_ref(v_a_5010_);
lean_dec(v___y_5006_);
lean_dec_ref(v_position_4954_);
lean_dec(v_module_4946_);
v_a_5019_ = lean_ctor_get(v___x_5017_, 0);
v_isSharedCheck_5026_ = !lean_is_exclusive(v___x_5017_);
if (v_isSharedCheck_5026_ == 0)
{
v___x_5021_ = v___x_5017_;
v_isShared_5022_ = v_isSharedCheck_5026_;
goto v_resetjp_5020_;
}
else
{
lean_inc(v_a_5019_);
lean_dec(v___x_5017_);
v___x_5021_ = lean_box(0);
v_isShared_5022_ = v_isSharedCheck_5026_;
goto v_resetjp_5020_;
}
v_resetjp_5020_:
{
lean_object* v___x_5024_; 
if (v_isShared_5022_ == 0)
{
v___x_5024_ = v___x_5021_;
goto v_reusejp_5023_;
}
else
{
lean_object* v_reuseFailAlloc_5025_; 
v_reuseFailAlloc_5025_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5025_, 0, v_a_5019_);
v___x_5024_ = v_reuseFailAlloc_5025_;
goto v_reusejp_5023_;
}
v_reusejp_5023_:
{
return v___x_5024_;
}
}
}
}
}
v___jp_5027_:
{
lean_object* v___x_5033_; lean_object* v___x_5034_; lean_object* v___x_5035_; uint8_t v___x_5036_; 
v___x_5033_ = lean_unsigned_to_nat(0u);
v___x_5034_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedPolicy_default___closed__0));
v___x_5035_ = lean_array_get_size(v_theorems_4955_);
v___x_5036_ = lean_nat_dec_lt(v___x_5033_, v___x_5035_);
if (v___x_5036_ == 0)
{
lean_dec_ref(v_theorems_4955_);
v___y_5005_ = v___y_5031_;
v___y_5006_ = v___y_5028_;
v___y_5007_ = v___y_5032_;
v___y_5008_ = v___y_5030_;
v___y_5009_ = v___y_5029_;
v_a_5010_ = v___x_5034_;
goto v___jp_5004_;
}
else
{
size_t v___x_5037_; size_t v___x_5038_; lean_object* v___x_5039_; 
v___x_5037_ = ((size_t)0ULL);
v___x_5038_ = lean_usize_of_nat(v___x_5035_);
v___x_5039_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg(v_theorems_4955_, v___x_5037_, v___x_5038_, v___x_5034_, v___y_5032_);
lean_dec_ref(v_theorems_4955_);
if (lean_obj_tag(v___x_5039_) == 0)
{
lean_object* v_a_5040_; 
v_a_5040_ = lean_ctor_get(v___x_5039_, 0);
lean_inc(v_a_5040_);
lean_dec_ref_known(v___x_5039_, 1);
v___y_5005_ = v___y_5031_;
v___y_5006_ = v___y_5028_;
v___y_5007_ = v___y_5032_;
v___y_5008_ = v___y_5030_;
v___y_5009_ = v___y_5029_;
v_a_5010_ = v_a_5040_;
goto v___jp_5004_;
}
else
{
lean_object* v_a_5041_; lean_object* v___x_5043_; uint8_t v_isShared_5044_; uint8_t v_isSharedCheck_5048_; 
lean_dec(v___y_5028_);
lean_dec_ref(v_values_4956_);
lean_dec_ref(v_position_4954_);
lean_dec(v_module_4946_);
v_a_5041_ = lean_ctor_get(v___x_5039_, 0);
v_isSharedCheck_5048_ = !lean_is_exclusive(v___x_5039_);
if (v_isSharedCheck_5048_ == 0)
{
v___x_5043_ = v___x_5039_;
v_isShared_5044_ = v_isSharedCheck_5048_;
goto v_resetjp_5042_;
}
else
{
lean_inc(v_a_5041_);
lean_dec(v___x_5039_);
v___x_5043_ = lean_box(0);
v_isShared_5044_ = v_isSharedCheck_5048_;
goto v_resetjp_5042_;
}
v_resetjp_5042_:
{
lean_object* v___x_5046_; 
if (v_isShared_5044_ == 0)
{
v___x_5046_ = v___x_5043_;
goto v_reusejp_5045_;
}
else
{
lean_object* v_reuseFailAlloc_5047_; 
v_reuseFailAlloc_5047_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5047_, 0, v_a_5041_);
v___x_5046_ = v_reuseFailAlloc_5047_;
goto v_reusejp_5045_;
}
v_reusejp_5045_:
{
return v___x_5046_;
}
}
}
}
}
v___jp_5049_:
{
lean_object* v_policy_5051_; uint8_t v_replay_5052_; lean_object* v___x_5053_; lean_object* v_name_5054_; 
v_policy_5051_ = lean_ctor_get(v_judge_4945_, 0);
v_replay_5052_ = lean_ctor_get_uint8(v_policy_5051_, sizeof(void*)*4);
v___x_5053_ = lean_box(0);
v_name_5054_ = l_Lean_Name_replacePrefix(v___y_5050_, v_module_4946_, v___x_5053_);
if (v_replay_5052_ == 0)
{
lean_dec_ref(v_d_4947_);
v___y_5028_ = v_name_5054_;
v___y_5029_ = v_a_4948_;
v___y_5030_ = v_a_4949_;
v___y_5031_ = v_a_4950_;
v___y_5032_ = v_a_4951_;
goto v___jp_5027_;
}
else
{
lean_object* v___x_5055_; size_t v_sz_5056_; size_t v___x_5057_; lean_object* v___x_5058_; 
v___x_5055_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg___closed__0));
v_sz_5056_ = lean_array_size(v_theorems_4955_);
v___x_5057_ = ((size_t)0ULL);
lean_inc(v_name_5054_);
lean_inc(v_module_4946_);
v___x_5058_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg(v_judge_4945_, v_d_4947_, v_module_4946_, v_name_5054_, v_theorems_4955_, v_sz_5056_, v___x_5057_, v___x_5055_, v_a_4950_, v_a_4951_);
lean_dec_ref(v_d_4947_);
if (lean_obj_tag(v___x_5058_) == 0)
{
lean_object* v_a_5059_; lean_object* v___x_5061_; uint8_t v_isShared_5062_; uint8_t v_isSharedCheck_5068_; 
v_a_5059_ = lean_ctor_get(v___x_5058_, 0);
v_isSharedCheck_5068_ = !lean_is_exclusive(v___x_5058_);
if (v_isSharedCheck_5068_ == 0)
{
v___x_5061_ = v___x_5058_;
v_isShared_5062_ = v_isSharedCheck_5068_;
goto v_resetjp_5060_;
}
else
{
lean_inc(v_a_5059_);
lean_dec(v___x_5058_);
v___x_5061_ = lean_box(0);
v_isShared_5062_ = v_isSharedCheck_5068_;
goto v_resetjp_5060_;
}
v_resetjp_5060_:
{
lean_object* v_fst_5063_; 
v_fst_5063_ = lean_ctor_get(v_a_5059_, 0);
lean_inc(v_fst_5063_);
lean_dec(v_a_5059_);
if (lean_obj_tag(v_fst_5063_) == 0)
{
lean_del_object(v___x_5061_);
v___y_5028_ = v_name_5054_;
v___y_5029_ = v_a_4948_;
v___y_5030_ = v_a_4949_;
v___y_5031_ = v_a_4950_;
v___y_5032_ = v_a_4951_;
goto v___jp_5027_;
}
else
{
lean_object* v_val_5064_; lean_object* v___x_5066_; 
lean_dec(v_name_5054_);
lean_dec_ref(v_values_4956_);
lean_dec_ref(v_theorems_4955_);
lean_dec_ref(v_position_4954_);
lean_dec(v_module_4946_);
v_val_5064_ = lean_ctor_get(v_fst_5063_, 0);
lean_inc(v_val_5064_);
lean_dec_ref_known(v_fst_5063_, 1);
if (v_isShared_5062_ == 0)
{
lean_ctor_set(v___x_5061_, 0, v_val_5064_);
v___x_5066_ = v___x_5061_;
goto v_reusejp_5065_;
}
else
{
lean_object* v_reuseFailAlloc_5067_; 
v_reuseFailAlloc_5067_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5067_, 0, v_val_5064_);
v___x_5066_ = v_reuseFailAlloc_5067_;
goto v_reusejp_5065_;
}
v_reusejp_5065_:
{
return v___x_5066_;
}
}
}
}
else
{
lean_object* v_a_5069_; lean_object* v___x_5071_; uint8_t v_isShared_5072_; uint8_t v_isSharedCheck_5076_; 
lean_dec(v_name_5054_);
lean_dec_ref(v_values_4956_);
lean_dec_ref(v_theorems_4955_);
lean_dec_ref(v_position_4954_);
lean_dec(v_module_4946_);
v_a_5069_ = lean_ctor_get(v___x_5058_, 0);
v_isSharedCheck_5076_ = !lean_is_exclusive(v___x_5058_);
if (v_isSharedCheck_5076_ == 0)
{
v___x_5071_ = v___x_5058_;
v_isShared_5072_ = v_isSharedCheck_5076_;
goto v_resetjp_5070_;
}
else
{
lean_inc(v_a_5069_);
lean_dec(v___x_5058_);
v___x_5071_ = lean_box(0);
v_isShared_5072_ = v_isSharedCheck_5076_;
goto v_resetjp_5070_;
}
v_resetjp_5070_:
{
lean_object* v___x_5074_; 
if (v_isShared_5072_ == 0)
{
v___x_5074_ = v___x_5071_;
goto v_reusejp_5073_;
}
else
{
lean_object* v_reuseFailAlloc_5075_; 
v_reuseFailAlloc_5075_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5075_, 0, v_a_5069_);
v___x_5074_ = v_reuseFailAlloc_5075_;
goto v_reusejp_5073_;
}
v_reusejp_5073_:
{
return v___x_5074_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration___boxed(lean_object* v_judge_5079_, lean_object* v_module_5080_, lean_object* v_d_5081_, lean_object* v_a_5082_, lean_object* v_a_5083_, lean_object* v_a_5084_, lean_object* v_a_5085_, lean_object* v_a_5086_){
_start:
{
lean_object* v_res_5087_; 
v_res_5087_ = lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration(v_judge_5079_, v_module_5080_, v_d_5081_, v_a_5082_, v_a_5083_, v_a_5084_, v_a_5085_);
lean_dec(v_a_5085_);
lean_dec_ref(v_a_5084_);
lean_dec(v_a_5083_);
lean_dec_ref(v_a_5082_);
lean_dec_ref(v_judge_5079_);
return v_res_5087_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2(lean_object* v_as_5088_, size_t v_i_5089_, size_t v_stop_5090_, lean_object* v_b_5091_, lean_object* v___y_5092_, lean_object* v___y_5093_, lean_object* v___y_5094_, lean_object* v___y_5095_){
_start:
{
lean_object* v___x_5097_; 
v___x_5097_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___redArg(v_as_5088_, v_i_5089_, v_stop_5090_, v_b_5091_, v___y_5095_);
return v___x_5097_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2___boxed(lean_object* v_as_5098_, lean_object* v_i_5099_, lean_object* v_stop_5100_, lean_object* v_b_5101_, lean_object* v___y_5102_, lean_object* v___y_5103_, lean_object* v___y_5104_, lean_object* v___y_5105_, lean_object* v___y_5106_){
_start:
{
size_t v_i_boxed_5107_; size_t v_stop_boxed_5108_; lean_object* v_res_5109_; 
v_i_boxed_5107_ = lean_unbox_usize(v_i_5099_);
lean_dec(v_i_5099_);
v_stop_boxed_5108_ = lean_unbox_usize(v_stop_5100_);
lean_dec(v_stop_5100_);
v_res_5109_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Check_checkDeclaration_spec__2(v_as_5098_, v_i_boxed_5107_, v_stop_boxed_5108_, v_b_5101_, v___y_5102_, v___y_5103_, v___y_5104_, v___y_5105_);
lean_dec(v___y_5105_);
lean_dec_ref(v___y_5104_);
lean_dec(v___y_5103_);
lean_dec_ref(v___y_5102_);
lean_dec_ref(v_as_5098_);
return v_res_5109_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3(lean_object* v_judge_5110_, lean_object* v_d_5111_, lean_object* v_module_5112_, lean_object* v_name_5113_, lean_object* v_as_5114_, size_t v_sz_5115_, size_t v_i_5116_, lean_object* v_b_5117_, lean_object* v___y_5118_, lean_object* v___y_5119_, lean_object* v___y_5120_, lean_object* v___y_5121_){
_start:
{
lean_object* v___x_5123_; 
v___x_5123_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___redArg(v_judge_5110_, v_d_5111_, v_module_5112_, v_name_5113_, v_as_5114_, v_sz_5115_, v_i_5116_, v_b_5117_, v___y_5120_, v___y_5121_);
return v___x_5123_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3___boxed(lean_object* v_judge_5124_, lean_object* v_d_5125_, lean_object* v_module_5126_, lean_object* v_name_5127_, lean_object* v_as_5128_, lean_object* v_sz_5129_, lean_object* v_i_5130_, lean_object* v_b_5131_, lean_object* v___y_5132_, lean_object* v___y_5133_, lean_object* v___y_5134_, lean_object* v___y_5135_, lean_object* v___y_5136_){
_start:
{
size_t v_sz_boxed_5137_; size_t v_i_boxed_5138_; lean_object* v_res_5139_; 
v_sz_boxed_5137_ = lean_unbox_usize(v_sz_5129_);
lean_dec(v_sz_5129_);
v_i_boxed_5138_ = lean_unbox_usize(v_i_5130_);
lean_dec(v_i_5130_);
v_res_5139_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_checkDeclaration_spec__3(v_judge_5124_, v_d_5125_, v_module_5126_, v_name_5127_, v_as_5128_, v_sz_boxed_5137_, v_i_boxed_5138_, v_b_5131_, v___y_5132_, v___y_5133_, v___y_5134_, v___y_5135_);
lean_dec(v___y_5135_);
lean_dec_ref(v___y_5134_);
lean_dec(v___y_5133_);
lean_dec_ref(v___y_5132_);
lean_dec_ref(v_as_5128_);
lean_dec_ref(v_d_5125_);
lean_dec_ref(v_judge_5124_);
return v_res_5139_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0(lean_object* v_judge_5140_, lean_object* v_module_5141_, lean_object* v_as_5142_, size_t v_i_5143_, size_t v_stop_5144_, lean_object* v_b_5145_, lean_object* v___y_5146_, lean_object* v___y_5147_, lean_object* v___y_5148_, lean_object* v___y_5149_){
_start:
{
lean_object* v_a_5152_; uint8_t v___x_5156_; 
v___x_5156_ = lean_usize_dec_eq(v_i_5143_, v_stop_5144_);
if (v___x_5156_ == 0)
{
lean_object* v___x_5157_; lean_object* v___x_5158_; 
v___x_5157_ = lean_array_uget_borrowed(v_as_5142_, v_i_5143_);
lean_inc(v___x_5157_);
lean_inc(v_module_5141_);
v___x_5158_ = lp_leanfran_x2dcpp_Leanfran_Check_checkDeclaration(v_judge_5140_, v_module_5141_, v___x_5157_, v___y_5146_, v___y_5147_, v___y_5148_, v___y_5149_);
if (lean_obj_tag(v___x_5158_) == 0)
{
lean_object* v_a_5159_; 
v_a_5159_ = lean_ctor_get(v___x_5158_, 0);
lean_inc(v_a_5159_);
lean_dec_ref_known(v___x_5158_, 1);
if (lean_obj_tag(v_a_5159_) == 0)
{
v_a_5152_ = v_b_5145_;
goto v___jp_5151_;
}
else
{
lean_object* v_val_5160_; lean_object* v___x_5161_; 
v_val_5160_ = lean_ctor_get(v_a_5159_, 0);
lean_inc(v_val_5160_);
lean_dec_ref_known(v_a_5159_, 1);
v___x_5161_ = lean_array_push(v_b_5145_, v_val_5160_);
v_a_5152_ = v___x_5161_;
goto v___jp_5151_;
}
}
else
{
lean_object* v_a_5162_; lean_object* v___x_5164_; uint8_t v_isShared_5165_; uint8_t v_isSharedCheck_5169_; 
lean_dec_ref(v_b_5145_);
lean_dec(v_module_5141_);
v_a_5162_ = lean_ctor_get(v___x_5158_, 0);
v_isSharedCheck_5169_ = !lean_is_exclusive(v___x_5158_);
if (v_isSharedCheck_5169_ == 0)
{
v___x_5164_ = v___x_5158_;
v_isShared_5165_ = v_isSharedCheck_5169_;
goto v_resetjp_5163_;
}
else
{
lean_inc(v_a_5162_);
lean_dec(v___x_5158_);
v___x_5164_ = lean_box(0);
v_isShared_5165_ = v_isSharedCheck_5169_;
goto v_resetjp_5163_;
}
v_resetjp_5163_:
{
lean_object* v___x_5167_; 
if (v_isShared_5165_ == 0)
{
v___x_5167_ = v___x_5164_;
goto v_reusejp_5166_;
}
else
{
lean_object* v_reuseFailAlloc_5168_; 
v_reuseFailAlloc_5168_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5168_, 0, v_a_5162_);
v___x_5167_ = v_reuseFailAlloc_5168_;
goto v_reusejp_5166_;
}
v_reusejp_5166_:
{
return v___x_5167_;
}
}
}
}
else
{
lean_object* v___x_5170_; 
lean_dec(v_module_5141_);
v___x_5170_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5170_, 0, v_b_5145_);
return v___x_5170_;
}
v___jp_5151_:
{
size_t v___x_5153_; size_t v___x_5154_; 
v___x_5153_ = ((size_t)1ULL);
v___x_5154_ = lean_usize_add(v_i_5143_, v___x_5153_);
v_i_5143_ = v___x_5154_;
v_b_5145_ = v_a_5152_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0___boxed(lean_object* v_judge_5171_, lean_object* v_module_5172_, lean_object* v_as_5173_, lean_object* v_i_5174_, lean_object* v_stop_5175_, lean_object* v_b_5176_, lean_object* v___y_5177_, lean_object* v___y_5178_, lean_object* v___y_5179_, lean_object* v___y_5180_, lean_object* v___y_5181_){
_start:
{
size_t v_i_boxed_5182_; size_t v_stop_boxed_5183_; lean_object* v_res_5184_; 
v_i_boxed_5182_ = lean_unbox_usize(v_i_5174_);
lean_dec(v_i_5174_);
v_stop_boxed_5183_ = lean_unbox_usize(v_stop_5175_);
lean_dec(v_stop_5175_);
v_res_5184_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0(v_judge_5171_, v_module_5172_, v_as_5173_, v_i_boxed_5182_, v_stop_boxed_5183_, v_b_5176_, v___y_5177_, v___y_5178_, v___y_5179_, v___y_5180_);
lean_dec(v___y_5180_);
lean_dec_ref(v___y_5179_);
lean_dec(v___y_5178_);
lean_dec_ref(v___y_5177_);
lean_dec_ref(v_as_5173_);
lean_dec_ref(v_judge_5171_);
return v_res_5184_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0(lean_object* v_judge_5187_, lean_object* v_module_5188_, lean_object* v_as_5189_, lean_object* v_start_5190_, lean_object* v_stop_5191_, lean_object* v___y_5192_, lean_object* v___y_5193_, lean_object* v___y_5194_, lean_object* v___y_5195_){
_start:
{
lean_object* v___x_5197_; uint8_t v___x_5198_; 
v___x_5197_ = ((lean_object*)(lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___closed__0));
v___x_5198_ = lean_nat_dec_lt(v_start_5190_, v_stop_5191_);
if (v___x_5198_ == 0)
{
lean_object* v___x_5199_; 
lean_dec(v_module_5188_);
v___x_5199_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5199_, 0, v___x_5197_);
return v___x_5199_;
}
else
{
lean_object* v___x_5200_; uint8_t v___x_5201_; 
v___x_5200_ = lean_array_get_size(v_as_5189_);
v___x_5201_ = lean_nat_dec_le(v_stop_5191_, v___x_5200_);
if (v___x_5201_ == 0)
{
uint8_t v___x_5202_; 
v___x_5202_ = lean_nat_dec_lt(v_start_5190_, v___x_5200_);
if (v___x_5202_ == 0)
{
lean_object* v___x_5203_; 
lean_dec(v_module_5188_);
v___x_5203_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5203_, 0, v___x_5197_);
return v___x_5203_;
}
else
{
size_t v___x_5204_; size_t v___x_5205_; lean_object* v___x_5206_; 
v___x_5204_ = lean_usize_of_nat(v_start_5190_);
v___x_5205_ = lean_usize_of_nat(v___x_5200_);
v___x_5206_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0(v_judge_5187_, v_module_5188_, v_as_5189_, v___x_5204_, v___x_5205_, v___x_5197_, v___y_5192_, v___y_5193_, v___y_5194_, v___y_5195_);
return v___x_5206_;
}
}
else
{
size_t v___x_5207_; size_t v___x_5208_; lean_object* v___x_5209_; 
v___x_5207_ = lean_usize_of_nat(v_start_5190_);
v___x_5208_ = lean_usize_of_nat(v_stop_5191_);
v___x_5209_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0_spec__0(v_judge_5187_, v_module_5188_, v_as_5189_, v___x_5207_, v___x_5208_, v___x_5197_, v___y_5192_, v___y_5193_, v___y_5194_, v___y_5195_);
return v___x_5209_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0___boxed(lean_object* v_judge_5210_, lean_object* v_module_5211_, lean_object* v_as_5212_, lean_object* v_start_5213_, lean_object* v_stop_5214_, lean_object* v___y_5215_, lean_object* v___y_5216_, lean_object* v___y_5217_, lean_object* v___y_5218_, lean_object* v___y_5219_){
_start:
{
lean_object* v_res_5220_; 
v_res_5220_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0(v_judge_5210_, v_module_5211_, v_as_5212_, v_start_5213_, v_stop_5214_, v___y_5215_, v___y_5216_, v___y_5217_, v___y_5218_);
lean_dec(v___y_5218_);
lean_dec_ref(v___y_5217_);
lean_dec(v___y_5216_);
lean_dec_ref(v___y_5215_);
lean_dec(v_stop_5214_);
lean_dec(v_start_5213_);
lean_dec_ref(v_as_5212_);
lean_dec_ref(v_judge_5210_);
return v_res_5220_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems(lean_object* v_judge_5221_, lean_object* v_module_5222_, lean_object* v_a_5223_, lean_object* v_a_5224_, lean_object* v_a_5225_, lean_object* v_a_5226_){
_start:
{
lean_object* v___x_5228_; 
v___x_5228_ = lp_leanfran_x2dcpp_Leanfran_Check_declarations(v_module_5222_, v_a_5223_, v_a_5224_, v_a_5225_, v_a_5226_);
if (lean_obj_tag(v___x_5228_) == 0)
{
lean_object* v_a_5229_; lean_object* v___x_5230_; lean_object* v___x_5231_; lean_object* v___x_5232_; 
v_a_5229_ = lean_ctor_get(v___x_5228_, 0);
lean_inc(v_a_5229_);
lean_dec_ref_known(v___x_5228_, 1);
v___x_5230_ = lean_unsigned_to_nat(0u);
v___x_5231_ = lean_array_get_size(v_a_5229_);
v___x_5232_ = lp_leanfran_x2dcpp_Array_filterMapM___at___00Leanfran_Check_unprovedTheorems_spec__0(v_judge_5221_, v_module_5222_, v_a_5229_, v___x_5230_, v___x_5231_, v_a_5223_, v_a_5224_, v_a_5225_, v_a_5226_);
lean_dec(v_a_5229_);
return v___x_5232_;
}
else
{
lean_object* v_a_5233_; lean_object* v___x_5235_; uint8_t v_isShared_5236_; uint8_t v_isSharedCheck_5240_; 
lean_dec(v_module_5222_);
v_a_5233_ = lean_ctor_get(v___x_5228_, 0);
v_isSharedCheck_5240_ = !lean_is_exclusive(v___x_5228_);
if (v_isSharedCheck_5240_ == 0)
{
v___x_5235_ = v___x_5228_;
v_isShared_5236_ = v_isSharedCheck_5240_;
goto v_resetjp_5234_;
}
else
{
lean_inc(v_a_5233_);
lean_dec(v___x_5228_);
v___x_5235_ = lean_box(0);
v_isShared_5236_ = v_isSharedCheck_5240_;
goto v_resetjp_5234_;
}
v_resetjp_5234_:
{
lean_object* v___x_5238_; 
if (v_isShared_5236_ == 0)
{
v___x_5238_ = v___x_5235_;
goto v_reusejp_5237_;
}
else
{
lean_object* v_reuseFailAlloc_5239_; 
v_reuseFailAlloc_5239_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5239_, 0, v_a_5233_);
v___x_5238_ = v_reuseFailAlloc_5239_;
goto v_reusejp_5237_;
}
v_reusejp_5237_:
{
return v___x_5238_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems___boxed(lean_object* v_judge_5241_, lean_object* v_module_5242_, lean_object* v_a_5243_, lean_object* v_a_5244_, lean_object* v_a_5245_, lean_object* v_a_5246_, lean_object* v_a_5247_){
_start:
{
lean_object* v_res_5248_; 
v_res_5248_ = lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems(v_judge_5241_, v_module_5242_, v_a_5243_, v_a_5244_, v_a_5245_, v_a_5246_);
lean_dec(v_a_5246_);
lean_dec_ref(v_a_5245_);
lean_dec(v_a_5244_);
lean_dec_ref(v_a_5243_);
lean_dec_ref(v_judge_5241_);
return v_res_5248_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0(lean_object* v_a_5249_, lean_object* v_as_5250_, size_t v_i_5251_, size_t v_stop_5252_, lean_object* v_b_5253_, lean_object* v___y_5254_, lean_object* v___y_5255_, lean_object* v___y_5256_, lean_object* v___y_5257_){
_start:
{
lean_object* v_a_5260_; uint8_t v___x_5264_; 
v___x_5264_ = lean_usize_dec_eq(v_i_5251_, v_stop_5252_);
if (v___x_5264_ == 0)
{
lean_object* v___x_5265_; lean_object* v___x_5266_; 
v___x_5265_ = lean_array_uget_borrowed(v_as_5250_, v_i_5251_);
lean_inc(v___x_5265_);
v___x_5266_ = lp_leanfran_x2dcpp_Leanfran_Check_unprovedTheorems(v_a_5249_, v___x_5265_, v___y_5254_, v___y_5255_, v___y_5256_, v___y_5257_);
if (lean_obj_tag(v___x_5266_) == 0)
{
lean_object* v_a_5267_; lean_object* v___x_5268_; 
v_a_5267_ = lean_ctor_get(v___x_5266_, 0);
lean_inc(v_a_5267_);
lean_dec_ref_known(v___x_5266_, 1);
v___x_5268_ = l_Array_append___redArg(v_b_5253_, v_a_5267_);
lean_dec(v_a_5267_);
v_a_5260_ = v___x_5268_;
goto v___jp_5259_;
}
else
{
lean_dec_ref(v_b_5253_);
if (lean_obj_tag(v___x_5266_) == 0)
{
lean_object* v_a_5269_; 
v_a_5269_ = lean_ctor_get(v___x_5266_, 0);
lean_inc(v_a_5269_);
lean_dec_ref_known(v___x_5266_, 1);
v_a_5260_ = v_a_5269_;
goto v___jp_5259_;
}
else
{
return v___x_5266_;
}
}
}
else
{
lean_object* v___x_5270_; 
v___x_5270_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5270_, 0, v_b_5253_);
return v___x_5270_;
}
v___jp_5259_:
{
size_t v___x_5261_; size_t v___x_5262_; 
v___x_5261_ = ((size_t)1ULL);
v___x_5262_ = lean_usize_add(v_i_5251_, v___x_5261_);
v_i_5251_ = v___x_5262_;
v_b_5253_ = v_a_5260_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0___boxed(lean_object* v_a_5271_, lean_object* v_as_5272_, lean_object* v_i_5273_, lean_object* v_stop_5274_, lean_object* v_b_5275_, lean_object* v___y_5276_, lean_object* v___y_5277_, lean_object* v___y_5278_, lean_object* v___y_5279_, lean_object* v___y_5280_){
_start:
{
size_t v_i_boxed_5281_; size_t v_stop_boxed_5282_; lean_object* v_res_5283_; 
v_i_boxed_5281_ = lean_unbox_usize(v_i_5273_);
lean_dec(v_i_5273_);
v_stop_boxed_5282_ = lean_unbox_usize(v_stop_5274_);
lean_dec(v_stop_5274_);
v_res_5283_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0(v_a_5271_, v_as_5272_, v_i_boxed_5281_, v_stop_boxed_5282_, v_b_5275_, v___y_5276_, v___y_5277_, v___y_5278_, v___y_5279_);
lean_dec(v___y_5279_);
lean_dec_ref(v___y_5278_);
lean_dec(v___y_5277_);
lean_dec_ref(v___y_5276_);
lean_dec_ref(v_as_5272_);
lean_dec_ref(v_a_5271_);
return v_res_5283_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(lean_object* v_policy_5286_, lean_object* v_sysroot_5287_, lean_object* v_env_5288_, lean_object* v_modules_5289_){
_start:
{
lean_object* v_a_5292_; lean_object* v___x_5295_; lean_object* v___x_5296_; 
v___x_5295_ = lean_box(1);
v___x_5296_ = lp_leanfran_x2dcpp_Leanfran_Check_Judge_new(v_policy_5286_, v_sysroot_5287_, v_env_5288_, v___x_5295_);
if (lean_obj_tag(v___x_5296_) == 0)
{
lean_object* v_a_5297_; lean_object* v___x_5299_; uint8_t v_isShared_5300_; uint8_t v_isSharedCheck_5394_; 
v_a_5297_ = lean_ctor_get(v___x_5296_, 0);
v_isSharedCheck_5394_ = !lean_is_exclusive(v___x_5296_);
if (v_isSharedCheck_5394_ == 0)
{
v___x_5299_ = v___x_5296_;
v_isShared_5300_ = v_isSharedCheck_5394_;
goto v_resetjp_5298_;
}
else
{
lean_inc(v_a_5297_);
lean_dec(v___x_5296_);
v___x_5299_ = lean_box(0);
v_isShared_5300_ = v_isSharedCheck_5394_;
goto v_resetjp_5298_;
}
v_resetjp_5298_:
{
lean_object* v___x_5301_; lean_object* v___x_5302_; lean_object* v___x_5303_; lean_object* v___x_5304_; lean_object* v___x_5305_; lean_object* v___x_5306_; lean_object* v___x_5307_; lean_object* v___x_5308_; lean_object* v___x_5309_; uint8_t v___x_5310_; lean_object* v___x_5311_; lean_object* v___x_5312_; lean_object* v___x_5313_; lean_object* v___x_5314_; lean_object* v___x_5315_; lean_object* v___x_5316_; lean_object* v___x_5317_; lean_object* v___x_5318_; lean_object* v___x_5319_; lean_object* v___x_5320_; lean_object* v___x_5321_; lean_object* v___x_5322_; lean_object* v___x_5323_; lean_object* v___y_5325_; lean_object* v_a_5326_; lean_object* v___x_5332_; lean_object* v___x_5333_; uint8_t v___x_5334_; lean_object* v___y_5336_; lean_object* v___x_5370_; uint8_t v___y_5372_; lean_object* v_env_5392_; uint8_t v___x_5393_; 
v___x_5301_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__0));
v___x_5302_ = l_Lean_instInhabitedFileMap_default;
v___x_5303_ = l_Lean_Options_empty;
v___x_5304_ = lean_box(0);
v___x_5305_ = lean_box(0);
v___x_5306_ = lean_unsigned_to_nat(0u);
v___x_5307_ = lean_unsigned_to_nat(1u);
v___x_5308_ = lean_box(0);
v___x_5309_ = lean_box(0);
v___x_5310_ = 0;
v___x_5311_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__9));
v___x_5312_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__10);
v___x_5313_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__14);
v___x_5314_ = lean_unsigned_to_nat(2u);
v___x_5315_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__17));
v___x_5316_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__18));
v___x_5317_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__19);
v___x_5318_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__20);
v___x_5319_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__21);
v___x_5320_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__22);
v___x_5321_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v___x_5321_, 0, v_env_5288_);
lean_ctor_set(v___x_5321_, 1, v___x_5314_);
lean_ctor_set(v___x_5321_, 2, v___x_5315_);
lean_ctor_set(v___x_5321_, 3, v___x_5316_);
lean_ctor_set(v___x_5321_, 4, v___x_5317_);
lean_ctor_set(v___x_5321_, 5, v___x_5318_);
lean_ctor_set(v___x_5321_, 6, v___x_5319_);
lean_ctor_set(v___x_5321_, 7, v___x_5320_);
lean_ctor_set(v___x_5321_, 8, v___x_5311_);
v___x_5322_ = lean_io_get_num_heartbeats();
v___x_5323_ = lean_st_mk_ref(v___x_5321_);
v___x_5332_ = l_Lean_inheritedTraceOptions;
v___x_5333_ = lean_st_ref_get(v___x_5332_);
v___x_5334_ = lean_uint8_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__23);
v___x_5370_ = lean_st_ref_get(v___x_5323_);
v_env_5392_ = lean_ctor_get(v___x_5370_, 0);
lean_inc_ref(v_env_5392_);
lean_dec(v___x_5370_);
v___x_5393_ = l_Lean_Kernel_isDiagnosticsEnabled(v_env_5392_);
lean_dec_ref(v_env_5392_);
if (v___x_5334_ == 0)
{
if (v___x_5393_ == 0)
{
lean_inc(v___x_5323_);
v___y_5336_ = v___x_5323_;
goto v___jp_5335_;
}
else
{
v___y_5372_ = v___x_5334_;
goto v___jp_5371_;
}
}
else
{
v___y_5372_ = v___x_5393_;
goto v___jp_5371_;
}
v___jp_5324_:
{
lean_object* v___x_5327_; lean_object* v___x_5328_; lean_object* v___x_5330_; 
v___x_5327_ = lean_st_ref_get(v___y_5325_);
lean_dec(v___y_5325_);
lean_dec(v___x_5327_);
v___x_5328_ = lean_st_ref_get(v___x_5323_);
lean_dec(v___x_5323_);
lean_dec(v___x_5328_);
if (v_isShared_5300_ == 0)
{
lean_ctor_set(v___x_5299_, 0, v_a_5326_);
v___x_5330_ = v___x_5299_;
goto v_reusejp_5329_;
}
else
{
lean_object* v_reuseFailAlloc_5331_; 
v_reuseFailAlloc_5331_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5331_, 0, v_a_5326_);
v___x_5330_ = v_reuseFailAlloc_5331_;
goto v_reusejp_5329_;
}
v_reusejp_5329_:
{
return v___x_5330_;
}
}
v___jp_5335_:
{
lean_object* v___x_5337_; lean_object* v___x_5338_; lean_object* v___x_5339_; lean_object* v___x_5340_; lean_object* v___x_5341_; lean_object* v___x_5342_; uint8_t v___x_5343_; 
v___x_5337_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24, &lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24_once, _init_lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__24);
v___x_5338_ = lean_alloc_ctor(0, 12, 0);
lean_ctor_set(v___x_5338_, 0, v___x_5301_);
lean_ctor_set(v___x_5338_, 1, v___x_5302_);
lean_ctor_set(v___x_5338_, 2, v___x_5303_);
lean_ctor_set(v___x_5338_, 3, v___x_5337_);
lean_ctor_set(v___x_5338_, 4, v___x_5304_);
lean_ctor_set(v___x_5338_, 5, v___x_5305_);
lean_ctor_set(v___x_5338_, 6, v___x_5322_);
lean_ctor_set(v___x_5338_, 7, v___x_5306_);
lean_ctor_set(v___x_5338_, 8, v___x_5304_);
lean_ctor_set(v___x_5338_, 9, v___x_5307_);
lean_ctor_set(v___x_5338_, 10, v___x_5308_);
lean_ctor_set(v___x_5338_, 11, v___x_5333_);
v___x_5339_ = lean_alloc_ctor(0, 3, 2);
lean_ctor_set(v___x_5339_, 0, v___x_5338_);
lean_ctor_set(v___x_5339_, 1, v___x_5306_);
lean_ctor_set(v___x_5339_, 2, v___x_5309_);
lean_ctor_set_uint8(v___x_5339_, sizeof(void*)*3, v___x_5334_);
lean_ctor_set_uint8(v___x_5339_, sizeof(void*)*3 + 1, v___x_5310_);
v___x_5340_ = lean_st_mk_ref(v___x_5313_);
v___x_5341_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___closed__0));
v___x_5342_ = lean_array_get_size(v_modules_5289_);
v___x_5343_ = lean_nat_dec_lt(v___x_5306_, v___x_5342_);
if (v___x_5343_ == 0)
{
lean_dec_ref_known(v___x_5339_, 3);
lean_dec(v___y_5336_);
lean_dec(v_a_5297_);
v___y_5325_ = v___x_5340_;
v_a_5326_ = v___x_5341_;
goto v___jp_5324_;
}
else
{
size_t v___x_5344_; size_t v___x_5345_; lean_object* v___x_5346_; 
v___x_5344_ = ((size_t)0ULL);
v___x_5345_ = lean_usize_of_nat(v___x_5342_);
v___x_5346_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00__private_Leanfran_Check_0__Leanfran_Check_judgeModules_spec__0(v_a_5297_, v_modules_5289_, v___x_5344_, v___x_5345_, v___x_5341_, v___x_5312_, v___x_5340_, v___x_5339_, v___y_5336_);
lean_dec(v___y_5336_);
lean_dec_ref_known(v___x_5339_, 3);
lean_dec(v_a_5297_);
if (lean_obj_tag(v___x_5346_) == 0)
{
lean_object* v_a_5347_; 
v_a_5347_ = lean_ctor_get(v___x_5346_, 0);
lean_inc(v_a_5347_);
lean_dec_ref_known(v___x_5346_, 1);
v___y_5325_ = v___x_5340_;
v_a_5326_ = v_a_5347_;
goto v___jp_5324_;
}
else
{
lean_object* v_a_5348_; lean_object* v___x_5350_; uint8_t v_isShared_5351_; uint8_t v_isSharedCheck_5369_; 
lean_dec(v___x_5340_);
lean_dec(v___x_5323_);
lean_del_object(v___x_5299_);
v_a_5348_ = lean_ctor_get(v___x_5346_, 0);
v_isSharedCheck_5369_ = !lean_is_exclusive(v___x_5346_);
if (v_isSharedCheck_5369_ == 0)
{
v___x_5350_ = v___x_5346_;
v_isShared_5351_ = v_isSharedCheck_5369_;
goto v_resetjp_5349_;
}
else
{
lean_inc(v_a_5348_);
lean_dec(v___x_5346_);
v___x_5350_ = lean_box(0);
v_isShared_5351_ = v_isSharedCheck_5369_;
goto v_resetjp_5349_;
}
v_resetjp_5349_:
{
if (lean_obj_tag(v_a_5348_) == 0)
{
lean_object* v_msg_5352_; lean_object* v___x_5353_; lean_object* v___x_5354_; lean_object* v___x_5356_; 
v_msg_5352_ = lean_ctor_get(v_a_5348_, 1);
lean_inc_ref(v_msg_5352_);
lean_dec_ref_known(v_a_5348_, 2);
v___x_5353_ = l_Lean_MessageData_toString(v_msg_5352_);
v___x_5354_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_5354_, 0, v___x_5353_);
if (v_isShared_5351_ == 0)
{
lean_ctor_set(v___x_5350_, 0, v___x_5354_);
v___x_5356_ = v___x_5350_;
goto v_reusejp_5355_;
}
else
{
lean_object* v_reuseFailAlloc_5357_; 
v_reuseFailAlloc_5357_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5357_, 0, v___x_5354_);
v___x_5356_ = v_reuseFailAlloc_5357_;
goto v_reusejp_5355_;
}
v_reusejp_5355_:
{
return v___x_5356_;
}
}
else
{
lean_object* v_id_5358_; lean_object* v___x_5359_; 
lean_del_object(v___x_5350_);
v_id_5358_ = lean_ctor_get(v_a_5348_, 0);
lean_inc(v_id_5358_);
lean_dec_ref_known(v_a_5348_, 2);
v___x_5359_ = l_Lean_InternalExceptionId_getName(v_id_5358_);
if (lean_obj_tag(v___x_5359_) == 0)
{
lean_object* v_a_5360_; lean_object* v___x_5361_; lean_object* v___x_5362_; lean_object* v___x_5363_; 
lean_dec(v_id_5358_);
v_a_5360_ = lean_ctor_get(v___x_5359_, 0);
lean_inc(v_a_5360_);
lean_dec_ref_known(v___x_5359_, 1);
v___x_5361_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__25));
v___x_5362_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_a_5360_, v___x_5343_);
v___x_5363_ = lean_string_append(v___x_5361_, v___x_5362_);
lean_dec_ref(v___x_5362_);
v_a_5292_ = v___x_5363_;
goto v___jp_5291_;
}
else
{
lean_object* v___x_5364_; lean_object* v___x_5365_; lean_object* v___x_5366_; lean_object* v___x_5367_; lean_object* v___x_5368_; 
lean_dec_ref_known(v___x_5359_, 1);
v___x_5364_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__26));
v___x_5365_ = l_Nat_reprFast(v_id_5358_);
v___x_5366_ = lean_string_append(v___x_5364_, v___x_5365_);
lean_dec_ref(v___x_5365_);
v___x_5367_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeAll___closed__27));
v___x_5368_ = lean_string_append(v___x_5366_, v___x_5367_);
v_a_5292_ = v___x_5368_;
goto v___jp_5291_;
}
}
}
}
}
}
v___jp_5371_:
{
if (v___y_5372_ == 0)
{
lean_object* v___x_5373_; lean_object* v_env_5374_; lean_object* v_nextMacroScope_5375_; lean_object* v_ngen_5376_; lean_object* v_auxDeclNGen_5377_; lean_object* v_traceState_5378_; lean_object* v_messages_5379_; lean_object* v_infoState_5380_; lean_object* v_snapshotTasks_5381_; lean_object* v___x_5383_; uint8_t v_isShared_5384_; uint8_t v_isSharedCheck_5390_; 
v___x_5373_ = lean_st_ref_take(v___x_5323_);
v_env_5374_ = lean_ctor_get(v___x_5373_, 0);
v_nextMacroScope_5375_ = lean_ctor_get(v___x_5373_, 1);
v_ngen_5376_ = lean_ctor_get(v___x_5373_, 2);
v_auxDeclNGen_5377_ = lean_ctor_get(v___x_5373_, 3);
v_traceState_5378_ = lean_ctor_get(v___x_5373_, 4);
v_messages_5379_ = lean_ctor_get(v___x_5373_, 6);
v_infoState_5380_ = lean_ctor_get(v___x_5373_, 7);
v_snapshotTasks_5381_ = lean_ctor_get(v___x_5373_, 8);
v_isSharedCheck_5390_ = !lean_is_exclusive(v___x_5373_);
if (v_isSharedCheck_5390_ == 0)
{
lean_object* v_unused_5391_; 
v_unused_5391_ = lean_ctor_get(v___x_5373_, 5);
lean_dec(v_unused_5391_);
v___x_5383_ = v___x_5373_;
v_isShared_5384_ = v_isSharedCheck_5390_;
goto v_resetjp_5382_;
}
else
{
lean_inc(v_snapshotTasks_5381_);
lean_inc(v_infoState_5380_);
lean_inc(v_messages_5379_);
lean_inc(v_traceState_5378_);
lean_inc(v_auxDeclNGen_5377_);
lean_inc(v_ngen_5376_);
lean_inc(v_nextMacroScope_5375_);
lean_inc(v_env_5374_);
lean_dec(v___x_5373_);
v___x_5383_ = lean_box(0);
v_isShared_5384_ = v_isSharedCheck_5390_;
goto v_resetjp_5382_;
}
v_resetjp_5382_:
{
lean_object* v___x_5385_; lean_object* v___x_5387_; 
v___x_5385_ = l_Lean_Kernel_enableDiag(v_env_5374_, v___x_5334_);
if (v_isShared_5384_ == 0)
{
lean_ctor_set(v___x_5383_, 5, v___x_5318_);
lean_ctor_set(v___x_5383_, 0, v___x_5385_);
v___x_5387_ = v___x_5383_;
goto v_reusejp_5386_;
}
else
{
lean_object* v_reuseFailAlloc_5389_; 
v_reuseFailAlloc_5389_ = lean_alloc_ctor(0, 9, 0);
lean_ctor_set(v_reuseFailAlloc_5389_, 0, v___x_5385_);
lean_ctor_set(v_reuseFailAlloc_5389_, 1, v_nextMacroScope_5375_);
lean_ctor_set(v_reuseFailAlloc_5389_, 2, v_ngen_5376_);
lean_ctor_set(v_reuseFailAlloc_5389_, 3, v_auxDeclNGen_5377_);
lean_ctor_set(v_reuseFailAlloc_5389_, 4, v_traceState_5378_);
lean_ctor_set(v_reuseFailAlloc_5389_, 5, v___x_5318_);
lean_ctor_set(v_reuseFailAlloc_5389_, 6, v_messages_5379_);
lean_ctor_set(v_reuseFailAlloc_5389_, 7, v_infoState_5380_);
lean_ctor_set(v_reuseFailAlloc_5389_, 8, v_snapshotTasks_5381_);
v___x_5387_ = v_reuseFailAlloc_5389_;
goto v_reusejp_5386_;
}
v_reusejp_5386_:
{
lean_object* v___x_5388_; 
v___x_5388_ = lean_st_ref_put(v___x_5323_, v___x_5387_);
lean_inc(v___x_5323_);
v___y_5336_ = v___x_5323_;
goto v___jp_5335_;
}
}
}
else
{
lean_inc(v___x_5323_);
v___y_5336_ = v___x_5323_;
goto v___jp_5335_;
}
}
}
}
else
{
lean_object* v_a_5395_; lean_object* v___x_5397_; uint8_t v_isShared_5398_; uint8_t v_isSharedCheck_5402_; 
lean_dec_ref(v_env_5288_);
v_a_5395_ = lean_ctor_get(v___x_5296_, 0);
v_isSharedCheck_5402_ = !lean_is_exclusive(v___x_5296_);
if (v_isSharedCheck_5402_ == 0)
{
v___x_5397_ = v___x_5296_;
v_isShared_5398_ = v_isSharedCheck_5402_;
goto v_resetjp_5396_;
}
else
{
lean_inc(v_a_5395_);
lean_dec(v___x_5296_);
v___x_5397_ = lean_box(0);
v_isShared_5398_ = v_isSharedCheck_5402_;
goto v_resetjp_5396_;
}
v_resetjp_5396_:
{
lean_object* v___x_5400_; 
if (v_isShared_5398_ == 0)
{
v___x_5400_ = v___x_5397_;
goto v_reusejp_5399_;
}
else
{
lean_object* v_reuseFailAlloc_5401_; 
v_reuseFailAlloc_5401_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5401_, 0, v_a_5395_);
v___x_5400_ = v_reuseFailAlloc_5401_;
goto v_reusejp_5399_;
}
v_reusejp_5399_:
{
return v___x_5400_;
}
}
}
v___jp_5291_:
{
lean_object* v___x_5293_; lean_object* v___x_5294_; 
v___x_5293_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_5293_, 0, v_a_5292_);
v___x_5294_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_5294_, 0, v___x_5293_);
return v___x_5294_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules___boxed(lean_object* v_policy_5403_, lean_object* v_sysroot_5404_, lean_object* v_env_5405_, lean_object* v_modules_5406_, lean_object* v_a_5407_){
_start:
{
lean_object* v_res_5408_; 
v_res_5408_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(v_policy_5403_, v_sysroot_5404_, v_env_5405_, v_modules_5406_);
lean_dec_ref(v_modules_5406_);
return v_res_5408_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0(lean_object* v_searchPath_5409_, lean_object* v_sysroot_x3f_5410_, lean_object* v_policy_5411_, lean_object* v_a_5412_, lean_object* v_modules_5413_){
_start:
{
uint8_t v___x_5415_; lean_object* v___x_5416_; 
v___x_5415_ = 0;
v___x_5416_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v_searchPath_5409_, v_modules_5413_, v___x_5415_, v_sysroot_x3f_5410_);
if (lean_obj_tag(v___x_5416_) == 0)
{
lean_object* v_a_5417_; lean_object* v___x_5419_; uint8_t v_isShared_5420_; uint8_t v_isSharedCheck_5457_; 
v_a_5417_ = lean_ctor_get(v___x_5416_, 0);
v_isSharedCheck_5457_ = !lean_is_exclusive(v___x_5416_);
if (v_isSharedCheck_5457_ == 0)
{
v___x_5419_ = v___x_5416_;
v_isShared_5420_ = v_isSharedCheck_5457_;
goto v_resetjp_5418_;
}
else
{
lean_inc(v_a_5417_);
lean_dec(v___x_5416_);
v___x_5419_ = lean_box(0);
v_isShared_5420_ = v_isSharedCheck_5457_;
goto v_resetjp_5418_;
}
v_resetjp_5418_:
{
if (lean_obj_tag(v_a_5417_) == 0)
{
lean_object* v_a_5421_; lean_object* v___x_5423_; uint8_t v_isShared_5424_; uint8_t v_isSharedCheck_5431_; 
lean_dec_ref(v_a_5412_);
lean_dec_ref(v_policy_5411_);
v_a_5421_ = lean_ctor_get(v_a_5417_, 0);
v_isSharedCheck_5431_ = !lean_is_exclusive(v_a_5417_);
if (v_isSharedCheck_5431_ == 0)
{
v___x_5423_ = v_a_5417_;
v_isShared_5424_ = v_isSharedCheck_5431_;
goto v_resetjp_5422_;
}
else
{
lean_inc(v_a_5421_);
lean_dec(v_a_5417_);
v___x_5423_ = lean_box(0);
v_isShared_5424_ = v_isSharedCheck_5431_;
goto v_resetjp_5422_;
}
v_resetjp_5422_:
{
lean_object* v___x_5426_; 
if (v_isShared_5424_ == 0)
{
v___x_5426_ = v___x_5423_;
goto v_reusejp_5425_;
}
else
{
lean_object* v_reuseFailAlloc_5430_; 
v_reuseFailAlloc_5430_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5430_, 0, v_a_5421_);
v___x_5426_ = v_reuseFailAlloc_5430_;
goto v_reusejp_5425_;
}
v_reusejp_5425_:
{
lean_object* v___x_5428_; 
if (v_isShared_5420_ == 0)
{
lean_ctor_set(v___x_5419_, 0, v___x_5426_);
v___x_5428_ = v___x_5419_;
goto v_reusejp_5427_;
}
else
{
lean_object* v_reuseFailAlloc_5429_; 
v_reuseFailAlloc_5429_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5429_, 0, v___x_5426_);
v___x_5428_ = v_reuseFailAlloc_5429_;
goto v_reusejp_5427_;
}
v_reusejp_5427_:
{
return v___x_5428_;
}
}
}
}
else
{
lean_object* v_a_5432_; lean_object* v___x_5434_; uint8_t v_isShared_5435_; uint8_t v_isSharedCheck_5456_; 
lean_del_object(v___x_5419_);
v_a_5432_ = lean_ctor_get(v_a_5417_, 0);
v_isSharedCheck_5456_ = !lean_is_exclusive(v_a_5417_);
if (v_isSharedCheck_5456_ == 0)
{
v___x_5434_ = v_a_5417_;
v_isShared_5435_ = v_isSharedCheck_5456_;
goto v_resetjp_5433_;
}
else
{
lean_inc(v_a_5432_);
lean_dec(v_a_5417_);
v___x_5434_ = lean_box(0);
v_isShared_5435_ = v_isSharedCheck_5456_;
goto v_resetjp_5433_;
}
v_resetjp_5433_:
{
lean_object* v___x_5436_; 
v___x_5436_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(v_policy_5411_, v_a_5412_, v_a_5432_, v_modules_5413_);
if (lean_obj_tag(v___x_5436_) == 0)
{
lean_object* v_a_5437_; lean_object* v___x_5439_; uint8_t v_isShared_5440_; uint8_t v_isSharedCheck_5447_; 
v_a_5437_ = lean_ctor_get(v___x_5436_, 0);
v_isSharedCheck_5447_ = !lean_is_exclusive(v___x_5436_);
if (v_isSharedCheck_5447_ == 0)
{
v___x_5439_ = v___x_5436_;
v_isShared_5440_ = v_isSharedCheck_5447_;
goto v_resetjp_5438_;
}
else
{
lean_inc(v_a_5437_);
lean_dec(v___x_5436_);
v___x_5439_ = lean_box(0);
v_isShared_5440_ = v_isSharedCheck_5447_;
goto v_resetjp_5438_;
}
v_resetjp_5438_:
{
lean_object* v___x_5442_; 
if (v_isShared_5435_ == 0)
{
lean_ctor_set(v___x_5434_, 0, v_a_5437_);
v___x_5442_ = v___x_5434_;
goto v_reusejp_5441_;
}
else
{
lean_object* v_reuseFailAlloc_5446_; 
v_reuseFailAlloc_5446_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5446_, 0, v_a_5437_);
v___x_5442_ = v_reuseFailAlloc_5446_;
goto v_reusejp_5441_;
}
v_reusejp_5441_:
{
lean_object* v___x_5444_; 
if (v_isShared_5440_ == 0)
{
lean_ctor_set(v___x_5439_, 0, v___x_5442_);
v___x_5444_ = v___x_5439_;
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
lean_object* v_a_5448_; lean_object* v___x_5450_; uint8_t v_isShared_5451_; uint8_t v_isSharedCheck_5455_; 
lean_del_object(v___x_5434_);
v_a_5448_ = lean_ctor_get(v___x_5436_, 0);
v_isSharedCheck_5455_ = !lean_is_exclusive(v___x_5436_);
if (v_isSharedCheck_5455_ == 0)
{
v___x_5450_ = v___x_5436_;
v_isShared_5451_ = v_isSharedCheck_5455_;
goto v_resetjp_5449_;
}
else
{
lean_inc(v_a_5448_);
lean_dec(v___x_5436_);
v___x_5450_ = lean_box(0);
v_isShared_5451_ = v_isSharedCheck_5455_;
goto v_resetjp_5449_;
}
v_resetjp_5449_:
{
lean_object* v___x_5453_; 
if (v_isShared_5451_ == 0)
{
v___x_5453_ = v___x_5450_;
goto v_reusejp_5452_;
}
else
{
lean_object* v_reuseFailAlloc_5454_; 
v_reuseFailAlloc_5454_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5454_, 0, v_a_5448_);
v___x_5453_ = v_reuseFailAlloc_5454_;
goto v_reusejp_5452_;
}
v_reusejp_5452_:
{
return v___x_5453_;
}
}
}
}
}
}
}
else
{
lean_object* v_a_5458_; lean_object* v___x_5460_; uint8_t v_isShared_5461_; uint8_t v_isSharedCheck_5465_; 
lean_dec_ref(v_a_5412_);
lean_dec_ref(v_policy_5411_);
v_a_5458_ = lean_ctor_get(v___x_5416_, 0);
v_isSharedCheck_5465_ = !lean_is_exclusive(v___x_5416_);
if (v_isSharedCheck_5465_ == 0)
{
v___x_5460_ = v___x_5416_;
v_isShared_5461_ = v_isSharedCheck_5465_;
goto v_resetjp_5459_;
}
else
{
lean_inc(v_a_5458_);
lean_dec(v___x_5416_);
v___x_5460_ = lean_box(0);
v_isShared_5461_ = v_isSharedCheck_5465_;
goto v_resetjp_5459_;
}
v_resetjp_5459_:
{
lean_object* v___x_5463_; 
if (v_isShared_5461_ == 0)
{
v___x_5463_ = v___x_5460_;
goto v_reusejp_5462_;
}
else
{
lean_object* v_reuseFailAlloc_5464_; 
v_reuseFailAlloc_5464_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5464_, 0, v_a_5458_);
v___x_5463_ = v_reuseFailAlloc_5464_;
goto v_reusejp_5462_;
}
v_reusejp_5462_:
{
return v___x_5463_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0___boxed(lean_object* v_searchPath_5466_, lean_object* v_sysroot_x3f_5467_, lean_object* v_policy_5468_, lean_object* v_a_5469_, lean_object* v_modules_5470_, lean_object* v___y_5471_){
_start:
{
lean_object* v_res_5472_; 
v_res_5472_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0(v_searchPath_5466_, v_sysroot_x3f_5467_, v_policy_5468_, v_a_5469_, v_modules_5470_);
lean_dec_ref(v_modules_5470_);
return v_res_5472_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0(lean_object* v_searchPath_5473_, lean_object* v_sysroot_x3f_5474_, lean_object* v_policy_5475_, lean_object* v_a_5476_, lean_object* v_as_5477_, size_t v_sz_5478_, size_t v_i_5479_, lean_object* v_b_5480_){
_start:
{
uint8_t v___x_5482_; 
v___x_5482_ = lean_usize_dec_lt(v_i_5479_, v_sz_5478_);
if (v___x_5482_ == 0)
{
lean_object* v___x_5483_; 
lean_dec_ref(v_a_5476_);
lean_dec_ref(v_policy_5475_);
lean_dec(v_sysroot_x3f_5474_);
lean_dec_ref(v_searchPath_5473_);
v___x_5483_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5483_, 0, v_b_5480_);
return v___x_5483_;
}
else
{
lean_object* v_snd_5484_; lean_object* v___x_5486_; uint8_t v_isShared_5487_; uint8_t v_isSharedCheck_5541_; 
v_snd_5484_ = lean_ctor_get(v_b_5480_, 1);
v_isSharedCheck_5541_ = !lean_is_exclusive(v_b_5480_);
if (v_isSharedCheck_5541_ == 0)
{
lean_object* v_unused_5542_; 
v_unused_5542_ = lean_ctor_get(v_b_5480_, 0);
lean_dec(v_unused_5542_);
v___x_5486_ = v_b_5480_;
v_isShared_5487_ = v_isSharedCheck_5541_;
goto v_resetjp_5485_;
}
else
{
lean_inc(v_snd_5484_);
lean_dec(v_b_5480_);
v___x_5486_ = lean_box(0);
v_isShared_5487_ = v_isSharedCheck_5541_;
goto v_resetjp_5485_;
}
v_resetjp_5485_:
{
lean_object* v___x_5488_; lean_object* v_a_5489_; lean_object* v___x_5490_; lean_object* v___x_5491_; lean_object* v___x_5492_; uint8_t v___x_5493_; lean_object* v___x_5494_; 
v___x_5488_ = lean_box(0);
v_a_5489_ = lean_array_uget_borrowed(v_as_5477_, v_i_5479_);
v___x_5490_ = lean_unsigned_to_nat(1u);
v___x_5491_ = lean_mk_empty_array_with_capacity(v___x_5490_);
lean_inc(v_a_5489_);
v___x_5492_ = lean_array_push(v___x_5491_, v_a_5489_);
v___x_5493_ = 0;
lean_inc(v_sysroot_x3f_5474_);
lean_inc_ref(v_searchPath_5473_);
v___x_5494_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v_searchPath_5473_, v___x_5492_, v___x_5493_, v_sysroot_x3f_5474_);
if (lean_obj_tag(v___x_5494_) == 0)
{
lean_object* v_a_5495_; lean_object* v___x_5497_; uint8_t v_isShared_5498_; uint8_t v_isSharedCheck_5532_; 
v_a_5495_ = lean_ctor_get(v___x_5494_, 0);
v_isSharedCheck_5532_ = !lean_is_exclusive(v___x_5494_);
if (v_isSharedCheck_5532_ == 0)
{
v___x_5497_ = v___x_5494_;
v_isShared_5498_ = v_isSharedCheck_5532_;
goto v_resetjp_5496_;
}
else
{
lean_inc(v_a_5495_);
lean_dec(v___x_5494_);
v___x_5497_ = lean_box(0);
v_isShared_5498_ = v_isSharedCheck_5532_;
goto v_resetjp_5496_;
}
v_resetjp_5496_:
{
if (lean_obj_tag(v_a_5495_) == 0)
{
lean_object* v_a_5499_; lean_object* v___x_5501_; uint8_t v_isShared_5502_; uint8_t v_isSharedCheck_5513_; 
lean_dec_ref(v___x_5492_);
lean_dec_ref(v_a_5476_);
lean_dec_ref(v_policy_5475_);
lean_dec(v_sysroot_x3f_5474_);
lean_dec_ref(v_searchPath_5473_);
v_a_5499_ = lean_ctor_get(v_a_5495_, 0);
v_isSharedCheck_5513_ = !lean_is_exclusive(v_a_5495_);
if (v_isSharedCheck_5513_ == 0)
{
v___x_5501_ = v_a_5495_;
v_isShared_5502_ = v_isSharedCheck_5513_;
goto v_resetjp_5500_;
}
else
{
lean_inc(v_a_5499_);
lean_dec(v_a_5495_);
v___x_5501_ = lean_box(0);
v_isShared_5502_ = v_isSharedCheck_5513_;
goto v_resetjp_5500_;
}
v_resetjp_5500_:
{
lean_object* v___x_5504_; 
if (v_isShared_5502_ == 0)
{
v___x_5504_ = v___x_5501_;
goto v_reusejp_5503_;
}
else
{
lean_object* v_reuseFailAlloc_5512_; 
v_reuseFailAlloc_5512_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5512_, 0, v_a_5499_);
v___x_5504_ = v_reuseFailAlloc_5512_;
goto v_reusejp_5503_;
}
v_reusejp_5503_:
{
lean_object* v___x_5505_; lean_object* v___x_5507_; 
v___x_5505_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_5505_, 0, v___x_5504_);
if (v_isShared_5487_ == 0)
{
lean_ctor_set(v___x_5486_, 0, v___x_5505_);
v___x_5507_ = v___x_5486_;
goto v_reusejp_5506_;
}
else
{
lean_object* v_reuseFailAlloc_5511_; 
v_reuseFailAlloc_5511_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5511_, 0, v___x_5505_);
lean_ctor_set(v_reuseFailAlloc_5511_, 1, v_snd_5484_);
v___x_5507_ = v_reuseFailAlloc_5511_;
goto v_reusejp_5506_;
}
v_reusejp_5506_:
{
lean_object* v___x_5509_; 
if (v_isShared_5498_ == 0)
{
lean_ctor_set(v___x_5497_, 0, v___x_5507_);
v___x_5509_ = v___x_5497_;
goto v_reusejp_5508_;
}
else
{
lean_object* v_reuseFailAlloc_5510_; 
v_reuseFailAlloc_5510_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5510_, 0, v___x_5507_);
v___x_5509_ = v_reuseFailAlloc_5510_;
goto v_reusejp_5508_;
}
v_reusejp_5508_:
{
return v___x_5509_;
}
}
}
}
}
else
{
lean_object* v_a_5514_; lean_object* v___x_5515_; 
lean_del_object(v___x_5497_);
v_a_5514_ = lean_ctor_get(v_a_5495_, 0);
lean_inc(v_a_5514_);
lean_dec_ref_known(v_a_5495_, 1);
lean_inc_ref(v_a_5476_);
lean_inc_ref(v_policy_5475_);
v___x_5515_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(v_policy_5475_, v_a_5476_, v_a_5514_, v___x_5492_);
lean_dec_ref(v___x_5492_);
if (lean_obj_tag(v___x_5515_) == 0)
{
lean_object* v_a_5516_; lean_object* v___x_5517_; lean_object* v___x_5519_; 
v_a_5516_ = lean_ctor_get(v___x_5515_, 0);
lean_inc(v_a_5516_);
lean_dec_ref_known(v___x_5515_, 1);
v___x_5517_ = l_Array_append___redArg(v_snd_5484_, v_a_5516_);
lean_dec(v_a_5516_);
if (v_isShared_5487_ == 0)
{
lean_ctor_set(v___x_5486_, 1, v___x_5517_);
lean_ctor_set(v___x_5486_, 0, v___x_5488_);
v___x_5519_ = v___x_5486_;
goto v_reusejp_5518_;
}
else
{
lean_object* v_reuseFailAlloc_5523_; 
v_reuseFailAlloc_5523_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5523_, 0, v___x_5488_);
lean_ctor_set(v_reuseFailAlloc_5523_, 1, v___x_5517_);
v___x_5519_ = v_reuseFailAlloc_5523_;
goto v_reusejp_5518_;
}
v_reusejp_5518_:
{
size_t v___x_5520_; size_t v___x_5521_; 
v___x_5520_ = ((size_t)1ULL);
v___x_5521_ = lean_usize_add(v_i_5479_, v___x_5520_);
v_i_5479_ = v___x_5521_;
v_b_5480_ = v___x_5519_;
goto _start;
}
}
else
{
lean_object* v_a_5524_; lean_object* v___x_5526_; uint8_t v_isShared_5527_; uint8_t v_isSharedCheck_5531_; 
lean_del_object(v___x_5486_);
lean_dec(v_snd_5484_);
lean_dec_ref(v_a_5476_);
lean_dec_ref(v_policy_5475_);
lean_dec(v_sysroot_x3f_5474_);
lean_dec_ref(v_searchPath_5473_);
v_a_5524_ = lean_ctor_get(v___x_5515_, 0);
v_isSharedCheck_5531_ = !lean_is_exclusive(v___x_5515_);
if (v_isSharedCheck_5531_ == 0)
{
v___x_5526_ = v___x_5515_;
v_isShared_5527_ = v_isSharedCheck_5531_;
goto v_resetjp_5525_;
}
else
{
lean_inc(v_a_5524_);
lean_dec(v___x_5515_);
v___x_5526_ = lean_box(0);
v_isShared_5527_ = v_isSharedCheck_5531_;
goto v_resetjp_5525_;
}
v_resetjp_5525_:
{
lean_object* v___x_5529_; 
if (v_isShared_5527_ == 0)
{
v___x_5529_ = v___x_5526_;
goto v_reusejp_5528_;
}
else
{
lean_object* v_reuseFailAlloc_5530_; 
v_reuseFailAlloc_5530_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5530_, 0, v_a_5524_);
v___x_5529_ = v_reuseFailAlloc_5530_;
goto v_reusejp_5528_;
}
v_reusejp_5528_:
{
return v___x_5529_;
}
}
}
}
}
}
else
{
lean_object* v_a_5533_; lean_object* v___x_5535_; uint8_t v_isShared_5536_; uint8_t v_isSharedCheck_5540_; 
lean_dec_ref(v___x_5492_);
lean_del_object(v___x_5486_);
lean_dec(v_snd_5484_);
lean_dec_ref(v_a_5476_);
lean_dec_ref(v_policy_5475_);
lean_dec(v_sysroot_x3f_5474_);
lean_dec_ref(v_searchPath_5473_);
v_a_5533_ = lean_ctor_get(v___x_5494_, 0);
v_isSharedCheck_5540_ = !lean_is_exclusive(v___x_5494_);
if (v_isSharedCheck_5540_ == 0)
{
v___x_5535_ = v___x_5494_;
v_isShared_5536_ = v_isSharedCheck_5540_;
goto v_resetjp_5534_;
}
else
{
lean_inc(v_a_5533_);
lean_dec(v___x_5494_);
v___x_5535_ = lean_box(0);
v_isShared_5536_ = v_isSharedCheck_5540_;
goto v_resetjp_5534_;
}
v_resetjp_5534_:
{
lean_object* v___x_5538_; 
if (v_isShared_5536_ == 0)
{
v___x_5538_ = v___x_5535_;
goto v_reusejp_5537_;
}
else
{
lean_object* v_reuseFailAlloc_5539_; 
v_reuseFailAlloc_5539_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5539_, 0, v_a_5533_);
v___x_5538_ = v_reuseFailAlloc_5539_;
goto v_reusejp_5537_;
}
v_reusejp_5537_:
{
return v___x_5538_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0___boxed(lean_object* v_searchPath_5543_, lean_object* v_sysroot_x3f_5544_, lean_object* v_policy_5545_, lean_object* v_a_5546_, lean_object* v_as_5547_, lean_object* v_sz_5548_, lean_object* v_i_5549_, lean_object* v_b_5550_, lean_object* v___y_5551_){
_start:
{
size_t v_sz_boxed_5552_; size_t v_i_boxed_5553_; lean_object* v_res_5554_; 
v_sz_boxed_5552_ = lean_unbox_usize(v_sz_5548_);
lean_dec(v_sz_5548_);
v_i_boxed_5553_ = lean_unbox_usize(v_i_5549_);
lean_dec(v_i_5549_);
v_res_5554_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0(v_searchPath_5543_, v_sysroot_x3f_5544_, v_policy_5545_, v_a_5546_, v_as_5547_, v_sz_boxed_5552_, v_i_boxed_5553_, v_b_5550_);
lean_dec_ref(v_as_5547_);
return v_res_5554_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0(lean_object* v_searchPath_5555_, lean_object* v_sysroot_x3f_5556_, lean_object* v_policy_5557_, lean_object* v_a_5558_, lean_object* v_as_5559_, size_t v_sz_5560_, size_t v_i_5561_, lean_object* v_b_5562_){
_start:
{
uint8_t v___x_5564_; 
v___x_5564_ = lean_usize_dec_lt(v_i_5561_, v_sz_5560_);
if (v___x_5564_ == 0)
{
lean_object* v___x_5565_; 
lean_dec_ref(v_a_5558_);
lean_dec_ref(v_policy_5557_);
lean_dec(v_sysroot_x3f_5556_);
lean_dec_ref(v_searchPath_5555_);
v___x_5565_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5565_, 0, v_b_5562_);
return v___x_5565_;
}
else
{
lean_object* v_snd_5566_; lean_object* v___x_5568_; uint8_t v_isShared_5569_; uint8_t v_isSharedCheck_5623_; 
v_snd_5566_ = lean_ctor_get(v_b_5562_, 1);
v_isSharedCheck_5623_ = !lean_is_exclusive(v_b_5562_);
if (v_isSharedCheck_5623_ == 0)
{
lean_object* v_unused_5624_; 
v_unused_5624_ = lean_ctor_get(v_b_5562_, 0);
lean_dec(v_unused_5624_);
v___x_5568_ = v_b_5562_;
v_isShared_5569_ = v_isSharedCheck_5623_;
goto v_resetjp_5567_;
}
else
{
lean_inc(v_snd_5566_);
lean_dec(v_b_5562_);
v___x_5568_ = lean_box(0);
v_isShared_5569_ = v_isSharedCheck_5623_;
goto v_resetjp_5567_;
}
v_resetjp_5567_:
{
lean_object* v___x_5570_; lean_object* v_a_5571_; lean_object* v___x_5572_; lean_object* v___x_5573_; lean_object* v___x_5574_; uint8_t v___x_5575_; lean_object* v___x_5576_; 
v___x_5570_ = lean_box(0);
v_a_5571_ = lean_array_uget_borrowed(v_as_5559_, v_i_5561_);
v___x_5572_ = lean_unsigned_to_nat(1u);
v___x_5573_ = lean_mk_empty_array_with_capacity(v___x_5572_);
lean_inc(v_a_5571_);
v___x_5574_ = lean_array_push(v___x_5573_, v_a_5571_);
v___x_5575_ = 0;
lean_inc(v_sysroot_x3f_5556_);
lean_inc_ref(v_searchPath_5555_);
v___x_5576_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v_searchPath_5555_, v___x_5574_, v___x_5575_, v_sysroot_x3f_5556_);
if (lean_obj_tag(v___x_5576_) == 0)
{
lean_object* v_a_5577_; lean_object* v___x_5579_; uint8_t v_isShared_5580_; uint8_t v_isSharedCheck_5614_; 
v_a_5577_ = lean_ctor_get(v___x_5576_, 0);
v_isSharedCheck_5614_ = !lean_is_exclusive(v___x_5576_);
if (v_isSharedCheck_5614_ == 0)
{
v___x_5579_ = v___x_5576_;
v_isShared_5580_ = v_isSharedCheck_5614_;
goto v_resetjp_5578_;
}
else
{
lean_inc(v_a_5577_);
lean_dec(v___x_5576_);
v___x_5579_ = lean_box(0);
v_isShared_5580_ = v_isSharedCheck_5614_;
goto v_resetjp_5578_;
}
v_resetjp_5578_:
{
if (lean_obj_tag(v_a_5577_) == 0)
{
lean_object* v_a_5581_; lean_object* v___x_5583_; uint8_t v_isShared_5584_; uint8_t v_isSharedCheck_5595_; 
lean_dec_ref(v___x_5574_);
lean_dec_ref(v_a_5558_);
lean_dec_ref(v_policy_5557_);
lean_dec(v_sysroot_x3f_5556_);
lean_dec_ref(v_searchPath_5555_);
v_a_5581_ = lean_ctor_get(v_a_5577_, 0);
v_isSharedCheck_5595_ = !lean_is_exclusive(v_a_5577_);
if (v_isSharedCheck_5595_ == 0)
{
v___x_5583_ = v_a_5577_;
v_isShared_5584_ = v_isSharedCheck_5595_;
goto v_resetjp_5582_;
}
else
{
lean_inc(v_a_5581_);
lean_dec(v_a_5577_);
v___x_5583_ = lean_box(0);
v_isShared_5584_ = v_isSharedCheck_5595_;
goto v_resetjp_5582_;
}
v_resetjp_5582_:
{
lean_object* v___x_5586_; 
if (v_isShared_5584_ == 0)
{
v___x_5586_ = v___x_5583_;
goto v_reusejp_5585_;
}
else
{
lean_object* v_reuseFailAlloc_5594_; 
v_reuseFailAlloc_5594_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5594_, 0, v_a_5581_);
v___x_5586_ = v_reuseFailAlloc_5594_;
goto v_reusejp_5585_;
}
v_reusejp_5585_:
{
lean_object* v___x_5587_; lean_object* v___x_5589_; 
v___x_5587_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_5587_, 0, v___x_5586_);
if (v_isShared_5569_ == 0)
{
lean_ctor_set(v___x_5568_, 0, v___x_5587_);
v___x_5589_ = v___x_5568_;
goto v_reusejp_5588_;
}
else
{
lean_object* v_reuseFailAlloc_5593_; 
v_reuseFailAlloc_5593_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5593_, 0, v___x_5587_);
lean_ctor_set(v_reuseFailAlloc_5593_, 1, v_snd_5566_);
v___x_5589_ = v_reuseFailAlloc_5593_;
goto v_reusejp_5588_;
}
v_reusejp_5588_:
{
lean_object* v___x_5591_; 
if (v_isShared_5580_ == 0)
{
lean_ctor_set(v___x_5579_, 0, v___x_5589_);
v___x_5591_ = v___x_5579_;
goto v_reusejp_5590_;
}
else
{
lean_object* v_reuseFailAlloc_5592_; 
v_reuseFailAlloc_5592_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5592_, 0, v___x_5589_);
v___x_5591_ = v_reuseFailAlloc_5592_;
goto v_reusejp_5590_;
}
v_reusejp_5590_:
{
return v___x_5591_;
}
}
}
}
}
else
{
lean_object* v_a_5596_; lean_object* v___x_5597_; 
lean_del_object(v___x_5579_);
v_a_5596_ = lean_ctor_get(v_a_5577_, 0);
lean_inc(v_a_5596_);
lean_dec_ref_known(v_a_5577_, 1);
lean_inc_ref(v_a_5558_);
lean_inc_ref(v_policy_5557_);
v___x_5597_ = lp_leanfran_x2dcpp___private_Leanfran_Check_0__Leanfran_Check_judgeModules(v_policy_5557_, v_a_5558_, v_a_5596_, v___x_5574_);
lean_dec_ref(v___x_5574_);
if (lean_obj_tag(v___x_5597_) == 0)
{
lean_object* v_a_5598_; lean_object* v___x_5599_; lean_object* v___x_5601_; 
v_a_5598_ = lean_ctor_get(v___x_5597_, 0);
lean_inc(v_a_5598_);
lean_dec_ref_known(v___x_5597_, 1);
v___x_5599_ = l_Array_append___redArg(v_snd_5566_, v_a_5598_);
lean_dec(v_a_5598_);
if (v_isShared_5569_ == 0)
{
lean_ctor_set(v___x_5568_, 1, v___x_5599_);
lean_ctor_set(v___x_5568_, 0, v___x_5570_);
v___x_5601_ = v___x_5568_;
goto v_reusejp_5600_;
}
else
{
lean_object* v_reuseFailAlloc_5605_; 
v_reuseFailAlloc_5605_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5605_, 0, v___x_5570_);
lean_ctor_set(v_reuseFailAlloc_5605_, 1, v___x_5599_);
v___x_5601_ = v_reuseFailAlloc_5605_;
goto v_reusejp_5600_;
}
v_reusejp_5600_:
{
size_t v___x_5602_; size_t v___x_5603_; lean_object* v___x_5604_; 
v___x_5602_ = ((size_t)1ULL);
v___x_5603_ = lean_usize_add(v_i_5561_, v___x_5602_);
v___x_5604_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0_spec__0(v_searchPath_5555_, v_sysroot_x3f_5556_, v_policy_5557_, v_a_5558_, v_as_5559_, v_sz_5560_, v___x_5603_, v___x_5601_);
return v___x_5604_;
}
}
else
{
lean_object* v_a_5606_; lean_object* v___x_5608_; uint8_t v_isShared_5609_; uint8_t v_isSharedCheck_5613_; 
lean_del_object(v___x_5568_);
lean_dec(v_snd_5566_);
lean_dec_ref(v_a_5558_);
lean_dec_ref(v_policy_5557_);
lean_dec(v_sysroot_x3f_5556_);
lean_dec_ref(v_searchPath_5555_);
v_a_5606_ = lean_ctor_get(v___x_5597_, 0);
v_isSharedCheck_5613_ = !lean_is_exclusive(v___x_5597_);
if (v_isSharedCheck_5613_ == 0)
{
v___x_5608_ = v___x_5597_;
v_isShared_5609_ = v_isSharedCheck_5613_;
goto v_resetjp_5607_;
}
else
{
lean_inc(v_a_5606_);
lean_dec(v___x_5597_);
v___x_5608_ = lean_box(0);
v_isShared_5609_ = v_isSharedCheck_5613_;
goto v_resetjp_5607_;
}
v_resetjp_5607_:
{
lean_object* v___x_5611_; 
if (v_isShared_5609_ == 0)
{
v___x_5611_ = v___x_5608_;
goto v_reusejp_5610_;
}
else
{
lean_object* v_reuseFailAlloc_5612_; 
v_reuseFailAlloc_5612_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5612_, 0, v_a_5606_);
v___x_5611_ = v_reuseFailAlloc_5612_;
goto v_reusejp_5610_;
}
v_reusejp_5610_:
{
return v___x_5611_;
}
}
}
}
}
}
else
{
lean_object* v_a_5615_; lean_object* v___x_5617_; uint8_t v_isShared_5618_; uint8_t v_isSharedCheck_5622_; 
lean_dec_ref(v___x_5574_);
lean_del_object(v___x_5568_);
lean_dec(v_snd_5566_);
lean_dec_ref(v_a_5558_);
lean_dec_ref(v_policy_5557_);
lean_dec(v_sysroot_x3f_5556_);
lean_dec_ref(v_searchPath_5555_);
v_a_5615_ = lean_ctor_get(v___x_5576_, 0);
v_isSharedCheck_5622_ = !lean_is_exclusive(v___x_5576_);
if (v_isSharedCheck_5622_ == 0)
{
v___x_5617_ = v___x_5576_;
v_isShared_5618_ = v_isSharedCheck_5622_;
goto v_resetjp_5616_;
}
else
{
lean_inc(v_a_5615_);
lean_dec(v___x_5576_);
v___x_5617_ = lean_box(0);
v_isShared_5618_ = v_isSharedCheck_5622_;
goto v_resetjp_5616_;
}
v_resetjp_5616_:
{
lean_object* v___x_5620_; 
if (v_isShared_5618_ == 0)
{
v___x_5620_ = v___x_5617_;
goto v_reusejp_5619_;
}
else
{
lean_object* v_reuseFailAlloc_5621_; 
v_reuseFailAlloc_5621_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5621_, 0, v_a_5615_);
v___x_5620_ = v_reuseFailAlloc_5621_;
goto v_reusejp_5619_;
}
v_reusejp_5619_:
{
return v___x_5620_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0___boxed(lean_object* v_searchPath_5625_, lean_object* v_sysroot_x3f_5626_, lean_object* v_policy_5627_, lean_object* v_a_5628_, lean_object* v_as_5629_, lean_object* v_sz_5630_, lean_object* v_i_5631_, lean_object* v_b_5632_, lean_object* v___y_5633_){
_start:
{
size_t v_sz_boxed_5634_; size_t v_i_boxed_5635_; lean_object* v_res_5636_; 
v_sz_boxed_5634_ = lean_unbox_usize(v_sz_5630_);
lean_dec(v_sz_5630_);
v_i_boxed_5635_ = lean_unbox_usize(v_i_5631_);
lean_dec(v_i_5631_);
v_res_5636_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0(v_searchPath_5625_, v_sysroot_x3f_5626_, v_policy_5627_, v_a_5628_, v_as_5629_, v_sz_boxed_5634_, v_i_boxed_5635_, v_b_5632_);
lean_dec_ref(v_as_5629_);
return v_res_5636_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems(lean_object* v_policy_5640_, lean_object* v_modules_5641_, lean_object* v_searchPath_5642_, lean_object* v_sysroot_x3f_5643_){
_start:
{
lean_object* v_a_5646_; 
if (lean_obj_tag(v_sysroot_x3f_5643_) == 0)
{
lean_object* v___x_5687_; lean_object* v___x_5688_; 
v___x_5687_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_Judge_new___closed__3));
v___x_5688_ = l_Lean_findSysroot(v___x_5687_);
if (lean_obj_tag(v___x_5688_) == 0)
{
lean_object* v_a_5689_; 
v_a_5689_ = lean_ctor_get(v___x_5688_, 0);
lean_inc(v_a_5689_);
lean_dec_ref_known(v___x_5688_, 1);
v_a_5646_ = v_a_5689_;
goto v___jp_5645_;
}
else
{
lean_object* v_a_5690_; lean_object* v___x_5692_; uint8_t v_isShared_5693_; uint8_t v_isSharedCheck_5697_; 
lean_dec_ref(v_searchPath_5642_);
lean_dec_ref(v_policy_5640_);
v_a_5690_ = lean_ctor_get(v___x_5688_, 0);
v_isSharedCheck_5697_ = !lean_is_exclusive(v___x_5688_);
if (v_isSharedCheck_5697_ == 0)
{
v___x_5692_ = v___x_5688_;
v_isShared_5693_ = v_isSharedCheck_5697_;
goto v_resetjp_5691_;
}
else
{
lean_inc(v_a_5690_);
lean_dec(v___x_5688_);
v___x_5692_ = lean_box(0);
v_isShared_5693_ = v_isSharedCheck_5697_;
goto v_resetjp_5691_;
}
v_resetjp_5691_:
{
lean_object* v___x_5695_; 
if (v_isShared_5693_ == 0)
{
v___x_5695_ = v___x_5692_;
goto v_reusejp_5694_;
}
else
{
lean_object* v_reuseFailAlloc_5696_; 
v_reuseFailAlloc_5696_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5696_, 0, v_a_5690_);
v___x_5695_ = v_reuseFailAlloc_5696_;
goto v_reusejp_5694_;
}
v_reusejp_5694_:
{
return v___x_5695_;
}
}
}
}
else
{
lean_object* v_val_5698_; 
v_val_5698_ = lean_ctor_get(v_sysroot_x3f_5643_, 0);
lean_inc(v_val_5698_);
v_a_5646_ = v_val_5698_;
goto v___jp_5645_;
}
v___jp_5645_:
{
lean_object* v___x_5647_; lean_object* v___x_5648_; lean_object* v___x_5649_; uint8_t v___x_5650_; 
v___x_5647_ = lp_leanfran_x2dcpp_Leanfran_Module_distinct(v_modules_5641_);
v___x_5648_ = lean_array_get_size(v___x_5647_);
v___x_5649_ = lean_unsigned_to_nat(2u);
v___x_5650_ = lean_nat_dec_lt(v___x_5648_, v___x_5649_);
if (v___x_5650_ == 0)
{
lean_object* v___x_5651_; 
lean_inc_ref(v_a_5646_);
lean_inc_ref(v_policy_5640_);
lean_inc(v_sysroot_x3f_5643_);
lean_inc_ref(v_searchPath_5642_);
v___x_5651_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0(v_searchPath_5642_, v_sysroot_x3f_5643_, v_policy_5640_, v_a_5646_, v___x_5647_);
if (lean_obj_tag(v___x_5651_) == 0)
{
lean_dec_ref(v___x_5647_);
lean_dec_ref(v_a_5646_);
lean_dec(v_sysroot_x3f_5643_);
lean_dec_ref(v_searchPath_5642_);
lean_dec_ref(v_policy_5640_);
return v___x_5651_;
}
else
{
lean_object* v___x_5653_; uint8_t v_isShared_5654_; uint8_t v_isSharedCheck_5684_; 
v_isSharedCheck_5684_ = !lean_is_exclusive(v___x_5651_);
if (v_isSharedCheck_5684_ == 0)
{
lean_object* v_unused_5685_; 
v_unused_5685_ = lean_ctor_get(v___x_5651_, 0);
lean_dec(v_unused_5685_);
v___x_5653_ = v___x_5651_;
v_isShared_5654_ = v_isSharedCheck_5684_;
goto v_resetjp_5652_;
}
else
{
lean_dec(v___x_5651_);
v___x_5653_ = lean_box(0);
v_isShared_5654_ = v_isSharedCheck_5684_;
goto v_resetjp_5652_;
}
v_resetjp_5652_:
{
lean_object* v___x_5655_; size_t v_sz_5656_; size_t v___x_5657_; lean_object* v___x_5658_; 
v___x_5655_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___closed__0));
v_sz_5656_ = lean_array_size(v___x_5647_);
v___x_5657_ = ((size_t)0ULL);
v___x_5658_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_judgeTheorems_spec__0(v_searchPath_5642_, v_sysroot_x3f_5643_, v_policy_5640_, v_a_5646_, v___x_5647_, v_sz_5656_, v___x_5657_, v___x_5655_);
lean_dec_ref(v___x_5647_);
if (lean_obj_tag(v___x_5658_) == 0)
{
lean_object* v_a_5659_; lean_object* v___x_5661_; uint8_t v_isShared_5662_; uint8_t v_isSharedCheck_5675_; 
v_a_5659_ = lean_ctor_get(v___x_5658_, 0);
v_isSharedCheck_5675_ = !lean_is_exclusive(v___x_5658_);
if (v_isSharedCheck_5675_ == 0)
{
v___x_5661_ = v___x_5658_;
v_isShared_5662_ = v_isSharedCheck_5675_;
goto v_resetjp_5660_;
}
else
{
lean_inc(v_a_5659_);
lean_dec(v___x_5658_);
v___x_5661_ = lean_box(0);
v_isShared_5662_ = v_isSharedCheck_5675_;
goto v_resetjp_5660_;
}
v_resetjp_5660_:
{
lean_object* v_fst_5663_; 
v_fst_5663_ = lean_ctor_get(v_a_5659_, 0);
if (lean_obj_tag(v_fst_5663_) == 0)
{
lean_object* v_snd_5664_; lean_object* v___x_5666_; 
v_snd_5664_ = lean_ctor_get(v_a_5659_, 1);
lean_inc(v_snd_5664_);
lean_dec(v_a_5659_);
if (v_isShared_5654_ == 0)
{
lean_ctor_set(v___x_5653_, 0, v_snd_5664_);
v___x_5666_ = v___x_5653_;
goto v_reusejp_5665_;
}
else
{
lean_object* v_reuseFailAlloc_5670_; 
v_reuseFailAlloc_5670_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5670_, 0, v_snd_5664_);
v___x_5666_ = v_reuseFailAlloc_5670_;
goto v_reusejp_5665_;
}
v_reusejp_5665_:
{
lean_object* v___x_5668_; 
if (v_isShared_5662_ == 0)
{
lean_ctor_set(v___x_5661_, 0, v___x_5666_);
v___x_5668_ = v___x_5661_;
goto v_reusejp_5667_;
}
else
{
lean_object* v_reuseFailAlloc_5669_; 
v_reuseFailAlloc_5669_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5669_, 0, v___x_5666_);
v___x_5668_ = v_reuseFailAlloc_5669_;
goto v_reusejp_5667_;
}
v_reusejp_5667_:
{
return v___x_5668_;
}
}
}
else
{
lean_object* v_val_5671_; lean_object* v___x_5673_; 
lean_inc_ref(v_fst_5663_);
lean_dec(v_a_5659_);
lean_del_object(v___x_5653_);
v_val_5671_ = lean_ctor_get(v_fst_5663_, 0);
lean_inc(v_val_5671_);
lean_dec_ref_known(v_fst_5663_, 1);
if (v_isShared_5662_ == 0)
{
lean_ctor_set(v___x_5661_, 0, v_val_5671_);
v___x_5673_ = v___x_5661_;
goto v_reusejp_5672_;
}
else
{
lean_object* v_reuseFailAlloc_5674_; 
v_reuseFailAlloc_5674_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5674_, 0, v_val_5671_);
v___x_5673_ = v_reuseFailAlloc_5674_;
goto v_reusejp_5672_;
}
v_reusejp_5672_:
{
return v___x_5673_;
}
}
}
}
else
{
lean_object* v_a_5676_; lean_object* v___x_5678_; uint8_t v_isShared_5679_; uint8_t v_isSharedCheck_5683_; 
lean_del_object(v___x_5653_);
v_a_5676_ = lean_ctor_get(v___x_5658_, 0);
v_isSharedCheck_5683_ = !lean_is_exclusive(v___x_5658_);
if (v_isSharedCheck_5683_ == 0)
{
v___x_5678_ = v___x_5658_;
v_isShared_5679_ = v_isSharedCheck_5683_;
goto v_resetjp_5677_;
}
else
{
lean_inc(v_a_5676_);
lean_dec(v___x_5658_);
v___x_5678_ = lean_box(0);
v_isShared_5679_ = v_isSharedCheck_5683_;
goto v_resetjp_5677_;
}
v_resetjp_5677_:
{
lean_object* v___x_5681_; 
if (v_isShared_5679_ == 0)
{
v___x_5681_ = v___x_5678_;
goto v_reusejp_5680_;
}
else
{
lean_object* v_reuseFailAlloc_5682_; 
v_reuseFailAlloc_5682_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5682_, 0, v_a_5676_);
v___x_5681_ = v_reuseFailAlloc_5682_;
goto v_reusejp_5680_;
}
v_reusejp_5680_:
{
return v___x_5681_;
}
}
}
}
}
}
else
{
lean_object* v___x_5686_; 
v___x_5686_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___lam__0(v_searchPath_5642_, v_sysroot_x3f_5643_, v_policy_5640_, v_a_5646_, v___x_5647_);
lean_dec_ref(v___x_5647_);
return v___x_5686_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems___boxed(lean_object* v_policy_5699_, lean_object* v_modules_5700_, lean_object* v_searchPath_5701_, lean_object* v_sysroot_x3f_5702_, lean_object* v_a_5703_){
_start:
{
lean_object* v_res_5704_; 
v_res_5704_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems(v_policy_5699_, v_modules_5700_, v_searchPath_5701_, v_sysroot_x3f_5702_);
lean_dec_ref(v_modules_5700_);
return v_res_5704_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1(size_t v_sz_5705_, size_t v_i_5706_, lean_object* v_bs_5707_){
_start:
{
uint8_t v___x_5708_; 
v___x_5708_ = lean_usize_dec_lt(v_i_5706_, v_sz_5705_);
if (v___x_5708_ == 0)
{
return v_bs_5707_;
}
else
{
lean_object* v_v_5709_; lean_object* v_position_5710_; lean_object* v_module_5711_; lean_object* v_name_5712_; uint8_t v_status_5713_; lean_object* v_detail_5714_; lean_object* v_axioms_5715_; lean_object* v_line_5716_; lean_object* v_column_5717_; lean_object* v___x_5719_; uint8_t v_isShared_5720_; uint8_t v_isSharedCheck_5775_; 
v_v_5709_ = lean_array_uget_borrowed(v_bs_5707_, v_i_5706_);
v_position_5710_ = lean_ctor_get(v_v_5709_, 4);
lean_inc_ref(v_position_5710_);
v_module_5711_ = lean_ctor_get(v_v_5709_, 0);
v_name_5712_ = lean_ctor_get(v_v_5709_, 1);
lean_inc(v_name_5712_);
v_status_5713_ = lean_ctor_get_uint8(v_v_5709_, sizeof(void*)*5);
v_detail_5714_ = lean_ctor_get(v_v_5709_, 2);
lean_inc_ref(v_detail_5714_);
v_axioms_5715_ = lean_ctor_get(v_v_5709_, 3);
lean_inc_ref(v_axioms_5715_);
v_line_5716_ = lean_ctor_get(v_position_5710_, 0);
v_column_5717_ = lean_ctor_get(v_position_5710_, 1);
v_isSharedCheck_5775_ = !lean_is_exclusive(v_position_5710_);
if (v_isSharedCheck_5775_ == 0)
{
v___x_5719_ = v_position_5710_;
v_isShared_5720_ = v_isSharedCheck_5775_;
goto v_resetjp_5718_;
}
else
{
lean_inc(v_column_5717_);
lean_inc(v_line_5716_);
lean_dec(v_position_5710_);
v___x_5719_ = lean_box(0);
v_isShared_5720_ = v_isSharedCheck_5775_;
goto v_resetjp_5718_;
}
v_resetjp_5718_:
{
lean_object* v___x_5721_; lean_object* v___x_5722_; lean_object* v_bs_x27_5723_; lean_object* v___y_5725_; lean_object* v___y_5726_; lean_object* v___x_5733_; lean_object* v___x_5734_; lean_object* v___x_5736_; 
lean_inc(v_module_5711_);
v___x_5721_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_5711_, v___x_5708_);
v___x_5722_ = lean_unsigned_to_nat(0u);
v_bs_x27_5723_ = lean_array_uset(v_bs_5707_, v_i_5706_, v___x_5722_);
v___x_5733_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Check_specsJson_spec__0___closed__1));
v___x_5734_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_5734_, 0, v___x_5721_);
if (v_isShared_5720_ == 0)
{
lean_ctor_set(v___x_5719_, 1, v___x_5734_);
lean_ctor_set(v___x_5719_, 0, v___x_5733_);
v___x_5736_ = v___x_5719_;
goto v_reusejp_5735_;
}
else
{
lean_object* v_reuseFailAlloc_5774_; 
v_reuseFailAlloc_5774_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_5774_, 0, v___x_5733_);
lean_ctor_set(v_reuseFailAlloc_5774_, 1, v___x_5734_);
v___x_5736_ = v_reuseFailAlloc_5774_;
goto v_reusejp_5735_;
}
v___jp_5724_:
{
lean_object* v___x_5727_; lean_object* v___x_5728_; size_t v___x_5729_; size_t v___x_5730_; lean_object* v___x_5731_; 
v___x_5727_ = l_List_appendTR___redArg(v___y_5725_, v___y_5726_);
v___x_5728_ = l_Lean_Json_mkObj(v___x_5727_);
lean_dec(v___x_5727_);
v___x_5729_ = ((size_t)1ULL);
v___x_5730_ = lean_usize_add(v_i_5706_, v___x_5729_);
v___x_5731_ = lean_array_uset(v_bs_x27_5723_, v_i_5706_, v___x_5728_);
v_i_5706_ = v___x_5730_;
v_bs_5707_ = v___x_5731_;
goto _start;
}
v_reusejp_5735_:
{
lean_object* v___x_5737_; lean_object* v___x_5738_; lean_object* v___x_5739_; lean_object* v___x_5740_; lean_object* v___x_5741_; lean_object* v___x_5742_; lean_object* v___x_5743_; lean_object* v___x_5744_; lean_object* v___x_5745_; lean_object* v___x_5746_; lean_object* v___x_5747_; lean_object* v___x_5748_; lean_object* v___x_5749_; lean_object* v___x_5750_; lean_object* v___x_5751_; lean_object* v___x_5752_; lean_object* v___x_5753_; lean_object* v___x_5754_; lean_object* v___x_5755_; lean_object* v___x_5756_; lean_object* v___x_5757_; lean_object* v___x_5758_; lean_object* v___y_5760_; lean_object* v___x_5768_; uint8_t v___x_5769_; 
v___x_5737_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__0));
v___x_5738_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_name_5712_, v___x_5708_);
v___x_5739_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_5739_, 0, v___x_5738_);
v___x_5740_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5740_, 0, v___x_5737_);
lean_ctor_set(v___x_5740_, 1, v___x_5739_);
v___x_5741_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__1));
v___x_5742_ = lp_leanfran_x2dcpp_Leanfran_Embed_Status_name(v_status_5713_);
v___x_5743_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_5743_, 0, v___x_5742_);
v___x_5744_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5744_, 0, v___x_5741_);
lean_ctor_set(v___x_5744_, 1, v___x_5743_);
v___x_5745_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__2));
v___x_5746_ = l_Lean_JsonNumber_fromNat(v_line_5716_);
v___x_5747_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_5747_, 0, v___x_5746_);
v___x_5748_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5748_, 0, v___x_5745_);
lean_ctor_set(v___x_5748_, 1, v___x_5747_);
v___x_5749_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonJudgement___lam__0___closed__0));
v___x_5750_ = l_Lean_JsonNumber_fromNat(v_column_5717_);
v___x_5751_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_5751_, 0, v___x_5750_);
v___x_5752_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5752_, 0, v___x_5749_);
lean_ctor_set(v___x_5752_, 1, v___x_5751_);
v___x_5753_ = lean_box(0);
v___x_5754_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5754_, 0, v___x_5752_);
lean_ctor_set(v___x_5754_, 1, v___x_5753_);
v___x_5755_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5755_, 0, v___x_5748_);
lean_ctor_set(v___x_5755_, 1, v___x_5754_);
v___x_5756_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5756_, 0, v___x_5744_);
lean_ctor_set(v___x_5756_, 1, v___x_5755_);
v___x_5757_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5757_, 0, v___x_5740_);
lean_ctor_set(v___x_5757_, 1, v___x_5756_);
v___x_5758_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5758_, 0, v___x_5736_);
lean_ctor_set(v___x_5758_, 1, v___x_5757_);
v___x_5768_ = lean_string_utf8_byte_size(v_detail_5714_);
v___x_5769_ = lean_nat_dec_eq(v___x_5768_, v___x_5722_);
if (v___x_5769_ == 0)
{
lean_object* v___x_5770_; lean_object* v___x_5771_; lean_object* v___x_5772_; lean_object* v___x_5773_; 
v___x_5770_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__4));
v___x_5771_ = lean_alloc_ctor(3, 1, 0);
lean_ctor_set(v___x_5771_, 0, v_detail_5714_);
v___x_5772_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5772_, 0, v___x_5770_);
lean_ctor_set(v___x_5772_, 1, v___x_5771_);
v___x_5773_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5773_, 0, v___x_5772_);
lean_ctor_set(v___x_5773_, 1, v___x_5753_);
v___y_5760_ = v___x_5773_;
goto v___jp_5759_;
}
else
{
lean_dec_ref(v_detail_5714_);
v___y_5760_ = v___x_5753_;
goto v___jp_5759_;
}
v___jp_5759_:
{
lean_object* v___x_5761_; lean_object* v___x_5762_; uint8_t v___x_5763_; 
v___x_5761_ = l_List_appendTR___redArg(v___x_5758_, v___y_5760_);
v___x_5762_ = lean_array_get_size(v_axioms_5715_);
v___x_5763_ = lean_nat_dec_eq(v___x_5762_, v___x_5722_);
if (v___x_5763_ == 0)
{
lean_object* v___x_5764_; lean_object* v___x_5765_; lean_object* v___x_5766_; lean_object* v___x_5767_; 
v___x_5764_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_instToJsonTheoremJudgement___lam__0___closed__3));
v___x_5765_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Lean_Array_toJson___at___00Leanfran_Module_printSummaries_spec__4_spec__6(v_axioms_5715_);
v___x_5766_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_5766_, 0, v___x_5764_);
lean_ctor_set(v___x_5766_, 1, v___x_5765_);
v___x_5767_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_5767_, 0, v___x_5766_);
lean_ctor_set(v___x_5767_, 1, v___x_5753_);
v___y_5725_ = v___x_5761_;
v___y_5726_ = v___x_5767_;
goto v___jp_5724_;
}
else
{
lean_dec_ref(v_axioms_5715_);
v___y_5725_ = v___x_5761_;
v___y_5726_ = v___x_5753_;
goto v___jp_5724_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1___boxed(lean_object* v_sz_5776_, lean_object* v_i_5777_, lean_object* v_bs_5778_){
_start:
{
size_t v_sz_boxed_5779_; size_t v_i_boxed_5780_; lean_object* v_res_5781_; 
v_sz_boxed_5779_ = lean_unbox_usize(v_sz_5776_);
lean_dec(v_sz_5776_);
v_i_boxed_5780_ = lean_unbox_usize(v_i_5777_);
lean_dec(v_i_5777_);
v_res_5781_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1(v_sz_boxed_5779_, v_i_boxed_5780_, v_bs_5778_);
return v_res_5781_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1(lean_object* v_a_5782_){
_start:
{
size_t v_sz_5783_; size_t v___x_5784_; lean_object* v___x_5785_; lean_object* v___x_5786_; 
v_sz_5783_ = lean_array_size(v_a_5782_);
v___x_5784_ = ((size_t)0ULL);
v___x_5785_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1_spec__1(v_sz_5783_, v___x_5784_, v_a_5782_);
v___x_5786_ = lean_alloc_ctor(4, 1, 0);
lean_ctor_set(v___x_5786_, 0, v___x_5785_);
return v___x_5786_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0(lean_object* v_as_5787_, size_t v_sz_5788_, size_t v_i_5789_, lean_object* v_b_5790_){
_start:
{
uint8_t v___x_5792_; 
v___x_5792_ = lean_usize_dec_lt(v_i_5789_, v_sz_5788_);
if (v___x_5792_ == 0)
{
lean_object* v___x_5793_; 
v___x_5793_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_5793_, 0, v_b_5790_);
return v___x_5793_;
}
else
{
lean_object* v___x_5794_; lean_object* v_a_5795_; lean_object* v___x_5796_; lean_object* v___x_5797_; 
v___x_5794_ = lean_box(0);
v_a_5795_ = lean_array_uget_borrowed(v_as_5787_, v_i_5789_);
lean_inc(v_a_5795_);
v___x_5796_ = lp_leanfran_x2dcpp_Leanfran_Check_TheoremJudgement_text(v_a_5795_);
v___x_5797_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_5796_);
if (lean_obj_tag(v___x_5797_) == 0)
{
size_t v___x_5798_; size_t v___x_5799_; 
lean_dec_ref_known(v___x_5797_, 1);
v___x_5798_ = ((size_t)1ULL);
v___x_5799_ = lean_usize_add(v_i_5789_, v___x_5798_);
v_i_5789_ = v___x_5799_;
v_b_5790_ = v___x_5794_;
goto _start;
}
else
{
return v___x_5797_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0___boxed(lean_object* v_as_5801_, lean_object* v_sz_5802_, lean_object* v_i_5803_, lean_object* v_b_5804_, lean_object* v___y_5805_){
_start:
{
size_t v_sz_boxed_5806_; size_t v_i_boxed_5807_; lean_object* v_res_5808_; 
v_sz_boxed_5806_ = lean_unbox_usize(v_sz_5802_);
lean_dec(v_sz_5802_);
v_i_boxed_5807_ = lean_unbox_usize(v_i_5803_);
lean_dec(v_i_5803_);
v_res_5808_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0(v_as_5801_, v_sz_boxed_5806_, v_i_boxed_5807_, v_b_5804_);
lean_dec_ref(v_as_5801_);
return v_res_5808_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1(void){
_start:
{
uint32_t v___x_5814_; lean_object* v___x_5815_; 
v___x_5814_ = 1;
v___x_5815_ = lean_box_uint32(v___x_5814_);
return v___x_5815_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems(lean_object* v_lang_5816_, lean_object* v_policy_5817_, lean_object* v_parsed_5818_){
_start:
{
lean_object* v___x_5820_; 
v___x_5820_ = lp_leanfran_x2dcpp_Leanfran_Check_moduleNames(v_parsed_5818_);
if (lean_obj_tag(v___x_5820_) == 0)
{
lean_object* v_a_5821_; lean_object* v___x_5822_; lean_object* v___x_5823_; lean_object* v___x_5824_; lean_object* v___x_5825_; lean_object* v___x_5826_; 
lean_dec_ref(v_policy_5817_);
v_a_5821_ = lean_ctor_get(v___x_5820_, 0);
lean_inc(v_a_5821_);
lean_dec_ref_known(v___x_5820_, 1);
v___x_5822_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_run___closed__0));
v___x_5823_ = lean_string_append(v___x_5822_, v_lang_5816_);
v___x_5824_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__0));
v___x_5825_ = lean_string_append(v___x_5823_, v___x_5824_);
v___x_5826_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_5825_, v_a_5821_);
lean_dec(v_a_5821_);
lean_dec_ref(v___x_5825_);
return v___x_5826_;
}
else
{
lean_object* v_a_5827_; lean_object* v___x_5828_; lean_object* v___x_5829_; size_t v_sz_5830_; size_t v___x_5831_; lean_object* v___x_5832_; lean_object* v___x_5833_; lean_object* v___x_5834_; 
v_a_5827_ = lean_ctor_get(v___x_5820_, 0);
lean_inc(v_a_5827_);
lean_dec_ref_known(v___x_5820_, 1);
v___x_5828_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_options___closed__12));
v___x_5829_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_5818_, v___x_5828_);
v_sz_5830_ = lean_array_size(v___x_5829_);
v___x_5831_ = ((size_t)0ULL);
v___x_5832_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_runJobs_spec__1(v_sz_5830_, v___x_5831_, v___x_5829_);
v___x_5833_ = lean_box(0);
v___x_5834_ = lp_leanfran_x2dcpp_Leanfran_Check_judgeTheorems(v_policy_5817_, v_a_5827_, v___x_5832_, v___x_5833_);
lean_dec(v_a_5827_);
if (lean_obj_tag(v___x_5834_) == 0)
{
lean_object* v_a_5835_; lean_object* v___x_5837_; uint8_t v_isShared_5838_; uint8_t v_isSharedCheck_5882_; 
v_a_5835_ = lean_ctor_get(v___x_5834_, 0);
v_isSharedCheck_5882_ = !lean_is_exclusive(v___x_5834_);
if (v_isSharedCheck_5882_ == 0)
{
v___x_5837_ = v___x_5834_;
v_isShared_5838_ = v_isSharedCheck_5882_;
goto v_resetjp_5836_;
}
else
{
lean_inc(v_a_5835_);
lean_dec(v___x_5834_);
v___x_5837_ = lean_box(0);
v_isShared_5838_ = v_isSharedCheck_5882_;
goto v_resetjp_5836_;
}
v_resetjp_5836_:
{
if (lean_obj_tag(v_a_5835_) == 0)
{
lean_object* v_a_5839_; uint32_t v___x_5840_; lean_object* v___x_5841_; lean_object* v___x_5842_; 
lean_del_object(v___x_5837_);
v_a_5839_ = lean_ctor_get(v_a_5835_, 0);
lean_inc(v_a_5839_);
lean_dec_ref_known(v_a_5835_, 1);
v___x_5840_ = 254;
v___x_5841_ = lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(v_a_5839_);
v___x_5842_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_5840_, v___x_5841_);
lean_dec_ref(v___x_5841_);
return v___x_5842_;
}
else
{
lean_object* v_a_5843_; lean_object* v___x_5856_; lean_object* v___x_5857_; lean_object* v___x_5858_; uint8_t v___x_5859_; 
v_a_5843_ = lean_ctor_get(v_a_5835_, 0);
lean_inc(v_a_5843_);
lean_dec_ref_known(v_a_5835_, 1);
v___x_5856_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__1));
v___x_5857_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_5818_, v___x_5856_);
v___x_5858_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___closed__3));
v___x_5859_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Module_instBEqCommon_beq_spec__3(v___x_5857_, v___x_5858_);
lean_dec(v___x_5857_);
if (v___x_5859_ == 0)
{
lean_object* v___x_5860_; size_t v_sz_5861_; lean_object* v___x_5862_; 
v___x_5860_ = lean_box(0);
v_sz_5861_ = lean_array_size(v_a_5843_);
v___x_5862_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Check_runTheorems_spec__0(v_a_5843_, v_sz_5861_, v___x_5831_, v___x_5860_);
if (lean_obj_tag(v___x_5862_) == 0)
{
lean_dec_ref_known(v___x_5862_, 1);
goto v___jp_5844_;
}
else
{
lean_object* v_a_5863_; lean_object* v___x_5865_; uint8_t v_isShared_5866_; uint8_t v_isSharedCheck_5870_; 
lean_dec(v_a_5843_);
lean_del_object(v___x_5837_);
v_a_5863_ = lean_ctor_get(v___x_5862_, 0);
v_isSharedCheck_5870_ = !lean_is_exclusive(v___x_5862_);
if (v_isSharedCheck_5870_ == 0)
{
v___x_5865_ = v___x_5862_;
v_isShared_5866_ = v_isSharedCheck_5870_;
goto v_resetjp_5864_;
}
else
{
lean_inc(v_a_5863_);
lean_dec(v___x_5862_);
v___x_5865_ = lean_box(0);
v_isShared_5866_ = v_isSharedCheck_5870_;
goto v_resetjp_5864_;
}
v_resetjp_5864_:
{
lean_object* v___x_5868_; 
if (v_isShared_5866_ == 0)
{
v___x_5868_ = v___x_5865_;
goto v_reusejp_5867_;
}
else
{
lean_object* v_reuseFailAlloc_5869_; 
v_reuseFailAlloc_5869_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5869_, 0, v_a_5863_);
v___x_5868_ = v_reuseFailAlloc_5869_;
goto v_reusejp_5867_;
}
v_reusejp_5867_:
{
return v___x_5868_;
}
}
}
}
else
{
lean_object* v___x_5871_; lean_object* v___x_5872_; lean_object* v___x_5873_; 
lean_inc(v_a_5843_);
v___x_5871_ = lp_leanfran_x2dcpp_Lean_Array_toJson___at___00Leanfran_Check_runTheorems_spec__1(v_a_5843_);
v___x_5872_ = l_Lean_Json_compress(v___x_5871_);
v___x_5873_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_5872_);
if (lean_obj_tag(v___x_5873_) == 0)
{
lean_dec_ref_known(v___x_5873_, 1);
goto v___jp_5844_;
}
else
{
lean_object* v_a_5874_; lean_object* v___x_5876_; uint8_t v_isShared_5877_; uint8_t v_isSharedCheck_5881_; 
lean_dec(v_a_5843_);
lean_del_object(v___x_5837_);
v_a_5874_ = lean_ctor_get(v___x_5873_, 0);
v_isSharedCheck_5881_ = !lean_is_exclusive(v___x_5873_);
if (v_isSharedCheck_5881_ == 0)
{
v___x_5876_ = v___x_5873_;
v_isShared_5877_ = v_isSharedCheck_5881_;
goto v_resetjp_5875_;
}
else
{
lean_inc(v_a_5874_);
lean_dec(v___x_5873_);
v___x_5876_ = lean_box(0);
v_isShared_5877_ = v_isSharedCheck_5881_;
goto v_resetjp_5875_;
}
v_resetjp_5875_:
{
lean_object* v___x_5879_; 
if (v_isShared_5877_ == 0)
{
v___x_5879_ = v___x_5876_;
goto v_reusejp_5878_;
}
else
{
lean_object* v_reuseFailAlloc_5880_; 
v_reuseFailAlloc_5880_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5880_, 0, v_a_5874_);
v___x_5879_ = v_reuseFailAlloc_5880_;
goto v_reusejp_5878_;
}
v_reusejp_5878_:
{
return v___x_5879_;
}
}
}
}
v___jp_5844_:
{
lean_object* v___x_5845_; lean_object* v___x_5846_; uint8_t v___x_5847_; 
v___x_5845_ = lean_array_get_size(v_a_5843_);
lean_dec(v_a_5843_);
v___x_5846_ = lean_unsigned_to_nat(0u);
v___x_5847_ = lean_nat_dec_eq(v___x_5845_, v___x_5846_);
if (v___x_5847_ == 0)
{
lean_object* v___x_5848_; lean_object* v___x_5850_; 
v___x_5848_ = lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1;
if (v_isShared_5838_ == 0)
{
lean_ctor_set(v___x_5837_, 0, v___x_5848_);
v___x_5850_ = v___x_5837_;
goto v_reusejp_5849_;
}
else
{
lean_object* v_reuseFailAlloc_5851_; 
v_reuseFailAlloc_5851_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5851_, 0, v___x_5848_);
v___x_5850_ = v_reuseFailAlloc_5851_;
goto v_reusejp_5849_;
}
v_reusejp_5849_:
{
return v___x_5850_;
}
}
else
{
lean_object* v___x_5852_; lean_object* v___x_5854_; 
v___x_5852_ = lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1;
if (v_isShared_5838_ == 0)
{
lean_ctor_set(v___x_5837_, 0, v___x_5852_);
v___x_5854_ = v___x_5837_;
goto v_reusejp_5853_;
}
else
{
lean_object* v_reuseFailAlloc_5855_; 
v_reuseFailAlloc_5855_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5855_, 0, v___x_5852_);
v___x_5854_ = v_reuseFailAlloc_5855_;
goto v_reusejp_5853_;
}
v_reusejp_5853_:
{
return v___x_5854_;
}
}
}
}
}
}
else
{
lean_object* v_a_5883_; lean_object* v___x_5885_; uint8_t v_isShared_5886_; uint8_t v_isSharedCheck_5890_; 
v_a_5883_ = lean_ctor_get(v___x_5834_, 0);
v_isSharedCheck_5890_ = !lean_is_exclusive(v___x_5834_);
if (v_isSharedCheck_5890_ == 0)
{
v___x_5885_ = v___x_5834_;
v_isShared_5886_ = v_isSharedCheck_5890_;
goto v_resetjp_5884_;
}
else
{
lean_inc(v_a_5883_);
lean_dec(v___x_5834_);
v___x_5885_ = lean_box(0);
v_isShared_5886_ = v_isSharedCheck_5890_;
goto v_resetjp_5884_;
}
v_resetjp_5884_:
{
lean_object* v___x_5888_; 
if (v_isShared_5886_ == 0)
{
v___x_5888_ = v___x_5885_;
goto v_reusejp_5887_;
}
else
{
lean_object* v_reuseFailAlloc_5889_; 
v_reuseFailAlloc_5889_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_5889_, 0, v_a_5883_);
v___x_5888_ = v_reuseFailAlloc_5889_;
goto v_reusejp_5887_;
}
v_reusejp_5887_:
{
return v___x_5888_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed(lean_object* v_lang_5891_, lean_object* v_policy_5892_, lean_object* v_parsed_5893_, lean_object* v_a_5894_){
_start:
{
lean_object* v_res_5895_; 
v_res_5895_ = lp_leanfran_x2dcpp_Leanfran_Check_runTheorems(v_lang_5891_, v_policy_5892_, v_parsed_5893_);
lean_dec_ref(v_parsed_5893_);
lean_dec_ref(v_lang_5891_);
return v_res_5895_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand(lean_object* v_lang_5935_, lean_object* v_policy_5936_){
_start:
{
lean_object* v___x_5937_; lean_object* v___x_5938_; lean_object* v___x_5939_; lean_object* v___x_5940_; lean_object* v___x_5941_; lean_object* v___x_5942_; 
v___x_5937_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__0));
v___x_5938_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__1));
v___x_5939_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__10));
v___x_5940_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_theoremsCommand___closed__11));
v___x_5941_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed), 4, 2);
lean_closure_set(v___x_5941_, 0, v_lang_5935_);
lean_closure_set(v___x_5941_, 1, v_policy_5936_);
v___x_5942_ = lean_alloc_ctor(0, 5, 0);
lean_ctor_set(v___x_5942_, 0, v___x_5937_);
lean_ctor_set(v___x_5942_, 1, v___x_5938_);
lean_ctor_set(v___x_5942_, 2, v___x_5939_);
lean_ctor_set(v___x_5942_, 3, v___x_5940_);
lean_ctor_set(v___x_5942_, 4, v___x_5941_);
return v___x_5942_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Compiler_ImplementedByAttr(uint8_t builtin);
lean_object* initialize_Lean_Compiler_Old(uint8_t builtin);
lean_object* initialize_Lean_Elab_Term(uint8_t builtin);
lean_object* initialize_Lean_Meta_Instances(uint8_t builtin);
lean_object* initialize_Lean_Replay(uint8_t builtin);
lean_object* initialize_Lean_Util_CollectAxioms(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Check_Rejected(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Check_Syntax(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Job(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Run(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_SearchPath(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Check(uint8_t builtin) {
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
res = initialize_Lean_Compiler_ImplementedByAttr(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Compiler_Old(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Elab_Term(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Meta_Instances(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Replay(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Util_CollectAxioms(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Check_Rejected(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Check_Syntax(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Types(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_Job(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_Run(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Module_SearchPath(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__1);
lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2 = _init_lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_readRefs___boxed__const__2);
lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_check___boxed__const__1);
lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default = _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement_default);
lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement = _init_lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_instInhabitedTheoremJudgement);
lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Check_runTheorems___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
