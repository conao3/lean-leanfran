// Lean compiler output
// Module: Leanfran.Module.SearchPath
// Imports: public import Init public meta import Init public import Lean.Environment public import Lean.Util.Path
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
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(lean_object*, uint8_t);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_uset(lean_object*, size_t, lean_object*);
lean_object* l_Lean_SearchPath_findWithExt(lean_object*, lean_object*, lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_Lean_initSearchPath(lean_object*, lean_object*);
extern lean_object* l_Lean_searchPathRef;
lean_object* lean_st_ref_get(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
extern lean_object* l_Lean_Options_empty;
lean_object* l_Lean_importModules(lean_object*, lean_object*, uint32_t, lean_object*, uint8_t, uint8_t, uint8_t, lean_object*);
lean_object* l_Lean_findSysroot(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = "no .olean for "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 20, .m_capacity = 20, .m_length = 19, .m_data = " in the search path"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_distinct___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_distinct___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "olean"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "lean"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll(lean_object*, lean_object*, uint8_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_missingOlean(lean_object* v_module_3_){
_start:
{
lean_object* v___x_4_; uint8_t v___x_5_; lean_object* v___x_6_; lean_object* v___x_7_; lean_object* v___x_8_; lean_object* v___x_9_; 
v___x_4_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__0));
v___x_5_ = 1;
v___x_6_ = l_Lean_Name_toStringWithToken___at___00Lean_Name_toString_spec__0(v_module_3_, v___x_5_);
v___x_7_ = lean_string_append(v___x_4_, v___x_6_);
lean_dec_ref(v___x_6_);
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_missingOlean___closed__1));
v___x_9_ = lean_string_append(v___x_7_, v___x_8_);
return v___x_9_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0(lean_object* v_a_10_, lean_object* v_as_11_, size_t v_i_12_, size_t v_stop_13_){
_start:
{
uint8_t v___x_14_; 
v___x_14_ = lean_usize_dec_eq(v_i_12_, v_stop_13_);
if (v___x_14_ == 0)
{
lean_object* v___x_15_; uint8_t v___x_16_; 
v___x_15_ = lean_array_uget_borrowed(v_as_11_, v_i_12_);
v___x_16_ = lean_name_eq(v_a_10_, v___x_15_);
if (v___x_16_ == 0)
{
size_t v___x_17_; size_t v___x_18_; 
v___x_17_ = ((size_t)1ULL);
v___x_18_ = lean_usize_add(v_i_12_, v___x_17_);
v_i_12_ = v___x_18_;
goto _start;
}
else
{
return v___x_16_;
}
}
else
{
uint8_t v___x_20_; 
v___x_20_ = 0;
return v___x_20_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0___boxed(lean_object* v_a_21_, lean_object* v_as_22_, lean_object* v_i_23_, lean_object* v_stop_24_){
_start:
{
size_t v_i_boxed_25_; size_t v_stop_boxed_26_; uint8_t v_res_27_; lean_object* v_r_28_; 
v_i_boxed_25_ = lean_unbox_usize(v_i_23_);
lean_dec(v_i_23_);
v_stop_boxed_26_ = lean_unbox_usize(v_stop_24_);
lean_dec(v_stop_24_);
v_res_27_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0(v_a_21_, v_as_22_, v_i_boxed_25_, v_stop_boxed_26_);
lean_dec_ref(v_as_22_);
lean_dec(v_a_21_);
v_r_28_ = lean_box(v_res_27_);
return v_r_28_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(lean_object* v_as_29_, lean_object* v_a_30_){
_start:
{
lean_object* v___x_31_; lean_object* v___x_32_; uint8_t v___x_33_; 
v___x_31_ = lean_unsigned_to_nat(0u);
v___x_32_ = lean_array_get_size(v_as_29_);
v___x_33_ = lean_nat_dec_lt(v___x_31_, v___x_32_);
if (v___x_33_ == 0)
{
return v___x_33_;
}
else
{
if (v___x_33_ == 0)
{
return v___x_33_;
}
else
{
size_t v___x_34_; size_t v___x_35_; uint8_t v___x_36_; 
v___x_34_ = ((size_t)0ULL);
v___x_35_ = lean_usize_of_nat(v___x_32_);
v___x_36_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Array_contains___at___00Leanfran_Module_distinct_spec__0_spec__0(v_a_30_, v_as_29_, v___x_34_, v___x_35_);
return v___x_36_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0___boxed(lean_object* v_as_37_, lean_object* v_a_38_){
_start:
{
uint8_t v_res_39_; lean_object* v_r_40_; 
v_res_39_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(v_as_37_, v_a_38_);
lean_dec(v_a_38_);
lean_dec_ref(v_as_37_);
v_r_40_ = lean_box(v_res_39_);
return v_r_40_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1(lean_object* v_as_41_, size_t v_i_42_, size_t v_stop_43_, lean_object* v_b_44_){
_start:
{
lean_object* v___y_46_; uint8_t v___x_50_; 
v___x_50_ = lean_usize_dec_eq(v_i_42_, v_stop_43_);
if (v___x_50_ == 0)
{
lean_object* v___x_51_; uint8_t v___x_52_; 
v___x_51_ = lean_array_uget_borrowed(v_as_41_, v_i_42_);
v___x_52_ = lp_leanfran_x2dcpp_Array_contains___at___00Leanfran_Module_distinct_spec__0(v_b_44_, v___x_51_);
if (v___x_52_ == 0)
{
lean_object* v___x_53_; 
lean_inc(v___x_51_);
v___x_53_ = lean_array_push(v_b_44_, v___x_51_);
v___y_46_ = v___x_53_;
goto v___jp_45_;
}
else
{
v___y_46_ = v_b_44_;
goto v___jp_45_;
}
}
else
{
return v_b_44_;
}
v___jp_45_:
{
size_t v___x_47_; size_t v___x_48_; 
v___x_47_ = ((size_t)1ULL);
v___x_48_ = lean_usize_add(v_i_42_, v___x_47_);
v_i_42_ = v___x_48_;
v_b_44_ = v___y_46_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1___boxed(lean_object* v_as_54_, lean_object* v_i_55_, lean_object* v_stop_56_, lean_object* v_b_57_){
_start:
{
size_t v_i_boxed_58_; size_t v_stop_boxed_59_; lean_object* v_res_60_; 
v_i_boxed_58_ = lean_unbox_usize(v_i_55_);
lean_dec(v_i_55_);
v_stop_boxed_59_ = lean_unbox_usize(v_stop_56_);
lean_dec(v_stop_56_);
v_res_60_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1(v_as_54_, v_i_boxed_58_, v_stop_boxed_59_, v_b_57_);
lean_dec_ref(v_as_54_);
return v_res_60_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct(lean_object* v_modules_63_){
_start:
{
lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; uint8_t v___x_67_; 
v___x_64_ = lean_unsigned_to_nat(0u);
v___x_65_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_distinct___closed__0));
v___x_66_ = lean_array_get_size(v_modules_63_);
v___x_67_ = lean_nat_dec_lt(v___x_64_, v___x_66_);
if (v___x_67_ == 0)
{
return v___x_65_;
}
else
{
uint8_t v___x_68_; 
v___x_68_ = lean_nat_dec_le(v___x_66_, v___x_66_);
if (v___x_68_ == 0)
{
if (v___x_67_ == 0)
{
return v___x_65_;
}
else
{
size_t v___x_69_; size_t v___x_70_; lean_object* v___x_71_; 
v___x_69_ = ((size_t)0ULL);
v___x_70_ = lean_usize_of_nat(v___x_66_);
v___x_71_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1(v_modules_63_, v___x_69_, v___x_70_, v___x_65_);
return v___x_71_;
}
}
else
{
size_t v___x_72_; size_t v___x_73_; lean_object* v___x_74_; 
v___x_72_ = ((size_t)0ULL);
v___x_73_ = lean_usize_of_nat(v___x_66_);
v___x_74_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Module_distinct_spec__1(v_modules_63_, v___x_72_, v___x_73_, v___x_65_);
return v___x_74_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_distinct___boxed(lean_object* v_modules_75_){
_start:
{
lean_object* v_res_76_; 
v_res_76_ = lp_leanfran_x2dcpp_Leanfran_Module_distinct(v_modules_75_);
lean_dec_ref(v_modules_75_);
return v_res_76_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(size_t v_sz_77_, size_t v_i_78_, lean_object* v_bs_79_){
_start:
{
uint8_t v___x_80_; 
v___x_80_ = lean_usize_dec_lt(v_i_78_, v_sz_77_);
if (v___x_80_ == 0)
{
return v_bs_79_;
}
else
{
lean_object* v_v_81_; lean_object* v___x_82_; lean_object* v_bs_x27_83_; uint8_t v___x_84_; lean_object* v___x_85_; size_t v___x_86_; size_t v___x_87_; lean_object* v___x_88_; 
v_v_81_ = lean_array_uget(v_bs_79_, v_i_78_);
v___x_82_ = lean_unsigned_to_nat(0u);
v_bs_x27_83_ = lean_array_uset(v_bs_79_, v_i_78_, v___x_82_);
v___x_84_ = 0;
v___x_85_ = lean_alloc_ctor(0, 1, 3);
lean_ctor_set(v___x_85_, 0, v_v_81_);
lean_ctor_set_uint8(v___x_85_, sizeof(void*)*1, v___x_84_);
lean_ctor_set_uint8(v___x_85_, sizeof(void*)*1 + 1, v___x_80_);
lean_ctor_set_uint8(v___x_85_, sizeof(void*)*1 + 2, v___x_84_);
v___x_86_ = ((size_t)1ULL);
v___x_87_ = lean_usize_add(v_i_78_, v___x_86_);
v___x_88_ = lean_array_uset(v_bs_x27_83_, v_i_78_, v___x_85_);
v_i_78_ = v___x_87_;
v_bs_79_ = v___x_88_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1___boxed(lean_object* v_sz_90_, lean_object* v_i_91_, lean_object* v_bs_92_){
_start:
{
size_t v_sz_boxed_93_; size_t v_i_boxed_94_; lean_object* v_res_95_; 
v_sz_boxed_93_ = lean_unbox_usize(v_sz_90_);
lean_dec(v_sz_90_);
v_i_boxed_94_ = lean_unbox_usize(v_i_91_);
lean_dec(v_i_91_);
v_res_95_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(v_sz_boxed_93_, v_i_boxed_94_, v_bs_92_);
return v_res_95_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0(lean_object* v_val_100_, lean_object* v_as_101_, size_t v_sz_102_, size_t v_i_103_, lean_object* v_b_104_){
_start:
{
uint8_t v___x_106_; 
v___x_106_ = lean_usize_dec_lt(v_i_103_, v_sz_102_);
if (v___x_106_ == 0)
{
lean_object* v___x_107_; 
lean_dec(v_val_100_);
v___x_107_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_107_, 0, v_b_104_);
return v___x_107_;
}
else
{
lean_object* v___x_108_; lean_object* v___x_109_; lean_object* v_a_110_; lean_object* v___x_116_; lean_object* v___x_117_; 
lean_dec_ref(v_b_104_);
v___x_108_ = lean_box(0);
v___x_109_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__0));
v_a_110_ = lean_array_uget_borrowed(v_as_101_, v_i_103_);
v___x_116_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__1));
lean_inc(v_a_110_);
lean_inc(v_val_100_);
v___x_117_ = l_Lean_SearchPath_findWithExt(v_val_100_, v___x_116_, v_a_110_);
if (lean_obj_tag(v___x_117_) == 0)
{
lean_object* v_a_118_; 
v_a_118_ = lean_ctor_get(v___x_117_, 0);
lean_inc(v_a_118_);
lean_dec_ref_known(v___x_117_, 1);
if (lean_obj_tag(v_a_118_) == 0)
{
lean_dec(v_val_100_);
goto v___jp_111_;
}
else
{
lean_object* v_val_119_; uint8_t v___x_120_; 
v_val_119_ = lean_ctor_get(v_a_118_, 0);
lean_inc(v_val_119_);
lean_dec_ref_known(v_a_118_, 1);
v___x_120_ = l_System_FilePath_pathExists(v_val_119_);
lean_dec(v_val_119_);
if (v___x_120_ == 0)
{
lean_dec(v_val_100_);
goto v___jp_111_;
}
else
{
size_t v___x_121_; size_t v___x_122_; 
v___x_121_ = ((size_t)1ULL);
v___x_122_ = lean_usize_add(v_i_103_, v___x_121_);
v_i_103_ = v___x_122_;
v_b_104_ = v___x_109_;
goto _start;
}
}
}
else
{
lean_object* v_a_124_; lean_object* v___x_126_; uint8_t v_isShared_127_; uint8_t v_isSharedCheck_131_; 
lean_dec(v_val_100_);
v_a_124_ = lean_ctor_get(v___x_117_, 0);
v_isSharedCheck_131_ = !lean_is_exclusive(v___x_117_);
if (v_isSharedCheck_131_ == 0)
{
v___x_126_ = v___x_117_;
v_isShared_127_ = v_isSharedCheck_131_;
goto v_resetjp_125_;
}
else
{
lean_inc(v_a_124_);
lean_dec(v___x_117_);
v___x_126_ = lean_box(0);
v_isShared_127_ = v_isSharedCheck_131_;
goto v_resetjp_125_;
}
v_resetjp_125_:
{
lean_object* v___x_129_; 
if (v_isShared_127_ == 0)
{
v___x_129_ = v___x_126_;
goto v_reusejp_128_;
}
else
{
lean_object* v_reuseFailAlloc_130_; 
v_reuseFailAlloc_130_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_130_, 0, v_a_124_);
v___x_129_ = v_reuseFailAlloc_130_;
goto v_reusejp_128_;
}
v_reusejp_128_:
{
return v___x_129_;
}
}
}
v___jp_111_:
{
lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; 
lean_inc(v_a_110_);
v___x_112_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_112_, 0, v_a_110_);
v___x_113_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_113_, 0, v___x_112_);
v___x_114_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_114_, 0, v___x_113_);
lean_ctor_set(v___x_114_, 1, v___x_108_);
v___x_115_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_115_, 0, v___x_114_);
return v___x_115_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___boxed(lean_object* v_val_132_, lean_object* v_as_133_, lean_object* v_sz_134_, lean_object* v_i_135_, lean_object* v_b_136_, lean_object* v___y_137_){
_start:
{
size_t v_sz_boxed_138_; size_t v_i_boxed_139_; lean_object* v_res_140_; 
v_sz_boxed_138_ = lean_unbox_usize(v_sz_134_);
lean_dec(v_sz_134_);
v_i_boxed_139_ = lean_unbox_usize(v_i_135_);
lean_dec(v_i_135_);
v_res_140_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0(v_val_132_, v_as_133_, v_sz_boxed_138_, v_i_boxed_139_, v_b_136_);
lean_dec_ref(v_as_133_);
return v_res_140_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll(lean_object* v_searchPath_144_, lean_object* v_modules_145_, uint8_t v_loadExts_146_, lean_object* v_sysroot_x3f_147_){
_start:
{
lean_object* v_a_150_; 
if (lean_obj_tag(v_sysroot_x3f_147_) == 0)
{
lean_object* v___x_211_; lean_object* v___x_212_; 
v___x_211_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__1));
v___x_212_ = l_Lean_findSysroot(v___x_211_);
if (lean_obj_tag(v___x_212_) == 0)
{
lean_object* v_a_213_; 
v_a_213_ = lean_ctor_get(v___x_212_, 0);
lean_inc(v_a_213_);
lean_dec_ref_known(v___x_212_, 1);
v_a_150_ = v_a_213_;
goto v___jp_149_;
}
else
{
lean_object* v_a_214_; lean_object* v___x_216_; uint8_t v_isShared_217_; uint8_t v_isSharedCheck_221_; 
lean_dec_ref(v_searchPath_144_);
v_a_214_ = lean_ctor_get(v___x_212_, 0);
v_isSharedCheck_221_ = !lean_is_exclusive(v___x_212_);
if (v_isSharedCheck_221_ == 0)
{
v___x_216_ = v___x_212_;
v_isShared_217_ = v_isSharedCheck_221_;
goto v_resetjp_215_;
}
else
{
lean_inc(v_a_214_);
lean_dec(v___x_212_);
v___x_216_ = lean_box(0);
v_isShared_217_ = v_isSharedCheck_221_;
goto v_resetjp_215_;
}
v_resetjp_215_:
{
lean_object* v___x_219_; 
if (v_isShared_217_ == 0)
{
v___x_219_ = v___x_216_;
goto v_reusejp_218_;
}
else
{
lean_object* v_reuseFailAlloc_220_; 
v_reuseFailAlloc_220_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_220_, 0, v_a_214_);
v___x_219_ = v_reuseFailAlloc_220_;
goto v_reusejp_218_;
}
v_reusejp_218_:
{
return v___x_219_;
}
}
}
}
else
{
lean_object* v_val_222_; 
v_val_222_ = lean_ctor_get(v_sysroot_x3f_147_, 0);
lean_inc(v_val_222_);
lean_dec_ref_known(v_sysroot_x3f_147_, 1);
v_a_150_ = v_val_222_;
goto v___jp_149_;
}
v___jp_149_:
{
lean_object* v___x_151_; lean_object* v___x_152_; 
v___x_151_ = lean_array_to_list(v_searchPath_144_);
v___x_152_ = l_Lean_initSearchPath(v_a_150_, v___x_151_);
if (lean_obj_tag(v___x_152_) == 0)
{
lean_object* v___x_153_; lean_object* v___x_154_; lean_object* v___x_155_; lean_object* v___x_156_; size_t v_sz_157_; size_t v___x_158_; lean_object* v___x_159_; 
lean_dec_ref_known(v___x_152_, 1);
v___x_153_ = l_Lean_searchPathRef;
v___x_154_ = lean_st_ref_get(v___x_153_);
v___x_155_ = lp_leanfran_x2dcpp_Leanfran_Module_distinct(v_modules_145_);
v___x_156_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0___closed__0));
v_sz_157_ = lean_array_size(v___x_155_);
v___x_158_ = ((size_t)0ULL);
v___x_159_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Module_importAll_spec__0(v___x_154_, v___x_155_, v_sz_157_, v___x_158_, v___x_156_);
if (lean_obj_tag(v___x_159_) == 0)
{
lean_object* v_a_160_; lean_object* v___x_162_; uint8_t v_isShared_163_; uint8_t v_isSharedCheck_194_; 
v_a_160_ = lean_ctor_get(v___x_159_, 0);
v_isSharedCheck_194_ = !lean_is_exclusive(v___x_159_);
if (v_isSharedCheck_194_ == 0)
{
v___x_162_ = v___x_159_;
v_isShared_163_ = v_isSharedCheck_194_;
goto v_resetjp_161_;
}
else
{
lean_inc(v_a_160_);
lean_dec(v___x_159_);
v___x_162_ = lean_box(0);
v_isShared_163_ = v_isSharedCheck_194_;
goto v_resetjp_161_;
}
v_resetjp_161_:
{
lean_object* v_fst_164_; 
v_fst_164_ = lean_ctor_get(v_a_160_, 0);
lean_inc(v_fst_164_);
lean_dec(v_a_160_);
if (lean_obj_tag(v_fst_164_) == 0)
{
lean_object* v___x_165_; lean_object* v___x_166_; uint32_t v___x_167_; lean_object* v___x_168_; uint8_t v___x_169_; uint8_t v___x_170_; lean_object* v___x_171_; lean_object* v___x_172_; 
lean_del_object(v___x_162_);
v___x_165_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_mapMUnsafe_map___at___00Leanfran_Module_importAll_spec__1(v_sz_157_, v___x_158_, v___x_155_);
v___x_166_ = l_Lean_Options_empty;
v___x_167_ = 1024;
v___x_168_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Module_importAll___closed__0));
v___x_169_ = 0;
v___x_170_ = 2;
v___x_171_ = lean_box(1);
v___x_172_ = l_Lean_importModules(v___x_165_, v___x_166_, v___x_167_, v___x_168_, v___x_169_, v_loadExts_146_, v___x_170_, v___x_171_);
if (lean_obj_tag(v___x_172_) == 0)
{
lean_object* v_a_173_; lean_object* v___x_175_; uint8_t v_isShared_176_; uint8_t v_isSharedCheck_181_; 
v_a_173_ = lean_ctor_get(v___x_172_, 0);
v_isSharedCheck_181_ = !lean_is_exclusive(v___x_172_);
if (v_isSharedCheck_181_ == 0)
{
v___x_175_ = v___x_172_;
v_isShared_176_ = v_isSharedCheck_181_;
goto v_resetjp_174_;
}
else
{
lean_inc(v_a_173_);
lean_dec(v___x_172_);
v___x_175_ = lean_box(0);
v_isShared_176_ = v_isSharedCheck_181_;
goto v_resetjp_174_;
}
v_resetjp_174_:
{
lean_object* v___x_177_; lean_object* v___x_179_; 
v___x_177_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_177_, 0, v_a_173_);
if (v_isShared_176_ == 0)
{
lean_ctor_set(v___x_175_, 0, v___x_177_);
v___x_179_ = v___x_175_;
goto v_reusejp_178_;
}
else
{
lean_object* v_reuseFailAlloc_180_; 
v_reuseFailAlloc_180_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_180_, 0, v___x_177_);
v___x_179_ = v_reuseFailAlloc_180_;
goto v_reusejp_178_;
}
v_reusejp_178_:
{
return v___x_179_;
}
}
}
else
{
lean_object* v_a_182_; lean_object* v___x_184_; uint8_t v_isShared_185_; uint8_t v_isSharedCheck_189_; 
v_a_182_ = lean_ctor_get(v___x_172_, 0);
v_isSharedCheck_189_ = !lean_is_exclusive(v___x_172_);
if (v_isSharedCheck_189_ == 0)
{
v___x_184_ = v___x_172_;
v_isShared_185_ = v_isSharedCheck_189_;
goto v_resetjp_183_;
}
else
{
lean_inc(v_a_182_);
lean_dec(v___x_172_);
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
v_reuseFailAlloc_188_ = lean_alloc_ctor(1, 1, 0);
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
}
else
{
lean_object* v_val_190_; lean_object* v___x_192_; 
lean_dec_ref(v___x_155_);
v_val_190_ = lean_ctor_get(v_fst_164_, 0);
lean_inc(v_val_190_);
lean_dec_ref_known(v_fst_164_, 1);
if (v_isShared_163_ == 0)
{
lean_ctor_set(v___x_162_, 0, v_val_190_);
v___x_192_ = v___x_162_;
goto v_reusejp_191_;
}
else
{
lean_object* v_reuseFailAlloc_193_; 
v_reuseFailAlloc_193_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_193_, 0, v_val_190_);
v___x_192_ = v_reuseFailAlloc_193_;
goto v_reusejp_191_;
}
v_reusejp_191_:
{
return v___x_192_;
}
}
}
}
else
{
lean_object* v_a_195_; lean_object* v___x_197_; uint8_t v_isShared_198_; uint8_t v_isSharedCheck_202_; 
lean_dec_ref(v___x_155_);
v_a_195_ = lean_ctor_get(v___x_159_, 0);
v_isSharedCheck_202_ = !lean_is_exclusive(v___x_159_);
if (v_isSharedCheck_202_ == 0)
{
v___x_197_ = v___x_159_;
v_isShared_198_ = v_isSharedCheck_202_;
goto v_resetjp_196_;
}
else
{
lean_inc(v_a_195_);
lean_dec(v___x_159_);
v___x_197_ = lean_box(0);
v_isShared_198_ = v_isSharedCheck_202_;
goto v_resetjp_196_;
}
v_resetjp_196_:
{
lean_object* v___x_200_; 
if (v_isShared_198_ == 0)
{
v___x_200_ = v___x_197_;
goto v_reusejp_199_;
}
else
{
lean_object* v_reuseFailAlloc_201_; 
v_reuseFailAlloc_201_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_201_, 0, v_a_195_);
v___x_200_ = v_reuseFailAlloc_201_;
goto v_reusejp_199_;
}
v_reusejp_199_:
{
return v___x_200_;
}
}
}
}
else
{
lean_object* v_a_203_; lean_object* v___x_205_; uint8_t v_isShared_206_; uint8_t v_isSharedCheck_210_; 
v_a_203_ = lean_ctor_get(v___x_152_, 0);
v_isSharedCheck_210_ = !lean_is_exclusive(v___x_152_);
if (v_isSharedCheck_210_ == 0)
{
v___x_205_ = v___x_152_;
v_isShared_206_ = v_isSharedCheck_210_;
goto v_resetjp_204_;
}
else
{
lean_inc(v_a_203_);
lean_dec(v___x_152_);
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
v_reuseFailAlloc_209_ = lean_alloc_ctor(1, 1, 0);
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
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Module_importAll___boxed(lean_object* v_searchPath_223_, lean_object* v_modules_224_, lean_object* v_loadExts_225_, lean_object* v_sysroot_x3f_226_, lean_object* v_a_227_){
_start:
{
uint8_t v_loadExts_boxed_228_; lean_object* v_res_229_; 
v_loadExts_boxed_228_ = lean_unbox(v_loadExts_225_);
v_res_229_ = lp_leanfran_x2dcpp_Leanfran_Module_importAll(v_searchPath_223_, v_modules_224_, v_loadExts_boxed_228_, v_sysroot_x3f_226_);
lean_dec_ref(v_modules_224_);
return v_res_229_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Environment(uint8_t builtin);
lean_object* initialize_Lean_Util_Path(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Module_SearchPath(uint8_t builtin) {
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
res = initialize_Lean_Environment(builtin);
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
