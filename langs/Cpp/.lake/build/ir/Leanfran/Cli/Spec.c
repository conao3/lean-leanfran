// Lean compiler output
// Module: Leanfran.Cli.Spec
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
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
uint8_t lean_usize_dec_eq(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
uint8_t lean_string_dec_eq(lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
size_t lean_usize_of_nat(lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
size_t lean_array_size(lean_object*);
lean_object* lean_array_fget(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx(uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim(lean_object*, lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___redArg(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___redArg___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim(lean_object*, uint8_t, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq(uint8_t, uint8_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq___boxed(lean_object*, lean_object*);
static const lean_closure_object lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_closure_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 245}, .m_fun = (void*)lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq___boxed, .m_arity = 2, .m_num_fixed = 0, .m_objs = {} };
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity_default;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = "<value>"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__1_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__2_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*5 + 8, .m_other = 5, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__1_value),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__2_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__0_value),LEAN_SCALAR_PTR_LITERAL(1, 0, 0, 0, 0, 0, 0, 0)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__3_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__3_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__3_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedParsed_default___closed__0_value;
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(lean_object*, lean_object*, size_t, size_t);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx(uint8_t v_x_1_){
_start:
{
switch(v_x_1_)
{
case 0:
{
lean_object* v___x_2_; 
v___x_2_ = lean_unsigned_to_nat(0u);
return v___x_2_;
}
case 1:
{
lean_object* v___x_3_; 
v___x_3_ = lean_unsigned_to_nat(1u);
return v___x_3_;
}
default: 
{
lean_object* v___x_4_; 
v___x_4_ = lean_unsigned_to_nat(2u);
return v___x_4_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx___boxed(lean_object* v_x_5_){
_start:
{
uint8_t v_x_boxed_6_; lean_object* v_res_7_; 
v_x_boxed_6_ = lean_unbox(v_x_5_);
v_res_7_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx(v_x_boxed_6_);
return v_res_7_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___redArg(lean_object* v_k_8_){
_start:
{
lean_inc(v_k_8_);
return v_k_8_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___redArg___boxed(lean_object* v_k_9_){
_start:
{
lean_object* v_res_10_; 
v_res_10_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___redArg(v_k_9_);
lean_dec(v_k_9_);
return v_res_10_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim(lean_object* v_motive_11_, lean_object* v_ctorIdx_12_, uint8_t v_t_13_, lean_object* v_h_14_, lean_object* v_k_15_){
_start:
{
lean_inc(v_k_15_);
return v_k_15_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim___boxed(lean_object* v_motive_16_, lean_object* v_ctorIdx_17_, lean_object* v_t_18_, lean_object* v_h_19_, lean_object* v_k_20_){
_start:
{
uint8_t v_t_boxed_21_; lean_object* v_res_22_; 
v_t_boxed_21_ = lean_unbox(v_t_18_);
v_res_22_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorElim(v_motive_16_, v_ctorIdx_17_, v_t_boxed_21_, v_h_19_, v_k_20_);
lean_dec(v_k_20_);
lean_dec(v_ctorIdx_17_);
return v_res_22_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___redArg(lean_object* v_flag_23_){
_start:
{
lean_inc(v_flag_23_);
return v_flag_23_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___redArg___boxed(lean_object* v_flag_24_){
_start:
{
lean_object* v_res_25_; 
v_res_25_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___redArg(v_flag_24_);
lean_dec(v_flag_24_);
return v_res_25_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim(lean_object* v_motive_26_, uint8_t v_t_27_, lean_object* v_h_28_, lean_object* v_flag_29_){
_start:
{
lean_inc(v_flag_29_);
return v_flag_29_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim___boxed(lean_object* v_motive_30_, lean_object* v_t_31_, lean_object* v_h_32_, lean_object* v_flag_33_){
_start:
{
uint8_t v_t_boxed_34_; lean_object* v_res_35_; 
v_t_boxed_34_ = lean_unbox(v_t_31_);
v_res_35_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_flag_elim(v_motive_30_, v_t_boxed_34_, v_h_32_, v_flag_33_);
lean_dec(v_flag_33_);
return v_res_35_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___redArg(lean_object* v_one_36_){
_start:
{
lean_inc(v_one_36_);
return v_one_36_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___redArg___boxed(lean_object* v_one_37_){
_start:
{
lean_object* v_res_38_; 
v_res_38_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___redArg(v_one_37_);
lean_dec(v_one_37_);
return v_res_38_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim(lean_object* v_motive_39_, uint8_t v_t_40_, lean_object* v_h_41_, lean_object* v_one_42_){
_start:
{
lean_inc(v_one_42_);
return v_one_42_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim___boxed(lean_object* v_motive_43_, lean_object* v_t_44_, lean_object* v_h_45_, lean_object* v_one_46_){
_start:
{
uint8_t v_t_boxed_47_; lean_object* v_res_48_; 
v_t_boxed_47_ = lean_unbox(v_t_44_);
v_res_48_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_one_elim(v_motive_43_, v_t_boxed_47_, v_h_45_, v_one_46_);
lean_dec(v_one_46_);
return v_res_48_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___redArg(lean_object* v_many_49_){
_start:
{
lean_inc(v_many_49_);
return v_many_49_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___redArg___boxed(lean_object* v_many_50_){
_start:
{
lean_object* v_res_51_; 
v_res_51_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___redArg(v_many_50_);
lean_dec(v_many_50_);
return v_res_51_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim(lean_object* v_motive_52_, uint8_t v_t_53_, lean_object* v_h_54_, lean_object* v_many_55_){
_start:
{
lean_inc(v_many_55_);
return v_many_55_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim___boxed(lean_object* v_motive_56_, lean_object* v_t_57_, lean_object* v_h_58_, lean_object* v_many_59_){
_start:
{
uint8_t v_t_boxed_60_; lean_object* v_res_61_; 
v_t_boxed_60_ = lean_unbox(v_t_57_);
v_res_61_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_many_elim(v_motive_56_, v_t_boxed_60_, v_h_58_, v_many_59_);
lean_dec(v_many_59_);
return v_res_61_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq(uint8_t v_x_62_, uint8_t v_y_63_){
_start:
{
lean_object* v___x_64_; lean_object* v___x_65_; uint8_t v___x_66_; 
v___x_64_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx(v_x_62_);
v___x_65_ = lp_leanfran_x2dcpp_Leanfran_Cli_Arity_ctorIdx(v_y_63_);
v___x_66_ = lean_nat_dec_eq(v___x_64_, v___x_65_);
lean_dec(v___x_65_);
lean_dec(v___x_64_);
return v___x_66_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq___boxed(lean_object* v_x_67_, lean_object* v_y_68_){
_start:
{
uint8_t v_x_21__boxed_69_; uint8_t v_y_22__boxed_70_; uint8_t v_res_71_; lean_object* v_r_72_; 
v_x_21__boxed_69_ = lean_unbox(v_x_67_);
v_y_22__boxed_70_ = lean_unbox(v_y_68_);
v_res_71_ = lp_leanfran_x2dcpp_Leanfran_Cli_instBEqArity_beq(v_x_21__boxed_69_, v_y_22__boxed_70_);
v_r_72_ = lean_box(v_res_71_);
return v_r_72_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity_default(void){
_start:
{
uint8_t v___x_75_; 
v___x_75_ = 0;
return v___x_75_;
}
}
static uint8_t _init_lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity(void){
_start:
{
uint8_t v___x_76_; 
v___x_76_ = 0;
return v___x_76_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(lean_object* v_name_94_, lean_object* v_as_95_, size_t v_i_96_, size_t v_stop_97_){
_start:
{
uint8_t v___x_98_; 
v___x_98_ = lean_usize_dec_eq(v_i_96_, v_stop_97_);
if (v___x_98_ == 0)
{
lean_object* v___x_99_; lean_object* v_fst_100_; uint8_t v___x_101_; 
v___x_99_ = lean_array_uget_borrowed(v_as_95_, v_i_96_);
v_fst_100_ = lean_ctor_get(v___x_99_, 0);
v___x_101_ = lean_string_dec_eq(v_fst_100_, v_name_94_);
if (v___x_101_ == 0)
{
size_t v___x_102_; size_t v___x_103_; 
v___x_102_ = ((size_t)1ULL);
v___x_103_ = lean_usize_add(v_i_96_, v___x_102_);
v_i_96_ = v___x_103_;
goto _start;
}
else
{
return v___x_101_;
}
}
else
{
uint8_t v___x_105_; 
v___x_105_ = 0;
return v___x_105_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0___boxed(lean_object* v_name_106_, lean_object* v_as_107_, lean_object* v_i_108_, lean_object* v_stop_109_){
_start:
{
size_t v_i_boxed_110_; size_t v_stop_boxed_111_; uint8_t v_res_112_; lean_object* v_r_113_; 
v_i_boxed_110_ = lean_unbox_usize(v_i_108_);
lean_dec(v_i_108_);
v_stop_boxed_111_ = lean_unbox_usize(v_stop_109_);
lean_dec(v_stop_109_);
v_res_112_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(v_name_106_, v_as_107_, v_i_boxed_110_, v_stop_boxed_111_);
lean_dec_ref(v_as_107_);
lean_dec_ref(v_name_106_);
v_r_113_ = lean_box(v_res_112_);
return v_r_113_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(lean_object* v_parsed_114_, lean_object* v_name_115_){
_start:
{
lean_object* v___x_116_; lean_object* v___x_117_; uint8_t v___x_118_; 
v___x_116_ = lean_unsigned_to_nat(0u);
v___x_117_ = lean_array_get_size(v_parsed_114_);
v___x_118_ = lean_nat_dec_lt(v___x_116_, v___x_117_);
if (v___x_118_ == 0)
{
return v___x_118_;
}
else
{
if (v___x_118_ == 0)
{
return v___x_118_;
}
else
{
size_t v___x_119_; size_t v___x_120_; uint8_t v___x_121_; 
v___x_119_ = ((size_t)0ULL);
v___x_120_ = lean_usize_of_nat(v___x_117_);
v___x_121_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_anyMUnsafe_any___at___00Leanfran_Cli_Parsed_flag_spec__0(v_name_115_, v_parsed_114_, v___x_119_, v___x_120_);
return v___x_121_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag___boxed(lean_object* v_parsed_122_, lean_object* v_name_123_){
_start:
{
uint8_t v_res_124_; lean_object* v_r_125_; 
v_res_124_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(v_parsed_122_, v_name_123_);
lean_dec_ref(v_name_123_);
lean_dec_ref(v_parsed_122_);
v_r_125_ = lean_box(v_res_124_);
return v_r_125_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0(lean_object* v_name_129_, lean_object* v_as_130_, size_t v_sz_131_, size_t v_i_132_, lean_object* v_b_133_){
_start:
{
uint8_t v___x_134_; 
v___x_134_ = lean_usize_dec_lt(v_i_132_, v_sz_131_);
if (v___x_134_ == 0)
{
lean_inc_ref(v_b_133_);
return v_b_133_;
}
else
{
lean_object* v_a_135_; lean_object* v_fst_136_; lean_object* v___x_137_; uint8_t v___x_138_; 
v_a_135_ = lean_array_uget_borrowed(v_as_130_, v_i_132_);
v_fst_136_ = lean_ctor_get(v_a_135_, 0);
v___x_137_ = lean_box(0);
v___x_138_ = lean_string_dec_eq(v_fst_136_, v_name_129_);
if (v___x_138_ == 0)
{
lean_object* v___x_139_; size_t v___x_140_; size_t v___x_141_; 
v___x_139_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___closed__0));
v___x_140_ = ((size_t)1ULL);
v___x_141_ = lean_usize_add(v_i_132_, v___x_140_);
v_i_132_ = v___x_141_;
v_b_133_ = v___x_139_;
goto _start;
}
else
{
lean_object* v___x_143_; lean_object* v___x_144_; lean_object* v___x_145_; 
lean_inc(v_a_135_);
v___x_143_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_143_, 0, v_a_135_);
v___x_144_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_144_, 0, v___x_143_);
v___x_145_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_145_, 0, v___x_144_);
lean_ctor_set(v___x_145_, 1, v___x_137_);
return v___x_145_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___boxed(lean_object* v_name_146_, lean_object* v_as_147_, lean_object* v_sz_148_, lean_object* v_i_149_, lean_object* v_b_150_){
_start:
{
size_t v_sz_boxed_151_; size_t v_i_boxed_152_; lean_object* v_res_153_; 
v_sz_boxed_151_ = lean_unbox_usize(v_sz_148_);
lean_dec(v_sz_148_);
v_i_boxed_152_ = lean_unbox_usize(v_i_149_);
lean_dec(v_i_149_);
v_res_153_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0(v_name_146_, v_as_147_, v_sz_boxed_151_, v_i_boxed_152_, v_b_150_);
lean_dec_ref(v_b_150_);
lean_dec_ref(v_as_147_);
lean_dec_ref(v_name_146_);
return v_res_153_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(lean_object* v_parsed_154_, lean_object* v_name_155_){
_start:
{
lean_object* v___x_158_; size_t v_sz_159_; size_t v___x_160_; lean_object* v___x_161_; lean_object* v_fst_162_; 
v___x_158_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0___closed__0));
v_sz_159_ = lean_array_size(v_parsed_154_);
v___x_160_ = ((size_t)0ULL);
v___x_161_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Cli_Parsed_many_spec__0(v_name_155_, v_parsed_154_, v_sz_159_, v___x_160_, v___x_158_);
v_fst_162_ = lean_ctor_get(v___x_161_, 0);
lean_inc(v_fst_162_);
lean_dec_ref(v___x_161_);
if (lean_obj_tag(v_fst_162_) == 0)
{
goto v___jp_156_;
}
else
{
lean_object* v_val_163_; 
v_val_163_ = lean_ctor_get(v_fst_162_, 0);
lean_inc(v_val_163_);
lean_dec_ref_known(v_fst_162_, 1);
if (lean_obj_tag(v_val_163_) == 0)
{
goto v___jp_156_;
}
else
{
lean_object* v_val_164_; lean_object* v_snd_165_; 
v_val_164_ = lean_ctor_get(v_val_163_, 0);
lean_inc(v_val_164_);
lean_dec_ref_known(v_val_163_, 1);
v_snd_165_ = lean_ctor_get(v_val_164_, 1);
lean_inc(v_snd_165_);
lean_dec(v_val_164_);
return v_snd_165_;
}
}
v___jp_156_:
{
lean_object* v___x_157_; 
v___x_157_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedOpt_default___closed__2));
return v___x_157_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many___boxed(lean_object* v_parsed_166_, lean_object* v_name_167_){
_start:
{
lean_object* v_res_168_; 
v_res_168_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_166_, v_name_167_);
lean_dec_ref(v_name_167_);
lean_dec_ref(v_parsed_166_);
return v_res_168_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object* v_parsed_169_, lean_object* v_name_170_){
_start:
{
lean_object* v___x_171_; lean_object* v___x_172_; lean_object* v___x_173_; uint8_t v___x_174_; 
v___x_171_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_169_, v_name_170_);
v___x_172_ = lean_unsigned_to_nat(0u);
v___x_173_ = lean_array_get_size(v___x_171_);
v___x_174_ = lean_nat_dec_lt(v___x_172_, v___x_173_);
if (v___x_174_ == 0)
{
lean_object* v___x_175_; 
lean_dec_ref(v___x_171_);
v___x_175_ = lean_box(0);
return v___x_175_;
}
else
{
lean_object* v___x_176_; lean_object* v___x_177_; 
v___x_176_ = lean_array_fget(v___x_171_, v___x_172_);
lean_dec_ref(v___x_171_);
v___x_177_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_177_, 0, v___x_176_);
return v___x_177_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f___boxed(lean_object* v_parsed_178_, lean_object* v_name_179_){
_start:
{
lean_object* v_res_180_; 
v_res_180_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_178_, v_name_179_);
lean_dec_ref(v_name_179_);
lean_dec_ref(v_parsed_178_);
return v_res_180_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object* v_parsed_181_, lean_object* v_name_182_, lean_object* v_fallback_183_){
_start:
{
lean_object* v___x_184_; 
v___x_184_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_181_, v_name_182_);
if (lean_obj_tag(v___x_184_) == 0)
{
lean_inc_ref(v_fallback_183_);
return v_fallback_183_;
}
else
{
lean_object* v_val_185_; 
v_val_185_ = lean_ctor_get(v___x_184_, 0);
lean_inc(v_val_185_);
lean_dec_ref_known(v___x_184_, 1);
return v_val_185_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD___boxed(lean_object* v_parsed_186_, lean_object* v_name_187_, lean_object* v_fallback_188_){
_start:
{
lean_object* v_res_189_; 
v_res_189_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(v_parsed_186_, v_name_187_, v_fallback_188_);
lean_dec_ref(v_fallback_188_);
lean_dec_ref(v_name_187_);
lean_dec_ref(v_parsed_186_);
return v_res_189_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Cli_Spec(uint8_t builtin) {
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
lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity_default = _init_lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity_default();
lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity = _init_lp_leanfran_x2dcpp_Leanfran_Cli_instInhabitedArity();
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
