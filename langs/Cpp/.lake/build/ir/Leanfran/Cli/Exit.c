// Lean compiler output
// Module: Leanfran.Cli.Exit
// Imports: public import Init public meta import Init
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
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(lean_object*);
lean_object* lean_io_error_to_string(lean_object*);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Cli_Exit_ok;
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Cli_Exit_unmet;
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usage;
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Cli_Exit_content;
LEAN_EXPORT uint32_t lp_leanfran_x2dcpp_Leanfran_Cli_Exit_environment;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_codes___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 159, .m_capacity = 159, .m_length = 158, .m_data = "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), 252 invalid parameters, 254 input that cannot be converted, 255 other errors"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_codes___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_codes___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_codes = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_codes___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = "leanfran: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 15, .m_capacity = 15, .m_length = 14, .m_data = ": no such file"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ": "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "see '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = " --help'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard___boxed(lean_object*, lean_object*);
static uint32_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_ok(void){
_start:
{
uint32_t v___x_1_; 
v___x_1_ = 0;
return v___x_1_;
}
}
static uint32_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_unmet(void){
_start:
{
uint32_t v___x_2_; 
v___x_2_ = 1;
return v___x_2_;
}
}
static uint32_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usage(void){
_start:
{
uint32_t v___x_3_; 
v___x_3_ = 252;
return v___x_3_;
}
}
static uint32_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_content(void){
_start:
{
uint32_t v___x_4_; 
v___x_4_ = 254;
return v___x_4_;
}
}
static uint32_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_environment(void){
_start:
{
uint32_t v___x_5_; 
v___x_5_ = 255;
return v___x_5_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(lean_object* v_text_9_){
_start:
{
lean_object* v___x_11_; lean_object* v___x_12_; lean_object* v___x_13_; 
v___x_11_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___closed__0));
v___x_12_ = lean_string_append(v___x_11_, v_text_9_);
v___x_13_ = l_IO_eprintln___at___00__private_Init_System_IO_0__IO_eprintlnAux_spec__0(v___x_12_);
return v___x_13_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message___boxed(lean_object* v_text_14_, lean_object* v_a_15_){
_start:
{
lean_object* v_res_16_; 
v_res_16_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v_text_14_);
lean_dec_ref(v_text_14_);
return v_res_16_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError(lean_object* v_file_20_, lean_object* v_error_21_){
_start:
{
if (lean_obj_tag(v_error_21_) == 11)
{
lean_object* v___x_22_; lean_object* v___x_23_; 
lean_dec_ref_known(v_error_21_, 2);
v___x_22_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__0));
v___x_23_ = lean_string_append(v_file_20_, v___x_22_);
return v___x_23_;
}
else
{
lean_object* v___x_24_; lean_object* v___x_25_; lean_object* v___x_26_; lean_object* v___x_27_; lean_object* v___x_28_; lean_object* v___x_29_; lean_object* v___x_30_; 
v___x_24_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__1));
v___x_25_ = lean_string_append(v_file_20_, v___x_24_);
v___x_26_ = lean_io_error_to_string(v_error_21_);
v___x_27_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fileError___closed__2));
v___x_28_ = lean_unsigned_to_nat(0u);
v___x_29_ = lean_box(0);
v___x_30_ = l_String_splitOnAux(v___x_26_, v___x_27_, v___x_28_, v___x_28_, v___x_28_, v___x_29_);
lean_dec_ref(v___x_26_);
if (lean_obj_tag(v___x_30_) == 0)
{
return v___x_25_;
}
else
{
lean_object* v_head_31_; lean_object* v___x_32_; 
v_head_31_ = lean_ctor_get(v___x_30_, 0);
lean_inc(v_head_31_);
lean_dec_ref_known(v___x_30_, 2);
v___x_32_ = lean_string_append(v___x_25_, v_head_31_);
lean_dec(v_head_31_);
return v___x_32_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t v_code_33_, lean_object* v_text_34_){
_start:
{
lean_object* v___x_36_; 
v___x_36_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v_text_34_);
if (lean_obj_tag(v___x_36_) == 0)
{
lean_object* v___x_38_; uint8_t v_isShared_39_; uint8_t v_isSharedCheck_44_; 
v_isSharedCheck_44_ = !lean_is_exclusive(v___x_36_);
if (v_isSharedCheck_44_ == 0)
{
lean_object* v_unused_45_; 
v_unused_45_ = lean_ctor_get(v___x_36_, 0);
lean_dec(v_unused_45_);
v___x_38_ = v___x_36_;
v_isShared_39_ = v_isSharedCheck_44_;
goto v_resetjp_37_;
}
else
{
lean_dec(v___x_36_);
v___x_38_ = lean_box(0);
v_isShared_39_ = v_isSharedCheck_44_;
goto v_resetjp_37_;
}
v_resetjp_37_:
{
lean_object* v___x_40_; lean_object* v___x_42_; 
v___x_40_ = lean_box_uint32(v_code_33_);
if (v_isShared_39_ == 0)
{
lean_ctor_set(v___x_38_, 0, v___x_40_);
v___x_42_ = v___x_38_;
goto v_reusejp_41_;
}
else
{
lean_object* v_reuseFailAlloc_43_; 
v_reuseFailAlloc_43_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_43_, 0, v___x_40_);
v___x_42_ = v_reuseFailAlloc_43_;
goto v_reusejp_41_;
}
v_reusejp_41_:
{
return v___x_42_;
}
}
}
else
{
lean_object* v_a_46_; lean_object* v___x_48_; uint8_t v_isShared_49_; uint8_t v_isSharedCheck_53_; 
v_a_46_ = lean_ctor_get(v___x_36_, 0);
v_isSharedCheck_53_ = !lean_is_exclusive(v___x_36_);
if (v_isSharedCheck_53_ == 0)
{
v___x_48_ = v___x_36_;
v_isShared_49_ = v_isSharedCheck_53_;
goto v_resetjp_47_;
}
else
{
lean_inc(v_a_46_);
lean_dec(v___x_36_);
v___x_48_ = lean_box(0);
v_isShared_49_ = v_isSharedCheck_53_;
goto v_resetjp_47_;
}
v_resetjp_47_:
{
lean_object* v___x_51_; 
if (v_isShared_49_ == 0)
{
v___x_51_ = v___x_48_;
goto v_reusejp_50_;
}
else
{
lean_object* v_reuseFailAlloc_52_; 
v_reuseFailAlloc_52_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_52_, 0, v_a_46_);
v___x_51_ = v_reuseFailAlloc_52_;
goto v_reusejp_50_;
}
v_reusejp_50_:
{
return v___x_51_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail___boxed(lean_object* v_code_54_, lean_object* v_text_55_, lean_object* v_a_56_){
_start:
{
uint32_t v_code_boxed_57_; lean_object* v_res_58_; 
v_code_boxed_57_ = lean_unbox_uint32(v_code_54_);
lean_dec(v_code_54_);
v_res_58_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v_code_boxed_57_, v_text_55_);
lean_dec_ref(v_text_55_);
return v_res_58_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1(void){
_start:
{
uint32_t v___x_61_; lean_object* v___x_62_; 
v___x_61_ = 252;
v___x_62_ = lean_box_uint32(v___x_61_);
return v___x_62_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object* v_place_63_, lean_object* v_text_64_){
_start:
{
lean_object* v___x_66_; 
v___x_66_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v_text_64_);
if (lean_obj_tag(v___x_66_) == 0)
{
lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; 
lean_dec_ref_known(v___x_66_, 1);
v___x_67_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__0));
v___x_68_ = lean_string_append(v___x_67_, v_place_63_);
v___x_69_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___closed__1));
v___x_70_ = lean_string_append(v___x_68_, v___x_69_);
v___x_71_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_message(v___x_70_);
lean_dec_ref(v___x_70_);
if (lean_obj_tag(v___x_71_) == 0)
{
lean_object* v___x_73_; uint8_t v_isShared_74_; uint8_t v_isSharedCheck_79_; 
v_isSharedCheck_79_ = !lean_is_exclusive(v___x_71_);
if (v_isSharedCheck_79_ == 0)
{
lean_object* v_unused_80_; 
v_unused_80_ = lean_ctor_get(v___x_71_, 0);
lean_dec(v_unused_80_);
v___x_73_ = v___x_71_;
v_isShared_74_ = v_isSharedCheck_79_;
goto v_resetjp_72_;
}
else
{
lean_dec(v___x_71_);
v___x_73_ = lean_box(0);
v_isShared_74_ = v_isSharedCheck_79_;
goto v_resetjp_72_;
}
v_resetjp_72_:
{
lean_object* v___x_75_; lean_object* v___x_77_; 
v___x_75_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1;
if (v_isShared_74_ == 0)
{
lean_ctor_set(v___x_73_, 0, v___x_75_);
v___x_77_ = v___x_73_;
goto v_reusejp_76_;
}
else
{
lean_object* v_reuseFailAlloc_78_; 
v_reuseFailAlloc_78_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_78_, 0, v___x_75_);
v___x_77_ = v_reuseFailAlloc_78_;
goto v_reusejp_76_;
}
v_reusejp_76_:
{
return v___x_77_;
}
}
}
else
{
lean_object* v_a_81_; lean_object* v___x_83_; uint8_t v_isShared_84_; uint8_t v_isSharedCheck_88_; 
v_a_81_ = lean_ctor_get(v___x_71_, 0);
v_isSharedCheck_88_ = !lean_is_exclusive(v___x_71_);
if (v_isSharedCheck_88_ == 0)
{
v___x_83_ = v___x_71_;
v_isShared_84_ = v_isSharedCheck_88_;
goto v_resetjp_82_;
}
else
{
lean_inc(v_a_81_);
lean_dec(v___x_71_);
v___x_83_ = lean_box(0);
v_isShared_84_ = v_isSharedCheck_88_;
goto v_resetjp_82_;
}
v_resetjp_82_:
{
lean_object* v___x_86_; 
if (v_isShared_84_ == 0)
{
v___x_86_ = v___x_83_;
goto v_reusejp_85_;
}
else
{
lean_object* v_reuseFailAlloc_87_; 
v_reuseFailAlloc_87_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_87_, 0, v_a_81_);
v___x_86_ = v_reuseFailAlloc_87_;
goto v_reusejp_85_;
}
v_reusejp_85_:
{
return v___x_86_;
}
}
}
}
else
{
lean_object* v_a_89_; lean_object* v___x_91_; uint8_t v_isShared_92_; uint8_t v_isSharedCheck_96_; 
v_a_89_ = lean_ctor_get(v___x_66_, 0);
v_isSharedCheck_96_ = !lean_is_exclusive(v___x_66_);
if (v_isSharedCheck_96_ == 0)
{
v___x_91_ = v___x_66_;
v_isShared_92_ = v_isSharedCheck_96_;
goto v_resetjp_90_;
}
else
{
lean_inc(v_a_89_);
lean_dec(v___x_66_);
v___x_91_ = lean_box(0);
v_isShared_92_ = v_isSharedCheck_96_;
goto v_resetjp_90_;
}
v_resetjp_90_:
{
lean_object* v___x_94_; 
if (v_isShared_92_ == 0)
{
v___x_94_ = v___x_91_;
goto v_reusejp_93_;
}
else
{
lean_object* v_reuseFailAlloc_95_; 
v_reuseFailAlloc_95_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_95_, 0, v_a_89_);
v___x_94_ = v_reuseFailAlloc_95_;
goto v_reusejp_93_;
}
v_reusejp_93_:
{
return v___x_94_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed(lean_object* v_place_97_, lean_object* v_text_98_, lean_object* v_a_99_){
_start:
{
lean_object* v_res_100_; 
v_res_100_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v_place_97_, v_text_98_);
lean_dec_ref(v_text_98_);
lean_dec_ref(v_place_97_);
return v_res_100_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard(lean_object* v_action_101_){
_start:
{
lean_object* v___x_103_; 
v___x_103_ = lean_apply_1(v_action_101_, lean_box(0));
if (lean_obj_tag(v___x_103_) == 0)
{
return v___x_103_;
}
else
{
lean_object* v_a_104_; uint32_t v___x_105_; lean_object* v___x_106_; lean_object* v___x_107_; 
v_a_104_ = lean_ctor_get(v___x_103_, 0);
lean_inc(v_a_104_);
lean_dec_ref_known(v___x_103_, 1);
v___x_105_ = 255;
v___x_106_ = lean_io_error_to_string(v_a_104_);
v___x_107_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_105_, v___x_106_);
lean_dec_ref(v___x_106_);
return v___x_107_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard___boxed(lean_object* v_action_108_, lean_object* v_a_109_){
_start:
{
lean_object* v_res_110_; 
v_res_110_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard(v_action_108_);
return v_res_110_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_ok = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_ok();
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_unmet = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_unmet();
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usage = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usage();
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_content = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_content();
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_environment = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_environment();
lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
