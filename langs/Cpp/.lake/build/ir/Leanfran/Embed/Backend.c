// Lean compiler output
// Module: Leanfran.Embed.Backend
// Imports: public import Init public meta import Init public import Leanfran.Embed.Types public import Leanfran.Config public import Leanfran.Header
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
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_head_x3f___redArg(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
uint8_t l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
extern lean_object* l_Lean_versionString;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__0_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "/"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1(lean_object* v_backend_1_, lean_object* v_as_2_, size_t v_i_3_, size_t v_stop_4_, lean_object* v_b_5_){
_start:
{
lean_object* v___y_7_; uint8_t v___x_11_; 
v___x_11_ = lean_usize_dec_eq(v_i_3_, v_stop_4_);
if (v___x_11_ == 0)
{
lean_object* v___x_12_; lean_object* v_name_13_; lean_object* v_lang_14_; uint8_t v___x_15_; 
v___x_12_ = lean_array_uget_borrowed(v_as_2_, v_i_3_);
v_name_13_ = lean_ctor_get(v___x_12_, 0);
v_lang_14_ = lean_ctor_get(v_backend_1_, 0);
v___x_15_ = lean_string_dec_eq(v_name_13_, v_lang_14_);
if (v___x_15_ == 0)
{
v___y_7_ = v_b_5_;
goto v___jp_6_;
}
else
{
lean_object* v___x_16_; 
lean_inc(v___x_12_);
v___x_16_ = lean_array_push(v_b_5_, v___x_12_);
v___y_7_ = v___x_16_;
goto v___jp_6_;
}
}
else
{
return v_b_5_;
}
v___jp_6_:
{
size_t v___x_8_; size_t v___x_9_; 
v___x_8_ = ((size_t)1ULL);
v___x_9_ = lean_usize_add(v_i_3_, v___x_8_);
v_i_3_ = v___x_9_;
v_b_5_ = v___y_7_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1___boxed(lean_object* v_backend_17_, lean_object* v_as_18_, lean_object* v_i_19_, lean_object* v_stop_20_, lean_object* v_b_21_){
_start:
{
size_t v_i_boxed_22_; size_t v_stop_boxed_23_; lean_object* v_res_24_; 
v_i_boxed_22_ = lean_unbox_usize(v_i_19_);
lean_dec(v_i_19_);
v_stop_boxed_23_ = lean_unbox_usize(v_stop_20_);
lean_dec(v_stop_20_);
v_res_24_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1(v_backend_17_, v_as_18_, v_i_boxed_22_, v_stop_boxed_23_, v_b_21_);
lean_dec_ref(v_as_18_);
lean_dec_ref(v_backend_17_);
return v_res_24_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(lean_object* v_as_25_, size_t v_i_26_, size_t v_stop_27_, lean_object* v_b_28_){
_start:
{
uint8_t v___x_29_; 
v___x_29_ = lean_usize_dec_eq(v_i_26_, v_stop_27_);
if (v___x_29_ == 0)
{
lean_object* v___x_30_; lean_object* v_modules_31_; lean_object* v___x_32_; size_t v___x_33_; size_t v___x_34_; 
v___x_30_ = lean_array_uget_borrowed(v_as_25_, v_i_26_);
v_modules_31_ = lean_ctor_get(v___x_30_, 2);
v___x_32_ = l_Array_append___redArg(v_b_28_, v_modules_31_);
v___x_33_ = ((size_t)1ULL);
v___x_34_ = lean_usize_add(v_i_26_, v___x_33_);
v_i_26_ = v___x_34_;
v_b_28_ = v___x_32_;
goto _start;
}
else
{
return v_b_28_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0___boxed(lean_object* v_as_36_, lean_object* v_i_37_, lean_object* v_stop_38_, lean_object* v_b_39_){
_start:
{
size_t v_i_boxed_40_; size_t v_stop_boxed_41_; lean_object* v_res_42_; 
v_i_boxed_40_ = lean_unbox_usize(v_i_37_);
lean_dec(v_i_37_);
v_stop_boxed_41_ = lean_unbox_usize(v_stop_38_);
lean_dec(v_stop_38_);
v_res_42_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(v_as_36_, v_i_boxed_40_, v_stop_boxed_41_, v_b_39_);
lean_dec_ref(v_as_36_);
return v_res_42_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(lean_object* v_backend_47_){
_start:
{
lean_object* v___y_49_; lean_object* v_languages_57_; lean_object* v___x_58_; lean_object* v___x_59_; lean_object* v___x_60_; uint8_t v___x_61_; 
v_languages_57_ = lean_ctor_get(v_backend_47_, 3);
v___x_58_ = lean_unsigned_to_nat(0u);
v___x_59_ = lean_array_get_size(v_languages_57_);
v___x_60_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__1));
v___x_61_ = lean_nat_dec_lt(v___x_58_, v___x_59_);
if (v___x_61_ == 0)
{
v___y_49_ = v___x_60_;
goto v___jp_48_;
}
else
{
uint8_t v___x_62_; 
v___x_62_ = lean_nat_dec_le(v___x_59_, v___x_59_);
if (v___x_62_ == 0)
{
if (v___x_61_ == 0)
{
v___y_49_ = v___x_60_;
goto v___jp_48_;
}
else
{
size_t v___x_63_; size_t v___x_64_; lean_object* v___x_65_; 
v___x_63_ = ((size_t)0ULL);
v___x_64_ = lean_usize_of_nat(v___x_59_);
v___x_65_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1(v_backend_47_, v_languages_57_, v___x_63_, v___x_64_, v___x_60_);
v___y_49_ = v___x_65_;
goto v___jp_48_;
}
}
else
{
size_t v___x_66_; size_t v___x_67_; lean_object* v___x_68_; 
v___x_66_ = ((size_t)0ULL);
v___x_67_ = lean_usize_of_nat(v___x_59_);
v___x_68_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__1(v_backend_47_, v_languages_57_, v___x_66_, v___x_67_, v___x_60_);
v___y_49_ = v___x_68_;
goto v___jp_48_;
}
}
v___jp_48_:
{
lean_object* v___x_50_; lean_object* v___x_51_; lean_object* v___x_52_; uint8_t v___x_53_; 
v___x_50_ = lean_unsigned_to_nat(0u);
v___x_51_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___closed__0));
v___x_52_ = lean_array_get_size(v___y_49_);
v___x_53_ = lean_nat_dec_lt(v___x_50_, v___x_52_);
if (v___x_53_ == 0)
{
lean_dec_ref(v___y_49_);
return v___x_51_;
}
else
{
size_t v___x_54_; size_t v___x_55_; lean_object* v___x_56_; 
v___x_54_ = ((size_t)0ULL);
v___x_55_ = lean_usize_of_nat(v___x_52_);
v___x_56_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_foldlMUnsafe_fold___at___00Leanfran_Embed_Backend_modules_spec__0(v___y_49_, v___x_54_, v___x_55_, v___x_51_);
lean_dec_ref(v___y_49_);
return v___x_56_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules___boxed(lean_object* v_backend_69_){
_start:
{
lean_object* v_res_70_; 
v_res_70_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(v_backend_69_);
lean_dec_ref(v_backend_69_);
return v_res_70_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated(lean_object* v_backend_72_, lean_object* v_header_73_){
_start:
{
lean_object* v_lang_74_; lean_object* v_module_x3f_75_; lean_object* v_lang_76_; uint8_t v___x_77_; 
v_lang_74_ = lean_ctor_get(v_header_73_, 0);
v_module_x3f_75_ = lean_ctor_get(v_header_73_, 2);
v_lang_76_ = lean_ctor_get(v_backend_72_, 0);
v___x_77_ = lean_string_dec_eq(v_lang_74_, v_lang_76_);
if (v___x_77_ == 0)
{
return v___x_77_;
}
else
{
if (lean_obj_tag(v_module_x3f_75_) == 0)
{
return v___x_77_;
}
else
{
lean_object* v_val_78_; lean_object* v___x_79_; lean_object* v___x_80_; lean_object* v___x_81_; lean_object* v___x_82_; lean_object* v___x_83_; 
v_val_78_ = lean_ctor_get(v_module_x3f_75_, 0);
v___x_79_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___closed__0));
v___x_80_ = lean_unsigned_to_nat(0u);
v___x_81_ = lean_box(0);
v___x_82_ = l_String_splitOnAux(v_val_78_, v___x_79_, v___x_80_, v___x_80_, v___x_80_, v___x_81_);
v___x_83_ = l_List_head_x3f___redArg(v___x_82_);
lean_dec(v___x_82_);
if (lean_obj_tag(v___x_83_) == 0)
{
uint8_t v___x_84_; 
v___x_84_ = 0;
return v___x_84_;
}
else
{
lean_object* v_val_85_; lean_object* v___x_86_; uint8_t v___x_87_; 
v_val_85_ = lean_ctor_get(v___x_83_, 0);
lean_inc(v_val_85_);
lean_dec_ref_known(v___x_83_, 1);
v___x_86_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_modules(v_backend_72_);
v___x_87_ = l_Array_contains___at___00Lean_Parser_mkTokenAndFixPos_spec__0(v___x_86_, v_val_85_);
lean_dec(v_val_85_);
lean_dec_ref(v___x_86_);
return v___x_87_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated___boxed(lean_object* v_backend_88_, lean_object* v_header_89_){
_start:
{
uint8_t v_res_90_; lean_object* v_r_91_; 
v_res_90_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated(v_backend_88_, v_header_89_);
lean_dec_ref(v_header_89_);
lean_dec_ref(v_backend_88_);
v_r_91_ = lean_box(v_res_90_);
return v_r_91_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler(lean_object* v_backend_93_){
_start:
{
lean_object* v_generatorVersion_94_; lean_object* v___x_95_; lean_object* v___x_96_; lean_object* v___x_97_; lean_object* v___x_98_; 
v_generatorVersion_94_ = lean_ctor_get(v_backend_93_, 1);
lean_inc_ref(v_generatorVersion_94_);
lean_dec_ref(v_backend_93_);
v___x_95_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Backend_compiler___closed__0));
v___x_96_ = lean_string_append(v_generatorVersion_94_, v___x_95_);
v___x_97_ = l_Lean_versionString;
v___x_98_ = lean_string_append(v___x_96_, v___x_97_);
return v___x_98_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Types(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Config(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Header(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Backend(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Types(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Config(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Header(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
