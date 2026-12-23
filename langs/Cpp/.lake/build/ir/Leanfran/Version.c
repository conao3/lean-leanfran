// Lean compiler output
// Module: Leanfran.Version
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
extern lean_object* l_Lean_versionString;
lean_object* lean_string_append(lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_version___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 7, .m_capacity = 7, .m_length = 6, .m_data = "0.28.1"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_version___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_version___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_version = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_version___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_versionLine___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 23, .m_capacity = 23, .m_length = 22, .m_data = "leanfran 0.28.1 (Lean "};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_versionLine___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_versionLine___closed__0_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1;
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_versionLine___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = ")"};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_versionLine___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_versionLine___closed__2_value;
static lean_once_cell_t lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_versionLine;
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1(void){
_start:
{
lean_object* v___x_4_; lean_object* v___x_5_; lean_object* v___x_6_; 
v___x_4_ = l_Lean_versionString;
v___x_5_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_versionLine___closed__0));
v___x_6_ = lean_string_append(v___x_5_, v___x_4_);
return v___x_6_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3(void){
_start:
{
lean_object* v___x_8_; lean_object* v___x_9_; lean_object* v___x_10_; 
v___x_8_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_versionLine___closed__2));
v___x_9_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1, &lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1_once, _init_lp_leanfran_x2dcpp_Leanfran_versionLine___closed__1);
v___x_10_ = lean_string_append(v___x_9_, v___x_8_);
return v___x_10_;
}
}
static lean_object* _init_lp_leanfran_x2dcpp_Leanfran_versionLine(void){
_start:
{
lean_object* v___x_11_; 
v___x_11_ = lean_obj_once(&lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3, &lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3_once, _init_lp_leanfran_x2dcpp_Leanfran_versionLine___closed__3);
return v___x_11_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Version(uint8_t builtin) {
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
lp_leanfran_x2dcpp_Leanfran_versionLine = _init_lp_leanfran_x2dcpp_Leanfran_versionLine();
lean_mark_persistent(lp_leanfran_x2dcpp_Leanfran_versionLine);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
