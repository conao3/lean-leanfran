// Lean compiler output
// Module: Leanfran.Embed.All
// Imports: public import Init public meta import Init public import Leanfran.Embed.Cli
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
lean_object* l_mkPanicMessageWithDecl(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_lt(size_t, size_t);
uint8_t lean_uint32_dec_le(uint32_t, uint32_t);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* lean_array_to_list(lean_object*);
extern lean_object* l_ByteArray_empty;
lean_object* lean_st_mk_ref(lean_object*);
lean_object* l_IO_FS_Stream_ofBuffer(lean_object*);
lean_object* lean_get_set_stdout(lean_object*);
lean_object* lean_st_ref_get(lean_object*);
uint8_t lean_string_validate_utf8(lean_object*);
lean_object* l_panic___at___00IO_FS_withIsolatedStreams___at___00__private_Lean_Meta_Basic_0__Lean_Meta_realizeValue_realizeAndReport_spec__2_spec__5(lean_object*);
lean_object* lean_string_from_utf8_unchecked(lean_object*);
lean_object* l_Lean_Json_parse(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(lean_object*, lean_object*);
lean_object* l_Array_append___redArg(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(lean_object*, lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Config_load(lean_object*, lean_object*);
size_t lean_array_size(lean_object*);
lean_object* l_Lean_Json_mkObj(lean_object*);
lean_object* l_Lean_Json_compress(lean_object*);
lean_object* lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(lean_object*, lean_object*);
uint8_t lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(lean_object*, lean_object*);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(uint32_t, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "Init.Data.String.Basic"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 17, .m_capacity = 17, .m_length = 16, .m_data = "String.fromUTF8!"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "invalid UTF-8 string"};
static const lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__3_value;
static lean_once_cell_t lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___boxed(lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0(uint8_t, lean_object*, lean_object*, lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "--dir"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "."};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 14, .m_capacity = 14, .m_length = 13, .m_data = "leanfran.toml"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--verbose"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__4 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__4_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = "--require"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__5 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__5_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 9, .m_capacity = 9, .m_length = 8, .m_data = "--output"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__6 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__6_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__7_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 5, .m_capacity = 5, .m_length = 4, .m_data = "json"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__7 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__7_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__8_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__7_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__8 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__8_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__9_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 33, .m_capacity = 33, .m_length = 32, .m_data = " has no [embed.<language>] table"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__9 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__9_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__10_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__10 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__10_value;
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__11_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__11 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__11_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__12_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 21, .m_capacity = 21, .m_length = 20, .m_data = "no leanfran.toml in "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__12 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__12_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__13_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 25, .m_capacity = 25, .m_length = 24, .m_data = " or a directory above it"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__13 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__13_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_All_commands___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 54, .m_capacity = 54, .m_length = 53, .m_data = ", for every [embed.<language>] table of leanfran.toml"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_commands___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_All_commands___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_commands(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0(lean_object* v_val_1_, lean_object* v___x_2_, lean_object* v_x_3_){
_start:
{
lean_object* v___x_5_; lean_object* v___x_6_; 
v___x_5_ = lean_get_set_stdout(v_val_1_);
lean_dec_ref(v___x_5_);
v___x_6_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_6_, 0, v___x_2_);
return v___x_6_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0___boxed(lean_object* v_val_7_, lean_object* v___x_8_, lean_object* v_x_9_, lean_object* v___y_10_){
_start:
{
lean_object* v_res_11_; 
v_res_11_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0(v_val_7_, v___x_8_, v_x_9_);
lean_dec(v_x_9_);
return v_res_11_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg(lean_object* v_h_12_, lean_object* v_x_13_){
_start:
{
lean_object* v___x_15_; lean_object* v___x_16_; lean_object* v_r_17_; 
v___x_15_ = lean_get_set_stdout(v_h_12_);
v___x_16_ = lean_box(0);
v_r_17_ = lean_apply_1(v_x_13_, lean_box(0));
if (lean_obj_tag(v_r_17_) == 0)
{
lean_object* v_a_18_; lean_object* v___x_20_; uint8_t v_isShared_21_; uint8_t v_isSharedCheck_34_; 
v_a_18_ = lean_ctor_get(v_r_17_, 0);
v_isSharedCheck_34_ = !lean_is_exclusive(v_r_17_);
if (v_isSharedCheck_34_ == 0)
{
v___x_20_ = v_r_17_;
v_isShared_21_ = v_isSharedCheck_34_;
goto v_resetjp_19_;
}
else
{
lean_inc(v_a_18_);
lean_dec(v_r_17_);
v___x_20_ = lean_box(0);
v_isShared_21_ = v_isSharedCheck_34_;
goto v_resetjp_19_;
}
v_resetjp_19_:
{
lean_object* v___x_23_; 
lean_inc(v_a_18_);
if (v_isShared_21_ == 0)
{
lean_ctor_set_tag(v___x_20_, 1);
v___x_23_ = v___x_20_;
goto v_reusejp_22_;
}
else
{
lean_object* v_reuseFailAlloc_33_; 
v_reuseFailAlloc_33_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_33_, 0, v_a_18_);
v___x_23_ = v_reuseFailAlloc_33_;
goto v_reusejp_22_;
}
v_reusejp_22_:
{
lean_object* v___x_24_; lean_object* v___x_26_; uint8_t v_isShared_27_; uint8_t v_isSharedCheck_31_; 
v___x_24_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0(v___x_15_, v___x_16_, v___x_23_);
lean_dec_ref(v___x_23_);
v_isSharedCheck_31_ = !lean_is_exclusive(v___x_24_);
if (v_isSharedCheck_31_ == 0)
{
lean_object* v_unused_32_; 
v_unused_32_ = lean_ctor_get(v___x_24_, 0);
lean_dec(v_unused_32_);
v___x_26_ = v___x_24_;
v_isShared_27_ = v_isSharedCheck_31_;
goto v_resetjp_25_;
}
else
{
lean_dec(v___x_24_);
v___x_26_ = lean_box(0);
v_isShared_27_ = v_isSharedCheck_31_;
goto v_resetjp_25_;
}
v_resetjp_25_:
{
lean_object* v___x_29_; 
if (v_isShared_27_ == 0)
{
lean_ctor_set(v___x_26_, 0, v_a_18_);
v___x_29_ = v___x_26_;
goto v_reusejp_28_;
}
else
{
lean_object* v_reuseFailAlloc_30_; 
v_reuseFailAlloc_30_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_30_, 0, v_a_18_);
v___x_29_ = v_reuseFailAlloc_30_;
goto v_reusejp_28_;
}
v_reusejp_28_:
{
return v___x_29_;
}
}
}
}
}
else
{
lean_object* v_a_35_; lean_object* v___x_36_; lean_object* v___x_37_; lean_object* v___x_39_; uint8_t v_isShared_40_; uint8_t v_isSharedCheck_44_; 
v_a_35_ = lean_ctor_get(v_r_17_, 0);
lean_inc(v_a_35_);
lean_dec_ref_known(v_r_17_, 1);
v___x_36_ = lean_box(0);
v___x_37_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___lam__0(v___x_15_, v___x_16_, v___x_36_);
v_isSharedCheck_44_ = !lean_is_exclusive(v___x_37_);
if (v_isSharedCheck_44_ == 0)
{
lean_object* v_unused_45_; 
v_unused_45_ = lean_ctor_get(v___x_37_, 0);
lean_dec(v_unused_45_);
v___x_39_ = v___x_37_;
v_isShared_40_ = v_isSharedCheck_44_;
goto v_resetjp_38_;
}
else
{
lean_dec(v___x_37_);
v___x_39_ = lean_box(0);
v_isShared_40_ = v_isSharedCheck_44_;
goto v_resetjp_38_;
}
v_resetjp_38_:
{
lean_object* v___x_42_; 
if (v_isShared_40_ == 0)
{
lean_ctor_set_tag(v___x_39_, 1);
lean_ctor_set(v___x_39_, 0, v_a_35_);
v___x_42_ = v___x_39_;
goto v_reusejp_41_;
}
else
{
lean_object* v_reuseFailAlloc_43_; 
v_reuseFailAlloc_43_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_43_, 0, v_a_35_);
v___x_42_ = v_reuseFailAlloc_43_;
goto v_reusejp_41_;
}
v_reusejp_41_:
{
return v___x_42_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg___boxed(lean_object* v_h_46_, lean_object* v_x_47_, lean_object* v___y_48_){
_start:
{
lean_object* v_res_49_; 
v_res_49_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg(v_h_46_, v_x_47_);
return v_res_49_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0(lean_object* v_00_u03b1_50_, lean_object* v_h_51_, lean_object* v_x_52_){
_start:
{
lean_object* v___x_54_; 
v___x_54_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg(v_h_51_, v_x_52_);
return v___x_54_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___boxed(lean_object* v_00_u03b1_55_, lean_object* v_h_56_, lean_object* v_x_57_, lean_object* v___y_58_){
_start:
{
lean_object* v_res_59_; 
v_res_59_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0(v_00_u03b1_55_, v_h_56_, v_x_57_);
return v_res_59_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0(void){
_start:
{
lean_object* v___x_60_; lean_object* v___x_61_; lean_object* v___x_62_; 
v___x_60_ = lean_unsigned_to_nat(0u);
v___x_61_ = l_ByteArray_empty;
v___x_62_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_62_, 0, v___x_61_);
lean_ctor_set(v___x_62_, 1, v___x_60_);
return v___x_62_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4(void){
_start:
{
lean_object* v___x_66_; lean_object* v___x_67_; lean_object* v___x_68_; lean_object* v___x_69_; lean_object* v___x_70_; lean_object* v___x_71_; 
v___x_66_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__3));
v___x_67_ = lean_unsigned_to_nat(46u);
v___x_68_ = lean_unsigned_to_nat(193u);
v___x_69_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__2));
v___x_70_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__1));
v___x_71_ = l_mkPanicMessageWithDecl(v___x_70_, v___x_69_, v___x_68_, v___x_67_, v___x_66_);
return v___x_71_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured(lean_object* v_action_72_){
_start:
{
lean_object* v___x_74_; lean_object* v___x_75_; lean_object* v___x_76_; lean_object* v___x_77_; 
v___x_74_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0, &lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__0);
v___x_75_ = lean_st_mk_ref(v___x_74_);
lean_inc(v___x_75_);
v___x_76_ = l_IO_FS_Stream_ofBuffer(v___x_75_);
v___x_77_ = lp_leanfran_x2dcpp_IO_withStdout___at___00__private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured_spec__0___redArg(v___x_76_, v_action_72_);
if (lean_obj_tag(v___x_77_) == 0)
{
lean_object* v_a_78_; lean_object* v___x_80_; uint8_t v_isShared_81_; uint8_t v_isSharedCheck_94_; 
v_a_78_ = lean_ctor_get(v___x_77_, 0);
v_isSharedCheck_94_ = !lean_is_exclusive(v___x_77_);
if (v_isSharedCheck_94_ == 0)
{
v___x_80_ = v___x_77_;
v_isShared_81_ = v_isSharedCheck_94_;
goto v_resetjp_79_;
}
else
{
lean_inc(v_a_78_);
lean_dec(v___x_77_);
v___x_80_ = lean_box(0);
v_isShared_81_ = v_isSharedCheck_94_;
goto v_resetjp_79_;
}
v_resetjp_79_:
{
lean_object* v___x_82_; lean_object* v___y_84_; lean_object* v_data_89_; uint8_t v___x_90_; 
v___x_82_ = lean_st_ref_get(v___x_75_);
lean_dec(v___x_75_);
v_data_89_ = lean_ctor_get(v___x_82_, 0);
lean_inc_ref(v_data_89_);
lean_dec(v___x_82_);
v___x_90_ = lean_string_validate_utf8(v_data_89_);
if (v___x_90_ == 0)
{
lean_object* v___x_91_; lean_object* v___x_92_; 
lean_dec_ref(v_data_89_);
v___x_91_ = lean_obj_once(&lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4, &lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4_once, _init_lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___closed__4);
v___x_92_ = l_panic___at___00IO_FS_withIsolatedStreams___at___00__private_Lean_Meta_Basic_0__Lean_Meta_realizeValue_realizeAndReport_spec__2_spec__5(v___x_91_);
v___y_84_ = v___x_92_;
goto v___jp_83_;
}
else
{
lean_object* v___x_93_; 
v___x_93_ = lean_string_from_utf8_unchecked(v_data_89_);
v___y_84_ = v___x_93_;
goto v___jp_83_;
}
v___jp_83_:
{
lean_object* v___x_85_; lean_object* v___x_87_; 
v___x_85_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_85_, 0, v_a_78_);
lean_ctor_set(v___x_85_, 1, v___y_84_);
if (v_isShared_81_ == 0)
{
lean_ctor_set(v___x_80_, 0, v___x_85_);
v___x_87_ = v___x_80_;
goto v_reusejp_86_;
}
else
{
lean_object* v_reuseFailAlloc_88_; 
v_reuseFailAlloc_88_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_88_, 0, v___x_85_);
v___x_87_ = v_reuseFailAlloc_88_;
goto v_reusejp_86_;
}
v_reusejp_86_:
{
return v___x_87_;
}
}
}
}
else
{
lean_object* v_a_95_; lean_object* v___x_97_; uint8_t v_isShared_98_; uint8_t v_isSharedCheck_102_; 
lean_dec(v___x_75_);
v_a_95_ = lean_ctor_get(v___x_77_, 0);
v_isSharedCheck_102_ = !lean_is_exclusive(v___x_77_);
if (v_isSharedCheck_102_ == 0)
{
v___x_97_ = v___x_77_;
v_isShared_98_ = v_isSharedCheck_102_;
goto v_resetjp_96_;
}
else
{
lean_inc(v_a_95_);
lean_dec(v___x_77_);
v___x_97_ = lean_box(0);
v_isShared_98_ = v_isSharedCheck_102_;
goto v_resetjp_96_;
}
v_resetjp_96_:
{
lean_object* v___x_100_; 
if (v_isShared_98_ == 0)
{
v___x_100_ = v___x_97_;
goto v_reusejp_99_;
}
else
{
lean_object* v_reuseFailAlloc_101_; 
v_reuseFailAlloc_101_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_101_, 0, v_a_95_);
v___x_100_ = v_reuseFailAlloc_101_;
goto v_reusejp_99_;
}
v_reusejp_99_:
{
return v___x_100_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured___boxed(lean_object* v_action_103_, lean_object* v_a_104_){
_start:
{
lean_object* v_res_105_; 
v_res_105_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured(v_action_103_);
return v_res_105_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(lean_object* v_parsed_108_, lean_object* v_name_109_){
_start:
{
uint8_t v___x_110_; 
v___x_110_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_flag(v_parsed_108_, v_name_109_);
if (v___x_110_ == 0)
{
lean_object* v___x_111_; 
lean_dec_ref(v_name_109_);
v___x_111_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___closed__0));
return v___x_111_;
}
else
{
lean_object* v___x_112_; lean_object* v___x_113_; lean_object* v___x_114_; lean_object* v___x_115_; lean_object* v___x_116_; 
v___x_112_ = lean_unsigned_to_nat(1u);
v___x_113_ = lean_mk_empty_array_with_capacity(v___x_112_);
lean_inc_ref(v_name_109_);
v___x_114_ = lean_array_push(v___x_113_, v_name_109_);
v___x_115_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_many(v_parsed_108_, v_name_109_);
lean_dec_ref(v_name_109_);
v___x_116_ = l_Array_append___redArg(v___x_114_, v___x_115_);
lean_dec_ref(v___x_115_);
return v___x_116_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___boxed(lean_object* v_parsed_117_, lean_object* v_name_118_){
_start:
{
lean_object* v_res_119_; 
v_res_119_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(v_parsed_117_, v_name_118_);
lean_dec_ref(v_parsed_117_);
return v_res_119_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0(uint8_t v___x_120_, lean_object* v___x_121_, lean_object* v_command_122_, lean_object* v_run_123_, lean_object* v_as_124_, size_t v_sz_125_, size_t v_i_126_, lean_object* v_b_127_){
_start:
{
lean_object* v___y_130_; uint32_t v___y_131_; uint8_t v___x_137_; 
v___x_137_ = lean_usize_dec_lt(v_i_126_, v_sz_125_);
if (v___x_137_ == 0)
{
lean_object* v___x_138_; 
lean_dec_ref(v_run_123_);
lean_dec_ref(v_command_122_);
lean_dec_ref(v___x_121_);
v___x_138_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_138_, 0, v_b_127_);
return v___x_138_;
}
else
{
lean_object* v_fst_139_; lean_object* v_snd_140_; uint32_t v_status_142_; lean_object* v_rows_143_; lean_object* v_a_147_; 
v_fst_139_ = lean_ctor_get(v_b_127_, 0);
lean_inc(v_fst_139_);
v_snd_140_ = lean_ctor_get(v_b_127_, 1);
lean_inc(v_snd_140_);
lean_dec_ref(v_b_127_);
v_a_147_ = lean_array_uget(v_as_124_, v_i_126_);
if (v___x_120_ == 0)
{
lean_object* v_lang_148_; lean_object* v___x_150_; uint8_t v_isShared_151_; uint8_t v_isSharedCheck_167_; 
v_lang_148_ = lean_ctor_get(v_a_147_, 0);
v_isSharedCheck_167_ = !lean_is_exclusive(v_a_147_);
if (v_isSharedCheck_167_ == 0)
{
lean_object* v_unused_168_; 
v_unused_168_ = lean_ctor_get(v_a_147_, 1);
lean_dec(v_unused_168_);
v___x_150_ = v_a_147_;
v_isShared_151_ = v_isSharedCheck_167_;
goto v_resetjp_149_;
}
else
{
lean_inc(v_lang_148_);
lean_dec(v_a_147_);
v___x_150_ = lean_box(0);
v_isShared_151_ = v_isSharedCheck_167_;
goto v_resetjp_149_;
}
v_resetjp_149_:
{
lean_object* v___x_152_; lean_object* v___x_154_; 
lean_inc_ref(v___x_121_);
v___x_152_ = lean_array_to_list(v___x_121_);
lean_inc_ref(v_command_122_);
if (v_isShared_151_ == 0)
{
lean_ctor_set_tag(v___x_150_, 1);
lean_ctor_set(v___x_150_, 1, v___x_152_);
lean_ctor_set(v___x_150_, 0, v_command_122_);
v___x_154_ = v___x_150_;
goto v_reusejp_153_;
}
else
{
lean_object* v_reuseFailAlloc_166_; 
v_reuseFailAlloc_166_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_166_, 0, v_command_122_);
lean_ctor_set(v_reuseFailAlloc_166_, 1, v___x_152_);
v___x_154_ = v_reuseFailAlloc_166_;
goto v_reusejp_153_;
}
v_reusejp_153_:
{
lean_object* v___x_155_; 
lean_inc_ref(v_run_123_);
v___x_155_ = lean_apply_3(v_run_123_, v_lang_148_, v___x_154_, lean_box(0));
if (lean_obj_tag(v___x_155_) == 0)
{
lean_object* v_a_156_; uint32_t v___x_157_; 
v_a_156_ = lean_ctor_get(v___x_155_, 0);
lean_inc(v_a_156_);
lean_dec_ref_known(v___x_155_, 1);
v___x_157_ = lean_unbox_uint32(v_a_156_);
lean_dec(v_a_156_);
v_status_142_ = v___x_157_;
v_rows_143_ = v_snd_140_;
goto v___jp_141_;
}
else
{
lean_object* v_a_158_; lean_object* v___x_160_; uint8_t v_isShared_161_; uint8_t v_isSharedCheck_165_; 
lean_dec(v_snd_140_);
lean_dec(v_fst_139_);
lean_dec_ref(v_run_123_);
lean_dec_ref(v_command_122_);
lean_dec_ref(v___x_121_);
v_a_158_ = lean_ctor_get(v___x_155_, 0);
v_isSharedCheck_165_ = !lean_is_exclusive(v___x_155_);
if (v_isSharedCheck_165_ == 0)
{
v___x_160_ = v___x_155_;
v_isShared_161_ = v_isSharedCheck_165_;
goto v_resetjp_159_;
}
else
{
lean_inc(v_a_158_);
lean_dec(v___x_155_);
v___x_160_ = lean_box(0);
v_isShared_161_ = v_isSharedCheck_165_;
goto v_resetjp_159_;
}
v_resetjp_159_:
{
lean_object* v___x_163_; 
if (v_isShared_161_ == 0)
{
v___x_163_ = v___x_160_;
goto v_reusejp_162_;
}
else
{
lean_object* v_reuseFailAlloc_164_; 
v_reuseFailAlloc_164_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_164_, 0, v_a_158_);
v___x_163_ = v_reuseFailAlloc_164_;
goto v_reusejp_162_;
}
v_reusejp_162_:
{
return v___x_163_;
}
}
}
}
}
}
else
{
lean_object* v_lang_169_; lean_object* v___x_171_; uint8_t v_isShared_172_; uint8_t v_isSharedCheck_202_; 
v_lang_169_ = lean_ctor_get(v_a_147_, 0);
v_isSharedCheck_202_ = !lean_is_exclusive(v_a_147_);
if (v_isSharedCheck_202_ == 0)
{
lean_object* v_unused_203_; 
v_unused_203_ = lean_ctor_get(v_a_147_, 1);
lean_dec(v_unused_203_);
v___x_171_ = v_a_147_;
v_isShared_172_ = v_isSharedCheck_202_;
goto v_resetjp_170_;
}
else
{
lean_inc(v_lang_169_);
lean_dec(v_a_147_);
v___x_171_ = lean_box(0);
v_isShared_172_ = v_isSharedCheck_202_;
goto v_resetjp_170_;
}
v_resetjp_170_:
{
lean_object* v___x_173_; lean_object* v___x_175_; 
lean_inc_ref(v___x_121_);
v___x_173_ = lean_array_to_list(v___x_121_);
lean_inc_ref(v_command_122_);
if (v_isShared_172_ == 0)
{
lean_ctor_set_tag(v___x_171_, 1);
lean_ctor_set(v___x_171_, 1, v___x_173_);
lean_ctor_set(v___x_171_, 0, v_command_122_);
v___x_175_ = v___x_171_;
goto v_reusejp_174_;
}
else
{
lean_object* v_reuseFailAlloc_201_; 
v_reuseFailAlloc_201_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_201_, 0, v_command_122_);
lean_ctor_set(v_reuseFailAlloc_201_, 1, v___x_173_);
v___x_175_ = v_reuseFailAlloc_201_;
goto v_reusejp_174_;
}
v_reusejp_174_:
{
lean_object* v___x_176_; lean_object* v___x_177_; 
lean_inc_ref(v_run_123_);
lean_inc_ref(v_lang_169_);
v___x_176_ = lean_apply_2(v_run_123_, v_lang_169_, v___x_175_);
v___x_177_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_All_0__Leanfran_Embed_All_captured(v___x_176_);
if (lean_obj_tag(v___x_177_) == 0)
{
lean_object* v_a_178_; lean_object* v_fst_179_; lean_object* v_snd_180_; lean_object* v___x_182_; uint8_t v_isShared_183_; uint8_t v_isSharedCheck_192_; 
v_a_178_ = lean_ctor_get(v___x_177_, 0);
lean_inc(v_a_178_);
lean_dec_ref_known(v___x_177_, 1);
v_fst_179_ = lean_ctor_get(v_a_178_, 0);
v_snd_180_ = lean_ctor_get(v_a_178_, 1);
v_isSharedCheck_192_ = !lean_is_exclusive(v_a_178_);
if (v_isSharedCheck_192_ == 0)
{
v___x_182_ = v_a_178_;
v_isShared_183_ = v_isSharedCheck_192_;
goto v_resetjp_181_;
}
else
{
lean_inc(v_snd_180_);
lean_inc(v_fst_179_);
lean_dec(v_a_178_);
v___x_182_ = lean_box(0);
v_isShared_183_ = v_isSharedCheck_192_;
goto v_resetjp_181_;
}
v_resetjp_181_:
{
lean_object* v___x_184_; 
v___x_184_ = l_Lean_Json_parse(v_snd_180_);
if (lean_obj_tag(v___x_184_) == 1)
{
lean_object* v_a_185_; lean_object* v___x_187_; 
v_a_185_ = lean_ctor_get(v___x_184_, 0);
lean_inc(v_a_185_);
lean_dec_ref_known(v___x_184_, 1);
if (v_isShared_183_ == 0)
{
lean_ctor_set(v___x_182_, 1, v_a_185_);
lean_ctor_set(v___x_182_, 0, v_lang_169_);
v___x_187_ = v___x_182_;
goto v_reusejp_186_;
}
else
{
lean_object* v_reuseFailAlloc_190_; 
v_reuseFailAlloc_190_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_190_, 0, v_lang_169_);
lean_ctor_set(v_reuseFailAlloc_190_, 1, v_a_185_);
v___x_187_ = v_reuseFailAlloc_190_;
goto v_reusejp_186_;
}
v_reusejp_186_:
{
lean_object* v___x_188_; uint32_t v___x_189_; 
v___x_188_ = lean_array_push(v_snd_140_, v___x_187_);
v___x_189_ = lean_unbox_uint32(v_fst_179_);
lean_dec(v_fst_179_);
v_status_142_ = v___x_189_;
v_rows_143_ = v___x_188_;
goto v___jp_141_;
}
}
else
{
uint32_t v___x_191_; 
lean_dec_ref(v___x_184_);
lean_del_object(v___x_182_);
lean_dec_ref(v_lang_169_);
v___x_191_ = lean_unbox_uint32(v_fst_179_);
lean_dec(v_fst_179_);
v_status_142_ = v___x_191_;
v_rows_143_ = v_snd_140_;
goto v___jp_141_;
}
}
}
else
{
lean_object* v_a_193_; lean_object* v___x_195_; uint8_t v_isShared_196_; uint8_t v_isSharedCheck_200_; 
lean_dec_ref(v_lang_169_);
lean_dec(v_snd_140_);
lean_dec(v_fst_139_);
lean_dec_ref(v_run_123_);
lean_dec_ref(v_command_122_);
lean_dec_ref(v___x_121_);
v_a_193_ = lean_ctor_get(v___x_177_, 0);
v_isSharedCheck_200_ = !lean_is_exclusive(v___x_177_);
if (v_isSharedCheck_200_ == 0)
{
v___x_195_ = v___x_177_;
v_isShared_196_ = v_isSharedCheck_200_;
goto v_resetjp_194_;
}
else
{
lean_inc(v_a_193_);
lean_dec(v___x_177_);
v___x_195_ = lean_box(0);
v_isShared_196_ = v_isSharedCheck_200_;
goto v_resetjp_194_;
}
v_resetjp_194_:
{
lean_object* v___x_198_; 
if (v_isShared_196_ == 0)
{
v___x_198_ = v___x_195_;
goto v_reusejp_197_;
}
else
{
lean_object* v_reuseFailAlloc_199_; 
v_reuseFailAlloc_199_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_199_, 0, v_a_193_);
v___x_198_ = v_reuseFailAlloc_199_;
goto v_reusejp_197_;
}
v_reusejp_197_:
{
return v___x_198_;
}
}
}
}
}
}
v___jp_141_:
{
uint32_t v___x_144_; uint8_t v___x_145_; 
v___x_144_ = lean_unbox_uint32(v_fst_139_);
v___x_145_ = lean_uint32_dec_le(v___x_144_, v_status_142_);
if (v___x_145_ == 0)
{
uint32_t v___x_146_; 
v___x_146_ = lean_unbox_uint32(v_fst_139_);
lean_dec(v_fst_139_);
v___y_130_ = v_rows_143_;
v___y_131_ = v___x_146_;
goto v___jp_129_;
}
else
{
lean_dec(v_fst_139_);
v___y_130_ = v_rows_143_;
v___y_131_ = v_status_142_;
goto v___jp_129_;
}
}
}
v___jp_129_:
{
lean_object* v___x_132_; lean_object* v___x_133_; size_t v___x_134_; size_t v___x_135_; 
v___x_132_ = lean_box_uint32(v___y_131_);
v___x_133_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_133_, 0, v___x_132_);
lean_ctor_set(v___x_133_, 1, v___y_130_);
v___x_134_ = ((size_t)1ULL);
v___x_135_ = lean_usize_add(v_i_126_, v___x_134_);
v_i_126_ = v___x_135_;
v_b_127_ = v___x_133_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0___boxed(lean_object* v___x_204_, lean_object* v___x_205_, lean_object* v_command_206_, lean_object* v_run_207_, lean_object* v_as_208_, lean_object* v_sz_209_, lean_object* v_i_210_, lean_object* v_b_211_, lean_object* v___y_212_){
_start:
{
uint8_t v___x_2279__boxed_213_; size_t v_sz_boxed_214_; size_t v_i_boxed_215_; lean_object* v_res_216_; 
v___x_2279__boxed_213_ = lean_unbox(v___x_204_);
v_sz_boxed_214_ = lean_unbox_usize(v_sz_209_);
lean_dec(v_sz_209_);
v_i_boxed_215_ = lean_unbox_usize(v_i_210_);
lean_dec(v_i_210_);
v_res_216_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0(v___x_2279__boxed_213_, v___x_205_, v_command_206_, v_run_207_, v_as_208_, v_sz_boxed_214_, v_i_boxed_215_, v_b_211_);
lean_dec_ref(v_as_208_);
return v_res_216_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3(void){
_start:
{
lean_object* v___x_220_; lean_object* v___x_221_; lean_object* v___x_222_; lean_object* v___x_223_; 
v___x_220_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__0));
v___x_221_ = lean_unsigned_to_nat(2u);
v___x_222_ = lean_mk_empty_array_with_capacity(v___x_221_);
v___x_223_ = lean_array_push(v___x_222_, v___x_220_);
return v___x_223_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1(void){
_start:
{
uint32_t v___x_236_; lean_object* v___x_237_; 
v___x_236_ = 0;
v___x_237_ = lean_box_uint32(v___x_236_);
return v___x_237_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute(lean_object* v_languages_238_, lean_object* v_run_239_, lean_object* v_command_240_, lean_object* v_parsed_241_){
_start:
{
lean_object* v_failure_244_; lean_object* v___x_264_; lean_object* v___x_265_; lean_object* v___x_266_; lean_object* v___x_267_; lean_object* v_a_268_; 
v___x_264_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__0));
v___x_265_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__1));
v___x_266_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_getD(v_parsed_241_, v___x_264_, v___x_265_);
v___x_267_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_start(v___x_266_);
v_a_268_ = lean_ctor_get(v___x_267_, 0);
lean_inc(v_a_268_);
lean_dec_ref(v___x_267_);
if (lean_obj_tag(v_a_268_) == 0)
{
lean_object* v_a_269_; 
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
lean_dec_ref(v_languages_238_);
v_a_269_ = lean_ctor_get(v_a_268_, 0);
lean_inc(v_a_269_);
lean_dec_ref_known(v_a_268_, 1);
v_failure_244_ = v_a_269_;
goto v___jp_243_;
}
else
{
lean_object* v_a_270_; lean_object* v___x_271_; lean_object* v___x_272_; 
v_a_270_ = lean_ctor_get(v_a_268_, 0);
lean_inc_n(v_a_270_, 2);
lean_dec_ref_known(v_a_268_, 1);
v___x_271_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__2));
v___x_272_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_findUp(v___x_271_, v_a_270_);
if (lean_obj_tag(v___x_272_) == 0)
{
lean_object* v_a_273_; 
v_a_273_ = lean_ctor_get(v___x_272_, 0);
lean_inc(v_a_273_);
lean_dec_ref_known(v___x_272_, 1);
if (lean_obj_tag(v_a_273_) == 1)
{
lean_object* v_val_274_; lean_object* v___x_275_; 
v_val_274_ = lean_ctor_get(v_a_273_, 0);
lean_inc_n(v_val_274_, 2);
lean_dec_ref_known(v_a_273_, 1);
v___x_275_ = lp_leanfran_x2dcpp_Leanfran_Config_load(v_val_274_, v_languages_238_);
if (lean_obj_tag(v___x_275_) == 0)
{
lean_object* v_a_276_; lean_object* v___y_278_; lean_object* v___y_279_; uint8_t v___y_280_; lean_object* v___y_281_; lean_object* v___y_282_; lean_object* v_embed_330_; 
v_a_276_ = lean_ctor_get(v___x_275_, 0);
lean_inc(v_a_276_);
lean_dec_ref_known(v___x_275_, 1);
if (lean_obj_tag(v_a_276_) == 0)
{
lean_object* v_a_353_; lean_object* v___x_354_; lean_object* v___x_355_; 
lean_dec(v_val_274_);
lean_dec(v_a_270_);
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
v_a_353_ = lean_ctor_get(v_a_276_, 0);
lean_inc(v_a_353_);
lean_dec_ref_known(v_a_276_, 1);
v___x_354_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__10));
v___x_355_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_content(v___x_354_, v_a_353_);
v_failure_244_ = v___x_355_;
goto v___jp_243_;
}
else
{
lean_object* v_a_356_; 
v_a_356_ = lean_ctor_get(v_a_276_, 0);
lean_inc(v_a_356_);
lean_dec_ref_known(v_a_276_, 1);
if (lean_obj_tag(v_a_356_) == 0)
{
lean_object* v___x_357_; 
v___x_357_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__11));
v_embed_330_ = v___x_357_;
goto v___jp_329_;
}
else
{
lean_object* v_val_358_; lean_object* v_embed_359_; 
v_val_358_ = lean_ctor_get(v_a_356_, 0);
lean_inc(v_val_358_);
lean_dec_ref_known(v_a_356_, 1);
v_embed_359_ = lean_ctor_get(v_val_358_, 3);
lean_inc_ref(v_embed_359_);
lean_dec(v_val_358_);
v_embed_330_ = v_embed_359_;
goto v___jp_329_;
}
}
v___jp_277_:
{
lean_object* v___x_283_; lean_object* v___x_284_; lean_object* v___x_285_; lean_object* v___x_286_; size_t v_sz_287_; size_t v___x_288_; lean_object* v___x_289_; 
v___x_283_ = l_Array_append___redArg(v___y_279_, v___y_282_);
lean_dec_ref(v___y_282_);
v___x_284_ = lean_mk_empty_array_with_capacity(v___y_281_);
v___x_285_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1;
v___x_286_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_286_, 0, v___x_285_);
lean_ctor_set(v___x_286_, 1, v___x_284_);
v_sz_287_ = lean_array_size(v___y_278_);
v___x_288_ = ((size_t)0ULL);
v___x_289_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_All_execute_spec__0(v___y_280_, v___x_283_, v_command_240_, v_run_239_, v___y_278_, v_sz_287_, v___x_288_, v___x_286_);
lean_dec_ref(v___y_278_);
if (lean_obj_tag(v___x_289_) == 0)
{
lean_object* v_a_290_; lean_object* v___x_292_; uint8_t v_isShared_293_; uint8_t v_isSharedCheck_320_; 
v_a_290_ = lean_ctor_get(v___x_289_, 0);
v_isSharedCheck_320_ = !lean_is_exclusive(v___x_289_);
if (v_isSharedCheck_320_ == 0)
{
v___x_292_ = v___x_289_;
v_isShared_293_ = v_isSharedCheck_320_;
goto v_resetjp_291_;
}
else
{
lean_inc(v_a_290_);
lean_dec(v___x_289_);
v___x_292_ = lean_box(0);
v_isShared_293_ = v_isSharedCheck_320_;
goto v_resetjp_291_;
}
v_resetjp_291_:
{
if (v___y_280_ == 0)
{
lean_object* v_fst_294_; lean_object* v___x_296_; 
v_fst_294_ = lean_ctor_get(v_a_290_, 0);
lean_inc(v_fst_294_);
lean_dec(v_a_290_);
if (v_isShared_293_ == 0)
{
lean_ctor_set(v___x_292_, 0, v_fst_294_);
v___x_296_ = v___x_292_;
goto v_reusejp_295_;
}
else
{
lean_object* v_reuseFailAlloc_297_; 
v_reuseFailAlloc_297_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_297_, 0, v_fst_294_);
v___x_296_ = v_reuseFailAlloc_297_;
goto v_reusejp_295_;
}
v_reusejp_295_:
{
return v___x_296_;
}
}
else
{
lean_object* v_fst_298_; lean_object* v_snd_299_; lean_object* v___x_300_; lean_object* v___x_301_; lean_object* v___x_302_; lean_object* v___x_303_; 
lean_del_object(v___x_292_);
v_fst_298_ = lean_ctor_get(v_a_290_, 0);
lean_inc(v_fst_298_);
v_snd_299_ = lean_ctor_get(v_a_290_, 1);
lean_inc(v_snd_299_);
lean_dec(v_a_290_);
v___x_300_ = lean_array_to_list(v_snd_299_);
v___x_301_ = l_Lean_Json_mkObj(v___x_300_);
lean_dec(v___x_300_);
v___x_302_ = l_Lean_Json_compress(v___x_301_);
v___x_303_ = lp_leanfran_x2dcpp_IO_println___at___00Leanfran_Module_printSummaries_spec__0(v___x_302_);
if (lean_obj_tag(v___x_303_) == 0)
{
lean_object* v___x_305_; uint8_t v_isShared_306_; uint8_t v_isSharedCheck_310_; 
v_isSharedCheck_310_ = !lean_is_exclusive(v___x_303_);
if (v_isSharedCheck_310_ == 0)
{
lean_object* v_unused_311_; 
v_unused_311_ = lean_ctor_get(v___x_303_, 0);
lean_dec(v_unused_311_);
v___x_305_ = v___x_303_;
v_isShared_306_ = v_isSharedCheck_310_;
goto v_resetjp_304_;
}
else
{
lean_dec(v___x_303_);
v___x_305_ = lean_box(0);
v_isShared_306_ = v_isSharedCheck_310_;
goto v_resetjp_304_;
}
v_resetjp_304_:
{
lean_object* v___x_308_; 
if (v_isShared_306_ == 0)
{
lean_ctor_set(v___x_305_, 0, v_fst_298_);
v___x_308_ = v___x_305_;
goto v_reusejp_307_;
}
else
{
lean_object* v_reuseFailAlloc_309_; 
v_reuseFailAlloc_309_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_309_, 0, v_fst_298_);
v___x_308_ = v_reuseFailAlloc_309_;
goto v_reusejp_307_;
}
v_reusejp_307_:
{
return v___x_308_;
}
}
}
else
{
lean_object* v_a_312_; lean_object* v___x_314_; uint8_t v_isShared_315_; uint8_t v_isSharedCheck_319_; 
lean_dec(v_fst_298_);
v_a_312_ = lean_ctor_get(v___x_303_, 0);
v_isSharedCheck_319_ = !lean_is_exclusive(v___x_303_);
if (v_isSharedCheck_319_ == 0)
{
v___x_314_ = v___x_303_;
v_isShared_315_ = v_isSharedCheck_319_;
goto v_resetjp_313_;
}
else
{
lean_inc(v_a_312_);
lean_dec(v___x_303_);
v___x_314_ = lean_box(0);
v_isShared_315_ = v_isSharedCheck_319_;
goto v_resetjp_313_;
}
v_resetjp_313_:
{
lean_object* v___x_317_; 
if (v_isShared_315_ == 0)
{
v___x_317_ = v___x_314_;
goto v_reusejp_316_;
}
else
{
lean_object* v_reuseFailAlloc_318_; 
v_reuseFailAlloc_318_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_318_, 0, v_a_312_);
v___x_317_ = v_reuseFailAlloc_318_;
goto v_reusejp_316_;
}
v_reusejp_316_:
{
return v___x_317_;
}
}
}
}
}
}
else
{
lean_object* v_a_321_; lean_object* v___x_323_; uint8_t v_isShared_324_; uint8_t v_isSharedCheck_328_; 
v_a_321_ = lean_ctor_get(v___x_289_, 0);
v_isSharedCheck_328_ = !lean_is_exclusive(v___x_289_);
if (v_isSharedCheck_328_ == 0)
{
v___x_323_ = v___x_289_;
v_isShared_324_ = v_isSharedCheck_328_;
goto v_resetjp_322_;
}
else
{
lean_inc(v_a_321_);
lean_dec(v___x_289_);
v___x_323_ = lean_box(0);
v_isShared_324_ = v_isSharedCheck_328_;
goto v_resetjp_322_;
}
v_resetjp_322_:
{
lean_object* v___x_326_; 
if (v_isShared_324_ == 0)
{
v___x_326_ = v___x_323_;
goto v_reusejp_325_;
}
else
{
lean_object* v_reuseFailAlloc_327_; 
v_reuseFailAlloc_327_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_327_, 0, v_a_321_);
v___x_326_ = v_reuseFailAlloc_327_;
goto v_reusejp_325_;
}
v_reusejp_325_:
{
return v___x_326_;
}
}
}
}
v___jp_329_:
{
lean_object* v___x_331_; lean_object* v___x_332_; uint8_t v___x_333_; 
v___x_331_ = lean_array_get_size(v_embed_330_);
v___x_332_ = lean_unsigned_to_nat(0u);
v___x_333_ = lean_nat_dec_eq(v___x_331_, v___x_332_);
if (v___x_333_ == 0)
{
lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; lean_object* v___x_339_; lean_object* v___x_340_; lean_object* v___x_341_; lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; uint8_t v___x_345_; 
lean_dec(v_val_274_);
v___x_334_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3, &lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__3);
v___x_335_ = lean_array_push(v___x_334_, v_a_270_);
v___x_336_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__4));
v___x_337_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(v_parsed_241_, v___x_336_);
v___x_338_ = l_Array_append___redArg(v___x_335_, v___x_337_);
lean_dec_ref(v___x_337_);
v___x_339_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__5));
v___x_340_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(v_parsed_241_, v___x_339_);
v___x_341_ = l_Array_append___redArg(v___x_338_, v___x_340_);
lean_dec_ref(v___x_340_);
v___x_342_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__6));
v___x_343_ = lp_leanfran_x2dcpp_Leanfran_Cli_Parsed_get_x3f(v_parsed_241_, v___x_342_);
v___x_344_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__8));
v___x_345_ = lp_leanfran_x2dcpp_Option_instBEq_beq___at___00Leanfran_Cli_dispatch_spec__0(v___x_343_, v___x_344_);
lean_dec(v___x_343_);
if (v___x_345_ == 0)
{
lean_object* v___x_346_; 
v___x_346_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0___closed__0));
v___y_278_ = v_embed_330_;
v___y_279_ = v___x_341_;
v___y_280_ = v___x_345_;
v___y_281_ = v___x_332_;
v___y_282_ = v___x_346_;
goto v___jp_277_;
}
else
{
lean_object* v___x_347_; 
v___x_347_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___lam__0(v_parsed_241_, v___x_342_);
v___y_278_ = v_embed_330_;
v___y_279_ = v___x_341_;
v___y_280_ = v___x_345_;
v___y_281_ = v___x_332_;
v___y_282_ = v___x_347_;
goto v___jp_277_;
}
}
else
{
uint32_t v___x_348_; lean_object* v___x_349_; lean_object* v___x_350_; lean_object* v___x_351_; lean_object* v___x_352_; 
lean_dec_ref(v_embed_330_);
lean_dec(v_a_270_);
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
v___x_348_ = 252;
v___x_349_ = l_System_FilePath_join(v_val_274_, v___x_271_);
v___x_350_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__9));
v___x_351_ = lean_string_append(v___x_349_, v___x_350_);
v___x_352_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_348_, v___x_351_);
lean_dec_ref(v___x_351_);
return v___x_352_;
}
}
}
else
{
lean_object* v_a_360_; lean_object* v___x_362_; uint8_t v_isShared_363_; uint8_t v_isSharedCheck_367_; 
lean_dec(v_val_274_);
lean_dec(v_a_270_);
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
v_a_360_ = lean_ctor_get(v___x_275_, 0);
v_isSharedCheck_367_ = !lean_is_exclusive(v___x_275_);
if (v_isSharedCheck_367_ == 0)
{
v___x_362_ = v___x_275_;
v_isShared_363_ = v_isSharedCheck_367_;
goto v_resetjp_361_;
}
else
{
lean_inc(v_a_360_);
lean_dec(v___x_275_);
v___x_362_ = lean_box(0);
v_isShared_363_ = v_isSharedCheck_367_;
goto v_resetjp_361_;
}
v_resetjp_361_:
{
lean_object* v___x_365_; 
if (v_isShared_363_ == 0)
{
v___x_365_ = v___x_362_;
goto v_reusejp_364_;
}
else
{
lean_object* v_reuseFailAlloc_366_; 
v_reuseFailAlloc_366_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_366_, 0, v_a_360_);
v___x_365_ = v_reuseFailAlloc_366_;
goto v_reusejp_364_;
}
v_reusejp_364_:
{
return v___x_365_;
}
}
}
}
else
{
uint32_t v___x_368_; lean_object* v___x_369_; lean_object* v___x_370_; lean_object* v___x_371_; lean_object* v___x_372_; lean_object* v___x_373_; 
lean_dec(v_a_273_);
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
lean_dec_ref(v_languages_238_);
v___x_368_ = 252;
v___x_369_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__12));
v___x_370_ = lean_string_append(v___x_369_, v_a_270_);
lean_dec(v_a_270_);
v___x_371_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___closed__13));
v___x_372_ = lean_string_append(v___x_370_, v___x_371_);
v___x_373_ = lp_leanfran_x2dcpp_Leanfran_Cli_Exit_fail(v___x_368_, v___x_372_);
lean_dec_ref(v___x_372_);
return v___x_373_;
}
}
else
{
lean_object* v_a_374_; lean_object* v___x_376_; uint8_t v_isShared_377_; uint8_t v_isSharedCheck_381_; 
lean_dec(v_a_270_);
lean_dec_ref(v_command_240_);
lean_dec_ref(v_run_239_);
lean_dec_ref(v_languages_238_);
v_a_374_ = lean_ctor_get(v___x_272_, 0);
v_isSharedCheck_381_ = !lean_is_exclusive(v___x_272_);
if (v_isSharedCheck_381_ == 0)
{
v___x_376_ = v___x_272_;
v_isShared_377_ = v_isSharedCheck_381_;
goto v_resetjp_375_;
}
else
{
lean_inc(v_a_374_);
lean_dec(v___x_272_);
v___x_376_ = lean_box(0);
v_isShared_377_ = v_isSharedCheck_381_;
goto v_resetjp_375_;
}
v_resetjp_375_:
{
lean_object* v___x_379_; 
if (v_isShared_377_ == 0)
{
v___x_379_ = v___x_376_;
goto v_reusejp_378_;
}
else
{
lean_object* v_reuseFailAlloc_380_; 
v_reuseFailAlloc_380_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_380_, 0, v_a_374_);
v___x_379_ = v_reuseFailAlloc_380_;
goto v_reusejp_378_;
}
v_reusejp_378_:
{
return v___x_379_;
}
}
}
}
v___jp_243_:
{
lean_object* v___x_245_; 
v___x_245_ = lp_leanfran_x2dcpp_Leanfran_Embed_Failure_report(v_failure_244_);
if (lean_obj_tag(v___x_245_) == 0)
{
lean_object* v___x_247_; uint8_t v_isShared_248_; uint8_t v_isSharedCheck_254_; 
v_isSharedCheck_254_ = !lean_is_exclusive(v___x_245_);
if (v_isSharedCheck_254_ == 0)
{
lean_object* v_unused_255_; 
v_unused_255_ = lean_ctor_get(v___x_245_, 0);
lean_dec(v_unused_255_);
v___x_247_ = v___x_245_;
v_isShared_248_ = v_isSharedCheck_254_;
goto v_resetjp_246_;
}
else
{
lean_dec(v___x_245_);
v___x_247_ = lean_box(0);
v_isShared_248_ = v_isSharedCheck_254_;
goto v_resetjp_246_;
}
v_resetjp_246_:
{
uint32_t v_code_249_; lean_object* v___x_250_; lean_object* v___x_252_; 
v_code_249_ = lean_ctor_get_uint32(v_failure_244_, sizeof(void*)*2);
lean_dec_ref(v_failure_244_);
v___x_250_ = lean_box_uint32(v_code_249_);
if (v_isShared_248_ == 0)
{
lean_ctor_set(v___x_247_, 0, v___x_250_);
v___x_252_ = v___x_247_;
goto v_reusejp_251_;
}
else
{
lean_object* v_reuseFailAlloc_253_; 
v_reuseFailAlloc_253_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_253_, 0, v___x_250_);
v___x_252_ = v_reuseFailAlloc_253_;
goto v_reusejp_251_;
}
v_reusejp_251_:
{
return v___x_252_;
}
}
}
else
{
lean_object* v_a_256_; lean_object* v___x_258_; uint8_t v_isShared_259_; uint8_t v_isSharedCheck_263_; 
lean_dec_ref(v_failure_244_);
v_a_256_ = lean_ctor_get(v___x_245_, 0);
v_isSharedCheck_263_ = !lean_is_exclusive(v___x_245_);
if (v_isSharedCheck_263_ == 0)
{
v___x_258_ = v___x_245_;
v_isShared_259_ = v_isSharedCheck_263_;
goto v_resetjp_257_;
}
else
{
lean_inc(v_a_256_);
lean_dec(v___x_245_);
v___x_258_ = lean_box(0);
v_isShared_259_ = v_isSharedCheck_263_;
goto v_resetjp_257_;
}
v_resetjp_257_:
{
lean_object* v___x_261_; 
if (v_isShared_259_ == 0)
{
v___x_261_ = v___x_258_;
goto v_reusejp_260_;
}
else
{
lean_object* v_reuseFailAlloc_262_; 
v_reuseFailAlloc_262_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_262_, 0, v_a_256_);
v___x_261_ = v_reuseFailAlloc_262_;
goto v_reusejp_260_;
}
v_reusejp_260_:
{
return v___x_261_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed(lean_object* v_languages_382_, lean_object* v_run_383_, lean_object* v_command_384_, lean_object* v_parsed_385_, lean_object* v_a_386_){
_start:
{
lean_object* v_res_387_; 
v_res_387_ = lp_leanfran_x2dcpp_Leanfran_Embed_All_execute(v_languages_382_, v_run_383_, v_command_384_, v_parsed_385_);
lean_dec_ref(v_parsed_385_);
return v_res_387_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_All_commands(lean_object* v_run_389_, lean_object* v_languages_390_){
_start:
{
lean_object* v___x_391_; lean_object* v___x_392_; lean_object* v___x_393_; 
v___x_391_ = lean_alloc_closure((void*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed), 5, 2);
lean_closure_set(v___x_391_, 0, v_languages_390_);
lean_closure_set(v___x_391_, 1, v_run_389_);
v___x_392_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_All_commands___closed__0));
v___x_393_ = lp_leanfran_x2dcpp_Leanfran_Embed_commandsWith(v___x_391_, v___x_392_);
return v___x_393_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Cli(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_All(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Cli(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1 = _init_lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_Embed_All_execute___boxed__const__1);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
