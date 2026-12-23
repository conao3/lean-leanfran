// Lean compiler output
// Module: Leanfran.Cli
// Imports: public import Init public meta import Init public import Leanfran.Cli.Spec public import Leanfran.Cli.Parse public import Leanfran.Cli.Usage public import Leanfran.Cli.Exit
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
uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_parse(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage(lean_object*, lean_object*);
lean_object* lean_get_stdout();
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f(lean_object*, lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_List_head_x3f___redArg(lean_object*);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage(lean_object*);
lean_object* l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0___boxed(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 18, .m_capacity = 18, .m_length = 17, .m_data = "unknown command '"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "'"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1(lean_object* v_s_1_){
_start:
{
lean_object* v___x_3_; lean_object* v_putStr_4_; lean_object* v___x_5_; 
v___x_3_ = lean_get_stdout();
v_putStr_4_ = lean_ctor_get(v___x_3_, 4);
lean_inc_ref(v_putStr_4_);
lean_dec_ref(v___x_3_);
v___x_5_ = lean_apply_2(v_putStr_4_, v_s_1_, lean_box(0));
return v___x_5_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1___boxed(lean_object* v_s_6_, lean_object* v_a_7_){
_start:
{
lean_object* v_res_8_; 
v_res_8_ = lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1(v_s_6_);
return v_res_8_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0(lean_object* v_x_9_){
_start:
{
if (lean_obj_tag(v_x_9_) == 0)
{
uint8_t v___x_10_; 
v___x_10_ = 0;
return v___x_10_;
}
else
{
lean_object* v_head_11_; lean_object* v_tail_12_; uint8_t v___x_13_; 
v_head_11_ = lean_ctor_get(v_x_9_, 0);
v_tail_12_ = lean_ctor_get(v_x_9_, 1);
v___x_13_ = lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(v_head_11_);
if (v___x_13_ == 0)
{
v_x_9_ = v_tail_12_;
goto _start;
}
else
{
return v___x_13_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0___boxed(lean_object* v_x_15_){
_start:
{
uint8_t v_res_16_; lean_object* v_r_17_; 
v_res_16_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0(v_x_15_);
lean_dec(v_x_15_);
v_r_17_ = lean_box(v_res_16_);
return v_r_17_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1(void){
_start:
{
uint32_t v___x_19_; lean_object* v___x_20_; 
v___x_19_ = 0;
v___x_20_ = lean_box_uint32(v___x_19_);
return v___x_20_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(lean_object* v_place_21_, lean_object* v_command_22_, lean_object* v_args_23_){
_start:
{
uint8_t v___x_25_; 
v___x_25_ = lp_leanfran_x2dcpp_List_any___at___00Leanfran_Cli_runCommand_spec__0(v_args_23_);
if (v___x_25_ == 0)
{
lean_object* v___x_26_; 
v___x_26_ = lp_leanfran_x2dcpp_Leanfran_Cli_parse(v_command_22_, v_args_23_);
if (lean_obj_tag(v___x_26_) == 0)
{
lean_object* v_a_27_; lean_object* v_name_28_; lean_object* v___x_29_; lean_object* v___x_30_; lean_object* v___x_31_; lean_object* v___x_32_; 
v_a_27_ = lean_ctor_get(v___x_26_, 0);
lean_inc(v_a_27_);
lean_dec_ref_known(v___x_26_, 1);
v_name_28_ = lean_ctor_get(v_command_22_, 0);
lean_inc_ref(v_name_28_);
lean_dec_ref(v_command_22_);
v___x_29_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0));
v___x_30_ = lean_string_append(v_place_21_, v___x_29_);
v___x_31_ = lean_string_append(v___x_30_, v_name_28_);
lean_dec_ref(v_name_28_);
v___x_32_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v___x_31_, v_a_27_);
lean_dec(v_a_27_);
lean_dec_ref(v___x_31_);
return v___x_32_;
}
else
{
lean_object* v_a_33_; lean_object* v_run_34_; lean_object* v___x_35_; lean_object* v___x_36_; 
lean_dec_ref(v_place_21_);
v_a_33_ = lean_ctor_get(v___x_26_, 0);
lean_inc(v_a_33_);
lean_dec_ref_known(v___x_26_, 1);
v_run_34_ = lean_ctor_get(v_command_22_, 4);
lean_inc_ref(v_run_34_);
lean_dec_ref(v_command_22_);
v___x_35_ = lean_apply_1(v_run_34_, v_a_33_);
v___x_36_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_guard(v___x_35_);
return v___x_36_;
}
}
else
{
lean_object* v___x_37_; lean_object* v___x_38_; 
lean_dec(v_args_23_);
v___x_37_ = lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage(v_place_21_, v_command_22_);
lean_dec_ref(v_place_21_);
v___x_38_ = lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1(v___x_37_);
if (lean_obj_tag(v___x_38_) == 0)
{
lean_object* v___x_40_; uint8_t v_isShared_41_; uint8_t v_isSharedCheck_46_; 
v_isSharedCheck_46_ = !lean_is_exclusive(v___x_38_);
if (v_isSharedCheck_46_ == 0)
{
lean_object* v_unused_47_; 
v_unused_47_ = lean_ctor_get(v___x_38_, 0);
lean_dec(v_unused_47_);
v___x_40_ = v___x_38_;
v_isShared_41_ = v_isSharedCheck_46_;
goto v_resetjp_39_;
}
else
{
lean_dec(v___x_38_);
v___x_40_ = lean_box(0);
v_isShared_41_ = v_isSharedCheck_46_;
goto v_resetjp_39_;
}
v_resetjp_39_:
{
lean_object* v___x_42_; lean_object* v___x_44_; 
v___x_42_ = lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1;
if (v_isShared_41_ == 0)
{
lean_ctor_set(v___x_40_, 0, v___x_42_);
v___x_44_ = v___x_40_;
goto v_reusejp_43_;
}
else
{
lean_object* v_reuseFailAlloc_45_; 
v_reuseFailAlloc_45_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_45_, 0, v___x_42_);
v___x_44_ = v_reuseFailAlloc_45_;
goto v_reusejp_43_;
}
v_reusejp_43_:
{
return v___x_44_;
}
}
}
else
{
lean_object* v_a_48_; lean_object* v___x_50_; uint8_t v_isShared_51_; uint8_t v_isSharedCheck_55_; 
v_a_48_ = lean_ctor_get(v___x_38_, 0);
v_isSharedCheck_55_ = !lean_is_exclusive(v___x_38_);
if (v_isSharedCheck_55_ == 0)
{
v___x_50_ = v___x_38_;
v_isShared_51_ = v_isSharedCheck_55_;
goto v_resetjp_49_;
}
else
{
lean_inc(v_a_48_);
lean_dec(v___x_38_);
v___x_50_ = lean_box(0);
v_isShared_51_ = v_isSharedCheck_55_;
goto v_resetjp_49_;
}
v_resetjp_49_:
{
lean_object* v___x_53_; 
if (v_isShared_51_ == 0)
{
v___x_53_ = v___x_50_;
goto v_reusejp_52_;
}
else
{
lean_object* v_reuseFailAlloc_54_; 
v_reuseFailAlloc_54_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_54_, 0, v_a_48_);
v___x_53_ = v_reuseFailAlloc_54_;
goto v_reusejp_52_;
}
v_reusejp_52_:
{
return v___x_53_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed(lean_object* v_place_56_, lean_object* v_command_57_, lean_object* v_args_58_, lean_object* v_a_59_){
_start:
{
lean_object* v_res_60_; 
v_res_60_ = lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(v_place_56_, v_command_57_, v_args_58_);
return v_res_60_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(lean_object* v_x_61_, lean_object* v_x_62_){
_start:
{
if (lean_obj_tag(v_x_61_) == 0)
{
if (lean_obj_tag(v_x_62_) == 0)
{
uint8_t v___x_63_; 
v___x_63_ = 1;
return v___x_63_;
}
else
{
uint8_t v___x_64_; 
v___x_64_ = 0;
return v___x_64_;
}
}
else
{
if (lean_obj_tag(v_x_62_) == 0)
{
uint8_t v___x_65_; 
v___x_65_ = 0;
return v___x_65_;
}
else
{
lean_object* v_val_66_; lean_object* v_val_67_; uint8_t v___x_68_; 
v_val_66_ = lean_ctor_get(v_x_61_, 0);
v_val_67_ = lean_ctor_get(v_x_62_, 0);
v___x_68_ = lean_string_dec_eq(v_val_66_, v_val_67_);
return v___x_68_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0___boxed(lean_object* v_x_69_, lean_object* v_x_70_){
_start:
{
uint8_t v_res_71_; lean_object* v_r_72_; 
v_res_71_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(v_x_69_, v_x_70_);
lean_dec(v_x_70_);
lean_dec(v_x_69_);
v_r_72_ = lean_box(v_res_71_);
return v_r_72_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1(lean_object* v_head_73_, lean_object* v_as_74_, size_t v_i_75_, size_t v_stop_76_){
_start:
{
uint8_t v___x_77_; 
v___x_77_ = lean_usize_dec_eq(v_i_75_, v_stop_76_);
if (v___x_77_ == 0)
{
lean_object* v___x_78_; lean_object* v_name_79_; lean_object* v___x_80_; lean_object* v___x_81_; lean_object* v___x_82_; lean_object* v___x_83_; lean_object* v___x_84_; lean_object* v___x_85_; uint8_t v___x_86_; 
v___x_78_ = lean_array_uget_borrowed(v_as_74_, v_i_75_);
v_name_79_ = lean_ctor_get(v___x_78_, 0);
v___x_80_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0));
v___x_81_ = lean_unsigned_to_nat(0u);
v___x_82_ = lean_box(0);
v___x_83_ = l_String_splitOnAux(v_name_79_, v___x_80_, v___x_81_, v___x_81_, v___x_81_, v___x_82_);
v___x_84_ = l_List_head_x3f___redArg(v___x_83_);
lean_dec(v___x_83_);
lean_inc_ref(v_head_73_);
v___x_85_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_85_, 0, v_head_73_);
v___x_86_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(v___x_84_, v___x_85_);
lean_dec_ref_known(v___x_85_, 1);
lean_dec(v___x_84_);
if (v___x_86_ == 0)
{
size_t v___x_87_; size_t v___x_88_; 
v___x_87_ = ((size_t)1ULL);
v___x_88_ = lean_usize_add(v_i_75_, v___x_87_);
v_i_75_ = v___x_88_;
goto _start;
}
else
{
lean_dec_ref(v_head_73_);
return v___x_86_;
}
}
else
{
uint8_t v___x_90_; 
lean_dec_ref(v_head_73_);
v___x_90_ = 0;
return v___x_90_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1___boxed(lean_object* v_head_91_, lean_object* v_as_92_, lean_object* v_i_93_, lean_object* v_stop_94_){
_start:
{
size_t v_i_boxed_95_; size_t v_stop_boxed_96_; uint8_t v_res_97_; lean_object* v_r_98_; 
v_i_boxed_95_ = lean_unbox_usize(v_i_93_);
lean_dec(v_i_93_);
v_stop_boxed_96_ = lean_unbox_usize(v_stop_94_);
lean_dec(v_stop_94_);
v_res_97_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1(v_head_91_, v_as_92_, v_i_boxed_95_, v_stop_boxed_96_);
lean_dec_ref(v_as_92_);
v_r_98_ = lean_box(v_res_97_);
return v_r_98_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1(void){
_start:
{
uint32_t v___x_103_; lean_object* v___x_104_; 
v___x_103_ = 252;
v___x_104_ = lean_box_uint32(v___x_103_);
return v___x_104_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch(lean_object* v_program_105_, lean_object* v_args_106_){
_start:
{
if (lean_obj_tag(v_args_106_) == 1)
{
lean_object* v_head_108_; uint8_t v___x_109_; 
v_head_108_ = lean_ctor_get(v_args_106_, 0);
v___x_109_ = lp_leanfran_x2dcpp_Leanfran_Cli_isHelp(v_head_108_);
if (v___x_109_ == 0)
{
lean_object* v_name_110_; lean_object* v_commands_111_; lean_object* v___y_113_; lean_object* v___x_119_; 
v_name_110_ = lean_ctor_get(v_program_105_, 0);
lean_inc_ref(v_name_110_);
v_commands_111_ = lean_ctor_get(v_program_105_, 2);
lean_inc_ref(v_commands_111_);
lean_dec_ref(v_program_105_);
lean_inc_ref(v_args_106_);
v___x_119_ = lp_leanfran_x2dcpp_Leanfran_Cli_find_x3f(v_commands_111_, v_args_106_);
if (lean_obj_tag(v___x_119_) == 0)
{
lean_object* v___x_120_; lean_object* v___x_121_; uint8_t v___x_122_; 
v___x_120_ = lean_unsigned_to_nat(0u);
v___x_121_ = lean_array_get_size(v_commands_111_);
v___x_122_ = lean_nat_dec_lt(v___x_120_, v___x_121_);
if (v___x_122_ == 0)
{
lean_inc(v_head_108_);
lean_dec_ref(v_commands_111_);
lean_dec_ref_known(v_args_106_, 2);
v___y_113_ = v_head_108_;
goto v___jp_112_;
}
else
{
if (v___x_122_ == 0)
{
lean_inc(v_head_108_);
lean_dec_ref(v_commands_111_);
lean_dec_ref_known(v_args_106_, 2);
v___y_113_ = v_head_108_;
goto v___jp_112_;
}
else
{
size_t v___x_123_; size_t v___x_124_; uint8_t v___x_125_; 
v___x_123_ = ((size_t)0ULL);
v___x_124_ = lean_usize_of_nat(v___x_121_);
lean_inc(v_head_108_);
v___x_125_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_dispatch_spec__1(v_head_108_, v_commands_111_, v___x_123_, v___x_124_);
lean_dec_ref(v_commands_111_);
if (v___x_125_ == 0)
{
lean_inc(v_head_108_);
lean_dec_ref_known(v_args_106_, 2);
v___y_113_ = v_head_108_;
goto v___jp_112_;
}
else
{
lean_object* v___x_126_; lean_object* v___x_127_; lean_object* v___x_128_; lean_object* v___x_129_; lean_object* v___x_130_; 
v___x_126_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___closed__0));
v___x_127_ = lean_unsigned_to_nat(2u);
v___x_128_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__2));
lean_inc_ref(v_args_106_);
v___x_129_ = l___private_Init_Data_List_Impl_0__List_takeTR_go___redArg(v_args_106_, v_args_106_, v___x_127_, v___x_128_);
lean_dec_ref_known(v_args_106_, 2);
v___x_130_ = l_String_intercalate(v___x_126_, v___x_129_);
v___y_113_ = v___x_130_;
goto v___jp_112_;
}
}
}
}
else
{
lean_object* v_val_131_; lean_object* v_fst_132_; lean_object* v_snd_133_; lean_object* v___x_134_; 
lean_dec_ref(v_commands_111_);
lean_dec_ref_known(v_args_106_, 2);
v_val_131_ = lean_ctor_get(v___x_119_, 0);
lean_inc(v_val_131_);
lean_dec_ref_known(v___x_119_, 1);
v_fst_132_ = lean_ctor_get(v_val_131_, 0);
lean_inc(v_fst_132_);
v_snd_133_ = lean_ctor_get(v_val_131_, 1);
lean_inc(v_snd_133_);
lean_dec(v_val_131_);
v___x_134_ = lp_leanfran_x2dcpp_Leanfran_Cli_runCommand(v_name_110_, v_fst_132_, v_snd_133_);
return v___x_134_;
}
v___jp_112_:
{
lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; 
v___x_114_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__0));
v___x_115_ = lean_string_append(v___x_114_, v___y_113_);
lean_dec_ref(v___y_113_);
v___x_116_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___closed__1));
v___x_117_ = lean_string_append(v___x_115_, v___x_116_);
v___x_118_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_usageError(v_name_110_, v___x_117_);
lean_dec_ref(v___x_117_);
lean_dec_ref(v_name_110_);
return v___x_118_;
}
}
else
{
lean_object* v___x_135_; lean_object* v___x_136_; 
lean_dec_ref_known(v_args_106_, 2);
v___x_135_ = lp_leanfran_x2dcpp_Leanfran_Cli_programUsage(v_program_105_);
v___x_136_ = lp_leanfran_x2dcpp_IO_print___at___00Leanfran_Cli_runCommand_spec__1(v___x_135_);
if (lean_obj_tag(v___x_136_) == 0)
{
lean_object* v___x_138_; uint8_t v_isShared_139_; uint8_t v_isSharedCheck_144_; 
v_isSharedCheck_144_ = !lean_is_exclusive(v___x_136_);
if (v_isSharedCheck_144_ == 0)
{
lean_object* v_unused_145_; 
v_unused_145_ = lean_ctor_get(v___x_136_, 0);
lean_dec(v_unused_145_);
v___x_138_ = v___x_136_;
v_isShared_139_ = v_isSharedCheck_144_;
goto v_resetjp_137_;
}
else
{
lean_dec(v___x_136_);
v___x_138_ = lean_box(0);
v_isShared_139_ = v_isSharedCheck_144_;
goto v_resetjp_137_;
}
v_resetjp_137_:
{
lean_object* v___x_140_; lean_object* v___x_142_; 
v___x_140_ = lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1;
if (v_isShared_139_ == 0)
{
lean_ctor_set(v___x_138_, 0, v___x_140_);
v___x_142_ = v___x_138_;
goto v_reusejp_141_;
}
else
{
lean_object* v_reuseFailAlloc_143_; 
v_reuseFailAlloc_143_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_143_, 0, v___x_140_);
v___x_142_ = v_reuseFailAlloc_143_;
goto v_reusejp_141_;
}
v_reusejp_141_:
{
return v___x_142_;
}
}
}
else
{
lean_object* v_a_146_; lean_object* v___x_148_; uint8_t v_isShared_149_; uint8_t v_isSharedCheck_153_; 
v_a_146_ = lean_ctor_get(v___x_136_, 0);
v_isSharedCheck_153_ = !lean_is_exclusive(v___x_136_);
if (v_isSharedCheck_153_ == 0)
{
v___x_148_ = v___x_136_;
v_isShared_149_ = v_isSharedCheck_153_;
goto v_resetjp_147_;
}
else
{
lean_inc(v_a_146_);
lean_dec(v___x_136_);
v___x_148_ = lean_box(0);
v_isShared_149_ = v_isSharedCheck_153_;
goto v_resetjp_147_;
}
v_resetjp_147_:
{
lean_object* v___x_151_; 
if (v_isShared_149_ == 0)
{
v___x_151_ = v___x_148_;
goto v_reusejp_150_;
}
else
{
lean_object* v_reuseFailAlloc_152_; 
v_reuseFailAlloc_152_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_152_, 0, v_a_146_);
v___x_151_ = v_reuseFailAlloc_152_;
goto v_reusejp_150_;
}
v_reusejp_150_:
{
return v___x_151_;
}
}
}
}
}
else
{
lean_object* v___x_154_; lean_object* v___x_155_; 
lean_dec(v_args_106_);
v___x_154_ = lp_leanfran_x2dcpp_Leanfran_Cli_programUsage(v_program_105_);
v___x_155_ = l_IO_eprint___at___00__private_Init_System_IO_0__IO_eprintAux_spec__0(v___x_154_);
if (lean_obj_tag(v___x_155_) == 0)
{
lean_object* v___x_157_; uint8_t v_isShared_158_; uint8_t v_isSharedCheck_163_; 
v_isSharedCheck_163_ = !lean_is_exclusive(v___x_155_);
if (v_isSharedCheck_163_ == 0)
{
lean_object* v_unused_164_; 
v_unused_164_ = lean_ctor_get(v___x_155_, 0);
lean_dec(v_unused_164_);
v___x_157_ = v___x_155_;
v_isShared_158_ = v_isSharedCheck_163_;
goto v_resetjp_156_;
}
else
{
lean_dec(v___x_155_);
v___x_157_ = lean_box(0);
v_isShared_158_ = v_isSharedCheck_163_;
goto v_resetjp_156_;
}
v_resetjp_156_:
{
lean_object* v___x_159_; lean_object* v___x_161_; 
v___x_159_ = lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1;
if (v_isShared_158_ == 0)
{
lean_ctor_set(v___x_157_, 0, v___x_159_);
v___x_161_ = v___x_157_;
goto v_reusejp_160_;
}
else
{
lean_object* v_reuseFailAlloc_162_; 
v_reuseFailAlloc_162_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_162_, 0, v___x_159_);
v___x_161_ = v_reuseFailAlloc_162_;
goto v_reusejp_160_;
}
v_reusejp_160_:
{
return v___x_161_;
}
}
}
else
{
lean_object* v_a_165_; lean_object* v___x_167_; uint8_t v_isShared_168_; uint8_t v_isSharedCheck_172_; 
v_a_165_ = lean_ctor_get(v___x_155_, 0);
v_isSharedCheck_172_ = !lean_is_exclusive(v___x_155_);
if (v_isSharedCheck_172_ == 0)
{
v___x_167_ = v___x_155_;
v_isShared_168_ = v_isSharedCheck_172_;
goto v_resetjp_166_;
}
else
{
lean_inc(v_a_165_);
lean_dec(v___x_155_);
v___x_167_ = lean_box(0);
v_isShared_168_ = v_isSharedCheck_172_;
goto v_resetjp_166_;
}
v_resetjp_166_:
{
lean_object* v___x_170_; 
if (v_isShared_168_ == 0)
{
v___x_170_ = v___x_167_;
goto v_reusejp_169_;
}
else
{
lean_object* v_reuseFailAlloc_171_; 
v_reuseFailAlloc_171_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_171_, 0, v_a_165_);
v___x_170_ = v_reuseFailAlloc_171_;
goto v_reusejp_169_;
}
v_reusejp_169_:
{
return v___x_170_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed(lean_object* v_program_173_, lean_object* v_args_174_, lean_object* v_a_175_){
_start:
{
lean_object* v_res_176_; 
v_res_176_ = lp_leanfran_x2dcpp_Leanfran_Cli_dispatch(v_program_173_, v_args_174_);
return v_res_176_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Parse(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Usage(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Parse(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Usage(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Cli_runCommand___boxed__const__1);
lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Cli_dispatch___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
