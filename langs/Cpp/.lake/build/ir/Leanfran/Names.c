// Lean compiler output
// Module: Leanfran.Names
// Imports: public import Init public meta import Init public import Lean.Compiler.CSimpAttr public import Lean.Environment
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
lean_object* l_List_reverse___redArg(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* lean_string_push(lean_object*, uint32_t);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
lean_object* lean_array_fget_borrowed(lean_object*, lean_object*);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
uint32_t lean_uint32_add(uint32_t, uint32_t);
lean_object* lean_array_get_size(lean_object*);
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_array_get_borrowed(lean_object*, lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
uint32_t lean_string_utf8_get_fast(lean_object*, lean_object*);
lean_object* lean_string_utf8_next_fast(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
uint8_t lean_uint32_dec_eq(uint32_t, uint32_t);
lean_object* l_String_splitOnAux(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
uint32_t lean_string_utf8_get(lean_object*, lean_object*);
lean_object* lean_string_utf8_set(lean_object*, lean_object*, uint32_t);
lean_object* l_List_foldl___at___00Lean_rewriteManualLinks_spec__1(lean_object*, lean_object*);
extern lean_object* l_Lean_Compiler_CSimp_ext;
lean_object* l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
lean_object* l_Lean_PersistentEnvExtension_getModuleEntries___redArg(lean_object*, lean_object*, lean_object*, lean_object*, uint8_t);
size_t lean_array_size(lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget(lean_object*, size_t);
uint8_t lean_name_eq(lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
uint8_t l_Lean_Name_isPrefixOf(lean_object*, lean_object*);
lean_object* l_Lean_Name_replacePrefix(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_Environment_getModuleIdxFor_x3f(lean_object*, lean_object*);
lean_object* l_Lean_Environment_header(lean_object*);
lean_object* l_Lean_EnvironmentHeader_moduleNames(lean_object*);
lean_object* l_List_range(lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* lean_string_data(lean_object*);
lean_object* lean_array_mk(lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_componentString___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_componentString___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_componentString___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_componentString(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_stripName(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_stripName___boxed(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "_"};
static const lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "_prime"};
static const lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "_bang"};
static const lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "_q"};
static const lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_sanitize(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_sanitize___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_camelParts_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelParts(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelParts___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_camelJoin_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelJoin(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelJoin___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_capitalizeIdent(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_capitalizeIdent___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_snakeCase(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_csimpTarget(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_csimpTarget___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_componentString(lean_object* v_x_2_){
_start:
{
switch(lean_obj_tag(v_x_2_))
{
case 0:
{
lean_object* v___x_3_; 
v___x_3_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
return v___x_3_;
}
case 1:
{
lean_object* v_str_4_; 
v_str_4_ = lean_ctor_get(v_x_2_, 1);
lean_inc_ref(v_str_4_);
lean_dec_ref_known(v_x_2_, 2);
return v_str_4_;
}
default: 
{
lean_object* v_i_5_; lean_object* v___x_6_; 
v_i_5_ = lean_ctor_get(v_x_2_, 1);
lean_inc(v_i_5_);
lean_dec_ref_known(v_x_2_, 2);
v___x_6_ = l_Nat_reprFast(v_i_5_);
return v___x_6_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_stripName(lean_object* v_strip_7_, lean_object* v_n_8_){
_start:
{
lean_object* v___x_9_; uint8_t v___x_10_; 
v___x_9_ = lean_box(0);
v___x_10_ = lean_name_eq(v_strip_7_, v___x_9_);
if (v___x_10_ == 0)
{
uint8_t v___x_11_; 
v___x_11_ = l_Lean_Name_isPrefixOf(v_strip_7_, v_n_8_);
if (v___x_11_ == 0)
{
return v_n_8_;
}
else
{
uint8_t v___x_12_; 
v___x_12_ = lean_name_eq(v_strip_7_, v_n_8_);
if (v___x_12_ == 0)
{
lean_object* v___x_13_; 
v___x_13_ = l_Lean_Name_replacePrefix(v_n_8_, v_strip_7_, v___x_9_);
return v___x_13_;
}
else
{
return v_n_8_;
}
}
}
else
{
return v_n_8_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_stripName___boxed(lean_object* v_strip_14_, lean_object* v_n_15_){
_start:
{
lean_object* v_res_16_; 
v_res_16_ = lp_leanfran_x2dcpp_Leanfran_stripName(v_strip_14_, v_n_15_);
lean_dec(v_strip_14_);
return v_res_16_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg(lean_object* v___x_21_, lean_object* v_s_22_, lean_object* v_a_23_, lean_object* v_b_24_){
_start:
{
uint8_t v_decide_25_; 
v_decide_25_ = lean_nat_dec_eq(v_a_23_, v___x_21_);
if (v_decide_25_ == 0)
{
uint32_t v___x_26_; lean_object* v___x_27_; lean_object* v___y_29_; uint32_t v___x_49_; uint8_t v___x_50_; 
v___x_26_ = lean_string_utf8_get_fast(v_s_22_, v_a_23_);
v___x_27_ = lean_string_utf8_next_fast(v_s_22_, v_a_23_);
lean_dec(v_a_23_);
v___x_49_ = 63;
v___x_50_ = lean_uint32_dec_eq(v___x_26_, v___x_49_);
if (v___x_50_ == 0)
{
uint32_t v___x_51_; uint8_t v___x_52_; 
v___x_51_ = 33;
v___x_52_ = lean_uint32_dec_eq(v___x_26_, v___x_51_);
if (v___x_52_ == 0)
{
uint32_t v___x_53_; uint8_t v___x_54_; 
v___x_53_ = 39;
v___x_54_ = lean_uint32_dec_eq(v___x_26_, v___x_53_);
if (v___x_54_ == 0)
{
uint32_t v___x_55_; uint8_t v___x_56_; 
v___x_55_ = 65;
v___x_56_ = lean_uint32_dec_le(v___x_55_, v___x_26_);
if (v___x_56_ == 0)
{
goto v___jp_44_;
}
else
{
uint32_t v___x_57_; uint8_t v___x_58_; 
v___x_57_ = 90;
v___x_58_ = lean_uint32_dec_le(v___x_26_, v___x_57_);
if (v___x_58_ == 0)
{
goto v___jp_44_;
}
else
{
goto v___jp_32_;
}
}
}
else
{
lean_object* v___x_59_; lean_object* v___x_60_; 
v___x_59_ = ((lean_object*)(lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__1));
v___x_60_ = lean_string_append(v_b_24_, v___x_59_);
v_a_23_ = v___x_27_;
v_b_24_ = v___x_60_;
goto _start;
}
}
else
{
lean_object* v___x_62_; lean_object* v___x_63_; 
v___x_62_ = ((lean_object*)(lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__2));
v___x_63_ = lean_string_append(v_b_24_, v___x_62_);
v_a_23_ = v___x_27_;
v_b_24_ = v___x_63_;
goto _start;
}
}
else
{
lean_object* v___x_65_; lean_object* v___x_66_; 
v___x_65_ = ((lean_object*)(lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__3));
v___x_66_ = lean_string_append(v_b_24_, v___x_65_);
v_a_23_ = v___x_27_;
v_b_24_ = v___x_66_;
goto _start;
}
v___jp_28_:
{
lean_object* v___x_30_; 
v___x_30_ = lean_string_append(v_b_24_, v___y_29_);
lean_dec_ref(v___y_29_);
v_a_23_ = v___x_27_;
v_b_24_ = v___x_30_;
goto _start;
}
v___jp_32_:
{
lean_object* v___x_33_; lean_object* v___x_34_; 
v___x_33_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
v___x_34_ = lean_string_push(v___x_33_, v___x_26_);
v___y_29_ = v___x_34_;
goto v___jp_28_;
}
v___jp_35_:
{
uint32_t v___x_36_; uint8_t v___x_37_; 
v___x_36_ = 95;
v___x_37_ = lean_uint32_dec_eq(v___x_26_, v___x_36_);
if (v___x_37_ == 0)
{
lean_object* v___x_38_; 
v___x_38_ = ((lean_object*)(lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__0));
v___y_29_ = v___x_38_;
goto v___jp_28_;
}
else
{
goto v___jp_32_;
}
}
v___jp_39_:
{
uint32_t v___x_40_; uint8_t v___x_41_; 
v___x_40_ = 48;
v___x_41_ = lean_uint32_dec_le(v___x_40_, v___x_26_);
if (v___x_41_ == 0)
{
goto v___jp_35_;
}
else
{
uint32_t v___x_42_; uint8_t v___x_43_; 
v___x_42_ = 57;
v___x_43_ = lean_uint32_dec_le(v___x_26_, v___x_42_);
if (v___x_43_ == 0)
{
goto v___jp_35_;
}
else
{
goto v___jp_32_;
}
}
}
v___jp_44_:
{
uint32_t v___x_45_; uint8_t v___x_46_; 
v___x_45_ = 97;
v___x_46_ = lean_uint32_dec_le(v___x_45_, v___x_26_);
if (v___x_46_ == 0)
{
goto v___jp_39_;
}
else
{
uint32_t v___x_47_; uint8_t v___x_48_; 
v___x_47_ = 122;
v___x_48_ = lean_uint32_dec_le(v___x_26_, v___x_47_);
if (v___x_48_ == 0)
{
goto v___jp_39_;
}
else
{
goto v___jp_32_;
}
}
}
}
else
{
lean_dec(v_a_23_);
return v_b_24_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___boxed(lean_object* v___x_68_, lean_object* v_s_69_, lean_object* v_a_70_, lean_object* v_b_71_){
_start:
{
lean_object* v_res_72_; 
v_res_72_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg(v___x_68_, v_s_69_, v_a_70_, v_b_71_);
lean_dec_ref(v_s_69_);
lean_dec(v___x_68_);
return v_res_72_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_sanitize(lean_object* v_s_73_){
_start:
{
lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; 
v___x_74_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
v___x_75_ = lean_string_utf8_byte_size(v_s_73_);
v___x_76_ = lean_unsigned_to_nat(0u);
v___x_77_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg(v___x_75_, v_s_73_, v___x_76_, v___x_74_);
return v___x_77_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_sanitize___boxed(lean_object* v_s_78_){
_start:
{
lean_object* v_res_79_; 
v_res_79_ = lp_leanfran_x2dcpp_Leanfran_sanitize(v_s_78_);
lean_dec_ref(v_s_78_);
return v_res_79_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0(lean_object* v___x_80_, lean_object* v___x_81_, lean_object* v_s_82_, lean_object* v_inst_83_, lean_object* v_R_84_, lean_object* v_a_85_, lean_object* v_b_86_, lean_object* v_c_87_){
_start:
{
lean_object* v___x_88_; 
v___x_88_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg(v___x_81_, v_s_82_, v_a_85_, v_b_86_);
return v___x_88_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___boxed(lean_object* v___x_89_, lean_object* v___x_90_, lean_object* v_s_91_, lean_object* v_inst_92_, lean_object* v_R_93_, lean_object* v_a_94_, lean_object* v_b_95_, lean_object* v_c_96_){
_start:
{
lean_object* v_res_97_; 
v_res_97_ = lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0(v___x_89_, v___x_90_, v_s_91_, v_inst_92_, v_R_93_, v_a_94_, v_b_95_, v_c_96_);
lean_dec_ref(v_s_91_);
lean_dec(v___x_90_);
lean_dec_ref(v___x_89_);
return v_res_97_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_camelParts_spec__0(lean_object* v_a_98_, lean_object* v_a_99_){
_start:
{
if (lean_obj_tag(v_a_98_) == 0)
{
lean_object* v___x_100_; 
v___x_100_ = l_List_reverse___redArg(v_a_99_);
return v___x_100_;
}
else
{
lean_object* v_head_101_; lean_object* v_tail_102_; lean_object* v___x_104_; uint8_t v_isShared_105_; uint8_t v_isSharedCheck_114_; 
v_head_101_ = lean_ctor_get(v_a_98_, 0);
v_tail_102_ = lean_ctor_get(v_a_98_, 1);
v_isSharedCheck_114_ = !lean_is_exclusive(v_a_98_);
if (v_isSharedCheck_114_ == 0)
{
v___x_104_ = v_a_98_;
v_isShared_105_ = v_isSharedCheck_114_;
goto v_resetjp_103_;
}
else
{
lean_inc(v_tail_102_);
lean_inc(v_head_101_);
lean_dec(v_a_98_);
v___x_104_ = lean_box(0);
v_isShared_105_ = v_isSharedCheck_114_;
goto v_resetjp_103_;
}
v_resetjp_103_:
{
lean_object* v___x_106_; lean_object* v___x_107_; uint8_t v___x_108_; 
v___x_106_ = lean_string_utf8_byte_size(v_head_101_);
v___x_107_ = lean_unsigned_to_nat(0u);
v___x_108_ = lean_nat_dec_eq(v___x_106_, v___x_107_);
if (v___x_108_ == 0)
{
lean_object* v___x_110_; 
if (v_isShared_105_ == 0)
{
lean_ctor_set(v___x_104_, 1, v_a_99_);
v___x_110_ = v___x_104_;
goto v_reusejp_109_;
}
else
{
lean_object* v_reuseFailAlloc_112_; 
v_reuseFailAlloc_112_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_112_, 0, v_head_101_);
lean_ctor_set(v_reuseFailAlloc_112_, 1, v_a_99_);
v___x_110_ = v_reuseFailAlloc_112_;
goto v_reusejp_109_;
}
v_reusejp_109_:
{
v_a_98_ = v_tail_102_;
v_a_99_ = v___x_110_;
goto _start;
}
}
else
{
lean_del_object(v___x_104_);
lean_dec(v_head_101_);
v_a_98_ = v_tail_102_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelParts(lean_object* v_s_115_){
_start:
{
lean_object* v___x_116_; lean_object* v___x_117_; lean_object* v___x_118_; lean_object* v___x_119_; lean_object* v___x_120_; lean_object* v___x_121_; 
v___x_116_ = lp_leanfran_x2dcpp_Leanfran_sanitize(v_s_115_);
v___x_117_ = ((lean_object*)(lp_leanfran_x2dcpp_WellFounded_opaqueFix_u2083___at___00Leanfran_sanitize_spec__0___redArg___closed__0));
v___x_118_ = lean_unsigned_to_nat(0u);
v___x_119_ = lean_box(0);
v___x_120_ = l_String_splitOnAux(v___x_116_, v___x_117_, v___x_118_, v___x_118_, v___x_118_, v___x_119_);
lean_dec_ref(v___x_116_);
v___x_121_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_camelParts_spec__0(v___x_120_, v___x_119_);
return v___x_121_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelParts___boxed(lean_object* v_s_122_){
_start:
{
lean_object* v_res_123_; 
v_res_123_ = lp_leanfran_x2dcpp_Leanfran_camelParts(v_s_122_);
lean_dec_ref(v_s_122_);
return v_res_123_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_camelJoin_spec__0(lean_object* v_a_124_, lean_object* v_a_125_){
_start:
{
if (lean_obj_tag(v_a_124_) == 0)
{
lean_object* v___x_126_; 
v___x_126_ = l_List_reverse___redArg(v_a_125_);
return v___x_126_;
}
else
{
lean_object* v_head_127_; lean_object* v_tail_128_; lean_object* v___x_130_; uint8_t v_isShared_131_; uint8_t v_isSharedCheck_149_; 
v_head_127_ = lean_ctor_get(v_a_124_, 0);
v_tail_128_ = lean_ctor_get(v_a_124_, 1);
v_isSharedCheck_149_ = !lean_is_exclusive(v_a_124_);
if (v_isSharedCheck_149_ == 0)
{
v___x_130_ = v_a_124_;
v_isShared_131_ = v_isSharedCheck_149_;
goto v_resetjp_129_;
}
else
{
lean_inc(v_tail_128_);
lean_inc(v_head_127_);
lean_dec(v_a_124_);
v___x_130_ = lean_box(0);
v_isShared_131_ = v_isSharedCheck_149_;
goto v_resetjp_129_;
}
v_resetjp_129_:
{
lean_object* v___y_133_; lean_object* v___x_138_; uint32_t v___x_139_; uint32_t v___x_140_; uint8_t v___x_141_; 
v___x_138_ = lean_unsigned_to_nat(0u);
v___x_139_ = lean_string_utf8_get(v_head_127_, v___x_138_);
v___x_140_ = 97;
v___x_141_ = lean_uint32_dec_le(v___x_140_, v___x_139_);
if (v___x_141_ == 0)
{
lean_object* v___x_142_; 
v___x_142_ = lean_string_utf8_set(v_head_127_, v___x_138_, v___x_139_);
v___y_133_ = v___x_142_;
goto v___jp_132_;
}
else
{
uint32_t v___x_143_; uint8_t v___x_144_; 
v___x_143_ = 122;
v___x_144_ = lean_uint32_dec_le(v___x_139_, v___x_143_);
if (v___x_144_ == 0)
{
lean_object* v___x_145_; 
v___x_145_ = lean_string_utf8_set(v_head_127_, v___x_138_, v___x_139_);
v___y_133_ = v___x_145_;
goto v___jp_132_;
}
else
{
uint32_t v___x_146_; uint32_t v___x_147_; lean_object* v___x_148_; 
v___x_146_ = 4294967264;
v___x_147_ = lean_uint32_add(v___x_139_, v___x_146_);
v___x_148_ = lean_string_utf8_set(v_head_127_, v___x_138_, v___x_147_);
v___y_133_ = v___x_148_;
goto v___jp_132_;
}
}
v___jp_132_:
{
lean_object* v___x_135_; 
if (v_isShared_131_ == 0)
{
lean_ctor_set(v___x_130_, 1, v_a_125_);
lean_ctor_set(v___x_130_, 0, v___y_133_);
v___x_135_ = v___x_130_;
goto v_reusejp_134_;
}
else
{
lean_object* v_reuseFailAlloc_137_; 
v_reuseFailAlloc_137_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_137_, 0, v___y_133_);
lean_ctor_set(v_reuseFailAlloc_137_, 1, v_a_125_);
v___x_135_ = v_reuseFailAlloc_137_;
goto v_reusejp_134_;
}
v_reusejp_134_:
{
v_a_124_ = v_tail_128_;
v_a_125_ = v___x_135_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelJoin(lean_object* v_s_150_){
_start:
{
lean_object* v___x_151_; 
v___x_151_ = lp_leanfran_x2dcpp_Leanfran_camelParts(v_s_150_);
if (lean_obj_tag(v___x_151_) == 0)
{
lean_object* v___x_152_; 
v___x_152_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
return v___x_152_;
}
else
{
lean_object* v_head_153_; lean_object* v_tail_154_; lean_object* v___y_156_; lean_object* v___x_162_; uint32_t v___x_163_; uint32_t v___x_164_; uint8_t v___x_165_; 
v_head_153_ = lean_ctor_get(v___x_151_, 0);
lean_inc(v_head_153_);
v_tail_154_ = lean_ctor_get(v___x_151_, 1);
lean_inc(v_tail_154_);
lean_dec_ref_known(v___x_151_, 2);
v___x_162_ = lean_unsigned_to_nat(0u);
v___x_163_ = lean_string_utf8_get(v_head_153_, v___x_162_);
v___x_164_ = 65;
v___x_165_ = lean_uint32_dec_le(v___x_164_, v___x_163_);
if (v___x_165_ == 0)
{
lean_object* v___x_166_; 
v___x_166_ = lean_string_utf8_set(v_head_153_, v___x_162_, v___x_163_);
v___y_156_ = v___x_166_;
goto v___jp_155_;
}
else
{
uint32_t v___x_167_; uint8_t v___x_168_; 
v___x_167_ = 90;
v___x_168_ = lean_uint32_dec_le(v___x_163_, v___x_167_);
if (v___x_168_ == 0)
{
lean_object* v___x_169_; 
v___x_169_ = lean_string_utf8_set(v_head_153_, v___x_162_, v___x_163_);
v___y_156_ = v___x_169_;
goto v___jp_155_;
}
else
{
uint32_t v___x_170_; uint32_t v___x_171_; lean_object* v___x_172_; 
v___x_170_ = 32;
v___x_171_ = lean_uint32_add(v___x_163_, v___x_170_);
v___x_172_ = lean_string_utf8_set(v_head_153_, v___x_162_, v___x_171_);
v___y_156_ = v___x_172_;
goto v___jp_155_;
}
}
v___jp_155_:
{
lean_object* v___x_157_; lean_object* v___x_158_; lean_object* v___x_159_; lean_object* v___x_160_; lean_object* v___x_161_; 
v___x_157_ = lean_box(0);
v___x_158_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_camelJoin_spec__0(v_tail_154_, v___x_157_);
v___x_159_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
v___x_160_ = l_List_foldl___at___00Lean_rewriteManualLinks_spec__1(v___x_159_, v___x_158_);
lean_dec(v___x_158_);
v___x_161_ = lean_string_append(v___y_156_, v___x_160_);
lean_dec_ref(v___x_160_);
return v___x_161_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_camelJoin___boxed(lean_object* v_s_173_){
_start:
{
lean_object* v_res_174_; 
v_res_174_ = lp_leanfran_x2dcpp_Leanfran_camelJoin(v_s_173_);
lean_dec_ref(v_s_173_);
return v_res_174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_capitalizeIdent(lean_object* v_s_175_){
_start:
{
lean_object* v_parts_176_; lean_object* v___x_177_; lean_object* v___x_178_; lean_object* v___x_179_; lean_object* v___x_180_; 
v_parts_176_ = lp_leanfran_x2dcpp_Leanfran_camelParts(v_s_175_);
v___x_177_ = lean_box(0);
v___x_178_ = lp_leanfran_x2dcpp_List_mapTR_loop___at___00Leanfran_camelJoin_spec__0(v_parts_176_, v___x_177_);
v___x_179_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
v___x_180_ = l_List_foldl___at___00Lean_rewriteManualLinks_spec__1(v___x_179_, v___x_178_);
lean_dec(v___x_178_);
return v___x_180_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_capitalizeIdent___boxed(lean_object* v_s_181_){
_start:
{
lean_object* v_res_182_; 
v_res_182_ = lp_leanfran_x2dcpp_Leanfran_capitalizeIdent(v_s_181_);
lean_dec_ref(v_s_181_);
return v_res_182_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1(void){
_start:
{
uint32_t v___x_183_; lean_object* v___x_184_; 
v___x_183_ = 65;
v___x_184_ = lean_box_uint32(v___x_183_);
return v___x_184_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg(lean_object* v_cs_185_, lean_object* v_range_186_, lean_object* v_b_187_, lean_object* v_i_188_){
_start:
{
lean_object* v_stop_189_; lean_object* v_step_190_; lean_object* v_a_192_; lean_object* v___y_196_; uint32_t v___y_197_; uint8_t v___x_199_; 
v_stop_189_ = lean_ctor_get(v_range_186_, 1);
v_step_190_ = lean_ctor_get(v_range_186_, 2);
v___x_199_ = lean_nat_dec_lt(v_i_188_, v_stop_189_);
if (v___x_199_ == 0)
{
lean_dec(v_i_188_);
return v_b_187_;
}
else
{
lean_object* v_c_200_; lean_object* v_acc_202_; uint32_t v___x_220_; uint32_t v___x_221_; uint8_t v___x_222_; 
v_c_200_ = lean_array_fget_borrowed(v_cs_185_, v_i_188_);
v___x_220_ = 65;
v___x_221_ = lean_unbox_uint32(v_c_200_);
v___x_222_ = lean_uint32_dec_le(v___x_220_, v___x_221_);
if (v___x_222_ == 0)
{
goto v___jp_217_;
}
else
{
uint32_t v___x_223_; uint32_t v___y_225_; uint32_t v___y_226_; uint32_t v___y_234_; uint32_t v___y_235_; uint32_t v___x_240_; uint8_t v___x_241_; 
v___x_223_ = 90;
v___x_240_ = lean_unbox_uint32(v_c_200_);
v___x_241_ = lean_uint32_dec_le(v___x_240_, v___x_223_);
if (v___x_241_ == 0)
{
goto v___jp_217_;
}
else
{
lean_object* v___x_242_; lean_object* v___x_243_; uint8_t v___x_244_; uint32_t v___y_246_; uint32_t v___y_247_; uint32_t v___y_253_; 
v___x_242_ = lean_unsigned_to_nat(0u);
v___x_243_ = lean_unsigned_to_nat(1u);
v___x_244_ = lean_nat_dec_lt(v___x_242_, v_i_188_);
if (v___x_244_ == 0)
{
uint32_t v___x_260_; 
v___x_260_ = 32;
v___y_253_ = v___x_260_;
goto v___jp_252_;
}
else
{
lean_object* v___x_261_; lean_object* v___x_262_; lean_object* v___x_263_; uint32_t v___x_264_; 
v___x_261_ = lean_nat_sub(v_i_188_, v___x_243_);
v___x_262_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1;
v___x_263_ = lean_array_get_borrowed(v___x_262_, v_cs_185_, v___x_261_);
lean_dec(v___x_261_);
v___x_264_ = lean_unbox_uint32(v___x_263_);
v___y_253_ = v___x_264_;
goto v___jp_252_;
}
v___jp_245_:
{
if (v___x_244_ == 0)
{
v_acc_202_ = v_b_187_;
goto v___jp_201_;
}
else
{
uint32_t v___x_248_; uint8_t v___x_249_; 
v___x_248_ = 97;
v___x_249_ = lean_uint32_dec_le(v___x_248_, v___y_246_);
if (v___x_249_ == 0)
{
v___y_234_ = v___y_246_;
v___y_235_ = v___y_247_;
goto v___jp_233_;
}
else
{
uint32_t v___x_250_; uint8_t v___x_251_; 
v___x_250_ = 122;
v___x_251_ = lean_uint32_dec_le(v___y_246_, v___x_250_);
if (v___x_251_ == 0)
{
v___y_234_ = v___y_246_;
v___y_235_ = v___y_247_;
goto v___jp_233_;
}
else
{
goto v___jp_214_;
}
}
}
}
v___jp_252_:
{
lean_object* v___x_254_; lean_object* v___x_255_; uint8_t v___x_256_; 
v___x_254_ = lean_nat_add(v_i_188_, v___x_243_);
v___x_255_ = lean_array_get_size(v_cs_185_);
v___x_256_ = lean_nat_dec_lt(v___x_254_, v___x_255_);
if (v___x_256_ == 0)
{
uint32_t v___x_257_; 
lean_dec(v___x_254_);
v___x_257_ = 32;
v___y_246_ = v___y_253_;
v___y_247_ = v___x_257_;
goto v___jp_245_;
}
else
{
lean_object* v___x_258_; uint32_t v___x_259_; 
v___x_258_ = lean_array_fget_borrowed(v_cs_185_, v___x_254_);
lean_dec(v___x_254_);
v___x_259_ = lean_unbox_uint32(v___x_258_);
v___y_246_ = v___y_253_;
v___y_247_ = v___x_259_;
goto v___jp_245_;
}
}
}
v___jp_224_:
{
uint8_t v___x_227_; 
v___x_227_ = lean_uint32_dec_le(v___x_220_, v___y_225_);
if (v___x_227_ == 0)
{
v_acc_202_ = v_b_187_;
goto v___jp_201_;
}
else
{
uint8_t v___x_228_; 
v___x_228_ = lean_uint32_dec_le(v___y_225_, v___x_223_);
if (v___x_228_ == 0)
{
v_acc_202_ = v_b_187_;
goto v___jp_201_;
}
else
{
uint32_t v___x_229_; uint8_t v___x_230_; 
v___x_229_ = 97;
v___x_230_ = lean_uint32_dec_le(v___x_229_, v___y_226_);
if (v___x_230_ == 0)
{
v_acc_202_ = v_b_187_;
goto v___jp_201_;
}
else
{
uint32_t v___x_231_; uint8_t v___x_232_; 
v___x_231_ = 122;
v___x_232_ = lean_uint32_dec_le(v___y_226_, v___x_231_);
if (v___x_232_ == 0)
{
v_acc_202_ = v_b_187_;
goto v___jp_201_;
}
else
{
goto v___jp_214_;
}
}
}
}
}
v___jp_233_:
{
uint32_t v___x_236_; uint8_t v___x_237_; 
v___x_236_ = 48;
v___x_237_ = lean_uint32_dec_le(v___x_236_, v___y_234_);
if (v___x_237_ == 0)
{
v___y_225_ = v___y_234_;
v___y_226_ = v___y_235_;
goto v___jp_224_;
}
else
{
uint32_t v___x_238_; uint8_t v___x_239_; 
v___x_238_ = 57;
v___x_239_ = lean_uint32_dec_le(v___y_234_, v___x_238_);
if (v___x_239_ == 0)
{
v___y_225_ = v___y_234_;
v___y_226_ = v___y_235_;
goto v___jp_224_;
}
else
{
goto v___jp_214_;
}
}
}
}
v___jp_201_:
{
uint32_t v___x_203_; uint32_t v___x_204_; uint8_t v___x_205_; 
v___x_203_ = 65;
v___x_204_ = lean_unbox_uint32(v_c_200_);
v___x_205_ = lean_uint32_dec_le(v___x_203_, v___x_204_);
if (v___x_205_ == 0)
{
uint32_t v___x_206_; 
v___x_206_ = lean_unbox_uint32(v_c_200_);
v___y_196_ = v_acc_202_;
v___y_197_ = v___x_206_;
goto v___jp_195_;
}
else
{
uint32_t v___x_207_; uint32_t v___x_208_; uint8_t v___x_209_; 
v___x_207_ = 90;
v___x_208_ = lean_unbox_uint32(v_c_200_);
v___x_209_ = lean_uint32_dec_le(v___x_208_, v___x_207_);
if (v___x_209_ == 0)
{
uint32_t v___x_210_; 
v___x_210_ = lean_unbox_uint32(v_c_200_);
v___y_196_ = v_acc_202_;
v___y_197_ = v___x_210_;
goto v___jp_195_;
}
else
{
uint32_t v___x_211_; uint32_t v___x_212_; uint32_t v___x_213_; 
v___x_211_ = 32;
v___x_212_ = lean_unbox_uint32(v_c_200_);
v___x_213_ = lean_uint32_add(v___x_212_, v___x_211_);
v___y_196_ = v_acc_202_;
v___y_197_ = v___x_213_;
goto v___jp_195_;
}
}
}
v___jp_214_:
{
uint32_t v___x_215_; lean_object* v_acc_216_; 
v___x_215_ = 95;
v_acc_216_ = lean_string_push(v_b_187_, v___x_215_);
v_acc_202_ = v_acc_216_;
goto v___jp_201_;
}
v___jp_217_:
{
uint32_t v___x_218_; lean_object* v_acc_219_; 
v___x_218_ = lean_unbox_uint32(v_c_200_);
v_acc_219_ = lean_string_push(v_b_187_, v___x_218_);
v_a_192_ = v_acc_219_;
goto v___jp_191_;
}
}
v___jp_191_:
{
lean_object* v___x_193_; 
v___x_193_ = lean_nat_add(v_i_188_, v_step_190_);
lean_dec(v_i_188_);
v_b_187_ = v_a_192_;
v_i_188_ = v___x_193_;
goto _start;
}
v___jp_195_:
{
lean_object* v_acc_198_; 
v_acc_198_ = lean_string_push(v___y_196_, v___y_197_);
v_a_192_ = v_acc_198_;
goto v___jp_191_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed(lean_object* v_cs_265_, lean_object* v_range_266_, lean_object* v_b_267_, lean_object* v_i_268_){
_start:
{
lean_object* v_res_269_; 
v_res_269_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg(v_cs_265_, v_range_266_, v_b_267_, v_i_268_);
lean_dec_ref(v_range_266_);
lean_dec_ref(v_cs_265_);
return v_res_269_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_snakeCase(lean_object* v_s_270_){
_start:
{
lean_object* v___x_271_; lean_object* v_cs_272_; lean_object* v_acc_273_; lean_object* v___x_274_; lean_object* v___x_275_; lean_object* v___x_276_; lean_object* v___x_277_; lean_object* v___x_278_; 
v___x_271_ = lean_string_data(v_s_270_);
v_cs_272_ = lean_array_mk(v___x_271_);
v_acc_273_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_componentString___closed__0));
v___x_274_ = lean_unsigned_to_nat(0u);
v___x_275_ = lean_array_get_size(v_cs_272_);
v___x_276_ = lean_unsigned_to_nat(1u);
v___x_277_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_277_, 0, v___x_274_);
lean_ctor_set(v___x_277_, 1, v___x_275_);
lean_ctor_set(v___x_277_, 2, v___x_276_);
v___x_278_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg(v_cs_272_, v___x_277_, v_acc_273_, v___x_274_);
lean_dec_ref_known(v___x_277_, 3);
lean_dec_ref(v_cs_272_);
return v___x_278_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0(lean_object* v_cs_279_, lean_object* v_range_280_, lean_object* v_b_281_, lean_object* v_i_282_, lean_object* v_hs_283_, lean_object* v_hl_284_){
_start:
{
lean_object* v___x_285_; 
v___x_285_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg(v_cs_279_, v_range_280_, v_b_281_, v_i_282_);
return v___x_285_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___boxed(lean_object* v_cs_286_, lean_object* v_range_287_, lean_object* v_b_288_, lean_object* v_i_289_, lean_object* v_hs_290_, lean_object* v_hl_291_){
_start:
{
lean_object* v_res_292_; 
v_res_292_ = lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0(v_cs_286_, v_range_287_, v_b_288_, v_i_289_, v_hs_290_, v_hl_291_);
lean_dec_ref(v_range_287_);
lean_dec_ref(v_cs_286_);
return v_res_292_;
}
}
LEAN_EXPORT uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0(lean_object* v_x_293_, lean_object* v_x_294_){
_start:
{
if (lean_obj_tag(v_x_293_) == 0)
{
if (lean_obj_tag(v_x_294_) == 0)
{
uint8_t v___x_295_; 
v___x_295_ = 1;
return v___x_295_;
}
else
{
uint8_t v___x_296_; 
v___x_296_ = 0;
return v___x_296_;
}
}
else
{
if (lean_obj_tag(v_x_294_) == 0)
{
uint8_t v___x_297_; 
v___x_297_ = 0;
return v___x_297_;
}
else
{
lean_object* v_val_298_; lean_object* v_val_299_; uint8_t v___x_300_; 
v_val_298_ = lean_ctor_get(v_x_293_, 0);
v_val_299_ = lean_ctor_get(v_x_294_, 0);
v___x_300_ = lean_nat_dec_eq(v_val_298_, v_val_299_);
return v___x_300_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0___boxed(lean_object* v_x_301_, lean_object* v_x_302_){
_start:
{
uint8_t v_res_303_; lean_object* v_r_304_; 
v_res_303_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0(v_x_301_, v_x_302_);
lean_dec(v_x_302_);
lean_dec(v_x_301_);
v_r_304_ = lean_box(v_res_303_);
return v_r_304_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1(lean_object* v_own_305_, lean_object* v_a_306_, lean_object* v_a_307_){
_start:
{
if (lean_obj_tag(v_a_306_) == 0)
{
lean_object* v___x_308_; 
v___x_308_ = l_List_reverse___redArg(v_a_307_);
return v___x_308_;
}
else
{
lean_object* v_head_309_; lean_object* v_tail_310_; lean_object* v___x_312_; uint8_t v_isShared_313_; uint8_t v_isSharedCheck_321_; 
v_head_309_ = lean_ctor_get(v_a_306_, 0);
v_tail_310_ = lean_ctor_get(v_a_306_, 1);
v_isSharedCheck_321_ = !lean_is_exclusive(v_a_306_);
if (v_isSharedCheck_321_ == 0)
{
v___x_312_ = v_a_306_;
v_isShared_313_ = v_isSharedCheck_321_;
goto v_resetjp_311_;
}
else
{
lean_inc(v_tail_310_);
lean_inc(v_head_309_);
lean_dec(v_a_306_);
v___x_312_ = lean_box(0);
v_isShared_313_ = v_isSharedCheck_321_;
goto v_resetjp_311_;
}
v_resetjp_311_:
{
lean_object* v___x_314_; uint8_t v___x_315_; 
lean_inc(v_head_309_);
v___x_314_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_314_, 0, v_head_309_);
v___x_315_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_csimpTarget_spec__0(v___x_314_, v_own_305_);
lean_dec_ref_known(v___x_314_, 1);
if (v___x_315_ == 0)
{
lean_object* v___x_317_; 
if (v_isShared_313_ == 0)
{
lean_ctor_set(v___x_312_, 1, v_a_307_);
v___x_317_ = v___x_312_;
goto v_reusejp_316_;
}
else
{
lean_object* v_reuseFailAlloc_319_; 
v_reuseFailAlloc_319_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_319_, 0, v_head_309_);
lean_ctor_set(v_reuseFailAlloc_319_, 1, v_a_307_);
v___x_317_ = v_reuseFailAlloc_319_;
goto v_reusejp_316_;
}
v_reusejp_316_:
{
v_a_306_ = v_tail_310_;
v_a_307_ = v___x_317_;
goto _start;
}
}
else
{
lean_del_object(v___x_312_);
lean_dec(v_head_309_);
v_a_306_ = v_tail_310_;
goto _start;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1___boxed(lean_object* v_own_322_, lean_object* v_a_323_, lean_object* v_a_324_){
_start:
{
lean_object* v_res_325_; 
v_res_325_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1(v_own_322_, v_a_323_, v_a_324_);
lean_dec(v_own_322_);
return v_res_325_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2(lean_object* v_name_329_, lean_object* v_as_330_, size_t v_sz_331_, size_t v_i_332_, lean_object* v_b_333_){
_start:
{
lean_object* v_a_335_; uint8_t v___x_339_; 
v___x_339_ = lean_usize_dec_lt(v_i_332_, v_sz_331_);
if (v___x_339_ == 0)
{
lean_inc_ref(v_b_333_);
return v_b_333_;
}
else
{
lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v_a_342_; 
v___x_340_ = lean_box(0);
v___x_341_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0));
v_a_342_ = lean_array_uget(v_as_330_, v_i_332_);
if (lean_obj_tag(v_a_342_) == 0)
{
lean_object* v_a_343_; lean_object* v___x_345_; uint8_t v_isShared_346_; uint8_t v_isSharedCheck_354_; 
v_a_343_ = lean_ctor_get(v_a_342_, 0);
v_isSharedCheck_354_ = !lean_is_exclusive(v_a_342_);
if (v_isSharedCheck_354_ == 0)
{
v___x_345_ = v_a_342_;
v_isShared_346_ = v_isSharedCheck_354_;
goto v_resetjp_344_;
}
else
{
lean_inc(v_a_343_);
lean_dec(v_a_342_);
v___x_345_ = lean_box(0);
v_isShared_346_ = v_isSharedCheck_354_;
goto v_resetjp_344_;
}
v_resetjp_344_:
{
lean_object* v_fromDeclName_347_; lean_object* v_toDeclName_348_; uint8_t v___x_349_; 
v_fromDeclName_347_ = lean_ctor_get(v_a_343_, 0);
lean_inc(v_fromDeclName_347_);
v_toDeclName_348_ = lean_ctor_get(v_a_343_, 1);
lean_inc(v_toDeclName_348_);
lean_dec(v_a_343_);
v___x_349_ = lean_name_eq(v_fromDeclName_347_, v_name_329_);
lean_dec(v_fromDeclName_347_);
if (v___x_349_ == 0)
{
lean_dec(v_toDeclName_348_);
lean_del_object(v___x_345_);
v_a_335_ = v___x_341_;
goto v___jp_334_;
}
else
{
lean_object* v___x_351_; 
if (v_isShared_346_ == 0)
{
lean_ctor_set_tag(v___x_345_, 1);
lean_ctor_set(v___x_345_, 0, v_toDeclName_348_);
v___x_351_ = v___x_345_;
goto v_reusejp_350_;
}
else
{
lean_object* v_reuseFailAlloc_353_; 
v_reuseFailAlloc_353_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_353_, 0, v_toDeclName_348_);
v___x_351_ = v_reuseFailAlloc_353_;
goto v_reusejp_350_;
}
v_reusejp_350_:
{
lean_object* v___x_352_; 
v___x_352_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_352_, 0, v___x_351_);
lean_ctor_set(v___x_352_, 1, v___x_340_);
return v___x_352_;
}
}
}
}
else
{
lean_object* v_a_355_; lean_object* v___x_357_; uint8_t v_isShared_358_; uint8_t v_isSharedCheck_366_; 
v_a_355_ = lean_ctor_get(v_a_342_, 1);
v_isSharedCheck_366_ = !lean_is_exclusive(v_a_342_);
if (v_isSharedCheck_366_ == 0)
{
lean_object* v_unused_367_; 
v_unused_367_ = lean_ctor_get(v_a_342_, 0);
lean_dec(v_unused_367_);
v___x_357_ = v_a_342_;
v_isShared_358_ = v_isSharedCheck_366_;
goto v_resetjp_356_;
}
else
{
lean_inc(v_a_355_);
lean_dec(v_a_342_);
v___x_357_ = lean_box(0);
v_isShared_358_ = v_isSharedCheck_366_;
goto v_resetjp_356_;
}
v_resetjp_356_:
{
lean_object* v_fromDeclName_359_; lean_object* v_toDeclName_360_; uint8_t v___x_361_; 
v_fromDeclName_359_ = lean_ctor_get(v_a_355_, 0);
lean_inc(v_fromDeclName_359_);
v_toDeclName_360_ = lean_ctor_get(v_a_355_, 1);
lean_inc(v_toDeclName_360_);
lean_dec(v_a_355_);
v___x_361_ = lean_name_eq(v_fromDeclName_359_, v_name_329_);
lean_dec(v_fromDeclName_359_);
if (v___x_361_ == 0)
{
lean_dec(v_toDeclName_360_);
lean_del_object(v___x_357_);
v_a_335_ = v___x_341_;
goto v___jp_334_;
}
else
{
lean_object* v___x_362_; lean_object* v___x_364_; 
v___x_362_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_362_, 0, v_toDeclName_360_);
if (v_isShared_358_ == 0)
{
lean_ctor_set_tag(v___x_357_, 0);
lean_ctor_set(v___x_357_, 1, v___x_340_);
lean_ctor_set(v___x_357_, 0, v___x_362_);
v___x_364_ = v___x_357_;
goto v_reusejp_363_;
}
else
{
lean_object* v_reuseFailAlloc_365_; 
v_reuseFailAlloc_365_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_365_, 0, v___x_362_);
lean_ctor_set(v_reuseFailAlloc_365_, 1, v___x_340_);
v___x_364_ = v_reuseFailAlloc_365_;
goto v_reusejp_363_;
}
v_reusejp_363_:
{
return v___x_364_;
}
}
}
}
}
v___jp_334_:
{
size_t v___x_336_; size_t v___x_337_; 
v___x_336_ = ((size_t)1ULL);
v___x_337_ = lean_usize_add(v_i_332_, v___x_336_);
v_i_332_ = v___x_337_;
v_b_333_ = v_a_335_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___boxed(lean_object* v_name_368_, lean_object* v_as_369_, lean_object* v_sz_370_, lean_object* v_i_371_, lean_object* v_b_372_){
_start:
{
size_t v_sz_boxed_373_; size_t v_i_boxed_374_; lean_object* v_res_375_; 
v_sz_boxed_373_ = lean_unbox_usize(v_sz_370_);
lean_dec(v_sz_370_);
v_i_boxed_374_ = lean_unbox_usize(v_i_371_);
lean_dec(v_i_371_);
v_res_375_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2(v_name_368_, v_as_369_, v_sz_boxed_373_, v_i_boxed_374_, v_b_372_);
lean_dec_ref(v_b_372_);
lean_dec_ref(v_as_369_);
lean_dec(v_name_368_);
return v_res_375_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0(void){
_start:
{
lean_object* v___x_376_; 
v___x_376_ = l_Lean_ScopedEnvExtension_instInhabitedStateStack_default___redArg();
return v___x_376_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg(lean_object* v_env_377_, lean_object* v_name_378_, lean_object* v_as_x27_379_, lean_object* v_b_380_){
_start:
{
if (lean_obj_tag(v_as_x27_379_) == 0)
{
lean_inc_ref(v_b_380_);
return v_b_380_;
}
else
{
lean_object* v_head_381_; lean_object* v_tail_382_; lean_object* v___x_383_; lean_object* v_ext_384_; lean_object* v___x_385_; lean_object* v___x_386_; lean_object* v___x_387_; uint8_t v___x_388_; lean_object* v___x_389_; size_t v_sz_390_; size_t v___x_391_; lean_object* v___x_392_; lean_object* v_fst_393_; lean_object* v___x_395_; uint8_t v_isShared_396_; uint8_t v_isSharedCheck_401_; 
v_head_381_ = lean_ctor_get(v_as_x27_379_, 0);
v_tail_382_ = lean_ctor_get(v_as_x27_379_, 1);
v___x_383_ = l_Lean_Compiler_CSimp_ext;
v_ext_384_ = lean_ctor_get(v___x_383_, 1);
v___x_385_ = lean_obj_once(&lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0, &lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0_once, _init_lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___closed__0);
v___x_386_ = lean_box(0);
v___x_387_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0));
v___x_388_ = 0;
v___x_389_ = l_Lean_PersistentEnvExtension_getModuleEntries___redArg(v___x_385_, v_ext_384_, v_env_377_, v_head_381_, v___x_388_);
v_sz_390_ = lean_array_size(v___x_389_);
v___x_391_ = ((size_t)0ULL);
v___x_392_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2(v_name_378_, v___x_389_, v_sz_390_, v___x_391_, v___x_387_);
lean_dec_ref(v___x_389_);
v_fst_393_ = lean_ctor_get(v___x_392_, 0);
v_isSharedCheck_401_ = !lean_is_exclusive(v___x_392_);
if (v_isSharedCheck_401_ == 0)
{
lean_object* v_unused_402_; 
v_unused_402_ = lean_ctor_get(v___x_392_, 1);
lean_dec(v_unused_402_);
v___x_395_ = v___x_392_;
v_isShared_396_ = v_isSharedCheck_401_;
goto v_resetjp_394_;
}
else
{
lean_inc(v_fst_393_);
lean_dec(v___x_392_);
v___x_395_ = lean_box(0);
v_isShared_396_ = v_isSharedCheck_401_;
goto v_resetjp_394_;
}
v_resetjp_394_:
{
if (lean_obj_tag(v_fst_393_) == 0)
{
lean_del_object(v___x_395_);
v_as_x27_379_ = v_tail_382_;
v_b_380_ = v___x_387_;
goto _start;
}
else
{
lean_object* v___x_399_; 
if (v_isShared_396_ == 0)
{
lean_ctor_set(v___x_395_, 1, v___x_386_);
v___x_399_ = v___x_395_;
goto v_reusejp_398_;
}
else
{
lean_object* v_reuseFailAlloc_400_; 
v_reuseFailAlloc_400_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_400_, 0, v_fst_393_);
lean_ctor_set(v_reuseFailAlloc_400_, 1, v___x_386_);
v___x_399_ = v_reuseFailAlloc_400_;
goto v_reusejp_398_;
}
v_reusejp_398_:
{
return v___x_399_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg___boxed(lean_object* v_env_403_, lean_object* v_name_404_, lean_object* v_as_x27_405_, lean_object* v_b_406_){
_start:
{
lean_object* v_res_407_; 
v_res_407_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg(v_env_403_, v_name_404_, v_as_x27_405_, v_b_406_);
lean_dec_ref(v_b_406_);
lean_dec(v_as_x27_405_);
lean_dec(v_name_404_);
lean_dec_ref(v_env_403_);
return v_res_407_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_csimpTarget(lean_object* v_env_408_, lean_object* v_name_409_){
_start:
{
lean_object* v_own_410_; lean_object* v___y_412_; 
v_own_410_ = l_Lean_Environment_getModuleIdxFor_x3f(v_env_408_, v_name_409_);
if (lean_obj_tag(v_own_410_) == 0)
{
lean_object* v___x_424_; 
v___x_424_ = lean_box(0);
v___y_412_ = v___x_424_;
goto v___jp_411_;
}
else
{
lean_object* v_val_425_; lean_object* v___x_426_; lean_object* v___x_427_; 
v_val_425_ = lean_ctor_get(v_own_410_, 0);
lean_inc(v_val_425_);
v___x_426_ = lean_box(0);
v___x_427_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_427_, 0, v_val_425_);
lean_ctor_set(v___x_427_, 1, v___x_426_);
v___y_412_ = v___x_427_;
goto v___jp_411_;
}
v___jp_411_:
{
lean_object* v___x_413_; lean_object* v___x_414_; lean_object* v___x_415_; lean_object* v___x_416_; lean_object* v___x_417_; lean_object* v___x_418_; lean_object* v_idxs_419_; lean_object* v___x_420_; lean_object* v___x_421_; lean_object* v_fst_422_; 
v___x_413_ = l_Lean_Environment_header(v_env_408_);
v___x_414_ = l_Lean_EnvironmentHeader_moduleNames(v___x_413_);
v___x_415_ = lean_array_get_size(v___x_414_);
lean_dec_ref(v___x_414_);
v___x_416_ = l_List_range(v___x_415_);
v___x_417_ = lean_box(0);
v___x_418_ = lp_leanfran_x2dcpp_List_filterTR_loop___at___00Leanfran_csimpTarget_spec__1(v_own_410_, v___x_416_, v___x_417_);
lean_dec(v_own_410_);
v_idxs_419_ = l_List_appendTR___redArg(v___y_412_, v___x_418_);
v___x_420_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_csimpTarget_spec__2___closed__0));
v___x_421_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg(v_env_408_, v_name_409_, v_idxs_419_, v___x_420_);
lean_dec(v_idxs_419_);
v_fst_422_ = lean_ctor_get(v___x_421_, 0);
lean_inc(v_fst_422_);
lean_dec_ref(v___x_421_);
if (lean_obj_tag(v_fst_422_) == 0)
{
lean_inc(v_name_409_);
return v_name_409_;
}
else
{
lean_object* v_val_423_; 
v_val_423_ = lean_ctor_get(v_fst_422_, 0);
lean_inc(v_val_423_);
lean_dec_ref_known(v_fst_422_, 1);
return v_val_423_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_csimpTarget___boxed(lean_object* v_env_428_, lean_object* v_name_429_){
_start:
{
lean_object* v_res_430_; 
v_res_430_ = lp_leanfran_x2dcpp_Leanfran_csimpTarget(v_env_428_, v_name_429_);
lean_dec(v_name_429_);
lean_dec_ref(v_env_428_);
return v_res_430_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3(lean_object* v_env_431_, lean_object* v_name_432_, lean_object* v_as_433_, lean_object* v_as_x27_434_, lean_object* v_b_435_, lean_object* v_a_436_){
_start:
{
lean_object* v___x_437_; 
v___x_437_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___redArg(v_env_431_, v_name_432_, v_as_x27_434_, v_b_435_);
return v___x_437_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3___boxed(lean_object* v_env_438_, lean_object* v_name_439_, lean_object* v_as_440_, lean_object* v_as_x27_441_, lean_object* v_b_442_, lean_object* v_a_443_){
_start:
{
lean_object* v_res_444_; 
v_res_444_ = lp_leanfran_x2dcpp_List_forIn_x27_loop___at___00Leanfran_csimpTarget_spec__3(v_env_438_, v_name_439_, v_as_440_, v_as_x27_441_, v_b_442_, v_a_443_);
lean_dec_ref(v_b_442_);
lean_dec(v_as_x27_441_);
lean_dec(v_as_440_);
lean_dec(v_name_439_);
lean_dec_ref(v_env_438_);
return v_res_444_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Lean_Compiler_CSimpAttr(uint8_t builtin);
lean_object* initialize_Lean_Environment(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Names(uint8_t builtin) {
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
res = initialize_Lean_Compiler_CSimpAttr(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Lean_Environment(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1 = _init_lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp___private_Init_Data_Range_Basic_0__Std_Legacy_Range_forIn_x27_loop___at___00Leanfran_snakeCase_spec__0___redArg___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
