// Lean compiler output
// Module: Leanfran.Embed.Install
// Imports: public import Init public meta import Init public import Leanfran.Embed.Project public import Leanfran.Embed.Manifest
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
lean_object* lean_string_length(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
uint8_t l_System_FilePath_isDir(lean_object*);
lean_object* lean_io_read_dir(lean_object*);
lean_object* lean_array_get_size(lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_io_remove_dir(lean_object*);
lean_object* l_System_FilePath_parent(lean_object*);
size_t lean_usize_add(size_t, size_t);
uint8_t lean_usize_dec_lt(size_t, size_t);
lean_object* lean_array_uget_borrowed(lean_object*, size_t);
lean_object* lean_io_remove_file(lean_object*);
lean_object* lean_io_rename(lean_object*, lean_object*);
lean_object* lean_string_to_utf8(lean_object*);
lean_object* l_IO_FS_readBinFile(lean_object*);
lean_object* lean_array_uget(lean_object*, size_t);
lean_object* l_System_FilePath_join(lean_object*, lean_object*);
lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(lean_object*, lean_object*);
lean_object* lean_uint32_to_nat(uint32_t);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_io_symlink_metadata(lean_object*);
lean_object* lean_st_ref_take(lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_st_ref_put(lean_object*, lean_object*);
lean_object* lean_io_create_dir(lean_object*);
uint8_t l_System_FilePath_pathExists(lean_object*);
lean_object* lean_st_ref_get(lean_object*);
uint32_t lean_io_process_get_pid();
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* lean_st_mk_ref(lean_object*);
size_t lean_array_size(lean_object*);
lean_object* l_Array_reverse___redArg(lean_object*);
uint8_t lean_sarray_dec_eq(lean_object*, lean_object*);
uint8_t l_IO_FS_instBEqFileType_beq(uint8_t, uint8_t);
lean_object* lp_leanfran_x2dcpp_Leanfran_Header_find_x3f(lean_object*);
uint8_t lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated(lean_object*, lean_object*);
lean_object* l_IO_FS_readFile(lean_object*);
lean_object* lean_io_prim_handle_mk(lean_object*, uint8_t);
lean_object* lean_io_prim_handle_get_line(lean_object*);
uint8_t lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorIdx(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_text_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_text_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_file_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_file_elim(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__0_value;
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__0_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes___boxed(lean_object*, lean_object*);
static const lean_ctor_object lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 0}, .m_objs = {((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__0_value),((lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedContent_default___closed__1_value)}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default___closed__0_value;
LEAN_EXPORT const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_instInhabitedPlacement_default___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_owned(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_owned___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorIdx(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorIdx___boxed(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_created_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_created_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_saved_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_saved_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_directory_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_directory_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo(lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_changed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_changed___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 11, .m_capacity = 11, .m_length = 10, .m_data = ".leanfran-"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "-"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 10, .m_capacity = 10, .m_length = 9, .m_data = ".previous"};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2_value;
static const lean_string_object lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 26, .m_capacity = 26, .m_length = 25, .m_data = "backup already exists at "};
static const lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3 = (const lean_object*)&lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3(lean_object*, lean_object*, uint32_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3(lean_object*, lean_object*, uint32_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5(lean_object*, lean_object*, uint32_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4(lean_object*, lean_object*, uint32_t, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1(lean_object*, lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0(lean_object*, size_t, size_t, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___closed__0 = (const lean_object*)&lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___closed__0_value;
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_install(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorIdx(lean_object* v_x_1_){
_start:
{
if (lean_obj_tag(v_x_1_) == 0)
{
lean_object* v___x_2_; 
v___x_2_ = lean_unsigned_to_nat(0u);
return v___x_2_;
}
else
{
lean_object* v___x_3_; 
v___x_3_ = lean_unsigned_to_nat(1u);
return v___x_3_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorIdx___boxed(lean_object* v_x_4_){
_start:
{
lean_object* v_res_5_; 
v_res_5_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorIdx(v_x_4_);
lean_dec_ref(v_x_4_);
return v_res_5_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(lean_object* v_t_6_, lean_object* v_k_7_){
_start:
{
lean_object* v_value_8_; lean_object* v___x_9_; 
v_value_8_ = lean_ctor_get(v_t_6_, 0);
lean_inc_ref(v_value_8_);
lean_dec_ref(v_t_6_);
v___x_9_ = lean_apply_1(v_k_7_, v_value_8_);
return v___x_9_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim(lean_object* v_motive_10_, lean_object* v_ctorIdx_11_, lean_object* v_t_12_, lean_object* v_h_13_, lean_object* v_k_14_){
_start:
{
lean_object* v___x_15_; 
v___x_15_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(v_t_12_, v_k_14_);
return v___x_15_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___boxed(lean_object* v_motive_16_, lean_object* v_ctorIdx_17_, lean_object* v_t_18_, lean_object* v_h_19_, lean_object* v_k_20_){
_start:
{
lean_object* v_res_21_; 
v_res_21_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim(v_motive_16_, v_ctorIdx_17_, v_t_18_, v_h_19_, v_k_20_);
lean_dec(v_ctorIdx_17_);
return v_res_21_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_text_elim___redArg(lean_object* v_t_22_, lean_object* v_text_23_){
_start:
{
lean_object* v___x_24_; 
v___x_24_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(v_t_22_, v_text_23_);
return v___x_24_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_text_elim(lean_object* v_motive_25_, lean_object* v_t_26_, lean_object* v_h_27_, lean_object* v_text_28_){
_start:
{
lean_object* v___x_29_; 
v___x_29_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(v_t_26_, v_text_28_);
return v___x_29_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_file_elim___redArg(lean_object* v_t_30_, lean_object* v_file_31_){
_start:
{
lean_object* v___x_32_; 
v___x_32_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(v_t_30_, v_file_31_);
return v___x_32_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_file_elim(lean_object* v_motive_33_, lean_object* v_t_34_, lean_object* v_h_35_, lean_object* v_file_36_){
_start:
{
lean_object* v___x_37_; 
v___x_37_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_ctorElim___redArg(v_t_34_, v_file_36_);
return v___x_37_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(lean_object* v_x_43_){
_start:
{
if (lean_obj_tag(v_x_43_) == 0)
{
lean_object* v_value_45_; lean_object* v___x_47_; uint8_t v_isShared_48_; uint8_t v_isSharedCheck_53_; 
v_value_45_ = lean_ctor_get(v_x_43_, 0);
v_isSharedCheck_53_ = !lean_is_exclusive(v_x_43_);
if (v_isSharedCheck_53_ == 0)
{
v___x_47_ = v_x_43_;
v_isShared_48_ = v_isSharedCheck_53_;
goto v_resetjp_46_;
}
else
{
lean_inc(v_value_45_);
lean_dec(v_x_43_);
v___x_47_ = lean_box(0);
v_isShared_48_ = v_isSharedCheck_53_;
goto v_resetjp_46_;
}
v_resetjp_46_:
{
lean_object* v___x_49_; lean_object* v___x_51_; 
v___x_49_ = lean_string_to_utf8(v_value_45_);
lean_dec_ref(v_value_45_);
if (v_isShared_48_ == 0)
{
lean_ctor_set(v___x_47_, 0, v___x_49_);
v___x_51_ = v___x_47_;
goto v_reusejp_50_;
}
else
{
lean_object* v_reuseFailAlloc_52_; 
v_reuseFailAlloc_52_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_52_, 0, v___x_49_);
v___x_51_ = v_reuseFailAlloc_52_;
goto v_reusejp_50_;
}
v_reusejp_50_:
{
return v___x_51_;
}
}
}
else
{
lean_object* v_path_54_; lean_object* v___x_55_; 
v_path_54_ = lean_ctor_get(v_x_43_, 0);
lean_inc_ref(v_path_54_);
lean_dec_ref_known(v_x_43_, 1);
v___x_55_ = l_IO_FS_readBinFile(v_path_54_);
lean_dec_ref(v_path_54_);
return v___x_55_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes___boxed(lean_object* v_x_56_, lean_object* v_a_57_){
_start:
{
lean_object* v_res_58_; 
v_res_58_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(v_x_56_);
return v_res_58_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(lean_object* v_backend_64_, lean_object* v_root_65_, lean_object* v_path_66_){
_start:
{
lean_object* v_file_68_; lean_object* v___x_69_; 
lean_inc_ref(v_path_66_);
v_file_68_ = l_System_FilePath_join(v_root_65_, v_path_66_);
v___x_69_ = lean_io_symlink_metadata(v_file_68_);
if (lean_obj_tag(v___x_69_) == 0)
{
lean_object* v_a_70_; lean_object* v___x_72_; uint8_t v_isShared_73_; uint8_t v_isSharedCheck_140_; 
v_a_70_ = lean_ctor_get(v___x_69_, 0);
v_isSharedCheck_140_ = !lean_is_exclusive(v___x_69_);
if (v_isSharedCheck_140_ == 0)
{
v___x_72_ = v___x_69_;
v_isShared_73_ = v_isSharedCheck_140_;
goto v_resetjp_71_;
}
else
{
lean_inc(v_a_70_);
lean_dec(v___x_69_);
v___x_72_ = lean_box(0);
v_isShared_73_ = v_isSharedCheck_140_;
goto v_resetjp_71_;
}
v_resetjp_71_:
{
uint8_t v_type_74_; uint8_t v___x_75_; uint8_t v___x_76_; 
v_type_74_ = lean_ctor_get_uint8(v_a_70_, sizeof(void*)*2 + 16);
lean_dec(v_a_70_);
v___x_75_ = 1;
v___x_76_ = l_IO_FS_instBEqFileType_beq(v_type_74_, v___x_75_);
if (v___x_76_ == 0)
{
lean_object* v___x_77_; lean_object* v___x_79_; 
lean_dec_ref(v_file_68_);
lean_dec_ref(v_path_66_);
lean_dec_ref(v_backend_64_);
v___x_77_ = lean_box(v___x_76_);
if (v_isShared_73_ == 0)
{
lean_ctor_set(v___x_72_, 0, v___x_77_);
v___x_79_ = v___x_72_;
goto v_reusejp_78_;
}
else
{
lean_object* v_reuseFailAlloc_80_; 
v_reuseFailAlloc_80_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_80_, 0, v___x_77_);
v___x_79_ = v_reuseFailAlloc_80_;
goto v_reusejp_78_;
}
v_reusejp_78_:
{
return v___x_79_;
}
}
else
{
uint8_t v___x_81_; lean_object* v_a_83_; lean_object* v___y_112_; uint8_t v___x_123_; lean_object* v___x_124_; 
v___x_81_ = 0;
v___x_123_ = 0;
v___x_124_ = lean_io_prim_handle_mk(v_file_68_, v___x_123_);
if (lean_obj_tag(v___x_124_) == 0)
{
lean_object* v_a_125_; lean_object* v___x_126_; 
v_a_125_ = lean_ctor_get(v___x_124_, 0);
lean_inc(v_a_125_);
lean_dec_ref_known(v___x_124_, 1);
v___x_126_ = lean_io_prim_handle_get_line(v_a_125_);
if (lean_obj_tag(v___x_126_) == 0)
{
lean_object* v_a_127_; lean_object* v___x_128_; 
v_a_127_ = lean_ctor_get(v___x_126_, 0);
lean_inc(v_a_127_);
lean_dec_ref_known(v___x_126_, 1);
v___x_128_ = lean_io_prim_handle_get_line(v_a_125_);
lean_dec(v_a_125_);
if (lean_obj_tag(v___x_128_) == 0)
{
lean_object* v_a_129_; lean_object* v___x_130_; 
v_a_129_ = lean_ctor_get(v___x_128_, 0);
lean_inc(v_a_129_);
lean_dec_ref_known(v___x_128_, 1);
v___x_130_ = lean_string_append(v_a_127_, v_a_129_);
lean_dec(v_a_129_);
v_a_83_ = v___x_130_;
goto v___jp_82_;
}
else
{
lean_dec(v_a_127_);
v___y_112_ = v___x_128_;
goto v___jp_111_;
}
}
else
{
lean_dec(v_a_125_);
v___y_112_ = v___x_126_;
goto v___jp_111_;
}
}
else
{
lean_object* v___x_132_; uint8_t v_isShared_133_; uint8_t v_isSharedCheck_138_; 
lean_del_object(v___x_72_);
lean_dec_ref(v_file_68_);
lean_dec_ref(v_path_66_);
lean_dec_ref(v_backend_64_);
v_isSharedCheck_138_ = !lean_is_exclusive(v___x_124_);
if (v_isSharedCheck_138_ == 0)
{
lean_object* v_unused_139_; 
v_unused_139_ = lean_ctor_get(v___x_124_, 0);
lean_dec(v_unused_139_);
v___x_132_ = v___x_124_;
v_isShared_133_ = v_isSharedCheck_138_;
goto v_resetjp_131_;
}
else
{
lean_dec(v___x_124_);
v___x_132_ = lean_box(0);
v_isShared_133_ = v_isSharedCheck_138_;
goto v_resetjp_131_;
}
v_resetjp_131_:
{
lean_object* v___x_134_; lean_object* v___x_136_; 
v___x_134_ = lean_box(v___x_81_);
if (v_isShared_133_ == 0)
{
lean_ctor_set_tag(v___x_132_, 0);
lean_ctor_set(v___x_132_, 0, v___x_134_);
v___x_136_ = v___x_132_;
goto v_reusejp_135_;
}
else
{
lean_object* v_reuseFailAlloc_137_; 
v_reuseFailAlloc_137_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_137_, 0, v___x_134_);
v___x_136_ = v_reuseFailAlloc_137_;
goto v_reusejp_135_;
}
v_reusejp_135_:
{
return v___x_136_;
}
}
}
v___jp_82_:
{
lean_object* v___x_84_; 
v___x_84_ = lp_leanfran_x2dcpp_Leanfran_Header_find_x3f(v_a_83_);
lean_dec_ref(v_a_83_);
if (lean_obj_tag(v___x_84_) == 1)
{
lean_object* v_val_85_; uint8_t v___x_86_; lean_object* v___x_87_; lean_object* v___x_89_; 
lean_dec_ref(v_file_68_);
lean_dec_ref(v_path_66_);
v_val_85_ = lean_ctor_get(v___x_84_, 0);
lean_inc(v_val_85_);
lean_dec_ref_known(v___x_84_, 1);
v___x_86_ = lp_leanfran_x2dcpp_Leanfran_Embed_Backend_generated(v_backend_64_, v_val_85_);
lean_dec(v_val_85_);
lean_dec_ref(v_backend_64_);
v___x_87_ = lean_box(v___x_86_);
if (v_isShared_73_ == 0)
{
lean_ctor_set(v___x_72_, 0, v___x_87_);
v___x_89_ = v___x_72_;
goto v_reusejp_88_;
}
else
{
lean_object* v_reuseFailAlloc_90_; 
v_reuseFailAlloc_90_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_90_, 0, v___x_87_);
v___x_89_ = v_reuseFailAlloc_90_;
goto v_reusejp_88_;
}
v_reusejp_88_:
{
return v___x_89_;
}
}
else
{
lean_object* v___x_91_; 
lean_dec(v___x_84_);
lean_del_object(v___x_72_);
v___x_91_ = l_IO_FS_readFile(v_file_68_);
lean_dec_ref(v_file_68_);
if (lean_obj_tag(v___x_91_) == 0)
{
lean_object* v_a_92_; lean_object* v___x_94_; uint8_t v_isShared_95_; uint8_t v_isSharedCheck_101_; 
v_a_92_ = lean_ctor_get(v___x_91_, 0);
v_isSharedCheck_101_ = !lean_is_exclusive(v___x_91_);
if (v_isSharedCheck_101_ == 0)
{
v___x_94_ = v___x_91_;
v_isShared_95_ = v_isSharedCheck_101_;
goto v_resetjp_93_;
}
else
{
lean_inc(v_a_92_);
lean_dec(v___x_91_);
v___x_94_ = lean_box(0);
v_isShared_95_ = v_isSharedCheck_101_;
goto v_resetjp_93_;
}
v_resetjp_93_:
{
lean_object* v_recognizes_96_; lean_object* v___x_97_; lean_object* v___x_99_; 
v_recognizes_96_ = lean_ctor_get(v_backend_64_, 14);
lean_inc_ref(v_recognizes_96_);
lean_dec_ref(v_backend_64_);
v___x_97_ = lean_apply_2(v_recognizes_96_, v_path_66_, v_a_92_);
if (v_isShared_95_ == 0)
{
lean_ctor_set(v___x_94_, 0, v___x_97_);
v___x_99_ = v___x_94_;
goto v_reusejp_98_;
}
else
{
lean_object* v_reuseFailAlloc_100_; 
v_reuseFailAlloc_100_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_100_, 0, v___x_97_);
v___x_99_ = v_reuseFailAlloc_100_;
goto v_reusejp_98_;
}
v_reusejp_98_:
{
return v___x_99_;
}
}
}
else
{
lean_object* v___x_103_; uint8_t v_isShared_104_; uint8_t v_isSharedCheck_109_; 
lean_dec_ref(v_path_66_);
lean_dec_ref(v_backend_64_);
v_isSharedCheck_109_ = !lean_is_exclusive(v___x_91_);
if (v_isSharedCheck_109_ == 0)
{
lean_object* v_unused_110_; 
v_unused_110_ = lean_ctor_get(v___x_91_, 0);
lean_dec(v_unused_110_);
v___x_103_ = v___x_91_;
v_isShared_104_ = v_isSharedCheck_109_;
goto v_resetjp_102_;
}
else
{
lean_dec(v___x_91_);
v___x_103_ = lean_box(0);
v_isShared_104_ = v_isSharedCheck_109_;
goto v_resetjp_102_;
}
v_resetjp_102_:
{
lean_object* v___x_105_; lean_object* v___x_107_; 
v___x_105_ = lean_box(v___x_81_);
if (v_isShared_104_ == 0)
{
lean_ctor_set_tag(v___x_103_, 0);
lean_ctor_set(v___x_103_, 0, v___x_105_);
v___x_107_ = v___x_103_;
goto v_reusejp_106_;
}
else
{
lean_object* v_reuseFailAlloc_108_; 
v_reuseFailAlloc_108_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_108_, 0, v___x_105_);
v___x_107_ = v_reuseFailAlloc_108_;
goto v_reusejp_106_;
}
v_reusejp_106_:
{
return v___x_107_;
}
}
}
}
}
v___jp_111_:
{
if (lean_obj_tag(v___y_112_) == 0)
{
lean_object* v_a_113_; 
v_a_113_ = lean_ctor_get(v___y_112_, 0);
lean_inc(v_a_113_);
lean_dec_ref_known(v___y_112_, 1);
v_a_83_ = v_a_113_;
goto v___jp_82_;
}
else
{
lean_object* v___x_115_; uint8_t v_isShared_116_; uint8_t v_isSharedCheck_121_; 
lean_del_object(v___x_72_);
lean_dec_ref(v_file_68_);
lean_dec_ref(v_path_66_);
lean_dec_ref(v_backend_64_);
v_isSharedCheck_121_ = !lean_is_exclusive(v___y_112_);
if (v_isSharedCheck_121_ == 0)
{
lean_object* v_unused_122_; 
v_unused_122_ = lean_ctor_get(v___y_112_, 0);
lean_dec(v_unused_122_);
v___x_115_ = v___y_112_;
v_isShared_116_ = v_isSharedCheck_121_;
goto v_resetjp_114_;
}
else
{
lean_dec(v___y_112_);
v___x_115_ = lean_box(0);
v_isShared_116_ = v_isSharedCheck_121_;
goto v_resetjp_114_;
}
v_resetjp_114_:
{
lean_object* v___x_117_; lean_object* v___x_119_; 
v___x_117_ = lean_box(v___x_81_);
if (v_isShared_116_ == 0)
{
lean_ctor_set_tag(v___x_115_, 0);
lean_ctor_set(v___x_115_, 0, v___x_117_);
v___x_119_ = v___x_115_;
goto v_reusejp_118_;
}
else
{
lean_object* v_reuseFailAlloc_120_; 
v_reuseFailAlloc_120_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_120_, 0, v___x_117_);
v___x_119_ = v_reuseFailAlloc_120_;
goto v_reusejp_118_;
}
v_reusejp_118_:
{
return v___x_119_;
}
}
}
}
}
}
}
else
{
lean_object* v___x_142_; uint8_t v_isShared_143_; uint8_t v_isSharedCheck_149_; 
lean_dec_ref(v_file_68_);
lean_dec_ref(v_path_66_);
lean_dec_ref(v_backend_64_);
v_isSharedCheck_149_ = !lean_is_exclusive(v___x_69_);
if (v_isSharedCheck_149_ == 0)
{
lean_object* v_unused_150_; 
v_unused_150_ = lean_ctor_get(v___x_69_, 0);
lean_dec(v_unused_150_);
v___x_142_ = v___x_69_;
v_isShared_143_ = v_isSharedCheck_149_;
goto v_resetjp_141_;
}
else
{
lean_dec(v___x_69_);
v___x_142_ = lean_box(0);
v_isShared_143_ = v_isSharedCheck_149_;
goto v_resetjp_141_;
}
v_resetjp_141_:
{
uint8_t v___x_144_; lean_object* v___x_145_; lean_object* v___x_147_; 
v___x_144_ = 0;
v___x_145_ = lean_box(v___x_144_);
if (v_isShared_143_ == 0)
{
lean_ctor_set_tag(v___x_142_, 0);
lean_ctor_set(v___x_142_, 0, v___x_145_);
v___x_147_ = v___x_142_;
goto v_reusejp_146_;
}
else
{
lean_object* v_reuseFailAlloc_148_; 
v_reuseFailAlloc_148_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_148_, 0, v___x_145_);
v___x_147_ = v_reuseFailAlloc_148_;
goto v_reusejp_146_;
}
v_reusejp_146_:
{
return v___x_147_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated___boxed(lean_object* v_backend_151_, lean_object* v_root_152_, lean_object* v_path_153_, lean_object* v_a_154_){
_start:
{
lean_object* v_res_155_; 
v_res_155_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(v_backend_151_, v_root_152_, v_path_153_);
return v_res_155_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_owned(lean_object* v_backend_156_, lean_object* v_root_157_, lean_object* v_known_158_, lean_object* v_path_159_){
_start:
{
lean_object* v___x_161_; uint8_t v___x_162_; 
lean_inc_ref(v_path_159_);
lean_inc_ref(v_root_157_);
v___x_161_ = l_System_FilePath_join(v_root_157_, v_path_159_);
v___x_162_ = l_System_FilePath_pathExists(v___x_161_);
lean_dec_ref(v___x_161_);
if (v___x_162_ == 0)
{
lean_dec_ref(v_path_159_);
lean_dec_ref(v_root_157_);
lean_dec_ref(v_backend_156_);
goto v___jp_163_;
}
else
{
uint8_t v___x_167_; 
v___x_167_ = lp_leanfran_x2dcpp_Std_DHashMap_Internal_Raw_u2080_contains___at___00Leanfran_Embed_Scan_late_spec__2___redArg(v_known_158_, v_path_159_);
if (v___x_167_ == 0)
{
lean_object* v___x_168_; 
v___x_168_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_generated(v_backend_156_, v_root_157_, v_path_159_);
return v___x_168_;
}
else
{
lean_dec_ref(v_path_159_);
lean_dec_ref(v_root_157_);
lean_dec_ref(v_backend_156_);
goto v___jp_163_;
}
}
v___jp_163_:
{
uint8_t v___x_164_; lean_object* v___x_165_; lean_object* v___x_166_; 
v___x_164_ = 1;
v___x_165_ = lean_box(v___x_164_);
v___x_166_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_166_, 0, v___x_165_);
return v___x_166_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_owned___boxed(lean_object* v_backend_169_, lean_object* v_root_170_, lean_object* v_known_171_, lean_object* v_path_172_, lean_object* v_a_173_){
_start:
{
lean_object* v_res_174_; 
v_res_174_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_owned(v_backend_169_, v_root_170_, v_known_171_, v_path_172_);
lean_dec_ref(v_known_171_);
return v_res_174_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorIdx(lean_object* v_x_175_){
_start:
{
switch(lean_obj_tag(v_x_175_))
{
case 0:
{
lean_object* v___x_176_; 
v___x_176_ = lean_unsigned_to_nat(0u);
return v___x_176_;
}
case 1:
{
lean_object* v___x_177_; 
v___x_177_ = lean_unsigned_to_nat(1u);
return v___x_177_;
}
default: 
{
lean_object* v___x_178_; 
v___x_178_ = lean_unsigned_to_nat(2u);
return v___x_178_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorIdx___boxed(lean_object* v_x_179_){
_start:
{
lean_object* v_res_180_; 
v_res_180_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorIdx(v_x_179_);
lean_dec_ref(v_x_179_);
return v_res_180_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(lean_object* v_t_181_, lean_object* v_k_182_){
_start:
{
if (lean_obj_tag(v_t_181_) == 1)
{
lean_object* v_dest_183_; lean_object* v_backup_184_; lean_object* v___x_185_; 
v_dest_183_ = lean_ctor_get(v_t_181_, 0);
lean_inc_ref(v_dest_183_);
v_backup_184_ = lean_ctor_get(v_t_181_, 1);
lean_inc_ref(v_backup_184_);
lean_dec_ref_known(v_t_181_, 2);
v___x_185_ = lean_apply_2(v_k_182_, v_dest_183_, v_backup_184_);
return v___x_185_;
}
else
{
lean_object* v_dest_186_; lean_object* v___x_187_; 
v_dest_186_ = lean_ctor_get(v_t_181_, 0);
lean_inc_ref(v_dest_186_);
lean_dec_ref(v_t_181_);
v___x_187_ = lean_apply_1(v_k_182_, v_dest_186_);
return v___x_187_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim(lean_object* v_motive_188_, lean_object* v_ctorIdx_189_, lean_object* v_t_190_, lean_object* v_h_191_, lean_object* v_k_192_){
_start:
{
lean_object* v___x_193_; 
v___x_193_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_190_, v_k_192_);
return v___x_193_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___boxed(lean_object* v_motive_194_, lean_object* v_ctorIdx_195_, lean_object* v_t_196_, lean_object* v_h_197_, lean_object* v_k_198_){
_start:
{
lean_object* v_res_199_; 
v_res_199_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim(v_motive_194_, v_ctorIdx_195_, v_t_196_, v_h_197_, v_k_198_);
lean_dec(v_ctorIdx_195_);
return v_res_199_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_created_elim___redArg(lean_object* v_t_200_, lean_object* v_created_201_){
_start:
{
lean_object* v___x_202_; 
v___x_202_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_200_, v_created_201_);
return v___x_202_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_created_elim(lean_object* v_motive_203_, lean_object* v_t_204_, lean_object* v_h_205_, lean_object* v_created_206_){
_start:
{
lean_object* v___x_207_; 
v___x_207_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_204_, v_created_206_);
return v___x_207_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_saved_elim___redArg(lean_object* v_t_208_, lean_object* v_saved_209_){
_start:
{
lean_object* v___x_210_; 
v___x_210_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_208_, v_saved_209_);
return v___x_210_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_saved_elim(lean_object* v_motive_211_, lean_object* v_t_212_, lean_object* v_h_213_, lean_object* v_saved_214_){
_start:
{
lean_object* v___x_215_; 
v___x_215_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_212_, v_saved_214_);
return v___x_215_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_directory_elim___redArg(lean_object* v_t_216_, lean_object* v_directory_217_){
_start:
{
lean_object* v___x_218_; 
v___x_218_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_216_, v_directory_217_);
return v___x_218_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_directory_elim(lean_object* v_motive_219_, lean_object* v_t_220_, lean_object* v_h_221_, lean_object* v_directory_222_){
_start:
{
lean_object* v___x_223_; 
v___x_223_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_Action_ctorElim___redArg(v_t_220_, v_directory_222_);
return v___x_223_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo(lean_object* v_x_224_){
_start:
{
switch(lean_obj_tag(v_x_224_))
{
case 0:
{
lean_object* v_dest_226_; lean_object* v___x_227_; 
v_dest_226_ = lean_ctor_get(v_x_224_, 0);
v___x_227_ = lean_io_remove_file(v_dest_226_);
return v___x_227_;
}
case 1:
{
lean_object* v_dest_228_; lean_object* v_backup_229_; lean_object* v___x_230_; 
v_dest_228_ = lean_ctor_get(v_x_224_, 0);
v_backup_229_ = lean_ctor_get(v_x_224_, 1);
v___x_230_ = lean_io_rename(v_backup_229_, v_dest_228_);
return v___x_230_;
}
default: 
{
lean_object* v_dir_231_; lean_object* v___x_232_; 
v_dir_231_ = lean_ctor_get(v_x_224_, 0);
v___x_232_ = lean_io_remove_dir(v_dir_231_);
return v___x_232_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo___boxed(lean_object* v_x_233_, lean_object* v_a_234_){
_start:
{
lean_object* v_res_235_; 
v_res_235_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo(v_x_233_);
lean_dec_ref(v_x_233_);
return v_res_235_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune(lean_object* v_root_236_, lean_object* v_dir_237_){
_start:
{
uint8_t v___x_242_; 
v___x_242_ = lean_string_dec_eq(v_dir_237_, v_root_236_);
if (v___x_242_ == 0)
{
lean_object* v___x_243_; lean_object* v___x_244_; uint8_t v___x_245_; 
v___x_243_ = lean_string_length(v_dir_237_);
v___x_244_ = lean_string_length(v_root_236_);
v___x_245_ = lean_nat_dec_le(v___x_243_, v___x_244_);
if (v___x_245_ == 0)
{
uint8_t v___x_246_; 
v___x_246_ = l_System_FilePath_isDir(v_dir_237_);
if (v___x_246_ == 0)
{
lean_object* v___x_247_; lean_object* v___x_248_; 
lean_dec_ref(v_dir_237_);
v___x_247_ = lean_box(0);
v___x_248_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_248_, 0, v___x_247_);
return v___x_248_;
}
else
{
lean_object* v___x_249_; 
v___x_249_ = lean_io_read_dir(v_dir_237_);
if (lean_obj_tag(v___x_249_) == 0)
{
lean_object* v_a_250_; lean_object* v___x_252_; uint8_t v_isShared_253_; uint8_t v_isSharedCheck_274_; 
v_a_250_ = lean_ctor_get(v___x_249_, 0);
v_isSharedCheck_274_ = !lean_is_exclusive(v___x_249_);
if (v_isSharedCheck_274_ == 0)
{
v___x_252_ = v___x_249_;
v_isShared_253_ = v_isSharedCheck_274_;
goto v_resetjp_251_;
}
else
{
lean_inc(v_a_250_);
lean_dec(v___x_249_);
v___x_252_ = lean_box(0);
v_isShared_253_ = v_isSharedCheck_274_;
goto v_resetjp_251_;
}
v_resetjp_251_:
{
lean_object* v___x_254_; lean_object* v___x_255_; uint8_t v___x_256_; 
v___x_254_ = lean_array_get_size(v_a_250_);
lean_dec(v_a_250_);
v___x_255_ = lean_unsigned_to_nat(0u);
v___x_256_ = lean_nat_dec_eq(v___x_254_, v___x_255_);
if (v___x_256_ == 0)
{
lean_object* v___x_257_; lean_object* v___x_259_; 
lean_dec_ref(v_dir_237_);
v___x_257_ = lean_box(0);
if (v_isShared_253_ == 0)
{
lean_ctor_set(v___x_252_, 0, v___x_257_);
v___x_259_ = v___x_252_;
goto v_reusejp_258_;
}
else
{
lean_object* v_reuseFailAlloc_260_; 
v_reuseFailAlloc_260_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_260_, 0, v___x_257_);
v___x_259_ = v_reuseFailAlloc_260_;
goto v_reusejp_258_;
}
v_reusejp_258_:
{
return v___x_259_;
}
}
else
{
lean_object* v___x_261_; 
lean_del_object(v___x_252_);
v___x_261_ = lean_io_remove_dir(v_dir_237_);
if (lean_obj_tag(v___x_261_) == 0)
{
lean_object* v___x_263_; uint8_t v_isShared_264_; uint8_t v_isSharedCheck_272_; 
v_isSharedCheck_272_ = !lean_is_exclusive(v___x_261_);
if (v_isSharedCheck_272_ == 0)
{
lean_object* v_unused_273_; 
v_unused_273_ = lean_ctor_get(v___x_261_, 0);
lean_dec(v_unused_273_);
v___x_263_ = v___x_261_;
v_isShared_264_ = v_isSharedCheck_272_;
goto v_resetjp_262_;
}
else
{
lean_dec(v___x_261_);
v___x_263_ = lean_box(0);
v_isShared_264_ = v_isSharedCheck_272_;
goto v_resetjp_262_;
}
v_resetjp_262_:
{
lean_object* v___x_265_; 
v___x_265_ = l_System_FilePath_parent(v_dir_237_);
if (lean_obj_tag(v___x_265_) == 1)
{
lean_object* v_val_266_; 
lean_del_object(v___x_263_);
v_val_266_ = lean_ctor_get(v___x_265_, 0);
lean_inc(v_val_266_);
lean_dec_ref_known(v___x_265_, 1);
v_dir_237_ = v_val_266_;
goto _start;
}
else
{
lean_object* v___x_268_; lean_object* v___x_270_; 
lean_dec(v___x_265_);
v___x_268_ = lean_box(0);
if (v_isShared_264_ == 0)
{
lean_ctor_set(v___x_263_, 0, v___x_268_);
v___x_270_ = v___x_263_;
goto v_reusejp_269_;
}
else
{
lean_object* v_reuseFailAlloc_271_; 
v_reuseFailAlloc_271_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_271_, 0, v___x_268_);
v___x_270_ = v_reuseFailAlloc_271_;
goto v_reusejp_269_;
}
v_reusejp_269_:
{
return v___x_270_;
}
}
}
}
else
{
lean_dec_ref(v_dir_237_);
return v___x_261_;
}
}
}
}
else
{
lean_object* v_a_275_; lean_object* v___x_277_; uint8_t v_isShared_278_; uint8_t v_isSharedCheck_282_; 
lean_dec_ref(v_dir_237_);
v_a_275_ = lean_ctor_get(v___x_249_, 0);
v_isSharedCheck_282_ = !lean_is_exclusive(v___x_249_);
if (v_isSharedCheck_282_ == 0)
{
v___x_277_ = v___x_249_;
v_isShared_278_ = v_isSharedCheck_282_;
goto v_resetjp_276_;
}
else
{
lean_inc(v_a_275_);
lean_dec(v___x_249_);
v___x_277_ = lean_box(0);
v_isShared_278_ = v_isSharedCheck_282_;
goto v_resetjp_276_;
}
v_resetjp_276_:
{
lean_object* v___x_280_; 
if (v_isShared_278_ == 0)
{
v___x_280_ = v___x_277_;
goto v_reusejp_279_;
}
else
{
lean_object* v_reuseFailAlloc_281_; 
v_reuseFailAlloc_281_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_281_, 0, v_a_275_);
v___x_280_ = v_reuseFailAlloc_281_;
goto v_reusejp_279_;
}
v_reusejp_279_:
{
return v___x_280_;
}
}
}
}
}
else
{
lean_dec_ref(v_dir_237_);
goto v___jp_239_;
}
}
else
{
lean_dec_ref(v_dir_237_);
goto v___jp_239_;
}
v___jp_239_:
{
lean_object* v___x_240_; lean_object* v___x_241_; 
v___x_240_ = lean_box(0);
v___x_241_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_241_, 0, v___x_240_);
return v___x_241_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune___boxed(lean_object* v_root_283_, lean_object* v_dir_284_, lean_object* v_a_285_){
_start:
{
lean_object* v_res_286_; 
v_res_286_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune(v_root_283_, v_dir_284_);
lean_dec_ref(v_root_283_);
return v_res_286_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_changed(lean_object* v_root_287_, lean_object* v_placement_288_){
_start:
{
lean_object* v_path_290_; lean_object* v_content_291_; lean_object* v_dest_292_; lean_object* v___x_293_; 
v_path_290_ = lean_ctor_get(v_placement_288_, 0);
lean_inc_ref(v_path_290_);
v_content_291_ = lean_ctor_get(v_placement_288_, 1);
lean_inc_ref(v_content_291_);
lean_dec_ref(v_placement_288_);
v_dest_292_ = l_System_FilePath_join(v_root_287_, v_path_290_);
v___x_293_ = l_IO_FS_readBinFile(v_dest_292_);
lean_dec_ref(v_dest_292_);
if (lean_obj_tag(v___x_293_) == 0)
{
lean_object* v_a_294_; lean_object* v___x_295_; 
v_a_294_ = lean_ctor_get(v___x_293_, 0);
lean_inc(v_a_294_);
lean_dec_ref_known(v___x_293_, 1);
v___x_295_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(v_content_291_);
if (lean_obj_tag(v___x_295_) == 0)
{
lean_object* v_a_296_; lean_object* v___x_298_; uint8_t v_isShared_299_; uint8_t v_isSharedCheck_311_; 
v_a_296_ = lean_ctor_get(v___x_295_, 0);
v_isSharedCheck_311_ = !lean_is_exclusive(v___x_295_);
if (v_isSharedCheck_311_ == 0)
{
v___x_298_ = v___x_295_;
v_isShared_299_ = v_isSharedCheck_311_;
goto v_resetjp_297_;
}
else
{
lean_inc(v_a_296_);
lean_dec(v___x_295_);
v___x_298_ = lean_box(0);
v_isShared_299_ = v_isSharedCheck_311_;
goto v_resetjp_297_;
}
v_resetjp_297_:
{
uint8_t v___x_300_; 
v___x_300_ = lean_sarray_dec_eq(v_a_294_, v_a_296_);
lean_dec(v_a_296_);
lean_dec(v_a_294_);
if (v___x_300_ == 0)
{
uint8_t v___x_301_; lean_object* v___x_302_; lean_object* v___x_304_; 
v___x_301_ = 1;
v___x_302_ = lean_box(v___x_301_);
if (v_isShared_299_ == 0)
{
lean_ctor_set(v___x_298_, 0, v___x_302_);
v___x_304_ = v___x_298_;
goto v_reusejp_303_;
}
else
{
lean_object* v_reuseFailAlloc_305_; 
v_reuseFailAlloc_305_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_305_, 0, v___x_302_);
v___x_304_ = v_reuseFailAlloc_305_;
goto v_reusejp_303_;
}
v_reusejp_303_:
{
return v___x_304_;
}
}
else
{
uint8_t v___x_306_; lean_object* v___x_307_; lean_object* v___x_309_; 
v___x_306_ = 0;
v___x_307_ = lean_box(v___x_306_);
if (v_isShared_299_ == 0)
{
lean_ctor_set(v___x_298_, 0, v___x_307_);
v___x_309_ = v___x_298_;
goto v_reusejp_308_;
}
else
{
lean_object* v_reuseFailAlloc_310_; 
v_reuseFailAlloc_310_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_310_, 0, v___x_307_);
v___x_309_ = v_reuseFailAlloc_310_;
goto v_reusejp_308_;
}
v_reusejp_308_:
{
return v___x_309_;
}
}
}
}
else
{
lean_object* v_a_312_; lean_object* v___x_314_; uint8_t v_isShared_315_; uint8_t v_isSharedCheck_319_; 
lean_dec(v_a_294_);
v_a_312_ = lean_ctor_get(v___x_295_, 0);
v_isSharedCheck_319_ = !lean_is_exclusive(v___x_295_);
if (v_isSharedCheck_319_ == 0)
{
v___x_314_ = v___x_295_;
v_isShared_315_ = v_isSharedCheck_319_;
goto v_resetjp_313_;
}
else
{
lean_inc(v_a_312_);
lean_dec(v___x_295_);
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
else
{
lean_object* v___x_321_; uint8_t v_isShared_322_; uint8_t v_isSharedCheck_328_; 
lean_dec_ref(v_content_291_);
v_isSharedCheck_328_ = !lean_is_exclusive(v___x_293_);
if (v_isSharedCheck_328_ == 0)
{
lean_object* v_unused_329_; 
v_unused_329_ = lean_ctor_get(v___x_293_, 0);
lean_dec(v_unused_329_);
v___x_321_ = v___x_293_;
v_isShared_322_ = v_isSharedCheck_328_;
goto v_resetjp_320_;
}
else
{
lean_dec(v___x_293_);
v___x_321_ = lean_box(0);
v_isShared_322_ = v_isSharedCheck_328_;
goto v_resetjp_320_;
}
v_resetjp_320_:
{
uint8_t v___x_323_; lean_object* v___x_324_; lean_object* v___x_326_; 
v___x_323_ = 1;
v___x_324_ = lean_box(v___x_323_);
if (v_isShared_322_ == 0)
{
lean_ctor_set_tag(v___x_321_, 0);
lean_ctor_set(v___x_321_, 0, v___x_324_);
v___x_326_ = v___x_321_;
goto v_reusejp_325_;
}
else
{
lean_object* v_reuseFailAlloc_327_; 
v_reuseFailAlloc_327_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_327_, 0, v___x_324_);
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
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_changed___boxed(lean_object* v_root_330_, lean_object* v_placement_331_, lean_object* v_a_332_){
_start:
{
lean_object* v_res_333_; 
v_res_333_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_changed(v_root_330_, v_placement_331_);
return v_res_333_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(lean_object* v_actions_334_, lean_object* v_dir_335_){
_start:
{
uint8_t v___x_351_; 
v___x_351_ = l_System_FilePath_isDir(v_dir_335_);
if (v___x_351_ == 0)
{
lean_object* v___x_352_; 
lean_inc_ref(v_dir_335_);
v___x_352_ = l_System_FilePath_parent(v_dir_335_);
if (lean_obj_tag(v___x_352_) == 1)
{
lean_object* v_val_353_; lean_object* v___x_354_; 
v_val_353_ = lean_ctor_get(v___x_352_, 0);
lean_inc(v_val_353_);
lean_dec_ref_known(v___x_352_, 1);
v___x_354_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(v_actions_334_, v_val_353_);
if (lean_obj_tag(v___x_354_) == 0)
{
lean_dec_ref_known(v___x_354_, 1);
goto v___jp_337_;
}
else
{
lean_dec_ref(v_dir_335_);
return v___x_354_;
}
}
else
{
lean_dec(v___x_352_);
goto v___jp_337_;
}
}
else
{
lean_object* v___x_355_; lean_object* v___x_356_; 
lean_dec_ref(v_dir_335_);
v___x_355_ = lean_box(0);
v___x_356_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_356_, 0, v___x_355_);
return v___x_356_;
}
v___jp_337_:
{
lean_object* v___x_338_; 
v___x_338_ = lean_io_create_dir(v_dir_335_);
if (lean_obj_tag(v___x_338_) == 0)
{
lean_object* v___x_340_; uint8_t v_isShared_341_; uint8_t v_isSharedCheck_349_; 
v_isSharedCheck_349_ = !lean_is_exclusive(v___x_338_);
if (v_isSharedCheck_349_ == 0)
{
lean_object* v_unused_350_; 
v_unused_350_ = lean_ctor_get(v___x_338_, 0);
lean_dec(v_unused_350_);
v___x_340_ = v___x_338_;
v_isShared_341_ = v_isSharedCheck_349_;
goto v_resetjp_339_;
}
else
{
lean_dec(v___x_338_);
v___x_340_ = lean_box(0);
v_isShared_341_ = v_isSharedCheck_349_;
goto v_resetjp_339_;
}
v_resetjp_339_:
{
lean_object* v___x_342_; lean_object* v___x_343_; lean_object* v___x_344_; lean_object* v___x_345_; lean_object* v___x_347_; 
v___x_342_ = lean_st_ref_take(v_actions_334_);
v___x_343_ = lean_alloc_ctor(2, 1, 0);
lean_ctor_set(v___x_343_, 0, v_dir_335_);
v___x_344_ = lean_array_push(v___x_342_, v___x_343_);
v___x_345_ = lean_st_ref_put(v_actions_334_, v___x_344_);
if (v_isShared_341_ == 0)
{
lean_ctor_set(v___x_340_, 0, v___x_345_);
v___x_347_ = v___x_340_;
goto v_reusejp_346_;
}
else
{
lean_object* v_reuseFailAlloc_348_; 
v_reuseFailAlloc_348_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_348_, 0, v___x_345_);
v___x_347_ = v_reuseFailAlloc_348_;
goto v_reusejp_346_;
}
v_reusejp_346_:
{
return v___x_347_;
}
}
}
else
{
lean_dec_ref(v_dir_335_);
return v___x_338_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir___boxed(lean_object* v_actions_357_, lean_object* v_dir_358_, lean_object* v_a_359_){
_start:
{
lean_object* v_res_360_; 
v_res_360_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(v_actions_357_, v_dir_358_);
lean_dec(v_actions_357_);
return v_res_360_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2(lean_object* v_as_361_, size_t v_sz_362_, size_t v_i_363_, lean_object* v_b_364_){
_start:
{
lean_object* v_a_367_; uint8_t v___x_371_; 
v___x_371_ = lean_usize_dec_lt(v_i_363_, v_sz_362_);
if (v___x_371_ == 0)
{
lean_object* v___x_372_; 
v___x_372_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_372_, 0, v_b_364_);
return v___x_372_;
}
else
{
lean_object* v___x_373_; lean_object* v_a_374_; lean_object* v___x_375_; 
v___x_373_ = lean_box(0);
v_a_374_ = lean_array_uget_borrowed(v_as_361_, v_i_363_);
v___x_375_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_undo(v_a_374_);
if (lean_obj_tag(v___x_375_) == 0)
{
if (lean_obj_tag(v___x_375_) == 0)
{
lean_dec_ref_known(v___x_375_, 1);
v_a_367_ = v___x_373_;
goto v___jp_366_;
}
else
{
return v___x_375_;
}
}
else
{
lean_dec_ref_known(v___x_375_, 1);
v_a_367_ = v___x_373_;
goto v___jp_366_;
}
}
v___jp_366_:
{
size_t v___x_368_; size_t v___x_369_; 
v___x_368_ = ((size_t)1ULL);
v___x_369_ = lean_usize_add(v_i_363_, v___x_368_);
v_i_363_ = v___x_369_;
v_b_364_ = v_a_367_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2___boxed(lean_object* v_as_376_, lean_object* v_sz_377_, lean_object* v_i_378_, lean_object* v_b_379_, lean_object* v___y_380_){
_start:
{
size_t v_sz_boxed_381_; size_t v_i_boxed_382_; lean_object* v_res_383_; 
v_sz_boxed_381_ = lean_unbox_usize(v_sz_377_);
lean_dec(v_sz_377_);
v_i_boxed_382_ = lean_unbox_usize(v_i_378_);
lean_dec(v_i_378_);
v_res_383_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2(v_as_376_, v_sz_boxed_381_, v_i_boxed_382_, v_b_379_);
lean_dec_ref(v_as_376_);
return v_res_383_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3(lean_object* v_root_388_, lean_object* v_val_389_, uint32_t v_val_390_, lean_object* v_as_391_, size_t v_sz_392_, size_t v_i_393_, lean_object* v_b_394_){
_start:
{
uint8_t v___x_396_; 
v___x_396_ = lean_usize_dec_lt(v_i_393_, v_sz_392_);
if (v___x_396_ == 0)
{
lean_object* v___x_397_; 
lean_dec_ref(v_root_388_);
v___x_397_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_397_, 0, v_b_394_);
return v___x_397_;
}
else
{
lean_object* v_a_398_; lean_object* v_path_399_; lean_object* v_content_400_; lean_object* v___x_402_; uint8_t v_isShared_403_; uint8_t v_isSharedCheck_483_; 
v_a_398_ = lean_array_uget(v_as_391_, v_i_393_);
v_path_399_ = lean_ctor_get(v_a_398_, 0);
v_content_400_ = lean_ctor_get(v_a_398_, 1);
v_isSharedCheck_483_ = !lean_is_exclusive(v_a_398_);
if (v_isSharedCheck_483_ == 0)
{
v___x_402_ = v_a_398_;
v_isShared_403_ = v_isSharedCheck_483_;
goto v_resetjp_401_;
}
else
{
lean_inc(v_content_400_);
lean_inc(v_path_399_);
lean_dec(v_a_398_);
v___x_402_ = lean_box(0);
v_isShared_403_ = v_isSharedCheck_483_;
goto v_resetjp_401_;
}
v_resetjp_401_:
{
lean_object* v___x_404_; lean_object* v___x_405_; lean_object* v___y_422_; lean_object* v___y_423_; lean_object* v___y_464_; lean_object* v___x_481_; 
v___x_404_ = lean_box(0);
lean_inc_ref(v_root_388_);
v___x_405_ = l_System_FilePath_join(v_root_388_, v_path_399_);
lean_inc_ref(v___x_405_);
v___x_481_ = l_System_FilePath_parent(v___x_405_);
if (lean_obj_tag(v___x_481_) == 0)
{
lean_inc_ref(v_root_388_);
v___y_464_ = v_root_388_;
goto v___jp_463_;
}
else
{
lean_object* v_val_482_; 
v_val_482_ = lean_ctor_get(v___x_481_, 0);
lean_inc(v_val_482_);
lean_dec_ref_known(v___x_481_, 1);
v___y_464_ = v_val_482_;
goto v___jp_463_;
}
v___jp_406_:
{
lean_object* v___x_407_; 
v___x_407_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(v_content_400_);
if (lean_obj_tag(v___x_407_) == 0)
{
lean_object* v_a_408_; lean_object* v___x_409_; 
v_a_408_ = lean_ctor_get(v___x_407_, 0);
lean_inc(v_a_408_);
lean_dec_ref_known(v___x_407_, 1);
v___x_409_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(v___x_405_, v_a_408_);
lean_dec(v_a_408_);
if (lean_obj_tag(v___x_409_) == 0)
{
size_t v___x_410_; size_t v___x_411_; 
lean_dec_ref_known(v___x_409_, 1);
v___x_410_ = ((size_t)1ULL);
v___x_411_ = lean_usize_add(v_i_393_, v___x_410_);
v_i_393_ = v___x_411_;
v_b_394_ = v___x_404_;
goto _start;
}
else
{
lean_dec_ref(v_root_388_);
return v___x_409_;
}
}
else
{
lean_object* v_a_413_; lean_object* v___x_415_; uint8_t v_isShared_416_; uint8_t v_isSharedCheck_420_; 
lean_dec_ref(v___x_405_);
lean_dec_ref(v_root_388_);
v_a_413_ = lean_ctor_get(v___x_407_, 0);
v_isSharedCheck_420_ = !lean_is_exclusive(v___x_407_);
if (v_isSharedCheck_420_ == 0)
{
v___x_415_ = v___x_407_;
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
else
{
lean_inc(v_a_413_);
lean_dec(v___x_407_);
v___x_415_ = lean_box(0);
v_isShared_416_ = v_isSharedCheck_420_;
goto v_resetjp_414_;
}
v_resetjp_414_:
{
lean_object* v___x_418_; 
if (v_isShared_416_ == 0)
{
v___x_418_ = v___x_415_;
goto v_reusejp_417_;
}
else
{
lean_object* v_reuseFailAlloc_419_; 
v_reuseFailAlloc_419_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_419_, 0, v_a_413_);
v___x_418_ = v_reuseFailAlloc_419_;
goto v_reusejp_417_;
}
v_reusejp_417_:
{
return v___x_418_;
}
}
}
}
v___jp_421_:
{
lean_object* v___x_424_; lean_object* v___x_425_; lean_object* v___x_426_; lean_object* v___x_427_; lean_object* v___x_428_; lean_object* v___x_429_; lean_object* v___x_430_; lean_object* v___x_431_; lean_object* v___x_432_; lean_object* v___x_433_; lean_object* v___x_434_; lean_object* v___x_435_; lean_object* v___x_436_; 
v___x_424_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0));
v___x_425_ = lean_uint32_to_nat(v_val_390_);
v___x_426_ = l_Nat_reprFast(v___x_425_);
v___x_427_ = lean_string_append(v___x_424_, v___x_426_);
lean_dec_ref(v___x_426_);
v___x_428_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1));
v___x_429_ = lean_string_append(v___x_427_, v___x_428_);
v___x_430_ = lean_array_get_size(v___y_422_);
lean_dec_ref(v___y_422_);
v___x_431_ = l_Nat_reprFast(v___x_430_);
v___x_432_ = lean_string_append(v___x_429_, v___x_431_);
lean_dec_ref(v___x_431_);
v___x_433_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2));
v___x_434_ = lean_string_append(v___x_432_, v___x_433_);
v___x_435_ = l_System_FilePath_join(v___y_423_, v___x_434_);
v___x_436_ = lean_io_symlink_metadata(v___x_435_);
if (lean_obj_tag(v___x_436_) == 0)
{
lean_object* v___x_438_; uint8_t v_isShared_439_; uint8_t v_isSharedCheck_446_; 
lean_dec_ref(v___x_405_);
lean_del_object(v___x_402_);
lean_dec_ref(v_content_400_);
lean_dec_ref(v_root_388_);
v_isSharedCheck_446_ = !lean_is_exclusive(v___x_436_);
if (v_isSharedCheck_446_ == 0)
{
lean_object* v_unused_447_; 
v_unused_447_ = lean_ctor_get(v___x_436_, 0);
lean_dec(v_unused_447_);
v___x_438_ = v___x_436_;
v_isShared_439_ = v_isSharedCheck_446_;
goto v_resetjp_437_;
}
else
{
lean_dec(v___x_436_);
v___x_438_ = lean_box(0);
v_isShared_439_ = v_isSharedCheck_446_;
goto v_resetjp_437_;
}
v_resetjp_437_:
{
lean_object* v___x_440_; lean_object* v___x_441_; lean_object* v___x_442_; lean_object* v___x_444_; 
v___x_440_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3));
v___x_441_ = lean_string_append(v___x_440_, v___x_435_);
lean_dec_ref(v___x_435_);
v___x_442_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_442_, 0, v___x_441_);
if (v_isShared_439_ == 0)
{
lean_ctor_set_tag(v___x_438_, 1);
lean_ctor_set(v___x_438_, 0, v___x_442_);
v___x_444_ = v___x_438_;
goto v_reusejp_443_;
}
else
{
lean_object* v_reuseFailAlloc_445_; 
v_reuseFailAlloc_445_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_445_, 0, v___x_442_);
v___x_444_ = v_reuseFailAlloc_445_;
goto v_reusejp_443_;
}
v_reusejp_443_:
{
return v___x_444_;
}
}
}
else
{
lean_object* v_a_448_; lean_object* v___x_450_; uint8_t v_isShared_451_; uint8_t v_isSharedCheck_462_; 
v_a_448_ = lean_ctor_get(v___x_436_, 0);
v_isSharedCheck_462_ = !lean_is_exclusive(v___x_436_);
if (v_isSharedCheck_462_ == 0)
{
v___x_450_ = v___x_436_;
v_isShared_451_ = v_isSharedCheck_462_;
goto v_resetjp_449_;
}
else
{
lean_inc(v_a_448_);
lean_dec(v___x_436_);
v___x_450_ = lean_box(0);
v_isShared_451_ = v_isSharedCheck_462_;
goto v_resetjp_449_;
}
v_resetjp_449_:
{
if (lean_obj_tag(v_a_448_) == 11)
{
lean_object* v___x_452_; 
lean_dec_ref_known(v_a_448_, 2);
lean_del_object(v___x_450_);
v___x_452_ = lean_io_rename(v___x_405_, v___x_435_);
if (lean_obj_tag(v___x_452_) == 0)
{
lean_object* v___x_453_; lean_object* v___x_455_; 
lean_dec_ref_known(v___x_452_, 1);
v___x_453_ = lean_st_ref_take(v_val_389_);
lean_inc_ref(v___x_405_);
if (v_isShared_403_ == 0)
{
lean_ctor_set_tag(v___x_402_, 1);
lean_ctor_set(v___x_402_, 1, v___x_435_);
lean_ctor_set(v___x_402_, 0, v___x_405_);
v___x_455_ = v___x_402_;
goto v_reusejp_454_;
}
else
{
lean_object* v_reuseFailAlloc_458_; 
v_reuseFailAlloc_458_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_458_, 0, v___x_405_);
lean_ctor_set(v_reuseFailAlloc_458_, 1, v___x_435_);
v___x_455_ = v_reuseFailAlloc_458_;
goto v_reusejp_454_;
}
v_reusejp_454_:
{
lean_object* v___x_456_; lean_object* v___x_457_; 
v___x_456_ = lean_array_push(v___x_453_, v___x_455_);
v___x_457_ = lean_st_ref_put(v_val_389_, v___x_456_);
goto v___jp_406_;
}
}
else
{
lean_dec_ref(v___x_435_);
lean_del_object(v___x_402_);
if (lean_obj_tag(v___x_452_) == 0)
{
lean_dec_ref_known(v___x_452_, 1);
goto v___jp_406_;
}
else
{
lean_dec_ref(v___x_405_);
lean_dec_ref(v_content_400_);
lean_dec_ref(v_root_388_);
return v___x_452_;
}
}
}
else
{
lean_object* v___x_460_; 
lean_dec_ref(v___x_435_);
lean_dec_ref(v___x_405_);
lean_del_object(v___x_402_);
lean_dec_ref(v_content_400_);
lean_dec_ref(v_root_388_);
if (v_isShared_451_ == 0)
{
v___x_460_ = v___x_450_;
goto v_reusejp_459_;
}
else
{
lean_object* v_reuseFailAlloc_461_; 
v_reuseFailAlloc_461_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_461_, 0, v_a_448_);
v___x_460_ = v_reuseFailAlloc_461_;
goto v_reusejp_459_;
}
v_reusejp_459_:
{
return v___x_460_;
}
}
}
}
}
v___jp_463_:
{
lean_object* v___x_465_; 
v___x_465_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(v_val_389_, v___y_464_);
if (lean_obj_tag(v___x_465_) == 0)
{
lean_object* v___x_467_; uint8_t v_isShared_468_; uint8_t v_isSharedCheck_479_; 
v_isSharedCheck_479_ = !lean_is_exclusive(v___x_465_);
if (v_isSharedCheck_479_ == 0)
{
lean_object* v_unused_480_; 
v_unused_480_ = lean_ctor_get(v___x_465_, 0);
lean_dec(v_unused_480_);
v___x_467_ = v___x_465_;
v_isShared_468_ = v_isSharedCheck_479_;
goto v_resetjp_466_;
}
else
{
lean_dec(v___x_465_);
v___x_467_ = lean_box(0);
v_isShared_468_ = v_isSharedCheck_479_;
goto v_resetjp_466_;
}
v_resetjp_466_:
{
uint8_t v___x_469_; 
v___x_469_ = l_System_FilePath_pathExists(v___x_405_);
if (v___x_469_ == 0)
{
lean_object* v___x_470_; lean_object* v___x_472_; 
lean_del_object(v___x_402_);
v___x_470_ = lean_st_ref_take(v_val_389_);
lean_inc_ref(v___x_405_);
if (v_isShared_468_ == 0)
{
lean_ctor_set(v___x_467_, 0, v___x_405_);
v___x_472_ = v___x_467_;
goto v_reusejp_471_;
}
else
{
lean_object* v_reuseFailAlloc_475_; 
v_reuseFailAlloc_475_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_475_, 0, v___x_405_);
v___x_472_ = v_reuseFailAlloc_475_;
goto v_reusejp_471_;
}
v_reusejp_471_:
{
lean_object* v___x_473_; lean_object* v___x_474_; 
v___x_473_ = lean_array_push(v___x_470_, v___x_472_);
v___x_474_ = lean_st_ref_put(v_val_389_, v___x_473_);
goto v___jp_406_;
}
}
else
{
lean_object* v___x_476_; lean_object* v___x_477_; 
lean_del_object(v___x_467_);
v___x_476_ = lean_st_ref_get(v_val_389_);
lean_inc_ref(v___x_405_);
v___x_477_ = l_System_FilePath_parent(v___x_405_);
if (lean_obj_tag(v___x_477_) == 0)
{
lean_inc_ref(v_root_388_);
v___y_422_ = v___x_476_;
v___y_423_ = v_root_388_;
goto v___jp_421_;
}
else
{
lean_object* v_val_478_; 
v_val_478_ = lean_ctor_get(v___x_477_, 0);
lean_inc(v_val_478_);
lean_dec_ref_known(v___x_477_, 1);
v___y_422_ = v___x_476_;
v___y_423_ = v_val_478_;
goto v___jp_421_;
}
}
}
}
else
{
lean_dec_ref(v___x_405_);
lean_del_object(v___x_402_);
lean_dec_ref(v_content_400_);
lean_dec_ref(v_root_388_);
return v___x_465_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___boxed(lean_object* v_root_484_, lean_object* v_val_485_, lean_object* v_val_486_, lean_object* v_as_487_, lean_object* v_sz_488_, lean_object* v_i_489_, lean_object* v_b_490_, lean_object* v___y_491_){
_start:
{
uint32_t v_val_5454__boxed_492_; size_t v_sz_boxed_493_; size_t v_i_boxed_494_; lean_object* v_res_495_; 
v_val_5454__boxed_492_ = lean_unbox_uint32(v_val_486_);
lean_dec(v_val_486_);
v_sz_boxed_493_ = lean_unbox_usize(v_sz_488_);
lean_dec(v_sz_488_);
v_i_boxed_494_ = lean_unbox_usize(v_i_489_);
lean_dec(v_i_489_);
v_res_495_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3(v_root_484_, v_val_485_, v_val_5454__boxed_492_, v_as_487_, v_sz_boxed_493_, v_i_boxed_494_, v_b_490_);
lean_dec_ref(v_as_487_);
lean_dec(v_val_485_);
return v_res_495_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3(lean_object* v_root_496_, lean_object* v_val_497_, uint32_t v_val_498_, lean_object* v_as_499_, size_t v_sz_500_, size_t v_i_501_, lean_object* v_b_502_){
_start:
{
uint8_t v___x_504_; 
v___x_504_ = lean_usize_dec_lt(v_i_501_, v_sz_500_);
if (v___x_504_ == 0)
{
lean_object* v___x_505_; 
lean_dec_ref(v_root_496_);
v___x_505_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_505_, 0, v_b_502_);
return v___x_505_;
}
else
{
lean_object* v_a_506_; lean_object* v_path_507_; lean_object* v_content_508_; lean_object* v___x_510_; uint8_t v_isShared_511_; uint8_t v_isSharedCheck_591_; 
v_a_506_ = lean_array_uget(v_as_499_, v_i_501_);
v_path_507_ = lean_ctor_get(v_a_506_, 0);
v_content_508_ = lean_ctor_get(v_a_506_, 1);
v_isSharedCheck_591_ = !lean_is_exclusive(v_a_506_);
if (v_isSharedCheck_591_ == 0)
{
v___x_510_ = v_a_506_;
v_isShared_511_ = v_isSharedCheck_591_;
goto v_resetjp_509_;
}
else
{
lean_inc(v_content_508_);
lean_inc(v_path_507_);
lean_dec(v_a_506_);
v___x_510_ = lean_box(0);
v_isShared_511_ = v_isSharedCheck_591_;
goto v_resetjp_509_;
}
v_resetjp_509_:
{
lean_object* v___x_512_; lean_object* v___x_513_; lean_object* v___y_530_; lean_object* v___y_531_; lean_object* v___y_572_; lean_object* v___x_589_; 
v___x_512_ = lean_box(0);
lean_inc_ref(v_root_496_);
v___x_513_ = l_System_FilePath_join(v_root_496_, v_path_507_);
lean_inc_ref(v___x_513_);
v___x_589_ = l_System_FilePath_parent(v___x_513_);
if (lean_obj_tag(v___x_589_) == 0)
{
lean_inc_ref(v_root_496_);
v___y_572_ = v_root_496_;
goto v___jp_571_;
}
else
{
lean_object* v_val_590_; 
v_val_590_ = lean_ctor_get(v___x_589_, 0);
lean_inc(v_val_590_);
lean_dec_ref_known(v___x_589_, 1);
v___y_572_ = v_val_590_;
goto v___jp_571_;
}
v___jp_514_:
{
lean_object* v___x_515_; 
v___x_515_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(v_content_508_);
if (lean_obj_tag(v___x_515_) == 0)
{
lean_object* v_a_516_; lean_object* v___x_517_; 
v_a_516_ = lean_ctor_get(v___x_515_, 0);
lean_inc(v_a_516_);
lean_dec_ref_known(v___x_515_, 1);
v___x_517_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(v___x_513_, v_a_516_);
lean_dec(v_a_516_);
if (lean_obj_tag(v___x_517_) == 0)
{
size_t v___x_518_; size_t v___x_519_; lean_object* v___x_520_; 
lean_dec_ref_known(v___x_517_, 1);
v___x_518_ = ((size_t)1ULL);
v___x_519_ = lean_usize_add(v_i_501_, v___x_518_);
v___x_520_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3(v_root_496_, v_val_497_, v_val_498_, v_as_499_, v_sz_500_, v___x_519_, v___x_512_);
return v___x_520_;
}
else
{
lean_dec_ref(v_root_496_);
return v___x_517_;
}
}
else
{
lean_object* v_a_521_; lean_object* v___x_523_; uint8_t v_isShared_524_; uint8_t v_isSharedCheck_528_; 
lean_dec_ref(v___x_513_);
lean_dec_ref(v_root_496_);
v_a_521_ = lean_ctor_get(v___x_515_, 0);
v_isSharedCheck_528_ = !lean_is_exclusive(v___x_515_);
if (v_isSharedCheck_528_ == 0)
{
v___x_523_ = v___x_515_;
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
else
{
lean_inc(v_a_521_);
lean_dec(v___x_515_);
v___x_523_ = lean_box(0);
v_isShared_524_ = v_isSharedCheck_528_;
goto v_resetjp_522_;
}
v_resetjp_522_:
{
lean_object* v___x_526_; 
if (v_isShared_524_ == 0)
{
v___x_526_ = v___x_523_;
goto v_reusejp_525_;
}
else
{
lean_object* v_reuseFailAlloc_527_; 
v_reuseFailAlloc_527_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_527_, 0, v_a_521_);
v___x_526_ = v_reuseFailAlloc_527_;
goto v_reusejp_525_;
}
v_reusejp_525_:
{
return v___x_526_;
}
}
}
}
v___jp_529_:
{
lean_object* v___x_532_; lean_object* v___x_533_; lean_object* v___x_534_; lean_object* v___x_535_; lean_object* v___x_536_; lean_object* v___x_537_; lean_object* v___x_538_; lean_object* v___x_539_; lean_object* v___x_540_; lean_object* v___x_541_; lean_object* v___x_542_; lean_object* v___x_543_; lean_object* v___x_544_; 
v___x_532_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0));
v___x_533_ = lean_uint32_to_nat(v_val_498_);
v___x_534_ = l_Nat_reprFast(v___x_533_);
v___x_535_ = lean_string_append(v___x_532_, v___x_534_);
lean_dec_ref(v___x_534_);
v___x_536_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1));
v___x_537_ = lean_string_append(v___x_535_, v___x_536_);
v___x_538_ = lean_array_get_size(v___y_530_);
lean_dec_ref(v___y_530_);
v___x_539_ = l_Nat_reprFast(v___x_538_);
v___x_540_ = lean_string_append(v___x_537_, v___x_539_);
lean_dec_ref(v___x_539_);
v___x_541_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2));
v___x_542_ = lean_string_append(v___x_540_, v___x_541_);
v___x_543_ = l_System_FilePath_join(v___y_531_, v___x_542_);
v___x_544_ = lean_io_symlink_metadata(v___x_543_);
if (lean_obj_tag(v___x_544_) == 0)
{
lean_object* v___x_546_; uint8_t v_isShared_547_; uint8_t v_isSharedCheck_554_; 
lean_dec_ref(v___x_513_);
lean_del_object(v___x_510_);
lean_dec_ref(v_content_508_);
lean_dec_ref(v_root_496_);
v_isSharedCheck_554_ = !lean_is_exclusive(v___x_544_);
if (v_isSharedCheck_554_ == 0)
{
lean_object* v_unused_555_; 
v_unused_555_ = lean_ctor_get(v___x_544_, 0);
lean_dec(v_unused_555_);
v___x_546_ = v___x_544_;
v_isShared_547_ = v_isSharedCheck_554_;
goto v_resetjp_545_;
}
else
{
lean_dec(v___x_544_);
v___x_546_ = lean_box(0);
v_isShared_547_ = v_isSharedCheck_554_;
goto v_resetjp_545_;
}
v_resetjp_545_:
{
lean_object* v___x_548_; lean_object* v___x_549_; lean_object* v___x_550_; lean_object* v___x_552_; 
v___x_548_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3));
v___x_549_ = lean_string_append(v___x_548_, v___x_543_);
lean_dec_ref(v___x_543_);
v___x_550_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_550_, 0, v___x_549_);
if (v_isShared_547_ == 0)
{
lean_ctor_set_tag(v___x_546_, 1);
lean_ctor_set(v___x_546_, 0, v___x_550_);
v___x_552_ = v___x_546_;
goto v_reusejp_551_;
}
else
{
lean_object* v_reuseFailAlloc_553_; 
v_reuseFailAlloc_553_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_553_, 0, v___x_550_);
v___x_552_ = v_reuseFailAlloc_553_;
goto v_reusejp_551_;
}
v_reusejp_551_:
{
return v___x_552_;
}
}
}
else
{
lean_object* v_a_556_; lean_object* v___x_558_; uint8_t v_isShared_559_; uint8_t v_isSharedCheck_570_; 
v_a_556_ = lean_ctor_get(v___x_544_, 0);
v_isSharedCheck_570_ = !lean_is_exclusive(v___x_544_);
if (v_isSharedCheck_570_ == 0)
{
v___x_558_ = v___x_544_;
v_isShared_559_ = v_isSharedCheck_570_;
goto v_resetjp_557_;
}
else
{
lean_inc(v_a_556_);
lean_dec(v___x_544_);
v___x_558_ = lean_box(0);
v_isShared_559_ = v_isSharedCheck_570_;
goto v_resetjp_557_;
}
v_resetjp_557_:
{
if (lean_obj_tag(v_a_556_) == 11)
{
lean_object* v___x_560_; 
lean_dec_ref_known(v_a_556_, 2);
lean_del_object(v___x_558_);
v___x_560_ = lean_io_rename(v___x_513_, v___x_543_);
if (lean_obj_tag(v___x_560_) == 0)
{
lean_object* v___x_561_; lean_object* v___x_563_; 
lean_dec_ref_known(v___x_560_, 1);
v___x_561_ = lean_st_ref_take(v_val_497_);
lean_inc_ref(v___x_513_);
if (v_isShared_511_ == 0)
{
lean_ctor_set_tag(v___x_510_, 1);
lean_ctor_set(v___x_510_, 1, v___x_543_);
lean_ctor_set(v___x_510_, 0, v___x_513_);
v___x_563_ = v___x_510_;
goto v_reusejp_562_;
}
else
{
lean_object* v_reuseFailAlloc_566_; 
v_reuseFailAlloc_566_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_566_, 0, v___x_513_);
lean_ctor_set(v_reuseFailAlloc_566_, 1, v___x_543_);
v___x_563_ = v_reuseFailAlloc_566_;
goto v_reusejp_562_;
}
v_reusejp_562_:
{
lean_object* v___x_564_; lean_object* v___x_565_; 
v___x_564_ = lean_array_push(v___x_561_, v___x_563_);
v___x_565_ = lean_st_ref_put(v_val_497_, v___x_564_);
goto v___jp_514_;
}
}
else
{
lean_dec_ref(v___x_543_);
lean_del_object(v___x_510_);
if (lean_obj_tag(v___x_560_) == 0)
{
lean_dec_ref_known(v___x_560_, 1);
goto v___jp_514_;
}
else
{
lean_dec_ref(v___x_513_);
lean_dec_ref(v_content_508_);
lean_dec_ref(v_root_496_);
return v___x_560_;
}
}
}
else
{
lean_object* v___x_568_; 
lean_dec_ref(v___x_543_);
lean_dec_ref(v___x_513_);
lean_del_object(v___x_510_);
lean_dec_ref(v_content_508_);
lean_dec_ref(v_root_496_);
if (v_isShared_559_ == 0)
{
v___x_568_ = v___x_558_;
goto v_reusejp_567_;
}
else
{
lean_object* v_reuseFailAlloc_569_; 
v_reuseFailAlloc_569_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_569_, 0, v_a_556_);
v___x_568_ = v_reuseFailAlloc_569_;
goto v_reusejp_567_;
}
v_reusejp_567_:
{
return v___x_568_;
}
}
}
}
}
v___jp_571_:
{
lean_object* v___x_573_; 
v___x_573_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_ensureDir(v_val_497_, v___y_572_);
if (lean_obj_tag(v___x_573_) == 0)
{
lean_object* v___x_575_; uint8_t v_isShared_576_; uint8_t v_isSharedCheck_587_; 
v_isSharedCheck_587_ = !lean_is_exclusive(v___x_573_);
if (v_isSharedCheck_587_ == 0)
{
lean_object* v_unused_588_; 
v_unused_588_ = lean_ctor_get(v___x_573_, 0);
lean_dec(v_unused_588_);
v___x_575_ = v___x_573_;
v_isShared_576_ = v_isSharedCheck_587_;
goto v_resetjp_574_;
}
else
{
lean_dec(v___x_573_);
v___x_575_ = lean_box(0);
v_isShared_576_ = v_isSharedCheck_587_;
goto v_resetjp_574_;
}
v_resetjp_574_:
{
uint8_t v___x_577_; 
v___x_577_ = l_System_FilePath_pathExists(v___x_513_);
if (v___x_577_ == 0)
{
lean_object* v___x_578_; lean_object* v___x_580_; 
lean_del_object(v___x_510_);
v___x_578_ = lean_st_ref_take(v_val_497_);
lean_inc_ref(v___x_513_);
if (v_isShared_576_ == 0)
{
lean_ctor_set(v___x_575_, 0, v___x_513_);
v___x_580_ = v___x_575_;
goto v_reusejp_579_;
}
else
{
lean_object* v_reuseFailAlloc_583_; 
v_reuseFailAlloc_583_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_583_, 0, v___x_513_);
v___x_580_ = v_reuseFailAlloc_583_;
goto v_reusejp_579_;
}
v_reusejp_579_:
{
lean_object* v___x_581_; lean_object* v___x_582_; 
v___x_581_ = lean_array_push(v___x_578_, v___x_580_);
v___x_582_ = lean_st_ref_put(v_val_497_, v___x_581_);
goto v___jp_514_;
}
}
else
{
lean_object* v___x_584_; lean_object* v___x_585_; 
lean_del_object(v___x_575_);
v___x_584_ = lean_st_ref_get(v_val_497_);
lean_inc_ref(v___x_513_);
v___x_585_ = l_System_FilePath_parent(v___x_513_);
if (lean_obj_tag(v___x_585_) == 0)
{
lean_inc_ref(v_root_496_);
v___y_530_ = v___x_584_;
v___y_531_ = v_root_496_;
goto v___jp_529_;
}
else
{
lean_object* v_val_586_; 
v_val_586_ = lean_ctor_get(v___x_585_, 0);
lean_inc(v_val_586_);
lean_dec_ref_known(v___x_585_, 1);
v___y_530_ = v___x_584_;
v___y_531_ = v_val_586_;
goto v___jp_529_;
}
}
}
}
else
{
lean_dec_ref(v___x_513_);
lean_del_object(v___x_510_);
lean_dec_ref(v_content_508_);
lean_dec_ref(v_root_496_);
return v___x_573_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3___boxed(lean_object* v_root_592_, lean_object* v_val_593_, lean_object* v_val_594_, lean_object* v_as_595_, lean_object* v_sz_596_, lean_object* v_i_597_, lean_object* v_b_598_, lean_object* v___y_599_){
_start:
{
uint32_t v_val_5652__boxed_600_; size_t v_sz_boxed_601_; size_t v_i_boxed_602_; lean_object* v_res_603_; 
v_val_5652__boxed_600_ = lean_unbox_uint32(v_val_594_);
lean_dec(v_val_594_);
v_sz_boxed_601_ = lean_unbox_usize(v_sz_596_);
lean_dec(v_sz_596_);
v_i_boxed_602_ = lean_unbox_usize(v_i_597_);
lean_dec(v_i_597_);
v_res_603_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3(v_root_592_, v_val_593_, v_val_5652__boxed_600_, v_as_595_, v_sz_boxed_601_, v_i_boxed_602_, v_b_598_);
lean_dec_ref(v_as_595_);
lean_dec(v_val_593_);
return v_res_603_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5(lean_object* v_root_604_, lean_object* v_val_605_, uint32_t v_val_606_, lean_object* v_as_607_, size_t v_sz_608_, size_t v_i_609_, lean_object* v_b_610_){
_start:
{
lean_object* v_a_613_; uint8_t v___x_617_; 
v___x_617_ = lean_usize_dec_lt(v_i_609_, v_sz_608_);
if (v___x_617_ == 0)
{
lean_object* v___x_618_; 
lean_dec_ref(v_root_604_);
v___x_618_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_618_, 0, v_b_610_);
return v___x_618_;
}
else
{
lean_object* v___x_619_; lean_object* v_a_620_; lean_object* v___x_621_; uint8_t v___x_622_; 
v___x_619_ = lean_box(0);
v_a_620_ = lean_array_uget_borrowed(v_as_607_, v_i_609_);
lean_inc(v_a_620_);
lean_inc_ref(v_root_604_);
v___x_621_ = l_System_FilePath_join(v_root_604_, v_a_620_);
v___x_622_ = l_System_FilePath_pathExists(v___x_621_);
if (v___x_622_ == 0)
{
lean_dec_ref(v___x_621_);
v_a_613_ = v___x_619_;
goto v___jp_612_;
}
else
{
lean_object* v___x_623_; lean_object* v___y_625_; lean_object* v___x_663_; 
v___x_623_ = lean_st_ref_get(v_val_605_);
lean_inc_ref(v___x_621_);
v___x_663_ = l_System_FilePath_parent(v___x_621_);
if (lean_obj_tag(v___x_663_) == 0)
{
lean_inc_ref(v_root_604_);
v___y_625_ = v_root_604_;
goto v___jp_624_;
}
else
{
lean_object* v_val_664_; 
v_val_664_ = lean_ctor_get(v___x_663_, 0);
lean_inc(v_val_664_);
lean_dec_ref_known(v___x_663_, 1);
v___y_625_ = v_val_664_;
goto v___jp_624_;
}
v___jp_624_:
{
lean_object* v___x_626_; lean_object* v___x_627_; lean_object* v___x_628_; lean_object* v___x_629_; lean_object* v___x_630_; lean_object* v___x_631_; lean_object* v___x_632_; lean_object* v___x_633_; lean_object* v___x_634_; lean_object* v___x_635_; lean_object* v___x_636_; lean_object* v___x_637_; lean_object* v___x_638_; 
v___x_626_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0));
v___x_627_ = lean_uint32_to_nat(v_val_606_);
v___x_628_ = l_Nat_reprFast(v___x_627_);
v___x_629_ = lean_string_append(v___x_626_, v___x_628_);
lean_dec_ref(v___x_628_);
v___x_630_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1));
v___x_631_ = lean_string_append(v___x_629_, v___x_630_);
v___x_632_ = lean_array_get_size(v___x_623_);
lean_dec(v___x_623_);
v___x_633_ = l_Nat_reprFast(v___x_632_);
v___x_634_ = lean_string_append(v___x_631_, v___x_633_);
lean_dec_ref(v___x_633_);
v___x_635_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2));
v___x_636_ = lean_string_append(v___x_634_, v___x_635_);
v___x_637_ = l_System_FilePath_join(v___y_625_, v___x_636_);
v___x_638_ = lean_io_symlink_metadata(v___x_637_);
if (lean_obj_tag(v___x_638_) == 0)
{
lean_object* v___x_640_; uint8_t v_isShared_641_; uint8_t v_isSharedCheck_648_; 
lean_dec_ref(v___x_621_);
lean_dec_ref(v_root_604_);
v_isSharedCheck_648_ = !lean_is_exclusive(v___x_638_);
if (v_isSharedCheck_648_ == 0)
{
lean_object* v_unused_649_; 
v_unused_649_ = lean_ctor_get(v___x_638_, 0);
lean_dec(v_unused_649_);
v___x_640_ = v___x_638_;
v_isShared_641_ = v_isSharedCheck_648_;
goto v_resetjp_639_;
}
else
{
lean_dec(v___x_638_);
v___x_640_ = lean_box(0);
v_isShared_641_ = v_isSharedCheck_648_;
goto v_resetjp_639_;
}
v_resetjp_639_:
{
lean_object* v___x_642_; lean_object* v___x_643_; lean_object* v___x_644_; lean_object* v___x_646_; 
v___x_642_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3));
v___x_643_ = lean_string_append(v___x_642_, v___x_637_);
lean_dec_ref(v___x_637_);
v___x_644_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_644_, 0, v___x_643_);
if (v_isShared_641_ == 0)
{
lean_ctor_set_tag(v___x_640_, 1);
lean_ctor_set(v___x_640_, 0, v___x_644_);
v___x_646_ = v___x_640_;
goto v_reusejp_645_;
}
else
{
lean_object* v_reuseFailAlloc_647_; 
v_reuseFailAlloc_647_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_647_, 0, v___x_644_);
v___x_646_ = v_reuseFailAlloc_647_;
goto v_reusejp_645_;
}
v_reusejp_645_:
{
return v___x_646_;
}
}
}
else
{
lean_object* v_a_650_; lean_object* v___x_652_; uint8_t v_isShared_653_; uint8_t v_isSharedCheck_662_; 
v_a_650_ = lean_ctor_get(v___x_638_, 0);
v_isSharedCheck_662_ = !lean_is_exclusive(v___x_638_);
if (v_isSharedCheck_662_ == 0)
{
v___x_652_ = v___x_638_;
v_isShared_653_ = v_isSharedCheck_662_;
goto v_resetjp_651_;
}
else
{
lean_inc(v_a_650_);
lean_dec(v___x_638_);
v___x_652_ = lean_box(0);
v_isShared_653_ = v_isSharedCheck_662_;
goto v_resetjp_651_;
}
v_resetjp_651_:
{
if (lean_obj_tag(v_a_650_) == 11)
{
lean_object* v___x_654_; 
lean_dec_ref_known(v_a_650_, 2);
lean_del_object(v___x_652_);
v___x_654_ = lean_io_rename(v___x_621_, v___x_637_);
if (lean_obj_tag(v___x_654_) == 0)
{
lean_object* v___x_655_; lean_object* v___x_656_; lean_object* v___x_657_; lean_object* v___x_658_; 
lean_dec_ref_known(v___x_654_, 1);
v___x_655_ = lean_st_ref_take(v_val_605_);
v___x_656_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_656_, 0, v___x_621_);
lean_ctor_set(v___x_656_, 1, v___x_637_);
v___x_657_ = lean_array_push(v___x_655_, v___x_656_);
v___x_658_ = lean_st_ref_put(v_val_605_, v___x_657_);
v_a_613_ = v___x_619_;
goto v___jp_612_;
}
else
{
lean_dec_ref(v___x_637_);
lean_dec_ref(v___x_621_);
if (lean_obj_tag(v___x_654_) == 0)
{
lean_dec_ref_known(v___x_654_, 1);
v_a_613_ = v___x_619_;
goto v___jp_612_;
}
else
{
lean_dec_ref(v_root_604_);
return v___x_654_;
}
}
}
else
{
lean_object* v___x_660_; 
lean_dec_ref(v___x_637_);
lean_dec_ref(v___x_621_);
lean_dec_ref(v_root_604_);
if (v_isShared_653_ == 0)
{
v___x_660_ = v___x_652_;
goto v_reusejp_659_;
}
else
{
lean_object* v_reuseFailAlloc_661_; 
v_reuseFailAlloc_661_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_661_, 0, v_a_650_);
v___x_660_ = v_reuseFailAlloc_661_;
goto v_reusejp_659_;
}
v_reusejp_659_:
{
return v___x_660_;
}
}
}
}
}
}
}
v___jp_612_:
{
size_t v___x_614_; size_t v___x_615_; 
v___x_614_ = ((size_t)1ULL);
v___x_615_ = lean_usize_add(v_i_609_, v___x_614_);
v_i_609_ = v___x_615_;
v_b_610_ = v_a_613_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5___boxed(lean_object* v_root_665_, lean_object* v_val_666_, lean_object* v_val_667_, lean_object* v_as_668_, lean_object* v_sz_669_, lean_object* v_i_670_, lean_object* v_b_671_, lean_object* v___y_672_){
_start:
{
uint32_t v_val_5846__boxed_673_; size_t v_sz_boxed_674_; size_t v_i_boxed_675_; lean_object* v_res_676_; 
v_val_5846__boxed_673_ = lean_unbox_uint32(v_val_667_);
lean_dec(v_val_667_);
v_sz_boxed_674_ = lean_unbox_usize(v_sz_669_);
lean_dec(v_sz_669_);
v_i_boxed_675_ = lean_unbox_usize(v_i_670_);
lean_dec(v_i_670_);
v_res_676_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5(v_root_665_, v_val_666_, v_val_5846__boxed_673_, v_as_668_, v_sz_boxed_674_, v_i_boxed_675_, v_b_671_);
lean_dec_ref(v_as_668_);
lean_dec(v_val_666_);
return v_res_676_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4(lean_object* v_root_677_, lean_object* v_val_678_, uint32_t v_val_679_, lean_object* v_as_680_, size_t v_sz_681_, size_t v_i_682_, lean_object* v_b_683_){
_start:
{
lean_object* v_a_686_; uint8_t v___x_690_; 
v___x_690_ = lean_usize_dec_lt(v_i_682_, v_sz_681_);
if (v___x_690_ == 0)
{
lean_object* v___x_691_; 
lean_dec_ref(v_root_677_);
v___x_691_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_691_, 0, v_b_683_);
return v___x_691_;
}
else
{
lean_object* v___x_692_; lean_object* v_a_693_; lean_object* v___x_694_; uint8_t v___x_695_; 
v___x_692_ = lean_box(0);
v_a_693_ = lean_array_uget_borrowed(v_as_680_, v_i_682_);
lean_inc(v_a_693_);
lean_inc_ref(v_root_677_);
v___x_694_ = l_System_FilePath_join(v_root_677_, v_a_693_);
v___x_695_ = l_System_FilePath_pathExists(v___x_694_);
if (v___x_695_ == 0)
{
lean_dec_ref(v___x_694_);
v_a_686_ = v___x_692_;
goto v___jp_685_;
}
else
{
lean_object* v___x_696_; lean_object* v___y_698_; lean_object* v___x_736_; 
v___x_696_ = lean_st_ref_get(v_val_678_);
lean_inc_ref(v___x_694_);
v___x_736_ = l_System_FilePath_parent(v___x_694_);
if (lean_obj_tag(v___x_736_) == 0)
{
lean_inc_ref(v_root_677_);
v___y_698_ = v_root_677_;
goto v___jp_697_;
}
else
{
lean_object* v_val_737_; 
v_val_737_ = lean_ctor_get(v___x_736_, 0);
lean_inc(v_val_737_);
lean_dec_ref_known(v___x_736_, 1);
v___y_698_ = v_val_737_;
goto v___jp_697_;
}
v___jp_697_:
{
lean_object* v___x_699_; lean_object* v___x_700_; lean_object* v___x_701_; lean_object* v___x_702_; lean_object* v___x_703_; lean_object* v___x_704_; lean_object* v___x_705_; lean_object* v___x_706_; lean_object* v___x_707_; lean_object* v___x_708_; lean_object* v___x_709_; lean_object* v___x_710_; lean_object* v___x_711_; 
v___x_699_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__0));
v___x_700_ = lean_uint32_to_nat(v_val_679_);
v___x_701_ = l_Nat_reprFast(v___x_700_);
v___x_702_ = lean_string_append(v___x_699_, v___x_701_);
lean_dec_ref(v___x_701_);
v___x_703_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__1));
v___x_704_ = lean_string_append(v___x_702_, v___x_703_);
v___x_705_ = lean_array_get_size(v___x_696_);
lean_dec(v___x_696_);
v___x_706_ = l_Nat_reprFast(v___x_705_);
v___x_707_ = lean_string_append(v___x_704_, v___x_706_);
lean_dec_ref(v___x_706_);
v___x_708_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__2));
v___x_709_ = lean_string_append(v___x_707_, v___x_708_);
v___x_710_ = l_System_FilePath_join(v___y_698_, v___x_709_);
v___x_711_ = lean_io_symlink_metadata(v___x_710_);
if (lean_obj_tag(v___x_711_) == 0)
{
lean_object* v___x_713_; uint8_t v_isShared_714_; uint8_t v_isSharedCheck_721_; 
lean_dec_ref(v___x_694_);
lean_dec_ref(v_root_677_);
v_isSharedCheck_721_ = !lean_is_exclusive(v___x_711_);
if (v_isSharedCheck_721_ == 0)
{
lean_object* v_unused_722_; 
v_unused_722_ = lean_ctor_get(v___x_711_, 0);
lean_dec(v_unused_722_);
v___x_713_ = v___x_711_;
v_isShared_714_ = v_isSharedCheck_721_;
goto v_resetjp_712_;
}
else
{
lean_dec(v___x_711_);
v___x_713_ = lean_box(0);
v_isShared_714_ = v_isSharedCheck_721_;
goto v_resetjp_712_;
}
v_resetjp_712_:
{
lean_object* v___x_715_; lean_object* v___x_716_; lean_object* v___x_717_; lean_object* v___x_719_; 
v___x_715_ = ((lean_object*)(lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3_spec__3___closed__3));
v___x_716_ = lean_string_append(v___x_715_, v___x_710_);
lean_dec_ref(v___x_710_);
v___x_717_ = lean_alloc_ctor(18, 1, 0);
lean_ctor_set(v___x_717_, 0, v___x_716_);
if (v_isShared_714_ == 0)
{
lean_ctor_set_tag(v___x_713_, 1);
lean_ctor_set(v___x_713_, 0, v___x_717_);
v___x_719_ = v___x_713_;
goto v_reusejp_718_;
}
else
{
lean_object* v_reuseFailAlloc_720_; 
v_reuseFailAlloc_720_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_720_, 0, v___x_717_);
v___x_719_ = v_reuseFailAlloc_720_;
goto v_reusejp_718_;
}
v_reusejp_718_:
{
return v___x_719_;
}
}
}
else
{
lean_object* v_a_723_; lean_object* v___x_725_; uint8_t v_isShared_726_; uint8_t v_isSharedCheck_735_; 
v_a_723_ = lean_ctor_get(v___x_711_, 0);
v_isSharedCheck_735_ = !lean_is_exclusive(v___x_711_);
if (v_isSharedCheck_735_ == 0)
{
v___x_725_ = v___x_711_;
v_isShared_726_ = v_isSharedCheck_735_;
goto v_resetjp_724_;
}
else
{
lean_inc(v_a_723_);
lean_dec(v___x_711_);
v___x_725_ = lean_box(0);
v_isShared_726_ = v_isSharedCheck_735_;
goto v_resetjp_724_;
}
v_resetjp_724_:
{
if (lean_obj_tag(v_a_723_) == 11)
{
lean_object* v___x_727_; 
lean_dec_ref_known(v_a_723_, 2);
lean_del_object(v___x_725_);
v___x_727_ = lean_io_rename(v___x_694_, v___x_710_);
if (lean_obj_tag(v___x_727_) == 0)
{
lean_object* v___x_728_; lean_object* v___x_729_; lean_object* v___x_730_; lean_object* v___x_731_; 
lean_dec_ref_known(v___x_727_, 1);
v___x_728_ = lean_st_ref_take(v_val_678_);
v___x_729_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_729_, 0, v___x_694_);
lean_ctor_set(v___x_729_, 1, v___x_710_);
v___x_730_ = lean_array_push(v___x_728_, v___x_729_);
v___x_731_ = lean_st_ref_put(v_val_678_, v___x_730_);
v_a_686_ = v___x_692_;
goto v___jp_685_;
}
else
{
lean_dec_ref(v___x_710_);
lean_dec_ref(v___x_694_);
if (lean_obj_tag(v___x_727_) == 0)
{
lean_dec_ref_known(v___x_727_, 1);
v_a_686_ = v___x_692_;
goto v___jp_685_;
}
else
{
lean_dec_ref(v_root_677_);
return v___x_727_;
}
}
}
else
{
lean_object* v___x_733_; 
lean_dec_ref(v___x_710_);
lean_dec_ref(v___x_694_);
lean_dec_ref(v_root_677_);
if (v_isShared_726_ == 0)
{
v___x_733_ = v___x_725_;
goto v_reusejp_732_;
}
else
{
lean_object* v_reuseFailAlloc_734_; 
v_reuseFailAlloc_734_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_734_, 0, v_a_723_);
v___x_733_ = v_reuseFailAlloc_734_;
goto v_reusejp_732_;
}
v_reusejp_732_:
{
return v___x_733_;
}
}
}
}
}
}
}
v___jp_685_:
{
size_t v___x_687_; size_t v___x_688_; lean_object* v___x_689_; 
v___x_687_ = ((size_t)1ULL);
v___x_688_ = lean_usize_add(v_i_682_, v___x_687_);
v___x_689_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00__private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4_spec__5(v_root_677_, v_val_678_, v_val_679_, v_as_680_, v_sz_681_, v___x_688_, v_a_686_);
return v___x_689_;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4___boxed(lean_object* v_root_738_, lean_object* v_val_739_, lean_object* v_val_740_, lean_object* v_as_741_, lean_object* v_sz_742_, lean_object* v_i_743_, lean_object* v_b_744_, lean_object* v___y_745_){
_start:
{
uint32_t v_val_5970__boxed_746_; size_t v_sz_boxed_747_; size_t v_i_boxed_748_; lean_object* v_res_749_; 
v_val_5970__boxed_746_ = lean_unbox_uint32(v_val_740_);
lean_dec(v_val_740_);
v_sz_boxed_747_ = lean_unbox_usize(v_sz_742_);
lean_dec(v_sz_742_);
v_i_boxed_748_ = lean_unbox_usize(v_i_743_);
lean_dec(v_i_743_);
v_res_749_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4(v_root_738_, v_val_739_, v_val_5970__boxed_746_, v_as_741_, v_sz_boxed_747_, v_i_boxed_748_, v_b_744_);
lean_dec_ref(v_as_741_);
lean_dec(v_val_739_);
return v_res_749_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1(lean_object* v_root_750_, lean_object* v_as_751_, size_t v_sz_752_, size_t v_i_753_, lean_object* v_b_754_){
_start:
{
uint8_t v___x_756_; 
v___x_756_ = lean_usize_dec_lt(v_i_753_, v_sz_752_);
if (v___x_756_ == 0)
{
lean_object* v___x_757_; 
lean_dec_ref(v_root_750_);
v___x_757_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_757_, 0, v_b_754_);
return v___x_757_;
}
else
{
lean_object* v___x_758_; lean_object* v___y_760_; lean_object* v_a_765_; lean_object* v___x_766_; lean_object* v___x_767_; 
v___x_758_ = lean_box(0);
v_a_765_ = lean_array_uget_borrowed(v_as_751_, v_i_753_);
lean_inc(v_a_765_);
lean_inc_ref(v_root_750_);
v___x_766_ = l_System_FilePath_join(v_root_750_, v_a_765_);
v___x_767_ = l_System_FilePath_parent(v___x_766_);
if (lean_obj_tag(v___x_767_) == 0)
{
lean_inc_ref(v_root_750_);
v___y_760_ = v_root_750_;
goto v___jp_759_;
}
else
{
lean_object* v_val_768_; 
v_val_768_ = lean_ctor_get(v___x_767_, 0);
lean_inc(v_val_768_);
lean_dec_ref_known(v___x_767_, 1);
v___y_760_ = v_val_768_;
goto v___jp_759_;
}
v___jp_759_:
{
lean_object* v___x_761_; 
v___x_761_ = lp_leanfran_x2dcpp___private_Leanfran_Embed_Install_0__Leanfran_Embed_Install_prune(v_root_750_, v___y_760_);
if (lean_obj_tag(v___x_761_) == 0)
{
size_t v___x_762_; size_t v___x_763_; 
lean_dec_ref_known(v___x_761_, 1);
v___x_762_ = ((size_t)1ULL);
v___x_763_ = lean_usize_add(v_i_753_, v___x_762_);
v_i_753_ = v___x_763_;
v_b_754_ = v___x_758_;
goto _start;
}
else
{
lean_dec_ref(v_root_750_);
return v___x_761_;
}
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1___boxed(lean_object* v_root_769_, lean_object* v_as_770_, lean_object* v_sz_771_, lean_object* v_i_772_, lean_object* v_b_773_, lean_object* v___y_774_){
_start:
{
size_t v_sz_boxed_775_; size_t v_i_boxed_776_; lean_object* v_res_777_; 
v_sz_boxed_775_ = lean_unbox_usize(v_sz_771_);
lean_dec(v_sz_771_);
v_i_boxed_776_ = lean_unbox_usize(v_i_772_);
lean_dec(v_i_772_);
v_res_777_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1(v_root_769_, v_as_770_, v_sz_boxed_775_, v_i_boxed_776_, v_b_773_);
lean_dec_ref(v_as_770_);
return v_res_777_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0(lean_object* v_as_778_, size_t v_sz_779_, size_t v_i_780_, lean_object* v_b_781_){
_start:
{
lean_object* v_a_784_; uint8_t v___x_788_; 
v___x_788_ = lean_usize_dec_lt(v_i_780_, v_sz_779_);
if (v___x_788_ == 0)
{
lean_object* v___x_789_; 
v___x_789_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_789_, 0, v_b_781_);
return v___x_789_;
}
else
{
lean_object* v___x_790_; lean_object* v_a_791_; 
v___x_790_ = lean_box(0);
v_a_791_ = lean_array_uget_borrowed(v_as_778_, v_i_780_);
if (lean_obj_tag(v_a_791_) == 1)
{
lean_object* v_backup_792_; lean_object* v___x_793_; 
v_backup_792_ = lean_ctor_get(v_a_791_, 1);
v___x_793_ = lean_io_remove_file(v_backup_792_);
if (lean_obj_tag(v___x_793_) == 0)
{
if (lean_obj_tag(v___x_793_) == 0)
{
lean_dec_ref_known(v___x_793_, 1);
v_a_784_ = v___x_790_;
goto v___jp_783_;
}
else
{
return v___x_793_;
}
}
else
{
lean_dec_ref_known(v___x_793_, 1);
v_a_784_ = v___x_790_;
goto v___jp_783_;
}
}
else
{
v_a_784_ = v___x_790_;
goto v___jp_783_;
}
}
v___jp_783_:
{
size_t v___x_785_; size_t v___x_786_; 
v___x_785_ = ((size_t)1ULL);
v___x_786_ = lean_usize_add(v_i_780_, v___x_785_);
v_i_780_ = v___x_786_;
v_b_781_ = v_a_784_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0___boxed(lean_object* v_as_794_, lean_object* v_sz_795_, lean_object* v_i_796_, lean_object* v_b_797_, lean_object* v___y_798_){
_start:
{
size_t v_sz_boxed_799_; size_t v_i_boxed_800_; lean_object* v_res_801_; 
v_sz_boxed_799_ = lean_unbox_usize(v_sz_795_);
lean_dec(v_sz_795_);
v_i_boxed_800_ = lean_unbox_usize(v_i_796_);
lean_dec(v_i_796_);
v_res_801_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0(v_as_794_, v_sz_boxed_799_, v_i_boxed_800_, v_b_797_);
lean_dec_ref(v_as_794_);
return v_res_801_;
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_install(lean_object* v_root_804_, lean_object* v_placements_805_, lean_object* v_removals_806_, lean_object* v_manifest_807_){
_start:
{
uint32_t v___x_809_; lean_object* v___x_810_; lean_object* v___x_811_; lean_object* v___x_812_; lean_object* v_a_829_; lean_object* v___y_844_; size_t v_sz_846_; size_t v___x_847_; lean_object* v___x_848_; 
v___x_809_ = lean_io_process_get_pid();
v___x_810_ = ((lean_object*)(lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___closed__0));
v___x_811_ = lean_st_mk_ref(v___x_810_);
v___x_812_ = lean_box(0);
v_sz_846_ = lean_array_size(v_placements_805_);
v___x_847_ = ((size_t)0ULL);
lean_inc_ref(v_root_804_);
v___x_848_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__3(v_root_804_, v___x_811_, v___x_809_, v_placements_805_, v_sz_846_, v___x_847_, v___x_812_);
if (lean_obj_tag(v___x_848_) == 0)
{
size_t v_sz_849_; lean_object* v___x_850_; 
lean_dec_ref_known(v___x_848_, 1);
v_sz_849_ = lean_array_size(v_removals_806_);
lean_inc_ref(v_root_804_);
v___x_850_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__4(v_root_804_, v___x_811_, v___x_809_, v_removals_806_, v_sz_849_, v___x_847_, v___x_812_);
if (lean_obj_tag(v___x_850_) == 0)
{
lean_dec_ref_known(v___x_850_, 1);
if (lean_obj_tag(v_manifest_807_) == 1)
{
lean_object* v_val_851_; lean_object* v_path_852_; lean_object* v_content_853_; lean_object* v___x_854_; 
v_val_851_ = lean_ctor_get(v_manifest_807_, 0);
lean_inc(v_val_851_);
lean_dec_ref_known(v_manifest_807_, 1);
v_path_852_ = lean_ctor_get(v_val_851_, 0);
lean_inc_ref(v_path_852_);
v_content_853_ = lean_ctor_get(v_val_851_, 1);
lean_inc_ref(v_content_853_);
lean_dec(v_val_851_);
v___x_854_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_Content_bytes(v_content_853_);
if (lean_obj_tag(v___x_854_) == 0)
{
lean_object* v_a_855_; lean_object* v___x_856_; lean_object* v___x_857_; 
v_a_855_ = lean_ctor_get(v___x_854_, 0);
lean_inc(v_a_855_);
lean_dec_ref_known(v___x_854_, 1);
lean_inc_ref(v_root_804_);
v___x_856_ = l_System_FilePath_join(v_root_804_, v_path_852_);
v___x_857_ = lp_leanfran_x2dcpp_Leanfran_Embed_Project_replaceFile(v___x_856_, v_a_855_);
lean_dec(v_a_855_);
v___y_844_ = v___x_857_;
goto v___jp_843_;
}
else
{
lean_object* v_a_858_; 
lean_dec_ref(v_path_852_);
v_a_858_ = lean_ctor_get(v___x_854_, 0);
lean_inc(v_a_858_);
lean_dec_ref_known(v___x_854_, 1);
v_a_829_ = v_a_858_;
goto v___jp_828_;
}
}
else
{
lean_dec(v_manifest_807_);
goto v___jp_813_;
}
}
else
{
lean_dec(v_manifest_807_);
v___y_844_ = v___x_850_;
goto v___jp_843_;
}
}
else
{
lean_dec(v_manifest_807_);
v___y_844_ = v___x_848_;
goto v___jp_843_;
}
v___jp_813_:
{
lean_object* v___x_814_; size_t v_sz_815_; size_t v___x_816_; lean_object* v___x_817_; 
v___x_814_ = lean_st_ref_get(v___x_811_);
lean_dec(v___x_811_);
v_sz_815_ = lean_array_size(v___x_814_);
v___x_816_ = ((size_t)0ULL);
v___x_817_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__0(v___x_814_, v_sz_815_, v___x_816_, v___x_812_);
lean_dec(v___x_814_);
if (lean_obj_tag(v___x_817_) == 0)
{
size_t v_sz_818_; lean_object* v___x_819_; 
lean_dec_ref_known(v___x_817_, 1);
v_sz_818_ = lean_array_size(v_removals_806_);
v___x_819_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__1(v_root_804_, v_removals_806_, v_sz_818_, v___x_816_, v___x_812_);
if (lean_obj_tag(v___x_819_) == 0)
{
lean_object* v___x_821_; uint8_t v_isShared_822_; uint8_t v_isSharedCheck_826_; 
v_isSharedCheck_826_ = !lean_is_exclusive(v___x_819_);
if (v_isSharedCheck_826_ == 0)
{
lean_object* v_unused_827_; 
v_unused_827_ = lean_ctor_get(v___x_819_, 0);
lean_dec(v_unused_827_);
v___x_821_ = v___x_819_;
v_isShared_822_ = v_isSharedCheck_826_;
goto v_resetjp_820_;
}
else
{
lean_dec(v___x_819_);
v___x_821_ = lean_box(0);
v_isShared_822_ = v_isSharedCheck_826_;
goto v_resetjp_820_;
}
v_resetjp_820_:
{
lean_object* v___x_824_; 
if (v_isShared_822_ == 0)
{
lean_ctor_set(v___x_821_, 0, v___x_812_);
v___x_824_ = v___x_821_;
goto v_reusejp_823_;
}
else
{
lean_object* v_reuseFailAlloc_825_; 
v_reuseFailAlloc_825_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v_reuseFailAlloc_825_, 0, v___x_812_);
v___x_824_ = v_reuseFailAlloc_825_;
goto v_reusejp_823_;
}
v_reusejp_823_:
{
return v___x_824_;
}
}
}
else
{
return v___x_819_;
}
}
else
{
lean_dec_ref(v_root_804_);
return v___x_817_;
}
}
v___jp_828_:
{
lean_object* v___x_830_; lean_object* v___x_831_; size_t v_sz_832_; size_t v___x_833_; lean_object* v___x_834_; 
v___x_830_ = lean_st_ref_get(v___x_811_);
v___x_831_ = l_Array_reverse___redArg(v___x_830_);
v_sz_832_ = lean_array_size(v___x_831_);
v___x_833_ = ((size_t)0ULL);
v___x_834_ = lp_leanfran_x2dcpp___private_Init_Data_Array_Basic_0__Array_forIn_x27Unsafe_loop___at___00Leanfran_Embed_Install_install_spec__2(v___x_831_, v_sz_832_, v___x_833_, v___x_812_);
lean_dec_ref(v___x_831_);
if (lean_obj_tag(v___x_834_) == 0)
{
lean_object* v___x_836_; uint8_t v_isShared_837_; uint8_t v_isSharedCheck_841_; 
lean_dec(v___x_811_);
lean_dec_ref(v_root_804_);
v_isSharedCheck_841_ = !lean_is_exclusive(v___x_834_);
if (v_isSharedCheck_841_ == 0)
{
lean_object* v_unused_842_; 
v_unused_842_ = lean_ctor_get(v___x_834_, 0);
lean_dec(v_unused_842_);
v___x_836_ = v___x_834_;
v_isShared_837_ = v_isSharedCheck_841_;
goto v_resetjp_835_;
}
else
{
lean_dec(v___x_834_);
v___x_836_ = lean_box(0);
v_isShared_837_ = v_isSharedCheck_841_;
goto v_resetjp_835_;
}
v_resetjp_835_:
{
lean_object* v___x_839_; 
if (v_isShared_837_ == 0)
{
lean_ctor_set_tag(v___x_836_, 1);
lean_ctor_set(v___x_836_, 0, v_a_829_);
v___x_839_ = v___x_836_;
goto v_reusejp_838_;
}
else
{
lean_object* v_reuseFailAlloc_840_; 
v_reuseFailAlloc_840_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_840_, 0, v_a_829_);
v___x_839_ = v_reuseFailAlloc_840_;
goto v_reusejp_838_;
}
v_reusejp_838_:
{
return v___x_839_;
}
}
}
else
{
lean_dec(v_a_829_);
if (lean_obj_tag(v___x_834_) == 0)
{
lean_dec_ref_known(v___x_834_, 1);
goto v___jp_813_;
}
else
{
lean_dec(v___x_811_);
lean_dec_ref(v_root_804_);
return v___x_834_;
}
}
}
v___jp_843_:
{
if (lean_obj_tag(v___y_844_) == 0)
{
lean_dec_ref_known(v___y_844_, 1);
goto v___jp_813_;
}
else
{
lean_object* v_a_845_; 
v_a_845_ = lean_ctor_get(v___y_844_, 0);
lean_inc(v_a_845_);
lean_dec_ref_known(v___y_844_, 1);
v_a_829_ = v_a_845_;
goto v___jp_828_;
}
}
}
}
LEAN_EXPORT lean_object* lp_leanfran_x2dcpp_Leanfran_Embed_Install_install___boxed(lean_object* v_root_859_, lean_object* v_placements_860_, lean_object* v_removals_861_, lean_object* v_manifest_862_, lean_object* v_a_863_){
_start:
{
lean_object* v_res_864_; 
v_res_864_ = lp_leanfran_x2dcpp_Leanfran_Embed_Install_install(v_root_859_, v_placements_860_, v_removals_861_, v_manifest_862_);
lean_dec_ref(v_removals_861_);
lean_dec_ref(v_placements_860_);
return v_res_864_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Project(uint8_t builtin);
lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Manifest(uint8_t builtin);
void lean_initialize();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_leanfran_x2dcpp_Leanfran_Embed_Install(uint8_t builtin) {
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
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Project(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_leanfran_x2dcpp_Leanfran_Embed_Manifest(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
#ifdef __cplusplus
}
#endif
