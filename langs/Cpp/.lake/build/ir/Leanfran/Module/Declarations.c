// Lean compiler output
// Module: Leanfran.Module.Declarations
// Imports: public import Init public meta import Init public import Lean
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
lean_object* lean_mk_array(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
extern lean_object* l_Lean_Meta_instanceExtension;
lean_object* l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Lean_PersistentEnvExtension_getModuleEntries___redArg(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
size_t lean_usize_add(size_t, size_t);
lean_object* l_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00__private_Lean_Linter_Extra_UnreachableTactic_0__Lean_Linter_Extra_UnreachableTactic_initFn_00___x40_Lean_Linter_Extra_UnreachableTactic_949854657____hygCtx___hyg_2__spec__0___redArg(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdx_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Environment_header(lean_object*);
extern lean_object* l_Lean_instInhabitedModuleData_default;
lean_object* lean_array_get(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_push(lean_object*, lean_object*);
extern lean_object* l_Lean_instInhabitedDeclarationRanges_default;
lean_object* l_Lean_privateToUserName(lean_object*);
uint8_t l_Lean_Name_isInternalDetail(lean_object*);
extern lean_object* l_Lean_declRangeExt;
lean_object* l_Lean_MapDeclarationExtension_find_x3f___redArg(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
uint8_t l_Lean_isPrivateName(lean_object*);
lean_object* l_Lean_Environment_find_x3f(lean_object*, lean_object*, uint8_t);
lean_object* l_Lean_IR_findEnvDecl(lean_object*, lean_object*);
uint8_t l_Lean_isAuxRecursor(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl(lean_object*, lean_object*, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0(lean_object*, lean_object*, uint8_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_defaultRoots(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_defaultRoots___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_declaredTypes(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_declaredTypes___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0(lean_object* v_as_1_, size_t v_sz_2_, size_t v_i_3_, lean_object* v_b_4_){
_start:
{
lean_object* v_a_6_; lean_object* v___y_11_; uint8_t v___x_16_; 
v___x_16_ = lean_usize_dec_lt(v_i_3_, v_sz_2_);
if (v___x_16_ == 0)
{
return v_b_4_;
}
else
{
lean_object* v_a_17_; 
v_a_17_ = lean_array_uget_borrowed(v_as_1_, v_i_3_);
if (lean_obj_tag(v_a_17_) == 0)
{
lean_object* v_a_18_; 
v_a_18_ = lean_ctor_get(v_a_17_, 0);
lean_inc(v_a_18_);
v___y_11_ = v_a_18_;
goto v___jp_10_;
}
else
{
lean_object* v_a_19_; 
v_a_19_ = lean_ctor_get(v_a_17_, 1);
lean_inc(v_a_19_);
v___y_11_ = v_a_19_;
goto v___jp_10_;
}
}
v___jp_5_:
{
size_t v___x_7_; size_t v___x_8_; 
v___x_7_ = ((size_t)1ULL);
v___x_8_ = lean_usize_add(v_i_3_, v___x_7_);
v_i_3_ = v___x_8_;
v_b_4_ = v_a_6_;
goto _start;
}
v___jp_10_:
{
lean_object* v_globalName_x3f_12_; 
v_globalName_x3f_12_ = lean_ctor_get(v___y_11_, 3);
lean_inc(v_globalName_x3f_12_);
lean_dec_ref(v___y_11_);
if (lean_obj_tag(v_globalName_x3f_12_) == 1)
{
lean_object* v_val_13_; lean_object* v___x_14_; lean_object* v___x_15_; 
v_val_13_ = lean_ctor_get(v_globalName_x3f_12_, 0);
lean_inc(v_val_13_);
lean_dec_ref_known(v_globalName_x3f_12_, 1);
v___x_14_ = lean_box(0);
v___x_15_ = l_Std_DHashMap_Internal_Raw_u2080_insertIfNew___at___00__private_Lean_Linter_Extra_UnreachableTactic_0__Lean_Linter_Extra_UnreachableTactic_initFn_00___x40_Lean_Linter_Extra_UnreachableTactic_949854657____hygCtx___hyg_2__spec__0___redArg(v_b_4_, v_val_13_, v___x_14_);
v_a_6_ = v___x_15_;
goto v___jp_5_;
}
else
{
lean_dec(v_globalName_x3f_12_);
v_a_6_ = v_b_4_;
goto v___jp_5_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0___boxed(lean_object* v_as_20_, lean_object* v_sz_21_, lean_object* v_i_22_, lean_object* v_b_23_){
_start:
{
size_t v_sz_boxed_24_; size_t v_i_boxed_25_; lean_object* v_res_26_; 
v_sz_boxed_24_ = lean_unbox_usize(v_sz_21_);
lean_dec(v_sz_21_);
v_i_boxed_25_ = lean_unbox_usize(v_i_22_);
lean_dec(v_i_22_);
v_res_26_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0(v_as_20_, v_sz_boxed_24_, v_i_boxed_25_, v_b_23_);
lean_dec_ref(v_as_20_);
return v_res_26_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0(void){
_start:
{
lean_object* v___x_27_; 
v___x_27_ = l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
return v___x_27_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1(lean_object* v_env_28_, lean_object* v_as_29_, size_t v_sz_30_, size_t v_i_31_, lean_object* v_b_32_){
_start:
{
uint8_t v___x_33_; 
v___x_33_ = lean_usize_dec_lt(v_i_31_, v_sz_30_);
if (v___x_33_ == 0)
{
return v_b_32_;
}
else
{
lean_object* v___x_34_; lean_object* v_ext_35_; lean_object* v___x_36_; lean_object* v_a_37_; uint8_t v___x_38_; lean_object* v___x_39_; size_t v_sz_40_; size_t v___x_41_; lean_object* v___x_42_; size_t v___x_43_; size_t v___x_44_; 
v___x_34_ = l_Lean_Meta_instanceExtension;
v_ext_35_ = lean_ctor_get(v___x_34_, 1);
v___x_36_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0, &lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0_once, _init_lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___closed__0);
v_a_37_ = lean_array_uget_borrowed(v_as_29_, v_i_31_);
v___x_38_ = 0;
v___x_39_ = l_Lean_PersistentEnvExtension_getModuleEntries___redArg(v___x_36_, v_ext_35_, v_env_28_, v_a_37_, v___x_38_);
v_sz_40_ = lean_array_size(v___x_39_);
v___x_41_ = ((size_t)0ULL);
v___x_42_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__0(v___x_39_, v_sz_40_, v___x_41_, v_b_32_);
lean_dec_ref(v___x_39_);
v___x_43_ = ((size_t)1ULL);
v___x_44_ = lean_usize_add(v_i_31_, v___x_43_);
v_i_31_ = v___x_44_;
v_b_32_ = v___x_42_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1___boxed(lean_object* v_env_46_, lean_object* v_as_47_, lean_object* v_sz_48_, lean_object* v_i_49_, lean_object* v_b_50_){
_start:
{
size_t v_sz_boxed_51_; size_t v_i_boxed_52_; lean_object* v_res_53_; 
v_sz_boxed_51_ = lean_unbox_usize(v_sz_48_);
lean_dec(v_sz_48_);
v_i_boxed_52_ = lean_unbox_usize(v_i_49_);
lean_dec(v_i_49_);
v_res_53_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1(v_env_46_, v_as_47_, v_sz_boxed_51_, v_i_boxed_52_, v_b_50_);
lean_dec_ref(v_as_47_);
lean_dec_ref(v_env_46_);
return v_res_53_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0(void){
_start:
{
lean_object* v___x_54_; lean_object* v___x_55_; lean_object* v___x_56_; 
v___x_54_ = lean_box(0);
v___x_55_ = lean_unsigned_to_nat(16u);
v___x_56_ = lean_mk_array(v___x_55_, v___x_54_);
return v___x_56_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1(void){
_start:
{
lean_object* v___x_57_; lean_object* v___x_58_; lean_object* v_names_59_; 
v___x_57_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0, &lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__0);
v___x_58_ = lean_unsigned_to_nat(0u);
v_names_59_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_names_59_, 0, v___x_58_);
lean_ctor_set(v_names_59_, 1, v___x_57_);
return v_names_59_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames(lean_object* v_env_60_, lean_object* v_modules_61_){
_start:
{
lean_object* v_names_62_; size_t v_sz_63_; size_t v___x_64_; lean_object* v___x_65_; 
v_names_62_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1, &lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___closed__1);
v_sz_63_ = lean_array_size(v_modules_61_);
v___x_64_ = ((size_t)0ULL);
v___x_65_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_instanceNames_spec__1(v_env_60_, v_modules_61_, v_sz_63_, v___x_64_, v_names_62_);
return v___x_65_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_instanceNames___boxed(lean_object* v_env_66_, lean_object* v_modules_67_){
_start:
{
lean_object* v_res_68_; 
v_res_68_ = lp_leanfran_x2dcpp_Leanfran_Module_instanceNames(v_env_66_, v_modules_67_);
lean_dec_ref(v_modules_67_);
lean_dec_ref(v_env_66_);
return v_res_68_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl(lean_object* v_env_69_, lean_object* v_c_70_, uint8_t v_includePrivate_71_){
_start:
{
lean_object* v___x_72_; 
v___x_72_ = l_Lean_instInhabitedDeclarationRanges_default;
if (v_includePrivate_71_ == 0)
{
uint8_t v___x_85_; 
v___x_85_ = l_Lean_isPrivateName(v_c_70_);
if (v___x_85_ == 0)
{
goto v___jp_73_;
}
else
{
lean_dec(v_c_70_);
lean_dec_ref(v_env_69_);
return v_includePrivate_71_;
}
}
else
{
goto v___jp_73_;
}
v___jp_73_:
{
lean_object* v___x_74_; uint8_t v___x_75_; 
lean_inc(v_c_70_);
v___x_74_ = l_Lean_privateToUserName(v_c_70_);
v___x_75_ = l_Lean_Name_isInternalDetail(v___x_74_);
if (v___x_75_ == 0)
{
lean_object* v___x_76_; lean_object* v_toEnvExtension_77_; lean_object* v_asyncMode_78_; uint8_t v___x_79_; lean_object* v___x_80_; 
v___x_76_ = l_Lean_declRangeExt;
v_toEnvExtension_77_ = lean_ctor_get(v___x_76_, 0);
v_asyncMode_78_ = lean_ctor_get(v_toEnvExtension_77_, 2);
v___x_79_ = 0;
lean_inc(v_c_70_);
lean_inc_ref(v_env_69_);
v___x_80_ = l_Lean_MapDeclarationExtension_find_x3f___redArg(v___x_72_, v___x_76_, v_env_69_, v_c_70_, v_asyncMode_78_, v___x_79_);
if (lean_obj_tag(v___x_80_) == 0)
{
if (v_includePrivate_71_ == 0)
{
lean_dec(v_c_70_);
lean_dec_ref(v_env_69_);
return v_includePrivate_71_;
}
else
{
uint8_t v___x_81_; lean_object* v___x_82_; 
v___x_81_ = 1;
v___x_82_ = l_Lean_MapDeclarationExtension_find_x3f___redArg(v___x_72_, v___x_76_, v_env_69_, v_c_70_, v_asyncMode_78_, v___x_81_);
if (lean_obj_tag(v___x_82_) == 0)
{
return v___x_75_;
}
else
{
lean_dec_ref_known(v___x_82_, 1);
return v_includePrivate_71_;
}
}
}
else
{
uint8_t v___x_83_; 
lean_dec_ref_known(v___x_80_, 1);
lean_dec(v_c_70_);
lean_dec_ref(v_env_69_);
v___x_83_ = 1;
return v___x_83_;
}
}
else
{
uint8_t v___x_84_; 
lean_dec(v_c_70_);
lean_dec_ref(v_env_69_);
v___x_84_ = 0;
return v___x_84_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl___boxed(lean_object* v_env_86_, lean_object* v_c_87_, lean_object* v_includePrivate_88_){
_start:
{
uint8_t v_includePrivate_boxed_89_; uint8_t v_res_90_; lean_object* v_r_91_; 
v_includePrivate_boxed_89_ = lean_unbox(v_includePrivate_88_);
v_res_90_ = lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl(v_env_86_, v_c_87_, v_includePrivate_boxed_89_);
v_r_91_ = lean_box(v_res_90_);
return v_r_91_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0(lean_object* v_env_92_, lean_object* v_as_93_, size_t v_i_94_, size_t v_stop_95_, lean_object* v_b_96_){
_start:
{
lean_object* v___y_98_; uint8_t v___x_102_; 
v___x_102_ = lean_usize_dec_eq(v_i_94_, v_stop_95_);
if (v___x_102_ == 0)
{
lean_object* v___x_103_; uint8_t v___y_105_; uint8_t v___x_107_; 
v___x_103_ = lean_array_uget_borrowed(v_as_93_, v_i_94_);
lean_inc(v___x_103_);
lean_inc_ref(v_env_92_);
v___x_107_ = lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl(v_env_92_, v___x_103_, v___x_102_);
if (v___x_107_ == 0)
{
v___y_105_ = v___x_107_;
goto v___jp_104_;
}
else
{
lean_object* v___x_108_; 
lean_inc(v___x_103_);
lean_inc_ref(v_env_92_);
v___x_108_ = l_Lean_Environment_find_x3f(v_env_92_, v___x_103_, v___x_102_);
if (lean_obj_tag(v___x_108_) == 1)
{
lean_object* v_val_109_; 
v_val_109_ = lean_ctor_get(v___x_108_, 0);
lean_inc(v_val_109_);
lean_dec_ref_known(v___x_108_, 1);
switch(lean_obj_tag(v_val_109_))
{
case 1:
{
lean_dec_ref_known(v_val_109_, 1);
v___y_105_ = v___x_107_;
goto v___jp_104_;
}
case 3:
{
lean_dec_ref_known(v_val_109_, 1);
v___y_105_ = v___x_107_;
goto v___jp_104_;
}
default: 
{
lean_dec(v_val_109_);
v___y_98_ = v_b_96_;
goto v___jp_97_;
}
}
}
else
{
lean_dec(v___x_108_);
v___y_98_ = v_b_96_;
goto v___jp_97_;
}
}
v___jp_104_:
{
if (v___y_105_ == 0)
{
v___y_98_ = v_b_96_;
goto v___jp_97_;
}
else
{
lean_object* v___x_106_; 
lean_inc(v___x_103_);
v___x_106_ = lean_array_push(v_b_96_, v___x_103_);
v___y_98_ = v___x_106_;
goto v___jp_97_;
}
}
}
else
{
lean_dec_ref(v_env_92_);
return v_b_96_;
}
v___jp_97_:
{
size_t v___x_99_; size_t v___x_100_; 
v___x_99_ = ((size_t)1ULL);
v___x_100_ = lean_usize_add(v_i_94_, v___x_99_);
v_i_94_ = v___x_100_;
v_b_96_ = v___y_98_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0___boxed(lean_object* v_env_110_, lean_object* v_as_111_, lean_object* v_i_112_, lean_object* v_stop_113_, lean_object* v_b_114_){
_start:
{
size_t v_i_boxed_115_; size_t v_stop_boxed_116_; lean_object* v_res_117_; 
v_i_boxed_115_ = lean_unbox_usize(v_i_112_);
lean_dec(v_i_112_);
v_stop_boxed_116_ = lean_unbox_usize(v_stop_113_);
lean_dec(v_stop_113_);
v_res_117_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0(v_env_110_, v_as_111_, v_i_boxed_115_, v_stop_boxed_116_, v_b_114_);
lean_dec_ref(v_as_111_);
return v_res_117_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions(lean_object* v_env_120_, lean_object* v_mod_121_){
_start:
{
lean_object* v___x_122_; 
v___x_122_ = l_Lean_Environment_getModuleIdx_x3f(v_env_120_, v_mod_121_);
if (lean_obj_tag(v___x_122_) == 1)
{
lean_object* v_val_123_; lean_object* v___x_124_; lean_object* v_moduleData_125_; lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v_constNames_128_; lean_object* v___x_129_; lean_object* v___x_130_; lean_object* v___x_131_; uint8_t v___x_132_; 
v_val_123_ = lean_ctor_get(v___x_122_, 0);
lean_inc(v_val_123_);
lean_dec_ref_known(v___x_122_, 1);
v___x_124_ = l_Lean_Environment_header(v_env_120_);
v_moduleData_125_ = lean_ctor_get(v___x_124_, 6);
lean_inc_ref(v_moduleData_125_);
lean_dec_ref(v___x_124_);
v___x_126_ = l_Lean_instInhabitedModuleData_default;
v___x_127_ = lean_array_get(v___x_126_, v_moduleData_125_, v_val_123_);
lean_dec(v_val_123_);
lean_dec_ref(v_moduleData_125_);
v_constNames_128_ = lean_ctor_get(v___x_127_, 1);
lean_inc_ref(v_constNames_128_);
lean_dec(v___x_127_);
v___x_129_ = lean_unsigned_to_nat(0u);
v___x_130_ = lean_array_get_size(v_constNames_128_);
v___x_131_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0));
v___x_132_ = lean_nat_dec_lt(v___x_129_, v___x_130_);
if (v___x_132_ == 0)
{
lean_dec_ref(v_constNames_128_);
lean_dec_ref(v_env_120_);
return v___x_131_;
}
else
{
uint8_t v___x_133_; 
v___x_133_ = lean_nat_dec_le(v___x_130_, v___x_130_);
if (v___x_133_ == 0)
{
if (v___x_132_ == 0)
{
lean_dec_ref(v_constNames_128_);
lean_dec_ref(v_env_120_);
return v___x_131_;
}
else
{
size_t v___x_134_; size_t v___x_135_; lean_object* v___x_136_; 
v___x_134_ = ((size_t)0ULL);
v___x_135_ = lean_usize_of_nat(v___x_130_);
v___x_136_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0(v_env_120_, v_constNames_128_, v___x_134_, v___x_135_, v___x_131_);
lean_dec_ref(v_constNames_128_);
return v___x_136_;
}
}
else
{
size_t v___x_137_; size_t v___x_138_; lean_object* v___x_139_; 
v___x_137_ = ((size_t)0ULL);
v___x_138_ = lean_usize_of_nat(v___x_130_);
v___x_139_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_sourceDefinitions_spec__0(v_env_120_, v_constNames_128_, v___x_137_, v___x_138_, v___x_131_);
lean_dec_ref(v_constNames_128_);
return v___x_139_;
}
}
}
else
{
lean_object* v___x_140_; 
lean_dec(v___x_122_);
lean_dec_ref(v_env_120_);
v___x_140_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0));
return v___x_140_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___boxed(lean_object* v_env_141_, lean_object* v_mod_142_){
_start:
{
lean_object* v_res_143_; 
v_res_143_ = lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions(v_env_141_, v_mod_142_);
lean_dec(v_mod_142_);
return v_res_143_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0(lean_object* v_isInstance_144_, lean_object* v_env_145_, uint8_t v_includePrivate_146_, lean_object* v_as_147_, size_t v_i_148_, size_t v_stop_149_, lean_object* v_b_150_){
_start:
{
lean_object* v___y_152_; uint8_t v___x_156_; 
v___x_156_ = lean_usize_dec_eq(v_i_148_, v_stop_149_);
if (v___x_156_ == 0)
{
lean_object* v___x_157_; lean_object* v___y_159_; uint8_t v___y_165_; uint8_t v___x_169_; 
v___x_157_ = lean_array_uget_borrowed(v_as_147_, v_i_148_);
lean_inc(v___x_157_);
lean_inc_ref(v_env_145_);
v___x_169_ = lp_leanfran_x2dcpp_Leanfran_Module_isSourceDecl(v_env_145_, v___x_157_, v_includePrivate_146_);
if (v___x_169_ == 0)
{
v___y_165_ = v___x_169_;
goto v___jp_164_;
}
else
{
uint8_t v___x_170_; 
lean_inc(v___x_157_);
lean_inc_ref(v_env_145_);
v___x_170_ = l_Lean_isAuxRecursor(v_env_145_, v___x_157_);
if (v___x_170_ == 0)
{
v___y_165_ = v___x_169_;
goto v___jp_164_;
}
else
{
v___y_152_ = v_b_150_;
goto v___jp_151_;
}
}
v___jp_158_:
{
lean_object* v___x_160_; uint8_t v___x_161_; 
lean_inc_ref(v_isInstance_144_);
v___x_160_ = lean_apply_1(v_isInstance_144_, v___y_159_);
v___x_161_ = lean_unbox(v___x_160_);
if (v___x_161_ == 0)
{
lean_object* v___x_162_; 
lean_inc(v___x_157_);
lean_inc_ref(v_env_145_);
v___x_162_ = l_Lean_IR_findEnvDecl(v_env_145_, v___x_157_);
if (lean_obj_tag(v___x_162_) == 0)
{
v___y_152_ = v_b_150_;
goto v___jp_151_;
}
else
{
lean_object* v___x_163_; 
lean_dec_ref_known(v___x_162_, 1);
lean_inc(v___x_157_);
v___x_163_ = lean_array_push(v_b_150_, v___x_157_);
v___y_152_ = v___x_163_;
goto v___jp_151_;
}
}
else
{
v___y_152_ = v_b_150_;
goto v___jp_151_;
}
}
v___jp_164_:
{
if (v___y_165_ == 0)
{
v___y_152_ = v_b_150_;
goto v___jp_151_;
}
else
{
lean_object* v___x_166_; uint8_t v___x_167_; 
lean_inc_ref(v_isInstance_144_);
lean_inc(v___x_157_);
v___x_166_ = lean_apply_1(v_isInstance_144_, v___x_157_);
v___x_167_ = lean_unbox(v___x_166_);
if (v___x_167_ == 0)
{
if (lean_obj_tag(v___x_157_) == 0)
{
v___y_159_ = v___x_157_;
goto v___jp_158_;
}
else
{
lean_object* v_pre_168_; 
v_pre_168_ = lean_ctor_get(v___x_157_, 0);
lean_inc(v_pre_168_);
v___y_159_ = v_pre_168_;
goto v___jp_158_;
}
}
else
{
v___y_152_ = v_b_150_;
goto v___jp_151_;
}
}
}
}
else
{
lean_dec_ref(v_env_145_);
lean_dec_ref(v_isInstance_144_);
return v_b_150_;
}
v___jp_151_:
{
size_t v___x_153_; size_t v___x_154_; 
v___x_153_ = ((size_t)1ULL);
v___x_154_ = lean_usize_add(v_i_148_, v___x_153_);
v_i_148_ = v___x_154_;
v_b_150_ = v___y_152_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0___boxed(lean_object* v_isInstance_171_, lean_object* v_env_172_, lean_object* v_includePrivate_173_, lean_object* v_as_174_, lean_object* v_i_175_, lean_object* v_stop_176_, lean_object* v_b_177_){
_start:
{
uint8_t v_includePrivate_boxed_178_; size_t v_i_boxed_179_; size_t v_stop_boxed_180_; lean_object* v_res_181_; 
v_includePrivate_boxed_178_ = lean_unbox(v_includePrivate_173_);
v_i_boxed_179_ = lean_unbox_usize(v_i_175_);
lean_dec(v_i_175_);
v_stop_boxed_180_ = lean_unbox_usize(v_stop_176_);
lean_dec(v_stop_176_);
v_res_181_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0(v_isInstance_171_, v_env_172_, v_includePrivate_boxed_178_, v_as_174_, v_i_boxed_179_, v_stop_boxed_180_, v_b_177_);
lean_dec_ref(v_as_174_);
return v_res_181_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_defaultRoots(lean_object* v_env_182_, lean_object* v_mod_183_, uint8_t v_includePrivate_184_, lean_object* v_isInstance_185_){
_start:
{
lean_object* v___x_186_; 
v___x_186_ = l_Lean_Environment_getModuleIdx_x3f(v_env_182_, v_mod_183_);
if (lean_obj_tag(v___x_186_) == 1)
{
lean_object* v_val_187_; lean_object* v___x_188_; lean_object* v_moduleData_189_; lean_object* v___x_190_; lean_object* v___x_191_; lean_object* v_constNames_192_; lean_object* v___x_193_; lean_object* v___x_194_; lean_object* v___x_195_; uint8_t v___x_196_; 
v_val_187_ = lean_ctor_get(v___x_186_, 0);
lean_inc(v_val_187_);
lean_dec_ref_known(v___x_186_, 1);
v___x_188_ = l_Lean_Environment_header(v_env_182_);
v_moduleData_189_ = lean_ctor_get(v___x_188_, 6);
lean_inc_ref(v_moduleData_189_);
lean_dec_ref(v___x_188_);
v___x_190_ = l_Lean_instInhabitedModuleData_default;
v___x_191_ = lean_array_get(v___x_190_, v_moduleData_189_, v_val_187_);
lean_dec(v_val_187_);
lean_dec_ref(v_moduleData_189_);
v_constNames_192_ = lean_ctor_get(v___x_191_, 1);
lean_inc_ref(v_constNames_192_);
lean_dec(v___x_191_);
v___x_193_ = lean_unsigned_to_nat(0u);
v___x_194_ = lean_array_get_size(v_constNames_192_);
v___x_195_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0));
v___x_196_ = lean_nat_dec_lt(v___x_193_, v___x_194_);
if (v___x_196_ == 0)
{
lean_dec_ref(v_constNames_192_);
lean_dec_ref(v_isInstance_185_);
lean_dec_ref(v_env_182_);
return v___x_195_;
}
else
{
uint8_t v___x_197_; 
v___x_197_ = lean_nat_dec_le(v___x_194_, v___x_194_);
if (v___x_197_ == 0)
{
if (v___x_196_ == 0)
{
lean_dec_ref(v_constNames_192_);
lean_dec_ref(v_isInstance_185_);
lean_dec_ref(v_env_182_);
return v___x_195_;
}
else
{
size_t v___x_198_; size_t v___x_199_; lean_object* v___x_200_; 
v___x_198_ = ((size_t)0ULL);
v___x_199_ = lean_usize_of_nat(v___x_194_);
v___x_200_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0(v_isInstance_185_, v_env_182_, v_includePrivate_184_, v_constNames_192_, v___x_198_, v___x_199_, v___x_195_);
lean_dec_ref(v_constNames_192_);
return v___x_200_;
}
}
else
{
size_t v___x_201_; size_t v___x_202_; lean_object* v___x_203_; 
v___x_201_ = ((size_t)0ULL);
v___x_202_ = lean_usize_of_nat(v___x_194_);
v___x_203_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_defaultRoots_spec__0(v_isInstance_185_, v_env_182_, v_includePrivate_184_, v_constNames_192_, v___x_201_, v___x_202_, v___x_195_);
lean_dec_ref(v_constNames_192_);
return v___x_203_;
}
}
}
else
{
lean_object* v___x_204_; 
lean_dec(v___x_186_);
lean_dec_ref(v_isInstance_185_);
lean_dec_ref(v_env_182_);
v___x_204_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0));
return v___x_204_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_defaultRoots___boxed(lean_object* v_env_205_, lean_object* v_mod_206_, lean_object* v_includePrivate_207_, lean_object* v_isInstance_208_){
_start:
{
uint8_t v_includePrivate_boxed_209_; lean_object* v_res_210_; 
v_includePrivate_boxed_209_ = lean_unbox(v_includePrivate_207_);
v_res_210_ = lp_leanfran_x2dcpp_Leanfran_Module_defaultRoots(v_env_205_, v_mod_206_, v_includePrivate_boxed_209_, v_isInstance_208_);
lean_dec(v_mod_206_);
return v_res_210_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0(lean_object* v_env_211_, lean_object* v_as_212_, size_t v_i_213_, size_t v_stop_214_, lean_object* v_b_215_){
_start:
{
lean_object* v___y_217_; uint8_t v___x_221_; 
v___x_221_ = lean_usize_dec_eq(v_i_213_, v_stop_214_);
if (v___x_221_ == 0)
{
lean_object* v___x_222_; uint8_t v___x_223_; 
v___x_222_ = lean_array_uget_borrowed(v_as_212_, v_i_213_);
v___x_223_ = l_Lean_isPrivateName(v___x_222_);
if (v___x_223_ == 0)
{
uint8_t v___x_224_; 
lean_inc(v___x_222_);
v___x_224_ = l_Lean_Name_isInternalDetail(v___x_222_);
if (v___x_224_ == 0)
{
lean_object* v___x_225_; 
lean_inc(v___x_222_);
lean_inc_ref(v_env_211_);
v___x_225_ = l_Lean_Environment_find_x3f(v_env_211_, v___x_222_, v___x_224_);
if (lean_obj_tag(v___x_225_) == 1)
{
lean_object* v_val_226_; 
v_val_226_ = lean_ctor_get(v___x_225_, 0);
lean_inc(v_val_226_);
lean_dec_ref_known(v___x_225_, 1);
if (lean_obj_tag(v_val_226_) == 5)
{
lean_object* v_val_227_; lean_object* v_numParams_228_; lean_object* v___x_229_; uint8_t v___x_230_; 
v_val_227_ = lean_ctor_get(v_val_226_, 0);
lean_inc_ref(v_val_227_);
lean_dec_ref_known(v_val_226_, 1);
v_numParams_228_ = lean_ctor_get(v_val_227_, 1);
lean_inc(v_numParams_228_);
lean_dec_ref(v_val_227_);
v___x_229_ = lean_unsigned_to_nat(0u);
v___x_230_ = lean_nat_dec_eq(v_numParams_228_, v___x_229_);
lean_dec(v_numParams_228_);
if (v___x_230_ == 0)
{
v___y_217_ = v_b_215_;
goto v___jp_216_;
}
else
{
lean_object* v___x_231_; 
lean_inc(v___x_222_);
v___x_231_ = lean_array_push(v_b_215_, v___x_222_);
v___y_217_ = v___x_231_;
goto v___jp_216_;
}
}
else
{
lean_dec(v_val_226_);
v___y_217_ = v_b_215_;
goto v___jp_216_;
}
}
else
{
lean_dec(v___x_225_);
v___y_217_ = v_b_215_;
goto v___jp_216_;
}
}
else
{
v___y_217_ = v_b_215_;
goto v___jp_216_;
}
}
else
{
v___y_217_ = v_b_215_;
goto v___jp_216_;
}
}
else
{
lean_dec_ref(v_env_211_);
return v_b_215_;
}
v___jp_216_:
{
size_t v___x_218_; size_t v___x_219_; 
v___x_218_ = ((size_t)1ULL);
v___x_219_ = lean_usize_add(v_i_213_, v___x_218_);
v_i_213_ = v___x_219_;
v_b_215_ = v___y_217_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0___boxed(lean_object* v_env_232_, lean_object* v_as_233_, lean_object* v_i_234_, lean_object* v_stop_235_, lean_object* v_b_236_){
_start:
{
size_t v_i_boxed_237_; size_t v_stop_boxed_238_; lean_object* v_res_239_; 
v_i_boxed_237_ = lean_unbox_usize(v_i_234_);
lean_dec(v_i_234_);
v_stop_boxed_238_ = lean_unbox_usize(v_stop_235_);
lean_dec(v_stop_235_);
v_res_239_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0(v_env_232_, v_as_233_, v_i_boxed_237_, v_stop_boxed_238_, v_b_236_);
lean_dec_ref(v_as_233_);
return v_res_239_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_declaredTypes(lean_object* v_env_240_, lean_object* v_idx_241_){
_start:
{
lean_object* v___x_242_; lean_object* v_moduleData_243_; lean_object* v___x_244_; lean_object* v___x_245_; lean_object* v_constNames_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; uint8_t v___x_250_; 
v___x_242_ = l_Lean_Environment_header(v_env_240_);
v_moduleData_243_ = lean_ctor_get(v___x_242_, 6);
lean_inc_ref(v_moduleData_243_);
lean_dec_ref(v___x_242_);
v___x_244_ = l_Lean_instInhabitedModuleData_default;
v___x_245_ = lean_array_get(v___x_244_, v_moduleData_243_, v_idx_241_);
lean_dec_ref(v_moduleData_243_);
v_constNames_246_ = lean_ctor_get(v___x_245_, 1);
lean_inc_ref(v_constNames_246_);
lean_dec(v___x_245_);
v___x_247_ = lean_unsigned_to_nat(0u);
v___x_248_ = lean_array_get_size(v_constNames_246_);
v___x_249_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_sourceDefinitions___closed__0));
v___x_250_ = lean_nat_dec_lt(v___x_247_, v___x_248_);
if (v___x_250_ == 0)
{
lean_dec_ref(v_constNames_246_);
lean_dec_ref(v_env_240_);
return v___x_249_;
}
else
{
uint8_t v___x_251_; 
v___x_251_ = lean_nat_dec_le(v___x_248_, v___x_248_);
if (v___x_251_ == 0)
{
if (v___x_250_ == 0)
{
lean_dec_ref(v_constNames_246_);
lean_dec_ref(v_env_240_);
return v___x_249_;
}
else
{
size_t v___x_252_; size_t v___x_253_; lean_object* v___x_254_; 
v___x_252_ = ((size_t)0ULL);
v___x_253_ = lean_usize_of_nat(v___x_248_);
v___x_254_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0(v_env_240_, v_constNames_246_, v___x_252_, v___x_253_, v___x_249_);
lean_dec_ref(v_constNames_246_);
return v___x_254_;
}
}
else
{
size_t v___x_255_; size_t v___x_256_; lean_object* v___x_257_; 
v___x_255_ = ((size_t)0ULL);
v___x_256_ = lean_usize_of_nat(v___x_248_);
v___x_257_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_declaredTypes_spec__0(v_env_240_, v_constNames_246_, v___x_255_, v___x_256_, v___x_249_);
lean_dec_ref(v_constNames_246_);
return v___x_257_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_declaredTypes___boxed(lean_object* v_env_258_, lean_object* v_idx_259_){
_start:
{
lean_object* v_res_260_; 
v_res_260_ = lp_leanfran_x2dcpp_Leanfran_Module_declaredTypes(v_env_258_, v_idx_259_);
lean_dec(v_idx_259_);
return v_res_260_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_Declarations(uint8_t builtin) {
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
res = initialize_Lean(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
