// Lean compiler output
// Module: Leanfran.Cli.Usage
// Imports: public import Init public meta import Init public import Leanfran.Cli.Spec public import Leanfran.Cli.Exit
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
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
lean_object* l_String_intercalate(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = " ..."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "|"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__2_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "  "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "\n      "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = " ("};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ")"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__7_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "default: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "required"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__9_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*1, .m_other = 0, .m_tag = 246}, .m_size = 1, .m_capacity = 1, .m_data = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__9_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__10_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 37, .m_capacity = 37, .m_length = 36, .m_data = "  --help, -h\n      Print this help.\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ":\n"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_commandUsage_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "usage: "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 13, .m_capacity = 13, .m_length = 12, .m_data = " [options]\n\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "options"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 161, .m_capacity = 161, .m_length = 160, .m_data = "\nexit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), 252 invalid parameters, 254 input that cannot be converted, 255 other errors\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "       "};
static const lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__0(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "commands"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "\n`"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 54, .m_capacity = 54, .m_length = 53, .m_data = " <command> --help` prints the options of a command.\n\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 159, .m_capacity = 159, .m_length = 158, .m_data = "exit codes: 0 success, 1 out-of-date output or unmet obligations (status, check), 252 invalid parameters, 254 input that cannot be converted, 255 other errors"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__3_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 22, .m_capacity = 22, .m_length = 21, .m_data = " <command> [options]\n"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__4_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis(lean_object* v_opt_4_){
_start:
{
lean_object* v_name_5_; uint8_t v_arity_6_; lean_object* v_metavar_7_; lean_object* v_choices_8_; lean_object* v___y_10_; lean_object* v___x_19_; lean_object* v___x_20_; uint8_t v___x_21_; 
v_name_5_ = lean_ctor_get(v_opt_4_, 0);
lean_inc_ref(v_name_5_);
v_arity_6_ = lean_ctor_get_uint8(v_opt_4_, sizeof(void*)*5);
v_metavar_7_ = lean_ctor_get(v_opt_4_, 1);
lean_inc_ref(v_metavar_7_);
v_choices_8_ = lean_ctor_get(v_opt_4_, 3);
lean_inc_ref(v_choices_8_);
lean_dec_ref(v_opt_4_);
v___x_19_ = lean_array_get_size(v_choices_8_);
v___x_20_ = lean_unsigned_to_nat(0u);
v___x_21_ = lean_nat_dec_eq(v___x_19_, v___x_20_);
if (v___x_21_ == 0)
{
lean_object* v___x_22_; lean_object* v___x_23_; lean_object* v___x_24_; 
lean_dec_ref(v_metavar_7_);
v___x_22_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__2));
v___x_23_ = lean_array_to_list(v_choices_8_);
v___x_24_ = l_String_intercalate(v___x_22_, v___x_23_);
v___y_10_ = v___x_24_;
goto v___jp_9_;
}
else
{
lean_dec_ref(v_choices_8_);
v___y_10_ = v_metavar_7_;
goto v___jp_9_;
}
v___jp_9_:
{
switch(v_arity_6_)
{
case 0:
{
lean_dec_ref(v___y_10_);
return v_name_5_;
}
case 1:
{
lean_object* v___x_11_; lean_object* v___x_12_; lean_object* v___x_13_; 
v___x_11_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0));
v___x_12_ = lean_string_append(v_name_5_, v___x_11_);
v___x_13_ = lean_string_append(v___x_12_, v___y_10_);
lean_dec_ref(v___y_10_);
return v___x_13_;
}
default: 
{
lean_object* v___x_14_; lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v___x_17_; lean_object* v___x_18_; 
v___x_14_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0));
v___x_15_ = lean_string_append(v_name_5_, v___x_14_);
v___x_16_ = lean_string_append(v___x_15_, v___y_10_);
lean_dec_ref(v___y_10_);
v___x_17_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__1));
v___x_18_ = lean_string_append(v___x_16_, v___x_17_);
return v___x_18_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage(lean_object* v_opt_40_){
_start:
{
uint8_t v_required_41_; lean_object* v_default_x3f_42_; lean_object* v_description_43_; lean_object* v___y_45_; lean_object* v___y_56_; lean_object* v___y_57_; lean_object* v___y_71_; 
v_required_41_ = lean_ctor_get_uint8(v_opt_40_, sizeof(void*)*5 + 1);
v_default_x3f_42_ = lean_ctor_get(v_opt_40_, 2);
v_description_43_ = lean_ctor_get(v_opt_40_, 4);
lean_inc_ref(v_description_43_);
if (v_required_41_ == 0)
{
lean_object* v___x_79_; 
v___x_79_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__7));
v___y_71_ = v___x_79_;
goto v___jp_70_;
}
else
{
lean_object* v___x_80_; 
v___x_80_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__10));
v___y_71_ = v___x_80_;
goto v___jp_70_;
}
v___jp_44_:
{
lean_object* v___x_46_; lean_object* v___x_47_; lean_object* v___x_48_; lean_object* v___x_49_; lean_object* v___x_50_; lean_object* v___x_51_; lean_object* v___x_52_; lean_object* v___x_53_; lean_object* v___x_54_; 
v___x_46_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__0));
v___x_47_ = lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis(v_opt_40_);
v___x_48_ = lean_string_append(v___x_46_, v___x_47_);
lean_dec_ref(v___x_47_);
v___x_49_ = lean_string_append(v___x_48_, v___y_45_);
lean_dec_ref(v___y_45_);
v___x_50_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__1));
v___x_51_ = lean_string_append(v___x_49_, v___x_50_);
v___x_52_ = lean_string_append(v___x_51_, v_description_43_);
lean_dec_ref(v_description_43_);
v___x_53_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_54_ = lean_string_append(v___x_52_, v___x_53_);
return v___x_54_;
}
v___jp_55_:
{
lean_object* v_notes_58_; lean_object* v___x_59_; lean_object* v___x_60_; uint8_t v___x_61_; 
lean_inc_ref(v___y_56_);
v_notes_58_ = l_Array_append___redArg(v___y_56_, v___y_57_);
lean_dec_ref(v___y_57_);
v___x_59_ = lean_array_get_size(v_notes_58_);
v___x_60_ = lean_unsigned_to_nat(0u);
v___x_61_ = lean_nat_dec_eq(v___x_59_, v___x_60_);
if (v___x_61_ == 0)
{
lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; 
v___x_62_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__3));
v___x_63_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__4));
v___x_64_ = lean_array_to_list(v_notes_58_);
v___x_65_ = l_String_intercalate(v___x_63_, v___x_64_);
v___x_66_ = lean_string_append(v___x_62_, v___x_65_);
lean_dec_ref(v___x_65_);
v___x_67_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__5));
v___x_68_ = lean_string_append(v___x_66_, v___x_67_);
v___y_45_ = v___x_68_;
goto v___jp_44_;
}
else
{
lean_object* v___x_69_; 
lean_dec_ref(v_notes_58_);
v___x_69_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
v___y_45_ = v___x_69_;
goto v___jp_44_;
}
}
v___jp_70_:
{
if (lean_obj_tag(v_default_x3f_42_) == 0)
{
lean_object* v___x_72_; 
v___x_72_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__7));
v___y_56_ = v___y_71_;
v___y_57_ = v___x_72_;
goto v___jp_55_;
}
else
{
lean_object* v_val_73_; lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; lean_object* v___x_78_; 
v_val_73_ = lean_ctor_get(v_default_x3f_42_, 0);
v___x_74_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__8));
v___x_75_ = lean_string_append(v___x_74_, v_val_73_);
v___x_76_ = lean_unsigned_to_nat(1u);
v___x_77_ = lean_mk_empty_array_with_capacity(v___x_76_);
v___x_78_ = lean_array_push(v___x_77_, v___x_75_);
v___y_56_ = v___y_71_;
v___y_57_ = v___x_78_;
goto v___jp_55_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled(lean_object* v_title_84_, lean_object* v_body_85_){
_start:
{
lean_object* v___x_86_; lean_object* v___x_87_; uint8_t v___x_88_; 
v___x_86_ = lean_string_utf8_byte_size(v_body_85_);
v___x_87_ = lean_unsigned_to_nat(0u);
v___x_88_ = lean_nat_dec_eq(v___x_86_, v___x_87_);
if (v___x_88_ == 0)
{
lean_object* v___x_89_; lean_object* v___x_90_; lean_object* v___x_91_; lean_object* v___x_92_; lean_object* v___x_93_; 
v___x_89_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_90_ = lean_string_append(v___x_89_, v_title_84_);
v___x_91_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___closed__0));
v___x_92_ = lean_string_append(v___x_90_, v___x_91_);
v___x_93_ = lean_string_append(v___x_92_, v_body_85_);
return v___x_93_;
}
else
{
lean_object* v___x_94_; 
v___x_94_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
return v___x_94_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled___boxed(lean_object* v_title_95_, lean_object* v_body_96_){
_start:
{
lean_object* v_res_97_; 
v_res_97_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled(v_title_95_, v_body_96_);
lean_dec_ref(v_body_96_);
lean_dec_ref(v_title_95_);
return v_res_97_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph(lean_object* v_text_98_){
_start:
{
lean_object* v___x_99_; lean_object* v___x_100_; uint8_t v___x_101_; 
v___x_99_ = lean_string_utf8_byte_size(v_text_98_);
v___x_100_ = lean_unsigned_to_nat(0u);
v___x_101_ = lean_nat_dec_eq(v___x_99_, v___x_100_);
if (v___x_101_ == 0)
{
lean_object* v___x_102_; lean_object* v___x_103_; lean_object* v___x_104_; 
v___x_102_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_103_ = lean_string_append(v___x_102_, v_text_98_);
v___x_104_ = lean_string_append(v___x_103_, v___x_102_);
return v___x_104_;
}
else
{
lean_object* v___x_105_; 
v___x_105_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
return v___x_105_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph___boxed(lean_object* v_text_106_){
_start:
{
lean_object* v_res_107_; 
v_res_107_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph(v_text_106_);
lean_dec_ref(v_text_106_);
return v_res_107_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_commandUsage_spec__0(lean_object* v_a_108_, lean_object* v_a_109_){
_start:
{
if (lean_obj_tag(v_a_108_) == 0)
{
lean_object* v___x_110_; 
v___x_110_ = l_List_reverse___redArg(v_a_109_);
return v___x_110_;
}
else
{
lean_object* v_head_111_; lean_object* v_tail_112_; lean_object* v___x_114_; uint8_t v_isShared_115_; uint8_t v_isSharedCheck_121_; 
v_head_111_ = lean_ctor_get(v_a_108_, 0);
v_tail_112_ = lean_ctor_get(v_a_108_, 1);
v_isSharedCheck_121_ = !lean_is_exclusive(v_a_108_);
if (v_isSharedCheck_121_ == 0)
{
v___x_114_ = v_a_108_;
v_isShared_115_ = v_isSharedCheck_121_;
goto v_resetjp_113_;
}
else
{
lean_inc(v_tail_112_);
lean_inc(v_head_111_);
lean_dec(v_a_108_);
v___x_114_ = lean_box(0);
v_isShared_115_ = v_isSharedCheck_121_;
goto v_resetjp_113_;
}
v_resetjp_113_:
{
lean_object* v___x_116_; lean_object* v___x_118_; 
v___x_116_ = lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage(v_head_111_);
if (v_isShared_115_ == 0)
{
lean_ctor_set(v___x_114_, 1, v_a_109_);
lean_ctor_set(v___x_114_, 0, v___x_116_);
v___x_118_ = v___x_114_;
goto v_reusejp_117_;
}
else
{
lean_object* v_reuseFailAlloc_120_; 
v_reuseFailAlloc_120_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_120_, 0, v___x_116_);
lean_ctor_set(v_reuseFailAlloc_120_, 1, v_a_109_);
v___x_118_ = v_reuseFailAlloc_120_;
goto v_reusejp_117_;
}
v_reusejp_117_:
{
v_a_108_ = v_tail_112_;
v_a_109_ = v___x_118_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(lean_object* v_x_122_, lean_object* v_x_123_){
_start:
{
if (lean_obj_tag(v_x_123_) == 0)
{
return v_x_122_;
}
else
{
lean_object* v_head_124_; lean_object* v_tail_125_; lean_object* v___x_126_; 
v_head_124_ = lean_ctor_get(v_x_123_, 0);
v_tail_125_ = lean_ctor_get(v_x_123_, 1);
v___x_126_ = lean_string_append(v_x_122_, v_head_124_);
v_x_122_ = v___x_126_;
v_x_123_ = v_tail_125_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1___boxed(lean_object* v_x_128_, lean_object* v_x_129_){
_start:
{
lean_object* v_res_130_; 
v_res_130_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(v_x_128_, v_x_129_);
lean_dec(v_x_129_);
return v_res_130_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage(lean_object* v_place_135_, lean_object* v_command_136_){
_start:
{
lean_object* v_name_137_; lean_object* v_summary_138_; lean_object* v_options_139_; lean_object* v_details_140_; lean_object* v___x_141_; lean_object* v___x_142_; lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; lean_object* v___x_146_; lean_object* v___x_147_; lean_object* v___x_148_; lean_object* v___x_149_; lean_object* v___x_150_; lean_object* v___x_151_; lean_object* v___x_152_; lean_object* v___x_153_; lean_object* v___x_154_; lean_object* v___x_155_; lean_object* v___x_156_; lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; lean_object* v___x_160_; lean_object* v___x_161_; lean_object* v___x_162_; lean_object* v___x_163_; lean_object* v___x_164_; 
v_name_137_ = lean_ctor_get(v_command_136_, 0);
lean_inc_ref(v_name_137_);
v_summary_138_ = lean_ctor_get(v_command_136_, 1);
lean_inc_ref(v_summary_138_);
v_options_139_ = lean_ctor_get(v_command_136_, 2);
lean_inc_ref(v_options_139_);
v_details_140_ = lean_ctor_get(v_command_136_, 3);
lean_inc_ref(v_details_140_);
lean_dec_ref(v_command_136_);
v___x_141_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0));
v___x_142_ = lean_string_append(v___x_141_, v_place_135_);
v___x_143_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_synopsis___closed__0));
v___x_144_ = lean_string_append(v___x_142_, v___x_143_);
v___x_145_ = lean_string_append(v___x_144_, v_name_137_);
lean_dec_ref(v_name_137_);
v___x_146_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__1));
v___x_147_ = lean_string_append(v___x_145_, v___x_146_);
v___x_148_ = lean_string_append(v___x_147_, v_summary_138_);
lean_dec_ref(v_summary_138_);
v___x_149_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_150_ = lean_string_append(v___x_148_, v___x_149_);
v___x_151_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__2));
v___x_152_ = lean_array_to_list(v_options_139_);
v___x_153_ = lean_box(0);
v___x_154_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_commandUsage_spec__0(v___x_152_, v___x_153_);
v___x_155_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
v___x_156_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(v___x_155_, v___x_154_);
lean_dec(v___x_154_);
v___x_157_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_helpOpt___closed__0));
v___x_158_ = lean_string_append(v___x_156_, v___x_157_);
v___x_159_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled(v___x_151_, v___x_158_);
lean_dec_ref(v___x_158_);
v___x_160_ = lean_string_append(v___x_150_, v___x_159_);
lean_dec_ref(v___x_159_);
v___x_161_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph(v_details_140_);
lean_dec_ref(v_details_140_);
v___x_162_ = lean_string_append(v___x_160_, v___x_161_);
lean_dec_ref(v___x_161_);
v___x_163_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__3));
v___x_164_ = lean_string_append(v___x_162_, v___x_163_);
return v___x_164_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___boxed(lean_object* v_place_165_, lean_object* v_command_166_){
_start:
{
lean_object* v_res_167_; 
v_res_167_ = lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage(v_place_165_, v_command_166_);
lean_dec_ref(v_place_165_);
return v_res_167_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1(lean_object* v_a_169_, lean_object* v_a_170_){
_start:
{
if (lean_obj_tag(v_a_169_) == 0)
{
lean_object* v___x_171_; 
v___x_171_ = l_List_reverse___redArg(v_a_170_);
return v___x_171_;
}
else
{
lean_object* v_head_172_; lean_object* v_tail_173_; lean_object* v___x_175_; uint8_t v_isShared_176_; uint8_t v_isSharedCheck_185_; 
v_head_172_ = lean_ctor_get(v_a_169_, 0);
v_tail_173_ = lean_ctor_get(v_a_169_, 1);
v_isSharedCheck_185_ = !lean_is_exclusive(v_a_169_);
if (v_isSharedCheck_185_ == 0)
{
v___x_175_ = v_a_169_;
v_isShared_176_ = v_isSharedCheck_185_;
goto v_resetjp_174_;
}
else
{
lean_inc(v_tail_173_);
lean_inc(v_head_172_);
lean_dec(v_a_169_);
v___x_175_ = lean_box(0);
v_isShared_176_ = v_isSharedCheck_185_;
goto v_resetjp_174_;
}
v_resetjp_174_:
{
lean_object* v___x_177_; lean_object* v___x_178_; lean_object* v___x_179_; lean_object* v___x_180_; lean_object* v___x_182_; 
v___x_177_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_178_ = ((lean_object*)(lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1___closed__0));
v___x_179_ = lean_string_append(v___x_178_, v_head_172_);
lean_dec(v_head_172_);
v___x_180_ = lean_string_append(v___x_179_, v___x_177_);
if (v_isShared_176_ == 0)
{
lean_ctor_set(v___x_175_, 1, v_a_170_);
lean_ctor_set(v___x_175_, 0, v___x_180_);
v___x_182_ = v___x_175_;
goto v_reusejp_181_;
}
else
{
lean_object* v_reuseFailAlloc_184_; 
v_reuseFailAlloc_184_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_184_, 0, v___x_180_);
lean_ctor_set(v_reuseFailAlloc_184_, 1, v_a_170_);
v___x_182_ = v_reuseFailAlloc_184_;
goto v_reusejp_181_;
}
v_reusejp_181_:
{
v_a_169_ = v_tail_173_;
v_a_170_ = v___x_182_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__0(lean_object* v_a_186_, lean_object* v_a_187_){
_start:
{
if (lean_obj_tag(v_a_186_) == 0)
{
lean_object* v___x_188_; 
v___x_188_ = l_List_reverse___redArg(v_a_187_);
return v___x_188_;
}
else
{
lean_object* v_head_189_; lean_object* v_tail_190_; lean_object* v___x_192_; uint8_t v_isShared_193_; uint8_t v_isSharedCheck_207_; 
v_head_189_ = lean_ctor_get(v_a_186_, 0);
v_tail_190_ = lean_ctor_get(v_a_186_, 1);
v_isSharedCheck_207_ = !lean_is_exclusive(v_a_186_);
if (v_isSharedCheck_207_ == 0)
{
v___x_192_ = v_a_186_;
v_isShared_193_ = v_isSharedCheck_207_;
goto v_resetjp_191_;
}
else
{
lean_inc(v_tail_190_);
lean_inc(v_head_189_);
lean_dec(v_a_186_);
v___x_192_ = lean_box(0);
v_isShared_193_ = v_isSharedCheck_207_;
goto v_resetjp_191_;
}
v_resetjp_191_:
{
lean_object* v_name_194_; lean_object* v_summary_195_; lean_object* v___x_196_; lean_object* v___x_197_; lean_object* v___x_198_; lean_object* v___x_199_; lean_object* v___x_200_; lean_object* v___x_201_; lean_object* v___x_202_; lean_object* v___x_204_; 
v_name_194_ = lean_ctor_get(v_head_189_, 0);
lean_inc_ref(v_name_194_);
v_summary_195_ = lean_ctor_get(v_head_189_, 1);
lean_inc_ref(v_summary_195_);
lean_dec(v_head_189_);
v___x_196_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__0));
v___x_197_ = lean_string_append(v___x_196_, v_name_194_);
lean_dec_ref(v_name_194_);
v___x_198_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__1));
v___x_199_ = lean_string_append(v___x_197_, v___x_198_);
v___x_200_ = lean_string_append(v___x_199_, v_summary_195_);
lean_dec_ref(v_summary_195_);
v___x_201_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_202_ = lean_string_append(v___x_200_, v___x_201_);
if (v_isShared_193_ == 0)
{
lean_ctor_set(v___x_192_, 1, v_a_187_);
lean_ctor_set(v___x_192_, 0, v___x_202_);
v___x_204_ = v___x_192_;
goto v_reusejp_203_;
}
else
{
lean_object* v_reuseFailAlloc_206_; 
v_reuseFailAlloc_206_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_206_, 0, v___x_202_);
lean_ctor_set(v_reuseFailAlloc_206_, 1, v_a_187_);
v___x_204_ = v_reuseFailAlloc_206_;
goto v_reusejp_203_;
}
v_reusejp_203_:
{
v_a_186_ = v_tail_190_;
v_a_187_ = v___x_204_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_programUsage(lean_object* v_program_213_){
_start:
{
lean_object* v_name_214_; lean_object* v_synopsis_215_; lean_object* v_commands_216_; lean_object* v_notes_217_; lean_object* v___y_219_; lean_object* v___x_239_; 
v_name_214_ = lean_ctor_get(v_program_213_, 0);
lean_inc_ref(v_name_214_);
v_synopsis_215_ = lean_ctor_get(v_program_213_, 1);
lean_inc_ref(v_synopsis_215_);
v_commands_216_ = lean_ctor_get(v_program_213_, 2);
lean_inc_ref(v_commands_216_);
v_notes_217_ = lean_ctor_get(v_program_213_, 3);
lean_inc_ref(v_notes_217_);
lean_dec_ref(v_program_213_);
v___x_239_ = lean_array_to_list(v_synopsis_215_);
if (lean_obj_tag(v___x_239_) == 0)
{
lean_object* v___x_240_; lean_object* v___x_241_; lean_object* v___x_242_; lean_object* v___x_243_; 
v___x_240_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0));
v___x_241_ = lean_string_append(v___x_240_, v_name_214_);
v___x_242_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__4));
v___x_243_ = lean_string_append(v___x_241_, v___x_242_);
v___y_219_ = v___x_243_;
goto v___jp_218_;
}
else
{
lean_object* v_head_244_; lean_object* v_tail_245_; lean_object* v___x_246_; lean_object* v___x_247_; lean_object* v___x_248_; lean_object* v___x_249_; lean_object* v___x_250_; lean_object* v___x_251_; lean_object* v___x_252_; lean_object* v___x_253_; lean_object* v___x_254_; 
v_head_244_ = lean_ctor_get(v___x_239_, 0);
lean_inc(v_head_244_);
v_tail_245_ = lean_ctor_get(v___x_239_, 1);
lean_inc(v_tail_245_);
lean_dec_ref_known(v___x_239_, 2);
v___x_246_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_commandUsage___closed__0));
v___x_247_ = lean_string_append(v___x_246_, v_head_244_);
lean_dec(v_head_244_);
v___x_248_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_249_ = lean_string_append(v___x_247_, v___x_248_);
v___x_250_ = lean_box(0);
v___x_251_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__1(v_tail_245_, v___x_250_);
v___x_252_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
v___x_253_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(v___x_252_, v___x_251_);
lean_dec(v___x_251_);
v___x_254_ = lean_string_append(v___x_249_, v___x_253_);
lean_dec_ref(v___x_253_);
v___y_219_ = v___x_254_;
goto v___jp_218_;
}
v___jp_218_:
{
lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; lean_object* v_commands_224_; lean_object* v___x_225_; lean_object* v___x_226_; lean_object* v___x_227_; lean_object* v___x_228_; lean_object* v___x_229_; lean_object* v___x_230_; lean_object* v___x_231_; lean_object* v___x_232_; lean_object* v___x_233_; lean_object* v___x_234_; lean_object* v___x_235_; lean_object* v___x_236_; lean_object* v___x_237_; lean_object* v___x_238_; 
v___x_220_ = lean_array_to_list(v_commands_216_);
v___x_221_ = lean_box(0);
v___x_222_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_Cli_programUsage_spec__0(v___x_220_, v___x_221_);
v___x_223_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__6));
v_commands_224_ = lp_leanfran_x2dcpp_List_foldl___at___00Leanfran_Cli_commandUsage_spec__1(v___x_223_, v___x_222_);
lean_dec(v___x_222_);
v___x_225_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__0));
v___x_226_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_titled(v___x_225_, v_commands_224_);
lean_dec_ref(v_commands_224_);
v___x_227_ = lean_string_append(v___y_219_, v___x_226_);
lean_dec_ref(v___x_226_);
v___x_228_ = lp_leanfran_x2dcpp___private_Leanfran_Cli_Usage_0__Leanfran_Cli_paragraph(v_notes_217_);
lean_dec_ref(v_notes_217_);
v___x_229_ = lean_string_append(v___x_227_, v___x_228_);
lean_dec_ref(v___x_228_);
v___x_230_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__1));
v___x_231_ = lean_string_append(v___x_230_, v_name_214_);
lean_dec_ref(v_name_214_);
v___x_232_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__2));
v___x_233_ = lean_string_append(v___x_231_, v___x_232_);
v___x_234_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_programUsage___closed__3));
v___x_235_ = lean_string_append(v___x_233_, v___x_234_);
v___x_236_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_Opt_usage___closed__2));
v___x_237_ = lean_string_append(v___x_235_, v___x_236_);
v___x_238_ = lean_string_append(v___x_229_, v___x_237_);
lean_dec_ref(v___x_237_);
return v___x_238_;
}
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Usage(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Cli_Exit(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
