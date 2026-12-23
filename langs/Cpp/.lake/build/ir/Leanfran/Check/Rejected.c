// Lean compiler output
// Module: Leanfran.Check.Rejected
// Imports: public import Init public meta import Init public import Lean.Elab.Frontend public import Lean.Util.Path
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
lean_object* lean_enable_initializer_execution();
lean_object* l_Lean_Name_mkStr1(lean_object*);
uint8_t l_Lean_Expr_isAppOf(lean_object*, lean_object*);
uint8_t l_Lean_Expr_isSyntheticSorry(lean_object*);
lean_object* lean_find_expr(lean_object*, lean_object*);
uint8_t l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(lean_object*, lean_object*);
lean_object* l_Lean_NameSet_insert(lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdxFor_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Environment_header(lean_object*);
lean_object* l_Lean_EnvironmentHeader_moduleNames(lean_object*);
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Environment_find_x3f(lean_object*, lean_object*, uint8_t);
lean_object* l_Lean_ConstantInfo_getUsedConstantsAsSet(lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_Lean_ConstantInfo_type(lean_object*);
lean_object* l_Lean_ConstantInfo_value_x3f(lean_object*, uint8_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
extern lean_object* l_Lean_searchPathRef;
lean_object* lean_st_ref_get(lean_object*);
lean_object* l_Lean_SearchPath_findWithExt(lean_object*, lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_Lean_Parser_mkInputContext___redArg(lean_object*, lean_object*, uint8_t, lean_object*);
lean_object* l_Lean_Parser_parseHeader(lean_object*);
uint8_t l_Lean_Elab_HeaderSyntax_isModule(lean_object*);
extern lean_object* l_Lean_Options_empty;
lean_object* l_Lean_Elab_HeaderSyntax_startPos(lean_object*);
lean_object* l_Lean_Elab_HeaderSyntax_imports(lean_object*, uint8_t);
lean_object* l_Lean_Elab_processHeaderCore(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, uint32_t, lean_object*, uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint8_t l_Lean_MessageLog_hasErrors(lean_object*);
lean_object* l_Lean_Elab_Command_mkState(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Elab_IO_processCommands(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_writeModule(lean_object*, lean_object*, uint8_t);
lean_object* l_System_FilePath_parent(lean_object*);
lean_object* l_IO_FS_createDirAll(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe();
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "olean"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "sorryAx"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__0_value),LEAN_SCALAR_PTR_LITERAL(196, 190, 164, 146, 38, 179, 69, 72)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__1_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___boxed(lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___boxed, .m_arity = 1, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_hasError(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_hasError___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe(){
_start:
{
lean_object* v___x_2_; lean_object* v___x_3_; 
v___x_2_ = lean_enable_initializer_execution();
v___x_3_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_3_, 0, v___x_2_);
return v___x_3_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe___boxed(lean_object* v_a_4_){
_start:
{
lean_object* v_res_5_; 
v_res_5_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe();
return v_res_5_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate(lean_object* v_m_9_){
_start:
{
lean_object* v___x_11_; lean_object* v___x_12_; lean_object* v_name_13_; lean_object* v_file_14_; lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v_a_17_; lean_object* v___x_19_; uint8_t v_isShared_20_; uint8_t v_isSharedCheck_152_; 
v___x_11_ = l_Lean_searchPathRef;
v___x_12_ = lean_st_ref_get(v___x_11_);
v_name_13_ = lean_ctor_get(v_m_9_, 0);
lean_inc_n(v_name_13_, 2);
v_file_14_ = lean_ctor_get(v_m_9_, 1);
lean_inc_ref(v_file_14_);
lean_dec_ref(v_m_9_);
v___x_15_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__0));
v___x_16_ = l_Lean_SearchPath_findWithExt(v___x_12_, v___x_15_, v_name_13_);
v_a_17_ = lean_ctor_get(v___x_16_, 0);
v_isSharedCheck_152_ = !lean_is_exclusive(v___x_16_);
if (v_isSharedCheck_152_ == 0)
{
v___x_19_ = v___x_16_;
v_isShared_20_ = v_isSharedCheck_152_;
goto v_resetjp_18_;
}
else
{
lean_inc(v_a_17_);
lean_dec(v___x_16_);
v___x_19_ = lean_box(0);
v_isShared_20_ = v_isSharedCheck_152_;
goto v_resetjp_18_;
}
v_resetjp_18_:
{
if (lean_obj_tag(v_a_17_) == 1)
{
lean_object* v_val_21_; lean_object* v___x_23_; uint8_t v_isShared_24_; uint8_t v_isSharedCheck_146_; 
lean_del_object(v___x_19_);
v_val_21_ = lean_ctor_get(v_a_17_, 0);
v_isSharedCheck_146_ = !lean_is_exclusive(v_a_17_);
if (v_isSharedCheck_146_ == 0)
{
v___x_23_ = v_a_17_;
v_isShared_24_ = v_isSharedCheck_146_;
goto v_resetjp_22_;
}
else
{
lean_inc(v_val_21_);
lean_dec(v_a_17_);
v___x_23_ = lean_box(0);
v_isShared_24_ = v_isSharedCheck_146_;
goto v_resetjp_22_;
}
v_resetjp_22_:
{
lean_object* v___x_25_; 
v___x_25_ = l_IO_FS_readFile(v_file_14_);
if (lean_obj_tag(v___x_25_) == 0)
{
lean_object* v_a_26_; uint8_t v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; 
v_a_26_ = lean_ctor_get(v___x_25_, 0);
lean_inc(v_a_26_);
lean_dec_ref_known(v___x_25_, 1);
v___x_27_ = 1;
v___x_28_ = lean_string_utf8_byte_size(v_a_26_);
v___x_29_ = l_Lean_Parser_mkInputContext___redArg(v_a_26_, v_file_14_, v___x_27_, v___x_28_);
lean_inc_ref(v___x_29_);
v___x_30_ = l_Lean_Parser_parseHeader(v___x_29_);
if (lean_obj_tag(v___x_30_) == 0)
{
lean_object* v_a_31_; lean_object* v___x_33_; uint8_t v_isShared_34_; uint8_t v_isSharedCheck_129_; 
v_a_31_ = lean_ctor_get(v___x_30_, 0);
v_isSharedCheck_129_ = !lean_is_exclusive(v___x_30_);
if (v_isSharedCheck_129_ == 0)
{
v___x_33_ = v___x_30_;
v_isShared_34_ = v_isSharedCheck_129_;
goto v_resetjp_32_;
}
else
{
lean_inc(v_a_31_);
lean_dec(v___x_30_);
v___x_33_ = lean_box(0);
v_isShared_34_ = v_isSharedCheck_129_;
goto v_resetjp_32_;
}
v_resetjp_32_:
{
lean_object* v_snd_35_; lean_object* v_fst_36_; lean_object* v_fst_37_; lean_object* v_snd_38_; uint8_t v___x_39_; 
v_snd_35_ = lean_ctor_get(v_a_31_, 1);
lean_inc(v_snd_35_);
v_fst_36_ = lean_ctor_get(v_a_31_, 0);
lean_inc(v_fst_36_);
lean_dec(v_a_31_);
v_fst_37_ = lean_ctor_get(v_snd_35_, 0);
lean_inc(v_fst_37_);
v_snd_38_ = lean_ctor_get(v_snd_35_, 1);
lean_inc(v_snd_38_);
lean_dec(v_snd_35_);
v___x_39_ = l_Lean_Elab_HeaderSyntax_isModule(v_fst_36_);
if (v___x_39_ == 0)
{
lean_object* v___x_40_; 
lean_del_object(v___x_33_);
v___x_40_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe();
if (lean_obj_tag(v___x_40_) == 0)
{
lean_object* v___x_41_; uint32_t v___x_42_; lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; lean_object* v___x_46_; lean_object* v___x_47_; lean_object* v___x_49_; 
lean_dec_ref_known(v___x_40_, 1);
v___x_41_ = l_Lean_Options_empty;
v___x_42_ = 0;
v___x_43_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___closed__1));
v___x_44_ = l_Lean_Elab_HeaderSyntax_startPos(v_fst_36_);
lean_inc(v_fst_36_);
v___x_45_ = l_Lean_Elab_HeaderSyntax_imports(v_fst_36_, v___x_27_);
v___x_46_ = lean_box(0);
v___x_47_ = lean_box(1);
if (v_isShared_24_ == 0)
{
lean_ctor_set(v___x_23_, 0, v_fst_36_);
v___x_49_ = v___x_23_;
goto v_reusejp_48_;
}
else
{
lean_object* v_reuseFailAlloc_115_; 
v_reuseFailAlloc_115_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_115_, 0, v_fst_36_);
v___x_49_ = v_reuseFailAlloc_115_;
goto v_reusejp_48_;
}
v_reusejp_48_:
{
lean_object* v___x_50_; 
lean_inc_ref(v___x_29_);
v___x_50_ = l_Lean_Elab_processHeaderCore(v___x_44_, v___x_45_, v___x_39_, v___x_41_, v_snd_38_, v___x_29_, v___x_42_, v___x_43_, v___x_39_, v_name_13_, v___x_46_, v___x_47_, v___x_49_, v___x_46_);
if (lean_obj_tag(v___x_50_) == 0)
{
lean_object* v_a_51_; lean_object* v___x_53_; uint8_t v_isShared_54_; uint8_t v_isSharedCheck_106_; 
v_a_51_ = lean_ctor_get(v___x_50_, 0);
v_isSharedCheck_106_ = !lean_is_exclusive(v___x_50_);
if (v_isSharedCheck_106_ == 0)
{
v___x_53_ = v___x_50_;
v_isShared_54_ = v_isSharedCheck_106_;
goto v_resetjp_52_;
}
else
{
lean_inc(v_a_51_);
lean_dec(v___x_50_);
v___x_53_ = lean_box(0);
v_isShared_54_ = v_isSharedCheck_106_;
goto v_resetjp_52_;
}
v_resetjp_52_:
{
lean_object* v_fst_55_; lean_object* v_snd_56_; uint8_t v___x_57_; 
v_fst_55_ = lean_ctor_get(v_a_51_, 0);
lean_inc(v_fst_55_);
v_snd_56_ = lean_ctor_get(v_a_51_, 1);
lean_inc(v_snd_56_);
lean_dec(v_a_51_);
v___x_57_ = l_Lean_MessageLog_hasErrors(v_snd_56_);
if (v___x_57_ == 0)
{
lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v_a_60_; lean_object* v___x_91_; 
lean_del_object(v___x_53_);
v___x_58_ = l_Lean_Elab_Command_mkState(v_fst_55_, v_snd_56_, v___x_41_);
v___x_59_ = l_Lean_Elab_IO_processCommands(v___x_29_, v_fst_37_, v___x_58_);
v_a_60_ = lean_ctor_get(v___x_59_, 0);
lean_inc(v_a_60_);
lean_dec_ref(v___x_59_);
lean_inc(v_val_21_);
v___x_91_ = l_System_FilePath_parent(v_val_21_);
if (lean_obj_tag(v___x_91_) == 1)
{
lean_object* v_val_92_; lean_object* v___x_93_; 
v_val_92_ = lean_ctor_get(v___x_91_, 0);
lean_inc(v_val_92_);
lean_dec_ref_known(v___x_91_, 1);
v___x_93_ = l_IO_FS_createDirAll(v_val_92_);
if (lean_obj_tag(v___x_93_) == 0)
{
lean_dec_ref_known(v___x_93_, 1);
goto v___jp_61_;
}
else
{
lean_object* v_a_94_; lean_object* v___x_96_; uint8_t v_isShared_97_; uint8_t v_isSharedCheck_101_; 
lean_dec(v_a_60_);
lean_dec(v_val_21_);
v_a_94_ = lean_ctor_get(v___x_93_, 0);
v_isSharedCheck_101_ = !lean_is_exclusive(v___x_93_);
if (v_isSharedCheck_101_ == 0)
{
v___x_96_ = v___x_93_;
v_isShared_97_ = v_isSharedCheck_101_;
goto v_resetjp_95_;
}
else
{
lean_inc(v_a_94_);
lean_dec(v___x_93_);
v___x_96_ = lean_box(0);
v_isShared_97_ = v_isSharedCheck_101_;
goto v_resetjp_95_;
}
v_resetjp_95_:
{
lean_object* v___x_99_; 
if (v_isShared_97_ == 0)
{
v___x_99_ = v___x_96_;
goto v_reusejp_98_;
}
else
{
lean_object* v_reuseFailAlloc_100_; 
v_reuseFailAlloc_100_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_100_, 0, v_a_94_);
v___x_99_ = v_reuseFailAlloc_100_;
goto v_reusejp_98_;
}
v_reusejp_98_:
{
return v___x_99_;
}
}
}
}
else
{
lean_dec(v___x_91_);
goto v___jp_61_;
}
v___jp_61_:
{
lean_object* v_commandState_62_; lean_object* v_env_63_; lean_object* v___x_64_; 
v_commandState_62_ = lean_ctor_get(v_a_60_, 0);
lean_inc_ref(v_commandState_62_);
lean_dec(v_a_60_);
v_env_63_ = lean_ctor_get(v_commandState_62_, 0);
lean_inc_ref(v_env_63_);
lean_dec_ref(v_commandState_62_);
v___x_64_ = l_Lean_writeModule(v_env_63_, v_val_21_, v___x_27_);
if (lean_obj_tag(v___x_64_) == 0)
{
lean_object* v___x_65_; 
lean_dec_ref_known(v___x_64_, 1);
v___x_65_ = lp_leanfran_x2dcpp___private_Leanfran_Check_Rejected_0__Leanfran_Check_allowInitializersUnsafe();
if (lean_obj_tag(v___x_65_) == 0)
{
lean_object* v___x_67_; uint8_t v_isShared_68_; uint8_t v_isSharedCheck_73_; 
v_isSharedCheck_73_ = !lean_is_exclusive(v___x_65_);
if (v_isSharedCheck_73_ == 0)
{
lean_object* v_unused_74_; 
v_unused_74_ = lean_ctor_get(v___x_65_, 0);
lean_dec(v_unused_74_);
v___x_67_ = v___x_65_;
v_isShared_68_ = v_isSharedCheck_73_;
goto v_resetjp_66_;
}
else
{
lean_dec(v___x_65_);
v___x_67_ = lean_box(0);
v_isShared_68_ = v_isSharedCheck_73_;
goto v_resetjp_66_;
}
v_resetjp_66_:
{
lean_object* v___x_69_; lean_object* v___x_71_; 
v___x_69_ = lean_box(v___x_27_);
if (v_isShared_68_ == 0)
{
lean_ctor_set(v___x_67_, 0, v___x_69_);
v___x_71_ = v___x_67_;
goto v_reusejp_70_;
}
else
{
lean_object* v_reuseFailAlloc_72_; 
v_reuseFailAlloc_72_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_72_, 0, v___x_69_);
v___x_71_ = v_reuseFailAlloc_72_;
goto v_reusejp_70_;
}
v_reusejp_70_:
{
return v___x_71_;
}
}
}
else
{
lean_object* v_a_75_; lean_object* v___x_77_; uint8_t v_isShared_78_; uint8_t v_isSharedCheck_82_; 
v_a_75_ = lean_ctor_get(v___x_65_, 0);
v_isSharedCheck_82_ = !lean_is_exclusive(v___x_65_);
if (v_isSharedCheck_82_ == 0)
{
v___x_77_ = v___x_65_;
v_isShared_78_ = v_isSharedCheck_82_;
goto v_resetjp_76_;
}
else
{
lean_inc(v_a_75_);
lean_dec(v___x_65_);
v___x_77_ = lean_box(0);
v_isShared_78_ = v_isSharedCheck_82_;
goto v_resetjp_76_;
}
v_resetjp_76_:
{
lean_object* v___x_80_; 
if (v_isShared_78_ == 0)
{
v___x_80_ = v___x_77_;
goto v_reusejp_79_;
}
else
{
lean_object* v_reuseFailAlloc_81_; 
v_reuseFailAlloc_81_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_81_, 0, v_a_75_);
v___x_80_ = v_reuseFailAlloc_81_;
goto v_reusejp_79_;
}
v_reusejp_79_:
{
return v___x_80_;
}
}
}
}
else
{
lean_object* v_a_83_; lean_object* v___x_85_; uint8_t v_isShared_86_; uint8_t v_isSharedCheck_90_; 
v_a_83_ = lean_ctor_get(v___x_64_, 0);
v_isSharedCheck_90_ = !lean_is_exclusive(v___x_64_);
if (v_isSharedCheck_90_ == 0)
{
v___x_85_ = v___x_64_;
v_isShared_86_ = v_isSharedCheck_90_;
goto v_resetjp_84_;
}
else
{
lean_inc(v_a_83_);
lean_dec(v___x_64_);
v___x_85_ = lean_box(0);
v_isShared_86_ = v_isSharedCheck_90_;
goto v_resetjp_84_;
}
v_resetjp_84_:
{
lean_object* v___x_88_; 
if (v_isShared_86_ == 0)
{
v___x_88_ = v___x_85_;
goto v_reusejp_87_;
}
else
{
lean_object* v_reuseFailAlloc_89_; 
v_reuseFailAlloc_89_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_89_, 0, v_a_83_);
v___x_88_ = v_reuseFailAlloc_89_;
goto v_reusejp_87_;
}
v_reusejp_87_:
{
return v___x_88_;
}
}
}
}
}
else
{
lean_object* v___x_102_; lean_object* v___x_104_; 
lean_dec(v_snd_56_);
lean_dec(v_fst_55_);
lean_dec(v_fst_37_);
lean_dec_ref(v___x_29_);
lean_dec(v_val_21_);
v___x_102_ = lean_box(v___x_39_);
if (v_isShared_54_ == 0)
{
lean_ctor_set(v___x_53_, 0, v___x_102_);
v___x_104_ = v___x_53_;
goto v_reusejp_103_;
}
else
{
lean_object* v_reuseFailAlloc_105_; 
v_reuseFailAlloc_105_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_105_, 0, v___x_102_);
v___x_104_ = v_reuseFailAlloc_105_;
goto v_reusejp_103_;
}
v_reusejp_103_:
{
return v___x_104_;
}
}
}
}
else
{
lean_object* v_a_107_; lean_object* v___x_109_; uint8_t v_isShared_110_; uint8_t v_isSharedCheck_114_; 
lean_dec(v_fst_37_);
lean_dec_ref(v___x_29_);
lean_dec(v_val_21_);
v_a_107_ = lean_ctor_get(v___x_50_, 0);
v_isSharedCheck_114_ = !lean_is_exclusive(v___x_50_);
if (v_isSharedCheck_114_ == 0)
{
v___x_109_ = v___x_50_;
v_isShared_110_ = v_isSharedCheck_114_;
goto v_resetjp_108_;
}
else
{
lean_inc(v_a_107_);
lean_dec(v___x_50_);
v___x_109_ = lean_box(0);
v_isShared_110_ = v_isSharedCheck_114_;
goto v_resetjp_108_;
}
v_resetjp_108_:
{
lean_object* v___x_112_; 
if (v_isShared_110_ == 0)
{
v___x_112_ = v___x_109_;
goto v_reusejp_111_;
}
else
{
lean_object* v_reuseFailAlloc_113_; 
v_reuseFailAlloc_113_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_113_, 0, v_a_107_);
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
}
else
{
lean_object* v_a_116_; lean_object* v___x_118_; uint8_t v_isShared_119_; uint8_t v_isSharedCheck_123_; 
lean_dec(v_snd_38_);
lean_dec(v_fst_37_);
lean_dec(v_fst_36_);
lean_dec_ref(v___x_29_);
lean_del_object(v___x_23_);
lean_dec(v_val_21_);
lean_dec(v_name_13_);
v_a_116_ = lean_ctor_get(v___x_40_, 0);
v_isSharedCheck_123_ = !lean_is_exclusive(v___x_40_);
if (v_isSharedCheck_123_ == 0)
{
v___x_118_ = v___x_40_;
v_isShared_119_ = v_isSharedCheck_123_;
goto v_resetjp_117_;
}
else
{
lean_inc(v_a_116_);
lean_dec(v___x_40_);
v___x_118_ = lean_box(0);
v_isShared_119_ = v_isSharedCheck_123_;
goto v_resetjp_117_;
}
v_resetjp_117_:
{
lean_object* v___x_121_; 
if (v_isShared_119_ == 0)
{
v___x_121_ = v___x_118_;
goto v_reusejp_120_;
}
else
{
lean_object* v_reuseFailAlloc_122_; 
v_reuseFailAlloc_122_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_122_, 0, v_a_116_);
v___x_121_ = v_reuseFailAlloc_122_;
goto v_reusejp_120_;
}
v_reusejp_120_:
{
return v___x_121_;
}
}
}
}
else
{
uint8_t v___x_124_; lean_object* v___x_125_; lean_object* v___x_127_; 
lean_dec(v_snd_38_);
lean_dec(v_fst_37_);
lean_dec(v_fst_36_);
lean_dec_ref(v___x_29_);
lean_del_object(v___x_23_);
lean_dec(v_val_21_);
lean_dec(v_name_13_);
v___x_124_ = 0;
v___x_125_ = lean_box(v___x_124_);
if (v_isShared_34_ == 0)
{
lean_ctor_set(v___x_33_, 0, v___x_125_);
v___x_127_ = v___x_33_;
goto v_reusejp_126_;
}
else
{
lean_object* v_reuseFailAlloc_128_; 
v_reuseFailAlloc_128_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_128_, 0, v___x_125_);
v___x_127_ = v_reuseFailAlloc_128_;
goto v_reusejp_126_;
}
v_reusejp_126_:
{
return v___x_127_;
}
}
}
}
else
{
lean_object* v_a_130_; lean_object* v___x_132_; uint8_t v_isShared_133_; uint8_t v_isSharedCheck_137_; 
lean_dec_ref(v___x_29_);
lean_del_object(v___x_23_);
lean_dec(v_val_21_);
lean_dec(v_name_13_);
v_a_130_ = lean_ctor_get(v___x_30_, 0);
v_isSharedCheck_137_ = !lean_is_exclusive(v___x_30_);
if (v_isSharedCheck_137_ == 0)
{
v___x_132_ = v___x_30_;
v_isShared_133_ = v_isSharedCheck_137_;
goto v_resetjp_131_;
}
else
{
lean_inc(v_a_130_);
lean_dec(v___x_30_);
v___x_132_ = lean_box(0);
v_isShared_133_ = v_isSharedCheck_137_;
goto v_resetjp_131_;
}
v_resetjp_131_:
{
lean_object* v___x_135_; 
if (v_isShared_133_ == 0)
{
v___x_135_ = v___x_132_;
goto v_reusejp_134_;
}
else
{
lean_object* v_reuseFailAlloc_136_; 
v_reuseFailAlloc_136_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_136_, 0, v_a_130_);
v___x_135_ = v_reuseFailAlloc_136_;
goto v_reusejp_134_;
}
v_reusejp_134_:
{
return v___x_135_;
}
}
}
}
else
{
lean_object* v_a_138_; lean_object* v___x_140_; uint8_t v_isShared_141_; uint8_t v_isSharedCheck_145_; 
lean_del_object(v___x_23_);
lean_dec(v_val_21_);
lean_dec_ref(v_file_14_);
lean_dec(v_name_13_);
v_a_138_ = lean_ctor_get(v___x_25_, 0);
v_isSharedCheck_145_ = !lean_is_exclusive(v___x_25_);
if (v_isSharedCheck_145_ == 0)
{
v___x_140_ = v___x_25_;
v_isShared_141_ = v_isSharedCheck_145_;
goto v_resetjp_139_;
}
else
{
lean_inc(v_a_138_);
lean_dec(v___x_25_);
v___x_140_ = lean_box(0);
v_isShared_141_ = v_isSharedCheck_145_;
goto v_resetjp_139_;
}
v_resetjp_139_:
{
lean_object* v___x_143_; 
if (v_isShared_141_ == 0)
{
v___x_143_ = v___x_140_;
goto v_reusejp_142_;
}
else
{
lean_object* v_reuseFailAlloc_144_; 
v_reuseFailAlloc_144_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_144_, 0, v_a_138_);
v___x_143_ = v_reuseFailAlloc_144_;
goto v_reusejp_142_;
}
v_reusejp_142_:
{
return v___x_143_;
}
}
}
}
}
else
{
uint8_t v___x_147_; lean_object* v___x_148_; lean_object* v___x_150_; 
lean_dec(v_a_17_);
lean_dec_ref(v_file_14_);
lean_dec(v_name_13_);
v___x_147_ = 0;
v___x_148_ = lean_box(v___x_147_);
if (v_isShared_20_ == 0)
{
lean_ctor_set(v___x_19_, 0, v___x_148_);
v___x_150_ = v___x_19_;
goto v_reusejp_149_;
}
else
{
lean_object* v_reuseFailAlloc_151_; 
v_reuseFailAlloc_151_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_151_, 0, v___x_148_);
v___x_150_ = v_reuseFailAlloc_151_;
goto v_reusejp_149_;
}
v_reusejp_149_:
{
return v___x_150_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate___boxed(lean_object* v_m_153_, lean_object* v_a_154_){
_start:
{
lean_object* v_res_155_; 
v_res_155_ = lp_leanfran_x2dcpp_Leanfran_Check_RejectedModule_elaborate(v_m_153_);
return v_res_155_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0(lean_object* v_e_159_){
_start:
{
lean_object* v___x_160_; uint8_t v___x_161_; 
v___x_160_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___closed__1));
v___x_161_ = l_Lean_Expr_isAppOf(v_e_159_, v___x_160_);
if (v___x_161_ == 0)
{
return v___x_161_;
}
else
{
uint8_t v___x_162_; 
v___x_162_ = l_Lean_Expr_isSyntheticSorry(v_e_159_);
return v___x_162_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0___boxed(lean_object* v_e_163_){
_start:
{
uint8_t v_res_164_; lean_object* v_r_165_; 
v_res_164_ = lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___lam__0(v_e_163_);
lean_dec_ref(v_e_163_);
v_r_165_ = lean_box(v_res_164_);
return v_r_165_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry(lean_object* v_e_167_){
_start:
{
lean_object* v___f_168_; lean_object* v___x_169_; 
v___f_168_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___closed__0));
v___x_169_ = lean_find_expr(v___f_168_, v_e_167_);
if (lean_obj_tag(v___x_169_) == 0)
{
uint8_t v___x_170_; 
v___x_170_ = 0;
return v___x_170_;
}
else
{
uint8_t v___x_171_; 
lean_dec_ref_known(v___x_169_, 1);
v___x_171_ = 1;
return v___x_171_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry___boxed(lean_object* v_e_172_){
_start:
{
uint8_t v_res_173_; lean_object* v_r_174_; 
v_res_173_ = lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry(v_e_172_);
lean_dec_ref(v_e_172_);
v_r_174_ = lean_box(v_res_173_);
return v_r_174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(lean_object* v_init_175_, lean_object* v_x_176_){
_start:
{
if (lean_obj_tag(v_x_176_) == 0)
{
lean_object* v_k_177_; lean_object* v_l_178_; lean_object* v_r_179_; lean_object* v___x_180_; lean_object* v___x_181_; 
v_k_177_ = lean_ctor_get(v_x_176_, 1);
v_l_178_ = lean_ctor_get(v_x_176_, 3);
v_r_179_ = lean_ctor_get(v_x_176_, 4);
v___x_180_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(v_init_175_, v_r_179_);
lean_inc(v_k_177_);
v___x_181_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_181_, 0, v_k_177_);
lean_ctor_set(v___x_181_, 1, v___x_180_);
v_init_175_ = v___x_181_;
v_x_176_ = v_l_178_;
goto _start;
}
else
{
return v_init_175_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0___boxed(lean_object* v_init_183_, lean_object* v_x_184_){
_start:
{
lean_object* v_res_185_; 
v_res_185_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(v_init_183_, v_x_184_);
lean_dec(v_x_184_);
return v_res_185_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg(lean_object* v_env_186_, lean_object* v_modules_187_, lean_object* v_a_188_){
_start:
{
lean_object* v_snd_189_; lean_object* v___x_191_; uint8_t v_isShared_192_; uint8_t v_isSharedCheck_278_; 
v_snd_189_ = lean_ctor_get(v_a_188_, 1);
v_isSharedCheck_278_ = !lean_is_exclusive(v_a_188_);
if (v_isSharedCheck_278_ == 0)
{
lean_object* v_unused_279_; 
v_unused_279_ = lean_ctor_get(v_a_188_, 0);
lean_dec(v_unused_279_);
v___x_191_ = v_a_188_;
v_isShared_192_ = v_isSharedCheck_278_;
goto v_resetjp_190_;
}
else
{
lean_inc(v_snd_189_);
lean_dec(v_a_188_);
v___x_191_ = lean_box(0);
v_isShared_192_ = v_isSharedCheck_278_;
goto v_resetjp_190_;
}
v_resetjp_190_:
{
lean_object* v_fst_193_; lean_object* v_snd_194_; lean_object* v___x_196_; uint8_t v_isShared_197_; uint8_t v_isSharedCheck_277_; 
v_fst_193_ = lean_ctor_get(v_snd_189_, 0);
v_snd_194_ = lean_ctor_get(v_snd_189_, 1);
v_isSharedCheck_277_ = !lean_is_exclusive(v_snd_189_);
if (v_isSharedCheck_277_ == 0)
{
v___x_196_ = v_snd_189_;
v_isShared_197_ = v_isSharedCheck_277_;
goto v_resetjp_195_;
}
else
{
lean_inc(v_snd_194_);
lean_inc(v_fst_193_);
lean_dec(v_snd_189_);
v___x_196_ = lean_box(0);
v_isShared_197_ = v_isSharedCheck_277_;
goto v_resetjp_195_;
}
v_resetjp_195_:
{
lean_object* v___x_198_; 
v___x_198_ = lean_box(0);
if (lean_obj_tag(v_fst_193_) == 1)
{
lean_object* v_head_199_; lean_object* v_tail_200_; lean_object* v___x_202_; uint8_t v_isShared_203_; uint8_t v_isSharedCheck_270_; 
v_head_199_ = lean_ctor_get(v_fst_193_, 0);
v_tail_200_ = lean_ctor_get(v_fst_193_, 1);
v_isSharedCheck_270_ = !lean_is_exclusive(v_fst_193_);
if (v_isSharedCheck_270_ == 0)
{
v___x_202_ = v_fst_193_;
v_isShared_203_ = v_isSharedCheck_270_;
goto v_resetjp_201_;
}
else
{
lean_inc(v_tail_200_);
lean_inc(v_head_199_);
lean_dec(v_fst_193_);
v___x_202_ = lean_box(0);
v_isShared_203_ = v_isSharedCheck_270_;
goto v_resetjp_201_;
}
v_resetjp_201_:
{
uint8_t v___x_204_; 
v___x_204_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v_head_199_, v_snd_194_);
if (v___x_204_ == 0)
{
lean_object* v___x_205_; lean_object* v___x_206_; 
lean_inc(v_head_199_);
v___x_205_ = l_Lean_NameSet_insert(v_snd_194_, v_head_199_);
v___x_206_ = l_Lean_Environment_getModuleIdxFor_x3f(v_env_186_, v_head_199_);
if (lean_obj_tag(v___x_206_) == 1)
{
lean_object* v_val_207_; lean_object* v___x_209_; uint8_t v_isShared_210_; uint8_t v_isSharedCheck_255_; 
v_val_207_ = lean_ctor_get(v___x_206_, 0);
v_isSharedCheck_255_ = !lean_is_exclusive(v___x_206_);
if (v_isSharedCheck_255_ == 0)
{
v___x_209_ = v___x_206_;
v_isShared_210_ = v_isSharedCheck_255_;
goto v_resetjp_208_;
}
else
{
lean_inc(v_val_207_);
lean_dec(v___x_206_);
v___x_209_ = lean_box(0);
v_isShared_210_ = v_isSharedCheck_255_;
goto v_resetjp_208_;
}
v_resetjp_208_:
{
lean_object* v___x_211_; lean_object* v___x_212_; lean_object* v___x_213_; lean_object* v___x_214_; uint8_t v___x_215_; 
v___x_211_ = lean_box(0);
v___x_212_ = l_Lean_Environment_header(v_env_186_);
v___x_213_ = l_Lean_EnvironmentHeader_moduleNames(v___x_212_);
v___x_214_ = lean_array_get(v___x_211_, v___x_213_, v_val_207_);
lean_dec(v_val_207_);
lean_dec_ref(v___x_213_);
v___x_215_ = l_Std_DTreeMap_Internal_Impl_contains___at___00Lean_NameMap_contains_spec__0___redArg(v___x_214_, v_modules_187_);
lean_dec(v___x_214_);
if (v___x_215_ == 0)
{
lean_object* v___x_228_; 
lean_del_object(v___x_209_);
lean_dec(v_head_199_);
lean_del_object(v___x_196_);
lean_del_object(v___x_191_);
if (v_isShared_203_ == 0)
{
lean_ctor_set_tag(v___x_202_, 0);
lean_ctor_set(v___x_202_, 1, v___x_205_);
lean_ctor_set(v___x_202_, 0, v_tail_200_);
v___x_228_ = v___x_202_;
goto v_reusejp_227_;
}
else
{
lean_object* v_reuseFailAlloc_231_; 
v_reuseFailAlloc_231_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_231_, 0, v_tail_200_);
lean_ctor_set(v_reuseFailAlloc_231_, 1, v___x_205_);
v___x_228_ = v_reuseFailAlloc_231_;
goto v_reusejp_227_;
}
v_reusejp_227_:
{
lean_object* v___x_229_; 
v___x_229_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_229_, 0, v___x_198_);
lean_ctor_set(v___x_229_, 1, v___x_228_);
v_a_188_ = v___x_229_;
goto _start;
}
}
else
{
lean_object* v___x_232_; 
lean_inc_ref(v_env_186_);
v___x_232_ = l_Lean_Environment_find_x3f(v_env_186_, v_head_199_, v___x_204_);
if (lean_obj_tag(v___x_232_) == 1)
{
lean_object* v_val_233_; uint8_t v___y_235_; lean_object* v___x_245_; uint8_t v___x_246_; 
v_val_233_ = lean_ctor_get(v___x_232_, 0);
lean_inc(v_val_233_);
lean_dec_ref_known(v___x_232_, 1);
v___x_245_ = l_Lean_ConstantInfo_type(v_val_233_);
v___x_246_ = lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry(v___x_245_);
lean_dec_ref(v___x_245_);
if (v___x_246_ == 0)
{
lean_object* v___x_247_; 
lean_inc(v_val_233_);
v___x_247_ = l_Lean_ConstantInfo_value_x3f(v_val_233_, v___x_215_);
if (lean_obj_tag(v___x_247_) == 0)
{
v___y_235_ = v___x_204_;
goto v___jp_234_;
}
else
{
lean_object* v_val_248_; uint8_t v___x_249_; 
v_val_248_ = lean_ctor_get(v___x_247_, 0);
lean_inc(v_val_248_);
lean_dec_ref_known(v___x_247_, 1);
v___x_249_ = lp_leanfran_x2dcpp_Leanfran_Check_isErrorSorry(v_val_248_);
lean_dec(v_val_248_);
v___y_235_ = v___x_249_;
goto v___jp_234_;
}
}
else
{
lean_dec(v_val_233_);
lean_del_object(v___x_202_);
lean_dec_ref(v_env_186_);
goto v___jp_216_;
}
v___jp_234_:
{
if (v___y_235_ == 0)
{
lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_241_; 
lean_del_object(v___x_209_);
lean_del_object(v___x_196_);
lean_del_object(v___x_191_);
v___x_236_ = l_Lean_ConstantInfo_getUsedConstantsAsSet(v_val_233_);
v___x_237_ = lean_box(0);
v___x_238_ = lp_leanfran_x2dcpp_Std_DTreeMap_Internal_Impl_foldrM___at___00Leanfran_Check_hasError_spec__0(v___x_237_, v___x_236_);
lean_dec(v___x_236_);
v___x_239_ = l_List_appendTR___redArg(v___x_238_, v_tail_200_);
if (v_isShared_203_ == 0)
{
lean_ctor_set_tag(v___x_202_, 0);
lean_ctor_set(v___x_202_, 1, v___x_205_);
lean_ctor_set(v___x_202_, 0, v___x_239_);
v___x_241_ = v___x_202_;
goto v_reusejp_240_;
}
else
{
lean_object* v_reuseFailAlloc_244_; 
v_reuseFailAlloc_244_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_244_, 0, v___x_239_);
lean_ctor_set(v_reuseFailAlloc_244_, 1, v___x_205_);
v___x_241_ = v_reuseFailAlloc_244_;
goto v_reusejp_240_;
}
v_reusejp_240_:
{
lean_object* v___x_242_; 
v___x_242_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_242_, 0, v___x_198_);
lean_ctor_set(v___x_242_, 1, v___x_241_);
v_a_188_ = v___x_242_;
goto _start;
}
}
else
{
lean_dec(v_val_233_);
lean_del_object(v___x_202_);
lean_dec_ref(v_env_186_);
goto v___jp_216_;
}
}
}
else
{
lean_object* v___x_251_; 
lean_dec(v___x_232_);
lean_del_object(v___x_209_);
lean_del_object(v___x_196_);
lean_del_object(v___x_191_);
if (v_isShared_203_ == 0)
{
lean_ctor_set_tag(v___x_202_, 0);
lean_ctor_set(v___x_202_, 1, v___x_205_);
lean_ctor_set(v___x_202_, 0, v_tail_200_);
v___x_251_ = v___x_202_;
goto v_reusejp_250_;
}
else
{
lean_object* v_reuseFailAlloc_254_; 
v_reuseFailAlloc_254_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_254_, 0, v_tail_200_);
lean_ctor_set(v_reuseFailAlloc_254_, 1, v___x_205_);
v___x_251_ = v_reuseFailAlloc_254_;
goto v_reusejp_250_;
}
v_reusejp_250_:
{
lean_object* v___x_252_; 
v___x_252_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_252_, 0, v___x_198_);
lean_ctor_set(v___x_252_, 1, v___x_251_);
v_a_188_ = v___x_252_;
goto _start;
}
}
}
v___jp_216_:
{
lean_object* v___x_217_; lean_object* v___x_219_; 
v___x_217_ = lean_box(v___x_215_);
if (v_isShared_210_ == 0)
{
lean_ctor_set(v___x_209_, 0, v___x_217_);
v___x_219_ = v___x_209_;
goto v_reusejp_218_;
}
else
{
lean_object* v_reuseFailAlloc_226_; 
v_reuseFailAlloc_226_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_226_, 0, v___x_217_);
v___x_219_ = v_reuseFailAlloc_226_;
goto v_reusejp_218_;
}
v_reusejp_218_:
{
lean_object* v___x_221_; 
if (v_isShared_197_ == 0)
{
lean_ctor_set(v___x_196_, 1, v___x_205_);
lean_ctor_set(v___x_196_, 0, v_tail_200_);
v___x_221_ = v___x_196_;
goto v_reusejp_220_;
}
else
{
lean_object* v_reuseFailAlloc_225_; 
v_reuseFailAlloc_225_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_225_, 0, v_tail_200_);
lean_ctor_set(v_reuseFailAlloc_225_, 1, v___x_205_);
v___x_221_ = v_reuseFailAlloc_225_;
goto v_reusejp_220_;
}
v_reusejp_220_:
{
lean_object* v___x_223_; 
if (v_isShared_192_ == 0)
{
lean_ctor_set(v___x_191_, 1, v___x_221_);
lean_ctor_set(v___x_191_, 0, v___x_219_);
v___x_223_ = v___x_191_;
goto v_reusejp_222_;
}
else
{
lean_object* v_reuseFailAlloc_224_; 
v_reuseFailAlloc_224_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_224_, 0, v___x_219_);
lean_ctor_set(v_reuseFailAlloc_224_, 1, v___x_221_);
v___x_223_ = v_reuseFailAlloc_224_;
goto v_reusejp_222_;
}
v_reusejp_222_:
{
return v___x_223_;
}
}
}
}
}
}
else
{
lean_object* v___x_257_; 
lean_dec(v___x_206_);
lean_del_object(v___x_202_);
lean_dec(v_head_199_);
if (v_isShared_197_ == 0)
{
lean_ctor_set(v___x_196_, 1, v___x_205_);
lean_ctor_set(v___x_196_, 0, v_tail_200_);
v___x_257_ = v___x_196_;
goto v_reusejp_256_;
}
else
{
lean_object* v_reuseFailAlloc_262_; 
v_reuseFailAlloc_262_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_262_, 0, v_tail_200_);
lean_ctor_set(v_reuseFailAlloc_262_, 1, v___x_205_);
v___x_257_ = v_reuseFailAlloc_262_;
goto v_reusejp_256_;
}
v_reusejp_256_:
{
lean_object* v___x_259_; 
if (v_isShared_192_ == 0)
{
lean_ctor_set(v___x_191_, 1, v___x_257_);
lean_ctor_set(v___x_191_, 0, v___x_198_);
v___x_259_ = v___x_191_;
goto v_reusejp_258_;
}
else
{
lean_object* v_reuseFailAlloc_261_; 
v_reuseFailAlloc_261_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_261_, 0, v___x_198_);
lean_ctor_set(v_reuseFailAlloc_261_, 1, v___x_257_);
v___x_259_ = v_reuseFailAlloc_261_;
goto v_reusejp_258_;
}
v_reusejp_258_:
{
v_a_188_ = v___x_259_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_264_; 
lean_del_object(v___x_202_);
lean_dec(v_head_199_);
if (v_isShared_197_ == 0)
{
lean_ctor_set(v___x_196_, 0, v_tail_200_);
v___x_264_ = v___x_196_;
goto v_reusejp_263_;
}
else
{
lean_object* v_reuseFailAlloc_269_; 
v_reuseFailAlloc_269_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_269_, 0, v_tail_200_);
lean_ctor_set(v_reuseFailAlloc_269_, 1, v_snd_194_);
v___x_264_ = v_reuseFailAlloc_269_;
goto v_reusejp_263_;
}
v_reusejp_263_:
{
lean_object* v___x_266_; 
if (v_isShared_192_ == 0)
{
lean_ctor_set(v___x_191_, 1, v___x_264_);
lean_ctor_set(v___x_191_, 0, v___x_198_);
v___x_266_ = v___x_191_;
goto v_reusejp_265_;
}
else
{
lean_object* v_reuseFailAlloc_268_; 
v_reuseFailAlloc_268_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_268_, 0, v___x_198_);
lean_ctor_set(v_reuseFailAlloc_268_, 1, v___x_264_);
v___x_266_ = v_reuseFailAlloc_268_;
goto v_reusejp_265_;
}
v_reusejp_265_:
{
v_a_188_ = v___x_266_;
goto _start;
}
}
}
}
}
else
{
lean_object* v___x_272_; 
lean_dec_ref(v_env_186_);
if (v_isShared_197_ == 0)
{
v___x_272_ = v___x_196_;
goto v_reusejp_271_;
}
else
{
lean_object* v_reuseFailAlloc_276_; 
v_reuseFailAlloc_276_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_276_, 0, v_fst_193_);
lean_ctor_set(v_reuseFailAlloc_276_, 1, v_snd_194_);
v___x_272_ = v_reuseFailAlloc_276_;
goto v_reusejp_271_;
}
v_reusejp_271_:
{
lean_object* v___x_274_; 
if (v_isShared_192_ == 0)
{
lean_ctor_set(v___x_191_, 1, v___x_272_);
lean_ctor_set(v___x_191_, 0, v___x_198_);
v___x_274_ = v___x_191_;
goto v_reusejp_273_;
}
else
{
lean_object* v_reuseFailAlloc_275_; 
v_reuseFailAlloc_275_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_275_, 0, v___x_198_);
lean_ctor_set(v_reuseFailAlloc_275_, 1, v___x_272_);
v___x_274_ = v_reuseFailAlloc_275_;
goto v_reusejp_273_;
}
v_reusejp_273_:
{
return v___x_274_;
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg___boxed(lean_object* v_env_280_, lean_object* v_modules_281_, lean_object* v_a_282_){
_start:
{
lean_object* v_res_283_; 
v_res_283_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg(v_env_280_, v_modules_281_, v_a_282_);
lean_dec(v_modules_281_);
return v_res_283_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Check_hasError(lean_object* v_env_284_, lean_object* v_modules_285_, lean_object* v_name_286_){
_start:
{
lean_object* v___x_287_; lean_object* v_todo_288_; lean_object* v_seen_289_; lean_object* v___x_290_; lean_object* v___x_291_; lean_object* v___x_292_; lean_object* v___x_293_; lean_object* v_fst_294_; 
v___x_287_ = lean_box(0);
v_todo_288_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_todo_288_, 0, v_name_286_);
lean_ctor_set(v_todo_288_, 1, v___x_287_);
v_seen_289_ = lean_box(1);
v___x_290_ = lean_box(0);
v___x_291_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_291_, 0, v_todo_288_);
lean_ctor_set(v___x_291_, 1, v_seen_289_);
v___x_292_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_292_, 0, v___x_290_);
lean_ctor_set(v___x_292_, 1, v___x_291_);
v___x_293_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg(v_env_284_, v_modules_285_, v___x_292_);
v_fst_294_ = lean_ctor_get(v___x_293_, 0);
lean_inc(v_fst_294_);
lean_dec_ref(v___x_293_);
if (lean_obj_tag(v_fst_294_) == 0)
{
uint8_t v___x_295_; 
v___x_295_ = 0;
return v___x_295_;
}
else
{
lean_object* v_val_296_; uint8_t v___x_297_; 
v_val_296_ = lean_ctor_get(v_fst_294_, 0);
lean_inc(v_val_296_);
lean_dec_ref_known(v_fst_294_, 1);
v___x_297_ = lean_unbox(v_val_296_);
lean_dec(v_val_296_);
return v___x_297_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Check_hasError___boxed(lean_object* v_env_298_, lean_object* v_modules_299_, lean_object* v_name_300_){
_start:
{
uint8_t v_res_301_; lean_object* v_r_302_; 
v_res_301_ = lp_leanfran_x2dcpp_Leanfran_Check_hasError(v_env_298_, v_modules_299_, v_name_300_);
lean_dec(v_modules_299_);
v_r_302_ = lean_box(v_res_301_);
return v_r_302_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1(lean_object* v_env_303_, lean_object* v_modules_304_, lean_object* v_inst_305_, lean_object* v_a_306_){
_start:
{
lean_object* v___x_307_; 
v___x_307_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___redArg(v_env_303_, v_modules_304_, v_a_306_);
return v___x_307_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1___boxed(lean_object* v_env_308_, lean_object* v_modules_309_, lean_object* v_inst_310_, lean_object* v_a_311_){
_start:
{
lean_object* v_res_312_; 
v_res_312_ = lp_leanfran_x2dcpp___private_Init_While_0__repeatM_erased___at___00Leanfran_Check_hasError_spec__1(v_env_308_, v_modules_309_, v_inst_310_, v_a_311_);
lean_dec(v_modules_309_);
return v_res_312_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Elab_Frontend(uint8_t builtin);
lean_object* initialize_Lean_Util_Path(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Check_Rejected(uint8_t builtin) {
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
res = initialize_Lean_Elab_Frontend(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Util_Path(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
